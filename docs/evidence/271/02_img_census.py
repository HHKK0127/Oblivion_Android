#!/usr/bin/env python3
"""Count <IMG> occurrences in every BOOK DESC of Oblivion.esm (#271).

Read-only. Writes nothing; prints a summary and per-book rows to stdout so the
caller can save it. The landing gate for the IMG width reservation is this
census: an unknown fallback width must not silently change page counts.
"""
import re
import struct
import sys

ESM = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm"
IMG_TAG = re.compile(rb"<img\b[^>]*>", re.IGNORECASE)
SRC_ATTR = re.compile(rb"""src\s*=\s*("([^"]*)"|'([^']*)'|([^\s>]+))""", re.IGNORECASE)


def walk(data, start, end, books):
    pos = start
    while pos + 20 <= end:
        rec_type = data[pos:pos + 4]
        size = struct.unpack_from("<I", data, pos + 4)[0]
        if rec_type == b"GRUP":
            walk(data, pos + 20, min(end, pos + size), books)
            pos += size
            continue
        if rec_type == b"BOOK":
            books.append(pos)
        pos += 20 + size


def main():
    path = sys.argv[1] if len(sys.argv) > 1 else ESM
    data = open(path, "rb").read()
    books = []
    walk(data, 0, len(data), books)

    rows = []
    total_images = 0
    for pos in books:
        size = struct.unpack_from("<I", data, pos + 4)[0]
        form_id = struct.unpack_from("<I", data, pos + 12)[0]
        end = pos + 20 + size
        p = pos + 20
        desc = b""
        while p + 6 <= end:
            tag = data[p:p + 4]
            sz = struct.unpack_from("<H", data, p + 4)[0]
            body = data[p + 6:p + 6 + sz]
            if tag == b"DESC" and not desc:
                desc = body
            p += 6 + sz
        tags = IMG_TAG.findall(desc)
        if not tags:
            continue
        srcs = []
        for tag in tags:
            m = SRC_ATTR.search(tag)
            if not m:
                srcs.append("(no src)")
                continue
            raw = m.group(2) or m.group(3) or m.group(4) or b""
            srcs.append(raw.decode("latin1", "replace"))
        total_images += len(tags)
        rows.append((form_id, len(tags), srcs))

    print(f"file={path} books={len(books)} books_with_img={len(rows)} images={total_images}")
    print("formID\timages\tsrc")
    for form_id, count, srcs in rows:
        print(f"0x{form_id:08X}\t{count}\t" + " | ".join(srcs))


if __name__ == "__main__":
    main()
