#!/usr/bin/env python3
"""Generate the derived AI-readable JSONL claim log from the RE corpus.

The Markdown corpus under tmp/re/ stays canonical (immutable evidence).  This
script projects each front-matter claim into one JSON object per line so an
agent can search, quote and filter without parsing prose.  Files that carry a
`claims:` list yield one record per list element; legacy files that only carry
the scalar `claim:` yield one aggregate record (`source_kind=claim_scalar`).

Usage:
  python3 scripts/gen_claims_jsonl.py
  python3 scripts/gen_claims_jsonl.py --check
  python3 scripts/gen_claims_jsonl.py --out /tmp/opencode/claims.jsonl --dry-run
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPTS = ROOT / "scripts"
if str(SCRIPTS) not in sys.path:
    sys.path.insert(0, str(SCRIPTS))

import gen_data_tsv  # noqa: E402
import precheck  # noqa: E402

DEFAULT_OUT = ROOT / "knowledge" / "re" / "claims.jsonl"
TICKET_RE = re.compile(r"#[0-9]+")


class JsonlError(RuntimeError):
    pass


def _tickets(*texts: str) -> list[str]:
    found: list[str] = []
    for text in texts:
        for m in TICKET_RE.findall(text or ""):
            if m not in found:
                found.append(m)
    return found


def _split_field(raw: str) -> list[str]:
    return [x.strip() for x in (raw or "").split(",") if x.strip()]


def _parse_frontmatter(path: Path) -> tuple[dict[str, str], list[tuple[int, str]], int | None]:
    """Return (kv, [(lineno, claim_line), ...], scalar_claim_lineno)."""
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    kv: dict[str, str] = {}
    claim_lines: list[tuple[int, str]] = []
    scalar_claim_line: int | None = None
    in_claims = False
    for lineno, line in enumerate(lines, 1):
        if not line.strip():
            break
        if line.startswith("  - "):
            if not in_claims:
                raise JsonlError(f"claim outside claims block: {path}:{lineno}")
            claim_lines.append((lineno, line))
            continue
        if line.startswith("値表:"):
            in_claims = False
            kv["値表"] = line.split(":", 1)[1].strip()
            continue
        in_claims = False
        m = re.match(r"^([a-z_]+):\s?(.*)$", line)
        if not m:
            raise JsonlError(f"bad front-matter line: {path}:{lineno}")
        key, value = m.group(1), m.group(2).strip()
        kv[key] = value
        if key == "claims" and value == "":
            in_claims = True
        if key == "claim":
            scalar_claim_line = lineno
    return kv, claim_lines, scalar_claim_line


def build_records() -> tuple[list[dict], int]:
    paths = precheck.frontmatter_corpus_files()
    if not paths:
        raise JsonlError("no corpus files found")
    cross_fails = precheck.frontmatter_failures(paths, check_value_tables=False)
    if cross_fails:
        raise JsonlError("precheck front-matter failures: " + "; ".join(cross_fails[:3]))

    records: list[dict] = []
    seen_ids: set[str] = set()
    for raw_path in paths:
        path = Path(raw_path)
        fails, meta = precheck.parse_frontmatter_file(str(path))
        if fails or meta is None:
            raise JsonlError(f"front-matter parse failed: {path}: {fails[:2]}")
        file_id = meta["id"]
        rel = os.path.relpath(path, ROOT).replace(os.sep, "/")
        kv, claim_lines, scalar_claim_line = _parse_frontmatter(path)
        kind = kv.get("kind", "")
        title = gen_data_tsv.fold(kv.get("title", ""))
        created = kv.get("created", "")
        certainty = _split_field(kv.get("evidence", ""))
        targets = [
            t for t in _split_field(kv.get("targets", "")) if t.lower() not in ("-", "none")
        ]

        if claim_lines:
            for seq, (lineno, line) in enumerate(claim_lines, 1):
                claim = gen_data_tsv._parse_claim_line(file_id, seq, line)
                target = claim["target"]
                rec = {
                    "id": gen_data_tsv.claim_uid(file_id, seq),
                    "source_file": rel,
                    "source_line": lineno,
                    "source_kind": "claims_array",
                    "status": claim["status"],
                    "statement": claim["text"],
                    "targets": [] if target.lower() in ("", "-", "none") else [target],
                    "certainty": certainty,
                    "kind": kind,
                    "title": title,
                    "tickets": _tickets(title, claim["text"]),
                    "created": created,
                }
                _append(records, seen_ids, rec)
        else:
            statement = gen_data_tsv.fold(kv.get("claim", ""))
            if not statement:
                raise JsonlError(f"neither claims nor claim found: {rel}")
            rec = {
                "id": f"{file_id}-claim",
                "source_file": rel,
                "source_line": scalar_claim_line if scalar_claim_line is not None else 1,
                "source_kind": "claim_scalar",
                "status": kv.get("status", ""),
                "statement": statement,
                "targets": targets,
                "certainty": certainty,
                "kind": kind,
                "title": title,
                "tickets": _tickets(title, statement),
                "created": created,
            }
            _append(records, seen_ids, rec)

    records.sort(key=lambda r: (r["source_file"], r["source_line"], r["id"]))
    return records, len(paths)


def _append(records: list[dict], seen: set[str], rec: dict) -> None:
    required = ("id", "source_file", "source_line", "source_kind", "status",
                "statement", "targets", "certainty", "kind", "title",
                "tickets", "created")
    for key in required:
        if key not in rec:
            raise JsonlError(f"missing required key {key}: {rec.get('id')}")
    if rec["id"] in seen:
        raise JsonlError(f"duplicate id: {rec['id']}")
    if not rec["statement"]:
        raise JsonlError(f"empty statement: {rec['id']}")
    seen.add(rec["id"])
    records.append(rec)


def render(records: list[dict]) -> bytes:
    lines = [
        json.dumps(rec, ensure_ascii=False, sort_keys=True, separators=(",", ":"))
        for rec in records
    ]
    return ("\n".join(lines) + ("\n" if lines else "")).encode("utf-8")


def _write_atomic(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_name(path.name + ".tmp")
    tmp.write_bytes(data)
    os.replace(tmp, path)


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Generate knowledge/re/claims.jsonl")
    ap.add_argument("--out", type=Path, default=DEFAULT_OUT)
    ap.add_argument("--check", action="store_true", help="compare with existing output")
    ap.add_argument("--dry-run", action="store_true", help="print stats without writing")
    args = ap.parse_args(argv)

    try:
        records, files = build_records()
        data = render(records)
    except (JsonlError, OSError) as exc:
        print(f"gen_claims_jsonl: ERROR: {exc}", file=sys.stderr)
        return 2

    digest = hashlib.sha256(data).hexdigest()
    if args.check:
        if not args.out.is_file() or args.out.read_bytes() != data:
            print(f"gen_claims_jsonl: CHECK FAILED: {args.out}", file=sys.stderr)
            return 2
        print(f"gen_claims_jsonl: CHECK OK ({args.out}, records={len(records)}, bytes={len(data)}, sha256={digest})")
        return 0

    if not args.dry_run:
        try:
            _write_atomic(args.out, data)
        except OSError as exc:
            print(f"gen_claims_jsonl: ERROR: {exc}", file=sys.stderr)
            return 2
        where = args.out
    else:
        where = f"dry-run({args.out})"
    print(f"gen_claims_jsonl: wrote {where} files={files} records={len(records)} bytes={len(data)} sha256={digest}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
