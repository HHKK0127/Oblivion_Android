#!/usr/bin/env python3
"""Check emulator evidence against docs/evidence/_env/EMULATOR_RULES.md.

Targets are evidence files added/modified since the fixed adoption commit:
  git diff --name-status --diff-filter=AM <adoption_commit> -- docs/evidence/
plus untracked files under docs/evidence/.  Legacy entries in
docs/evidence/_env/legacy.tsv are skipped only for files that existed at the
adoption commit; new files under a legacy directory are still checked.
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
RULES_REL = "docs/evidence/_env/EMULATOR_RULES.md"
AVD_REL = "docs/evidence/_env/avd_config.ini"
LEGACY_REL = "docs/evidence/_env/legacy.tsv"
REQUIRED_HEADER = (
    "主張",
    "変更",
    "APK(before)",
    "APK(after)",
    "APK 実機(撮影前)",
    "APK 実機(撮影後)",
    "AVD",
    "launch_args",
    "screen",
    "起動条件",
    "stage",
    "scale_level",
    "省略軸",
    "入力",
    "測定量",
    "計測スクリプト",
    "raw",
    "陰性対照",
    "除外条件",
    "run",
    "結果",
    "エミュレータで判定不能",
)
PNG_RE = re.compile(r"_q(\d+)_(\d+)x(\d+)\.png$")
MD5_RE = re.compile(r"\b[0-9a-fA-F]{32}\b")
SHA256_RE = re.compile(r"avd_config_sha256\s+([0-9a-fA-F]{64})")


class CheckError(RuntimeError):
    pass


def git(root: Path, *args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        ["git", "-c", "safe.directory=*", "-C", str(root), *args],
        capture_output=True,
        text=True,
        check=False,
    )


def sha256_file(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def parse_adoption_commit(rules_text: str) -> str | None:
    match = re.search(r"adoption_commit\s*[:=]\s*([0-9a-fA-F]{7,40})", rules_text)
    return match.group(1) if match else None


def load_legacy(path: Path) -> list[tuple[str, str]]:
    if not path.exists():
        return []
    entries: list[tuple[str, str]] = []
    with path.open(encoding="utf-8", newline="") as handle:
        reader = csv.DictReader(handle, delimiter="\t")
        if reader.fieldnames != ["path", "reason", "declared_at"]:
            raise CheckError("legacy.tsv のヘッダが path/reason/declared_at ではありません")
        for row in reader:
            if not row.get("path") or not row.get("reason") or not row.get("declared_at"):
                raise CheckError(f"legacy.tsv に不完全な行: {row}")
            entries.append((row["path"].strip(), row["reason"]))
    return entries


def legacy_matches(
    root: Path, rel_path: str, legacy: list[tuple[str, str]], adoption: str | None
) -> bool:
    for prefix, _reason in legacy:
        clean = prefix.rstrip("/")
        if rel_path == clean or rel_path.startswith(clean + "/"):
            if not adoption:
                return False
            existed = git(root, "cat-file", "-e", f"{adoption}:{rel_path}")
            if existed.returncode == 0:
                return True
    return False


def collect_targets(
    root: Path, adoption: str | None, explicit_paths: list[str] | None
) -> tuple[list[str], str | None]:
    if explicit_paths:
        return [
            p.strip().replace("\\", "/")
            for p in explicit_paths
            if p.strip() and (root / p.strip()).exists()
        ], None
    if not adoption:
        return [], "adoption_commit が EMULATOR_RULES.md にありません"
    exists = git(root, "cat-file", "-e", f"{adoption}^{{commit}}")
    if exists.returncode != 0:
        return [], f"adoption_commit {adoption} が履歴にありません（fetch-depth: 0 が必要）"
    result = git(root, "diff", "--name-status", "--diff-filter=AM", adoption, "--", "docs/evidence/")
    if result.returncode != 0:
        return [], f"git diff failed: {result.stderr.strip()}"
    paths: list[str] = []
    for line in result.stdout.splitlines():
        parts = line.split("\t")
        if len(parts) >= 2:
            paths.append(parts[-1].strip())
    untracked = git(root, "ls-files", "--others", "--exclude-standard", "--", "docs/evidence/")
    if untracked.returncode == 0:
        paths.extend(line.strip() for line in untracked.stdout.splitlines() if line.strip())
    return paths, None


def parse_header(readme: Path) -> dict[str, str]:
    fields: dict[str, str] = {}
    if not readme.exists():
        return fields
    for line in readme.read_text(encoding="utf-8", errors="replace").splitlines():
        stripped = line.strip()
        for key in REQUIRED_HEADER:
            if not stripped.startswith(key):
                continue
            rest = stripped[len(key) :]
            if key == "除外条件" and rest.startswith("（"):
                rest = rest.split("）", 1)[-1]
            if rest.startswith(":") or rest.startswith(" ") or rest.startswith("/"):
                if ":" in rest:
                    fields[key] = rest.split(":", 1)[1].strip()
    return fields


def check_directory(
    root: Path, evidence_dir: Path, target_files: list[str], avd_sha: str | None
) -> tuple[list[str], list[str]]:
    errors: list[str] = []
    warnings: list[str] = []
    rel_dir = evidence_dir.relative_to(root).as_posix()
    readme = evidence_dir / "README.md"
    fields = parse_header(readme)
    if not readme.exists():
        errors.append(f"{rel_dir}: README.md がありません")
    missing = [key for key in REQUIRED_HEADER if key not in fields]
    if readme.exists() and missing:
        errors.append(f"{rel_dir}/README.md: ヘッダ項目不足 {', '.join(missing)}")
    before = fields.get("APK(before)", "")
    after = fields.get("APK(after)", "")
    if "APK(before)" in fields and not MD5_RE.search(before):
        errors.append(f"{rel_dir}/README.md: APK(before) に md5 がありません")
    if "APK(after)" in fields and not (
        MD5_RE.search(after) or after.strip().startswith("n/a")
    ):
        errors.append(f"{rel_dir}/README.md: APK(after) に md5 がありません")
    avd_line = fields.get("AVD", "")
    match = SHA256_RE.search(avd_line)
    if "AVD" in fields and not re.search(r"emulator-\d+", avd_line):
        errors.append(f"{rel_dir}/README.md: AVD 名がありません")
    if "AVD" in fields and not match:
        errors.append(f"{rel_dir}/README.md: avd_config_sha256 がありません")
    elif match and avd_sha and match.group(1).lower() != avd_sha:
        errors.append(f"{rel_dir}/README.md: avd_config_sha256 不一致")
    measure = fields.get("測定量")
    if measure is not None and not measure.strip():
        warnings.append(f"{rel_dir}/README.md: 測定量 行が空")
    pngs = [p for p in target_files if p.lower().endswith(".png")]
    resolutions: set[tuple[int, int]] = set()
    for rel in pngs:
        name = Path(rel).name
        pm = PNG_RE.search(name)
        if not pm:
            errors.append(f"{rel}: ファイル名が *_q<色数>_<WxH>.png ではありません")
            continue
        resolutions.add((int(pm.group(2)), int(pm.group(3))))
    if pngs:
        if (1280, 960) not in resolutions:
            warnings.append(f"{rel_dir}: 1280x960 (s=1.0) の PNG がありません")
        if resolutions == {(1280, 960)}:
            warnings.append(f"{rel_dir}: s=1.0 以外の水準の PNG がありません")
        raw_manifest = evidence_dir / "RAW_MANIFEST.tsv"
        if not raw_manifest.exists():
            errors.append(f"{rel_dir}: RAW_MANIFEST.tsv がありません")
        else:
            with raw_manifest.open(encoding="utf-8", newline="") as handle:
                header = handle.readline().rstrip("\r\n").split("\t")
            needed = {"size_bytes", "path", "sha256"}
            if not needed.issubset(set(header)):
                errors.append(f"{rel_dir}/RAW_MANIFEST.tsv: 必須列 {sorted(needed - set(header))} 不足")
    manifest = evidence_dir / "MANIFEST.tsv"
    if manifest.exists():
        with manifest.open(encoding="utf-8", newline="") as handle:
            rows = csv.DictReader(handle, delimiter="\t")
            for row in rows:
                if row.get("status") == "verified" and missing:
                    errors.append(f"{rel_dir}/MANIFEST.tsv: status=verified だが README ヘッダ未完了")
                    break
    return errors, warnings


def run_check(
    root: Path, explicit_paths: list[str] | None = None, adoption_override: str | None = None
) -> tuple[int, list[str], list[str], str | None]:
    rules_path = root / RULES_REL
    if not rules_path.exists():
        return 0, [], [], "EMULATOR_RULES.md がありません"
    rules_text = rules_path.read_text(encoding="utf-8", errors="replace")
    adoption = adoption_override or parse_adoption_commit(rules_text)
    warnings: list[str] = []
    errors: list[str] = []
    try:
        legacy = load_legacy(root / LEGACY_REL)
    except CheckError as exc:
        return 2, [str(exc)], [], None
    targets, skip_reason = collect_targets(root, adoption, explicit_paths)
    if skip_reason:
        print(f"SKIP: {skip_reason}")
        return 0, [], [], skip_reason
    avd_path = root / AVD_REL
    avd_sha = sha256_file(avd_path) if avd_path.exists() else None
    filtered = [
        p
        for p in targets
        if p.startswith("docs/evidence/")
        and not p.startswith("docs/evidence/_env/")
        and not legacy_matches(root, p, legacy, adoption)
        and (root / p).is_file()
    ]
    by_dir: dict[Path, list[str]] = {}
    for rel in filtered:
        parts = Path(rel).parts
        if len(parts) < 3:
            continue
        evidence_dir = root.joinpath(*parts[:3])
        by_dir.setdefault(evidence_dir, []).append(rel)
    for evidence_dir in sorted(by_dir):
        dir_errors, dir_warnings = check_directory(
            root, evidence_dir, by_dir[evidence_dir], avd_sha
        )
        errors.extend(dir_errors)
        warnings.extend(dir_warnings)
    if not filtered:
        print("OK: 対象 evidence なし")
    for warning in warnings:
        print(f"WARN: {warning}")
    for error in errors:
        print(f"FAIL: {error}")
    if errors:
        return 2, errors, warnings, None
    print(f"OK: {len(filtered)} 対象ファイル")
    return 0, errors, warnings, None


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--root", default=str(ROOT))
    parser.add_argument("--path", action="append", help="明示的な evidence ファイル（テスト用）")
    parser.add_argument("--adoption", help="adoption commit の上書き（テスト用）")
    args = parser.parse_args(argv)
    code, _errors, _warnings, _skip = run_check(
        Path(args.root), args.path, args.adoption
    )
    return code


if __name__ == "__main__":
    raise SystemExit(main())
