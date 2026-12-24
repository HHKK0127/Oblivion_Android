#pragma once

#include <string>
#include <vector>

// Host test suite for the #9 stage 7a SkillsMenu panel component
// (ui/skills_menu_panel.{h,cpp}). Host-links skills_menu_panel.cpp (it is in
// tools/host_tests/run_host_tests.sh SOURCES) and exercises the GL-free parts:
// the row-model delegation to the stage 6 controller, the caller-supplied label
// provider, pane-local tap routing and the stage-4 row hit-test. render() is not
// called (no GL on the host).
class SkillsMenuPanelTests {
public:
    bool runAllTests();
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    struct Result {
        std::string name;
        bool passed;
        std::string message;
    };

    std::vector<Result> results;

    void record(const std::string& name, bool passed,
                const std::string& message = {});
};
