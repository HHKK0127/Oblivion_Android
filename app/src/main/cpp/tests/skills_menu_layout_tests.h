#pragma once

#include <string>
#include <vector>

// Host test suite for the pure-logic SkillsMenu list layout
// (ui/skills_menu_layout.h): row geometry, row y formula and row hit-test.
// Canon: the shipped tools/BSAFileExtractor/extracted/menus/chargen/
// skills_menu.xml (skills_template rect L529-535, skills_list_window L104-110,
// scroll bar user8 L97) and tmp/re/v678_skillsmenu_rows.md (row rect id99,
// h55, y = listindex * 55, w = 270). No GL, no renderer, no assets.
class SkillsMenuLayoutTests {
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
