#!/usr/bin/env python3
"""Read-only probe: AMMO/KEYM/SLGM/SGST/ENCH/MGEF in shipped Oblivion.esm."""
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


def z(b):
    return b.split(b"\0", 1)[0].decode("latin1", "replace")


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else ESM
    data = open(path, "rb").read()
    recs = collections.defaultdict(list)
    walk(data, 0, len(data), recs)

    for tag in (b"AMMO", b"KEYM", b"SLGM", b"SGST", b"ENCH", b"MGEF"):
        ps = recs[tag]
        tagcount = collections.Counter()
        sizes = collections.defaultdict(collections.Counter)
        for p in ps:
            for t, b in subs(data, p):
                tagcount[t] += 1
                sizes[t][len(b)] += 1
        print(f"\n=== {tag.decode()} records={len(ps)} ===")
        print("  tags:", " ".join(f"{t.decode()}:{n}" for t, n in sorted(tagcount.items())))
        for t in sorted(sizes):
            if t in (b"EDID", b"FULL", b"DESC"):
                continue
            d = dict(sizes[t])
            if len(d) > 8:
                s = f"n={len(d)} sizes={min(d)}..{max(d)}"
            else:
                s = str(d)
            print(f"    {t.decode():4s} {s}")

    print("\n--- AMMO DATA ---")
    pads = collections.Counter()
    shown = 0
    for p in recs[b"AMMO"]:
        pairs = subs(data, p)
        d = next((b for t, b in pairs if t == b"DATA"), b"")
        if len(d) >= 18:
            speed = struct.unpack_from("<f", d, 0)[0]
            b4 = d[4]
            pad = d[5:8].hex()
            pads[pad] += 1
            val = struct.unpack_from("<I", d, 8)[0]
            wt = struct.unpack_from("<f", d, 12)[0]
            dmg = struct.unpack_from("<H", d, 16)[0]
            if shown < 6:
                fid = struct.unpack_from("<I", data, p + 12)[0]
                edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
                dd = {t: b for t, b in pairs}
                print(f"  0x{fid:08X} {edid} DATA({len(d)})={d.hex()} speed={speed} flagbyte={b4} pad={pad} value={val} weight={wt} damage={dmg} ENAM={dd.get(b'ENAM',b'').hex()} ANAM={dd.get(b'ANAM',b'').hex()}")
                shown += 1
    print("  AMMO pad@5..7 top:", pads.most_common(8))
    # AMMO sample with ENAM+ANAM
    for p in recs[b"AMMO"]:
        pairs = subs(data, p)
        dd = {t: b for t, b in pairs}
        if b"ENAM" in dd and b"ANAM" in dd:
            fid = struct.unpack_from("<I", data, p + 12)[0]
            d = dd[b"DATA"]
            print(f"  AMMO ENAM+ANAM 0x{fid:08X} {z(dd.get(b'EDID',b''))} DATA={d.hex()} ENAM={dd[b'ENAM'].hex()} ANAM={dd[b'ANAM'].hex()}")
            break

    print("\n--- KEYM ---")
    shown = 0
    for p in recs[b"KEYM"]:
        pairs = subs(data, p)
        dd = {t: b for t, b in pairs}
        d = dd.get(b"DATA", b"")
        if shown < 5 or b"SCRI" in dd:
            fid = struct.unpack_from("<I", data, p + 12)[0]
            val, wt = struct.unpack_from("<If", d, 0) if len(d) >= 8 else (0, 0)
            print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} DATA({len(d)})={d.hex()} value={val} weight={wt} SCRI={dd.get(b'SCRI',b'').hex()} ICON={dd.get(b'ICON',b'')!r}")
            shown += 1
            if b"SCRI" in dd and shown > 2:
                break

    print("\n--- SLGM ---")
    shown = 0
    for p in recs[b"SLGM"]:
        pairs = subs(data, p)
        dd = {t: b for t, b in pairs}
        fid = struct.unpack_from("<I", data, p + 12)[0]
        d = dd.get(b"DATA", b"")
        val, wt = struct.unpack_from("<If", d, 0) if len(d) >= 8 else (0, 0)
        print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} DATA({len(d)})={d.hex()} value={val} weight={wt} SOUL={dd.get(b'SOUL',b'').hex()} SLCP={dd.get(b'SLCP',b'').hex()} SCRI={dd.get(b'SCRI',b'').hex()}")
        shown += 1
        if shown >= 6:
            break

    print("\n--- SGST ---")
    shown = 0
    for p in recs[b"SGST"]:
        pairs = subs(data, p)
        dd = {t: b for t, b in pairs}
        fid = struct.unpack_from("<I", data, p + 12)[0]
        d = dd.get(b"DATA", b"")
        uses = d[0] if d else 0
        val = struct.unpack_from("<I", d, 1)[0] if len(d) >= 5 else 0
        wt = struct.unpack_from("<f", d, 5)[0] if len(d) >= 9 else 0
        if shown < 6 or (uses > 0):
            print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} DATA({len(d)})={d.hex()} uses={uses} value={val} weight={wt} EFID={[x.hex() for t,x in pairs if t==b'EFID']} SCIT={dd.get(b'SCIT',b'').hex()}")
            shown += 1
            if shown >= 10:
                break
    # SCIT counts per record
    scitmax = max((sum(1 for t, b in subs(data, p) if t == b"SCIT") for p in recs[b"SGST"]), default=0)
    print("  SGST max SCIT per record:", scitmax)

    print("\n--- ENCH ---")
    types = collections.Counter()
    flag12 = collections.Counter()
    hi = collections.Counter()
    en_samples = 0
    for p in recs[b"ENCH"]:
        pairs = subs(data, p)
        dd = {t: b for t, b in pairs}
        enit = dd.get(b"ENIT", b"")
        if len(enit) >= 16:
            types[struct.unpack_from("<I", enit, 0)[0]] += 1
            flag12[enit[12]] += 1
            for i in (13, 14, 15):
                if enit[i] != 0:
                    hi[i] += 1
            if en_samples < 6 or b"SCIT" in dd:
                fid = struct.unpack_from("<I", data, p + 12)[0]
                print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} ENIT={enit.hex()} charge={struct.unpack_from('<I',enit,4)[0]} cost={struct.unpack_from('<I',enit,8)[0]} SCIT={dd.get(b'SCIT',b'').hex()} EFID={[x.hex() for t,x in pairs if t==b'EFID'][:3]} FULL={dd.get(b'FULL',b'')!r}")
                en_samples += 1
                if b"SCIT" in dd and en_samples > 2:
                    break
    print("  ENCH types:", dict(types))
    print("  ENCH flags@12:", dict(flag12), "bytes13..15 nonzero:", dict(hi))
    scit_sizes = collections.Counter()
    scit_per = collections.Counter()
    full_count = collections.Counter()
    for p in recs[b"ENCH"]:
        pairs = subs(data, p)
        n = 0
        for t, b in pairs:
            if t == b"SCIT":
                scit_sizes[len(b)] += 1
                n += 1
        scit_per[n] += 1
        full_count[sum(1 for t, b in pairs if t == b"FULL")] += 1
    print("  ENCH SCIT sizes:", dict(scit_sizes), "per record:", dict(scit_per), "FULL counts:", dict(full_count))

    print("\n--- MGEF ---")
    dsizes = collections.Counter()
    flags_vals = collections.Counter()
    school_vals = collections.Counter()
    resist_vals = collections.Counter()
    shown = 0
    for p in recs[b"MGEF"]:
        pairs = subs(data, p)
        dd = {t: b for t, b in pairs}
        d = dd.get(b"DATA", b"")
        dsizes[len(d)] += 1
        if len(d) >= 36:
            fl = struct.unpack_from("<I", d, 0)[0]
            bc = struct.unpack_from("<f", d, 4)[0]
            assoc = struct.unpack_from("<I", d, 8)[0]
            school = struct.unpack_from("<I", d, 12)[0]
            resist = struct.unpack_from("<i", d, 16)[0]
            fl16 = struct.unpack_from("<I", d, 16)[0]
            flags_vals[fl] += 1
            school_vals[school] += 1
            resist_vals[resist] += 1
            if shown < 8 or (resist != 0 and shown < 14):
                fid = struct.unpack_from("<I", data, p + 12)[0]
                esc = dd.get(b"ESCE", b"")
                print(f"  0x{fid:08X} {z(dd.get(b'EDID',b''))} DATA({len(d)})={d[:36].hex()} flags@0=0x{fl:X} cost@4={bc} assoc@8=0x{assoc:X} school@12={school} resist@16={resist} u16@20={struct.unpack_from('<H',d,20)[0]} light@24=0x{struct.unpack_from('<I',d,24)[0]:X} proj@28={struct.unpack_from('<f',d,28)[0]} ESCE@36?={esc[:12].hex()}")
                shown += 1
    print("  MGEF DATA sizes:", dict(dsizes))
    print("  MGEF school values:", dict(school_vals))
    print("  MGEF resist values:", dict(resist_vals))
    print("  MGEF flags distinct top:", len(flags_vals), flags_vals.most_common(5))
    # ESCE sizes/counts
    esce_sizes = collections.Counter()
    for p in recs[b"MGEF"]:
        for t, b in subs(data, p):
            if t == b"ESCE":
                esce_sizes[len(b)] += 1
    print("  MGEF ESCE sizes:", dict(esce_sizes))


if __name__ == "__main__":
    main()
