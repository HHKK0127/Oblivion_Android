#pragma once

// Extension classification for the scan-time "unsupported extension" report
// (#269). The loader itself is not exercised here; the list is data.

#include <string>
#include <vector>

struct AssetExtensionTestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class AssetExtensionTests {
public:
    bool runAllTests();
    const std::vector<AssetExtensionTestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<AssetExtensionTestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "",
                float ms = 0.0f);
};
