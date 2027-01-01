#!/usr/bin/env python3
"""Positive/negative controls for scripts/ci_watch.py (no real gh calls)."""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(ROOT / "scripts"))
import ci_watch  # noqa: E402


def check(label: str, ok: bool, detail: str, fails: int) -> int:
    print(("PASS" if ok else "FAIL"), label, detail)
    return fails + (0 if ok else 1)


class FakeClock:
    def __init__(self) -> None:
        self.now = 0.0

    def monotonic(self) -> float:
        return self.now

    def sleep(self, seconds: float) -> None:
        self.now += seconds


def main() -> int:
    fails = 0
    names = {"android.yml": "Android CI", "real-data-gates.yml": "Real-data gates"}

    runs = [
        {"databaseId": 10, "workflowName": "Android CI", "status": "completed", "conclusion": "failure", "headSha": "old"},
        {"databaseId": 20, "workflowName": "Android CI", "status": "completed", "conclusion": "success", "headSha": "head1"},
        {"databaseId": 19, "workflowName": "Android CI", "status": "completed", "conclusion": "failure", "headSha": "head1"},
        {"databaseId": 21, "workflowName": "Real-data gates", "status": "in_progress", "conclusion": "", "headSha": "head1"},
    ]
    selected = ci_watch.evaluate_runs(runs, "head1", names)
    ok = (
        selected["android.yml"]["databaseId"] == 20
        and selected["real-data-gates.yml"]["databaseId"] == 21
    )
    fails = check("select_newest_matching_head", ok, str({k: v["databaseId"] for k, v in selected.items()}), fails)

    clock = FakeClock()
    state: list[dict] = []
    dispatched: list[str] = []

    def list_runs_dispatch() -> list[dict]:
        return list(state)

    def dispatch(name: str) -> None:
        dispatched.append(name)
        if name == "android.yml":
            state.append({"databaseId": 1, "workflowName": "Android CI", "status": "completed", "conclusion": "success", "headSha": "h"})
        else:
            state.append({"databaseId": 2, "workflowName": "Real-data gates", "status": "completed", "conclusion": "success", "headSha": "h"})

    messages: list[str] = []
    code, latest = ci_watch.wait_for_ci(
        "topic",
        "h",
        names,
        list_runs_dispatch,
        dispatch,
        dispatch=True,
        timeout=100,
        interval=10,
        sleep=clock.sleep,
        clock=clock.monotonic,
        out=messages.append,
    )
    ok = code == 0 and sorted(dispatched) == ["android.yml", "real-data-gates.yml"]
    fails = check("dispatch_missing_and_success", ok, f"code={code} dispatched={dispatched}", fails)

    clock = FakeClock()
    failing = [
        {"databaseId": 1, "workflowName": "Android CI", "status": "completed", "conclusion": "success", "headSha": "h"},
        {"databaseId": 2, "workflowName": "Real-data gates", "status": "completed", "conclusion": "failure", "headSha": "h"},
    ]
    messages = []
    code, _ = ci_watch.wait_for_ci(
        "topic", "h", names, lambda: failing, lambda wf: None,
        dispatch=False, timeout=100, interval=10,
        sleep=clock.sleep, clock=clock.monotonic, out=messages.append,
    )
    ok = code == 1 and any("failure" in m for m in messages)
    fails = check("workflow_failure_exit_one", ok, f"code={code}", fails)

    clock = FakeClock()
    pending = [
        {"databaseId": 1, "workflowName": "Android CI", "status": "in_progress", "conclusion": "", "headSha": "h"},
    ]
    messages = []
    code, _ = ci_watch.wait_for_ci(
        "topic", "h", names, lambda: pending, lambda wf: None,
        dispatch=False, timeout=25, interval=10,
        sleep=clock.sleep, clock=clock.monotonic, out=messages.append,
    )
    ok = code == 2 and any("タイムアウト" in m for m in messages)
    fails = check("timeout_exit_two", ok, f"code={code}", fails)

    clock = FakeClock()
    existing_failed = [
        {"databaseId": 1, "workflowName": "Android CI", "status": "completed", "conclusion": "failure", "headSha": "h"},
        {"databaseId": 2, "workflowName": "Real-data gates", "status": "completed", "conclusion": "success", "headSha": "h"},
    ]
    state_r: list[dict] = list(existing_failed)
    redispatched: list[str] = []

    def list_runs_r() -> list[dict]:
        return list(state_r)

    def dispatch_r(name: str) -> None:
        redispatched.append(name)
        state_r.append(
            {"databaseId": 3, "workflowName": "Android CI", "status": "completed", "conclusion": "success", "headSha": "h"}
        )

    messages = []
    code, latest_r = ci_watch.wait_for_ci(
        "topic", "h", names, list_runs_r, dispatch_r,
        dispatch=True, redispatch=True, timeout=100, interval=10,
        sleep=clock.sleep, clock=clock.monotonic, out=messages.append,
    )
    ok = code == 0 and redispatched == ["android.yml"] and latest_r["android.yml"]["databaseId"] == 3
    fails = check("redispatch_failed_workflow", ok, f"code={code} dispatched={redispatched}", fails)

    def fake_runner(cmd: list[str], cwd: str) -> subprocess.CompletedProcess[str]:
        payload = '[{"name":"Android CI","path":".github/workflows/android.yml"}]'
        return subprocess.CompletedProcess(cmd, 0, payload, "")

    mapping = ci_watch.workflow_name_map("gh", ".", runner=fake_runner)
    ok = mapping == {"android.yml": "Android CI"}
    fails = check("workflow_name_map", ok, str(mapping), fails)

    print("CI WATCH CONTROLS:", "ALL PASS" if fails == 0 else f"{fails} FAIL")
    return 1 if fails else 0


if __name__ == "__main__":
    raise SystemExit(main())
