// WEAP / CONT / CLAS layouts against the shipped Oblivion.esm.
//
// Values are the probe output in docs/evidence/esm_diff/probe_layouts.py:
// WEAP 1319 records with DATA=30, CONT 873 with DATA=5, CLAS 111 (52/48 split).
// The checks pin the fields that were wrong before the diff fix.

#include "esm_layout_tests.h"

#include "../assets/esm_reader.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>

using oblivion::ClassData;
using oblivion::ContainerData;
using oblivion::ESMFile;
using oblivion::WeaponData;

namespace {

namespace fs = std::filesystem;

std::string resolveEsmPath() {
    std::error_code ec;
    if (const char* direct = std::getenv("OBLIVION_TEST_ESM")) {
        if (*direct != '\0' && fs::exists(direct, ec)) return direct;
    }
    if (const char* dataDir = std::getenv("OBLIVION_DATA_DIR")) {
        const fs::path candidate = fs::path(dataDir) / "Oblivion.esm";
        if (fs::exists(candidate, ec)) return candidate.string();
    }
    const fs::path steamDefault =
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm";
    if (fs::exists(steamDefault, ec)) return steamDefault.string();
    return {};
}

}  // namespace

void EsmLayoutTests::record(const std::string& name, bool passed,
                            const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int EsmLayoutTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int EsmLayoutTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string EsmLayoutTests::getSummary() const {
    if (skipped) {
        return "ESM Layout Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no ESM found: set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)";
    }
    std::string out = "ESM Layout Test Results\n"
                      "Total: " + std::to_string(results.size()) +
                      " | Pass: " + std::to_string(getPassCount()) +
                      " | Fail: " + std::to_string(getFailCount());
    for (const auto& r : results) {
        if (!r.passed) {
            out += "\nFAILED: " + r.testName;
            if (!r.message.empty()) out += " (" + r.message + ")";
        }
    }
    return out;
}

bool EsmLayoutTests::runAllTests() {
    results.clear();
    skipped = false;
    const auto t0 = std::chrono::high_resolution_clock::now();

    const std::string esmPath = resolveEsmPath();
    if (esmPath.empty()) {
        skipped = true;
        std::printf("[EsmLayoutTests] 0 run / SKIPPED (no ESM found: "
                    "set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)\n");
        return true;
    }

    std::ifstream file(esmPath, std::ios::binary);
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)),
                              std::istreambuf_iterator<char>());
    ESMFile esm;
    const bool parsed =
        !data.empty() && esm.parseFromMemory("Oblivion.esm", data.data(), data.size());
    record("real ESM parses", parsed);
    if (!parsed) {
        return getFailCount() == 0;
    }

    // WEAP: DATA 30 B, value/health/weight/damage at 16/20/24/28, type at 0.
    {
        record("WEAP count 1319", esm.getWeapons().size() == 1319,
               "got " + std::to_string(esm.getWeapons().size()));
        const WeaponData* w = nullptr;
        for (const auto& cand : esm.getWeapons()) {
            if (cand.formID == 0x000966A9) { w = &cand; break; }
        }
        record("WEAP 0x000966A9 found", w != nullptr);
        if (w) {
            record("WEAP type at +0", w->weaponType == 1,
                   std::to_string(w->weaponType));
            record("WEAP value at +16", w->value == 500, std::to_string(w->value));
            record("WEAP health at +20", w->health == 300, std::to_string(w->health));
            record("WEAP weight at +24", w->weight > 34.9f && w->weight < 35.1f,
                   std::to_string(w->weight));
            record("WEAP damage at +28", w->damage == 14, std::to_string(w->damage));
        }
    }

    // CONT: DATA 5 B (flags u8, weight f32); CNTO is item+count; SNAM/QNAM.
    {
        record("CONT count 873", esm.getContainers().size() == 873,
               "got " + std::to_string(esm.getContainers().size()));
        const ContainerData* c = nullptr;
        for (const auto& cand : esm.getContainers()) {
            if (cand.formID == 0x000975F6) { c = &cand; break; }
        }
        record("CONT 0x000975F6 found", c != nullptr);
        if (c) {
            record("CONT flags from DATA+0", c->flags == 0,
                   std::to_string(c->flags));
            record("CONT weight from DATA+1", c->weight >= 0.0f && c->weight < 0.01f,
                   std::to_string(c->weight));
            record("CONT SNAM", c->openSoundID == 0x0008591C,
                   std::to_string(c->openSoundID));
            record("CONT QNAM", c->closeSoundID == 0x0008591D,
                   std::to_string(c->closeSoundID));
            record("CONT first CNTO item",
                   !c->items.empty() && c->items[0].itemFormID == 0x000A4970 &&
                   c->items[0].count == 3);
        }
    }

    // CLAS: 111 records, 52/48 DATA variants, attrs/skills at 0/0x0C.
    {
        record("CLAS count 111", esm.getClasses().size() == 111,
               "got " + std::to_string(esm.getClasses().size()));
        const ClassData* k = nullptr;
        for (const auto& cand : esm.getClasses()) {
            if (cand.formID == 0x0009712F) { k = &cand; break; }
        }
        record("CLAS 0x0009712F found", k != nullptr);
        if (k) {
            record("CLAS attributes at +0/+4",
                   k->primaryAttribute1 == 0 && k->primaryAttribute2 == 5);
            record("CLAS first skill at +0x0C", k->majorSkills[0] == 12,
                   std::to_string(k->majorSkills[0]));
            record("CLAS sixth skill at +0x20", k->majorSkills[5] == 29,
                   std::to_string(k->majorSkills[5]));
        }
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    std::printf("[EsmLayoutTests] finished in %.1f ms\n",
                std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}
