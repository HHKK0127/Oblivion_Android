#pragma once

#include <string>
#include <vector>

namespace oblivion {
namespace dialogue {

struct DialogueAiTestResult {
    std::string testName;
    bool passed = false;
    std::string message;
    float durationMs = 0.0f;
};

// Host tests for v1015 DIAL/INFO condition evaluation, the four conversation
// start paths, Topic_Resolve candidate generation, the 0x52F830 response chain
// and DialogMenu state transitions.
class DialogueAiTests {
public:
    DialogueAiTests() = default;

    bool runAllTests();
    const std::vector<DialogueAiTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    void testInfoCanUseEarlyExits();
    void testScriptRuntimeCondition();
    void testScriptRuntimeUnsupportedSkip();
    void testScriptRuntimeGlobalCompare();
    void testStartActivatePaths();
    void testStartAiPackagePaths();
    void testStartAutoGreeting();
    void testStartScriptPaths();
    void testTopicCandidatesAndConditions();
    void testTopicCandidatesDeferredAndStop();
    void testNpcDialogueCandidateQuery();
    void testConversationChainTcltSpeakerScript();
    void testConversationChainGoodbyeFallback();
    void testDialogMenuStateAndButtons();
    void testVerificationConsole();
    void testDialogueTopicResultScriptedFlow();
    void testDialogueTopicResultWithoutScript();
    void testDialogueTopicResultNegativeControls();

    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);

    std::vector<DialogueAiTestResult> results;
};

}  // namespace dialogue
}  // namespace oblivion
