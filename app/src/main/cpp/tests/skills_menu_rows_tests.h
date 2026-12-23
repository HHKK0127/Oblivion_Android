#pragma once

#include <string>
#include <vector>

// Host test suite for the pure-logic SkillsMenu row model
// (ui/skills_menu_rows.h) and selection model (ui/skills_menu_selection.h).
// Canon: tmp/re/v678_skillsmenu_rows.md (row sets, traits, AV indices),
// tmp/re/v1031_skillsmenu_wizard.md §1 (the row template name mismatch and the
// primary + fallback decision), tmp/re/v692_classmenu_rows.md (required counts
// 1/2/7). No GL, no renderer, no assets.
class SkillsMenuRowsTests {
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
