#pragma once

#include "skills_menu_layout.h"
#include "skills_menu_rows.h"
#include "skills_menu_selection.h"

// SkillsMenu (#9 stage 6) tap -> model controller — pure logic, no GL / no
// renderer.
//
// Composes the stage 2 selection model (Selection, which owns the per-mode row
// flags and the required count) with the stage 4 row hit-test (hitTestRow,
// grounded in the shipped skills_menu.xml rect: kRowWidth 270, kRowStride 55).
// A tap maps a pane-local point to a row and toggles that row's 0xFB1 flag via
// Selection::toggle (the RE handler 0x5D5E50 writes only 0xFB0/0xFB1; see
// skills_menu_selection.h — the required-count maximum is NOT enforced here).
//
// Tap coordinates are pane-local (subtract kListX/kListY from a screen point to
// reach the pane origin); the layout header documents that mapping. No scroll
// offset is modelled (scroll stepping is 未確認, skills_menu_layout.h).
namespace oblivion::ui::skillsmenu {

class Controller {
public:
    explicit Controller(RowMode mode = RowMode::MajorSkills) : selection_(mode) {}

    // Switches the page mode. Selection::setMode rebuilds the row flags from
    // scratch (the original rebuilds the page), so the selection is reset.
    void setMode(RowMode mode) { selection_.setMode(mode); }

    int rowCount() const { return selection_.rowCount(); }
    int requiredCount() const { return selection_.requiredCount(); }
    bool isComplete() const { return selection_.isComplete(); }

    const Selection& selection() const { return selection_; }
    Selection& selection() { return selection_; }

    // Pane-local point -> row (stage 4 hit-test) -> toggle. Returns false with
    // no change when the point misses every row; true when it lands on a row
    // (toggle() returns true for any in-range row).
    bool tapRow(float localX, float localY) {
        const int row = hitTestRow(localX, localY, rowCount());
        if (row < 0) return false;
        return selection_.toggle(row);
    }

private:
    Selection selection_;
};

}  // namespace oblivion::ui::skillsmenu
