// DIAL / INFO condition evaluation, conversation starts and DialogMenu
// (v1015 §2..§4). Pure logic; no engine state is invented.
#include "dialogue_ai_canon.h"

#include "../script/native_scda_bridge.h"
#include "../script/native_scda_vm.h"

#include <algorithm>
#include <cmath>
#include <cstring>
#include <sstream>

namespace oblivion {
namespace dialogue {

namespace {

std::string trimName(const char* name) {
    if (!name) return {};
    size_t len = std::strlen(name);
    while (len > 0 && name[len - 1] == ' ') --len;
    return std::string(name, len);
}

std::string hexId(uint32_t id) {
    std::ostringstream out;
    out << "0x" << std::hex << id;
    return out.str();
}

}  // namespace

// ----------------------------------------------------------------------------
// §2 conditions
// ----------------------------------------------------------------------------

InfoCanUseResult evaluateInfoCanUse(
    const InfoCanUseContext& info,
    const std::vector<game::ConditionItem>& conditions,
    uint32_t referenceActorFormId,
    uint32_t compareTargetFormId,
    game::ConditionRuntime& runtime,
    const std::vector<game::ConditionItem>* secondaryConditions) {
    InfoCanUseResult out;

    // 0x530830 early exits.
    if (!info.referenceActorPresent) return out;
    if (((info.infoFormFlags >> 5) & 1u) != 0) return out;
    if (((info.infoFlags >> 2) & 1u) != 0 && info.resultScriptExecuted != 0) {
        return out;
    }

    // 0x56A510 condition list evaluation. Empty list passes (returns 1).
    const game::EvalResult res = game::evaluate_list(
        &conditions, referenceActorFormId, compareTargetFormId, runtime,
        secondaryConditions);
    out.canUse = res.passed;
    out.skipped = res.skip;
    return out;
}

// ----------------------------------------------------------------------------
// §2.3 NPC dialogue candidate query (NPC / race / faction / quest)
// ----------------------------------------------------------------------------

namespace {

class NpcDialogueConditionRuntime : public game::ConditionRuntime {
public:
    explicit NpcDialogueConditionRuntime(const NpcDialogueQueryContext& context)
        : context_(context) {}

    bool query(uint16_t index, uint32_t subject, uint32_t param1,
               uint32_t param2, float& result) override {
        const bool isNpc =
            context_.npcFormID != 0 && subject == context_.npcFormID;
        const bool isPlayer =
            context_.playerFormID != 0 && subject == context_.playerFormID;

        switch (index) {
        case 72:  // GetIsID
            result = (subject != 0 && subject == param1) ? 1.0f : 0.0f;
            return true;
        case 69:  // GetIsRace
            if (isNpc) {
                result = context_.raceFormID == param1 ? 1.0f : 0.0f;
                return true;
            }
            if (isPlayer) {
                result = context_.playerRaceFormID == param1 ? 1.0f : 0.0f;
                return true;
            }
            return false;
        case 130:  // GetPCIsRace
            if (context_.playerRaceFormID == 0) return false;
            result = context_.playerRaceFormID == param1 ? 1.0f : 0.0f;
            return true;
        case 71:  // GetInFaction
            if (isNpc) {
                result = factionRank(context_.factions, param1) >= 0 ? 1.0f : 0.0f;
                return true;
            }
            if (isPlayer) {
                result = factionRank(context_.playerFactions, param1) >= 0 ? 1.0f : 0.0f;
                return true;
            }
            return false;
        case 132:  // GetPCInFaction
            result = factionRank(context_.playerFactions, param1) >= 0 ? 1.0f : 0.0f;
            return true;
        case 73:  // GetFactionRank
            if (isNpc) {
                result = static_cast<float>(factionRank(context_.factions, param1));
                return true;
            }
            if (isPlayer) {
                result = static_cast<float>(
                    factionRank(context_.playerFactions, param1));
                return true;
            }
            return false;
        case 58:  // GetStage
            if (param1 == 0 || !context_.questStage) return false;
            result = static_cast<float>(context_.questStage(param1));
            return true;
        case 59:  // GetStageDone
            if (param1 == 0 || !context_.isStageDone) return false;
            result = context_.isStageDone(param1, static_cast<int32_t>(param2))
                         ? 1.0f
                         : 0.0f;
            return true;
        case 56:  // GetQuestRunning
            if (param1 == 0 || !context_.isQuestRunning) return false;
            result = context_.isQuestRunning(param1) ? 1.0f : 0.0f;
            return true;
        default:
            return false;
        }
    }

    float global_value(uint32_t id) override {
        return context_.globalValue ? context_.globalValue(id) : 0.0f;
    }

private:
    static int32_t factionRank(
        const std::vector<std::pair<uint32_t, int32_t>>& list,
        uint32_t formID) {
        for (const auto& entry : list) {
            if (entry.first == formID) return entry.second;
        }
        return -1;
    }

    const NpcDialogueQueryContext& context_;
};

}  // namespace

bool evaluateNpcDialogueInfoConditions(
    const std::vector<game::ConditionItem>& conditions,
    const NpcDialogueQueryContext& context) {
    NpcDialogueConditionRuntime runtime(context);
    return game::evaluate_list(&conditions, context.npcFormID,
                               context.playerFormID, runtime)
        .passed;
}

NpcDialogueQueryResult matchNpcDialogueCandidates(
    const std::vector<NpcDialogueTopicInput>& topics,
    const NpcDialogueQueryContext& context) {
    NpcDialogueQueryResult out;
    for (size_t ti = 0; ti < topics.size(); ++ti) {
        const NpcDialogueTopicInput& topic = topics[ti];
        // Dialogue menu topics are DIAL type 0 records; other DIAL types are
        // conversation/combat/persuasion/service streams started elsewhere.
        if (topic.dialogType != 0) continue;
        for (size_t ii = 0; ii < topic.infos.size(); ++ii) {
            if (evaluateNpcDialogueInfoConditions(topic.infos[ii].conditions,
                                                  context)) {
                out.matches.push_back({ti, ii});
                break;
            }
        }
    }
    return out;
}

bool ScriptFunctionConditionRuntime::conditionNameToFunctionId(
    const char* name, script::FunctionID& out) {
    const std::string n = trimName(name);
    if (n == "GetDistance") { out = script::FunctionID::GetDistance; return true; }
    if (n == "GetPos") { out = script::FunctionID::GetPos; return true; }
    if (n == "GetAngle") { out = script::FunctionID::GetAngle; return true; }
    if (n == "GetStartingPos") { out = script::FunctionID::GetStartingPos; return true; }
    if (n == "GetStartingAngle") { out = script::FunctionID::GetStartingAngle; return true; }
    if (n == "GetCurrentTime") { out = script::FunctionID::GetCurrentTime; return true; }
    if (n == "GetScale") { out = script::FunctionID::GetScale; return true; }
    if (n == "GetLineOfSight") { out = script::FunctionID::GetLineOfSight; return true; }
    if (n == "GetInSameCell") { out = script::FunctionID::GetInSameCell; return true; }
    if (n == "GetDisabled") { out = script::FunctionID::GetDisabled; return true; }
    if (n == "GetDead") { out = script::FunctionID::GetDead; return true; }
    if (n == "GetItemCount") { out = script::FunctionID::GetItemCount; return true; }
    if (n == "GetStage") { out = script::FunctionID::GetStage; return true; }
    if (n == "GetStageDone") { out = script::FunctionID::GetStageDone; return true; }
    if (n == "IsRaining") { out = script::FunctionID::IsRaining; return true; }
    if (n == "GetLockLevel") { out = script::FunctionID::GetLockLevel; return true; }
    if (n == "GetInCell") { out = script::FunctionID::GetInCell; return true; }
    if (n == "GetFactionRank") { out = script::FunctionID::GetFactionRank; return true; }
    if (n == "IsSnowing") { out = script::FunctionID::IsSnowing; return true; }
    if (n == "GetLevel") { out = script::FunctionID::GetLevel; return true; }
    if (n == "IsWeaponOut") { out = script::FunctionID::IsWeaponOut; return true; }
    if (n == "GetCurrentAIPackage") { out = script::FunctionID::GetCurrentAIPackage; return true; }
    if (n == "GetOpenState") { out = script::FunctionID::GetOpenState; return true; }
    if (n == "GetIsCurrentPackage") { out = script::FunctionID::GetIsCurrentPackage; return true; }
    if (n == "GetDetectionLevel") { out = script::FunctionID::GetDetectionLevel; return true; }
    if (n == "GetIsUsedItem") { out = script::FunctionID::GetIsUsedItem; return true; }
    if (n == "GetIsUsedItemType") { out = script::FunctionID::GetIsUsedItemType; return true; }
    if (n == "GetPCFame") { out = script::FunctionID::GetPCFame; return true; }
    if (n == "GetPCInfamy") { out = script::FunctionID::GetPCInfamy; return true; }
    if (n == "IsCellOwner") { out = script::FunctionID::IsCellOwner; return true; }
    if (n == "IsSneaking") { out = script::FunctionID::IsSneaking; return true; }
    if (n == "IsInCombat") { out = script::FunctionID::IsInCombat; return true; }
    if (n == "IsInInterior") { out = script::FunctionID::IsInInterior; return true; }
    if (n == "IsEssential") { out = script::FunctionID::IsEssential; return true; }
    return false;
}

ScriptFunctionConditionRuntime::ScriptFunctionConditionRuntime(
    script::ScriptFunctions& functions, GlobalLookup globalLookup,
    script::NativeScdaVm* vm)
    : functions_(&functions), globalLookup_(std::move(globalLookup)), vm_(vm) {}

bool ScriptFunctionConditionRuntime::query(uint16_t index, uint32_t subject,
                                           uint32_t param1, uint32_t param2,
                                           float& result) {
    const game::CondFuncEntry* entry = game::find_cond_function(index);
    if (!entry) {
        ++unsupportedQueries_;
        return false;
    }
    script::FunctionID id;
    if (!conditionNameToFunctionId(entry->name, id)) {
        ++unsupportedQueries_;
        return false;
    }

    std::vector<script::ScriptValue> args;
    if (entry->param_count >= 1) {
        args.push_back(script::ScriptValue::makeInt(static_cast<int32_t>(param1)));
    }
    if (entry->param_count >= 2) {
        args.push_back(script::ScriptValue::makeInt(static_cast<int32_t>(param2)));
    }

    // VM connection: when the bridge's native opcode has an expression
    // handler registered on the supplied VM, evaluate through the VM first.
    if (vm_ != nullptr) {
        uint16_t opcode = 0;
        if ((script::mapFunctionIdToNativeOpcode(id, opcode) ||
             script::mapConditionFunctionToNativeOpcode(id, opcode)) &&
            vm_->hasExpressionFunction(opcode)) {
            script::ScriptValue out;
            std::string error;
            if (vm_->invokeExpressionFunction(opcode, subject, 0, args, out, error)) {
                result = out.toFloat();
                ++successfulQueries_;
                return true;
            }
        }
    }

    if (!functions_->hasFunction(id)) {
        ++unsupportedQueries_;
        return false;
    }

    script::ExecutionContext ctx;
    ctx.setSelfRef(subject);
    const script::FunctionResult fr = functions_->execute(id, ctx, args);
    if (!fr.success) {
        ++unsupportedQueries_;
        return false;
    }
    result = fr.returnValue.toFloat();
    ++successfulQueries_;
    return true;
}

float ScriptFunctionConditionRuntime::global_value(uint32_t global_form_id) {
    if (vm_ != nullptr) return vm_->getGlobalFloat(global_form_id);
    if (globalLookup_) return globalLookup_(global_form_id);
    return 0.0f;
}

// ----------------------------------------------------------------------------
// §3.1 Activate
// ----------------------------------------------------------------------------

ActivateStartPlan planActivateConversationStart(const ActivateStartInput& input) {
    ActivateStartPlan plan;
    plan.menuId = 0x3F1;

    // 0x5246D4: target actor has no process.
    if (!input.targetProcessPresent) {
        plan.errorMessage = "target actor process is NULL";
        return plan;
    }

    // 0x525007-0x525009: process state getter returns 9; 0x525030 branch
    // details are not enumerated by v1015.
    if (input.targetProcessState == 9) {
        plan.state9Branch = true;
        plan.errorMessage = "process state 9 takes 0x525030 (not described in v1015)";
        return plan;
    }

    // 0x57AB00: 0x582160(0,1) +0x1c/+0x68 non-zero and 0x588BD0(0xfae) == 0.0
    // are required before the jump to 0x59ED30.
    if (!input.dialogueAvailable || input.uiValueFae != 0.0f) {
        plan.errorMessage = "0x57AB00 dialogue condition false";
        return plan;
    }

    plan.started = true;
    plan.actorFlag112Set = true;       // 0x59ED72 / 0x59ED99
    plan.endedCurrentPackage = true;   // 0x59EDA2
    plan.playerVtable234Called = true; // 0x59EDAF
    plan.actorVtable2F4Called = true;  // 0x59EDCE
    plan.menuRequested = true;

    if (!input.menuExists) {
        plan.menuCreated = true;       // 0x590420
        plan.menuXmlPath = "Data\\Menus\\Dialog\\dialog_menu.xml";
    }
    plan.menuInitOk = input.menuInitSucceeds;  // 0x59D8A0
    if (!input.menuInitSucceeds) {
        plan.started = false;
        plan.errorMessage =
            "Dialogue Menu Creation Failed... Are your menu and art resources up to date?";
    }
    return plan;
}

// ----------------------------------------------------------------------------
// §3.2 AI DialoguePackage
// ----------------------------------------------------------------------------

AiDialogueStartPlan planAiDialoguePackageStart(const AiDialogueStartInput& input) {
    AiDialogueStartPlan plan;
    plan.dialoguePackageType = 0x12;
    plan.packageFlagsAfterOr6 = 6;

    // 0x60EF09 / 0x60EF1C: both 0x659A00 calls must return 0 to proceed.
    if (!input.gate659A00FirstZero || !input.gate659A00SecondZero) {
        plan.errorMessage = "0x659A00 gate returned non-zero";
        return plan;
    }

    // 0x60EF??: target vtable+0x18C must be 0, 4 or 9.
    const int t = input.targetVtable18C;
    if (t != 0 && t != 4 && t != 9) {
        plan.errorMessage = "target vtable+0x18C rejected";
        return plan;
    }

    // The runtime DialoguePackage is created only for non-player targets.
    if (input.targetIsPlayer) {
        plan.errorMessage = "target is the player";
        return plan;
    }

    plan.started = true;
    plan.createdDialoguePackage = true; // 0x625D80, vtable 0xA7151C
    plan.setOnActorProcess = true;      // 0x5F1590
    plan.ranResponseChain = true;       // 0x6B7420 -> 0x52F830

    if (input.topicProvided && input.requestedTopicFormID != 0) {
        plan.initialTopicFormID = input.requestedTopicFormID;
    } else {
        plan.initialTopicFormID = 0xD2; // HELLO
        if (!input.helloDialogExists) {
            plan.errorMessage = "HELLO DIAL 0xD2 missing (0x52FA20)";
        }
    }
    return plan;
}

// ----------------------------------------------------------------------------
// §3.3 auto greeting
// ----------------------------------------------------------------------------

AutoGreetingResult evaluateAutoGreeting(const AutoGreetingInput& input) {
    AutoGreetingResult out;
    switch (input.variant) {
        case AutoGreetingVariant::AiGreetingDistanceDoubled:
            out.variantVA = 0x62A0E0;
            out.usedDoubleDistance = true;
            out.threshold = 2.0f * input.fAIMinGreetingDistance;
            out.extraGatePassed = true;
            out.distanceCheckPassed = input.distance <= out.threshold;
            out.greet = out.distanceCheckPassed;
            out.actionVA = 0x57ACC0;
            break;
        case AutoGreetingVariant::GreetingSingleDistance:
            out.variantVA = 0x603CA0;
            out.usedDoubleDistance = false;
            out.threshold = input.fAIMinGreetingDistance;
            out.extraGatePassed = input.extraGate; // 0x6605A0(player) == 0
            out.distanceCheckPassed = input.distance <= out.threshold;
            out.greet = out.distanceCheckPassed && out.extraGatePassed;
            out.actionVA = 0; // v1015 does not name the downstream call
            break;
        case AutoGreetingVariant::NameGreetingDistanceDoubled:
            out.variantVA = 0x62A660;
            out.usedDoubleDistance = true;
            out.threshold = 2.0f * input.fAIMinGreetingDistance;
            out.extraGatePassed = input.extraGate; // 0x579400 true
            out.distanceCheckPassed = input.distance <= out.threshold;
            out.greet = out.distanceCheckPassed && out.extraGatePassed;
            out.actionVA = 0x98208B; // 0x4DA2A0 name -> 0x98208B
            break;
    }
    return out;
}

// ----------------------------------------------------------------------------
// §3.4 script StartConversation
// ----------------------------------------------------------------------------

ScriptStartConversationPlan planScriptStartConversation(
    const ScriptStartConversationInput& input) {
    ScriptStartConversationPlan plan;

    if (!input.argumentGatePassed) {
        plan.errorMessage = "0x4FAE80 argument gate failed";
        return plan;
    }
    if (input.speakerFormFlagsBit11 || input.targetFormFlagsBit11) {
        plan.errorMessage = "Form flags bit11 set";
        return plan;
    }
    if (input.targetVtable18C == 9) {
        plan.errorMessage = "target vtable+0x18C is 9";
        return plan;
    }
    if (!input.targetVtable2F4Accepted) {
        plan.errorMessage = "target vtable+0x2F4 rejected";
        return plan;
    }
    if (input.targetIsPlayer) {
        plan.errorMessage = "target is the player";
        return plan;
    }
    if (input.selfEqualsTarget) {
        plan.errorMessage = "self equals target";
        return plan;
    }

    if (input.hasExistingPackageBit11 && input.existingPackageEndCheckTrue) {
        plan.oldPackageBit11Ended = true;  // 0x5660A0 path
    }
    if (!input.targetPackageFound) {
        plan.errorMessage = "0x5E0380 transition package not found";
        return plan;
    }

    plan.started = true;
    plan.forcedPackageSwitch = true;   // 0x5F1590
    plan.processVtable188Called = true;
    return plan;
}

// ----------------------------------------------------------------------------
// §4.1 candidate generation
// ----------------------------------------------------------------------------

ResolvedInfoCandidate resolveTopicInfoCandidates(
    TopicResolveView& topic, uint32_t referenceActorFormId,
    uint32_t compareTargetFormId, game::ConditionRuntime& runtime,
    TopicResolver& resolver) {
    // v1015 §4.1 未実装範囲 (no guessing):
    //  - 0x52F1A3-0x52F1F5: INFO+0x30 (TCLF side) previous-info / reference
    //    match filter is NOT applied here.
    //  - 0x52F206-0x52F23A: additional match filter (INFO+0x30 element +0xC,
    //    quest+0x3c bit4) is NOT applied here.
    //  - 0x530830 0x5308A5/0x5308BD reference-actor condition lists (+0x50/
    //    +0x54) are NOT modeled; only INFO+0x18 conditions are evaluated.
    // The candidate order / quest-running check / TopicResolver bit1+bit5
    // semantics are the implemented part of the scan.
    ResolvedInfoCandidate out;

    TopicResolveInput input;
    input.disabled = ((topic.dialFormFlags >> 5) & 1u) != 0;
    input.conversationType = topic.conversationType;
    input.recursionGuard = topic.recursionGuard;
    input.allowRecursivePass = topic.allowRecursivePass;

    std::vector<std::pair<size_t, size_t>> positions;
    for (size_t gi = 0; gi < topic.groups.size(); ++gi) {
        const QuestGroupView& group = topic.groups[gi];
        if (!group.questRunning) continue; // TESQuest+0x3c bit0
        for (size_t ii = 0; ii < group.infos.size(); ++ii) {
            const InfoCandidateView& info = group.infos[ii];
            InfoCanUseContext ctx;
            // 0x530830 checks param_3 (reference actor) for NULL first; a zero
            // FormID is the null reference in this port.
            ctx.referenceActorPresent = (referenceActorFormId != 0);
            ctx.infoFormFlags = info.formFlags;
            ctx.infoFlags = info.infoFlags;
            ctx.resultScriptExecuted = info.resultScriptExecuted;

            const InfoCanUseResult can = evaluateInfoCanUse(
                ctx, info.conditions, referenceActorFormId,
                compareTargetFormId, runtime);

            TopicCandidate candidate;
            candidate.formID = info.infoFormID;
            candidate.canUse = can.canUse;
            candidate.alternate = (info.infoFlags & 0x02u) != 0;     // +0x25 bit1
            candidate.priorityStop = (info.infoFlags & 0x20u) != 0;  // +0x25 bit5
            input.candidates.push_back(candidate);
            positions.emplace_back(gi, ii);
        }
    }

    const TopicResolveResult res = resolver.resolve(input);
    out.deferredCount = res.deferredCount;
    out.priorityStopTriggered = res.priorityStopTriggered;
    out.usedRecursion = res.usedRecursion;
    if (res.selectedIndex >= 0 &&
        static_cast<size_t>(res.selectedIndex) < positions.size()) {
        out.found = true;
        out.groupIndex = positions[static_cast<size_t>(res.selectedIndex)].first;
        out.infoIndex = positions[static_cast<size_t>(res.selectedIndex)].second;
    }
    return out;
}

// ----------------------------------------------------------------------------
// §3.2 / §4.3 response chain
// ----------------------------------------------------------------------------

ConversationChainSession::ConversationChainSession() : rng_(1) {
    resolver_.setSeed(1);
}

void ConversationChainSession::setSeed(uint32_t seed) {
    rng_.seed(seed);
    resolver_.setSeed(seed);
}

void ConversationChainSession::addTopic(TopicResolveView topic) {
    const uint32_t id = topic.dialFormID;
    topics_[id] = std::move(topic);
}

const TopicResolveView* ConversationChainSession::findTopic(
    uint32_t dialFormID) const {
    const auto it = topics_.find(dialFormID);
    return it == topics_.end() ? nullptr : &it->second;
}

TopicResolveView* ConversationChainSession::findTopic(uint32_t dialFormID) {
    const auto it = topics_.find(dialFormID);
    return it == topics_.end() ? nullptr : &it->second;
}

ConversationChainResult ConversationChainSession::run(
    uint32_t initialTopicFormID, uint32_t speakerFormID,
    uint32_t listenerFormID, uint32_t referenceActorFormId,
    uint32_t compareTargetFormId, game::ConditionRuntime& runtime,
    const ConversationCallbacks& callbacks) {
    ConversationChainResult result;
    result.finalSpeakerFormID = speakerFormID;
    result.finalListenerFormID = listenerFormID;

    uint32_t topic = initialTopicFormID;
    if (topic == 0) {
        topic = 0xD2;  // HELLO
        if (findTopic(topic) == nullptr) {
            result.noResponseFailure = true;
            result.initialTopicFormID = topic;
            result.debugLog.push_back(
                "------NEW CONVERSATION CREATED: no HELLO 0xD2------");
            return result;
        }
    }
    result.started = true;
    result.initialTopicFormID = topic;

    uint32_t speaker = speakerFormID;
    uint32_t listener = listenerFormID;
    bool goodbyeTried = false;

    for (int iter = 0; iter < 100; ++iter) {
        result.iterations = iter + 1;

        TopicResolveView* tv = findTopic(topic);
        ResolvedInfoCandidate sel;
        if (tv) {
            sel = resolveTopicInfoCandidates(*tv, referenceActorFormId,
                                             compareTargetFormId, runtime,
                                             resolver_);
            // 0x52F91B: retry the same topic once when 0x52F790 returned 0.
            if (!sel.found) {
                sel = resolveTopicInfoCandidates(*tv, referenceActorFormId,
                                                 compareTargetFormId, runtime,
                                                 resolver_);
            }
        }

        if (!sel.found && !goodbyeTried) {
            // 0x52F92C: GOODBYE 0xD4 fallback.
            goodbyeTried = true;
            TopicResolveView* good = findTopic(0xD4);
            if (good) {
                sel = resolveTopicInfoCandidates(*good, referenceActorFormId,
                                                 compareTargetFormId, runtime,
                                                 resolver_);
                if (sel.found) {
                    tv = good;
                    topic = 0xD4;
                    result.usedGoodbyeFallback = true;
                }
            }
        }

        if (!sel.found || tv == nullptr) {
            result.noResponseFailure = true;
            result.debugLog.push_back(
                "Item " + std::to_string(result.responses.size() + 1) +
                ": " + hexId(speaker) + " has no response!");
            break;
        }

        InfoCandidateView& info =
            tv->groups[sel.groupIndex].infos[sel.infoIndex];

        ConversationResponse response;
        response.infoFormID = info.infoFormID;
        response.topicFormID = topic;
        response.responseText = info.responseText;
        response.speakerFormID = speaker;
        response.listenerFormID = listener;

        // 0x52F95C-0x52F965: INFO+0x25 bit3 runs 0x531470 -> 0x4FBE00.
        if ((info.infoFlags & 0x08u) != 0) {
            response.resultScriptRan = true;
            bool scriptOk = true;
            if (callbacks.runResultScript) {
                scriptOk = callbacks.runResultScript(info);
            }
            response.resultScriptReturnedFalse = !scriptOk;

            // 0x5314AC-0x5314C8: INFO+0x25 bit4 clear sets INFO+0x22 = 1
            // and calls vtable+0x40(0x10000000).
            if ((info.infoFlags & 0x10u) == 0) {
                info.resultScriptExecuted = 1;
                response.resultScriptByte22Set = true;
                if (callbacks.onInfoVtable40) {
                    callbacks.onInfoVtable40(info, 0x10000000u);
                    response.infoVtable40Called = true;
                }
            }
        }

        result.responses.push_back(response);
        result.debugLog.push_back(
            "Item " + std::to_string(result.responses.size()) + ": " +
            hexId(speaker) + " says '" + info.responseText + "'");

        // 0x52F981-0x52F9DE: TCLT list (+8 side of INFO+0x30), count
        // non-zero entries, pick rand()%count + 1 (one-based).
        std::vector<uint32_t> choices;
        choices.reserve(info.tclt.size());
        for (uint32_t id : info.tclt) {
            if (id != 0) choices.push_back(id);
        }
        if (choices.empty()) {
            result.finalTopicFormID = 0;
            result.finalSpeakerFormID = speaker;
            result.finalListenerFormID = listener;
            break;
        }
        const uint32_t draw =
            static_cast<uint32_t>(rng_()) % static_cast<uint32_t>(choices.size()) + 1;
        const uint32_t nextTopic = choices[draw - 1];

        // 0x52F9E3: INFO+0x24 nextSpeaker: 0 swaps, 2 swaps on rand()&1.
        if (info.nextSpeaker == 0) {
            std::swap(speaker, listener);
        } else if (info.nextSpeaker == 2) {
            if ((static_cast<uint32_t>(rng_()) & 1u) != 0) {
                std::swap(speaker, listener);
            }
        }

        result.finalTopicFormID = nextTopic;
        result.finalSpeakerFormID = speaker;
        result.finalListenerFormID = listener;
        topic = nextTopic;
    }

    result.finalSpeakerFormID = speaker;
    result.finalListenerFormID = listener;
    return result;
}

// ----------------------------------------------------------------------------
// §4.2 / §4.3 DialogMenu
// ----------------------------------------------------------------------------

DialogMenuState openDialogMenu(uint32_t partnerFormID,
                               std::vector<DialogMenuRow> rows,
                               bool menuExists,
                               bool menuInitSucceeds) {
    DialogMenuState state;
    state.menuId = 0x3F1;
    state.partnerFormID = partnerFormID;  // 0x59ED30 menu+0x18

    if (!menuExists) {
        state.created = true;             // 0x590420
        state.createdXmlPath = "Data\\Menus\\Dialog\\dialog_menu.xml";
    }
    state.initOk = menuInitSucceeds;      // 0x59D8A0
    if (!menuInitSucceeds) {
        state.errorMessage =
            "Dialogue Menu Creation Failed... Are your menu and art resources up to date?";
        state.visible = false;
        state.exists = false;
        return state;
    }

    state.exists = true;
    state.visible = true;
    state.rows = std::move(rows);
    state.selectedRow = state.rows.empty() ? -1 : 0;
    return state;
}

void showDialogResponse(DialogMenuState& state, const std::string& text,
                        bool hasText) {
    // 0x59EAA0: 0x58CEB0(0xFA1, 1.0) at entry.
    state.subtitleAlphaFA1 = 1.0f;
    if (hasText) {
        state.textBoxText = text;
        state.menuFlags80 = 2;            // menu+0x80 = 2
        state.menuValue84 = 0.0f;         // menu+0x84 = 0.0
        state.subtitleAlphaFA1 =
            state.dialogueSubtitles ? 1.0f : 2.0f;  // bDialogueSubtitles
        state.textBoxVisible = true;
        state.visible = true;
        // 0x58CED0(0xFDE, text) is represented by textBoxText; the closing
        // 0x58CEB0(0xFA1, 1.0) re-asserts the subtitle trait.
        state.subtitleAlphaFA1 = 1.0f;
    } else {
        state.textBoxText.clear();
        state.textBoxVisible = false;
        state.menuFlags80 = 1;            // 0x59E2B0(1)
        state.menuValue84 = 0.0f;         // 0x59EA10(1, 0)
    }
}

void rebuildDialogMenu(DialogMenuState& state, const std::string& responseText,
                       bool hasResponseText) {
    // 0x59EB90: set textbox from 0x6B85B0 response, advance line, reset
    // selection (0x6B8560), set 0xFA1 / 0xFDE, rebuild rows.
    if (hasResponseText) {
        state.textBoxText = responseText;
        state.textBoxVisible = true;
    }
    state.selectedRow = -1;
    state.subtitleAlphaFA1 = 1.0f;
    state.visible = true;
}

void selectDialogMenuRow(DialogMenuState& state, int row) {
    if (row < 0 || row >= static_cast<int>(state.rows.size())) {
        state.selectedRow = -1;
        return;
    }
    state.selectedRow = row;
}

DialogButtonResult handleDialogMenuButton(
    int id, DialogMenuState& state, const DialogButtonCallbacks& callbacks) {
    DialogButtonResult result;
    result.id = id;

    if (id >= 0x64) {
        // 0x59F023: retrieve 0x588C10(0xFDE) text, test current row INFO
        // +0x25 bit0, set menu+0x88 / global 0xB3B294, rebuild 0x59EB90.
        result.handled = true;
        result.text = state.textBoxText;
        const bool rowValid =
            state.selectedRow >= 0 &&
            state.selectedRow < static_cast<int>(state.rows.size());
        if (rowValid && state.rows[state.selectedRow].infoChoiceBit0) {
            state.menuFlag88 = true;
            state.globalB3B294 = state.rows[state.selectedRow].infoFormID;
            result.menuFlag88Set = true;
            result.selectedInfoFormID = state.rows[state.selectedRow].infoFormID;
        }
        rebuildDialogMenu(state, state.textBoxText, !state.textBoxText.empty());
        result.rebuilt = true;
        return result;
    }

    if (id == 4) {
        // 0x59F0DB: 0x5EF930 then rebuild 0x59EB90.
        result.handled = true;
        if (callbacks.call5EF930) callbacks.call5EF930();
        rebuildDialogMenu(state, state.textBoxText, !state.textBoxText.empty());
        result.rebuilt = true;
        return result;
    }

    if (id == 7) {
        // 0x59F0F1: open PersuasionMenu 0xFDD.
        result.handled = true;
        if (callbacks.openPersuasionMenu) callbacks.openPersuasionMenu();
        state.persuasionOpened = true;
        result.openedPersuasion = true;
        return result;
    }

    if (id == 8 || id == 9 || id == 0xC) {
        // 0x59F171 / 0x59F2BD / 0x59F3A2: 0x52ED50(5,0) -> 0x52F790.
        result.handled = true;
        SelectedTopicResolution sel;
        if (callbacks.resolveSelectedTopic) {
            sel = callbacks.resolveSelectedTopic();
        }
        if (sel.found) {
            showDialogResponse(state, sel.text, true);
            result.responseShown = true;
            result.text = sel.text;
            result.selectedInfoFormID = sel.infoFormID;
            if (id == 9) {
                state.globalB131F8 = 2; // 0x59F2F5
            }
        } else {
            if (callbacks.openPersuasionMenu) callbacks.openPersuasionMenu();
            state.persuasionOpened = true;
            result.fallbackFDD = true;
            result.openedPersuasion = true;
        }
        return result;
    }

    return result;
}

// ----------------------------------------------------------------------------
// Verification console (port addition; not an original console command)
// ----------------------------------------------------------------------------

std::string runDialogueAiVerificationConsole(const std::string& commandLine) {
    std::istringstream in(commandLine);
    std::string cmd;
    in >> cmd;
    std::ostringstream out;

    if (cmd.empty() || cmd == "help") {
        return "usage: dialogueai <activate|package|greet|script|choose|info> [args]";
    }

    if (cmd == "activate") {
        ActivateStartInput input;
        input.targetProcessPresent = true;
        input.dialogueAvailable = true;
        input.uiValueFae = 0.0f;
        input.menuExists = false;
        input.menuInitSucceeds = true;
        std::string mode;
        in >> mode;
        if (mode == "null") input.targetProcessPresent = false;
        else if (mode == "state9") input.targetProcessState = 9;
        else if (mode == "ui") input.uiValueFae = 1.0f;
        else if (mode == "noinit") input.menuInitSucceeds = false;

        const ActivateStartPlan p = planActivateConversationStart(input);
        out << "activate started=" << (p.started ? 1 : 0)
            << " state9=" << (p.state9Branch ? 1 : 0)
            << " menuId=" << p.menuId
            << " menuCreated=" << (p.menuCreated ? 1 : 0)
            << " xml=" << (p.menuXmlPath.empty() ? "-" : p.menuXmlPath)
            << " initOk=" << (p.menuInitOk ? 1 : 0);
        if (!p.errorMessage.empty()) out << " error=" << p.errorMessage;
        return out.str();
    }

    if (cmd == "package") {
        AiDialogueStartInput input;
        input.gate659A00FirstZero = true;
        input.gate659A00SecondZero = true;
        input.targetVtable18C = 0;
        std::string topicToken;
        if (in >> topicToken) {
            try {
                const uint32_t topic = static_cast<uint32_t>(std::stoul(topicToken, nullptr, 0));
                input.topicProvided = topic != 0;
                input.requestedTopicFormID = topic;
            } catch (...) {
                // ignore malformed verification argument
            }
        }
        const AiDialogueStartPlan p = planAiDialoguePackageStart(input);
        out << "package started=" << (p.started ? 1 : 0)
            << " created=" << (p.createdDialoguePackage ? 1 : 0)
            << " type=0x" << std::hex << static_cast<int>(p.dialoguePackageType)
            << std::dec << " flagsOr6=" << p.packageFlagsAfterOr6
            << " topic=0x" << std::hex << p.initialTopicFormID << std::dec;
        if (!p.errorMessage.empty()) out << " error=" << p.errorMessage;
        return out.str();
    }

    if (cmd == "greet") {
        float distance = 100.0f;
        float minDist = 150.0f;
        in >> distance;
        if (!(in >> minDist)) minDist = 150.0f;
        AutoGreetingInput input;
        input.distance = distance;
        input.fAIMinGreetingDistance = minDist;
        out << "greet distance=" << distance << " min=" << minDist;
        for (int v = 0; v < 3; ++v) {
            input.variant = static_cast<AutoGreetingVariant>(v);
            input.extraGate = true;
            const AutoGreetingResult r = evaluateAutoGreeting(input);
            out << " v" << v << "=" << (r.greet ? 1 : 0)
                << "/thr=" << r.threshold;
        }
        return out.str();
    }

    if (cmd == "script") {
        ScriptStartConversationInput input;
        input.argumentGatePassed = true;
        input.targetVtable18C = 0;
        input.targetVtable2F4Accepted = true;
        input.targetPackageFound = true;
        std::string mode;
        in >> mode;
        if (mode == "gate") input.argumentGatePassed = false;
        else if (mode == "bit11") input.speakerFormFlagsBit11 = true;
        else if (mode == "18c") input.targetVtable18C = 9;
        const ScriptStartConversationPlan p = planScriptStartConversation(input);
        out << "script started=" << (p.started ? 1 : 0)
            << " forcedSwitch=" << (p.forcedPackageSwitch ? 1 : 0)
            << " v188=" << (p.processVtable188Called ? 1 : 0);
        if (!p.errorMessage.empty()) out << " error=" << p.errorMessage;
        return out.str();
    }

    if (cmd == "choose") {
        int id = 8;
        in >> id;
        std::string mode;
        in >> mode;
        static DialogMenuState menu;
        if (!menu.exists) {
            DialogMenuRow row;
            row.infoFormID = 0x00001234;
            row.topicFormID = 0x000000D2;
            row.text = "verification choice";
            row.infoChoiceBit0 = true;
            menu = openDialogMenu(0x00000014, {row}, false, true);
            selectDialogMenuRow(menu, 0);
            menu.textBoxText = "verification prompt";
        }
        DialogButtonCallbacks cb;
        cb.resolveSelectedTopic = [mode]() {
            SelectedTopicResolution sel;
            sel.found = mode != "fail";
            sel.infoFormID = 0x00005678;
            sel.topicFormID = 0x000000D2;
            sel.text = "verification response";
            return sel;
        };
        const DialogButtonResult r = handleDialogMenuButton(id, menu, cb);
        out << "choose id=" << r.id
            << " handled=" << (r.handled ? 1 : 0)
            << " rebuilt=" << (r.rebuilt ? 1 : 0)
            << " shown=" << (r.responseShown ? 1 : 0)
            << " fallback=" << (r.fallbackFDD ? 1 : 0)
            << " flag88=" << (menu.menuFlag88 ? 1 : 0)
            << " globalB3B294=0x" << std::hex << menu.globalB3B294
            << " globalB131F8=" << std::dec << menu.globalB131F8;
        return out.str();
    }

    if (cmd == "info") {
        // Synthetic 0x530830 check: empty condition list passes.
        InfoCanUseContext ctx;
        ctx.referenceActorPresent = true;
        struct NullRuntime : game::ConditionRuntime {
            bool query(uint16_t, uint32_t, uint32_t, uint32_t, float&) override {
                return false;
            }
            float global_value(uint32_t) override { return 0.0f; }
        } rt;
        const InfoCanUseResult r =
            evaluateInfoCanUse(ctx, {}, 0x00000014, 0, rt);
        out << "info canUse=" << (r.canUse ? 1 : 0)
            << " skipped=" << (r.skipped ? 1 : 0);
        return out.str();
    }

    return "dialogueai: unknown command '" + cmd + "'";
}

}  // namespace dialogue
}  // namespace oblivion
