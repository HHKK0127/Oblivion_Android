#include "facegen_sictl.h"

#include "../assets/asset_manager.h"

#include <cstring>
#include <utility>

namespace facegen {
namespace {

uint32_t readU32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

float readF32(const uint8_t* p) {
    uint32_t raw = readU32(p);
    float value = 0.0f;
    std::memcpy(&value, &raw, sizeof(value));
    return value;
}

}  // namespace

bool parseSiCtl(const std::vector<uint8_t>& bytes, SiCtlData& out) {
    out = SiCtlData{};
    if (bytes.size() < 0x20 || std::memcmp(bytes.data(), "FRCTL001", 8) != 0) {
        return false;
    }
    out.geometryBasisVersion = readU32(bytes.data() + 8);
    out.textureBasisVersion = readU32(bytes.data() + 12);
    for (size_t i = 0; i < 4; ++i) {
        out.modeCounts[i] = readU32(bytes.data() + 16 + i * 4);
    }
    size_t off = 0x20;
    for (uint32_t g = 0; g < 4; ++g) {
        if (off + 4 > bytes.size()) return false;
        const uint32_t count = readU32(bytes.data() + off);
        off += 4;
        const uint32_t modes = out.modeCounts[g];
        for (uint32_t i = 0; i < count; ++i) {
            const size_t weightsBytes = static_cast<size_t>(modes) * 4ull;
            if (off + weightsBytes + 4 > bytes.size()) return false;
            SiCtlLinearControl control;
            control.weights.resize(modes);
            for (uint32_t m = 0; m < modes; ++m) {
                control.weights[m] = readF32(bytes.data() + off);
                off += 4;
            }
            const uint32_t labelLen = readU32(bytes.data() + off);
            off += 4;
            if (off + labelLen > bytes.size()) return false;
            control.label.assign(
                reinterpret_cast<const char*>(bytes.data() + off), labelLen);
            off += labelLen;
            if (g < 3) {
                out.groups[g].push_back(std::move(control));
            }
        }
    }
    // The tail after group3 (BlockA/BlockB/BlockC, 314,160 B) is not read by
    // S2 (v1018); accept any remaining bytes as long as the groups fit.
    return true;
}

bool loadSiCtl(AssetManager& assets, SiCtlData& out) {
    const std::vector<uint8_t> bytes = assets.loadFileData("FaceGen\\si.ctl");
    if (bytes.empty()) {
        out = SiCtlData{};
        return false;
    }
    return parseSiCtl(bytes, out);
}

float resolveShapeClamp(bool uiValuesMatch, float raceMainClamp,
                        float raceFaceClamp) {
    if (uiValuesMatch) {
        // 0x5c6506..: RACE+0xa4 (UNAM), default 3.0 @ 0xa46c30.
        return raceFaceClamp > 0.0f ? raceFaceClamp : 3.0f;
    }
    // 0x5c6539..: RACE+0xa0 (PNAM), default 5.0 @ 0xa31e2c.
    return raceMainClamp > 0.0f ? raceMainClamp : 5.0f;
}

float sliderTargetValue(int selector, float u0, bool uiValuesMatch,
                        float raceMainClamp, float raceFaceClamp) {
    if (selector == 0) {
        const float S = resolveShapeClamp(uiValuesMatch, raceMainClamp,
                                          raceFaceClamp);
        return S * (2.0f * u0 - 1.0f);
    }
    // Tone: 20.0 * u0 - 10.0 (0xa46e48 / 0xa3f3e8).
    return 20.0f * u0 - 10.0f;
}

bool applySictlSliderUpdate(const SiCtlData& si, int selector, int controlIndex,
                            float target, FaceGenCoefficients& coefficients,
                            FaceGenCoefficients* deltaOut) {
    if (selector != 0 && selector != 1) return false;
    const int k = selector * 2;  // 0 = FGGS, 2 = FGTS (param3 is always 0)
    if (k < 0 || k >= static_cast<int>(si.groups.size())) return false;
    if (controlIndex < 0 ||
        controlIndex >= static_cast<int>(si.groups[k].size())) {
        return false;
    }
    const SiCtlLinearControl& control = si.groups[k][controlIndex];
    std::array<float, 50>* cell =
        selector == 0 ? &coefficients.geometrySymmetric
                      : &coefficients.textureSymmetric;
    if (control.weights.size() != cell->size()) return false;
    // current = w . x_k (FUN_005523c0).
    float current = 0.0f;
    for (size_t j = 0; j < control.weights.size(); ++j) {
        current += control.weights[j] * (*cell)[j];
    }
    const float delta = target - current;
    if (deltaOut) *deltaOut = FaceGenCoefficients{};
    for (size_t j = 0; j < control.weights.size(); ++j) {
        const float change = delta * control.weights[j];
        (*cell)[j] += change;
        if (deltaOut) {
            if (selector == 0) {
                deltaOut->geometrySymmetric[j] = change;
            } else {
                deltaOut->textureSymmetric[j] = change;
            }
        }
    }
    return true;
}

}  // namespace facegen
