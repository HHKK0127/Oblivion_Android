#pragma once

// Real-ESM layout checks for the record diff (WEAP / CONT / CLAS).
// Mirrors ArmoSubrecordTests: skipped with a visible line when no ESM is found.

#include <string>
#include <vector>

struct EsmLayoutTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class EsmLayoutTests {
public:
    bool runAllTests();
    const std::vector<EsmLayoutTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    bool wasSkipped() const { return skipped; }
    std::string getSummary() const;

private:
    std::vector<EsmLayoutTestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
