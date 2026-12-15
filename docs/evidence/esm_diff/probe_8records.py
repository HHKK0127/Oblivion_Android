#!/usr/bin/env python3
"""Read-only probe: INGR/ALCH/MISC/CLOT/APPA/LIGH/DOOR/FLOR in shipped Oblivion.esm."""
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

    for tag in (b"INGR", b"ALCH", b"MISC", b"CLOT", b"APPA", b"LIGH", b"DOOR", b"FLOR"):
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
            if t == b"EDID" or t == b"FULL" or t == b"DESC":
                continue
            d = dict(sizes[t])
            if len(d) > 8:
                s = f"n={len(d)} sizes={min(d)}..{max(d)}"
            else:
                s = str(d)
            print(f"    {t.decode():4s} {s}")

    print("\n--- APPA DATA ---")
    for p in recs[b"APPA"][:5]:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
        d = next((b for t, b in pairs if t == b"DATA"), b"")
        typ = d[0] if d else 0
        val = struct.unpack_from("<I", d, 1)[0] if len(d) >= 5 else 0
        wt = struct.unpack_from("<f", d, 5)[0] if len(d) >= 9 else 0
        q = struct.unpack_from("<f", d, 9)[0] if len(d) >= 13 else 0
        print(f"  0x{fid:08X} {edid} DATA({len(d)})={d.hex()} type={typ} value={val} weight={wt} quality={q}")

    print("\n--- CLOT BMDT/DATA ---")
    bm = collections.Counter()
    for p in recs[b"CLOT"][:8]:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
        d = next((b for t, b in pairs if t == b"DATA"), b"")
        b = next((b for t, b in pairs if t == b"BMDT"), b"")
        val, wt = struct.unpack_from("<If", d, 0) if len(d) >= 8 else (0, 0)
        bm[b.hex()] += 1
        print(f"  0x{fid:08X} {edid} DATA={d.hex()} value={val} weight={wt} BMDT={b.hex()}")
    md = 0
    for p in recs[b"CLOT"]:
        for t, b in subs(data, p):
            if t == b"BMDT":
                md += 1
    print(f"  CLOT BMDT present {md}/{len(recs[b'CLOT'])}")

    print("\n--- LIGH DATA ---")
    for p in recs[b"LIGH"][:6]:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
        d = next((b for t, b in pairs if t == b"DATA"), b"")
        fn = next((b for t, b in pairs if t == b"FNAM"), b"")
        sn = next((b for t, b in pairs if t == b"SNAM"), b"")
        if len(d) == 32:
            i32 = struct.unpack_from("<iIIIf fIf".replace(" ", ""), d, 0)
        else:
            i32 = ()
        print(f"  0x{fid:08X} {edid} DATA({len(d)})={d.hex()} FNAM={fn.hex()} SNAM={sn.hex()}")
        if len(d) == 32:
            tm, rad, col, fl = struct.unpack_from("<iIII", d, 0)
            fo, fov = struct.unpack_from("<ff", d, 16)
            val, wt = struct.unpack_from("<If", d, 24)
            print(f"    xedit32: time={tm} radius={rad} color=0x{col:08X} flags=0x{fl:X} falloff={fo:.4f} fov={fov:.2f} value={val} weight={wt:.2f}")
            tm2, rad2, col2, fl2 = struct.unpack_from("<iIII", d, 0)
            val2, wt2 = struct.unpack_from("<If", d, 16)
            print(f"    uesp24?: value@16={val2} weight@16={wt2:.2f} tail16..31={d[16:].hex()}")
        elif len(d) == 24:
            tm, rad, col, fl = struct.unpack_from("<iIII", d, 0)
            val, wt = struct.unpack_from("<If", d, 16)
            print(f"    uesp24: time={tm} radius={rad} color=0x{col:08X} flags=0x{fl:X} value={val} weight={wt:.2f}")

    print("\n--- DOOR fields ---")
    for p in recs[b"DOOR"][:6]:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
        d = {t: b for t, b in pairs}
        print(f"  0x{fid:08X} {edid} SCRI={d.get(b'SCRI', b'').hex()} SNAM={d.get(b'SNAM', b'').hex()} "
              f"ANAM={d.get(b'ANAM', b'').hex()} BNAM={d.get(b'BNAM', b'').hex()} "
              f"FNAM={d.get(b'FNAM', b'').hex()} TNAM={d.get(b'TNAM', b'').hex()}")

    print("\n--- FLOR fields ---")
    for p in recs[b"FLOR"][:6]:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
        d = {t: b for t, b in pairs}
        print(f"  0x{fid:08X} {edid} SCRI={d.get(b'SCRI', b'').hex()} PFIG={d.get(b'PFIG', b'').hex()} "
              f"PFPC={d.get(b'PFPC', b'').hex()} MODL={d.get(b'MODL', b'')!r}")

    print("\n--- INGR/ALCH ENIT + SCIT ---")
    for tag in (b"INGR", b"ALCH"):
        samples = 0
        enit_sizes = collections.Counter()
        scit = collections.Counter()
        for p in recs[tag]:
            pairs = subs(data, p)
            for t, b in pairs:
                if t == b"ENIT":
                    enit_sizes[len(b)] += 1
                if t == b"SCIT":
                    scit[len(b)] += 1
            if samples < 3:
                fid = struct.unpack_from("<I", data, p + 12)[0]
                edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
                d = {t: b for t, b in pairs}
                en = d.get(b"ENIT", b"")
                if en:
                    print(f"  {tag.decode()} 0x{fid:08X} {edid} ENIT({len(en)})={en.hex()} "
                          f"value={struct.unpack_from('<i', en, 0)[0]} flags={en[4:]!r} "
                          f"EFID={[b.hex() for t,b in pairs if t==b'EFID']}")
                    samples += 1
        print(f"  {tag.decode()} ENIT sizes={dict(enit_sizes)} SCIT sizes={dict(scit)}")

    print("\n--- MISC DATA ---")
    for p in recs[b"MISC"][:5]:
        fid = struct.unpack_from("<I", data, p + 12)[0]
        pairs = subs(data, p)
        edid = next((z(b) for t, b in pairs if t == b"EDID"), "")
        d = next((b for t, b in pairs if t == b"DATA"), b"")
        val, wt = struct.unpack_from("<If", d, 0)
        print(f"  0x{fid:08X} {edid} DATA({len(d)})={d.hex()} value={val} weight={wt}")


if __name__ == "__main__":
    main()
