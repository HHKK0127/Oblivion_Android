#pragma once

#include "npc.h"
#include "spell.h"
#include "../assets/esm_reader.h"
#include "../character/face_gen_morpher.h"
#include "../physics/physics_manager.h"
#include <unordered_map>
#include <vector>
#include <memory>
#include <android/log.h>

#define LOG_TAG "NpcManager"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

class AssetManager;
struct Player;  // game/player.h — applied by applyRaceToPlayer

// #288 S4: normalize RACE headParts[0] MODL to "meshes/<lowercase, slash>"
// (empty input returns empty). Exposed for the host unit test.
std::string normalizeNpcHeadPartPath(const std::string& modelPath);

class NpcManager {
private:
    std::unordered_map<uint32_t, std::shared_ptr<NPC>> npcs;
    std::unordered_map<uint32_t, std::vector<uint32_t>> cellNpcs;  // cellId → NPC IDs
    std::unordered_map<uint32_t, uint32_t> npcToCell;              // npcId → cellId
    const oblivion::ESMManager* m_esm = nullptr;
    const AssetManager* m_assetMgr = nullptr;
    facegen::FaceGenMorpher* m_faceGen = nullptr;
    std::unordered_map<uint32_t, facegen::FaceGenRecord> m_faceGenRecords;
    uint32_t nextNpcId;

    struct ActiveStatusEffect {
        SpellEffectType type;
        float remaining;
        float magnitude;
        std::string affectedAttribute;  // For FORTIFY_ATTR restoration
        uint32_t summonedNpcId = 0;     // For SUMMON cleanup
    };
    std::unordered_map<uint32_t, std::vector<ActiveStatusEffect>> m_statusEffects;

public:
    NpcManager();
    ~NpcManager();

    bool initialize();
    void cleanup();
    void update(float deltaTime);

    // NPC Management
    std::shared_ptr<NPC> createNPC(const std::string& name, const glm::vec3& position);
    // playerLevel <= 0 means unknown: negative ACBS level offsets clamp to 1.
    // The leveled-list path passes the real player level so level = max(1,
    // playerLevel + level) per UESP (minimum NPC level is 1).
    std::shared_ptr<NPC> createNPCFromESM(uint32_t formID, const glm::vec3& position,
                                          uint32_t playerLevel = 0);
    std::shared_ptr<NPC> spawnFromLeveledList(uint32_t leveledListFormID,
                                               uint32_t playerLevel,
                                               const glm::vec3& position,
                                               int recursionDepth = 0);
        // Resolve an NPC's body mesh from its RACE record (Oblivion stores NPC
        // models on the race, not the NPC_ record). Falls back to the default
        // Imperial male mesh when the race is unknown or has no model path.
        std::string resolveNpcMeshPath(const oblivion::NPCData& npcData) const;
        // Body/tail bind-pose mesh paths: GMST sRace{Male,Female}{UpperBody,
        // LowerBody,Hand,Foot}Model plus the RACE body section MODL (beast tail).
        std::vector<std::string> resolveNpcBodyPartPaths(const oblivion::NPCData& npcData) const;
        // #288 S4: RACE headParts[0] (FaceGenFace) NIF path normalized to
        // "meshes/..." (empty when the race has no head[0] or it is missing).
        std::string resolveNpcHeadPartPath(const oblivion::NPCData& npcData) const;
    void setESMManager(const oblivion::ESMManager* esm) { m_esm = esm; }
    void setAssetManager(const AssetManager* assetMgr) { m_assetMgr = assetMgr; }
    std::shared_ptr<NPC> getNPC(uint32_t npcId) const;
    void removeNPC(uint32_t npcId);

    /**
     * @brief Find a spawned NPC by its ESM base record FormID
     * @param formID Base record FormID (NPC_/CREA)
     * @return The NPC, or nullptr when no spawned actor uses that record
     */
    std::shared_ptr<NPC> getNpcByFormID(uint32_t formID) const;

    // Apply a RACE record's skill bonuses and racial spells to the game Player
    // (V-664). Reverts to the chargen base first, so re-applying is idempotent.
    // Returns false when the race is unknown.
    bool applyRaceToPlayer(Player& player, uint32_t raceFormID) const;

    // Phase 52: FaceGen integration
    bool generateNpcFace(uint32_t npcId, uint32_t formID);
    void setFaceGenMorpher(facegen::FaceGenMorpher* faceGen) { m_faceGen = faceGen; }

    // Status effect tracking (BSGN/LVLI/quest-driven)
    void addStatusEffect(NPC& npc, SpellEffectType type, float duration, float magnitude,
                         const std::string& affectedAttribute = "", uint32_t summonedNpcId = 0);
    void updateStatusEffects(NPC& npc, float deltaTime);
    bool hasStatusEffect(const NPC& npc, SpellEffectType type) const;


    // Query
    std::vector<std::shared_ptr<NPC>> getAllNPCs() const;
    std::vector<std::shared_ptr<NPC>> getNPCsInArea(const glm::vec3& center, float radius) const;

    // Cell Integration (NEW)
    std::vector<std::shared_ptr<NPC>> getNpcsForCell(uint32_t cellId) const;
    void registerNpcToCell(uint32_t npcId, uint32_t cellId);
    void unregisterNpcFromCell(uint32_t npcId);
    uint32_t getNpcCell(uint32_t npcId) const;

    size_t getNPCCount() const { return npcs.size(); }

    // Phase 46: Physics integration
    void createPhysicsCharacter(uint32_t npcId, float height = 1.8f, float radius = 0.3f);
    void removePhysicsCharacter(uint32_t npcId);
    void updatePhysics(float deltaTime);
    JPH::CharacterVirtual* getPhysicsCharacter(uint32_t npcId) const;

    void logNpcStatus() const;

private:
    // Phase 46: Physics characters for NPCs
    std::unordered_map<uint32_t, JPH::CharacterVirtual*> physicsCharacters;
};
