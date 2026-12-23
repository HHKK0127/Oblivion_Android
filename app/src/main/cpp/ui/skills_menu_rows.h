#pragma once

#include <cstdint>

namespace oblivion::ui::skillsmenu {

// SkillsMenu (menu 0x408) row sets, selected by the builder's mode
// (v678: FUN_005d6390 arg2 -> [SkillsMenu+0x3C]).
enum class RowMode : int {
    MajorSkills = 0,        // 21 rows, AV 0x0C..0x20
    FavoredAttributes = 1,  // 8 rows,  AV 0x00..0x07
    Specialization = 2,     // 3 fixed rows
    BirthSign = 3,          // data-driven list ([0xB33A98]+0x8C)
};

inline constexpr int kMajorSkillRows = 21;
inline constexpr int kFavoredAttributeRows = 8;
inline constexpr int kSpecializationRows = 3;

// Row traits written by the row builder FUN_005d6270 (v678).
inline constexpr uint32_t kListIndexTrait = 0xFAA;  // listindex (not a userN)
inline constexpr uint32_t kLabelTrait = 0xFAF;      // user1
inline constexpr uint32_t kAvTrait = 0xFB0;         // user2
inline constexpr uint32_t kSelectedTrait = 0xFB1;   // user3
inline constexpr uint32_t kHeadingTrait = 0xFB3;    // user5

inline constexpr int rowCount(RowMode mode) {
    switch (mode) {
        case RowMode::MajorSkills: return kMajorSkillRows;
        case RowMode::FavoredAttributes: return kFavoredAttributeRows;
        case RowMode::Specialization: return kSpecializationRows;
        default: return 0;  // BirthSign is data-driven
    }
}

// AV index for a row: skills start at 0x0C, attributes at 0. Returns -1 for
// modes without an AV binding or an out-of-range row.
inline constexpr int avIndexForRow(RowMode mode, int row) {
    if (row < 0) return -1;
    if (mode == RowMode::MajorSkills) return row < kMajorSkillRows ? 0x0C + row : -1;
    if (mode == RowMode::FavoredAttributes) return row < kFavoredAttributeRows ? row : -1;
    return -1;
}

// Specialization labels: GMST sCombatName/sMagicName/sStealthName defaults
// (v1031 §5 U-3). "" for an out-of-range index.
inline const char* specializationLabel(int index) {
    switch (index) {
        case 0: return "Combat";
        case 1: return "Magic";
        case 2: return "Stealth";
        default: return "";
    }
}

// Row template name. Shipped EXE references "chargen_skill_template" (0xA6D758)
// but the shipped skills_menu.xml registers "skills_template"; the human
// decision (2026-12-23, v1031 §1) is primary + fallback.
inline const char* rowTemplateName() { return "skills_template"; }
inline const char* fallbackRowTemplateName() { return "chargen_skill_template"; }

// Returns the first template name the menu actually registers, or "".
template <class HasTemplate>
inline const char* resolveRowTemplateName(HasTemplate&& has) {
    if (has(rowTemplateName())) return rowTemplateName();
    if (has(fallbackRowTemplateName())) return fallbackRowTemplateName();
    return "";
}

}  // namespace oblivion::ui::skillsmenu
