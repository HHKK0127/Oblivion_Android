#include "quest_stage_manager.h"
#include "../game/npc_manager.h"
#include "../game/inventory_manager.h"
#include "../world/world_manager.h"
#include <algorithm>
#include <cstring>

// ============================================================================
// QuestStageManager
// ============================================================================

class QuestStageManager::ConditionRuntimeAdapter : public game::ConditionRuntime {
public:
    ConditionRuntimeAdapter(const QuestStageManager& manager, uint32_t questFormID)
        : manager_(manager), questFormID_(questFormID) {}

    bool query(uint16_t index, uint32_t subject, uint32_t param1,
               uint32_t param2, float& result) override {
        return manager_.queryCondition(questFormID_, index, subject,
                                       param1, param2, result);
    }

    float global_value(uint32_t globalFormID) override {
        return manager_.globalValue(globalFormID);
    }

private:
    const QuestStageManager& manager_;
    uint32_t questFormID_ = 0;
};

QuestStageManager::QuestStageManager() {
    LOGD("QuestStageManager created");
}

QuestStageManager::~QuestStageManager() {
    cleanup();
    LOGD("QuestStageManager destroyed");
}

bool QuestStageManager::initialize(QuestManager* questMgr,
                                    oblivion::script::ScriptManager* scriptMgr,
                                    NpcManager* npcMgr,
                                    WorldManager* worldMgr,
                                    InventoryManager* invMgr) {
    if (!questMgr) {
        LOGE("Cannot initialize QuestStageManager with null QuestManager");
        return false;
    }

    questManager_ = questMgr;
    scriptManager_ = scriptMgr;
    npcManager_ = npcMgr;
    worldManager_ = worldMgr;
    inventoryManager_ = invMgr;

    LOGI("QuestStageManager initialized");
    return true;
}

void QuestStageManager::cleanup() {
    questRecords_.clear();
    currentStages_.clear();
    runtimeFlags_.clear();
    resolvedStages_.clear();
    blockStates_.clear();
    questManager_ = nullptr;
    scriptManager_ = nullptr;
    npcManager_ = nullptr;
    worldManager_ = nullptr;
    inventoryManager_ = nullptr;
    LOGD("QuestStageManager cleaned up");
}

void QuestStageManager::update(float deltaTime) {
    // v1022 §5: the original has no per-frame stage condition scan. Stages
    // only resolve through SetStage (0x529AC0) or caqs (0x52B080).
    (void)deltaTime;
}

void QuestStageManager::registerQuest(const QuestRecord& record) {
    questRecords_[record.formID] = record;

    // Byte[quest+0x5c] starts at 0.
    if (currentStages_.find(record.formID) == currentStages_.end()) {
        currentStages_[record.formID] = 0;
    }
    if (runtimeFlags_.find(record.formID) == runtimeFlags_.end()) {
        // 0x52A570 QUST DATA copies byte 0 straight to TESQuest+0x3C; its
        // bit0 (Start Game Enabled) is the running flag before any SetStage.
        runtimeFlags_[record.formID] = record.questFlags;
    }
}

bool QuestStageManager::advanceStage(uint32_t questFormID, int32_t newStage) {
    auto it = currentStages_.find(questFormID);
    if (it == currentStages_.end()) {
        LOGW("Quest 0x%08X not registered for stage management", questFormID);
        return false;
    }

    int32_t oldStage = it->second;
    if (newStage <= oldStage) {
        LOGD("Quest 0x%08X: Cannot advance backwards from %d to %d",
             questFormID, oldStage, newStage);
        return false;
    }

    return setStage(questFormID, newStage);
}

const QuestStageEntry* QuestStageManager::findStageEntry(uint32_t questFormID,
                                                         int32_t stage) const {
    auto it = questRecords_.find(questFormID);
    if (it == questRecords_.end()) return nullptr;
    const uint8_t wanted = static_cast<uint8_t>(stage & 0xFF);
    for (const auto& entry : it->second.stages) {
        if (static_cast<uint8_t>(entry.stageIndex & 0xFF) == wanted) {
            return &entry;
        }
    }
    return nullptr;
}

bool QuestStageManager::setStage(uint32_t questFormID, int32_t stage) {
    auto recordIt = questRecords_.find(questFormID);
    if (recordIt == questRecords_.end()) {
        LOGD("Quest 0x%08X has no record; SetStage cannot resolve", questFormID);
        return false;
    }

    // 0x529AC0: linear scan for the first stage entry whose byte equals stage.
    const QuestStageEntry* entry = findStageEntry(questFormID, stage);
    if (!entry) {
        LOGD("Quest 0x%08X: stage %d not found", questFormID, stage);
        return false;
    }

    auto& flags = runtimeFlags_[questFormID];
    bool runtimeChanged = false;

    // 0x529AEF..0x529B07: bit1==0 OR bit3!=0 sets running bit0.
    if ((flags & 0x02) == 0 || (flags & 0x08) != 0) {
        if ((flags & 0x01) == 0) {
            flags |= 0x01;
            runtimeChanged = true;
        }
    }

    // 0x529B00..0x529B07: vtable+0x40(4) SaveManager notification happens
    // right after the running flag update, before the stage byte (v1022 §2.2
    // step 2 precedes step 3).
    if (runtimeChanged) {
        notifyRuntimeChange(questFormID);
    }

    // 0x529B09..0x529B0E: current stage is the monotonic maximum byte.
    int32_t oldStage = currentStages_[questFormID];
    const uint8_t oldByte = static_cast<uint8_t>(oldStage & 0xFF);
    const uint8_t newByte = static_cast<uint8_t>(stage & 0xFF);
    if (newByte > oldByte) {
        currentStages_[questFormID] = static_cast<int32_t>(newByte);
        StageTransition transition;
        transition.questFormID = questFormID;
        transition.fromStage = oldStage;
        transition.toStage = static_cast<int32_t>(newByte);
        transition.logText = entry->logText;
        onStageTransition(transition);
    }

    // 0x529B11..0x529B14: resolve the matching entry (0x52B080).
    resolveStageEntry(questFormID, *entry);

    // 0x529B19..0x529B25: vtable+0x40(0x10000000) SaveManager notify; the app
    // has no SaveManager notification hook for quest flags.
    return true;
}

int32_t QuestStageManager::getCurrentStage(uint32_t questFormID) const {
    auto it = currentStages_.find(questFormID);
    if (it == currentStages_.end()) return -1;
    return it->second;
}

bool QuestStageManager::isStageDone(uint32_t questFormID, int32_t stage) const {
    const QuestStageEntry* entry = findStageEntry(questFormID, stage);
    if (!entry) return false;
    auto it = resolvedStages_.find(questFormID);
    if (it == resolvedStages_.end()) return false;
    return it->second.find(entry->stageIndex) != it->second.end();
}

bool QuestStageManager::isQuestRunning(uint32_t questFormID) const {
    auto it = runtimeFlags_.find(questFormID);
    return it != runtimeFlags_.end() && (it->second & 0x01) != 0;
}

bool QuestStageManager::isQuestCompleted(uint32_t questFormID) const {
    auto it = runtimeFlags_.find(questFormID);
    return it != runtimeFlags_.end() && (it->second & 0x02) != 0;
}

bool QuestStageManager::canReResolve(uint32_t questFormID) const {
    auto it = runtimeFlags_.find(questFormID);
    return it != runtimeFlags_.end() && (it->second & 0x08) != 0;
}

void QuestStageManager::setQuestRunning(uint32_t questFormID, bool running) {
    auto& flags = runtimeFlags_[questFormID];
    const uint8_t before = flags;
    if (running) {
        flags |= 0x01;
    } else {
        flags &= static_cast<uint8_t>(~0x01);
    }
    if (flags != before) {
        notifyRuntimeChange(questFormID);
    }
}

void QuestStageManager::setQuestCompleted(uint32_t questFormID, bool completed) {
    auto& flags = runtimeFlags_[questFormID];
    const uint8_t before = flags;
    if (completed) {
        flags |= 0x02;
    } else {
        flags &= static_cast<uint8_t>(~0x02);
    }
    if (flags != before) {
        notifyRuntimeChange(questFormID);
    }
}

void QuestStageManager::setQuestReResolve(uint32_t questFormID, bool enabled) {
    auto& flags = runtimeFlags_[questFormID];
    if (enabled) {
        flags |= 0x08;
    } else {
        flags &= static_cast<uint8_t>(~0x08);
    }
}

bool QuestStageManager::getBlockJournalDate(uint32_t questFormID, int32_t stageIndex,
                                            uint16_t blockOrdinal,
                                            uint32_t& outDate) const {
    auto it = blockStates_.find(makeBlockStateKey(questFormID, stageIndex, blockOrdinal));
    if (it == blockStates_.end() || !it->second.hasLogDate) return false;
    outDate = it->second.logDate;
    return true;
}

void QuestStageManager::resolveStageEntry(uint32_t questFormID,
                                          const QuestStageEntry& entry) {
    auto& resolved = resolvedStages_[questFormID];
    const bool alreadyResolved = resolved.find(entry.stageIndex) != resolved.end();
    // 0x52B080: skip when entry+1 != 0 and quest bit3 is clear.
    if (alreadyResolved && !canReResolve(questFormID)) {
        return;
    }
    // entry+1 is set even when the block CTDA fails.
    resolved.insert(entry.stageIndex);

    for (const QuestStageBlock& block : entry.blocks) {
        resolveBlock(questFormID, entry.stageIndex, block);
    }
}

void QuestStageManager::resolveBlock(uint32_t questFormID, int32_t stageIndex,
                                     const QuestStageBlock& block) {
    const uint64_t key = makeBlockStateKey(questFormID, stageIndex, block.scriptIndex);
    BlockRuntimeState& state = blockStates_[key];

    // 0x52ADF0 step 1: block+0x64 already set is a duplicate date unless bit3.
    if (state.hasLogDate && !canReResolve(questFormID)) {
        LOGW("Trying to resolve a quest stage item that already has a log date. "
             "quest=0x%08X stage=%d block=%u",
             questFormID, stageIndex, block.scriptIndex);
        return;
    }

    // 0x52ADF0 step 2: block CTDA (0x56A950). A failed list aborts all
    // side effects below (date, completion, journal notification, script).
    if (!evaluateBlockConditions(questFormID, block)) {
        return;
    }

    // 0x52ADF0 step 3a: date object at block+0x64 (0x47D390).
    uint32_t journalDate = journalDateProvider_ ? journalDateProvider_() : 1;
    state.hasLogDate = true;
    state.logDate = journalDate;

    // 0x52ADF0 step 3b: QSDT bit0 completes the quest (0x529840(quest,1)).
    const bool completion = (block.qsdtFlags & 0x01) != 0;
    if (completion) {
        setQuestCompleted(questFormID, true);
    }

    // 0x52ADF0 step 3c: CNAM present -> 0x6697A0 journal registration/notify.
    if (block.hasCnam && journalBlockCallback_) {
        journalBlockCallback_(questFormID, stageIndex, block.scriptIndex, completion);
    }

    // 0x52ADF0 step 3d: block script (SCHR/SCDA) via 0x4FBE00.
    startBlockScript(questFormID, stageIndex, block);
}

bool QuestStageManager::evaluateBlockConditions(uint32_t questFormID,
                                                const QuestStageBlock& block) const {
    if (block.conditions.empty()) return true;

    std::vector<game::ConditionItem> items;
    items.reserve(block.conditions.size());
    for (const QuestCondition& condition : block.conditions) {
        game::ConditionItem item;
        item.flag = condition.flags;
        std::memcpy(&item.comparison_value, &condition.comparisonValue,
                    sizeof(float));
        item.function_index = condition.functionIndex;
        item.param1 = condition.param1;
        item.param2 = condition.param2;
        items.push_back(item);
    }

    ConditionRuntimeAdapter runtime(*this, questFormID);
    // 0x52ADF0 calls 0x56A950(block+4, player, 0).
    const game::EvalResult result =
        game::evaluate_list(&items, 0x00000014u, 0, runtime);
    return result.passed;
}

bool QuestStageManager::queryCondition(uint32_t questFormID, uint16_t index,
                                       uint32_t subject, uint32_t param1,
                                       uint32_t param2, float& out) const {
    auto questFor = [&](uint32_t p1) {
        return p1 != 0 ? p1 : questFormID;
    };
    switch (index) {
        case 46: {  // GetDead
            if (!npcManager_) return false;
            auto npc = npcManager_->getNPC(param1);
            if (!npc) { out = 0.0f; return true; }
            out = npc->status.currentHealth <= 0.0f ? 1.0f : 0.0f;
            return true;
        }
        case 47: {  // GetItemCount
            if (!inventoryManager_ || !inventoryManager_->getPlayerInventory())
                return false;
            out = static_cast<float>(
                inventoryManager_->getPlayerInventory()->getItemQuantity(param1));
            return true;
        }
        case 56: {  // GetQuestRunning
            out = isQuestRunning(questFor(param1)) ? 1.0f : 0.0f;
            return true;
        }
        case 58: {  // GetStage
            const int32_t stage = getCurrentStage(questFor(param1));
            out = stage < 0 ? 0.0f : static_cast<float>(stage);
            return true;
        }
        case 59: {  // GetStageDone
            out = isStageDone(questFor(param1), static_cast<int32_t>(param2))
                      ? 1.0f : 0.0f;
            return true;
        }
        case 74: {  // GetGlobalValue
            out = globalValue(param1);
            return true;
        }
        case 79: {  // GetQuestVariable
            if (!scriptManager_) return false;
            return scriptManager_->getQuestVariable(questFor(param1), param2, out);
        }
        default:
            (void)subject;
            return false;
    }
}

float QuestStageManager::globalValue(uint32_t globalFormID) const {
    if (!scriptManager_) return 0.0f;
    return scriptManager_->getGlobalVariable(globalFormID).toFloat();
}

void QuestStageManager::startBlockScript(uint32_t questFormID, int32_t stageIndex,
                                         const QuestStageBlock& block) {
    if (!scriptManager_ || !block.hasBytecode()) return;
    const oblivion::script::InlineScriptKey key{
        questFormID, static_cast<uint16_t>(stageIndex), block.scriptIndex};
    scriptManager_->startInlineScript(block.script, key, questFormID);
}

const QuestRecord* QuestStageManager::getQuestRecord(uint32_t questFormID) const {
    auto it = questRecords_.find(questFormID);
    if (it == questRecords_.end()) return nullptr;
    return &it->second;
}

bool QuestStageManager::isQuestRegistered(uint32_t questFormID) const {
    return questRecords_.find(questFormID) != questRecords_.end();
}

std::unordered_map<uint32_t, int32_t> QuestStageManager::exportStageStates() const {
    return currentStages_;
}

void QuestStageManager::importStageStates(const std::unordered_map<uint32_t, int32_t>& states) {
    for (const auto& [formID, stage] : states) {
        currentStages_[formID] = stage;
    }
    LOGI("Imported %zu quest stage states", states.size());
}

void QuestStageManager::onStageTransition(const StageTransition& transition) {
    if (transitionCallback_) {
        transitionCallback_(transition);
    }
}

void QuestStageManager::notifyRuntimeChange(uint32_t questFormID) {
    if (!runtimeChangeCallback_) return;
    auto it = runtimeFlags_.find(questFormID);
    const uint8_t flags = (it != runtimeFlags_.end()) ? it->second : 0;
    runtimeChangeCallback_(questFormID, (flags & 0x01) != 0, (flags & 0x02) != 0);
}

uint64_t QuestStageManager::makeBlockStateKey(uint32_t questFormID,
                                              int32_t stageIndex,
                                              uint16_t blockOrdinal) {
    return (static_cast<uint64_t>(questFormID) << 32) |
           (static_cast<uint64_t>(static_cast<uint16_t>(stageIndex)) << 16) |
           static_cast<uint64_t>(blockOrdinal);
}
