#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <memory>
#include <unordered_map>
#include <array>
#include <glm/glm.hpp>
#include "../character/facegen_coefficients.h"
#include "../character/facegen_head.h"
#include "../character/facegen_animation.h"

namespace oblivion {
    class NavMeshManager;  // Forward declaration
}
namespace animation {
    class NpcAnimationRuntime;
}
class Mesh;

enum class AIState {
    IDLE,           // Standing/waiting
    WANDER,         // Random movement
    PATROL,         // Patrolling along waypoints
    FOLLOW_PLAYER,  // Following player
    COMBAT          // In combat with enemy
};

struct CharacterStatus {
    // Character creation identity. Kept in the shared status object so the
    // confirmed name is available to the player-state handoff.
    std::string name;

    // Race chosen at creation, carried as the race form's FormID — the
    // reference-hold the original uses for the TESRace selection (RE v365
    // (b), partially confirmed) and the field face_gen_data.h's FaceGenRecord
    // already uses. 0 means no selection was available (ESM not wired).
    uint32_t raceFormID = 0;

    // Core Vitals
    float currentHealth;
    float maxHealth;
    float currentMana;
    float maxMana;
    float stamina;
    float maxStamina;

    // Level & Experience
    uint32_t level = 1;
    float experience = 0.0f;

    // Attributes (Oblivion 8 attributes)
    std::unordered_map<std::string, float> attributes;  // Strength, Intelligence, etc.

    // Skills
    std::unordered_map<std::string, float> skills;  // Blade, Magic, etc.

    // Equipment & Combat
    uint32_t equippedWeaponId;
    float weaponDamage;
    float armorRating;

    // Magic System
    std::vector<uint32_t> knownSpells;     // Spell IDs this NPC can cast
    std::vector<uint32_t> equippedSpells;  // Currently equipped spells

    // Oblivion Actor Value (AV) IDs. Indices follow the canonical 73-entry table
    // at 0x00B0A1A8 in the original executable (RE_EXE_REPORT §46.1): 0-7 are the
    // attributes, 8-11 the derived values, 12-32 the skills. AV 10 is Fatigue in
    // the original; this port names the same value "stamina".
        static constexpr uint32_t AV_STRENGTH     = 0;
        static constexpr uint32_t AV_INTELLIGENCE = 1;
        static constexpr uint32_t AV_WILLPOWER    = 2;
        static constexpr uint32_t AV_AGILITY      = 3;
        static constexpr uint32_t AV_SPEED        = 4;
        static constexpr uint32_t AV_ENDURANCE    = 5;
        static constexpr uint32_t AV_PERSONALITY  = 6;
        static constexpr uint32_t AV_LUCK         = 7;
        static constexpr uint32_t AV_HEALTH       = 8;
        static constexpr uint32_t AV_MAGICKA      = 9;
        static constexpr uint32_t AV_STAMINA      = 10;   // Fatigue
        static constexpr uint32_t AV_ENCUMBRANCE  = 11;

        // Methods
        CharacterStatus();
        void initialize(float baseHealth, float baseMana, uint32_t level);
        bool isAlive() const { return currentHealth > 0.0f; }
        // Returns true when the HP write landed at 0 (death), mirroring the
        // return 1/0 of FUN_00488830's caller (RE_EXE_REPORT 41.2.4).
        bool takeDamage(float amount);
        void heal(float amount);
        float getAttributeBonus(const std::string& attr) const;

        // Real AV read accessor. Mirrors the confirmed RE behavior (RE_EXE_REPORT
        // §17.11.7): AV values are stored in an equipped magic-handle object and
        // read through GetActorValue. AV 8 (Health) applies the current/max ratio
        // ("magicka multiplier"); a zero max is guarded to a ratio of 1.0.
        float getActorValue(uint32_t avId) const;
    };

struct NPC {
    uint32_t npcId;
    std::string name;
    std::string race;
    std::string class_;

    // Position & Movement
    glm::vec3 position;
    glm::vec3 editorLocation{0.0f, 0.0f, 0.0f};  // placed position (PLDT type3)
    glm::vec3 rotation;
    float moveSpeed;

    // Graphics System (Mesh Binding)
    std::shared_ptr<class Mesh> mesh;           // 3D mesh for rendering
    std::string meshAssetPath;                  // Asset path: e.g., "meshes/creatures/imp.nif"
    // RACE/GMST body + tail parts converted to skeleton-space bind pose (v940).
    // Paths are loaded lazily into bodyMeshes; empty for creatures/procedural.
    std::vector<std::string> bodyMeshPaths;
    std::vector<std::shared_ptr<Mesh>> bodyMeshes;
    bool bodyMeshesLoaded = false;
    // #343: per-NPC idle skeleton/animator + CPU skinning for bodyMeshes.
    std::shared_ptr<animation::NpcAnimationRuntime> npcAnimation;
    glm::mat4 modelMatrix;                      // Model matrix (computed from position/rotation)

    // AI & Behavior
    AIState aiState;
    glm::vec3 targetPosition;
    float wanderRadius;

    // NavMesh Pathfinding
    std::vector<glm::vec3> currentPath;  // Current path to follow
    int currentPathIndex;                 // Current waypoint index
    float pathReachThreshold;             // Distance to consider waypoint reached

    // Combat System
    CharacterStatus status;
    float lastDamageTime;
    bool inCombat;
    std::shared_ptr<NPC> combatTarget;  // Current combat opponent
    float combatEngagementTime;
    bool hostileToPlayer = false;    // Aggro'd against the player (console aggro/calm)
    float playerAttackTimer = 0.0f;  // Cooldown timer for attacks against the player

    // Death handling (RE_EXE_REPORT 41.2.4)
    bool deadState = false;              // Death state flag (actor vt+0xf8)
    glm::vec3 knockbackDirection{0.0f};  // Death knockback direction (vt+0x118/0x120)
    float knockbackTimer = 0.0f;         // Remaining knockback slide time
    static constexpr float KNOCKBACK_DURATION = 0.35f;
    static constexpr float KNOCKBACK_SPEED = 6.0f;

    // Animation State (for Imperial Weave integration)
    enum class AnimState : uint8_t {
        IDLE,
        WALK,
        RUN,
        ATTACK,
        HIT_REACTION,
        BLOCK,
        DEATH
    };
    AnimState animState = AnimState::IDLE;
    float animTimer = 0.0f;
    static constexpr float HIT_REACTION_DURATION = 0.5f;
    static constexpr float ATTACK_DURATION = 0.8f;

    // FaceGen Properties (Phase 52)
    bool isFemale = false;
    float age = 30.0f;
    std::string texturePath;  // Face texture override
    // #288 S0/S1/S4: NPC_ FGGS/FGGA/FGTS (f32 50/30/50) and FNAM carried on
    // the runtime NPC; the initial RACE+NPC coefficient block (0x552990
    // element sum) and the RACE headParts[0] (FaceGenFace) NIF path.
    std::array<float, 50> fggs{};
    std::array<float, 30> fgga{};
    std::array<float, 50> fgts{};
    bool hasFggs = false;
    bool hasFgga = false;
    bool hasFgts = false;
    uint16_t faceRace = 0;
    facegen::FaceGenCoefficients facegenCoefficients{};
    std::string facegenHeadPath;
    std::shared_ptr<Mesh> facegenHeadMesh;
    bool facegenHeadLoaded = false;
    // #288 S6/S7/head[1..8]: head[0] ICON (face DDS base), all 9 RACE head
    // slot specs/runtimes and the animData C arrays (13/17/16/1, zero-init).
    std::string facegenHeadIconPath;
    std::vector<facegen::HeadPartRuntime> facegenHeadParts;
    // #288 LT-3a S7: external weight input for the next per-frame update
    // (default zero = static face) and the BSFaceGenAnimationData runtime whose
    // per-frame update (v1004 0x54c090 path) publishes the getter weights.
    facegen::FaceGenAnimationWeights facegenAnimWeights{};
    facegen::FaceGenAnimationData facegenAnimData;

    // Quest System
    std::vector<uint32_t> availableQuests;  // Quest IDs this NPC can give
    std::vector<uint32_t> givenQuests;      // Quests already given

    // ESM linkage
    uint32_t formID = 0;                    // Base record FormID (NPC_/CREA), 0 if procedural
    std::vector<uint32_t> factionFormIDs;   // Faction memberships (for dialogue branching)

    // Methods
    NPC(uint32_t id, const std::string& n);
    ~NPC();

    void update(float deltaTime);
    // hitDirection: knockback direction from the attacker; only consumed when
    // death occurs (RE_EXE_REPORT 41.2.4, vt+0x118/0x120).
    void takeDamage(float amount, const glm::vec3& hitDirection = glm::vec3(0.0f));
    // Central death pipeline (original: actor vt+0x2c8 -> FUN_004dc000).
    void onDeath(const glm::vec3& hitDirection = glm::vec3(0.0f));
    bool isDeadState() const { return deadState; }
    void heal(float amount);
    // Restores a dead actor to full health (RE_EXE_REPORT 68.2, actor
    // vt+0x20C). Normal healing refuses to touch a corpse.
    void resurrect();
    float getAttackPower() const;
    bool canAttack() const;
    void enterCombat(std::shared_ptr<NPC> opponent);
    void exitCombat();
    void setAIState(AIState newState);
    // #316: console `setai <npcId> <state>` name mapping. Returns false and
    // leaves aiState unchanged for an unknown/unsupported state name.
    bool setAIStateByName(const std::string& name);
    void moveTo(const glm::vec3& target, const oblivion::NavMeshManager* navMesh = nullptr);

    void addQuestToOffer(uint32_t questId);
    std::vector<uint32_t> getOfferedQuests() const;
    bool hasCompletedQuest(uint32_t questId) const;

    // Animation State Management
    void triggerHitReaction();
    void triggerAttack();
    void triggerBlock();
    void triggerDeath();
    void updateAnimState(float deltaTime);
    AnimState getAnimState() const { return animState; }

    // Magic System
    float lastSpellCastTime;
    uint32_t selectSpellForCombat();  // Spell selection AI for combat
    bool canCastSpell(uint32_t spellId) const;

    // Graphics System
    void updateModelMatrix();  // Update modelMatrix from position/rotation
};
