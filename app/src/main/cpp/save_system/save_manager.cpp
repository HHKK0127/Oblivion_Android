#include "save_manager.h"
#include "../game/player_controller.h"
#include "../game/inventory_manager.h"
#include "../game/spell_manager.h"
#include "../game/quest_manager.h"
#include "../world/world_manager.h"
#include "../game/container.h"
#include "../script/script_manager.h"
#include "../script/script_opcodes.h"
#include <fstream>
#include <algorithm>
#include <sstream>
#include <cstring>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <filesystem>
#include <unordered_set>
#include <android/log.h>

namespace fs = std::filesystem;

// ============================================================================
// Initialization
// ============================================================================

bool SaveManager::initialize() {
    std::string baseDir = getBaseDir();
    if (!slotManager_.initialize(baseDir)) {
        LOGE("Failed to initialize SaveSlotManager");
        return false;
    }

    // Initialize auto-save with callback
    autoSave_.initialize([this](uint32_t slotIndex) -> bool {
        return saveGame(slotIndex, "Auto-Save");
    });

    LOGI("SaveManager initialized (binary format v%u)", save_format::CURRENT_VERSION);
    return true;
}

std::string SaveManager::getBaseDir() const {
#ifdef __ANDROID__
    return "/data/data/com.example.oblivion/files/saves/";
#else
    // Host/desktop builds have no Android app sandbox and no writable "/data",
    // so the hardcoded path above would make SaveSlotManager::initialize() fail.
    // Allow an explicit override, otherwise keep saves in the working directory.
    const char* overrideDir = std::getenv("OBLIVION_SAVE_DIR");
    if (overrideDir != nullptr && overrideDir[0] != '\0') {
        return std::string(overrideDir);
    }
    return "./host_saves/";
#endif
}

// ============================================================================
// Binary Save/Load (Phase 41)
// ============================================================================

bool SaveManager::saveGame(uint32_t slotIndex, const std::string& slotName) {
    try {
        BinaryWriter writer;

        // Serialize PlayerController
        writer.writeUint32(0x504C5952);  // "PLYR" marker
        if (playerController_) {
            auto player = playerController_->getPlayer();
            if (player) {
                writer.writeVec3(player->position);
                writer.writeVec3(player->rotation);
                writer.writeVec3(player->velocity);
                writer.writeFloat(player->health);
                writer.writeFloat(player->maxHealth);
                writer.writeFloat(player->magicka);     // v2+
                writer.writeFloat(player->maxMagicka);  // v2+
                writer.writeFloat(player->stamina);
                writer.writeFloat(player->maxStamina);
                writer.writeUint32(player->playerLevel);
                writer.writeFloat(player->experience);
                writer.writeFloat(player->experiencePerLevelUp);
                writer.writeInt32(player->currentCellX);
                writer.writeInt32(player->currentCellY);
                writer.writeUint8(static_cast<uint8_t>(player->movementState));

                // Skills
                writer.writeInt32(player->skills.Blade);
                writer.writeInt32(player->skills.Blunt);
                writer.writeInt32(player->skills.Block);
                writer.writeInt32(player->skills.Restoration);
                writer.writeInt32(player->skills.Destruction);
                writer.writeInt32(player->skills.Alteration);
                writer.writeInt32(player->skills.Conjuration);
                writer.writeInt32(player->skills.Illusion);
                writer.writeInt32(player->skills.Mysticism);
                writer.writeInt32(player->skills.Marksman);
                writer.writeInt32(player->skills.Athletics);
                writer.writeInt32(player->skills.Acrobatics);

                // Attributes
                writer.writeInt32(player->attributes.Strength);
                writer.writeInt32(player->attributes.Intelligence);
                writer.writeInt32(player->attributes.Willpower);
                writer.writeInt32(player->attributes.Agility);
                writer.writeInt32(player->attributes.Speed);
                writer.writeInt32(player->attributes.Endurance);
                writer.writeInt32(player->attributes.Personality);
                writer.writeInt32(player->attributes.Luck);

                // Physics state
                writer.writeBool(player->isOnGround);
                writer.writeFloat(player->speed);
                writer.writeFloat(player->sprintSpeed);

                // Quick-slot spell IDs
                for (int i = 0; i < Player::QUICK_SLOT_COUNT; ++i) {
                    uint32_t spellId = 0;
                    if (player->quickSlotSpells[i]) {
                        spellId = player->quickSlotSpells[i]->spellId;
                    }
                    writer.writeUint32(spellId);
                }

                // Player controller state
                writer.writeBool(playerController_->isInCombatStance());
                writer.writeUint8(static_cast<uint8_t>(playerController_->getAnimState()));

                LOGD("Serialized player: pos=(%.1f,%.1f,%.1f) lvl=%u hp=%.0f",
                     player->position.x, player->position.y, player->position.z,
                     player->playerLevel, player->health);
            }
        }

        // Serialize InventoryManager
        writer.writeUint32(0x494E5654);  // "INVT" marker
        {
            // Always write section body so the byte layout matches loadGame(),
            // which reads every section unconditionally.
            static const std::vector<InventorySlot> emptySlots;
            auto inv = inventoryManager_ ? inventoryManager_->getPlayerInventory() : nullptr;
            const auto& slots = inv ? inv->getAllSlots() : emptySlots;
            writer.writeUint32(static_cast<uint32_t>(slots.size()));
            for (const auto& slot : slots) {
                writer.writeUint32(slot.item.itemId);
                writer.writeUint32(slot.quantity);
                writer.writeString(slot.item.name);
                writer.writeUint8(static_cast<uint8_t>(slot.item.type));
                writer.writeFloat(slot.item.weight);
                writer.writeUint32(slot.item.value);
                writer.writeUint32(slot.slotIndex);
            }
            writer.writeFloat(inv ? inv->getTotalWeight() : 0.0f);
            LOGD("Serialized %zu inventory slots", slots.size());
        }

        // Serialize SpellManager
        writer.writeUint32(0x53504C4C);  // "SPLL" marker
        {
            // Always write section body so the byte layout matches loadGame(),
            // which reads every section unconditionally.
            auto player = playerController_ ? playerController_->getPlayer() : nullptr;
            std::vector<std::shared_ptr<Spell>> playerSpells;
            if (spellManager_ && player) {
                playerSpells = spellManager_->getNpcSpells(1);  // Player ID = 1
            }
            writer.writeUint32(static_cast<uint32_t>(playerSpells.size()));
            for (const auto& spell : playerSpells) {
                writer.writeUint32(spell->spellId);
                writer.writeString(spell->name);
                writer.writeUint8(static_cast<uint8_t>(spell->school));
                writer.writeFloat(spell->manaCost);
                writer.writeFloat(spell->baseDamage);
                writer.writeUint32(spell->targetType);
                // Effects
                writer.writeUint32(static_cast<uint32_t>(spell->effects.size()));
                for (const auto& effect : spell->effects) {
                    writer.writeUint8(static_cast<uint8_t>(effect.type));
                    writer.writeFloat(effect.magnitude);
                    writer.writeFloat(effect.duration);
                    writer.writeString(effect.affectedAttribute);
                }
            }
            LOGD("Serialized %zu player spells", playerSpells.size());
        }

        // Serialize QuestManager
        writer.writeUint32(0x51535453);  // "QSTS" marker
        {
            // Always write section body so the byte layout matches loadGame(),
            // which reads every section unconditionally.
            std::vector<std::shared_ptr<Quest>> activeQuests;
            std::vector<std::shared_ptr<Quest>> completedQuests;
            if (questManager_) {
                activeQuests = questManager_->getActiveQuests();
                completedQuests = questManager_->getCompletedQuests();
            }

            writer.writeUint32(static_cast<uint32_t>(activeQuests.size()));
            for (const auto& quest : activeQuests) {
                writer.writeUint32(quest->questId);
                writer.writeUint32(quest->giverNpcId);
                writer.writeString(quest->title);
                writer.writeString(quest->description);
                writer.writeUint8(static_cast<uint8_t>(quest->state));
                writer.writeUint32(quest->timeAccepted);

                // Objectives
                writer.writeUint32(static_cast<uint32_t>(quest->objectives.size()));
                for (const auto& obj : quest->objectives) {
                    writer.writeUint32(obj.objectiveId);
                    writer.writeString(obj.description);
                    writer.writeUint8(static_cast<uint8_t>(obj.state));
                    writer.writeUint32(obj.currentProgress);
                    writer.writeUint32(obj.targetProgress);
                }

                // Reward
                writer.writeUint32(quest->reward.goldAmount);
                writer.writeFloat(quest->reward.experiencePoints);
                save_util::writeStringVector(writer, quest->reward.itemRewards);
            }

            writer.writeUint32(static_cast<uint32_t>(completedQuests.size()));
            for (const auto& quest : completedQuests) {
                writer.writeUint32(quest->questId);
                writer.writeUint32(quest->giverNpcId);
                writer.writeString(quest->title);
                writer.writeUint8(static_cast<uint8_t>(quest->state));
                writer.writeUint32(quest->timeCompleted);
            }

            LOGD("Serialized %zu active, %zu completed quests",
                 activeQuests.size(), completedQuests.size());
        }

        // Serialize WorldManager
        writer.writeUint32(0x574C4453);  // "WLDS" marker
        {
            // Always write section body so the byte layout matches loadGame(),
            // which reads every section unconditionally.
            WorldState defaultState;
            const WorldState& ws = worldManager_ ? worldManager_->getWorldState() : defaultState;
            writer.writeVec3(ws.playerPosition);
            writer.writeVec3(ws.playerRotation);
            writer.writeFloat(ws.timeOfDay);
            writer.writeFloat(ws.weatherIntensity);
            writer.writeString(ws.currentWeather);
            writer.writeUint32(ws.dayCount);

            // Loaded cells
            static const std::vector<std::shared_ptr<Cell>> emptyCells;
            const auto& activeCells = worldManager_ ? worldManager_->getActiveCells() : emptyCells;
            writer.writeUint32(static_cast<uint32_t>(activeCells.size()));
            for (const auto& cell : activeCells) {
                writer.writeUint32(cell->cellId);
                writer.writeInt32(cell->cellX);
                writer.writeInt32(cell->cellY);
                writer.writeString(cell->cellName);
                writer.writeUint8(static_cast<uint8_t>(cell->cellType));
            }

            LOGD("Serialized world: time=%.1f day=%u cells=%zu",
                 ws.timeOfDay, ws.dayCount, activeCells.size());
        }

        // Serialize ScriptManager
        writer.writeUint32(0x53435250);  // "SCRP" marker
        {
            // Always write section body so the byte layout matches loadGame(),
            // which reads every section unconditionally.
            static const std::unordered_map<uint32_t, oblivion::script::ScriptValue> emptyGlobals;
            const auto& globals = scriptManager_
                ? scriptManager_->getAllGlobalVariables()
                : emptyGlobals;
            writer.writeUint32(static_cast<uint32_t>(globals.size()));
            for (const auto& kv : globals) {
                writer.writeUint32(kv.first);
                writer.writeUint8(static_cast<uint8_t>(kv.second.type));
                writer.writeInt32(kv.second.intVal);
                writer.writeFloat(kv.second.floatVal);
                writer.writeString(kv.second.strVal);
                writer.writeUint32(kv.second.refVal);
            }
            LOGD("Serialized %zu script globals", globals.size());
        }

        // Serialize containers (v4+): persisted inventories keyed by ESM FormID
        writer.writeUint32(0x434E5452);  // "CNTR" marker
        {
            // Always write section body so the byte layout matches loadGame(),
            // which reads every section unconditionally.
            static const std::unordered_map<uint32_t, std::shared_ptr<Container>> emptyContainers;
            const auto& containers = worldManager_
                ? worldManager_->getAllContainers()
                : emptyContainers;

            // Containers read by the last load but never materialised this
            // session only exist in pendingContainers_. Carry them forward so a
            // save/load round trip does not silently drop their contents.
            std::unordered_set<uint32_t> written;
            size_t validCount = 0;
            for (const auto& kv : containers) {
                if (kv.second) ++validCount;
            }
            for (const auto& kv : pendingContainers_) {
                if (containers.find(kv.first) == containers.end()) ++validCount;
            }

            writer.writeUint32(static_cast<uint32_t>(validCount));
            for (const auto& kv : containers) {
                const auto& container = kv.second;
                if (!container) continue;
                written.insert(kv.first);

                writer.writeUint32(kv.first);
                writer.writeBool(container->isLocked());

                const auto& items = container->getItems();
                writer.writeUint32(static_cast<uint32_t>(items.size()));
                for (const auto& invItem : items) {
                    writer.writeUint32(invItem.item.itemId);
                    writer.writeUint32(invItem.quantity);
                    writer.writeString(invItem.item.name);
                    writer.writeUint8(static_cast<uint8_t>(invItem.item.type));
                    writer.writeFloat(invItem.item.weight);
                    writer.writeUint32(invItem.item.value);
                }
            }
            for (const auto& kv : pendingContainers_) {
                if (written.count(kv.first)) continue;
                writer.writeUint32(kv.first);
                writer.writeBool(kv.second.locked);
                writer.writeUint32(static_cast<uint32_t>(kv.second.items.size()));
                for (const auto& invItem : kv.second.items) {
                    writer.writeUint32(invItem.item.itemId);
                    writer.writeUint32(invItem.quantity);
                    writer.writeString(invItem.item.name);
                    writer.writeUint8(static_cast<uint8_t>(invItem.item.type));
                    writer.writeFloat(invItem.item.weight);
                    writer.writeUint32(invItem.item.value);
                }
            }
            LOGD("Serialized %zu containers", validCount);
        }

        // Serialize merchants (v5+): purses and stock keyed by NPC FormID
        writer.writeUint32(0x4D455243);  // "MERC" marker
        {
            // Same contract as CNTR: the body is always written so the byte
            // layout matches loadGame(), which reads it for v5 files only.
            static const std::unordered_map<uint32_t, std::shared_ptr<Merchant>>
                emptyMerchants;
            const auto& merchants = merchantRegistry_ ? *merchantRegistry_
                                                      : emptyMerchants;

            // Merchants are materialised lazily from the NPC record, and those
            // read by the last load but never traded with this session only
            // exist in pendingMerchants_. Carry both forward so a save/load
            // round trip does not reset a purse or restock a shop.
            std::unordered_set<uint32_t> written;
            size_t validCount = 0;
            for (const auto& kv : merchants) {
                if (kv.second) ++validCount;
            }
            for (const auto& kv : pendingMerchants_) {
                auto it = merchants.find(kv.first);
                if (it == merchants.end() || !it->second) ++validCount;
            }

            // Rows with no stock left are dropped: removeItem() erases them, so
            // the saved shape must match the live one.
            const auto writeStock = [&writer](const std::vector<MerchantItem>& items) {
                size_t count = 0;
                for (const auto& item : items) {
                    if (item.quantity > 0) ++count;
                }
                writer.writeUint32(static_cast<uint32_t>(count));
                for (const auto& item : items) {
                    if (item.quantity <= 0) continue;
                    writer.writeString(item.itemId);
                    writer.writeString(item.itemName);
                    writer.writeFloat(item.buyPrice);
                    writer.writeFloat(item.sellPrice);
                    writer.writeInt32(item.quantity);
                    writer.writeUint8(static_cast<uint8_t>(item.category));
                    writer.writeString(item.description);
                    writer.writeFloat(item.weight);
                    writer.writeInt32(item.baseValue);
                }
            };

            writer.writeUint32(static_cast<uint32_t>(validCount));
            for (const auto& kv : merchants) {
                if (!kv.second) continue;
                written.insert(kv.first);
                writer.writeUint32(kv.first);
                writer.writeFloat(kv.second->getGold());
                writeStock(kv.second->getInventory());
            }
            for (const auto& kv : pendingMerchants_) {
                if (written.count(kv.first)) continue;
                writer.writeUint32(kv.first);
                writer.writeFloat(kv.second.shopGold);
                writeStock(kv.second.items);
            }
            LOGD("Serialized %zu merchants", validCount);
        }

        // Write to file
        std::string name = slotName.empty() ? ("Slot " + std::to_string(slotIndex)) : slotName;
        bool success = writeToFile(slotIndex, name, writer.getBuffer());

        if (success) {
            LOGI("Game saved to slot %u (%zu bytes payload)", slotIndex, writer.getSize());
        }

        return success;
    } catch (const std::exception& e) {
        LOGE("Save error: %s", e.what());
        return false;
    }
}

bool SaveManager::loadGame(uint32_t slotIndex) {
    try {
        std::vector<uint8_t> payload;
        if (!readFromFile(slotIndex, payload)) {
            LOGE("Failed to read save file for slot %u", slotIndex);
            return false;
        }

        BinaryReader reader(payload.data(), payload.size());

        // Drop container contents buffered by a previous load so a stale entry
        // cannot be applied to a container in this session.
        pendingContainers_.clear();
        // Same for merchant purses and stock.
        pendingMerchants_.clear();

        // Quick-slot spell IDs and the old->new spell ID remap are captured while
        // the PLYR/SPLL sections are read and applied once every spell exists.
        uint32_t savedQuickSlots[Player::QUICK_SLOT_COUNT] = {0};
        std::unordered_map<uint32_t, uint32_t> spellIdRemap;

        // Deserialize PlayerController
        uint32_t plyrMarker = reader.readUint32();
        if (plyrMarker != 0x504C5952) {
            LOGE("Save file corrupted: expected PLYR marker, got 0x%08X at pos %zu", plyrMarker, reader.getPosition() - 4);
            return false;
        }
        if (playerController_) {
            auto player = playerController_->getPlayer();
            if (player) {
                player->position = reader.readVec3();
                player->rotation = reader.readVec3();
                player->velocity = reader.readVec3();
                player->health = reader.readFloat();
                player->maxHealth = reader.readFloat();
                if (loadedFormatVersion_ >= 2) {
                    player->magicka = reader.readFloat();
                    player->maxMagicka = reader.readFloat();
                }
                player->stamina = reader.readFloat();
                player->maxStamina = reader.readFloat();
                player->playerLevel = reader.readUint32();
                player->experience = reader.readFloat();
                player->experiencePerLevelUp = reader.readFloat();
                player->currentCellX = reader.readInt32();
                player->currentCellY = reader.readInt32();
                player->movementState = static_cast<MovementState>(reader.readUint8());

                // Skills
                player->skills.Blade = reader.readInt32();
                player->skills.Blunt = reader.readInt32();
                player->skills.Block = reader.readInt32();
                player->skills.Restoration = reader.readInt32();
                player->skills.Destruction = reader.readInt32();
                player->skills.Alteration = reader.readInt32();
                player->skills.Conjuration = reader.readInt32();
                player->skills.Illusion = reader.readInt32();
                player->skills.Mysticism = reader.readInt32();
                player->skills.Marksman = reader.readInt32();
                player->skills.Athletics = reader.readInt32();
                player->skills.Acrobatics = reader.readInt32();

                // Attributes
                player->attributes.Strength = reader.readInt32();
                player->attributes.Intelligence = reader.readInt32();
                player->attributes.Willpower = reader.readInt32();
                player->attributes.Agility = reader.readInt32();
                player->attributes.Speed = reader.readInt32();
                player->attributes.Endurance = reader.readInt32();
                player->attributes.Personality = reader.readInt32();
                player->attributes.Luck = reader.readInt32();

                // #197: maxHealth is derived from Endurance, not stored
                // authoritatively. Re-derive it now that every attribute is read
                // (a pre-#197 save can carry a stale maxHealth, e.g. 80 for
                // Endurance 6). refill=false keeps the saved health and only
                // clamps it down, so a load never heals the player.
                player->recomputeMaxHealth(false);

                // Physics state
                player->isOnGround = reader.readBool();
                player->speed = reader.readFloat();
                player->sprintSpeed = reader.readFloat();

                // Quick-slot spell IDs (restored after spells are loaded)
                for (int i = 0; i < Player::QUICK_SLOT_COUNT; ++i) {
                    savedQuickSlots[i] = reader.readUint32();
                }

                // Player controller state
                bool combatStance = reader.readBool();
                uint8_t animState = reader.readUint8();
                (void)combatStance;  // Applied via controller methods
                (void)animState;

                // Update physics character position if available
                playerController_->setPosition(player->position);

                LOGD("Loaded player: pos=(%.1f,%.1f,%.1f) lvl=%u hp=%.0f",
                     player->position.x, player->position.y, player->position.z,
                     player->playerLevel, player->health);
            }
        }

        // Deserialize InventoryManager
        uint32_t invtMarker = reader.readUint32();
        if (invtMarker != 0x494E5654) {
            LOGE("Save file corrupted: expected INVT marker, got 0x%08X at pos %zu", invtMarker, reader.getPosition() - 4);
            return false;
        }
        if (inventoryManager_) {
            auto inv = inventoryManager_->getPlayerInventory();
            if (inv) {
                inv->clear();
            }
        }
        {
            // Always read section data to maintain reader position
            uint32_t slotCount = reader.readUint32();
            for (uint32_t i = 0; i < slotCount; ++i) {
                Item item;
                item.itemId = reader.readUint32();
                uint32_t qty = reader.readUint32();
                item.name = reader.readString();
                item.type = static_cast<ItemType>(reader.readUint8());
                item.weight = reader.readFloat();
                item.value = reader.readUint32();
                uint32_t slotIdx = reader.readUint32();
                (void)slotIdx;

                if (inventoryManager_ && qty > 0 && item.itemId > 0) {
                    auto inv = inventoryManager_->getPlayerInventory();
                    if (inv) {
                        inv->addItem(item, qty);
                    }
                }
            }
            float totalWeight = reader.readFloat();
            (void)totalWeight;

            LOGD("Loaded %u inventory slots", slotCount);
        }

        // Deserialize SpellManager
        uint32_t spllMarker = reader.readUint32();
        if (spllMarker != 0x53504C4C) {
            LOGE("Save file corrupted: expected SPLL marker, got 0x%08X at pos %zu", spllMarker, reader.getPosition() - 4);
            return false;
        }
        {
            // Always read section data to maintain reader position
            uint32_t spellCount = reader.readUint32();
            for (uint32_t i = 0; i < spellCount; ++i) {
                uint32_t spellId = reader.readUint32();
                std::string name = reader.readString();
                MagicSchool school = static_cast<MagicSchool>(reader.readUint8());
                float manaCost = reader.readFloat();
                float baseDamage = reader.readFloat();
                uint32_t targetType = reader.readUint32();
                (void)targetType;

                uint32_t newId = 0;
                if (spellManager_) {
                    newId = spellManager_->createSpell(name, name, school, manaCost, baseDamage);
                    spellIdRemap[spellId] = newId;
                }

                // Effects
                uint32_t effectCount = reader.readUint32();
                for (uint32_t j = 0; j < effectCount; ++j) {
                    SpellEffectType type = static_cast<SpellEffectType>(reader.readUint8());
                    float magnitude = reader.readFloat();
                    float duration = reader.readFloat();
                    std::string attr = reader.readString();
                    if (spellManager_) {
                        SpellEffect effect(type, magnitude, duration);
                        effect.affectedAttribute = attr;
                        spellManager_->addEffectToSpell(newId, effect);
                    }
                }

                // Teach to player
                if (spellManager_) {
                    spellManager_->teachSpellToNpc(1, newId);
                }
            }
            LOGD("Loaded %u spells", spellCount);

            // Reapply quick-slot assignments now that every spell has been recreated
            if (playerController_ && spellManager_) {
                auto player = playerController_->getPlayer();
                if (player) {
                    for (int i = 0; i < Player::QUICK_SLOT_COUNT; ++i) {
                        if (savedQuickSlots[i] == 0) {
                            player->quickSlotSpells[i].reset();
                            continue;
                        }
                        auto it = spellIdRemap.find(savedQuickSlots[i]);
                        if (it != spellIdRemap.end()) {
                            player->quickSlotSpells[i] = spellManager_->getSpell(it->second);
                        }
                    }
                    LOGD("Restored quick slots from save");
                }
            }
        }

        // Deserialize QuestManager
        uint32_t qstsMarker = reader.readUint32();
        if (qstsMarker != 0x51535453) {
            LOGE("Save file corrupted: expected QSTS marker, got 0x%08X at pos %zu", qstsMarker, reader.getPosition() - 4);
            return false;
        }
        {
            // Always read section data to maintain reader position
            uint32_t activeCount = reader.readUint32();
            for (uint32_t i = 0; i < activeCount; ++i) {
                uint32_t questId = reader.readUint32();
                uint32_t giverNpcId = reader.readUint32();
                std::string title = reader.readString();
                std::string description = reader.readString();
                QuestState state = static_cast<QuestState>(reader.readUint8());
                uint32_t timeAccepted = reader.readUint32();

                uint32_t newQuestId = 0;
                if (questManager_) {
                    newQuestId = questManager_->createQuest(giverNpcId, title, description);
                }
                (void)questId;

                // Objectives
                uint32_t objCount = reader.readUint32();
                for (uint32_t j = 0; j < objCount; ++j) {
                    uint32_t objId = reader.readUint32();
                    std::string objDesc = reader.readString();
                    QuestObjectiveState objState = static_cast<QuestObjectiveState>(reader.readUint8());
                    uint32_t progress = reader.readUint32();
                    uint32_t target = reader.readUint32();
                    (void)objId;

                    if (questManager_) {
                        questManager_->addObjective(newQuestId, objDesc, target);
                        if (progress > 0) {
                            auto quest = questManager_->getQuest(newQuestId);
                            if (quest && !quest->objectives.empty()) {
                                quest->objectives.back().currentProgress = progress;
                                quest->objectives.back().state = objState;
                            }
                        }
                    }
                }

                // Reward
                QuestReward reward;
                reward.goldAmount = reader.readUint32();
                reward.experiencePoints = reader.readFloat();
                save_util::readStringVector(reader, reward.itemRewards);
                if (questManager_) {
                    questManager_->setQuestReward(newQuestId, reward);
                }

                // Accept quest if it was active
                if (questManager_ && (state == QuestState::ACCEPTED || state == QuestState::IN_PROGRESS)) {
                    questManager_->acceptQuest(newQuestId);
                }

                (void)timeAccepted;
            }

            uint32_t completedCount = reader.readUint32();
            for (uint32_t i = 0; i < completedCount; ++i) {
                uint32_t questId = reader.readUint32();
                uint32_t giverNpcId = reader.readUint32();
                std::string title = reader.readString();
                QuestState state = static_cast<QuestState>(reader.readUint8());
                uint32_t timeCompleted = reader.readUint32();
                (void)questId;
                (void)state;

                // Recreate the completed quest so the journal keeps its history
                if (questManager_) {
                    uint32_t newQuestId = questManager_->createQuest(giverNpcId, title, "");
                    if (newQuestId != 0) {
                        questManager_->completeQuest(newQuestId);
                        auto quest = questManager_->getQuest(newQuestId);
                        if (quest) {
                            quest->timeCompleted = timeCompleted;
                        }
                    }
                }
            }

            LOGD("Loaded %u active, %u completed quests", activeCount, completedCount);
        }

        // Deserialize WorldManager
        uint32_t wldsMarker = reader.readUint32();
        if (wldsMarker != 0x574C4453) {
            LOGE("Save file corrupted: expected WLDS marker, got 0x%08X at pos %zu", wldsMarker, reader.getPosition() - 4);
            return false;
        }
        {
            // Always read section data to maintain reader position
            WorldState ws;
            ws.playerPosition = reader.readVec3();
            ws.playerRotation = reader.readVec3();
            ws.timeOfDay = reader.readFloat();
            ws.weatherIntensity = reader.readFloat();
            ws.currentWeather = reader.readString();
            ws.dayCount = reader.readUint32();
            if (worldManager_) {
                worldManager_->setWorldState(ws);
            }

            // Loaded cells
            uint32_t cellCount = reader.readUint32();
            for (uint32_t i = 0; i < cellCount; ++i) {
                uint32_t cellId = reader.readUint32();
                int32_t cellX = reader.readInt32();
                int32_t cellY = reader.readInt32();
                std::string cellName = reader.readString();
                CellType cellType = static_cast<CellType>(reader.readUint8());
                (void)cellId; (void)cellName; (void)cellType;

                if (worldManager_) {
                    worldManager_->loadCell(cellX, cellY);
                }
            }

            LOGD("Loaded world: time=%.1f day=%u cells=%u", ws.timeOfDay, ws.dayCount, cellCount);
        }

        // Deserialize ScriptManager
        uint32_t scrpMarker = reader.readUint32();
        if (scrpMarker != 0x53435250) {
            LOGE("Save file corrupted: expected SCRP marker, got 0x%08X at pos %zu", scrpMarker, reader.getPosition() - 4);
            return false;
        }
        {
            // Always read section data to maintain reader position
            uint32_t globalCount = reader.readUint32();
            for (uint32_t i = 0; i < globalCount; ++i) {
                uint32_t formID = reader.readUint32();
                oblivion::script::ScriptValue value;
                value.type = static_cast<oblivion::script::ScriptValue::Type>(reader.readUint8());
                value.intVal = reader.readInt32();
                value.floatVal = reader.readFloat();
                value.strVal = reader.readString();
                value.refVal = reader.readUint32();
                if (scriptManager_) {
                    scriptManager_->setGlobalVariable(formID, value);
                }
            }
            LOGD("Loaded %u script globals", globalCount);
        }

        // Deserialize containers (v4+ only; older saves end after SCRP)
        if (loadedFormatVersion_ >= 4) {
            uint32_t cntrMarker = reader.readUint32();
            if (cntrMarker != 0x434E5452) {
                LOGE("Save file corrupted: expected CNTR marker, got 0x%08X at pos %zu", cntrMarker, reader.getPosition() - 4);
                return false;
            }
            uint32_t containerCount = reader.readUint32();
            for (uint32_t i = 0; i < containerCount; ++i) {
                uint32_t formID = reader.readUint32();
                bool locked = reader.readBool();
                uint32_t itemCount = reader.readUint32();

                // Containers are created lazily on first interaction, so the
                // registry is usually still empty here. Buffer the contents and
                // let applyPendingContainerState() deliver them when the
                // container is finally materialised.
                PendingContainerState state;
                state.locked = locked;
                state.items.reserve(itemCount);

                for (uint32_t j = 0; j < itemCount; ++j) {
                    InventoryItem invItem;
                    invItem.item.itemId = reader.readUint32();
                    invItem.quantity = reader.readUint32();
                    invItem.item.name = reader.readString();
                    invItem.item.type = static_cast<ItemType>(reader.readUint8());
                    invItem.item.weight = reader.readFloat();
                    invItem.item.value = reader.readUint32();
                    if (invItem.quantity > 0 && invItem.item.itemId > 0) {
                        state.items.push_back(std::move(invItem));
                    }
                }

                pendingContainers_[formID] = std::move(state);

                // A container may already exist (e.g. an explicit re-load after
                // the player opened it this session); apply immediately then.
                if (worldManager_) {
                    auto existing = worldManager_->getContainerByFormID(formID);
                    if (existing) applyPendingContainerState(existing);
                }
            }
            LOGD("Loaded %u containers (%zu buffered)", containerCount,
                 pendingContainers_.size());
        }

        // Deserialize merchants (v5+ only; older saves end after CNTR)
        if (loadedFormatVersion_ >= 5) {
            uint32_t mercMarker = reader.readUint32();
            if (mercMarker != 0x4D455243) {
                LOGE("Save file corrupted: expected MERC marker, got 0x%08X at pos %zu", mercMarker, reader.getPosition() - 4);
                return false;
            }
            uint32_t merchantCount = reader.readUint32();
            for (uint32_t i = 0; i < merchantCount; ++i) {
                uint32_t npcFormID = reader.readUint32();
                float shopGold = reader.readFloat();
                uint32_t itemCount = reader.readUint32();

                // Merchants are materialised the first time the player opens
                // their shop, so the registry is usually empty here. Buffer the
                // purse and stock and let applyPendingMerchantState() deliver
                // them when the merchant is finally created.
                PendingMerchantState state;
                state.shopGold = shopGold;
                state.items.reserve(itemCount);

                for (uint32_t j = 0; j < itemCount; ++j) {
                    MerchantItem item("", "", 0.0f, 0.0f, 0, ItemType::MISC);
                    item.itemId = reader.readString();
                    item.itemName = reader.readString();
                    item.buyPrice = reader.readFloat();
                    item.sellPrice = reader.readFloat();
                    item.quantity = reader.readInt32();
                    item.category = static_cast<ItemType>(reader.readUint8());
                    item.description = reader.readString();
                    item.weight = reader.readFloat();
                    item.baseValue = reader.readInt32();
                    if (item.quantity > 0) state.items.push_back(std::move(item));
                }

                pendingMerchants_[npcFormID] = std::move(state);

                // A merchant may already exist (e.g. an explicit re-load after
                // the player traded this session); apply immediately then.
                if (merchantRegistry_) {
                    auto existing = merchantRegistry_->find(npcFormID);
                    if (existing != merchantRegistry_->end() && existing->second) {
                        applyPendingMerchantState(existing->second);
                    }
                }
            }
            LOGD("Loaded %u merchants (%zu buffered)", merchantCount,
                 pendingMerchants_.size());
        }

        LOGI("Game loaded from slot %u", slotIndex);
        return true;
    } catch (const std::exception& e) {
        LOGE("Load error: %s", e.what());
        return false;
    }
}

bool SaveManager::applyPendingContainerState(const std::shared_ptr<Container>& container) {
    if (!container) return false;

    auto it = pendingContainers_.find(container->getFormID());
    if (it == pendingContainers_.end()) return false;

    container->setLocked(it->second.locked);
    container->clearItems();
    for (const auto& invItem : it->second.items) {
        container->addItem(invItem);
    }

    LOGD("Applied saved contents to container 0x%08X (%zu items)",
         container->getFormID(), container->getItemCount());

    pendingContainers_.erase(it);
    return true;
}

bool SaveManager::applyPendingMerchantState(const std::shared_ptr<Merchant>& merchant) {
    if (!merchant) return false;

    auto it = pendingMerchants_.find(merchant->getNpcId());
    if (it == pendingMerchants_.end()) return false;

    merchant->setGold(it->second.shopGold);
    // The merchant starts from plugin stock, so replace rather than merge:
    // otherwise sold rows would come back and the stock would inflate on
    // every load.
    merchant->clearStock();
    for (const auto& item : it->second.items) {
        merchant->addItem(item);
    }

    LOGD("Applied saved purse and stock to merchant 0x%08X (%zu items)",
         merchant->getNpcId(), merchant->getInventory().size());

    pendingMerchants_.erase(it);
    return true;
}

// ============================================================================
// File I/O with header
// ============================================================================

bool SaveManager::writeToFile(uint32_t slotIndex, const std::string& slotName,
                               const std::vector<uint8_t>& payload) {
    save_format::SaveHeader header = {};  // Zero-initialize to avoid uninitialized padding
    header.formatVersion = save_format::CURRENT_VERSION;
    header.gameVersion = 0x000700;  // v0.7.0
    header.timestamp = static_cast<uint64_t>(
        std::chrono::system_clock::now().time_since_epoch().count());
    header.payloadSize = static_cast<uint32_t>(payload.size());
    header.slotIndex = slotIndex;
    header.checksum = save_format::computeCRC32(payload.data(), payload.size());

    // v3 header fields shown in the save list (RE_EXE_REPORT §27)
    header.playTimeSeconds = playTimeSeconds_;
    if (playerController_) {
        if (auto player = playerController_->getPlayer()) {
            header.playerLevel = player->playerLevel;
        }
    }

    size_t copyLen = std::min(slotName.size(), sizeof(header.slotName) - 1);
    std::memcpy(header.slotName, slotName.c_str(), copyLen);
    header.slotName[copyLen] = '\0';  // Ensure null termination

    std::string path = slotManager_.getSlotPath(slotIndex);
    std::ofstream file(path, std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        LOGE("Failed to open save file: %s", path.c_str());
        return false;
    }

    file.write(reinterpret_cast<const char*>(&header), sizeof(header));
    file.write(reinterpret_cast<const char*>(payload.data()), payload.size());
    file.flush();  // Ensure data is written before close (crash safety)
    file.close();

    return true;
}

bool SaveManager::readFromFile(uint32_t slotIndex, std::vector<uint8_t>& payload) {
    std::string path = slotManager_.getSlotPath(slotIndex);
    if (!fs::exists(path)) {
        LOGE("Save file not found: %s", path.c_str());
        return false;
    }

    std::ifstream file(path, std::ios::binary);
    if (!file.is_open()) {
        LOGE("Failed to open save file: %s", path.c_str());
        return false;
    }

    save_format::SaveHeader header;
    if (!save_format::readSaveHeader(file, header)) {
        LOGE("Failed to read save header for slot %u", slotIndex);
        return false;
    }

    auto validation = save_format::validateHeader(header);
    if (validation != save_format::ValidationResult::OK) {
        LOGE("Save file validation failed: %d", static_cast<int>(validation));
        return false;
    }

    loadedFormatVersion_ = header.formatVersion;
    // Resume the accumulated play time from the file being loaded
    playTimeSeconds_ = header.playTimeSeconds;

    payload.resize(header.payloadSize);
    file.read(reinterpret_cast<char*>(payload.data()), header.payloadSize);

    // Verify checksum
    uint32_t computedChecksum = save_format::computeCRC32(payload.data(), payload.size());
    if (computedChecksum != header.checksum) {
        LOGE("Checksum mismatch: computed=0x%08X expected=0x%08X",
             computedChecksum, header.checksum);
        return false;
    }

    file.close();
    return true;
}

// ============================================================================
// Quick Save/Load
// ============================================================================

bool SaveManager::quickSave() {
    return saveGame(SaveSlotManager::QUICK_SAVE_SLOT, "Quick Save");
}

bool SaveManager::quickLoad() {
    if (!hasSave(SaveSlotManager::QUICK_SAVE_SLOT)) {
        LOGW("No quick save found");
        return false;
    }
    return loadGame(SaveSlotManager::QUICK_SAVE_SLOT);
}

// ============================================================================
// Auto-save update
// ============================================================================

void SaveManager::update(float deltaTime) {
    // Accumulate play time for the save-list readout. Clamp the step so a stall
    // or a resumed app does not inflate the total.
    if (deltaTime > 0.0f) {
        playTimeAccumulator_ += std::min(deltaTime, 1.0f);
        const uint32_t whole = static_cast<uint32_t>(playTimeAccumulator_);
        if (whole > 0) {
            playTimeAccumulator_ -= static_cast<float>(whole);
            playTimeSeconds_ += whole;
        }
    }
}

// ============================================================================
// Slot management
// ============================================================================

bool SaveManager::deleteSave(uint32_t slotIndex) {
    return slotManager_.deleteSlot(slotIndex);
}

std::vector<SaveSlotInfo> SaveManager::getSaveSlots() const {
    return slotManager_.getAllSlots();
}

bool SaveManager::hasSave(uint32_t slotIndex) const {
    return slotManager_.isSlotUsed(slotIndex);
}

// ============================================================================
// Game state capture/restore (for legacy compatibility)
// ============================================================================

bool SaveManager::captureGameState(GameState& state) {
    state.saveTimestamp = static_cast<uint64_t>(
        std::chrono::system_clock::now().time_since_epoch().count());
    state.version = "0.7.0";

    if (playerController_) {
        auto player = playerController_->getPlayer();
        if (player) {
            state.playerPosition = player->position;
            state.playerRotation = player->rotation;
            state.playerLevel = player->playerLevel;
            state.playerExperience = player->experience;
            state.playerStatus.currentHealth = player->health;
            state.playerStatus.maxHealth = player->maxHealth;
            state.playerStatus.currentMana = player->magicka;
            state.playerStatus.maxMana = player->maxMagicka;
            state.playerStatus.stamina = player->stamina;
            state.playerStatus.maxStamina = player->maxStamina;
            state.playerStatus.level = player->playerLevel;
        }
    }

    if (worldManager_) {
        const auto& ws = worldManager_->getWorldState();
        state.timeOfDay = ws.timeOfDay;
        state.dayCount = ws.dayCount;
    }

    return true;
}

bool SaveManager::restoreGameState(const GameState& state) {
    if (playerController_) {
        auto player = playerController_->getPlayer();
        if (player) {
            player->position = state.playerPosition;
            player->rotation = state.playerRotation;
            player->playerLevel = state.playerLevel;
            player->experience = state.playerExperience;
            player->health = state.playerStatus.currentHealth;
            player->maxHealth = state.playerStatus.maxHealth;
            player->magicka = state.playerStatus.currentMana;
            player->maxMagicka = state.playerStatus.maxMana;
            player->stamina = state.playerStatus.stamina;
            player->maxStamina = state.playerStatus.maxStamina;
            // #197: re-derive maxHealth from the player's Endurance (attributes
            // are not part of GameState). refill=false clamps only.
            player->recomputeMaxHealth(false);
            playerController_->setPosition(state.playerPosition);
        }
    }

    if (worldManager_) {
        WorldState ws;
        ws.playerPosition = state.playerPosition;
        ws.playerRotation = state.playerRotation;
        ws.timeOfDay = state.timeOfDay;
        ws.dayCount = state.dayCount;
        worldManager_->setWorldState(ws);
    }

    return true;
}

// ============================================================================
// Legacy JSON save/load (backward compatibility)
// ============================================================================

std::string SaveManager::getSavePathLegacy(const std::string& slotName) const {
    return getBaseDir() + slotName + ".json";
}

bool SaveManager::saveGameLegacy(const std::string& slotName, const GameState& state) {
    try {
        std::string json = serializeGameState(state);
        std::string filePath = getSavePathLegacy(slotName);

        std::ofstream file(filePath, std::ios::out);
        if (!file.is_open()) {
            LOGE("Failed to open save file: %s", filePath.c_str());
            return false;
        }

        file << json;
        file.close();

        LOGI("Game saved (legacy): %s", slotName.c_str());
        return true;
    } catch (const std::exception& e) {
        LOGE("Save error: %s", e.what());
        return false;
    }
}

bool SaveManager::loadGameLegacy(const std::string& slotName, GameState& outState) {
    try {
        std::string filePath = getSavePathLegacy(slotName);

        if (!fs::exists(filePath)) {
            LOGE("Save file not found: %s", filePath.c_str());
            return false;
        }

        std::ifstream file(filePath, std::ios::in);
        if (!file.is_open()) {
            LOGE("Failed to open save file: %s", filePath.c_str());
            return false;
        }

        std::stringstream buffer;
        buffer << file.rdbuf();
        file.close();

        std::string json = buffer.str();
        bool success = deserializeGameState(json, outState);

        if (success) {
            LOGI("Game loaded (legacy): %s", slotName.c_str());
        } else {
            LOGE("Failed to deserialize game state");
        }

        return success;
    } catch (const std::exception& e) {
        LOGE("Load error: %s", e.what());
        return false;
    }
}

std::string SaveManager::serializeGameState(const GameState& state) const {
    // JSON string escape helper
    auto escapeJson = [](const std::string& s) -> std::string {
        std::string out;
        out.reserve(s.size());
        for (char c : s) {
            switch (c) {
                case '"':  out += "\\\""; break;
                case '\\': out += "\\\\"; break;
                case '\b': out += "\\b"; break;
                case '\f': out += "\\f"; break;
                case '\n': out += "\\n"; break;
                case '\r': out += "\\r"; break;
                case '\t': out += "\\t"; break;
                default:   out += c; break;
            }
        }
        return out;
    };

    std::stringstream ss;
    ss << "{\n";
    ss << "  \"version\": \"" << escapeJson(state.version) << "\",\n";
    ss << "  \"saveName\": \"" << escapeJson(state.saveName) << "\",\n";
    ss << "  \"timestamp\": " << state.saveTimestamp << ",\n";
    ss << "  \"playerPos\": [" << state.playerPosition.x << ", "
       << state.playerPosition.y << ", " << state.playerPosition.z << "],\n";
    ss << "  \"playerRot\": [" << state.playerRotation.x << ", "
       << state.playerRotation.y << ", " << state.playerRotation.z << "],\n";
    ss << "  \"playerHealth\": " << state.playerStatus.currentHealth << ",\n";
    ss << "  \"playerMana\": " << state.playerStatus.currentMana << ",\n";
    ss << "  \"playerMaxMana\": " << state.playerStatus.maxMana << ",\n";
    ss << "  \"playerStamina\": " << state.playerStatus.stamina << ",\n";
    ss << "  \"playerLevel\": " << state.playerLevel << ",\n";
    ss << "  \"timeOfDay\": " << state.timeOfDay << ",\n";
    ss << "  \"dayCount\": " << state.dayCount << ",\n";

    // NPC states
    ss << "  \"npcStates\": [\n";
    {
        bool first = true;
        for (const auto& pair : state.npcStates) {
            if (!first) ss << ",\n";
            first = false;
            const auto& pos = pair.second.first;
            const auto& status = pair.second.second;
            ss << "    {\"npcId\": " << pair.first
               << ", \"pos\": [" << pos.x << ", " << pos.y << ", " << pos.z << "]"
               << ", \"health\": " << status.currentHealth
               << ", \"mana\": " << status.currentMana
               << ", \"stamina\": " << status.stamina
               << ", \"level\": " << status.level << "}";
        }
    }
    ss << "\n  ],\n";

    // Quest states
    ss << "  \"questStates\": [\n";
    {
        bool first = true;
        for (const auto& pair : state.questStates) {
            if (!first) ss << ",\n";
            first = false;
            ss << "    {\"questId\": " << pair.first
               << ", \"state\": " << pair.second << "}";
        }
    }
    ss << "\n  ]\n";
    ss << "}\n";
    return ss.str();
}

bool SaveManager::deserializeGameState(const std::string& json, GameState& outState) {
    try {
        outState.saveName = "Loaded Save";
        outState.saveTimestamp = std::time(nullptr);

        // Extract position from JSON
        size_t pos = json.find("playerPos");
        if (pos != std::string::npos) {
            size_t arr_start = json.find("[", pos);
            size_t arr_end = json.find("]", arr_start);
            if (arr_start != std::string::npos && arr_end != std::string::npos) {
                std::string arr_str = json.substr(arr_start + 1, arr_end - arr_start - 1);
                std::stringstream ss(arr_str);
                std::string token;
                int coord_idx = 0;
                while (std::getline(ss, token, ',') && coord_idx < 3) {
                    size_t start = token.find_first_not_of(" \t\n\r");
                    size_t end = token.find_last_not_of(" \t\n\r");
                    if (start != std::string::npos) {
                        token = token.substr(start, end - start + 1);
                    }
                    float val = std::stof(token);
                    switch (coord_idx) {
                        case 0: outState.playerPosition.x = val; break;
                        case 1: outState.playerPosition.y = val; break;
                        case 2: outState.playerPosition.z = val; break;
                    }
                    coord_idx++;
                }
            }
        }

        // Extract health
        pos = json.find("playerHealth");
        if (pos != std::string::npos) {
            size_t val_start = json.find(":", pos) + 1;
            size_t val_end = json.find(",", val_start);
            outState.playerStatus.currentHealth = std::stof(json.substr(val_start, val_end - val_start));
        }

        // Extract mana
        pos = json.find("playerMana");
        if (pos != std::string::npos) {
            size_t val_start = json.find(":", pos) + 1;
            size_t val_end = json.find(",", val_start);
            if (val_end == std::string::npos) val_end = json.find("}", val_start);
            outState.playerStatus.currentMana = std::stof(json.substr(val_start, val_end - val_start));
        }

        // Extract max mana
        pos = json.find("playerMaxMana");
        if (pos != std::string::npos) {
            size_t val_start = json.find(":", pos) + 1;
            size_t val_end = json.find(",", val_start);
            if (val_end == std::string::npos) val_end = json.find("}", val_start);
            outState.playerStatus.maxMana = std::stof(json.substr(val_start, val_end - val_start));
        }

        // Extract stamina
        pos = json.find("playerStamina");
        if (pos != std::string::npos) {
            size_t val_start = json.find(":", pos) + 1;
            size_t val_end = json.find(",", val_start);
            if (val_end == std::string::npos) val_end = json.find("}", val_start);
            outState.playerStatus.stamina = std::stof(json.substr(val_start, val_end - val_start));
        }

        // Extract NPC states
        pos = json.find("\"npcStates\"");
        if (pos != std::string::npos) {
            size_t arr_start = json.find("[", pos);
            size_t arr_end = json.find("]", arr_start);
            if (arr_start != std::string::npos && arr_end != std::string::npos) {
                std::string arr_str = json.substr(arr_start + 1, arr_end - arr_start - 1);
                size_t search_pos = 0;
                while (search_pos < arr_str.size()) {
                    size_t npc_start = arr_str.find("{", search_pos);
                    if (npc_start == std::string::npos) break;
                    size_t npc_end = arr_str.find("}", npc_start);
                    if (npc_end == std::string::npos) break;
                    std::string npc_str = arr_str.substr(npc_start, npc_end - npc_start + 1);

                    size_t id_pos = npc_str.find("\"npcId\"");
                    if (id_pos != std::string::npos) {
                        size_t id_val_start = npc_str.find(":", id_pos) + 1;
                        size_t id_val_end = npc_str.find(",", id_val_start);
                        uint32_t npcId = static_cast<uint32_t>(std::stoul(
                            npc_str.substr(id_val_start, id_val_end - id_val_start)));

                        glm::vec3 pos_vec(0.0f, 0.0f, 0.0f);
                        size_t pos_arr = npc_str.find("\"pos\"");
                        if (pos_arr != std::string::npos) {
                            size_t p_start = npc_str.find("[", pos_arr);
                            size_t p_end = npc_str.find("]", p_start);
                            if (p_start != std::string::npos && p_end != std::string::npos) {
                                std::string p_str = npc_str.substr(p_start + 1, p_end - p_start - 1);
                                std::stringstream pss(p_str);
                                std::string token;
                                int idx = 0;
                                while (std::getline(pss, token, ',') && idx < 3) {
                                    size_t s = token.find_first_not_of(" \t\n\r");
                                    size_t e = token.find_last_not_of(" \t\n\r");
                                    if (s != std::string::npos) token = token.substr(s, e - s + 1);
                                    float v = std::stof(token);
                                    if (idx == 0) pos_vec.x = v;
                                    else if (idx == 1) pos_vec.y = v;
                                    else if (idx == 2) pos_vec.z = v;
                                    idx++;
                                }
                            }
                        }

                        CharacterStatus status;
                        auto parseFloat = [&](const std::string& key, float& out) {
                            size_t kp = npc_str.find(key);
                            if (kp != std::string::npos) {
                                size_t vs = npc_str.find(":", kp) + 1;
                                size_t ve = npc_str.find(",", vs);
                                if (ve == std::string::npos) ve = npc_str.find("}", vs);
                                out = std::stof(npc_str.substr(vs, ve - vs));
                            }
                        };
                        auto parseUint = [&](const std::string& key, uint32_t& out) {
                            size_t kp = npc_str.find(key);
                            if (kp != std::string::npos) {
                                size_t vs = npc_str.find(":", kp) + 1;
                                size_t ve = npc_str.find(",", vs);
                                if (ve == std::string::npos) ve = npc_str.find("}", vs);
                                out = static_cast<uint32_t>(std::stoul(npc_str.substr(vs, ve - vs)));
                            }
                        };
                        parseFloat("\"health\"", status.currentHealth);
                        parseFloat("\"mana\"", status.currentMana);
                        parseFloat("\"stamina\"", status.stamina);
                        parseUint("\"level\"", status.level);

                        outState.npcStates[npcId] = std::make_pair(pos_vec, status);
                    }
                    search_pos = npc_end + 1;
                }
            }
        }

        // Extract quest states
        pos = json.find("\"questStates\"");
        if (pos != std::string::npos) {
            size_t arr_start = json.find("[", pos);
            size_t arr_end = json.find("]", arr_start);
            if (arr_start != std::string::npos && arr_end != std::string::npos) {
                std::string arr_str = json.substr(arr_start + 1, arr_end - arr_start - 1);
                size_t search_pos = 0;
                while (search_pos < arr_str.size()) {
                    size_t q_start = arr_str.find("{", search_pos);
                    if (q_start == std::string::npos) break;
                    size_t q_end = arr_str.find("}", q_start);
                    if (q_end == std::string::npos) break;
                    std::string q_str = arr_str.substr(q_start, q_end - q_start + 1);

                    size_t id_pos = q_str.find("\"questId\"");
                    size_t st_pos = q_str.find("\"state\"");
                    if (id_pos != std::string::npos && st_pos != std::string::npos) {
                        size_t id_vs = q_str.find(":", id_pos) + 1;
                        size_t id_ve = q_str.find(",", id_vs);
                        uint32_t questId = static_cast<uint32_t>(std::stoul(q_str.substr(id_vs, id_ve - id_vs)));

                        size_t st_vs = q_str.find(":", st_pos) + 1;
                        size_t st_ve = q_str.find(",", st_vs);
                        if (st_ve == std::string::npos) st_ve = q_str.find("}", st_vs);
                        int state = std::stoi(q_str.substr(st_vs, st_ve - st_vs));

                        outState.questStates[questId] = state;
                    }
                    search_pos = q_end + 1;
                }
            }
        }

        return true;
    } catch (const std::exception& e) {
        LOGE("Deserialization failed: %s", e.what());
        return false;
    }
}
