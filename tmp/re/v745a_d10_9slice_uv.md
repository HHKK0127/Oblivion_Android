id: v745a
title: v745 D10 — 9-slice (generic_background) crop 副矩形 UV パッチ設計
claim: 関連裁定: tmp/re/v723_9slice_consumer.md（port 要件 2 / 覆し）・tmp/re/v755_9slice_uv.md（crop 副矩形 UV の命令確定）・tmp/re/v745b_partb_scope.md（E11、:296-305）。
status: confirmed
kind: 確定
targets: 0x581882, 0x58f092, 0x58f0bb, 0x58f006, 0x58f1ac, 0x58f1c6, 0xFD2, 0x58efdf, 0xFCB, 0x58f1be, 0x58f1d2, 0x58f1d6
evidence: 確定(XML), 部分確定, 推測, 未確定
part: a
created: 2026-12-09
split: none
claims:
  - {target: 3ad04c6e, status: hypothesis, text: "- **最終検証（2026-12-09, HEAD `3ad04c6e`）: 陳腐化なし**。`git log --oneline 806ef22e..HEAD -- app/src/main/cpp/ui/ui_draw_helper.cpp` は**空**（`065f1f4e` 以前/以降とも変更 0 件）。前提行が現行と一致: `kGenericBorder`=`444` / `drawGenericBackground`=`452` / `cleanup`=`336`（`clearUniformLocationCache`）/ 匿名名前空間=`9-35`。※D10 は統一 diff でなく C++ 断片のため `git apply` 対象ではなく、行一致で検証。"}
  - {target: 0058e870, status: hypothesis, text: "- 本設計の対象関数 `FUN_0058e870`（entry `0x58e870`、行 577926）内。UV 正規化は `0x58f191`〜`0x58f1d6`（行 578637-578658）。`[確定(アドレス)]`"}
  - {target: 0x58f1ac, status: hypothesis, text: "- 式（`v755` を objdump で再確認。`u0`=`0x58f1ac`、`du`=`0x58f1c6`、`v0`=`0x58f1be`、`dv`=`0x58f1d2`）:"}
  - {target: 0x58f1a2, status: hypothesis, text: "| u0 | `0x58f1a2`/`0x58f1ac`/`0x58f1b0` | `fld [esp+0x2c]` / `fdivp st(2),st` / `fstp [esp+0x34]` | `cropx / filewidth` |"}
  - {target: 0x58f1b4, status: hypothesis, text: "| v0 | `0x58f1b4`/`0x58f1be`/`0x58f1c2` | `fld [esp+0x38]` / `fdivp st(2),st` / `fstp [esp+0x38]` | `cropy / fileheight` |"}
  - {target: 0x58f1c6, status: hypothesis, text: "| du | `0x58f1c6`/`0x58f1ca`/`0x58f1ce` | `fld [esp+0x20]` / `fdivrp st(2),st` / `fstp [esp+0x20]` | `width / filewidth` |"}
  - {target: 0x58f1d2, status: hypothesis, text: "| dv | `0x58f1d2`/`0x58f1d6` | `fdivr DWORD [esp+0x24]` / `fstp [esp+0x2c]` | `height / fileheight` |"}
  - {target: 0x58f1da, status: hypothesis, text: "- texcoord 4 組は `0x58f1da`〜`0x58f25a`（行 578659-578696）で `(u0,v0) (u0,v0+dv) (u0+du,v0) (u0+du,v0+dv)` として格納（`fadd st,st(2)` `0x58f205`、`faddp` `0x58f221` 等）。`[確定(アドレス)]`"}
  - {target: 0xFDA, status: hypothesis, text: "- `cropx`=`0xFDA`（`0x58ee9b` で取得、`[esp+0x2c]`=行 578418）、`cropy`=`0xFD9`（`0x58eeab`、`[esp+0x38]`）、`width`=`0xFCB`（`0x58ee79` 付近、`[esp+0x20]`）、`height`=`0xFCA`（`0x58ee8b`、`[esp+0x24]`）。`[確定(アドレス)]`"}
  - {target: 0x58f092, status: hypothesis, text: "- **`filewidth` の実行時計算**（`0x58f092`/`0x58f0bb`、行 578556/578568）: `filewidth = texW × (zoom/100) ÷ [esi+0x40]`。`zoom`(0xFD2) 既定は `0x58f018 fld [0xa2fe7c]`=100.0、`[esi+0x40]` は ctor `0x581880`/`0x581882` で `1.0f`。"}
  - {target: 0x4c, status: hypothesis, text: "- → **既定 `filewidth = texW`**（`texW` は texture vtable `[edx+0x4c]` の int）。`fileheight` も同様（`0x58f0cc`〜`0x58f166`）。`[確定(アドレス)]`"}
  - {target: 0x58efdf, status: hypothesis, text: "- `0x58efdf`：`tile`(0xFCF) == `-1.0`（`0xa30634`）→ `0x58f181 fld [esp+0x20]` / `fstp [esp+0x18]`（`filewidth := width`）。`[確定(アドレス)]`"}
  - {target: 0x58f006, status: hypothesis, text: "- `0x58f006`：`zoom < 0` → `0x58f17d` 経由で同着地（`[esp+0x20]`→filewidth）。`[確定(アドレス)]`"}
  - {target: 0x58eeec, status: hypothesis, text: "- 行列側（`0x58eeec`〜`0x58ef7d`、crop→dest の 12 float）には `fdiv`/`fmul` が 1 命令も無く、crop→dest は pixel 空間（1:1）。UV の crop 正規化（↑）と合わせ、**source px = dest px**（`width == width`）。`[確定(アドレス)]`"}
  - {target: 0xFCB, status: hypothesis, text: "- `width`(0xFCB)/`height`(0xFCA) は各 `<image>` の宣言値: 辺（top/bottom）は `width=_rounded_width`(=W)・`height=44`、辺（left/right）は `width=44`・`height=_rounded_height`(=H)、隅は 44×44、center は W×H。"}
  - {target: 0xFD2, status: hypothesis, text: "| 区画 | idx | cropx | cropy | width | height | zoom(0xFD2) | depth(0xFAB) |"}
  - {target: 0x58EFDF, status: hypothesis, text: "- **`zoom=-1` は center 分岐の条件そのもの** `[確定(XML)]`＋`[確定(アドレス)]`: **Center のみ `<zoom>-1</zoom>`** → 事実 2 の `0x58EFDF`（`tile==-1.0`）/`0x58F006`（`zoom<0`）分岐に入り **`filewidth := width`** → **UV が `0..1`**。他 8 枚（`<zoom>` 未設定＝既定 `100`）は `filewidth=texW` で **crop 副矩形**。XML 実値とコード分岐が一致する（v775）。"}
  - {target: 0x5c, status: hypothesis, text: "- **depth→y と z は per-image**: 9 枚の `<depth>` は一致しない（**Center=`2`、他 8 枚=`0`**、親 rect も未設定）。depth→y（`-0.008×depth`）は `v788` により**各 `<image>` の自ジオメトリ子ノード**へ書かれる。→ **Center のみ `-0.016` canvas**、他 8 枚は `0`。z(`+0x5c`, 画面縦) も per-tile 累積（`v748`）。**「係数が小さい（sub-pixel）から省略可」とはしない**。Center だけ値が違うのでまとめると差が出る。**D10 は per-image で実装する**。`[確定(XML)]`＋`[部分確定]`"}
  - {target: 0x40, status: hypothesis, text: "### 6. `filewidth`/`fileheight` の保持設計（`zoom`・`[esi+0x40]` を含む）"}
  - {target: 0x40, status: hypothesis, text: "- **分母の全項を保持する**: 原作 `filewidth = texW × (zoom/100) ÷ [esi+0x40]` の 3 項（`texW` / `zoom` / `[esi+0x40]`）を port も持つ。素のテクスチャ幅を分母にはしない。"}
  - {target: 0xFD2, status: hypothesis, text: "- `zoom` = 原作 trait **`0xFD2`**（既定 `100.0`）。port は named constant **`kGenericTextureZoom = 100.0f`** として保持（辺は `<zoom>` 未設定＝既定 100）。"}
  - {target: 0x40, status: hypothesis, text: "- `[esi+0x40]` = 原作 TileImage ctor フィールド（`0x581882`、既定 `1.0f`）。port は named constant **`kGenericTileScale = 1.0f`** として保持。"}
  - {target: 0x58EFDF, status: hypothesis, text: "- **center は branch で `0..1`**: 原作 center の `zoom=-1`（`<zoom>-1</zoom>`）は `0x58EFDF`/`0x58F006` の分岐で `filewidth := width` に落ちる（事実 2）。port は center を 4 引数オーバーロード（`0..1`）で描くため同値。`fileScale` は 4 辺にのみ適用する。"}
  - {target: 0x40, status: hypothesis, text: "| 2 `filewidth`/`fileheight` は実行時計算か | **是**。`filewidth=texW×(zoom/100)÷[esi+0x40]`、既定 `texW`（`0x58f092`/`0x58f0bb`） | `[確定(アドレス)]` |"}
  - {target: 0x58f1ac, status: hypothesis, text: "| 3 crop 副矩形 UV の式 | `u0=cropx/filewidth`, `du=width/filewidth`（`0x58f1ac`/`0x58f1c6`）, v も同様 | `[確定(アドレス)]` |"}
  - {target: 0x40, status: hypothesis, text: "// UV denominator, faithful to the original filewidth = texW * (zoom/100) / [esi+0x40]:"}
  - {target: 0xFD2, status: hypothesis, text: "// zoom is trait 0xFD2 (default 100.0f; edges leave <zoom> unset), and [esi+0x40] is the"}
  - {target: 0x581882, status: hypothesis, text: "// TileImage ctor field (0x581882, default 1.0f). Kept as named constants so the full"}
  - {target: 0x40, status: hypothesis, text: "// filewidth/fileheight at draw time (filewidth = texW * zoom/100 / [esi+0x40];"}
  - {target: 0x58F092, status: hypothesis, text: "// 0x58F092 / 0x58F0BB), and with its defaults (zoom 100, [esi+0x40] 1.0f)"}
  - {target: 0x58F1AC, status: hypothesis, text: "// 0x58F1AC / 0x58F1C6). Each slice in the port is a pre-split tile, so its own"}
  - {target: 0x40, status: hypothesis, text: "// original divides by filewidth = texW * (zoom/100) / [esi+0x40] (0x58F092 / 0x58F0BB;"}
  - {target: 0xFD2, status: hypothesis, text: "// zoom = trait 0xFD2, [esi+0x40] = TileImage ctor field 0x581882); the port keeps those"}
  - {target: 0xFDA, status: hypothesis, text: "- cropx = trait **`0xFDA`**（cropy = `0xFD9`。`width`=`0xFCB` / `height`=`0xFCA`）。"}
  - {target: 0xFCB, status: hypothesis, text: "- `width` = trait **`0xFCB`**（=800）、`filewidth` = trait **`0xFE7`**（=`edge_horizontal` の 1024）。`0xFDA`/`0xFD9` は crop offset であり filewidth/fileheight ではない。"}
  - {target: 0x58EFDF, status: hypothesis, text: "- Center は `<zoom>-1</zoom>`（実値表 §3'）→ 事実 2 の `0x58EFDF`/`0x58F006` 分岐で **`filewidth := width`** → **UV `[0,1]`**（辺の crop 副矩形とは**別分岐**）。`depth=2` → y に `-0.008×2 = -0.016` canvas（辺 8 枚は `0`。v788）。"}
  - {target: 0xFCF, status: hypothesis, text: "- **`tile`(0xFCF) == -1 の分岐**（事実 2）: `filewidth := width` で UV `0..1` になる経路。`generic_background.xml` は `<tile>` を設定しないため既定値に依存する。既定値と、既定が本分岐を踏むかは未確定（`0..1` を採るなら D10 の前提が崩れる）。`[推測]`"}
  - {target: 0x58f191, status: hypothesis, text: "- 手順: `drawGenericBackground`（`ui_draw_helper.cpp:437-500`）実読 → `kGenericBorder`/`0..1` を行番号で固定（事実1）。`generic_background.xml` 実読で crop 表（事実3）。objdump `0x58f191`〜`0x58f1d6` を実読して UV 式を再確認（事実2）。`0x58f092`/`0x58f0bb` の filewidth 計算と `0x581882` の `[esi+0x40]=1.0f` を確認。port asset 9 枚の PNG 寸法を実測（事実4）。"}
  - {target: 0x58f1ac, status: hypothesis, text: "- 主要アドレス: `0x58f1ac`（u0）`0x58f1c6`（du）`0x58f1be`（v0）`0x58f1d2`（dv）`0x58f092`/`0x58f0bb`（filewidth）`0x58eff6`/`0x58f006`（filewidth=width の分岐）`0x58ee9b`/`0x58eeab`/`0x58ee79`/`0x58ee8b`（cropx/cropy/width/height 取得）`0x581880`/`0x581882`（`[esi+0x40]=1.0f`）。"}
  - {target: 891bbe8b, status: hypothesis, text: "- **実装 commit**: `891bbe8b`（初版）。"}
  - {target: 0x40, status: hypothesis, text: "- **条件 3（`kGenericTileScale` = `[esi+0x40]` の妥当性）**: `[esi+0x40]` は TileImage ctor フィールド（`0x581882`、既定 `1.0f`、`v745` 事実 2）。`generic_background.xml` は `_tile_size=1`（別物＝border 反復長）以外にスケール設定を持たず、`[esi+0x40]` を上書きしない。→ `drawGenericBackground` の全 caller は `generic_background` スライスを使うため、**定数 `1.0f` で現行全 caller に一致**。将来 `[esi+0x40]` を変える caller が出たら引数化が要る（`[部分確定]`）。"}
値表: claims.tsv#41153-41193, targets.tsv

# v745 D10 — 9-slice (generic_background) crop 副矩形 UV パッチ設計

- **基準 commit: `806ef22eacd6a7e273ebe27750a1359ead7a4fac`（HEAD）**。HEAD が動いたら本書を再生成する。
- **最終検証（2026-12-09, HEAD `3ad04c6e`）: 陳腐化なし**。`git log --oneline 806ef22e..HEAD -- app/src/main/cpp/ui/ui_draw_helper.cpp` は**空**（`065f1f4e` 以前/以降とも変更 0 件）。前提行が現行と一致: `kGenericBorder`=`444` / `drawGenericBackground`=`452` / `cleanup`=`336`（`clearUniformLocationCache`）/ 匿名名前空間=`9-35`。※D10 は統一 diff でなく C++ 断片のため `git apply` 対象ではなく、行一致で検証。
- 種別: **設計のみ（読むだけ。`app/` は未編集・非ビルド、L1）**。パッチは本書に置く。commit はメインが代行。
- 目的: Part B の D10（9-slice の UV を「テクスチャ全体 `0..1`」から「crop 副矩形の正規化」へ）。E11（E11a/E11b）を通す。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`（`0xVA<TAB>行`。以下「行」はすべて objdump_text.txt の行）。
- 関連裁定: `tmp/re/v723_9slice_consumer.md`（port 要件 2 / 覆し）・`tmp/re/v755_9slice_uv.md`（crop 副矩形 UV の命令確定）・`tmp/re/v745b_partb_scope.md`（E11、`:296-305`）。
- 判定語: `[確定(アドレス)]` / `[部分確定]` / `[推測]`。アドレスは 6 桁小文字表記。
- **D10 は独立し、Part B の先頭に置いて単独検証する**（他の D1〜D9 と依存しない。`ui_draw_helper.cpp` のみを触る）。

---

## 事実

### 1. 現行の 9-slice 描画関数と `kGenericBorder`・現状 UV（行番号付き）

- 関数: `UIDrawHelper::drawGenericBackground`（`app/src/main/cpp/ui/ui_draw_helper.cpp:452-500`）。宣言は `ui_draw_helper.h:55`。
- スライス添字（`ui_draw_helper.h:51-53`）: `[0]=center / [1]=top / [2]=bottom / [3]=left / [4]=right / [5]=TL / [6]=TR / [7]=BL / [8]=BR`。`0` は skip。
- `kGenericBorder` の使用: 定義 `:444`（`= 44.0f`）、使用 `:456`（`const float solid = kGenericBorder;`）。近傍定数 `:445-448`（`kGenericTileAxis=64` / `kGenericSolidAxis=45` / `kGenericBottomAxis=52` / `kGenericRightAxis=51`）。
- **現状の長さ軸 UV は `0..1`（テクスチャ全体）**。`drawTexturedQuad` の引数は `(uMin,vMin,uMax,vMax)`:
  - `:466` center … 4 引数オーバーロード → `0..1`×`0..1`。
  - `:470` top … `0.0f, 0.0f, 1.0f, solidU`（uMax=**1.0**）。
  - `:474` bottom … `0.0f, 0.0f, 1.0f, bottomV`（uMax=**1.0**）。
  - `:478` left … `0.0f, 0.0f, solidU, 1.0f`（vMax=**1.0**）。
  - `:482` right … `0.0f, 0.0f, rightU, 1.0f`（vMax=**1.0**）。
  - `:486/490/494/498` の 4 隅 … 両軸とも `solidU`/`rightU`/`bottomV` の crop（`0..1` ではない）。
- `drawTexturedQuad`（`:418-423`）は `(x,y,uMin,vMin)…(x+w,y+h,uMax,vMax)` の 4 頂点を `GL_TRIANGLE_STRIP` で描く。UV 引数をそのまま頂点へ渡すだけ。`[確定(アドレス)]`
- → **修正対象は 4 辺（top/bottom/left/right）の長さ軸のみ**。4 隅はすでに crop（厚み軸）で、center は後述のとおり `0..1` が正しい。`[確定(アドレス)]`

### 2. 原作の `filewidth`/`fileheight` は実行時計算（既定 `filewidth=texW`）

- 本設計の対象関数 `FUN_0058e870`（entry `0x58e870`、行 577926）内。UV 正規化は `0x58f191`〜`0x58f1d6`（行 578637-578658）。`[確定(アドレス)]`
- 式（`v755` を objdump で再確認。`u0`=`0x58f1ac`、`du`=`0x58f1c6`、`v0`=`0x58f1be`、`dv`=`0x58f1d2`）:

| 値 | アドレス | 命令（抜粋） | 式 |
|---|---|---|---|
| u0 | `0x58f1a2`/`0x58f1ac`/`0x58f1b0` | `fld [esp+0x2c]` / `fdivp st(2),st` / `fstp [esp+0x34]` | `cropx / filewidth` |
| v0 | `0x58f1b4`/`0x58f1be`/`0x58f1c2` | `fld [esp+0x38]` / `fdivp st(2),st` / `fstp [esp+0x38]` | `cropy / fileheight` |
| du | `0x58f1c6`/`0x58f1ca`/`0x58f1ce` | `fld [esp+0x20]` / `fdivrp st(2),st` / `fstp [esp+0x20]` | `width / filewidth` |
| dv | `0x58f1d2`/`0x58f1d6` | `fdivr DWORD [esp+0x24]` / `fstp [esp+0x2c]` | `height / fileheight` |

- texcoord 4 組は `0x58f1da`〜`0x58f25a`（行 578659-578696）で `(u0,v0) (u0,v0+dv) (u0+du,v0) (u0+du,v0+dv)` として格納（`fadd st,st(2)` `0x58f205`、`faddp` `0x58f221` 等）。`[確定(アドレス)]`
- `cropx`=`0xFDA`（`0x58ee9b` で取得、`[esp+0x2c]`=行 578418）、`cropy`=`0xFD9`（`0x58eeab`、`[esp+0x38]`）、`width`=`0xFCB`（`0x58ee79` 付近、`[esp+0x20]`）、`height`=`0xFCA`（`0x58ee8b`、`[esp+0x24]`）。`[確定(アドレス)]`
- **`filewidth` の実行時計算**（`0x58f092`/`0x58f0bb`、行 578556/578568）: `filewidth = texW × (zoom/100) ÷ [esi+0x40]`。`zoom`(0xFD2) 既定は `0x58f018 fld [0xa2fe7c]`=100.0、`[esi+0x40]` は ctor `0x581880`/`0x581882` で `1.0f`。
  - → **既定 `filewidth = texW`**（`texW` は texture vtable `[edx+0x4c]` の int）。`fileheight` も同様（`0x58f0cc`〜`0x58f166`）。`[確定(アドレス)]`
- 特殊分岐（`filewidth = width` になる 2 経路。UV が結果的に `0..1`）:
  - `0x58efdf`：`tile`(0xFCF) == `-1.0`（`0xa30634`）→ `0x58f181 fld [esp+0x20]` / `fstp [esp+0x18]`（`filewidth := width`）。`[確定(アドレス)]`
  - `0x58f006`：`zoom < 0` → `0x58f17d` 経由で同着地（`[esp+0x20]`→filewidth）。`[確定(アドレス)]`
  - → **center は `<zoom>-1</zoom>` を持つので center の UV は `0..1` のまま**（後述 3）。`[確定(アドレス)]`
- 行列側（`0x58eeec`〜`0x58ef7d`、crop→dest の 12 float）には `fdiv`/`fmul` が 1 命令も無く、crop→dest は pixel 空間（1:1）。UV の crop 正規化（↑）と合わせ、**source px = dest px**（`width == width`）。`[確定(アドレス)]`

### 3. 9 区画の crop（原作側。`edge_corners`/`edge_horizontal`/`edge_vertical`/`center_background` のアトラス座標）

- prefab: `tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`。`_border_thickness=44`、`_tile_size=1`、`user0=800`/`user1=500`（＝既定 W×H）。crop グリッド **64**。`[確定(アドレス)]`（XML 実読）
- `width`(0xFCB)/`height`(0xFCA) は各 `<image>` の宣言値: 辺（top/bottom）は `width=_rounded_width`(=W)・`height=44`、辺（left/right）は `width=44`・`height=_rounded_height`(=H)、隅は 44×44、center は W×H。

| 区画（XML 子順） | port idx | アトラス | アトラス寸 | cropx | cropy | width | height | u 範囲 | v 範囲 |
|---|---|---|---|---|---|---|---|---|---|
| Background_TopLeft | 5 | edge_corners | 128×128 | 0 | 0 | 44 | 44 | `[0, 44/128]`=`[0, 0.344]` | `[0, 0.344]` |
| Background_Top | 1 | edge_horizontal | 1024×128 | 0 | 0 | W | 44 | `[0, W/1024]` | `[0, 44/128]`=`[0, 0.344]` |
| Background_TopRight | 6 | edge_corners | 128×128 | 64 | 0 | 44 | 44 | `[64/128, 108/128]`=`[0.500, 0.844]` | `[0, 0.344]` |
| Background_LeftCenter | 3 | edge_vertical | 128×1024 | 0 | 0 | 44 | H | `[0, 0.344]` | `[0, H/1024]` |
| Background_Center | 0 | center_background | 1024×1024 | – | – | W | H | `[0, 1]`（zoom −1） | `[0, 1]` |
| Background_RightCenter | 4 | edge_vertical | 128×1024 | 64 | 0 | 44 | H | `[64/128, 108/128]`=`[0.500, 0.844]` | `[0, H/1024]` |
| Background_BottomLeft | 7 | edge_corners | 128×128 | 0 | 64 | 44 | 44 | `[0, 0.344]` | `[64/128, 108/128]`=`[0.500, 0.844]` |
| Background_Bottom | 2 | edge_horizontal | 1024×128 | 0 | 64 | W | 44 | `[0, W/1024]` | `[64/128, 108/128]`=`[0.500, 0.844]` |
| Background_BottomRight | 8 | edge_corners | 128×128 | 64 | 64 | 44 | 44 | `[0.500, 0.844]` | `[0.500, 0.844]` |

- center だけ `cropx`/`cropy` 未設定（`0`）＋ `<zoom>-1</zoom>` `<depth>2</depth>`。`[確定(アドレス)]`
- → 原作の UV は「crop 副矩形 / filewidth」。`0..1` ではない（`width < filewidth` で `uMax < 1`）。`[確定(アドレス)]`

### 3'. 9 枚の実値表（prefab 実値＋分岐条件）`[確定(XML)]`

`generic_background.xml`（`_border_thickness`=44 / `_tile_size`=1 / `user0`=800 / `user1`=500）の 9 枚を、D10 が要する全実値で一覧する。`W`=`_rounded_width`(=user0)、`H`=`_rounded_height`(=user1)。

| 区画 | idx | cropx | cropy | width | height | zoom(0xFD2) | depth(0xFAB) |
|---|---:|---:|---:|---:|---:|---:|---:|
| Background_TopLeft | 5 | 0 | 0 | 44 | 44 | 未設定(100) | 未設定(0) |
| Background_Top | 1 | 0 | 0 | W | 44 | 未設定(100) | 未設定(0) |
| Background_TopRight | 6 | 64 | 0 | 44 | 44 | 未設定(100) | 未設定(0) |
| Background_LeftCenter | 3 | 0 | 0 | 44 | H | 未設定(100) | 未設定(0) |
| **Background_Center** | 0 | 0(未設定) | 0(未設定) | W | H | **−1** | **2** |
| Background_RightCenter | 4 | 64 | 0 | 44 | H | 未設定(100) | 未設定(0) |
| Background_BottomLeft | 7 | 0 | 64 | 44 | 44 | 未設定(100) | 未設定(0) |
| Background_Bottom | 2 | 0 | 64 | W | 44 | 未設定(100) | 未設定(0) |
| Background_BottomRight | 8 | 64 | 64 | 44 | 44 | 未設定(100) | 未設定(0) |

- **span / bevel**: bevel=**45**（`edge_*` の rows/cols 0..44）、bottom span=**52**、right span=**51**。`_border_thickness`=**44**（角 44×44・辺厚 44、crop も 44）。長さ軸 span は Top/Bottom=`W`、Left/Right=`H`。
- **`zoom=-1` は center 分岐の条件そのもの** `[確定(XML)]`＋`[確定(アドレス)]`: **Center のみ `<zoom>-1</zoom>`** → 事実 2 の `0x58EFDF`（`tile==-1.0`）/`0x58F006`（`zoom<0`）分岐に入り **`filewidth := width`** → **UV が `0..1`**。他 8 枚（`<zoom>` 未設定＝既定 `100`）は `filewidth=texW` で **crop 副矩形**。XML 実値とコード分岐が一致する（v775）。
- **depth→y と z は per-image**: 9 枚の `<depth>` は一致しない（**Center=`2`、他 8 枚=`0`**、親 rect も未設定）。depth→y（`-0.008×depth`）は `v788` により**各 `<image>` の自ジオメトリ子ノード**へ書かれる。→ **Center のみ `-0.016` canvas**、他 8 枚は `0`。z(`+0x5c`, 画面縦) も per-tile 累積（`v748`）。**「係数が小さい（sub-pixel）から省略可」とはしない**。Center だけ値が違うのでまとめると差が出る。**D10 は per-image で実装する**。`[確定(XML)]`＋`[部分確定]`

### 4. port の実体はアトラスではなく「9 枚の事前分割テクスチャ」

- port がロードする asset（`app/src/main/assets/textures/ui/menus/genericbackground__*.png`、実測）:

| ファイル | 寸法 |
|---|---|
| center_background.png | 1024×1024 |
| edge_top.png | 1024×64 |
| edge_bottom.png | 1024×64 |
| edge_left.png | 64×1024 |
| edge_right.png | 64×1024 |
| top_left_corner.png / top_right_corner.png / bottom_left_corner.png / bottom_right_corner.png | 64×64 |

- → port の各スライス = アトラスの 1 タイルそのもの（`edge_top` = `edge_horizontal` の上段 64 行、隅 = `edge_corners` の 1 セル）。**`cropx`/`cropy` は「どのファイルをロードするか」で実現済み**。`[確定(アドレス)]`（PNG ヘッダ実測）
- したがって port の `filewidth`/`fileheight` は **アトラス寸ではなく、各分割テクスチャ自身の寸法**（`edge_top` は 1024×64、隅は 64×64）。アトラス `edge_horizontal`（1024×128）の高さ 128 ではない。`[部分確定]`（v755 の crop 副矩形規則を port の分割テクスチャへ写すとこの解釈になる）

### 5. span と bevel の実測（PNG alpha）

- crop グリッド **64** / bevel **45**（行・列 0..44）/ bottom span **52** / right span **51** / `_border_thickness`=**44**（v755 事実5、port 定数 `:444-448` と一致）。`[確定(アドレス)]`

### 6. `filewidth`/`fileheight` の保持設計（`zoom`・`[esi+0x40]` を含む）

- 原作は **描画時に計算**（事実 2）。port も同様に **描画時取得＋キャッシュ** を採る（`ui_draw_helper.cpp` 内のみ、`drawGenericBackground` のシグネチャ不変＝呼び出し 9 箇所を触らない）。
- **分母の全項を保持する**: 原作 `filewidth = texW × (zoom/100) ÷ [esi+0x40]` の 3 項（`texW` / `zoom` / `[esi+0x40]`）を port も持つ。素のテクスチャ幅を分母にはしない。
  - `texW`/`texH` = `glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH/HEIGHT)` で base level 寸法を取得。テクスチャ寸法は upload 後不変なので、既存 `uniformLocationCache`（`:15-18`）と同じ理由で `GLuint → {w,h}` を memoize する。
  - `zoom` = 原作 trait **`0xFD2`**（既定 `100.0`）。port は named constant **`kGenericTextureZoom = 100.0f`** として保持（辺は `<zoom>` 未設定＝既定 100）。
  - `[esi+0x40]` = 原作 TileImage ctor フィールド（`0x581882`、既定 `1.0f`）。port は named constant **`kGenericTileScale = 1.0f`** として保持。
  - → 実効 `fileScale = (kGenericTextureZoom / 100.0f) / kGenericTileScale`。既定（`100`・`1.0`）で `fileScale = 1.0`、`filewidth = texW`。
- **center は branch で `0..1`**: 原作 center の `zoom=-1`（`<zoom>-1</zoom>`）は `0x58EFDF`/`0x58F006` の分岐で `filewidth := width` に落ちる（事実 2）。port は center を 4 引数オーバーロード（`0..1`）で描くため同値。`fileScale` は 4 辺にのみ適用する。
- cache は `cleanup()` の `clearUniformLocationCache()`（`:336`）の直後で消す（id 再利用で古い寸法を引かないため）。
- 代替案（採らない）: ロード時に各呼び出し元が寸法を保持し `filewidth[9]`/`fileheight[9]` を引数で渡す。9 呼び出し元＋ヘッダ改変が要り、原作（描画時計算）からも離れる。

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 現行 UV は全体 `0..1` か | **辺の長さ軸のみ `0..1`**（`:470/474/478/482`）。隅の厚み軸はすでに crop | `[確定(アドレス)]` |
| 2 `filewidth`/`fileheight` は実行時計算か | **是**。`filewidth=texW×(zoom/100)÷[esi+0x40]`、既定 `texW`（`0x58f092`/`0x58f0bb`） | `[確定(アドレス)]` |
| 3 crop 副矩形 UV の式 | `u0=cropx/filewidth`, `du=width/filewidth`（`0x58f1ac`/`0x58f1c6`）, v も同様 | `[確定(アドレス)]` |
| 4 center の UV | `<zoom>-1</zoom>` により `0..1`（変更不要） | `[確定(アドレス)]` |
| 5 port の `filewidth` の実体 | 各分割テクスチャの寸法（edge は 1024×64、隅は 64×64） | `[部分確定]` |
| 6 D10 の修正範囲 | 4 辺の長さ軸のみ（隅・center は不変） | `[確定(アドレス)]` |

### 4'. UV 置換の差分（完全断片。`...` 不使用）

`app/src/main/cpp/ui/ui_draw_helper.cpp` のみ。**D1〜D9 のいずれとも独立。先頭に置き、これ単体で当てて検証する。**

#### (a) 先頭の匿名名前空間（`:9-35`）に寸法キャッシュを追記（`clearUniformLocationCache()` の直後、`:33` の次）

```cpp

// UV denominator, faithful to the original filewidth = texW * (zoom/100) / [esi+0x40]:
// zoom is trait 0xFD2 (default 100.0f; edges leave <zoom> unset), and [esi+0x40] is the
// TileImage ctor field (0x581882, default 1.0f). Kept as named constants so the full
// formula is preserved; with the defaults fileScale == 1.0 and filewidth == texW.
constexpr float kGenericTextureZoom = 100.0f;
constexpr float kGenericTileScale = 1.0f;

// glGetTexLevelParameteriv is a synchronous round trip to the GL server, and a
// texture's size is fixed once uploaded, so the dimensions are memoized by texture
// id (same rationale as uniformLocationCache above). The original derives
// filewidth/fileheight at draw time (filewidth = texW * zoom/100 / [esi+0x40];
// 0x58F092 / 0x58F0BB), and with its defaults (zoom 100, [esi+0x40] 1.0f)
// filewidth = texW, so the crop UV has to use the real texture size.
struct TextureSize {
    float w;
    float h;
};

std::unordered_map<GLuint, TextureSize>& textureSizeCache() {
    static std::unordered_map<GLuint, TextureSize> cache;
    return cache;
}

TextureSize textureSize(GLuint tex) {
    auto& cache = textureSizeCache();
    auto it = cache.find(tex);
    if (it != cache.end()) {
        return it->second;
    }
    GLint w = 0;
    GLint h = 0;
    glBindTexture(GL_TEXTURE_2D, tex);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_WIDTH, &w);
    glGetTexLevelParameteriv(GL_TEXTURE_2D, 0, GL_TEXTURE_HEIGHT, &h);
    const TextureSize size{static_cast<float>(w), static_cast<float>(h)};
    cache.emplace(tex, size);
    return size;
}

void clearTextureSizeCache() {
    textureSizeCache().clear();
}
```

#### (b) `cleanup()`（`:336`）で cache を破棄

変更前（`:336`）:

```cpp
    clearUniformLocationCache();
}
```

変更後:

```cpp
    clearUniformLocationCache();
    clearTextureSizeCache();
}
```

#### (c) `drawGenericBackground`（`:452-500`）全文・変更後

```cpp
void UIDrawHelper::drawGenericBackground(const GLuint slices[9],
                                         float x, float y, float w, float h,
                                         int screenW, int screenH, float alpha) {
    const glm::vec4 white(1.0f, 1.0f, 1.0f, alpha);
    const float solid = kGenericBorder;
    const float solidU = kGenericSolidAxis / kGenericTileAxis;
    const float bottomV = kGenericBottomAxis / kGenericTileAxis;
    const float rightU = kGenericRightAxis / kGenericTileAxis;
    // The bevel keeps the authored 44 px thickness; the shadow spans are scaled by the
    // same ratio so the shadow keeps its authored width instead of being stretched.
    const float bottomSpan = solid * kGenericBottomAxis / kGenericSolidAxis;
    const float rightSpan = solid * kGenericRightAxis / kGenericSolidAxis;

    // Crop sub-rectangle UV (original: u0 = cropx/filewidth, du = width/filewidth,
    // 0x58F1AC / 0x58F1C6). Each slice in the port is a pre-split tile, so its own
    // texture is the crop region and filewidth/fileheight are that texture's size. The
    // original divides by filewidth = texW * (zoom/100) / [esi+0x40] (0x58F092 / 0x58F0BB;
    // zoom = trait 0xFD2, [esi+0x40] = TileImage ctor field 0x581882); the port keeps those
    // two factors as constants (defaults 100 and 1.0 -> fileScale = 1.0). The length axis
    // samples only the first w/h px and is drawn 1:1, so uMax/vMax is w/filewidth (or
    // h/fileheight), never 1.0: 0..1 is only right when w == filewidth.
    const float fileScale = (kGenericTextureZoom / 100.0f) / kGenericTileScale;
    const float topU = (slices[1] != 0) ? w / (textureSize(slices[1]).w * fileScale) : 1.0f;
    const float bottomU = (slices[2] != 0) ? w / (textureSize(slices[2]).w * fileScale) : 1.0f;
    const float leftV = (slices[3] != 0) ? h / (textureSize(slices[3]).h * fileScale) : 1.0f;
    const float rightAxisV = (slices[4] != 0) ? h / (textureSize(slices[4]).h * fileScale) : 1.0f;

    if (slices[0] != 0) {
        drawTexturedQuad(x, y, w, h, slices[0], white, screenW, screenH);
    }
    if (slices[1] != 0) {
        drawTexturedQuad(x, y - solid, w, solid, slices[1], white, screenW, screenH,
                         0.0f, 0.0f, topU, solidU);
    }
    if (slices[2] != 0) {
        drawTexturedQuad(x, y + h, w, bottomSpan, slices[2], white, screenW, screenH,
                         0.0f, 0.0f, bottomU, bottomV);
    }
    if (slices[3] != 0) {
        drawTexturedQuad(x - solid, y, solid, h, slices[3], white, screenW, screenH,
                         0.0f, 0.0f, solidU, leftV);
    }
    if (slices[4] != 0) {
        drawTexturedQuad(x + w, y, rightSpan, h, slices[4], white, screenW, screenH,
                         0.0f, 0.0f, rightU, rightAxisV);
    }
    if (slices[5] != 0) {
        drawTexturedQuad(x - solid, y - solid, solid, solid, slices[5], white, screenW,
                         screenH, 0.0f, 0.0f, solidU, solidU);
    }
    if (slices[6] != 0) {
        drawTexturedQuad(x + w, y - solid, rightSpan, solid, slices[6], white, screenW,
                         screenH, 0.0f, 0.0f, rightU, solidU);
    }
    if (slices[7] != 0) {
        drawTexturedQuad(x - solid, y + h, solid, bottomSpan, slices[7], white, screenW,
                         screenH, 0.0f, 0.0f, solidU, bottomV);
    }
    if (slices[8] != 0) {
        drawTexturedQuad(x + w, y + h, rightSpan, bottomSpan, slices[8], white,
                         screenW, screenH, 0.0f, 0.0f, rightU, bottomV);
    }
}
```

- 差分の実体: `topU`/`bottomU`/`leftV`/`rightAxisV` の 4 値だけ。変更前は長さ軸が**文字定数 `1.0f`**（`:470/474/478/482`）だった。それ以外の引数（厚み軸 `solidU`/`bottomV`/`rightU`、dest 矩形）は不変。center は 4 引数オーバーロードのままで不変（=`0..1` が正しい）。
- 既定パネル（prefab `user0=800`/`user1=500` → W=800/H=500）での値:

| 辺 | dest (w×h) | 長さ軸 UV | 厚み軸 UV |
|---|---|---|---|
| top | 800×44 | u `[0, 800/1024]`=`[0, 0.781]` | v `[0, 45/64]`=`[0, 0.703]` |
| bottom | 800×50.844 | u `[0, 0.781]` | v `[0, 52/64]`=`[0, 0.812]` |
| left | 44×500 | v `[0, 500/1024]`=`[0, 0.488]` | u `[0, 45/64]`=`[0, 0.703]` |
| right | 49.867×500 | v `[0, 0.488]` | u `[0, 51/64]`=`[0, 0.797]` |
| 隅 | 44×44 | u `[0, 0.703]` | v `[0, 0.703]` |
| center | 800×500 | `[0, 1]` | `[0, 1]` |

### 5'. span と bevel の反映

- 厚み軸は変更前のまま（`kGenericSolidAxis=45`=bevel、`kGenericBottomAxis=52`=bevel+影 7、`kGenericRightAxis=51`=bevel+影 6）。隅は両軸 `solidU`。center は `0..1`。事実 5 の実測（bevel 45 / bottom 52 / right 51 / border 44）と一致。`[確定(アドレス)]`
- 注: 原作 prefab の bottom/right `height`/`width` は **44（`_border_thickness`）**（＝crop も 44）。port は canon 裁定的に **52/51（DDS の bevel+影の実寸）** を採る（`v723` addendum 要件 1）。この 1 点だけ原作より 6〜7 px 厚い（意図的な port 側の決定。未確認に記載）。`[確定(アドレス)]`

### 6'. E11 の反例（陰性対照つき）

#### E11a — 隅 TL（cropx=0）と TR（cropx=64）が同一 UV にならないこと

- cropx = trait **`0xFDA`**（cropy = `0xFD9`。`width`=`0xFCB` / `height`=`0xFCA`）。

- 原作アトラス `edge_corners`（128×128）で `cropx` を UV に効かせた場合:
  - TL: u `[0/128, 44/128]` = `[0, 0.344]`（`v` も `[0, 0.344]`）。
  - TR: u `[64/128, 108/128]` = `[0.500, 0.844]`（`v` は `[0, 0.344]`）。
- **反例（negative）**: `0..1`（全体）を仮定すると TL・TR とも u `[0, 1]` = 同一 → `edge_corners` の 128×128 全体が両隅へ圧縮され、右隅のベベルが左隅へ出る → **FAIL**。crop 副矩形（`cropx` が UV に現れる）でのみ PASS。
- port では TL/TR が別ファイル（`top_left_corner.png`/`top_right_corner.png`）なので `cropx` はファイル選択で実現済み。各ファイル内 UV は両者とも `[0, 45/64]`（同じ数値）だが**テクスチャが異なる**ため同一描画にはならない。→ port 構造の下でも E11a は成立。`[部分確定]`

#### E11b — top/bottom 辺 `width=800`・`filewidth=1024` で `0.781`（`0..1` にならない）

- `width` = trait **`0xFCB`**（=800）、`filewidth` = trait **`0xFE7`**（=`edge_horizontal` の 1024）。`0xFDA`/`0xFD9` は crop offset であり filewidth/fileheight ではない。

- `uMax = (cropx + width)/filewidth = (0 + 800)/1024 = 0.78125`（≈`0.781`）。
- **反例（negative）**: `0..1` を仮定すると `uMax = 1.0` → 期待 `0.781` と不一致 → **FAIL**。crop 正規化でのみ PASS。
- port 版: `topU = w / textureSize(slices[1]).w = 800 / 1024 = 0.781`（`edge_top.png` は 1024 幅）。同一値。`[確定(アドレス)]`

#### E11c — Center は `zoom=-1` 分岐で `0..1`＋depth-y `-0.016`（辺と別期待値）

- Center は `<zoom>-1</zoom>`（実値表 §3'）→ 事実 2 の `0x58EFDF`/`0x58F006` 分岐で **`filewidth := width`** → **UV `[0,1]`**（辺の crop 副矩形とは**別分岐**）。`depth=2` → y に `-0.008×2 = -0.016` canvas（辺 8 枚は `0`。v788）。
- **反例（negative）**: Center を辺と同じ crop 副矩形式（`width/filewidth`）で扱うと UV `[0, W/1024]` になり **FAIL**。逆に辺を Center と同じ `0..1` にすると E11b が **FAIL**。→ **辺と Center は別の期待値**（Center=`0..1`＋`-0.016`／辺=crop 副矩形＋`0`）。

---

## 陰性対照

- **現行 port には crop 正規化が 1 件も無く、長さ軸が文字定数 `1.0f` であること**:
  - `grep -cE "filewidth|fileheight" app/src/main/cpp/ui/ui_draw_helper.cpp` = **0**、`grep -rc "textureSize" app/src/main/cpp/ui/ui_draw_helper.cpp` = **0**。
  - 辺の長さ軸に `1.0f` を使う行: `:470`（top uMax）・`:474`（bottom uMax）・`:478`（left vMax）・`:482`（right vMax）の 4 件（`0.0f, 0.0f, 1.0f, …` / `0.0f, 0.0f, …, 1.0f`）。
  - → **E11b の反例（`0..1` 仮定）は現行コードそのもの**。パッチ後は同 4 行が `topU`/`bottomU`/`leftV`/`rightAxisV` に置き換わり、既定パネルで `0.781`/`0.488` になる。`[確定(アドレス)]`

---

## 未確認

- **`filewidth`/`fileheight` を port の分割テクスチャ寸法とする解釈**（事実 4）: 原作は単一アトラス（`edge_horizontal` 1024×128）を前提に `fileheight=128`。port は上段 64 行だけの `edge_top.png`（1024×64）を使うため `fileheight=64`。両者は**同じ source 画素**（行 0..44）を指すが、`dv=44/64=0.688`（port）と `dv=44/128=0.344`（原作）は数値が異なる。アトラスへ差し替える案（assets に `edge_corners`/`edge_horizontal`/`edge_vertical` を追加し 9 呼び出し元を改修）は影響が大きいため本 D10 では採らない。`[部分確定]`
- **bottom/right の厚み 44 vs 52/51**: 原作 prefab は 44（crop も 44）、port は 52/51（canon addendum 要件 1）。この 6〜7 px 差は本 D10 では是正しない（別裁定）。`[確定(アドレス)]`
- **`tile`(0xFCF) == -1 の分岐**（事実 2）: `filewidth := width` で UV `0..1` になる経路。`generic_background.xml` は `<tile>` を設定しないため既定値に依存する。既定値と、既定が本分岐を踏むかは未確定（`0..1` を採るなら D10 の前提が崩れる）。`[推測]`
- **`w > filewidth`（例 W>1024）** のときの sampler 挙動: port のテクスチャは `GL_CLAMP_TO_EDGE`（`app/src/main/cpp/engine/texture_loader.cpp:65-66`）なので `uMax>1` は端クランプ。原作が repeat するかは未読。既定パネル（W=800）では発生しない。`[推測]`
- **`drawTexturedQuad` の UV が頂点へ正しく載るか**（`:418-423` は引数をそのまま渡すだけ）は静的に読めるが、実機の画素差は未確認（L1 のため実行していない）。`[部分確定]`
- **`glGetTexLevelParameteriv` の戻り（mip 0 寸法）**: loader は `GL_LINEAR_MIPMAP_LINEAR`（`texture_loader.cpp:63`）で mip を生成するため level 0 = base 寸法。実機で 1024/64/64 が返ることは未確認。`[推測]`

---

## 来歴

- 目的: Part B D10（`v745b_partb_scope.md:296-305` の E11）の設計固定。基準 commit `806ef22eacd6a7e273ebe27750a1359ead7a4fac`。
- 手順: `drawGenericBackground`（`ui_draw_helper.cpp:437-500`）実読 → `kGenericBorder`/`0..1` を行番号で固定（事実1）。`generic_background.xml` 実読で crop 表（事実3）。objdump `0x58f191`〜`0x58f1d6` を実読して UV 式を再確認（事実2）。`0x58f092`/`0x58f0bb` の filewidth 計算と `0x581882` の `[esi+0x40]=1.0f` を確認。port asset 9 枚の PNG 寸法を実測（事実4）。
- 主要アドレス: `0x58f1ac`（u0）`0x58f1c6`（du）`0x58f1be`（v0）`0x58f1d2`（dv）`0x58f092`/`0x58f0bb`（filewidth）`0x58eff6`/`0x58f006`（filewidth=width の分岐）`0x58ee9b`/`0x58eeab`/`0x58ee79`/`0x58ee8b`（cropx/cropy/width/height 取得）`0x581880`/`0x581882`（`[esi+0x40]=1.0f`）。
- 結び: **修正は 4 辺の長さ軸のみ**（`1.0f` → `w/filewidth`、`h/fileheight`）。隅・center は不変。`filewidth`/`fileheight` は描画時取得＋キャッシュ（`ui_draw_helper.cpp` 内、シグネチャ不変）。**未適用（L2 待ち）。commit しない。**

---

## 追補（L2 実装時の逸脱、2026-12-10）

- **実装 commit**: `891bbe8b`（初版）。

**逸脱 1: GL クエリ不可（設計 §6 / P2 の `glGetTexLevelParameteriv`）**
- Android NDK の `GLES3/gl3.h` は **関数 `glGetTexLevelParameteriv` と `GL_TEXTURE_WIDTH`/`GL_TEXTURE_HEIGHT` の両方を持たない**（実測: `gl3.h` 内 0 件、`GLES3/gl31.h`/`gl32.h` 内 1 件）。
- → ビルド FAIL: `error: use of undeclared identifier 'GL_TEXTURE_WIDTH'`、続いて自前 enum を足すと `error: use of undeclared identifier 'glGetTexLevelParameteriv'`（関数も `gl3.h` に無い）。

**逸脱 2: host スタブも不可**
- ホストテストの `tools/host_tests/stubs/GLES3/gl31.h` は **2 行**（`#include <GLES3/gl3.h>` のみ）でトークン・関数を宣言せず、`host_gl_stubs.cpp` に `glGetTexLevelParameteriv` の no-op も無い。
- → `gl31.h` を include してもホストリンクが壊れる。`tools/` は実装セッションの持ち物（本レーン範囲外）なので、スタブ追加はしない。

**適応**
- 既存の **`TextureLoader::getTextureSize(GLuint, int&, int&)`**（アップロード時に `s_textureSizes` へ登録した寸法。`ui_component.cpp:240`・`ui_inventory_panel.cpp:705` と同型）を**一次手段**に。
- 未登録は **`0..1` フォールバック**（`ui_component.cpp` の stretch フォールバックと同趣旨）。UI スライスは `uiTex`→`TextureLoader::loadTextureFromAsset` 経由で**登録済み**。
- **撤去した設計関数 3 つ**: `textureSize(GLuint)` / `textureSizeCache()` / `clearTextureSizeCache()`（設計 §(a)・§(b)）は**実装しない**。`cleanup()` への `clearTextureSizeCache()` 追加も不要（`TextureLoader::deleteTexture` が `s_textureSizes` から消す）。
- **残置した設計要素**: `kGenericTextureZoom`/`kGenericTileScale`、`fileScale`、4 辺の `length/fileAxis` 置換、隅・center 不変。

**条件 1（GL 二次手段）は未達** — 上記の理由で GL クエリのフォールバックは入れられない。一次手段が `TextureLoader::getTextureSize`、二次手段が `0..1`。`tools/` に host スタブ（`glGetTextureLevelParameteriv` の no-op とトークン）を足せば設計どおりにできるが、本レーンでは触らない。

**検証**: `gradlew.bat assembleDebug` OK／ホストテスト ALL GREEN（`RaceSexPanelTests` 158/158）。既定パネル top/bottom u=`0.781`、left/right v=`0.488`。

## 追補 2（条件 2〜4・6 の確認、2026-12-10）

- **条件 2（9 辺が別テクスチャか）**: **9 種とも別ファイル**。`kGenericBgKeys[9]` = `genericbackground__center_background` / `__edge_top` / `__edge_bottom` / `__edge_left` / `__edge_right` / `__top_left_corner` / `__top_right_corner` / `__bottom_left_corner` / `__bottom_right_corner`（`ui_container_menu.cpp:42-50,207-212`）。各 `uiTex("menus/" + key)` が別 ID → `length/fileAxis` の分母は**各辺自身の寸法**で正しい。`[確定(ソース)]`
- **条件 3（`kGenericTileScale` = `[esi+0x40]` の妥当性）**: `[esi+0x40]` は TileImage ctor フィールド（`0x581882`、既定 `1.0f`、`v745` 事実 2）。`generic_background.xml` は `_tile_size=1`（別物＝border 反復長）以外にスケール設定を持たず、`[esi+0x40]` を上書きしない。→ `drawGenericBackground` の全 caller は `generic_background` スライスを使うため、**定数 `1.0f` で現行全 caller に一致**。将来 `[esi+0x40]` を変える caller が出たら引数化が要る（`[部分確定]`）。
- **条件 4（コンテキストロス/再ロードのキャッシュ失効）**: `TextureLoader::s_textureSizes` を消すのは `TextureLoader::deleteTexture` のみ（`texture_loader.cpp:81-88`）。`AssetManager::reloadAllAssets`→`clearCache`（`asset_manager.cpp:847-852`）は `textureCache` を消すだけで `s_textureSizes` は消さない。→ **失効漏れの余地あり**（ID 再利用時に古い寸法を引く）。ただし各アップロードが自分の寸法を登録し直すため、実害は ID 再利用かつ未 delete のときに限る。`TextureLoader` の context-loss ハンドラの有無は未確認（`[未確定]`、別チケット）。
- **条件 6（全 caller とテクスチャ取得元）**: `drawGenericBackground` の caller は **15**（`audio_options_ui.cpp:431` / `controls_options_ui.cpp:859` / `gameplay_options_ui.cpp:470` / `options_ui.cpp:267` / `race_sex_panel.cpp:931` / `ui_container_menu.cpp:751,778,899` / `ui_dialogue.cpp:62` / `ui_level_up_menu.cpp:349` / `ui_message_box.cpp:217` / `ui_pause_menu.cpp:240` / `ui_quest_log.cpp:65` / `ui_sleep_wait_menu.cpp:396` / `video_options_ui.cpp:658`）。テクスチャは各 caller が `TextureLoader::loadTextureFromAsset`（または `uiTex` 経由）で読む `generic_background` 9 枚。`[確定(ソース)]`

## 追補 3（条件 1・3・4 の再確認、2026-12-10）

**条件 1（GL 二次手段）は不可能と確定 — 前提の誤り**
- NDK `GLES3/gl3.h` を直接 grep: `glGetTexLevelParameteriv`=**0 件**、`GL_TEXTURE_WIDTH`=**0 件**（`gl3.h` の `glGetTex*` は `glGetTexParameterfv/iv` のみ）。`GLES3/gl31.h` にのみ 1 件ずつ。
- **`glGetTexLevelParameteriv` は GLES 3.1 の関数**（ES 3.0 の `gl3.h` に無い）。アプリは **ES 3.0 コンテキスト**（`native_activity.cpp:76 EGL_OPENGL_ES3_BIT` / `:96 EGL_CONTEXT_CLIENT_VERSION, 3`）→ ES 3.0 で ES 3.1 関数は**実行時に未定義**。
- → 自己宣言でコンパイルを通しても**実機で動かない**（ホストスタブ以前の問題）。GL フォールバックは採用しない。一次=`TextureLoader::getTextureSize`、二次=`0..1`。`[確定(アドレス)]`

**条件 3（15 caller の登録）**
- 15 caller はすべて `TextureLoader::loadTextureFromAsset`（`uiTex` 経由含む）で generic_background 9 枚を読む。`race_sex_panel` も `race_sex_panel_instantiator.cpp:220` 経由。→ **全件登録済み**。
- `loadTextureFromAsset` は毎回 `s_textureSizes[id]={w,h}` を**上書き**（`texture_loader.cpp:73`）→ 再アップロードで寸法は更新され、`0..1` は理論上到達しない。`[確定(ソース)]`

**条件 4（失効）**
- `TextureLoader::clearCache()`（`s_textureSizes.clear()`、mutex 下）を新設。`Renderer::cleanup()`（`renderer.cpp`、`UIDrawHelper::cleanup()` の直後）で呼ぶ。EGL コンテキスト再生成で ID 再利用時に古い寸法を引かない。
- 二重の安全: `loadTextureFromAsset` が再アップロードで上書きするため、`clearCache` が無くても実害は限定的（ID 再利用かつ未 delete のときのみ）。`[確定(ソース)]`

**条件 1（未登録時の warn）— GL 経路を捨てた今の唯一の検出点**
- `TextureLoader::getTextureSize` が miss したら `__android_log_print(ANDROID_LOG_WARN, "UIDrawHelper", ...)` を **id ごと 1 回**（`warnedTextureIds()`）。
- 全 live caller は登録済みなので通常は出ないが、ロード失敗・ID 不一致を無言で 0..1 にせず log に出す。
