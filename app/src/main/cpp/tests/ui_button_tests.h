#pragma once

// UIButton press-state tests (#224.1).
//
// ui_button.cpp is compiled into the host suite with only the five
// TextRenderer symbols stubbed (tools/host_tests/stubs/host_text_renderer_stubs.cpp).
// These tests pin the press pipeline that the chargen tabs/Done rely on:
// TOUCH_DOWN inside the rect sets `pressed`, TOUCH_UP clears it, and a touch
// outside the rect never sets it.

#include <string>
#include <vector>

struct UIButtonTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class UIButtonTests {
public:
    bool runAllTests();
    const std::vector<UIButtonTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<UIButtonTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
