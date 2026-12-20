#include "esm_reader.h"
#include "formid_index.h"
#include <algorithm>
#include <cctype>
#include <fstream>
#include <sstream>
#include <unordered_set>
#include <cstring>
#include <cmath>
#include <limits>
#include "esm_ffi.h"
#include "../util/msvc_lcg.h"
#include <android/log.h>

#undef LOG_TAG
#undef LOGD
#undef LOGE
#undef LOGI
#define LOG_TAG "ESMReader"
#define LOGD(...) __android_log_print(ANDROID_LOG_DEBUG, LOG_TAG, __VA_ARGS__)
#define LOGI(...) __android_log_print(ANDROID_LOG_INFO, LOG_TAG, __VA_ARGS__)
#define LOGE(...) __android_log_print(ANDROID_LOG_ERROR, LOG_TAG, __VA_ARGS__)

namespace oblivion {

// Safe unaligned read helpers (avoid ARM SIGBUS from reinterpret_cast)
static inline uint32_t readU32(const uint8_t* p) { uint32_t v; std::memcpy(&v, p, 4); return v; }
static inline int32_t  readI32(const uint8_t* p) { int32_t  v; std::memcpy(&v, p, 4); return v; }
static inline float    readF32(const uint8_t* p) { float    v; std::memcpy(&v, p, 4); return v; }
static inline uint16_t readU16(const uint8_t* p) { uint16_t v; std::memcpy(&v, p, 2); return v; }

// Minimal SHA-1 for FaceGen blob fingerprints (FIPS 180-4).
static std::array<uint8_t, 20> sha1Digest(const std::vector<uint8_t>& data) {
    uint32_t h0 = 0x67452301u, h1 = 0xEFCDAB89u, h2 = 0x98BADCFEu,
             h3 = 0x10325476u, h4 = 0xC3D2E1F0u;
    auto process = [&](const uint8_t* block) {
        uint32_t w[80];
        for (int i = 0; i < 16; ++i) {
            w[i] = (static_cast<uint32_t>(block[i * 4]) << 24) |
                   (static_cast<uint32_t>(block[i * 4 + 1]) << 16) |
                   (static_cast<uint32_t>(block[i * 4 + 2]) << 8) |
                   static_cast<uint32_t>(block[i * 4 + 3]);
        }
        for (int i = 16; i < 80; ++i) {
            const uint32_t x = w[i - 3] ^ w[i - 8] ^ w[i - 14] ^ w[i - 16];
            w[i] = (x << 1) | (x >> 31);
        }
        uint32_t a = h0, b = h1, c = h2, d = h3, e = h4;
        for (int i = 0; i < 80; ++i) {
            uint32_t f, k;
            if (i < 20)      { f = (b & c) | ((~b) & d); k = 0x5A827999u; }
            else if (i < 40) { f = b ^ c ^ d;           k = 0x6ED9EBA1u; }
            else if (i < 60) { f = (b & c) | (b & d) | (c & d); k = 0x8F1BBCDCu; }
            else             { f = b ^ c ^ d;           k = 0xCA62C1D6u; }
            const uint32_t t = ((a << 5) | (a >> 27)) + f + e + k + w[i];
            e = d; d = c; c = (b << 30) | (b >> 2); b = a; a = t;
        }
        h0 += a; h1 += b; h2 += c; h3 += d; h4 += e;
    };
    const size_t full = data.size() / 64;
    for (size_t i = 0; i < full; ++i) process(data.data() + i * 64);
    uint8_t tail[128] = {0};
    const size_t rem = data.size() % 64;
    if (rem) std::memcpy(tail, data.data() + full * 64, rem);
    tail[rem] = 0x80;
    const size_t total = (rem + 1 + 8 <= 64) ? 64 : 128;
    const uint64_t bits = static_cast<uint64_t>(data.size()) * 8;
    for (int i = 0; i < 8; ++i) tail[total - 1 - i] = static_cast<uint8_t>(bits >> (8 * i));
    process(tail);
    if (total == 128) process(tail + 64);
    std::array<uint8_t, 20> out{};
    const uint32_t hs[5] = {h0, h1, h2, h3, h4};
    for (int i = 0; i < 5; ++i) {
        out[i * 4] = static_cast<uint8_t>(hs[i] >> 24);
        out[i * 4 + 1] = static_cast<uint8_t>(hs[i] >> 16);
        out[i * 4 + 2] = static_cast<uint8_t>(hs[i] >> 8);
        out[i * 4 + 3] = static_cast<uint8_t>(hs[i]);
    }
    return out;
}

static FaceGenBlob makeFaceGenBlob(const std::vector<uint8_t>& data) {
    FaceGenBlob blob;
    blob.present = true;
    blob.length = static_cast<uint32_t>(data.size());
    blob.sha1 = sha1Digest(data);
    const size_t n = std::min<size_t>(data.size(), blob.prefix.size());
    if (n > 0) std::memcpy(blob.prefix.data(), data.data(), n);
    return blob;
}

// Fixed-length FaceGen coefficient arrays (#288): FGGS f32[50], FGGA f32[30],
// FGTS f32[50] in little-endian ESM payloads.
template <size_t N>
static bool copyFaceGenFloats(const std::vector<uint8_t>& data,
                              std::array<float, N>& out) {
    if (data.size() != N * sizeof(float)) return false;
    for (size_t i = 0; i < N; ++i) {
        out[i] = readF32(data.data() + i * sizeof(float));
    }
    return true;
}

static void appendZStrings(const std::vector<uint8_t>& data,
                           std::vector<std::string>& out);

static void decodeInlineScriptHeader(const SubRecord& sub, script::ScriptData& script) {
    if (sub.size() < 20) {
        return;
    }

    const uint8_t* data = sub.data.data();
    const uint32_t scriptTypeRaw = readU32(data + 16);
    script.scriptType = script::ScriptType::Object;
    if (scriptTypeRaw == 1) {
        script.scriptType = script::ScriptType::Quest;
    } else if (scriptTypeRaw == 256) {
        script.scriptType = script::ScriptType::Magic;
    }
    script.refCount = readU32(data + 4);
    script.compiledLength = readU32(data + 8);
    script.lastVarIndex = readU32(data + 12);
}

// Case-insensitive prefix test (BSA and ESM store paths with differing case).
static inline bool startsWithNoCase(const std::string& value, const char* prefix) {
    size_t i = 0;
    for (; prefix[i] != '\0'; ++i) {
        if (i >= value.size()) return false;
        char a = value[i];
        char b = prefix[i];
        if (a >= 'A' && a <= 'Z') a = static_cast<char>(a - 'A' + 'a');
        if (b >= 'A' && b <= 'Z') b = static_cast<char>(b - 'A' + 'a');
        if (a != b) return false;
    }
    return true;
}

// Oblivion encodes EFID (magic effect reference) as the 4-character MGEF
// editorID code rather than a formID. Decode it to a printable ASCII string.
static inline std::string efidCode(const uint8_t* p) {
    std::string code(reinterpret_cast<const char*>(p), 4);
    for (char& c : code) {
        if (c == '\0' || static_cast<unsigned char>(c) < 0x20 ||
            static_cast<unsigned char>(c) > 0x7E) {
            return std::string();
        }
    }
    return code;
}

// Oblivion encodes "magnitude"-style fields as either a float or a raw integer.
// Integer magnitudes serialize as denormal floats (e.g. 1 -> 1.4e-45), so fall
// back to the integer interpretation whenever the float value is not sane.
static inline float readFloatOrInt(const uint8_t* p) {
    float f = readF32(p);
    if (f == 0.0f || !std::isfinite(f) || std::fabs(f) < 1e-6f || std::fabs(f) > 1e9f) {
        return static_cast<float>(readI32(p));
    }
    return f;
}

// ============================================================================
// ESMRecord helpers
// ============================================================================

const SubRecord* ESMRecord::findSubRecord(const char* tag) const {
    for (const auto& sub : subRecords) {
        if (std::memcmp(sub.tag, tag, 4) == 0) {
            return &sub;
        }
    }
    return nullptr;
}

std::string ESMRecord::getString(const char* tag) const {
    auto* sub = findSubRecord(tag);
    if (!sub || sub->data.empty()) return "";
    // Null-terminated string inside data; bound the read to the subrecord size
    // so malformed or unterminated data cannot read past the buffer.
    size_t length = 0;
    while (length < sub->data.size() && sub->data[length] != 0) length++;
    return std::string(reinterpret_cast<const char*>(sub->data.data()), length);
}

uint32_t ESMRecord::getUint(const char* tag) const {
    auto* sub = findSubRecord(tag);
    if (!sub || sub->data.size() < 4) return 0;
    return readU32(sub->data.data());
}

int32_t ESMRecord::getInt(const char* tag) const {
    auto* sub = findSubRecord(tag);
    if (!sub || sub->data.size() < 4) return 0;
    return readI32(sub->data.data());
}

float ESMRecord::getFloat(const char* tag) const {
    auto* sub = findSubRecord(tag);
    if (!sub || sub->data.size() < 4) return 0.0f;
    return readF32(sub->data.data());
}

uint32_t ESMRecord::getFormID(const char* tag) const {
    auto* sub = findSubRecord(tag);
    if (!sub || sub->data.size() < 4) return 0;
    return readU32(sub->data.data());
}

// ============================================================================
// ESMFile implementation
// ============================================================================

// Aggregate SCPT variable-type census, emitted once per plugin. The per-script
// lines rotate out of the logcat ring buffer long before the load finishes, so
// the totals are what an APK run can actually be checked against. Measured on
// Oblivion.esm: 2,393 scripts / 7,266 variables / int 5,100 / float 1,170 /
// ref 996.
static void logScriptTypeCensus(const std::vector<script::ScriptData>& scripts) {
    uint32_t intVars = 0;
    uint32_t floatVars = 0;
    uint32_t refVars = 0;
    uint32_t totalVars = 0;
    for (const auto& script : scripts) {
        for (const auto& var : script.variables) {
            switch (var.type) {
                case script::ScriptValue::Type::Float: ++floatVars; break;
                case script::ScriptValue::Type::Ref:   ++refVars;   break;
                default:                               ++intVars;   break;
            }
            ++totalVars;
        }
    }
    LOGI("SCPT variable types: scripts=%zu vars=%u int=%u float=%u ref=%u",
         scripts.size(), totalVars, intVars, floatVars, refVars);
}

// Water/XCLW census for exterior cells. Classification:
//   (i)   XCLW present with a non-negative level -> drawable water surface
//   (ii)  XCLW present with a negative sentinel -> explicit "no water"
//   (iii) XCLW subrecord absent entirely
// decodeCell tallies these; this just logs the totals the APK run reports.
static void logWaterCensus(uint32_t withWater, uint32_t noWaterSentinel,
                           uint32_t noXclw) {
    LOGI("WaterCensus exterior cells: water=%u no_water_sentinel=%u no_xclw=%u "
         "total=%u",
         withWater, noWaterSentinel, noXclw,
         withWater + noWaterSentinel + noXclw);
}

namespace {

// Phase 2 decode filter: keep in sync with the original open() behaviour so
// only the record types the game actually consumes are decoded.
bool should_decode_record_type(const char recType[4]) {
    static const char* const kDecodeTypes[] = {
        "CELL", "NPC_", "CREA", "WEAP", "QUST", "DIAL", "INFO", "REFR", "ACHR",
        "ACRE", "LAND", "WRLD", "SPEL", "ENCH", "MGEF", "SKIL", "BSGN", "CONT",
        "LIGH", "STAT", "SOUN", "TREE", "FLOR", "ACTI", "APPA", "EYES", "HAIR",
        "CLMT", "REGN", "LVLI", "LVLC", "LVSP", "LVLN", "NAVM", "ARMO", "BOOK",
        "FACT", "RACE", "CLAS", "CLOT", "INGR", "ALCH", "MISC", "ROAD", "SCPT",
        "GMST", "GLOB", "DOOR", "PACK", "PGRD", "IDLE", "KEYM", "AMMO", "SGST",
        "SLGM", "FURN", "LTEX", "GRAS", "WATR", "WTHR", "CSTY", "LSCR", "EFSH",
        "ANIO", "SBSP",
    };
    for (const char* t : kDecodeTypes) {
        if (std::memcmp(recType, t, 4) == 0) return true;
    }
    return false;
}

// Materialize an FFI payload view into the legacy ESMRecord layout the ~60
// decodeXXX() helpers consume. Subrecord data is copied out of the handle.
void materialize_record(const RecordIndex& idx, const EsmPayload* payload, ESMRecord& rec) {
    std::memcpy(rec.recType, idx.recType, 4);
    rec.dataSize = idx.dataSize;
    rec.flags = idx.flags;
    rec.formID = idx.formID;
    rec.parentFormID = idx.parentFormID;
    rec.worldspaceFormID = idx.worldspaceFormID;

    const size_t subCount = esm_payload_subrecord_count(payload);
    rec.subRecords.reserve(subCount);
    for (size_t i = 0; i < subCount; ++i) {
        EsmSubRecordView view;
        std::memset(&view, 0, sizeof(view));
        if (esm_payload_subrecord_at(payload, i, &view) != ESM_OK) continue;
        SubRecord sub;
        std::memcpy(sub.tag, view.tag, 4);
        sub.data.assign(view.data, view.data + view.size);
        rec.subRecords.push_back(std::move(sub));
    }
}

}  // namespace

bool ESMFile::open(const std::string& filePath) {
    m_filePath = filePath;

    // Container-level parsing (record index, subrecord splitting, zlib inflate)
    // lives in the Rust esm-parser behind the esm-ffi C ABI. This C++ layer only
    // materializes decoded payloads into the existing ESM*Data vectors.
    EsmPlugin* plugin = esm_plugin_open(filePath.c_str());
    if (!plugin) {
        LOGE("Failed to open ESM file: %s (code=%d)", filePath.c_str(), esm_last_error_code());
        return false;
    }
    // Same truncation gate as parseFromMemory(): the index has to reach EOF.
    if (const size_t unindexedTail = esm_plugin_unindexed_tail(plugin); unindexedTail != 0) {
        LOGE("Failed to open ESM file: %s (truncated: %zu bytes after the last complete record)",
             filePath.c_str(), unindexedTail);
        esm_plugin_free(plugin);
        return false;
    }

    {
        char nameBuf[512];
        if (esm_plugin_file_name(plugin, nameBuf, sizeof(nameBuf)) > 0) {
            m_fileName = nameBuf;
        } else {
            size_t sep = filePath.find_last_of("/\\");
            m_fileName = (sep != std::string::npos) ? filePath.substr(sep + 1) : filePath;
        }
    }
    m_isMaster = esm_plugin_is_master(plugin) != 0;

    LOGD("Opening ESM file: %s (master=%s)", m_fileName.c_str(), m_isMaster ? "yes" : "no");

    size_t masterCount = esm_plugin_master_count(plugin);
    for (size_t i = 0; i < masterCount; ++i) {
        char masterName[512];
        if (esm_plugin_master_at(plugin, i, masterName, sizeof(masterName)) > 0 &&
            masterName[0] != '\0') {
            m_masters.push_back(masterName);
            LOGD("  Master: %s", masterName);
        }
    }
    LOGD("TES4 header parsed. masters=%zu", m_masters.size());

    // Phase 1: index every record header. Payloads stay inside the FFI handle.
    const size_t recordCount = esm_plugin_record_count(plugin);
    m_recordIndex.reserve(recordCount);
    for (size_t i = 0; i < recordCount; ++i) {
        EsmRecordInfo info;
        std::memset(&info, 0, sizeof(info));
        if (esm_plugin_record_info_at(plugin, i, &info) != ESM_OK) {
            LOGE("Failed to read record %zu header in %s (code=%d)",
                 i, filePath.c_str(), esm_last_error_code());
            esm_plugin_free(plugin);
            return false;
        }
        RecordIndex idx;
        std::memcpy(idx.recType, info.rec_type, 4);
        idx.formID = info.form_id;
        idx.flags = info.flags;
        idx.dataSize = info.data_size;
        idx.fileOffset = info.file_offset;
        idx.compressed = info.compressed != 0;
        idx.decompSize = info.decomp_size;
        idx.parentFormID = info.parent_form_id;
        idx.worldspaceFormID = info.worldspace_form_id;
        m_recordIndex.push_back(idx);
        if (info.form_id != 0) {
            m_formIDIndex[info.form_id] = m_recordIndex.size() - 1;
        }
    }

    m_grupCount = static_cast<uint32_t>(esm_plugin_group_count(plugin));
    LOGD("ESM index built: %zu records, %zu compressed, %u GRUPs",
         recordCount, esm_plugin_compressed_count(plugin), m_grupCount);

    // Phase 2: decode only essential records (NPC_, CELL, WEAP, etc.)
    int decodedCount = 0;
    for (size_t i = 0; i < recordCount; ++i) {
        const RecordIndex& idx = m_recordIndex[i];
        if (!should_decode_record_type(idx.recType)) continue;

        EsmPayload* payload = esm_plugin_decode_record_at(plugin, i);
        if (!payload) {
            LOGE("Failed to decode record %.4s #%zu in %s (code=%d)",
                 idx.recType, i, filePath.c_str(), esm_last_error_code());
            continue;
        }

        ESMRecord rec;
        materialize_record(idx, payload, rec);
        esm_payload_free(payload);

        decodeRecord(rec);
        decodedCount++;
        if (decodedCount % 5000 == 0) {
            LOGD("  Decoded %d records...", decodedCount);
        }
    }

    // The FFI handle owns the whole file bytes; release them now that
    // everything is materialized so the 277MB peak does not linger.
    esm_plugin_free(plugin);

    LOGD("ESM file parsed: %zu cells, %zu NPCs, %zu weapons, %zu quests, %zu dialogs, "
         "%zu refs, %zu terrains",
         m_cells.size(), m_npcs.size(), m_weapons.size(), m_quests.size(), m_dialogs.size(),
         m_references.size(), m_terrains.size());
    LOGD("ESM secondary types: GMST=%zu GLOB=%zu DOOR=%zu PACK=%zu PGRD=%zu IDLE=%zu "
         "KEYM=%zu AMMO=%zu SGST=%zu SLGM=%zu FURN=%zu LTEX=%zu GRAS=%zu WATR=%zu "
         "WTHR=%zu CSTY=%zu LSCR=%zu EFSH=%zu ANIO=%zu SBSP=%zu",
         m_gameSettings.size(), m_globalVariables.size(), m_doors.size(), m_packages.size(),
         m_pathGrids.size(), m_idleAnimations.size(), m_keys.size(), m_ammo.size(),
         m_sigilStones.size(), m_soulGems.size(), m_furniture.size(),
         m_landscapeTextures.size(), m_grass.size(), m_waters.size(), m_weathers.size(),
         m_combatStyles.size(), m_loadScreens.size(), m_effectShaders.size(),
         m_animationObjects.size(), m_subspaces.size());

    // Terrain sanity check: how many LAND records produced a usable 33x33 grid,
    // plus the height range of the first one.
    {
        size_t validTerrains = 0;
        float minHeight = 0.0f;
        float maxHeight = 0.0f;
        bool haveSample = false;
        for (const auto& terrain : m_terrains) {
            if (!terrain.hasHeights()) continue;
            validTerrains++;
            if (!haveSample) {
                haveSample = true;
                const std::vector<float> sample = terrain.expandHeights();
                minHeight = maxHeight = sample[0];
                for (float h : sample) {
                    if (h < minHeight) minHeight = h;
                    if (h > maxHeight) maxHeight = h;
                }
            }
        }
        LOGD("ESM terrain: %zu LAND records, %zu with 33x33 heights, sample range %.1f .. %.1f",
             m_terrains.size(), validTerrains, minHeight, maxHeight);
    }

    logScriptTypeCensus(m_scripts);

    logWaterCensus(m_exteriorCellsWithWater, m_exteriorCellsNoWaterSentinel,
                   m_exteriorCellsNoXclw);

    resolveMagicReferences();

    return true;
}

void ESMFile::decodeRecord(const ESMRecord& rec) {
    if (std::memcmp(rec.recType, "CELL", 4) == 0) {
        decodeCell(rec);
    } else if (std::memcmp(rec.recType, "NPC_", 4) == 0) {
        decodeNPC(rec);
    } else if (std::memcmp(rec.recType, "CREA", 4) == 0) {
        decodeCreature(rec);
    } else if (std::memcmp(rec.recType, "WEAP", 4) == 0) {
        decodeWeapon(rec);
    } else if (std::memcmp(rec.recType, "QUST", 4) == 0) {
        decodeQuest(rec);
    } else if (std::memcmp(rec.recType, "DIAL", 4) == 0) {
        decodeDialog(rec);
    } else if (std::memcmp(rec.recType, "INFO", 4) == 0) {
        decodeInfo(rec);
    } else if (std::memcmp(rec.recType, "REFR", 4) == 0) {
        decodeReference(rec);
    } else if (std::memcmp(rec.recType, "ACHR", 4) == 0) {
        decodeActorReference(rec, 1);
    } else if (std::memcmp(rec.recType, "ACRE", 4) == 0) {
        decodeActorReference(rec, 2);
    } else if (std::memcmp(rec.recType, "LAND", 4) == 0) {
        decodeTerrain(rec);
    } else if (std::memcmp(rec.recType, "WRLD", 4) == 0) {
        decodeWorld(rec);
        } else if (std::memcmp(rec.recType, "SPEL", 4) == 0) {
            decodeSpell(rec);
        } else if (std::memcmp(rec.recType, "ENCH", 4) == 0) {
            decodeEnchantment(rec);
        } else if (std::memcmp(rec.recType, "MGEF", 4) == 0) {
            decodeMagicEffect(rec);
        } else if (std::memcmp(rec.recType, "SKIL", 4) == 0) {
            decodeSkill(rec);
        } else if (std::memcmp(rec.recType, "BSGN", 4) == 0) {
            decodeBirthsign(rec);
        } else if (std::memcmp(rec.recType, "CONT", 4) == 0) {
            decodeContainer(rec);
        } else if (std::memcmp(rec.recType, "LIGH", 4) == 0) {
            decodeLight(rec);
        } else if (std::memcmp(rec.recType, "STAT", 4) == 0) {
            decodeStatic(rec);
        } else if (std::memcmp(rec.recType, "SOUN", 4) == 0) {
            decodeSound(rec);
        } else if (std::memcmp(rec.recType, "TREE", 4) == 0) {
            decodeTree(rec);
        } else if (std::memcmp(rec.recType, "FLOR", 4) == 0) {
            decodeFlora(rec);
        } else if (std::memcmp(rec.recType, "ACTI", 4) == 0) {
            decodeActivator(rec);
        } else if (std::memcmp(rec.recType, "APPA", 4) == 0) {
            decodeApparatus(rec);
        } else if (std::memcmp(rec.recType, "EYES", 4) == 0) {
            decodeEyes(rec);
        } else if (std::memcmp(rec.recType, "HAIR", 4) == 0) {
            decodeHair(rec);
        } else if (std::memcmp(rec.recType, "CLMT", 4) == 0) {
            decodeClimate(rec);
        } else if (std::memcmp(rec.recType, "REGN", 4) == 0) {
            decodeRegion(rec);
        } else if (std::memcmp(rec.recType, "LVLI", 4) == 0 ||
                   std::memcmp(rec.recType, "LVLC", 4) == 0 ||
                   std::memcmp(rec.recType, "LVSP", 4) == 0 ||
                   std::memcmp(rec.recType, "LVLN", 4) == 0) {
            decodeLeveledList(rec);
        } else if (std::memcmp(rec.recType, "NAVM", 4) == 0) {
            decodeNavMesh(rec);
        } else if (std::memcmp(rec.recType, "ARMO", 4) == 0) {
            decodeArmor(rec);
        } else if (std::memcmp(rec.recType, "BOOK", 4) == 0) {
            decodeBook(rec);
        } else if (std::memcmp(rec.recType, "FACT", 4) == 0) {
            decodeFaction(rec);
        } else if (std::memcmp(rec.recType, "RACE", 4) == 0) {
            decodeRace(rec);
        } else if (std::memcmp(rec.recType, "CLAS", 4) == 0) {
            decodeClass(rec);
        } else if (std::memcmp(rec.recType, "CLOT", 4) == 0) {
            decodeClothing(rec);
        } else if (std::memcmp(rec.recType, "INGR", 4) == 0) {
            decodeIngredient(rec);
        } else if (std::memcmp(rec.recType, "ALCH", 4) == 0) {
            decodeAlchemy(rec);
        } else if (std::memcmp(rec.recType, "MISC", 4) == 0) {
            decodeMiscItem(rec);
        } else if (std::memcmp(rec.recType, "ROAD", 4) == 0) {
            decodeRoad(rec);
        } else if (std::memcmp(rec.recType, "SCPT", 4) == 0) {
            decodeScript(rec);
        } else if (std::memcmp(rec.recType, "GMST", 4) == 0) {
            decodeGameSetting(rec);
        } else if (std::memcmp(rec.recType, "GLOB", 4) == 0) {
            decodeGlobalVariable(rec);
        } else if (std::memcmp(rec.recType, "DOOR", 4) == 0) {
            decodeDoor(rec);
        } else if (std::memcmp(rec.recType, "PACK", 4) == 0) {
            decodePackage(rec);
        } else if (std::memcmp(rec.recType, "PGRD", 4) == 0) {
            decodePathGrid(rec);
        } else if (std::memcmp(rec.recType, "IDLE", 4) == 0) {
            decodeIdleAnimation(rec);
        } else if (std::memcmp(rec.recType, "KEYM", 4) == 0) {
            decodeKey(rec);
        } else if (std::memcmp(rec.recType, "AMMO", 4) == 0) {
            decodeAmmo(rec);
        } else if (std::memcmp(rec.recType, "SGST", 4) == 0) {
            decodeSigilStone(rec);
        } else if (std::memcmp(rec.recType, "SLGM", 4) == 0) {
            decodeSoulGem(rec);
        } else if (std::memcmp(rec.recType, "FURN", 4) == 0) {
            decodeFurniture(rec);
        } else if (std::memcmp(rec.recType, "LTEX", 4) == 0) {
            decodeLandscapeTexture(rec);
        } else if (std::memcmp(rec.recType, "GRAS", 4) == 0) {
            decodeGrass(rec);
        } else if (std::memcmp(rec.recType, "WATR", 4) == 0) {
            decodeWater(rec);
        } else if (std::memcmp(rec.recType, "WTHR", 4) == 0) {
            decodeWeather(rec);
        } else if (std::memcmp(rec.recType, "CSTY", 4) == 0) {
            decodeCombatStyle(rec);
        } else if (std::memcmp(rec.recType, "LSCR", 4) == 0) {
            decodeLoadScreen(rec);
        } else if (std::memcmp(rec.recType, "EFSH", 4) == 0) {
            decodeEffectShader(rec);
        } else if (std::memcmp(rec.recType, "ANIO", 4) == 0) {
            decodeAnimationObject(rec);
        } else if (std::memcmp(rec.recType, "SBSP", 4) == 0) {
            decodeSubspace(rec);
        }
    // Other types are not decoded yet
}

void ESMFile::decodeCell(const ESMRecord& rec) {
    CellData cell;
    cell.formID = rec.formID;
    cell.editorID = rec.getString("EDID");

    // Determine if interior or exterior
    auto* dataSub = rec.findSubRecord("DATA");
    if (dataSub && dataSub->size() >= 1) {
        // Oblivion CELL DATA is 1 byte of flags; bit 0 set means interior.
        // There are no grid coordinates here, so this is only used as a
        // cross-check against the GRUP-derived classification below.
        cell.flags = dataSub->data[0];
        const bool dataSaysInterior = (dataSub->data[0] & 0x01) != 0;
        if (dataSaysInterior && rec.worldspaceFormID != 0) {
            LOGD("decodeCell: 0x%08X flagged interior but inside worldspace 0x%08X",
                 rec.formID, rec.worldspaceFormID);
        }
    }

    cell.fullName = rec.getString("FULL");
    // Exterior cells live inside a WorldChildren GRUP whose label is the
    // worldspace FormID. Interior cells are never inside one, so a non-zero
    // worldspace FormID is what distinguishes the two.
    cell.worldspaceID = rec.worldspaceFormID;
    cell.isExterior = (rec.worldspaceFormID != 0);

    // XCLC subrecord for grid coordinates (TES4 specific)
    auto* xclc = rec.findSubRecord("XCLC");
    if (xclc && xclc->size() >= 8) {
        cell.gridX = readI32(xclc->data.data());
        cell.gridY = readI32(xclc->data.data() + 4);
    }

    // XCLW subrecord: water level height in world units (TES4 specific).
    // Classic Oblivion encodes "no water" as a large negative sentinel
    // (e.g. -2000 / -4000 for most of Tamriel) and real water surfaces as
    // positive heights (roughly 100..7000). Map the sentinel to NaN so
    // hasWaterLevel alone no longer implies a drawable surface; only a
    // positive height does.
    auto* xclw = rec.findSubRecord("XCLW");
    if (xclw && xclw->size() >= 4) {
        cell.waterLevel = readF32(xclw->data.data());
        cell.hasWaterLevel = true;
        if (cell.waterLevel < 0.0f) {
            cell.waterLevel = std::numeric_limits<float>::quiet_NaN();
            if (cell.isExterior) ++m_exteriorCellsNoWaterSentinel;
        } else if (cell.isExterior) {
            ++m_exteriorCellsWithWater;
        }
    } else if (cell.isExterior) {
        ++m_exteriorCellsNoXclw;
    }

    // XCWT subrecord: WATR FormID for this cell's water type. Without it the
    // cell falls back to the worldspace default water type at render time.
    auto* xcwt = rec.findSubRecord("XCWT");
    if (xcwt && xcwt->size() >= 4) {
        cell.waterTypeFormID = readU32(xcwt->data.data());
    }

    // XCLL lighting (36 B): Ambient/Directional/Fog colors, Fog Near/Far,
    // Dir Rotation XY/Z, Dir Fade, Fog Clip.
    auto* xcll = rec.findSubRecord("XCLL");
    if (xcll && xcll->size() >= 36) {
        const uint8_t* d = xcll->data.data();
        cell.hasLighting = true;
        cell.ambientColor = readU32(d);
        cell.directionalColor = readU32(d + 4);
        cell.fogColor = readU32(d + 8);
        cell.fogNear = readF32(d + 12);
        cell.fogFar = readF32(d + 16);
        cell.directionalRotXY = readI32(d + 20);
        cell.directionalRotZ = readI32(d + 24);
        cell.directionalFade = readF32(d + 28);
        cell.fogClip = readF32(d + 32);
    }

    if (auto* xcmt = rec.findSubRecord("XCMT"); xcmt && xcmt->size() >= 1) {
        cell.music = xcmt->data[0];
    }
    cell.climateFormID = rec.getFormID("XCCM");
    cell.ownerFormID = rec.getFormID("XOWN");
    cell.ownerGlobalFormID = rec.getFormID("XGLB");
    if (auto* xrnk = rec.findSubRecord("XRNK"); xrnk && xrnk->size() >= 4) {
        cell.ownerRank = readI32(xrnk->data.data());
    }
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "XCLR", 4) == 0) {
            for (size_t off = 0; off + 4 <= sub.size(); off += 4) {
                cell.regionFormIDs.push_back(readU32(sub.data.data() + off));
            }
        }
    }

    m_cells.push_back(std::move(cell));
}

void ESMFile::decodeNPC(const ESMRecord& rec) {
    NPCData npc;
    npc.formID = rec.formID;
    npc.editorID = rec.getString("EDID");
    npc.fullName = rec.getString("FULL");
    npc.modelPath = rec.getString("MODL");
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "KFFZ", 4) == 0) {
            appendZStrings(sub.data, npc.animationFiles);
        } else if (std::memcmp(sub.tag, "SNAM", 4) == 0 && sub.size() >= 8) {
            SnamFactionEntry fm;
            fm.factionFormID = readU32(sub.data.data());
            fm.rank = sub.data[4];
            fm.unused = {sub.data[5], sub.data[6], sub.data[7]};
            npc.factions.push_back(fm);
        } else if (std::memcmp(sub.tag, "FGGS", 4) == 0) {
            npc.faceGenGeometrySymmetric = makeFaceGenBlob(sub.data);
            npc.hasFggs = copyFaceGenFloats(sub.data, npc.fggs);
        } else if (std::memcmp(sub.tag, "FGGA", 4) == 0) {
            npc.faceGenGeometryAsymmetric = makeFaceGenBlob(sub.data);
            npc.hasFgga = copyFaceGenFloats(sub.data, npc.fgga);
        } else if (std::memcmp(sub.tag, "FGTS", 4) == 0) {
            npc.faceGenTextureSymmetric = makeFaceGenBlob(sub.data);
            npc.hasFgts = copyFaceGenFloats(sub.data, npc.fgts);
        }
    }
    if (!npc.factions.empty()) npc.factionID = npc.factions.front().factionFormID;

    // RNAM is the race FormID in retail (all 2482 records are 4 B); only
    // fall back to a string for non-4-byte legacy/third-party records.
    auto* rnam = rec.findSubRecord("RNAM");
    if (rnam && rnam->size() == 4) {
        npc.raceID = readU32(rnam->data.data());
    } else if (rnam) {
        npc.race = rec.getString("RNAM");
    }

    // CNAM is the actor's class. The retail master file stores it as a 4-byte
    // CLAS formID, so reading it as a string yields non-printable bytes; only
    // fall back to the string form when the subrecord is not exactly one
    // formID wide (hand-edited or third-party records).
    auto* cnam = rec.findSubRecord("CNAM");
    if (cnam && cnam->size() == 4) {
        npc.classFormID = readU32(cnam->data.data());
    } else {
        npc.className = rec.getString("CNAM");
    }

    // ACBS (16 B): Flags u32 @0, Base spell points u16 @4, Fatigue u16 @6,
    // Barter gold u16 @8, Level (offset) s16 @10, Calc min/max u16 @12/@14.
    auto* acbs = rec.findSubRecord("ACBS");
    if (acbs && acbs->size() >= 16) {
        const uint8_t* d = acbs->data.data();
        npc.acbsFlags = readU32(d);
        npc.isFemale = (d[0] & 0x01) != 0;  // ACBS flags bit 0 = Female
        npc.baseSpellPoints = readU16(d + 4);
        npc.fatigue = readU16(d + 6);
        npc.barterGold = readU16(d + 8);
        std::memcpy(&npc.level, d + 10, 2);
        npc.calcMin = readU16(d + 12);
        npc.calcMax = readU16(d + 14);
        npc.magicka = npc.baseSpellPoints;
        npc.stamina = npc.fatigue;
    }

    // DATA (33 B): 21 skills, Health u16 @21, 2 unused, 8 attributes @25.
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 33) {
        std::memcpy(npc.skills, data->data.data(), 21);
        npc.health = readU16(data->data.data() + 21);
        std::memcpy(npc.attributes, data->data.data() + 25, 8);
    }

    // AIDT (12 B): 4 u8 stats, services u32 @4, teaches s8 @8, max level u8 @9.
    auto* aidt = rec.findSubRecord("AIDT");
    if (aidt && aidt->size() >= 12) {
        npc.aggression = aidt->data[0];
        npc.confidence = aidt->data[1];
        npc.energy = aidt->data[2];
        npc.responsibility = aidt->data[3];
        npc.servicesFlags = readU32(aidt->data.data() + 4);
        npc.teaches = static_cast<int8_t>(aidt->data[8]);
        npc.maxTrainingLevel = aidt->data[9];
    }

    // Remaining scalar subrecords and spell list.
    npc.deathItemFormID = rec.getFormID("INAM");
    npc.scriptFormID = rec.getFormID("SCRI");
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SPLO", 4) == 0 && sub.size() >= 4) {
            npc.spellFormIDs.push_back(readU32(sub.data.data()));
        }
    }
    npc.hairFormID = rec.getFormID("HNAM");
    if (auto* lnam = rec.findSubRecord("LNAM"); lnam && lnam->size() >= 4) {
        npc.hairLength = readF32(lnam->data.data());
    }
    npc.eyeFormID = rec.getFormID("ENAM");
    if (auto* hclr = rec.findSubRecord("HCLR"); hclr && hclr->size() >= 4) {
        npc.hairColor = readU32(hclr->data.data());
    }
    npc.combatStyleFormID = rec.getFormID("ZNAM");
    if (auto* fnam2 = rec.findSubRecord("FNAM"); fnam2 && fnam2->size() >= 2) {
        npc.faceRace = readU16(fnam2->data.data());
    }

    // The retail data does not use the legacy AI_A/AI_E/AI_F/AI_T/AI_W/AI_PK
    // subrecords; the AI packages of an actor are referenced by PKID, which
    // holds one u32 package FormID per entry (observed maximum: 60). The
    // entries are placeholders here and are filled in by
    // resolveAIPackageReferences() once every plugin has been parsed.
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "PKID", 4) != 0) continue;
        for (size_t off = 0; off + 4 <= sub.size(); off += 4) {
            AIPackageData pkg;
            pkg.formID = readU32(sub.data.data() + off);
            if (pkg.formID != 0) npc.aiPackages.push_back(std::move(pkg));
        }
    }

    // CNTO: one base item FormID (u32) plus a signed count (i32) per entry.
    // The same layout is used by CONT records; the count may legitimately be
    // negative when a record removes stock from a template.
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "CNTO", 4) != 0 || sub.size() < 8) continue;
        NPCData::NPCItem entry;
        entry.itemFormID = readU32(sub.data.data());
        std::memcpy(&entry.count, sub.data.data() + 4, 4);
        if (entry.itemFormID != 0 && entry.count != 0) {
            npc.items.push_back(entry);
        }
    }

    m_npcs.push_back(std::move(npc));
}

void ESMFile::decodeCreature(const ESMRecord& rec) {
    CreatureData creature;
    creature.formID = rec.formID;
    creature.editorID = rec.getString("EDID");
    creature.fullName = rec.getString("FULL");
    creature.modelPath = rec.getString("MODL");
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "NIFZ", 4) == 0) {
            appendZStrings(sub.data, creature.modelList);
        } else if (std::memcmp(sub.tag, "KFFZ", 4) == 0) {
            appendZStrings(sub.data, creature.animationFiles);
        } else if (std::memcmp(sub.tag, "NIFT", 4) == 0 && sub.size() >= 4) {
            creature.hasModelListTextureInfo = true;
            creature.modelListTextureInfo = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "CSDT", 4) == 0 && sub.size() >= 4) {
            CreatureData::SoundType st;
            st.type = readU32(sub.data.data());
            creature.soundTypes.push_back(st);
        } else if (std::memcmp(sub.tag, "CSDI", 4) == 0 && sub.size() >= 4 &&
                   !creature.soundTypes.empty()) {
            creature.soundTypes.back().soundFormID = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "CSDC", 4) == 0 && sub.size() >= 1 &&
                   !creature.soundTypes.empty()) {
            creature.soundTypes.back().chance = sub.data[0];
        }
    }
    creature.bloodSprayPath = rec.getString("NAM0");
    creature.bloodDecalPath = rec.getString("NAM1");

    // ACBS (16 B): same layout as NPC_.
    auto* acbs = rec.findSubRecord("ACBS");
    if (acbs && acbs->size() >= 16) {
        const uint8_t* d = acbs->data.data();
        creature.acbsFlags = readU32(d);
        creature.baseSpellPoints = readU16(d + 4);
        creature.fatigue = readU16(d + 6);
        creature.barterGold = readU16(d + 8);
        std::memcpy(&creature.level, d + 10, 2);
        creature.calcMin = readU16(d + 12);
        creature.calcMax = readU16(d + 14);
    }

    // DATA (20 B): Type@0, Combat@1, Magic@2, Stealth@3, Soul@4, unused@5,
    // Health u16@6, unused 2B, Attack Damage u16@10, attributes[8]@12.
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 20) {
        const uint8_t* d = data->data.data();
        creature.creatureType = d[0];
        creature.combat = d[1];
        creature.magic = d[2];
        creature.stealth = d[3];
        creature.soulLevel = d[4];
        creature.health = readU16(d + 6);
        creature.attackDamage = readU16(d + 10);
        std::memcpy(creature.attributes, d + 12, 8);
    }

    // AIDT (12 B): same layout as NPC_.
    auto* aidt = rec.findSubRecord("AIDT");
    if (aidt && aidt->size() >= 12) {
        creature.aggression = aidt->data[0];
        creature.confidence = aidt->data[1];
        creature.energy = aidt->data[2];
        creature.responsibility = aidt->data[3];
        creature.servicesFlags = readU32(aidt->data.data() + 4);
        creature.teaches = static_cast<int8_t>(aidt->data[8]);
        creature.maxTrainingLevel = aidt->data[9];
    }

    // RNAM is a 1-byte attack reach (not a race FormID as in NPC_).
    if (auto* rnam = rec.findSubRecord("RNAM"); rnam && rnam->size() >= 1) {
        creature.attackReach = rnam->data[0];
    }
    creature.combatStyleFormID = rec.getFormID("ZNAM");
    if (auto* tnam = rec.findSubRecord("TNAM"); tnam && tnam->size() >= 4) {
        creature.turningSpeed = readF32(tnam->data.data());
    }
    if (auto* bnam = rec.findSubRecord("BNAM"); bnam && bnam->size() >= 4) {
        creature.baseScale = readF32(bnam->data.data());
    }
    if (auto* wnam = rec.findSubRecord("WNAM"); wnam && wnam->size() >= 4) {
        creature.footWeight = readF32(wnam->data.data());
    }
    creature.inheritsSoundsFrom = rec.getFormID("CSCR");
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SNAM", 4) == 0 && sub.size() >= 8) {
            SnamFactionEntry fm;
            fm.factionFormID = readU32(sub.data.data());
            fm.rank = sub.data[4];
            fm.unused = {sub.data[5], sub.data[6], sub.data[7]};
            creature.factions.push_back(fm);
        }
    }
    if (!creature.factions.empty()) {
        creature.factionID = creature.factions.front().factionFormID;
    } else {
        creature.factionID = rec.getFormID("SNAM");
    }
    creature.scriptFormID = rec.getFormID("SCRI");
    creature.deathItemFormID = rec.getFormID("INAM");
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SPLO", 4) == 0 && sub.size() >= 4) {
            creature.spellFormIDs.push_back(readU32(sub.data.data()));
        }
    }

    // #290: CNTO inventory entries (8 B each) and MODT raw model-texture
    // blocks (24 B each; exe 0x46d750 checks length % 0x18 == 0).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "CNTO", 4) == 0 && sub.size() >= 8) {
            CreatureData::CreatureItem entry;
            entry.itemFormID = readU32(sub.data.data());
            std::memcpy(&entry.count, sub.data.data() + 4, 4);
            if (entry.itemFormID != 0 && entry.count != 0) {
                creature.items.push_back(entry);
            }
        } else if (std::memcmp(sub.tag, "MODT", 4) == 0 && !sub.data.empty()) {
            if (sub.size() % 24 == 0) {
                creature.modelTextures.insert(creature.modelTextures.end(),
                                              sub.data.begin(), sub.data.end());
            }
        }
    }

    // AI packages referenced by PKID (one u32 FormID per entry); resolved by
    // resolveAIPackageReferences() after parsing.
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "PKID", 4) != 0) continue;
        for (size_t off = 0; off + 4 <= sub.size(); off += 4) {
            AIPackageData pkg;
            pkg.formID = readU32(sub.data.data() + off);
            if (pkg.formID != 0) creature.aiPackages.push_back(std::move(pkg));
        }
    }

    m_creatures.push_back(std::move(creature));
}

void ESMFile::decodeWeapon(const ESMRecord& rec) {
    WeaponData wpn;
    wpn.formID = rec.formID;
    wpn.editorID = rec.getString("EDID");
    wpn.fullName = rec.getString("FULL");

    // DATA is 30 bytes in every record (xEdit wbRecord(WEAP) DATA struct and
    // UESP MFF/WEAP agree; measured 1319/1319 at 30 B):
    //   +0 u8 type, +1 3 pad, +4 f32 speed, +8 f32 reach, +12 u32 ignores
    //   +16 u32 value, +20 u32 health, +24 f32 weight, +28 u16 damage.
    // The old code read type as u16 and damage at +2 (both wrong) and took the
    // weight from WNAM, a subrecord WEAP does not have.
    if (auto* data = rec.findSubRecord("DATA"); data && data->size() >= 30) {
        const uint8_t* d = data->data.data();
        wpn.weaponType = d[0];
        wpn.speed = readF32(d + 4);
        wpn.reach = readF32(d + 8);
        wpn.ignoresResistance = readU32(d + 12);
        wpn.value = readU32(d + 16);
        wpn.health = readU32(d + 20);
        wpn.weight = readF32(d + 24);
        wpn.damage = readU16(d + 28);
    }

    m_weapons.push_back(std::move(wpn));
}

void ESMFile::decodeQuest(const ESMRecord& rec) {
    // Single implementation: serialize the parsed subrecord stream back to
    // wire bytes and run QuestRecordParser::parse (quest_record.cpp). This
    // removes the duplicate QUST decoder so quest-level CTDA, QSTA targets,
    // stage blocks and scripts cannot drift between the two paths.
    QuestData qst;
    qst.formID = rec.formID;
    qst.scriptFormID = rec.getFormID("SCRI");
    qst.questRecord.formID = rec.formID;

    std::vector<uint8_t> raw;
    raw.reserve(rec.dataSize);
    for (const auto& sub : rec.subRecords) {
        raw.insert(raw.end(), sub.tag, sub.tag + 4);
        const size_t n = sub.size();
        const uint16_t sz = static_cast<uint16_t>(n > 0xFFFF ? 0xFFFF : n);
        raw.push_back(static_cast<uint8_t>(sz & 0xFF));
        raw.push_back(static_cast<uint8_t>((sz >> 8) & 0xFF));
        raw.insert(raw.end(), sub.data.begin(), sub.data.begin() + sz);
    }
    QuestRecordParser::parse(raw.data(), raw.size(), qst.questRecord);

    // SCRI is parsed by QuestRecordParser so both decoders share one source.
    qst.scriptFormID = qst.questRecord.scriptFormID;
    qst.editorID = qst.questRecord.editorID;
    qst.fullName = qst.questRecord.fullName;
    qst.iconPath = qst.questRecord.iconPath;
    qst.flags = qst.questRecord.questFlags;
    qst.priority = qst.questRecord.priority;
    m_quests.push_back(std::move(qst));
}

void ESMFile::decodeDialog(const ESMRecord& rec) {
    DialogData dia;
    dia.formID = rec.formID;
    dia.editorID = rec.getString("EDID");
    dia.fullName = rec.getString("FULL");

    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 1) {
        dia.dialogType = data->data[0];
    }

    // QSTI: 4 B QUST FormIDs (repeat; 4372 total in Oblivion.esm).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "QSTI", 4) == 0 && sub.size() >= 4) {
            dia.questFormIDs.push_back(readU32(sub.data.data()));
        }
    }

    m_dialogs.push_back(std::move(dia));
    m_lastDialFormID = rec.formID;  // Track for child INFO records
}

void decodeInfoRecord(const ESMRecord& rec, InfoData& info) {
    info.formID = rec.formID;
    info.editorID = rec.getString("EDID");
    info.resultScript.formID = rec.formID;
    info.resultScript.editorID = info.editorID;

    // NAM1 = response text (NPC says this)
    info.responseText = rec.getString("NAM1");

    // NAM2 = acting direction for the performer, not player-facing text.
    info.actingNotes = rec.getString("NAM2");

    // DATA: Type u8@0, NextSpeaker u8@1, Flags u8@2 (xEdit; 3 B on 19276,
    // 2 B on 2 records).
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 1) {
        info.responseType = data->data[0];
        if (data->size() >= 2) {
            info.nextSpeaker = data->data[1];
        }
        if (data->size() >= 3) {
            info.infoFlags = data->data[2];
        }
    }

    // TRDT (16 B): Emotion Type u32@0, Emotion Value s32@4, unused@8,
    // Response Number u8@12, unused 3 B.
    auto* trdt = rec.findSubRecord("TRDT");
    if (trdt && trdt->size() >= 13) {
        info.emotionType = readU32(trdt->data.data());
        info.emotionValue = readI32(trdt->data.data() + 4);
        info.responseNumber = trdt->data[12];
    }

    // NAME (Add Topics), TCLT (Choices), TCLF (Link From): 4 B DIAL FormIDs.
    for (const auto& sub : rec.subRecords) {
        if (sub.size() < 4) continue;
        if (std::memcmp(sub.tag, "NAME", 4) == 0) {
            info.addTopicFormIDs.push_back(readU32(sub.data.data()));
        } else if (std::memcmp(sub.tag, "TCLT", 4) == 0) {
            info.choiceFormIDs.push_back(readU32(sub.data.data()));
        } else if (std::memcmp(sub.tag, "TCLF", 4) == 0) {
            info.linkFromFormIDs.push_back(readU32(sub.data.data()));
        }
    }

    // QSTI = linked quest FormID
    info.questFormID = rec.getFormID("QSTI");

    // ANAM, CNAM and QSTN do not occur in INFO records. Faction and quest
    // requirements live in CTDA conditions, so read them from there.
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "CTDA", 4) == 0) {
            QuestCondition condition;
            if (QuestRecordParser::parseCondition(
                    sub.data.data(), sub.size(), condition)) {
                info.conditions.push_back(condition);
                const char* functionName =
                    QuestCondition::getFunctionName(condition.functionIndex);
                if (functionName) {
                    const std::string name(functionName);
                    if (name == "GetFactionRank" || name == "GetInFaction") {
                        info.factionFormID = condition.param1;
                        info.factionRank =
                            static_cast<int32_t>(condition.comparisonValue);
                    } else if (name == "GetStage" || name == "GetStageDone") {
                        info.questStage =
                            static_cast<int32_t>(condition.comparisonValue);
                    }
                }
            }
        }
    }

    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SCHR", 4) == 0 ||
            std::memcmp(sub.tag, "SCHD", 4) == 0) {
            // SCHD (47 INFO records) is the old header form; the first 20 B
            // carry the same fields as SCHR.
            decodeInlineScriptHeader(sub, info.resultScript);
        } else if (std::memcmp(sub.tag, "SCDA", 4) == 0) {
            // Concatenate every chunk: long scripts are split across subrecords.
            info.resultScript.bytecode.insert(
                info.resultScript.bytecode.end(), sub.data.begin(), sub.data.end());
        } else if (std::memcmp(sub.tag, "SCTX", 4) == 0) {
            info.resultScript.source.append(
                reinterpret_cast<const char*>(sub.data.data()), sub.size());
        } else if (std::memcmp(sub.tag, "SCRO", 4) == 0 && sub.size() >= 4) {
            info.resultScript.references.push_back(readU32(sub.data.data()));
        }
    }
}

void ESMFile::decodeInfo(const ESMRecord& rec) {
    InfoData info;
    info.dialFormID = m_lastDialFormID;
    decodeInfoRecord(rec, info);

    // Attach to parent DIAL
    for (auto& dia : m_dialogs) {
        if (dia.formID == m_lastDialFormID) {
            dia.infos.push_back(std::move(info));
            return;
        }
    }

    // Orphan INFO — store standalone (shouldn't happen in valid ESM)
    LOGD("Orphan INFO 0x%08X (no parent DIAL 0x%08X)", rec.formID, m_lastDialFormID);
}

// ============================================================================
// Reference (REFR) decoding — placed objects/NPCs in cells
// ============================================================================

// Split a subrecord payload into NUL-separated strings. CREA/NPC_ NIFZ/KFFZ
// store several names inside one subrecord in shipped data (2026-12-16 probe:
// e.g. "Collar.NIF\0FleshAtronach.NIF\0LoinCloth.NIF\0\0").
static void appendZStrings(const std::vector<uint8_t>& data,
                           std::vector<std::string>& out) {
    size_t start = 0;
    for (size_t i = 0; i <= data.size(); ++i) {
        if (i == data.size() || data[i] == 0) {
            if (i > start) {
                out.emplace_back(reinterpret_cast<const char*>(data.data() + start),
                                 i - start);
            }
            start = i + 1;
        }
    }
}

// Parse the rare REFR/ACHR/ACRE subrecords into ReferenceData::Extra (allocated
// lazily). Layouts per xEdit wbDefinitionsTES4.wbREFRAfterLoad / UESP REFR.
static void decodeReferenceExtras(const ESMRecord& rec, ReferenceData& ref) {
    auto ensureExtra = [&ref]() -> ReferenceData::Extra& {
        if (!ref.extra) ref.extra = std::make_unique<ReferenceData::Extra>();
        return *ref.extra;
    };
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "XESP", 4) == 0 && sub.size() >= 8) {
            auto& ex = ensureExtra();
            ex.hasEnableParent = true;
            ex.enableParentFormID = readU32(sub.data.data());
            ex.enableParentFlags = sub.data[4];
        } else if (std::memcmp(sub.tag, "XLOC", 4) == 0 && sub.size() >= 9) {
            auto& ex = ensureExtra();
            ex.hasLock = true;
            ex.lockLevel = sub.data[0];
            ex.lockKeyFormID = readU32(sub.data.data() + 4);
            ex.lockFlags = sub.data[8];
        } else if (std::memcmp(sub.tag, "XOWN", 4) == 0 && sub.size() >= 4) {
            ensureExtra().ownerFormID = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XRNK", 4) == 0 && sub.size() >= 4) {
            auto& ex = ensureExtra();
            ex.hasOwnerRank = true;
            ex.ownerRank = readI32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XGLB", 4) == 0 && sub.size() >= 4) {
            ensureExtra().ownerGlobalFormID = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XMRK", 4) == 0) {
            ensureExtra().isMapMarker = true;
        } else if (std::memcmp(sub.tag, "FNAM", 4) == 0 && sub.size() >= 1) {
            ensureExtra().mapFlags = sub.data[0];
        } else if (std::memcmp(sub.tag, "TNAM", 4) == 0 && sub.size() >= 2) {
            ensureExtra().mapMarkerType = sub.data[0];
        } else if (std::memcmp(sub.tag, "FULL", 4) == 0 && !sub.data.empty()) {
            size_t len = sub.data.size();
            while (len > 0 && sub.data[len - 1] == 0) --len;
            ensureExtra().fullName.assign(
                reinterpret_cast<const char*>(sub.data.data()), len);
        } else if (std::memcmp(sub.tag, "XTRG", 4) == 0 && sub.size() >= 4) {
            ensureExtra().targetFormID = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XRTM", 4) == 0 && sub.size() >= 4) {
            ensureExtra().teleportMarkerFormID = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XLCM", 4) == 0 && sub.size() >= 4) {
            ensureExtra().levelModifier = readI32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XCNT", 4) == 0 && sub.size() >= 4) {
            ensureExtra().itemCount = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "ONAM", 4) == 0) {
            ensureExtra().openByDefault = true;
        } else if (std::memcmp(sub.tag, "XSED", 4) == 0 && sub.size() >= 1) {
            auto& ex = ensureExtra();
            ex.hasSpeedTreeSeed = true;
            ex.speedTreeSeed = sub.data[0];
        } else if (std::memcmp(sub.tag, "XRGD", 4) == 0 && !sub.data.empty()) {
            auto& ex = ensureExtra();
            ex.hasRagdoll = true;
            ex.ragdollData = sub.data;
            ex.ragdollElements.clear();
            if (sub.size() % 28 == 0) {
                ex.ragdollElements.reserve(sub.size() / 28);
                for (size_t off = 0; off + 28 <= sub.size(); off += 28) {
                    const uint8_t* d = sub.data.data() + off;
                    ReferenceData::Extra::RagdollElement e;
                    e.partIndex = d[0];
                    e.pad = {d[1], d[2], d[3]};
                    e.position = {readF32(d + 4), readF32(d + 8),
                                  readF32(d + 12)};
                    e.rotation = {readF32(d + 16), readF32(d + 20),
                                  readF32(d + 24)};
                    ex.ragdollElements.push_back(e);
                }
            }
        } else if (std::memcmp(sub.tag, "XLOD", 4) == 0 && sub.size() >= 12) {
            auto& ex = ensureExtra();
            ex.hasLod = true;
            ex.lod = {readF32(sub.data.data()), readF32(sub.data.data() + 4),
                      readF32(sub.data.data() + 8)};
        } else if (std::memcmp(sub.tag, "XACT", 4) == 0 && sub.size() >= 4) {
            auto& ex = ensureExtra();
            ex.hasXact = true;
            ex.xactValue = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XPCI", 4) == 0 && sub.size() >= 4) {
            auto& ex = ensureExtra();
            ex.hasXpci = true;
            ex.xpciFormID = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XMRC", 4) == 0 && sub.size() >= 4) {
            auto& ex = ensureExtra();
            ex.hasXmrc = true;
            ex.xmrcValue = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "XHRS", 4) == 0 && sub.size() >= 4) {
            auto& ex = ensureExtra();
            ex.hasXhrs = true;
            ex.xhrsValue = readU32(sub.data.data());
        }
    }
}

void ESMFile::decodeReference(const ESMRecord& rec) {
    ReferenceData ref;
    ref.formID = rec.formID;
    ref.baseFormID = rec.getFormID("NAME");  // Base object formID

    // Position + rotation from DATA subrecord (24 bytes: 3 floats pos, 3 floats rot)
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 24) {
        ref.position.x = readF32(data->data.data());
        ref.position.y = readF32(data->data.data() + 4);
        ref.position.z = readF32(data->data.data() + 8);
        ref.rotation.x = readF32(data->data.data() + 12);
        ref.rotation.y = readF32(data->data.data() + 16);
        ref.rotation.z = readF32(data->data.data() + 20);
    }

    // Scale
    auto* xsca = rec.findSubRecord("XSCL");
    if (xsca && xsca->size() >= 4) {
        ref.scale = readF32(xsca->data.data());
    }

    // Record header flags: bit 11 (0x800) is the initially-disabled flag used
    // by the XESP enable-parent chain (v943).
    ref.flags = static_cast<uint16_t>(rec.flags & 0xffffu);

    // Owning cell formID from the enclosing cell-children GRUP label. Needed to
    // tell exterior references (absolute world position) from interior ones
    // (position relative to the cell origin). The worldspace label distinguishes
    // main-worldspace persistent refs (pseudo-cell 0x00023777) from interiors.
    ref.cellFormID = rec.parentFormID;
    ref.worldspaceFormID = rec.worldspaceFormID;

        // Door intercept target (XTEL). Only door-base references carry XTEL, and
        // the leading u32 is the target door reference's FormID, not the
        // destination cell's. The remaining 24 bytes are pos/rot. Lengths other
        // than 28 are rejected safely — this corpus contains only 28-byte XTELs.
        auto* xtel = rec.findSubRecord("XTEL");
        if (xtel && xtel->size() >= 28) {
            ref.hasXtel = true;
            ref.doorTargetFormID = readU32(xtel->data.data());
            ref.doorTargetPos.x = readF32(xtel->data.data() + 4);
            ref.doorTargetPos.y = readF32(xtel->data.data() + 8);
            ref.doorTargetPos.z = readF32(xtel->data.data() + 12);
            ref.doorTargetRot.x = readF32(xtel->data.data() + 16);
            ref.doorTargetRot.y = readF32(xtel->data.data() + 20);
            ref.doorTargetRot.z = readF32(xtel->data.data() + 24);
        }

        decodeReferenceExtras(rec, ref);
        m_references.push_back(std::move(ref));
    }

// ============================================================================
// Actor reference (ACHR/ACRE) decoding — placed actors in cells.
// Layout matches REFR: NAME = base actor formID, DATA = pos/rot (24 bytes).
// ============================================================================
void ESMFile::decodeActorReference(const ESMRecord& rec, uint8_t refType) {
    ReferenceData ref;
    ref.formID = rec.formID;
    ref.baseFormID = rec.getFormID("NAME");
    ref.refType = refType;

    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 24) {
        ref.position.x = readF32(data->data.data());
        ref.position.y = readF32(data->data.data() + 4);
        ref.position.z = readF32(data->data.data() + 8);
        ref.rotation.x = readF32(data->data.data() + 12);
        ref.rotation.y = readF32(data->data.data() + 16);
        ref.rotation.z = readF32(data->data.data() + 20);
    }

    auto* xsca = rec.findSubRecord("XSCL");
    if (xsca && xsca->size() >= 4) {
        ref.scale = readF32(xsca->data.data());
    }

    if (refType == 1) {
        m_npcReferenceCount++;
    } else {
        m_creatureReferenceCount++;
    }

    ref.flags = static_cast<uint16_t>(rec.flags & 0xffffu);

    // Owning cell formID (see decodeReference): distinguishes exterior references
    // from interior ones.
    ref.cellFormID = rec.parentFormID;
    ref.worldspaceFormID = rec.worldspaceFormID;
    decodeReferenceExtras(rec, ref);

    m_references.push_back(std::move(ref));
}

// ============================================================================
// Terrain (LAND) decoding — 33x33 heightmap per cell
//
// VHGT layout (1096 bytes total):
//   offset   0 : float   base height of the cell's south-west corner
//   offset   4 : int8    gradient data, 33x33 = 1089 signed bytes
//   offset 1093 : 3 bytes unknown
// Each gradient step equals 8 game units. The leftmost column (x = 0) carries a
// per-row offset that accumulates northward; the remaining 32 columns accumulate
// eastward within their row. Both accumulations start from the cell offset.
// ============================================================================
std::vector<float> TerrainData::expandHeights() const {
    std::vector<float> heights;
    if (!hasHeights()) return heights;

    heights.resize(GRID * GRID);
    float columnOffset = 0.0f;
    for (int y = 0; y < GRID; ++y) {
        columnOffset += static_cast<float>(heightDeltas[y * GRID]);
        float rowOffset = 0.0f;
        for (int x = 0; x < GRID; ++x) {
            if (x > 0) rowOffset += static_cast<float>(heightDeltas[y * GRID + x]);
            heights[y * GRID + x] = (heightOffset + columnOffset + rowOffset) * 8.0f;
        }
    }
    return heights;
}

float TerrainData::heightAt(int x, int y) const {
    if (x < 0 || y < 0 || x >= GRID || y >= GRID) return 0.0f;
    if (!hasHeights()) return 0.0f;

    float columnOffset = 0.0f;
    for (int row = 0; row <= y; ++row) {
        columnOffset += static_cast<float>(heightDeltas[row * GRID]);
    }
    float rowOffset = 0.0f;
    for (int col = 1; col <= x; ++col) {
        rowOffset += static_cast<float>(heightDeltas[y * GRID + col]);
    }
    return (heightOffset + columnOffset + rowOffset) * 8.0f;
}

void ESMFile::decodeTerrain(const ESMRecord& rec) {
    TerrainData terrain;
    // LAND records are keyed by their own FormID; the owning cell is only
    // reachable through the enclosing cell-children GRUP label.
    terrain.formID = rec.parentFormID != 0 ? rec.parentFormID : rec.formID;

    // DATA: 4 B flags (2026-12-16 probe: 31823/31823 are 4 B).
    if (const auto* data = rec.findSubRecord("DATA"); data && data->size() >= 4) {
        terrain.dataFlags = readU32(data->data.data());
    }

    const auto* vhgt = rec.findSubRecord("VHGT");
    if (vhgt && vhgt->size() >= 4 + 1089) {
        const uint8_t* ptr = vhgt->data.data();
        terrain.heightOffset = readF32(ptr);
        const int8_t* deltas = reinterpret_cast<const int8_t*>(ptr + 4);
        terrain.heightDeltas.assign(deltas,
                                    deltas + TerrainData::GRID * TerrainData::GRID);
    }

    // LAND additive layers are stored as ATXT headers each followed by one or
    // more VTXT subrecords. The VTXT weights belong to the most recent ATXT, so
    // the pair is decoded together and finished at the next non-VTXT record.
    TerrainData::AddedLayer pending;
    auto finishLayer = [&terrain](TerrainData::AddedLayer& layer) {
        if (!layer.positions.empty()) {
            terrain.addedLayers.push_back(std::move(layer));
        }
    };

    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "ATXT", 4) == 0 && sub.size() >= 8) {
            // ATXT: LTEX FormID(u32) + Quadrant(u8, 0=SW 1=SE 2=NW 3=NE)
            //       + Unknown(u8) + Layer(u16, 0-7).
            finishLayer(pending);
            pending = TerrainData::AddedLayer{};
            pending.textureFormID = readU32(sub.data.data());
            pending.quadrant = sub.data[4];
            pending.layer = readU16(sub.data.data() + 6);
            continue;
        }

            if (std::memcmp(sub.tag, "VTXT", 4) == 0 && sub.size() >= 8) {
                // VTXT: packed quadrant position(u16, 0-288) + Unknown(2B) + Opacity(f32).
                // Positions run 0..288 inside the layer's quadrant (17x17 grid), so the
                // renderer can translate them to cell-local 33x33 coordinates at expand
                // time. Only a layer with a valid ATXT header can absorb weights.
                if (pending.textureFormID != 0) {
                for (size_t o = 0; o + 8 <= sub.size(); o += 8) {
                    const uint8_t* p = sub.data.data() + o;
                    const uint16_t pos = readU16(p);
                    const float opacity = readF32(p + 4);
                    if (opacity <= 0.0f) continue;  // keep it compact
                    pending.positions.push_back(pos);
                    pending.opacities.push_back(opacity);
                }
            }
            continue;
        }

        // Every other subrecord ends the current ATXT/VTXT group.
        finishLayer(pending);
        pending = TerrainData::AddedLayer{};

        if (std::memcmp(sub.tag, "BTXT", 4) == 0 && sub.size() >= 5) {
            const uint32_t textureFormID = readU32(sub.data.data());
            const uint8_t quadrant = sub.data[4];
            if (quadrant < 4 && textureFormID != 0) {
                terrain.baseTextures[quadrant] = textureFormID;
            }
        } else if (std::memcmp(sub.tag, "VTEX", 4) == 0) {
            for (size_t o = 0; o + 4 <= sub.size(); o += 4) {
                const uint32_t textureFormID = readU32(sub.data.data() + o);
                if (textureFormID != 0) terrain.textureFormIDs.push_back(textureFormID);
            }
        }
    }
    finishLayer(pending);

        m_terrains.push_back(std::move(terrain));
}

// ============================================================================
// World (WRLD) decoding — worldspace definitions
// ============================================================================

void ESMFile::decodeWorld(const ESMRecord& rec) {
    WorldData world;
    world.formID = rec.formID;
    world.editorID = rec.getString("EDID");
    world.fullName = rec.getString("FULL");

    // DATA subrecord: 1 byte flags (probe: all 84 WRLD in Oblivion.esm).
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 1) {
        world.flags = data->data[0];
    }

    // NAM0 / NAM9: 8 bytes each = two f32 bounds (south-west / north-east).
    // The shipped corpus stores integral game-unit values, so they are
    // converted to int32_t for WorldData/world_data_loader.
    auto* nam0 = rec.findSubRecord("NAM0");
    if (nam0 && nam0->size() >= 8) {
        world.minX = static_cast<int32_t>(readF32(nam0->data.data()));
        world.minY = static_cast<int32_t>(readF32(nam0->data.data() + 4));
    }
    auto* nam9 = rec.findSubRecord("NAM9");
    if (nam9 && nam9->size() >= 8) {
        world.maxX = static_cast<int32_t>(readF32(nam9->data.data()));
        world.maxY = static_cast<int32_t>(readF32(nam9->data.data() + 4));
    }

    // WNAM subrecord: parent worldspace FormID, NOT a WATR water reference.
    // ESM analysis confirmed WRLD 0x3C (Tamriel, the root worldspace) carries
    // no WNAM and no WHGT at all; child worldspaces (e.g. Bruma 0x1C318) use
    // WNAM=0x3C to point back at their parent. No water surface is derived
    // from it.
    auto* wnam = rec.findSubRecord("WNAM");
    if (wnam && wnam->size() >= 4) {
        world.parentWorldspaceFormID = readU32(wnam->data.data());
    }

    world.climateFormID = rec.getFormID("CNAM");
    world.waterFormID = rec.getFormID("NAM2");
    if (auto* snam = rec.findSubRecord("SNAM"); snam && snam->size() >= 4) {
        world.music = readU32(snam->data.data());
    }
    world.mapImagePath = rec.getString("ICON");

    // MNAM (16 B, 54 records): map data. Observed layout: width u32,
    // height u32, then NW/SE cell coordinates as four i16 (Tamriel:
    // 2055 x 1830, NW(-59,47), SE(59,-58); SEWorld: 1024 x 1024, NW(-32,33),
    // SE(31,-29)). Stored without semantic use; no consumer yet.
    auto* mnam = rec.findSubRecord("MNAM");
    if (mnam && mnam->size() >= 16) {
        const uint8_t* p = mnam->data.data();
        world.hasMapData = true;
        world.mapWidth = readU32(p);
        world.mapHeight = readU32(p + 4);
        world.mapNorthwestX = static_cast<int16_t>(readU16(p + 8));
        world.mapNorthwestY = static_cast<int16_t>(readU16(p + 10));
        world.mapSoutheastX = static_cast<int16_t>(readU16(p + 12));
        world.mapSoutheastY = static_cast<int16_t>(readU16(p + 14));
    }

    // OFST (world offset data; variable size, Tamriel 70200 B) is not read.
    m_worlds.push_back(std::move(world));
}

// ============================================================================
// Spell (SPEL) decoding — spell definitions with effect lists
// ============================================================================

void ESMFile::decodeSpell(const ESMRecord& rec) {
    SpellData spell;
    spell.formID = rec.formID;
    spell.editorID = rec.getString("EDID");
    spell.fullName = rec.getString("FULL");

    // SPIT subrecord: magic data (16 bytes)
    // struct { uint8_t type (+3 zero pad); uint32_t cost;
    //          uint8_t level (+3 uninit pad); uint8_t flags (+3 uninit pad); }
    auto* spit = rec.findSubRecord("SPIT");
    if (spit && spit->size() >= 8) {
        spell.spellType = static_cast<uint8_t>(spit->data[0]);       // 0=spell, 1=disease, ...
        spell.cost = readU32(spit->data.data() + 4);
        if (spit->size() >= 9) {
            spell.level = spit->data[8];  // 0=novice .. 4=master
        }
        // SPIT+12 is the flags byte (0x01..0x80). The trailing 3 bytes are
        // uninitialized padding in shipped data (0xCD patterns etc.), so the
        // value is only the low byte.
        if (spit->size() >= 13) {
            spell.flags = spit->data[12];
        }
    }

    // SCIT (script effect) optional sub-record: at most one per spell in
    // Oblivion.esm (89/1137). 4 B holds the script FormID only, 12 B adds the
    // school and visual effect code, 16 B adds the hostile flag (+3 unused).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SCIT", 4) == 0) {
            spell.hasScriptEffect = true;
            if (sub.size() >= 4) {
                std::memcpy(&spell.scriptEffectFormID, sub.data.data(), 4);
            }
            if (sub.size() >= 8) {
                spell.scriptEffectSchool = readU32(sub.data.data() + 4);
            }
            if (sub.size() >= 12) {
                spell.scriptEffectCode =
                    std::string(reinterpret_cast<const char*>(sub.data.data() + 8), 4);
            }
            if (sub.size() >= 13) {
                spell.scriptEffectHostile = sub.data[12];
            }
            break;
        }
    }

    // Parse effects: iterate subrecords looking for EFID + EFIT pairs.
    // Oblivion's EFID holds the 4-character MGEF editorID code, not a formID.
    for (size_t i = 0; i < rec.subRecords.size(); i++) {
        const auto& sub = rec.subRecords[i];
        if (std::memcmp(sub.tag, "EFID", 4) == 0 && sub.size() >= 4) {
            spell.effectCodes.push_back(efidCode(sub.data.data()));
            spell.effectFormIDs.push_back(0);  // resolved later by resolveMagicReferences()

            // EFIT is the next sub-record: code(4) mag(4) area(4) duration(4) unused(4) actorValue(4)
            if (i + 1 < rec.subRecords.size() &&
                std::memcmp(rec.subRecords[i + 1].tag, "EFIT", 4) == 0 &&
                rec.subRecords[i + 1].size() >= 24) {
                const auto& efit = rec.subRecords[i + 1];
                spell.effectMagnitudes.push_back(readFloatOrInt(efit.data.data() + 4));
                spell.effectAreas.push_back(readU32(efit.data.data() + 8));
                spell.effectDurations.push_back(readU32(efit.data.data() + 12));
                // actorValue selects the concrete target of hub effects such as
                // FOAT (attribute) and FOSK (skill); 0 means Strength there, so
                // it must not be treated as "unset".
                spell.effectActorValues.push_back(readU32(efit.data.data() + 20));
            }
        }
    }

    // First-effect actorValue kept for callers that only need one value.
    if (!spell.effectActorValues.empty()) {
        spell.actorValue = spell.effectActorValues.front();
    }

    m_spells.push_back(std::move(spell));
}

void ESMFile::decodeEnchantment(const ESMRecord& rec) {
    EnchantmentData enchant;
    enchant.formID = rec.formID;
    enchant.editorID = rec.getString("EDID");
    enchant.fullName = rec.getString("FULL");

    // ENIT subrecord: enchantment data (16 bytes). Flags is u8 at +12; the
    // trailing 3 bytes are uninitialized in shipped data (0xCD etc.).
    auto* enit = rec.findSubRecord("ENIT");
    if (enit && enit->size() >= 16) {
        enchant.enchantType = readU32(enit->data.data());
        enchant.chargeAmount = readU32(enit->data.data() + 4);
        enchant.enchantCost = readU32(enit->data.data() + 8);
        enchant.flags = enit->data[12];
    }

    // SCIT (script effect), same layout as SPEL: 4/12/16 B, at most one per
    // record (40/1542).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SCIT", 4) == 0) {
            enchant.hasScriptEffect = true;
            if (sub.size() >= 4) std::memcpy(&enchant.scriptEffectFormID, sub.data.data(), 4);
            if (sub.size() >= 8) enchant.scriptEffectSchool = readU32(sub.data.data() + 4);
            if (sub.size() >= 12) {
                enchant.scriptEffectCode =
                    std::string(reinterpret_cast<const char*>(sub.data.data() + 8), 4);
            }
            if (sub.size() >= 13) enchant.scriptEffectHostile = sub.data[12];
            break;
        }
    }

    // Parse effects: iterate subrecords looking for EFID + EFIT pairs.
    // Oblivion's EFID holds the 4-character MGEF editorID code, not a formID.
    for (size_t i = 0; i < rec.subRecords.size(); i++) {
        const auto& sub = rec.subRecords[i];
        if (std::memcmp(sub.tag, "EFID", 4) == 0 && sub.size() >= 4) {
            enchant.effectCodes.push_back(efidCode(sub.data.data()));
            enchant.effectFormIDs.push_back(0);  // resolved later

            // EFIT is the next sub-record: code(4) mag(4) area(4) duration(4) unused(4) actorValue(4)
            if (i + 1 < rec.subRecords.size() &&
                std::memcmp(rec.subRecords[i + 1].tag, "EFIT", 4) == 0 &&
                rec.subRecords[i + 1].size() >= 24) {
                const auto& efit = rec.subRecords[i + 1];
                enchant.effectMagnitudes.push_back(readFloatOrInt(efit.data.data() + 4));
                enchant.effectAreas.push_back(readU32(efit.data.data() + 8));
                enchant.effectDurations.push_back(readU32(efit.data.data() + 12));
                // actorValue selects the concrete target of hub effects such as
                // FOAT (attribute) and FOSK (skill). 41% of all ENCH effect
                // references use one of those hub codes.
                enchant.effectActorValues.push_back(readU32(efit.data.data() + 20));
            }
        }
    }

    m_enchantments.push_back(std::move(enchant));
}

// ============================================================================
// Leveled List (LVLI / LVLC / LVSP) decoding
// ============================================================================

void ESMFile::decodeMagicEffect(const ESMRecord& rec) {
    MagicEffectData effect;
    effect.formID = rec.formID;
    effect.editorID = rec.getString("EDID");
    effect.fullName = rec.getString("FULL");
    effect.description = rec.getString("DESC");

    // DATA subrecord: magic effect data (36 B required or 64 B full).
    // Layout (xEdit + UESP): +0 Flags u32, +4 Base cost f32, +8 Assoc item
    // u32, +12 Magic school u32, +16 Resist value s32, +20 Counter Effect
    // Count u16, +22 2 unused bytes, +24 Light, +28 Projectile speed,
    // +32 Effect shader, then +36..+63 optional (enchant effect, 4 sounds,
    // CE enchant/barter factors).
    // MEDT does not exist in TES4 records (measured 0 occurrences out of
    // 1,167,017 records in Oblivion.esm); the magic effect data subrecord is
    // always DATA.
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 36) {
        const uint8_t* d = data->data.data();
        effect.flags = readU32(d);
        effect.baseCost = readFloatOrInt(d + 4);
        uint32_t av = readU32(d + 8);
        // Conjuration/restoration effects store a formID (summoned creature,
        // bound item) in this slot instead of an actor value.
        if (av <= 200) {
            effect.actorValue = av;
        } else {
            effect.linkedFormID = av;
        }
        effect.school = readU32(d + 12);
        effect.resistValue = readI32(d + 16);
        effect.counterEffectCount = readU16(d + 20);
        effect.lightFormID = readU32(d + 24);
        effect.projectileSpeed = readF32(d + 28);
        effect.effectShaderFormID = readU32(d + 32);
        if (data->size() >= 64) {
            effect.enchantEffectFormID = readU32(d + 36);
            effect.castingSoundFormID = readU32(d + 40);
            effect.boltSoundFormID = readU32(d + 44);
            effect.hitSoundFormID = readU32(d + 48);
            effect.areaSoundFormID = readU32(d + 52);
            effect.ceEnchantFactor = readF32(d + 56);
            effect.ceBarterFactor = readF32(d + 60);
        }
    }

    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "ESCE", 4) == 0 && sub.size() >= 4) {
            for (size_t off = 0; off + 4 <= sub.size(); off += 4) {
                effect.counterEffects.push_back(efidCode(sub.data.data() + off));
            }
        }
    }

    m_magicEffects.push_back(std::move(effect));
}

void ESMFile::decodeSkill(const ESMRecord& rec) {
    SkillData skill;
    skill.formID = rec.formID;
    skill.editorID = rec.getString("EDID");
    skill.fullName = rec.getString("FULL");
    skill.description = rec.getString("DESC");

    // INDX: skill enum s32.
    if (auto* indx = rec.findSubRecord("INDX"); indx && indx->size() >= 4) {
        skill.skillID = static_cast<uint32_t>(readI32(indx->data.data()));
    }

    // DATA (20 B): Action s32@0, Attribute u32@4, Specialization u32@8,
    // Use Values f32@12/f32@16.
    if (auto* data = rec.findSubRecord("DATA"); data && data->size() >= 20) {
        const uint8_t* d = data->data.data();
        skill.skillID = static_cast<uint32_t>(readI32(d));
        skill.governingAttribute.push_back(readU32(d + 4));
        skill.specialization = readU32(d + 8);
        skill.useMult = readF32(d + 12);
        skill.offsetMult = readF32(d + 16);
    }

    skill.iconPath = rec.getString("ICON");
    skill.apprenticeText = rec.getString("ANAM");
    skill.journeymanText = rec.getString("JNAM");
    skill.expertText = rec.getString("ENAM");
    skill.masterText = rec.getString("MNAM");

    m_skills.push_back(std::move(skill));
}

void ESMFile::decodeBirthsign(const ESMRecord& rec) {
    BirthsignData birthsign;
    birthsign.formID = rec.formID;
    birthsign.editorID = rec.getString("EDID");
    birthsign.fullName = rec.getString("FULL");
    birthsign.description = rec.getString("DESC");

    // ICON: texture path
    birthsign.texturePath = rec.getString("ICON");

    // SPLO: spell/power formIDs
    for (size_t i = 0; i < rec.subRecords.size(); i++) {
        const auto& sub = rec.subRecords[i];
        if (std::memcmp(sub.tag, "SPLO", 4) == 0 && sub.size() >= 4) {
            uint32_t spellFormID;
            std::memcpy(&spellFormID, sub.data.data(), 4);
            birthsign.spellFormIDs.push_back(spellFormID);
        }
    }

    m_birthsigns.push_back(std::move(birthsign));
}

void ESMFile::decodeContainer(const ESMRecord& rec) {
    ContainerData container;
    container.formID = rec.formID;
    container.editorID = rec.getString("EDID");
    container.fullName = rec.getString("FULL");
    container.modelPath = rec.getString("MODL");

    // DATA is 5 bytes: flags u8 at +0, weight f32 at +1 (xEdit wbRecord(CONT)
    // and UESP MFF/CONT agree; measured 873/873). CNTO is an item + count, not
    // the container header, so it must not be read as weight/flags.
    if (auto* data = rec.findSubRecord("DATA"); data && data->size() >= 5) {
        container.flags = data->data[0];
        std::memcpy(&container.weight, data->data.data() + 1, 4);
    }
    container.openSoundID = rec.getUint("SNAM");
    container.closeSoundID = rec.getUint("QNAM");
    container.scriptFormID = rec.getUint("SCRI");

    // Parse container items: iterate subrecords looking for CNTO + COCT pairs
    for (size_t i = 0; i < rec.subRecords.size(); i++) {
        const auto& sub = rec.subRecords[i];
        if (std::memcmp(sub.tag, "CNTO", 4) == 0 && sub.size() >= 8) {
            ContainerData::ContainerItem item;
            std::memcpy(&item.itemFormID, sub.data.data(), 4);
            item.count = readU32(sub.data.data() + 4);
            container.items.push_back(item);
        }
    }

    m_containers.push_back(std::move(container));
}

void ESMFile::decodeLight(const ESMRecord& rec) {
    LightData light;
    light.formID = rec.formID;
    light.editorID = rec.getString("EDID");
    light.fullName = rec.getString("FULL");
    light.modelPath = rec.getString("MODL");
    light.iconPath = rec.getString("ICON");
    light.soundFormID = rec.getFormID("SNAM");
    light.scriptFormID = rec.getFormID("SCRI");
    auto* fnam = rec.findSubRecord("FNAM");
    if (fnam && fnam->size() >= 4) {
        std::memcpy(&light.fadeValue, fnam->data.data(), 4);
    }

    // DATA subrecord: 32 B or 24 B (see LightData comment).
    //   +0 s32 Time (-1 = infinite), +4 u32 Radius, +8 u32 Color,
    //   +12 u32 Flags; 16-byte header is shared by both sizes.
    //   32 B adds +16 f32 Falloff, +20 f32 FOV, +24 u32 Value, +28 f32 Weight.
    //   24 B (#279; v1028 loader 0x4B0D10 -> 0x46BDA0 -> 0x4B0EA0..0x4B0ECA):
    //   @16 Falloff, @20 FOV (same as 32 B), 0 -> 1.0 / 90.0. Value/Weight are
    //   stored only in the 32 B branch (TESValueForm/TESWeightForm @24/@28).
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 16) {
        const uint8_t* d = data->data.data();
        light.duration = readI32(d);
        light.radius = readU32(d + 4);
        light.color = readU32(d + 8);
        light.flags = readU32(d + 12);
        if (data->size() >= 32) {
            std::memcpy(&light.falloff, d + 16, 4);
            std::memcpy(&light.fov, d + 20, 4);
            light.value = readU32(d + 24);
            std::memcpy(&light.weight, d + 28, 4);
        } else if (data->size() >= 24) {
            std::memcpy(&light.falloff, d + 16, 4);
            std::memcpy(&light.fov, d + 20, 4);
            if (light.falloff == 0.0f) light.falloff = 1.0f;
            if (light.fov == 0.0f) light.fov = 90.0f;
        }
    }

    m_lights.push_back(std::move(light));
}

void ESMFile::decodeStatic(const ESMRecord& rec) {
    StaticData stat;
    stat.formID = rec.formID;
    stat.editorID = rec.getString("EDID");
    stat.modelPath = rec.getString("MODL");
    m_statics.push_back(std::move(stat));
}

void ESMFile::decodeSound(const ESMRecord& rec) {
    SoundData sound;
    sound.formID = rec.formID;
    sound.editorID = rec.getString("EDID");
    sound.soundPath = rec.getString("FNAM");

    // SNDX (12 B, 1138 records) or SNDD (8 B, 2 records; same leading layout).
    auto* sndx = rec.findSubRecord("SNDX");
    if (!sndx) sndx = rec.findSubRecord("SNDD");
    if (sndx && sndx->size() >= 8) {
        const uint8_t* d = sndx->data.data();
        sound.hasSoundData = true;
        sound.minAttenuation = d[0];
        sound.maxAttenuation = d[1];
        sound.frequencyAdjust = static_cast<int8_t>(d[2]);
        sound.flags = readU16(d + 4);
        if (sndx->size() >= 12) {
            sound.staticAttenuation = readU16(d + 8);
            sound.stopTime = d[10];
            sound.startTime = d[11];
        }
    }

    m_sounds.push_back(std::move(sound));
}

void ESMFile::decodeTree(const ESMRecord& rec) {
    TreeData tree;
    tree.formID = rec.formID;
    tree.editorID = rec.getString("EDID");
    tree.modelPath = rec.getString("MODL");
    tree.iconPath = rec.getString("ICON");

    // SNAM: SpeedTree seeds array (u32 per seed).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SNAM", 4) == 0) {
            for (size_t o = 0; o + 4 <= sub.size(); o += 4) {
                tree.seeds.push_back(readU32(sub.data.data() + o));
            }
        }
    }
    // CNAM 32 B tree parameters.
    if (auto* cnam = rec.findSubRecord("CNAM"); cnam && cnam->size() >= 32) {
        const uint8_t* d = cnam->data.data();
        tree.leafCurvature = readF32(d);
        tree.minLeafAngle = readF32(d + 4);
        tree.maxLeafAngle = readF32(d + 8);
        tree.branchDimming = readF32(d + 12);
        tree.leafDimming = readF32(d + 16);
        tree.shadowRadius = readI32(d + 20);
        tree.rockSpeed = readF32(d + 24);
        tree.rustleSpeed = readF32(d + 28);
    }
    // BNAM 8 B billboard dimensions.
    if (auto* bnam = rec.findSubRecord("BNAM"); bnam && bnam->size() >= 8) {
        tree.billboardWidth = readF32(bnam->data.data());
        tree.billboardHeight = readF32(bnam->data.data() + 4);
    }

    m_trees.push_back(std::move(tree));
}

void ESMFile::decodeFlora(const ESMRecord& rec) {
    FloraData flora;
    flora.formID = rec.formID;
    flora.editorID = rec.getString("EDID");
    flora.fullName = rec.getString("FULL");
    flora.modelPath = rec.getString("MODL");
    flora.scriptFormID = rec.getFormID("SCRI");

    // PFIG: ingredient formID (the old code looked for a nonexistent INGR tag).
    auto* pfig = rec.findSubRecord("PFIG");
    if (pfig && pfig->size() >= 4) {
        std::memcpy(&flora.ingredientFormID, pfig->data.data(), 4);
    }

    // PFPC: 4 season production bytes (Spring/Summer/Fall/Winter). The old
    // code looked for CNTO and read a float harvestChance.
    auto* pfpc = rec.findSubRecord("PFPC");
    if (pfpc && pfpc->size() >= 4) {
        std::memcpy(flora.seasonProduction, pfpc->data.data(), 4);
    }

    m_floras.push_back(std::move(flora));
}

void ESMFile::decodeActivator(const ESMRecord& rec) {
    ActivatorData acti;
    acti.formID = rec.formID;
    acti.editorID = rec.getString("EDID");
    acti.fullName = rec.getString("FULL");
    acti.modelPath = rec.getString("MODL");

    // SCRI subrecord: script formID
    auto* scri = rec.findSubRecord("SCRI");
    if (scri && scri->size() >= 4) {
        std::memcpy(&acti.scriptFormID, scri->data.data(), 4);
    }

    // SNAM subrecord: sound (SOUN) formID; always 4 bytes in the corpus.
    auto* snam = rec.findSubRecord("SNAM");
    if (snam && snam->size() >= 4) {
        std::memcpy(&acti.soundFormID, snam->data.data(), 4);
    }

    m_activators.push_back(std::move(acti));
}

void ESMFile::decodeApparatus(const ESMRecord& rec) {
    ApparatusData appa;
    appa.formID = rec.formID;
    appa.editorID = rec.getString("EDID");
    appa.fullName = rec.getString("FULL");
    appa.modelPath = rec.getString("MODL");
    appa.iconPath = rec.getString("ICON");
    appa.scriptFormID = rec.getFormID("SCRI");

    // DATA: 13 bytes — Type u8 @0, Value u32 @1, Weight f32 @5, Quality f32 @9.
    // There is no "APPA" subrecord in the corpus (the old reader looked for one).
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 13) {
        const uint8_t* d = data->data.data();
        appa.type = d[0];
        appa.value = readU32(d + 1);
        std::memcpy(&appa.weight, d + 5, 4);
        std::memcpy(&appa.quality, d + 9, 4);
    }

    m_apparatuses.push_back(std::move(appa));
}

void ESMFile::decodeEyes(const ESMRecord& rec) {
    EyesData eyes;
    eyes.formID = rec.formID;
    eyes.editorID = rec.getString("EDID");
    eyes.fullName = rec.getString("FULL");
    eyes.iconPath = rec.getString("ICON");

    // DATA subrecord: flags (1 byte)
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 1) {
        eyes.flags = data->data[0];
    }

    m_eyes.push_back(std::move(eyes));
}

void ESMFile::decodeHair(const ESMRecord& rec) {
    HairData hair;
    hair.formID = rec.formID;
    hair.editorID = rec.getString("EDID");
    hair.fullName = rec.getString("FULL");
    hair.modelPath = rec.getString("MODL");
    hair.iconPath = rec.getString("ICON");

    // DATA subrecord: flags (1 byte)
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 1) {
        hair.flags = data->data[0];
    }

    m_hairs.push_back(std::move(hair));
}

void ESMFile::decodeClimate(const ESMRecord& rec) {
    ClimateData clmt;
    clmt.formID = rec.formID;
    clmt.editorID = rec.getString("EDID");

    // WLST subrecord: array of 8 B {weatherFormID u32, chance s32} entries.
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "WLST", 4) == 0) {
            for (size_t o = 0; o + 8 <= sub.size(); o += 8) {
                ClimateData::WeatherEntry w;
                w.weatherFormID = readU32(sub.data.data() + o);
                w.chance = readI32(sub.data.data() + o + 4);
                clmt.weathers.push_back(w);
            }
        }
    }

    // TNAM subrecord: timing (6 bytes)
    auto* tnam = rec.findSubRecord("TNAM");
    if (tnam && tnam->size() >= 6) {
        clmt.sunriseBegin = tnam->data[0];
        clmt.sunriseEnd = tnam->data[1];
        clmt.sunsetBegin = tnam->data[2];
        clmt.sunsetEnd = tnam->data[3];
        clmt.volatility = tnam->data[4];
        clmt.moons = tnam->data[5];
    }

    clmt.sunTexturePath = rec.getString("FNAM");
    clmt.glareTexturePath = rec.getString("GNAM");
    clmt.starsModelPath = rec.getString("MODL");
    // MODB: 0x4BECF0 has no MODB branch (0x4BED55 compares only MODL), so
    // the TESModel +0xC float is not read. Keep it unparsed per v1023.

    m_climates.push_back(std::move(clmt));
}

void ESMFile::decodeRegion(const ESMRecord& rec) {
    RegionData regn;
    regn.formID = rec.formID;
    regn.editorID = rec.getString("EDID");
    regn.fullName = rec.getString("FULL");

    // RCLR subrecord: map color (4 bytes; scalar on all 211 records).
    auto* rclr = rec.findSubRecord("RCLR");
    if (rclr && rclr->size() >= 4) {
        regn.mapColor = readU32(rclr->data.data());
    }

    // WNAM subrecord: world space formID
    auto* wnam = rec.findSubRecord("WNAM");
    if (wnam && wnam->size() >= 4) {
        regn.worldSpaceFormID = readU32(wnam->data.data());
    }
    regn.iconPath = rec.getString("ICON");

    // RDAT opens a typed region data entry that owns the following subrecords
    // until the next RDAT. RDWT/RDOT/RDGS are arrays packed inside a single
    // subrecord, so every stride-sized element is decoded.
    RegionData::RegionDataEntry* current = nullptr;
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "RDAT", 4) == 0 && sub.size() >= 8) {
            RegionData::RegionDataEntry entry;
            entry.type = readU32(sub.data.data());
            entry.overrideFlag = sub.data[4];
            entry.priority = sub.data[5];
            regn.entries.push_back(std::move(entry));
            current = &regn.entries.back();
        } else if (current == nullptr) {
            continue;
        } else if (std::memcmp(sub.tag, "RDWT", 4) == 0) {
            for (size_t o = 0; o + 8 <= sub.size(); o += 8) {
                RegionData::RegionWeather weather;
                weather.weatherFormID = readU32(sub.data.data() + o);
                weather.chance = readU32(sub.data.data() + o + 4);
                current->weathers.push_back(weather);
                regn.weathers.push_back(weather);
            }
        } else if (std::memcmp(sub.tag, "RDOT", 4) == 0) {
            // RDOT: array of 52 B object structs; first u32 is the object
            // FormID (FLOR/LTEX/STAT/TREE).
            for (size_t o = 0; o + 52 <= sub.size(); o += 52) {
                current->objectFormIDs.push_back(readU32(sub.data.data() + o));
            }
        } else if (std::memcmp(sub.tag, "RDGS", 4) == 0) {
            // RDGS: array of 8 B (grass FormID u32 + unused 4).
            for (size_t o = 0; o + 8 <= sub.size(); o += 8) {
                current->grassFormIDs.push_back(readU32(sub.data.data() + o));
            }
        } else if (std::memcmp(sub.tag, "RDMD", 4) == 0 && sub.size() >= 4) {
            current->musicType = readU32(sub.data.data());
        } else if (std::memcmp(sub.tag, "RDMP", 4) == 0) {
            size_t len = sub.size();
            while (len > 0 && sub.data[len - 1] == 0) len--;
            current->mapName.assign(reinterpret_cast<const char*>(sub.data.data()), len);
        }
        // RDSD (sound data) and the RPLI/RPLD point list are recorded only.
    }

    m_regions.push_back(std::move(regn));
}

void ESMFile::decodeLeveledList(const ESMRecord& rec) {
    LeveledListData list;
    list.formID = rec.formID;
    list.editorID = rec.getString("EDID");

    // LVLD: 1 B chance none; LVLF: 1 B flags.
    if (auto* lvld = rec.findSubRecord("LVLD"); lvld && lvld->size() >= 1) {
        list.chanceNone = lvld->data[0];
    }
    if (auto* lvlf = rec.findSubRecord("LVLF"); lvlf && lvlf->size() >= 1) {
        list.flags = lvlf->data[0];
    }

    // LVLO: 12 B { level u16@0, unused u16@2, formID u32@4, count u16@8,
    // unused u16@10 } or 8 B without count (default 1).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "LVLO", 4) == 0 && sub.size() >= 8) {
            LeveledListEntry entry;
            entry.level = readU16(sub.data.data());
            entry.referencedFormID = readU32(sub.data.data() + 4);
            entry.count = (sub.size() >= 12) ? readU16(sub.data.data() + 8) : 1;
            list.entries.push_back(entry);
        }
    }
    list.templateFormID = rec.getFormID("TNAM");
    list.scriptFormID = rec.getFormID("SCRI");

    m_leveledLists.push_back(std::move(list));
}

// ============================================================================
// NavMesh (NAVM) decoding — AI pathfinding data
// ============================================================================

void ESMFile::decodeNavMesh(const ESMRecord& rec) {
    NavMeshData navMesh;
    navMesh.formID = rec.formID;
    navMesh.editorID = rec.getString("EDID");
    navMesh.cellFormID = rec.getFormID("NVER");   // Cell reference

    // NNAM: location (12 bytes = 3 floats)
    auto* nnam = rec.findSubRecord("NNAM");
    if (nnam && nnam->size() >= 12) {
        std::memcpy(&navMesh.location, nnam->data.data(), 12);
    }

    // NVNM: actual navmesh data
    // Structure: header (12 bytes) + vertices + triangles + external connections
    auto* nvnm = rec.findSubRecord("NVNM");
    if (nvnm && nvnm->size() >= 16) {
        size_t offset = 0;

        // Header: version(4) + numVertices(4) + numTriangles(4)
        uint32_t version = 0;
        if (offset + 12 <= nvnm->size()) {
            std::memcpy(&version, nvnm->data.data() + offset, 4);
            offset += 4;
            std::memcpy(&navMesh.numVertices, nvnm->data.data() + offset, 4);
            offset += 4;
            std::memcpy(&navMesh.numTriangles, nvnm->data.data() + offset, 4);
            offset += 4;
        }

        // Read vertices: each vertex = 3 floats = 12 bytes
        if (navMesh.numVertices > 0 && navMesh.numVertices < 10000) {
            navMesh.vertices.reserve(navMesh.numVertices);
            for (int i = 0; i < navMesh.numVertices && offset + 12 <= nvnm->size(); i++) {
                glm::vec3 v;
                std::memcpy(&v, nvnm->data.data() + offset, 12);
                offset += 12;
                navMesh.vertices.push_back(v);
            }
        } else {
            navMesh.numVertices = 0;
        }

        // Read triangles: each = 3 vertex indices(2 bytes each) + 3 edge links(2 bytes each) = 12 bytes
        if (navMesh.numTriangles > 0 && navMesh.numTriangles < 20000) {
            navMesh.triangles.reserve(navMesh.numTriangles);
            for (int i = 0; i < navMesh.numTriangles && offset + 12 <= nvnm->size(); i++) {
                NavMeshTriangle tri;
                std::memcpy(tri.vertex, nvnm->data.data() + offset, 6);
                std::memcpy(tri.adjacentEdge, nvnm->data.data() + offset + 6, 6);
                offset += 12;
                navMesh.triangles.push_back(tri);
            }
        } else {
            navMesh.numTriangles = 0;
        }

        // Remaining NVNM data (preferred paths, door links, cover) is ignored for now
    }

    m_navMeshes.push_back(std::move(navMesh));
}

// ============================================================================
// Armor (ARMO) decoding
// ============================================================================

void ESMFile::decodeArmor(const ESMRecord& rec) {
    ArmorData armor;
    armor.formID = rec.formID;
    armor.editorID = rec.getString("EDID");
    armor.fullName = rec.getString("FULL");
    armor.modelPath = rec.getString("MODL");

    // BMDT: u16 biped object flags + u8 general flags + 1 pad (UESP Mod File
    // Format/ARMO; xEdit wbDefinitionsTES4 RegisterRecordDef(ARMO)). Heavy
    // armour is general-flag bit7 (0x80); bits 4-5 of the first word are biped
    // flags and say nothing about the armour class.
    auto* bmdt = rec.findSubRecord("BMDT");
    if (bmdt && bmdt->size() >= 3) {
        uint32_t bmdtVal = bmdt->data[0] | (static_cast<uint32_t>(bmdt->data[1]) << 8) |
                           (static_cast<uint32_t>(bmdt->data[2]) << 16);
        armor.bmdtFlags = bmdtVal;
        armor.bipedModelID = bmdtVal & 0xffffu;
        const uint8_t generalFlags = bmdt->data[2];
        armor.armorType = (generalFlags & 0x80) ? 1 : 0;  // 0x80 = heavy armour
    }

    // DATA: 14 bytes — u16 armour (x100), u32 value, u32 health, float weight.
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 14) {
        const uint8_t* d = data->data.data();
        armor.armorRating = static_cast<float>(d[0] | (d[1] << 8)) / 100.0f;
        armor.value = d[2] | (d[3] << 8) | (d[4] << 16) | (static_cast<uint32_t>(d[5]) << 24);
        armor.health = static_cast<int32_t>(
            d[6] | (d[7] << 8) | (d[8] << 16) | (static_cast<uint32_t>(d[9]) << 24));
        std::memcpy(&armor.weight, d + 10, 4);
    }

    // ENAM: enchantment FormID
    auto* enam = rec.findSubRecord("ENAM");
    if (enam && enam->size() >= 4) {
        armor.enchantmentID = readU32(enam->data.data());
    }

    // SCRI / ANAM: script FormID and enchantment charge points.
    armor.scriptID = rec.getFormID("SCRI");
    if (auto* anam = rec.findSubRecord("ANAM"); anam && anam->size() >= 2) {
        armor.enchantmentPoints = static_cast<uint16_t>(anam->data[0] | (anam->data[1] << 8));
    }

    // Record flag 0x400 is the CS "Quest Item" checkbox (UESP: Record Flags).
    armor.questItem = (rec.flags & 0x400) != 0;

    // Icons: male ICON, female ICO2. Both are plain paths.
    armor.iconPath = rec.getString("ICON");
    armor.iconPath2 = rec.getString("ICO2");

    // Alternate models: MOD2 male world, MOD3 female biped, MOD4 female world.
    armor.worldModelPath = rec.getString("MOD2");
    armor.femaleModelPath = rec.getString("MOD3");
    armor.femaleWorldModelPath = rec.getString("MOD4");

    // *B: always 4 bytes. UESP calls the purpose unknown, but the stored bits
    // read as float radii (0x41684DFC = 14.52), so they are taken as floats.
    auto readFloat4 = [&rec](const char* tag, float& out, bool& present) {
        if (auto* sub = rec.findSubRecord(tag); sub && sub->size() >= 4) {
            std::memcpy(&out, sub->data.data(), 4);
            present = true;
        }
    };
    readFloat4("MODB", armor.boundRadius, armor.hasBoundRadius);
    readFloat4("MO2B", armor.worldBoundRadius, armor.hasWorldBoundRadius);
    readFloat4("MO3B", armor.femaleBoundRadius, armor.hasFemaleBoundRadius);
    readFloat4("MO4B", armor.femaleWorldBoundRadius, armor.hasFemaleWorldBoundRadius);

    // *T: variable size (24/48/72/...), layout unknown - keep the bytes.
    auto readRawBytes = [&rec](const char* tag, std::vector<uint8_t>& out) {
        if (auto* sub = rec.findSubRecord(tag); sub && !sub->data.empty()) {
            out = sub->data;
        }
    };
    readRawBytes("MODT", armor.modelTextures);
    readRawBytes("MO2T", armor.worldModelTextures);
    readRawBytes("MO3T", armor.femaleModelTextures);
    readRawBytes("MO4T", armor.femaleWorldModelTextures);

    m_armors.push_back(std::move(armor));
}

// ============================================================================
// Book (BOOK) decoding — skill books and regular books
// ============================================================================

void ESMFile::decodeBook(const ESMRecord& rec) {
    BookData book;
    book.formID = rec.formID;
    book.editorID = rec.getString("EDID");
    book.fullName = rec.getString("FULL");
    book.modelPath = rec.getString("MODL");
    book.description = rec.getString("DESC");
    // ICON (zstring), SCRI (4 B script FormID) and ENAM (4 B enchantment
    // FormID) are optional on BOOK; 884 / 112 / 307 of 887 records carry them.
    book.iconPath = rec.getString("ICON");
    auto* bookScri = rec.findSubRecord("SCRI");
    if (bookScri && bookScri->size() >= 4) {
        std::memcpy(&book.scriptFormID, bookScri->data.data(), 4);
    }
    auto* bookEnam = rec.findSubRecord("ENAM");
    if (bookEnam && bookEnam->size() >= 4) {
        std::memcpy(&book.enchantmentFormID, bookEnam->data.data(), 4);
    }
    auto* bookAnam = rec.findSubRecord("ANAM");
    if (bookAnam && bookAnam->size() >= 2) {
        std::memcpy(&book.enchantmentPoints, bookAnam->data.data(), 2);
    }

    // DATA (10 bytes): Flags u8 @0, Teaches s8 @1 (0xFF = none), Value u32 @2,
    // Weight f32 @6. The old code read 4 bytes at +0 as flags and 4 bytes at +4
    // as a skill FormID: +4 is actually Value's high half + Weight's low half,
    // and Teaches is at +1 (AH v881, verified on 887 records).
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 2) {
        book.flags = data->data[0];
        const int8_t teaches = static_cast<int8_t>(data->data[1]);
        book.teaches = (teaches == -1) ? -1 : teaches;
        if (data->size() >= 6) {
            std::memcpy(&book.value, data->data.data() + 2, 4);
        }
        if (data->size() >= 10) {
            std::memcpy(&book.weight, data->data.data() + 6, 4);
        }
    }

    m_books.push_back(std::move(book));
}

// ============================================================================
// Faction (FACT) decoding
// ============================================================================

void ESMFile::decodeFaction(const ESMRecord& rec) {
    FactionData faction;
    faction.formID = rec.formID;
    faction.editorID = rec.getString("EDID");
    faction.fullName = rec.getString("FULL");

    // DATA: 1 B flags.
    if (auto* data = rec.findSubRecord("DATA"); data && data->size() >= 1) {
        faction.flags = data->data[0];
    }

    // CNAM: 4 B float crime gold multiplier.
    if (auto* cnam = rec.findSubRecord("CNAM"); cnam && cnam->size() >= 4) {
        faction.crimeGoldMultiplier = readF32(cnam->data.data());
    }

    // Ranks: RNAM(s32 rank#) then optional MNAM/FNAM/INAM strings.
    auto subString = [](const SubRecord& s) {
        size_t len = 0;
        while (len < s.data.size() && s.data[len] != 0) len++;
        return std::string(reinterpret_cast<const char*>(s.data.data()), len);
    };
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "RNAM", 4) == 0) {
            FactionRank rank;
            if (sub.size() >= 4) rank.rankNumber = readI32(sub.data.data());
            faction.ranks.push_back(rank);
        } else if (faction.ranks.empty()) {
            continue;
        } else if (std::memcmp(sub.tag, "MNAM", 4) == 0) {
            faction.ranks.back().maleName = subString(sub);
        } else if (std::memcmp(sub.tag, "FNAM", 4) == 0) {
            faction.ranks.back().femaleName = subString(sub);
        } else if (std::memcmp(sub.tag, "INAM", 4) == 0) {
            faction.ranks.back().insignia = subString(sub);
        }
    }

    // XNAM: 8 B faction relations (target FormID + modifier s32).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "XNAM", 4) == 0 && sub.size() >= 8) {
            FactionRelation rel;
            rel.factionFormID = readU32(sub.data.data());
            rel.modifier = readI32(sub.data.data() + 4);
            faction.relations.push_back(rel);
        }
    }

    m_factions.push_back(std::move(faction));
}

// ============================================================================
// Race (RACE) decoding
// ============================================================================

void ESMFile::decodeRace(const ESMRecord& rec) {
    RaceData race;
    race.formID = rec.formID;
    race.editorID = rec.getString("EDID");
    race.fullName = rec.getString("FULL");
    race.description = rec.getString("DESC");

    // RACE face/body parts: NAM0 head[9] -> NAM1 -> MNAM male body[5] ->
    // FNAM female body[5]. MNAM/FNAM are 0-byte section markers (never model
    // paths). Each part is INDX + MODL + MODB + ICON (head and body MODL may
    // appear once before the INDX list in a body section). Head INDX 0..8
    // index FaceGen parts; body INDX 0..4 index global biped slots
    // {2,3,4,5,15}. The body MODL is the only one stored per sex; its
    // non-emptiness is the original's beast test (FUN_0052bdb0).
    {
        auto subZString = [](const SubRecord& sub) {
            size_t len = 0;
            while (len < sub.data.size() && sub.data[len] != 0) ++len;
            return std::string(reinterpret_cast<const char*>(sub.data.data()), len);
        };
        enum class Section { None, Head, MaleBody, FemaleBody };
        Section section = Section::None;
        int currentSlot = -1;
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "NAM0", 4) == 0) {
                section = Section::Head;
                currentSlot = -1;
            } else if (std::memcmp(sub.tag, "NAM1", 4) == 0) {
                section = Section::None;
                currentSlot = -1;
            } else if (std::memcmp(sub.tag, "MNAM", 4) == 0) {
                section = Section::MaleBody;
                currentSlot = -1;
            } else if (std::memcmp(sub.tag, "FNAM", 4) == 0) {
                section = Section::FemaleBody;
                currentSlot = -1;
            } else if (std::memcmp(sub.tag, "INDX", 4) == 0 && sub.size() >= 4 &&
                       section != Section::None) {
                const uint32_t idx = readU32(sub.data.data());
                currentSlot = -1;
                if (section == Section::Head && idx < RaceData::kHeadPartCount) {
                    currentSlot = static_cast<int>(idx);
                    auto& part = race.headParts[idx];
                    part.indx = idx;
                    part.present = true;
                } else if (section == Section::MaleBody && idx < RaceData::kBodyPartCount) {
                    currentSlot = static_cast<int>(idx);
                    auto& part = race.maleBodyParts[idx];
                    part.indx = idx;
                    part.present = true;
                } else if (section == Section::FemaleBody && idx < RaceData::kBodyPartCount) {
                    currentSlot = static_cast<int>(idx);
                    auto& part = race.femaleBodyParts[idx];
                    part.indx = idx;
                    part.present = true;
                }
            } else if (std::memcmp(sub.tag, "MODL", 4) == 0 &&
                       section != Section::None) {
                const std::string path = subZString(sub);
                if (path.empty()) continue;
                if (section == Section::Head) {
                    if (currentSlot >= 0) race.headParts[currentSlot].modelPath = path;
                } else if (section == Section::MaleBody) {
                    if (currentSlot >= 0) race.maleBodyParts[currentSlot].modelPath = path;
                    else race.maleModelPath = path;
                } else if (section == Section::FemaleBody) {
                    if (currentSlot >= 0) race.femaleBodyParts[currentSlot].modelPath = path;
                    else race.femaleModelPath = path;
                }
            } else if (std::memcmp(sub.tag, "ICON", 4) == 0 &&
                       section != Section::None && currentSlot >= 0) {
                const std::string path = subZString(sub);
                if (path.empty()) continue;
                if (section == Section::Head) {
                    race.headParts[currentSlot].iconPath = path;
                } else if (section == Section::MaleBody) {
                    race.maleBodyParts[currentSlot].iconPath = path;
                } else if (section == Section::FemaleBody) {
                    race.femaleBodyParts[currentSlot].iconPath = path;
                }
            } else if (std::memcmp(sub.tag, "MODB", 4) == 0 &&
                       section != Section::None && currentSlot >= 0 && sub.size() >= 4) {
                const float radius = readF32(sub.data.data());
                if (section == Section::Head) {
                    race.headParts[currentSlot].boundRadius = radius;
                } else if (section == Section::MaleBody) {
                    race.maleBodyParts[currentSlot].boundRadius = radius;
                } else if (section == Section::FemaleBody) {
                    race.femaleBodyParts[currentSlot].boundRadius = radius;
                }
            }
        }
    }

    // Spells: SPLO subrecords
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "SPLO", 4) == 0 && sub.size() >= 4) {
            uint32_t spellID;
            std::memcpy(&spellID, sub.data.data(), 4);
            race.spellFormIDs.push_back(spellID);
        }
    }

    // HNAM / ENAM (RE v638): the race's hair / eye form IDs, each a 4-byte
    // array. The per-gender counts are NOT derived here - the accept/reject
    // flags live on the HAIR/EYES records - so the manager's post-load pass
    // resolves them (resolveRaceAppearanceCounts).
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "HNAM", 4) == 0) {
            for (size_t off = 0; off + 4 <= sub.data.size(); off += 4) {
                uint32_t id;
                std::memcpy(&id, sub.data.data() + off, 4);
                race.hairFormIDs.push_back(id);
            }
        } else if (std::memcmp(sub.tag, "ENAM", 4) == 0) {
            for (size_t off = 0; off + 4 <= sub.data.size(); off += 4) {
                uint32_t id;
                std::memcpy(&id, sub.data.data() + off, 4);
                race.eyeFormIDs.push_back(id);
            }
        }
    }

    // VNAM (8 B): Voice Male/Female FormIDs (5/15 real records; 0 = none).
    // The fields existed on RaceData but were never filled.
    if (auto* vnam = rec.findSubRecord("VNAM"); vnam && vnam->size() >= 8) {
        race.maleVoiceFormID = readU32(vnam->data.data());
        race.femaleVoiceFormID = readU32(vnam->data.data() + 4);
    }

    // DNAM (8 B): Default Hair Male/Female HAIR FormIDs (12/15 records).
    if (auto* dnam = rec.findSubRecord("DNAM"); dnam && dnam->size() >= 8) {
        race.defaultHairMaleFormID = readU32(dnam->data.data());
        race.defaultHairFemaleFormID = readU32(dnam->data.data() + 4);
    }

    // CNAM (1 B): Default Hair Color (15/15 records).
    if (auto* cnam = rec.findSubRecord("CNAM"); cnam && cnam->size() >= 1) {
        race.defaultHairColor = cnam->data[0];
    }

    // PNAM (4 B float): FaceGen main clamp (7/15 records).
    if (auto* pnam = rec.findSubRecord("PNAM"); pnam && pnam->size() >= 4) {
        race.facegenMainClamp = readF32(pnam->data.data());
    }

    // UNAM (4 B float): FaceGen face clamp (7/15 records).
    if (auto* unam = rec.findSubRecord("UNAM"); unam && unam->size() >= 4) {
        race.facegenFaceClamp = readF32(unam->data.data());
    }

    // XNAM (8 B): target race FormID + modifier s32. SNAM (2 B): raw value.
    // FGGS/FGGA/FGTS: FaceGen payloads stored as hash+prefix.
    for (const auto& sub : rec.subRecords) {
        if (std::memcmp(sub.tag, "XNAM", 4) == 0 && sub.size() >= 8) {
            FactionRelation rel;
            rel.factionFormID = readU32(sub.data.data());
            rel.modifier = readI32(sub.data.data() + 4);
            race.relations.push_back(rel);
        } else if (std::memcmp(sub.tag, "SNAM", 4) == 0 && sub.size() >= 2) {
            race.snam = readU16(sub.data.data());
        } else if (std::memcmp(sub.tag, "FGGS", 4) == 0) {
            race.faceGenGeometrySymmetric = makeFaceGenBlob(sub.data);
            race.hasFggs = copyFaceGenFloats(sub.data, race.fggs);
        } else if (std::memcmp(sub.tag, "FGGA", 4) == 0) {
            race.faceGenGeometryAsymmetric = makeFaceGenBlob(sub.data);
            race.hasFgga = copyFaceGenFloats(sub.data, race.fgga);
        } else if (std::memcmp(sub.tag, "FGTS", 4) == 0) {
            race.faceGenTextureSymmetric = makeFaceGenBlob(sub.data);
            race.hasFgts = copyFaceGenFloats(sub.data, race.fgts);
        }
    }

    // DATA subrecord (36 bytes): byte0..13 = 7 x (int8 skill AV index, int8
    // bonus) with AV 0x0C..0x20 (Armorer..Speechcraft) and 0xFF = unused slot;
    // byte14..15 reserved; byte16..31 = 4 floats (male/female height/weight);
    // byte32..35 = u32 flags, bit0 = playable. The original memcpy's the whole
    // subrecord to [TESRace+0x50], so byte32 lands at +0x70 where the race list
    // walk tests bit0 (RE v369). Layout measured against Oblivion.esm (v664).
    auto* data = rec.findSubRecord("DATA");
    if (data && data->size() >= 36) {
        for (int i = 0; i < 7; ++i) {
            const uint8_t skillAV = data->data[i * 2];
            const int8_t bonus = static_cast<int8_t>(data->data[i * 2 + 1]);
            if (skillAV == 0xFF) continue;  // unused slot
            race.skillBonuses.emplace_back(skillAV, bonus);
        }
        race.maleHeight = readF32(data->data.data() + 16);
        race.femaleHeight = readF32(data->data.data() + 20);
        race.maleWeight = readF32(data->data.data() + 24);
        race.femaleWeight = readF32(data->data.data() + 28);
        std::memcpy(&race.flags, data->data.data() + 32, 4);
    }

    // ATTR (16 bytes) = 8 male u8 then 8 female u8, in AV order Strength..
    // Luck (V-664-2: measured against Oblivion.esm on 2026-11-27; all 15
    // records are exactly 16 bytes, and UESP's per-race M/F table matches byte
    // for byte). A subrecord shorter than 16 bytes is corrupt, so the whole
    // ATTR is ignored (both sexes stay 0) rather than partially filled - a
    // partial fill would leave a real-looking male half with a zero female
    // half. A longer subrecord reads the first 16 bytes and drops the rest.
    // startingHealth stays 0: its source is V-664-3 (level-1 health is
    // 2 x Endurance) and belongs to the caller, not the decoder. Callers use
    // RaceData::startingHealthFor(female) (2 x the sex's ATTR Endurance).
    auto* attr = rec.findSubRecord("ATTR");
    if (attr && attr->size() >= 16) {
        for (int i = 0; i < RaceData::kAttrCount; ++i) {
            race.attrMale[i] = attr->data[i];
            race.attrFemale[i] = attr->data[RaceData::kAttrCount + i];
        }
        race.hasAttr = true;
    }

    m_races.push_back(std::move(race));
}

// ============================================================================
// Class (CLAS) decoding
// ============================================================================

void ESMFile::decodeClass(const ESMRecord& rec) {
    ClassData clas;
    clas.formID = rec.formID;
    clas.editorID = rec.getString("EDID");
    clas.fullName = rec.getString("FULL");
    clas.description = rec.getString("DESC");

    // DATA is 0x34 bytes (v261_clas_service_flags.md field table; the 48-byte
    // variants in the wild only drop the trailing trainer/max bytes):
    //   +0x00 u32 primary attribute 1 (attribute enum 0..7)
    //   +0x04 u32 primary attribute 2 (0..7, must differ from attribute 1)
    //   +0x08 u32 unread by the original engine
    //   +0x0C 7 x u32 class skills, stored as skill ids 0x0C..0x20
    //   +0x28 u8  flags: bit0 autocalcs, bit1 guard (the 4-byte slot has only
    //              values 0/1/2 and bytes +0x29..+0x2B are 0 in all 111 records)
    //   +0x2C u32 buys/sells and services mask (0x3D9F, 0x20483, ...)
    //   +0x30 s8  trainer skill index (skill id = value + 0x0C)
    //   +0x31 u8  maximum training level
    // CLAS carries no PRAT subrecord - its subrecords are EDID/FULL/DESC/ICON/
    // DATA only - so the primary attributes have to come from here.
    // The original copies min(DATA size, 0x34) bytes into the zero-initialised
    // form+0x38 (FUN_0046BDA0), so a short DATA still fills the fields it
    // covers; every read below is guarded the same way instead of dropping the
    // whole payload.
    auto* data = rec.findSubRecord("DATA");
    const size_t dataSize = data ? data->size() : 0;
    auto readU32 = [&](size_t offset) {
        uint32_t value = 0;
        std::memcpy(&value, data->data.data() + offset, 4);
        return value;
    };
    if (dataSize >= 0x04) clas.primaryAttribute1 = readU32(0x00);
    if (dataSize >= 0x08) clas.primaryAttribute2 = readU32(0x04);
    for (int i = 0; i < 7; ++i) {
        const size_t offset = 0x0C + static_cast<size_t>(i) * 4;
        if (dataSize < offset + 4) break;
        // The setter (FUN_0051C0F0) rejects anything outside the 0x0C..0x20
        // skill window, so an out-of-range id leaves the slot at its zero
        // default rather than turning into a different skill.
        const uint32_t skillID = readU32(offset);
        if (skillID >= 0x0C && skillID <= 0x20) {
            clas.majorSkills[i] = static_cast<uint8_t>(skillID);
        }
    }
    if (dataSize >= 0x29) clas.flags = data->data[0x28];
    if (dataSize >= 0x30) clas.services = readU32(0x2C);
    if (dataSize >= 0x31) clas.teaches = static_cast<int8_t>(data->data[0x30]);
    if (dataSize >= 0x32) clas.maxTrainingLevel = data->data[0x31];

    m_classes.push_back(std::move(clas));
}

    // ============================================================================
    // Clothing (CLOT) decoding
    // ============================================================================

    void ESMFile::decodeClothing(const ESMRecord& rec) {
        ClothingData cloth;
        cloth.formID = rec.formID;
        cloth.editorID = rec.getString("EDID");
        cloth.fullName = rec.getString("FULL");
        cloth.modelPath = rec.getString("MODL");

        // DATA: value (u32 @0) + weight (f32 @4)
        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 8) {
            std::memcpy(&cloth.value, data->data.data(), 4);
            std::memcpy(&cloth.weight, data->data.data() + 4, 4);
        }

        // BMDT: u16 biped flags + u8 general flags + 1 pad; byte 3 is
        // uninitialized in shipped data (e.g. 0xCD), so only 3 bytes are kept.
        auto* bmdt = rec.findSubRecord("BMDT");
        if (bmdt && bmdt->size() >= 3) {
            cloth.bmdtFlags = bmdt->data[0] |
                              (static_cast<uint32_t>(bmdt->data[1]) << 8) |
                              (static_cast<uint32_t>(bmdt->data[2]) << 16);
        }

        // ENAM: enchantment; ANAM: enchantment points (8 records, u16).
        auto* enam = rec.findSubRecord("ENAM");
        if (enam && enam->size() >= 4) {
            std::memcpy(&cloth.enchantmentID, enam->data.data(), 4);
        }
        if (auto* anam = rec.findSubRecord("ANAM"); anam && anam->size() >= 2) {
            cloth.enchantmentPoints =
                static_cast<uint16_t>(anam->data[0] | (anam->data[1] << 8));
        }

        cloth.scriptID = rec.getFormID("SCRI");

        // Icons: male ICON, female ICO2.
        cloth.iconPath = rec.getString("ICON");
        cloth.iconPath2 = rec.getString("ICO2");

        // Alternate models: MOD2 male world, MOD3 female biped, MOD4 female world.
        cloth.worldModelPath = rec.getString("MOD2");
        cloth.femaleModelPath = rec.getString("MOD3");
        cloth.femaleWorldModelPath = rec.getString("MOD4");

        // *B: 4-byte float bound radii (same convention as ARMO).
        auto readFloat4 = [&rec](const char* tag, float& out, bool& present) {
            if (auto* sub = rec.findSubRecord(tag); sub && sub->size() >= 4) {
                std::memcpy(&out, sub->data.data(), 4);
                present = true;
            }
        };
        readFloat4("MODB", cloth.boundRadius, cloth.hasBoundRadius);
        readFloat4("MO2B", cloth.worldBoundRadius, cloth.hasWorldBoundRadius);
        readFloat4("MO3B", cloth.femaleBoundRadius, cloth.hasFemaleBoundRadius);
        readFloat4("MO4B", cloth.femaleWorldBoundRadius, cloth.hasFemaleWorldBoundRadius);

        // *T: variable-size texture hashes; layout unknown, keep raw bytes.
        auto readRawBytes = [&rec](const char* tag, std::vector<uint8_t>& out) {
            if (auto* sub = rec.findSubRecord(tag); sub && !sub->data.empty()) {
                out = sub->data;
            }
        };
        readRawBytes("MODT", cloth.modelTextures);
        readRawBytes("MO2T", cloth.worldModelTextures);
        readRawBytes("MO3T", cloth.femaleModelTextures);
        readRawBytes("MO4T", cloth.femaleWorldModelTextures);

        m_clothing.push_back(std::move(cloth));
    }

    // ============================================================================
    // Ingredient (INGR) decoding
    // ============================================================================

    void ESMFile::decodeIngredient(const ESMRecord& rec) {
        IngredientData ingr;
        ingr.formID = rec.formID;
        ingr.editorID = rec.getString("EDID");
        ingr.fullName = rec.getString("FULL");
        ingr.modelPath = rec.getString("MODL");
        ingr.iconPath = rec.getString("ICON");
        ingr.scriptFormID = rec.getFormID("SCRI");

        // DATA: weight only (4 bytes float). Value lives in ENIT.
        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 4) {
            std::memcpy(&ingr.weight, data->data.data(), 4);
        }
        auto* enit = rec.findSubRecord("ENIT");
        if (enit && enit->size() >= 4) {
            ingr.value = readI32(enit->data.data());
        }
        if (enit && enit->size() >= 5) {
            ingr.enitFlags = enit->data[4];
        }

        // SCIT (script effect): at most one per record (5/173).
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SCIT", 4) == 0) {
                ingr.hasScriptEffect = true;
                if (sub.size() >= 4) std::memcpy(&ingr.scriptEffectFormID, sub.data.data(), 4);
                if (sub.size() >= 8) ingr.scriptEffectSchool = readU32(sub.data.data() + 4);
                if (sub.size() >= 12) {
                    ingr.scriptEffectCode =
                        std::string(reinterpret_cast<const char*>(sub.data.data() + 8), 4);
                }
                if (sub.size() >= 13) ingr.scriptEffectHostile = sub.data[12];
                break;
            }
        }

        // Effects: EFID (4-char MGEF editorID code) + EFIT pairs.
        // IRQD/IRQF are kept as a fallback for plugin variants.
        for (size_t i = 0; i < rec.subRecords.size(); i++) {
            const auto& sub = rec.subRecords[i];
            if (std::memcmp(sub.tag, "EFID", 4) == 0 && sub.size() >= 4) {
                ingr.effectCodes.push_back(efidCode(sub.data.data()));
                ingr.effectFormIDs.push_back(0);  // resolved later
                float mag = 0;
                uint32_t area = 0, dur = 0, actorValue = 0;
                if (i + 1 < rec.subRecords.size() &&
                    std::memcmp(rec.subRecords[i + 1].tag, "EFIT", 4) == 0 &&
                    rec.subRecords[i + 1].size() >= 24) {
                    mag = readFloatOrInt(rec.subRecords[i + 1].data.data() + 4);
                    area = readU32(rec.subRecords[i + 1].data.data() + 8);
                    dur = readU32(rec.subRecords[i + 1].data.data() + 12);
                    actorValue = readU32(rec.subRecords[i + 1].data.data() + 20);
                }
                ingr.effectMagnitudes.push_back(mag);
                ingr.effectAreas.push_back(area);
                ingr.effectDurations.push_back(dur);
                ingr.effectActorValues.push_back(actorValue);
            } else if (std::memcmp(sub.tag, "IRQD", 4) == 0 && sub.size() >= 4) {
                ingr.effectFormIDs.push_back(readU32(sub.data.data()));
                ingr.effectCodes.push_back(std::string());
                float mag = 0;
                if (i + 1 < rec.subRecords.size() && std::memcmp(rec.subRecords[i + 1].tag, "IRQF", 4) == 0 && rec.subRecords[i + 1].size() >= 4) {
                    mag = readFloatOrInt(rec.subRecords[i + 1].data.data());
                }
                ingr.effectMagnitudes.push_back(mag);
                ingr.effectAreas.push_back(0);
                ingr.effectDurations.push_back(0);
                ingr.effectActorValues.push_back(0);
            }
        }

        m_ingredients.push_back(std::move(ingr));
    }

    // ============================================================================
    // Alchemy Potion (ALCH) decoding
    // ============================================================================

    void ESMFile::decodeAlchemy(const ESMRecord& rec) {
        AlchemyData alch;
        alch.formID = rec.formID;
        alch.editorID = rec.getString("EDID");
        alch.fullName = rec.getString("FULL");
        alch.modelPath = rec.getString("MODL");
        alch.iconPath = rec.getString("ICON");
        alch.scriptFormID = rec.getFormID("SCRI");

        // DATA: weight only (4 bytes float). Value lives in ENIT.
        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 4) {
            std::memcpy(&alch.weight, data->data.data(), 4);
        }
        auto* enit = rec.findSubRecord("ENIT");
        if (enit && enit->size() >= 4) {
            alch.value = readI32(enit->data.data());
        }
        if (enit && enit->size() >= 5) {
            alch.enitFlags = enit->data[4];
        }

        // SCIT (script effect): at most one per record (9/253).
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SCIT", 4) == 0) {
                alch.hasScriptEffect = true;
                if (sub.size() >= 4) std::memcpy(&alch.scriptEffectFormID, sub.data.data(), 4);
                if (sub.size() >= 8) alch.scriptEffectSchool = readU32(sub.data.data() + 4);
                if (sub.size() >= 12) {
                    alch.scriptEffectCode =
                        std::string(reinterpret_cast<const char*>(sub.data.data() + 8), 4);
                }
                if (sub.size() >= 13) alch.scriptEffectHostile = sub.data[12];
                break;
            }
        }

        // Effects use EFID + EFIT pairs (same as SPEL). EFID holds the
        // 4-character MGEF editorID code rather than a formID.
        for (size_t i = 0; i < rec.subRecords.size(); i++) {
            const auto& sub = rec.subRecords[i];
            if (std::memcmp(sub.tag, "EFID", 4) == 0 && sub.size() >= 4) {
                alch.effectCodes.push_back(efidCode(sub.data.data()));
                alch.effectFormIDs.push_back(0);  // resolved later

                // EFIT is the next sub-record: code(4) mag(4) area(4) duration(4) unused(4) actorValue(4)
                if (i + 1 < rec.subRecords.size() && std::memcmp(rec.subRecords[i + 1].tag, "EFIT", 4) == 0 && rec.subRecords[i + 1].size() >= 24) {
                    const auto& efit = rec.subRecords[i + 1];
                    alch.effectMagnitudes.push_back(readFloatOrInt(efit.data.data() + 4));
                    alch.effectAreas.push_back(readU32(efit.data.data() + 8));
                    alch.effectDurations.push_back(readU32(efit.data.data() + 12));
                    alch.effectActorValues.push_back(readU32(efit.data.data() + 20));
                }
            }
        }

        m_alchemy.push_back(std::move(alch));
    }

    // ============================================================================
    // Misc Item (MISC) decoding
    // ============================================================================

    void ESMFile::decodeMiscItem(const ESMRecord& rec) {
        MiscItemData misc;
        misc.formID = rec.formID;
        misc.editorID = rec.getString("EDID");
        misc.fullName = rec.getString("FULL");
        misc.modelPath = rec.getString("MODL");
        misc.iconPath = rec.getString("ICON");
        misc.scriptFormID = rec.getFormID("SCRI");

        // DATA: value (u32 @0) + weight (f32 @4) in all 407 records.
        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 8) {
            std::memcpy(&misc.value, data->data.data(), 4);
            std::memcpy(&misc.weight, data->data.data() + 4, 4);
        }

        m_miscItems.push_back(std::move(misc));
    }

    // ============================================================================
    // Road/PathGrid (ROAD) decoding
    // ============================================================================

    void ESMFile::decodeRoad(const ESMRecord& rec) {
        RoadData road;
        road.formID = rec.formID;
        // LAND/PGRD/ROAD records carry no cell FormID of their own; the owning
        // cell comes from the enclosing cell-children GRUP.
        road.cellFormID = rec.parentFormID != 0 ? rec.parentFormID : rec.getFormID("XLCN");

        // PGRP: 16 bytes per point (x, y, z floats followed by a uint32)
        auto* pgrp = rec.findSubRecord("PGRP");
        if (pgrp && pgrp->size() >= 16) {
            int numNodes = static_cast<int>(pgrp->size() / 16);
            road.nodes.reserve(numNodes);
            for (int i = 0; i < numNodes && (i + 1) * 16 <= pgrp->size(); i++) {
                glm::vec3 node;
                std::memcpy(&node, pgrp->data.data() + i * 16, 12);
                road.nodes.push_back(node);
            }
        }

        // PGRR (ROAD): array of 12 B vec3 connection points, not u16 index
        // pairs (that is PGRD's PGRR).
        auto* pgrr = rec.findSubRecord("PGRR");
        if (pgrr && pgrr->size() >= 12) {
            const size_t numPoints = pgrr->size() / 12;
            road.connectionPoints.reserve(numPoints);
            for (size_t i = 0; i < numPoints; i++) {
                glm::vec3 pt;
                std::memcpy(&pt, pgrr->data.data() + i * 12, 12);
                road.connectionPoints.push_back(pt);
            }
        }
        m_roads.push_back(std::move(road));
    }

    void ESMFile::decodeScript(const ESMRecord& rec) {
        script::ScriptData script;
        script.formID = rec.formID;

        // EDID: editor ID (script name)
        script.editorID = rec.getString("EDID");

        // SCHR: script header (20 bytes). Field offsets measured against the
        // real Oblivion.esm over all 2,393 SCPT records:
        //   +0  uint32_t unused          (0 in 2393/2393)
        //   +4  uint32_t refCount
        //   +8  uint32_t compiledLength  (equals the SCDA length in 2393/2393)
        //   +12 uint32_t lastVarIndex
        //   +16 uint32_t scriptType      (0=Object, 1=Quest, 256=Magic)
        auto* schr = rec.findSubRecord("SCHR");
        if (schr && schr->size() >= 20) {
            const uint8_t* data = schr->data.data();
            uint32_t refCount, compiledLength, lastVarIndex, scriptTypeRaw;
            std::memcpy(&refCount, data + 4, 4);
            std::memcpy(&compiledLength, data + 8, 4);
            std::memcpy(&lastVarIndex, data + 12, 4);
            std::memcpy(&scriptTypeRaw, data + 16, 4);

            // The type values are not contiguous: magic effect scripts use 0x100.
            script::ScriptType scriptType = script::ScriptType::Object;
            if (scriptTypeRaw == 1) {
                scriptType = script::ScriptType::Quest;
            } else if (scriptTypeRaw == 256) {
                scriptType = script::ScriptType::Magic;
            }

            script.scriptType = scriptType;
            script.refCount = refCount;
            script.compiledLength = compiledLength;
            script.lastVarIndex = lastVarIndex;

            }

        // SCDA: compiled bytecode. Long scripts are split across several SCDA
        // subrecords, so every chunk is concatenated in record order.
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SCDA", 4) == 0 && !sub.data.empty()) {
                script.bytecode.insert(script.bytecode.end(),
                                       sub.data.begin(), sub.data.end());
            }
        }

        // SCTX: script source text (optional, for debugging)
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SCTX", 4) == 0 && !sub.data.empty()) {
                script.source.append(
                    reinterpret_cast<const char*>(sub.data.data()), sub.data.size());
            }
        }

        // SLSD: variable data (24 bytes). Measured on Oblivion.esm: only two bytes
        // carry information - the u32 index at +0 and a coarse type marker at +16
        // (1 for every short/long variable, 0 for every float/ref one). Bytes 4..7
        // are non-zero in 277 of the 7,266 subrecords but hold stale ASCII and
        // offset fragments there rather than a type or a default value, so nothing
        // else in the record is read.
        // SCVR: variable name (null-terminated string), stored as an SLSD/SCVR pair
        //
        // The exact type comes from the SCTX declarations: the declared name matches
        // the SCVR name for every one of the 7,266 variables (short+long 5,089 /
        // float 1,170 / ref 996 / int 11), so the type is parsed rather than guessed.
        std::unordered_map<std::string, script::ScriptValue::Type> declaredTypes;
        {
            std::istringstream source(script.source);
            std::string line;
            while (std::getline(source, line)) {
                size_t comment = line.find(';');
                if (comment != std::string::npos) {
                    line.erase(comment);
                }
                std::istringstream tokens(line);
                std::string keyword;
                std::string name;
                if (!(tokens >> keyword >> name)) {
                    continue;
                }
                for (char& c : keyword) {
                    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                }
                for (char& c : name) {
                    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                }
                if (keyword == "short" || keyword == "long" || keyword == "int") {
                    declaredTypes[name] = script::ScriptValue::Type::Integer;
                } else if (keyword == "float") {
                    declaredTypes[name] = script::ScriptValue::Type::Float;
                } else if (keyword == "ref") {
                    declaredTypes[name] = script::ScriptValue::Type::Ref;
                }
            }
        }

        // SCRV: the indices of the reference-typed variables - 996 across the ESM,
        // every one of them a `ref` declaration. Collected before the pairs so that
        // a name the source does not declare can still be classified.
        std::vector<uint32_t> referenceVariables;
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SCRV", 4) == 0 && sub.size() >= 4) {
                referenceVariables.push_back(readU32(sub.data.data()));
            }
        }

        for (size_t i = 0; i < rec.subRecords.size(); ++i) {
            const auto& sub = rec.subRecords[i];
            if (std::memcmp(sub.tag, "SLSD", 4) == 0 && sub.size() >= 4) {
                script::ScriptVariable var;
                const uint8_t* data = sub.data.data();
                uint32_t index;
                std::memcpy(&index, data, 4);

                var.index = index;

                // Next subrecord should be SCVR with the variable name
                if (i + 1 < rec.subRecords.size()) {
                    const auto& next = rec.subRecords[i + 1];
                    if (std::memcmp(next.tag, "SCVR", 4) == 0 && !next.data.empty()) {
                        var.name = std::string(
                            reinterpret_cast<const char*>(next.data.data()),
                            next.data.size());
                        // Remove null terminator if present
                        if (!var.name.empty() && var.name.back() == '\0') {
                            var.name.pop_back();
                        }
                    }
                }

                std::string key = var.name;
                for (char& c : key) {
                    c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
                }
                auto declared = declaredTypes.find(key);
                if (declared != declaredTypes.end()) {
                    var.type = declared->second;
                } else if (std::find(referenceVariables.begin(), referenceVariables.end(),
                                    index) != referenceVariables.end()) {
                    var.type = script::ScriptValue::Type::Ref;
                } else if (sub.size() > 16 && data[16] != 0) {
                    var.type = script::ScriptValue::Type::Integer;
                } else {
                    var.type = script::ScriptValue::Type::Float;
                }

                script.variables.push_back(std::move(var));
            }
        }

        // The variable count is not stored in SCHR: derive it from the decoded pairs
                script.varCount = static_cast<uint32_t>(script.variables.size());

                // SCRO: object references (4 bytes each - FormID)
        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SCRO", 4) == 0 && sub.size() >= 4) {
                uint32_t refFormID;
                std::memcpy(&refFormID, sub.data.data(), 4);
                script.references.push_back(refFormID);
            }
        }

        m_scripts.push_back(std::move(script));
    }

    // ============================================================================
    // Phase 64 — decoders for the remaining Oblivion record types
    // ============================================================================

    void ESMFile::decodeGameSetting(const ESMRecord& rec) {
        GameSettingData gmst;
        gmst.formID = rec.formID;
        gmst.editorID = rec.getString("EDID");
        gmst.valueType = gmst.editorID.empty() ? 's' : gmst.editorID[0];

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() > 0) {
            if (gmst.valueType == 's') {
                gmst.stringValue = rec.getString("DATA");
            } else if (data->size() >= 4) {
                // GMST DATA holds one value whose type follows the EDID prefix.
                // 31 'i' records exist in Oblivion.esm (RE V60); reading their
                // int32 bits as float would yield garbage (e.g. 15 -> 2.1e-44).
                if (gmst.valueType == 'i' || gmst.valueType == 'u') {
                    gmst.numericValue = static_cast<float>(readI32(data->data.data()));
                } else {
                    gmst.numericValue = readF32(data->data.data());
                }
            }
        }

        m_gameSettings.push_back(std::move(gmst));
    }

    void ESMFile::decodeGlobalVariable(const ESMRecord& rec) {
        GlobalVariableData glob;
        glob.formID = rec.formID;
        glob.editorID = rec.getString("EDID");

        auto* fnam = rec.findSubRecord("FNAM");
        if (fnam && fnam->size() >= 1) {
            glob.valueType = static_cast<char>(fnam->data[0]);
        }

        auto* fltv = rec.findSubRecord("FLTV");
        if (fltv && fltv->size() >= 4) {
            glob.value = readF32(fltv->data.data());
        }

        m_globalVariables.push_back(std::move(glob));
    }

    void ESMFile::decodeDoor(const ESMRecord& rec) {
        DoorData door;
        door.formID = rec.formID;
        door.editorID = rec.getString("EDID");
        door.fullName = rec.getString("FULL");
        door.modelPath = rec.getString("MODL");
        door.scriptFormID = rec.getFormID("SCRI");
        door.openSoundFormID = rec.getFormID("SNAM");
        door.closeSoundFormID = rec.getFormID("ANAM");
        door.loopSoundFormID = rec.getFormID("BNAM");

        auto* fnam = rec.findSubRecord("FNAM");
        if (fnam && fnam->size() >= 1) door.flags = fnam->data[0];

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "TNAM", 4) == 0 && sub.size() >= 4) {
                door.teleportDestinations.push_back(readU32(sub.data.data()));
            }
        }

        m_doors.push_back(std::move(door));
    }

    void ESMFile::decodePackage(const ESMRecord& rec) {
        AIPackageData pack;
        pack.formID = rec.formID;
        pack.editorID = rec.getString("EDID");

        // PKDT packs the package flags and the package type. Oblivion writes it
        // in two lengths: 8 bytes (flags u32 at offset 0, type at offset 4) and
        // 4 bytes (flags u16 at offset 0, type at offset 2).
        auto* pkdt = rec.findSubRecord("PKDT");
        if (pkdt && pkdt->size() >= 8) {
            pack.packageFlags = readU32(pkdt->data.data());
            pack.packageType = pkdt->data[4];
        } else if (pkdt && pkdt->size() >= 4) {
            pack.packageFlags = readU16(pkdt->data.data());
            pack.packageType = pkdt->data[2];
        }

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "PLDT", 4) == 0 && sub.size() >= 12) {
                pack.hasPldt = true;
                pack.locationType = readI32(sub.data.data());
                pack.locationFormID = readU32(sub.data.data() + 4);
                pack.locationRadius = readI32(sub.data.data() + 8);
            } else if (std::memcmp(sub.tag, "PTDT", 4) == 0 && sub.size() >= 12) {
                pack.hasPtdt = true;
                pack.targetKind = readI32(sub.data.data());
                pack.targetFormID = readU32(sub.data.data() + 4);
                pack.targetCount = readI32(sub.data.data() + 8);
            } else if (std::memcmp(sub.tag, "PSDT", 4) == 0 && sub.size() >= 8) {
                pack.hasPsdt = true;
                // xEdit PSDT: Month@0, DayOfWeek@1, Date@2, Time@3 (0xFF = any),
                // Duration u32@4 (hours, 0 = unconstrained).
                pack.scheduleMonth = sub.data[0];
                pack.scheduleDayOfWeek = sub.data[1];
                pack.scheduleDate = sub.data[2];
                pack.startHour = sub.data[3];
                pack.scheduleDuration = readU32(sub.data.data() + 4);
            } else if (std::memcmp(sub.tag, "CTDA", 4) == 0) {
                pack.conditionCount++;
                QuestCondition cond;
                if (QuestRecordParser::parseCondition(sub.data.data(), sub.size(), cond)) {
                    pack.conditions.push_back(cond);
                }
            } else if (std::memcmp(sub.tag, "CTDT", 4) == 0) {
                // Old 20 B condition form: same first-20-B layout as CTDA and
                // appended to the same condition list (0x56A7B0 accepts both).
                pack.conditionCount++;
                pack.ctdtCount++;
                QuestCondition cond;
                if (QuestRecordParser::parseCondition(sub.data.data(), sub.size(), cond)) {
                    pack.conditions.push_back(cond);
                }
            }
        }

        pack.resolved = true;
        m_packages.push_back(std::move(pack));
    }

    void ESMFile::decodePathGrid(const ESMRecord& rec) {
        PathGridData grid;
        grid.formID = rec.formID;
        grid.cellFormID = rec.parentFormID;

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 2) {
            grid.gridX = static_cast<int8_t>(data->data[0]);
            grid.gridY = static_cast<int8_t>(data->data[1]);
        }

        // PGRP: 16 bytes per point (x, y, z floats followed by a uint32)
        auto* pgrp = rec.findSubRecord("PGRP");
        if (pgrp) {
            const size_t count = pgrp->size() / 16;
            grid.points.reserve(count);
            for (size_t i = 0; i < count; i++) {
                glm::vec3 point;
                std::memcpy(&point, pgrp->data.data() + i * 16, 12);
                grid.points.push_back(point);
            }
        }

        // PGAG: one bit per point, packed into ceil(N/8) bytes
        auto* pgag = rec.findSubRecord("PGAG");
        if (pgag) {
            grid.pointFlags = pgag->data;
        }

        // PGRR: 4 bytes per edge (two uint16 point indices)
        auto* pgrr = rec.findSubRecord("PGRR");
        if (pgrr) {
            const size_t count = pgrr->size() / 4;
            grid.edges.reserve(count);
            for (size_t i = 0; i < count; i++) {
                uint16_t a = readU16(pgrr->data.data() + i * 4);
                uint16_t b = readU16(pgrr->data.data() + i * 4 + 2);
                grid.edges.push_back({a, b});
            }
        }

        auto* pgrl = rec.findSubRecord("PGRL");
        if (pgrl) {
            grid.roadData = pgrl->data;
        }

        m_pathGrids.push_back(std::move(grid));
    }

    void ESMFile::decodeIdleAnimation(const ESMRecord& rec) {
        IdleAnimationData idle;
        idle.formID = rec.formID;
        idle.editorID = rec.getString("EDID");
        idle.modelPath = rec.getString("MODL");

        auto* anam = rec.findSubRecord("ANAM");
        if (anam && anam->size() >= 1) idle.animationGroup = anam->data[0];

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 8) {
            idle.parentFormID = readU32(data->data.data());
            idle.previousFormID = readU32(data->data.data() + 4);
        }

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "CTDA", 4) == 0) idle.conditionCount++;
        }

        m_idleAnimations.push_back(std::move(idle));
    }

    void ESMFile::decodeKey(const ESMRecord& rec) {
        KeyData key;
        key.formID = rec.formID;
        key.editorID = rec.getString("EDID");
        key.fullName = rec.getString("FULL");
        key.modelPath = rec.getString("MODL");
        key.iconPath = rec.getString("ICON");
        key.scriptFormID = rec.getFormID("SCRI");

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 8) {
            key.value = readI32(data->data.data());
            key.weight = readF32(data->data.data() + 4);
        }

        m_keys.push_back(std::move(key));
    }

    void ESMFile::decodeAmmo(const ESMRecord& rec) {
        AmmoData ammo;
        ammo.formID = rec.formID;
        ammo.editorID = rec.getString("EDID");
        ammo.fullName = rec.getString("FULL");
        ammo.modelPath = rec.getString("MODL");
        ammo.iconPath = rec.getString("ICON");
        ammo.enchantmentFormID = rec.getFormID("ENAM");
        if (auto* anam = rec.findSubRecord("ANAM"); anam && anam->size() >= 2) {
            ammo.enchantmentPoints =
                static_cast<uint16_t>(anam->data[0] | (anam->data[1] << 8));
        }

        // DATA 18 B: Speed f32 @0, flag u8 @4 (+3 zero pad), Value u32 @8,
        // Weight f32 @12, Damage u16 @16.
        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 18) {
            const uint8_t* d = data->data.data();
            ammo.speed = readF32(d);
            ammo.flags = d[4];
            ammo.value = readU32(d + 8);
            ammo.weight = readF32(d + 12);
            ammo.damage = readU16(d + 16);
        }

        m_ammo.push_back(std::move(ammo));
    }

    void ESMFile::decodeSigilStone(const ESMRecord& rec) {
        SigilStoneData stone;
        stone.formID = rec.formID;
        stone.editorID = rec.getString("EDID");
        stone.fullName = rec.getString("FULL");
        stone.modelPath = rec.getString("MODL");
        stone.iconPath = rec.getString("ICON");
        stone.scriptFormID = rec.getFormID("SCRI");

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "EFID", 4) == 0 && sub.size() >= 4) {
                stone.effectCodes.push_back(efidCode(sub.data.data()));
                stone.effectFormIDs.push_back(0);
            } else if (std::memcmp(sub.tag, "EFIT", 4) == 0 && sub.size() >= 24) {
                stone.effectMagnitudes.push_back(readFloatOrInt(sub.data.data() + 4));
                stone.effectAreas.push_back(readFloatOrInt(sub.data.data() + 8));
                stone.effectDurations.push_back(readFloatOrInt(sub.data.data() + 12));
                stone.effectActorValues.push_back(readI32(sub.data.data() + 20));
            }
        }

        // DATA is 9 bytes: Uses u8 @0, Value u32 @1 (unaligned), Weight f32 @5.
        // The old reader took Value from @0 and included the Uses byte.
        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 9) {
            const uint8_t* d = data->data.data();
            stone.uses = d[0];
            stone.value = readU32(d + 1);
            stone.weight = readF32(d + 5);
        }

        m_sigilStones.push_back(std::move(stone));
    }

    void ESMFile::decodeSoulGem(const ESMRecord& rec) {
        SoulGemData gem;
        gem.formID = rec.formID;
        gem.editorID = rec.getString("EDID");
        gem.fullName = rec.getString("FULL");
        gem.modelPath = rec.getString("MODL");
        gem.iconPath = rec.getString("ICON");
        gem.scriptFormID = rec.getFormID("SCRI");

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 8) {
            // 2026-12-15 probe (SLGM 29 records): DATA 8 B = Value u32 @0
            // (0..2500), Weight f32 @4 (0.0..0.7); SOUL/SLCP u8 (29/29);
            // SCRI 3 (4 B). Matches xEdit + UESP.
            gem.value = readU32(data->data.data());
            gem.weight = readF32(data->data.data() + 4);
        }

        auto* soul = rec.findSubRecord("SOUL");
        if (soul && soul->size() >= 1) gem.currentSoul = soul->data[0];

        auto* slcp = rec.findSubRecord("SLCP");
        if (slcp && slcp->size() >= 1) gem.soulCapacity = slcp->data[0];

        m_soulGems.push_back(std::move(gem));
    }

    void ESMFile::decodeFurniture(const ESMRecord& rec) {
        FurnitureData furn;
        furn.formID = rec.formID;
        furn.editorID = rec.getString("EDID");
        furn.fullName = rec.getString("FULL");
        furn.modelPath = rec.getString("MODL");

        auto* mnam = rec.findSubRecord("MNAM");
        if (mnam && mnam->size() >= 4) {
            furn.rawMnam = readI32(mnam->data.data());
            furn.furnitureType = mnam->data[0];
        }

        m_furniture.push_back(std::move(furn));
    }

    void ESMFile::decodeLandscapeTexture(const ESMRecord& rec) {
        LandscapeTextureData ltex;
        ltex.formID = rec.formID;
        ltex.editorID = rec.getString("EDID");

        // LTEX ICON stores a path relative to "textures\landscape\" and omits that
        // root (e.g. "TerrainHDGrass01SU.dds", "Dementia\DementiaMoss01.dds").
        // BSA lookups need the full stored path, so normalize it here.
        std::string icon = rec.getString("ICON");
        for (char& ch : icon) {
            if (ch == '/') ch = '\\';
        }
        if (!icon.empty() && !startsWithNoCase(icon, "textures\\")) {
            icon = "textures\\landscape\\" + icon;
        }
        ltex.iconPath = icon;

        auto* hnam = rec.findSubRecord("HNAM");
        if (hnam && hnam->size() >= 3) {
            ltex.hnam[0] = hnam->data[0];
            ltex.hnam[1] = hnam->data[1];
            ltex.hnam[2] = hnam->data[2];
            ltex.materialType = hnam->data[0];
            ltex.friction = hnam->data[1];
            ltex.restitution = hnam->data[2];
        }

        auto* snam = rec.findSubRecord("SNAM");
        if (snam && snam->size() >= 1) ltex.specularExponent = snam->data[0];

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "GNAM", 4) == 0) {
                for (size_t o = 0; o + 4 <= sub.size(); o += 4) {
                    ltex.grassFormIDs.push_back(readU32(sub.data.data() + o));
                }
            }
        }

        m_landscapeTextures.push_back(std::move(ltex));
    }

    void ESMFile::decodeGrass(const ESMRecord& rec) {
        GrassData grass;
        grass.formID = rec.formID;
        grass.editorID = rec.getString("EDID");
        grass.modelPath = rec.getString("MODL");

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 32) {
            grass.density = data->data[0];
            grass.minSlope = data->data[1];
            grass.maxSlope = data->data[2];
            grass.unitFromWaterAmount = readU16(data->data.data() + 4);
            grass.unitFromWaterType = readU32(data->data.data() + 8);
            grass.positionRange = readF32(data->data.data() + 12);
            grass.heightRange = readF32(data->data.data() + 16);
            grass.colorRange = readF32(data->data.data() + 20);
            grass.wavePeriod = readF32(data->data.data() + 24);
            grass.flags = data->data[28];
        }

        m_grass.push_back(std::move(grass));
    }

    void ESMFile::decodeWater(const ESMRecord& rec) {
        WaterData water;
        water.formID = rec.formID;
        water.editorID = rec.getString("EDID");
        water.texturePath = rec.getString("TNAM");

        auto* anam = rec.findSubRecord("ANAM");
        if (anam && anam->size() >= 1) water.opacity = anam->data[0];

        auto* fnam = rec.findSubRecord("FNAM");
        if (fnam && fnam->size() >= 1) water.flags = fnam->data[0];

        auto* mnam = rec.findSubRecord("MNAM");
        if (mnam && mnam->size() >= 1) {
            size_t len = mnam->size();
            while (len > 0 && mnam->data[len - 1] == 0) len--;
            water.materialID.assign(reinterpret_cast<const char*>(mnam->data.data()), len);
        }

        water.soundFormID = rec.getFormID("SNAM");

        auto* data = rec.findSubRecord("DATA");
        if (data) {
            water.shaderData = data->data;
            const size_t floatCount = data->size() / 4;
            water.shaderFloats.reserve(floatCount);
            for (size_t i = 0; i < floatCount; i++) {
                water.shaderFloats.push_back(readF32(data->data.data() + i * 4));
            }

            // The colour block is three RGBA (u8) entries, not floats. In the
            // 102-byte Oblivion WATR DATA they sit at byte offsets 44 (shallow),
            // 48 (deep) and 52 (reflection). Reading them as floats (the old
            // shaderFloats[12..14] path) produced garbage, so decode the bytes.
            // Records shorter than 55 bytes carry no colour block at all; they
            // are flagged here and filled from DefaultWater after the parse.
            auto readColor = [&](size_t byteOffset, float out[3]) {
                if (data->size() >= byteOffset + 3) {
                    out[0] = data->data[byteOffset] / 255.0f;
                    out[1] = data->data[byteOffset + 1] / 255.0f;
                    out[2] = data->data[byteOffset + 2] / 255.0f;
                }
            };
            readColor(44, water.shallowColor);
            readColor(48, water.deepColor);
            readColor(52, water.reflectionColor);
            water.hasColorBlock = data->size() >= 55;
            if (data->size() >= 102) {
                water.dataDamage = readU16(data->data.data() + 100);
            }
        }

        auto* gnam = rec.findSubRecord("GNAM");
        if (gnam && gnam->size() >= 12) {
            water.relatedWaterFormIDs[0] = readU32(gnam->data.data());
            water.relatedWaterFormIDs[1] = readU32(gnam->data.data() + 4);
            water.relatedWaterFormIDs[2] = readU32(gnam->data.data() + 8);
        }

        m_waters.push_back(std::move(water));
    }

    // WATR records whose DATA subrecord is shorter than 55 bytes carry no
    // colour block (Blood, CamoranLava, CamoranLava02 in Oblivion3.esm). Left
    // as-is they render as black water. The game's own DefaultWater record
    // (formID 0x18) is the canonical fallback, so copy its colours rather than
    // inventing constants. If DefaultWater is missing, keep a neutral dark
    // water colour so the surface is still visible.
    void ESMFile::resolveWaterColorFallbacks() {
        const WaterData* defaultWater = nullptr;
        for (const auto& w : m_waters) {
            if (w.formID == 0x18) { defaultWater = &w; break; }
        }
        const float fallbackShallow[3] = {0.15f, 0.35f, 0.40f};
        const float fallbackDeep[3] = {0.10f, 0.25f, 0.30f};
        const float fallbackReflection[3] = {0.20f, 0.40f, 0.45f};

        size_t patched = 0;
        for (auto& water : m_waters) {
            if (water.hasColorBlock) continue;
            const float* shallow = defaultWater ? defaultWater->shallowColor : fallbackShallow;
            const float* deep = defaultWater ? defaultWater->deepColor : fallbackDeep;
            const float* reflection = defaultWater ? defaultWater->reflectionColor : fallbackReflection;
            for (int i = 0; i < 3; i++) {
                water.shallowColor[i] = shallow[i];
                water.deepColor[i] = deep[i];
                water.reflectionColor[i] = reflection[i];
            }
            ++patched;
        }
        if (patched > 0) {
            LOGD("WATR colour fallback applied to %zu short record(s) from %s",
                 patched, defaultWater ? "DefaultWater" : "built-in neutral");
        }
    }

    void ESMFile::decodeWeather(const ESMRecord& rec) {
        WeatherData weather;
        weather.formID = rec.formID;
        weather.editorID = rec.getString("EDID");
        weather.cloudTextureUpper = rec.getString("DNAM");
        weather.cloudTextureLower = rec.getString("CNAM");
        weather.precipitationModelPath = rec.getString("MODL");
        if (auto* modb = rec.findSubRecord("MODB"); modb && modb->size() >= 4) {
            weather.precipitationBoundRadius = readF32(modb->data.data());
        }

        // NAM0: 160 bytes, field-major. Oblivion stores 10 fields, each as
                // 4 x uint32 (Sunrise, Day, Sunset, Night). Colours are packed
                // 0x00BBGGRR (byte 0 = R, byte 1 = G, byte 2 = B, byte 3 reserved and
                // always 0). Reading it time-major (4 blocks of 40 bytes) swapped the
                // field meanings and produced the purple-grey Day sky and black fog
                // seen in earlier builds. A partial trailing field is skipped rather
                // than misread.
                auto* nam0 = rec.findSubRecord("NAM0");
        if (nam0 && nam0->size() >= static_cast<int>(NAM0_FIELD_COUNT * 4 * 4)) {
            for (int f = 0; f < NAM0_FIELD_COUNT; f++) {
                const uint8_t* base = nam0->data.data() + f * 16;
                WeatherNam0Field& field = weather.nam0[f];
                for (int s = 0; s < 4; s++) {
                    field.slot[s] = static_cast<uint32_t>(readI32(base + s * 4));
                }
            }
        }

        auto* fnam = rec.findSubRecord("FNAM");
        if (fnam && fnam->size() >= 16) {
            weather.fogDayNear = readF32(fnam->data.data());
            weather.fogDayFar = readF32(fnam->data.data() + 4);
            weather.fogNightNear = readF32(fnam->data.data() + 8);
            weather.fogNightFar = readF32(fnam->data.data() + 12);
        }

        auto* hnam = rec.findSubRecord("HNAM");
        if (hnam) {
            const size_t floatCount = hnam->size() / 4;
            weather.hnamFloats.reserve(floatCount);
            for (size_t i = 0; i < floatCount; i++) {
                weather.hnamFloats.push_back(readF32(hnam->data.data() + i * 4));
            }
        }

        auto* data = rec.findSubRecord("DATA");
        if (data) {
            weather.rawData = data->data;
            const uint8_t* d = data->data.data();
            const size_t n = data->size();
            if (n >= 1) weather.windSpeed = d[0];
            if (n >= 2) weather.cloudSpeedLower = d[1];
            if (n >= 3) weather.cloudSpeedUpper = d[2];
            if (n >= 4) weather.transDelta = d[3];
            if (n >= 5) weather.sunGlare = d[4];
            if (n >= 6) weather.sunDamage = d[5];
            if (n >= 7) weather.precipBeginFadeIn = d[6];
            if (n >= 8) weather.precipEndFadeOut = d[7];
            if (n >= 9) weather.thunderBeginFadeIn = d[8];
            if (n >= 10) weather.thunderEndFadeOut = d[9];
            if (n >= 11) weather.thunderFrequency = d[10];
            if (n >= 12) weather.flags = d[11];
            if (n >= 15) {
                weather.lightningColor[0] = d[12];
                weather.lightningColor[1] = d[13];
                weather.lightningColor[2] = d[14];
            } else if (n >= 12) {
                // v1023: the old 12-byte DATA layout leaves lightningColor
                // (+0x54 word / +0x56 byte) filled with 0xFF.
                weather.lightningColor[0] = 0xFF;
                weather.lightningColor[1] = 0xFF;
                weather.lightningColor[2] = 0xFF;
            }
        }

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "SNAM", 4) == 0 && sub.size() >= 8) {
                WeatherSound sound;
                sound.formID = static_cast<uint32_t>(readI32(sub.data.data()));
                sound.type = static_cast<uint32_t>(readI32(sub.data.data() + 4));
                weather.sounds.push_back(sound);
            }
        }

        m_weathers.push_back(std::move(weather));
    }

    void ESMFile::decodeCombatStyle(const ESMRecord& rec) {
        CombatStyleData style;
        style.formID = rec.formID;
        style.editorID = rec.getString("EDID");

        auto* cstd = rec.findSubRecord("CSTD");
        if (cstd) {
            style.data = cstd->data;
            const uint8_t* d = cstd->data.data();
            const size_t n = cstd->size();
            if (n >= 1) style.dodgeChance = d[0];
            if (n >= 2) style.lrChance = d[1];
            if (n >= 81) style.styleFlags = d[80];
            if (n >= 124) style.doNotAcquire = readU32(d + 120);
        }
        if (auto* csad = rec.findSubRecord("CSAD")) {
            style.advancedData = csad->data;
        }

        m_combatStyles.push_back(std::move(style));
    }

    void ESMFile::decodeLoadScreen(const ESMRecord& rec) {
        LoadScreenData screen;
        screen.formID = rec.formID;
        screen.editorID = rec.getString("EDID");
        screen.iconPath = rec.getString("ICON");
        screen.description = rec.getString("DESC");

        for (const auto& sub : rec.subRecords) {
            if (std::memcmp(sub.tag, "LNAM", 4) == 0 && sub.size() >= 12) {
                LoadScreenData::Location loc;
                loc.cellFormID = readU32(sub.data.data());
                loc.worldspaceFormID = readU32(sub.data.data() + 4);
                loc.gridX = static_cast<int16_t>(readU16(sub.data.data() + 8));
                loc.gridY = static_cast<int16_t>(readU16(sub.data.data() + 10));
                screen.locations.push_back(loc);
            }
        }

        m_loadScreens.push_back(std::move(screen));
    }

    void ESMFile::decodeEffectShader(const ESMRecord& rec) {
        EffectShaderData shader;
        shader.formID = rec.formID;
        shader.editorID = rec.getString("EDID");
        shader.fillTexture = rec.getString("ICON");
        shader.particleTexture = rec.getString("ICO2");

        auto* data = rec.findSubRecord("DATA");
        if (data) {
            shader.data = data->data;
            if (data->size() >= 1) shader.flags = data->data[0];
        }

        m_effectShaders.push_back(std::move(shader));
    }

    void ESMFile::decodeAnimationObject(const ESMRecord& rec) {
        AnimationObjectData anio;
        anio.formID = rec.formID;
        anio.editorID = rec.getString("EDID");
        anio.modelPath = rec.getString("MODL");

        auto* data = rec.findSubRecord("DATA");
        if (data && data->size() >= 4) {
            anio.animationGroupFormID = static_cast<uint32_t>(readI32(data->data.data()));
        }

        m_animationObjects.push_back(std::move(anio));
    }

    void ESMFile::decodeSubspace(const ESMRecord& rec) {
        SubspaceData sbsp;
        sbsp.formID = rec.formID;
        sbsp.editorID = rec.getString("EDID");

        auto* dnam = rec.findSubRecord("DNAM");
        if (dnam && dnam->size() >= 12) {
            sbsp.x = readF32(dnam->data.data());
            sbsp.y = readF32(dnam->data.data() + 4);
            sbsp.z = readF32(dnam->data.data() + 8);
        }

        m_subspaces.push_back(std::move(sbsp));
    }

bool ESMFile::parseFromMemory(const std::string& name, const uint8_t* data, size_t dataSize) {
    m_fileName = name;
    size_t ext = m_fileName.rfind('.');
    m_isMaster = (ext != std::string::npos &&
                  (m_fileName.substr(ext) == ".esm" ||
                   m_fileName.substr(ext) == ".ESM"));

    LOGD("Parsing ESM from memory: %s (master=%s, %zu bytes)",
         m_fileName.c_str(), m_isMaster ? "yes" : "no", dataSize);

    // The FFI handle borrows the caller's buffer; it stays valid until
    // esm_plugin_free below.
    EsmPlugin* plugin = esm_plugin_parse_memory(name.c_str(), data, dataSize);
    if (!plugin) {
        LOGE("Invalid ESM from memory: %s (code=%d)", name.c_str(), esm_last_error_code());
        return false;
    }

    // A truncated plugin still parses: the record walk stops at the first
    // incomplete record instead of failing. The bytes the index did not cover
    // are therefore the only signal that this is not the whole file, and a
    // partly-copied plugin must not be accepted as game data (#186). Returning
    // false leaves the caller free to retry once the copy finishes.
    const size_t unindexedTail = esm_plugin_unindexed_tail(plugin);
    if (unindexedTail != 0) {
        LOGE("Invalid ESM from memory: %s (truncated: %zu bytes after the last complete record)",
             name.c_str(), unindexedTail);
        esm_plugin_free(plugin);
        return false;
    }

    size_t masterCount = esm_plugin_master_count(plugin);
    for (size_t i = 0; i < masterCount; ++i) {
        char masterName[512];
        if (esm_plugin_master_at(plugin, i, masterName, sizeof(masterName)) > 0 &&
            masterName[0] != '\0') {
            m_masters.push_back(masterName);
        }
    }
    LOGD("  Masters from memory: %zu", m_masters.size());

    // Index every record header (same layout as open()).
    const size_t recordCount = esm_plugin_record_count(plugin);
    m_recordIndex.reserve(recordCount);
    for (size_t i = 0; i < recordCount; ++i) {
        EsmRecordInfo info;
        std::memset(&info, 0, sizeof(info));
        if (esm_plugin_record_info_at(plugin, i, &info) != ESM_OK) {
            LOGE("Failed to read record %zu header from memory (code=%d)",
                 i, esm_last_error_code());
            esm_plugin_free(plugin);
            return false;
        }
        RecordIndex idx;
        std::memcpy(idx.recType, info.rec_type, 4);
        idx.formID = info.form_id;
        idx.flags = info.flags;
        idx.dataSize = info.data_size;
        idx.fileOffset = info.file_offset;
        idx.compressed = info.compressed != 0;
        idx.decompSize = info.decomp_size;
        idx.parentFormID = info.parent_form_id;
        idx.worldspaceFormID = info.worldspace_form_id;
        m_recordIndex.push_back(idx);
        if (info.form_id != 0) {
            m_formIDIndex[info.form_id] = m_recordIndex.size() - 1;
        }
    }

    m_grupCount = static_cast<uint32_t>(esm_plugin_group_count(plugin));

    // The memory path historically decodes every record without the file
    // path's type filter; keep that behaviour for parity.
    for (size_t i = 0; i < recordCount; ++i) {
        const RecordIndex& idx = m_recordIndex[i];
        EsmPayload* payload = esm_plugin_decode_record_at(plugin, i);
        if (!payload) {
            LOGE("Failed to decode record %.4s #%zu from memory (code=%d)",
                 idx.recType, i, esm_last_error_code());
            continue;
        }
        ESMRecord rec;
        materialize_record(idx, payload, rec);
        esm_payload_free(payload);
        decodeRecord(rec);
    }
    esm_plugin_free(plugin);

    LOGD("ESM parsed from memory: %zu cells, %zu NPCs, %zu weapons, %zu quests, %zu dialogs (%u GRUPs)",
         m_cells.size(), m_npcs.size(), m_weapons.size(), m_quests.size(), m_dialogs.size(), m_grupCount);
    LOGD("ESM primary records: SCPT=%zu SPEL=%zu ENCH=%zu LVLI=%zu NAVM=%zu ARMO=%zu BOOK=%zu "
         "FACT=%zu RACE=%zu CLAS=%zu CLOT=%zu INGR=%zu ALCH=%zu MISC=%zu WRLD=%zu ROAD=%zu",
         m_scripts.size(), m_spells.size(), m_enchantments.size(), m_leveledLists.size(),
         m_navMeshes.size(), m_armors.size(), m_books.size(), m_factions.size(),
         m_races.size(), m_classes.size(), m_clothing.size(), m_ingredients.size(),
         m_alchemy.size(), m_miscItems.size(), m_worlds.size(), m_roads.size());
    LOGD("ESM secondary types: GMST=%zu GLOB=%zu DOOR=%zu PACK=%zu PGRD=%zu IDLE=%zu "
         "KEYM=%zu AMMO=%zu SGST=%zu SLGM=%zu FURN=%zu LTEX=%zu GRAS=%zu WATR=%zu "
         "WTHR=%zu CSTY=%zu LSCR=%zu EFSH=%zu ANIO=%zu SBSP=%zu",
         m_gameSettings.size(), m_globalVariables.size(), m_doors.size(), m_packages.size(),
         m_pathGrids.size(), m_idleAnimations.size(), m_keys.size(), m_ammo.size(),
         m_sigilStones.size(), m_soulGems.size(), m_furniture.size(),
         m_landscapeTextures.size(), m_grass.size(), m_waters.size(), m_weathers.size(),
         m_combatStyles.size(), m_loadScreens.size(), m_effectShaders.size(),
         m_animationObjects.size(), m_subspaces.size());

    logScriptTypeCensus(m_scripts);

    logWaterCensus(m_exteriorCellsWithWater, m_exteriorCellsNoWaterSentinel,
                   m_exteriorCellsNoXclw);

    resolveWaterColorFallbacks();
    resolveMagicReferences();
    resolveAIPackageReferences();
    resolveClassReferences();
    resolveReferenceEnableStates();

    return true;
}

void ESMFile::resolveReferenceEnableStates() {
    // Collect only XESP parent targets so the lookup map stays tiny (~10k)
    // instead of indexing all ~1M references.
    std::unordered_set<uint32_t> parentIDs;
    for (const auto& ref : m_references) {
        if (ref.extra && ref.extra->hasEnableParent &&
            ref.extra->enableParentFormID != 0) {
            parentIDs.insert(ref.extra->enableParentFormID);
        }
    }
    if (parentIDs.empty()) return;

    std::unordered_map<uint32_t, ReferenceData*> byForm;
    byForm.reserve(parentIDs.size() * 2);
    for (auto& ref : m_references) {
        if (ref.formID != 0 && parentIDs.count(ref.formID)) {
            byForm.emplace(ref.formID, &ref);
        }
    }

    std::unordered_map<uint32_t, bool> memo;
    memo.reserve(parentIDs.size() * 2);
    std::unordered_set<uint32_t> visiting;
    std::function<bool(ReferenceData*)> calc = [&](ReferenceData* ref) -> bool {
        if (!ref) return false;
        auto memoIt = memo.find(ref->formID);
        if (memoIt != memo.end()) return memoIt->second;
        bool disabled = (ref->flags & 0x800u) != 0;
        if (ref->extra && ref->extra->hasEnableParent &&
            ref->extra->enableParentFormID != 0 &&
            visiting.find(ref->formID) == visiting.end()) {
            auto pit = byForm.find(ref->extra->enableParentFormID);
            if (pit != byForm.end()) {
                visiting.insert(ref->formID);
                const bool parentDisabled = calc(pit->second);
                visiting.erase(ref->formID);
                disabled = parentDisabled ^
                           ((ref->extra->enableParentFlags & 1u) != 0);
            }
        }
        if (ref->extra) {
            ref->extra->enableStateResolved = true;
            ref->extra->enableStateDisabled = disabled;
        }
        memo.emplace(ref->formID, disabled);
        return disabled;
    };

    for (auto& ref : m_references) {
        if (ref.extra && ref.extra->hasEnableParent) {
            calc(&ref);
        }
    }
}

ESMFile::VerificationResult ESMFile::verify() const {
    VerificationResult result;

    // Count records
    result.npcCount = static_cast<int>(m_npcs.size());
    result.cellCount = static_cast<int>(m_cells.size());
    result.weaponCount = static_cast<int>(m_weapons.size());
    result.questCount = static_cast<int>(m_quests.size());
    result.referenceCount = static_cast<int>(m_references.size());
    result.recordCount = result.npcCount + result.cellCount + result.weaponCount +
                         result.questCount + result.referenceCount +
                         static_cast<int>(m_creatures.size()) +
                         static_cast<int>(m_spells.size()) +
                         static_cast<int>(m_dialogs.size());

    // Validate NPCs
    for (const auto& npc : m_npcs) {
        if (npc.formID == 0) {
            result.errors.push_back("NPC with formID=0: " + npc.editorID);
            result.valid = false;
        }
        if (npc.editorID.empty()) {
            result.warnings.push_back("NPC with empty editorID, formID=0x" +
                                      std::to_string(npc.formID));
        }
    }

    // Validate cells
    for (const auto& cell : m_cells) {
        if (cell.formID == 0) {
            result.errors.push_back("Cell with formID=0");
            result.valid = false;
        }
    }

    // Validate weapons
    for (const auto& weap : m_weapons) {
        if (weap.formID == 0) {
            result.errors.push_back("Weapon with formID=0: " + weap.editorID);
            result.valid = false;
        }
    }

    // Validate references (REFR)
    for (const auto& ref : m_references) {
        if (ref.formID == 0) {
            result.warnings.push_back("Reference with formID=0");
        }
    }

    // Validate quests
    for (const auto& quest : m_quests) {
        if (quest.formID == 0) {
            result.errors.push_back("Quest with formID=0: " + quest.editorID);
            result.valid = false;
        }
    }

    LOGI("ESM verification: records=%d, npcs=%d, cells=%d, weapons=%d, quests=%d, refs=%d, errors=%zu, warnings=%zu",
         result.recordCount, result.npcCount, result.cellCount, result.weaponCount,
         result.questCount, result.referenceCount, result.errors.size(), result.warnings.size());

    return result;
}

void ESMFile::resolveMagicReferences(
    const std::unordered_map<std::string, uint32_t>* externalFormIDs,
    const std::unordered_map<uint32_t, uint32_t>* externalSchools) {
    std::unordered_map<std::string, uint32_t> formIDByCode;
    std::unordered_map<uint32_t, uint32_t> schoolByFormID;
    formIDByCode.reserve(m_magicEffects.size() * 2);
    schoolByFormID.reserve(m_magicEffects.size() * 2);
    for (const auto& mgef : m_magicEffects) {
        if (!mgef.editorID.empty()) {
            formIDByCode.emplace(mgef.editorID, mgef.formID);
        }
        schoolByFormID.emplace(mgef.formID, mgef.school);
    }

    size_t resolved = 0;
    size_t unresolved = 0;
    auto lookupFormID = [&](const std::string& code) -> uint32_t {
        auto it = formIDByCode.find(code);
        if (it != formIDByCode.end()) return it->second;
        if (externalFormIDs) {
            auto ext = externalFormIDs->find(code);
            if (ext != externalFormIDs->end()) return ext->second;
        }
        return 0;
    };
    auto lookupSchool = [&](uint32_t formID) -> int32_t {
        auto it = schoolByFormID.find(formID);
        if (it != schoolByFormID.end()) return static_cast<int32_t>(it->second);
        if (externalSchools) {
            auto ext = externalSchools->find(formID);
            if (ext != externalSchools->end()) return static_cast<int32_t>(ext->second);
        }
        return -1;
    };

    auto resolveEffects = [&](auto& records) {
        for (auto& rec : records) {
            for (size_t i = 0; i < rec.effectCodes.size() && i < rec.effectFormIDs.size(); ++i) {
                if (rec.effectCodes[i].empty()) continue;
                uint32_t formID = lookupFormID(rec.effectCodes[i]);
                if (formID == 0) {
                    ++unresolved;
                    continue;
                }
                rec.effectFormIDs[i] = formID;
                ++resolved;
            }
        }
    };
    resolveEffects(m_spells);
    resolveEffects(m_enchantments);
    resolveEffects(m_ingredients);
    resolveEffects(m_alchemy);
    resolveEffects(m_sigilStones);

    // A spell's school is not stored in SPEL; it comes from its magic effects.
    size_t schooled = 0;
    for (auto& spell : m_spells) {
        for (uint32_t effectFormID : spell.effectFormIDs) {
            int32_t school = (effectFormID == 0) ? -1 : lookupSchool(effectFormID);
            if (school >= 0 && school <= 5) {
                spell.school = static_cast<uint32_t>(school);
                ++schooled;
                break;
            }
        }
    }

    LOGI("Magic references resolved for %s: %zu effect links (%zu unresolved), "
         "%zu/%zu spells have a school",
         m_fileName.c_str(), resolved, unresolved, schooled, m_spells.size());
}

size_t ESMFile::resolveAIPackageReferences(
    const std::unordered_map<uint32_t, const AIPackageData*>* external) {
    if (m_packages.empty()) return 0;

    std::unordered_map<uint32_t, const AIPackageData*> packageByFormID;
    packageByFormID.reserve(m_packages.size() * 2);
    for (const auto& pkg : m_packages) {
        if (pkg.formID != 0) packageByFormID.emplace(pkg.formID, &pkg);
    }

    size_t resolved = 0;
    size_t unresolved = 0;
    auto resolveList = [&](auto& records) {
        for (auto& rec : records) {
            for (auto& pkg : rec.aiPackages) {
                if (pkg.resolved) continue;
                const AIPackageData* src = nullptr;
                auto it = packageByFormID.find(pkg.formID);
                if (it != packageByFormID.end()) {
                    src = it->second;
                } else if (external) {
                    auto ext = external->find(pkg.formID);
                    if (ext != external->end()) src = ext->second;
                }
                if (!src || src == &pkg) {
                    ++unresolved;
                    continue;
                }
                uint32_t formID = pkg.formID;
                pkg = *src;
                pkg.formID = formID;
                pkg.resolved = true;
                ++resolved;
            }
        }
    };
    resolveList(m_npcs);
    resolveList(m_creatures);

    LOGI("AI package references resolved for %s: %zu links (%zu unresolved), "
         "%zu packages available",
         m_fileName.c_str(), resolved, unresolved, m_packages.size());
    return resolved;
}

size_t ESMFile::resolveClassReferences(
    const std::unordered_map<uint32_t, std::string>* external) {
    std::unordered_map<uint32_t, const ClassData*> classByFormID;
    classByFormID.reserve(m_classes.size() * 2);
    for (const auto& clas : m_classes) {
        if (clas.formID != 0) classByFormID.emplace(clas.formID, &clas);
    }

    size_t resolved = 0;
    size_t unresolved = 0;
    for (auto& npc : m_npcs) {
        if (npc.classFormID == 0) continue;
        const std::string* name = nullptr;
        auto it = classByFormID.find(npc.classFormID);
        if (it != classByFormID.end()) {
            const ClassData& clas = *it->second;
            name = clas.fullName.empty() ? &clas.editorID : &clas.fullName;
        } else if (external) {
            auto ext = external->find(npc.classFormID);
            if (ext != external->end()) name = &ext->second;
        }
        if (!name || name->empty()) {
            ++unresolved;
            continue;
        }
        npc.className = *name;
        ++resolved;
    }

    if (resolved > 0 || unresolved > 0) {
        LOGI("Class references resolved for %s: %zu links (%zu unresolved), "
             "%zu classes available",
             m_fileName.c_str(), resolved, unresolved, m_classes.size());
    }
    return resolved;
}

void ESMFile::resolveRaceAppearanceCounts(
    const std::function<const HairData*(uint32_t)>& findHair,
    const std::function<const EyesData*(uint32_t)>& findEyes) {
    // #210 / RE v638, v670/v666 追補2: Style counts the race's HNAM entries whose
    // HAIR form passes the gender filter (HAIR flags: bit0 = usable, bit1 =
    // not male, bit2 = not female; FUN_0051fe80 / FUN_0051ffd0, capstone
    // 2026-12-02). Eyes counts every ENAM entry whose EYES form is usable
    // (bit0, FUN_0051ed80). The panel takes count-1 as the cycler max, so a race
    // with no HNAM/ENAM gets 0 (a 0..0 single-cell cycler). The original's global
    // eyes fallback (race+0xA8 empty -> [0xB33A98]+0x3C) is out of #210 scope.
    for (auto& race : m_races) {
        uint32_t male = 0;
        uint32_t female = 0;
        for (uint32_t id : race.hairFormIDs) {
            const HairData* hair = findHair ? findHair(id) : nullptr;
            if (!hair || (hair->flags & 0x01u) == 0) continue;
            if ((hair->flags & 0x02u) == 0) ++male;
            if ((hair->flags & 0x04u) == 0) ++female;
        }
        uint32_t eyes = 0;
        for (uint32_t id : race.eyeFormIDs) {
            const EyesData* eye = findEyes ? findEyes(id) : nullptr;
            if (eye && (eye->flags & 0x01u) != 0) ++eyes;
        }
        race.maleHairCount = male;
        race.femaleHairCount = female;
        race.eyeCount = eyes;
    }
}

    void ESMFile::remapFormIDs(const std::vector<uint32_t>& indexMap) {
        auto remap = [&indexMap](uint32_t& id) { id = rebaseFormID(id, indexMap); };

        // Remap every record type that carries a formID
        for (auto& cell : m_cells)          remap(cell.formID);
        for (auto& npc : m_npcs)            remap(npc.formID);
        for (auto& creature : m_creatures)  remap(creature.formID);
        for (auto& weapon : m_weapons)      remap(weapon.formID);
        for (auto& armor : m_armors)        remap(armor.formID);
        for (auto& spell : m_spells)        remap(spell.formID);
        for (auto& ench : m_enchantments)   remap(ench.formID);
        for (auto& effect : m_magicEffects) remap(effect.formID);
        for (auto& skill : m_skills)        remap(skill.formID);
        for (auto& birthsign : m_birthsigns) remap(birthsign.formID);
        for (auto& container : m_containers) remap(container.formID);
        for (auto& light : m_lights)        remap(light.formID);
        for (auto& sound : m_sounds)        remap(sound.formID);
        for (auto& tree : m_trees)          remap(tree.formID);
        for (auto& flora : m_floras)        remap(flora.formID);
        for (auto& activator : m_activators) remap(activator.formID);
        for (auto& apparatus : m_apparatuses) remap(apparatus.formID);
        for (auto& eyes : m_eyes)           remap(eyes.formID);
        for (auto& hair : m_hairs)          remap(hair.formID);
        for (auto& climate : m_climates)    remap(climate.formID);
        for (auto& region : m_regions)      remap(region.formID);
        for (auto& staticObj : m_statics)   remap(staticObj.formID);
        for (auto& leveledList : m_leveledLists) remap(leveledList.formID);
        for (auto& navMesh : m_navMeshes)   remap(navMesh.formID);
        for (auto& book : m_books)          remap(book.formID);
        for (auto& faction : m_factions)    remap(faction.formID);
        for (auto& race : m_races)          remap(race.formID);
        for (auto& cls : m_classes)         remap(cls.formID);
        for (auto& clothing : m_clothing)   remap(clothing.formID);
        for (auto& ingredient : m_ingredients) remap(ingredient.formID);
        for (auto& alchemy : m_alchemy)     remap(alchemy.formID);
        for (auto& miscItem : m_miscItems)  remap(miscItem.formID);
        for (auto& road : m_roads)          remap(road.formID);
        for (auto& door : m_doors)          remap(door.formID);
        for (auto& pkg : m_packages)        remap(pkg.formID);
        for (auto& pathGrid : m_pathGrids)  remap(pathGrid.formID);
        for (auto& idleAnim : m_idleAnimations) remap(idleAnim.formID);
        for (auto& key : m_keys)            remap(key.formID);
        for (auto& ammo : m_ammo)           remap(ammo.formID);
        for (auto& sigilStone : m_sigilStones) remap(sigilStone.formID);
        for (auto& soulGem : m_soulGems)    remap(soulGem.formID);
        for (auto& furniture : m_furniture) remap(furniture.formID);
        for (auto& landTex : m_landscapeTextures) remap(landTex.formID);
        for (auto& grass : m_grass)         remap(grass.formID);
        for (auto& water : m_waters)        remap(water.formID);
        for (auto& weather : m_weathers)    remap(weather.formID);
        for (auto& combatStyle : m_combatStyles) remap(combatStyle.formID);
        for (auto& loadScreen : m_loadScreens) remap(loadScreen.formID);
        for (auto& effectShader : m_effectShaders) remap(effectShader.formID);
        for (auto& animObj : m_animationObjects) remap(animObj.formID);
        for (auto& subspace : m_subspaces)  remap(subspace.formID);

        // Remap reference formIDs (REFR records)
        for (auto& ref : m_references) {
            remap(ref.formID);
            remap(ref.baseFormID);
            remap(ref.cellFormID);
        }

        // Remap quest formIDs and their stage/info references
        for (auto& quest : m_quests) {
            remap(quest.formID);
                    for (auto& stage : quest.questRecord.stages) {
                for (auto& obj : quest.questRecord.objectives) {
                    remap(obj.targetFormID);
                }
            }
        }

        // Remap dialog formIDs and their info references
        for (auto& dialog : m_dialogs) {
            remap(dialog.formID);
            for (auto& info : dialog.infos) {
                remap(info.formID);
                remap(info.dialFormID);
            }
        }

        // Remap terrain formIDs
        for (auto& terrain : m_terrains)    remap(terrain.formID);

        // Remap world formIDs
        for (auto& world : m_worlds)        remap(world.formID);

        // Remap global variable formIDs
        for (auto& gvar : m_globalVariables) remap(gvar.formID);

        // Remap game setting formIDs
        for (auto& gst : m_gameSettings)    remap(gst.formID);

        // Remap reference-level PKID package formIDs and the CNAM class formID
        // on NPC_/CREA records
        for (auto& npc : m_npcs) {
            remap(npc.classFormID);
            for (auto& pkg : npc.aiPackages) remap(pkg.formID);
        }
        for (auto& creature : m_creatures) {
            for (auto& pkg : creature.aiPackages) remap(pkg.formID);
        }

        LOGD("FormIDs remapped for %s: %zu index(es)", m_fileName.c_str(), indexMap.size());
    }

    // ============================================================================
    // ESMManager implementation
// ============================================================================
bool ESMManager::loadPlugin(const std::string& esmPath) {
    auto file = std::make_unique<ESMFile>();
    if (!file->open(esmPath)) {
        LOGE("Failed to load plugin: %s", esmPath.c_str());
        return false;
    }
    // Oblivion.esm has no masters and takes index 0, so this is a no-op for the
    // base file; any other file loaded through this path is translated the same
    // way as the master-aware path.
    file->remapFormIDs(
        buildFormIDIndexMapFor(file->getFileName(), file->getMasters()));
    m_files.push_back(std::move(file));
    rebuildIndices();
    LOGD("Plugin loaded. Total: %zu", m_files.size());
    return true;
}

bool ESMManager::loadPluginFromMemory(const std::string& name, const uint8_t* data, size_t dataSize) {
    LOGD("Loading plugin from memory: %s (%zu bytes)", name.c_str(), dataSize);
    auto file = std::make_unique<ESMFile>();
    if (!file->parseFromMemory(name, data, dataSize)) {
        LOGE("Failed to load plugin from memory: %s", name.c_str());
        return false;
    }
    file->remapFormIDs(buildFormIDIndexMapFor(name, file->getMasters()));
        m_files.push_back(std::move(file));
        rebuildIndices();
        LOGD("Plugin loaded from memory. Total: %zu", m_files.size());
        return true;
    }

    int ESMManager::loadPluginWithMasters(const std::string& esmPath) {
    // Extract filename from path
    std::string filename = esmPath;
    size_t sep = esmPath.find_last_of("/\\");
    if (sep != std::string::npos) filename = esmPath.substr(sep + 1);

    // Check if already loaded
    for (const auto& f : m_files) {
        if (pluginNameEquals(f->getFileName(), filename)) {
            LOGD("Plugin already loaded: %s", filename.c_str());
            return 0;
        }
    }

    // First, load the plugin to get its TES4 header (including MAST list)
    auto file = std::make_unique<ESMFile>();
    if (!file->open(esmPath)) {
        LOGE("Failed to load plugin: %s", esmPath.c_str());
        return -1;
    }

    // Recursively load masters first
    int loaded = 0;
    const std::string dataPath = esmPath.substr(0, esmPath.find_last_of("/\\") + 1);
    for (const auto& master : file->getMasters()) {
        // Skip Oblivion.esm — it's always loaded first by the launcher
        if (pluginNameEquals(master, kBasePluginFileName)) continue;

        // Check if master is already loaded
        bool alreadyLoaded = false;
        for (const auto& f : m_files) {
            if (pluginNameEquals(f->getFileName(), master)) {
                alreadyLoaded = true;
                break;
            }
        }
        if (alreadyLoaded) continue;

        std::string masterPath = dataPath + master;
        int result = loadPluginWithMasters(masterPath);
        if (result < 0) {
            LOGW("Failed to load master %s for %s", master.c_str(), filename.c_str());
            continue;
        }
        loaded += result;
    }

    // Now add the plugin itself — translate its FormIDs first so that the
        // load-order index (bits 24-31) is baked in before rebuildIndices().
        file->remapFormIDs(buildFormIDIndexMapFor(filename, file->getMasters()));
        m_files.push_back(std::move(file));
    m_pluginLoadOrder.push_back(filename);
    loaded++;

    rebuildIndices();
    LOGD("Plugin with masters loaded: %s (loaded %d files total)", filename.c_str(), loaded);
    return loaded;
}

int ESMManager::loadPluginsFromList(const std::vector<std::string>& pluginNames) {
    int loaded = 0;
    for (const auto& name : pluginNames) {
        if (name.empty()) continue;
        // Skip comments
        if (name[0] == '#') continue;
        // Skip '*' prefix (used by some launchers to mark active plugins)
        std::string cleanName = name;
        if (cleanName[0] == '*') cleanName = cleanName.substr(1);
        // Trim whitespace
        while (!cleanName.empty() && (cleanName[0] == ' ' || cleanName[0] == '\t'))
            cleanName = cleanName.substr(1);
        while (!cleanName.empty() && (cleanName.back() == ' ' || cleanName.back() == '\t' ||
               cleanName.back() == '\r' || cleanName.back() == '\n'))
            cleanName.pop_back();
        if (cleanName.empty()) continue;

        // Check if already loaded
        bool alreadyLoaded = false;
        for (const auto& f : m_files) {
            if (pluginNameEquals(f->getFileName(), cleanName)) {
                alreadyLoaded = true;
                break;
            }
        }
        if (alreadyLoaded) {
            LOGD("Plugin already loaded (from list): %s", cleanName.c_str());
            continue;
        }

        // Resolve path: search in data path
        std::string pluginPath;
        if (!m_dataPath.empty())
            pluginPath = m_dataPath + "/" + cleanName;
        else
            pluginPath = cleanName;

        int result = loadPluginWithMasters(pluginPath);
        if (result > 0) loaded += result;
    }
    LOGI("Loaded %d plugins from list (%zu requested)", loaded, pluginNames.size());
    return loaded;
}

const std::vector<std::string>& ESMManager::getPluginMasters(size_t fileIndex) const {
    static const std::vector<std::string> empty;
    if (fileIndex >= m_files.size()) return empty;
    return m_files[fileIndex]->getMasters();
}

std::vector<uint32_t> ESMManager::buildFormIDIndexMapFor(
    const std::string& pluginName, const std::vector<std::string>& masters) const {
    std::vector<std::string> loadedNames;
    loadedNames.reserve(m_files.size());
    for (const auto& file : m_files) loadedNames.push_back(file->getFileName());

    // The plugin itself takes the next free slot, which is where it is about to
    // be pushed.
    const std::vector<uint32_t> indexMap =
        buildFormIDIndexMap(masters, loadedNames, static_cast<uint32_t>(m_files.size()));

    for (size_t i = 0; i < masters.size(); i++) {
        if (indexMap[i] == kUnresolvedFormIDIndex) {
            LOGW("%s: master not loaded, its FormIDs keep index %zu: %s",
                 pluginName.c_str(), i, masters[i].c_str());
        }
    }
    return indexMap;
}

void ESMManager::cleanup() {
    m_files.clear();
    m_npcIndex.clear();
    m_cellIndex.clear();
    m_weaponIndex.clear();
    m_armorIndex.clear();
    m_spellIndex.clear();
    m_questIndex.clear();
    m_dialogIndex.clear();
    m_leveledListIndex.clear();
    m_navMeshIndex.clear();
    m_worldIndex.clear();
    m_raceIndex.clear();
    m_classIndex.clear();
    m_bookIndex.clear();
    m_clothingIndex.clear();
    m_ingredientIndex.clear();
    m_alchemyIndex.clear();
    m_miscItemIndex.clear();
    m_factionIndex.clear();
    m_scriptIndex.clear();
    m_gameSettingIndex.clear();
    m_globalVariableIndex.clear();
    m_doorIndex.clear();
    m_packageIndex.clear();
    m_pathGridIndex.clear();
    m_idleAnimationIndex.clear();
    m_keyIndex.clear();
    m_ammoIndex.clear();
    m_sigilStoneIndex.clear();
    m_soulGemIndex.clear();
    m_furnitureIndex.clear();
    m_landscapeTextureIndex.clear();
    m_grassIndex.clear();
    m_waterIndex.clear();
    m_weatherIndex.clear();
    m_combatStyleIndex.clear();
    m_loadScreenIndex.clear();
    m_effectShaderIndex.clear();
    m_animationObjectIndex.clear();
    m_subspaceIndex.clear();
}

void ESMManager::rebuildIndices() {
    m_npcIndex.clear();
    m_creatureIndex.clear();
    m_cellIndex.clear();
    m_weaponIndex.clear();
    m_armorIndex.clear();
    m_spellIndex.clear();
    m_enchantmentIndex.clear();
    m_magicEffectIndex.clear();
    m_magicEffectByEditorID.clear();
    m_skillIndex.clear();
    m_birthsignIndex.clear();
    m_containerIndex.clear();
    m_lightIndex.clear();
    m_staticIndex.clear();
    m_soundIndex.clear();
    m_treeIndex.clear();
    m_floraIndex.clear();
    m_activatorIndex.clear();
    m_apparatusIndex.clear();
    m_eyesIndex.clear();
    m_hairIndex.clear();
    m_climateIndex.clear();
    m_regionIndex.clear();
    m_questIndex.clear();
    m_dialogIndex.clear();
    m_leveledListIndex.clear();
    m_navMeshIndex.clear();
    m_worldIndex.clear();
    m_raceIndex.clear();
    m_classIndex.clear();
    m_bookIndex.clear();
    m_clothingIndex.clear();
    m_ingredientIndex.clear();
    m_alchemyIndex.clear();
    m_miscItemIndex.clear();
    m_factionIndex.clear();
    m_gameSettingIndex.clear();
    m_globalVariableIndex.clear();
    m_doorIndex.clear();
    m_packageIndex.clear();
    m_pathGridIndex.clear();
    m_idleAnimationIndex.clear();
    m_keyIndex.clear();
    m_ammoIndex.clear();
    m_sigilStoneIndex.clear();
    m_soulGemIndex.clear();
    m_furnitureIndex.clear();
    m_landscapeTextureIndex.clear();
    m_grassIndex.clear();
    m_waterIndex.clear();
    m_weatherIndex.clear();
    m_combatStyleIndex.clear();
    m_loadScreenIndex.clear();
    m_effectShaderIndex.clear();
    m_animationObjectIndex.clear();
    m_subspaceIndex.clear();

    for (size_t fi = 0; fi < m_files.size(); ++fi) {
        const auto& file = m_files[fi];
        for (size_t i = 0; i < file->getNPCs().size(); ++i) {
            m_npcIndex[file->getNPCs()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getCreatures().size(); ++i) {
            m_creatureIndex[file->getCreatures()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getCells().size(); ++i) {
            m_cellIndex[file->getCells()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getWeapons().size(); ++i) {
            m_weaponIndex[file->getWeapons()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getArmors().size(); ++i) {
            m_armorIndex[file->getArmors()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getSpells().size(); ++i) {
            m_spellIndex[file->getSpells()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getEnchantments().size(); ++i) {
            m_enchantmentIndex[file->getEnchantments()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getMagicEffects().size(); ++i) {
            m_magicEffectIndex[file->getMagicEffects()[i].formID] = fi;
            if (!file->getMagicEffects()[i].editorID.empty()) {
                m_magicEffectByEditorID[file->getMagicEffects()[i].editorID] =
                    &file->getMagicEffects()[i];
            }
        }
        for (size_t i = 0; i < file->getSkills().size(); ++i) {
            m_skillIndex[file->getSkills()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getBirthsigns().size(); ++i) {
            m_birthsignIndex[file->getBirthsigns()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getContainers().size(); ++i) {
            m_containerIndex[file->getContainers()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getLights().size(); ++i) {
            m_lightIndex[file->getLights()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getStatics().size(); ++i) {
            m_staticIndex[file->getStatics()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getSounds().size(); ++i) {
            m_soundIndex[file->getSounds()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getTrees().size(); ++i) {
            m_treeIndex[file->getTrees()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getFloras().size(); ++i) {
            m_floraIndex[file->getFloras()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getActivators().size(); ++i) {
            m_activatorIndex[file->getActivators()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getApparatuses().size(); ++i) {
            m_apparatusIndex[file->getApparatuses()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getEyes().size(); ++i) {
            m_eyesIndex[file->getEyes()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getHairs().size(); ++i) {
            m_hairIndex[file->getHairs()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getClimates().size(); ++i) {
            m_climateIndex[file->getClimates()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getRegions().size(); ++i) {
            m_regionIndex[file->getRegions()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getQuests().size(); ++i) {
            m_questIndex[file->getQuests()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getDialogs().size(); ++i) {
            m_dialogIndex[file->getDialogs()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getLeveledLists().size(); ++i) {
            m_leveledListIndex[file->getLeveledLists()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getNavMeshes().size(); ++i) {
            m_navMeshIndex[file->getNavMeshes()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getWorlds().size(); ++i) {
            m_worldIndex[file->getWorlds()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getRaces().size(); ++i) {
            m_raceIndex[file->getRaces()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getClasses().size(); ++i) {
            m_classIndex[file->getClasses()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getBooks().size(); ++i) {
            m_bookIndex[file->getBooks()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getClothing().size(); ++i) {
            m_clothingIndex[file->getClothing()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getIngredients().size(); ++i) {
            m_ingredientIndex[file->getIngredients()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getAlchemy().size(); ++i) {
            m_alchemyIndex[file->getAlchemy()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getMiscItems().size(); ++i) {
            m_miscItemIndex[file->getMiscItems()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getFactions().size(); ++i) {
            m_factionIndex[file->getFactions()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getScripts().size(); ++i) {
            m_scriptIndex[file->getScripts()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getGameSettings().size(); ++i) {
            m_gameSettingIndex[file->getGameSettings()[i].editorID] = fi;
        }
        for (size_t i = 0; i < file->getGlobalVariables().size(); ++i) {
            m_globalVariableIndex[file->getGlobalVariables()[i].editorID] = fi;
        }
        for (size_t i = 0; i < file->getDoors().size(); ++i) {
            m_doorIndex[file->getDoors()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getPackages().size(); ++i) {
            m_packageIndex[file->getPackages()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getPathGrids().size(); ++i) {
            const auto& grid = file->getPathGrids()[i];
            if (grid.cellFormID != 0) m_pathGridIndex[grid.cellFormID] = fi;
        }
        for (size_t i = 0; i < file->getIdleAnimations().size(); ++i) {
            m_idleAnimationIndex[file->getIdleAnimations()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getKeys().size(); ++i) {
            m_keyIndex[file->getKeys()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getAmmo().size(); ++i) {
            m_ammoIndex[file->getAmmo()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getSigilStones().size(); ++i) {
            m_sigilStoneIndex[file->getSigilStones()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getSoulGems().size(); ++i) {
            m_soulGemIndex[file->getSoulGems()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getFurniture().size(); ++i) {
            m_furnitureIndex[file->getFurniture()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getLandscapeTextures().size(); ++i) {
            m_landscapeTextureIndex[file->getLandscapeTextures()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getGrass().size(); ++i) {
            m_grassIndex[file->getGrass()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getWaters().size(); ++i) {
            m_waterIndex[file->getWaters()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getWeathers().size(); ++i) {
            m_weatherIndex[file->getWeathers()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getCombatStyles().size(); ++i) {
            m_combatStyleIndex[file->getCombatStyles()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getLoadScreens().size(); ++i) {
            m_loadScreenIndex[file->getLoadScreens()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getEffectShaders().size(); ++i) {
            m_effectShaderIndex[file->getEffectShaders()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getAnimationObjects().size(); ++i) {
            m_animationObjectIndex[file->getAnimationObjects()[i].formID] = fi;
        }
        for (size_t i = 0; i < file->getSubspaces().size(); ++i) {
            m_subspaceIndex[file->getSubspaces()[i].formID] = fi;
        }
    }

    // Second pass: link EFID codes that point at MGEFs in other plugins
    // (e.g. DLC spells referencing Oblivion.esm magic effects).
    if (!m_magicEffectByEditorID.empty()) {
        std::unordered_map<std::string, uint32_t> formIDByCode;
        std::unordered_map<uint32_t, uint32_t> schoolByFormID;
        formIDByCode.reserve(m_magicEffectByEditorID.size());
        schoolByFormID.reserve(m_magicEffectByEditorID.size());
        for (const auto& entry : m_magicEffectByEditorID) {
            formIDByCode.emplace(entry.first, entry.second->formID);
            schoolByFormID.emplace(entry.second->formID, entry.second->school);
        }
        for (auto& file : m_files) {
            file->resolveMagicReferences(&formIDByCode, &schoolByFormID);
        }
    }

    // Second pass: resolve PKID package links that point at PACK records living
    // in another plugin (e.g. a DLC actor using a package from Oblivion.esm).
    {
        std::unordered_map<uint32_t, const AIPackageData*> packageByFormID;
        for (const auto& file : m_files) {
            for (const auto& pkg : file->getPackages()) {
                if (pkg.formID != 0) packageByFormID.emplace(pkg.formID, &pkg);
            }
        }
        if (!packageByFormID.empty()) {
            size_t resolved = 0;
            for (auto& file : m_files) {
                resolved += file->resolveAIPackageReferences(&packageByFormID);
            }
            if (resolved > 0) {
                LOGI("AI packages linked across plugins: %zu", resolved);
            }
        }
    }

    // Second pass: resolve CNAM class links that point at CLAS records living
    // in another plugin (e.g. a DLC actor using a class defined in
    // Oblivion.esm). The class formIDs of every file are already in the
    // manager's load-order space at this point.
    {
        std::unordered_map<uint32_t, std::string> classNamesByFormID;
        for (const auto& file : m_files) {
            for (const auto& clas : file->getClasses()) {
                if (clas.formID == 0) continue;
                classNamesByFormID.emplace(
                    clas.formID,
                    clas.fullName.empty() ? clas.editorID : clas.fullName);
            }
        }
        if (!classNamesByFormID.empty()) {
            size_t resolved = 0;
            for (auto& file : m_files) {
                resolved += file->resolveClassReferences(&classNamesByFormID);
            }
            if (resolved > 0) {
                LOGI("Classes linked across plugins: %zu", resolved);
            }
        }
    }

    // #210: resolve the per-gender hair counts and the eye count on every RACE
    // from HNAM/ENAM + the HAIR/EYES flags. Runs after the hair/eye indices are
    // built so the lookups see every plugin.
    for (auto& file : m_files) {
        if (!file) continue;
        file->resolveRaceAppearanceCounts(
            [this](uint32_t id) { return findHair(id); },
            [this](uint32_t id) { return findEyes(id); });
    }
}

        size_t ESMManager::findRecordsByType(const std::string& type) const {
            if (type == "CELL") return getAllCells().size();
            if (type == "NPC_") return getAllNPCs().size();
            if (type == "CREA") return getAllCreatures().size();
            if (type == "WEAP") return getAllWeapons().size();
            if (type == "QUST") return getAllQuests().size();
            if (type == "DIAL") return getAllDialogs().size();
            if (type == "REFR") return getAllReferences().size();
            if (type == "LAND") return getAllTerrains().size();
            if (type == "WRLD") return getAllWorlds().size();
            if (type == "SPEL") return getAllSpells().size();
            if (type == "ENCH") return getAllEnchantments().size();
            if (type == "MGEF") return getAllMagicEffects().size();
            if (type == "SKIL") return getAllSkills().size();
            if (type == "BSGN") return getAllBirthsigns().size();
            if (type == "CONT") return getAllContainers().size();
            if (type == "LIGH") return getAllLights().size();
            if (type == "STAT") return getAllStatics().size();
            if (type == "SOUN") return getAllSounds().size();
            if (type == "TREE") return getAllTrees().size();
            if (type == "FLOR") return getAllFloras().size();
            if (type == "ACTI") return getAllActivators().size();
            if (type == "APPA") return getAllApparatuses().size();
            if (type == "EYES") return getAllEyes().size();
            if (type == "HAIR") return getAllHairs().size();
            if (type == "CLMT") return getAllClimates().size();
            if (type == "REGN") return getAllRegions().size();
            if (type == "LVLI") return getAllLeveledLists().size();
            if (type == "LVLC") return getAllLeveledLists().size();
            if (type == "LVLN") return getAllLeveledLists().size();
            if (type == "NAVM") return getAllNavMeshes().size();
            if (type == "ARMO") return getAllArmors().size();
            if (type == "BOOK") return getAllBooks().size();
            if (type == "FACT") return getAllFactions().size();
            if (type == "RACE") return getAllRaces().size();
            if (type == "CLAS") return getAllClasses().size();
            if (type == "CLOT") return getAllClothing().size();
            if (type == "INGR") return getAllIngredients().size();
            if (type == "ALCH") return getAllAlchemy().size();
            if (type == "MISC") return getAllMiscItems().size();
            if (type == "ROAD") return getAllRoads().size();
                return 0;
            }

        const NPCData* ESMManager::findNPC(uint32_t formID) const {
    auto it = m_npcIndex.find(formID);
    if (it == m_npcIndex.end()) return nullptr;
    for (const auto& npc : m_files[it->second]->getNPCs()) {
        if (npc.formID == formID) return &npc;
    }
    return nullptr;
}

        const CreatureData* ESMManager::findCreature(uint32_t formID) const {
            auto it = m_creatureIndex.find(formID);
            if (it == m_creatureIndex.end()) return nullptr;
            for (const auto& creature : m_files[it->second]->getCreatures()) {
                if (creature.formID == formID) return &creature;
            }
            return nullptr;
        }

const CellData* ESMManager::findCell(uint32_t formID) const {
    auto it = m_cellIndex.find(formID);
    if (it == m_cellIndex.end()) return nullptr;
    for (const auto& cell : m_files[it->second]->getCells()) {
        if (cell.formID == formID) return &cell;
    }
    return nullptr;
}

const WeaponData* ESMManager::findWeapon(uint32_t formID) const {
    auto it = m_weaponIndex.find(formID);
    if (it == m_weaponIndex.end()) return nullptr;
    for (const auto& wpn : m_files[it->second]->getWeapons()) {
        if (wpn.formID == formID) return &wpn;
    }
    return nullptr;
}

const ArmorData* ESMManager::findArmor(uint32_t formID) const {
    auto it = m_armorIndex.find(formID);
    if (it == m_armorIndex.end()) return nullptr;
    for (const auto& arm : m_files[it->second]->getArmors()) {
        if (arm.formID == formID) return &arm;
    }
    return nullptr;
}

const SpellData* ESMManager::findSpell(uint32_t formID) const {
    auto it = m_spellIndex.find(formID);
    if (it == m_spellIndex.end()) return nullptr;
    for (const auto& spl : m_files[it->second]->getSpells()) {
        if (spl.formID == formID) return &spl;
    }
    return nullptr;
}

const EnchantmentData* ESMManager::findEnchantment(uint32_t formID) const {
    auto it = m_enchantmentIndex.find(formID);
    if (it == m_enchantmentIndex.end()) return nullptr;
    for (const auto& ench : m_files[it->second]->getEnchantments()) {
        if (ench.formID == formID) return &ench;
    }
    return nullptr;
}

const MagicEffectData* ESMManager::findMagicEffect(uint32_t formID) const {
    auto it = m_magicEffectIndex.find(formID);
    if (it == m_magicEffectIndex.end()) return nullptr;
    for (const auto& mgef : m_files[it->second]->getMagicEffects()) {
        if (mgef.formID == formID) return &mgef;
    }
    return nullptr;
}

const MagicEffectData* ESMManager::findMagicEffectByEditorID(const std::string& editorID) const {
    auto it = m_magicEffectByEditorID.find(editorID);
    return (it == m_magicEffectByEditorID.end()) ? nullptr : it->second;
}

const SkillData* ESMManager::findSkill(uint32_t formID) const {
    auto it = m_skillIndex.find(formID);
    if (it == m_skillIndex.end()) return nullptr;
    for (const auto& skill : m_files[it->second]->getSkills()) {
        if (skill.formID == formID) return &skill;
    }
    return nullptr;
}

const BirthsignData* ESMManager::findBirthsign(uint32_t formID) const {
    auto it = m_birthsignIndex.find(formID);
    if (it == m_birthsignIndex.end()) return nullptr;
    for (const auto& bs : m_files[it->second]->getBirthsigns()) {
        if (bs.formID == formID) return &bs;
    }
    return nullptr;
}

const ContainerData* ESMManager::findContainer(uint32_t formID) const {
    auto it = m_containerIndex.find(formID);
    if (it == m_containerIndex.end()) return nullptr;
    for (const auto& cont : m_files[it->second]->getContainers()) {
        if (cont.formID == formID) return &cont;
    }
    return nullptr;
}

const LightData* ESMManager::findLight(uint32_t formID) const {
    auto it = m_lightIndex.find(formID);
    if (it == m_lightIndex.end()) return nullptr;
    for (const auto& light : m_files[it->second]->getLights()) {
        if (light.formID == formID) return &light;
    }
    return nullptr;
}

const StaticData* ESMManager::findStatic(uint32_t formID) const {
    auto it = m_staticIndex.find(formID);
    if (it == m_staticIndex.end()) return nullptr;
    for (const auto& stat : m_files[it->second]->getStatics()) {
        if (stat.formID == formID) return &stat;
    }
    return nullptr;
}

const SoundData* ESMManager::findSound(uint32_t formID) const {
    auto it = m_soundIndex.find(formID);
    if (it == m_soundIndex.end()) return nullptr;
    for (const auto& sound : m_files[it->second]->getSounds()) {
        if (sound.formID == formID) return &sound;
    }
    return nullptr;
}

const TreeData* ESMManager::findTree(uint32_t formID) const {
    auto it = m_treeIndex.find(formID);
    if (it == m_treeIndex.end()) return nullptr;
    for (const auto& tree : m_files[it->second]->getTrees()) {
        if (tree.formID == formID) return &tree;
    }
    return nullptr;
}

const FloraData* ESMManager::findFlora(uint32_t formID) const {
    auto it = m_floraIndex.find(formID);
    if (it == m_floraIndex.end()) return nullptr;
    for (const auto& flora : m_files[it->second]->getFloras()) {
        if (flora.formID == formID) return &flora;
    }
    return nullptr;
}

const ActivatorData* ESMManager::findActivator(uint32_t formID) const {
    auto it = m_activatorIndex.find(formID);
    if (it == m_activatorIndex.end()) return nullptr;
    for (const auto& acti : m_files[it->second]->getActivators()) {
        if (acti.formID == formID) return &acti;
    }
    return nullptr;
}

const ApparatusData* ESMManager::findApparatus(uint32_t formID) const {
    auto it = m_apparatusIndex.find(formID);
    if (it == m_apparatusIndex.end()) return nullptr;
    for (const auto& appa : m_files[it->second]->getApparatuses()) {
        if (appa.formID == formID) return &appa;
    }
    return nullptr;
}

const EyesData* ESMManager::findEyes(uint32_t formID) const {
    auto it = m_eyesIndex.find(formID);
    if (it == m_eyesIndex.end()) return nullptr;
    for (const auto& eyes : m_files[it->second]->getEyes()) {
        if (eyes.formID == formID) return &eyes;
    }
    return nullptr;
}

const HairData* ESMManager::findHair(uint32_t formID) const {
    auto it = m_hairIndex.find(formID);
    if (it == m_hairIndex.end()) return nullptr;
    for (const auto& hair : m_files[it->second]->getHairs()) {
        if (hair.formID == formID) return &hair;
    }
    return nullptr;
}

const ClimateData* ESMManager::findClimate(uint32_t formID) const {
    auto it = m_climateIndex.find(formID);
    if (it == m_climateIndex.end()) return nullptr;
    for (const auto& clmt : m_files[it->second]->getClimates()) {
        if (clmt.formID == formID) return &clmt;
    }
    return nullptr;
}

const RegionData* ESMManager::findRegion(uint32_t formID) const {
    auto it = m_regionIndex.find(formID);
    if (it == m_regionIndex.end()) return nullptr;
    for (const auto& regn : m_files[it->second]->getRegions()) {
        if (regn.formID == formID) return &regn;
    }
    return nullptr;
}

const QuestData* ESMManager::findQuest(uint32_t formID) const {
    auto it = m_questIndex.find(formID);
    if (it == m_questIndex.end()) return nullptr;
    for (const auto& qst : m_files[it->second]->getQuests()) {
        if (qst.formID == formID) return &qst;
    }
    return nullptr;
}

const DialogData* ESMManager::findDialog(uint32_t formID) const {
    auto it = m_dialogIndex.find(formID);
    if (it == m_dialogIndex.end()) return nullptr;
    for (const auto& dia : m_files[it->second]->getDialogs()) {
        if (dia.formID == formID) return &dia;
    }
    return nullptr;
}

const LeveledListData* ESMManager::findLeveledList(uint32_t formID) const {
    auto it = m_leveledListIndex.find(formID);
    if (it == m_leveledListIndex.end()) return nullptr;
    for (const auto& ll : m_files[it->second]->getLeveledLists()) {
        if (ll.formID == formID) return &ll;
    }
    return nullptr;
}

const NavMeshData* ESMManager::findNavMesh(uint32_t formID) const {
    auto it = m_navMeshIndex.find(formID);
    if (it == m_navMeshIndex.end()) return nullptr;
    for (const auto& nm : m_files[it->second]->getNavMeshes()) {
        if (nm.formID == formID) return &nm;
    }
    return nullptr;
}

const WorldData* ESMManager::findWorld(uint32_t formID) const {
    auto it = m_worldIndex.find(formID);
    if (it == m_worldIndex.end()) return nullptr;
    for (const auto& w : m_files[it->second]->getWorlds()) {
        if (w.formID == formID) return &w;
    }
    return nullptr;
}

const RaceData* ESMManager::findRace(uint32_t formID) const {
    auto it = m_raceIndex.find(formID);
    if (it == m_raceIndex.end()) return nullptr;
    for (const auto& r : m_files[it->second]->getRaces()) {
        if (r.formID == formID) return &r;
    }
    return nullptr;
}

const ClassData* ESMManager::findClass(uint32_t formID) const {
    auto it = m_classIndex.find(formID);
    if (it == m_classIndex.end()) return nullptr;
    for (const auto& c : m_files[it->second]->getClasses()) {
        if (c.formID == formID) return &c;
    }
    return nullptr;
}

const BookData* ESMManager::findBook(uint32_t formID) const {
    auto it = m_bookIndex.find(formID);
    if (it == m_bookIndex.end()) return nullptr;
    for (const auto& b : m_files[it->second]->getBooks()) {
        if (b.formID == formID) return &b;
    }
    return nullptr;
}

const ClothingData* ESMManager::findClothing(uint32_t formID) const {
    auto it = m_clothingIndex.find(formID);
    if (it == m_clothingIndex.end()) return nullptr;
    for (const auto& c : m_files[it->second]->getClothing()) {
        if (c.formID == formID) return &c;
    }
    return nullptr;
}

const IngredientData* ESMManager::findIngredient(uint32_t formID) const {
    auto it = m_ingredientIndex.find(formID);
    if (it == m_ingredientIndex.end()) return nullptr;
    for (const auto& ing : m_files[it->second]->getIngredients()) {
        if (ing.formID == formID) return &ing;
    }
    return nullptr;
}

const AlchemyData* ESMManager::findAlchemy(uint32_t formID) const {
    auto it = m_alchemyIndex.find(formID);
    if (it == m_alchemyIndex.end()) return nullptr;
    for (const auto& alc : m_files[it->second]->getAlchemy()) {
        if (alc.formID == formID) return &alc;
    }
    return nullptr;
}

const MiscItemData* ESMManager::findMiscItem(uint32_t formID) const {
    auto it = m_miscItemIndex.find(formID);
    if (it == m_miscItemIndex.end()) return nullptr;
    for (const auto& misc : m_files[it->second]->getMiscItems()) {
        if (misc.formID == formID) return &misc;
    }
    return nullptr;
}

const FactionData* ESMManager::findFaction(uint32_t formID) const {
    auto it = m_factionIndex.find(formID);
    if (it == m_factionIndex.end()) return nullptr;
    for (const auto& faction : m_files[it->second]->getFactions()) {
        if (faction.formID == formID) return &faction;
    }
    return nullptr;
}

const script::ScriptData* ESMManager::findScript(uint32_t formID) const {
    auto it = m_scriptIndex.find(formID);
    if (it == m_scriptIndex.end()) return nullptr;
    for (const auto& script : m_files[it->second]->getScripts()) {
        if (script.formID == formID) return &script;
    }
    return nullptr;
}

// ============================================================================
// Phase 64 record lookups
// ============================================================================

const GameSettingData* ESMManager::findGameSetting(const std::string& editorID) const {
    auto it = m_gameSettingIndex.find(editorID);
    if (it == m_gameSettingIndex.end()) return nullptr;
    for (const auto& gmst : m_files[it->second]->getGameSettings()) {
        if (gmst.editorID == editorID) return &gmst;
    }
    return nullptr;
}

const GlobalVariableData* ESMManager::findGlobalVariable(const std::string& editorID) const {
    auto it = m_globalVariableIndex.find(editorID);
    if (it == m_globalVariableIndex.end()) return nullptr;
    for (const auto& glob : m_files[it->second]->getGlobalVariables()) {
        if (glob.editorID == editorID) return &glob;
    }
    return nullptr;
}

const DoorData* ESMManager::findDoor(uint32_t formID) const {
    auto it = m_doorIndex.find(formID);
    if (it == m_doorIndex.end()) return nullptr;
    for (const auto& door : m_files[it->second]->getDoors()) {
        if (door.formID == formID) return &door;
    }
    return nullptr;
}

const AIPackageData* ESMManager::findPackage(uint32_t formID) const {
    auto it = m_packageIndex.find(formID);
    if (it == m_packageIndex.end()) return nullptr;
    for (const auto& pack : m_files[it->second]->getPackages()) {
        if (pack.formID == formID) return &pack;
    }
    return nullptr;
}

const PathGridData* ESMManager::findPathGridForCell(uint32_t cellFormID) const {
    auto it = m_pathGridIndex.find(cellFormID);
    if (it == m_pathGridIndex.end()) return nullptr;
    for (const auto& grid : m_files[it->second]->getPathGrids()) {
        if (grid.cellFormID == cellFormID) return &grid;
    }
    return nullptr;
}

const IdleAnimationData* ESMManager::findIdleAnimation(uint32_t formID) const {
    auto it = m_idleAnimationIndex.find(formID);
    if (it == m_idleAnimationIndex.end()) return nullptr;
    for (const auto& idle : m_files[it->second]->getIdleAnimations()) {
        if (idle.formID == formID) return &idle;
    }
    return nullptr;
}

const KeyData* ESMManager::findKey(uint32_t formID) const {
    auto it = m_keyIndex.find(formID);
    if (it == m_keyIndex.end()) return nullptr;
    for (const auto& key : m_files[it->second]->getKeys()) {
        if (key.formID == formID) return &key;
    }
    return nullptr;
}

const AmmoData* ESMManager::findAmmo(uint32_t formID) const {
    auto it = m_ammoIndex.find(formID);
    if (it == m_ammoIndex.end()) return nullptr;
    for (const auto& ammo : m_files[it->second]->getAmmo()) {
        if (ammo.formID == formID) return &ammo;
    }
    return nullptr;
}

const SigilStoneData* ESMManager::findSigilStone(uint32_t formID) const {
    auto it = m_sigilStoneIndex.find(formID);
    if (it == m_sigilStoneIndex.end()) return nullptr;
    for (const auto& stone : m_files[it->second]->getSigilStones()) {
        if (stone.formID == formID) return &stone;
    }
    return nullptr;
}

const SoulGemData* ESMManager::findSoulGem(uint32_t formID) const {
    auto it = m_soulGemIndex.find(formID);
    if (it == m_soulGemIndex.end()) return nullptr;
    for (const auto& gem : m_files[it->second]->getSoulGems()) {
        if (gem.formID == formID) return &gem;
    }
    return nullptr;
}

const FurnitureData* ESMManager::findFurniture(uint32_t formID) const {
    auto it = m_furnitureIndex.find(formID);
    if (it == m_furnitureIndex.end()) return nullptr;
    for (const auto& furn : m_files[it->second]->getFurniture()) {
        if (furn.formID == formID) return &furn;
    }
    return nullptr;
}

const LandscapeTextureData* ESMManager::findLandscapeTexture(uint32_t formID) const {
    auto it = m_landscapeTextureIndex.find(formID);
    if (it == m_landscapeTextureIndex.end()) return nullptr;
    for (const auto& ltex : m_files[it->second]->getLandscapeTextures()) {
        if (ltex.formID == formID) return &ltex;
    }
    return nullptr;
}

const GrassData* ESMManager::findGrass(uint32_t formID) const {
    auto it = m_grassIndex.find(formID);
    if (it == m_grassIndex.end()) return nullptr;
    for (const auto& grass : m_files[it->second]->getGrass()) {
        if (grass.formID == formID) return &grass;
    }
    return nullptr;
}

const WaterData* ESMManager::findWater(uint32_t formID) const {
    auto it = m_waterIndex.find(formID);
    if (it == m_waterIndex.end()) return nullptr;
    for (const auto& water : m_files[it->second]->getWaters()) {
        if (water.formID == formID) return &water;
    }
    return nullptr;
}

const WeatherData* ESMManager::findWeather(uint32_t formID) const {
    auto it = m_weatherIndex.find(formID);
    if (it == m_weatherIndex.end()) return nullptr;
    for (const auto& weather : m_files[it->second]->getWeathers()) {
        if (weather.formID == formID) return &weather;
    }
    return nullptr;
}

const CombatStyleData* ESMManager::findCombatStyle(uint32_t formID) const {
    auto it = m_combatStyleIndex.find(formID);
    if (it == m_combatStyleIndex.end()) return nullptr;
    for (const auto& style : m_files[it->second]->getCombatStyles()) {
        if (style.formID == formID) return &style;
    }
    return nullptr;
}

const LoadScreenData* ESMManager::findLoadScreen(uint32_t formID) const {
    auto it = m_loadScreenIndex.find(formID);
    if (it == m_loadScreenIndex.end()) return nullptr;
    for (const auto& screen : m_files[it->second]->getLoadScreens()) {
        if (screen.formID == formID) return &screen;
    }
    return nullptr;
}

const EffectShaderData* ESMManager::findEffectShader(uint32_t formID) const {
    auto it = m_effectShaderIndex.find(formID);
    if (it == m_effectShaderIndex.end()) return nullptr;
    for (const auto& shader : m_files[it->second]->getEffectShaders()) {
        if (shader.formID == formID) return &shader;
    }
    return nullptr;
}

const AnimationObjectData* ESMManager::findAnimationObject(uint32_t formID) const {
    auto it = m_animationObjectIndex.find(formID);
    if (it == m_animationObjectIndex.end()) return nullptr;
    for (const auto& anio : m_files[it->second]->getAnimationObjects()) {
        if (anio.formID == formID) return &anio;
    }
    return nullptr;
}

const SubspaceData* ESMManager::findSubspace(uint32_t formID) const {
    auto it = m_subspaceIndex.find(formID);
    if (it == m_subspaceIndex.end()) return nullptr;
    for (const auto& sbsp : m_files[it->second]->getSubspaces()) {
        if (sbsp.formID == formID) return &sbsp;
    }
    return nullptr;
}

ESMManager::DecodeStatistics ESMManager::getDecodeStatistics() const {
    DecodeStatistics stats;
    for (const auto& file : m_files) {
        stats.gameSettings += file->getGameSettings().size();
        stats.globalVariables += file->getGlobalVariables().size();
        stats.doors += file->getDoors().size();
        stats.packages += file->getPackages().size();
        stats.pathGrids += file->getPathGrids().size();
        stats.idleAnimations += file->getIdleAnimations().size();
        stats.keys += file->getKeys().size();
        stats.ammo += file->getAmmo().size();
        stats.sigilStones += file->getSigilStones().size();
        stats.soulGems += file->getSoulGems().size();
        stats.furniture += file->getFurniture().size();
        stats.landscapeTextures += file->getLandscapeTextures().size();
        stats.grass += file->getGrass().size();
        stats.waters += file->getWaters().size();
        stats.weathers += file->getWeathers().size();
        stats.combatStyles += file->getCombatStyles().size();
        stats.loadScreens += file->getLoadScreens().size();
        stats.effectShaders += file->getEffectShaders().size();
        stats.animationObjects += file->getAnimationObjects().size();
        stats.subspaces += file->getSubspaces().size();
    }
    return stats;
}

std::vector<std::pair<uint32_t, uint16_t>> ESMManager::resolveLeveledList(uint32_t listFormID, uint32_t playerLevel) const {
    std::vector<std::pair<uint32_t, uint16_t>> result;
    const LeveledListData* list = findLeveledList(listFormID);
    if (!list) return result;

    // ChanceNone: random chance that nothing is spawned
    if (list->chanceNone > 0) {
        uint8_t roll = static_cast<uint8_t>(oblivion::rng::rand_range(0, 99));
        if (roll < list->chanceNone) {
            return result;  // Nothing selected
        }
    }

    // Flag bit 0: use all entries with level <= playerLevel
    // Flag bit 1: calculate for each item in count
    bool calcAllLevels = (list->flags & 0x01) != 0;

    if (calcAllLevels) {
        // Select all entries whose level requirement is met
        for (const auto& entry : list->entries) {
            if (entry.level <= playerLevel) {
                result.push_back({entry.referencedFormID, entry.count});
            }
        }
    } else {
        // Select the highest-level entry that the player qualifies for
        const LeveledListEntry* best = nullptr;
        for (const auto& entry : list->entries) {
            if (entry.level <= playerLevel) {
                if (!best || entry.level > best->level) {
                    best = &entry;
                }
            }
        }
        if (best) {
            result.push_back({best->referencedFormID, best->count});
        }
    }

    return result;
}

const std::vector<NPCData>& ESMManager::getAllNPCs() const {
    // Return data from last-loaded file (highest priority)
    // For simplicity, use the first file
    if (m_files.empty()) {
        static std::vector<NPCData> empty;
        return empty;
    }
    return m_files.back()->getNPCs();
}

const std::vector<CreatureData>& ESMManager::getAllCreatures() const {
    if (m_files.empty()) {
        static std::vector<CreatureData> empty;
        return empty;
    }
    return m_files.back()->getCreatures();
}

const std::vector<CellData>& ESMManager::getAllCells() const {
    if (m_files.empty()) {
        static std::vector<CellData> empty;
        return empty;
    }
    return m_files.back()->getCells();
}

const std::vector<WeaponData>& ESMManager::getAllWeapons() const {
    if (m_files.empty()) {
        static std::vector<WeaponData> empty;
        return empty;
    }
    return m_files.back()->getWeapons();
}

const std::vector<QuestData>& ESMManager::getAllQuests() const {
    if (m_files.empty()) {
        static std::vector<QuestData> empty;
        return empty;
    }
    return m_files.back()->getQuests();
}

const std::vector<DialogData>& ESMManager::getAllDialogs() const {
    if (m_files.empty()) {
        static std::vector<DialogData> empty;
        return empty;
    }
    return m_files.back()->getDialogs();
}

const std::vector<ReferenceData>& ESMManager::getAllReferences() const {
    if (m_files.empty()) {
        static std::vector<ReferenceData> empty;
        return empty;
    }
    return m_files.back()->getReferences();
}

size_t ESMManager::getNpcReferenceCount() const {
    if (m_files.empty()) return 0;
    return m_files.back()->getNpcReferenceCount();
}

size_t ESMManager::getCreatureReferenceCount() const {
    if (m_files.empty()) return 0;
    return m_files.back()->getCreatureReferenceCount();
}

const std::vector<TerrainData>& ESMManager::getAllTerrains() const {
    if (m_files.empty()) {
        static std::vector<TerrainData> empty;
        return empty;
    }
    return m_files.back()->getTerrains();
}

const std::vector<WorldData>& ESMManager::getAllWorlds() const {
    if (m_files.empty()) {
        static std::vector<WorldData> empty;
        return empty;
    }
    return m_files.back()->getWorlds();
}

const std::vector<SpellData>& ESMManager::getAllSpells() const {
    if (m_files.empty()) {
        static std::vector<SpellData> empty;
        return empty;
    }
    return m_files.back()->getSpells();
}

const std::vector<EnchantmentData>& ESMManager::getAllEnchantments() const {
    if (m_files.empty()) {
        static std::vector<EnchantmentData> empty;
        return empty;
    }
    return m_files.back()->getEnchantments();
}

const std::vector<MagicEffectData>& ESMManager::getAllMagicEffects() const {
    if (m_files.empty()) {
        static std::vector<MagicEffectData> empty;
        return empty;
    }
    return m_files.back()->getMagicEffects();
}

const std::vector<SkillData>& ESMManager::getAllSkills() const {
    if (m_files.empty()) {
        static std::vector<SkillData> empty;
        return empty;
    }
    return m_files.back()->getSkills();
}

const std::vector<BirthsignData>& ESMManager::getAllBirthsigns() const {
    if (m_files.empty()) {
        static std::vector<BirthsignData> empty;
        return empty;
    }
    return m_files.back()->getBirthsigns();
}

const std::vector<ContainerData>& ESMManager::getAllContainers() const {
    if (m_files.empty()) {
        static std::vector<ContainerData> empty;
        return empty;
    }
    return m_files.back()->getContainers();
}

const std::vector<LightData>& ESMManager::getAllLights() const {
    if (m_files.empty()) {
        static std::vector<LightData> empty;
        return empty;
    }
    return m_files.back()->getLights();
}

const std::vector<StaticData>& ESMManager::getAllStatics() const {
    if (m_files.empty()) {
        static std::vector<StaticData> empty;
        return empty;
    }
    return m_files.back()->getStatics();
}

const std::vector<SoundData>& ESMManager::getAllSounds() const {
    if (m_files.empty()) {
        static std::vector<SoundData> empty;
        return empty;
    }
    return m_files.back()->getSounds();
}

const std::vector<TreeData>& ESMManager::getAllTrees() const {
    if (m_files.empty()) {
        static std::vector<TreeData> empty;
        return empty;
    }
    return m_files.back()->getTrees();
}

const std::vector<FloraData>& ESMManager::getAllFloras() const {
    if (m_files.empty()) {
        static std::vector<FloraData> empty;
        return empty;
    }
    return m_files.back()->getFloras();
}

const std::vector<ActivatorData>& ESMManager::getAllActivators() const {
    if (m_files.empty()) {
        static std::vector<ActivatorData> empty;
        return empty;
    }
    return m_files.back()->getActivators();
}

const std::vector<ApparatusData>& ESMManager::getAllApparatuses() const {
    if (m_files.empty()) {
        static std::vector<ApparatusData> empty;
        return empty;
    }
    return m_files.back()->getApparatuses();
}

const std::vector<EyesData>& ESMManager::getAllEyes() const {
    if (m_files.empty()) {
        static std::vector<EyesData> empty;
        return empty;
    }
    return m_files.back()->getEyes();
}

const std::vector<HairData>& ESMManager::getAllHairs() const {
    if (m_files.empty()) {
        static std::vector<HairData> empty;
        return empty;
    }
    return m_files.back()->getHairs();
}

const std::vector<ClimateData>& ESMManager::getAllClimates() const {
    if (m_files.empty()) {
        static std::vector<ClimateData> empty;
        return empty;
    }
    return m_files.back()->getClimates();
}

const std::vector<WeatherData>& ESMManager::getAllWeathers() const {
    if (m_files.empty()) {
        static std::vector<WeatherData> empty;
        return empty;
    }
    return m_files.back()->getWeathers();
}

const std::vector<RegionData>& ESMManager::getAllRegions() const {
    if (m_files.empty()) {
        static std::vector<RegionData> empty;
        return empty;
    }
    return m_files.back()->getRegions();
}

const std::vector<LeveledListData>& ESMManager::getAllLeveledLists() const {
    if (m_files.empty()) {
        static std::vector<LeveledListData> empty;
        return empty;
    }
    return m_files.back()->getLeveledLists();
}

const std::vector<NavMeshData>& ESMManager::getAllNavMeshes() const {
    if (m_files.empty()) {
        static std::vector<NavMeshData> empty;
        return empty;
    }
    return m_files.back()->getNavMeshes();
}

const std::vector<ArmorData>& ESMManager::getAllArmors() const {
    if (m_files.empty()) {
        static std::vector<ArmorData> empty;
        return empty;
    }
    return m_files.back()->getArmors();
}

const std::vector<BookData>& ESMManager::getAllBooks() const {
    if (m_files.empty()) {
        static std::vector<BookData> empty;
        return empty;
    }
    return m_files.back()->getBooks();
}

const std::vector<FactionData>& ESMManager::getAllFactions() const {
    if (m_files.empty()) {
        static std::vector<FactionData> empty;
        return empty;
    }
    return m_files.back()->getFactions();
}

const std::vector<RaceData>& ESMManager::getAllRaces() const {
    if (m_files.empty()) {
        static std::vector<RaceData> empty;
        return empty;
    }
    if (!m_files.back()) {
        LOGE("ESMManager::getAllRaces: last plugin entry is null (plugins=%zu)",
             m_files.size());
        static std::vector<RaceData> empty;
        return empty;
    }
    return m_files.back()->getRaces();
}

const std::vector<ClassData>& ESMManager::getAllClasses() const {
    if (m_files.empty()) {
        static std::vector<ClassData> empty;
        return empty;
    }
    return m_files.back()->getClasses();
}

const std::vector<ClothingData>& ESMManager::getAllClothing() const {
    if (m_files.empty()) {
        static std::vector<ClothingData> empty;
        return empty;
    }
    return m_files.back()->getClothing();
}

const std::vector<IngredientData>& ESMManager::getAllIngredients() const {
    if (m_files.empty()) {
        static std::vector<IngredientData> empty;
        return empty;
    }
    return m_files.back()->getIngredients();
}

const std::vector<AlchemyData>& ESMManager::getAllAlchemy() const {
    if (m_files.empty()) {
        static std::vector<AlchemyData> empty;
        return empty;
    }
    return m_files.back()->getAlchemy();
}

const std::vector<MiscItemData>& ESMManager::getAllMiscItems() const {
    if (m_files.empty()) {
        static std::vector<MiscItemData> empty;
        return empty;
    }
    return m_files.back()->getMiscItems();
}

const std::vector<RoadData>& ESMManager::getAllRoads() const {
    if (m_files.empty()) {
        static std::vector<RoadData> empty;
        return empty;
    }
    return m_files.back()->getRoads();
}

const std::vector<script::ScriptData>& ESMManager::getAllScripts() const {
    if (m_files.empty()) {
        static std::vector<script::ScriptData> empty;
        return empty;
    }
    return m_files.back()->getScripts();
}

const ReferenceData* ESMManager::findReference(uint32_t formID) const {
    if (formID == 0) return nullptr;
    for (auto it = m_files.rbegin(); it != m_files.rend(); ++it) {
        if (!*it) continue;
        for (const auto& ref : (*it)->getReferences()) {
            if (ref.formID == formID) return &ref;
        }
    }
    return nullptr;
}

namespace {
const ESMManager* g_activeEsmManager = nullptr;
}  // namespace

void setActiveESMManager(const ESMManager* manager) {
    g_activeEsmManager = manager;
}

const ESMManager* activeESMManager() {
    return g_activeEsmManager;
}

} // namespace oblivion
