#!/usr/bin/env python3
"""Positive/negative controls for scripts/worktree_prepare.py (temp git repos)."""
from __future__ import annotations

import json
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "scripts" / "worktree_prepare.py"


def git(cwd: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        ["git", "-c", "safe.directory=*", "-c", "user.name=Test", "-c", "user.email=test@example.com", *args],
        cwd=str(cwd),
        capture_output=True,
        text=True,
        check=False,
    )


def check(label: str, ok: bool, detail: str, fails: int) -> int:
    print(("PASS" if ok else "FAIL"), label, detail)
    return fails + (0 if ok else 1)


def run_cli(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def main() -> int:
    fails = 0
    with tempfile.TemporaryDirectory(prefix="wt_prepare_test_") as td:
        base = Path(td)
        main = base / "main"
        main.mkdir()
        git(main, "init")
        (main / ".gitignore").write_text("local.properties\napp/src/main/assets/ignored.bin\n", encoding="utf-8")
        assets = main / "app" / "src" / "main" / "assets"
        assets.mkdir(parents=True)
        (assets / "tracked.txt").write_text("tracked\n", encoding="utf-8")
        (assets / "ignored.bin").write_text("ignored-asset\n", encoding="utf-8")
        (main / "local.properties").write_text("sdk.dir=/sdk\n", encoding="utf-8")
        git(main, "add", ".gitignore", "app/src/main/assets/tracked.txt")
        git(main, "commit", "-m", "init")

        root = base / "worktrees"
        r = run_cli("wt-a", "--main", str(main), "--root", str(root), "--base", "HEAD", "--json")
        ok = r.returncode == 0
        info = json.loads(r.stdout) if ok else {}
        wt = Path(info.get("path", ""))
        ok = (
            ok
            and info.get("created") is True
            and info.get("branch") == "wt-a"
            and info.get("assets_copied") == 1
            and (wt / "local.properties").read_text(encoding="utf-8") == "sdk.dir=/sdk\n"
            and (wt / "app/src/main/assets/ignored.bin").read_text(encoding="utf-8") == "ignored-asset\n"
            and (wt / "app/src/main/assets/tracked.txt").exists()
        )
        fails = check("create_worktree_and_copy_inputs", ok, f"rc={r.returncode} info={info}", fails)

        r = run_cli("wt-a", "--main", str(main), "--root", str(root), "--no-assets", "--json")
        info2 = json.loads(r.stdout) if r.returncode == 0 else {}
        ok = r.returncode == 0 and info2.get("created") is False and info2.get("assets_copied") == 0
        fails = check("reuse_existing_worktree", ok, f"rc={r.returncode} info={info2}", fails)

        occupied = root / "occupied"
        occupied.mkdir(parents=True)
        (occupied / "keep.txt").write_text("x", encoding="utf-8")
        r = run_cli("occupied", "--main", str(main), "--root", str(root))
        ok = r.returncode == 2 and "空ではありません" in r.stderr
        fails = check("negative_nonempty_target", ok, f"rc={r.returncode} err={r.stderr.strip()!r}", fails)

        r = run_cli("--help")
        ok = r.returncode == 0 and "--no-assets" in r.stdout
        fails = check("help", ok, f"rc={r.returncode}", fails)

    print("WORKTREE PREPARE CONTROLS:", "ALL PASS" if fails == 0 else f"{fails} FAIL")
    return 1 if fails else 0


if __name__ == "__main__":
    raise SystemExit(main())
