#include "ui_widget_tests.h"

#include "ui/ui_slider.h"
#include "ui/ui_toggle.h"

static void UIWidgetTestResult_record(std::vector<UIWidgetTestResult>& results,
                                      const std::string& name, bool passed,
                                      const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

static int passCount(const std::vector<UIWidgetTestResult>& results) {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

static std::string summaryOf(const char* suite,
                             const std::vector<UIWidgetTestResult>& results) {
    const int pass = passCount(results);
    return std::string(suite) + ": Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(pass) +
           " | Fail: " + std::to_string(static_cast<int>(results.size()) - pass);
}

// ---------------------------------------------------------------------------
// UISlider
// ---------------------------------------------------------------------------

void UISliderTests::record(const std::string& name, bool passed,
                           const std::string& msg, float ms) {
    UIWidgetTestResult_record(results, name, passed, msg, ms);
}

int UISliderTests::getPassCount() const { return passCount(results); }
int UISliderTests::getFailCount() const {
    return static_cast<int>(results.size()) - getPassCount();
}
std::string UISliderTests::getSummary() const {
    return summaryOf("UISliderTests", results);
}

bool UISliderTests::runAllTests() {
    results.clear();

    // setValue clamps to the range on both ends.
    {
        UISlider slider("clamp");
        slider.setRange(0.0f, 1.0f, 0.04f, 0.1f);
        slider.setValue(-5.0f);
        const float low = slider.getValue();
        slider.setValue(5.0f);
        const float high = slider.getValue();
        record("setValue clamps to [min, max]",
               low == 0.0f && high == 1.0f,
               "low=" + std::to_string(low) + " high=" + std::to_string(high));
    }

    // setValue -> getValue round-trips inside the range.
    {
        UISlider slider("roundtrip");
        slider.setRange(0.0f, 10.0f, 0.5f, 1.0f);
        slider.setValue(3.5f);
        const float v = slider.getValue();
        record("setValue round-trips inside the range", v == 3.5f,
               "value=" + std::to_string(v));
    }

    // Repeated +1 steps increase monotonically until the max, then hold.
    {
        UISlider slider("step");
        slider.setRange(0.0f, 0.2f, 0.04f, 0.1f);
        slider.setValue(0.0f);
        float prev = slider.getValue();
        bool monotonic = true;
        for (int i = 0; i < 10; ++i) {
            slider.stepValue(1);
            const float now = slider.getValue();
            if (now < prev) monotonic = false;
            prev = now;
        }
        const float capped = slider.getValue();
        record("stepValue(+1) rises monotonically and caps at max",
               monotonic && capped == 0.2f,
               "capped=" + std::to_string(capped) +
                   " monotonic=" + (monotonic ? "true" : "false"));
    }

    // Repeated -1 steps bottom out at the min.
    {
        UISlider slider("stepdown");
        slider.setRange(0.0f, 1.0f, 0.04f, 0.1f);
        slider.setValue(0.05f);
        slider.stepValue(-1);
        slider.stepValue(-1);
        const float v = slider.getValue();
        record("stepValue(-1) clamps at min", v == 0.0f, "value=" + std::to_string(v));
    }

    // normalized() spans 0..1 and is 0 for a degenerate range.
    {
        UISlider slider("norm");
        slider.setRange(0.0f, 4.0f, 0.1f, 0.1f);
        slider.setValue(1.0f);
        const float quarter = slider.normalized();
        slider.setRange(2.0f, 2.0f, 0.1f, 0.1f);
        const float degenerate = slider.normalized();
        record("normalized() is (v-min)/(max-min) and 0 when degenerate",
               quarter == 0.25f && degenerate == 0.0f,
               "quarter=" + std::to_string(quarter) +
                   " degenerate=" + std::to_string(degenerate));
    }

    return getFailCount() == 0;
}

// ---------------------------------------------------------------------------
// UIToggle
// ---------------------------------------------------------------------------

void UIToggleTests::record(const std::string& name, bool passed,
                           const std::string& msg, float ms) {
    UIWidgetTestResult_record(results, name, passed, msg, ms);
}

int UIToggleTests::getPassCount() const { return passCount(results); }
int UIToggleTests::getFailCount() const {
    return static_cast<int>(results.size()) - getPassCount();
}
std::string UIToggleTests::getSummary() const {
    return summaryOf("UIToggleTests", results);
}

bool UIToggleTests::runAllTests() {
    results.clear();

    // setChecked -> isChecked round-trips both ways.
    {
        UIToggle toggle("roundtrip");
        toggle.setChecked(true);
        const bool on = toggle.isChecked();
        toggle.setChecked(false);
        const bool off = toggle.isChecked();
        record("setChecked round-trips", on && !off,
               std::string("on=") + (on ? "true" : "false") +
                   " off=" + (off ? "true" : "false"));
    }

    // toggleChecked flips the flag each call (the panel's tap handler calls it).
    {
        UIToggle toggle("invert");
        const bool start = toggle.isChecked();
        toggle.toggleChecked();
        const bool first = toggle.isChecked();
        toggle.toggleChecked();
        const bool second = toggle.isChecked();
        record("toggleChecked flips the flag each call",
               start == false && first == true && second == false,
               std::string("start=") + (start ? "true" : "false") +
                   " first=" + (first ? "true" : "false") +
                   " second=" + (second ? "true" : "false"));
    }

    return getFailCount() == 0;
}
