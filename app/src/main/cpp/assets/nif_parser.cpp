// NIF parsing is now delegated to the Rust `nif-ffi` C ABI (see
// oblivion-re-tools/crates/nif-ffi). This file is a thin C++ shim that keeps the
// original NIFParser public API: it drives the Rust handle and materialises the
// cached NIFHeader / NIFNode / NIFGeometry members that the inline getters hand
// out. The heavy block walking, geometry decoding and Havok/skin/animation
// readers live in Rust; on the C++ side they are either FFI-backed or inert.

#include "nif_parser.h"
#include "nif_ffi.h"

#include <android/log.h>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <fstream>

#undef LOG_TAG
#undef LOGD
#undef LOGW
#undef LOGE
#define LOG_TAG "NIFParser"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGW(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace {

// snprintf-style string retrieval: query the needed length (including the
// terminating NUL), then fill a buffer of exactly that size. Every FFI text
// accessor follows this convention, so each needs its own typed wrapper because
// the function signatures differ in their index arguments.

std::string copyHeaderText(void* handle, int field) {
    const int need = nif_header_text(handle, field, nullptr, 0);
    if (need <= 0) return std::string();
    std::vector<char> buf(static_cast<size_t>(need));
    if (nif_header_text(handle, field, buf.data(), buf.size()) < 0) return std::string();
    return std::string(buf.data());
}

std::string copyHeaderBlockTypeName(void* handle, uint32_t typeIndex) {
    const int need = nif_header_block_type_name(handle, typeIndex, nullptr, 0);
    if (need <= 0) return std::string();
    std::vector<char> buf(static_cast<size_t>(need));
    if (nif_header_block_type_name(handle, typeIndex, buf.data(), buf.size()) < 0) return std::string();
    return std::string(buf.data());
}

std::string copyNodeText(void* handle, uint32_t nodeIndex, int field) {
    const int need = nif_node_text(handle, nodeIndex, field, nullptr, 0);
    if (need <= 0) return std::string();
    std::vector<char> buf(static_cast<size_t>(need));
    if (nif_node_text(handle, nodeIndex, field, buf.data(), buf.size()) < 0) return std::string();
    return std::string(buf.data());
}

std::string copyGeometryText(void* handle, uint32_t geomIndex, int field) {
    const int need = nif_geometry_text(handle, geomIndex, field, nullptr, 0);
    if (need <= 0) return std::string();
    std::vector<char> buf(static_cast<size_t>(need));
    if (nif_geometry_text(handle, geomIndex, field, buf.data(), buf.size()) < 0) return std::string();
    return std::string(buf.data());
}

std::string copyCollisionText(void* handle, int field) {
    const int need = nif_collision_text(handle, field, nullptr, 0);
    if (need <= 0) return std::string();
    std::vector<char> buf(static_cast<size_t>(need));
    if (nif_collision_text(handle, field, buf.data(), buf.size()) < 0) return std::string();
    return std::string(buf.data());
}

// The FFI transform array is ordered rotation(9) + translation(3) + scale(1),
// matching the C++ NIFTransform layout the original reader produced.
NIFTransform makeTransform(const float t[13]) {
    NIFTransform xf;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            xf.rotation.m[i][j] = t[i * 3 + j];
        }
    }
    xf.translation = NIFVector3(t[9], t[10], t[11]);
    xf.scale = t[12];
    return xf;
}

NIFMatrix3x3 makeMatrix3x3(const float r[9]) {
    NIFMatrix3x3 m;
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            m.m[i][j] = r[i * 3 + j];
        }
    }
    return m;
}

CollisionShape convertShape(const nif_shape& s) {
    CollisionShape shape;
    shape.type = static_cast<CollisionShapeType>(s.type);
    shape.center = NIFVector3(s.center[0], s.center[1], s.center[2]);
    shape.halfExtents = NIFVector3(s.half_extents[0], s.half_extents[1], s.half_extents[2]);
    shape.radius = s.radius;
    shape.height = s.height;

    if (s.vertices && s.vertex_count) {
        shape.vertices.reserve(s.vertex_count);
        for (uint32_t i = 0; i < s.vertex_count; i++) {
            shape.vertices.push_back(NIFVector3(s.vertices[i * 3 + 0],
                                                s.vertices[i * 3 + 1],
                                                s.vertices[i * 3 + 2]));
        }
    }
    if (s.planes && s.plane_count) {
        shape.planes.reserve(s.plane_count);
        for (uint32_t i = 0; i < s.plane_count; i++) {
            shape.planes.push_back(NIFVector4(s.planes[i * 4 + 0],
                                              s.planes[i * 4 + 1],
                                              s.planes[i * 4 + 2],
                                              s.planes[i * 4 + 3]));
        }
    }
    if (s.triangles && s.triangle_count) {
        shape.triangles.reserve(s.triangle_count);
        for (uint32_t i = 0; i < s.triangle_count; i++) {
            NIFTriangle tri;
            tri.v0 = s.triangles[i * 3 + 0];
            tri.v1 = s.triangles[i * 3 + 1];
            tri.v2 = s.triangles[i * 3 + 2];
            shape.triangles.push_back(tri);
        }
    }
    if (s.mopp_data && s.mopp_data_size) {
        shape.moppData.assign(s.mopp_data, s.mopp_data + s.mopp_data_size);
    }
    shape.moppDataSize = s.mopp_data_size;
    shape.childShapeRef = s.child_shape_ref;
    if (s.strips_data_refs && s.strips_ref_count) {
        shape.stripsDataRefs.assign(s.strips_data_refs, s.strips_data_refs + s.strips_ref_count);
    }
    if (s.sub_shape_refs && s.sub_shape_count) {
        shape.subShapeRefs.assign(s.sub_shape_refs, s.sub_shape_refs + s.sub_shape_count);
    }
    return shape;
}

RigidBodyInfo convertBody(const nif_rigid_body& b) {
    RigidBodyInfo info;
    info.mass = b.mass;
    info.friction = b.friction;
    info.restitution = b.restitution;
    info.linearVelocity = NIFVector3(b.linear_velocity[0], b.linear_velocity[1], b.linear_velocity[2]);
    info.angularVelocity = NIFVector3(b.angular_velocity[0], b.angular_velocity[1], b.angular_velocity[2]);
    info.transform = makeTransform(b.transform);
    info.collisionGroup = b.collision_group;
    info.collisionFilter = b.collision_filter;
    info.isTrigger = b.is_trigger != 0;
    info.collisionResponse = b.collision_response;
    info.linearDamping = b.linear_damping;
    info.angularDamping = b.angular_damping;
    info.maxLinearVelocity = b.max_linear_velocity;
    info.maxAngularVelocity = b.max_angular_velocity;
    return info;
}

NIFControllerSequence convertSequence(const nif_controller_sequence& src) {
    NIFControllerSequence seq;
    seq.name = src.name ? src.name : "";
    seq.targetName = src.target_name ? src.target_name : "";
    seq.controllerManagerIndex = src.controller_manager_index;
    seq.duration = src.duration;
    seq.frequency = src.frequency;
    seq.phase = src.phase;
    seq.startTime = src.start_time;
    seq.stopTime = src.stop_time;
    seq.loop = src.is_loop != 0;

    if (src.controlled_blocks && src.controlled_block_count) {
        seq.controlledBlocks.reserve(src.controlled_block_count);
        for (uint32_t i = 0; i < src.controlled_block_count; i++) {
            const nif_controlled_block& cb = src.controlled_blocks[i];
            NIFKeyframeController kfc;
            kfc.interpolatorIndex = cb.interpolator_index;
            kfc.controllerIndex = cb.controller_index;
            kfc.priority = cb.priority;
            kfc.stringPaletteIndex = cb.string_palette_index;
            kfc.nodeNameOffset = cb.node_name_offset;
            kfc.propertyTypeOffset = cb.property_type_offset;
            kfc.controllerTypeOffset = cb.controller_type_offset;
            kfc.controllerIdOffset = cb.controller_id_offset;
            kfc.interpolatorIdOffset = cb.interpolator_id_offset;
            kfc.keyframeDataIndex = cb.keyframe_data_index;
            kfc.resolvedBoneIndex = cb.resolved_bone_index;
            seq.controlledBlocks.push_back(kfc);
        }
    }
    if (src.text_keys && src.text_key_count) {
        seq.textKeys.reserve(src.text_key_count);
        for (uint32_t i = 0; i < src.text_key_count; i++) {
            const nif_text_key& tk = src.text_keys[i];
            NIFTextKey key;
            key.time = tk.time;
            key.value = tk.value ? tk.value : "";
            seq.textKeys.push_back(key);
        }
    }
    return seq;
}

// Resolve one ControlledBlock's Node Name offset through the sequence's
// NiStringPalette. 0xFFFF and unresolvable offsets yield an empty string.
std::string copyPaletteName(void* handle, uint32_t paletteIndex, uint32_t offset) {
    if (!handle || offset == 0xFFFF) return {};
    const int need = nif_string_palette_name(handle, paletteIndex, offset, nullptr, 0);
    if (need <= 1) return {};
    std::vector<char> buf(static_cast<size_t>(need));
    if (nif_string_palette_name(handle, paletteIndex, offset, buf.data(), buf.size()) < 0) {
        return {};
    }
    return std::string(buf.data());
}

void resolveSequenceTargetNames(void* handle, NIFControllerSequence& seq) {
    for (auto& cb : seq.controlledBlocks) {
        cb.targetName = copyPaletteName(handle, cb.stringPaletteIndex, cb.nodeNameOffset);
    }
}

bool isInvalidComponent(float value) {
    return !std::isfinite(value) || std::fabs(value) > 1e30f;
}

// NiQuatTransform fields that are not authored carry the -FLT_MAX sentinel
// in the 20.x streams (100/102 horse idle interpolators store it in Scale).
// Fall back to the nif.xml defaults: translation 0, rotation identity, scale 1.
NIFVector3 staticTranslation(const float value[3]) {
    for (int i = 0; i < 3; ++i) {
        if (isInvalidComponent(value[i])) return NIFVector3(0.0f, 0.0f, 0.0f);
    }
    return NIFVector3(value[0], value[1], value[2]);
}

NIFVector4 staticRotation(const float value[4]) {
    for (int i = 0; i < 4; ++i) {
        if (isInvalidComponent(value[i])) return NIFVector4(0.0f, 0.0f, 0.0f, 1.0f);
    }
    return NIFVector4(value[0], value[1], value[2], value[3]);
}

float staticScale(float value) {
    return isInvalidComponent(value) ? 1.0f : value;
}

// Convert a Rust keyframe-data record into the flat NIFAnimationClip shape:
// rotation keys first, then translation / scale keys merged on a 0.001 time
// match (the same rule KeyframeData::to_clip uses).
void keyframeDataToClip(const nif_keyframe_data& rec, NIFAnimationClip& clip) {
    clip = NIFAnimationClip();
    constexpr float kTimeEps = 0.001f;

    // Translation, rotation and scale are independent key groups with
    // different key counts (e.g. NonAccum in idle.kf has 124 rotation keys
    // and 181 translation keys). Unify them on one timeline: at each key time
    // of any channel, use that channel's value or interpolate it between its
    // surrounding keys. Missing channels keep the neutral default.
    std::vector<float> times;
    times.reserve(rec.rotation_key_count + rec.translations.key_count +
                  rec.scales.key_count);
    for (uint32_t i = 0; i < rec.rotation_key_count; ++i) {
        times.push_back(rec.rotation_keys[i].time);
    }
    if (rec.translations.keys) {
        for (uint32_t i = 0; i < rec.translations.key_count; ++i) {
            times.push_back(rec.translations.keys[i].time);
        }
    }
    if (rec.scales.keys) {
        for (uint32_t i = 0; i < rec.scales.key_count; ++i) {
            times.push_back(rec.scales.keys[i].time);
        }
    }
    if (times.empty()) return;
    std::sort(times.begin(), times.end());
    std::vector<float> uniqueTimes;
    uniqueTimes.reserve(times.size());
    for (float t : times) {
        if (uniqueTimes.empty() || t - uniqueTimes.back() > kTimeEps) {
            uniqueTimes.push_back(t);
        }
    }

    auto sampleRotation = [&](float t) -> NIFVector4 {
        if (rec.rotation_key_count == 0) return NIFVector4(0, 0, 0, 1);
        auto keyQuat = [&](uint32_t i) {
            const auto& v = rec.rotation_keys[i].value;
            return glm::quat(v[0], v[1], v[2], v[3]);
        };
        if (t <= rec.rotation_keys[0].time) return NIFVector4(
            rec.rotation_keys[0].value[0], rec.rotation_keys[0].value[1],
            rec.rotation_keys[0].value[2], rec.rotation_keys[0].value[3]);
        const uint32_t last = rec.rotation_key_count - 1;
        if (t >= rec.rotation_keys[last].time) return NIFVector4(
            rec.rotation_keys[last].value[0], rec.rotation_keys[last].value[1],
            rec.rotation_keys[last].value[2], rec.rotation_keys[last].value[3]);
        uint32_t lo = 0;
        while (lo + 1 < rec.rotation_key_count &&
               rec.rotation_keys[lo + 1].time <= t) {
            ++lo;
        }
        const uint32_t hi = std::min(lo + 1, last);
        const float t0 = rec.rotation_keys[lo].time;
        const float t1 = rec.rotation_keys[hi].time;
        if (std::fabs(t - t0) <= kTimeEps || t1 <= t0) {
            const auto& v = rec.rotation_keys[lo].value;
            return NIFVector4(v[0], v[1], v[2], v[3]);
        }
        const float w = (t - t0) / (t1 - t0);
        const glm::quat q = glm::slerp(keyQuat(lo), keyQuat(hi), w);
        return NIFVector4(q.x, q.y, q.z, q.w);
    };
    auto sampleTranslation = [&](float t) -> NIFVector3 {
        if (!rec.translations.keys || rec.translations.key_count == 0) {
            return NIFVector3(0, 0, 0);
        }
        const nif_vector3_key* keys = rec.translations.keys;
        const uint32_t count = rec.translations.key_count;
        if (t <= keys[0].time) {
            return NIFVector3(keys[0].value[0], keys[0].value[1], keys[0].value[2]);
        }
        const uint32_t last = count - 1;
        if (t >= keys[last].time) {
            return NIFVector3(keys[last].value[0], keys[last].value[1], keys[last].value[2]);
        }
        uint32_t lo = 0;
        while (lo + 1 < count && keys[lo + 1].time <= t) ++lo;
        const uint32_t hi = std::min(lo + 1, last);
        const float t0 = keys[lo].time;
        const float t1 = keys[hi].time;
        if (std::fabs(t - t0) <= kTimeEps || t1 <= t0) {
            return NIFVector3(keys[lo].value[0], keys[lo].value[1], keys[lo].value[2]);
        }
        const float w = (t - t0) / (t1 - t0);
        return NIFVector3(
            keys[lo].value[0] + (keys[hi].value[0] - keys[lo].value[0]) * w,
            keys[lo].value[1] + (keys[hi].value[1] - keys[lo].value[1]) * w,
            keys[lo].value[2] + (keys[hi].value[2] - keys[lo].value[2]) * w);
    };
    auto sampleScale = [&](float t) -> float {
        if (!rec.scales.keys || rec.scales.key_count == 0) return 1.0f;
        const nif_float_key* keys = rec.scales.keys;
        const uint32_t count = rec.scales.key_count;
        if (t <= keys[0].time) return keys[0].value;
        const uint32_t last = count - 1;
        if (t >= keys[last].time) return keys[last].value;
        uint32_t lo = 0;
        while (lo + 1 < count && keys[lo + 1].time <= t) ++lo;
        const uint32_t hi = std::min(lo + 1, last);
        const float t0 = keys[lo].time;
        const float t1 = keys[hi].time;
        if (std::fabs(t - t0) <= kTimeEps || t1 <= t0) return keys[lo].value;
        const float w = (t - t0) / (t1 - t0);
        return keys[lo].value + (keys[hi].value - keys[lo].value) * w;
    };

    clip.keyframes.reserve(uniqueTimes.size());
    for (float t : uniqueTimes) {
        NIFKeyframe kf;
        kf.time = t;
        kf.rotation = sampleRotation(t);
        kf.translation = sampleTranslation(t);
        kf.scale = sampleScale(t);
        clip.keyframes.push_back(kf);
    }
    if (!clip.keyframes.empty()) {
        clip.duration = clip.keyframes.back().time;
    }
}

}  // namespace

NIFParser::NIFParser() : m_handle(nif_create()) {}

NIFParser::~NIFParser() {
    if (m_handle) {
        nif_destroy(m_handle);
        m_handle = nullptr;
    }
}

bool NIFParser::parseFile(const std::string& filepath) {
    LOGD("=== Starting NIF parse: %s ===", filepath.c_str());

    std::ifstream in(filepath, std::ios::binary | std::ios::ate);
    if (!in.is_open()) {
        LOGE("Failed to open NIF file: %s", filepath.c_str());
        return false;
    }

    const std::streamoff fileSize = in.tellg();
    if (fileSize <= 0) {
        LOGE("Empty or unreadable NIF file: %s", filepath.c_str());
        in.close();
        return false;
    }

    std::vector<uint8_t> data(static_cast<size_t>(fileSize));
    in.seekg(0, std::ios::beg);
    in.read(reinterpret_cast<char*>(data.data()), fileSize);
    const bool shortRead = (in.gcount() != fileSize);
    in.close();
    if (shortRead) {
        LOGE("Short read on NIF file: %s", filepath.c_str());
        return false;
    }

    return parseFromData(data);
}

uint32_t NIFParser::bsxFlagsCount() const {
    uint32_t count = 0;
    if (!m_handle) return 0;
    if (nif_bsxflags_count(m_handle, &count) < 0) return 0;
    return count;
}

bool NIFParser::bsxFlagValue(uint32_t index, uint32_t& outValue) const {
    if (!m_handle) return false;
    return nif_bsxflags_value(m_handle, index, &outValue) >= 0;
}

bool NIFParser::parseFromData(const std::vector<uint8_t>& data) {
    LOGD("=== Starting NIF parse from buffer (%zu bytes) ===", data.size());

    // Reset the cached view; the Rust handle replaces its own state on parse.
    nodes.clear();
    rootNodeIndices.clear();
    fileBuffer = data;
    cursor = 0;
    header = NIFHeader();

    if (!m_handle) {
        LOGE("NIF handle is null");
        return false;
    }
    if (fileBuffer.empty()) {
        LOGE("Empty NIF buffer");
        fileBuffer.clear();
        return false;
    }

    const int rc = nif_parse_memory(m_handle, fileBuffer.data(), fileBuffer.size());

    // A parse that stopped early still leaves a partial result to inspect, so
    // rebuild the cache whether or not the parse succeeded.
    const bool synced = syncCache();
    if (rc != NIF_OK) {
        LOGE("Rust NIF parse failed: %d (%s)", rc, nif_last_error(m_handle));
    }
    return rc == NIF_OK && synced;
}

bool NIFParser::syncCache() {
    if (!m_handle) {
        return false;
    }

    header = NIFHeader();
    nodes.clear();
    rootNodeIndices.clear();

    // Magic line and other header strings.
    const std::string magic = copyHeaderText(m_handle, NIF_HEADER_FIELD_MAGIC);
    std::memset(header.magic, 0, sizeof(header.magic));
    if (!magic.empty()) {
        std::strncpy(header.magic, magic.c_str(), sizeof(header.magic) - 1);
    }
    header.creator = copyHeaderText(m_handle, NIF_HEADER_FIELD_CREATOR);
    header.processScript = copyHeaderText(m_handle, NIF_HEADER_FIELD_PROCESS_SCRIPT);
    header.exportScript = copyHeaderText(m_handle, NIF_HEADER_FIELD_EXPORT_SCRIPT);

    nif_header_info hi;
    std::memset(&hi, 0, sizeof(hi));
    if (nif_get_header_info(m_handle, &hi) != NIF_OK) {
        LOGW("nif_get_header_info failed: %s", nif_last_error(m_handle));
        return false;
    }

    header.version = hi.version;
    header.endian = hi.endian;
    header.hasEndianByte = hi.has_endian_byte != 0;
    header.legacyNetImmerse = hi.legacy_net_immerse != 0;
    header.hasBlockTypeTable = hi.has_block_type_table != 0;
    header.userVersion = hi.user_version;
    header.numObjects = hi.num_objects;
    header.unknownField = hi.unknown_field;
    header.numGroups = hi.num_groups;
    header.blockDataOffset = static_cast<size_t>(hi.block_data_offset);

    header.blockTypeNames.clear();
    header.blockTypeNames.reserve(hi.block_type_count);
    for (uint32_t i = 0; i < hi.block_type_count; i++) {
        header.blockTypeNames.push_back(copyHeaderBlockTypeName(m_handle, i));
    }

    header.blockTypeIndices.clear();
    if (hi.block_type_indices && hi.num_objects) {
        header.blockTypeIndices.assign(hi.block_type_indices,
                                       hi.block_type_indices + hi.num_objects);
    }

    // Object array -> NIFNode table. The parent index crosses as the parser
    // leaves it (-1 for every node) and child lists stay empty, matching the
    // original reader which never wired the scene graph.
    const uint32_t blockCount = nif_block_count(m_handle);
    nodes.reserve(blockCount);
    for (uint32_t i = 0; i < blockCount; i++) {
        nif_node_info ni;
        std::memset(&ni, 0, sizeof(ni));
        if (nif_get_node_info(m_handle, i, &ni) != NIF_OK) {
            continue;
        }
        auto node = std::make_shared<NIFNode>();
        node->nodeIndex = ni.node_index;
        node->parentIndex = ni.parent_index;
        node->blockTypeIndex = static_cast<uint16_t>(ni.block_type_index);
        node->hasGeometry = ni.has_geometry != 0;
        node->name = copyNodeText(m_handle, i, NIF_NODE_FIELD_NAME);
        node->blockTypeName = copyNodeText(m_handle, i, NIF_NODE_FIELD_BLOCK_TYPE_NAME);
        nodes.push_back(std::move(node));
    }

    const uint32_t rootCount = nif_root_node_count(m_handle);
    rootNodeIndices.reserve(rootCount);
    for (uint32_t i = 0; i < rootCount; i++) {
        uint32_t idx = 0;
        if (nif_root_node_at(m_handle, i, &idx) == NIF_OK) {
            rootNodeIndices.push_back(static_cast<int32_t>(idx));
        }
    }

    // Decoded meshes: attach each geometry to its owning block node.
    uint32_t geomCount = 0;
    if (nif_geometry_count(m_handle, &geomCount) == NIF_OK && geomCount > 0) {
        std::vector<nif_geometry_info> geoms(geomCount);
        const int total = nif_get_geometries(m_handle, geoms.data(), geomCount);
        if (total > 0) {
            for (uint32_t g = 0; g < geomCount; g++) {
                uint32_t blockIdx = 0;
                if (nif_geometry_block_index(m_handle, g, &blockIdx) != NIF_OK) continue;
                if (blockIdx >= nodes.size() || !nodes[blockIdx]) continue;

                const nif_geometry_info& gi = geoms[g];
                NIFGeometry geom;
                geom.name = copyGeometryText(m_handle, g, NIF_GEOM_FIELD_NAME);
                geom.diffuseTexture = copyGeometryText(m_handle, g, NIF_GEOM_FIELD_DIFFUSE_TEXTURE);
                geom.normalTexture = copyGeometryText(m_handle, g, NIF_GEOM_FIELD_NORMAL_TEXTURE);
                geom.transform = makeTransform(gi.transform);
                geom.materialPropertyIndex = gi.material_property_index;
                geom.texturingPropertyIndex = gi.texturing_property_index;

                if (gi.vertices) {
                    geom.vertices.reserve(gi.vertex_count);
                    for (uint32_t i = 0; i < gi.vertex_count; i++) {
                        geom.vertices.push_back(NIFVector3(gi.vertices[i * 3 + 0],
                                                           gi.vertices[i * 3 + 1],
                                                           gi.vertices[i * 3 + 2]));
                    }
                }
                if (gi.normals) {
                    geom.normals.reserve(gi.normal_count);
                    for (uint32_t i = 0; i < gi.normal_count; i++) {
                        geom.normals.push_back(NIFVector3(gi.normals[i * 3 + 0],
                                                          gi.normals[i * 3 + 1],
                                                          gi.normals[i * 3 + 2]));
                    }
                }
                if (gi.colors) {
                    geom.colors.reserve(gi.color_count);
                    for (uint32_t i = 0; i < gi.color_count; i++) {
                        geom.colors.push_back(NIFVector4(gi.colors[i * 4 + 0],
                                                         gi.colors[i * 4 + 1],
                                                         gi.colors[i * 4 + 2],
                                                         gi.colors[i * 4 + 3]));
                    }
                }
                if (gi.tex_coords) {
                    geom.texCoords.reserve(gi.texcoord_count);
                    for (uint32_t i = 0; i < gi.texcoord_count; i++) {
                        geom.texCoords.push_back(glm::vec2(gi.tex_coords[i * 2 + 0],
                                                           gi.tex_coords[i * 2 + 1]));
                    }
                }
                if (gi.triangles) {
                    geom.triangles.reserve(gi.triangle_count);
                    for (uint32_t i = 0; i < gi.triangle_count; i++) {
                        NIFTriangle tri;
                        tri.v0 = gi.triangles[i * 3 + 0];
                        tri.v1 = gi.triangles[i * 3 + 1];
                        tri.v2 = gi.triangles[i * 3 + 2];
                        geom.triangles.push_back(tri);
                    }
                }

                nodes[blockIdx]->geometry = std::move(geom);
                nodes[blockIdx]->hasGeometry = true;
            }
        }
    }

    LOGD("NIF cache synced: version=0x%08X, userVersion=%u, numBlocks=%u, blockTypes=%zu",
         header.version, header.userVersion, header.numObjects, header.blockTypeNames.size());
    return true;
}

std::shared_ptr<NIFNode> NIFParser::getNodeByName(const std::string& name) const {
    for (const auto& node : nodes) {
        if (node && node->name == name) {
            return node;
        }
    }
    return nullptr;
}

std::vector<NIFGeometry> NIFParser::extractAllGeometry() const {
    std::vector<NIFGeometry> geometries;
    for (const auto& node : nodes) {
        if (node && node->hasGeometry) {
            geometries.push_back(node->geometry);
        }
    }
    return geometries;
}

std::string NIFParser::getBlockTypeName(uint32_t index) const {
    if (index >= header.blockTypeIndices.size()) {
        return std::string();
    }
    const uint16_t typeIndex = header.blockTypeIndices[index];
    if (typeIndex >= header.blockTypeNames.size()) {
        return std::string();
    }
    return header.blockTypeNames[typeIndex];
}

bool NIFParser::hasBlockType(const std::string& typeName) const {
    for (uint32_t i = 0; i < header.blockTypeIndices.size(); i++) {
        if (getBlockTypeName(i) == typeName) {
            return true;
        }
    }
    return false;
}

// ============================================================
// Skinning
// ============================================================

namespace {

void fillSkinInstance(const nif_skin_instance& rec, NIFSkinInstance& skin) {
    skin.skinDataIndex = rec.skin_data_index;
    skin.skinPartitionIndex = rec.skin_partition_index;
    skin.skeletonRootIndex = rec.skeleton_root_index;
    skin.boneNodeIndices.clear();
    if (rec.bone_node_indices && rec.bone_count) {
        skin.boneNodeIndices.assign(rec.bone_node_indices,
                                    rec.bone_node_indices + rec.bone_count);
    }
}

void fillSkinData(const nif_skin_data& rec, NIFSkinData& skinData) {
    skinData.rootRotation = makeMatrix3x3(rec.root_rotation);
    skinData.rootTranslation = NIFVector3(rec.root_translation[0], rec.root_translation[1],
                                          rec.root_translation[2]);
    skinData.rootScale = rec.root_scale;
    skinData.numBones = rec.num_bones;

    skinData.boneData.clear();
    if (rec.bone_data && rec.num_bones) {
        skinData.boneData.reserve(rec.num_bones);
        for (uint32_t i = 0; i < rec.num_bones; i++) {
            const nif_bone_data& bd = rec.bone_data[i];
            NIFBoneData bone;
            bone.skinTransform = makeTransform(bd.skin_transform);
            if (bd.vertex_weights && bd.vertex_weight_count) {
                bone.vertexWeights.reserve(bd.vertex_weight_count);
                for (uint32_t j = 0; j < bd.vertex_weight_count; j++) {
                    NIFVertexWeight vw;
                    vw.vertexIndex = bd.vertex_weights[j].vertex_index;
                    vw.weight = bd.vertex_weights[j].weight;
                    bone.vertexWeights.push_back(vw);
                }
            }
            skinData.boneData.push_back(std::move(bone));
        }
    }
}

void fillSkinPartition(const nif_skin_partition& rec, NIFSkinPartition& partition) {
    partition.maxBonesPerPartition = rec.max_bones_per_partition;
    partition.maxBonesPerVertex = rec.max_bones_per_vertex;
    partition.partitions.clear();
    if (rec.partitions && rec.partition_count) {
        partition.partitions.reserve(rec.partition_count);
        for (uint32_t i = 0; i < rec.partition_count; i++) {
            const nif_partition& p = rec.partitions[i];
            NIFSkinPartition::Partition part;
            part.numVertices = p.num_vertices;
            part.numTriangles = p.num_triangles;
            if (p.bone_palette && p.bone_count) {
                part.bonePalette.bones.assign(p.bone_palette, p.bone_palette + p.bone_count);
            }
            if (p.packed_weights && p.packed_weight_count) {
                part.packedWeights.reserve(p.packed_weight_count);
                for (uint32_t j = 0; j < p.packed_weight_count; j++) {
                    GPUVertexWeight gw;
                    for (int k = 0; k < 4; k++) {
                        gw.boneIndices[k] = p.packed_weights[j].bone_indices[k];
                        gw.weights[k] = p.packed_weights[j].weights[k];
                    }
                    part.packedWeights.push_back(gw);
                }
            }
            if (p.indices && p.index_count) {
                part.indices.assign(p.indices, p.indices + p.index_count);
                // Triangles are three consecutive indices each.
                for (uint32_t t = 0; t + 2 < p.index_count; t += 3) {
                    NIFTriangle tri;
                    tri.v0 = p.indices[t + 0];
                    tri.v1 = p.indices[t + 1];
                    tri.v2 = p.indices[t + 2];
                    part.triangles.push_back(tri);
                }
            }
            partition.partitions.push_back(std::move(part));
        }
    }
}

}  // namespace

bool NIFParser::parseNiSkinInstance(NIFSkinInstance& skin) {
    nif_skin_instance rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_skin_instance(m_handle, &rec) != NIF_OK) {
        return false;
    }
    fillSkinInstance(rec, skin);
    return true;
}

bool NIFParser::parseNiSkinInstanceAt(uint32_t blockIndex, NIFSkinInstance& skin) {
    nif_skin_instance rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_skin_instance_at(m_handle, blockIndex, &rec) != NIF_OK) {
        return false;
    }
    fillSkinInstance(rec, skin);
    return true;
}

bool NIFParser::geometrySkinInstanceIndex(uint32_t geometryIndex,
                                          uint32_t& skinInstanceIndex) const {
    if (nif_geometry_skin_instance_index(m_handle, geometryIndex, &skinInstanceIndex) !=
        NIF_OK) {
        return false;
    }
    return skinInstanceIndex != 0xFFFFFFFFu;
}

bool NIFParser::parseNiSkinData(NIFSkinData& skinData) {
    nif_skin_data rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_skin_data(m_handle, &rec) != NIF_OK) {
        return false;
    }
    fillSkinData(rec, skinData);
    return true;
}

bool NIFParser::parseNiSkinDataAt(uint32_t blockIndex, NIFSkinData& skinData) {
    nif_skin_data rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_skin_data_at(m_handle, blockIndex, &rec) != NIF_OK) {
        return false;
    }
    fillSkinData(rec, skinData);
    return true;
}

bool NIFParser::parseNiSkinPartition(NIFSkinPartition& partition) {
    nif_skin_partition rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_skin_partition(m_handle, &rec) != NIF_OK) {
        return false;
    }
    fillSkinPartition(rec, partition);
    return true;
}

bool NIFParser::parseNiSkinPartitionAt(uint32_t blockIndex, NIFSkinPartition& partition) {
    nif_skin_partition rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_skin_partition_at(m_handle, blockIndex, &rec) != NIF_OK) {
        return false;
    }
    fillSkinPartition(rec, partition);
    return true;
}

// ============================================================
// Animation
// ============================================================

bool NIFParser::parseNiControllerManager(NIFControllerManager& manager) {
    nif_controller_manager rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_controller_manager(m_handle, &rec) != NIF_OK) {
        return false;
    }
    manager.controllerSequenceCount = rec.controller_sequence_count;
    manager.objectPaletteIndex = rec.object_palette_index;
    manager.lastTime = rec.last_time;

    manager.sequences.clear();
    if (rec.sequences && rec.sequence_count) {
        manager.sequences.reserve(rec.sequence_count);
        for (uint32_t i = 0; i < rec.sequence_count; i++) {
            NIFControllerSequence seq = convertSequence(rec.sequences[i]);
            resolveSequenceTargetNames(m_handle, seq);
            manager.sequences.push_back(std::move(seq));
        }
    }
    return true;
}

bool NIFParser::parseNiControllerSequence(NIFControllerSequence& sequence) {
    nif_controller_sequence rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_controller_sequence(m_handle, &rec) != NIF_OK) {
        return false;
    }
    sequence = convertSequence(rec);
    resolveSequenceTargetNames(m_handle, sequence);
    return true;
}

// The keyframe / transform controller readers have no Rust counterpart yet; the
// original also left them unresolved without a walker. Keep them inert so the
// public API still links and reports "nothing found".
bool NIFParser::parseNiKeyframeController(NIFKeyframeController& /*controller*/) {
    return false;
}

bool NIFParser::parseNiKeyframeData(NIFAnimationClip& clip) {
    if (!m_handle) return false;
    nif_keyframe_data rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_keyframe_data(m_handle, &rec) != NIF_OK) return false;
    keyframeDataToClip(rec, clip);
    return true;
}

bool NIFParser::parseNiKeyframeDataAt(uint32_t blockIndex, NIFAnimationClip& clip) {
    if (!m_handle) return false;
    nif_keyframe_data rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_keyframe_data_at(m_handle, blockIndex, &rec) != NIF_OK) return false;
    keyframeDataToClip(rec, clip);
    return true;
}

bool NIFParser::parseKFData(const std::vector<uint8_t>& data,
                            std::vector<NIFControllerSequence>& outSequences) {
    outSequences.clear();
    if (!parseFromData(data)) return false;

    NIFControllerSequence seq;
    if (!parseNiControllerSequence(seq)) return false;

    // S2: resolve the stored text key strings separately; seq.textKeys keeps
    // the original reader's placeholder values.
    nif_text_key_list realKeys;
    std::memset(&realKeys, 0, sizeof(realKeys));
    if (m_handle &&
        nif_parse_controller_sequence_real_text_keys(m_handle, &realKeys) == NIF_OK &&
        realKeys.keys && realKeys.count) {
        seq.realTextKeys.reserve(realKeys.count);
        for (uint32_t i = 0; i < realKeys.count; ++i) {
            NIFTextKey key;
            key.time = realKeys.keys[i].time;
            key.value = realKeys.keys[i].value ? realKeys.keys[i].value : "";
            seq.realTextKeys.push_back(key);
        }
    }

    for (auto& cb : seq.controlledBlocks) {
        if (cb.interpolatorIndex == 0xFFFFFFFF || !m_handle) continue;
        nif_interpolator interp;
        std::memset(&interp, 0, sizeof(interp));
        if (nif_parse_interpolator(m_handle, cb.interpolatorIndex, &interp) != NIF_OK) {
            continue;
        }
        if (interp.kind == NIF_INTERPOLATOR_KIND_TRANSFORM) {
            if (interp.data_index != 0xFFFFFFFF) {
                NIFAnimationClip clip;
                if (parseNiKeyframeDataAt(interp.data_index, clip) &&
                    !clip.keyframes.empty()) {
                    clip.frequency = seq.frequency;
                    cb.clip = std::move(clip);
                }
            } else {
                NIFAnimationClip clip;
                clip.frequency = seq.frequency;
                NIFKeyframe kf;
                kf.time = 0.0f;
                kf.translation = staticTranslation(interp.translation);
                kf.rotation = staticRotation(interp.rotation);
                kf.scale = staticScale(interp.scale);
                clip.keyframes.push_back(kf);
                clip.duration = 0.0f;
                cb.clip = std::move(clip);
            }
        } else if (interp.kind == NIF_INTERPOLATOR_KIND_BSPLINE_COMP_TRANSFORM) {
            // Compact B-spline transform: sample the curve into keys so the
            // existing AnimationPlayer linear/slerp sampler replays it. The
            // curve convention follows external NIF tools (data validation:
            // decoded quaternions have unit norm); the original binary body
            // is still v1019 §5 out-of-corpus.
            const int sampleCount = nif_sample_bspline_comp_transform_keys(
                m_handle, cb.interpolatorIndex, nullptr, 0);
            if (sampleCount > 0) {
                std::vector<nif_bspline_comp_sample> samples(
                    static_cast<size_t>(sampleCount));
                const int filled = nif_sample_bspline_comp_transform_keys(
                    m_handle, cb.interpolatorIndex, samples.data(),
                    samples.size());
                if (filled == sampleCount) {
                    NIFAnimationClip clip;
                    clip.frequency = seq.frequency;
                    clip.keyframes.reserve(samples.size());
                    for (const nif_bspline_comp_sample& sample : samples) {
                        NIFKeyframe kf;
                        kf.time = sample.time;
                        kf.translation = NIFVector3(sample.translation[0],
                                                    sample.translation[1],
                                                    sample.translation[2]);
                        kf.rotation = NIFVector4(sample.rotation[0],
                                                 sample.rotation[1],
                                                 sample.rotation[2],
                                                 sample.rotation[3]);
                        kf.scale = sample.scale;
                        kf.validMask = static_cast<uint8_t>(sample.valid_mask);
                        clip.keyframes.push_back(kf);
                    }
                    clip.duration = clip.keyframes.back().time;
                    cb.clip = std::move(clip);
                }
            }
        }
        // U1: NiFloatInterpolator morph targets are still not applied.
    }

    outSequences.push_back(std::move(seq));
    LOGD("KF parsed: seq=%s blocks=%zu stop=%.6f loop=%d",
         outSequences.back().name.c_str(), outSequences.back().controlledBlocks.size(),
         outSequences.back().stopTime, outSequences.back().loop ? 1 : 0);
    return true;
}

bool NIFParser::parseNiTextKeyExtraData(std::vector<NIFTextKey>& /*textKeys*/) {
    return false;
}

bool NIFParser::parseNiTransformController(NIFTransformController& /*controller*/) {
    return false;
}

bool NIFParser::resolveControllerReferences(
    NIFControllerManager& /*manager*/,
    const std::vector<NIFKeyframeData>& /*keyframeDataArray*/) {
    return false;
}

// ============================================================
// Physics (Havok)
// ============================================================

bool NIFParser::parseBhkCollisionObject(CollisionObject& obj) {
    nif_collision_object rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_collision(m_handle, &rec) != NIF_OK) {
        return false;
    }
    obj.nodeIndex = rec.node_index;
    obj.rigidBodyIndex = rec.rigid_body_index;
    obj.bodyInfo = convertBody(rec.body);
    obj.shape = convertShape(rec.shape);
    obj.targetName = copyCollisionText(m_handle, NIF_COLL_FIELD_TARGET_NAME);
    return true;
}

bool NIFParser::parseBhkRigidBody(RigidBodyInfo& info) {
    nif_rigid_body rec;
    std::memset(&rec, 0, sizeof(rec));
    const int rc = nif_parse_rigid_body(m_handle, &rec);
    if (rc != NIF_OK && rc != NIF_ERROR_INCOMPLETE) {
        return false;
    }
    info = convertBody(rec);
    // INCOMPLETE reproduces the original's short-block legacy path: the record
    // is filled with what was read but the reader reports failure.
    return rc == NIF_OK;
}

bool NIFParser::parseBhkShape(CollisionShape& shape) {
    nif_shape rec;
    std::memset(&rec, 0, sizeof(rec));
    const int rc = nif_parse_shape(m_handle, &rec);
    if (rc != NIF_OK && rc != NIF_ERROR_INCOMPLETE) {
        return false;
    }
    // INCOMPLETE reproduces the original's partial-shape path: the fields read
    // before the failure are still handed to the caller, and only the return
    // value reports that the read stopped partway.
    shape = convertShape(rec);
    return rc == NIF_OK;
}

// Per-type shape readers have no separate Rust entry points; nif_parse_shape
// already resolves the first shape block of any concrete type. Keep these inert.
bool NIFParser::parseBhkBoxShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkSphereShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkCapsuleShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkConvexVerticesShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkMeshShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkNiTriStripsShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkMoppBvTreeShape(CollisionShape& /*shape*/) { return false; }
bool NIFParser::parseBhkListShape(CollisionShape& /*shape*/) { return false; }

bool NIFParser::parseBhkCollisionFilter(uint32_t& /*group*/, uint32_t& /*filter*/) {
    return false;
}

// #236: the raw NiTriStripsData payload comes from Rust before triangle
// expansion, so the oracle can compare the strip boundaries themselves.
bool NIFParser::parseTriStripsData(uint32_t index, NIFTriStripsData& data) {
    if (!m_handle) {
        return false;
    }
    nif_tri_strips_data rec;
    std::memset(&rec, 0, sizeof(rec));
    if (nif_parse_tri_strips_data(m_handle, index, &rec) != NIF_OK) {
        return false;
    }

    data = NIFTriStripsData();
    data.bodySize = rec.body_size;
    data.vertexCount = rec.vertex_count;
    data.vertices.reserve(rec.vertices_read);
    for (uint32_t i = 0; i < rec.vertices_read; ++i) {
        data.vertices.emplace_back(rec.vertices[i * 3 + 0], rec.vertices[i * 3 + 1],
                                   rec.vertices[i * 3 + 2]);
    }
    data.triangleCount = rec.triangle_count;
    if (rec.strip_count != 0) {
        data.stripLengths.assign(rec.strip_lengths, rec.strip_lengths + rec.strip_count);
    }
    if (rec.strip_point_count != 0) {
        data.stripPoints.assign(rec.strip_points,
                                rec.strip_points + rec.strip_point_count);
    }
    return true;
}
