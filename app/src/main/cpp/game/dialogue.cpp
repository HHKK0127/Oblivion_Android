#include "dialogue.h"
#include "../dialogue/dialogue_ai_canon.h"
#include "../dialogue/dialogue_topic_result.h"
#include "../quest/quest_flow_controller.h"
#include "../script/script_manager.h"
#include <android/log.h>
#include <cstring>

#define LOG_TAG "DialogueManager"
#ifdef ENABLE_DEBUG_LOGS
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#else
#define LOGD(...) do {} while(0)
#endif
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

DialogueManager::DialogueManager()
    : currentDialogue(nullptr), m_factionRankProvider(nullptr) {
    LOGD("DialogueManager created");
}

DialogueManager::~DialogueManager() {
    clearDialogues();
    LOGD("DialogueManager destroyed");
}

std::shared_ptr<Dialogue> DialogueManager::createDialogue(uint32_t npcId,
                                                         const std::string& npcName,
                                                         const std::string& greeting) {
    if (dialogues.find(npcId) != dialogues.end()) {
        LOGE("Dialogue already exists for NPC: %u", npcId);
        return nullptr;
    }

    auto dialogue = std::make_shared<Dialogue>();
    dialogue->npcId = npcId;
    dialogue->npcName = npcName;
    dialogue->greeting = greeting;

    dialogues[npcId] = dialogue;

        return dialogue;
}

std::shared_ptr<Dialogue> DialogueManager::getDialogue(uint32_t npcId) {
    auto it = dialogues.find(npcId);
    if (it != dialogues.end()) {
        return it->second;
    }
    return nullptr;
}

namespace {

game::ConditionItem toConditionItem(const QuestCondition& source) {
    game::ConditionItem item;
    item.flag = source.flags;
    std::memcpy(&item.comparison_value, &source.comparisonValue,
                sizeof(item.comparison_value));
    item.function_index = source.functionIndex;
    item.param1 = source.param1;
    item.param2 = source.param2;
    return item;
}

}  // namespace

std::shared_ptr<Dialogue> DialogueManager::resolveDialogueForNpc(
    uint32_t npcFormID, const std::string& npcName) {
    if (!m_esm || npcFormID == 0) return nullptr;
    const oblivion::NPCData* npcData = m_esm->findNPC(npcFormID);
    if (!npcData) return nullptr;

    oblivion::dialogue::NpcDialogueQueryContext ctx;
    ctx.npcFormID = npcFormID;
    ctx.raceFormID = npcData->raceID;
    if (!npcData->factions.empty()) {
        for (const auto& entry : npcData->factions) {
            ctx.factions.emplace_back(entry.factionFormID,
                                      static_cast<int32_t>(entry.rank));
        }
    } else if (npcData->factionID != 0) {
        ctx.factions.emplace_back(npcData->factionID, 0);
    }
    if (m_questFlowController) {
        ctx.isQuestRunning = [this](uint32_t questFormID) {
            return m_questFlowController->isQuestRunning(questFormID);
        };
        ctx.questStage = [this](uint32_t questFormID) {
            return m_questFlowController->getCurrentStage(questFormID);
        };
        ctx.isStageDone = [this](uint32_t questFormID, int32_t stage) {
            const QuestStageManager* stages =
                m_questFlowController->getStageManager();
            return stages && stages->isStageDone(questFormID, stage);
        };
    }

    std::vector<oblivion::dialogue::NpcDialogueTopicInput> topics;
    const auto& dialogs = m_esm->getAllDialogs();
    topics.reserve(dialogs.size());
    for (const auto& dia : dialogs) {
        if (dia.formID == 0 || dia.dialogType != 0) continue;
        oblivion::dialogue::NpcDialogueTopicInput topic;
        topic.dialFormID = dia.formID;
        topic.editorID = dia.editorID;
        topic.fullName = dia.fullName;
        topic.dialogType = dia.dialogType;
        topic.questFormIDs = dia.questFormIDs;
        topic.infos.reserve(dia.infos.size());
        for (const auto& info : dia.infos) {
            oblivion::dialogue::NpcDialogueInfoInput input;
            input.infoFormID = info.formID;
            input.responseText = info.responseText;
            input.infoFlags = info.infoFlags;
            input.responseNumber = info.responseNumber;
            input.questFormID = info.questFormID;
            input.conditions.reserve(info.conditions.size());
            for (const auto& condition : info.conditions) {
                input.conditions.push_back(toConditionItem(condition));
            }
            topic.infos.push_back(std::move(input));
        }
        topics.push_back(std::move(topic));
    }

    const oblivion::dialogue::NpcDialogueQueryResult matched =
        oblivion::dialogue::matchNpcDialogueCandidates(topics, ctx);
    if (!matched.matched()) {
        LOGI("resolveDialogueForNpc: NPC 0x%08X has no matching DIAL",
             npcFormID);
        return nullptr;
    }

    auto result = std::make_shared<Dialogue>();
    result->npcId = npcFormID;
    if (!npcName.empty()) {
        result->npcName = npcName;
    } else if (!npcData->fullName.empty()) {
        result->npcName = npcData->fullName;
    } else {
        result->npcName = npcData->editorID;
    }

    bool hasGreeting = false;
    for (const auto& match : matched.matches) {
        const oblivion::dialogue::NpcDialogueTopicInput& topic = topics[match.topicIndex];
        const oblivion::dialogue::NpcDialogueInfoInput& info = topic.infos[match.infoIndex];
        if (topic.dialFormID == 0x000000C8) {  // GREETING
            if (!hasGreeting) {
                result->greeting = info.responseText;
                hasGreeting = true;
            }
            continue;
        }
        std::string topicText =
            topic.fullName.empty() ? topic.editorID : topic.fullName;
        if (m_localization && !topicText.empty()) {
            topicText = m_localization->getDialogText(topic.dialFormID, topicText);
        }
        std::string responseText = info.responseText;
        if (m_localization) {
            responseText =
                m_localization->getInfoText(info.infoFormID, responseText);
        }
        const std::string topicId =
            topic.editorID.empty() ? topicText : topic.editorID;
        DialogueTopic dialogueTopic(topicId, topicText, responseText,
                                    info.questFormID != 0);
        dialogueTopic.infoFormID = info.infoFormID;
        dialogueTopic.soundResponseNumber = info.responseNumber;
        result->addTopic(dialogueTopic);
    }
    if (!hasGreeting && !result->topics.empty()) {
        result->greeting = result->topics.front().responseText;
    }

    LOGI("resolveDialogueForNpc: NPC 0x%08X '%s' matched=%zu topics=%zu "
         "greeting=%s",
         npcFormID, result->npcName.c_str(), matched.matches.size(),
         result->topics.size(), result->greeting.c_str());
    return result;
}

uint32_t DialogueManager::getFirstDialogueFormID() const {
    if (dialogues.empty()) {
        return 0;
    }
    return dialogues.begin()->first;
}

bool DialogueManager::startDialogue(uint32_t npcId) {
    auto dialogue = getDialogue(npcId);
    if (!dialogue) {
        LOGE("No dialogue found for NPC: %u", npcId);
        return false;
    }

    if (currentDialogue != nullptr) {
        endCurrentDialogue();
    }

    currentDialogue = dialogue;
    dialogue->isActive = true;
    dialogue->selectedTopicIndex = -1;

    LOGD("Dialogue started with %s: \"%s\"", dialogue->npcName.c_str(), dialogue->greeting.c_str());
    return true;
}

void DialogueManager::endCurrentDialogue() {
    if (currentDialogue) {
        LOGD("Dialogue ended with %s", currentDialogue->npcName.c_str());
        currentDialogue->end();
        currentDialogue = nullptr;
    }
}

void DialogueManager::selectTopic(int topicIndex) {
    if (!currentDialogue) {
        LOGD("No active dialogue to select topic from");
        return;
    }

    if (topicIndex >= 0 && topicIndex < (int)currentDialogue->topics.size()) {
        currentDialogue->selectTopic(topicIndex);
        LOGD("Selected topic %d: %s", topicIndex,
             currentDialogue->topics[topicIndex].topicText.c_str());
    } else {
        LOGE("Invalid topic index: %d", topicIndex);
    }
}

std::string DialogueManager::getCurrentResponse() const {
    if (!currentDialogue) {
        return "";
    }

    auto topic = currentDialogue->getSelectedTopic();
    if (topic) {
        return topic->responseText;
    }
    return "";
}

void DialogueManager::clearDialogues() {
    endCurrentDialogue();
    dialogues.clear();
    LOGD("All dialogues cleared");
}

void DialogueManager::loadDialoguesFromESM(const oblivion::ESMManager& esmMgr,
                                          std::function<std::vector<uint32_t>(uint32_t)> npcFactionLookup,
                                          const LocalizationManager* localization) {
    if (!localization) {
        localization = m_localization;
    }
    m_esm = &esmMgr;
    // #354: index INFO records so a selected topic can resolve its result
    // script, INFO+0x25 flags and QSTI quest link.
    m_infoByFormID.clear();
    const auto& esmDialogs = esmMgr.getAllDialogs();
    for (const auto& dia : esmDialogs) {
        for (const auto& info : dia.infos) {
            if (info.formID != 0) m_infoByFormID[info.formID] = &info;
        }
    }
    size_t loaded = 0;
    size_t topicCount = 0;
    size_t factionGated = 0;
    size_t localized = 0;

    for (const auto& dia : esmDialogs) {
        if (dia.formID == 0) continue;

        // Use DIAL formID as synthetic NPC ID for dialogue lookup
        uint32_t npcId = dia.formID;

        std::string dialName = dia.fullName;
        if (localization) {
            dialName = localization->getDialogText(dia.formID, dialName);
        }

        auto dialogue = createDialogue(npcId, dialName, dialName);
        dialogue->esmDialFormID = dia.formID;

        // Attach NPC faction memberships (for branching)
        if (npcFactionLookup) {
            dialogue->npcFactionFormIDs = npcFactionLookup(dia.formID);
        }

        // Convert INFO records to DialogueTopics with faction branching
        for (const auto& info : dia.infos) {
            // NAM2 is an acting direction, not player-facing text, so the topic
            // label falls back to the editor ID.
            std::string topicText = info.editorID;
            std::string responseText = info.responseText;

            if (localization) {
                const std::string localizedResponse =
                    localization->getInfoText(info.formID, responseText);
                if (localizedResponse != responseText) {
                    responseText = localizedResponse;
                    ++localized;
                }
            }

            DialogueTopic topic(info.editorID, topicText, responseText, info.questFormID != 0);
            topic.infoFormID = info.formID;
                        topic.soundResponseNumber = info.responseNumber;
                        topic.factionFormID = info.factionFormID;
                        topic.factionRank = info.factionRank;

            if (info.factionFormID != 0) {
                ++factionGated;
            }

            dialogue->addTopic(topic);
            ++topicCount;
        }

        ++loaded;
    }

    LOGI("DialogueManager: Loaded %zu dialogues, %zu topics, %zu faction-gated, %zu localized from ESM",
         loaded, topicCount, factionGated, localized);
}

const oblivion::InfoData* DialogueManager::findInfoRecord(
    uint32_t infoFormID) const {
    if (infoFormID == 0) return nullptr;
    auto it = m_infoByFormID.find(infoFormID);
    if (it != m_infoByFormID.end()) return it->second;
    if (!m_esm) return nullptr;
    for (const auto& dia : m_esm->getAllDialogs()) {
        for (const auto& info : dia.infos) {
            if (info.formID == infoFormID) return &info;
        }
    }
    return nullptr;
}

void DialogueManager::applySelectedTopicResult(uint32_t speakerFormID,
                                               uint32_t targetFormID) {
    if (!currentDialogue) {
        LOGW("applySelectedTopicResult: no active dialogue");
        return;
    }
    DialogueTopic* topic = currentDialogue->getSelectedTopic();
    if (!topic) {
        LOGW("applySelectedTopicResult: no selected topic");
        return;
    }

    const oblivion::InfoData* info = findInfoRecord(topic->infoFormID);
    oblivion::dialogue::DialogueTopicResultInput input;
    input.infoFormID = topic->infoFormID;
    input.questFormID = info ? info->questFormID : 0;
    input.infoFlags = info ? info->infoFlags : 0;
    input.resultScript = info ? &info->resultScript : nullptr;
    input.resultScriptExecuted = &m_infoResultScriptExecuted[topic->infoFormID];
    input.stageBefore =
        (m_questFlowController && input.questFormID != 0)
            ? m_questFlowController->getCurrentStage(input.questFormID)
            : -1;
    if (!info) {
        LOGW("applySelectedTopicResult: INFO 0x%08X not in ESM "
             "(result script/flags unavailable)",
             topic->infoFormID);
    }

    const uint32_t selfRef =
        speakerFormID != 0 ? speakerFormID : currentDialogue->npcId;
    const uint32_t targetRef = targetFormID;
    oblivion::dialogue::DialogueTopicResultHooks hooks;
    hooks.runResultScript =
        [this, selfRef, targetRef](const oblivion::script::ScriptData& script) {
            if (!m_scriptManager) {
                LOGW("applySelectedTopicResult: ScriptManager not set");
                return false;
            }
            return m_scriptManager->runResultScript(script, selfRef, targetRef);
        };
    hooks.onInfoFlagUpdated = [](uint32_t infoFormID, uint8_t flag) {
        LOGI("DialogueTopicResult: INFO+0x22=0x%02X info=0x%08X "
             "vtable+0x40(0x10000000)",
             flag, infoFormID);
    };
    hooks.sampleQuestState =
        [this](uint32_t questFormID, bool& running, bool& completed,
               int32_t& stage) {
            if (!m_questFlowController) {
                running = false;
                completed = false;
                stage = -1;
                return;
            }
            running = m_questFlowController->isQuestRunning(questFormID);
            completed = m_questFlowController->isQuestCompleted(questFormID);
            stage = m_questFlowController->getCurrentStage(questFormID);
        };
    hooks.onJournalStep = [](uint32_t infoFormID, uint32_t questFormID,
                             bool stageChanged, int32_t before,
                             int32_t after) {
        LOGI("DialogueTopicResult: journal step info=0x%08X quest=0x%08X "
             "stage=%d->%d changed=%d",
             infoFormID, questFormID, before, after, stageChanged ? 1 : 0);
    };

    const oblivion::dialogue::DialogueTopicResultOutcome outcome =
        oblivion::dialogue::applyDialogueTopicResult(input, hooks);
    LOGI("DialogueTopicResult: done info=0x%08X script=%d/%d flag=%d "
         "stage=%d->%d journal_step=%d",
         input.infoFormID, outcome.resultScriptRan ? 1 : 0,
         outcome.resultScriptSucceeded ? 1 : 0,
         outcome.infoFlagUpdated ? 1 : 0, outcome.stageBefore,
         outcome.stageAfter, outcome.journalStepRan ? 1 : 0);
}

std::vector<int> DialogueManager::getAvailableTopics() const {
    std::vector<int> result;
    if (!currentDialogue) return result;

    for (int i = 0; i < static_cast<int>(currentDialogue->topics.size()); ++i) {
        if (!m_factionRankProvider) {
            result.push_back(i);
            continue;
        }

        if (currentDialogue->isTopicAvailable(i, m_factionRankProvider)) {
            result.push_back(i);
        }
    }

    LOGD("Dialogue: %zu / %zu topics available after faction filtering",
         result.size(), currentDialogue->topics.size());
    return result;
}

void DialogueManager::logDialogueStats() const {
    LOGD("===== Dialogue Statistics =====");
    LOGD("Total NPCs with dialogue: %zu", dialogues.size());

    if (currentDialogue) {
        LOGD("Current Dialogue: %s", currentDialogue->npcName.c_str());
        LOGD("  Greeting: \"%s\"", currentDialogue->greeting.c_str());
        LOGD("  Topics: %zu", currentDialogue->topics.size());

        for (size_t i = 0; i < currentDialogue->topics.size(); ++i) {
            const auto& topic = currentDialogue->topics[i];
            LOGD("    %zu. %s %s", i, topic.topicText.c_str(),
                 topic.isQuest ? "[QUEST]" : "");
        }
    } else {
        LOGD("No active dialogue");
    }

    LOGD("================================");
}
