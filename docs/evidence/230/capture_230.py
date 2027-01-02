#!/usr/bin/env python3
"""Capture #230 position-based held-marker evidence (before/after x 3 levels x n=3).

One fresh app launch per run at the target wm size. The app is never committed:
the run stays on the chargen panel and holds a tab button, the Done button and a
toggle row with fixed-hold DOWN/MOVE/UP gestures, capturing screenshots at each
pointer position. Raw captures go to
/mnt/d/Oblivion_work/evidence_raw/230/<apk>_<WxH>_r<N>/.
"""
from __future__ import annotations

import argparse
import subprocess
import time
from datetime import datetime, timezone
from pathlib import Path

ADB = "/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe"
SERIAL = "emulator-5554"
RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/230")
APKS = {
    "before": Path(r"D:\Oblivion_work\evidence_build\229_230_before\app-debug.apk"),
    "after": Path(r"D:\Oblivion_work\evidence_build\229_230_after\app-debug.apk"),
}
# (label, W, H, title New tap x/y)
LEVELS = (
    ("1280x960", 1280, 960, 490, 758),
    ("1920x1200", 1920, 1200, 740, 955),
    ("960x480", 960, 480, 350, 380),
)
HOLD_S = 0.4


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


def renderer_log() -> str:
    return sh("logcat", "-d", "-s", "Renderer:V", timeout=30)


def wait_log(needle: str, timeout_s: int) -> bool:
    end = time.time() + timeout_s
    while time.time() < end:
        if needle in renderer_log():
            return True
        time.sleep(0.5)
    return False


def wait_title_gate(timeout_s: int) -> bool:
    end = time.time() + timeout_s
    built_at = None
    while time.time() < end:
        txt = renderer_log()
        if "Found 15 races" in txt:
            return True
        if "LoadingScreen auto-hidden (scenario built)" in txt:
            if built_at is None:
                built_at = time.time()
            elif time.time() - built_at > 8:
                return False
        time.sleep(0.5)
    return False


def device_apk_sha() -> tuple[str, str]:
    pm_path = sh("shell", "pm", "path", "com.example.oblivion").strip()
    if pm_path.startswith("package:"):
        path = pm_path[len("package:") :]
        sha = sh("shell", "sha256sum", path, timeout=120).strip()
    else:
        path, sha = pm_path, ""
    return pm_path, sha


def device_info() -> str:
    pm_path, sha = device_apk_sha()
    pkg_info = sh("shell", "dumpsys", "package", "com.example.oblivion")
    version = "\n".join(
        line.strip()
        for line in pkg_info.splitlines()
        if "versionName" in line or "versionCode" in line or "lastUpdateTime" in line
    )
    return f"captured_at {now_utc()}\npm_path {pm_path}\nsha256 {sha}\n{version}\n"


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


def dev_xy(W: int, H: int, cx: float, cy: float) -> tuple[int, int]:
    """Canvas (1280x960) -> physical device px (origin top-left)."""
    s = min(W / 1280.0, H / 960.0)
    oy = (H - 960.0 * s) * 0.5
    return round(cx * s), round(oy + cy * s)


def tap(x: int, y: int, settle: float = 0.8) -> None:
    sh("shell", "input", "tap", str(x), str(y))
    time.sleep(settle)


def save_failure(apk_name: str, label: str, run: int, reason: str) -> None:
    fail_dir = RAW_ROOT / "invalid"
    fail_dir.mkdir(parents=True, exist_ok=True)
    n = 1
    while (fail_dir / f"{apk_name}_{label}_r{run}_attempt{n}").exists():
        n += 1
    dest = fail_dir / f"{apk_name}_{label}_r{run}_attempt{n}"
    dest.mkdir(parents=True)
    (dest / "reason.txt").write_text(reason + "\n", encoding="utf-8")
    (dest / "renderer_logcat.txt").write_text(renderer_log(), encoding="utf-8")
    (dest / "env.txt").write_text(env_capture(), encoding="utf-8")
    png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
    (dest / "screen.png").write_bytes(png)


def run_once(apk_name: str, label: str, W: int, H: int, nx: int, ny: int, run: int, raw_root: Path) -> None:
    run_dir = raw_root / f"{apk_name}_{label}_r{run}"
    run_dir.mkdir(parents=True, exist_ok=True)
    stages_path = run_dir / "renderer_stages.txt"
    events_path = run_dir / "events.txt"

    def stage(name: str) -> None:
        with stages_path.open("a", encoding="utf-8") as fh:
            fh.write(f"== {name} ==\n{renderer_log()}\n")
        with events_path.open("a", encoding="utf-8") as fh:
            fh.write(f"{now_utc()} stage {name}\n")

    def shot(name: str) -> None:
        png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
        (run_dir / name).write_bytes(png)
        with events_path.open("a", encoding="utf-8") as fh:
            fh.write(f"{now_utc()} shot {name}\n")

    def move(action: str, x: int, y: int, settle: float = 0.0) -> None:
        sh("shell", "input", "motionevent", action, str(x), str(y))
        with events_path.open("a", encoding="utf-8") as fh:
            fh.write(f"{now_utc()} input {action} {x} {y}\n")
        if settle:
            time.sleep(settle)

    sh("shell", "wm", "size", f"{W}x{H}")
    sh("shell", "wm", "density", "240")
    time.sleep(1)
    sh("shell", "am", "force-stop", "com.example.oblivion")
    sh("shell", "input", "keyevent", "KEYCODE_WAKEUP")
    sh("shell", "wm", "dismiss-keyguard")
    sh("logcat", "-c")
    sh("shell", "am", "start", "-n", "com.example.oblivion/.MainActivity")
    if not wait_title_gate(180):
        save_failure(apk_name, label, run, "title gate timeout")
        raise RuntimeError(f"{apk_name} {label} r{run}: title gate timeout")
    time.sleep(1)
    tap(nx, ny, settle=1.0)
    if not wait_log("Game started! Opening character creation", 30):
        save_failure(apk_name, label, run, "chargen gate timeout")
        raise RuntimeError(f"{apk_name} {label} r{run}: chargen gate timeout")
    time.sleep(2)
    stage("chargen_main")

    tab_race = dev_xy(W, H, 350.0, 241.5)     # Main row0 "Race" tab button
    done_btn = dev_xy(W, H, 511.5, 808.0)     # Done button center
    race_right = dev_xy(W, H, 450.0, 334.5)   # Race page row1 Race toggle, right half
    outside = dev_xy(W, H, 800.0, 400.0)      # world area right of the panel

    shot("01_main_base.png")
    stage("main_base")

    # A: tab button held: inside -> outside -> inside -> outside -> UP outside.
    move("DOWN", *tab_race, settle=HOLD_S)
    shot("02_tab_down_hold.png")
    stage("tab_down_hold")
    move("MOVE", *outside, settle=HOLD_S)
    shot("03_tab_move_out.png")
    stage("tab_move_out")
    move("MOVE", *tab_race, settle=HOLD_S)
    shot("04_tab_move_back.png")
    stage("tab_move_back")
    move("MOVE", *outside, settle=0.25)
    move("UP", *outside, settle=HOLD_S)
    shot("05_tab_up_out.png")
    stage("tab_up_out")

    # B: Done button held: inside -> outside -> inside -> outside -> UP outside.
    move("DOWN", *done_btn, settle=HOLD_S)
    shot("06_done_down_hold.png")
    stage("done_down_hold")
    move("MOVE", *outside, settle=HOLD_S)
    shot("07_done_move_out.png")
    stage("done_move_out")
    move("MOVE", *done_btn, settle=HOLD_S)
    shot("08_done_move_back.png")
    stage("done_move_back")
    move("MOVE", *outside, settle=0.25)
    move("UP", *outside, settle=HOLD_S)
    shot("09_done_up_out.png")
    stage("done_up_out")

    # Navigate to the Race page via a normal tap on the Race tab (UP inside).
    move("DOWN", *tab_race, settle=0.15)
    move("UP", *tab_race, settle=0.8)
    shot("10_race_base.png")
    stage("race_base")

    # C: Race toggle held: inside -> outside -> inside -> outside -> UP outside.
    move("DOWN", *race_right, settle=HOLD_S)
    shot("11_toggle_down_hold.png")
    stage("toggle_down_hold")
    move("MOVE", *outside, settle=HOLD_S)
    shot("12_toggle_move_out.png")
    stage("toggle_move_out")
    move("MOVE", *race_right, settle=HOLD_S)
    shot("13_toggle_move_back.png")
    stage("toggle_move_back")
    move("MOVE", *outside, settle=0.25)
    move("UP", *outside, settle=HOLD_S)
    shot("14_toggle_up_out.png")
    stage("toggle_up_out")

    (run_dir / "logcat.txt").write_text(logcat(), encoding="utf-8")
    env = [
        env_capture().strip(),
        f"[screen]\nwm size {W}x{H} / density 240 (fresh launch)",
        "[apk_on_device]\n" + device_info().strip(),
        "[input]\n"
        f"canvas 1280x960, s={min(W / 1280.0, H / 960.0):.3f}, oy={(H - 960.0 * min(W / 1280.0, H / 960.0)) * 0.5:.3f}\n"
        f"new {nx} {ny}\ntab_race {tab_race}\ndone_btn {done_btn}\n"
        f"race_toggle_right {race_right}\noutside {outside}\nhold_s {HOLD_S}\n",
    ]
    (run_dir / "env.txt").write_text("\n".join(env) + "\n", encoding="utf-8")
    sh("shell", "am", "force-stop", "com.example.oblivion")
    print(f"{apk_name} {label} r{run}: captured", flush=True)


def main() -> int:
    parser = argparse.ArgumentParser()
    parser.add_argument("--raw-root", default=str(RAW_ROOT))
    parser.add_argument("--runs", type=int, default=3)
    parser.add_argument("--apks", default="before,after")
    parser.add_argument("--levels", default="1280x960,1920x1200,960x480")
    parser.add_argument("--skip-install", action="store_true")
    args = parser.parse_args()
    raw_root = Path(args.raw_root)
    raw_root.mkdir(parents=True, exist_ok=True)
    want_apks = [a.strip() for a in args.apks.split(",") if a.strip()]
    want_levels = {x.strip() for x in args.levels.split(",") if x.strip()}
    sh("shell", "svc", "power", "stayon", "true")
    try:
        for apk_name in want_apks:
            apk_path = APKS[apk_name]
            if not args.skip_install:
                r = adb("install", "-r", "-t", str(apk_path), timeout=240)
                if r.returncode != 0:
                    raise RuntimeError(f"install {apk_name} failed: {r.stderr}")
            (raw_root / f"{apk_name}_device_pre.txt").write_text(device_info(), encoding="utf-8")
            for label, W, H, nx, ny in LEVELS:
                if label not in want_levels:
                    continue
                for run in range(1, args.runs + 1):
                    run_once(apk_name, label, W, H, nx, ny, run, raw_root)
            (raw_root / f"{apk_name}_device_post.txt").write_text(device_info(), encoding="utf-8")
    finally:
        sh("shell", "svc", "power", "stayon", "false")
        sh("shell", "wm", "size", "reset")
        sh("shell", "wm", "density", "reset")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
