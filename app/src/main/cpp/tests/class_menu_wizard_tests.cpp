#include "class_menu_wizard_tests.h"

#include "../ui/class_menu_wizard.h"

#include <android/log.h>
#include <string>

#define LOG_TAG "ClassMenuWizardTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

std::string stepStr(int step) { return std::to_string(step); }

}  // namespace

void ClassMenuWizardTests::record(const std::string& name, bool passed,
                                  const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int ClassMenuWizardTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int ClassMenuWizardTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string ClassMenuWizardTests::getSummary() const {
    return "ClassMenuWizard Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool ClassMenuWizardTests::runAllTests() {
    results.clear();

    using namespace oblivion::ui::classmenu;
    using oblivion::ui::skillsmenu::RowMode;

    // Step constants (v1031 §2 jump table 0x5978B8, ctor 0x596EF0).
    record("kClassListStep==0", kClassListStep == 0,
           "got " + stepStr(kClassListStep));
    record("kSpecializationStep==1", kSpecializationStep == 1,
           "got " + stepStr(kSpecializationStep));
    record("kFavoredAttributesStep==2", kFavoredAttributesStep == 2,
           "got " + stepStr(kFavoredAttributesStep));
    record("kMajorSkillsStep==3", kMajorSkillsStep == 3,
           "got " + stepStr(kMajorSkillsStep));
    record("kNameStep==4", kNameStep == 4, "got " + stepStr(kNameStep));
    record("kConfirmStep==5", kConfirmStep == 5, "got " + stepStr(kConfirmStep));

    // Initial state: ctor 0x596EF0 writes step=0 (`0x596F78`).
    {
        Wizard w;
        record("Wizard initial step()==0", w.step() == 0,
               "got " + stepStr(w.step()));
        record("Wizard initial onClassList()", w.onClassList(),
               "onClassList() false at step 0");
        record("Wizard initial !onConfirm()", !w.onConfirm(),
               "onConfirm() true at step 0");
    }

    // Create button (id5) -> startWizard() sets step=1 (0x59714C).
    {
        Wizard w;
        w.startWizard();
        record("startWizard() step()==1", w.step() == 1,
               "got " + stepStr(w.step()));
        record("startWizard() !onClassList()", !w.onClassList(),
               "onClassList() true after startWizard");
    }

    // advance(): 1->2->3->4->5 and clamps at 5 (v1031 §2).
    {
        Wizard w;
        w.startWizard();
        record("advance() 1->2 returns true", w.advance() && w.step() == 2,
               "got " + stepStr(w.step()));
        record("advance() 2->3 returns true", w.advance() && w.step() == 3,
               "got " + stepStr(w.step()));
        record("advance() 3->4 returns true", w.advance() && w.step() == 4,
               "got " + stepStr(w.step()));
        record("advance() 4->5 returns true", w.advance() && w.step() == 5,
               "got " + stepStr(w.step()));
        record("advance() at 5 returns false", w.advance() == false,
               "advance() returned true at kConfirmStep");
        record("advance() at 5 clamps to 5", w.step() == 5,
               "got " + stepStr(w.step()));
        record("onConfirm() at step 5", w.onConfirm(),
               "onConfirm() false at step 5");
    }

    // back(): 5->4->3->2->1->0; returns true when it reaches 0 (0x584390 save).
    {
        Wizard w;
        w.startWizard();
        w.advance();
        w.advance();
        w.advance();
        w.advance();  // step 5
        record("back() 5->4 returns false", w.back() == false && w.step() == 4,
               "got " + stepStr(w.step()));
        record("back() 4->3 returns false", w.back() == false && w.step() == 3,
               "got " + stepStr(w.step()));
        record("back() 3->2 returns false", w.back() == false && w.step() == 2,
               "got " + stepStr(w.step()));
        record("back() 2->1 returns false", w.back() == false && w.step() == 1,
               "got " + stepStr(w.step()));
        record("back() 1->0 returns true", w.back() == true && w.step() == 0,
               "got " + stepStr(w.step()));
        record("back() at 0 returns false", w.back() == false,
               "back() returned true at kClassListStep");
        record("back() at 0 stays 0", w.step() == 0, "got " + stepStr(w.step()));
        record("onClassList() after back to 0", w.onClassList(),
               "onClassList() false at step 0");
    }

    // stepForward(bool): grounded direction primitive (0x5D5E50).
    {
        Wizard w;
        w.startWizard();
        record("stepForward(true) advances 1->2",
               w.stepForward(true) && w.step() == 2, "got " + stepStr(w.step()));
        record("stepForward(false) backs 2->1 without reaching 0",
               w.stepForward(false) == false && w.step() == 1,
               "got " + stepStr(w.step()));
        record("stepForward(false) 1->0 returns true",
               w.stepForward(false) == true && w.step() == 0,
               "got " + stepStr(w.step()));
    }

    // modeForStep mapping + hasMode (v1031 §2 jump table: 1=mode2, 2=mode1,
    // 3=mode0; steps 0/4/5 have no mode).
    {
        Wizard w;
        record("modeForStep(1)==Specialization",
               w.modeForStep(kSpecializationStep) == RowMode::Specialization,
               "mode mismatch at step 1");
        record("modeForStep(2)==FavoredAttributes",
               w.modeForStep(kFavoredAttributesStep) == RowMode::FavoredAttributes,
               "mode mismatch at step 2");
        record("modeForStep(3)==MajorSkills",
               w.modeForStep(kMajorSkillsStep) == RowMode::MajorSkills,
               "mode mismatch at step 3");
        record("hasMode(1) true", w.hasMode(kSpecializationStep),
               "hasMode(1) false");
        record("hasMode(2) true", w.hasMode(kFavoredAttributesStep),
               "hasMode(2) false");
        record("hasMode(3) true", w.hasMode(kMajorSkillsStep),
               "hasMode(3) false");
        record("hasMode(0) false", !w.hasMode(kClassListStep),
               "hasMode(0) true");
        record("hasMode(4) false", !w.hasMode(kNameStep), "hasMode(4) true");
        record("hasMode(5) false", !w.hasMode(kConfirmStep), "hasMode(5) true");
    }

    // onNameEntered(true) at step 4 -> 5 (0x597761 add +1).
    {
        Wizard w;
        w.startWizard();
        w.advance();
        w.advance();
        w.advance();  // step 4
        record("at kNameStep before name entry", w.step() == 4,
               "got " + stepStr(w.step()));
        w.onNameEntered(true);
        record("onNameEntered(true) at 4 -> 5", w.step() == 5,
               "got " + stepStr(w.step()));
        record("onConfirm() after onNameEntered(true)", w.onConfirm(),
               "onConfirm() false at step 5");
    }

    // onNameEntered(false) at step 4 -> 3 (0x597767 add -1, one step back).
    {
        Wizard w;
        w.startWizard();
        w.advance();
        w.advance();
        w.advance();  // step 4
        w.onNameEntered(false);
        record("onNameEntered(false) at 4 -> 3", w.step() == 3,
               "got " + stepStr(w.step()));
    }

    // onNameEntered outside step 4 leaves the step unchanged.
    {
        Wizard w;
        w.startWizard();
        w.onNameEntered(true);
        record("onNameEntered(true) at step 1 is a no-op", w.step() == 1,
               "got " + stepStr(w.step()));
    }

    return getFailCount() == 0;
}
