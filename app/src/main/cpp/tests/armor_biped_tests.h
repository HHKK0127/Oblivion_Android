#pragma once

// Host test for the BMDT biped-bit -> EquipSlot mapping (#289). Pure mapping
// only; no ESM or ItemFactory instance is required.

#include <string>
#include <vector>

struct ArmorBipedTestResult {
    std::string testName;
    bool passed;
    std::string message;
};

class ArmorBipedTests {
public:
    bool runAllTests();
    const std::vector<ArmorBipedTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<ArmorBipedTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "");
};
