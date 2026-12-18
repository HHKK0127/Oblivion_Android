id: v916
title: v916 — DLC の IMG 3 件（IMG_UNRESOLVED の恒久解消）（Lane F）
claim: Data 配下の全プラグイン 11 件（.esp 10 ＋ Oblivion.esm 1）を走査した。MS02Armor / ArmorMadness / ArmorAmber は全 11 ファイルで 0 件、MS02ArmorMadness.dds / MS02ArmorAmber.dds という文字列は存在しない。
status: confirmed
kind: 確定
targets: 0x00088935, 0x40000000, 0x703, 0x0001F3C6, 0x0001F4C2, 0x707, 0x004DB932, 0x004DBDA5, 0x00514A2A, 0x01000ED2, 0x01000ED6, 0x01000EDD
evidence: 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 0x0001F4C2, status: hypothesis, text: "- 対象 3 件の実参照は `Oblivion.esm` の BOOK レコード 3 件（DLC `.esp` による同 FormID 上書きは無し。DLC `.esp` 内に FormID `0x0001F4C2`/`0x0001F3C6`/`0x00088935` の LE バイト列は 0 件）: [部分確定]"}
  - {target: 0x0001F4C2, status: hypothesis, text: "SE30MadnessList   0x0001F4C2   0x004DB932   0x4DB9CF   0x4DB9F6   Book/MadnessArmor.dds          512    720    <IMG src=\"Book/MadnessArmor.dds\" width=512 height=720>"}
  - {target: 0x0001F3C6, status: hypothesis, text: "SE30AmberList     0x0001F3C6   0x004DBDA5   0x4DBE3A   0x4DBE61   Book/AmberArmor.dds            512    720    <IMG src=\"Book/AmberArmor.dds\" width=512 height=720>"}
  - {target: 0x00088935, status: hypothesis, text: "testqabook        0x00088935   0x00514A2A   0x514AEC   0x514E08   Book/Vehk_201x325.dds           201    325    <IMG src=\"Book/Vehk_201x325.dds\" width=201 height=325\">"}
  - {target: 0x67, status: hypothesis, text: "- 全 17 BSA をヘッダ＋ディレクトリ走査した（`/tmp/opencode/v916_fastbsa.py`、dir 読込 8 MB 以内、entries 数はヘッダの file_count と一致）。全 BSA の version は `0x67`（103）で vanilla Textures BSA と同一。 [部分確定]"}
  - {target: 0x703, status: hypothesis, text: "- `MadnessArmor` / `AmberArmor` の Book エントリは `DLCShiveringIsles - Textures.bsa`（version 103、archive flags `0x703`、folders 178 / files 1869）だけにある。block は 3 つ（各 count=2、テクスチャ実体は同名 2 ファイル）: [部分確定]"}
  - {target: 0x400156E4, status: hypothesis, text: "textures\\menus\\book\\0                     madnessarmor.dds    0x400156E4          207383177   524416"}
  - {target: 0x40022201, status: hypothesis, text: "textures\\menus\\book\\0                     amberarmor.dds      0x40022201          207470957   524416"}
  - {target: 0x40017D85, status: hypothesis, text: "textures\\menus80\\book\\0                   madnessarmor.dds    0x40017D85          10467442    524416"}
  - {target: 0x40017E1C, status: hypothesis, text: "textures\\menus80\\book\\0                   amberarmor.dds      0x40017E1C          10565111    524416"}
  - {target: 0x40008117, status: hypothesis, text: "textures\\menus50\\book\\0                   madnessarmor.dds    0x40008117          77086124    65664"}
  - {target: 0x400081FC, status: hypothesis, text: "textures\\menus50\\book\\0                   amberarmor.dds      0x400081FC          77119171    65664"}
  - {target: 0x703, status: hypothesis, text: "- SI Textures の圧縮判定: archive flags `0x703` は `files_compressed`（0x4）がクリアなので、file record の `0x40000000` ビットは「圧縮」を意味する（vanilla Textures の `0x707` では反転）。6 件とも `0x40000000` が立っており、`size & 0x3FFFFFFF` 長の先頭 u32 が非圧縮サイズ、続きを zlib 展開すると先頭 u32 と一致した（6/6）。 [部分確定]"}
  - {target: 0x707, status: hypothesis, text: "- `Oblivion - Textures - Compressed.bsa`（version 103、flags `0x707`、files 18040、Book エントリ 174）に `ms02armor` / `madnessarmor.dds` / `amberarmor.dds` / `vehk` を含むエントリは 0 件（Book 174 件は v905 の 174 件と一致）。 [部分確定]"}
  - {target: 0x01000ED2, status: hypothesis, text: "2. **ESM 走査の陰性対照** [部分確定]（データ実読）: DLC `.esp` 走査は Knights.esp で Book 参照 3 件（`Book/fancy_font/f_59x61.dds` 59x61、`Book/NDPainting.dds` 485x375、`Book/NDWayshrine.dds` 735x600、BOOK FormID `0x01000ED2`/`0x01000ED6`/`0x01000EDD`）を検出しており、DLC ESM 内の Book 参照を拾えることを確認した。この 3 件も依頼の対象 3 件とは別物。 [部分確定]"}
  - {target: 0x67, status: hypothesis, text: "- **停止条件1（DLC BSA の版が vanilla と違い既存の抽出器で読めない）: 発火せず。** 全 17 BSA の version は `0x67`（103）で vanilla と同一。SI Textures（flags `0x703`）の 6 Book エントリは XOR 圧縮判定（archive 既定圧縮フラグと `0x40000000` の反転）で 6/6 展開でき、非圧縮サイズと一致した。`bethesda_structs 0.1.4` の `iter_files` の既知反転バグには依存せず自前展開で確認。 [部分確定]"}
  - {target: 0x00088935, status: hypothesis, text: "- `Vehk_201x325.dds`（`testqabook` FormID `0x00088935`、属性 201x325）は 17 BSA にも loose にも無いため、この資料だけでは `IMG_UNRESOLVED` の完全解消は不可能。人間が「未同梱素材として IMG_UNRESOLVED を維持する」か、別入手先を用意するかを決める必要がある。 [部分確定（不在）／判断待ち]"}
値表: claims.tsv#46751-46767, targets.tsv

# v916 — DLC の IMG 3 件（IMG_UNRESOLVED の恒久解消）（Lane F）

計測日: 2026-12-15。Lane F（`app/` 編集なし・`renderer.cpp`/`ui_book_reader.cpp`/`text_renderer.*` 非接触・端末非使用・commit なし・正典 read-only）。抽出物は `/tmp/opencode/v916_dlc/`（docs へバイナリを置かない）。作業スクリプトは `/tmp/opencode/v916_*.py`。

**状態: 停止条件は不発火。ただし依頼のファイル名 `MS02ArmorMadness.dds` / `MS02ArmorAmber.dds` は Data 内に存在せず、実在する参照名は `Book/MadnessArmor.dds` / `Book/AmberArmor.dds`。また 3 参照は DLC ESM ではなく `Oblivion.esm` の BOOK にあり、`Vehk_201x325.dds` は 17 BSA にも loose にも無い。**

## 質問

1. `Book/MS02ArmorMadness.dds` / `Book/MS02ArmorAmber.dds` / `Book/Vehk_201x325.dds` を参照する BOOK レコードを DLC の ESM から FormID 付きで特定する。
2. 該当 DDS がどの DLC BSA にあり、block name が何かを確認し、ヘッダから形式と実寸を読む。
3. 3 件とも vanilla の Textures BSA に無いことを再確認する。
4. 3 件の ESM 側 width/height 属性を出す（レイアウトは属性で決まる）。

## 事実

### 1. ESM 走査（DLC ESM と実参照元） [部分確定]（データ実読・実行で観測）

- Data 配下の全プラグイン 11 件（`.esp` 10 ＋ `Oblivion.esm` 1）を走査した。`MS02Armor` / `ArmorMadness` / `ArmorAmber` は全 11 ファイルで 0 件、`MS02ArmorMadness.dds` / `MS02ArmorAmber.dds` という文字列は存在しない。`Vehk_201x325.dds` は `Oblivion.esm` のみ。 [部分確定]

- DLC 側 `.esp` の BOOK レコード数と DESC 内 `<IMG>` タグ数（生バイト検索と BOOK レコード走査の両方で確認）: [部分確定]

```text
プラグイン                bytes     BOOK  IMG   IMG src の先頭プレフィックス    対象 3 件の参照
DLCBattlehornCastle.esp   676894      17    0  -                            0
DLCFrostcrag.esp          191358       6    0  -                            0
DLCHorseArmor.esp          97179       2    0  -                            0
DLCMehrunesRazor.esp      728780      13    0  -                            0
DLCOrrery.esp              47424       2    0  -                            0
DLCShiveringIsles.esp        85       0    0  -                            0  （TES4 ヘッダのみ。payload 65 B、GRUP 0）
DLCSpellTomes.esp         625246     286  629  Class:286 / Icons:343        0
DLCThievesDen.esp         233735      10    0  -                            0
DLCVileLair.esp           257153      11    0  -                            0
Knights.esp              2211935      15    3  Book:3                         0
```

- 対象 3 件の実参照は `Oblivion.esm` の BOOK レコード 3 件（DLC `.esp` による同 FormID 上書きは無し。DLC `.esp` 内に FormID `0x0001F4C2`/`0x0001F3C6`/`0x00088935` の LE バイト列は 0 件）: [部分確定]

```text
EDID              FormID       record off   DESC off   IMG off    src（DESC 原文）              width  height  IMG 原文（DESC 内）
SE30MadnessList   0x0001F4C2   0x004DB932   0x4DB9CF   0x4DB9F6   Book/MadnessArmor.dds          512    720    <IMG src="Book/MadnessArmor.dds" width=512 height=720>
SE30AmberList     0x0001F3C6   0x004DBDA5   0x4DBE3A   0x4DBE61   Book/AmberArmor.dds            512    720    <IMG src="Book/AmberArmor.dds" width=512 height=720>
testqabook        0x00088935   0x00514A2A   0x514AEC   0x514E08   Book/Vehk_201x325.dds           201    325    <IMG src="Book/Vehk_201x325.dds" width=201 height=325">
```

- 3 件すべて ESM 属性 `width`/`height` が存在する（`SE30MadnessList` 512x720、`SE30AmberList` 512x720、`testqabook` 201x325）。属性欠落は 0 件。 [部分確定]

- 依頼の `MS02ArmorMadness.dds` / `MS02ArmorAmber.dds` という表記は Data 内に存在しない。実在の参照名は `MadnessArmor.dds` / `AmberArmor.dds`（大小文字差ではなく語順が `MS02Armor` ではなく `Armor` 側）。名前の食い違いの由来は未確認。 [部分確定]

### 2. BSA 走査と該当エントリ（DLCShiveringIsles - Textures.bsa） [部分確定]（データ実読・実行で観測）

- 全 17 BSA をヘッダ＋ディレクトリ走査した（`/tmp/opencode/v916_fastbsa.py`、dir 読込 8 MB 以内、entries 数はヘッダの file_count と一致）。全 BSA の version は `0x67`（103）で vanilla Textures BSA と同一。 [部分確定]
- `MadnessArmor` / `AmberArmor` の Book エントリは `DLCShiveringIsles - Textures.bsa`（version 103、archive flags `0x703`、folders 178 / files 1869）だけにある。block は 3 つ（各 count=2、テクスチャ実体は同名 2 ファイル）: [部分確定]

```text
block name（raw は末尾 NUL 込み）        file name           entry size field   offset      usize(decompressed)
textures\menus\book\0                     madnessarmor.dds    0x400156E4          207383177   524416
textures\menus\book\0                     amberarmor.dds      0x40022201          207470957   524416
textures\menus80\book\0                   madnessarmor.dds    0x40017D85          10467442    524416
textures\menus80\book\0                   amberarmor.dds      0x40017E1C          10565111    524416
textures\menus50\book\0                   madnessarmor.dds    0x40008117          77086124    65664
textures\menus50\book\0                   amberarmor.dds      0x400081FC          77119171    65664
```

- SI Textures の圧縮判定: archive flags `0x703` は `files_compressed`（0x4）がクリアなので、file record の `0x40000000` ビットは「圧縮」を意味する（vanilla Textures の `0x707` では反転）。6 件とも `0x40000000` が立っており、`size & 0x3FFFFFFF` 長の先頭 u32 が非圧縮サイズ、続きを zlib 展開すると先頭 u32 と一致した（6/6）。 [部分確定]
- `vehk` を含むエントリは全 17 BSA で 0 件。`ms02armor` を含むエントリも全 17 BSA で 0 件。`madnessarmor`/`amberarmor` を含む全ヒットは SI Textures の 12 件（Book 6 ＋ `textures\menus*\icons\clutter\moldmadnessarmor.dds`/`moldamberarmor.dds` 6）。 [部分確定]

### 3. DDS ヘッダ（形式・実寸・payload 検証） [部分確定]（データ実読・実行で観測）

- 6 件を抽出し DDS ヘッダを読んだ（抽出先 `/tmp/opencode/v916_dlc/`）。全 6 件で `file bytes = 128 + payload`、payload はベースレベルの期待長（DXT3/5 は `w*h`、DXT1 は `w*h/2`）に一致。mipMapCount は 6 件とも 0（mip なし）。 [部分確定]

```text
bucket   block name           file               stored raw  file bytes  DDS w x h   形式   fourCC  bits  masks(R/G/B/A)       payload  expected  mips  ESM attr
menus    textures\menus\book  madnessarmor.dds   87780       524416      512 x 1024  DXT3   DXT3    0     0/0/0/0              524288   524288    0     512 x 720
menus    textures\menus\book  amberarmor.dds     139777      524416      512 x 1024  DXT5   DXT5    0     0/0/0/0              524288   524288    0     512 x 720
menus80  textures\menus80\book madnessarmor.dds  97669       524416      512 x 1024  DXT5   DXT5    0     0/0/0/0              524288   524288    0     512 x 720
menus80  textures\menus80\book amberarmor.dds    97820       524416      512 x 1024  DXT5   DXT5    0     0/0/0/0              524288   524288    0     512 x 720
menus50  textures\menus50\book madnessarmor.dds  33047       65664       256 x 512   DXT1   DXT1    0     0/0/0/0              65536    65536     0     512 x 720
menus50  textures\menus50\book amberarmor.dds    33276       65664       256 x 512   DXT1   DXT1    0     0/0/0/0              65536    65536     0     512 x 720
```

- 既定バケット想定の `textures\menus\book` は MadnessArmor = **DXT3 512x1024**、AmberArmor = **DXT5 512x1024**。`menus80` は両方 DXT5 512x1024（画布は menus と同寸）、`menus50` は両方 **DXT1 256x512**（半分解像度）。 [部分確定]
- 参考: 既存の `/tmp/opencode/v905_census/batch_dump`（app の `dds_decode.h` を使う既存バイナリ）で 6 件をデコードすると menus / menus80 の 4 件は OK（512x1024）、menus50 の DXT1 2 件は `decode-rejected` だった。 [部分確定]

### 4. vanilla Textures BSA に 3 件が無いことの再確認 [部分確定]（データ実読・実行で観測）

- `Oblivion - Textures - Compressed.bsa`（version 103、flags `0x707`、files 18040、Book エントリ 174）に `ms02armor` / `madnessarmor.dds` / `amberarmor.dds` / `vehk` を含むエントリは 0 件（Book 174 件は v905 の 174 件と一致）。 [部分確定]
- 全 17 BSA でも `vehk` 0 件、`ms02armor` 0 件。`Data` 配下の loose DDS は `Textures/Effects/TerrainNoise.dds` 1 件のみで、対象 3 件の loose ファイルは無い（`find Data -type f -iname '*.dds' -o -iname '*MS02*'`）。 [部分確定]
- したがって 3 件とも vanilla Textures BSA に無い。うち `MadnessArmor.dds` / `AmberArmor.dds` は SI Textures BSA で解決でき、`Vehk_201x325.dds` はどの BSA にも無い（`testqabook` 専用の未同梱素材）。 [部分確定]

## 陰性対照

1. **同一 BSA 内の別 Book DDS の抽出（手順が通る証明）** [部分確定]（実行で観測）: SI Textures BSA の Book ブロックは `textures\menus\book` / `menus80\book` / `menus50\book` の 3 つで、各ブロックのファイルは `madnessarmor.dds` と `amberarmor.dds` の 2 つだけ（計 6 件、別名の無関係 Book DDS は同一 BSA に存在しない）。このため MadnessArmor の対照として **`textures\menus\book\amberarmor.dds`** を同じ抽出器で抽出し、DXT5 512x1024・usize 524416・payload 524288 がヘッダ期待長と一致することを確認した。menus80/menus50 の 4 件も同手順で 6/6 抽出成功。 [部分確定]
2. **ESM 走査の陰性対照** [部分確定]（データ実読）: DLC `.esp` 走査は Knights.esp で Book 参照 3 件（`Book/fancy_font/f_59x61.dds` 59x61、`Book/NDPainting.dds` 485x375、`Book/NDWayshrine.dds` 735x600、BOOK FormID `0x01000ED2`/`0x01000ED6`/`0x01000EDD`）を検出しており、DLC ESM 内の Book 参照を拾えることを確認した。この 3 件も依頼の対象 3 件とは別物。 [部分確定]
3. **属性寸法 vs DDS 実寸とパディング判定** [部分確定]（データ実読＋実行で観測）:

```text
対象                           ESM attr   DDS 実寸      寸法差             パディング判定
Book/MadnessArmor.dds (menus)  512x720    512x1024      高さ +304          あり: y>=720 の 304 行 = 155648 px が全画素 alpha==0
Book/AmberArmor.dds   (menus)  512x720    512x1024      高さ +304          あり: y>=720 の 304 行 = 155648 px が全画素 alpha==0
Book/MadnessArmor.dds (menus80)512x720    512x1024      高さ +304          あり: 同上 155648 px 全 alpha==0
Book/AmberArmor.dds   (menus80)512x720    512x1024      高さ +304          あり: 同上 155648 px 全 alpha==0
Book/MadnessArmor.dds (menus50)512x720    256x512       幅 -256, 高さ -208 DDS が小さい（半分解像度コピー。DDS 側の余白パディングではない）
Book/AmberArmor.dds   (menus50)512x720    256x512       幅 -256, 高さ -208 同上
Book/Vehk_201x325.dds         201x325     DDS 不在      -                  判定不能（ファイル不在）
```

   - 画素値は app デコーダ（既存 batch_dump）を介して計測: menus/menus80 の 4 件は `OK 512 1024`、padding 域 `y>=720` は 4 件とも `alpha0=155648 / alpha255=0 / alpha>0=0`（可視率 0.000000）。タグ矩形 512x720 内の alpha>0 bbox は menus madness `(0,0)-(379,495)`、menus amber `(1,1)-(508,662)`、menus80 両方 `(1,0)-(407,529)` で、いずれも属性矩形内に収まる。 [部分確定]
   - 逆対照として DXT1 の menus50 2 件は app デコーダに `decode-rejected` され、計測器が全件緑にならないことを確認した。 [部分確定]

## 停止条件判定

- **停止条件1（DLC BSA の版が vanilla と違い既存の抽出器で読めない）: 発火せず。** 全 17 BSA の version は `0x67`（103）で vanilla と同一。SI Textures（flags `0x703`）の 6 Book エントリは XOR 圧縮判定（archive 既定圧縮フラグと `0x40000000` の反転）で 6/6 展開でき、非圧縮サイズと一致した。`bethesda_structs 0.1.4` の `iter_files` の既知反転バグには依存せず自前展開で確認。 [部分確定]
- **停止条件2（属性欠落 → 200 フォールバック対象として列挙）: 発火せず。** 対象 3 件すべてに `width`/`height` あり（512x720、512x720、201x325）。DLC `.esp` の IMG タグ 632 件（SpellTomes 629 + Knights 3）も全て width/height あり。200 フォールバック対象は 0 件。 [部分確定]
- なお `Vehk_201x325.dds` はファイル不在のため解決不能（これは IMG 解決の残留課題であり、上記停止条件の版/属性欠落には該当しない）。 [部分確定]

## 未確認

- `Vehk_201x325.dds` の形式・実寸・パディングは BSA にも loose にも無いため未確認（17 BSA + Data loose の走査で 0 件）。 [部分確定（不在の事実）／形式等は未確認]
- 依頼名 `MS02ArmorMadness.dds` / `MS02ArmorAmber.dds` と実データ名 `MadnessArmor.dds` / `AmberArmor.dds` の食い違いの由来（別バージョン資料か筆記揺れか）は未確認。 [推測]
- `menus50` バケットが実行時に選択されるか（`Menus%s` の選択規則）は本レーン外で未読。menus50 は DXT1 で現行 app デコーダが拒否するため、選択されると描画へ影響し得る（影響有無は [推測]）。 [未確認]
- `DLCShiveringIsles.esp` が 85 B（TES4 ヘッダのみ、record 0）である理由（この環境のデータ構成によるものか）は未確認。 [部分確定（サイズ・record 0 の観測）／理由は未確認]

## 次

- 恒久解消に向けた事実整理: 実在する DLC 対象は `Book/MadnessArmor.dds`（menus: DXT3 512x1024）と `Book/AmberArmor.dds`（menus: DXT5 512x1024）で、どちらも `DLCShiveringIsles - Textures.bsa` の block `textures\menus\book` に存在する（menus80 は DXT5 512x1024、menus50 は DXT1 256x512）。ESM 属性は両方 512x720 で、下 304 行は透明パディング。 [部分確定]
- `Vehk_201x325.dds`（`testqabook` FormID `0x00088935`、属性 201x325）は 17 BSA にも loose にも無いため、この資料だけでは `IMG_UNRESOLVED` の完全解消は不可能。人間が「未同梱素材として IMG_UNRESOLVED を維持する」か、別入手先を用意するかを決める必要がある。 [部分確定（不在）／判断待ち]
