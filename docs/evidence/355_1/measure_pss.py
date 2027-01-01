#!/usr/bin/env python3
"""Measure chargen-stage PSS on emulator-5554 under EMULATOR_RULES v1.0.

Each run is a fresh app process (am force-stop -> start):
  title        : wait `Found 15 races`, settle 2 s, dumpsys meminfo
  chargen-main : wait `Found 15 races`, New -> `Game started!`, settle 2 s
  hud          : chargen-main path -> Done -> Yes -> `startGame() called`, settle 5 s
Raw dumpsys/logcat/proc_meminfo go to D:/Oblivion_work/evidence_raw/355_1.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import re
import subprocess
import time
from datetime import datetime, timezone
from pathlib import Path

ADB = "/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe"
SERIAL = "emulator-5554"
RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/355_1")
STAGES = ("title", "chargen-main", "hud")
RUNS = 3


def adb(*args: str, timeout: int = 90) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [ADB, "-s", SERIAL, *args],
        capture_output=True,
        text=True,
        timeout=timeout,
        check=False,
    )


def now_utc() -> str:
    return datetime.now(timezone.utc).replace(microsecond=0).isoformat().replace("+00:00", "Z")


def logcat() -> str:
    return adb("logcat", "-d", "-v", "time", timeout=60).stdout


def wait_log(needle: str, timeout_s: int) -> bool:
    end = time.time() + timeout_s
    while time.time() < end:
        if needle in logcat():
            return True
        time.sleep(2)
    return False


def parse_meminfo(text: str, log_text: str = "") -> dict[str, int | None]:
    def find(pattern: str, flags: int = 0) -> int | None:
        m = re.search(pattern, text, flags)
        return int(m.group(1)) if m else None

    return {
        "total_pss_kb": find(r"TOTAL PSS:\s+(\d+)"),
        "total_rss_kb": find(r"TOTAL RSS:\s+(\d+)"),
        "native_heap_pss_kb": find(r"Native Heap:\s+(\d+)"),
        "graphics_pss_kb": find(r"Graphics:\s+(\d+)"),
        "unknown_pss_kb": find(r"^\s*Unknown\s+(\d+)", re.MULTILINE),
        "gl_mtrack_kb": find(r"GL mtrack\s+(\d+)"),
        "mem_total_kb": find(r"MemTotal:\s+(\d+)\s+kB"),
        "texture_upload_events": len(re.findall(r"Texture uploaded: ID=", log_text)),
    }


def start_app() -> None:
    adb("shell", "am", "force-stop", "com.example.oblivion")
    adb("shell", "input", "keyevent", "KEYCODE_WAKEUP")
    adb("shell", "wm", "dismiss-keyguard")
    adb("logcat", "-c")
    adb("shell", "am", "start", "-n", "com.example.oblivion/.MainActivity")


def capture_stage(stage: str, run: int, reuse_existing: bool = False) -> dict:
    raw_dir = RAW_ROOT / f"{stage}_r{run}"
    raw_dir.mkdir(parents=True, exist_ok=True)
    if reuse_existing and (raw_dir / "meminfo.txt").exists():
        mem_text = (raw_dir / "meminfo.txt").read_text(encoding="utf-8", errors="replace")
        proc_text = (raw_dir / "proc_meminfo.txt").read_text(encoding="utf-8", errors="replace")
        log_text = (raw_dir / "logcat.txt").read_text(encoding="utf-8", errors="replace")
        meta = json.loads((raw_dir / "meta.json").read_text(encoding="utf-8"))
        parsed = parse_meminfo(mem_text + "\n" + proc_text, log_text)
        parsed.update(meta)
        if stage != "hud":
            return parsed
    start_app()
    if not wait_log("Found 15 races", 180):
        raise RuntimeError(f"{stage} r{run}: title gate timeout")
    if stage == "title":
        gate = "Found 15 races"
        time.sleep(2)
    else:
        adb("shell", "input", "tap", "717", "943")
        if not wait_log("Game started! Opening character creation", 25):
            raise RuntimeError(f"{stage} r{run}: chargen gate timeout")
        gate = "Game started! Opening character creation"
        if stage == "chargen-main":
            time.sleep(2)
        else:
            time.sleep(2)
            adb("shell", "input", "tap", "625", "990")
            time.sleep(2.5)
            for _attempt in range(3):
                adb("shell", "input", "tap", "958", "634")
                if wait_log("startGame() called - skipping launcher and title screen", 4):
                    break
                time.sleep(1)
            else:
                raise RuntimeError(f"{stage} r{run}: hud gate timeout")
            gate = "startGame() called - skipping launcher and title screen"
            time.sleep(2)
            adb("shell", "input", "tap", "960", "744")
            time.sleep(5)
    captured_at = now_utc()
    mem_text = adb("shell", "dumpsys", "meminfo", "com.example.oblivion", timeout=60).stdout
    proc_text = adb("shell", "cat", "/proc/meminfo", timeout=60).stdout
    log_text = logcat()
    (raw_dir / "meminfo.txt").write_text(mem_text, encoding="utf-8")
    (raw_dir / "proc_meminfo.txt").write_text(proc_text, encoding="utf-8")
    (raw_dir / "logcat.txt").write_text(log_text, encoding="utf-8")
    parsed = parse_meminfo(mem_text + "\n" + proc_text, log_text)
    meta = {
        "stage": stage,
        "run": run,
        "gate": gate,
        "captured_at": captured_at,
        "raw_dir": str(raw_dir),
        "hud_state": "on (debug build default; 2-finger gesture not injectable via adb)" if stage == "hud" else "off/not-rendered",
    }
    (raw_dir / "meta.json").write_text(json.dumps(meta, ensure_ascii=False, indent=2) + "\n", encoding="utf-8")
    parsed.update(meta)
    return parsed


def main() -> int:
    global RAW_ROOT
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default=str(RAW_ROOT))
    parser.add_argument("--reuse-existing", action="store_true")
    args = parser.parse_args()
    RAW_ROOT = Path(args.raw_root)
    RAW_ROOT.mkdir(parents=True, exist_ok=True)

    # Capture shared environment raw sources.
    env_dir = RAW_ROOT / "env"
    env_dir.mkdir(exist_ok=True)
    for name, cmd in {
        "wm_size.txt": ("shell", "wm", "size"),
        "wm_density.txt": ("shell", "wm", "density"),
        "rotation.txt": ("shell", "settings", "get", "system", "user_rotation"),
        "power.txt": ("shell", "dumpsys", "power"),
        "insets.txt": ("shell", "dumpsys", "window"),
    }.items():
        text = adb(*cmd, timeout=60).stdout
        if name == "insets.txt":
            text = "\n".join(line for line in text.splitlines() if "inset" in line.lower())
        (env_dir / name).write_text(text, encoding="utf-8")

    adb("shell", "svc", "power", "stayon", "true")
    results = []
    try:
        for stage in STAGES:
            for run in range(1, RUNS + 1):
                result = capture_stage(stage, run, args.reuse_existing)
                results.append(result)
                print(
                    f"{stage} r{run}: PSS={result['total_pss_kb']} RSS={result['total_rss_kb']} "
                    f"native={result['native_heap_pss_kb']}",
                    flush=True,
                )
                adb("shell", "am", "force-stop", "com.example.oblivion")
    finally:
        adb("shell", "svc", "power", "stayon", "false")
    (RAW_ROOT / "measurements.json").write_text(
        json.dumps(results, ensure_ascii=False, indent=2) + "\n", encoding="utf-8"
    )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
