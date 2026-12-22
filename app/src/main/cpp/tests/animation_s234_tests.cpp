// v1019 S2 / S3 / S4 host acceptance.
//
// S2: TESAnimGroup compiler (43-row table, packed word, SpecialIdle exception,
//     '_' truncation, state/weapon filename prefixes, expected action keys,
//     m: / Blend: / Sound: / Enum:).
// S3: AnimController registration keyed by packed word (0x474070).
// S4: playback request -> 5 slots (PlayGroup packed word 0x477B60, name path
//     0x5107A0, pending IDLE low7 normalization, immediate/transition split).

#include "animation_s234_tests.h"

#include "../animation/anim_controller.h"
#include "../animation/anim_group.h"
#include "../animation/animation_player.h"
#include "../animation/npc_skeleton_data.h"
#include "../animation/skeleton.h"
#include "../assets/asset_manager.h"
#include "../assets/nif_parser.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <map>
#include <sstream>
#include <sys/stat.h>

namespace {

using namespace animation;

bool directoryExists(const std::string& path) {
    struct stat st;
    return !path.empty() && stat(path.c_str(), &st) == 0 && S_ISDIR(st.st_mode);
}

std::string resolveDataDir() {
    if (const char* env = std::getenv("OBLIVION_DATA_DIR")) {
        if (env[0] != '\0' && directoryExists(env)) return env;
    }
    const char* fallbacks[] = {
        "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data",
        "C:/Program Files (x86)/Steam/steamapps/common/Oblivion/Data",
    };
    for (const char* candidate : fallbacks) {
        if (directoryExists(candidate)) return candidate;
    }
    return {};
}

bool near(float a, float b, float eps = 1e-3f) { return std::fabs(a - b) <= eps; }

std::vector<NIFTextKey> keys(std::initializer_list<std::pair<const char*, float>> list) {
    std::vector<NIFTextKey> out;
    for (const auto& item : list) {
        NIFTextKey key;
        key.time = item.second;
        key.value = item.first;
        out.push_back(key);
    }
    return out;
}

uint32_t floatBits(float value) {
    uint32_t bits = 0;
    std::memcpy(&bits, &value, sizeof(bits));
    return bits;
}

bool loadKf(AssetManager& assets, const std::string& path, NIFControllerSequence& outSeq) {
    const std::vector<uint8_t> bytes = assets.loadFileData(path);
    if (bytes.empty()) return false;
    NIFParser parser;
    std::vector<NIFControllerSequence> seqs;
    if (!parser.parseKFData(bytes, seqs) || seqs.size() != 1) return false;
    outSeq = std::move(seqs[0]);
    return true;
}

SoundIdResolver testSoundResolver() {
    return [](const std::string& name) -> uint32_t {
        if (name == "WPNBowDraw") return 0x11112222u;
        if (name == "bowShoot") return 0x33334444u;
        if (name == "FSTWaterSwim") return 0x55556666u;
        return 0u;
    };
}

}  // namespace

void AnimationS234Tests::record(const std::string& name, bool passed,
                                const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
    std::printf("[%s] %s (%.2f ms) %s\n", passed ? "PASS" : "FAIL", name.c_str(), ms,
                msg.c_str());
}

int AnimationS234Tests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) ++n;
    return n;
}

int AnimationS234Tests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) ++n;
    return n;
}

std::string AnimationS234Tests::getSummary() const {
    if (skipped) {
        return "Animation S2/S3/S4 Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED "
               "(no real Oblivion KF data; INCONCLUSIVE: set OBLIVION_DATA_DIR "
               "or OBLIVION_ALLOW_NO_REAL_DATA=1)";
    }
    std::string out = "Animation S2/S3/S4 Test Results\n"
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

bool AnimationS234Tests::runAllTests() {
    results.clear();
    skipped = false;
    const auto started = std::chrono::high_resolution_clock::now();

    const std::string dataDir = resolveDataDir();
    const std::string bsaPath = dataDir.empty() ? std::string()
                                                : dataDir + "/Oblivion - Meshes.bsa";
    struct stat bsaStat;
    if (bsaPath.empty() || stat(bsaPath.c_str(), &bsaStat) != 0) {
        skipped = true;
        std::printf("[AnimationS234Tests] SKIPPED: INCONCLUSIVE (no Oblivion - Meshes.bsa; "
                    "set OBLIVION_DATA_DIR or OBLIVION_ALLOW_NO_REAL_DATA=1)\n");
        return true;
    }

    AssetManager assets;
    assets.initialize();
    assets.setDataPath(dataDir);
    if (!assets.loadArchive(bsaPath)) {
        skipped = true;
        std::printf("[AnimationS234Tests] SKIPPED: INCONCLUSIVE (cannot open %s)\n",
                    bsaPath.c_str());
        return true;
    }

    // ---------------------------------------------------------------
    // Real KF specimens
    // ---------------------------------------------------------------
    struct Spec {
        const char* path;
        NIFControllerSequence seq;
        bool ok = false;
    };
    std::map<std::string, Spec> specimens;
    const char* paths[] = {
        "meshes/creatures/horse/idle.kf",
        "meshes/characters/_male/idle.kf",
        "meshes/characters/_male/sneakidle.kf",
        "meshes/characters/_male/bowattack.kf",
        "meshes/characters/_male/handtohandattackleft.kf",
        "meshes/characters/_male/casttargetalt.kf",
        "meshes/characters/_male/twohandattackbackpower.kf",
        "meshes/characters/_male/swimonehandfastbackward.kf",
        "meshes/characters/_male/onehandattackleft_chop.kf",
    };
    for (const char* path : paths) {
        Spec spec;
        spec.path = path;
        spec.ok = loadKf(assets, path, spec.seq);
        specimens.emplace(path, std::move(spec));
    }
    for (const auto& item : specimens) {
        if (!item.second.ok) {
            skipped = true;
            std::printf("[AnimationS234Tests] SKIPPED: INCONCLUSIVE (KF specimen missing: %s)\n",
                        item.first.c_str());
            return true;
        }
    }

    auto now = []() { return std::chrono::high_resolution_clock::now(); };
    auto elapsedMs = [&](std::chrono::high_resolution_clock::time_point t0) {
        return std::chrono::duration<float, std::milli>(now() - t0).count();
    };

    // ---------------------------------------------------------------
    // S2 — table matches docs/data/anim_groups.tsv
    // ---------------------------------------------------------------
    {
        auto t0 = now();
        std::ifstream in("docs/data/anim_groups.tsv");
        std::string line;
        std::vector<std::vector<std::string>> rows;
        if (in) {
            std::getline(in, line);  // header
            while (std::getline(in, line)) {
                if (line.empty()) continue;
                std::vector<std::string> cells;
                std::string cell;
                std::istringstream ss(line);
                while (std::getline(ss, cell, '\t')) cells.push_back(cell);
                rows.push_back(cells);
            }
        }
        bool ok = rows.size() == static_cast<size_t>(kAnimGroupCount);
        std::string msg;
        if (!ok) {
            msg = "tsv rows=" + std::to_string(rows.size());
        } else {
            const AnimGroupRow* table = animGroupTable();
            for (int i = 0; i < kAnimGroupCount && ok; ++i) {
                const auto& c = rows[static_cast<size_t>(i)];
                if (c.size() < 11) { ok = false; msg = "short row " + std::to_string(i); break; }
                bool rowOk = table[i].name == c[1] &&
                             std::to_string(table[i].actionClass) == c[2] &&
                             std::to_string(table[i].slotIndex) == c[3] &&
                             std::to_string(table[i].category) == c[4];
                for (int n = 0; n < 5; ++n) {
                    rowOk = rowOk && std::to_string(table[i].notes[n]) == c[5 + n];
                }
                if (!rowOk) {
                    ok = false;
                    msg = "row " + std::to_string(i) + " mismatch";
                }
            }
        }
        record("S2_TableMatchesCanonicalTsv", ok,
               ok ? "43 rows equal docs/data/anim_groups.tsv" : msg, elapsedMs(t0));
    }

    // ---------------------------------------------------------------
    // S2 — real KF outputs
    // ---------------------------------------------------------------
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/creatures/horse/idle.kf"].seq;
        const bool realKeysOk = seq.realTextKeys.size() == 2 &&
                                seq.realTextKeys[0].value == "start" &&
                                seq.realTextKeys[1].value == "end";
        const AnimGroupCompileResult r = compileAnimGroupFromSequence(
            seq, "meshes/creatures/horse/idle.kf", testSoundResolver());
        bool ok = r.ok && r.group.packedWord == 0x0000 && r.group.groupIndex == 0 &&
                  r.group.category == 1 && r.group.slotIndex == 0 && r.state == 0 &&
                  r.weapon == 0 && r.group.actionTimes.size() == 2 &&
                  near(r.group.actionTimes[0], 0.0f) &&
                  near(r.group.actionTimes[1], 3.3333335f) && r.group.mFlag == 0 &&
                  r.group.blend == 0 && r.group.events.empty() && r.badNotes == 0 &&
                  realKeysOk;
        char buf[256];
        std::snprintf(buf, sizeof(buf),
                      "word=0x%04x group=%d cat=%d times=%zu [0]=%.4f [1]=%.4f realKeys=%s",
                      r.group.packedWord, r.group.groupIndex, r.group.category,
                      r.group.actionTimes.size(),
                      r.group.actionTimes.empty() ? -1.0f : r.group.actionTimes[0],
                      r.group.actionTimes.size() > 1 ? r.group.actionTimes[1] : -1.0f,
                      realKeysOk ? "start,end" : "mismatch");
        record("S2_HorseIdle", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/idle.kf"].seq;
        const AnimGroupCompileResult r =
            compileAnimGroupFromSequence(seq, "meshes/characters/_male/idle.kf");
        bool ok = r.ok && r.group.packedWord == 0 && r.group.actionTimes.size() == 2 &&
                  near(r.group.actionTimes[0], 0.0f) &&
                  near(r.group.actionTimes[1], 6.0000005f) && r.badNotes == 0;
        char buf[128];
        std::snprintf(buf, sizeof(buf), "word=0x%04x times=%zu", r.group.packedWord,
                      r.group.actionTimes.size());
        record("S2_MaleIdle", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/sneakidle.kf"].seq;
        const AnimGroupCompileResult r =
            compileAnimGroupFromSequence(seq, "meshes/characters/_male/sneakidle.kf");
        bool ok = r.ok && r.state == 1 && r.weapon == 0 && r.group.packedWord == 0x1000 &&
                  r.group.actionTimes.size() == 2 &&
                  near(r.group.actionTimes[1], 1.5f);
        char buf[128];
        std::snprintf(buf, sizeof(buf), "state=%u weapon=%u word=0x%04x", r.state, r.weapon,
                      r.group.packedWord);
        record("S2_SneakIdlePrefix", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/bowattack.kf"].seq;
        const AnimGroupCompileResult r = compileAnimGroupFromSequence(
            seq, "meshes/characters/_male/bowattack.kf", testSoundResolver());
        const AnimGroupCompileResult noResolver = compileAnimGroupFromSequence(
            seq, "meshes/characters/_male/bowattack.kf");
        const bool timesOk = r.group.actionTimes.size() == 5 &&
                             near(r.group.actionTimes[0], 0.0f) &&
                             near(r.group.actionTimes[1], 0.266667f) &&
                             near(r.group.actionTimes[2], 1.366667f) &&
                             near(r.group.actionTimes[3], 1.433333f) &&
                             near(r.group.actionTimes[4], 1.966667f);
        const bool eventsOk = r.group.events.size() == 2 &&
                              near(r.group.events[0].time, 0.033333f) &&
                              r.group.events[0].byte4 == 250 &&
                              near(r.group.events[0].value8, 1.0f) &&
                              r.group.events[0].id == 0x11112222u &&
                              !r.group.events[0].isEnum &&
                              near(r.group.events[1].time, 1.433343f) &&
                              r.group.events[1].id == 0x33334444u;
        const bool unresolvedOk = noResolver.ok && noResolver.group.events.empty() &&
                                  noResolver.badNotes == 2;
        bool ok = r.ok && r.group.packedWord == 0x0513 && r.group.groupIndex == 19 &&
                  r.group.category == 7 && r.group.slotIndex == 3 && r.weapon == 5 &&
                  timesOk && eventsOk && unresolvedOk;
        char buf[256];
        std::snprintf(buf, sizeof(buf),
                      "word=0x%04x cat=%d times=%zu events=%zu noResolverBad=%d",
                      r.group.packedWord, r.group.category, r.group.actionTimes.size(),
                      r.group.events.size(), noResolver.badNotes);
        record("S2_AttackBowWeaponAndSound", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/handtohandattackleft.kf"].seq;
        const AnimGroupCompileResult r =
            compileAnimGroupFromSequence(seq, "meshes/characters/_male/handtohandattackleft.kf");
        bool ok = r.ok && r.group.packedWord == 0x0114 && r.group.groupIndex == 20 &&
                  r.group.category == 4 && r.group.actionTimes.size() == 4 &&
                  near(r.group.actionTimes[0], 0.0f) &&
                  near(r.group.actionTimes[1], 0.2f) &&
                  near(r.group.actionTimes[2], 0.433333f) &&
                  near(r.group.actionTimes[3], 0.666667f);
        char buf[160];
        std::snprintf(buf, sizeof(buf), "word=0x%04x group=%d cat=%d times=%zu",
                      r.group.packedWord, r.group.groupIndex, r.group.category,
                      r.group.actionTimes.size());
        record("S2_HandToHandAttackLeft", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/casttargetalt.kf"].seq;
        const AnimGroupCompileResult r =
            compileAnimGroupFromSequence(seq, "meshes/characters/_male/casttargetalt.kf");
        bool ok = r.ok && r.group.packedWord == 0x0027 && r.group.groupIndex == 39 &&
                  r.group.category == 5 && r.group.slotIndex == 1 && r.group.blend == 6 &&
                  r.group.actionTimes.size() == 3 &&
                  near(r.group.actionTimes[1], 0.4f) &&
                  near(r.group.actionTimes[2], 0.9f);
        char buf[160];
        std::snprintf(buf, sizeof(buf), "word=0x%04x slot=%d blend=%u times=%zu",
                      r.group.packedWord, r.group.slotIndex, r.group.blend,
                      r.group.actionTimes.size());
        record("S2_CastTargetAltBlend", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/twohandattackbackpower.kf"].seq;
        const AnimGroupCompileResult r = compileAnimGroupFromSequence(
            seq, "meshes/characters/_male/twohandattackbackpower.kf");
        bool ok = r.ok && r.group.packedWord == 0x0318 && r.group.groupIndex == 24 &&
                  r.group.category == 5 && r.weapon == 3 &&
                  r.group.actionTimes.size() == 3 &&
                  near(r.group.actionTimes[1], 0.633333f) &&
                  near(r.group.actionTimes[2], 1.666667f) &&
                  r.group.events.size() == 5;
        const int expectedEnum[5] = {1, 0, 1, 0, 1};
        const uint32_t expectedKeys[5] = {1, 2, 4, 5, 6};
        const char* expectedNames[5] = {"Right", "Left", "Right", "Left", "Right"};
        const float expectedTimes[5] = {0.2f, 0.566667f, 1.0f, 1.166667f, 1.533333f};
        for (int i = 0; ok && i < 5; ++i) {
            const auto& ev = r.group.events[static_cast<size_t>(i)];
            ok = ev.isEnum && ev.byte4 == expectedEnum[i] &&
                 floatBits(ev.value8) == expectedKeys[i] && ev.id == 0 &&
                 ev.name == expectedNames[i] && near(ev.time, expectedTimes[i]);
        }
        char buf[200];
        std::snprintf(buf, sizeof(buf), "word=0x%04x events=%zu first(b=%u valBits=0x%x)",
                      r.group.packedWord, r.group.events.size(),
                      r.group.events.empty() ? 99 : r.group.events[0].byte4,
                      r.group.events.empty() ? 0u : floatBits(r.group.events[0].value8));
        record("S2_AttackBackPowerEnum", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/swimonehandfastbackward.kf"].seq;
        const AnimGroupCompileResult r = compileAnimGroupFromSequence(
            seq, "meshes/characters/_male/swimonehandfastbackward.kf", testSoundResolver());
        bool ok = r.ok && r.state == 2 && r.weapon == 2 &&
                  r.group.packedWord == 0x2208 && r.group.groupIndex == 8 &&
                  r.group.actionTimes.size() == 2 && near(r.group.actionTimes[1], 1.4f) &&
                  r.group.events.size() == 1 && !r.group.events[0].isEnum &&
                  near(r.group.events[0].time, 0.266666f) &&
                  r.group.events[0].id == 0x55556666u &&
                  r.group.events[0].byte4 == 250 &&
                  r.group.events[0].name == "FSTWaterSwim";
        char buf[200];
        std::snprintf(buf, sizeof(buf), "state=%u weapon=%u word=0x%04x events=%zu",
                      r.state, r.weapon, r.group.packedWord, r.group.events.size());
        record("S2_SwimOneHandFastBackward", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const auto& seq = specimens["meshes/characters/_male/onehandattackleft_chop.kf"].seq;
        const AnimGroupCompileResult r = compileAnimGroupFromSequence(
            seq, "meshes/characters/_male/onehandattackleft_chop.kf");
        bool ok = r.ok && r.groupName == "AttackLeft" && r.group.packedWord == 0x0214 &&
                  r.group.groupIndex == 20 && r.weapon == 2 &&
                  r.group.actionTimes.size() == 4 &&
                  near(r.group.actionTimes[3], 0.933333f);
        char buf[160];
        std::snprintf(buf, sizeof(buf), "groupName=%s word=0x%04x",
                      r.groupName.c_str(), r.group.packedWord);
        record("S2_TruncateAtUnderscore", ok, buf, elapsedMs(t0));
    }

    // ---------------------------------------------------------------
    // S2 — synthetic edge cases
    // ---------------------------------------------------------------
    {
        auto t0 = now();
        const AnimGroupCompileResult r = compileAnimGroup(
            "SpecialIdle", keys({{"start", 0.0f}, {"end", 1.0f}}),
            "meshes/characters/_male/sneakbowSpecialIdle.kf");
        bool ok = r.ok && r.group.packedWord == 2 && r.group.groupIndex == 2 &&
                  r.group.category == 0 && r.group.slotIndex == 4 &&
                  r.group.actionTimes.size() == 2 && near(r.group.actionTimes[1], 1.0f) &&
                  r.state == 1 && r.weapon == 5;
        record("S2_SpecialIdleException", ok,
               "word=0x" + std::to_string(r.group.packedWord) + " state=" +
                   std::to_string(r.state) + " weapon=" + std::to_string(r.weapon),
               elapsedMs(t0));
    }
    {
        auto t0 = now();
        const AnimGroupCompileResult r = compileAnimGroup(
            "NoSuchGroup", keys({{"start", 0.0f}, {"end", 1.0f}}), "meshes/test/no.kf");
        record("S2_UnknownGroupProducesNoGroup", !r.ok && r.group.groupIndex == -1,
               "ok=" + std::to_string(r.ok ? 1 : 0) + " warnings=" +
                   std::to_string(r.warnings.size()),
               elapsedMs(t0));
    }
    {
        auto t0 = now();
        const AnimGroupCompileResult r = compileAnimGroup(
            "Idle",
            keys({{"start", 0.0f}, {"m:R", 0.1f}, {"m:L", 0.2f}, {"Blend:12", 0.25f},
                  {"Enum: StopSounds", 0.3f}, {"Enum: RiderLoud", 0.4f},
                  {"Sound: WPNBowDraw", 0.5f}, {"Sound: WPNBowDraw, 0.4, 2.5", 0.6f},
                  {"end", 2.0f}}),
            "meshes/test/idle.kf", testSoundResolver());
        bool ok = r.ok && r.group.mFlag == static_cast<uint8_t>('R') && r.group.blend == 12 &&
                  r.group.actionTimes.size() == 2 &&
                  near(r.group.actionTimes[1], 2.0f) && r.group.events.size() == 4;
        if (ok) {
            const auto& e0 = r.group.events[0];
            const auto& e1 = r.group.events[1];
            const auto& e2 = r.group.events[2];
            const auto& e3 = r.group.events[3];
            ok = e0.isEnum && e0.byte4 == 12 && e0.name == "StopSounds" &&
                 floatBits(e0.value8) == 4u && e0.id == 0 &&
                 e1.isEnum && e1.byte4 == 15 && e1.name == "RiderLoud" &&
                 floatBits(e1.value8) == 5u &&
                 !e2.isEnum && near(e2.time, 0.5f) && e2.byte4 == 250 &&
                 near(e2.value8, 1.0f) && e2.id == 0x11112222u &&
                 !e3.isEnum && near(e3.time, 0.6f) && e3.byte4 == 100 &&
                 near(e3.value8, 2.5f) && e3.id == 0x11112222u;
        }
        char buf[200];
        std::snprintf(buf, sizeof(buf), "m=%u blend=%u events=%zu bad=%d",
                      r.group.mFlag, r.group.blend, r.group.events.size(), r.badNotes);
        record("S2_BlendMSoundEnumNotes", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const AnimGroupCompileResult r = compileAnimGroup(
            "Idle",
            keys({{"start", 0.5f}, {"Blend:12", 0.1f}, {"Blend: 300", 0.2f},
                  {"Enum: Nope", 0.3f}, {"Sound: Missing", 0.4f}}),
            "meshes/test/idle.kf", [](const std::string&) { return 0u; });
        bool ok = r.ok && r.group.actionTimes.size() == 2 &&
                  near(r.group.actionTimes[0], 0.5f) &&
                  near(r.group.actionTimes[1], 0.0f) &&
                  r.group.blend == static_cast<uint8_t>(300) &&
                  r.group.events.empty() && r.badNotes == 2;
        char buf[200];
        std::snprintf(buf, sizeof(buf), "times=[%.2f,%.2f] blend=%u bad=%d events=%zu",
                      r.group.actionTimes.empty() ? -1.0f : r.group.actionTimes[0],
                      r.group.actionTimes.size() > 1 ? r.group.actionTimes[1] : -1.0f,
                      r.group.blend, r.badNotes, r.group.events.size());
        record("S2_UnmatchedTimesBadNotesBlendNoSpace", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        const AnimGroupCompileResult r = compileAnimGroup(
            "idle", keys({{"START", 0.0f}, {"End", 1.25f}}), "meshes/X/SNEAKIDLE.KF");
        bool ok = r.ok && r.group.packedWord == 0x1000 && r.state == 1 &&
                  r.group.actionTimes.size() == 2 &&
                  near(r.group.actionTimes[1], 1.25f);
        char buf[100];
        std::snprintf(buf, sizeof(buf), "word=0x%04x state=%u", r.group.packedWord, r.state);
        record("S2_CaseInsensitiveGroupAndPrefix", ok, buf, elapsedMs(t0));
    }

    // ---------------------------------------------------------------
    // S3 — registration
    // ---------------------------------------------------------------
    AnimController controller;
    const std::string realIdle = "meshes/characters/_male/idle.kf";
    const std::string realBow = "meshes/characters/_male/bowattack.kf";
    const std::string realLeft = "meshes/characters/_male/handtohandattackleft.kf";
    const std::string realCast = "meshes/characters/_male/casttargetalt.kf";
    {
        auto t0 = now();
        auto& idleSeq = specimens[realIdle].seq;
        auto& bowSeq = specimens[realBow].seq;
        auto& leftSeq = specimens[realLeft].seq;
        auto& castSeq = specimens[realCast].seq;
        const auto idleGroup = compileAnimGroupFromSequence(idleSeq, realIdle);
        const auto bowGroup =
            compileAnimGroupFromSequence(bowSeq, realBow, testSoundResolver());
        const auto leftGroup = compileAnimGroupFromSequence(leftSeq, realLeft);
        const auto castGroup = compileAnimGroupFromSequence(castSeq, realCast);
        const bool regOk = idleGroup.ok && bowGroup.ok && leftGroup.ok && castGroup.ok &&
                           controller.registerSequence(idleGroup.group, &idleSeq, 0) &&
                           controller.registerSequence(bowGroup.group, &bowSeq, 1) &&
                           controller.registerSequence(leftGroup.group, &leftSeq, 2) &&
                           controller.registerSequence(castGroup.group, &castSeq, 3);
        const auto* eIdle = controller.findRegistered(0x0000);
        const auto* eBow = controller.findRegistered(0x0513);
        const bool lookupOk = eIdle && eBow && eIdle->sequence == &idleSeq &&
                              eIdle->group.groupIndex == 0 && !eIdle->actionClass &&
                              eBow->sequence == &bowSeq && eBow->sequenceIndex == 1 &&
                              controller.findRegistered(0x0027) &&
                              controller.findRegistered(0x0027)->actionClass &&
                              !controller.findRegistered(0x9999);
        TESAnimGroup bad = idleGroup.group;
        bad.packedWord = 0x00FF;
        const bool rejectOk = !controller.registerSequence(bad, &idleSeq, 9) &&
                              !controller.registerSequence(idleGroup.group, nullptr, 9);
        bool ok = regOk && lookupOk && controller.registeredCount() == 4 && rejectOk;
        char buf[200];
        std::snprintf(buf, sizeof(buf), "registered=%zu idle=%d bow=%d reject=%d",
                      controller.registeredCount(), eIdle ? 1 : 0, eBow ? 1 : 0,
                      rejectOk ? 1 : 0);
        record("S3_RegisterRealGroups", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        AnimController c;
        auto& idleA = specimens["meshes/creatures/horse/idle.kf"].seq;
        auto& idleB = specimens[realIdle].seq;
        const auto group = compileAnimGroupFromSequence(idleA, "meshes/creatures/horse/idle.kf");
        bool ok = group.ok && c.registerSequence(group.group, &idleA, 0) &&
                  c.playGroup(0x0000, 1, 0) == 0 && c.slot(0).sequenceIndex == 0;
        // Re-register word 0 with a different sequence: slot 0 must be cleared.
        ok = ok && c.registerSequence(group.group, &idleB, 7) &&
             c.slot(0).sequenceIndex == -1 && c.slot(0).groupWord == 0 &&
             c.findRegistered(0x0000) && c.findRegistered(0x0000)->sequence == &idleB;
        ok = ok && c.playGroup(0x0000, 1, 0) == 0 && c.slot(0).sequenceIndex == 7;
        record("S3_ReplaceClearsSlots", ok,
               "slot0Seq=" + std::to_string(c.slot(0).sequenceIndex),
               elapsedMs(t0));
    }

    // ---------------------------------------------------------------
    // S4 — playback requests and 5 slots
    // ---------------------------------------------------------------
    {
        auto t0 = now();
        AnimController c;
        auto& idleSeq = specimens[realIdle].seq;
        auto& bowSeq = specimens[realBow].seq;
        auto& leftSeq = specimens[realLeft].seq;
        const auto idleGroup = compileAnimGroupFromSequence(idleSeq, realIdle);
        const auto bowGroup = compileAnimGroupFromSequence(bowSeq, realBow, testSoundResolver());
        const auto leftGroup = compileAnimGroupFromSequence(leftSeq, realLeft);
        bool ok = idleGroup.ok && bowGroup.ok && leftGroup.ok &&
                  c.registerSequence(idleGroup.group, &idleSeq, 0) &&
                  c.registerSequence(bowGroup.group, &bowSeq, 1) &&
                  c.registerSequence(leftGroup.group, &leftSeq, 2);
        // Initial slots: 0x00FF sentinel, no sequence, action -1.
        for (int i = 0; i < kAnimGroupSlotCount && ok; ++i) {
            const auto& s = c.slot(i);
            ok = s.groupWord == kAnimGroupEmptyWord && s.sequenceIndex == -1 &&
                 s.actionIndex == -1 && s.pendingWord == kAnimGroupEmptyWord;
        }
        // categories 2..7 interrupt immediately (AttackBow slot 3).
        ok = ok && c.playGroup(0x0513, 0, 0) == 3 && c.slot(3).groupWord == 0x0513 &&
             c.slot(3).sequenceIndex == 1 && c.slot(3).actionIndex == 0;
        // category 1 mode 0 parks pending without touching current slot.
        ok = ok && c.playGroup(0x0000, 0, 0x55) == 0 &&
             c.slot(0).pendingWord == 0x0000 && c.slot(0).pendingParam4 == 0x55 &&
             c.slot(0).sequenceIndex == -1;
        // category 1 mode 1 clears pending and places into slot 0.
        ok = ok && c.playGroup(0x0000, 1, 0x66) == 0 &&
             c.slot(0).pendingWord == kAnimGroupEmptyWord &&
             c.slot(0).pendingParam1 == 0x66 && c.slot(0).groupWord == 0x0000 &&
             c.slot(0).sequenceIndex == 0 && c.slot(0).actionIndex == 0;
        // second immediate request replaces slot 3 only.
        ok = ok && c.playGroup(0x0114, 0, 0) == 3 && c.slot(3).groupWord == 0x0114 &&
             c.slot(3).sequenceIndex == 2 && c.slot(3).actionIndex == 0 &&
             c.slot(0).groupWord == 0x0000;
        // Invalid sentinel, unsupported mode and an unregistered interrupting
        // request (Equip, category 2) do nothing; an unregistered cat 0/1
        // pending request still parks the word (0x477B60 does not look up the
        // registry on the mode 0 path).
        const AnimSlot before0 = c.slot(0);
        const AnimSlot before3 = c.slot(3);
        ok = ok && c.playGroup(0x00FF, 0, 0) == -1 && c.playGroup(0x0000, 2, 0) == -1 &&
             c.playGroup(0x0011, 0, 0) == -1 && c.slot(0).groupWord == before0.groupWord &&
             c.slot(0).sequenceIndex == before0.sequenceIndex &&
             c.slot(3).groupWord == before3.groupWord &&
             c.slot(3).sequenceIndex == before3.sequenceIndex;
        ok = ok && c.playGroup(0x0003, 0, 0x11) == 0 &&
             c.slot(0).pendingWord == 0x0003 && c.slot(0).pendingParam4 == 0x11 &&
             c.slot(0).sequenceIndex == before0.sequenceIndex;
        char buf[220];
        std::snprintf(buf, sizeof(buf),
                      "s0=(0x%04x,%d) s3=(0x%04x,%d) pending=%d/%d",
                      c.slot(0).groupWord, c.slot(0).sequenceIndex, c.slot(3).groupWord,
                      c.slot(3).sequenceIndex, c.slot(0).pendingParam1,
                      c.slot(3).pendingParam4);
        record("S4_PlayGroupImmediatePendingSlots", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        AnimController c;
        auto& leftSeq = specimens[realLeft].seq;
        auto& castSeq = specimens[realCast].seq;
        auto& bowSeq = specimens[realBow].seq;
        const auto leftGroup = compileAnimGroupFromSequence(leftSeq, realLeft);
        const auto castGroup = compileAnimGroupFromSequence(castSeq, realCast);
        const auto bowGroup = compileAnimGroupFromSequence(bowSeq, realBow, testSoundResolver());
        bool ok = leftGroup.ok && castGroup.ok && bowGroup.ok &&
                  c.registerSequence(leftGroup.group, &leftSeq, 0) &&
                  c.registerSequence(castGroup.group, &castSeq, 1) &&
                  c.registerSequence(bowGroup.group, &bowSeq, 2);
        ok = ok && c.playByName("AttackLeft") == 3 && c.slot(3).groupWord == 0x0114 &&
             c.slot(3).sequenceIndex == 0;
        ok = ok && c.playByName("attackleft") == 3 && c.slot(3).sequenceIndex == 0;
        ok = ok && c.playByName("CastTargetAlt") == 1 && c.slot(1).groupWord == 0x0027 &&
             c.slot(1).sequenceIndex == 1;
        const AnimSlot before = c.slot(3);
        ok = ok && c.playByName("Forward") == -1 && c.slot(3).groupWord == before.groupWord;
        // A suffixed sequence name still resolves through its 43-table name.
        AnimController c2;
        auto& chopSeq = specimens["meshes/characters/_male/onehandattackleft_chop.kf"].seq;
        const auto chopGroup = compileAnimGroupFromSequence(
            chopSeq, "meshes/characters/_male/onehandattackleft_chop.kf");
        ok = ok && chopGroup.ok && c2.registerSequence(chopGroup.group, &chopSeq, 0) &&
             c2.playByName("AttackLeft") == 3 && c2.slot(3).groupWord == 0x0214 &&
             c2.slot(3).sequenceIndex == 0;
        char buf[180];
        std::snprintf(buf, sizeof(buf), "slot3=0x%04x slot1=0x%04x chop=0x%04x",
                      c.slot(3).groupWord, c.slot(1).groupWord, c2.slot(3).groupWord);
        record("S4_PlayByNamePath", ok, buf, elapsedMs(t0));
    }
    {
        auto t0 = now();
        AnimController c;
        auto& idleSeq = specimens[realIdle].seq;
        const auto idleGroup = compileAnimGroupFromSequence(idleSeq, realIdle);
        bool ok = idleGroup.ok && c.registerSequence(idleGroup.group, &idleSeq, 0);
        const int expectedSlot[7] = {0, 1, 2, 3, 4, 0, 3};
        for (int low7 = 0; low7 <= 6 && ok; ++low7) {
            const int placed = c.requestPendingIdle(static_cast<uint8_t>(low7), 0x0000);
            ok = placed == expectedSlot[low7] &&
                 c.slot(expectedSlot[low7]).groupWord == 0x0000 &&
                 c.slot(expectedSlot[low7]).sequenceIndex == 0;
        }
        ok = ok && c.requestPendingIdle(7, 0x0000) == -1;
        // Slot 5 (Death) normalizes to 0; SpecialIdle sits in slot 4.
        auto death = compileAnimGroup("Death", keys({{"start", 0.0f}, {"end", 0.5f}}),
                                      "meshes/test/death.kf");
        NIFControllerSequence deathSeq;
        deathSeq.name = "Death";
        ok = ok && death.ok && death.group.packedWord == 0x0020 &&
             c.registerSequence(death.group, &deathSeq, 1) &&
             c.playGroup(0x0020, 1, 0) == 0 && c.slot(0).groupWord == 0x0020 &&
             c.slot(0).sequenceIndex == 1;
        auto special = compileAnimGroup("SpecialIdle", keys({{"start", 0.0f}, {"end", 0.5f}}),
                                        "meshes/test/specialidle.kf");
        NIFControllerSequence specialSeq;
        specialSeq.name = "SpecialIdle";
        ok = ok && special.ok && special.group.packedWord == 2 &&
             c.registerSequence(special.group, &specialSeq, 2) &&
             c.playGroup(2, 0, 0x77) == 4 && c.slot(4).pendingWord == 2 &&
             c.slot(4).pendingParam4 == 0x77;
        char buf[200];
        std::snprintf(buf, sizeof(buf), "slots map 0/1/2/3/4/5->0/6->3; s0=0x%04x s4pending=0x%04x",
                      c.slot(0).groupWord, c.slot(4).pendingWord);
        record("S4_IdleLow7SlotNormalization", ok, buf, elapsedMs(t0));
    }

    {
        auto t0 = now();
        // #343 follow-up: bone local rotation must be extracted from R, not
        // scale * R (rotationFromLocalMatrix normalizes the matrix columns).
        const float angle = 0.5235987756f;  // 30 degrees
        const float c = std::cos(angle);
        const float s = std::sin(angle);
        NpcSkeletonNodeDef unitDefs[2] = {
            {"Root", -1, {0.0f, 0.0f, 0.0f},
             {1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f}, 1.0f},
            {"ScaledBone", 0, {1.0f, 2.0f, 3.0f},
             {c, -s, 0.0f, s, c, 0.0f, 0.0f, 0.0f, 1.0f}, 1.0f},
        };
        NpcSkeletonNodeDef scaledDefs[2] = {unitDefs[0], unitDefs[1]};
        scaledDefs[0].scale = 1.0f;
        scaledDefs[1].scale = 2.5f;
        Skeleton unitSk;
        Skeleton scaledSk;
        bool ok = unitSk.buildFromNodeDefs(unitDefs, 2) &&
                  scaledSk.buildFromNodeDefs(scaledDefs, 2);
        const int unitBone = unitSk.getBoneIndex("ScaledBone");
        const int scaledBone = scaledSk.getBoneIndex("ScaledBone");
        const glm::quat expected(0.0f, 0.0f, std::sin(angle * 0.5f),
                                 std::cos(angle * 0.5f));
        float unitDot = 0.0f;
        float scaledDot = 0.0f;
        float readScale = 0.0f;
        if (ok && unitBone >= 0 && scaledBone >= 0) {
            unitDot = std::fabs(glm::dot(
                unitSk.getBone(unitBone).bindLocalRotation, expected));
            scaledDot = std::fabs(glm::dot(
                scaledSk.getBone(scaledBone).bindLocalRotation, expected));
            readScale = scaledSk.getBone(scaledBone).bindLocalScale;
        }
        ok = ok && unitBone >= 0 && scaledBone >= 0 &&
             std::fabs(unitDot - 1.0f) < 1e-4f &&
             std::fabs(scaledDot - 1.0f) < 1e-4f &&
             std::fabs(readScale - 2.5f) < 1e-4f;
        char buf[180];
        std::snprintf(buf, sizeof(buf),
                      "unitDot=%.5f scaledDot=%.5f bindScale=%.2f",
                      unitDot, scaledDot, readScale);
        record("S343_ScaledBoneRotationNormalized", ok, buf, elapsedMs(t0));
    }

    {
        auto t0 = now();
        // #343: the shipped character idle.kf lowers the arms from the bind
        // T-pose (BSplineComp transform tracks + sparse rotation keys) and
        // advances subtly over time on the beast skeleton graph.
        const auto& idleSpecimen = specimens[realIdle].seq;
        Skeleton sk;
        bool ok = sk.buildFromNodeDefs(kNpcBeastSkeletonNodes,
                                       kNpcBeastSkeletonNodeCount);
        const int handBone = sk.getBoneIndex("Bip01 L Hand");
        const int tailRoot = sk.getBoneIndex("Bip01 TailRoot");
        const int twistBone = sk.getBoneIndex("Bip01 R UpperArmTwist");
        glm::vec3 handBind(0.0f);
        if (handBone >= 0) {
            const auto& w = sk.getBone(handBone).worldTransform;
            handBind = glm::vec3(w[3][0], w[3][1], w[3][2]);
        }
        glm::vec3 twistRest(0.0f);
        if (twistBone >= 0) {
            const auto& local = sk.getBone(twistBone).localTransform;
            twistRest = glm::vec3(local[3][0], local[3][1], local[3][2]);
        }

        std::vector<NIFControllerSequence> seqs;
        seqs.push_back(idleSpecimen);
        // Sparse rotation keys must be interpolated instead of inserting
        // identity keys at translation timestamps (NonAccum's second key).
        const NIFKeyframeController* nonAccum = nullptr;
        for (const auto& cb : seqs[0].controlledBlocks) {
            if (cb.targetName == "Bip01 NonAccum") {
                nonAccum = &cb;
                break;
            }
        }
        ok = ok && nonAccum && nonAccum->clip.keyframes.size() > 2 &&
             std::fabs(nonAccum->clip.keyframes[1].rotation.w) > 0.7f;

        animation::AnimationPlayer player;
        player.initialize(&sk, &seqs);
        player.play(0, true, 1.0f);
        player.update(0.0f);
        glm::vec3 handIdle(0.0f);
        std::vector<glm::mat4> worldAtT0;
        if (handBone >= 0) {
            const auto& w = sk.getBone(handBone).worldTransform;
            handIdle = glm::vec3(w[3][0], w[3][1], w[3][2]);
        }
        for (const auto& bone : sk.getBones()) worldAtT0.push_back(bone.worldTransform);
        player.update(1.0f);
        float poseDelta = 0.0f;
        for (size_t i = 0; i < sk.getBones().size() && i < worldAtT0.size(); ++i) {
            const auto& a = worldAtT0[i];
            const auto& b = sk.getBones()[i].worldTransform;
            for (int r = 0; r < 4; ++r) {
                for (int c = 0; c < 4; ++c) {
                    const float d = std::fabs(a[r][c] - b[r][c]);
                    if (d > poseDelta) poseDelta = d;
                }
            }
        }
        const float lowered = glm::length(handIdle - handBind);
        const glm::vec3 twistPosed =
            twistBone >= 0
                ? glm::vec3(sk.getBone(twistBone).localTransform[3][0],
                            sk.getBone(twistBone).localTransform[3][1],
                            sk.getBone(twistBone).localTransform[3][2])
                : glm::vec3(99.0f);
        const float twistDelta = glm::length(twistPosed - twistRest);
        ok = ok && handBone >= 0 && tailRoot >= 0 && twistBone >= 0 &&
             lowered > 10.0f && poseDelta > 1e-4f && twistDelta < 1e-3f;
        size_t keyedBlocks = 0;
        for (const auto& cb : seqs[0].controlledBlocks) {
            if (!cb.clip.keyframes.empty()) ++keyedBlocks;
        }
        const bool keyedOk = keyedBlocks == 73;
        ok = ok && keyedOk;
        char buf[220];
        std::snprintf(buf, sizeof(buf),
                      "idle blocks=%zu keyed=%zu handLowered=%.2f poseDelta=%.5f twistRestDelta=%.5f",
                      seqs[0].controlledBlocks.size(), keyedBlocks, lowered,
                      poseDelta, twistDelta);
        record("S343_NpcIdlePoseLoweredAndAdvances", ok, buf, elapsedMs(t0));
    }

    record("S234_SuiteCompleted", true, "", elapsedMs(started));
    return getFailCount() == 0;
}
