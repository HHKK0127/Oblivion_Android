#include "anim_controller.h"

#include <cctype>
#include <utility>

namespace animation {

namespace {

bool equalsCi(const std::string& a, const std::string& b) {
    if (a.size() != b.size()) return false;
    for (size_t i = 0; i < a.size(); ++i) {
        const unsigned char ca = static_cast<unsigned char>(a[i]);
        const unsigned char cb = static_cast<unsigned char>(b[i]);
        if (std::tolower(ca) != std::tolower(cb)) return false;
    }
    return true;
}

bool validSlotIndex(int index) {
    return index >= 0 && index < kAnimGroupSlotCount;
}

}  // namespace

bool AnimController::registerSequence(const TESAnimGroup& group,
                                      const NIFControllerSequence* sequence,
                                      int sequenceIndex) {
    const uint8_t groupId = unpackAnimGroupId(group.packedWord);
    if (groupId == kAnimGroupInvalidIndex || !sequence) return false;

    const uint16_t word = group.packedWord;
    auto existing = registry_.find(word);
    if (existing != registry_.end()) {
        const RegisteredAnimSequence& old = existing->second;
        const bool same = old.sequence == sequence && old.sequenceIndex == sequenceIndex;
        if (same) return true;
        // 0x474070: replacing a sequence clears every slot holding the old one
        // (current sequence pointer +0xA0 = 0, group word +0x3C = 0).
        for (int i = 0; i < kAnimGroupSlotCount; ++i) {
            if (old.sequenceIndex >= 0 && slots_[i].sequenceIndex == old.sequenceIndex) {
                slots_[i].sequenceIndex = -1;
                slots_[i].groupWord = 0;
            }
        }
    }

    RegisteredAnimSequence entry;
    entry.group = group;
    entry.sequence = sequence;
    entry.sequenceIndex = sequenceIndex;
    const int row = group.groupIndex >= 0 ? group.groupIndex : static_cast<int>(groupId);
    entry.actionClass =
        (row >= 0 && row < kAnimGroupCount) ? (animGroupTable()[row].actionClass != 0) : false;
    registry_[word] = std::move(entry);
    return true;
}

const RegisteredAnimSequence* AnimController::findRegistered(uint16_t packedWord) const {
    auto it = registry_.find(packedWord);
    return (it == registry_.end()) ? nullptr : &it->second;
}

const RegisteredAnimSequence* AnimController::findRegisteredBySequenceName(
    const std::string& name) const {
    for (const auto& [word, entry] : registry_) {
        (void)word;
        if (entry.sequence && equalsCi(entry.sequence->name, name)) return &entry;
    }
    return nullptr;
}

const RegisteredAnimSequence* AnimController::findRegisteredByTableName(
    const std::string& name) const {
    const int groupIndex = findAnimGroupIndex(truncateAnimGroupName(name));
    if (groupIndex < 0) return nullptr;
    for (const auto& [word, entry] : registry_) {
        if (unpackAnimGroupId(word) == static_cast<uint8_t>(groupIndex)) return &entry;
    }
    return nullptr;
}

int AnimController::placeSequence(uint16_t packedWord, int forcedSlot) {
    const uint8_t groupId = unpackAnimGroupId(packedWord);
    if (groupId == kAnimGroupInvalidIndex) return -1;
    if (groupId >= kAnimGroupCount) return -1;

    const auto it = registry_.find(packedWord);
    if (it == registry_.end() || !it->second.sequence) return -1;

    int slot = forcedSlot;
    if (slot < 0) slot = animGroupTable()[groupId].slotIndex;
    if (slot < 0 || slot > 6) return -1;  // only 5/6 are aliases in 0x474530
    const int normalized = normalizeAnimGroupSlot(slot);
    if (!validSlotIndex(normalized)) return -1;

    AnimSlot& target = slots_[normalized];
    target.groupWord = packedWord;
    target.sequenceIndex = it->second.sequenceIndex;
    target.actionIndex = 0;
    lastTouchedSlot_ = normalized;
    return normalized;
}

int AnimController::playGroup(uint16_t packedWord, int mode, int param4) {
    const uint8_t groupId = unpackAnimGroupId(packedWord);
    if (groupId == kAnimGroupInvalidIndex || groupId >= kAnimGroupCount) return -1;

    const AnimGroupRow& row = animGroupTable()[groupId];
    const int slot = normalizeAnimGroupSlot(row.slotIndex);
    if (!validSlotIndex(slot)) return -1;

    switch (row.category) {
        case 0:
        case 1:
            if (mode == 0) {
                slots_[slot].pendingWord = packedWord;
                slots_[slot].pendingParam4 = param4;
                lastTouchedSlot_ = slot;
                return slot;
            }
            if (mode != 1) return -1;
            // 0x477B60 param_3 == 1: clear pending word (0xff), keep param4
            // in +0x5C, then 0x476260 -> 0x474530 places the sequence.
            slots_[slot].pendingWord = kAnimGroupEmptyWord;
            slots_[slot].pendingParam1 = param4;
            {
                const int placed = placeSequence(packedWord, -1);
                if (placed >= 0) lastTouchedSlot_ = placed;
                return placed;
            }
        case 2:
        case 3:
        case 4:
        case 5:
        case 6:
        case 7:
            return placeSequence(packedWord, -1);
        default:
            return -1;
    }
}

int AnimController::playByName(const std::string& name) {
    const RegisteredAnimSequence* entry = findRegisteredBySequenceName(name);
    if (!entry) entry = findRegisteredByTableName(name);
    if (!entry) return -1;
    // Recover the registry key for the matched entry.
    for (const auto& [word, candidate] : registry_) {
        if (&candidate == entry) return placeSequence(word, -1);
    }
    return -1;
}

int AnimController::requestPendingIdle(uint8_t low7, uint16_t packedWord) {
    if (low7 > 6) return -1;
    const int slot = normalizeAnimGroupSlot(low7);
    if (!validSlotIndex(slot)) return -1;
    return placeSequence(packedWord, slot);
}

const AnimSlot& AnimController::slot(int index) const {
    static const AnimSlot kEmpty;
    return validSlotIndex(index) ? slots_[index] : kEmpty;
}

AnimSlot& AnimController::slot(int index) {
    return slots_[validSlotIndex(index) ? index : 0];
}

}  // namespace animation
