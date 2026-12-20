#include "esm_behavior_tests.h"

// NOTE: the leveled-list draw checks seed the process-global MSVC LCG
// (oblivion::rng::srand) for fixed-seed rolls. They snapshot the stream with
// rng::save_state() before seeding and restore_state() afterwards so no other
// suite's random sequence depends on suite order.

#include "../assets/esm_reader.h"
#include "../dialogue/dialogue_record.h"
#include "../game/ai_package.h"
#include "../game/container.h"
#include "../game/crime_reputation_system.h"
#include "../game/faction_manager.h"
#include "../game/lockpick_system.h"
#include "../game/npc_manager.h"
#include "../game/player.h"
#include "../quest/quest_flow_controller.h"
#include "../util/msvc_lcg.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <functional>
#include <iterator>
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


using oblivion::ESMRecord;
using oblivion::SubRecord;

struct RawRecord {
    uint32_t formID = 0;
    std::vector<uint8_t> body;
};

void collectRawRecords(const std::string& path, const char type[4],
                       std::vector<RawRecord>& out) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) return;
    const std::streamsize fileSize = in.tellg();
    in.seekg(0, std::ios::beg);
    std::vector<uint8_t> data(static_cast<size_t>(fileSize));
    if (!data.empty() && !in.read(reinterpret_cast<char*>(data.data()), fileSize)) {
        return;
    }
    std::function<void(size_t, size_t)> walk = [&](size_t start, size_t end) {
        size_t pos = start;
        while (pos + 20 <= end) {
            const uint8_t* p = data.data() + pos;
            const uint32_t size = static_cast<uint32_t>(p[4]) |
                                  (static_cast<uint32_t>(p[5]) << 8) |
                                  (static_cast<uint32_t>(p[6]) << 16) |
                                  (static_cast<uint32_t>(p[7]) << 24);
            if (std::memcmp(p, "GRUP", 4) == 0) {
                if (size < 20) break;
                walk(pos + 20, std::min(end, pos + size));
                pos += size;
                continue;
            }
            if (std::memcmp(p, type, 4) == 0) {
                const uint32_t flags = static_cast<uint32_t>(p[8]) |
                                       (static_cast<uint32_t>(p[9]) << 8) |
                                       (static_cast<uint32_t>(p[10]) << 16) |
                                       (static_cast<uint32_t>(p[11]) << 24);
                const uint32_t fid = static_cast<uint32_t>(p[12]) |
                                     (static_cast<uint32_t>(p[13]) << 8) |
                                     (static_cast<uint32_t>(p[14]) << 16) |
                                     (static_cast<uint32_t>(p[15]) << 24);
                // Shipped QUST/INFO are uncompressed; fail visibly if not.
                if ((flags & 0x00040000u) == 0 && pos + 20 + size <= end) {
                    RawRecord r;
                    r.formID = fid;
                    r.body.assign(p + 20, p + 20 + size);
                    out.push_back(std::move(r));
                }
            }
            pos += 20 + size;
        }
    };
    walk(0, data.size());
}

bool fillRecordFromRaw(uint32_t formID, const char type[4],
                       const std::vector<uint8_t>& body, ESMRecord& rec) {
    rec = ESMRecord{};
    std::memcpy(rec.recType, type, 4);
    rec.formID = formID;
    rec.dataSize = static_cast<uint32_t>(body.size());
    size_t p = 0;
    while (p + 6 <= body.size()) {
        SubRecord sub;
        std::memcpy(sub.tag, body.data() + p, 4);
        const uint16_t sz = static_cast<uint16_t>(body[p + 4]) |
                            (static_cast<uint16_t>(body[p + 5]) << 8);
        if (p + 6 + sz > body.size()) return false;
        sub.data.assign(body.begin() + p + 6, body.begin() + p + 6 + sz);
        rec.subRecords.push_back(std::move(sub));
        p += 6 + sz;
    }
    return p == body.size();
}

bool sameCondition(const QuestCondition& a, const QuestCondition& b) {
    return a.functionIndex == b.functionIndex &&
           a.flags == b.flags &&
           a.comparisonOp == b.comparisonOp &&
           a.comparisonValue == b.comparisonValue &&
           a.param1 == b.param1 && a.param2 == b.param2;
}

bool sameScript(const oblivion::script::ScriptData& a,
                const oblivion::script::ScriptData& b) {
    return a.formID == b.formID && a.editorID == b.editorID &&
           a.scriptType == b.scriptType && a.refCount == b.refCount &&
           a.compiledLength == b.compiledLength &&
           a.lastVarIndex == b.lastVarIndex &&
           a.bytecode == b.bytecode && a.source == b.source &&
           a.references == b.references;
}

bool sameQuestRecord(const QuestRecord& a, const QuestRecord& b) {
    if (a.editorID != b.editorID || a.fullName != b.fullName ||
        a.iconPath != b.iconPath || a.scriptFormID != b.scriptFormID ||
        a.questFlags != b.questFlags || a.priority != b.priority) return false;
    if (a.conditions.size() != b.conditions.size()) return false;
    for (size_t i = 0; i < a.conditions.size(); ++i) {
        if (!sameCondition(a.conditions[i], b.conditions[i])) return false;
    }
    if (a.stages.size() != b.stages.size()) return false;
    for (size_t i = 0; i < a.stages.size(); ++i) {
        const auto& sa = a.stages[i];
        const auto& sb = b.stages[i];
        if (sa.stageIndex != sb.stageIndex || sa.logText != sb.logText ||
            sa.conditions.size() != sb.conditions.size() ||
            sa.blocks.size() != sb.blocks.size()) return false;
        for (size_t j = 0; j < sa.conditions.size(); ++j) {
            if (!sameCondition(sa.conditions[j], sb.conditions[j])) return false;
        }
        for (size_t j = 0; j < sa.blocks.size(); ++j) {
            const auto& ba = sa.blocks[j];
            const auto& bb = sb.blocks[j];
            if (ba.scriptIndex != bb.scriptIndex ||
                ba.qsdtFlags != bb.qsdtFlags ||
                ba.hasCnam != bb.hasCnam ||
                ba.logText != bb.logText ||
                ba.conditions.size() != bb.conditions.size() ||
                !sameScript(ba.script, bb.script)) return false;
            for (size_t k = 0; k < ba.conditions.size(); ++k) {
                if (!sameCondition(ba.conditions[k], bb.conditions[k])) return false;
            }
        }
    }
    if (a.targets.size() != b.targets.size()) return false;
    for (size_t i = 0; i < a.targets.size(); ++i) {
        const auto& ta = a.targets[i];
        const auto& tb = b.targets[i];
        if (ta.targetFormID != tb.targetFormID || ta.flags != tb.flags ||
            ta.conditions.size() != tb.conditions.size()) return false;
        for (size_t j = 0; j < ta.conditions.size(); ++j) {
            if (!sameCondition(ta.conditions[j], tb.conditions[j])) return false;
        }
    }
    return true;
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

    // ---- RACE physique 4 floats: real ESM pin through applyRaceToPlayer ----
    {
        NpcManager npcMgr;
        npcMgr.setESMManager(&mgr);
        // Argonian 0x00023FE9: maleHeight 1.03 / maleWeight 1.05.
        // Breton   0x000224FC: femaleHeight 0.95 / femaleWeight 0.90.
        Player argon;
        argon.gender = 0;
        const bool okA = npcMgr.applyRaceToPlayer(argon, 0x00023FE9);
        Player breton;
        breton.gender = 1;
        const bool okB = npcMgr.applyRaceToPlayer(breton, 0x000224FC);
        const bool ok =
            okA && okB &&
            std::fabs(argon.raceHeight - 1.03f) < 0.002f &&
            std::fabs(argon.raceWeight - 1.05f) < 0.002f &&
            std::fabs(breton.raceHeight - 0.95f) < 0.002f &&
            std::fabs(breton.raceWeight - 0.90f) < 0.002f;
        record("RACE physique male Argonian 1.03/1.05 + female Breton 0.95/0.90",
               ok,
               "A=" + std::to_string(argon.raceHeight) + "/" +
                   std::to_string(argon.raceWeight) + " B=" +
                   std::to_string(breton.raceHeight) + "/" +
                   std::to_string(breton.raceWeight));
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
        const auto savedRng = oblivion::rng::save_state();
        oblivion::rng::srand(1);
        const auto rolledSkip = mgr.resolveLeveledList(0x0008EF0E, 10);
        oblivion::rng::srand(4);
        const auto rolledPass = mgr.resolveLeveledList(0x0008EF0E, 10);
        oblivion::rng::restore_state(savedRng);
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

        // v1022: SCRI lands in QuestRecord.scriptFormID, CNAM sets
        // block.hasCnam and QSDT ordinals are record-wide.
        size_t scriCount = 0, iconCount = 0, totalBlocks = 0, cnamBlockCount = 0;
        bool ordinalsOk = true;
        for (const auto& quest : mgr.getAllQuests()) {
            if (quest.questRecord.scriptFormID != 0) ++scriCount;
            if (!quest.questRecord.iconPath.empty()) ++iconCount;
            uint16_t expectedOrdinal = 0;
            for (const auto& st : quest.questRecord.stages) {
                for (const auto& bl : st.blocks) {
                    ++totalBlocks;
                    if (bl.hasCnam) ++cnamBlockCount;
                    if (bl.scriptIndex != expectedOrdinal++) ordinalsOk = false;
                }
            }
        }
        record("QUST SCRI/CNAM/QSDT ordinal mapping (255/2338/2978)",
               scriCount == 255 && iconCount == 283 && totalBlocks == 2978 &&
               cnamBlockCount == 2338 && ordinalsOk &&
               q && q->questRecord.scriptFormID == 0x00081F5B &&
               q->questRecord.iconPath == "Quests\\iconSEMisc.dds",
               std::to_string(scriCount) + "/" + std::to_string(iconCount) + "/" +
                   std::to_string(cnamBlockCount) + "/" + std::to_string(totalBlocks));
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

    // ---- #285 parity: QuestRecordParser vs ESMFile::decodeQuest (same QUST) ----
    {
        std::vector<RawRecord> rawQuests;
        collectRawRecords(esmPath, "QUST", rawQuests);
        size_t matched = 0, mismatched = 0;
        uint32_t firstMismatch = 0;
        for (const auto& raw : rawQuests) {
            const oblivion::QuestData* decoded = mgr.findQuest(raw.formID);
            QuestRecord parsed;
            parsed.formID = raw.formID;
            const bool ok = decoded &&
                QuestRecordParser::parse(raw.body.data(), raw.body.size(), parsed) &&
                sameQuestRecord(decoded->questRecord, parsed);
            if (ok) matched++;
            else {
                mismatched++;
                if (firstMismatch == 0) firstMismatch = raw.formID;
            }
        }
        record("QUST parity QuestRecordParser == ESMFile::decodeQuest (390)",
               rawQuests.size() == 390 && matched == 390 && mismatched == 0,
               std::to_string(matched) + "/" + std::to_string(rawQuests.size()) +
                   " mismatch0x" + std::to_string(firstMismatch));
    }

    // ---- #285 parity: DialogueRecordParser::parseInfoRecord vs decodeInfoRecord ----
    {
        std::vector<RawRecord> rawInfos;
        collectRawRecords(esmPath, "INFO", rawInfos);
        size_t matched = 0, mismatched = 0, badRaw = 0;
        uint32_t firstMismatch = 0;
        for (const auto& raw : rawInfos) {
            ESMRecord rec;
            if (!fillRecordFromRaw(raw.formID, "INFO", raw.body, rec)) {
                badRaw++;
                continue;
            }
            oblivion::InfoData shared;
            decodeInfoRecord(rec, shared);
            oblivion::dialogue::DialogueInfoRecord d =
                oblivion::dialogue::DialogueRecordParser::parseInfoRecord(rec);

            bool ok = shared.formID == d.formID &&
                      shared.editorID == d.editorID &&
                      shared.responseText == d.responseText &&
                      shared.actingNotes == d.actingNotes &&
                      shared.responseType == d.dialogType &&
                      shared.infoFlags == d.flags &&
                      shared.questFormID == d.questFormID &&
                      shared.questStage == d.questStage &&
                      shared.factionFormID == d.factionFormID &&
                      shared.factionRank == d.factionRank &&
                      shared.conditions.size() == d.conditions.size() &&
                      shared.choiceFormIDs.size() == d.topicLinks.size() &&
                      shared.linkFromFormIDs.size() == d.topicFlags.size();
            for (size_t i = 0; ok && i < shared.conditions.size(); ++i) {
                const auto& a = shared.conditions[i];
                const auto& b = d.conditions[i];
                ok = a.functionIndex == b.functionIndex &&
                     a.comparisonValue == b.comparisonValue &&
                     a.param1 == b.param1 && a.param2 == b.param2;
            }
            for (size_t i = 0; ok && i < shared.choiceFormIDs.size(); ++i) {
                ok = shared.choiceFormIDs[i] == d.topicLinks[i].topicFormID;
            }
            for (size_t i = 0; ok && i < shared.linkFromFormIDs.size(); ++i) {
                ok = shared.linkFromFormIDs[i] == d.topicFlags[i].flagFormID;
            }
            size_t trdtCount = 0;
            for (const auto& sub : rec.subRecords) {
                if (std::memcmp(sub.tag, "TRDT", 4) == 0) trdtCount++;
            }
            if (d.responses.size() != trdtCount) ok = false;
            if (ok && trdtCount > 0) {
                ok = d.responses[0].emotionType == shared.emotionType &&
                     d.responses[0].emotionValue == shared.emotionValue &&
                     d.responses[0].responseNumber == shared.responseNumber;
            }
            if (ok) matched++;
            else {
                mismatched++;
                if (firstMismatch == 0) firstMismatch = raw.formID;
            }
        }
        record("INFO parity DialogueRecordParser == decodeInfoRecord (19278)",
               rawInfos.size() == 19278 && badRaw == 0 && matched == 19278 &&
                   mismatched == 0,
               std::to_string(matched) + "/" + std::to_string(rawInfos.size()) +
                   " badRaw=" + std::to_string(badRaw) +
                   " mismatch=0x" + std::to_string(firstMismatch));
    }

    // ---- Consumer wiring: QuestData.questRecord -> QuestFlowController ----
    {
        const auto* previousEsm = oblivion::activeESMManager();
        oblivion::setActiveESMManager(&mgr);
        const oblivion::QuestData* divide = mgr.findQuest(0x00081DD5);
        const oblivion::QuestData* withConditions = nullptr;
        for (const auto& q : mgr.getAllQuests()) {
            if (!q.questRecord.conditions.empty() && !q.questRecord.stages.empty()) {
                withConditions = &q;
                break;
            }
        }
        record("QUST 0x00081DD5 present for flow bridge", divide != nullptr);
        if (divide) {
            QuestFlowController flow;
            QuestRecord minimal;
            minimal.formID = divide->formID;
            minimal.fullName = "Localized Name";
            minimal.editorID = divide->editorID;
            minimal.questFlags = divide->flags;
            minimal.priority = divide->priority;
            flow.registerQuest(minimal);
            const QuestFlowEntry* entry = flow.getQuestFlow(divide->formID);
            const QuestRecord* stageRec =
                flow.getStageManager()->getQuestRecord(divide->formID);
            const size_t wantStages = divide->questRecord.stages.size();
            const size_t wantConds = divide->questRecord.conditions.size();
            const size_t wantTargets = divide->questRecord.targets.size();
            bool condOk = withConditions != nullptr;
            if (withConditions) {
                QuestRecord cminimal;
                cminimal.formID = withConditions->formID;
                cminimal.editorID = withConditions->editorID;
                cminimal.questFlags = withConditions->flags;
                cminimal.priority = withConditions->priority;
                flow.registerQuest(cminimal);
                const QuestFlowEntry* centry = flow.getQuestFlow(withConditions->formID);
                const QuestRecord* crec =
                    flow.getStageManager()->getQuestRecord(withConditions->formID);
                condOk = centry && crec &&
                    centry->record.conditions.size() ==
                        withConditions->questRecord.conditions.size() &&
                    !centry->record.conditions.empty() &&
                    crec->conditions.size() ==
                        withConditions->questRecord.conditions.size();
            }
            const bool ok = entry && stageRec && condOk &&
                entry->record.fullName == "Localized Name" &&
                entry->record.stages.size() == wantStages &&
                entry->record.conditions.size() == wantConds &&
                entry->record.targets.size() == wantTargets &&
                stageRec->stages.size() == wantStages &&
                stageRec->conditions.size() == wantConds &&
                wantStages > 0 && wantTargets > 0;
            record("QuestFlowController pulls QuestData.questRecord stages/conditions",
                   ok,
                   entry ? std::to_string(entry->record.stages.size()) + "/" +
                               std::to_string(entry->record.conditions.size()) + "/" +
                               std::to_string(entry->record.targets.size()) +
                               "/condQuest=" + (withConditions ? "yes" : "no")
                         : "missing");

            // v1022 §5: the EXE has no per-frame stage auto-advance scan.
            QuestStageManager stages;
            QuestRecord rec;
            rec.formID = 0x12345678;
            QuestStageEntry s10;
            s10.stageIndex = 10;
            rec.stages.push_back(s10);
            QuestStageEntry s20;
            s20.stageIndex = 20;
            rec.stages.push_back(s20);
            stages.registerQuest(rec);
            stages.setStage(rec.formID, 10);
            stages.update(0.016f);
            record("QuestStageManager does not auto-advance stages",
                   stages.getCurrentStage(rec.formID) == 10,
                   std::to_string(stages.getCurrentStage(rec.formID)));
        }
        oblivion::setActiveESMManager(previousEsm);
    }

    // ---- Consumer wiring: InfoData.conditions -> DialogueRecordParser/DialogueIntegration ----
    {
        size_t infos = 0, conds = 0, mismatched = 0, filterDecoded = 0;
        for (const auto& dialog : mgr.getAllDialogs()) {
            for (const auto& esmInfo : dialog.infos) {
                ++infos;
                const oblivion::dialogue::DialogueInfoRecord conv =
                    oblivion::dialogue::DialogueRecordParser::fromInfoData(esmInfo);
                conds += conv.conditions.size();
                if (conv.conditions.size() != esmInfo.conditions.size()) mismatched++;
                bool same = conv.conditions.size() == esmInfo.conditions.size();
                for (size_t i = 0; same && i < conv.conditions.size(); ++i) {
                    const auto& a = esmInfo.conditions[i];
                    const auto& b = conv.conditions[i];
                    same = a.functionIndex == b.functionIndex &&
                           a.comparisonValue == b.comparisonValue &&
                           a.param1 == b.param1 && a.param2 == b.param2;
                }
                if (!same) mismatched++;
                if (conv.filterNPCFormID != 0 || conv.filterGender != 0xFF ||
                    conv.filterRaceFormID != 0 || conv.filterClassFormID != 0 ||
                    conv.filterFactionFormID != 0 || conv.filterFactionRankMin != -1 ||
                    conv.filterLevelMin >= 0.0f || conv.filterLevelMax >= 0.0f ||
                    conv.filterSkillID != 0xFFFF) {
                    filterDecoded++;
                }
            }
        }
        record("Dialogue fromInfoData condition parity + filter fields (19278)",
               infos == 19278 && mismatched == 0 && conds > 0 && filterDecoded > 0,
               std::to_string(infos) + "/mismatch=" + std::to_string(mismatched) +
                   "/conds=" + std::to_string(conds) +
                   "/filter=" + std::to_string(filterDecoded));
    }

    // ---- Consumer wiring: REFR XLOC/XOWN/XRNK -> lockpick / crime / container ----
    {
        const auto& refs = mgr.getAllReferences();
        size_t lockedRefs = 0, rankedRefs = 0;
        const oblivion::ReferenceData* ownerLock = nullptr;
        for (const auto& ref : refs) {
            if (!ref.extra) continue;
            if (ref.extra->hasLock) lockedRefs++;
            if (ref.extra->hasOwnerRank) rankedRefs++;
            if (ref.formID == 0x00065420) ownerLock = &ref;
        }
        record("REFR XLOC 2866 / XRNK 111 corpus counts",
               lockedRefs == 2866 && rankedRefs == 111,
               std::to_string(lockedRefs) + "/" + std::to_string(rankedRefs));
        record("REFR 0x00065420 owner+lock pin",
               ownerLock && ownerLock->extra && ownerLock->extra->hasLock &&
               ownerLock->extra->lockLevel == 30 &&
               ownerLock->extra->lockFlags == 0x04 &&
               ownerLock->extra->ownerFormID == 0x0001CF76,
               ownerLock ? std::to_string(ownerLock->extra->ownerFormID) : "missing");

        auto& lp = game::LockpickSystem::getInstance();
        lp.initialize();
        const bool mapOk =
            game::LockpickSystem::difficultyForLockLevel(7) ==
                game::LockDifficulty::VERY_EASY &&
            game::LockpickSystem::difficultyForLockLevel(30) ==
                game::LockDifficulty::MEDIUM &&
            game::LockpickSystem::difficultyForLockLevel(100) ==
                game::LockDifficulty::VERY_HARD &&
            game::LockpickSystem::difficultyForLockLevel(101) ==
                game::LockDifficulty::IMPOSSIBLE;
        bool started = false;
        if (ownerLock) {
            started = lp.startLockpickFromReference(*ownerLock, 0) &&
                      lp.getLockState().lockId == 0x00065420 &&
                      lp.getLockState().lockLevel == 30 &&
                      lp.getLockState().ownerFormID == 0x0001CF76;
            lp.cancelLockpick();
        }
        record("LockpickSystem XLOC lock level/owner bridge",
               mapOk && started, std::to_string(started));

        oblivion::ReferenceData keyRef;
        keyRef.formID = 0x12345679;
        keyRef.extra = std::make_unique<oblivion::ReferenceData::Extra>();
        keyRef.extra->hasLock = true;
        keyRef.extra->lockLevel = 7;
        keyRef.extra->lockKeyFormID = 0x0000ABCD;
        const bool keyOpened = lp.startLockpickFromReference(keyRef, 0x0000ABCD) &&
                               lp.isLockOpen();
        record("LockpickSystem matching XLOC key opens lock", keyOpened);

        Container container(std::make_shared<WorldObject>());
        if (ownerLock) container.applyReferenceData(*ownerLock);
        const bool containerOk =
            container.isLocked() && container.getLockLevel() == 30 &&
            container.getOwnerFormID() == 0x0001CF76;
        if (ownerLock) {
            container.unlockWithKey(0x0000ABCD);
            record("Container XLOC/XOWN bridge",
                   containerOk && container.isLocked(),
                   std::to_string(container.getOwnerFormID()));
        } else {
            record("Container XLOC/XOWN bridge", false, "missing ref");
        }

        auto& crime = game::CrimeReputationSystem::getInstance();
        const bool theft = ownerLock && crime.isReferenceTheft(*ownerLock, 0x14) &&
                           !crime.isReferenceTheft(*ownerLock, 0x0001CF76);
        oblivion::ReferenceData rankedRef;
        rankedRef.extra = std::make_unique<oblivion::ReferenceData::Extra>();
        rankedRef.extra->ownerFormID = 0x0001CF76;
        rankedRef.extra->hasOwnerRank = true;
        rankedRef.extra->ownerRank = 2;
        const bool rankExempt =
            !crime.isReferenceTheft(rankedRef, 0x14, 2, true) &&
            crime.isReferenceTheft(rankedRef, 0x14, 1, true);
        record("CrimeReputationSystem XOWN/XRNK theft decision",
               theft && rankExempt, std::to_string(theft));
    }

    // ---- Consumer wiring: PACK conditions -> runtime CTDA ----
    {
        const oblivion::AIPackageData* pack = mgr.findPackage(0x0002930D);
        ai::AIPackage runtime;
        const int copied = pack ? ai::applyEsmConditions(*pack, runtime) : -1;
        const bool ok = pack && pack->conditions.size() == 2 && copied == 2 &&
                        runtime.ctdaConditions.size() == 2 &&
                        runtime.ctdaConditions[0].function_index == 45 &&
                        runtime.ctdaConditions[0].param1 == 20 &&
                        runtime.ctdaConditions[0].compare_float() == 1.0f &&
                        runtime.ctdaConditions[1].function_index == 67 &&
                        runtime.ctdaConditions[1].param1 == 0x000280AA;
        record("applyEsmConditions 0x2930D CTDT/CTDA -> runtime", ok,
               std::to_string(copied));
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    std::printf("[EsmBehaviorTests] finished in %.1f ms\n",
                std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}
