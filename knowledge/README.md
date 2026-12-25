# knowledge/ — AI-readable derived claim logs

This directory is a derived index, not the canonical source. The original
Markdown reports under `tmp/re/` and the evidence files under `docs/evidence/`
remain unchanged and take precedence.

## Layout

- `knowledge/<topic>/claims.jsonl` — one JSON object per line, one claim per
  record. The current RE corpus is exported to `knowledge/re/claims.jsonl`.
- Records are generated from `tmp/re` front-matter by
  `python3 scripts/gen_claims_jsonl.py`; do not edit the JSONL by hand.
- New analysis should add a `claims:` list (one atomic claim per entry) to the
  original Markdown front-matter, then regenerate the JSONL.

## Record schema (fixed keys)

```json
{
  "id": "v1043-001",
  "source_file": "tmp/re/v1043_combat_magic_formula_audit.md",
  "source_line": 19,
  "source_kind": "claims_array",
  "status": "confirmed",
  "statement": "one atomic claim",
  "targets": ["0x547070"],
  "certainty": ["確定(命令)"],
  "kind": "確定",
  "title": "v1043 — ...",
  "tickets": ["#245"],
  "created": "2026-12-25"
}
```

- `source_kind`: `claims_array` for entries from a `claims:` list,
  `claim_scalar` for legacy files that only have the scalar `claim:` field.
  Legacy scalar records are aggregate; new work should split into `claims` so
  each record is one claim.
- `status`: follows the existing front-matter vocabulary
  (`confirmed` / `hypothesis` / `refuted`).
- `targets`: addresses/form IDs parsed from the claim target; `-` becomes `[]`.
- `certainty`: the front-matter `evidence` tokens (e.g. `確定(命令)`), kept
  verbatim. They are not file paths; use `source_file` + `source_line` to read
  the original evidence.
- `tickets`: `#NNN` tokens found in the title/statement.

## Verification

```sh
python3 scripts/gen_claims_jsonl.py --check
python3 scripts/precheck.py
```

## Provenance rule

The original file is immutable evidence: JSONL records point back via
`source_file` + `source_line`. Do not delete or paraphrase away the original
Markdown when adding a JSONL projection. If a claim changes, update the
original Markdown first, then regenerate the JSONL.
