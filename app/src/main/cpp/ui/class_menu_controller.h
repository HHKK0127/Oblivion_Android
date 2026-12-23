#pragma once

#include <cstdint>
#include <vector>

#include "class_menu_rows.h"

// ClassMenu (#9 stage 6) tap -> model controller — pure logic, no GL / no
// renderer.
//
// Composes the stage 3 row model (ClassEntry, buildClassRowOrder = playable
// filter + ascending-name order) with the single-selection model
// (ClassSelection, which stores one row index, mirroring [menu+0x44]).
//
// Hit-test geometry: rows are kClassRowHeight (50) tall and kClassRowWidth
// (250) wide, tiling from the list origin with no gap (class_menu.xml
// L478-491, L107). The class_list_window x/y origin is NOT grounded in the
// current canon (v692 §1 names the XML but not the window rect), so this
// controller treats the list origin as (0,0): tap coordinates are list-local
// and the caller subtracts the list window origin. Modelling a real origin is
// 未確認 and deliberately left out (see docs/evidence/009/stage6.md).
namespace oblivion::ui::classmenu {

class Controller {
public:
    // Rebuilds the row order from the class list (playable filter + name sort)
    // and resizes the selection to the playable count. ClassSelection::setRows
    // clamps the current selection into the new range (0 for a non-empty list,
    // -1 for an empty one).
    void setClasses(const std::vector<ClassEntry>& classes) {
        order_ = buildClassRowOrder(classes);
        selection_.setRows(static_cast<int>(order_.size()));
    }

    int rowCount() const { return selection_.rowCount(); }
    int selectedRow() const { return selection_.selectedIndex(); }

    // Delegates to ClassSelection::setSelected: out-of-range rows are rejected
    // and never change the state; returns true iff the selection changed.
    bool setSelectedRow(int row) { return selection_.setSelected(row); }

    // formID of the selected row's class entry, or 0 when there is no selection
    // (empty list) or the row/entry is out of range.
    uint32_t selectedFormID(const std::vector<ClassEntry>& classes) const {
        const int row = selectedRow();
        if (row < 0 || row >= static_cast<int>(order_.size())) return 0;
        const int index = order_[static_cast<std::size_t>(row)];
        if (index < 0 || index >= static_cast<int>(classes.size())) return 0;
        return classes[static_cast<std::size_t>(index)].formID;
    }

    // List-local point -> row index, or -1 when outside the list. Rows start at
    // the list origin (0,0) and are kClassRowWidth wide, kClassRowHeight tall
    // (class_menu.xml L478-491).
    int hitTestRow(float localX, float localY) const {
        if (localX < 0.0f || localX >= static_cast<float>(kClassRowWidth)) return -1;
        if (localY < 0.0f) return -1;
        const int row =
            static_cast<int>(localY / static_cast<float>(kClassRowHeight));
        if (row < 0 || row >= rowCount()) return -1;
        return row;
    }

    // List-local point -> row -> select. Returns false with no change when the
    // point misses every row; true when it lands on a row.
    bool tapRow(float localX, float localY) {
        const int row = hitTestRow(localX, localY);
        if (row < 0) return false;
        selection_.setSelected(row);
        return true;
    }

private:
    std::vector<int> order_;
    ClassSelection selection_;
};

}  // namespace oblivion::ui::classmenu
