#!/usr/bin/env python3
"""Permanent idempotence / reference-integrity tests for docs/data 12 TSV."""
from __future__ import annotations

import csv
import hashlib
import importlib.util
import re
import subprocess
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DATA = ROOT / "docs" / "data"
TMP = ROOT / "tmp" / "re"
spec = importlib.util.spec_from_file_location("gen_data_tsv", ROOT / "scripts" / "gen_data_tsv.py")
gen_data_tsv = importlib.util.module_from_spec(spec)
spec.loader.exec_module(gen_data_tsv)
EXPECTED_A = {
    "corpus_index.tsv": ["file_id", "filename", "kind", "title", "split", "parent", "created"],
    "claims.tsv": ["claim_uid", "file_id", "seq", "target", "status", "text"],
    "targets.tsv": ["target", "target_kind", "claim_uid"],
    "evidence.tsv": ["file_id", "evidence_path", "note"],
    "ids_ledger.tsv": ["id", "filename", "kind", "state", "owner", "alias_of", "created"],
    "open_questions.tsv": ["claim_uid", "file_id", "target", "reason"],
}
B_COUNTS = {
    "biped_slots.tsv": 16,
    "attach_slots.tsv": 16,
    "anim_groups.tsv": 43,
    "facegen_sliders.tsv": 90,
    "user_traits.tsv": 10,
    "gmst_names.tsv": 2304,
}


def corpus_expected_counts():
    """Expected A-system row counts derived from corpus sources (not snapshots)."""
    records = gen_data_tsv.iter_corpus()
    claims = [c for r in records for c in r["claims"]]
    return {
        "corpus_index.tsv": len(records),
        "claims.tsv": len(claims),
        "targets.tsv": len(claims),
        "evidence.tsv": sum(len(r["evidence"]) for r in records),
        "ids_ledger.tsv": len(gen_data_tsv._read_ledger_rows()),
        "open_questions.tsv": sum(1 for c in claims if c["status"] == "refuted"),
    }
V954_SHA256 = "872e6de45582627dce7f1d7173e7731cd37bdef5fa4d66a4b463e25a3560b5d4"


def read_tsv(path: Path):
    raw = path.read_bytes()
    assert b"\r" not in raw, f"CR in {path.name}"
    lines = raw.decode("utf-8").splitlines()
    assert lines, f"empty {path.name}"
    header = lines[0].split("\t")
    rows = [line.split("\t") for line in lines[1:]]
    for i, row in enumerate(rows, 2):
        assert len(row) == len(header), f"{path.name}:{i}: width {len(row)} != {len(header)}"
    return header, rows, raw


def main() -> int:
    for script in ("gen_data_tsv.py", "gen_value_tables.py"):
        proc = subprocess.run(
            [sys.executable, str(ROOT / "scripts" / script), "--check"],
            capture_output=True, text=True,
        )
        if proc.returncode != 0:
            print(f"FAIL {script} --check: {proc.stdout}{proc.stderr}")
            return 1
        print("PASS " + script + " --check: " + proc.stdout.strip())

    expected_counts = corpus_expected_counts()
    tables = {}
    for name, header in EXPECTED_A.items():
        h, rows, raw = read_tsv(DATA / name)
        assert h == header, (name, h)
        assert len(rows) == expected_counts[name], (name, len(rows))
        tables[name] = rows
    for name, count in B_COUNTS.items():
        h, rows, raw = read_tsv(DATA / name)
        assert len(rows) == count, (name, len(rows))
        tables[name] = rows
        assert (DATA / name).stat().st_size > 0

    claims = tables["claims.tsv"]
    targets = tables["targets.tsv"]
    corpus = tables["corpus_index.tsv"]
    evidence = tables["evidence.tsv"]
    ledger = tables["ids_ledger.tsv"]
    open_q = tables["open_questions.tsv"]

    file_ids = {r[0] for r in corpus}
    claim_uids = [r[0] for r in claims]
    claim_set = set(claim_uids)
    assert len(claim_uids) == len(claim_set) == expected_counts["claims.tsv"]
    assert all(r[1] in file_ids for r in claims), "claim file_id unresolved"
    assert sum(1 for r in claims if r[4] == "refuted") == expected_counts["open_questions.tsv"]
    assert {r[0] for r in open_q} == {r[0] for r in claims if r[4] == "refuted"}
    assert all(r[3] for r in open_q), "empty open_questions reason"
    open_map = {r[1]: r[3] for r in open_q}
    for fid in ("v423", "v435", "v444", "v891"):
        assert open_map[fid].startswith("0x"), (fid, open_map[fid])
    assert len(targets) == len(claims)
    assert {r[2] for r in targets} == claim_set, "targets orphan/missing"
    assert all(r[1] == "other" for r in targets if r[0] == "-")
    assert all(r[1] in ("hex", "other") for r in targets)

    # backfill rows must appear exactly in corpus claims with target '-'
    claims_by_key = {(r[1], int(r[2])): r for r in claims}
    backfill_path = TMP / "v1000_claim_backfill.tsv"
    with open(backfill_path, encoding="utf-8", newline="") as fh:
        backfill = list(csv.DictReader(fh, delimiter="\t"))
    assert len(backfill) == sum(1 for r in targets if r[0] == "-")
    for br in backfill:
        row = claims_by_key.get((br["file_id"], int(br["seq"])))
        assert row is not None, ("missing backfill", br["file_id"], br["seq"])
        assert row[3] == "-" and row[4] == br["status"] and row[5] == br["text"], (
            "backfill mismatch", br["file_id"], br["seq"])

    # evidence / ledger references
    assert len(evidence) == expected_counts["evidence.tsv"] and all(r[0] in file_ids for r in evidence)
    assert len(ledger) == expected_counts["ids_ledger.tsv"]
    assert len({r[0] for r in ledger}) == expected_counts["ids_ledger.tsv"]
    void_ids = {r[0] for r in ledger if r[3] == "void"}
    assert not (void_ids & file_ids), "void mixed into corpus_index"
    assert not any(r[1].startswith("/") for r in evidence if r[1])
    assert not any(r[1].startswith("/") for r in corpus)
    assert not any(r[1].startswith("/") for r in ledger)

    # claims.tsv spans per file (1-based data rows)
    spans = {}
    for i, row in enumerate(claims, 1):
        fid = row[1]
        spans[fid] = (spans[fid][0], i) if fid in spans else (i, i)
    referenced_tables = set()
    value_line_files = 0
    for rec in tables["corpus_index.tsv"]:
        fid, filename = rec[0], rec[1]
        p = ROOT / filename
        text = p.read_text(encoding="utf-8", errors="replace")
        header_lines = []
        for line in text.splitlines():
            if not line.strip():
                break
            header_lines.append(line)
        vt = [l for l in header_lines if l.startswith("値表:")]
        assert len(vt) <= 1, (fid, "duplicate 値表")
        if fid in spans:
            assert len(vt) == 1, (fid, "missing 値表")
            value_line_files += 1
            tokens = [t.strip() for t in vt[0].split(":", 1)[1].split(",") if t.strip()]
            assert tokens[:2] == [f"claims.tsv#{spans[fid][0]}-{spans[fid][1]}", "targets.tsv"], (
                fid, tokens)
            for tok in tokens[2:]:
                assert (DATA / tok).is_file(), (fid, "missing value table", tok)
                referenced_tables.add(tok)
        elif vt:
            assert "claims.tsv" not in vt[0], (fid, "claims part on 0-claim/hub")
            for tok in [t.strip() for t in vt[0].split(":", 1)[1].split(",") if t.strip()]:
                assert (DATA / tok).is_file(), (fid, "missing value table", tok)
                referenced_tables.add(tok)
    assert value_line_files == len(spans)
    assert referenced_tables == set(B_COUNTS), referenced_tables

    # v954 audit snapshot stays untouched
    v954 = TMP / "v954_claim_audit.tsv"
    assert v954.is_file() and v954.stat().st_size > 0
    digest = hashlib.sha256(v954.read_bytes()).hexdigest()
    if V954_SHA256 != "PLACEHOLDER":
        assert digest == V954_SHA256, ("v954 snapshot changed", digest)
    assert len(v954.read_text(encoding="utf-8").splitlines()) == 50758

    a_bytes = sum((DATA / n).stat().st_size for n in EXPECTED_A)
    b_bytes = sum((DATA / n).stat().st_size for n in B_COUNTS)
    assert a_bytes <= 20 * 1024 * 1024 and b_bytes <= 20 * 1024 * 1024
    print(f"PASS integrity: A_rows={sum(expected_counts.values())} A_bytes={a_bytes} "
          f"B_rows={sum(B_COUNTS.values())} B_bytes={b_bytes} "
          f"value_line_files={value_line_files} referenced_tables={len(referenced_tables)} "
          f"v954_sha256={digest}")
    print("DATA TSV INTEGRITY: ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
