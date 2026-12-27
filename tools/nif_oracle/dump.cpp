// Shared oracle dump driver for the original NIFParser and the Rust FFI shim.
// Prints a deterministic text dump of the parsed NIF to stdout so the two
// builds can be diffed bit-for-bit. Floats use %a (hex) and vector payloads
// are compared through FNV-1a hashes over their raw bytes.
#include "nif_parser.h"

#include <cstdint>
#include <cstdio>
#include <cstring>
#include <string>
#include <vector>

namespace {

uint64_t fnv1a(const void* data, size_t size, uint64_t hash = 1469598103934665603ULL) {
    const auto* p = static_cast<const unsigned char*>(data);
    for (size_t i = 0; i < size; ++i) {
        hash ^= p[i];
        hash *= 1099511628211ULL;
    }
    return hash;
}

template <typename T>
uint64_t hash_vec(const std::vector<T>& v) {
    return fnv1a(v.data(), v.size() * sizeof(T));
}

// bhkNiTriStripsShape / bhkMeshShape: the strip vertices live in separate
// bhkNiTriStripsData blocks, so the shape itself only carries the references —
// same rule as the collision/list refs (index + resolved type, 0xFFFFFFFF ->
// none). `prefix` keeps the existing "shape ..." lines byte-identical.
void print_strips_shape(const NIFParser& parser, const CollisionShape& shape,
                        const char* prefix) {
    printf("%s radius=%.9g strips_refs=%zu\n", prefix, shape.radius,
           shape.stripsDataRefs.size());
    for (size_t i = 0; i < shape.stripsDataRefs.size(); ++i) {
        const uint32_t index = shape.stripsDataRefs[i];
        if (index == 0xFFFFFFFFu) {
            printf("  strips_ref[%zu]=none\n", i);
        } else {
            const std::string type = parser.getBlockTypeName(index);
            printf("  strips_ref[%zu]=%u(%s)\n", i, index,
                   type.empty() ? "?" : type.c_str());
        }
    }
}

// Defined below, after the dump helpers that use it.
std::string sha1_hex(const void* data, size_t size);

// #236: one NiTriStripsData block. The strip payload is printed raw (no triangle
// expansion) so the strip boundaries survive the comparison. Up to 64 elements
// are printed whole; past that only the first/last 16 plus a SHA-1 over the full
// raw array, the same rule the convex-hull arrays use.
void print_tri_strips_data(uint32_t index, const NIFTriStripsData& data) {
    const size_t LIMIT = 16;
    const size_t WINDOW = 64;
    printf("stripdata[%u] size=%u verts=%u read=%zu tris=%u strips=%zu points=%zu\n",
           index, data.bodySize, data.vertexCount, data.vertices.size(),
           data.triangleCount, data.stripLengths.size(), data.stripPoints.size());

    const size_t nv = data.vertices.size();
    auto emit_vertices = [&](size_t begin, size_t end) {
        for (size_t i = begin; i < end; ++i) {
            const NIFVector3& v = data.vertices[i];
            printf("  stripdata_vertex[%zu]=%.9g %.9g %.9g\n", i, v.x, v.y, v.z);
        }
    };
    if (nv <= WINDOW) {
        emit_vertices(0, nv);
    } else {
        emit_vertices(0, LIMIT);
        printf("  stripdata_vertices_middle=%zu\n", nv - 2 * LIMIT);
        emit_vertices(nv - LIMIT, nv);
    }
    printf("stripdata[%u] vertices_sha1=%s\n", index,
           sha1_hex(data.vertices.data(),
                    data.vertices.size() * sizeof(NIFVector3)).c_str());

    const size_t nl = data.stripLengths.size();
    auto emit_lengths = [&](size_t begin, size_t end) {
        for (size_t i = begin; i < end; ++i) {
            printf("  strip_length[%zu]=%u\n", i,
                   static_cast<unsigned>(data.stripLengths[i]));
        }
    };
    if (nl <= WINDOW) {
        emit_lengths(0, nl);
    } else {
        emit_lengths(0, LIMIT);
        printf("  strip_lengths_middle=%zu\n", nl - 2 * LIMIT);
        emit_lengths(nl - LIMIT, nl);
    }
    printf("stripdata[%u] lengths_sha1=%s\n", index,
           sha1_hex(data.stripLengths.data(),
                    data.stripLengths.size() * sizeof(uint16_t)).c_str());

    const size_t np = data.stripPoints.size();
    auto emit_points = [&](size_t begin, size_t end) {
        for (size_t i = begin; i < end; ++i) {
            printf("  strip_point[%zu]=%u\n", i,
                   static_cast<unsigned>(data.stripPoints[i]));
        }
    };
    if (np <= WINDOW) {
        emit_points(0, np);
    } else {
        emit_points(0, LIMIT);
        printf("  strip_points_middle=%zu\n", np - 2 * LIMIT);
        emit_points(np - LIMIT, np);
    }
    printf("stripdata[%u] points_sha1=%s\n", index,
           sha1_hex(data.stripPoints.data(),
                    data.stripPoints.size() * sizeof(uint16_t)).c_str());
}

// #236: skinning blocks. The block-table references are printed as an index
// plus the type it resolves to (0xFFFFFFFF -> none); the arrays are bounded
// with first/last windows plus a SHA-1 over the canonical little-endian bytes
// so a value change in the middle of a weight/indices stream still shows up.
std::string describe_block_ref(const NIFParser& parser, uint32_t index) {
    if (index == 0xFFFFFFFFu) return "none";
    const std::string type = parser.getBlockTypeName(index);
    char buf[64];
    snprintf(buf, sizeof(buf), "%u(%s)", index,
             type.empty() ? "?" : type.c_str());
    return buf;
}

void append_u16_le(std::vector<unsigned char>& out, uint16_t value) {
    out.push_back(static_cast<unsigned char>(value & 0xFF));
    out.push_back(static_cast<unsigned char>((value >> 8) & 0xFF));
}

void append_u32_le(std::vector<unsigned char>& out, uint32_t value) {
    for (int i = 0; i < 4; ++i) {
        out.push_back(static_cast<unsigned char>((value >> (i * 8)) & 0xFF));
    }
}

void append_f32_le(std::vector<unsigned char>& out, float value) {
    uint32_t bits = 0;
    memcpy(&bits, &value, sizeof(bits));
    append_u32_le(out, bits);
}

void print_skin_instance(const NIFParser& parser, uint32_t block,
                         const NIFSkinInstance& skin) {
    printf("skininst[%u] data=%s partition=%s skeleton=%s bones=%zu\n", block,
           describe_block_ref(parser, skin.skinDataIndex).c_str(),
           describe_block_ref(parser, skin.skinPartitionIndex).c_str(),
           describe_block_ref(parser, skin.skeletonRootIndex).c_str(),
           skin.boneNodeIndices.size());
    const size_t LIMIT = 16;
    const size_t WINDOW = 64;
    const size_t n = skin.boneNodeIndices.size();
    auto emit = [&](size_t begin, size_t end) {
        for (size_t k = begin; k < end; ++k) {
            printf("  skininst_bone[%u][%zu]=%s\n", block, k,
                   describe_block_ref(parser, skin.boneNodeIndices[k]).c_str());
        }
    };
    if (n <= WINDOW) {
        emit(0, n);
    } else {
        emit(0, LIMIT);
        printf("  skininst_bones_middle=%zu\n", n - 2 * LIMIT);
        emit(n - LIMIT, n);
        std::vector<unsigned char> bytes;
        bytes.reserve(n * 4);
        for (uint32_t index : skin.boneNodeIndices) append_u32_le(bytes, index);
        printf("  skininst_bones_sha1=%s\n",
               sha1_hex(bytes.data(), bytes.size()).c_str());
    }
}

void print_skin_data(uint32_t block, const NIFSkinData& data) {
    printf("skindata[%u] root_rotation=", block);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            printf("%.9g ", data.rootRotation.m[i][j]);
        }
    }
    printf("root_translation=%.9g %.9g %.9g root_scale=%.9g bones=%u\n",
           data.rootTranslation.x, data.rootTranslation.y, data.rootTranslation.z,
           data.rootScale, data.numBones);
    for (size_t b = 0; b < data.boneData.size(); ++b) {
        const NIFBoneData& bone = data.boneData[b];
        std::vector<unsigned char> bytes;
        bytes.reserve(bone.vertexWeights.size() * 6);
        for (const NIFVertexWeight& w : bone.vertexWeights) {
            append_u16_le(bytes, w.vertexIndex);
            append_f32_le(bytes, w.weight);
        }
        printf("  skindata_bone[%u][%zu] rotation=", block, b);
        for (int i = 0; i < 3; ++i) {
            for (int j = 0; j < 3; ++j) {
                printf("%.9g ", bone.skinTransform.rotation.m[i][j]);
            }
        }
        printf("translation=%.9g %.9g %.9g scale=%.9g weights=%zu weights_sha1=%s\n",
               bone.skinTransform.translation.x, bone.skinTransform.translation.y,
               bone.skinTransform.translation.z, bone.skinTransform.scale,
               bone.vertexWeights.size(),
               sha1_hex(bytes.data(), bytes.size()).c_str());
        const size_t LIMIT = 8;
        const size_t n = bone.vertexWeights.size();
        auto emit = [&](size_t begin, size_t end) {
            for (size_t k = begin; k < end; ++k) {
                const NIFVertexWeight& w = bone.vertexWeights[k];
                printf("    skindata_weight[%u][%zu][%zu]=%u %.9g\n", block, b, k,
                       static_cast<unsigned>(w.vertexIndex), w.weight);
            }
        };
        if (n <= 2 * LIMIT) {
            emit(0, n);
        } else {
            emit(0, LIMIT);
            printf("    skindata_weights_middle[%u][%zu]=%zu\n", block, b,
                   n - 2 * LIMIT);
            emit(n - LIMIT, n);
        }
    }
}

void print_skin_partition(uint32_t block, const NIFSkinPartition& partition) {
    printf("skinpart[%u] partitions=%zu max_bones_per_partition=%u max_bones_per_vertex=%u\n",
           block, partition.partitions.size(), partition.maxBonesPerPartition,
           partition.maxBonesPerVertex);
    for (size_t p = 0; p < partition.partitions.size(); ++p) {
        const NIFSkinPartition::Partition& part = partition.partitions[p];
        printf("  skinpart_entry[%u][%zu] vertices=%u triangles=%u palette=%zu packed=%zu indices=%zu\n",
               block, p, part.numVertices, part.numTriangles,
               part.bonePalette.bones.size(), part.packedWeights.size(),
               part.indices.size());

        const size_t LIMIT = 16;
        const size_t WINDOW = 64;
        {
            const auto& bones = part.bonePalette.bones;
            const size_t n = bones.size();
            auto emit = [&](size_t begin, size_t end) {
                for (size_t k = begin; k < end; ++k) {
                    printf("    skinpart_palette[%u][%zu][%zu]=%u\n", block, p, k,
                           static_cast<unsigned>(bones[k]));
                }
            };
            if (n <= WINDOW) {
                emit(0, n);
            } else {
                emit(0, LIMIT);
                printf("    skinpart_palette_middle[%u][%zu]=%zu\n", block, p,
                       n - 2 * LIMIT);
                emit(n - LIMIT, n);
            }
        }
        {
            const auto& weights = part.packedWeights;
            std::vector<unsigned char> bytes;
            bytes.reserve(weights.size() * 24);
            for (const GPUVertexWeight& w : weights) {
                for (int k = 0; k < 4; ++k) append_u16_le(bytes, w.boneIndices[k]);
                for (int k = 0; k < 4; ++k) append_f32_le(bytes, w.weights[k]);
            }
            printf("    skinpart_packed_sha1[%u][%zu]=%s\n", block, p,
                   sha1_hex(bytes.data(), bytes.size()).c_str());
            const size_t n = weights.size();
            auto emit = [&](size_t begin, size_t end) {
                for (size_t k = begin; k < end; ++k) {
                    const GPUVertexWeight& w = weights[k];
                    printf("    skinpart_packed[%u][%zu][%zu]=%u %u %u %u %.9g %.9g %.9g %.9g\n",
                           block, p, k, static_cast<unsigned>(w.boneIndices[0]),
                           static_cast<unsigned>(w.boneIndices[1]),
                           static_cast<unsigned>(w.boneIndices[2]),
                           static_cast<unsigned>(w.boneIndices[3]),
                           w.weights[0], w.weights[1], w.weights[2], w.weights[3]);
                }
            };
            if (n <= 2 * LIMIT) {
                emit(0, n);
            } else {
                emit(0, LIMIT);
                printf("    skinpart_packed_middle[%u][%zu]=%zu\n", block, p,
                       n - 2 * LIMIT);
                emit(n - LIMIT, n);
            }
        }
        {
            const auto& indices = part.indices;
            std::vector<unsigned char> bytes;
            bytes.reserve(indices.size() * 2);
            for (uint16_t index : indices) append_u16_le(bytes, index);
            printf("    skinpart_indices_sha1[%u][%zu]=%s\n", block, p,
                   sha1_hex(bytes.data(), bytes.size()).c_str());
            const size_t n = indices.size();
            auto emit = [&](size_t begin, size_t end) {
                for (size_t k = begin; k < end; ++k) {
                    printf("    skinpart_index[%u][%zu][%zu]=%u\n", block, p, k,
                           static_cast<unsigned>(indices[k]));
                }
            };
            if (n <= 2 * LIMIT) {
                emit(0, n);
            } else {
                emit(0, LIMIT);
                printf("    skinpart_indices_middle[%u][%zu]=%zu\n", block, p,
                       n - 2 * LIMIT);
                emit(n - LIMIT, n);
            }
        }
    }
}

// Minimal SHA-1, used for the large variable-length payloads (#236) where the
// first/last few elements would hide a shift in the middle. The bytes hashed are
// the raw little-endian floats, so the digest is over what is on disk.
std::string sha1_hex(const void* data, size_t size) {
    const auto* p = static_cast<const unsigned char*>(data);
    uint32_t h[5] = {0x67452301u, 0xEFCDAB89u, 0x98BADCFEu, 0x10325476u, 0xC3D2E1F0u};
    auto rol = [](uint32_t x, int n) { return (x << n) | (x >> (32 - n)); };

    std::vector<unsigned char> msg;
    if (size != 0) msg.assign(p, p + size);
    const uint64_t bitLen = static_cast<uint64_t>(size) * 8;
    msg.push_back(0x80);
    while (msg.size() % 64 != 56) msg.push_back(0x00);
    for (int i = 7; i >= 0; --i) {
        msg.push_back(static_cast<unsigned char>((bitLen >> (i * 8)) & 0xFF));
    }

    for (size_t off = 0; off < msg.size(); off += 64) {
        uint32_t w[80];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(msg[off + i * 4]) << 24) |
                   (static_cast<uint32_t>(msg[off + i * 4 + 1]) << 16) |
                   (static_cast<uint32_t>(msg[off + i * 4 + 2]) << 8) |
                   static_cast<uint32_t>(msg[off + i * 4 + 3]);
        }
        for (int i = 16; i < 80; ++i) {
            w[i] = rol(w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16], 1);
        }
        uint32_t a1 = h[0], b1 = h[1], c1 = h[2], d1 = h[3], e1 = h[4];
        for (int i = 0; i < 80; ++i) {
            uint32_t f, k;
            if (i < 20)      { f = (b1 & c1) | (~b1 & d1);         k = 0x5A827999u; }
            else if (i < 40) { f = b1 ^ c1 ^ d1;                   k = 0x6ED9EBA1u; }
            else if (i < 60) { f = (b1 & c1) | (b1 & d1) | (c1 & d1); k = 0x8F1BBCDCu; }
            else             { f = b1 ^ c1 ^ d1;                   k = 0xCA62C1D6u; }
            const uint32_t tmp = rol(a1, 5) + f + e1 + k + w[i];
            e1 = d1; d1 = c1; c1 = rol(b1, 30); b1 = a1; a1 = tmp;
        }
        h[0] += a1; h[1] += b1; h[2] += c1; h[3] += d1; h[4] += e1;
    }

    char out[41];
    for (int i = 0; i < 5; ++i) {
        snprintf(out + i * 8, 9, "%08x", h[i]);
    }
    return std::string(out);
}

// Floats print as their raw IEEE-754 bits. %a renders denormals and NaN
// differently under glibc and the MSVC runtime, so the text is not portable even
// when the value is (found on the legacy 4.0.0.2 markers, 2026-11-26).
void f32(float v) {
    uint32_t bits;
    memcpy(&bits, &v, sizeof(bits));
    printf("%08x", bits);
}

void dump_geometry(const char* tag, const NIFGeometry& g) {
    printf("%s name=%s\n", tag, g.name.c_str());
    printf("%s diffuse=%s normal=%s\n", tag, g.diffuseTexture.c_str(), g.normalTexture.c_str());
    printf("%s verts=%zu hash=%016llx\n", tag, g.vertices.size(),
           static_cast<unsigned long long>(hash_vec(g.vertices)));
    printf("%s norms=%zu hash=%016llx\n", tag, g.normals.size(),
           static_cast<unsigned long long>(hash_vec(g.normals)));
    printf("%s colors=%zu hash=%016llx\n", tag, g.colors.size(),
           static_cast<unsigned long long>(hash_vec(g.colors)));
    printf("%s texcoords=%zu hash=%016llx\n", tag, g.texCoords.size(),
           static_cast<unsigned long long>(hash_vec(g.texCoords)));
    printf("%s tris=%zu hash=%016llx\n", tag, g.triangles.size(),
           static_cast<unsigned long long>(hash_vec(g.triangles)));
    if (!g.vertices.empty()) {
        float minx = g.vertices[0].x, miny = g.vertices[0].y, minz = g.vertices[0].z;
        float maxx = minx, maxy = miny, maxz = minz;
        for (const auto& v : g.vertices) {
            if (v.x < minx) minx = v.x;
            if (v.y < miny) miny = v.y;
            if (v.z < minz) minz = v.z;
            if (v.x > maxx) maxx = v.x;
            if (v.y > maxy) maxy = v.y;
            if (v.z > maxz) maxz = v.z;
        }
        printf("%s bbox_min=", tag);
        f32(minx); printf(" "); f32(miny); printf(" "); f32(minz);
        printf(" bbox_max=");
        f32(maxx); printf(" "); f32(maxy); printf(" "); f32(maxz);
        printf("\n");
    }
    printf("%s transform rot=[", tag);
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            f32(g.transform.rotation.m[i][j]);
            printf(" ");
        }
    }
    printf("] trans=");
    f32(g.transform.translation.x); printf(" ");
    f32(g.transform.translation.y); printf(" ");
    f32(g.transform.translation.z);
    printf(" scale=");
    f32(g.transform.scale);
    printf("\n");
}

}  // namespace

int main(int argc, char** argv) {
    if (argc < 2) {
        fprintf(stderr, "usage: %s <file.nif>\n", argv[0]);
        return 2;
    }

    NIFParser parser;
    bool ok = parser.parseFile(argv[1]);
    printf("parse=%d\n", ok ? 1 : 0);

    const NIFHeader& h = parser.getHeader();
    printf("magic=%s\n", h.magic);
    printf("version=0x%08X endian=%u hasEndianByte=%d legacyNetImmerse=%d hasBlockTypeTable=%d\n",
           h.version, h.endian, h.hasEndianByte ? 1 : 0, h.legacyNetImmerse ? 1 : 0,
           h.hasBlockTypeTable ? 1 : 0);
    printf("userVersion=%u numObjects=%u unknown=%u numGroups=%u\n", h.userVersion, h.numObjects,
           h.unknownField, h.numGroups);
    printf("creator=%s processScript=%s exportScript=%s\n", h.creator.c_str(),
           h.processScript.c_str(), h.exportScript.c_str());
    printf("blockTypes=%zu\n", h.blockTypeNames.size());
    for (size_t i = 0; i < h.blockTypeNames.size(); ++i) {
        printf("  bt[%zu]=%s\n", i, h.blockTypeNames[i].c_str());
    }
    printf("blockTypeIndices=%zu hash=%016llx\n", h.blockTypeIndices.size(),
           static_cast<unsigned long long>(hash_vec(h.blockTypeIndices)));
    printf("blockDataOffset=%zu fileSize=%zu\n", h.blockDataOffset, parser.getFileSize());
    printf("blockCount=%u\n", parser.getBlockCount());

    // #236: scalar payload values, in block order. Decimal + hex so a
    // off-by-one or a swapped field is visible at a glance.
    const uint32_t bsxCount = parser.bsxFlagsCount();
    printf("bsxflags=%u\n", bsxCount);
    for (uint32_t i = 0; i < bsxCount; ++i) {
        uint32_t value = 0;
        if (parser.bsxFlagValue(i, value)) {
            printf("  bsxflags[%u]=%u (0x%08X)\n", i, value, value);
        } else {
            printf("  bsxflags[%u]=?\n", i);
        }
    }

    // #236: every NiTriStripsData block, decoded without expanding its strips,
    // so strip lengths and point indices are compared as stored.
    for (uint32_t i = 0; i < parser.getBlockCount(); ++i) {
        if (parser.getBlockTypeName(i) != "NiTriStripsData") {
            continue;
        }
        NIFTriStripsData data;
        if (!parser.parseTriStripsData(i, data)) {
            printf("stripdata[%u]=none\n", i);
            continue;
        }
        print_tri_strips_data(i, data);
    }

    // #236: NiSkinInstance / NiSkinData / NiSkinPartition payloads, one block
    // at a time so files with several skinned shapes cover each block's refs,
    // transforms, weights and indices.
    for (uint32_t i = 0; i < parser.getBlockCount(); ++i) {
        if (parser.getBlockTypeName(i) != "NiSkinInstance") continue;
        NIFSkinInstance skin;
        if (parser.parseNiSkinInstanceAt(i, skin)) {
            print_skin_instance(parser, i, skin);
        } else {
            printf("skininst[%u]=none\n", i);
        }
    }
    for (uint32_t i = 0; i < parser.getBlockCount(); ++i) {
        if (parser.getBlockTypeName(i) != "NiSkinData") continue;
        NIFSkinData data;
        if (parser.parseNiSkinDataAt(i, data)) {
            print_skin_data(i, data);
        } else {
            printf("skindata[%u]=none\n", i);
        }
    }
    for (uint32_t i = 0; i < parser.getBlockCount(); ++i) {
        if (parser.getBlockTypeName(i) != "NiSkinPartition") continue;
        NIFSkinPartition partition;
        if (parser.parseNiSkinPartitionAt(i, partition)) {
            print_skin_partition(i, partition);
        } else {
            printf("skinpart[%u]=none\n", i);
        }
    }

    // #332: nif-core resolves NiNode/NiBillboardNode inline names for the KF
    // target lookup, but the committed oracle expected dumps were generated by
    // the original C++ parser (tmp/nif_oracle/orig_src, local-only/untracked;
    // CI builds only dump_rust and cannot regenerate the dumps). That parser
    // populated node names only for block 0 and NiTriShape/NiTriStrips blocks,
    // so keep the dump on the same visibility rule until orig is tracked or
    // the oracle regeneration step moves into CI.
    auto oracleDumpName = [&parser](uint32_t index) -> std::string {
        const auto& nodes = parser.getNodes();
        if (index >= nodes.size() || !nodes[index]) return std::string();
        const std::string type = parser.getBlockTypeName(index);
        if (index == 0 || type == "NiTriShape" || type == "NiTriStrips") {
            return nodes[index]->name;
        }
        return std::string();
    };

    // #236: bhkCollisionObject references. Block indices are deterministic, so
    // they are printed as-is, each with the type it resolves to: an index that
    // matches but points at a different type still shows up as a diff.
    {
        CollisionObject collision;
        if (parser.parseBhkCollisionObject(collision)) {
            auto describe = [&parser](uint32_t index) -> std::string {
                if (index == 0xFFFFFFFFu) return "none";
                const std::string type = parser.getBlockTypeName(index);
                char buf[64];
                snprintf(buf, sizeof(buf), "%u(%s)", index,
                         type.empty() ? "?" : type.c_str());
                return buf;
            };
            // #332: resolve the target name through the same oracle-visible
            // rule as the node lines (non-root NiNode names stay "none").
            const std::string targetName = oracleDumpName(collision.nodeIndex);
            printf("collision node_index=%s rigid_body_index=%s target_name=%s\n",
                   describe(collision.nodeIndex).c_str(),
                   describe(collision.rigidBodyIndex).c_str(),
                   targetName.empty() ? "none" : targetName.c_str());

            // #236: the shape the body resolves to, and — for bhkListShape — its
            // child list. Same rule as the collision refs: a block index plus the
            // type it resolves to. Count before elements; 0xFFFFFFFF -> none.
            const CollisionShape& shape = collision.shape;
            printf("shape type=%d\n", static_cast<int>(shape.type));
            if (shape.type == CollisionShapeType::Box ||
                shape.type == CollisionShapeType::Sphere ||
                shape.type == CollisionShapeType::Capsule) {
                // The fixed-size shapes: only scalars, no variable-length payload,
                // so no SHA-1 is needed. On-disk order is center, half extents,
                // radius, height.
                printf("shape center=%.9g %.9g %.9g\n",
                       shape.center.x, shape.center.y, shape.center.z);
                printf("shape half_extents=%.9g %.9g %.9g\n",
                       shape.halfExtents.x, shape.halfExtents.y, shape.halfExtents.z);
                printf("shape radius=%.9g height=%.9g\n", shape.radius, shape.height);
            } else if (shape.type == CollisionShapeType::List) {
                printf("shape sub_shapes=%zu\n", shape.subShapeRefs.size());
                for (size_t i = 0; i < shape.subShapeRefs.size(); ++i) {
                    const uint32_t index = shape.subShapeRefs[i];
                    if (index == 0xFFFFFFFFu) {
                        printf("  sub_shape[%zu]=none\n", i);
                    } else {
                        const std::string type = parser.getBlockTypeName(index);
                        printf("  sub_shape[%zu]=%u(%s)\n", i, index,
                               type.empty() ? "?" : type.c_str());
                    }
                }
            } else if (shape.type == CollisionShapeType::MoppBvTree) {
                // bhkMoppBvTreeShape: one shape reference plus the MOPP byte code.
                // The code can be tens of KB, so only its length and a SHA-1 are
                // printed (a full hex dump would balloon the 104 expected dumps).
                if (shape.childShapeRef == 0xFFFFFFFFu) {
                    printf("shape child_shape=none");
                } else {
                    const std::string type = parser.getBlockTypeName(shape.childShapeRef);
                    printf("shape child_shape=%u(%s)", shape.childShapeRef,
                           type.empty() ? "?" : type.c_str());
                }
                printf(" mopp_len=%u mopp_sha1=%s\n", shape.moppDataSize,
                       sha1_hex(shape.moppData.data(), shape.moppData.size()).c_str());
            } else if (shape.type == CollisionShapeType::TriMesh) {
                print_strips_shape(parser, shape, "shape");
            } else if (shape.type == CollisionShapeType::Transform) {
                // #236: bhkTransformShape is a wrapper. The 4x4 transform has no
                // C field, so only the wrapped reference and radius are compared.
                if (shape.childShapeRef == 0xFFFFFFFFu) {
                    printf("shape child_shape=none");
                } else {
                    const std::string type = parser.getBlockTypeName(shape.childShapeRef);
                    printf("shape child_shape=%u(%s)", shape.childShapeRef,
                           type.empty() ? "?" : type.c_str());
                }
                printf(" radius=%.9g\n", shape.radius);
            } else if (shape.type == CollisionShapeType::MultiSphere) {
                // #236: the NiBound centers are exposed through `vertices`, the
                // largest bound radius through `radius`. Same print rule as the
                // convex hull: all points up to 32, then first/last 16 plus a
                // SHA-1 over the whole array.
                const size_t nv = shape.vertices.size();
                printf("shape radius=%.9g spheres=%zu\n", shape.radius, nv);
                const size_t LIMIT = 16;
                auto emit_spheres = [&](size_t begin, size_t end) {
                    for (size_t i = begin; i < end; ++i) {
                        const NIFVector3& v = shape.vertices[i];
                        printf("  sphere[%zu]=%.9g %.9g %.9g\n", i, v.x, v.y, v.z);
                    }
                };
                if (nv <= 2 * LIMIT) {
                    emit_spheres(0, nv);
                } else {
                    emit_spheres(0, LIMIT);
                    printf("  spheres_middle=%zu\n", nv - 2 * LIMIT);
                    emit_spheres(nv - LIMIT, nv);
                }
                printf("shape spheres_sha1=%s\n",
                       sha1_hex(shape.vertices.data(),
                                shape.vertices.size() * sizeof(NIFVector3)).c_str());
            } else if (shape.type == CollisionShapeType::ConvexHull) {
                // bhkConvexVerticesShape: vertices (3 values) and planes
                // (hkVector4: xyz=face normal, w=offset; 4 values). The two arrays
                // do not have to be the same length, so each count is printed.
                // Past 32 elements only the first/last 16 are printed, plus a
                // SHA-1 over the whole raw array so a shift in the middle still
                // shows up (#236).
                const size_t nv = shape.vertices.size();
                const size_t nn = shape.planes.size();
                printf("shape vertices=%zu planes=%zu\n", nv, nn);
                const size_t LIMIT = 16;
                auto emit_vertices = [&](size_t begin, size_t end) {
                    for (size_t i = begin; i < end; ++i) {
                        const NIFVector3& v = shape.vertices[i];
                        printf("  vertex[%zu]=%.9g %.9g %.9g\n", i, v.x, v.y, v.z);
                    }
                };
                auto emit_planes = [&](size_t begin, size_t end) {
                    for (size_t i = begin; i < end; ++i) {
                        const NIFVector4& n = shape.planes[i];
                        printf("  plane[%zu]=%.9g %.9g %.9g %.9g\n", i, n.x, n.y, n.z, n.w);
                    }
                };
                if (nv <= 2 * LIMIT) {
                    emit_vertices(0, nv);
                } else {
                    emit_vertices(0, LIMIT);
                    printf("  vertices_middle=%zu\n", nv - 2 * LIMIT);
                    emit_vertices(nv - LIMIT, nv);
                }
                printf("shape vertices_sha1=%s\n",
                       sha1_hex(shape.vertices.data(),
                                shape.vertices.size() * sizeof(NIFVector3)).c_str());
                if (nn <= 2 * LIMIT) {
                    emit_planes(0, nn);
                } else {
                    emit_planes(0, LIMIT);
                    printf("  planes_middle=%zu\n", nn - 2 * LIMIT);
                    emit_planes(nn - LIMIT, nn);
                }
                printf("shape planes_sha1=%s\n",
                       sha1_hex(shape.planes.data(),
                                shape.planes.size() * sizeof(NIFVector4)).c_str());
            }
        } else {
            printf("collision=none\n");
            printf("shape=none\n");
        }
    }

    // #236: bhkMeshShape (10.0.1.0 only) is always wrapped by a
    // bhkMoppBvTreeShape, so the collision object's shape never reaches it. Read
    // the file's first bhkShape-derived block directly and dump it when that
    // block is a mesh — the only shipped mesh block sits behind a Mopp whose
    // code size is garbage in the retail file, so the wrapped read stops early.
    {
        static const char* const kShapeTypes[] = {
            "bhkSphereShape", "bhkBoxShape", "bhkCapsuleShape",
            "bhkConvexVerticesShape", "bhkNiTriStripsShape",
            "bhkMoppBvTreeShape", "bhkListShape", "bhkMeshShape"};
        uint32_t first = 0xFFFFFFFFu;
        for (uint32_t i = 0; i < parser.getBlockCount() && first == 0xFFFFFFFFu; ++i) {
            const std::string t = parser.getBlockTypeName(i);
            for (const char* s : kShapeTypes) {
                if (t == s) {
                    first = i;
                    break;
                }
            }
        }
        if (first != 0xFFFFFFFFu &&
            parser.getBlockTypeName(first) == "bhkMeshShape") {
            CollisionShape mesh;
            if (parser.parseBhkShape(mesh)) {
                print_strips_shape(parser, mesh, "mesh_shape");
            } else {
                printf("mesh_shape=none\n");
            }
        }
    }

    // #236: bhkRigidBody / bhkRigidBodyT. One line per field, in the
    // RigidBodyInfo order the header exposes (which is the on-disk order).
    // Floats use %.9g: float32 round-trips at 9 significant digits, so a diff
    // here means the two readers store a different value or width, not rounding.
    {
        RigidBodyInfo body;
        if (parser.parseBhkRigidBody(body)) {
            printf("rigid_body mass=%.9g friction=%.9g restitution=%.9g\n",
                   body.mass, body.friction, body.restitution);
            printf("rigid_body linear_velocity=%.9g %.9g %.9g\n",
                   body.linearVelocity.x, body.linearVelocity.y, body.linearVelocity.z);
            printf("rigid_body angular_velocity=%.9g %.9g %.9g\n",
                   body.angularVelocity.x, body.angularVelocity.y, body.angularVelocity.z);
            printf("rigid_body rotation=%.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g %.9g\n",
                   body.transform.rotation.m[0][0], body.transform.rotation.m[0][1],
                   body.transform.rotation.m[0][2], body.transform.rotation.m[1][0],
                   body.transform.rotation.m[1][1], body.transform.rotation.m[1][2],
                   body.transform.rotation.m[2][0], body.transform.rotation.m[2][1],
                   body.transform.rotation.m[2][2]);
            printf("rigid_body translation=%.9g %.9g %.9g\n",
                   body.transform.translation.x, body.transform.translation.y,
                   body.transform.translation.z);
            printf("rigid_body scale=%.9g\n", body.transform.scale);
            printf("rigid_body collision_group=0x%08X collision_filter=0x%08X is_trigger=%d\n",
                   body.collisionGroup, body.collisionFilter, body.isTrigger ? 1 : 0);
            // #236: the five fields the reader used to skip. On-disk the
            // response byte comes before the transform and the dampings/limits
            // sit with mass/friction/restitution; the RigidBodyInfo order the
            // header exposes is kept here so both dumps print the same order.
            printf("rigid_body collision_response=0x%02X\n", body.collisionResponse);
            printf("rigid_body damping=%.9g %.9g\n",
                   body.linearDamping, body.angularDamping);
            printf("rigid_body max_velocity=%.9g %.9g\n",
                   body.maxLinearVelocity, body.maxAngularVelocity);
        } else {
            printf("rigid_body=none\n");
        }
    }

    const auto& nodes = parser.getNodes();
    printf("nodes=%zu\n", nodes.size());
    for (size_t i = 0; i < nodes.size(); ++i) {
        const auto& n = nodes[i];
        // #332: keep the original parser's visible names (block 0 and geometry
        // blocks) rather than the newly resolved NiNode names.
        const std::string dumpName = oracleDumpName(static_cast<uint32_t>(i));
        printf("node[%zu] name=%s type=%s typeIdx=%u parent=%d children=%zu hasGeom=%d\n", i,
               dumpName.c_str(), n->blockTypeName.c_str(), n->blockTypeIndex, n->parentIndex,
               n->childIndices.size(), n->hasGeometry ? 1 : 0);
        for (size_t c = 0; c < n->childIndices.size(); ++c) {
            printf("  child[%zu]=%d\n", c, n->childIndices[c]);
        }
        if (n->hasGeometry) {
            char tag[32];
            snprintf(tag, sizeof(tag), "geom[%zu]", i);
            dump_geometry(tag, n->geometry);
        }
    }

    const auto& roots = parser.getRootNodeIndices();
    printf("roots=%zu\n", roots.size());
    for (size_t r = 0; r < roots.size(); ++r) {
        printf("  root[%zu]=%d\n", r, roots[r]);
    }

    if (!nodes.empty()) {
        auto found = parser.getNodeByName(nodes[0]->name);
        printf("getNodeByName(first)=%d\n", found ? 1 : 0);
    }

    auto all = parser.extractAllGeometry();
    printf("extractAllGeometry=%zu\n", all.size());
    for (size_t i = 0; i < all.size(); ++i) {
        char tag[32];
        snprintf(tag, sizeof(tag), "allgeom[%zu]", i);
        dump_geometry(tag, all[i]);
    }

    printf("hasNiNode=%d hasNiTriShape=%d hasNiTriStrips=%d\n",
           parser.hasBlockType("NiNode") ? 1 : 0, parser.hasBlockType("NiTriShape") ? 1 : 0,
           parser.hasBlockType("NiTriStrips") ? 1 : 0);
    printf("blockTypeName(0)=%s\n", parser.getBlockTypeName(0).c_str());
    return 0;
}
