#pragma once

// DXT3 / DXT5 decoding for book <IMG> textures (#273).

#include <string>
#include <vector>

struct DdsDecodeTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class DdsDecodeTests {
public:
    bool runAllTests();
    const std::vector<DdsDecodeTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<DdsDecodeTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
