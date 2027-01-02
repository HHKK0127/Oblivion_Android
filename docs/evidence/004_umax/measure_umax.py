#!/usr/bin/env python3
"""Analyze #004 uMax raw captures and write results/raw manifest for v1.0 evidence."""
from __future__ import annotations

import argparse
import csv
import hashlib
import re
from pathlib import Path

import numpy as np
from PIL import Image

CANVAS_W = 560
CANVAS_H = 740
LEVELS = ((1280, 960), (1920, 1200), (960, 480))
APKS = ("before", "after")
RUNS = 3
THRESHOLD = 20

# Debug build HUD overlay actually drawn on top of the GL surface in these
# captures: the Android debug toggle button (btn_debug_toggle, 36dp + margin
# 10dp at top|start). wm density=240 (1dp=1.5px) puts its geometric rect at
# device (15,15,69,69); the drawing measured from before_<WxH>_r1/screen.png
# matches that (solid fill x[16,68), 1px semi-transparent AA ring at the
# border). The full rect including the AA ring is excluded because the button
# is alpha 0.7 and the ring blends the scene. The native DebugHUD text is not
# drawn at the chargen-main stage, so this is the only overlay. Counting
# domains subtract this rectangle so that total/changed/max/bbox share one
# domain.
HUD_RECT_DEVICE = (15, 15, 69, 69)

# Fixed HUD∩ROI overlap in device px, keyed by (level, roi). The counting
# domain is the ROI minus this overlap, so any change to the debug button rect
# or to an ROI must update this table and results.tsv. The assert in
# diff_metrics fails loudly otherwise, so an accidental overlap cannot quietly
# shrink the domain. Note the s=1.0 non-overlap is only 1 px wide (ROI left 70
# vs button right 69), so a small density/margin change re-introduces it.
EXPECTED_HUD_OVERLAP = {
    ("1280x960", "top"): 0,
    ("1280x960", "right"): 0,
    ("1280x960", "inner"): 0,
    ("1920x1200", "top"): 0,
    ("1920x1200", "right"): 0,
    ("1920x1200", "inner"): 0,
    ("960x480", "top"): 748,
    ("960x480", "right"): 0,
    ("960x480", "inner"): 384,
}


def sha256(path: Path) -> str:
    h = hashlib.sha256()
    with path.open("rb") as handle:
        for chunk in iter(lambda: handle.read(1 << 20), b""):
            h.update(chunk)
    return h.hexdigest()


def capture_time(run_dir: Path) -> str:
    text = (run_dir / "env.txt").read_text(encoding="utf-8", errors="replace")
    m = re.search(r"captured_at\s+(\S+)", text)
    return m.group(1) if m else ""


def load(path: Path) -> np.ndarray:
    return np.asarray(Image.open(path).convert("RGB"), dtype=np.int16)


def hud_domain(xa: int, xb: int, ya: int, yb: int) -> np.ndarray:
    """Boolean mask over device px [xa,xb)x[ya,yb): True outside HUD_RECT_DEVICE."""
    xs = np.arange(xa, xb)[None, :]
    ys = np.arange(ya, yb)[:, None]
    hx0, hy0, hx1, hy1 = HUD_RECT_DEVICE
    hud = (xs >= hx0) & (xs < hx1) & (ys >= hy0) & (ys < hy1)
    return ~hud


def diff_metrics(before: np.ndarray, after: np.ndarray, level: tuple[int, int]) -> dict:
    height, width = before.shape[:2]
    s = min(width / 1280.0, height / 960.0)
    diff = np.max(np.abs(before - after), axis=2)

    def box(x0: float, y0: float, x1: float, y1: float) -> tuple[np.ndarray, np.ndarray, int, int]:
        xa, xb = max(0, int(round(x0 * s))), min(width, int(round(x1 * s)))
        ya, yb = max(0, int(round(y0 * s))), min(height, int(round(y1 * s)))
        return diff[ya:yb, xa:xb], hud_domain(xa, xb, ya, yb), xa, ya

    def stats(region: np.ndarray, domain: np.ndarray) -> tuple[int, int, int]:
        masked = np.where(domain, region, 0)
        total = int(domain.sum())
        changed = int((masked > THRESHOLD).sum())
        maxv = int(masked.max()) if total else 0
        return changed, total, maxv

    def bbox(region: np.ndarray, domain: np.ndarray, xa: int, ya: int) -> tuple[int, int, int, int] | None:
        masked = np.where(domain, region, 0)
        ys, xs = np.where(masked > THRESHOLD)
        if not len(xs):
            return None
        return (int(xs.min()) + xa, int(ys.min()) + ya, int(xs.max()) + xa + 1, int(ys.max()) + ya + 1)

    top, top_dom, top_xa, top_ya = box(70, 66, 630, 110)
    right, right_dom, right_xa, right_ya = box(630, 110, 674, 850)
    inner, inner_dom, inner_xa, inner_ya = box(74, 114, 626, 846)

    # total = ROI area - HUD overlap; assert the overlap matches the fixed table.
    key = f"{width}x{height}"
    for name, dom in (("top", top_dom), ("right", right_dom), ("inner", inner_dom)):
        overlap = dom.size - int(dom.sum())
        expected = EXPECTED_HUD_OVERLAP[(key, name)]
        if overlap != expected:
            raise SystemExit(
                f"HUD overlap changed for {key}/{name}: {overlap} != {expected}. "
                "Update EXPECTED_HUD_OVERLAP and results.tsv (button rect or ROI changed)."
            )

    top_changed, top_total, top_max = stats(top, top_dom)
    right_changed, right_total, right_max = stats(right, right_dom)
    inner_changed, inner_total, inner_max = stats(inner, inner_dom)
    return {
        "top_changed": top_changed,
        "top_total": top_total,
        "top_max": top_max,
        "top_bbox": bbox(top, top_dom, top_xa, top_ya),
        "right_changed": right_changed,
        "right_total": right_total,
        "right_max": right_max,
        "right_bbox": bbox(right, right_dom, right_xa, right_ya),
        "inner_changed": inner_changed,
        "inner_total": inner_total,
        "inner_max": inner_max,
    }


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default="/mnt/d/Oblivion_work/evidence_raw/004")
    parser.add_argument(
        "--evidence-dir",
        default=str(Path(__file__).resolve().parent),
    )
    args = parser.parse_args()
    raw_root = Path(args.raw_root)
    out_dir = Path(args.evidence_dir)
    out_dir.mkdir(parents=True, exist_ok=True)

    # Quantized repo copies (*_q256_<WxH>.png).
    for apk in APKS:
        for width, height in LEVELS:
            run_dir = raw_root / f"{apk}_{width}x{height}_r1"
            im = Image.open(run_dir / "screen.png").convert("RGB")
            if im.size != (width, height):
                raise SystemExit(f"unexpected size {im.size} for {run_dir}")
            q = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT)
            q.save(out_dir / f"{apk}_q256_{width}x{height}.png", optimize=True)

    rows = []
    for width, height in LEVELS:
        s = min(width / 1280.0, height / 960.0)
        w_dev = CANVAS_W * s
        h_dev = CANVAS_H * s
        umax_before = w_dev / 1024.0
        vmax_before = h_dev / 1024.0
        umax_after = CANVAS_W / 1024.0
        vmax_after = CANVAS_H / 1024.0
        imgs = {}
        for apk in APKS:
            imgs[apk] = [
                load(raw_root / f"{apk}_{width}x{height}_r{run}" / "screen.png")
                for run in range(1, RUNS + 1)
            ]
        for run in range(1, RUNS + 1):
            m = diff_metrics(imgs["before"][run - 1], imgs["after"][run - 1], (width, height))
            rows.append(
                {
                    "scale_level": f"{width}x{height}",
                    "s": f"{s:.2f}",
                    "w_dev": f"{w_dev:.0f}",
                    "h_dev": f"{h_dev:.0f}",
                    "uMax_before": f"{umax_before:.6f}",
                    "uMax_after": f"{umax_after:.6f}",
                    "vMax_before": f"{vmax_before:.6f}",
                    "vMax_after": f"{vmax_after:.6f}",
                    "run": run,
                    **m,
                }
            )
        # A/A: before run1 vs run2, same input series.
        aa = diff_metrics(imgs["before"][0], imgs["before"][1], (width, height))
        rows.append(
            {
                "scale_level": f"{width}x{height}",
                "s": f"{s:.2f}",
                "w_dev": f"{w_dev:.0f}",
                "h_dev": f"{h_dev:.0f}",
                "uMax_before": "A/A",
                "uMax_after": "A/A",
                "vMax_before": "A/A",
                "vMax_after": "A/A",
                "run": "A/A",
                **aa,
            }
        )

    fieldnames = list(rows[0].keys())
    with (out_dir / "results.tsv").open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(handle, fieldnames=fieldnames, delimiter="\t")
        writer.writeheader()
        writer.writerows(rows)

    raw_rows = []
    for path in sorted(raw_root.rglob("*")):
        if not path.is_file() or path.name == "RAW_MANIFEST.tsv":
            continue
        if path.suffix.lower() == ".apk":
            continue  # input APKs (before/after) are not capture raw data
        rel = path.relative_to(raw_root)
        run = rel.parts[0] if len(rel.parts) > 1 else path.stem
        captured = capture_time(path.parent) if (path.parent / "env.txt").exists() else ""
        raw_rows.append(
            {
                "size_bytes": path.stat().st_size,
                "path": "D:/Oblivion_work/evidence_raw/004/" + rel.as_posix(),
                "sha256": sha256(path),
                "task": "004",
                "run": run,
                "captured_at": captured,
                "再取得手順": "docs/evidence/004_umax/capture_004.py を再実行",
            }
        )
    with (out_dir / "RAW_MANIFEST.tsv").open("w", encoding="utf-8", newline="") as handle:
        writer = csv.DictWriter(
            handle,
            fieldnames=["size_bytes", "path", "sha256", "task", "run", "captured_at", "再取得手順"],
            delimiter="\t",
        )
        writer.writeheader()
        writer.writerows(raw_rows)
    print(f"wrote {out_dir / 'results.tsv'} ({len(rows)} rows) and RAW_MANIFEST ({len(raw_rows)} files)")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
