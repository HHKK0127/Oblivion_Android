#include "skeleton.h"
#include "npc_skeleton_data.h"
#include <queue>
#include <algorithm>
#include <cmath>
#include <cstring>
#include <android/log.h>

#undef LOG_TAG
#undef LOGD
#define LOG_TAG "Skeleton"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)

namespace {

glm::quat rotationFromLocalMatrix(const glm::mat4& m) {
    // NIF local matrices store rotation columns scaled by the local scale
    // (localToMatrix / buildFromNodeDefs multiply by scale). Normalize each
    // column so the quaternion comes from the pure rotation, not scale*R.
    auto normalizedColumn = [&m](int column) -> glm::vec3 {
        const glm::vec3 value(m[column][0], m[column][1], m[column][2]);
        const float len =
            std::sqrt(value.x * value.x + value.y * value.y + value.z * value.z);
        if (len > 1e-8f) return value / len;
        if (column == 0) return glm::vec3(1.0f, 0.0f, 0.0f);
        if (column == 1) return glm::vec3(0.0f, 1.0f, 0.0f);
        return glm::vec3(0.0f, 0.0f, 1.0f);
    };
    const glm::vec3 c0 = normalizedColumn(0);
    const glm::vec3 c1 = normalizedColumn(1);
    const glm::vec3 c2 = normalizedColumn(2);
    // custom glm stores column c at m[c]; recover row-major R(row, col).
    const float r00 = c0.x, r01 = c1.x, r02 = c2.x;
    const float r10 = c0.y, r11 = c1.y, r12 = c2.y;
    const float r20 = c0.z, r21 = c1.z, r22 = c2.z;
    const float trace = r00 + r11 + r22;
    glm::quat q;
    if (trace > 0.0f) {
        const float s = std::sqrt(trace + 1.0f) * 2.0f;
        q.w = 0.25f * s;
        q.x = (r21 - r12) / s;
        q.y = (r02 - r20) / s;
        q.z = (r10 - r01) / s;
    } else if (r00 > r11 && r00 > r22) {
        const float s = std::sqrt(1.0f + r00 - r11 - r22) * 2.0f;
        q.w = (r21 - r12) / s;
        q.x = 0.25f * s;
        q.y = (r01 + r10) / s;
        q.z = (r02 + r20) / s;
    } else if (r11 > r22) {
        const float s = std::sqrt(1.0f + r11 - r00 - r22) * 2.0f;
        q.w = (r02 - r20) / s;
        q.x = (r01 + r10) / s;
        q.y = 0.25f * s;
        q.z = (r12 + r21) / s;
    } else {
        const float s = std::sqrt(1.0f + r22 - r00 - r11) * 2.0f;
        q.w = (r10 - r01) / s;
        q.x = (r02 + r20) / s;
        q.y = (r12 + r21) / s;
        q.z = 0.25f * s;
    }
    return glm::normalize(q);
}

}  // namespace

glm::mat4 Skeleton::localToMatrix(const NIFTransform& t) const {
    glm::mat4 m;
    // Initialize to identity first
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            m[i][j] = (i == j) ? 1.0f : 0.0f;
    // Rotation (3x3 upper-left, scaled)
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            m[i][j] = t.rotation.m[i][j] * t.scale;
        }
    }
    // Translation
    m[3][0] = t.translation.x;
    m[3][1] = t.translation.y;
    m[3][2] = t.translation.z;
    return m;
}

bool Skeleton::buildFromNIF(const std::vector<NIFNode>& nodes,
                            const NIFSkinInstance& skinInstance,
                            const NIFSkinData& skinData) {
    uint32_t numBones = skinData.numBones > 0 ? skinData.numBones : static_cast<uint32_t>(skinData.boneData.size());
    if (numBones == 0) {
        LOGD("No bones in skin data");
        return false;
    }

    bones.resize(numBones);
    skinningMatrices.resize(numBones);
    nameToIndex.clear();
    rootIndices.clear();

    // Build bones from skin data
    for (uint32_t i = 0; i < numBones; ++i) {
        Bone& bone = bones[i];
        bone.localTransform = localToMatrix(skinData.boneData[i].skinTransform);
        bone.worldTransform = glm::mat4();
        bone.inverseBindMatrix = glm::inverse(bone.localTransform);
        bone.skinningMatrix = glm::mat4();
        bone.bindLocalTranslation = glm::vec3(bone.localTransform[3][0],
                                              bone.localTransform[3][1],
                                              bone.localTransform[3][2]);
        bone.bindLocalRotation = rotationFromLocalMatrix(bone.localTransform);
        bone.bindLocalScale = skinData.boneData[i].skinTransform.scale;
        bone.parentIndex = -1;
        bone.firstChildIndex = -1;
        bone.childCount = 0;

        // BoneData[i] is parallel to NiSkinInstance.Bones[i] (v940): the
        // block-table index of the NiNode whose name the bone carries, not
        // the object-array position i. Fall back to i when the list is absent.
        uint32_t nodeIndex = (i < skinInstance.boneNodeIndices.size())
                                 ? skinInstance.boneNodeIndices[i]
                                 : i;
        if (nodeIndex < nodes.size()) {
            bone.name = nodes[nodeIndex].name;
            nameToIndex[bone.name] = static_cast<int>(i);

            // Resolve parent from NiNode hierarchy
            if (nodes[nodeIndex].parentIndex >= 0 &&
                nodes[nodeIndex].parentIndex < static_cast<int32_t>(numBones)) {
                bone.parentIndex = nodes[nodeIndex].parentIndex;
            }
        } else {
            bone.name = "bone_" + std::to_string(i);
            nameToIndex[bone.name] = static_cast<int>(i);
        }
    }

    // Find root bones
    for (int i = 0; i < static_cast<int>(numBones); ++i) {
        if (bones[i].parentIndex < 0) {
            rootIndices.push_back(i);
        }
    }

    rebuildChildInfo();
    buildUpdateOrder();
    setBindPose();

    LOGD("Skeleton built: %u bones, %zu roots, %zu update order",
         numBones, rootIndices.size(), updateOrder.size());
    return true;
}

bool Skeleton::buildFromNodeDefs(const NpcSkeletonNodeDef* defs, int count) {
    if (!defs || count <= 0) return false;
    bones.assign(static_cast<size_t>(count), Bone{});
    skinningMatrices.assign(static_cast<size_t>(count), glm::mat4());
    nameToIndex.clear();
    rootIndices.clear();

    for (int i = 0; i < count; ++i) {
        Bone& bone = bones[static_cast<size_t>(i)];
        bone.name = defs[i].name;
        bone.parentIndex = (defs[i].parent >= 0 && defs[i].parent < i)
                               ? defs[i].parent
                               : -1;
        glm::mat4 m;
        for (int r = 0; r < 3; ++r) {
            for (int c = 0; c < 3; ++c) {
                m[c][r] = defs[i].rotation[r * 3 + c] * defs[i].scale;
            }
        }
        m[3][0] = defs[i].translation[0];
        m[3][1] = defs[i].translation[1];
        m[3][2] = defs[i].translation[2];
        bone.localTransform = m;
        bone.bindLocalTranslation = glm::vec3(defs[i].translation[0],
                                              defs[i].translation[1],
                                              defs[i].translation[2]);
        bone.bindLocalRotation = rotationFromLocalMatrix(m);
        bone.bindLocalScale = defs[i].scale;
        nameToIndex[bone.name] = i;
        if (bone.parentIndex < 0) rootIndices.push_back(i);
    }

    rebuildChildInfo();
    buildUpdateOrder();
    setBindPose();
    LOGD("Skeleton built from node table: %d bones, %zu roots", count,
         rootIndices.size());
    return true;
}

void Skeleton::rebuildChildInfo() {
    // Reset child info
    for (auto& b : bones) {
        b.firstChildIndex = -1;
        b.childCount = 0;
    }
    // Count children
    for (size_t i = 0; i < bones.size(); ++i) {
        if (bones[i].parentIndex >= 0) {
            bones[bones[i].parentIndex].childCount++;
        }
    }
    // Set first child index (sequential layout)
    int offset = 0;
    for (auto& b : bones) {
        if (b.childCount > 0) {
            b.firstChildIndex = offset;
        }
        offset += b.childCount;
    }
}

void Skeleton::buildUpdateOrder() {
    // BFS from roots to get topological order (parent before child)
    updateOrder.clear();
    updateOrder.reserve(bones.size());

    std::queue<int> queue;
    for (int root : rootIndices) {
        queue.push(root);
    }

    while (!queue.empty()) {
        int idx = queue.front();
        queue.pop();
        updateOrder.push_back(idx);

        // Enqueue children
        for (size_t i = 0; i < bones.size(); ++i) {
            if (bones[i].parentIndex == idx) {
                queue.push(static_cast<int>(i));
            }
        }
    }

    // Safety: add any bones not reached (orphaned)
    if (updateOrder.size() < bones.size()) {
        std::vector<bool> visited(bones.size(), false);
        for (int idx : updateOrder) visited[idx] = true;
        for (size_t i = 0; i < bones.size(); ++i) {
            if (!visited[i]) {
                updateOrder.push_back(static_cast<int>(i));
            }
        }
    }
}

void Skeleton::setBindPose() {
    // Compute bind pose world transforms
    for (int idx : updateOrder) {
        Bone& bone = bones[idx];
        if (bone.parentIndex >= 0) {
            bone.worldTransform = bones[bone.parentIndex].worldTransform * bone.localTransform;
        } else {
            bone.worldTransform = bone.localTransform;
        }
        // Store inverse bind matrix
        bone.inverseBindMatrix = glm::inverse(bone.worldTransform);
        bone.skinningMatrix = glm::mat4(); // identity at bind pose
    }
}

void Skeleton::setBoneLocalTransform(int index, const glm::mat4& localTransform) {
    if (index >= 0 && index < static_cast<int>(bones.size())) {
        bones[index].localTransform = localTransform;
    }
}

void Skeleton::setBoneLocalTransformByName(const std::string& name, const glm::mat4& transform) {
    auto it = nameToIndex.find(name);
    if (it != nameToIndex.end()) {
        bones[it->second].localTransform = transform;
    }
}

void Skeleton::update() {
    // Iterative topological update (no recursion)
    for (int idx : updateOrder) {
        Bone& bone = bones[idx];
        if (bone.parentIndex >= 0) {
            bone.worldTransform = bones[bone.parentIndex].worldTransform * bone.localTransform;
        } else {
            bone.worldTransform = bone.localTransform;
        }
        bone.skinningMatrix = bone.worldTransform * bone.inverseBindMatrix;
        skinningMatrices[idx] = bone.skinningMatrix;
    }
}

int Skeleton::getBoneIndex(const std::string& name) const {
    auto it = nameToIndex.find(name);
    return (it != nameToIndex.end()) ? it->second : -1;
}

const Bone& Skeleton::getBone(int index) const {
    static Bone emptyBone{};
    if (index < 0 || index >= static_cast<int>(bones.size())) {
        LOGD("getBone: index %d out of range (0-%zu)", index, bones.size() - 1);
        return emptyBone;
    }
    return bones[index];
}

Bone& Skeleton::getBone(int index) {
    static Bone emptyBone{};
    if (index < 0 || index >= static_cast<int>(bones.size())) {
        LOGD("getBone: index %d out of range (0-%zu)", index, bones.size() - 1);
        return emptyBone;
    }
    return bones[index];
}
