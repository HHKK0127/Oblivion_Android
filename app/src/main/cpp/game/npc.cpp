#include "npc.h"
#include "navmesh_manager.h"
#include <android/log.h>
#include <cmath>
#include <algorithm>
#include <cctype>
#include "../util/msvc_lcg.h"

#define LOG_TAG "NPC"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// CharacterStatus Implementation
CharacterStatus::CharacterStatus()
    : currentHealth(100.0f), maxHealth(100.0f),
      currentMana(50.0f), maxMana(50.0f),
      stamina(100.0f), maxStamina(100.0f),
      equippedWeaponId(0), weaponDamage(10.0f), armorRating(5.0f) {
}

void CharacterStatus::initialize(float baseHealth, float baseMana, uint32_t level) {
    this->level = level;

    // The caller passes the final maximum values. Every other assignment site
    // (npc_manager.cpp from CREA/RACE records, ui_character_creation.cpp) also
    // assigns directly, so no level scaling is applied here.
    maxHealth = baseHealth;
    currentHealth = maxHealth;

    maxMana = baseMana;
    currentMana = maxMana;

    maxStamina = 100.0f;
    stamina = maxStamina;

    // Initialize default attributes
    attributes["Strength"] = 50.0f + level * 2;
    attributes["Intelligence"] = 50.0f + level * 2;
    attributes["Willpower"] = 50.0f + level * 2;
    attributes["Agility"] = 50.0f + level * 2;
    attributes["Speed"] = 50.0f + level * 2;
    attributes["Endurance"] = 50.0f + level * 2;
    attributes["Personality"] = 50.0f + level * 2;
    attributes["Luck"] = 50.0f + level * 2;

    // Initialize default skills
    skills["Blade"] = 30.0f + level * 3;
    skills["Blunt"] = 30.0f + level * 3;
    skills["Magic"] = 30.0f + level * 3;
    skills["Restoration"] = 30.0f + level * 3;
}

bool CharacterStatus::takeDamage(float amount) {
    if (amount < 0) return false;
    currentHealth -= amount;
    // RE_EXE_REPORT 41.2.4: the HP write clamps anything below 1.0 to
    // exactly 0.0, and the caller treats that landing as death.
    if (currentHealth < 1.0f) currentHealth = 0.0f;
    return currentHealth == 0.0f;
}

void CharacterStatus::heal(float amount) {
    if (amount < 0) return;
    currentHealth += amount;
    if (currentHealth > maxHealth) currentHealth = maxHealth;
}

float CharacterStatus::getAttributeBonus(const std::string& attr) const {
    auto it = attributes.find(attr);
    if (it != attributes.end()) {
        return (it->second - 50.0f) / 10.0f;  // Bonus per 10 points
    }
    return 0.0f;
}

float CharacterStatus::getActorValue(uint32_t avId) const {
    // Real AV read accessor (RE_EXE_REPORT §17.11.7). Android has no delegate /
    // equipped-magic-handle object, so each value maps to a stored field. In the
    // original EXE the result is scaled by a runtime coefficient; here that
    // unaff_EBP coefficient defaults to 1.0 (no runtime scaling on Android).
    const float kCoeff = 1.0f;

    // AV 0-7: attributes.
    static const char* kAttributeNames[] = {
        "Strength", "Intelligence", "Willpower", "Agility",
        "Speed", "Endurance", "Personality", "Luck"
    };
    if (avId <= AV_LUCK) {
        auto it = attributes.find(kAttributeNames[avId]);
        return it != attributes.end() ? it->second : 0.0f;
    }

    switch (avId) {
        case AV_HEALTH: {
            // AV 8 (Health): applies the current/max ratio ("magicka
            // multiplier"), guarded to 1.0 when the max divisor is zero, then
            // scaled by the coefficient. Return = (real + ratio) * kCoeff.
            const float ratio =
                (maxHealth > 0.0f) ? (currentHealth / maxHealth) : 1.0f;
            return (currentHealth + ratio) * kCoeff;
        }
        case AV_MAGICKA:
            return currentMana * kCoeff;
        case AV_STAMINA:
            return stamina * kCoeff;
        default:
            return 0.0f;
    }
}

// NPC Implementation
NPC::NPC(uint32_t id, const std::string& n)
    : npcId(id), name(n), race("Human"), class_("Warrior"),
      position(0.0f, 0.0f, 0.0f), rotation(0.0f, 0.0f, 0.0f),
      moveSpeed(5.0f),
      aiState(AIState::IDLE),
      targetPosition(0.0f, 0.0f, 0.0f),
      wanderRadius(10.0f),
      currentPath(),
      currentPathIndex(0),
      pathReachThreshold(0.5f),
      lastDamageTime(0.0f),
      inCombat(false),
      combatEngagementTime(0.0f),
      hostileToPlayer(false),
      playerAttackTimer(0.0f) {

    // Initialize status
    status.initialize(100.0f, 50.0f, 1);
        lastSpellCastTime = 0.0f;
    }

NPC::~NPC() {
    LOGD("NPC destroyed: ID=%u, Name=%s", npcId, name.c_str());
}

void NPC::update(float deltaTime) {
    // Death knockback slide (RE_EXE_REPORT 41.2.4, vt+0x118/0x120): runs
    // even after death because a corpse gets no other motion (no ragdoll);
    // speed decays linearly with the remaining timer.
    if (knockbackTimer > 0.0f) {
        knockbackTimer -= deltaTime;
        if (knockbackTimer < 0.0f) knockbackTimer = 0.0f;
        float len = glm::length(knockbackDirection);
        if (len > 1e-4f) {
            float speed = KNOCKBACK_SPEED * (knockbackTimer / KNOCKBACK_DURATION);
            position += (knockbackDirection / len) * speed * deltaTime;
        }
    }

    switch (aiState) {
        case AIState::IDLE:
            // Just stand there
            break;

        case AIState::WANDER:
            // Random wandering - move in random direction
            {
                int dx = oblivion::rng::rand_range(0, 2) - 1;  // -1, 0, or 1
                int dz = oblivion::rng::rand_range(0, 2) - 1;
                position.x += dx * moveSpeed * deltaTime;
                position.z += dz * moveSpeed * deltaTime;
            }
            break;

        case AIState::PATROL:
            // Patrol waypoint following using currentPath
            if (!currentPath.empty()) {
                glm::vec3 target = currentPath[currentPathIndex];
                glm::vec3 dir = target - position;
                float distSq = dir.x * dir.x + dir.z * dir.z;
                if (distSq < pathReachThreshold * pathReachThreshold) {
                    currentPathIndex = (currentPathIndex + 1) % currentPath.size();
                } else {
                    float len = std::sqrt(distSq);
                    position.x += (dir.x / len) * moveSpeed * deltaTime;
                    position.z += (dir.z / len) * moveSpeed * deltaTime;
                }
            }
            break;

        case AIState::FOLLOW_PLAYER:
            // Follow NavMesh path if available
            if (!currentPath.empty() && currentPathIndex < static_cast<int>(currentPath.size())) {
                glm::vec3 waypoint = currentPath[currentPathIndex];
                glm::vec3 direction = waypoint - position;
                float distanceSq = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;

                if (distanceSq < pathReachThreshold * pathReachThreshold) {
                    // Reached waypoint, move to next
                    currentPathIndex++;
                    if (currentPathIndex >= static_cast<int>(currentPath.size())) {
                        // Reached end of path
                        currentPath.clear();
                        currentPathIndex = 0;
                        aiState = AIState::IDLE;
                    }
                } else {
                    // Move toward waypoint
                    float distance = std::sqrt(distanceSq);
                    if (distance > 0.0f) {
                        direction.x /= distance;
                        direction.y /= distance;
                        direction.z /= distance;
                    }
                    position.x += direction.x * moveSpeed * deltaTime;
                    position.y += direction.y * moveSpeed * deltaTime;
                    position.z += direction.z * moveSpeed * deltaTime;

                    // Update rotation to face movement direction
                    rotation.y = std::atan2(direction.x, direction.z) * (180.0f / 3.14159265f);
                }
            } else {
                // No path, move directly toward target
                glm::vec3 direction = targetPosition - position;
                float distanceSq = direction.x * direction.x + direction.y * direction.y + direction.z * direction.z;

                if (distanceSq > 0.01f) {
                    float distance = std::sqrt(distanceSq);
                    if (distance > 0.0f) {
                        direction.x /= distance;
                        direction.y /= distance;
                        direction.z /= distance;
                    }
                    position.x += direction.x * moveSpeed * deltaTime;
                    position.y += direction.y * moveSpeed * deltaTime;
                    position.z += direction.z * moveSpeed * deltaTime;
                } else {
                    aiState = AIState::IDLE;
                }
            }
            break;

        case AIState::COMBAT:
            if (combatTarget && !combatTarget->status.isAlive()) {
                exitCombat();
            }
            break;

        default:
            break;
    }

    // Regenerate mana slowly
    if (status.currentMana < status.maxMana) {
        status.currentMana += status.maxMana * 0.1f * deltaTime;
        if (status.currentMana > status.maxMana) {
            status.currentMana = status.maxMana;
        }
    }

    // Update animation state
    updateAnimState(deltaTime);

    // Update model matrix for graphics
    updateModelMatrix();
}

void NPC::takeDamage(float amount, const glm::vec3& hitDirection) {
    bool died = status.takeDamage(amount);
    lastDamageTime = 0.0f;  // Reset damage timer

    if (died) {
        // Central death pipeline so melee, spell, bleed and console-kill
        // paths all reach it (RE_EXE_REPORT 41.2.4, vt+0x2c8 -> FUN_004dc000).
        onDeath(hitDirection);
    }
}

void NPC::onDeath(const glm::vec3& hitDirection) {
    if (deadState) return;  // Death-state gate (vt+0xf8 equivalent)
    deadState = true;
    LOGI("NPC defeated: ID=%u, Name=%s", npcId, name.c_str());

    // Death knockback (RE_EXE_REPORT 41.2.4: vt+0x118 when iVar9==0 /
    // vt+0x120 when iVar9!=0, direction from FUN_00711440). The original
    // only computes it for non-player actors (param_1 != DAT_00b333c4), so
    // the player is excluded; the port has no reflect-damage path yet.
    if (glm::dot(hitDirection, hitDirection) > 0.0f) {
        knockbackDirection = hitDirection;
        knockbackTimer = KNOCKBACK_DURATION;
    }

    triggerDeath();  // AnimState::DEATH
    aiState = AIState::IDLE;
    if (inCombat) {
        exitCombat();
    }
}

void NPC::heal(float amount) {
    // A corpse does not come back by normal healing (reanimation is a
    // separate mechanic); keeping deadState and HP consistent.
    if (deadState) return;
    status.heal(amount);
}

void NPC::resurrect() {
    // RE_EXE_REPORT 68.2: the original clears the death state and restores
    // health without running the death pipeline again, so the knockback
    // slide and the death animation are reset as well.
    deadState = false;
    knockbackTimer = 0.0f;
    knockbackDirection = glm::vec3(0.0f);
    status.currentHealth = status.maxHealth;
    if (animState == AnimState::DEATH) {
        animState = AnimState::IDLE;
    }
    animTimer = 0.0f;
    aiState = AIState::IDLE;
    LOGI("NPC resurrected: ID=%u, Name=%s", npcId, name.c_str());
}

// ============================================================================
// Animation State Management
// ============================================================================
void NPC::triggerHitReaction() {
    if (animState == AnimState::DEATH) return;  // Can't react if dead
    animState = AnimState::HIT_REACTION;
    animTimer = HIT_REACTION_DURATION;
    LOGD("NPC %s hit reaction triggered", name.c_str());
}

void NPC::triggerAttack() {
    if (animState == AnimState::DEATH) return;
    animState = AnimState::ATTACK;
    animTimer = ATTACK_DURATION;
    LOGD("NPC %s attack animation triggered", name.c_str());
}

void NPC::triggerBlock() {
    if (animState == AnimState::DEATH) return;
    animState = AnimState::BLOCK;
    LOGD("NPC %s block animation triggered", name.c_str());
}

void NPC::triggerDeath() {
    animState = AnimState::DEATH;
    animTimer = 0.0f;
    LOGD("NPC %s death animation triggered", name.c_str());
}

void NPC::updateAnimState(float deltaTime) {
    if (animTimer > 0.0f) {
        animTimer -= deltaTime;
        if (animTimer <= 0.0f) {
            animTimer = 0.0f;
            // Return to idle after animation completes
            if (animState == AnimState::HIT_REACTION || animState == AnimState::ATTACK) {
                animState = AnimState::IDLE;
            }
        }
    }
}

float NPC::getAttackPower() const {
    float strengthBonus = status.getAttributeBonus("Strength");
    return status.weaponDamage + strengthBonus * 2.0f;
}

bool NPC::canAttack() const {
    return status.isAlive() && inCombat && combatTarget;
}

void NPC::enterCombat(std::shared_ptr<NPC> opponent) {
    inCombat = true;
    combatTarget = opponent;
    aiState = AIState::COMBAT;
    combatEngagementTime = 0.0f;
    }

    void NPC::exitCombat() {
        inCombat = false;
        combatTarget = nullptr;
        aiState = AIState::IDLE;
    }

    void NPC::setAIState(AIState newState) {
        if (aiState != newState) {
            aiState = newState;
        }
    }

    bool NPC::setAIStateByName(const std::string& name) {
        std::string key;
        key.reserve(name.size());
        for (unsigned char c : name) {
            key.push_back(static_cast<char>(std::tolower(c)));
        }
        if (key == "idle") {
            setAIState(AIState::IDLE);
            return true;
        }
        if (key == "wander") {
            setAIState(AIState::WANDER);
            return true;
        }
        if (key == "patrol") {
            setAIState(AIState::PATROL);
            return true;
        }
        if (key == "follow" || key == "follow_player") {
            setAIState(AIState::FOLLOW_PLAYER);
            return true;
        }
        if (key == "combat") {
            setAIState(AIState::COMBAT);
            return true;
        }
        return false;
    }

void NPC::moveTo(const glm::vec3& target, const oblivion::NavMeshManager* navMesh) {
    targetPosition = target;
    aiState = AIState::FOLLOW_PLAYER;

    // Use NavMesh pathfinding if available
    if (navMesh) {
        std::vector<glm::vec3> path;
        if (navMesh->findPath(position, target, path)) {
            currentPath = path;
            currentPathIndex = 0;
            LOGD("NPC %s: Path found with %zu waypoints", name.c_str(), currentPath.size());
            return;
        }
        LOGD("NPC %s: No NavMesh path found, using direct movement", name.c_str());
    }

    // Fallback: direct movement (no pathfinding)
    currentPath.clear();
    currentPathIndex = 0;
}

void NPC::addQuestToOffer(uint32_t questId) {
    availableQuests.push_back(questId);
}

std::vector<uint32_t> NPC::getOfferedQuests() const {
    return availableQuests;
}

bool NPC::hasCompletedQuest(uint32_t questId) const {
    auto it = std::find(givenQuests.begin(), givenQuests.end(), questId);
    return it != givenQuests.end();
}

uint32_t NPC::selectSpellForCombat() {
    // Check spell cast interval (1.5 seconds)
    if (lastSpellCastTime < 1.5f) {
        return 0;  // Cannot cast spell
    }

    // Select from equipped spells
    if (status.equippedSpells.empty()) {
        return 0;  // No equipped spells
    }

    // When HP is low (< 30%) -> prioritize healing spells
    if (status.currentHealth < status.maxHealth * 0.3f) {
        for (uint32_t spellId : status.equippedSpells) {
            // Check if this is a healing spell by ID range (2001-2099 = healing)
            if (spellId >= 2001 && spellId <= 2099 && status.currentMana >= 40.0f) {
                LOGD("NPC %u selecting Heal spell %u (low HP: %.1f/%.1f)",
                     npcId, spellId, status.currentHealth, status.maxHealth);
                return spellId;
            }
        }
    }

    // When mana is low (< 30%) -> prioritize mana recovery
    if (status.currentMana < status.maxMana * 0.3f) {
        for (uint32_t spellId : status.equippedSpells) {
            // Check if this is a restore mana spell by ID range (2002-2099 = restoration)
            if (spellId >= 2002 && spellId <= 2099 && status.currentMana >= 30.0f) {
                LOGD("NPC %u selecting Restore Mana spell %u (low mana: %.1f/%.1f)",
                     npcId, spellId, status.currentMana, status.maxMana);
                return spellId;
            }
        }
    }

    // Default: select damage spell (when mana is sufficient)
    for (uint32_t spellId : status.equippedSpells) {
        // Check if this is a damage spell by ID range (2000-2099 = offensive)
        if (spellId >= 2000 && spellId <= 2000 && status.currentMana >= 50.0f) {
            LOGD("NPC %u selecting Fireball spell %u (offensive)", npcId, spellId);
            return spellId;
        }
    }

    // Fallback: use any equipped spell if we have enough mana
    for (uint32_t spellId : status.equippedSpells) {
        if (status.currentMana >= 30.0f) {
            LOGD("NPC %u selecting fallback spell %u", npcId, spellId);
            return spellId;
        }
    }

    return 0;  // No castable spells
}

bool NPC::canCastSpell(uint32_t spellId) const {
    // Check if spell ID is included in equipped spells
    auto it = std::find(status.equippedSpells.begin(),
                       status.equippedSpells.end(), spellId);
    return it != status.equippedSpells.end();
}

void NPC::updateModelMatrix() {
    // The project's minimal glm::rotate returns the rotation alone (it ignores
    // its matrix argument), so chain explicit matrices: T * Rx * Ry * Rz.
    // Assigning each rotate() result directly dropped the translation, which
    // drew every NPC at the world origin once the bind-pose render pass landed
    // (#300).
    const glm::mat4 translate = glm::translate(glm::mat4(), position);
    const glm::mat4 pitch =
        glm::rotate(glm::mat4(), glm::radians(rotation.x), glm::vec3(1.0f, 0.0f, 0.0f));
    const glm::mat4 yaw =
        glm::rotate(glm::mat4(), glm::radians(rotation.y), glm::vec3(0.0f, 1.0f, 0.0f));
    const glm::mat4 roll =
        glm::rotate(glm::mat4(), glm::radians(rotation.z), glm::vec3(0.0f, 0.0f, 1.0f));
    modelMatrix = translate * pitch * yaw * roll;
}
