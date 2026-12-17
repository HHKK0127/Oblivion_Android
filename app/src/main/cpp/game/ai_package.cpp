// ============================================================================
// Phase 35: Radiant AI — PackageStack Implementation
// ============================================================================

#include "ai_package.h"
#include "../assets/esm_reader.h"
#include <cstring>
#include <algorithm>

namespace ai {

void PackageStack::pushPackage(const AIPackage& pkg) {
    // Insert sorted by priority (highest first)
    auto it = std::lower_bound(packages.begin(), packages.end(), pkg,
        [](const AIPackage& a, const AIPackage& b) {
            return a.priority > b.priority;  // Higher priority first
        });
    packages.insert(it, pkg);
}

void PackageStack::removePackage(uint32_t packageId) {
    packages.erase(
        std::remove_if(packages.begin(), packages.end(),
            [packageId](const AIPackage& p) { return p.packageId == packageId; }),
        packages.end());
}

void PackageStack::removePackagesByType(PackageType type) {
    packages.erase(
        std::remove_if(packages.begin(), packages.end(),
            [type](const AIPackage& p) { return p.type == type; }),
        packages.end());
}

AIPackage* PackageStack::getActivePackage() {
    // Canonical first-match scan (0x569020): the first package whose
    // conditions evaluated to met wins. No fallback — an empty result means
    // no eligible package and the scheduler idles the NPC.
    for (auto& pkg : packages) {
        if (pkg.conditionsMet) {
            return &pkg;
        }
    }
    return nullptr;
}

const AIPackage* PackageStack::getActivePackage() const {
    for (const auto& pkg : packages) {
        if (pkg.conditionsMet) {
            return &pkg;
        }
    }
    return nullptr;
}

AIPackage* PackageStack::findPackage(uint32_t packageId) {
    if (packageId == 0) return nullptr;
    for (auto& pkg : packages) {
        if (pkg.packageId == packageId) return &pkg;
    }
    return nullptr;
}

const AIPackage* PackageStack::findPackage(uint32_t packageId) const {
    if (packageId == 0) return nullptr;
    for (const auto& pkg : packages) {
        if (pkg.packageId == packageId) return &pkg;
    }
    return nullptr;
}

void PackageStack::evaluate(const PackageEvalContext& ctx) {
    // Canonical selection chain per 0x569020: flag predicates -> schedule
    // (month/date/dow pattern/time window, with yesterday wrap) -> CTDA list.
    // The scan returns the FIRST eligible package; the priority field is a
    // port-only ordering aid (see header comment).
    for (auto& pkg : packages) {
        bool met = true;

        // 0x569080-0x5690AF: bit15 (0x8000) alone rejects; bit10 (0x0400)
        // Once per day rejects when the actor already ran the package today.
        const bool flagBit15 = (pkg.flags & 0x00008000u) != 0;
        const bool flagBit10 = (pkg.flags & 0x00000400u) != 0;
        if (flagBit15 && !flagBit10) {
            met = false;
        } else if (met && flagBit10 && ctx.perDayDonePackages) {
            const auto& done = *ctx.perDayDonePackages;
            if (std::find(done.begin(), done.end(), pkg.packageId) != done.end()) {
                met = false;
            }
        }

        // 0x5690B4-0x5690CF: bit2 Must complete excludes the current package
        // once the actor reports the package finished.
        if (met && (pkg.flags & 0x00000004u) != 0 &&
            ctx.currentPackageId == pkg.packageId &&
            ctx.currentPackageFinished) {
            met = false;
        }

        if (met) {
            met = pkg.conditions.evaluate(ctx.hourOfDay, ctx.npcPosition,
                                          ctx.npcCellID, ctx.healthPercent,
                                          ctx.magickaPercent,
                                          ctx.staminaPercent);
        }
        if (met && pkg.schedule.enabled &&
            !pkg.schedule.matchesCalendar(ctx.hourOfDay, ctx.dayOfWeek,
                                          ctx.month, ctx.dayOfMonth)) {
            met = false;
        }
        if (met && !pkg.ctdaConditions.empty()) {
            if (ctx.runtime) {
                // 0x5691C9-0x5691DC: target comes from PTDT 0x569E60
                // (type0 FormID only; ctx.compareTarget is the port default).
                const uint32_t target =
                    pkg.conditionTargetFormID != 0
                        ? pkg.conditionTargetFormID
                        : ctx.compareTarget;
                const game::EvalResult res =
                    game::evaluate_list(&pkg.ctdaConditions, ctx.runAs,
                                        target, *ctx.runtime);
                // Skip (unsupported condition function) is treated as pass:
                // documented deviation until the full condition-function
                // bridge lands, so unknown predicates never hard-block AI.
                met = res.passed || res.skip;
            }
            // ctx.runtime == nullptr: game-state bridge pending; the CTDA
            // list is ignored (package passes on its other predicates).
        }
        pkg.conditionsMet = met;
    }
}

int applyEsmConditions(const oblivion::AIPackageData& source, AIPackage& package) {
    package.ctdaConditions.clear();
    package.ctdaConditions.reserve(source.conditions.size());
    for (const auto& qc : source.conditions) {
        game::ConditionItem item;
        item.flag = qc.flags;
        std::memcpy(&item.comparison_value, &qc.comparisonValue, sizeof(float));
        item.function_index = qc.functionIndex;
        item.param1 = qc.param1;
        item.param2 = qc.param2;
        package.ctdaConditions.push_back(item);
    }
    if (package.conditionTargetFormID == 0 && source.targetKind == 0) {
        package.conditionTargetFormID = source.targetFormID;
    }
    return static_cast<int>(package.ctdaConditions.size());
}

} // namespace ai
