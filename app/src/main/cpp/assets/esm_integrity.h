#pragma once

// Structural completeness checks for a loose (on-disk) plugin (#18).
//
// A loose plugin can be a copy in progress. The settle heuristic (size and
// mtime unchanged for kLooseEsmStableMs) can be fooled by a copy that pauses
// for longer than the window: the file then looks stable at a partial size, and
// hasTes4Header() only inspects the head. An ESM is self-describing, so walking
// every record/GRUP and requiring the consumed length to equal the file length
// rejects a truncated tail structurally, independent of mtime's one-second
// granularity or of a known expected size.
//
// Layout (measured on the real Oblivion.esm and pinned by
// rust/crates/esm-parser/src/lib.rs and esm_reader.h):
//   record header = tag(4) + dataSize(4) + flags(4) + formID(4) + ver(2) + unk(2)
//   GRUP header   = "GRUP"(4) + groupSize(4) + label(4) + groupType(4) + stamp(2) + unk(2)
// Both headers are 20 bytes. A record occupies 20 + dataSize bytes; dataSize is
// the on-disk payload size, so a compressed record's 4-byte decompressed-size
// prefix is already counted and the flags need not be inspected. A GRUP's
// groupSize INCLUDES its own 20-byte header (it is not the byte count after the
// header), so a group advances by groupSize.
//
// Measured on Oblivion.esm (277,504,985 B, 1,167,017 records / 85,079 groups):
// a walk with (record 20, GRUP 20, groupSize includes header) lands on EOF
// exactly, while (24,24), (20,24) and (24,20) all fail. 24 is a Skyrim-family
// header; Oblivion is 20.
//
// Detection limit: a copy cut at an exact record or GRUP boundary is
// structurally complete, and the format has no file-level length or checksum,
// so this function accepts it. Only truncation that cuts a header or payload
// (and therefore overruns some size) is caught. Skipping a GRUP by its
// groupSize is enough for that: a cut inside a group makes the group's size
// exceed the remaining bytes. A zero-filled tail left by a preallocating copy
// that happens to land on a 20-byte multiple also parses as empty records and
// is not caught; that needs an expected-size check, which a loose file has no
// source for.
//
// Scope: Oblivion (TES4) only. A 16-byte Morrowind header fails the 20-byte
// gate by design; do not reuse this for Morrowind plugins.

#include <cstddef>
#include <cstdint>

// How long a loose plugin's size and mtime must stay unchanged before it is
// read. Single source of truth for AssetManager::LOOSE_ESM_STABLE_MS.
constexpr long long kLooseEsmStableMs = 1500;

constexpr std::size_t kRecordHeaderSize = 20;
constexpr std::size_t kGrupHeaderSize = 20;

// True when the observed stat is unchanged from the previous observation and
// has been stable for at least kLooseEsmStableMs.
inline bool isStableStat(long long prevSize, long long prevMtime,
                         long long curSize, long long curMtime,
                         long long elapsedMs) {
    return prevSize == curSize && prevMtime == curMtime &&
           elapsedMs >= kLooseEsmStableMs;
}

namespace esm_integrity_detail {

inline uint32_t readU32le(const uint8_t* p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

// True for the 4 bytes at h. GRUP is the only tag treated specially (it is a
// container); every other tag is a record and advances by 20 + dataSize, so the
// leading TES4 record needs no special case and no tag whitelist is involved.
inline bool isGroupTag(const uint8_t* h) {
    return h[0] == 'G' && h[1] == 'R' && h[2] == 'U' && h[3] == 'P';
}

}  // namespace esm_integrity_detail

// True when `data` is a complete, self-describing TES4 plugin: a leading TES4
// record followed by records/GRUPs that exactly fill the buffer. A truncated
// tail fails because the final element would run past the end.
inline bool walkRecordsComplete(const uint8_t* data, std::size_t size) {
    using namespace esm_integrity_detail;
    if (data == nullptr || size < kRecordHeaderSize) {
        return false;
    }
    if (!(data[0] == 'T' && data[1] == 'E' && data[2] == 'S' && data[3] == '4')) {
        return false;
    }
    std::size_t pos = 0;
    while (pos < size) {
        const std::size_t remaining = size - pos;
        if (remaining < kRecordHeaderSize) {
            return false;                   // 1..19 trailing bytes cannot be an element
        }
        const uint8_t* h = data + pos;
        if (isGroupTag(h)) {
            // GRUP: groupSize INCLUDES its own 20-byte header, so the whole
            // region advances by groupSize alone. This is deliberately
            // asymmetric with the record branch below - the format defines the
            // two sizes differently (a record's dataSize is the payload after
            // the header; a group's groupSize is the entire group). Do not
            // "unify" the two advances into 20 + size: that overshoots every
            // group by 20 bytes and breaks the real Oblivion.esm.
            const std::size_t groupSize = readU32le(h + 4);
            // groupSize is a u32 read from disk, so it cannot overflow size_t.
            // Below 20 it cannot even cover its own header (and 0 would not
            // advance the loop); over `remaining` the file was cut inside the
            // group. Either way the plugin is incomplete.
            if (groupSize < kGrupHeaderSize || groupSize > remaining) {
                return false;
            }
            pos += groupSize;
        } else {
            // Record: dataSize is the on-disk payload size after the 20-byte
            // header, so the element occupies 20 + dataSize. The asymmetry with
            // the GRUP branch above is a property of the format, not a bug.
            const std::size_t dataSize = readU32le(h + 4);
            // Compare before adding so 20 + dataSize cannot wrap on 32-bit.
            if (dataSize > remaining - kRecordHeaderSize) {
                return false;               // record body runs past the buffer
            }
            pos += kRecordHeaderSize + dataSize;
        }
    }
    return pos == size;                     // no gap and no overrun at the tail
}
