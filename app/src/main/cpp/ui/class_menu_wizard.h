#pragma once

#include "skills_menu_selection.h"  // skillsmenu::RowMode

// ClassMenu (#9 stage 5) create-wizard state machine — pure logic, no GL /
// no renderer.
//
// Canon (tmp/re/v1031_skillsmenu_wizard.md §2):
//   - ClassMenu = menu id 0x406, vtable 0xA6B49C; the wizard step lives in
//     [ClassMenu+0x58]. The constructor 0x596EF0 writes step=0
//     (`0x596F78 mov dword [esi+0x58], 0`).
//   - Create button (event id5, inside 0x596FE0) writes
//     `0x59714C mov dword [esi+0x58], 1` then calls 0x584740 -> startWizard().
//   - Event handler 0x5976B0 (vtable +0x2C) dispatches the step:
//     `0x59776A mov eax,[esi+0x58]; sub eax,1; cmp eax,4; ja return;
//      jmp [eax*4+0x5978B8]`. The jump table 0x5978B8 has 5 entries for
//     step 1..5: step1 = SkillsMenu mode 2 (特化), step2 = mode 1 (得意属性),
//     step3 = mode 0 (主要技能), step4 = TextEditMenu 0x41B (name input),
//     step5 = confirm dialog. Step 0 (the class list page) is outside the
//     jump table (`ja return`).
//   - step1..3 forward/back is driven by the SkillsMenu handler 0x5D5E50 via
//     the ClassMenu pointer stored in [SkillsMenu+0x4C] (0x5D64E4): it does
//     `[ClassMenu+0x58] += 1` when `param_2==4` or
//     (`param_2==7 && GetTrait(0xfb7)==2.0`), otherwise `-= 1`. When the step
//     reaches 0 it calls 0x584390 and saves the selection into
//     [ClassMenu+0x48 + mode*4].
//   - Name step return path: after TextEditMenu, if [0xB3B738] is non-empty
//     it copies the name to [ClassMenu+0x84] and does
//     `0x597761 add dword [esi+0x58], 1`; on empty it does
//     `0x597767 add dword [esi+0x58], edi(-1)` -> onNameEntered().
//
// 未確認 (transitions not directly grounded; do NOT treat as canon):
//   - advance() from step 0 -> 1: the Create button sets step=1 directly via
//     0x59714C (startWizard), and the `+= 1` increment of 0x5D5E50 only runs
//     with a SkillsMenu up (steps 1..3). A generic +1 from the class list page
//     is not separately grounded (v1031 §2).
//   - advance() from step 4 -> 5: the grounded 4->5 path is onNameEntered(true)
//     (0x597761). advance() modelling the same +1 at step 4 is a convenience,
//     not a separate canon path (v1031 §2).
//   - The `param==4` vs `param==7 && GetTrait(0xfb7)==2.0` distinction is a
//     single-handler direction decision (0x5D5E50); which UI control maps to
//     which param, and whether the param 7 trait gate (0xfb7==2.0) is reachable
//     in the class wizard, are not resolved in the canon (v1031 §2). The
//     direction is therefore exposed as stepForward(bool nextControl) with the
//     two grounded callers advance()/back(); the param split itself is 未確認.
//   - modeForStep() for steps without a SkillsMenu mode (0/4/5) returns
//     RowMode::MajorSkills only as a sentinel; callers MUST gate on hasMode().
//     There is no mode at those steps in the canon (v1031 §2).
namespace oblivion::ui::classmenu {

// Wizard step values stored in [ClassMenu+0x58] (v1031 §2).
inline constexpr int kClassListStep = 0;          // class list page (jump table外)
inline constexpr int kSpecializationStep = 1;     // SkillsMenu mode 2 (特化)
inline constexpr int kFavoredAttributesStep = 2;  // SkillsMenu mode 1 (得意属性)
inline constexpr int kMajorSkillsStep = 3;        // SkillsMenu mode 0 (主要技能)
inline constexpr int kNameStep = 4;               // TextEditMenu 0x41B (name)
inline constexpr int kConfirmStep = 5;            // confirm dialog

// Create-wizard state machine. The step starts at kClassListStep (ctor 0x596EF0,
// `0x596F78`).
class Wizard {
public:
    int step() const { return step_; }

    // The class list page (step 0) is outside the handler's jump table.
    bool onClassList() const { return step_ == kClassListStep; }

    // The confirm dialog (step 5).
    bool onConfirm() const { return step_ == kConfirmStep; }

    // Create button (event id5): `0x59714C mov dword [esi+0x58], 1`.
    void startWizard() { step_ = kSpecializationStep; }

    // Grounded direction primitive: 0x5D5E50 decides +/-1 from the control
    // param. nextControl == true advances, false goes back. The param==4 vs
    // param==7 mapping itself is 未確認 (see the file header).
    bool stepForward(bool nextControl) {
        return nextControl ? advance() : back();
    }

    // step + 1, clamped to kConfirmStep. Returns true iff the step changed.
    // The +1 matches the `add [esi+0x58], 1` increments (0x5D5E50, 0x597761).
    // The 0->1 and 4->5 cases are convenience, not separately grounded (未確認,
    // see the file header).
    bool advance() {
        if (step_ >= kConfirmStep) return false;
        ++step_;
        return true;
    }

    // step - 1. Returns true when the step reaches 0 — the caller then saves
    // the selection and calls 0x584390 (v1031 §2). At step 0 the handler's
    // `sub eax,1; ja return` leaves the step unchanged, so this returns false.
    bool back() {
        if (step_ <= kClassListStep) return false;
        --step_;
        return step_ == kClassListStep;
    }

    // TextEditMenu return path (0x5976B0): at kNameStep a non-empty name
    // (`0x597761 add [esi+0x58], 1`) goes to kConfirmStep, an empty name
    // (`0x597767 add [esi+0x58], -1`) goes one step back to kMajorSkillsStep.
    // Any other step is left unchanged (the name branch is step-4 specific).
    void onNameEntered(bool nonEmpty) {
        if (step_ != kNameStep) return;
        step_ = nonEmpty ? kConfirmStep : kMajorSkillsStep;
    }

    // True only for the steps that open a SkillsMenu page (jump table entries
    // 1..3). Steps 0/4/5 have no row mode (v1031 §2).
    bool hasMode(int step) const {
        return step == kSpecializationStep || step == kFavoredAttributesStep ||
               step == kMajorSkillsStep;
    }

    // SkillsMenu mode for a wizard step (v1031 §2 jump table): step1 -> mode 2
    // (Specialization), step2 -> mode 1 (FavoredAttributes), step3 -> mode 0
    // (MajorSkills). For steps without a mode (0/4/5) this returns MajorSkills
    // as a sentinel — callers MUST gate on hasMode() first (未確認, file header).
    skillsmenu::RowMode modeForStep(int step) const {
        switch (step) {
            case kSpecializationStep: return skillsmenu::RowMode::Specialization;
            case kFavoredAttributesStep: return skillsmenu::RowMode::FavoredAttributes;
            case kMajorSkillsStep: return skillsmenu::RowMode::MajorSkills;
            default: return skillsmenu::RowMode::MajorSkills;
        }
    }

private:
    int step_ = kClassListStep;
};

}  // namespace oblivion::ui::classmenu
