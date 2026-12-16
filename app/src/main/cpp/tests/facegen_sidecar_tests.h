#pragma once

// Host test for #288 FaceGen sidecars: fixed-length NPC_ arrays from the real
// ESM, filename-based EGM/EGT/TRI lookup in the real Meshes BSA, and
// deterministic vertex/chroma application.

#include <string>
#include <vector>

struct FaceGenSidecarTestResult {
    std::string testName;
    bool passed;
    std::string message;
};

class FaceGenSidecarTests {
public:
    bool runAllTests();
    const std::vector<FaceGenSidecarTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    bool wasSkipped() const { return skipped; }
    std::string getSummary() const;

private:
    std::vector<FaceGenSidecarTestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "");
};
