#!/usr/bin/env python3
"""Measure #230 position-based held-marker evidence from raw captures.

Outputs results.tsv and diff_results.tsv next to this script (run from anywhere).
ROIs are canvas (1280x960) rectangles converted to device px with the same
transform the capture script uses (origin top-left, x0/x1 exclusive).
"""
from __future__ import annotations

import argparse
import math
from pathlib import Path

import numpy as np
from PIL import Image

RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/230")
OUT_DIR = Path(__file__).resolve().parent
LEVELS = ("1280x960", "1920x1200", "960x480")
THRESH = 20
ROI_TAB = (100.0, 195.0, 600.0, 288.0)
ROI_DONE = (400.0, 780.0, 602.0, 842.0)
ROI_TOGGLE = (90.0, 310.0, 602.0, 380.0)
ROI_PANEL = (100.0, 195.0, 600.0, 753.0)
ROIS = {"tab": ROI_TAB, "done": ROI_DONE, "toggle": ROI_TOGGLE, "panel": ROI_PANEL}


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


PAIRS = [
    ("tab_shown", "01_main_base.png", "02_tab_down_hold.png", "tab"),
    ("tab_move_out", "02_tab_down_hold.png", "03_tab_move_out.png", "tab"),
    ("tab_move_back", "03_tab_move_out.png", "04_tab_move_back.png", "tab"),
    ("tab_main_after_up", "01_main_base.png", "05_tab_up_out.png", "panel"),
    ("done_shown", "01_main_base.png", "06_done_down_hold.png", "done"),
    ("done_move_out", "06_done_down_hold.png", "07_done_move_out.png", "done"),
    ("done_move_back", "07_done_move_out.png", "08_done_move_back.png", "done"),
    ("done_main_after_up", "01_main_base.png", "09_done_up_out.png", "panel"),
    ("toggle_shown", "10_race_base.png", "11_toggle_down_hold.png", "toggle"),
    ("toggle_move_out", "11_toggle_down_hold.png", "12_toggle_move_out.png", "toggle"),
    ("toggle_move_back", "12_toggle_move_out.png", "13_toggle_move_back.png", "toggle"),
]


def measure_run(run_dir: Path) -> tuple[dict[str, int], list[tuple[str, int, tuple[int, int, int, int] | None]]]:
    metrics: dict[str, int] = {}
    bboxes = []
    for name, fa, fb, roi_name in PAIRS:
        count, bbox = diff_metric(run_dir / fa, run_dir / fb, ROIS[roi_name])
        metrics[name] = count
        bboxes.append((name, count, bbox))
    return metrics, bboxes


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default=str(RAW_ROOT))
    parser.add_argument("--out-dir", default=str(OUT_DIR))
    args = parser.parse_args()
    raw_root = Path(args.raw_root)
    out_dir = Path(args.out_dir)
    out_dir.mkdir(parents=True, exist_ok=True)
    cols = ["apk", "level", "run"] + [p[0] + "_px" for p in PAIRS]
    rows = [cols]
    diffs = [["apk", "level", "run", "metric", "changed_px", "bbox_x", "bbox_y", "bbox_w", "bbox_h"]]
    for apk in ("before", "after"):
        for level in LEVELS:
            for run in range(1, 4):
                run_dir = raw_root / f"{apk}_{level}_r{run}"
                m, bboxes = measure_run(run_dir)
                rows.append([apk, level, str(run)] + [str(m[p[0]]) for p in PAIRS])
                for name, count, bbox in bboxes:
                    if bbox is None:
                        diffs.append([apk, level, str(run), name, str(count), "-", "-", "-", "-"])
                    else:
                        diffs.append([apk, level, str(run), name, str(count), *(str(v) for v in bbox)])
    (out_dir / "results.tsv").write_text("\n".join("\t".join(r) for r in rows) + "\n", encoding="utf-8")
    (out_dir / "diff_results.tsv").write_text("\n".join("\t".join(r) for r in diffs) + "\n", encoding="utf-8")

    # A/A: same APK r1 vs r2 at the states that must be deterministic.
    for apk in ("before", "after"):
        for level in LEVELS:
            r1 = raw_root / f"{apk}_{level}_r1"
            r2 = raw_root / f"{apk}_{level}_r2"
            vals = []
            for shot, roi_name in (("01_main_base.png", "panel"),
                                   ("03_tab_move_out.png", "tab"),
                                   ("07_done_move_out.png", "done"),
                                   ("12_toggle_move_out.png", "toggle")):
                count, _ = diff_metric(r1 / shot, r2 / shot, ROIS[roi_name])
                vals.append(f"{shot}:{count}")
            print(f"A/A {apk} {level}: " + " ".join(vals))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
