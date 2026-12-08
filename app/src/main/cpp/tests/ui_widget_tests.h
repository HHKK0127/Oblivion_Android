#pragma once

// UISlider / UIToggle tests (host suite; both are already linked).
//
// Both widgets are renderer-free value holders: the chargen panel drives their
// value from touch and passes the result in, so what is pinned here is the value
// algebra (clamping, stepping, the checked flag), not a touch pipeline.

#include <string>
#include <vector>

struct UIWidgetTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class UISliderTests {
public:
    bool runAllTests();
    const std::vector<UIWidgetTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<UIWidgetTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};

class UIToggleTests {
public:
    bool runAllTests();
    const std::vector<UIWidgetTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<UIWidgetTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
