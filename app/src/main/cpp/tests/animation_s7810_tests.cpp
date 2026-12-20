// v1019 S7 / S8 / S10 host tests.
//
// S7: sequence weight * ramp / ease / phase propagation and cache invalidation
//     (0x6C6DC0).
// S8: AddInterpolator, normalization (0x6CD0F0 / 0x6CC900), threshold,
//     OnlyUseHighestWeight and Transform/Float composition (0x6CBEE0).
// S10: action time getter (0x51AE20), slot action-index polling (0x476D10),
//     Sound/Enum interval dispatch (0x51AF70) and root motion speed (0x4723A0).
//
// These tests use synthetic tables so they never skip for lack of real data.

#include "animation_s7810_tests.h"

#include "../animation/animation_blend.h"
#include "../animation/animation_actor_events.h"

#include <cfloat>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <limits>

namespace {

bool near(float a, float b, float eps = 1e-5f) {
    return std::fabs(a - b) <= eps;
}

bool quatNear(const glm::quat& a, const glm::quat& b, float eps = 1e-4f) {
    return std::fabs(a.x - b.x) <= eps && std::fabs(a.y - b.y) <= eps &&
           std::fabs(a.z - b.z) <= eps && std::fabs(a.w - b.w) <= eps &&
           std::fabs(std::sqrt(a.x * a.x + a.y * a.y + a.z * a.z + a.w * a.w) - 1.0f) <= eps;
}

struct CapturedEvent {
    float time;
    uint8_t kind;
    uint32_t id;
    uint32_t valueBits;
    bool sound;
};

}  // namespace

void AnimationS7810Tests::record(const std::string& name, bool passed,
                                 const std::string& msg) {
    results.push_back({name, passed, msg});
    std::printf("[%s] %s %s\n", passed ? "PASS" : "FAIL", name.c_str(), msg.c_str());
}

int AnimationS7810Tests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int AnimationS7810Tests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) ++n;
    return n;
}

std::string AnimationS7810Tests::getSummary() const {
    std::string out = "Animation S7/S8/S10 Test Results\n"
                      "Total: " + std::to_string(results.size()) +
                      " | Pass: " + std::to_string(getPassCount()) +
                      " | Fail: " + std::to_string(getFailCount());
    for (const auto& r : results) {
        if (!r.passed) {
            out += "\nFAILED: " + r.name;
            if (!r.message.empty()) out += " (" + r.message + ")";
        }
    }
    return out;
}

bool AnimationS7810Tests::runAllTests() {
    using namespace animation;
    results.clear();

    // ---------------------------------------------------------------- S7
    {
        BlendInterpolator target;
        const uint8_t u0 = target.addInterpolator(1, 0.0f, 10, 1.0f);
        const uint8_t u1 = target.addInterpolator(2, 0.0f, 20, 1.0f);
        target.sumHigh = 7.0f;
        target.sumLow = 8.0f;
        target.maxEase = 9.0f;
        std::vector<BlendBinding> bindings = {
            BlendBinding{&target, u0}, BlendBinding{&target, u1}};
        propagateBlendWeights(bindings, 0.4f, 0.5f, 0.75f, 1.25f);
        bool ok = u0 != kBlendNoUnit && u1 != kBlendNoUnit;
        for (uint8_t u : {u0, u1}) {
            const BlendUnit& unit = target.units[u];
            ok = ok && near(unit.weight, 0.2f) && near(unit.ease, 0.75f) &&
                 near(unit.phase, 1.25f);
        }
        ok = ok && target.sumHigh == -FLT_MAX && target.sumLow == -FLT_MAX &&
             target.maxEase == -FLT_MAX &&
             (target.flags & kBlendFlagRecalcRequested) != 0 &&
             (target.flags & kBlendFlagManagerControlled) == 0;
        record("S7_PropagateWeightTimesRampAndPhase", ok,
               "weight=" + std::to_string(target.units[u0].weight) +
               " ease=" + std::to_string(target.units[u0].ease) +
               " phase=" + std::to_string(target.units[u0].phase));
    }
    {
        // 0x6C6E07/0x6C6E4B single-interpolator fast path: only singlePhase is
        // written; weight/ease and the cache flag stay untouched.
        BlendInterpolator target;
        const uint8_t u0 = target.addInterpolator(1, 0.25f, 5, 0.5f);
        target.units[u0].phase = 0.125f;
        target.flags &= static_cast<uint8_t>(~kBlendFlagRecalcRequested);
        std::vector<BlendBinding> bindings = {BlendBinding{&target, u0}};
        propagateBlendWeights(bindings, 0.9f, 0.5f, 0.8f, 2.5f);
        const BlendUnit& unit = target.units[u0];
        const bool ok = near(unit.weight, 0.25f) && near(unit.ease, 0.5f) &&
                        near(unit.phase, 0.125f) && near(target.singlePhase, 2.5f) &&
                        (target.flags & kBlendFlagRecalcRequested) == 0;
        record("S7_SinglePathStoresPhaseOnly", ok,
               "weight=" + std::to_string(unit.weight) +
               " ease=" + std::to_string(unit.ease) +
               " singlePhase=" + std::to_string(target.singlePhase));
    }

    // ---------------------------------------------------------------- S8
    {
        BlendInterpolator target;
        const uint8_t u0 = target.addInterpolator(1, 0.0f, 20, 1.0f);
        bool ok = u0 == 0 && near(target.units[0].weight, 0.0f) &&
                  near(target.units[0].ease, 1.0f) && target.interpCount == 1 &&
                  target.singleIndex == 0 && target.maxPriority == 20 &&
                  target.minPriority == 0 &&
                  (target.flags & kBlendFlagRecalcRequested) != 0 &&
                  target.sumHigh == -FLT_MAX && target.sumLow == -FLT_MAX &&
                  target.maxEase == -FLT_MAX;
        const uint8_t u1 = target.addInterpolator(2, 0.0f, 20, 1.0f);
        ok = ok && u1 == 1 && target.interpCount == 2 &&
             target.singleIndex == kBlendNoUnit && target.singlePhase == -FLT_MAX &&
             target.maxPriority == 20 && target.minPriority == 0;
        const uint8_t u2 = target.addInterpolator(3, 0.0f, 10, 1.0f);
        ok = ok && u2 == 2 && target.interpCount == 3 &&
             target.minPriority == 10 && target.maxPriority == 20;
        // One slot removal keeps the other bindings' indices stable.
        target.removeInterpolator(u1);
        ok = ok && target.interpCount == 2 && target.units[1].sourceId == -1 &&
             target.units[u0].sourceId == 1 && target.units[u2].sourceId == 3;
        const uint8_t reused = target.addInterpolator(4, 0.0f, 10, 1.0f);
        ok = ok && reused == u1 && target.interpCount == 3;
        ok = ok && resolvePriorityByte(0xFF) == 0 &&
             resolvePriorityByte(0x14) == 0x14;
        record("S8_AddRemoveInterpolatorSlotsAndPriority", ok,
               "reused=" + std::to_string(reused) +
               " count=" + std::to_string(target.interpCount));
    }
    {
        BlendInterpolator target;
        const uint8_t u0 = target.addInterpolator(1, 0.0f, 10, 1.0f);
        std::vector<BlendBinding> bindings = {BlendBinding{&target, u0}};
        propagateBlendWeights(bindings, 0.3f, 0.2f, 0.5f, 1.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[u0].normalizedWeight, 1.0f) &&
                        (target.flags & kBlendFlagRecalcRequested) == 0;
        record("S8_NormalizeSingleUnit", ok,
               "normalized=" + std::to_string(target.units[u0].normalizedWeight));
    }
    {
        BlendInterpolator target;
        const uint8_t u0 = target.addInterpolator(1, 0.0f, 10, 1.0f);
        const uint8_t u1 = target.addInterpolator(2, 0.0f, 10, 1.0f);
        propagateBlendWeights({BlendBinding{&target, u0}}, 3.0f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, u1}}, 1.0f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[u0].normalizedWeight, 0.75f) &&
                        near(target.units[u1].normalizedWeight, 0.25f);
        record("S8_NormalizeTwoEqualPriority", ok,
               "n0=" + std::to_string(target.units[u0].normalizedWeight) +
               " n1=" + std::to_string(target.units[u1].normalizedWeight));
    }
    {
        BlendInterpolator target;
        const uint8_t high = target.addInterpolator(1, 0.0f, 20, 1.0f);
        const uint8_t low = target.addInterpolator(2, 0.0f, 15, 1.0f);
        propagateBlendWeights({BlendBinding{&target, high}}, 1.0f, 1.0f, 0.5f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, low}}, 1.0f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[high].normalizedWeight, 1.0f / 3.0f) &&
                        near(target.units[low].normalizedWeight, 2.0f / 3.0f);
        record("S8_NormalizeTwoHigherFirstPriorityEase", ok,
               "high=" + std::to_string(target.units[high].normalizedWeight) +
               " low=" + std::to_string(target.units[low].normalizedWeight));
    }
    {
        BlendInterpolator target;
        const uint8_t first = target.addInterpolator(1, 0.0f, 10, 1.0f);
        const uint8_t second = target.addInterpolator(2, 0.0f, 20, 1.0f);
        propagateBlendWeights({BlendBinding{&target, first}}, 1.0f, 1.0f, 0.5f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, second}}, 1.0f, 1.0f, 0.5f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[first].normalizedWeight, 0.5f) &&
                        near(target.units[second].normalizedWeight, 0.5f);
        record("S8_NormalizeTwoSecondHigherPriorityEase", ok,
               "first=" + std::to_string(target.units[first].normalizedWeight) +
               " second=" + std::to_string(target.units[second].normalizedWeight));
    }
    {
        BlendInterpolator target;
        const uint8_t u0 = target.addInterpolator(1, 0.0f, 10, 1.0f);
        const uint8_t u1 = target.addInterpolator(2, 0.0f, 10, 1.0f);
        target.flags |= kBlendFlagOnlyUseHighestWeight;
        propagateBlendWeights({BlendBinding{&target, u0}}, 3.0f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, u1}}, 1.0f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[u0].normalizedWeight, 1.0f) &&
                        near(target.units[u1].normalizedWeight, 0.0f);
        record("S8_NormalizeTwoOnlyHighestWeight", ok,
               "n0=" + std::to_string(target.units[u0].normalizedWeight) +
               " n1=" + std::to_string(target.units[u1].normalizedWeight));
    }
    {
        // >=3 units: two high-priority contributors suppress the low group;
        // a middle-priority unit gets normalized 0.
        BlendInterpolator target;
        const uint8_t a = target.addInterpolator(1, 0.0f, 20, 1.0f);
        const uint8_t b = target.addInterpolator(2, 0.0f, 20, 1.0f);
        const uint8_t mid = target.addInterpolator(3, 0.0f, 0, 1.0f);
        const uint8_t low = target.addInterpolator(4, 0.0f, 15, 1.0f);
        propagateBlendWeights({BlendBinding{&target, a}}, 2.0f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, b}}, 1.0f, 1.0f, 0.5f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, mid}}, 7.0f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, low}}, 4.0f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[a].normalizedWeight, 0.8f) &&
                        near(target.units[b].normalizedWeight, 0.2f) &&
                        near(target.units[mid].normalizedWeight, 0.0f) &&
                        near(target.units[low].normalizedWeight, 0.0f) &&
                        near(target.sumLow, 0.0f);
        record("S8_NormalizeMultiHighSuppressesLow", ok,
               "a=" + std::to_string(target.units[a].normalizedWeight) +
               " b=" + std::to_string(target.units[b].normalizedWeight) +
               " mid=" + std::to_string(target.units[mid].normalizedWeight) +
               " low=" + std::to_string(target.units[low].normalizedWeight));
    }
    {
        // >=3 path with a single high-priority unit: low group contributes
        // with (1 - maxEase).
        BlendInterpolator target;
        const uint8_t high = target.addInterpolator(1, 0.0f, 20, 1.0f);
        const uint8_t low = target.addInterpolator(2, 0.0f, 15, 1.0f);
        const uint8_t mid = target.addInterpolator(3, 0.0f, 5, 1.0f);
        propagateBlendWeights({BlendBinding{&target, high}}, 2.0f, 1.0f, 0.5f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, low}}, 2.0f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, mid}}, 9.0f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[high].normalizedWeight, 1.0f / 3.0f) &&
                        near(target.units[low].normalizedWeight, 2.0f / 3.0f) &&
                        near(target.units[mid].normalizedWeight, 0.0f);
        record("S8_NormalizeMultiLowContributes", ok,
               "high=" + std::to_string(target.units[high].normalizedWeight) +
               " low=" + std::to_string(target.units[low].normalizedWeight) +
               " mid=" + std::to_string(target.units[mid].normalizedWeight));
    }
    {
        BlendInterpolator target;
        const uint8_t a = target.addInterpolator(1, 0.0f, 10, 1.0f);
        const uint8_t b = target.addInterpolator(2, 0.0f, 10, 1.0f);
        const uint8_t c = target.addInterpolator(3, 0.0f, 10, 1.0f);
        target.threshold = 0.05f;
        propagateBlendWeights({BlendBinding{&target, a}}, 0.02f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, b}}, 0.08f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, c}}, 0.90f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[a].normalizedWeight, 0.0f) &&
                        near(target.units[b].normalizedWeight, 0.08f / 0.98f) &&
                        near(target.units[c].normalizedWeight, 0.90f / 0.98f);
        record("S8_NormalizeThresholdRenormalize", ok,
               "a=" + std::to_string(target.units[a].normalizedWeight) +
               " b=" + std::to_string(target.units[b].normalizedWeight) +
               " c=" + std::to_string(target.units[c].normalizedWeight));
    }
    {
        BlendInterpolator target;
        const uint8_t a = target.addInterpolator(1, 0.0f, 10, 1.0f);
        const uint8_t b = target.addInterpolator(2, 0.0f, 10, 1.0f);
        const uint8_t c = target.addInterpolator(3, 0.0f, 10, 1.0f);
        target.flags |= kBlendFlagOnlyUseHighestWeight;
        propagateBlendWeights({BlendBinding{&target, a}}, 0.1f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, b}}, 0.5f, 1.0f, 1.0f, 0.0f);
        propagateBlendWeights({BlendBinding{&target, c}}, 0.4f, 1.0f, 1.0f, 0.0f);
        normalizeBlend(target);
        const bool ok = near(target.units[a].normalizedWeight, 0.0f) &&
                        near(target.units[b].normalizedWeight, 1.0f) &&
                        near(target.units[c].normalizedWeight, 0.0f);
        record("S8_NormalizeMultiOnlyHighestWeight", ok,
               "a=" + std::to_string(target.units[a].normalizedWeight) +
               " b=" + std::to_string(target.units[b].normalizedWeight) +
               " c=" + std::to_string(target.units[c].normalizedWeight));
    }
    {
        BlendTransformSample s0;
        s0.translation = glm::vec3(0.0f, 2.0f, 4.0f);
        s0.scale = 2.0f;
        BlendTransformSample s1;
        s1.translation = glm::vec3(4.0f, 6.0f, 8.0f);
        s1.scale = 4.0f;
        s1.rotation = glm::quat(-s0.rotation.x, -s0.rotation.y, -s0.rotation.z,
                                -s0.rotation.w); // opposite hemisphere
        std::vector<BlendTransformSample> samples = {s0, s1};
        std::vector<float> weights = {0.25f, 0.75f};
        const BlendTransformSample out = composeBlendTransform(samples, weights);
        const bool ok = near(out.translation.x, 3.0f) &&
                        near(out.translation.y, 5.0f) &&
                        near(out.translation.z, 7.0f) && near(out.scale, 3.5f) &&
                        quatNear(out.rotation, glm::quat());
        const float f = composeBlendFloat(std::vector<float>{10.0f, -10.0f},
                                          std::vector<float>{0.25f, 0.75f});
        const bool okFloat = near(f, -5.0f);
        record("S8_ComposeTransformAndFloat", ok && okFloat,
               "trans=(" + std::to_string(out.translation.x) + "," +
               std::to_string(out.translation.y) + "," +
               std::to_string(out.translation.z) + ") scale=" +
               std::to_string(out.scale) + " float=" + std::to_string(f));
    }

    // --------------------------------------------------------------- S10
    {
        ActionTimeTable table;
        table.times = {0.0f, 0.5f, 1.25f,
                       std::numeric_limits<float>::quiet_NaN()};
        const bool ok = near(table.get(0), 0.0f) && near(table.get(1), 0.5f) &&
                        near(table.get(2), 1.25f) && near(table.get(3), 0.0f) &&
                        near(table.get(-1), 0.0f) && near(table.get(4), 0.0f) &&
                        table.count() == 4;
        record("S10_ActionTimeGetterBoundsAndNaN", ok,
               "count=" + std::to_string(table.count()) +
               " get(2)=" + std::to_string(table.get(2)) +
               " nan=" + std::to_string(table.get(3)));
    }
    {
        ActionTimeTable table;
        table.times = {0.1f, 1.0f, 2.0f, 3.0f, 4.0f};
        bool ok = true;
        const AnimCategory cats[] = {
            AnimCategory::Category0, AnimCategory::Category1,
            AnimCategory::Category2, AnimCategory::Category3,
            AnimCategory::Category5, AnimCategory::Category6,
            AnimCategory::Category4, AnimCategory::Category7};
        for (AnimCategory cat : cats) {
            const int c = static_cast<int>(cat);
            const int terminal = (c == 0 || c == 1) ? 1 : (c == 4 ? 3 : (c == 7 ? 4 : 2));
            SlotActionState state;
            ok = ok && state.actionIndex == 0;
            ok = ok && !state.update(cat, table, 0.05f) && state.actionIndex == 0;
            // Step through each action time and verify the index advances one
            // step and the terminal time raises the transition-due flag.
            for (int step = 1; step <= terminal; ++step) {
                const bool done = state.update(cat, table, table.get(step) + 0.01f);
                ok = ok && state.actionIndex == step && done == (step == terminal);
            }
        }
        record("S10_SlotActionIndexProgressAndDue", ok,
               "cats=8 terminalActions=1/2/3/4");
    }
    {
        SoundEnumTable table;
        SoundEnumEntry e0;
        e0.time = 0.1f; e0.kind = 0; e0.id = 11;
        SoundEnumEntry e1;
        e1.time = 0.5f; e1.kind = 9; e1.id = 22;
        SoundEnumEntry e2;
        e2.time = 1.0f; e2.kind = 4; e2.id = 33; e2.setValueFloat(1.0f);
        table.entries = {e0, e1, e2};
        std::vector<CapturedEvent> events;
        auto capture = [&events](const ActorEvent& e) {
            events.push_back({e.time, e.kind, e.id, e.valueBits, e.sound});
        };
        table.update(0.0f, 0.1f, capture); // t == cur fires
        const bool firstOnly = events.size() == 1 && events[0].id == 11;
        events.clear();
        table.update(0.1f, 0.5f, capture); // t == prev skipped, t == cur fires
        const bool prevExcluded = events.size() == 1 && events[0].id == 22 &&
                                  events[0].kind == 9 && !events[0].sound;
        events.clear();
        table.update(0.5f, 1.2f, capture);
        float capturedValue = 0.0f;
        if (events.size() == 1) {
            std::memcpy(&capturedValue, &events[0].valueBits, sizeof(capturedValue));
        }
        const bool soundFlag = events.size() == 1 && events[0].id == 33 &&
                               events[0].sound && near(capturedValue, 1.0f);
        record("S10_SoundEnumIntervalAndPayload",
               firstOnly && prevExcluded && soundFlag,
               "events=" + std::to_string(events.size()) +
               " prevExcluded=" + (prevExcluded ? "1" : "0"));
    }
    {
        SoundEnumTable table;
        SoundEnumEntry wrapEnd;
        wrapEnd.time = 0.95f; wrapEnd.kind = 1; wrapEnd.id = 95;
        SoundEnumEntry wrapStart;
        wrapStart.time = 0.1f; wrapStart.kind = 2; wrapStart.id = 10;
        SoundEnumEntry middle;
        middle.time = 0.5f; middle.kind = 3; middle.id = 50;
        table.entries = {wrapEnd, wrapStart, middle};
        std::vector<CapturedEvent> events;
        table.update(0.9f, 0.2f, [&events](const ActorEvent& e) {
            events.push_back({e.time, e.kind, e.id, e.valueBits, e.sound});
        });
        const bool ok = events.size() == 2 && events[0].id == 95 &&
                        events[1].id == 10;
        record("S10_SoundEnumIntervalWrap", ok,
               "events=" + std::to_string(events.size()));
    }
    {
        const float single = computeRootMotionSpeed(0.5f, 3.0f);
        const float expected = 0.5f * 3.0f * kRootMotionSpeedScale;
        const float secondary =
            computeRootMotionSpeedWithSecondary(0.5f, 3.0f, true, 2.0f, 4.0f);
        const float noSecondary =
            computeRootMotionSpeedWithSecondary(0.5f, 3.0f, false, 2.0f, 4.0f);
        const bool ok = near(single, expected, 1e-2f) &&
                        near(noSecondary, single, 1e-2f) &&
                        near(secondary, 2.0f * 4.0f * kRootMotionSpeedScale, 1e-2f) &&
                        secondary > single;
        record("S10_RootMotionSpeedFromActorSpeed", ok,
               "single=" + std::to_string(single) +
               " secondary=" + std::to_string(secondary));
    }

    return getFailCount() == 0;
}
