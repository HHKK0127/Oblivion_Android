#pragma once

// sArchiveList parsing and archive priority direction (#266).

#include <string>
#include <vector>

struct ArchiveListTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class ArchiveListTests {
public:
    bool runAllTests();
    const std::vector<ArchiveListTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<ArchiveListTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
