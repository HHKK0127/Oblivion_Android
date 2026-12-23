#pragma once

#include <string>
#include <vector>

// Host test suite for the #9 stage 6 tap -> model controllers
// (ui/skills_menu_controller.h, ui/class_menu_controller.h). These compose the
// already host-pinned pure-logic pieces: SkillsMenu row mode / selection /
// layout hit-test, and ClassMenu row order / single-selection / rect geometry.
// Canon: tmp/re/v678_skillsmenu_rows.md (row sets + required count),
// tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml (row rect
// 270x55), tmp/re/v692_classmenu_rows.md (playable filter, row rect 250x50),
// tmp/re/v716_clas_bsgn.md §1 (playable [class+0x60] bit0). No GL, no renderer,
// no assets.
class MenuControllerTests {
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
