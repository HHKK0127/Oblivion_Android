#!/usr/bin/env bash
# Phase A2: parse + every engine-facing accessor for every extracted NIF.
# 5 s cap per file; read-only. Writes accessor_all.tsv only.
set -u
cd "$(dirname "$0")/../../.."

BIN=rust/target/debug/examples/sweep_accessors
OUT=docs/evidence/corpus_sweep
ALL="$OUT/accessor_all.tsv"
: > "$ALL"

find tools/BSAFileExtractor/extracted/meshes -iname '*.nif' -print0 |
while IFS= read -r -d '' f; do
    out=$(timeout 5s "$BIN" "$f" 2>&1)
    rc=$?
    line=$(printf '%s' "$out" | tr '\n\r\t' '   ' | head -c 240)
    if [ "$rc" -eq 0 ]; then
        printf '%s\tok\t%s\n' "$f" "$line" >> "$ALL"
    elif [ "$rc" -eq 124 ]; then
        printf '%s\ttimeout\t%s\n' "$f" "$line" >> "$ALL"
    elif [ "$rc" -eq 3 ]; then
        printf '%s\tparse_err\t%s\n' "$f" "$line" >> "$ALL"
    elif printf '%s' "$out" | grep -q 'PARSE_OK'; then
        printf '%s\taccessor_fail\trc=%s %s\n' "$f" "$rc" "$line" >> "$ALL"
    else
        printf '%s\tparse_panic\trc=%s %s\n' "$f" "$rc" "$line" >> "$ALL"
    fi
done

wc -l "$ALL"
