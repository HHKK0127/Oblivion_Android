// Structural completeness tests - see esm_integrity_tests.h for the rationale.

#include "esm_integrity_tests.h"

#include "../assets/esm_integrity.h"

#include <chrono>
#include <cstdint>

namespace {

using Bytes = std::vector<uint8_t>;

void putU32(Bytes& b, uint32_t v) {
    b.push_back(static_cast<uint8_t>(v & 0xFF));
    b.push_back(static_cast<uint8_t>((v >> 8) & 0xFF));
    b.push_back(static_cast<uint8_t>((v >> 16) & 0xFF));
    b.push_back(static_cast<uint8_t>((v >> 24) & 0xFF));
}

// A record header is exactly 20 bytes:
// tag(4) + dataSize(4) + flags(4) + formID(4) + version(2) + unknown(2).
void putRecordHeader(Bytes& b, const char tag[4], uint32_t dataSize,
                     uint32_t flags = 0) {
    b.insert(b.end(), tag, tag + 4);
    putU32(b, dataSize);   // dataSize (on-disk payload size, 4-byte prefix included)
    putU32(b, flags);
    putU32(b, 0x1234);     // formID
    putU32(b, 0);          // version(2) + unknown(2)
}

void appendRecord(Bytes& b, const char tag[4], uint32_t dataSize,
                  uint8_t fill = 0, uint32_t flags = 0) {
    putRecordHeader(b, tag, dataSize, flags);
    b.insert(b.end(), dataSize, fill);
}

// A GRUP header is exactly 20 bytes:
// "GRUP"(4) + groupSize(4) + label(4) + groupType(4) + stamp(2) + unknown(2).
// groupSize INCLUDES this 20-byte header (measured on the real Oblivion.esm).
void appendGroup(Bytes& b, uint32_t label, uint32_t groupType,
                 const Bytes& children) {
    b.insert(b.end(), {'G', 'R', 'U', 'P'});
    putU32(b, static_cast<uint32_t>(kGrupHeaderSize + children.size()));
    putU32(b, label);
    putU32(b, groupType);
    putU32(b, 0);          // stamp(2) + unknown(2)
    b.insert(b.end(), children.begin(), children.end());
}

// A minimal, complete plugin: an empty TES4 record plus a Top group holding one
// record.
Bytes validPlugin() {
    Bytes b;
    appendRecord(b, "TES4", 0);
    Bytes inner;
    appendRecord(inner, "GMST", 4, 0xAA);
    appendGroup(b, 0x00000000u, 0u /*Top*/, inner);
    return b;
}

}  // namespace

void EsmIntegrityTests::record(const std::string& name, bool passed,
                               const std::string& msg, float ms) {
    results.push_back({name, passed, msg, ms});
}

int EsmIntegrityTests::getPassCount() const {
    int n = 0;
    for (const auto& r : results) if (r.passed) n++;
    return n;
}

int EsmIntegrityTests::getFailCount() const {
    int n = 0;
    for (const auto& r : results) if (!r.passed) n++;
    return n;
}

std::string EsmIntegrityTests::getSummary() const {
    return "ESM Integrity Test Results\n"
           "Total: " + std::to_string(results.size()) +
           " | Pass: " + std::to_string(getPassCount()) +
           " | Fail: " + std::to_string(getFailCount());
}

bool EsmIntegrityTests::runAllTests() {
    results.clear();
    const auto t0 = std::chrono::high_resolution_clock::now();

    // 1. The time gate: unchanged + settled is stable; unchanged + too soon is
    //    not; any size or mtime change re-arms.
    record("unchanged and settled is stable",
           isStableStat(100, 5, 100, 5, kLooseEsmStableMs));
    record("unchanged but too soon is not stable",
           !isStableStat(100, 5, 100, 5, kLooseEsmStableMs - 1));
    record("size change is not stable",
           !isStableStat(100, 5, 101, 5, kLooseEsmStableMs * 10));
    record("mtime change is not stable",
           !isStableStat(100, 5, 100, 6, kLooseEsmStableMs * 10));

    // 2. A complete plugin walks exactly. Passing here also pins the canonical
    //    interpretation: appendGroup writes groupSize including its 20-byte
    //    header, so a header-exclusive reading would overrun and fail.
    {
        const Bytes full = validPlugin();
        record("complete plugin accepted",
               walkRecordsComplete(full.data(), full.size()),
               "size=" + std::to_string(full.size()));
    }

    // 3. The #18 regression: drop the last 32 bytes and the tail must fail.
    {
        Bytes full = validPlugin();
        const size_t before = full.size();
        if (full.size() > 32) full.resize(full.size() - 32);
        record("truncated tail rejected",
               before > 32 && !walkRecordsComplete(full.data(), full.size()),
               "size=" + std::to_string(full.size()) + " of " + std::to_string(before));
    }

    // 4. Nested groups (Top > World > record) with an exact length are accepted.
    {
        Bytes b;
        appendRecord(b, "TES4", 0);
        Bytes leaf;
        appendRecord(leaf, "CELL", 8, 0x11);
        Bytes world;
        appendGroup(world, 0x00000001u, 1u /*World*/, leaf);
        appendGroup(b, 0x00000000u, 0u /*Top*/, world);
        record("nested groups accepted",
               walkRecordsComplete(b.data(), b.size()),
               "size=" + std::to_string(b.size()));
    }

    // 5. A record whose dataSize runs past the end is rejected.
    {
        Bytes b;
        appendRecord(b, "TES4", 0);
        putRecordHeader(b, "GMST", 100);   // claims 100 bytes...
        b.insert(b.end(), 4, 0x00);        // ...only 4 present
        record("overrunning record rejected",
               !walkRecordsComplete(b.data(), b.size()));
    }

    // 6. A GRUP whose groupSize is below the 20-byte header is rejected. The
    //    loop's own "remaining < 20" guard already rejects the acceptance path,
    //    so what this guard really prevents is a non-advancing loop: groupSize
    //    of 0 would leave pos unchanged forever. The fixture therefore uses 0
    //    (must return, not hang) and 8 (advances 8, leaves 12, rejected).
    {
        Bytes zeroSize;
        appendRecord(zeroSize, "TES4", 0);
        zeroSize.insert(zeroSize.end(), {'G', 'R', 'U', 'P'});
        putU32(zeroSize, 0);               // < 20, and would not advance
        putU32(zeroSize, 0);
        putU32(zeroSize, 0);
        putU32(zeroSize, 0);

        Bytes undersized;
        appendRecord(undersized, "TES4", 0);
        undersized.insert(undersized.end(), {'G', 'R', 'U', 'P'});
        putU32(undersized, 8);             // < 20
        putU32(undersized, 0);
        putU32(undersized, 0);
        putU32(undersized, 0);

        record("undersized group rejected",
               zeroSize.size() == 40 && undersized.size() == 40 &&
               !walkRecordsComplete(zeroSize.data(), zeroSize.size()) &&
               !walkRecordsComplete(undersized.data(), undersized.size()),
               "zero=40 undersized=40");
    }

    // 7. A non-TES4 head, a short buffer and a null buffer are rejected.
    {
        Bytes b;
        appendRecord(b, "GRUP", 0);        // first tag is not TES4
        record("non-TES4 head rejected",
               !walkRecordsComplete(b.data(), b.size()));
        record("short buffer rejected",
               !walkRecordsComplete(b.data(), 19));
        record("null buffer rejected",
               !walkRecordsComplete(nullptr, 0));
    }

    // 8. A compressed record (flags bit 0x00040000) carries its 4-byte
    //    decompressed size inside dataSize. The walk skips 20 + dataSize and
    //    never reads flags, so this must be accepted; a failure here would mean
    //    the size is being interpreted after decompression.
    {
        Bytes b;
        appendRecord(b, "TES4", 0);
        const uint32_t payload = 4 + 8;    // 4-byte decompressed size + 8 bytes
        appendRecord(b, "PGRD", payload, 0x5A, 0x00040000u);
        record("compressed record accepted",
               walkRecordsComplete(b.data(), b.size()),
               "size=" + std::to_string(b.size()));
    }

    // 9. Cutting inside a GRUP makes its groupSize exceed the remaining bytes.
    //    The GRUP is not descended into; the overrun is what catches the cut.
    {
        Bytes full = validPlugin();
        const size_t before = full.size();
        if (full.size() > 4) full.resize(full.size() - 4);
        record("cut inside group rejected",
               before > 4 && !walkRecordsComplete(full.data(), full.size()),
               "size=" + std::to_string(full.size()) + " of " + std::to_string(before));
    }

    // 10. A cut at an exact element boundary is structurally complete and is
    //     accepted. This documents the known detection limit, not a bug: the
    //     TES4-only file is one complete 20-byte record, and the TES4 + group
    //     file ends exactly on a group boundary.
    {
        Bytes tes4Only;
        appendRecord(tes4Only, "TES4", 0);
        Bytes headAndGroup;
        appendRecord(headAndGroup, "TES4", 0);
        Bytes inner;
        appendRecord(inner, "GMST", 4, 0xAA);
        appendGroup(headAndGroup, 0u, 0u, inner);
        record("cut on element boundary accepted (known limit)",
               walkRecordsComplete(tes4Only.data(), tes4Only.size()) &&
               walkRecordsComplete(headAndGroup.data(), headAndGroup.size()),
               "tes4=" + std::to_string(tes4Only.size()) +
               " tes4+group=" + std::to_string(headAndGroup.size()));
    }

    // 11. Trailing bytes 1..19 cannot be an element (the smallest is 20 bytes),
    //     so every one of them is rejected. 0 leftover is the accepted case
    //     from #2.
    {
        bool allRejected = true;
        for (size_t pad = 1; pad <= 19; ++pad) {
            Bytes b = validPlugin();
            b.insert(b.end(), pad, 0x00);
            if (walkRecordsComplete(b.data(), b.size())) {
                allRejected = false;
            }
        }
        record("trailing 1..19 bytes rejected", allRejected);
    }

    // 12. A final 20-byte record with an empty body is complete. There is no
    //     tag whitelist: any 4-byte tag with dataSize 0 is one element.
    {
        Bytes b;
        appendRecord(b, "TES4", 0);
        appendRecord(b, "GMST", 0);
        record("20-byte empty record accepted",
               walkRecordsComplete(b.data(), b.size()),
               "size=" + std::to_string(b.size()));
    }

    // 13. Group size is region-inclusive, not header-exclusive: the same group
    //     written as (20 + children) is accepted; written as (children only) it
    //     ends 20 bytes early and the leftover is payload fill, which cannot be
    //     a record header, so it is rejected.
    {
        Bytes inner;
        appendRecord(inner, "GMST", 40, 0xAA);   // 60 bytes of child region

        Bytes inclusive;
        appendRecord(inclusive, "TES4", 0);
        appendGroup(inclusive, 0u, 0u, inner);

        Bytes exclusive;
        appendRecord(exclusive, "TES4", 0);
        exclusive.insert(exclusive.end(), {'G', 'R', 'U', 'P'});
        putU32(exclusive, static_cast<uint32_t>(inner.size()));  // header left out
        putU32(exclusive, 0);
        putU32(exclusive, 0);
        putU32(exclusive, 0);
        exclusive.insert(exclusive.end(), inner.begin(), inner.end());

        record("group size includes its header",
               walkRecordsComplete(inclusive.data(), inclusive.size()) &&
               !walkRecordsComplete(exclusive.data(), exclusive.size()),
               "inclusive=" + std::to_string(inclusive.size()) +
               " exclusive=" + std::to_string(exclusive.size()));
    }

    // 14. An empty GRUP (groupSize == 20, its header alone) that ends at EOF
    //     is accepted. This pins the asymmetry between the two branches: the
    //     group advances by groupSize alone, so it lands exactly at the end.
    //     If the record rule (20 + size) were applied to the group, the walk
    //     would overshoot by 20 and reject. Together with "advance 24 instead
    //     of 20 for records" this locks both directions.
    {
        Bytes b;
        appendRecord(b, "TES4", 0);
        Bytes empty;
        appendGroup(b, 0u, 0u, empty);
        record("empty group at EOF accepted",
               b.size() == 40 && walkRecordsComplete(b.data(), b.size()),
               "size=" + std::to_string(b.size()));
    }

    const auto t1 = std::chrono::high_resolution_clock::now();
    const float ms = std::chrono::duration<float, std::milli>(t1 - t0).count();
    if (!results.empty()) results.back().durationMs = ms;
    return getFailCount() == 0;
}
