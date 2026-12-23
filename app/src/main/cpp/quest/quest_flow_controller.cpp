#include "quest_flow_controller.h"
#include "../assets/esm_reader.h"
#include "../game/player_controller.h"
#include "../game/inventory_manager.h"
#include "../game/npc_manager.h"
#include "../world/world_manager.h"
#include "../script/script_manager.h"
#include "../engine/sky_weather_system.h"
#include <cstring>
#include <cstdio>
#include <cmath>
#include <unordered_set>

// ============================================================================
// QuestFlowController
// ============================================================================

QuestFlowController::QuestFlowController() {
    // v1022 runtime wiring: stage manager owns 0x529AC0/0x52ADF0 results and
    // reports running/completed flags and CNAM journal blocks to the flow.
    stageManager_.setRuntimeChangeCallback(
        [this](uint32_t id, bool running, bool completed) {
            onQuestRuntimeChanged(id, running, completed);
        });
    stageManager_.setJournalBlockCallback(
        [this](uint32_t id, int32_t stage, uint16_t ordinal, bool completion) {
            onJournalBlock(id, stage, ordinal, completion);
        });
    stageManager_.setJournalDateProvider(
        [this]() { return currentJournalDate(); });
    LOGD("QuestFlowController created");
}

QuestFlowController::~QuestFlowController() {
    cleanup();
    LOGD("QuestFlowController destroyed");
}

bool QuestFlowController::initialize(QuestManager* questMgr,
                                       weave::EventBus* eventBus,
                                       oblivion::script::ScriptManager* scriptMgr,
                                       Player* player,
                                       PlayerController* playerCtrl,
                                       InventoryManager* invMgr,
                                       NpcManager* npcMgr,
                                       WorldManager* worldMgr,
                                       engine::SkyWeatherSystem* skyWeather) {
    if (!questMgr) {
        LOGE("Cannot initialize QuestFlowController with null QuestManager");
        return false;
    }

    questManager_ = questMgr;
    eventBus_ = eventBus;
    scriptManager_ = scriptMgr;
    player_ = player;
    playerController_ = playerCtrl;
    inventoryManager_ = invMgr;
    npcManager_ = npcMgr;
    worldManager_ = worldMgr;
    skyWeatherSystem_ = skyWeather;

    // Initialize sub-systems
    if (!stageManager_.initialize(questMgr, scriptMgr, npcMgr, worldMgr, invMgr)) {
        LOGE("Failed to initialize QuestStageManager");
        return false;
    }

    if (!objectiveTracker_.initialize(questMgr, eventBus, nullptr, worldMgr, npcMgr)) {
        LOGE("Failed to initialize QuestObjectiveTracker");
        return false;
    }

    if (!rewardManager_.initialize(player, invMgr)) {
        LOGE("Failed to initialize QuestRewardManager");
        return false;
    }

    // Set up callbacks
    stageManager_.setStageTransitionCallback(
        [this](const StageTransition& t) { onStageTransition(t); });

    objectiveTracker_.setObjectiveCompletionCallback(
        [this](uint32_t qid, uint32_t oid, bool s) { onObjectiveCompleted(qid, oid, s); });

    rewardManager_.setRewardGrantedCallback(
        [this](uint32_t qid, const QuestRewardPackage& r) { onRewardsGranted(qid, r); });

    // Subscribe to EventBus quest events
    if (eventBus_) {
        eventBus_->subscribe("QUEST_TRIGGER", [this](const weave::Event& event) {
            // Parse quest FormID from payload
            if (!event.payload.empty()) {
                uint32_t questFormID = 0;
                try {
                    questFormID = std::stoul(event.payload, nullptr, 16);
                } catch (...) {
                    return;
                }
                activateQuest(questFormID);
            }
        });
    }

    // Quests may have been registered before ScriptManager was available
    // (ESM load vs deferred controller initialization ordering).
    for (auto& [formID, entry] : quests_) {
        (void)formID;
        tryStartQuestScript(entry);
    }

    LOGI("QuestFlowController initialized");
    return true;
}

void QuestFlowController::cleanup() {
    stageManager_.cleanup();
    objectiveTracker_.cleanup();
    rewardManager_.cleanup();

    quests_.clear();
    playerJournal_.clear();
    selectedQuestFormID_ = 0;
    questManager_ = nullptr;
    eventBus_ = nullptr;
    scriptManager_ = nullptr;
    player_ = nullptr;
    playerController_ = nullptr;
    inventoryManager_ = nullptr;
    npcManager_ = nullptr;
    worldManager_ = nullptr;

    LOGD("QuestFlowController cleaned up");
}

void QuestFlowController::update(float deltaTime) {
    // Update sub-systems. v1022 §5: the original has no automatic per-frame
    // stage advance; stages resolve only through SetStage (0x529AC0).
    stageManager_.update(deltaTime);
    objectiveTracker_.update(deltaTime);
}

// ============================================================================
// Quest Registration
// ============================================================================

void QuestFlowController::registerQuest(const QuestRecord& record) {
    // Renderer builds minimal QuestRecords (id/name/flags/priority) from
    // QuestData; pull the decoded QUST stages/objectives/targets/conditions
    // from QuestData::questRecord so progression and stage scripts see them.
    QuestRecord effective = record;
    const bool bare = effective.stages.empty() && effective.objectives.empty() &&
                      effective.targets.empty() && effective.conditions.empty();
    if (bare) {
        if (const oblivion::ESMManager* esm = oblivion::activeESMManager()) {
            for (const auto& q : esm->getAllQuests()) {
                if (q.formID != effective.formID) continue;
                QuestRecord full = q.questRecord;
                if (!effective.fullName.empty()) full.fullName = effective.fullName;
                if (!effective.editorID.empty()) full.editorID = effective.editorID;
                if (effective.questFlags != 0 || full.questFlags == 0) {
                    full.questFlags = effective.questFlags;
                }
                if (effective.priority != 0) full.priority = effective.priority;
                effective = std::move(full);
                break;
            }
        }
    }

    QuestFlowEntry entry;
    entry.questFormID = effective.formID;
    entry.record = effective;
    entry.state = QuestFlowState::REGISTERED;
    entry.currentStage = 0;

    quests_[effective.formID] = entry;

    // Register with sub-systems
    stageManager_.registerQuest(effective);
    objectiveTracker_.registerQuestObjectives(effective);
    tryStartQuestScript(quests_[effective.formID]);

    // Create default rewards if none specified
    if (!rewardManager_.hasRewards(effective.formID)) {
            auto rewards = createDefaultRewards(effective);
            rewardManager_.registerReward(effective.formID, rewards);
        }

    LOGD("Registered quest 0x%08X: stages=%zu conditions=%zu objectives=%zu",
         effective.formID, effective.stages.size(), effective.conditions.size(),
         effective.objectives.size());
    }

void QuestFlowController::registerQuests(const std::vector<QuestRecord>& records) {
    for (const auto& record : records) {
        registerQuest(record);
    }
    LOGI("Registered %u quest flows", static_cast<uint32_t>(records.size()));
}

// ============================================================================
// Quest Lifecycle
// ============================================================================

std::string QuestFlowController::getQuestName(uint32_t questFormID) const {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return std::string();

    const std::string& rawName = it->second.record.fullName;
    if (localizationManager_) {
        return localizationManager_->getQuestText(questFormID, rawName);
    }
    return rawName;
}

bool QuestFlowController::activateQuest(uint32_t questFormID) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) {
        LOGW("Quest 0x%08X not registered", questFormID);
        return false;
    }

    auto& entry = it->second;
    if (entry.state != QuestFlowState::REGISTERED &&
        entry.state != QuestFlowState::INACTIVE) {
        LOGW("Quest 0x%08X cannot be activated from state %d",
             questFormID, static_cast<int>(entry.state));
        return false;
    }

    // Activate in QuestManager; remember the allocated sequential ID so
    // complete/fail/stop do not address it by FormID (v1022 §5).
    if (questManager_) {
        auto existingQuest = questManager_->getQuest(questFormID);
        if (!existingQuest) {
            entry.questManagerId = questManager_->createQuest(
                0, getQuestName(questFormID), entry.record.description);
            questManager_->acceptQuest(entry.questManagerId);
        } else {
            entry.questManagerId = questFormID;
            questManager_->acceptQuest(questFormID);
        }
    }

    // 0x502D30 -> 0x529820(quest, 1): sets running bit0 only. StartQuest
    // does not set an initial stage (v1022 §2.1).
    stageManager_.setQuestRunning(questFormID, true);
    if (it->second.state != QuestFlowState::ACTIVE) {
        changeState(questFormID, QuestFlowState::ACTIVE);
    }

    // Get current game time from SkyWeatherSystem
    entry.activationTime = skyWeatherSystem_ ? skyWeatherSystem_->getGameTime() : 0.0f;

    // Activate initial objectives
    for (const auto& obj : entry.record.objectives) {
        objectiveTracker_.activateObjective(questFormID, obj.objectiveIndex);
    }
    tryStartQuestScript(entry);

    LOGI("Quest activated: FormID=0x%08X, Name=%s",
         questFormID, entry.record.fullName.c_str());
    return true;
}

bool QuestFlowController::completeQuest(uint32_t questFormID) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return false;

    // CompleteQuest 0x502DD0 -> 0x529840(quest, 1): sets completed bit1 only.
    if (!stageManager_.isQuestCompleted(questFormID)) {
        stageManager_.setQuestCompleted(questFormID, true);
    } else if (it->second.state != QuestFlowState::COMPLETED) {
        changeState(questFormID, QuestFlowState::COMPLETED);
    }
    return true;
}

bool QuestFlowController::failQuest(uint32_t questFormID) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return false;

    auto& entry = it->second;
    if (entry.state != QuestFlowState::ACTIVE) {
        LOGW("Quest 0x%08X not active, cannot fail", questFormID);
        return false;
    }

    // Fail in QuestManager
    if (questManager_) {
        questManager_->failQuest(entry.questManagerId ? entry.questManagerId : questFormID);
    }

    changeState(questFormID, QuestFlowState::FAILED);

    LOGI("Quest failed: FormID=0x%08X, Name=%s",
         questFormID, entry.record.fullName.c_str());
    return true;
}

bool QuestFlowController::stopQuest(uint32_t questFormID) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) {
        LOGW("Quest 0x%08X not registered", questFormID);
        return false;
    }

    auto& entry = it->second;
    if (entry.state != QuestFlowState::ACTIVE &&
        entry.state != QuestFlowState::COMPLETED) {
        LOGW("Quest 0x%08X not active, cannot stop", questFormID);
        return false;
    }

    // Stop in QuestManager
    if (questManager_) {
        questManager_->stopQuest(entry.questManagerId ? entry.questManagerId : questFormID);
    }

    // StopQuest 0x502D80 -> 0x529820(quest, 0): clears running bit0.
    stageManager_.setQuestRunning(questFormID, false);
    if (it->second.state == QuestFlowState::ACTIVE) {
        changeState(questFormID, QuestFlowState::REGISTERED);
    }

    LOGI("Quest stopped: FormID=0x%08X, Name=%s",
         questFormID, entry.record.fullName.c_str());
    return true;
}

// ============================================================================
// Stage Management
// ============================================================================

bool QuestFlowController::advanceStage(uint32_t questFormID, int32_t newStage) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return false;

    if (it->second.state != QuestFlowState::ACTIVE) return false;

    return stageManager_.advanceStage(questFormID, newStage);
}

bool QuestFlowController::setStage(uint32_t questFormID, int32_t stage) {
    return stageManager_.setStage(questFormID, stage);
}

int32_t QuestFlowController::getCurrentStage(uint32_t questFormID) const {
    return stageManager_.getCurrentStage(questFormID);
}

// ============================================================================
// Objective Management
// ============================================================================

bool QuestFlowController::activateObjective(uint32_t questFormID, uint32_t objectiveIndex) {
    return objectiveTracker_.activateObjective(questFormID, objectiveIndex);
}

bool QuestFlowController::completeObjective(uint32_t questFormID, uint32_t objectiveIndex) {
    return objectiveTracker_.completeObjective(questFormID, objectiveIndex);
}

// ============================================================================
// Reward Management
// ============================================================================

bool QuestFlowController::grantRewards(uint32_t questFormID) {
    return rewardManager_.grantRewards(questFormID);
}

// ============================================================================
// Query
// ============================================================================

const QuestFlowEntry* QuestFlowController::getQuestFlow(uint32_t questFormID) const {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return nullptr;
    return &it->second;
}

QuestFlowState QuestFlowController::getQuestState(uint32_t questFormID) const {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return QuestFlowState::INACTIVE;
    return it->second.state;
}

std::vector<uint32_t> QuestFlowController::getActiveQuests() const {
    std::vector<uint32_t> result;
    for (const auto& [formID, entry] : quests_) {
        if (entry.state == QuestFlowState::ACTIVE) {
            result.push_back(formID);
        }
    }
    return result;
}

std::vector<uint32_t> QuestFlowController::getCompletedQuests() const {
    std::vector<uint32_t> result;
    for (const auto& [formID, entry] : quests_) {
        if (entry.state == QuestFlowState::COMPLETED) {
            result.push_back(formID);
        }
    }
    return result;
}

std::vector<uint32_t> QuestFlowController::getFailedQuests() const {
    std::vector<uint32_t> result;
    for (const auto& [formID, entry] : quests_) {
        if (entry.state == QuestFlowState::FAILED) {
            result.push_back(formID);
        }
    }
    return result;
}

// ============================================================================
// Internal State Management
// ============================================================================

void QuestFlowController::changeState(uint32_t questFormID, QuestFlowState newState) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return;

    QuestFlowState oldState = it->second.state;
    it->second.state = newState;

    LOGD("Quest 0x%08X: State changed from %d to %d",
         questFormID, static_cast<int>(oldState), static_cast<int>(newState));

    // Notify callback
    if (flowCallback_) {
        flowCallback_(questFormID, newState);
    }

    // Emit EventBus event
    if (eventBus_) {
        weave::Event event;
        event.type = "QUEST_STATE_CHANGED";
        event.sender = questFormID;
        event.payload = std::to_string(static_cast<int>(newState));
        eventBus_->emit(event);
    }
}

void QuestFlowController::onStageTransition(const StageTransition& transition) {
    auto it = quests_.find(transition.questFormID);
    if (it == quests_.end()) return;
    it->second.currentStage = transition.toStage;
    LOGI("Quest stage changed: quest=0x%08X from=%d to=%d",
         transition.questFormID, transition.fromStage, transition.toStage);
    // Completion is driven by a QSDT bit0 block passing its CTDA (0x52ADF0),
    // not by reaching a stage index (v1022 §2.4).
}

void QuestFlowController::onObjectiveCompleted(uint32_t questFormID,
                                                 uint32_t objectiveIndex,
                                                 bool success) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return;

    // Check if all required objectives are complete
    if (objectiveTracker_.areAllRequiredObjectivesComplete(questFormID)) {
        it->second.allObjectivesComplete = true;
        LOGI("All objectives complete for quest 0x%08X", questFormID);
    }
}

void QuestFlowController::onRewardsGranted(uint32_t questFormID,
                                             const QuestRewardPackage& rewards) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return;

    it->second.rewardsGranted = true;
    LOGI("Rewards granted for quest 0x%08X", questFormID);
}

void QuestFlowController::checkQuestChain(uint32_t completedQuestFormID) {
    auto it = quests_.find(completedQuestFormID);
    if (it == quests_.end()) return;

    // Check if this quest has a next quest in the chain
    uint32_t nextQuest = it->second.record.nextQuestFormID;
    if (nextQuest != 0) {
        LOGI("Quest 0x%08X chains to quest 0x%08X", completedQuestFormID, nextQuest);
        // Auto-activate the next quest in the chain
        activateQuest(nextQuest);
    }
}

QuestRewardPackage QuestFlowController::createDefaultRewards(const QuestRecord& record) const {
    QuestRewardPackage rewards;
    rewards.questFormID = record.formID;

    // Default rewards based on quest type
    if (record.isMainQuest()) {
        rewards.addExperience(500);
        rewards.addGold(1000);
    } else if (record.isGuildQuest()) {
        rewards.addExperience(250);
        rewards.addGold(500);
    } else if (record.isSideQuest()) {
        rewards.addExperience(100);
        rewards.addGold(200);
    } else {
        rewards.addExperience(50);
        rewards.addGold(100);
    }

    return rewards;
}


// ============================================================================
// v1022 Stage runtime flags, SCRI script start, journal (0x52AF40/0x52A8A0)
// ============================================================================

bool QuestFlowController::isQuestRunning(uint32_t questFormID) const {
    return stageManager_.isQuestRunning(questFormID);
}

bool QuestFlowController::isQuestCompleted(uint32_t questFormID) const {
    return stageManager_.isQuestCompleted(questFormID);
}

void QuestFlowController::setSelectedQuest(uint32_t questFormID) {
    // 0x660450(player, quest): store selected quest when it changes.
    if (selectedQuestFormID_ == questFormID) return;
    selectedQuestFormID_ = questFormID;
    LOGI("Selected quest: 0x%08X", questFormID);
}

void QuestFlowController::tryStartQuestScript(QuestFlowEntry& entry) {
    if (!scriptManager_ || entry.record.scriptFormID == 0) return;
    if (scriptManager_->getScript(entry.record.scriptFormID) == nullptr) {
        return;
    }
    if (scriptManager_->isScriptRunning(entry.record.scriptFormID, entry.questFormID)) {
        return;
    }
    // 0x529860: resolve SCRI to Script* and create its ScriptEventList.
    const int started =
        scriptManager_->startScript(entry.record.scriptFormID, entry.questFormID);
    if (started >= 0) {
        LOGI("Quest script started: quest=0x%08X script=0x%08X",
             entry.questFormID, entry.record.scriptFormID);
    }
}

const std::string* QuestFlowController::getJournalText(uint32_t questFormID,
                                                       uint16_t blockOrdinal) const {
    // 0x52AF40: re-walk the QUST subrecords and find the CNAM after the QSDT
    // whose record-wide ordinal matches block+0x60.
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return nullptr;
    return it->second.record.findJournalText(blockOrdinal);
}

uint32_t QuestFlowController::currentJournalDate() const {
    // 0x47D390 packs two u16 from the game clock: total day and year. The app
    // clock tracks dayCount (SkyWeatherSystem) with the TES clock defaults
    // GameYear=427 (v222 claims) and GameDaysPassed=1.
    uint32_t day = 1;
    if (skyWeatherSystem_) {
        day = skyWeatherSystem_->getDayCount() + 1;
    }
    const uint32_t year = 427;
    return (year << 16) | (day & 0xFFFFu);
}

std::string QuestFlowController::formatJournalDate(uint32_t packedDate) {
    // 0x47D400: "%d%s of %s, 3E%d" using the month name table.
    static const char* kMonths[12] = {
        "Morning Star", "Sun's Dawn", "First Seed", "Rain's Hand",
        "Second Seed", "Mid Year", "Sun's Height", "Last Seed",
        "Hearth Fire", "Frost Fall", "Sun's Dusk", "Evening Star"
    };
    const uint32_t baseYear = (packedDate >> 16) & 0xFFFFu;
    const uint32_t totalDay = packedDate & 0xFFFFu;
    uint32_t year = baseYear;
    uint32_t zeroBasedDay = totalDay > 0 ? totalDay - 1 : 0;
    year += zeroBasedDay / 360;
    const uint32_t dayOfYear = zeroBasedDay % 360;
    const uint32_t month = dayOfYear / 30;
    const uint32_t dayOfMonth = (dayOfYear % 30) + 1;
    const char* suffix = "th";
    if (dayOfMonth % 100 < 11 || dayOfMonth % 100 > 13) {
        switch (dayOfMonth % 10) {
            case 1: suffix = "st"; break;
            case 2: suffix = "nd"; break;
            case 3: suffix = "rd"; break;
            default: suffix = "th"; break;
        }
    }
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%u%s of %s, 3E%u",
                  dayOfMonth, suffix, kMonths[month], year);
    return std::string(buffer);
}

QuestJournalEntry QuestFlowController::buildJournalEntry(
        const JournalBlockRef& ref, QuestJournalUpdateType type) const {
    QuestJournalEntry entry;
    entry.questFormID = ref.questFormID;
    entry.stageIndex = ref.stageIndex;
    entry.blockIndex = ref.blockOrdinal;
    entry.updateType = type;
    auto it = quests_.find(ref.questFormID);
    if (it != quests_.end()) {
        const QuestRecord& record = it->second.record;
        entry.questName = getQuestName(ref.questFormID);
        if (entry.questName.empty()) entry.questName = record.fullName;
        entry.iconPath = record.iconPath;
        if (!record.iconPath.empty()) {
            // 0x5BACB0 / 0x6697A0: "Icons\\" + icon path.
            entry.iconFullPath = "Icons\\" + record.iconPath;
        }
    }
    if (const std::string* body = getJournalText(ref.questFormID, ref.blockOrdinal)) {
        entry.logText = *body;
    }
    uint32_t date = 0;
    if (stageManager_.getBlockJournalDate(ref.questFormID, ref.stageIndex,
                                          ref.blockOrdinal, date)) {
        entry.journalDate = date;
        entry.dateText = formatJournalDate(date);
    }
    entry.completed = stageManager_.isQuestCompleted(ref.questFormID);
    return entry;
}

std::vector<QuestJournalEntry> QuestFlowController::collectJournal(
        uint32_t selectedQuest, bool completedFlag, bool appendMode) const {
    (void)appendMode;  // 0x67B1E0 vs 0x446CB0 container insertion only.
    std::vector<QuestJournalEntry> out;
    std::unordered_set<uint32_t> seenQuests;

    for (const JournalBlockRef& ref : playerJournal_) {
        auto questIt = quests_.find(ref.questFormID);
        if (questIt == quests_.end()) continue;

        if (selectedQuest != 0) {
            // 0x52A8E6: selected quest filter ignores completedFlag.
            if (ref.questFormID != selectedQuest) continue;
        } else {
            // 0x52A8F0: compare completed bit1 with completedFlag and remove
            // duplicate quests from the list.
            const bool completed = stageManager_.isQuestCompleted(ref.questFormID);
            if (completed != completedFlag) continue;
            if (seenQuests.find(ref.questFormID) != seenQuests.end()) continue;
        }

        // 0x52A918: block+0x64 must be dated and 0x52AF40 must return a body.
        uint32_t date = 0;
        if (!stageManager_.getBlockJournalDate(ref.questFormID, ref.stageIndex,
                                               ref.blockOrdinal, date)) {
            continue;
        }
        if (getJournalText(ref.questFormID, ref.blockOrdinal) == nullptr) continue;

        QuestJournalUpdateType type = ref.completion
            ? QuestJournalUpdateType::COMPLETED
            : QuestJournalUpdateType::UPDATE;
        out.push_back(buildJournalEntry(ref, type));
        if (selectedQuest == 0) {
            seenQuests.insert(ref.questFormID);
        }
    }
    return out;
}

void QuestFlowController::onQuestRuntimeChanged(uint32_t questFormID,
                                                bool running, bool completed) {
    auto it = quests_.find(questFormID);
    if (it == quests_.end()) return;

    QuestFlowEntry& entry = it->second;
    // Flag update step (v1022 §2.2 step 2 / §2.3 step 3b): logged before the
    // stage transition/journal steps so the post-selection order is visible.
    LOGI("Quest flag update: quest=0x%08X running=%d completed=%d",
         questFormID, running ? 1 : 0, completed ? 1 : 0);
    entry.currentStage = stageManager_.getCurrentStage(questFormID);

    const bool newlyCompleted =
        completed && entry.state != QuestFlowState::COMPLETED;

    QuestFlowState nextState = entry.state;
    if (completed) {
        nextState = QuestFlowState::COMPLETED;
    } else if (running) {
        nextState = QuestFlowState::ACTIVE;
    } else if (entry.state == QuestFlowState::ACTIVE) {
        nextState = QuestFlowState::REGISTERED;
    }
    if (nextState != entry.state) {
        changeState(questFormID, nextState);
    }

    if (completed && selectedQuestFormID_ == questFormID) {
        // 0x52ADF0 / 0x6697A0 completion clears the selected quest.
        setSelectedQuest(0);
    }

    if (newlyCompleted) {
        entry.completionTime =
            skyWeatherSystem_ ? skyWeatherSystem_->getGameTime() : 0.0f;
        if (!entry.rewardsGranted) {
            rewardManager_.grantRewards(questFormID);
        }
        if (questManager_) {
            const uint32_t qmId = entry.questManagerId ? entry.questManagerId
                                                       : questFormID;
            questManager_->completeQuest(qmId);
        }
        checkQuestChain(questFormID);
        LOGI("Quest completed: FormID=0x%08X, Name=%s",
             questFormID, entry.record.fullName.c_str());
    }
}

void QuestFlowController::onJournalBlock(uint32_t questFormID, int32_t stageIndex,
                                         uint16_t blockOrdinal, bool completion) {
    if (quests_.find(questFormID) == quests_.end()) return;

    // 0x6697A0 step 1: same block is ignored unless quest bit3 allows it;
    // another block of the same quest means this is an update, not a new quest.
    bool sameBlock = false;
    bool otherBlockOfQuest = false;
    for (const JournalBlockRef& ref : playerJournal_) {
        if (ref.questFormID != questFormID) continue;
        if (ref.stageIndex == stageIndex && ref.blockOrdinal == blockOrdinal) {
            sameBlock = true;
        } else {
            otherBlockOfQuest = true;
        }
    }
    if (sameBlock && !stageManager_.canReResolve(questFormID)) {
        return;
    }

    // 0x6697A0 step 2: add block to player+0x5ec journal history.
    JournalBlockRef ref;
    ref.questFormID = questFormID;
    ref.stageIndex = stageIndex;
    ref.blockOrdinal = blockOrdinal;
    ref.completion = completion;
    playerJournal_.push_back(ref);

    // 0x6697A0 step 3: notification type and selected-quest update.
    QuestJournalUpdateType type = QuestJournalUpdateType::UPDATE;
    if (completion) {
        type = QuestJournalUpdateType::COMPLETED;
        // 0x6697A0 completion branch calls 0x660450(player, 0).
        setSelectedQuest(0);
    } else if (!otherBlockOfQuest) {
        type = QuestJournalUpdateType::NEW_QUEST;
        if (selectedQuestFormID_ == 0) {
            setSelectedQuest(questFormID);
        }
    }

    QuestJournalEntry entry = buildJournalEntry(ref, type);
    LOGI("Quest journal update: quest=0x%08X stage=%d block=%u type=%d "
         "date=%s icon=%s body=%s",
         questFormID, stageIndex, blockOrdinal, static_cast<int>(type),
         entry.dateText.c_str(), entry.iconFullPath.c_str(),
         entry.logText.c_str());
    LOGI("CNAM notify: quest=0x%08X stage=%d block=%u text=%s",
         questFormID, stageIndex, blockOrdinal, entry.logText.c_str());
    if (journalUpdateCallback_) {
        journalUpdateCallback_(entry);
    }
}

// ============================================================================
// Save/Load Support
// ============================================================================

bool QuestFlowController::saveQuestStates(std::vector<uint8_t>& outData) const {
    // Simple serialization: questFormID + state + currentStage
    struct QuestStateEntry {
        uint32_t formID;
        uint8_t state;
        int32_t stage;
    };

    size_t count = quests_.size();
    outData.resize(sizeof(uint32_t) + count * sizeof(QuestStateEntry));

    uint8_t* ptr = outData.data();
    std::memcpy(ptr, &count, sizeof(uint32_t));
    ptr += sizeof(uint32_t);

    for (const auto& [formID, entry] : quests_) {
        QuestStateEntry state;
        state.formID = formID;
        state.state = static_cast<uint8_t>(entry.state);
        state.stage = entry.currentStage;
        std::memcpy(ptr, &state, sizeof(QuestStateEntry));
        ptr += sizeof(QuestStateEntry);
    }

    // Also save sub-system states
    auto stageStates = stageManager_.exportStageStates();
    auto objectiveStates = objectiveTracker_.exportObjectiveStates();
    auto grantedQuests = rewardManager_.exportGrantedQuests();

    // Append stage states
    size_t stageCount = stageStates.size();
    size_t stageDataSize = sizeof(uint32_t) + stageCount * (sizeof(uint32_t) + sizeof(int32_t));
    size_t offset = outData.size();
    outData.resize(offset + stageDataSize);
    ptr = outData.data() + offset;
    std::memcpy(ptr, &stageCount, sizeof(uint32_t));
    ptr += sizeof(uint32_t);
    for (const auto& [fid, stage] : stageStates) {
        std::memcpy(ptr, &fid, sizeof(uint32_t));
        ptr += sizeof(uint32_t);
        std::memcpy(ptr, &stage, sizeof(int32_t));
        ptr += sizeof(int32_t);
    }

    LOGD("Saved %u quest states", static_cast<uint32_t>(count));
    return true;
}

bool QuestFlowController::loadQuestStates(const uint8_t* data, size_t size) {
    if (!data || size < sizeof(uint32_t)) return false;

    const uint8_t* ptr = data;
    uint32_t count = 0;
    std::memcpy(&count, ptr, sizeof(uint32_t));
    ptr += sizeof(uint32_t);

    struct QuestStateEntry {
        uint32_t formID;
        uint8_t state;
        int32_t stage;
    };

    size_t expectedSize = sizeof(uint32_t) + count * sizeof(QuestStateEntry);
    if (size < expectedSize) return false;

    for (uint32_t i = 0; i < count; ++i) {
        QuestStateEntry state;
        std::memcpy(&state, ptr, sizeof(QuestStateEntry));
        ptr += sizeof(QuestStateEntry);

        auto it = quests_.find(state.formID);
        if (it != quests_.end()) {
            it->second.state = static_cast<QuestFlowState>(state.state);
            it->second.currentStage = state.stage;
        }
    }

    // Load stage states
    if (ptr + sizeof(uint32_t) <= data + size) {
        uint32_t stageCount = 0;
        std::memcpy(&stageCount, ptr, sizeof(uint32_t));
        ptr += sizeof(uint32_t);

        std::unordered_map<uint32_t, int32_t> stageStates;
        for (uint32_t i = 0; i < stageCount; ++i) {
            if (ptr + sizeof(uint32_t) + sizeof(int32_t) > data + size) break;
            uint32_t fid;
            int32_t stage;
            std::memcpy(&fid, ptr, sizeof(uint32_t));
            ptr += sizeof(uint32_t);
            std::memcpy(&stage, ptr, sizeof(int32_t));
            ptr += sizeof(int32_t);
            stageStates[fid] = stage;
        }
        stageManager_.importStageStates(stageStates);
    }

    LOGI("Loaded %u quest states", count);
    return true;
}
