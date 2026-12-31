#!/usr/bin/env python3
"""Create/reuse a worktree and copy ignored Android build inputs.

Usage:
  python3 scripts/worktree_prepare.py my-task
  python3 scripts/worktree_prepare.py my-task --branch my-task --base origin/master
  python3 scripts/worktree_prepare.py my-task --root /mnt/d/Oblivion_work/worktrees

Default root is D:/Oblivion_work/worktrees (WSL: /mnt/d/Oblivion_work/worktrees)
because C: is tight.  Copies local.properties and app/src/main/assets from the
main checkout so APK builds in the worktree do not lose gitignored assets.
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
from pathlib import Path

DEFAULT_ROOT = "/mnt/d/Oblivion_work/worktrees"


class PrepareError(RuntimeError):
    """Raised when worktree preparation fails."""


def run_git(args: list[str], cwd: str | Path) -> subprocess.CompletedProcess[str]:
    cmd = ["git", "-c", "safe.directory=*", *args]
    return subprocess.run(
        cmd, cwd=str(cwd), capture_output=True, text=True, check=False
    )


def git_main_root(cwd: str | Path) -> Path:
    result = run_git(["rev-parse", "--show-toplevel"], cwd)
    if result.returncode != 0:
        raise PrepareError(f"git root を取得できません: {result.stderr.strip()}")
    return Path(result.stdout.strip()).resolve()


def branch_exists(main_root: Path, branch: str) -> bool:
    result = run_git(["show-ref", "--verify", "--quiet", f"refs/heads/{branch}"], main_root)
    return result.returncode == 0


def copy_local_properties(main_root: Path, target: Path, overwrite: bool) -> bool:
    source = main_root / "local.properties"
    dest = target / "local.properties"
    if not source.is_file():
        return False
    if dest.exists() and not overwrite:
        return False
    shutil.copy2(source, dest)
    return True


def sync_assets(main_root: Path, target: Path, overwrite: bool) -> int:
    """Copy app/src/main/assets files from main; return number of files copied."""
    source = main_root / "app" / "src" / "main" / "assets"
    dest_root = target / "app" / "src" / "main" / "assets"
    if not source.is_dir():
        return 0
    copied = 0
    for source_file in source.rglob("*"):
        if not source_file.is_file():
            continue
        relative = source_file.relative_to(source)
        dest = dest_root / relative
        if dest.exists() and not overwrite:
            continue
        dest.parent.mkdir(parents=True, exist_ok=True)
        shutil.copy2(source_file, dest)
        copied += 1
    return copied


def prepare_worktree(
    main_root: Path,
    root: Path,
    name: str,
    branch: str | None = None,
    base: str = "origin/master",
    sync_assets_enabled: bool = True,
    overwrite: bool = False,
    fetch: bool = False,
) -> dict[str, object]:
    main_root = main_root.resolve()
    root = root.resolve()
    branch = branch or name
    target = root / name
    created = False
    if fetch:
        result = run_git(["fetch", "origin"], main_root)
        if result.returncode != 0:
            raise PrepareError(f"git fetch origin が失敗: {result.stderr.strip()}")

    if (target / ".git").exists():
        pass
    else:
        if target.exists() and any(target.iterdir()):
            raise PrepareError(f"target が既に存在し空ではありません: {target}")
        root.mkdir(parents=True, exist_ok=True)
        if branch_exists(main_root, branch):
            add_args = ["worktree", "add", str(target), branch]
        else:
            add_args = ["worktree", "add", "-b", branch, str(target), base]
        result = run_git(add_args, main_root)
        if result.returncode != 0:
            raise PrepareError(f"git worktree add が失敗: {result.stderr.strip()}")
        created = True

    local_props = copy_local_properties(main_root, target, overwrite=overwrite)
    assets_copied = (
        sync_assets(main_root, target, overwrite=overwrite)
        if sync_assets_enabled
        else 0
    )
    result = run_git(["rev-parse", "--abbrev-ref", "HEAD"], target)
    head_branch = result.stdout.strip() if result.returncode == 0 else branch
    result = run_git(["rev-parse", "HEAD"], target)
    head_sha = result.stdout.strip() if result.returncode == 0 else ""
    return {
        "path": str(target),
        "branch": head_branch,
        "head": head_sha,
        "created": created,
        "local_properties_copied": local_props,
        "assets_copied": assets_copied,
    }


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("name", help="worktree ディレクトリ名")
    parser.add_argument("--branch", help="branch 名（省略時は name）")
    parser.add_argument("--base", default="origin/master", help="新規 branch の基点")
    parser.add_argument(
        "--root",
        default=os.environ.get("OBLIVION_WORKTREE_ROOT", DEFAULT_ROOT),
        help="worktree の親ディレクトリ",
    )
    parser.add_argument("--main", help="メイン checkout（省略時は現在の git root）")
    parser.add_argument("--no-assets", action="store_true", help="assets をコピーしない")
    parser.add_argument(
        "--overwrite", action="store_true", help="既存の assets/local.properties も上書き"
    )
    parser.add_argument("--fetch", action="store_true", help="作成前に git fetch origin")
    parser.add_argument("--json", action="store_true", help="結果を JSON で出力")
    return parser


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    try:
        main_root = Path(args.main).resolve() if args.main else git_main_root(Path.cwd())
        info = prepare_worktree(
            main_root=main_root,
            root=Path(args.root),
            name=args.name,
            branch=args.branch,
            base=args.base,
            sync_assets_enabled=not args.no_assets,
            overwrite=args.overwrite,
            fetch=args.fetch,
        )
    except (OSError, PrepareError) as exc:
        print(f"worktree_prepare: {exc}", file=sys.stderr)
        return 2
    if args.json:
        print(json.dumps(info, ensure_ascii=False))
    else:
        print(f"worktree\t{info['path']}")
        print(f"branch\t{info['branch']}")
        print(f"head\t{info['head']}")
        print(f"created\t{info['created']}")
        print(f"local.properties\t{info['local_properties_copied']}")
        print(f"assets_copied\t{info['assets_copied']}")
        print(
            "export GIT_CONFIG_COUNT=1 GIT_CONFIG_KEY_0=safe.directory "
            "GIT_CONFIG_VALUE_0='*'"
        )
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
