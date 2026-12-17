// BMDT biped-bit -> EquipSlot mapping checks (#289).
//
// The global biped table 0xb06588 (v926/v929) is ordered Head, Hair, UpperBody,
// LowerBody, Hand, Foot, RightRing, LeftRing, Amulet, Weapon, BackWeapon,
// SideWeapon, Quiver, Shield, Torch, Tail. BMDT bit N must map to slot N.

#include "armor_biped_tests.h"

#include "../inventory/armor_biped.h"
#include "../inventory/equipment_manager.h"
#include "../inventory/item_base.h"

#include <cstdint>
#include <cstdio>

using inventory::EquipSlot;
using inventory::armorBipedToSlot;

void ArmorBipedTests::record(const std::string& name, bool passed,
                             const std::string& msg) {
    results.push_back({name, passed, msg});
}

int ArmorBipedTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int ArmorBipedTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) ++n;
    return n;
}

std::string ArmorBipedTests::getSummary() const {
    std::string out = "Armor Biped Test Results\n"
                      "Total: " + std::to_string(results.size()) +
                      " | Pass: " + std::to_string(getPassCount()) +
                      " | Fail: " + std::to_string(getFailCount());
    for (const auto& r : results) {
        if (!r.passed) {
            out += "\nFAILED: " + r.testName;
            if (!r.message.empty()) out += " (" + r.message + ")";
        }
    }
    return out;
}

bool ArmorBipedTests::runAllTests() {
    results.clear();

    // Table order from 0xb06588: enum value == bit index.
    const EquipSlot expected[16] = {
        EquipSlot::Head, EquipSlot::Hair, EquipSlot::UpperBody,
        EquipSlot::LowerBody, EquipSlot::Hand, EquipSlot::Foot,
        EquipSlot::RightRing, EquipSlot::LeftRing, EquipSlot::Amulet,
        EquipSlot::Weapon, EquipSlot::BackWeapon, EquipSlot::SideWeapon,
        EquipSlot::Quiver, EquipSlot::Shield, EquipSlot::Torch,
        EquipSlot::Tail,
    };
    for (uint32_t bit = 0; bit < 16; ++bit) {
        const EquipSlot got = armorBipedToSlot(1u << bit);
        record("bit " + std::to_string(bit) + " maps to same-index slot",
               got == expected[bit],
               "got " + std::to_string(static_cast<uint32_t>(got)));
        record("slot " + std::to_string(bit) + " enum value == bit index",
               static_cast<uint32_t>(expected[bit]) == bit);
    }

    // RACE body local 0..4 -> global {2,3,4,5,15} -> bits
    // {0x04,0x08,0x10,0x20,0x8000}.
    const uint32_t bodyBits[5] = {0x04u, 0x08u, 0x10u, 0x20u, 0x8000u};
    const EquipSlot bodySlots[5] = {
        EquipSlot::UpperBody, EquipSlot::LowerBody, EquipSlot::Hand,
        EquipSlot::Foot, EquipSlot::Tail,
    };
    for (int i = 0; i < 5; ++i) {
        const EquipSlot got = armorBipedToSlot(bodyBits[i]);
        record("body local " + std::to_string(i) + " maps to global slot",
               got == bodySlots[i],
               "got " + std::to_string(static_cast<uint32_t>(got)));
    }

    // The old non-canon names knee (0x400) / finger (0x800) resolve to the
    // table's 16-name slots BackWeapon (10) / SideWeapon (11).
    record("0x0400 is BackWeapon(10), not knee",
           armorBipedToSlot(0x0400u) == EquipSlot::BackWeapon &&
               static_cast<uint32_t>(EquipSlot::BackWeapon) == 10);
    record("0x0800 is SideWeapon(11), not finger",
           armorBipedToSlot(0x0800u) == EquipSlot::SideWeapon &&
               static_cast<uint32_t>(EquipSlot::SideWeapon) == 11);

    // 0x8000 -> Tail(15).
    record("0x8000 -> Tail(15)",
           armorBipedToSlot(0x8000u) == EquipSlot::Tail &&
               static_cast<uint32_t>(EquipSlot::Tail) == 15);

    // Multi-bit values take the lowest set bit (single EquipSlot callers).
    record("0x8004 takes lowest set bit UpperBody",
           armorBipedToSlot(0x8004u) == EquipSlot::UpperBody);
    record("0xa000 takes lowest set bit Shield",
           armorBipedToSlot(0xa000u) == EquipSlot::Shield);

    record("0 bits -> None", armorBipedToSlot(0u) == EquipSlot::None);

    // Set API (#289 §1.3): every set bit maps to its same-index slot, so
    // multi-bit ARMO/CLOT keep all occupying slots (tail included).
    for (uint32_t bit = 0; bit < inventory::kArmorBipedSlotCount; ++bit) {
        const auto set = inventory::armorBipedToSlots(1u << bit);
        bool onlyThis = set[bit];
        for (uint32_t other = 0; other < set.size(); ++other) {
            if (other != bit && set[other]) onlyThis = false;
        }
        record("set bit " + std::to_string(bit) + " occupies exactly slot",
               onlyThis);
    }
    const auto tailMulti = inventory::armorBipedToSlots(0x8004u);
    record("0x8004 set has UpperBody(2) and Tail(15)",
           tailMulti[static_cast<uint32_t>(EquipSlot::UpperBody)] &&
               tailMulti[static_cast<uint32_t>(EquipSlot::Tail)] &&
               !tailMulti[static_cast<uint32_t>(EquipSlot::Shield)]);
    const auto shieldTail = inventory::armorBipedToSlots(0xa000u);
    record("0xa000 set has Shield(13) and Tail(15)",
           shieldTail[static_cast<uint32_t>(EquipSlot::Shield)] &&
               shieldTail[static_cast<uint32_t>(EquipSlot::Tail)] &&
               !shieldTail[static_cast<uint32_t>(EquipSlot::UpperBody)]);
    const auto emptySet = inventory::armorBipedToSlots(0u);
    bool anyEmpty = false;
    for (bool occupied : emptySet) anyEmpty = anyEmpty || occupied;
    record("0 bits set -> empty set", !anyEmpty);

    // #299: multi-bit BMDT items occupy all set slots; item/equipment APIs
    // treat the item as a single object across those slots.
    {
        inventory::EquipmentManager eq;
        inventory::Item cuirass;
        cuirass.id = 0x0004967Bu;  // Weaponbane Cuirass (UpperBody + Tail)
        cuirass.name = "Weaponbane Cuirass";
        cuirass.bipedSlotMask = 0x8004u;
        cuirass.equipSlot = armorBipedToSlot(0x8004u);
        cuirass.stats.defense = 12;
        record("multi-bit armor occupies every set slot",
               eq.equip(cuirass) &&
                   eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq.isSlotOccupied(EquipSlot::Tail) &&
                   !eq.isSlotOccupied(EquipSlot::LowerBody) &&
                   !eq.isSlotOccupied(EquipSlot::Shield));
        const inventory::Item* upper = eq.getEquipped(EquipSlot::UpperBody);
        const inventory::Item* tail = eq.getEquipped(EquipSlot::Tail);
        record("getEquipped returns the item in each occupied slot",
               upper != nullptr && tail != nullptr && upper->id == cuirass.id &&
                   tail->id == cuirass.id);
        record("multi-bit item listed once in getAllEquipped",
               eq.getAllEquipped().size() == 1);
        record("multi-bit item stats counted once",
               eq.getTotalStats().defense == 12);
        record("isEquipped recognizes a multi-bit item",
               eq.isEquipped(cuirass));
        record("unequip one occupied slot clears every slot of the item",
               eq.unequip(EquipSlot::Tail) &&
                   !eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   !eq.isSlotOccupied(EquipSlot::Tail) &&
                   eq.getAllEquipped().empty());

        inventory::Item shield;
        shield.id = 0x00049673u;  // Mountaineer's Shield (Shield + Tail, 0xa000)
        shield.name = "Mountaineer's Shield";
        shield.bipedSlotMask = 0xa000u;
        shield.equipSlot = armorBipedToSlot(0xa000u);
        shield.stats.defense = 15;
        const bool equippedBoth = eq.equip(cuirass) && eq.equip(shield);
        record("second multi-bit item replaces the overlapped item in all slots",
               equippedBoth && !eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq.isSlotOccupied(EquipSlot::Shield) &&
                   eq.isSlotOccupied(EquipSlot::Tail));
        record("replacement stats count only the new item",
               eq.getTotalStats().defense == 15 &&
                   eq.getAllEquipped().size() == 1);
    }
    {
        inventory::EquipmentManager eq;
        inventory::Item sword;
        sword.id = 0x00000064u;
        sword.name = "Single Slot Sword";
        sword.equipSlot = EquipSlot::Weapon;
        sword.stats.damage = 8;
        record("single-slot item keeps one slot",
               sword.occupiedSlotMask() == (1u << 9) &&
                   eq.equip(sword) &&
                   eq.isSlotOccupied(EquipSlot::Weapon) &&
                   !eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq.unequip(EquipSlot::Weapon) &&
                   eq.getAllEquipped().empty());
    }

    std::printf("[ArmorBipedTests] %d/%d passed\n", getPassCount(),
                static_cast<int>(results.size()));
    return getFailCount() == 0;
}
