#!/usr/bin/env python3
"""Read-only probe for PACK (7209 records) in shipped Oblivion.esm."""
import collections, struct, sys

ESM = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm"

def walk(data, start, end, out):
    pos = start
    while pos + 20 <= end:
        t = data[pos:pos+4]; size = struct.unpack_from("<I", data, pos+4)[0]
        if t == b"GRUP":
            walk(data, pos + 20, min(end, pos + size), out); pos += size; continue
        out.setdefault(t, []).append(pos); pos += 20 + size

def subs(data, pos):
    size = struct.unpack_from("<I", data, pos+4)[0]
    end = pos + 20 + size; p = pos + 20; out = []
    while p + 6 <= end:
        tag = data[p:p+4]; sz = struct.unpack_from("<H", data, p+4)[0]
        out.append((tag, data[p+6:p+6+sz])); p += 6 + sz
    return out

def main():
    data = open(sys.argv[1] if len(sys.argv) > 1 else ESM, "rb").read()
    recs = collections.defaultdict(list); walk(data, 0, len(data), recs)
    ps = recs[b"PACK"]
    tc = collections.Counter(); sz = collections.defaultdict(collections.Counter)
    for p in ps:
        for t, b in subs(data, p):
            tc[t] += 1; sz[t][len(b)] += 1
    print("PACK count", len(ps))
    print("tags:", {t.decode('latin1'): n for t, n in sorted(tc.items())})
    for t in sorted(sz):
        if t == b"EDID": continue
        d = dict(sz[t]); print(" ", t.decode('latin1'), (str(d) if len(d) <= 10 else f"n={len(d)} {min(d)}..{max(d)}"))
    for p in ps[:5]:
        dd = {t: b for t, b in subs(data, p)}
        print(hex(struct.unpack_from("<I", data, p+12)[0]), dd.get(b"PKDT", b"").hex(),
              dd.get(b"PSDT", b"").hex(), dd.get(b"PLDT", b"").hex(), dd.get(b"PTDT", b"").hex())

if __name__ == "__main__":
    main()
