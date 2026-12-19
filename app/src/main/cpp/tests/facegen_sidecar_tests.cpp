// #288 real-data/apply checks for FaceGen sidecars.
//
// Uses Oblivion.esm for the fixed FGGS/FGGA/FGTS arrays and Oblivion - Meshes.bsa
// for EGM/EGT/TRI lookup by NIF path. Ruling 22: when neither the ESM nor the
// Meshes archive can be found the suite FAILs with counts; only
// OBLIVION_ALLOW_NO_REAL_DATA=1 permits an INCONCLUSIVE skip.

#include "facegen_sidecar_tests.h"

#include "../assets/asset_manager.h"
#include "../assets/esm_reader.h"
#include "../assets/nif_parser.h"
#include "../character/facegen_coefficients.h"
#include "../character/facegen_sidecar.h"
#include "../game/npc_manager.h"

#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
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

std::string resolveMeshesBsaPath() {
    std::error_code ec;
    if (const char* direct = std::getenv("OBLIVION_TEST_MESHES_BSA")) {
        if (*direct != '\0' && fs::exists(direct, ec)) return direct;
    }
    if (const char* dataDir = std::getenv("OBLIVION_DATA_DIR")) {
        const fs::path candidate = fs::path(dataDir) / "Oblivion - Meshes.bsa";
        if (fs::exists(candidate, ec)) return candidate.string();
    }
    const fs::path steamDefault =
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Meshes.bsa";
    if (fs::exists(steamDefault, ec)) return steamDefault.string();
    return {};
}

bool near(float a, float b, float eps = 1e-4f) {
    return std::fabs(a - b) <= eps;
}

bool allowNoRealData() {
    const char* v = std::getenv("OBLIVION_ALLOW_NO_REAL_DATA");
    return v != nullptr && std::strcmp(v, "1") == 0;
}

}  // namespace

void FaceGenSidecarTests::record(const std::string& name, bool passed,
                                 const std::string& msg) {
    results.push_back({name, passed, msg});
}

int FaceGenSidecarTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int FaceGenSidecarTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) ++n;
    return n;
}

std::string FaceGenSidecarTests::getSummary() const {
    if (skipped) {
        return "FaceGen Sidecar Test Results\n"
               "Total: " + std::to_string(results.size()) +
               " | Pass: " + std::to_string(getPassCount()) +
               " | Fail: " + std::to_string(getFailCount()) +
               " | INCONCLUSIVE (no ESM/Meshes BSA found; OBLIVION_ALLOW_NO_REAL_DATA=1)";
    }
    std::string out = "FaceGen Sidecar Test Results\n"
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

bool FaceGenSidecarTests::runAllTests() {
    results.clear();
    skipped = false;
    const auto t0 = std::chrono::high_resolution_clock::now();

    // Synthetic #288 S1/S3 checks (always run, no ESM/BSA needed):
    // RACE+NPC coefficient sum and the applyEgm "mesh <= EGM V" prefix branch.
    {
        facegen::FaceGenCoefficients race;
        facegen::FaceGenCoefficients npc;
        race.geometrySymmetric[0] = 1.5f;
        race.geometrySymmetric[49] = -2.0f;
        race.geometryAsymmetric[29] = 0.25f;
        race.textureSymmetric[7] = 3.0f;
        npc.geometrySymmetric[0] = -0.5f;
        npc.geometrySymmetric[49] = 4.0f;
        npc.geometryAsymmetric[0] = 1.0f;
        npc.geometryAsymmetric[29] = -0.75f;
        npc.textureSymmetric[7] = -1.25f;
        npc.textureSymmetric[49] = 0.5f;
        const facegen::FaceGenCoefficients sum =
            facegen::combineRaceAndNpc(race, npc);
        record("S1 combine RACE+NPC element sum",
               sum.geometrySymmetric[0] == 1.0f &&
                   sum.geometrySymmetric[49] == 2.0f &&
                   sum.geometryAsymmetric[0] == 1.0f &&
                   sum.geometryAsymmetric[29] == -0.5f &&
                   sum.textureSymmetric[7] == 1.75f &&
                   sum.textureSymmetric[49] == 0.5f);

        facegen::EgmData egm;
        egm.vertexCount = 5;
        egm.symmetricModes = 1;
        egm.asymmetricModes = 1;
        egm.scales = {2.0f, 0.5f};
        egm.deltas.assign(2 * 5 * 3, 0);
        for (int v = 0; v < 5; ++v) {
            for (int k = 0; k < 3; ++k) {
                egm.deltas[0 * 5 * 3 + v * 3 + k] =
                    static_cast<int16_t>((v + 1) * (k + 1));
                egm.deltas[1 * 5 * 3 + v * 3 + k] =
                    static_cast<int16_t>(-(10 + v + k));
            }
        }
        std::array<float, 50> sym{};
        std::array<float, 30> asym{};
        sym[0] = 1.0f;
        asym[0] = 0.5f;
        std::vector<std::array<float, 3>> mesh(
            3, std::array<float, 3>{0.0f, 0.0f, 0.0f});
        std::vector<std::array<float, 3>> morphed = mesh;
        facegen::EgmApplyStats stats;
        const bool applied =
            facegen::applyEgm(egm, sym, asym, morphed, &stats);
        // Expected: mode0 delta * (2*1) + mode1 delta * (0.5*0.5), first 3
        // mesh vertices only (stride stays egm.vertexCount = 5).
        record("S3 applyEgm accepts mesh shorter than EGM V", applied);
        record("S3 applyEgm morphs first mesh vertex count",
               morphed.size() == 3 &&
                   morphed[0][0] == -0.5f && morphed[0][1] == 1.25f &&
                   morphed[0][2] == 3.0f &&
                   morphed[1][0] == 1.25f && morphed[1][1] == 5.0f &&
                   morphed[1][2] == 8.75f &&
                   morphed[2][0] == 3.0f && morphed[2][1] == 8.75f &&
                   morphed[2][2] == 14.5f);
        record("S3 applyEgm stats modes/applied/changed",
               stats.modesApplied == 2 && stats.appliedVertices == 3 &&
                   stats.verticesChanged == 3 && stats.maxDelta > 0.0f);
        auto second = mesh;
        facegen::applyEgm(egm, sym, asym, second);
        record("S3 applyEgm deterministic", second == morphed);
        std::array<float, 50> zero50{};
        std::array<float, 30> zero30{};
        auto zero = mesh;
        record("S3 applyEgm zero coefficients keep vertices",
               facegen::applyEgm(egm, zero50, zero30, zero) && zero == mesh);
        std::vector<std::array<float, 3>> tooLong(
            6, std::array<float, 3>{1.0f, 2.0f, 3.0f});
        auto tooLongBase = tooLong;
        record("S3 applyEgm rejects mesh longer than EGM V",
               !facegen::applyEgm(egm, sym, asym, tooLong) &&
                   tooLong == tooLongBase);
    }

    // #288 S4 head[0] path normalization and missing guards (always run).
    {
        record("S4 normalizeNpcHeadPartPath khajiit",
               normalizeNpcHeadPartPath("Characters\\Khajiit\\HeadKhajiit.NIF") ==
                   "meshes/characters/khajiit/headkhajiit.nif");
        record("S4 normalizeNpcHeadPartPath keeps meshes prefix",
               normalizeNpcHeadPartPath("meshes\\Characters\\X.NIF") ==
                   "meshes/characters/x.nif");
        record("S4 normalizeNpcHeadPartPath empty stays empty",
               normalizeNpcHeadPartPath("").empty());
        NpcManager mgr;
        oblivion::NPCData npcData;
        npcData.raceID = 0;
        record("S4 resolveNpcHeadPartPath raceID 0 is empty",
               mgr.resolveNpcHeadPartPath(npcData).empty());
        oblivion::ESMManager emptyEsm;
        mgr.setESMManager(&emptyEsm);
        npcData.raceID = 0x000223C7;
        record("S4 resolveNpcHeadPartPath missing race is empty",
               mgr.resolveNpcHeadPartPath(npcData).empty());
    }

    const std::string esmPath = resolveEsmPath();
    const std::string bsaPath = resolveMeshesBsaPath();
    const bool haveRealData = !esmPath.empty() && !bsaPath.empty();
    if (!haveRealData) {
        if (allowNoRealData()) {
            skipped = true;
            std::printf("[FaceGenSidecarTests] real ESM/Meshes checks skipped: INCONCLUSIVE "
                        "(no ESM or Meshes BSA found; OBLIVION_ALLOW_NO_REAL_DATA=1)\n");
        } else {
            record("real ESM/Meshes BSA present", false,
                   "no ESM or Meshes BSA found; set OBLIVION_TEST_ESM/OBLIVION_DATA_DIR "
                   "or OBLIVION_ALLOW_NO_REAL_DATA=1 for INCONCLUSIVE");
            std::printf("[FaceGenSidecarTests] real ESM/Meshes checks FAILED: "
                        "(no ESM or Meshes BSA found; set OBLIVION_ALLOW_NO_REAL_DATA=1 "
                        "for INCONCLUSIVE)\n");
        }
        const auto t1 = std::chrono::high_resolution_clock::now();
        const float totalMs =
            std::chrono::duration<float, std::milli>(t1 - t0).count();
        std::printf("[FaceGenSidecarTests] finished in %.1f ms\n", totalMs);
        return getFailCount() == 0;
    }

    // 1. ESM fixed-length arrays (FGGS 50 / FGGA 30 / FGTS 50, FNAM u16).
    std::array<float, 50> adamFggs{};
    std::array<float, 30> adamFgga{};
    bool haveAdamus = false;
    std::array<float, 50> vajhiraFggs{};
    std::array<float, 30> vajhiraFgga{};
    bool haveVajhira = false;
    bool haveVajhiraCombined = false;
    facegen::FaceGenCoefficients vajhiraCombined{};
    {
        std::ifstream file(esmPath, std::ios::binary);
        std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)),
                                  std::istreambuf_iterator<char>());
        oblivion::ESMFile esm;
        const bool parsed = !data.empty() &&
            esm.parseFromMemory("Oblivion.esm", data.data(), data.size());
        record("real ESM parses", parsed, esmPath);
        if (parsed) {
            size_t countFggs = 0, countFgga = 0, countFgts = 0;
            const oblivion::NPCData* abhuki = nullptr;
            const oblivion::NPCData* amusei = nullptr;
            const oblivion::NPCData* adamus = nullptr;
            const oblivion::NPCData* vajhira = nullptr;
            const oblivion::RaceData* khajiitRace = nullptr;
            const oblivion::RaceData* imperialRace = nullptr;
            for (const auto& npc : esm.getNPCs()) {
                if (npc.hasFggs) ++countFggs;
                if (npc.hasFgga) ++countFgga;
                if (npc.hasFgts) ++countFgts;
                if (npc.formID == 0x000389B8) abhuki = &npc;
                if (npc.formID == 0x0003563B) amusei = &npc;
                if (npc.formID == 0x0002FB2B) adamus = &npc;
                if (npc.formID == 0x0001EC5D) vajhira = &npc;
            }
            for (const auto& race : esm.getRaces()) {
                if (race.formID == 0x000223C7) khajiitRace = &race;
                if (race.formID == 0x00000907) imperialRace = &race;
            }
            record("FGGS 2482 fixed f32[50]", countFggs == 2482,
                   std::to_string(countFggs));
            record("FGGA 2482 fixed f32[30]", countFgga == 2482,
                   std::to_string(countFgga));
            record("FGTS 2482 fixed f32[50]", countFgts == 2482,
                   std::to_string(countFgts));
            record("Abhuki found", abhuki != nullptr);
            if (abhuki) {
                record("Abhuki FGGS[0..2]",
                       near(abhuki->fggs[0], -0.602076f) &&
                           near(abhuki->fggs[1], 0.962397f) &&
                           near(abhuki->fggs[2], -0.526373f),
                       std::to_string(abhuki->fggs[0]));
                record("Abhuki FGGA[0..2]",
                       near(abhuki->fgga[0], 0.562962f) &&
                           near(abhuki->fgga[1], 0.432850f) &&
                           near(abhuki->fgga[2], 0.633354f));
                record("Abhuki FGTS[0..2]",
                       near(abhuki->fgts[0], 2.959997f) &&
                           near(abhuki->fgts[1], -0.670646f) &&
                           near(abhuki->fgts[2], 1.168406f));
                record("Abhuki FNAM 0x5B54", abhuki->faceRace == 0x5B54,
                       std::to_string(abhuki->faceRace));
            }
            record("Amusei FGGS[0..2]",
                   amusei && near(amusei->fggs[0], 3.092390f) &&
                       near(amusei->fggs[1], -0.078326f) &&
                       near(amusei->fggs[2], 1.653223f));
            record("Adamus FGGS[0..2]",
                   adamus && near(adamus->fggs[0], -0.482817f) &&
                       near(adamus->fggs[1], 0.728797f) &&
                       near(adamus->fggs[2], -0.061579f));
            record("Adamus FGGA[0..2]",
                   adamus && near(adamus->fgga[0], 0.804752f) &&
                       near(adamus->fgga[1], -1.999167f) &&
                       near(adamus->fgga[2], -0.346994f));
            record("Adamus FGTS[0..2]",
                   adamus && near(adamus->fgts[0], -1.262023f) &&
                       near(adamus->fgts[1], -1.794820f) &&
                       near(adamus->fgts[2], -1.651039f));
            record("Adamus FNAM 0x358E",
                   adamus && adamus->faceRace == 0x358E);
            if (adamus) {
                adamFggs = adamus->fggs;
                adamFgga = adamus->fgga;
                haveAdamus = true;
            }

            // #288 S0/S1: Vajhira (Khajiit) and RACE f32 arrays (v1007 §3).
            record("Vajhira found", vajhira != nullptr);
            if (vajhira) {
                record("Vajhira FGGS[0..2]",
                       near(vajhira->fggs[0], 0.457564f) &&
                           near(vajhira->fggs[1], 0.565687f) &&
                           near(vajhira->fggs[2], -0.223458f),
                       std::to_string(vajhira->fggs[0]));
                record("Vajhira FGGA[0..2]",
                       near(vajhira->fgga[0], 0.185248f) &&
                           near(vajhira->fgga[1], 1.346920f) &&
                           near(vajhira->fgga[2], 0.259339f));
                record("Vajhira FGTS[0..2]",
                       near(vajhira->fgts[0], 0.392587f) &&
                           near(vajhira->fgts[1], 0.129142f) &&
                           near(vajhira->fgts[2], -0.758675f));
                record("Vajhira FNAM 0x5B54", vajhira->faceRace == 0x5B54,
                       std::to_string(vajhira->faceRace));
                vajhiraFggs = vajhira->fggs;
                vajhiraFgga = vajhira->fgga;
                haveVajhira = true;
            }
            record("Khajiit RACE found", khajiitRace != nullptr);
            if (khajiitRace) {
                bool all50 = true;
                for (float v : khajiitRace->fggs) if (v == 0.0f) all50 = false;
                bool allZero30 = true;
                for (float v : khajiitRace->fgga) if (v != 0.0f) allZero30 = false;
                bool allZeroTs = true;
                for (float v : khajiitRace->fgts) if (v != 0.0f) allZeroTs = false;
                record("Khajiit RACE FGGS/FGGA/FGTS decoded",
                       khajiitRace->hasFggs && khajiitRace->hasFgga &&
                           khajiitRace->hasFgts);
                record("Khajiit RACE FGGS[0..2]",
                       near(khajiitRace->fggs[0], -0.285000f) &&
                           near(khajiitRace->fggs[1], -2.378206f) &&
                           near(khajiitRace->fggs[2], 4.592457f),
                       std::to_string(khajiitRace->fggs[0]));
                record("Khajiit RACE FGGS all 50 nonzero", all50);
                record("Khajiit RACE FGGA all 30 zero", allZero30);
                // Real ESM probe 2026-12-19: Khajiit RACE FGTS payload is
                // present (200 B) but all 50 values are 0.
                record("Khajiit RACE FGTS all 50 zero", allZeroTs);
            }
            if (imperialRace) {
                bool impAllZero = true;
                for (float v : imperialRace->fggs) if (v != 0.0f) impAllZero = false;
                for (float v : imperialRace->fgga) if (v != 0.0f) impAllZero = false;
                record("Imperial RACE FGGS/FGGA all zero",
                       imperialRace->hasFggs && imperialRace->hasFgga &&
                           impAllZero);
                record("Imperial RACE FGTS[0..2] decoded",
                       imperialRace->hasFgts &&
                           near(imperialRace->fgts[0], -1.086666f) &&
                           near(imperialRace->fgts[1], -0.111132f) &&
                           near(imperialRace->fgts[2], 0.858741f),
                       std::to_string(imperialRace->fgts[0]));
            }
            if (vajhira && khajiitRace) {
                facegen::FaceGenCoefficients raceCoeffs;
                raceCoeffs.geometrySymmetric = khajiitRace->fggs;
                raceCoeffs.geometryAsymmetric = khajiitRace->fgga;
                raceCoeffs.textureSymmetric = khajiitRace->fgts;
                facegen::FaceGenCoefficients npcCoeffs;
                npcCoeffs.geometrySymmetric = vajhira->fggs;
                npcCoeffs.geometryAsymmetric = vajhira->fgga;
                npcCoeffs.textureSymmetric = vajhira->fgts;
                vajhiraCombined =
                    facegen::combineRaceAndNpc(raceCoeffs, npcCoeffs);
                haveVajhiraCombined = true;
                record("Vajhira RACE+NPC combined FGGS[0..2]",
                       near(vajhiraCombined.geometrySymmetric[0], 0.172565f) &&
                           near(vajhiraCombined.geometrySymmetric[1], -1.812519f) &&
                           near(vajhiraCombined.geometrySymmetric[2], 4.368999f),
                       std::to_string(vajhiraCombined.geometrySymmetric[0]));
                record("Vajhira RACE+NPC combined FGGA[0..2]",
                       near(vajhiraCombined.geometryAsymmetric[0], 0.185248f) &&
                           near(vajhiraCombined.geometryAsymmetric[1], 1.346920f) &&
                           near(vajhiraCombined.geometryAsymmetric[2], 0.259339f));
            }
        }
    }

    // 2. Meshes BSA sidecar lookup by NIF filename.
    AssetManager assets;
    const bool opened = assets.loadArchive(bsaPath);
    record("Meshes BSA opens", opened, bsaPath);
    if (opened) {
        std::error_code ec;
        const fs::path emptyDir = fs::temp_directory_path(ec) / "oblivion_facegen_no_loose";
        fs::create_directories(emptyDir, ec);
        assets.setDataPath(emptyDir.string());

        const auto egmFiles = assets.findFilesByExtension("egm");
        const auto egtFiles = assets.findFilesByExtension("egt");
        const auto triFiles = assets.findFilesByExtension("tri");
        record("EGM 141 in Meshes BSA", egmFiles.size() == 141,
               std::to_string(egmFiles.size()));
        record("EGT 20 in Meshes BSA", egtFiles.size() == 20,
               std::to_string(egtFiles.size()));
        record("TRI 85 in Meshes BSA", triFiles.size() == 85,
               std::to_string(triFiles.size()));

        record("sidecarPath replaces last extension",
               facegen::sidecarPathForNif(
                   "Characters\\Khajiit\\HeadKhajiit.NIF", "egm") ==
                   "Characters\\Khajiit\\HeadKhajiit.egm");
        record("sidecarPath rejects no-extension path",
               facegen::sidecarPathForNif("meshes/noext", "egm").empty());

        facegen::FaceGenSidecars sc;
        facegen::loadSidecars(assets, "meshes/characters/imperial/headhuman.nif", sc);
        record("Imperial sidecars all present",
               sc.hasEgm && sc.hasEgt && sc.hasTri);
        record("Imperial EGM header 1736/50/30",
               sc.egm.vertexCount == 1736 && sc.egm.symmetricModes == 50 &&
                   sc.egm.asymmetricModes == 30 &&
                   sc.egm.basisVersion == 2001060901u &&
                   sc.egm.scales.size() == 80);
        record("Imperial EGT header 256x256/50/0/v81",
               sc.egt.width == 256 && sc.egt.height == 256 &&
                   sc.egt.symmetricModes == 50 && sc.egt.asymmetricModes == 0 &&
                   sc.egt.textureBasisVersion == 81);
        record("Imperial TRI V/T/K/Md/Ms",
               sc.tri.vertexCount == 1275 && sc.tri.triangleCount == 2402 &&
                   sc.tri.kStatVertices == 461 &&
                   sc.tri.morphDifferenceCount == 36 &&
                   sc.tri.morphStatCount == 6 &&
                   sc.tri.vertices.size() == 1736 &&
                   sc.tri.vertices.size() == sc.egm.vertexCount);

        facegen::FaceGenSidecars khajiit;
        facegen::loadSidecars(assets,
                              "meshes/characters/khajiit/headkhajiit.nif",
                              khajiit);
        record("Khajiit EGM/TRI share 1820 vertices",
               khajiit.hasEgm && khajiit.hasTri &&
                   khajiit.egm.vertexCount == 1820 &&
                   khajiit.tri.vertexCount == 1501 &&
                   khajiit.tri.kStatVertices == 319 &&
                   khajiit.tri.vertices.size() == 1820);
        record("Khajiit TRI Md/Ms 35/6",
               khajiit.tri.morphDifferenceCount == 35 &&
                   khajiit.tri.morphStatCount == 6);

        // 2b. #288 S3 acceptance: real HeadKhajiit.NIF (1501 vertices) vs
        // HeadKhajiit.egm (V=1820) with Vajhira's RACE+NPC coefficients.
        {
            std::vector<uint8_t> nifBytes = assets.loadFileData(
                "meshes/characters/khajiit/headkhajiit.nif");
            NIFParser nifParser;
            const bool nifParsed = !nifBytes.empty() &&
                                   nifParser.parseFromData(nifBytes);
            std::vector<std::array<float, 3>> nifVertices;
            if (nifParsed) {
                for (const auto& geometry : nifParser.extractAllGeometry()) {
                    for (const auto& v : geometry.vertices) {
                        nifVertices.push_back({v.x, v.y, v.z});
                    }
                }
            }
            record("Khajiit NIF HeadKhajiit 1501 vertices",
                   nifParsed && nifVertices.size() == 1501,
                   std::to_string(nifVertices.size()));
            if (haveVajhira && haveVajhiraCombined && khajiit.hasEgm &&
                nifVertices.size() == 1501 &&
                nifVertices.size() <= khajiit.egm.vertexCount) {
                std::array<float, 50> zero50{};
                std::array<float, 30> zero30{};
                auto base = nifVertices;
                auto zero = base;
                record("Vajhira NIF zero coefficients unchanged",
                       facegen::applyEgm(khajiit.egm, zero50, zero30, zero) &&
                           zero == base);
                auto first = base;
                auto second = base;
                facegen::EgmApplyStats stats;
                const bool appliedFirst = facegen::applyEgm(
                    khajiit.egm, vajhiraCombined.geometrySymmetric,
                    vajhiraCombined.geometryAsymmetric, first, &stats);
                const bool appliedSecond = facegen::applyEgm(
                    khajiit.egm, vajhiraCombined.geometrySymmetric,
                    vajhiraCombined.geometryAsymmetric, second);
                record("Vajhira NIF 1501 vs EGM 1820 apply", appliedFirst);
                record("Vajhira NIF same input twice identical",
                       appliedSecond && first == second);
                const float dx = first[0][0] - base[0][0];
                const float dy = first[0][1] - base[0][1];
                const float dz = first[0][2] - base[0][2];
                record("Vajhira v0 displacement RACE+NPC",
                       near(dx, -0.140104f, 1e-4f) &&
                           near(dy, 0.164535f, 1e-4f) &&
                           near(dz, 0.136399f, 1e-4f),
                       std::to_string(dx) + "," + std::to_string(dy) + "," +
                           std::to_string(dz));
                record("Vajhira EGM stats 80 modes/1501 applied/changed>0",
                       stats.modesApplied == 80 &&
                           stats.appliedVertices == 1501 &&
                           stats.verticesChanged > 0 && stats.maxDelta > 0.0f,
                       std::to_string(stats.modesApplied) + "/" +
                           std::to_string(stats.appliedVertices) + "/" +
                           std::to_string(stats.verticesChanged));
                // NPC-only coefficients give a different v0 displacement, so
                // this pins the RACE+NPC sum (v1007 §3).
                auto npcOnly = base;
                const bool appliedNpc = facegen::applyEgm(
                    khajiit.egm, vajhiraFggs, vajhiraFgga, npcOnly);
                const float ndx = npcOnly[0][0] - base[0][0];
                const float ndy = npcOnly[0][1] - base[0][1];
                const float ndz = npcOnly[0][2] - base[0][2];
                record("Vajhira v0 displacement NPC-only differs",
                       appliedNpc && near(ndx, -0.064614f, 1e-4f) &&
                           near(ndy, 0.033996f, 1e-4f) &&
                           near(ndz, 0.002723f, 1e-4f),
                       std::to_string(ndx) + "," + std::to_string(ndy) + "," +
                           std::to_string(ndz));
            }
        }

        facegen::FaceGenSidecars missing;
        facegen::loadSidecars(assets, "meshes/characters/none/missing.nif", missing);
        record("missing sidecars are not an error",
               !missing.hasEgm && !missing.hasEgt && !missing.hasTri);

        // 3. Apply geometry/chroma (needs Adamus coefficients from ESM).
        if (sc.hasEgm && sc.hasTri && sc.egm.vertexCount == sc.tri.vertices.size()) {
            std::array<float, 50> zero50{};
            std::array<float, 30> zero30{};
            auto base = sc.tri.vertices;
            auto vertices = base;
            record("EGM all-zero coefficients keep base vertices",
                   facegen::applyEgm(sc.egm, zero50, zero30, vertices) &&
                       vertices == base);

            std::array<float, 50> sym{};
            std::array<float, 30> asym{};
            sym[0] = 0.75f;
            asym[2] = -0.5f;
            auto first = base;
            auto second = base;
            record("EGM apply returns true",
                   facegen::applyEgm(sc.egm, sym, asym, first));
            facegen::applyEgm(sc.egm, sym, asym, second);
            record("same input twice produces identical vertices", first == second);
            bool changed = false;
            for (size_t i = 0; i < first.size(); ++i) {
                if (first[i] != base[i]) { changed = true; break; }
            }
            record("nonzero coefficient displaces vertices", changed);
            // Vertex 0 expected from the format formula (mode 0 sym + 50 asym).
            std::array<float, 3> expected = base[0];
            const size_t V = sc.egm.vertexCount;
            expected[0] += static_cast<float>(sc.egm.deltas[0 * V * 3 + 0]) *
                           sc.egm.scales[0] * sym[0];
            expected[1] += static_cast<float>(sc.egm.deltas[0 * V * 3 + 1]) *
                           sc.egm.scales[0] * sym[0];
            expected[2] += static_cast<float>(sc.egm.deltas[0 * V * 3 + 2]) *
                           sc.egm.scales[0] * sym[0];
            const size_t asymMode = 50 + 2;
            const size_t off = asymMode * V * 3;
            for (int k = 0; k < 3; ++k) {
                expected[k] += static_cast<float>(sc.egm.deltas[off + k]) *
                               sc.egm.scales[asymMode] * asym[2];
            }
            record("vertex 0 matches delta*scale*coeff",
                   near(first[0][0], expected[0], 1e-4f) &&
                       near(first[0][1], expected[1], 1e-4f) &&
                       near(first[0][2], expected[2], 1e-4f));

            if (haveAdamus) {
                // Acceptance: same NPC twice -> identical vertices; zero
                // coefficients -> base face unchanged.
                auto npcFirst = base;
                auto npcSecond = base;
                record("Adamus coefficients apply",
                       facegen::applyEgm(sc.egm, adamFggs, adamFgga,
                                         npcFirst) &&
                           facegen::applyEgm(sc.egm, adamFggs, adamFgga,
                                             npcSecond));
                record("same NPC twice produces identical vertices",
                       npcFirst == npcSecond);
                record("Adamus coefficients change vertices",
                       npcFirst != base);
                auto zeroFace = base;
                record("slider-zero (zero coeffs) equals base face",
                       facegen::applyEgm(sc.egm, zero50, zero30, zeroFace) &&
                           zeroFace == base);
            }
        }

        if (sc.hasEgt) {
            const size_t pixels =
                static_cast<size_t>(sc.egt.width) * sc.egt.height;
            std::array<float, 50> zero50{};
            std::array<float, 30> zero30{};
            std::vector<std::array<float, 3>> basePixels(
                pixels, std::array<float, 3>{100.0f, 120.0f, 140.0f});
            auto px = basePixels;
            record("EGT all-zero coefficients keep base pixels",
                   facegen::applyEgt(sc.egt, zero50, zero30, px) &&
                       px == basePixels);
            std::array<float, 50> sym{};
            sym[0] = 1.0f;
            auto a = basePixels;
            auto b = basePixels;
            record("EGT apply deterministic",
                   facegen::applyEgt(sc.egt, sym, zero30, a) &&
                       facegen::applyEgt(sc.egt, sym, zero30, b) && a == b);
            record("EGT nonzero coefficient changes pixels", a != basePixels);
        }
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs =
        std::chrono::duration<float, std::milli>(t1 - t0).count();
    std::printf("[FaceGenSidecarTests] finished in %.1f ms\n", totalMs);
    return getFailCount() == 0;
}
