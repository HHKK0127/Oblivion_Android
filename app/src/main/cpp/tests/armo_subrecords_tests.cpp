// Real-ESM values for the ARMO subrecords added in #267.
//
// The layout facts come from UESP Mod File Format/ARMO and the whole-file probe
// (docs/evidence/armo_diff/probe_armo_subrecords.py): 996 ARMO records, SCRI in
// 80, ICON in 987, MOD2 in 994, MO2B in 994, MODT/MO2T sizes 24..192, and 23
// records carry record flag 0x400. The checks below pin the decoder to those
// counts and to one known record, so a size/sign mistake cannot pass silently.

#include "armo_subrecords_tests.h"

#include "../assets/esm_reader.h"

using oblivion::ArmorData;
using oblivion::ESMFile;

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>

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

void ArmoSubrecordTests::record(const std::string& name, bool passed,
                                const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int ArmoSubrecordTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int ArmoSubrecordTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string ArmoSubrecordTests::getSummary() const {
    if (skipped) {
        return "ARMO Subrecord Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no ESM found: set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)";
    }
    std::string out = "ARMO Subrecord Test Results\n"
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

bool ArmoSubrecordTests::runAllTests() {
    results.clear();
    skipped = false;
    const auto t0 = std::chrono::high_resolution_clock::now();

    const std::string esmPath = resolveEsmPath();
    if (esmPath.empty()) {
        skipped = true;
        std::printf("[ArmoSubrecordTests] 0 run / SKIPPED (no ESM found: "
                    "set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)\n");
        return true;
    }

    std::ifstream file(esmPath, std::ios::binary);
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)),
                              std::istreambuf_iterator<char>());
    record("real ESM read", !data.empty(), esmPath);

    ESMFile esm;
    const bool parsed = !data.empty() && esm.parseFromMemory("Oblivion.esm", data.data(), data.size());
    record("real ESM parses", parsed);
    if (parsed) {
        const auto& armors = esm.getArmors();
        record("996 ARMO records", armors.size() == 996,
               "got " + std::to_string(armors.size()));

        int questItems = 0;
        int scri = 0;
        int icons = 0;
        int mod2 = 0;
        int mod2b = 0;
        int modt = 0;
        const ArmorData* helmet = nullptr;
        for (const auto& armor : armors) {
            if (armor.questItem) questItems++;
            if (armor.scriptID != 0) scri++;
            if (!armor.iconPath.empty()) icons++;
            if (!armor.worldModelPath.empty()) mod2++;
            if (armor.hasWorldBoundRadius) mod2b++;
            if (!armor.modelTextures.empty()) modt++;
            if (armor.formID == 0x000972BB) helmet = &armor;
        }
        record("23 records carry record flag 0x400", questItems == 23,
               "got " + std::to_string(questItems));
        record("80 records carry SCRI", scri == 80, "got " + std::to_string(scri));
        record("987 records carry ICON", icons == 987, "got " + std::to_string(icons));
        record("994 records carry MOD2", mod2 == 994, "got " + std::to_string(mod2));
        record("994 records carry MO2B", mod2b == 994, "got " + std::to_string(mod2b));
        record("660 records carry MODT", modt == 660, "got " + std::to_string(modt));
        record("known record 0x000972BB was decoded", helmet != nullptr);
        if (helmet != nullptr) {
            record("ICON is the male helmet texture",
                   helmet->iconPath == "Armor\\Madness\\M\\SE32CirionsHelmet.dds",
                   helmet->iconPath);
            record("MOD2 is the male world model",
                   helmet->worldModelPath == "Armor\\Madness\\HelmetCirion_gnd.NIF",
                   helmet->worldModelPath);
            record("MO2B reads as a float radius",
                   helmet->worldBoundRadius > 14.0f && helmet->worldBoundRadius < 15.0f,
                   std::to_string(helmet->worldBoundRadius));

        }
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs = std::chrono::duration<float, std::milli>(t1 - t0).count();
    std::printf("[ArmoSubrecordTests] finished in %.1f ms\n", totalMs);
    return getFailCount() == 0;
}
