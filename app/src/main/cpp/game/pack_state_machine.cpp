// PACK classification and HighProcess +0x11D state machine (v1015 §5).
#include "pack_state_machine.h"
#include "../assets/esm_reader.h"

#include <array>

namespace ai {

namespace {

struct ActionRow {
    int category;
    std::initializer_list<int> actions;
};

// 0xB152B0 rows used by PKDT types 0..11 (v1015 §5.2). Rows are terminated by
// 0x2C in the original; the terminator is not part of the action values.
const ActionRow kActionRows[] = {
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

struct ActionHandlerRow {
    int action;
    uint32_t handlerVA;
};

// 0x63B978 action handler VAs (v1015 §5.3) plus the three guards dispatched
// by 0x63A210 / action handlers (22, 23, 24).
const ActionHandlerRow kActionHandlers[] = {
    {0, 0x63ACDC},
    {1, 0x63B356},
    {2, 0x63AE1E},
    {3, 0x63AE72},
    {4, 0x63B363},
    {5, 0x63B387},
    {6, 0x63B399},
    {7, 0x63B3B1},
    {13, 0x63AF04},
    {14, 0x63B342},
    {17, 0x63B2D1},
    {22, 0x654F10},
    {23, 0x655590},
    {24, 0x655BF0},
    {29, 0x63AE9F},
    {30, 0x63ADCB},
    {32, 0x63AEBF},
    {35, 0x63AE32},
    {36, 0x63AE82},
};

// 0x5672A0 type handlers.
const ActionHandlerRow kTypeHandlers[] = {
    {0, 0x5672E7},  {1, 0x567424},  {2, 0x567460},  {3, 0x56740C},
    {4, 0x567418},  {5, 0x5672CF},  {6, 0x5672DB},  {7, 0x5675A0},
    {8, 0x5675A9},  {9, 0x5675B2},  {10, 0x5675C4}, {11, 0x5675CD},
};

// Read fields for +0x11D states 0..10 (v1015 §5.3). The strings are compact
// documentation, not a data source; the transition logic below is the canon.
const PackStateReadFields kStateReadFields[] = {
    {0, "state+0x120 ref, +0x124 index, +0x136 marker, pkg+0x20==0x1B, actor+0x358"},
    {1, "0x650030 fixed handler 0x650422 returns 1; action23 reads target+0x380 and pkg type 0x1E"},
    {2, "0x650309 angle delta vs global 0xB36C18*pi/180; state2 stays on miss"},
    {3, "0x65042E actor+0x358/0x4706E0/0x472EA0/0x5E12B0 readers"},
    {4, "action22 0x654F10 state4 dispatch; action24 0x655BF0 state4 branch"},
    {5, "0x655207 common state5/10 handler (0x472EA0 -> state0); only type 21/23 internal packages"},
    {6, "0x650030 dispatch returns 1; action22 fallback normalizes bl!=0 to state9"},
    {7, "0x650309 common with state2; bl!=0 reaches state8"},
    {8, "0x65042E common with state3"},
    {9, "action22 state9 dispatch; action22 fallback normalizes bl==0 to state4"},
    {10, "0x655207 common state5/10 handler; entered by action22/24 only"},
};

}  // namespace

uint32_t packageTypeHandlerVA(uint8_t type) {
    for (const auto& row : kTypeHandlers) {
        if (row.action == static_cast<int>(type)) return row.handlerVA;
    }
    return 0;
}

int classifyPackageCategory(const PackClassifyInput& in) {
    const uint8_t t = in.packageType;
    if (t > 11) return -1;  // scope: PKDT types 0..11 only

    switch (t) {
        case 0: {  // Find
            if (in.hasPtdt) {
                switch (in.targetKind) {
                    case 0: {
                        switch (in.targetBaseFormType) {
                            case 0x12:  // ACTI
                            case 0x17:  // CONT
                            case 0x18:  // DOOR
                            case 0x1C:  // STAT
                            case 0x1E:  // TREE
                            case 0x1F:  // FLOR
                            case 0x20:  // FURN
                            case 0x24:  // CREA
                                return 2;
                            case 0x23:  // NPC_
                                return 0x16;
                            default:
                                return 3;
                        }
                    }
                    case 1:
                        return in.targetBaseFormType == 0x23 ? 0x16 : 0x1A;
                    case 2: {
                        switch (in.targetValue) {
                            case 1:
                            case 7:
                            case 0x0B:
                            case 0x0C:
                            case 0x10:
                                return 2;
                            case 0x0F:
                                return 0x16;
                            default:
                                return 0x1A;
                        }
                    }
                    default:
                        // 0x569E60/70/80 require one of target kind 0/1/2.
                        return -1;
                }
            }
            // PTDT null: PLDT present and 0x5697A0 non-zero -> cat1, else cat0.
            if (in.hasPldt && in.pldtResolved) return 1;
            return 0;
        }
        case 1:  // Follow
            return (in.hasPtdt && in.targetValid) ? 7 : -1;
        case 2: {  // Escort
            if (!in.hasPtdt) return -1;
            switch (in.targetKind) {
                case 0:
                case 1:
                    return (in.targetBaseFormType == 0x23 ||
                            in.targetBaseFormType == 0x24)
                               ? 8
                               : 9;
                case 2:
                    return (in.targetValue == 0x0F || in.targetValue == 0x10)
                               ? 8
                               : 9;
                default:
                    return -1;
            }
        }
        case 3: return 5;      // Eat
        case 4: return 4;      // Sleep
        case 5: return 1;      // Wander
        case 6: return 0;      // Travel
        case 7: return 0x1D;   // Accompany
        case 8: return 0x1E;   // UseItemAt
        case 9: return 0x20;   // Ambush
        case 10: return 0x23;  // FleeNotCombat
        case 11: return 0x22;  // CastMagic
        default: return -1;
    }
}

PackClassifyInput makePackClassifyInput(const oblivion::AIPackageData& data) {
    PackClassifyInput in;
    in.packageType = data.packageType;
    in.hasPtdt = data.hasPtdt;
    in.targetKind = data.targetKind;
    in.targetValue = data.targetFormID;
    in.targetBaseFormType = 0xFF;
    in.targetValid = data.hasPtdt;
    in.hasPldt = data.hasPldt;
    in.pldtResolved = data.hasPldt;
    return in;
}

std::vector<int> actionRowForCategory(int category) {
    std::vector<int> out;
    for (const auto& row : kActionRows) {
        if (row.category == category) {
            out.assign(row.actions.begin(), row.actions.end());
            return out;
        }
    }
    return out;
}

uint32_t actionHandlerVA(int action) {
    for (const auto& row : kActionHandlers) {
        if (row.action == action) return row.handlerVA;
    }
    return 0;
}

uint8_t normalizeUnhandledAction22State(bool bl) {
    // 0x6553AB: neg bl; sbb bl,bl; and bl,5; add bl,4.
    return bl ? 9 : 4;
}

PackStateTransition stepPackState(PackProcessInputs& inputs, uint8_t currentState) {
    PackStateTransition t;
    t.before = currentState;
    t.after = currentState;
    const bool bl = packMarkerBl(inputs.marker);

    auto setState = [&](uint8_t next, const char* note) {
        t.after = next;
        t.changed = (next != currentState);
        t.note = note;
    };

    switch (currentState) {
        case 0: {
            if (inputs.pkgTypeIs0x1B) {
                // 0x650030 compares [pkg+0x20] with 0x1B before this path;
                // v1015 does not enumerate that branch's targets.
                t.note = "pkg+0x20==0x1B branch not decomposed in v1015";
                return t;
            }
            // 0x65016e-0x65019b: with actor+0x358 == 0, target ref present,
            // target index non-zero and 0x4d72c0(targetRef, index) != 0,
            // setter(state=0, pkg=0, byte=0x7f) returns 1 immediately.
            if (!inputs.actorFlag358 && inputs.targetRefPresent &&
                inputs.targetIndex != 0 && inputs.targetLookupNonZero) {
                setState(0, "state0 0x4d72c0 target match -> state0 (0x650185)");
                t.completed = true;
                return t;
            }

            uint8_t next;
            bool missingDynamicIdle = false;
            if (!inputs.actorFlag358) {
                // 0x6501a4 second actor+0x358 check; 0x6501e7/0x6501c7.
                next = bl ? 6 : 1;
                // 0x6501f8-0x650214: actor vtable+0x384(actor) == 0 logs
                // "Missing furniture dynamic idle for marker %d...".
                missingDynamicIdle = !inputs.actorVtable384NonZero;
            } else {
                // 0x65024f/0x65022f.
                next = bl ? 7 : 2;
            }

            // 0x65025e-0x650286: 0x521450(actor, targetRef) == 0 goes
            // directly to state 0 via 0x650279 (mov [esi+0x11d], al=0).
            if (!inputs.actorTargetCheckNonZero) {
                t.after = 0;
                t.changed = (currentState != 0);
                t.completed = true;
                t.note = "state0 0x521450==0 -> 0x650279 state0";
                return t;
            }

            // 0x650289-0x6502e4 runs 0x520200/0x475300/0x65ac20(actor,1)
            // and dispatches the new state through 0x6502e8. The state-2/7
            // handler 0x650309 may immediately promote to 3/8.
            const uint8_t selected = next;
            if (next == 2 || next == 7) {
                if (inputs.angleAchieved) {
                    next = (next == 7) ? 8 : (bl ? 8 : 3);
                }
            }
            setState(next,
                     selected == 2 || selected == 7
                         ? (inputs.angleAchieved
                                ? "state0 -> 2/7; 0x650309 achieved -> 3/8"
                                : "state0 -> 2/7; 0x650309 miss keeps state")
                         : (bl ? "state0 bl!=0 (marker<10)"
                               : "state0 bl==0 (marker>=10)"));
            if (missingDynamicIdle) {
                t.note += "; 0x6501f8 actor vtable+0x384==0 missing dynamic idle log";
            }
            return t;
        }
        case 1:
            t.note = "0x650030 state1 fixed handler 0x650422 returns 1";
            return t;
        case 2:
        case 7: {
            if (!inputs.angleAchieved) {
                t.note = "0x650309 miss: state maintained";
                return t;
            }
            uint8_t next;
            if (currentState == 7) {
                next = 8;
                setState(next, "0x650309 state7 bl!=0 achieved -> state8");
            } else {
                next = bl ? 8 : 3;
                setState(next, bl
                                   ? "0x650309 state2 bl!=0 achieved -> state8"
                                   : "0x650309 state2 bl==0 achieved -> state3");
            }
            return t;
        }
        case 3:
        case 8: {
            if (inputs.actorFlag358) {
                setState(0, "0x65042E actor+0x358 -> state0");
            } else if (bl) {
                setState(9, "0x65042E bl!=0 -> state9");
            } else {
                setState(4, "0x65042E bl==0 -> state4");
            }
            return t;
        }
        case 4:
            t.note = "state4 changes only through action22/24";
            return t;
        case 5:
        case 10: {
            if (inputs.packageDone) {
                setState(0, "0x655207 0x472EA0 true -> state0");
            } else {
                t.note = "0x655207 old state restored";
            }
            return t;
        }
        case 6:
            t.note = "state6 fixed dispatch returns 1";
            return t;
        case 9:
            t.note = "state9 changes only through action22";
            return t;
        default:
            t.note = "state outside 0..10";
            return t;
    }
}

PackStateTransition applyAction22(PackProcessInputs& inputs, uint8_t currentState) {
    PackStateTransition t;
    t.before = currentState;
    t.after = currentState;
    const bool bl = packMarkerBl(inputs.marker);

    if (currentState == 4) {
        if (bl) {
            // 0x654F86 guard: state4 && bl!=0 returns 0.
            t.guardReturnedZero = true;
            t.note = "0x654F86 guard: state4 bl!=0 return 0";
            return t;
        }
        uint8_t next = 5;  // 0x655011 push5
        if (inputs.packageDone) next = 0;  // common 0x655207
        t.after = next;
        t.changed = (next != currentState);
        t.note = inputs.packageDone ? "state4 bl==0 -> state5, 0x472EA0 -> state0"
                                    : "state4 bl==0 -> state5";
        return t;
    }
    if (currentState == 9) {
        if (!bl) {
            // 0x654F92 guard: state9 && bl==0 returns 0.
            t.guardReturnedZero = true;
            t.note = "0x654F92 guard: state9 bl==0 return 0";
            return t;
        }
        uint8_t next = 10;  // 0x654FF1 push0xa
        if (inputs.packageDone) next = 0;
        t.after = next;
        t.changed = (next != currentState);
        t.note = inputs.packageDone ? "state9 bl!=0 -> state10, 0x472EA0 -> state0"
                                    : "state9 bl!=0 -> state10";
        return t;
    }

    // 0x6553AB fallback normalizes unhandled states to 4/9.
    const uint8_t normalized = normalizeUnhandledAction22State(bl);
    t.after = normalized;
    t.changed = (normalized != currentState);
    t.normalized = true;
    t.note = bl ? "0x6553AB fallback bl!=0 -> state9"
                : "0x6553AB fallback bl==0 -> state4";
    return t;
}

PackStateTransition applyAction23(PackProcessInputs& inputs, uint8_t currentState) {
    PackStateTransition t;
    t.before = currentState;
    t.after = currentState;

    if (currentState == 1 && inputs.targetActorFlag380 &&
        inputs.packageType == 0x1E) {
        t.after = 4;  // 0x65591F push4
        t.changed = true;
        t.note = "action23 state1 target+0x380 && pkg type 0x1E -> state4";
        return t;
    }
    if (currentState == 1 || currentState == 2) {
        t.note = "action23 branch condition not enumerated in v1015";
        return t;
    }
    t.note = "action23 state not listed in v1015";
    return t;
}

PackStateTransition applyAction24(PackProcessInputs& inputs, uint8_t currentState) {
    PackStateTransition t;
    t.before = currentState;
    t.after = currentState;

    if (currentState == 4) {
        t.after = 5;  // 0x655E9F / 0x655EB3 push5
        t.changed = true;
        t.targetProcessStateChanged = true;
        t.note = "action24 state4 sets both processes to state5";
        return t;
    }
    t.note = "action24 state not listed in v1015";
    return t;
}

std::vector<PackActionPlan> planPackageActionRow(uint8_t category,
                                                 PackProcessInputs& inputs,
                                                 uint8_t& state) {
    std::vector<PackActionPlan> plans;
    const std::vector<int> row = actionRowForCategory(category);
    for (int action : row) {
        PackActionPlan plan;
        plan.action = action;
        plan.handlerVA = actionHandlerVA(action);
        plan.stateBefore = state;

        if (action == 22) {
            // 0x63AB40: action 22 jumps straight to 0x654F10.
            plan.preStateStepCalled = false;
            PackStateTransition t = applyAction22(inputs, state);
            state = t.after;
            plan.stateAfterPre = state;
            plan.stateAfter = state;
            plans.push_back(plan);
            continue;
        }

        // 0x63AB63: call [process vtable+0x1B4] (0x650030) first.
        plan.preStateStepCalled = true;
        PackStateTransition pre = stepPackState(inputs, state);
        state = pre.after;
        plan.stateAfterPre = state;

        if (action == 23) {
            PackStateTransition t = applyAction23(inputs, state);
            state = t.after;
        } else if (action == 24) {
            PackStateTransition t = applyAction24(inputs, state);
            state = t.after;
        }
        plan.stateAfter = state;
        plans.push_back(plan);
    }
    return plans;
}

const PackStateReadFields* packStateReadFields(uint8_t state) {
    for (const auto& row : kStateReadFields) {
        if (row.state == state) return &row;
    }
    return nullptr;
}

bool stateRequiresInternalPackage(uint8_t state) {
    return state == 5 || state == 10;
}

}  // namespace ai
