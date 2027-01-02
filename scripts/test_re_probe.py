#!/usr/bin/env python3
"""Positive/negative controls for scripts/re_probe.py (synthetic PE fixture)."""
from __future__ import annotations

import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "scripts" / "re_probe.py"
sys.path.insert(0, str(ROOT / "scripts"))
import re_probe  # noqa: E402


def run_cli(*args: str) -> subprocess.CompletedProcess[str]:
    return subprocess.run(
        [sys.executable, str(SCRIPT), *args],
        capture_output=True,
        text=True,
    )


def check(label: str, ok: bool, detail: str, fails: int) -> int:
    print(("PASS" if ok else "FAIL"), label, detail)
    return fails + (0 if ok else 1)


def main() -> int:
    fails = 0
    data, info = re_probe._build_pe_fixture()
    with tempfile.TemporaryDirectory(prefix="re_probe_test_") as td:
        pe = Path(td) / "fixture.exe"
        pe.write_bytes(data)
        objdump = Path(td) / "dis.txt"
        objdump.write_text(
            "  401000:\t90                   \tnop\n"
            "  401001:\t68 d8 a0 06 00       \tpush   0x6a0d8\n"
            "  401006:\tc3                   \tret\n",
            encoding="utf-8",
        )
        hello = hex(info["hello"])
        vtable = hex(info["vtable"])

        r = run_cli("--pe", str(pe), "str", hello)
        ok = r.returncode == 0 and "'hello'" in r.stdout
        fails = check("str_positive", ok, f"rc={r.returncode} out={r.stdout.strip()!r}", fails)

        r = run_cli("--pe", str(pe), "rtti", vtable)
        ok = r.returncode == 0 and ".?AVFoo@@" in r.stdout
        fails = check("rtti_positive", ok, f"rc={r.returncode} out={r.stdout.strip()!r}", fails)

        r = run_cli("--pe", str(pe), "bytes", hello, "4")
        ok = r.returncode == 0 and r.stdout.strip() == "68 65 6c 6c"
        fails = check("bytes_positive", ok, f"rc={r.returncode} out={r.stdout.strip()!r}", fails)

        ptr = hex(info["hello"] + 0xA0)
        r = run_cli("--pe", str(pe), "find-ptr", ptr)
        ok = r.returncode == 0 and "hits=1" in r.stdout
        fails = check("find_ptr_positive", ok, f"rc={r.returncode} out={r.stdout.strip()!r}", fails)

        r = run_cli("--pe", str(pe), "pe-info")
        ok = r.returncode == 0 and ".rdata" in r.stdout and "image_base\t0x400000" in r.stdout
        fails = check("pe_info_positive", ok, f"rc={r.returncode}", fails)

        r = run_cli("--objdump", str(objdump), "disasm", "0x401001", "0x401006")
        lines = r.stdout.strip().splitlines()
        ok = r.returncode == 0 and len(lines) == 1 and "push" in lines[0]
        fails = check("disasm_range", ok, f"rc={r.returncode} lines={len(lines)}", fails)

        r = run_cli("--objdump", str(objdump), "xref", "0x6a0d8")
        ok = r.returncode == 0 and "push" in r.stdout and "xrefs=1" in r.stdout
        fails = check("xref_positive", ok, f"rc={r.returncode} out={r.stdout.strip()!r}", fails)

        r = run_cli("--pe", str(pe), "rtti", "0x401004")
        ok = r.returncode == 2 and "no RTTI" in r.stderr
        fails = check("rtti_negative", ok, f"rc={r.returncode} err={r.stderr.strip()!r}", fails)

        r = run_cli("--pe", str(pe), "bytes", "0x7fffffff", "4")
        ok = r.returncode == 2 and "unmapped" in r.stderr
        fails = check("unmapped_negative", ok, f"rc={r.returncode} err={r.stderr.strip()!r}", fails)

        r = run_cli("--objdump", str(objdump), "xref", "0x999999")
        ok = r.returncode == 0 and "xrefs=0" in r.stdout
        fails = check("xref_negative", ok, f"rc={r.returncode} out={r.stdout.strip()!r}", fails)

        bad = Path(td) / "bad.bin"
        bad.write_bytes(b"not a pe file")
        r = run_cli("--pe", str(bad), "pe-info")
        ok = r.returncode == 2 and "re_probe:" in r.stderr
        fails = check("bad_pe_negative", ok, f"rc={r.returncode} err={r.stderr.strip()!r}", fails)

    print("RE PROBE CONTROLS:", "ALL PASS" if fails == 0 else f"{fails} FAIL")
    return 1 if fails else 0


if __name__ == "__main__":
    raise SystemExit(main())
