#pragma once

// Phase 30 Step 8: Animation Player
// Plays NiControllerSequence animations on a Skeleton

#include <vector>
#include <functional>
#include <string>
#include <set>
#include <glm/glm.hpp>
#include "../assets/nif_types.h"
#include "../engine/imperial_weave.h"
#include "animation_blend.h"

class Skeleton;

namespace animation {

// Pre-resolved animation track for fast sampling
struct BoneTrack {
    int32_t boneIndex = -1;  // Skeleton bone index (resolved at load time)

    // Keyframe data pointers (not owned)
    const std::vector<NIFKeyframe>* keyframes = nullptr;

    // Interpolation type
    enum InterpType : uint8_t { LINEAR, BEZIER, TCB } interpType = LINEAR;

    // ControlledBlock priority byte resolved at 0x6C6A50 (0xFF -> 0).
    uint8_t priority = 0;
};

// Per-sequence playback state
struct SequenceState {
    uint32_t sequenceIndex = 0;
    float currentTime = 0.0f;
    float playbackSpeed = 1.0f;
    bool looping = false;
    bool active = false;
    float blendWeight = 1.0f;

    // TextKey event tracking (per-sequence, per design feedback)
    float lastEmittedTime = -1.0f;
    std::set<float> firedTextKeys;

    // Pre-resolved bone tracks
    std::vector<BoneTrack> tracks;

    // S7/S8: this sequence's unit in each target's blend interpolator.
    std::vector<BlendBinding> blendBindings;
};

class AnimationPlayer {
public:
    using TextKeyCallback = std::function<void(const std::string&)>;

    AnimationPlayer();
    ~AnimationPlayer();

    // Initialize with skeleton and parsed animation data
    void initialize(Skeleton* skel,
                    const std::vector<NIFControllerSequence>* sequences);

    // Playback control
    void play(uint32_t sequenceIndex, bool loop = true, float speed = 1.0f);
    void stop(uint32_t sequenceIndex);
    void stopAll();
    void crossfade(uint32_t fromSeq, uint32_t toSeq, float duration);

    // Per-frame update
    void update(float deltaTime);

    // Get current bone matrices (output parameter to avoid heap allocation)
    void getBoneMatrices(std::vector<glm::mat4>& outMatrices) const;

    // Text key callback
    void setTextKeyCallback(TextKeyCallback cb) { textKeyCallback = cb; }

    // Imperial Weave EventBus integration
    void setEventBus(weave::EventBus* bus) { eventBus = bus; }
    void emitTextKeyToEventBus(const std::string& key);

    // Query
    bool isPlaying(uint32_t sequenceIndex) const;
    float getCurrentTime(uint32_t sequenceIndex) const;

    // Find sequence index by name (-1 if not found)
    int32_t findSequenceByName(const std::string& name) const;

    // Get sequence count
    uint32_t getSequenceCount() const;

    // Debug: animation state access for debug tools
    const std::vector<SequenceState>& getActiveSequences() const { return activeSequences; }
    void seekTo(uint32_t sequenceIndex, float t) {
        for (auto& s : activeSequences) {
            if (s.sequenceIndex == sequenceIndex) {
                s.currentTime = t;
                break;
            }
        }
    }
    void stepFrame(uint32_t sequenceIndex, int dir) {
        for (auto& s : activeSequences) {
            if (s.sequenceIndex == sequenceIndex) {
                s.currentTime += dir * 0.033f; // ~30fps frame
                break;
            }
        }
    }

private:
    Skeleton* skeleton = nullptr;
    const std::vector<NIFControllerSequence>* sequences = nullptr;
    std::vector<SequenceState> activeSequences;
    float globalTime = 0.0f;

    // S7/S8 per-bone blend targets (blend interpolators) and per-sequence
    // track sample sources. boneBlendTargets is sized in initialize() so the
    // BlendBinding pointers stay valid for the lifetime of the player.
    struct TrackSource {
        uint32_t sequenceIndex = 0;
        BoneTrack track;
    };
    std::vector<TrackSource> trackSources;
    std::vector<BlendInterpolator> boneBlendTargets;

    void registerSequenceBindings(SequenceState& state);
    void removeSequenceBindings(SequenceState& state);
    void applyBlendedPose();

    TextKeyCallback textKeyCallback;

    // Imperial Weave EventBus
    weave::EventBus* eventBus = nullptr;

    // Build bone tracks for a sequence
    void buildTracks(SequenceState& state);

    // Sample a single track at given time. A missing channel (validMask bit
    // clear, e.g. a compact B-spline track without translation) falls back to
    // the bone's rest local TRS so generic actor paths keep their bind value.
    void sampleTrack(const BoneTrack& track, float time,
                     glm::vec3& outPos, glm::quat& outRot, float& outScale,
                     uint8_t& outValidMask) const;

    // Emit text keys in time range
    void emitTextKeys(SequenceState& state, const NIFControllerSequence& seq,
                      float oldTime, float newTime);

    // Binary search for keyframe index
    static int findKeyIndex(const std::vector<NIFKeyframe>& keys, float time);

    // Crossfade state
    bool crossfading = false;
    uint32_t crossfadeFromSeq = 0;
    uint32_t crossfadeToSeq = 0;
    float crossfadeDuration = 0.0f;
    float crossfadeElapsed = 0.0f;
};

} // namespace animation
