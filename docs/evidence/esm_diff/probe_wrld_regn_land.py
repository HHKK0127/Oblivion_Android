#!/usr/bin/env python3
"""Read-only probe for WRLD / REGN / LAND in shipped Oblivion.esm."""
import collections, struct, sys, zlib

ESM = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm"

def walk(data, start, end, out):
    pos = start
    while pos + 20 <= end:
        t = data[pos:pos+4]; size = struct.unpack_from("<I", data, pos+4)[0]
        if t == b"GRUP":
            walk(data, pos + 20, min(end, pos + size), out); pos += size; continue
        out.setdefault(t, []).append(pos); pos += 20 + size

def payload(data, pos):
    size = struct.unpack_from("<I", data, pos+4)[0]
    flags = struct.unpack_from("<I", data, pos+8)[0]
    raw = data[pos+20:pos+20+size]
    if flags & 0x40000:
        return zlib.decompress(raw[4:]), flags
    return raw, flags

def subs(data, pos):
    body, flags = payload(data, pos)
    p = 0; out = []
    while p + 6 <= len(body):
        tag = body[p:p+4]; sz = struct.unpack_from("<H", body, p+4)[0]
        if tag == b"XXXX":
            # XXXX: 4-byte extended data size, followed by the real subrecord
            # header whose 2-byte size is ignored (0).
            ext = struct.unpack_from("<I", body, p+6)[0]
            p2 = p + 10
            tag2 = body[p2:p2+4]
            out.append((tag2, body[p2+6:p2+6+ext]))
            p = p2 + 6 + ext
            continue
        out.append((tag, body[p+6:p+6+sz])); p += 6 + sz
    return out, flags

def stats(data, ps):
    tc = collections.Counter(); sz = collections.defaultdict(collections.Counter); comp = 0
    for p in ps:
        pairs, fl = subs(data, p)
        if fl & 0x40000: comp += 1
        for t, b in pairs:
            tc[t] += 1; sz[t][len(b)] += 1
    return tc, sz, comp

def main():
    data = open(sys.argv[1] if len(sys.argv) > 1 else ESM, "rb").read()
    recs = collections.defaultdict(list); walk(data, 0, len(data), recs)

    for tag in (b"WRLD", b"REGN", b"LAND"):
        ps = recs[tag]
        tc, sz, comp = stats(data, ps)
        print(f"\n=== {tag.decode()} count={len(ps)} compressed={comp} ===")
        print("  tags:", {t.decode('latin1'): n for t, n in sorted(tc.items())})
        for t in sorted(sz):
            if t in (b"EDID", b"FULL"): continue
            d = dict(sz[t])
            print("   ", t.decode('latin1'), (str(d) if len(d) <= 10 else f"n={len(d)} {min(d)}..{max(d)}"))
        for p in ps[:3]:
            pairs, fl = subs(data, p)
            fid = struct.unpack_from("<I", data, p+12)[0]
            dd = {t: b for t, b in pairs}
            print(f"  sample 0x{fid:08X} flags=0x{fl:X} order={[t.decode() for t,b in pairs][:15]}")
            for k in (b"DATA", b"RCLR", b"WNAM", b"CNAM", b"NAM2", b"ICON", b"NAM0", b"NAM1", b"NAM2", b"NAM3", b"NAM4", b"SNAM", b"RNAM", b"RDAT", b"RDWT", b"RDOT", b"RDGS", b"RDMD", b"RDMP", b"RDCL", b"VHGT", b"VNML", b"VCLR", b"BTXT", b"ATXT", b"VTXT", b"VTEX", b"OFST"):
                if k in dd: print(f"    {k.decode()}({len(dd[k])})={dd[k].hex()[:100]}")

    # REGN per-RDAT breakdown
    ps = recs[b"REGN"]
    print("\n=== REGN RDAT type distribution ===")
    types = collections.Counter(); pairseq = collections.Counter()
    for p in ps:
        pairs, _ = subs(data, p)
        seq = []
        for t, b in pairs:
            if t == b"RDAT" and len(b) >= 3:
                types[struct.unpack_from("<I", b, 0)[0] if len(b) == 4 else struct.unpack_from("<I", b, 0)[0]] += 1
            seq.append((t.decode('latin1'), len(b)))
        pairseq[tuple(x[0] for x in seq)] += 1
    print("  RDAT sizes/types checked above; top sequences:")
    for s, n in pairseq.most_common(8): print("   ", n, s)
    # count RDAT sizes and sub tags per type
    per = collections.defaultdict(collections.Counter)
    for p in ps:
        pairs, _ = subs(data, p)
        cur = None
        for t, b in pairs:
            if t == b"RDAT":
                cur = struct.unpack_from("<I", b, 0)[0] if len(b) >= 4 else -1
                per[cur][t.decode()] += 1
            elif cur is not None:
                per[cur][t.decode()] += 1
    for k in sorted(per):
        print(f"  type {k}:", dict(per[k]))

    # LAND: DATA + VHGT offsets/baseline, layer/texture counts
    ps = recs[b"LAND"]
    print("\n=== LAND details ===")
    datas = collections.Counter(); vhgts = collections.Counter(); layer_tags = collections.Counter()
    for p in ps:
        pairs, _ = subs(data, p)
        for t, b in pairs:
            if t == b"DATA": datas[len(b)] += 1
            elif t == b"VHGT": vhgts[len(b)] += 1
            elif t in (b"BTXT", b"ATXT", b"VTXT", b"VTEX"): layer_tags[t.decode()] += 1
    print("  DATA sizes:", dict(datas), "VHGT sizes:", dict(vhgts), "layer tags:", dict(layer_tags))
    # sample VHGT header
    for p in ps[:3]:
        pairs, _ = subs(data, p)
        dd = {t: b for t, b in pairs}
        fid = struct.unpack_from("<I", data, p+12)[0]
        if b"VHGT" in dd:
            b = dd[b"VHGT"]
            print(f"  LAND 0x{fid:08X} VHGT({len(b)}): baseline={struct.unpack_from('<f', b, 0)[0]:.6f} rest_first16={b[4:20].hex()}")

if __name__ == "__main__":
    main()
