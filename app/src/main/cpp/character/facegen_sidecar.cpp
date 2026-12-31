#include "facegen_sidecar.h"

#include "../assets/asset_manager.h"

#include <algorithm>
#include <cmath>
#include <cstdio>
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
    const uint64_t pixels = static_cast<uint64_t>(out.width) * out.height;
    const uint64_t stride = 4ull + pixels * 3ull;
    const uint64_t expected = 64ull + modes * stride;
    if (out.width == 0 || out.height == 0 || expected != bytes.size())
        return false;
    out.scales.resize(static_cast<size_t>(modes));
    out.deltas.resize(static_cast<size_t>(modes * pixels * 3ull));
    size_t off = 64;
    for (uint64_t m = 0; m < modes; ++m) {
        out.scales[m] = readF32(bytes.data() + off);
        off += 4;
        // v1012 S6: each mode stores three channel planes (r, g, b), each
        // width*height signed bytes (not RGB interleaved).
        for (uint64_t ch = 0; ch < 3; ++ch) {
            const size_t base = static_cast<size_t>((m * 3ull + ch) * pixels);
            for (uint64_t p = 0; p < pixels; ++p) {
                out.deltas[base + static_cast<size_t>(p)] =
                    static_cast<int8_t>(bytes[off++]);  // two's-complement s8
            }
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
    // Label tables (LV / LS). All 85 shipped TRI sidecars have LV = LS = 0
    // (v1012 S7 / v942 §5.1); refuse the unsupported non-zero layout instead
    // of guessing its record size.
    if (out.numLabels != 0 || out.labelSize != 0) return false;
    if ((out.ext & 1u) != 0) {
        if (out.numTexCoords == 0) {
            const uint64_t uvBytes =
                static_cast<uint64_t>(out.vertexCount) * 8ull;
            if (off + uvBytes > bytes.size()) return false;
            off += static_cast<size_t>(uvBytes);
        } else {
            const uint64_t uvBytes =
                static_cast<uint64_t>(out.numTexCoords) * 8ull +
                static_cast<uint64_t>(out.triangleCount) * 12ull +
                static_cast<uint64_t>(out.quadCount) * 16ull;
            if (off + uvBytes > bytes.size()) return false;
            off += static_cast<size_t>(uvBytes);
        }
    }
    // Md: u32 N + label[N incl. NUL] + f32 scale + V * (s16 x,y,z).
    out.differences.resize(out.morphDifferenceCount);
    for (uint32_t i = 0; i < out.morphDifferenceCount; ++i) {
        if (off + 4 > bytes.size()) return false;
        const uint32_t labelLen = readU32(bytes.data() + off);
        off += 4;
        if (off + labelLen + 4ull + static_cast<uint64_t>(out.vertexCount) * 6ull >
            bytes.size()) {
            return false;
        }
        std::string label(reinterpret_cast<const char*>(bytes.data() + off),
                          labelLen);
        while (!label.empty() && label.back() == '\0') label.pop_back();
        off += labelLen;
        TriMorphDifference& md = out.differences[i];
        md.label = std::move(label);
        md.scale = readF32(bytes.data() + off);
        off += 4;
        md.deltas.resize(out.vertexCount);
        for (uint32_t v = 0; v < out.vertexCount; ++v) {
            for (int k = 0; k < 3; ++k) {
                md.deltas[v][k] =
                    static_cast<float>(readI16(bytes.data() + off)) *
                    md.scale;
                off += 2;
            }
        }
    }
    // Ms: u32 N + label[N incl. NUL] + i32 L + L * i32 VtxIdxList. The
    // cumulative target index starts at V and advances by L per record.
    out.stats.resize(out.morphStatCount);
    uint64_t cumulative = out.vertexCount;
    for (uint32_t i = 0; i < out.morphStatCount; ++i) {
        if (off + 4 > bytes.size()) return false;
        const uint32_t labelLen = readU32(bytes.data() + off);
        off += 4;
        if (off + labelLen + 4ull > bytes.size()) return false;
        std::string label(reinterpret_cast<const char*>(bytes.data() + off),
                          labelLen);
        while (!label.empty() && label.back() == '\0') label.pop_back();
        off += labelLen;
        const int32_t count = readI32(bytes.data() + off);
        off += 4;
        if (count < 0) return false;
        if (off + static_cast<uint64_t>(count) * 4ull > bytes.size())
            return false;
        TriMorphStat& ms = out.stats[i];
        ms.label = std::move(label);
        ms.sourceVertexStart = static_cast<uint32_t>(cumulative);
        ms.vertexIndices.resize(static_cast<size_t>(count));
        for (int32_t k = 0; k < count; ++k) {
            ms.vertexIndices[static_cast<size_t>(k)] =
                readI32(bytes.data() + off);
            off += 4;
        }
        cumulative += static_cast<uint64_t>(count);
    }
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
              const std::array<float, 50>& textureCoefficients,
              std::vector<uint8_t>& rgbaOut) {
    const uint64_t pixelCount64 =
        static_cast<uint64_t>(egt.width) * egt.height;
    if (egt.width == 0 || egt.height == 0) return false;
    const size_t pixelCount = static_cast<size_t>(pixelCount64);
    const uint64_t modeCount = egt.modeCount();
    if (egt.scales.size() < modeCount) return false;
    if (egt.deltas.size() < modeCount * pixelCount * 3ull) return false;
    rgbaOut.assign(pixelCount * 4, 0);
    std::vector<int32_t> accum(pixelCount * 3, 0);
    // v1012 S6: face path clamps the EGT mode count to 0x1e (30).
    const uint32_t faceModeLimit =
        modeCount < 30u ? static_cast<uint32_t>(modeCount) : 30u;
    for (uint32_t m = 0; m < faceModeLimit; ++m) {
        // 0x5581df..: ftol_i32(x2[m] * 256.0), skip when 0.
        const int32_t ai = static_cast<int32_t>(
            static_cast<double>(textureCoefficients[m]) * 256.0);
        if (ai == 0) continue;
        // 0x55826e..: ftol_i32(scale[m] * 256.0), f = a * b (i32).
        const int32_t bi = static_cast<int32_t>(
            static_cast<double>(egt.scales[m]) * 256.0);
        const int32_t f = static_cast<int32_t>(
            static_cast<uint32_t>(ai) * static_cast<uint32_t>(bi));
        const size_t modeBase =
            static_cast<size_t>(m) * 3ull * pixelCount;
        for (size_t p = 0; p < pixelCount; ++p) {
            for (size_t ch = 0; ch < 3; ++ch) {
                const int32_t d = static_cast<int32_t>(
                    egt.deltas[modeBase + ch * pixelCount + p]);
                accum[p * 3 + ch] += d * f;
            }
        }
    }
    // 0x558351..0x558491: int32 accum * 1/65536 -> float, then FUN_0054da40
    // converts all four components: clamp [-255,255] -> floor -> (+255)*0.5
    // -> trunc toward zero. The 4th float component is not written by the
    // accumulation loop, but FUN_00557e60 zero-initializes the float RGBA
    // buffer (0x557fe2 fldz -> the four DWORDs at [esp+0x54..0x63]), so its
    // input is 0.0f and FUN_0054da40 yields trunc((floor(0)+255)*0.5)=127.
    auto quantizeU8 = [](float v) -> uint8_t {
        if (v < -255.0f) v = -255.0f;
        if (v > 255.0f) v = 255.0f;
        const float floored = std::floor(v);
        const int value = static_cast<int>((floored + 255.0f) * 0.5f);
        return static_cast<uint8_t>(value < 0 ? 0 : (value > 255 ? 255 : value));
    };
    for (size_t p = 0; p < pixelCount; ++p) {
        for (size_t ch = 0; ch < 3; ++ch) {
            const float v = static_cast<float>(
                static_cast<double>(accum[p * 3 + ch]) *
                (1.0 / 65536.0));
            rgbaOut[p * 4 + ch] = quantizeU8(v);
        }
        rgbaOut[p * 4 + 3] = quantizeU8(0.0f);
    }
    return true;
}

std::string faceDdsPath(const std::string& headIconPath, bool isFemale, int age,
                        const std::function<bool(const std::string&)>& exists) {
    if (headIconPath.empty() || age < 0 || age > 100) return {};
    const size_t dot = headIconPath.find_last_of('.');
    if (dot == std::string::npos || dot == 0) return {};
    const std::string base = headIconPath.substr(0, dot);
    const char genderChar = isFemale ? 'F' : 'M';
    auto makePath = [&](int value) {
        char suffix[32];
        std::snprintf(suffix, sizeof(suffix), "%c%d.dds", genderChar, value);
        return "Textures\\" + base + suffix;
    };
    // Exact age first (FUN_00551a00 0x551a84..0x551aba).
    const std::string exact = makePath(age);
    if (!exists || exists(exact)) return exact;
    // Fallback: floor(age/10)*10 down to 0 by -10 (0x551abe..0x551b07).
    for (int value = (age / 10) * 10; value >= 0; value -= 10) {
        const std::string candidate = makePath(value);
        if (exists(candidate)) return candidate;
    }
    return {};
}

namespace {

constexpr const char* kExpressionLabels[13] = {
    "Anger", "Fear", "Happy", "Sad", "Surprise",
    "DispAnger1", "DispAnger2", "DispAnger3", "DispAnger4",
    "DispHappy1", "DispHappy2", "DispHappy3", "DispHappy4"};
constexpr const char* kModifierLabels[17] = {
    "BlinkLeft", "BlinkRight", "BrowDownLeft", "BrowDownRight",
    "BrowInLeft", "BrowInRight", "BrowUpLeft", "BrowUpRight",
    "LookDown", "LookLeft", "LookRight", "LookUp",
    "SquintLeft", "SquintRight", "HeadPitch", "HeadRoll", "HeadYaw"};
constexpr const char* kPhonemeLabels[16] = {
    "Aah", "BigAah", "BMP", "ChJSh", "DST", "Eee", "Eh", "FV",
    "I", "K", "N", "Oh", "OohQ", "R", "Th", "W"};
constexpr const char* kCustomLabels[1] = {"VampireMorph"};

const TriMorphDifference* findDifference(const TriData& tri,
                                         const char* label) {
    for (const auto& md : tri.differences) {
        if (md.label == label) return &md;
    }
    return nullptr;
}

const TriMorphStat* findStat(const TriData& tri, const char* label) {
    for (const auto& ms : tri.stats) {
        if (ms.label == label) return &ms;
    }
    return nullptr;
}

bool applyMorphForLabel(const TriData& tri, const char* label, float weight,
                        const std::vector<std::array<float, 3>>& baseVertices,
                        std::vector<std::array<float, 3>>& outVertices) {
    if (!(weight > 0.0f && weight <= 1.0f)) return true;  // skip
    const TriMorphStat* ms = findStat(tri, label);
    if (ms) {
        // Ms wins over Md for the same label (v942 §5.1).
        for (size_t k = 0; k < ms->vertexIndices.size(); ++k) {
            const int32_t idx = ms->vertexIndices[k];
            if (idx < 0 || static_cast<size_t>(idx) >= outVertices.size() ||
                static_cast<size_t>(idx) >= baseVertices.size()) {
                return false;
            }
            const size_t targetIdx = ms->sourceVertexStart + k;
            if (targetIdx >= tri.vertices.size() &&
                targetIdx >= baseVertices.size()) {
                return false;
            }
            const auto& target =
                targetIdx < baseVertices.size() ? baseVertices[targetIdx]
                                                : tri.vertices[targetIdx];
            const auto& src = baseVertices[static_cast<size_t>(idx)];
            for (int c = 0; c < 3; ++c) {
                outVertices[static_cast<size_t>(idx)][c] +=
                    (target[c] - src[c]) * weight;
            }
        }
        return true;
    }
    const TriMorphDifference* md = findDifference(tri, label);
    if (!md) return true;  // label absent from this TRI: nothing to apply
    const size_t vertexLimit =
        std::min(outVertices.size(), static_cast<size_t>(tri.vertexCount));
    if (md->deltas.size() < vertexLimit) return false;
    for (size_t v = 0; v < vertexLimit; ++v) {
        for (int c = 0; c < 3; ++c) {
            outVertices[v][c] += md->deltas[v][c] * weight;
        }
    }
    return true;
}

template <size_t N>
bool applyCategory(const TriData& tri, const std::array<float, N>& weights,
                   const char* const (&labels)[N],
                   const std::vector<std::array<float, 3>>& baseVertices,
                   std::vector<std::array<float, 3>>& outVertices) {
    for (size_t i = 0; i < N; ++i) {
        if (!applyMorphForLabel(tri, labels[i], weights[i], baseVertices,
                                outVertices)) {
            return false;
        }
    }
    return true;
}

}  // namespace

bool applyTriMorphs(const TriData& tri,
                    const FaceGenAnimationWeights& weights,
                    const std::vector<std::array<float, 3>>& baseVertices,
                    std::vector<std::array<float, 3>>& outVertices) {
    outVertices = baseVertices;
    if (baseVertices.empty()) return true;
    // 0x55d1b0 call order: phoneme (0x55caa0), expression (0x55c850),
    // modifier (0x55c900), custom (0x55cb50).
    if (!applyCategory(tri, weights.phoneme, kPhonemeLabels, baseVertices,
                       outVertices)) {
        return false;
    }
    if (!applyCategory(tri, weights.expression, kExpressionLabels, baseVertices,
                       outVertices)) {
        return false;
    }
    // #288 S7 (v1046 §2.3, 0x54F5E0/0x55C900): the look pairs are split into
    // max(0, difference) before applying, and HeadPitch/Roll/Yaw (14..16) are
    // skipped by the 0x55C900 jump table.
    std::array<float, 17> modifierWeights = weights.modifier;
    const float lookDown = modifierWeights[8];
    const float lookLeft = modifierWeights[9];
    const float lookRight = modifierWeights[10];
    const float lookUp = modifierWeights[11];
    modifierWeights[8] = std::max(0.0f, lookDown - lookUp);    // LookDown
    modifierWeights[11] = std::max(0.0f, lookUp - lookDown);   // LookUp
    modifierWeights[9] = std::max(0.0f, lookLeft - lookRight); // LookLeft
    modifierWeights[10] = std::max(0.0f, lookRight - lookLeft); // LookRight
    modifierWeights[14] = 0.0f;  // HeadPitch
    modifierWeights[15] = 0.0f;  // HeadRoll
    modifierWeights[16] = 0.0f;  // HeadYaw
    if (!applyCategory(tri, modifierWeights, kModifierLabels, baseVertices,
                       outVertices)) {
        return false;
    }
    if (!applyCategory(tri, weights.custom, kCustomLabels, baseVertices,
                       outVertices)) {
        return false;
    }
    return true;
}

}  // namespace facegen
