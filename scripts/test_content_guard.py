#!/usr/bin/env python3
"""Positive/negative controls for scripts/content_guard.py (#325 T-1)."""
from __future__ import annotations

import hashlib
import subprocess
import sys
import tempfile
from pathlib import Path

SCRIPT = Path(__file__).resolve().parent / "content_guard.py"
HEADER = "path\tsha256\tsize_bytes\ttier\tcommit_added\tdevice\tapk_md5\treason\tapproved_by\n"
BASELINE_HEADER = "path\tblob_sha256\tfirst_commit\tdelete_commit\tcategory\n"


def git(repo: Path, *args: str) -> None:
    p = subprocess.run(["git", "-C", str(repo), *args], capture_output=True, text=True)
    if p.returncode != 0:
        raise SystemExit("git %s failed: %s" % (" ".join(args), p.stderr.strip()))


def init_repo(repo: Path) -> None:
    repo.mkdir(parents=True, exist_ok=True)
    git(repo, "init", "-q")
    git(repo, "config", "user.email", "test@example.com")
    git(repo, "config", "user.name", "test")
    git(repo, "config", "commit.gpgsign", "false")


def add_file(repo: Path, rel: str, data: bytes) -> Path:
    p = repo / rel
    p.parent.mkdir(parents=True, exist_ok=True)
    p.write_bytes(data)
    return p


def commit(repo: Path, msg: str) -> None:
    git(repo, "add", "-A")
    git(repo, "commit", "-q", "-m", msg)


def row(path: str, data: bytes, tier: str = "verified", commit_added: str = "abcdef1",
        device: str = "emulator-5554", apk_md5: str = "0123456789abcdef0123456789abcdef",
        reason: str = "", approved_by: str = "test") -> str:
    sha = hashlib.sha256(data).hexdigest()
    if reason == "":
        if tier == "verified":
            reason = "手順: fixture撮影; 出典: test_content_guard.py"
        else:
            reason = "legacy: 撮影時に APK md5 未記録 (commit_added=%s)" % commit_added
    return "\t".join([path, sha, str(len(data)), tier, commit_added,
                      device, apk_md5, reason, approved_by]) + "\n"


def baseline_row(path: str, data: bytes, category: str = "extracted") -> str:
    return "\t".join([
        path, hashlib.sha256(data).hexdigest(), "abcdef1", "abcdef2", category,
    ]) + "\n"


def run_guard(repo: Path, allowlist: Path):
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--root", str(repo), "--allowlist", str(allowlist)],
        capture_output=True, text=True,
    )


def run_guard_history(repo: Path, allowlist: Path, baseline: Path):
    return subprocess.run(
        [
            sys.executable, str(SCRIPT), "--root", str(repo),
            "--allowlist", str(allowlist), "--baseline", str(baseline), "--history",
        ],
        capture_output=True, text=True,
    )


def main() -> int:
    fails = 0
    with tempfile.TemporaryDirectory(prefix="content_guard_") as td:
        base = Path(td)
        img = b"PNG-fixture-verified\n" + b"V" * 64
        legacy_img = b"PNG-fixture-legacy\n" + b"L" * 64

        def make_clean(name: str):
            repo = base / name
            init_repo(repo)
            add_file(repo, "docs/evidence/ok.png", img)
            add_file(repo, "docs/evidence/legacy.png", legacy_img)
            commit(repo, "fixture images")
            al = base / (name + ".tsv")
            al.write_text(
                HEADER
                + row("docs/evidence/ok.png", img, "verified", "abcdef1")
                + row("docs/evidence/legacy.png", legacy_img, "legacy", "abcdef2",
                      device="", apk_md5=""),
                encoding="utf-8",
            )
            return repo, al

        repo, al = make_clean("positive")
        r = run_guard(repo, al)
        ok = r.returncode == 0 and "content_guard: OK" in r.stdout
        print(("PASS" if ok else "FAIL"), "positive_current_tree", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 1. dummy .bsa temporarily committed -> detected
        repo, al = make_clean("neg_bsa")
        add_file(repo, "docs/evidence/dummy.bsa", b"BSA\x00dummy")
        commit(repo, "dummy bsa")
        r = run_guard(repo, al)
        ok = (r.returncode != 0 and "dummy.bsa" in r.stdout
              and "forbidden extension .bsa" in r.stdout)
        print(("PASS" if ok else "FAIL"), "negative_dummy_bsa", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 2. PNG not in allowlist -> detected
        repo, al = make_clean("neg_png_unlisted")
        add_file(repo, "docs/evidence/unknown.png", b"PNG-unknown\n" + b"U" * 32)
        commit(repo, "unknown png")
        r = run_guard(repo, al)
        ok = (r.returncode != 0 and "unknown.png" in r.stdout
              and "image not in allowlist" in r.stdout)
        print(("PASS" if ok else "FAIL"), "negative_unknown_png", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 2b. staged-only unknown PNG -> detected
        repo, al = make_clean("neg_png_staged")
        add_file(repo, "docs/evidence/staged.png", b"PNG-staged\n" + b"S" * 32)
        git(repo, "add", "docs/evidence/staged.png")
        r = run_guard(repo, al)
        ok = (r.returncode != 0 and "staged.png" in r.stdout
              and "image not in allowlist" in r.stdout)
        print(("PASS" if ok else "FAIL"), "negative_unknown_png_staged", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 3. allowlisted PNG byte change -> detected
        repo, al = make_clean("neg_png_modified")
        add_file(repo, "docs/evidence/ok.png", img[:-1] + b"X")
        commit(repo, "modified allowlisted png")
        r = run_guard(repo, al)
        ok = (r.returncode != 0 and "ok.png" in r.stdout
              and "image allowlist mismatch" in r.stdout)
        print(("PASS" if ok else "FAIL"), "negative_allowlisted_png_modified", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 4. verified row with empty apk_md5 -> detected
        repo, al = make_clean("neg_verified_md5_empty")
        al.write_text(
            HEADER
            + row("docs/evidence/ok.png", img, "verified", "abcdef1", apk_md5="")
            + row("docs/evidence/legacy.png", legacy_img, "legacy", "abcdef2",
                  device="", apk_md5=""),
            encoding="utf-8",
        )
        r = run_guard(repo, al)
        ok = (r.returncode != 0 and "tier=verified" in r.stdout
              and "apk_md5" in r.stdout and "allowlist FAILED" in r.stdout)
        print(("PASS" if ok else "FAIL"), "negative_verified_md5_empty", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 5. --history: forbidden blob covered by frozen baseline -> passes
        repo, al = make_clean("history_baseline_ok")
        old_nif = b"Gamebryo File Format, Version 20.0.0.5\nhistory-old\n"
        add_file(repo, "app/src/main/assets/meshes/old.nif", old_nif)
        commit(repo, "old nif")
        bl = base / "bl_history_baseline_ok.tsv"
        bl.write_text(
            BASELINE_HEADER
            + baseline_row("app/src/main/assets/meshes/old.nif", old_nif),
            encoding="utf-8",
        )
        r = run_guard_history(repo, al, bl)
        ok = (r.returncode == 0 and "content_guard --history: OK" in r.stdout
              and "1 baseline row(s)" in r.stdout)
        print(("PASS" if ok else "FAIL"), "history_baseline_covered", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 6. --history: forbidden blob not in baseline -> detected
        repo, al = make_clean("history_neg_unlisted")
        add_file(repo, "app/src/main/assets/meshes/extra.nif", b"Gamebryo File Format, Version 20.0.0.5\nnew\n")
        commit(repo, "unlisted nif")
        bl = base / "bl_history_neg_unlisted.tsv"
        bl.write_text(BASELINE_HEADER, encoding="utf-8")
        r = run_guard_history(repo, al, bl)
        ok = (r.returncode != 0 and "extra.nif" in r.stdout
              and "history forbidden extension .nif not in baseline" in r.stdout)
        print(("PASS" if ok else "FAIL"), "history_negative_unlisted_nif", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        # 7. --history: same path but new blob sha not in baseline -> detected
        repo, al = make_clean("history_neg_blob_changed")
        add_file(repo, "app/src/main/assets/meshes/old.nif", old_nif)
        commit(repo, "old nif")
        new_nif = b"Gamebryo File Format, Version 20.0.0.5\nhistory-new\n"
        add_file(repo, "app/src/main/assets/meshes/old.nif", new_nif)
        commit(repo, "new nif body")
        bl = base / "bl_history_neg_blob_changed.tsv"
        bl.write_text(
            BASELINE_HEADER
            + baseline_row("app/src/main/assets/meshes/old.nif", old_nif),
            encoding="utf-8",
        )
        r = run_guard_history(repo, al, bl)
        new_sha = hashlib.sha256(new_nif).hexdigest()
        ok = (r.returncode != 0 and "old.nif" in r.stdout
              and "not in baseline (sha256=" in r.stdout
              and new_sha in r.stdout)
        print(("PASS" if ok else "FAIL"), "history_negative_blob_changed", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

    print("CONTENT GUARD CONTROLS: %s" % ("ALL PASS" if fails == 0 else "FAILED (%d)" % fails))
    return 0 if fails == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
