// WEAP / CONT / CLAS layouts against the shipped Oblivion.esm.
//
// Values are the probe output in docs/evidence/esm_diff/probe_layouts.py:
// WEAP 1319 records with DATA=30, CONT 873 with DATA=5, CLAS 111 (52/48 split).
// The checks pin the fields that were wrong before the diff fix.

#include "esm_layout_tests.h"

#include "../assets/esm_reader.h"

#include <chrono>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iterator>

using oblivion::ActivatorData;
using oblivion::AlchemyData;
using oblivion::AmmoData;
using oblivion::ApparatusData;
using oblivion::AIPackageData;
using oblivion::BirthsignData;
using oblivion::BookData;
using oblivion::CellData;
using oblivion::ClassData;
using oblivion::ClimateData;
using oblivion::ClothingData;
using oblivion::CombatStyleData;
using oblivion::ContainerData;
using oblivion::CreatureData;
using oblivion::DialogData;
using oblivion::DoorData;
using oblivion::EffectShaderData;
using oblivion::EnchantmentData;
using oblivion::ESMFile;
using oblivion::FactionData;
using oblivion::FloraData;
using oblivion::GameSettingData;
using oblivion::GlobalVariableData;
using oblivion::GrassData;
using oblivion::HairData;
using oblivion::InfoData;
using oblivion::IdleAnimationData;
using oblivion::IngredientData;
using oblivion::KeyData;
using oblivion::LoadScreenData;
using oblivion::LandscapeTextureData;
using oblivion::LeveledListData;
using oblivion::LightData;
using oblivion::MagicEffectData;
using oblivion::MiscItemData;
using oblivion::QuestData;
using oblivion::RaceData;
using oblivion::ReferenceData;
using oblivion::RegionData;
using oblivion::RoadData;
using oblivion::SigilStoneData;
using oblivion::SoundData;
using oblivion::SkillData;
using oblivion::SoulGemData;
using oblivion::SpellData;
using oblivion::AnimationObjectData;
using oblivion::EyesData;
using oblivion::StaticData;
using oblivion::TerrainData;
using oblivion::TreeData;
using oblivion::WaterData;
using oblivion::WeatherData;
using oblivion::WeaponData;
using oblivion::WorldData;
using oblivion::script::ScriptData;
using oblivion::script::ScriptType;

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
    return {};
}

void putTag(std::vector<uint8_t>& v, const char* tag) {
    v.insert(v.end(), tag, tag + 4);
}

void putU32(std::vector<uint8_t>& v, uint32_t x) {
    v.push_back(static_cast<uint8_t>(x & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 8) & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 16) & 0xFF));
    v.push_back(static_cast<uint8_t>((x >> 24) & 0xFF));
}

// A minimal ESM with one 24 B LIGH record whose DATA is the leading 24 bytes
// of 0x000948E5 (v1028 negative control: Falloff 0.6f @16, FOV 100.0f @20).
// The fixed 24 B branch keeps those values; the old Value/Weight branch reads
// value=0x3f19999a / weight=100.0 and leaves Falloff/FOV at 1.0/90.0.
std::vector<uint8_t> buildTruncatedLightEsm() {
    const uint8_t data24[24] = {
        0xff, 0xff, 0xff, 0xff,  // Time s32 = -1
        0x8a, 0x02, 0x00, 0x00,  // Radius u32 = 650
        0x36, 0x74, 0x66, 0x00,  // Color u32 = 0x00667436
        0x00, 0x04, 0x00, 0x00,  // Flags u32 = 0x400
        0x9a, 0x99, 0x19, 0x3f,  // Falloff f32 = 0.6
        0x00, 0x00, 0xc8, 0x42   // FOV f32 = 100.0
    };
    std::vector<uint8_t> payload;
    putTag(payload, "DATA");
    payload.push_back(24);
    payload.push_back(0);
    payload.insert(payload.end(), data24, data24 + 24);

    std::vector<uint8_t> body;
    putTag(body, "LIGH");
    putU32(body, static_cast<uint32_t>(payload.size()));
    putU32(body, 0);            // flags: uncompressed
    putU32(body, 0x00001000);   // formID
    putU32(body, 0);            // version + unknown
    body.insert(body.end(), payload.begin(), payload.end());

    std::vector<uint8_t> esm;
    putTag(esm, "GRUP");
    putU32(esm, static_cast<uint32_t>(body.size() + 20));
    putTag(esm, "LIGH");
    putU32(esm, 0);             // groupType 0 = top level
    esm.push_back(0); esm.push_back(0);
    esm.push_back(0); esm.push_back(0);
    esm.insert(esm.end(), body.begin(), body.end());

    std::vector<uint8_t> out;
    putTag(out, "TES4");
    putU32(out, 0);             // empty payload
    putU32(out, 0);
    putU32(out, 0);
    putU32(out, 0);
    out.insert(out.end(), esm.begin(), esm.end());
    return out;
}

}  // namespace

void EsmLayoutTests::record(const std::string& name, bool passed,
                            const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int EsmLayoutTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int EsmLayoutTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string EsmLayoutTests::getSummary() const {
    if (skipped) {
        return "ESM Layout Test Results\n"
               "Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no ESM found: set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)";
    }
    std::string out = "ESM Layout Test Results\n"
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

bool EsmLayoutTests::runAllTests() {
    results.clear();
    skipped = false;
    const auto t0 = std::chrono::high_resolution_clock::now();

    const std::string esmPath = resolveEsmPath();
    if (esmPath.empty()) {
        skipped = true;
        std::printf("[EsmLayoutTests] 0 run / SKIPPED (no ESM found: "
                    "set OBLIVION_TEST_ESM or OBLIVION_DATA_DIR)\n");
        return true;
    }

    std::ifstream file(esmPath, std::ios::binary);
    std::vector<uint8_t> data((std::istreambuf_iterator<char>(file)),
                              std::istreambuf_iterator<char>());
    ESMFile esm;
    const bool parsed =
        !data.empty() && esm.parseFromMemory("Oblivion.esm", data.data(), data.size());
    record("real ESM parses", parsed);
    if (!parsed) {
        return getFailCount() == 0;
    }

    // WEAP: DATA 30 B, value/health/weight/damage at 16/20/24/28, type at 0.
    {
        record("WEAP count 1319", esm.getWeapons().size() == 1319,
               "got " + std::to_string(esm.getWeapons().size()));
        const WeaponData* w = nullptr;
        for (const auto& cand : esm.getWeapons()) {
            if (cand.formID == 0x000966A9) { w = &cand; break; }
        }
        record("WEAP 0x000966A9 found", w != nullptr);
        if (w) {
            record("WEAP type at +0", w->weaponType == 1,
                   std::to_string(w->weaponType));
            record("WEAP value at +16", w->value == 500, std::to_string(w->value));
            record("WEAP health at +20", w->health == 300, std::to_string(w->health));
            record("WEAP weight at +24", w->weight > 34.9f && w->weight < 35.1f,
                   std::to_string(w->weight));
            record("WEAP damage at +28", w->damage == 14, std::to_string(w->damage));
            record("WEAP speed@4/reach@8/ignores@12",
                   w->speed > 0.79f && w->speed < 0.81f &&
                   w->reach > 1.29f && w->reach < 1.31f &&
                   w->ignoresResistance == 1,
                   std::to_string(w->ignoresResistance));
        }
    }

    // CONT: DATA 5 B (flags u8, weight f32); CNTO is item+count; SNAM/QNAM.
    {
        record("CONT count 873", esm.getContainers().size() == 873,
               "got " + std::to_string(esm.getContainers().size()));
        const ContainerData* c = nullptr;
        for (const auto& cand : esm.getContainers()) {
            if (cand.formID == 0x000975F6) { c = &cand; break; }
        }
        record("CONT 0x000975F6 found", c != nullptr);
        if (c) {
            record("CONT flags from DATA+0", c->flags == 0,
                   std::to_string(c->flags));
            record("CONT weight from DATA+1", c->weight >= 0.0f && c->weight < 0.01f,
                   std::to_string(c->weight));
            record("CONT SNAM", c->openSoundID == 0x0008591C,
                   std::to_string(c->openSoundID));
            record("CONT QNAM", c->closeSoundID == 0x0008591D,
                   std::to_string(c->closeSoundID));
            record("CONT first CNTO item",
                   !c->items.empty() && c->items[0].itemFormID == 0x000A4970 &&
                   c->items[0].count == 3);
        }
    }

    // CLAS: 111 records, 52/48 DATA variants, attrs/skills at 0/0x0C.
    {
        record("CLAS count 111", esm.getClasses().size() == 111,
               "got " + std::to_string(esm.getClasses().size()));
        const ClassData* k = nullptr;
        for (const auto& cand : esm.getClasses()) {
            if (cand.formID == 0x0009712F) { k = &cand; break; }
        }
        record("CLAS 0x0009712F found", k != nullptr);
        if (k) {
            record("CLAS attributes at +0/+4",
                   k->primaryAttribute1 == 0 && k->primaryAttribute2 == 5);
            record("CLAS first skill at +0x0C", k->majorSkills[0] == 12,
                   std::to_string(k->majorSkills[0]));
            record("CLAS sixth skill at +0x20", k->majorSkills[5] == 29,
                   std::to_string(k->majorSkills[5]));
        }
        // 2026-12-15 probe: services +0x2C, teaches +0x30, max +0x31.
        const ClassData* trainer = nullptr;
        const ClassData* merchant = nullptr;
        const ClassData* playable = nullptr;
        for (const auto& cand : esm.getClasses()) {
            if (cand.formID == 0x0000CF06) trainer = &cand;
            if (cand.formID == 0x00082DD2) merchant = &cand;
            if (cand.formID == 0x00023C08) playable = &cand;
        }
        record("CLAS 0x0000CF06 SorcererTrainer found", trainer != nullptr);
        if (trainer) {
            record("CLAS services at +0x2C", trainer->services == 0x4000,
                   std::to_string(trainer->services));
            record("CLAS teaches at +0x30", trainer->teaches == 9,
                   std::to_string(static_cast<int>(trainer->teaches)));
            record("CLAS max training level at +0x31",
                   trainer->maxTrainingLevel == 40,
                   std::to_string(trainer->maxTrainingLevel));
        }
        record("CLAS 0x00082DD2 DarkMage found", merchant != nullptr);
        if (merchant) {
            record("CLAS services 0x3D9F at +0x2C", merchant->services == 0x3D9F,
                   std::to_string(merchant->services));
        }
        record("CLAS 0x00023C08 Nightblade found", playable != nullptr);
        if (playable) {
            record("CLAS flags u8 at +0x28", playable->flags == 1,
                   std::to_string(playable->flags));
        }
    }

    // SPEL: SPIT 16 B; flags is u8 at +12 (bytes +13..+15 are garbage padding),
    // level is u8 at +8 (+9..+11 garbage in two records); SCIT 4/12/16 B.
    {
        record("SPEL count 1137", esm.getSpells().size() == 1137,
               "got " + std::to_string(esm.getSpells().size()));
        const SpellData* invis = nullptr;
        const SpellData* trappable = nullptr;
        const SpellData* hostileScript = nullptr;
        const SpellData* paraScript = nullptr;
        int scriptCount = 0;
        for (const auto& cand : esm.getSpells()) {
            if (cand.hasScriptEffect) scriptCount++;
            if (cand.formID == 0x00096FF6) invis = &cand;
            if (cand.formID == 0x000018D2) trappable = &cand;
            if (cand.formID == 0x00081A56) paraScript = &cand;
            if (cand.formID == 0x00083EA6) hostileScript = &cand;
        }
        record("SPEL SCIT present on 89 spells", scriptCount == 89,
               "got " + std::to_string(scriptCount));
        record("SPEL 0x00096FF6 found", invis != nullptr);
        if (invis) {
            // SPIT = 03000000 0a000000 00000000 0bcdcdcd: u32 read at +12 would
            // be 0xCDCDCD0B, so 0x0B pins the u8 flags byte.
            record("SPEL flags u8 at SPIT+12", invis->flags == 0x0B,
                   std::to_string(invis->flags));
        }
        record("SPEL 0x000018D2 TrappableSpell found", trappable != nullptr);
        if (trappable) {
            // SPIT = ... 00 a2 23 2f ... : bytes +9..+11 are garbage; u32 level
            // would read 0x2F23A200, so 0 pins the u8 level at +8.
            record("SPEL level u8 at SPIT+8", trappable->level == 0,
                   std::to_string(trappable->level));
        }
        record("SPEL 0x00081A56 found", paraScript != nullptr);
        if (paraScript) {
            record("SPEL SCIT script FormID at +0",
                   paraScript->hasScriptEffect &&
                   paraScript->scriptEffectFormID == 0x00081A57,
                   std::to_string(paraScript->scriptEffectFormID));
            record("SPEL SCIT school at +4", paraScript->scriptEffectSchool == 0,
                   std::to_string(paraScript->scriptEffectSchool));
            record("SPEL SCIT visual code at +8", paraScript->scriptEffectCode == "PARA",
                   paraScript->scriptEffectCode);
            record("SPEL SCIT hostile at +12", paraScript->scriptEffectHostile == 0,
                   std::to_string(paraScript->scriptEffectHostile));
        }
        record("SPEL 0x00083EA6 found", hostileScript != nullptr);
        if (hostileScript) {
            record("SPEL SCIT hostile=1", hostileScript->hasScriptEffect &&
                   hostileScript->scriptEffectHostile == 1 &&
                   hostileScript->scriptEffectSchool == 2 &&
                   hostileScript->scriptEffectFormID == 0x000948DF,
                   std::to_string(hostileScript->scriptEffectHostile));
        }
    }

    // BOOK: ICON (zstring), SCRI (4 B FormID), ENAM (4 B FormID).
    {
        record("BOOK count 887", esm.getBooks().size() == 887,
               "got " + std::to_string(esm.getBooks().size()));
        const BookData* note = nullptr;
        const BookData* scroll = nullptr;
        int icons = 0, scripts = 0, enchants = 0;
        int enchantPointsCount = 0;
        for (const auto& cand : esm.getBooks()) {
            if (!cand.iconPath.empty()) icons++;
            if (cand.scriptFormID != 0) scripts++;
            if (cand.enchantmentFormID != 0) enchants++;
            if (cand.enchantmentPoints != 0) enchantPointsCount++;
            if (cand.formID == 0x0008D2FE) note = &cand;
            if (cand.formID == 0x0009190F) scroll = &cand;
        }
        record("BOOK ICON on 884 records", icons == 884, std::to_string(icons));
        record("BOOK SCRI on 112 records", scripts == 112, std::to_string(scripts));
        record("BOOK ENAM on 307 records", enchants == 307, std::to_string(enchants));
        record("BOOK ANAM on 17 records", enchantPointsCount == 17,
               std::to_string(enchantPointsCount));
        record("BOOK 0x0008D2FE found", note != nullptr);
        if (note) {
            record("BOOK ICON string",
                   note->iconPath == "Clutter\\IconNote.dds", note->iconPath);
            record("BOOK SCRI FormID", note->scriptFormID == 0x0008D301,
                   std::to_string(note->scriptFormID));
            record("BOOK no ENAM", note->enchantmentFormID == 0,
                   std::to_string(note->enchantmentFormID));
        }
        record("BOOK 0x0009190F found", scroll != nullptr);
        if (scroll) {
            record("BOOK ICON scroll string",
                   scroll->iconPath == "Clutter\\IconScroll1.dds", scroll->iconPath);
            record("BOOK ENAM FormID", scroll->enchantmentFormID == 0x00091910,
                   std::to_string(scroll->enchantmentFormID));
            record("BOOK ANAM u16", scroll->enchantmentPoints == 1,
                   std::to_string(scroll->enchantmentPoints));
            record("BOOK no SCRI", scroll->scriptFormID == 0,
                   std::to_string(scroll->scriptFormID));
        }
    }

    // ACTI: SNAM is a 4-byte SOUN FormID.
    {
        record("ACTI count 1252", esm.getActivators().size() == 1252,
               "got " + std::to_string(esm.getActivators().size()));
        const ActivatorData* torch = nullptr;
        int sounds = 0;
        for (const auto& cand : esm.getActivators()) {
            if (cand.soundFormID != 0) sounds++;
            if (cand.formID == 0x00079AA5) torch = &cand;
        }
        record("ACTI SNAM on 50 records", sounds == 50, std::to_string(sounds));
        record("ACTI 0x00079AA5 found", torch != nullptr);
        if (torch) {
            record("ACTI SNAM FormID", torch->soundFormID == 0x00097FC9,
                   std::to_string(torch->soundFormID));
        }
    }

    // INGR: DATA 4 B float weight; ENIT 8 B (value @0, flags u8 @4, pad);
    // ICON/SCRI; EFIT actorValue @20; SCIT 16 B.
    {
        record("INGR count 173", esm.getIngredients().size() == 173,
               "got " + std::to_string(esm.getIngredients().size()));
        const IngredientData* ingr = nullptr;
        const IngredientData* scripted = nullptr;
        for (const auto& cand : esm.getIngredients()) {
            if (cand.formID == 0x00097613) ingr = &cand;
            if (cand.formID == 0x0005589A) scripted = &cand;
        }
        record("INGR 0x00097613 found", ingr != nullptr);
        if (ingr) {
            record("INGR weight at DATA+0", ingr->weight > 0.09f && ingr->weight < 0.11f,
                   std::to_string(ingr->weight));
            record("INGR ENIT value at +0", ingr->value == 1,
                   std::to_string(ingr->value));
            record("INGR ENIT flags u8 at +4", ingr->enitFlags == 1,
                   std::to_string(ingr->enitFlags));
            record("INGR ICON", ingr->iconPath == "Clutter\\FlameStalk.dds",
                   ingr->iconPath);
            record("INGR SCRI", ingr->scriptFormID == 0x00040CBD,
                   std::to_string(ingr->scriptFormID));
            record("INGR 4 effects", ingr->effectCodes.size() == 4 &&
                   ingr->effectActorValues.size() == 4,
                   std::to_string(ingr->effectCodes.size()));
            record("INGR EFID code", !ingr->effectCodes.empty() &&
                   ingr->effectCodes[0] == "REHE",
                   ingr->effectCodes.empty() ? "" : ingr->effectCodes[0]);
            record("INGR EFIT actorValue at +20", !ingr->effectActorValues.empty() &&
                   ingr->effectActorValues[0] == 8,
                   std::to_string(ingr->effectActorValues.empty()
                                      ? 0 : ingr->effectActorValues[0]));
        }
        record("INGR 0x0005589A found", scripted != nullptr);
        if (scripted) {
            record("INGR SCIT script FormID",
                   scripted->hasScriptEffect &&
                   scripted->scriptEffectFormID == 0x000558C8,
                   std::to_string(scripted->scriptEffectFormID));
            record("INGR SCIT school/code/hostile",
                   scripted->scriptEffectSchool == 4 &&
                   scripted->scriptEffectCode == "COHU" &&
                   scripted->scriptEffectHostile == 1,
                   scripted->scriptEffectCode);
        }
    }

    // ALCH: DATA 4 B float weight; ENIT 8 B; ICON/SCRI/SCIT; EFIT actorValue.
    {
        record("ALCH count 253", esm.getAlchemy().size() == 253,
               "got " + std::to_string(esm.getAlchemy().size()));
        const AlchemyData* mead = nullptr;
        const AlchemyData* poison = nullptr;
        for (const auto& cand : esm.getAlchemy()) {
            if (cand.formID == 0x0007FC0F) mead = &cand;
            if (cand.formID == 0x00013205) poison = &cand;
        }
        record("ALCH 0x0007FC0F found", mead != nullptr);
        if (mead) {
            record("ALCH weight at DATA+0", mead->weight > 0.99f && mead->weight < 1.01f,
                   std::to_string(mead->weight));
            record("ALCH ENIT value at +0", mead->value == 2,
                   std::to_string(mead->value));
            record("ALCH ENIT flags u8 at +4", mead->enitFlags == 3,
                   std::to_string(mead->enitFlags));
            record("ALCH ICON", mead->iconPath == "Clutter\\IconBeer.dds",
                   mead->iconPath);
            record("ALCH SCRI", mead->scriptFormID == 0x00042BF5,
                   std::to_string(mead->scriptFormID));
            record("ALCH 3 effects + actorValue", mead->effectCodes.size() == 3 &&
                   mead->effectActorValues.size() == 3 &&
                   mead->effectCodes[0] == "DRAT" &&
                   mead->effectActorValues[0] == 1,
                   std::to_string(mead->effectActorValues.empty()
                                      ? 0 : mead->effectActorValues[0]));
        }
        record("ALCH 0x00013205 found", poison != nullptr);
        if (poison) {
            record("ALCH SCIT script FormID",
                   poison->hasScriptEffect && poison->scriptEffectFormID == 0x0001337A,
                   std::to_string(poison->scriptEffectFormID));
            record("ALCH SCIT school/code/hostile",
                   poison->scriptEffectSchool == 2 &&
                   poison->scriptEffectCode == "STRP" &&
                   poison->scriptEffectHostile == 1,
                   poison->scriptEffectCode);
        }
    }

    // MISC: DATA 8 B = value u32 @0 + weight f32 @4 (matches UESP; no
    // wbMISCActorValueDecider union case in 407 records); ICON / SCRI.
    {
        record("MISC count 407", esm.getMiscItems().size() == 407,
               "got " + std::to_string(esm.getMiscItems().size()));
        const MiscItemData* ashes = nullptr;
        int icons = 0, scripts = 0;
        for (const auto& cand : esm.getMiscItems()) {
            if (!cand.iconPath.empty()) icons++;
            if (cand.scriptFormID != 0) scripts++;
            if (cand.formID == 0x00081E61) ashes = &cand;
        }
        record("MISC ICON on 400 records", icons == 400, std::to_string(icons));
        record("MISC SCRI on 96 records", scripts == 96, std::to_string(scripts));
        record("MISC 0x00081E61 found", ashes != nullptr);
        if (ashes) {
            record("MISC value at DATA+0", ashes->value == 25,
                   std::to_string(ashes->value));
            record("MISC weight at DATA+4", ashes->weight > 2.99f && ashes->weight < 3.01f,
                   std::to_string(ashes->weight));
            record("MISC ICON", ashes->iconPath == "Clutter\\IconBonemeal.dds",
                   ashes->iconPath);
            record("MISC SCRI", ashes->scriptFormID == 0x0004340F,
                   std::to_string(ashes->scriptFormID));
        }
    }

    // CLOT: DATA 8 B (value/weight), BMDT 4 B, ENAM/ANAM/SCRI/ICON/ICO2/MOD*
    // mirroring ARMO; 2026-12-15 probe.
    {
        record("CLOT count 604", esm.getClothing().size() == 604,
               "got " + std::to_string(esm.getClothing().size()));
        const ClothingData* boots = nullptr;
        int bmdtCount = 0, anamCount = 0, scriCount = 0, ico2Count = 0;
        for (const auto& cand : esm.getClothing()) {
            if (cand.bmdtFlags != 0) bmdtCount++;
            if (cand.enchantmentPoints != 0) anamCount++;
            if (cand.scriptID != 0) scriCount++;
            if (!cand.iconPath2.empty()) ico2Count++;
            if (cand.formID == 0x000148D4) boots = &cand;
        }
        record("CLOT BMDT present on 604 records", bmdtCount == 604,
               std::to_string(bmdtCount));
        record("CLOT ANAM on 8 records", anamCount == 8, std::to_string(anamCount));
        record("CLOT SCRI on 26 records", scriCount == 26, std::to_string(scriCount));
        record("CLOT ICO2 on 124 records", ico2Count == 124, std::to_string(ico2Count));
        record("CLOT 0x000148D4 found", boots != nullptr);
        if (boots) {
            record("CLOT DATA value at +0", boots->value == 400,
                   std::to_string(boots->value));
            record("CLOT DATA weight at +4",
                   boots->weight > 1.49f && boots->weight < 1.51f,
                   std::to_string(boots->weight));
            record("CLOT BMDT raw (3 B)", boots->bmdtFlags == 0x000020,
                   std::to_string(boots->bmdtFlags));
            record("CLOT SCRI", boots->scriptID == 0x000152F9,
                   std::to_string(boots->scriptID));
            record("CLOT ENAM", boots->enchantmentID == 0x000055AD,
                   std::to_string(boots->enchantmentID));
            record("CLOT ANAM u16", boots->enchantmentPoints == 100,
                   std::to_string(boots->enchantmentPoints));
            record("CLOT ICON", boots->iconPath == "Clothes\\MiddleClass\\05\\M\\Shoes.dds",
                   boots->iconPath);
            record("CLOT ICO2", boots->iconPath2 == "Clothes\\MiddleClass\\05\\F\\Shoes.dds",
                   boots->iconPath2);
            record("CLOT MOD2 world model",
                   boots->worldModelPath == "Clothes\\MiddleClass\\05\\M\\Shoes_gnd.NIF",
                   boots->worldModelPath);
            record("CLOT MODB float radius",
                   boots->hasBoundRadius && boots->boundRadius > 13.0f &&
                   boots->boundRadius < 14.0f,
                   std::to_string(boots->boundRadius));
            record("CLOT MODT 24 B", boots->modelTextures.size() == 24,
                   std::to_string(boots->modelTextures.size()));
        }
    }

    // APPA: DATA 13 B = Type u8 @0, Value u32 @1, Weight f32 @5,
    // Quality f32 @9 (xEdit + UESP); no "APPA" subrecord exists.
    {
        record("APPA count 23", esm.getApparatuses().size() == 23,
               "got " + std::to_string(esm.getApparatuses().size()));
        const ApparatusData* retort = nullptr;
        const ApparatusData* mortar = nullptr;
        const ApparatusData* museum = nullptr;
        int scripts = 0;
        for (const auto& cand : esm.getApparatuses()) {
            if (cand.scriptFormID != 0) scripts++;
            if (cand.formID == 0x0006EE6A) retort = &cand;
            if (cand.formID == 0x000C7968) mortar = &cand;
            if (cand.formID == 0x00081E6F) museum = &cand;
        }
        record("APPA SCRI on 3 records", scripts == 3, std::to_string(scripts));
        record("APPA 0x0006EE6A found", retort != nullptr);
        if (retort) {
            record("APPA type at DATA+0", retort->type == 3,
                   std::to_string(retort->type));
            record("APPA value at DATA+1", retort->value == 1000,
                   std::to_string(retort->value));
            record("APPA weight at DATA+5",
                   retort->weight > 3.99f && retort->weight < 4.01f,
                   std::to_string(retort->weight));
            record("APPA quality at DATA+9",
                   retort->quality > 99.9f && retort->quality < 100.1f,
                   std::to_string(retort->quality));
        }
        record("APPA 0x000C7968 found", mortar != nullptr);
        if (mortar) {
            record("APPA mortar type/value/weight/quality",
                   mortar->type == 0 && mortar->value == 25 &&
                   mortar->weight > 0.99f && mortar->weight < 1.01f &&
                   mortar->quality > 9.99f && mortar->quality < 10.01f,
                   std::to_string(mortar->quality));
        }
        record("APPA 0x00081E6F found", museum != nullptr);
        if (museum) {
            record("APPA SCRI", museum->scriptFormID == 0x00043431,
                   std::to_string(museum->scriptFormID));
            record("APPA ICON", museum->iconPath == "Clutter\\IconLowerPot01.dds",
                   museum->iconPath);
        }
    }

    // LIGH: DATA 32 B (1064) or 24 B (561); Time s32, Radius u32;
    // Falloff/FOV at 16/20 for both sizes (0 -> 1.0/90.0 on 24 B); Value/Weight
    // at 24/28 for 32 B only; FNAM/SNAM/SCRI.
    {
        record("LIGH count 1625", esm.getLights().size() == 1625,
               "got " + std::to_string(esm.getLights().size()));
        const LightData* green = nullptr;
        const LightData* twentyFour = nullptr;
        const LightData* agnon = nullptr;
        int sounds = 0, scripts = 0;
        for (const auto& cand : esm.getLights()) {
            if (cand.soundFormID != 0) sounds++;
            if (cand.scriptFormID != 0) scripts++;
            if (cand.formID == 0x000948E5) green = &cand;
            if (cand.formID == 0x000CA213) twentyFour = &cand;
            if (cand.formID == 0x0007FF56) agnon = &cand;
        }
        record("LIGH SNAM on 75 records", sounds == 75, std::to_string(sounds));
        record("LIGH SCRI on 42 records", scripts == 42, std::to_string(scripts));
        record("LIGH 0x000948E5 found", green != nullptr);
        if (green) {
            record("LIGH Time s32 at DATA+0", green->duration == -1,
                   std::to_string(green->duration));
            record("LIGH Radius u32 at DATA+4", green->radius == 650,
                   std::to_string(green->radius));
            record("LIGH Color at DATA+8", green->color == 0x00667436,
                   std::to_string(green->color));
            record("LIGH Flags at DATA+12", green->flags == 0x400,
                   std::to_string(green->flags));
            record("LIGH Falloff at DATA+16",
                   green->falloff > 0.59f && green->falloff < 0.61f,
                   std::to_string(green->falloff));
            record("LIGH FOV at DATA+20",
                   green->fov > 99.9f && green->fov < 100.1f,
                   std::to_string(green->fov));
            record("LIGH Value at DATA+24", green->value == 0,
                   std::to_string(green->value));
            record("LIGH Weight at DATA+28", green->weight == 0.0f,
                   std::to_string(green->weight));
            record("LIGH FNAM fade", green->fadeValue == 1.0f,
                   std::to_string(green->fadeValue));
        }
        record("LIGH 0x000CA213 found", twentyFour != nullptr);
        if (twentyFour) {
            record("LIGH 24B Time/Radius/Color/Flags",
                   twentyFour->duration == -1 && twentyFour->radius == 420 &&
                   twentyFour->color == 0x00C1BB9B && twentyFour->flags == 0,
                   std::to_string(twentyFour->radius));
            record("LIGH 24B Value/Weight + default Falloff/FOV",
                   twentyFour->value == 0 && twentyFour->weight == 0.0f &&
                   twentyFour->falloff == 1.0f && twentyFour->fov == 90.0f,
                   std::to_string(twentyFour->falloff) + "/" +
                       std::to_string(twentyFour->fov));
        }
        record("LIGH 0x0007FF56 found", agnon != nullptr);
        if (agnon) {
            record("LIGH SNAM/SCRI/FNAM",
                   agnon->soundFormID == 0x00097CD8 &&
                   agnon->scriptFormID == 0x00013206 &&
                   agnon->fadeValue == 1.0f &&
                   agnon->radius == 384 && agnon->flags == 0x19 &&
                   agnon->fov > 89.9f && agnon->fov < 90.1f,
                   std::to_string(agnon->radius));
        }

        // 24 B DATA with a non-zero tail: the loader reads @16/@20 as
        // Falloff/FOV (v1028), so those values survive and Value/Weight stay 0.
        const std::vector<uint8_t> synEsm = buildTruncatedLightEsm();
        ESMFile synthetic;
        const bool synParsed =
            synthetic.parseFromMemory("synthetic_ligh24.esm", synEsm.data(),
                                      synEsm.size());
        record("LIGH synthetic 24B parses", synParsed);
        if (synParsed) {
            const LightData* syn =
                synthetic.getLights().empty() ? nullptr : &synthetic.getLights()[0];
            record("LIGH synthetic 24B record found", syn != nullptr);
            if (syn) {
                record("LIGH 24B tail reads Falloff/FOV, not Value/Weight",
                       syn->falloff > 0.59f && syn->falloff < 0.61f &&
                       syn->fov > 99.9f && syn->fov < 100.1f &&
                       syn->value == 0 && syn->weight == 0.0f,
                       std::to_string(syn->falloff) + "/" +
                       std::to_string(syn->fov) + " value=" +
                       std::to_string(syn->value) + " weight=" +
                       std::to_string(syn->weight));
            }
        }
    }

    // DOOR: no DATA subrecord; FNAM u8 flags; BNAM loop sound; TNAM
    // destinations (CELL/WRLD FormIDs, 98 total across 501 records).
    {
        record("DOOR count 501", esm.getDoors().size() == 501,
               "got " + std::to_string(esm.getDoors().size()));
        const DoorData* gate = nullptr;
        int loopSounds = 0, tnamTotal = 0;
        for (const auto& cand : esm.getDoors()) {
            if (cand.loopSoundFormID != 0) loopSounds++;
            tnamTotal += static_cast<int>(cand.teleportDestinations.size());
            if (cand.formID == 0x000CD33B) gate = &cand;
        }
        record("DOOR BNAM on 20 records", loopSounds == 20,
               std::to_string(loopSounds));
        record("DOOR TNAM total 98", tnamTotal == 98, std::to_string(tnamTotal));
        record("DOOR 0x000CD33B found", gate != nullptr);
        if (gate) {
            record("DOOR SNAM/ANAM/BNAM",
                   gate->openSoundFormID == 0x00014EB5 &&
                   gate->closeSoundFormID == 0x00014EB6 &&
                   gate->loopSoundFormID == 0x000912BB,
                   std::to_string(gate->loopSoundFormID));
            record("DOOR FNAM u8 flags", gate->flags == 0x01,
                   std::to_string(gate->flags));
            record("DOOR TNAM destination",
                   gate->teleportDestinations.size() == 1 &&
                   gate->teleportDestinations[0] == 0x0003E50A,
                   std::to_string(gate->teleportDestinations.empty()
                                      ? 0 : gate->teleportDestinations[0]));
        }
    }

    // FLOR: PFIG (INGR FormID, 153) and PFPC (4 season bytes, 155);
    // the old reader used nonexistent INGR/CNTO tags. SCRI 5.
    {
        record("FLOR count 155", esm.getFloras().size() == 155,
               "got " + std::to_string(esm.getFloras().size()));
        const FloraData* poddim = nullptr;
        const FloraData* harrada = nullptr;
        int pfigCount = 0, scriCount = 0;
        for (const auto& cand : esm.getFloras()) {
            if (cand.ingredientFormID != 0) pfigCount++;
            if (cand.scriptFormID != 0) scriCount++;
            if (cand.formID == 0x00081EAE) poddim = &cand;
            if (cand.formID == 0x0007B7CD) harrada = &cand;
        }
        record("FLOR PFIG on 153 records", pfigCount == 153,
               std::to_string(pfigCount));
        record("FLOR SCRI on 5 records", scriCount == 5, std::to_string(scriCount));
        record("FLOR 0x00081EAE found", poddim != nullptr);
        if (poddim) {
            record("FLOR PFIG FormID", poddim->ingredientFormID == 0x00081E9A,
                   std::to_string(poddim->ingredientFormID));
            record("FLOR PFPC season bytes",
                   poddim->seasonProduction[0] == 100 &&
                   poddim->seasonProduction[1] == 100 &&
                   poddim->seasonProduction[2] == 100 &&
                   poddim->seasonProduction[3] == 100,
                   std::to_string(poddim->seasonProduction[0]));
            record("FLOR no SCRI", poddim->scriptFormID == 0,
                   std::to_string(poddim->scriptFormID));
        }
        record("FLOR 0x0007B7CD found", harrada != nullptr);
        if (harrada) {
            record("FLOR PFIG/PFPC/SCRI sample",
                   harrada->ingredientFormID == 0x0003367D &&
                   harrada->seasonProduction[0] == 50 &&
                   harrada->seasonProduction[1] == 50 &&
                   harrada->seasonProduction[2] == 50 &&
                   harrada->seasonProduction[3] == 50 &&
                   harrada->scriptFormID == 0x00066707,
                   std::to_string(harrada->ingredientFormID));
        }
    }

    // AMMO: DATA 18 B = Speed f32@0, flag u8@4 (+3 zero pad), Value u32@8,
    // Weight f32@12, Damage u16@16; ENAM/ANAM (u16).
    {
        record("AMMO count 128", esm.getAmmo().size() == 128,
               "got " + std::to_string(esm.getAmmo().size()));
        const AmmoData* arrow = nullptr;
        const AmmoData* enchanted = nullptr;
        int enam = 0, anam = 0;
        for (const auto& cand : esm.getAmmo()) {
            if (cand.enchantmentFormID != 0) enam++;
            if (cand.enchantmentPoints != 0) anam++;
            if (cand.formID == 0x00092784) arrow = &cand;
            if (cand.formID == 0x0000BAD9) enchanted = &cand;
        }
        record("AMMO ENAM on 65 records", enam == 65, std::to_string(enam));
        record("AMMO ANAM on 65 records", anam == 65, std::to_string(anam));
        record("AMMO 0x00092784 found", arrow != nullptr);
        if (arrow) {
            record("AMMO DATA speed/value/weight/damage",
                   arrow->speed == 1.0f && arrow->flags == 0 &&
                   arrow->value == 4 &&
                   arrow->weight > 0.09f && arrow->weight < 0.11f &&
                   arrow->damage == 11,
                   std::to_string(arrow->damage));
            record("AMMO ENAM FormID", arrow->enchantmentFormID == 0x00092768,
                   std::to_string(arrow->enchantmentFormID));
        }
        record("AMMO 0x0000BAD9 found", enchanted != nullptr);
        if (enchanted) {
            record("AMMO ANAM u16", enchanted->enchantmentPoints == 30,
                   std::to_string(enchanted->enchantmentPoints));
            record("AMMO ENAM 0x00008A4A", enchanted->enchantmentFormID == 0x00008A4A,
                   std::to_string(enchanted->enchantmentFormID));
            record("AMMO DATA value 12 damage 13",
                   enchanted->value == 12 && enchanted->damage == 13,
                   std::to_string(enchanted->value));
        }
    }

    // KEYM: DATA 8 B (value @0, weight f32 @4; all values 0 in corpus);
    // ICON 463, SCRI 11 (4 B FormID) was missing.
    {
        record("KEYM count 464", esm.getKeys().size() == 464,
               "got " + std::to_string(esm.getKeys().size()));
        const KeyData* museum = nullptr;
        const KeyData* order = nullptr;
        int icons = 0, scripts = 0;
        for (const auto& cand : esm.getKeys()) {
            if (!cand.iconPath.empty()) icons++;
            if (cand.scriptFormID != 0) scripts++;
            if (cand.formID == 0x00081E64) museum = &cand;
            if (cand.formID == 0x00019DA7) order = &cand;
        }
        record("KEYM ICON on 463 records", icons == 463, std::to_string(icons));
        record("KEYM SCRI on 11 records", scripts == 11, std::to_string(scripts));
        record("KEYM 0x00081E64 found", museum != nullptr);
        if (museum) {
            record("KEYM SCRI", museum->scriptFormID == 0x00043431,
                   std::to_string(museum->scriptFormID));
            record("KEYM ICON", museum->iconPath == "Clutter\\HoundTooth.dds",
                   museum->iconPath);
            record("KEYM DATA value/weight", museum->value == 0 && museum->weight == 0.0f,
                   std::to_string(museum->weight));
        }
        record("KEYM 0x00019DA7 found", order != nullptr);
        if (order) {
            record("KEYM weight 1.0", order->weight > 0.99f && order->weight < 1.01f,
                   std::to_string(order->weight));
        }
    }

    // SLGM: DATA 8 B (Value u32 @0, Weight f32 @4), SOUL/SLCP u8, SCRI 3.
    {
        record("SLGM count 29", esm.getSoulGems().size() == 29,
               "got " + std::to_string(esm.getSoulGems().size()));
        const SoulGemData* black = nullptr;
        const SoulGemData* shrunk = nullptr;
        int scripts = 0;
        for (const auto& cand : esm.getSoulGems()) {
            if (cand.scriptFormID != 0) scripts++;
            if (cand.formID == 0x000382E0) black = &cand;
            if (cand.formID == 0x00081E62) shrunk = &cand;
        }
        record("SLGM SCRI on 3 records", scripts == 3, std::to_string(scripts));
        record("SLGM 0x000382E0 found", black != nullptr);
        if (black) {
            record("SLGM DATA value/weight",
                   black->value == 1200 &&
                   black->weight > 0.49f && black->weight < 0.51f,
                   std::to_string(black->value));
            record("SLGM SOUL/SLCP",
                   black->currentSoul == 5 && black->soulCapacity == 5,
                   std::to_string(black->currentSoul));
        }
        record("SLGM 0x00081E62 found", shrunk != nullptr);
        if (shrunk) {
            record("SLGM museum value/SOUL/SLCP/SCRI",
                   shrunk->value == 250 &&
                   shrunk->weight > 0.49f && shrunk->weight < 0.51f &&
                   shrunk->currentSoul == 0 && shrunk->soulCapacity == 5 &&
                   shrunk->scriptFormID == 0x00043431,
                   std::to_string(shrunk->value));
        }
    }

    // SGST: DATA 9 B = Uses u8 @0, Value u32 @1 (unaligned), Weight f32 @5;
    // old reader took Value from @0 and folded Uses into the low byte.
    {
        record("SGST count 150", esm.getSigilStones().size() == 150,
               "got " + std::to_string(esm.getSigilStones().size()));
        const SigilStoneData* turn = nullptr;
        const SigilStoneData* trap = nullptr;
        for (const auto& cand : esm.getSigilStones()) {
            if (cand.formID == 0x0004209F) turn = &cand;
            if (cand.formID == 0x00042096) trap = &cand;
        }
        record("SGST 0x0004209F found", turn != nullptr);
        if (turn) {
            record("SGST DATA uses@0 value@1 weight@5",
                   turn->uses == 60 && turn->value == 0 &&
                   turn->weight > 0.99f && turn->weight < 1.01f,
                   std::to_string(turn->value));
            record("SGST EFID/EFIT",
                   turn->effectCodes.size() == 2 &&
                   turn->effectCodes[0] == "TURN" &&
                   turn->effectMagnitudes.size() == 2,
                   std::to_string(turn->effectCodes.size()));
        }
        record("SGST 0x00042096 found", trap != nullptr);
        if (trap) {
            record("SGST second uses=80 value=0",
                   trap->uses == 80 && trap->value == 0,
                   std::to_string(trap->uses));
        }
    }

    // ENCH: ENIT 16 B (Type/Charge/Cost u32, Flags u8 @12, +13..+15 garbage);
    // SCIT 40/1542 (4/12/16 B) followed by FULL.
    {
        record("ENCH count 1542", esm.getEnchantments().size() == 1542,
               "got " + std::to_string(esm.getEnchantments().size()));
        const EnchantmentData* staff = nullptr;
        const EnchantmentData* robe = nullptr;
        const EnchantmentData* duskfang = nullptr;
        int scriptCount = 0;
        for (const auto& cand : esm.getEnchantments()) {
            if (cand.hasScriptEffect) scriptCount++;
            if (cand.formID == 0x0004FD0B) staff = &cand;
            if (cand.formID == 0x000975FE) robe = &cand;
            if (cand.formID == 0x0007D45E) duskfang = &cand;
        }
        record("ENCH SCIT on 40 records", scriptCount == 40,
               std::to_string(scriptCount));
        record("ENCH 0x0004FD0B found", staff != nullptr);
        if (staff) {
            record("ENCH ENIT type/charge/cost/flags u8",
                   staff->enchantType == 1 && staff->chargeAmount == 1000 &&
                   staff->enchantCost == 1000 && staff->flags == 1,
                   std::to_string(staff->flags));
            record("ENCH SCIT script/school/code/hostile",
                   staff->hasScriptEffect &&
                   staff->scriptEffectFormID == 0x00046837 &&
                   staff->scriptEffectSchool == 4 &&
                   staff->scriptEffectCode == "STRP" &&
                   staff->scriptEffectHostile == 0,
                   std::to_string(staff->scriptEffectFormID));
        }
        record("ENCH 0x000975FE found", robe != nullptr);
        if (robe) {
            // ENIT ends 00cdcdcd: u32 read at +12 would be 0xCDCDCD00.
            record("ENCH flags u8 ignores garbage high bytes", robe->flags == 0,
                   std::to_string(robe->flags));
        }
        record("ENCH 0x0007D45E found", duskfang != nullptr);
        if (duskfang) {
            // ENIT ends 01534530: flags=0x01 with garbage "0ES".
            record("ENCH flags u8 = 1", duskfang->flags == 1,
                   std::to_string(duskfang->flags));
            record("ENCH SCIT hostile=1",
                   duskfang->hasScriptEffect &&
                   duskfang->scriptEffectFormID == 0x0007D444 &&
                   duskfang->scriptEffectHostile == 1,
                   std::to_string(duskfang->scriptEffectHostile));
        }
    }

    // MGEF: DATA 36/64 B; Flags u32 @0 (old code read Resist @16); ESCE
    // counter-effect 4-char codes.
    {
        record("MGEF count 145", esm.getMagicEffects().size() == 145,
               "got " + std::to_string(esm.getMagicEffects().size()));
        const MagicEffectData* reHe = nullptr;
        const MagicEffectData* fiDg = nullptr;
        const MagicEffectData* dark = nullptr;
        for (const auto& cand : esm.getMagicEffects()) {
            if (cand.formID == 0x0000188C) reHe = &cand;
            if (cand.formID == 0x00001872) fiDg = &cand;
            if (cand.formID == 0x0003ABF5) dark = &cand;
        }
        record("MGEF REHE found", reHe != nullptr);
        if (reHe) {
            record("MGEF flags u32 at DATA+0", reHe->flags == 0x01000870,
                   std::to_string(reHe->flags));
            record("MGEF REHE cost/school/resist",
                   reHe->baseCost == 10.0f && reHe->school == 5 &&
                   reHe->resistValue == -1,
                   std::to_string(reHe->baseCost));
            record("MGEF REHE light/proj/shader/optional",
                   reHe->lightFormID == 0x0003AB82 &&
                   reHe->projectileSpeed == 1.0f &&
                   reHe->effectShaderFormID == 0x000562C3 &&
                   reHe->enchantEffectFormID == 0x0018B577 &&
                   reHe->castingSoundFormID == 0x00146831 &&
                   reHe->boltSoundFormID == 0x00146833 &&
                   reHe->areaSoundFormID == 0x00146832,
                   std::to_string(reHe->lightFormID));
        }
        record("MGEF FIDG found", fiDg != nullptr);
        if (fiDg) {
            record("MGEF FIDG flags/resist/count",
                   fiDg->flags == 0x21001C75 && fiDg->school == 2 &&
                   fiDg->resistValue == 61 && fiDg->counterEffectCount == 3,
                   std::to_string(fiDg->flags));
            record("MGEF FIDG actorValue from assoc@8",
                   fiDg->actorValue == 8 && fiDg->linkedFormID == 0,
                   std::to_string(fiDg->actorValue));
            record("MGEF FIDG ESCE counter effects",
                   fiDg->counterEffects.size() == 3 &&
                   fiDg->counterEffects[0] == "DSPL" &&
                   fiDg->counterEffects[1] == "RSFI" &&
                   fiDg->counterEffects[2] == "FISH",
                   std::to_string(fiDg->counterEffects.size()));
        }
        record("MGEF DARK 36B found", dark != nullptr);
        if (dark) {
            record("MGEF 36 B DATA fields",
                   dark->flags == 0x01000072 && dark->baseCost == 0.0f &&
                   dark->school == 3 && dark->resistValue == -1 &&
                   dark->effectShaderFormID == 0 &&
                   dark->ceEnchantFactor == 0.0f &&
                   dark->ceBarterFactor == 0.0f,
                   std::to_string(dark->flags));
        }
    }

    // RACE: 15 records (uncompressed); DATA 36 B, ATTR 16 B, VNAM 8 B,
    // DNAM 8 B, CNAM 1 B, PNAM/UNAM 4 B, HNAM/ENAM/SPLO arrays.
    {
        record("RACE count 15", esm.getRaces().size() == 15,
               "got " + std::to_string(esm.getRaces().size()));
        const RaceData* imperial = nullptr;
        const RaceData* breton = nullptr;
        const RaceData* woodElf = nullptr;
        const RaceData* argonian = nullptr;
        const RaceData* khajiit = nullptr;
        int playable = 0, voiced = 0;
        for (const auto& cand : esm.getRaces()) {
            if (cand.flags & 1u) playable++;
            if (cand.maleVoiceFormID != 0 || cand.femaleVoiceFormID != 0) voiced++;
            if (cand.formID == 0x00000907) imperial = &cand;
            if (cand.formID == 0x000224FC) breton = &cand;
            if (cand.formID == 0x000223C8) woodElf = &cand;
            if (cand.formID == 0x00023FE9) argonian = &cand;
            if (cand.formID == 0x000223C7) khajiit = &cand;
        }
        record("RACE playable 10", playable == 10, std::to_string(playable));
        record("RACE VNAM on 5 records", voiced == 5, std::to_string(voiced));
        record("RACE 0x00000907 Imperial found", imperial != nullptr);
        if (imperial) {
            record("RACE Imperial flags/ATTR/skills/spells",
                   imperial->flags == 1u && imperial->hasAttr &&
                   imperial->attr(RaceData::kStrength, false) == 40 &&
                   imperial->attr(RaceData::kEndurance, false) == 40 &&
                   imperial->attr(RaceData::kStrength, true) == 40 &&
                   imperial->skillBonuses.size() == 6 &&
                   imperial->spellFormIDs.size() == 2,
                   std::to_string(imperial->skillBonuses.size()));
            record("RACE Imperial DNAM default hair",
                   imperial->defaultHairMaleFormID == 0x00090475 &&
                   imperial->defaultHairFemaleFormID == 0x0001DA83,
                   std::to_string(imperial->defaultHairMaleFormID));
            record("RACE Imperial CNAM hair color",
                   imperial->defaultHairColor == 13,
                   std::to_string(imperial->defaultHairColor));
        }
        record("RACE 0x000224FC Breton found", breton != nullptr);
        if (breton) {
            record("RACE Breton VNAM", breton->maleVoiceFormID == 0 &&
                   breton->femaleVoiceFormID == 0x00000907,
                   std::to_string(breton->femaleVoiceFormID));
            record("RACE Breton PNAM clamp",
                   breton->facegenMainClamp > 4.99f && breton->facegenMainClamp < 5.01f,
                   std::to_string(breton->facegenMainClamp));
            record("RACE Breton UNAM clamp",
                   breton->facegenFaceClamp > 2.99f && breton->facegenFaceClamp < 3.01f,
                   std::to_string(breton->facegenFaceClamp));
            record("RACE Breton femaleHeight",
                   breton->femaleHeight > 0.949f && breton->femaleHeight < 0.951f,
                   std::to_string(breton->femaleHeight));
            record("RACE Breton femaleWeight",
                   breton->femaleWeight > 0.899f && breton->femaleWeight < 0.901f,
                   std::to_string(breton->femaleWeight));
        }
        record("RACE 0x000223C8 WoodElf found", woodElf != nullptr);
        if (woodElf) {
            record("RACE WoodElf VNAM",
                   woodElf->maleVoiceFormID == 0x00019204 &&
                   woodElf->femaleVoiceFormID == 0x00019204,
                   std::to_string(woodElf->maleVoiceFormID));
        }
        record("RACE 0x00023FE9 Argonian found", argonian != nullptr);
        if (argonian) {
            record("RACE Argonian maleHeight",
                   argonian->maleHeight > 1.029f && argonian->maleHeight < 1.031f,
                   std::to_string(argonian->maleHeight));
            record("RACE Argonian maleWeight",
                   argonian->maleWeight > 1.049f && argonian->maleWeight < 1.051f,
                   std::to_string(argonian->maleWeight));
        }

        // #286: 19 INDX parts (9 head + 5 male body + 5 female body), MNAM/FNAM
        // are 0-byte markers, beast = body MODL nonempty (Khajiit/Argonian).
        auto countParts = [](const RaceData& r) {
            int n = 0;
            for (const auto& p : r.headParts) if (p.present) ++n;
            for (const auto& p : r.maleBodyParts) if (p.present) ++n;
            for (const auto& p : r.femaleBodyParts) if (p.present) ++n;
            return n;
        };
        auto bodyTailFilled = [](const RaceData& r) {
            return r.maleBodyParts[4].present && r.femaleBodyParts[4].present &&
                   r.maleBodyParts[4].indx == 4 && r.femaleBodyParts[4].indx == 4 &&
                   !r.maleBodyParts[4].iconPath.empty() &&
                   !r.femaleBodyParts[4].iconPath.empty();
        };
        record("RACE 0x000223C7 Khajiit found", khajiit != nullptr);
        if (khajiit) {
            record("RACE Khajiit 19 INDX parts",
                   countParts(*khajiit) == 19 &&
                       khajiit->headParts[0].indx == 0 &&
                       khajiit->headParts[8].indx == 8 &&
                       khajiit->maleBodyParts[0].indx == 0 &&
                       khajiit->maleBodyParts[4].indx == 4,
                   std::to_string(countParts(*khajiit)));
            record("RACE Khajiit tail slot",
                   bodyTailFilled(*khajiit) &&
                       khajiit->maleBodyParts[4].iconPath ==
                           "Characters\\Khajiit\\Female\\tail.dds" &&
                       khajiit->femaleBodyParts[4].iconPath ==
                           "Characters\\Khajiit\\Female\\tail.dds",
                   khajiit->maleBodyParts[4].iconPath);
            record("RACE Khajiit head/beast body MODL",
                   khajiit->headParts[0].modelPath ==
                       "Characters\\Khajiit\\HeadKhajiit.NIF" &&
                       khajiit->isBeast() &&
                       khajiit->maleModelPath == "Characters\\Khajiit\\KhajiitTail.NIF" &&
                       khajiit->femaleModelPath == "Characters\\Khajiit\\KhajiitTail.NIF",
                   khajiit->maleModelPath);
        }
        if (argonian) {
            record("RACE Argonian 19 INDX parts + tail",
                   countParts(*argonian) == 19 && bodyTailFilled(*argonian) &&
                       argonian->isBeast() &&
                       argonian->maleModelPath == "Characters\\Argonian\\Tail.NIF" &&
                       argonian->femaleModelPath == "Characters\\Argonian\\Tail.NIF",
                   argonian->maleModelPath);
        }
        if (imperial) {
            record("RACE Imperial 19 INDX parts no beast body",
                   countParts(*imperial) == 19 && !imperial->isBeast() &&
                       imperial->maleModelPath.empty() &&
                       imperial->femaleModelPath.empty() &&
                       imperial->headParts[0].modelPath ==
                           "Characters\\Imperial\\HeadHuman.nif",
                   imperial->headParts[0].modelPath);
        }
    }

    // NPC_ class field (for #016): CNAM is a 4-byte CLAS FormID on all 2482
    // NPC_ records (all records are compressed with 0x40000); 106 unique
    // targets all exist in CLAS and resolve to a className.
    {
        const auto& npcs = esm.getNPCs();
        record("NPC_ count 2482", npcs.size() == 2482,
               "got " + std::to_string(npcs.size()));
        const oblivion::NPCData* knight = nullptr;
        int withForm = 0, resolved = 0;
        for (const auto& npc : npcs) {
            if (npc.classFormID != 0) withForm++;
            if (!npc.className.empty()) resolved++;
            if (npc.formID == 0x00096765) knight = &npc;
        }
        record("NPC_ CNAM formID on 2482", withForm == 2482,
               std::to_string(withForm));
        record("NPC_ className resolved on 2482", resolved == 2482,
               std::to_string(resolved));
        record("NPC_ 0x00096765 found", knight != nullptr);
        int scripts = 0, hair = 0, eyes = 0, styles = 0, deathItems = 0;
        int factions = 0, spellTotal = 0;
        for (const auto& npc : npcs) {
            if (npc.scriptFormID != 0) scripts++;
            if (npc.hairFormID != 0) hair++;
            if (npc.eyeFormID != 0) eyes++;
            if (npc.combatStyleFormID != 0) styles++;
            if (npc.deathItemFormID != 0) deathItems++;
            if (npc.factionID != 0) factions++;
            spellTotal += static_cast<int>(npc.spellFormIDs.size());
        }
        record("NPC_ SCRI/HNAM/ENAM/ZNAM/INAM counts",
               scripts == 1089 && hair == 2373 && eyes == 1866 &&
               styles == 451 && deathItems == 200,
               std::to_string(scripts));
        record("NPC_ SNAM first-faction count 2255", factions == 2255,
               std::to_string(factions));
        record("NPC_ SPLO total 3687", spellTotal == 3687,
               std::to_string(spellTotal));
        if (knight) {
            record("NPC_ classFormID/className",
                   knight->classFormID == 0x00081E0B &&
                   knight->className == "Knight of Order",
                   knight->className);
            record("NPC_ ACBS 16 B fields",
                   knight->acbsFlags == 0x100098 &&
                   knight->baseSpellPoints == 102 && knight->fatigue == 162 &&
                   knight->barterGold == 5 && knight->level == -5 &&
                   knight->calcMin == 3 && knight->calcMax == 0,
                   std::to_string(knight->level));
            record("NPC_ AIDT 12 B fields",
                   knight->aggression == 90 && knight->confidence == 100 &&
                   knight->energy == 50 && knight->responsibility == 0 &&
                   knight->servicesFlags == 0 && knight->teaches == 0 &&
                   knight->maxTrainingLevel == 0,
                   std::to_string(knight->aggression));
            record("NPC_ DATA 33 B skills/health/attributes",
                   knight->skills[0] == 11 && knight->skills[1] == 33 &&
                   knight->skills[2] == 38 && knight->health == 42 &&
                   knight->attributes[0] == 49 && knight->attributes[1] == 41 &&
                   knight->attributes[7] == 50,
                   std::to_string(knight->health));
            record("NPC_ scalar subrecords",
                   knight->factionID == 0x000134D4 &&
                   knight->deathItemFormID == 0x000134E0 &&
                   knight->scriptFormID == 0 &&
                   knight->spellFormIDs.size() == 1 &&
                   knight->spellFormIDs[0] == 0x00041F3E &&
                   knight->hairFormID == 0x0018A891 &&
                   knight->hairLength > 0.57f && knight->hairLength < 0.59f &&
                   knight->eyeFormID == 0x00027306 &&
                   knight->hairColor == 0x00464B4F &&
                   knight->combatStyleFormID == 0x00078C35 &&
                   knight->faceRace == 0x358E,
                   std::to_string(knight->factionID));
        }
    }

    // CREA (914 records, uncompressed): ACBS 16 B / DATA 20 B / AIDT 12 B
    // shared with NPC_; RNAM is 1-byte attack reach, not a race FormID.
    {
        const auto& creatures = esm.getCreatures();
        record("CREA count 914", creatures.size() == 914,
               "got " + std::to_string(creatures.size()));
        const CreatureData* leo = nullptr;
        const CreatureData* atro = nullptr;
        int scripts = 0, styles = 0, factions = 0, deathItems = 0;
        int spellTotal = 0;
        int itemRecords = 0, itemTotal = 0;
        int modtRecords = 0, modtBlocks = 0;
        for (const auto& cand : creatures) {
            if (cand.scriptFormID != 0) scripts++;
            if (cand.combatStyleFormID != 0) styles++;
            if (cand.factionID != 0) factions++;
            if (cand.deathItemFormID != 0) deathItems++;
            spellTotal += static_cast<int>(cand.spellFormIDs.size());
            if (!cand.items.empty()) ++itemRecords;
            itemTotal += static_cast<int>(cand.items.size());
            if (!cand.modelTextures.empty()) ++modtRecords;
            modtBlocks += static_cast<int>(cand.modelTextures.size() / 24);
            if (cand.formID == 0x0009661A) leo = &cand;
            if (cand.formID == 0x00094C2B) atro = &cand;
        }
        record("CREA SCRI/ZNAM/SNAM/INAM counts",
               scripts == 256 && styles == 883 && factions == 805 &&
               deathItems == 9,
               std::to_string(scripts));
        record("CREA SPLO total 1380", spellTotal == 1380,
               std::to_string(spellTotal));
        record("CREA CNTO 678 records / 1826 entries",
               itemRecords == 678 && itemTotal == 1826,
               std::to_string(itemRecords) + "/" + std::to_string(itemTotal));
        record("CREA MODT 545 records / 1251 blocks",
               modtRecords == 545 && modtBlocks == 1251,
               std::to_string(modtRecords) + "/" + std::to_string(modtBlocks));
        record("CREA 0x0009661A found", leo != nullptr);
        if (leo) {
            record("CREA ACBS 16 B fields",
                   leo->acbsFlags == 0x10248 && leo->baseSpellPoints == 0 &&
                   leo->fatigue == 165 && leo->barterGold == 0 &&
                   leo->level == 2 && leo->calcMin == 1 && leo->calcMax == 0,
                   std::to_string(leo->level));
            record("CREA AIDT 12 B fields",
                   leo->aggression == 5 && leo->confidence == 30 &&
                   leo->energy == 80 && leo->responsibility == 0 &&
                   leo->servicesFlags == 0,
                   std::to_string(leo->aggression));
            record("CREA DATA 20 B fields",
                   leo->creatureType == 2 && leo->combat == 40 &&
                   leo->magic == 5 && leo->stealth == 5 &&
                   leo->soulLevel == 2 && leo->health == 80 &&
                   leo->attackDamage == 10 &&
                   leo->attributes[0] == 50 && leo->attributes[1] == 30 &&
                   leo->attributes[5] == 60 && leo->attributes[7] == 25,
                   std::to_string(leo->health));
            record("CREA refs/movement",
                   leo->attackReach == 0x3C &&
                   leo->combatStyleFormID == 0x00086E39 &&
                   leo->inheritsSoundsFrom == 0x00097A36 &&
                   leo->turningSpeed == 0.0f &&
                   leo->baseScale > 0.99f && leo->baseScale < 1.01f &&
                   leo->footWeight > 8.99f && leo->footWeight < 9.01f &&
                   leo->factionID == 0x00019F10 &&
                   leo->spellFormIDs.size() == 2 &&
                   leo->spellFormIDs[0] == 0x0002B53D &&
                   leo->spellFormIDs[1] == 0x00181D0F,
                   std::to_string(leo->attackReach));
        }
        record("CREA 0x00094C2B found", atro != nullptr);
        if (atro) {
            record("CREA Atronach ACBS/DATA",
                   atro->acbsFlags == 0x2C8 && atro->baseSpellPoints == 1 &&
                   atro->fatigue == 50 && atro->level == 0 &&
                   atro->calcMin == 21 && atro->calcMax == 0 &&
                   atro->creatureType == 1 && atro->combat == 33 &&
                   atro->magic == 28 && atro->stealth == 1 &&
                   atro->soulLevel == 5 && atro->health == 10 &&
                   atro->attackDamage == 26 && atro->attackReach == 0x78 &&
                   atro->scriptFormID == 0x00043CA8 &&
                   atro->inheritsSoundsFrom == 0x000411AF &&
                   atro->combatStyleFormID == 0x00043CBC &&
                   atro->baseScale > 1.29f && atro->baseScale < 1.31f &&
                   atro->footWeight > 19.9f && atro->footWeight < 20.1f,
                   std::to_string(atro->health));
        }
    }

    // PACK (7209 records): PKDT 8 B (6648; flags u32@0, type u8@4, 3 garbage
    // pad) or 4 B (561; flags u16@0, type u8@2); PLDT/PTDT 12 B; PSDT 8 B
    // (Month/DayOfWeek/Date/Time u8 + Duration u32); CTDA/CTDT conditions.
    {
        const auto& packs = esm.getPackages();
        record("PACK count 7209", packs.size() == 7209,
               "got " + std::to_string(packs.size()));
        const AIPackageData* p8 = nullptr;
        const AIPackageData* p4 = nullptr;
        int conditions = 0;
        for (const auto& cand : packs) {
            conditions += static_cast<int>(cand.conditionCount);
            if (cand.formID == 0x00097641) p8 = &cand;
            if (cand.formID == 0x00097640) p4 = &cand;
        }
        record("PACK condition subrecords total 6190", conditions == 6190,
               std::to_string(conditions));
        record("PACK 0x00097641 found", p8 != nullptr);
        if (p8) {
            record("PACK PKDT8/PSDT/PLDT fields",
                   p8->packageFlags == 0 && p8->packageType == 6 &&
                   p8->scheduleMonth == 0xFF &&
                   p8->scheduleDayOfWeek == 0xFF &&
                   p8->scheduleDate == 0 && p8->startHour == 19 &&
                   p8->scheduleDuration == 2 &&
                   p8->locationType == 0 &&
                   p8->locationFormID == 0x00066D13 &&
                   p8->locationRadius == 0,
                   std::to_string(p8->startHour));
        }
        record("PACK 0x00097640 found", p4 != nullptr);
        if (p4) {
            record("PACK PKDT4/PTDT fields",
                   p4->packageType == 0 && p4->startHour == 0xFF &&
                   p4->scheduleDuration == 0 &&
                   p4->targetKind == 0 && p4->targetFormID == 0x00000014 &&
                   p4->targetCount == 0,
                   std::to_string(p4->packageType));
        }
    }

    // CELL (35494 records, uncompressed): DATA 1B flags (bit0 interior),
    // XCLL 36B, XCLC (ext grid), XCLW/XCWT/XCMT/XCCM/XOWN/XGLB/XRNK/XCLR.
    {
        const auto& cells = esm.getCells();
        record("CELL count 35494", cells.size() == 35494,
               "got " + std::to_string(cells.size()));
        const CellData* interior = nullptr;
        const CellData* exterior = nullptr;
        int interiorFlags = 0, lighting = 0, waterLevels = 0;
        for (const auto& cand : cells) {
            if (cand.flags & 0x01u) interiorFlags++;
            if (cand.hasLighting) lighting++;
            if (cand.hasWaterLevel) waterLevels++;
            if (cand.formID == 0x00010360) interior = &cand;
            if (cand.formID == 0x00005FC6) exterior = &cand;
        }
        record("CELL DATA bit0 interior 1855", interiorFlags == 1855,
               std::to_string(interiorFlags));
        record("CELL XCLL 1770", lighting == 1770, std::to_string(lighting));
        record("CELL XCLW 751", waterLevels == 751, std::to_string(waterLevels));
        record("CELL 0x00010360 found", interior != nullptr);
        if (interior) {
            record("CELL interior DATA/XCLL/XCMT/XCWT",
                   interior->flags == 0x43 && interior->hasLighting &&
                   interior->ambientColor == 0x00191716 &&
                   interior->directionalColor == 0 &&
                   interior->fogColor == 0x00161B1D &&
                   interior->fogNear == 0.0f &&
                   interior->fogFar > 2999.0f && interior->fogFar < 3001.0f &&
                   interior->directionalFade == 1.0f &&
                   interior->fogClip > 2999.0f && interior->fogClip < 3001.0f &&
                   interior->music == 2 &&
                   interior->waterTypeFormID == 0x0008F516,
                   std::to_string(interior->flags));
        }
        record("CELL 0x00005FC6 found", exterior != nullptr);
        if (exterior) {
            record("CELL exterior XCLC/XCLR",
                   exterior->flags == 0x02 && exterior->gridX == 1 &&
                   exterior->gridY == 7 &&
                   exterior->regionFormIDs.size() == 5 &&
                   exterior->regionFormIDs[0] == 0x0001C40D &&
                   exterior->regionFormIDs[4] == 0x0006EF2F,
                   std::to_string(exterior->gridX));
        }
    }

    // REFR/ACHR/ACRE core layout: 1,025,617 REFR + 2,190 ACHR + 1,473 ACRE,
    // all uncompressed; NAME 4B and DATA 24B on 100% of records; XSCL 4B,
    // XTEL 28B (4397). The remaining ~20 optional subrecords are recorded in
    // REFR.md as unimplemented (45-min cap / 1M-record memory cost).
    {
        const auto& refs = esm.getReferences();
        record("REFR+ACHR+ACRE count 1029280", refs.size() == 1029280,
               "got " + std::to_string(refs.size()));
        record("ACHR count 2190 / ACRE count 1473",
               esm.getNpcReferenceCount() == 2190 &&
               esm.getCreatureReferenceCount() == 1473,
               std::to_string(esm.getNpcReferenceCount()));
        const ReferenceData* door = nullptr;
        const ReferenceData* scaled = nullptr;
        const ReferenceData* npcRef = nullptr;
        const ReferenceData* creaRef = nullptr;
        for (const auto& ref : refs) {
            if (ref.formID == 0x00089611) door = &ref;
            if (ref.formID == 0x0005E5AB) scaled = &ref;
            if (ref.formID == 0x0006F38D) npcRef = &ref;
            if (ref.formID == 0x00070F51) creaRef = &ref;
        }
        record("REFR 0x00089611 found", door != nullptr);
        if (door) {
            record("REFR NAME/DATA/XTEL",
                   door->baseFormID == 0x00000004 && door->hasXtel &&
                   door->doorTargetFormID == 0x000459CA &&
                   door->position.z > 927.9f && door->position.z < 928.1f &&
                   door->rotation.x == 0.0f && door->rotation.y == 0.0f &&
                   door->rotation.z == 0.0f,
                   std::to_string(door->doorTargetFormID));
        }
        record("REFR 0x0005E5AB found", scaled != nullptr);
        if (scaled) {
            record("REFR XSCL scale", scaled->scale > 7.0f && scaled->scale < 7.2f,
                   std::to_string(scaled->scale));
        }
        record("ACHR/ACRE sample refs",
               npcRef != nullptr && npcRef->baseFormID == 0x000651A7 &&
               npcRef->refType == 1 &&
               creaRef != nullptr && creaRef->baseFormID == 0x0001E798 &&
               creaRef->refType == 2,
               npcRef ? std::to_string(npcRef->baseFormID) : "missing");
    }

    // WRLD (84 records, uncompressed): DATA 1B flags, NAM0/NAM9 2x f32 bounds,
    // CNAM/NAM2/SNAM/ICON, MNAM 16B map data, WNAM parent.
    {
        const auto& worlds = esm.getWorlds();
        record("WRLD count 84", worlds.size() == 84,
               "got " + std::to_string(worlds.size()));
        const WorldData* tamriel = nullptr;
        const WorldData* sew = nullptr;
        for (const auto& w : worlds) {
            if (w.formID == 0x0000003C) tamriel = &w;
            if (w.formID == 0x00009F18) sew = &w;
        }
        record("WRLD 0x3C Tamriel found", tamriel != nullptr);
        if (tamriel) {
            record("WRLD Tamriel DATA/NAM0/NAM9/NAM2/ICON/MNAM",
                   tamriel->flags == 0x00 &&
                   tamriel->minX == -262144 && tamriel->minY == -282624 &&
                   tamriel->maxX == 286720 && tamriel->maxY == 245760 &&
                   tamriel->waterFormID == 0x00000018 &&
                   tamriel->climateFormID == 0 &&
                   tamriel->parentWorldspaceFormID == 0 &&
                   tamriel->mapImagePath == "Menus\\Map\\world\\Cyrodiil_Resized.dds" &&
                   tamriel->hasMapData &&
                   tamriel->mapWidth == 2055 && tamriel->mapHeight == 1830 &&
                   tamriel->mapNorthwestX == -59 && tamriel->mapNorthwestY == 47 &&
                   tamriel->mapSoutheastX == 59 && tamriel->mapSoutheastY == -58,
                   std::to_string(tamriel->mapWidth));
        }
        record("WRLD 0x9F18 SEWorld found", sew != nullptr);
        if (sew) {
            record("WRLD SEWorld MNAM",
                   sew->flags == 0x00 && sew->hasMapData &&
                   sew->mapWidth == 1024 && sew->mapHeight == 1024 &&
                   sew->mapNorthwestX == -32 && sew->mapNorthwestY == 33 &&
                   sew->mapSoutheastX == 31 && sew->mapSoutheastY == -29,
                   std::to_string(sew->mapWidth));
        }
    }

    // REGN (211 records, uncompressed): RCLR 4B scalar map color, RDAT entries
    // with RDWT/RDOT/RDGS arrays packed in single subrecords.
    {
        const auto& regions = esm.getRegions();
        record("REGN count 211", regions.size() == 211,
               "got " + std::to_string(regions.size()));
        size_t weatherCount = 0, entryCount = 0, objectCount = 0, grassCount = 0;
        const RegionData* south = nullptr;
        for (const auto& r : regions) {
            weatherCount += r.weathers.size();
            entryCount += r.entries.size();
            for (const auto& e : r.entries) {
                objectCount += e.objectFormIDs.size();
                grassCount += e.grassFormIDs.size();
            }
            if (r.formID == 0x00078FD6) south = &r;
        }
        record("REGN arrays: RDAT 372 / RDWT 262 / RDOT 3506 / RDGS 4",
               entryCount == 372 && weatherCount == 262 &&
               objectCount == 3506 && grassCount == 4,
               std::to_string(weatherCount));
        record("REGN 0x00078FD6 found", south != nullptr);
        if (south) {
            record("REGN 0x00078FD6 RCLR/WNAM/RDAT/RDWT",
                   south->mapColor == 0x00008000 &&
                   south->worldSpaceFormID == 0x00009F18 &&
                   south->entries.size() == 1 &&
                   south->entries[0].type == 3 &&
                   south->entries[0].overrideFlag == 1 &&
                   south->entries[0].priority == 70 &&
                   south->weathers.size() == 4 &&
                   south->weathers[0].weatherFormID == 0x00044F5A &&
                   south->weathers[0].chance == 40 &&
                   south->weathers[1].weatherFormID == 0x00077B28 &&
                   south->weathers[1].chance == 20 &&
                   south->weathers[2].weatherFormID == 0x00044F5C &&
                   south->weathers[2].chance == 10 &&
                   south->weathers[3].weatherFormID == 0x00044F5D &&
                   south->weathers[3].chance == 10,
                   std::to_string(south->weathers.size()));
        }
    }

    // LAND (31823 records, 31083 compressed): DATA 4B flags, VHGT 1096B
    // (float heightOffset + 33x33 s8 deltas + 3 pad).
    {
        const auto& terrains = esm.getTerrains();
        record("LAND count 31823", terrains.size() == 31823,
               "got " + std::to_string(terrains.size()));
        size_t withHeights = 0;
        const TerrainData* sample = nullptr;
        for (const auto& t : terrains) {
            if (t.hasHeights()) withHeights++;
            if (t.formID == 0x00005FC6) sample = &t;
        }
        record("LAND VHGT 30789", withHeights == 30789,
               std::to_string(withHeights));
        record("LAND 0x00005FC6 (cell) found", sample != nullptr);
        if (sample) {
            record("LAND sample DATA/VHGT baseline",
                   sample->dataFlags == 0x1f &&
                   sample->heightOffset > 62.99f && sample->heightOffset < 63.01f &&
                   sample->heightDeltas.size() == TerrainData::GRID * TerrainData::GRID,
                   std::to_string(sample->dataFlags));
        }
    }

    // CLMT (19 records, uncompressed): WLST is an 8 B array (weatherFormID +
    // chance s32), TNAM 6 B timing.
    {
        const auto& climates = esm.getClimates();
        record("CLMT count 19", climates.size() == 19,
               "got " + std::to_string(climates.size()));
        size_t weatherEntries = 0;
        const ClimateData* sew = nullptr;
        for (const auto& c : climates) {
            weatherEntries += c.weathers.size();
            if (c.formID == 0x00044F57) sew = &c;
        }
        record("CLMT WLST entries total 32", weatherEntries == 32,
               std::to_string(weatherEntries));
        record("CLMT 0x00044F57 SEWorldClimate found", sew != nullptr);
        if (sew) {
            record("CLMT SEWorldClimate WLST/TNAM",
                   sew->weathers.size() == 5 &&
                   sew->weathers[0].weatherFormID == 0x00044F5A &&
                   sew->weathers[0].chance == 30 &&
                   sew->weathers[1].weatherFormID == 0x00078801 &&
                   sew->weathers[1].chance == 10 &&
                   sew->weathers[2].weatherFormID == 0x00044F59 &&
                   sew->weathers[2].chance == 10 &&
                   sew->weathers[3].weatherFormID == 0x00044F5D &&
                   sew->weathers[3].chance == 10 &&
                   sew->weathers[4].weatherFormID == 0x00044F5C &&
                   sew->weathers[4].chance == 10 &&
                   sew->sunriseBegin == 0x24 && sew->sunriseEnd == 0x3c &&
                   sew->sunsetBegin == 0x60 && sew->sunsetEnd == 0x78 &&
                   sew->volatility == 0 && sew->moons == 3,
                   std::to_string(sew->weathers.size()));
        }

        // v1023: CLMT FNAM/GNAM/MODL decoded (MODB intentionally ignored by
        // 0x4BECF0). 17 FNAM, 17 GNAM, 15 MODL in the shipped ESM.
        size_t fnamCount = 0, gnamCount = 0, modlCount = 0;
        const ClimateData* mq16 = nullptr;
        const ClimateData* noStars = nullptr;
        const ClimateData* tamrielClmt = nullptr;
        const ClimateData* sigilClmt = nullptr;
        for (const auto& c : climates) {
            if (!c.sunTexturePath.empty()) fnamCount++;
            if (!c.glareTexturePath.empty()) gnamCount++;
            if (!c.starsModelPath.empty()) modlCount++;
            if (c.formID == 0x0006BC8C) mq16 = &c;
            if (c.formID == 0x00068F45) noStars = &c;
            if (c.formID == 0x000688E2) tamrielClmt = &c;
            if (c.formID == 0x000C099A) sigilClmt = &c;
        }
        record("CLMT FNAM/GNAM/MODL 17/17/15",
               fnamCount == 17 && gnamCount == 17 && modlCount == 15,
               std::to_string(fnamCount) + "/" + std::to_string(gnamCount) + "/" +
                   std::to_string(modlCount));
        record("CLMT 0x00044F57 SEWorldClimate FNAM/GNAM/MODL",
               sew && sew->starsModelPath == "Sky\\SEStars.NIF" &&
               sew->sunTexturePath == "Sky\\Sun.dds" &&
               sew->glareTexturePath == "Sky\\SunGlare.dds",
               sew ? sew->starsModelPath : "missing");
        record("CLMT 0x0006BC8C MQ16Oblivionclimate Void assets",
               mq16 && mq16->starsModelPath == "Sky\\Stars.nif" &&
               mq16->sunTexturePath == "Sky\\Void.dds" &&
               mq16->glareTexturePath == "Sky\\VoidGlare.dds",
               mq16 ? mq16->sunTexturePath : "missing");
        record("CLMT 0x00068F45 SEOrderedFringeClimate empty MODL",
               noStars && noStars->starsModelPath.empty() &&
               noStars->sunTexturePath == "Sky\\Sun.dds" &&
               noStars->glareTexturePath == "Sky\\SunGlare.dds",
               noStars ? noStars->starsModelPath : "missing");
        record("CLMT 0x000688E2 TamrielClimate TNAM volatility 174 moons 0xC3",
               tamrielClmt && tamrielClmt->volatility == 0xAE &&
               tamrielClmt->moons == 0xC3 &&
               tamrielClmt->sunriseBegin == 0x24 &&
               tamrielClmt->sunriseEnd == 0x3C &&
               tamrielClmt->sunsetBegin == 0x60 &&
               tamrielClmt->sunsetEnd == 0x78,
               tamrielClmt ? std::to_string(tamrielClmt->volatility) : "missing");
        record("CLMT 0x000C099A ClimateSigil no FNAM/GNAM/MODL",
               sigilClmt && sigilClmt->sunTexturePath.empty() &&
               sigilClmt->glareTexturePath.empty() &&
               sigilClmt->starsModelPath.empty(),
               sigilClmt ? sigilClmt->starsModelPath : "missing");
    }

    // EYES (13) / HAIR (57): DATA 1 B flags; RACE HNAM/ENAM resolve fully.
    {
        const auto& eyes = esm.getEyes();
        const auto& hairs = esm.getHairs();
        record("EYES count 13", eyes.size() == 13,
               "got " + std::to_string(eyes.size()));
        record("HAIR count 57", hairs.size() == 57,
               "got " + std::to_string(hairs.size()));
        int playableEyes = 0, fixedHairs = 0, femaleHairs = 0;
        for (const auto& e : eyes) if (e.flags & 0x01u) playableEyes++;
        const HairData* fixedHair = nullptr;
        const HairData* plainHair = nullptr;
        for (const auto& h : hairs) {
            if (h.flags & 0x08u) fixedHairs++;
            if ((h.flags & 0x04u) == 0) femaleHairs++;
            if (h.formID == 0x000C4821) fixedHair = &h;
            if (h.formID == 0x000C4820) plainHair = &h;
        }
        record("EYES playable 7", playableEyes == 7, std::to_string(playableEyes));
        record("HAIR fixed 12 / female-allowed 40",
               fixedHairs == 12 && femaleHairs == 40,
               std::to_string(femaleHairs));
        record("HAIR 0xC4821 fixed / 0xC4820 plain",
               fixedHair && fixedHair->flags == 0x08 &&
               plainHair && plainHair->flags == 0x00,
               fixedHair ? std::to_string(fixedHair->flags) : "missing");
        int hairRefs = 0, eyeRefs = 0, hairMissing = 0, eyeMissing = 0;
        auto hasHair = [&](uint32_t id) {
            for (const auto& h : hairs) if (h.formID == id) return true;
            return false;
        };
        auto hasEye = [&](uint32_t id) {
            for (const auto& e : eyes) if (e.formID == id) return true;
            return false;
        };
        for (const auto& race : esm.getRaces()) {
            for (uint32_t id : race.hairFormIDs) {
                hairRefs++;
                if (!hasHair(id)) hairMissing++;
            }
            for (uint32_t id : race.eyeFormIDs) {
                eyeRefs++;
                if (!hasEye(id)) eyeMissing++;
            }
        }
        record("RACE HNAM 197/ENAM 30 resolve to HAIR/EYES",
               hairRefs == 197 && eyeRefs == 30 &&
               hairMissing == 0 && eyeMissing == 0,
               std::to_string(hairMissing) + "/" + std::to_string(eyeMissing));
    }

    // IDLE (650) / ANIO (34) / LSCR (337) / EFSH (102).
    {
        const auto& idles = esm.getIdleAnimations();
        record("IDLE count 650", idles.size() == 650,
               "got " + std::to_string(idles.size()));
        const IdleAnimationData* child = nullptr;
        const IdleAnimationData* root = nullptr;
        size_t conditions = 0;
        for (const auto& idle : idles) {
            conditions += idle.conditionCount;
            if (idle.formID == 0x000274C9) child = &idle;
            if (idle.formID == 0x000477FF) root = &idle;
        }
        record("IDLE CTDA count 1627", conditions == 1627,
               std::to_string(conditions));
        record("IDLE 0x274C9 parent@0/previous@4",
               child && child->parentFormID == 0 &&
               child->previousFormID == 0x000477FF &&
               child->animationGroup == 4 &&
               root && root->parentFormID == 0 &&
               root->previousFormID == 0 && root->animationGroup == 5,
               child ? std::to_string(child->previousFormID) : "missing");

        const auto& anios = esm.getAnimationObjects();
        record("ANIO count 34", anios.size() == 34,
               "got " + std::to_string(anios.size()));
        const AnimationObjectData* anioA = nullptr;
        const AnimationObjectData* anioB = nullptr;
        for (const auto& a : anios) {
            if (a.formID == 0x00096231) anioA = &a;
            if (a.formID == 0x00093842) anioB = &a;
        }
        record("ANIO DATA idle FormIDs",
               anioA && anioA->animationGroupFormID == 0x0006079D &&
               anioB && anioB->animationGroupFormID == 0x000935CD,
               anioA ? std::to_string(anioA->animationGroupFormID) : "missing");

        const auto& screens = esm.getLoadScreens();
        record("LSCR count 337", screens.size() == 337,
               "got " + std::to_string(screens.size()));
        size_t locCount = 0;
        const LoadScreenData* cellLoc = nullptr;
        const LoadScreenData* gridLoc = nullptr;
        for (const auto& s : screens) {
            locCount += s.locations.size();
            if (s.formID == 0x000552C8) cellLoc = &s;
            if (s.formID == 0x000525A1) gridLoc = &s;
        }
        record("LSCR LNAM locations total 457", locCount == 457,
               std::to_string(locCount));
        record("LSCR 0x552C8 cell / 0x525A1 grid+cell",
               cellLoc && cellLoc->locations.size() == 1 &&
               cellLoc->locations[0].cellFormID == 0x00010349 &&
               cellLoc->locations[0].worldspaceFormID == 0 &&
               gridLoc && gridLoc->locations.size() == 2 &&
               gridLoc->locations[0].cellFormID == 0 &&
               gridLoc->locations[0].worldspaceFormID == 0x00009F18 &&
               gridLoc->locations[0].gridX == -16 &&
               gridLoc->locations[0].gridY == -1 &&
               gridLoc->locations[1].cellFormID == 0x00010336 &&
               gridLoc->locations[1].worldspaceFormID == 0,
               cellLoc ? std::to_string(cellLoc->locations.size()) : "missing");

        const auto& shaders = esm.getEffectShaders();
        record("EFSH count 102", shaders.size() == 102,
               "got " + std::to_string(shaders.size()));
        int size224 = 0, size96 = 0;
        for (const auto& s : shaders) {
            if (s.data.size() == 224) size224++;
            if (s.data.size() == 96) size96++;
        }
        record("EFSH DATA sizes 224x100 / 96x2",
               size224 == 100 && size96 == 2,
               std::to_string(size224) + "/" + std::to_string(size96));
    }

    // GLOB (94) / GMST (382): FNAM type + FLTV float; EDID-prefix union type.
    {
        const auto& globals = esm.getGlobalVariables();
        record("GLOB count 94", globals.size() == 94,
               "got " + std::to_string(globals.size()));
        const GlobalVariableData* spawn = nullptr;
        for (const auto& g : globals) {
            if (g.formID == 0x0008D9DA) spawn = &g;
        }
        record("GLOB 0x0008D9DA type/value",
               spawn && spawn->editorID == "SEKnightSpawnTime" &&
               spawn->valueType == 's' &&
               spawn->value > 3.99f && spawn->value < 4.01f,
               spawn ? std::to_string(spawn->value) : "missing");

        const auto& settings = esm.getGameSettings();
        record("GMST count 382", settings.size() == 382,
               "got " + std::to_string(settings.size()));
        const GameSettingData* fdelay = nullptr;
        const GameSettingData* imax = nullptr;
        const GameSettingData* sstr = nullptr;
        for (const auto& s : settings) {
            if (s.formID == 0x000181A5) fdelay = &s;
            if (s.formID == 0x0000CBD9) imax = &s;
            if (s.formID == 0x00045D2F) sstr = &s;
        }
        record("GMST f/i/s values",
               fdelay && fdelay->valueType == 'f' &&
               fdelay->numericValue > 0.149f && fdelay->numericValue < 0.151f &&
               imax && imax->valueType == 'i' &&
               imax->numericValue == 4.0f &&
               sstr && sstr->valueType == 's' &&
               sstr->stringValue == "Shivering Isles Bounty:",
               fdelay ? std::to_string(fdelay->numericValue) : "missing");
    }

    // SKIL (21): INDX + DATA 20 B; rank texts ANAM/JNAM/ENAM/MNAM.
    {
        const auto& skills = esm.getSkills();
        record("SKIL count 21", skills.size() == 21,
               "got " + std::to_string(skills.size()));
        const SkillData* alchemy = nullptr;
        for (const auto& s : skills) {
            if (s.formID == 0x00000044) alchemy = &s;
        }
        record("SKIL 0x00000044 Alchemy DATA",
               alchemy && alchemy->skillID == 19 &&
               alchemy->governingAttribute.size() == 1 &&
               alchemy->governingAttribute[0] == 1 &&
               alchemy->specialization == 1 &&
               alchemy->useMult > 4.99f && alchemy->useMult < 5.01f &&
               alchemy->offsetMult > 0.49f && alchemy->offsetMult < 0.51f &&
               !alchemy->description.empty() &&
               !alchemy->iconPath.empty() &&
               !alchemy->apprenticeText.empty() &&
               !alchemy->masterText.empty(),
               alchemy ? std::to_string(alchemy->skillID) : "missing");
    }

    // BSGN (13): EDID/FULL/ICON/DESC + SPLO array (16 total).
    {
        const auto& signs = esm.getBirthsigns();
        record("BSGN count 13", signs.size() == 13,
               "got " + std::to_string(signs.size()));
        size_t sploTotal = 0;
        const BirthsignData* tower = nullptr;
        for (const auto& s : signs) {
            sploTotal += s.spellFormIDs.size();
            if (s.formID == 0x0001FD9C) tower = &s;
        }
        record("BSGN SPLO total 16", sploTotal == 16,
               std::to_string(sploTotal));
        record("BSGN 0x0001FD9C Tower spells",
               tower && tower->fullName == "The Tower" &&
               tower->spellFormIDs.size() == 2 &&
               tower->spellFormIDs[0] == 0x00022A6C &&
               tower->spellFormIDs[1] == 0x000CB623,
               tower ? std::to_string(tower->spellFormIDs.size()) : "missing");
    }

    // FACT (476): DATA u8 flags, CNAM f32 crime gold, RNAM rank# +
    // MNAM/FNAM/INAM strings, XNAM 8 B relations (660 total).
    {
        const auto& factions = esm.getFactions();
        record("FACT count 476", factions.size() == 476,
               "got " + std::to_string(factions.size()));
        size_t relTotal = 0, rankTotal = 0, insigniaTotal = 0;
        const FactionData* club = nullptr;
        const FactionData* keepers = nullptr;
        for (const auto& f : factions) {
            relTotal += f.relations.size();
            rankTotal += f.ranks.size();
            for (const auto& r : f.ranks) if (!r.insignia.empty()) insigniaTotal++;
            if (f.formID == 0x00080D18) club = &f;
            if (f.formID == 0x0008FAB6) keepers = &f;
        }
        record("FACT totals relations 660 / ranks 193 / insignia 69",
               relTotal == 660 && rankTotal == 193 && insigniaTotal == 69,
               std::to_string(relTotal) + "/" + std::to_string(rankTotal) + "/" +
                   std::to_string(insigniaTotal));
        record("FACT 0x00080D18 flags/CNAM/rank/XNAM",
               club && club->flags == 1 &&
               club->crimeGoldMultiplier > 0.99f &&
               club->crimeGoldMultiplier < 1.01f &&
               club->ranks.size() == 1 &&
               club->ranks[0].rankNumber == 0 &&
               club->ranks[0].maleName == "Fighter" &&
               club->ranks[0].femaleName == "Fighter" &&
               club->relations.size() == 1 &&
               club->relations[0].factionFormID == 0x00080D18 &&
               club->relations[0].modifier == 15,
               club ? std::to_string(club->ranks.size()) : "missing");
        record("FACT 0x0008FAB6 XNAM -100",
               keepers && keepers->relations.size() == 1 &&
               keepers->relations[0].factionFormID == 0x00019D51 &&
               keepers->relations[0].modifier == -100,
               keepers ? std::to_string(keepers->relations[0].modifier) : "missing");
    }

    // SCPT (2393): SCHR 20 B, SCDA uncompressed (compiledLength == SCDA
    // length on all records, single chunk), SCTX source, SLSD/SCVR vars,
    // SCRO refs.
    {
        const auto& scripts = esm.getScripts();
        record("SCPT count 2393", scripts.size() == 2393,
               "got " + std::to_string(scripts.size()));
        size_t bytecodeTotal = 0, varTotal = 0, refTotal = 0;
        const ScriptData* gate = nullptr;
        for (const auto& s : scripts) {
            bytecodeTotal += s.bytecode.size();
            varTotal += s.variables.size();
            refTotal += s.references.size();
            if (s.formID == 0x0009764C) gate = &s;
        }
        record("SCPT totals bytecode 807893 / vars 7266 / refs 10848",
               bytecodeTotal == 807893 && varTotal == 7266 &&
               refTotal == 10848,
               std::to_string(bytecodeTotal) + "/" + std::to_string(varTotal) +
                   "/" + std::to_string(refTotal));
        record("SCPT 0x0009764C header/bytecode/source",
               gate && gate->editorID == "SE09RootGateMania02SCRIPT" &&
               gate->scriptType == ScriptType::Object &&
               gate->refCount == 3 && gate->compiledLength == 520 &&
               gate->lastVarIndex == 7 && gate->bytecode.size() == 520 &&
               gate->variables.size() == 7 && gate->references.size() == 1 &&
               gate->source.rfind("scn SE09RootGateMania02SCRIPT", 0) == 0,
               gate ? std::to_string(gate->bytecode.size()) : "missing");
    }

    // Phase 3: world/data records (LVL*, SOUN, STAT, TREE, GRAS, LTEX, WATR,
    // WTHR, ROAD, SBSP, CSTY).
    {
        const auto& lists = esm.getLeveledLists();
        record("LVL* total 2386", lists.size() == 2386,
               "got " + std::to_string(lists.size()));
        size_t entries = 0;
        const LeveledListData* robe = nullptr;
        const LeveledListData* ciirota = nullptr;
        const LeveledListData* spell = nullptr;
        for (const auto& l : lists) {
            entries += l.entries.size();
            if (l.formID == 0x0008FAB5) robe = &l;
            if (l.formID == 0x00097607) ciirota = &l;
            if (l.formID == 0x0007FDC7) spell = &l;
        }
        record("LVL* entries total 21705", entries == 21705,
               std::to_string(entries));
        record("LVLC 0x0008FAB5 LVLD/LVLF/LVLO/TNAM",
               robe && robe->chanceNone == 0 && robe->flags == 3 &&
               robe->entries.size() == 1 &&
               robe->entries[0].level == 1 &&
               robe->entries[0].referencedFormID == 0x0003407B &&
               robe->entries[0].count == 1 &&
               robe->templateFormID == 0x0004682E,
               robe ? std::to_string(robe->entries.size()) : "missing");
        record("LVLI 0x00097607 / LVSP 0x0007FDC7 LVLO",
               ciirota && ciirota->entries.size() == 7 &&
               ciirota->flags == 0 &&
               ciirota->entries[0].level == 1 &&
               ciirota->entries[0].referencedFormID == 0x00097604 &&
               ciirota->entries[0].count == 1 &&
               spell && spell->entries.size() == 4 &&
               spell->flags == 1 &&
               spell->entries[0].level == 25 &&
               spell->entries[0].referencedFormID == 0x0007FDBE,
               spell ? std::to_string(spell->entries[0].level) : "missing");

        const auto& sounds = esm.getSounds();
        record("SOUN count 1140", sounds.size() == 1140,
               "got " + std::to_string(sounds.size()));
        const SoundData* amb = nullptr;
        const SoundData* bottle = nullptr;
        const SoundData* sndd = nullptr;
        for (const auto& s : sounds) {
            if (s.formID == 0x00095246) amb = &s;
            if (s.formID == 0x00094C30) bottle = &s;
            if (s.formID == 0x00025411) sndd = &s;
        }
        record("SOUN SNDX atten/flags/static",
               amb && amb->hasSoundData && amb->minAttenuation == 0x3C &&
               amb->maxAttenuation == 0x19 && amb->flags == 0x0080 &&
               bottle && bottle->minAttenuation == 0x46 &&
               bottle->maxAttenuation == 0x1C && bottle->flags == 0 &&
               bottle->staticAttenuation == 881 &&
               !bottle->soundPath.empty(),
               bottle ? std::to_string(bottle->staticAttenuation) : "missing");
        record("SOUN SNDD 8B fallback",
               sndd && sndd->hasSoundData && sndd->minAttenuation == 0 &&
               sndd->maxAttenuation == 0x8C,
               sndd ? std::to_string(sndd->maxAttenuation) : "missing");

        const auto& statics = esm.getStatics();
        record("STAT count 6014", statics.size() == 6014,
               "got " + std::to_string(statics.size()));
        const StaticData* trophy = nullptr;
        for (const auto& st : statics) {
            if (st.formID == 0x0009493C) trophy = &st;
        }
        record("STAT 0x0009493C model",
               trophy && trophy->editorID == "SE13TrophySword" &&
               trophy->modelPath == "Weapons\\Jyygylag\\Claymore.NIF",
               trophy ? trophy->modelPath : "missing");

        const auto& trees = esm.getTrees();
        record("TREE count 142", trees.size() == 142,
               "got " + std::to_string(trees.size()));
        size_t seedTotal = 0;
        const TreeData* tree = nullptr;
        for (const auto& tr : trees) {
            seedTotal += tr.seeds.size();
            if (tr.formID == 0x0001F392) tree = &tr;
        }
        record("TREE seeds total 369", seedTotal == 369,
               std::to_string(seedTotal));
        record("TREE 0x0001F392 SNAM/CNAM/BNAM",
               tree && tree->seeds.size() == 1 &&
               tree->seeds[0] == 0x000F0B46 &&
               tree->leafCurvature > 2.49f && tree->leafCurvature < 2.51f &&
               tree->minLeafAngle > 4.99f && tree->minLeafAngle < 5.01f &&
               tree->maxLeafAngle > 84.9f && tree->maxLeafAngle < 85.1f &&
               tree->shadowRadius == -842150464 &&
               tree->billboardWidth > 269.9f && tree->billboardWidth < 270.1f &&
               tree->billboardHeight > 269.9f && tree->billboardHeight < 270.1f,
               tree ? std::to_string(tree->seeds.size()) : "missing");

        const auto& grasses = esm.getGrass();
        record("GRAS count 108", grasses.size() == 108,
               "got " + std::to_string(grasses.size()));
        const GrassData* g1 = nullptr;
        const GrassData* g2 = nullptr;
        for (const auto& g : grasses) {
            if (g.formID == 0x00050AA0) g1 = &g;
            if (g.formID == 0x00043DE4) g2 = &g;
        }
        record("GRAS DATA flags u8 / water fields",
               g1 && g1->density == 40 && g1->maxSlope == 45 &&
               g1->flags == 6 && g1->positionRange > 39.9f &&
               g1->wavePeriod > 9.9f &&
               g2 && g2->density == 70 && g2->maxSlope == 90 &&
               g2->unitFromWaterAmount == 40 &&
               g2->unitFromWaterType == 2 && g2->flags == 6 &&
               g2->wavePeriod > 16.9f,
               g2 ? std::to_string(g2->flags) : "missing");

        const auto& ltexs = esm.getLandscapeTextures();
        record("LTEX count 229", ltexs.size() == 229,
               "got " + std::to_string(ltexs.size()));
        const LandscapeTextureData* moss = nullptr;
        size_t grassRefs = 0;
        for (const auto& lx : ltexs) {
            grassRefs += lx.grassFormIDs.size();
            if (lx.formID == 0x00045981) moss = &lx;
        }
        record("LTEX 0x00045981 material/friction/restitution/spec / GNAM 166",
               moss && moss->materialType == 4 && moss->friction == 30 &&
               moss->restitution == 30 && moss->specularExponent == 10 &&
               grassRefs == 166,
               moss ? std::to_string(moss->materialType) : "missing");

        const auto& waters = esm.getWaters();
        record("WATR count 23", waters.size() == 23,
               "got " + std::to_string(waters.size()));
        const WaterData* defWater = nullptr;
        const WaterData* lava = nullptr;
        for (const auto& w : waters) {
            if (w.formID == 0x00000018) defWater = &w;
            if (w.formID == 0x000CD4EA) lava = &w;
        }
        record("WATR 0x18 GNAM 3 FormIDs / lava materialID",
               defWater && defWater->relatedWaterFormIDs[0] == 0x00000018 &&
               defWater->relatedWaterFormIDs[1] == 0x000084D0 &&
               defWater->relatedWaterFormIDs[2] == 0x000084D1 &&
               defWater->dataDamage == 0 &&
               lava && lava->materialID == "lava",
               defWater ? std::to_string(defWater->relatedWaterFormIDs[1]) : "missing");

        const auto& weathers = esm.getWeathers();
        record("WTHR count 37", weathers.size() == 37,
               "got " + std::to_string(weathers.size()));
        const WeatherData* clear = nullptr;
        for (const auto& w : weathers) {
            if (w.formID == 0x0008EF42) clear = &w;
        }
        record("WTHR 0x0008EF42 DATA fields/SNAM",
               clear && clear->windSpeed == 25 &&
               clear->cloudSpeedLower == 42 && clear->cloudSpeedUpper == 19 &&
               clear->sunGlare == 0xFF && clear->sunDamage == 0xFF &&
               clear->flags == 0x01 &&
               clear->lightningColor[0] == 0xFF &&
               clear->lightningColor[1] == 0xFF &&
               clear->lightningColor[2] == 0xFF &&
               clear->sounds.size() == 2 &&
               clear->sounds[0].formID == 0x00067748 &&
               clear->sounds[0].type == 2,
               clear ? std::to_string(clear->flags) : "missing");

        // v1023: WTHR MODL (precipitation NIF) / MODB (TESModel +0xC float).
        size_t wthrModlCount = 0, wthrModbNonZero = 0;
        size_t dnamCount = 0, cnamCount = 0;
        const WeatherData* thunder = nullptr;
        const WeatherData* rain = nullptr;
        const WeatherData* snow = nullptr;
        for (const auto& w : weathers) {
            if (!w.precipitationModelPath.empty()) {
                wthrModlCount++;
                if (w.precipitationBoundRadius != 0.0f) wthrModbNonZero++;
            }
            if (!w.cloudTextureUpper.empty()) dnamCount++;
            if (!w.cloudTextureLower.empty()) cnamCount++;
            if (w.formID == 0x00038EF1) thunder = &w;
            if (w.formID == 0x00038EF2) rain = &w;
            if (w.formID == 0x00038EED) snow = &w;
        }
        record("WTHR MODL 7 / MODB all 0.0",
               wthrModlCount == 7 && wthrModbNonZero == 0,
               std::to_string(wthrModlCount) + "/" + std::to_string(wthrModbNonZero));
        record("WTHR DNAM/CNAM 35/36",
               dnamCount == 35 && cnamCount == 36,
               std::to_string(dnamCount) + "/" + std::to_string(cnamCount));
        record("WTHR MODL RainHeavy/RainLight/Snow",
               thunder && thunder->precipitationModelPath == "Sky\\RainHeavy.NIF" &&
               thunder->precipitationBoundRadius == 0.0f &&
               rain && rain->precipitationModelPath == "Sky\\RainLight.NIF" &&
               snow && snow->precipitationModelPath == "Sky\\Snow.NIF",
               thunder ? thunder->precipitationModelPath : "missing");

        const auto& roads = esm.getRoads();
        record("ROAD count 2", roads.size() == 2,
               "got " + std::to_string(roads.size()));
        const RoadData* road = nullptr;
        for (const auto& r : roads) {
            if (r.formID == 0x00068BC3) road = &r;
        }
        record("ROAD 0x00068BC3 PGRP/PGRR",
               road && road->nodes.size() == 1751 &&
               road->connectionPoints.size() == 4478,
               road ? std::to_string(road->connectionPoints.size()) : "missing");

        const auto& subspaces = esm.getSubspaces();
        record("SBSP count 33", subspaces.size() == 33,
               "got " + std::to_string(subspaces.size()));
        const oblivion::SubspaceData* sbsp = nullptr;
        for (const auto& sb : subspaces) {
            if (sb.formID == 0x0008E83F) sbsp = &sb;
        }
        record("SBSP 0x0008E83F DNAM bounds",
               sbsp && sbsp->x > 799.9f && sbsp->x < 800.1f &&
               sbsp->y > 449.9f && sbsp->y < 450.1f &&
               sbsp->z > 199.9f && sbsp->z < 200.1f,
               sbsp ? std::to_string(sbsp->x) : "missing");

        const auto& styles = esm.getCombatStyles();
        record("CSTY count 126", styles.size() == 126,
               "got " + std::to_string(styles.size()));
        size_t csty124 = 0, csadSize = 0;
        const CombatStyleData* style = nullptr;
        for (const auto& cs : styles) {
            if (cs.data.size() == 124) csty124++;
            if (cs.advancedData.size() == 84) csadSize++;
            if (cs.formID == 0x00097608) style = &cs;
        }
        record("CSTY CSTD 124x97 / CSAD 84x68",
               csty124 == 97 && csadSize == 68,
               std::to_string(csty124) + "/" + std::to_string(csadSize));
        record("CSTY 0x00097608 dodge/lr",
               style && style->dodgeChance == 75 && style->lrChance == 50,
               style ? std::to_string(style->dodgeChance) : "missing");
    }

    // Phase 4: QUST / DIAL / INFO.
    {
        const auto& quests = esm.getQuests();
        record("QUST count 390", quests.size() == 390,
               "got " + std::to_string(quests.size()));
        size_t stages = 0, blocks = 0, targets = 0;
        size_t questConds = 0, stageConds = 0, blockConds = 0, targetConds = 0;
        size_t bytecode = 0, sourceBytes = 0, refs = 0, scri = 0, icons = 0;
        const QuestData* divide = nullptr;
        for (const auto& q : quests) {
            questConds += q.questRecord.conditions.size();
            stages += q.questRecord.stages.size();
            targets += q.questRecord.targets.size();
            if (q.scriptFormID != 0) scri++;
            if (!q.iconPath.empty()) icons++;
            for (const auto& st : q.questRecord.stages) {
                stageConds += st.conditions.size();
                for (const auto& bl : st.blocks) {
                    blocks++;
                    blockConds += bl.conditions.size();
                    bytecode += bl.script.bytecode.size();
                    sourceBytes += bl.script.source.size();
                    refs += bl.script.references.size();
                }
            }
            for (const auto& tg : q.questRecord.targets) {
                targetConds += tg.conditions.size();
            }
            if (q.formID == 0x00081DD5) divide = &q;
        }
        record("QUST aggregate stages/blocks/targets",
               stages == 2516 && blocks == 2978 && targets == 1154,
               std::to_string(stages) + "/" + std::to_string(blocks) + "/" +
                   std::to_string(targets));
        record("QUST conditions 719+950+2115=3784",
               questConds == 719 && blockConds == 950 &&
               targetConds == 2115 &&
               questConds + stageConds + blockConds + targetConds == 3784,
               std::to_string(questConds) + "/" + std::to_string(blockConds) +
                   "/" + std::to_string(targetConds));
        record("QUST scripts/icon/scri totals",
               bytecode == 88212 && sourceBytes == 246996 && refs == 6119 &&
               scri == 255 && icons == 283,
               std::to_string(bytecode) + "/" + std::to_string(sourceBytes));
        record("QUST 0x00081DD5 SE46 data/targets",
               divide && divide->editorID == "SE46" &&
               divide->fullName == "The Great Divide" &&
               divide->flags == 1 && divide->priority == 40 &&
               divide->scriptFormID == 0x00081F5B &&
               divide->iconPath == "Quests\\iconSEMisc.dds" &&
               !divide->questRecord.stages.empty() &&
               divide->questRecord.stages[0].stageIndex == 10 &&
               !divide->questRecord.stages[0].blocks.empty() &&
               divide->questRecord.stages[0].blocks[0].logText.rfind("A resident of Split", 0) == 0 &&
               divide->questRecord.targets.size() >= 2 &&
               divide->questRecord.targets[0].targetFormID == 0x0001656A &&
               divide->questRecord.targets[0].flags == 0 &&
               divide->questRecord.targets[0].conditions.size() == 2 &&
               divide->questRecord.targets[1].targetFormID == 0x00017646,
               divide ? std::to_string(divide->questRecord.targets.size()) : "missing");
    }

    {
        const auto& dialogs = esm.getDialogs();
        record("DIAL count 3817", dialogs.size() == 3817,
               "got " + std::to_string(dialogs.size()));
        size_t qstiTotal = 0, infoTotal = 0;
        size_t addTopics = 0, choices = 0, linkFrom = 0;
        size_t infoBytecode = 0, infoSource = 0, infoRefs = 0;
        const DialogData* admire = nullptr;
        for (const auto& d : dialogs) {
            qstiTotal += d.questFormIDs.size();
            infoTotal += d.infos.size();
            for (const auto& i : d.infos) {
                addTopics += i.addTopicFormIDs.size();
                choices += i.choiceFormIDs.size();
                linkFrom += i.linkFromFormIDs.size();
                infoBytecode += i.resultScript.bytecode.size();
                infoSource += i.resultScript.source.size();
                infoRefs += i.resultScript.references.size();
            }
            if (d.formID == 0x000000AA) admire = &d;
        }
        record("DIAL QSTI total 4372 / INFO total 19278",
               qstiTotal == 4372 && infoTotal == 19278,
               std::to_string(qstiTotal) + "/" + std::to_string(infoTotal));
        record("DIAL 0xAA type/QSTI",
               admire && admire->dialogType == 3 &&
               admire->questFormIDs.size() == 2 &&
               admire->questFormIDs[0] == 0x0001E722 &&
               admire->questFormIDs[1] == 0x00010602,
               admire ? std::to_string(admire->questFormIDs.size()) : "missing");
        record("INFO links NAME/TCLT/TCLF 1342/9698/4141",
               addTopics == 1342 && choices == 9698 && linkFrom == 4141,
               std::to_string(addTopics) + "/" + std::to_string(choices) + "/" +
                   std::to_string(linkFrom));
        record("INFO scripts bytecode 132859 / source 284370 / refs 8405",
               infoBytecode == 132859 && infoSource == 284370 &&
               infoRefs == 8405,
               std::to_string(infoBytecode) + "/" + std::to_string(infoSource));

        const InfoData* sample = nullptr;
        for (const auto& d : dialogs) {
            for (const auto& i : d.infos) {
                if (i.formID == 0x0018B2A8) sample = &i;
            }
        }
        record("INFO 0x0018B2A8 DATA/TRDT/NAM1",
               sample && sample->responseType == 3 &&
               sample->nextSpeaker == 0 && sample->infoFlags == 2 &&
               sample->emotionType == 0 && sample->emotionValue == 50 &&
               sample->responseNumber == 1 &&
               sample->questFormID == 0x00010602 &&
               sample->responseText == "Don't talk such rot." &&
               sample->actingNotes == "REC - Nord male, Orc male",
               sample ? std::to_string(sample->infoFlags) : "missing");
    }

    // #284: NPC_/CREA model+sound enumeration, REFR/ACHR/ACRE extra
    // subrecords, PACK CTDT old-form conditions.
    {
        const auto& npcs = esm.getNPCs();
        const oblivion::NPCData* sheo = nullptr;
        for (const auto& n : npcs) {
            if (n.formID == 0x0006371E) sheo = &n;
        }
        record("NPC_ 0x0006371E MODL/KFFZ",
               sheo && sheo->modelPath == "Characters\\_Male\\skeleton.NIF" &&
               sheo->animationFiles.size() == 3 &&
               sheo->animationFiles[0] == "Forward_SheogorathWithCane.kf" &&
               sheo->animationFiles[2] == "TurnRight_SheogorathWithCane.kf",
               sheo ? std::to_string(sheo->animationFiles.size()) : "missing");

        const auto& creatures = esm.getCreatures();
        const oblivion::CreatureData* jygg = nullptr;
        const oblivion::CreatureData* skel = nullptr;
        size_t creaSoundTypes = 0, creaNifz = 0, creaKffz = 0;
        for (const auto& c : creatures) {
            creaSoundTypes += c.soundTypes.size();
            creaNifz += c.modelList.size();
            creaKffz += c.animationFiles.size();
            if (c.formID == 0x000825BF) jygg = &c;
            if (c.formID == 0x00080D25) skel = &c;
        }
        record("CREA 0x000825BF NIFZ/NIFT/CSDT/CSDI/CSDC",
               jygg && jygg->modelList.size() == 1 &&
               jygg->modelList[0] == "Jyggylag.NIF" &&
               jygg->hasModelListTextureInfo &&
               jygg->modelListTextureInfo == 0 &&
               jygg->soundTypes.size() == 5 &&
               jygg->soundTypes[0].type == 0 &&
               jygg->soundTypes[0].soundFormID == 0x0008F136 &&
               jygg->soundTypes[0].chance == 100 &&
               jygg->soundTypes[4].type == 8 &&
               jygg->soundTypes[4].soundFormID == 0x0008F13A,
               jygg ? std::to_string(jygg->soundTypes.size()) : "missing");
        record("CREA 0x00080D25 NIFZ multi-string / NAM0 blood spray",
               skel && skel->modelList.size() == 2 &&
               skel->modelList[0] == "Skellie.NIF" &&
               skel->modelList[1] == "Skull.NIF" &&
               skel->bloodSprayPath == "Effects\\skeletonBloodSpray.NIF" &&
               skel->soundTypes.size() == 7 &&
               skel->soundTypes[2].type == 4 &&
               skel->soundTypes[2].chance == 0x4B,
               skel ? std::to_string(skel->soundTypes.size()) : "missing");
        record("CREA aggregate modelList 4043 / soundTypes 669 / KFFZ 879",
               creaNifz == 4043 && creaSoundTypes == 669 && creaKffz == 879,
               std::to_string(creaNifz) + "/" + std::to_string(creaSoundTypes) +
                   "/" + std::to_string(creaKffz));

        const auto& refs = esm.getReferences();
        const ReferenceData* xesp = nullptr;
        const ReferenceData* xloc = nullptr;
        const ReferenceData* marker = nullptr;
        const ReferenceData* ownerLock = nullptr;
        const ReferenceData* xtrg = nullptr;
        const ReferenceData* ragdoll = nullptr;
        const ReferenceData* ragdollCrea = nullptr;
        for (const auto& r : refs) {
            if (r.formID == 0x0005E496) xesp = &r;
            if (r.formID == 0x00087FA6) xloc = &r;
            if (r.formID == 0x0018D896) marker = &r;
            if (r.formID == 0x00065420) ownerLock = &r;
            if (r.formID == 0x00091D67) xtrg = &r;
            if (r.formID == 0x0006F38D) ragdoll = &r;
            if (r.formID == 0x00070F51) ragdollCrea = &r;
        }
        record("REFR 0x5E496 XESP enable parent",
               xesp && xesp->extra && xesp->extra->hasEnableParent &&
               xesp->extra->enableParentFormID == 0x0005E49C &&
               xesp->extra->enableParentFlags == 0);
        record("REFR 0x87FA6 XLOC lock 7 / key 0 / flags 4",
               xloc && xloc->extra && xloc->extra->hasLock &&
               xloc->extra->lockLevel == 7 &&
               xloc->extra->lockKeyFormID == 0 &&
               xloc->extra->lockFlags == 0x04);
        record("REFR 0x18D896 map marker FNAM/TNAM",
               marker && marker->extra && marker->extra->isMapMarker &&
               marker->extra->mapFlags == 3 &&
               marker->extra->mapMarkerType == 3);
        record("REFR 0x65420 owner + XLOC 30",
               ownerLock && ownerLock->extra &&
               ownerLock->extra->ownerFormID == 0x0001CF76 &&
               ownerLock->extra->hasLock &&
               ownerLock->extra->lockLevel == 30 &&
               ownerLock->extra->lockFlags == 0x04);
        record("REFR 0x91D67 XTRG",
               xtrg && xtrg->extra &&
               xtrg->extra->targetFormID == 0x0008E21A);
        record("ACHR/ACRE XRGD raw retained",
               ragdoll && ragdoll->extra && ragdoll->extra->hasRagdoll &&
               ragdoll->extra->ragdollData.size() == 504 &&
               ragdollCrea && ragdollCrea->extra &&
               ragdollCrea->extra->hasRagdoll &&
               ragdollCrea->extra->ragdollData.size() == 476,
               ragdoll ? std::to_string(ragdoll->extra->ragdollData.size()) : "missing");
        record("XRGD 28B elements decoded (18 / 17)",
               ragdoll && ragdoll->extra &&
               ragdoll->extra->ragdollElements.size() == 18 &&
               ragdollCrea && ragdollCrea->extra &&
               ragdollCrea->extra->ragdollElements.size() == 17,
               ragdoll ? std::to_string(ragdoll->extra->ragdollElements.size()) : "missing");
        if (ragdoll && ragdoll->extra &&
            !ragdoll->extra->ragdollElements.empty()) {
            const auto& e = ragdoll->extra->ragdollElements.front();
            record("XRGD element0 partIndex 0..18 and finite vec3",
                   e.partIndex <= 18 && std::isfinite(e.position.x) &&
                       std::isfinite(e.rotation.x));
        }
        // XESP v943: 9661 refs; bit0 (oppositeState) count 1625; the parent
        // chain resolves every child; representative opposite-flag child
        // 0x0009FD74 (REFR) must equal parent 0x000981D0 disabled XOR 1.
        {
            size_t xespCount = 0, opposite = 0, resolved = 0, unresolved = 0;
            const ReferenceData* eulerChild = nullptr;
            const ReferenceData* eulerParent = nullptr;
            const ReferenceData* plainChild = nullptr;
            const ReferenceData* plainParent = nullptr;
            for (const auto& r : refs) {
                if (r.extra && r.extra->hasEnableParent) {
                    ++xespCount;
                    if (r.extra->enableParentFlags & 1u) ++opposite;
                    if (r.extra->enableStateResolved) ++resolved;
                    else ++unresolved;
                }
                if (r.formID == 0x0009FD74) eulerChild = &r;
                if (r.formID == 0x0005E496) plainChild = &r;
            }
            for (const auto& r : refs) {
                if (r.formID == 0x000981D0) eulerParent = &r;
                if (r.formID == 0x0005E49C) plainParent = &r;
            }
            record("XESP 9661 refs / opposite 1625 / all resolved",
                   xespCount == 9661 && opposite == 1625 &&
                       resolved == 9661 && unresolved == 0,
                   std::to_string(xespCount) + "/" + std::to_string(opposite) +
                       "/" + std::to_string(resolved));
            if (eulerChild && eulerParent) {
                const bool parentDisabled =
                    (eulerParent->flags & 0x800u) != 0;
                record("XESP 0x9FD74 = parent 0x981D0 bit11 XOR opposite(1)",
                       eulerChild->isEffectivelyDisabled() ==
                           (parentDisabled ^ true));
            }
            if (plainChild && plainParent) {
                const bool parentDisabled =
                    (plainParent->flags & 0x800u) != 0;
                record("XESP 0x5E496 = parent 0x5E49C bit11 XOR opposite(0)",
                       plainChild->isEffectivelyDisabled() == parentDisabled);
            }
        }

        const auto& packs = esm.getPackages();
        size_t ctda = 0, ctdt = 0, parsedConds = 0;
        const AIPackageData* ctdtPack = nullptr;
        for (const auto& p : packs) {
            ctda += p.conditionCount - p.ctdtCount;
            ctdt += p.ctdtCount;
            parsedConds += p.conditions.size();
            if (p.formID == 0x0002930D) ctdtPack = &p;
        }
        record("PACK CTDA 6172 + CTDT 18 -> conditions 6190",
               ctda == 6172 && ctdt == 18 && parsedConds == 6190,
               std::to_string(ctda) + "/" + std::to_string(ctdt) + "/" +
                   std::to_string(parsedConds));
        record("PACK 0x2930D CTDT parsed conditions",
               ctdtPack && ctdtPack->ctdtCount == 2 &&
               ctdtPack->conditions.size() == 2 &&
               ctdtPack->conditions[0].functionIndex == 45 &&
               ctdtPack->conditions[0].comparisonValue == 1.0f &&
               ctdtPack->conditions[0].param1 == 20 &&
               ctdtPack->conditions[1].functionIndex == 67 &&
               ctdtPack->conditions[1].param1 == 0x000280AA,
               ctdtPack ? std::to_string(ctdtPack->conditions.size()) : "missing");
    }

    // #284 phase 1: FaceGen blobs (hash+prefix), RACE XNAM/SNAM, multi SNAM,
    // REFR/ACHR extra subrecords (XLOD/XACT/XPCI/XMRC/XHRS).
    {
        auto blobHex = [](const oblivion::FaceGenBlob& b) {
            static const char* kHex = "0123456789abcdef";
            std::string s;
            s.reserve(40);
            for (uint8_t byte : b.sha1) {
                s.push_back(kHex[byte >> 4]);
                s.push_back(kHex[byte & 0x0F]);
            }
            return s;
        };
        const auto& races = esm.getRaces();
        size_t raceXnamEntries = 0, raceXnamRecords = 0, raceSnam = 0;
        size_t raceFggs = 0, raceFgga = 0, raceFgts = 0;
        const RaceData* khajiitR = nullptr;
        const RaceData* imperialR = nullptr;
        for (const auto& r : races) {
            if (!r.relations.empty()) raceXnamRecords++;
            raceXnamEntries += r.relations.size();
            if (r.snam != 0) raceSnam++;
            if (r.faceGenGeometrySymmetric.present) raceFggs++;
            if (r.faceGenGeometryAsymmetric.present) raceFgga++;
            if (r.faceGenTextureSymmetric.present) raceFgts++;
            if (r.formID == 0x000223C7) khajiitR = &r;
            if (r.formID == 0x00000907) imperialR = &r;
        }
        record("RACE XNAM 34 entries on 9 races / SNAM 15",
               raceXnamEntries == 34 && raceXnamRecords == 9 && raceSnam == 15,
               std::to_string(raceXnamEntries) + "/" + std::to_string(raceXnamRecords) +
                   "/" + std::to_string(raceSnam));
        record("RACE FGGS/FGGA/FGTS on 15 records",
               raceFggs == 15 && raceFgga == 15 && raceFgts == 15,
               std::to_string(raceFggs) + "/" + std::to_string(raceFgga) + "/" +
                   std::to_string(raceFgts));
        record("RACE 0x000223C7 Khajiit XNAM/SNAM/FaceGen",
               khajiitR && khajiitR->relations.size() == 1 &&
                   khajiitR->relations[0].factionFormID == 0x000223C7 &&
                   khajiitR->relations[0].modifier == 5 &&
                   khajiitR->snam == 0x5B54 &&
                   khajiitR->faceGenGeometrySymmetric.length == 200 &&
                   khajiitR->faceGenGeometryAsymmetric.length == 120 &&
                   khajiitR->faceGenTextureSymmetric.length == 200 &&
                   blobHex(khajiitR->faceGenGeometrySymmetric) ==
                       "3642a2e2821602dc4f7201a3a2da1e0aeb3887f2" &&
                   khajiitR->faceGenGeometrySymmetric.prefix[0] == 0x79 &&
                   khajiitR->faceGenGeometrySymmetric.prefix[1] == 0xEB &&
                   khajiitR->faceGenGeometrySymmetric.prefix[2] == 0x91 &&
                   khajiitR->faceGenGeometrySymmetric.prefix[3] == 0xBE &&
                   blobHex(khajiitR->faceGenGeometryAsymmetric) ==
                       "b110a88a11436b215220486c1081dec2fb0f389a" &&
                   blobHex(khajiitR->faceGenTextureSymmetric) ==
                       "c45d01b195decd87a0bf097784fba6734005b8ea",
               khajiitR ? blobHex(khajiitR->faceGenGeometrySymmetric) : "missing");
        record("RACE 0x00000907 Imperial SNAM/FGTS",
               imperialR && imperialR->snam == 0x358E &&
                   blobHex(imperialR->faceGenTextureSymmetric) ==
                       "1b6db15106a420b3e274f8de2019d089bc78dbe9" &&
                   imperialR->faceGenTextureSymmetric.prefix[0] == 0xDE &&
                   imperialR->faceGenTextureSymmetric.prefix[1] == 0x17 &&
                   imperialR->faceGenTextureSymmetric.prefix[2] == 0x8B &&
                   imperialR->faceGenTextureSymmetric.prefix[3] == 0xBF,
               imperialR ? blobHex(imperialR->faceGenTextureSymmetric) : "missing");

        const auto& npcs = esm.getNPCs();
        size_t npcSnamEntries = 0, npcSnamRecords = 0;
        size_t npcFggs = 0, npcFgga = 0, npcFgts = 0;
        const oblivion::NPCData* knightNpc = nullptr;
        for (const auto& n : npcs) {
            npcSnamEntries += n.factions.size();
            if (!n.factions.empty()) npcSnamRecords++;
            if (n.faceGenGeometrySymmetric.present) npcFggs++;
            if (n.faceGenGeometryAsymmetric.present) npcFgga++;
            if (n.faceGenTextureSymmetric.present) npcFgts++;
            if (n.formID == 0x00096765) knightNpc = &n;
        }
        record("NPC_ SNAM 4594 entries on 2255 records",
               npcSnamEntries == 4594 && npcSnamRecords == 2255,
               std::to_string(npcSnamEntries) + "/" + std::to_string(npcSnamRecords));
        record("NPC_ FGGS/FGGA/FGTS on 2482 records",
               npcFggs == 2482 && npcFgga == 2482 && npcFgts == 2482,
               std::to_string(npcFggs) + "/" + std::to_string(npcFgga) + "/" +
                   std::to_string(npcFgts));
        record("NPC_ 0x00096765 SNAM list + FaceGen blobs",
               knightNpc && knightNpc->factions.size() == 2 &&
                   knightNpc->factionID == 0x000134D4 &&
                   knightNpc->factions[0].factionFormID == 0x000134D4 &&
                   knightNpc->factions[0].rank == 0 &&
                   knightNpc->factions[0].unused[0] == 0x4F &&
                   knightNpc->factions[0].unused[1] == 0x44 &&
                   knightNpc->factions[0].unused[2] == 0x42 &&
                   knightNpc->factions[1].factionFormID == 0x0000AA3C &&
                   knightNpc->factions[1].rank == 0 &&
                   knightNpc->faceGenGeometrySymmetric.length == 200 &&
                   knightNpc->faceGenGeometryAsymmetric.length == 120 &&
                   knightNpc->faceGenTextureSymmetric.length == 200 &&
                   blobHex(knightNpc->faceGenGeometrySymmetric) ==
                       "5da2f59b0a3d275eebc3ebb89013d1614b3c98ef" &&
                   blobHex(knightNpc->faceGenGeometryAsymmetric) ==
                       "0d058a6679291b6bcdc6790ad67713dfd119a850" &&
                   blobHex(knightNpc->faceGenTextureSymmetric) ==
                       "f490ab3c277b37251b46bbbdb4b5ff2dfc08adf8" &&
                   knightNpc->faceGenGeometrySymmetric.prefix[0] == 0x3E &&
                   knightNpc->faceGenGeometrySymmetric.prefix[1] == 0xE0 &&
                   knightNpc->faceGenTextureSymmetric.prefix[0] == 0x7C &&
                   knightNpc->faceGenTextureSymmetric.prefix[1] == 0xB1,
               knightNpc ? std::to_string(knightNpc->factions.size()) : "missing");

        const auto& creatures = esm.getCreatures();
        size_t creaSnamEntries = 0, creaSnamRecords = 0;
        const oblivion::CreatureData* uncle = nullptr;
        for (const auto& c : creatures) {
            creaSnamEntries += c.factions.size();
            if (!c.factions.empty()) creaSnamRecords++;
            if (c.formID == 0x0009661A) uncle = &c;
        }
        record("CREA SNAM 1360 entries on 805 records",
               creaSnamEntries == 1360 && creaSnamRecords == 805,
               std::to_string(creaSnamEntries) + "/" + std::to_string(creaSnamRecords));
        record("CREA 0x0009661A SNAM entry",
               uncle && uncle->factionID == 0x00019F10 &&
                   uncle->factions.size() == 1 &&
                   uncle->factions[0].factionFormID == 0x00019F10 &&
                   uncle->factions[0].rank == 0 &&
                   uncle->factions[0].unused[0] == 0x49 &&
                   uncle->factions[0].unused[1] == 0x46 &&
                   uncle->factions[0].unused[2] == 0x5A,
               uncle ? std::to_string(uncle->factions.size()) : "missing");

        const auto& refs = esm.getReferences();
        size_t refrXlod = 0, refrXact = 0, refrXpci = 0;
        size_t achrXlod = 0, achrXmrc = 0, achrXhrs = 0, achrXpci = 0;
        const ReferenceData* lodRef = nullptr;
        const ReferenceData* actRef = nullptr;
        const ReferenceData* xpciRef = nullptr;
        const ReferenceData* achrLodRef = nullptr;
        const ReferenceData* xmrcRef = nullptr;
        const ReferenceData* xhrsRef = nullptr;
        for (const auto& r : refs) {
            if (!r.extra) continue;
            if (r.refType == 0) {
                if (r.extra->hasLod) refrXlod++;
                if (r.extra->hasXact) refrXact++;
                if (r.extra->hasXpci) refrXpci++;
            } else if (r.refType == 1) {
                if (r.extra->hasLod) achrXlod++;
                if (r.extra->hasXpci) achrXpci++;
                if (r.extra->hasXmrc) achrXmrc++;
                if (r.extra->hasXhrs) achrXhrs++;
            }
            if (r.formID == 0x000E03B6) lodRef = &r;
            if (r.formID == 0x000A75E8) actRef = &r;
            if (r.formID == 0x000281B4) xpciRef = &r;
            if (r.formID == 0x00017442) achrLodRef = &r;
            if (r.formID == 0x0002C8D9) xmrcRef = &r;
            if (r.formID == 0x0000A12C) xhrsRef = &r;
        }
        record("REFR XLOD 42981 / XACT 107 / XPCI 17",
               refrXlod == 42981 && refrXact == 107 && refrXpci == 17,
               std::to_string(refrXlod) + "/" + std::to_string(refrXact) + "/" +
                   std::to_string(refrXpci));
        record("ACHR XLOD 1 / XPCI 7 / XMRC 101 / XHRS 35",
               achrXlod == 1 && achrXpci == 7 && achrXmrc == 101 && achrXhrs == 35,
               std::to_string(achrXlod) + "/" + std::to_string(achrXpci) + "/" +
                   std::to_string(achrXmrc) + "/" + std::to_string(achrXhrs));
        record("REFR 0x000E03B6 XLOD 3 floats",
               lodRef && lodRef->extra && lodRef->extra->hasLod &&
                   lodRef->extra->lod.x > -0.119f && lodRef->extra->lod.x < -0.117f &&
                   lodRef->extra->lod.y > -0.361f && lodRef->extra->lod.y < -0.358f &&
                   lodRef->extra->lod.z > 0.925f && lodRef->extra->lod.z < 0.927f,
               lodRef ? std::to_string(lodRef->extra->lod.z) : "missing");
        record("ACHR 0x00017442 XLOD 3 floats",
               achrLodRef && achrLodRef->extra && achrLodRef->extra->hasLod &&
                   achrLodRef->extra->lod.x > 0.055f && achrLodRef->extra->lod.x < 0.057f &&
                   achrLodRef->extra->lod.y == 0.0f &&
                   achrLodRef->extra->lod.z > 0.998f && achrLodRef->extra->lod.z < 1.0f,
               achrLodRef ? "found" : "missing");
        record("REFR 0x000A75E8 XACT=13 / 0x000281B4 XPCI=0x894",
               actRef && actRef->extra && actRef->extra->hasXact &&
                   actRef->extra->xactValue == 13 &&
                   xpciRef && xpciRef->extra && xpciRef->extra->hasXpci &&
                   xpciRef->extra->xpciFormID == 0x00000894,
               xpciRef && xpciRef->extra ? std::to_string(xpciRef->extra->xpciFormID) : "missing");
        record("ACHR 0x0002C8D9 XMRC=0x37C30 / 0x0000A12C XHRS=0x3291A",
               xmrcRef && xmrcRef->extra && xmrcRef->extra->hasXmrc &&
                   xmrcRef->extra->xmrcValue == 0x00037C30 &&
                   xhrsRef && xhrsRef->extra && xhrsRef->extra->hasXhrs &&
                   xhrsRef->extra->xhrsValue == 0x0003291A,
               xhrsRef && xhrsRef->extra ? std::to_string(xhrsRef->extra->xhrsValue) : "missing");
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    std::printf("[EsmLayoutTests] finished in %.1f ms\n",
                std::chrono::duration<float, std::milli>(t1 - t0).count());
    return getFailCount() == 0;
}
