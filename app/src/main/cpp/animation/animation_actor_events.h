#pragma once

// v1019 S10 — actor-side animation events.
//
// Input: action time table (TESAnimGroup +0xC count / +0x10 array), compiled
// Sound:/Enum: table (+0x24 count / +0x28 array), slot local time.
// Output: slot action index (+0x48) / transition-due signal, Sound/Enum event
// firing, and root motion speed scaled by the actor speed (+0xBC).
//
// S2 (TESAnimGroup name matching / text-key compilation) and S3/S4
// (AnimController registration / 5-slot pending state) are out of this
// stage's scope: their outputs enter here as plain tables and slot times.

#include <cstdint>
#include <functional>
#include <vector>

namespace animation {

// 0x51AE20 action time getter. Out-of-range or NaN returns 0 (the original
// also logs a message; the value contract is preserved here).
struct ActionTimeTable {
    std::vector<float> times; // TESAnimGroup +0x10 array, count +0x0C

    float get(int actionIndex) const;
    int count() const { return static_cast<int>(times.size()); }
};

// One entry of the Sound:/Enum: table (16 B: time +0, kind byte +4,
// id/payload +8, value/flags +0xC).
struct SoundEnumEntry {
    float time = 0.0f;
    uint8_t kind = 0;
    uint32_t id = 0;
    uint32_t valueBits = 0; // +0xC: 0 means non-sound branch; otherwise sound entry

    float valueFloat() const;
    void setValueFloat(float value);
    bool isSoundEntry() const { return valueBits != 0; }
};

struct ActorEvent {
    float time = 0.0f;
    uint8_t kind = 0;
    uint32_t id = 0;
    uint32_t valueBits = 0;
    bool sound = false; // entry.valueBits != 0
    float valueFloat() const;
};

// 0x51AF70 Sound/Enum event dispatch.
struct SoundEnumTable {
    std::vector<SoundEnumEntry> entries; // TESAnimGroup +0x28 array, count +0x24

    // Fires every entry in (previousTime, currentTime], or on a wrap
    // (currentTime < previousTime) in (previousTime, +inf) U (-inf, currentTime].
    // The exact interval is the 0x51AF70 compare at 0x51AF9?:
    //   prev < t <= cur          when cur >= prev
    //   prev < t || t <= cur     when cur < prev
    void update(float previousTime, float currentTime,
                const std::function<void(const ActorEvent&)>& onEvent) const;
};

// 43-table category +0x0C values consumed by 0x476D10's jump table. Only the
// branches that advance the slot action index are modeled here; S4 owns the
// pending sequence swap itself.
enum class AnimCategory : uint8_t {
    Category0 = 0,
    Category1 = 1,
    Category2 = 2,
    Category3 = 3,
    Category4 = 4,
    Category5 = 5,
    Category6 = 6,
    Category7 = 7,
};

struct SlotActionState {
    int actionIndex = 0; // +0x48 per slot (normalized to 0..4 by S4)

    // 0x476D10 action-time polling:
    //   cat 0/1     : action 0 -> 1 when slotTime > actionTime(0); done at (1)
    //   cat 2/3/5/6 : action n -> n+1 (n<2) when slotTime > actionTime(n+1); done at (2)
    //   cat 4       : action n -> n+1 (n<3) when slotTime > actionTime(n+1); done at (3)
    //   cat 7       : action n -> n+1 (n<4) when slotTime > actionTime(n+1); done at (4)
    // Returns true when the terminal action time has been passed, i.e. the
    // slot transition request is due (pending swap/restore is S4).
    bool update(AnimCategory category, const ActionTimeTable& actions,
                float slotTime);
};

// 0x4723A0 root motion speed: action rate * actor speed (+0xBC) * 195.06265f
// (the constant at 0xB33E9C, float bits 0x4343100A).
constexpr float kRootMotionSpeedScale = 195.06265f;

float computeRootMotionSpeed(float actionRate, float actorSpeed);

// 0x47247F..0x4724BC: when a secondary sequence is present with state
// (+0x44) == 1, its speed uses actor+0xC0 and the larger of the two wins.
float computeRootMotionSpeedWithSecondary(float actionRate, float actorSpeed,
                                          bool secondaryActive,
                                          float secondaryActionRate,
                                          float secondaryActorSpeed);

}  // namespace animation
