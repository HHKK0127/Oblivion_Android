#pragma once

#include <vector>
#include <string>
#include <cstdint>
#include <unordered_map>
#include <functional>
#include <android/log.h>
#include "../script/script_context.h"

#define LOG_TAG "QuestRecord"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

// ============================================================================
// Oblivion QUST Record - Full Subrecord Definitions
// Phase 39: Complete quest record parsing for ESM data
// ============================================================================

// Quest flags (from QUST DATA subrecord)
enum class QuestFlag : uint8_t {
    NONE           = 0x00,
    START_ENABLED  = 0x01,
    REPEATING      = 0x02,
    UNKNOWN_04     = 0x04,
    UNKNOWN_08     = 0x08,
    UNKNOWN_10     = 0x10,
    UNKNOWN_20     = 0x20,
    UNKNOWN_40     = 0x40,
    UNKNOWN_80     = 0x80
};

// Quest stage flags. The on-disk QSDT byte belongs to a block, not a stage,
// so it lives on QuestStageBlock::qsdtFlags. v1022 §2.3: bit0=1 asks 0x52ADF0
// to call CompleteQuest (0x529840) after that block's CTDA passes. The legacy
// enum/accessor names (RUN_ONCE / runsOnce) are kept for existing callers.
enum class StageFlag : uint8_t {
    NONE     = 0x00,
    RUN_ONCE = 0x01
};

// ============================================================================
// Quest Condition (CTDA subrecord)
// ============================================================================
// Real CTDA layout (0x14 bytes on disk), per docs/RE_EXE_REPORT.md §58.1:
// +0x00 flag byte (bit0 OR, bit1 swap, bit2 global, bits5-7 comparison op),
// +0x04 float compare value (raw bits; TESGlobal formID when bit2 is set),
// +0x08 u16 condition function index, +0x0C param1, +0x10 param2.
struct QuestCondition {
    uint16_t functionIndex = 0;
    uint8_t flags = 0;        // raw CTDA flag byte
    uint8_t comparisonOp = 0; // flags >> 5 (0..5: == != > >= < <=)
    float comparisonValue = 0.0f;
    uint32_t param1 = 0;
    uint32_t param2 = 0;

    static const char* getFunctionName(uint16_t index);
};

// ============================================================================
// Quest Stage Entry (per-stage data)
// ============================================================================
struct QuestStageBlock {
    // EXE TESQuest block item +0x60: record-wide QSDT ordinal (not per-stage).
    uint16_t scriptIndex = 0;
    // EXE block+0x61: CNAM present. Journal body is read lazily by 0x52AF40.
    bool hasCnam = false;
    uint8_t qsdtFlags = 0;     // Bit 0: CompleteQuest after CTDA passes
    std::vector<QuestCondition> conditions;
    std::string logText;
    oblivion::script::ScriptData script;

    bool hasBytecode() const { return !script.bytecode.empty(); }
    bool runsOnce() const { return (qsdtFlags & 0x01) != 0; }
    bool completesQuest() const { return (qsdtFlags & 0x01) != 0; }
};

struct QuestStageEntry {
    int32_t stageIndex = 0;
    StageFlag flags = StageFlag::NONE;
    std::string logText;
    std::vector<QuestCondition> conditions;
    uint32_t nextQuestFormID = 0;
    std::vector<QuestStageBlock> blocks;

    // Prediction helper from ESM data: a stage has a completion block when
    // any of its blocks has QSDT bit0 (the 0x52ADF0 CompleteQuest signal).
    // Completion itself is applied per block only after its CTDA passes.
    bool isCompletionStage() const {
        for (const auto& block : blocks) {
            if (block.completesQuest()) return true;
        }
        return false;
    }
};

// ============================================================================
// Quest Objective Entry
// ============================================================================
enum class ObjectiveType : uint8_t {
    NONE      = 0,
    KILL      = 1,
    REACH     = 2,
    FIND      = 3,
    TALK      = 4,
    ESCORT    = 5,
    DISCOVER  = 6,
    CUSTOM    = 7
};

struct QuestObjectiveEntry {
    uint32_t objectiveIndex = 0;
    std::string description;
    uint32_t targetFormID = 0;
    ObjectiveType type = ObjectiveType::NONE;
    bool isOptional = false;
    int32_t displayPriority = 0;
    std::vector<QuestCondition> conditions;
};

// ============================================================================
// Quest Target (for objectives with targets)
// ============================================================================
struct QuestTarget {
    uint32_t targetFormID = 0;
    uint32_t objectiveIndex = 0;  // legacy: QSTA has no objective index on disk
    uint8_t flags = 0;            // QSTA byte 4: Compass Marker Ignores Locks
    std::vector<QuestCondition> conditions;  // CTDA following QSTA
    std::string targetName;
};

// ============================================================================
// Full Quest Record (parsed from ESM QUST record)
// ============================================================================
struct QuestRecord {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string description;
    std::string iconPath;
    // SCRI: 4-byte attached quest script FormID (TESQuest+0x1c after 0x46F020).
    uint32_t scriptFormID = 0;
    uint8_t questFlags = 0;
    uint8_t priority = 0;

    std::vector<QuestStageEntry> stages;
    std::vector<QuestObjectiveEntry> objectives;
    std::vector<QuestTarget> targets;
    // Quest-level conditions: the 719 CTDA that run after DATA and belong to no
    // stage. They gate the quest itself.
    std::vector<QuestCondition> conditions;

    uint32_t nextQuestFormID = 0;
    uint32_t extendedFlags = 0;
    uint8_t questType = 0;
    std::string altName;

    const QuestStageEntry* findStage(int32_t stageIndex) const;
    // 0x52AF40: locate the CNAM text belonging to the record-wide QSDT
    // ordinal. Returns nullptr when that block has no CNAM.
    const std::string* findJournalText(uint16_t qsdtOrdinal) const;
    const QuestObjectiveEntry* findObjective(uint32_t objectiveIndex) const;
    bool hasCompletionStage() const;
    int32_t getCompletionStageIndex() const;
    bool isMainQuest() const { return questType == 1; }
    bool isGuildQuest() const { return questType == 2; }
    bool isSideQuest() const { return questType == 3; }

    std::vector<const QuestStageEntry*> getSortedStages() const;
    std::vector<const QuestObjectiveEntry*> getObjectivesForStage(int32_t stageIndex) const;
};

// ============================================================================
// Quest Record Parser
// ============================================================================
class QuestRecordParser {
public:
    static bool parse(const uint8_t* data, size_t dataSize, QuestRecord& outRecord);

    static bool parseEDID(const uint8_t* data, size_t size, std::string& outEditorID);
    static bool parseFULL(const uint8_t* data, size_t size, std::string& outFullName);
    static bool parseDESC(const uint8_t* data, size_t size, std::string& outDescription);
    static bool parseDATA(const uint8_t* data, size_t size, uint8_t& outFlags, uint8_t& outPriority);
    static bool parseStageEntry(const uint8_t* data, size_t size, QuestStageEntry& outStage);
    static bool parseObjectiveEntry(const uint8_t* data, size_t size, QuestObjectiveEntry& outObjective);
    static bool parseCondition(const uint8_t* data, size_t size, QuestCondition& outCondition);

private:
    static constexpr size_t MIN_QUEST_DATA_SIZE = 2;
    static constexpr size_t CONDITION_SIZE = 20;  // real on-disk CTDA payload size (0x14)
};
