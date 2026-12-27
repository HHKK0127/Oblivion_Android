#pragma once

// Host tests for #308 §2b app references: app enums/tables remain in code and
// are checked against the canonical docs/data TSV tables they mirror.

#include <string>
#include <vector>

struct AppRefConsistencyTestResult {
    std::string testName;
    bool passed;
    std::string message;
};

class AppRefConsistencyTests {
public:
    bool runAllTests();
    const std::vector<AppRefConsistencyTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<AppRefConsistencyTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "");
};
