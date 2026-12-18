#!/usr/bin/env python3
"""Permanent tests and negative controls for the F global data tables."""
from __future__ import annotations

import hashlib
import re
import shutil
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPTS = ROOT / "scripts"
DATA = ROOT / "docs" / "data"
sys.path.insert(0, str(SCRIPTS))
import f_data_common as common  # noqa: E402
import gen_books_tsv as gb  # noqa: E402
import gen_formids_tsv as gf  # noqa: E402
import gen_pixel_runs_tsv as gp  # noqa: E402
import gen_sound_records_tsv as gs  # noqa: E402
import precheck  # noqa: E402

NIF_SHA256 = "3edd82f23159745fb286b21b4f55cfe7a4336a83d973403ca306981cb3e4b3de"
EXPECTED_TSV = [
    "corpus_index.tsv", "claims.tsv", "targets.tsv", "evidence.tsv",
    "ids_ledger.tsv", "open_questions.tsv", "biped_slots.tsv", "attach_slots.tsv",
    "anim_groups.tsv", "facegen_sliders.tsv", "user_traits.tsv", "gmst_names.tsv",
    "books.tsv", "formids.tsv", "pixel_runs.tsv", "nif_blocks.tsv", "sound_records.tsv",
]


def read_rows(path: Path):
    lines = path.read_text(encoding="utf-8").splitlines()
    header = lines[0].split("\t")
    return header, [dict(zip(header, l.split("\t"))) for l in lines[1:]]


def main() -> int:
    # --- positive / schema / known regression expectations ---
    book_rows = gb.build_rows()
    assert gb.validate_rows(book_rows) == []
    assert DATA.joinpath("books.tsv").read_bytes() == common.tsv_bytes(gb.HEADERS, book_rows)
    books = read_rows(DATA / "books.tsv")[1]
    assert len(books) == 35
    assert sum(r["class"] == "strict" for r in books) == 25
    assert sum(r["class"] == "provisional" for r in books) == 10
    assert sum(r["is_scroll"] == "1" for r in books) == 20
    assert {r["formid"] for r in books if r["has_hr"] == "1"} == gb.HAS_HR
    for fid in ("00003aa3", "000228f1"):
        row = next(r for r in books if r["formid"] == fid)
        assert row["pages"] == "2" and row["img_count"] == "2"
    assert all(r["evidence"] != "" for r in books)
    print("PASS books: rows=35 strict=25 provisional=10 scroll=20 hr=4 650img_pages2=2")

    formid_rows = gf.build_rows()
    assert gf.validate_rows(formid_rows) == []
    assert DATA.joinpath("formids.tsv").read_bytes() == common.tsv_bytes(gf.HEADERS, formid_rows)
    formids = read_rows(DATA / "formids.tsv")[1]
    assert len(formids) == len(gf.ROWS) == len({r["formid"] for r in formids})
    assert all(re.fullmatch(r"[0-9a-f]{8}", r["formid"]) for r in formids)
    required = {"000823be", "00018fda", "000c47ec", "00026b57", "0009823c", "00023777", "00002dab"}
    assert required <= {r["formid"] for r in formids}
    assert all((ROOT / r["source_file"]).is_file() for r in formids)
    print(f"PASS formids: rows={len(formids)} unique={len(formids)} required={len(required)}")

    pixel_rows = gp.build_rows()
    assert gp.validate_rows(pixel_rows) == []
    assert DATA.joinpath("pixel_runs.tsv").read_bytes() == common.tsv_bytes(gp.HEADERS, pixel_rows)
    pixels = read_rows(DATA / "pixel_runs.tsv")[1]
    assert len(pixels) == 10
    assert len({(r["run_id"], r["region"]) for r in pixels}) == 10
    for key, (mean, pct) in gp.EXPECTED.items():
        row = next(r for r in pixels if (r["run_id"], r["region"]) == key)
        assert (row["mean_abs_diff"], row["pct_over_10"]) == (mean, pct), key
    assert all(("同一プロセス" in r["note"] or "別プロセス" in r["note"]) for r in pixels)
    assert all("NavMesh" in r["note"] for r in pixels if r["region"] == "npc_region")
    print("PASS pixel_runs: rows=10 unique(run_id,region)=10 values=exact NavMesh_note=OK")

    sound_rows = gs.build_rows()
    assert gs.validate_rows(sound_rows) == []
    assert DATA.joinpath("sound_records.tsv").read_bytes() == common.tsv_bytes(gs.HEADERS, sound_rows)
    sounds = read_rows(DATA / "sound_records.tsv")[1]
    assert len(sounds) == 4
    assert all(r["evidence"] != "" and r["record_type"] == "SOUN" for r in sounds)
    assert all(r["sndx_size"] == "12" and r["sndd_size"] == "0" for r in sounds)
    print("PASS sound_records: rows=4 evidence_nonempty=4")

    nif = DATA / "nif_blocks.tsv"
    nif_bytes = nif.read_bytes()
    assert hashlib.sha256(nif_bytes).hexdigest() == NIF_SHA256
    assert nif_bytes == (ROOT / "tmp/re/v969_nif_block_census.tsv").read_bytes()
    nif_lines = nif_bytes.decode("utf-8").splitlines()
    assert len(nif_lines) == 121 and len(nif_lines[0].split("\t")) == 9
    print(f"PASS nif_blocks: sha256={NIF_SHA256} lines=121 columns=9 identical_to_v969=YES")

    readme = (DATA / "README.md").read_text(encoding="utf-8")
    for name in EXPECTED_TSV:
        assert name in readme, name
    print(f"PASS README: listed_tsv={len(EXPECTED_TSV)}")

    # --- negative controls ---
    with tempfile.TemporaryDirectory(prefix="f_neg_") as td:
        tmp = Path(td)
        # 1) one value changed -> generator --check nonzero
        one = tmp / "books_mutated.tsv"
        raw = (DATA / "books.tsv").read_text(encoding="utf-8")
        assert "000c7b33" in raw
        one.write_text(raw.replace("000c7b33", "000c7b34", 1), encoding="utf-8")
        proc = subprocess.run(
            [sys.executable, str(SCRIPTS / "gen_books_tsv.py"), "--check", "--out", str(one)],
            capture_output=True, text=True,
        )
        assert proc.returncode != 0, "1-value mutation was not detected"
        print(f"PASS neg_value_mutation: exit={proc.returncode} out={proc.stdout.strip() or proc.stderr.strip()}")

        # 2) duplicate formid -> precheck data-table check nonzero
        dup = tmp / "dup"
        dup.mkdir()
        for fn in ("books.tsv", "formids.tsv", "pixel_runs.tsv", "sound_records.tsv"):
            shutil.copy2(DATA / fn, dup / fn)
        blines = (dup / "books.tsv").read_text(encoding="utf-8").splitlines()
        blines.append(blines[1])
        (dup / "books.tsv").write_text("\n".join(blines) + "\n", encoding="utf-8")
        flines = (dup / "formids.tsv").read_text(encoding="utf-8").splitlines()
        flines.append(flines[1])
        (dup / "formids.tsv").write_text("\n".join(flines) + "\n", encoding="utf-8")
        errs = precheck.data_table_failures(dup)
        assert all("duplicate key" in e for e in errs) and len(errs) >= 2, errs
        print(f"PASS neg_formid_duplicate: errors={len(errs)} first={errs[0]}")

        # 3) empty evidence -> precheck data-table check nonzero
        ev = tmp / "ev"
        ev.mkdir()
        for fn in ("books.tsv", "formids.tsv", "pixel_runs.tsv", "sound_records.tsv"):
            shutil.copy2(DATA / fn, ev / fn)
        blines = (ev / "books.tsv").read_text(encoding="utf-8").splitlines()
        cells = blines[1].split("\t")
        cells[-1] = ""
        blines[1] = "\t".join(cells)
        (ev / "books.tsv").write_text("\n".join(blines) + "\n", encoding="utf-8")
        errs = precheck.data_table_failures(ev)
        assert len(errs) == 1 and "empty evidence" in errs[0], errs
        print(f"PASS neg_evidence_empty: errors={len(errs)} first={errs[0]}")

    print("F DATA TABLES: ALL PASS")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
