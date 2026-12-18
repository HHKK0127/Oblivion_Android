#!/usr/bin/env python3
"""Generate docs/data/pixel_runs.tsv from #303/#306 pixel_report.txt evidence."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import f_data_common as common  # noqa: E402

REPORT_303 = ROOT / "docs/evidence/303/pixel_report.txt"
REPORT_306 = ROOT / "docs/evidence/306/retry18/pixel_report.txt"
HEADERS = ["run_id", "date", "device", "resolution", "region",
           "mean_abs_diff", "pct_over_10", "commit", "note"]
EXPECTED = {
    ("303-emu-1", "book_paper"): ("0.000", "0.000"),
    ("303-emu-1", "npc_region"): ("0.005", "0.000"),
    ("306-real-retry17", "book_paper"): ("0.490", "0.623"),
    ("306-real-retry17", "book_full"): ("20.332", "43.220"),
    ("306-real-retry17", "native_full"): ("2.056", "3.575"),
    ("306-real-retry17", "npc_region"): ("8.067", "17.038"),
    ("306-real-retry18", "book_paper"): ("0.000", "0.000"),
    ("306-real-retry18", "book_full"): ("0.105", "0.095"),
    ("306-real-retry18", "native_full"): ("1.729", "3.461"),
    ("306-real-retry18", "npc_region"): ("6.196", "13.998"),
}


def parse_report(path: Path) -> list[tuple[str, str, str, str]]:
    """Return [(pair_header, line_label, mean_abs_diff, pct_over_10)]."""
    out = []
    pair = None
    for line in path.read_text(encoding="utf-8").splitlines():
        if " vs " in line and not line.startswith(" "):
            pair = line.strip()
            continue
        m = re.search(r"mean_abs_diff=([0-9.]+)\s+pixels_diff>10=([0-9.]+)%", line)
        if m and pair:
            label = line.split("mean_abs_diff", 1)[0].rstrip().rstrip(":")
            out.append((pair, label, m.group(1), m.group(2)))
    return out


def _select(parsed, pair_substr: str, label_substr: str, fid: str) -> tuple[str, str, str]:
    hits = [p for p in parsed if pair_substr in p[0] and label_substr in p[1]]
    if len(hits) != 1:
        raise ValueError(f"pixel report match {fid}: {pair_substr!r}/{label_substr!r} -> {hits}")
    return hits[0]


def build_rows() -> list[list[str]]:
    p303 = parse_report(REPORT_303)
    p306 = parse_report(REPORT_306)
    rows = []

    def add(run_id, date, device, resolution, region, mean, pct, commit, note):
        rows.append([run_id, date, device, resolution, region, mean, pct, commit, note])

    # #303 emulator, 3 recreations, same-process baseline vs after3.
    b303 = _select(p303, "baseline_book.png vs after3_book.png", "paper region", "303/book")
    f303 = _select(p303, "baseline_book.png vs after3_book.png", "full", "303/book_full")
    n303 = _select(p303, "baseline_npc_10_2.png vs after3_npc_10_2.png", "NPC region", "303/npc")
    nf303 = _select(p303, "baseline_npc_10_2.png vs after3_npc_10_2.png", "full", "303/npc_full")
    add("303-emu-1", "2026-12-17", "emulator", "1920x1200", "book_paper",
        b303[2], b303[3], "c126d60c",
        "baseline_book vs after3_book; 同一プロセス・再生成3回; full=0.218/0.143%")
    add("303-emu-1", "2026-12-17", "emulator", "1920x1200", "npc_region",
        n303[2], n303[3], "c126d60c",
        "baseline_npc_10_2 vs after3_npc_10_2; 同一プロセス・再生成3回; full=0.027/0.017%; NavMesh歩行差なし")

    # #306 real device: retry17 (accepted round1 baseline, separate process from after3)
    for pair, label, region in [
        ("baseline_book_native.png (retry17) vs after3_book_native.png", "paper region", "book_paper"),
        ("baseline_book_native.png (retry17) vs after3_book_native.png", "full", "book_full"),
        ("baseline_native.png (retry17) vs after3_native.png", "full", "native_full"),
        ("baseline_native.png (retry17) vs after3_native.png", "NPC region", "npc_region"),
    ]:
        hit = _select(p306, pair, label, f"306-retry17/{region}")
        note = f"{pair}; 別プロセス（retry17 baseline vs retry18 after3）"
        if region == "npc_region":
            note += "; 屋外 NPC の NavMesh 歩行による位置差を含む"
        add("306-real-retry17", "2026-12-18", "real", "1920x1200", region,
            hit[2], hit[3], "452f42be", note)

    # #306 real device: retry18 (same-process baseline_run2 vs after3)
    for pair, label, region in [
        ("run2_baseline_book.png (retry18) vs after3_book_native.png", "paper region", "book_paper"),
        ("run2_baseline_book.png (retry18) vs after3_book_native.png", "full", "book_full"),
        ("run2_baseline_native.png (retry18) vs after3_native.png", "full", "native_full"),
        ("run2_baseline_native.png (retry18) vs after3_native.png", "NPC region", "npc_region"),
    ]:
        hit = _select(p306, pair, label, f"306-retry18/{region}")
        note = f"{pair}; 同一プロセス（retry18 baseline_run2 vs after3）"
        if region == "npc_region":
            note += "; 屋外 NPC の NavMesh 歩行による位置差を含む"
        add("306-real-retry18", "2026-12-18", "real", "1920x1200", region,
            hit[2], hit[3], "452f42be", note)
    return rows


def validate_rows(rows: list[list[str]]) -> list[str]:
    errors = []
    if len(rows) != len(EXPECTED):
        errors.append(f"row count {len(rows)} != {len(EXPECTED)}")
    keys = [(r[0], r[4]) for r in rows]
    if len(set(keys)) != len(keys):
        errors.append("duplicate (run_id, region)")
    for r in rows:
        key = (r[0], r[4])
        if EXPECTED.get(key) != (r[5], r[6]):
            errors.append(f"{key}: values {(r[5], r[6])} != {EXPECTED.get(key)}")
        if r[2] not in ("emulator", "real"): errors.append(f"bad device {key}")
        if r[3] != "1920x1200": errors.append(f"bad resolution {key}")
        if not re.fullmatch(r"[0-9a-f]{8}", r[7]): errors.append(f"bad commit {key}")
        if not r[8]: errors.append(f"empty note {key}")
        if r[4] == "npc_region" and "NavMesh" not in r[8]:
            errors.append(f"NPC note lacks NavMesh {key}")
        if "同一プロセス" not in r[8] and "別プロセス" not in r[8]:
            errors.append(f"note lacks comparison partner {key}")
    return errors


def main(argv=None) -> int:
    try:
        rows = build_rows()
    except Exception as exc:
        print(f"pixel_runs.tsv: ERROR: {exc}", file=sys.stderr)
        return 2
    return common.run_generator("pixel_runs.tsv", HEADERS, rows, validate_rows, argv)


if __name__ == "__main__":
    raise SystemExit(main())
