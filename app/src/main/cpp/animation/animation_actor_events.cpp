// v1019 S10 — actor-side animation events.

#include "animation_actor_events.h"
#include <cfloat>
#include <cmath>
#include <cstring>

namespace animation {

float ActionTimeTable::get(int actionIndex) const {
    // 0x51AE20: negative or >= count returns 0; a null array returns 0;
    // a NaN entry is rejected and returns 0.
    if (actionIndex < 0) return 0.0f;
    if (actionIndex >= static_cast<int>(times.size())) return 0.0f;
    const float value = times[static_cast<size_t>(actionIndex)];
    if (std::isnan(value)) return 0.0f;
    return value;
}

float SoundEnumEntry::valueFloat() const {
    float out = 0.0f;
    std::memcpy(&out, &valueBits, sizeof(out));
    return out;
}

void SoundEnumEntry::setValueFloat(float value) {
    std::memcpy(&valueBits, &value, sizeof(valueBits));
}

float ActorEvent::valueFloat() const {
    float out = 0.0f;
    std::memcpy(&out, &valueBits, sizeof(out));
    return out;
}

void SoundEnumTable::update(float previousTime, float currentTime,
                            const std::function<void(const ActorEvent&)>& onEvent) const {
    if (entries.empty()) return;
    // 0x476D10 guards the 0x51AF70 call with prev != -FLT_MAX and prev != cur.
    if (previousTime == -FLT_MAX || currentTime == -FLT_MAX ||
        previousTime == currentTime) {
        return;
    }
    for (const auto& entry : entries) {
        const float t = entry.time;
        bool inRange = false;
        if (currentTime < previousTime) {
            // Wrap: prev < t <= end or start <= t <= cur — implemented by the
            // original as (prev < t || t <= cur).
            inRange = (previousTime < t) || (t <= currentTime);
        } else {
            // Normal: (prev, cur].
            inRange = (previousTime < t) && (t <= currentTime);
        }
        if (!inRange) continue;
        ActorEvent event;
        event.time = t;
        event.kind = entry.kind;
        event.id = entry.id;
        event.valueBits = entry.valueBits;
        event.sound = entry.isSoundEntry();
        if (onEvent) onEvent(event);
    }
}

bool SlotActionState::update(AnimCategory category, const ActionTimeTable& actions,
                             float slotTime) {
    const int cat = static_cast<int>(category);
    int terminalAction = -1;
    switch (cat) {
        case 0:
        case 1:
            if (actionIndex < 1 && slotTime > actions.get(actionIndex)) {
                actionIndex = 1;
            }
            terminalAction = 1;
            break;
        case 2:
        case 3:
        case 5:
        case 6:
            if (actionIndex < 2 && slotTime > actions.get(actionIndex + 1)) {
                actionIndex += 1;
            }
            terminalAction = 2;
            break;
        case 4:
            if (actionIndex < 3 && slotTime > actions.get(actionIndex + 1)) {
                actionIndex += 1;
            }
            terminalAction = 3;
            break;
        case 7:
            if (actionIndex < 4 && slotTime > actions.get(actionIndex + 1)) {
                actionIndex += 1;
            }
            terminalAction = 4;
            break;
        default:
            return false;
    }
    if (terminalAction < 0) return false;
    return slotTime > actions.get(terminalAction);
}

float computeRootMotionSpeed(float actionRate, float actorSpeed) {
    // 0x472486 -> 0x472469 fmul [ebx+0xBC] -> 0x472477 fmul [esp+0x54].
    return actionRate * actorSpeed * kRootMotionSpeedScale;
}

float computeRootMotionSpeedWithSecondary(float actionRate, float actorSpeed,
                                          bool secondaryActive,
                                          float secondaryActionRate,
                                          float secondaryActorSpeed) {
    float speed = computeRootMotionSpeed(actionRate, actorSpeed);
    if (secondaryActive) {
        const float secondary = computeRootMotionSpeed(secondaryActionRate,
                                                       secondaryActorSpeed);
        if (speed < secondary) speed = secondary;
    }
    return speed;
}

}  // namespace animation
