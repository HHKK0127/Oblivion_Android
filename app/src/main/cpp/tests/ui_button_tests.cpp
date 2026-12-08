#include "ui_button_tests.h"

#include "ui/ui_button.h"

void UIButtonTests::record(const std::string& name, bool passed,
                           const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int UIButtonTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int UIButtonTests::getFailCount() const {
    return static_cast<int>(results.size()) - getPassCount();
}

std::string UIButtonTests::getSummary() const {
    return "UIButtonTests: Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool UIButtonTests::runAllTests() {
    results.clear();

    // #224.1 acceptance: DOWN inside the rect sets pressed, UP clears it.
    {
        UIButton button("press");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setLabel("Done");
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        record("onTouchDown inside sets pressed",
               down && button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
        const bool up = button.onTouchUp(100.0f, 25.0f, 0);
        record("onTouchUp clears pressed",
               up && !button.isPressed(),
               std::string("up=") + (up ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // The same DOWN outside the rect must not latch a press (the renderer calls
    // onTouchDown for the row under the finger only, but the guard lives here).
    {
        UIButton button("outside");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        const bool down = button.onTouchDown(400.0f, 25.0f, 0);
        record("onTouchDown outside is ignored",
               !down && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    return getFailCount() == 0;
}
