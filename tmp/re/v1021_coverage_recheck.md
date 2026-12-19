id: v1021
title: v1021 — 解析残量の再計測（v923 と同一分母）と人物関連内訳
claim: v923 と同一の分母計測で 40 部分系を再実行し、分母 20880 不変のまま人物関連の解析済み/実装済みを 2026-12-19 時点の corpus と app 実装で更新した。全体は解析済み 20542 / 20880（98.38%）、実装済み 18240 / 20880（87.36%）。旧 73.37% からの差は FaceGen・RACE INDX・NPC_/CREA/RACE サブレコード・PACK・DIAL/INFO・SOUN・アニメーションの更新による。
status: confirmed
kind: 記録
targets: tmp/re/v923_analysis_gap.md, tmp/re/v1021_coverage_recheck.tsv
evidence: 確定(命令), 確定(データ), 部分確定
created: 2026-12-19
split: none

# v1021 — 解析残量の再計測（v923 と同一分母）と人物関連内訳

- 計測日: 2026-12-19。入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、Data 配下 17 BSA、`docs/evidence/corpus_sweep/all.tsv`、抽出メニュー XML (89)、`tmp/re/copilot_archive/scda_opcode_table_out.txt`。
- 制約遵守: `app/`・`rust/`・既存 `tmp/re/v923_*` 非編集、正典 read-only、commit なし。出力は `tmp/re/v1021_coverage_recheck.md` と `.tsv`。再実行は `/tmp/opencode/v1021_coverage_recheck.py`。
- 判定語: `[確定(命令)]` = exe 命令・データ実測で直接確定、`[部分確定]` = 一部未確認を含む、`[推測]` = 推定。

## 全体サマリ

**部分系 40 中、分母計測済み 40、解析済み 20542 / 分母 20880（98.38%）、実装済み 18240 / 20880（87.36%）、未計測 0。**

- 旧 v923（2026-12-15）: 解析済み 15320 / 20880（73.37%）、実装済み 15274 / 20880（73.15%）。
- 差分: 解析済み +5222、実装済み +2966。分母 20880 は全 40 行で v923 と一致（再計測で同値）。
- 解析残量 338 件 = #5 各メニュー画面 35 + #13 FaceGen 1（fim）+ #40 アニメーション 302。実装残量 2640 件。

分母合計は異なる単位の単純合計であり、重み付け比較ではない（内訳と単位は下表）。`[確定(命令)]`（件数は本スクリプトの ESM/BSA 走査と実測値）。

## 再計測の条件（旧 v923 から維持した点・更新した点）

- **維持（同一条件）**: 分母の計測ロジックは `tools/survey/v923_analysis_gap.py` をコピーし、`REPO` と出力先だけ差し替えた。40 部分系・単位・分母キー・ESM/BSA/XML/NIF/SCDA の計数は v923 と同一。分母合計 20880、各分母（BOOK 887、IMG 299、menu 47、NPC_ 25、CREA 28、RACE 26、INDX 285、FaceGen 2758、PACK 7、DIAL+INFO 19、SOUN 4、.kf 2457、LOD 10866 等）は再実行で全一致した。
- **維持（負例）**: 既知完了 3 件（書物の改ページ / 書物の IMG / book take と exit）は 100% のまま。スクリプトで 3 件の 100% を assert して通過した。
- **更新（FaceGen 負例の扱い）**: 旧 v923 は FaceGen を「未着手の陰性対照 0/2758=0%」と assert していたが、2026-12-15 以降の `v928`（子 v980..v983）・`v937`・`v938`・`v942`・`v1002`・`v1004`・`v1007`・`v1012`・`v1018` と `docs/evidence/295/facegen_arrays.md` が FaceGen の ESM/BSA データ形式と適用段を確定し、app も `esm_reader` 固定長 f32 配列・`facegen_sidecar`・`renderer` head[0] 描画（`f5dbf6ba`、受入 `4141dbd6`）まで到達した。したがって 0% の前提は失効した。FaceGen は陰性対照ではなく更新行とし、分母 2758 の内訳（NPC_ 2482 + RACE 15 + BSA 261）を維持したうえで **解析 2757 / 実装 2651** を新値として assert する。残 1 は `.fim` 1 本（`headkhajiit.fim`）のみで、`tmp/re` の corpus に形式・用途の記載が無く、解析・実装とも 0 のまま。
- **更新（person 行の分子）**: 下表の根拠のとおり。解析済み = `tmp/re` の確定文書（v927/v928/v930/v932/v933/v938/v939/v940/v942/v945/v970/v1002/v1004/v1007/v1011/v1012/v1015/v1018 等）で形式・データ単位が確定した数、実装済み = 現行 `app/src/main/cpp` のデコーダ/描画経路と host テスト・受入に到達した数。両者は別物として数えた。
- **更新（tsumugi 負例）**: 旧 v923 は project_id=4 の open タスク 72 件と本文の割当表（ハードコード）の完全一致を assert した。2026-12-19 の計測実行時点で同 DB は open 78 件（todo 71 / in_progress 2 / blocked 5、並行レーンで変動中）で、旧割当 72 件との差分は追加 6 件（288, 301, 304, 308, 313, 316）・旧側の余剰 0 件だった。DB は読み取り専用のまま、この照合はゲートにせず補助情報として記録する（解析残量の計数には影響しない）。

## 人物関連の内訳（解析済みと実装済みを区別）

```text
 #  部分系                          分母     解析     実装    解析残    実装残     解析率     実装率  深さ  根拠
--  ------------------------ ------ ------ ------ ------ ------ ------- ------- ---  ----------------------------------------
 8  キャラ外見 HAIR/EYES              70     70     70      0      0 100.00% 100.00%   3  v725/v726/v714 / HAIR.md / EYES.md
 9  NPC_ サブレコード網羅                25     25     24      0      1 100.00%  96.00%   3  v924 / v928 / v927 KFFZ / v1002 / v1012 / decodeNPC
10  CREA サブレコード網羅                28     28     27      0      1 100.00%  96.43%   3  v933 / v939 / v927 / v928 / decodeCreature
11  RACE サブレコード網羅                26     26     26      0      0 100.00% 100.00%   3  v925 / v926 / v930 / v1002 / v1012 / decodeRace
12  RACE 体部パーツ (INDX)           285    285    285      0      0 100.00% 100.00%   4  v926 / v930 / v936 / v1012 / 44484307 / race_decode_tests
13  FaceGen                    2758   2757   2651      1    107  99.96%  96.12%   5  v928/v937/v942/v938/v1002/v1004/v1007/v1012/v1018 / 288 evidence / esm_reader+facegen_sidecar+f5dbf6ba
14  PACK AI パッケージ                 7      7      7      0      0 100.00% 100.00%   4  v932 / v944 / v946 / v1015 / e039794e / decodePackage
16  DIAL と INFO 会話条件             19     19     18      0      1 100.00%  94.74%   4  v1015 / s58_quest.md / RE_EXE_REPORT §58.2 / decodeDialog+decodeInfo
26  取引/商人                       238    238    238      0      0 100.00% 100.00%   4  RE_EXE_REPORT:10430 / barter.cpp / ui_shop.cpp
33  音 SOUN                        4      4      4      0      0 100.00% 100.00%   4  v970 / esm_reader decodeSound
40  アニメーション                    2457   2155      0    302   2457  87.71%   0.00%   5  v927 / v945 / v1011 / TODO_re49 R2 open
```

人物関連の要点:

- **FaceGen 2757/2758 解析・2651/2758 実装（残解析1・残実装107）**: 解析は ESM 2497/2497（NPC_ 2482 + RACE 15 の FGGS 50 / FGGA 30 / FGTS 50 + FNAM / SNAM）と BSA 260/261（egm 154 / egt 20 / tri 86、v938 が全 260 のヘッダ/長さを実測、v928/v1002/v1012 が形式・適用段を確定）。残 1 は `headkhajiit.fim`（形式未記載）。実装は ESM 2497 + EGM 154（`parseEgm`/`applyEgm` + `renderer` head[0] 描画、host 実 BSA 141 + エミュレータ受入。DLC SI の EGM 13 本は同一形式だが個別 host テストは未実施）。EGT 20 と TRI 86 は `parseEgt`/`parseTri` の pure 関数と host テスト（実 BSA 20/85）はあるが S6（テクスチャ化）/S7（TRI Md/Ms per-frame）は未結線、TRI の Md/Ms は未読のため実装済みに算入しない（残実装 20+86+1=107）。
- **アニメーション 2155/2457 解析・0/2457 実装（残解析302・残実装2457）**: v927 が BSA の `.kf` 全 2457 本のヘッダ/版を走査し（2448 本 20.0.0.4、8 本 10.2.0.0、1 本 10.1.0.106）、Python walker が全ブロック解析成功したのは 2155 本、残 302 本は `NiBoolInterpolator` 等の未実装ブロック型で停止（ヘッダのみ）。v945 が 43 グループ表・packed word、v1011 が再生経路 S0〜S10 を確定。実装は `renderer.cpp` が `AnimationPlayer` を nullptr のまま渡しており、KF ロードも未結線、`TODO_re49.md` R2 は open のため 0。
- **RACE 体部パーツ (INDX) 285/285 解析・285/285 実装**: v930 が 15 RACE × 19（head 9 + male 5 + female 5）を全数実測、v926/v1012 がスロット対応と head 参照を確定、`decodeRace` が 19 部品配列を保持（commit `44484307`）。
- **NPC_ 25/25 解析・24/25 実装**: 旧除外 4（FGGS/FGGA/FGTS/KFFZ）を v927/v928/v1002 が解析。`decodeNPC` は 24 tags を読むが `MODB` は未読（v924 が捨て 6 種に分類）。
- **CREA 28/28 解析・27/28 実装**: 旧除外 11 を v933/v939/v927/v928 が解析。`decodeCreature` は `MODB` 以外 27 tags を読む。
- **RACE 26/26 解析・26/26 実装**: `decodeRace` が全 26 tags を読む（SNAM 2B、FGGS/FGGA/FGTS f32、INDX/MODL/MODB/ICON、XNAM 等）。
- **PACK 7/7 解析・7/7 実装**: `decodePackage` が CTDT 20B を条件数へ計上（`e039794e`、CTDA 6172 + CTDT 18 = 6190）。v932/v944/v946/v1015 が 7 tags を確定。
- **DIAL/INFO 19/19 解析・18/19 実装**: v1015 が DIAL 4 + INFO 15 の全タグを列挙。`decodeDialog` は DIAL 4 tags、`decodeInfoRecord` は INFO 14 tags（`CTDT` 72 回を未読）=18。
- **音 SOUN 4/4 解析・4/4 実装**: `decodeSound` が EDID/FNAM/SNDX/SNDD を読む（旧実装 2→4、v970 が SNDX/SNDD と再生経路を解析）。
- **取引/商人 238/238/238** と **HAIR/EYES 70/70/70** は v923 から変更なし（参考行）。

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
 9  NPC_ サブレコード網羅                   25      25      24       0   3  v924 / v928 / v927 KFFZ / v1002 / v1012 / decodeNPC
10  CREA サブレコード網羅                   28      28      27       0   3  v933 / v939 / v927 / v928 / decodeCreature
11  RACE サブレコード網羅                   26      26      26       0   3  v925 / v926 / v930 / v1002 / v1012 / decodeRace
12  RACE 体部パーツ (INDX)              285     285     285       0   4  v926 / v930 / v936 / v1012 / 44484307 / race_decode_tests
13  FaceGen                       2758    2757    2651       1   5  v928/v937/v942/v938/v1002/v1004/v1007/v1012/v1018 / 288 evidence / esm_reader+facegen_sidecar+f5dbf6ba
14  PACK AI パッケージ                    7       7       7       0   4  v932 / v944 / v946 / v1015 / e039794e / decodePackage
15  QUST クエスト段階                     14      14      12       0   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeQuest
16  DIAL と INFO 会話条件                19      19      18       0   4  v1015 / s58_quest.md / RE_EXE_REPORT §58.2 / decodeDialog+decodeInfo
17  CTDA 関数                        124     124     124       0   4  s58_qst_condtable.txt / s58_condfunctions_compact / v83_col14_meaning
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
33  音 SOUN                           4       4       4       0   4  v970 / esm_reader decodeSound
34  世界配置 REFR/ACHR/ACRE             26      26       4       0   4  REFR.md / INDEX
35  世界/リージョン WRLD/REGN              22      22      18       0   3  WRLD.md / REGN.md
36  NVNM/経路探索 PGRD                   6       6       5       0   4  s72_navm.md / decodePathGrid
37  ESM レコード型全般                     64      64      64       0   2  s69_esm / esm_reader decodeRecord / INDEX
38  NIF ブロック型                       75      75      75       0   3  corpus_sweep/summary.md / v771/v779 / v776
39  骨格とスキニング                       720     720     720       0   5  corpus_sweep/all.tsv / skeleton.cpp / skinning_shader.h
40  アニメーション                       2457    2155       0     302   5  v927 / v945 / v1011 / TODO_re49 R2 open
```

単位の内訳: #1 BOOK レコード; #2 BOOK DESC の <IMG> タグ; #3 BOOK レコード（表示/非表示含む）; #4 scroll BOOK (DATA bit0=1); #5 メニュー画面（v794 の slot3 表）; #6 selector 7 + user0..9 10; #7 chargen/*.xml; #8 HAIR 57 + EYES 13 レコード; #9 distinct サブレコード; #10 distinct サブレコード; #11 distinct サブレコード; #12 RACE の INDX エントリ; #13 FaceGen を持つ NPC_/RACE + BSA ファイル; #14 distinct サブレコード; #15 distinct サブレコード; #16 DIAL+INFO 型別サブレコード; #17 ESM で使われる distinct 関数 index; #18 ESM SCDA の distinct opcode; #19 distinct サブレコード; #20 distinct サブレコード; #21 distinct サブレコード; #22 3型の union サブレコード; #23 型別サブレコード枠 (21+21+10); #24 distinct サブレコード; #25 distinct サブレコード; #26 商人サービスを持つ NPC_; #27 犯罪/賞金/投獄関連 GMST; #28 WTHR+CLMT union サブレコード; #29 distantlod 配下の BSA ファイル; #30 distinct サブレコード; #31 distinct サブレコード; #32 distinct サブレコード; #33 distinct サブレコード; #34 3型 union サブレコード; #35 2型 union サブレコード; #36 distinct サブレコード; #37 ESM の distinct レコード型（TES4含む）; #38 NIF コーパスの distinct ブロック型; #39 NiSkinInstance を持つ NIF; #40 BSA の .kf ファイル

## 残量の多い順 上位10（解析済み基準: 分母 - 解析済み）

```text
 順  部分系                            解析残      分母     解析済     実装済      解析率  深さ  根拠
--  -------------------------- ------- ------- ------- ------- -------- ---  ------------------------------
 1  アニメーション                        302    2457    2155       0   87.71%   5  v927 / v945 / v1011 / TODO_re49 R2 open
 2  各メニュー画面                         35      47      12      20   25.53%   4  v792/v793/v794 + RE_EXE_REPORT §32
 3  FaceGen                          1    2758    2757    2651   99.96%   5  v928/v937/v942/v938/v1002/v1004/v1007/v1012/v1018 / 288 evidence / esm_reader+facegen_sidecar+f5dbf6ba
 4  骨格とスキニング                         0     720     720     720  100.00%   5  corpus_sweep/all.tsv / skeleton.cpp / skinning_shader.h
 5  書物の IMG                          0     299     299     299  100.00%   4  v901/v904/v905/v906/v907/v916
 6  書物の scroll                       0     606     606     606  100.00%   4  v910/v911/v913/v914/v918/v921/v922
 7  chargen 6 メニュー XML               0       6       6       2  100.00%   4  RE_EXE_REPORT §32.3 / v793 / v729
 8  RACE 体部パーツ (INDX)                0     285     285     285  100.00%   4  v926 / v930 / v936 / v1012 / 44484307 / race_decode_tests
 9  PACK AI パッケージ                    0       7       7       7  100.00%   4  v932 / v944 / v946 / v1015 / e039794e / decodePackage
10  QUST クエスト段階                      0      14      14      12  100.00%   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeQuest
```

- 解析残量が正の行は 1〜3 位のみ（アニメーション 302 / 各メニュー画面 35 / FaceGen 1）。4 位以下はすべて解析残量 0。

## 実装残量の多い順 上位10（参考: 分母 - 実装済み）

```text
 順  部分系                            実装残      分母     解析済     実装済      実装率  深さ  根拠
--  -------------------------- ------- ------- ------- ------- -------- ---  ------------------------------
 1  アニメーション                       2457    2457    2155       0    0.00%   5  v927 / v945 / v1011 / TODO_re49 R2 open
 2  FaceGen                        107    2758    2757    2651   96.12%   5  v928/v937/v942/v938/v1002/v1004/v1007/v1012/v1018 / 288 evidence / esm_reader+facegen_sidecar+f5dbf6ba
 3  各メニュー画面                         27      47      12      20   42.55%   4  v792/v793/v794 + RE_EXE_REPORT §32
 4  世界配置 REFR/ACHR/ACRE             22      26      26       4   15.38%   4  REFR.md / INDEX
 5  装備と biped ARMO/CLOT/WEAP         5      52      52      47   90.38%   4  WEAP.md / CLOT.md / armo_diff/README.md / #267
 6  chargen 6 メニュー XML               4       6       6       2   33.33%   4  RE_EXE_REPORT §32.3 / v793 / v729
 7  世界/リージョン WRLD/REGN               4      22      22      18   81.82%   3  WRLD.md / REGN.md
 8  天候 WTHR/CLMT                     3      13      13      10   76.92%   4  CLMT.md / decodeWeather / decodeClimate
 9  QUST クエスト段階                      2      14      14      12   85.71%   4  s58_quest.md / RE_EXE_REPORT §58.2 / decodeQuest
10  地形 LAND                          2       8       8       6   75.00%   3  LAND.md
```

## 陰性対照と決定性

```text
書物の改ページ            解析  887 / 887  = 100.00%  実装  887 / 887   根拠 v888/v900/v903/v917/v919
書物の IMG            解析  299 / 299  = 100.00%  実装  299 / 299   根拠 v901/v904/v905/v906/v907/v916
book take と exit   解析  887 / 887  = 100.00%  実装  887 / 887   根拠 v881 / STATE 2026-12-13 / 46_take_exit.md / 7d4245b1
FaceGen            解析 2757 / 2758 =  99.96%  実装 2651 / 2758  根拠 v928/v937/v942/v938/v1002/v1004/v1007/v1012/v1018 / 288 evidence / esm_reader+facegen_sidecar+f5dbf6ba
```

- 既知完了 3 件（書物の改ページ / 書物の IMG / book take と exit）はすべて **100.00%**（母集団はそれぞれ BOOK 887 冊 / IMG 299 タグ / BOOK 887 冊）。`[確定(命令)]`
- FaceGen は旧 0% 陰性対照から**更新行**へ変更: 解析 2757/2758 = 99.96%（ESM 2497 + BSA egm/egt/tri 260）、残 1 は `.fim`（`headkhajiit.fim`）で、分母を 0/2758 に丸めていないことを assert。実装 2651/2758 = 96.12%（ESM 2497 + EGM 154）。
- 決定性: 同一スクリプトを 2 回実行し、TSV の sha256 が一致することを確認した（`3f5624535bddac21bd5ddb48381b8f1a242a4c94a105126425d3a7b652d8d1b6`）。MD も同一内容で再生成された。
- 再実行コマンド: `V1021_OUT_PREFIX=/tmp/opencode/v1021_rerun python3 /tmp/opencode/v1021_coverage_recheck.py`（既定は `tmp/re/v1021_coverage_recheck`）。

## 停止条件判定

- 各部分系 = **40**（停止条件「60 超」不発火）。分母未計測 = **0**（全分母が ESM/BSA/コーパス実測から取得）。
- 元の計測条件は再現できた: v923 コピーで 40 行の分母が全一致（20880）。既知完了 3 件の 100% と更新後 FaceGen 数値・残 1 を assert して通過。
- 旧ハードコード負例のうち tsumugi open 72 件割当は 2026-12-19 の DB 81 件と不一致（追加 {len(missing_tasks)} 件）だが、これは分母・分子の計数ではなく母集団の停止条件に該当しないため、DB を書き換えず補助情報として記録して続行した。
- 停止条件に該当しないため再計測を完了した。

## 補足: 計数コマンド（再実行で得た実測値）

```text
python3 /tmp/opencode/v1021_coverage_recheck.py
ESM records total = 1167017 (distinct types = 64, errors = 0)
BOOK = 887 scroll(bit0) = 606 cantake(bit1) = 9 IMG_books = 181 IMG_tags = 299 HR_tags = 87
BSA files = 17 entries = 147629 menus_xml = 89 facegen_files = 261 distantlod = 10866 kf = 2457
menu screens(v794) = 47 selectors = 7 chargen_xml = 6
CTDA distinct = 124 (total 60114) SCDA opcodes = 141
NIF corpus files = 8032 block_types = 75 skin_files = 720
open tasks(project_id=4, read-only) = 78 (legacy mapped 72, missing 6, extra 0)
```

## 更新の根拠ファイルと判定基準

- 解析済み（読み手）: `tmp/re/v923_analysis_gap.md` の分母を維持し、`tmp/re/v924_npc_record_matrix.md`, `v925_race_beast.md`, `v926_biped_slots.md`, `v927_anim_struct.md`, `v928_facegen_struct.md`（子 `v980..v983`）, `v930_asset_refs.md`, `v932_pack_struct.md`, `v933_crea_matrix.md`, `v936_attach_nodes.md`, `v937_si_ctl.md`, `v938_egm_targets.md`, `v939_crea_tag_triage.md`, `v940_skin_struct.md`, `v942_facegen_apply.md`, `v945_anim_groups.md`, `v946_pack_residual.md`, `v970_sound_paths.md`, `v1002_facegen_remaining.md`, `v1004_facegen_residual_ab.md`, `v1007_288_design.md`, `v1011_animation_flow.md`, `v1012_facegen_stages.md`, `v1015_dialogue_ai.md`, `v1018_blockbc_verdict.md`, `docs/evidence/295/facegen_arrays.md`。
- 実装済み: `app/src/main/cpp/assets/esm_reader.cpp`（`decodeNPC` / `decodeCreature` / `decodeRace` / `decodePackage` / `decodeDialog` / `decodeInfo` / `decodeSound`）、`esm_reader.h`、`character/facegen_sidecar.{h,cpp}`、`character/facegen_coefficients.h`、`engine/renderer.cpp`（`facegen head` 経路）、`game/npc_manager.cpp`。host 証跡は `docs/evidence/288/README.md`（FaceGenSidecarTests 73/73、実 ESM 2482/2482、実 BSA EGM/EGT/TRI）、`docs/evidence/288/emulator_before_after.md`（受入 `f5dbf6ba` / `4141dbd6`）、`app/src/main/cpp/tests/race_decode_tests.cpp`。
- 実装の算定除外: FaceGen の EGT 20 / TRI 86 は `parseEgt`/`parseTri` の pure 関数と host テストはあるが、S6（EGT テクスチャ化）・S7（TRI Md/Ms per-frame）は未結線で、TRI のラベル/UV/Md/Ms は `parseTri` が読まない。アニメーションの `AnimationPlayer` は `renderer.cpp` で nullptr 渡しのため 0。
