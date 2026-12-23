#include "dialogue_topic_result.h"

#include <android/log.h>

#define DTR_LOG_TAG "DialogueTopicResult"
#define DTR_LOGI(...) __android_log_print(ANDROID_LOG_INFO, DTR_LOG_TAG, __VA_ARGS__)
#define DTR_LOGW(...) __android_log_print(ANDROID_LOG_WARN, DTR_LOG_TAG, __VA_ARGS__)

namespace oblivion {
namespace dialogue {

DialogueTopicResultOutcome applyDialogueTopicResult(
    const DialogueTopicResultInput& input,
    const DialogueTopicResultHooks& hooks) {
    DialogueTopicResultOutcome out;
    out.stageBefore = input.stageBefore;
    out.stageAfter = input.stageBefore;

    // 1. Result script: 0x531470 -> 0x4FBE00 (v1015 §3.2/§4.3). Only the
    // INFO+0x25 bit3 path runs the embedded result script; a topic without
    // the flag or without SCDA bytecode skips only this phase.
    const bool wantsScript =
        (input.infoFlags & kInfoFlagRunResultScript) != 0;
    const bool hasScript =
        input.resultScript != nullptr && !input.resultScript->bytecode.empty();
    if (wantsScript && hasScript) {
        out.resultScriptRequested = true;
        if (hooks.runResultScript) {
            DTR_LOGI("run result script info=0x%08X bytes=%zu",
                     input.infoFormID, input.resultScript->bytecode.size());
            out.resultScriptRan = true;
            out.resultScriptSucceeded = hooks.runResultScript(*input.resultScript);
            DTR_LOGI("result script done info=0x%08X ok=%d",
                     input.infoFormID, out.resultScriptSucceeded ? 1 : 0);
        } else {
            DTR_LOGW("no result script runner for info=0x%08X",
                     input.infoFormID);
        }
    } else {
        DTR_LOGI("no result script info=0x%08X bit3=%d bytes=%zu",
                 input.infoFormID, wantsScript ? 1 : 0,
                 input.resultScript ? input.resultScript->bytecode.size() : 0);
    }

    // 2. INFO flag update: 0x5314AC-0x5314C8 sets INFO+0x22 = 1 and calls
    // vtable+0x40(0x10000000) when INFO+0x25 bit4 is clear. This step also
    // runs for topics without a result script.
    if ((input.infoFlags & kInfoFlagSuppressResultFlag) == 0) {
        if (input.resultScriptExecuted) *input.resultScriptExecuted = 1;
        out.infoFlagUpdated = true;
        DTR_LOGI("flag update info=0x%08X INFO+0x22=1", input.infoFormID);
        if (hooks.onInfoFlagUpdated) {
            hooks.onInfoFlagUpdated(input.infoFormID, 1);
        }
    }

    // 3. Quest runtime flag / stage processing (v1022 §2.2). Always entered
    // for a quest-linked topic so the flag/stage steps are not gated on the
    // presence of an INFO result script.
    if (input.questFormID != 0 && hooks.sampleQuestState) {
        bool running = false;
        bool completed = false;
        int32_t stage = input.stageBefore;
        hooks.sampleQuestState(input.questFormID, running, completed, stage);
        out.questStateSampled = true;
        out.questRunning = running;
        out.questCompleted = completed;
        out.stageAfter = stage;
        out.stageChanged =
            input.stageBefore >= 0 && stage != input.stageBefore;
        DTR_LOGI("quest state quest=0x%08X running=%d completed=%d "
                 "stage=%d->%d changed=%d",
                 input.questFormID, running ? 1 : 0, completed ? 1 : 0,
                 input.stageBefore, stage, out.stageChanged ? 1 : 0);
    }

    // 4. Journal / CNAM notification step (0x52ADF0 -> 0x6697A0 observer).
    if (hooks.onJournalStep) {
        hooks.onJournalStep(input.infoFormID, input.questFormID,
                            out.stageChanged, input.stageBefore,
                            out.stageAfter);
        out.journalStepRan = true;
    }

    return out;
}

}  // namespace dialogue
}  // namespace oblivion
