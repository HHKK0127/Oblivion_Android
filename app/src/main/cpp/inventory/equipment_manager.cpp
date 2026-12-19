#include "equipment_manager.h"

#include <android/log.h>

#define LOG_TAG "EquipmentManager"
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)

namespace inventory {

namespace {

bool sameItem(const Item& a, const Item& b) {
    if (a.id != 0 && b.id != 0) return a.id == b.id;
    return a.name == b.name;
}

// BMDT bit positions 6 (RightRing) and 7 (LeftRing) take the ring branch of
// 0x5F31ED..0x5F3209 (v1008 §1.1).
constexpr uint32_t kRingBranchMask = (1u << 6) | (1u << 7);

}  // namespace

bool consoleEquipItem(const Item& item, bool alreadyInGrid,
                      const std::function<bool(const Item&)>& addToGrid,
                      EquipmentManager& equipment,
                      const char** failureReason) {
    if (failureReason) *failureReason = nullptr;
    if (item.id == 0) {
        if (failureReason) *failureReason = "unknown item";
        return false;
    }
    // Pre-check before any grid mutation: non-equippable items (potions, etc.)
    // and slotless items (Armor/Weapon with mask 0) must not be inserted into
    // InventoryGrid by the console validation entry.
    if (!item.isEquippable()) {
        if (failureReason) {
            *failureReason =
                (item.category == ItemCategory::Armor ||
                 item.category == ItemCategory::Weapon)
                    ? "no biped slot"
                    : "not equippable";
        }
        return false;
    }
    if (!alreadyInGrid) {
        if (!addToGrid || !addToGrid(item)) {
            if (failureReason) *failureReason = "cannot add to grid";
            return false;
        }
    }
    if (!equipment.equip(item)) {
        if (failureReason) *failureReason = "no biped slot";
        return false;
    }
    return true;
}

uint32_t EquipmentManager::occupiedMask() const {
    uint32_t mask = 0;
    for (uint32_t slot = 0; slot < SLOT_COUNT; ++slot) {
        if (occupied[slot]) mask |= (1u << slot);
    }
    return mask;
}

void EquipmentManager::clearItemSlots(const Item& target) {
    for (uint32_t other = 0; other < SLOT_COUNT; ++other) {
        if (occupied[other] && sameItem(equipped[other], target)) {
            equipped[other] = Item();
            occupied[other] = false;
        }
    }
}

bool EquipmentManager::equip(const Item& item) {
    // BMDT low16 is read as the global biped slot set (0x4691B0 -> +0x64/+0x5c,
    // 0x468FF0 bit test). It is only read here, never modified.
    const uint32_t bits = item.occupiedSlotMask();
    if (bits == 0u) return false;

    lastRemovedIds.clear();
    uint32_t replacedId = 0;

    const bool ringBranch = (bits & kRingBranchMask) != 0u;
    bool ringLeft = false;

    if (ringBranch) {
        // Ring-only branch 0x5F320F..0x5F32EB (v1008 §1.2): bit7 -> Left,
        // bit6 -> Right. It replaces the generic 0..15 scan entirely.
        ringLeft = (bits & (1u << 7)) != 0u;
        const bool rightOld = occupied[6]; // process+0xAC entry[6] (RightRing)
        const bool leftOld  = occupied[7]; // process+0xBC entry[7] (LeftRing)

        if (rightOld && leftOld) {
            // Both sides worn: unequip only the old ring on the chosen side
            // (0x5F3262..0x5F32B6; 0x5F2E70), then attach the new ring there.
            const uint32_t sideSlot = ringLeft ? 7u : 6u;
            const Item previous = equipped[sideSlot];
            clearItemSlots(previous);
            lastRemovedIds.push_back(previous.id);
            replacedId = previous.id;
        } else {
            // One or no side worn: flip to the empty side if the desired side
            // is taken (0x5F32C0..0x5F32EB).
            if (ringLeft && leftOld) {
                ringLeft = false;
            } else if (!ringLeft && rightOld) {
                ringLeft = true;
            }
        }
    } else {
        // Generic collision loop 0x5F32F0..0x5F33E3: outer slot 0 -> 15
        // ascending, inner process biped slot table of 16 entries
        // [process+0x4C + i*0x10]. An old item whose BMDT has the bit set is
        // unequipped from every slot it occupies (0x5F2E70). RACE (formType
        // 0x09) is excluded in the original; inventory::Item has no RACE.
        for (uint32_t slot = 0; slot < SLOT_COUNT; ++slot) {
            if ((bits & (1u << slot)) == 0u) continue;
            for (uint32_t entry = 0; entry < SLOT_COUNT; ++entry) {
                if (!occupied[entry]) continue;
                if (!equipped[entry].occupiesSlot(static_cast<EquipSlot>(slot))) continue;
                const Item previous = equipped[entry];
                clearItemSlots(previous);
                lastRemovedIds.push_back(previous.id);
                replacedId = previous.id;
            }
        }
    }

    // Attach (0x489C30): a multi-slot item fills every BMDT slot; a ring item
    // is attached on the side selected by the ring branch (ExtraWorn 0x1B /
    // ExtraWornLeft 0x1C via the left flag, v1008 §1.2).
    if (ringBranch) {
        const uint32_t sideSlot = ringLeft ? 7u : 6u;
        equipped[sideSlot] = item;
        occupied[sideSlot] = true;
    } else {
        for (uint32_t slot = 0; slot < SLOT_COUNT; ++slot) {
            if (bits & (1u << slot)) {
                equipped[slot] = item;
                occupied[slot] = true;
            }
        }
    }

    LOGI("equip id=0x%08X mask=0x%04X occupied=0x%04X equipped=%zu replaced=0x%08X",
         item.id, bits, occupiedMask(), getAllEquipped().size(), replacedId);
    return true;
}

bool EquipmentManager::unequip(EquipSlot slot) {
    const uint32_t idx = slotToIndex(slot);
    if (idx >= SLOT_COUNT || !occupied[idx]) return false;
    const Item removed = equipped[idx];
    clearItemSlots(removed);
    LOGI("unequip id=0x%08X mask=0x%04X occupied=0x%04X equipped=%zu",
         removed.id, removed.occupiedSlotMask(), occupiedMask(),
         getAllEquipped().size());
    return true;
}

bool EquipmentManager::unequip(const Item& item) {
    for (uint32_t idx = 0; idx < SLOT_COUNT; ++idx) {
        if (occupied[idx] && sameItem(equipped[idx], item)) {
            return unequip(static_cast<EquipSlot>(idx));
        }
    }
    return false;
}

const Item* EquipmentManager::getEquipped(EquipSlot slot) const {
    uint32_t idx = slotToIndex(slot);
    if (idx >= SLOT_COUNT || !occupied[idx]) return nullptr;
    return &equipped[idx];
}

bool EquipmentManager::isSlotOccupied(EquipSlot slot) const {
    uint32_t idx = slotToIndex(slot);
    if (idx >= SLOT_COUNT) return false;
    return occupied[idx];
}

bool EquipmentManager::isEquipped(const Item& item) const {
    for (uint32_t i = 0; i < SLOT_COUNT; ++i) {
        if (occupied[i] && sameItem(equipped[i], item)) return true;
    }
    return false;
}

std::vector<Item> EquipmentManager::getAllEquipped() const {
    std::vector<Item> result;
    for (uint32_t i = 0; i < SLOT_COUNT; ++i) {
        if (!occupied[i]) continue;
        bool duplicate = false;
        for (const Item& existing : result) {
            if (sameItem(existing, equipped[i])) {
                duplicate = true;
                break;
            }
        }
        if (!duplicate) result.push_back(equipped[i]);
    }
    return result;
}

ItemStats EquipmentManager::getTotalStats() const {
    ItemStats total;
    for (const Item& item : getAllEquipped()) {
        const ItemStats& s = item.stats;
        total.damage       += s.damage;
        total.defense      += s.defense;
        total.maxHealth    += s.maxHealth;
        total.maxMana      += s.maxMana;
        total.strength     += s.strength;
        total.agility      += s.agility;
        total.intelligence += s.intelligence;
    }
    return total;
}

void EquipmentManager::clear() {
    for (uint32_t i = 0; i < SLOT_COUNT; ++i) {
        equipped[i] = Item();
        occupied[i] = false;
    }
    lastRemovedIds.clear();
}

} // namespace inventory
