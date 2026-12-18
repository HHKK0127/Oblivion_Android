#!/usr/bin/env python3
"""Generate the six A-system index TSVs from the RE corpus.

A-system outputs (header + data rows, LF, UTF-8, deterministic order):
  corpus_index.tsv, claims.tsv, targets.tsv, evidence.tsv,
  ids_ledger.tsv, open_questions.tsv

Sources:
  - corpus front-matter (tmp/re/v*.md, tmp/re/xNNN_*.md) via precheck
  - tmp/re/_ids/ledger.tsv
  - hub "## refuted 索引" tables for refuted claim reasons

--dry-run writes to tmp/re/_data_dry_a unless --out is given and never
modifies the corpus or value-table lines. --check only compares build_rows()
bytes with the destination (default docs/data). The six B-system value
tables (docs/data/biped_slots.tsv etc.) are out of scope here.
"""
from __future__ import annotations

import argparse
import hashlib
import json
import os
import re
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPTS = ROOT / "scripts"
if str(SCRIPTS) not in sys.path:
    sys.path.insert(0, str(SCRIPTS))
import precheck  # noqa: E402  shared front-matter discovery/validation

TMP = ROOT / "tmp" / "re"
LEDGER = TMP / "_ids" / "ledger.tsv"
P1_DETAIL = TMP / "v1001_refuted_detail.md"
DRY_DIR = TMP / "_data_dry_a"
DEFAULT_OUT = ROOT / "docs" / "data"
MAX_BYTES = 20 * 1024 * 1024

HEADERS = {
    "corpus_index.tsv": ["file_id", "filename", "kind", "title", "split", "parent", "created"],
    "claims.tsv": ["claim_uid", "file_id", "seq", "target", "status", "text"],
    "targets.tsv": ["target", "target_kind", "claim_uid"],
    "evidence.tsv": ["file_id", "evidence_path", "note"],
    "ids_ledger.tsv": ["id", "filename", "kind", "state", "owner", "alias_of", "created"],
    "open_questions.tsv": ["claim_uid", "file_id", "target", "reason"],
}
FILE_ORDER = tuple(HEADERS)
# B-system value tables are referenced from their source corpus files.
# gmst_names.tsv is generated from tmp/re/s50_gmst_rows3.json, whose corpus
# RE record is v780_gmst_cache.md.
VALUE_TABLES_BY_FILE = {
    "v780": ("gmst_names.tsv",),
    "v797": ("user_traits.tsv",),
    "v926": ("biped_slots.tsv",),
    "v936": ("biped_slots.tsv", "attach_slots.tsv"),
    "v945": ("anim_groups.tsv",),
    "v980": ("facegen_sliders.tsv",),
}
STATUSES = {"confirmed", "hypothesis", "refuted"}
LEDGER_STATES = {"active", "void"}
PATH_TOKEN_RE = re.compile(r"\.(?:tsv|md|txt|log|json|csv|py|png|xml|sh|dat)$", re.I)
ABS_PATH_RE = re.compile(r"^(?:/|[A-Za-z]:[\\/])")


class DataError(RuntimeError):
    pass


def fold(value: str) -> str:
    """Fold tabs/CR/LF runs into one ASCII space."""
    return re.sub(r"[\t\r\n]+", " ", str(value))


def target_kind(target: str) -> str:
    """Classify a claim target. Missing placeholder '-' is 'other'."""
    t = str(target).strip()
    if t == "-":
        return "other"
    if re.fullmatch(r"0[xX][0-9A-Fa-f]+", t):
        return "hex"
    if re.fullmatch(r"[0-9A-Fa-f]{8}", t):
        return "hex"
    return "other"


def claim_uid(file_id: str, seq: int) -> str:
    """Stable claim id: <file_id>-<zero-padded 3 digit seq>. Stop above 999."""
    if seq < 1:
        raise DataError(f"claim seq must be >= 1: {file_id} seq={seq}")
    if seq > 999:
        raise DataError(f"claim seq exceeds 3 digits: {file_id} seq={seq}")
    return f"{file_id}-{seq:03d}"


def _parse_header(path: Path) -> tuple[dict[str, str], list[str]]:
    lines = path.read_text(encoding="utf-8", errors="replace").splitlines()
    if not lines or not lines[0].startswith("id: "):
        raise DataError(f"front-matter missing: {path}")
    kv: dict[str, str] = {}
    claim_lines: list[str] = []
    in_claims = False
    for line in lines:
        if not line.strip():
            break
        if line.startswith("  - "):
            if not in_claims:
                raise DataError(f"claim outside claims block: {path}: {line[:60]!r}")
            claim_lines.append(line)
            continue
        if line.startswith("値表:"):
            in_claims = False
            kv["値表"] = line.split(":", 1)[1].strip()
            continue
        in_claims = False
        m = re.match(r"^([a-z_]+):\s?(.*)$", line)
        if not m:
            raise DataError(f"bad front-matter line: {path}: {line[:60]!r}")
        key, value = m.group(1), m.group(2).strip()
        if key == "claims":
            if value == "[]":
                pass
            elif value == "":
                in_claims = True
            else:
                raise DataError(f"claims must be [] or block: {path}")
        else:
            kv[key] = value
    return kv, claim_lines


def _parse_claim_line(file_id: str, seq: int, line: str) -> dict:
    m = re.match(r"^  - \{(.*)\}(?:\s+#.*)?$", line)
    if not m:
        raise DataError(f"bad claim line: {file_id} seq={seq}")
    inner = m.group(1)
    m2 = re.match(r'^target: ([^,]+), status: ([^,]+), text: (".*")$', inner)
    if not m2:
        raise DataError(f"bad claim fields: {file_id} seq={seq}")
    target = m2.group(1).strip()
    status = m2.group(2).strip()
    if target != "-" and not target:
        raise DataError(f"empty target: {file_id} seq={seq}")
    if status not in STATUSES:
        raise DataError(f"bad claim status: {file_id} seq={seq} status={status}")
    try:
        text = json.loads(m2.group(3))
    except json.JSONDecodeError as exc:
        raise DataError(f"bad claim text JSON: {file_id} seq={seq}: {exc}") from exc
    if not isinstance(text, str):
        raise DataError(f"claim text is not a string: {file_id} seq={seq}")
    return {"seq": seq, "target": target, "status": status, "text": fold(text)}


def _resolve_evidence_path(token: str) -> str:
    t = token.strip()
    if ABS_PATH_RE.match(t):
        raise DataError(f"absolute evidence path is not allowed: {token!r}")
    candidates = [t]
    if not t.startswith(("tmp/", "docs/", "app/", "rust/", "tools/")):
        candidates.append(f"tmp/re/{t}")
    for cand in candidates:
        if (ROOT / cand).exists():
            return cand
    raise DataError(f"evidence path not found: {token!r}")


def iter_corpus() -> list[dict]:
    """Parse corpus files in sorted(file_id) order, validating via precheck."""
    paths = precheck.frontmatter_corpus_files()
    if not paths:
        raise DataError("no corpus files found")
    cross_fails = precheck.frontmatter_failures(paths, check_value_tables=False)
    if cross_fails:
        raise DataError("precheck front-matter failures: " + "; ".join(cross_fails[:3]))
    records = []
    seen: set[str] = set()
    for path in paths:
        fails, meta = precheck.parse_frontmatter_file(path)
        if fails or meta is None:
            raise DataError(f"front-matter parse failed: {path}: {fails[:2]}")
        kv, claim_lines = _parse_header(Path(path))
        file_id = meta["id"]
        if file_id in seen:
            raise DataError(f"duplicate file_id: {file_id}")
        seen.add(file_id)
        claims = [
            _parse_claim_line(file_id, seq, line)
            for seq, line in enumerate(claim_lines, 1)
        ]
        evidence_raw = kv.get("evidence", "")
        evidence_tokens = [x.strip() for x in evidence_raw.split(",") if x.strip()]
        if not evidence_tokens:
            raise DataError(f"evidence empty: {file_id}")
        rel = os.path.relpath(path, precheck.REPO).replace(os.sep, "/")
        split = kv.get("split", "") or "none"
        records.append({
            "file_id": file_id,
            "filename": rel,
            "kind": kv.get("kind", ""),
            "title": fold(kv.get("title", "")),
            "split": split,
            "parent": (kv.get("parent", "") or "").strip(),
            "created": kv.get("created", ""),
            "claims": claims,
            "evidence": evidence_tokens,
            "path": Path(path),
        })
    records.sort(key=lambda r: r["file_id"])
    return records


def _hub_refuted_reasons(records: list[dict]) -> dict[tuple[str, str], str]:
    """Parse hub body '## refuted 索引' tables -> {(child_id, lower target): reason}."""
    reasons: dict[tuple[str, str], str] = {}
    for rec in records:
        body = rec["path"].read_text(encoding="utf-8", errors="replace").splitlines()
        in_sec = False
        for line in body:
            if line.startswith("## "):
                in_sec = line.strip() == "## refuted 索引"
                continue
            if not in_sec or not line.strip().startswith("|"):
                continue
            cells = [c.strip() for c in line.strip().strip("|").split("|")]
            if len(cells) < 3:
                continue
            target, child, reason = cells[0], cells[1], cells[2]
            if target == "target" or set(target) <= set("-: "):
                continue
            reasons[(child, target.lower())] = fold(reason)
    return reasons


def _p1_refuted_reasons(records: list[dict]) -> dict[str, str]:
    """Parse v1001 refuted detail -> {file_id: '<anti-addr> <diff>'}."""
    if not P1_DETAIL.is_file():
        raise DataError(f"missing P1 detail: {P1_DETAIL}")
    by_basename = {rec["path"].name: rec["file_id"] for rec in records}
    refuted_counts = {
        rec["file_id"]: sum(1 for c in rec["claims"] if c["status"] == "refuted")
        for rec in records
    }
    lines = P1_DETAIL.read_text(encoding="utf-8", errors="replace").splitlines()
    sections = []
    cur = None
    for line in lines:
        if line.startswith("## v954-"):
            m = re.search(r"`([^`:]+):(\d+)`", line)
            if not m:
                raise DataError(f"bad P1 section heading: {line[:80]}")
            cur = {"basename": os.path.basename(m.group(1)), "anti": None, "diff": None}
            sections.append(cur)
        elif cur is not None:
            if line.startswith("- 反証命令:"):
                cur["anti"] = line.split(":", 1)[1].strip()
            elif line.startswith("- 差分:"):
                cur["diff"] = line.split(":", 1)[1].strip()
    out: dict[str, str] = {}
    for sec in sections:
        fid = by_basename.get(sec["basename"])
        if fid is None:
            continue
        if refuted_counts.get(fid, 0) == 0:
            # P1 headings for split hubs point at the hub file; the refuted
            # claims live in children and use the hub refuted index instead.
            continue
        m = re.search(r"0x[0-9A-Fa-f]+", sec["anti"] or "")
        if not m or not sec["diff"]:
            raise DataError(
                f"P1 detail lacks refuting addr/diff: {sec['basename']}"
            )
        if fid in out:
            raise DataError(f"duplicate P1 refuted reason for file: {fid}")
        out[fid] = fold(f"{m.group(0)} {sec['diff']}")
    return out


def _read_ledger_rows() -> list[list[str]]:
    if not LEDGER.is_file():
        raise DataError(f"missing ledger: {LEDGER}")
    lines = LEDGER.read_text(encoding="utf-8").splitlines()
    if not lines:
        raise DataError("empty ledger")
    header = lines[0].split("\t")
    needed = ["id", "filename", "kind", "state", "owner", "alias_of", "created"]
    if header[: len(needed)] != needed:
        raise DataError(f"unexpected ledger header: {header}")
    idx = {name: header.index(name) for name in needed}
    rows = []
    for lineno, line in enumerate(lines[1:], 2):
        if not line:
            continue
        cols = line.split("\t")
        if len(cols) < len(header):
            raise DataError(f"ledger row width mismatch at line {lineno}")
        row = [fold(cols[idx[name]]) for name in needed]
        if not row[0]:
            raise DataError(f"ledger id empty at line {lineno}")
        if row[3] not in LEDGER_STATES:
            raise DataError(f"ledger state invalid at line {lineno}: {row[3]}")
        if ABS_PATH_RE.match(row[1]):
            raise DataError(f"ledger filename absolute at line {lineno}: {row[1]}")
        rows.append(row)
    rows.sort(key=lambda r: r[0])
    if len({r[0] for r in rows}) != len(rows):
        raise DataError("duplicate id in ledger")
    return rows


def validate_rows(rows: dict[str, list[list[str]]], corpus_count: int | None = None) -> list[str]:
    """Return integrity errors; empty list means valid."""
    errors: list[str] = []
    for name in FILE_ORDER:
        if name not in rows:
            errors.append(f"missing table: {name}")
            continue
        header = HEADERS[name]
        for rowno, row in enumerate(rows[name], 2):
            if len(row) != len(header):
                errors.append(f"{name}:{rowno}: width {len(row)} != {len(header)}")
                continue
            for col, cell in zip(header, row):
                if not isinstance(cell, str):
                    errors.append(f"{name}:{rowno}:{col}: not str")
                elif any(ch in cell for ch in ("\t", "\r", "\n")):
                    errors.append(f"{name}:{rowno}:{col}: fold leak")
            if name in ("corpus_index.tsv", "ids_ledger.tsv") and row[1].startswith("/"):
                errors.append(f"{name}:{rowno}: absolute filename")
            if name == "evidence.tsv" and row[1] and ABS_PATH_RE.match(row[1]):
                errors.append(f"{name}:{rowno}: absolute evidence_path")

    corpus = rows.get("corpus_index.tsv", [])
    file_ids = {r[0] for r in corpus}
    if len(file_ids) != len(corpus):
        errors.append("corpus_index: duplicate file_id")
    for rowno, row in enumerate(corpus, 2):
        if len(row) < 7:
            continue
        parent = row[5]
        if parent and parent not in file_ids:
            errors.append(f"corpus_index:{rowno}: parent not found: {parent}")

    claims = rows.get("claims.tsv", [])
    claim_ids = [r[0] for r in claims]
    claim_set = set(claim_ids)
    if len(claim_set) != len(claim_ids):
        errors.append("claims: duplicate claim_uid")
    if corpus_count is not None and len(claims) != corpus_count:
        errors.append(f"claims: count {len(claims)} != corpus claims {corpus_count}")
    seq_by_file: dict[str, list[int]] = {}
    for rowno, row in enumerate(claims, 2):
        if len(row) < 6:
            continue
        fuid, fid, seq_s, target, status, _text = row
        if fid not in file_ids:
            errors.append(f"claims:{rowno}: file_id not in corpus_index: {fid}")
        if status not in STATUSES:
            errors.append(f"claims:{rowno}: bad status: {status}")
        if not fuid.startswith(fid + "-"):
            errors.append(f"claims:{rowno}: claim_uid/file_id mismatch: {fuid}/{fid}")
        try:
            seq = int(seq_s)
        except ValueError:
            errors.append(f"claims:{rowno}: bad seq: {seq_s}")
            continue
        if fuid != claim_uid(fid, seq):
            errors.append(f"claims:{rowno}: claim_uid mismatch: {fuid}")
        seq_by_file.setdefault(fid, []).append(seq)
    for fid, seqs in seq_by_file.items():
        if seqs != list(range(1, len(seqs) + 1)):
            errors.append(f"claims: seq not contiguous for {fid}")

    targets = rows.get("targets.tsv", [])
    target_uids = []
    for rowno, row in enumerate(targets, 2):
        if len(row) < 3:
            continue
        target, kind, uid = row
        target_uids.append(uid)
        if uid not in claim_set:
            errors.append(f"targets:{rowno}: orphan claim_uid: {uid}")
        if target == "-" and kind != "other":
            errors.append(f"targets:{rowno}: '-' target_kind must be other, got {kind}")
        if kind not in ("hex", "other"):
            errors.append(f"targets:{rowno}: unknown target_kind: {kind}")
    if len(target_uids) != len(set(target_uids)):
        errors.append("targets: duplicate claim_uid")
    if set(target_uids) != claim_set or len(targets) != len(claims):
        missing = sorted(claim_set - set(target_uids))[:3]
        errors.append(f"targets: claim coverage mismatch (missing={missing})")

    ledger = rows.get("ids_ledger.tsv", [])
    ledger_ids = {r[0] for r in ledger}
    if len(ledger_ids) != len(ledger):
        errors.append("ids_ledger: duplicate id")
    void_ids = {r[0] for r in ledger if len(r) >= 4 and r[3] == "void"}
    mixed = sorted(file_ids & void_ids)
    if mixed:
        errors.append(f"void ids mixed into corpus_index: {mixed[:3]}")
    for rowno, row in enumerate(ledger, 2):
        if len(row) >= 4 and row[3] not in LEDGER_STATES:
            errors.append(f"ids_ledger:{rowno}: bad state: {row[3]}")

    evidence = rows.get("evidence.tsv", [])
    for rowno, row in enumerate(evidence, 2):
        if len(row) >= 2 and row[0] not in file_ids:
            errors.append(f"evidence:{rowno}: file_id not in corpus_index: {row[0]}")

    open_q = rows.get("open_questions.tsv", [])
    refuted = {r[0] for r in claims if len(r) >= 5 and r[4] == "refuted"}
    open_ids = [r[0] for r in open_q]
    if len(open_ids) != len(set(open_ids)):
        errors.append("open_questions: duplicate claim_uid")
    if set(open_ids) != refuted:
        errors.append(f"open_questions: refuted set mismatch ({len(open_ids)} vs {len(refuted)})")
    for rowno, row in enumerate(open_q, 2):
        if len(row) < 4:
            continue
        uid, fid, target, reason = row
        if uid not in refuted:
            errors.append(f"open_questions:{rowno}: not refuted: {uid}")
        if not reason:
            errors.append(f"open_questions:{rowno}: empty reason")
        if uid not in claim_set:
            errors.append(f"open_questions:{rowno}: orphan claim_uid: {uid}")
    return errors


def build_rows() -> dict[str, list[list[str]]]:
    """Build all A-system rows and validate integrity."""
    records = iter_corpus()
    hub_reasons = _hub_refuted_reasons(records)
    p1_reasons = _p1_refuted_reasons(records)
    refuted_by_file: dict[str, list[dict]] = {}
    for rec in records:
        refuted_by_file[rec["file_id"]] = [
            c for c in rec["claims"] if c["status"] == "refuted"
        ]
    corpus_rows: list[list[str]] = []
    claim_rows: list[list[str]] = []
    target_rows: list[list[str]] = []
    evidence_rows: list[list[str]] = []
    open_rows: list[list[str]] = []
    corpus_count = 0

    for rec in records:
        fid = rec["file_id"]
        corpus_rows.append([
            fid, rec["filename"], fold(rec["kind"]), rec["title"],
            rec["split"], rec["parent"], fold(rec["created"]),
        ])
        for token in rec["evidence"]:
            if "/" in token or PATH_TOKEN_RE.search(token):
                evidence_rows.append([fid, _resolve_evidence_path(token), ""])
            else:
                evidence_rows.append([fid, "", fold(token)])
        for claim in rec["claims"]:
            seq = claim["seq"]
            uid = claim_uid(fid, seq)
            corpus_count += 1
            claim_rows.append([
                uid, fid, str(seq), claim["target"], claim["status"], claim["text"],
            ])
            target_rows.append([claim["target"], target_kind(claim["target"]), uid])
            if claim["status"] == "refuted":
                reason = hub_reasons.get((fid, claim["target"].strip().lower()))
                if not reason:
                    refuted_here = refuted_by_file.get(fid, [])
                    if fid in p1_reasons and len(refuted_here) == 1:
                        reason = p1_reasons[fid]
                    elif fid in p1_reasons:
                        raise DataError(
                            f"P1 reason ambiguous for {fid}: {len(refuted_here)} refuted claims"
                        )
                    else:
                        # Fallback only when P1 has no section for this file.
                        reason = claim["text"]
                open_rows.append([uid, fid, claim["target"], fold(reason)])

    ledger_rows = _read_ledger_rows()
    rows = {
        "corpus_index.tsv": corpus_rows,
        "claims.tsv": claim_rows,
        "targets.tsv": target_rows,
        "evidence.tsv": evidence_rows,
        "ids_ledger.tsv": ledger_rows,
        "open_questions.tsv": open_rows,
    }
    errors = validate_rows(rows, corpus_count=corpus_count)
    if errors:
        raise DataError("integrity check failed: " + "; ".join(errors[:5]))
    return rows


def rows_to_bytes(rows: list[list[str]], header: list[str]) -> bytes:
    out = ["\t".join(header)]
    for row in rows:
        if len(row) != len(header):
            raise DataError(f"row width mismatch: expected {len(header)}, got {len(row)}")
        cells = []
        for cell in row:
            s = str(cell)
            if any(ch in s for ch in ("\t", "\r", "\n")):
                raise DataError(f"control character in cell: {s[:40]!r}")
            cells.append(s)
        out.append("\t".join(cells))
    return ("\n".join(out) + "\n").encode("utf-8")


def render_files(rows: dict[str, list[list[str]]]) -> dict[str, bytes]:
    out = {name: rows_to_bytes(rows[name], HEADERS[name]) for name in FILE_ORDER}
    total = sum(len(data) for data in out.values())
    if total > MAX_BYTES:
        raise DataError(f"total output size {total} exceeds limit {MAX_BYTES}")
    return out


def write_atomic(path: Path, data: bytes) -> None:
    path.parent.mkdir(parents=True, exist_ok=True)
    fd, tmp_name = tempfile.mkstemp(prefix=f".{path.name}.", suffix=".tmp", dir=str(path.parent))
    try:
        with os.fdopen(fd, "wb") as fh:
            fh.write(data)
            fh.flush()
            os.fsync(fh.fileno())
        os.replace(tmp_name, path)
    except BaseException:
        try:
            os.unlink(tmp_name)
        except OSError:
            pass
        raise


def value_table_line(file_id: str, claims_range: tuple[int, int] | None = None,
                     value_tables: tuple[str, ...] | list[str] = ()) -> str | None:
    """Build the canonical '値表:' front-matter line for one corpus file."""
    parts: list[str] = []
    if claims_range is not None:
        start, end = claims_range
        if start < 1 or end < start:
            raise DataError(f"bad claims range for {file_id}: {claims_range}")
        parts.append(f"claims.tsv#{start}-{end}")
        parts.append("targets.tsv")
    parts.extend(sorted(dict.fromkeys(value_tables)))
    if not parts:
        return None
    return "値表: " + ", ".join(parts)


def apply_value_table(path: Path, line: str | None, dry_run: bool = False) -> bool:
    """Insert/replace the '値表:' line in a corpus file's front-matter.

    Returns True when the file would change (or changed); dry_run never writes.
    """
    if line is None:
        return False
    p = Path(path)
    raw = p.read_text(encoding="utf-8")
    newline = "\r\n" if "\r\n" in raw else "\n"
    lines = raw.splitlines()
    end = next((i for i, l in enumerate(lines) if not l.strip()), len(lines))
    header = lines[:end]
    rest = lines[end:]
    replaced = False
    new_header = []
    for l in header:
        if l.startswith("値表:"):
            if not replaced:
                new_header.append(line)
                replaced = True
            continue
        new_header.append(l)
    if not replaced:
        new_header.append(line)
    if new_header == header:
        return False
    if dry_run:
        return True
    new_text = newline.join(new_header + rest)
    if raw.endswith(("\n", "\r")):
        new_text += newline
    write_atomic(p, new_text.encode("utf-8"))
    return True


def _claims_ranges(rows: dict[str, list[list[str]]]) -> dict[str, tuple[int, int]]:
    spans: dict[str, tuple[int, int]] = {}
    for idx, row in enumerate(rows["claims.tsv"], 1):
        fid = row[1]
        if fid in spans:
            spans[fid] = (spans[fid][0], idx)
        else:
            spans[fid] = (idx, idx)
    return spans


def main(argv=None) -> int:
    ap = argparse.ArgumentParser(description="Generate A-system corpus index TSVs")
    ap.add_argument("--out", type=Path, default=None)
    mode = ap.add_mutually_exclusive_group()
    mode.add_argument("--dry-run", action="store_true")
    mode.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)

    try:
        rows = build_rows()
        files = render_files(rows)
    except DataError as exc:
        print(f"gen_data_tsv: ERROR: {exc}", file=sys.stderr)
        return 2

    total = sum(len(v) for v in files.values())
    if args.check:
        dest = args.out if args.out is not None else DEFAULT_OUT
        bad = []
        for name in FILE_ORDER:
            p = dest / name
            if not p.is_file() or p.read_bytes() != files[name]:
                bad.append(name)
        if bad:
            print("gen_data_tsv: CHECK FAILED: " + ", ".join(bad), file=sys.stderr)
            return 2
        print(f"gen_data_tsv: CHECK OK ({dest}, {len(files)} files, {total} bytes)")
        return 0

    dest = args.out if args.out is not None else (DRY_DIR if args.dry_run else DEFAULT_OUT)
    try:
        for name in FILE_ORDER:
            write_atomic(dest / name, files[name])
        # Value-table lines are only applied on a real write (never --dry-run).
        if not args.dry_run:
            spans = _claims_ranges(rows)
            records = iter_corpus()
            for rec in records:
                fid = rec["file_id"]
                line = value_table_line(
                    fid, spans.get(fid), VALUE_TABLES_BY_FILE.get(fid, ())
                )
                if line:
                    apply_value_table(rec["path"], line)
    except (DataError, OSError) as exc:
        print(f"gen_data_tsv: ERROR: {exc}", file=sys.stderr)
        return 2

    try:
        dest_display = dest.resolve().relative_to(ROOT).as_posix()
    except ValueError:
        dest_display = str(dest)
    for name in FILE_ORDER:
        data = files[name]
        print(f"{name}: rows={len(rows[name])} bytes={len(data)} "
              f"sha256={hashlib.sha256(data).hexdigest()}")
    print(f"total_bytes={total} limit_bytes={MAX_BYTES} dest={dest_display}")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
