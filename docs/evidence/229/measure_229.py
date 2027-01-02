#!/usr/bin/env python3
"""Measure #229 toggle UP-edge evidence from raw captures.

Outputs results.tsv and diff_results.tsv next to this script (run from anywhere).
ROIs are canvas (1280x960) rectangles converted to device px with the same
transform the capture script uses (origin top-left, x0/x1 exclusive).
"""
from __future__ import annotations

import argparse
import math
import re
from pathlib import Path

import numpy as np
from PIL import Image

RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/229")
OUT_DIR = Path(__file__).resolve().parent
LEVELS = ("1280x960", "1920x1200", "960x480")
THRESH = 20
ROI_RACE_VALUE = (220.0, 306.0, 480.0, 366.0)
ROI_GENDER_VALUE = (220.0, 213.0, 480.0, 273.0)
ROIS = {"race_value": ROI_RACE_VALUE, "gender_value": ROI_GENDER_VALUE}


def roi_box(W: int, H: int, roi: tuple[float, float, float, float]) -> tuple[int, int, int, int]:
    s = min(W / 1280.0, H / 960.0)
    oy = (H - 960.0 * s) * 0.5
    x0, y0, x1, y1 = roi
    bx0 = max(0, math.floor(x0 * s))
    by0 = max(0, math.floor(oy + y0 * s))
    bx1 = min(W, math.ceil(x1 * s))
    by1 = min(H, math.ceil(oy + y1 * s))
    return bx0, by0, bx1, by1


def diff_metric(path_a: Path, path_b: Path, roi: tuple[float, float, float, float]) -> tuple[int, tuple[int, int, int, int] | None]:
    ia = Image.open(path_a).convert("RGB")
    ib = Image.open(path_b).convert("RGB")
    if ia.size != ib.size:
        raise RuntimeError(f"size mismatch {path_a} {ia.size} vs {path_b} {ib.size}")
    W, H = ia.size
    box = roi_box(W, H, roi)
    a = np.asarray(ia.crop(box), dtype=np.int16)
    b = np.asarray(ib.crop(box), dtype=np.int16)
    mask = np.abs(a - b).max(axis=2) > THRESH
    count = int(mask.sum())
    if count == 0:
        return 0, None
    ys, xs = np.where(mask)
    x0 = box[0] + int(xs.min())
    y0 = box[1] + int(ys.min())
    x1 = box[0] + int(xs.max()) + 1
    y1 = box[1] + int(ys.max()) + 1
    return count, (x0, y0, x1 - x0, y1 - y0)


def parse_stage_counts(path: Path) -> dict[str, int]:
    text = path.read_text(encoding="utf-8", errors="replace")
    parts = re.split(r"^== (.+) ==$", text, flags=re.M)
    out: dict[str, int] = {}
    for i in range(1, len(parts), 2):
        name = parts[i].strip()
        body = parts[i + 1]
        out[name] = body.count("chargen race live apply")
    return out


def measure_run(run_dir: Path, W: int, H: int) -> dict[str, object]:
    o = lambda n: run_dir / n
    metrics: dict[str, object] = {}
    pairs = [
        ("drag_out_race", "01_race_base.png", "04_drag_up_out.png", "race_value"),
        ("cancel_race", "04_drag_up_out.png", "06_after_cancel.png", "race_value"),
        ("tap_race", "06_after_cancel.png", "08_after_tap.png", "race_value"),
        ("other_row_race", "08_after_tap.png", "09_release_other_row.png", "race_value"),
        ("gender_down", "09_release_other_row.png", "10_gender_down_hold.png", "gender_value"),
        ("gender_up", "10_gender_down_hold.png", "11_after_gender_tap.png", "gender_value"),
        ("gender_total", "09_release_other_row.png", "11_after_gender_tap.png", "gender_value"),
    ]
    bboxes = []
    for name, fa, fb, roi_name in pairs:
        count, bbox = diff_metric(o(fa), o(fb), ROIS[roi_name])
        metrics[name] = count
        bboxes.append((name, count, bbox))
    metrics["_bboxes"] = bboxes

    st = parse_stage_counts(o("renderer_stages.txt"))
    def d(a: str, b: str) -> int:
        return st.get(b, 0) - st.get(a, 0)

    metrics["log_drag_down"] = d("race_base", "drag_down_hold")
    metrics["log_drag_move"] = d("drag_down_hold", "drag_move_out")
    metrics["log_drag_up_out"] = d("drag_move_out", "drag_up_out")
    metrics["log_cancel_down"] = d("drag_up_out", "cancel_down_hold")
    metrics["log_cancel_up"] = d("cancel_down_hold", "cancel_up")
    metrics["log_tap_down"] = d("cancel_up", "tap_down_hold")
    metrics["log_tap_up"] = d("tap_down_hold", "tap_up_inside")
    metrics["log_other_row"] = d("tap_up_inside", "release_other_row")
    metrics["log_gender_down"] = d("release_other_row", "gender_down_hold")
    metrics["log_gender_up"] = d("gender_down_hold", "gender_up_inside")
    return metrics


def make_aa(apk: str, level: str, raw_root: Path, roi_name: str) -> dict[str, int]:
    """Compare r1 vs r2 for the baseline and final states."""
    W, H = (int(x) for x in level.split("x"))
    r1 = raw_root / f"{apk}_{level}_r1"
    r2 = raw_root / f"{apk}_{level}_r2"
    out = {}
    for shot in ("01_race_base.png", "04_drag_up_out.png", "09_release_other_row.png",
                 "11_after_gender_tap.png"):
        count, _ = diff_metric(r1 / shot, r2 / shot, ROIS[roi_name])
        out[shot] = count
    return out


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default=str(RAW_ROOT))
    parser.add_argument("--out-dir", default=str(OUT_DIR))
    args = parser.parse_args()
    raw_root = Path(args.raw_root)
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    cols = [
        "apk", "level", "run",
        "drag_out_race_px", "cancel_race_px", "tap_race_px", "other_row_race_px",
        "gender_down_px", "gender_up_px", "gender_total_px",
        "log_drag_down", "log_drag_move", "log_drag_up_out",
        "log_cancel_down", "log_cancel_up", "log_tap_down", "log_tap_up",
        "log_other_row", "log_gender_down", "log_gender_up",
    ]
    rows = [cols]
    diffs = [["apk", "level", "run", "metric", "changed_px", "bbox_x", "bbox_y", "bbox_w", "bbox_h"]]
    for apk in ("before", "after"):
        for level in LEVELS:
            W, H = (int(x) for x in level.split("x"))
            for run in range(1, 4):
                run_dir = raw_root / f"{apk}_{level}_r{run}"
                m = measure_run(run_dir, W, H)
                rows.append([
                    apk, level, str(run),
                    str(m["drag_out_race"]), str(m["cancel_race"]), str(m["tap_race"]),
                    str(m["other_row_race"]), str(m["gender_down"]), str(m["gender_up"]),
                    str(m["gender_total"]),
                    str(m["log_drag_down"]), str(m["log_drag_move"]), str(m["log_drag_up_out"]),
                    str(m["log_cancel_down"]), str(m["log_cancel_up"]),
                    str(m["log_tap_down"]), str(m["log_tap_up"]), str(m["log_other_row"]),
                    str(m["log_gender_down"]), str(m["log_gender_up"]),
                ])
                for name, count, bbox in m["_bboxes"]:
                    if bbox is None:
                        diffs.append([apk, level, str(run), name, str(count), "-", "-", "-", "-"])
                    else:
                        diffs.append([apk, level, str(run), name, str(count),
                                      *(str(v) for v in bbox)])
    (out_dir / "results.tsv").write_text("\n".join("\t".join(r) for r in rows) + "\n", encoding="utf-8")
    (out_dir / "diff_results.tsv").write_text("\n".join("\t".join(r) for r in diffs) + "\n", encoding="utf-8")

    for apk in ("before", "after"):
        for level in LEVELS:
            r1 = raw_root / f"{apk}_{level}_r1"
            r2 = raw_root / f"{apk}_{level}_r2"
            vals = []
            for shot, roi_name in (("01_race_base.png", "race_value"),
                                   ("04_drag_up_out.png", "race_value"),
                                   ("09_release_other_row.png", "gender_value"),
                                   ("11_after_gender_tap.png", "gender_value")):
                count, _ = diff_metric(r1 / shot, r2 / shot, ROIS[roi_name])
                vals.append(f"{shot}:{count}")
            print(f"A/A {apk} {level}: " + " ".join(vals))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
