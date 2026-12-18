#!/usr/bin/env python3
"""Generate docs/data/formids.tsv (validation records used by device/data checks)."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import f_data_common as common  # noqa: E402

HEADERS = ["formid", "record_type", "editor_id", "cell_or_worldspace", "role", "source_file"]
# formid is 8-digit lowercase hex (no 0x). cell_or_worldspace is empty when the
# source does not place a base record / cell in a worldspace.
ROWS = [
    ["000823be", "NPC_", "SEMdesi", "", "reference", "docs/evidence/293/README.md"],
    ["000823b6", "ACHR", "SEMdesiREF", "SEWorld (-1,2)", "reference", "docs/evidence/293/README.md"],
    ["00018fda", "NPC_", "SE02OrcAdventurer2", "", "reference", "docs/evidence/293/README.md"],
    ["00018fee", "ACHR", "SE02OrcAdventurer2Ref", "SETheFringe (-9,-1)", "reference", "docs/evidence/293/README.md"],
    ["000c47ec", "NPC_", "Maiqtheliar", "", "reference", "tmp/re/v924_npc_record_matrix.md"],
    ["0000aa5b", "ACHR", "MaiqREF", "", "reference", "tmp/re/v946_pack_residual.md"],
    ["00026b57", "ACHR", "VajhiraRef", "Tamriel (10,2)", "test_subject", "docs/evidence/293/README.md"],
    ["0001ec5d", "NPC_", "Vajhira", "", "test_subject", "docs/evidence/293/README.md"],
    ["0009823c", "ACHR", "HuntingTailRef", "Tamriel (10,2)", "test_subject", "docs/evidence/293/README.md"],
    ["00098295", "NPC_", "HuntingTail", "", "test_subject", "docs/evidence/293/README.md"],
    ["00023777", "CELL", "", "Tamriel persistent pseudo-cell", "reference", "docs/evidence/302/README.md"],
    ["000c535f", "ACHR", "", "Tamriel (14,7)", "reference", "docs/evidence/302/README.md"],
    ["000c5229", "NPC_", "BanditHighwayman03", "", "reference", "docs/evidence/302/README.md"],
    ["00002dab", "BOOK", "Dark11List", "", "reference", "docs/evidence/306/real_gpu_report.txt"],
    ["00088936", "BOOK", "TestQAScroll01", "", "reference", "docs/evidence/271/07_scroll_harness.md"],
    ["00001101", "BOOK", "MG05FingersBook", "", "reference", "tmp/re/v919_page_round.md"],
]


def build_rows() -> list[list[str]]:
    return [list(r) for r in ROWS]


def validate_rows(rows: list[list[str]]) -> list[str]:
    errors = []
    if len(rows) != len(ROWS):
        errors.append(f"row count {len(rows)} != {len(ROWS)}")
    if len({r[0] for r in rows}) != len(rows):
        errors.append("duplicate formid")
    for i, r in enumerate(rows, 2):
        if not re.fullmatch(r"[0-9a-f]{8}", r[0]):
            errors.append(f"row {i}: formid not 8-digit lowercase hex: {r[0]}")
        if r[1] not in ("NPC_", "ACHR", "BOOK", "CELL"):
            errors.append(f"row {i}: unexpected record_type: {r[1]}")
        if r[4] not in ("test_subject", "reference"):
            errors.append(f"row {i}: bad role: {r[4]}")
        if not r[5] or not (ROOT / r[5]).is_file():
            errors.append(f"row {i}: missing source_file: {r[5]}")
    names = {r[0] for r in rows}
    for required in ("000823be", "00018fda", "000c47ec", "00026b57", "0009823c",
                     "00023777", "00002dab", "00088936"):
        if required not in names:
            errors.append(f"missing required formid: {required}")
    return errors


def main(argv=None) -> int:
    return common.run_generator("formids.tsv", HEADERS, build_rows(), validate_rows, argv)


if __name__ == "__main__":
    raise SystemExit(main())
