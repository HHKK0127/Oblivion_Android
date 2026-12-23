#pragma once

#include <string>
#include <vector>

// Host test suite for the pure-logic ClassMenu create-wizard state machine
// (ui/class_menu_wizard.h). Canon: tmp/re/v1031_skillsmenu_wizard.md §2
// ([ClassMenu+0x58] step, ctor 0x596EF0 -> 0, Create id5 0x59714C -> 1, jump
// table 0x5978B8 step1..5 = SkillsMenu mode 2/1/0, TextEditMenu 0x41B,
// confirm dialog; 0x5D5E50 +1/-1; 0x597761 +1 / 0x597767 -1 on the name path).
// No GL, no renderer, no assets.
class ClassMenuWizardTests {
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
