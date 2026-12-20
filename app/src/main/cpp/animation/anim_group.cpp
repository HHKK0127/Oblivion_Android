#include "anim_group.h"

#include <cctype>
#include <cstdlib>
#include <cstring>

namespace animation {

namespace {

const AnimGroupRow kAnimGroups[kAnimGroupCount] = {
    {"Idle", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"DynamicIdle", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"SpecialIdle", 0, 4, 0, {0, 1, -1, 0, 0}},
    {"Forward", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"Backward", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"Left", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"Right", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"FastForward", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"FastBackward", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"FastLeft", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"FastRight", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"DodgeForward", 0, 0, 0, {0, 1, -1, 0, 0}},
    {"DodgeBack", 0, 0, 0, {0, 1, -1, 0, 0}},
    {"DodgeLeft", 0, 0, 0, {0, 1, -1, 0, 0}},
    {"DodgeRight", 0, 0, 0, {0, 1, -1, 0, 0}},
    {"TurnLeft", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"TurnRight", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"Equip", 0, 3, 2, {0, 1, 2, -1, 0}},
    {"Unequip", 0, 3, 3, {0, 1, 2, -1, 0}},
    {"AttackBow", 0, 3, 7, {0, 1, 2, 3, 4}},
    {"AttackLeft", 1, 3, 4, {0, 1, 2, 3, -1}},
    {"AttackRight", 1, 3, 4, {0, 1, 2, 3, -1}},
    {"AttackPower", 0, 3, 5, {0, 1, 2, -1, 0}},
    {"AttackForwardPower", 0, 3, 5, {0, 1, 2, -1, 0}},
    {"AttackBackPower", 0, 3, 5, {0, 1, 2, -1, 0}},
    {"AttackLeftPower", 0, 3, 5, {0, 1, 2, -1, 0}},
    {"AttackRightPower", 0, 3, 5, {0, 1, 2, -1, 0}},
    {"BlockIdle", 0, 1, 1, {0, 1, -1, 0, 0}},
    {"BlockHit", 1, 3, 0, {0, 1, -1, 0, 0}},
    {"BlockAttack", 1, 3, 6, {0, 1, 2, -1, 0}},
    {"Recoil", 1, 3, 0, {0, 1, -1, 0, 0}},
    {"Stagger", 1, 0, 0, {0, 1, -1, 0, 0}},
    {"Death", 1, 5, 0, {0, 1, -1, 0, 0}},
    {"TorchIdle", 0, 2, 1, {0, 1, -1, 0, 0}},
    {"CastSelf", 1, 1, 5, {0, 1, 2, -1, 0}},
    {"CastTouch", 1, 1, 5, {0, 1, 2, -1, 0}},
    {"CastTarget", 1, 1, 5, {0, 1, 2, -1, 0}},
    {"CastSelfAlt", 1, 1, 5, {0, 1, 2, -1, 0}},
    {"CastTouchAlt", 1, 1, 5, {0, 1, 2, -1, 0}},
    {"CastTargetAlt", 1, 1, 5, {0, 1, 2, -1, 0}},
    {"JumpStart", 0, 0, 0, {0, 1, -1, 0, 0}},
    {"JumpLoop", 0, 0, 1, {0, 1, -1, 0, 0}},
    {"JumpLand", 0, 0, 0, {0, 1, -1, 0, 0}},
};

// 0xB10900: 5 rows x 8 categories (row stride 0x20).
const char* kExpectedKeys[5][kAnimGroupCategoryCount] = {
    {"Start", "Start", "Start", "Start", "Start", "Start", "Start", "Start"},
    {"End", "End", "Attach", "Detach", "Hit", "Hit", "Attack", "Attach"},
    {"", "", "End", "End", "a:", "End", "End", "Hold"},
    {"", "", "", "", "End", "", "", "Release"},
    {"", "", "", "", "", "", "", "End"},
};

// 0xB109C0: 16 Enum: names.
const char* kEnumNames[16] = {
    "Left", "Right", "BackLeft", "BackRight", "Idle", "Aware", "Attack", "Hit",
    "Death", "Equip", "Unequip", "Face", "StopSounds", "HitShader", "RiderSoft",
    "RiderLoud",
};

const char* kStatePrefixes[4] = {"", "Sneak", "Swim", "Fly"};
const char* kWeaponPrefixes[6] = {"", "HandToHand", "OneHand", "TwoHand", "Staff", "Bow"};

char lowerAscii(char c) {
    return static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
}

bool startsWithCi(const std::string& text, const char* prefix) {
    if (!prefix) return false;
    const size_t n = std::strlen(prefix);
    if (text.size() < n) return false;
    for (size_t i = 0; i < n; ++i) {
        if (lowerAscii(text[i]) != lowerAscii(prefix[i])) return false;
    }
    return true;
}

bool equalsCi(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        if (lowerAscii(a[i]) != lowerAscii(b[i])) return false;
    }
    return true;
}

bool startsWithCiAt(const std::string& text, size_t offset, const char* prefix) {
    if (!prefix) return false;
    const size_t n = std::strlen(prefix);
    if (offset + n > text.size()) return false;
    for (size_t i = 0; i < n; ++i) {
        if (lowerAscii(text[offset + i]) != lowerAscii(prefix[i])) return false;
    }
    return true;
}

float floatFromBits(uint32_t bits) {
    float value = 0.0f;
    std::memcpy(&value, &bits, sizeof(value));
    return value;
}

// C atol: optional whitespace, optional sign, decimal digits.
long parseLeadingLong(const char* text) {
    if (!text) return 0;
    while (*text == ' ' || *text == '\t') ++text;
    bool negative = false;
    if (*text == '+' || *text == '-') {
        negative = (*text == '-');
        ++text;
    }
    long value = 0;
    while (*text >= '0' && *text <= '9') {
        value = value * 10 + (*text - '0');
        ++text;
    }
    return negative ? -value : value;
}

}  // namespace

const AnimGroupRow* animGroupTable() { return kAnimGroups; }

const char* animGroupExpectedKey(int category, int row) {
    if (category < 0 || category >= kAnimGroupCategoryCount) return "";
    if (row < 0 || row >= 5) return "";
    return kExpectedKeys[row][category];
}

int animGroupExpectedKeyCount(int category) {
    if (category < 0 || category >= kAnimGroupCategoryCount) return 0;
    int count = 0;
    while (count < 5 && kExpectedKeys[count][category][0] != '\0') ++count;
    return count;
}

const char* animGroupEnumName(int index) {
    if (index < 0 || index >= 16) return "";
    return kEnumNames[index];
}

int findAnimGroupIndex(const std::string& name) {
    for (int i = 0; i < kAnimGroupCount; ++i) {
        if (equalsCi(name, kAnimGroups[i].name)) return i;
    }
    return -1;
}

const char* animGroupStatePrefix(int state) {
    if (state < 0 || state >= 4) return "";
    return kStatePrefixes[state];
}

const char* animGroupWeaponPrefix(int weapon) {
    if (weapon < 0 || weapon >= 6) return "";
    return kWeaponPrefixes[weapon];
}

uint8_t normalizeAnimGroupSlot(int slot) {
    const uint8_t s = static_cast<uint8_t>(slot);
    if (s == 5) return 0;
    if (s == 6) return 3;
    return s;
}

uint16_t packAnimGroupWord(uint8_t state, uint8_t weapon, uint8_t group) {
    return static_cast<uint16_t>(((static_cast<uint32_t>(state) * 0x10u +
                                   static_cast<uint32_t>(weapon)) * 0x100u +
                                  static_cast<uint32_t>(group)) & 0xFFFFu);
}

uint8_t unpackAnimGroupId(uint16_t word) { return static_cast<uint8_t>(word & 0xFF); }
uint8_t unpackAnimGroupWeapon(uint16_t word) { return static_cast<uint8_t>((word >> 8) & 0xF); }
uint8_t unpackAnimGroupState(uint16_t word) { return static_cast<uint8_t>((word >> 12) & 0xF); }

std::string truncateAnimGroupName(const std::string& sequenceName) {
    const size_t underscore = sequenceName.find('_');
    return (underscore == std::string::npos) ? sequenceName
                                             : sequenceName.substr(0, underscore);
}

std::string animGroupPathBaseName(const std::string& kfPath) {
    const size_t slash = kfPath.find_last_of("/\\");
    return (slash == std::string::npos) ? kfPath : kfPath.substr(slash + 1);
}

void parseAnimGroupFilePrefixes(const std::string& kfPath, uint8_t& state, uint8_t& weapon) {
    state = 0;
    weapon = 0;
    const std::string base = animGroupPathBaseName(kfPath);
    size_t offset = 0;
    for (int i = 1; i < 4; ++i) {
        const char* prefix = kStatePrefixes[i];
        if (startsWithCiAt(base, offset, prefix)) {
            state = static_cast<uint8_t>(i);
            offset += std::strlen(prefix);
            break;
        }
    }
    for (int i = 1; i < 6; ++i) {
        const char* prefix = kWeaponPrefixes[i];
        if (startsWithCiAt(base, offset, prefix)) {
            weapon = static_cast<uint8_t>(i);
            break;
        }
    }
}

namespace {

void splitTextKeyLines(const std::string& value,
                       std::vector<std::pair<std::string, size_t>>& out) {
    size_t start = 0;
    size_t i = 0;
    auto flush = [&](size_t end) {
        if (end > start) out.emplace_back(value.substr(start, end - start), start);
    };
    for (; i < value.size(); ++i) {
        if (value[i] == '\r' || value[i] == '\n') {
            flush(i);
            start = i + 1;
        }
    }
    flush(i);
    if (out.empty()) out.emplace_back(std::string(), 0);
}

}  // namespace

AnimGroupCompileResult compileAnimGroup(const std::string& sequenceName,
                                        const std::vector<NIFTextKey>& textKeys,
                                        const std::string& kfPath,
                                        const SoundIdResolver& soundResolver) {
    AnimGroupCompileResult result;
    result.groupName = truncateAnimGroupName(sequenceName);

    const int groupIndex = findAnimGroupIndex(result.groupName);
    if (groupIndex < 0) {
        result.warnings.push_back("Animation sequence '" + result.groupName +
                                  "' not found in TESAnimGroup table for file '" + kfPath + "'");
        return result;
    }

    parseAnimGroupFilePrefixes(kfPath, result.state, result.weapon);
    const AnimGroupRow& row = kAnimGroups[groupIndex];
    const int category = row.category;
    const int actionCount = animGroupExpectedKeyCount(category);
    // SpecialIdle is constructed as plain word 2 regardless of prefixes
    // (0x51B490's iVar6 == 2 branch).
    const uint16_t packedWord = (groupIndex == 2)
                                    ? static_cast<uint16_t>(2)
                                    : packAnimGroupWord(result.state, result.weapon,
                                                        static_cast<uint8_t>(groupIndex));

    TESAnimGroup group;
    bool created = false;
    int actionIndex = 0;

    for (size_t keyIndex = 0; keyIndex < textKeys.size(); ++keyIndex) {
        const NIFTextKey& key = textKeys[keyIndex];
        std::vector<std::pair<std::string, size_t>> tokens;
        splitTextKeyLines(key.value, tokens);

        for (const auto& tokenEntry : tokens) {
            const std::string& token = tokenEntry.first;
            const size_t tokenOffset = tokenEntry.second;
            if (token.empty()) {
                ++result.badNotes;
                result.warnings.push_back("AnimGroup empty note key");
                continue;
            }

            // "m:" first: the byte after the prefix, first occurrence wins.
            if (startsWithCi(token, "m:")) {
                if (created && group.mFlag == 0) {
                    group.mFlag = token.size() > 2
                                      ? static_cast<uint8_t>(
                                            static_cast<unsigned char>(token[2]))
                                      : 0;
                }
                continue;
            }

            // "Blend:" optional single space then atol; stored as a char.
            if (startsWithCi(token, "Blend:")) {
                if (created) {
                    const char* p = token.c_str() + 6;
                    if (*p == ' ') ++p;
                    group.blend = static_cast<uint8_t>(parseLeadingLong(p));
                }
                continue;
            }

            const bool isSound = startsWithCi(token, "Sound:");
            const bool isEnum = !isSound && startsWithCi(token, "Enum:");
            if (isSound || isEnum) {
                if (!created) continue;  // 0x51BA82 runs only once the group exists
                // The original copies from prefix length + 1 (skipping the
                // single space after the colon) and splits at ',' or ' '.
                const size_t prefixLen = isSound ? 6 : 5;
                const size_t nameOffset = prefixLen + 1;
                if (nameOffset > token.size()) {
                    ++result.badNotes;
                    result.warnings.push_back("Bad note string \"" + token + "\"");
                    continue;
                }
                const std::string rest = token.substr(nameOffset);
                size_t sep = rest.find_first_of(", ");
                std::string name;
                std::string arg1;
                std::string arg2;
                if (sep == std::string::npos) {
                    name = rest;
                } else {
                    name = rest.substr(0, sep);
                    std::string tail = rest.substr(sep + 1);
                    size_t s1 = 0;
                    while (s1 < tail.size() && tail[s1] == ' ') ++s1;
                    tail = tail.substr(s1);
                    size_t sep2 = tail.find_first_of(", ");
                    if (sep2 == std::string::npos) {
                        arg1 = tail;
                    } else {
                        arg1 = tail.substr(0, sep2);
                        std::string tail2 = tail.substr(sep2 + 1);
                        size_t s2 = 0;
                        while (s2 < tail2.size() && tail2[s2] == ' ') ++s2;
                        arg2 = tail2.substr(s2);
                    }
                }

                if (isSound) {
                    // No resolver (or a resolver returning 0) means the sound
                    // did not resolve to a SOUN id (0x447490 returned 0).
                    const uint32_t resolvedId = soundResolver ? soundResolver(name) : 0u;
                    if (resolvedId == 0) {
                        ++result.badNotes;
                        result.warnings.push_back("Bad note string \"" + token + "\"");
                        continue;
                    }
                    AnimGroupEvent ev;
                    ev.time = key.time;
                    ev.byte4 = kAnimGroupDefaultSoundArg;
                    ev.value8 = 1.0f;
                    ev.id = resolvedId;
                    ev.isEnum = false;
                    ev.name = name;
                    if (!arg1.empty()) {
                        const double scaled = std::atof(arg1.c_str()) * 250.0;
                        const long rounded = scaled >= 0.0
                                                 ? static_cast<long>(scaled + 0.5)
                                                 : static_cast<long>(scaled - 0.5);
                        ev.byte4 = static_cast<uint8_t>(rounded);
                    }
                    if (!arg2.empty()) {
                        ev.value8 = static_cast<float>(std::atof(arg2.c_str()));
                    }
                    group.events.push_back(ev);
                } else {
                    int enumIndex = -1;
                    for (int i = 0; i < 16; ++i) {
                        if (equalsCi(name, kEnumNames[i])) {
                            enumIndex = i;
                            break;
                        }
                    }
                    if (enumIndex < 0) {
                        ++result.badNotes;
                        result.warnings.push_back("Bad note string \"" + token + "\"");
                        continue;
                    }
                    AnimGroupEvent ev;
                    ev.time = key.time;
                    ev.byte4 = static_cast<uint8_t>(enumIndex);
                    const uint32_t packed =
                        (static_cast<uint32_t>(tokenOffset) << 8) |
                        static_cast<uint32_t>(keyIndex & 0xFF);
                    ev.value8 = floatFromBits(packed);
                    ev.id = 0;
                    ev.isEnum = true;
                    ev.name = name;
                    group.events.push_back(ev);
                }
                continue;
            }

            // Expected action key: notes[column] selects the 0xB10900 row.
            if (actionIndex >= kAnimGroupNoteColumns) continue;
            const int8_t rowIndex = row.notes[actionIndex];
            if (rowIndex < 0) continue;
            const char* expected = animGroupExpectedKey(category, rowIndex);
            if (!expected || expected[0] == '\0') continue;
            if (!startsWithCi(token, expected)) continue;

            if (!created) {
                created = true;
                group = TESAnimGroup{};
                group.packedWord = packedWord;
                group.groupIndex = groupIndex;
                group.category = category;
                group.slotIndex = row.slotIndex;
                group.actionTimes.assign(static_cast<size_t>(actionCount), 0.0f);
            }
            // Only times above -1.0f are accepted (0xA30634 = -1.0f), and the
            // destination is indexed by the note row (== actionIndex here).
            if (key.time > -1.0f &&
                rowIndex < static_cast<int>(group.actionTimes.size())) {
                group.actionTimes[static_cast<size_t>(rowIndex)] = key.time;
            }
            ++actionIndex;
            ++result.matchedActionKeys;
        }
    }

    if (!created) {
        result.warnings.push_back("Animation group note problem: no expected note matched for '" +
                                  result.groupName + "'");
        return result;
    }

    result.ok = true;
    result.group = std::move(group);
    return result;
}

AnimGroupCompileResult compileAnimGroupFromSequence(const NIFControllerSequence& sequence,
                                                    const std::string& kfPath,
                                                    const SoundIdResolver& soundResolver) {
    const std::vector<NIFTextKey>& keys =
        sequence.realTextKeys.empty() ? sequence.textKeys : sequence.realTextKeys;
    return compileAnimGroup(sequence.name, keys, kfPath, soundResolver);
}

}  // namespace animation
