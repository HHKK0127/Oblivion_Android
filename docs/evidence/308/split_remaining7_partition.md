# 裁定 8 残り 7 件 分割 区画案（第1層 v928/v944、第2層 5 件）

計測日: 2026-12-18。規則: H2 節を先頭から隣接併合し、子が 8 主張以上または 40 行以上で区切る。末尾に残った節は後方に併合せず最終子とする。子 12 件超は隣接最小組の併合（今回最大 5 子で不要）。refuted は hub 専用索引表。`part:` 不使用。H2 が 1 つ以下のファイルは 0 件。

## 区画一覧（20 子、v980..v999）

```text
parent  decision    H2  groups(idx:claims/lines)                         children
v928    split_done  6   0+1:84/288, 2:10/51, 3+4:8/43, 5:11/35          v980..v983
v944    split_done  7   0+1:377/628*, 2:23/66, 3:10/25, 4:9/14, 5+6:6/18 v984..v988
v521    split_done  4   0+1:16/50, 2+3:1/16                              v989..v990
v779    split_done  5   0:7/50, 1+2+3+4:3/27                             v991..v992
v284    split_done  8   0+1:0/48, 2+3+4:8/55, 5+6+7:1/47                 v993..v995
v347    split_done  4   0+1+2:9/21*, 3:0/3                               v996..v997
v349    split_done  3   0+1:8/19, 2:0/3                                  v998..v999
```

\* v944 と v347 は preamble（H2 前）に 1 claim があり、先頭子へ帰属（v944: v984、v347: v996）。

## 子ファイル詳細

```text
child  parent  claims  H2 lines  status      targets  evidence
v980   v928      84      288    hypothesis  own      own
v981   v928      10       51    hypothesis  own      own
v982   v928       8       43    hypothesis  own      own
v983   v928      11       35    hypothesis  own      own
v984   v944     377      628    hypothesis  own      own  (preamble 含む)
v985   v944      23       66    hypothesis  own      own
v986   v944      10       25    hypothesis  own      own
v987   v944       9       14    hypothesis  own      own
v988   v944       6       18    hypothesis  own      own
v989   v521      16       50    hypothesis  own      own
v990   v521       1       16    hypothesis  own      own
v991   v779       7       50    hypothesis  own      own
v992   v779       3       27    hypothesis  own      own
v993   v284       0       48    hypothesis  parent   own  (0 claim のため targets は親継承)
v994   v284       8       55    hypothesis  own      own
v995   v284       1       47    hypothesis  own      own
v996   v347       9       21    hypothesis  own      own  (preamble 含む)
v997   v347       0        3    hypothesis  parent   own
v998   v349       8       19    hypothesis  own      own
v999   v349       0        3    hypothesis  parent   own
```

- ファイル名: `tmp/re/vNNN_<parent-slug>_s<k>.md`（例: `v980_facegen_struct_s1.md`, `v989_registry_map_ruling_s1.md`, `v996_bundle_bb_ruling_s1.md`）。
- title は子の H2 見出し（複数節は ` / ` 連結、見出し原文）。status は親から継承せず子 claims 内訳から算出（全子混在/hypothesis のため hypothesis）。
- targets は子 claims の target（0 claim 子 v993/v997/v999 のみ親 targets を継承）、evidence は子本文の証拠タグ + `v954_claim_audit.tsv`。空の子は 0 件。
- H2 末尾の残り節は後方併合せず最終子とした（v988=6/18, v990=1/16, v992=3/27, v997=0/3, v999=0/3）。1 ファイルの子は最大 5（v944）で 12 件上限内。

## refuted 索引（hub）

```text
parent  refuted_table_rows  child_refuted_claims  match
v928    1                   1 (v980)               True
v944    2                   2 (v984)               True
v521    0                   0                      True
v779    0                   0                      True
v284    0                   0                      True
v347    0                   0                      True
v349    0                   0                      True
```

## 受入ログ

- `docs/evidence/308/split_remaining7_acceptance.log`: 子 20/20 実在・parent 逆参照 20/20 一致、targets/evidence 非空 20/20、7 hub の refuted 索引行数一致、7 ファイルの本文パーティションが元本文と完全一致、ランダム 2 子（seed=20261218: `v992`, `v980`）を目視確認。単体で targets/evidence が成立し、境界修正は不要。
- `docs/evidence/308/split_remaining7_precheck.log`: `python3 scripts/precheck.py` → `precheck: OK (1 warning(s))` EXIT=0（WARN は他レーン `renderer.cpp` のみ）。
- corpus ファイル数: 794 + v904 子 8 + 残り 7 件の子 20 = **822**（frontmatter failures 0）。次番号 v1000。
- 停止条件: 子 12 件超なし（最大 5）、targets/evidence 空なし、H2 無しの hub 化なし、refuted 行数不一致なし、precheck 非ゼロなし。

## 追記（裁定 9 併合 2026-12-18）

- 20 子 → 13 子（v944 5→4: v988→v987、v521 2→1: v990→v989、v779 2→1: v992→v991、v284 3→1: v993/v995→v994、v347 2→1: v997→v996、v349 2→1: v999→v998。v928 4 のまま）。void 7 件は台帳 state: void / alias_of、ファイル削除。全 active 子 claims >= 8。詳細は `ruling9_merge_partition.md`。
