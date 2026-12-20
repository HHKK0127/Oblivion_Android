#!/usr/bin/env python3
"""Positive/negative controls for scripts/check_original_artifacts.py (T-7)."""
from __future__ import annotations

import hashlib
import os
import subprocess
import sys
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
SCRIPT = ROOT / "scripts" / "check_original_artifacts.py"
HEADER = "name\tenv_path\tmd5\tsize_bytes\tnote\n"


def run_script(tsv: Path, env_extra: dict[str, str | None]):
    env = os.environ.copy()
    env.pop("OBLIVION_ALLOW_NO_REAL_DATA", None)
    env.pop("T7_CHECK_TEST_FILE", None)
    for k, v in env_extra.items():
        if v is None:
            env.pop(k, None)
        else:
            env[k] = v
    return subprocess.run(
        [sys.executable, str(SCRIPT), "--tsv", str(tsv)],
        capture_output=True, text=True, env=env,
    )


def main() -> int:
    fails = 0
    with tempfile.TemporaryDirectory(prefix="t7_check_") as td:
        d = Path(td)
        data = d / "fixture.bin"
        data.write_bytes(b"T7 fixture bytes v1\n")
        md5 = hashlib.md5(data.read_bytes()).hexdigest()
        size = data.stat().st_size
        tsv = d / "artifacts.tsv"
        tsv.write_text(
            HEADER
            + f"fixture.bin\tT7_CHECK_TEST_FILE\t{md5}\t{size}\tcontrol fixture\n",
            encoding="utf-8",
        )

        r = run_script(tsv, {"T7_CHECK_TEST_FILE": str(data)})
        ok = r.returncode == 0 and "OK: original artifacts verified (1/1)" in r.stdout
        print(("PASS" if ok else "FAIL"), "positive_match", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        flipped = d / "fixture_flipped.bin"
        b = bytearray(data.read_bytes())
        b[0] ^= 0x01
        flipped.write_bytes(bytes(b))
        r = run_script(tsv, {"T7_CHECK_TEST_FILE": str(flipped)})
        ok = r.returncode != 0 and "md5 expected=" in r.stdout and "FAIL" in r.stderr
        print(("PASS" if ok else "FAIL"), "negative_byte_flip", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        missing = d / "does-not-exist.bin"
        r = run_script(tsv, {"T7_CHECK_TEST_FILE": str(missing)})
        ok = r.returncode != 0 and "MISSING fixture.bin" in r.stdout
        print(("PASS" if ok else "FAIL"), "negative_missing_no_flag", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

        r = run_script(
            tsv,
            {"T7_CHECK_TEST_FILE": str(missing), "OBLIVION_ALLOW_NO_REAL_DATA": "1"},
        )
        ok = r.returncode == 0 and "INCONCLUSIVE: original artifacts missing" in r.stdout
        print(("PASS" if ok else "FAIL"), "negative_missing_with_flag", "rc=%d" % r.returncode)
        fails += 0 if ok else 1

    print(
        "ORIGINAL ARTIFACTS CHECK CONTROLS: %s"
        % ("ALL PASS" if fails == 0 else "FAILED (%d)" % fails)
    )
    return 0 if fails == 0 else 1


if __name__ == "__main__":
    raise SystemExit(main())
