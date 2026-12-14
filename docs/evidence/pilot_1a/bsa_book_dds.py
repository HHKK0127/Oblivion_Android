#!/usr/bin/env python3
"""Book DDS census: decompress with the inverted TES4 flag (compressed when the
0x40000000 bit is CLEAR), using bethesda_structs' directory blocks (names and
file records parse fine; only iter_files' flag logic is wrong)."""
import re
import struct
import sys
import zlib
from collections import Counter

sys.path.insert(0, "/tmp/opencode/pylibs")
from bethesda_structs.archive import BSAArchive  # noqa: E402

BSA = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion - Textures - Compressed.bsa"
ESM = "/mnt/d/re/Oblivion.esm"

data = open(BSA, "rb").read()
a = BSAArchive.parse_file(BSA)
c = a.container
compressed_default = bool(c.header.archive_flags.files_compressed)

entries = {}
idx = 0
for blk in c.directory_blocks:
    folder = blk.name.rstrip("\0")
    for r in blk.file_records:
        name = c.file_names[idx]
        idx += 1
        entries[(folder + "\\" + name).lower()] = (r.size, r.offset)
book = {k: v for k, v in entries.items() if "\\book\\" in k}
print("entries=%d book=%d" % (len(entries), len(book)))


def file_bytes(size, off):
    raw = size & 0x3FFFFFFF
    is_comp = (not (size & 0x40000000)) if compressed_default else bool(size & 0x40000000)
    if is_comp:
        return zlib.decompress(data[off + 4:off + raw])
    return data[off:off + raw]


fmt = Counter()
sizes = {}
err = 0
for k, (size, off) in book.items():
    try:
        b = file_bytes(size, off)
    except Exception:
        err += 1
        continue
    if b[:4] != b"DDS ":
        fmt["bad-magic"] += 1
        continue
    h, w = struct.unpack_from("<II", b, 12)
    fourcc = b[84:88]
    if fourcc == b"\0\0\0\0":
        bit = struct.unpack_from("<I", b, 88)[0]
        fmt["uncompressed%db" % (bit // 8)] += 1
    else:
        fmt[fourcc.decode("latin-1")] += 1
    sizes[k.split("\\", 1)[1] if False else k] = (w, h)
print("extracted=%d errors=%d formats=%s" % (len(sizes), err, fmt.most_common()))
ws = sorted(v[0] for v in sizes.values())
hs = sorted(v[1] for v in sizes.values())
if ws:
    print("width %d/%d/%d height %d/%d/%d" % (ws[0], ws[len(ws)//2], ws[-1],
                                              hs[0], hs[len(hs)//2], hs[-1]))

# ESM attribute comparison
esm = open(ESM, "rb").read()


def walk(off, end, out):
    while off + 20 <= end:
        t = esm[off:off + 4]
        sz = struct.unpack_from("<I", esm, off + 4)[0]
        if t == b"GRUP":
            walk(off + 20, off + sz, out)
            off += sz
        else:
            if t == b"BOOK":
                out.append((off, sz))
            off += 20 + sz


bl = []
walk(0, len(esm), bl)
IMG = re.compile(r"<img", re.I)
SRC = re.compile(r'src\s*=\s*"([^"]+)"', re.I)
W = re.compile(r'width\s*=\s*"?(\d+)', re.I)
H = re.compile(r'height\s*=\s*"?(\d+)', re.I)
total = found = mism = 0
miss = []
details = []
for off, size in bl:
    p = off + 20
    end = off + 20 + size
    desc = b""
    while p + 6 <= end:
        tag = esm[p:p + 4]
        sz = struct.unpack_from("<H", esm, p + 4)[0]
        body = esm[p + 6:p + 6 + sz]
        if tag == b"DESC":
            desc = body
        p += 6 + sz
    t = desc.decode("latin-1", "replace")
    for m in IMG.finditer(t):
        total += 1
        close = t.find(">", m.start())
        tag = t[m.start():close]
        s = SRC.search(tag)
        w = W.search(tag)
        h = H.search(tag)
        if not s:
            continue
        tail = "\\" + s.group(1).replace("/", "\\").lower()
        cand = [k for k in sizes if k.endswith(tail)]
        if not cand:
            miss.append(s.group(1))
            continue
        found += 1
        ww, hh = sizes[cand[0]]
        if w and h:
            ew, eh = int(w.group(1)), int(h.group(1))
            if (ew, eh) != (ww, hh):
                mism += 1
                if len(details) < 10:
                    details.append((s.group(1), ew, eh, ww, hh))
print("esm imgs=%d matched=%d missing=%d mismatch=%d" % (total, found, len(miss), mism))
for x in details:
    print("  mismatch", x)
for x in miss[:5]:
    print("  missing", x)
