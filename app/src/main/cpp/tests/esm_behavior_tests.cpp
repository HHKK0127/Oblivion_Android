#include "esm_behavior_tests.h"

#include "../assets/esm_reader.h"
#include "../game/faction_manager.h"
#include "../util/msvc_lcg.h"

#include <chrono>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <string>
#include <vector>

namespace {

namespace fs = std::filesystem;

std::string resolveEsmPath() {
    std::error_code ec;
    if (const char* direct = std::getenv("OBLIVION_TEST_ESM")) {
        if (*direct != '\0' && fs::exists(direct, ec)) return direct;
    }
    if (const char* dataDir = std::getenv("OBLIVION_DATA_DIR")) {
        const fs::path candidate = fs::path(dataDir) / "Oblivion.esm";
        if (fs::exists(candidate, ec)) return candidate.string();
    }
    const fs::path steamDefault =
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm";
    if (fs::exists(steamDefault, ec)) return steamDefault.string();
    const fs::path dDefault = "/mnt/d/re/Oblivion.esm";
    if (fs::exists(dDefault, ec)) return dDefault.string();
    return {};
}

}  // namespace

void EsmBehaviorTests::record(const std::string& name, bool passed,
                              const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int EsmBehaviorTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int EsmBehaviorTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string EsmBehaviorTests::getSummary() const {
    if (skipped) {
        return "ESM Behavior Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no ESM found: set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)";
    }
    std::string out = "ESM Behavior Test Results\n"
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

bool EsmBehaviorTests::runAllTests() {
    results.clear();
    skipped = false;
    const auto t0 = std::chrono::high_resolution_clock::now();

    const std::string esmPath = resolveEsmPath();
    if (esmPath.empty()) {
        skipped = true;
        std::printf("[EsmBehaviorTests] 0 run / SKIPPED (no ESM found: "
                    "set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)\n");
        return true;
    }

    oblivion::ESMManager mgr;
    record("ESM loads via ESMManager", mgr.loadPlugin(esmPath));
    if (mgr.getAllLeveledLists().empty() || mgr.getAllQuests().empty()) {
        record("ESM manager has data", false);
        return getFailCount() == 0;
    }

    // ---- LVLO: references resolve, count is read, level filters the draw ----
    {
        const oblivion::LeveledListData* robe = mgr.findLeveledList(0x00097607);
        record("LVLO robe list loaded", robe != nullptr);
        if (robe) {
            const uint16_t wantLevels[7] = {1, 5, 10, 15, 20, 25, 30};
            const uint32_t wantForms[7] = {0x00097604, 0x00097606, 0x00097600,
                                           0x00097601, 0x00097602, 0x00097603,
                                           0x00097605};
            bool allOk = robe->entries.size() == 7;
            bool allCountOne = true;
            for (size_t i = 0; allOk && i < 7; ++i) {
                const auto& e = robe->entries[i];
                allOk = e.level == wantLevels[i] &&
                        e.referencedFormID == wantForms[i] &&
                        mgr.findClothing(e.referencedFormID) != nullptr;
                allCountOne = allCountOne && e.count == 1;
            }
            record("LVLO entries resolve to CLOT with count=1", allOk && allCountOne,
                   robe ? std::to_string(robe->entries.size()) : "missing");
        }

        auto pick = [&](uint32_t playerLevel) {
            auto r = mgr.resolveLeveledList(0x00097607, playerLevel);
            if (r.size() != 1) return std::string("size=") + std::to_string(r.size());
            char buf[64];
            std::snprintf(buf, sizeof(buf), "0x%08X x%u", r[0].first,
                          static_cast<unsigned>(r[0].second));
            return std::string(buf);
        };
        record("resolveLeveledList level 4 -> 0x97604",
               pick(4) == "0x00097604 x1", pick(4));
        record("resolveLeveledList level 9 -> 0x97606",
               pick(9) == "0x00097606 x1", pick(9));
        record("resolveLeveledList level 10 -> 0x97600",
               pick(10) == "0x00097600 x1", pick(10));
        record("resolveLeveledList level 30 -> 0x97605",
               pick(30) == "0x00097605 x1", pick(30));

        // Fixed-seed chance-none draw: 0x0008EF0E has chanceNone=50, flags=3
        // (all levels <= player), 6 entries at levels 1,6,11,16,20,21.
        // Seed 1 -> roll 41 (< 50) = nothing; seed 4 -> roll 51 (>= 50) =
        // both eligible entries at playerLevel 10.
        const oblivion::LeveledListData* gate = mgr.findLeveledList(0x0008EF0E);
        record("LVLO chanceNone list loaded",
               gate && gate->chanceNone == 50 && gate->flags == 3 &&
               gate->entries.size() == 6,
               gate ? std::to_string(gate->chanceNone) : "missing");
        oblivion::rng::srand(1);
        const auto rolledSkip = mgr.resolveLeveledList(0x0008EF0E, 10);
        oblivion::rng::srand(4);
        const auto rolledPass = mgr.resolveLeveledList(0x0008EF0E, 10);
        record("resolveLeveledList seeded chanceNone/level draw",
               rolledSkip.empty() && rolledPass.size() == 2 &&
               rolledPass[0].first == 0x0008EF09 &&
               rolledPass[0].second == 1 &&
               rolledPass[1].first == 0x0008EF0A &&
               rolledPass[1].second == 1,
               std::to_string(rolledSkip.size()) + "/" +
                   std::to_string(rolledPass.size()));
    }

    // ---- FACT: rank name and XNAM target+modifier via FactionManager ----
    {
        oblivion::FactionManager fm;
        fm.initialize(&mgr);
        record("FactionManager rank name Fighter",
               fm.getFactionRankName(0x00080D18, 0) == "Fighter",
               fm.getFactionRankName(0x00080D18, 0));
        const oblivion::FactionData* hostile = mgr.findFaction(0x0008FAB6);
        record("FACT XNAM 0x8FAB6 -> 0x19D51 -100",
               hostile && hostile->relations.size() >= 1 &&
               hostile->relations[0].factionFormID == 0x00019D51 &&
               hostile->relations[0].modifier == -100 &&
               fm.getFactionRelationship(0x0008FAB6, 0x00019D51) ==
                   oblivion::FactionRelationship::Hostile,
               hostile ? std::to_string(hostile->relations[0].modifier) : "missing");
        const oblivion::FactionData* allied = mgr.findFaction(0x0008E091);
        bool hasAlliedRel = false;
        if (allied) {
            for (const auto& rel : allied->relations) {
                if (rel.factionFormID == 0x00045302 && rel.modifier == 100) {
                    hasAlliedRel = true;
                }
            }
        }
        record("FACT XNAM 0x8E091 -> 0x45302 +100 Allied",
               hasAlliedRel &&
               fm.getFactionRelationship(0x0008E091, 0x00045302) ==
                   oblivion::FactionRelationship::Allied);
    }

    // ---- QUST: stage conditions and aggregate CTDA count ----
    {
        size_t stages = 0, blocks = 0, targets = 0;
        size_t questConds = 0, stageConds = 0, blockConds = 0, targetConds = 0;
        for (const auto& q : mgr.getAllQuests()) {
            questConds += q.questRecord.conditions.size();
            stages += q.questRecord.stages.size();
            targets += q.questRecord.targets.size();
            for (const auto& st : q.questRecord.stages) {
                stageConds += st.conditions.size();
                for (const auto& bl : st.blocks) {
                    blocks++;
                    blockConds += bl.conditions.size();
                }
            }
            for (const auto& tg : q.questRecord.targets) {
                targetConds += tg.conditions.size();
            }
        }
        record("QUST aggregate 719+950+2115=3784 CTDA",
               stages == 2516 && blocks == 2978 && targets == 1154 &&
               questConds == 719 && blockConds == 950 &&
               targetConds == 2115 &&
               questConds + stageConds + blockConds + targetConds == 3784,
               std::to_string(questConds) + "/" + std::to_string(blockConds) + "/" +
                   std::to_string(targetConds));
        const oblivion::QuestData* q = mgr.findQuest(0x00081DD5);
        const QuestStageEntry* stage20 = nullptr;
        if (q) {
            for (const auto& st : q->questRecord.stages) {
                if (st.stageIndex == 20) stage20 = &st;
            }
        }
        bool stageCondOk = stage20 && stage20->blocks.size() >= 2 &&
                           stage20->blocks[0].conditions.size() == 1;
        if (stageCondOk) {
            const auto& c = stage20->blocks[0].conditions[0];
            stageCondOk = c.functionIndex == 79 &&
                          c.comparisonValue > 1.99f && c.comparisonValue < 2.01f &&
                          c.param1 == 0x00081DD5 && c.param2 == 1;
        }
        record("QUST 0x81DD5 stage 20 block 0 condition kept",
               stageCondOk,
               stage20 ? std::to_string(stage20->blocks.size()) : "missing");
        record("QUST 0x81DD5 target 0 two conditions",
               q && q->questRecord.targets.size() >= 2 &&
               q->questRecord.targets[0].targetFormID == 0x0001656A &&
               q->questRecord.targets[0].conditions.size() == 2 &&
               q->questRecord.targets[0].conditions[0].functionIndex == 79 &&
               q->questRecord.targets[0].conditions[1].functionIndex == 58,
               q ? std::to_string(q->questRecord.targets[0].conditions.size()) : "missing");
    }

    // ---- INFO: nextSpeaker and infoFlags separated, TRDT 3 fields ----
    {
        const oblivion::InfoData* sampleA = nullptr;
        const oblivion::InfoData* sampleB = nullptr;
        size_t infos = 0, nonZeroNextSpeaker = 0;
        bool nextSpeakerRange = true;
        for (const auto& d : mgr.getAllDialogs()) {
            for (const auto& i : d.infos) {
                infos++;
                if (i.nextSpeaker > 2) nextSpeakerRange = false;
                if (i.nextSpeaker != 0) nonZeroNextSpeaker++;
                if (i.formID == 0x0018B2A8) sampleA = &i;
                if (i.formID == 0x00040CBE) sampleB = &i;
            }
        }
        record("INFO 0x0018B2A8 nextSpeaker=0 flags=2 TRDT(0,50,1)",
               sampleA && sampleA->responseType == 3 &&
               sampleA->nextSpeaker == 0 && sampleA->infoFlags == 2 &&
               sampleA->emotionType == 0 && sampleA->emotionValue == 50 &&
               sampleA->responseNumber == 1,
               sampleA ? std::to_string(sampleA->infoFlags) : "missing");
        record("INFO 0x00040CBE nextSpeaker=2 flags=2 TRDT(2,50,1)",
               sampleB && sampleB->responseType == 1 &&
               sampleB->nextSpeaker == 2 && sampleB->infoFlags == 2 &&
               sampleB->emotionType == 2 && sampleB->emotionValue == 50 &&
               sampleB->responseNumber == 1,
               sampleB ? std::to_string(sampleB->nextSpeaker) : "missing");
        record("INFO 19278 nextSpeaker enum 0..2 / nonzero 182",
               infos == 19278 && nextSpeakerRange &&
               nonZeroNextSpeaker == 182,
               std::to_string(infos) + "/" + std::to_string(nonZeroNextSpeaker));
    }

    // ---- CLMT: WLST 8B array chance sums ----
    {
        size_t clmtCount = 0, sum100 = 0, sum70 = 0, empty = 0, entries = 0;
        const oblivion::ClimateData* se = nullptr;
        const oblivion::ClimateData* seven = nullptr;
        for (const auto& c : mgr.getAllClimates()) {
            clmtCount++;
            entries += c.weathers.size();
            int sum = 0;
            for (const auto& w : c.weathers) sum += w.chance;
            if (c.weathers.empty()) empty++;
            else if (sum == 100) sum100++;
            else if (sum == 70) sum70++;
            if (c.formID == 0x00044F57) se = &c;
            if (c.formID == 0x000473F9) seven = &c;
        }
        record("CLMT weather chance sums (17x100, 0x44F57=70, 1 empty)",
               clmtCount == 19 && entries == 32 &&
               sum100 == 17 && sum70 == 1 && empty == 1 &&
               se && se->weathers.size() == 5 && se->weathers[0].chance == 30 &&
               seven && seven->weathers.size() == 7 &&
               seven->weathers[0].chance == 25,
               std::to_string(sum100) + "/" + std::to_string(sum70) + "/" +
                   std::to_string(empty));
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    std::printf("[EsmBehaviorTests] finished in %.1f ms\n",
                std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}
