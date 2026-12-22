// #343 NPC idle animation runtime: skeleton graph + idle.kf + CPU skinning.
//
// Data basis:
//   - skeleton.nif / skeletonbeast.nif NiNode graphs are baked into
//     npc_skeleton_data.h (names, parents, local TRS).
//   - Each body-part NIF carries one NiSkinInstance / NiSkinData per
//     NiTriShape; weights are read per shape so multi-shape parts animate.
//   - The companion idle.kf is parsed by NIFParser::parseKFData and placed at
//     AnimController slot 0 through requestPendingIdle (packed Idle word 0).
//     NiBSplineCompTransformInterpolator blocks remain unevaluated (v1019);
//     the linear/static tracks drive forearms, hands, fingers, UpperArmTwist
//     and NonAccum.

#include "npc_animation.h"
#include "npc_skeleton_data.h"

#include "../assets/asset_manager.h"
#include "../assets/nif_parser.h"
#include "../geometry/mesh.h"

#include <android/log.h>
#include <algorithm>
#include <array>
#include <cctype>
#include <cmath>
#include <cstring>
#include <unordered_map>

#define LOG_TAG_NPC "NpcAnim"
#define LOGI_NPC(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG_NPC, __VA_ARGS__)
#define LOGW_NPC(...) __android_log_print(ANDROID_LOG_WARN, LOG_TAG_NPC, __VA_ARGS__)
#define LOGE_NPC(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG_NPC, __VA_ARGS__)

namespace animation {

namespace {

std::string companionIdleKfPath(const std::string& modelPath) {
    std::string normalized = modelPath;
    std::replace(normalized.begin(), normalized.end(), '\\', '/');
    const size_t slash = normalized.find_last_of('/');
    const std::string dir = (slash == std::string::npos)
                                ? std::string()
                                : normalized.substr(0, slash + 1);
    if (dir.empty()) return "meshes/characters/_male/idle.kf";
    return dir + "idle.kf";
}

bool containsBeast(const std::string& path) {
    std::string lower = path;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
    return lower.find("beast") != std::string::npos;
}

glm::mat4 transformMatrix(const NIFTransform& t) {
    glm::mat4 m;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            m[c][r] = t.rotation.m[r][c] * t.scale;
        }
    }
    m[3][0] = t.translation.x;
    m[3][1] = t.translation.y;
    m[3][2] = t.translation.z;
    return m;
}

glm::mat4 rootTransformMatrix(const NIFSkinData& data) {
    glm::mat4 m;
    for (int r = 0; r < 3; ++r) {
        for (int c = 0; c < 3; ++c) {
            m[c][r] = data.rootRotation.m[r][c] * data.rootScale;
        }
    }
    m[3][0] = data.rootTranslation.x;
    m[3][1] = data.rootTranslation.y;
    m[3][2] = data.rootTranslation.z;
    return m;
}

bool geometryContributes(const NIFGeometry& geometry) {
    if (geometry.vertices.empty()) return false;
    const size_t count = geometry.vertices.size();
    for (const auto& tri : geometry.triangles) {
        if (tri.v0 < count && tri.v1 < count && tri.v2 < count) return true;
    }
    return false;
}

std::string trimNodeName(const std::string& name) {
    size_t begin = 0;
    size_t end = name.size();
    while (begin < end && (name[begin] == ' ' || name[begin] == '\0')) ++begin;
    while (end > begin && (name[end - 1] == ' ' || name[end - 1] == '\0')) --end;
    return name.substr(begin, end - begin);
}

void addVertexWeight(NpcVertexWeight& vw, int boneSlot, float weight) {
    if (weight <= 0.0f) return;
    for (int i = 0; i < 4; ++i) {
        if (vw.boneSlot[i] == boneSlot) {
            vw.weight[i] += weight;
            return;
        }
    }
    int replace = -1;
    for (int i = 0; i < 4; ++i) {
        if (vw.boneSlot[i] < 0) {
            replace = i;
            break;
        }
        if (replace < 0 || vw.weight[i] < vw.weight[replace]) replace = i;
    }
    if (vw.weight[replace] <= weight) {
        vw.boneSlot[replace] = boneSlot;
        vw.weight[replace] = weight;
    }
}

}  // namespace

bool NpcAnimationRuntime::loadPartSkin(AssetManager& assets,
                                       const std::string& partPath,
                                       PartSkin& part) {
    if (!part.mesh) return false;
    part.bindPositions = part.mesh->getVertexPositions();
    if (part.bindPositions.empty()) return false;
    part.weights.assign(part.bindPositions.size(), NpcVertexWeight{});

    const std::vector<uint8_t> bytes = assets.loadFileData(partPath);
    if (bytes.empty()) {
        LOGW_NPC("npc=%u part %s: bytes unavailable", npcId_, partPath.c_str());
        return false;
    }
    NIFParser parser;
    if (!parser.parseFromData(bytes)) {
        LOGW_NPC("npc=%u part %s: NIF parse failed", npcId_, partPath.c_str());
        return false;
    }
    const std::vector<NIFGeometry> geometries = parser.extractAllGeometry();
    const auto& nodes = parser.getNodes();
    size_t mergedOffset = 0;
    size_t weightedVertices = 0;
    size_t unweightedShapes = 0;
    for (size_t gi = 0; gi < geometries.size(); ++gi) {
        const NIFGeometry& geometry = geometries[gi];
        if (!geometryContributes(geometry)) continue;
        const size_t localCount = geometry.vertices.size();
        if (mergedOffset + localCount > part.weights.size()) {
            LOGW_NPC("npc=%u part %s shape %zu: merged offset %zu+%zu > %zu",
                     npcId_, partPath.c_str(), gi, mergedOffset, localCount,
                     part.weights.size());
            break;
        }
        uint32_t instanceIndex = 0xFFFFFFFFu;
        NIFSkinInstance skinInstance;
        NIFSkinData skinData;
        if (!parser.geometrySkinInstanceIndex(static_cast<uint32_t>(gi), instanceIndex) ||
            !parser.parseNiSkinInstanceAt(instanceIndex, skinInstance) ||
            !parser.parseNiSkinDataAt(skinInstance.skinDataIndex, skinData)) {
            ++unweightedShapes;
            mergedOffset += localCount;
            continue;
        }
        const glm::mat4 rootTransform = rootTransformMatrix(skinData);
        const size_t baseSlot = part.bones.size();
        for (size_t b = 0; b < skinData.boneData.size(); ++b) {
            PartBone entry;
            if (b < skinInstance.boneNodeIndices.size()) {
                const uint32_t nodeIndex = skinInstance.boneNodeIndices[b];
                if (nodeIndex < nodes.size() && nodes[nodeIndex]) {
                    const std::string name = trimNodeName(nodes[nodeIndex]->name);
                    entry.skeletonIndex = skeleton_.getBoneIndex(name);
                }
            }
            entry.bindInverse =
                transformMatrix(skinData.boneData[b].skinTransform) * rootTransform;
            part.bones.push_back(entry);
        }
        std::vector<NpcVertexWeight> localWeights(localCount);
        for (size_t b = 0; b < skinData.boneData.size(); ++b) {
            if (b + baseSlot >= part.bones.size()) break;
            if (part.bones[baseSlot + b].skeletonIndex < 0) continue;
            for (const NIFVertexWeight& vw : skinData.boneData[b].vertexWeights) {
                if (vw.vertexIndex >= localCount) continue;
                addVertexWeight(localWeights[vw.vertexIndex],
                                static_cast<int>(baseSlot + b), vw.weight);
            }
        }
        for (size_t v = 0; v < localCount; ++v) {
            NpcVertexWeight& dst = part.weights[mergedOffset + v];
            float sum = 0.0f;
            for (int k = 0; k < 4; ++k) {
                if (localWeights[v].boneSlot[k] >= 0) {
                    sum += localWeights[v].weight[k];
                }
            }
            if (sum <= 1e-8f) continue;
            const float inv = 1.0f / sum;
            for (int k = 0; k < 4; ++k) {
                dst.boneSlot[k] = localWeights[v].boneSlot[k];
                dst.weight[k] = localWeights[v].boneSlot[k] >= 0
                                    ? localWeights[v].weight[k] * inv
                                    : 0.0f;
            }
            ++weightedVertices;
        }
        mergedOffset += localCount;
    }
    LOGI_NPC("npc=%u part %s: verts=%zu shapes=%zu weighted=%zu unweightedShapes=%zu bones=%zu",
             npcId_, partPath.c_str(), part.bindPositions.size(), geometries.size(),
             weightedVertices, unweightedShapes, part.bones.size());
    return weightedVertices > 0;
}

bool NpcAnimationRuntime::loadIdleAnimation(
    AssetManager& assets, const std::string& modelPath,
    const std::vector<std::string>& partPaths) {
    const bool beast = containsBeast(modelPath);
    const NpcSkeletonNodeDef* nodes = beast ? kNpcBeastSkeletonNodes : kNpcHumanSkeletonNodes;
    const int nodeCount = beast ? kNpcBeastSkeletonNodeCount : kNpcHumanSkeletonNodeCount;
    if (!skeleton_.buildFromNodeDefs(nodes, nodeCount)) {
        LOGE_NPC("npc=%u skeleton graph build failed", npcId_);
        return false;
    }

    std::string kfPath = companionIdleKfPath(modelPath);
    std::vector<uint8_t> kfBytes = assets.loadFileData(kfPath);
    if (kfBytes.empty() && !partPaths.empty()) {
        const std::string alt = companionIdleKfPath(partPaths.front());
        if (alt != kfPath) {
            kfBytes = assets.loadFileData(alt);
            if (!kfBytes.empty()) kfPath = alt;
        }
    }
    if (kfBytes.empty()) {
        LOGW_NPC("npc=%u idle.kf not found under %s (model=%s)",
                 npcId_, kfPath.c_str(), modelPath.c_str());
        return false;
    }
    NIFParser kfParser;
    if (!kfParser.parseKFData(kfBytes, sequences_) || sequences_.empty()) {
        LOGW_NPC("npc=%u idle.kf parse failed path=%s bytes=%zu", npcId_,
                 kfPath.c_str(), kfBytes.size());
        return false;
    }
    NIFControllerSequence& idleSeq = sequences_.front();
    // Compact B-spline tracks may omit a translation channel (sentinel static
    // value); the bone then keeps its skeleton rest translation for those keys.
    for (auto& cb : idleSeq.controlledBlocks) {
        if (cb.clip.keyframes.empty()) continue;
        const int boneIndex = skeleton_.getBoneIndex(cb.targetName);
        if (boneIndex < 0) continue;
        const glm::mat4& rest = skeleton_.getBone(boneIndex).localTransform;
        for (auto& kf : cb.clip.keyframes) {
            if ((kf.validMask & 1u) == 0) {
                kf.translation = NIFVector3(rest[3][0], rest[3][1], rest[3][2]);
            }
            if ((kf.validMask & 2u) == 0) {
                kf.rotation = NIFVector4(0.0f, 0.0f, 0.0f, 1.0f);
            }
            if ((kf.validMask & 4u) == 0) kf.scale = 1.0f;
            kf.validMask = 0x07;
        }
    }

    player_.initialize(&skeleton_, &sequences_);
    const AnimGroupCompileResult compiled =
        compileAnimGroupFromSequence(idleSeq, kfPath);
    if (!compiled.ok || !controller_.registerSequence(compiled.group, &idleSeq, 0)) {
        LOGW_NPC("npc=%u idle group compile/register failed seq=%s word=0x%04x",
                 npcId_, idleSeq.name.c_str(), compiled.group.packedWord);
        return false;
    }
    idleGroupWord_ = compiled.group.packedWord;
    idleSlot_ = controller_.requestPendingIdle(0, idleGroupWord_);
    if (idleSlot_ < 0 || controller_.slot(idleSlot_).sequenceIndex != 0) {
        LOGW_NPC("npc=%u requestPendingIdle rejected word=0x%04x slot=%d",
                 npcId_, idleGroupWord_, idleSlot_);
        return false;
    }
    player_.play(0, true, 1.0f);
    idleRequested_ = true;
    LOGI_NPC("npc=%u idle ready model=%s skeleton=%s bones=%d kf=%s bytes=%zu "
             "seq=%s blocks=%zu stop=%.3f word=0x%04x slot=%d seqIndex=%d",
             npcId_, modelPath.c_str(), beast ? "skeletonbeast" : "skeleton",
             skeleton_.getBoneCount(), kfPath.c_str(), kfBytes.size(),
             idleSeq.name.c_str(), idleSeq.controlledBlocks.size(), idleSeq.stopTime,
             idleGroupWord_, idleSlot_, controller_.slot(idleSlot_).sequenceIndex);
    return true;
}

bool NpcAnimationRuntime::initialize(
    AssetManager& assets, uint32_t npcId, const std::string& modelPath,
    const std::vector<std::string>& partPaths,
    const std::vector<std::shared_ptr<Mesh>>& partMeshes) {
    npcId_ = npcId;
    if (partPaths.size() != partMeshes.size()) return false;
    if (!loadIdleAnimation(assets, modelPath, partPaths)) return false;

    for (size_t i = 0; i < partPaths.size(); ++i) {
        PartSkin part;
        part.mesh = partMeshes[i];
        if (!loadPartSkin(assets, partPaths[i], part)) continue;
        parts_.push_back(std::move(part));
    }
    if (parts_.empty()) {
        LOGW_NPC("npc=%u no skinned body parts loaded", npcId_);
        return false;
    }
    ready_ = true;
    LOGI_NPC("npc=%u ready parts=%zu totalVerts=%zu", npcId_, parts_.size(),
             [this]() {
                 size_t n = 0;
                 for (const auto& p : parts_) n += p.bindPositions.size();
                 return n;
             }());
    return true;
}

void NpcAnimationRuntime::update(float deltaTime, bool waiting) {
    if (!ready_) return;
    if (deltaTime < 0.0f) deltaTime = 0.0f;
    if (deltaTime > 0.1f) deltaTime = 0.1f;

    const int aiState = waiting ? 0 : 1;
    if (aiState != lastAiState_) {
        LOGI_NPC("npc=%u aiState=%s slot=%d group=0x%04x slotSeq=%d",
                 npcId_, waiting ? "IDLE" : "OTHER", idleSlot_, idleGroupWord_,
                 idleSlot_ >= 0 ? controller_.slot(idleSlot_).sequenceIndex : -1);
        lastAiState_ = aiState;
    }
    if (waiting && !idleRequested_) {
        idleSlot_ = controller_.requestPendingIdle(0, idleGroupWord_);
        if (idleSlot_ >= 0) {
            player_.play(static_cast<uint32_t>(controller_.slot(idleSlot_).sequenceIndex),
                         true, 1.0f);
            idleRequested_ = true;
        }
    }

    player_.update(deltaTime);
    ++frameCount_;

    const glm::mat4 axisFix =
        glm::rotate(glm::mat4(), glm::radians(-90.0f), glm::vec3(1.0f, 0.0f, 0.0f));
    const glm::mat4 axisFixInv =
        glm::rotate(glm::mat4(), glm::radians(90.0f), glm::vec3(1.0f, 0.0f, 0.0f));

    float maxVertexDelta = 0.0f;
    for (auto& part : parts_) {
        if (!part.mesh) continue;
        std::vector<glm::mat4> boneMatrices(part.bones.size(), glm::mat4());
        for (size_t b = 0; b < part.bones.size(); ++b) {
            const int boneIndex = part.bones[b].skeletonIndex;
            if (boneIndex < 0) continue;
            const glm::mat4& world = skeleton_.getBone(boneIndex).worldTransform;
            boneMatrices[b] = axisFix * world * part.bones[b].bindInverse * axisFixInv;
        }
        std::vector<glm::vec3> updated(part.bindPositions.size());
        for (size_t v = 0; v < part.bindPositions.size(); ++v) {
            const NpcVertexWeight& vw = part.weights[v];
            const glm::vec3& bind = part.bindPositions[v];
            const glm::vec4 base(bind.x, bind.y, bind.z, 1.0f);
            glm::vec3 out(0.0f);
            bool hasWeight = false;
            for (int k = 0; k < 4; ++k) {
                if (vw.boneSlot[k] < 0 || vw.weight[k] <= 0.0f) continue;
                const glm::vec4 p = boneMatrices[vw.boneSlot[k]] * base;
                out += glm::vec3(p.x, p.y, p.z) * vw.weight[k];
                hasWeight = true;
            }
            if (!hasWeight) out = part.bindPositions[v];
            updated[v] = out;
            const float d = glm::length(out - part.bindPositions[v]);
            if (d > maxVertexDelta) maxVertexDelta = d;
        }
        part.mesh->setVertexPositions(updated);
    }

    logTimer_ += deltaTime;
    if (logTimer_ >= 1.0f) {
        logTimer_ = 0.0f;
        const std::string seqName =
            (!sequences_.empty() && idleSlot_ >= 0) ? sequences_[0].name : "";
        const float time = (!sequences_.empty()) ? player_.getCurrentTime(0) : 0.0f;
        LOGI_NPC("npc=%u seq=%s time=%.3f frame=%llu slot=%d group=0x%04x "
                 "slotSeq=%d maxVertexDelta=%.4f",
                 npcId_, seqName.c_str(), time,
                 static_cast<unsigned long long>(frameCount_), idleSlot_,
                 idleGroupWord_,
                 idleSlot_ >= 0 ? controller_.slot(idleSlot_).sequenceIndex : -1,
                 maxVertexDelta);
    }
}

}  // namespace animation
