#include "facegen_chargen.h"

namespace facegen {
namespace {

// 90 chargen sliders in RaceSexPanel builder order (FUN_005ca010). Each row is
// {selector, controlIndex}: selector 0 = Shape (FGGS), 1 = Tone (FGTS),
// -1 = non-morph. Source: v937/v942 full table and docs/data/facegen_sliders.tsv.
constexpr std::array<ChargenSliderBinding, kChargenSliderCount> kBindings = {{
    {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}, {-1, -1}, {0, 19}, {0, 20}, {0, 21}, {0, 22},
    {0, 23}, {0, 0}, {0, 1}, {0, 2}, {0, 3}, {0, 4}, {0, 5}, {0, 6}, {0, 7}, {0, 8},
    {0, 9}, {0, 10}, {0, 11}, {0, 12}, {0, 13}, {0, 14}, {0, 15}, {0, 16}, {0, 17}, {0, 18},
    {0, 24}, {0, 25}, {0, 26}, {0, 27}, {0, 28}, {0, 29}, {0, 30}, {0, 31}, {0, 32}, {0, 33},
    {0, 34}, {0, 35}, {0, 36}, {0, 37}, {0, 38}, {0, 39}, {0, 40}, {0, 41}, {0, 42}, {0, 43},
    {0, 44}, {0, 45}, {0, 46}, {0, 47}, {0, 48}, {0, 49}, {0, 50}, {0, 51}, {0, 52}, {0, 53},
    {0, 54}, {1, 6}, {1, 28}, {1, 29}, {1, 30}, {1, 31}, {1, 0}, {1, 1}, {1, 2}, {1, 3},
    {1, 4}, {1, 5}, {1, 7}, {1, 8}, {1, 16}, {1, 17}, {1, 18}, {1, 19}, {1, 9}, {1, 10},
    {1, 11}, {1, 12}, {1, 13}, {1, 14}, {1, 15}, {1, 22}, {1, 23}, {1, 24}, {1, 25}, {1, 26},
}};

}  // namespace

const std::array<ChargenSliderBinding, kChargenSliderCount>&
chargenSliderBindings() {
    return kBindings;
}

bool ChargenFaceGenInput::initialize(const SiCtlData& si,
                                     const FaceGenCoefficients& initial,
                                     float raceMainClamp,
                                     float raceFaceClamp) {
    ready_ = false;
    if (si.groups[0].empty() || si.groups[2].empty()) return false;
    si_ = si;
    coefficients_ = initial;
    raceMainClamp_ = raceMainClamp;
    raceFaceClamp_ = raceFaceClamp;
    uiValuesMatch_ = true;
    ready_ = true;
    return true;
}

ChargenSliderUpdate ChargenFaceGenInput::onSliderChanged(int sliderOrdinal,
                                                         float u0) {
    ChargenSliderUpdate out;
    if (!ready_ || sliderOrdinal < 0 ||
        sliderOrdinal >= static_cast<int>(kChargenSliderCount)) {
        return out;
    }
    const ChargenSliderBinding binding =
        kBindings[static_cast<std::size_t>(sliderOrdinal)];
    if (binding.selector < 0) return out;  // non-morph slider: no FaceGen row

    // UI slider range is 0..1 (race_sex_menu.xml user1/user2; v1012 §3.2).
    if (!(u0 >= 0.0f)) u0 = 0.0f;
    if (u0 > 1.0f) u0 = 1.0f;

    const float target = sliderTargetValue(
        binding.selector, u0, uiValuesMatch_, raceMainClamp_, raceFaceClamp_);
    FaceGenCoefficients delta;
    if (!applySictlSliderUpdate(si_, binding.selector, binding.controlIndex,
                                target, coefficients_, &delta)) {
        return out;
    }
    out.kind = binding.selector == 0 ? ChargenSliderKind::Shape
                                     : ChargenSliderKind::Tone;
    out.selector = binding.selector;
    out.controlIndex = binding.controlIndex;
    out.target = target;
    out.delta = delta;
    return out;
}

}  // namespace facegen
