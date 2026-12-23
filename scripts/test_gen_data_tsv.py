#!/usr/bin/env python3
"""Positive and negative controls for scripts/gen_data_tsv.py (A-system)."""
from __future__ import annotations

import copy
import importlib.util
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location("gen_data_tsv", ROOT / "scripts/gen_data_tsv.py")
mod = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)



def corpus_expected_counts():
    """Expected row counts derived from corpus sources (not snapshots)."""
    records = mod.iter_corpus()
    claims = [c for r in records for c in r["claims"]]
    return {
        "corpus_index.tsv": len(records),
        "claims.tsv": len(claims),
        "targets.tsv": len(claims),
        "evidence.tsv": sum(len(r["evidence"]) for r in records),
        "ids_ledger.tsv": len(mod._read_ledger_rows()),
        "open_questions.tsv": sum(1 for c in claims if c["status"] == "refuted"),
    }


def main() -> int:
    rows1 = mod.build_rows()
    rows2 = mod.build_rows()
    files1 = mod.render_files(rows1)
    files2 = mod.render_files(rows2)
    assert rows1 == rows2 and files1 == files2, "non-deterministic build"

    counts = {name: len(rows1[name]) for name in mod.FILE_ORDER}
    assert counts == corpus_expected_counts(), counts
    for name in mod.FILE_ORDER:
        header = files1[name].decode("utf-8").split("\n", 1)[0].split("\t")
        assert header == mod.HEADERS[name], (name, header)
    assert mod.target_kind("-") == "other"
    try:
        mod.claim_uid("v001", 1000)
    except mod.DataError:
        pass
    else:
        raise AssertionError("claim_uid did not stop above 999")
    assert mod.value_table_line("v001", (1, 10)) == "値表: claims.tsv#1-10, targets.tsv"
    assert mod.value_table_line("v001", None, ["biped_slots.tsv"]) == "値表: biped_slots.tsv"
    assert mod.value_table_line("v001", (1, 10), ["biped_slots.tsv"]) == (
        "値表: claims.tsv#1-10, targets.tsv, biped_slots.tsv"
    )
    errors = mod.validate_rows(rows1)
    assert not errors, errors[:5]
    open_map = {r[1]: r[3] for r in rows1["open_questions.tsv"]}
    for fid in ("v423", "v435", "v444", "v891"):
        assert open_map[fid].startswith("0x"), (fid, open_map[fid])
    total = sum(len(v) for v in files1.values())
    print(f"PASS positive: counts={counts} total_bytes={total}")

    # Negative 1: 1-byte corruption is detected by --check (nonzero).
    tmp = Path(tempfile.mkdtemp(prefix="d1_neg1_"))
    try:
        for name, data in files1.items():
            (tmp / name).write_bytes(data)
        corrupt = bytearray((tmp / "claims.tsv").read_bytes())
        corrupt[100] ^= 0x01
        (tmp / "claims.tsv").write_bytes(bytes(corrupt))
        proc = subprocess.run(
            [sys.executable, str(ROOT / "scripts/gen_data_tsv.py"), "--check", "--out", str(tmp)],
            capture_output=True, text=True,
        )
        assert proc.returncode != 0, "1-byte corruption was not detected"
        print(f"PASS neg1_1byte_corrupt: exit={proc.returncode} stderr={proc.stderr.strip()}")
    finally:
        shutil.rmtree(tmp, ignore_errors=True)

    # Negative 2: deleting 1 claim row is detected by integrity validation.
    broken_claims = copy.deepcopy(rows1)
    del broken_claims["claims.tsv"][0]
    errs2 = mod.validate_rows(broken_claims)
    assert errs2, "deleted claim_uid was not detected"
    print(f"PASS neg2_claim_uid_delete: errors={len(errs2)} first={errs2[0]}")

    # Negative 3: adding 1 orphan targets row is detected by integrity validation.
    broken_targets = copy.deepcopy(rows1)
    broken_targets["targets.tsv"].append(["0xDEAD", "hex", "v999-999"])
    errs3 = mod.validate_rows(broken_targets)
    assert errs3, "orphan targets row was not detected"
    print(f"PASS neg3_targets_orphan: errors={len(errs3)} first={errs3[0]}")
    print("A-SYSTEM TSV CONTROLS: ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
