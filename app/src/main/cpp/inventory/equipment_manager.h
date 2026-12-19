#pragma once

#include "item_base.h"
#include <array>
#include <cstdint>
#include <functional>
#include <vector>

namespace inventory {

// Equip / unequip core, aligned with the original's script functions
// EquipItem (opcode 0x10EE, handler 0x5162B0 -> 0x5F3140) and UnequipItem
// (opcode 0x10EF, handler 0x5164C0 -> 0x5F2E70), see tmp/re/v1006_304_design.md
// and tmp/re/v1008_304_residual.md (#304).
class EquipmentManager {
public:
    static constexpr uint32_t SLOT_COUNT = 16; // EquipSlot values 0..15 (global biped table)

    EquipmentManager() = default;
    ~EquipmentManager() = default;

    // Equip / unequip
    // equip() never rewrites the item's BMDT / bipedSlotMask (0x469020 is not
    // called by the equip path: v1006 §2.1, negative).
    bool equip(const Item& item);
    // Slot entry point (console validation command): clears every slot of the
    // item worn in that slot (0x5F2E70 removes the item-level worn extra).
    bool unequip(EquipSlot slot);
    // Item entry point matching UnequipItem 0x5164C0 (object id): finds a worn
    // matching item and clears every slot it occupies.
    bool unequip(const Item& item);

    // #304 console validation entry: checks isEquippable() before the caller
    // touches InventoryGrid. A rejected item never calls addToGrid; on failure
    // *failureReason is "unknown item", "not equippable", "no biped slot" or
    // "cannot add to grid" (for the one-line console log).
    // (Console equip/unequip is a validation-only entry absent from the
    // original console table; see game_console.cpp / v1006.)

    // Queries
    const Item* getEquipped(EquipSlot slot) const;
    bool isSlotOccupied(EquipSlot slot) const;
    bool isEquipped(const Item& item) const;
    std::vector<Item> getAllEquipped() const;

    // Stat bonuses from all equipped items
    ItemStats getTotalStats() const;

    // Utility: map enum to array index
    static uint32_t slotToIndex(EquipSlot slot) { return static_cast<uint32_t>(slot); }

    // Diagnostic trail of the most recent equip(): ids of items removed by the
    // collision / ring logic, in the order the slot 0..15 scan visited them.
    const std::vector<uint32_t>& lastEquipRemovedIds() const { return lastRemovedIds; }

    void clear();

private:
    // Remove every slot occupied by `target` (0x5F2E70 semantics: worn state is
    // per item, so the whole item leaves the biped slots).
    void clearItemSlots(const Item& target);
    uint32_t occupiedMask() const;

    std::array<Item, SLOT_COUNT> equipped;
    std::array<bool, SLOT_COUNT> occupied{};
    std::vector<uint32_t> lastRemovedIds;
};

// See EquipmentManager comment above (#304 console validation entry).
bool consoleEquipItem(const Item& item, bool alreadyInGrid,
                      const std::function<bool(const Item&)>& addToGrid,
                      EquipmentManager& equipment,
                      const char** failureReason = nullptr);

} // namespace inventory
