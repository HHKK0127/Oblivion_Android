#!/usr/bin/env python3
"""Capture #262 inventory name-wrap evidence (before/after x 3 levels x n runs).

Fresh app launch per run at the target wm size.  Both APKs include the
inventory-panel screen-size fix; before/after differ only by the wrap commit.
Raw captures go to /mnt/d/Oblivion_work/evidence_raw/262/<apk>_<WxH>_r<N>/.
"""
from __future__ import annotations

import argparse
import subprocess
import time
from datetime import datetime, timezone
from pathlib import Path

ADB = "/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe"
SERIAL = "emulator-5554"
RAW_ROOT = Path("/mnt/d/Oblivion_work/evidence_raw/262")
APKS = {
    "before": Path(r"D:\Oblivion_work\evidence_build\262\v2_before\app-debug.apk"),
    "after": Path(r"D:\Oblivion_work\evidence_build\262\v2_after\app-debug.apk"),
}
# (label, W, H, title New tap x/y)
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
    return sh("logcat", "-d", "-v", "time", timeout=90)


def renderer_log() -> str:
    return sh(
        "logcat", "-d", "-s", "Renderer:V", "NpcManager:V", "GameConsole:V", timeout=30
    )


def wait_renderer(needle: str, timeout_s: int) -> bool:
    end = time.time() + timeout_s
    while time.time() < end:
        if needle in renderer_log():
            return True
        time.sleep(0.5)
    return False


def wait_title_gate(timeout_s: int) -> bool:
    """Wait for Found 15 races; fail fast if scenario built without it.

    logd occasionally drops the gate line right after the leveled NPC spawn
    burst. LoadingScreen auto-hidden (scenario built) is emitted after the
    same load, so once it is present the gate line can never arrive.
    """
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


def wait_log(needle: str, timeout_s: int) -> bool:
    end = time.time() + timeout_s
    while time.time() < end:
        if needle in renderer_log():
            return True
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


def tap(x: int, y: int, settle: float = 0.8) -> None:
    sh("shell", "input", "tap", str(x), str(y))
    time.sleep(settle)


def level_points(W: int, H: int, nx: int, ny: int):
    s = min(W / 1280.0, H / 960.0)
    oy = (H - 960.0 * s) * 0.5
    name = (round(350.0 * s), round(oy + 145.0 * s))
    done = (round(511.5 * s), round(oy + 808.0 * s))
    yes = (W // 2, H // 2 + 26)
    ok = (W // 2, (H - 316) // 2 + 285)
    return (nx, ny), name, done, yes, ok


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
    (dest / "logcat_tail.txt").write_text(
        sh("logcat", "-d", "-v", "time", timeout=60)[-200000:], encoding="utf-8"
    )
    (dest / "env.txt").write_text(env_capture(), encoding="utf-8")
    try:
        png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
        (dest / "screen.png").write_bytes(png)
    except Exception:
        pass


def run_once(apk_name: str, label: str, W: int, H: int, nx: int, ny: int, run: int, raw_root: Path) -> None:
    run_dir = raw_root / f"{apk_name}_{label}_r{run}"
    run_dir.mkdir(parents=True, exist_ok=True)
    new_tap, name_tap, done_tap, yes_tap, ok_tap = level_points(W, H, nx, ny)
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
    tap(*new_tap, settle=1.0)
    if not wait_log("Game started! Opening character creation", 30):
        save_failure(apk_name, label, run, "chargen gate timeout")
        raise RuntimeError(f"{apk_name} {label} r{run}: chargen gate timeout")
    time.sleep(2)
    tap(*name_tap)
    sh("shell", "input", "text", "Tester")
    time.sleep(1)
    sh("shell", "input", "keyevent", "4")
    time.sleep(1)
    tap(*done_tap, settle=2.5)
    tap(*yes_tap, settle=1.0)
    if not wait_log("chargen commit applied", 4):
        tap(*yes_tap, settle=1.0)
        if not wait_log("chargen commit applied", 5):
            save_failure(apk_name, label, run, "chargen commit gate timeout")
            raise RuntimeError(f"{apk_name} {label} r{run}: chargen commit gate timeout")
    time.sleep(1.5)
    tap(*ok_tap, settle=1.5)
    # debug panel -> Debug Console -> vc off + openmenu inventory
    tap(42, 42, settle=1.0)
    tap(210, 169, settle=0.5)
    if not wait_log("Console opened", 8):
        save_failure(apk_name, label, run, "console open gate timeout")
        raise RuntimeError(f"{apk_name} {label} r{run}: console open gate timeout")
    sh("shell", "input", "text", "openmenu%sinventory")
    sh("shell", "input", "keyevent", "66")
    if not wait_log("Inventory UI opened", 10):
        save_failure(apk_name, label, run, "inventory open gate timeout")
        raise RuntimeError(f"{apk_name} {label} r{run}: inventory open gate timeout")
    time.sleep(1.0)
    sh("shell", "input", "keyevent", "111")
    time.sleep(1.0)
    tap(42, 42, settle=2.0)
    time.sleep(1.0)
    png = adb("exec-out", "screencap", "-p", timeout=60, binary=True).stdout
    (run_dir / "screen.png").write_bytes(png)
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
        f"[screen]\nwm size {W}x{H} / density 240 (fresh launch)",
        f"[apk_on_device]\npm_path {pm_path}\nsha256 {pre_sha}",
        f"[package]\n{version}",
        f"[input]\nrequested {W}x{H}\nnew {new_tap}\nname {name_tap}\ndone {done_tap}\nyes {yes_tap}\nok {ok_tap}\n",
    ]
    (run_dir / "env.txt").write_text("\n".join(meta) + "\n", encoding="utf-8")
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
            for label, W, H, nx, ny in LEVELS:
                if label not in want_levels:
                    continue
                for run in range(1, args.runs + 1):
                    run_once(apk_name, label, W, H, nx, ny, run, raw_root)
            pm_path, post_sha = device_apk_sha()
            pkg_info = sh("shell", "dumpsys", "package", "com.example.oblivion")
            version = "\n".join(
                line.strip()
                for line in pkg_info.splitlines()
                if "versionName" in line or "versionCode" in line or "lastUpdateTime" in line
            )
            (raw_root / f"{apk_name}_device.txt").write_text(
                f"pm path: {pm_path}\nsha256: {post_sha}\n{version}\ncaptured_at: {now_utc()}\n",
                encoding="utf-8",
            )
    finally:
        sh("shell", "svc", "power", "stayon", "false")
        sh("shell", "wm", "size", "reset")
        sh("shell", "wm", "density", "reset")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
