id: v1000
title: v1000 — v954 主張監査と corpus claims の照合（reconciliation）・backfill 計画
claim: v954_claim_audit.tsv の全 50,757 行を現行 corpus の claims 36,684 件へ照合し、第3パス（緩和正規化）で残差 12 件を mapped に取り込み、mapped 36,684 / target_missing（backfill 対象）14,073 / 差 0 を確認した
status: confirmed
kind: 記録
targets: tmp/re/v954_claim_audit.tsv, tmp/re/v904_img_rules.md, tmp/re/v928_facegen_struct.md, tmp/re/v944_pack_states.md
evidence: docs/evidence/308/b_reconciliation.log, docs/evidence/308/b_pass3_relaxed.log
created: 2026-12-18

# v1000 — v954 主張監査の照合（reconciliation）と claims backfill 計画

計測日: 2026-12-18。指示書 B（read-only）＋裁定 15 第3パス（緩和正規化）。corpus・v954・idmap・台帳は変更していない。

## 事実

### 入力と解決

- `tmp/re/v954_claim_audit.tsv`: 物理行 50,758（ヘッダ 1 行 + データ 50,757 行）。データ行をタブ分割すると全行 5 列、id は `v954-000001`..`v954-050757` の連番で欠落 0。
- file 列: ユニーク 777 ファイル。777 ファイルすべてが `tmp/re/` に現存し、全 50,757 行が direct 解決（idmap 使用 0、x 改名解決 0、`file_unresolved` 0）。
- 台帳 `state: void` は 13 行あるが、v954 の解決先・展開先への void ヒットは 0（`void_hit` = 0）。
- hub 展開: 現存 hub は 3 件。`v904_img_rules.md`（104 行）→ 7 子、`v928_facegen_struct.md`（113 行）→ 4 子、`v944_pack_states.md`（425 行）→ 4 子。展開対象は計 642 行。collapse 済み 5 件（v521/v779/v284/v347/v349）は親ファイルの claims をそのまま使用（展開なし）。
- 照合先の target ファイルは 789 件（777 − hub 3 + 子 15）。うち claims 要素を持つファイルは 627 件、claims 総数は 36,684 件。
- 第1/2パス text 正規化: claims テキストは YAML/JSON エスケープを解除し、v954 側と同じく連続空白を 1 個化して前後を trim した。対応は完全一致 → 先頭 40 文字の前方一致の順（実測: 完全一致 36,672、前方一致 0）。同一 text は未使用 seq を昇順に消費し、ファイルをまたぐ同一 text は duplicate にしない。
- 第3パス（裁定 15）: 第1/2パスで残った `target_missing` 行だけに適用。解決先ファイルが同一（`armap targets` 内）かつ緩和正規化後の text が完全一致する未使用 claim を消費した。緩和正規化は、曲線引用符→直線、バッククォート除去、`\"` 等のエスケープ解除、行継続の結合、全角英数→半角、連続空白 1 個化＋trim。実データに合わせ比較キーでは直線引用符を除去し、`v306#106` に混入した埋め込み v954 TSV 継続行（`\tformid\nv954-...`）を切り離した。12 件すべてが mapped になった。

### 照合結果と検算

```text
reason            count
mapped            36684
target_missing    14073
duplicate             0
malformed             0
file_unresolved       0
---------------------
合計              50757
未説明                0
```

- 検算: mapped 36,684 + backfill（= target_missing）14,073 + duplicate 0 + malformed 0 = 50,757（実測行数と一致）。未説明行 0。
- corpus 側検算: corpus claims 36,684 + backfill 14,073 = 50,757。`backfill == target_missing` は True。
- mapped の status 内訳: confirmed 125 / refuted 8 / hypothesis 36,551（合計 36,684）。
- backfill の status 内訳: confirmed 2 / refuted 0 / hypothesis 14,071（合計 14,073）。
- refuted 合計: mapped 8 + backfill 0 = 8。第3パスで refuted は増減していない。
- `duplicate` 0: v954 内に同一正規化 text の重複行は 20 ファイル 97 行あるが、該当ファイルの claims 側にも同数（同順）の要素があり、すべて未使用 seq 消費で mapped になった。
- `malformed` 0: text が空の行は 0。

### 第2パス → 第3パス 差分

```text
reason            pass2    pass3   diff
mapped            36672    36684    +12
target_missing    14085    14073    -12
duplicate             0        0     +0
malformed             0        0     +0
file_unresolved       0        0     +0
合計              50757    50757     +0
backfill rows     14085    14073    -12
```

- `v1000_claim_reconciliation.tsv` の差分は 12 行だけ。いずれも `claim_uid_or_reason` 列が `target_missing` → claim uid に変わり、他の列は不変（パス2バックアップとの行単位差分で確認）。
- `v1000_claim_backfill.tsv` は 12 行減少（14,085 → 14,073）。他の件数（duplicate / malformed / file_unresolved / refuted）は動いていない。

### 第3パスで mapped へ繰り上がった 12 件

- 12 件の status はすべて `hypothesis`（refuted 0、confirmed 0）。
- 対応表（`\t` は `\\t`、改行は `\\n` で表示）:

```text
file_id	seq	v954_row	line	corpus_text	v954_text	status
v126	79	v954-000391	116	Application load error 整形 → MessageBoxA → `push 0; call [ebp-0x434]`=ExitProcess(0)）	"Application load error" 整形 → MessageBoxA → `push 0; call [ebp-0x434]`=ExitProcess(0)）	hypothesis
v192	18	v954-007493	50	TtWatchDog:FreeMem が隣接するため vtable ではない）, [esp+0x38]=0, [esp+0x3C]=0	"TtWatchDog:FreeMem" が隣接するため vtable ではない）, [esp+0x38]=0, [esp+0x3C]=0	hypothesis
v306	106	v954-016638	240	` を ch=1 に出すのみ。ch1=0x4943A0 no-op ＝ Warnings 書出なしに対する**反証経路は存在しない [確定負]**（深さ 4/180 関数スイープ＋帯 0x570000-0x574000 raw スキャンでファイル I/O 0 件）。[確定]\tformid\nv954-016639\tv306_warnings_path_evidence.md\t241\t3. **§4 残点「0xA37B78/0xA52A98 全文」の確定**:\tformid\nv954-016640\tv306_warnings_path_evidence.md\t242\t- `0xA37B78` = `DataHandler: unrecognized form\r\nLook in the %s file for more info.\r\n"`（68+NUL・参照 1 件 0x44F769）	"` を ch=1 に出すのみ。ch1=0x4943A0 no-op ＝ Warnings 書出なしに対する**反証経路は存在しない [確定負]**（深さ 4/180 関数スイープ＋帯 0x570000-0x574000 raw スキャンでファイル I/O 0 件）。[確定]	hypothesis
v402	12	v954-023232	39	State      ← FUN_006c6140(enum switch)  [this+0x44]	"State"      ← FUN_006c6140(enum switch)  [this+0x44]	hypothesis
v402	13	v954-023233	40	ArraySize  ← FUN_0070fb40(int)          [this+0xc]	"ArraySize"  ← FUN_0070fb40(int)          [this+0xc]	hypothesis
v402	14	v954-023234	41	Weight     ← FUN_0070fb90("%s = %g")    [this+0x1c]	"Weight"     ← FUN_0070fb90("%s = %g")    [this+0x1c]	hypothesis
v402	15	v954-023235	42	CycleType  ← FUN_00715910(enum)         [this+0x24]	"CycleType"  ← FUN_00715910(enum)         [this+0x24]	hypothesis
v402	16	v954-023236	43	Freq/"Begin"/"End"(0xA51C18)/"Last"(0xA79DD8) ← %g  [this+0x28/2c/30/34]	"Freq"/"Begin"/"End"(0xA51C18)/"Last"(0xA79DD8) ← %g  [this+0x28/2c/30/34]	hypothesis
v402	17	v954-023237	44	Offset/"Start"/"End"(0xA51C18)          [this+0x48/4c/50]	"Offset"/"Start"/"End"(0xA51C18)          [this+0x48/4c/50]	hypothesis
v402	18	v954-023238	45	WeightLast/"LastScaled"                 [this+0x38/3c]	"WeightLast"/"LastScaled"                 [this+0x38/3c]	hypothesis
v504	8	v954-026756	28	..\\TES Shared\\Magic\\EffectSettingCollection.cpp, 0xa4,	"..\\TES Shared\\Magic\\EffectSettingCollection.cpp", 0xa4,	hypothesis
v555	70	v954-028821	150	class=0xFA2 / "id"=0xFA8 / "stackingtype"=0xFA5 / "user3"=0xFB1 / "user4"=0xFB2 / "user9"=0xFB7	"class"=0xFA2 / "id"=0xFA8 / "stackingtype"=0xFA5 / "user3"=0xFB1 / "user4"=0xFB2 / "user9"=0xFB7	hypothesis
```

- confirmed 2 件（`v954-034079` = v664 seq 9、`v954-034089` = v664 seq 19）は 12 件に含まれないため backfill のまま。動かしていない。
- 第3パスによる未使用 claims の消費は 12 件ちょうどで、残存未消費 claims は 0 件。

### backfill 計画

- `tmp/re/v1000_claim_backfill.tsv`: 14,073 行（target_missing 全件）、163 file_id。status は confirmed 2 / refuted 0 / hypothesis 14,071。
- seq は file_id ごとに既存 claims の最大 seq + 1 から連番（既存 claims のない 162 ファイルは 1 開始）。全 163 file_id で既存 seq と重複なし・連続を確認。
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

- 既存 claims があるファイルへの backfill は 1 ファイル 2 行（v306=2、seq 109/110）。残り 14,071 行は claims 要素のない 162 ファイル分。

### confirmed の欠落 2 件

```text
row_id       file:line                              resolution
v954-034079  v664_label_color_and_scale.md:40        backfill (v664 seq=9)
v954-034089  v664_label_color_and_scale.md:52        backfill (v664 seq=19)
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

### 陰性対照（実測）

第1/2パス時点:

```text
対照                        条件                                 mapped   target_missing  差
a 正規化を外す              生 YAML text と生 v954 行で照合      35,806       14,951       -866
  （参考）空白正規化のみ外す  エスケープ解除後・空白未正規化       36,672       14,085         0
c hub 展開を外す            親ファイルのみで照合                 36,030       14,727       -642
b idmap 不使用（合成複製）  v954-002686 を v13 形式へ書換           -            -          +1 file_unresolved
```

第3パス:

```text
対照                                 結果
第3パス無効（pass2 のまま）          mapped=36,672 / target_missing=14,085 / backfill=14,085
引用符正規化なし                     第3パス一致 0 件（12 件未満で失格）
埋め込み TSV 継続行の切り離しなし    第3パス一致 0 件（v306#106 が不一致）
バッククォート除去なし               第3パス一致 0 件
```

- 第3パスは残差行だけに適用し、12 件を除く既存 mapped 行・backfill 行は不変。陰性対照ではいずれも 12 件すべてを mapped にできず、緩和規則が必要であることを確認した。

### precheck

- `scripts/precheck.py`: claims 要素の target 欠落検査で `target: -` を有効（空文字・欠落は FAIL のまま）。
- `scripts/test_precheck_v2.py`: `positive_dash_target` PASS、`neg_claims_target_dash_empty` PASS。`V2 NEGATIVE CONTROLS: ALL PASS`、EXIT=0。
- `scripts/test_precheck_frontmatter.py`: `FRONTMATTER NEGATIVE CONTROLS: ALL PASS`、EXIT=0。
- `scripts/precheck.py tmp/re/v1000_claim_reconciliation.md`: OK、EXIT=0。

## 判定

- 条件: 実測行数 50,757 = PASS（`v954_claim_audit.tsv` 物理行 50,758 − ヘッダ 1）。
- 条件: mapped 36,684 + backfill 14,073 + duplicate 0 + malformed 0 = 50,757、未説明 0 = PASS。
- 条件: corpus 36,684 + backfill 14,073 = 50,757、`backfill == target_missing` = PASS。
- 条件: 第3パスで 12 件すべて mapped、他の件数不変 = PASS（差分は mapped +12 / target_missing -12 のみ）。
- 条件: 12 件の status 列挙、refuted 合計 8 維持 = PASS（12 件すべて hypothesis、mapped refuted 8 + backfill refuted 0）。
- 条件: confirmed 欠落 2 件 = PASS（`v954-034079` と `v954-034089`、いずれも backfill）。
- 条件: file_unresolved 0（全行 direct 解決） = PASS。
- 条件: 陰性対照 = PASS（第1/2パス a -866 / b +1 / c -642、第3パスは条件を外すと 0 件一致）。

## 未確認 / 次

- backfill の corpus への適用は未実施（本作業は読取専用・計画出力のみ）。適用時の target `-` / target_kind `other` の扱いは人間裁定待ち。
- corpus 側の既存 claims text（引用符欠落 12 件、v306#106 の TSV 混入）は第3パスで照合したが書き換えていない（corpus 変更禁止）。
- commit / push は親セッションが行う（CI 829/368 緑確認後）。
