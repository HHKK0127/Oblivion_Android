#!/usr/bin/env python3
"""List BOOK records whose DATA flags bit 1 (0x02 Can't be taken) is set.

Walks the TES4 top-level records / GRUP groups with 20-byte headers
(record header = type4 size4 flags4 formID4 vc4; GRUP header = 20).
"""
import struct
import sys

path = sys.argv[1] if len(sys.argv) > 1 else "/mnt/d/re/Oblivion.esm"
data = open(path, "rb").read()


def walk(off, end, out):
    while off + 20 <= end:
        rtype = data[off:off + 4]
        size = struct.unpack_from("<I", data, off + 4)[0]
        if rtype == b"GRUP":
            walk(off + 20, off + size, out)
            off += size
        else:
            if rtype == b"BOOK":
                out.append((off, size))
            off += 20 + size


books = []
walk(0, len(data), books)
print("books=%d" % len(books))

for off, size in books:
    formid = struct.unpack_from("<I", data, off + 12)[0]
    p = off + 20
    end = off + 20 + size
    edid = ""
    flags = None
    teaches = None
    value = None
    weight = None
    full = ""
    while p + 6 <= end:
        tag = data[p:p + 4]
        sz = struct.unpack_from("<H", data, p + 4)[0]
        body = data[p + 6:p + 6 + sz]
        if tag == b"EDID":
            edid = body.split(b"\0")[0].decode("latin-1")
        elif tag == b"FULL":
            full = body.split(b"\0")[0].decode("latin-1")
        elif tag == b"DATA" and sz >= 10:
            flags = body[0]
            teaches = struct.unpack_from("<b", body, 1)[0]
            value = struct.unpack_from("<I", body, 2)[0]
            weight = struct.unpack_from("<f", body, 6)[0]
        p += 6 + sz
    if flags is not None and (flags & 0x02):
        print("0x%08X flags=0x%02X teaches=%d value=%d weight=%.3f %s | %s"
              % (formid, flags, teaches, value, weight, edid, full))
