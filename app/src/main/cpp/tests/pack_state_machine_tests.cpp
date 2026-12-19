#include "pack_state_machine_tests.h"

#include "../game/pack_state_machine.h"

#include <chrono>
#include <cstdint>
#include <iostream>
#include <string>
#include <vector>

namespace ai {

namespace {

double nowMs() {
    static const auto start = std::chrono::steady_clock::now();
    const auto now = std::chrono::steady_clock::now();
    return std::chrono::duration<double, std::milli>(now - start).count();
}

PackProcessInputs baseInputs() {
    PackProcessInputs in;
    in.marker = 10;  // marker >= 10 => bl == 0
    in.actorFlag358 = false;
    in.packageType = 0;
    return in;
}

bool contains(const std::vector<int>& v, int x) {
    for (int y : v) {
        if (y == x) return true;
    }
    return false;
}

}  // namespace

int PackStateMachineTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int PackStateMachineTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string PackStateMachineTests::getSummary() const {
    return std::to_string(getPassCount()) + "/" + std::to_string(results.size()) +
           " passed";
}

void PackStateMachineTests::record(const std::string& name, bool passed,
                                   const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
    std::cout << "[PackStateMachineTests] " << (passed ? "PASS" : "FAIL") << " "
              << name;
    if (!msg.empty()) std::cout << " - " << msg;
    std::cout << " (" << ms << " ms)" << std::endl;
}

bool PackStateMachineTests::runAllTests() {
    results.clear();
    testClassifyTypes0To11();
    testTypeHandlerVAs();
    testActionRowsAndHandlers();
    testState0Transitions();
    testState0Completions();
    testAngleAndPostStateTransitions();
    testAction22GuardsAndNormalization();
    testAction23And24();
    testPlanPackageActionRow();
    testStateMetadata();
    std::cout << "[PackStateMachineTests] Completed: " << getPassCount()
              << " passed, " << getFailCount() << " failed" << std::endl;
    return getFailCount() == 0;
}

void PackStateMachineTests::testClassifyTypes0To11() {
    const double t0 = nowMs();
    bool ok = true;

    // Unconditional types 3..11 (v1015 §5.2).
    const int expected[9] = {
        5, 4, 1, 0, 0x1D, 0x1E, 0x20, 0x23, 0x22};
    for (int i = 0; i < 9; ++i) {
        PackClassifyInput in;
        in.packageType = static_cast<uint8_t>(i + 3);
        const int cat = classifyPackageCategory(in);
        if (cat != expected[i]) {
            ok = false;
            std::cout << "  type " << (i + 3) << " got " << cat << " want "
                      << expected[i] << std::endl;
        }
    }

    // Type 1 Follow: valid PTDT target required.
    {
        PackClassifyInput in;
        in.packageType = 1;
        ok = ok && classifyPackageCategory(in) == -1;
        in.hasPtdt = true;
        in.targetValid = false;
        ok = ok && classifyPackageCategory(in) == -1;
        in.targetValid = true;
        ok = ok && classifyPackageCategory(in) == 7;
    }

    // Type 2 Escort: PTDT required; NPC_/CREA forms and kind2 {0xF,0x10} -> 8.
    {
        PackClassifyInput in;
        in.packageType = 2;
        ok = ok && classifyPackageCategory(in) == -1;
        in.hasPtdt = true;
        in.targetKind = 0;
        in.targetBaseFormType = 0x23;
        ok = ok && classifyPackageCategory(in) == 8;
        in.targetBaseFormType = 0x24;
        ok = ok && classifyPackageCategory(in) == 8;
        in.targetBaseFormType = 0x12;
        ok = ok && classifyPackageCategory(in) == 9;
        in.targetKind = 1;
        in.targetBaseFormType = 0x24;
        ok = ok && classifyPackageCategory(in) == 8;
        in.targetKind = 2;
        in.targetValue = 0x0F;
        ok = ok && classifyPackageCategory(in) == 8;
        in.targetValue = 0x10;
        ok = ok && classifyPackageCategory(in) == 8;
        in.targetValue = 2;
        ok = ok && classifyPackageCategory(in) == 9;
    }

    // Type 0 Find.
    {
        PackClassifyInput in;
        in.packageType = 0;
        // No PTDT, no PLDT -> cat0.
        ok = ok && classifyPackageCategory(in) == 0;
        // PLDT present but 0x5697A0 unresolved -> still cat0.
        in.hasPldt = true;
        in.pldtResolved = false;
        ok = ok && classifyPackageCategory(in) == 0;
        in.pldtResolved = true;
        ok = ok && classifyPackageCategory(in) == 1;

        // PTDT present: target kind 0 base form types.
        in.hasPtdt = true;
        in.targetKind = 0;
        const uint8_t cat2Types[] = {0x12, 0x17, 0x18, 0x1C,
                                     0x1E, 0x1F, 0x20, 0x24};
        for (uint8_t ft : cat2Types) {
            in.targetBaseFormType = ft;
            ok = ok && classifyPackageCategory(in) == 2;
        }
        in.targetBaseFormType = 0x23;
        ok = ok && classifyPackageCategory(in) == 0x16;
        in.targetBaseFormType = 0x15;
        ok = ok && classifyPackageCategory(in) == 3;

        // Target kind 1.
        in.targetKind = 1;
        in.targetBaseFormType = 0x23;
        ok = ok && classifyPackageCategory(in) == 0x16;
        in.targetBaseFormType = 0x15;
        ok = ok && classifyPackageCategory(in) == 0x1A;

        // Target kind 2 values.
        in.targetKind = 2;
        const uint32_t cat2Values[] = {1, 7, 0x0B, 0x0C, 0x10};
        for (uint32_t v : cat2Values) {
            in.targetValue = v;
            ok = ok && classifyPackageCategory(in) == 2;
        }
        in.targetValue = 0x0F;
        ok = ok && classifyPackageCategory(in) == 0x16;
        in.targetValue = 0x99;
        ok = ok && classifyPackageCategory(in) == 0x1A;

        // Unknown target kind fails (0x569E60/70/80 require 0/1/2).
        in.targetKind = 3;
        ok = ok && classifyPackageCategory(in) == -1;
    }

    // Outside scope: no classification.
    {
        PackClassifyInput in;
        in.packageType = 12;
        ok = ok && classifyPackageCategory(in) == -1;
    }

    record("classify_types_0_to_11", ok,
           ok ? "0x5672A0 category table for types 0..11"
              : "package classification mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testTypeHandlerVAs() {
    const double t0 = nowMs();
    const uint32_t expected[12] = {
        0x5672E7, 0x567424, 0x567460, 0x56740C,
        0x567418, 0x5672CF, 0x5672DB, 0x5675A0,
        0x5675A9, 0x5675B2, 0x5675C4, 0x5675CD};
    bool ok = true;
    for (uint8_t t = 0; t <= 11; ++t) {
        ok = ok && packageTypeHandlerVA(t) == expected[t];
    }
    ok = ok && packageTypeHandlerVA(12) == 0;
    record("type_handler_vas", ok,
           ok ? "0x5672A0 handler table 0..11"
              : "type handler VA mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testActionRowsAndHandlers() {
    const double t0 = nowMs();
    bool ok = true;

    struct RowExpect {
        int category;
        std::vector<int> actions;
    };
    const RowExpect rows[] = {
        {0, {0}},
        {1, {0, 1}},
        {2, {0, 2}},
        {3, {0, 3}},
        {4, {0, 4, 1}},
        {5, {0, 5, 1}},
        {7, {6}},
        {8, {17, 14, 13, 7}},
        {9, {3, 7}},
        {22, {0, 2, 13}},
        {26, {0, 3, 1}},
        {29, {14, 29}},
        {30, {3, 0, 30}},
        {32, {0, 32, 2}},
        {34, {35}},
        {35, {36}},
    };
    for (const auto& row : rows) {
        const std::vector<int> got = actionRowForCategory(row.category);
        if (got != row.actions) {
            ok = false;
            std::cout << "  category " << row.category << " row mismatch\n";
        }
    }
    ok = ok && actionRowForCategory(6).empty();

    struct HandlerExpect {
        int action;
        uint32_t va;
    };
    const HandlerExpect handlers[] = {
        {0, 0x63ACDC},  {1, 0x63B356},  {2, 0x63AE1E},  {3, 0x63AE72},
        {4, 0x63B363},  {5, 0x63B387},  {6, 0x63B399},  {7, 0x63B3B1},
        {13, 0x63AF04}, {14, 0x63B342}, {17, 0x63B2D1}, {22, 0x654F10},
        {23, 0x655590}, {24, 0x655BF0}, {29, 0x63AE9F}, {30, 0x63ADCB},
        {32, 0x63AEBF}, {35, 0x63AE32}, {36, 0x63AE82},
    };
    for (const auto& h : handlers) {
        ok = ok && actionHandlerVA(h.action) == h.va;
    }
    ok = ok && actionHandlerVA(99) == 0;

    // Every action used by a type 0..11 row has a handler VA.
    for (const auto& row : rows) {
        const std::vector<int> actions = actionRowForCategory(row.category);
        for (int a : actions) {
            ok = ok && actionHandlerVA(a) != 0;
        }
    }
    ok = ok && contains(actionRowForCategory(8), 17);

    record("action_rows_and_handlers", ok,
           ok ? "0xB152B0 rows + 0x63B978 handler VAs"
              : "action row or handler mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testState0Transitions() {
    const double t0 = nowMs();
    bool ok = true;

    // actor+0x358 == 0: bl==0 -> 1, bl!=0 -> 6.
    PackProcessInputs in = baseInputs();
    in.actorFlag358 = false;
    ok = ok && stepPackState(in, 0).after == 1;
    in.marker = 0;   // marker < 10 => bl != 0
    ok = ok && stepPackState(in, 0).after == 6;

    // actor+0x358 != 0: bl==0 -> 2, bl!=0 -> 7.
    in.actorFlag358 = true;
    in.marker = 10;  // marker >= 10 => bl == 0
    ok = ok && stepPackState(in, 0).after == 2;
    in.marker = 0;   // marker < 10 => bl != 0
    ok = ok && stepPackState(in, 0).after == 7;

    // pkg+0x20 == 0x1B branch is not decomposed in v1015: left unchanged.
    in.pkgTypeIs0x1B = true;
    const PackStateTransition special = stepPackState(in, 0);
    ok = ok && special.after == 0 && !special.changed &&
         !special.note.empty();

    // Fixed handlers: state 1 (0x650422 returns 1) and state 6.
    in.pkgTypeIs0x1B = false;
    ok = ok && stepPackState(in, 1).after == 1;
    ok = ok && stepPackState(in, 6).after == 6;
    ok = ok && stepPackState(in, 4).after == 4;
    ok = ok && stepPackState(in, 9).after == 9;

    record("state0_transitions", ok,
           ok ? "0x650030 state0 branch + fixed states"
              : "state0 transition mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testState0Completions() {
    const double t0 = nowMs();
    bool ok = true;

    // 0x4AE5D0: bl = ([proc+0x136] < 10).
    ok = ok && packMarkerBl(0) && packMarkerBl(9) && !packMarkerBl(10);

    // 0x65016e-0x65019b completion lookup: actor+0x358=0, target ref present,
    // index non-zero and 0x4d72c0(targetRef, index) != 0 -> state 0.
    PackProcessInputs doneA = baseInputs();
    doneA.actorFlag358 = false;
    doneA.marker = 10;
    doneA.targetRefPresent = true;
    doneA.targetIndex = 5;
    doneA.targetLookupNonZero = true;
    const PackStateTransition tA = stepPackState(doneA, 0);
    ok = ok && tA.after == 0 && tA.completed &&
         tA.note.find("0x4d72c0") != std::string::npos;

    // Same target fields with 0x4d72c0==0 do NOT complete.
    PackProcessInputs notDone = doneA;
    notDone.targetLookupNonZero = false;
    const PackStateTransition tNotDone = stepPackState(notDone, 0);
    ok = ok && tNotDone.after == 1 && !tNotDone.completed;

    // 0x650279 completion: 0x521450(actor, targetRef) == 0 returns state 0
    // directly regardless of the selected 1/6/2/7 branch.
    PackProcessInputs doneB = baseInputs();
    doneB.marker = 10;
    doneB.targetRefPresent = true;
    doneB.targetIndex = 5;
    doneB.actorTargetCheckNonZero = false;
    const PackStateTransition tB = stepPackState(doneB, 0);
    ok = ok && tB.after == 0 && tB.completed &&
         tB.note.find("0x650279") != std::string::npos;

    // Actor vtable+0x384 == 0 keeps the transition and reports the missing
    // dynamic idle log (0x6501f8-0x650214) in the note.
    PackProcessInputs missingIdle = baseInputs();
    missingIdle.actorFlag358 = false;
    missingIdle.marker = 10;
    missingIdle.actorVtable384NonZero = false;
    const PackStateTransition tIdle = stepPackState(missingIdle, 0);
    ok = ok && tIdle.after == 1 &&
         tIdle.note.find("0x6501f8") != std::string::npos;

    record("state0_completions", ok,
           ok ? "0x4d72c0 / 0x521450 / 0x650279 completion gates"
              : "state0 completion gate mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testAngleAndPostStateTransitions() {
    const double t0 = nowMs();
    bool ok = true;

    PackProcessInputs in = baseInputs();

    // State 2: miss maintains state 2; hit -> 3 (bl==0) or 8 (bl!=0).
    in.angleAchieved = false;
    in.marker = 10;  // marker >= 10 => bl == 0
    ok = ok && stepPackState(in, 2).after == 2;
    in.angleAchieved = true;
    ok = ok && stepPackState(in, 2).after == 3;
    in.marker = 0;   // marker < 10 => bl != 0
    ok = ok && stepPackState(in, 2).after == 8;

    // State 7 is the bl!=0 form and hits state 8.
    in.angleAchieved = false;
    ok = ok && stepPackState(in, 7).after == 7;
    in.angleAchieved = true;
    ok = ok && stepPackState(in, 7).after == 8;

    // State 3/8: actor+0x358 true -> state 0; else bl 0->4, 1->9.
    in.actorFlag358 = true;
    in.marker = 10;  // marker >= 10 => bl == 0
    ok = ok && stepPackState(in, 3).after == 0;
    ok = ok && stepPackState(in, 8).after == 0;
    in.actorFlag358 = false;
    ok = ok && stepPackState(in, 3).after == 4;
    ok = ok && stepPackState(in, 8).after == 4;
    in.marker = 0;   // marker < 10 => bl != 0
    ok = ok && stepPackState(in, 3).after == 9;
    ok = ok && stepPackState(in, 8).after == 9;

    // State 5/10 common 0x655207: 0x472EA0 true -> state 0, else unchanged.
    in.packageDone = false;
    ok = ok && stepPackState(in, 5).after == 5;
    ok = ok && stepPackState(in, 10).after == 10;
    in.packageDone = true;
    ok = ok && stepPackState(in, 5).after == 0;
    ok = ok && stepPackState(in, 10).after == 0;

    record("angle_and_post_state_transitions", ok,
           ok ? "0x650309 / 0x65042E / 0x655207"
              : "state transition mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testAction22GuardsAndNormalization() {
    const double t0 = nowMs();
    bool ok = true;

    PackProcessInputs in = baseInputs();

    // state4 + bl!=0: guard returns 0 (state unchanged).
    in.marker = 0;   // marker < 10 => bl != 0
    PackStateTransition t = applyAction22(in, 4);
    ok = ok && t.guardReturnedZero && t.after == 4 && !t.changed;

    // state4 + bl==0 -> state5.
    in.marker = 10;  // marker >= 10 => bl == 0
    t = applyAction22(in, 4);
    ok = ok && !t.guardReturnedZero && t.after == 5 && t.changed;

    // state4 + bl==0 + 0x472EA0 -> state0 (common state5 handler).
    in.packageDone = true;
    t = applyAction22(in, 4);
    ok = ok && t.after == 0;
    in.packageDone = false;

    // state9 + bl==0: guard returns 0.
    t = applyAction22(in, 9);
    ok = ok && t.guardReturnedZero && t.after == 9 && !t.changed;

    // state9 + bl!=0 -> state10.
    in.marker = 0;   // marker < 10 => bl != 0
    t = applyAction22(in, 9);
    ok = ok && !t.guardReturnedZero && t.after == 10 && t.changed;

    // Fallback normalization: bl==0 -> 4, bl!=0 -> 9.
    ok = ok && normalizeUnhandledAction22State(false) == 4;
    ok = ok && normalizeUnhandledAction22State(true) == 9;
    in.marker = 10;  // marker >= 10 => bl == 0
    t = applyAction22(in, 2);
    ok = ok && t.normalized && t.after == 4;
    in.marker = 0;   // marker < 10 => bl != 0
    t = applyAction22(in, 3);
    ok = ok && t.normalized && t.after == 9;

    record("action22_guards_and_normalization", ok,
           ok ? "0x654F10 guards + 0x6553AB fallback"
              : "action22 mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testAction23And24() {
    const double t0 = nowMs();
    bool ok = true;

    PackProcessInputs in = baseInputs();
    in.targetActorFlag380 = true;
    in.packageType = 0x1E;
    PackStateTransition t = applyAction23(in, 1);
    ok = ok && t.after == 4 && t.changed;

    in.packageType = 0x1F;
    t = applyAction23(in, 1);
    ok = ok && t.after == 1 && !t.changed;

    in.packageType = 0x1E;
    in.targetActorFlag380 = false;
    t = applyAction23(in, 1);
    ok = ok && t.after == 1 && !t.changed;

    // State 2 action23 branch is not enumerated in v1015: unchanged.
    t = applyAction23(in, 2);
    ok = ok && t.after == 2 && !t.changed;

    // Action 24 state4 sets both processes to state 5.
    t = applyAction24(in, 4);
    ok = ok && t.after == 5 && t.changed && t.targetProcessStateChanged;
    t = applyAction24(in, 5);
    ok = ok && t.after == 5 && !t.changed && !t.targetProcessStateChanged;

    record("action23_and_24", ok,
           ok ? "0x655590 state1 + 0x655BF0 state4"
              : "action23/24 mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testPlanPackageActionRow() {
    const double t0 = nowMs();
    bool ok = true;

    // Type 6 Travel -> category 0 -> row [0]. State0 actor+0x358=0/bl=0
    // pre-step moves to state1 before dispatching action 0 (0x63ACDC).
    PackProcessInputs in = baseInputs();
    uint8_t state = 0;
    std::vector<PackActionPlan> plans = planPackageActionRow(0, in, state);
    ok = ok && plans.size() == 1 && plans[0].action == 0 &&
         plans[0].handlerVA == 0x63ACDC && plans[0].preStateStepCalled &&
         plans[0].stateBefore == 0 && plans[0].stateAfterPre == 1 &&
         plans[0].stateAfter == 1 && state == 1;

    // Category 8 row [17,14,13,7]: pre-state runs for each action and the
    // state carries across the row (state1 is fixed by 0x650030).
    uint8_t state8 = 1;
    plans = planPackageActionRow(8, in, state8);
    ok = ok && plans.size() == 4 && plans[0].action == 17 &&
         plans[0].handlerVA == 0x63B2D1 && plans[1].action == 14 &&
         plans[2].action == 13 && plans[3].action == 7 &&
         plans[3].handlerVA == 0x63B3B1 && state8 == 1;
    for (const auto& p : plans) {
        ok = ok && p.preStateStepCalled;
    }

    // Category 22 row [0,2,13] -> 3 actions.
    plans = planPackageActionRow(22, in, state8);
    ok = ok && plans.size() == 3 && plans[0].action == 0 &&
         plans[1].action == 2 && plans[2].action == 13;

    record("plan_package_action_row", ok,
           ok ? "0x63A210 action dispatch sequence"
              : "action plan sequence mismatch",
           static_cast<float>(nowMs() - t0));
}

void PackStateMachineTests::testStateMetadata() {
    const double t0 = nowMs();
    bool ok = true;
    for (uint8_t s = 0; s <= 10; ++s) {
        const PackStateReadFields* f = packStateReadFields(s);
        ok = ok && f != nullptr && f->state == s && f->reads[0] != '\0';
        const bool internal = (s == 5 || s == 10);
        ok = ok && stateRequiresInternalPackage(s) == internal;
    }
    ok = ok && packStateReadFields(11) == nullptr;
    record("state_metadata", ok,
           ok ? "11 states + internal-package guard"
              : "state metadata mismatch",
           static_cast<float>(nowMs() - t0));
}

}  // namespace ai
