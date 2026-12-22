// Phase 30 Step 8: Animation Player Implementation

#include "animation_player.h"
#include "skeleton.h"
#include <algorithm>
#include <cmath>
#include <android/log.h>

#undef LOG_TAG
#undef LOGD
#undef LOGE
#define LOG_TAG "AnimPlayer"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace animation {

AnimationPlayer::AnimationPlayer() = default;
AnimationPlayer::~AnimationPlayer() = default;

void AnimationPlayer::initialize(Skeleton* skel,
                                  const std::vector<NIFControllerSequence>* seqs) {
    skeleton = skel;
    sequences = seqs;
    activeSequences.clear();
    trackSources.clear();
    boneBlendTargets.assign(
        skeleton ? static_cast<size_t>(skeleton->getBoneCount()) : 0,
        BlendInterpolator());
    globalTime = 0.0f;
    LOGD("AnimationPlayer initialized with %zu sequences",
         sequences ? sequences->size() : 0);
}

void AnimationPlayer::play(uint32_t sequenceIndex, bool loop, float speed) {
    if (!sequences || sequenceIndex >= sequences->size()) {
        LOGE("Invalid sequence index: %u", sequenceIndex);
        return;
    }

    // Check if already playing
    for (auto& state : activeSequences) {
        if (state.sequenceIndex == sequenceIndex && state.active) {
            state.currentTime = 0.0f;
            state.playbackSpeed = speed;
            state.looping = loop;
            state.firedTextKeys.clear();
            LOGD("Restarting sequence %u", sequenceIndex);
            return;
        }
    }

    // Add new sequence
    SequenceState state;
    state.sequenceIndex = sequenceIndex;
    state.currentTime = 0.0f;
    state.playbackSpeed = speed;
    state.looping = loop;
    state.active = true;
    state.blendWeight = 1.0f;

    buildTracks(state);
    registerSequenceBindings(state);
    activeSequences.push_back(state);

    LOGD("Playing sequence %u ('%s'), loop=%d, speed=%.2f",
         sequenceIndex, (*sequences)[sequenceIndex].name.c_str(),
         loop ? 1 : 0, speed);
}

void AnimationPlayer::stop(uint32_t sequenceIndex) {
    for (auto& state : activeSequences) {
        if (state.sequenceIndex == sequenceIndex) {
            state.active = false;
            removeSequenceBindings(state);
            LOGD("Stopped sequence %u", sequenceIndex);
            return;
        }
    }
}

void AnimationPlayer::stopAll() {
    for (auto& state : activeSequences) {
        state.active = false;
        removeSequenceBindings(state);
    }
    LOGD("Stopped all sequences");
}

void AnimationPlayer::crossfade(uint32_t fromSeq, uint32_t toSeq, float duration) {
    // Start new sequence with blend weight 0
    play(toSeq, true, 1.0f);

    // Find and set blend weights
    for (auto& state : activeSequences) {
        if (state.sequenceIndex == toSeq) {
            state.blendWeight = 0.0f;
        }
        if (state.sequenceIndex == fromSeq) {
            state.blendWeight = 1.0f;
        }
    }

    // Store crossfade state for update() to ramp weights
    crossfading = true;
    crossfadeFromSeq = fromSeq;
    crossfadeToSeq = toSeq;
    crossfadeDuration = (duration > 0.0f) ? duration : 0.3f;
    crossfadeElapsed = 0.0f;

    LOGD("Crossfade from %u to %u over %.2fs", fromSeq, toSeq, crossfadeDuration);
}

void AnimationPlayer::buildTracks(SequenceState& state) {
    if (!sequences || state.sequenceIndex >= sequences->size()) return;

    const auto& seq = (*sequences)[state.sequenceIndex];
    state.tracks.clear();

    size_t resolved = 0;
    size_t unresolved = 0;
    size_t fallback = 0;
    size_t emptyTarget = 0;

    // Build tracks from controlled blocks. KF targets are matched by the
    // Node Name string resolved from the sequence's string palette; v405
    // rules StoreTargets does not write a bone index, so resolvedBoneIndex
    // stays -1 for .kf streams.
    for (const auto& cb : seq.controlledBlocks) {
        int boneIndex = cb.resolvedBoneIndex;
        const bool empty = (cb.nodeNameOffset == 0xFFFF) || cb.targetName.empty();
        if (boneIndex < 0 && !empty && skeleton) {
            boneIndex = skeleton->getBoneIndex(cb.targetName);
            if (boneIndex < 0 && cb.targetName == "Bip01") {
                // StoreTargets epilogue: an exact "Bip01" target falls back to
                // "Bip02" when the skeleton carries that node (v405).
                const int fallbackIndex = skeleton->getBoneIndex("Bip02");
                if (fallbackIndex >= 0) {
                    boneIndex = fallbackIndex;
                    ++fallback;
                }
            }
        }
        if (empty) {
            ++emptyTarget;
        } else if (boneIndex >= 0) {
            ++resolved;
        } else {
            ++unresolved;
        }

        BoneTrack track;
        track.boneIndex = boneIndex;
        track.priority = resolvePriorityByte(cb.priority, 0);

        // Use the clip's keyframes
        if (!cb.clip.keyframes.empty()) {
            track.keyframes = &cb.clip.keyframes;
        }

        if (track.boneIndex >= 0 && track.keyframes != nullptr) {
            state.tracks.push_back(track);
        }
    }

    LOGD("Built %zu tracks for sequence '%s' (targets resolved=%zu/%zu unresolved=%zu fallback=%zu empty=%zu)",
         state.tracks.size(), seq.name.c_str(), resolved, seq.controlledBlocks.size(),
         unresolved, fallback, emptyTarget);
}

int AnimationPlayer::findKeyIndex(const std::vector<NIFKeyframe>& keys, float time) {
    if (keys.empty()) return -1;
    if (keys.size() == 1) return 0;

    // Binary search for the key at or before 'time'
    int lo = 0, hi = static_cast<int>(keys.size()) - 1;

    if (time <= keys[0].time) return 0;
    if (time >= keys[hi].time) return hi - 1;

    while (lo < hi - 1) {
        int mid = (lo + hi) / 2;
        if (keys[mid].time <= time) {
            lo = mid;
        } else {
            hi = mid;
        }
    }
    return lo;
}

void AnimationPlayer::sampleTrack(const BoneTrack& track, float time,
                                    glm::vec3& outPos, glm::quat& outRot,
                                    float& outScale, uint8_t& outValidMask) const {
    outPos = glm::vec3(0.0f, 0.0f, 0.0f);
    outRot = glm::quat();
    outScale = 1.0f;
    outValidMask = 0x07;
    if (!track.keyframes || track.keyframes->empty()) {
        return;
    }

    const auto& keys = *track.keyframes;
    uint8_t mask = 0x07;

    if (keys.size() == 1) {
        mask = keys[0].validMask;
        outPos = glm::vec3(keys[0].translation.x, keys[0].translation.y,
                           keys[0].translation.z);
        outRot = glm::quat(keys[0].rotation.x, keys[0].rotation.y,
                           keys[0].rotation.z, keys[0].rotation.w);
        outScale = keys[0].scale;
    } else {
        int idx = findKeyIndex(keys, time);
        int nextIdx = std::min(idx + 1, static_cast<int>(keys.size()) - 1);

        if (idx == nextIdx) {
            mask = keys[idx].validMask;
            outPos = glm::vec3(keys[idx].translation.x, keys[idx].translation.y,
                               keys[idx].translation.z);
            outRot = glm::quat(keys[idx].rotation.x, keys[idx].rotation.y,
                               keys[idx].rotation.z, keys[idx].rotation.w);
            outScale = keys[idx].scale;
        } else {
            mask = keys[idx].validMask & keys[nextIdx].validMask;
            // Compute interpolation factor
            float t0 = keys[idx].time;
            float t1 = keys[nextIdx].time;
            float t = (t1 > t0) ? (time - t0) / (t1 - t0) : 0.0f;
            t = std::max(0.0f, std::min(1.0f, t));

            // Linear interpolation for position
            const auto& p0 = keys[idx].translation;
            const auto& p1 = keys[nextIdx].translation;
            outPos = glm::vec3(p0.x + (p1.x - p0.x) * t,
                               p0.y + (p1.y - p0.y) * t,
                               p0.z + (p1.z - p0.z) * t);

            // Slerp for rotation
            glm::quat q0(keys[idx].rotation.x, keys[idx].rotation.y,
                          keys[idx].rotation.z, keys[idx].rotation.w);
            glm::quat q1(keys[nextIdx].rotation.x, keys[nextIdx].rotation.y,
                          keys[nextIdx].rotation.z, keys[nextIdx].rotation.w);
            outRot = glm::slerp(q0, q1, t);

            // Linear interpolation for scale
            outScale = keys[idx].scale + (keys[nextIdx].scale - keys[idx].scale) * t;
        }
    }

    outValidMask = mask;
    if (!skeleton || track.boneIndex < 0 ||
        track.boneIndex >= skeleton->getBoneCount()) {
        return;
    }
    const Bone& bone = skeleton->getBone(track.boneIndex);
    if ((mask & 1u) == 0) outPos = bone.bindLocalTranslation;
    if ((mask & 2u) == 0) outRot = bone.bindLocalRotation;
    if ((mask & 4u) == 0) outScale = bone.bindLocalScale;
}

void AnimationPlayer::emitTextKeys(SequenceState& state,
                                     const NIFControllerSequence& seq,
                                     float oldTime, float newTime) {
    if (!textKeyCallback) return;

    for (const auto& tk : seq.textKeys) {
        float keyTime = tk.time;
        bool inRange;

        if (state.looping) {
            float duration = seq.stopTime - seq.startTime;
            if (duration <= 0.0f) continue;
            // Handle wrap-around
            inRange = (oldTime <= keyTime && keyTime <= newTime) ||
                      (newTime < oldTime && (keyTime >= oldTime || keyTime <= newTime));
        } else {
            inRange = (oldTime <= keyTime && keyTime <= newTime);
        }

        if (inRange && state.firedTextKeys.find(keyTime) == state.firedTextKeys.end()) {
            textKeyCallback(tk.value);
            emitTextKeyToEventBus(tk.value);  // Also emit to Imperial Weave EventBus
            state.firedTextKeys.insert(keyTime);
        }
    }

    // Prevent unbounded growth
    if (state.firedTextKeys.size() > 100) {
        state.firedTextKeys.clear();
    }
}

// ============================================================================
// Imperial Weave EventBus integration
// ============================================================================
void AnimationPlayer::emitTextKeyToEventBus(const std::string& key) {
    if (!eventBus) return;

    // Map text keys to combat events
    weave::Event event;
    event.time = globalTime;

    if (key == "attack_start") {
        event.type = "ANIM_ATTACK_START";
    } else if (key == "attack_hit" || key == "hit") {
        event.type = "ANIM_ATTACK_HIT";
    } else if (key == "attack_end") {
        event.type = "ANIM_ATTACK_END";
    } else if (key == "block_start") {
        event.type = "ANIM_BLOCK_START";
    } else if (key == "block_end") {
        event.type = "ANIM_BLOCK_END";
    } else if (key == "death_start") {
        event.type = "ANIM_DEATH_START";
    } else if (key == "equip_start") {
        event.type = "ANIM_EQUIP_START";
    } else if (key == "equip_end") {
        event.type = "ANIM_EQUIP_END";
    } else {
        // Generic animation event
        event.type = "ANIM_EVENT";
    }

    event.payload = key;
    eventBus->emit(event);
}

void AnimationPlayer::registerSequenceBindings(SequenceState& state) {
    state.blendBindings.clear();
    for (const auto& track : state.tracks) {
        if (track.boneIndex < 0 ||
            static_cast<size_t>(track.boneIndex) >= boneBlendTargets.size()) {
            continue;
        }
        BlendInterpolator& target = boneBlendTargets[static_cast<size_t>(track.boneIndex)];
        // Our manager owns each unit's phase (S7 writes it every frame); the
        // original flag initializer is unconfirmed (v1019 §5).
        target.flags |= kBlendFlagManagerControlled;

        TrackSource source;
        source.sequenceIndex = state.sequenceIndex;
        source.track = track;
        const int32_t sourceId = static_cast<int32_t>(trackSources.size());
        trackSources.push_back(source);

        const uint8_t unitIndex = target.addInterpolator(sourceId, 0.0f,
                                                         track.priority, 1.0f);
        if (unitIndex != kBlendNoUnit) {
            state.blendBindings.push_back(BlendBinding{&target, unitIndex});
        }
    }
}

void AnimationPlayer::removeSequenceBindings(SequenceState& state) {
    for (const auto& binding : state.blendBindings) {
        if (binding.target) {
            binding.target->removeInterpolator(binding.unitIndex);
        }
    }
    state.blendBindings.clear();
}

void AnimationPlayer::applyBlendedPose() {
    if (!skeleton) return;
    for (size_t boneIndex = 0; boneIndex < boneBlendTargets.size(); ++boneIndex) {
        BlendInterpolator& target = boneBlendTargets[boneIndex];
        if (target.interpCount == 0) continue;

        normalizeBlend(target);

        std::vector<BlendTransformSample> samples;
        std::vector<float> weights;
        for (const auto& unit : target.units) {
            if (unit.sourceId < 0) continue;
            if (!(unit.normalizedWeight > 0.0f)) continue;
            if (static_cast<size_t>(unit.sourceId) >= trackSources.size()) continue;
            const TrackSource& source = trackSources[static_cast<size_t>(unit.sourceId)];

            float evalTime = 0.0f;
            if ((target.flags & kBlendFlagManagerControlled) != 0) {
                evalTime = (target.interpCount == 1) ? target.singlePhase : unit.phase;
            } else {
                evalTime = unit.phase;
            }

            glm::vec3 pos;
            glm::quat rot;
            float scale;
            uint8_t validMask = 0x07;
            sampleTrack(source.track, evalTime, pos, rot, scale, validMask);
            BlendTransformSample sample;
            sample.translation = pos;
            sample.rotation = rot;
            sample.scale = scale;
            samples.push_back(sample);
            weights.push_back(unit.normalizedWeight);
        }
        if (samples.empty()) continue;

        const BlendTransformSample blended = composeBlendTransform(samples, weights);
        skeleton->setBoneLocalTransform(
            static_cast<int>(boneIndex),
            glm::trsMatrix(blended.translation, blended.rotation, blended.scale));
    }
}

void AnimationPlayer::update(float deltaTime) {
    if (!skeleton || !sequences) return;

    globalTime += deltaTime;

    // Advance crossfade if active — ramp blend weights linearly over duration
    if (crossfading && crossfadeDuration > 0.0f) {
        crossfadeElapsed += deltaTime;
        float t = (crossfadeElapsed >= crossfadeDuration) ? 1.0f
                                                           : (crossfadeElapsed / crossfadeDuration);
        for (auto& state : activeSequences) {
            if (state.sequenceIndex == crossfadeToSeq) {
                state.blendWeight = t;
            } else if (state.sequenceIndex == crossfadeFromSeq) {
                state.blendWeight = 1.0f - t;
            }
        }
        if (t >= 1.0f) {
            crossfading = false;
            // Stop the from sequence once transition completes
            stop(crossfadeFromSeq);
        }
    }

    std::vector<SequenceState*> finishedStates;

    // Update each active sequence
    for (auto& state : activeSequences) {
        if (!state.active) continue;

        const auto& seq = (*sequences)[state.sequenceIndex];
        float oldTime = state.currentTime;
        float newTime = oldTime + deltaTime * state.playbackSpeed;

        // Handle looping/clamping
        float duration = seq.stopTime - seq.startTime;
        if (duration <= 0.0f) continue;

        if (state.looping) {
            while (newTime >= seq.stopTime) {
                newTime -= duration;
                state.firedTextKeys.clear();
            }
            while (newTime < seq.startTime) {
                newTime += duration;
            }
        } else {
            if (newTime >= seq.stopTime) {
                newTime = seq.stopTime;
                state.active = false;
                finishedStates.push_back(&state);
            }
        }

        state.currentTime = newTime;
        LOGD("seq=%s time=%.4f", seq.name.c_str(), newTime);

        // Emit text key events
        emitTextKeys(state, seq, oldTime, newTime);

        // S7: propagate sequence weight * ramp (1.0 here; crossfade folds the
        // ramp into blendWeight), ease and phase to this sequence's units.
        propagateBlendWeights(state.blendBindings, state.blendWeight, 1.0f,
                              1.0f, newTime);
    }

    // S8 + S9: normalize all blend targets and apply the composed pose.
    applyBlendedPose();

    // Sequences that reached their stop time this frame contributed their
    // final pose; release their blend units after the frame.
    for (SequenceState* state : finishedStates) {
        if (state) removeSequenceBindings(*state);
    }

    // Update skeleton world transforms
    skeleton->update();

    // U1 log condition: report at least one bone's world transform delta from
    // its bind pose (identity skinning at bind). inverseBindMatrix is the
    // inverse of the bind world transform (setBindPose).
    for (const auto& state : activeSequences) {
        if (!state.active || state.tracks.empty()) continue;
        const int boneIndex = state.tracks.front().boneIndex;
        if (boneIndex < 0) continue;
        const auto& bone = skeleton->getBone(boneIndex);
        const glm::mat4 bindWorld = glm::inverse(bone.inverseBindMatrix);
        float maxDelta = 0.0f;
        for (int i = 0; i < 4; ++i) {
            for (int j = 0; j < 4; ++j) {
                const float d = std::fabs(bone.worldTransform[i][j] - bindWorld[i][j]);
                if (d > maxDelta) maxDelta = d;
            }
        }
        LOGD("bone=%s delta=%.4f", bone.name.c_str(), maxDelta);
        break;
    }
}

void AnimationPlayer::getBoneMatrices(std::vector<glm::mat4>& outMatrices) const {
    if (skeleton) {
        const auto& matrices = skeleton->getSkinningMatrices();
        outMatrices = matrices;
    }
}

bool AnimationPlayer::isPlaying(uint32_t sequenceIndex) const {
    for (const auto& state : activeSequences) {
        if (state.sequenceIndex == sequenceIndex && state.active) {
            return true;
        }
    }
    return false;
}

float AnimationPlayer::getCurrentTime(uint32_t sequenceIndex) const {
    for (const auto& state : activeSequences) {
        if (state.sequenceIndex == sequenceIndex) {
            return state.currentTime;
        }
    }
    return 0.0f;
}

int32_t AnimationPlayer::findSequenceByName(const std::string& name) const {
    if (!sequences) return -1;

    for (size_t i = 0; i < sequences->size(); i++) {
        if ((*sequences)[i].name == name) {
            return static_cast<int32_t>(i);
        }
    }

    // Try partial match (e.g., "idle" matches "Idle" or "idle_loop")
    std::string lowerName = name;
    std::transform(lowerName.begin(), lowerName.end(), lowerName.begin(), ::tolower);

    for (size_t i = 0; i < sequences->size(); i++) {
        std::string seqName = (*sequences)[i].name;
        std::transform(seqName.begin(), seqName.end(), seqName.begin(), ::tolower);

        if (seqName.find(lowerName) != std::string::npos) {
            return static_cast<int32_t>(i);
        }
    }

    return -1;
}

uint32_t AnimationPlayer::getSequenceCount() const {
    if (!sequences) return 0;
    return static_cast<uint32_t>(sequences->size());
}

} // namespace animation
