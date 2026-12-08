#pragma once

// UIComponent base-class tests (host suite; ui_component.cpp is already linked).
//
// These pin the behaviour the panel code relies on and that has bitten before:
// visibility toggling, the parent link being dropped by removeChild, and the
// rect test. ui_button.cpp covers the press pipeline; this covers the base.

#include <string>
#include <vector>

struct UIComponentTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class UIComponentTests {
public:
    bool runAllTests();
    const std::vector<UIComponentTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<UIComponentTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
