#pragma once

#include <string>
#include <cstdint>

namespace inventory {

enum class ItemCategory : uint32_t {
    Weapon     = 0,
    Armor      = 1,
    Consumable = 2,
    Material   = 3,
    Quest      = 4,
    Misc       = 5
};

// Oblivion's inventory is split into nine sections (Data\Menus\Main\inventory_menu.xml
// _weapons .. _misc) that ItemCategory cannot express on its own: "Alchemy" alone is
// apparatuses + potions + ingredients, and "Misc" is books + keys + stones + misc.
// ItemSubcategory names those nine sections. None falls back to a category default so
// items authored before this field existed still land in a sane section.
enum class ItemSubcategory : uint32_t {
    None = 0,
    Weapon,
    Armor,
    Apparatus,
    Potion,
    Ingredient,
    Book,
    Key,
    Stone,
    Misc
};

inline ItemSubcategory defaultSubcategory(ItemCategory category) {
    switch (category) {
        case ItemCategory::Weapon:     return ItemSubcategory::Weapon;
        case ItemCategory::Armor:      return ItemSubcategory::Armor;
        case ItemCategory::Consumable: return ItemSubcategory::Potion;
        case ItemCategory::Material:   return ItemSubcategory::Apparatus;
        case ItemCategory::Quest:      return ItemSubcategory::Key;
        case ItemCategory::Misc:
        default:                       return ItemSubcategory::Misc;
    }
}

enum class ItemRarity : uint32_t {
    Common    = 0,
    Uncommon  = 1,
    Rare      = 2,
    Epic      = 3,
    Legendary = 4
};

// Global biped slots in EXE table 0xb06588 order (v926/v929). The enum values
// equal both the table index and the BMDT bit position, so a set bit maps by
// its bit index with no lookup/switch. None sits outside the 16 slots.
enum class EquipSlot : uint32_t {
    Head       = 0,
    Hair       = 1,
    UpperBody  = 2,
    LowerBody  = 3,
    Hand       = 4,
    Foot       = 5,
    RightRing  = 6,
    LeftRing   = 7,
    Amulet     = 8,
    Weapon     = 9,
    BackWeapon = 10,
    SideWeapon = 11,
    Quiver     = 12,
    Shield     = 13,
    Torch      = 14,
    Tail       = 15,
    None       = 16
};

struct ItemStats {
    int damage       = 0;   // Weapon
    int defense      = 0;   // Armor
    int maxHealth    = 0;   // Bonus
    int maxMana      = 0;   // Bonus
    int strength     = 0;   // Attribute bonus
    int agility      = 0;
    int intelligence = 0;
};

struct Item {
    uint32_t    id = 0;
    std::string name;
    std::string description;
    ItemCategory category = ItemCategory::Misc;
    ItemSubcategory subcategory = ItemSubcategory::None;   // None -> defaultSubcategory(category)
    ItemRarity  rarity = ItemRarity::Common;
    EquipSlot   equipSlot = EquipSlot::None;
    // BMDT low 16-bit biped slot set (#289/v934; ARMO 94 / CLOT 101 carry more
    // than one bit). 0 means a hand-built single-slot item uses equipSlot.
    // Multi-bit items keep every occupied slot while equipSlot holds the
    // lowest set bit for single-slot display callers.
    uint32_t    bipedSlotMask = 0;

    float   weight = 0.0f;
    uint32_t value = 0;
    uint32_t maxStack = 1;
    uint32_t iconId = 0;       // Reference to UI icon atlas

    ItemStats stats;

    // Consumable effect (if applicable)
    int32_t healAmount = 0;
    int32_t manaAmount = 0;

    // Quest reference (if quest item)
    uint32_t questId = 0;
    
    // Enchantment fields
    uint32_t enchantmentID = 0;
    std::string enchantmentName;
    uint8_t enchantmentEffect = 0;
    float enchantmentMagnitude = 0.0f;
    uint32_t enchantmentDuration = 0;
    uint32_t maxCharges = 0;
    uint32_t currentCharges = 0;
    uint8_t enchantmentType = 0;
    
    bool isStackable() const { return maxStack > 1; }
    uint32_t occupiedSlotMask() const {
        if (bipedSlotMask != 0u) return bipedSlotMask & 0xffffu;
        const uint32_t idx = static_cast<uint32_t>(equipSlot);
        return idx < 16u ? (1u << idx) : 0u;
    }
    bool occupiesSlot(EquipSlot slot) const {
        const uint32_t idx = static_cast<uint32_t>(slot);
        return idx < 16u && (occupiedSlotMask() & (1u << idx)) != 0u;
    }
    bool isEquippable() const { return occupiedSlotMask() != 0u; }
    bool isConsumable() const { return category == ItemCategory::Consumable; }
};

inline ItemSubcategory effectiveSubcategory(const Item& item) {
    return item.subcategory == ItemSubcategory::None ? defaultSubcategory(item.category)
                                                     : item.subcategory;
}

} // namespace inventory
