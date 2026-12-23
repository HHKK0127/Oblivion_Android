#pragma once

#include <string>
#include <vector>
#include <memory>
#include <unordered_map>
#include <functional>
#include "../assets/esm_reader.h"
#include "../localization/localization_manager.h"

class QuestFlowController;

namespace oblivion {
namespace script {
class ScriptManager;
}
}  // namespace oblivion

/**
 * Dialogue Topic - A single conversation topic
 */
struct DialogueTopic {
    std::string topicId;           // Unique topic ID
    std::string topicText;         // Display text for topic
    std::string responseText;      // NPC response
    bool isQuest;                  // Is this a quest-related topic?

    // ESM linkage (for localization lookup)
    uint32_t infoFormID = 0;       // Originating INFO formID
        uint8_t soundResponseNumber = 0;  // 1-based response ordinal (TRDT[12])

    // Faction branching (ESM integration)
    uint32_t factionFormID = 0;    // Required faction to see this topic (0 = no requirement)
    int32_t factionRank = -1;      // Required faction rank (-1 = no requirement)

    DialogueTopic(const std::string& id, const std::string& text,
                  const std::string& response, bool quest = false)
        : topicId(id), topicText(text), responseText(response), isQuest(quest) {}
};

/**
 * Dialogue - Complete conversation with an NPC
 */
struct Dialogue {
    uint32_t npcId;                // NPC this dialogue belongs to
    std::string npcName;           // NPC name
    std::string greeting;          // Initial greeting
    std::vector<DialogueTopic> topics;  // Available topics
    bool isActive;                 // Is dialogue currently active?
    int selectedTopicIndex;        // Currently selected topic (-1 = none)

    // ESM data linkage
    uint32_t esmDialFormID = 0;    // Originating DIAL formID from ESM
    std::vector<uint32_t> npcFactionFormIDs;  // NPC's faction memberships (for branching)

    Dialogue()
        : npcId(0), isActive(false), selectedTopicIndex(-1) {}

    // Add dialogue topic
    void addTopic(const DialogueTopic& topic) {
        topics.push_back(topic);
    }

    // Get current selected topic
    DialogueTopic* getSelectedTopic() {
        if (selectedTopicIndex >= 0 && selectedTopicIndex < (int)topics.size()) {
            return &topics[selectedTopicIndex];
        }
        return nullptr;
    }

    // Select topic by index
    void selectTopic(int index) {
        if (index >= 0 && index < (int)topics.size()) {
            selectedTopicIndex = index;
        }
    }

    // End dialogue
    void end() {
        isActive = false;
        selectedTopicIndex = -1;
    }

    // Check if topic is available given NPC's faction memberships and ranks
    bool isTopicAvailable(int topicIndex,
                          const std::function<bool(uint32_t, int32_t)>& hasFactionRank) const {
        if (topicIndex < 0 || topicIndex >= (int)topics.size()) return false;
        const auto& topic = topics[topicIndex];
        if (topic.factionFormID == 0) return true;  // No faction requirement
        return hasFactionRank(topic.factionFormID, topic.factionRank);
    }
};

/**
 * Dialogue Manager - Manages all dialogues in the game
 */
class DialogueManager {
public:
    DialogueManager();
    ~DialogueManager();

    // Create dialogue for NPC
    std::shared_ptr<Dialogue> createDialogue(uint32_t npcId, const std::string& npcName,
                                            const std::string& greeting);

    // Get dialogue
    std::shared_ptr<Dialogue> getDialogue(uint32_t npcId);

    // #342: resolve candidate DIALs for a spawned NPC using the four condition
    // categories (NPC / race / faction / quest). Returns nullptr when no INFO
    // matches; callers must not open the first unrelated DIAL in that case.
    std::shared_ptr<Dialogue> resolveDialogueForNpc(
        uint32_t npcFormID, const std::string& npcName = std::string());

    void setQuestFlowController(QuestFlowController* controller) {
        m_questFlowController = controller;
    }

    // #354: wire the dialogue selection path to the INFO result script VM.
    void setScriptManager(oblivion::script::ScriptManager* scriptManager) {
        m_scriptManager = scriptManager;
    }

    // #354: process the selected topic's INFO result script and quest update
    // after the UI has selected it (v1015 §3.2/§4.3, v1022 §2.2/§2.3).
    void applySelectedTopicResult(uint32_t speakerFormID,
                                  uint32_t targetFormID = 0x00000014u);

    // Start dialogue
    bool startDialogue(uint32_t npcId);

    // End current dialogue
    void endCurrentDialogue();

    // Get current active dialogue
    std::shared_ptr<Dialogue> getCurrentDialogue() const { return currentDialogue; }

    // Adopt an already-created dialogue as the active conversation. The UI owns
    // the panel, so it hands the same object over instead of the manager
    // re-creating it (startDialogue would rebuild and lose the UI state).
    void setCurrentDialogue(const std::shared_ptr<Dialogue>& dialogue) {
        currentDialogue = dialogue;
    }

    // Select dialogue topic
    void selectTopic(int topicIndex);

    // Get response for current topic
    std::string getCurrentResponse() const;

    // Statistics
    size_t getDialogueCount() const { return dialogues.size(); }

    // Returns the FormID of one loaded dialogue tree (0 when none exist).
    // Used to open a dialogue when no matching spawned NPC can be found.
    uint32_t getFirstDialogueFormID() const;

    // Cleanup
    void clearDialogues();

    // ESM-driven dialogue loading
    // Loads dialogue trees from ESM DIAL/INFO records and attaches to NPCs
    // npcFactionLookup: function returning faction memberships for an NPC FormID
    // localization: optional JPWiki text source; when supplied, topic and
    //               response text are replaced with the localized strings.
    void loadDialoguesFromESM(const oblivion::ESMManager& esmMgr,
                              std::function<std::vector<uint32_t>(uint32_t)> npcFactionLookup = nullptr,
                              const LocalizationManager* localization = nullptr);

    // Faction-based topic filtering for current dialogue
    // Returns indices of topics available given NPC's factions
    std::vector<int> getAvailableTopics() const;

    // Set/get faction membership provider (for branching)
    using FactionRankProvider = std::function<bool(uint32_t, int32_t)>;
    void setFactionRankProvider(FactionRankProvider provider) { m_factionRankProvider = provider; }

    // Localization source used when loading dialogue from ESM
    void setLocalizationManager(const LocalizationManager* localization) {
        m_localization = localization;
    }

private:
    std::unordered_map<uint32_t, std::shared_ptr<Dialogue>> dialogues;  // NPC ID -> Dialogue
    std::shared_ptr<Dialogue> currentDialogue;  // Currently active dialogue
    FactionRankProvider m_factionRankProvider;  // Returns true if NPC has faction rank
    const LocalizationManager* m_localization = nullptr;  // Optional JPWiki text source
    const oblivion::ESMManager* m_esm = nullptr;  // Source DIAL/INFO records
    QuestFlowController* m_questFlowController = nullptr;  // Quest stage/state source
    oblivion::script::ScriptManager* m_scriptManager = nullptr;  // INFO result scripts
    // #354: INFO records by FormID (pointers stay valid while m_esm lives).
    std::unordered_map<uint32_t, const oblivion::InfoData*> m_infoByFormID;
    // Runtime INFO+0x22 (result script executed) flag per INFO FormID.
    std::unordered_map<uint32_t, uint8_t> m_infoResultScriptExecuted;

    const oblivion::InfoData* findInfoRecord(uint32_t infoFormID) const;
    void logDialogueStats() const;
};
