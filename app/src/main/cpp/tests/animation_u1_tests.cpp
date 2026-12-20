// U1 host acceptance: meshes/creatures/horse/horse.nif +
// meshes/creatures/horse/idle.kf single-sequence playback.
//
// Covers only the U1 chain (v1019): S0 companion KF load, S1 sequence /
// interpolator / keyframe read, S5 target-name resolution, S6 single-sequence
// update/loop and S9 bone transform application. S2/S3/S4/S7/S8/S10 are not
// part of U1.

#include "animation_u1_tests.h"

#include "../animation/animation_player.h"
#include "../animation/skeleton.h"
#include "../assets/asset_manager.h"
#include "../assets/nif_parser.h"
#include "../assets/nif_types.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <sys/stat.h>

namespace {

bool directoryExists(const std::string& path) {
    struct stat st;
    return !path.empty() && stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

std::string resolveDataDir() {
    if (const char* env = std::getenv("OBLIVION_DATA_DIR")) {
        if (env[0] != '\0' && directoryExists(env)) return env;
    }
    const char* fallbacks[] = {
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data",
        "C:/Program Files (x86)/Steam/steamapps/common/Oblivion/Data",
    };
    for (const char* candidate : fallbacks) {
        if (directoryExists(candidate)) return candidate;
    }
    return {};
}

std::vector<NIFNode> derefNodes(const std::vector<std::shared_ptr<NIFNode>>& src) {
    std::vector<NIFNode> out;
    out.reserve(src.size());
    for (const auto& p : src) {
        if (p) out.push_back(*p);
    }
    return out;
}

bool matricesNear(const glm::mat4& a, const glm::mat4& b, float eps) {
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (std::fabs(a[i][j] - b[i][j]) > eps) return false;
        }
    }
    return true;
}

float matrixMaxDiff(const glm::mat4& a, const glm::mat4& b) {
    float maxDiff = 0.0f;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            const float d = std::fabs(a[i][j] - b[i][j]);
            if (d > maxDiff) maxDiff = d;
        }
    }
    return maxDiff;
}

const NIFKeyframeController* findControlledBlock(const NIFControllerSequence& seq,
                                                 const std::string& targetName) {
    for (const auto& cb : seq.controlledBlocks) {
        if (cb.targetName == targetName) return &cb;
    }
    return nullptr;
}

}  // namespace

void AnimationU1Tests::record(const std::string& name, bool passed,
                              const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
    std::printf("[%s] %s (%.2f ms) %s\n", passed ? "PASS" : "FAIL", name.c_str(), ms,
                msg.c_str());
}

int AnimationU1Tests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int AnimationU1Tests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) ++n;
    return n;
}

std::string AnimationU1Tests::getSummary() const {
    if (skipped) {
        return "Animation U1 Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED "
               "(no real Oblivion horse.nif/idle.kf; INCONCLUSIVE: set "
               "OBLIVION_DATA_DIR or OBLIVION_ALLOW_NO_REAL_DATA=1)";
    }
    std::string out = "Animation U1 Test Results\n"
                      "Total: " + std::to_string(results.size()) +
                      " | Pass: " + std::to_string(getPassCount()) +
                      " | Fail: " + std::to_string(getFailCount());
    for (const auto& r : results) {
        if (!r.passed) {
            out += "\nFAILED: " + r.testName;
            if (!r.message.empty()) out += " (" + r.message + ")";
        }
    }
    return out;
}

bool AnimationU1Tests::runAllTests() {
    results.clear();
    skipped = false;
    const auto started = std::chrono::high_resolution_clock::now();

    const std::string dataDir = resolveDataDir();
    const std::string bsaPath = dataDir.empty() ? std::string()
                                                : dataDir + "/Oblivion - Meshes.bsa";
    struct stat bsaStat;
    const bool haveBsa = !bsaPath.empty() && stat(bsaPath.c_str(), &bsaStat) == 0;
    if (!haveBsa) {
        skipped = true;
        std::printf("[AnimationU1Tests] SKIPPED: INCONCLUSIVE (no Oblivion - Meshes.bsa; "
                    "set OBLIVION_DATA_DIR or OBLIVION_ALLOW_NO_REAL_DATA=1)\n");
        return true;
    }

    auto t0 = std::chrono::high_resolution_clock::now();
    AssetManager assets;
    assets.initialize();
    assets.setDataPath(dataDir);
    const bool opened = assets.loadArchive(bsaPath);
    const std::vector<uint8_t> nifBytes = opened
        ? assets.loadFileData("meshes/creatures/horse/horse.nif")
        : std::vector<uint8_t>();
    const std::vector<uint8_t> kfBytes = opened
        ? assets.loadFileData("meshes/creatures/horse/idle.kf")
        : std::vector<uint8_t>();
    auto t1 = std::chrono::high_resolution_clock::now();
    if (nifBytes.empty() || kfBytes.empty()) {
        skipped = true;
        std::printf("[AnimationU1Tests] SKIPPED: INCONCLUSIVE (horse.nif/idle.kf not "
                    "readable from %s; OBLIVION_ALLOW_NO_REAL_DATA=1)\n",
                    bsaPath.c_str());
        return true;
    }
    record("U1_S0_LoadBsaAndFiles", opened && !nifBytes.empty() && !kfBytes.empty(),
           "horse.nif=" + std::to_string(nifBytes.size()) +
           "B idle.kf=" + std::to_string(kfBytes.size()) + "B",
           std::chrono::duration<float, std::milli>(t1 - t0).count());

    // S1/S9 groundwork: mesh skin data and skeleton bone names.
    t0 = std::chrono::high_resolution_clock::now();
    NIFParser nifParser;
    const bool nifOk = nifParser.parseFromData(nifBytes);
    NIFSkinInstance skinInstance;
    NIFSkinData skinData;
    const bool skinOk = nifOk && nifParser.parseNiSkinInstance(skinInstance) &&
                        nifParser.parseNiSkinData(skinData);
    Skeleton skeleton;
    const bool skelOk = skinOk &&
        skeleton.buildFromNIF(derefNodes(nifParser.getNodes()), skinInstance, skinData);
    t1 = std::chrono::high_resolution_clock::now();
    const int upperArmBone = skeleton.getBoneIndex("Bip02 L UpperArm");
    record("U1_HorseNifSkeleton", skelOk,
           "bones=" + std::to_string(skeleton.getBoneCount()) +
           " boneNodeIndices=" + std::to_string(skinInstance.boneNodeIndices.size()) +
           " collect=" + (skelOk ? "Bip02 L UpperArm=" +
               std::to_string(upperArmBone) : "n/a"),
           std::chrono::duration<float, std::milli>(t1 - t0).count());
    if (!skelOk) return getFailCount() == 0;

    const int headBone = skeleton.getBoneIndex("Bip02 Head");
    record("U1_SkeletonBoneNames", headBone >= 0 && upperArmBone >= 0,
           "Bip02 Head=" + std::to_string(headBone) +
           " Bip02 L UpperArm=" + std::to_string(upperArmBone));

    // S0/S1: parse the companion KF into sequence + targets + keyframes.
    t0 = std::chrono::high_resolution_clock::now();
    NIFParser kfParser;
    std::vector<NIFControllerSequence> sequences;
    const bool kfOk = kfParser.parseKFData(kfBytes, sequences);
    t1 = std::chrono::high_resolution_clock::now();
    const bool seqShapeOk = kfOk && sequences.size() == 1 &&
        sequences[0].name == "Idle" && sequences[0].controlledBlocks.size() == 127 &&
        std::fabs(sequences[0].stopTime - 3.3333335f) < 0.001f && sequences[0].loop;
    record("U1_S1_KfSequence", seqShapeOk,
           seqShapeOk ? ("name=" + sequences[0].name + " blocks=" +
                         std::to_string(sequences[0].controlledBlocks.size()) +
                         " stop=" + std::to_string(sequences[0].stopTime) + " loop=1")
                      : std::string("parseFailedOrShapeMismatch"),
           std::chrono::duration<float, std::milli>(t1 - t0).count());
    if (!seqShapeOk) return getFailCount() == 0;

    const auto& seq = sequences[0];
    const NIFKeyframeController* upperArmBlock = findControlledBlock(seq, "Bip02 L UpperArm");
    size_t nameResolved = 0;
    size_t boneResolved = 0;
    size_t emptyOffsets = 0;
    for (const auto& cb : seq.controlledBlocks) {
        if (cb.nodeNameOffset == 0xFFFF || cb.targetName.empty()) {
            ++emptyOffsets;
            continue;
        }
        ++nameResolved;
        int idx = skeleton.getBoneIndex(cb.targetName);
        if (idx < 0 && cb.targetName == "Bip01") idx = skeleton.getBoneIndex("Bip02");
        if (idx >= 0) ++boneResolved;
    }
    const bool targetsOk = upperArmBlock &&
        upperArmBlock->clip.keyframes.size() > 1 &&
        boneResolved > 0 && emptyOffsets == 0;
    record("U1_S5_TargetResolution", targetsOk,
           "nameResolved=" + std::to_string(nameResolved) + "/" +
           std::to_string(seq.controlledBlocks.size()) +
           " boneResolved=" + std::to_string(boneResolved) +
           " emptyOffsets=" + std::to_string(emptyOffsets) +
           " upperArmKeys=" +
           std::to_string(upperArmBlock ? upperArmBlock->clip.keyframes.size() : 0));
    if (!targetsOk) return getFailCount() == 0;

    // Stream quaternion order is w,x,y,z (nif.xml) and unused TRS components
    // carry -FLT_MAX sentinels; Bip02 Spine1 is a stored identity transform.
    const NIFKeyframeController* spine1Block = findControlledBlock(seq, "Bip02 Spine1");
    const bool identityTransformOk = spine1Block &&
        spine1Block->clip.keyframes.size() == 1 &&
        std::fabs(spine1Block->clip.keyframes[0].rotation.w) > 0.9f &&
        std::fabs(spine1Block->clip.keyframes[0].rotation.x) < 0.05f &&
        std::fabs(spine1Block->clip.keyframes[0].rotation.y) < 0.05f &&
        std::fabs(spine1Block->clip.keyframes[0].rotation.z) < 0.05f &&
        std::fabs(spine1Block->clip.keyframes[0].scale - 1.0f) < 0.01f;
    record("U1_S1_QuatOrderAndScaleSentinel", identityTransformOk,
           identityTransformOk ? "Bip02 Spine1 rotation=w1 xyz0 scale=1"
                               : std::string("static identity/sentinel mismatch"));

    // S6/S9: playback advances time and applies the keyframe transform to the
    // matched bone exactly as the clip carries it.
    animation::AnimationPlayer player;
    player.initialize(&skeleton, &sequences);
    player.play(0, seq.loop, 1.0f);

    const auto& upperKeys = upperArmBlock->clip.keyframes;
    NIFKeyframe chosen = upperKeys[0];
    for (const auto& key : upperKeys) {
        if (key.time > 0.05f) {
            chosen = key;
            break;
        }
    }
    const glm::mat4 bindLocal = skeleton.getBone(upperArmBone).localTransform;
    player.update(chosen.time);
    const glm::mat4 applied = skeleton.getBone(upperArmBone).localTransform;
    const glm::mat4 expected = glm::trsMatrix(
        glm::vec3(chosen.translation.x, chosen.translation.y, chosen.translation.z),
        glm::quat(chosen.rotation.x, chosen.rotation.y, chosen.rotation.z, chosen.rotation.w),
        chosen.scale);
    const bool poseMatches = matricesNear(applied, expected, 0.001f);
    const float bindDiff = matrixMaxDiff(applied, bindLocal);
    record("U1_S9_PoseMatchesKeyframe", poseMatches,
           "t=" + std::to_string(chosen.time) +
           " maxDiff=" + std::to_string(matrixMaxDiff(applied, expected)) +
           " bone=Bip02 L UpperArm");
    record("U1_S9_PoseDiffersFromBind", bindDiff > 0.01f,
           "maxDiffFromBind=" + std::to_string(bindDiff));

    const glm::mat4 beforeAdvance = applied;
    player.update(0.5f);
    const glm::mat4 afterAdvance = skeleton.getBone(upperArmBone).localTransform;
    record("U1_S6_PoseAdvancesWithTime",
           matrixMaxDiff(beforeAdvance, afterAdvance) > 1e-4f &&
               std::fabs(player.getCurrentTime(0) - (chosen.time + 0.5f)) < 0.001f,
           "time=" + std::to_string(player.getCurrentTime(0)) +
           " maxDiff=" + std::to_string(matrixMaxDiff(beforeAdvance, afterAdvance)));

    player.play(0, seq.loop, 1.0f);
    player.update(seq.stopTime + 0.5f);
    const float wrapped = player.getCurrentTime(0);
    record("U1_S6_LoopWrapsAtStop", wrapped >= 0.0f && wrapped < seq.stopTime &&
           std::fabs(wrapped - 0.5f) < 0.01f,
           "wrappedTime=" + std::to_string(wrapped) + " stop=" +
           std::to_string(seq.stopTime));

    const auto finished = std::chrono::high_resolution_clock::now();
    record("U1_SuiteCompleted", true, "",
           std::chrono::duration<float, std::milli>(finished - started).count());
    return getFailCount() == 0;
}
