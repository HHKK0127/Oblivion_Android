#pragma once

// v1019 S2 — TESAnimGroup compiler.
//
// Inputs: sequence name (truncated at the first '_' by 0x436DA0), the KF file
// path (state/weapon filename prefixes, 0x51B5F0 / 0x51B650) and the
// NiTextKeyExtraData notes (+0x20). Output: the TESAnimGroup record
//   packed word (state<<12 | weapon<<8 | group)  +0x08
//   action times for the category's expected keys +0x0C / +0x10
//   m: byte                                      +0x20
//   Blend: byte                                  +0x21
//   Sound:/Enum: event table                     +0x24 / +0x28
// Data: the 43-row table 0xB102E0 (docs/data/anim_groups.tsv), the 0xB102B8 /
// 0xB102C8 state/weapon prefix tables, the 0xB10900 expected text-key table
// and the 16-entry Enum: name table 0xB109C0.

#include <cstdint>
#include <functional>
#include <string>
#include <vector>

#include "../assets/nif_types.h"

namespace animation {

constexpr int kAnimGroupCount = 43;
constexpr int kAnimGroupSlotCount = 5;
constexpr int kAnimGroupCategoryCount = 8;
constexpr int kAnimGroupNoteColumns = 5;
constexpr uint8_t kAnimGroupInvalidIndex = 0xFF;
// Slot word sentinel: the original writes 0x00FF (word [slot], 0xff) when a
// slot or its pending request is cleared (0x470FC0 / 0x477B60).
constexpr uint16_t kAnimGroupEmptyWord = 0x00FF;
constexpr uint8_t kAnimGroupDefaultSoundArg = 0xFA;  // 250, 0x51ACF0 init

struct AnimGroupRow {
    const char* name;      // +0x00
    uint8_t actionClass;   // +0x04
    uint8_t slotIndex;     // +0x08 (raw; 5->0, 6->3 at use)
    uint8_t category;      // +0x0C
    int8_t notes[kAnimGroupNoteColumns];  // +0x10..+0x20 expected-key row index
};

// The 43 rows of 0xB102E0 in table order.
const AnimGroupRow* animGroupTable();

// 0xB10900: expected note string for (category, row). Empty past the
// category's count.
const char* animGroupExpectedKey(int category, int row);

// Number of non-empty rows of 0xB10900 for a category (0x51AA10).
int animGroupExpectedKeyCount(int category);

// 0xB109C0: the 16 Enum: names in table order.
const char* animGroupEnumName(int index);

// Case-insensitive (__stricmp) match of a group table name; -1 when absent.
int findAnimGroupIndex(const std::string& name);

// 0xB102B8 / 0xB102C8 prefix tables.
const char* animGroupStatePrefix(int state);
const char* animGroupWeaponPrefix(int weapon);

// 5 -> 0, 6 -> 3, any other value unchanged (0x474530 / 0x477B60 / 0x475300).
uint8_t normalizeAnimGroupSlot(int slot);

// 0x51A9B0: (state * 0x10 + weapon) * 0x100 + group.
uint16_t packAnimGroupWord(uint8_t state, uint8_t weapon, uint8_t group);
uint8_t unpackAnimGroupId(uint16_t word);      // 0x51AC70 / 0x51AA00 low byte
uint8_t unpackAnimGroupWeapon(uint16_t word);  // 0x51AC60
uint8_t unpackAnimGroupState(uint16_t word);   // 0x51AC50

// 0x436DA0: NUL-terminate at the first '_' before the 43-table lookup.
std::string truncateAnimGroupName(const std::string& sequenceName);

// KF filename part (after the last '/' or '\'). The original uses strrchr('\\');
// app paths are '/'-separated, so both separators are accepted.
std::string animGroupPathBaseName(const std::string& kfPath);

// 0x51B5F0 / 0x51B650: case-insensitive filename prefixes. When a state prefix
// matches, the weapon check starts after it (e.g. "SwimOneHandFastBackward.kf"
// -> state 2, weapon 2).
void parseAnimGroupFilePrefixes(const std::string& kfPath, uint8_t& state, uint8_t& weapon);

struct AnimGroupEvent {
    float time = 0.0f;     // +0x00
    uint8_t byte4 = kAnimGroupDefaultSoundArg;  // +0x04 Sound arg1*250 rounded / Enum index
    float value8 = 1.0f;   // +0x08 Sound arg2 / Enum (offset<<8)|keyIndex bits
    uint32_t id = 0;       // +0x0C Sound resolved id / Enum 0
    bool isEnum = false;   // convenience, not an original field
    std::string name;      // convenience, not an original field
};

struct TESAnimGroup {
    uint16_t packedWord = kAnimGroupEmptyWord;  // +0x08
    int groupIndex = -1;                        // 43-table row
    int category = 0;                           // +0x0C of the 43-table row
    int slotIndex = 0;                          // +0x08 of the 43-table row (raw)
    std::vector<float> actionTimes;             // +0x10, count +0x0C
    uint8_t mFlag = 0;                          // +0x20
    uint8_t blend = 0;                          // +0x21
    std::vector<AnimGroupEvent> events;         // +0x28, count +0x24
};

// 0x447490 (string -> SOUN id). Returning 0 means unresolved, which the
// original treats as a bad note and does not record.
using SoundIdResolver = std::function<uint32_t(const std::string&)>;

struct AnimGroupCompileResult {
    bool ok = false;
    TESAnimGroup group;
    std::string groupName;  // truncated sequence name used for the lookup
    uint8_t state = 0;
    uint8_t weapon = 0;
    int matchedActionKeys = 0;
    int badNotes = 0;
    std::vector<std::string> warnings;
};

// Compiles one TESAnimGroup from the sequence name, text keys and KF path.
// Matches 0x51B490:
//   - group = case-insensitive 43-table row of name truncated at '_'; when no
//     row matches the original never constructs a group -> ok = false.
//   - state/weapon prefixes from the KF basename; SpecialIdle (group 2) is
//     constructed as word 2 regardless of prefixes.
//   - the group is created on the first matched expected note key; action
//     times are initialized to 0.0f (0x51AA10 memset) and filled for keys with
//     time > -1.0f.
//   - m: stores the first byte after "m:"; Blend: stores (uint8_t)atol of the
//     value after an optional space.
//   - Sound:/Enum: entries are recorded once the group exists (matching
//     0x51BA82's local_1a4 != 0 guard). Sound ids come from soundResolver;
//     unresolved Sound names and unknown Enum names count as bad notes.
AnimGroupCompileResult compileAnimGroup(const std::string& sequenceName,
                                        const std::vector<NIFTextKey>& textKeys,
                                        const std::string& kfPath,
                                        const SoundIdResolver& soundResolver = {});

// Convenience wrapper over a sequence: uses seq.realTextKeys (S2 SizedStrings)
// when parseKFData filled them, otherwise seq.textKeys.
AnimGroupCompileResult compileAnimGroupFromSequence(const NIFControllerSequence& sequence,
                                                    const std::string& kfPath,
                                                    const SoundIdResolver& soundResolver = {});

}  // namespace animation
