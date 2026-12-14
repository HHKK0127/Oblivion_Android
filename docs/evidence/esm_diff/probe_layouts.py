#!/usr/bin/env python3
"""Read-only probe for the #ESM-diff record layouts (CLAS/WEAP/CONT).

Prints DATA sizes/counts and decoded fields for the first few records so the
esm_reader fixes can be checked against the shipped Oblivion.esm.
"""
import collections
import struct
import sys

ESM = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm"


def walk(data, start, end, out):
    pos = start
    while pos + 20 <= end:
        t = data[pos:pos + 4]
        size = struct.unpack_from("<I", data, pos + 4)[0]
        if t == b"GRUP":
            walk(data, pos + 20, min(end, pos + size), out)
            pos += size
            continue
        out.setdefault(t, []).append(pos)
        pos += 20 + size


def subs(data, pos):
    size = struct.unpack_from("<I", data, pos + 4)[0]
    end = pos + 20 + size
    p = pos + 20
    out = []
    while p + 6 <= end:
        tag = data[p:p + 4]
        sz = struct.unpack_from("<H", data, p + 4)[0]
        out.append((tag, data[p + 6:p + 6 + sz]))
        p += 6 + sz
    return out


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else ESM
    data = open(path, "rb").read()
    recs = collections.defaultdict(list)
    walk(data, 0, len(data), recs)

    clas = recs[b"CLAS"]
    sizes = collections.Counter()
    for p in clas:
        for t, b in subs(data, p):
            if t == b"DATA":
                sizes[len(b)] += 1
    print(f"CLAS records={len(clas)} DATA_sizes={dict(sizes)}")
    shown = 0
    for p in clas:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        for t, b in subs(data, p):
            if t == b"DATA" and len(b) >= 0x2B and shown < 3:
                attrs = struct.unpack_from("<II", b, 0)
                skills = struct.unpack_from("<7I", b, 0x0C)
                flags, services = struct.unpack_from("<II", b, 0x28)
                teaches = struct.unpack_from("<b", b, 0x30)[0]
                print(f"  CLAS 0x{fid:08X} DATA={len(b)} attrs={attrs} skills={skills} flags=0x{flags:X} "
                      f"services=0x{services:X} teaches={teaches}")
                shown += 1

    weap = recs[b"WEAP"]
    print(f"\nWEAP records={len(weap)}")
    for p, i in zip(weap, range(3)):
        fid = struct.unpack_from("<I", data, p + 12)[0]
        for t, b in subs(data, p):
            if t == b"DATA":
                typ, pad = b[0], b[1:4].hex()
                speed, reach = struct.unpack_from("<ff", b, 4)
                ignores, value, health = struct.unpack_from("<III", b, 12)
                weight, = struct.unpack_from("<f", b, 24)
                damage, = struct.unpack_from("<H", b, 28)
                print(f"  WEAP 0x{fid:08X} DATA={len(b)} type={typ} pad={pad} speed={speed:.2f} reach={reach:.2f} "
                      f"ignores={ignores} value={value} health={health} weight={weight:.2f} damage={damage}")

    cont = recs[b"CONT"]
    print(f"\nCONT records={len(cont)}")
    for p, i in zip(cont, range(3)):
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        d = dict((t, b) for t, b in pairs)
        first_cnto = next((b for t, b in pairs if t == b"CNTO"), b"")
        if b"DATA" in d:
            b = d[b"DATA"]
            flags = b[0]
            weight, = struct.unpack_from("<f", b, 1)
            print(f"  CONT 0x{fid:08X} DATA={len(b)} flags=0x{flags:X} weight={weight:.2f} "
                  f"SNAM={d.get(b'SNAM', b'').hex()} QNAM={d.get(b'QNAM', b'').hex()} "
                  f"CNTO_first={first_cnto[:8].hex()}")


if __name__ == "__main__":
    main()
