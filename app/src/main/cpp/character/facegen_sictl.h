#pragma once

// #288 S2: FaceGen si.ctl controls and chargen slider -> coefficient update
// (v1012 §3 / v937 / v942 §2).
//
// si.ctl is FRCTL001: 32 B header (magic, geometry/texture basis versions,
//   four mode counts 50/30/50/0) followed by four control groups (u32 count +
//   { f32 weights[M], u32 labelLen, char label[labelLen] }). The 314,160 B
//   tail (BlockA/BlockB/BlockC, T+0x04..T+0xcd4) is not consumed by S2 and is
//   intentionally not parsed (v1018).
//
// Slider update (FUN_005c6390 / FUN_005539e0):
//   k = selector*2 + 0   (UI selector 0 -> k=0 FGGS, selector 1 -> k=2 FGTS)
//   c = w_{k,i} . x_k
//   t = selector==0 ? S*(2*u0 - 1) : 20*u0 - 10
//   x_k[j] += (t - c) * w_{k,i}[j]      (x_1 FGGA is never touched by UI)
//   S (Shape) = two 0xfae UI values equal ? (RACE+0xa4 > 0 ? value : 3.0)
//                                        : (RACE+0xa0 > 0 ? value : 5.0)
// RACE+0xa0 is PNAM (Oblivion.esm facegenMainClamp), +0xa4 is UNAM
// (facegenFaceClamp); absent subrecords leave 0 and use the 5.0/3.0 defaults.

#include <array>
#include <cstdint>
#include <string>
#include <vector>

#include "facegen_coefficients.h"

class AssetManager;

namespace facegen {

struct SiCtlLinearControl {
    std::vector<float> weights;
    std::string label;
};

struct SiCtlData {
    uint32_t geometryBasisVersion = 0;
    uint32_t textureBasisVersion = 0;
    std::array<uint32_t, 4> modeCounts{};
    // Group 0 = FGGS (50), group 1 = FGGA (30), group 2 = FGTS (50).
    // Group 3 (TA, count 0) is not stored.
    std::array<std::vector<SiCtlLinearControl>, 3> groups;
};

bool parseSiCtl(const std::vector<uint8_t>& bytes, SiCtlData& out);
bool loadSiCtl(AssetManager& assets, SiCtlData& out);

// Shape clamp S from RACE PNAM (+0xa0 / main) and UNAM (+0xa4 / face).
float resolveShapeClamp(bool uiValuesMatch, float raceMainClamp,
                        float raceFaceClamp);

// UI value u0 (0..1) -> slider target t (v942 §2.1).
float sliderTargetValue(int selector, float u0, bool uiValuesMatch,
                        float raceMainClamp, float raceFaceClamp);

// Apply one slider update. selector 0 updates geometrySymmetric (FGGS),
// selector 1 updates textureSymmetric (FGTS); geometryAsymmetric is never
// modified. When deltaOut is non-null it receives the delta block (all cells
// zero except the updated cell = (t-c)*w), matching the BlockB = BlockA -
// BlockC block passed to EGM for selector 0 (v1012 §3.1).
bool applySictlSliderUpdate(const SiCtlData& si, int selector, int controlIndex,
                            float target, FaceGenCoefficients& coefficients,
                            FaceGenCoefficients* deltaOut = nullptr);

}  // namespace facegen
