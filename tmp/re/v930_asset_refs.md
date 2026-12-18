id: v930
title: v930 — RACE 15 / NPC_ 2482 の MODL・ICON 参照と BSA 解決（Lane X）
claim: 2. 不在パスを参照元（RACE / NPC_）と種別（体部 / 頭部 / 装備 / その他）に分類し、判定根拠を書く。
status: confirmed
kind: 確定
targets: 0x703, 0x707, 0x000223C7, 0x00023FE9, 0x00000907, 0x00013640, 0x0005308E, 0x40000000, 0x0000129C, 0x00002B0A, 0x00002C24, 0x00009275
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x000223C7, status: hypothesis, text: "4. Khajiit `0x000223C7` / Argonian `0x00023FE9` の 19 部品と全 15 RACE の合計について MODL / ICON を個別一覧化する。"}
  - {target: 0x0, status: hypothesis, text: "- RACE 15 件は無圧縮（flags `0x0`）、NPC_ 2482 件は全件圧縮（flags bit `0x40000`、先頭 u32 非圧縮長＋zlib）。展開長不一致・サブレコード切り出し異常は 0 件。 [確定(命令)]"}
  - {target: 0x67, status: hypothesis, text: "- 17 BSA すべてをヘッダ＋フォルダブロック＋ファイル名表で走査。全アーカイブ version `0x67`、エントリ総数 147,629、ヘッダの folder/file 数と一致。既存 `/tmp/opencode/v923/bsa_files.tsv` の 147,629 件とキー集合・サイズ・圧縮フラグが全一致（`keys equal True values equal True`）。 [確定(命令)]"}
  - {target: 0x14, status: hypothesis, text: "6. `MODL`/`ICON` の生文字列は NUL 終端を除いた ASCII。CSV の `body_off_hex` は展開後レコード body 先頭からの相対オフセット（RACE は無圧縮なので実ファイル位置 = `rec_off + 0x14 + body_off`、NPC_ は圧縮レコードのため展開後 body 内オフセット）。"}
  - {target: 0x67, status: hypothesis, text: "DLCBattlehornCastle.bsa                 0x67   0x703   15      388     0"}
  - {target: 0x67, status: hypothesis, text: "DLCFrostcrag.bsa                         0x67   0x707   4       49      0"}
  - {target: 0x67, status: hypothesis, text: "DLCHorseArmor.bsa                        0x67   0x703   4       46      0"}
  - {target: 0x67, status: hypothesis, text: "DLCOrrery.bsa                            0x67   0x707   4       90      0"}
  - {target: 0x67, status: hypothesis, text: "DLCShiveringIsles - Meshes.bsa           0x67   0x703   138     3017    2483"}
  - {target: 0x67, status: hypothesis, text: "DLCShiveringIsles - Sounds.bsa           0x67   0x703   116     499     0"}
  - {target: 0x67, status: hypothesis, text: "DLCShiveringIsles - Textures.bsa         0x67   0x703   178     1869    23"}
  - {target: 0x67, status: hypothesis, text: "DLCShiveringIsles - Voices.bsa           0x67   0x703   15      19089   0"}
  - {target: 0x67, status: hypothesis, text: "DLCThievesDen.bsa                        0x67   0x703   7       65      0"}
  - {target: 0x67, status: hypothesis, text: "DLCVileLair.bsa                          0x67   0x707   8       57      0"}
  - {target: 0x67, status: hypothesis, text: "Knights.bsa                              0x67   0x703   66      4810    0"}
  - {target: 0x67, status: hypothesis, text: "Oblivion - Meshes.bsa                    0x67   0x787   524     20182   2617"}
  - {target: 0x67, status: hypothesis, text: "Oblivion - Misc.bsa                      0x67   0x703   10      115     0"}
  - {target: 0x67, status: hypothesis, text: "Oblivion - Sounds.bsa                    0x67   0x713   376     1533    0"}
  - {target: 0x67, status: hypothesis, text: "Oblivion - Textures - Compressed.bsa     0x67   0x707   1090    18040   204"}
  - {target: 0x67, status: hypothesis, text: "Oblivion - Voices1.bsa                   0x67   0x703   6       33198   0"}
  - {target: 0x67, status: hypothesis, text: "Oblivion - Voices2.bsa                   0x67   0x703   6       44582   0"}
  - {target: 0x00013640, status: hypothesis, text: "- ベース BSA 未解決 25 件の内訳（参照元×種別）: RACE 頭部 8（DarkSeducer 3 + GoldenSaint 3 + Sheogorath 2）、RACE 体部 16（DarkSeducer 8 + GoldenSaint 8）、NPC_ その他 1（SESheogorath `0x00013640` の MODL）、装備 0。 [確定(命令)]"}
  - {target: 0x000223C7, status: hypothesis, text: "#### Khajiit `0x000223C7`（off `0x2297C`、MODL 11 / ICON 17 / 合計 28 サブレコード参照）"}
  - {target: 0x00023FE9, status: hypothesis, text: "#### Argonian `0x00023FE9`（off `0x20409`、MODL 9 / ICON 15 / 合計 24 サブレコード参照）"}
  - {target: 00000019, status: hypothesis, text: "VampireRace   00000019  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 00000907, status: hypothesis, text: "Imperial      00000907  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 00000D43, status: hypothesis, text: "Redguard      00000D43  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 0001208E, status: hypothesis, text: "DarkSeducer   0001208E  24    9     15    9          7          0                    8          13    11        0"}
  - {target: 0001208F, status: hypothesis, text: "GoldenSaint   0001208F  24    9     15    9          7          0                    8          13    11        0"}
  - {target: 000191C0, status: hypothesis, text: "Orc           000191C0  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 000191C1, status: hypothesis, text: "DarkElf       000191C1  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 00019204, status: hypothesis, text: "HighElf       00019204  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 000223C7, status: hypothesis, text: "Khajiit       000223C7  28    11    17    9          7          2                    10         28    0         0"}
  - {target: 000223C8, status: hypothesis, text: "WoodElf       000223C8  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 000224FC, status: hypothesis, text: "Breton        000224FC  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 000224FD, status: hypothesis, text: "Nord          000224FD  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 00023FE9, status: hypothesis, text: "Argonian      00023FE9  24    9     15    7          5          2                    10         24    0         0"}
  - {target: 00038010, status: hypothesis, text: "Dremora       00038010  24    9     15    9          7          0                    8          24    0         0"}
  - {target: 0005308E, status: hypothesis, text: "Sheogorath    0005308E  24    9     15    9          7          0                    8          22    2         0"}
  - {target: 0x40000000, status: hypothesis, text: "- `entry_size_raw_hex` は BSA ファイルレコードの生 u32 サイズフィールド（圧縮ビット `0x40000000` を含む）、`entry_size_masked` は `& 0x3FFFFFFF` の格納バイト数、`entry_compressed` はアーカイブ flags と `0x40000000` の XOR 規則（v916/v928 と同一）で判定した値。"}
  - {target: 0x00000907, status: hypothesis, text: "CTRL_POS 1: RACE Imperial 0x00000907 head MODL"}
  - {target: 0x0000D39E, status: hypothesis, text: "off=372949095 size_field=0x0000D39E stored=54174 compressed=True usize/body=106495"}
  - {target: 0x00000907, status: hypothesis, text: "CTRL_POS 2: RACE Imperial 0x00000907 head ICON"}
  - {target: 0x0000129C, status: hypothesis, text: "off=508844523 size_field=0x0000129C stored=4764 compressed=True usize/body=22000"}
  - {target: 0x000223C7, status: hypothesis, text: "CTRL_POS 3: RACE Khajiit 0x000223C7 male_body ICON"}
  - {target: 0x00009275, status: hypothesis, text: "off=809898989 size_field=0x00009275 stored=37493 compressed=True usize/body=43832"}
  - {target: 0x00023FE9, status: hypothesis, text: "CTRL_POS 4: RACE Argonian 0x00023FE9 body MODL"}
  - {target: 0x00002C24, status: hypothesis, text: "off=338562882 size_field=0x00002C24 stored=11300 compressed=True usize/body=17823"}
  - {target: 0x00002B0A, status: hypothesis, text: "off=408180762 size_field=0x00002B0A stored=11018 compressed=True usize/body=34404"}
  - {target: 0x0005308E, status: hypothesis, text: "CTRL_BASE_ABSENT 1: RACE Sheogorath 0x0005308E head MODL"}
  - {target: 18650654, status: hypothesis, text: "off=18650654 size_field=0x40004776 stored=18294 compressed=True usize/body=23740"}
  - {target: 0x00013640, status: hypothesis, text: "CTRL_BASE_ABSENT 2: NPC_ SESheogorath 0x00013640 MODL"}
  - {target: 0x40002565, status: hypothesis, text: "off=122107009 size_field=0x40002565 stored=9573 compressed=True usize/body=28956"}
  - {target: 0x0001208E, status: hypothesis, text: "CTRL_BASE_ABSENT 3: RACE DarkSeducer 0x0001208E head ICON"}
  - {target: 20407608, status: hypothesis, text: "off=20407608 size_field=0x40009690 stored=38544 compressed=True usize/body=174904"}
  - {target: 0x0001208F, status: hypothesis, text: "CTRL_BASE_ABSENT 4: RACE GoldenSaint 0x0001208F male_body ICON"}
  - {target: 0x4002B407, status: hypothesis, text: "off=113008605 size_field=0x4002B407 stored=177159 compressed=True usize/body=349664"}
  - {target: 0x0005308E, status: hypothesis, text: "CTRL_BASE_ABSENT 5: RACE Sheogorath 0x0005308E head ICON"}
  - {target: 0x40056DC4, status: hypothesis, text: "off=214089585 size_field=0x40056DC4 stored=355780 compressed=True usize/body=1398256"}
値表: claims.tsv#47502-47560, targets.tsv

# v930 — RACE 15 / NPC_ 2482 の MODL・ICON 参照と BSA 解決（Lane X）

計測日: 2026-12-16。Lane X（`app/`・`rust/` 編集なし、端末/adb 不使用、commit なし、`docs/` 書き込みなし、正典 read-only）。
入力: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B）、`/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data` 配下の全 17 BSA と loose ファイル。
probe: `/tmp/opencode/v930_probe.py`、解析: `/tmp/opencode/v930_analysis.py`、CSV 生成・照合・抽出: `/tmp/opencode/v930_make_outputs.py`、出力ログ: `/tmp/opencode/v930_probe_out.txt` / `/tmp/opencode/v930_analysis.txt` / `/tmp/opencode/v930_make_out.txt`、抽出物: `/tmp/opencode/v930_controls/`。
出力: `tmp/re/v930_asset_refs.csv`（2846 データ行＋ヘッダ、2847 行）と本ファイル。

## 質問

1. RACE 15 件と NPC_ 2482 件が参照する MODL / ICON の全参照パスを抽出し、各 BSA の block name 一覧と突き合わせる（大小文字無視、`Data\` 等の正規化扱いを明記）。
2. 不在パスを参照元（RACE / NPC_）と種別（体部 / 頭部 / 装備 / その他）に分類し、判定根拠を書く。
3. 種別ごとの不在率（分母・分子・%）を出す。
4. Khajiit `0x000223C7` / Argonian `0x00023FE9` の 19 部品と全 15 RACE の合計について MODL / ICON を個別一覧化する。
5. ベース BSA のみで未解決だが DLC BSA にあるパス、どこにも無いパスを分けて CSV に出力する。

## 事実

### 1. ESM 走査と参照抽出 [確定(命令)]（ESM 実読・実行で観測）

- `Oblivion.esm` md5 `1d276c84cbefb66cb420150801f49f3d` を確認。レコード総数 1,167,017、`RACE` 15 件・`NPC_` 2482 件（既存 v925 / v924 と一致）。 [確定(命令)]
- RACE 15 件は無圧縮（flags `0x0`）、NPC_ 2482 件は全件圧縮（flags bit `0x40000`、先頭 u32 非圧縮長＋zlib）。展開長不一致・サブレコード切り出し異常は 0 件。 [確定(命令)]

```text
抽出対象          レコード数  MODL  ICON  合計    備考
RACE              15          137   227   364     head 133 MODL / 103 ICON、body 4 MODL / 124 ICON
NPC_              2482        2482     0  2482     ICON サブレコードは 0 件（MODL のみ）
合計              2497        2619   227  2846
```

- RACE のサブレコード構造は全 15 件で `NAM0`（head 開始）→ head 9 スロット（`INDX` + `MODL`/`MODB`/`ICON`）→ `NAM1` → `MNAM`（male body 開始）→ body → `FNAM`（female body 開始）→ body。body の `MODL` は `MNAM`/`FNAM` 直後に各 1 個（スロット INDX より前）で、body の `ICON` は `INDX` ごとに付く。 [確定(命令)]
- 全 15 RACE の `INDX` は 15×19 = 285 個（head 9 + male 5 + female 5。v925 と一致）。 [確定(命令)]
- NPC_ の `MODL` 2482 個は 5 表記（正規化後 3 種の骨格パス）:
  `Characters\_Male\skeleton.nif` 1440、`Characters\_Male\skeleton.NIF` 799、`Characters\_Male\Skeleton.nif` 32（正規化後 `skeleton.nif` 計 2271）、`Characters\_Male\SkeletonBeast.NIF` 210、`Characters\_Male\skeletonSESheogorath.nif` 1。v924 のサイズ分布 30B:2271 / 35B:210 / 42B:1 と一致。 [確定(命令)]

### 2. 種別の定義と判定根拠 [確定(命令)]（分類は定義に基づく決定、パス実在は実測）

```text
種別    参照数  判定根拠
頭部    236     RACE の NAM0〜NAM1（head セクション）の INDX 配下 MODL(133)/ICON(103)
体部    128     RACE の MNAM/FNAM 以降（male_body/female_body セクション）の body MODL(4, section-level)
                + INDX 配下 body ICON(124 = male 62 + female 62)
装備    0       パス文字列のディレクトリに装備系 (weapons / armor / clothes / clothing / shields) を
                含む参照。RACE/NPC_ の MODL/ICON には該当 0 件（NPC_ の MODL は骨格のみ）
その他  2482    NPC_ の MODL 2482 件（骨格パス characters\_male\skeleton*.nif。ICON は 0 件）
合計    2846
```

- 体部の body MODL 4 件は section-level（`MNAM`/`FNAM` 直後、INDX なし）: Khajiit male/female = `Characters\Khajiit\KhajiitTail.NIF`、Argonian male/female = `Characters\Argonian\Tail.NIF`。CSV の `indx` 列はこれらを空欄にし、`gender` 列で male/female を区別している。 [確定(命令)]
- 装備の判定規則を全 2846 件の非 RACE 側（NPC_ 2482 件）に適用した結果は 0 件。RACE の MODL/ICON はセクションで頭部/体部に分かれ装備ディレクトリを含まない。 [確定(命令)]

### 3. BSA 走査・パス正規化・突き合わせ [確定(命令)]（実行で観測）

- Data 配下の BSA は 17 個。`Oblivion - Textures.bsa` というファイルは Data に存在せず、ベースのテクスチャ BSA は `Oblivion - Textures - Compressed.bsa`。ベース BSA の定義は `Oblivion - Meshes.bsa` と `Oblivion - Textures - Compressed.bsa`、それ以外の 15 個（SI / Knights / DLC 各 1 本・Sounds/Voices/Misc 含む）を DLC/その他 BSA として区別した。 [確定(命令)]
- 17 BSA すべてをヘッダ＋フォルダブロック＋ファイル名表で走査。全アーカイブ version `0x67`、エントリ総数 147,629、ヘッダの folder/file 数と一致。既存 `/tmp/opencode/v923/bsa_files.tsv` の 147,629 件とキー集合・サイズ・圧縮フラグが全一致（`keys equal True values equal True`）。 [確定(命令)]
- 参照パスの正規化と一致規則（CSV の列にも反映）:
  1. `/` を `\` に統一し、先頭 `\` を除去。
  2. 先頭の `Data\`（大小文字無視）を除去。実コーパスの ESM パス・BSA パスに `Data\` 付きは 0 件だが、正規化デモ `Data\Meshes\Characters\Imperial\HeadHuman.NIF` → `meshes\characters\imperial\headhuman.nif` で 1 ヒットを確認。
  3. パス全体を小文字化して比較（大文字小文字を無視）。BSA の生表記は全ヒットで小文字のみ（マッチした BSA raw パスに大文字を含む件数 0）。
  4. ESM の MODL / ICON はアーカイブ直下からの相対パス（`meshes\` / `textures\` を含まない）ため、まず ESM パスそのままで照合し、次にタグに応じて `MODL` → `meshes\`、`ICON` → `textures\` を前置して照合。2846/2846 件がこの前置で一致（`+meshes\` 2619 件、`+textures\` 227 件、前置不要 0 件、逆ルートでのみ一致 0 件）。
  5. 照合単位は BSA の folder（block name）+ file name の完全パス。block 一覧と完全一致した参照の対応 BSA は下表のとおり。生表記は ESM 側 `esm_path_raw`、BSA 側 `matched_raw_path` に保存。
  6. `MODL`/`ICON` の生文字列は NUL 終端を除いた ASCII。CSV の `body_off_hex` は展開後レコード body 先頭からの相対オフセット（RACE は無圧縮なので実ファイル位置 = `rec_off + 0x14 + body_off`、NPC_ は圧縮レコードのため展開後 body 内オフセット）。

```text
BSA 名                                   ver    flags   blocks  files   抽出対象ヒット参照数
DLCBattlehornCastle.bsa                 0x67   0x703   15      388     0
DLCFrostcrag.bsa                         0x67   0x707   4       49      0
DLCHorseArmor.bsa                        0x67   0x703   4       46      0
DLCOrrery.bsa                            0x67   0x707   4       90      0
DLCShiveringIsles - Meshes.bsa           0x67   0x703   138     3017    2483
DLCShiveringIsles - Sounds.bsa           0x67   0x703   116     499     0
DLCShiveringIsles - Textures.bsa         0x67   0x703   178     1869    23
DLCShiveringIsles - Voices.bsa           0x67   0x703   15      19089   0
DLCThievesDen.bsa                        0x67   0x703   7       65      0
DLCVileLair.bsa                          0x67   0x707   8       57      0
Knights.bsa                              0x67   0x703   66      4810    0
Oblivion - Meshes.bsa                    0x67   0x787   524     20182   2617
Oblivion - Misc.bsa                      0x67   0x703   10      115     0
Oblivion - Sounds.bsa                    0x67   0x713   376     1533    0
Oblivion - Textures - Compressed.bsa     0x67   0x707   1090    18040   204
Oblivion - Voices1.bsa                   0x67   0x703   6       33198   0
Oblivion - Voices2.bsa                   0x67   0x703   6       44582   0
```

- 参照ヒットがあった BSA の block name（一致ブロック）:

```text
Oblivion - Meshes.bsa (2617 refs, 8 blocks):
  meshes\characters\_male | meshes\characters\argonian | meshes\characters\darkelf |
  meshes\characters\highelf | meshes\characters\imperial | meshes\characters\khajiit |
  meshes\characters\orc | meshes\characters\woodelf

Oblivion - Textures - Compressed.bsa (204 refs, 18 blocks):
  textures\characters\argonian | textures\characters\argonian\female | textures\characters\argonian\male |
  textures\characters\darkelf | textures\characters\darkelf\female | textures\characters\darkelf\male |
  textures\characters\dremora | textures\characters\dremora\female | textures\characters\dremora\male |
  textures\characters\imperial | textures\characters\imperial\female | textures\characters\imperial\male |
  textures\characters\khajiit | textures\characters\khajiit\female | textures\characters\khajiit\male |
  textures\characters\orc | textures\characters\orc\female | textures\characters\orc\male

DLCShiveringIsles - Meshes.bsa (2483 refs, 2 blocks):
  meshes\characters\_male | meshes\characters\sheogorath

DLCShiveringIsles - Textures.bsa (23 refs, 7 blocks):
  textures\characters\darkseducer | textures\characters\darkseducer\female |
  textures\characters\darkseducer\male | textures\characters\goldensaint |
  textures\characters\goldensaint\female | textures\characters\goldensaint\male |
  textures\characters\sheogorath
```

- 1 参照あたりのヒット BSA 数は 1 または 2。2 ヒットは 2481 参照（NPC_ の `skeleton.nif` 2271 と `SkeletonBeast.NIF` 210）で、いずれもベース `Oblivion - Meshes.bsa` と DLC `DLCShiveringIsles - Meshes.bsa` に同名エントリが存在する（同一 BSA 内の重複ヒットは 0）。残り 365 参照は単一アーカイブ（RACE 364 + NPC_ の SI 専用骨格 1）。 [確定(命令)]
- 参照先が全 17 BSA のいずれかで解決した数は 2821 件がベース BSA 解決（`base`）、25 件がベース BSA のみでは未解決だが DLC BSA で解決（`dlc_only`）、どこにも無い `missing` は 0 件。ユニーク正規化パスは 132 件（`base` 109 / `dlc_only` 23 / `missing` 0）、うち `base`+`dlc` 両方ヒットは 2 件（上記骨格 2 種）。 [確定(命令)]
- loose ファイル（Data 配下 BSA 以外 93 件、DDS は `Textures/Effects/TerrainNoise.dds` のみ）に一致する参照は 0 件（`loose_hit=false` 全件）。 [確定(命令)]

```text
解決区分       参照数  ユニークパス  BSA 内訳
base           2821    109           うち 2 パス（2481 参照）は DLCShiveringIsles - Meshes.bsa にも同名
dlc_only       25      23            DLCShiveringIsles - Textures.bsa 23 参照（21 パス）、
                                       DLCShiveringIsles - Meshes.bsa 2 参照（2 パス）
missing        0       0             -
```

- `dlc_only` 23 ユニークパス（ベース BSA のみで未解決だが DLC BSA で解決、CSV では `resolve_class=dlc_only`）:

```text
path_norm                                          種別   参照数  DLC BSA
characters\_male\skeletonsesheogorath.nif         その他 1      DLCShiveringIsles - Meshes.bsa
characters\sheogorath\beard.nif                    頭部   1      DLCShiveringIsles - Meshes.bsa
characters\darkseducer\earsdarkseducer.dds         頭部   2      DLCShiveringIsles - Textures.bsa
characters\darkseducer\headdarkseducer.dds         頭部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\female\footfemale.dds       体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\female\handfemale.dds       体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\female\legfemale.dds        体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\female\upperbodyfemale.dds  体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\male\footmale.dds           体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\male\handmale.dds           体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\male\legmale.dds            体部   1      DLCShiveringIsles - Textures.bsa
characters\darkseducer\male\upperbodymale.dds      体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\earssaint.dds               頭部   2      DLCShiveringIsles - Textures.bsa
characters\goldensaint\headsaint.dds               頭部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\female\footfemale.dds       体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\female\handfemale.dds       体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\female\legfemale.dds        体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\female\upperbodyfemale.dds  体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\male\footmale.dds           体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\male\handmale.dds           体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\male\legmale.dds            体部   1      DLCShiveringIsles - Textures.bsa
characters\goldensaint\male\upperbodymale.dds      体部   1      DLCShiveringIsles - Textures.bsa
characters\sheogorath\beard.dds                    頭部   1      DLCShiveringIsles - Textures.bsa
```

（上記表は 23 パス・25 参照。Textures 由来は 21 パス・23 参照、Meshes 由来は 2 パス・2 参照。Sheogorath / DarkSeducer / GoldenSaint の 3 RACE と NPC_ SESheogorath 1 件が該当。）

### 4. 不在パス分類と不在率 [確定(命令)]（実測）

- 全 17 BSA + loose に対する「不在」は **0 件**。したがって参照元（RACE / NPC_）× 種別（体部 / 頭部 / 装備 / その他）の不在分類は全セル 0 件。 [確定(命令)]
- 不在の定義: 正規化（小文字化・`Data\` 除去・タグ別ルート付与）後の完全パスが、全 17 BSA の folder+file エントリおよび Data 配下 loose ファイルのいずれにも一致しないこと。 [確定(命令)]
- ベース BSA のみでの未解決（DLC BSA で解決）を参考値として別掲する。これは「不在」ではなく DLC 側で解決済み。 [確定(命令)]

```text
種別    分母   全17BSA不在 全17不在率  ベースBSA未解決(DLC解決)  ベースのみ未解決率
頭部    236    0           0.00%       8                         3.39%
体部    128    0           0.00%       16                        12.50%
装備    0      0           - (分母0)   0                         -
その他  2482   0           0.00%       1                         0.04%
合計    2846   0           0.00%       25                        0.88%
```

- ベース BSA 未解決 25 件の内訳（参照元×種別）: RACE 頭部 8（DarkSeducer 3 + GoldenSaint 3 + Sheogorath 2）、RACE 体部 16（DarkSeducer 8 + GoldenSaint 8）、NPC_ その他 1（SESheogorath `0x00013640` の MODL）、装備 0。 [確定(命令)]
- 既知 unresolved との整合: `Book/Vehk_201x325.dds` は全 17 BSA で完全一致 0・部分一致 0（v916 の「17 BSA にも loose にも無い」と一致）。`MS02ArmorMadness.dds` / `MS02ArmorAmber.dds` も 17 BSA で 0 件（既存 v916 の実参照名 `MadnessArmor.dds` / `AmberArmor.dds` は SI Textures BSA に存在し、今回の RACE/NPC_ 参照コーパスには含まれない）。 [確定(命令)]

### 5. RACE 19 部品の MODL / ICON 個別一覧 [確定(命令)]（ESM 実読）

#### Khajiit `0x000223C7`（off `0x2297C`、MODL 11 / ICON 17 / 合計 28 サブレコード参照）

body MODL（section-level・INDX なし）: male = `Characters\Khajiit\KhajiitTail.NIF` [base: Oblivion - Meshes.bsa]、female = 同左 [base: Oblivion - Meshes.bsa]。

```text
セクション  INDX  部品の参照（MODL / ICON）と解決先
head        0     MODL=Characters\Khajiit\HeadKhajiit.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Khajiit\HeadKhajiit.dds [base:Oblivion - Textures - Compressed.bsa]
head        1     MODL=Characters\Khajiit\EarsKhajiit.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Khajiit\EarKhajiit.dds [base:Oblivion - Textures - Compressed.bsa]
head        2     MODL=Characters\Khajiit\EarsKhajiit.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Khajiit\EarKhajiit.dds [base:Oblivion - Textures - Compressed.bsa]
head        3     MODL=Characters\Khajiit\KhajiitMouth.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Imperial\MouthHuman.dds [base:Oblivion - Textures - Compressed.bsa]
head        4     MODL=Characters\Khajiit\KhajiitTeethLower.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Khajiit\TeethKhajiit.dds [base:Oblivion - Textures - Compressed.bsa]
head        5     MODL=Characters\Khajiit\KhajiitTeethUpper.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Khajiit\TeethKhajiit.dds [base:Oblivion - Textures - Compressed.bsa]
head        6     MODL=Characters\Khajiit\KhajiitTongue.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Imperial\TongueHuman.dds [base:Oblivion - Textures - Compressed.bsa]
head        7     MODL=Characters\Imperial\EyeLeftHuman.nif [base:Oblivion - Meshes.bsa]  ICON=-
head        8     MODL=Characters\Imperial\EyeRightHuman.nif [base:Oblivion - Meshes.bsa] ICON=-
male_body   0     MODL=-（section-level は上記） ICON=Characters\Khajiit\Male\UpperBodyMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   1     MODL=- ICON=Characters\Khajiit\Male\LegMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   2     MODL=- ICON=Characters\Khajiit\Male\HandMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   3     MODL=- ICON=Characters\Khajiit\Male\FootMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   4     MODL=- ICON=Characters\Khajiit\Female\tail.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 0     MODL=-（section-level は上記） ICON=Characters\Khajiit\Female\UpperBodyFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 1     MODL=- ICON=Characters\Khajiit\Female\LegFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 2     MODL=- ICON=Characters\Khajiit\Female\HandFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 3     MODL=- ICON=Characters\Khajiit\Male\FootMale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 4     MODL=- ICON=Characters\Khajiit\Female\tail.dds [base:Oblivion - Textures - Compressed.bsa]
```

（上表は 19 部品 = head 9 + male_body 5 + female_body 5。ICON は head 7 個 + male 5 + female 5 = 17、MODL は head 9 + body section-level 2 = 11、合計 28 サブレコード参照。）

#### Argonian `0x00023FE9`（off `0x20409`、MODL 9 / ICON 15 / 合計 24 サブレコード参照）

body MODL（section-level・INDX なし）: male = `Characters\Argonian\Tail.NIF` [base: Oblivion - Meshes.bsa]、female = 同左 [base: Oblivion - Meshes.bsa]。

```text
セクション  INDX  部品の参照（MODL / ICON）と解決先
head        0     MODL=Characters\Argonian\HeadArgonian.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Argonian\HeadArgonian.dds [base:Oblivion - Textures - Compressed.bsa]
head        1     MODL=- ICON=-（耳スロット。MODL/ICON なし）
head        2     MODL=- ICON=-（耳スロット。MODL/ICON なし）
head        3     MODL=Characters\Argonian\MouthArgonian.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Imperial\MouthHuman.dds [base:Oblivion - Textures - Compressed.bsa]
head        4     MODL=Characters\Argonian\TeethLowerArgonian.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Argonian\TeethArgonian.dds [base:Oblivion - Textures - Compressed.bsa]
head        5     MODL=Characters\Argonian\TeethUpperArgonian.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Argonian\TeethArgonian.dds [base:Oblivion - Textures - Compressed.bsa]
head        6     MODL=Characters\Argonian\TongueArgonian.NIF [base:Oblivion - Meshes.bsa]
                  ICON=Characters\Imperial\TongueHuman.dds [base:Oblivion - Textures - Compressed.bsa]
head        7     MODL=Characters\Argonian\EyeLeftArgonian.NIF [base:Oblivion - Meshes.bsa] ICON=-
head        8     MODL=Characters\Argonian\EyeRightArgonian.NIF [base:Oblivion - Meshes.bsa] ICON=-
male_body   0     MODL=-（section-level は上記） ICON=Characters\Argonian\Male\UpperBodyMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   1     MODL=- ICON=Characters\Argonian\Male\LegMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   2     MODL=- ICON=Characters\Argonian\Male\HandMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   3     MODL=- ICON=Characters\Argonian\Male\FootMale.dds [base:Oblivion - Textures - Compressed.bsa]
male_body   4     MODL=- ICON=Characters\Argonian\Male\tail.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 0     MODL=-（section-level は上記） ICON=Characters\Argonian\Female\UpperBodyFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 1     MODL=- ICON=Characters\Argonian\Female\LegFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 2     MODL=- ICON=Characters\Argonian\Female\HandFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 3     MODL=- ICON=Characters\Argonian\Female\FootFemale.dds [base:Oblivion - Textures - Compressed.bsa]
female_body 4     MODL=- ICON=Characters\Argonian\Female\tail.dds [base:Oblivion - Textures - Compressed.bsa]
```

（上表は 19 部品。Argonian は head INDX 1/2 の耳スロットに MODL/ICON がなく、MODL は head 7 + body section-level 2 = 9、ICON は head 5 + body 10 = 15、合計 24。v925 の「head MODL 7 + tail 2 = 9、body slot4 ICON は性別別」と一致。）

#### 全 15 RACE の合計（15 件）

```text
EDID          FormID    subs  MODL  ICON  head_MODL  head_ICON  body_MODL(section)  body_ICON  base  dlc_only  missing
VampireRace   00000019  24    9     15    9          7          0                    8          24    0         0
Imperial      00000907  24    9     15    9          7          0                    8          24    0         0
Redguard      00000D43  24    9     15    9          7          0                    8          24    0         0
DarkSeducer   0001208E  24    9     15    9          7          0                    8          13    11        0
GoldenSaint   0001208F  24    9     15    9          7          0                    8          13    11        0
Orc           000191C0  24    9     15    9          7          0                    8          24    0         0
DarkElf       000191C1  24    9     15    9          7          0                    8          24    0         0
HighElf       00019204  24    9     15    9          7          0                    8          24    0         0
Khajiit       000223C7  28    11    17    9          7          2                    10         28    0         0
WoodElf       000223C8  24    9     15    9          7          0                    8          24    0         0
Breton        000224FC  24    9     15    9          7          0                    8          24    0         0
Nord          000224FD  24    9     15    9          7          0                    8          24    0         0
Argonian      00023FE9  24    9     15    7          5          2                    10         24    0         0
Dremora       00038010  24    9     15    9          7          0                    8          24    0         0
Sheogorath    0005308E  24    9     15    9          7          0                    8          22    2         0
合計                       364   137   227   133        103        4                    124        340   24        0
```

- 全 15 RACE の slot 別保有数（19 スロット × 15 = 285 INDX。全 RACE とも INDX 19 個は同じ） [確定(命令)]:

```text
セクション  INDX  MODL を持つ RACE  ICON を持つ RACE  MODL 参照数  ICON 参照数
head        0     15/15              15/15              15           15
head        1     14/15              14/15              14           14
head        2     14/15              14/15              14           14
head        3     15/15              15/15              15           15
head        4     15/15              15/15              15           15
head        5     15/15              15/15              15           15
head        6     15/15              15/15              15           15
head        7     15/15              0/15               15           0
head        8     15/15              0/15               15           0
male_body   0     0/15               15/15              0            15
male_body   1     0/15               15/15              0            15
male_body   2     0/15               15/15              0            15
male_body   3     0/15               15/15              0            15
male_body   4     0/15               2/15               0            2
female_body 0     0/15               15/15              0            15
female_body 1     0/15               15/15              0            15
female_body 2     0/15               15/15              0            15
female_body 3     0/15               15/15              0            15
female_body 4     0/15               2/15               0            2
```

- body MODL はスロットではなくセクション単位のため、上記 slot 表の MODL 列は 0。body MODL は Khajiit と Argonian の male/female 各 1（合計 4）。 [確定(命令)]

### 6. CSV 出力仕様 [確定(命令)]（生成物の実測）

- `tmp/re/v930_asset_refs.csv`: 2846 データ行（RACE 364 + NPC_ 2482）。列:
  `source, source_fid_hex, source_edid, rec_off_hex, sub_seq, body_off_hex, section, gender, indx, tag, category, esm_path_raw, esm_path_norm, match_candidate, prefix_added, resolve_class, base_bsa, dlc_bsa, matched_bsa, matched_raw_path, entry_offset, entry_size_raw_hex, entry_size_masked, entry_compressed, all_matches, loose_hit`。
- `resolve_class`: `base` = ベース BSA（Meshes / Textures - Compressed）で解決 2821 件、`dlc_only` = ベース BSA のみで未解決だが DLC BSA で解決 25 件（要件 5 の「ベース BSA のみで未解決だが DLC BSA にあるパス」）、`missing` = どこにも無い 0 件（同「どこにも無いパス」）。
- `base_bsa` / `dlc_bsa` はそれぞれヒットしたアーカイブ名（`;` 区切り、該当なしは空欄）、`matched_bsa` / `matched_raw_path` / `entry_offset` / `entry_size_*` / `entry_compressed` はプライマリヒット（base があれば base、無ければ dlc）の詳細。`all_matches` は同一パスが複数アーカイブにあった場合の全ヒット（例: `skeleton.nif` はベースと SI Meshes の 2 件を `off`/`size`/`comp` 付きで列挙）。
- `entry_size_raw_hex` は BSA ファイルレコードの生 u32 サイズフィールド（圧縮ビット `0x40000000` を含む）、`entry_size_masked` は `& 0x3FFFFFFF` の格納バイト数、`entry_compressed` はアーカイブ flags と `0x40000000` の XOR 規則（v916/v928 と同一）で判定した値。
- ユニークパス集計の別ファイル `/tmp/opencode/v930/unique_paths.tsv`（132 行）も probe 側に保存。

## 陰性対照

### 1. 実在パス 5 件（手動抽出・ハッシュ・先頭バイト確認） [確定(命令)]（実行で観測）

抽出方法: 各 BSA の対象エントリを offset / size でシークし、サイズフィールドの XOR 規則で圧縮判定、格納バイト先頭 u32 の非圧縮長と zlib 展開長の一致を検証して展開 body を `/tmp/opencode/v930_controls/pos_*.bin` に保存し sha256 と先頭バイトを計算した（`v930_make_outputs.py`）。

```text
CTRL_POS 1: RACE Imperial 0x00000907 head MODL
  esm=Characters\Imperial\HeadHuman.NIF -> key=meshes\characters\imperial\headhuman.nif
  bsa=Oblivion - Meshes.bsa raw=meshes\characters\imperial\headhuman.nif
  off=372949095 size_field=0x0000D39E stored=54174 compressed=True usize/body=106495
  sha256=7a40e9adb19ce0021aadd863d4067a07686559cc9923ffd33f31eb192b21674c
  head16=47616d656272796f2046696c6520466f ascii="Gamebryo File Format, Version 20.0.0.4"
  file=/tmp/opencode/v930_controls/pos_meshes_characters_imperial_headhuman.nif.bin

CTRL_POS 2: RACE Imperial 0x00000907 head ICON
  esm=Characters\Imperial\HeadHuman.dds -> key=textures\characters\imperial\headhuman.dds
  bsa=Oblivion - Textures - Compressed.bsa raw=textures\characters\imperial\headhuman.dds
  off=508844523 size_field=0x0000129C stored=4764 compressed=True usize/body=22000
  sha256=b79eb2a42f6426b1686ced56b09103b719550e33a829fdf29b2392fa96c75b02
  head16=444453207c0000000710020080000000 ascii="DDS " magic
  file=/tmp/opencode/v930_controls/pos_textures_characters_imperial_headhuman.dds.bin

CTRL_POS 3: RACE Khajiit 0x000223C7 male_body ICON
  esm=Characters\Khajiit\Male\FootMale.dds -> key=textures\characters\khajiit\male\footmale.dds
  bsa=Oblivion - Textures - Compressed.bsa raw=textures\characters\khajiit\male\footmale.dds
  off=809898989 size_field=0x00009275 stored=37493 compressed=True usize/body=43832
  sha256=372fc9c4a79ba68a95ab3faae449ba1c5558a8b44253a7d7d5a9ec094eb96a64
  head16=444453207c0000000710020000010000 ascii="DDS " magic
  file=/tmp/opencode/v930_controls/pos_textures_characters_khajiit_male_footmale.dds.bin

CTRL_POS 4: RACE Argonian 0x00023FE9 body MODL
  esm=Characters\Argonian\Tail.NIF -> key=meshes\characters\argonian\tail.nif
  bsa=Oblivion - Meshes.bsa raw=meshes\characters\argonian\tail.nif
  off=338562882 size_field=0x00002C24 stored=11300 compressed=True usize/body=17823
  sha256=27eb77de8c01ea49d8fd9f9054dc89a18cb25595a5e471ba25496366ec392702
  head16=47616d656272796f2046696c6520466f ascii="Gamebryo File Format, Version 20.0.0.4"
  file=/tmp/opencode/v930_controls/pos_meshes_characters_argonian_tail.nif.bin

CTRL_POS 5: NPC_ MODL 210 参照の SkeletonBeast.NIF（ベースヒットを抽出）
  esm=Characters\_Male\SkeletonBeast.NIF -> key=meshes\characters\_male\skeletonbeast.nif
  all_hit_archives=DLCShiveringIsles - Meshes.bsa,Oblivion - Meshes.bsa
  bsa=Oblivion - Meshes.bsa raw=meshes\characters\_male\skeletonbeast.nif
  off=408180762 size_field=0x00002B0A stored=11018 compressed=True usize/body=34404
  sha256=f7c889f6a0c42b493c312fbd8dc0e0e84d74a6710647190dae15f9408783d92c
  head16=47616d656272796f2046696c6520466f ascii="Gamebryo File Format, Version 20.0.0.4"
  file=/tmp/opencode/v930_controls/pos_meshes_characters__male_skeletonbeast.nif.bin
```

### 2. ベース BSA 不在の 5 参照（dlc_only の実在例・別 DLC での offset/size/抽出確認） [確定(命令)]（実行で観測）

コーパス内の真の「どこにも無い」は 0 件なので、まずベース BSA（`Oblivion - Meshes.bsa` / `Oblivion - Textures - Compressed.bsa`）に不在である 5 参照を選び、ベース 2 アーカイブの全エントリを直接走査して 0 ヒットを確認した上で、DLC 側の offset/size と抽出物（sha256・先頭バイト）を示す。抽出ファイルは `/tmp/opencode/v930_controls/base_absent_*.bin`。

```text
CTRL_BASE_ABSENT 1: RACE Sheogorath 0x0005308E head MODL
  esm=Characters\Sheogorath\beard.nif key=meshes\characters\sheogorath\beard.nif
  base_hits=0 verified=True bsa=DLCShiveringIsles - Meshes.bsa raw=meshes\characters\sheogorath\beard.nif
  off=18650654 size_field=0x40004776 stored=18294 compressed=True usize/body=23740
  sha256=9aa77e6d9c1014c5a6b628c2c1d190c76f6aaf023f6eb3505d114ed909660746
  head16=47616d656272796f2046696c6520466f ascii="Gamebryo File Format, Ve"

CTRL_BASE_ABSENT 2: NPC_ SESheogorath 0x00013640 MODL
  esm=Characters\_Male\skeletonSESheogorath.nif key=meshes\characters\_male\skeletonsesheogorath.nif
  base_hits=0 verified=True bsa=DLCShiveringIsles - Meshes.bsa raw=meshes\characters\_male\skeletonsesheogorath.nif
  off=122107009 size_field=0x40002565 stored=9573 compressed=True usize/body=28956
  sha256=92bcedeb4c231f0c5e4bd46d7793c7c59043e7a0ed64d4d2404676644c034ca5
  head16=47616d656272796f2046696c6520466f ascii="Gamebryo File Format, Ve"

CTRL_BASE_ABSENT 3: RACE DarkSeducer 0x0001208E head ICON
  esm=Characters\DarkSeducer\HeadDarkSeducer.dds key=textures\characters\darkseducer\headdarkseducer.dds
  base_hits=0 verified=True bsa=DLCShiveringIsles - Textures.bsa raw=textures\characters\darkseducer\headdarkseducer.dds
  off=20407608 size_field=0x40009690 stored=38544 compressed=True usize/body=174904
  sha256=15f44d91e7f34d48edf15fd007e7cfd2c8f4c9ded2435f2506b7f3a141665e95
  head16=444453207c0000000710020000020000 ascii="DDS " magic

CTRL_BASE_ABSENT 4: RACE GoldenSaint 0x0001208F male_body ICON
  esm=Characters\GoldenSaint\Male\UpperBodyMale.dds key=textures\characters\goldensaint\male\upperbodymale.dds
  base_hits=0 verified=True bsa=DLCShiveringIsles - Textures.bsa raw=textures\characters\goldensaint\male\upperbodymale.dds
  off=113008605 size_field=0x4002B407 stored=177159 compressed=True usize/body=349664
  sha256=d17cfeef7c4b5d7e4c608c9a90e89f022638452bdf2fc4a5c78056c34d19c485
  head16=444453207c0000000710020000020000 ascii="DDS " magic

CTRL_BASE_ABSENT 5: RACE Sheogorath 0x0005308E head ICON
  esm=Characters\Sheogorath\beard.dds key=textures\characters\sheogorath\beard.dds
  base_hits=0 verified=True bsa=DLCShiveringIsles - Textures.bsa raw=textures\characters\sheogorath\beard.dds
  off=214089585 size_field=0x40056DC4 stored=355780 compressed=True usize/body=1398256
  sha256=da6136be2fc92e91539349b812baf11bd6103f65d09c183ac1bb9752c2faf577
  head16=444453207c0000000710020000040000 ascii="DDS " magic
```

### 3. どこにも無いパス 5 件（全 17 BSA 0 ヒットの確認） [確定(命令)]（実行で観測）

コーパス外の既知 unresolved 3 件（v916 記録）と、既存参照を 1 語変異させた 2 件で、照合器が不在を正しく 0 ヒットにすることを確認した。いずれも完全一致 0、basename 部分一致 0。

```text
CTRL_NOWHERE 1: Book/Vehk_201x325.dds（v916 既知 unresolved）
  key=textures\book\vehk_201x325.dds exact_hits=0 basename_substring_hits=0 across_bsas=17
  substring "vehk" in all 17 BSAs: 0 hits（v916 と一致）
CTRL_NOWHERE 2: Book/MS02ArmorMadness.dds（v916 不在名）
  key=textures\book\ms02armormadness.dds exact_hits=0 basename_substring_hits=0 across_bsas=17
  substring "ms02armor" in all 17 BSAs: 0 hits（v916 と一致）
CTRL_NOWHERE 3: Book/MS02ArmorAmber.dds（v916 不在名）
  key=textures\book\ms02armoramber.dds exact_hits=0 basename_substring_hits=0 across_bsas=17
CTRL_NOWHERE 4: Characters\_Male\SkeletonAbsent.nif（変異対照）
  key=meshes\characters\_male\skeletonabsent.nif exact_hits=0 basename_substring_hits=0 across_bsas=17
CTRL_NOWHERE 5: Characters\Khajiit\HeadKhajiit_absent.dds（変異対照）
  key=textures\characters\khajiit\headkhajiit_absent.dds exact_hits=0 basename_substring_hits=0 across_bsas=17
```

- 参考: `madnessarmor` 部分一致は 17 BSA 中 SI の 11 件、`amberarmor` は SI の 9 件（`textures\menus*\book\*` の既知 Book DDS を含む）。v916 の Book 6 件（`menus`/`menus80`/`menus50` の各 2 件）が存在することと整合。 [確定(命令)]

## 判定

- 条件1（RACE 15 / NPC_ 2482 の MODL/ICON 全数抽出と 17 BSA 突き合わせ、正規化の明記）: PASS。RACE 364 参照＋NPC_ 2482 参照＝2846 参照を抽出し、全 17 BSA 147,629 エントリと照合。正規化は小文字化・`/`→`\`・先頭 `Data\`/`\` 除去・タグ別ルート補完（`MODL`→`meshes\`、`ICON`→`textures\`）で、2846/2846 一致、重複 BSA は 2481 参照が base+SI の 2 件のみ、同一 BSA 内重複 0。
- 条件2（不在パスの参照元×種別分類と判定根拠）: PASS。全 17 BSA 不在は 0 件（全セル 0）。種別定義は RACE head/body セクション（INDX と MNAM/FNAM）と NPC_ MODL 骨格・パス文字列（装備ディレクトリ）で明記。参考の base 未解決 25 件は RACE 頭部 8・RACE 体部 16・NPC_ その他 1。
- 条件3（種別ごとの不在率）: PASS。分母/分子/率を明記（頭部 0/236 0.00%、体部 0/128 0.00%、装備 0/0 該当なし、その他 0/2482 0.00%、合計 0/2846 0.00%）。base のみの未解決率は別掲（体部 16/128 12.50% 等、いずれも DLC で解決）。
- 条件4（Khajiit / Argonian 19 部品と全 15 RACE 集計）: PASS。Khajiit 28 参照（MODL 11/ICON 17）、Argonian 24 参照（MODL 9/ICON 15）、全 15 RACE 合計 364 参照（MODL 137/ICON 227、base 340/dlc_only 24/missing 0）、slot 保有数表、per-RACE 表を出力。v925 の MODL/ICON 件数と一致。
- 条件5（CSV で base のみ未解決 DLC 解決パスとどこにも無いパスを分離）: PASS。`resolve_class` 列で `base` 2821 / `dlc_only` 25 / `missing` 0 を分離し、`base_bsa`/`dlc_bsa`/`matched_bsa`/offset/size/圧縮フラグ/all_matches を収録。CSV は 2846 データ行。
- 陰性対照: PASS。実在 5 件は全て offset/size で抽出・zlib 非圧縮長一致・sha256 と先頭バイト（Gamebryo / DDS マジック）を確認。base 不在 5 件はベース 2 BSA 直接走査 0 ヒット・DLC 抽出確認。どこにも無い 5 件は全 17 BSA 完全一致 0・部分一致 0。`Vehk_201x325.dds` / `MS02Armor*` は既存 v916 記録と一致。

## 未確認

- base `Oblivion - Meshes.bsa` と DLC `DLCShiveringIsles - Meshes.bsa` に同名で存在する 2 骨格（`skeleton.nif` / `skeletonbeast.nif`、2481 参照）について、実行時のロード優先順位・どちらの実体が使われるかは本レーンでは未検証（参照解決上は base ヒットとして `base` に分類し、CSV `all_matches` に両方を記録）。 [推測/未確認]
- `Oblivion - Textures.bsa` という名称のアーカイブがこの Data に無い理由（Steam 版の圧縮 BSA 1 本構成か）は未確認。今回は実在する `Oblivion - Textures - Compressed.bsa` をベースの Textures BSA として扱った。 [確定(命令)（実在ファイル名）／構成理由は未確認]
- 装備種別の分母は 0 だった（RACE/NPC_ の MODL/ICON に装備系パスが 0 件。NPC_ の装備は CNTO/PKID 等の別サブレコードやレベルドリスト側で解決され得るが、本レーンの対象は MODL/ICON のみ）。装備メッシュの参照経路自体は本レーン外。 [部分確定]
- 抽出した対照 5+5 件の内容検証は sha256・先頭バイト・非圧縮長/マジックのみで、NIF/DDS の内部構造パースは未実施（v928 等の既存解析領域）。 [確定(命令)（取得と先頭確認）／内部構造は未確認]
- `entry_offset` / `entry_size_masked` は BSA ファイル内の生値。圧縮エントリの展開後サイズは対照抽出時の `usize` で確認したが、全 2846 参照の展開・内容検証は行っていない（ヘッダ＋ディレクトリ照合のみ）。 [部分確定]

## 次

- パス解決を実装する場合は、ESM の MODL/ICON がアーカイブ直下相対（ルート補完が必要）であり、RACE の SI 系（DarkSeducer / GoldenSaint / Sheogorath）と NPC_ の SI 専用骨格 1 件が DLC `DLCShiveringIsles - Meshes.bsa` / `DLCShiveringIsles - Textures.bsa` を必要とすることを前提にする（base のみでは RACE 参照の 24/364・体部の 16/128 が未解決）。 [確定(命令)（実測に基づく）]
- base と SI Meshes の重複骨格 2 種の実行時優先順位を必要なら別チケットで確認する。
- RACE の head/body 個別部品の描画消費（現行 `decodeRace` が保持しているか）は本レーンの参照解決とは別チケットで扱う。

## 停止条件判定

- **体部の不在率 > 10% の停止条件: 不発火（停止せず完了）。**
  - 体部の定義: RACE の body セクション（`MNAM`/`FNAM` 以降の male_body / female_body）が参照する `MODL`（section-level、Khajiit/Argonian の male/female 各 1 = 4 件）と `ICON`（各 RACE の male/female の INDX 配下 = 124 件）、合計 **分母 128 参照**。
  - 不在の定義: 正規化後に全 17 BSA（ベース＋DLC）および loose のいずれにも完全一致しない。体部の不在は **0/128 = 0.00%**（≤10%）。
  - 参考: ベース BSA のみで未解決の体部は 16/128 = 12.50% だが、16 件すべて `DLCShiveringIsles - Textures.bsa` の実エントリ（offset/size あり、一部抽出確認済み）で解決し、全 17 BSA の不在は 0 件。したがってパス解決設計の見直しを要する不在超過には該当しない。
