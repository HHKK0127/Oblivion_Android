#pragma once

#include "native_scda_vm.h"
#include "script_functions.h"

#include <cstdint>
#include <vector>

// ============================================================================
// Native SCDA to ScriptFunctions bridge
//
// The native VM executes the compiler's own opcode encoding, while the game
// logic lives behind ScriptFunctions, which is keyed by the synthetic
// FunctionID space. This bridge registers a native command handler for every
// opcode whose name matches a FunctionID, converts the decoded argument tokens
// into ScriptValue arguments, and forwards the call.
//
// Only opcodes with an exact name match are bridged. An opcode without a
// counterpart stays unregistered, so the VM counts it as unhandled and keeps
// running instead of guessing at a meaning.
// ============================================================================

namespace oblivion {
namespace script {

// Maps a native opcode to the FunctionID that implements it, or returns false
// when the opcode has no counterpart in the synthetic function table.
bool mapNativeOpcodeToFunctionId(uint16_t opcode, FunctionID& out);

// Inverse lookup, used by the condition runtime bridge to reach a native
// expression function from a condition table name.
bool mapFunctionIdToNativeOpcode(FunctionID id, uint16_t& out);

// Condition-capable function to native opcode. The condition table uses
// condition-only functions (GetStage, GetPos, ...) that are never emitted as
// SCDA commands, so they are not in the command bridge table above. Only the
// exact-name rows whose opcode name is known to the native decoder are listed.
bool mapConditionFunctionToNativeOpcode(FunctionID id, uint16_t& out);

// One row of the native-to-synthetic relation. The table is the single place
// that relates the two numbering schemes, so the name a native opcode reports
// and the name its FunctionID reports are checked against each other rather
// than maintained in two lists.
struct NativeFunctionMapping {
    uint16_t opcode;
    FunctionID functionId;
};

// The relation itself, in table order. Exposed so a test can assert that the
// relation is a bijection and that both name spaces agree on every row.
const NativeFunctionMapping* nativeFunctionMappings(size_t& count);

// Checks the relation for the invariants the bridge relies on: no opcode and no
// FunctionID appears twice, and every row's native opcode name equals the name
// its FunctionID reports. Returns false and fills `error` on the first
// violation, so a bad row is named rather than silently bridged.
bool validateNativeFunctionMappings(std::string& error);

// Converts a decoded native argument list into ScriptValue arguments. The
// leading call reference, when present, becomes the first argument so that
// handlers see the same shape the synthetic VM produces.
std::vector<ScriptValue> nativeTokensToArguments(
    const NativeCommandContext& context,
    const std::vector<NativeToken>& tokens);

// Registers a forwarding handler for every native opcode that maps to a
// FunctionID. Returns the number of opcodes registered.
size_t registerNativeFunctionBridge(NativeScdaVm& vm, ScriptFunctions& functions);

// ----------------------------------------------------------------------------
// Confirmed script opcode dispatch (v1013 / v1016)
// ----------------------------------------------------------------------------
// The 40 function/console opcodes whose argument counts and semantics are
// confirmed by v1013 (20 rows with 確定(表+命令)) and v1016 (the 20 previously
// unconfirmed top-frequency rows). Each row carries the argument bounds the
// two documents establish: v1016 rows use argn plus per-argument optional
// flags; v1013 rows use the function-table argument count as the upper bound.
// An opcode outside both this table and the control switch is unimplemented
// and the VM rejects it with an explicit error.
struct ConfirmedNativeCommandSpec {
    uint16_t opcode;
    const char* name;
    uint8_t minArgs;
    uint8_t maxArgs;
    bool textCommand;      // MessageBox / Message carry their text separately
    bool v1016Confirmed;   // true for the v1016 §2 top-20 table
};

// The confirmed dispatch table, in table order. Exposed so tests and reports
// can count the implemented opcode range without re-deriving it.
const ConfirmedNativeCommandSpec* confirmedNativeCommandSpecs(size_t& count);

// Evaluates decoded argument tokens to values. Unlike nativeTokensToArguments
// this does not prepend the selector reference: the implicit object is the
// handler's separate argument (v1016 §2), and the script arguments stay in
// bytecode order. Variables resolve through the VM's ScriptEventList locals,
// 'G' through the GLOB +0x24 float table, and 'X' through the VM expression
// function table.
bool evaluateNativeTokens(const NativeCommandContext& context,
                          const std::vector<NativeToken>& tokens,
                          std::vector<ScriptValue>& args,
                          std::string& error);

// Optional engine sink for the confirmed dispatch. Tests and hosts observe or
// implement engine side effects here; returning false surfaces the error.
using ConfirmedCommandSink =
    std::function<bool(const ConfirmedNativeCommandSpec& spec,
                       NativeCommandContext& context,
                       const std::vector<ScriptValue>& args,
                       ScriptValue& returnValue,
                       std::string& error)>;

// Registers a handler for every confirmed opcode. With a null sink, a command
// whose opcode maps to an implemented FunctionID is forwarded to ScriptFunctions;
// otherwise it succeeds with return value 1 after argument validation.
size_t registerConfirmedNativeDispatch(NativeScdaVm& vm,
                                       ScriptFunctions* functions,
                                       ConfirmedCommandSink sink = {});

} // namespace script
} // namespace oblivion
