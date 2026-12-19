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

    // #304: core routine aligned with original script EquipItem/UnequipItem
    // (0x5162B0 / 0x5164C0 -> 0x5F3140 / 0x5F2E70).
    // 1) 2-slot ARMO collision A(0x8004) -> B(0xa000): shared Tail slot15,
    //    old item A stops occupying every slot, B counted once, BMDT unchanged.
    {
        inventory::EquipmentManager eq;
        inventory::Item a;
        a.id = 0x0004967Bu;
        a.name = "Weaponbane Cuirass";
        a.bipedSlotMask = 0x8004u;
        a.equipSlot = armorBipedToSlot(0x8004u);
        a.stats.defense = 12;
        inventory::Item b;
        b.id = 0x00049673u;
        b.name = "Mountaineer's Shield";
        b.bipedSlotMask = 0xa000u;
        b.equipSlot = armorBipedToSlot(0xa000u);
        b.stats.defense = 15;

        const bool equippedA = eq.equip(a);
        const bool equippedB = eq.equip(b);
        record("304 A->B replaces overlapped 2-slot item in all slots",
               equippedA && equippedB &&
                   !eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq.isSlotOccupied(EquipSlot::Shield) &&
                   eq.isSlotOccupied(EquipSlot::Tail) &&
                   eq.getAllEquipped().size() == 1 &&
                   eq.getAllEquipped()[0].id == b.id &&
                   eq.getTotalStats().defense == 15);
        record("304 equip records replaced old id A",
               eq.lastEquipRemovedIds().size() == 1 &&
                   eq.lastEquipRemovedIds()[0] == a.id);
        record("304 equip does not rewrite BMDT / bipedSlotMask",
               a.bipedSlotMask == 0x8004u && b.bipedSlotMask == 0xa000u &&
                   a.occupiedSlotMask() == 0x8004u &&
                   b.occupiedSlotMask() == 0xa000u &&
                   a.equipSlot == EquipSlot::UpperBody &&
                   b.equipSlot == EquipSlot::Shield);
        const inventory::Item* tail = eq.getEquipped(EquipSlot::Tail);
        record("304 stored item keeps BMDT after equip",
               tail != nullptr && tail->id == b.id &&
                   tail->bipedSlotMask == 0xa000u);
        record("304 unequip of one occupied slot clears both slots of item",
               eq.unequip(EquipSlot::Tail) &&
                   !eq.isSlotOccupied(EquipSlot::Shield) &&
                   !eq.isSlotOccupied(EquipSlot::Tail) &&
                   eq.getAllEquipped().empty());
    }

    // 2) Generic collision order is slot 0 -> 15 ascending. Two distinct old
    //    items on slots 2 and 13 must be removed in that order.
    {
        inventory::EquipmentManager eq;
        inventory::Item oldUpper;
        oldUpper.id = 0x00000011u;
        oldUpper.name = "Old Upper";
        oldUpper.bipedSlotMask = 0x0004u;
        oldUpper.equipSlot = EquipSlot::UpperBody;
        inventory::Item oldShield;
        oldShield.id = 0x00000022u;
        oldShield.name = "Old Shield";
        oldShield.bipedSlotMask = 0x2000u;
        oldShield.equipSlot = EquipSlot::Shield;
        inventory::Item combined;
        combined.id = 0x00000033u;
        combined.name = "Upper + Shield";
        combined.bipedSlotMask = 0x2004u;
        combined.equipSlot = EquipSlot::UpperBody;

        const bool oldEquipped = eq.equip(oldUpper) && eq.equip(oldShield);
        const bool ok = eq.equip(combined);
        record("304 generic collision rejects both conflicting old items",
               oldEquipped && ok &&
                   !eq.isEquipped(oldUpper) && !eq.isEquipped(oldShield) &&
                   eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq.isSlotOccupied(EquipSlot::Shield) &&
                   eq.getAllEquipped().size() == 1);
        record("304 collision removal order is slot 0..15 ascending",
               eq.lastEquipRemovedIds().size() == 2 &&
                   eq.lastEquipRemovedIds()[0] == oldUpper.id &&
                   eq.lastEquipRemovedIds()[1] == oldShield.id);
    }

    // 3) 16-entry process slot table: the generic branch fills every BMDT
    //    slot (bit6/7 excluded here because they take the ring branch), the
    //    scan is capped at 16 entries, and one unequip clears all of them.
    {
        inventory::EquipmentManager eq;
        inventory::Item all;
        all.id = 0x00000044u;
        all.name = "All Non-Ring Slots";
        all.bipedSlotMask = 0xff3fu; // bits 0..15 except ring 6/7
        all.stats.defense = 30;
        inventory::Item tailOnly;
        tailOnly.id = 0x00000045u;
        tailOnly.name = "Tail Only";
        tailOnly.bipedSlotMask = 0x8000u;
        tailOnly.equipSlot = EquipSlot::Tail;

        bool allOccupied = eq.equip(all) && eq.getAllEquipped().size() == 1;
        for (uint32_t bit = 0; bit < inventory::kArmorBipedSlotCount; ++bit) {
            const bool expected = (bit != 6u && bit != 7u);
            allOccupied = allOccupied &&
                (eq.isSlotOccupied(static_cast<EquipSlot>(bit)) == expected);
        }
        record("304 process slot table holds an item in all 14 non-ring slots",
               allOccupied);
        record("304 collision removes the all-slot old item everywhere",
               eq.equip(tailOnly) &&
                   eq.getAllEquipped().size() == 1 &&
                   eq.getTotalStats().defense == 0 &&
                   !eq.isSlotOccupied(EquipSlot::Head) &&
                   !eq.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq.isSlotOccupied(EquipSlot::Tail));
        inventory::Item allAgain;
        allAgain.id = 0x00000046u;
        allAgain.name = "All Non-Ring Slots Again";
        allAgain.bipedSlotMask = 0xff3fu;
        record("304 unequip one slot clears all slots of the item",
               eq.equip(allAgain) && eq.unequip(EquipSlot::Head) &&
                   eq.getAllEquipped().empty());
        bool noneOccupied = true;
        for (uint32_t bit = 0; bit < inventory::kArmorBipedSlotCount; ++bit) {
            noneOccupied = noneOccupied &&
                !eq.isSlotOccupied(static_cast<EquipSlot>(bit));
        }
        record("304 all 16 slots freed after single unequip", noneOccupied);
    }

    // 4) Ring branch (BMDT bit6/7): bit7 -> Left, bit6 -> Right; flip to the
    //    empty side when one is worn; both worn removes only the old ring on
    //    the chosen side; generic 0..15 scan is bypassed (v1008 §1.2/§1.4).
    {
        inventory::EquipmentManager eq;
        inventory::Item left1;
        left1.id = 0x00000051u;
        left1.name = "Left Ring 1";
        left1.bipedSlotMask = 0x0080u; // bit7 LeftRing
        left1.equipSlot = EquipSlot::LeftRing;
        inventory::Item left2;
        left2.id = 0x00000052u;
        left2.name = "Left Ring 2";
        left2.bipedSlotMask = 0x0080u;
        left2.equipSlot = EquipSlot::LeftRing;

        const bool left1Equipped =
            eq.equip(left1) && eq.isSlotOccupied(EquipSlot::LeftRing) &&
            !eq.isSlotOccupied(EquipSlot::RightRing);
        record("304 bit7 ring equips on LeftRing", left1Equipped);
        // Left occupied, right empty, new item bit7 -> flip to Right.
        const bool flipped = eq.equip(left2);
        record("304 ring flips to empty side when one side is worn",
               flipped && eq.isSlotOccupied(EquipSlot::LeftRing) &&
                   eq.isSlotOccupied(EquipSlot::RightRing) &&
                   eq.getEquipped(EquipSlot::LeftRing) != nullptr &&
                   eq.getEquipped(EquipSlot::LeftRing)->id == left1.id &&
                   eq.getEquipped(EquipSlot::RightRing) != nullptr &&
                   eq.getEquipped(EquipSlot::RightRing)->id == left2.id &&
                   eq.getAllEquipped().size() == 2);

        // Both sides worn: new bit7 removes only the old LeftRing, keeping
        // the right ring.
        inventory::Item left3;
        left3.id = 0x00000053u;
        left3.name = "Left Ring 3";
        left3.bipedSlotMask = 0x0080u;
        left3.equipSlot = EquipSlot::LeftRing;
        const bool bothWornLeft = eq.equip(left3);
        record("304 both rings worn bit7 replaces only old left ring",
               bothWornLeft && eq.getEquipped(EquipSlot::LeftRing) != nullptr &&
                   eq.getEquipped(EquipSlot::LeftRing)->id == left3.id &&
                   eq.getEquipped(EquipSlot::RightRing) != nullptr &&
                   eq.getEquipped(EquipSlot::RightRing)->id == left2.id &&
                   eq.lastEquipRemovedIds().size() == 1 &&
                   eq.lastEquipRemovedIds()[0] == left1.id &&
                   eq.getAllEquipped().size() == 2);

        // Both sides worn: new bit6 removes only the old RightRing.
        inventory::Item right3;
        right3.id = 0x00000054u;
        right3.name = "Right Ring 3";
        right3.bipedSlotMask = 0x0040u; // bit6 RightRing
        right3.equipSlot = EquipSlot::RightRing;
        const bool bothWornRight = eq.equip(right3);
        record("304 both rings worn bit6 replaces only old right ring",
               bothWornRight && eq.getEquipped(EquipSlot::RightRing) != nullptr &&
                   eq.getEquipped(EquipSlot::RightRing)->id == right3.id &&
                   eq.getEquipped(EquipSlot::LeftRing) != nullptr &&
                   eq.getEquipped(EquipSlot::LeftRing)->id == left3.id &&
                   eq.lastEquipRemovedIds().size() == 1 &&
                   eq.lastEquipRemovedIds()[0] == left2.id &&
                   eq.getAllEquipped().size() == 2);

        // Single side worn (right only), new bit6 -> flip to Left.
        inventory::Item right4;
        right4.id = 0x00000055u;
        right4.name = "Right Ring 4";
        right4.bipedSlotMask = 0x0040u;
        right4.equipSlot = EquipSlot::RightRing;
        // Make only the right side worn again.
        eq.unequip(EquipSlot::LeftRing);
        const bool rightOnlyActive =
            eq.isSlotOccupied(EquipSlot::RightRing) &&
            !eq.isSlotOccupied(EquipSlot::LeftRing);
        const bool flipRightToLeft = eq.equip(right4);
        record("304 bit6 ring flips to Left when Right is occupied",
               rightOnlyActive && flipRightToLeft &&
                   eq.getEquipped(EquipSlot::LeftRing) != nullptr &&
                   eq.getEquipped(EquipSlot::LeftRing)->id == right4.id &&
                   eq.getEquipped(EquipSlot::RightRing) != nullptr &&
                   eq.getEquipped(EquipSlot::RightRing)->id == right3.id &&
                   eq.getAllEquipped().size() == 2);

        // Ring branch bypasses the generic 0..15 collision loop: a body item
        // on slot 2 is not removed by a ring+body combined BMDT item.
        inventory::EquipmentManager eq2;
        inventory::Item body;
        body.id = 0x00000056u;
        body.name = "Body Item";
        body.bipedSlotMask = 0x0004u;
        body.equipSlot = EquipSlot::UpperBody;
        inventory::Item ringBody;
        ringBody.id = 0x00000057u;
        ringBody.name = "Right Ring + Body";
        ringBody.bipedSlotMask = 0x0044u; // bit6 + bit2
        ringBody.equipSlot = EquipSlot::UpperBody;
        const bool bodyEquipped = eq2.equip(body);
        const bool ringBodyEquipped = eq2.equip(ringBody);
        record("304 ring branch skips generic collision scan",
               bodyEquipped && ringBodyEquipped &&
                   eq2.isSlotOccupied(EquipSlot::UpperBody) &&
                   eq2.getEquipped(EquipSlot::UpperBody) != nullptr &&
                   eq2.getEquipped(EquipSlot::UpperBody)->id == body.id &&
                   eq2.isSlotOccupied(EquipSlot::RightRing) &&
                   eq2.getEquipped(EquipSlot::RightRing) != nullptr &&
                   eq2.getEquipped(EquipSlot::RightRing)->id == ringBody.id);
    }

    // 5) #304 console validation entry: isEquippable pre-check must reject
    //    non-equippable / slotless items before InventoryGrid::addItem.
    {
        inventory::EquipmentManager eq;
        inventory::Item potion;
        potion.id = 2001; // ItemFactory::ITEM_ID_HEALTH_POTION
        potion.name = "Health Potion";
        potion.category = inventory::ItemCategory::Consumable;
        int addCalls = 0;
        const char* reason = nullptr;
        const bool potionOk = inventory::consoleEquipItem(
            potion, false,
            [&](const inventory::Item&) { ++addCalls; return true; },
            eq, &reason);
        const bool potionReason =
            reason != nullptr && std::string(reason) == "not equippable";

        inventory::Item slotlessArmor;
        slotlessArmor.id = 0x00001234u;
        slotlessArmor.name = "Slotless Armor";
        slotlessArmor.category = inventory::ItemCategory::Armor;
        int addCalls2 = 0;
        const char* reason2 = nullptr;
        const bool armorOk = inventory::consoleEquipItem(
            slotlessArmor, false,
            [&](const inventory::Item&) { ++addCalls2; return true; },
            eq, &reason2);
        const bool armorReason =
            reason2 != nullptr && std::string(reason2) == "no biped slot";

        record("304 console equip rejects non-equippable before grid add",
               !potionOk && addCalls == 0 && potionReason &&
                   !armorOk && addCalls2 == 0 && armorReason &&
                   eq.getAllEquipped().empty());
    }

    std::printf("[ArmorBipedTests] %d/%d passed\n", getPassCount(),
                static_cast<int>(results.size()));
    return getFailCount() == 0;
}
