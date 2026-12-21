#pragma once

// ============================================================================
// DIAL / INFO evaluation, conversation start paths and DialogMenu (v1015)
// ============================================================================
// Canonical pure-logic port of the v1015 confirmed paths:
//   §2   INFO condition evaluation 0x530830 -> 0x56A510 -> 0x56AC50 -> script
//        function table condfunc (entry+0x20, direct call, not SCDA dispatch)
//   §3   four conversation start systems: Activate, AI DialoguePackage,
//        auto greeting, script StartConversation
//   §4   candidate generation (0x52F010), response chain (0x52F830),
//        DialogMenu (0x59E680/0x59ED30/0x59EAA0/0x59EB90/0x59F010)
//
// Engine-facing side effects and values not pinned by v1015 are callbacks or
// caller inputs (documented at each struct), never guessed.

#include <cstdint>
#include <functional>
#include <random>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

#include "../game/condition_system.h"
#include "../script/script_functions.h"
#include "topic_resolver.h"

namespace oblivion {
namespace script {
class NativeScdaVm;
}
namespace dialogue {

// ----------------------------------------------------------------------------
// §2 INFO condition evaluation
// ----------------------------------------------------------------------------
struct InfoCanUseContext {
    bool referenceActorPresent = false; // 0x530830 param_3 != NULL
    uint32_t infoFormFlags = 0;         // INFO+0x08 Form flags (bit5 checked)
    uint8_t infoFlags = 0;              // INFO+0x25 (bit2 checked here)
    uint8_t resultScriptExecuted = 0;   // INFO+0x22
};

struct InfoCanUseResult {
    bool canUse = false;
    bool skipped = false;               // 0x56A510 outSkip
};

// 0x530830: early exits (null reference actor, Form flags bit5, bit2 &&
// +0x22 != 0), then 0x56A510 list evaluation. Empty list passes.
// Scope note (v1015 §2.2): the reference-actor condition lists at +0x50/+0x54
// and the 0x5308A5/0x5308BD branch selection are NOT modeled. This helper only
// evaluates the supplied INFO+0x18 list plus an optional secondary list.
// referenceActorFormId == 0 is treated as the null reference actor.
InfoCanUseResult evaluateInfoCanUse(
    const InfoCanUseContext& info,
    const std::vector<game::ConditionItem>& conditions,
    uint32_t referenceActorFormId,
    uint32_t compareTargetFormId,
    game::ConditionRuntime& runtime,
    const std::vector<game::ConditionItem>* secondaryConditions = nullptr);

// Minimal VM bridge for the condition function table (169 rows). A CTDA
// function index is looked up in game::kCondFunctions; when the row's name
// matches an implemented script::FunctionID the call is forwarded through
// ScriptFunctions (the same registry the native bridge uses). When a
// NativeScdaVm is supplied, a matching native opcode whose expression handler
// is registered on that VM is invoked through the VM's expression dispatch
// first, and globals read the VM's GLOB +0x24 table. Rows whose name has no
// FunctionID or whose handler is not registered return false, which the
// condition evaluator reports as skip. Coverage is deliberately limited to
// the 34 exact-name rows and the registered handlers; this is not a full VM.
class ScriptFunctionConditionRuntime : public game::ConditionRuntime {
public:
    using GlobalLookup = std::function<float(uint32_t)>;

    explicit ScriptFunctionConditionRuntime(
        script::ScriptFunctions& functions,
        GlobalLookup globalLookup = {},
        script::NativeScdaVm* vm = nullptr);

    bool query(uint16_t index, uint32_t subject, uint32_t param1,
               uint32_t param2, float& result) override;

    float global_value(uint32_t global_form_id) override;

    int successfulQueries() const { return successfulQueries_; }
    int unsupportedQueries() const { return unsupportedQueries_; }

    // Maps a padded condition-table name to an implemented FunctionID.
    static bool conditionNameToFunctionId(const char* name,
                                          script::FunctionID& out);

private:
    script::ScriptFunctions* functions_ = nullptr;
    GlobalLookup globalLookup_;
    script::NativeScdaVm* vm_ = nullptr;
    int successfulQueries_ = 0;
    int unsupportedQueries_ = 0;
};

// ----------------------------------------------------------------------------
// §2.3 NPC dialogue candidate query (NPC / race / faction / quest)
// ----------------------------------------------------------------------------
// Dialogue topics are DIAL records whose INFO children carry CTDA conditions.
// v1015 §2.1/§2.2 condition evaluation is reused through game::evaluate_list;
// this runtime supplies the four condition categories needed to pick candidate
// DIALs for a spawned NPC:
//   * NPC       GetIsID (72)
//   * race      GetIsRace (69), GetPCIsRace (130)
//   * faction   GetInFaction (71), GetFactionRank (73), GetPCInFaction (132)
//   * quest     GetStage (58), GetStageDone (59), GetQuestRunning (56)
// Conditions outside those rows are unsupported and fail conservatively
// (game::evaluate_list skip semantics). Global comparisons use globalValue
// when supplied, otherwise 0.
struct NpcDialogueQueryContext {
    uint32_t npcFormID = 0;
    uint32_t raceFormID = 0;
    std::vector<std::pair<uint32_t, int32_t>> factions;  // formID, rank
    uint32_t playerFormID = 0;
    uint32_t playerRaceFormID = 0;
    std::vector<std::pair<uint32_t, int32_t>> playerFactions;  // formID, rank
    std::function<float(uint32_t)> globalValue;
    std::function<bool(uint32_t)> isQuestRunning;
    std::function<int32_t(uint32_t)> questStage;
    std::function<bool(uint32_t, int32_t)> isStageDone;
};

struct NpcDialogueInfoInput {
    uint32_t infoFormID = 0;
    std::string responseText;
    uint8_t infoFlags = 0;
    uint8_t responseNumber = 0;
    uint32_t questFormID = 0;
    std::vector<game::ConditionItem> conditions;
};

struct NpcDialogueTopicInput {
    uint32_t dialFormID = 0;
    std::string editorID;
    std::string fullName;
    uint8_t dialogType = 0;  // 0 = Topic
    std::vector<uint32_t> questFormIDs;
    std::vector<NpcDialogueInfoInput> infos;
};

struct NpcDialogueMatch {
    size_t topicIndex = 0;
    size_t infoIndex = 0;
};

struct NpcDialogueQueryResult {
    // One entry per candidate DIAL (first passing INFO in native scan order).
    std::vector<NpcDialogueMatch> matches;
    bool matched() const { return !matches.empty(); }
};

// Evaluate one INFO condition list against the supplied NPC context.
bool evaluateNpcDialogueInfoConditions(
    const std::vector<game::ConditionItem>& conditions,
    const NpcDialogueQueryContext& context);

// Candidate DIAL list. Only dialogType 0 (Topic) records are considered. A
// DIAL is a candidate when at least one INFO condition list passes. An empty
// result means the caller must NOT open a dialogue (no fallback DIAL).
NpcDialogueQueryResult matchNpcDialogueCandidates(
    const std::vector<NpcDialogueTopicInput>& topics,
    const NpcDialogueQueryContext& context);

// ----------------------------------------------------------------------------
// §3.1 Activate -> 0x57AB00 -> 0x59ED30 (DialogMenu 0x3F1)
// ----------------------------------------------------------------------------
struct ActivateStartInput {
    bool targetProcessPresent = false;  // 0x5246D4
    int targetProcessState = 0;         // vtable+0x36c; 9 takes 0x525030
    bool dialogueAvailable = false;     // 0x582160(0,1): +0x1c && +0x68 != 0
    float uiValueFae = 0.0f;            // 0x588BD0(0xfae) == 0.0 required
    bool menuExists = false;            // GetMenuById(0x3F1)
    bool menuInitSucceeds = true;       // 0x59D8A0
};

struct ActivateStartPlan {
    bool started = false;
    bool state9Branch = false;          // 0x525030 not described by v1015
    bool actorFlag112Set = false;       // actor+0x112 = 1
    bool endedCurrentPackage = false;   // 0x5EAE70
    bool playerVtable234Called = false; // player vtable +0x234(1)
    bool actorVtable2F4Called = false;  // actor vtable +0x2F4(player,1,0)
    bool menuRequested = false;
    bool menuCreated = false;           // 0x590420
    bool menuInitOk = false;            // 0x59D8A0
    uint32_t menuId = 0x3F1;
    std::string menuXmlPath;            // Data\Menus\Dialog\dialog_menu.xml
    std::string errorMessage;
};
ActivateStartPlan planActivateConversationStart(const ActivateStartInput& input);

// ----------------------------------------------------------------------------
// §3.2 AI DialoguePackage 0x60EEE0 -> 0x6B7420 -> 0x52F830
// ----------------------------------------------------------------------------
struct AiDialogueStartInput {
    bool gate659A00FirstZero = false;   // first 0x659A00 call returns 0
    bool gate659A00SecondZero = false;  // second 0x659A00 call returns 0
    int targetVtable18C = 0;            // must be 0, 4 or 9
    bool targetIsPlayer = false;        // only non-player targets proceed
    bool topicProvided = false;         // param_4 != 0
    uint32_t requestedTopicFormID = 0;
    bool helloDialogExists = true;      // DIAL 0xD2 lookup
};
struct AiDialogueStartPlan {
    bool started = false;
    bool createdDialoguePackage = false; // 0x625D80 runtime package
    uint8_t dialoguePackageType = 0x12;  // 0x5661E0 SetType
    uint32_t packageFlagsAfterOr6 = 6;   // +0x1C |= 6
    bool setOnActorProcess = false;      // 0x5F1590
    bool ranResponseChain = false;       // 0x6B7420 -> 0x52F830
    uint32_t initialTopicFormID = 0;     // 0xD2 HELLO when unset
    bool usedGoodbyeFallback = false;    // 0xD4 fallback (chain)
    std::string errorMessage;
};
AiDialogueStartPlan planAiDialoguePackageStart(const AiDialogueStartInput& input);

// ----------------------------------------------------------------------------
// §3.3 auto greeting (fAIMinGreetingDistance)
// ----------------------------------------------------------------------------
enum class AutoGreetingVariant : uint8_t {
    AiGreetingDistanceDoubled = 0, // 0x62A0E0 (2 * fAIMinGreetingDistance)
    GreetingSingleDistance = 1,    // 0x603CA0
    NameGreetingDistanceDoubled = 2 // 0x62A660 (2 * fAIMinGreetingDistance)
};
struct AutoGreetingInput {
    AutoGreetingVariant variant = AutoGreetingVariant::AiGreetingDistanceDoubled;
    float distance = 0.0f;              // 0x4D7E90 / caller distance
    float fAIMinGreetingDistance = 150.0f; // GMST 0xB36AD8 default 150.0
    bool extraGate = true;              // 0x6605A0==0 / 0x579400 true
};
struct AutoGreetingResult {
    bool distanceCheckPassed = false;
    bool extraGatePassed = false;
    bool greet = false;
    bool usedDoubleDistance = false;
    float threshold = 0.0f;
    uint32_t variantVA = 0;
    uint32_t actionVA = 0; // 0x57ACC0 / 0 (not named) / 0x98208B
};
AutoGreetingResult evaluateAutoGreeting(const AutoGreetingInput& input);

// ----------------------------------------------------------------------------
// §3.4 script StartConversation 0x1056 -> 0x50AE10 -> 0x5F1590
// ----------------------------------------------------------------------------
struct ScriptStartConversationInput {
    bool argumentGatePassed = false;       // 0x4FAE80
    bool speakerFormFlagsBit11 = false;    // actor Form flags bit11
    bool targetFormFlagsBit11 = false;
    int targetVtable18C = 0;               // 9 fails at 0x50AEC3
    bool targetVtable2F4Accepted = false;  // 0x50AEEE vtable+0x2F4
    bool targetIsPlayer = false;
    bool selfEqualsTarget = false;
    bool hasExistingPackageBit11 = false;
    bool existingPackageEndCheckTrue = false; // 0x5660A0 true
    bool targetPackageFound = false;       // 0x5E0380
};
struct ScriptStartConversationPlan {
    bool started = false;
    bool oldPackageBit11Ended = false;     // 0x5660A0 path
    bool forcedPackageSwitch = false;      // 0x5F1590
    bool processVtable188Called = false;
    std::string errorMessage;
};
ScriptStartConversationPlan planScriptStartConversation(
    const ScriptStartConversationInput& input);

// ----------------------------------------------------------------------------
// §4.1 candidate generation per quest group (0x52F010)
// ----------------------------------------------------------------------------
struct InfoCandidateView {
    uint32_t infoFormID = 0;
    uint32_t formFlags = 0;             // INFO+0x08
    uint8_t infoFlags = 0;              // INFO+0x25 (bit0/1/2/3/4/5)
    uint8_t nextSpeaker = 0;            // INFO+0x24
    uint8_t resultScriptExecuted = 0;   // INFO+0x22 (mutable: bit4 path sets 1)
    std::vector<game::ConditionItem> conditions;
    std::vector<uint32_t> tclt;         // TCLT choices (DIAL FormIDs)
    uint32_t resultScriptFormID = 0;
    std::string responseText;           // NAM1
};
struct QuestGroupView {
    uint32_t questFormID = 0;
    bool questRunning = false;          // TESQuest+0x3c bit0
    std::vector<InfoCandidateView> infos;
};
struct TopicResolveView {
    uint32_t dialFormID = 0;
    uint32_t dialFormFlags = 0;         // DIAL+0x08 (bit5 disables)
    uint8_t conversationType = 0;       // DIAL+0x24
    bool recursionGuard = false;
    bool allowRecursivePass = false;
    std::vector<QuestGroupView> groups;
    // Scope note (v1015 §4.1, 確定(命令)): the following confirmed filters are
    // NOT implemented because v1015 does not state their field-by-field rules:
    //  - 0x52F1A3-0x52F1F5: INFO+0x30 (TCLF side) previous-info/reference
    //    match filter (TCLF entries are not carried here).
    //  - 0x52F206-0x52F23A: additional match filter using INFO+0x30 element
    //    +0xC and TESQuest+0x3c bit4.
    // Also not modeled: reference-actor condition lists +0x50/+0x54 used by
    // 0x5308A5/0x5308BD. Callers must not assume those filters ran.
};

struct ResolvedInfoCandidate {
    bool found = false;
    size_t groupIndex = 0;
    size_t infoIndex = 0;
    int deferredCount = 0;
    bool priorityStopTriggered = false;
    bool usedRecursion = false;
};
ResolvedInfoCandidate resolveTopicInfoCandidates(
    TopicResolveView& topic, uint32_t referenceActorFormId,
    uint32_t compareTargetFormId, game::ConditionRuntime& runtime,
    TopicResolver& resolver);

// ----------------------------------------------------------------------------
// §3.2 / §4.3 response chain (0x52F830) - TCLT, speaker swap, result script
// ----------------------------------------------------------------------------
struct ConversationCallbacks {
    // 0x531470 -> 0x4FBE00. Optional; an empty callback counts as handled.
    std::function<bool(const InfoCandidateView&)> runResultScript;
    // 0x5314C8 vtable+0x40(0x10000000) when INFO+0x25 bit4 is clear.
    std::function<void(const InfoCandidateView&, uint32_t)> onInfoVtable40;
};
struct ConversationResponse {
    uint32_t infoFormID = 0;
    uint32_t topicFormID = 0;
    std::string responseText;
    uint32_t speakerFormID = 0;
    uint32_t listenerFormID = 0;
    bool resultScriptRan = false;
    bool resultScriptReturnedFalse = false;
    bool resultScriptByte22Set = false; // INFO+0x22 = 1 path
    bool infoVtable40Called = false;    // vtable+0x40(0x10000000)
};
struct ConversationChainResult {
    bool started = false;
    bool noResponseFailure = false;
    bool usedGoodbyeFallback = false;
    uint32_t initialTopicFormID = 0;
    uint32_t finalTopicFormID = 0;
    uint32_t finalSpeakerFormID = 0;
    uint32_t finalListenerFormID = 0;
    int iterations = 0;
    std::vector<ConversationResponse> responses;
    std::vector<std::string> debugLog;
};

// Runs 0x52F830 over the topics registered with addTopic.
class ConversationChainSession {
public:
    ConversationChainSession();
    ~ConversationChainSession() = default;

    void setSeed(uint32_t seed);
    void addTopic(TopicResolveView topic);
    const TopicResolveView* findTopic(uint32_t dialFormID) const;
    TopicResolveView* findTopic(uint32_t dialFormID);

    ConversationChainResult run(uint32_t initialTopicFormID,
                                uint32_t speakerFormID,
                                uint32_t listenerFormID,
                                uint32_t referenceActorFormId,
                                uint32_t compareTargetFormId,
                                game::ConditionRuntime& runtime,
                                const ConversationCallbacks& callbacks = {});

private:
    std::unordered_map<uint32_t, TopicResolveView> topics_;
    TopicResolver resolver_;
    std::mt19937 rng_;
};

// ----------------------------------------------------------------------------
// §4.2 / §4.3 DialogMenu 0x3F1 (0x59ED30 / 0x59E680 / 0x59EAA0 / 0x59F010)
// ----------------------------------------------------------------------------
struct DialogMenuRow {
    uint32_t infoFormID = 0;
    uint32_t topicFormID = 0;
    std::string text;
    bool infoChoiceBit0 = false;        // row INFO+0x25 bit0
};
struct DialogMenuState {
    bool exists = false;
    bool created = false;               // GetMenuById(0x3F1) was absent
    uint32_t menuId = 0x3F1;
    uint32_t partnerFormID = 0;         // menu+0x18
    std::string createdXmlPath;         // 0x590420 argument
    bool initOk = false;                // 0x59D8A0
    std::vector<DialogMenuRow> rows;
    int selectedRow = -1;
    std::string textBoxText;
    bool textBoxVisible = true;
    int menuFlags80 = 0;                // menu+0x80
    float menuValue84 = 0.0f;           // menu+0x84
    float subtitleAlphaFA1 = 1.0f;      // 0xFA1 trait value
    bool dialogueSubtitles = false;     // bDialogueSubtitles 0xB13200
    bool menuFlag88 = false;            // menu+0x88
    uint32_t globalB3B294 = 0;          // selected INFO on bit0 row click
    bool persuasionOpened = false;      // 0xFDD fallback
    int globalB131F8 = 0;               // button 9 success marker
    bool visible = true;
    std::string errorMessage;
};

DialogMenuState openDialogMenu(uint32_t partnerFormID,
                               std::vector<DialogMenuRow> rows,
                               bool menuExists,
                               bool menuInitSucceeds);

void showDialogResponse(DialogMenuState& state, const std::string& text,
                        bool hasText);
void rebuildDialogMenu(DialogMenuState& state, const std::string& responseText,
                       bool hasResponseText);
void selectDialogMenuRow(DialogMenuState& state, int row);

struct SelectedTopicResolution {
    bool found = false;
    uint32_t infoFormID = 0;
    uint32_t topicFormID = 0;
    std::string text;
    bool infoChoiceBit0 = false;
};
struct DialogButtonCallbacks {
    std::function<void()> call5EF930;       // button 4
    std::function<SelectedTopicResolution()> resolveSelectedTopic; // 0x52ED50(5,0)->0x52F790
    std::function<void()> openPersuasionMenu; // 0xFDD
};
struct DialogButtonResult {
    int id = 0;
    bool handled = false;
    bool rebuilt = false;
    bool openedPersuasion = false;
    bool responseShown = false;
    bool fallbackFDD = false;
    bool menuFlag88Set = false;
    uint32_t selectedInfoFormID = 0;
    std::string text;
};
DialogButtonResult handleDialogMenuButton(
    int id, DialogMenuState& state,
    const DialogButtonCallbacks& callbacks = {});

// Verification-only console entry (port addition; the original console table
// has no such command). Exercises the four start plans, auto greeting and the
// DialogMenu button handler with deterministic inputs so the v1015 logic is
// reachable from the in-game debug console without engine state bindings.
std::string runDialogueAiVerificationConsole(const std::string& commandLine);

}  // namespace dialogue
}  // namespace oblivion
