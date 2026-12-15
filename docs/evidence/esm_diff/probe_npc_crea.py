#!/usr/bin/env python3
"""Read-only probe: NPC_ and CREA layouts in shipped Oblivion.esm (compressed-aware)."""
import collections
import struct
import sys
import zlib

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


def payload(data, pos):
    size = struct.unpack_from("<I", data, pos + 4)[0]
    flags = struct.unpack_from("<I", data, pos + 8)[0]
    raw = data[pos + 20:pos + 20 + size]
    if flags & 0x40000:
        return zlib.decompress(raw[4:])
    return raw


def subs(data, pos):
    body = payload(data, pos)
    p = 0
    out = []
    while p + 6 <= len(body):
        tag = body[p:p + 4]
        sz = struct.unpack_from("<H", body, p + 4)[0]
        out.append((tag, body[p + 6:p + 6 + sz]))
        p += 6 + sz
    return out


def z(b):
    return b.split(b"\0", 1)[0].decode("latin1", "replace")


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else ESM
    data = open(path, "rb").read()
    recs = collections.defaultdict(list)
    walk(data, 0, len(data), recs)

    for tag in (b"NPC_", b"CREA"):
        ps = recs[tag]
        tagcount = collections.Counter()
        sizes = collections.defaultdict(collections.Counter)
        comp = 0
        for p in ps:
            if struct.unpack_from("<I", data, p + 8)[0] & 0x40000:
                comp += 1
            for t, b in subs(data, p):
                tagcount[t] += 1
                sizes[t][len(b)] += 1
        print(f"\n=== {tag.decode()} records={len(ps)} compressed={comp} ===")
        print("  tags:", " ".join(f"{t.decode('latin1')}:{n}" for t, n in sorted(tagcount.items())))
        for t in sorted(sizes):
            if t in (b"EDID", b"FULL", b"MODL", b"MODT", b"MODB", b"ICON", b"KFFZ", b"NIFZ", b"NIFT"):
                continue
            d = dict(sizes[t])
            s = str(d) if len(d) <= 8 else f"n={len(d)} sizes={min(d)}..{max(d)}"
            print(f"    {t.decode('latin1'):4s} {s}")

        print(f"  --- {tag.decode()} ACBS / AIDT / DATA samples ---")
        shown = 0
        levels = collections.Counter()
        lvl4 = collections.Counter()
        for p in ps:
            pairs = subs(data, p)
            dd = {t: b for t, b in pairs}
            acbs = dd.get(b"ACBS", b"")
            if len(acbs) >= 16:
                flags, baseSpell, fatigue, barter, level, cmin, cmax = struct.unpack_from(
                    "<IHHHhHH", acbs, 0)
                levels[level] += 1
                lvl4[acbs[4]] += 1
                if shown < 5:
                    aidt = dd.get(b"AIDT", b"")
                    dat = dd.get(b"DATA", b"")
                    fid = struct.unpack_from("<I", data, p + 12)[0]
                    print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} ACBS flags=0x{flags:X} baseSpell={baseSpell} fatigue={fatigue} barter={barter} level={level} calc={cmin}/{cmax}")
                    if len(aidt) >= 12:
                        a0, a1, a2, a3, svc, teach, maxlvl, un = struct.unpack_from("<BBBBIBBH", aidt, 0)
                        print(f"    AIDT({len(aidt)}): agg={a0} conf={a1} energy={a2} resp={a3} services=0x{svc:X} teach={teach} maxlvl={maxlvl} unused={un}")
                    if tag == b"NPC_" and len(dat) >= 33:
                        skills = list(dat[:21])
                        health = struct.unpack_from("<H", dat, 21)[0]
                        attrs = list(dat[25:33])
                        print(f"    DATA({len(dat)}): skills[:5]={skills[:5]} health={health} attrs={attrs}")
                    if tag == b"CREA" and len(dat) >= 12:
                        print(f"    DATA({len(dat)})={dat.hex()}")
                        typ, combat, magic, stealth, soul, health, attack = struct.unpack_from(
                            "<BBBBBxH2xH", dat, 0)
                        print(f"    CREA DATA: type={typ} combat={combat} magic={magic} stealth={stealth} soul={soul} health={health} attack={attack}")
                    shown += 1
        print("  level (ACBS+10 s16) top:", levels.most_common(8))
        print("  byte@4 top:", lvl4.most_common(5))

        # RNAM / SNAM / HCLR / etc samples
        print(f"  --- {tag.decode()} refs ---")
        shown = 0
        rnam_targets = collections.Counter()
        for p in ps:
            pairs = subs(data, p)
            dd = {t: b for t, b in pairs}
            for t, b in pairs:
                if t == b"RNAM" and len(b) == 4:
                    rnam_targets[struct.unpack_from("<I", b, 0)[0]] += 1
            if shown < 3:
                fid = struct.unpack_from("<I", data, p + 12)[0]
                print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} RNAM={dd.get(b'RNAM',b'').hex()} CNAM={dd.get(b'CNAM',b'').hex()} SNAM={dd.get(b'SNAM',b'').hex()} INAM={dd.get(b'INAM',b'').hex()} SCRI={dd.get(b'SCRI',b'').hex()}")
                if tag == b"NPC_":
                    print(f"    HNAM={dd.get(b'HNAM',b'').hex()} LNAM={dd.get(b'LNAM',b'').hex()} ENAM={dd.get(b'ENAM',b'').hex()} HCLR={dd.get(b'HCLR',b'').hex()} ZNAM={dd.get(b'ZNAM',b'').hex()} FNAM={dd.get(b'FNAM',b'').hex()}")
                shown += 1
        print("  RNAM unique targets:", len(rnam_targets), "top:", rnam_targets.most_common(5))

    # Faction targets
    fact_ids = {struct.unpack_from("<I", data, p + 12)[0] for p in recs[b"FACT"]}
    snam_ids = []
    for tag in (b"NPC_", b"CREA"):
        for p in recs[tag]:
            for t, b in subs(data, p):
                if t == b"SNAM" and len(b) >= 4:
                    snam_ids.append(struct.unpack_from("<I", b, 0)[0])
    print("\nSNAM total", len(snam_ids), "in FACT:", sum(1 for x in snam_ids if x in fact_ids), "unique", len(set(snam_ids)))


if __name__ == "__main__":
    main()
