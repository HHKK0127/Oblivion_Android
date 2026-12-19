#include "facegen_sidecar.h"

#include "../assets/asset_manager.h"

#include <cmath>
#include <cstring>

namespace facegen {
namespace {

uint32_t readU32(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) | (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

int32_t readI32(const uint8_t* p) { return static_cast<int32_t>(readU32(p)); }

int16_t readI16(const uint8_t* p) {
    return static_cast<int16_t>(static_cast<uint16_t>(p[0]) |
                                (static_cast<uint16_t>(p[1]) << 8));
}

float readF32(const uint8_t* p) {
    uint32_t raw = readU32(p);
    float value = 0.0f;
    std::memcpy(&value, &raw, sizeof(value));
    return value;
}

bool hasMagic(const std::vector<uint8_t>& bytes, const char* magic) {
    if (bytes.size() < 64) return false;
    return std::memcmp(bytes.data(), magic, 8) == 0;
}

}  // namespace

std::string sidecarPathForNif(const std::string& nifPath, const char* ext) {
    if (!ext || !*ext) return {};
    const size_t slash = nifPath.find_last_of("\\/");
    const size_t dot = nifPath.find_last_of('.');
    if (dot == std::string::npos ||
        (slash != std::string::npos && dot < slash)) {
        return {};
    }
    return nifPath.substr(0, dot) + "." + ext;
}

bool parseEgm(const std::vector<uint8_t>& bytes, EgmData& out) {
    out = EgmData{};
    if (!hasMagic(bytes, "FREGM002")) return false;
    out.vertexCount = readU32(bytes.data() + 8);
    out.symmetricModes = readU32(bytes.data() + 12);
    out.asymmetricModes = readU32(bytes.data() + 16);
    out.basisVersion = readU32(bytes.data() + 20);
    const uint64_t modes =
        static_cast<uint64_t>(out.symmetricModes) + out.asymmetricModes;
    const uint64_t stride = 4ull + static_cast<uint64_t>(out.vertexCount) * 6ull;
    const uint64_t expected = 64ull + modes * stride;
    if (out.vertexCount == 0 || expected != bytes.size()) return false;
    out.scales.resize(static_cast<size_t>(modes));
    out.deltas.resize(static_cast<size_t>(modes * out.vertexCount * 3ull));
    size_t off = 64;
    size_t deltaPos = 0;
    for (uint64_t m = 0; m < modes; ++m) {
        out.scales[m] = readF32(bytes.data() + off);
        off += 4;
        for (uint64_t v = 0; v < out.vertexCount; ++v) {
            for (int k = 0; k < 3; ++k) {
                out.deltas[deltaPos++] = readI16(bytes.data() + off);
                off += 2;
            }
        }
    }
    return true;
}

bool parseEgt(const std::vector<uint8_t>& bytes, EgtData& out) {
    out = EgtData{};
    if (!hasMagic(bytes, "FREGT003")) return false;
    out.width = readU32(bytes.data() + 8);
    out.height = readU32(bytes.data() + 12);
    out.symmetricModes = readU32(bytes.data() + 16);
    out.asymmetricModes = readU32(bytes.data() + 20);
    out.textureBasisVersion = readU32(bytes.data() + 24);
    const uint64_t modes =
        static_cast<uint64_t>(out.symmetricModes) + out.asymmetricModes;
    const uint64_t pixels =
        static_cast<uint64_t>(out.width) * out.height * 3ull;
    const uint64_t stride = 4ull + pixels;
    const uint64_t expected = 64ull + modes * stride;
    if (out.width == 0 || out.height == 0 || expected != bytes.size())
        return false;
    out.scales.resize(static_cast<size_t>(modes));
    out.deltas.resize(static_cast<size_t>(modes * pixels));
    size_t off = 64;
    size_t deltaPos = 0;
    for (uint64_t m = 0; m < modes; ++m) {
        out.scales[m] = readF32(bytes.data() + off);
        off += 4;
        for (uint64_t p = 0; p < pixels; ++p) {
            out.deltas[deltaPos++] =
                static_cast<int8_t>(bytes[off]);  // two's-complement s8
            ++off;
        }
    }
    return true;
}

bool parseTri(const std::vector<uint8_t>& bytes, TriData& out) {
    out = TriData{};
    if (!hasMagic(bytes, "FRTRI003")) return false;
    out.vertexCount = readU32(bytes.data() + 8);
    out.triangleCount = readU32(bytes.data() + 12);
    out.quadCount = readU32(bytes.data() + 16);
    out.numLabels = readU32(bytes.data() + 20);
    out.labelSize = readU32(bytes.data() + 24);
    out.numTexCoords = readU32(bytes.data() + 28);
    out.ext = readU32(bytes.data() + 32);
    out.morphDifferenceCount = readU32(bytes.data() + 36);
    out.morphStatCount = readU32(bytes.data() + 40);
    out.kStatVertices = readU32(bytes.data() + 44);
    const uint64_t vertices =
        static_cast<uint64_t>(out.vertexCount) + out.kStatVertices;
    const uint64_t need = 64ull + vertices * 12ull +
                          static_cast<uint64_t>(out.triangleCount) * 12ull +
                          static_cast<uint64_t>(out.quadCount) * 16ull;
    if (need > bytes.size()) return false;
    size_t off = 64;
    out.vertices.resize(static_cast<size_t>(vertices));
    for (uint64_t i = 0; i < vertices; ++i) {
        for (int k = 0; k < 3; ++k) {
            out.vertices[i][k] = readF32(bytes.data() + off);
            off += 4;
        }
    }
    out.triangles.resize(out.triangleCount);
    for (uint32_t i = 0; i < out.triangleCount; ++i) {
        for (int k = 0; k < 3; ++k) {
            out.triangles[i][k] = readI32(bytes.data() + off);
            off += 4;
        }
    }
    out.quads.resize(out.quadCount);
    for (uint32_t i = 0; i < out.quadCount; ++i) {
        for (int k = 0; k < 4; ++k) {
            out.quads[i][k] = readI32(bytes.data() + off);
            off += 4;
        }
    }
    // Labels / texture coordinates / Md / Ms / ext blocks follow; they are
    // kept out of the base mesh path (AI lane refines expression morphs).
    return true;
}

void loadSidecars(AssetManager& assets, const std::string& nifPath,
                  FaceGenSidecars& out) {
    out = FaceGenSidecars{};
    auto loadOne = [&](const char* ext, std::vector<uint8_t>& bytes) -> bool {
        const std::string path = sidecarPathForNif(nifPath, ext);
        if (path.empty() || !assets.fileExists(path)) return false;
        bytes = assets.loadFileData(path);
        return !bytes.empty();
    };
    std::vector<uint8_t> bytes;
    if (loadOne("egm", bytes)) out.hasEgm = parseEgm(bytes, out.egm);
    bytes.clear();
    if (loadOne("egt", bytes)) out.hasEgt = parseEgt(bytes, out.egt);
    bytes.clear();
    if (loadOne("tri", bytes)) out.hasTri = parseTri(bytes, out.tri);
}

bool applyEgm(const EgmData& egm,
              const std::array<float, 50>& symmetricCoefficients,
              const std::array<float, 30>& asymmetricCoefficients,
              std::vector<std::array<float, 3>>& vertices,
              EgmApplyStats* stats) {
    if (stats) *stats = EgmApplyStats{};
    // Original FUN_00558840: local_6c is the mesh vertex count; only the
    // delta array length is checked against it, then the first local_6c
    // vertices are morphed (v1007 §1/S3).
    if (vertices.size() > egm.vertexCount) return false;
    const size_t V = egm.vertexCount;
    const size_t meshVertices = vertices.size();
    std::vector<std::array<float, 3>> displacement;
    if (stats && meshVertices > 0) {
        displacement.assign(meshVertices, std::array<float, 3>{0.0f, 0.0f, 0.0f});
    }
    for (uint32_t m = 0; m < egm.modeCount(); ++m) {
        const float coeff =
            m < egm.symmetricModes
                ? symmetricCoefficients[m]
                : asymmetricCoefficients[m - egm.symmetricModes];
        if (coeff == 0.0f) continue;
        const float factor = egm.scales[m] * coeff;
        if (factor == 0.0f) continue;
        if (stats) ++stats->modesApplied;
        const size_t base = static_cast<size_t>(m) * V * 3;
        for (size_t v = 0; v < meshVertices; ++v) {
            for (size_t k = 0; k < 3; ++k) {
                const float delta =
                    static_cast<float>(egm.deltas[base + v * 3 + k]) * factor;
                vertices[v][k] += delta;
                if (stats) displacement[v][k] += delta;
            }
        }
    }
    if (stats) {
        // Ruling 22 review: this counts the mesh prefix the loops visited, even
        // when every coefficient is 0 (no vertex then moves; see verticesChanged).
        stats->appliedVertices = static_cast<uint32_t>(meshVertices);
        for (size_t v = 0; v < meshVertices; ++v) {
            const float dx = displacement[v][0];
            const float dy = displacement[v][1];
            const float dz = displacement[v][2];
            const float mag = std::sqrt(dx * dx + dy * dy + dz * dz);
            if (mag > 0.0f) ++stats->verticesChanged;
            if (mag > stats->maxDelta) stats->maxDelta = mag;
        }
    }
    return true;
}

bool applyEgt(const EgtData& egt,
              const std::array<float, 50>& symmetricCoefficients,
              const std::array<float, 30>& asymmetricCoefficients,
              std::vector<std::array<float, 3>>& pixels) {
    const size_t pixelCount =
        static_cast<size_t>(egt.width) * static_cast<size_t>(egt.height);
    if (pixels.size() != pixelCount) return false;
    const size_t channels = pixelCount * 3;
    for (uint32_t m = 0; m < egt.modeCount(); ++m) {
        const float coeff =
            m < egt.symmetricModes
                ? symmetricCoefficients[m]
                : asymmetricCoefficients[m - egt.symmetricModes];
        if (coeff == 0.0f) continue;
        const float factor = egt.scales[m] * coeff;
        if (factor == 0.0f) continue;
        const size_t base = static_cast<size_t>(m) * channels;
        for (size_t p = 0; p < pixelCount; ++p) {
            for (size_t k = 0; k < 3; ++k) {
                pixels[p][k] +=
                    static_cast<float>(
                        egt.deltas[base + p * 3 + k]) * factor;
            }
        }
    }
    return true;
}

}  // namespace facegen
