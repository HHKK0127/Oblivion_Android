#!/usr/bin/env python3
"""Read-only probe: every ARMO subrecord the port now reads (#267).

Walks the whole ESM, counts subrecord presence and sizes, and prints the first
few records with SCRI / ANAM / MOD2-4 / ICON / ICO2 / flag 0x400. No writes.
"""
import collections
import struct
import sys

ESM = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm"

TAGS = (b"SCRI", b"ANAM", b"MOD2", b"MOD3", b"MOD4", b"MODB", b"MO2B", b"MO3B",
        b"MO4B", b"MODT", b"MO2T", b"MO3T", b"MO4T", b"ICON", b"ICO2")


def walk(data, start, end, out):
    pos = start
    while pos + 20 <= end:
        rec_type = data[pos:pos + 4]
        size = struct.unpack_from("<I", data, pos + 4)[0]
        if rec_type == b"GRUP":
            walk(data, pos + 20, min(end, pos + size), out)
            pos += size
            continue
        if rec_type == b"ARMO":
            out.append(pos)
        pos += 20 + size


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else ESM
    data = open(path, "rb").read()
    records = []
    walk(data, 0, len(data), records)

    present = collections.Counter()
    t_sizes = collections.Counter()
    quest = 0
    samples = []
    for pos in records:
        size = struct.unpack_from("<I", data, pos + 4)[0]
        flags = struct.unpack_from("<I", data, pos + 8)[0]
        form_id = struct.unpack_from("<I", data, pos + 12)[0]
        if flags & 0x400:
            quest += 1
        end = pos + 20 + size
        p = pos + 20
        subs = {}
        while p + 6 <= end:
            tag = data[p:p + 4]
            sz = struct.unpack_from("<H", data, p + 4)[0]
            subs[tag] = data[p + 6:p + 6 + sz]
            p += 6 + sz
        for tag in TAGS:
            if tag in subs:
                present[tag] += 1
        for tag in (b"MODT", b"MO2T", b"MO3T", b"MO4T"):
            if tag in subs:
                t_sizes[(tag.decode(), len(subs[tag]))] += 1
        if len(samples) < 3:
            samples.append((form_id, flags, subs))

    print(f"file={path} armo={len(records)} quest_flag_0x400={quest}")
    print("present:", {t.decode(): n for t, n in sorted(present.items())})
    print("modt_sizes:", dict(sorted(t_sizes.items())))

    for form_id, flags, subs in samples:
        def text(tag):
            raw = subs.get(tag.encode(), b"")
            return raw.split(b"\0")[0].decode("latin1", "replace")
        def u32(tag):
            raw = subs.get(tag.encode(), b"")
            return f"0x{struct.unpack_from('<I', raw)[0]:08X}" if len(raw) >= 4 else "-"
        def text_hex(tag):
            raw = subs.get(tag.encode(), b"")
            return raw[:24].hex(" ") if raw else "-"
        print(f"\nARMO 0x{form_id:08X} flags=0x{flags:08X}")
        print(f"  SCRI={u32('SCRI')} ANAM={text_hex('ANAM')} ICON={text('ICON')} ICO2={text('ICO2')}")
        print(f"  MOD2={text('MOD2')} MOD3={text('MOD3')} MOD4={text('MOD4')}")
        print(f"  MODB={u32('MODB')} MO2B={u32('MO2B')} MO3B={u32('MO3B')} MO4B={u32('MO4B')}")
        print(f"  MODT={text_hex('MODT')}")


if __name__ == "__main__":
    main()
