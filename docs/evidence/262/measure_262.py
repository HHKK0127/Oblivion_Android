#!/usr/bin/env python3
"""Measure #262 inventory name wrap from raw emulator screenshots.

Geometry (canvas 1280x960, from ui_inventory_panel.cpp):
  layoutScale s = min(W/1280, H/960)
  originX = (W - 745*s)/2, originY = H - 795*s
  row top = 82 + 81*i (i=1 Iron Sword, 3 Leather Helm, 5 Health Potion)
  name x0 = 120, wrap limit = 120 + 280 = 400, value col0 center = 458
ROI for before/after diff = inventory window: canvas x[40,685) y[90,576).
Expected before/after change bbox = name columns of rows 3 and 5:
  canvas x[120,450), y[325,406) U y[487,568).
Overflow strip = canvas x[402,431): name ink that crossed the 280px wrap limit
without reaching the value column (ink starts around canvas 431.7).
Values: value-col0 ink is measured on after runs only (before name overflow
overlaps that strip); values themselves are unchanged by #262.
"""
from __future__ import annotations

import hashlib
import re
import sys
from pathlib import Path

import numpy as np
from PIL import Image

RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/262")
OUT_DIR = Path(__file__).resolve().parent
LEVELS = ("1280x960", "1920x1200", "960x480")
ROWS = ((3, "Leather Helm"), (5, "Health Potion"))
INK_SUM = 350
CHANGED = 20


def geom(W: int, H: int):
    s = min(W / 1280.0, H / 960.0)
    ox = (W - 745.0 * s) / 2.0
    oy = H - 795.0 * s
    return s, ox, oy


def ink_mask(rgb: np.ndarray) -> np.ndarray:
    return rgb.sum(axis=2) < INK_SUM


def bands_1d(mask_1d: np.ndarray, min_gap: int = 2) -> list[tuple[int, int]]:
    ys = np.where(mask_1d)[0]
    if len(ys) == 0:
        return []
    out = []
    st = pr = int(ys[0])
    for y in ys[1:]:
        y = int(y)
        if y - pr > min_gap:
            out.append((st, pr))
            st = y
        pr = y
    out.append((st, pr))
    return out


def measure_run(run_dir: Path) -> dict:
    m = re.match(r"(before|after)_(\d+)x(\d+)_r(\d+)$", run_dir.name)
    if not m:
        raise ValueError(run_dir.name)
    apk, W, H, r = m.group(1), int(m.group(2)), int(m.group(3)), int(m.group(4))
    im = Image.open(run_dir / "screen.png").convert("RGB")
    if im.size != (W, H):
        raise RuntimeError(f"{run_dir}: size {im.size} != {(W, H)}")
    a = np.array(im).astype(int)
    s, ox, oy = geom(W, H)
    rows = []
    for i, name in ROWS:
        top = 82 + 81 * i
        y0 = int(round(oy + (top + 4) * s))
        y1 = int(round(oy + (top + 78) * s))
        # Name analysis region starts at canvas 140 (not 120) so the 960x480
        # HUD status text (white/black, canvas x<=131 at that level) cannot
        # enter the band-height measurement. Overflow strip / value columns are
        # far to the right and unaffected.
        nx0 = int(round(ox + 140 * s))
        nx1 = int(round(ox + 402 * s))
        sub = ink_mask(a[y0:y1, nx0:nx1])
        # Single-line ink band height is ~39*s px, the two-line block adds
        # linePitch (32*s px) -> ~70*s px. Threshold at 52*s separates them.
        ys0 = np.where(sub.any(axis=1))[0]
        bh0 = int(ys0.max() - ys0.min() + 1) if len(ys0) else 0
        nlines = 2 if bh0 > 52.0 * s else 1
        prof = sub.sum(axis=1)
        line_runs = bands_1d(prof > 0, min_gap=1)
        # full ink band (bbox) in the name column up to the wrap limit
        ys = np.where(sub.any(axis=1))[0]
        xs = np.where(sub.any(axis=0))[0]
        bh = int(ys.max() - ys.min() + 1) if len(ys) else 0
        nleft = int(xs.min() + nx0) if len(xs) else -1
        nright = int(xs.max() + nx0) if len(xs) else -1
        line_bboxes = []
        for (b0, b1) in line_runs:
            ls = sub[b0 : b1 + 1]
            lxs = np.where(ls.any(axis=0))[0]
            line_bboxes.append(
                (int(lxs.min() + nx0), int(lxs.max() + nx0), int(b0 + y0), int(b1 + y0))
                if len(lxs)
                else None
            )
        # overflow strip canvas x[402,431)
        sx0 = int(round(ox + 402 * s))
        sx1 = int(round(ox + 431 * s))
        strip = ink_mask(a[y0:y1, sx0:sx1])
        overflow_px = int(strip.sum())
        # value col0 ink (canvas x[405,496)); only unambiguous on after runs
        vx0 = int(round(ox + 405 * s))
        vx1 = int(round(ox + 496 * s))
        vsub = ink_mask(a[y0:y1, vx0:vx1])
        vxs = np.where(vsub.any(axis=0))[0]
        vleft = int(vxs.min() + vx0) if len(vxs) else -1
        vright = int(vxs.max() + vx0) if len(vxs) else -1
        wrap_limit = ox + 400.0 * s
        gap = (vleft - wrap_limit) if (apk == "after" and vleft >= 0) else None
        rows.append(
            {
                "level": f"{W}x{H}",
                "s": f"{s:.4f}",
                "run": r,
                "apk": apk,
                "row": name,
                "lines": nlines,
                "band_h": bh,
                "name_left": nleft,
                "name_right": nright,
                "wrap_limit": f"{wrap_limit:.2f}",
                "overflow_px": overflow_px,
                "value_left": vleft if apk == "after" else -1,
                "value_right": vright if apk == "after" else -1,
                "gap_px": f"{gap:.2f}" if gap is not None else "-",
                "gap_canvas": f"{gap / s:.2f}" if gap is not None else "-",
                "line_bboxes": line_bboxes,
            }
        )
    return {"key": run_dir.name, "apk": apk, "level": f"{W}x{H}", "W": W, "H": H, "r": r, "rows": rows}


def roi_diff(a: np.ndarray, b: np.ndarray, W: int, H: int) -> tuple[int, tuple[int, int, int, int] | None]:
    s, ox, oy = geom(W, H)
    x0 = int(round(ox + 40 * s))
    x1 = int(round(ox + 685 * s))
    y0 = int(round(oy + 90 * s))
    y1 = int(round(oy + 576 * s))
    da = a[y0:y1, x0:x1]
    db = b[y0:y1, x0:x1]
    diff = np.abs(da - db).max(axis=2)
    mask = diff > CHANGED
    n = int(mask.sum())
    if n == 0:
        return 0, None
    ys, xs = np.where(mask)
    return n, (int(xs.min() + x0), int(ys.min() + y0), int(xs.max() + x0), int(ys.max() + y0))


def expected_bbox(W: int, H: int) -> tuple[int, int, int, int]:
    s, ox, oy = geom(W, H)
    return (
        int(round(ox + 120 * s)),
        int(round(oy + 325 * s)),
        int(round(ox + 450 * s)),
        int(round(oy + 568 * s)),
    )


def main() -> int:
    runs = {}
    for d in sorted(RAW_ROOT.iterdir()):
        if d.is_dir() and re.match(r"(before|after)_\d+x\d+_r\d+$", d.name):
            if (d / "screen.png").exists():
                mr = measure_run(d)
                runs[d.name] = mr
    cols = [
        "level",
        "s",
        "run",
        "apk",
        "row",
        "lines",
        "band_h_px",
        "name_left_px",
        "name_right_px",
        "wrap_limit_px",
        "overflow_strip_px",
        "value_left_px",
        "value_right_px",
        "gap_px",
        "gap_canvas",
    ]
    lines = ["\t".join(cols)]
    for key in sorted(runs):
        for row in runs[key]["rows"]:
            lines.append(
                "\t".join(
                    str(row[c])
                    for c in (
                        "level",
                        "s",
                        "run",
                        "apk",
                        "row",
                        "lines",
                        "band_h",
                        "name_left",
                        "name_right",
                        "wrap_limit",
                        "overflow_px",
                        "value_left",
                        "value_right",
                        "gap_px",
                        "gap_canvas",
                    )
                )
            )
    (OUT_DIR / "results.tsv").write_text("\n".join(lines) + "\n", encoding="utf-8")

    # pair diffs: before vs after same level/run, and A/A within each apk
    dcols = ["level", "pair", "changed_gt20_px", "bbox_x0", "bbox_y0", "bbox_x1", "bbox_y1", "inside_expected"]
    dlines = ["\t".join(dcols)]
    for lvl in LEVELS:
        for r in (1, 2, 3):
            b = runs.get(f"before_{lvl}_r{r}")
            af = runs.get(f"after_{lvl}_r{r}")
            if b and af:
                ia = np.array(Image.open(RAW_ROOT / f"before_{lvl}_r{r}" / "screen.png").convert("RGB")).astype(int)
                ib = np.array(Image.open(RAW_ROOT / f"after_{lvl}_r{r}" / "screen.png").convert("RGB")).astype(int)
                n, bb = roi_diff(ia, ib, b["W"], b["H"])
                eb = expected_bbox(b["W"], b["H"])
                inside = (
                    bb is not None
                    and bb[0] >= eb[0]
                    and bb[1] >= eb[1]
                    and bb[2] <= eb[2]
                    and bb[3] <= eb[3]
                )
                dlines.append(
                    "\t".join(
                        [lvl, f"before_r{r}_vs_after_r{r}", str(n)]
                        + ([str(v) for v in bb] if bb else ["-", "-", "-", "-"])
                        + [str(int(inside))]
                    )
                )
            if r != 1:
                continue
            for apk in ("before", "after"):
                p1 = RAW_ROOT / f"{apk}_{lvl}_r1" / "screen.png"
                p2 = RAW_ROOT / f"{apk}_{lvl}_r2" / "screen.png"
                if p1.exists() and p2.exists():
                    ia = np.array(Image.open(p1).convert("RGB")).astype(int)
                    ib = np.array(Image.open(p2).convert("RGB")).astype(int)
                    n, bb = roi_diff(ia, ib, runs[f"{apk}_{lvl}_r1"]["W"], runs[f"{apk}_{lvl}_r1"]["H"])
                    dlines.append(
                        "\t".join(
                            [lvl, f"A/A_{apk}_r1_vs_r2", str(n)]
                            + ([str(v) for v in bb] if bb else ["-", "-", "-", "-"])
                            + ["-"]
                        )
                    )
    (OUT_DIR / "diff_results.tsv").write_text("\n".join(dlines) + "\n", encoding="utf-8")
    # Saved previews: 256-color median cut from r1 raw captures (numbers above
    # are computed on the unquantized raw screenshots).
    for apk in ("before", "after"):
        for lvl in LEVELS:
            src = RAW_ROOT / f"{apk}_{lvl}_r1" / "screen.png"
            if src.exists():
                im = Image.open(src).convert("RGB")
                q = im.quantize(colors=256, method=Image.Quantize.MEDIANCUT)
                q.save(OUT_DIR / f"{apk}_q256_{lvl}.png", optimize=True)
    print("\n".join(lines))
    print("--- diffs")
    print("\n".join(dlines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
