#pragma once

#include <string>
#include <vector>

struct SurfaceRebuildTestResult {
    std::string testName;
    bool passed;
    std::string message;
};

// #313: state transitions of the deferred surface-change rebuild scheduler and
// the guarded GL delete helper, including the two negative controls (deferral
// disabled -> synchronous work stretches; glIs* guard removed -> fake GL logs
// the 0x501 equivalent).
class SurfaceRebuildTests {
public:
    bool runAllTests();
    const std::vector<SurfaceRebuildTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<SurfaceRebuildTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "");
};
