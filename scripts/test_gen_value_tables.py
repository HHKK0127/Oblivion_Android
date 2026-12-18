#!/usr/bin/env python3
"""Positive and negative controls for scripts/gen_value_tables.py."""
from __future__ import annotations
import importlib.util, os, shutil, tempfile
from contextlib import contextmanager
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent
spec = importlib.util.spec_from_file_location("gen_value_tables", ROOT / "scripts/gen_value_tables.py")
mod = importlib.util.module_from_spec(spec)
spec.loader.exec_module(mod)

SOURCES = [
    "v926_biped_slots.md", "v936_attach_nodes.md", "v945_anim_groups.md",
    "v980_facegen_struct_s1.md", "v797_user_traits.md", "s50_gmst_rows3.json",
]

@contextmanager
def temp_sources(copy_mod=None, remove=None):
    d = Path(tempfile.mkdtemp(prefix="data_tsv_test_"))
    try:
        for name in SOURCES:
            src = mod.TMP / name
            dst = d / name
            if name == remove:
                continue
            if copy_mod and name == copy_mod[0]:
                shutil.copyfile(src, dst)
                dst.write_text(copy_mod[1](src.read_text(encoding="utf-8")), encoding="utf-8")
            else:
                os.symlink(src, dst)
        yield d
    finally:
        shutil.rmtree(d, ignore_errors=True)

def expect_error(label, fn):
    try:
        fn()
    except mod.DataError as e:
        print(f"PASS {label}: {e}")
        return True
    print(f"FAIL {label}: expected DataError")
    return False

def main() -> int:
    ok = True
    out1 = mod.generate()
    out2 = mod.generate()
    assert out1 == out2, "non-deterministic output"
    counts = {k: v.count(b"\n") - 1 for k, v in out1.items()}
    assert counts == {
        "biped_slots.tsv": 16, "attach_slots.tsv": 16, "anim_groups.tsv": 43,
        "facegen_sliders.tsv": 90, "user_traits.tsv": 10, "gmst_names.tsv": 2304,
    }, counts
    total = sum(len(v) for v in out1.values())
    assert total <= mod.MAX_BYTES
    print(f"PASS positive: counts={counts} total_bytes={total}")

    with temp_sources(remove="s50_gmst_rows3.json") as d:
        old = mod.TMP; mod.TMP = d
        try:
            ok &= expect_error("neg_missing_source", mod.generate)
        finally:
            mod.TMP = old
    with temp_sources(copy_mod=("v797_user_traits.md", lambda s: "\n".join(l for l in s.splitlines() if not l.startswith("| user7 |")))) as d:
        old = mod.TMP; mod.TMP = d
        try:
            ok &= expect_error("neg_row_count_mismatch", mod.generate)
        finally:
            mod.TMP = old
    old_limit = mod.MAX_BYTES
    mod.MAX_BYTES = 1024
    try:
        ok &= expect_error("neg_size_limit", mod.generate)
    finally:
        mod.MAX_BYTES = old_limit
    print("DATA TSV NEGATIVE CONTROLS: ALL PASS" if ok else "DATA TSV NEGATIVE CONTROLS: FAIL")
    return 0 if ok else 1

if __name__ == "__main__":
    raise SystemExit(main())
