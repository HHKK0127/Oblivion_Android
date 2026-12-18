id: v923
title: v923 — 解析残量の全数サーベイ（Lane N）
claim: 判定語: [確定(命令)] = exe 命令・データ実測で直接確定、[部分確定] = 一部未確認を含む、[推測] = 推定。
status: confirmed
kind: 確定
targets: none
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 7d4245b1, status: hypothesis, text: "3  book take と exit               887     887     887       0   3  v881 / STATE 2026-12-13 / 46_take_exit.md / 7d4245b1"}
  - {target: 7d4245b1, status: hypothesis, text: "book take と exit   解析  887 / 887  = 100.00%  実装  887 / 887   根拠 v881 / STATE 2026-12-13 / 46_take_exit.md / 7d4245b1"}
値表: claims.tsv#47009-47010, targets.tsv

# v923 — 解析残量の全数サーベイ（Lane N）

- 計測日: 2026-12-15。入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、Data 配下 17 BSA、`docs/evidence/corpus_sweep/all.tsv`、抽出メニュー XML (89)、`tmp/re/copilot_archive/scda_opcode_table_out.txt`。
- 制約遵守: `app/` 非編集、adb 未使用、commit なし、正典 read-only。CSV は `tmp/re/v923_analysis_gap.csv`。再実行は `python3 tools/survey/v923_analysis_gap.py`。
- 判定語: `[確定(命令)]` = exe 命令・データ実測で直接確定、`[部分確定]` = 一部未確認を含む、`[推測]` = 推定。

## 全体サマリ

**部分系 40 中、分母計測済み 40、解析済み 15320 / 分母 20880（73.37%）、実装済み 15274 / 20880（73.15%）、未計測 0。**

分母合計は異なる単位の単純合計であり、重み付け比較ではない（内訳と単位は下表）。`[確定(命令)]`（件数は本スクリプトの ESM/BSA 走査と CSV の実測値）。

## 方法と判定基準

- 分母は ESM の実レコード/サブレコード、BSA の実ファイル、NIF コーパスのブロック型、メニュー XML、SCDA 台帳から機械計数した値のみ。数えられない部分系は 0 件（未計測 0）。
- 解析済み = 分母単位のうち `tmp/re/` の `[確定(命令)]` があるか、実装＋実機確認に到達した数。文書もコードも無い単位は 0。
- 実装済み = `app/src/main/cpp` のコード/実測テストに到達した数。解析済みと混同しない。
- 依存深さ（1〜5）: 1=独立データ/定数、2=ESM/BSA/XML パーサ、3=レコード→ランタイム状態、4=エンジン/描画/物理/UI 統合、5=実機全経路・複合システム。
- 単位は「テクスチャ1枚・レコード1件を部分系にしない」方針で機能部分系に集約した。分母のレコード件数は部分系内の対象集合であり、行の分割には使っていない。

## 表（全40部分系）

```text
 #  部分系                             分母      解析      実装      残量  深さ  根拠
--  -------------------------- ------- ------- ------- ------- ---  ----------------------------------------
 1  書物の改ページ                        887     887     887       0   3  v888/v900/v903/v917/v919
 2  書物の IMG                        299     299     299       0   4  v901/v904/v905/v906/v907/v916
 3  book take と exit               887     887     887       0   3  v881 / STATE 2026-12-13 / 46_take_exit.md / 7d4245b1
 4  書物の scroll                     606     606     606       0   4  v910/v911/v913/v914/v918/v921/v922
 5  各メニュー画面                         47      12      20      35   4  v792/v793/v794 + RE_EXE_REPORT §32
 6  メニュー XML selector と user trait      17      17      17       0   2  v796/v797/v800
 7  chargen 6 メニュー XML               6       6       2       0   4  RE_EXE_REPORT §32.3 / v793 / v729
 8  キャラ外見 HAIR/EYES                 70      70      70       0   3  v725/v726/v714 / HAIR.md / EYES.md
 9  NPC_ サブレコード網羅                   25      21      21       4   3  NPC_.md / INDEX / v283
10  CREA サブレコード網羅                   28      17      17      11   3  CREA.md / INDEX
11  RACE サブレコード網羅                   26      17      17       9   3  RACE.md / v714 / v726
12  RACE 体部パーツ (INDX)              285       0       0     285   4  RACE.md（未実装・記録のみ）
13  FaceGen                       2758       0       0    2758   5  NPC_.md / RACE.md / tmp/re/s77_facegen_faction.md
14  PACK AI パッケージ                    7       6       6       1   4  PACK.md
15  QUST クエスト段階                     14      14      12       0   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeQuest
16  DIAL と INFO 会話条件                19      19      13       0   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeDialog+decodeInfo
17  CTDA 関数                        124     124     124       0   4  s58_qst_condtable.txt / s58_condfunctions_compact / v083_col14_meaning
18  スクリプト命令                        141     141     141       0   4  scda_opcode_table_out.txt / s59_svm_r7_bytecode / SCRIPT_OPCODE_TABLE.md
19  魔法効果 MGEF                        8       8       8       0   4  MGEF.md / INDEX / v282
20  呪文 SPEL                          6       6       6       0   4  SPEL.md / 02_probe_verdicts
21  エンチャント ENCH                      6       6       6       0   4  ENCH.md
22  錬金 ALCH/INGR/SGST               12      12      11       0   4  ALCH.md / INGR.md / SGST.md
23  装備と biped ARMO/CLOT/WEAP        52      52      47       0   4  WEAP.md / CLOT.md / armo_diff/README.md / #267
24  コンテナ/所持品 CONT                   10      10      10       0   3  CONT.md
25  派閥 FACT                          9       9       9       0   3  esm_reader decodeFaction / s77_facegen_faction
26  取引/商人                          238     238     238       0   4  RE_EXE_REPORT:10430 / barter.cpp / ui_shop.cpp
27  犯罪                              14      14      14       0   4  RE_EXE_REPORT:10175-10181 / v773 GMST / crime_reputation_system.cpp
28  天候 WTHR/CLMT                    13      13      10       0   4  CLMT.md / decodeWeather / decodeClimate
29  LOD (distantlod)             10866   10866   10866       0   4  v255/v258 / RE_EXE_REPORT §54.8
30  地形 LAND                          8       8       6       0   3  LAND.md
31  水 WATR                           8       8       8       0   4  esm_reader decodeWater / RE_EXE_REPORT water 節
32  光 LIGH                          10      10       8       0   3  LIGH.md
33  音 SOUN                           4       4       2       0   4  decodeSound / BSA Sounds.bsa
34  世界配置 REFR/ACHR/ACRE             26      26       4       0   4  REFR.md / INDEX
35  世界/リージョン WRLD/REGN              22      22      18       0   3  WRLD.md / REGN.md
36  NVNM/経路探索 PGRD                   6       6       5       0   4  s72_navm.md / decodePathGrid
37  ESM レコード型全般                     64      64      64       0   2  s69_esm / esm_reader decodeRecord / INDEX
38  NIF ブロック型                       75      75      75       0   3  corpus_sweep/summary.md / v771/v779 / v776
39  骨格とスキニング                       720     720     720       0   5  corpus_sweep/all.tsv / skeleton.cpp / skinning_shader.h
40  アニメーション                       2457       0       0    2457   5  s75_anim（C1-C4 残）/ TODO_re49 R2 open
```

単位の内訳: #1 BOOK レコード; #2 BOOK DESC の <IMG> タグ; #3 BOOK レコード（表示/非表示含む）; #4 scroll BOOK (DATA bit0=1); #5 メニュー画面（v794 の slot3 表）; #6 selector 7 + user0..9 10; #7 chargen/*.xml; #8 HAIR 57 + EYES 13 レコード; #9 distinct サブレコード; #10 distinct サブレコード; #11 distinct サブレコード; #12 RACE の INDX エントリ; #13 FaceGen を持つ NPC_/RACE + BSA ファイル; #14 distinct サブレコード; #15 distinct サブレコード; #16 DIAL+INFO 型別サブレコード; #17 ESM で使われる distinct 関数 index; #18 ESM SCDA の distinct opcode; #19 distinct サブレコード; #20 distinct サブレコード; #21 distinct サブレコード; #22 3型の union サブレコード; #23 型別サブレコード枠 (21+21+10); #24 distinct サブレコード; #25 distinct サブレコード; #26 商人サービスを持つ NPC_; #27 犯罪/賞金/投獄関連 GMST; #28 WTHR+CLMT union サブレコード; #29 distantlod 配下の BSA ファイル; #30 distinct サブレコード; #31 distinct サブレコード; #32 distinct サブレコード; #33 distinct サブレコード; #34 3型 union サブレコード; #35 2型 union サブレコード; #36 distinct サブレコード; #37 ESM の distinct レコード型（TES4含む）; #38 NIF コーパスの distinct ブロック型; #39 NiSkinInstance を持つ NIF; #40 BSA の .kf ファイル

## 残量の多い順 上位15

```text
 順  部分系                             残量      分母     解析済み      解析率  深さ  根拠
--  -------------------------- ------- ------- -------- -------- ---  ------------------------------
 1  FaceGen                       2758    2758        0    0.00%   5  NPC_.md / RACE.md / tmp/re/s77_facegen_faction.md
 2  アニメーション                       2457    2457        0    0.00%   5  s75_anim（C1-C4 残）/ TODO_re49 R2 open
 3  RACE 体部パーツ (INDX)              285     285        0    0.00%   4  RACE.md（未実装・記録のみ）
 4  各メニュー画面                         35      47       12   25.53%   4  v792/v793/v794 + RE_EXE_REPORT §32
 5  CREA サブレコード網羅                   11      28       17   60.71%   3  CREA.md / INDEX
 6  RACE サブレコード網羅                    9      26       17   65.38%   3  RACE.md / v714 / v726
 7  NPC_ サブレコード網羅                    4      25       21   84.00%   3  NPC_.md / INDEX / v283
 8  PACK AI パッケージ                    1       7        6   85.71%   4  PACK.md
 9  骨格とスキニング                         0     720      720  100.00%   5  corpus_sweep/all.tsv / skeleton.cpp / skinning_shader.h
10  書物の IMG                          0     299      299  100.00%   4  v901/v904/v905/v906/v907/v916
11  書物の scroll                       0     606      606  100.00%   4  v910/v911/v913/v914/v918/v921/v922
12  chargen 6 メニュー XML               0       6        6  100.00%   4  RE_EXE_REPORT §32.3 / v793 / v729
13  QUST クエスト段階                      0      14       14  100.00%   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeQuest
14  DIAL と INFO 会話条件                 0      19       19  100.00%   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeDialog+decodeInfo
15  CTDA 関数                          0     124      124  100.00%   4  s58_qst_condtable.txt / s58_condfunctions_compact / v083_col14_meaning
```

## 依存深さの大きい順 上位15

```text
 順  部分系                         深さ      残量      分母     解析済み     実装済み
--  -------------------------- --- ------- ------- -------- --------
 1  FaceGen                      5    2758    2758        0        0
 2  アニメーション                      5    2457    2457        0        0
 3  骨格とスキニング                     5       0     720      720      720
 4  RACE 体部パーツ (INDX)            4     285     285        0        0
 5  各メニュー画面                      4      35      47       12       20
 6  PACK AI パッケージ                4       1       7        6        6
 7  書物の IMG                      4       0     299      299      299
 8  書物の scroll                   4       0     606      606      606
 9  chargen 6 メニュー XML           4       0       6        6        2
10  QUST クエスト段階                  4       0      14       14       12
11  DIAL と INFO 会話条件             4       0      19       19       13
12  CTDA 関数                      4       0     124      124      124
13  スクリプト命令                      4       0     141      141      141
14  魔法効果 MGEF                    4       0       8        8        8
15  呪文 SPEL                      4       0       6        6        6
```

## 陰性対照（必須）

```text
書物の改ページ            解析  887 / 887  = 100.00%  実装  887 / 887   根拠 v888/v900/v903/v917/v919
書物の IMG            解析  299 / 299  = 100.00%  実装  299 / 299   根拠 v901/v904/v905/v906/v907/v916
book take と exit   解析  887 / 887  = 100.00%  実装  887 / 887   根拠 v881 / STATE 2026-12-13 / 46_take_exit.md / 7d4245b1
FaceGen            解析    0 / 2758 =   0.00%  実装    0 / 2758  根拠 NPC_.md / RACE.md / tmp/re/s77_facegen_faction.md
```

- 既知完了 3 件（書物の改ページ / 書物の IMG / book take と exit）はすべて **100.00%**（母集団はそれぞれ BOOK 887 冊 / IMG 299 タグ / BOOK 887 冊）。`[確定(命令)]`
- 既知未着手 1 件（FaceGen）は **0.00%**（0 / 2758 = NPC_ 2482 + RACE 15 + BSA egm 154 + egt 20 + tri 86 + fim 1）。`[確定(命令)]`
- 4 件すべて採点一致。基準は壊れていないため全表を作り直さない。

## 停止条件判定

- 部分系 = **40**（停止条件「60 超」不発火）。
- 分母未計測 = **0**（停止条件「5 個超」不発火。数えられない部分系なし）。
- 既知完了 3 件の 100% と FaceGen 0% をスクリプトで assert し通過（停止条件「100% にならない」不発火）。
- 停止条件に該当しないため一覧を完成させた。

## tsumugi open タスク割当（project_id=4・読み取りのみ）

- DB `/home/hirokikogarumai/.local/share/tsumugi/todo.db` の open（todo/in_progress/blocked）= **72 件**。全件を下表の部分系へ 1 回ずつ割当（重複 0・未割当 0、スクリプトで照合）。DB 更新なし。

```text
部分系                             open タスク
#4  書物の scroll                 261, 261.2.7, 268, 256, 270, 278
#5  各メニュー画面                    4, 10, 25, 26, 29, 30, 224, 224.1, 227, 232, 234, 237, 248, 252, 262
#7  chargen 6 メニュー XML         3, 7, 8, 9, 11, 12, 14, 16, 22, 24, 27, 38, 228, 229, 230, 235, 241, 255, 275, 276
#8  キャラ外見 HAIR/EYES            13, 231
#11 RACE サブレコード網羅              23
#18 スクリプト命令                    44
#19 魔法効果 MGEF                  282
#20 呪文 SPEL                    263
#23 装備と biped ARMO/CLOT/WEAP   245
#37 ESM レコード型全般                28, 31, 35, 36, 39, 40, 41, 42, 43, 46, 47, 238, 239, 242, 257, 266, 269, 277, 284
#38 NIF ブロック型                  236, 253, 254, 258
#40 アニメーション                    45
```

## 未確認・文書とデータの食い違い

- `[部分確定]` 分母は「型別サブレコード枠」等の粗い単位。フィールド1個の残（例: WEAP の ignores/speed/reach、EFIT type@16、CTDA 個別 runtime query）は部分系の残量に完全には展開していない。
- `[部分確定]` メニュー画面の実装 20 は `app/src/main/cpp/ui` の対応クラス数え上げによる。47 画面の click id のうち実読確定は 4 + stub 8 = 12 で、残り 35 は候補抽出（v794 §1 `[部分確定]`）。
- `[部分確定]` アニメーションは BSA `.kf` 2457 本を分母に置いたが、s75 は C1〜C4 残、`tmp/re/TODO_re49.md` R2 は open のため解析/実装 0 と数えた。kfm 2 本は別枠。
- `[部分確定]` LOD 10866 は BSA の `distantlod` 階層のファイル数。RE_REPORT §54.8 の「distantlod コーパス 921 件」は別スナップショット/要約と食い違う（BSA inventory 実測 10,810 .lod + 56 .cmp = 10,866）。
- `[部分確定]` FaceGen は s77 に文字列/RTTI の調査があるが、ESM の FGGS/FGGA/FGTS と BSA の egm/egt/tri/fim を1単位もデコードしていないため 0 と数えた。
- `[部分確定]` `docs/evidence/esm_diff/INDEX.md` は「未着手レコード: 後半 QUST / DIAL / INFO」と書くが、`app/src/main/cpp/assets/esm_reader.cpp` は `decodeQuest` / `decodeDialog` / `decodeInfo` で既に主要サブレコードを読んでおり、`tmp/re/s58_quest.md` もある（文書とコード/RE の食い違い）。本 survey はコード実読を実装済みの根拠にした。
- `[部分確定]` `docs/evidence/271/08_scroll_layout.md` の「35 冊集合の `<hr>` 0 件」は v917 で 4 冊 / 4 個に訂正済み（文書と実データの食い違い）。
- `[部分確定]` v920 は `10.0.2.0` 表記の 3 fixture の実版が `10.2.0.0` であると訂正している（文書とデータの食い違い、#258 裁定待ち）。
- `[推測]` 取引/商人 238 件と犯罪 GMST 14 件は、GMST/AIDT のキーワード・フラグによる機械抽出。意味の網羅性は RE 文書側の用語定義に依存する。

## 次

- 残量上位の **FaceGen (0/2758) → RACE 体部 INDX (0/285)** と、依存深さ最大の **アニメーション (0/2457, R2 open)** を先に切る。
- 記録レベルの残: `REF/GEN` の world placement (4/26)、`WEAP/CLOT` 装備 (47/52)、`RACE/CREA` サブレコード、`QUST/DIAL/INFO` 未読タグ、`RACE` 体部。
- `#284` ESM バックログと各 open タスクの割当表を次便のチケット分割に使う。

## 補足: 計数コマンド

```text
python3 tools/survey/v923_analysis_gap.py
ESM records total = 1167017 (distinct types = 64, errors = 0)
BOOK = 887 scroll(bit0) = 606 cantake(bit1) = 9 IMG_books = 181 IMG_tags = 299 HR_tags = 87
BSA files = 17 entries = 147629 menus_xml = 89 facegen_files = 261 distantlod = 10866 kf = 2457
menu screens(v794) = 47 selectors = 7 chargen_xml = 6
CTDA distinct = 124 (total 60114) SCDA opcodes = 141
NIF corpus files = 8032 block_types = 75 skin_files = 720
```


## 注記（親レーン追記、2026-12-16）— 部分系ごとの % と 0% 本数

- **0%（解析済みが 0 の部分系）は 3 本**: RACE 体部パーツ (INDX) 285、FaceGen 2758、アニメーション 2457。
- 全体 73.37% は**重い 2 系に引きずられた値**。FaceGen 2758 + アニメーション 2457 = 5215 / 20880 = **24.98%**
  を占め、この 2 系が 0% でも残りで 7 割に見える。メニュー画面 35 は 0.17% なので、
  35 画面が未着手でも全体 % はほとんど動かない。次に切る順は % ではなく
  RACE 体部 INDX → 骨格/GMST 選択 → アニメーション → FaceGen の依存順で読む。

```text
no 部分系                      解析/分母      解析率  単位
 1 書物の改ページ                      887/887   100.00%  (BOOK レコード)
 2 書物の IMG                      299/299   100.00%  (BOOK DESC の <IMG> タグ)
 3 book take と exit             887/887   100.00%  (BOOK レコード（表示/非表示含む）)
 4 書物の scroll                   606/606   100.00%  (scroll BOOK (DATA bit0=1))
 5 各メニュー画面                       12/47     25.53%  (メニュー画面（v794 の slot3 表）)
 6 メニュー XML selector と user trait    17/17    100.00%  (selector 7 + user0..9 10)
 7 chargen 6 メニュー XML             6/6     100.00%  (chargen/*.xml)
 8 キャラ外見 HAIR/EYES               70/70    100.00%  (HAIR 57 + EYES 13 レコード)
 9 NPC_ サブレコード網羅                 21/25     84.00%  (distinct サブレコード)
10 CREA サブレコード網羅                 17/28     60.71%  (distinct サブレコード)
11 RACE サブレコード網羅                 17/26     65.38%  (distinct サブレコード)
12 RACE 体部パーツ (INDX)              0/285     0.00%  (RACE の INDX エントリ)
13 FaceGen                        0/2758    0.00%  (FaceGen を持つ NPC_/RACE + BSA ファイル)
14 PACK AI パッケージ                  6/7      85.71%  (distinct サブレコード)
15 QUST クエスト段階                   14/14    100.00%  (distinct サブレコード)
16 DIAL と INFO 会話条件              19/19    100.00%  (DIAL+INFO 型別サブレコード)
17 CTDA 関数                      124/124   100.00%  (ESM で使われる distinct 関数 index)
18 スクリプト命令                      141/141   100.00%  (ESM SCDA の distinct opcode)
19 魔法効果 MGEF                      8/8     100.00%  (distinct サブレコード)
20 呪文 SPEL                        6/6     100.00%  (distinct サブレコード)
21 エンチャント ENCH                    6/6     100.00%  (distinct サブレコード)
22 錬金 ALCH/INGR/SGST             12/12    100.00%  (3型の union サブレコード)
23 装備と biped ARMO/CLOT/WEAP      52/52    100.00%  (型別サブレコード枠 (21+21+10))
24 コンテナ/所持品 CONT                 10/10    100.00%  (distinct サブレコード)
25 派閥 FACT                        9/9     100.00%  (distinct サブレコード)
26 取引/商人                        238/238   100.00%  (商人サービスを持つ NPC_)
27 犯罪                            14/14    100.00%  (犯罪/賞金/投獄関連 GMST)
28 天候 WTHR/CLMT                  13/13    100.00%  (WTHR+CLMT union サブレコード)
29 LOD (distantlod)           10866/10866 100.00%  (distantlod 配下の BSA ファイル)
30 地形 LAND                        8/8     100.00%  (distinct サブレコード)
31 水 WATR                         8/8     100.00%  (distinct サブレコード)
32 光 LIGH                        10/10    100.00%  (distinct サブレコード)
33 音 SOUN                         4/4     100.00%  (distinct サブレコード)
34 世界配置 REFR/ACHR/ACRE           26/26    100.00%  (3型 union サブレコード)
35 世界/リージョン WRLD/REGN            22/22    100.00%  (2型 union サブレコード)
36 NVNM/経路探索 PGRD                 6/6     100.00%  (distinct サブレコード)
37 ESM レコード型全般                   64/64    100.00%  (ESM の distinct レコード型（TES4含む）)
38 NIF ブロック型                     75/75    100.00%  (NIF コーパスの distinct ブロック型)
39 骨格とスキニング                     720/720   100.00%  (NiSkinInstance を持つ NIF)
40 アニメーション                        0/2457    0.00%  (BSA の .kf ファイル)
```

- 0% 本数: 3 本 / 重い 2 系の分母占比: 5215/20880 = 24.98% / メニュー画面 35 の占比: 47/20880 = 0.23%
