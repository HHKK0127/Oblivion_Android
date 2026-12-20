#pragma once

// v1019 S2 / S3 / S4 host acceptance (TESAnimGroup compiler, AnimController
// registration, playback request -> 5 slots).
// Needs real Oblivion KF data; reports INCONCLUSIVE when absent (ruling 22
// allows the skip only with OBLIVION_ALLOW_NO_REAL_DATA=1).

#include <string>
#include <vector>

struct AnimationS234TestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class AnimationS234Tests {
public:
    bool runAllTests();
    const std::vector<AnimationS234TestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;
    bool wasSkipped() const { return skipped; }

private:
    std::vector<AnimationS234TestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
