#include "dialogue_ai_tests.h"

#include "../dialogue/dialogue_ai_canon.h"
#include "../dialogue/dialogue_topic_result.h"
#include "../game/npc_manager.h"
#include "../game/player.h"
#include "../game/quest_manager.h"
#include "../quest/quest_flow_controller.h"
#include "../script/script_manager.h"

#include <chrono>
#include <cmath>
#include <cstdint>
#include <cstring>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <vector>

namespace oblivion {
namespace dialogue {

namespace {

using game::ConditionItem;
using game::ConditionRuntime;

double nowMs() {
    static const auto start = std::chrono::steady_clock::now();
    const auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(now - start).count();
}

uint32_t floatBits(float f) {
    uint32_t u = 0;
    std::memcpy(&u, &f, sizeof(u));
    return u;
}

ConditionItem makeItem(uint16_t functionIndex, uint32_t comparisonBits,
                       uint8_t flag = 0) {
    ConditionItem item;
    item.flag = flag;
    item.comparison_value = comparisonBits;
    item.function_index = functionIndex;
    return item;
}

// Deterministic runtime for tests that only need a condition verdict.
class FakeRuntime : public ConditionRuntime {
public:
    bool query(uint16_t index, uint32_t, uint32_t, uint32_t,
               float& result) override {
        ++queries;
        last_index = index;
        const auto it = results.find(index);
        result = (it != results.end()) ? it->second : default_result;
        return !unsupported.count(index);
    }
    float global_value(uint32_t id) override {
        const auto it = globals.find(id);
        return it != globals.end() ? it->second : 0.0f;
    }

    std::map<uint16_t, float> results;
    std::set<uint16_t> unsupported;
    std::map<uint32_t, float> globals;
    float default_result = 0.0f;
    int queries = 0;
    uint16_t last_index = 0;
};

InfoCandidateView makeInfo(uint32_t formID, uint8_t infoFlags = 0,
                           uint8_t nextSpeaker = 0) {
    InfoCandidateView info;
    info.infoFormID = formID;
    info.infoFlags = infoFlags;
    info.nextSpeaker = nextSpeaker;
    return info;
}

TopicResolveView makeTopic(uint32_t dialFormID) {
    TopicResolveView topic;
    topic.dialFormID = dialFormID;
    return topic;
}

QuestGroupView makeGroup(uint32_t questFormID, bool running) {
    QuestGroupView g;
    g.questFormID = questFormID;
    g.questRunning = running;
    return g;
}

void appendU16le(std::vector<uint8_t>& out, uint16_t value) {
    out.push_back(static_cast<uint8_t>(value & 0xFF));
    out.push_back(static_cast<uint8_t>((value >> 8) & 0xFF));
}

void appendU32le(std::vector<uint8_t>& out, uint32_t value) {
    for (int i = 0; i < 4; ++i) {
        out.push_back(static_cast<uint8_t>((value >> (8 * i)) & 0xFF));
    }
}

void appendNativeInstruction(std::vector<uint8_t>& out, uint16_t opcode,
                             const std::vector<uint8_t>& payload) {
    appendU16le(out, opcode);
    appendU16le(out, static_cast<uint16_t>(payload.size()));
    out.insert(out.end(), payload.begin(), payload.end());
}

// Real INFO result scripts address their SCRO references with 1-based 'r'
// tokens (v1013 §3.1/§4): SetStage SE32 190 = [0x1039]['r' 1]['n' 190].
std::vector<uint8_t> makeResultScriptSetStage(uint32_t stage) {
    std::vector<uint8_t> payload;
    appendU16le(payload, 2);  // argc
    payload.push_back('r');
    appendU16le(payload, 1);  // SCRO slot 1
    payload.push_back('n');
    appendU32le(payload, stage);
    std::vector<uint8_t> code;
    appendNativeInstruction(code, 0x1039, payload);
    return code;
}

// A successful result script that never calls SetStage (negative control).
std::vector<uint8_t> makeResultScriptSetLocal() {
    std::vector<uint8_t> payload;
    payload.push_back('f');
    appendU16le(payload, 1);
    appendU16le(payload, 3);  // expression length: 0x20 separator + "10"
    payload.push_back(0x20);
    payload.push_back('1');
    payload.push_back('0');
    std::vector<uint8_t> code;
    appendNativeInstruction(code, 0x0015, payload);
    return code;
}

QuestRecord makeTopicResultQuestRecord(uint32_t questFormID) {
    QuestRecord rec;
    rec.formID = questFormID;
    rec.fullName = "Topic Result Quest";
    rec.iconPath = "Quests\\iconSEMisc.dds";
    QuestStageEntry stage;
    stage.stageIndex = 10;
    QuestStageBlock block;
    block.scriptIndex = 0;
    block.qsdtFlags = 0x00;
    block.hasCnam = true;
    block.logText = "Stage ten journal";
    stage.blocks.push_back(block);
    rec.stages.push_back(stage);
    return rec;
}

}  // namespace

int DialogueAiTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int DialogueAiTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string DialogueAiTests::getSummary() const {
    return std::to_string(getPassCount()) + "/" + std::to_string(results.size()) +
           " passed";
}

void DialogueAiTests::record(const std::string& name, bool passed,
                             const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
    std::cout << "[DialogueAiTests] " << (passed ? "PASS" : "FAIL") << " "
              << name;
    if (!msg.empty()) std::cout << " - " << msg;
    std::cout << " (" << ms << " ms)" << std::endl;
}

bool DialogueAiTests::runAllTests() {
    results.clear();
    testInfoCanUseEarlyExits();
    testScriptRuntimeCondition();
    testScriptRuntimeUnsupportedSkip();
    testScriptRuntimeGlobalCompare();
    testStartActivatePaths();
    testStartAiPackagePaths();
    testStartAutoGreeting();
    testStartScriptPaths();
    testTopicCandidatesAndConditions();
    testTopicCandidatesDeferredAndStop();
    testNpcDialogueCandidateQuery();
    testConversationChainTcltSpeakerScript();
    testConversationChainGoodbyeFallback();
    testDialogMenuStateAndButtons();
    testVerificationConsole();
    testDialogueTopicResultScriptedFlow();
    testDialogueTopicResultWithoutScript();
    testDialogueTopicResultNegativeControls();
    std::cout << "[DialogueAiTests] Completed: " << getPassCount() << " passed, "
              << getFailCount() << " failed" << std::endl;
    return getFailCount() == 0;
}

void DialogueAiTests::testInfoCanUseEarlyExits() {
    const double t0 = nowMs();
    FakeRuntime rt;
    InfoCanUseContext ctx;
    ctx.referenceActorPresent = true;

    bool ok = evaluateInfoCanUse(ctx, {}, 0x1234, 0, rt).canUse;

    InfoCanUseContext nullRef = ctx;
    nullRef.referenceActorPresent = false;
    ok = ok && !evaluateInfoCanUse(nullRef, {}, 0x1234, 0, rt).canUse;

    InfoCanUseContext deleted = ctx;
    deleted.infoFormFlags = (1u << 5);
    ok = ok && !evaluateInfoCanUse(deleted, {}, 0x1234, 0, rt).canUse;

    InfoCanUseContext bit2 = ctx;
    bit2.infoFlags = (1u << 2);
    bit2.resultScriptExecuted = 0;
    ok = ok && evaluateInfoCanUse(bit2, {}, 0x1234, 0, rt).canUse;
    bit2.resultScriptExecuted = 1;
    ok = ok && !evaluateInfoCanUse(bit2, {}, 0x1234, 0, rt).canUse;

    record("info_can_use_early_exits", ok,
           ok ? "empty list + 0x530830 early exits"
              : "0x530830 predicate mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testScriptRuntimeCondition() {
    const double t0 = nowMs();
    script::ScriptFunctions funcs;
    ScriptFunctionConditionRuntime rt(funcs);

    // Condition table idx 18 GetCurrentTime (0 args) -> 12.0 in ScriptFunctions.
    ConditionItem eq12 = makeItem(18, floatBits(12.0f), 0);
    InfoCanUseContext ctx;
    ctx.referenceActorPresent = true;
    const InfoCanUseResult pass =
        evaluateInfoCanUse(ctx, {eq12}, 0x1234, 0, rt);

    ConditionItem eq13 = makeItem(18, floatBits(13.0f), 0);
    const InfoCanUseResult fail =
        evaluateInfoCanUse(ctx, {eq13}, 0x1234, 0, rt);

    const bool ok = pass.canUse && !fail.canUse &&
                    rt.successfulQueries() == 2 && rt.unsupportedQueries() == 0;
    record("script_runtime_condition", ok,
           ok ? "GetCurrentTime via ScriptFunctions"
              : "script condition bridge mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testScriptRuntimeUnsupportedSkip() {
    const double t0 = nowMs();
    script::ScriptFunctions funcs;
    ScriptFunctionConditionRuntime rt(funcs);

    // idx 72 GetIsID is a real condition row but has no FunctionID match.
    ConditionItem isId = makeItem(72, floatBits(1.0f), 0);
    InfoCanUseContext ctx;
    ctx.referenceActorPresent = true;
    const InfoCanUseResult res =
        evaluateInfoCanUse(ctx, {isId}, 0x1234, 0, rt);
    const bool ok = !res.canUse && res.skipped && rt.unsupportedQueries() == 1;
    record("script_runtime_unsupported_skip", ok,
           ok ? "unmapped condition row reports skip"
              : "unsupported row was not skipped",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testScriptRuntimeGlobalCompare() {
    const double t0 = nowMs();
    script::ScriptFunctions funcs;
    float globalValue = 11.0f;
    ScriptFunctionConditionRuntime rt(
        funcs, [&globalValue](uint32_t) { return globalValue; });

    // flag bit2 uses a TESGlobal for the right operand; op bits5-7 = 2 (>).
    const uint8_t flag = static_cast<uint8_t>((1u << 2) | (2u << 5));
    ConditionItem gt = makeItem(18, 0x00000ABC, flag);
    InfoCanUseContext ctx;
    ctx.referenceActorPresent = true;

    const bool pass = evaluateInfoCanUse(ctx, {gt}, 0x1234, 0, rt).canUse;
    globalValue = 12.0f;
    const bool fail = evaluateInfoCanUse(ctx, {gt}, 0x1234, 0, rt).canUse;
    const bool ok = pass && !fail;
    record("script_runtime_global_compare", ok,
           ok ? "uses_global + Greater comparison"
              : "global comparison mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testStartActivatePaths() {
    const double t0 = nowMs();

    ActivateStartInput okIn;
    okIn.targetProcessPresent = true;
    okIn.targetProcessState = 0;
    okIn.dialogueAvailable = true;
    okIn.uiValueFae = 0.0f;
    okIn.menuExists = false;
    okIn.menuInitSucceeds = true;
    const ActivateStartPlan pass = planActivateConversationStart(okIn);

    bool ok = pass.started && pass.actorFlag112Set && pass.endedCurrentPackage &&
              pass.playerVtable234Called && pass.actorVtable2F4Called &&
              pass.menuRequested && pass.menuCreated && pass.menuInitOk &&
              pass.menuId == 0x3F1 &&
              pass.menuXmlPath == "Data\\Menus\\Dialog\\dialog_menu.xml";

    ActivateStartInput noProc = okIn;
    noProc.targetProcessPresent = false;
    ok = ok && !planActivateConversationStart(noProc).started;

    ActivateStartInput state9 = okIn;
    state9.targetProcessState = 9;
    const ActivateStartPlan s9 = planActivateConversationStart(state9);
    ok = ok && !s9.started && s9.state9Branch;

    ActivateStartInput unavailable = okIn;
    unavailable.dialogueAvailable = false;
    ok = ok && !planActivateConversationStart(unavailable).started;

    ActivateStartInput uiNonZero = okIn;
    uiNonZero.uiValueFae = 0.5f;
    ok = ok && !planActivateConversationStart(uiNonZero).started;

    ActivateStartInput initFail = okIn;
    initFail.menuInitSucceeds = false;
    const ActivateStartPlan failed = planActivateConversationStart(initFail);
    ok = ok && !failed.started && !failed.menuInitOk &&
         failed.errorMessage ==
             "Dialogue Menu Creation Failed... Are your menu and art resources up to date?";

    record("start_activate_paths", ok,
           ok ? "0x524660 -> 0x57AB00 -> 0x59ED30 plan"
              : "Activate start plan mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testStartAiPackagePaths() {
    const double t0 = nowMs();

    AiDialogueStartInput in;
    in.gate659A00FirstZero = true;
    in.gate659A00SecondZero = true;
    in.targetVtable18C = 4;
    in.targetIsPlayer = false;
    in.topicProvided = false;
    in.helloDialogExists = true;
    AiDialogueStartPlan pass = planAiDialoguePackageStart(in);

    bool ok = pass.started && pass.createdDialoguePackage &&
              pass.dialoguePackageType == 0x12 && pass.packageFlagsAfterOr6 == 6 &&
              pass.setOnActorProcess && pass.ranResponseChain &&
              pass.initialTopicFormID == 0xD2;

    in.topicProvided = true;
    in.requestedTopicFormID = 0x55;
    pass = planAiDialoguePackageStart(in);
    ok = ok && pass.started && pass.initialTopicFormID == 0x55;

    AiDialogueStartInput gate = in;
    gate.gate659A00SecondZero = false;
    ok = ok && !planAiDialoguePackageStart(gate).started;

    AiDialogueStartInput badState = in;
    badState.targetVtable18C = 2;
    ok = ok && !planAiDialoguePackageStart(badState).started;

    AiDialogueStartInput player = in;
    player.targetIsPlayer = true;
    ok = ok && !planAiDialoguePackageStart(player).started;

    AiDialogueStartInput noHello;
    noHello.gate659A00FirstZero = true;
    noHello.gate659A00SecondZero = true;
    noHello.targetVtable18C = 0;
    noHello.helloDialogExists = false;
    const AiDialogueStartPlan missing = planAiDialoguePackageStart(noHello);
    ok = ok && missing.started && !missing.errorMessage.empty() &&
         missing.initialTopicFormID == 0xD2;

    record("start_ai_package_paths", ok,
           ok ? "0x60EEE0 -> 0x6B7420 plan"
              : "AI DialoguePackage start plan mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testStartAutoGreeting() {
    const double t0 = nowMs();

    AutoGreetingInput a;
    a.variant = AutoGreetingVariant::AiGreetingDistanceDoubled;
    a.distance = 300.0f;
    a.fAIMinGreetingDistance = 150.0f;
    const AutoGreetingResult rA = evaluateAutoGreeting(a);
    bool ok = rA.distanceCheckPassed && rA.greet && rA.usedDoubleDistance &&
              rA.threshold == 300.0f && rA.variantVA == 0x62A0E0 &&
              rA.actionVA == 0x57ACC0;
    a.distance = 300.5f;
    ok = ok && !evaluateAutoGreeting(a).greet;

    AutoGreetingInput b;
    b.variant = AutoGreetingVariant::GreetingSingleDistance;
    b.distance = 150.0f;
    b.fAIMinGreetingDistance = 150.0f;
    b.extraGate = true;
    ok = ok && evaluateAutoGreeting(b).greet &&
         evaluateAutoGreeting(b).variantVA == 0x603CA0;
    b.extraGate = false;
    ok = ok && !evaluateAutoGreeting(b).greet;

    AutoGreetingInput c;
    c.variant = AutoGreetingVariant::NameGreetingDistanceDoubled;
    c.distance = 300.0f;
    c.fAIMinGreetingDistance = 150.0f;
    c.extraGate = true;
    const AutoGreetingResult rC = evaluateAutoGreeting(c);
    ok = ok && rC.greet && rC.distanceCheckPassed && rC.extraGatePassed &&
         rC.actionVA == 0x98208B;
    c.extraGate = false;
    ok = ok && !evaluateAutoGreeting(c).greet;

    record("start_auto_greeting", ok,
           ok ? "fAIMinGreetingDistance thresholds"
              : "auto greeting distance check mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testStartScriptPaths() {
    const double t0 = nowMs();

    ScriptStartConversationInput good;
    good.argumentGatePassed = true;
    good.targetVtable18C = 0;
    good.targetVtable2F4Accepted = true;
    good.hasExistingPackageBit11 = true;
    good.existingPackageEndCheckTrue = true;
    good.targetPackageFound = true;

    ScriptStartConversationPlan p = planScriptStartConversation(good);
    bool ok = p.started && p.oldPackageBit11Ended && p.forcedPackageSwitch &&
              p.processVtable188Called;

    auto fails = [&](auto mutate) {
        ScriptStartConversationInput in = good;
        mutate(in);
        return !planScriptStartConversation(in).started;
    };
    ok = ok && fails([](ScriptStartConversationInput& i) { i.argumentGatePassed = false; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.speakerFormFlagsBit11 = true; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.targetFormFlagsBit11 = true; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.targetVtable18C = 9; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.targetVtable2F4Accepted = false; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.targetIsPlayer = true; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.selfEqualsTarget = true; });
    ok = ok && fails([](ScriptStartConversationInput& i) { i.targetPackageFound = false; });

    record("start_script_paths", ok,
           ok ? "0x1056 -> 0x50AE10 -> 0x5F1590 plan"
              : "script StartConversation plan mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testTopicCandidatesAndConditions() {
    const double t0 = nowMs();
    FakeRuntime rt;
    rt.results[18] = 12.0f;

    TopicResolveView topic = makeTopic(0xD2);
    // Quest not running: skipped even though its INFO has no conditions.
    QuestGroupView off = makeGroup(0x100, false);
    off.infos.push_back(makeInfo(0x1001));
    topic.groups.push_back(off);

    QuestGroupView on = makeGroup(0x200, true);
    InfoCandidateView failed = makeInfo(0x2001);
    failed.conditions.push_back(makeItem(18, floatBits(99.0f), 0));
    InfoCandidateView passed = makeInfo(0x2002);
    passed.conditions.push_back(makeItem(18, floatBits(12.0f), 0));
    InfoCandidateView alsoPassed = makeInfo(0x2003);
    on.infos.push_back(failed);
    on.infos.push_back(passed);
    on.infos.push_back(alsoPassed);
    topic.groups.push_back(on);

    TopicResolver resolver;
    const ResolvedInfoCandidate sel =
        resolveTopicInfoCandidates(topic, 0x14, 0, rt, resolver);
    bool ok = sel.found && sel.groupIndex == 1 && sel.infoIndex == 1;

    // 0x530830 NULL reference actor: even empty-condition INFOs cannot be used.
    TopicResolveView nullRef = makeTopic(0x11);
    QuestGroupView nullGroup = makeGroup(1, true);
    nullGroup.infos.push_back(makeInfo(0x9001));
    nullRef.groups.push_back(nullGroup);
    ok = ok &&
         !resolveTopicInfoCandidates(nullRef, 0, 0, rt, resolver).found;

    // DIAL+0x08 bit5 disables the container.
    TopicResolveView disabled = topic;
    disabled.dialFormFlags = (1u << 5);
    ok = ok && !resolveTopicInfoCandidates(disabled, 0x14, 0, rt, resolver).found;

    // INFO+0x25 bit2 with INFO+0x22 set rejects the candidate.
    TopicResolveView ran = makeTopic(0x10);
    QuestGroupView g = makeGroup(1, true);
    InfoCandidateView blocked = makeInfo(0x3001, (1u << 2));
    blocked.resultScriptExecuted = 1;
    InfoCandidateView allowed = makeInfo(0x3002, (1u << 2));
    g.infos.push_back(blocked);
    g.infos.push_back(allowed);
    ran.groups.push_back(g);
    const ResolvedInfoCandidate sel2 =
        resolveTopicInfoCandidates(ran, 0x14, 0, rt, resolver);
    ok = ok && sel2.found && sel2.groupIndex == 0 && sel2.infoIndex == 1;

    record("topic_candidates_and_conditions", ok,
           ok ? "quest-group scan + 0x530830 conditions"
              : "Topic_Resolve candidate selection mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testTopicCandidatesDeferredAndStop() {
    const double t0 = nowMs();
    FakeRuntime rt;

    // bit5 priority stop aborts the scan at the candidate that set it.
    TopicResolveView stopTopic = makeTopic(0x20);
    QuestGroupView g = makeGroup(1, true);
    InfoCandidateView skipped = makeInfo(0x4000);
    skipped.conditions.push_back(makeItem(18, floatBits(1.0f), 0)); // 0 != 1
    InfoCandidateView stopper = makeInfo(0x4001, (1u << 5));
    InfoCandidateView later = makeInfo(0x4002);
    g.infos.push_back(skipped);
    g.infos.push_back(stopper);
    g.infos.push_back(later);
    stopTopic.groups.push_back(g);

    TopicResolver resolver;
    const ResolvedInfoCandidate stopSel =
        resolveTopicInfoCandidates(stopTopic, 0x14, 0, rt, resolver);
    bool ok = stopSel.found && stopSel.priorityStopTriggered &&
              stopSel.infoIndex == 1;

    // bit1 alternates collect into the deferred pool; the same seed replays
    // the same lottery pick.
    TopicResolveView altTopic = makeTopic(0x21);
    QuestGroupView ag = makeGroup(1, true);
    ag.infos.push_back(makeInfo(0x4100, (1u << 1)));
    ag.infos.push_back(makeInfo(0x4101, (1u << 1)));
    altTopic.groups.push_back(ag);

    resolver.setSeed(123);
    const ResolvedInfoCandidate a1 =
        resolveTopicInfoCandidates(altTopic, 0x14, 0, rt, resolver);
    resolver.setSeed(123);
    const ResolvedInfoCandidate a2 =
        resolveTopicInfoCandidates(altTopic, 0x14, 0, rt, resolver);
    ok = ok && a1.found && a1.deferredCount == 2 && a1.infoIndex == a2.infoIndex &&
         (a1.infoIndex == 0 || a1.infoIndex == 1);

    record("topic_candidates_deferred_and_stop", ok,
           ok ? "bit1 lottery + bit5 scan stop"
              : "Topic_Resolve deferred/stop mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testConversationChainTcltSpeakerScript() {
    const double t0 = nowMs();
    FakeRuntime rt;

    TopicResolveView hello = makeTopic(0xD2);
    QuestGroupView hg = makeGroup(1, true);
    InfoCandidateView first = makeInfo(0x5001, 0x08);  // bit3 result script
    first.nextSpeaker = 0;  // swap
    first.tclt = {0x100};
    first.responseText = "hello";
    hg.infos.push_back(first);
    hello.groups.push_back(hg);

    TopicResolveView next = makeTopic(0x100);
    QuestGroupView ng = makeGroup(1, true);
    InfoCandidateView second = makeInfo(0x5002, 0x00);
    second.nextSpeaker = 1;  // keep
    second.responseText = "next";
    ng.infos.push_back(second);
    next.groups.push_back(ng);

    ConversationChainSession session;
    session.addTopic(hello);
    session.addTopic(next);
    session.setSeed(7);

    int scriptCalls = 0;
    int vtable40Calls = 0;
    ConversationCallbacks cb;
    cb.runResultScript = [&](const InfoCandidateView& info) {
        ++scriptCalls;
        return info.infoFormID == 0x5001;
    };
    cb.onInfoVtable40 = [&](const InfoCandidateView&, uint32_t arg) {
        if (arg == 0x10000000u) ++vtable40Calls;
    };

    const ConversationChainResult r =
        session.run(0, 0x14, 0x200, 0x200, 0x14, rt, cb);

    bool ok = r.started && !r.noResponseFailure && r.responses.size() == 2 &&
              r.responses[0].topicFormID == 0xD2 &&
              r.responses[0].infoFormID == 0x5001 &&
              r.responses[0].speakerFormID == 0x14 &&
              r.responses[0].listenerFormID == 0x200 &&
              r.responses[0].resultScriptRan &&
              r.responses[0].resultScriptByte22Set &&
              r.responses[0].infoVtable40Called &&
              r.responses[1].topicFormID == 0x100 &&
              r.responses[1].speakerFormID == 0x200 &&
              r.responses[1].listenerFormID == 0x14 &&
              !r.responses[1].resultScriptRan &&
              scriptCalls == 1 && vtable40Calls == 1;

    record("conversation_chain_tclt_speaker_script", ok,
           ok ? "0x52F830 TCLT chain + swap + 0x531470"
              : "response chain mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testConversationChainGoodbyeFallback() {
    const double t0 = nowMs();
    FakeRuntime rt;
    rt.default_result = 0.0f;

    TopicResolveView hello = makeTopic(0xD2);
    QuestGroupView hg = makeGroup(1, true);
    InfoCandidateView impossible = makeInfo(0x5100);
    impossible.conditions.push_back(makeItem(18, floatBits(1.0f), 0));
    hg.infos.push_back(impossible);
    hello.groups.push_back(hg);

    TopicResolveView bye = makeTopic(0xD4);
    QuestGroupView bg = makeGroup(1, true);
    InfoCandidateView goodbye = makeInfo(0x5101);
    goodbye.responseText = "Goodbye.";
    bg.infos.push_back(goodbye);
    bye.groups.push_back(bg);

    ConversationChainSession session;
    session.addTopic(hello);
    session.addTopic(bye);
    const ConversationChainResult r =
        session.run(0, 0x14, 0x200, 0x200, 0x14, rt);

    const bool ok = r.started && r.usedGoodbyeFallback &&
                    !r.noResponseFailure && r.responses.size() == 1 &&
                    r.responses[0].topicFormID == 0xD4 &&
                    r.responses[0].responseText == "Goodbye.";

    record("conversation_chain_goodbye_fallback", ok,
           ok ? "0x52F92C GOODBYE 0xD4 fallback"
              : "GOODBYE fallback mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testDialogMenuStateAndButtons() {
    const double t0 = nowMs();

    DialogMenuRow row0;
    row0.infoFormID = 0x6001;
    row0.topicFormID = 0xD2;
    row0.text = "Choice A";
    row0.infoChoiceBit0 = true;
    DialogMenuRow row1;
    row1.infoFormID = 0x6002;
    row1.topicFormID = 0xD2;
    row1.text = "Choice B";

    DialogMenuState menu = openDialogMenu(0x777, {row0, row1}, false, true);
    bool ok = menu.exists && menu.created && menu.initOk &&
              menu.partnerFormID == 0x777 &&
              menu.createdXmlPath == "Data\\Menus\\Dialog\\dialog_menu.xml" &&
              menu.rows.size() == 2 && menu.selectedRow == 0;

    showDialogResponse(menu, "Hello there", true);
    ok = ok && menu.menuFlags80 == 2 && menu.textBoxText == "Hello there" &&
         menu.textBoxVisible && menu.visible;

    showDialogResponse(menu, "", false);
    ok = ok && !menu.textBoxVisible && menu.textBoxText.empty();

    const DialogMenuState failed = openDialogMenu(0x777, {row0}, true, false);
    ok = ok && !failed.exists && !failed.initOk && !failed.errorMessage.empty();

    // Re-open for button tests.
    menu = openDialogMenu(0x777, {row0, row1}, true, true);
    selectDialogMenuRow(menu, 0);
    menu.textBoxText = "Prompt";

    int calls5EF930 = 0;
    int persuasionOpens = 0;
    bool resolveOk = true;
    DialogButtonCallbacks cb;
    cb.call5EF930 = [&]() { ++calls5EF930; };
    cb.openPersuasionMenu = [&]() { ++persuasionOpens; };
    cb.resolveSelectedTopic = [&]() {
        SelectedTopicResolution sel;
        sel.found = resolveOk;
        sel.infoFormID = 0x6001;
        sel.topicFormID = 0xD2;
        sel.text = "Resolved line";
        sel.infoChoiceBit0 = true;
        return sel;
    };

    const DialogButtonResult click100 =
        handleDialogMenuButton(100, menu, cb);
    ok = ok && click100.handled && click100.menuFlag88Set && menu.menuFlag88 &&
         menu.globalB3B294 == 0x6001 && click100.rebuilt;

    const DialogButtonResult click4 = handleDialogMenuButton(4, menu, cb);
    ok = ok && click4.handled && calls5EF930 == 1 && click4.rebuilt;

    const DialogButtonResult click7 = handleDialogMenuButton(7, menu, cb);
    ok = ok && click7.handled && click7.openedPersuasion &&
         persuasionOpens == 1 && menu.persuasionOpened;

    const DialogButtonResult click9 = handleDialogMenuButton(9, menu, cb);
    ok = ok && click9.handled && click9.responseShown &&
         menu.textBoxText == "Resolved line" && menu.globalB131F8 == 2;

    resolveOk = false;
    const int beforeFallback = persuasionOpens;
    const DialogButtonResult click8 = handleDialogMenuButton(8, menu, cb);
    ok = ok && click8.handled && click8.fallbackFDD &&
         persuasionOpens == beforeFallback + 1;

    record("dialog_menu_state_and_buttons", ok,
           ok ? "0x59ED30/0x59EAA0/0x59EB90/0x59F010"
              : "DialogMenu state or button handling mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testNpcDialogueCandidateQuery() {
    const double t0 = nowMs();

    auto makeCond = [](uint16_t fn, uint32_t p1, uint32_t p2, float cmp,
                       uint8_t flags = 0) {
        ConditionItem item;
        item.function_index = fn;
        item.param1 = p1;
        item.param2 = p2;
        item.comparison_value = floatBits(cmp);
        item.flag = flags;
        return item;
    };
    auto makeTopic = [](uint32_t dialId, uint8_t type,
                        std::vector<ConditionItem> conds) {
        NpcDialogueTopicInput topic;
        topic.dialFormID = dialId;
        topic.dialogType = type;
        topic.fullName = "TestTopic" + std::to_string(dialId);
        NpcDialogueInfoInput info;
        info.infoFormID = dialId | 0x10000;
        info.responseText = "line";
        info.conditions = std::move(conds);
        topic.infos.push_back(std::move(info));
        return topic;
    };

    bool ok = true;

    // NPC (GetIsID).
    {
        NpcDialogueQueryContext ctx;
        ctx.npcFormID = 0xABC;
        const auto hit = matchNpcDialogueCandidates(
            {makeTopic(0x100, 0, {makeCond(72, 0xABC, 0, 1.0f)})}, ctx);
        const auto miss = matchNpcDialogueCandidates(
            {makeTopic(0x101, 0, {makeCond(72, 0xDEF, 0, 1.0f)})}, ctx);
        ok = ok && hit.matched() && hit.matches.size() == 1 &&
             hit.matches[0].topicIndex == 0 && !miss.matched();
    }

    // Race (GetIsRace NPC-subject and swapped player-subject; GetPCIsRace).
    {
        NpcDialogueQueryContext ctx;
        ctx.npcFormID = 0xABC;
        ctx.raceFormID = 0x111;
        ctx.playerFormID = 0x14;
        ctx.playerRaceFormID = 0x555;
        const auto npcHit = matchNpcDialogueCandidates(
            {makeTopic(0x200, 0, {makeCond(69, 0x111, 0, 1.0f)})}, ctx);
        const auto npcMiss = matchNpcDialogueCandidates(
            {makeTopic(0x201, 0, {makeCond(69, 0x222, 0, 1.0f)})}, ctx);
        const auto playerHit = matchNpcDialogueCandidates(
            {makeTopic(0x202, 0, {makeCond(69, 0x555, 0, 1.0f, 0x02)})}, ctx);
        const auto pcHit = matchNpcDialogueCandidates(
            {makeTopic(0x203, 0, {makeCond(130, 0x555, 0, 1.0f)})}, ctx);
        ok = ok && npcHit.matched() && !npcMiss.matched() &&
             playerHit.matched() && pcHit.matched();
    }

    // Faction (GetInFaction / GetFactionRank).
    {
        NpcDialogueQueryContext ctx;
        ctx.npcFormID = 0xABC;
        ctx.factions = {{0x222, 2}, {0x333, 0}};
        const auto member = matchNpcDialogueCandidates(
            {makeTopic(0x300, 0, {makeCond(71, 0x222, 0, 1.0f)})}, ctx);
        const auto notMember = matchNpcDialogueCandidates(
            {makeTopic(0x301, 0, {makeCond(71, 0x999, 0, 1.0f)})}, ctx);
        const auto rankHit = matchNpcDialogueCandidates(
            {makeTopic(0x302, 0, {makeCond(73, 0x222, 0, 2.0f)})}, ctx);
        const auto rankMiss = matchNpcDialogueCandidates(
            {makeTopic(0x303, 0, {makeCond(73, 0x222, 0, 3.0f)})}, ctx);
        ok = ok && member.matched() && !notMember.matched() &&
             rankHit.matched() && !rankMiss.matched();
    }

    // Quest (GetStage / GetStageDone / GetQuestRunning).
    {
        NpcDialogueQueryContext ctx;
        ctx.npcFormID = 0xABC;
        ctx.playerFormID = 0x14;
        ctx.isQuestRunning = [](uint32_t q) { return q == 0x444; };
        ctx.questStage = [](uint32_t q) { return q == 0x444 ? 10 : 0; };
        ctx.isStageDone = [](uint32_t q, int32_t stage) {
            return q == 0x444 && stage == 20;
        };
        const auto stageHit = matchNpcDialogueCandidates(
            {makeTopic(0x400, 0, {makeCond(58, 0x444, 0, 10.0f)})}, ctx);
        const auto stageMiss = matchNpcDialogueCandidates(
            {makeTopic(0x401, 0, {makeCond(58, 0x444, 0, 11.0f)})}, ctx);
        const auto doneHit = matchNpcDialogueCandidates(
            {makeTopic(0x402, 0, {makeCond(59, 0x444, 20, 1.0f)})}, ctx);
        const auto doneMiss = matchNpcDialogueCandidates(
            {makeTopic(0x403, 0, {makeCond(59, 0x444, 21, 1.0f)})}, ctx);
        const auto runHit = matchNpcDialogueCandidates(
            {makeTopic(0x404, 0, {makeCond(56, 0x444, 0, 1.0f)})}, ctx);
        const auto runMiss = matchNpcDialogueCandidates(
            {makeTopic(0x405, 0, {makeCond(56, 0x555, 0, 1.0f)})}, ctx);
        ok = ok && stageHit.matched() && !stageMiss.matched() &&
             doneHit.matched() && !doneMiss.matched() && runHit.matched() &&
             !runMiss.matched();
    }

    // Negative control for the removed fallback: no matching candidates must
    // return an empty result (caller opens nothing and talk fails).
    {
        NpcDialogueQueryContext ctx;
        ctx.npcFormID = 0xABC;
        ctx.raceFormID = 0x111;
        ctx.factions = {{0x222, 1}};
        ctx.playerFormID = 0x14;
        ctx.playerRaceFormID = 0x555;
        const std::vector<NpcDialogueTopicInput> topics = {
            makeTopic(0x500, 0, {makeCond(72, 0x999, 0, 1.0f)}),
            makeTopic(0x501, 0, {makeCond(69, 0x999, 0, 1.0f)}),
            makeTopic(0x502, 0, {makeCond(71, 0x999, 0, 1.0f)}),
            makeTopic(0x503, 0, {makeCond(58, 0x999, 0, 1.0f)}),
            // Unsupported condition: skip conservatively, never match.
            makeTopic(0x504, 0, {makeCond(76, 0, 0, 50.0f)}),
            // Non-topic DIAL type: never a topic candidate.
            makeTopic(0x505, 1, {})};
        const auto res = matchNpcDialogueCandidates(topics, ctx);
        ok = ok && !res.matched() && res.matches.empty();
    }

    record("npc_dialogue_candidate_query", ok,
           ok ? "NPC/race/faction/quest candidates + 0-match negative control"
              : "candidate query mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testVerificationConsole() {
    const double t0 = nowMs();
    const std::string a = runDialogueAiVerificationConsole("activate");
    const std::string a9 = runDialogueAiVerificationConsole("activate state9");
    const std::string p = runDialogueAiVerificationConsole("package 0x1234");
    const std::string g = runDialogueAiVerificationConsole("greet 300 150");
    const std::string s = runDialogueAiVerificationConsole("script");
    const std::string choose = runDialogueAiVerificationConsole("choose 100");
    const std::string info = runDialogueAiVerificationConsole("info");
    const bool ok =
        a.find("started=1") != std::string::npos &&
        a.find("dialog_menu.xml") != std::string::npos &&
        a9.find("state9=1") != std::string::npos &&
        p.find("topic=0x1234") != std::string::npos &&
        g.find("v0=1") != std::string::npos &&
        s.find("started=1") != std::string::npos &&
        choose.find("flag88=1") != std::string::npos &&
        info.find("canUse=1") != std::string::npos;
    record("verification_console", ok,
           ok ? "dialogueai verification command outputs"
              : "verification console output mismatch",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testDialogueTopicResultScriptedFlow() {
    const double t0 = nowMs();
    NpcManager npcManager;
    npcManager.initialize();
    QuestManager questManager;
    questManager.initialize(&npcManager);
    Player player;
    QuestFlowController flow;
    script::ScriptManager scriptManager;
    scriptManager.init(&questManager, nullptr, &npcManager, nullptr, &flow);
    flow.initialize(&questManager, nullptr, &scriptManager, &player,
                    nullptr, nullptr, &npcManager, nullptr, nullptr);

    const uint32_t questFormID = 0x00081DEE;
    const uint32_t infoFormID = 0x00020001;
    flow.registerQuest(makeTopicResultQuestRecord(questFormID));

    std::vector<std::string> order;
    int32_t stageAtFlag = -1;
    int32_t stageAtJournal = -1;
    bool runningAtFlag = false;
    flow.setQuestFlowCallback([&](uint32_t id, QuestFlowState) {
        if (id != questFormID) return;
        order.push_back("quest_flag");
        runningAtFlag = flow.isQuestRunning(questFormID);
        stageAtFlag = flow.getCurrentStage(questFormID);
    });
    std::vector<QuestJournalEntry> entries;
    flow.setJournalUpdateCallback([&](const QuestJournalEntry& entry) {
        order.push_back("journal");
        entries.push_back(entry);
        stageAtJournal = flow.getCurrentStage(questFormID);
    });

    script::ScriptData script;
    script.formID = infoFormID;
    script.editorID = "TopicResultSetStage";
    script.references = {questFormID};
    script.bytecode = makeResultScriptSetStage(10);

    uint8_t runtimeFlag = 0;
    DialogueTopicResultInput input;
    input.infoFormID = infoFormID;
    input.questFormID = questFormID;
    input.infoFlags = kInfoFlagRunResultScript;
    input.resultScript = &script;
    input.resultScriptExecuted = &runtimeFlag;
    input.stageBefore = flow.getCurrentStage(questFormID);

    DialogueTopicResultHooks hooks;
    hooks.runResultScript = [&](const script::ScriptData& s) {
        order.push_back("result_script");
        return scriptManager.runResultScript(s, 0x00020002, 0x14);
    };
    hooks.onInfoFlagUpdated = [&](uint32_t, uint8_t) {
        order.push_back("info_flag");
    };
    hooks.sampleQuestState =
        [&](uint32_t qid, bool& running, bool& completed, int32_t& stage) {
            order.push_back("quest_state");
            running = flow.isQuestRunning(qid);
            completed = flow.isQuestCompleted(qid);
            stage = flow.getCurrentStage(qid);
        };
    hooks.onJournalStep = [&](uint32_t, uint32_t, bool, int32_t, int32_t) {
        order.push_back("journal_step");
    };

    const DialogueTopicResultOutcome out =
        applyDialogueTopicResult(input, hooks);
    const std::vector<std::string> expected = {
        "result_script", "quest_flag", "journal",
        "info_flag", "quest_state", "journal_step"};

    const bool ok =
        order == expected && out.resultScriptRequested && out.resultScriptRan &&
        out.resultScriptSucceeded && out.infoFlagUpdated && runtimeFlag == 1 &&
        out.questStateSampled && out.questRunning && !out.questCompleted &&
        out.stageBefore == 0 && out.stageAfter == 10 && out.stageChanged &&
        runningAtFlag && stageAtFlag == 0 && stageAtJournal == 10 &&
        entries.size() == 1 && entries[0].questFormID == questFormID &&
        entries[0].stageIndex == 10 && entries[0].logText == "Stage ten journal" &&
        entries[0].updateType == QuestJournalUpdateType::NEW_QUEST &&
        out.journalStepRan;
    record("dialogue_topic_result_scripted_flow", ok,
           ok ? "selection -> result script -> flag -> stage -> journal"
              : ("pipeline mismatch: order=" + [&]() {
                    std::string s;
                    for (const auto& v : order) s += v + ",";
                    return s;
                 }() + " entries=" + std::to_string(entries.size())),
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testDialogueTopicResultWithoutScript() {
    const double t0 = nowMs();
    NpcManager npcManager;
    npcManager.initialize();
    QuestManager questManager;
    questManager.initialize(&npcManager);
    Player player;
    QuestFlowController flow;
    script::ScriptManager scriptManager;
    scriptManager.init(&questManager, nullptr, &npcManager, nullptr, &flow);
    flow.initialize(&questManager, nullptr, &scriptManager, &player,
                    nullptr, nullptr, &npcManager, nullptr, nullptr);

    const uint32_t questFormID = 0x00081DEF;
    const uint32_t infoFormID = 0x00020002;
    flow.registerQuest(makeTopicResultQuestRecord(questFormID));
    int journalCount = 0;
    flow.setJournalUpdateCallback([&](const QuestJournalEntry&) { ++journalCount; });

    uint8_t runtimeFlag = 0;
    DialogueTopicResultInput input;
    input.infoFormID = infoFormID;
    input.questFormID = questFormID;
    input.infoFlags = 0;  // INFO+0x25 bit3 clear: no result script
    input.resultScript = nullptr;
    input.resultScriptExecuted = &runtimeFlag;
    input.stageBefore = flow.getCurrentStage(questFormID);

    std::vector<std::string> order;
    DialogueTopicResultHooks hooks;
    hooks.runResultScript = [&](const script::ScriptData&) {
        order.push_back("result_script");
        return true;
    };
    hooks.onInfoFlagUpdated = [&](uint32_t, uint8_t) {
        order.push_back("info_flag");
    };
    hooks.sampleQuestState =
        [&](uint32_t qid, bool& running, bool& completed, int32_t& stage) {
            order.push_back("quest_state");
            running = flow.isQuestRunning(qid);
            completed = flow.isQuestCompleted(qid);
            stage = flow.getCurrentStage(qid);
        };
    hooks.onJournalStep = [&](uint32_t, uint32_t, bool, int32_t, int32_t) {
        order.push_back("journal_step");
    };

    const DialogueTopicResultOutcome out =
        applyDialogueTopicResult(input, hooks);
    const std::vector<std::string> expected = {
        "info_flag", "quest_state", "journal_step"};
    const bool ok =
        order == expected && !out.resultScriptRequested && !out.resultScriptRan &&
        out.infoFlagUpdated && runtimeFlag == 1 && out.questStateSampled &&
        !out.questRunning && out.stageBefore == 0 && out.stageAfter == 0 &&
        !out.stageChanged && journalCount == 0 && out.journalStepRan;
    record("dialogue_topic_result_no_script", ok,
           ok ? "flag and quest state still processed without result script"
              : "no-script topic skipped flag/state processing",
           static_cast<float>(nowMs() - t0));
}

void DialogueAiTests::testDialogueTopicResultNegativeControls() {
    // Control 1: result script not executed (INFO bit3 clear) leaves the stage
    // and journal untouched while flag/state steps still run.
    {
        const double t0 = nowMs();
        NpcManager npcManager;
        npcManager.initialize();
        QuestManager questManager;
        questManager.initialize(&npcManager);
        Player player;
        QuestFlowController flow;
        script::ScriptManager scriptManager;
        scriptManager.init(&questManager, nullptr, &npcManager, nullptr, &flow);
        flow.initialize(&questManager, nullptr, &scriptManager, &player,
                        nullptr, nullptr, &npcManager, nullptr, nullptr);

        const uint32_t questFormID = 0x00081DF0;
        const uint32_t infoFormID = 0x00020003;
        flow.registerQuest(makeTopicResultQuestRecord(questFormID));
        int journalCount = 0;
        flow.setJournalUpdateCallback(
            [&](const QuestJournalEntry&) { ++journalCount; });

        script::ScriptData script;
        script.formID = infoFormID;
        script.references = {questFormID};
        script.bytecode = makeResultScriptSetStage(10);

        uint8_t runtimeFlag = 0;
        DialogueTopicResultInput input;
        input.infoFormID = infoFormID;
        input.questFormID = questFormID;
        input.infoFlags = 0;  // negative control: bit3 clear => script skipped
        input.resultScript = &script;
        input.resultScriptExecuted = &runtimeFlag;
        input.stageBefore = flow.getCurrentStage(questFormID);

        bool scriptCalled = false;
        DialogueTopicResultHooks hooks;
        hooks.runResultScript = [&](const script::ScriptData& s) {
            scriptCalled = true;
            return scriptManager.runResultScript(s, 0x00020002, 0x14);
        };
        hooks.sampleQuestState =
            [&](uint32_t qid, bool& running, bool& completed, int32_t& stage) {
                running = flow.isQuestRunning(qid);
                completed = flow.isQuestCompleted(qid);
                stage = flow.getCurrentStage(qid);
            };

        const DialogueTopicResultOutcome out =
            applyDialogueTopicResult(input, hooks);
        const bool ok = !scriptCalled && !out.resultScriptRan &&
                        !out.resultScriptSucceeded && out.infoFlagUpdated &&
                        runtimeFlag == 1 && out.stageBefore == 0 &&
                        out.stageAfter == 0 && !out.stageChanged &&
                        journalCount == 0;
        record("dialogue_topic_result_negative_script_skipped", ok,
               ok ? "negative control: result script skipped -> stage 0, no journal"
                  : "result-script-skipped control did not suppress stage/journal",
               static_cast<float>(nowMs() - t0));
    }

    // Control 2: result script runs but has no SetStage, so the stage update
    // step is skipped and the journal notification must not fire.
    {
        const double t0 = nowMs();
        NpcManager npcManager;
        npcManager.initialize();
        QuestManager questManager;
        questManager.initialize(&npcManager);
        Player player;
        QuestFlowController flow;
        script::ScriptManager scriptManager;
        scriptManager.init(&questManager, nullptr, &npcManager, nullptr, &flow);
        flow.initialize(&questManager, nullptr, &scriptManager, &player,
                        nullptr, nullptr, &npcManager, nullptr, nullptr);

        const uint32_t questFormID = 0x00081DF1;
        const uint32_t infoFormID = 0x00020004;
        flow.registerQuest(makeTopicResultQuestRecord(questFormID));
        int journalCount = 0;
        flow.setJournalUpdateCallback(
            [&](const QuestJournalEntry&) { ++journalCount; });

        script::ScriptData script;
        script.formID = infoFormID;
        script.editorID = "TopicResultSetLocal";
        script.bytecode = makeResultScriptSetLocal();

        uint8_t runtimeFlag = 0;
        DialogueTopicResultInput input;
        input.infoFormID = infoFormID;
        input.questFormID = questFormID;
        input.infoFlags = kInfoFlagRunResultScript;
        input.resultScript = &script;
        input.resultScriptExecuted = &runtimeFlag;
        input.stageBefore = flow.getCurrentStage(questFormID);

        DialogueTopicResultHooks hooks;
        hooks.runResultScript = [&](const script::ScriptData& s) {
            return scriptManager.runResultScript(s, 0x00020002, 0x14);
        };
        hooks.sampleQuestState =
            [&](uint32_t qid, bool& running, bool& completed, int32_t& stage) {
                running = flow.isQuestRunning(qid);
                completed = flow.isQuestCompleted(qid);
                stage = flow.getCurrentStage(qid);
            };

        const DialogueTopicResultOutcome out =
            applyDialogueTopicResult(input, hooks);
        const bool ok = out.resultScriptRan && out.resultScriptSucceeded &&
                        out.infoFlagUpdated && runtimeFlag == 1 &&
                        out.stageBefore == 0 && out.stageAfter == 0 &&
                        !out.stageChanged && journalCount == 0;
        record("dialogue_topic_result_negative_stage_skipped", ok,
               ok ? "negative control: script without SetStage -> stage 0, no journal"
                  : "stage-skipped control did not suppress stage/journal",
               static_cast<float>(nowMs() - t0));
    }
}

}  // namespace dialogue
}  // namespace oblivion
