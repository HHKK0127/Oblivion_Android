# 裁定 11 collapse ログ（1 子 hub 5 件を通常ファイルへ戻す）

計測日: 2026-12-18。対象 5 hub（v521/v779/v284/v347/v349、各 1 子）を collapse。CI ゲート: `a0922c3b`（CI 確認後に commit）。

## 実測（collapse 前後のバイト一致・refuted 行数）

```text
parent  child  refuted_rows_before  claims  body_bytes  kind(restored)  body_eq_pre_split  split
v521    v989   0                    17      8582        裁定            True               none
v779    v991   0                    10      12296       確定            True               none
v284    v994   0                    9       12579       確定            True               none
v347    v996   0                    9       6033        裁定            True               none
v349    v998   0                    8       5426        裁定            True               none
```

- 5 件とも refuted 索引表は **0 行**。表ごと削除（本文に `## refuted 索引` なし）。子 id の張替は不要。
- 親 frontmatter: id 維持、kind: hub を解除して pre-split の元 kind に復帰（v521=裁定 / v779=確定 / v284=確定 / v347=裁定 / v349=裁定）、`split: none`、`children` 行削除、`claims` は子の claims 配列をそのまま移動（claims status 変更なし）。
- 本文は子本文をそっくり親へ戻し、pre-split 原本（`e413661e`）本文と完全一致（文字列・バイト一致）。子ファイル 5 件は削除。
- 台帳: 子 5 件は state=void / alias_of=親 id、親 5 行の kind を元 kind に更新。void 合計 13（旧 8 + 5）、行数 824 のまま。
- `v971_split_plan.tsv`: 対象 5 行を `split_collapsed`（planned_children=0）に更新。
- 残存 hub 3 件（v904=7 子、v928=4 子、v944=4 子）の children 実在・parent 逆参照は全件一致。
- corpus ファイル数: 822（分割後）→ 814（裁定 9 併合）→ **809**（collapse で子 5 削除）。

## 受入

- `docs/evidence/308/ruling11_acceptance.log`: all_ok True（hub kind/children 不可、split none、claims>=8、子不在、refuted index 除去、元本文一致、残存 hub parent 逆参照、ledger void 13、corpus 809 fm failures 0）。
- `docs/evidence/308/ruling11_precheck.log`: `python3 scripts/precheck.py` → `precheck: OK (1 warning(s))` EXIT=0（WARN は他レーン renderer.cpp のみ）。
- `scripts/test_precheck_v2.py` ALL PASS / `scripts/test_precheck_frontmatter.py` ALL PASS。
