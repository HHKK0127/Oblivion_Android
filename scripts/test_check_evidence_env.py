#!/usr/bin/env python3
"""Positive/negative controls for scripts/check_evidence_env.py."""
from __future__ import annotations

import hashlib
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "scripts" / "check_evidence_env.py"


def git(cwd: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        ["git", "-c", "user.name=Test", "-c", "user.email=test@example.com", "-C", str(cwd), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def check(label: str, ok: bool, detail: str, fails: int) -> int:
    print(("PASS" if ok else "FAIL"), label, detail)
    return fails + (0 if ok else 1)


def run_cli(root: Path) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(root)],
        capture_output=True,
        text=True,
        check=False,
    )


def readme_text(
    avd_sha: str, overrides: dict[str, str] | None = None, avd_version: str = "1"
) -> str:
    values = {
        "主張": "s=1.0/1.25 の枠 uMax が before/after で変わる",
        "変更": "abc1234",
        "APK(before)": "0123456789abcdef0123456789abcdef / sha / built 2027-01-01T00:00:00Z / x86_64 / 1.0 / 1",
        "APK(after)": "n/a (single series)",
        "APK 実機(撮影前)": "pm path=/x / sha256=1 / install ts 2027-01-01T00:01:00Z",
        "APK 実機(撮影後)": "pm path=/x / sha256=1",
        "AVD": f"emulator-5554 / 1920x1200 / 240 / avd_config_sha256 {avd_sha}",
        "avd_config_version": avd_version,
        "launch_args": "-no-window -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save / avd_launch_mismatch: no",
        "screen": "wm size=1280x960 / density=240 / rotation=0 / insets=insets.txt / native=1920x1200",
        "起動条件": "cold boot / sys.boot_completed=1 / readiness gate=Found 15 races",
        "hud(native)": "off",
        "hud_overlay": "btn_debug_toggle x[15,69) y[15,69); ROI と重ならない",
        "stage": "title",
        "scale_level": "1.0",
        "省略軸": "なし",
        "入力": "tap 717 943 -> title New",
        "測定量": "uMax / 閾値 1 texel",
        "計測スクリプト": "measure.py + sha256",
        "raw": "RAW_MANIFEST.tsv",
        "陰性対照": "A/A 0 px (対象 ROI)",
        "除外条件": "なし",
        "run": "n=3 / 除外=なし",
        "結果": "median 12 min 11 max 13",
        "エミュレータで判定不能": "なし",
    }
    if overrides:
        values.update(overrides)
    lines = []
    for key, value in values.items():
        if key == "除外条件":
            lines.append(f"除外条件（撮影前定義）: {value}")
        elif key == "陰性対照":
            lines.append(f"陰性対照 / A-A: {value}")
        else:
            lines.append(f"{key}: {value}")
    return "\n".join(lines) + "\n"


def write_evidence(
    root: Path,
    name: str,
    avd_sha: str,
    overrides: dict[str, str] | None = None,
    pngs: list[str] | None = None,
    with_raw: bool = True,
    avd_version: str = "1",
) -> Path:
    d = root / "docs" / "evidence" / name
    d.mkdir(parents=True, exist_ok=True)
    (d / "README.md").write_text(
        readme_text(avd_sha, overrides, avd_version), encoding="utf-8"
    )
    if pngs is None:
        pngs = ["before_q256_1280x960.png", "after_q256_1920x1200.png"]
    for png in pngs:
        (d / png).write_bytes(b"fake-png")
    if with_raw:
        (d / "RAW_MANIFEST.tsv").write_text(
            "size_bytes\tpath\tsha256\ttask\trun\tcaptured_at\t再取得手順\n"
            "8\tdummy.png\tdeadbeef\tx\trun1\t2027-01-01T00:00:00Z\trecapture\n",
            encoding="utf-8",
        )
    (d / "MANIFEST.tsv").write_text(
        "size_bytes\tpath\tsha256\tstatus\treason\n"
        "8\tdocs/evidence/x/README.md\tdeadbeef\tverified\tnew\n",
        encoding="utf-8",
    )
    return d


def main() -> int:
    fails = 0
    with tempfile.TemporaryDirectory(prefix="ev_env_test_") as td:
        root = Path(td)
        git(root, "init", "-q")
        env_dir = root / "docs" / "evidence" / "_env"
        env_dir.mkdir(parents=True)
        avd_old = env_dir / "avd_config_v0.ini"
        avd_old.write_text(
            "abi.type=x86_64\nlaunch_args=-gpu swiftshader_indirect\n", encoding="utf-8"
        )
        old_sha = hashlib.sha256(avd_old.read_bytes()).hexdigest()
        avd = env_dir / "avd_config.ini"
        avd.write_text(
            "config_version=1\nabi.type=x86_64\n"
            "launch_args=-gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save\n",
            encoding="utf-8",
        )
        avd_sha = hashlib.sha256(avd.read_bytes()).hexdigest()
        (env_dir / "avd_config_history.tsv").write_text(
            "version\tsha256\tpath\tdate\treason\n"
            f"0\t{old_sha}\tdocs/evidence/_env/avd_config_v0.ini\t2027-01-01\tinitial\n"
            f"1\t{avd_sha}\tdocs/evidence/_env/avd_config.ini\t2027-01-02\tadd snapshot args\n",
            encoding="utf-8",
        )
        rules = env_dir / "EMULATOR_RULES.md"
        rules.write_text(
            "- version: 1.0\n- 適用開始日: 2027-01-01\n- adoption_commit: PENDING\n",
            encoding="utf-8",
        )
        (env_dir / "legacy.tsv").write_text(
            "path\treason\tdeclared_at\ndocs/evidence/legacy/\told\t2027-01-01\n",
            encoding="utf-8",
        )
        legacy_dir = root / "docs" / "evidence" / "legacy"
        legacy_dir.mkdir(parents=True)
        (legacy_dir / "old.txt").write_text("old\n", encoding="utf-8")
        git(root, "add", "-A")
        git(root, "commit", "-q", "-m", "adoption")
        adoption = git(root, "rev-parse", "HEAD").stdout.strip()
        rules.write_text(
            f"- version: 1.0\n- 適用開始日: 2027-01-01\n- adoption_commit: {adoption}\n",
            encoding="utf-8",
        )
        git(root, "add", "-A")
        git(root, "commit", "-q", "-m", "pin adoption")

        evidence = write_evidence(root, "newcase", avd_sha)
        git(root, "add", "-A")
        git(root, "commit", "-q", "-m", "add evidence")

        r = run_cli(root)
        ok = r.returncode == 0 and "OK:" in r.stdout
        fails = check("positive_compliant", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        # Non-capture corpus under docs/evidence/ is exempt from the header check.
        esm_dir = root / "docs" / "evidence" / "esm_diff"
        esm_dir.mkdir(parents=True, exist_ok=True)
        (esm_dir / "ACBS_CROSSTAB.md").write_text("corpus\n", encoding="utf-8")
        r = run_cli(root)
        ok = r.returncode == 0 and "OK:" in r.stdout and "esm_diff" not in r.stdout
        fails = check(
            "positive_non_capture_exempt", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails
        )
        (esm_dir / "ACBS_CROSSTAB.md").unlink()

        readme = evidence / "README.md"
        original = readme.read_text(encoding="utf-8")

        readme.write_text(
            original.replace("avd_config_version: 1", "avd_config_version: 0").replace(
                avd_sha, old_sha
            ),
            encoding="utf-8",
        )
        r = run_cli(root)
        ok = r.returncode == 0 and "OK:" in r.stdout
        fails = check(
            "positive_archived_avd_version", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails
        )

        readme.write_text(
            "\n".join(
                line
                for line in original.splitlines()
                if not line.startswith("hud(native):") and not line.startswith("hud_overlay:")
            )
            + "\n",
            encoding="utf-8",
        )
        r = run_cli(root)
        ok = (
            r.returncode == 2
            and "hud(native)" in r.stdout
            and "hud_overlay" in r.stdout
            and "ヘッダ項目不足" in r.stdout
        )
        fails = check("negative_hud_missing", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        readme.write_text(
            original.replace("avd_config_version: 1", "avd_config_version: 99"), encoding="utf-8"
        )
        r = run_cli(root)
        ok = r.returncode == 2 and "avd_config_version 99 は履歴にありません" in r.stdout
        fails = check(
            "negative_avd_version_unknown", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails
        )

        readme.write_text(
            original.replace("avd_config_version: 1", "avd_config_version: 0"), encoding="utf-8"
        )
        r = run_cli(root)
        ok = r.returncode == 2 and "avd_config_sha256 不一致" in r.stdout
        fails = check(
            "negative_avd_version_sha_mismatch", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails
        )

        old_bytes = avd_old.read_bytes()
        avd_old.write_bytes(old_bytes + b"\n")
        readme.write_text(original, encoding="utf-8")
        r = run_cli(root)
        ok = r.returncode == 2 and "sha256 不一致" in r.stdout and "avd_config_history" in r.stdout
        fails = check(
            "negative_history_sha_mismatch", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails
        )
        avd_old.write_bytes(old_bytes)

        readme.write_text(original.replace("APK(before): 0123456789abcdef0123456789abcdef", "APK(before): missing"), encoding="utf-8")
        r = run_cli(root)
        ok = r.returncode == 2 and "md5" in r.stdout
        fails = check("negative_md5_missing", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        readme.write_text(original.replace(avd_sha, "0" * 64), encoding="utf-8")
        r = run_cli(root)
        ok = r.returncode == 2 and "avd_config_sha256 不一致" in r.stdout
        fails = check("negative_avd_sha_mismatch", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        readme.write_text(original.replace("測定量: uMax / 閾値 1 texel", "測定量:"), encoding="utf-8")
        r = run_cli(root)
        ok = r.returncode == 0 and "測定量 行が空" in r.stdout
        fails = check("negative_empty_measure_warn", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        readme.write_text(original, encoding="utf-8")
        for p in evidence.glob("*.png"):
            p.unlink()
        (evidence / "before_q256_1920x1200.png").write_bytes(b"fake")
        (evidence / "after_q256_1920x1200.png").write_bytes(b"fake")
        r = run_cli(root)
        ok = r.returncode == 0 and "1280x960 (s=1.0) の PNG がありません" in r.stdout
        fails = check("negative_s10_missing_warn", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        for p in evidence.glob("*.png"):
            p.unlink()
        (evidence / "before_q256_1280x960.png").write_bytes(b"fake")
        r = run_cli(root)
        ok = r.returncode == 0 and "s=1.0 以外の水準" in r.stdout
        fails = check("negative_s10_only_warn", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        (evidence / "RAW_MANIFEST.tsv").unlink()
        r = run_cli(root)
        ok = r.returncode == 2 and "RAW_MANIFEST.tsv がありません" in r.stdout
        fails = check("negative_raw_manifest_missing", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        # legacy: old file modified -> skipped; new file in legacy dir -> checked.
        (legacy_dir / "old.txt").write_text("old edited\n", encoding="utf-8")
        (evidence / "RAW_MANIFEST.tsv").write_text("size_bytes\tpath\tsha256\ttask\trun\tcaptured_at\t再取得手順\n", encoding="utf-8")
        git(root, "add", "-A")
        git(root, "commit", "-q", "-m", "make current evidence valid")
        r = run_cli(root)
        ok = r.returncode == 0 and "legacy" not in r.stdout and "OK:" in r.stdout
        fails = check("legacy_old_file_skipped", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        (legacy_dir / "new.txt").write_text("new\n", encoding="utf-8")
        r = run_cli(root)
        ok = r.returncode == 2 and "docs/evidence/legacy" in r.stdout
        fails = check("legacy_new_file_checked", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails)

        # Missing adoption commit -> SKIP must be a visible WARN, not silent.
        rules.write_text(
            "- version: 1.0\n- 適用開始日: 2027-01-01\n"
            "- adoption_commit: 0000000000000000000000000000000000000000\n",
            encoding="utf-8",
        )
        r = run_cli(root)
        ok = r.returncode == 0 and "WARN" in r.stdout and "SKIP" in r.stdout
        fails = check(
            "negative_adoption_missing_skip_warn", ok, f"rc={r.returncode} out={r.stdout.strip()}", fails
        )

    print("EVIDENCE ENV CONTROLS:", "ALL PASS" if fails == 0 else f"{fails} FAIL")
    return 1 if fails else 0


if __name__ == "__main__":
    raise SystemExit(main())
