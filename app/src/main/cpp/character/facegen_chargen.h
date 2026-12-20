#pragma once

// #288 LT-3a S2: chargen slider values -> FaceGen coefficient input.
//
// v1012 §3 / v942 §2.1: the 90 RaceSexPanel sliders (builder order =
// docs/data/facegen_sliders.tsv / FUN_005ca010) carry a selector and control
// index written by FUN_005c93f0:
//   selector 0  -> Shape -> si.ctl group0 (k=0, 50 weights, FGGS)
//   selector 1  -> Tone  -> si.ctl group2 (k=2, 50 weights, FGTS)
//   selector -1 -> non-morph (Age, Complexion, Hair RGBA/Length: 6 sliders)
// On a changed-value tick (FUN_005c9ab0) FUN_005c6390 computes
//   t = selector==0 ? S*(2*u0 - 1) : 20*u0 - 10
// and FUN_005539e0 updates x_k += (t - w.x_k) * w; x_1 (FGGA) is untouched.
// The Shape delta block is the EGM incremental input (BlockB, selector==0),
// while Tone updates x_2 for the EGT rebuild (v1012 §3.1).

#include <array>
#include <cstddef>

#include "facegen_coefficients.h"
#include "facegen_sictl.h"

namespace facegen {

struct ChargenSliderBinding {
    int selector;      // 0 = Shape, 1 = Tone, -1 = non-morph
    int controlIndex;  // si.ctl group[selector*2] row, -1 = non-morph
};

inline constexpr std::size_t kChargenSliderCount = 90;

// Builder-order (0..89) selector/controlIndex pairs from FUN_005ca010
// (v937/v942; docs/data/facegen_sliders.tsv).
const std::array<ChargenSliderBinding, kChargenSliderCount>&
chargenSliderBindings();

enum class ChargenSliderKind { None, Shape, Tone };

struct ChargenSliderUpdate {
    ChargenSliderKind kind = ChargenSliderKind::None;
    int selector = -1;
    int controlIndex = -1;
    float target = 0.0f;
    FaceGenCoefficients delta{};
};

// S2 input state: si.ctl + RACE clamps + the working coefficient block.
// Call onSliderChanged when the slider-change tick (0x5c9ab0) observes a
// changed UI value; the coefficient block updates immediately (v1012 §3.1).
class ChargenFaceGenInput {
public:
    bool initialize(const SiCtlData& si, const FaceGenCoefficients& initial,
                    float raceMainClamp, float raceFaceClamp);
    bool ready() const { return ready_; }

    // u0 is clamped to the UI slider range [0,1] (race_sex_menu.xml user1/2;
    // v1012 §3.2). Non-morph / out-of-range ordinals leave everything
    // unchanged. For Shape/Tone, updates the stored coefficient block through
    // applySictlSliderUpdate and returns the delta block (Shape = EGM
    // increment).
    ChargenSliderUpdate onSliderChanged(int sliderOrdinal, float u0);

    const FaceGenCoefficients& coefficients() const { return coefficients_; }
    const SiCtlData& siCtl() const { return si_; }
    float raceMainClamp() const { return raceMainClamp_; }
    float raceFaceClamp() const { return raceFaceClamp_; }
    // FUN_005c6390 compares two 0xfae UI values for the Shape clamp branch
    // (v942 §2.1); the port's single slider value is consistent by default.
    void setUiValuesMatch(bool match) { uiValuesMatch_ = match; }
    bool uiValuesMatch() const { return uiValuesMatch_; }

private:
    SiCtlData si_{};
    FaceGenCoefficients coefficients_{};
    float raceMainClamp_ = 0.0f;
    float raceFaceClamp_ = 0.0f;
    bool uiValuesMatch_ = true;
    bool ready_ = false;
};

}  // namespace facegen
