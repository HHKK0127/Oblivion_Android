#pragma once

#include <cstdint>
#include "item_base.h"

namespace inventory {

// BMDT low 16 bits use the same bit positions as the global biped slot table
// 0xb06588 (v926/v929): 0x0001 Head, 0x0002 Hair, 0x0004 UpperBody,
// 0x0008 LowerBody, 0x0010 Hand, 0x0020 Foot, 0x0040 RightRing,
// 0x0080 LeftRing, 0x0100 Amulet, 0x0200 Weapon, 0x0400 BackWeapon,
// 0x0800 SideWeapon, 0x1000 Quiver, 0x2000 Shield, 0x4000 Torch, 0x8000 Tail.
// EquipSlot values are those table indices, so the bit index is the slot.
inline EquipSlot armorBipedToSlot(uint32_t bipedModelID) {
    const uint32_t bits = bipedModelID & 0xffffu;
    for (uint32_t bit = 0; bit < 16; ++bit) {
        if (bits & (1u << bit)) return static_cast<EquipSlot>(bit);
    }
    return EquipSlot::None;
}

}  // namespace inventory
