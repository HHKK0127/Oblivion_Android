#!/usr/bin/env python3
"""Read-only probe: CLAS / SPEL / BOOK / ACTI against shipped Oblivion.esm."""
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

    # ---------------- CLAS ----------------
    clas = recs[b"CLAS"]
    dsizes = collections.Counter()
    flags4 = collections.Counter()
    services = collections.Counter()
    teaches = collections.Counter()
    maxlvl = collections.Counter()
    tail_nonzero = collections.Counter()
    for p in clas:
        for t, b in subs(data, p):
            if t != b"DATA":
                continue
            dsizes[len(b)] += 1
            if len(b) >= 0x2C:
                f = struct.unpack_from("<I", b, 0x28)[0]
                flags4[f] += 1
                for off in (0x29, 0x2A, 0x2B):
                    if b[off] != 0:
                        tail_nonzero[off] += 1
            if len(b) >= 0x30:
                services[struct.unpack_from("<I", b, 0x2C)[0]] += 1
            if len(b) >= 0x32:
                teaches[struct.unpack_from("<b", b, 0x30)[0]] += 1
                maxlvl[b[0x31]] += 1
    print(f"CLAS records={len(clas)} DATA_sizes={dict(dsizes)}")
    print(f"  flags_u32@{0x28:#x}: {sorted(flags4.items())}")
    print(f"  flags bytes 0x29..0x2B nonzero counts: {dict(tail_nonzero)}")
    print(f"  services@{0x2C:#x}: {sorted(services.items())}")
    print(f"  teaches@0x30: {sorted(teaches.items())}")
    print(f"  max@0x31: {sorted(maxlvl.items())}")

    # ---------------- SPEL ----------------
    spel = recs[b"SPEL"]
    spit_sizes = collections.Counter()
    spit_types = collections.Counter()
    spit_levels = collections.Counter()
    spit_flags = collections.Counter()
    spit_flags_hi = collections.Counter()
    scit = collections.Counter()
    scit_after_full = 0
    scit_samples = []
    efit_sizes = collections.Counter()
    for p in spel:
        pairs = subs(data, p)
        for i, (t, b) in enumerate(pairs):
            if t == b"SPIT":
                spit_sizes[len(b)] += 1
                if len(b) >= 16:
                    typ, cost, lvl = struct.unpack_from("<III", b, 0)
                    spit_types[typ] += 1
                    spit_levels[lvl] += 1
                    spit_flags[b[12]] += 1
                    for off in (13, 14, 15):
                        if b[off] != 0:
                            spit_flags_hi[off] += 1
            elif t == b"EFIT":
                efit_sizes[len(b)] += 1
            elif t == b"SCIT":
                scit[len(b)] += 1
                if len(scit_samples) < 3:
                    scit_samples.append(b.hex())
                if i + 1 < len(pairs) and pairs[i + 1][0] == b"FULL":
                    scit_after_full += 1
    print(f"\nSPEL records={len(spel)}")
    print(f"  SPIT sizes={dict(spit_sizes)} types={sorted(spit_types.items())}")
    print(f"  SPIT levels={sorted(spit_levels.items())}")
    print(f"  SPIT flags@12={sorted(spit_flags.items())} hi-nonzero={dict(spit_flags_hi)}")
    print(f"  SCIT sizes={dict(scit)} followed_by_FULL={scit_after_full} samples={scit_samples}")
    print(f"  EFIT sizes={dict(efit_sizes)}")

    # ---------------- BOOK ----------------
    book = recs[b"BOOK"]
    book_tags = collections.Counter()
    book_sizes = collections.defaultdict(collections.Counter)
    icon_samples = []
    scri_samples = []
    enam_samples = []
    anam_samples = []
    for p in book:
        pairs = subs(data, p)
        for t, b in pairs:
            book_tags[t] += 1
            book_sizes[t][len(b)] += 1
            if t == b"ICON" and len(icon_samples) < 3:
                icon_samples.append(b)
            if t == b"SCRI" and len(scri_samples) < 5:
                scri_samples.append(b.hex())
            if t == b"ENAM" and len(enam_samples) < 5:
                enam_samples.append(b.hex())
            if t == b"ANAM" and len(anam_samples) < 5:
                anam_samples.append(b.hex())
    print(f"\nBOOK records={len(book)}")
    for tag in (b"ICON", b"SCRI", b"ENAM", b"ANAM", b"MODL", b"MODB", b"MODT", b"DESC", b"DATA"):
        print(f"  {tag.decode()} n={book_tags.get(tag,0)} sizes={dict(book_sizes.get(tag,{}))}")
    print(f"  ICON samples={icon_samples}")
    print(f"  SCRI samples={scri_samples}")
    print(f"  ENAM samples={enam_samples}")
    print(f"  ANAM samples={anam_samples}")

    # ---------------- ACTI ----------------
    acti = recs[b"ACTI"]
    acti_tags = collections.Counter()
    acti_sizes = collections.defaultdict(collections.Counter)
    snam_samples = []
    for p in acti:
        for t, b in subs(data, p):
            acti_tags[t] += 1
            acti_sizes[t][len(b)] += 1
            if t == b"SNAM" and len(snam_samples) < 5:
                snam_samples.append(b.hex())
    print(f"\nACTI records={len(acti)}")
    for tag in (b"SCRI", b"SNAM", b"MODL", b"MODB", b"MODT", b"FULL"):
        print(f"  {tag.decode()} n={acti_tags.get(tag,0)} sizes={dict(acti_sizes.get(tag,{}))}")
    print(f"  SNAM samples={snam_samples}")


if __name__ == "__main__":
    main()
