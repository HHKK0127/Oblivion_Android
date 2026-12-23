#pragma once

#include <string>
#include <vector>

// Host test suite for the pure-logic ClassMenu row model
// (ui/class_menu_rows.h) and single-selection model. Canon:
// tmp/re/v692_classmenu_rows.md (row source [0xB33A98]+0x54, name-ascending
// sort, row traits, rect height 50 / width 250, 12 visible rows),
// tmp/re/v716_clas_bsgn.md §1 (playable filter [class+0x60] bit0 = 21 of
// 111 CLAS). No GL, no renderer, no assets.
class ClassMenuRowsTests {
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
