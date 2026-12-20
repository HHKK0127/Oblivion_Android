#pragma once

// #288 RACE head[0..8] slot specs and per-slot sidecar load/attach
// (v1012 §2). Head[1..8] are mesh references from the RACE head section
// (INDX + MODL + ICON), not procedural meshes: each active slot loads its own
// NIF and its own .egm/.egt/.tri sidecars. Slots 1/2 (FaceGenEars) are
// gender-selected: male (isFemale=false) uses slot 1, female uses slot 2.
// Slots 7/8 (FaceGenEyeLeft/Right) fall back to EyeDefault.dds when ICON is
// missing.

#include <array>
#include <memory>
#include <string>
#include <vector>

#include "facegen_coefficients.h"
#include "facegen_sidecar.h"
#include "facegen_texture.h"

class AssetManager;
class Mesh;

namespace oblivion {
struct RaceData;
}

namespace facegen {

struct HeadPartSpec {
    int slot = 0;
    std::string name;       // FaceGenFace .. FaceGenEyeRight (0xb10ca8)
    std::string modelPath;  // normalized "meshes/..." (empty = absent)
    std::string iconPath;   // raw ESM ICON; slots 7/8 default EyeDefault
    bool active = false;    // present, model non-empty and gender-allowed
};

struct HeadPartRuntime {
    HeadPartSpec spec;
    FaceGenSidecars sidecars;
    std::shared_ptr<Mesh> mesh;
    std::vector<std::array<float, 3>> basePositions;  // after EGM, before TRI
    EgmApplyStats egmStats{};
    // #288 LT-3b S6: uploaded EGT texture (valid only in the EGL context that
    // uploaded it; resetRendererStaticGlCaches releases the GL names on context
    // cleanup). Not uploaded means renderNpcMeshes binds the default fallback
    // texture instead.
    FaceGenTexture egtTexture;
    bool loaded = false;
};

// "Characters\\Khajiit\\HeadKhajiit.NIF" -> "meshes/characters/khajiit/headkhajiit.nif"
std::string normalizeHeadPartPath(const std::string& modelPath);

// Build the 9 RACE head slot specs with the original's ear-slot fallback
// (slot 1 empty -> slot 2 and vice versa; FUN_0052bc50/FUN_0052bd00).
std::vector<HeadPartSpec> buildNpcHeadPartSpecs(const oblivion::RaceData& race,
                                                bool isFemale);

// Load one slot's bind-pose NIF, clone it, load that NIF's own sidecars, and
// apply EGM with the NPC coefficient block (v1012 §2.3 / FUN_00559870).
// The procedural container side is unchanged; this only fills the slot's mesh.
bool loadNpcHeadPart(AssetManager& assets, const HeadPartSpec& spec,
                     const FaceGenCoefficients& coefficients,
                     HeadPartRuntime& out);

}  // namespace facegen
