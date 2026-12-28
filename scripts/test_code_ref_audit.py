#!/usr/bin/env python3
"""Audit code target references against docs/data/claims.tsv (E / §2b).

Scope (裁定 21):
  - gate: kind == 'addr:code' and path category == 'main'
  - info: everything else (addr:comment, formid:*, localization, third_party,
          tests)
Matching normalization: lowercase, strip 0x for comparison only, zero-pad
hex targets to 8 digits. Output keeps original target text.
"""
from __future__ import annotations

import argparse
import csv
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
CODE_TARGETS = ROOT / "tmp" / "re" / "v1001_code_targets.tsv"
CLAIMS = ROOT / "docs" / "data" / "claims.tsv"
AUDIT = ROOT / "tmp" / "re" / "v1003_code_ref_audit.tsv"
SAMPLE = ROOT / "tmp" / "re" / "v1003_unmatched_sample.tsv"
ALLOWLIST = ROOT / "scripts" / "data" / "code_ref_allowlist.txt"
AUDIT_HEADER = ["path", "line", "target", "status", "claim_uid", "scope"]
STATUS_PRIORITY = {"refuted": 0, "confirmed": 1, "hypothesis": 2}
GATE_UNMATCHED_LIMIT = 0.60
SAMPLE_CATEGORIES = {"住所が実在しない", "コーパス未収載", "抽出ノイズ"}


def norm_key(target: str) -> str:
    t = target.strip().lower()
    if t.startswith("0x"):
        t = t[2:]
    if re.fullmatch(r"[0-9a-f]+", t) and len(t) <= 8:
        t = t.zfill(8)
    return t


def path_category(path: str) -> str:
    p = path.replace("\\", "/")
    parts = [x.lower() for x in p.split("/")]
    if "localization" in parts or "localization" in p.lower():
        return "localization"
    if "third_party" in parts:
        return "third_party"
    if "tests" in parts or "test" in parts or p.startswith("tools/host_tests/"):
        return "tests"
    return "main"


def scope_for(kind: str, path: str) -> str:
    if kind == "addr:code" and path_category(path) == "main":
        return "gate"
    return "info"


def load_claims(path: Path) -> dict[str, list[dict]]:
    idx: dict[str, list[dict]] = {}
    with open(path, encoding="utf-8", newline="") as fh:
        for row in csv.DictReader(fh, delimiter="\t"):
            if row["target"] == "-":
                continue
            idx.setdefault(norm_key(row["target"]), []).append(row)
    return idx


def load_code(path: Path) -> list[dict]:
    with open(path, encoding="utf-8", newline="") as fh:
        return list(csv.DictReader(fh, delimiter="\t"))


def build_audit(code_rows: list[dict], claims_idx: dict[str, list[dict]]) -> list[list[str]]:
    out: list[list[str]] = []
    for row in code_rows:
        matches = claims_idx.get(norm_key(row["target"]), [])
        if matches:
            matches = sorted(
                matches,
                key=lambda m: (STATUS_PRIORITY.get(m["status"], 9), m["claim_uid"]),
            )
            chosen = matches[0]
            status = chosen["status"]
            claim_uid = chosen["claim_uid"]
        else:
            status = "unmatched"
            claim_uid = "-"
        out.append([
            row["path"], row["line"], row["target"], status, claim_uid,
            scope_for(row["kind"], row["path"]),
        ])
    return out


def audit_bytes(rows: list[list[str]]) -> bytes:
    lines = ["\t".join(AUDIT_HEADER)]
    for row in rows:
        cells = []
        for cell in row:
            s = str(cell)
            if any(c in s for c in ("\t", "\r", "\n")):
                raise ValueError(f"control character in audit cell: {s!r}")
            cells.append(s)
        lines.append("\t".join(cells))
    return ("\n".join(lines) + "\n").encode("utf-8")


def load_allowlist(path: Path) -> tuple[dict[str, str], list[str]]:
    errors: list[str] = []
    entries: dict[str, str] = {}
    if not path.is_file():
        return {}, [f"allowlist not found: {path}"]
    for lineno, raw in enumerate(path.read_text(encoding="utf-8").splitlines(), 1):
        line = raw.strip()
        if not line or line.startswith("#"):
            continue
        if "\t" not in line:
            errors.append(f"allowlist:{lineno}: TAB-separated target<TAB>reason required")
            continue
        target, reason = line.split("\t", 1)
        target, reason = target.strip(), reason.strip()
        if not target or not reason:
            errors.append(f"allowlist:{lineno}: target and reason are required")
            continue
        key = norm_key(target)
        if key in entries:
            errors.append(f"allowlist:{lineno}: duplicate target key: {target}")
            continue
        entries[key] = reason
    return entries, errors


def summarize(rows: list[list[str]], code_rows: list[dict]) -> dict:
    status_by_scope: dict[str, dict[str, int]] = {}
    for row, code in zip(rows, code_rows):
        scope = row[5]
        d = status_by_scope.setdefault(scope, {})
        d[row[3]] = d.get(row[3], 0) + 1
    gate = status_by_scope.get("gate", {})
    gate_total = sum(gate.values())
    gate_unmatched = gate.get("unmatched", 0)
    all_addr_code = []
    for row, code in zip(rows, code_rows):
        if code["kind"] == "addr:code":
            all_addr_code.append(row)
    ac_unmatched = sum(1 for r in all_addr_code if r[3] == "unmatched")
    refuted = [r for r in rows if r[3] == "refuted"]
    hypothesis = [r for r in rows if r[3] == "hypothesis"]
    return {
        "rows": len(rows),
        "status_by_scope": status_by_scope,
        "gate_total": gate_total,
        "gate_unmatched": gate_unmatched,
        "gate_unmatched_rate": (gate_unmatched / gate_total) if gate_total else 0.0,
        "addr_code_total": len(all_addr_code),
        "addr_code_unmatched": ac_unmatched,
        "addr_code_unmatched_rate": (ac_unmatched / len(all_addr_code)) if all_addr_code else 0.0,
        "refuted": refuted,
        "hypothesis_rows": len(hypothesis),
        "unverifiable_rows": sum(1 for r in hypothesis if r[2] != "-"),
    }


def check_sample_file(path: Path, gate_status: dict[tuple[str, str, str], str]) -> list[str]:
    errors: list[str] = []
    if not path.is_file():
        return [f"unmatched sample not found: {path}"]
    with open(path, encoding="utf-8", newline="") as fh:
        rows = list(csv.DictReader(fh, delimiter="\t"))
    if len(rows) != 20:
        errors.append(f"unmatched sample expected 20 rows, got {len(rows)}")
    counts: dict[str, int] = {}
    for i, r in enumerate(rows, 2):
        cat = r.get("category", "")
        if cat not in SAMPLE_CATEGORIES:
            errors.append(f"sample:{i}: bad category: {cat}")
        counts[cat] = counts.get(cat, 0) + 1
        key = (r.get("path", ""), r.get("line", ""), r.get("target", ""))
        status = gate_status.get(key)
        if status is None:
            errors.append(f"sample:{i}: not a gate row: {key}")
        elif cat in ("抽出ノイズ", "住所が実在しない") and status != "unmatched":
            # "コーパス未収載" rows may become matched after claims are added;
            # noise and non-existent-address rows must stay unmatched.
            errors.append(f"sample:{i}: {cat} row unexpectedly matched: {key}")
    return errors


def main(argv=None) -> int:
    ap = argparse.ArgumentParser()
    ap.add_argument("--code", type=Path, default=CODE_TARGETS)
    ap.add_argument("--claims", type=Path, default=CLAIMS)
    ap.add_argument("--audit", type=Path, default=AUDIT)
    ap.add_argument("--allowlist", type=Path, default=ALLOWLIST)
    ap.add_argument("--sample", type=Path, default=SAMPLE)
    ap.add_argument("--write-audit", action="store_true")
    ap.add_argument("--skip-file-checks", action="store_true")
    args = ap.parse_args(argv)

    errors: list[str] = []
    try:
        code_rows = load_code(args.code)
        claims_idx = load_claims(args.claims)
        rows = build_audit(code_rows, claims_idx)
        data = audit_bytes(rows)
    except Exception as exc:
        print(f"FAIL code_ref_audit: {exc}", file=sys.stderr)
        return 1

    if args.write_audit:
        args.audit.parent.mkdir(parents=True, exist_ok=True)
        args.audit.write_bytes(data)
        print(f"WROTE {args.audit} rows={len(rows)}")

    if not args.skip_file_checks and not args.write_audit:
        if not args.audit.is_file():
            errors.append(f"audit file missing: {args.audit}")
        elif args.audit.read_bytes() != data:
            errors.append(f"audit file differs from current inputs: {args.audit}")
        if args.claims == CLAIMS and args.audit == AUDIT:
            gate_status = {
                (r[0], r[1], r[2]): r[3] for r in rows if r[5] == "gate"
            }
            errors.extend(check_sample_file(args.sample, gate_status))

    summary = summarize(rows, code_rows)
    if len(rows) != 31894:
        errors.append(f"audit rows expected 31894, got {len(rows)}")
    if summary["gate_total"] == 0:
        errors.append("no gate rows")
    if summary["gate_unmatched_rate"] > GATE_UNMATCHED_LIMIT:
        errors.append(
            f"gate unmatched {summary['gate_unmatched']}/{summary['gate_total']} "
            f"= {summary['gate_unmatched_rate']:.2%} > {GATE_UNMATCHED_LIMIT:.0%}"
        )

    allow, allow_errors = load_allowlist(args.allowlist)
    errors.extend(allow_errors)
    refuted_unallowed = []
    for row in summary["refuted"]:
        key = norm_key(row[2])
        if key not in allow:
            refuted_unallowed.append(row)
            errors.append(
                f"refuted dependency not allowlisted: {row[0]}:{row[1]} "
                f"target={row[2]} claim_uid={row[4]} scope={row[5]}"
            )

    print(
        f"audit rows={summary['rows']} gate_total={summary['gate_total']} "
        f"gate_unmatched={summary['gate_unmatched']} ({summary['gate_unmatched_rate']:.2%}) "
        f"addr_code_total={summary['addr_code_total']} "
        f"addr_code_unmatched={summary['addr_code_unmatched']} "
        f"({summary['addr_code_unmatched_rate']:.2%})"
    )
    print(
        f"status_by_scope={summary['status_by_scope']} "
        f"unverifiable_rows={summary['unverifiable_rows']} "
        f"refuted_rows={len(summary['refuted'])} "
        f"refuted_unallowed={len(refuted_unallowed)}"
    )
    for row in summary["refuted"]:
        print(
            f"refuted: {row[0]}:{row[1]} target={row[2]} claim_uid={row[4]} scope={row[5]}"
        )
    if errors:
        for e in errors:
            print("FAIL: " + e, file=sys.stderr)
        print("CODE REF AUDIT: FAIL", file=sys.stderr)
        return 1
    print("CODE REF AUDIT: ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
