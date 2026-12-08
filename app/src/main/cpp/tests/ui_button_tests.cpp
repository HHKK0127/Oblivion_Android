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

    // Hover and press share the same row in chargen, so the press must win:
    // a hovered button still latches pressed on DOWN and releases on UP.
    {
        UIButton button("hover");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setHovered(true);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        const bool pressed = button.isPressed();
        const bool up = button.onTouchUp(100.0f, 25.0f, 0);
        record("hovered button still presses and releases",
               down && pressed && up && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (pressed ? "true" : "false") +
                   " up=" + (up ? "true" : "false") +
                   " after=" + (button.isPressed() ? "true" : "false"));
    }

    // Disabled buttons reject the gesture entirely.
    {
        UIButton button("disabled");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setEnabled(false);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        record("disabled button ignores DOWN",
               !down && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // Invisible buttons reject the gesture before the rect test.
    {
        UIButton button("invisible");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        button.setVisible(false);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        record("invisible button ignores DOWN",
               !down && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " pressed=" + (button.isPressed() ? "true" : "false"));
    }

    // A row that hides during the gesture (chargen tabs navigate on DOWN) must
    // still clear pressed when the UP arrives; otherwise the marker sticks.
    // onEvent's early return keeps only the TOUCH_UP branch for this case.
    {
        UIButton button("hidden-after-down");
        button.initialize();
        button.setPosition(0.0f, 0.0f);
        button.setSize(200.0f, 50.0f);
        const bool down = button.onTouchDown(100.0f, 25.0f, 0);
        const bool pressedBeforeHide = button.isPressed();
        button.setVisible(false);
        const bool up = button.onTouchUp(100.0f, 25.0f, 0);
        record("UP clears pressed after the button is hidden",
               down && pressedBeforeHide && !button.isPressed(),
               std::string("down=") + (down ? "true" : "false") +
                   " before=" + (pressedBeforeHide ? "true" : "false") +
                   " up=" + (up ? "true" : "false") +
                   " after=" + (button.isPressed() ? "true" : "false"));
    }

    return getFailCount() == 0;
}
