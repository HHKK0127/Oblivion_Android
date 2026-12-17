#pragma once

#include "interactable.h"
#include "item.h"
#include "../assets/esm_reader.h"
#include <vector>
#include <string>

// Use InventoryItem from item.h (alias for InventorySlot)

/**
 * Container - An interactable container that holds items
 * Supports chests, barrels, cupboards, etc.
 */
class Container : public Interactable {
public:
    enum class ContainerState {
        CLOSED,
        OPENING,
        OPEN,
        CLOSING
    };

    Container(std::shared_ptr<WorldObject> worldObj);
    ~Container() override = default;

    // Container state
    ContainerState getContainerState() const { return containerState; }
    bool isLocked() const { return locked; }
    void setLocked(bool lock) { locked = lock; }

    // Inventory management
    void addItem(const InventoryItem& item);
    bool removeItem(uint32_t itemId, uint32_t quantity = 1);
    void clearItems() { items.clear(); totalWeight = 0.0f; }
    const std::vector<InventoryItem>& getItems() const { return items; }
    size_t getItemCount() const { return items.size(); }
    float getTotalWeight() const { return totalWeight; }
    float getCapacity() const { return capacity; }

    // Capacity management
    bool canAddItem(const InventoryItem& item) const;
    void setCapacity(float cap) { capacity = cap; }

    // Interaction
    bool onInteract(const glm::vec3& playerPos) override;
    void update(float deltaTime) override;

    // ESM Integration
    void populateFromESM(const oblivion::ESMManager& esm, uint32_t containerFormID);

    // REFR XLOC/XOWN/XRNK security and ownership.
    void applyReferenceData(const oblivion::ReferenceData& ref);
    uint8_t getLockLevel() const { return lockLevel; }
    uint32_t getLockKeyFormID() const { return lockKeyFormID; }
    uint8_t getLockFlags() const { return lockFlags; }
    uint32_t getOwnerFormID() const { return ownerFormID; }
    int32_t getOwnerRank() const { return ownerRank; }
    bool hasOwnerRank() const { return ownerRankPresent; }
    uint32_t getOwnerGlobalFormID() const { return ownerGlobalFormID; }
    bool unlockWithKey(uint32_t keyFormID);

    // Stable identifier for save/load (ESM FormID, 0 = runtime-only)
    uint32_t getFormID() const { return formID; }
    void setFormID(uint32_t id) { formID = id; }

    // Animation properties
    float getOpenScale() const { return openScale; }
    void setOpenScale(float scale) { openScale = scale; }
    float getAnimationDuration() const { return animationDuration; }
    void setAnimationDuration(float duration) { animationDuration = duration; }

    // Get current animation state (0.0 = closed, 1.0 = open)
    float getAnimationProgress() const { return animationProgress; }

private:
    ContainerState containerState;
    bool locked;
    uint8_t lockLevel = 0;
    uint32_t lockKeyFormID = 0;
    uint8_t lockFlags = 0;
    uint32_t ownerFormID = 0;
    int32_t ownerRank = 0;
    bool ownerRankPresent = false;
    uint32_t ownerGlobalFormID = 0;
    uint32_t formID;  // ESM FormID for save/load identity
    std::vector<InventoryItem> items;
    float totalWeight;
    float capacity;  // Maximum weight capacity
    float openScale;  // Scale multiplier when open (0.0 = closed, 1.0 = open)
    float animationDuration;
    float animationProgress;  // 0.0 to 1.0

    void updateAnimation(float deltaTime);
    void updateInteractionText();
    void recalculateWeight();
};
