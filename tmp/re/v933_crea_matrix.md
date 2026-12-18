id: v933
title: v933 — CREA サブレコード網羅・骨格/アニメ/攻撃の供給元（Lane W）
claim: 入力 /mnt/d/re/Oblivion.esm は md5 1d276c84cbefb66cb420150801f49f3d、277,504,985 B。全走査レコード数 1,167,017（probe2）。対象レコード数: CREA 914 / NPC_ 2482 / RACE 15 / CSTY 126 / F
status: confirmed
kind: 確定
targets: 0x46db00, 0x51dd00, 0x0009407C, 0x4688d0, 0x46dfe0, 0x4f544e43, 0x5446494e, 0x5a46464b, 0xB102E0, 0x0000CF22, 0x00019F10, 0x0002B53D
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x40000, status: hypothesis, text: "- **CREA は 914/914 件が非圧縮**（flags bit `0x40000` を持つ件数 0）。flags 全値: `0x0` 806、`0x80400` 36、`0x400` 60、`0x80000` 12（`v933_out.txt:5`）。既存 `docs/evidence/esm_diff/CREA.md:5` の「914 件、無圧縮」と一致。 [部分確定]"}
  - {target: 0x0009407C, status: hypothesis, text: "- CREA のサブレコード総数 22,189、異なり種別 28。レコードあたりサブレコード数は最小 10（`0x0009407C MS16OgreCreatureTemplate`、種別 10）〜最大 54（`0x00046EC6 TestSkeletalHound`、種別 23）、**サブレコード 0 件のレコードは 0 件**。 [部分確定]"}
  - {target: 00000000, status: hypothesis, text: "NIFT  捨    338        36.98   338    4B（全件 00000000）"}
  - {target: 00000000, status: hypothesis, text: "- `NIFT` 338 件は 338/338 が 4 B `00000000` で、NIFZ を伴うレコード 338/338 と一致（空の数値リスト）。 [部分確定]"}
  - {target: 0x0009407C, status: hypothesis, text: "- サイズ分布の補足（CREA）: `MODL` 45 種の値はすべて `Creatures\\<名前>\\Skeleton*.nif`（44 種が `Skeleton.nif` 大小違い、1 種のみ `Creatures\\Wraith\\Skeleton_Lord.nif`）。MODL 欠落 5 件は `0x0009407C MS16OgreCreatureTemplate` / `0x0007131B MS06UndeadEtheralTemplate` / `0x00068BBD`・`0x00068BBC`・`0x00068BBB`（`MS18TemplateWave01..03`）で、いずれも FULL なし・サブレコード 10〜11 のテンプレート。`NIFZ` 102 種の生値は `hair01.nif`、`Collar.NIF`、`WolfBody.NIF`、`DeerEyes.NIF` 等の追加 NIF 名。 [部分確定]"}
  - {target: 0051dd00, status: hypothesis, text: "- **既知タグの出典**: UESP `Oblivion Mod:Mod File Format/CREA`（2024-07-30 rev 3089126、取得）に 27 種（EDID/FULL/MODL/MODB/MODT/NIFZ/ACBS/SNAM/INAM/RNAM/SPLO/SCRI/CNTO/AIDT/PKID/DATA/ZNAM/CSCR/CSDT/CSDI/CSDC/BNAM/TNAM/WNAM/NAM0/NAM1/KFFZ）。残り 1 種 `NIFT` は UESP 表に無いが、`docs/evidence/esm_diff/CREA.md:48`・`INDEX.md:39`・`tmp/re/v923_analysis_gap.csv:10` に既知として記載され、exe CREA ローダ `FUN_0051dd00` の `0x5446494e`（\"NIFT\"）分岐（`docs/Oblivion_decompiled.c:213088,213090-213098`）と helper `FUN_0046dfe0`（`decompiled.c:87604-87634`）が実装している。28/28 既知。 [部分確定]"}
  - {target: 0x00, status: hypothesis, text: "2. UESP CREA は `DATA` の byte@0 を「? has to be 0x00?」とするが、実データは 0..5 の 6 値（595/97/168/2/51/1）で、`CREA.md:12` は `Type u8@0` と記載。また UESP の `Soul` は u16 だが、実測は byte@4 が 0..5・byte@5 は全件 0 で下位バイトに一致。 [部分確定]"}
  - {target: 0051dd00, status: hypothesis, text: "- **exe 側の参照（CREA ローダ `FUN_0051dd00 @ 0x51dd00`、`decompiled.c:212911-213109`）**:"}
  - {target: 0x4c444f4d, status: hypothesis, text: "- `MODL`（`0x4c444f4d`）と `MODB`（`0x42444f4d`）と `MODT`（`0x54444f4d`）は `LAB_0051dea5`（`:213042-213048`）→ `FUN_0046db00(param_1+0x2b, param_2)`。helper `FUN_0046db00 @ 0x46db00`（`decompiled.c:87260-87313`）は、MODL ならモデル文字列をモデルオブジェクト vcall `+0x18` へ（`:87287-87299`）、MODB なら 4 B を `param_1[3]` へ（`:87280-87285`）、MODT なら `FUN_0046d940` へ（`:87301-87306`）。 [確定(命令)]"}
  - {target: 0x5a46494e, status: hypothesis, text: "- `NIFZ`（`0x5a46494e`）と `NIFT`（`0x5446494e`）は `LAB_0051e169`（`:213088-213098`）→ `FUN_0046dfe0 @ 0x46dfe0`（`:87604-87634`）。NIFT は `FUN_0046de60`（`:87492-`、先頭 u32 count を読み count 件ループ。実データは count=0）、NIFZ は NUL 区切り文字列を `FUN_0046dd70` で追加（`:87618-87632`）。 [確定(命令)]"}
  - {target: 0x668d00, status: hypothesis, text: "- 既定 Idle.KF の検索ディレクトリはモデルパス（MODL）由来で、`0x668d00` / `0x4e3490` がモデルパスから `Data\\Meshes\\<dir>\\Idle.KF` / `Death.KF` を組み立てる（v927 §陰性対照A `v927_anim_struct.md:242-243`）。CREA の MODL も同じ経路のディレクトリを供給する。 [部分確定]"}
  - {target: 004688d0, status: hypothesis, text: "- 同じローダ `FUN_004688d0 @ 0x4688d0`（`decompiled.c:82264-`、`cmp eax,0x5a46464b` = \"KFFZ\"、v927 §1）。"}
  - {target: 0051dd00, status: hypothesis, text: "- CREA 側の呼び出しは CREA ローダ `FUN_0051dd00` の `0x5a46464b` 分岐（`decompiled.c:213076-213083`、`FUN_004688d0(param_1+0x25, param_2)` = レコード+0x94）で、NPC_ 側 `FUN_00527e40` の `0x5284ac`（`param_1+0x25`）と同じ呼び出し規約。 [確定(命令)]（v927 §陰性対照B の再確認）"}
  - {target: 0xB102E0, status: hypothesis, text: "- グループ番号表は静的 `0xB102E0` の 43 件（Idle..JumpLand）でアクター種別に依存せず、TESAnimGroup packed word getter `0x51ac70` / `0x51ac60` / `0x51ac50` も共通。 [確定(命令)]（v927 §3）"}
  - {target: 0x4d414e52, status: hypothesis, text: "- **RNAM 1 B = Attack reach**（914/914）: 値 0..255（52:200, 64:103, 96:93, 80:55, 60:55, 50:43, 70:43, 36:51, 32:62 等）。exe CREA ローダは `0x4d414e52`（\"RNAM\"）で 1 B を `param_1+0x10a` にコピー（`decompiled.c:212943-212945`）。NPC_ の RNAM（4B RACE FormID）とは別物。 [確定(命令)] + [部分確定]"}
  - {target: 0x4d414e5a, status: hypothesis, text: "- **ZNAM 4 B = Combat Style FormID**（883/914）→ CSTY 883/883 解決（CSTY 全 126 件既存、`docs/evidence/esm_diff/CSTY.md`）。exe CREA ローダは `0x4d414e5a` で FormID を読み vcall `+0x124` へ（`decompiled.c:213034-213036`）。CSTY 側は dodgeChance / lrChance / styleFlags / advancedData 等（CSTY.md）。 [確定(命令)] + [部分確定]"}
  - {target: 0x54444941, status: hypothesis, text: "- **AIDT 12 B**（914/914、`decodeCreature` `:759-769`）: Aggression@0 / Confidence@1 / Energy@2 / Responsibility@3 / Services u32@4 / Teaches s8@8 / MaxTraining u8@9 / unused 2B。実測: Aggression 100:371/0:96/5:89/50:68/70:60、Confidence 100:567/70:122/50:65、Energy 50:264/80:190/75:173、Responsibility 0:735/50:161/100:13。exe ローダは `0x54444941`（\"AIDT\"）で `FUN_00468280`（`decompiled.c:213067-213072`、helper `:81935-81954` は byte0-3・u32@4・byte@8・byte@9 を格納）。**NPC_ と同一レイアウト**。 [確定(命令)] + [部分確定]"}
  - {target: 0x4f544e43, status: hypothesis, text: "- **周辺供給**: PKID 878 レコード / 1652 エントリ→PACK（`decodeCreature` `:797-804`）、SPLO 600 レコード / 1380→SPEL 1196 / LVSP 184、SCRI 256→SCPT 256/256、CNTO 678 レコード / 1826（item FormID + count。`decodeCreature` は未読、exe ローダは `0x4f544e43` \"CNTO\" で 8 B を読み `FUN_00469500`/`FUN_00469750` を呼ぶ: `decompiled.c:213054-213059`）、SNAM 805 レコード / 1360→FACT 1360/1360（8B、先頭のみ現行保持）。 [部分確定]"}
  - {target: 0x0009661A, status: hypothesis, text: "#### 4.1 `0x0009661A` SEUncleLeo（FULL \"Uncle Leo\"、23 サブレコード / 23 種）"}
  - {target: 861c8942, status: hypothesis, text: "03 MODB 4   861c8942"}
  - {target: 3db50200, status: hypothesis, text: "04 SPLO 4   3db50200"}
  - {target: 0f1d1800, status: hypothesis, text: "05 SPLO 4   0f1d1800"}
  - {target: 00000000, status: hypothesis, text: "07 NIFT 4   00000000"}
  - {target: 1da00a00, status: hypothesis, text: "13 PKID 4   1da00a00"}
  - {target: 1ca00a00, status: hypothesis, text: "14 PKID 4   1ca00a00"}
  - {target: 396e0800, status: hypothesis, text: "18 ZNAM 4   396e0800"}
  - {target: 00000000, status: hypothesis, text: "19 TNAM 4   00000000"}
  - {target: 0000803f, status: hypothesis, text: "20 BNAM 4   0000803f"}
  - {target: 00001041, status: hypothesis, text: "21 WNAM 4   00001041"}
  - {target: 367a0900, status: hypothesis, text: "22 CSCR 4   367a0900"}
  - {target: 0x00094C2B, status: hypothesis, text: "#### 4.2 `0x00094C2B` SECreatureAtronachFlesh5Boss（FULL \"Mended Flesh Atronach\"、28 サブレコード / 19 種）"}
  - {target: 7111e042, status: hypothesis, text: "MODB 4 7111e042 / NIFT 4 00000000 / NIFZ 44 \"Collar.NIF\""}
  - {target: ae3c0400, status: hypothesis, text: "SPLO×4 (ae3c0400, ad3c0400, ba3c0400, b33c0400)"}
  - {target: a83c0400, status: hypothesis, text: "SCRI 4 a83c0400 / CNTO 8 5c4e040001000000"}
  - {target: 1da00a00, status: hypothesis, text: "PKID×2 (1da00a00, 1ca00a00) / KFFZ 305（12 名）"}
  - {target: bc3c0400, status: hypothesis, text: "RNAM 1 78 / ZNAM 4 bc3c0400 / TNAM 4 00000000 / BNAM 4 6666a63f / WNAM 4 0000a041"}
  - {target: af110400, status: hypothesis, text: "CSCR 4 af110400"}
  - {target: 0x0006E912, status: hypothesis, text: "#### 4.3 `0x0006E912` CreatureWolf（FULL \"Wolf\"、50 サブレコード / 21 種）"}
  - {target: a21a7e42, status: hypothesis, text: "MODL 27 \"Creatures\\Dog\\Skeleton.NIF\" / MODB 4 a21a7e42 / MODT 24 e6ec047734aadb8d..."}
  - {target: 54b50200, status: hypothesis, text: "SPLO×2 (54b50200, 141d1800) / NIFZ 40 \"WolfBody.NIF\""}
  - {target: be470c00, status: hypothesis, text: "AIDT 12 3c4b4b000000000000000000 / PKID×2 (be470c00, bf470c00)"}
  - {target: 454f0600, status: hypothesis, text: "RNAM 1 32 / ZNAM 4 454f0600 / TNAM 4 00000000 / BNAM 4 0000803f / WNAM 4 00004040"}
  - {target: 50150600, status: hypothesis, text: "CSDT/CSDI/CSDC×9（Sound Type 0..8、CSDI は 50150600/51150600/4e150600/4d150600/52150600/4f150600、CSDC 64/4b/46）"}
  - {target: 0x0000CF22, status: hypothesis, text: "0x0000CF22 HorseBayClaudeMaric（FULL \"Bay Horse\"、18 subs / 17 種）"}
  - {target: 0x000C8BCE, status: hypothesis, text: "0x000C8BCE SummonDaedroth（FULL \"Daedroth\"、20 subs / 18 種）"}
  - {target: 0x00086E39, status: hypothesis, text: "- `CREA.md:17-20` の全数（ZNAM 883、TNAM/BNAM/WNAM 914、CSCR 817、SCRI 256、INAM 9、SPLO 1380 (600)、SNAM 1360 (805)、PKID 1652、CNTO 1826）と一致。代表 `SEUncleLeo` の値も `CREA.md:23-30`（RNAM=60, ZNAM=0x00086E39, TNAM=0.0, BNAM=1.0, WNAM=9.0, CSCR=0x00097A36, SNAM first=0x00019F10, SPLO=[0x0002B53D, 0x00181D0F]）と一致（`v933_out.txt:135-158` の ACBS `flags=0x10248`, DATA type=2 combat=40 magic=5 stealth=5 soul=2 health=80 attack=10）。 [部分確定]"}
  - {target: 0x51dd00, status: hypothesis, text: "- 条件3（骨格・アニメ・攻撃の供給元）: PASS（部分未確認あり）。骨格は CREA 自身の MODL/NIFZ（909/914 が MODL 保有、RACE 参照 0、exe ローダ `0x51dd00` → `0x46db00`/`0x46dfe0`）、アニメは同じ KFFZ ローダ `0x4688d0`・同じ 43 表 `0xB102E0`・同じ IDLE 経路（CREA 114 件 vs NPC_ 3 件）、攻撃は DATA 20B + RNAM 1B + ZNAM CSTY + AIDT 12B + KFFZ（ATTR/ATKD 等は 0 件）。NPC_ との差（RNAM の意味、DATA 33B vs 20B、CNAM/技能なし、CNTO 未読）を表にした。 [確定(命令)] + [部分確定]"}
  - {target: 0051dd00, status: hypothesis, text: "- `CSDC` の CREA ローダ内での格納先（`FUN_0051dd00` の switch に `0x43445343` = \"CSDC\" 分岐が見えず、`CSDT`→`CSDI` は `FUN_00519960` 経由）。サウンド解決関数の内部は本レーンで追っていない。 [部分確定]"}
  - {target: 0x18, status: hypothesis, text: "- CREA の `MODL` 文字列を受け取るモデルオブジェクト vcall `+0x18`（`FUN_0046db00` 内 `decompiled.c:87294-87297`）から実際の NIF/骨格ロードまでの経路は本レーンでは追っていない（既存 v927 の Idle.KF パス規約までを確認）。 [部分確定]"}
  - {target: 0x51dd00, status: hypothesis, text: "- CNTO（CREA 在庫 678 レコード / 1826 エントリ）を `decodeCreature` / `CreatureData` に追加するチケットを起票（exe ローダ `0x51dd00` は `0x4f544e43` 分岐で `FUN_00469500`/`FUN_00469750` を呼んでおり、現行は捨てている）。"}
  - {target: 0x46db00, status: hypothesis, text: "- 必要なら exe の `MODL` 消費経路（`0x46db00` vcall +0x18 以降）と `CSDC`/`CSCR` サウンド連鎖を追加の RE チケットで追う。"}
値表: claims.tsv#47856-47906, targets.tsv

# v933 — CREA サブレコード網羅・骨格/アニメ/攻撃の供給元（Lane W）

計測日: 2026-12-16。read-only レーン（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/d/re/Oblivion.exe`、`docs/Oblivion_decompiled.c`（read-only 参照）。
probe/出力: `/tmp/opencode/v933_probe.py`、`/tmp/opencode/v933_probe2.py`、`/tmp/opencode/v933_out.txt`、`/tmp/opencode/v933_out2.txt`、`/tmp/opencode/v933_out3.txt`、`/tmp/opencode/v933_crea_dump.txt`。
既存成果物参照: `tmp/re/v924_npc_record_matrix.md`、`tmp/re/v927_anim_struct.md`、`docs/evidence/esm_diff/CREA.md`、`docs/evidence/esm_diff/NPC_.md`、`docs/evidence/esm_diff/CSTY.md`、`docs/evidence/esm_diff/INDEX.md`、`tmp/re/v923_analysis_gap.csv`、`app/src/main/cpp/assets/esm_reader.cpp` / `esm_reader.h`（読むだけ）。

## 質問

1. ESM 内 CREA 全件のサブレコード種別を全数集計する（レコード数・出現回数・サイズ分布）。NPC_（v924）との差分（CREA のみ / NPC_ のみ / 共通）を表にする。全レコードの展開失敗・サブレコード切り出しエラーがないことを確認する。
2. 未知種別が 0 であることを確認する（既知だが現行 decode が読まないタグは「捨てる」に分類し未知と区別）。現行 `decodeCreature` の 読む / 部分 / 捨てる の 3 分類を `esm_reader.cpp` 行番号付きで付ける。
3. 骨格・アニメーション・攻撃の供給元が NPC_ と共通か別かを切り分ける（骨格: MODL / RACE 参照 / body・skeleton の供給元と exe VA。アニメ: KFFZ の有無と内容、ローダ/グループ表/IDLE 経路。攻撃: 実タグ・AIDT・戦闘関連の供給元と NPC_ との差）。
4. 代表 CREA 数種の FormID とサブレコード一覧を例示する。

## 事実

### 0. 入力・走査・展開・切り出し [部分確定]

- 入力 `/mnt/d/re/Oblivion.esm` は md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B。全走査レコード数 1,167,017（`probe2`）。対象レコード数: `CREA` 914 / `NPC_` 2482 / `RACE` 15 / `CSTY` 126 / `FACT` 476 / `SPEL` 1137 / `SCPT` 2393 / `PACK` 7209（`/tmp/opencode/v933_out.txt:2`、`v933_out2.txt`）。CREA 914 件は v927（914 件）・既存 probe（914 件）と一致。 [部分確定]
- **CREA は 914/914 件が非圧縮**（flags bit `0x40000` を持つ件数 0）。flags 全値: `0x0` 806、`0x80400` 36、`0x400` 60、`0x80000` 12（`v933_out.txt:5`）。既存 `docs/evidence/esm_diff/CREA.md:5` の「914 件、無圧縮」と一致。 [部分確定]
- 展開・切り出しエラーカウンタはすべて 0: `comp_len_mismatch` 0（`NPC_` 2482 件展開成功、宣言サイズ=展開長）、`sub_trunc` 0、`sub_trailing` 0、`bad_grup` 0、`trunc_record` 0、`decode_fail_*` 0（`v933_out.txt:3` の `stats: {'compressed_ok': 2482, 'uncompressed_ok': 914}` のみで 0 件カウンタは出力されず、エラーログ行 0）。CREA の payload 長 0 B のサブレコードも 0 件（`v933_out2.txt` `zero-size subrecords: {}`）。 [部分確定]
- CREA のサブレコード総数 22,189、異なり種別 28。レコードあたりサブレコード数は最小 10（`0x0009407C MS16OgreCreatureTemplate`、種別 10）〜最大 54（`0x00046EC6 TestSkeletalHound`、種別 23）、**サブレコード 0 件のレコードは 0 件**。 [部分確定]
- 現行パーサのコンテナ層: Rust `parse_subrecords` は全タグをそのまま返し（`rust/crates/esm-parser/src/lib.rs:534-551`）、C++ `materialize_record` も全サブレコードを `ESMRecord.subRecords` へコピーする（`esm_reader.cpp:198-217`）。タグ名で「未知だから落とす」分岐は存在しない。 [確定(命令)]

### 1. CREA サブレコード全数集計（914 件） [部分確定]

列: `分類` は §2 の 3 分類。`recs` はそのタグを持つレコード数、`subs` は出現回数、`sizes` は payload 長の分布。件数・サイズは `/tmp/opencode/v933_out.txt`（`v933_probe.py`）の実測。既存 `CREA.md` の全数（ACBS/DATA/AIDT/RNAM 914、ZNAM 883、TNAM/BNAM/WNAM 914、CSCR 817、SCRI 256、INAM 9、SPLO 1380 (600)、SNAM 1360 (805)、PKID 1652、CNTO 1826）と一致（`v923_analysis_gap.csv:10` の「distinct 28 / 17 / 11」とも一致）。 [部分確定]

```text
tag   分類  recs(914)  %       subs   sizes
ACBS  読    914        100.00  914    16B
AIDT  読    914        100.00  914    12B
BNAM  読    914        100.00  914    4B
DATA  読    914        100.00  914    20B
EDID  読    914        100.00  914    var 8..45（34 種）
RNAM  読    914        100.00  914    1B
TNAM  読    914        100.00  914    4B
WNAM  読    914        100.00  914    4B
MODB  捨    909        99.45   909    4B
MODL  読    909        99.45   909    var 27..37（11 種: 32B:234,30B:219,29B:178,27B:68,28B:57,37B:47）
NIFZ  捨    903        98.80   903    var 9..216（102 種: 23B:48,41B:40,80B:36,39B:35,56B:30,19B:26,...）
FULL  読    890        97.37   890    var 4..35（32 種）
ZNAM  読    883        96.61   883    4B
PKID  読    878        96.06   1652   4B
CSCR  読    817        89.39   817    4B
SNAM  部分  805        88.07   1360   8B
CNTO  捨    678        74.18   1826   8B
SPLO  読    600        65.65   1380   4B
MODT  捨    545        59.63   545    var 24..216（7 種: 24B:189,48B:127,72B:122,96B:100,120B:3,144B:3,216B:1）
NIFT  捨    338        36.98   338    4B（全件 00000000）
SCRI  読    256        28.01   256    4B
KFFZ  捨    114        12.47   114    var 14..367（22 種: 305B:40,39B:15,17B:14,14B:8,344B:6,243B:5,...）
CSDC  捨    92         10.07   669    1B
CSDI  捨    92         10.07   669    4B
CSDT  捨    92         10.07   669    4B
NAM0  捨    69         7.55    69     27B:5, 31B:64
NAM1  捨    10         1.09    10     27B:5, 35B:5
INAM  読    9          0.98    9      4B
合計                                       subs 22189（28 種）
```

- SNAM 補足（`v933_out2.txt`）: SNAM は 8 B 固定・1360/1360。うち 384 レコードが複数 SNAM を持つ。rank バイト（v[4]）は全 1360 件が 0。残り 3 B はパターンあり（49465a:610, 154c00:244, a00a00:84, 1a4c00:34, 144c00:33 等）。全 1360 件の先頭 FormID は FACT に解決（`{'FACT': 1360}`）。 [部分確定]
- 参照先検証（`v933_out2.txt`）: `ZNAM` 883→すべて CSTY（883/883）。`CSCR` 817→すべて CREA（817/817）。`SCRI` 256→すべて SCPT（256/256）。`INAM` 9→すべて LVLI（9/9）。`SPLO` 1380→SPEL 1196 / LVSP 184（未解決 0）。`SNAM` 1360→FACT 1360（欠落 0）。`CSDT/CSDI/CSDC` は 92 レコードで 669 個のトリオ（CSDT→CSDI→CSDC の隣接順、669/669、崩れ 0）。 [部分確定]
- `KFFZ` 114 件の NUL 区切り `.kf` 名は合計 879、1 レコードあたり 1〜15 名（1:22, 2:20, 3:2, 5:1, 6:3, 9:9, 11:2, 12:40, 13:7, 14:6, 15:2）。`v927_anim_struct.md:31` の「114 レコード / 879 名前」と一致。 [部分確定]
- `NIFT` 338 件は 338/338 が 4 B `00000000` で、NIFZ を伴うレコード 338/338 と一致（空の数値リスト）。 [部分確定]
- **NPC_ との差分（全数、`v933_out.txt:66-69`）**: 共通 16 / CREA のみ 12 / NPC_ のみ 9（合計 37 種 = 28 + 25 − 16）。 [部分確定]

```text
区分        数  タグ
共通        16  ACBS AIDT CNTO DATA EDID FULL INAM KFFZ MODB MODL PKID RNAM SCRI SNAM SPLO ZNAM
CREA のみ   12  BNAM CSCR CSDC CSDI CSDT MODT NAM0 NAM1 NIFT NIFZ TNAM WNAM
NPC_ のみ   9   CNAM ENAM FGGA FGGS FGTS FNAM HCLR HNAM LNAM
```

```text
tag   区分       CREA recs/subs     NPC_ recs/subs     差分の要点
EDID  共通       914/914            2482/2482          両方ほぼ必須（CREA 100%）
FULL  共通       890/890            2464/2464          CREA は 24 件欠落
MODL  共通       909/909            2482/2482          CREA は 5 テンプレートで欠落
MODB  共通       909/909            2482/2482          CREA のみ 5 件欠落
ACBS  共通       914/914            2482/2482          16B 同一レイアウト
DATA  共通       914/914            2482/2482          CREA 20B（戦闘能力値）/ NPC_ 33B（skills+health+attrs）
AIDT  共通       914/914            2482/2482          12B 同一レイアウト
RNAM  共通       914/914 (1B)       2482/2482 (4B)     CREA=Attack reach u8 / NPC_=RACE FormID
ZNAM  共通       883/883            451/451            両方 CSTY FormID
SNAM  共通       805/1360           2255/4594          8B、複数あり（CREA 384 件が複数）
SPLO  共通       600/1380           1182/3687          SPEL/LVSP
SCRI  共通       256/256            1089/1089          SCPT
INAM  共通       9/9                200/200            LVLI
KFFZ  共通       114/114            3/3                .kf 名リスト、CREA が大幅に多い
PKID  共通       878/1652           2350/10467         PACK 参照
CNTO  共通       678/1826           2405/17152         item FormID + count。CREA では decodeCreature 未読
BNAM  CREA のみ  914/914            -                  f32 Base Scale
TNAM  CREA のみ  914/914            -                  f32 Turning Speed（861 件 0.0、50 件 45.0）
WNAM  CREA のみ  914/914            -                  f32 Foot Weight（3.0:303, 6.0:193, 9.0:73 等）
CSCR  CREA のみ  817/817            -                  CREA FormID（音継承元）
CSDT  CREA のみ  92/669             -                  Sound Type u32（0..8、9 種）
CSDI  CREA のみ  92/669             -                  SOUN FormID（unique 277）
CSDC  CREA のみ  92/669             -                  Chance 1B
MODT  CREA のみ  545/545            -                  24B 倍数（24..216）
NIFZ  CREA のみ  903/903            -                  NUL 区切り追加 NIF 名リスト
NIFT  CREA のみ  338/338            -                  全件 4B 0（空）
NAM0  CREA のみ  69/69              -                  Blood Spray NIF パス
NAM1  CREA のみ  10/10              -                  Blood Decal パス
CNAM  NPC_ のみ  -                  2482/2482          CLAS FormID
ENAM  NPC_ のみ  -                  1866/1866          EYES FormID
FNAM  NPC_ のみ  -                  2482/2482          face race u16
HCLR  NPC_ のみ  -                  2482/2482          hair color
HNAM  NPC_ のみ  -                  2373/2373          HAIR FormID
LNAM  NPC_ のみ  -                  2373/2373          hair length f32
FGGS  NPC_ のみ  -                  2482/2482          FaceGen 200B
FGGA  NPC_ のみ  -                  2482/2482          FaceGen 120B
FGTS  NPC_ のみ  -                  2482/2482          FaceGen 200B
```

- サイズ分布の補足（CREA）: `MODL` 45 種の値はすべて `Creatures\<名前>\Skeleton*.nif`（44 種が `Skeleton.nif` 大小違い、1 種のみ `Creatures\Wraith\Skeleton_Lord.nif`）。MODL 欠落 5 件は `0x0009407C MS16OgreCreatureTemplate` / `0x0007131B MS06UndeadEtheralTemplate` / `0x00068BBD`・`0x00068BBC`・`0x00068BBB`（`MS18TemplateWave01..03`）で、いずれも FULL なし・サブレコード 10〜11 のテンプレート。`NIFZ` 102 種の生値は `hair01.nif`、`Collar.NIF`、`WolfBody.NIF`、`DeerEyes.NIF` 等の追加 NIF 名。 [部分確定]
- DATA 20B の実測内訳（`v933_out.txt:99,111-115`、`v933_out3.txt`）: Type u8@0 = `{0:595, 1:97, 2:168, 3:2, 4:51, 5:1}`、byte@5 = 全 914 件 0（byte@4 の Soul 値は u16 の下位バイトで `{0:6,1:214,2:188,3:376,4:79,5:51}`）、Combat@1 top 50/40/20、Magic@2 top 50/5/0、Stealth@3 top 50/10/30。 [部分確定]

### 2. 現行 `decodeCreature` の 3 分類と未知 0 [確定(命令)]（実測被覆は [部分確定]）

- **定義**: 「読む」= `decodeCreature` が参照して値を保持する。「部分」= 一部だけ参照し残りを落とす。「捨てる」= ESM に出現し文献・既存差分資料で既知だが decode が参照しない（黙って無視）。「未知」= 既存資料（`docs/evidence/esm_diff/CREA.md`・`INDEX.md` 等）・UESP CREA 文献・xEdit 定義・exe ローダのいずれにも記載がないタグ。 [確定(命令)]
- **読み手** `decodeCreature`（`app/src/main/cpp/assets/esm_reader.cpp:724-807`）:
  - **読む 16 種**: EDID `:727` / FULL `:728` / MODL `:729` / ACBS `:732-742` / DATA `:746-757` / AIDT `:760-769` / RNAM `:772-774` / ZNAM `:775` / TNAM `:776-778` / BNAM `:779-781` / WNAM `:782-784` / CSCR `:785` / SCRI `:787` / INAM `:788` / SPLO `:789-793` / PKID `:797-804`。格納先は `CreatureData`（`esm_reader.h:329-383`）。 [確定(命令)]
  - **部分 1 種**: SNAM `:786`（`getFormID("SNAM")`）。`getFormID` は `findSubRecord` の先頭ヒットのみ読む（`esm_reader.cpp:128-132`、`findSubRecord` は `:91-99`）。CREA は 805 レコード・1360 件中 384 レコードが複数 SNAM を持つが、先頭の FormID のみ `factionID` に格納し、rank（全件 0）・3 B フラグ・2 件目以降を捨てる。 [確定(命令)] + [部分確定]
  - **捨てる 11 種**: CNTO / CSDC / CSDI / CSDT / KFFZ / MODB / MODT / NAM0 / NAM1 / NIFT / NIFZ（`decodeCreature` 内に参照なし）。特に CNTO は `decodeNPC`（`:708-719`）と `decodeContainer`（`:1558-`）では読むが、`decodeCreature` には読取がなく `CreatureData` にも items フィールドがない。 [確定(命令)]
  - **未知 0 種**（合計 28 種）。28 種すべて既知リストに含まれ、`v933_out.txt:71-73` で `unknown (not in KNOWN_CREA): []`。 [部分確定]
- **既知タグの出典**: UESP `Oblivion Mod:Mod File Format/CREA`（2024-07-30 rev 3089126、取得）に 27 種（EDID/FULL/MODL/MODB/MODT/NIFZ/ACBS/SNAM/INAM/RNAM/SPLO/SCRI/CNTO/AIDT/PKID/DATA/ZNAM/CSCR/CSDT/CSDI/CSDC/BNAM/TNAM/WNAM/NAM0/NAM1/KFFZ）。残り 1 種 `NIFT` は UESP 表に無いが、`docs/evidence/esm_diff/CREA.md:48`・`INDEX.md:39`・`tmp/re/v923_analysis_gap.csv:10` に既知として記載され、exe CREA ローダ `FUN_0051dd00` の `0x5446494e`（"NIFT"）分岐（`docs/Oblivion_decompiled.c:213088,213090-213098`）と helper `FUN_0046dfe0`（`decompiled.c:87604-87634`）が実装している。28/28 既知。 [部分確定]
- **文書と実データ/コードの食い違い（報告）**:
  1. UESP CREA は `SNAM` を `struct[10]` と記載するが、実データは 1360/1360 件が 8 B（FormID 4B + rank 1B + 3B）。`CREA.md:19` と現行コード（先頭 4B のみ保持）は 8 B 前提。 [部分確定]
  2. UESP CREA は `DATA` の byte@0 を「? has to be 0x00?」とするが、実データは 0..5 の 6 値（595/97/168/2/51/1）で、`CREA.md:12` は `Type u8@0` と記載。また UESP の `Soul` は u16 だが、実測は byte@4 が 0..5・byte@5 は全件 0 で下位バイトに一致。 [部分確定]
  3. UESP CREA 表に `NIFT` の行が無い（実データ 338 件・exe ローダ実装あり）。 [部分確定]
  4. `docs/evidence/esm_diff/CREA.md:48` は「NIFZ/NIFT/MOD*/KFFZ のモデル列挙」を未実装・記録のみと書くが、現行 `decodeCreature` は `MODL` を `modelPath` に読んでいる（`esm_reader.cpp:729`）。未読なのは MODB/MODT（MOD* の一部）であり、MODL は「読む」に分類される。 [確定(命令)]
  5. UESP CREA の `ACBS` flags 表・`AIDT` の aiFlags 名は UESP 記載のまま（本レーンでは ACBS flags のビット意味の個別再検証は未実施）。 [部分確定]

### 3. 骨格・アニメーション・攻撃の供給元（NPC_ との共通/別） [部分確定]（exe 分は [確定(命令)] を含む）

#### 3.1 骨格・body の供給元

- **CREA は RACE を参照しない**。全 914 件の 4 B サブレコード payload を全 RACE 15 件の FormID と照合して一致 0 件（`v933_out.txt:131` `CREA 4B payloads pointing at RACE: {}`）。RNAM は 914/914 件が 1 B の Attack reach（`v933_out.txt:13,120`）。`decodeCreature` も RNAM を `attackReach = rnam->data[0]` として読む（`esm_reader.cpp:771-774`）。 [部分確定]
- **CREA 自身の MODL が骨格/body の供給元**。MODL 909/914（欠落 5 件はテンプレート）、45 種すべてが `Creatures\<名前>\Skeleton*.nif`（例: `Creatures\Zombie\Skeleton.NIF`、`Creatures\Goblin\Skeleton.NIF`、`Creatures\Horse\Skeleton.NIF`、`Creatures\Skeleton\skeleton.NIF`、`Creatures\Wraith\Skeleton_Lord.nif`）。UESP は MODL を "Skeletal NIF-filename with directory" と記載。 [部分確定]
- **補助パーツ**: MODB 909/914（4 B f32、モデル境界半径相当）、NIFZ 903/914（追加 NIF 名リスト。例 `WolfBody.NIF`, `DeerEyes.NIF`, `GoblinChest01.NIF`, `Collar.NIF`）、NIFT 338/914（4 B 全件 0 の空リスト）、MODT 545/914（24〜216 B）。 [部分確定]
- **exe 側の参照（CREA ローダ `FUN_0051dd00 @ 0x51dd00`、`decompiled.c:212911-213109`）**:
  - `MODL`（`0x4c444f4d`）と `MODB`（`0x42444f4d`）と `MODT`（`0x54444f4d`）は `LAB_0051dea5`（`:213042-213048`）→ `FUN_0046db00(param_1+0x2b, param_2)`。helper `FUN_0046db00 @ 0x46db00`（`decompiled.c:87260-87313`）は、MODL ならモデル文字列をモデルオブジェクト vcall `+0x18` へ（`:87287-87299`）、MODB なら 4 B を `param_1[3]` へ（`:87280-87285`）、MODT なら `FUN_0046d940` へ（`:87301-87306`）。 [確定(命令)]
  - `NIFZ`（`0x5a46494e`）と `NIFT`（`0x5446494e`）は `LAB_0051e169`（`:213088-213098`）→ `FUN_0046dfe0 @ 0x46dfe0`（`:87604-87634`）。NIFT は `FUN_0046de60`（`:87492-`、先頭 u32 count を読み count 件ループ。実データは count=0）、NIFZ は NUL 区切り文字列を `FUN_0046dd70` で追加（`:87618-87632`）。 [確定(命令)]
  - CREA ローダのタグ分岐に RACE 参照用の分岐は無い（取り扱うタグは `decompiled.c:212941-213104` の switch に列挙: FULL/RNAM/CSDI/SCRI/MODL/BNAM/INAM/MODB/NAM0/NAM1/DATA/EDID/PKID/SPLO/SNAM/TNAM/WNAM/ZNAM/MODT/ACBS/CNTO/CSCR/AIDT/KFFZ/CSDT/NIFT/NIFZ）。 [確定(命令)]
- **NPC_ との差**: NPC_ は `RNAM` が 4 B の RACE FormID（2482/2482、v924）で、骨格は RACE の body/skeleton と NPC 個別 `MODL`（2482/2482、humen=`skeleton.nif` / beast=`SkeletonBeast.NIF` 等）+ FaceGen（FGGS/FGGA/FGTS）。CREA には RACE FormID・CNAM・FaceGen 相当が無く、MODL（/NIFZ）だけが骨格・body の供給元。 [部分確定]（NPC_ 側は v924 の記載参照）
- 既定 Idle.KF の検索ディレクトリはモデルパス（MODL）由来で、`0x668d00` / `0x4e3490` がモデルパスから `Data\Meshes\<dir>\Idle.KF` / `Death.KF` を組み立てる（v927 §陰性対照A `v927_anim_struct.md:242-243`）。CREA の MODL も同じ経路のディレクトリを供給する。 [部分確定]

#### 3.2 アニメーション（KFFZ）の供給元

- CREA の `KFFZ` は **114/914 レコード（12.47%）・114 サブレコード・879 名前**。1〜15 ファイル名、payload は NUL 区切りの `.kf` 名リスト（例 `SEUncleLeo`: 305 B、`CreatureWolf`: 17 B `forward_wolf.kf\0\0`）。サイズ 22 種 `14..367 B`。v927 の実測（114 レコード / 879 名前）と一致。 [部分確定]
- **NPC_ と同じ仕組み**:
  - 同じローダ `FUN_004688d0 @ 0x4688d0`（`decompiled.c:82264-`、`cmp eax,0x5a46464b` = "KFFZ"、v927 §1）。
  - CREA 側の呼び出しは CREA ローダ `FUN_0051dd00` の `0x5a46464b` 分岐（`decompiled.c:213076-213083`、`FUN_004688d0(param_1+0x25, param_2)` = レコード+0x94）で、NPC_ 側 `FUN_00527e40` の `0x5284ac`（`param_1+0x25`）と同じ呼び出し規約。 [確定(命令)]（v927 §陰性対照B の再確認）
  - グループ番号表は静的 `0xB102E0` の 43 件（Idle..JumpLand）でアクター種別に依存せず、TESAnimGroup packed word getter `0x51ac70` / `0x51ac60` / `0x51ac50` も共通。 [確定(命令)]（v927 §3）
  - 既定 idle は両者ともモデルパス規約 + BSA `Idle.KF` + ESM `IDLE` フォーム（650 件、ANAM low7/bit7 規約）経由。CREA 用 IDLE 236 件（v927 §陰性対照B）。 [部分確定]
- **NPC_ との差**: KFFZ 保有率が CREA 12.47%（114 件）に対し NPC_ 0.12%（3 件）。ファイル名はクリーチャー個別（`HandToHandAttackLeft.kf` 等の部位/攻撃用や `forward_wolf.kf`）。CREA 専用のグループ表・専用ローダは存在しない。 [部分確定] / [確定(命令)]（専用表なし）

#### 3.3 攻撃の供給元

- **実タグ確認**: CREA 28 種に `ATTR` / `ATKD` / `ATTK` 等の攻撃専用サブレコードは **0 件**（`v933_out.txt:71` の観測 28 種に含まれない）。攻撃は DATA / RNAM / ZNAM / AIDT と KFFZ の攻撃アニメで供給される。 [部分確定]
- **DATA 20 B**（914/914、`decodeCreature` `:746-757`、exe ローダ DATA 分岐 `decompiled.c:212993-212995`）: Type@0、Combat@1、Magic@2、Stealth@3、Soul@4、unused@5、Health u16@6、unused 2B@8-9、**Attack Damage u16@10**、attributes[8]@12-19。実測: Combat は 50:170 / 40:106 / 20:106 / 25:85 / 35:73、Magic は 50:301、Stealth は 50:163 等。 [部分確定]（offsets は既存 CREA.md と実測一致）
- **RNAM 1 B = Attack reach**（914/914）: 値 0..255（52:200, 64:103, 96:93, 80:55, 60:55, 50:43, 70:43, 36:51, 32:62 等）。exe CREA ローダは `0x4d414e52`（"RNAM"）で 1 B を `param_1+0x10a` にコピー（`decompiled.c:212943-212945`）。NPC_ の RNAM（4B RACE FormID）とは別物。 [確定(命令)] + [部分確定]
- **ZNAM 4 B = Combat Style FormID**（883/914）→ CSTY 883/883 解決（CSTY 全 126 件既存、`docs/evidence/esm_diff/CSTY.md`）。exe CREA ローダは `0x4d414e5a` で FormID を読み vcall `+0x124` へ（`decompiled.c:213034-213036`）。CSTY 側は dodgeChance / lrChance / styleFlags / advancedData 等（CSTY.md）。 [確定(命令)] + [部分確定]
- **AIDT 12 B**（914/914、`decodeCreature` `:759-769`）: Aggression@0 / Confidence@1 / Energy@2 / Responsibility@3 / Services u32@4 / Teaches s8@8 / MaxTraining u8@9 / unused 2B。実測: Aggression 100:371/0:96/5:89/50:68/70:60、Confidence 100:567/70:122/50:65、Energy 50:264/80:190/75:173、Responsibility 0:735/50:161/100:13。exe ローダは `0x54444941`（"AIDT"）で `FUN_00468280`（`decompiled.c:213067-213072`、helper `:81935-81954` は byte0-3・u32@4・byte@8・byte@9 を格納）。**NPC_ と同一レイアウト**。 [確定(命令)] + [部分確定]
- **周辺供給**: PKID 878 レコード / 1652 エントリ→PACK（`decodeCreature` `:797-804`）、SPLO 600 レコード / 1380→SPEL 1196 / LVSP 184、SCRI 256→SCPT 256/256、CNTO 678 レコード / 1826（item FormID + count。`decodeCreature` は未読、exe ローダは `0x4f544e43` "CNTO" で 8 B を読み `FUN_00469500`/`FUN_00469750` を呼ぶ: `decompiled.c:213054-213059`）、SNAM 805 レコード / 1360→FACT 1360/1360（8B、先頭のみ現行保持）。 [部分確定]
- **攻撃アニメ**: KFFZ の `.kf` 名 + 43 グループ表（AttackBow/AttackLeft/AttackRight/AttackPower/AttackForwardPower 等、v927 §3）経由。CREA 例 `SEUncleLeo` は 12 ファイル（`HandToHandAttackLeft.kf`, `HandToHandAttackLeftPower.kf`, ...）。NPC_ と同じ仕組みで、CREA 専用の攻撃サブレコードや別テーブルは無い。 [部分確定] / [確定(命令)]（同じ 43 表・同じローダ）
- **NPC_ との差**: NPC_ は攻撃技能を DATA 33B の skills[21]（Blade/Blunt/HandToHand 等）と CNAM CLAS クラス、装備（CNTO を読む）、ZNAM CSTY、AIDT で持つ。CREA は技能 21 個・クラスを持たず、DATA 20B の Combat/Magic/Stealth と Attack Damage、RNAM reach、CSTY、AIDT で持つ。AIDT / ZNAM→CSTY / PKID / SPLO / SCRI / SNAM / CNTO のサブレコード形式は共通。 [部分確定]

### 4. 代表 CREA（FormID とサブレコード一覧） [部分確定]

`v933_out.txt:135-448` の実測。完全列挙 3 件 + 要約 2 件。

#### 4.1 `0x0009661A` SEUncleLeo（FULL "Uncle Leo"、23 サブレコード / 23 種）

```text
00 EDID 11  "SEUncleLeo"
01 FULL 10  "Uncle Leo"
02 MODL 30  "Creatures\Zombie\Skeleton.NIF"
03 MODB 4   861c8942
04 SPLO 4   3db50200
05 SPLO 4   0f1d1800
06 NIFZ 114 "hair01.nif"（NUL 区切り）
07 NIFT 4   00000000
08 ACBS 16  480201000000a5000000020001000000
09 SNAM 8   109f01000049465a
10 CNTO 8   eefa030001000000
11 CNTO 8   8536030001000000
12 AIDT 12  051e50000000000000000000
13 PKID 4   1da00a00
14 PKID 4   1ca00a00
15 KFFZ 305 HandToHandAttackLeft.kf\0...（12 名）
16 DATA 20  022805050200500000000a00321e23140c3c0a19
17 RNAM 1   3c
18 ZNAM 4   396e0800
19 TNAM 4   00000000
20 BNAM 4   0000803f
21 WNAM 4   00001041
22 CSCR 4   367a0900
```

#### 4.2 `0x00094C2B` SECreatureAtronachFlesh5Boss（FULL "Mended Flesh Atronach"、28 サブレコード / 19 種）

```text
EDID "SECreatureAtronachFlesh5Boss" / FULL "Mended Flesh Atronach"
MODL 37 "Creatures\FleshAtronach\Skeleton.nif"
MODB 4 7111e042 / NIFT 4 00000000 / NIFZ 44 "Collar.NIF"
SPLO×4 (ae3c0400, ad3c0400, ba3c0400, b33c0400)
ACBS 16 c8020000010032000000000015000000
SNAM×4 (7b1104000049465a, ed3f05000049465a, 005304000049465a, 1fdb09000049465a)
SCRI 4 a83c0400 / CNTO 8 5c4e040001000000
AIDT 12 646450000000000000000000
PKID×2 (1da00a00, 1ca00a00) / KFFZ 305（12 名）
DATA 20 01211c0105000a0000001a00641e23500c640a32
RNAM 1 78 / ZNAM 4 bc3c0400 / TNAM 4 00000000 / BNAM 4 6666a63f / WNAM 4 0000a041
CSCR 4 af110400
```

#### 4.3 `0x0006E912` CreatureWolf（FULL "Wolf"、50 サブレコード / 21 種）

```text
EDID "CreatureWolf" / FULL "Wolf"
MODL 27 "Creatures\Dog\Skeleton.NIF" / MODB 4 a21a7e42 / MODT 24 e6ec047734aadb8d...
SPLO×2 (54b50200, 141d1800) / NIFZ 40 "WolfBody.NIF"
ACBS 16 50030000000064000000010001000000
SNAM×2 (533f030000154c00, 1300000000154c00)
CNTO×2 (e228020001000000, eefa030001000000)
AIDT 12 3c4b4b000000000000000000 / PKID×2 (be470c00, bf470c00)
KFFZ 17 "Forward_Wolf.kf" / DATA 20 0019051901001400000005001e19232816230a2d
RNAM 1 32 / ZNAM 4 454f0600 / TNAM 4 00000000 / BNAM 4 0000803f / WNAM 4 00004040
CSDT/CSDI/CSDC×9（Sound Type 0..8、CSDI は 50150600/51150600/4e150600/4d150600/52150600/4f150600、CSDC 64/4b/46）
```

#### 4.4 他 2 件（要約）

```text
0x0000CF22 HorseBayClaudeMaric（FULL "Bay Horse"、18 subs / 17 種）
  EDID/FULL/MODL "Creatures\Horse\Skeleton.NIF"/MODB/NIFZ "Bridle.NIF"/ACBS/SNAM/AIDT/
  PKID×3/DATA/RNAM 40/ZNAM/TNAM/BNAM/WNAM/CSCR
0x000C8BCE SummonDaedroth（FULL "Daedroth"、20 subs / 18 種）
  EDID/FULL/MODL "Creatures\Daedroth\Skeleton.NIF"/MODB/MODT 24/SPLO×3/NIFZ "Daedroth.NIF"/
  ACBS/AIDT/PKID×2/DATA/RNAM 60/ZNAM/TNAM/BNAM/WNAM/CSCR
```

## 陰性対照

### 1. NPC_ 表（v924）との突き合わせが空振りでないこと [部分確定]

- 集合差分は共通 16 / CREA のみ 12 / NPC_ のみ 9（`v933_out.txt:66-69`）。共通 16 は両側とも実数あり（例: ACBS は CREA 914/914・NPC_ 2482/2482、AIDT 同、CNTO は CREA 678 レコード/1826 回・NPC_ 2405/17152、SNAM は CREA 805/1360・NPC_ 2255/4594、PKID は CREA 878/1652・NPC_ 2350/10467、KFFZ は CREA 114/114・NPC_ 3/3）。 [部分確定]
- CREA のみ 12 種は実数あり: BNAM/TNAM/WNAM 914、CSCR 817、NIFZ 903、MODT 545、NIFT 338、CSDC/CSDI/CSDT 92 レコード/669 回、NAM0 69、NAM1 10。NPC_ のみ 9 種は実数あり: CNAM 2482、FGGS/FGGA/FGTS 2482、FNAM/HCLR 2482、HNAM/LNAM 2373、ENAM 1866。 [部分確定]
- 既存 v924 の NPC_ 全数値（25 種、例: CNTO 17152、PKID 10467、SNAM 4594、KFFZ 3、CNAM 2482、FGGS 2482 等）を本 probe で再計算し、全 25 種・全数が一致（`v933_out.txt:37-64`）。突き合わせは空振りしていない。 [部分確定]

### 2. 未知判定・全件走査が機能していること [部分確定]

- 既知リスト（UESP CREA 27 種 + NIFT）に `MODL`/`NIFT`/`KFFZ` を入れると `known`、存在しない `ZZZZ` と CREA に無い `ATKD` を入れると `UNKNOWN` と返ることを実際に実行して確認（`/tmp/opencode/v933_out3.txt` `unknown-check` 行）。判定器は固定空集合ではなく、28 種すべてを正しく既知側に分類し未知 0 を返す。 [部分確定]
- 仮に既知リストを UESP の 27 種のみにすると `NIFT` が未知に誤判定されるが、既存 docs（`CREA.md:48`）・`v923_analysis_gap.csv:10`・exe ローダ（`decompiled.c:213088`）の 3 系統で既知を確認できるため未知ではない。 [部分確定]
- サブレコード 0 件のレコードは CREA 0/914（最小 10・最大 54、`v933_out.txt:6`、`v933_out2.txt`）。全 914 件がタグ集計に寄与しており、空レコードの取りこぼしは無い。 [部分確定]
- パース検査の陰性対照: 同じ walker/`parse_subs` は `NPC_` 2482 件の圧縮レコードを宣言サイズ一致で全件展開し（不一致 0）、CREA 914 件を無圧縮で全件切り出し（`p += 6 + sz` 終端が body 長と厳密一致、trailing 0）。`stats` にエラー種別が 1 つも出力されず、既存値（CREA 914 / NPC_ 2482 / KFFZ 114 / NPC_ KFFZ 3 / CREA sub 22,189）と全数一致。 [部分確定]

### 3. 既存成果物との数値一致 [部分確定]

- `CREA.md:17-20` の全数（ZNAM 883、TNAM/BNAM/WNAM 914、CSCR 817、SCRI 256、INAM 9、SPLO 1380 (600)、SNAM 1360 (805)、PKID 1652、CNTO 1826）と一致。代表 `SEUncleLeo` の値も `CREA.md:23-30`（RNAM=60, ZNAM=0x00086E39, TNAM=0.0, BNAM=1.0, WNAM=9.0, CSCR=0x00097A36, SNAM first=0x00019F10, SPLO=[0x0002B53D, 0x00181D0F]）と一致（`v933_out.txt:135-158` の ACBS `flags=0x10248`, DATA type=2 combat=40 magic=5 stealth=5 soul=2 health=80 attack=10）。 [部分確定]
- `v927_anim_struct.md:31` の KFFZ（CREA 114 件 / 879 名前、NPC_ 3 件）と一致。`v923_analysis_gap.csv:10` の「CREA distinct 28、内訳 17 / 11」とも一致（本表: 読む 16 + 部分 1 = 17、捨てる 11）。 [部分確定]

## 判定

- 条件1（CREA 全数集計とエラー 0）: PASS。914/914 件走査、28 種・22,189 サブレコード、展開失敗 0・切り出しエラー 0・0 件レコード 0。サイズ分布・参照先解決まで実測（§1、`v933_out.txt`）。 [部分確定]
- 条件2（未知 0・3 分類）: PASS。28 種すべて既知（UESP 27 + NIFT、docs/exe で裏取り）、未知 0 種。`decodeCreature`（`esm_reader.cpp:724-807`）は 読む 16 / 部分 1（SNAM）/ 捨てる 11。CNTO が CREA で未読である点を明記。 [確定(命令)] + [部分確定]
- 条件3（骨格・アニメ・攻撃の供給元）: PASS（部分未確認あり）。骨格は CREA 自身の MODL/NIFZ（909/914 が MODL 保有、RACE 参照 0、exe ローダ `0x51dd00` → `0x46db00`/`0x46dfe0`）、アニメは同じ KFFZ ローダ `0x4688d0`・同じ 43 表 `0xB102E0`・同じ IDLE 経路（CREA 114 件 vs NPC_ 3 件）、攻撃は DATA 20B + RNAM 1B + ZNAM CSTY + AIDT 12B + KFFZ（ATTR/ATKD 等は 0 件）。NPC_ との差（RNAM の意味、DATA 33B vs 20B、CNAM/技能なし、CNTO 未読）を表にした。 [確定(命令)] + [部分確定]
- 条件4（代表 CREA 例示）: PASS。4 件（SEUncleLeo / AtronachFlesh5Boss / CreatureWolf / 他 2 件）の FormID・サブレコードを列挙（§4）。 [部分確定]
- 陰性対照: PASS。タグ差分 16/12/9 の実数、未知判定器の陽性/陰性テスト、0 件レコード 0・最小 10 最大 54、既存 docs 数値一致を確認。 [部分確定]

## 未確認

- `MODT` の内部構造（24 B 単位の何のデータか）と `NIFT` の要素形式（実データ全件 count=0 のため 1 件も観測できない）。exe の `FUN_0046d940` / `FUN_0046de60` の呼び先までは追っていない。 [部分確定]
- `CSDC` の CREA ローダ内での格納先（`FUN_0051dd00` の switch に `0x43445343` = "CSDC" 分岐が見えず、`CSDT`→`CSDI` は `FUN_00519960` 経由）。サウンド解決関数の内部は本レーンで追っていない。 [部分確定]
- CREA の `MODL` 文字列を受け取るモデルオブジェクト vcall `+0x18`（`FUN_0046db00` 内 `decompiled.c:87294-87297`）から実際の NIF/骨格ロードまでの経路は本レーンでは追っていない（既存 v927 の Idle.KF パス規約までを確認）。 [部分確定]
- `CSCR`（817 件、音継承元 CREA）の exe 側消費関数と連鎖解決は未追跡。参照先 817/817 が CREA であることのみ実測。 [部分確定]
- DLC / 追加プラグインの CREA は未走査（`Oblivion.esm` 914 件のみ）。 [部分確定]

## 次

- CNTO（CREA 在庫 678 レコード / 1826 エントリ）を `decodeCreature` / `CreatureData` に追加するチケットを起票（exe ローダ `0x51dd00` は `0x4f544e43` 分岐で `FUN_00469500`/`FUN_00469750` を呼んでおり、現行は捨てている）。
- 描画/アニメ用に未読の CREA フィールド（MODB/MODT/NIFZ/NIFT/KFFZ/NAM0/NAM1/CSDT/CSDI/CSDC/CSCR、複数 SNAM）を既存バックログ（`INDEX.md` CREA 行・`#284`）と突き合わせて整理。
- 必要なら exe の `MODL` 消費経路（`0x46db00` vcall +0x18 以降）と `CSDC`/`CSCR` サウンド連鎖を追加の RE チケットで追う。

## 停止条件判定

**非該当（未知種別 0 種）。** 観測 28 種すべてが既知（UESP CREA 27 種 + docs/xEdit/exe 既知の `NIFT`）、未知タグ 0 種。展開失敗 0・サブレコード切り出しエラー 0・GRUP 破損 0・サブレコード 0 件レコード 0。全項目を完遂した。
