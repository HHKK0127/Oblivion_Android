#pragma once

// ============================================================================
// PACK package type classification and HighProcess state machine (v1015 §5)
// ============================================================================
// Models the verified 0x5672A0 / 0xB152B0 / 0x63B978 / +0x11D rules from
// tmp/re/v1015_dialogue_ai.md.  Only PKDT types 0..11 are classified here
// (the task scope); the original's 12..32 table is not implemented.
//
// Field map:
//   package byte +0x20 : PKDT type (0..32)
//   package dword +0x18: classification category written by 0x5672A0
//   package +0x24      : PLDT (location)
//   package +0x28      : PTDT (target)
//   table 0xB152B0     : category -> action row (0x63AB39)
//   table 0x63B978     : action -> handler VA (0x63AB40 pre-action test)
//   process +0x11D     : HighProcess state (0..10)

#include <cstdint>
#include <string>
#include <vector>

namespace oblivion {
struct AIPackageData;
}

namespace ai {

// Entry point correspondence (v1015 §5.2 / §6.2):
//  - 0x569020 first-match package selection (flags -> schedule -> CTDA) is
//    implemented by ai::PackageStack::evaluate in game/ai_package.cpp. This
//    module starts after selection, at the 0x5672A0 classification /
//    0x63A210 action dispatch that consumes the selected package.
//  - v1015 §6.2 events emitted by 0x569020: old package event 0x800
//    (0x5692AD) and new package event 0x200 (0x5692C3) through
//    0x4FBF90 -> 0x4FB580 -> 0x4FB5F0. THIS MODULE DOES NOT IMPLEMENT THAT
//    EVENT FORWARDING (the port has no script event bus here); see summary.
constexpr uint32_t kPackSelectionEntry = 0x569020;
constexpr uint32_t kPackEventOldPackageDone = 0x800;   // 0x5692AD
constexpr uint32_t kPackEventNewPackageStart = 0x200;  // 0x5692C3

// 0x4AE5D0: bl = ([proc+0x136] < 10). State 0 and action 22 use this boolean.
inline bool packMarkerBl(uint8_t marker) { return marker < 10; }

// 0x5672A0 handler VAs for PKDT types 0..11.
uint32_t packageTypeHandlerVA(uint8_t type);

// 0x5672A0 category [pkg+0x18] for PKDT types 0..11. Returns -1 when the
// package is missing a required target/location (0x567606 error path) or when
// the type is outside the 0..11 scope.
struct PackClassifyInput {
    uint8_t packageType = 0;             // PKDT type byte (+0x20)
    bool hasPtdt = false;                // +0x28 non-null
    int32_t targetKind = 0;              // PTDT +0x00 (0 ref, 1 object id, 2 type)
    uint32_t targetValue = 0;            // PTDT +0x04 (FormID or value)
    uint8_t targetBaseFormType = 0xFF;   // base form type of the target object
    bool targetValid = false;            // Follow/Escort valid-target check
    bool hasPldt = false;                // +0x24 non-null
    bool pldtResolved = false;           // 0x5697A0 non-zero
};
int classifyPackageCategory(const PackClassifyInput& input);

// Build the classification input from a decoded ESM PACK record. The ESM
// decoder records PLDT/PTDT presence; the target base form type is not in the
// PACK record and remains 0xFF (unresolved). Callers that resolved the target
// form fill targetBaseFormType before calling classifyPackageCategory.
PackClassifyInput makePackClassifyInput(const oblivion::AIPackageData& data);

// 0xB152B0 action row for a classification category (ending 0x2C excluded).
// Returns an empty vector for a category outside the verified rows.
std::vector<int> actionRowForCategory(int category);

// 0x63B978 action -> handler VA. Returns 0 for an action outside the table.
uint32_t actionHandlerVA(int action);

// ----------------------------------------------------------------------------
// HighProcess state machine (+0x11D, states 0..10)
// ----------------------------------------------------------------------------
// "bl" is the boolean branch input read by 0x650030 / 0x654F10 / 0x6553AB.
// `angleAchieved` is the 0x650309 comparison result between the angle delta
// (0x683D80 on [proc+0x134]/1000.0) and global 0xB36C18 * (pi/180). The math
// itself lives in engine code not ported here, so the caller supplies the
// already-computed bool.
struct PackProcessInputs {
    bool actorFlag358 = false;            // actor vtable +0x358
    bool targetRefPresent = false;        // [proc+0x120] != 0
    uint16_t targetIndex = 0;             // [proc+0x124]
    uint8_t marker = 0;                   // [proc+0x136] -> bl = marker < 10
    bool pkgTypeIs0x1B = false;           // [pkg+0x20] == 0x1B
    bool angleAchieved = false;           // 0x650309 result
    bool packageDone = false;             // 0x472EA0 result (state 5/10)
    bool targetActorFlag380 = false;      // action 23 state 1 read
    uint8_t packageType = 0;              // action 23 state 1 compares 0x1E
    // 0x4d72c0([proc+0x120], [proc+0x124]) != 0 (state 0 completion lookup,
    // 0x65016e-0x65019b). v1015/v984 §3.2.
    bool targetLookupNonZero = false;
    // 0x521450(actor, [proc+0x120]) != 0 (0x65025e-0x650286). When false the
    // function takes 0x650279 and sets state back to 0. Default true keeps
    // the normal transition to 1/6/2/7.
    bool actorTargetCheckNonZero = true;
    // actor vtable +0x384(actor) != 0; false logs the missing-idle message and
    // continues (0x6501f8-0x650214).
    bool actorVtable384NonZero = true;
};

struct PackStateTransition {
    uint8_t before = 0;
    uint8_t after = 0;
    bool changed = false;
    bool completed = false;               // 0x650185 or 0x650279 returned to state 0
    bool guardReturnedZero = false;       // 0x654F86 / 0x654F92 guard
    bool normalized = false;              // 0x6553AB fallback normalization
    bool targetProcessStateChanged = false; // action 24 sets target state 5
    std::string note;
};

// 0x650030 pre-action state step for states 0,2,3,5,7,8,10 (states 1/6 are
// fixed-return handlers, states 4/9 are changed only by action 22/24).
PackStateTransition stepPackState(PackProcessInputs& inputs, uint8_t currentState);

// 0x654F10 action 22 (bypasses the 0x650030 pre-step in 0x63A210).
PackStateTransition applyAction22(PackProcessInputs& inputs, uint8_t currentState);

// 0x655590 action 23 (state 1 -> state 4 when target+0x380 and pkg type 0x1E;
// state 2 branch is 未確定 in v1015 and returns unchanged with a note).
PackStateTransition applyAction23(PackProcessInputs& inputs, uint8_t currentState);

// 0x655BF0 action 24 (state 4 -> sets both processes to state 5).
PackStateTransition applyAction24(PackProcessInputs& inputs, uint8_t currentState);

// Literal 0x6553AB fallback normalization: bl != 0 -> 9, bl == 0 -> 4.
uint8_t normalizeUnhandledAction22State(bool bl);

// One planned action dispatch from a package's classification row.
struct PackActionPlan {
    int action = 0;
    uint32_t handlerVA = 0;
    bool preStateStepCalled = false;      // action 22 bypasses 0x650030
    uint8_t stateBefore = 0;
    uint8_t stateAfterPre = 0;
    uint8_t stateAfter = 0;
};

// Executes one package action row the way 0x63A210 does: classify (via
// `category`), read the row, and for each action either call action 22
// directly or run the 0x650030 pre-step before dispatching the handler.
// `state` is updated in place across actions.
std::vector<PackActionPlan> planPackageActionRow(uint8_t category,
                                                 PackProcessInputs& inputs,
                                                 uint8_t& state);

// Read-field metadata for one +0x11D state (documentation / tests).
struct PackStateReadFields {
    uint8_t state = 0;
    const char* reads = "";
};
const PackStateReadFields* packStateReadFields(uint8_t state);

// True when compiled-in state-to-state transition metadata says state 5 or 10
// can only be entered by action 22/24 (type 21/23 internal packages, not
// PKDT types 0..11 rows). Kept as a simple table check for tests.
bool stateRequiresInternalPackage(uint8_t state);

}  // namespace ai
