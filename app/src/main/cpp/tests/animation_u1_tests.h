#pragma once

// U1: single-sequence KF playback (horse.nif + idle.kf).
// Needs real Oblivion data; reports INCONCLUSIVE when absent (ruling 22
// allows the skip only with OBLIVION_ALLOW_NO_REAL_DATA=1).

#include <string>
#include <vector>

struct AnimationU1TestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class AnimationU1Tests {
public:
    bool runAllTests();
    const std::vector<AnimationU1TestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;
    bool wasSkipped() const { return skipped; }

private:
    std::vector<AnimationU1TestResult> results;
    bool skipped = false;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
