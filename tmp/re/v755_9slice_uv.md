id: v755
title: v755 — 9-slice (generic_background) の crop → 描画矩形: 1:1 px か UV 伸縮か
claim: 判定語 [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0x581882, 0x58ED26, 0x58F191, 0xFCA, 0xFCB, 0xFD2, 0xFD9, 0xFDA, 0x58F072, 0x58F166, 0x58F1D6, 0xFE7
evidence: 確定(命令), 確定(データ), 確定(XML), 部分確定, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で `md5sum` 再確認済み。"}
  - {target: 0x58e870, status: hypothesis, text: "- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。行番号は `addr_index`（`0x58e870`→577926 等）。定数・文字列は exe をセクションマップして実読。"}
  - {target: 0x58EEEC, status: hypothesis, text: "### 1. crop → matrix（`0x58EEEC`〜`0x58EF7D`）に `fdiv`/`fmul` は 1 命令も無い `[確定(命令)]`"}
  - {target: 0x58EEC3, status: hypothesis, text: "`objdump_text.txt:578425-578477`（`0x58EEC3`〜`0x58EF76`、12 float を `[[ebp+0xb4]+0x1c]` に格納）。命令は `fld` / `fst` / `fchs` / `fxch` / `mov` のみで、**`fdiv`・`fmul`・`fdivp`・`fdivr`・`fmulp` は 0 件**。"}
  - {target: 0xFCB, status: hypothesis, text: "格納される 12 float（`w`=`0xFCB` width、`h`=`0xFCA` height）:"}
  - {target: 0x00, status: hypothesis, text: "| M0 | `0x00` | 0 |"}
  - {target: 0x04, status: hypothesis, text: "| M1 | `0x04` | 0 |"}
  - {target: 0x08, status: hypothesis, text: "| M2 | `0x08` | 0 |"}
  - {target: 0x0c, status: hypothesis, text: "| M3 | `0x0c` | 0 |"}
  - {target: 0x10, status: hypothesis, text: "| M4 | `0x10` | 0 |"}
  - {target: 0x14, status: hypothesis, text: "| M5 | `0x14` | `-h` |"}
  - {target: 0x18, status: hypothesis, text: "| M6 | `0x18` | `+w` |"}
  - {target: 0x1c, status: hypothesis, text: "| M7 | `0x1c` | 0 |"}
  - {target: 0x20, status: hypothesis, text: "| M8 | `0x20` | 0 |"}
  - {target: 0x24, status: hypothesis, text: "| M9 | `0x24` | `+w` |"}
  - {target: 0x28, status: hypothesis, text: "| M10 | `0x28` | 0 |"}
  - {target: 0x2c, status: hypothesis, text: "| M11 | `0x2c` | `-h` |"}
  - {target: 0xFDA, status: hypothesis, text: "値は **0 / `+w` / `-h` の 3 種のみ**。`cropx`(`0xFDA`)・`cropy`(`0xFD9`) は入らず、`1.0` も `1/size` 系の正規化因子も入らない。"}
  - {target: 0x58F191, status: hypothesis, text: "`objdump_text.txt:578637-578658`（`0x58F191`〜`0x58F1D6`）。`crop` 副矩形を `filewidth`/`fileheight` で割る `fdivp`/`fdivr` が 4 本ある。"}
  - {target: 0x58F1A2, status: hypothesis, text: "| u0 | `0x58F1A2 fld [esp+0x2c]` / `0x58F1AC fdivp st(2),st` / `0x58F1B0 fstp [esp+0x34]` | `cropx / filewidth` |"}
  - {target: 0x58F1B4, status: hypothesis, text: "| v0 | `0x58F1B4 fld [esp+0x38]` / `0x58F1BE fdivp st(2),st` / `0x58F1C2 fstp [esp+0x38]` | `cropy / fileheight` |"}
  - {target: 0x58F1C6, status: hypothesis, text: "| du | `0x58F1C6 fld [esp+0x20]` / `0x58F1CA fdivrp st(2),st` / `0x58F1CE fstp [esp+0x20]` | `width / filewidth` |"}
  - {target: 0x58F1D2, status: hypothesis, text: "| dv | `0x58F1D2 fdivr DWORD [esp+0x24]` / `0x58F1D6 fstp [esp+0x2c]` | `height / fileheight` |"}
  - {target: 0xb4, status: hypothesis, text: "4 texcoord が `[[ebp+0xb4]+0x28]` に格納される（`0x58F1F0`〜`0x58F25A`）:"}
  - {target: 0x2c, status: hypothesis, text: "`[esp+0x2c]`=`0xFDA`=cropx、`[esp+0x38]`=`0xFD9`=cropy、`[esp+0x20]`=`0xFCB`=width、`[esp+0x24]`=`0xFCA`=height（`0x58EE79`〜`0x58EEB7` で各 trait を取得）。"}
  - {target: 0x58F072, status: hypothesis, text: "### 3. `filewidth`/`fileheight` の実行時計算（`0x58F072`〜`0x58F166`、および `0x58ED26`〜`0x58EE16`）`[確定(命令)]`"}
  - {target: 0x58F08E, status: hypothesis, text: "- `0x58F08E fld [esp+0x18]`（zoom, 既定 100）/ `0x58F092 fdiv QWORD [0xa309f0]`（=100.0）/ `0x58F09C call [edx+0x4c]`（texture width, int）/ `0x58F0B0 fmul` / `0x58F0BB fdiv DWORD [esp+0x34]`（`[esi+0x40]`）/ `0x58F0BF fstp [esp+0x18]`"}
  - {target: 0x40, status: hypothesis, text: "→ **`filewidth = texW × (zoom/100) ÷ [esi+0x40]`**"}
  - {target: 0x58F0CC, status: hypothesis, text: "- `0x58F0CC`〜`0x58F166` で `fileheight = texH × (zoom/100) ÷ [esi+0x40]`（`[edx+0x50]`=texture height）"}
  - {target: 0x58ED26, status: hypothesis, text: "- 同じ式が `0x58ED26`〜`0x58EE16` でも field `0xFE7`/`0xFE8` に計算される（`0x58ED64 push 0xfe7` / `0x58EE0A push 0xfe8`）。"}
  - {target: 0xFD2, status: hypothesis, text: "- `zoom` = trait `0xFD2`（既定 0 → `0x58ECEE fld [0xa2fe7c]=100.0` で 100 に置換）。"}
  - {target: 0x40, status: hypothesis, text: "- `[esi+0x40]` は TileImage ctor `0x581810` の `0x581880 fld1` / `0x581882 fstp DWORD PTR [esi+0x40]` で **`1.0f`**。"}
  - {target: 0x4c, status: hypothesis, text: "- → 既定で **`filewidth = texW`、`fileheight = texH`**（`texW/H` は texture vtable slot `[edx+0x4c]`/`[edx+0x50]` の int）。"}
  - {target: 0xa309f0, status: hypothesis, text: "実読した定数（exe）: `0xa309f0`=100.0(double)、`0xa2fe7c`=100.0(float)、`0xa30e60`/`0xa2fc78`=4294967296.0（符号付き int→float 補正）、`0xa379b4`=2.0、`0xa2f948`=1.0、`0xa30634`=-1.0。"}
  - {target: 0xFCB, status: hypothesis, text: "`0xFCB`=**width** / `0xFCA`=**height** / `0xFDA`=**cropx** / `0xFD9`=**cropy** / `0xFE7`=**filewidth** / `0xFE8`=**fileheight** / `0xFD2`=**zoom** / `0xFCF`=**tile** / `0xFE6`=**filename** / `0xFC8`=**clips**。"}
  - {target: 0xFD2, status: hypothesis, text: "3. center: prefab は `<zoom>-1</zoom>` `<depth>2</depth>`。`zoom`(0xFD2)=-1 → `filewidth = texW×(-1/100) < 0`（UV 符号反転）。center は cropx/cropy 未設定（UV は 0 起点）。"}
  - {target: 0x40, status: hypothesis, text: "- **`0..1` が成立しない条件**: `filewidth=texW`（既定、`[esi+0x40]=1.0f`・`zoom=100`）なので、`width/filewidth = width/texW < 1`（top edge 例 800/1024=0.781）。`0..1` になるのは `width=texW` のときだけ。"}
  - {target: 0x40, status: hypothesis, text: "- **UV 分母のスケール**: `[esi+0x40]` を `1.0` 以外へ上書きする経路（scale 系 trait）の有無。既定は ctor `0x581882` の `1.0f`。`filewidth=texW×(zoom/100)÷[esi+0x40]` の分母項であり、`zoom`(`0xFD2`) と組で UV の分母をスケールする（`1.0` 以外の供給経路は未確認）。"}
  - {target: 0x58F191, status: hypothesis, text: "- `0x58F191` 前後の `[esp+NN]` スロット対応。関数内 `push`/`pop` の net offset が読み切りでなく、`fdivp`/`fdivr` の除数が `filewidth`/`fileheight` であることは `0x58F0BF`/`0x58F166` の格納と式の一致で確認したが、`width`/`height` の完全なスロット対応は objdump 手読み（zword の IR は `partial`）。"}
  - {target: 0x72A0F0, status: hypothesis, text: "- 最終 raster: `0x72A0F0`（node 構築、`0x58F25D` から呼ぶ）が UV と行列をどう合成するか未読。"}
  - {target: 0x58EEEC, status: hypothesis, text: "- 手順: `0x58EEEC`〜`0x58EF7D`（crop→matrix）を全読 → `fdiv/fmul` 不在を確認。`0x58F191`〜`0x58F1D6`（UV）で `cropx/filewidth` を確認。`0x58F072`/`0x58ED26`（filewidth/fileheight 計算）と `[esi+0x40]=1.0f`（ctor `0x581882`）を確認。PNG 実寸と alpha を実測。"}
  - {target: 0x58EE79, status: hypothesis, text: "- 主要アドレス: `0x58EE79` `width`(0xFCB) / `0x58EE8B` `height`(0xFCA) / `0x58EE9B` `cropx`(0xFDA) / `0x58EEAB` `cropy`(0xFD9) / `0x58ED26`・`0x58F072` filewidth/fileheight / `0x58F191` UV 正規化 / `0x58F1DA` texcoord quad / `0x581882` `[esi+0x40]=1.0f` / `0x58AAB6`・`0x58AAD8` trait 登録（`fileheight`/`filewidth`）。"}
値表: claims.tsv#41721-41762, targets.tsv

# v755 — 9-slice (generic_background) の crop → 描画矩形: 1:1 px か UV 伸縮か

- 対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。先頭で `md5sum` 再確認済み。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。行番号は `addr_index`（`0x58e870`→577926 等）。定数・文字列は exe をセクションマップして実読。
- 関連: `tmp/re/v723_9slice_consumer.md`、`tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`、`tmp/extracted_menus/textures_menus_genericbackground__*.png`。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### 1. crop → matrix（`0x58EEEC`〜`0x58EF7D`）に `fdiv`/`fmul` は 1 命令も無い `[確定(命令)]`

`objdump_text.txt:578425-578477`（`0x58EEC3`〜`0x58EF76`、12 float を `[[ebp+0xb4]+0x1c]` に格納）。命令は `fld` / `fst` / `fchs` / `fxch` / `mov` のみで、**`fdiv`・`fmul`・`fdivp`・`fdivr`・`fmulp` は 0 件**。

格納される 12 float（`w`=`0xFCB` width、`h`=`0xFCA` height）:

| slot | `[eax+..]` | 値 |
|---|---|---|
| M0 | `0x00` | 0 |
| M1 | `0x04` | 0 |
| M2 | `0x08` | 0 |
| M3 | `0x0c` | 0 |
| M4 | `0x10` | 0 |
| M5 | `0x14` | `-h` |
| M6 | `0x18` | `+w` |
| M7 | `0x1c` | 0 |
| M8 | `0x20` | 0 |
| M9 | `0x24` | `+w` |
| M10 | `0x28` | 0 |
| M11 | `0x2c` | `-h` |

値は **0 / `+w` / `-h` の 3 種のみ**。`cropx`(`0xFDA`)・`cropy`(`0xFD9`) は入らず、`1.0` も `1/size` 系の正規化因子も入らない。
→ crop→dest の行列は **ソース画素スケールの pixel 空間**。size 正規化（伸縮）はこの段に存在しない。

### 2. UV 正規化は存在する（`cropx/filewidth` 形）`[確定(命令)]`

`objdump_text.txt:578637-578658`（`0x58F191`〜`0x58F1D6`）。`crop` 副矩形を `filewidth`/`fileheight` で割る `fdivp`/`fdivr` が 4 本ある。

| 値 | 命令 | 式 |
|---|---|---|
| u0 | `0x58F1A2 fld [esp+0x2c]` / `0x58F1AC fdivp st(2),st` / `0x58F1B0 fstp [esp+0x34]` | `cropx / filewidth` |
| v0 | `0x58F1B4 fld [esp+0x38]` / `0x58F1BE fdivp st(2),st` / `0x58F1C2 fstp [esp+0x38]` | `cropy / fileheight` |
| du | `0x58F1C6 fld [esp+0x20]` / `0x58F1CA fdivrp st(2),st` / `0x58F1CE fstp [esp+0x20]` | `width / filewidth` |
| dv | `0x58F1D2 fdivr DWORD [esp+0x24]` / `0x58F1D6 fstp [esp+0x2c]` | `height / fileheight` |

4 texcoord が `[[ebp+0xb4]+0x28]` に格納される（`0x58F1F0`〜`0x58F25A`）:
`(u0,v0) (u0,v0+dv) (u0+du,v0) (u0+du,v0+dv)`
＝ `[cropx, cropx+width] × [cropy, cropy+height]` の副矩形を `filewidth`/`fileheight` で正規化したもの。**`0..1` 正規化ではない**。

`[esp+0x2c]`=`0xFDA`=cropx、`[esp+0x38]`=`0xFD9`=cropy、`[esp+0x20]`=`0xFCB`=width、`[esp+0x24]`=`0xFCA`=height（`0x58EE79`〜`0x58EEB7` で各 trait を取得）。

### 3. `filewidth`/`fileheight` の実行時計算（`0x58F072`〜`0x58F166`、および `0x58ED26`〜`0x58EE16`）`[確定(命令)]`

- `0x58F08E fld [esp+0x18]`（zoom, 既定 100）/ `0x58F092 fdiv QWORD [0xa309f0]`（=100.0）/ `0x58F09C call [edx+0x4c]`（texture width, int）/ `0x58F0B0 fmul` / `0x58F0BB fdiv DWORD [esp+0x34]`（`[esi+0x40]`）/ `0x58F0BF fstp [esp+0x18]`
  → **`filewidth = texW × (zoom/100) ÷ [esi+0x40]`**
- `0x58F0CC`〜`0x58F166` で `fileheight = texH × (zoom/100) ÷ [esi+0x40]`（`[edx+0x50]`=texture height）
- 同じ式が `0x58ED26`〜`0x58EE16` でも field `0xFE7`/`0xFE8` に計算される（`0x58ED64 push 0xfe7` / `0x58EE0A push 0xfe8`）。

決定的な値:
- `zoom` = trait `0xFD2`（既定 0 → `0x58ECEE fld [0xa2fe7c]=100.0` で 100 に置換）。
- `[esi+0x40]` は TileImage ctor `0x581810` の `0x581880 fld1` / `0x581882 fstp DWORD PTR [esi+0x40]` で **`1.0f`**。
- → 既定で **`filewidth = texW`、`fileheight = texH`**（`texW/H` は texture vtable slot `[edx+0x4c]`/`[edx+0x50]` の int）。

実読した定数（exe）: `0xa309f0`=100.0(double)、`0xa2fe7c`=100.0(float)、`0xa30e60`/`0xa2fc78`=4294967296.0（符号付き int→float 補正）、`0xa379b4`=2.0、`0xa2f948`=1.0、`0xa30634`=-1.0。

### 4. trait 名（`.rdata` 文字列から実読）`[確定(データ)]`

`0xFCB`=**width** / `0xFCA`=**height** / `0xFDA`=**cropx** / `0xFD9`=**cropy** / `0xFE7`=**filewidth** / `0xFE8`=**fileheight** / `0xFD2`=**zoom** / `0xFCF`=**tile** / `0xFE6`=**filename** / `0xFC8`=**clips**。

### 5. 実テクスチャ実寸（PNG ヘッダ + alpha 実測）`[確定(データ)]`

`struct.unpack('>II', data[16:24])` で寸法、alpha は IDAT を zlib 展開して実測（alpha>8 の行/列範囲）。

| 抽出 PNG | 寸法 | alpha 範囲 | 備考 |
|---|---|---|---|
| `edge_corners` | 128×128 | rows[0,115] cols[0,114] | 64 グリッド 2×2（cropx/cropy ∈ {0,64}） |
| `edge_horizontal` | 1024×128 | rows[0,115] cols[0,1023] | 高さ 2 タイル（top rows 0-44 / bottom rows 64-115） |
| `edge_vertical` | 128×1024 | rows[0,1023] cols[0,114] | 幅 2 タイル |
| `center_background` | 1024×1024 | rows[0,1023] cols[0,1023] | 全面 |
| `edge_top`（crop） | 1024×64 | rows[0,44] | bevel = **45 px**（0..44） |
| `edge_bottom`（crop） | 1024×64 | rows[0,51] | bevel+影 span = **52** |
| `edge_right`（crop） | 64×1024 | cols[0,50] | bevel+影 span = **51** |
| `top_left_corner`（crop） | 64×64 | rows[0,44] cols[0,44] | |

- **crop グリッド = 64**（`edge_corners` 128×128 が 64 の 2×2、`cropx`/`cropy` ∈ {0,64}）。
- **bevel = 45 px**（0..44）、**bottom span = 52**、**right span = 51**（影は bottom +7 / right +6）。
- これらは port の `kGenericSolidAxis=45` / `kGenericBottomAxis=52` / `kGenericRightAxis=51` と一致。

prefab `generic_background.xml`（`tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`）の実データ:
`<_border_thickness>44</_border_thickness>`、各 `<image>` の `<width>`=`_border_thickness`(角・辺厚) または `_rounded_width`(辺長)、`<cropx>`/`<cropy>` ∈ {0,64}。`Background_Center` のみ `<zoom>-1</zoom>` `<depth>2</depth>`。`[確定(XML)]`

---

## 判定

| 問 | 答え | 根拠 |
|---|---|---|
| 1 crop→dest は 1:1 px か UV 伸縮か | **1:1 px（pixel 空間）**。行列段に `fdiv`/`fmul` なし（事実1） | 事実1・事実5 |
| 2 UV 正規化（`cropx/filewidth` 形）の有無 | **有り**。ただし `0..1` ではなく **crop 副矩形**の正規化。`filewidth=texW`（既定）（事実2・3） | 事実2・事実3 |
| 3 実寸 | 表のとおり（crop grid 64 / bevel 45 / bottom 52 / right 51）（事実5） | 事実5 |

- 断定: **crop → 描画矩形は 1:1 px**。原典は `[cropx, cropx+width]` の副矩形を（`filewidth=texW` で）正規化して UV にし、同寸の dest 矩形へ貼る。**長さ軸の `0..1` 伸縮は行わない**（`width==filewidth` のときのみ結果的に `0..1` になるが、prefab は `width=_rounded_width`(例 800) で `filewidth=1024` のため成立しない）。

### port 要件（3 行）

1. crop→UV: 原作は **crop 副矩形（`cropx/filewidth` .. `(cropx+width)/filewidth`）＝ 1:1**。port の長さ軸 `u`/`v` = `0..1`（全テクスチャ長 1024 を w へ伸縮）は**原作と不一致**。
2. span: bottom = **52** / right = **51**（bevel 45、border 44）。実測で裏付け済み。
3. center: prefab は `<zoom>-1</zoom>` `<depth>2</depth>`。`zoom`(0xFD2)=-1 → `filewidth = texW×(-1/100) < 0`（UV 符号反転）。center は cropx/cropy 未設定（UV は 0 起点）。

---

## 陰性対照

- **region B に除算・乗算が無い**: `objdump_text.txt:578436-578478` の命令列に `fdiv`/`fmul`/`fdivp`/`fdivr`/`fmulp` が **0 件**（`fld/fst/fchs/fxch/mov` のみ）。伸縮の実体がこの段に無いことの陰性。
- **`0..1` が成立しない条件**: `filewidth=texW`（既定、`[esi+0x40]=1.0f`・`zoom=100`）なので、`width/filewidth = width/texW < 1`（top edge 例 800/1024=0.781）。`0..1` になるのは `width=texW` のときだけ。
- **角要素で `0..1` を仮定すると破綻**: TL（cropx=0）と TR（cropx=64）が同一 UV になり、`edge_corners` の 4 セルが各角へ写る。`cropx` は UV 段にのみ効き（region B の行列に cropx は無い）、subrect 選択が必須。
- **`cropx` の効き先は UV のみ**: region B の 12 float に cropx/cropy は含まれない（事実1）。cropx が UV に division として現れる（事実2）ことは、UV が subrect であることの裏付け。

---

## 未確認

- **UV 分母のスケール**: `[esi+0x40]` を `1.0` 以外へ上書きする経路（scale 系 trait）の有無。既定は ctor `0x581882` の `1.0f`。`filewidth=texW×(zoom/100)÷[esi+0x40]` の分母項であり、`zoom`(`0xFD2`) と組で UV の分母をスケールする（`1.0` 以外の供給経路は未確認）。
- `0x58F191` 前後の `[esp+NN]` スロット対応。関数内 `push`/`pop` の net offset が読み切りでなく、`fdivp`/`fdivr` の除数が `filewidth`/`fileheight` であることは `0x58F0BF`/`0x58F166` の格納と式の一致で確認したが、`width`/`height` の完全なスロット対応は objdump 手読み（zword の IR は `partial`）。
- 最終 raster: `0x72A0F0`（node 構築、`0x58F25D` から呼ぶ）が UV と行列をどう合成するか未読。
- **裁定との矛盾（要再確認）**: `v723` addendum 要件2「長さ軸の UV は `0..1` の伸縮が原作規則」は、本項の命令（crop 副矩形 `cropx/filewidth` の正規化＝1:1）と**一致しない**。`v723` 事実7（1:1）の方が命令と整合する。

---

## 来歴

- 目的: `v723` の未確認「crop → UV が 1:1 か length 軸 stretch か」を命令で閉じる。
- 手順: `0x58EEEC`〜`0x58EF7D`（crop→matrix）を全読 → `fdiv/fmul` 不在を確認。`0x58F191`〜`0x58F1D6`（UV）で `cropx/filewidth` を確認。`0x58F072`/`0x58ED26`（filewidth/fileheight 計算）と `[esi+0x40]=1.0f`（ctor `0x581882`）を確認。PNG 実寸と alpha を実測。
- 主要アドレス: `0x58EE79` `width`(0xFCB) / `0x58EE8B` `height`(0xFCA) / `0x58EE9B` `cropx`(0xFDA) / `0x58EEAB` `cropy`(0xFD9) / `0x58ED26`・`0x58F072` filewidth/fileheight / `0x58F191` UV 正規化 / `0x58F1DA` texcoord quad / `0x581882` `[esi+0x40]=1.0f` / `0x58AAB6`・`0x58AAD8` trait 登録（`fileheight`/`filewidth`）。
- 結論: **crop→dest は 1:1 px（subrect）で、長さ軸の `0..1` 伸縮は無い**。`v723` addendum の要件2 は命令と不整合（要再確認）。
