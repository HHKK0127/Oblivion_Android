#pragma once

#include "../script/script_context.h"
#include <cstdint>
#include <functional>
#include <string>

namespace oblivion {
namespace dialogue {

// #354: post-selection processing for a conversation topic (INFO).
// Canonical order (v1015 §3.2/§4.3 and v1022 §2.2/§2.3):
//   1. INFO result script: 0x531470 -> 0x4FBE00 when the INFO carries SCDA
//      bytecode (the one-shot selection path covers both the bit3 response
//      chain and the bit3-clear 0x6B7C30 response-line path).
//      A SetStage command inside the script runs 0x502CB0 -> 0x529AC0:
//      quest runtime flag update (step 2) -> stage byte update (step 3) ->
//      0x52B080/0x52ADF0 journal + CNAM notification (step 4, §3.2).
//   2. INFO flag update: 0x5314AC-0x5314C8 sets INFO+0x22 = 1 and calls
//      vtable+0x40(0x10000000) when INFO+0x25 bit4 is clear.
//   3. Quest runtime flag / stage processing: runs for every selected topic,
//      including topics without a result script (task #354). With a script
//      this observes the SetStage result; without one the stage is unchanged.
//   4. Journal / CNAM notification step: observer point after stage handling.
constexpr uint8_t kInfoFlagRunResultScript = 0x08;      // INFO+0x25 bit3
constexpr uint8_t kInfoFlagSuppressResultFlag = 0x10;   // INFO+0x25 bit4

struct DialogueTopicResultInput {
    uint32_t infoFormID = 0;
    uint32_t questFormID = 0;       // INFO QSTI link
    uint8_t infoFlags = 0;          // INFO+0x25
    const script::ScriptData* resultScript = nullptr;
    uint8_t* resultScriptExecuted = nullptr;  // INFO+0x22 runtime flag
    int32_t stageBefore = -1;
};

struct DialogueTopicResultHooks {
    // 0x531470 -> 0x4FBE00: execute the INFO result script. The script may
    // call SetStage, which drives phases 2-4 of 0x529AC0 synchronously.
    std::function<bool(const script::ScriptData&)> runResultScript;
    // 0x5314AC-0x5314C8: INFO+0x22 flag update / vtable+0x40(0x10000000).
    std::function<void(uint32_t infoFormID, uint8_t newFlag)> onInfoFlagUpdated;
    // Capture TESQuest+0x3C flags (bit0 running / bit1 completed) and
    // TESQuest+0x5C current stage. Invoked even when no script ran.
    std::function<void(uint32_t questFormID, bool& running, bool& completed,
                       int32_t& stage)> sampleQuestState;
    // Journal/CNAM notification step. Called after stage processing.
    std::function<void(uint32_t infoFormID, uint32_t questFormID,
                       bool stageChanged, int32_t before, int32_t after)>
        onJournalStep;
};

struct DialogueTopicResultOutcome {
    bool resultScriptRequested = false;
    bool resultScriptRan = false;
    bool resultScriptSucceeded = false;
    bool infoFlagUpdated = false;
    bool questStateSampled = false;
    bool questRunning = false;
    bool questCompleted = false;
    int32_t stageBefore = -1;
    int32_t stageAfter = -1;
    bool stageChanged = false;
    bool journalStepRan = false;
};

DialogueTopicResultOutcome applyDialogueTopicResult(
    const DialogueTopicResultInput& input,
    const DialogueTopicResultHooks& hooks);

}  // namespace dialogue
}  // namespace oblivion
