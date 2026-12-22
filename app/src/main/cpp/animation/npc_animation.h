#pragma once

// Per-NPC idle animation runtime (#343).
//
// Spawned NPCs draw body/head parts in bind pose unless their parts are
// deformed by the skeleton. This class owns the NPC-side skeleton (generated
// from skeleton.nif / skeletonbeast.nif), the companion idle.kf playback
// (AnimationPlayer + AnimController's Idle slot), and CPU skinning of each
// body-part mesh against the shape-local NiSkinData weights.

#include <cstdint>
#include <memory>
#include <string>
#include <vector>

#include <glm/glm.hpp>

#include "anim_controller.h"
#include "animation_player.h"
#include "skeleton.h"

class AssetManager;
class Mesh;

namespace animation {

// Up to four bone slots per skinned vertex; boneSlot indexes PartSkin::bones.
struct NpcVertexWeight {
    int boneSlot[4] = {-1, -1, -1, -1};
    float weight[4] = {0.0f, 0.0f, 0.0f, 0.0f};
};

class NpcAnimationRuntime {
public:
    NpcAnimationRuntime() = default;

    // modelPath selects the skeleton graph (human vs beast); partPaths and
    // partMeshes are parallel entries for the loaded body parts.
    bool initialize(AssetManager& assets, uint32_t npcId,
                    const std::string& modelPath,
                    const std::vector<std::string>& partPaths,
                    const std::vector<std::shared_ptr<Mesh>>& partMeshes);

    // Advance the idle sequence and write the skinned positions back to every
    // part mesh. `waiting` is the NPC's AI IDLE state (bool equivalent of
    // AIState::IDLE).
    void update(float deltaTime, bool waiting);

    bool isReady() const { return ready_; }
    int idleSlot() const { return idleSlot_; }

private:
    struct PartBone {
        int skeletonIndex = -1;
        // B_i * S from the part's NiSkinData: maps geometry space into the
        // bone's bind-local space (equals W_i(bind)^-1 in the shipped data).
        glm::mat4 bindInverse;
    };

    struct PartSkin {
        std::shared_ptr<Mesh> mesh;
        std::vector<glm::vec3> bindPositions;
        std::vector<NpcVertexWeight> weights;
        std::vector<PartBone> bones;
    };

    bool loadPartSkin(AssetManager& assets, const std::string& partPath,
                      PartSkin& part);
    bool loadIdleAnimation(AssetManager& assets, const std::string& modelPath,
                           const std::vector<std::string>& partPaths);

    Skeleton skeleton_;
    AnimationPlayer player_;
    AnimController controller_;
    std::vector<NIFControllerSequence> sequences_;
    std::vector<PartSkin> parts_;

    uint32_t npcId_ = 0;
    bool ready_ = false;
    bool idleRequested_ = false;
    int idleSlot_ = -1;
    uint16_t idleGroupWord_ = kAnimGroupEmptyWord;
    int lastAiState_ = -1;
    uint64_t frameCount_ = 0;
    float logTimer_ = 0.0f;
};

}  // namespace animation
