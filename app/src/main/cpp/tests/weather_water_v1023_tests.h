#pragma once

// v1023 weather/water tests.
//
// Covers:
//   - WTHR/CLMT decode of MODL/MODB/FNAM/GNAM and the 12-byte DATA lightning
//     colour fill (synthetic ESM image).
//   - CLMT weighted weather selection (0x4EECE0), volatility threshold and
//     transition progress (0x5422F0) with deterministic roll injection.
//   - Empty climate -> DefaultWeather 0x0000015E and midnight wrap.

#include <string>
#include <vector>

struct WeatherWaterV1023Result {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class WeatherWaterV1023Tests {
public:
    bool runAllTests();
    const std::vector<WeatherWaterV1023Result>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<WeatherWaterV1023Result> results;
    void record(const std::string& name, bool passed,
                const std::string& msg = "", float ms = 0.0f);
};
