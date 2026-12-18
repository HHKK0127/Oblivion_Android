id: v1000
title: v1000 — v954 主張監査と corpus claims の照合（reconciliation）・backfill 計画
claim: v954_claim_audit.tsv の全 50,757 行を現行 corpus の claims 36,684 件へ照合し、mapped 36,672 / target_missing（backfill 対象）14,085 / 差 0 を確認した
status: confirmed
kind: 記録
targets: tmp/re/v954_claim_audit.tsv, tmp/re/v904_img_rules.md, tmp/re/v928_facegen_struct.md, tmp/re/v944_pack_states.md
evidence: docs/evidence/308/b_reconciliation.log
created: 2026-12-18

# v1000 — v954 主張監査の照合（reconciliation）と claims backfill 計画

計測日: 2026-12-18。指示書 B（read-only）。corpus・v954・idmap・台帳は変更していない。

## 事実

### 入力と解決

- `tmp/re/v954_claim_audit.tsv`: 物理行 50,758（ヘッダ 1 行 + データ 50,757 行）。データ行をタブ分割すると全行 5 列、id は `v954-000001`..`v954-050757` の連番で欠落 0。
- file 列: ユニーク 777 ファイル。777 ファイルすべてが `tmp/re/` に現存し、全 50,757 行が direct 解決（idmap 使用 0、x 改名解決 0、`file_unresolved` 0）。
- 台帳 `state: void` は 13 行あるが、v954 の解決先・展開先への void ヒットは 0（`void_hit` = 0）。
- hub 展開: 現存 hub は 3 件。`v904_img_rules.md`（104 行）→ 7 子、`v928_facegen_struct.md`（113 行）→ 4 子、`v944_pack_states.md`（425 行）→ 4 子。展開対象は計 642 行。collapse 済み 5 件（v521/v779/v284/v347/v349）は親ファイルの claims をそのまま使用（展開なし）。
- 照合先の target ファイルは 789 件（777 − hub 3 + 子 15）。うち claims 要素を持つファイルは 627 件、claims 総数は 36,684 件。
- text 正規化: claims テキストは YAML/JSON エスケープを解除し、v954 側と同じく連続空白を 1 個化して前後を trim した。対応は完全一致 → 先頭 40 文字の前方一致の順（実測: 完全一致 36,672、前方一致 0）。同一 text は未使用 seq を昇順に消費し、ファイルをまたぐ同一 text は duplicate にしない。

### 照合結果と検算

```text
reason            count
mapped            36672
target_missing    14085
duplicate             0
malformed             0
file_unresolved       0
---------------------
合計              50757
未説明                0
```

- 検算: mapped 36,672 + backfill（= target_missing）14,085 + duplicate 0 + malformed 0 = 50,757（実測行数と一致）。未説明行 0。
- mapped の内訳: confirmed 125 / refuted 8 / hypothesis 36,539（v954 md の status と照合し不一致 0）。confirmed 127 / refuted 8 / hypothesis 50,622 の合計も v954 md と一致。
- `duplicate` 0: v954 内に同一正規化 text の重複行は 20 ファイル 97 行あるが、該当ファイルの claims 側にも同数（同順）の要素があり、すべて未使用 seq 消費で mapped になった。
- `malformed` 0: text が空の行は 0。

### backfill 計画

- `tmp/re/v1000_claim_backfill.tsv`: 14,085 行（target_missing 全件）、168 file_id。status は confirmed 2 / refuted 0 / hypothesis 14,083。
- seq は file_id ごとに既存 claims の最大 seq + 1 から連番（既存 claims のない 162 ファイルは 1 開始）。全 168 file_id で既存 seq と重複なしを確認。
- 将来 corpus へ挿入する claims の `target` は `-`（プレースホルダ）、`target_kind` は `other` 想定。本作業では corpus を変更していない。
- backfill 件数の上位:

```text
file_id  rows
v005      472
v773      383
v242      287
v050      273
v157      253
v133      252
v017      242
v888      241
v051      234
v038      231
```

- 既存 claims があるファイルへの backfill は 6 ファイル 14 行（v126=1, v192=1, v306=3, v402=7, v504=1, v555=1）。残り 14,071 行は claims 要素のない 162 ファイル分。

### confirmed の欠落 2 件

```text
row_id       file:line                              resolution
v954-034079  v664_label_color_and_scale.md:40        backfill (backfill.tsv v664 seq=9)
v954-034089  v664_label_color_and_scale.md:52        backfill (backfill.tsv v664 seq=19)
```

- 1 件目 `v954-034079`（line 40、status=confirmed、経路=backfill）:

```text
00582029  d9059800a400   fld dword ptr [0xa40098]   ; = 255.0f
```

- 2 件目 `v954-034089`（line 52、status=confirmed、経路=backfill）:

```text
- `0xA40098` = `00007f43` = **255.0f**。→ 既定は `red=green=blue=alpha=255.0`（不透明の白）。
```

- 2 件とも `v664_label_color_and_scale.md` に claims 要素が付いていないことによる target_missing。confirmed 127 件の解決は mapped 125 + backfill 2。

### corpus 側の未消費 claims 12 件

行側の mapped で消費されなかった既存 claims は 12 件（corpus は未変更）。内訳は、引用符の欠落またはエスケープ差で text が一致しないもの 10 件、`v306` の複数行結合 1 件、バックスラッシュ差 1 件。

```text
claim_uid  target    内容
v192#18    0x38      先頭の引用符が欠落
v306#106   0x4943A0  3 行が 1 要素へ結合（row 240-242 相当）
v402#12    006c6140  引用符が欠落
v402#13    0070fb40  引用符が欠落
v402#14    0070fb90  引用符が欠落
v402#15    00715910  引用符が欠落
v402#16    0xA51C18  引用符が欠落
v402#17    0xA51C18  引用符が欠落
v402#18    0x38      引用符が欠落
v504#8     0xa4      バックスラッシュのエスケープ差
v555#70    0xFA2     引用符のエスケープ差
v126#79    0x434     先頭の引用符が欠落
```

- これらに対応する v954 行は target_missing として backfill に計上済み。corpus 側の当該 text は修正していない（読取専用）。

### 陰性対照（実測）

```text
対照                        条件                                 mapped   target_missing  差
a 正規化を外す              生 YAML text と生 v954 行で照合      35,806       14,951       -866
  （参考）空白正規化のみ外す  エスケープ解除後・空白未正規化       36,672       14,085         0
c hub 展開を外す            親ファイルのみで照合                 36,030       14,727       -642
b idmap 不使用（合成複製）  v954-002686 を v13 形式へ書換           -            -          +1 file_unresolved
```

- a: 正規化（YAML エスケープ解除＋連続空白 1 個化＋trim）を外すと mapped 36,672 → 35,806（-866）、target_missing 14,085 → 14,951（+866）。参考として空白 1 個化・trim だけを外した場合は 36,672 のままで、現 corpus の claims は v954 行を空白そのまま保持しているため差はエスケープ解除に由来する。
- c: hub 展開を外すと mapped 36,672 → 36,030（-642）、target_missing 14,085 → 14,727（+642）。内訳: v904 104 行 / v928 113 行 / v944 425 行がすべて target_missing へ落ちる。
- b: 残存 short id は 0 行（v954 の file 列に zero_pad 旧名は 0）。代用として 1 行 `v954-002686` の file を `v13_saveinifiles_basetype.md` に書き換えた複製で実測: idmap 使用で file_unresolved 0、idmap 不使用で file_unresolved 1（差 +1）。idmap で `v013_saveinifiles_basetype.md` に解決することを確認。

### precheck 緩和とテスト

- `scripts/precheck.py`: claims 要素の target 欠落検査で `target: -` を有効（空文字・欠落は FAIL のまま）。
- `scripts/test_precheck_v2.py`: `positive_dash_target` PASS、`neg_claims_target_dash_empty` PASS（claims 要素に target 欠落で失敗）、既存 5 陰性対照 + 陽性対照も PASS。結果は `V2 NEGATIVE CONTROLS: ALL PASS`、EXIT=0。
- `scripts/test_precheck_frontmatter.py`: `FRONTMATTER NEGATIVE CONTROLS: ALL PASS`、EXIT=0。

## 判定

- 条件: 実測行数 50,757 = PASS（`v954_claim_audit.tsv` 物理行 50,758 − ヘッダ 1）。
- 条件: 検算 mapped 36,672 + backfill 14,085 + duplicate 0 + malformed 0 = 50,757、未説明 0 = PASS。
- 条件: confirmed 欠落 2 件 = PASS（`v954-034079` と `v954-034089`、いずれも backfill）。
- 条件: file_unresolved 0（全行 direct 解決） = PASS。
- 条件: 陰性対照 3 種すべて差あり = PASS（a -866、b +1、c -642）。
- 条件: backfill 14,085 件（1 万台） = PASS。

## 未確認 / 次

- backfill の corpus への適用は未実施（本作業は読取専用・計画出力のみ）。適用時の target `-` / target_kind `other` の扱いは人間裁定待ち。
- 未消費 claims 12 件の text 修正は未実施（corpus 変更禁止）。backfill 適用時に重複整理が必要。
- commit / push は未実施（親セッションが行う）。
