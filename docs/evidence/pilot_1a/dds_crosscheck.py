#!/usr/bin/env python3
"""Cross-checks the app's DXT3/DXT5 decoder against Pillow (independent decoder).

Extracts a few shipped Book DDS from the Textures BSA, decodes them with the
app decoder (dds_crosscheck_dump.cpp) and with Pillow, and compares the RGBA
bytes. Pillow is imported from an isolated --target install, not from the
system (no project dependency is added).

    PYTHONPATH=/tmp/opencode/pylibs python3 dds_crosscheck.py
"""
import glob
import os
import struct
import subprocess
import sys
import zlib

sys.path.insert(0, "/tmp/opencode/pylibs")
from bethesda_structs.archive import BSAArchive  # noqa: E402
from PIL import Image  # noqa: E402

BSA = ("/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/"
       "Oblivion - Textures - Compressed.bsa")
OUT = "/tmp/opencode/imgcheck"
ASSETS = [
    ("menus", "fancy_font\\a_70x61.dds"),
    ("menus", "BirthSign_The Warrior.dds"),
    ("menus80", "fancy_font\\a_70x61.dds"),
    ("menus80", "BirthSign_The Warrior.dds"),
]


def extract():
    data = open(BSA, "rb").read()
    c = BSAArchive.parse_file(BSA).container
    compressed_default = bool(c.header.archive_flags.files_compressed)
    entries = {}
    idx = 0
    for blk in c.directory_blocks:
        folder = blk.name.rstrip("\0")
        for r in blk.file_records:
            entries[(folder + "\\" + c.file_names[idx]).lower()] = (r.size, r.offset)
            idx += 1

    def file_bytes(size, off):
        raw = size & 0x3FFFFFFF
        is_comp = (not (size & 0x40000000)) if compressed_default else bool(size & 0x40000000)
        if is_comp:
            return zlib.decompress(data[off + 4:off + raw])
        return data[off:off + raw]

    for bucket, name in ASSETS:
        key = ("textures\\%s\\book\\%s" % (bucket, name)).lower()
        if key not in entries:
            print("missing", key)
            continue
        body = file_bytes(*entries[key])
        path = os.path.join(OUT, bucket, name.replace("\\", "_"))
        os.makedirs(os.path.dirname(path), exist_ok=True)
        with open(path, "wb") as fh:
            fh.write(body)
        print("extracted %-58s %7d bytes %s" %
              (bucket + "/" + name, len(body), body[84:88].decode("latin-1")))


def compare(dumper):
    for path in sorted(glob.glob(os.path.join(OUT, "*", "*.dds"))):
        subprocess.run([dumper, path, path + ".raw"], check=True, capture_output=True)
        ref = Image.open(path).convert("RGBA")
        w, h = ref.size
        mine = open(path + ".raw", "rb").read()
        a = ref.tobytes()
        if a == mine:
            print("identical %-45s %dx%d %d bytes" % (path.split("imgcheck/")[1], w, h, len(a)))
        else:
            diff = [i for i in range(len(a)) if a[i] != mine[i]]
            print("DIFFER    %-45s %dx%d differing=%d max=%d" %
                  (path.split("imgcheck/")[1], w, h, len(diff),
                   max(abs(a[i] - mine[i]) for i in diff)))


if __name__ == "__main__":
    if len(sys.argv) < 2:
        raise SystemExit("usage: dds_crosscheck.py <dds_dump binary>")
    extract()
    compare(sys.argv[1])
