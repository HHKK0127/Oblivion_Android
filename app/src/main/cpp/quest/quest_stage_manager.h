#pragma once

#include "quest_record.h"
#include "../game/quest_manager.h"
#include "../script/script_manager.h"
#include "../game/condition_system.h"
#include <unordered_map>
#include <unordered_set>
#include <vector>
#include <memory>
#include <functional>
#include <android/log.h>

#define LOG_TAG "QuestStageMgr"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ============================================================================
// Quest Stage Manager
// Phase 39: Manages quest stage transitions, block CTDA and stage scripts.
// Runtime semantics follow v1022 (tmp/re/v1022_quest_journal.md):
//   SetStage 0x529AC0 -> resolve entry 0x52B080 -> block 0x52ADF0.
// ============================================================================

// Forward declarations
class QuestManager;
namespace oblivion { namespace script { class ScriptManager; } }

// ============================================================================
// Stage Transition Event
// ============================================================================
struct StageTransition {
    uint32_t questFormID = 0;
    int32_t fromStage = -1;
    int32_t toStage = 0;
    bool isCompletion = false;
    bool isFailure = false;
    std::string logText;
};

// ============================================================================
// Quest Stage Manager
// ============================================================================
class QuestStageManager {
public:
    using StageTransitionCallback = std::function<void(const StageTransition&)>;
    // 0x529820 / 0x529840: running bit0 and completed bit1 changed.
    using RuntimeChangeCallback =
        std::function<void(uint32_t questFormID, bool running, bool completed)>;
    // 0x52ADF0 -> 0x6697A0: a CNAM block passed its CTDA and is now journaled.
    using JournalBlockCallback = std::function<void(uint32_t questFormID,
                                                    int32_t stageIndex,
                                                    uint16_t blockOrdinal,
                                                    bool completion)>;
    // 0x47D390: current game date packed as two u16 (day, year).
    using JournalDateProvider = std::function<uint32_t()>;

    QuestStageManager();
    ~QuestStageManager();

    // Initialize with game systems
    bool initialize(QuestManager* questMgr,
                    oblivion::script::ScriptManager* scriptMgr,
                    NpcManager* npcMgr,
                    WorldManager* worldMgr,
                    InventoryManager* invMgr = nullptr);

    void cleanup();
    void update(float deltaTime);

    // Register a quest record for stage management
    void registerQuest(const QuestRecord& record);

    // Stage operations
    bool advanceStage(uint32_t questFormID, int32_t newStage);
    // 0x529AC0: find first entry whose low byte equals stage (1 byte).
    bool setStage(uint32_t questFormID, int32_t stage);
    // 0x529750: byte[quest+0x5c], monotonic maximum stage.
    int32_t getCurrentStage(uint32_t questFormID) const;
    // 0x529B30: entry+1 resolved flag for the first entry matching stage.
    bool isStageDone(uint32_t questFormID, int32_t stage) const;

    // 0x529820 / 0x529840 runtime flags (bit0 running, bit1 completed, bit3 re-resolve).
    bool isQuestRunning(uint32_t questFormID) const;
    bool isQuestCompleted(uint32_t questFormID) const;
    bool canReResolve(uint32_t questFormID) const;
    void setQuestRunning(uint32_t questFormID, bool running);
    void setQuestCompleted(uint32_t questFormID, bool completed);
    // bit3 (0x08): v1022 gate that permits re-resolving an already resolved entry.
    void setQuestReResolve(uint32_t questFormID, bool enabled);

    // Per-block journal date (block+0x64). Returns false when not dated yet.
    bool getBlockJournalDate(uint32_t questFormID, int32_t stageIndex,
                             uint16_t blockOrdinal, uint32_t& outDate) const;

    // Get quest record
    const QuestRecord* getQuestRecord(uint32_t questFormID) const;

    // Callbacks
    void setStageTransitionCallback(StageTransitionCallback callback) {
        transitionCallback_ = std::move(callback);
    }
    void setRuntimeChangeCallback(RuntimeChangeCallback callback) {
        runtimeChangeCallback_ = std::move(callback);
    }
    void setJournalBlockCallback(JournalBlockCallback callback) {
        journalBlockCallback_ = std::move(callback);
    }
    void setJournalDateProvider(JournalDateProvider provider) {
        journalDateProvider_ = std::move(provider);
    }

    // Query
    size_t getRegisteredQuestCount() const { return questRecords_.size(); }
    bool isQuestRegistered(uint32_t questFormID) const;

    // Save/Load support
    std::unordered_map<uint32_t, int32_t> exportStageStates() const;
    void importStageStates(const std::unordered_map<uint32_t, int32_t>& states);

private:
    struct BlockRuntimeState {
        bool hasLogDate = false;
        uint32_t logDate = 0;
    };

    // CondFuncRuntime adapter for 0x56A950 -> 0x56A510/0x56AC50.
    class ConditionRuntimeAdapter;

    // Quest records (FormID -> QuestRecord)
    std::unordered_map<uint32_t, QuestRecord> questRecords_;

    // Current stage per quest (FormID -> byte[quest+0x5c])
    std::unordered_map<uint32_t, int32_t> currentStages_;

    // TESQuest+0x3c runtime flag byte per quest.
    std::unordered_map<uint32_t, uint8_t> runtimeFlags_;

    // Entry+1 executed flags keyed by formID -> first matching stage index.
    std::unordered_map<uint32_t, std::unordered_set<int32_t>> resolvedStages_;

    // Block runtime dates keyed by (questFormID, stageIndex, blockOrdinal).
    std::unordered_map<uint64_t, BlockRuntimeState> blockStates_;

    // Game system pointers
    QuestManager* questManager_ = nullptr;
    oblivion::script::ScriptManager* scriptManager_ = nullptr;
    NpcManager* npcManager_ = nullptr;
    WorldManager* worldManager_ = nullptr;
    InventoryManager* inventoryManager_ = nullptr;

    // Callbacks
    StageTransitionCallback transitionCallback_;
    RuntimeChangeCallback runtimeChangeCallback_;
    JournalBlockCallback journalBlockCallback_;
    JournalDateProvider journalDateProvider_;

    // Internal
    void onStageTransition(const StageTransition& transition);
    void notifyRuntimeChange(uint32_t questFormID);
    const QuestStageEntry* findStageEntry(uint32_t questFormID, int32_t stage) const;
    void resolveStageEntry(uint32_t questFormID, const QuestStageEntry& entry);
    void resolveBlock(uint32_t questFormID, int32_t stageIndex,
                      const QuestStageBlock& block);
    bool evaluateBlockConditions(uint32_t questFormID,
                                 const QuestStageBlock& block) const;
    bool queryCondition(uint32_t questFormID, uint16_t index,
                        uint32_t subject, uint32_t param1, uint32_t param2,
                        float& out) const;
    float globalValue(uint32_t globalFormID) const;
    void startBlockScript(uint32_t questFormID, int32_t stageIndex,
                          const QuestStageBlock& block);
    static uint64_t makeBlockStateKey(uint32_t questFormID, int32_t stageIndex,
                                      uint16_t blockOrdinal);
};
