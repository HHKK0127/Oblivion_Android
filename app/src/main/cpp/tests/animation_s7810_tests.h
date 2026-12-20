#pragma once

// v1019 S7 / S8 / S10 host tests (synthetic inputs, no real data required).

#include <string>
#include <vector>

struct AnimationS7810TestResult {
    std::string name;
    bool passed;
    std::string message;
};

class AnimationS7810Tests {
public:
    bool runAllTests();
    const std::vector<AnimationS7810TestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<AnimationS7810TestResult> results;
    void record(const std::string& name, bool passed, const std::string& message = "");
};
