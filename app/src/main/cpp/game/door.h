#pragma once

#include "interactable.h"
#include <glm/glm.hpp>

namespace oblivion { struct ReferenceData; }

/**
 * Door - An interactable door that can be opened/closed
 * Supports rotation animation and locked state
 */
class Door : public Interactable {
public:
    enum class DoorState {
        CLOSED,
        OPENING,
        OPEN,
        CLOSING
    };

    Door(std::shared_ptr<WorldObject> worldObj);
    ~Door() override = default;

    // Door-specific state
    DoorState getDoorState() const { return doorState; }
    bool isLocked() const { return locked; }
    void setLocked(bool lock) { locked = lock; }

    // Interaction
    bool onInteract(const glm::vec3& playerPos) override;
    void update(float deltaTime) override;

    // Door-specific properties
    float getOpenAngle() const { return openAngle; }
    void setOpenAngle(float angle) { openAngle = angle; }

    float getAnimationDuration() const { return animationDuration; }
    void setAnimationDuration(float duration) { animationDuration = duration; }

    // Get current rotation based on animation state
    glm::vec3 getCurrentRotation() const { return currentRotation; }

    // Teleportation to paired door (for interior doors)
    void setTeleportDoor(std::shared_ptr<Door> paired) { pairedDoor = paired; }
    std::shared_ptr<Door> getPairedDoor() const { return pairedDoor; }

    // REFR XLOC/XOWN/XRNK security and ownership.
    void applyReferenceData(const oblivion::ReferenceData& ref);
    uint8_t getLockLevel() const { return lockLevel; }
    uint32_t getLockKeyFormID() const { return lockKeyFormID; }
    uint8_t getLockFlags() const { return lockFlags; }
    uint32_t getOwnerFormID() const { return ownerFormID; }
    int32_t getOwnerRank() const { return ownerRank; }
    bool hasOwnerRank() const { return ownerRankPresent; }
    bool unlockWithKey(uint32_t keyFormID);

private:
    DoorState doorState;
    bool locked;
    uint8_t lockLevel = 0;
    uint32_t lockKeyFormID = 0;
    uint8_t lockFlags = 0;
    uint32_t ownerFormID = 0;
    int32_t ownerRank = 0;
    bool ownerRankPresent = false;
    float openAngle;
    float animationDuration;
    float animationProgress;  // 0.0 to 1.0
    glm::vec3 originalRotation;
    glm::vec3 currentRotation;
    std::shared_ptr<Door> pairedDoor;  // For paired doors (entrance/exit)

    void updateAnimation(float deltaTime);
    void updateInteractionText();
};
