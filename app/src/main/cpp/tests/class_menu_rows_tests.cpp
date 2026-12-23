#include "class_menu_rows_tests.h"

#include "../ui/class_menu_rows.h"

#include <android/log.h>
#include <algorithm>
#include <cstdint>
#include <string>

#define LOG_TAG "ClassMenuRowsTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

using oblivion::ui::classmenu::ClassEntry;

std::string ptrStr(const char* s) { return s != nullptr ? std::string(s) : std::string("<null>"); }

std::string orderStr(const std::vector<int>& v) {
    std::string s = "[";
    for (std::size_t i = 0; i < v.size(); ++i) {
        if (i != 0) s += ",";
        s += std::to_string(v[i]);
    }
    return s + "]";
}

bool contains(const std::vector<int>& v, int x) {
    return std::find(v.begin(), v.end(), x) != v.end();
}

}  // namespace

void ClassMenuRowsTests::record(const std::string& name, bool passed,
                                const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int ClassMenuRowsTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int ClassMenuRowsTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string ClassMenuRowsTests::getSummary() const {
    return "ClassMenuRows Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool ClassMenuRowsTests::runAllTests() {
    results.clear();

    using namespace oblivion::ui::classmenu;

    // buildClassRowOrder: playable filter ([class+0x60] bit0, v716 §1) plus
    // ascending name sort (comparator 0x596C20, v692 §2). Names prove sorting.
    {
        std::vector<ClassEntry> classes = {
            {0x00000100u, "Witchhunter", true},
            {0x00000101u, "Acrobat", true},
            {0x00000102u, "Mage", true},
            {0x00000103u, "NPCOnly", false},
        };
        const std::vector<int> order = buildClassRowOrder(classes);
        const std::vector<int> expected{1, 2, 0};  // Acrobat, Mage, Witchhunter
        record("buildClassRowOrder filters non-playable (size==3)", order.size() == 3,
               "got " + std::to_string(order.size()));
        record("buildClassRowOrder sorts by name ascending", order == expected,
               "got " + orderStr(order));
        record("buildClassRowOrder excludes non-playable index 3", !contains(order, 3),
               "non-playable index 3 present");
    }
    {
        // Duplicate names keep the ascending index order (stable sort).
        std::vector<ClassEntry> classes = {
            {0x00000200u, "Mage", true},
            {0x00000201u, "Acrobat", true},
            {0x00000202u, "Mage", true},
        };
        const std::vector<int> order = buildClassRowOrder(classes);
        const std::vector<int> expected{1, 0, 2};  // Acrobat, Mage(0), Mage(2)
        record("buildClassRowOrder duplicate names tie by ascending index", order == expected,
               "got " + orderStr(order));
    }
    {
        // Every entry non-playable -> empty order.
        std::vector<ClassEntry> classes = {
            {0x00000300u, "NPC1", false},
            {0x00000301u, "NPC2", false},
        };
        record("buildClassRowOrder all non-playable -> empty",
               buildClassRowOrder(classes).empty(), "order not empty");
    }

    // Row template name (v692 §3: class_template, 0xA6B4E0).
    record("classRowTemplateName()==class_template",
           std::string(classRowTemplateName()) == "class_template",
           "got '" + ptrStr(classRowTemplateName()) + "'");

    // Row geometry (class_menu.xml L478-491, L107, L86-97).
    record("kClassRowHeight==50", kClassRowHeight == 50,
           "got " + std::to_string(kClassRowHeight));
    record("kClassRowWidth==250", kClassRowWidth == 250,
           "got " + std::to_string(kClassRowWidth));
    record("kClassVisibleRows==12", kClassVisibleRows == 12,
           "got " + std::to_string(kClassVisibleRows));

    // Row traits written by FUN_005971E0 (v692 §3).
    record("kListIndexTrait==0xFAA", kListIndexTrait == 0xFAAu,
           "got " + std::to_string(kListIndexTrait));
    record("kNameTrait==0xFAF", kNameTrait == 0xFAFu,
           "got " + std::to_string(kNameTrait));
    record("kSelectedTrait==0xFB0", kSelectedTrait == 0xFB0u,
           "got " + std::to_string(kSelectedTrait));
    record("kImageTrait==0xFC3", kImageTrait == 0xFC3u,
           "got " + std::to_string(kImageTrait));

    // Single selection (v692 §5: [menu+0x44] index, [menu+0x3c] form).
    {
        ClassSelection sel;
        sel.setRows(3);
        record("ClassSelection.setRows(3) rowCount()==3", sel.rowCount() == 3,
               "got " + std::to_string(sel.rowCount()));
        record("ClassSelection.setRows(3) selectedIndex()==0", sel.selectedIndex() == 0,
               "got " + std::to_string(sel.selectedIndex()));
        record("ClassSelection.setSelected(2) returns true", sel.setSelected(2) == true,
               "setSelected(2) returned false");
        record("ClassSelection.setSelected(2) isSelected(2)", sel.isSelected(2),
               "row 2 not selected");
        record("ClassSelection.setSelected(2) selectedIndex()==2", sel.selectedIndex() == 2,
               "got " + std::to_string(sel.selectedIndex()));
        record("ClassSelection.setSelected(5) returns false", sel.setSelected(5) == false,
               "setSelected(5) returned true");
        record("ClassSelection.setSelected(5) unchanged", sel.selectedIndex() == 2,
               "got " + std::to_string(sel.selectedIndex()));
        record("ClassSelection.setSelected(-1) returns false", sel.setSelected(-1) == false,
               "setSelected(-1) returned true");
        record("ClassSelection.setSelected(-1) unchanged", sel.selectedIndex() == 2,
               "got " + std::to_string(sel.selectedIndex()));
        record("ClassSelection.setSelected(2) again returns false", sel.setSelected(2) == false,
               "setSelected(2) returned true");
        sel.setRows(1);
        record("ClassSelection.setRows(1) clamps selection into range", sel.selectedIndex() == 0,
               "got " + std::to_string(sel.selectedIndex()));
        record("ClassSelection.setRows(1) rowCount()==1", sel.rowCount() == 1,
               "got " + std::to_string(sel.rowCount()));
        record("ClassSelection.isSelected(0) after clamp", sel.isSelected(0),
               "row 0 not selected after clamp");
    }
    {
        // Empty list: no selection (index -1).
        ClassSelection sel;
        sel.setRows(0);
        record("ClassSelection.setRows(0) rowCount()==0", sel.rowCount() == 0,
               "got " + std::to_string(sel.rowCount()));
        record("ClassSelection.setRows(0) selectedIndex()==-1", sel.selectedIndex() == -1,
               "got " + std::to_string(sel.selectedIndex()));
        record("ClassSelection.isSelected(0) false on empty list", !sel.isSelected(0),
               "isSelected(0) true on empty list");
    }

    // visibleStart: scroll value == first visible row (class_menu.xml L86-97,
    // L125-131, L488-491), clamped to rowCount - kClassVisibleRows.
    {
        ClassSelection sel;
        sel.setRows(20);
        record("ClassSelection.visibleStart(-1)==0", sel.visibleStart(-1) == 0,
               "got " + std::to_string(sel.visibleStart(-1)));
        record("ClassSelection.visibleStart(5)==5", sel.visibleStart(5) == 5,
               "got " + std::to_string(sel.visibleStart(5)));
        record("ClassSelection.visibleStart(999) clamps to 8", sel.visibleStart(999) == 8,
               "got " + std::to_string(sel.visibleStart(999)));
        ClassSelection small;
        small.setRows(5);
        record("ClassSelection.visibleStart(3) on 5 rows clamps to 0", small.visibleStart(3) == 0,
               "got " + std::to_string(small.visibleStart(3)));
        record("ClassSelection.visibleStart(0) on 5 rows ==0", small.visibleStart(0) == 0,
               "got " + std::to_string(small.visibleStart(0)));
    }

    return getFailCount() == 0;
}
