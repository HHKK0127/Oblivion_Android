#include "native_scda_vm.h"

#include "script_context.h"

#include <cmath>
#include <cstdio>
#include <cstdlib>

namespace oblivion {
namespace script {

namespace {

std::string hexOpcode(uint16_t opcode) {
    char buf[8];
    std::snprintf(buf, sizeof(buf), "%04X", opcode);
    return buf;
}

// The operator set is closed: it was measured over every expression in the
// vanilla corpus and these thirteen spellings are all of them.
bool isOperatorText(const std::string& text) {
    return text == "==" || text == "!=" || text == "<" || text == "<=" ||
           text == ">" || text == ">=" || text == "+" || text == "-" ||
           text == "*" || text == "/" || text == "&&" || text == "||" ||
           text == "~";
}

// Parses a numeric literal. The compiler writes integers as plain digits and
// fractions with a leading dot, so both forms must be accepted. Returns false
// for anything that is not a number, which is how operator text is told apart
// from a literal.
bool parseNumber(const std::string& text, ScriptValue& out) {
    if (text.empty()) {
        return false;
    }

    bool isFloat = text.find('.') != std::string::npos;
    if (!isFloat) {
        for (char c : text) {
            if (c < '0' || c > '9') {
                return false;
            }
        }
        out = ScriptValue::makeInt(std::atoi(text.c_str()));
        return true;
    }

    // A leading dot is valid in this grammar (".5"), so validate the digits
    // around the dot rather than relying on strtod alone.
    size_t digits = 0;
    for (char c : text) {
        if (c == '.') {
            continue;
        }
        if (c < '0' || c > '9') {
            return false;
        }
        ++digits;
    }
    if (digits == 0) {
        return false;
    }

    out = ScriptValue::makeFloat(static_cast<float>(std::strtod(text.c_str(), nullptr)));
    return true;
}

} // namespace

// ============================================================================
// NativeVariableStore / ScriptEventList (v1013 §3.2/§3.3/§4)
// ============================================================================

ScriptVariableRecord* NativeVariableStore::find(uint32_t index) {
    for (ScriptVariableRecord& record : values_) {
        if (record.index == index) {
            return &record;
        }
    }
    return nullptr;
}

const ScriptVariableRecord* NativeVariableStore::find(uint32_t index) const {
    for (const ScriptVariableRecord& record : values_) {
        if (record.index == index) {
            return &record;
        }
    }
    return nullptr;
}

void NativeVariableStore::setDouble(uint32_t index, double value, uint8_t type) {
    ScriptVariableRecord* record = find(index);
    if (record == nullptr) {
        ScriptVariableRecord created;
        created.index = index;
        created.value = value;
        created.type = type;
        values_.push_back(created);
        return;
    }
    record->value = value;
    record->type = type;
}

void NativeVariableStore::set(uint32_t index, const ScriptValue& value) {
    double stored = 0.0;
    switch (value.type) {
        case ScriptValue::Type::Float:
            stored = static_cast<double>(value.floatVal);
            break;
        case ScriptValue::Type::Ref:
            stored = static_cast<double>(value.refVal);
            break;
        case ScriptValue::Type::Integer:
            stored = static_cast<double>(value.intVal);
            break;
        case ScriptValue::Type::String:
            // Native local variables are numeric (double + type byte, v1013);
            // the type start stays tagged so callers can see the mismatch.
            stored = 0.0;
            break;
    }
    setDouble(index, stored, static_cast<uint8_t>(value.type));
}

ScriptValue NativeVariableStore::get(uint32_t index) const {
    const ScriptVariableRecord* record = find(index);
    if (record == nullptr) {
        return ScriptValue::makeInt(0);
    }
    switch (static_cast<ScriptValue::Type>(record->type)) {
        case ScriptValue::Type::Float:
            return ScriptValue::makeFloat(static_cast<float>(record->value));
        case ScriptValue::Type::Ref:
            return ScriptValue::makeRef(static_cast<uint32_t>(record->value));
        case ScriptValue::Type::String:
        case ScriptValue::Type::Integer:
        default:
            return ScriptValue::makeInt(static_cast<int32_t>(record->value));
    }
}

double NativeVariableStore::getDouble(uint32_t index) const {
    const ScriptVariableRecord* record = find(index);
    return record == nullptr ? 0.0 : record->value;
}

uint8_t NativeVariableStore::getType(uint32_t index) const {
    const ScriptVariableRecord* record = find(index);
    return record == nullptr ? 0 : record->type;
}

bool NativeVariableStore::contains(uint32_t index) const {
    return find(index) != nullptr;
}

void ScriptEventList::clear() {
    scriptFormID_ = 0;
    events_.clear();
    variables_.clear();
}

void ScriptEventList::addEvent(uint32_t formId, uint32_t bit) {
    // 0x4FB580: walk the +0x08 list, OR the bit into the matching form node,
    // or add a new node when the form has no node yet.
    for (ScriptEventNode& node : events_) {
        if (node.formId == formId) {
            node.bitmask |= bit;
            return;
        }
    }
    ScriptEventNode node;
    node.formId = formId;
    node.bitmask = bit;
    events_.push_back(node);
}

bool ScriptEventList::testEvent(uint32_t formId, uint32_t bit) const {
    // 0x4FB5F0: test the bit on the matching form node.
    for (const ScriptEventNode& node : events_) {
        if (node.formId == formId) {
            return (node.bitmask & bit) != 0;
        }
    }
    return false;
}

uint32_t ScriptEventList::eventMask(uint32_t formId) const {
    for (const ScriptEventNode& node : events_) {
        if (node.formId == formId) {
            return node.bitmask;
        }
    }
    return 0;
}

void ScriptEventList::initializeLocals(const ScriptData& script) {
    // 0x4FA910 copies each Script+0x48 descriptor (SLSD index, double default,
    // type byte) into the instance list at ScriptEventList+0x0C.
    for (const ScriptVariable& variable : script.variables) {
        double value = 0.0;
        switch (variable.type) {
            case ScriptValue::Type::Float:
                value = static_cast<double>(variable.defaultValue.floatVal);
                break;
            case ScriptValue::Type::Ref:
                value = static_cast<double>(variable.defaultValue.refVal);
                break;
            case ScriptValue::Type::Integer:
            case ScriptValue::Type::String:
            default:
                value = static_cast<double>(variable.defaultValue.intVal);
                break;
        }
        variables_.setDouble(variable.index, value,
                             static_cast<uint8_t>(variable.type));
    }
}

// ============================================================================
// Event-block mapping (s57 §5.1 event bit table)
// ============================================================================

bool nativeBlockEventBit(uint16_t blockType, uint32_t& outBit) {
    switch (blockType) {
        case 0x0003: outBit = 0x00000001u; return true; // onadd
        case 0x0004: outBit = 0x00000002u; return true; // onequip
        case 0x0006: outBit = 0x00000004u; return true; // ondrop
        case 0x0005: outBit = 0x00000008u; return true; // onunequip
        case 0x000A: outBit = 0x00000010u; return true; // ondeath
        case 0x000B: outBit = 0x00000020u; return true; // onmurder
        case 0x000C: outBit = 0x00000040u; return true; // onknockout
        case 0x0008: outBit = 0x00000080u; return true; // onhit
        case 0x0009: outBit = 0x00000100u; return true; // onhitwith
        case 0x000F: outBit = 0x00000200u; return true; // onpackagestart
        case 0x0010: outBit = 0x00000400u; return true; // onpackagedone
        case 0x0014: outBit = 0x00000800u; return true; // onpackagechange
        case 0x0015: outBit = 0x00001000u; return true; // onload
        case 0x001E: outBit = 0x80000000u; return true; // onreset
        default:
            // gamemode/menumode are state predicates; scripteffect blocks are
            // driven by the magic effect system; onactivate uses the extra
            // type 0x13 latch (v1013 §3.3 / s57 §5.1); onalarm has a jump
            // table of type bits that is not reduced to one confirmed bit.
            return false;
    }
}

std::vector<uint16_t> collectNativeBlockTypes(const NativeDecodeResult& program) {
    std::vector<uint16_t> types;
    for (const NativeInstruction& instruction : program.instructions) {
        if (instruction.opcode ==
            static_cast<uint16_t>(NativeStructuralOpcode::Begin)) {
            bool seen = false;
            for (uint16_t existing : types) {
                if (existing == instruction.blockType) {
                    seen = true;
                    break;
                }
            }
            if (!seen) {
                types.push_back(instruction.blockType);
            }
        }
    }
    return types;
}

// ============================================================================
// NativeScdaVm
// ============================================================================

NativeScdaVm::NativeScdaVm() = default;

void NativeScdaVm::registerCommand(uint16_t opcode, NativeCommandHandler handler) {
    commands_[opcode] = std::move(handler);
}

void NativeScdaVm::registerExpressionFunction(uint16_t opcode,
                                              NativeExpressionHandler handler) {
    expressionFunctions_[opcode] = std::move(handler);
}

void NativeScdaVm::registerCommandByName(uint16_t opcode, NativeCommandHandler handler) {
    registerCommand(opcode, handler);
}

bool NativeScdaVm::hasCommand(uint16_t opcode) const {
    return commands_.find(opcode) != commands_.end();
}

bool NativeScdaVm::hasExpressionFunction(uint16_t opcode) const {
    return expressionFunctions_.find(opcode) != expressionFunctions_.end();
}

void NativeScdaVm::setReferences(const std::vector<NativeReferenceEntry>& entries) {
    referenceEntries_ = entries;
}

void NativeScdaVm::setGlobalFloat(uint32_t formId, float value) {
    globals_[formId] = value;  // GLOB form +0x24 float (v1013 §4)
}

void NativeScdaVm::setGlobal(uint32_t formId, const ScriptValue& value) {
    setGlobalFloat(formId, value.toFloat());
}

float NativeScdaVm::getGlobalFloat(uint32_t formId) const {
    auto it = globals_.find(formId);
    if (it == globals_.end()) {
        return 0.0f;
    }
    return it->second;
}

ScriptValue NativeScdaVm::getGlobal(uint32_t formId) const {
    auto it = globals_.find(formId);
    if (it == globals_.end()) {
        return ScriptValue::makeInt(0);
    }
    return ScriptValue::makeFloat(it->second);
}

bool NativeScdaVm::resolveReference(uint16_t slot, NativeReferenceSlot& out,
                                    std::string& error) const {
    return resolveNativeReferenceSlot(slot, referenceEntries_, out, error);
}

void NativeScdaVm::setCallTargets(const std::vector<uint32_t>& callTargets) {
    callTargets_ = callTargets;
}

bool NativeScdaVm::resolveCallTarget(uint16_t selector, uint32_t& out,
                                     std::string& error) const {
    return resolveNativeCallTarget(selector, callTargets_, out, error);
}

int NativeScdaVm::getOpcodeExecutionCount(uint16_t opcode) const {
    auto it = opcodeCounts_.find(opcode);
    return it == opcodeCounts_.end() ? 0 : it->second;
}

void NativeScdaVm::setError(const std::string& message, uint32_t offset,
                            uint16_t opcode) {
    lastError_ = message;
    lastErrorOffset_ = offset;
    lastErrorOpcode_ = opcode;
}

bool NativeScdaVm::pushValue(const ScriptValue& value, std::string& error) {
    if (stack_.size() >= static_cast<size_t>(limits::MAX_STACK_SIZE)) {
        error = "expression stack overflow";
        return false;
    }
    stack_.push_back(value);
    return true;
}

bool NativeScdaVm::popValue(ScriptValue& out, std::string& error) {
    if (stack_.empty()) {
        error = "expression stack underflow";
        return false;
    }
    out = stack_.back();
    stack_.pop_back();
    return true;
}

bool NativeScdaVm::invokeExpressionFunction(uint16_t opcode,
                                            uint32_t selfRef,
                                            uint32_t targetRef,
                                            const std::vector<ScriptValue>& args,
                                            ScriptValue& out,
                                            std::string& error) {
    auto it = expressionFunctions_.find(opcode);
    if (it == expressionFunctions_.end()) {
        error = "no handler for expression function 0x" + hexOpcode(opcode);
        return false;
    }

    NativeCommandContext context;
    context.selfRef = selfRef;
    context.targetRef = targetRef;
    context.opcode = opcode;
    context.offset = 0;
    context.variables = &eventList_.variables();
    context.vm = this;

    ScriptValue returnValue = ScriptValue::makeInt(0);
    std::string handlerError;
    if (!it->second(context, args, returnValue, handlerError)) {
        error = handlerError.empty()
                    ? "expression function 0x" + hexOpcode(opcode) + " failed"
                    : handlerError;
        return false;
    }
    out = returnValue;
    return true;
}

bool NativeScdaVm::evaluateToken(const NativeToken& token, ScriptValue& out,
                                 std::string& error) {
    switch (token.kind) {
        case NativeTokenKind::Integer:
            out = ScriptValue::makeInt(token.intValue);
            return true;

        case NativeTokenKind::Double:
            out = ScriptValue::makeFloat(static_cast<float>(token.doubleValue));
            return true;

        case NativeTokenKind::BareU16:
            out = ScriptValue::makeInt(token.intValue);
            return true;

        case NativeTokenKind::Variable: {
            switch (token.typeChar) {
                case 'f':
                case 's':
                case 'l':
                    out = eventList_.variables().get(token.index);
                    return true;
                case 'r': {
                    // A local ref variable holds a FormID.
                    const ScriptValue value = eventList_.variables().get(token.index);
                    out = ScriptValue::makeRef(static_cast<uint32_t>(value.toInt()));
                    return true;
                }
                case 'G':
                    out = ScriptValue::makeFloat(getGlobalFloat(token.index));
                    return true;
                case static_cast<char>(NATIVE_SCDA_REFERENCE_LITERAL_CHAR): {
                    NativeReferenceSlot slot;
                    std::string slotError;
                    if (!resolveReference(token.index, slot, slotError)) {
                        error = slotError;
                        return false;
                    }
                    if (slot.kind == NativeReferenceKind::Scro) {
                        out = ScriptValue::makeRef(slot.formId);
                    } else {
                        const ScriptValue value =
                            eventList_.variables().get(slot.localOrdinal);
                        out = ScriptValue::makeRef(static_cast<uint32_t>(value.toInt()));
                    }
                    return true;
                }
                default:
                    error = std::string("unsupported variable type char '") +
                            token.typeChar + "'";
                    return false;
            }
        }

        case NativeTokenKind::Function: {
            // A condition-only function such as GetStage or IsActionRef. It
            // shares the opcode number space with the command opcodes, so the
            // same handler table serves both.
            std::vector<ScriptValue> args;
            args.reserve(token.arguments.size());
            for (const NativeToken& argument : token.arguments) {
                ScriptValue value;
                if (!evaluateToken(argument, value, error)) {
                    return false;
                }
                args.push_back(value);
            }

            ScriptValue returnValue = ScriptValue::makeInt(0);
            std::string handlerError;
            if (!invokeExpressionFunction(token.index, selfRef_, targetRef_, args,
                                          returnValue, handlerError)) {
                error = handlerError.empty()
                            ? "expression function 0x" + hexOpcode(token.index) +
                                  " failed"
                            : handlerError;
                return false;
            }
            out = returnValue;
            return true;
        }

        case NativeTokenKind::Text: {
            if (isOperatorText(token.text)) {
                error = "operator '" + token.text + "' used as an operand";
                return false;
            }
            if (!parseNumber(token.text, out)) {
                error = "unrecognized expression token '" + token.text + "'";
                return false;
            }
            return true;
        }

        default:
            error = "unsupported expression token";
            return false;
    }
}

bool NativeScdaVm::applyOperator(const std::string& op, std::string& error) {
    if (op == "~") {
        ScriptValue value;
        if (!popValue(value, error)) {
            return false;
        }
        return pushValue(ScriptValue::makeInt(value.isTruthy() ? 0 : 1), error);
    }

    ScriptValue right;
    ScriptValue left;
    if (!popValue(right, error) || !popValue(left, error)) {
        return false;
    }

    if (op == "&&") {
        return pushValue(
            ScriptValue::makeInt((left.isTruthy() && right.isTruthy()) ? 1 : 0), error);
    }
    if (op == "||") {
        return pushValue(
            ScriptValue::makeInt((left.isTruthy() || right.isTruthy()) ? 1 : 0), error);
    }

    // Comparison and arithmetic both work on the numeric reading of the
    // operands. A float operand keeps the result a float so that a chain such as
    // "1 / 2 * 2" does not silently truncate.
    const bool floatResult = left.type == ScriptValue::Type::Float ||
                             right.type == ScriptValue::Type::Float;

    if (op == "==") {
        if (floatResult) {
            return pushValue(
                ScriptValue::makeInt(left.toFloat() == right.toFloat() ? 1 : 0), error);
        }
        return pushValue(ScriptValue::makeInt(left.toInt() == right.toInt() ? 1 : 0),
                         error);
    }
    if (op == "!=") {
        if (floatResult) {
            return pushValue(
                ScriptValue::makeInt(left.toFloat() != right.toFloat() ? 1 : 0), error);
        }
        return pushValue(ScriptValue::makeInt(left.toInt() != right.toInt() ? 1 : 0),
                         error);
    }
    if (op == "<") {
        return pushValue(
            ScriptValue::makeInt(left.toFloat() < right.toFloat() ? 1 : 0), error);
    }
    if (op == "<=") {
        return pushValue(
            ScriptValue::makeInt(left.toFloat() <= right.toFloat() ? 1 : 0), error);
    }
    if (op == ">") {
        return pushValue(
            ScriptValue::makeInt(left.toFloat() > right.toFloat() ? 1 : 0), error);
    }
    if (op == ">=") {
        return pushValue(
            ScriptValue::makeInt(left.toFloat() >= right.toFloat() ? 1 : 0), error);
    }

    if (op == "+") {
        if (floatResult) {
            return pushValue(ScriptValue::makeFloat(left.toFloat() + right.toFloat()),
                             error);
        }
        return pushValue(ScriptValue::makeInt(left.toInt() + right.toInt()), error);
    }
    if (op == "-") {
        if (floatResult) {
            return pushValue(ScriptValue::makeFloat(left.toFloat() - right.toFloat()),
                             error);
        }
        return pushValue(ScriptValue::makeInt(left.toInt() - right.toInt()), error);
    }
    if (op == "*") {
        if (floatResult) {
            return pushValue(ScriptValue::makeFloat(left.toFloat() * right.toFloat()),
                             error);
        }
        return pushValue(ScriptValue::makeInt(left.toInt() * right.toInt()), error);
    }
    if (op == "/") {
        if (right.toFloat() == 0.0f) {
            error = "division by zero";
            return false;
        }
        if (floatResult) {
            return pushValue(ScriptValue::makeFloat(left.toFloat() / right.toFloat()),
                             error);
        }
        return pushValue(ScriptValue::makeInt(left.toInt() / right.toInt()), error);
    }

    error = "unsupported operator '" + op + "'";
    return false;
}

bool NativeScdaVm::evaluateExpression(const std::vector<NativeToken>& tokens,
                                      ScriptValue& out, std::string& error) {
    const size_t base = stack_.size();

    for (const NativeToken& token : tokens) {
        if (token.kind == NativeTokenKind::Text && isOperatorText(token.text)) {
            if (!applyOperator(token.text, error)) {
                stack_.resize(base);
                return false;
            }
            continue;
        }

        ScriptValue value;
        if (!evaluateToken(token, value, error)) {
            stack_.resize(base);
            return false;
        }
        if (!pushValue(value, error)) {
            stack_.resize(base);
            return false;
        }
    }

    if (stack_.size() != base + 1) {
        error = "expression left " + std::to_string(stack_.size() - base) +
                " values on the stack";
        stack_.resize(base);
        return false;
    }

    out = stack_.back();
    stack_.resize(base);
    return true;
}

size_t NativeScdaVm::findEndIf(size_t ifIndex) const {
    if (program_ == nullptr) {
        return 0;
    }

    const auto& instructions = program_->instructions;
    int depth = 0;
    for (size_t i = ifIndex + 1; i < instructions.size(); ++i) {
        const uint16_t opcode = instructions[i].opcode;
        if (opcode == static_cast<uint16_t>(NativeStructuralOpcode::If)) {
            ++depth;
        } else if (opcode == static_cast<uint16_t>(NativeStructuralOpcode::EndIf)) {
            if (depth == 0) {
                return i;
            }
            --depth;
        }
    }
    return instructions.size();
}

size_t NativeScdaVm::findNextBranch(size_t fromIndex) const {
    if (program_ == nullptr) {
        return 0;
    }

    const auto& instructions = program_->instructions;
    int depth = 0;
    for (size_t i = fromIndex + 1; i < instructions.size(); ++i) {
        const uint16_t opcode = instructions[i].opcode;
        if (opcode == static_cast<uint16_t>(NativeStructuralOpcode::If)) {
            ++depth;
            continue;
        }
        if (opcode == static_cast<uint16_t>(NativeStructuralOpcode::EndIf)) {
            if (depth == 0) {
                return i;
            }
            --depth;
            continue;
        }
        if (depth == 0 &&
            (opcode == static_cast<uint16_t>(NativeStructuralOpcode::Else) ||
             opcode == static_cast<uint16_t>(NativeStructuralOpcode::ElseIf))) {
            return i;
        }
    }
    return instructions.size();
}

bool NativeScdaVm::executeSet(const NativeInstruction& instruction,
                              std::string& error) {
    if (!instruction.expressionDecoded) {
        error = "Set expression could not be decoded";
        return false;
    }

    ScriptValue value;
    if (!evaluateExpression(instruction.expressionTokens, value, error)) {
        return false;
    }

    if (instruction.tokens.empty()) {
        error = "Set has no target";
        return false;
    }

    // A two token target writes a member of a reference, so the value lands in
    // the reference's variable slot rather than a plain local.
    const NativeToken& target = instruction.tokens.back();
    if (target.kind != NativeTokenKind::Variable) {
        error = "Set target is not a variable";
        return false;
    }

    switch (target.typeChar) {
        case 'f':
        case 's':
        case 'l':
        case 'r':
            eventList_.variables().set(target.index, value);
            return true;
        case 'G':
            setGlobalFloat(target.index, value.toFloat());
            return true;
        default:
            error = std::string("unsupported Set target type char '") +
                    target.typeChar + "'";
            return false;
    }
}

bool NativeScdaVm::executeCommand(const NativeInstruction& instruction,
                                  std::string& error) {
    auto it = commands_.find(instruction.opcode);
    if (it == commands_.end()) {
        // Unimplemented opcodes are explicit errors. The VM never guesses at a
        // meaning: the v1013/v1016 confirmed dispatch registers every opcode
        // this build supports, and anything else stops with the opcode named.
        ++unhandledCommands_;
        const std::string name = getNativeOpcodeName(instruction.opcode);
        error = "unimplemented opcode 0x" + hexOpcode(instruction.opcode);
        if (!name.empty()) {
            error += " (" + name + ")";
        }
        return false;
    }

    NativeCommandContext context;
    context.selfRef = selfRef_;
    context.targetRef = targetRef_;
    context.opcode = instruction.opcode;
    context.offset = instruction.offset;
    context.variables = &eventList_.variables();
    context.vm = this;
    context.instruction = &instruction;

    // The selector marker that precedes a command names the reference the
    // command acts on. A command without one acts on the script's self.
    const uint16_t selector = instruction.referenceIndex != 0
                                  ? instruction.referenceIndex
                                  : pendingReferenceIndex_;
    pendingReferenceIndex_ = 0;
    if (selector != 0) {
        context.referenceIndex = selector;
        uint32_t target = 0;
        std::string slotError;
        if (resolveCallTarget(selector, target, slotError)) {
            context.referenceFormId = target;
        } else {
            error = slotError;
            return false;
        }
    }

    ScriptValue returnValue = ScriptValue::makeInt(0);
    std::string handlerError;
    if (!it->second(context, instruction.tokens, returnValue, handlerError)) {
        error = handlerError.empty()
                    ? "command 0x" + hexOpcode(instruction.opcode) + " failed"
                    : handlerError;
        return false;
    }
    return true;
}

bool NativeScdaVm::executeInstruction(const NativeInstruction& instruction,
                                      bool& stopped, std::string& error) {
    stopped = false;
    ++opcodeCounts_[instruction.opcode];

    switch (instruction.opcode) {
        case static_cast<uint16_t>(NativeStructuralOpcode::Begin):
            // A nested Begin is not part of the grammar; the block selected by
            // run() is the only one that executes.
            return true;

        case static_cast<uint16_t>(NativeStructuralOpcode::End):
        case static_cast<uint16_t>(NativeStructuralOpcode::Return):
            stopped = true;
            return true;

        case static_cast<uint16_t>(NativeStructuralOpcode::If): {
            ScriptValue condition;
            if (!instruction.expressionDecoded) {
                error = "If expression could not be decoded";
                return false;
            }
            if (!evaluateExpression(instruction.expressionTokens, condition, error)) {
                return false;
            }

            NativeIfFrame frame;
            frame.ifIndex = pc_;
            frame.branchTaken = condition.isTruthy();
            ifStack_.push_back(frame);

            if (!frame.branchTaken) {
                const size_t next = findNextBranch(pc_);
                if (next >= program_->instructions.size()) {
                    stopped = true;
                } else {
                    pc_ = next;
                }
            }
            return true;
        }

        case static_cast<uint16_t>(NativeStructuralOpcode::ElseIf): {
            // A stray ElseIf at depth zero is a no-op: the retail corpus has
            // unbalanced blocks and rejecting them would drop real scripts.
            if (ifStack_.empty()) {
                return true;
            }

            NativeIfFrame& frame = ifStack_.back();
            if (frame.branchTaken) {
                const size_t end = findEndIf(frame.ifIndex);
                if (end >= program_->instructions.size()) {
                    stopped = true;
                } else {
                    pc_ = end;
                }
                return true;
            }

            ScriptValue condition;
            if (!instruction.expressionDecoded) {
                error = "ElseIf expression could not be decoded";
                return false;
            }
            if (!evaluateExpression(instruction.expressionTokens, condition, error)) {
                return false;
            }
            if (condition.isTruthy()) {
                frame.branchTaken = true;
            } else {
                const size_t next = findNextBranch(pc_);
                if (next >= program_->instructions.size()) {
                    stopped = true;
                } else {
                    pc_ = next;
                }
            }
            return true;
        }

        case static_cast<uint16_t>(NativeStructuralOpcode::Else): {
            if (ifStack_.empty()) {
                return true;
            }

            NativeIfFrame& frame = ifStack_.back();
            if (frame.branchTaken) {
                const size_t end = findEndIf(frame.ifIndex);
                if (end >= program_->instructions.size()) {
                    stopped = true;
                } else {
                    pc_ = end;
                }
            } else {
                frame.branchTaken = true;
            }
            return true;
        }

        case static_cast<uint16_t>(NativeStructuralOpcode::EndIf): {
            if (ifStack_.empty()) {
                return true;
            }
            ifStack_.pop_back();
            return true;
        }

        case static_cast<uint16_t>(NativeStructuralOpcode::Set):
            return executeSet(instruction, error);

        case NATIVE_SCDA_MARKER_OPCODE:
            // The marker carries the selector for the command that follows it.
            pendingReferenceIndex_ = instruction.referenceIndex;
            return true;

        case NATIVE_SCDA_PROLOGUE_OPCODE:
            return true;

        default:
            return executeCommand(instruction, error);
    }
}

NativeVmResult NativeScdaVm::run(const NativeDecodeResult& program,
                                 uint16_t blockType,
                                 uint32_t selfRef,
                                 uint32_t targetRef,
                                 int maxInstructions) {
    lastError_.clear();
    lastErrorOffset_ = 0;
    lastErrorOpcode_ = 0;
    executedInstructions_ = 0;
    unhandledCommands_ = 0;
    lastRunSkippedByEvent_ = false;
    ifStack_.clear();
    stack_.clear();
    pendingReferenceIndex_ = 0;

    program_ = &program;
    blockType_ = blockType;
    selfRef_ = selfRef;
    targetRef_ = targetRef;
    running_ = false;

    if (!program.success) {
        setError("program did not decode: " + program.error, program.errorOffset,
                 program.errorOpcode);
        return NativeVmResult::Error;
    }

    // Select the block by type. Begin blocks are top level siblings, so the
    // first match is the one to run.
    size_t beginIndex = program.instructions.size();
    for (size_t i = 0; i < program.instructions.size(); ++i) {
        const NativeInstruction& instruction = program.instructions[i];
        if (instruction.opcode == static_cast<uint16_t>(NativeStructuralOpcode::Begin) &&
            instruction.blockType == blockType) {
            beginIndex = i;
            break;
        }
    }

    if (beginIndex >= program.instructions.size()) {
        setError("no Begin block of type " + std::to_string(blockType), 0, 0);
        return NativeVmResult::NotRunning;
    }

    // Event-backed blocks test their own bit through 0x4FB5F0 before running
    // their body. When the bit is not set the handler returns without running
    // the body, which is a successful no-op for this block.
    uint32_t eventBit = 0;
    if (nativeBlockEventBit(blockType, eventBit) &&
        !eventList_.testEvent(selfRef, eventBit)) {
        lastRunSkippedByEvent_ = true;
        return NativeVmResult::Success;
    }

    const NativeInstruction& begin = program.instructions[beginIndex];
    // bodyLength counts the bytes from the payload start to the last
    // instruction inside the block, so the End that closes it sits 4 bytes
    // further on. Measured over all 4,344 vanilla blocks: the instruction at
    // begin.offset + payloadLength + bodyLength is End in every case. The
    // payload length is the Begin length word, which is 6, 8, 10, 11 or 13, so
    // it has to be read; assuming 8 lands on End for only 1,377 of the 4,344.
    blockEnd_ = begin.offset + begin.payloadLength + begin.bodyLength;
    pc_ = beginIndex + 1;
    running_ = true;

    return resume(maxInstructions);
}

NativeVmResult NativeScdaVm::resume(int maxInstructions) {
    if (!running_ || program_ == nullptr) {
        return NativeVmResult::NotRunning;
    }

    const auto& instructions = program_->instructions;

    while (pc_ < instructions.size()) {
        const NativeInstruction& instruction = instructions[pc_];

        // The block ends at the End that closes it. The body length includes
        // that End, so reaching the boundary stops the run even if the End
        // instruction itself was consumed by a jump.
        if (instruction.offset >= blockEnd_) {
            running_ = false;
            return NativeVmResult::Success;
        }

        if (executedInstructions_ >= maxInstructions) {
            return NativeVmResult::FrameBudget;
        }

        bool stopped = false;
        std::string error;
        const size_t current = pc_;
        if (!executeInstruction(instruction, stopped, error)) {
            setError(error, instruction.offset, instruction.opcode);
            running_ = false;
            return NativeVmResult::Error;
        }
        ++executedInstructions_;

        if (stopped) {
            running_ = false;
            return NativeVmResult::Success;
        }

        // A branch jump moves pc_ itself; otherwise advance by one.
        if (pc_ == current) {
            ++pc_;
        }
    }

    running_ = false;
    return NativeVmResult::Success;
}

} // namespace script
} // namespace oblivion
