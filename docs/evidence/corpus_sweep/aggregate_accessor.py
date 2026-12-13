#!/usr/bin/env python3
"""Aggregate accessor_all.tsv into summary_accessors.md + accessor_failures.tsv."""
import collections
import os

ROOT = os.path.dirname(os.path.abspath(__file__))
rows = []
with open(os.path.join(ROOT, "accessor_all.tsv"), encoding="utf-8") as f:
    for line in f:
        parts = line.rstrip("\n").split("\t")
        if len(parts) >= 2:
            rows.append((parts[0], parts[1], parts[2] if len(parts) > 2 else ""))

status = collections.Counter(s for _, s, _ in rows)
fails = [(p, s, d) for p, s, d in rows if s != "ok"]
fails.sort(key=lambda x: os.path.getsize(x[0]) if os.path.exists(x[0]) else 0, reverse=True)

with open(os.path.join(ROOT, "accessor_failures.tsv"), "w", encoding="utf-8") as f:
    f.write("path\tstage\tdetail\tsize\n")
    for p, s, d in fails:
        size = os.path.getsize(p) if os.path.exists(p) else 0
        f.write(f"{p}\t{s}\t{d}\t{size}\n")

with open(os.path.join(ROOT, "summary_accessors.md"), "w", encoding="utf-8") as f:
    f.write("# Phase A2: NIF accessor sweep (nif-core)\n\n")
    f.write("corpus: `tools/BSAFileExtractor/extracted/meshes` (8,032 `.nif`), 5 s cap/file\n\n")
    f.write("Accessors called per file: `parse_tri_strips_data(i)` and `parse_string_palette(i)`\n")
    f.write("for every block, then `parse_skin_instance`, `parse_skin_data`, `parse_skin_partition`,\n")
    f.write("`parse_collision_object`, `parse_rigid_body`, `parse_shape`, `parse_controller_manager`,\n")
    f.write("`parse_controller_sequence`, `parse_keyframe_data`, `parse_float_data`, `parse_pos_data`,\n")
    f.write("and `extract_all_geometry()` (the public parse_geometry entry: NiTriShape / NiTriStrips).\n\n")
    f.write("```text\n")
    f.write(f"total          {len(rows)}\n")
    for key in ("ok", "accessor_fail", "parse_err", "parse_panic", "timeout"):
        f.write(f"{key:14s} {status.get(key, 0)}\n")
    f.write("```\n\n")
    f.write("## Failures (top 20 by file size)\n\n")
    if not fails:
        f.write("なし（8,032 件すべて parse と全 accessor が Err/panic/timeout なし）\n")
    else:
        f.write("```text\n")
        for p, s, d in fails[:20]:
            size = os.path.getsize(p) if os.path.exists(p) else 0
            f.write(f"{size:>9}  {s:13s} {p}\n           {d[:120]}\n")
        f.write("```\n")

print("status:", dict(status), "failures:", len(fails))
