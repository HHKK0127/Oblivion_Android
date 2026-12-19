#pragma once

#include <string>
#include <vector>

namespace ai {

struct PackStateMachineTestResult {
    std::string testName;
    bool passed = false;
    std::string message;
    float durationMs = 0.0f;
};

// Host tests for v1015 §5 PACK type 0..11 classification, action rows/handlers
// and the HighProcess +0x11D state machine.
class PackStateMachineTests {
public:
    PackStateMachineTests() = default;

    bool runAllTests();
    const std::vector<PackStateMachineTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    void testState0Completions();
    void testClassifyTypes0To11();
    void testTypeHandlerVAs();
    void testActionRowsAndHandlers();
    void testState0Transitions();
    void testAngleAndPostStateTransitions();
    void testAction22GuardsAndNormalization();
    void testAction23And24();
    void testPlanPackageActionRow();
    void testStateMetadata();

    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);

    std::vector<PackStateMachineTestResult> results;
};

}  // namespace ai
