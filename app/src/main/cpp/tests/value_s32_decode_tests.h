#pragma once

// INGR / ALCH / KEYM Value signed-int32 decode tests.
//
// v1028_esm_decider_loader.md §3 pins the Value field as s32:
//   INGR / ALCH ENIT @0  -> MagicItem obj+0x78 (signed fild DWORD consumer)
//   KEYM       DATA @0  -> TESValueForm+4     (signed jl / fild / -1 consumer)
// The loader stores the raw 32-bit word without sign extension; the semantic
// type is int32_t. Shipped data is non-negative (INGR 0..300, ALCH 0..1055,
// KEYM all 0), so this suite feeds synthetic records with negative values
// through the live decode path (parseFromMemory -> decodeRecord -> decode*)
// to pin the signed interpretation.

#include <string>
#include <vector>

struct ValueS32TestResult {
    std::string testName;
    bool passed;
    std::string message;
    float durationMs;
};

class ValueS32DecodeTests {
public:
    bool runAllTests();
    const std::vector<ValueS32TestResult>& getResults() const { return results; }
    int getPassCount() const;
    int getFailCount() const;
    std::string getSummary() const;

private:
    std::vector<ValueS32TestResult> results;
    void record(const std::string& name, bool passed, const std::string& msg = "", float ms = 0.0f);
};
