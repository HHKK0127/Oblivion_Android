#pragma once

// ============================================================================
// Phase 35: Radiant AI — Package System
// ============================================================================
// In Oblivion, each NPC has a list of AI packages that determine their
// behavior. The engine scans the list each frame and activates the FIRST
// package whose conditions pass (canonical PackageSelect_Main, 0x569020:
// flag predicates -> schedule day/time window -> CTDA condition list).
// The original has no explicit priority field; this port keeps a priority
// value only to order the scanned list (documented deviation that
// preserves the debugger overlay ordering).
//
// Package types mirror original Oblivion:
//   Eat, Sleep, Wander, Travel, Patrol, Follow, Escort, Guard,
//   Activate, Combat, Flee, Accompany, UseItemAt, SandBox
//
// Each package has:
//   - Type-specific data (target, location, duration, etc.)
//   - Conditions (time of day, health %, proximity, etc.)
//   - Schedule (day-of-week mask + [start, start+duration) time window)
//   - CTDA condition list (game::ConditionItem, via condition_system)
//   - Priority (port-only field that orders the scanned list)
// ============================================================================

#include <string>
#include <vector>
#include <cstdint>
#include <cmath>
#include <functional>
#include <glm/glm.hpp>
#include "condition_system.h"

// Forward declarations
struct NPC;
namespace oblivion { struct AIPackageData; }

namespace ai {

// ============================================================================
// Package Types
// ============================================================================
enum class PackageType : uint8_t {
    NONE = 0,
    EAT,            // Go to food source and eat
    SLEEP,          // Go to bed and sleep
    WANDER,         // Random wandering within radius
    TRAVEL,         // Walk to a specific location
    PATROL,         // Follow a series of waypoints in order
    FOLLOW,         // Follow a target (player or NPC)
    ESCORT,         // Lead a target to a destination
    GUARD,          // Guard a specific area/door
    ACTIVATE,       // Activate a specific object
    COMBAT,         // Engage in combat
    FLEE,           // Run away from threat
    ACCOMPANY,      // Follow and assist (like FOLLOW but with combat assist)
    USE_ITEM,       // Use a specific item
    SAND_BOX,       // Idle behavior: use nearby furniture, wander, etc.
    DIALOGUE,       // Engage in dialogue with target
    COUNT
};

// ============================================================================
// Time-of-Day Conditions
// ============================================================================
struct TimeCondition {
    bool enabled = false;
    uint8_t startHour = 0;    // 0-23
    uint8_t startMinute = 0;  // 0-59
    uint8_t endHour = 24;
    uint8_t endMinute = 0;

    bool isWithinTime(float hourOfDay) const {
        if (!enabled) return true;  // No time restriction
        float start = startHour + startMinute / 60.0f;
        float end = endHour + endMinute / 60.0f;
        if (start <= end) {
            return hourOfDay >= start && hourOfDay < end;
        } else {
            // Wraps midnight (e.g., 22:00 - 06:00)
            return hourOfDay >= start || hourOfDay < end;
        }
    }
};

// ============================================================================
// Location Conditions
// ============================================================================
struct LocationCondition {
    bool enabled = false;
    glm::vec3 position = glm::vec3(0.0f, 0.0f, 0.0f);
    float radius = 0.0f;          // 0 = exact position
    uint32_t cellFormID = 0;      // 0 = any cell

    bool isWithinLocation(const glm::vec3& npcPos, uint32_t npcCellID) const {
        if (!enabled) return true;
        if (cellFormID != 0 && npcCellID != cellFormID) return false;
        if (radius <= 0.0f) return true;  // No distance check
        float dx = npcPos.x - position.x;
        float dz = npcPos.z - position.z;
        return (dx * dx + dz * dz) <= (radius * radius);
    }
};

// ============================================================================
// Health/Stat Conditions
// ============================================================================
struct StatCondition {
    bool enabled = false;
    float healthPercentMin = 0.0f;   // 0.0 - 1.0
    float healthPercentMax = 1.0f;
    float magickaPercentMin = 0.0f;
    float staminaPercentMin = 0.0f;

    bool isMet(float healthPct, float magickaPct, float staminaPct) const {
        if (!enabled) return true;
        return healthPct >= healthPercentMin && healthPct <= healthPercentMax
            && magickaPct >= magickaPercentMin
            && staminaPct >= staminaPercentMin;
    }
};

// ============================================================================
// Package Conditions (combined)
// ============================================================================
struct PackageConditions {
    TimeCondition time;
    LocationCondition location;
    StatCondition stat;

    // Evaluate all conditions
    bool evaluate(float hourOfDay, const glm::vec3& npcPos,
                  uint32_t npcCellID,
                  float healthPct, float magickaPct, float staminaPct) const {
        return time.isWithinTime(hourOfDay)
            && location.isWithinLocation(npcPos, npcCellID)
            && stat.isMet(healthPct, magickaPct, staminaPct);
    }
};

// Canonical package-update gate: the process state byte +0x11D only feeds
// 0x649340 (via 0x629B70 / 0x64CB10) when it is 0, 4, or 9 (v944 §2.2).
inline bool processStateAllowsPackageUpdate(uint8_t state) {
    return state == 0 || state == 4 || state == 9;
}

// ============================================================================
// Package Schedule — canonical day-of-week + time window (0x567C00 / 0x568EB0)
// ============================================================================
// 0x568EB0 takes int(GameHour) and the raw PSDT time byte / duration:
//   h == time                    -> true
//   time + duration <= 23        -> time < h < time + duration
//   time + duration > 23         -> h > time || h < (time + duration - 24)
// PSDT month (1..12) and date (GameDay 1..31) compare directly; when
// time + duration > 24, 0x569020 also accepts yesterday's month/date/weekday
// (the same rule for windows that wrap past midnight).
struct PackageSchedule {
    bool enabled = false;
    float startHour = 0.0f;       // 0-23 (slot carries integer time)
    float durationHours = 0.0f;   // hours; 0 is a one-hour-point window
    uint8_t dayMask = 0x7F;       // legacy bitmask (0-6); PSDT uses pattern
    // PSDT (v932/v944): month, day-of-week pattern (0xFF any, 0..10 table),
    // date (0 any). Full calendar form used by ESM packages.
    uint8_t month = 0xFF;
    uint8_t dayOfWeekPattern = 0xFF;
    uint8_t date = 0;

    static bool dayOfWeekPatternMatches(uint8_t pattern, uint8_t dayOfWeek) {
        if (pattern == 0xFF) return dayOfWeek <= 6;
        switch (pattern) {
            case 0: case 1: case 2: case 3: case 4: case 5: case 6:
                return dayOfWeek == pattern;
            case 7: return dayOfWeek != 0 && dayOfWeek != 6;
            case 8: return dayOfWeek == 0 || dayOfWeek == 6;
            case 9: return dayOfWeek == 1 || dayOfWeek == 3 || dayOfWeek == 5;
            case 10: return dayOfWeek == 2 || dayOfWeek == 4;
            default: return false;
        }
    }

    bool timeWindowMatches(float hourOfDay) const {
        const int time = static_cast<int>(startHour);
        const int duration = static_cast<int>(durationHours);
        const int h = static_cast<int>(hourOfDay);  // 0x9828C0 truncates
        if (h == time) return true;
        const int end = time + duration;
        if (end <= 23) return h > time && h < end;
        if (h > time) return true;
        return h < end - 24;
    }

    bool matches(float hourOfDay, uint8_t dayOfWeek) const {
        if (!enabled) return true;
        if (dayOfWeek > 6) return false;
        if ((dayMask & (1u << dayOfWeek)) == 0) return false;
        return timeWindowMatches(hourOfDay);
    }

    // PSDT calendar evaluation (v944 §2.3). month is 1..12 and dayOfMonth is
    // 1..31, matching GameMonth/GameDay directly.
    bool matchesCalendar(float hourOfDay, uint8_t dayOfWeek,
                         uint8_t monthOneBased, uint8_t dayOfMonth) const {
        if (!enabled) return true;
        if (dayOfWeek > 6) return false;
        const int time = static_cast<int>(startHour);
        const int duration = static_cast<int>(durationHours);
        const bool wrapsMidnight = (time + duration) > 24;
        const uint8_t prevDow = (dayOfWeek == 0) ? 6 : static_cast<uint8_t>(dayOfWeek - 1);
        const uint8_t prevMonth = (monthOneBased <= 1)
                                      ? 12
                                      : static_cast<uint8_t>(monthOneBased - 1);
        const uint8_t prevDay = (dayOfMonth <= 1)
                                    ? 30
                                    : static_cast<uint8_t>(dayOfMonth - 1);
        if (month != 0xFF) {
            if (month != monthOneBased &&
                !(wrapsMidnight && month == prevMonth)) {
                return false;
            }
        }
        if (date != 0) {
            if (date != dayOfMonth && !(wrapsMidnight && date == prevDay)) {
                return false;
            }
        }
        if (dayOfWeekPattern != 0xFF) {
            const bool today =
                dayOfWeekPatternMatches(dayOfWeekPattern, dayOfWeek);
            const bool yesterday =
                wrapsMidnight &&
                dayOfWeekPatternMatches(dayOfWeekPattern, prevDow);
            if (!today && !yesterday) return false;
        } else if ((dayMask & (1u << dayOfWeek)) == 0) {
            return false;
        }
        return timeWindowMatches(hourOfDay);
    }
};

// ============================================================================
// Package Data — type-specific parameters
// ============================================================================
struct PackageData {
    // Common
    float duration = -1.0f;       // -1 = indefinite, >0 = seconds
    bool interruptible = true;    // Can be interrupted by higher priority

    // Wander
    float wanderRadius = 5.0f;    // Wander radius from origin
    uint8_t wanderDirection = 0;  // 0=random, 1=N, 2=E, 3=S, 4=W

    // Travel / Patrol
    glm::vec3 destination = glm::vec3(0.0f, 0.0f, 0.0f);
    std::vector<glm::vec3> patrolWaypoints;
    bool patrolLoop = true;       // Loop back to start

    // Follow / Escort / Accompany
    uint32_t targetId = 0;        // NPC ID to follow/escort
    float followDistance = 3.0f;  // Desired distance to target
    float followMaxDistance = 50.0f; // Give up if too far

    // Guard
    glm::vec3 guardPosition = glm::vec3(0.0f, 0.0f, 0.0f);
    float guardRadius = 10.0f;

    // Activate
    uint32_t activateObjectId = 0; // Object FormID to activate

    // Eat / Sleep
    glm::vec3 bedPosition = glm::vec3(0.0f, 0.0f, 0.0f); // For sleep
    float sleepDuration = 8.0f;   // Hours
    float eatDuration = 1.0f;     // Hours

    // Combat
    uint32_t combatTargetId = 0;

    // Flee
    glm::vec3 fleeFrom = glm::vec3(0.0f, 0.0f, 0.0f);
    float fleeDistance = 50.0f;

    // SandBox
    float sandboxRadius = 15.0f;
    std::vector<uint32_t> furnitureIds; // Furniture to use

    // PACK type-specific inputs (v932/v944/v946):
    // PLDT locationType: 0 Near reference, 1 Near cell, 2 Near current
    // location, 3 Near editor location, 4 Object ID, 5 Object type.
    int locationType = 0;
    float locationRadius = 0.0f;
    bool hasLocationAnchor = false;
    // PTDT targetKind: 0 Specific reference, 1 Object ID, 2 Object type.
    int targetKind = -1;
    uint32_t targetRefFormID = 0;
    uint32_t targetBaseFormID = 0;
    int32_t targetCount = 0;
};

// ============================================================================
// AI Package
// ============================================================================
struct AIPackage {
    uint32_t packageId = 0;       // Unique ID
    PackageType type = PackageType::NONE;
    uint8_t priority = 50;        // Port-only: orders the scanned list
    uint32_t flags = 0;           // PKDT raw flags (0x569020 predicates)
    PackageConditions conditions;
    PackageSchedule schedule;     // Canonical day/time window
    PackageData data;
    // Canonical CTDA condition list attached to the package.
    std::vector<game::ConditionItem> ctdaConditions;
    // PTDT type0 FormID (0x569E60) passed as the CTDA compare target.
    uint32_t conditionTargetFormID = 0;

    // State tracking
    bool active = false;
    bool conditionsMet = false;   // BUG FIX: Track whether conditions are currently met
    float elapsed = 0.0f;         // Time since package started
    uint32_t currentPatrolIndex = 0; // For patrol packages

    // Reset state
    void reset() {
        active = false;
        conditionsMet = false;
        elapsed = 0.0f;
        currentPatrolIndex = 0;
    }
};

// ============================================================================
// Package Evaluation Context — inputs for one selection pass
// ============================================================================
struct PackageEvalContext {
    float hourOfDay = 12.0f;
    uint8_t dayOfWeek = 0;        // 0-6
    uint8_t month = 1;            // 1..12 (PSDT month compared directly)
    uint8_t dayOfMonth = 1;       // 1..31 (PSDT date compared directly)
    glm::vec3 npcPosition{};
    uint32_t npcCellID = 0;
    float healthPercent = 1.0f;
    float magickaPercent = 0.0f;
    float staminaPercent = 0.0f;
    uint32_t runAs = 0;           // FormID the package runs as (CTDA subject)
    uint32_t compareTarget = 0;   // CTDA comparison target (0 = none)
    // Canonical flag predicates: bit10 Once per day consults packages done
    // today (0x4200C0); bit2 Must complete consults whether the current
    // package finished (0x567280). AIScheduler fills these as it tracks them.
    const std::vector<uint32_t>* perDayDonePackages = nullptr;
    uint32_t currentPackageId = 0;
    bool currentPackageFinished = false;
    game::ConditionRuntime* runtime = nullptr;  // CTDA bridge (null = pending)
};

// ============================================================================
// Package Stack — manages active and queued packages
// ============================================================================
class PackageStack {
public:
    PackageStack() = default;

    // Add a package to the stack (higher priority inserts above lower)
    void pushPackage(const AIPackage& pkg);

    // Remove a package by ID
    void removePackage(uint32_t packageId);

    // Remove all packages of a type
    void removePackagesByType(PackageType type);

    // Get the first package whose conditions are met (canonical scan)
    AIPackage* getActivePackage();
    const AIPackage* getActivePackage() const;

    // Look up a package by runtime id (0 returns nullptr).
    AIPackage* findPackage(uint32_t packageId);
    const AIPackage* findPackage(uint32_t packageId) const;

    // Evaluate the canonical selection chain: flag predicates -> schedule
    // -> CTDA condition list (0x569020 first-match scan).
    void evaluate(const PackageEvalContext& ctx);

    // Clear all packages
    void clear() { packages.clear(); }

    // Get all packages
    const std::vector<AIPackage>& getPackages() const { return packages; }

    // Size
    size_t size() const { return packages.size(); }
    bool empty() const { return packages.empty(); }

private:
    std::vector<AIPackage> packages;  // Sorted by priority (highest first)
};

// Convert one decoded ESM PACK record's CTDA/CTDT list into the runtime CTDA
// condition list used by PackageStack::evaluate. Returns the number of
// conditions copied into `package.ctdaConditions`.
int applyEsmConditions(const oblivion::AIPackageData& source, AIPackage& package);

// ============================================================================
// Package Factory — create common package configurations
// ============================================================================
namespace PackageFactory {

    inline AIPackage createWander(uint32_t id, float radius, uint8_t priority = 30) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::WANDER;
        pkg.priority = priority;
        pkg.data.wanderRadius = radius;
        return pkg;
    }

    inline AIPackage createTravel(uint32_t id, const glm::vec3& dest, uint8_t priority = 40) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::TRAVEL;
        pkg.priority = priority;
        pkg.data.destination = dest;
        return pkg;
    }

    inline AIPackage createPatrol(uint32_t id, const std::vector<glm::vec3>& waypoints,
                                   bool loop = true, uint8_t priority = 40) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::PATROL;
        pkg.priority = priority;
        pkg.data.patrolWaypoints = waypoints;
        pkg.data.patrolLoop = loop;
        return pkg;
    }

    inline AIPackage createFollow(uint32_t id, uint32_t targetId, float distance = 3.0f,
                                   uint8_t priority = 50) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::FOLLOW;
        pkg.priority = priority;
        pkg.data.targetId = targetId;
        pkg.data.followDistance = distance;
        return pkg;
    }

    inline AIPackage createSleep(uint32_t id, const glm::vec3& bedPos,
                                  uint8_t startHour = 22, uint8_t endHour = 6,
                                  uint8_t priority = 60) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::SLEEP;
        pkg.priority = priority;
        pkg.data.bedPosition = bedPos;
        pkg.conditions.time.enabled = true;
        pkg.conditions.time.startHour = startHour;
        pkg.conditions.time.endHour = endHour;
        return pkg;
    }

    inline AIPackage createEat(uint32_t id, const glm::vec3& foodPos,
                                uint8_t startHour = 12, uint8_t endHour = 13,
                                uint8_t priority = 55) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::EAT;
        pkg.priority = priority;
        pkg.data.destination = foodPos;
        pkg.conditions.time.enabled = true;
        pkg.conditions.time.startHour = startHour;
        pkg.conditions.time.endHour = endHour;
        return pkg;
    }

    inline AIPackage createGuard(uint32_t id, const glm::vec3& pos, float radius = 10.0f,
                                  uint8_t priority = 45) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::GUARD;
        pkg.priority = priority;
        pkg.data.guardPosition = pos;
        pkg.data.guardRadius = radius;
        return pkg;
    }

    inline AIPackage createSandBox(uint32_t id, float radius = 15.0f, uint8_t priority = 20) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::SAND_BOX;
        pkg.priority = priority;
        pkg.data.sandboxRadius = radius;
        return pkg;
    }

    inline AIPackage createCombat(uint32_t id, uint32_t targetId, uint8_t priority = 90) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::COMBAT;
        pkg.priority = priority;
        pkg.data.combatTargetId = targetId;
        pkg.data.interruptible = false;
        return pkg;
    }

    inline AIPackage createFlee(uint32_t id, const glm::vec3& from, float distance = 50.0f,
                                 uint8_t priority = 95) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::FLEE;
        pkg.priority = priority;
        pkg.data.fleeFrom = from;
        pkg.data.fleeDistance = distance;
        pkg.data.interruptible = false;
        return pkg;
    }

    // Escort: stay close to targetId (0 = player) while leading them toward
    // destination. Follows the same parameter layout as createFollow, plus the
    // destination the escorted actor is being led to.
    inline AIPackage createEscort(uint32_t id, uint32_t targetId,
                                   const glm::vec3& destination,
                                   float distance = 3.0f,
                                   float maxDistance = 50.0f,
                                   uint8_t priority = 50) {
        AIPackage pkg;
        pkg.packageId = id;
        pkg.type = PackageType::ESCORT;
        pkg.priority = priority;
        pkg.data.targetId = targetId;
        pkg.data.destination = destination;
        pkg.data.followDistance = distance;
        pkg.data.followMaxDistance = maxDistance;
        return pkg;
    }

} // namespace PackageFactory

} // namespace ai
