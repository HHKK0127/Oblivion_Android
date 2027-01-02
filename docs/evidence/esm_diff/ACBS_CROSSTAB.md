# #284 T1 ACBS 実データクロス集計（NPC_ / CREA、Oblivion.esm 再走査）

- 計測日時: 2026-12-31 14:23 JST
- 対象 ESM: `/mnt/d/re/Oblivion.esm`（277,504,985 B、264.6 MiB、md5 `1d276c84cbefb66cb420150801f49f3d`）
- 目的: `tmp/re/v1048_acbs_calcminmax_level_ruling.md` および `/tmp/opencode/analysis/284_t1_calcminmax.md` で未確認だった「bit7 × level 符号 × calcMin/Max 非0」の実データクロス集計（NPC_ / CREA）を実測する。
- 制約: read-only 解析。リポジトリは編集していない。一時スクリプトは `/tmp/opencode` 配下のみ。全体ダンプは行わず、NPC_ / CREA の ACBS 16B（と代表例表示用の EDID）だけを抽出した。

---

## 1. 走査方法

- スクリプト: `/tmp/opencode/acbs_crosstab.py`（新規、read-only、Python 3 標準ライブラリのみ）
- 実行コマンド:

```bash
python3 /tmp/opencode/acbs_crosstab.py > /tmp/opencode/acbs_crosstab.json
```

- 実測所要時間: `real 0m5.638s`（ファイル全体を `mmap` で読み、レコードヘッダを走査）
- 走査手順:
  1. TES4 を含むレコードヘッダ 20B と `GRUP`（size は 20B ヘッダ込み）を再帰走査。`NPC_` / `CREA` のみ位置を収集。
  2. レコードフラグ `0x00040000` が立つレコードは payload 先頭 4B（非圧縮サイズ）+ zlib で展開。展開長と先頭 4B の不一致、zlib エラー、サブレコード境界エラーを計数。
  3. サブレコードを `(tag 4B, size u16, data)` で走査し、`ACBS` を `<IHHHhHH` で読む: flags u32@0 / baseSpell u16@4 / fatigue u16@6 / barter u16@8 / level s16@10 / calcMin u16@12 / calcMax u16@14。代表例用に `EDID` も取得。
  4. 圧縮フラグ・展開・ACBS 長の検証。GRUP 不整合、末尾残り、サブレコード切り出しエラーはいずれも 0 件。
- 既存 `docs/evidence/esm_diff/probe_npc_crea.py` と同じ TES4/GRUP/レコード圧縮の読み方に従った。

---

## 2. 基本件数と検算（既存 docs との一致）

```text
種別   総レコード  圧縮レコード  ACBSあり  ACBS 16B  ACBS異常長  展開/境界エラー
-----  ----------  ------------  --------  --------  ----------  ----------------
NPC_   2482        2482          2482      2482      0           0
CREA   914         0             914       914       0           0
```

- `ACBS` サイズ分布: NPC_ `{16: 2482}`、CREA `{16: 914}`。
- レコードフラグ全値:
  - NPC_: `0x40000` 2196 / `0x40400` 199 / `0xC0000` 53 / `0xC0400` 34（全 2482 件が `0x40000` 圧縮）。
  - CREA: `0x0` 806 / `0x400` 60 / `0x80000` 12 / `0x80400` 36（全 914 件が非圧縮）。
- クロス集計の合計は NPC_ 2482、CREA 914 で総レコード数と一致 `[確定(データ)]`。
- 内訳合計:
  - NPC_: bit7=1 1568 + bit7=0 914 = 2482、level<0 518 + level==0 268 + level>0 1696 = 2482。
  - CREA: bit7=1 284 + bit7=0 630 = 914、level<0 164 + level==0 82 + level>0 668 = 914。

### 2.1 既存 docs / 既存分析との一致

- `docs/evidence/esm_diff/NPC_.md`: 2482 件、ACBS 16B 2482、Level 上位 `10(449) / 1(371) / 0(268) / 4(215) / -2(209)`、代表 `0x00096765` の `flags=0x100098 / level=-5 / calc=3/0` → 本走査と一致 `[確定(データ)]`。
- `docs/evidence/esm_diff/CREA.md`: 914 件・無圧縮、ACBS 16B 914、Level 上位 `1(308) / -2(112) / 0(82) / 4(37) / 6(35)`、代表 `0x0009661A` の `flags=0x10248 / level=2 / calc=1/0` → 本走査と一致 `[確定(データ)]`。
- `tmp/re/v924_npc_record_matrix.md:262,273-274`: NPC_ 2482、bit7=1568、level<0=518 / level==0=268 / low(1..9)=1011 / high(>=10)=685、min -10 / max 254、ACBS flags bit 出現（bit0 778 / bit1 249 / bit3 451 / bit4 2008 / bit7 1568 / bit9 719 / bit13 186 / bit14 11 / bit15 249 / bit20 1016）、レコードフラグ分布 → すべて一致 `[確定(データ)]`。
- `tmp/re/v933_crea_matrix.md:82-83`: CREA 914、914/914 非圧縮、レコードフラグ全値 `0x0 806 / 0x80400 36 / 0x400 60 / 0x80000 12` → 一致 `[確定(データ)]`。CREA の bit7 件数（284）は既存 docs に記載がなく、今回の新規実測。
- v1048 の代表 4 件も再確認:

```text
種別  FormID      EDID                              ACBS flags  bit7  level  calcMin/Max  記録
----  ----------  --------------------------------  ----------  ----  -----  ------------  ---------------------
NPC_  0x00096765  SEKnightOfOrderPatrol1            0x100098    1     -5     3/0           v1048 と一致
NPC_  0x000C47EC  Maiqtheliar                       0x8002      0     40     1/0           v1048 と一致
CREA  0x0009661A  SEUncleLeo                        0x10248     0     2     1/0           v1048 と一致
CREA  0x00094C2B  SECreatureAtronachFlesh5Boss      0x2C8       1     0     21/0          v1048 と一致
```

- 不一致: なし `[確定(データ)]`。

---

## 3. クロス集計: bit7 × level 符号 × calcMin 非0 × calcMax 非0

列の `calcMin!=0` / `calcMax!=0` は `1` = 非0、`0` = 0。level は ACBS+10 の s16。全 24 セルをゼロ行も含めて列挙する（NPC_ と CREA の合算表）。

```text
bit7  level  calcMin!=0  calcMax!=0   NPC_   CREA
----  -----  ----------  ----------  -----  -----
0     <0     0           0              0      0
0     <0     0           1              0      0
0     <0     1           0              0      0
0     <0     1           1              0      0
0     ==0    0           0              0      0
0     ==0    0           1              0      0
0     ==0    1           0              0      0
0     ==0    1           1              0      0
0     >0     0           0            562    412
0     >0     0           1              0      1
0     >0     1           0            349     94
0     >0     1           1              3    123
1     <0     0           0             92     23
1     <0     0           1              0      6
1     <0     1           0            354     42
1     <0     1           1             72     93
1     ==0    0           0             69     26
1     ==0    0           1              2      1
1     ==0    1           0            156     33
1     ==0    1           1             41     22
1     >0     0           0            333     32
1     >0     0           1              0      0
1     >0     1           0            432      4
1     >0     1           1             17      2
----  -----  ----------  ----------  -----  -----
合計                                  2482    914
```

### 3.1 集計から読める特徴（実データ）

- bit7=0 は NPC_ 914 / CREA 630 で、**全件が level>0**。`bit7=0 かつ level<0` および `bit7=0 かつ level==0` は 0 件 `[確定(データ)]`。
- level<=0 は NPC_ 786（518+268）/ CREA 246（164+82）で、**全件が bit7=1** `[確定(データ)]`。
- bit7=0 でも calcMin または calcMax が非0 のレコードが NPC_ 352 / CREA 218 ある（詳細は §4）。ただし bit7=0 では `FUN_004677f0` は calc 群を読まないため、原版は raw level を返す。
- bit7=1 のうち level>=0 は NPC_ 1050（level=0 268 + level>0 782）/ CREA 120（level=0 82 + level>0 38）。
- bit7=1 で calcMin/Max のどちらかが非0 は NPC_ 1074 / CREA 203。calcMin 非0 の合計は NPC_ 1424 / CREA 413、calcMax 非0 の合計は NPC_ 135 / CREA 248、両方非0 は NPC_ 133 / CREA 240（crosstab からの集計）。calcMin 最大 24、calcMax 最大 99（両種別とも） `[確定(データ)]`。

---

## 4. 境界カテゴリの件数と代表 FormID

```text
カテゴリ                                    NPC_ 件数  CREA 件数
------------------------------------------  ---------  ---------
bit7=0 かつ (calcMin!=0 または calcMax!=0)       352        218
level<0 かつ bit7=0                                0          0
level>=0 かつ bit7=1                            1050        120
```

- `bit7=0 かつ (calcMin/Max 非0)` の内訳:
  - NPC_ 352 = calcMin のみ 349 + 両方 3 + calcMax のみ 0
  - CREA 218 = calcMin のみ 94 + 両方 123 + calcMax のみ 1
- `level<0 かつ bit7=0`: NPC_ 0 / CREA 0 のため代表例なし。
- `level>=0 かつ bit7=1` の内訳: NPC_ 1050 = level=0 268 + level>0 782、CREA 120 = level=0 82 + level>0 38。

代表例（flags は ACBS flags、calc は calcMin/calcMax）:

```text
カテゴリ                   種別  FormID      EDID                                        flags      level  calc
-------------------------  ----  ----------  ------------------------------------------  ---------  -----  ------
bit7=0 & calc非0           NPC_  0x00092A88  SEPrisoner4Syl                              0x100010       4  1/0
bit7=0 & calc非0           NPC_  0x00082362  SEKnottyBramZealot01Dead                    0x1            1  6/10
bit7=0 & calc非0           NPC_  0x00014686  KvatchCastleWallDremoraArcherDead           0x200          1  1/3
bit7=0 & calc非0           CREA  0x0009661A  SEUncleLeo                                  0x10248        2  1/0
bit7=0 & calc非0           CREA  0x0008EFE3  XPKnotCustomSECreatureGrummiteMagusDementia2 0x25C         6  1/10
bit7=0 & calc非0           CREA  0x00014F94  AnvilMGPetImp                               0x70          1  0/3
level<0 & bit7=0           --    --          --                                          --           --  --
level>=0 & bit7=1          NPC_  0x0008EF81  SE04FelldewAddict03                         0x100290       1  1/0
level>=0 & bit7=1          NPC_  0x0008DBF7  SEPrisonSeducerFemaleBoss                   0x108291       2  1/0
level>=0 & bit7=1          NPC_  0x000823BE  SEMdesi                                     0xA290         0  1/0
level>=0 & bit7=1          CREA  0x00094C2B  SECreatureAtronachFlesh5Boss                0x2C8          0  21/0
level>=0 & bit7=1          CREA  0x000825BF  SECreatureJyggalag1                         0x1003C4       0  2/4
level>=0 & bit7=1          CREA  0x0004FEEA  SE03ZombieRiser01DONTBALANCE                 0xC0           1  5/99
```

---

## 5. FUN_004677f0 規則と現行 resolveNpcLevel の差分

- 比較した規則:
  - 原版 `FUN_004677f0`（v1048 の確定規則を適用）: flags bit7=0 は raw level を返す（calcMin/calcMax/下限1 なし）。bit7=1 は Player の s16 レベル（ここでは P と表記）を 16bit 加算 → `calcMin!=0 かつ level<calcMin` なら calcMin → `calcMax!=0 かつ level>calcMax` なら calcMax → `(s16)level<1` なら 1。
  - 現行 `npc_manager.cpp:207-214 resolveNpcLevel(level, playerLevel)`: `level<0` のときだけ playerLevel を加算（playerLevel==0 なら 1）、`level>=0` は `max(1, level)` で playerLevel と calcMin/calcMax を一切使わない。
- 注: 原版の P は Player base の ACBS level（s16）。ここでは P をそのまま Player レベルとして与えた。`P=0` は現行の直接配置 `createNPCFromESM(..., playerLevel=0)`（`renderer.cpp:4885,8224`）既定値との比較で、原版に「0 は不明」の特別扱いはないため原版側も Player レベル 0 として評価している。bit7=0 で負 level のレコードは実データに 0 件なので、原版の戻り値 ushort と符号付き比較の曖昧さは今回の件数・例に影響しない。
- 規則差が出る件数（全 ACBS 保有レコードに対する不一致件数）:

```text
種別   総数   P=0 不一致  P=1 不一致  P=10 不一致  P=25 不一致
-----  ----  ----------  ---------  ----------  ----------
NPC_   2482          169        922         1127         1122
CREA   914            58         94          237          213
```

代表例（各セルは `原版 / 現行`、P は Player レベル）:

```text
種別  FormID      EDID                                 flags      bit7  level  calcMin/Max  P=0      P=1      P=10
----  ----------  -----------------------------------  ---------  ----  -----  -----------  -------  -------  --------
NPC_  0x00096765  SEKnightOfOrderPatrol1               0x100098   1     -5     3/0          3 / 1    3 / 1    5 / 5
NPC_  0x00095243  SE09KnightOfOrder                    0x100290   1     -4     6/10         6 / 1    6 / 1    6 / 6
NPC_  0x0008EF81  SE04FelldewAddict03                  0x100290   1      1     1/0          1 / 1    2 / 1    11 / 1
NPC_  0x000823BE  SEMdesi                              0xA290     1      0     1/0          1 / 1    1 / 1    10 / 1
CREA  0x00094C2B  SECreatureAtronachFlesh5Boss         0x2C8      1      0     21/0         21 / 1   21 / 1   21 / 1
CREA  0x0008F02E  SECreatureGrummiteMagusMania1Level1  0x2DC      1     -2     1/1          1 / 1    1 / 1    1 / 8
CREA  0x0008F02C  SECreatureGrummiteMania1Level1       0x2DC      1     -2     1/3          1 / 1    1 / 1    3 / 8
CREA  0x000825BF  SECreatureJyggalag1                  0x1003C4   1      0     2/4          2 / 1    2 / 1    4 / 1
CREA  0x0004FEEA  SE03ZombieRiser01DONTBALANCE         0xC0       1      1     5/99         5 / 1    5 / 1    11 / 1
```

差分が出ない対照例（bit7=0、calcMin/Max 非0 を含む）:

```text
種別  FormID      EDID                                   flags      bit7  level  calcMin/Max  P=0       P=10
----  ----------  -------------------------------------  ---------  ----  -----  -----------  --------  --------
NPC_  0x000C47EC  Maiqtheliar                            0x8002     0     40     1/0          40 / 40   40 / 40
CREA  0x0009661A  SEUncleLeo                             0x10248    0      2     1/0          2 / 2     2 / 2
CREA  0x0008EFE3  XPKnotCustomSECreatureGrummiteMagusDementia2 0x25C 0   6     1/10         6 / 6     6 / 6
```

- 差分の主因 `[確定(データ)] + [確定(ソース)]`:
  - bit7=1 で level>=0 のレコード（NPC_ 1050 / CREA 120）では、現行実装が `level<0` を PC 相対の条件にしているため、Player レベル加算・calcMin/Max clamp が掛からない（例: NPC `0x000823BE` level=0 は原版が P を返すが現行は常に 1）。
  - bit7=1 の calcMin/calcMax clamp は現行実装に存在しない（例: CREA `0x00094C2B` level=0 calcMin=21 は原版 21、現行 1。CREA `0x0008F02E` level=-2 calcMax=1 は P=10 で原版 1、現行 8）。
  - bit7=0 は実データ全件が level>0 のため、現行実装の `level<0` ゲートは今回の実データの範囲では原版の bit7 ゲートと結果が一致する（bit7=0 かつ level<=0 は 0 件）。ただし bit7=0 の 570 件（NPC_ 352 + CREA 218）は calcMin/Max 非0 で、原版・現行とも calc を使わずに raw level を返すため、この範囲では偶然一致している。

---

## 6. 未確認・限界

- 本走査は ACBS 16B の実測のみで、`FUN_004677f0` の命令再確認は行っていない（v1048 の確定規則をそのまま適用）。`[確定(命令)]` は v1048 由来。
- 原版の加算元 `Player[+0x1C]` の ACBS level が実際の Player レベルと常に一致するか（chargen 初期化・setter 経路）は v1048 時点で `[未確認]` のまま。本集計の P は「Player base ACBS level = Player レベル」とみなした比較値。
- `level` の s16 と `calcMin/calcMax` の u16 の比較規則（signed 32bit、calcMin/calcMax は zero-extend）は v1048 に従った。本 ESM の calcMin 最大 24・calcMax 最大 99 では符号差は現れない。
- ACBS が複数あるレコード、16B 以外の ACBS、展開失敗・境界エラーはいずれも 0 件。`[確定(データ)]`

---

## 7. 成果物

- 走査スクリプト: `/tmp/opencode/acbs_crosstab.py`
- 生の集計 JSON: `/tmp/opencode/acbs_crosstab.json`
- 本レポート: `/tmp/opencode/analysis/284_t1_acbs_crosstab.md`
