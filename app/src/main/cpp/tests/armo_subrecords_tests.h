#pragma once

// Real-ESM check for the ARMO subrecords added in #267 (SCRI / ANAM / MOD* /
// ICON / ICO2 / record flag 0x400). Kept apart from the synthetic decode tests
// because it needs a shipped Oblivion.esm.
//
// Archive location order: OBLIVION_TEST_ESM, then
// OBLIVION_DATA_DIR/Oblivion.esm, then the default Steam path. When none is
// found the suite prints SKIPPED and records no failures.

#include <string>
#include <vector>

struct ArmoSubrecordTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class ArmoSubrecordTests {
public:
    bool runAllTests();
    const std::vector<ArmoSubrecordTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    bool wasSkipped() const { return skipped; }
    std::string getSummary() const;

private:
    std::vector<ArmoSubrecordTestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
