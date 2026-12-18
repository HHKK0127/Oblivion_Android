#!/usr/bin/env python3
"""Shared helpers for the F data-table generators (books/formids/pixel_runs/sound_records)."""
from __future__ import annotations

import argparse
import hashlib
import os
import tempfile
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
DATA = ROOT / "docs" / "data"


def tsv_bytes(header: list[str], rows: list[list[str]]) -> bytes:
    out = ["\t".join(header)]
    for i, row in enumerate(rows, 2):
        if len(row) != len(header):
            raise ValueError(f"row {i}: width {len(row)} != {len(header)}")
        cells = []
        for cell in row:
            s = str(cell)
            if any(ch in s for ch in ("\t", "\r", "\n")):
                raise ValueError(f"row {i}: control character in cell: {s[:60]!r}")
            cells.append(s)
        out.append("\t".join(cells))
    return ("\n".join(out) + "\n").encode("utf-8")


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


def run_generator(name: str, header: list[str], rows: list[list[str]],
                  validate_fn, argv=None) -> int:
    ap = argparse.ArgumentParser(description=f"Generate docs/data/{name}")
    ap.add_argument("--out", type=Path, default=DATA / name)
    ap.add_argument("--check", action="store_true")
    args = ap.parse_args(argv)
    errors = validate_fn(rows)
    if errors:
        for e in errors:
            print(f"{name}: ERROR: {e}")
        return 2
    data = tsv_bytes(header, rows)
    if args.check:
        path = args.out
        if not path.is_file() or path.read_bytes() != data:
            print(f"{name}: CHECK FAILED ({path})")
            return 2
        print(f"{name}: CHECK OK rows={len(rows)} bytes={len(data)} "
              f"sha256={hashlib.sha256(data).hexdigest()}")
        return 0
    write_atomic(args.out, data)
    print(f"{name}: WROTE {args.out} rows={len(rows)} bytes={len(data)} "
          f"sha256={hashlib.sha256(data).hexdigest()}")
    return 0
