#include "skills_menu_rows_tests.h"

#include "../ui/skills_menu_rows.h"
#include "../ui/skills_menu_selection.h"

#include <android/log.h>
#include <cstdint>
#include <string>

#define LOG_TAG "SkillsMenuRowsTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

using oblivion::ui::skillsmenu::RowMode;

std::string ptrStr(const char* s) { return s != nullptr ? std::string(s) : std::string("<null>"); }

}  // namespace

void SkillsMenuRowsTests::record(const std::string& name, bool passed,
                                 const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int SkillsMenuRowsTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int SkillsMenuRowsTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string SkillsMenuRowsTests::getSummary() const {
    return "SkillsMenuRows Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool SkillsMenuRowsTests::runAllTests() {
    results.clear();

    using namespace oblivion::ui::skillsmenu;

    // Row counts per mode (v678 §1: mode 0 = 21 skills, mode 1 = 8 attributes,
    // mode 2 = 3 fixed specialization rows, mode 3 = data-driven list).
    record("rowCount(MajorSkills)==21", rowCount(RowMode::MajorSkills) == 21,
           "got " + std::to_string(rowCount(RowMode::MajorSkills)));
    record("rowCount(FavoredAttributes)==8", rowCount(RowMode::FavoredAttributes) == 8,
           "got " + std::to_string(rowCount(RowMode::FavoredAttributes)));
    record("rowCount(Specialization)==3", rowCount(RowMode::Specialization) == 3,
           "got " + std::to_string(rowCount(RowMode::Specialization)));
    record("rowCount(BirthSign)==0", rowCount(RowMode::BirthSign) == 0,
           "got " + std::to_string(rowCount(RowMode::BirthSign)));

    // AV index mapping (v678 §2: skills = 0x0C + i, attributes = i).
    record("avIndexForRow(MajorSkills,0)==0x0C", avIndexForRow(RowMode::MajorSkills, 0) == 0x0C,
           "got " + std::to_string(avIndexForRow(RowMode::MajorSkills, 0)));
    record("avIndexForRow(MajorSkills,20)==0x20", avIndexForRow(RowMode::MajorSkills, 20) == 0x20,
           "got " + std::to_string(avIndexForRow(RowMode::MajorSkills, 20)));
    record("avIndexForRow(MajorSkills,21)==-1", avIndexForRow(RowMode::MajorSkills, 21) == -1,
           "got " + std::to_string(avIndexForRow(RowMode::MajorSkills, 21)));
    record("avIndexForRow(FavoredAttributes,0)==0",
           avIndexForRow(RowMode::FavoredAttributes, 0) == 0,
           "got " + std::to_string(avIndexForRow(RowMode::FavoredAttributes, 0)));
    record("avIndexForRow(FavoredAttributes,7)==7",
           avIndexForRow(RowMode::FavoredAttributes, 7) == 7,
           "got " + std::to_string(avIndexForRow(RowMode::FavoredAttributes, 7)));
    record("avIndexForRow(FavoredAttributes,8)==-1",
           avIndexForRow(RowMode::FavoredAttributes, 8) == -1,
           "got " + std::to_string(avIndexForRow(RowMode::FavoredAttributes, 8)));
    record("avIndexForRow(Specialization,0)==-1",
           avIndexForRow(RowMode::Specialization, 0) == -1,
           "got " + std::to_string(avIndexForRow(RowMode::Specialization, 0)));

    // Specialization labels (v1031 §5 U-3: GMST defaults Combat/Magic/Stealth).
    record("specializationLabel(0)==Combat", std::string(specializationLabel(0)) == "Combat",
           "got '" + ptrStr(specializationLabel(0)) + "'");
    record("specializationLabel(1)==Magic", std::string(specializationLabel(1)) == "Magic",
           "got '" + ptrStr(specializationLabel(1)) + "'");
    record("specializationLabel(2)==Stealth", std::string(specializationLabel(2)) == "Stealth",
           "got '" + ptrStr(specializationLabel(2)) + "'");
    record("specializationLabel(3)==\"\"", std::string(specializationLabel(3)).empty(),
           "got '" + ptrStr(specializationLabel(3)) + "'");

    // Row template name resolution (v1031 §1 human decision: primary
    // "skills_template", fallback "chargen_skill_template").
    {
        auto onlyPrimary = [](const char* n) { return std::string(n) == "skills_template"; };
        const char* r = resolveRowTemplateName(onlyPrimary);
        record("resolveRowTemplateName(only skills_template)==skills_template",
               std::string(r) == "skills_template", "got '" + ptrStr(r) + "'");
    }
    {
        auto onlyFallback = [](const char* n) {
            return std::string(n) == "chargen_skill_template";
        };
        const char* r = resolveRowTemplateName(onlyFallback);
        record("resolveRowTemplateName(only chargen_skill_template)==chargen_skill_template",
               std::string(r) == "chargen_skill_template", "got '" + ptrStr(r) + "'");
    }
    {
        auto neither = [](const char*) { return false; };
        const char* r = resolveRowTemplateName(neither);
        record("resolveRowTemplateName(neither)==\"\"", std::string(r).empty(),
               "got '" + ptrStr(r) + "'");
    }
    // Primary wins when both are registered.
    {
        auto both = [](const char*) { return true; };
        const char* r = resolveRowTemplateName(both);
        record("resolveRowTemplateName(both)==skills_template",
               std::string(r) == "skills_template", "got '" + ptrStr(r) + "'");
    }

    // Row trait ids written by FUN_005d6270 (v678 §4).
    record("kListIndexTrait==0xFAA", kListIndexTrait == 0xFAAu,
           "got " + std::to_string(kListIndexTrait));
    record("kLabelTrait==0xFAF", kLabelTrait == 0xFAFu,
           "got " + std::to_string(kLabelTrait));
    record("kAvTrait==0xFB0", kAvTrait == 0xFB0u,
           "got " + std::to_string(kAvTrait));
    record("kSelectedTrait==0xFB1", kSelectedTrait == 0xFB1u,
           "got " + std::to_string(kSelectedTrait));
    record("kHeadingTrait==0xFB3", kHeadingTrait == 0xFB3u,
           "got " + std::to_string(kHeadingTrait));

    // Selection model (ui/skills_menu_selection.h). Canon: v678 §7
    // ([SkillsMenu+0x44] required count 7/2), v692 (特化 1 + 得意属性 2 +
    // 主要技能 7), v687 §4 (handler 0x5D5E50 toggles 0xFB1). The max is NOT
    // enforced here (see the header; 未確認 in docs/evidence/009/stage2.md).
    record("requiredSelectionCount(MajorSkills)==7",
           requiredSelectionCount(RowMode::MajorSkills) == 7,
           "got " + std::to_string(requiredSelectionCount(RowMode::MajorSkills)));
    record("requiredSelectionCount(FavoredAttributes)==2",
           requiredSelectionCount(RowMode::FavoredAttributes) == 2,
           "got " + std::to_string(requiredSelectionCount(RowMode::FavoredAttributes)));
    record("requiredSelectionCount(Specialization)==1",
           requiredSelectionCount(RowMode::Specialization) == 1,
           "got " + std::to_string(requiredSelectionCount(RowMode::Specialization)));
    record("requiredSelectionCount(BirthSign)==0",
           requiredSelectionCount(RowMode::BirthSign) == 0,
           "got " + std::to_string(requiredSelectionCount(RowMode::BirthSign)));

    // Toggle lifecycle in the default mode.
    {
        Selection sel(RowMode::MajorSkills);
        record("Selection(MajorSkills).rowCount()==21", sel.rowCount() == 21,
               "got " + std::to_string(sel.rowCount()));
        record("Selection(MajorSkills).selectedCount()==0", sel.selectedCount() == 0,
               "got " + std::to_string(sel.selectedCount()));
        record("Selection(MajorSkills).!isComplete()", !sel.isComplete(),
               "isComplete() true with 0 selected");

        record("Selection.toggle(3) returns true", sel.toggle(3) == true,
               "toggle(3) returned false");
        record("Selection.toggle(3) selects row 3", sel.isSelected(3),
               "row 3 not selected");
        record("Selection.toggle(3) selectedCount()==1", sel.selectedCount() == 1,
               "got " + std::to_string(sel.selectedCount()));

        record("Selection.toggle(3) again returns true", sel.toggle(3) == true,
               "second toggle(3) returned false");
        record("Selection.toggle(3) again deselects", !sel.isSelected(3),
               "row 3 still selected");
        record("Selection.toggle(3) twice selectedCount()==0", sel.selectedCount() == 0,
               "got " + std::to_string(sel.selectedCount()));
    }

    // setMode resets the selection and follows the new mode's row count.
    {
        Selection sel(RowMode::MajorSkills);
        sel.toggle(5);
        sel.setMode(RowMode::FavoredAttributes);
        record("Selection.setMode resets selectedCount()==0", sel.selectedCount() == 0,
               "got " + std::to_string(sel.selectedCount()));
        record("Selection.setMode follows rowCount()==8", sel.rowCount() == 8,
               "got " + std::to_string(sel.rowCount()));
        record("Selection.setMode changes mode()", sel.mode() == RowMode::FavoredAttributes,
               "mode() mismatch");
    }

    // Out-of-range access is inert (no change).
    {
        Selection sel(RowMode::MajorSkills);
        sel.toggle(2);
        const int before = sel.selectedCount();
        record("Selection.toggle(-1)==false", sel.toggle(-1) == false,
               "toggle(-1) returned true");
        record("Selection.toggle(-1) no change", sel.selectedCount() == before,
               "selectedCount changed to " + std::to_string(sel.selectedCount()));
        record("Selection.toggle(rowCount())==false", sel.toggle(sel.rowCount()) == false,
               "toggle(rowCount()) returned true");
        record("Selection.toggle(rowCount()) no change", sel.selectedCount() == before,
               "selectedCount changed to " + std::to_string(sel.selectedCount()));
        record("Selection.isSelected(999)==false", !sel.isSelected(999),
               "isSelected(999) true");
    }

    // isComplete() only when the required count is reached.
    {
        Selection spec(RowMode::Specialization);
        record("Selection(Specialization) not complete at 0", !spec.isComplete(),
               "complete with 0 selected");
        spec.toggle(0);
        record("Selection(Specialization) complete at 1", spec.isComplete(),
               "not complete at 1 selected");

        Selection fav(RowMode::FavoredAttributes);
        fav.toggle(0);
        record("Selection(FavoredAttributes) not complete at 1", !fav.isComplete(),
               "complete at 1 selected");
        fav.toggle(1);
        record("Selection(FavoredAttributes) complete at 2", fav.isComplete(),
               "not complete at 2 selected");

        Selection major(RowMode::MajorSkills);
        for (int i = 0; i < 6; ++i) major.toggle(i);
        record("Selection(MajorSkills) not complete at 6", !major.isComplete(),
               "complete at 6 selected");
        major.toggle(6);
        record("Selection(MajorSkills) complete at 7", major.isComplete(),
               "not complete at 7 selected");
    }

    // selectedRows() returns ascending indices.
    {
        Selection sel(RowMode::MajorSkills);
        sel.toggle(20);
        sel.toggle(0);
        sel.toggle(7);
        const std::vector<int> rows = sel.selectedRows();
        const std::vector<int> expected{0, 7, 20};
        record("Selection.selectedRows() ascending", rows == expected,
               "got " + std::to_string(rows.size()) + " row(s)");
    }

    return getFailCount() == 0;
}
