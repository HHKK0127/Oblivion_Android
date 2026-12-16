#pragma once

// Host-side behavior checks on top of the real ESM: leveled-list resolution
// (LVLO), FactionManager rank/relations, QUST conditions, INFO DATA/TRDT split,
// and CLMT weather chance sums. Skipped with a visible line when no ESM is found.

#include <string>
#include <vector>

struct EsmBehaviorTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class EsmBehaviorTests {
public:
    bool runAllTests();
    const std::vector<EsmBehaviorTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    bool wasSkipped() const { return skipped; }
    std::string getSummary() const;

private:
    std::vector<EsmBehaviorTestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
