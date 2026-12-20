#pragma once

#include "quest_record.h"
#include "quest_stage_manager.h"
#include "quest_objective_tracker.h"
#include "quest_rewards.h"
#include "../game/quest_manager.h"
#include "../engine/imperial_weave.h"
#include "../localization/localization_manager.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <memory>
#include <string>
#include <android/log.h>

#define LOG_TAG "QuestFlowCtrl"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ============================================================================
// Quest Flow Controller
// Phase 39: Unified quest lifecycle management
// ============================================================================

// Forward declarations
namespace engine {
    class SkyWeatherSystem;
}
class PlayerController;
class InventoryManager;
class NpcManager;
class WorldManager;

namespace oblivion { namespace script { class ScriptManager; } }

// ============================================================================
// Quest Flow State
// ============================================================================
enum class QuestFlowState : uint8_t {
    INACTIVE    = 0,  // Not started
    REGISTERED  = 1,  // Registered from ESM but not active
    ACTIVE      = 2,  // Player has accepted/is doing the quest
    STAGE_TRANS = 3,  // In stage transition
    COMPLETED   = 4,  // Successfully completed
    FAILED      = 5,  // Failed
    REWARDS     = 6   // Rewards being granted
};

// ============================================================================
// Quest Flow Entry
// ============================================================================
struct QuestFlowEntry {
    uint32_t questFormID = 0;
    QuestRecord record;
    QuestFlowState state = QuestFlowState::INACTIVE;
    uint32_t activationTime = 0;
    uint32_t completionTime = 0;

    // Stage info
    int32_t currentStage = 0;
    int32_t targetStage = -1;

    // Objective tracking
    bool allObjectivesComplete = false;

    // Reward tracking
    bool rewardsGranted = false;

    // QuestManager key when the manager allocates sequential IDs (v1022 §5).
    uint32_t questManagerId = 0;
};

// ============================================================================
// Journal entry (0x52A8A0 output, 0x52AF40 body, 0x6697A0 notification)
// ============================================================================
enum class QuestJournalUpdateType : uint8_t {
    NEW_QUEST = 0,  // UIQuestNew
    UPDATE = 1,     // UIQuestUpdate
    COMPLETED = 2   // UIQuestUpdate with completion message
};

struct QuestJournalEntry {
    uint32_t questFormID = 0;
    int32_t stageIndex = 0;
    uint16_t blockIndex = 0;       // record-wide QSDT ordinal (block+0x60)
    std::string questName;         // quest+0x34
    std::string logText;           // 0x52AF40 CNAM body
    std::string dateText;          // 0x47D400 formatted date
    std::string iconPath;          // quest+0x28 raw ICON zstring
    std::string iconFullPath;      // "Icons\" + iconPath (0x5BACB0/0x6697A0)
    uint32_t journalDate = 0;      // block+0x64 packed (day, year)
    bool completed = false;        // quest+0x3c bit1
    QuestJournalUpdateType updateType = QuestJournalUpdateType::UPDATE;
};

// ============================================================================
// Quest Flow Callbacks
// ============================================================================
using QuestFlowCallback = std::function<void(uint32_t questFormID, QuestFlowState newState)>;

// ============================================================================
// Quest Flow Controller
// ============================================================================
class QuestFlowController {
public:
    QuestFlowController();
    ~QuestFlowController();

    // Initialize with all game systems
    bool initialize(QuestManager* questMgr,
                    weave::EventBus* eventBus,
                    oblivion::script::ScriptManager* scriptMgr,
                    Player* player,
                    PlayerController* playerCtrl,
                    InventoryManager* invMgr,
                    NpcManager* npcMgr,
                    WorldManager* worldMgr,
                    engine::SkyWeatherSystem* skyWeather = nullptr);

    void cleanup();
    void update(float deltaTime);

    /**
     * @brief Set the localization source used for quest names
     * @param localization Localization manager, or nullptr to disable
     */
    void setLocalizationManager(const LocalizationManager* localization) {
        localizationManager_ = localization;
    }

    /**
     * @brief Get the localized quest name for a registered quest
     * @param questFormID Quest FormID
     * @return Localized name, or the raw ESM name when unavailable
     */
    std::string getQuestName(uint32_t questFormID) const;

    // Quest registration (from ESM data)
    void registerQuest(const QuestRecord& record);
    void registerQuests(const std::vector<QuestRecord>& records);

    // Quest lifecycle
    bool activateQuest(uint32_t questFormID);
    bool completeQuest(uint32_t questFormID);
    bool failQuest(uint32_t questFormID);
    // RE_EXE_REPORT 68.2 (native StopQuest 0x502D80): takes a running quest
    // out of the active set without completing or failing it, so a later
    // activateQuest can run it again.
    bool stopQuest(uint32_t questFormID);

    // Stage management
    bool advanceStage(uint32_t questFormID, int32_t newStage);
    bool setStage(uint32_t questFormID, int32_t stage);
    int32_t getCurrentStage(uint32_t questFormID) const;

    // Objective management
    bool activateObjective(uint32_t questFormID, uint32_t objectiveIndex);
    bool completeObjective(uint32_t questFormID, uint32_t objectiveIndex);

    // Reward management
    bool grantRewards(uint32_t questFormID);

    // Query
    const QuestFlowEntry* getQuestFlow(uint32_t questFormID) const;
    QuestFlowState getQuestState(uint32_t questFormID) const;
    std::vector<uint32_t> getActiveQuests() const;
    std::vector<uint32_t> getCompletedQuests() const;
    std::vector<uint32_t> getFailedQuests() const;
    size_t getRegisteredQuestCount() const { return quests_.size(); }

    // v1022 runtime flags and journal.
    bool isQuestRunning(uint32_t questFormID) const;
    bool isQuestCompleted(uint32_t questFormID) const;
    uint32_t getSelectedQuest() const { return selectedQuestFormID_; }
    void setSelectedQuest(uint32_t questFormID);
    // 0x52AF40: CNAM body for the block's record-wide QSDT ordinal.
    const std::string* getJournalText(uint32_t questFormID,
                                      uint16_t blockOrdinal) const;
    // 0x52A8A0: journal list filtered by selected quest / completed flag.
    std::vector<QuestJournalEntry> collectJournal(uint32_t selectedQuest,
                                                   bool completedFlag,
                                                   bool appendMode = false) const;
    std::vector<QuestJournalEntry> getJournalList(
        uint32_t selectedQuest = 0, bool completedFlag = false,
        bool appendMode = false) const {
        return collectJournal(selectedQuest, completedFlag, appendMode);
    }
    // 0x6697A0: notification sink for UI (HUD/quest_added equivalent).
    void setJournalUpdateCallback(
        std::function<void(const QuestJournalEntry&)> callback) {
        journalUpdateCallback_ = std::move(callback);
    }

    // Sub-system access
    QuestStageManager* getStageManager() { return &stageManager_; }
    QuestObjectiveTracker* getObjectiveTracker() { return &objectiveTracker_; }
    QuestRewardManager* getRewardManager() { return &rewardManager_; }
    Player* getPlayer() const { return player_; }
    PlayerController* getPlayerController() const { return playerController_; }

    // Callbacks
    void setQuestFlowCallback(QuestFlowCallback callback) {
        flowCallback_ = std::move(callback);
    }

    // Save/Load support
    bool saveQuestStates(std::vector<uint8_t>& outData) const;
    bool loadQuestStates(const uint8_t* data, size_t size);

private:
    // Sub-systems
    QuestStageManager stageManager_;
    QuestObjectiveTracker objectiveTracker_;
    QuestRewardManager rewardManager_;

    // Quest flow entries (questFormID -> entry)
    std::unordered_map<uint32_t, QuestFlowEntry> quests_;

    // Game system pointers
    QuestManager* questManager_ = nullptr;
    weave::EventBus* eventBus_ = nullptr;
    oblivion::script::ScriptManager* scriptManager_ = nullptr;
    Player* player_ = nullptr;
    PlayerController* playerController_ = nullptr;
    InventoryManager* inventoryManager_ = nullptr;
    NpcManager* npcManager_ = nullptr;
    WorldManager* worldManager_ = nullptr;
    engine::SkyWeatherSystem* skyWeatherSystem_ = nullptr;
    const LocalizationManager* localizationManager_ = nullptr;

    // Callback
    QuestFlowCallback flowCallback_;
    std::function<void(const QuestJournalEntry&)> journalUpdateCallback_;

    // player+0x5ec journal history and player+0x5f4 selected quest.
    struct JournalBlockRef {
        uint32_t questFormID = 0;
        int32_t stageIndex = 0;
        uint16_t blockOrdinal = 0;
        bool completion = false;
    };
    std::vector<JournalBlockRef> playerJournal_;
    uint32_t selectedQuestFormID_ = 0;

    // Internal state management
    void changeState(uint32_t questFormID, QuestFlowState newState);
    void onStageTransition(const StageTransition& transition);
    void onQuestRuntimeChanged(uint32_t questFormID, bool running, bool completed);
    void onJournalBlock(uint32_t questFormID, int32_t stageIndex,
                        uint16_t blockOrdinal, bool completion);
    void tryStartQuestScript(QuestFlowEntry& entry);
    uint32_t currentJournalDate() const;
    static std::string formatJournalDate(uint32_t packedDate);
    QuestJournalEntry buildJournalEntry(const JournalBlockRef& ref,
                                        QuestJournalUpdateType type) const;
    void onObjectiveCompleted(uint32_t questFormID, uint32_t objectiveIndex, bool success);
    void onRewardsGranted(uint32_t questFormID, const QuestRewardPackage& rewards);

    // Quest chain handling
    void checkQuestChain(uint32_t completedQuestFormID);

    // Helper to create default rewards from quest record
    QuestRewardPackage createDefaultRewards(const QuestRecord& record) const;
};
