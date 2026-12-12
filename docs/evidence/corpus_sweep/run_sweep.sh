#!/usr/bin/env bash
# Phase A: parse every extracted NIF with nif-core's sweep example.
# Read-only over the corpus; one file is capped at 5 seconds.
set -u
cd "$(dirname "$0")/../../.."

BIN=rust/target/debug/examples/sweep
OUT=docs/evidence/corpus_sweep
mkdir -p "$OUT"
ALL="$OUT/all.tsv"
: > "$ALL"

find tools/BSAFileExtractor/extracted/meshes -iname '*.nif' -print0 |
while IFS= read -r -d '' f; do
    out=$(timeout 5s "$BIN" "$f" 2>&1)
    rc=$?
    line=$(printf '%s' "$out" | head -c 200 | tr '\n\r\t' '   ')
    if [ "$rc" -eq 0 ]; then
        printf '%s\tok\t%s\n' "$f" "$line" >> "$ALL"
    elif [ "$rc" -eq 124 ]; then
        printf '%s\ttimeout\t\n' "$f" >> "$ALL"
    elif [ "$rc" -eq 3 ]; then
        printf '%s\terr\t%s\n' "$f" "$line" >> "$ALL"
    else
        printf '%s\tpanic\trc=%s %s\n' "$f" "$rc" "$line" >> "$ALL"
    fi
done

wc -l "$ALL"
