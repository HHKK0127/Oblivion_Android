#pragma once

#include <cstdint>
#include <vector>

#include "skills_menu_rows.h"

// SkillsMenu (#9 stage 2) selection model — pure logic, no GL / no renderer.
//
// Canon:
//   - tmp/re/v678_skillsmenu_rows.md §1/§2 (row sets + AV indices, stage 1)
//     and §7: [SkillsMenu+0x44] = required selection count, set to 7 for
//     mode 0 (major skills, 0x5D656A) and 2 for mode 1 (favored attributes,
//     0x5D6678).
//   - tmp/re/v1031_skillsmenu_wizard.md §2 (0x5D5E50 toggles the row's 0xFB1
//     trait; class confirmation stores "主要技能 7 件" and two favored
//     attributes).
//   - tmp/re/v692_classmenu_rows.md (class breakdown = 特化 1 + 得意属性 2 +
//     主要技能 7).
//   - tmp/re/v687_skill_value_column.md §4: handler 0x5D5E50 writes only the
//     row's 0xFB0 (AV index) and 0xFB1 (selected toggle) traits.
//
// Enforcement policy: the RE canon does NOT confirm that the original refuses
// selecting more than the required count. Handler 0x5D5E50 toggles 0xFB1 for
// the clicked row (v687 §4); the required count lives in [SkillsMenu+0x44]
// (v678 §7) but no comparison against it that rejects a click was found in the
// canon. Therefore toggle() does NOT enforce a maximum here — adding beyond
// requiredCount() is allowed. This is marked 未確認 in
// docs/evidence/009/stage2.md so the pin does not encode a guess.
namespace oblivion::ui::skillsmenu {

// Required selection count per mode. MajorSkills 7 / FavoredAttributes 2 /
// Specialization 1 (v692 "特化 + 得意属性 2 + 主要技能 7"); BirthSign has no
// required count (data-driven list, v678 §1).
inline constexpr int requiredSelectionCount(RowMode mode) {
    switch (mode) {
        case RowMode::MajorSkills: return 7;
        case RowMode::FavoredAttributes: return 2;
        case RowMode::Specialization: return 1;
        default: return 0;  // BirthSign is data-driven
    }
}

// Per-mode toggle state for one SkillsMenu page. Rows are the same row indices
// as rowCount(mode) / avIndexForRow(mode, row) (stage 1). A row's selected flag
// models the trait 0xFB1 written by the row builder (v678 §4).
class Selection {
public:
    explicit Selection(RowMode mode = RowMode::MajorSkills) : mode_(mode) {
        selected_.assign(static_cast<size_t>(::oblivion::ui::skillsmenu::rowCount(mode_)), 0);
    }

    // Switches mode and resets the selection (the original rebuilds the page
    // from scratch; mode is owned by the caller, v668 §3).
    void setMode(RowMode mode) {
        mode_ = mode;
        selected_.assign(static_cast<size_t>(::oblivion::ui::skillsmenu::rowCount(mode_)), 0);
    }

    RowMode mode() const { return mode_; }
    int requiredCount() const { return requiredSelectionCount(mode_); }
    int rowCount() const { return static_cast<int>(selected_.size()); }

    // Out-of-range rows are never selected.
    bool isSelected(int row) const {
        if (row < 0 || row >= rowCount()) return false;
        return selected_[static_cast<size_t>(row)] != 0;
    }

    int selectedCount() const {
        int count = 0;
        for (uint8_t s : selected_) {
            if (s != 0) ++count;
        }
        return count;
    }

    bool isComplete() const { return selectedCount() == requiredCount(); }

    // Flips the row's flag. Out-of-range rows return false with no change.
    // Returns true iff the state changed (always true for an in-range row,
    // since toggle() does not enforce a maximum — see the file header).
    bool toggle(int row) {
        if (row < 0 || row >= rowCount()) return false;
        uint8_t& flag = selected_[static_cast<size_t>(row)];
        flag = flag ? 0 : 1;
        return true;
    }

    void clear() {
        for (uint8_t& s : selected_) s = 0;
    }

    // Ascending row indices of the selected rows.
    std::vector<int> selectedRows() const {
        std::vector<int> rows;
        for (int i = 0; i < rowCount(); ++i) {
            if (selected_[static_cast<size_t>(i)] != 0) rows.push_back(i);
        }
        return rows;
    }

private:
    RowMode mode_;
    std::vector<uint8_t> selected_;
};

}  // namespace oblivion::ui::skillsmenu
