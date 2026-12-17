#include "equipment_manager.h"

namespace inventory {

namespace {

bool sameItem(const Item& a, const Item& b) {
    if (a.id != 0 && b.id != 0) return a.id == b.id;
    return a.name == b.name;
}

}  // namespace

bool EquipmentManager::equip(const Item& item) {
    const uint32_t bits = item.occupiedSlotMask();
    if (bits == 0u) return false;

    // A multi-slot item is one object: if any of its slots already holds an
    // item, that previous item leaves every slot it occupied (#299).
    for (uint32_t slot = 0; slot < SLOT_COUNT; ++slot) {
        if (!(bits & (1u << slot)) || !occupied[slot]) continue;
        const Item previous = equipped[slot];
        for (uint32_t other = 0; other < SLOT_COUNT; ++other) {
            if (occupied[other] && sameItem(equipped[other], previous)) {
                equipped[other] = Item();
                occupied[other] = false;
            }
        }
    }

    for (uint32_t slot = 0; slot < SLOT_COUNT; ++slot) {
        if (bits & (1u << slot)) {
            equipped[slot] = item;
            occupied[slot] = true;
        }
    }
    return true;
}

bool EquipmentManager::unequip(EquipSlot slot) {
    uint32_t idx = slotToIndex(slot);
    if (idx >= SLOT_COUNT || !occupied[idx]) return false;
    const Item removed = equipped[idx];
    for (uint32_t other = 0; other < SLOT_COUNT; ++other) {
        if (occupied[other] && sameItem(equipped[other], removed)) {
            equipped[other] = Item();
            occupied[other] = false;
        }
    }
    return true;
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
}

} // namespace inventory
