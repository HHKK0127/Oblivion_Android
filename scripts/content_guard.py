#!/usr/bin/env python3
"""Content guard: reject game-data contamination in tracked/staged files and history.

Ruling 29 (2026-12-20): the allowlist is two-tier.
  * verified: device, apk_md5, reason (procedure/source), commit_added required.
  * legacy:   commit_added and reason required; device/apk_md5 may be empty.
                reason must contain the legacy marker and commit_added.

Default mode checks tracked files and staged blobs. --history checks every
reachable git object (git rev-list --objects --all) instead. History is never
rewritten; forbidden-extension blobs found in history must be a subset of the
frozen history baseline (scripts/data/content_guard_history_baseline.tsv,
Ruling 32). Any forbidden blob not in the baseline fails.
"""
from __future__ import annotations

import argparse
import csv
import hashlib
import os
import re
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_ALLOWLIST = ROOT / "scripts" / "data" / "content_guard_allowlist.tsv"
DEFAULT_HISTORY_BASELINE = (
    ROOT / "scripts" / "data" / "content_guard_history_baseline.tsv"
)

COLUMNS = [
    "path",
    "sha256",
    "size_bytes",
    "tier",
    "commit_added",
    "device",
    "apk_md5",
    "reason",
    "approved_by",
]
BASELINE_COLUMNS = [
    "path",
    "blob_sha256",
    "first_commit",
    "delete_commit",
    "category",
]
BASELINE_CATEGORIES = {"fixture", "extracted"}
FORBIDDEN_EXTS = {
    ".bsa", ".esm", ".esp", ".nif", ".dds", ".kf",
    ".wav", ".mp3", ".ogg", ".lip", ".ess",
}
IMAGE_EXTS = {".png", ".jpg", ".jpeg"}
BIG_BYTES = 2 * 1024 * 1024
LEGACY_REASON_MARKER = "legacy: 撮影時に APK md5 未記録"

# Paths outside the evidence allowlist: shipped app resources and the explicitly
# permitted fixture stores. These mirror .gitignore / AGENTS.md.
PRODUCTION_IMAGE_PREFIXES = (
    "app/src/main/assets/",
    "app/src/main/res/",
    "app/src/main/cpp/third_party/",
)
PRODUCTION_BIG_BINARY_PREFIXES = (
    "app/src/main/assets/",
    "app/src/main/cpp/third_party/",
)
FORBIDDEN_EXEMPT_PREFIXES = (
    "docs/evidence/fixtures/",
    "app/src/main/assets/audio/",
)
FIXTURE_ESM_RE = re.compile(r"^docs/evidence/[^/]+/fixture[^/]*\.esm$")


def is_fixture_exempt(path: str) -> bool:
    return path.startswith("docs/evidence/fixtures/") or bool(FIXTURE_ESM_RE.match(path))


def is_production_image(path: str) -> bool:
    return path.startswith(PRODUCTION_IMAGE_PREFIXES)


def is_forbidden_exempt(path: str) -> bool:
    return is_fixture_exempt(path) or path.startswith(FORBIDDEN_EXEMPT_PREFIXES)


def is_big_binary_exempt(path: str) -> bool:
    return (
        is_fixture_exempt(path)
        or path.startswith(PRODUCTION_BIG_BINARY_PREFIXES)
        or path.startswith("app/src/main/assets/audio/")
    )


def is_binary_bytes(data: bytes) -> bool:
    return b"\x00" in data[:8192]


def sha256_bytes(data: bytes) -> str:
    return hashlib.sha256(data).hexdigest()


def load_allowlist(path: Path) -> tuple[dict[str, dict], list[str]]:
    errors: list[str] = []
    rows: dict[str, dict] = {}
    try:
        with path.open("r", encoding="utf-8", newline="") as fh:
            reader = csv.DictReader(fh, delimiter="\t")
            if reader.fieldnames != COLUMNS:
                return {}, [
                    "allowlist header mismatch: %r (expected %r)"
                    % (reader.fieldnames, COLUMNS)
                ]
            for line_no, raw in enumerate(reader, 2):
                if None in raw or any(v is None for v in raw.values()):
                    errors.append("line %d: wrong column count" % line_no)
                    continue
                row = {k: (raw.get(k) or "").strip() for k in COLUMNS}
                p = row["path"]
                if not p or p.startswith("/") or ".." in Path(p).parts:
                    errors.append("line %d: invalid path %r" % (line_no, p))
                    continue
                if p in rows:
                    errors.append("line %d: duplicate path %s" % (line_no, p))
                    continue
                if not re.fullmatch(r"[0-9a-f]{64}", row["sha256"]):
                    errors.append("line %d: invalid sha256 for %s" % (line_no, p))
                    continue
                try:
                    size = int(row["size_bytes"])
                    if size < 0:
                        raise ValueError
                except ValueError:
                    errors.append("line %d: invalid size_bytes for %s" % (line_no, p))
                    continue
                row["size_int"] = size
                tier = row["tier"]
                if tier not in ("verified", "legacy"):
                    errors.append("line %d: invalid tier %r for %s" % (line_no, tier, p))
                    continue
                if not re.fullmatch(r"[0-9a-f]{7,40}", row["commit_added"]):
                    errors.append("line %d: invalid commit_added for %s" % (line_no, p))
                    continue
                if not row["approved_by"]:
                    errors.append("line %d: empty approved_by for %s" % (line_no, p))
                    continue
                if tier == "verified":
                    missing = [
                        k for k in ("device", "apk_md5", "reason", "commit_added")
                        if not row[k]
                    ]
                    if missing:
                        errors.append(
                            "line %d: tier=verified required field(s) empty for %s: %s"
                            % (line_no, p, ",".join(missing))
                        )
                        continue
                    if not re.fullmatch(r"[0-9a-f]{32}", row["apk_md5"]):
                        errors.append(
                            "line %d: tier=verified invalid apk_md5 for %s (%r)"
                            % (line_no, p, row["apk_md5"])
                        )
                        continue
                else:
                    missing = [k for k in ("reason", "commit_added") if not row[k]]
                    if missing:
                        errors.append(
                            "line %d: tier=legacy required field(s) empty for %s: %s"
                            % (line_no, p, ",".join(missing))
                        )
                        continue
                    if LEGACY_REASON_MARKER not in row["reason"]:
                        errors.append(
                            "line %d: tier=legacy reason lacks marker for %s" % (line_no, p)
                        )
                        continue
                    if row["commit_added"] not in row["reason"]:
                        errors.append(
                            "line %d: tier=legacy reason lacks commit_added for %s"
                            % (line_no, p)
                        )
                        continue
                rows[p] = row
    except OSError as exc:
        return {}, ["cannot read allowlist %s: %s" % (path, exc)]
    return rows, errors


def load_history_baseline(path: Path) -> tuple[dict[tuple[str, str], dict], list[str]]:
    errors: list[str] = []
    rows: dict[tuple[str, str], dict] = {}
    try:
        with path.open("r", encoding="utf-8", newline="") as fh:
            reader = csv.DictReader(fh, delimiter="\t")
            if reader.fieldnames != BASELINE_COLUMNS:
                return {}, [
                    "history baseline header mismatch: %r (expected %r)"
                    % (reader.fieldnames, BASELINE_COLUMNS)
                ]
            for line_no, raw in enumerate(reader, 2):
                if None in raw or any(v is None for v in raw.values()):
                    errors.append("line %d: wrong column count" % line_no)
                    continue
                row = {k: (raw.get(k) or "").strip() for k in BASELINE_COLUMNS}
                p = row["path"]
                if not p or p.startswith("/") or ".." in Path(p).parts:
                    errors.append("line %d: invalid path %r" % (line_no, p))
                    continue
                if not re.fullmatch(r"[0-9a-f]{64}", row["blob_sha256"]):
                    errors.append("line %d: invalid blob_sha256 for %s" % (line_no, p))
                    continue
                if not re.fullmatch(r"[0-9a-f]{7,40}", row["first_commit"]):
                    errors.append("line %d: invalid first_commit for %s" % (line_no, p))
                    continue
                if not re.fullmatch(r"[0-9a-f]{7,40}", row["delete_commit"]):
                    errors.append("line %d: invalid delete_commit for %s" % (line_no, p))
                    continue
                if row["category"] not in BASELINE_CATEGORIES:
                    errors.append(
                        "line %d: invalid category %r for %s"
                        % (line_no, row["category"], p)
                    )
                    continue
                key = (p, row["blob_sha256"])
                if key in rows:
                    errors.append(
                        "line %d: duplicate baseline row for %s" % (line_no, p)
                    )
                    continue
                rows[key] = row
    except OSError as exc:
        return {}, ["cannot read history baseline %s: %s" % (path, exc)]
    return rows, errors


def run_git(root: Path, args: list[str], binary: bool = False):
    p = subprocess.run(
        ["git", "-C", str(root), *args],
        capture_output=True,
    )
    if p.returncode != 0:
        raise RuntimeError(
            "git %s failed: %s" % (" ".join(args), p.stderr.decode("utf-8", "replace").strip())
        )
    return p.stdout if binary else p.stdout.decode("utf-8", "replace")


def inspect_blob(path: str, data: bytes, allowlist: dict[str, dict]) -> list[str]:
    ext = Path(path).suffix.lower()
    reasons: list[str] = []
    if ext in IMAGE_EXTS:
        if is_production_image(path):
            return reasons
        row = allowlist.get(path)
        if row is None:
            return ["image not in allowlist"]
        sha = sha256_bytes(data)
        if len(data) != row["size_int"] or sha != row["sha256"]:
            reasons.append(
                "image allowlist mismatch (expected sha256=%s size=%d, got sha256=%s size=%d)"
                % (row["sha256"][:12], row["size_int"], sha[:12], len(data))
            )
        return reasons
    if ext in FORBIDDEN_EXTS and not is_forbidden_exempt(path):
        reasons.append("forbidden extension %s" % ext)
    if len(data) > BIG_BYTES and is_binary_bytes(data) and not is_big_binary_exempt(path):
        reasons.append("binary over 2 MB (%d bytes)" % len(data))
    return reasons


def inspect_tracked_file(path: str, full: Path, allowlist: dict[str, dict]) -> list[str]:
    ext = Path(path).suffix.lower()
    if ext in IMAGE_EXTS and is_production_image(path):
        return []
    if ext in FORBIDDEN_EXTS and not is_forbidden_exempt(path):
        return ["forbidden extension %s" % ext]
    if ext in IMAGE_EXTS:
        try:
            return inspect_blob(path, full.read_bytes(), allowlist)
        except OSError as exc:
            return ["cannot read tracked file: %s" % exc]
    try:
        size = full.stat().st_size
    except OSError as exc:
        return ["cannot stat tracked file: %s" % exc]
    if size > BIG_BYTES and not is_big_binary_exempt(path):
        try:
            with full.open("rb") as fh:
                head = fh.read(8192)
        except OSError as exc:
            return ["cannot read tracked file: %s" % exc]
        if is_binary_bytes(head):
            return ["binary over 2 MB (%d bytes)" % size]
    return []


def staged_blob(root: Path, path: str) -> bytes:
    p = subprocess.run(
        ["git", "-C", str(root), "show", ":" + path],
        capture_output=True,
    )
    if p.returncode != 0:
        raise RuntimeError(
            "git show :%s failed: %s" % (path, p.stderr.decode("utf-8", "replace").strip())
        )
    return p.stdout


def add_violation(violations: dict[str, set[str]], path: str, reasons: list[str]) -> None:
    for r in reasons:
        violations.setdefault(path, set()).add(r)


def check_working_tree(root: Path, allowlist: dict[str, dict]) -> int:
    raw = run_git(root, ["ls-files", "-z"], binary=True)
    tracked = [p for p in raw.decode("utf-8", "replace").split("\0") if p]
    violations: dict[str, set[str]] = {}
    checked = 0
    for path in tracked:
        full = root / path
        if not full.exists():
            continue
        checked += 1
        add_violation(violations, path, inspect_tracked_file(path, full, allowlist))
    try:
        raw_staged = run_git(root, ["diff", "--cached", "--name-only", "--diff-filter=ACMR", "-z"], binary=True)
        staged = [p for p in raw_staged.decode("utf-8", "replace").split("\0") if p]
    except RuntimeError:
        staged = []
    for path in staged:
        add_violation(violations, path, inspect_blob(path, staged_blob(root, path), allowlist))
    for path in sorted(violations):
        for reason in sorted(violations[path]):
            print("FAIL: %s: %s" % (path, reason))
    if violations:
        print("content_guard: FAILED: %d path(s) with violations" % len(violations))
        return 1
    print(
        "content_guard: OK (%d tracked path(s), %d staged path(s), %d allowlist row(s))"
        % (checked, len(staged), len(allowlist))
    )
    return 0


def batch_cat_blobs(root: Path, oids: list[str], handler) -> None:
    """Stream git cat-file --batch output to handler(oid, data)."""
    if not oids:
        return
    payload = "".join(oid + "\n" for oid in oids).encode()
    # Feed the object names from a temporary file so a large batch cannot
    # deadlock on the stdin pipe while git is writing blob data to stdout.
    with tempfile.TemporaryFile() as tf:
        tf.write(payload)
        tf.seek(0)
        proc = subprocess.Popen(
            ["git", "-C", str(root), "cat-file", "--batch"],
            stdin=tf,
            stdout=subprocess.PIPE,
            stderr=subprocess.PIPE,
        )
        assert proc.stdout is not None
        try:
            for oid in oids:
                header = proc.stdout.readline().decode("utf-8", "replace").strip()
                if not header:
                    raise RuntimeError("git cat-file --batch: unexpected EOF")
                parts = header.split()
                if len(parts) < 3 or parts[1] != "blob":
                    raise RuntimeError("git cat-file --batch: bad header %r" % header)
                size = int(parts[2])
                data = proc.stdout.read(size)
                if len(data) != size:
                    raise RuntimeError("git cat-file --batch: short read for %s" % oid)
                proc.stdout.read(1)  # trailing LF
                handler(oid, data)
        finally:
            proc.stdout.close()
            if proc.poll() is None:
                proc.kill()
            proc.wait()


def batch_check(root: Path, oids: list[str]) -> dict[str, tuple[str, int]]:
    meta: dict[str, tuple[str, int]] = {}
    if not oids:
        return meta
    p = subprocess.run(
        ["git", "-C", str(root), "cat-file", "--batch-check=%(objecttype) %(objectname) %(objectsize)"],
        input="".join(o + "\n" for o in oids).encode(),
        capture_output=True,
    )
    if p.returncode != 0:
        raise RuntimeError(
            "git cat-file --batch-check failed: %s"
            % p.stderr.decode("utf-8", "replace").strip()
        )
    for line in p.stdout.decode("utf-8", "replace").splitlines():
        parts = line.split()
        if len(parts) == 3:
            meta[parts[1]] = (parts[0], int(parts[2]))
    return meta


def check_history(
    root: Path,
    allowlist: dict[str, dict],
    baseline: dict[tuple[str, str], dict],
) -> int:
    raw = run_git(root, ["rev-list", "--objects", "--all"])
    entries: list[tuple[str, str]] = []
    for line in raw.splitlines():
        if not line.strip():
            continue
        parts = line.split(" ", 1)
        oid = parts[0]
        path = parts[1] if len(parts) > 1 else ""
        if path:
            entries.append((oid, path))

    # Ruling 32: history forbidden-extension blobs must be a subset of the
    # frozen baseline (path, blob_sha256). History is never rewritten; a blob
    # outside the baseline fails. Check this cheap path filter first so a large
    # historical tree does not require decompressing every >2 MB blob.
    violations: dict[str, set[str]] = {}
    forbidden_candidates = []
    for oid, path in entries:
        ext = Path(path).suffix.lower()
        if ext in FORBIDDEN_EXTS and not is_forbidden_exempt(path):
            forbidden_candidates.append((oid, path, ext))
    if forbidden_candidates:
        fmeta = batch_check(root, sorted({oid for oid, _, _ in forbidden_candidates}))
        baseline_paths = {path for path, _ in baseline}
        need_forbidden_sha: dict[str, list[str]] = {}
        forbidden_ext: dict[str, str] = {}
        for oid, path, ext in forbidden_candidates:
            info = fmeta.get(oid)
            if info is None or info[0] != "blob":
                continue
            if path not in baseline_paths:
                add_violation(
                    violations,
                    path,
                    ["history forbidden extension %s not in baseline" % ext],
                )
                continue
            need_forbidden_sha.setdefault(oid, []).append(path)
            forbidden_ext[path] = ext

        def on_forbidden_sha(oid: str, data: bytes) -> None:
            sha = sha256_bytes(data)
            for path in need_forbidden_sha.get(oid, []):
                if (path, sha) not in baseline:
                    add_violation(
                        violations,
                        path,
                        ["history forbidden extension %s not in baseline (sha256=%s)"
                         % (forbidden_ext[path], sha)],
                    )

        if need_forbidden_sha:
            batch_cat_blobs(root, sorted(need_forbidden_sha), on_forbidden_sha)

    oids = sorted({oid for oid, _ in entries})
    meta = batch_check(root, oids)

    need_sha: list[str] = []
    sha_paths: dict[str, list[str]] = {}
    need_bin: list[str] = []
    bin_paths: dict[str, list[str]] = {}
    for oid, path in entries:
        info = meta.get(oid)
        if info is None or info[0] != "blob":
            continue
        _, size = info
        ext = Path(path).suffix.lower()
        if ext in IMAGE_EXTS:
            if is_production_image(path):
                continue
            row = allowlist.get(path)
            if row is None:
                add_violation(violations, path, ["history image not in allowlist"])
                continue
            if size != row["size_int"]:
                add_violation(
                    violations, path,
                    ["history image allowlist mismatch (expected size=%d, got size=%d)"
                     % (row["size_int"], size)],
                )
                continue
            need_sha.append(oid)
            sha_paths.setdefault(oid, []).append(path)
            continue
        if ext in FORBIDDEN_EXTS and not is_forbidden_exempt(path):
            # Checked against the frozen baseline above; skip binary check.
            continue
        if size > BIG_BYTES and not is_big_binary_exempt(path):
            need_bin.append(oid)
            bin_paths.setdefault(oid, []).append(path)

    def on_sha(oid: str, data: bytes) -> None:
        sha = sha256_bytes(data)
        for path in sha_paths.get(oid, []):
            row = allowlist[path]
            if sha != row["sha256"] or len(data) != row["size_int"]:
                add_violation(
                    violations, path,
                    ["history image allowlist mismatch (expected sha256=%s size=%d, got sha256=%s size=%d)"
                     % (row["sha256"][:12], row["size_int"], sha[:12], len(data))],
                )

    def on_bin(oid: str, data: bytes) -> None:
        if len(data) > BIG_BYTES and is_binary_bytes(data):
            for path in bin_paths.get(oid, []):
                add_violation(
                    violations, path,
                    ["history binary over 2 MB (%d bytes)" % len(data)],
                )

    if need_sha:
        batch_cat_blobs(root, sorted(set(need_sha)), on_sha)
    if need_bin:
        batch_cat_blobs(root, sorted(set(need_bin)), on_bin)

    for path in sorted(violations):
        for reason in sorted(violations[path]):
            print("FAIL(history): %s: %s" % (path, reason))
    if violations:
        print(
            "content_guard --history: FAILED: %d path(s) with violations"
            % len(violations)
        )
        return 1
    print(
        "content_guard --history: OK (%d reachable object entries, %d blob(s), %d baseline row(s))"
        % (len(entries), len(meta), len(baseline))
    )
    return 0


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--root", type=Path, default=ROOT, help="git repository root")
    ap.add_argument(
        "--allowlist", type=Path, default=DEFAULT_ALLOWLIST,
        help="allowlist TSV (default scripts/data/content_guard_allowlist.tsv)",
    )
    ap.add_argument(
        "--baseline", type=Path, default=DEFAULT_HISTORY_BASELINE,
        help="frozen history baseline TSV "
             "(default scripts/data/content_guard_history_baseline.tsv)",
    )
    ap.add_argument(
        "--history", action="store_true",
        help="scan all reachable git history against the frozen baseline (heavy; separate from default gate)",
    )
    args = ap.parse_args(argv)
    root = args.root.resolve()
    allowlist_path = args.allowlist
    if not allowlist_path.is_absolute():
        allowlist_path = (root / allowlist_path).resolve()
    baseline_path = args.baseline
    if not baseline_path.is_absolute():
        baseline_path = (root / baseline_path).resolve()
    rows, errors = load_allowlist(allowlist_path)
    if errors:
        for err in errors:
            print("FAIL: allowlist: %s" % err)
        print("content_guard: allowlist FAILED: %d error(s)" % len(errors))
        return 1
    try:
        if args.history:
            baseline, baseline_errors = load_history_baseline(baseline_path)
            if baseline_errors:
                for err in baseline_errors:
                    print("FAIL: history baseline: %s" % err)
                print(
                    "content_guard --history: baseline FAILED: %d error(s)"
                    % len(baseline_errors)
                )
                return 1
            return check_history(root, rows, baseline)
        return check_working_tree(root, rows)
    except RuntimeError as exc:
        print("FAIL: content_guard: %s" % exc)
        return 1


if __name__ == "__main__":
    raise SystemExit(main())
