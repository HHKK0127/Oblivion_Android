#pragma once

// #288 S1: initial FaceGen coefficient block (RACE+NPC element-wise sum).
//
// The original builder FUN_00552880 / FUN_00552990 (0x552990) adds the RACE
// and NPC coefficient containers element by element into 50 geometry-symmetric
// (FGGS), 30 geometry-asymmetric (FGGA) and 50 texture-symmetric (FGTS)
// floats. FNAM/SNAM are non-drawing stamps and do not enter these arrays
// (v1007 §1, §4).

#include <array>
#include <cstddef>

namespace facegen {

struct FaceGenCoefficients {
    std::array<float, 50> geometrySymmetric{};
    std::array<float, 30> geometryAsymmetric{};
    std::array<float, 50> textureSymmetric{};
};

inline FaceGenCoefficients combineRaceAndNpc(const FaceGenCoefficients& race,
                                             const FaceGenCoefficients& npc) {
    FaceGenCoefficients out;
    for (std::size_t i = 0; i < out.geometrySymmetric.size(); ++i) {
        out.geometrySymmetric[i] = race.geometrySymmetric[i] + npc.geometrySymmetric[i];
    }
    for (std::size_t i = 0; i < out.geometryAsymmetric.size(); ++i) {
        out.geometryAsymmetric[i] = race.geometryAsymmetric[i] + npc.geometryAsymmetric[i];
    }
    for (std::size_t i = 0; i < out.textureSymmetric.size(); ++i) {
        out.textureSymmetric[i] = race.textureSymmetric[i] + npc.textureSymmetric[i];
    }
    return out;
}

}  // namespace facegen
