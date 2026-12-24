#include "skills_menu_panel_tests.h"

#include "../ui/skills_menu_panel.h"

#include <android/log.h>
#include <string>

#define LOG_TAG "SkillsMenuPanelTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

using oblivion::ui::skillsmenu::RowMode;

}  // namespace

void SkillsMenuPanelTests::record(const std::string& name, bool passed,
                                  const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int SkillsMenuPanelTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int SkillsMenuPanelTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string SkillsMenuPanelTests::getSummary() const {
    return "SkillsMenuPanel Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool SkillsMenuPanelTests::runAllTests() {
    results.clear();

    // --- mode / row counts (delegated to the stage 6 controller) ---
    {
        SkillsMenuPanel p;
        p.init();
        p.setMode(RowMode::MajorSkills);
        record("setMode(MajorSkills): rowCount==21", p.rowCount() == 21,
               "got " + std::to_string(p.rowCount()));
        record("setMode(MajorSkills): requiredCount==7", p.requiredCount() == 7,
               "got " + std::to_string(p.requiredCount()));
        record("setMode(MajorSkills): mode round-trips", p.mode() == RowMode::MajorSkills,
               "got " + std::to_string(static_cast<int>(p.mode())));

        // setMode resets the selection (Selection::setMode rebuilds the flags).
        p.tapLocal(5.0f, 10.0f);  // row 0
        const bool selectedBefore = p.isRowSelected(0);
        p.setMode(RowMode::Specialization);
        record("setMode(Specialization): rowCount==3", p.rowCount() == 3,
               "got " + std::to_string(p.rowCount()));
        record("setMode(Specialization): requiredCount==1", p.requiredCount() == 1,
               "got " + std::to_string(p.requiredCount()));
        record("setMode resets the selection", selectedBefore && !p.isRowSelected(0),
               "before=" + std::to_string(selectedBefore) +
                   " after=" + std::to_string(p.isRowSelected(0)));
    }

    // --- isComplete / required count delegation ---
    {
        SkillsMenuPanel p;
        p.init();
        p.setMode(RowMode::MajorSkills);
        const bool startIncomplete = !p.isComplete();
        // Select exactly the 7 required rows (0..6); row 6 top is 6*55=330.
        for (int row = 0; row < 7; ++row) {
            p.tapLocal(10.0f, static_cast<float>(row) * 55.0f + 10.0f);
        }
        const bool complete = p.isComplete();
        p.tapLocal(10.0f, 10.0f);  // untoggle row 0 -> 6 of 7
        const bool incompleteAgain = !p.isComplete();
        record("isComplete: 7/7 selected -> true, 6/7 -> false",
               startIncomplete && complete && incompleteAgain,
               "start=" + std::to_string(startIncomplete) + " complete=" +
                   std::to_string(complete));
    }

    // --- caller-supplied label provider ---
    {
        SkillsMenuPanel p;
        p.init();
        p.setMode(RowMode::MajorSkills);
        record("rowLabel without a provider is empty", p.rowLabel(0).empty(),
               "got '" + p.rowLabel(0) + "'");

        p.setLabelProvider(
            [](int av) { return std::string("AV") + std::to_string(av); });
        const int av0 = oblivion::ui::skillsmenu::avIndexForRow(RowMode::MajorSkills, 0);
        record("avIndexForRow(MajorSkills,0)==0x0C", av0 == 0x0C,
               "got " + std::to_string(av0));
        record("rowLabel(0) == provider(avIndexForRow(MajorSkills,0))",
               p.rowLabel(0) == "AV12" &&
                   p.rowLabel(0) == (std::string("AV") + std::to_string(av0)),
               "got '" + p.rowLabel(0) + "'");
        record("rowLabel(20) == AV32 (0x0C+20)", p.rowLabel(20) == "AV32",
               "got '" + p.rowLabel(20) + "'");
        record("rowLabel(-1) is empty", p.rowLabel(-1).empty(),
               "got '" + p.rowLabel(-1) + "'");
        record("rowLabel(21) is empty (out of range)", p.rowLabel(21).empty(),
               "got '" + p.rowLabel(21) + "'");

        // Specialization has no AV binding (avIndexForRow -> -1) -> "".
        p.setMode(RowMode::Specialization);
        record("rowLabel on Specialization is empty (no AV binding)",
               p.rowLabel(0).empty(), "got '" + p.rowLabel(0) + "'");
    }

    // --- tapLocal (pane-local tap -> controller toggle) ---
    {
        SkillsMenuPanel p;
        p.init();
        p.setMode(RowMode::MajorSkills);
        // Row 2 spans pane-local y in [110, 165), x in [0, 270).
        const bool first = p.tapLocal(10.0f, 120.0f);
        record("tapLocal inside row 2 selects it", first && p.isRowSelected(2),
               "ret=" + std::to_string(first) +
                   " sel=" + std::to_string(p.isRowSelected(2)));
        const bool second = p.tapLocal(10.0f, 120.0f);
        record("tapLocal again untoggles row 2", second && !p.isRowSelected(2),
               "ret=" + std::to_string(second) +
                   " sel=" + std::to_string(p.isRowSelected(2)));

        p.tapLocal(10.0f, 120.0f);  // re-select row 2
        const bool outXLo = p.tapLocal(-1.0f, 120.0f);
        const bool outXHi = p.tapLocal(270.0f, 120.0f);
        const bool outY = p.tapLocal(10.0f, 21.0f * 55.0f);
        record("tapLocal outside every row returns false",
               !outXLo && !outXHi && !outY,
               "xLo=" + std::to_string(outXLo) + " xHi=" + std::to_string(outXHi) +
                   " y=" + std::to_string(outY));
        record("tapLocal outside leaves the selection unchanged",
               p.isRowSelected(2) && !p.isRowSelected(1),
               "row2=" + std::to_string(p.isRowSelected(2)));
    }

    // --- hitTestRow (stage 4 layout) ---
    {
        SkillsMenuPanel p;
        p.init();
        p.setMode(RowMode::MajorSkills);
        record("hitTestRow(5,10)==0", p.hitTestRow(5.0f, 10.0f) == 0,
               "got " + std::to_string(p.hitTestRow(5.0f, 10.0f)));
        record("hitTestRow(5,175)==3", p.hitTestRow(5.0f, 175.0f) == 3,
               "got " + std::to_string(p.hitTestRow(5.0f, 175.0f)));
        record("hitTestRow(5,54.9)==0 (row 0)", p.hitTestRow(5.0f, 54.9f) == 0,
               "got " + std::to_string(p.hitTestRow(5.0f, 54.9f)));
        record("hitTestRow(5,55)==1 (row 1)", p.hitTestRow(5.0f, 55.0f) == 1,
               "got " + std::to_string(p.hitTestRow(5.0f, 55.0f)));
        record("hitTestRow(5,20*55+10)==20 (last row)",
               p.hitTestRow(5.0f, 20.0f * 55.0f + 10.0f) == 20,
               "got " + std::to_string(p.hitTestRow(5.0f, 20.0f * 55.0f + 10.0f)));
        record("hitTestRow(-1,10)==-1 (x<0)", p.hitTestRow(-1.0f, 10.0f) == -1,
               "got " + std::to_string(p.hitTestRow(-1.0f, 10.0f)));
        record("hitTestRow(270,10)==-1 (x==kRowWidth)",
               p.hitTestRow(270.0f, 10.0f) == -1,
               "got " + std::to_string(p.hitTestRow(270.0f, 10.0f)));
        record("hitTestRow(5,21*55)==-1 (past the last row)",
               p.hitTestRow(5.0f, 21.0f * 55.0f) == -1,
               "got " + std::to_string(p.hitTestRow(5.0f, 21.0f * 55.0f)));
        record("hitTestRow == stage-4 hitTestRow(.., rowCount())",
               p.hitTestRow(5.0f, 10.0f) ==
                   oblivion::ui::skillsmenu::hitTestRow(5.0f, 10.0f, p.rowCount()) &&
                   p.hitTestRow(5.0f, 175.0f) ==
                       oblivion::ui::skillsmenu::hitTestRow(5.0f, 175.0f, p.rowCount()));

        // The hit-test follows the mode's row count.
        p.setMode(RowMode::Specialization);
        record("hitTestRow follows the mode row count (Specialization: 3 rows)",
               p.hitTestRow(5.0f, 110.0f) == 2 && p.hitTestRow(5.0f, 165.0f) == -1,
               "row2=" + std::to_string(p.hitTestRow(5.0f, 110.0f)) +
                   " row3=" + std::to_string(p.hitTestRow(5.0f, 165.0f)));
    }

    // --- heading ---
    {
        SkillsMenuPanel p;
        p.init();
        record("heading() defaults to empty", p.heading().empty());
        p.setHeading("Major Skills");
        record("heading() round-trips", p.heading() == "Major Skills",
               "got '" + p.heading() + "'");
    }

    return getFailCount() == 0;
}
