// v1019 S7 / S8 — blend weight propagation, normalization and composition.

#include "animation_blend.h"
#include <algorithm>
#include <cmath>
#include <limits>

namespace animation {

namespace {

bool priorityGreater(uint8_t a, uint8_t b) {
    // 0x6CC9A6: cmp al, bl; jle (signed).
    return static_cast<int8_t>(a) > static_cast<int8_t>(b);
}

bool priorityLess(uint8_t a, uint8_t b) {
    return static_cast<int8_t>(a) < static_cast<int8_t>(b);
}

// 0x6CC900: two-unit normalization.
void normalizeTwoUnits(BlendInterpolator& target) {
    BlendUnit* first = nullptr;
    BlendUnit* second = nullptr;
    for (auto& unit : target.units) {
        if (unit.sourceId < 0) continue;
        if (!first) {
            first = &unit;
        } else {
            second = &unit;
            break;
        }
    }
    if (!first || !second) return;

    const float wFirst = first->weight * first->ease;
    const float wSecond = second->weight * second->ease;
    if (wFirst == 0.0f && wSecond == 0.0f) {
        first->normalizedWeight = 0.0f;
        second->normalizedWeight = 0.0f;
        return;
    }

    if (priorityGreater(first->priority, second->priority)) {
        // First has the higher priority (0x6CC9A6 al>bl branch).
        if (first->ease == 1.0f) {
            first->normalizedWeight = 1.0f;
            second->normalizedWeight = 0.0f;
        } else {
            const float scaledFirst = first->ease * wFirst;
            const float scaledSecond = (1.0f - first->ease) * wSecond;
            const float recip = 1.0f / (scaledSecond + scaledFirst);
            first->normalizedWeight = recip * scaledFirst;
            second->normalizedWeight = recip * scaledSecond;
        }
    } else if (priorityLess(first->priority, second->priority)) {
        // Second has the higher priority (0x6CC9FC first<second branch).
        if (second->ease == 1.0f) {
            first->normalizedWeight = 0.0f;
            second->normalizedWeight = 1.0f;
        } else {
            const float scaledFirst = (1.0f - second->ease) * wFirst;
            const float scaledSecond = second->ease * wSecond;
            const float recip = 1.0f / (scaledSecond + scaledFirst);
            first->normalizedWeight = recip * scaledFirst;
            second->normalizedWeight = recip * scaledSecond;
        }
    } else {
        // Equal priority.
        const float recip = 1.0f / (wSecond + wFirst);
        first->normalizedWeight = recip * wFirst;
        second->normalizedWeight = recip * wSecond;
    }

    if ((target.flags & kBlendFlagOnlyUseHighestWeight) != 0) {
        // 0x6CCA7D..0x6CCA92: ties keep the first unit.
        if (second->normalizedWeight <= first->normalizedWeight) {
            first->normalizedWeight = 1.0f;
            second->normalizedWeight = 0.0f;
        } else {
            first->normalizedWeight = 0.0f;
            second->normalizedWeight = 1.0f;
        }
        return;
    }

    if (target.threshold > 0.0f) {
        if (first->normalizedWeight < target.threshold) {
            first->normalizedWeight = 0.0f;
        }
        if (second->normalizedWeight < target.threshold) {
            second->normalizedWeight = 0.0f;
        }
        const float sum = first->normalizedWeight + second->normalizedWeight;
        if (sum <= 0.0f) {
            first->normalizedWeight = 0.0f;
            second->normalizedWeight = 0.0f;
        } else if (sum != 1.0f) {
            const float recip = 1.0f / sum;
            first->normalizedWeight *= recip;
            second->normalizedWeight *= recip;
        }
    }
}

}  // namespace

uint8_t BlendInterpolator::addInterpolator(int32_t sourceId, float weight,
                                           uint8_t priority, float ease) {
    // 0x6CC5D0..0x6CC5E4: find the first empty slot; capacity is always
    // allowed to grow here (no fixed pool is modeled).
    uint8_t slot = kBlendNoUnit;
    for (size_t i = 0; i < units.size(); ++i) {
        if (units[i].sourceId < 0) {
            slot = static_cast<uint8_t>(i);
            break;
        }
    }
    if (slot == kBlendNoUnit) {
        if (units.size() >= 255) return kBlendNoUnit;
        units.push_back(BlendUnit());
        slot = static_cast<uint8_t>(units.size() - 1);
    }

    BlendUnit& unit = units[slot];
    unit.sourceId = sourceId;
    // 0x6CC651: weight from arg2; 0x6CC655: priority; 0x6CC65F: ease from arg4.
    // At the 0x6C6A50 call site the pushed values are 1.0 (arg4), priority
    // (arg3), 0.0 (arg2) and the interpolator pointer (arg1), so a fresh unit
    // starts at weight=0.0f and ease=1.0f.
    unit.weight = weight;
    unit.normalizedWeight = 0.0f;
    unit.priority = priority;
    unit.ease = ease;
    unit.phase = 0.0f;

    // 0x6CC667..0x6CC67F: signed byte min/max priority update.
    if (static_cast<int8_t>(priority) > static_cast<int8_t>(minPriority)) {
        if (static_cast<int8_t>(priority) > static_cast<int8_t>(maxPriority)) {
            minPriority = maxPriority;
            maxPriority = priority;
        } else if (priority != maxPriority) {
            minPriority = priority;
        }
    }

    ++interpCount;
    if (interpCount == 1) {
        singleIndex = slot;
    } else {
        singleIndex = kBlendNoUnit;
        singlePhase = -FLT_MAX; // 0x6CC693 loads 0xA79F00 = -FLT_MAX
    }

    resetCache();
    return slot;
}

void BlendInterpolator::removeInterpolator(uint8_t unitIndex) {
    if (unitIndex >= units.size()) return;
    BlendUnit& removed = units[unitIndex];
    removed = BlendUnit();
    removed.normalizedWeight = 0.0f;
    removed.ease = 1.0f;

    interpCount = 0;
    singleIndex = kBlendNoUnit;
    minPriority = 0;
    maxPriority = 0;
    for (size_t i = 0; i < units.size(); ++i) {
        const BlendUnit& unit = units[i];
        if (unit.sourceId < 0) continue;
        if (interpCount == 0) {
            singleIndex = static_cast<uint8_t>(i);
            singlePhase = unit.phase;
        } else {
            singleIndex = kBlendNoUnit;
            singlePhase = -FLT_MAX;
        }
        ++interpCount;
        if (static_cast<int8_t>(unit.priority) > static_cast<int8_t>(minPriority)) {
            if (static_cast<int8_t>(unit.priority) > static_cast<int8_t>(maxPriority)) {
                minPriority = maxPriority;
                maxPriority = unit.priority;
            } else if (unit.priority != maxPriority) {
                minPriority = unit.priority;
            }
        }
    }
    if (interpCount == 0) singlePhase = 0.0f;
    resetCache();
}

void BlendInterpolator::resetCache() {
    sumHigh = -FLT_MAX;
    sumLow = -FLT_MAX;
    maxEase = -FLT_MAX;
    flags |= kBlendFlagRecalcRequested;
}

void propagateBlendWeights(const std::vector<BlendBinding>& bindings,
                           float sequenceWeight, float ramp, float ease,
                           float phase) {
    const float effectiveWeight = sequenceWeight * ramp;
    for (const auto& binding : bindings) {
        if (!binding.target) continue;
        BlendInterpolator& target = *binding.target;
        if (binding.unitIndex >= target.units.size()) continue;
        BlendUnit& unit = target.units[binding.unitIndex];
        if (unit.sourceId < 0) continue;

        // 0x6C6E07 / 0x6C6E4B: single-interpolator fast path skips weight,
        // ease and cache invalidation; only phase is stored (at +0x20).
        const bool singlePath =
            (target.interpCount == 1 && binding.unitIndex == target.singleIndex);

        if (!singlePath) {
            unit.weight = effectiveWeight;
            unit.ease = ease;
            target.resetCache();
        } else {
            target.singlePhase = phase;
        }
        if (!singlePath) {
            unit.phase = phase;
        }
    }
}

void normalizeBlend(BlendInterpolator& target) {
    // 0x6CD0F1: only recompute when bit2 is set, then clear it.
    if ((target.flags & kBlendFlagRecalcRequested) == 0) return;
    target.flags &= static_cast<uint8_t>(~kBlendFlagRecalcRequested);

    if (target.interpCount == 1) {
        if (target.singleIndex < target.units.size()) {
            target.units[target.singleIndex].normalizedWeight = 1.0f;
        }
        return;
    }
    if (target.interpCount == 2) {
        normalizeTwoUnits(target);
        return;
    }

    // 0x6CD126: recompute the cached sums when caches are invalid.
    if (target.sumHigh == -FLT_MAX) {
        target.sumHigh = 0.0f;
        target.sumLow = 0.0f;
        target.maxEase = 0.0f;
        int highCount = 0;
        for (const auto& unit : target.units) {
            if (unit.sourceId < 0) continue;
            const float w = unit.weight * unit.ease;
            if (unit.priority == target.maxPriority) {
                target.sumHigh += w;
                if (target.maxEase < unit.ease) target.maxEase = unit.ease;
                ++highCount;
            } else if (unit.priority == target.minPriority) {
                target.sumLow += w;
            }
        }
        // 0x6CD1B4: if 2+ high-priority units contribute, low group is cut.
        if (highCount > 1 && target.sumHigh != 0.0f) {
            target.sumLow = 0.0f;
        }
    }

    // 0x6CD1C6: denom = sumHigh*maxEase + (1-maxEase)*sumLow.
    const float lowFactor = 1.0f - target.maxEase;
    float denom = target.sumHigh * target.maxEase + lowFactor * target.sumLow;
    float recip = 0.0f;
    if (denom > 0.0f) {
        recip = 1.0f / denom;
    }

    // 0x6CD22C..0x6CD266: normalized weights.
    for (auto& unit : target.units) {
        if (unit.sourceId < 0) continue;
        if (unit.priority == target.maxPriority) {
            unit.normalizedWeight = unit.weight * target.maxEase * unit.ease * recip;
        } else if (unit.priority == target.minPriority && target.sumLow != 0.0f) {
            unit.normalizedWeight = unit.weight * lowFactor * unit.ease * recip;
        } else {
            unit.normalizedWeight = 0.0f;
        }
    }

    // 0x6CD279: threshold + renormalize.
    if (target.threshold > 0.0f) {
        float sum = 0.0f;
        for (auto& unit : target.units) {
            if (unit.sourceId < 0) continue;
            if (unit.normalizedWeight != 0.0f) {
                if (unit.normalizedWeight < target.threshold) {
                    unit.normalizedWeight = 0.0f;
                }
                sum += unit.normalizedWeight;
            }
        }
        if (sum != 1.0f) {
            const float scale = (sum > 0.0f) ? (1.0f / sum) : 0.0f;
            for (auto& unit : target.units) {
                if (unit.sourceId < 0) continue;
                if (unit.normalizedWeight != 0.0f) {
                    unit.normalizedWeight *= scale;
                }
            }
        }
    }

    // 0x6CD33E: OnlyUseHighestWeight — one unit to 1.0, all others 0.
    if ((target.flags & kBlendFlagOnlyUseHighestWeight) != 0) {
        float maxWeight = -1.0f; // 0xA30634 = -1.0f
        uint8_t best = kBlendNoUnit;
        for (size_t i = 0; i < target.units.size(); ++i) {
            if (target.units[i].sourceId < 0) continue;
            if (maxWeight < target.units[i].normalizedWeight) {
                maxWeight = target.units[i].normalizedWeight;
                best = static_cast<uint8_t>(i);
            }
            target.units[i].normalizedWeight = 0.0f;
        }
        if (best != kBlendNoUnit) {
            target.units[best].normalizedWeight = 1.0f;
        }
    }
}

BlendTransformSample composeBlendTransform(
    const std::vector<BlendTransformSample>& samples,
    const std::vector<float>& weights) {
    BlendTransformSample out;
    if (samples.empty() || samples.size() != weights.size()) return out;

    // 0x6CC3A0 interpCount==1 -> 0x6CBDF0: a single unit is passed through
    // unchanged (no re-normalization), matching the count==1 path.
    size_t positiveCount = 0;
    size_t singleIndex = 0;
    for (size_t i = 0; i < weights.size(); ++i) {
        if (weights[i] > 0.0f) {
            singleIndex = i;
            ++positiveCount;
        }
    }
    if (positiveCount == 1) return samples[singleIndex];
    if (positiveCount == 0) return out;

    float weightSum = 0.0f;
    glm::vec3 translation(0.0f, 0.0f, 0.0f);
    float scale = 0.0f;
    glm::quat rotAccum(0.0f, 0.0f, 0.0f, 0.0f);
    glm::quat reference = samples[0].rotation;
    bool haveReference = false;
    bool haveRotation = false;

    for (size_t i = 0; i < samples.size(); ++i) {
        const float w = weights[i];
        if (!(w > 0.0f)) continue; // original checks 0.0 < normalized
        if (!haveReference) {
            reference = samples[i].rotation;
            haveReference = true;
        }
        weightSum += w;
        translation += samples[i].translation * w;
        scale += samples[i].scale * w;

        glm::quat q = samples[i].rotation;
        // 0x6CC15B: hemisphere flip when dot < 0 before accumulating.
        if (glm::dot(reference, q) < 0.0f) {
            q = glm::quat(-q.x, -q.y, -q.z, -q.w);
        }
        rotAccum.x += q.x * w;
        rotAccum.y += q.y * w;
        rotAccum.z += q.z * w;
        rotAccum.w += q.w * w;
        haveRotation = true;
    }

    if (weightSum <= 0.0f) return out;

    out.translation = translation / weightSum;
    out.scale = scale / weightSum;
    if (haveRotation) {
        out.rotation = glm::normalize(rotAccum);
    }
    return out;
}

float composeBlendFloat(const std::vector<float>& values,
                        const std::vector<float>& weights) {
    if (values.empty() || values.size() != weights.size()) return 0.0f;
    float weightSum = 0.0f;
    float accum = 0.0f;
    for (size_t i = 0; i < values.size(); ++i) {
        const float w = weights[i];
        if (!(w > 0.0f)) continue;
        weightSum += w;
        accum += values[i] * w;
    }
    if (weightSum <= 0.0f) return 0.0f;
    return accum / weightSum;
}

}  // namespace animation
