#include "menu_controller_tests.h"

#include "../ui/class_menu_controller.h"
#include "../ui/skills_menu_controller.h"

#include <android/log.h>
#include <cstdint>
#include <string>

#define LOG_TAG "MenuControllerTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace sm = oblivion::ui::skillsmenu;
namespace cm = oblivion::ui::classmenu;

namespace {

std::string rowsStr(const std::vector<int>& v) {
    std::string s = "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) s += ",";
        s += std::to_string(v[i]);
    }
    return s + "]";
}

std::string formIDStr(uint32_t id) {
    return "formID=" + std::to_string(id);
}

}  // namespace

void MenuControllerTests::record(const std::string& name, bool passed,
                                 const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int MenuControllerTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int MenuControllerTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string MenuControllerTests::getSummary() const {
    return "MenuController Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool MenuControllerTests::runAllTests() {
    results.clear();

    // ------------------------------------------------------------------
    // SkillsMenu controller (ui/skills_menu_controller.h)
    // ------------------------------------------------------------------

    // Mode -> row count / required count (v678 §7: 21 rows, required 7 for
    // major skills; v692: 特化 1 / 得意属性 2 / 主要技能 7).
    {
        sm::Controller c(sm::RowMode::MajorSkills);
        record("SkillsMenu Controller(MajorSkills) rowCount()==21", c.rowCount() == 21,
               "got " + std::to_string(c.rowCount()));
        record("SkillsMenu Controller(MajorSkills) requiredCount()==7", c.requiredCount() == 7,
               "got " + std::to_string(c.requiredCount()));
        record("SkillsMenu Controller(MajorSkills) not complete initially", !c.isComplete(),
               "isComplete() true with no rows selected");
    }

    // tapRow inside row 3 (x=5, y=3*55+10=175; kRowStride 55) toggles row 3,
    // a second tap untoggles (Selection::toggle flips 0xFB1).
    {
        sm::Controller c(sm::RowMode::MajorSkills);
        const float x = 5.0f;
        const float y = 3.0f * 55.0f + 10.0f;
        const bool first = c.tapRow(x, y);
        record("SkillsMenu tapRow inside row 3 returns true", first,
               "tapRow returned false");
        record("SkillsMenu tapRow inside row 3 selects row 3", c.selection().isSelected(3),
               "row 3 not selected; selected=" + rowsStr(c.selection().selectedRows()));
        const bool second = c.tapRow(x, y);
        record("SkillsMenu second tapRow inside row 3 returns true", second,
               "tapRow returned false");
        record("SkillsMenu second tapRow inside row 3 untoggles row 3",
               !c.selection().isSelected(3),
               "row 3 still selected; selected=" + rowsStr(c.selection().selectedRows()));
    }

    // tapRow outside the list returns false and changes nothing. The list is
    // kRowWidth 270 wide and rowCount*55 tall (kRowStride 55).
    {
        sm::Controller c(sm::RowMode::MajorSkills);
        c.tapRow(5.0f, 3.0f * 55.0f + 10.0f);  // select row 3 first
        const std::vector<int> before = c.selection().selectedRows();
        record("SkillsMenu tapRow x<0 returns false", c.tapRow(-1.0f, 10.0f) == false,
               "tapRow(-1,10) returned true");
        record("SkillsMenu tapRow x>=270 returns false", c.tapRow(270.0f, 10.0f) == false,
               "tapRow(270,10) returned true");
        record("SkillsMenu tapRow y<0 returns false", c.tapRow(5.0f, -1.0f) == false,
               "tapRow(5,-1) returned true");
        record("SkillsMenu tapRow y>=rowCount*55 returns false",
               c.tapRow(5.0f, 21.0f * 55.0f) == false, "tapRow(5,1155) returned true");
        record("SkillsMenu outside taps change nothing",
               c.selection().selectedRows() == before,
               "before=" + rowsStr(before) + " after=" +
                   rowsStr(c.selection().selectedRows()));
    }

    // setMode(Specialization) rebuilds the page: rowCount 3, required 1,
    // selection reset (Selection::setMode).
    {
        sm::Controller c(sm::RowMode::MajorSkills);
        c.tapRow(5.0f, 10.0f);  // select row 0 before switching
        c.setMode(sm::RowMode::Specialization);
        record("SkillsMenu setMode(Specialization) rowCount()==3", c.rowCount() == 3,
               "got " + std::to_string(c.rowCount()));
        record("SkillsMenu setMode(Specialization) requiredCount()==1",
               c.requiredCount() == 1, "got " + std::to_string(c.requiredCount()));
        record("SkillsMenu setMode(Specialization) selection reset",
               c.selection().selectedCount() == 0,
               "selectedCount=" + std::to_string(c.selection().selectedCount()));
        record("SkillsMenu setMode(Specialization) row 0 not selected",
               !c.selection().isSelected(0), "row 0 selected after setMode");
    }

    // ------------------------------------------------------------------
    // ClassMenu controller (ui/class_menu_controller.h)
    // ------------------------------------------------------------------

    const std::vector<cm::ClassEntry> classes = {
        {0x00000100u, "Witchhunter", true},  // index 0 -> row 2
        {0x00000101u, "Acrobat", true},      // index 1 -> row 0
        {0x00000102u, "Mage", true},         // index 2 -> row 1
        {0x00000103u, "NPCOnly", false},     // filtered (not playable)
    };
    const std::vector<int> order = cm::buildClassRowOrder(classes);  // {1,2,0}

    // setClasses filters non-playable entries and sorts by name; rowCount is
    // the playable count (buildClassRowOrder = v716 §1 playable filter).
    {
        cm::Controller c;
        c.setClasses(classes);
        record("ClassMenu setClasses rowCount()==playable count (3)",
               c.rowCount() == 3, "got " + std::to_string(c.rowCount()));
        record("ClassMenu setClasses filters non-playable (rowCount < entries)",
               c.rowCount() == static_cast<int>(order.size()),
               "rowCount=" + std::to_string(c.rowCount()) +
                   " order=" + rowsStr(order));
        // The row -> entry mapping must match buildClassRowOrder. Probe every
        // row via selectedFormID.
        bool orderMatches = true;
        std::string detail;
        for (int r = 0; r < c.rowCount(); ++r) {
            c.setSelectedRow(r);
            const uint32_t expected =
                classes[static_cast<std::size_t>(order[static_cast<std::size_t>(r)])].formID;
            const uint32_t got = c.selectedFormID(classes);
            if (got != expected) {
                orderMatches = false;
                detail = "row " + std::to_string(r) + " expected " +
                         formIDStr(expected) + " got " + formIDStr(got);
                break;
            }
        }
        record("ClassMenu row order matches buildClassRowOrder", orderMatches, detail);
    }

    // tapRow inside row 1 (x=5, y=1*50+5=55; kClassRowHeight 50) selects row 1;
    // selectedFormID returns that row's entry formID (order[1]=2 -> 0x102).
    {
        cm::Controller c;
        c.setClasses(classes);
        const bool tapped = c.tapRow(5.0f, 1.0f * 50.0f + 5.0f);
        record("ClassMenu tapRow inside row 1 returns true", tapped,
               "tapRow returned false");
        record("ClassMenu tapRow inside row 1 selects row 1", c.selectedRow() == 1,
               "selectedRow=" + std::to_string(c.selectedRow()));
        const uint32_t expected =
            classes[static_cast<std::size_t>(order[1])].formID;
        record("ClassMenu selectedFormID returns row 1 entry formID",
               c.selectedFormID(classes) == expected,
               "got " + formIDStr(c.selectedFormID(classes)) + " expected " +
                   formIDStr(expected));
        record("ClassMenu selectedFormID == 0x102",
               c.selectedFormID(classes) == 0x00000102u,
               "got " + formIDStr(c.selectedFormID(classes)));
    }

    // tapRow outside the list returns false and keeps the selection. The list
    // is kClassRowWidth 250 wide and rowCount*50 tall (kClassRowHeight 50).
    {
        cm::Controller c;
        c.setClasses(classes);
        c.tapRow(5.0f, 1.0f * 50.0f + 5.0f);  // select row 1
        const int before = c.selectedRow();
        record("ClassMenu tapRow x>=250 returns false", c.tapRow(250.0f, 5.0f) == false,
               "tapRow(250,5) returned true");
        record("ClassMenu tapRow y>=rowCount*50 returns false",
               c.tapRow(5.0f, 3.0f * 50.0f) == false, "tapRow(5,150) returned true");
        record("ClassMenu tapRow y<0 returns false", c.tapRow(5.0f, -1.0f) == false,
               "tapRow(5,-1) returned true");
        record("ClassMenu tapRow x<0 returns false", c.tapRow(-1.0f, 5.0f) == false,
               "tapRow(-1,5) returned true");
        record("ClassMenu outside taps keep the selection", c.selectedRow() == before,
               "before=" + std::to_string(before) + " after=" +
                   std::to_string(c.selectedRow()));
    }

    // hitTestRow geometry (class_menu.xml L478-491): row = localY / 50, valid
    // only inside [0,rowCount) with 0 <= localX < 250.
    {
        cm::Controller c;
        c.setClasses(classes);
        record("ClassMenu hitTestRow(5,55)==1", c.hitTestRow(5.0f, 55.0f) == 1,
               "got " + std::to_string(c.hitTestRow(5.0f, 55.0f)));
        record("ClassMenu hitTestRow(5,49)==0", c.hitTestRow(5.0f, 49.0f) == 0,
               "got " + std::to_string(c.hitTestRow(5.0f, 49.0f)));
        record("ClassMenu hitTestRow(5,50)==1 (row boundary)", c.hitTestRow(5.0f, 50.0f) == 1,
               "got " + std::to_string(c.hitTestRow(5.0f, 50.0f)));
        record("ClassMenu hitTestRow(249,5)==0 (last x inside)",
               c.hitTestRow(249.0f, 5.0f) == 0,
               "got " + std::to_string(c.hitTestRow(249.0f, 5.0f)));
        record("ClassMenu hitTestRow(250,5)==-1 (x at width)",
               c.hitTestRow(250.0f, 5.0f) == -1,
               "got " + std::to_string(c.hitTestRow(250.0f, 5.0f)));
        record("ClassMenu hitTestRow(5,150)==-1 (y past rows)",
               c.hitTestRow(5.0f, 150.0f) == -1,
               "got " + std::to_string(c.hitTestRow(5.0f, 150.0f)));
    }

    // setSelectedRow delegates to ClassSelection: out-of-range rejected
    // (v692 §5 single selection [menu+0x44]).
    {
        cm::Controller c;
        c.setClasses(classes);
        record("ClassMenu setSelectedRow(999) returns false", c.setSelectedRow(999) == false,
               "setSelectedRow(999) returned true");
        record("ClassMenu setSelectedRow(-1) returns false", c.setSelectedRow(-1) == false,
               "setSelectedRow(-1) returned true");
        record("ClassMenu setSelectedRow(2) returns true", c.setSelectedRow(2) == true,
               "setSelectedRow(2) returned false");
        record("ClassMenu selectedRow()==2 after setSelectedRow(2)", c.selectedRow() == 2,
               "got " + std::to_string(c.selectedRow()));
    }

    // Empty class list: no rows, no selection, selectedFormID 0.
    {
        cm::Controller c;
        record("ClassMenu rowCount()==0 before setClasses", c.rowCount() == 0,
               "got " + std::to_string(c.rowCount()));
        record("ClassMenu selectedRow()==-1 before setClasses", c.selectedRow() == -1,
               "got " + std::to_string(c.selectedRow()));
        c.setClasses({});
        record("ClassMenu setClasses({}) rowCount()==0", c.rowCount() == 0,
               "got " + std::to_string(c.rowCount()));
        record("ClassMenu setClasses({}) selectedRow()==-1", c.selectedRow() == -1,
               "got " + std::to_string(c.selectedRow()));
        record("ClassMenu selectedFormID on empty list == 0",
               c.selectedFormID(classes) == 0,
               "got " + formIDStr(c.selectedFormID(classes)));
    }

    return getFailCount() == 0;
}
