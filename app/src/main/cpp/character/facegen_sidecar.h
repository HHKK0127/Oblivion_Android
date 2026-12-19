#pragma once

// FaceGen sidecar loaders and deterministic morph application (#288).
//
// The target is selected by filename only (AB v938): X.nif -> X.egm/X.egt/X.tri.
// Formats (v928):
//   EGM FREGM002: 64 B header + (S+A) modes of { f32 scale, V * 3 * s16 delta }
//   EGT FREGT003: 64 B header + (S+A) modes of { f32 scale, R*C*3 s8 chroma }
//   TRI FRTRI003: 64 B header + (V+K) vec3 vertices + T triangles + Q quads + tail
// Geometry arrays are applied to vertices with the original's formula
//   vertex += delta * mode_scale * coefficient.

#include <array>
#include <cstdint>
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
    // (S+A) * R * C * 3 signed chroma deltas, mode-major / row-major / RGB.
    std::vector<int8_t> deltas;

    uint32_t modeCount() const { return symmetricModes + asymmetricModes; }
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

// Apply EGT chroma modes to R*C base pixels stored as float RGB (0..255).
bool applyEgt(const EgtData& egt,
              const std::array<float, 50>& symmetricCoefficients,
              const std::array<float, 30>& asymmetricCoefficients,
              std::vector<std::array<float, 3>>& pixels);

}  // namespace facegen
