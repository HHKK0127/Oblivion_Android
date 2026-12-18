#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""precheck front-matter 検査の陰性対照テスト。

緑（正常系）だけでなく、わざと壊した検体 4 種（欠落・id 不一致・未知キー・
重複 id）で非ゼロ（失敗メッセージあり）になることを確認する。
kind 不正も追加の陰性対照として確認する。
"""
import os
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path:
    sys.path.insert(0, HERE)
import precheck  # noqa: E402


def fm(idv, kind="確定", extra=""):
    return (
        "id: %s\n"
        "title: test %s\n"
        "claim: test claim\n"
        "status: confirmed\n"
        "kind: %s\n"
        "targets: none\n"
        "evidence: 本文参照\n"
        "%s"
        "created: 2026-12-18\n\n"
        "body\n" % (idv, idv, kind, extra)
    )


def run_case(tmp, name, files, expect_substr, expect_fail=True):
    d = os.path.join(tmp, name)
    os.makedirs(d, exist_ok=True)
    paths = []
    for fn, content in files.items():
        p = os.path.join(d, fn)
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write(content)
        paths.append(p)
    msgs = precheck.frontmatter_failures(paths)
    failed = len(msgs) > 0
    ok = failed == expect_fail and (
        (not expect_fail) or any(expect_substr in m for m in msgs)
    )
    print("%s %-22s failures=%d %s" % (
        "PASS" if ok else "FAIL", name, len(msgs),
        msgs[0] if msgs else "none"))
    if not ok:
        for m in msgs:
            print("    " + m)
    return ok


def main():
    ok = True
    with tempfile.TemporaryDirectory(prefix="fm_test_") as tmp:
        ok &= run_case(tmp, "positive_valid", {
            "v901_demo.md": fm("v901"),
            "x001_demo.md": fm("x001", kind="legacy"),
        }, "", expect_fail=False)
        ok &= run_case(tmp, "neg_missing", {
            "v902_nofm.md": "no front-matter\n",
        }, "front-matter 欠落")
        ok &= run_case(tmp, "neg_id_mismatch", {
            "v903_wrong.md": fm("v999"),
        }, "id とファイル名が不一致")
        ok &= run_case(tmp, "neg_unknown_key", {
            "v904_unknown.md": fm("v904", extra="foo: bar\n"),
        }, "未知キー")
        ok &= run_case(tmp, "neg_duplicate_id", {
            "v905_a.md": fm("v905"),
            "v905_b.md": fm("v905"),
        }, "重複 id")
        ok &= run_case(tmp, "neg_kind_invalid", {
            "v906_badkind.md": fm("v906", kind="unknown"),
        }, "kind が既知 6 値以外")
    print("FRONTMATTER NEGATIVE CONTROLS: %s" % ("ALL PASS" if ok else "FAILED"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
