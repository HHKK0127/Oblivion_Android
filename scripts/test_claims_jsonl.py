#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""gen_claims_jsonl.py --check の陽性対照・陰性対照テスト（#361）。

実データの最新性は host test 側の `gen_claims_jsonl.py --check` が検査する。
ここでは build_records を小さな固定レコードに差し替え、--check の判定経路
（一致で 0、壊れたコピーで 2）を高速に検査する。
`python3 scripts/test_claims_jsonl.py` と `pytest` の両方で動く。
"""
import json
import os
import sys
import tempfile
from pathlib import Path

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import gen_claims_jsonl as gen  # noqa: E402

SAMPLE = [{
    "id": "v999-001",
    "source_file": "tmp/re/v999_sample.md",
    "source_line": 10,
    "source_kind": "claims_array",
    "status": "confirmed",
    "statement": "sample claim",
    "targets": ["0x401000"],
    "certainty": ["確定(命令)"],
    "kind": "確定",
    "title": "sample title",
    "tickets": ["#361"],
    "created": "2026-12-27",
}]


def _with_fake_build(fn):
    old = gen.build_records
    gen.build_records = lambda: ([dict(r) for r in SAMPLE], 1)
    try:
        return fn()
    finally:
        gen.build_records = old


def _write_expected(tmp: Path) -> Path:
    p = tmp / "claims.jsonl"
    p.write_bytes(gen.render([dict(r) for r in SAMPLE]))
    return p


def test_matching_copy_exits_zero():
    def run():
        with tempfile.TemporaryDirectory() as d:
            p = _write_expected(Path(d))
            return gen.main(["--check", "--out", str(p)])
    assert _with_fake_build(run) == 0


def test_tampered_statement_exits_two():
    def run():
        with tempfile.TemporaryDirectory() as d:
            p = _write_expected(Path(d))
            lines = p.read_text(encoding="utf-8").splitlines()
            rec = json.loads(lines[0])
            rec["statement"] += " (tampered)"
            lines[0] = json.dumps(rec, ensure_ascii=False, sort_keys=True, separators=(",", ":"))
            p.write_text("\n".join(lines) + "\n", encoding="utf-8")
            return gen.main(["--check", "--out", str(p)])
    assert _with_fake_build(run) == 2


def test_truncated_copy_exits_two():
    def run():
        with tempfile.TemporaryDirectory() as d:
            p = _write_expected(Path(d))
            lines = p.read_text(encoding="utf-8").splitlines()
            p.write_text("\n".join(lines[:-1]) + "\n", encoding="utf-8")
            return gen.main(["--check", "--out", str(p)])
    assert _with_fake_build(run) == 2


def test_malformed_json_copy_exits_two():
    def run():
        with tempfile.TemporaryDirectory() as d:
            p = _write_expected(Path(d))
            p.write_text("{broken\n", encoding="utf-8")
            return gen.main(["--check", "--out", str(p)])
    assert _with_fake_build(run) == 2


def main():
    tests = [
        ("matching_copy_exits_zero", test_matching_copy_exits_zero),
        ("tampered_statement_exits_two", test_tampered_statement_exits_two),
        ("truncated_copy_exits_two", test_truncated_copy_exits_two),
        ("malformed_json_copy_exits_two", test_malformed_json_copy_exits_two),
    ]
    ok = True
    for name, fn in tests:
        try:
            fn()
            print("PASS %s" % name)
        except Exception as exc:  # noqa: BLE001 - standalone runner reports all
            ok = False
            print("FAIL %s: %s" % (name, exc))
    print("CLAIMS JSONL NEGATIVE CONTROLS: %s" % ("ALL PASS" if ok else "FAILED"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
