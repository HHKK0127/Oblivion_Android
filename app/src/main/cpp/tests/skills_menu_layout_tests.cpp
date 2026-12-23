#include "skills_menu_layout_tests.h"

#include "../ui/skills_menu_layout.h"

#include <android/log.h>
#include <string>

#define LOG_TAG "SkillsMenuLayoutTests"
#define TEST_LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define TEST_LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

void SkillsMenuLayoutTests::record(const std::string& name, bool passed,
                                   const std::string& message) {
    results.push_back({name, passed, message});
    if (passed) {
        TEST_LOGI("[PASS] %s", name.c_str());
    } else {
        TEST_LOGE("[FAIL] %s: %s", name.c_str(), message.c_str());
    }
}

int SkillsMenuLayoutTests::getPassCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (r.passed) ++count;
    }
    return count;
}

int SkillsMenuLayoutTests::getFailCount() const {
    int count = 0;
    for (const auto& r : results) {
        if (!r.passed) ++count;
    }
    return count;
}

std::string SkillsMenuLayoutTests::getSummary() const {
    return "SkillsMenuLayout Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool SkillsMenuLayoutTests::runAllTests() {
    results.clear();

    using namespace oblivion::ui::skillsmenu;

    // Row geometry (skills_menu.xml L529-535; v678 agrees: id99, h55,
    // y = listindex * 55, w = 270).
    record("kRowHeight==55", kRowHeight == 55,
           "got " + std::to_string(kRowHeight));
    record("kRowWidth==270", kRowWidth == 270,
           "got " + std::to_string(kRowWidth));
    record("kRowStride==55", kRowStride == 55,
           "got " + std::to_string(kRowStride));

    // List window rect (skills_menu.xml L104-110).
    record("kListX==10", kListX == 10, "got " + std::to_string(kListX));
    record("kListY==75", kListY == 75, "got " + std::to_string(kListY));
    record("kListWidth==270", kListWidth == 270,
           "got " + std::to_string(kListWidth));
    record("kListHeight==550", kListHeight == 550,
           "got " + std::to_string(kListHeight));

    // Visible rows (scroll bar user8 = 10, L97; 550 / 55 = 10).
    record("kVisibleRows==10", kVisibleRows == 10,
           "got " + std::to_string(kVisibleRows));
    record("kListHeight/kRowStride==kVisibleRows", kListHeight / kRowStride == kVisibleRows,
           "got " + std::to_string(kListHeight / kRowStride));

    // rowTopY: y = listindex * 55 (L532-535).
    record("rowTopY(0)==0", rowTopY(0) == 0.0f,
           "got " + std::to_string(rowTopY(0)));
    record("rowTopY(1)==55", rowTopY(1) == 55.0f,
           "got " + std::to_string(rowTopY(1)));
    record("rowTopY(4)==220", rowTopY(4) == 220.0f,
           "got " + std::to_string(rowTopY(4)));
    record("rowTopY(20)==1100", rowTopY(20) == 1100.0f,
           "got " + std::to_string(rowTopY(20)));

    // hitTestRow: rows start at the pane origin, kRowStride tall, kRowWidth
    // wide. Inside row 0 and row 3.
    record("hitTestRow(5,10,5)==0", hitTestRow(5.0f, 10.0f, 5) == 0,
           "got " + std::to_string(hitTestRow(5.0f, 10.0f, 5)));
    record("hitTestRow(5,175,5)==3", hitTestRow(5.0f, 175.0f, 5) == 3,
           "got " + std::to_string(hitTestRow(5.0f, 175.0f, 5)));
    record("hitTestRow(0,0,5)==0", hitTestRow(0.0f, 0.0f, 5) == 0,
           "got " + std::to_string(hitTestRow(0.0f, 0.0f, 5)));
    record("hitTestRow(269.9,10,5)==0", hitTestRow(269.9f, 10.0f, 5) == 0,
           "got " + std::to_string(hitTestRow(269.9f, 10.0f, 5)));

    // Row boundaries tile exactly (kRowStride == kRowHeight).
    record("hitTestRow(5,54.9,5)==0", hitTestRow(5.0f, 54.9f, 5) == 0,
           "got " + std::to_string(hitTestRow(5.0f, 54.9f, 5)));
    record("hitTestRow(5,55,5)==1", hitTestRow(5.0f, 55.0f, 5) == 1,
           "got " + std::to_string(hitTestRow(5.0f, 55.0f, 5)));
    record("hitTestRow(5,219.9,5)==3", hitTestRow(5.0f, 219.9f, 5) == 3,
           "got " + std::to_string(hitTestRow(5.0f, 219.9f, 5)));
    record("hitTestRow(5,220,5)==4", hitTestRow(5.0f, 220.0f, 5) == 4,
           "got " + std::to_string(hitTestRow(5.0f, 220.0f, 5)));

    // The row gap is empty because kRowStride == kRowHeight (rows tile the
    // list); the satisfiable half of the pin is x outside [0, kRowWidth).
    record("kRowStride==kRowHeight (no inter-row gap)", kRowStride == kRowHeight,
           "stride " + std::to_string(kRowStride) + " height " + std::to_string(kRowHeight));
    record("hitTestRow(-1,10,5)==-1 (x<0)", hitTestRow(-1.0f, 10.0f, 5) == -1,
           "got " + std::to_string(hitTestRow(-1.0f, 10.0f, 5)));
    record("hitTestRow(270,10,5)==-1 (x==kRowWidth)", hitTestRow(270.0f, 10.0f, 5) == -1,
           "got " + std::to_string(hitTestRow(270.0f, 10.0f, 5)));
    record("hitTestRow(1000,10,5)==-1 (x>>kRowWidth)", hitTestRow(1000.0f, 10.0f, 5) == -1,
           "got " + std::to_string(hitTestRow(1000.0f, 10.0f, 5)));

    // Negative y -> -1.
    record("hitTestRow(5,-1,5)==-1", hitTestRow(5.0f, -1.0f, 5) == -1,
           "got " + std::to_string(hitTestRow(5.0f, -1.0f, 5)));

    // Empty / negative row count -> -1.
    record("hitTestRow(5,10,0)==-1", hitTestRow(5.0f, 10.0f, 0) == -1,
           "got " + std::to_string(hitTestRow(5.0f, 10.0f, 0)));
    record("hitTestRow(5,10,-3)==-1", hitTestRow(5.0f, 10.0f, -3) == -1,
           "got " + std::to_string(hitTestRow(5.0f, 10.0f, -3)));

    // y at or beyond rowCount * stride -> -1 (5 * 55 = 275).
    record("hitTestRow(5,275,5)==-1", hitTestRow(5.0f, 275.0f, 5) == -1,
           "got " + std::to_string(hitTestRow(5.0f, 275.0f, 5)));
    record("hitTestRow(5,1100,5)==-1", hitTestRow(5.0f, 1100.0f, 5) == -1,
           "got " + std::to_string(hitTestRow(5.0f, 1100.0f, 5)));
    record("hitTestRow(5,54,1)==0 (last row of 1)", hitTestRow(5.0f, 54.0f, 1) == 0,
           "got " + std::to_string(hitTestRow(5.0f, 54.0f, 1)));
    record("hitTestRow(5,55,1)==-1 (beyond 1*55)", hitTestRow(5.0f, 55.0f, 1) == -1,
           "got " + std::to_string(hitTestRow(5.0f, 55.0f, 1)));

    return getFailCount() == 0;
}
