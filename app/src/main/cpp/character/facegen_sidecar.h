#pragma once

// FaceGen sidecar loaders and deterministic morph application (#288).
//
// The target is selected by filename only (AB v938): X.nif -> X.egm/X.egt/X.tri.
// Formats (v928):
//   EGM FREGM002: 64 B header + (S+A) modes of { f32 scale, V * 3 * s16 delta }
//   EGT FREGT003: 64 B header + (S+A) modes of
//                 { f32 scale, 3 planes (R*C s8 each, ch0..ch2) } (v1012 S6)
//   TRI FRTRI003: 64 B header + (V+K) vec3 vertices + T triangles + Q quads + tail
// Geometry arrays are applied to vertices with the original's formula
//   vertex += delta * mode_scale * coefficient.

#include <array>
#include <cstdint>
#include <functional>
#include <string>
#include <vector>

class AssetManager;

namespace facegen {

struct EgmData {
    uint32_t vertexCount = 0;
    uint32_t symmetricModes = 0;
    uint32_t asymmetricModes = 0;
    uint32_t basisVersion = 0;
    std::vector<float> scales;
    // (S+A) * V * 3 signed deltas, mode-major / vertex-major / xyz.
    std::vector<int16_t> deltas;

    uint32_t modeCount() const { return symmetricModes + asymmetricModes; }
};

struct EgtData {
    uint32_t width = 0;
    uint32_t height = 0;
    uint32_t symmetricModes = 0;
    uint32_t asymmetricModes = 0;
    uint32_t textureBasisVersion = 0;
    std::vector<float> scales;
    // (S+A) * 3 * R * C signed chroma deltas, mode-major / channel plane
    // (ch0, ch1, ch2) / row-major pixel (v1012 S6: file stores three planes,
    // not RGB interleaved).
    std::vector<int8_t> deltas;

    uint32_t modeCount() const { return symmetricModes + asymmetricModes; }
    uint32_t pixelCount() const { return width * height; }
};

// TRI Md (differential) record: label + f32 scale + V * s16 xyz. The stored
// deltas are pre-scaled to float3 like FUN_006f4b50 (v1012 S7 / v942 §5.2).
struct TriMorphDifference {
    std::string label;
    float scale = 0.0f;
    std::vector<std::array<float, 3>> deltas;  // V entries (scale * s16)
};

// TRI Ms (statistical) record: label + L + VtxIdxList. sourceVertexStart is the
// cumulative target index into the V+K vertex list (initial V, +L per entry;
// FUN_006f4b50 entry+0x1c, v1012 S7).
struct TriMorphStat {
    std::string label;
    std::vector<int32_t> vertexIndices;  // L entries, all < V in shipped data
    uint32_t sourceVertexStart = 0;
};

struct TriData {
    uint32_t vertexCount = 0;
    uint32_t triangleCount = 0;
    uint32_t quadCount = 0;
    uint32_t numLabels = 0;
    uint32_t labelSize = 0;
    uint32_t numTexCoords = 0;
    uint32_t ext = 0;
    uint32_t morphDifferenceCount = 0;
    uint32_t morphStatCount = 0;
    uint32_t kStatVertices = 0;
    std::vector<std::array<float, 3>> vertices;  // V+K
    std::vector<std::array<int32_t, 3>> triangles;
    std::vector<std::array<int32_t, 4>> quads;
    std::vector<TriMorphDifference> differences;  // Md
    std::vector<TriMorphStat> stats;              // Ms
};

// BSFaceGenAnimationData C-arrays (v1004 §2.1/2.3, v1012 S7): expression 13,
// modifier 17, phoneme 16, custom 1 floats (ctor zero-initialized).
struct FaceGenAnimationWeights {
    std::array<float, 13> expression{};
    std::array<float, 17> modifier{};
    std::array<float, 16> phoneme{};
    std::array<float, 1> custom{};
};

// X.nif -> X.<ext>. Returns empty when there is no extension in the NIF path.
std::string sidecarPathForNif(const std::string& nifPath, const char* ext);

bool parseEgm(const std::vector<uint8_t>& bytes, EgmData& out);
bool parseEgt(const std::vector<uint8_t>& bytes, EgtData& out);
bool parseTri(const std::vector<uint8_t>& bytes, TriData& out);

struct FaceGenSidecars {
    bool hasEgm = false;
    bool hasEgt = false;
    bool hasTri = false;
    EgmData egm;
    EgtData egt;
    TriData tri;
};

// Load whichever of the three sidecars exist for the NIF. A missing file is
// not an error (the mesh simply has no morph for that format).
void loadSidecars(AssetManager& assets, const std::string& nifPath,
                  FaceGenSidecars& out);

// Optional per-apply statistics for the head[0] logcat line (#288).
struct EgmApplyStats {
    uint32_t modesApplied = 0;     // modes with a nonzero coefficient * scale
    uint32_t appliedVertices = 0;  // meshVertices prefix visited by the mode loops (set even when all coefficients are 0)
    uint32_t verticesChanged = 0;  // vertices whose total displacement is nonzero
    float maxDelta = 0.0f;         // largest Euclidean vertex displacement
};

// Apply EGM geometry modes to the first mesh vertexCount vertices (#288 S3).
// The original FUN_00558840 (local_6c) takes the mesh's own vertex count and
// only checks that the EGM delta array is long enough, so a mesh shorter than
// egm.vertexCount (e.g. NIF 1501 vs EGM 1820) is valid: the mode stride stays
// egm.vertexCount * 3 and only the first vertices.size() vertices are changed.
// Returns false (and leaves vertices untouched) when vertices.size() exceeds
// egm.vertexCount.
bool applyEgm(const EgmData& egm,
              const std::array<float, 50>& symmetricCoefficients,
              const std::array<float, 30>& asymmetricCoefficients,
              std::vector<std::array<float, 3>>& vertices,
              EgmApplyStats* stats = nullptr);

// Apply EGT chroma modes (v1012 S6, face path) from the x_2 (FGTS) 50 floats
// and produce the width*height RGBA8 texture described by FUN_00557e60 /
// FUN_0054da40:
//   - planar channel layout ch0/ch1/ch2 per mode
//   - face path applies only the first 30 modes (0x1e clamp)
//   - a = ftol(x2[m] * 256), b = ftol(scale[m] * 256), f = a * b (i32)
//   - acc[pixel][ch] += (int8)plane[ch][pixel] * f
//   - v = (float)acc * (1.0 / 65536.0)
//   - u8 = trunc((floor(clamp(v, -255, 255)) + 255) * 0.5) for all 4 comps
// The accumulation loop does not write the 4th float component, but
// FUN_00557e60 zero-initializes the float RGBA buffer (0x557fe2 fldz ->
// [esp+0x54..0x63]), so FUN_0054da40 receives 0.0f there and outputs
// trunc((floor(0)+255)*0.5)=127 for alpha.
bool applyEgt(const EgtData& egt,
              const std::array<float, 50>& textureCoefficients,
              std::vector<uint8_t>& rgbaOut);

// Face DDS template "Textures\%s%c%d.dds" (FUN_00551a00, v1012 S6):
//   %s = head[0] ICON without its extension, %c = M/F (gender == 1 -> F),
//   %d = age (0..100). If the exact age path does not exist, retry from
//   floor(age/10)*10 down to 0 in steps of 10. Returns empty when no candidate
//   exists or the inputs are out of range.
std::string faceDdsPath(const std::string& headIconPath, bool isFemale, int age,
                        const std::function<bool(const std::string&)>& exists);

// S7 per-frame TRI Md/Ms application (FUN_0055d1b0, v1012 §5 / v1004 §2):
// 0x55c850 expression, 0x55c900 modifier, 0x55caa0 phoneme, 0x55cb50 custom
// (call order from 0x55d1b0). Only 0 < weight <= 1 is applied; Md adds
// delta * weight, Ms adds (target - sourceBase) * weight. When the same label
// exists in both Md and Ms, Ms wins (v942 §5.1). EGM/EGT data is never read
// here. baseVertices are the mesh base positions (V+K accepted; if only V/mesh
// vertices are supplied, the K target vertices come from tri.vertices[V..]).
bool applyTriMorphs(const TriData& tri,
                    const FaceGenAnimationWeights& weights,
                    const std::vector<std::array<float, 3>>& baseVertices,
                    std::vector<std::array<float, 3>>& outVertices);

}  // namespace facegen
