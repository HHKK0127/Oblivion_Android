#pragma once

// v1019 S3 (AnimController registration) and S4 (playback request / 5 slots).
//
// S3: a loaded sequence + its TESAnimGroup is registered in a map keyed by the
// packed word (0x474070); replacing a word's sequence clears the 5 slots that
// pointed at the old sequence.
//
// S4: a playback request (packed group word through 0x477B60, name through the
// 0x5107A0 PlayGroup path, or a pending IDLE request through 0x477DB0 /
// 0x476380 / 0x475300) is placed into one of the AnimController's 5 slots.
// Slot arrays follow the original layout:
//   current packed word +0x3C, action index +0x48, pending param +0x5C,
//   pending packed word +0x70, pending param +0x7C, current sequence +0xA0.
// The 5 slots are independent of the biped 16-slot table 0xB06588 / 0xB06574
// (v1011 §2.2); no biped slot is used here.

#include <cstdint>
#include <map>
#include <string>
#include <vector>

#include "anim_group.h"

namespace animation {

struct RegisteredAnimSequence {
    TESAnimGroup group;
    const NIFControllerSequence* sequence = nullptr;
    int sequenceIndex = -1;
    bool actionClass = false;  // 43-table +0x04
};

struct AnimSlot {
    uint16_t groupWord = kAnimGroupEmptyWord;    // +0x3C
    int sequenceIndex = -1;                      // +0xA0 (null sequence)
    int actionIndex = -1;                        // +0x48
    int pendingParam1 = 0;                       // +0x5C
    uint16_t pendingWord = kAnimGroupEmptyWord;  // +0x70
    int pendingParam4 = 0;                       // +0x7C
};

class AnimController {
public:
    AnimController() = default;

    // S3 — 0x474070: register a loaded sequence under its TESAnimGroup packed
    // word. Rejects the 0xFF group sentinel and a null sequence. When the word
    // already names a different sequence, slots pointing at the old sequence
    // are cleared (current sequence -> none, group word -> 0) before the new
    // entry replaces it. The original's action-class wrapper (0x473D90) is
    // recorded as RegisteredAnimSequence::actionClass.
    bool registerSequence(const TESAnimGroup& group,
                          const NIFControllerSequence* sequence,
                          int sequenceIndex);

    const RegisteredAnimSequence* findRegistered(uint16_t packedWord) const;
    const RegisteredAnimSequence* findRegisteredBySequenceName(const std::string& name) const;
    const RegisteredAnimSequence* findRegisteredByTableName(const std::string& name) const;
    size_t registeredCount() const { return registry_.size(); }

    // S4 — 0x477B60: PlayGroup request for a packed word.
    //   category 0/1: mode 0 parks {packedWord, param4} in the slot's pending
    //     fields (+0x70 / +0x7C) without touching the current sequence
    //     (deferred/lower priority); mode 1 clears pending (+0x70 = 0x00FF),
    //     stores param4 in +0x5C and places immediately; any other mode is a
    //     no-op.
    //   category 2..7: place immediately for any mode (interrupting request).
    // Returns the slot written (pending or current), or -1 when nothing changed.
    int playGroup(uint16_t packedWord, int mode = 0, int param4 = 0);

    // S4 — 0x5107A0 PlayGroup/name path: resolve a loaded sequence by name
    // (case-insensitive sequence name, or the 43-table name of a registered
    // group) and place it into its table slot.
    int playByName(const std::string& name);

    // S4 — 0x476260 -> 0x474530: look up packedWord in the registry and write
    // its sequence into forcedSlot (-1 = the 43-table slot for the low-byte
    // group). Slot 5 -> 0 and 6 -> 3 (0x47458F / 0x474594); current group word
    // and sequence are replaced and the action index resets to 0.
    int placeSequence(uint16_t packedWord, int forcedSlot = -1);

    // S4 — pending IDLE request (0x477DB0 / 0x476380 / 0x475300): the IDLE
    // ANAM low7 selects the slot with the 5 -> 0 / 6 -> 3 normalization and
    // the registered sequence is placed there. low7 values outside 0..6 are
    // rejected (the original's low7 distribution is 0..6, v945).
    int requestPendingIdle(uint8_t low7, uint16_t packedWord);

    // 5 slots.
    const AnimSlot& slot(int index) const;
    AnimSlot& slot(int index);
    int lastTouchedSlot() const { return lastTouchedSlot_; }

    // Registry exposed read-only for tests/diagnostics.
    const std::map<uint16_t, RegisteredAnimSequence>& registry() const { return registry_; }

private:
    std::map<uint16_t, RegisteredAnimSequence> registry_;
    AnimSlot slots_[kAnimGroupSlotCount];
    int lastTouchedSlot_ = -1;
};

}  // namespace animation
