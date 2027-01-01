#!/usr/bin/env python3
"""Capture #268 book page-turn SoundPool evidence (before/after APK x n runs).

Each run walks title -> chargen -> startGame, opens book 0x0008209A via the
debug console, screenshots page 1, taps Next, screenshots page 2 and saves the
logcat plus environment readings. Raw captures go to
/mnt/d/Oblivion_work/evidence_raw/268/<label>/.
"""
from __future__ import annotations

import argparse
import subprocess
import time
from datetime import datetime, timezone
from pathlib import Path

ADB = "/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe"
SERIAL = "emulator-5554"
RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/268")
APKS = {
    "before": Path(r"D:\Oblivion_work\evidence_build\268_before\app-debug.apk"),
    "after": Path(r"D:\Oblivion_work\evidence_build\268\app-debug.apk"),
}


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
    return sh("logcat", "-d", "-v", "time", timeout=90)


def wait_log(needle: str, timeout_s: int, tag: str = "Renderer:V") -> bool:
    # Tag-filtered dump keeps the poll small; full logcat is flooded by
    # NavMeshManager travel lines right after game data loads.
    end = time.time() + timeout_s
    while time.time() < end:
        if needle in sh("logcat", "-d", "-s", tag, timeout=30):
            return True
        time.sleep(1)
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
            text = "\n".join(line for line in text.splitlines() if "mWakefulness=" in line)
        parts.append(f"[{name}]\n{text.strip()}")
    return "\n".join(parts) + "\n"


def tap(x: int, y: int, settle: float = 1.0) -> None:
    sh("shell", "input", "tap", str(x), str(y))
    time.sleep(settle)


def run_once(apk_name: str, run: int, raw_root: Path) -> None:
    run_dir = raw_root / f"{apk_name}_{'audio' if AUDIO_ENABLED else 'noaudio'}_r{run}"
    run_dir.mkdir(parents=True, exist_ok=True)
    sh("shell", "wm", "size", "reset")
    sh("shell", "wm", "density", "reset")
    time.sleep(1)
    sh("shell", "am", "force-stop", "com.example.oblivion")
    sh("shell", "input", "keyevent", "KEYCODE_WAKEUP")
    sh("shell", "wm", "dismiss-keyguard")
    sh("logcat", "-c")
    sh("shell", "am", "start", "-n", "com.example.oblivion/.MainActivity")
    if not wait_log("Found 15 races", 180):
        (run_dir / "ERROR.txt").write_text("title gate timeout\n", encoding="utf-8")
        raise RuntimeError(f"{apk_name} r{run}: title gate timeout")
    time.sleep(2)
    tap(740, 955, 0.8)
    if not wait_log("Game started! Opening character creation", 30):
        (run_dir / "ERROR.txt").write_text("chargen gate timeout\n", encoding="utf-8")
        raise RuntimeError(f"{apk_name} r{run}: chargen gate timeout")
    time.sleep(2)
    tap(437, 180)
    sh("shell", "input", "text", "Tester")
    time.sleep(1)
    sh("shell", "input", "keyevent", "4")
    time.sleep(1)
    tap(635, 995, 2.0)
    tap(960, 626, 3.0)
    # startGame() shows the tutorial message box ("You awaken ..."); dismiss OK.
    tap(960, 727, 2.0)
    # debug panel -> Debug Console
    tap(42, 42, 1.0)
    tap(210, 169, 2.0)
    sh("shell", "input", "text", "readbook%s0x0008209A")
    sh("shell", "input", "keyevent", "66")
    if not wait_log("paginate:", 20, "UIComponent:V"):
        (run_dir / "ERROR.txt").write_text("book gate timeout\n", encoding="utf-8")
        raise RuntimeError(f"{apk_name} r{run}: book gate timeout")
    time.sleep(1)
    sh("shell", "input", "keyevent", "111")
    time.sleep(1)
    tap(1881, 37, 2.0)
    png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
    (run_dir / "book_open.png").write_bytes(png)
    tap(1000, 1045, 2.0)
    png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
    (run_dir / "book_next.png").write_bytes(png)
    (run_dir / "logcat.txt").write_text(logcat(), encoding="utf-8")
    pm_path, pre_sha = device_apk_sha()
    pkg_info = sh("shell", "dumpsys", "package", "com.example.oblivion")
    version = "\n".join(
        line.strip()
        for line in pkg_info.splitlines()
        if "versionName" in line or "versionCode" in line or "lastUpdateTime" in line
    )
    meta = [
        env_capture().strip(),
        f"[apk_on_device]\npm_path {pm_path}\nsha256 {pre_sha}",
        f"[package]\n{version}",
        "[input]\nrequested 1920x1200\ntap next 1000 1045\n",
    ]
    (run_dir / "env.txt").write_text("\n".join(meta) + "\n", encoding="utf-8")
    sh("shell", "am", "force-stop", "com.example.oblivion")
    print(f"{apk_name} r{run}: captured", flush=True)


AUDIO_ENABLED = False


def main() -> int:
    global AUDIO_ENABLED
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default=str(RAW_ROOT))
    parser.add_argument("--runs", type=int, default=3)
    parser.add_argument("--apks", default="before,after")
    parser.add_argument("--audio", action="store_true", help="label runs as audio-enabled")
    parser.add_argument("--skip-install", action="store_true")
    args = parser.parse_args()
    AUDIO_ENABLED = args.audio
    raw_root = Path(args.raw_root)
    raw_root.mkdir(parents=True, exist_ok=True)
    sh("shell", "svc", "power", "stayon", "true")
    try:
        for apk_name in [a.strip() for a in args.apks.split(",") if a.strip()]:
            if not args.skip_install:
                r = adb("install", "-r", "-t", str(APKS[apk_name]), timeout=240)
                if r.returncode != 0:
                    raise RuntimeError(f"install {apk_name} failed: {r.stderr}")
            pkg_info = sh("shell", "dumpsys", "package", "com.example.oblivion")
            version = "\n".join(
                line.strip()
                for line in pkg_info.splitlines()
                if "versionName" in line or "versionCode" in line or "lastUpdateTime" in line
            )
            for run in range(1, args.runs + 1):
                run_once(apk_name, run, raw_root)
            pm_path, post_sha = device_apk_sha()
            (raw_root / f"{apk_name}_device.txt").write_text(
                f"pm path: {pm_path}\nsha256: {post_sha}\n{version}\ncaptured_at: {now_utc()}\n",
                encoding="utf-8",
            )
    finally:
        sh("shell", "svc", "power", "stayon", "false")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
