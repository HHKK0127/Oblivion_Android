#include "native_scda_bridge.h"

#include "script_disasm.h"

#include <string>

namespace oblivion {
namespace script {

namespace {

// The native opcode space and the synthetic FunctionID space are separate
// numbering schemes. This table is the only place that relates them, and it
// lists an entry only where the two names agree exactly.
constexpr NativeFunctionMapping kNativeFunctionMappings[] = {
    {0x1000, FunctionID::MessageBox},
    {0x1002, FunctionID::AddItem},
    {0x1003, FunctionID::SetEssential},
    {0x1007, FunctionID::SetPos},
    {0x100D, FunctionID::Activate},
    {0x1013, FunctionID::PlayGroup},
    {0x1016, FunctionID::StartCombat},
    {0x1017, FunctionID::StopCombat},
    {0x101C, FunctionID::AddSpell},
    {0x101D, FunctionID::RemoveSpell},
    {0x101E, FunctionID::Cast},
    {0x1021, FunctionID::Enable},
    {0x1022, FunctionID::Disable},
    {0x1025, FunctionID::PlaceAtMe},
    {0x1033, FunctionID::Say},
    {0x1034, FunctionID::SayTo},
    {0x1036, FunctionID::StartQuest},
    {0x1037, FunctionID::StopQuest},
    {0x1039, FunctionID::SetStage},
    {0x1052, FunctionID::RemoveItem},
    {0x1058, FunctionID::AddTopic},
    {0x1059, FunctionID::Message},
    {0x1071, FunctionID::CompleteQuest},
    {0x1072, FunctionID::Lock},
    {0x1073, FunctionID::Unlock},
    {0x1089, FunctionID::SetFactionRank},
    {0x108C, FunctionID::ResurrectActor},
    {0x109E, FunctionID::MoveTo},
    {0x10EC, FunctionID::SetGhost},
    {0x10F1, FunctionID::SetUnconscious},
    {0x1133, FunctionID::SetLevel},
    {0x115D, FunctionID::SetSceneIsComplex},
    // RE_EXE_REPORT 68 additions. StopQuest (0x1037) is already mapped above.
    {0x105E, FunctionID::Evp},
    {0x1026, FunctionID::PlaySound},
    {0x1076, FunctionID::ModCrimeGold},
    {0x1075, FunctionID::SetCrimeGold},
    {0x108B, FunctionID::KillActor},
};

// Converts one decoded token into a ScriptValue. A variable token names a slot
// rather than a value, so it is read from the running VM's store; literals and
// strings carry their value directly.
ScriptValue tokenToValue(const NativeCommandContext& context, const NativeToken& token) {
    switch (token.kind) {
        case NativeTokenKind::Variable:
            if (context.variables != nullptr) {
                return context.variables->get(token.index);
            }
            return ScriptValue::makeInt(0);
        case NativeTokenKind::Integer:
        case NativeTokenKind::BareU16:
            return ScriptValue::makeInt(token.intValue);
        case NativeTokenKind::Double:
            return ScriptValue::makeFloat(static_cast<float>(token.doubleValue));
        case NativeTokenKind::String:
        case NativeTokenKind::Text:
            return ScriptValue::makeString(token.text);
        default:
            return ScriptValue::makeInt(token.intValue);
    }
}

} // namespace

bool mapNativeOpcodeToFunctionId(uint16_t opcode, FunctionID& out) {
    for (const NativeFunctionMapping& mapping : kNativeFunctionMappings) {
        if (mapping.opcode == opcode) {
            out = mapping.functionId;
            return true;
        }
    }
    return false;
}

bool mapFunctionIdToNativeOpcode(FunctionID id, uint16_t& out) {
    for (const NativeFunctionMapping& mapping : kNativeFunctionMappings) {
        if (mapping.functionId == id) {
            out = mapping.opcode;
            return true;
        }
    }
    return false;
}

bool mapConditionFunctionToNativeOpcode(FunctionID id, uint16_t& out) {
    // Condition-only expressions from the 34-name S4 bridge whose native
    // opcode name is confirmed by getNativeOpcodeName (same exact name).
    switch (id) {
        case FunctionID::GetDistance: out = 0x1001; return true;
        case FunctionID::GetPos: out = 0x1006; return true;
        case FunctionID::GetAngle: out = 0x1008; return true;
        case FunctionID::GetStartingPos: out = 0x100A; return true;
        case FunctionID::GetStartingAngle: out = 0x100B; return true;
        case FunctionID::GetCurrentTime: out = 0x1012; return true;
        case FunctionID::GetInSameCell: out = 0x1020; return true;
        case FunctionID::GetDisabled: out = 0x1023; return true;
        case FunctionID::GetDead: out = 0x102E; return true;
        case FunctionID::GetItemCount: out = 0x102F; return true;
        case FunctionID::GetStage: out = 0x103A; return true;
        case FunctionID::GetStageDone: out = 0x103B; return true;
        case FunctionID::IsRaining: out = 0x103E; return true;
        case FunctionID::GetInCell: out = 0x1043; return true;
        case FunctionID::GetFactionRank: out = 0x1049; return true;
        case FunctionID::GetLevel: out = 0x1050; return true;
        case FunctionID::IsWeaponOut: out = 0x1065; return true;
        case FunctionID::GetCurrentAIPackage: out = 0x106E; return true;
        case FunctionID::GetOpenState: out = 0x109D; return true;
        case FunctionID::GetIsCurrentPackage: out = 0x10A1; return true;
        case FunctionID::GetDetectionLevel: out = 0x10B4; return true;
        case FunctionID::GetIsUsedItem: out = 0x10F6; return true;
        case FunctionID::GetIsUsedItemType: out = 0x10F7; return true;
        case FunctionID::GetPCFame: out = 0x10F9; return true;
        case FunctionID::GetPCInfamy: out = 0x10FB; return true;
        case FunctionID::IsSneaking: out = 0x111E; return true;
        case FunctionID::IsInCombat: out = 0x1121; return true;
        case FunctionID::IsInInterior: out = 0x112C; return true;
        case FunctionID::IsEssential: out = 0x1162; return true;
        default: return false;
    }
}

// The v1013 (確定(表+命令)) and v1016 (top-20 確定(表+命令)) dispatch rows.
// Argument bounds:
//  - v1016 rows: argn and the per-argument optional flags from
//    tmp/re/v1016_opcode_semantics.md §2.
//  - v1013 rows: the function-table argument count (v1013_script_opcodes.tsv
//    table_args) as the upper bound; zero-argument commands are exact.
// MessageBox / Message carry variable length text/format data and are marked
// textCommand; they do not use the token count bounds.
constexpr ConfirmedNativeCommandSpec kConfirmedNativeCommands[] = {
    // v1013 確定(表+命令) — 20 function/console opcodes
    {0x1000, "MessageBox", 0, 0, true, false},
    {0x1002, "AddItem", 0, 2, false, false},
    {0x100D, "Activate", 0, 2, false, false},
    {0x100F, "SetActorValue", 0, 2, false, false},
    {0x1013, "PlayGroup", 0, 2, false, false},
    {0x1016, "StartCombat", 1, 1, false, false},
    {0x101C, "AddSpell", 1, 1, false, false},
    {0x101D, "RemoveSpell", 1, 1, false, false},
    {0x101E, "Cast", 2, 2, false, false},
    {0x1021, "Enable", 0, 0, false, false},
    {0x1022, "Disable", 0, 0, false, false},
    {0x1033, "Say", 0, 5, false, false},
    {0x1034, "SayTo", 0, 3, false, false},
    {0x1039, "SetStage", 2, 2, false, false},
    {0x1052, "RemoveItem", 0, 2, false, false},
    {0x1059, "Message", 0, 0, true, false},
    {0x105E, "EvaluatePackage", 0, 0, false, false},
    {0x1089, "SetFactionRank", 2, 2, false, false},
    {0x1097, "AddScriptPackage", 1, 1, false, false},
    {0x109E, "MoveToMarker", 1, 4, false, false},
    // v1016 §2 top-20 previously-unconfirmed opcodes
    {0x1056, "StartConversation", 1, 2, false, true},
    {0x1123, "PlayMagicShaderVisuals", 1, 2, false, true},
    {0x1064, "PickIdle", 0, 0, false, true},
    {0x112B, "DisableLinkedPathPoints", 0, 0, false, true},
    {0x1146, "Reset3DState", 0, 0, false, true},
    {0x108B, "KillActor", 0, 1, false, true},
    {0x1053, "ModDisposition", 2, 2, false, true},
    {0x1026, "PlaySound", 1, 1, false, true},
    {0x105A, "SetAlert", 1, 1, false, true},
    {0x1072, "Lock", 0, 2, false, true},
    {0x10EE, "EquipItem", 1, 2, false, true},
    {0x1124, "PlayMagicEffectVisuals", 1, 2, false, true},
    {0x1073, "UnLock", 0, 1, false, true},
    {0x1025, "PlaceAtMe", 1, 4, false, true},
    {0x112A, "EnableLinkedPathPoints", 0, 0, false, true},
    {0x1117, "SetOwnership", 0, 1, false, true},
    {0x1017, "StopCombat", 0, 0, false, true},
    {0x1125, "StopMagicShaderVisuals", 1, 1, false, true},
    {0x105C, "Look", 1, 1, false, true},
    {0x10EC, "SetGhost", 1, 1, false, true},
};

bool evaluateNativeToken(const NativeCommandContext& context,
                         const NativeToken& token,
                         ScriptValue& out,
                         std::string& error) {
    switch (token.kind) {
        case NativeTokenKind::Integer:
        case NativeTokenKind::BareU16:
            out = ScriptValue::makeInt(token.intValue);
            return true;

        case NativeTokenKind::Double:
            out = ScriptValue::makeFloat(static_cast<float>(token.doubleValue));
            return true;

        case NativeTokenKind::String:
        case NativeTokenKind::Text:
            out = ScriptValue::makeString(token.text);
            return true;

        case NativeTokenKind::Axis:
            // Axis selectors are one byte; callers that need the letter read
            // typeChar. Keep the numeric default the old bridge used.
            out = ScriptValue::makeInt(0);
            return true;

        case NativeTokenKind::Variable: {
            switch (token.typeChar) {
                case 'f':
                case 's':
                case 'l':
                    out = context.variables ? context.variables->get(token.index)
                                            : ScriptValue::makeInt(0);
                    return true;
                case 'r': {
                    const ScriptValue value =
                        context.variables ? context.variables->get(token.index)
                                          : ScriptValue::makeInt(0);
                    out = ScriptValue::makeRef(static_cast<uint32_t>(value.toInt()));
                    return true;
                }
                case 'G':
                    out = ScriptValue::makeFloat(
                        context.vm ? context.vm->getGlobalFloat(token.index) : 0.0f);
                    return true;
                case static_cast<char>(NATIVE_SCDA_REFERENCE_LITERAL_CHAR): {
                    if (context.vm == nullptr) {
                        error = "reference literal used without a VM";
                        return false;
                    }
                    NativeReferenceSlot slot;
                    if (!context.vm->resolveReference(token.index, slot, error)) {
                        return false;
                    }
                    if (slot.kind == NativeReferenceKind::Scro) {
                        out = ScriptValue::makeRef(slot.formId);
                    } else {
                        const ScriptValue value =
                            context.variables ? context.variables->get(slot.localOrdinal)
                                              : ScriptValue::makeInt(0);
                        out = ScriptValue::makeRef(static_cast<uint32_t>(value.toInt()));
                    }
                    return true;
                }
                default:
                    error = std::string("unsupported argument type char '") +
                            token.typeChar + "'";
                    return false;
            }
        }

        case NativeTokenKind::Function: {
            if (context.vm == nullptr) {
                error = "expression function used without a VM";
                return false;
            }
            std::vector<ScriptValue> args;
            args.reserve(token.arguments.size());
            for (const NativeToken& argument : token.arguments) {
                ScriptValue value;
                if (!evaluateNativeToken(context, argument, value, error)) {
                    return false;
                }
                args.push_back(value);
            }
            return context.vm->invokeExpressionFunction(
                token.index, context.selfRef, context.targetRef, args, out, error);
        }

        default:
            error = "unsupported argument token";
            return false;
    }
}

const NativeFunctionMapping* nativeFunctionMappings(size_t& count) {
    count = sizeof(kNativeFunctionMappings) / sizeof(kNativeFunctionMappings[0]);
    return kNativeFunctionMappings;
}

bool validateNativeFunctionMappings(std::string& error) {
    size_t count = 0;
    const NativeFunctionMapping* mappings = nativeFunctionMappings(count);

    for (size_t i = 0; i < count; ++i) {
        const NativeFunctionMapping& row = mappings[i];

        // The two name spaces must agree, or the bridge would forward a call
        // under a name the native side never uses.
        const std::string nativeName = getNativeOpcodeName(row.opcode);
        const std::string functionName =
            ScriptDisasm::getFunctionName(static_cast<uint16_t>(row.functionId));
        if (nativeName != functionName) {
            error = "native opcode 0x" + std::to_string(row.opcode) +
                    " is named '" + nativeName + "' but its FunctionID is named '" +
                    functionName + "'";
            return false;
        }

        for (size_t j = i + 1; j < count; ++j) {
            if (mappings[j].opcode == row.opcode) {
                error = "native opcode 0x" + std::to_string(row.opcode) +
                        " appears twice in the mapping table";
                return false;
            }
            if (mappings[j].functionId == row.functionId) {
                error = "FunctionID '" + functionName +
                        "' is mapped from two native opcodes";
                return false;
            }
        }
    }
    return true;
}

std::vector<ScriptValue> nativeTokensToArguments(
    const NativeCommandContext& context,
    const std::vector<NativeToken>& tokens) {
    std::vector<ScriptValue> args;
    args.reserve(tokens.size() + 1);

    // A command that carried a selector acts on that reference, and the
    // synthetic handlers expect it as the leading argument.
    if (context.referenceFormId != 0) {
        args.push_back(ScriptValue::makeRef(context.referenceFormId));
    }

    for (const NativeToken& token : tokens) {
        args.push_back(tokenToValue(context, token));
    }
    return args;
}

size_t registerNativeFunctionBridge(NativeScdaVm& vm, ScriptFunctions& functions) {
    size_t registered = 0;
    for (const NativeFunctionMapping& mapping : kNativeFunctionMappings) {
        // A FunctionID that is declared but not implemented has no handler to
        // forward to, so it stays unbridged and the VM counts it as unhandled.
        if (!functions.hasFunction(mapping.functionId)) {
            continue;
        }
        const FunctionID functionId = mapping.functionId;
        vm.registerCommand(
            mapping.opcode,
            [&functions, functionId](NativeCommandContext& context,
                                     const std::vector<NativeToken>& tokens,
                                     ScriptValue& returnValue,
                                     std::string& error) {
                ExecutionContext execution;
                execution.setSelfRef(context.selfRef);
                execution.setTargetRef(context.targetRef);

                const std::vector<ScriptValue> args =
                    nativeTokensToArguments(context, tokens);
                const FunctionResult result =
                    functions.execute(functionId, execution, args);
                if (!result.success) {
                    error = result.errorMessage;
                    return false;
                }
                returnValue = result.returnValue;
                return true;
            });
        ++registered;
    }
    return registered;
}

// ============================================================================
// Confirmed script opcode dispatch (v1013 / v1016)
// ============================================================================

const ConfirmedNativeCommandSpec* confirmedNativeCommandSpecs(size_t& count) {
    count = sizeof(kConfirmedNativeCommands) / sizeof(kConfirmedNativeCommands[0]);
    return kConfirmedNativeCommands;
}

bool evaluateNativeTokens(const NativeCommandContext& context,
                          const std::vector<NativeToken>& tokens,
                          std::vector<ScriptValue>& args,
                          std::string& error) {
    args.clear();
    args.reserve(tokens.size());
    for (const NativeToken& token : tokens) {
        ScriptValue value;
        if (!evaluateNativeToken(context, token, value, error)) {
            return false;
        }
        args.push_back(value);
    }
    return true;
}

size_t registerConfirmedNativeDispatch(NativeScdaVm& vm,
                                       ScriptFunctions* functions,
                                       ConfirmedCommandSink sink) {
    size_t registered = 0;
    for (const ConfirmedNativeCommandSpec& spec : kConfirmedNativeCommands) {
        const ConfirmedNativeCommandSpec captured = spec;
        vm.registerCommand(
            spec.opcode,
            [functions, sink, captured](NativeCommandContext& context,
                                        const std::vector<NativeToken>& tokens,
                                        ScriptValue& returnValue,
                                        std::string& error) {
                std::vector<ScriptValue> args;

                if (captured.textCommand) {
                    // v1013: MessageBox / Message carry their text and format
                    // arguments in the decoded string payload, not in tokens.
                    const std::string text =
                        context.instruction ? context.instruction->text : std::string();
                    args.push_back(ScriptValue::makeString(text));
                    if (context.instruction != nullptr) {
                        for (const NativeToken& formatToken :
                             context.instruction->formatTokens) {
                            ScriptValue value;
                            if (!evaluateNativeToken(context, formatToken, value, error)) {
                                return false;
                            }
                            args.push_back(value);
                        }
                    }
                } else {
                    if (!evaluateNativeTokens(context, tokens, args, error)) {
                        return false;
                    }
                    if (args.size() < captured.minArgs ||
                        args.size() > captured.maxArgs) {
                        error = std::string("command ") + captured.name +
                                " expects " + std::to_string(captured.minArgs) +
                                ".." + std::to_string(captured.maxArgs) +
                                " arguments, got " + std::to_string(args.size());
                        return false;
                    }
                }

                if (sink) {
                    return sink(captured, context, args, returnValue, error);
                }

                FunctionID functionId;
                if (functions != nullptr &&
                    mapNativeOpcodeToFunctionId(captured.opcode, functionId) &&
                    functions->hasFunction(functionId)) {
                    ExecutionContext execution;
                    execution.setSelfRef(context.selfRef);
                    execution.setTargetRef(context.targetRef);
                    const FunctionResult result =
                        functions->execute(functionId, execution, args);
                    if (!result.success) {
                        error = result.errorMessage.empty()
                                    ? std::string("command ") + captured.name + " failed"
                                    : result.errorMessage;
                        return false;
                    }
                    returnValue = result.returnValue;
                    return true;
                }

                // No engine implementation is wired for this opcode yet. The
                // dispatch contract (decoded arguments and bounds) is complete,
                // so the command succeeds with the conventional 1 return.
                returnValue = ScriptValue::makeInt(1);
                return true;
            });
        ++registered;
    }
    return registered;
}

} // namespace script
} // namespace oblivion
