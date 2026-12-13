#pragma once

// Real-archive check for the loose-vs-BSA rule (#264).
//
// This suite needs a shipped "Oblivion - Misc.bsa", so it is kept apart from
// the synthetic AssetPathTests. The archive is located at run time, in order:
//   1. OBLIVION_TEST_BSA   - full path to the archive
//   2. OBLIVION_DATA_DIR   - directory holding "Oblivion - Misc.bsa"
//   3. the default Steam path, if it exists on this machine
// When none is found the suite prints SKIPPED and records no failures.
//
// The archive itself is treated as read-only: the loose file and its mtime are
// created under the system temp directory only.

#include <string>
#include <vector>

struct AssetPriorityBsaTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class AssetPriorityBsaTests {
public:
    bool runAllTests();
    const std::vector<AssetPriorityBsaTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    bool wasSkipped() const { return skipped; }
    std::string getSummary() const;

private:
    std::vector<AssetPriorityBsaTestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
