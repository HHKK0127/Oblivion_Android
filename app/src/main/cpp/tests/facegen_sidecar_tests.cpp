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
#include "../character/facegen_animation.h"
#include "../character/facegen_chargen.h"
#include "../character/facegen_coefficients.h"
#include "../character/facegen_head.h"
#include "../character/facegen_sidecar.h"
#include "../character/facegen_sictl.h"
#include "../character/facegen_texture.h"
#include "../game/npc_manager.h"
#include "../ui/race_sex_panel.h"

#include <GLES3/gl3.h>

#include <algorithm>
#include <array>
#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iterator>
#include <vector>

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

std::string resolveMiscBsaPath() {
    std::error_code ec;
    if (const char* direct = std::getenv("OBLIVION_TEST_MISC_BSA")) {
        if (*direct != '\0' && fs::exists(direct, ec)) return direct;
    }
    if (const char* dataDir = std::getenv("OBLIVION_DATA_DIR")) {
        const fs::path candidate = fs::path(dataDir) / "Oblivion - Misc.bsa";
        if (fs::exists(candidate, ec)) return candidate.string();
    }
    const fs::path steamDefault =
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Misc.bsa";
    if (fs::exists(steamDefault, ec)) return steamDefault.string();
    return {};
}

bool near(float a, float b, float eps = 1e-4f) {
    return std::fabs(a - b) <= eps;
}

bool near3(const std::array<float, 3>& value, float x, float y, float z,
           float eps = 1e-4f) {
    return near(value[0], x, eps) && near(value[1], y, eps) &&
           near(value[2], z, eps);
}

bool allowNoRealData() {
    const char* v = std::getenv("OBLIVION_ALLOW_NO_REAL_DATA");
    return v != nullptr && std::strcmp(v, "1") == 0;
}

// #288 LT-3b S6: instrumented fake GL so the EGT texture upload and fallback
// selection are asserted on the actual GL calls (the host GL stubs are no-ops).
struct FakeFaceGenGlState {
    uint32_t nextId = 100;
    int genCalls = 0;
    int activeTextureCalls = 0;
    uint32_t lastActiveTexture = 0;
    int bindCalls = 0;
    uint32_t lastBindTarget = 0;
    uint32_t lastBoundTexture = 0;
    int texImageCalls = 0;
    int32_t lastInternalFormat = 0;
    int32_t lastWidth = 0;
    int32_t lastHeight = 0;
    int32_t lastBorder = -1;
    uint32_t lastFormat = 0;
    uint32_t lastType = 0;
    std::vector<uint8_t> lastPixels;
    int texParameterCalls = 0;
    int generateMipmapCalls = 0;
};
FakeFaceGenGlState g_fakeGl;

void fakeGenTextures(int32_t count, uint32_t* ids) {
    ++g_fakeGl.genCalls;
    for (int32_t i = 0; i < count; ++i) {
        ids[i] = g_fakeGl.nextId++;
    }
}

void fakeActiveTexture(uint32_t unit) {
    ++g_fakeGl.activeTextureCalls;
    g_fakeGl.lastActiveTexture = unit;
}

void fakeBindTexture(uint32_t target, uint32_t texture) {
    ++g_fakeGl.bindCalls;
    g_fakeGl.lastBindTarget = target;
    g_fakeGl.lastBoundTexture = texture;
}

void fakeTexImage2D(uint32_t /*target*/, int32_t /*level*/,
                     int32_t internalFormat, int32_t width, int32_t height,
                     int32_t border, uint32_t format, uint32_t type,
                     const void* pixels) {
    ++g_fakeGl.texImageCalls;
    g_fakeGl.lastInternalFormat = internalFormat;
    g_fakeGl.lastWidth = width;
    g_fakeGl.lastHeight = height;
    g_fakeGl.lastBorder = border;
    g_fakeGl.lastFormat = format;
    g_fakeGl.lastType = type;
    g_fakeGl.lastPixels.clear();
    if (pixels && width > 0 && height > 0 &&
        format == GL_RGBA && type == GL_UNSIGNED_BYTE) {
        const size_t bytes =
            static_cast<size_t>(width) * static_cast<size_t>(height) * 4u;
        const auto* src = static_cast<const uint8_t*>(pixels);
        g_fakeGl.lastPixels.assign(src, src + bytes);
    }
}

void fakeTexParameteri(uint32_t, uint32_t, int32_t) {
    ++g_fakeGl.texParameterCalls;
}

void fakeGenerateMipmap(uint32_t) { ++g_fakeGl.generateMipmapCalls; }

void fakeDeleteTextures(int32_t, const uint32_t*) {}

facegen::FaceGenGlApi makeFakeGlApi() {
    return {
        &fakeGenTextures,       &fakeActiveTexture,
        &fakeBindTexture,       &fakeTexImage2D,
        &fakeTexParameteri,     &fakeGenerateMipmap,
        &fakeDeleteTextures,
    };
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

        // #288 S2 synthetic clamp / target / update checks.
        record("S2 clamp match uses UNAM else 3.0",
               facegen::resolveShapeClamp(true, 4.0f, 2.0f) == 2.0f &&
                   facegen::resolveShapeClamp(true, 4.0f, 0.0f) == 3.0f);
        record("S2 clamp mismatch uses PNAM else 5.0",
               facegen::resolveShapeClamp(false, 4.0f, 2.0f) == 4.0f &&
                   facegen::resolveShapeClamp(false, 0.0f, 2.0f) == 5.0f);
        record("S2 slider target Shape/Tone",
               near(facegen::sliderTargetValue(0, 0.25f, true, 0.0f, 0.0f),
                    -1.5f) &&
                   near(facegen::sliderTargetValue(1, 0.75f, false, 0.0f,
                                                  0.0f),
                        5.0f));

        // #288 LT-3a S2: slider binding table + ChargenFaceGenInput wiring.
        {
            const auto& bindings = facegen::chargenSliderBindings();
            int nonMorph = 0, shapeCount = 0, toneCount = 0;
            bool shapeSeen[55] = {};
            bool toneSeen[32] = {};
            bool bindingShape = true;
            for (const auto& b : bindings) {
                if (b.selector < 0) {
                    ++nonMorph;
                    if (b.controlIndex != -1) bindingShape = false;
                } else if (b.selector == 0) {
                    ++shapeCount;
                    if (b.controlIndex < 0 || b.controlIndex > 54) {
                        bindingShape = false;
                    } else {
                        shapeSeen[b.controlIndex] = true;
                    }
                } else if (b.selector == 1) {
                    ++toneCount;
                    if (b.controlIndex < 0 || b.controlIndex > 31) {
                        bindingShape = false;
                    } else {
                        toneSeen[b.controlIndex] = true;
                    }
                } else {
                    bindingShape = false;
                }
            }
            int coveredShape = 0, coveredTone = 0;
            for (bool seen : shapeSeen) if (seen) ++coveredShape;
            for (bool seen : toneSeen) if (seen) ++coveredTone;
            record("S2 wiring bindings 6 non-morph / 55 Shape / 29 Tone",
                   bindings.size() == 90 && nonMorph == 6 &&
                       shapeCount == 55 && toneCount == 29 && bindingShape,
                   std::to_string(nonMorph) + "/" + std::to_string(shapeCount) +
                       "/" + std::to_string(toneCount));
            record("S2 wiring bindings cover Shape 0..54 and Tone 29 controls",
                   coveredShape == 55 && coveredTone == 29 &&
                       bindings[0].selector == -1 &&
                       bindings[11].selector == 0 &&
                       bindings[11].controlIndex == 0 &&
                       bindings[61].selector == 1 &&
                       bindings[61].controlIndex == 6 &&
                       bindings[66].selector == 1 &&
                       bindings[66].controlIndex == 0 &&
                       bindings[89].selector == 1 &&
                       bindings[89].controlIndex == 26);

            facegen::SiCtlData synth;
            synth.modeCounts = {50, 30, 50, 0};
            synth.groups[0].resize(1);
            synth.groups[0][0].weights.assign(50, 0.0f);
            synth.groups[0][0].weights[0] = 1.0f;
            synth.groups[2].resize(1);
            synth.groups[2][0].weights.assign(50, 0.0f);
            synth.groups[2][0].weights[2] = 1.0f;
            facegen::FaceGenCoefficients init;
            init.geometrySymmetric[0] = 0.5f;
            init.geometryAsymmetric[0] = 0.25f;
            init.textureSymmetric[2] = 1.0f;
            facegen::ChargenFaceGenInput input;
            const bool initOk =
                input.initialize(synth, init, 0.0f, 0.0f) && input.ready();
            const facegen::ChargenSliderUpdate non =
                input.onSliderChanged(0, 0.5f);
            record("S2 wiring non-morph slider leaves coefficients unchanged",
                   initOk && non.kind == facegen::ChargenSliderKind::None &&
                       input.coefficients().geometrySymmetric ==
                           init.geometrySymmetric &&
                       input.coefficients().geometryAsymmetric ==
                           init.geometryAsymmetric &&
                       input.coefficients().textureSymmetric ==
                           init.textureSymmetric);
            const facegen::ChargenSliderUpdate shapeUpdate =
                input.onSliderChanged(11, 1.0f);
            record("S2 wiring Shape ordinal 11 -> control 0 target 3.0",
                   shapeUpdate.kind == facegen::ChargenSliderKind::Shape &&
                       shapeUpdate.selector == 0 &&
                       shapeUpdate.controlIndex == 0 &&
                       near(shapeUpdate.target, 3.0f) &&
                       near(input.coefficients().geometrySymmetric[0], 3.0f) &&
                       near(shapeUpdate.delta.geometrySymmetric[0], 2.5f) &&
                       input.coefficients().geometryAsymmetric ==
                           init.geometryAsymmetric &&
                       input.coefficients().textureSymmetric ==
                           init.textureSymmetric);
            const facegen::ChargenSliderUpdate toneUpdate =
                input.onSliderChanged(66, 0.75f);
            record("S2 wiring Tone ordinal 66 -> control 0 target 5.0 (FGTS only)",
                   toneUpdate.kind == facegen::ChargenSliderKind::Tone &&
                       toneUpdate.selector == 1 &&
                       toneUpdate.controlIndex == 0 &&
                       near(toneUpdate.target, 5.0f) &&
                       near(input.coefficients().textureSymmetric[2], 5.0f) &&
                       near(toneUpdate.delta.textureSymmetric[2], 4.0f) &&
                       near(input.coefficients().geometrySymmetric[0], 3.0f));
            const facegen::ChargenSliderUpdate clampUpdate =
                input.onSliderChanged(11, -1.0f);
            record("S2 wiring clamps UI value to [0,1]",
                   clampUpdate.kind == facegen::ChargenSliderKind::Shape &&
                       near(clampUpdate.target, -3.0f) &&
                       near(input.coefficients().geometrySymmetric[0], -3.0f));
        }

        // #288 LT-3a S2: RaceSexPanel slider change tick wiring.
        {
            RaceSexPanel panel;
            panel.init();
            std::vector<int> sliderIds;
            for (const auto& e : panel.elements()) {
                if (e.type == RaceSexPanel::ElemType::Slider) {
                    sliderIds.push_back(e.id);
                }
            }
            struct SliderCall {
                int ordinal;
                float value;
            };
            std::vector<SliderCall> calls;
            panel.setOnSliderChanged([&calls](int ordinal, float value) {
                calls.push_back({ordinal, value});
            });
            const bool idOk = sliderIds.size() == 90 &&
                              panel.sliderOrdinalForId(sliderIds[11]) == 11 &&
                              panel.sliderOrdinalForId(sliderIds[0]) == 0;
            const bool setOk = panel.setSliderValue(sliderIds[11], 1.0f);
            const bool deferred = calls.empty();
            panel.update(0.0f);
            const bool firedOnce =
                calls.size() == 1 && calls[0].ordinal == 11 &&
                calls[0].value == 1.0f;
            panel.update(0.0f);
            const bool noRepeat = calls.size() == 1;
            panel.setSliderValue(sliderIds[11], 5.0f);
            const bool rangeClamp =
                panel.find_element(sliderIds[11])->value == 1.0f;
            panel.update(0.0f);
            const bool clampedNoChange = calls.size() == 1;
            panel.setSliderValue(sliderIds[11], -2.0f);
            const bool lowClamp =
                panel.find_element(sliderIds[11])->value == 0.0f;
            panel.update(0.0f);
            const bool clampedZero = calls.size() == 2 &&
                                     calls[1].ordinal == 11 &&
                                     calls[1].value == 0.0f;
            record("S2 wiring panel tick defers callback once, clamps [0,1]",
                   idOk && setOk && deferred && firedOnce && noRepeat &&
                       rangeClamp && clampedNoChange && lowClamp &&
                       clampedZero);
        }

        // #288 LT-3a S7: BSFaceGenAnimationData per-frame publish + default.
        {
            facegen::FaceGenAnimationData anim;
            const facegen::FaceGenAnimationWeights zero;
            const bool ctorZero =
                anim.getterWeights().expression == zero.expression &&
                anim.getterWeights().modifier == zero.modifier &&
                anim.getterWeights().phoneme == zero.phoneme &&
                anim.getterWeights().custom == zero.custom;
            anim.updatePerFrame(0.016f, nullptr);
            const bool nullZero =
                anim.getterWeights().expression == zero.expression &&
                anim.getterWeights().modifier == zero.modifier &&
                anim.getterWeights().phoneme == zero.phoneme &&
                anim.getterWeights().custom == zero.custom &&
                anim.frameCount() == 1 && !anim.hasExternalWeights();
            facegen::FaceGenAnimationWeights ext;
            ext.expression[5] = 0.5f;
            ext.modifier[0] = 0.25f;
            anim.updatePerFrame(0.016f, &ext);
            const bool published =
                anim.getterWeights().expression[5] == 0.5f &&
                anim.getterWeights().modifier[0] == 0.25f &&
                anim.getterWeights().phoneme == zero.phoneme &&
                anim.getterWeights().custom == zero.custom &&
                anim.frameCount() == 2 && anim.hasExternalWeights();
            anim.updatePerFrame(0.016f, nullptr);
            const bool cleared =
                anim.getterWeights().expression == zero.expression &&
                anim.getterWeights().modifier == zero.modifier &&
                anim.frameCount() == 3 && !anim.hasExternalWeights();
            record("S7 wiring per-frame update publishes external weights / defaults zero",
                   ctorZero && nullZero && published && cleared);
        }

        // #288 S6 face DDS path template/fallback (synthetic existence).
        record("S6 faceDdsPath male exact",
               facegen::faceDdsPath("Characters\\Khajiit\\HeadKhajiit.dds",
                                    false, 30, nullptr) ==
                   "Textures\\Characters\\Khajiit\\HeadKhajiitM30.dds");
        record("S6 faceDdsPath female exact",
               facegen::faceDdsPath("Characters\\Khajiit\\HeadKhajiit.dds",
                                    true, 30, nullptr) ==
                   "Textures\\Characters\\Khajiit\\HeadKhajiitF30.dds");
        bool sawFallback = false;
        const std::string fallback = facegen::faceDdsPath(
            "Characters\\Khajiit\\HeadKhajiit.dds", false, 35,
            [&](const std::string& path) {
                if (path.find("HeadKhajiitM20.dds") != std::string::npos) {
                    sawFallback = true;
                    return true;
                }
                return false;
            });
        record("S6 faceDdsPath falls back in 10 steps",
               sawFallback &&
                   fallback ==
                       "Textures\\Characters\\Khajiit\\HeadKhajiitM20.dds");
        record("S6 faceDdsPath rejects age >100 / missing extension",
               facegen::faceDdsPath("Characters\\Khajiit\\HeadKhajiit.dds",
                                    false, 101, nullptr)
                       .empty() &&
                   facegen::faceDdsPath("Characters\\Khajiit\\HeadKhajiit",
                                        false, 30, nullptr)
                       .empty());

        // #288 S7 synthetic Ms-over-Md precedence and weight range.
        {
            facegen::TriData tri;
            tri.vertexCount = 2;
            tri.kStatVertices = 1;
            tri.morphDifferenceCount = 1;
            tri.morphStatCount = 1;
            tri.vertices = {{{0.0f, 0.0f, 0.0f},
                             {1.0f, 0.0f, 0.0f},
                             {5.0f, 0.0f, 0.0f}}};
            facegen::TriMorphDifference md;
            md.label = "BlinkLeft";
            md.scale = 1.0f;
            md.deltas = {{{100.0f, 0.0f, 0.0f}, {100.0f, 0.0f, 0.0f}}};
            tri.differences.push_back(md);
            facegen::TriMorphStat ms;
            ms.label = "BlinkLeft";
            ms.vertexIndices = {1};
            ms.sourceVertexStart = 2;
            tri.stats.push_back(ms);
            std::vector<std::array<float, 3>> base = {
                {0.0f, 0.0f, 0.0f}, {1.0f, 0.0f, 0.0f}};
            facegen::FaceGenAnimationWeights weights;
            weights.modifier[0] = 1.0f;
            std::vector<std::array<float, 3>> out;
            const bool applied =
                facegen::applyTriMorphs(tri, weights, base, out);
            record("S7 Ms overrides Md for same label",
                   applied && near3(out[1], 5.0f, 0.0f, 0.0f));
            weights.modifier[0] = 0.0f;
            std::vector<std::array<float, 3>> zero;
            record("S7 zero weight keeps base vertices",
                   facegen::applyTriMorphs(tri, weights, base, zero) &&
                       zero == base);
            weights.modifier[0] = 1.5f;
            std::vector<std::array<float, 3>> over;
            record("S7 weight outside 0<w<=1 is skipped",
                   facegen::applyTriMorphs(tri, weights, base, over) &&
                       over == base);
        }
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

    // #288 LT-3b S6: GPU texture upload / shader selection / default fallback.
    // Always-run synthetic checks with an instrumented fake GL.
    {
        const facegen::FaceGenGlApi api = makeFakeGlApi();

        g_fakeGl = FakeFaceGenGlState{};
        facegen::FaceGenTexture def;
        record("S6 GPU default fallback upload 1x1 RGBA8 white",
               facegen::uploadDefaultFaceTexture(def, api) &&
                   def.isUploaded() && def.glTextureId == 100 &&
                   def.width == 1 && def.height == 1 &&
                   def.rgba.size() == 4 && def.rgba[0] == 255 &&
                   def.rgba[1] == 255 && def.rgba[2] == 255 &&
                   def.rgba[3] == 255 && g_fakeGl.genCalls == 1 &&
                   g_fakeGl.texImageCalls == 1 &&
                   g_fakeGl.lastInternalFormat == GL_RGBA &&
                   g_fakeGl.lastFormat == GL_RGBA &&
                   g_fakeGl.lastType == GL_UNSIGNED_BYTE &&
                   g_fakeGl.lastWidth == 1 && g_fakeGl.lastHeight == 1 &&
                   g_fakeGl.lastBorder == 0 &&
                   g_fakeGl.lastPixels == def.rgba &&
                   g_fakeGl.texParameterCalls == 4 &&
                   g_fakeGl.lastBoundTexture == 0);

        // Unloaded EGT (default-constructed HeadPartRuntime::egtTexture) must
        // select and bind the default fallback, not texture 0.
        g_fakeGl = FakeFaceGenGlState{};
        facegen::FaceGenTexture def2;
        facegen::uploadDefaultFaceTexture(def2, api);
        const facegen::FaceGenTexture unloadedEgt;
        bool usedFallback = false;
        record("S6 GPU fallback selects default when EGT unloaded",
               facegen::selectFaceTextureId(unloadedEgt, def2,
                                            &usedFallback) ==
                       def2.glTextureId &&
                   usedFallback);
        g_fakeGl.lastActiveTexture = 0;
        g_fakeGl.lastBoundTexture = 0;
        const uint32_t fallbackBound =
            facegen::bindFaceTexture(unloadedEgt, def2, api, &usedFallback);
        record("S6 GPU fallback binds default on shader unit 0",
               fallbackBound == def2.glTextureId && usedFallback &&
                   g_fakeGl.lastActiveTexture == GL_TEXTURE0 &&
                   g_fakeGl.lastBindTarget == GL_TEXTURE_2D &&
                   g_fakeGl.lastBoundTexture == def2.glTextureId);

        facegen::FaceGenTexture uploadedEgt;
        uploadedEgt.uploaded = true;
        uploadedEgt.glTextureId = 777;
        uploadedEgt.width = 8;
        uploadedEgt.height = 8;
        usedFallback = true;
        record("S6 GPU uploaded EGT is preferred over fallback",
               facegen::selectFaceTextureId(uploadedEgt, def2,
                                            &usedFallback) == 777 &&
                   !usedFallback);
        record("S6 GPU bind uses uploaded EGT on shader unit 0",
               facegen::bindFaceTexture(uploadedEgt, def2, api,
                                        &usedFallback) == 777 &&
                   !usedFallback && g_fakeGl.lastActiveTexture == GL_TEXTURE0 &&
                   g_fakeGl.lastBindTarget == GL_TEXTURE_2D &&
                   g_fakeGl.lastBoundTexture == 777);

        const facegen::FaceGenTexture noTextures;
        usedFallback = true;
        record("S6 GPU no textures returns 0 when both unuploaded",
               facegen::selectFaceTextureId(noTextures, noTextures,
                                            &usedFallback) == 0 &&
                   !usedFallback);

        // Header dimensions drive the GL upload (not a hardcoded 256x256).
        g_fakeGl = FakeFaceGenGlState{};
        facegen::EgtData smallEgt;
        smallEgt.width = 4;
        smallEgt.height = 2;
        smallEgt.symmetricModes = 1;
        smallEgt.scales = {1.0f};
        smallEgt.deltas.assign(1u * 3u * 4u * 2u, 0);
        std::array<float, 50> zeroCoefs{};
        facegen::FaceGenTexture smallTex;
        record("S6 GPU EGT upload uses EGT header dimensions 4x2",
               facegen::uploadEgtTexture(smallEgt, zeroCoefs, smallTex,
                                         api) &&
                   smallTex.isUploaded() && smallTex.width == 4 &&
                   smallTex.height == 2 && smallTex.rgba.size() == 4 * 2 * 4 &&
                   smallTex.rgba[0] == 127 && smallTex.rgba[1] == 127 &&
                   smallTex.rgba[2] == 127 && smallTex.rgba[3] == 127 &&
                   g_fakeGl.texImageCalls == 1 && g_fakeGl.lastWidth == 4 &&
                   g_fakeGl.lastHeight == 2 &&
                   g_fakeGl.lastInternalFormat == GL_RGBA &&
                   g_fakeGl.lastFormat == GL_RGBA &&
                   g_fakeGl.lastType == GL_UNSIGNED_BYTE &&
                   g_fakeGl.lastPixels == smallTex.rgba &&
                   g_fakeGl.generateMipmapCalls == 1 &&
                   g_fakeGl.lastBoundTexture == 0,
               std::to_string(smallTex.width) + "x" +
                   std::to_string(smallTex.height));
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
    std::vector<facegen::HeadPartSpec> khajiitMaleHeadSpecs;
    std::vector<facegen::HeadPartSpec> khajiitFemaleHeadSpecs;
    float khajiitMainClamp = 0.0f;
    float khajiitFaceClamp = 0.0f;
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
                khajiitMainClamp = khajiitRace->facegenMainClamp;
                khajiitFaceClamp = khajiitRace->facegenFaceClamp;
                record("Khajiit RACE PNAM/UNAM absent -> default clamp",
                       khajiitMainClamp == 0.0f &&
                           khajiitFaceClamp == 0.0f &&
                           near(facegen::resolveShapeClamp(true, khajiitMainClamp,
                                                           khajiitFaceClamp),
                                3.0f) &&
                           near(facegen::resolveShapeClamp(false, khajiitMainClamp,
                                                           khajiitFaceClamp),
                                5.0f));
                // #288 head[0..8]: RACE head section INDX + MODL + ICON.
                khajiitMaleHeadSpecs =
                    facegen::buildNpcHeadPartSpecs(*khajiitRace, false);
                khajiitFemaleHeadSpecs =
                    facegen::buildNpcHeadPartSpecs(*khajiitRace, true);
                record("S4 head 9 specs", khajiitMaleHeadSpecs.size() == 9,
                       std::to_string(khajiitMaleHeadSpecs.size()));
                if (khajiitMaleHeadSpecs.size() == 9) {
                    const auto& m = khajiitMaleHeadSpecs;
                    record("head slot names 0..8",
                           m[0].name == "FaceGenFace" &&
                               m[1].name == "FaceGenEars" &&
                               m[2].name == "FaceGenEars" &&
                               m[3].name == "FaceGenMouth" &&
                               m[4].name == "FaceGenTeethLower" &&
                               m[5].name == "FaceGenTeethUpper" &&
                               m[6].name == "FaceGenTongue" &&
                               m[7].name == "FaceGenEyeLeft" &&
                               m[8].name == "FaceGenEyeRight");
                    record("head[1..8] MODL paths normalized",
                           m[1].modelPath ==
                                   "meshes/characters/khajiit/earskhajiit.nif" &&
                               m[2].modelPath ==
                                   "meshes/characters/khajiit/earskhajiit.nif" &&
                               m[3].modelPath ==
                                   "meshes/characters/khajiit/khajiitmouth.nif" &&
                               m[4].modelPath ==
                                   "meshes/characters/khajiit/khajiitteethlower.nif" &&
                               m[5].modelPath ==
                                   "meshes/characters/khajiit/khajiitteethupper.nif" &&
                               m[6].modelPath ==
                                   "meshes/characters/khajiit/khajiittongue.nif" &&
                               m[7].modelPath ==
                                   "meshes/characters/imperial/eyelefthuman.nif" &&
                               m[8].modelPath ==
                                   "meshes/characters/imperial/eyerighthuman.nif",
                           m[3].modelPath);
                    record("head ear slot gender selection",
                           m[1].active && !m[2].active &&
                               !khajiitFemaleHeadSpecs[1].active &&
                               khajiitFemaleHeadSpecs[2].active);
                    record("head[0] ICON and head[7/8] EyeDefault ICON",
                           m[0].iconPath ==
                                   "Characters\\Khajiit\\HeadKhajiit.dds" &&
                               m[7].iconPath ==
                                   "Textures\\Characters\\Eyes\\EyeDefault.dds" &&
                               m[8].iconPath ==
                                   "Textures\\Characters\\Eyes\\EyeDefault.dds",
                           m[0].iconPath);
                }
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
    assets.initialize();
    const bool opened = assets.loadArchive(bsaPath);
    record("Meshes BSA opens", opened, bsaPath);
    facegen::SiCtlData siCtl;
    bool haveSiCtl = false;
    if (opened) {
        const std::string miscPath = resolveMiscBsaPath();
        record("Misc BSA opens",
               !miscPath.empty() && assets.loadArchive(miscPath),
               miscPath);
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

        // #288 S2: real si.ctl (Oblivion - Misc.bsa, FRCTL001).
        {
            const std::vector<uint8_t> siBytes =
                assets.loadFileData("FaceGen\\si.ctl");
            std::vector<uint8_t> truncated(siBytes.begin(),
                                           siBytes.begin() +
                                               std::min<size_t>(siBytes.size(), 32));
            facegen::SiCtlData bad;
            record("S2 si.ctl truncated parse rejected",
                   !siBytes.empty() &&
                       !facegen::parseSiCtl(truncated, bad));
            haveSiCtl = !siBytes.empty() &&
                        facegen::parseSiCtl(siBytes, siCtl);
            record("S2 si.ctl FRCTL001 parsed and sized",
                   haveSiCtl && siBytes.size() == 338421,
                   std::to_string(siBytes.size()));
            record("S2 si.ctl header 50/30/50/0 + versions",
                   haveSiCtl &&
                       siCtl.geometryBasisVersion == 2001060901u &&
                       siCtl.textureBasisVersion == 81u &&
                       siCtl.modeCounts[0] == 50 &&
                       siCtl.modeCounts[1] == 30 &&
                       siCtl.modeCounts[2] == 50 &&
                       siCtl.modeCounts[3] == 0);
            record("S2 si.ctl groups 56/26/33",
                   haveSiCtl && siCtl.groups[0].size() == 56 &&
                       siCtl.groups[1].size() == 26 &&
                       siCtl.groups[2].size() == 33);
            if (haveSiCtl && !siCtl.groups[0].empty() &&
                !siCtl.groups[2].empty()) {
                float norm2 = 0.0f;
                for (float w : siCtl.groups[0][0].weights) norm2 += w * w;
                record("S2 group0 rec0 weight row",
                       siCtl.groups[0][0].label == "Brow Ridge - high / low" &&
                           near(norm2, 1.0f, 1e-3f) &&
                           near(siCtl.groups[0][0].weights[0], -0.006362934f,
                                1e-6f),
                       siCtl.groups[0][0].label);
                record("S2 group2 rec0 weight row",
                       siCtl.groups[2][0].label ==
                               "Beard Flushed / Pale" &&
                           near(siCtl.groups[2][0].weights[0], 0.060021061f,
                                1e-6f),
                       siCtl.groups[2][0].label);
            }
            facegen::SiCtlData loaded;
            record("S2 loadSiCtl via AssetManager",
                   facegen::loadSiCtl(assets, loaded) &&
                       loaded.groups[0].size() == 56);
        }

        // #288 S6: real EGT is three channel planes per mode (not RGB
        // interleaved) and the face path clamps to the first 30 modes.
        record("Khajiit sidecars include EGT", khajiit.hasEgt);
        if (khajiit.hasEgt) {
            const size_t pixels = khajiit.egt.pixelCount();
            record("S6 EGT planar ch0/ch1/ch2 first bytes 80/93/109",
                   pixels == 256u * 256u &&
                       static_cast<int>(khajiit.egt.deltas[0]) == 80 &&
                       static_cast<int>(khajiit.egt.deltas[pixels]) == 93 &&
                       static_cast<int>(khajiit.egt.deltas[2 * pixels]) == 109,
                   std::to_string(static_cast<int>(khajiit.egt.deltas[0])));
        }
        if (sc.hasEgt) {
            const size_t pixels =
                static_cast<size_t>(sc.egt.width) * sc.egt.height;
            std::array<float, 50> zero50{};
            std::vector<uint8_t> zeroRgba;
            record("S6 applyEgt zero coefficients -> neutral 127",
                   facegen::applyEgt(sc.egt, zero50, zeroRgba) &&
                       zeroRgba.size() == pixels * 4 &&
                       zeroRgba[0] == 127 && zeroRgba[1] == 127 &&
                       zeroRgba[2] == 127 && zeroRgba[3] == 127 &&
                       zeroRgba[(pixels - 1) * 4] == 127 &&
                       zeroRgba[(pixels - 1) * 4 + 1] == 127 &&
                       zeroRgba[(pixels - 1) * 4 + 2] == 127 &&
                       zeroRgba[(pixels - 1) * 4 + 3] == 127);
            std::array<float, 50> c0{};
            c0[0] = 1.0f;
            std::vector<uint8_t> rgba0;
            record("S6 applyEgt mode0=1 pixel0 136/137/139",
                   facegen::applyEgt(sc.egt, c0, rgba0) &&
                       rgba0[0] == 136 && rgba0[1] == 137 &&
                       rgba0[2] == 139,
                   rgba0.size() >= 3 ? std::to_string(rgba0[0]) + "," +
                       std::to_string(rgba0[1]) + "," +
                       std::to_string(rgba0[2]) : std::string("n/a"));
            record("S6 applyEgt mode0=1 last pixel 135/137/139",
                   rgba0[(pixels - 1) * 4] == 135 &&
                       rgba0[(pixels - 1) * 4 + 1] == 137 &&
                       rgba0[(pixels - 1) * 4 + 2] == 139);
            record("S6 applyEgt 4th component float 0 -> alpha 127",
                   rgba0.size() == pixels * 4 && rgba0[3] == 127 &&
                       rgba0[(pixels - 1) * 4 + 3] == 127);
            record("S6 applyEgt nonzero changes pixels", rgba0 != zeroRgba);
            std::array<float, 50> c30{};
            c30[30] = 1.0f;
            std::vector<uint8_t> rgba30;
            record("S6 applyEgt face path ignores mode >=30",
                   facegen::applyEgt(sc.egt, c30, rgba30) &&
                       rgba30 == zeroRgba);
            std::vector<uint8_t> a, b;
            record("S6 applyEgt deterministic",
                   facegen::applyEgt(sc.egt, c0, a) &&
                       facegen::applyEgt(sc.egt, c0, b) && a == b);

            // #288 LT-3b S6: real Imperial EGT -> RGBA8 GPU texture.
            {
                g_fakeGl = FakeFaceGenGlState{};
                const facegen::FaceGenGlApi api = makeFakeGlApi();
                facegen::FaceGenTexture egtTex;
                const bool uploaded =
                    facegen::uploadEgtTexture(sc.egt, c0, egtTex, api);
                record("S6 GPU EGT upload 256x256 RGBA8 matches applyEgt",
                       uploaded && egtTex.isUploaded() &&
                           egtTex.width == 256 && egtTex.height == 256 &&
                           egtTex.rgba.size() == pixels * 4 &&
                           egtTex.rgba == rgba0 && egtTex.rgba[0] == 136 &&
                           egtTex.rgba[1] == 137 && egtTex.rgba[2] == 139 &&
                           egtTex.rgba[3] == 127,
                       std::to_string(egtTex.width) + "x" +
                           std::to_string(egtTex.height));
                record("S6 GPU EGT upload GL width/height/format RGBA8",
                       g_fakeGl.genCalls == 1 &&
                           g_fakeGl.texImageCalls == 1 &&
                           g_fakeGl.lastWidth == 256 &&
                           g_fakeGl.lastHeight == 256 &&
                           g_fakeGl.lastBorder == 0 &&
                           g_fakeGl.lastInternalFormat == GL_RGBA &&
                           g_fakeGl.lastFormat == GL_RGBA &&
                           g_fakeGl.lastType == GL_UNSIGNED_BYTE &&
                           g_fakeGl.lastPixels == rgba0 &&
                           g_fakeGl.texParameterCalls == 4 &&
                           g_fakeGl.generateMipmapCalls == 1 &&
                           g_fakeGl.lastBoundTexture == 0,
                       std::to_string(g_fakeGl.lastWidth) + "x" +
                           std::to_string(g_fakeGl.lastHeight));
                facegen::FaceGenTexture def;
                facegen::uploadDefaultFaceTexture(def, api);
                bool usedFallback = true;
                record("S6 GPU loaded EGT preferred over fallback",
                       facegen::selectFaceTextureId(egtTex, def,
                                                    &usedFallback) ==
                               egtTex.glTextureId &&
                           !usedFallback);
                record("S6 GPU shader bind uses loaded EGT on unit 0",
                       facegen::bindFaceTexture(egtTex, def, api,
                                                &usedFallback) ==
                               egtTex.glTextureId &&
                           !usedFallback &&
                           g_fakeGl.lastActiveTexture == GL_TEXTURE0 &&
                           g_fakeGl.lastBindTarget == GL_TEXTURE_2D &&
                           g_fakeGl.lastBoundTexture == egtTex.glTextureId);
                // Invalid EGT (zero dimensions) must not upload a texture.
                facegen::EgtData badEgt;
                facegen::FaceGenTexture badTex;
                record("S6 GPU EGT upload rejects zero-dimension EGT",
                       !facegen::uploadEgtTexture(badEgt, zero50, badTex,
                                                  api) &&
                           !badTex.isUploaded());
            }
        }

        // #288 S7: real TRI Md/Ms parse + per-frame C-array application.
        if (sc.hasTri) {
            const facegen::TriData& tri = sc.tri;
            record("S7 TRI Md 36 / Ms 6 with labels",
                   tri.differences.size() == 36 &&
                       tri.stats.size() == 6 &&
                       !tri.differences.empty() &&
                       tri.differences[0].label == "DispAnger1" &&
                       near(tri.differences[0].scale, 1.5811167e-05f, 1e-9f),
                   tri.differences.empty() ? "" : tri.differences[0].label);
            record("S7 TRI Ms BlinkLeft L=34 start=1275 idx0=728",
                   !tri.stats.empty() &&
                       tri.stats[0].label == "BlinkLeft" &&
                       tri.stats[0].vertexIndices.size() == 34 &&
                       tri.stats[0].sourceVertexStart == 1275 &&
                       tri.stats[0].vertexIndices[0] == 728,
                   tri.stats.empty() ? "" : tri.stats[0].label);
            uint64_t sumL = 0;
            for (const auto& ms : tri.stats) sumL += ms.vertexIndices.size();
            record("S7 TRI sum(Ms.L) == K 461", sumL == 461);
            const size_t V = tri.vertexCount;
            std::vector<std::array<float, 3>> base(
                tri.vertices.begin(), tri.vertices.begin() + V);
            facegen::FaceGenAnimationWeights weights;
            std::vector<std::array<float, 3>> out;
            record("S7 zero weights keep base vertices",
                   facegen::applyTriMorphs(tri, weights, base, out) &&
                       out == base);
            weights.expression[5] = 0.5f;  // DispAnger1
            std::array<float, 3> disp{};
            record("S7 expression DispAnger1 w=0.5 apply",
                   facegen::applyTriMorphs(tri, weights, base, out));
            if (out.size() == base.size()) {
                disp = {out[0][0] - base[0][0], out[0][1] - base[0][1],
                        out[0][2] - base[0][2]};
            }
            record("S7 expression v0 displacement known",
                   near3(disp, -7.9055835e-05f, -0.0010830649f,
                         -0.0008221807f),
                   std::to_string(disp[0]) + "," + std::to_string(disp[1]) +
                       "," + std::to_string(disp[2]));
            bool changed = false;
            for (size_t i = 0; i < out.size() && i < base.size(); ++i) {
                if (out[i] != base[i]) changed = true;
            }
            record("S7 expression changes vertices", changed);
            // Negative control: dropping the weight returns the base face.
            facegen::FaceGenAnimationWeights zeroWeights;
            std::vector<std::array<float, 3>> dropped;
            record("S7 dropped input (zero weight) equals before",
                   facegen::applyTriMorphs(tri, zeroWeights, base, dropped) &&
                       dropped == base);

            weights = facegen::FaceGenAnimationWeights{};
            weights.modifier[0] = 0.5f;  // BlinkLeft
            std::vector<std::array<float, 3>> statOut;
            record("S7 modifier BlinkLeft w=0.5 apply",
                   facegen::applyTriMorphs(tri, weights, base, statOut) &&
                       statOut.size() > 728);
            if (statOut.size() > 728) {
                record("S7 BlinkLeft vertex 728 expected",
                       near3(statOut[728], -2.9876672f, 8.6584268f,
                             6.2442765f),
                       std::to_string(statOut[728][0]) + "," +
                           std::to_string(statOut[728][1]) + "," +
                           std::to_string(statOut[728][2]));
            }
            // #288 S7 (v1046 §2.3): LookDown(8)/LookUp(11) use max(0, diff).
            {
                facegen::FaceGenAnimationWeights combo;
                combo.modifier[8] = 0.6f;   // LookDown
                combo.modifier[11] = 0.2f;  // LookUp -> LookDown effective 0.4
                std::vector<std::array<float, 3>> comboOut;
                facegen::FaceGenAnimationWeights direct;
                direct.modifier[8] = 0.4f;
                std::vector<std::array<float, 3>> directOut;
                facegen::FaceGenAnimationWeights onlyDown;
                onlyDown.modifier[8] = 0.6f;
                std::vector<std::array<float, 3>> onlyDownOut;
                const bool ok =
                    facegen::applyTriMorphs(tri, combo, base, comboOut) &&
                    facegen::applyTriMorphs(tri, direct, base, directOut) &&
                    facegen::applyTriMorphs(tri, onlyDown, base, onlyDownOut);
                record("S7 look diff: LookDown 0.6 - LookUp 0.2 == LookDown 0.4",
                       ok && comboOut == directOut && comboOut != onlyDownOut,
                       "changed=" +
                           std::to_string(comboOut != base) +
                           " directEq=" + std::to_string(comboOut == directOut) +
                           " differsFromDirect06=" +
                           std::to_string(comboOut != onlyDownOut));
            }

            weights = facegen::FaceGenAnimationWeights{};
            weights.phoneme[0] = 1.0f;  // Aah
            std::vector<std::array<float, 3>> phonemeOut;
            bool phonemeChanged = false;
            record("S7 phoneme Aah apply",
                   facegen::applyTriMorphs(tri, weights, base, phonemeOut));
            for (size_t i = 0; i < phonemeOut.size() && i < base.size(); ++i) {
                if (phonemeOut[i] != base[i]) phonemeChanged = true;
            }
            record("S7 phoneme changes vertices", phonemeChanged);
            weights = facegen::FaceGenAnimationWeights{};
            weights.custom[0] = 1.0f;  // VampireMorph
            std::vector<std::array<float, 3>> customOut;
            bool customChanged = false;
            record("S7 custom VampireMorph apply",
                   facegen::applyTriMorphs(tri, weights, base, customOut));
            for (size_t i = 0; i < customOut.size() && i < base.size(); ++i) {
                if (customOut[i] != base[i]) customChanged = true;
            }
            record("S7 custom changes vertices", customChanged);
            weights = facegen::FaceGenAnimationWeights{};
            weights.expression[5] = -0.5f;
            std::vector<std::array<float, 3>> ignored;
                    record("S7 out-of-range weight skipped",
                           facegen::applyTriMorphs(tri, weights, base, ignored) &&
                               ignored == base);

            // #288 LT-3a S7 wiring: BSFaceGenAnimationData per-frame path.
            {
                facegen::FaceGenAnimationData animData;
                const facegen::FaceGenAnimationWeights zeroWeights;
                const bool startZero =
                    animData.getterWeights().expression ==
                        zeroWeights.expression &&
                    animData.getterWeights().modifier == zeroWeights.modifier &&
                    animData.getterWeights().phoneme == zeroWeights.phoneme &&
                    animData.getterWeights().custom == zeroWeights.custom;
                facegen::FaceGenAnimationWeights external;
                external.expression[5] = 0.5f;
                std::vector<std::array<float, 3>> preUpdate;
                const bool preUsesDefault =
                    facegen::applyTriMorphs(tri, animData.getterWeights(),
                                            base, preUpdate) &&
                    preUpdate == base;
                animData.updatePerFrame(0.016f, &external);
                std::vector<std::array<float, 3>> animOut;
                const bool animApplied = facegen::applyTriMorphs(
                    tri, animData.getterWeights(), base, animOut);
                std::array<float, 3> animDisp{};
                if (animOut.size() == base.size()) {
                    animDisp = {animOut[0][0] - base[0][0],
                                animOut[0][1] - base[0][1],
                                animOut[0][2] - base[0][2]};
                }
                record("S7 wiring per-frame update supplies DispAnger1 w=0.5",
                       startZero && preUsesDefault && animApplied &&
                           near3(animDisp, -7.9055835e-05f, -0.0010830649f,
                                 -0.0008221807f),
                       std::to_string(animDisp[0]) + "," +
                           std::to_string(animDisp[1]) + "," +
                           std::to_string(animDisp[2]));
                animData.updatePerFrame(0.016f, nullptr);
                std::vector<std::array<float, 3>> defaultOut;
                record("S7 wiring no external weights keeps zero default",
                       facegen::applyTriMorphs(
                           tri, animData.getterWeights(), base, defaultOut) &&
                           defaultOut == base &&
                           !animData.hasExternalWeights());
                NPC npc(1, "lt3a-s7");
                npc.facegenAnimData.updatePerFrame(
                    0.016f, &npc.facegenAnimWeights);
                std::vector<std::array<float, 3>> npcDefault;
                const bool npcZero = facegen::applyTriMorphs(
                    tri, npc.facegenAnimData.getterWeights(), base,
                    npcDefault) && npcDefault == base;
                npc.facegenAnimWeights.expression[5] = 0.5f;
                npc.facegenAnimData.updatePerFrame(
                    0.016f, &npc.facegenAnimWeights);
                std::vector<std::array<float, 3>> npcSupplied;
                const bool npcApplied = facegen::applyTriMorphs(
                    tri, npc.facegenAnimData.getterWeights(), base,
                    npcSupplied);
                std::array<float, 3> npcDisp{};
                if (npcSupplied.size() == base.size()) {
                    npcDisp = {npcSupplied[0][0] - base[0][0],
                               npcSupplied[0][1] - base[0][1],
                               npcSupplied[0][2] - base[0][2]};
                }
                record("S7 wiring NPC default zero / supplied weight path",
                       npcZero && npcApplied &&
                           near3(npcDisp, -7.9055835e-05f, -0.0010830649f,
                                 -0.0008221807f),
                       std::to_string(npcDisp[0]) + "," +
                           std::to_string(npcDisp[1]) + "," +
                           std::to_string(npcDisp[2]));
            }
        }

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

                // #288 S2: Shape slider -> FGGS update -> EGM displacement.
                if (haveSiCtl) {
                    facegen::FaceGenCoefficients afterShape = vajhiraCombined;
                    facegen::FaceGenCoefficients blockDelta;
                    const float shapeTarget = facegen::sliderTargetValue(
                        0, 1.0f, true, khajiitMainClamp, khajiitFaceClamp);
                    record("S2 shape target uses default clamp 3.0",
                           near(shapeTarget, 3.0f));
                    record("S2 shape slider update returns delta block",
                           facegen::applySictlSliderUpdate(
                               siCtl, 0, 0, shapeTarget, afterShape,
                               &blockDelta));
                    std::array<float, 30> zeroAsym{};
                    std::array<float, 50> zeroTs{};
                    record("S2 shape keeps FGGA/FGTS and updates only FGGS",
                           afterShape.geometryAsymmetric ==
                                   vajhiraCombined.geometryAsymmetric &&
                               afterShape.textureSymmetric ==
                                   vajhiraCombined.textureSymmetric &&
                               afterShape.geometrySymmetric !=
                                   vajhiraCombined.geometrySymmetric &&
                               blockDelta.geometryAsymmetric == zeroAsym &&
                               blockDelta.textureSymmetric == zeroTs);
                    auto shapeVerts = base;
                    const bool shapeApplied = facegen::applyEgm(
                        khajiit.egm, afterShape.geometrySymmetric,
                        afterShape.geometryAsymmetric, shapeVerts);
                    const float sdx = shapeVerts[0][0] - base[0][0];
                    const float sdy = shapeVerts[0][1] - base[0][1];
                    const float sdz = shapeVerts[0][2] - base[0][2];
                    record("S2 shape EGM v0 displacement known",
                           shapeApplied &&
                               near(sdx, -0.1399886f) &&
                               near(sdy, 0.1776958f) &&
                               near(sdz, 0.1551480f),
                           std::to_string(sdx) + "," + std::to_string(sdy) +
                               "," + std::to_string(sdz));
                    // Negative control: without the S2 input (base
                    // coefficients) the displacement stays at the before
                    // value, which differs from the updated one.
                    record("S2 shape input dropped keeps before displacement",
                           near(dx, -0.140104f) &&
                               near(dy, 0.164535f) &&
                               near(dz, 0.136399f) &&
                               !near(sdy, dy, 1e-4f));
                    // The original applies the delta block (BlockB) to the
                    // current mesh; it must match recomputing from base.
                    auto sequential = first;
                    facegen::applyEgm(khajiit.egm,
                                      blockDelta.geometrySymmetric,
                                      blockDelta.geometryAsymmetric,
                                      sequential);
                    float maxSeqDiff = 0.0f;
                    for (size_t i = 0;
                         i < sequential.size() && i < shapeVerts.size(); ++i) {
                        for (int c = 0; c < 3; ++c) {
                            maxSeqDiff = std::max(
                                maxSeqDiff,
                                std::fabs(sequential[i][c] -
                                          shapeVerts[i][c]));
                        }
                    }
                    record("S2 EGM delta reapply matches full recompute",
                           maxSeqDiff < 1e-3f, std::to_string(maxSeqDiff));
                }

                // #288 S2 Tone -> S6 EGT rebuild on the real Khajiit EGT.
                if (haveSiCtl && khajiit.hasEgt) {
                    facegen::FaceGenCoefficients afterTone = vajhiraCombined;
                    facegen::FaceGenCoefficients toneDelta;
                    const float toneTarget =
                        facegen::sliderTargetValue(1, 0.75f, false, 0.0f,
                                                   0.0f);
                    record("S2 tone target 20*u-10",
                           near(toneTarget, 5.0f));
                    record("S2 tone slider update",
                           facegen::applySictlSliderUpdate(
                               siCtl, 1, 0, toneTarget, afterTone,
                               &toneDelta) &&
                               afterTone.textureSymmetric !=
                                   vajhiraCombined.textureSymmetric &&
                               afterTone.geometrySymmetric ==
                                   vajhiraCombined.geometrySymmetric);
                    std::vector<uint8_t> beforeEgt;
                    std::vector<uint8_t> afterEgt;
                    const bool beforeOk = facegen::applyEgt(
                        khajiit.egt, vajhiraCombined.textureSymmetric,
                        beforeEgt);
                    const bool afterOk = facegen::applyEgt(
                        khajiit.egt, afterTone.textureSymmetric, afterEgt);
                    const size_t p = 29576;
                    record("S6 EGT rebuild pixel 29576 before 130/130/132",
                           beforeOk && beforeEgt.size() > p * 4 + 2 &&
                               beforeEgt[p * 4] == 130 &&
                               beforeEgt[p * 4 + 1] == 130 &&
                               beforeEgt[p * 4 + 2] == 132,
                           beforeOk && beforeEgt.size() > p * 4 + 2
                               ? std::to_string(beforeEgt[p * 4]) + "," +
                                     std::to_string(beforeEgt[p * 4 + 1]) +
                                     "," +
                                     std::to_string(beforeEgt[p * 4 + 2])
                               : "n/a");
                    record("S6 EGT rebuild pixel 29576 after 116/119/122",
                           afterOk && afterEgt.size() > p * 4 + 2 &&
                               afterEgt[p * 4] == 116 &&
                               afterEgt[p * 4 + 1] == 119 &&
                               afterEgt[p * 4 + 2] == 122,
                           afterOk && afterEgt.size() > p * 4 + 2
                               ? std::to_string(afterEgt[p * 4]) + "," +
                                     std::to_string(afterEgt[p * 4 + 1]) +
                                     "," +
                                     std::to_string(afterEgt[p * 4 + 2])
                               : "n/a");
                    record("S6 tone changes EGT pixels",
                           beforeOk && afterOk && beforeEgt != afterEgt);
                }

                // #288 LT-3a S2 wiring: panel ordinal -> ChargenFaceGenInput
                // -> real Khajiit/Vajhira EGM increment and EGT rebuild.
                if (haveSiCtl) {
                    facegen::ChargenFaceGenInput wiringInput;
                    const bool wireInit = wiringInput.initialize(
                        siCtl, vajhiraCombined, khajiitMainClamp,
                        khajiitFaceClamp);
                    const facegen::ChargenSliderUpdate shapeWire =
                        wiringInput.onSliderChanged(11, 1.0f);
                    record("S2 wiring ordinal 11 Shape target 3.0 on Khajiit",
                           wireInit &&
                               shapeWire.kind ==
                                   facegen::ChargenSliderKind::Shape &&
                               shapeWire.selector == 0 &&
                               shapeWire.controlIndex == 0 &&
                               near(shapeWire.target, 3.0f),
                           std::to_string(shapeWire.target));
                    auto shapeWireVerts = base;
                    const bool shapeWireApplied = facegen::applyEgm(
                        khajiit.egm,
                        wiringInput.coefficients().geometrySymmetric,
                        wiringInput.coefficients().geometryAsymmetric,
                        shapeWireVerts);
                    const float wsdx = shapeWireVerts[0][0] - base[0][0];
                    const float wsdy = shapeWireVerts[0][1] - base[0][1];
                    const float wsdz = shapeWireVerts[0][2] - base[0][2];
                    record("S2 wiring shape EGM v0 displacement known",
                           shapeWireApplied && near(wsdx, -0.1399886f) &&
                               near(wsdy, 0.1776958f) &&
                               near(wsdz, 0.1551480f),
                           std::to_string(wsdx) + "," + std::to_string(wsdy) +
                               "," + std::to_string(wsdz));
                    auto shapeWireSeq = first;
                    facegen::applyEgm(khajiit.egm,
                                      shapeWire.delta.geometrySymmetric,
                                      shapeWire.delta.geometryAsymmetric,
                                      shapeWireSeq);
                    float maxWireDiff = 0.0f;
                    for (size_t i = 0; i < shapeWireSeq.size() &&
                                       i < shapeWireVerts.size(); ++i) {
                        for (int c = 0; c < 3; ++c) {
                            maxWireDiff = std::max(
                                maxWireDiff,
                                std::fabs(shapeWireSeq[i][c] -
                                          shapeWireVerts[i][c]));
                        }
                    }
                    record("S2 wiring delta reapply matches full recompute",
                           maxWireDiff < 1e-3f, std::to_string(maxWireDiff));
                    if (khajiit.hasEgt) {
                        facegen::ChargenFaceGenInput toneInput;
                        const bool toneInit = toneInput.initialize(
                            siCtl, vajhiraCombined, khajiitMainClamp,
                            khajiitFaceClamp);
                        const facegen::ChargenSliderUpdate toneWire =
                            toneInput.onSliderChanged(66, 0.75f);
                        record("S2 wiring ordinal 66 Tone target 5.0 on Khajiit",
                               toneInit &&
                                   toneWire.kind ==
                                       facegen::ChargenSliderKind::Tone &&
                                   toneWire.selector == 1 &&
                                   toneWire.controlIndex == 0 &&
                                   near(toneWire.target, 5.0f));
                        std::vector<uint8_t> toneWireRgba;
                        const bool toneEgtOk = facegen::applyEgt(
                            khajiit.egt,
                            toneInput.coefficients().textureSymmetric,
                            toneWireRgba);
                        const size_t p = 29576;
                        record("S2 wiring tone rebuild pixel 29576 116/119/122",
                               toneEgtOk && toneWireRgba.size() > p * 4 + 2 &&
                                   toneWireRgba[p * 4] == 116 &&
                                   toneWireRgba[p * 4 + 1] == 119 &&
                                   toneWireRgba[p * 4 + 2] == 122,
                               toneEgtOk && toneWireRgba.size() > p * 4 + 2
                                   ? std::to_string(toneWireRgba[p * 4]) + "," +
                                         std::to_string(
                                             toneWireRgba[p * 4 + 1]) +
                                         "," +
                                         std::to_string(
                                             toneWireRgba[p * 4 + 2])
                                   : "n/a");
                    }
                }
            }
        }

        // #288 head[1..8]: slot-specific NIF + sidecar load/attach using the
        // real Khajiit RACE head section and Meshes BSA.
        if (khajiitMaleHeadSpecs.size() == 9 && haveVajhiraCombined) {
            struct SlotExpect {
                int slot;
                bool hasEgm;
                bool hasEgt;
                bool hasTri;
            };
            const SlotExpect expected[] = {
                {0, true, true, true},  {1, true, true, true},
                {3, true, false, true}, {4, true, false, true},
                {5, true, false, true}, {6, true, false, true},
                {7, true, false, true}, {8, true, false, true}};
            for (const auto& exp : expected) {
                const facegen::HeadPartSpec& spec =
                    khajiitMaleHeadSpecs[static_cast<size_t>(exp.slot)];
                facegen::HeadPartRuntime rt;
                const bool loaded = spec.active &&
                                    facegen::loadNpcHeadPart(
                                        assets, spec, vajhiraCombined, rt);
                const std::string tag =
                    "head slot " + std::to_string(exp.slot);
                record(tag + " loaded with slot sidecars",
                       loaded && rt.mesh &&
                           rt.sidecars.hasEgm == exp.hasEgm &&
                           rt.sidecars.hasEgt == exp.hasEgt &&
                           rt.sidecars.hasTri == exp.hasTri,
                       spec.modelPath);
                if (exp.slot == 1 && loaded && rt.basePositions.size() > 0) {
                    auto cached =
                        assets.loadNifBindPoseMesh(spec.modelPath);
                    if (cached) {
                        const auto basePos = cached->getVertexPositions();
                        if (!basePos.empty()) {
                            const std::array<float, 3> d = {
                                rt.basePositions[0][0] - basePos[0].x,
                                rt.basePositions[0][1] - basePos[0].y,
                                rt.basePositions[0][2] - basePos[0].z};
                            record("head[1] Ears EGM v0 displacement known",
                                   near3(d, 0.4278991f, -0.8112081f,
                                         0.1364566f),
                                   std::to_string(d[0]) + "," +
                                       std::to_string(d[1]) + "," +
                                       std::to_string(d[2]));
                        }
                    }
                    record("head[1] Ears EGM stats applied mesh prefix",
                           rt.egmStats.appliedVertices ==
                                   rt.basePositions.size() &&
                               rt.egmStats.verticesChanged > 0 &&
                               rt.sidecars.egm.vertexCount == 594,
                           std::to_string(rt.egmStats.appliedVertices));
                }
            }
            record("head slot2 inactive for male not loaded",
                   !khajiitMaleHeadSpecs[2].active);
            // #341 regression: Renderer passes part.spec and part (the same
            // runtime object) to loadNpcHeadPart. Clearing `out` must not
            // erase the spec that is read from the alias.
            facegen::HeadPartRuntime aliased;
            aliased.spec = khajiitMaleHeadSpecs[0];
            const bool aliasedLoaded = facegen::loadNpcHeadPart(
                assets, aliased.spec, vajhiraCombined, aliased);
            record("#341 head slot0 loads with aliased spec/out",
                   aliasedLoaded && aliased.loaded && aliased.mesh &&
                       aliased.spec.modelPath ==
                           khajiitMaleHeadSpecs[0].modelPath,
                   aliasedLoaded ? aliased.spec.modelPath : "load_failed");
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

    }

    // #288 S7 (v1046 §2.3): LookLeft(9)/LookRight(10) synthetic TRI. Old
    // additive behavior gives 0.2*left + 0.6*right; the 54F5E0 split gives
    // max(0, w10 - w9) = 0.4 on LookRight only.
    {
        facegen::TriData synth;
        synth.vertexCount = 2;
        synth.vertices.assign(2, {0.0f, 0.0f, 0.0f});
        facegen::TriMorphDifference left;
        left.label = "LookLeft";
        left.deltas = {{1.0f, 0.0f, 0.0f}, {0.0f, 1.0f, 0.0f}};
        synth.differences.push_back(left);
        facegen::TriMorphDifference right;
        right.label = "LookRight";
        right.deltas = {{2.0f, 0.0f, 0.0f}, {0.0f, 2.0f, 0.0f}};
        synth.differences.push_back(right);
        // HeadPitch/Roll/Yaw exist in the synthetic TRI so the skip test has a
        // real delta to suppress (Imperial TRI has no such Md/Ms labels).
        for (const char* label : {"HeadPitch", "HeadRoll", "HeadYaw"}) {
            facegen::TriMorphDifference head;
            head.label = label;
            head.deltas = {{3.0f, 0.0f, 0.0f}, {0.0f, 3.0f, 0.0f}};
            synth.differences.push_back(head);
        }
        // SquintLeft(12) is not split/skipped: it stays a normal modifier.
        facegen::TriMorphDifference squint;
        squint.label = "SquintLeft";
        squint.deltas = {{0.5f, 0.0f, 0.0f}, {0.0f, 0.5f, 0.0f}};
        synth.differences.push_back(squint);
        synth.morphDifferenceCount = static_cast<uint32_t>(synth.differences.size());
        facegen::FaceGenAnimationWeights combo;
        combo.modifier[9] = 0.2f;   // LookLeft
        combo.modifier[10] = 0.6f;  // LookRight -> effective 0.4
        std::vector<std::array<float, 3>> base(2, {0.0f, 0.0f, 0.0f});
        std::vector<std::array<float, 3>> out;
        const bool ok = facegen::applyTriMorphs(synth, combo, base, out);
        record("S7 look diff: LookLeft 0.2 - LookRight 0.6 == LookRight 0.4",
               ok && out.size() == 2 && near(out[0][0], 0.8f, 1e-5f) &&
                   near(out[0][1], 0.0f, 1e-5f) && near(out[1][1], 0.8f, 1e-5f),
               ok && out.size() == 2
                   ? std::to_string(out[0][0]) + "," +
                         std::to_string(out[1][1])
                   : std::string("apply failed"));
        facegen::FaceGenAnimationWeights head;
        head.modifier[14] = 1.0f;
        head.modifier[15] = 1.0f;
        head.modifier[16] = 1.0f;
        std::vector<std::array<float, 3>> headOut;
        record("S7 modifier head pitch/roll/yaw skipped",
               facegen::applyTriMorphs(synth, head, base, headOut) &&
                   headOut == base);
        facegen::FaceGenAnimationWeights squintWeights;
        squintWeights.modifier[12] = 1.0f;
        std::vector<std::array<float, 3>> squintOut;
        record("S7 modifier SquintLeft 12 still applies normally",
               facegen::applyTriMorphs(synth, squintWeights, base, squintOut) &&
                   squintOut.size() == 2 && near(squintOut[0][0], 0.5f, 1e-5f) &&
                   near(squintOut[1][1], 0.5f, 1e-5f));
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float totalMs =
        std::chrono::duration<float, std::milli>(t1 - t0).count();
    std::printf("[FaceGenSidecarTests] finished in %.1f ms\n", totalMs);
    return getFailCount() == 0;
}
