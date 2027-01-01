#!/usr/bin/env python3
"""Dispatch and watch GitHub Actions CI for a branch.

Usage:
  python3 scripts/ci_watch.py --branch <branch> [--dispatch]
  python3 scripts/ci_watch.py --branch master --timeout 1800

The helper resolves gh.exe even when it is not on the WSL PATH, matches runs
by headSha (so stale runs from an older push are ignored), and exits 0 only
when every requested workflow completes with conclusion "success".
"""
from __future__ import annotations

import argparse
import json
import os
import shutil
import subprocess
import sys
import time
from pathlib import Path

DEFAULT_WORKFLOWS = ("android.yml", "real-data-gates.yml")
GH_FALLBACKS = (
    "/mnt/c/Users/hiroki.kogarumai/scoop/shims/gh.exe",
    "gh.exe",
)


class GhError(RuntimeError):
    """Raised when a gh command fails or returns invalid JSON."""


def _default_runner(cmd: list[str], cwd: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(cmd, cwd=cwd, capture_output=True, text=True, check=False)


def resolve_gh(explicit: str | None = None) -> str:
    """Locate a usable GitHub CLI executable."""
    if explicit:
        return explicit
    env = os.environ.get("GH_BIN")
    if env and Path(env).exists():
        return env
    found = shutil.which("gh")
    if found:
        return found
    for candidate in GH_FALLBACKS:
        if candidate == "gh.exe" or Path(candidate).exists():
            return candidate
    return "gh"


def git_root(cwd: str) -> str:
    result = _default_runner(
        ["git", "-c", "safe.directory=*", "rev-parse", "--show-toplevel"], cwd
    )
    if result.returncode != 0:
        raise GhError(f"git root を取得できません: {result.stderr.strip()}")
    return result.stdout.strip()


def gh_repo_root(cwd: str) -> str:
    """Return the main checkout root so Windows gh.exe can find .git.

    A linked worktree's .git file contains a POSIX path that Windows git.exe
    cannot open, so gh must run from the main checkout (shared refs make the
    branch visible there too).
    """
    result = _default_runner(
        ["git", "-c", "safe.directory=*", "rev-parse", "--git-common-dir"], cwd
    )
    if result.returncode != 0:
        raise GhError(f"git common dir を取得できません: {result.stderr.strip()}")
    common = Path(result.stdout.strip())
    if not common.is_absolute():
        common = Path(cwd) / common
    return str(common.resolve().parent)


def git_head(cwd: str, branch: str) -> str:
    for ref in (branch, f"origin/{branch}"):
        result = _default_runner(
            ["git", "-c", "safe.directory=*", "rev-parse", "--verify", ref], cwd
        )
        if result.returncode == 0:
            return result.stdout.strip()
    raise GhError(f"branch の commit を解決できません: {branch}")


def run_gh_json(
    gh: str,
    args: list[str],
    cwd: str,
    runner=_default_runner,
) -> object:
    result = runner([gh, *args], cwd)
    if result.returncode != 0:
        raise GhError(f"gh {' '.join(args)} が失敗: {result.stderr.strip()}")
    try:
        return json.loads(result.stdout)
    except json.JSONDecodeError as exc:
        raise GhError(f"gh の JSON 出力が壊れています: {exc}") from exc


def workflow_name_map(gh: str, cwd: str, runner=_default_runner) -> dict[str, str]:
    """Map workflow file basename (e.g. android.yml) to its display name."""
    payload = run_gh_json(
        gh, ["workflow", "list", "--json", "name,path"], cwd, runner=runner
    )
    mapping: dict[str, str] = {}
    if isinstance(payload, list):
        for item in payload:
            path = str(item.get("path", ""))
            name = str(item.get("name", ""))
            if path and name:
                mapping[Path(path).name] = name
    return mapping


def list_branch_runs(
    gh: str, cwd: str, branch: str, runner=_default_runner
) -> list[dict]:
    payload = run_gh_json(
        gh,
        [
            "run",
            "list",
            "--branch",
            branch,
            "--limit",
            "50",
            "--json",
            "databaseId,workflowName,status,conclusion,headSha",
        ],
        cwd,
        runner=runner,
    )
    return payload if isinstance(payload, list) else []


def evaluate_runs(
    runs: list[dict], head_sha: str, workflow_names: dict[str, str]
) -> dict[str, dict | None]:
    """Select the newest run for head_sha for each requested workflow."""
    result: dict[str, dict | None] = {}
    for workflow_file, display_name in workflow_names.items():
        matching = [
            run
            for run in runs
            if run.get("headSha") == head_sha
            and run.get("workflowName") == display_name
        ]
        if matching:
            result[workflow_file] = max(matching, key=lambda r: int(r.get("databaseId", 0)))
        else:
            result[workflow_file] = None
    return result


def wait_for_ci(
    branch: str,
    head_sha: str,
    workflow_names: dict[str, str],
    list_runs,
    dispatch_workflow,
    *,
    dispatch: bool = False,
    redispatch: bool = False,
    timeout: float = 2700.0,
    interval: float = 20.0,
    sleep=time.sleep,
    clock=time.monotonic,
    out=print,
) -> tuple[int, dict[str, dict | None]]:
    """Poll until all workflows finish; return (exit_code, latest_runs)."""
    deadline = clock() + timeout
    dispatched = False
    await_new: dict[str, object] = {}
    last_line: dict[str, str] = {}
    latest: dict[str, dict | None] = {}
    while True:
        try:
            runs = list_runs()
            latest = evaluate_runs(runs, head_sha, workflow_names)
            if dispatch and not dispatched:
                missing = [wf for wf, run in latest.items() if run is None]
                if redispatch:
                    missing += [
                        wf
                        for wf, run in latest.items()
                        if run is not None
                        and run.get("status") == "completed"
                        and run.get("conclusion") != "success"
                    ]
                if missing:
                    for workflow_file in missing:
                        previous = latest.get(workflow_file)
                        await_new[workflow_file] = (
                            previous.get("databaseId") if previous else None
                        )
                        dispatch_workflow(workflow_file)
                    out(f"dispatch: {', '.join(missing)} (branch={branch})")
                dispatched = True
            for workflow_file in list(await_new):
                current = latest.get(workflow_file)
                current_id = current.get("databaseId") if current else None
                if current_id is not None and current_id != await_new[workflow_file]:
                    del await_new[workflow_file]
        except GhError as exc:
            out(f"待機中 (gh 一時エラー): {exc}")
            if clock() >= deadline:
                return 2, latest
            sleep(interval)
            continue

        for workflow_file, run in latest.items():
            label = workflow_names.get(workflow_file, workflow_file)
            if run is None:
                line = f"{label}: run 待ち"
            else:
                line = (
                    f"{label}: {run.get('status', '?')} "
                    f"{run.get('conclusion') or ''} id={run.get('databaseId')}"
                )
            if last_line.get(workflow_file) != line:
                out(line)
                last_line[workflow_file] = line

        if not await_new and all(
            run is not None and run.get("status") == "completed"
            for run in latest.values()
        ):
            failed = [
                wf for wf, run in latest.items() if run.get("conclusion") != "success"
            ]
            return (1 if failed else 0), latest

        if clock() >= deadline:
            out(f"タイムアウト ({timeout:.0f}s): branch={branch} head={head_sha[:8]}")
            return 2, latest
        sleep(interval)


def build_parser() -> argparse.ArgumentParser:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--branch", help="対象 branch（省略時は現在の branch）")
    parser.add_argument("--dispatch", action="store_true", help="run が無い workflow を起動する")
    parser.add_argument(
        "--redispatch",
        action="store_true",
        help="既存 run が completed で success 以外なら新しい run を起動する（--dispatch と併用）",
    )
    parser.add_argument("--timeout", type=float, default=2700.0)
    parser.add_argument("--interval", type=float, default=20.0)
    parser.add_argument("--gh", help="gh 実行ファイルのパス")
    parser.add_argument("--workflow", action="append", help="workflow ファイル名（複数可）")
    parser.add_argument("--json", action="store_true", help="最終結果を JSON で出力")
    return parser


def main(argv: list[str] | None = None) -> int:
    args = build_parser().parse_args(argv)
    try:
        cwd = git_root(os.getcwd())
        gh_cwd = gh_repo_root(cwd)
    except GhError as exc:
        print(f"ci_watch: {exc}", file=sys.stderr)
        return 2
    branch = args.branch
    if not branch:
        result = _default_runner(
            ["git", "-c", "safe.directory=*", "rev-parse", "--abbrev-ref", "HEAD"],
            cwd,
        )
        if result.returncode != 0:
            print("ci_watch: 現在の branch を取得できません", file=sys.stderr)
            return 2
        branch = result.stdout.strip()
    try:
        head_sha = git_head(cwd, branch)
    except GhError as exc:
        print(f"ci_watch: {exc}", file=sys.stderr)
        return 2

    gh = resolve_gh(args.gh)
    workflows = tuple(args.workflow) if args.workflow else DEFAULT_WORKFLOWS
    try:
        names = workflow_name_map(gh, gh_cwd)
    except GhError as exc:
        print(f"ci_watch: {exc}", file=sys.stderr)
        return 2
    missing = [wf for wf in workflows if wf not in names]
    if missing:
        print(f"ci_watch: workflow が見つかりません: {', '.join(missing)}", file=sys.stderr)
        return 2
    selected = {wf: names[wf] for wf in workflows}

    def dispatch_workflow(workflow_file: str) -> None:
        result = _default_runner(
            [gh, "workflow", "run", workflow_file, "--ref", branch], gh_cwd
        )
        if result.returncode != 0:
            raise GhError(
                f"gh workflow run {workflow_file} が失敗: {result.stderr.strip()}"
            )

    def list_runs() -> list[dict]:
        return list_branch_runs(gh, gh_cwd, branch)

    code, latest = wait_for_ci(
        branch,
        head_sha,
        selected,
        list_runs,
        dispatch_workflow,
        dispatch=args.dispatch,
        redispatch=args.redispatch,
        timeout=args.timeout,
        interval=args.interval,
    )
    if args.json:
        print(json.dumps({"branch": branch, "headSha": head_sha, "runs": latest}, ensure_ascii=False))
    return code


if __name__ == "__main__":
    raise SystemExit(main())
