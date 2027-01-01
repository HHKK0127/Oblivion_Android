#!/usr/bin/env python3
"""Parse #268 raw logcat captures and emit results.tsv."""
from __future__ import annotations

import hashlib
import re
import sys
from pathlib import Path

RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/268")
OUT = Path(__file__).resolve().parent / "results.tsv"


def main() -> int:
    rows = []
    for run_dir in sorted(p for p in RAW_ROOT.iterdir() if p.is_dir()):
        log = (run_dir / "logcat.txt").read_text(encoding="utf-8", errors="ignore")
        loads = re.findall(
            r"BookClick SE load complete: variant=(\d) sampleId=(\d+) status=(-?\d+)", log
        )
        plays = re.findall(r"BookClick SE play: variant=(\d) sampleId=(\d+)", log)
        snd = re.findall(r"book sound: click=(\d+) variant=(-?\d+) result=(\w+)", log)
        menu = re.findall(r"book menu: .*clickSound=(\d+)", log)
        open_png = run_dir / "book_open.png"
        next_png = run_dir / "book_next.png"
        turned = (
            open_png.exists()
            and next_png.exists()
            and hashlib.md5(open_png.read_bytes()).hexdigest()
            != hashlib.md5(next_png.read_bytes()).hexdigest()
        )
        if not (run_dir / "logcat.txt").exists():
            continue
        name = run_dir.name
        apk = "before" if name.startswith("before") else "after"
        audio = "on" if name.endswith("audio_r1") and "noaudio" not in name else "no"
        rows.append(
            [
                name,
                apk,
                audio,
                ",".join(menu) or "-",
                ",".join(f"{v}:{s}:{st}" for v, s, st in loads) or "-",
                str(len(plays)),
                ",".join(f"{v}:{s}" for v, s in plays) or "-",
                ",".join(f"{c}:{v}:{r}" for c, v, r in snd) or "-",
                str(int(turned)),
            ]
        )
    header = [
        "run",
        "apk",
        "audio_enabled",
        "menu_clickSound",
        "load_complete(variant:sampleId:status)",
        "play_count",
        "plays(variant:sampleId)",
        "book_sound(click:variant:result)",
        "page_turned",
    ]
    lines = ["\t".join(header)] + ["\t".join(r) for r in rows]
    OUT.write_text("\n".join(lines) + "\n", encoding="utf-8")
    print("\n".join(lines))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
