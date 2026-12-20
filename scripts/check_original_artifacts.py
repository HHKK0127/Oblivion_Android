#!/usr/bin/env python3
"""Verify original EXE / ESM / dump artifacts against scripts/data/original_artifacts.tsv.

The TSV is the single source of truth for md5 and size_bytes. Paths can be
overridden by the environment variable named in the env_path column; without
an override the local default path is used.

Exit policy (Ruling 22):
  * Existing file with md5 or size mismatch -> FAIL (exit 1), regardless of flags.
  * Missing file(s) with OBLIVION_ALLOW_NO_REAL_DATA=1 -> INCONCLUSIVE (exit 0).
  * Missing file(s) without that flag -> FAIL (exit 1).
  * All present and matching -> OK (exit 0).
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import os
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_TSV = ROOT / "scripts" / "data" / "original_artifacts.tsv"
REQUIRED_COLUMNS = ["name", "env_path", "md5", "size_bytes", "note"]
ALLOW_FLAG = "OBLIVION_ALLOW_NO_REAL_DATA"

# Local defaults are only path fallbacks; md5/size come from the TSV.
DEFAULT_PATHS = {
    "Oblivion.exe": "/mnt/d/re/Oblivion.exe",
    "Oblivion.esm": "/mnt/d/re/Oblivion.esm",
    "objdump_text.txt": "/mnt/d/re/objdump_text.txt",
}


def md5_file(path: Path) -> str:
    h = hashlib.md5()
    with path.open("rb") as fh:
        for chunk in iter(lambda: fh.read(1024 * 1024), b""):
            h.update(chunk)
    return h.hexdigest()


def load_rows(tsv: Path):
    with tsv.open("r", encoding="utf-8", newline="") as fh:
        reader = csv.DictReader(fh, delimiter="\t")
        if reader.fieldnames != REQUIRED_COLUMNS:
            raise ValueError(
                "unexpected TSV header: %r (expected %r)"
                % (reader.fieldnames, REQUIRED_COLUMNS)
            )
        rows = list(reader)
    seen = set()
    for i, row in enumerate(rows, 2):
        name = (row.get("name") or "").strip()
        if not name:
            raise ValueError("line %d: empty name" % i)
        if name in seen:
            raise ValueError("line %d: duplicate name %s" % (i, name))
        seen.add(name)
        md5 = (row.get("md5") or "").strip().lower()
        if len(md5) != 32 or any(c not in "0123456789abcdef" for c in md5):
            raise ValueError("line %d: invalid md5 for %s" % (i, name))
        try:
            int((row.get("size_bytes") or "").strip())
        except ValueError:
            raise ValueError("line %d: invalid size_bytes for %s" % (i, name))
        if not (row.get("env_path") or "").strip():
            raise ValueError("line %d: empty env_path for %s" % (i, name))
    return rows


def resolve_path(row: dict) -> tuple[Path | None, str]:
    name = row["name"].strip()
    env_var = row["env_path"].strip()
    override = os.environ.get(env_var)
    if override:
        return Path(override), "%s=%s" % (env_var, override)
    default = DEFAULT_PATHS.get(name)
    if default:
        return Path(default), "default=%s" % default
    return None, "%s unset and no default" % env_var


def check(tsv: Path) -> int:
    try:
        rows = load_rows(tsv)
    except (OSError, ValueError) as exc:
        print("FAIL: original_artifacts.tsv: %s" % exc, file=sys.stderr)
        return 1

    failures = []
    missing = []
    verified = 0
    for row in rows:
        name = row["name"].strip()
        want_md5 = row["md5"].strip().lower()
        want_size = int(row["size_bytes"].strip())
        path, source = resolve_path(row)
        print("check %s -> %s (%s)" % (name, path, source))
        if path is None or not path.is_file():
            missing.append("%s (%s)" % (name, path))
            print("MISSING %s: expected %s (%s)" % (name, path, source))
            continue
        got_size = path.stat().st_size
        got_md5 = md5_file(path)
        if got_size != want_size or got_md5 != want_md5:
            failures.append(name)
            print(
                "FAIL %s: md5 expected=%s got=%s / size expected=%d got=%d"
                % (name, want_md5, got_md5, want_size, got_size)
            )
            continue
        verified += 1
        print("OK %s: md5=%s size=%d" % (name, got_md5, got_size))

    if failures:
        print(
            "FAIL: original artifact mismatch: %s" % ", ".join(failures),
            file=sys.stderr,
        )
        return 1
    if missing:
        if os.environ.get(ALLOW_FLAG) == "1":
            print(
                "INCONCLUSIVE: original artifacts missing: %s (%s=1)"
                % (", ".join(missing), ALLOW_FLAG)
            )
            return 0
        print(
            "FAIL: original artifacts missing: %s (set %s=1 only when real data is intentionally unavailable)"
            % (", ".join(missing), ALLOW_FLAG),
            file=sys.stderr,
        )
        return 1
    print("OK: original artifacts verified (%d/%d)" % (verified, len(rows)))
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--tsv", type=Path, default=DEFAULT_TSV,
                    help="artifact table (default scripts/data/original_artifacts.tsv)")
    args = ap.parse_args(argv)
    return check(args.tsv)


if __name__ == "__main__":
    raise SystemExit(main())
