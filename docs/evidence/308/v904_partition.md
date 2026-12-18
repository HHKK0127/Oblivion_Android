# v904 分割 区画案（裁定 8 単独試作）

計測日: 2026-12-18。対象: `tmp/re/v904_img_rules.md`（第1層、claims 104、H2 12 節）。
規則: H2 節単位。隣接節を子が 8 主張以上または 40 行以上になるまで併合。子が 12 件超なら隣接最小組を併合（今回は 8 子で上限内）。refuted は hub に専用索引表。`part:` 不使用。

## H2 節一覧（本文・front-matter 除く）

```text
idx  lines  claims  heading
0    22     11      R1 — IMG は 1 行として高さを積む
1    13      2      R2 — 列幅を超える画像ははみ出させる
2    11      1      マーカー（land 時に出す）
3     9      0      オラクル（同時に land）
4    10      1      集合
5    39     17      追記（同じ日に 3 箇所を実読）
6    38     14      追記2（R1 の合計式は未決・オラクルは書かない）
7    39     13      追記3（合計式の確定とガードの所在）
8    47     21      追記4（式の改訂: `acc + 35 + H`、境界 646）— 追記3の `acc + H` を撤回
9    22      5      追記5（式の最終裁定: `acc + 0`）— 追記4の `acc + 35 + H` を撤回
10   19      8      追記6（Lane 1: 折る側の空行ガードは「有り（実質）」）
11   21     11      追記7（provisional 10 冊のマーカー期待値・ESM 属性から）
```

## 区画（子 8 件、v972..v979）

```text
child  H2 idx         claims  H2 lines  child body lines  status      targets  criterion
v972   0               11      22        27 (preamble 5 含む) hypothesis  11       claims>=8
v973   1,2,3,4          4      43        43                 hypothesis   4       lines>=40
v974   5               17      39        39                 hypothesis  14       claims>=8
v975   6               14      38        38                 hypothesis  12       claims>=8
v976   7               13      39        39                 hypothesis  10       claims>=8
v977   8               21      47        47                 hypothesis  17       claims>=8
v978   9,10            13      41        41                 hypothesis   9       claims>=8
v979   11              11      21        21                 hypothesis  11       claims>=8
```

- 子の `title` は節見出しをそのまま使い、併合子は ` / ` で連結。`claim` は title と同値。
- 子の `status` は親からコピーせず、子の claims 内訳から算出（全 confirmed のみ confirmed、全 refuted のみ refuted、混在・hypothesis は hypothesis。今回の 8 子はすべて混在または hypothesis のみのため hypothesis）。
- 子の `targets` は子の claims の target を初出順で列挙、`evidence` は子本文の証拠タグ + `v954_claim_audit.tsv`。空の子は 0 件。
- 先頭の preamble（# / 計測日 / 導入 5 行）は本文欠落を避けるため v972 の先頭へ移した。パーティション再構成は元本文と完全一致（9542 B）。

## refuted 専用索引（hub）

```text
target    child  reason
0x57815a  v972   0x57815a の実命令は 8b 7c 24 3c (mov edi,[esp+0x3c])。主張の mov BYTE [esp+0x13],1 (c6 44 24 13 01) は 0x578160。差分: 0x57815a→0x578160 (+6 B)。
```

- hub の索引表行数 = 1、子 claims 内の refuted 数 = 1（v972）。一致。

## 受入ログ

- `docs/evidence/308/v904_acceptance.log`: children 8/8 実在、`parent: v904` 逆参照 8/8 一致、targets/evidence 非空 8/8、refuted 数一致、本文パーティション完全一致、frontmatter failures 0（corpus 802 件）。
- 無作為抽出 2 子（seed=20261218）: `v978`（追記5+6、targets 9 件・evidence `v954_claim_audit.tsv`）と `v972`（R1、targets 11 件・evidence `部分確定, v954_claim_audit.tsv`）を目視。いずれも単体で target と根拠が成立し、分割位置の作り直しは不要。
- `docs/evidence/308/v904_precheck.log`: `python3 scripts/precheck.py` → `precheck: OK (1 warning(s))` EXIT=0（WARN は他レーン `renderer.cpp` のみ）。
- 停止条件: 子 12 件超なし（8 件）、targets/evidence 空なし、H2 1 つ以下ではない、refuted 索引行数一致、precheck 0。

## 追記（裁定 9 併合 2026-12-18）

- 8 子 → 7 子。8 主張未満の `v973`(4) を直前の兄弟 `v972` に併合（`v973` は台帳 state: void / alias_of: v972、ファイル削除）。`v972` は 15 主張。子 12 上限内。詳細は `ruling9_merge_partition.md`。
