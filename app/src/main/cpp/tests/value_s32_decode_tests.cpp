// INGR / ALCH / KEYM Value s32 decode tests - see value_s32_decode_tests.h.
//
// Synthetic ESM image in memory:
//   TES4 header
//   top-level GRUP 'INGR'
//     INGR Neg   ENIT Value -5        (0xFFFFFFFB), flags 0x01
//     INGR Min   ENIT Value INT32_MIN (0x80000000), flags 0x01
//     INGR Pos   ENIT Value 42,       flags 0x00
//   top-level GRUP 'ALCH'
//     ALCH Neg   ENIT Value -1        (0xFFFFFFFF), flags 0x01
//     ALCH Pos   ENIT Value 7,        flags 0x03
//   top-level GRUP 'KEYM'
//     KEYM Neg   DATA Value -1234, Weight 0.5
//     KEYM Pos   DATA Value 3,     Weight 1.0
//
// All negative values are compared through int64_t so a uint32_t field would
// yield 4294967291 / 4294967295 / 2147483648 instead of -5 / -1 / -2147483648.

#include "value_s32_decode_tests.h"

#include "../assets/esm_reader.h"

#include <chrono>
#include <cstdio>
#include <cstring>
#include <cstdint>
#include <vector>

namespace {

constexpr uint32_t kIngrNegForm = 0x00001010;
constexpr uint32_t kIngrMinForm = 0x00001011;
constexpr uint32_t kIngrPosForm = 0x00001012;
constexpr uint32_t kAlchNegForm = 0x00001020;
constexpr uint32_t kAlchPosForm = 0x00001021;
constexpr uint32_t kKeymNegForm = 0x00001030;
constexpr uint32_t kKeymPosForm = 0x00001031;

void putU32(std::vector<uint8_t>& v, uint32_t x) {
    v.push_back(static_cast<uint8_t>(x & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 8) & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 16) & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 24) & 0xFF));
}

void putF32(std::vector<uint8_t>& v, float x) {
    uint32_t bits;
    std::memcpy(&bits, &x, 4);
    putU32(v, bits);
}

void putTag(std::vector<uint8_t>& v, const char* tag) {
    v.insert(v.end(), tag, tag + 4);
}

void putSub(std::vector<uint8_t>& v, const char* tag, const std::vector<uint8_t>& payload) {
    putTag(v, tag);
    v.push_back(static_cast<uint8_t>(payload.size() & 0xFF));
    v.push_back(static_cast<uint8_t>((payload.size() >> 8) & 0xFF));
    v.insert(v.end(), payload.begin(), payload.end());
}

void putRecord(std::vector<uint8_t>& v, const char* type, uint32_t formID,
               const std::vector<uint8_t>& payload) {
    putTag(v, type);
    putU32(v, static_cast<uint32_t>(payload.size()));
    putU32(v, 0);  // flags: uncompressed
    putU32(v, formID);
    putU32(v, 0);  // version + unknown
    v.insert(v.end(), payload.begin(), payload.end());
}

std::vector<uint8_t> stringPayload(const char* text) {
    std::vector<uint8_t> p(text, text + std::strlen(text));
    p.push_back(0);
    return p;
}

// ENIT: Value s32 @0, Flags u8 @4, 3 bytes padding (8 bytes total).
std::vector<uint8_t> enitPayload(int32_t value, uint8_t flags) {
    std::vector<uint8_t> p;
    putU32(p, static_cast<uint32_t>(value));
    p.push_back(flags);
    p.insert(p.end(), 3, 0xCD);  // shipped data has garbage padding; unread
    return p;
}

// DATA (INGR/ALCH): 4-byte float weight.
std::vector<uint8_t> weightDataPayload(float weight) {
    std::vector<uint8_t> p;
    putF32(p, weight);
    return p;
}

// DATA (KEYM): Value s32 @0, Weight f32 @4.
std::vector<uint8_t> keyDataPayload(int32_t value, float weight) {
    std::vector<uint8_t> p;
    putU32(p, static_cast<uint32_t>(value));
    putF32(p, weight);
    return p;
}

void putGroup(std::vector<uint8_t>& esm, const char* label,
              const std::vector<uint8_t>& body) {
    putTag(esm, "GRUP");
    putU32(esm, static_cast<uint32_t>(body.size() + 20));
    putTag(esm, label);
    putU32(esm, 0);  // groupType 0 = top level
    esm.push_back(0); esm.push_back(0);  // stamp
    esm.push_back(0); esm.push_back(0);  // unknown
    esm.insert(esm.end(), body.begin(), body.end());
}

std::vector<uint8_t> buildEsm() {
    // INGR group.
    std::vector<uint8_t> ingrBody;
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("NegIngr"));
        putSub(p, "DATA", weightDataPayload(0.5f));
        putSub(p, "ENIT", enitPayload(-5, 0x01));
        putRecord(ingrBody, "INGR", kIngrNegForm, p);
    }
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("MinIngr"));
        putSub(p, "DATA", weightDataPayload(0.25f));
        putSub(p, "ENIT", enitPayload(INT32_MIN, 0x01));
        putRecord(ingrBody, "INGR", kIngrMinForm, p);
    }
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("PosIngr"));
        putSub(p, "DATA", weightDataPayload(0.1f));
        putSub(p, "ENIT", enitPayload(42, 0x00));
        putRecord(ingrBody, "INGR", kIngrPosForm, p);
    }

    // ALCH group.
    std::vector<uint8_t> alchBody;
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("NegAlch"));
        putSub(p, "DATA", weightDataPayload(1.0f));
        putSub(p, "ENIT", enitPayload(-1, 0x01));
        putRecord(alchBody, "ALCH", kAlchNegForm, p);
    }
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("PosAlch"));
        putSub(p, "DATA", weightDataPayload(0.5f));
        putSub(p, "ENIT", enitPayload(7, 0x03));
        putRecord(alchBody, "ALCH", kAlchPosForm, p);
    }

    // KEYM group.
    std::vector<uint8_t> keyBody;
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("NegKey"));
        putSub(p, "DATA", keyDataPayload(-1234, 0.5f));
        putRecord(keyBody, "KEYM", kKeymNegForm, p);
    }
    {
        std::vector<uint8_t> p;
        putSub(p, "EDID", stringPayload("PosKey"));
        putSub(p, "DATA", keyDataPayload(3, 1.0f));
        putRecord(keyBody, "KEYM", kKeymPosForm, p);
    }

    std::vector<uint8_t> out;
    putRecord(out, "TES4", 0, {});
    putGroup(out, "INGR", ingrBody);
    putGroup(out, "ALCH", alchBody);
    putGroup(out, "KEYM", keyBody);
    return out;
}

std::string int64String(int64_t v) {
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%lld", static_cast<long long>(v));
    return buf;
}

}  // namespace

void ValueS32DecodeTests::record(const std::string& name, bool passed,
                                 const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int ValueS32DecodeTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int ValueS32DecodeTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string ValueS32DecodeTests::getSummary() const {
    return "Value S32 Decode Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool ValueS32DecodeTests::runAllTests() {
    results.clear();
    const auto t0 = std::chrono::high_resolution_clock::now();

    std::vector<uint8_t> esm = buildEsm();
    oblivion::ESMFile file;
    const bool parsed = file.parseFromMemory("synthetic_value_s32.esm", esm.data(), esm.size());
    record("ParseSyntheticEsm", parsed, parsed ? "parsed OK" : "parseFromMemory returned false");

    record("Counts",
           file.getIngredients().size() == 3 &&
           file.getAlchemy().size() == 2 &&
           file.getKeys().size() == 2,
           "INGR=" + std::to_string(file.getIngredients().size()) +
           " ALCH=" + std::to_string(file.getAlchemy().size()) +
           " KEYM=" + std::to_string(file.getKeys().size()));

    const oblivion::IngredientData* ingrNeg = nullptr;
    const oblivion::IngredientData* ingrMin = nullptr;
    const oblivion::IngredientData* ingrPos = nullptr;
    for (const auto& r : file.getIngredients()) {
        if (r.formID == kIngrNegForm) ingrNeg = &r;
        else if (r.formID == kIngrMinForm) ingrMin = &r;
        else if (r.formID == kIngrPosForm) ingrPos = &r;
    }
    record("INGR records found", ingrNeg && ingrMin && ingrPos);
    if (ingrNeg) {
        record("INGR ENIT value -5 is signed",
               static_cast<int64_t>(ingrNeg->value) == -5,
               int64String(static_cast<int64_t>(ingrNeg->value)));
        record("INGR ENIT flags preserved", ingrNeg->enitFlags == 0x01,
               std::to_string(ingrNeg->enitFlags));
        record("INGR DATA weight preserved", ingrNeg->weight > 0.49f && ingrNeg->weight < 0.51f,
               std::to_string(ingrNeg->weight));
    }
    if (ingrMin) {
        record("INGR ENIT value INT32_MIN is signed",
               static_cast<int64_t>(ingrMin->value) == -2147483648LL,
               int64String(static_cast<int64_t>(ingrMin->value)));
    }
    if (ingrPos) {
        record("INGR ENIT value 42 is positive",
               static_cast<int64_t>(ingrPos->value) == 42,
               int64String(static_cast<int64_t>(ingrPos->value)));
    }

    const oblivion::AlchemyData* alchNeg = nullptr;
    const oblivion::AlchemyData* alchPos = nullptr;
    for (const auto& r : file.getAlchemy()) {
        if (r.formID == kAlchNegForm) alchNeg = &r;
        else if (r.formID == kAlchPosForm) alchPos = &r;
    }
    record("ALCH records found", alchNeg && alchPos);
    if (alchNeg) {
        record("ALCH ENIT value -1 is signed",
               static_cast<int64_t>(alchNeg->value) == -1,
               int64String(static_cast<int64_t>(alchNeg->value)));
        record("ALCH ENIT flags preserved", alchNeg->enitFlags == 0x01,
               std::to_string(alchNeg->enitFlags));
    }
    if (alchPos) {
        record("ALCH ENIT value 7 is positive",
               static_cast<int64_t>(alchPos->value) == 7,
               int64String(static_cast<int64_t>(alchPos->value)));
    }

    const oblivion::KeyData* keyNeg = nullptr;
    const oblivion::KeyData* keyPos = nullptr;
    for (const auto& r : file.getKeys()) {
        if (r.formID == kKeymNegForm) keyNeg = &r;
        else if (r.formID == kKeymPosForm) keyPos = &r;
    }
    record("KEYM records found", keyNeg && keyPos);
    if (keyNeg) {
        record("KEYM DATA value -1234 is signed",
               static_cast<int64_t>(keyNeg->value) == -1234,
               int64String(static_cast<int64_t>(keyNeg->value)));
        record("KEYM DATA weight preserved",
               keyNeg->weight > 0.49f && keyNeg->weight < 0.51f,
               std::to_string(keyNeg->weight));
    }
    if (keyPos) {
        record("KEYM DATA value 3 is positive",
               static_cast<int64_t>(keyPos->value) == 3,
               int64String(static_cast<int64_t>(keyPos->value)));
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs = std::chrono::duration<float, std::milli>(t1 - t0).count();
    std::printf("[ValueS32DecodeTests] %d/%d passed in %.1f ms\n",
                getPassCount(), static_cast<int>(results.size()), totalMs);
    return getFailCount() == 0;
}
