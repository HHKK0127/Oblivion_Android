#pragma once

#include <array>
#include <cstdint>
#include "item_base.h"

namespace inventory {

// BMDT low 16 bits use the same bit positions as the global biped slot table
// 0xb06588 (v926/v929): 0x0001 Head, 0x0002 Hair, 0x0004 UpperBody,
// 0x0008 LowerBody, 0x0010 Hand, 0x0020 Foot, 0x0040 RightRing,
// 0x0080 LeftRing, 0x0100 Amulet, 0x0200 Weapon, 0x0400 BackWeapon,
// 0x0800 SideWeapon, 0x1000 Quiver, 0x2000 Shield, 0x4000 Torch, 0x8000 Tail.
// EquipSlot values are those table indices, so the bit index is the slot.
inline constexpr uint32_t kArmorBipedSlotCount = 16;

// Set form for equipment that occupies multiple biped slots (ARMO 94 / CLOT
// 101 records carry more than one bit, v934). Element i == slot i occupied.
inline std::array<bool, kArmorBipedSlotCount> armorBipedToSlots(
    uint32_t bipedModelID) {
    std::array<bool, kArmorBipedSlotCount> slots{};
    const uint32_t bits = bipedModelID & 0xffffu;
    for (uint32_t bit = 0; bit < kArmorBipedSlotCount; ++bit) {
        slots[bit] = (bits & (1u << bit)) != 0;
    }
    return slots;
}

// Single-value callers keep the lowest set bit for now (multi-slot Item /
// EquipmentManager integration is tracked separately).
inline EquipSlot armorBipedToSlot(uint32_t bipedModelID) {
    const uint32_t bits = bipedModelID & 0xffffu;
    for (uint32_t bit = 0; bit < kArmorBipedSlotCount; ++bit) {
        if (bits & (1u << bit)) return static_cast<EquipSlot>(bit);
    }
    return EquipSlot::None;
}

}  // namespace inventory
