#pragma once

#include "native_scda_decoder.h"
#include "script_opcodes.h"

#include <cstdint>
#include <functional>
#include <string>
#include <unordered_map>
#include <vector>

// ============================================================================
// Native SCDA virtual machine
//
// Executes the instruction stream produced by NativeScdaDecoder. This is a
// separate execution space from ScriptVM: the synthetic VM runs the
// Opcode/FunctionID encoding, while this one runs the compiler's own encoding.
// The two must never share an opcode table.
//
// Execution model
// ---------------
// The stream is a flat instruction array. Control flow is a depth stack, not a
// forward scan: If pushes a frame, ElseIf/Else consult the innermost frame, and
// EndIf pops it. A stray EndIf, Else or ElseIf at depth zero is a no-op, because
// the retail corpus contains 43 scripts that Bethesda shipped with an unbalanced
// block (an endif with no if, or an extra endif before an else). Treating those
// as corruption would reject real content.
//
// Begin selects the block to run by block type. The block ends at
// begin.offset + begin.payloadLength + begin.bodyLength, which is the End
// instruction, so End and Return both stop the run. The payload length is the
// Begin length word, which takes five values (6, 8, 10, 11, 13) in the vanilla
// corpus, so it must be read rather than assumed to be 8.
//
// Expressions are reverse Polish. The operator set was measured over the whole
// vanilla corpus and is closed: == != < <= > >= + - * / && || and the unary ~.
// There is no modulo and no unary minus; a leading '-' is always binary
// subtraction. Numeric literals arrive as integer text or as decimal text such
// as .001, .01, .1, .5, 0.1, 0.5 and 1.5.
//
// Variable storage (v1013 §4)
// ---------------------------
// Local variables live in the ScriptEventList's +0x0C record list as a double
// value plus a type byte (node+8 double, node+0x10 type flag). There is no
// other local storage. Globals are the GLOB form's +0x24 float, modelled here
// by the FormID-keyed global table. Event bits live in the same
// ScriptEventList's +0x08 (form, bitmask) list and are OR-accumulated by
// 0x4FBF90 -> 0x4FB580 and tested by block handlers through 0x4FB5F0.
// ============================================================================

namespace oblivion {
namespace script {

struct ScriptData;

// Outcome of a run.
enum class NativeVmResult {
    Success,        // The block ran to its End or a Return
    FrameBudget,    // The instruction budget ran out; the run can be resumed
    Error,          // Execution error, described by getLastError()
    NotRunning,     // No block matched the requested block type
};

// One If/ElseIf/Else chain frame. The frame depth and per-depth branch flags
// mirror the original frame's +0x20 depth and +0x24 + i*4 flag words.
struct NativeIfFrame {
    size_t ifIndex = 0;      // Instruction index of the If that opened the frame
    bool branchTaken = false; // A branch of this chain has already run
};

// One local variable record (v1013 §4: ScriptEventList+0x0C, 0x18 B copy shape:
// +0 index, +8 double value, +0x10 byte type flag).
struct ScriptVariableRecord {
    uint32_t index = 0;
    double value = 0.0;
    uint8_t type = 0;  // ScriptValue::Type tag (0 int, 1 float, 2 string, 3 ref)
};

// Local variable list of a ScriptEventList. The native encoding indexes locals
// by slot, and the f/s/l/r type chars share one slot space, so one record list
// serves all of them. Values are stored as doubles per v1013.
class NativeVariableStore {
public:
    void clear() { values_.clear(); }

    void set(uint32_t index, const ScriptValue& value);
    ScriptValue get(uint32_t index) const;

    // Raw v1013 node access: +8 double value and +0x10 type byte.
    void setDouble(uint32_t index, double value, uint8_t type);
    double getDouble(uint32_t index) const;
    uint8_t getType(uint32_t index) const;
    bool contains(uint32_t index) const;

    size_t size() const { return values_.size(); }
    const std::vector<ScriptVariableRecord>& records() const { return values_; }

private:
    std::vector<ScriptVariableRecord> values_;

    ScriptVariableRecord* find(uint32_t index);
    const ScriptVariableRecord* find(uint32_t index) const;
};

// One event node of the ScriptEventList+0x08 list: (form, bitmask).
struct ScriptEventNode {
    uint32_t formId = 0;
    uint32_t bitmask = 0;
};

// ScriptEventList (v1013 §3.2/§3.3/§4): the per-object runtime state node.
//   +0x08 event list  : (form, bitmask) nodes, bit OR accumulation (0x4FB580)
//   +0x0C variable list: local variable records (0x4FA910 / 0x4FB630)
class ScriptEventList {
public:
    void clear();

    uint32_t getScriptFormID() const { return scriptFormID_; }
    void setScriptFormID(uint32_t formID) { scriptFormID_ = formID; }

    // 0x4FB580(eventList, form, bit): OR the bit into the matching form node.
    void addEvent(uint32_t formId, uint32_t bit);
    // 0x4FB5F0(eventList, form, bit): test the bit on the matching form node.
    bool testEvent(uint32_t formId, uint32_t bit) const;
    uint32_t eventMask(uint32_t formId) const;
    bool hasAnyEvent() const { return !events_.empty(); }
    void clearEvents() { events_.clear(); }
    const std::vector<ScriptEventNode>& events() const { return events_; }

    NativeVariableStore& variables() { return variables_; }
    const NativeVariableStore& variables() const { return variables_; }

    // 0x4FBDC0 / 0x4FA910: build the local variable records from the script's
    // SLSD/SCVR descriptors (ScriptData.variables).
    void initializeLocals(const ScriptData& script);

private:
    uint32_t scriptFormID_ = 0;
    std::vector<ScriptEventNode> events_;
    NativeVariableStore variables_;
};

class NativeScdaVm;

// A command handler. The reference is the selector that preceded the command,
// or 0 when the command had none. The tokens are the decoded argument list.
struct NativeCommandContext {
    uint32_t selfRef = 0;        // FormID the script is attached to
    uint32_t targetRef = 0;      // FormID passed as the call target
    uint16_t referenceIndex = 0; // Raw selector slot, 0 when absent
    uint32_t referenceFormId = 0; // Resolved selector FormID, 0 when absent
    uint16_t opcode = 0;
    uint32_t offset = 0;         // Byte offset of the command in the bytecode
    // Local variable storage of the running VM. Argument tokens of the f/s/l
    // type chars name a slot rather than a value, so a handler that needs the
    // value reads it here. Null when the VM has no store attached.
    const NativeVariableStore* variables = nullptr;
    // The VM running this command, so handlers can resolve globals ('G') and
    // expression functions through the same state. Null in standalone tests.
    NativeScdaVm* vm = nullptr;
    // The decoded instruction, for handlers whose payload is not in tokens
    // (MessageBox / Message carry their text and format tokens there).
    const NativeInstruction* instruction = nullptr;
};

using NativeCommandHandler = std::function<bool(NativeCommandContext& context,
                                                const std::vector<NativeToken>& args,
                                                ScriptValue& returnValue,
                                                std::string& error)>;

// A handler for a function used inside an expression, such as GetStage or
// IsActionRef. Its arguments arrive already evaluated, because an expression
// operand is a value rather than a token list.
using NativeExpressionHandler =
    std::function<bool(NativeCommandContext& context,
                       const std::vector<ScriptValue>& args,
                       ScriptValue& returnValue,
                       std::string& error)>;

// Maps a Begin block type to its event bit for the block handlers that test
// 0x4FB5F0(eventList, form, bit). Returns false for block types that are not
// backed by the (form, bit) event list (gamemode / menumode / scripteffect /
// onactivate, the last of which uses the extra type 0x13 latch instead).
bool nativeBlockEventBit(uint16_t blockType, uint32_t& outBit);

// Collects the distinct Begin block types in program order.
std::vector<uint16_t> collectNativeBlockTypes(const NativeDecodeResult& program);

class NativeScdaVm {
public:
    NativeScdaVm();
    ~NativeScdaVm() = default;

    // Registers a handler for an opcode. Registering the same opcode twice
    // replaces the previous handler.
    void registerCommand(uint16_t opcode, NativeCommandHandler handler);

    // Registers a handler for a function used inside an expression. The same
    // opcode number space is shared with the commands, so a function that is
    // also a command can be registered in both tables.
    void registerExpressionFunction(uint16_t opcode, NativeExpressionHandler handler);

    // Registers a handler under every spelling the opcode accepts, so a caller
    // can look a command up by name as well as by number.
    void registerCommandByName(uint16_t opcode, NativeCommandHandler handler);

    bool hasCommand(uint16_t opcode) const;
    bool hasExpressionFunction(uint16_t opcode) const;

    // Runs the block of the given type. blockType 0 is the gamemode block, which
    // is what a quest or object script runs on load.
    NativeVmResult run(const NativeDecodeResult& program,
                       uint16_t blockType,
                       uint32_t selfRef,
                       uint32_t targetRef = 0,
                       int maxInstructions = 100000);

    // Resumes a run that stopped on FrameBudget.
    NativeVmResult resume(int maxInstructions = 100000);

    // Evaluates a decoded expression against the current variable store. Exposed
    // so tests and callers can evaluate a condition without running a block.
    bool evaluateExpression(const std::vector<NativeToken>& tokens,
                            ScriptValue& out,
                            std::string& error);

    // Invokes a registered expression function directly (used by the condition
    // runtime bridge without running a script block).
    bool invokeExpressionFunction(uint16_t opcode,
                                  uint32_t selfRef,
                                  uint32_t targetRef,
                                  const std::vector<ScriptValue>& args,
                                  ScriptValue& out,
                                  std::string& error);

    // Local variable storage, shared with the caller so a script's state
    // survives across runs. This is a view of the ScriptEventList+0x0C list.
    NativeVariableStore& variables() { return eventList_.variables(); }
    const NativeVariableStore& variables() const { return eventList_.variables(); }

    // The per-instance ScriptEventList (events + locals, v1013 §3.2/§4).
    ScriptEventList& eventList() { return eventList_; }
    const ScriptEventList& eventList() const { return eventList_; }

    // Reference table used to resolve `r`/`Z` slots. The entries are the SCPT
    // record's SCRV/SCRO subrecords in file order, so slot k is the k-th one.
    void setReferences(const std::vector<NativeReferenceEntry>& entries);

    // Call target table used to resolve `0x001C` selectors. Selectors are
    // numbered in first-appearance order over the call targets the bytecode
    // uses, which is a different space from the `r`/`Z` slots, so the caller
    // supplies the targets in that order.
    void setCallTargets(const std::vector<uint32_t>& callTargets);

    // Global variables, keyed by FormID, as the 'G' type char addresses them.
    // The stored value is the GLOB form's +0x24 float (v1013 §4).
    void setGlobal(uint32_t formId, const ScriptValue& value);
    ScriptValue getGlobal(uint32_t formId) const;
    void setGlobalFloat(uint32_t formId, float value);
    float getGlobalFloat(uint32_t formId) const;

    // Resolves an `r`/`Z` slot through the reference table. Returns false and
    // fills error when the slot is out of range.
    bool resolveReference(uint16_t slot, NativeReferenceSlot& out, std::string& error) const;

    // Resolves a `0x001C` selector through the call target table. Returns false
    // and fills error when the selector is out of range.
    bool resolveCallTarget(uint16_t selector, uint32_t& out, std::string& error) const;

    const std::string& getLastError() const { return lastError_; }
    uint32_t getLastErrorOffset() const { return lastErrorOffset_; }
    uint16_t getLastErrorOpcode() const { return lastErrorOpcode_; }

    // Number of instructions executed by the most recent run.
    int getExecutedInstructionCount() const { return executedInstructions_; }

    // Number of commands that had no registered handler during the last run.
    int getUnhandledCommandCount() const { return unhandledCommands_; }

    // Dispatch coverage counters. The count is per opcode over all runs.
    int getOpcodeExecutionCount(uint16_t opcode) const;
    void resetOpcodeExecutionCounts() { opcodeCounts_.clear(); }

    // True when the last selected Begin block was skipped because its event bit
    // was not set in the ScriptEventList.
    bool wasLastRunSkippedByEvent() const { return lastRunSkippedByEvent_; }

private:
    // Program state, kept so a budgeted run can resume.
    const NativeDecodeResult* program_ = nullptr;
    size_t pc_ = 0;
    size_t blockEnd_ = 0;
    uint16_t blockType_ = 0;
    uint32_t selfRef_ = 0;
    uint32_t targetRef_ = 0;
    bool running_ = false;
    int executedInstructions_ = 0;
    int unhandledCommands_ = 0;
    bool lastRunSkippedByEvent_ = false;

    std::vector<NativeIfFrame> ifStack_;
    std::vector<ScriptValue> stack_;

    ScriptEventList eventList_;
    std::unordered_map<uint32_t, float> globals_;
    std::vector<NativeReferenceEntry> referenceEntries_;
    std::vector<uint32_t> callTargets_;
    // A 0x001C marker names the reference the next command acts on, so the
    // selector is held here until that command consumes it.
    uint16_t pendingReferenceIndex_ = 0;

    std::unordered_map<uint16_t, NativeCommandHandler> commands_;
    std::unordered_map<uint16_t, NativeExpressionHandler> expressionFunctions_;
    std::unordered_map<uint16_t, int> opcodeCounts_;

    std::string lastError_;
    uint32_t lastErrorOffset_ = 0;
    uint16_t lastErrorOpcode_ = 0;

    void setError(const std::string& message, uint32_t offset, uint16_t opcode);

    // Instruction index of the matching EndIf for the If at ifIndex, or the
    // program size when the stream is unbalanced.
    size_t findEndIf(size_t ifIndex) const;

    // Instruction index of the next ElseIf/Else/EndIf at the same depth, or the
    // program size when there is none.
    size_t findNextBranch(size_t fromIndex) const;

    bool pushValue(const ScriptValue& value, std::string& error);
    bool popValue(ScriptValue& out, std::string& error);

    bool evaluateToken(const NativeToken& token, ScriptValue& out, std::string& error);
    bool applyOperator(const std::string& op, std::string& error);

    bool executeInstruction(const NativeInstruction& instruction, bool& stopped,
                            std::string& error);
    bool executeSet(const NativeInstruction& instruction, std::string& error);
    bool executeCommand(const NativeInstruction& instruction, std::string& error);
};

} // namespace script
} // namespace oblivion
