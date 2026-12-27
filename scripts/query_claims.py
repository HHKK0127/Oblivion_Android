#!/usr/bin/env python3
"""Query the derived JSONL claim index (knowledge/<topic>/claims.jsonl).

knowledge/ is a derived index of tmp/re/*.md front-matter; the Markdown
originals stay canonical.  This tool prints compact, token-friendly search
output for agents and can jump from a record back to the original lines.

Usage:
  python3 scripts/query_claims.py stats
  python3 scripts/query_claims.py files [PATTERN]
  python3 scripts/query_claims.py search [TERM ...] [filters]
  python3 scripts/query_claims.py show ID [-C N]

Examples:
  python3 scripts/query_claims.py search 0x547070 --limit 5
  python3 scripts/query_claims.py search --ticket 245 --status confirmed
  python3 scripts/query_claims.py show v1043-001
"""
from __future__ import annotations

import argparse
import collections
import json
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DEFAULT_JSONL = ROOT / "knowledge" / "re" / "claims.jsonl"


def load_records(path: Path) -> list[dict]:
    """Read the JSONL index; fail loudly on a broken line."""
    records: list[dict] = []
    with path.open(encoding="utf-8") as fh:
        for lineno, line in enumerate(fh, 1):
            line = line.strip()
            if not line:
                continue
            try:
                records.append(json.loads(line))
            except json.JSONDecodeError as exc:
                raise SystemExit(f"query_claims: bad JSON at {path}:{lineno}: {exc}")
    return records


def _flat(text: str) -> str:
    """Collapse whitespace so every result stays on one line."""
    return " ".join((text or "").split())


def _non_negative_int(value: str) -> int:
    try:
        number = int(value)
    except ValueError:
        raise argparse.ArgumentTypeError(f"not an integer: {value!r}")
    if number < 0:
        raise argparse.ArgumentTypeError(f"must be >= 0: {number}")
    return number


def _truncate(text: str, max_chars: int) -> str:
    if max_chars and len(text) > max_chars:
        return text[: max_chars - 1].rstrip() + "…"
    return text


def _csv_set(values: list[str] | None) -> set[str]:
    out: set[str] = set()
    for value in values or []:
        for part in value.split(","):
            part = part.strip()
            if part:
                out.add(part)
    return out


def _certainty_tokens(rec: dict) -> list[str]:
    certainty = rec.get("certainty")
    if isinstance(certainty, str):
        return [certainty] if certainty else []
    return list(certainty or [])


def _matches(rec: dict, args: argparse.Namespace) -> bool:
    if args._statuses and str(rec.get("status", "")).lower() not in args._statuses:
        return False
    if args._kinds and str(rec.get("kind", "")) not in args._kinds:
        return False
    if args._source_kinds and str(rec.get("source_kind", "")) not in args._source_kinds:
        return False
    if args._file and args._file not in str(rec.get("source_file", "")).lower():
        return False
    if args._ticket and args._ticket not in (rec.get("tickets") or []):
        return False
    if args._target:
        if not any(args._target in str(t).lower() for t in (rec.get("targets") or [])):
            return False
    if args._certainties:
        joined = ",".join(_certainty_tokens(rec)).lower()
        if not any(token in joined for token in args._certainties):
            return False
    if args._terms:
        haystack = " ".join(
            [
                str(rec.get("id", "")),
                str(rec.get("statement", "")),
                str(rec.get("title", "")),
                str(rec.get("source_file", "")),
                " ".join(str(t) for t in (rec.get("targets") or [])),
                " ".join(str(t) for t in (rec.get("tickets") or [])),
            ]
        ).lower()
        if not all(term in haystack for term in args._terms):
            return False
    return True


def cmd_stats(args: argparse.Namespace, records: list[dict]) -> int:
    files = {str(r.get("source_file", "")) for r in records}
    print(f"records\t{len(records)}")
    print(f"files\t{len(files)}")
    for field in ("source_kind", "status", "kind"):
        counter = collections.Counter(str(r.get(field, "")) or "-" for r in records)
        items = " ".join(
            f"{k}={v}" for k, v in sorted(counter.items(), key=lambda kv: (-kv[1], kv[0]))
        )
        print(f"{field}\t{items}")
    certainty = collections.Counter()
    for rec in records:
        for token in _certainty_tokens(rec):
            certainty[token] += 1
    top_cert = " ".join(
        f"{k}={v}" for k, v in sorted(certainty.items(), key=lambda kv: (-kv[1], kv[0]))[:12]
    )
    print(f"certainty(top12)\t{top_cert}")
    tickets = collections.Counter(t for r in records for t in (r.get("tickets") or []))
    top_tickets = " ".join(
        f"{k}={v}" for k, v in sorted(tickets.items(), key=lambda kv: (-kv[1], kv[0]))[:12]
    )
    print(f"tickets\t{len(tickets)} unique / {sum(tickets.values())} hits; top12: {top_tickets}")
    no_targets = sum(1 for r in records if not r.get("targets"))
    print(f"no_targets\t{no_targets}")
    return 0


def cmd_files(args: argparse.Namespace, records: list[dict]) -> int:
    groups: dict[str, list[dict]] = collections.defaultdict(list)
    for rec in records:
        groups[str(rec.get("source_file", ""))].append(rec)
    pattern = args.pattern.lower()
    rows = []
    for src, recs in groups.items():
        title = str(recs[0].get("title", ""))
        if pattern and pattern not in src.lower() and pattern not in title.lower():
            continue
        confirmed = sum(1 for r in recs if r.get("status") == "confirmed")
        kinds = collections.Counter(str(r.get("kind", "")) for r in recs)
        kind = kinds.most_common(1)[0][0] if kinds else ""
        rows.append((len(recs), confirmed, kind, src, title))
    rows.sort(key=lambda row: (-row[0], row[3]))
    if args.limit and args.limit > 0:
        rows = rows[: args.limit]
    print(f"# files={len(rows)} (sort: claims desc)")
    print("claims\tconf\tkind\tsource\ttitle")
    for count, confirmed, kind, src, title in rows:
        print(f"{count}\t{confirmed}\t{kind or '-'}\t{src}\t{_truncate(_flat(title), args.max_chars)}")
    return 0


def cmd_search(args: argparse.Namespace, records: list[dict]) -> int:
    args._terms = [t.lower() for t in args.terms]
    args._statuses = {s.lower() for s in _csv_set(args.status)}
    args._kinds = _csv_set(args.kind)
    args._source_kinds = _csv_set(args.source_kind)
    args._file = args.file.lower()
    ticket = args.ticket.strip()
    args._ticket = (ticket if ticket.startswith("#") else "#" + ticket) if ticket else ""
    args._target = args.target.lower()
    args._certainties = [c.lower() for c in _csv_set(args.certainty)]

    matched = [rec for rec in records if _matches(rec, args)]
    shown = matched if args.limit == 0 else matched[: args.limit]

    if args.json:
        for rec in shown:
            print(json.dumps(rec, ensure_ascii=False, sort_keys=True))
        print(f"# matches={len(matched)} shown={len(shown)}", file=sys.stderr)
        return 0

    print(f"# matches={len(matched)} shown={len(shown)}")
    for rec in shown:
        statement = _truncate(_flat(str(rec.get("statement", ""))), args.max_chars)
        source = f"{rec.get('source_file', '')}:{rec.get('source_line', '')}"
        print(
            "\t".join(
                [
                    str(rec.get("id", "")),
                    str(rec.get("status", "")),
                    str(rec.get("kind", "")) or "-",
                    source,
                    statement,
                ]
            )
        )
    return 0


def cmd_show(args: argparse.Namespace, records: list[dict]) -> int:
    rec = next((r for r in records if r.get("id") == args.id), None)
    if rec is None:
        print(f"query_claims: id not found: {args.id}", file=sys.stderr)
        return 1
    print("## record")
    print(json.dumps(rec, ensure_ascii=False, indent=2, sort_keys=True))
    source_file = str(rec.get("source_file", ""))
    source_line = int(rec.get("source_line") or 1)
    path = ROOT / source_file
    print(f"## original: {source_file}:{source_line}")
    if not path.is_file():
        print(f"(missing original: {path})")
        return 0
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    start = max(1, source_line - args.context)
    end = min(len(lines), source_line + args.context)
    width = len(str(end))
    print(f"# lines {start}-{end} of {len(lines)} (marked line = source_line)")
    for lineno in range(start, end + 1):
        mark = ">" if lineno == source_line else " "
        print(f"{mark}{lineno:>{width}} | {lines[lineno - 1]}")
    return 0


def build_parser() -> argparse.ArgumentParser:
    common = argparse.ArgumentParser(add_help=False)
    common.add_argument(
        "--path",
        type=Path,
        default=argparse.SUPPRESS,
        help="claims.jsonl path (default: knowledge/re/claims.jsonl)",
    )
    parser = argparse.ArgumentParser(
        description="Query the derived JSONL claim index (see knowledge/README.md)."
    )
    parser.add_argument("--path", type=Path, default=DEFAULT_JSONL)
    sub = parser.add_subparsers(dest="command", required=True)

    sub.add_parser("stats", parents=[common], help="corpus summary and distributions")

    p_files = sub.add_parser("files", parents=[common], help="list source files with claim counts")
    p_files.add_argument("pattern", nargs="?", default="", help="substring match on path or title")
    p_files.add_argument("--limit", type=_non_negative_int, default=50)
    p_files.add_argument("--max-chars", type=_non_negative_int, default=100)

    p_search = sub.add_parser("search", parents=[common], help="search claims (compact TSV)")
    p_search.add_argument("terms", nargs="*", help="all terms must match (case-insensitive)")
    p_search.add_argument(
        "--status", action="append", help="confirmed|hypothesis|refuted (comma list ok)"
    )
    p_search.add_argument("--kind", action="append", help="front-matter kind (comma list ok)")
    p_search.add_argument(
        "--source-kind", action="append", help="claims_array|claim_scalar (comma list ok)"
    )
    p_search.add_argument("--file", default="", help="substring of source_file")
    p_search.add_argument("--ticket", default="", help="e.g. 245 or #245")
    p_search.add_argument("--target", default="", help="substring of targets, e.g. 0x547070")
    p_search.add_argument("--certainty", action="append", help="substring of certainty tokens")
    p_search.add_argument(
        "--limit", type=_non_negative_int, default=20, help="0 = no limit"
    )
    p_search.add_argument(
        "--max-chars",
        type=_non_negative_int,
        default=200,
        help="statement truncation; 0 = full",
    )
    p_search.add_argument("--json", action="store_true", help="emit full records as JSONL")

    p_show = sub.add_parser(
        "show", parents=[common], help="show one record and its original lines"
    )
    p_show.add_argument("id")
    p_show.add_argument(
        "-C", "--context", type=_non_negative_int, default=3,
        help="lines of context around source_line",
    )
    return parser


def main(argv=None) -> int:
    parser = build_parser()
    args = parser.parse_args(argv)
    path = Path(args.path)
    if not path.is_file():
        print(
            f"query_claims: missing {path}; run python3 scripts/gen_claims_jsonl.py",
            file=sys.stderr,
        )
        return 2
    records = load_records(path)
    if args.command == "stats":
        return cmd_stats(args, records)
    if args.command == "files":
        return cmd_files(args, records)
    if args.command == "search":
        return cmd_search(args, records)
    if args.command == "show":
        return cmd_show(args, records)
    parser.error(f"unknown command: {args.command}")
    return 2


if __name__ == "__main__":
    raise SystemExit(main())
