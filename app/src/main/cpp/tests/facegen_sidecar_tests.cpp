// #288 real-data/apply checks for FaceGen sidecars.
//
// Uses Oblivion.esm for the fixed FGGS/FGGA/FGTS arrays and Oblivion - Meshes.bsa
// for EGM/EGT/TRI lookup by NIF path. Skips cleanly only when neither the ESM
// nor the Meshes archive can be found.

#include "facegen_sidecar_tests.h"

#include "../assets/asset_manager.h"
#include "../assets/esm_reader.h"
#include "../character/facegen_sidecar.h"

#include <array>
#include <chrono>
#include <cmath>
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
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no ESM/Meshes BSA found)";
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

    const std::string esmPath = resolveEsmPath();
    const std::string bsaPath = resolveMeshesBsaPath();
    if (esmPath.empty() || bsaPath.empty()) {
        skipped = true;
        std::printf("[FaceGenSidecarTests] 0 run / SKIPPED (no ESM or Meshes BSA found)\n");
        return true;
    }

    // 1. ESM fixed-length arrays (FGGS 50 / FGGA 30 / FGTS 50, FNAM u16).
    std::array<float, 50> adamFggs{};
    std::array<float, 30> adamFgga{};
    bool haveAdamus = false;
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
            for (const auto& npc : esm.getNPCs()) {
                if (npc.hasFggs) ++countFggs;
                if (npc.hasFgga) ++countFgga;
                if (npc.hasFgts) ++countFgts;
                if (npc.formID == 0x000389B8) abhuki = &npc;
                if (npc.formID == 0x0003563B) amusei = &npc;
                if (npc.formID == 0x0002FB2B) adamus = &npc;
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
