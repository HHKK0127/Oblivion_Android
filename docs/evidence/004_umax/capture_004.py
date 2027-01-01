#!/usr/bin/env python3
"""Capture #004 uMax evidence (D10 before/after x 3 levels x n=3).

Fresh app launch per run (am force-stop -> am start). Levels are run in the
fixed order 1280x960 -> 1920x1200 -> 960x480. Raw captures go to
/mnt/d/Oblivion_work/evidence_raw/004/<apk>_<WxH>_r<N>/.
"""
from __future__ import annotations

import argparse
import subprocess
import time
from datetime import datetime, timezone
from pathlib import Path

ADB = "/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe"
SERIAL = "emulator-5554"
RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/004")
APKS = {
    "before": Path(r"D:\Oblivion_work\evidence_raw\004\before\app-debug-before.apk"),
    "after": Path(r"D:\Oblivion_work\evidence_raw\004\after\app-debug-after.apk"),
}
LEVELS = (
    ("1280x960", 1280, 960, 490, 758),
    ("1920x1200", 1920, 1200, 740, 955),
    ("960x480", 960, 480, 350, 380),
)


def adb(*args: str, timeout: int = 90, binary: bool = False):
    return subprocess.run(
        [ADB, "-s", SERIAL, *args],
        capture_output=True,
        text=not binary,
        timeout=timeout,
        check=False,
    )


def sh(*args: str, timeout: int = 90) -> str:
    return adb(*args, timeout=timeout).stdout


def now_utc() -> str:
    return datetime.now(timezone.utc).replace(microsecond=0).isoformat().replace("+00:00", "Z")


def logcat() -> str:
    return sh("logcat", "-d", "-v", "time", timeout=60)


def wait_log(needle: str, timeout_s: int) -> bool:
    end = time.time() + timeout_s
    while time.time() < end:
        if needle in logcat():
            return True
        time.sleep(2)
    return False


def device_apk_sha() -> tuple[str, str]:
    pm_path = sh("shell", "pm", "path", "com.example.oblivion").strip()
    if pm_path.startswith("package:"):
        path = pm_path[len("package:") :]
        sha = sh("shell", "sha256sum", path, timeout=120).strip()
    else:
        path, sha = pm_path, ""
    return pm_path, sha


def env_capture() -> str:
    parts = [f"captured_at {now_utc()}"]
    for name, cmd in (
        ("wm_size", ("shell", "wm", "size")),
        ("wm_density", ("shell", "wm", "density")),
        ("rotation", ("shell", "settings", "get", "system", "user_rotation")),
        ("power", ("shell", "dumpsys", "power")),
        ("keyguard", ("shell", "dumpsys", "window")),
        ("insets", ("shell", "dumpsys", "window")),
    ):
        text = sh(*cmd, timeout=60)
        if name == "keyguard":
            text = "\n".join(
                line for line in text.splitlines()
                if "keyguard" in line.lower() or "mDreamingLockscreen" in line
            )
        if name == "insets":
            text = "\n".join(line for line in text.splitlines() if "inset" in line.lower())
        if name == "power":
            text = "\n".join(
                line for line in text.splitlines() if "mWakefulness=" in line
            )
        parts.append(f"[{name}]\n{text.strip()}")
    return "\n".join(parts) + "\n"


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default=str(RAW_ROOT))
    parser.add_argument("--runs", type=int, default=3)
    args = parser.parse_args()
    raw_root = Path(args.raw_root)
    raw_root.mkdir(parents=True, exist_ok=True)
    adb("shell", "svc", "power", "stayon", "true")
    try:
        for apk_name in ("before", "after"):
            apk_path = APKS[apk_name]
            r = adb("install", "-r", "-t", str(apk_path), timeout=180)
            if r.returncode != 0:
                raise RuntimeError(f"install {apk_name} failed: {r.stderr}")
            pkg_info = sh("shell", "dumpsys", "package", "com.example.oblivion")
            version = "\n".join(
                line.strip()
                for line in pkg_info.splitlines()
                if "versionName" in line or "versionCode" in line or "lastUpdateTime" in line
            )
            for label, width, height, tap_x, tap_y in LEVELS:
                for run in range(1, args.runs + 1):
                    run_dir = raw_root / f"{apk_name}_{label}_r{run}"
                    run_dir.mkdir(parents=True, exist_ok=True)
                    sh("shell", "wm", "size", f"{width}x{height}")
                    sh("shell", "wm", "density", "240")
                    time.sleep(1)
                    sh("shell", "am", "force-stop", "com.example.oblivion")
                    sh("shell", "input", "keyevent", "KEYCODE_WAKEUP")
                    sh("shell", "wm", "dismiss-keyguard")
                    sh("logcat", "-c")
                    sh("shell", "am", "start", "-n", "com.example.oblivion/.MainActivity")
                    if not wait_log("Found 15 races", 180):
                        raise RuntimeError(f"{apk_name} {label} r{run}: title gate timeout")
                    time.sleep(1)
                    sh("shell", "input", "tap", str(tap_x), str(tap_y))
                    if not wait_log("Game started! Opening character creation", 30):
                        raise RuntimeError(f"{apk_name} {label} r{run}: chargen gate timeout")
                    time.sleep(3)
                    png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
                    (run_dir / "screen.png").write_bytes(png)
                    (run_dir / "logcat.txt").write_text(logcat(), encoding="utf-8")
                    pm_path, pre_sha = device_apk_sha()
                    meta = [
                        env_capture().strip(),
                        f"[apk_on_device]\npm_path {pm_path}\nsha256 {pre_sha}",
                        f"[package]\n{version}",
                        f"[input]\nrequested {width}x{height}\ntap {tap_x} {tap_y}",
                    ]
                    (run_dir / "env.txt").write_text("\n".join(meta) + "\n", encoding="utf-8")
                    sh("shell", "am", "force-stop", "com.example.oblivion")
                    print(f"{apk_name} {label} r{run}: captured", flush=True)
            # post-series device APK check
            pm_path, post_sha = device_apk_sha()
            (raw_root / f"{apk_name}_device.txt").write_text(
                f"pm path: {pm_path}\nsha256: {post_sha}\n{version}\ncaptured_at: {now_utc()}\n",
                encoding="utf-8",
            )
        sh("shell", "wm", "size", "reset")
        sh("shell", "wm", "size")
    finally:
        sh("shell", "svc", "power", "stayon", "false")
        sh("shell", "wm", "size", "reset")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
