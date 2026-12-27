#!/usr/bin/env python3
# -*- coding: utf-8 -*-
"""OBNG re/symbols/xobse.csv と named_funcs.txt の比較集計（#358 / #360 の証拠）。

入力ファイルはリポジトリ外でもよい。--out で JSON を書き、--check で
既存 JSON と再計算結果の完全一致を検査する（証拠 doc の数値の drift 防止）。
"""
import argparse
import collections
import csv
import hashlib
import json
import sys
from pathlib import Path
from typing import Any


def _sha256(path: Path) -> str:
    return hashlib.sha256(path.read_bytes()).hexdigest()


def _norm_addr(value: str) -> str:
    value = value.strip().lower()
    return value[2:] if value.startswith("0x") else value


def _load_named_funcs(path: Path) -> dict[str, str]:
    out: dict[str, str] = {}
    with path.open(encoding="utf-8") as fh:
        for line in fh:
            line = line.rstrip("\n")
            if not line:
                continue
            addr, name = line.split(",", 1)
            out[addr.lower()] = name
    return out


def _load_vtable_index(path: Path) -> tuple[set[str], set[str], set[str]]:
    vtable: set[str] = set()
    col: set[str] = set()
    typedesc: set[str] = set()
    with path.open(encoding="utf-8") as fh:
        for line in fh:
            if line.startswith("#") or not line.strip():
                continue
            cols = line.rstrip("\n").split("\t")
            if len(cols) > 3:
                vtable.add(_norm_addr(cols[3]))
            if len(cols) > 6:
                col.add(_norm_addr(cols[6]))
            if len(cols) > 7:
                typedesc.add(_norm_addr(cols[7]))
    return vtable, col, typedesc


def build_stats(obng_path: Path, named_funcs_path: Path, vtable_index_path: Path | None) -> dict[str, Any]:
    with obng_path.open(encoding="utf-8-sig", newline="") as fh:
        rows = list(csv.DictReader(fh))
    nf = _load_named_funcs(named_funcs_path)

    addr = [_norm_addr(r["address"]) for r in rows]
    by_addr: dict[str, list[dict]] = collections.defaultdict(list)
    for r in rows:
        by_addr[_norm_addr(r["address"])].append(r)

    kinds = collections.Counter(r["kind"] for r in rows)
    kind_unique = {k: len({_norm_addr(r["address"]) for r in rows if r["kind"] == k}) for k in kinds}
    confidence = collections.Counter(r["confidence"] for r in rows)
    matched_rows = [r for r in rows if _norm_addr(r["address"]) in nf]
    matched_unique = {_norm_addr(r["address"]) for r in matched_rows}
    func_rows = [r for r in matched_rows if r["kind"] == "function"]
    func_unique: dict[str, set[str]] = collections.defaultdict(set)
    for r in func_rows:
        func_unique[r["confidence"]].add(_norm_addr(r["address"]))
    named_set = func_unique.get("named", set())
    inferred_set = func_unique.get("inferred", set())
    conflicts = []
    for r in matched_rows:
        addr_key = _norm_addr(r["address"])
        if addr_key in nf and not nf[addr_key].startswith("FUN_"):
            conflicts.append({"address": r["address"], "name": r["name"], "kind": r["kind"],
                              "confidence": r["confidence"], "existing": nf[addr_key]})
    unmatched_func_rows = [r for r in rows if r["kind"] == "function" and _norm_addr(r["address"]) not in nf]
    unmatched_func = [{"address": r["address"], "name": r["name"], "confidence": r["confidence"],
                       "source": r["source"]} for r in unmatched_func_rows]
    existing_nonfun = sum(1 for v in nf.values() if not v.startswith("FUN_"))

    stats: dict[str, Any] = {
        "inputs": {
            "obng_csv_sha256": _sha256(obng_path),
            "named_funcs_sha256": _sha256(named_funcs_path),
        },
        "obng": {
            "rows": len(rows),
            "unique_addresses": len(by_addr),
            "duplicate_extra_rows": len(rows) - len(by_addr),
            "duplicate_addresses": sum(1 for v in by_addr.values() if len(v) > 1),
            "unique_names": len({r["name"] for r in rows}),
            "kinds_rows": dict(sorted(kinds.items())),
            "kinds_unique_addresses": dict(sorted(kind_unique.items())),
            "confidence_rows": dict(sorted(confidence.items())),
            "conflict1_rows": sum(1 for r in rows if r["conflict"] == "1"),
            "conflict1_rows_by_kind": dict(sorted(collections.Counter(r["kind"] for r in rows if r["conflict"] == "1").items())),
            "xobse_commits": sorted({r["xobse_commit"] for r in rows}),
        },
        "named_funcs": {"rows": len(nf), "non_fun_names": existing_nonfun},
        "match": {
            "rows": len(matched_rows),
            "unique_addresses": len(matched_unique),
            "coverage_named_funcs_pct": round(100 * len(matched_unique) / len(nf), 2) if nf else 0.0,
            "coverage_obng_unique_pct": round(100 * len(matched_unique) / len(by_addr), 2) if by_addr else 0.0,
            "by_kind_rows": dict(sorted(collections.Counter(r["kind"] for r in matched_rows).items())),
            "by_kind_unique": {k: len({_norm_addr(r["address"]) for r in matched_rows if r["kind"] == k})
                               for k in sorted({r["kind"] for r in matched_rows})},
            "function_rows": len(func_rows),
            "function_unique": len(named_set | inferred_set),
            "function_unique_named": len(named_set),
            "function_unique_inferred": len(inferred_set),
            "function_unique_both": len(named_set & inferred_set),
            "existing_nonfun_conflicts": conflicts,
            "unmatched_function_unique": len(unmatched_func),
            "unmatched_functions": unmatched_func,
        },
    }
    if vtable_index_path is not None:
        vtable, col, td = _load_vtable_index(vtable_index_path)
        vt_set = vtable | col | td
        stats["inputs"]["vtable_index_sha256"] = _sha256(vtable_index_path)
        stats["vtable_index"] = {
            "rows": len(vtable),
            "vtable_match": len({_norm_addr(r["address"]) for r in rows if r["kind"] == "vtable"} & vtable),
            "vtable_total": len({_norm_addr(r["address"]) for r in rows if r["kind"] == "vtable"}),
            "rtti_type_descriptor_match": len({_norm_addr(r["address"]) for r in rows if r["kind"] == "rtti_type_descriptor"} & vt_set),
            "rtti_type_descriptor_total": len({_norm_addr(r["address"]) for r in rows if r["kind"] == "rtti_type_descriptor"}),
            "ni_rtti_match": len({_norm_addr(r["address"]) for r in rows if r["kind"] == "ni_rtti"} & vt_set),
        }
    return stats


def main() -> int:
    ap = argparse.ArgumentParser(description=__doc__)
    ap.add_argument("--obng", type=Path, required=True, help="OBNG re/symbols/xobse.csv")
    ap.add_argument("--named-funcs", type=Path, required=True, help="tmp/re/cache/named_funcs.txt")
    ap.add_argument("--vtable-index", type=Path, default=None, help="tmp/re/cache/vtable_index.tsv")
    ap.add_argument("--out", type=Path, default=None)
    ap.add_argument("--check", type=Path, default=None)
    args = ap.parse_args()
    stats = build_stats(args.obng, args.named_funcs, args.vtable_index)
    data = json.dumps(stats, ensure_ascii=False, sort_keys=True, indent=2) + "\n"
    if args.check is not None:
        try:
            existing = args.check.read_text(encoding="utf-8")
        except OSError as exc:
            print(f"obng_xobse_stats: cannot read {args.check}: {exc}", file=sys.stderr)
            return 2
        if existing != data:
            print(f"obng_xobse_stats: CHECK FAILED: {args.check}", file=sys.stderr)
            return 1
        print(f"obng_xobse_stats: CHECK OK ({args.check})")
        return 0
    if args.out is None:
        print("obng_xobse_stats: --out or --check is required", file=sys.stderr)
        return 2
    args.out.write_text(data, encoding="utf-8")
    print(f"obng_xobse_stats: wrote {args.out}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
