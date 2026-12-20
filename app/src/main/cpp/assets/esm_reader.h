#pragma once

#include <cstdint>
#include <cstring>
#include <array>
#include <string>
#include <vector>
#include <unordered_map>
#include <memory>
#include <functional>
#include <glm/glm.hpp>

// Script VM data structures (for SCPT record storage)
#include "../script/script_context.h"
#include "../quest/quest_record.h"

namespace oblivion {

// ============================================================================
// TES4 ESM/ESP Record Format
// ============================================================================

// Record flags (bits in header.flags)
static constexpr uint32_t REC_FLAG_COMPRESSED = 0x00040000;
static constexpr uint32_t REC_FLAG_DELETED   = 0x00000020;

// Group types (used in GRUP records)
enum class GroupType : uint32_t {
    Top      = 0,  // Top-level records
    World    = 1,  // World children
    Int      = 2,  // Internal cell children
    Ext      = 3,  // External cell children
    Cell     = 4,  // Cell persistent/temporary
    Topic   = 5,   // Dialogue topics
    CellChild = 6, // Cell child records
    TopicChild = 7,// Topic child records
    Dial = 8,
    DialChild = 9,
    Quest = 10,
    QuestChild = 11,
    NavMesh = 12,
    Misc = 13,
};

// Field types in subrecords
enum class FieldType : uint8_t {
    Unknown = 0,
    String = 1,    // ZString (null-terminated)
    Integer = 2,   // 32-bit int
    Float = 3,     // 32-bit float
    Binary = 4,    // Raw bytes
    FormID = 5,    // Object reference
};

// A single subrecord within a record
struct SubRecord {
    char tag[4];          // 4-char tag (e.g., "FULL", "NAME", "DATA")
    std::vector<uint8_t> data;
    size_t size() const { return data.size(); }
};

struct RecordIndex {
    char recType[4] = {0,0,0,0};
    uint32_t formID = 0;
    uint32_t flags = 0;
    uint32_t dataSize = 0;
    uint64_t fileOffset = 0;  // Offset in file (after header, before compressed data)
    bool compressed = false;
    uint32_t decompSize = 0;  // Decompressed size (if compressed)
    // Label of the nearest enclosing cell-children GRUP (type 6).
    // LAND/PGRD/REFR records carry no cell FormID of their own, so this is the
    // only way to associate them with the cell that owns them.
    uint32_t parentFormID = 0;
    // Label of the nearest enclosing WorldChildren GRUP (type 1). Its label is
    // the WRLD FormID, which is the only reliable way to tell which worldspace
    // an exterior CELL belongs to: the CELL record itself carries no WRLD link.
    uint32_t worldspaceFormID = 0;
};

// A record (CELL, NPC_, WEAP, etc.)
struct ESMRecord {
    char recType[4] = {0,0,0,0};
    uint32_t dataSize = 0;
    uint32_t flags = 0;
    uint32_t formID = 0;
    // FormID of the cell that owns this record, taken from the enclosing
    // cell-children GRUP. Only meaningful for LAND/PGRD/REFR/ACHR/ACRE.
    uint32_t parentFormID = 0;
    // FormID of the worldspace this record lives in (0 for interior content),
    // taken from the enclosing WorldChildren GRUP label.
    uint32_t worldspaceFormID = 0;
    std::vector<SubRecord> subRecords;

    // Helpers
    const SubRecord* findSubRecord(const char* tag) const;
    std::string getString(const char* tag) const;
    uint32_t getUint(const char* tag) const;
    int32_t getInt(const char* tag) const;
    float getFloat(const char* tag) const;
    uint32_t getFormID(const char* tag) const;
};

// GRUP header (20 bytes: tag(4) + groupSize(4) + groupLabel(4) + groupType(4) + skip(4))
struct GroupHeader {
    char recType[4];        // "GRUP"
    uint32_t groupSize;     // Total group size (including this header)
    uint32_t groupLabel;    // World/cell ID or just label
    uint32_t groupType;     // GroupType enum
    // stamp(2) + unknown(2) skipped during parsing
};

// High-level record data (decoded from a parsed record)
struct CellData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    uint32_t worldspaceID = 0;  // 0 = interior
    int32_t gridX = 0;
    int32_t gridY = 0;
    // 2026-12-15 probe (CELL 35494 records, uncompressed):
    // DATA is 1 byte on all 35494; bit0 = Is Interior Cell (xEdit; verified:
    // 1855 interiors no XCLC have bit0=1, all 33560 XCLC exteriors bit0=0).
    uint8_t flags = 0;
    // True when the cell sits inside a WorldChildren GRUP, i.e. it is an
    // exterior cell that owns a grid coordinate. Interior cells have no grid
    // position and must never claim one.
    bool isExterior = false;
    // Water level for this cell from the XCLW subrecord. Oblivion stores a
    // large negative sentinel (e.g. -2000/-4000) when the cell carries an
    // explicit "no water here" marker, and a positive world-unit height for
    // actual water surfaces. decodeCell flips the sentinel to NaN so callers
    // can treat hasWaterLevel + a valid height as "water present".
    float waterLevel = 0.0f;
    bool hasWaterLevel = false;
    // XCWT subrecord: the WATR FormID that defines this cell's water colour,
    // opacity and texture. 0 when the cell carries no explicit water type.
    uint32_t waterTypeFormID = 0;
    // XCLL (36 B, 1770 interiors): Ambient/Directional/Fog colors 4B each,
    // Fog Near/Far f32, Dir Rotation XY/Z s32, Dir Fade f32, Fog Clip f32.
    bool hasLighting = false;
    uint32_t ambientColor = 0;
    uint32_t directionalColor = 0;
    uint32_t fogColor = 0;
    float fogNear = 0.0f;
    float fogFar = 0.0f;
    int32_t directionalRotXY = 0;
    int32_t directionalRotZ = 0;
    float directionalFade = 1.0f;
    float fogClip = 0.0f;
    // Other CELL subrecords (2026-12-15 probe): XCMT music u8 (1871),
    // XCCM climate FormID (55), XOWN owner (820), XGLB owner global (1),
    // XRNK faction rank i32 (32), XCLR region FormIDs (25685 records).
    uint8_t music = 0;
    uint32_t climateFormID = 0;
    uint32_t ownerFormID = 0;
    uint32_t ownerGlobalFormID = 0;
    int32_t ownerRank = 0;
    std::vector<uint32_t> regionFormIDs;
};

/// AI Package types stored in the PKDT subrecord: byte 2 for the 4-byte PKDT
/// layout, byte 4 for the 8-byte layout. Both are decoded into
/// AIPackageData::packageType.
///
/// Values 0..11 are the only types present in the retail game data. The
/// original engine reserves 12..32 for internally generated packages which
/// never appear in an ESM file; they are listed in the trailing comment so the
/// enum can be cross-referenced against the engine's type name table.
enum class AIPackageType : uint8_t {
    FIND = 0,             // Find
    FOLLOW = 1,           // Follow (target: player or actor)
    ESCORT = 2,           // Escort (lead target to a location)
    EAT = 3,              // Eat
    SLEEP = 4,            // Sleep
    WANDER = 5,           // Wander
    TRAVEL = 6,           // Travel
    ACCOMPANY = 7,        // Accompany
    USE_ITEM_AT = 8,      // Use Item At
    AMBUSH = 9,           // Ambush
    FLEE_NOT_COMBAT = 10, // Flee not Combat
    CAST_MAGIC = 11       // Cast Magic
    // 12 Combat, 13 CombatLow, 14 Activate, 15 Alarm, 16 Flee, 17 Trespass,
    // 18 Dialogue, 19 Spectator, 20 ReactToDead, 21 GetUp from Chair/Bed,
    // 22 Mount Horse, 23 Dis-mount Horse, 24 Do Nothing, 25 Cast Target Spell,
    // 26 Cast Touch Spell, 27 Vampire Feed, 28 Surface, 29 Search for Attacker,
    // 30 Clear Mount Position, 31 Summon Creature Defend, 32 Movement Blocked
};

/// AI Package data from ESM
///
/// A PACK record is built from these subrecords:
///   PKDT - package flags plus the package type (4-byte or 8-byte layout)
///   PLDT - location (type, reference/cell FormID, radius)
///   PSDT - schedule (start hour at byte 3, duration in hours at offset 4)
///   PTDT - target (type, reference/object FormID, count)
///   CTDA - conditions, 24 bytes each
struct AIPackageData {
    uint32_t formID = 0;
    std::string editorID;

    uint32_t packageFlags = 0;       // PKDT offset 0 (u16 when PKDT is 4 bytes)
    uint8_t packageType = 0;         // PKDT byte 2 (short form) / byte 4 (long form)

    // PSDT - schedule (8 B, xEdit order): Month u8 @0 (0xFF = any),
    // Day of week u8 @1 (0xFF = any), Date u8 @2 (0 = any), Time u8 @3
    // (0xFF = any), Duration u32 @4 (hours, 0 = unconstrained).
    uint8_t scheduleMonth = 0xFF;
    uint8_t scheduleDayOfWeek = 0xFF;
    uint8_t scheduleDate = 0;
    uint32_t startHour = 0xFF;
    uint32_t scheduleDuration = 0;   // Duration in hours; 0 = unconstrained

    // PLDT - location
    int32_t locationType = 0;        // PLDT offset 0
    uint32_t locationFormID = 0;     // PLDT offset 4
    int32_t locationRadius = 0;      // PLDT offset 8

    // PTDT - target
    int32_t targetKind = 0;          // PTDT offset 0
    uint32_t targetFormID = 0;       // PTDT offset 4
    int32_t targetCount = 0;         // PTDT offset 8

    // v1015 §5.1 presence bits for the 0x5672A0 classification (pkg+0x24 /
    // pkg+0x28 are pointers in the original; decodePackage records whether
    // the subrecord was present).
    bool hasPldt = false;
    bool hasPtdt = false;
    bool hasPsdt = false;

    // Condition list size in the exe is both CTDA (24 B, 6172) and CTDT
    // (20 B old form, 18) appended through 0x56A7B0: total 6190. conditionCount
    // counts every parsed condition subrecord; ctdtCount is the CTDT subset.
    uint32_t conditionCount = 0;
    uint32_t ctdtCount = 0;
    std::vector<QuestCondition> conditions;

    // False while this is still a bare PKID placeholder captured from an
    // actor record; true once the PACK record has been merged in.
    bool resolved = false;
};

/// Human readable name of an AI package type, matching the engine's own type
/// name table. Returns "Unknown" for the internally generated types that never
/// appear in an ESM file.
inline const char* getAIPackageTypeName(uint8_t type) {
    switch (type) {
        case 0: return "Find";
        case 1: return "Follow";
        case 2: return "Escort";
        case 3: return "Eat";
        case 4: return "Sleep";
        case 5: return "Wander";
        case 6: return "Travel";
        case 7: return "Accompany";
        case 8: return "Use Item At";
        case 9: return "Ambush";
        case 10: return "Flee not Combat";
        case 11: return "Cast Magic";
        default: return "Unknown";
    }
}

// One 8-byte SNAM entry: faction FormID + rank + 3 unassigned bytes. Kept for
// all entries in order; factionID on NPCData/CreatureData remains the first
// entry's FormID for existing consumers.
struct SnamFactionEntry {
    uint32_t factionFormID = 0;
    uint8_t rank = 0;
    std::array<uint8_t, 3> unused{};
};

// Large FaceGen payloads (FGGS/FGGA/FGTS) are kept as length + SHA-1 + first
// 32 bytes only; the raw bytes are not interpreted here.
struct FaceGenBlob {
    bool present = false;
    uint32_t length = 0;
    std::array<uint8_t, 20> sha1{};
    std::array<uint8_t, 32> prefix{};
};

struct NPCData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string race;
    uint32_t raceID = 0;
    // CNAM carries the actor's class as a 4-byte CLAS formID in the retail
    // master file (see character/face_gen_data.h, TAG_CNAM "class"). The
    // formID is kept here and turned into the display name below by
    // ESMFile::resolveClassReferences(), which needs the CLAS records to be
    // decoded first; className therefore holds the resolved name, not the raw
    // subrecord bytes.
    uint32_t classFormID = 0;
    std::string className;
    // 2026-12-15 probe (NPC_ 2482 records, all compressed 0x40000):
    // ACBS 16 B = Flags u32 @0, Base spell points u16 @4, Fatigue u16 @6,
    // Barter gold u16 @8, Level (offset) s16 @10, Calc min u16 @12,
    // Calc max u16 @14. Level was wrongly read from byte @4 (base spell pts).
    uint32_t acbsFlags = 0;
    int16_t level = 1;      // ACBS +10 s16 (negative = PC level offset)
    bool isFemale = false;  // ACBS flags bit 0 (0x00000001)
    uint16_t baseSpellPoints = 0;
    uint16_t fatigue = 50;
    uint16_t barterGold = 0;
    uint16_t calcMin = 0;
    uint16_t calcMax = 0;
    uint32_t factionID = 0;  // first SNAM FACT FormID (full list in factions)
    std::vector<SnamFactionEntry> factions;  // all SNAM entries in record order
    // FGGS/FGGA/FGTS: 200/120/200 B on all 2482 records; stored hashed.
    FaceGenBlob faceGenGeometrySymmetric;   // FGGS
    FaceGenBlob faceGenGeometryAsymmetric;  // FGGA
    FaceGenBlob faceGenTextureSymmetric;    // FGTS
    // Fixed-length FaceGen coefficient arrays (#288, v928/v937/v940):
    // FGGS = f32[50] geometry symmetric, FGGA = f32[30] geometry asymmetric,
    // FGTS = f32[50] texture symmetric. FNAM is faceRace (u16) below.
    static constexpr size_t kFaceGenFggsCount = 50;
    static constexpr size_t kFaceGenFggaCount = 30;
    static constexpr size_t kFaceGenFgtsCount = 50;
    std::array<float, kFaceGenFggsCount> fggs{};
    std::array<float, kFaceGenFggaCount> fgga{};
    std::array<float, kFaceGenFgtsCount> fgts{};
    bool hasFggs = false;
    bool hasFgga = false;
    bool hasFgts = false;
    uint32_t health = 50;
    uint32_t stamina = 50;
    uint32_t magicka = 50;

    // DATA (33 B, 2482/2482): 21 skill bytes (Armorer..Speechcraft),
    // Health u16 @21, 2 unused, 8 attribute bytes @25 (Strength..Luck).
    uint8_t skills[21] = {0};
    uint8_t attributes[8] = {0};

    // AIDT (12 B, 2482/2482): Aggression/Confidence/Energy/Responsibility
    // u8 @0..3, Buys/Sells and Services u32 @4, Teaches s8 @8,
    // Maximum training level u8 @9, 2 unused. The old reader took mood@4
    // and aiFlags@5, which are service-flag bytes, not fields.
    uint8_t aggression = 0;         // 0-100: aggression level
    uint8_t confidence = 50;        // 0-100: confidence level
    uint8_t energy = 50;            // 0-100: energy level
    uint8_t responsibility = 50;    // 0-100: responsibility
    uint32_t servicesFlags = 0;     // AIDT +4 (buys/sells and services)
    int8_t teaches = 0;             // AIDT +8 (training skill)
    uint8_t maxTrainingLevel = 0;   // AIDT +9

    // Remaining scalar subrecords (2026-12-15 probe):
    //   INAM 200, SCRI 1089, SPLO 3687 (1182 records), HNAM 2373, LNAM 2373,
    //   ENAM 1866 (single per record in corpus), HCLR 2482, ZNAM 451,
    //   FNAM 2482 (u16).
    uint32_t deathItemFormID = 0;   // INAM
    uint32_t scriptFormID = 0;      // SCRI
    std::vector<uint32_t> spellFormIDs;  // SPLO
    uint32_t hairFormID = 0;        // HNAM
    float hairLength = 0.0f;        // LNAM
    uint32_t eyeFormID = 0;         // ENAM
    uint32_t hairColor = 0;         // HCLR (4 bytes)
    uint32_t combatStyleFormID = 0; // ZNAM
    uint16_t faceRace = 0;          // FNAM (2 bytes)
    // 2026-12-16 probe: NPC_ has MODL 2482, MODB 2482, KFFZ 3 records
    // (multiple NUL-separated animation names inside one subrecord). NPC_ has
    // no NIFZ / NIFT / CSDT / CSDI / MOD2..4 (CREA-only).
    std::string modelPath;                 // MODL
    std::vector<std::string> animationFiles;  // KFFZ

    // AI Packages referenced by the PKID subrecords. Oblivion stores one u32
    // package FormID per entry; the largest NPC_ record in the retail master
    // file carries 60 of them.
    std::vector<AIPackageData> aiPackages;

    // Inventory entries carried by the CNTO subrecords (one base item FormID
    // plus a signed count each). Shopkeepers keep their barter stock and their
    // purse here, so a NPC_ that owns item 0x0000000F (Gold) can trade.
    struct NPCItem {
        uint32_t itemFormID = 0;
        int32_t count = 0;
    };
    std::vector<NPCItem> items;
};

/// Creature (CREA) record
struct CreatureData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    // 2026-12-16 probe (CREA 914 records): model/sound enumeration.
    //   NIFZ 903 subrecords (NUL-separated model names inside one subrecord),
    //   NIFT 338 (4 B, all zero in shipped data), KFFZ 114 (animations),
    //   CSDT/CSDI/CSDC 669 sets (type u32, sound FormID, chance u8),
    //   NAM0 69 blood spray zstring, NAM1 10 blood decal zstring.
    std::vector<std::string> modelList;       // NIFZ
    uint32_t modelListTextureInfo = 0;        // NIFT
    bool hasModelListTextureInfo = false;
    std::vector<std::string> animationFiles;  // KFFZ
    struct SoundType {
        uint32_t type = 0;        // CSDT: 0 LeftFoot .. 9 Weapon
        uint32_t soundFormID = 0; // CSDI: SOUN FormID
        uint8_t chance = 0;       // CSDC: 0..100
    };
    std::vector<SoundType> soundTypes;
    std::string bloodSprayPath;  // NAM0
    std::string bloodDecalPath;  // NAM1
    // 2026-12-15 probe (CREA 914 records, uncompressed; same shape as NPC_):
    //   ACBS 16 B: Flags u32 @0, Base spell points u16 @4, Fatigue u16 @6,
    //   Barter gold u16 @8, Level s16 @10, Calc min/max u16 @12/@14.
    //   DATA 20 B: Type u8 @0 (0 creature,1 daedra,2 undead,3 humanoid,
    //   4 horse,5 giant), Combat@1, Magic@2, Stealth@3, Soul@4, unused@5,
    //   Health u16 @6, unused 2 B @8..9, Attack Damage u16 @10,
    //   attributes[8] @12..19.
    //   RNAM 1 B Attack reach (914/914), ZNAM Combat style FormID (883),
    //   TNAM Turning Speed f32, BNAM Base Scale f32, WNAM Foot Weight f32,
    //   CSCR Inherits Sounds from FormID (817), SNAM 8 B factions (1360,
    //   first FormID stored), SCRI 256, INAM 9, SPLO 1380 (600 records),
    //   AIDT 12 B same layout as NPC_.
    uint32_t acbsFlags = 0;
    int16_t level = 1;        // ACBS +10 s16 (negative = PC level offset)
    uint16_t baseSpellPoints = 0;
    uint16_t fatigue = 50;
    uint16_t barterGold = 0;
    uint16_t calcMin = 0;
    uint16_t calcMax = 0;
    uint8_t creatureType = 0; // DATA +0
    uint32_t health = 50;     // DATA +6 u16
    uint32_t combat = 0;      // DATA +1
    uint32_t magic = 0;       // DATA +2
    uint32_t stealth = 0;     // DATA +3
    uint32_t attackDamage = 5;  // DATA +10 u16
    uint32_t soulLevel = 0;   // DATA +4 (0-5)
    uint8_t attributes[8] = {0};  // DATA +12 (Strength..Luck)
    // AIDT 12 B (914/914)
    uint8_t aggression = 0;
    uint8_t confidence = 50;
    uint8_t energy = 50;
    uint8_t responsibility = 50;
    uint32_t servicesFlags = 0;
    int8_t teaches = 0;
    uint8_t maxTrainingLevel = 0;
    // References / movement scalars.
    uint32_t factionID = 0;      // first SNAM FACT FormID (full list in factions)
    std::vector<SnamFactionEntry> factions;  // all SNAM entries in record order
    uint32_t scriptFormID = 0;   // SCRI
    uint32_t deathItemFormID = 0;  // INAM
    std::vector<uint32_t> spellFormIDs;  // SPLO
    uint8_t attackReach = 0;     // RNAM (u8)
    uint32_t combatStyleFormID = 0;  // ZNAM
    float turningSpeed = 0.0f;   // TNAM
    float baseScale = 1.0f;      // BNAM
    float footWeight = 3.0f;     // WNAM
    uint32_t inheritsSoundsFrom = 0;  // CSCR

    // AI Packages referenced by the PKID subrecords (one u32 FormID per entry).
    std::vector<AIPackageData> aiPackages;

    // #290 (v939): CNTO inventory entries (8 B: item FormID u32 + count i32;
    // 678 CREA records / 1,826 entries in the shipped ESM).
    struct CreatureItem {
        uint32_t itemFormID = 0;
        int32_t count = 0;
    };
    std::vector<CreatureItem> items;
    // MODT model texture/material blocks, kept raw (24 B per block; 545 CREA
    // records / 1,251 blocks in the shipped ESM). Read by exe 0x51e03b ->
    // 0x46db00 -> 0x46d750 (len % 24 == 0) but no port consumer yet.
    std::vector<uint8_t> modelTextures;
};

struct WeaponData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    uint32_t damage = 10;
    uint32_t value = 50;
    float weight = 5.0f;      // DATA f32 at +24 (was WNAM, which does not exist)
    uint32_t health = 100;    // DATA u32 at +20
    uint32_t enchantID = 0;
    uint16_t weaponType = 0;  // 0=ShortBlade, 1=LongBlade, 2=Blunt1H, 3=Blunt2H, 4=Blade2H, 5=Bow, 6=Staff
    // 2026-12-16 (#284 phase 5): fields already present in DATA 30 B and
    // consumed later by #236/#245 (combat formula verification).
    float speed = 1.0f;         // DATA f32@4
    float reach = 1.0f;         // DATA f32@8
    uint32_t ignoresResistance = 0;  // DATA u32@12 (Ignores Normal Weapon Resistance)
};

struct QuestData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    uint8_t flags = 0;
    uint8_t priority = 0;
    // 2026-12-16 probe (QUST 390 records): SCRI 255 (4 B script FormID),
    // ICON 283 (string). DATA is 2 B flags/priority on all 390.
    uint32_t scriptFormID = 0;
    std::string iconPath;
    QuestRecord questRecord;
};

/// Dialogue response (INFO record) — a single line in a dialogue topic
struct InfoData {
    uint32_t formID = 0;
    std::string editorID;
    uint32_t dialFormID = 0;         // Parent DIAL formID
    std::string responseText;        // NAM1 — NPC response text
    // NAM2 is a voice-acting direction for the performer, not player-facing
    // text: 19,316 of 23,877 are empty and the non-empty ones read like
    // "Lucien Lachance -- sinister" or "compulsive lying". Never show it.
    std::string actingNotes;         // NAM2 — acting direction (not player text)
    // 2026-12-16 probe (INFO 19278 records): DATA is 3 B on 19276 and 2 B on
    // 2 records. xEdit: Type u8@0, NextSpeaker u8@1, Flags u8@2. Measured:
    // byte1 only takes 0/1/2 (NextSpeaker), byte2 carries the bit flags
    // (0/2/10/1/4/16/8/34...). The old reader took byte1 as infoFlags.
    uint8_t responseType = 0;        // DATA[0] — owning topic category
    uint8_t nextSpeaker = 0;         // DATA[1] — next speaker enum (0..2)
    uint8_t infoFlags = 0;           // DATA[2] — per-INFO flags
    // TRDT is 16 bytes: Emotion Type u32@0, Emotion Value s32@4, unused@8,
    // Response Number u8@12, unused 3B.
    uint32_t emotionType = 0;        // TRDT[0] u32 — 0..6
    int32_t emotionValue = 0;        // TRDT[4] s32
    uint8_t responseNumber = 0;      // TRDT[12] — 1-based response ordinal
    // 2026-12-16 probe: NAME 1342 (Add Topics), TCLT 9698 (Choices),
    // TCLF 4141 (Link From) are 4 B DIAL FormIDs.
    std::vector<uint32_t> addTopicFormIDs;   // NAME
    std::vector<uint32_t> choiceFormIDs;     // TCLT
    std::vector<uint32_t> linkFromFormIDs;   // TCLF
    // ANAM, CNAM and QSTN do not occur in INFO records, so faction and quest
    // requirements are read from CTDA conditions instead.
    uint32_t factionFormID = 0;      // Faction condition (from CTDA)
    int32_t factionRank = -1;        // Required faction rank (from CTDA)
    uint32_t questFormID = 0;        // Linked quest (QSTI)
    int32_t questStage = -1;         // Required quest stage (from CTDA)
    std::string conditionFunction;   // Condition function name (CTDA)
    std::vector<QuestCondition> conditions;  // all parsed CTDA conditions
    script::ScriptData resultScript; // Inline INFO script, when SCHR is present
};

struct DialogData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string questName;
    uint8_t flags = 0;               // DIAL has no flags subrecord (DATA is 1B type); kept for API compatibility
    uint8_t dialogType = 0;          // DATA[0] 0=Topic, 1=Conversation, 2=Combat, 3=Persuasion, 4=Detection, 5=Service, 6=Misc
    // 2026-12-16 probe (DIAL 3817 records): QSTI subrecords are 4 B QUST
    // FormIDs and repeat (4372 total, all resolve to existing QUST).
    std::vector<uint32_t> questFormIDs;
    std::vector<InfoData> infos;     // Child INFO records
};

/// Decode an INFO record body into `info`. Exposed so the host tests can
/// exercise the on-disk layout without an ESM file.
void decodeInfoRecord(const ESMRecord& rec, InfoData& info);

/// Worldspace definition
struct WorldData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    // 2026-12-16 probe (WRLD 84 records, uncompressed):
    //   DATA 1 B flags (bit0 small world, bit1 can't fast travel, bit2
    //     Oblivion worldspace, bit4 no LOD water; all 84 are 1 B).
    //   NAM0/NAM9 8 B each = two f32 bounds (min/max), NOT i32 (all coords
    //     in the corpus are integral, so they are stored as int32_t below).
    //   CNAM climate FormID (27), NAM2 water FormID (54), SNAM music u32 (39),
    //     ICON map image path (5), MNAM 16 B map data (54).
    //   OFST (world offset data, variable size up to 70200 B on Tamriel) is
    //     recorded in WRLD.md but not retained (no consumer, large payload).
    uint8_t flags = 0;
    int32_t minX = 0, minY = 0;           // NAM0 (two f32 in the file)
    int32_t maxX = 0, maxY = 0;           // NAM9 (two f32 in the file)
    // Parent worldspace FormID (classic Oblivion uses WNAM as the parent
    // worldspace reference, e.g. Bruma -> WNAM=0x3C Tamriel). It is NOT a
    // WATR water color reference and carries no water height, so the engine
    // does not derive default-water surfaces from it.
    uint32_t parentWorldspaceFormID = 0;
    uint32_t climateFormID = 0;
    uint32_t waterFormID = 0;
    uint32_t music = 0;
    std::string mapImagePath;
    bool hasMapData = false;
    uint32_t mapWidth = 0;
    uint32_t mapHeight = 0;
    int16_t mapNorthwestX = 0;
    int16_t mapNorthwestY = 0;
    int16_t mapSoutheastX = 0;
    int16_t mapSoutheastY = 0;
    // Reserved: Oblivion WRLD records carry no WHGT/water height subrecord,
    // so no default-water plane is derived. Kept at zero intentionally.
};

/// Spell definition (SPEL record)
struct SpellData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    // SPIT type (UESP spec): 0=spell, 1=disease, 2=power, 3=lesser, 4=ability,
    // 5=poison. Parsed and stored but intentionally unconsumed until typed
    // Ability/Disease/Power behavior is implemented (RE v230 2-3) - the
    // connection point for that work.
    // SPIT (16 B, all 1137 SPEL in Oblivion.esm):
    //   +0 u8 type (+3 zero pad), +4 u32 cost, +8 u8 level (+3 uninit pad),
    //   +12 u8 flags (+3 uninit pad; bytes 13..15 carry 0xCD garbage in shipped
    //   data, so only +12 is the value). 2026-12-15 probe.
    uint8_t spellType = 0;
    uint32_t cost = 0;
    uint8_t level = 0;           // 0=novice .. 4=master
    uint32_t flags = 0;          // SPIT +12 u8 (0x01..0x80)
    // SCIT (script effect, at most one per spell in Oblivion.esm: 89/1137):
    //   +0 u32 script FormID, +4 u32 magic school, +8 char4 visual effect code,
    //   +12 u8 hostile. Shipped variants are 4 B (FormID only, 5 records),
    //   12 B (+school+code, 4 records) and 16 B (all, 80 records); bytes 13..15
    //   are unused/uninitialized.
    bool hasScriptEffect = false;
    uint32_t scriptEffectFormID = 0;
    uint32_t scriptEffectSchool = 0;
    std::string scriptEffectCode;
    uint8_t scriptEffectHostile = 0;
    // Effects (EFID + EFIT pairs)
    std::vector<uint32_t> effectFormIDs;    // Reference to MGEF records
    std::vector<float> effectMagnitudes;
    std::vector<uint32_t> effectAreas;
    std::vector<uint32_t> effectDurations;
    uint32_t effectType = 0;  // legacy: derived effect category (see SpellEffectType)
    // Oblivion stores EFID as the 4-character MGEF editorID code, not a formID.
    std::vector<std::string> effectCodes;
    // EFIT actorValue of each effect, in the same order as effectCodes.
    // Codes such as FOAT (Fortify Attribute) and FOSK (Fortify Skill) select
    // the concrete attribute/skill through this value.
    std::vector<uint32_t> effectActorValues;
    // Resolved from the first MGEF referenced by this spell (6 = unknown/unresolved).
    uint32_t school = 6;
    // actorValue of the first effect (0 when the spell has no effect).
    uint32_t actorValue = 0;
};

/// Enchantment (ENCH) record
struct EnchantmentData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    uint32_t enchantType = 0;    // 0=scroll, 1=staff, 2=weapon, 3=apparel
    uint32_t chargeAmount = 0;
    uint32_t enchantCost = 0;
    // 2026-12-15 probe (ENCH 1542 records): ENIT is always 16 B:
    //   Type u32 @0, Charge u32 @4, Cost u32 @8, No-autocalc Flags u8 @12,
    //   bytes @13..@15 are uninitialized garbage (0xCD etc.) in most records.
    uint32_t flags = 0;          // ENIT +12 u8 (0x01 = No Autocalc Cost)
    // Effects (EFID + EFIT pairs)
    std::vector<uint32_t> effectFormIDs;
    std::vector<float> effectMagnitudes;
    std::vector<uint32_t> effectAreas;
    std::vector<uint32_t> effectDurations;
    // Oblivion stores EFID as the 4-character MGEF editorID code, not a formID.
    std::vector<std::string> effectCodes;
    // EFIT actorValue of each effect, in the same order as effectCodes.
    // Codes such as FOAT (Fortify Attribute) and FOSK (Fortify Skill) select
    // the concrete attribute/skill through this value.
    std::vector<uint32_t> effectActorValues;
    // SCIT (script effect): 40/1542 records, max 1 per record, 37x16B + 2x12B
    // + 1x4B; every SCIT is immediately followed by a FULL script-effect name
    // (FULL never occurs without SCIT in the corpus).
    bool hasScriptEffect = false;
    uint32_t scriptEffectFormID = 0;
    uint32_t scriptEffectSchool = 0;
    std::string scriptEffectCode;
    uint8_t scriptEffectHostile = 0;
};

/// Magic Effect (MGEF) record
struct MagicEffectData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string description;
    uint32_t school = 0;         // 0=alteration, 1=conjuration, 2=destruction, 3=illusion, 4=mysticism, 5=restoration
    float baseCost = 0.0f;
    // 2026-12-15 probe (MGEF 145 records, xEdit + UESP agree):
    //   DATA 36 B required + 28 B optional (64 B total; 144x64, 1x36):
    //   +0 Flags u32, +4 Base cost f32, +8 Assoc item u32 (actor value or
    //   FormID), +12 Magic school u32, +16 Resist value s32 (-1 or 61..68),
    //   +20 Counter Effect Count u16, +22 unused 2 B (0xCD garbage),
    //   +24 Light FormID, +28 Projectile speed f32, +32 Effect shader FormID,
    //   +36 Enchant effect FormID, +40 Casting sound, +44 Bolt sound,
    //   +48 Hit sound, +52 Area sound, +56/+60 CE enchant/barter factors f32.
    // ESCE holds Counter Effect Count 4-char codes (41 records, 4..20 B).
    // The old reader took Flags from +16 (Resist value) instead of +0.
    uint32_t flags = 0;
    int32_t resistValue = -1;    // DATA +16 (s32; -1 = none)
    uint16_t counterEffectCount = 0;
    std::vector<std::string> counterEffects;  // ESCE 4-char codes
    uint32_t lightFormID = 0;    // DATA +24
    float projectileSpeed = 0.0f;  // DATA +28
    uint32_t effectShaderFormID = 0;  // DATA +32
    uint32_t enchantEffectFormID = 0; // DATA +36 (64 B only)
    uint32_t castingSoundFormID = 0;  // DATA +40
    uint32_t boltSoundFormID = 0;     // DATA +44
    uint32_t hitSoundFormID = 0;      // DATA +48
    uint32_t areaSoundFormID = 0;     // DATA +52
    float ceEnchantFactor = 0.0f;     // DATA +56
    float ceBarterFactor = 0.0f;      // DATA +60
    float baseMagnitude = 0.0f;
    float baseDuration = 0.0f;
    float range = 0.0f;
    uint32_t effectType = 0;     // 0=other, 1=fire, 2=frost, 3=shock, 4=drain, 5=absorb, 6=disintegrate
    uint32_t actorValue = 0;     // Which attribute/skill is affected
    uint32_t linkedFormID = 0;   // Summoned creature / bound item formID (0 when actorValue is used)
};

/// Skill (SKIL) record
struct SkillData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string description;
    std::string iconPath;
    // 2026-12-16 probe (SKIL 21 records): INDX s32 = skill ID (12..32),
    // DATA 20 B = Action s32@0, Attribute u32@4, Specialization u32@8,
    // Use Values f32×2 @12/@16. The old decoder looked for a non-existent
    // SKDT subrecord and read ANAM (a text string) as a 4 B attribute, so
    // every DATA field stayed at its default.
    uint32_t skillID = 0;        // INDX / Action enum (12..32)
    uint32_t specialization = 0; // 0=Combat, 1=Magic, 2=Stealth
    float useMult = 0.0f;        // Use Value 0 (@12)
    float offsetMult = 0.0f;     // Use Value 1 (@16)
    uint32_t improveMult = 0;    // unused legacy field
    std::vector<uint32_t> governingAttribute; // Attribute (@4)
    // ANAM/JNAM/ENAM/MNAM rank descriptions.
    std::string apprenticeText;
    std::string journeymanText;
    std::string expertText;
    std::string masterText;
};

/// Birthsign (BSGN) record
struct BirthsignData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string description;
    std::string texturePath;     // Star texture path
    std::vector<uint32_t> spellFormIDs; // Powers granted by this birthsign
};

/// Container (CONT) record
struct ContainerData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    float weight = 0.0f;         // DATA f32 at +1 (capacity)
    uint8_t flags = 0;           // DATA u8 at +0 (0x02 = respawns)
    uint32_t openSoundID = 0;    // SNAM
    uint32_t closeSoundID = 0;   // QNAM
    uint32_t scriptFormID = 0;   // SCRI
    // Items in container (CNTO subrecords)
    struct ContainerItem {
        uint32_t itemFormID = 0;
        uint32_t count = 1;
    };
    std::vector<ContainerItem> items;
};

/// Light (LIGH) data
struct LightData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    // 2026-12-15 probe (LIGH 1625 records): DATA is 32 B (1064) or 24 B (561).
    //   32 B (xEdit + UESP agree): Time s32 @0 (usually -1 = infinite),
    //   Radius u32 @4 (not float), Color u32 @8, Flags u32 @12,
    //   Falloff f32 @16, FOV f32 @20, Value u32 @24, Weight f32 @28.
    //   24 B (#279 recheck 2026-12-16) [inferred; xEdit and UESP disagree]:
    //   UESP says Falloff/FOV are skipped (defaults 1 / 90) and @16/@20 are
    //   Value/Weight. All 561 records have zero tail, matching Value=Weight=0
    //   like every 32 B record, while no 32 B record has falloff/fov 0 -> read
    //   @16/@20 as Value/Weight and keep the 1/90 defaults for Falloff/FOV.
    //   The 1.0 / 90.0 defaults are UESP defaults, not directly observed.
    //   FNAM: fade value f32 (1559 records; 66 missing, xEdit default 1.0).
    //   SNAM 75 (4 B SOUN), SCRI 42 (4 B FormID).
    int32_t duration = 0;        // Time in seconds (-1 = infinite)
    uint32_t radius = 0;
    uint32_t color = 0;          // RGBA color bytes
    uint32_t flags = 0;          // 0x0001 = dynamic, 0x0002 = can carry, 0x0004 = negative, 0x0008 = flicker, etc.
    float falloff = 1.0f;        // [inferred] UESP default 1 when 24 B skips it
    float fov = 90.0f;           // [inferred] UESP default 90 when 24 B skips it
    float weight = 0;
    uint32_t value = 0;
    float fadeValue = 1.0f;      // FNAM
    uint32_t soundFormID = 0;    // SNAM
    uint32_t scriptFormID = 0;   // SCRI
};

/// Sound (SOUN) data
struct SoundData {
    uint32_t formID = 0;
    std::string editorID;
    std::string soundPath;       // FNAM - sound file path
    // 2026-12-16 probe (SOUN 1140 records): SNDX 12 B on 1138 records, SNDD
    // 8 B on 2 records (same leading 8 bytes as SNDX). Layout per xEdit/UESP:
    //   +0 Minimum attenuation distance u8 (x5 game units)
    //   +1 Maximum attenuation distance u8 (x100)
    //   +2 Frequency adjustment % s8
    //   +3 Unknown u8
    //   +4 Flags u16 (0x01 random freq .. 0x80 360 LFE)
    //   +6 Unknown u16
    //   +8 Static attenuation u16 (/100 dB)
    //   +10 Stop time u8, +11 Start time u8
    // The old code looked for a non-existent "SOUN" subrecord and left all
    // fields at zero.
    uint8_t minAttenuation = 0;
    uint8_t maxAttenuation = 0;
    int8_t frequencyAdjust = 0;
    uint16_t flags = 0;
    uint16_t staticAttenuation = 0;
    uint8_t stopTime = 0;
    uint8_t startTime = 0;
    bool hasSoundData = false;
};

/// Tree (TREE) data
struct TreeData {
    uint32_t formID = 0;
    std::string editorID;
    std::string modelPath;
    std::string iconPath;
    // 2026-12-16 probe (TREE 142 records): TREE has no INGR/CNTO. The old
    // decoder looked for those and left ingredientFormID/harvestChance at 0.
    // Actual subrecords: SNAM = SpeedTree seeds (u32 array, 4..28 B),
    // CNAM 32 B (leaf curvature, min/max leaf angle, branch/leaf dimming,
    // shadow radius s32, rock speed, rustle speed), BNAM 8 B (billboard
    // width/height).
    std::vector<uint32_t> seeds;
    float leafCurvature = 0.0f;
    float minLeafAngle = 0.0f;
    float maxLeafAngle = 0.0f;
    float branchDimming = 0.0f;
    float leafDimming = 0.0f;
    int32_t shadowRadius = 0;
    float rockSpeed = 0.0f;
    float rustleSpeed = 0.0f;
    float billboardWidth = 0.0f;
    float billboardHeight = 0.0f;
};

/// Flora (FLOR) data
struct FloraData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    // 2026-12-15 probe (FLOR 155 records): the ingredient subrecord is PFIG
    // (4 B INGR FormID, 153/153 resolve to an INGR record) and seasonal
    // production is PFPC (4 u8 bytes: Spring, Summer, Fall, Winter, 155/155;
    // values like 0x64646464 = 100 per season). FLORA has no INGR/CNTO tags;
    // the old reader used those names and always left these fields 0.
    // SCRI 5 records (4 B FormID).
    uint32_t ingredientFormID = 0;  // PFIG - harvested ingredient
    uint8_t seasonProduction[4] = {0, 0, 0, 0};  // PFPC Spring/Summer/Fall/Winter
    uint32_t scriptFormID = 0;      // SCRI
};

/// Activator (ACTI) data
struct ActivatorData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    uint32_t scriptFormID = 0;
    uint32_t soundFormID = 0;   // SNAM: SOUN FormID (50/1252 ACTI, all 4 B)
};

/// Apparatus (APPA) data
struct ApparatusData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    // 2026-12-15 probe (APPA 23 records) / xEdit + UESP agree:
    //   DATA 13 B = Type u8 @0 (0 mortar & pestle, 1 alembic, 2 calcinator,
    //   3 retort), Value u32 @1 (unaligned), Weight f32 @5, Quality f32 @9.
    // The old code read a nonexistent "APPA" subrecord for quality and had
    // weight/value at +0/+4. SCRI 3 records (4 B FormID).
    uint8_t type = 0;
    uint32_t value = 0;
    float weight = 0;
    float quality = 0;
    uint32_t scriptFormID = 0;
};

/// Eyes (EYES) data
struct EyesData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string iconPath;
    uint32_t flags = 0;         // 0x01 = playable
};

/// Hair (HAIR) data
struct HairData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    uint32_t flags = 0;         // 0x01 playable, 0x02 not male, 0x04 not female, 0x08 fixed
};

/// Climate (CLMT) data
struct ClimateData {
    uint32_t formID = 0;
    std::string editorID;
    // 2026-12-16 probe (CLMT 19 records, uncompressed): WLST is an array of
    // 8 B {WTHR FormID u32, chance s32} entries inside one subrecord, 1..7
    // entries (sizes 8/24/40/56; all multiples of 8). The old code required a
    // 64 B subrecord and read 16 FormIDs, so it never matched any record.
    struct WeatherEntry {
        uint32_t weatherFormID = 0;
        int32_t chance = 0;
    };
    std::vector<WeatherEntry> weathers;
    // TNAM 6 B (19/19): sunrise begin/end, sunset begin/end (10-minute units),
    // volatility u8, moon bits/phase u8. v1023 (0x5422F0 / 0x543200 / 0x53C5E0):
    // bit7 (0x80) = Masser, bit6 (0x40) = Secunda, low 6 bits = moon phase
    // period (TamrielClimate TNAM[5]=0xC3). The old 0x01/0x02 comment was wrong.
    uint8_t sunriseBegin = 0;
    uint8_t sunriseEnd = 0;
    uint8_t sunsetBegin = 0;
    uint8_t sunsetEnd = 0;
    uint8_t volatility = 0;    // 0-255 (v1023 loader byte / 0x5422F0 threshold)
    uint8_t moons = 0;         // bit7 Masser, bit6 Secunda, low6 phase period
    // v1023 CLMT loader 0x4BECF0: FNAM (+0x38 TESTexture, sun), GNAM (+0x44
    // TESTexture, sun glare), MODL (+0x18 TESModel, stars NIF). MODB is present
    // in the ESM data (15/15, 0.0) but 0x4BECF0 has no MODB branch and never
    // reads it, so it is intentionally not decoded here.
    std::string sunTexturePath;    // FNAM
    std::string glareTexturePath;  // GNAM
    std::string starsModelPath;    // MODL
};

/// Region (REGN) data
struct RegionData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    // 2026-12-16 probe (REGN 211 records, uncompressed): RCLR is a 4 B map
    // color on all 211 records (not a FormID array). ICON canopy shadow path
    // appears once. WNAM containing worldspace (210). RPLI 4 B + RPLD
    // variable point list (379 records) are recorded but not decoded.
    uint32_t mapColor = 0;
    uint32_t worldSpaceFormID = 0;
    std::string iconPath;
    // Weather types for this region (flattened across all type-3 RDAT entries).
    // RDWT is an array of 8 B (weatherFormID u32, chance u32) entries inside a
    // single subrecord; 57 subrecords expand to 262 weather entries.
    struct RegionWeather {
        uint32_t weatherFormID = 0;
        uint32_t chance = 0;
    };
    std::vector<RegionWeather> weathers;
    // Each RDAT (8 B: type u32, override u8, priority u8, unused 2) opens a
    // typed entry that owns the following subrecords until the next RDAT:
    //   2 Objects: RDOT array of 52 B object structs (71 subrecords,
    //              3506 entries; only Object FormID is kept)
    //   3 Weather: RDWT array of 8 B pairs (262 entries)
    //   4 Map:     RDMP map name zstring
    //   5 Land:    ICON path (1 record)
    //   6 Grass:   RDGS array of 8 B (grassFormID u32 + unused 4; 4 entries)
    //   7 Sound:   RDMD music type u32 + RDSD sound data (not decoded)
    struct RegionDataEntry {
        uint32_t type = 0;
        uint8_t overrideFlag = 0;
        uint8_t priority = 0;
        uint32_t musicType = 0;
        std::string mapName;
        std::vector<uint32_t> objectFormIDs;
        std::vector<RegionWeather> weathers;
        std::vector<uint32_t> grassFormIDs;
    };
    std::vector<RegionDataEntry> entries;
};

/// Static (STAT) data
struct StaticData {
    uint32_t formID = 0;
    std::string editorID;
    std::string modelPath;
};

/// Leveled Item/Creature entry
struct LeveledListEntry {
    uint32_t referencedFormID = 0;   // Reference to NPC_, WEAP, ARMO, etc.
    uint16_t level = 0;              // Minimum level for this entry
    uint16_t count = 1;              // Count/number
};

/// Leveled List base (LVLI = items, LVLC = creatures, LVSP = spells)
struct LeveledListData {
    uint32_t formID = 0;
    std::string editorID;
    // 2026-12-16 probe (LVLC 682 / LVLI 1398 / LVSP 306):
    //   LVLD is 1 B chance none; LVLF is a separate 1 B flags subrecord
    //   (missing on 37 LVLC / 22 LVLI records -> default 0).
    //   LVLO is 12 B { level u16@0, unused u16@2, formID u32@4,
    //   count u16@8, unused u16@10 } or 8 B without the count (default 1).
    //   The old decoder expected LVLD >= 2 B and read LVLO formID@0, so no
    //   chance/flags and garbage referencedFormIDs were produced.
    uint8_t chanceNone = 0;          // LVLD (0-100)
    uint8_t flags = 0;               // LVLF bits 0/1 per type
    std::vector<LeveledListEntry> entries;
    uint32_t templateFormID = 0;     // TNAM (LVLC creature template, 176)
    uint32_t scriptFormID = 0;       // SCRI (LVLC, 27)
};

/// NavMesh triangle (3 vertex indices + adjacency flags)
struct NavMeshTriangle {
    uint16_t vertex[3] = {0, 0, 0};  // Indices into vertex array
    int16_t adjacentEdge[3] = {-1, -1, -1};  // Adjacent triangle index per edge (-1=none)
};

/// NavMesh (NAVM) record — AI pathfinding data
struct NavMeshData {
    uint32_t formID = 0;
    std::string editorID;
    uint32_t cellFormID = 0;          // Owning cell FormID (from NVER reference)
    glm::vec3 location{0.0f, 0.0f, 0.0f};  // Origin offset
    int32_t numVertices = 0;
    int32_t numTriangles = 0;
    std::vector<glm::vec3> vertices;
    std::vector<NavMeshTriangle> triangles;
};

/// Armor (ARMO) record — equipment definition
struct ArmorData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    uint32_t value = 0;                // DATA u32 at +2
    float weight = 0.0f;               // DATA float at +10
    float armorRating = 0.0f;          // DATA u16 at +0, divided by 100 (UESP/xEdit)
    int32_t health = 0;                // DATA u32 at +6
    uint32_t enchantmentID = 0;        // ENAM FormID
    uint32_t bipedModelID = 0;         // BMDT low16 biped flags (bit index == EquipSlot)
    uint32_t bmdtFlags = 0;            // BMDT raw: u16 biped flags, u8 general flags, 1 pad
    uint32_t flags = 0;
    uint8_t armorType = 0;             // 1 = heavy (general flag bit7), 0 = light
    std::string modelPath;            // MODL
    // Remaining ARMO subrecords (UESP Mod File Format/ARMO, #267). Sizes drive
    // the reads: strings are NUL terminated, the *B words are 4 bytes, and the
    // *T payloads have no known layout (24/48/72/... bytes), so they stay raw.
    uint32_t scriptID = 0;                    // SCRI script FormID
    uint16_t enchantmentPoints = 0;           // ANAM enchantment points
    bool questItem = false;                   // record flag 0x400
    std::string iconPath;                     // ICON (male)
    std::string iconPath2;                    // ICO2 (female)
    std::string worldModelPath;               // MOD2 (male world model)
    std::string femaleModelPath;              // MOD3 (female biped model)
    std::string femaleWorldModelPath;         // MOD4 (female world model)
    float boundRadius = 0.0f;                 // MODB (UESP: purpose unknown; values are float radii)
    float worldBoundRadius = 0.0f;            // MO2B
    float femaleBoundRadius = 0.0f;           // MO3B
    float femaleWorldBoundRadius = 0.0f;      // MO4B
    bool hasBoundRadius = false;              // MODB present (41 MO2B values are exactly 0.0)
    bool hasWorldBoundRadius = false;         // MO2B present
    bool hasFemaleBoundRadius = false;        // MO3B present
    bool hasFemaleWorldBoundRadius = false;   // MO4B present
    std::vector<uint8_t> modelTextures;            // MODT raw
    std::vector<uint8_t> worldModelTextures;       // MO2T raw
    std::vector<uint8_t> femaleModelTextures;      // MO3T raw
    std::vector<uint8_t> femaleWorldModelTextures; // MO4T raw
};

/// Book (BOOK) record — skill books and regular books
struct BookData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string description;           // DESC subrecord
    // DATA is 10 bytes in every record (887/887 in Oblivion.esm):
    //   Flags u8 @0 (0x01 Scroll, 0x02 Can't be taken), Teaches s8 @1
    //   (0xFF = none), Value u32 @2, Weight f32 @6.
    // The engine copies only the first 2 bytes into +0x88 (AH v881).
    uint8_t flags = 0;
    int8_t teaches = -1;               // skill index 0..20, -1 = none
    uint32_t value = 0;
    float weight = 0.0f;
    std::string modelPath;
    std::string iconPath;              // ICON (884/887, NUL-terminated string)
    uint32_t scriptFormID = 0;         // SCRI (112/887, 4 B FormID)
    uint32_t enchantmentFormID = 0;    // ENAM (307/887, 4 B ENCH FormID)
    uint16_t enchantmentPoints = 0;    // ANAM (17/887, u16; all 17 are 1)
};

/// Faction (FACT) record
struct FactionRank {
    // 2026-12-16 probe (FACT 476 records): each rank is RNAM(s32 rank#),
    // MNAM(male zstring), FNAM(female zstring), INAM(insignia zstring).
    int32_t rankNumber = 0;
    std::string maleName;
    std::string femaleName;
    std::string insignia;
};

struct FactionRelation {
    uint32_t factionFormID = 0;
    int32_t modifier = 0;
};

struct FactionData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;              // FULL name
    uint8_t flags = 0;                 // DATA 1 B flags
    // CNAM 4 B float crime gold multiplier (347/476; default 1.0 when absent;
    // 346 values 1.0, 1 value 1.5). Old code looked for non-existent CRIM
    // and read it as an int, so the value was always 0.
    float crimeGoldMultiplier = 1.0f;
    std::vector<FactionRank> ranks;
    // XNAM 8 B = target faction FormID u32 + modifier s32 (660 records, all
    // targets exist; range -200..100). Old code required >=12 B so relations
    // were never parsed.
    std::vector<FactionRelation> relations;
};

/// Race (RACE) record
struct RaceData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;              // FULL name
    std::string description;           // DESC subrecord
    // Skill bonuses: (skill AV index 0x0C..0x20, bonus). The RACE DATA subrecord
    // stores up to 7 of these; an AV of 0xFF marks an unused slot (skipped). The
    // AV order is the canonical skill order (Armorer..Speechcraft), the same as
    // Player::Skills (v664, measured against Oblivion.esm).
    std::vector<std::pair<uint8_t, int8_t>> skillBonuses;
    // Attribute base values, from the RACE ATTR subrecord. Measured against
    // Oblivion.esm (2026-11-27, V-664-2): ATTR is 16 bytes = 8 male u8 then 8
    // female u8. The AttrIndex order below IS that byte order (Strength first,
    // Luck last); UESP's per-race M/F table matches every value (Argonian and
    // Imperial checked byte for byte).
    enum AttrIndex {
        kStrength = 0, kIntelligence, kWillpower, kAgility,
        kSpeed, kEndurance, kPersonality, kLuck, kAttrCount
    };
    static_assert(kAttrCount == 8, "RACE ATTR is 16 bytes = 8 male u8 + 8 female u8");
    // True only when the record carried an ATTR subrecord of the measured 16
    // bytes. The accessor below returns 0 without it, so callers must test this
    // flag rather than read 0 as a value: an all-zero ATTR is not a valid race,
    // and treating "absent" as 0 would wipe a fallback base.
    bool hasAttr = false;
    std::array<uint8_t, kAttrCount> attrMale{};
    std::array<uint8_t, kAttrCount> attrFemale{};
    // The one accessor: value for one sex (false = male, true = female); 0 for a
    // record without ATTR or an out-of-range index. Keep the sex a bool so
    // NPC::isFemale can be passed straight through (no 0/1 inversion).
    uint8_t attr(AttrIndex index, bool female) const {
        const size_t i = static_cast<size_t>(index);
        if (i >= kAttrCount) return 0;
        return female ? attrFemale[i] : attrMale[i];
    }
    uint32_t maleVoiceFormID = 0;   // VNAM 8 B (5/15; 0 = none)
    uint32_t femaleVoiceFormID = 0;
    // DNAM (8 B): Default Hair Male/Female HAIR FormIDs (12/15 records).
    uint32_t defaultHairMaleFormID = 0;
    uint32_t defaultHairFemaleFormID = 0;
    // CNAM (1 B): Default Hair Color (15/15 records; e.g. Imperial 13).
    uint8_t defaultHairColor = 0;
    // PNAM/UNAM (4 B float each): FaceGen main/face clamp (each 7/15 records;
    // xEdit marks them required but 8/15 shipped races lack them).
    float facegenMainClamp = 0.0f;
    float facegenFaceClamp = 0.0f;
    // DATA +16..+31: 4 floats (Male Height, Female Height, Male Weight,
    // Female Weight). All 15 records carry DATA 36 B. xEdit defaults them to 1.
    float maleHeight = 1.0f;
    float femaleHeight = 1.0f;
    float maleWeight = 1.0f;
    float femaleWeight = 1.0f;
    // Body / face part arrays (RACE INDX+MODL+MODB+ICON). The EXE keeps them
    // as head[9] plus body[2][5], indexed directly by the INDX value (v926);
    // there is no 19-entry name table. Head names are the FaceGen node names
    // FaceGenFace/Ears/Ears/Mouth/TeethLower/TeethUpper/Tongue/EyeLeft/Right
    // (0xb10ca8); body local 0..4 map to global biped slots {2,3,4,5,15}
    // (UpperBody, LowerBody, Hand, Foot, Tail; BMDT bits 0x04,0x08,0x10,0x20,0x8000).
    struct BodyPart {
        uint32_t indx = 0;          // raw INDX value (head 0..8, body 0..4)
        bool present = false;       // an INDX subrecord claimed this slot
        float boundRadius = 0.0f;   // MODB (4 B float)
        std::string modelPath;      // MODL zstring
        std::string iconPath;       // ICON zstring
    };
    static constexpr size_t kHeadPartCount = 9;
    static constexpr size_t kBodyPartCount = 5;
    inline static constexpr const char* kHeadPartNames[kHeadPartCount] = {
        "FaceGenFace", "FaceGenEars", "FaceGenEars", "FaceGenMouth",
        "FaceGenTeethLower", "FaceGenTeethUpper", "FaceGenTongue",
        "FaceGenEyeLeft", "FaceGenEyeRight"};
    inline static constexpr const char* kBodyPartNames[kBodyPartCount] = {
        "UpperBody", "LowerBody", "Hand", "Foot", "Tail"};
    inline static constexpr uint8_t kBodyGlobalBipedSlot[kBodyPartCount] = {2, 3, 4, 5, 15};
    inline static constexpr uint16_t kBodyBipedBit[kBodyPartCount] = {
        0x0004, 0x0008, 0x0010, 0x0020, 0x8000};
    std::array<BodyPart, kHeadPartCount> headParts{};
    std::array<BodyPart, kBodyPartCount> maleBodyParts{};
    std::array<BodyPart, kBodyPartCount> femaleBodyParts{};
    // Body data: MODL of the male/female body section (after MNAM/FNAM).
    // MNAM/FNAM themselves are 0-byte section markers, not model paths.
    // Vanilla only Khajiit (KhajiitTail.NIF) and Argonian (Tail.NIF) are
    // nonempty, so the original's FUN_0052bdb0 derives "beast" from these
    // body MODL strings (no DATA flag bit).
    std::string maleModelPath;
    std::string femaleModelPath;
    bool isBeast() const { return !maleModelPath.empty() || !femaleModelPath.empty(); }
    std::vector<uint32_t> spellFormIDs;  // Racial spells (SPLO references)
    // XNAM (8 B, 34 entries on 9 races): target race FormID + relation
    // modifier s32 (same shape as FACT relations; seen -10, -5, 0, +5).
    std::vector<FactionRelation> relations;
    // SNAM (2 B, 15/15): raw value (e.g. Imperial 0x358E, Khajiit 0x5B54).
    // No established meaning; kept verbatim.
    uint16_t snam = 0;
    // FGGS/FGGA/FGTS (200/120/200 B, 15/15): FaceGen payloads as hash+prefix.
    FaceGenBlob faceGenGeometrySymmetric;   // FGGS
    FaceGenBlob faceGenGeometryAsymmetric;  // FGGA
    FaceGenBlob faceGenTextureSymmetric;    // FGTS
    // Fixed-length FaceGen coefficient arrays (#288, v1007 S0): RACE FGGS =
    // f32[50] geometry symmetric, FGGA = f32[30] geometry asymmetric, FGTS =
    // f32[50] texture symmetric, decoded like NPCData's arrays.
    std::array<float, 50> fggs{};
    std::array<float, 30> fgga{};
    std::array<float, 50> fgts{};
    bool hasFggs = false;
    bool hasFgga = false;
    bool hasFgts = false;
    // V-664-3: RACE stores no starting-health field. Level-1 max health is
    // 2 x Endurance (fPCBaseHealthMult 2.0), derived per sex from ATTR; the
    // decoder leaves this at 0 and callers use startingHealthFor(). Kept for
    // callers (ui_character_creation) that copy the derived value into it.
    uint32_t startingHealth = 0;
    uint32_t startingHealthFor(bool female) const {
        return static_cast<uint32_t>(attr(kEndurance, female)) * 2u;
    }
    // HNAM / ENAM (RE v638): the race's hair and eye form IDs, each a 4-byte
    // array. Kept for #211, which applies the selected hair/eye to the actor.
    std::vector<uint32_t> hairFormIDs;
    std::vector<uint32_t> eyeFormIDs;
    // #210: per-gender hair style counts and the eye count. Resolved in the
    // manager's post-load pass, because the accept/reject flags live on the
    // HAIR/EYES records, not on RACE (RE v638: HAIR bit1 = usable, bit2 = not
    // male, bit4 = not female; EYES bit1 = usable). Style max = count - 1 and
    // Eyes max = eyeCount - 1 (both are "count - 1" in the original).
    uint32_t maleHairCount = 0;
    uint32_t femaleHairCount = 0;
    uint32_t eyeCount = 0;
    // DATA subrecord byte32..35 (u32 flags): bit0 = playable. Vanilla carries
    // DATA on all 15 races, so this stays 0 only for a record without it
    // (RE v369: the original copies DATA 36 bytes to [TESRace+0x50], byte32
    // landing at +0x70 where the race list walk tests bit0).
    uint32_t flags = 0;
};

/// Class (CLAS) record
struct ClassData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;              // FULL name
    std::string description;           // DESC subrecord
    uint32_t primaryAttribute1 = 0;     // DATA +0x00, attribute enum 0..7
    uint32_t primaryAttribute2 = 0;     // DATA +0x04, attribute enum 0..7
    // DATA +0x0C..+0x27: seven class skills stored as skill ids 0x0C..0x20.
    // Every class in the corpus stays inside that range, so the ids fit in a
    // byte; an id outside the window is rejected the way FUN_0051C0F0 does and
    // stays 0.
    uint8_t majorSkills[7] = {0};
    uint8_t flags = 0;                  // DATA +0x28: bit0 autocalcs, bit1 guard (v261)
    // DATA +0x2C: buys/sells and services mask (u32; only 4-byte values
    // 0x3D9F / 0x20483 etc. occur, so the width is settled by real data).
    uint32_t services = 0;
    // DATA +0x30 s8 trainer skill index (skill id = value + 0x0C) and
    // +0x31 u8 maximum training level. Both live only in the 52-byte DATA
    // variant (80/111); the 48-byte variant leaves them at the zero-init
    // defaults, matching the original's min(DATA size, 0x34) copy.
    int8_t teaches = 0;
    uint8_t maxTrainingLevel = 0;
};

/// Placed object/NPC reference in the world
struct ReferenceData {
        uint32_t formID = 0;           // This reference's formID
        uint32_t baseFormID = 0;       // FormID of the base object (NPC_, WEAP, etc.)
        uint32_t cellFormID = 0;       // Parent cell formID
        // Enclosing WorldChildren GRUP label (WRLD FormID); 0 for interior refs.
        uint32_t worldspaceFormID = 0;
        // Raw ESM position, which is Z-up: X = east, Y = north, Z = height.
        // Exterior references store absolute world coordinates; interior
        // references store coordinates relative to the cell origin. Consumers
        // rendering in the engine's Y-up world must swap Y and Z.
        glm::vec3 position{0.0f, 0.0f, 0.0f};
        glm::vec3 rotation{0.0f, 0.0f, 0.0f};
        float scale = 1.0f;
        uint16_t flags = 0;
        // Reference kind: 0 = object (REFR), 1 = actor NPC (ACHR), 2 = actor creature (ACRE)
        uint8_t refType = 0;
                // Door intercept target (XTEL subrecord, 28 bytes), present only on
                // door-base references. The leading u32 is the FormID of the target
                // door reference — not the destination cell — so the destination cell
                // is resolved lazily after all references and cells are loaded. The
                // remaining 24 bytes are the target door's pos/rot (Z-up, like the
                // reference DATA block). XTEL is the only door-transition data source;
                // links are one-way in general (this corpus has exactly one one-way
                // link out of 4,397), so consumers must not assume symmetry.
                bool hasXtel = false;
                uint32_t doorTargetFormID = 0;
                glm::vec3 doorTargetPos{0.0f, 0.0f, 0.0f};
                glm::vec3 doorTargetRot{0.0f, 0.0f, 0.0f};
        // 2026-12-16 #284: rare REFR/ACHR/ACRE subrecords kept in a heap-allocated
        // Extra so the 1,029,280-reference array stays ~8 bytes/ref heavier
        // instead of carrying ~100 bytes per reference. Only ~15k references
        // allocate an Extra.
        struct Extra {
            // XESP 8 B: Enable parent reference + opposite-enable flag.
            // v943: only the low byte of dword1 (bit0 = oppositeState) is read
            // by the EXE (0x420380 / 0x420340); bits 1..31 are discarded.
            // Effective disabled state = parent record-flag bit11 (0x800) XOR
            // (enableParentFlags & 1), resolved by resolveReferenceEnableStates.
            bool hasEnableParent = false;
            uint32_t enableParentFormID = 0;
            uint8_t enableParentFlags = 0;
            bool enableStateResolved = false;
            bool enableStateDisabled = false;
            // XLOC 12 B: Lock Level u8@0, Key FormID u32@4, Flags u8@8 (bit2
            // = leveled lock; bytes 9..11 uninitialized garbage).
            bool hasLock = false;
            uint8_t lockLevel = 0;
            uint32_t lockKeyFormID = 0;
            uint8_t lockFlags = 0;
            // XOWN / XRNK / XGLB ownership.
            uint32_t ownerFormID = 0;
            int32_t ownerRank = 0;
            bool hasOwnerRank = false;
            uint32_t ownerGlobalFormID = 0;
            // XMRK / FNAM / TNAM / FULL map marker data.
            bool isMapMarker = false;
            uint8_t mapFlags = 0;
            uint8_t mapMarkerType = 0;
            std::string fullName;
            // XESP-adjacent / miscellaneous scalars.
            uint32_t targetFormID = 0;          // XTRG
            uint32_t teleportMarkerFormID = 0;  // XRTM
            int32_t levelModifier = 0;          // XLCM
            uint32_t itemCount = 1;             // XCNT
            bool openByDefault = false;         // ONAM (0 B)
            bool hasSpeedTreeSeed = false;      // XSED
            uint8_t speedTreeSeed = 0;
            // XRGD ragdoll data (ACHR/ACRE, variable length, 28 B elements;
            // kept raw and also decoded into 28 B element structs, v943).
            bool hasRagdoll = false;
            std::vector<uint8_t> ragdollData;
            struct RagdollElement {
                uint8_t partIndex = 0;      // +0x00 (part/node index 0..18)
                std::array<uint8_t, 3> pad{};  // +0x01..+0x03 unused padding
                glm::vec3 position{0.0f, 0.0f, 0.0f};  // +0x04..+0x0f
                glm::vec3 rotation{0.0f, 0.0f, 0.0f};  // +0x10..+0x1b (Euler rad)
            };
            std::vector<RagdollElement> ragdollElements;
            // XLOD 12 B: three f32 (42,981 REFR + 1 ACHR).
            bool hasLod = false;
            glm::vec3 lod{0.0f, 0.0f, 0.0f};
            // XACT 4 B: raw value; shipped data is 13 (106x) or 5 (1x).
            bool hasXact = false;
            uint32_t xactValue = 0;
            // XPCI 4 B: FormID; all 24 occurrences (17 REFR + 7 ACHR) point to
            // CELL records.
            bool hasXpci = false;
            uint32_t xpciFormID = 0;
            // XMRC / XHRS 4 B (ACHR only, 101 / 35). v931: stored as FormID in
            // ExtraData 0x44 / 0x58; kept in raw fields for now.
            bool hasXmrc = false;
            uint32_t xmrcValue = 0;
            bool hasXhrs = false;
            uint32_t xhrsValue = 0;
        };
        std::unique_ptr<Extra> extra;

        // Effective disabled state (record header flag bit 0x800 after
        // applying the XESP parent chain; v943). Refs without XESP use their
        // own record flag.
        bool isEffectivelyDisabled() const {
            if (extra && extra->enableStateResolved)
                return extra->enableStateDisabled;
            return (flags & 0x800u) != 0;
        }
        bool isEnabled() const { return !isEffectivelyDisabled(); }
        };

/// Terrain data from a LAND record. Oblivion (TES4) LAND is a 33x33 grid, not
/// the 65x65 grid used by Morrowind (TES3).
struct TerrainData {
        // FormID of the cell that owns this LAND record. LAND records are keyed
        // by their own FormID, so this comes from the enclosing cell-children
        // GRUP label.
        uint32_t formID = 0;
        // LAND DATA (4 B u32 flags; probe 2026-12-16: 31823/31823 are 4 B,
        // bit0 height/normals, bit1 vertex colours, bit2 layers, bit3 unknown,
        // bit4 auto-calc normals; bit10 'Ignored'). Shipped values are e.g.
        // 0x1F (13111), 0x1D (7974), 0x19 (8568).
        uint32_t dataFlags = 0;
        // VHGT is retained in its raw form: 33x33 signed byte gradients plus the
        // cell's float base height. An absolute height is the cumulative sum of
        // the gradients, so the raw payload is lossless and four times smaller
        // than a materialised float grid. Across the 31,823 LAND records in
        // Oblivion.esm that is ~35 MB instead of ~140 MB, and only the handful of
        // cells that are actually rendered ever need expanding.
        std::vector<int8_t> heightDeltas;  // GRID*GRID, row-major, south to north
        float heightOffset = 0.0f;
        // Base texture FormID per quadrant (BTXT), indexed 0=SW, 1=SE, 2=NW, 3=NE
        uint32_t baseTextures[4] = {0, 0, 0, 0};
        std::vector<uint32_t> textureFormIDs;   // VTEX: landscape texture FormIDs
                // ATXT/VTXT additive layers: landscape textures painted over the base
                // quadrants with per-vertex opacities. Kept compact - a layer holds one
                        // ATXT entry and the sparse positions from its following VTXT records,
                        // then expands to a dense 33x33 grid only for cells that get rendered.
                        struct AddedLayer {
                    uint32_t textureFormID = 0;        // LTEX FormID (from ATXT)
                    uint8_t quadrant = 0;              // 0=SW, 1=SE, 2=NW, 3=NE
                    uint8_t layer = 0;                 // 0-7 (BTXT is the lowest layer)
                    std::vector<uint16_t> positions;   // packed quadrant indices 0..288 (see decodeTerrain)
                    std::vector<float> opacities;      // parallel to positions, 0.0-1.0 (sparse, > 0 only)
                        };
                        std::vector<AddedLayer> addedLayers;
                        // VNML (vertex normals) and VCLR (vertex colours) are deliberately not
        // retained: nothing consumes them and a 3,267-byte copy of each per LAND
        // record would cost ~208 MB. Normals are derived from the height grid at
        // mesh-build time, which is what the renderer and physics already do.

        static constexpr int GRID = 33;

        bool hasHeights() const { return heightDeltas.size() == GRID * GRID; }

        /// Materialise the raw gradients into absolute heights, in game units.
        /// Returns an empty vector when the record carries no usable VHGT.
        std::vector<float> expandHeights() const;

        /// Single absolute height, in game units. O(y + x), so prefer
        /// expandHeights() when more than a couple of samples are needed.
        float heightAt(int x, int y) const;
};

/// Clothing (CLOT) record
struct ClothingData {
        uint32_t formID = 0;
        std::string editorID;
        std::string fullName;
        uint32_t value = 0;
        float weight = 0.0f;
        uint32_t enchantmentID = 0;
        std::string modelPath;
        // 2026-12-15 probe (CLOT 604 records, mirrors ArmorData / ARMO #267):
        //   DATA 8 B = value u32 @0 + weight f32 @4 (604/604, current fields)
        //   BMDT 4 B = u16 biped flags + u8 general flags (0x01 hide rings,
        //     0x02 hide amulets, 0x40 non-playable) + 1 pad (byte 3 garbage)
        //   ENAM 404 (4 B FormID), ANAM 8 (u16 enchantment points),
        //   SCRI 26 (4 B FormID), ICON 599, ICO2 124, MOD2/3/4 world models,
        //   MODB/MO2B/MO3B/MO4B 4 B float bound radii, *T raw payloads.
        uint32_t bmdtFlags = 0;
        uint32_t scriptID = 0;
        uint16_t enchantmentPoints = 0;
        std::string iconPath;
        std::string iconPath2;
        std::string worldModelPath;
        std::string femaleModelPath;
        std::string femaleWorldModelPath;
        float boundRadius = 0.0f;
        float worldBoundRadius = 0.0f;
        float femaleBoundRadius = 0.0f;
        float femaleWorldBoundRadius = 0.0f;
        bool hasBoundRadius = false;
        bool hasWorldBoundRadius = false;
        bool hasFemaleBoundRadius = false;
        bool hasFemaleWorldBoundRadius = false;
        std::vector<uint8_t> modelTextures;
        std::vector<uint8_t> worldModelTextures;
        std::vector<uint8_t> femaleModelTextures;
        std::vector<uint8_t> femaleWorldModelTextures;
};

/// Ingredient (INGR) record — alchemy reagent
struct IngredientData {
        uint32_t formID = 0;
        std::string editorID;
        std::string fullName;
        uint32_t value = 0;
        float weight = 0.0f;
        std::string modelPath;
        // 2026-12-15 probe (INGR 173 records):
        //   DATA = 4 B float weight (173/173)
        //   ENIT = 8 B: Value s32 @0, Flags u8 @4 (0x01 No Auto-Calculate,
        //          0x02 Food Item), bytes @5..@7 are uninitialized padding
        //          (0xCDCDCD etc. in shipped data)
        //   ICON zstring 173, SCRI 4 B FormID 15, SCIT 16 B 5 (one per record)
        std::string iconPath;
        uint32_t scriptFormID = 0;
        uint8_t enitFlags = 0;
        // Up to 4 magic effects
        std::vector<uint32_t> effectFormIDs;    // IRQD subrecords
        std::vector<float> effectMagnitudes;    // IRQF
        std::vector<uint32_t> effectAreas;      // IRQA
        std::vector<uint32_t> effectDurations;  // IRQT
        // EFIT @16 type and @20 actorValue, aligned with the other vectors.
        std::vector<uint32_t> effectActorValues;
        // Oblivion stores EFID as the 4-character MGEF editorID code, not a formID.
        std::vector<std::string> effectCodes;
        // SCIT (script effect), same layout as SPEL (4/12/16 B).
        bool hasScriptEffect = false;
        uint32_t scriptEffectFormID = 0;
        uint32_t scriptEffectSchool = 0;
        std::string scriptEffectCode;
        uint8_t scriptEffectHostile = 0;
};

/// Potion/Alchemy (ALCH) record
struct AlchemyData {
        uint32_t formID = 0;
        std::string editorID;
        std::string fullName;
        uint32_t value = 0;
        float weight = 0.0f;
        std::string modelPath;
        // 2026-12-15 probe (ALCH 253 records): DATA = 4 B float weight;
        // ENIT = 8 B: Value s32 @0, Flags u8 @4, @5..@7 uninitialized padding;
        // ICON 246, SCRI 3 (4 B FormID), SCIT 16 B 9 (one per record).
        std::string iconPath;
        uint32_t scriptFormID = 0;
        uint8_t enitFlags = 0;
        // Magic effects (same structure as INGR but with ENIT subrecord header)
        std::vector<uint32_t> effectFormIDs;
        std::vector<float> effectMagnitudes;
        std::vector<uint32_t> effectAreas;
        std::vector<uint32_t> effectDurations;
        std::vector<uint32_t> effectActorValues;
        // Oblivion stores EFID as the 4-character MGEF editorID code, not a formID.
        std::vector<std::string> effectCodes;
        // SCIT (script effect), same layout as SPEL (4/12/16 B).
        bool hasScriptEffect = false;
        uint32_t scriptEffectFormID = 0;
        uint32_t scriptEffectSchool = 0;
        std::string scriptEffectCode;
        uint8_t scriptEffectHostile = 0;
};

/// Miscellaneous item (MISC) record
struct MiscItemData {
        uint32_t formID = 0;
        std::string editorID;
        std::string fullName;
        uint32_t value = 0;
        float weight = 0.0f;
        std::string modelPath;
        // 2026-12-15 probe (MISC 407 records): DATA = 8 B (value u32 @0,
        // weight f32 @4 in all 407; no wbMISCActorValueDecider union case seen),
        // ICON 400 (zstring), SCRI 96 (4 B FormID).
        std::string iconPath;
        uint32_t scriptFormID = 0;
};

/// Road/PathGrid (ROAD) record
struct RoadData {
        uint32_t formID = 0;                  // Cell formID this road belongs to
        uint32_t cellFormID = 0;
        std::vector<glm::vec3> nodes;         // PGRP 16 B stride (xyz + conn u8)
        // 2026-12-16 probe (ROAD 2 records): PGRR is an array of 12 B vec3
        // connection points (count == sum of PGRP connection bytes: 4478 and
        // 746), NOT PGRD's 4 B u16 index pairs. Old code read 4 B pairs.
        std::vector<glm::vec3> connectionPoints;
};

/// Game setting (GMST) record.
/// The value type is encoded in the first character of the editor ID:
/// 's' = string, 'f' = float, 'i' = integer, 'b' = boolean.
struct GameSettingData {
    uint32_t formID = 0;
    std::string editorID;
    char valueType = 's';
    std::string stringValue;
    float numericValue = 0.0f;
};

/// Global variable (GLOB) record. FNAM holds the type character
/// ('s' = short, 'l' = long, 'f' = float) and FLTV the value.
struct GlobalVariableData {
    uint32_t formID = 0;
    std::string editorID;
    char valueType = 'f';
    float value = 0.0f;
};

/// Door (DOOR) record. Teleport destinations live on the referencing REFR's
/// XTEL subrecord, so only the shared properties are stored here.
struct DoorData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    uint32_t scriptFormID = 0;
    uint32_t openSoundFormID = 0;   // SNAM
    uint32_t closeSoundFormID = 0;  // ANAM
    // 2026-12-15 probe (DOOR 501 records): DOOR has no DATA subrecord.
    // BNAM (loop sound SOUN FormID, 20 records) and TNAM (random teleport
    // destination CELL/WRLD FormIDs, 98 total; every target exists) were
    // missing. FNAM is a 1-byte flag field (501/501).
    uint32_t loopSoundFormID = 0;              // BNAM
    std::vector<uint32_t> teleportDestinations; // TNAM (in subrecord order)
    uint8_t flags = 0;              // FNAM
};

/// Path grid (PGRD) record — terrain navigation graph plus road nodes.
/// Nearly all PGRD records are compressed (8,224 / 8,228 in Oblivion3.esm);
/// the reader inflates those flagged `REC_FLAG_COMPRESSED` before decode.
struct PathGridData {
    uint32_t formID = 0;
    uint32_t cellFormID = 0;
    int8_t gridX = 0;
    int8_t gridY = 0;
    std::vector<glm::vec3> points;                          // PGRP (16 bytes each: xyz + uint32 unused)
    std::vector<uint8_t> pointFlags;                        // PGAG (1 bit per point, ceil(N/8) bytes)
    std::vector<std::pair<uint16_t, uint16_t>> edges;       // PGRR (4 bytes each)
    std::vector<uint8_t> roadData;                          // PGRL (raw)

    bool hasPointFlag(size_t index) const {
        const size_t byte = index / 8;
        if (byte >= pointFlags.size()) return false;
        return (pointFlags[byte] & (1u << (index % 8))) != 0;
    }
};

/// Idle animation (IDLE) record.
struct IdleAnimationData {
    uint32_t formID = 0;
    std::string editorID;
    std::string modelPath;
    uint8_t animationGroup = 0;   // ANAM
    // 2026-12-16 probe (IDLE 650 records): DATA 8 B = Parent u32@0,
    // Previous u32@4 (xEdit). The old decoder stored offset 4 as parent.
    uint32_t parentFormID = 0;    // DATA offset 0
    uint32_t previousFormID = 0;  // DATA offset 4
    uint32_t conditionCount = 0;  // CTDA count (1627 total; CTDT 3 records)
};

/// Key (KEYM) record.
struct KeyData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    uint32_t value = 0;
    float weight = 0.0f;
    // 2026-12-15 probe (KEYM 464 records): DATA 8 B (464/464) = Value @0,
    // Weight f32 @4 (all values 0, weights 0..1.0); ICON 463; SCRI 11 (4 B).
    uint32_t scriptFormID = 0;  // SCRI
};

/// Ammunition (AMMO) record.
struct AmmoData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    uint32_t enchantmentFormID = 0;  // ENAM
    // 2026-12-15 probe (AMMO 128 records): DATA 18 B (128/128) =
    // Speed f32 @0, Ignores resistance u8 @4 (+3 zero pad; never nonzero),
    // Value u32 @8, Weight f32 @12, Damage u16 @16. ENAM 65 / ANAM 65 (u16).
    uint16_t enchantmentPoints = 0;  // ANAM
    float speed = 0.0f;              // DATA offset 0
    uint32_t flags = 0;              // DATA offset 4 (u8, flags)
    uint32_t value = 0;              // DATA offset 8
    float weight = 0.0f;             // DATA offset 12
    uint16_t damage = 0;             // DATA offset 16
};

/// Sigil stone (SGST) record — an enchanted stone carrying magic effects.
struct SigilStoneData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    uint32_t scriptFormID = 0;
    // 2026-12-15 probe (SGST 150 records): DATA 9 B (150/150) =
    // Uses u8 @0, Value u32 @1 (unaligned), Weight f32 @5.
    // All 150 have Uses 15..80, Value 0, Weight 1.0. EFID/EFIT 300 pairs;
    // SCIT/SCRI do not occur in the corpus.
    uint8_t uses = 0;        // DATA offset 0
    uint32_t value = 0;      // DATA offset 1
    float weight = 0.0f;     // DATA offset 5
    std::vector<uint32_t> effectFormIDs;    // Resolved from EFID codes
    std::vector<std::string> effectCodes;
    std::vector<float> effectMagnitudes;
    std::vector<float> effectAreas;
    std::vector<float> effectDurations;
    std::vector<int32_t> effectActorValues;
};

/// Soul gem (SLGM) record.
struct SoulGemData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    std::string iconPath;
    uint32_t scriptFormID = 0;
    uint32_t value = 0;        // DATA offset 0
    float weight = 0.0f;       // DATA offset 4
    uint8_t currentSoul = 0;   // SOUL: 0 = none .. 5 = grand
    uint8_t soulCapacity = 0;  // SLCP: maximum soul level the gem can hold
};

/// Furniture (FURN) record.
struct FurnitureData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fullName;
    std::string modelPath;
    uint32_t rawMnam = 0;
    uint8_t furnitureType = 0;  // MNAM offset 0
};

/// Landscape texture (LTEX) record.
struct LandscapeTextureData {
    uint32_t formID = 0;
    std::string editorID;
    std::string iconPath;
    // 2026-12-16 probe (LTEX 229 records): HNAM 3 B = Material Type u8,
    // Friction u8, Restitution u8; SNAM 1 B = Texture Specular Exponent;
    // GNAM 4 B (166 records) = Grass FormID (GRAS array).
    // Old code kept HNAM raw and read materialType from SNAM (swapped).
    uint8_t hnam[3] = {0, 0, 0};
    uint8_t materialType = 0;       // HNAM byte 0
    uint8_t friction = 0;           // HNAM byte 1
    uint8_t restitution = 0;        // HNAM byte 2
    uint8_t specularExponent = 0;   // SNAM
    std::vector<uint32_t> grassFormIDs;  // GNAM
};

/// Grass (GRAS) record.
struct GrassData {
    uint32_t formID = 0;
    std::string editorID;
    std::string modelPath;
    // 2026-12-16 probe (GRAS 108 records, DATA 32 B all):
    // density@0, minSlope@1, maxSlope@2, unitFromWaterAmount u16@4,
    // unitFromWaterType u32@8, position/height/color range f32@12/16/20,
    // wavePeriod f32@24, flags u8@28 (+ 3 unused bytes, often 0xCD garbage).
    uint8_t density = 0;             // DATA offset 0
    uint8_t minSlope = 0;            // DATA offset 1
    uint8_t maxSlope = 0;            // DATA offset 2
    uint16_t unitFromWaterAmount = 0; // DATA offset 4
    uint32_t unitFromWaterType = 0;  // DATA offset 8
    float positionRange = 0.0f;      // DATA offset 12
    float heightRange = 0.0f;        // DATA offset 16
    float colorRange = 0.0f;         // DATA offset 20
    float wavePeriod = 0.0f;         // DATA offset 24
    uint32_t flags = 0;              // DATA byte 28 (u8)
};

/// Water (WATR) record.
struct WaterData {
    uint32_t formID = 0;
    std::string editorID;
    std::string texturePath;   // TNAM
    uint8_t opacity = 0;       // ANAM
    uint8_t flags = 0;         // FNAM
    std::string materialID;    // MNAM zstring (e.g. "lava"); old read byte 0
    uint32_t soundFormID = 0;  // SNAM
    std::vector<float> shaderFloats;  // DATA (102 bytes) interpreted as floats
    std::vector<uint8_t> shaderData;  // DATA raw
    // 2026-12-16 probe (WATR 23 records): GNAM 12 B = 3 related-water FormIDs
    // (Daytime, Nighttime, Underwater), not 3 floats. DATA bytes 100..101 =
    // Damage u16 when the DATA is 102 B.
    uint32_t relatedWaterFormIDs[3] = {0, 0, 0};  // GNAM
    uint16_t dataDamage = 0;   // DATA offset 100 u16
    // DATA colour block: three RGBA (u8) entries at byte offsets 44/48/52.
    // These are NOT floats; reading them as floats yields garbage. Normalised
    // to 0..1 here so the renderer can use them directly.
    float shallowColor[3] = {0.0f, 0.0f, 0.0f};     // DATA byte 44
    float deepColor[3] = {0.0f, 0.0f, 0.0f};        // DATA byte 48
    float reflectionColor[3] = {0.0f, 0.0f, 0.0f};  // DATA byte 52
    // False when the DATA subrecord is shorter than 55 bytes, i.e. the record
    // carries no colour block at all (Blood, CamoranLava, CamoranLava02 in
    // Oblivion3.esm). Such records get the DefaultWater colours in
    // resolveWaterColorFallbacks() instead of rendering as black.
    bool hasColorBlock = false;
};

/// One NAM0 colour field across the four time slots (Sunrise, Day, Sunset,
/// Night). Oblivion stores NAM0 field-major: 10 fields x 4 slots x 3 used
/// bytes; byte 3 of each slot is reserved and always zero.
struct WeatherNam0Field {
    // Packed as 0x00BBGGRR (byte 0 = R, byte 1 = G, byte 2 = B, byte 3
    // reserved); slot 0 = Sunrise, 1 = Day, 2 = Sunset, 3 = Night.
    uint32_t slot[4] = {0, 0, 0, 0};
};

// NAM0 field order. Field 2 (fog) is unused in vanilla Oblivion despite being
// laid out, and field 9 (clouds-upper) is what owns the cloud layer colour.
enum WeatherNam0FieldIndex : int {
    NAM0_FIELD_SKY_UPPER = 0,
    NAM0_FIELD_FOG = 1,
    NAM0_FIELD_CLOUDS_LOWER = 2,
    NAM0_FIELD_AMBIENT = 3,
    NAM0_FIELD_SUNLIGHT = 4,
    NAM0_FIELD_SUN = 5,
    NAM0_FIELD_STARS = 6,
    NAM0_FIELD_SKY_LOWER = 7,
    NAM0_FIELD_HORIZON = 8,
    NAM0_FIELD_CLOUDS_UPPER = 9,
    NAM0_FIELD_COUNT = 10
};

/// Weather sound entry from a WTHR SNAM subrecord (8 bytes).
struct WeatherSound {
    uint32_t formID = 0;
    uint32_t type = 0;
};

/// Weather (WTHR) record.
struct WeatherData {
    uint32_t formID = 0;
    std::string editorID;
    // v1023 WTHR loader 0x4EDF20: DNAM = TESTexture +0x18 (upper cloud layer),
    // CNAM = TESTexture +0x24 (lower cloud layer).
    std::string cloudTextureUpper;  // DNAM = upper cloud layer
    std::string cloudTextureLower;  // CNAM = lower cloud layer
    // MODL = TESModel +0x30 (precipitation NIF, e.g. Sky\RainHeavy.NIF) and
    // MODB = TESModel +0xC float bound radius (0x46DB98). All 7 corpus MODB
    // values are 0.0.
    std::string precipitationModelPath;   // MODL
    float precipitationBoundRadius = 0.0f; // MODB
    // NAM0: 10 colour fields, each across the Sunrise/Day/Sunset/Night slots
    WeatherNam0Field nam0[NAM0_FIELD_COUNT];
    float fogDayNear = 0.0f;        // FNAM offset 0
    float fogDayFar = 0.0f;         // FNAM offset 4
    float fogNightNear = 0.0f;      // FNAM offset 8
    float fogNightFar = 0.0f;       // FNAM offset 12
    std::vector<float> hnamFloats;  // HNAM (14 floats)
    // 2026-12-16 probe (WTHR 37 records, DATA 15 B all): xEdit layout is
    // 11 u8 fields @0..10, flags u8@11, lightning color 3 B @12..14.
    std::vector<uint8_t> rawData;   // DATA (15 bytes)
    uint8_t windSpeed = 0;          // DATA offset 0
    uint8_t cloudSpeedLower = 0;    // DATA offset 1
    uint8_t cloudSpeedUpper = 0;    // DATA offset 2
    uint8_t transDelta = 0;         // DATA offset 3
    uint8_t sunGlare = 0;           // DATA offset 4
    uint8_t sunDamage = 0;          // DATA offset 5
    uint8_t precipBeginFadeIn = 0;  // DATA offset 6
    uint8_t precipEndFadeOut = 0;   // DATA offset 7
    uint8_t thunderBeginFadeIn = 0; // DATA offset 8
    uint8_t thunderEndFadeOut = 0;  // DATA offset 9
    uint8_t thunderFrequency = 0;   // DATA offset 10
    uint8_t flags = 0;              // DATA offset 11 (bit0..3 weather type)
    uint8_t lightningColor[3] = {0, 0, 0};  // DATA offset 12..14
    std::vector<WeatherSound> sounds;   // SNAM
};

/// Combat style (CSTY) record — 124 bytes of AI combat tuning.
struct CombatStyleData {
    uint32_t formID = 0;
    std::string editorID;
    // 2026-12-16 probe (CSTY 126 records): CSTD is 84..124 B (97x124, 14x120,
    // 7x92, 6x112, 1x104, 1x84); CSAD 84 B on 68 records. CSTD starts with
    // Dodge % Chance u8@0, Left/Right % Chance u8@1 (old weaponFlags read
    // these two bytes as u16). Raw payloads are retained.
    uint8_t dodgeChance = 0;      // CSTD offset 0
    uint8_t lrChance = 0;         // CSTD offset 1
    uint8_t styleFlags = 0;       // CSTD offset 80 when size >= 81
    uint32_t doNotAcquire = 0;    // CSTD offset 120 when size >= 124
    std::vector<uint8_t> data;      // CSTD raw
    std::vector<uint8_t> advancedData;  // CSAD raw (84 bytes)
    float rawFloat(size_t index) const {
        const size_t off = 4 + index * 4;
        if (off + 4 > data.size()) return 0.0f;
        float v;
        std::memcpy(&v, data.data() + off, 4);
        return v;
    }
};

/// Loading screen (LSCR) record.
struct LoadScreenData {
    uint32_t formID = 0;
    std::string editorID;
    std::string iconPath;
    std::string description;
    // 2026-12-16 probe (LSCR 337 records): LNAM is 12 B and can repeat
    // (191 records have none, up to 14 per record; 457 total). Layout per
    // UESP: if cellFormID != 0 the first u32 is a CELL FormID; otherwise
    // worldspaceFormID @4 is a WRLD FormID and gridX/gridY are two s16 at
    // +8/+10.
    struct Location {
        uint32_t cellFormID = 0;
        uint32_t worldspaceFormID = 0;
        int16_t gridX = 0;
        int16_t gridY = 0;
    };
    std::vector<Location> locations;
};

/// Effect shader (EFSH) record.
struct EffectShaderData {
    uint32_t formID = 0;
    std::string editorID;
    std::string fillTexture;      // ICON
    std::string particleTexture;  // ICO2
    // 2026-12-16 probe (EFSH 102 records): DATA is 224 B (100) or 96 B (2).
    // Raw payload retained; flags byte @0 is exposed (xEdit bit flags).
    uint8_t flags = 0;
    std::vector<uint8_t> data;
};

/// Animated object (ANIO) record.
struct AnimationObjectData {
    uint32_t formID = 0;
    std::string editorID;
    std::string modelPath;
    uint32_t animationGroupFormID = 0;  // DATA
};

/// Subspace (SBSP) record — a box used to partition water/animation regions.
struct SubspaceData {
    uint32_t formID = 0;
    std::string editorID;
    float x = 0.0f;  // DNAM offset 0
    float y = 0.0f;  // DNAM offset 4
    float z = 0.0f;  // DNAM offset 8
};

// ============================================================================
// ESMFile - parses a single .esm/.esp file
// ============================================================================

class ESMFile {
public:
        ESMFile() = default;
        ~ESMFile() = default;

        // Open and parse an ESM/ESP file
        bool open(const std::string& filePath);
        bool parseFromMemory(const std::string& name, const uint8_t* data, size_t dataSize);

        // Get parsed data
        const std::vector<CellData>& getCells() const { return m_cells; }
        const std::vector<NPCData>& getNPCs() const { return m_npcs; }
        const std::vector<CreatureData>& getCreatures() const { return m_creatures; }
        const std::vector<WeaponData>& getWeapons() const { return m_weapons; }
        const std::vector<QuestData>& getQuests() const { return m_quests; }
        const std::vector<DialogData>& getDialogs() const { return m_dialogs; }
        const std::vector<ReferenceData>& getReferences() const { return m_references; }
        size_t getNpcReferenceCount() const { return m_npcReferenceCount; }
        size_t getCreatureReferenceCount() const { return m_creatureReferenceCount; }
        const std::vector<TerrainData>& getTerrains() const { return m_terrains; }
        const std::vector<WorldData>& getWorlds() const { return m_worlds; }
        const std::vector<SpellData>& getSpells() const { return m_spells; }
        const std::vector<EnchantmentData>& getEnchantments() const { return m_enchantments; }
        const std::vector<MagicEffectData>& getMagicEffects() const { return m_magicEffects; }
        const std::vector<SkillData>& getSkills() const { return m_skills; }
        const std::vector<BirthsignData>& getBirthsigns() const { return m_birthsigns; }
        const std::vector<ContainerData>& getContainers() const { return m_containers; }
        const std::vector<LightData>& getLights() const { return m_lights; }
        const std::vector<StaticData>& getStatics() const { return m_statics; }
        const std::vector<SoundData>& getSounds() const { return m_sounds; }
        const std::vector<TreeData>& getTrees() const { return m_trees; }
        const std::vector<FloraData>& getFloras() const { return m_floras; }
        const std::vector<ActivatorData>& getActivators() const { return m_activators; }
        const std::vector<ApparatusData>& getApparatuses() const { return m_apparatuses; }
        const std::vector<EyesData>& getEyes() const { return m_eyes; }
        const std::vector<HairData>& getHairs() const { return m_hairs; }
        const std::vector<ClimateData>& getClimates() const { return m_climates; }
        const std::vector<RegionData>& getRegions() const { return m_regions; }
    const std::vector<LeveledListData>& getLeveledLists() const { return m_leveledLists; }
    const std::vector<NavMeshData>& getNavMeshes() const { return m_navMeshes; }
    const std::vector<BookData>& getBooks() const { return m_books; }
    const std::vector<FactionData>& getFactions() const { return m_factions; }
    const std::vector<RaceData>& getRaces() const { return m_races; }
    const std::vector<ClassData>& getClasses() const { return m_classes; }
    const std::vector<ClothingData>& getClothing() const { return m_clothing; }
    const std::vector<IngredientData>& getIngredients() const { return m_ingredients; }
    const std::vector<AlchemyData>& getAlchemy() const { return m_alchemy; }
    const std::vector<MiscItemData>& getMiscItems() const { return m_miscItems; }
    const std::vector<RoadData>& getRoads() const { return m_roads; }
    const std::vector<ArmorData>& getArmors() const { return m_armors; }
    const std::vector<script::ScriptData>& getScripts() const { return m_scripts; }
    const std::vector<GameSettingData>& getGameSettings() const { return m_gameSettings; }
    const std::vector<GlobalVariableData>& getGlobalVariables() const { return m_globalVariables; }
    const std::vector<DoorData>& getDoors() const { return m_doors; }
    const std::vector<AIPackageData>& getPackages() const { return m_packages; }
    const std::vector<PathGridData>& getPathGrids() const { return m_pathGrids; }
    const std::vector<IdleAnimationData>& getIdleAnimations() const { return m_idleAnimations; }
    const std::vector<KeyData>& getKeys() const { return m_keys; }
    const std::vector<AmmoData>& getAmmo() const { return m_ammo; }
    const std::vector<SigilStoneData>& getSigilStones() const { return m_sigilStones; }
    const std::vector<SoulGemData>& getSoulGems() const { return m_soulGems; }
    const std::vector<FurnitureData>& getFurniture() const { return m_furniture; }
    const std::vector<LandscapeTextureData>& getLandscapeTextures() const { return m_landscapeTextures; }
    const std::vector<GrassData>& getGrass() const { return m_grass; }
    const std::vector<WaterData>& getWaters() const { return m_waters; }
    const std::vector<WeatherData>& getWeathers() const { return m_weathers; }
    const std::vector<CombatStyleData>& getCombatStyles() const { return m_combatStyles; }
    const std::vector<LoadScreenData>& getLoadScreens() const { return m_loadScreens; }
    const std::vector<EffectShaderData>& getEffectShaders() const { return m_effectShaders; }
    const std::vector<AnimationObjectData>& getAnimationObjects() const { return m_animationObjects; }
    const std::vector<SubspaceData>& getSubspaces() const { return m_subspaces; }

    // Water/XCLW census over exterior cells, for diagnosing how many cells
    // actually get a drawable water surface. (i) XCLW present + non-negative,
    // (ii) negative sentinel (no water), (iii) no XCLW subrecord.
    uint32_t getExteriorCellsWithWater() const { return m_exteriorCellsWithWater; }
    uint32_t getExteriorCellsNoWaterSentinel() const { return m_exteriorCellsNoWaterSentinel; }
    uint32_t getExteriorCellsNoXclw() const { return m_exteriorCellsNoXclw; }

        // Get file metadata
        const std::string& getFileName() const { return m_fileName; }
        bool isMaster() const { return m_isMaster; }

                // Masters list from TES4 header MAST subrecords
                const std::vector<std::string>& getMasters() const { return m_masters; }
                void setMasters(const std::vector<std::string>& masters) { m_masters = masters; }
                void addMaster(const std::string& master) { m_masters.push_back(master); }

        // Data integrity verification
        struct VerificationResult {
            bool valid = true;
            int recordCount = 0;
            int npcCount = 0;
            int cellCount = 0;
            int weaponCount = 0;
            int questCount = 0;
            int referenceCount = 0;
            std::vector<std::string> errors;
            std::vector<std::string> warnings;
        };
        VerificationResult verify() const;

        // Resolve Oblivion's 4-character MGEF editorID codes stored in EFID
        // subrecords into real MGEF formIDs, and derive each spell's magic
        // school from its first magic effect. Must run after all records are
        // decoded because EFID carries no formID information.
        // The optional maps supply editorID/formID lookups owned by other files
        // so that plugin records can link against their master files.
        void resolveMagicReferences(
            const std::unordered_map<std::string, uint32_t>* externalFormIDs = nullptr,
            const std::unordered_map<uint32_t, uint32_t>* externalSchools = nullptr);

        // Expand the PKID package FormIDs captured on NPC_/CREA records into
        // full AIPackageData by looking each FormID up in m_packages. Must run
        // after all records are decoded because PACK records generally appear
        // after the actors that reference them. Returns the number of package
        // entries that were resolved; unresolved entries are left as FormID-only
        // placeholders so that plugins can still link them against a master.
        // The optional map supplies formID lookups owned by other files.
        size_t resolveAIPackageReferences(
            const std::unordered_map<uint32_t, const AIPackageData*>* external = nullptr);

        // Turn the CLAS formID captured on each NPC_ CNAM subrecord into the
        // class display name. Must run after all records are decoded because
        // CLAS records generally appear after the actors that reference them.
        // Returns the number of actors whose class was named; actors pointing
        // at a class that is not present are left with an empty className so
        // callers can fall back to the editorID. The optional map supplies
        // formID->name lookups owned by other files.
        size_t resolveClassReferences(
            const std::unordered_map<uint32_t, std::string>* external = nullptr);

        // #291 (v943): resolve XESP enable-parent chains over all references.
        // Effective disabled state = parent record flag bit 11 (0x800) XOR
        // (XESP flags byte bit0 oppositeState). Runs automatically at the end
        // of parseFromMemory();
        void resolveReferenceEnableStates();

        // #210: post-load pass. Fills maleHairCount / femaleHairCount /
        // eyeCount on every RACE from its HNAM / ENAM lists, keeping only the
        // forms that pass the HAIR / EYES flag tests (HAIR: bit1 && !bit2 for
        // male, bit1 && !bit4 for female; EYES: bit1). The lookups are the
        // manager's findHair / findEyes so cross-plugin references resolve;
        // ESMFile itself does not know ESMManager. Must run after all records
        // are decoded and the manager's hair/eye indices are built.
        void resolveRaceAppearanceCounts(
            const std::function<const HairData*(uint32_t)>& findHair,
            const std::function<const EyesData*(uint32_t)>& findEyes);

                // Translate this file's FormIDs from its own MAST-relative index
                // space into the manager's load-order space (see
                // assets/formid_index.h). The map comes from
                // ESMManager::buildFormIDIndexMapFor(); an identity map, as used
                // for Oblivion.esm, leaves every FormID untouched.
                // Must be called after all records are decoded and before the file is
                // added to the ESMManager's file list.
                void remapFormIDs(const std::vector<uint32_t>& indexMap);

private:
    std::string m_fileName;
    std::string m_filePath;  // Full path for lazy loading
    bool m_isMaster = false;

        // Masters list parsed from TES4 header MAST subrecords
        std::vector<std::string> m_masters;

    // Index of all records (offset-based, for lazy loading)
    std::vector<RecordIndex> m_recordIndex;
    // FormID -> index into m_recordIndex
    std::unordered_map<uint32_t, size_t> m_formIDIndex;

    // Water/XCLW census across exterior cells (decodeCell tallies these).
    uint32_t m_exteriorCellsWithWater = 0;   // (i) XCLW present and non-negative
    uint32_t m_exteriorCellsNoWaterSentinel = 0;  // (ii) XCLW present with negative sentinel
    uint32_t m_exteriorCellsNoXclw = 0;      // (iii) XCLW subrecord absent

    // Minimal cached data (only what's needed for lookups)
    std::vector<CellData> m_cells;
    std::vector<NPCData> m_npcs;
    std::vector<CreatureData> m_creatures;
    std::vector<WeaponData> m_weapons;
    std::vector<QuestData> m_quests;
    std::vector<DialogData> m_dialogs;
    std::vector<ReferenceData> m_references;
    size_t m_npcReferenceCount = 0;       // ACHR records seen
    size_t m_creatureReferenceCount = 0;  // ACRE records seen
    std::vector<TerrainData> m_terrains;
    std::vector<WorldData> m_worlds;
    std::vector<SpellData> m_spells;
    std::vector<EnchantmentData> m_enchantments;
    std::vector<MagicEffectData> m_magicEffects;
    std::vector<SkillData> m_skills;
    std::vector<BirthsignData> m_birthsigns;
    std::vector<ContainerData> m_containers;
    std::vector<LightData> m_lights;
    std::vector<StaticData> m_statics;
    std::vector<SoundData> m_sounds;
    std::vector<TreeData> m_trees;
    std::vector<FloraData> m_floras;
    std::vector<ActivatorData> m_activators;
    std::vector<ApparatusData> m_apparatuses;
    std::vector<EyesData> m_eyes;
    std::vector<HairData> m_hairs;
    std::vector<ClimateData> m_climates;
    std::vector<RegionData> m_regions;
    std::vector<LeveledListData> m_leveledLists;
    std::vector<NavMeshData> m_navMeshes;
    std::vector<ArmorData> m_armors;
    std::vector<BookData> m_books;
    std::vector<FactionData> m_factions;
    std::vector<RaceData> m_races;
    std::vector<ClassData> m_classes;
    std::vector<ClothingData> m_clothing;
    std::vector<IngredientData> m_ingredients;
    std::vector<AlchemyData> m_alchemy;
    std::vector<MiscItemData> m_miscItems;
    std::vector<RoadData> m_roads;
    std::vector<script::ScriptData> m_scripts;
    std::vector<GameSettingData> m_gameSettings;
    std::vector<GlobalVariableData> m_globalVariables;
    std::vector<DoorData> m_doors;
    std::vector<AIPackageData> m_packages;
    std::vector<PathGridData> m_pathGrids;
    std::vector<IdleAnimationData> m_idleAnimations;
    std::vector<KeyData> m_keys;
    std::vector<AmmoData> m_ammo;
    std::vector<SigilStoneData> m_sigilStones;
    std::vector<SoulGemData> m_soulGems;
    std::vector<FurnitureData> m_furniture;
    std::vector<LandscapeTextureData> m_landscapeTextures;
    std::vector<GrassData> m_grass;
    std::vector<WaterData> m_waters;
    std::vector<WeatherData> m_weathers;
    std::vector<CombatStyleData> m_combatStyles;
    std::vector<LoadScreenData> m_loadScreens;
    std::vector<EffectShaderData> m_effectShaders;
    std::vector<AnimationObjectData> m_animationObjects;
    std::vector<SubspaceData> m_subspaces;

    // DIAL/INFO tracking — last DIAL formID for child INFO association
    uint32_t m_lastDialFormID = 0;
    // Cell FormID of the enclosing cell-children GRUP (memory parsing path)
    uint32_t m_currentCellFormID = 0;
    // Worldspace FormID taken from the enclosing WorldChildren GRUP (type 1).
    uint32_t m_currentWorldspaceFormID = 0;
        // Total GRUP headers traversed (memory parsing path), for a single summary log.
        uint32_t m_grupCount = 0;

    // Parsing helpers
        bool readRecordHeader(std::ifstream& file, ESMRecord& rec);
        bool readSubRecord(std::ifstream& file, SubRecord& sub);
        bool readGroup(std::ifstream& file, GroupType groupType, uint32_t groupSize);
    
        // Memory-based parsing helpers
        bool readRecordHeaderMem(const uint8_t*& pos, const uint8_t* end, ESMRecord& rec);
        bool readSubRecordMem(const uint8_t*& pos, const uint8_t* end, SubRecord& sub);
        bool readGroupMem(const uint8_t*& pos, const uint8_t* end, GroupType groupType, uint32_t groupSize);

        // Record decoders
        void decodeRecord(const ESMRecord& rec);
        void decodeCell(const ESMRecord& rec);
        void decodeNPC(const ESMRecord& rec);
        void decodeCreature(const ESMRecord& rec);
        void decodeWeapon(const ESMRecord& rec);
        void decodeQuest(const ESMRecord& rec);
        void decodeDialog(const ESMRecord& rec);
        void decodeInfo(const ESMRecord& rec);
        void decodeReference(const ESMRecord& rec);
        void decodeActorReference(const ESMRecord& rec, uint8_t refType);
        void decodeTerrain(const ESMRecord& rec);
        void decodeWorld(const ESMRecord& rec);
                void decodeSpell(const ESMRecord& rec);
                void decodeEnchantment(const ESMRecord& rec);
                void decodeMagicEffect(const ESMRecord& rec);
                void decodeSkill(const ESMRecord& rec);
                void decodeBirthsign(const ESMRecord& rec);
                void decodeContainer(const ESMRecord& rec);
                void decodeLight(const ESMRecord& rec);
                void decodeStatic(const ESMRecord& rec);
                void decodeSound(const ESMRecord& rec);
                void decodeTree(const ESMRecord& rec);
                void decodeFlora(const ESMRecord& rec);
                void decodeActivator(const ESMRecord& rec);
                void decodeApparatus(const ESMRecord& rec);
                void decodeEyes(const ESMRecord& rec);
                void decodeHair(const ESMRecord& rec);
                void decodeClimate(const ESMRecord& rec);
                void decodeRegion(const ESMRecord& rec);
                void decodeLeveledList(const ESMRecord& rec);
                void decodeNavMesh(const ESMRecord& rec);
                void decodeArmor(const ESMRecord& rec);
                void decodeBook(const ESMRecord& rec);
                void decodeFaction(const ESMRecord& rec);
                void decodeRace(const ESMRecord& rec);
                void decodeClass(const ESMRecord& rec);
                void decodeClothing(const ESMRecord& rec);
                void decodeIngredient(const ESMRecord& rec);
                void decodeAlchemy(const ESMRecord& rec);
                void decodeMiscItem(const ESMRecord& rec);
                void decodeRoad(const ESMRecord& rec);
                void decodeScript(const ESMRecord& rec);
                void decodeGameSetting(const ESMRecord& rec);
                void decodeGlobalVariable(const ESMRecord& rec);
                void decodeDoor(const ESMRecord& rec);
                void decodePackage(const ESMRecord& rec);
                void decodePathGrid(const ESMRecord& rec);
                void decodeIdleAnimation(const ESMRecord& rec);
                void decodeKey(const ESMRecord& rec);
                void decodeAmmo(const ESMRecord& rec);
                void decodeSigilStone(const ESMRecord& rec);
                void decodeSoulGem(const ESMRecord& rec);
                void decodeFurniture(const ESMRecord& rec);
                void decodeLandscapeTexture(const ESMRecord& rec);
                void decodeGrass(const ESMRecord& rec);
                void decodeWater(const ESMRecord& rec);
                void resolveWaterColorFallbacks();
                void decodeWeather(const ESMRecord& rec);
                void decodeCombatStyle(const ESMRecord& rec);
                void decodeLoadScreen(const ESMRecord& rec);
                void decodeEffectShader(const ESMRecord& rec);
                void decodeAnimationObject(const ESMRecord& rec);
                void decodeSubspace(const ESMRecord& rec);
        };

// ============================================================================
// ESMManager - aggregates multiple ESM files
// ============================================================================

class ESMManager {
public:
    ESMManager() = default;
    ~ESMManager() { cleanup(); }

    // Load order: masters first, then the addon file
    bool loadPlugin(const std::string& esmPath);
        bool loadPluginFromMemory(const std::string& name, const uint8_t* data, size_t dataSize);

        // Set the data path for resolving plugin filenames to full paths.
        void setDataPath(const std::string& path) { m_dataPath = path; }
        const std::string& getDataPath() const { return m_dataPath; }

        // Load a plugin and all its masters (from TES4 header MAST list) first.
        // Returns the number of master files that were loaded (0 if none needed).
        // Masters are loaded recursively so that a plugin's entire dependency
        // chain is satisfied before the plugin itself is parsed.
        int loadPluginWithMasters(const std::string& esmPath);

        // Load plugins from a plugins.txt-style list in load order.
        // Each line is a plugin filename; lines starting with '#' or '*' are
        // treated as comments (the '*' prefix used by some launchers is ignored).
        // Empty lines are skipped. Returns the number of plugins loaded.
        int loadPluginsFromList(const std::vector<std::string>& pluginNames);

        // Get the list of loaded plugin filenames in load order.
        // Only plugins that went through loadPluginWithMasters() are recorded, so
        // Oblivion.esm is deliberately absent: it is the base file the caller
        // loads first (via loadPlugin()) and every master chain skips it. Callers
        // that need the full picture (the launcher's Data Files screen) add the
        // base file from the data directory scan themselves.
        const std::vector<std::string>& getPluginLoadOrder() const { return m_pluginLoadOrder; }

                // Get the FormID base (high byte) for a plugin by its file index.
                // In Oblivion, FormID bits 24-31 encode the 0-based load order index.
                // Plugin 0 (Oblivion.esm) has base 0x00, plugin 1 has base 0x01, etc.
                uint32_t getPluginFormIDBase(size_t fileIndex) const {
                    return static_cast<uint32_t>(fileIndex) << 24;
                }

                // Extract the plugin index (bits 24-31) from a FormID.
                uint32_t getPluginIndexFromFormID(uint32_t formID) const {
                    return (formID >> 24) & 0xFF;
                }

        void cleanup();

        // Query helpers
        size_t getRecordCount() const {
            size_t count = 0;
            for (const auto& file : m_files)
                count += file->getNPCs().size() + file->getCells().size() +
                         file->getWeapons().size() + file->getQuests().size() +
                         file->getDialogs().size() + file->getReferences().size() +
                             file->getTerrains().size() + file->getWorlds().size() +
                                 file->getSpells().size() + file->getLeveledLists().size() +
                                     file->getNavMeshes().size() + file->getArmors().size() +
                                     file->getBooks().size() + file->getFactions().size() +
                                     file->getRaces().size() + file->getClasses().size() +
                                     file->getClothing().size() + file->getIngredients().size() +
                                     file->getAlchemy().size() + file->getMiscItems().size() +
                                     file->getRoads().size();
                        return count;
                    }
        size_t findRecordsByType(const std::string& type) const;

    // Look up data by FormID
    const NPCData* findNPC(uint32_t formID) const;
    const CreatureData* findCreature(uint32_t formID) const;
    const CellData* findCell(uint32_t formID) const;
    const WeaponData* findWeapon(uint32_t formID) const;
    const ArmorData* findArmor(uint32_t formID) const;
    const SpellData* findSpell(uint32_t formID) const;
    const EnchantmentData* findEnchantment(uint32_t formID) const;
    const MagicEffectData* findMagicEffect(uint32_t formID) const;
    /// Look up a MGEF by its 4-character editorID code (Oblivion EFID encoding).
    const MagicEffectData* findMagicEffectByEditorID(const std::string& editorID) const;
    const SkillData* findSkill(uint32_t formID) const;
    const BirthsignData* findBirthsign(uint32_t formID) const;
    const ContainerData* findContainer(uint32_t formID) const;
    const LightData* findLight(uint32_t formID) const;
    const StaticData* findStatic(uint32_t formID) const;
    const SoundData* findSound(uint32_t formID) const;
    const TreeData* findTree(uint32_t formID) const;
    const FloraData* findFlora(uint32_t formID) const;
    const ActivatorData* findActivator(uint32_t formID) const;
    const ApparatusData* findApparatus(uint32_t formID) const;
    const EyesData* findEyes(uint32_t formID) const;
    const HairData* findHair(uint32_t formID) const;
    const ClimateData* findClimate(uint32_t formID) const;
    const RegionData* findRegion(uint32_t formID) const;
    const QuestData* findQuest(uint32_t formID) const;
    // Linear lookup over loaded reference lists (last plugin wins). Used by
    // runtime systems that only keep a REFR FormID (e.g. container lock/owner).
    const ReferenceData* findReference(uint32_t formID) const;
    const DialogData* findDialog(uint32_t formID) const;
    const LeveledListData* findLeveledList(uint32_t formID) const;
    const NavMeshData* findNavMesh(uint32_t formID) const;
    const WorldData* findWorld(uint32_t formID) const;
    const RaceData* findRace(uint32_t formID) const;
    const ClassData* findClass(uint32_t formID) const;
    const BookData* findBook(uint32_t formID) const;
    const ClothingData* findClothing(uint32_t formID) const;
    const IngredientData* findIngredient(uint32_t formID) const;
    const AlchemyData* findAlchemy(uint32_t formID) const;
    const MiscItemData* findMiscItem(uint32_t formID) const;
    const FactionData* findFaction(uint32_t formID) const;
    const script::ScriptData* findScript(uint32_t formID) const;

    // Phase 64: finders for the remaining record types
    const GameSettingData* findGameSetting(const std::string& editorID) const;
    const GlobalVariableData* findGlobalVariable(const std::string& editorID) const;
    const DoorData* findDoor(uint32_t formID) const;
    const AIPackageData* findPackage(uint32_t formID) const;
    const PathGridData* findPathGridForCell(uint32_t cellFormID) const;
    const IdleAnimationData* findIdleAnimation(uint32_t formID) const;
    const KeyData* findKey(uint32_t formID) const;
    const AmmoData* findAmmo(uint32_t formID) const;
    const SigilStoneData* findSigilStone(uint32_t formID) const;
    const SoulGemData* findSoulGem(uint32_t formID) const;
    const FurnitureData* findFurniture(uint32_t formID) const;
    const LandscapeTextureData* findLandscapeTexture(uint32_t formID) const;
    const GrassData* findGrass(uint32_t formID) const;
    const WaterData* findWater(uint32_t formID) const;
    const WeatherData* findWeather(uint32_t formID) const;
    const CombatStyleData* findCombatStyle(uint32_t formID) const;
    const LoadScreenData* findLoadScreen(uint32_t formID) const;
    const EffectShaderData* findEffectShader(uint32_t formID) const;
    const AnimationObjectData* findAnimationObject(uint32_t formID) const;
    const SubspaceData* findSubspace(uint32_t formID) const;

    // Aggregate counts across all loaded files (for diagnostics/verification)
    struct DecodeStatistics {
        size_t gameSettings = 0;
        size_t globalVariables = 0;
        size_t doors = 0;
        size_t packages = 0;
        size_t pathGrids = 0;
        size_t idleAnimations = 0;
        size_t keys = 0;
        size_t ammo = 0;
        size_t sigilStones = 0;
        size_t soulGems = 0;
        size_t furniture = 0;
        size_t landscapeTextures = 0;
        size_t grass = 0;
        size_t waters = 0;
        size_t weathers = 0;
        size_t combatStyles = 0;
        size_t loadScreens = 0;
        size_t effectShaders = 0;
        size_t animationObjects = 0;
        size_t subspaces = 0;
    };
    DecodeStatistics getDecodeStatistics() const;

    // Resolve a leveled list: pick entries appropriate for the given player level
    // Returns a list of (referencedFormID, count) pairs
    std::vector<std::pair<uint32_t, uint16_t>> resolveLeveledList(uint32_t listFormID, uint32_t playerLevel) const;

    // Iteration
    const std::vector<NPCData>& getAllNPCs() const;
    const std::vector<CreatureData>& getAllCreatures() const;
    const std::vector<CellData>& getAllCells() const;
    const std::vector<WeaponData>& getAllWeapons() const;
    const std::vector<QuestData>& getAllQuests() const;
    const std::vector<DialogData>& getAllDialogs() const;
    const std::vector<ReferenceData>& getAllReferences() const;
    size_t getNpcReferenceCount() const;
    size_t getCreatureReferenceCount() const;
    const std::vector<TerrainData>& getAllTerrains() const;
    const std::vector<WorldData>& getAllWorlds() const;
    const std::vector<SpellData>& getAllSpells() const;
    const std::vector<EnchantmentData>& getAllEnchantments() const;
    const std::vector<MagicEffectData>& getAllMagicEffects() const;
    const std::vector<SkillData>& getAllSkills() const;
    const std::vector<BirthsignData>& getAllBirthsigns() const;
    const std::vector<ContainerData>& getAllContainers() const;
    const std::vector<LightData>& getAllLights() const;
    const std::vector<StaticData>& getAllStatics() const;
    const std::vector<SoundData>& getAllSounds() const;
    const std::vector<TreeData>& getAllTrees() const;
    const std::vector<FloraData>& getAllFloras() const;
    const std::vector<ActivatorData>& getAllActivators() const;
    const std::vector<ApparatusData>& getAllApparatuses() const;
    const std::vector<EyesData>& getAllEyes() const;
    const std::vector<HairData>& getAllHairs() const;
    const std::vector<ClimateData>& getAllClimates() const;
    const std::vector<WeatherData>& getAllWeathers() const;
    const std::vector<RegionData>& getAllRegions() const;
    const std::vector<LeveledListData>& getAllLeveledLists() const;
    const std::vector<NavMeshData>& getAllNavMeshes() const;
    const std::vector<ArmorData>& getAllArmors() const;
    const std::vector<BookData>& getAllBooks() const;
    const std::vector<FactionData>& getAllFactions() const;
    const std::vector<RaceData>& getAllRaces() const;
    const std::vector<ClassData>& getAllClasses() const;
    const std::vector<ClothingData>& getAllClothing() const;
    const std::vector<IngredientData>& getAllIngredients() const;
    const std::vector<AlchemyData>& getAllAlchemy() const;
    const std::vector<MiscItemData>& getAllMiscItems() const;
    const std::vector<RoadData>& getAllRoads() const;
    const std::vector<script::ScriptData>& getAllScripts() const;

    size_t getPluginCount() const { return m_files.size(); }

        // Get the masters list for a loaded plugin by index.
        // Returns empty vector if the plugin has no masters or index is out of range.
        const std::vector<std::string>& getPluginMasters(size_t fileIndex) const;

    private:
        // Track loaded plugin filenames in load order (for plugins.txt support)
        std::vector<std::string> m_pluginLoadOrder;
            // Data path for resolving plugin filenames to full paths
            std::string m_dataPath;
        std::vector<std::unique_ptr<ESMFile>> m_files;
    std::unordered_map<uint32_t, size_t> m_npcIndex;  // formID -> file index
    std::unordered_map<uint32_t, size_t> m_creatureIndex;
    std::unordered_map<uint32_t, size_t> m_cellIndex;
    std::unordered_map<uint32_t, size_t> m_weaponIndex;
        std::unordered_map<uint32_t, size_t> m_armorIndex;
        std::unordered_map<uint32_t, size_t> m_spellIndex;
        std::unordered_map<uint32_t, size_t> m_enchantmentIndex;
        std::unordered_map<uint32_t, size_t> m_magicEffectIndex;
        std::unordered_map<std::string, const MagicEffectData*> m_magicEffectByEditorID;
        std::unordered_map<uint32_t, size_t> m_skillIndex;
        std::unordered_map<uint32_t, size_t> m_birthsignIndex;
        std::unordered_map<uint32_t, size_t> m_containerIndex;
        std::unordered_map<uint32_t, size_t> m_lightIndex;
        std::unordered_map<uint32_t, size_t> m_staticIndex;
        std::unordered_map<uint32_t, size_t> m_soundIndex;
        std::unordered_map<uint32_t, size_t> m_treeIndex;
        std::unordered_map<uint32_t, size_t> m_floraIndex;
        std::unordered_map<uint32_t, size_t> m_activatorIndex;
        std::unordered_map<uint32_t, size_t> m_apparatusIndex;
        std::unordered_map<uint32_t, size_t> m_eyesIndex;
        std::unordered_map<uint32_t, size_t> m_hairIndex;
        std::unordered_map<uint32_t, size_t> m_climateIndex;
        std::unordered_map<uint32_t, size_t> m_regionIndex;
        std::unordered_map<uint32_t, size_t> m_questIndex;
        std::unordered_map<uint32_t, size_t> m_dialogIndex;
        std::unordered_map<uint32_t, size_t> m_leveledListIndex;
        std::unordered_map<uint32_t, size_t> m_navMeshIndex;
        std::unordered_map<uint32_t, size_t> m_worldIndex;
        std::unordered_map<uint32_t, size_t> m_raceIndex;
        std::unordered_map<uint32_t, size_t> m_classIndex;
        std::unordered_map<uint32_t, size_t> m_bookIndex;
        std::unordered_map<uint32_t, size_t> m_clothingIndex;
        std::unordered_map<uint32_t, size_t> m_ingredientIndex;
        std::unordered_map<uint32_t, size_t> m_alchemyIndex;
        std::unordered_map<uint32_t, size_t> m_miscItemIndex;
        std::unordered_map<uint32_t, size_t> m_factionIndex;
        std::unordered_map<uint32_t, size_t> m_scriptIndex;

        // Phase 64 record type indices
        std::unordered_map<std::string, size_t> m_gameSettingIndex;      // editorID -> file
        std::unordered_map<std::string, size_t> m_globalVariableIndex;   // editorID -> file
        std::unordered_map<uint32_t, size_t> m_doorIndex;
        std::unordered_map<uint32_t, size_t> m_packageIndex;
        std::unordered_map<uint32_t, size_t> m_pathGridIndex;            // cell formID -> file
        std::unordered_map<uint32_t, size_t> m_idleAnimationIndex;
        std::unordered_map<uint32_t, size_t> m_keyIndex;
        std::unordered_map<uint32_t, size_t> m_ammoIndex;
        std::unordered_map<uint32_t, size_t> m_sigilStoneIndex;
        std::unordered_map<uint32_t, size_t> m_soulGemIndex;
        std::unordered_map<uint32_t, size_t> m_furnitureIndex;
        std::unordered_map<uint32_t, size_t> m_landscapeTextureIndex;
        std::unordered_map<uint32_t, size_t> m_grassIndex;
        std::unordered_map<uint32_t, size_t> m_waterIndex;
        std::unordered_map<uint32_t, size_t> m_weatherIndex;
        std::unordered_map<uint32_t, size_t> m_combatStyleIndex;
        std::unordered_map<uint32_t, size_t> m_loadScreenIndex;
        std::unordered_map<uint32_t, size_t> m_effectShaderIndex;
        std::unordered_map<uint32_t, size_t> m_animationObjectIndex;
        std::unordered_map<uint32_t, size_t> m_subspaceIndex;

    void rebuildIndices();

        // Index map that translates `masters` (a plugin's MAST list, in file
        // order) into load-order indices for the files loaded so far, with the
        // next free index appended as the plugin's own. Masters that are not
        // loaded are reported and marked unresolved. See assets/formid_index.h.
        std::vector<uint32_t> buildFormIDIndexMapFor(const std::string& pluginName,
                                                     const std::vector<std::string>& masters) const;
};

/// Process-wide active ESMManager. AssetManager registers its member on
/// construction and clears it on destruction so subsystems that are not handed
/// the ESMManager by Renderer (QuestFlowController, AIScheduler, dialogue)
/// can resolve ESM data without changing renderer.cpp.
void setActiveESMManager(const ESMManager* manager);
const ESMManager* activeESMManager();

} // namespace oblivion
