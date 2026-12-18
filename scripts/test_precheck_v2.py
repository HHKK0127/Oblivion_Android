#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""precheck front-matter v2・値表検査の陰性対照テスト（8 種 + 陽性対照）。

陰性対照: claims target 欠落 / claims target が `-` を空文字にした行 /
hub children 不在 / parent 逆参照不一致 /
split と実体の不一致 (2 種: 非 hub の split=done, hub の split=none) /
値表 claims 範囲不一致 / 値表参照先不在。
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
        "created: 2026-12-18\n"
        "%s\n"
        "body\n" % (idv, idv, kind, extra)
    )


def run_case(tmp, name, files, expect_substr, expect_fail=True, data_dir=None):
    d = os.path.join(tmp, name)
    os.makedirs(d, exist_ok=True)
    paths = []
    for fn, content in files.items():
        p = os.path.join(d, fn)
        with open(p, "w", encoding="utf-8", newline="\n") as f:
            f.write(content)
        paths.append(p)
    msgs = precheck.frontmatter_failures(paths, data_dir=data_dir)
    failed = len(msgs) > 0
    ok = failed == expect_fail and (
        (not expect_fail) or any(expect_substr in m for m in msgs)
    )
    print("%s %-24s failures=%d %s" % (
        "PASS" if ok else "FAIL", name, len(msgs),
        msgs[0] if msgs else "none"))
    if not ok:
        for m in msgs:
            print("    " + m)
    return ok


def main():
    ok = True
    valid_claims = ("split: none\nclaims:\n  - {target: 0x1234, status: hypothesis, text: \"ok\"}\n"
                    "値表: claims.tsv#1-1, targets.tsv\n")
    with tempfile.TemporaryDirectory(prefix="fm_v2_test_") as tmp:
        ok &= run_case(tmp, "positive_valid", {
            "v900_ok.md": fm("v900", extra=valid_claims),
        }, "", expect_fail=False)
        ok &= run_case(tmp, "positive_hub_child", {
            "v901_hub.md": fm("v901", kind="hub", extra="split: done\nchildren: [v902]\nclaims: []\n"),
            "v902_child.md": fm("v902", extra="split: none\nparent: v901\nclaims: []\n"),
        }, "", expect_fail=False)
        ok &= run_case(tmp, "positive_dash_target", {
            "v911_ok.md": fm("v911", extra="split: none\nclaims:\n  - {target: -, status: hypothesis, text: \"backfill\"}\n値表: claims.tsv#1-1, targets.tsv\n"),
        }, "", expect_fail=False)
        ok &= run_case(tmp, "neg_claims_target_missing", {
            "v903_bad.md": fm("v903", extra="split: none\nclaims:\n  - {status: hypothesis, text: \"x\"}\n"),
        }, "target")
        ok &= run_case(tmp, "neg_claims_target_dash_empty", {
            "v912_bad.md": fm("v912", extra="split: none\nclaims:\n  - {target: , status: hypothesis, text: \"backfill\"}\n"),
        }, "target")
        ok &= run_case(tmp, "neg_hub_child_missing", {
            "v904_hub.md": fm("v904", kind="hub", extra="split: done\nchildren: [v905]\nclaims: []\n"),
        }, "children が実在しない")
        ok &= run_case(tmp, "neg_parent_reverse", {
            "v905_hub.md": fm("v905", kind="hub", extra="split: done\nchildren: [v907]\nclaims: []\n"),
            "v907_child.md": fm("v907", extra="split: none\nparent: v905\nclaims: []\n"),
            "v906_orphan.md": fm("v906", extra="split: none\nparent: v905\nclaims: []\n"),
        }, "parent 逆参照")
        ok &= run_case(tmp, "neg_split_done_nonhub", {
            "v908_bad.md": fm("v908", extra="split: done\nclaims: []\n"),
        }, "split と実体の不一致")
        ok &= run_case(tmp, "neg_hub_split_none", {
            "v909_hub.md": fm("v909", kind="hub", extra="split: none\nchildren: [v910]\nclaims: []\n"),
            "v910_child.md": fm("v910", extra="split: none\nparent: v909\nclaims: []\n"),
        }, "split と実体の不一致")
        ok &= run_case(tmp, "neg_value_table_range", {
            "v913_bad.md": fm("v913", extra="split: none\nclaims:\n  - {target: 0x1, status: hypothesis, text: \"x\"}\n値表: claims.tsv#1-2, targets.tsv\n"),
        }, "claims 範囲不一致")
        empty_data = os.path.join(tmp, "empty_data")
        os.makedirs(empty_data, exist_ok=True)
        ok &= run_case(tmp, "neg_value_table_missing", {
            "v914_bad.md": fm("v914", extra="split: none\nclaims:\n  - {target: 0x1, status: hypothesis, text: \"x\"}\n値表: claims.tsv#1-1, targets.tsv, missing_table.tsv\n"),
        }, "参照先が不存在", data_dir=empty_data)
    print("V2 NEGATIVE CONTROLS: %s" % ("ALL PASS" if ok else "FAILED"))
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
