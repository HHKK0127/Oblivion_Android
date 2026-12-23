#pragma once

#include <algorithm>
#include <cstdint>
#include <string>
#include <vector>

// ClassMenu (menu 0x406) row model + single-selection model — pure logic,
// no GL / no renderer.
//
// Canon (tmp/re/v692_classmenu_rows.md):
//   - ClassMenu = menu id 0x406, vtable 0xA6B49C, XML
//     Data\Menus\Chargen\class_menu.xml (v692 §1).
//   - Row source = [TESDataHandler 0xB33A98]+0x54, scanned by the rebuild
//     FUN_00597340 (0x597340); a node becomes a row only when
//     [node+0x60] bit0 is set (0x597373 call 0x51BEC0), and the list is kept
//     in ascending name order by the comparator 0x596C20 (strcmp on
//     [node+0x1c]) (v692 §2). v716 §1: bit0 = DATA+0x28 bit0 = playable
//     (21 of 111 CLAS).
//   - Row template = "class_template" (0xA6B4E0, instantiated at 0x59720C);
//     the row is a rect (list item) with id 99, height 50,
//     width = parent().width (= class_list_window width 250),
//     y = listindex * 50 (class_menu.xml L478-491).
//   - Row traits written by FUN_005971E0 (0x5971E0): 0xFAA listindex,
//     0xFAF user1 = class name, 0xFB0 user2 = selected, 0xFC3 user21 = image
//     (v692 §3).
//   - Selection = row click (FUN_00596FE0, id 0x63) stores the row index in
//     [menu+0x44] and the class form in [menu+0x3c]; the clicked row's 0xFB0
//     becomes 2.0 and the others 1.0 (v692 §5). There is a single selection.
//   - Visible rows = 12 (class_list_window height 600 / row height 50;
//     class_menu.xml L107/L486, and the scroll bar user8 = 12 with
//     max scroll = childcount - 12, L86-97).
namespace oblivion::ui::classmenu {

// One selectable class. `playable` models the [class+0x60] bit0 filter that
// FUN_00597340 applies (0x51BEC0; v716 §1 DATA+0x28 bit0 = playable).
struct ClassEntry {
    uint32_t formID = 0;
    std::string name;
    bool playable = false;
};

// Row geometry from class_menu.xml (L478-491, L107) and the scroll bar
// (L86-97): rect height 50, list window width 250, 600 / 50 = 12 visible rows.
inline constexpr int kClassRowHeight = 50;
inline constexpr int kClassRowWidth = 250;
inline constexpr int kClassVisibleRows = 12;

// Row traits written by the row builder FUN_005971E0 (v692 §3).
inline constexpr uint32_t kListIndexTrait = 0xFAA;  // listindex (not a userN)
inline constexpr uint32_t kNameTrait = 0xFAF;       // user1 = class name
inline constexpr uint32_t kSelectedTrait = 0xFB0;   // user2 = selected
inline constexpr uint32_t kImageTrait = 0xFC3;      // user21 = image path

// Row template name. The shipped EXE instantiates "class_template" (0xA6B4E0
// at 0x59720C) and class_menu.xml registers <template name="class_template">
// (L478), so there is no primary/fallback split here (unlike SkillsMenu).
inline const char* classRowTemplateName() { return "class_template"; }

// Indices of the playable entries, sorted by name ascending. Non-playable
// entries are dropped (the [class+0x60] bit0 filter, v716 §1). Ties keep the
// original (ascending index) order: the original list is name-sorted with a
// stable comparator (0x596C20, v692 §2), and a stable sort mirrors that.
inline std::vector<int> buildClassRowOrder(const std::vector<ClassEntry>& classes) {
    std::vector<int> order;
    order.reserve(classes.size());
    for (std::size_t i = 0; i < classes.size(); ++i) {
        if (classes[i].playable) order.push_back(static_cast<int>(i));
    }
    std::stable_sort(order.begin(), order.end(), [&classes](int a, int b) {
        return classes[static_cast<std::size_t>(a)].name <
               classes[static_cast<std::size_t>(b)].name;
    });
    return order;
}

// Single-selection model for the class list. The original stores one selected
// row index in [menu+0x44] and one selected class form in [menu+0x3c]
// (v692 §5); a click replaces the previous selection, so at most one row is
// selected.
class ClassSelection {
public:
    // Sets the row count and clamps the current selection into range. An empty
    // list has no selection (index -1).
    void setRows(int count) {
        rowCount_ = count > 0 ? count : 0;
        if (rowCount_ == 0) {
            selectedIndex_ = -1;
        } else if (selectedIndex_ < 0) {
            selectedIndex_ = 0;
        } else if (selectedIndex_ >= rowCount_) {
            selectedIndex_ = rowCount_ - 1;
        }
    }

    int rowCount() const { return rowCount_; }
    int selectedIndex() const { return selectedIndex_; }

    // Selects a row. Out-of-range indices are rejected and never change the
    // state. Returns true iff the selection actually changed.
    bool setSelected(int index) {
        if (index < 0 || index >= rowCount_) return false;
        if (index == selectedIndex_) return false;
        selectedIndex_ = index;
        return true;
    }

    bool isSelected(int index) const {
        return index >= 0 && index < rowCount_ && index == selectedIndex_;
    }

    // First visible row index for a scroll position. The scroll bar's value is
    // in row units (arrow step = 1, bar step = 11 items, max = childcount - 12;
    // class_menu.xml L86-97) and rows sit at y = listindex * 50 while the pane
    // is shifted up by scroll_value * 50 px (L488-491, L125-131), so the scroll
    // value equals the first visible row. A negative scrollRow means the top.
    // Clamped to [0, max(0, rowCount - kClassVisibleRows)].
    int visibleStart(int scrollRow = -1) const {
        if (rowCount_ <= 0) return 0;
        const int maxStart =
            rowCount_ > kClassVisibleRows ? rowCount_ - kClassVisibleRows : 0;
        int start = scrollRow < 0 ? 0 : scrollRow;
        if (start > maxStart) start = maxStart;
        return start;
    }

private:
    int rowCount_ = 0;
    int selectedIndex_ = -1;
};

}  // namespace oblivion::ui::classmenu
