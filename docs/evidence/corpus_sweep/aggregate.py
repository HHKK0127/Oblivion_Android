#!/usr/bin/env python3
"""Aggregate docs/evidence/corpus_sweep/all.tsv into summary.md + failures.tsv."""
import collections
import os
import re

ROOT = os.path.dirname(os.path.abspath(__file__))
ALL = os.path.join(ROOT, "all.tsv")

rows = []
with open(ALL, encoding="utf-8") as f:
    for line in f:
        parts = line.rstrip("\n").split("\t")
        if len(parts) < 2:
            continue
        path = parts[0]
        status = parts[1]
        detail = parts[2] if len(parts) > 2 else ""
        rows.append((path, status, detail))

by_status = collections.Counter(s for _, s, _ in rows)
err_kinds = collections.Counter()
panics = []
timeouts = []
types = collections.Counter()
versions = collections.Counter()
blocks_total = 0
ok = 0

for path, status, detail in rows:
    if status == "ok":
        ok += 1
        m = re.search(r"version=0x([0-9A-Fa-f]{8})", detail)
        if m:
            versions[m.group(1)] += 1
        b = re.search(r"blocks=(\d+)", detail)
        if b:
            blocks_total += int(b.group(1))
        t = detail.split("types=", 1)
        if len(t) == 2 and t[1]:
            for item in t[1].split(","):
                name, _, count = item.rpartition(":")
                if name and count.isdigit():
                    types[name] += int(count)
    elif status == "err":
        m = re.match(r"ERR\s+(\w+)", detail)
        err_kinds[m.group(1) if m else detail[:40]] += 1
    elif status == "panic":
        panics.append((path, detail))
    elif status == "timeout":
        timeouts.append(path)

failures = [(p, s, d) for p, s, d in rows if s != "ok"]
failures.sort(key=lambda x: os.path.getsize(x[0]) if os.path.exists(x[0]) else 0, reverse=True)

with open(os.path.join(ROOT, "failures.tsv"), "w", encoding="utf-8") as f:
    f.write("path\tstatus\tdetail\tsize\n")
    for p, s, d in failures:
        size = os.path.getsize(p) if os.path.exists(p) else 0
        f.write(f"{p}\t{s}\t{d}\t{size}\n")

with open(os.path.join(ROOT, "summary.md"), "w", encoding="utf-8") as f:
    f.write("# Phase A: NIF corpus sweep (nif-core)\n\n")
    f.write(f"corpus: `tools/BSAFileExtractor/extracted/meshes` (8,032 `.nif`)\n\n")
    f.write("```text\n")
    f.write(f"total      {len(rows)}\n")
    f.write(f"ok         {by_status.get('ok', 0)}\n")
    f.write(f"err        {by_status.get('err', 0)}\n")
    f.write(f"panic      {by_status.get('panic', 0)}\n")
    f.write(f"timeout    {by_status.get('timeout', 0)}\n")
    f.write(f"avg blocks {blocks_total / ok:.2f} (ok files)\n" if ok else "")
    f.write("```\n\n")
    f.write("## Error kinds\n\n```text\n")
    for kind, count in err_kinds.most_common():
        f.write(f"{kind:16s} {count}\n")
    f.write("```\n\n")
    f.write("## Versions (ok files)\n\n```text\n")
    for ver, count in versions.most_common():
        f.write(f"0x{ver}  {count}\n")
    f.write("```\n\n")
    f.write("## Block types (ok files, top 30)\n\n```text\n")
    for name, count in types.most_common(30):
        f.write(f"{name:28s} {count}\n")
    f.write("```\n\n")
    f.write("## Failures (top 20 by file size)\n\n```text\n")
    for p, s, d in failures[:20]:
        size = os.path.getsize(p) if os.path.exists(p) else 0
        f.write(f"{size:>9}  {s:7s} {p}\n")
        if d:
            f.write(f"           {d[:120]}\n")
    f.write("```\n")

print("status:", dict(by_status))
print("err kinds:", dict(err_kinds))
print("failures:", len(failures), "panics:", len(panics), "timeouts:", len(timeouts))
print("wrote summary.md and failures.tsv")
