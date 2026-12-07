#pragma once

// Structural completeness tests for loose plugins (#18).
//
// The settle gate (size+mtime unchanged for a window) alone can accept a copy
// that paused past the window. These tests pin the two pure helpers that close
// the gap: isStableStat() (the time gate) and walkRecordsComplete() (the
// structural gate that rejects a truncated tail). Both are header-only, so the
// suite links without the GL/asset stubs (#220 stays untouched).

#include <string>
#include <vector>

struct EsmIntegrityTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class EsmIntegrityTests {
public:
    bool runAllTests();
    const std::vector<EsmIntegrityTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<EsmIntegrityTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
