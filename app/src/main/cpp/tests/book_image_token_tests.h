#pragma once

// Token + DDS header helpers used by the book <IMG> width reservation (#271).

#include <string>
#include <vector>

struct BookImageTokenTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class BookImageTokenTests {
public:
    bool runAllTests();
    const std::vector<BookImageTokenTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<BookImageTokenTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
