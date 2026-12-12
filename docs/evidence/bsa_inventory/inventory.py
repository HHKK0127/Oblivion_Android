#!/usr/bin/env python3
"""Phase B: read-only inventory of shipped Oblivion BSAs.

Parses only the metadata regions (header, folder records, folder blocks and the
file name block). File data is never read or extracted.

Layout (as implemented by rust/crates/bsa-core): the folder record's offset is
biased by header.file_name_length; the name block starts after the last folder
block and holds file_count NUL-terminated names in folder order.
"""
import collections
import os
import struct
import sys

DATA = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data"
KNOWN_EXT = {"nif", "dds", "xml", "txt", "fnt", "mp3", "wav"}


def parse(path):
    with open(path, "rb") as f:
        size = os.path.getsize(path)

        def read_at(off, n):
            f.seek(off)
            return f.read(n)

        header = read_at(0, 36)
        magic, ver, table_off, flags, nfold, nfile, tfolder, tfile, fflags = \
            struct.unpack("<4sIIIIIIII", header)
        if magic != b"BSA\0":
            raise ValueError("bad magic")

        table = read_at(table_off, nfold * 16)
        folders = []
        for i in range(nfold):
            h, count, off = struct.unpack_from("<QII", table, i * 16)
            folders.append((h, count, off))

        entries = []  # (folder, name, size, compressed)
        block_end = table_off + nfold * 16
        for _, count, off in folders:
            block = off - tfile if off >= tfile else off
            pos = block
            folder = ""
            if flags & 0x1:
                ln = read_at(pos, 1)[0]
                pos += 1
                if ln > 1:
                    raw = read_at(pos, ln)
                    pos += ln
                    folder = raw.split(b"\0", 1)[0].decode("cp1252", "replace")
            recs = read_at(pos, count * 16)
            pos += count * 16
            for j in range(count):
                h, sz, doff = struct.unpack_from("<QII", recs, j * 16)
                compressed = bool(flags & 0x4)
                if sz & 0x40000000:
                    compressed = not compressed
                entries.append([folder, None, sz & 0x3FFFFFFF, compressed])
            name_bytes = 0 if not folder else len(folder) + 1
            block_end = max(block_end, block + 1 + name_bytes + count * 16)

        names = read_at(block_end, tfile) if (flags & 0x2 and tfile) else b""
        cursor = 0
        for entry in entries:
            end = names.find(b"\0", cursor)
            if end < 0:
                break
            entry[1] = names[cursor:end].decode("cp1252", "replace")
            cursor = end + 1

        return {
            "size": size,
            "version": ver,
            "flags": flags,
            "folders": nfold,
            "files": nfile,
            "entries": entries,
        }


def main():
    names = [n for n in sorted(os.listdir(DATA)) if n.lower().endswith(".bsa")]
    ext_all = collections.Counter()
    unsupported = collections.Counter()
    per_archive = []
    for name in names:
        path = os.path.join(DATA, name)
        try:
            info = parse(path)
        except Exception as exc:  # noqa: BLE001 - report and continue
            per_archive.append((name, None, str(exc)))
            continue
        entries = info["entries"]
        folders = collections.Counter(e[0] for e in entries)
        ext = collections.Counter(
            (e[1].rsplit(".", 1)[1].lower() if e[1] and "." in e[1] else "(none)")
            for e in entries
        )
        lengths = [len(e[1]) for e in entries if e[1]]
        compressed = sum(1 for e in entries if e[3])
        ext_all.update(ext)
        for k, v in ext.items():
            if k not in KNOWN_EXT:
                unsupported[k] += v
        per_archive.append({
            "name": name,
            "size": info["size"],
            "version": info["version"],
            "flags": info["flags"],
            "folders": info["folders"],
            "files": info["files"],
            "entries": len(entries),
            "folder_names": len(folders),
            "compressed": compressed,
            "uncompressed": len(entries) - compressed,
            "max_len": max(lengths) if lengths else 0,
            "avg_len": (sum(lengths) / len(lengths)) if lengths else 0.0,
            "top_ext": ext.most_common(5),
        })

    out = ["# Phase B: BSA inventory (read-only)", ""]
    out.append("```text")
    out.append("archive                                  size(B)   ver  flags  folders files  ent  comp  unco  max  avg  folderNames")
    for row in per_archive:
        if "size" not in row:
            out.append(f"{row[0]}: ERROR {row[2]}")
            continue
        out.append(
            f"{row['name']:40s} {row['size']:>10,} 0x{row['version']:02x} 0x{row['flags']:03x} "
            f"{row['folders']:>7} {row['files']:>6} {row['entries']:>5} {row['compressed']:>5} "
            f"{row['uncompressed']:>5} {row['max_len']:>4} {row['avg_len']:5.1f} {row['folder_names']:>5}"
        )
    out.append("```")
    out.append("")
    out.append("## Extensions (all archives, top 30)")
    out.append("")
    out.append("```text")
    for ext, count in ext_all.most_common(30):
        out.append(f"{ext:16s} {count}")
    out.append("```")
    out.append("")
    out.append("## Unsupported extensions (not nif/dds/xml/txt/fnt/mp3/wav)")
    out.append("")
    out.append("```text")
    for ext, count in unsupported.most_common(30):
        out.append(f"{ext:16s} {count}")
    out.append("```")
    out.append("")

    with open(os.path.join(os.path.dirname(os.path.abspath(__file__)), "summary.md"),
              "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    print("\n".join(out[:40]))


if __name__ == "__main__":
    sys.exit(main())
