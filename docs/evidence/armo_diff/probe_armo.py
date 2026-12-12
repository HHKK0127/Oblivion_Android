#!/usr/bin/env python3
"""Read-only probe: first ARMO records in Oblivion.esm (#C).

Walks the TES4 record tree just far enough to print subrecord tags/sizes and the
DATA/BMDT bytes. No parsing judgements; no writes.
"""
import struct
import sys

ESM = "/mnt/d/RE/Oblivion.esm"


def walk(data, start, end, out, limit):
    pos = start
    while pos + 20 <= end and len(out) < limit:
        rec_type = data[pos:pos + 4]
        size = struct.unpack_from("<I", data, pos + 4)[0]
        if rec_type == b"GRUP":
            walk(data, pos + 20, min(end, pos + size), out, limit)
            pos += size
            continue
        if rec_type == b"ARMO":
            out.append((pos, size))
            if len(out) >= limit:
                return
        pos += 20 + size


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else ESM
    data = open(path, "rb").read()
    found = []
    walk(data, 0, len(data), found, 3)
    print(f"file={path} size={len(data)} armo_found={len(found)}")
    for pos, size in found:
        form_id = struct.unpack_from("<I", data, pos + 12)[0]
        print(f"\nARMO 0x{form_id:08X} @0x{pos:x} size={size}")
        end = pos + 20 + size
        p = pos + 20
        while p + 6 <= end:
            tag = data[p:p + 4]
            sz = struct.unpack_from("<H", data, p + 4)[0]
            body = data[p + 6:p + 6 + sz]
            hexs = body.hex(" ") if tag in (b"DATA", b"BMDT", b"ANAM", b"ENAM") else ""
            print(f"  {tag.decode('latin1')} size={sz:3d} {hexs[:80]}")
            p += 6 + sz


if __name__ == "__main__":
    main()
