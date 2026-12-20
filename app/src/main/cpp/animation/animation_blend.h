#pragma once

// v1019 S7 / S8 — blend weight propagation and normalization/composition.
//
// S7 (0x6C6DC0): propagate sequence weight * ramp, ease and phase into every
// blend unit and invalidate the interpolator cache.
// S8 (0x6CC5C0 AddInterpolator, 0x6CD0F0 normalize, 0x6CC900 two-unit
// normalize, 0x6CC3A0/0x6CBEE0 evaluate+compose): produce normalized weights
// and blend Transform / Float results.
//
// The layout mirrors the runtime fields cited by v1011 §3 and v1019 §2:
//   blend interpolator +0x0C flags (bit0 ManagerControlled, bit1
//   OnlyUseHighestWeight, bit2 recalc requested), +0x0E interp count,
//   +0x0F single index, +0x10 max priority, +0x11 min priority,
//   +0x1C threshold, +0x20 single phase, +0x24/+0x28/+0x2C caches;
//   unit array +0x14 stride 0x18: source +0, weight +4, normalized +8,
//   priority +0xC, ease +0x10, phase +0x14.
//
// v1019 §5 keeps the initializers of flags bit0/1/2, threshold +0x1C and the
// KF priority byte mapping open. The defaults here are flags=0, threshold=0;
// AddInterpolator receives the already resolved priority byte (0xFF -> 0 is
// resolved by resolvePriorityByte at the 0x6C6A50 call site).

#include <cfloat>
#include <cstdint>
#include <vector>
#include <glm/glm.hpp>

namespace animation {

constexpr uint8_t kBlendNoUnit = 0xFF;

enum BlendFlags : uint8_t {
    kBlendFlagManagerControlled = 0x01,    // bit0: evaluate unit.phase/singlePhase
    kBlendFlagOnlyUseHighestWeight = 0x02, // bit1: keep only max normalized unit
    kBlendFlagRecalcRequested = 0x04,      // bit2: normalized weights dirty
};

struct BlendUnit {
    int32_t sourceId = -1;          // per-sequence target interpolator id (-1 = empty)
    float weight = 0.0f;            // +4
    float normalizedWeight = 0.0f;  // +8
    uint8_t priority = 0;           // +0xC
    float ease = 1.0f;              // +0x10
    float phase = 0.0f;             // +0x14
};

class BlendInterpolator {
public:
    uint8_t flags = 0;             // +0x0C
    uint8_t interpCount = 0;       // +0x0E
    uint8_t singleIndex = kBlendNoUnit; // +0x0F
    uint8_t maxPriority = 0;       // +0x10
    uint8_t minPriority = 0;       // +0x11
    float threshold = 0.0f;        // +0x1C
    float singlePhase = 0.0f;      // +0x20
    float sumHigh = -FLT_MAX;      // +0x24 cache
    float sumLow = -FLT_MAX;       // +0x28 cache
    float maxEase = -FLT_MAX;      // +0x2C cache
    std::vector<BlendUnit> units;

    // 0x6CC5C0 AddInterpolator. Returns the unit slot or kBlendNoUnit.
    uint8_t addInterpolator(int32_t sourceId, float weight, uint8_t priority, float ease);

    // Removal of an active sequence's unit (the 0x6C6ABE loop calls the target
    // vtable +0x9C). Slot indices stay stable so other bindings remain valid.
    void removeInterpolator(uint8_t unitIndex);

    // Cache +0x24/+0x28/+0x2C = -FLT_MAX and flags bit2 set.
    void resetCache();
};

// One binding of an active sequence to a target's blend unit (array +0x14,
// entries stride 0x10: target at +8, unit index byte at +0xC).
struct BlendBinding {
    BlendInterpolator* target = nullptr;
    uint8_t unitIndex = kBlendNoUnit;
};

// 0x6C6A50: ControlledBlock priority 0xFF selects the caller default (0 in
// the FUN_00470B20 path, v1011 §3.1).
inline uint8_t resolvePriorityByte(uint8_t priorityByte, uint8_t defaultValue = 0) {
    return priorityByte == 0xFF ? defaultValue : priorityByte;
}

// S7 (0x6C6DC0): for every binding store
//   unit.weight = sequenceWeight * ramp, unit.ease = ease, phase.
// The single-interpolator fast path (interpCount==1 and unit==singleIndex)
// only stores singlePhase and leaves weight/ease/cache untouched, exactly as
// the 0x6C6E07/0x6C6E4B guards do.
void propagateBlendWeights(const std::vector<BlendBinding>& bindings,
                           float sequenceWeight, float ramp, float ease,
                           float phase);

// S8 normalization (0x6CD0F0; count==2 -> 0x6CC900).
void normalizeBlend(BlendInterpolator& target);

// S8 composition (0x6CBEE0): hemisphere-aligned weighted transform blend.
// weights are the unit.normalizedWeight values (caller keeps only > 0).
struct BlendTransformSample {
    glm::vec3 translation{0.0f};
    glm::quat rotation{glm::quat()};
    float scale = 1.0f;
};

BlendTransformSample composeBlendTransform(
    const std::vector<BlendTransformSample>& samples,
    const std::vector<float>& weights);

// Float channel counterpart (morph/Float interpolator units).
float composeBlendFloat(const std::vector<float>& values,
                        const std::vector<float>& weights);

}  // namespace animation
