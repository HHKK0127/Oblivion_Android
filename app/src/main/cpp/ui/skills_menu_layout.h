#pragma once

// SkillsMenu (menu 0x408) list layout + row hit-test — pure logic, no GL / no
// renderer.
//
// Canon (primary source = the shipped menu XML, cross-checked against
// tmp/re/v678_skillsmenu_rows.md):
//   - tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml,
//     md5 20339e75b1994a0c94ed08d217d65df5 (v678 来歴 [XML]).
//   - List window "skills_list_window" (L104-110): height 550 (L107),
//     width 270 (L108), x 10 (L109), y 75 (L110).
//   - List pane "skills_list_pane" (L112-126): the row origin. width =
//     parent().width = 270 (L117), x 0 (L119), y = 0 - scroll * 55 (L120-126:
//     the pane is shifted up 55 px per scrolled row). The list items are added
//     into this pane (L138), so row coordinates are pane-local.
//   - Row template rect "skills_template" (L522-536): id 99 (L524),
//     width = parent().width = 270 (L529), height 55 (L530), x 0 (L531),
//     y = listindex * 55 (L532-535). v678 gives the same rect (id99, h55,
//     y = listindex * 55, w = 270), so XML and v678 agree — no discrepancy.
//   - Visible rows = 10: the scroll bar "skills_list_scroll_bar" declares
//     user8 = 10 "How many items are visible at once" (L97); window height
//     550 / stride 55 = 10 confirms it.
//   - Traits live in ui/skills_menu_rows.h and are not redefined here:
//     0xFAA listindex (the row y source), 0xFB3 user5 = heading (v678 §4).
//
// 未確認 (ungrounded — deliberately NOT modelled here):
//   - Scroll stepping (scroll bar user3/user4/user9, L92-98) and the max value
//     childcount - user8 (L89-91) are menu-script driven; only the pane's
//     y = -scroll * 55 offset is grounded. No scroll API is exposed.
namespace oblivion::ui::skillsmenu {

// Row rect geometry from skills_template (L529-535). kRowStride equals
// kRowHeight, so the rows tile the list with no inter-row gap.
inline constexpr int kRowHeight = 55;
inline constexpr int kRowWidth = 270;
inline constexpr int kRowStride = 55;

// List window rect from skills_list_window (L104-110). Row hit-test coordinates
// are pane-local: subtract (kListX, kListY) to map a screen point into the pane.
inline constexpr int kListX = 10;
inline constexpr int kListY = 75;
inline constexpr int kListWidth = 270;
inline constexpr int kListHeight = 550;

// Rows that fit the list window: scroll bar user8 = 10 (L97), and
// kListHeight / kRowStride = 550 / 55 = 10.
inline constexpr int kVisibleRows = 10;

// Top y of a row in pane-local coordinates: skills_template y =
// listindex * 55 (L532-535).
inline constexpr float rowTopY(int row) {
    return static_cast<float>(row) * static_cast<float>(kRowStride);
}

// Row index whose rect contains the pane-local point, or -1 when the point is
// outside every row. Rows start at the pane origin, are kRowWidth wide (L529),
// and are kRowHeight tall at kRowStride steps (L530, L534).
inline int hitTestRow(float localX, float localY, int rowCount) {
    if (rowCount <= 0) return -1;
    if (localX < 0.0f || localX >= static_cast<float>(kRowWidth)) return -1;
    if (localY < 0.0f) return -1;
    const int row = static_cast<int>(localY / static_cast<float>(kRowStride));
    if (row < 0 || row >= rowCount) return -1;
    // kRowStride == kRowHeight for SkillsMenu, so this guard never fires here;
    // it keeps the rect semantics explicit for a menu whose stride exceeds the
    // row height.
    if (localY >= rowTopY(row) + static_cast<float>(kRowHeight)) return -1;
    return row;
}

}  // namespace oblivion::ui::skillsmenu
