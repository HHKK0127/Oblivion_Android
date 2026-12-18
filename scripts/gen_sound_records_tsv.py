#!/usr/bin/env python3
"""Generate docs/data/sound_records.tsv from the SOUN representative table in v970 MD."""
from __future__ import annotations

import re
import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
sys.path.insert(0, str(Path(__file__).resolve().parent))
import f_data_common as common  # noqa: E402

SOURCE = ROOT / "tmp/re/v970_sound_paths.md"
HEADERS = ["formid", "editor_id", "record_type", "sndx_size", "sndd_size",
           "flags", "path", "sndx_hex", "min_attenuation", "max_attenuation",
           "freq_adjust", "unknown3", "unknown6", "static_attenuation",
           "stop_time", "start_time", "evidence"]
EVIDENCE = "tmp/re/v970_sound_paths.md#1-b"


def parse_source() -> list[dict]:
    lines = SOURCE.read_text(encoding="utf-8").splitlines()
    start = next((i for i, l in enumerate(lines) if "代表実データ" in l), None)
    if start is None:
        raise ValueError("v970 representative SOUN block heading not found")
    fence = next((i for i in range(start, len(lines)) if lines[i].strip() == "```text"), None)
    end = next((i for i in range(fence + 1, len(lines)) if lines[i].strip() == "```"), None)
    if fence is None or end is None:
        raise ValueError("v970 representative SOUN block fence not found")
    recs = []
    cur = None
    for line in lines[fence + 1:end]:
        m = re.match(r"^(\S+)\s+0x([0-9A-Fa-f]{8})\s+FNAM='([^']*)'\s*$", line)
        if m:
            cur = {"editor_id": m.group(1), "formid": f"{int(m.group(2), 16):08x}",
                   "path": m.group(3), "raw": []}
            recs.append(cur)
            continue
        if cur is not None and line.strip():
            cur["raw"].append(line.strip())
    if not recs:
        raise ValueError("no representative SOUN records parsed")
    for rec in recs:
        text = " ".join(rec.pop("raw"))
        m = re.search(r"SNDX\s*=\s*([0-9A-Fa-f ]+)", text)
        rec["sndx_hex"] = "".join(m.group(1).split()).lower() if m else ""
        kv = dict(re.findall(r"(\w+)=([^\s]+)", text))
        if "flags" not in kv:
            raise ValueError(f"flags missing for {rec['editor_id']}")
        rec["flags"] = f"0x{int(kv['flags'], 16):04x}"

        def num(name: str) -> str:
            v = kv.get(name, "")
            m2 = re.match(r"^0x[0-9A-Fa-f]+\((\d+)\)$", v)
            if m2:
                return m2.group(1)
            if re.fullmatch(r"\d+", v):
                return v
            if re.fullmatch(r"0x[0-9A-Fa-f]+", v):
                return str(int(v, 16))
            return ""

        fields = {
            "min_attenuation": num("min"),
            "max_attenuation": num("max"),
            "freq_adjust": num("freq"),
            "unknown3": num("unk"),
            "unknown6": num("unk2"),
            "static_attenuation": num("static"),
            "stop_time": num("stop"),
            "start_time": num("start"),
        }
        has_sndx = bool(rec["sndx_hex"]) or any(fields[k] for k in
                                               ("static_attenuation", "stop_time", "start_time"))
        rec["sndx_size"] = "12" if has_sndx else "0"
        rec["sndd_size"] = "0"
        rec.update(fields)
    return recs


def build_rows() -> list[list[str]]:
    recs = parse_source()
    rows = []
    for r in recs:
        rows.append([
            r["formid"], r["editor_id"], "SOUN", r["sndx_size"], r["sndd_size"],
            r["flags"], r["path"], r["sndx_hex"], r["min_attenuation"],
            r["max_attenuation"], r["freq_adjust"], r["unknown3"], r["unknown6"],
            r["static_attenuation"], r["stop_time"], r["start_time"], EVIDENCE,
        ])
    return rows


def validate_rows(rows: list[list[str]]) -> list[str]:
    errors = []
    if len(rows) != 4:
        errors.append(f"expected 4 representative records, got {len(rows)}")
    if len({r[0] for r in rows}) != len(rows):
        errors.append("duplicate formid")
    for r in rows:
        if not re.fullmatch(r"[0-9a-f]{8}", r[0]): errors.append(f"bad formid {r[0]}")
        if not r[1] or r[2] != "SOUN" or not r[6]: errors.append(f"bad identity {r[0]}")
        if r[3] != "12" or r[4] != "0": errors.append(f"bad sndx/sndd size {r[0]}")
        if not re.fullmatch(r"0x[0-9a-f]{4}", r[5]): errors.append(f"bad flags {r[0]}")
        if not r[16]: errors.append(f"empty evidence {r[0]}")
    by = {r[0]: r for r in rows}
    for fid, flags, static in [("0017d40a", "0x0021", "1542"),
                               ("0005947d", "0x0001", "176"),
                               ("00067d93", "0x0001", "1145"),
                               ("00068b99", "0x0050", "2599")]:
        r = by.get(fid)
        if r is None or r[5] != flags or r[13] != static:
            errors.append(f"flags/static mismatch {fid}")
    return errors


def main(argv=None) -> int:
    try:
        rows = build_rows()
    except Exception as exc:
        print(f"sound_records.tsv: ERROR: {exc}", file=sys.stderr)
        return 2
    return common.run_generator("sound_records.tsv", HEADERS, rows, validate_rows, argv)


if __name__ == "__main__":
    raise SystemExit(main())
