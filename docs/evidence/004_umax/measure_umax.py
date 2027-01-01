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


def diff_metrics(before: np.ndarray, after: np.ndarray, level: tuple[int, int]) -> dict:
    height, width = before.shape[:2]
    s = min(width / 1280.0, height / 960.0)
    diff = np.max(np.abs(before - after), axis=2)

    def box(x0: float, y0: float, x1: float, y1: float, hud_guard: bool) -> np.ndarray:
        xa, xb = max(0, int(round(x0 * s))), min(width, int(round(x1 * s)))
        ya, yb = max(0, int(round(y0 * s))), min(height, int(round(y1 * s)))
        d = diff[ya:yb, xa:xb]
        if hud_guard:
            mask = np.ones_like(d, dtype=bool)
            hx, hy = int(round(320 * s)), int(round(300 * s))
            # global mask: exclude x<320s, y<300s
            ys = np.arange(ya, yb)[:, None]
            xs = np.arange(xa, xb)[None, :]
            mask = ~((xs < hx) & (ys < hy))
            d = np.where(mask, d, 0)
            return d
        return d

    top = box(70, 66, 630, 110, True)
    right = box(630, 110, 674, 850, True)
    inner = box(74, 114, 626, 846, True)

    def stats(region: np.ndarray) -> tuple[int, int, int]:
        total = int(region.size)
        changed = int((region > THRESHOLD).sum())
        maxv = int(region.max()) if total else 0
        return changed, total, maxv

    top_changed, top_total, top_max = stats(top)
    right_changed, right_total, right_max = stats(right)
    inner_changed, inner_total, inner_max = stats(inner)
    ys, xs = np.where(top > THRESHOLD)
    bbox = None
    if len(xs):
        xa, xb = int(round(70 * s)), int(round(630 * s))
        ya, yb = int(round(66 * s)), int(round(110 * s))
        bbox = (int(xs.min()) + xa, int(ys.min()) + ya, int(xs.max()) + xa, int(ys.max()) + ya)
    return {
        "top_changed": top_changed,
        "top_total": top_total,
        "top_max": top_max,
        "right_changed": right_changed,
        "right_total": right_total,
        "right_max": right_max,
        "inner_changed": inner_changed,
        "inner_total": inner_total,
        "inner_max": inner_max,
        "top_bbox": bbox,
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
