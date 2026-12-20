#include "npc_manager.h"
#include "gmst_defaults.h"
#include "player.h"
#include "../assets/asset_manager.h"
#include <algorithm>
#include <cctype>
#include <cmath>
#include <cstdlib>
#include <ctime>
#include <utility>
#include "../util/msvc_lcg.h"

NpcManager::NpcManager() : nextNpcId(1000) {
    LOGD("NpcManager created");
}

NpcManager::~NpcManager() {
    cleanup();
    LOGD("NpcManager destroyed");
}

bool NpcManager::initialize() {
    LOGI("NpcManager initialized");
    return true;
}

void NpcManager::cleanup() {
    // Clean up physics characters
    auto& physics = oblivion::PhysicsManager::getInstance();
    for (auto& pair : physicsCharacters) {
        if (pair.second) {
            physics.destroyCharacter(pair.second);
        }
    }
    physicsCharacters.clear();

    npcs.clear();
    cellNpcs.clear();
    npcToCell.clear();
    m_statusEffects.clear();
    m_faceGenRecords.clear();
    m_esm = nullptr;
    m_faceGen = nullptr;
    nextNpcId = 1000;
    LOGD("NpcManager cleaned up");
}

void NpcManager::update(float deltaTime) {
    // Update physics characters
    updatePhysics(deltaTime);

    // Update NPC logic
    for (auto& pair : npcs) {
        if (pair.second) {
            pair.second->update(deltaTime);
        }
    }
}

std::shared_ptr<NPC> NpcManager::createNPC(const std::string& name, const glm::vec3& position) {
    uint32_t npcId = nextNpcId++;
    auto npc = std::make_shared<NPC>(npcId, name);
    npc->position = position;
    npc->editorLocation = position;
    npcs[npcId] = npc;

    LOGD("NPC created: ID=%u, Name=%s, Pos=(%.1f, %.1f, %.1f)",
         npcId, name.c_str(), position.x, position.y, position.z);
    return npc;
}

std::shared_ptr<NPC> NpcManager::getNPC(uint32_t npcId) const {
    auto it = npcs.find(npcId);
    if (it == npcs.end()) {
        return nullptr;
    }
    return it->second;
}

std::shared_ptr<NPC> NpcManager::getNpcByFormID(uint32_t formID) const {
    if (formID == 0) return nullptr;
    for (const auto& entry : npcs) {
        if (entry.second && entry.second->formID == formID) {
            return entry.second;
        }
    }
    return nullptr;
}

void NpcManager::removeNPC(uint32_t npcId) {
    auto it = npcs.find(npcId);
    if (it != npcs.end()) {
        LOGD("NPC removed: ID=%u", npcId);
        npcs.erase(it);
    }
}

std::vector<std::shared_ptr<NPC>> NpcManager::getAllNPCs() const {
    std::vector<std::shared_ptr<NPC>> result;
    result.reserve(npcs.size());  // Pre-allocate space for all NPCs
    for (const auto& pair : npcs) {
        result.push_back(pair.second);
    }
    return result;
}

std::vector<std::shared_ptr<NPC>> NpcManager::getNPCsInArea(const glm::vec3& center, float radius) const {
    std::vector<std::shared_ptr<NPC>> result;
    result.reserve(10);  // Pre-allocate space for typical nearby NPC count
    float radiusSq = radius * radius;  // Avoid sqrt by comparing squared distances

    for (const auto& pair : npcs) {
        if (pair.second) {
            glm::vec3 diff = pair.second->position - center;
            float distanceSq = diff.x * diff.x + diff.y * diff.y + diff.z * diff.z;
            if (distanceSq <= radiusSq) {
                result.push_back(pair.second);
            }
        }
    }
    return result;
}

// Cell Integration Methods (NEW)
std::vector<std::shared_ptr<NPC>> NpcManager::getNpcsForCell(uint32_t cellId) const {
    std::vector<std::shared_ptr<NPC>> result;
    auto it = cellNpcs.find(cellId);
    if (it != cellNpcs.end()) {
        result.reserve(it->second.size());
        for (uint32_t npcId : it->second) {
            auto npc = getNPC(npcId);
            if (npc) {
                result.push_back(npc);
            }
        }
    }
    LOGD("getNpcsForCell: Cell=%u returned %zu NPCs", cellId, result.size());
    return result;
}

void NpcManager::registerNpcToCell(uint32_t npcId, uint32_t cellId) {
    // Check if NPC is already in this cell
    auto npcCellIt = npcToCell.find(npcId);
    if (npcCellIt != npcToCell.end() && npcCellIt->second == cellId) {
        // Already in this cell, nothing to do
        return;
    }

    // If NPC is in a different cell, remove from old cell first
    if (npcCellIt != npcToCell.end()) {
        uint32_t oldCellId = npcCellIt->second;
        auto oldCellNpcsIt = cellNpcs.find(oldCellId);
        if (oldCellNpcsIt != cellNpcs.end()) {
            auto& npcList = oldCellNpcsIt->second;
            npcList.erase(std::remove(npcList.begin(), npcList.end(), npcId), npcList.end());
            LOGD("NPC moved from cell %u to cell %u: ID=%u", oldCellId, cellId, npcId);
        }
    }

    // Add NPC to new cell
    cellNpcs[cellId].push_back(npcId);
    npcToCell[npcId] = cellId;

    LOGD("NPC registered to cell: NPC=%u, Cell=%u", npcId, cellId);
}

void NpcManager::unregisterNpcFromCell(uint32_t npcId) {
    auto cellIt = npcToCell.find(npcId);
    if (cellIt == npcToCell.end()) {
        LOGW("NPC not registered in any cell: ID=%u", npcId);
        return;
    }

    uint32_t cellId = cellIt->second;

    // Remove NPC from cell's NPC list
    auto npcsIt = cellNpcs.find(cellId);
    if (npcsIt != cellNpcs.end()) {
        auto& npcList = npcsIt->second;
        npcList.erase(std::remove(npcList.begin(), npcList.end(), npcId), npcList.end());
    }

    // Remove NPC to cell mapping
    npcToCell.erase(cellIt);

    LOGD("NPC unregistered from cell: NPC=%u, Cell=%u", npcId, cellId);
}

uint32_t NpcManager::getNpcCell(uint32_t npcId) const {
    auto it = npcToCell.find(npcId);
    if (it == npcToCell.end()) {
        return UINT32_MAX;  // Invalid cell ID (no cell assigned)
    }
    return it->second;
}

void NpcManager::logNpcStatus() const {
    LOGD("========== NPC Manager Status ==========");
    LOGD("Total NPCs: %zu", npcs.size());
    LOGD("=======================================");
}

// ============================================================
// ESM Data Integration
// ============================================================

static uint32_t resolveNpcLevel(int16_t level, uint32_t playerLevel) {
    if (level < 0) {
        if (playerLevel == 0) return 1;  // unknown player level: conservative clamp
        const int32_t resolved = static_cast<int32_t>(playerLevel) + level;
        return static_cast<uint32_t>(resolved < 1 ? 1 : resolved);
    }
    return static_cast<uint32_t>(level < 1 ? 1 : level);
}

std::shared_ptr<NPC> NpcManager::createNPCFromESM(uint32_t formID, const glm::vec3& position,
                                                   uint32_t playerLevel) {
    if (!m_esm) {
        LOGW("createNPCFromESM: ESMManager not set, falling back to createNPC");
        return createNPC("Unknown", position);
    }

    // Try NPC_ record first (placed actors from ACHR records)
    const oblivion::NPCData* npcData = m_esm->findNPC(formID);
    if (npcData) {
        uint32_t npcId = nextNpcId++;
        auto npc = std::make_shared<NPC>(
            npcId, npcData->fullName.empty() ? npcData->editorID : npcData->fullName);
        npc->position = position;
        npc->editorLocation = position;
        npc->class_ = npcData->className.empty() ? npcData->editorID : npcData->className;
        // RNAM is a race FormID; resolve its editorID for the race-name string
        // (retail records carry no string). Falls back to "Imperial" if unknown.
        std::string raceName = npcData->race;
        if (raceName.empty() && npcData->raceID != 0) {
            if (const oblivion::RaceData* race = m_esm->findRace(npcData->raceID)) {
                raceName = race->editorID.empty() ? race->fullName : race->editorID;
            }
        }
        npc->race = raceName.empty() ? "Imperial" : raceName;

        // ACBS level is s16; negative values are PC-level offsets. When the
        // caller passes playerLevel (leveled-list path) resolve
        // max(1, playerLevel + level); otherwise clamp to 1.
        const uint32_t statusLevel = resolveNpcLevel(npcData->level, playerLevel);
        npc->status.initialize(
            static_cast<float>(npcData->health),
            static_cast<float>(npcData->magicka),
            statusLevel);
        npc->status.maxStamina = static_cast<float>(npcData->stamina);
        npc->status.stamina = npc->status.maxStamina;

        npc->meshAssetPath = resolveNpcMeshPath(*npcData);
        npc->isFemale = npcData->isFemale;
        npc->bodyMeshPaths = resolveNpcBodyPartPaths(*npcData);

        // #288 S0/S1: carry NPC_ FaceGen arrays/FNAM and build the initial
        // RACE+NPC coefficient block (0x552990 element sum).
        npc->fggs = npcData->fggs;
        npc->fgga = npcData->fgga;
        npc->fgts = npcData->fgts;
        npc->hasFggs = npcData->hasFggs;
        npc->hasFgga = npcData->hasFgga;
        npc->hasFgts = npcData->hasFgts;
        npc->faceRace = npcData->faceRace;
        facegen::FaceGenCoefficients npcCoeffs;
        npcCoeffs.geometrySymmetric = npcData->fggs;
        npcCoeffs.geometryAsymmetric = npcData->fgga;
        npcCoeffs.textureSymmetric = npcData->fgts;
        facegen::FaceGenCoefficients raceCoeffs;
        if (m_esm && npcData->raceID != 0) {
            if (const oblivion::RaceData* race = m_esm->findRace(npcData->raceID)) {
                raceCoeffs.geometrySymmetric = race->fggs;
                raceCoeffs.geometryAsymmetric = race->fgga;
                raceCoeffs.textureSymmetric = race->fgts;
            }
        }
        npc->facegenCoefficients = facegen::combineRaceAndNpc(raceCoeffs, npcCoeffs);
        npc->facegenHeadPath = resolveNpcHeadPartPath(*npcData);
        // #288 head[1..8]: all 9 RACE head slot specs (INDX + MODL + ICON);
        // the original's ear gender rule is applied in the spec's active flag.
        npc->facegenHeadIconPath.clear();
        npc->facegenHeadParts.clear();
        if (m_esm && npcData->raceID != 0) {
            if (const oblivion::RaceData* race = m_esm->findRace(npcData->raceID)) {
                if (!race->headParts[0].iconPath.empty()) {
                    npc->facegenHeadIconPath = race->headParts[0].iconPath;
                }
                for (auto& spec :
                     facegen::buildNpcHeadPartSpecs(*race, npc->isFemale)) {
                    facegen::HeadPartRuntime runtime;
                    runtime.spec = std::move(spec);
                    npc->facegenHeadParts.push_back(std::move(runtime));
                }
            }
        }

        npc->formID = formID;
        if (npcData->factionID != 0) {
            npc->factionFormIDs.push_back(npcData->factionID);
        }

        npcs[npcId] = npc;
                return npc;
            }

            // Try creature (ACRE records)
    const oblivion::CreatureData* creature = m_esm->findCreature(formID);
    if (creature) {
        uint32_t npcId = nextNpcId++;
        auto npc = std::make_shared<NPC>(npcId, creature->fullName.empty() ? creature->editorID : creature->fullName);
        npc->position = position;
        npc->editorLocation = position;
        npc->race = "Creature";
        npc->class_ = "Creature";

        // Apply ESM creature stats
        npc->status.maxHealth = static_cast<float>(creature->health);
        npc->status.currentHealth = npc->status.maxHealth;
        npc->status.maxMana = 0.0f;
        npc->status.currentMana = 0.0f;
        npc->status.maxStamina = static_cast<float>(creature->fatigue);
        npc->status.stamina = npc->status.maxStamina;
        npc->status.level = resolveNpcLevel(creature->level, playerLevel);
        npc->status.weaponDamage = static_cast<float>(creature->attackDamage);

        // Set mesh path from ESM model
        npc->meshAssetPath = creature->modelPath;

        npc->formID = formID;
        if (creature->factionID != 0) {
            npc->factionFormIDs.push_back(creature->factionID);
        }

        npcs[npcId] = npc;
                return npc;
    }

    // Fallback: generic NPC
    LOGW("createNPCFromESM: formID 0x%08X not found in NPC_ or CREA records", formID);
    return createNPC("Unknown", position);
}

    std::string NpcManager::resolveNpcMeshPath(const oblivion::NPCData& npcData) const {
        // Oblivion resolves NPC body meshes from the RACE record, not the NPC_
        // record itself. Fall back to the default Imperial male mesh when the
        // race is unknown or carries no model path.
        std::string resolved;
        if (npcData.raceID != 0 && m_esm) {
            const oblivion::RaceData* race = m_esm->findRace(npcData.raceID);
            if (race) {
                // Original FUN_0052bdb0: beast = either sex's RACE body MODL
                // (tail mesh) is nonempty; select GMST sNPCModelBeast /
                // sNPCModel (0xB38B68/0xB38B70) for the skeleton path. There
                // is no DATA beast bit (v925/v926).
                const bool beast = race->isBeast();
                const char* key = beast ? "sNPCModelBeast" : "sNPCModel";
                const char* skeleton = oblivion::gmst::getStringLive(key);
                if (skeleton && skeleton[0] != '\0') {
                    resolved = skeleton;
                    LOGD("NPC skeleton resolved from race 0x%08X beast=%d (%s): %s",
                         npcData.raceID, beast ? 1 : 0, key, skeleton);
                } else {
                    LOGW("resolveNpcMeshPath: race 0x%08X beast=%d but GMST %s is empty",
                         npcData.raceID, beast ? 1 : 0, key);
                }
            } else {
                LOGW("resolveNpcMeshPath: race 0x%08X not found in race index", npcData.raceID);
            }
        } else {
            LOGW("resolveNpcMeshPath: raceID=0x%08X (m_esm=%s)", npcData.raceID,
                 m_esm ? "present" : "null");
        }

        // RACE model paths are spelled like "Characters\Imperial\HeadHuman.nif"
        // while the asset lookup (and the loose files on Android) expect a
        // lowercase, slash-separated "meshes/..." path. Normalize here so the
        // fallback below can resolve to a real on-device mesh.
        if (!resolved.empty()) {
            std::string norm = resolved;
            for (char& c : norm) {
                c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
            }
            std::replace(norm.begin(), norm.end(), '\\', '/');
            if (norm.rfind("meshes/", 0) != 0) {
                norm = "meshes/" + norm;
            }
            // Verify the resolved mesh actually exists on device (or in a BSA).
            // A missing head mesh used to fall into the permanent "unresolved"
            // cache in the renderer, so guard against it here.
            if (m_assetMgr && !m_assetMgr->fileExists(norm)) {
                LOGW("resolveNpcMeshPath: '%s' not found on device, "
                     "falling back to headhuman.nif", norm.c_str());
                return "meshes/characters/imperial/headhuman.nif";
            }
            return norm;
        }

        // No RACE or empty path: use a mesh that is actually present on device.
        return "meshes/characters/imperial/headhuman.nif";
    }

std::vector<std::string> NpcManager::resolveNpcBodyPartPaths(
    const oblivion::NPCData& npcData) const {
    std::vector<std::string> result;
    auto normalize = [](const std::string& src) {
        std::string norm = src;
        for (char& c : norm) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }
        std::replace(norm.begin(), norm.end(), '\\', '/');
        if (norm.rfind("meshes/", 0) != 0) norm = "meshes/" + norm;
        return norm;
    };
    auto addPath = [&](const char* key, const char* raw) {
        if (!raw || raw[0] == '\0') return;
        const std::string path = normalize(raw);
        for (const auto& existing : result) {
            if (existing == path) return;
        }
        if (m_assetMgr && !m_assetMgr->fileExists(path)) {
            LOGW("resolveNpcBodyPartPaths: %s not found: %s", key, path.c_str());
            return;
        }
        result.push_back(path);
        LOGD("resolveNpcBodyPartPaths: %s -> %s", key, path.c_str());
    };

    const bool female = npcData.isFemale;
    const char* keys[4] = {
        female ? "sRaceFemaleUpperBodyModel" : "sRaceMaleUpperBodyModel",
        female ? "sRaceFemaleLowerBodyModel" : "sRaceMaleLowerBodyModel",
        female ? "sRaceFemaleHandModel" : "sRaceMaleHandModel",
        female ? "sRaceFemaleFootModel" : "sRaceMaleFootModel",
    };
    for (const char* key : keys) {
        addPath(key, oblivion::gmst::getStringLive(key));
    }

    if (m_esm && npcData.raceID != 0) {
        if (const oblivion::RaceData* race = m_esm->findRace(npcData.raceID)) {
            const std::string& tail = female ? race->femaleModelPath : race->maleModelPath;
            if (!tail.empty()) addPath("RACE body MODL", tail.c_str());
        }
    }
    return result;
}

std::string normalizeNpcHeadPartPath(const std::string& modelPath) {
    if (modelPath.empty()) return {};
    std::string norm = modelPath;
    for (char& c : norm) {
        c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
    }
    std::replace(norm.begin(), norm.end(), '\\', '/');
    if (norm.rfind("meshes/", 0) != 0) norm = "meshes/" + norm;
    return norm;
}

std::string NpcManager::resolveNpcHeadPartPath(
    const oblivion::NPCData& npcData) const {
    if (!m_esm || npcData.raceID == 0) return {};
    const oblivion::RaceData* race = m_esm->findRace(npcData.raceID);
    if (!race) return {};
    const auto& head = race->headParts[0];
    if (!head.present || head.modelPath.empty()) return {};
    const std::string norm = normalizeNpcHeadPartPath(head.modelPath);
    if (m_assetMgr && !m_assetMgr->fileExists(norm)) {
        LOGW("resolveNpcHeadPartPath: head[0] not found: %s", norm.c_str());
        return {};
    }
    return norm;
}

std::shared_ptr<NPC> NpcManager::spawnFromLeveledList(uint32_t leveledListFormID,
                                                       uint32_t playerLevel,
                                                       const glm::vec3& position,
                                                       int recursionDepth) {
    // FIX: Prevent infinite recursion from circular leveled list references
    constexpr int MAX_RECURSION = 10;
    if (recursionDepth > MAX_RECURSION) {
        LOGW("spawnFromLeveledList: Max recursion depth exceeded for list 0x%08X, possible circular reference",
             leveledListFormID);
        return nullptr;
    }

    if (!m_esm) {
        LOGW("spawnFromLeveledList: ESMManager not set");
        return nullptr;
    }

    const oblivion::LeveledListData* lvlc = m_esm->findLeveledList(leveledListFormID);
    if (!lvlc) {
        LOGW("spawnFromLeveledList: LeveledList 0x%08X not found", leveledListFormID);
        return nullptr;
    }

    // ChanceNone: probability (0-100) that nothing spawns
    if (lvlc->chanceNone > 0) {
        int roll = oblivion::rng::rand_range(0, 99);
        if (roll < lvlc->chanceNone) {
            LOGD("spawnFromLeveledList: ChanceNone=%u, roll=%d — nothing spawned", lvlc->chanceNone, roll);
            return nullptr;
        }
    }

    // Collect entries whose level <= playerLevel
    std::vector<const oblivion::LeveledListEntry*> eligible;
    for (const auto& entry : lvlc->entries) {
        if (entry.level <= playerLevel) {
            eligible.push_back(&entry);
        }
    }

    if (eligible.empty()) {
        LOGW("spawnFromLeveledList: No eligible entries for playerLevel=%u in list 0x%08X",
             playerLevel, leveledListFormID);
        return nullptr;
    }

    // Pick a random eligible entry
    const oblivion::LeveledListEntry* chosen = eligible[oblivion::rng::rand_range(0, static_cast<int>(eligible.size()) - 1)];

    // If the referenced formID is itself a leveled list, recurse
    const oblivion::LeveledListData* nestedList = m_esm->findLeveledList(chosen->referencedFormID);
    if (nestedList) {
        return spawnFromLeveledList(chosen->referencedFormID, playerLevel, position, recursionDepth + 1);
    }

    // Otherwise spawn as creature (pass playerLevel so negative ACBS offsets
    // resolve to max(1, playerLevel + level)).
    auto npc = createNPCFromESM(chosen->referencedFormID, position, playerLevel);
    if (npc) {
        LOGI("spawnFromLeveledList: Spawned %s from list 0x%08X (level %u, entry level %u)",
             npc->name.c_str(), leveledListFormID, playerLevel, chosen->level);
    }
    return npc;
}

bool NpcManager::applyRaceToPlayer(Player& player, uint32_t raceFormID) const {
    if (!m_esm) {
        LOGW("applyRaceToPlayer: ESMManager not set");
        return false;
    }
    const oblivion::RaceData* race = m_esm->findRace(raceFormID);
    if (!race) {
        LOGW("applyRaceToPlayer: Race 0x%08X not found", raceFormID);
        return false;
    }
    // V-664: the skill bonuses (RACE DATA, 7 x (AV index, bonus)) and the racial
    // spells (SPLO) are mapped here; health is derived in Player::applyRace from
    // Endurance (2 x Endurance, V-664-3). The base attributes come from RACE ATTR
    // (V-664-2), and the physique multipliers from RACE DATA +16..+31 (#016
    // stage 2a); both pick the male/female row once, here, from the player's sex.
    const bool female = player.isFemale();
    Player::RaceBonus rb;
    rb.skillBonuses = race->skillBonuses;
    rb.spells = race->spellFormIDs;
    rb.hasAttr = race->hasAttr;
    if (rb.hasAttr) {
        for (int i = 0; i < oblivion::RaceData::kAttrCount; ++i) {
            rb.attrs[i] = race->attr(static_cast<oblivion::RaceData::AttrIndex>(i),
                                     female);
        }
    }
    rb.height = female ? race->femaleHeight : race->maleHeight;
    rb.weight = female ? race->femaleWeight : race->maleWeight;
    player.applyRace(rb);
    LOGI("Race applied to player: %s (skillBonuses=%zu, spells=%zu, attrs=%s, height=%.3f, weight=%.3f)",
         race->fullName.c_str(), rb.skillBonuses.size(), rb.spells.size(),
         rb.hasAttr ? "ATTR" : "base", player.raceHeight, player.raceWeight);
    return true;
}

// ============================================================
// Status Effect System
// ============================================================

void NpcManager::addStatusEffect(NPC& npc, SpellEffectType type, float duration, float magnitude,
                                  const std::string& affectedAttribute, uint32_t summonedNpcId) {
    ActiveStatusEffect effect;
    effect.type = type;
    effect.remaining = duration;
    effect.magnitude = magnitude;
    effect.affectedAttribute = affectedAttribute;
    effect.summonedNpcId = summonedNpcId;
    m_statusEffects[npc.npcId].push_back(effect);

    // Apply immediate effects
        switch (type) {
            case SpellEffectType::PARALYZE:
                npc.setAIState(AIState::IDLE);
                break;
            case SpellEffectType::INVISIBILITY:
            case SpellEffectType::FORTIFY_ATTR:
            case SpellEffectType::SUMMON:
            default:
                break;
        }
    }

void NpcManager::updateStatusEffects(NPC& npc, float deltaTime) {
    auto it = m_statusEffects.find(npc.npcId);
    if (it == m_statusEffects.end()) return;

    auto& effects = it->second;
    for (auto effIt = effects.begin(); effIt != effects.end(); ) {
        effIt->remaining -= deltaTime;
        if (effIt->remaining <= 0.0f) {
            // Effect expired — remove side effects
            switch (effIt->type) {
                case SpellEffectType::PARALYZE:
                    npc.setAIState(AIState::IDLE);
                    LOGI("NPC %s paralysis wore off", npc.name.c_str());
                    break;
                case SpellEffectType::FORTIFY_ATTR: {
                    // Restore attribute boost on expiry
                    std::string attr = effIt->affectedAttribute;
                    if (attr.empty()) attr = "Strength";
                    auto attrIt = npc.status.attributes.find(attr);
                    if (attrIt != npc.status.attributes.end()) {
                        attrIt->second -= effIt->magnitude;
                        if (attrIt->second < 0.0f) attrIt->second = 0.0f;
                    }
                    LOGI("NPC %s fortify %s wore off (magnitude=%.0f)",
                         npc.name.c_str(), attr.c_str(), effIt->magnitude);
                    break;
                }
                case SpellEffectType::SUMMON:
                    // Remove summoned creature on expiry
                    if (effIt->summonedNpcId != 0) {
                        removeNPC(effIt->summonedNpcId);
                        LOGI("Summoned NPC %u dismissed", effIt->summonedNpcId);
                    }
                    LOGI("NPC %s summon effect wore off", npc.name.c_str());
                    break;
                case SpellEffectType::INVISIBILITY:
                    LOGI("NPC %s invisibility wore off", npc.name.c_str());
                    break;
                default:
                    break;
            }
            effIt = effects.erase(effIt);
        } else {
            ++effIt;
        }
    }

    if (effects.empty()) {
        m_statusEffects.erase(it);
    }
}

bool NpcManager::hasStatusEffect(const NPC& npc, SpellEffectType type) const {
    auto it = m_statusEffects.find(npc.npcId);
    if (it == m_statusEffects.end()) return false;

    for (const auto& effect : it->second) {
        if (effect.type == type && effect.remaining > 0.0f) {
            return true;
        }
    }
    return false;
}

bool NpcManager::generateNpcFace(uint32_t npcId, uint32_t formID) {
    if (!m_faceGen) {
        LOGI("FaceGenMorpher not available for NPC face generation");
        return false;
    }

    auto npcIt = npcs.find(npcId);
    if (npcIt == npcs.end()) {
        LOGI("NPC %u not found for face generation", npcId);
        return false;
    }

    NPC& npc = *npcIt->second;

    // Build FaceShape from NPC race and gender
    facegen::FaceShape shape = m_faceGen->buildShapeFromRace(npc.race, npc.isFemale);

    // Apply any stored FaceGen record if available
    auto faceIt = m_faceGenRecords.find(formID);
    if (faceIt != m_faceGenRecords.end()) {
        m_faceGen->loadFaceGenData(formID, faceIt->second);
    }

    // Generate morphed mesh
    bool meshOk = m_faceGen->generateMorphedMesh(npcId, shape);
    if (!meshOk) {
        LOGI("Failed to generate face mesh for NPC %u (form %u)", npcId, formID);
        return false;
    }

    // Generate blended texture
    facegen::FaceTexture tex;
    tex.skinTexturePath = npc.texturePath.empty() ? "textures/face/default.dds" : npc.texturePath;
    tex.ageWeight = npc.age / 100.0f;
    tex.makeupWeight = 0.0f;
    tex.detailWeight = 0.5f;

    bool texOk = m_faceGen->generateBlendedTexture(npcId, tex);
    if (!texOk) {
        LOGI("Failed to generate face texture for NPC %u", npcId);
    }

    LOGI("Generated face for NPC %u form %u (%s)", npcId, formID, npc.name.c_str());
    return meshOk;
}

// ============================================================
// Phase 46: Physics Integration
// ============================================================

void NpcManager::createPhysicsCharacter(uint32_t npcId, float height, float radius) {
    auto npc = getNPC(npcId);
    if (!npc) {
        LOGE("createPhysicsCharacter: NPC %u not found", npcId);
        return;
    }

    // Remove existing physics character if any
    removePhysicsCharacter(npcId);

    auto& physics = oblivion::PhysicsManager::getInstance();
    auto* character = physics.createCharacter(npc->position, height, radius);
    if (character) {
        physicsCharacters[npcId] = character;
        LOGI("Physics character created for NPC %u (%s) at (%.2f, %.2f, %.2f)",
             npcId, npc->name.c_str(), npc->position.x, npc->position.y, npc->position.z);
    } else {
        LOGE("Failed to create physics character for NPC %u", npcId);
    }
}

void NpcManager::removePhysicsCharacter(uint32_t npcId) {
    auto it = physicsCharacters.find(npcId);
    if (it != physicsCharacters.end()) {
        auto& physics = oblivion::PhysicsManager::getInstance();
        physics.destroyCharacter(it->second);
        physicsCharacters.erase(it);
        LOGD("Physics character removed for NPC %u", npcId);
    }
}

void NpcManager::updatePhysics(float deltaTime) {
    auto& physics = oblivion::PhysicsManager::getInstance();

    for (auto& pair : physicsCharacters) {
        uint32_t npcId = pair.first;
        JPH::CharacterVirtual* character = pair.second;

        auto npc = getNPC(npcId);
        if (!npc || !character) continue;

        // Update physics character with zero input (gravity only)
        // NPC movement is handled by AI scheduler, physics provides collision
        glm::vec3 input(0.0f, 0.0f, 0.0f);
        physics.updateCharacter(character, deltaTime, input);

        // Sync physics position back to NPC
        npc->position = physics.getCharacterPosition(character);
    }
}

JPH::CharacterVirtual* NpcManager::getPhysicsCharacter(uint32_t npcId) const {
    auto it = physicsCharacters.find(npcId);
    if (it != physicsCharacters.end()) {
        return it->second;
    }
    return nullptr;
}
