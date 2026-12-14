#pragma once

// Byte-budgeted LRU used by the book <IMG> texture cache (#273).

#include <string>
#include <vector>

struct BookImageCacheTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class BookImageCacheTests {
public:
    bool runAllTests();
    const std::vector<BookImageCacheTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<BookImageCacheTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
