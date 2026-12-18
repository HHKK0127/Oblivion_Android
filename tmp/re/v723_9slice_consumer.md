id: v723
title: v723 — 9-slice (generic_background) の consumer と分割規則
claim: 判定語 [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。
status: confirmed
kind: 確定
targets: 0xFD9, 0xFDA, 0x58F1AC, 0xA69110, 0xFE7, 0xFE8, 0x588BD0, 0x591600, 0x58EEEC, 0x58EF7D, 0xFD2, 0xFD4
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0x5902C3, status: hypothesis, text: "- 画像要素 = **`TileImage`**。factory case `0x5902C3` → `FUN_00590000`（malloc 0x4C）→ ctor `0x581810`、vtable **`0xA69110`**（`0x581873 mov [esi],0xA69110`）。"}
  - {target: 0xA69110, status: hypothesis, text: "- `TileImage` vtable `0xA69110`（PE `.rdata` 実読）: slot[0]=`0x581980`(dtor) / slot[2]=**`0x591600`**(render) / slot[3]=`0x5818D0`（型 getter = `mov eax,0x386; ret`）。"}
  - {target: 0x58EE9B, status: hypothesis, text: "- `0x58EE9B push 0xFDA` → `call 0x588BD0`（cropx）"}
  - {target: 0x58EEAB, status: hypothesis, text: "- `0x58EEAB push 0xFD9` → `call 0x588BD0`（cropy）"}
  - {target: 0x58ED64, status: hypothesis, text: "- `0x58ED64 push 0xFE7` / `0x58EE0A push 0xFE8` で **`filewidth`/`fileheight` を実行時計算**（texture の `[edx+0x4c]`(幅)/`[edx+0x50]`(高) から。`0x58ED3B`/`0x58ED75`/`0x58EDAF`/`0x58EE0F`）。"}
  - {target: 0x591600, status: hypothesis, text: "- `TileImage` render **`0x591600`**: 0x30/0x20/0xc バイトを malloc し quad を構築 → `0x590580`（node 構築）→ `0x6ff8a0`（draw）。depth は `push 0xFAB` → `0x58b2f0`、clip は `push 0xFC8`。"}
  - {target: 0xFD9, status: hypothesis, text: "- **trait id ≠ 構造体 offset**。`+0xFD9`/`+0xFDA` の固定 offset 読み手は 0 件（trait 値は getter `0x588BD0` 経由で読む）。`[確定(命令)(negative)]`"}
  - {target: 0xFDA, status: hypothesis, text: "- 同 id の別用途: `0xFDA`/`0xFD9` は MenuRoot の `screen().cropx/cropy`（safezone）にも使われる（`0x57D840`: `0x57D86F push 0xFDA` / `0x57D885 push 0xFD9`）。trait id は対象オブジェクトで意味が変わる。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `_border_thickness`=44、`user0/user1`=560/740 等は **canvas 単位**（仮想解像度は設計箱 1280×960、v596）。engine は ortho 投影（`0x57E7C0`）で実画面へ写す。"}
  - {target: 0058E870, status: hypothesis, text: "- 傍証: `FUN_0058E870` の matrix 組立（`0x58EEEC`〜`0x58EF7D`）は size 正規化の `fdiv` を含まない（pixel 空間）。`filewidth` を計算するのは `cropx/filewidth` を作るため（=正規化 UV）で、これは 1:1 前提。"}
  - {target: 0x58F1AC, status: hypothesis, text: "- 反証候補: engine が length 軸に UV 0..1 を張るなら、この限りではない（下記 未確認）。 **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: この反証候補は**棄却済み**。v755/v775 の命令実読で、engine の UV は **crop 副矩形の正規化**（`u0=cropx/filewidth`, `du=width/filewidth`、`0x58F1AC`）で、**engine が length 軸に UV `0..1` 全体を張る経路は無い**（`0x58F1AC`〜`0x58F25A`）。`0..1` になるのは `filewidth==width` のときだけ＝ **Center（`zoom=-1`）のみ**。→ 9-slice の UV は **crop 副矩形**が正（Center だけ `0..1`）。"}
  - {target: 00590420, status: hypothesis, text: "| 2 consumer | **prefab XML の 9 `<image>`**。engine の consumer は read(`FUN_00590420`) と TileImage render(`0x591600`)・crop 設定(`FUN_0058E870`) | `[確定(命令)]` |"}
  - {target: 0xFD9, status: hypothesis, text: "- **固定 offset 読み手不在**: `[reg+0xFD9]`/`[reg+0xFDA]` = 0 件。`[reg+0xFD4]` の 4 件は無関係な構造体の書き込み（`0x77B260`/`0x959560`）と stack 参照（`[esp+0xFD4]`）で、trait 値の読みではない。"}
  - {target: 0058E870, status: hypothesis, text: "- crop → UV が **1:1 か length 軸 stretch か**の最終確定。`FUN_0058E870` の matrix（`0x58EEEC`〜`0x58EF7D`）と draw 側の UV 構築（`0x58F072` 以降の texture repeat 計算）を全読すれば閉じる。"}
  - {target: 0xFCF, status: hypothesis, text: "- `<tile>`(0xFCF) の既定値（prefab は未設定）。length 軸の repeat/tile の有無に効く。"}
  - {target: 0xA69110, status: hypothesis, text: "- 先行: v273（XML タグ→typecode 全量表 / `TileImage` vt `0xA69110`）・v596（`cropx`=0xFDA / `cropy`=0xFD9・仮想解像度）・v679（wrap 規則）・v681（枠厚 44 は canvas、port は device 直書き）。"}
  - {target: 0x58F1AC, status: hypothesis, text: "| 2 | UV は **crop 副矩形の正規化**（`u0=cropx/filewidth`・`du=width/filewidth`、v も同様。`0x58F1AC`）。**テクスチャ全体の `0..1` ではない**。`filewidth`(0xFE7)/`fileheight`(0xFE8) を保持 | 現行は**全体 `0..1`**（crop 無視）→ **要修正: crop 副矩形 UV へ**。port は crop=別位置を引き伸ばしている（v755） |"}
  - {target: 0x58F1AC, status: hypothesis, text: "- **覆し（要件2 の是正・2026-12-08, v755）**: 当初の「要件2 = 長さ軸 UV `0..1` 伸縮」は**裁定文の書き方の誤り**（依頼者の誤りとして canon に残す）。正典は **UV = crop 副矩形の正規化**（`0x58F1AC`: `u0=cropx/filewidth`, `du=width/filewidth`; `filewidth=texW×(zoom/100)÷[esi+0x40]`、既定 `filewidth=texW`）。`width=800`/`filewidth=1024`→`0.781` で `0..1` にならない。→ **当初の v723 事実「差2（横伸縮）」が正**（撤回を再撤回）。争点は「UV 範囲が **crop か全体か**」で、両者とも dest は伸縮する。→ **決定: port を crop 副矩形 UV に直す＋`filewidth`/`fileheight` を保持**（好みの問題ではない）。"}
  - {target: 0xFDA, status: hypothesis, text: "- **本節の趣旨（補完）**: v723 本文は「crop 設定 = `0xFDA`/`0xFD9`、`filewidth`/`fileheight` は実行時計算」と**正しく**書いており、ラベル混同は無い。欠けていたのは**実行時計算の分母の id が trait `0xFE7`/`0xFE8`** という点。以下で id を補完する。"}
  - {target: 0xFDA, status: hypothesis, text: "- `0xFDA`/`0xFD9` を `filewidth`/`fileheight` とする読みは**誤り**（`[確定(命令)(negative)]`）。`0xFDA`/`0xFD9` は **crop 4 値の側**（`cropx`/`cropy`）。"}
  - {target: 0xFDA, status: hypothesis, text: "- crop 4 値: `cropx`=`0xFDA`（別名 `cropoffsetx`）/ `cropy`=`0xFD9`（別名 `cropoffsety`）/ `width`=`0xFCB` / `height`=`0xFCA`。"}
  - {target: 0xFE7, status: hypothesis, text: "- UV の分母: `filewidth`=**`0xFE7`** / `fileheight`=**`0xFE8`**。"}
  - {target: 0xFD2, status: hypothesis, text: "- `zoom`=`0xFD2`。"}
  - {target: 0x58F1AC, status: hypothesis, text: "- **`0x58F1AC` は命令**: `fdivp st(2),st`（= `u0=cropx/filewidth`）。関数入口ではない。実体 = `FUN_0058E870`（`0x58E870`〜`0x58FBA0`）、caller = **12 関数 / 13 箇所**、**1 呼び出し=1 区画**（区画セレクタ・9 回ループは **0 件**）→ **engine に 9-slice ロジックは無い**（v775）。"}
  - {target: 0x40, status: hypothesis, text: "- **UV の分母は素のテクスチャ幅ではない**: `filewidth = texW × (zoom/100) ÷ [esi+0x40]`（`zoom`=`0xFD2` 既定 `100.0`、`[esi+0x40]` は TileImage ctor `0x581882` で `1.0f`）→ 既定で `filewidth=texW`。`zoom<0`（center の `-1`）で `filewidth := width` になり **center のみ `0..1`**（v745 D10 事実 2 の分岐）。"}
値表: claims.tsv#39583-39608, targets.tsv

# v723 — 9-slice (generic_background) の consumer と分割規則

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
  - データ: `tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`
  - バニラ抽出品の寸法: `tmp/extracted_menus/textures_menus_genericbackground__*.png`
- 手段: `objdump_text.txt` 実読 ＋ prefab XML ＋ PNG ヘッダ（寸法）。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。
- 目的: port の `UIDrawHelper::drawGenericBackground`（`app/src/main/cpp/ui/ui_draw_helper.cpp:444` `kGenericBorder 44.0f`）が先に実装している 9-slice を、原典側の規則と照合する。

---

## 事実

### 1. border 系 trait は engine に存在しない

- `trait_names.tsv`（224 行）: `border` / `thickness` / `slice` に該当する trait 名は **0 件**。`&xbutton*;`（controller glyph トークン）は border ではない。
- `objdump_text.txt` 全体: `border` / `thickness` の文字列・参照は **0 件**（`grep -ciE "border|thickness" objdump_text.txt` = `0`）。
- `_border_thickness` は prefab XML 内の **カスタム trait**（`<rect>` が `<_border_thickness>44</_border_thickness>` で定義し、`<copy trait="_border_thickness"/>` で読む）。engine の trait 表には無い。
- → **engine に border 専用の 9-slice consumer は存在しない**。`[確定(命令)(negative)]`

### 2. consumer（9 区画は prefab XML が構成する）

- 9 区画は **`generic_background.xml` の 9 個の `<image>` 子要素**が構成する。engine は「分割」をしない（各 `<image>` を独立に描く）。
- engine 側の関与箇所:
  - `FUN_00590420` = `Tile::ReadFile(path)`（XML → 要素ツリー。v273）。
  - 画像要素 = **`TileImage`**。factory case `0x5902C3` → `FUN_00590000`（malloc 0x4C）→ ctor `0x581810`、vtable **`0xA69110`**（`0x581873 mov [esi],0xA69110`）。
  - `TileImage` vtable `0xA69110`（PE `.rdata` 実読）: slot[0]=`0x581980`(dtor) / slot[2]=**`0x591600`**(render) / slot[3]=`0x5818D0`（型 getter = `mov eax,0x386; ret`）。
  - **crop/file 設定 consumer = `FUN_0058E870`**（Tile の更新系）:
    - `0x58EE9B push 0xFDA` → `call 0x588BD0`（cropx）
    - `0x58EEAB push 0xFD9` → `call 0x588BD0`（cropy）
    - `0x58ED64 push 0xFE7` / `0x58EE0A push 0xFE8` で **`filewidth`/`fileheight` を実行時計算**（texture の `[edx+0x4c]`(幅)/`[edx+0x50]`(高) から。`0x58ED3B`/`0x58ED75`/`0x58EDAF`/`0x58EE0F`）。
  - `TileImage` render **`0x591600`**: 0x30/0x20/0xc バイトを malloc し quad を構築 → `0x590580`（node 構築）→ `0x6ff8a0`（draw）。depth は `push 0xFAB` → `0x58b2f0`、clip は `push 0xFC8`。
- **trait id ≠ 構造体 offset**。`+0xFD9`/`+0xFDA` の固定 offset 読み手は 0 件（trait 値は getter `0x588BD0` 経由で読む）。`[確定(命令)(negative)]`
- 同 id の別用途: `0xFDA`/`0xFD9` は MenuRoot の `screen().cropx/cropy`（safezone）にも使われる（`0x57D840`: `0x57D86F push 0xFDA` / `0x57D885 push 0xFD9`）。trait id は対象オブジェクトで意味が変わる。`[確定(命令)]`

### 3. 分割規則（prefab の正典）

`_border_thickness`=44、`_tile_size`=1 → `_rounded_width`=ceil(user0/1)×1=user0、`_rounded_height`=user1。内側矩形は `[0,W]×[0,H]`、border は外側 `[-44, W+44]×[-44, H+44]`。

| 要素（XML 子順） | 画像 | cropx | cropy | x | y | w | h |
|---|---|---|---|---|---|---|---|
| Background_TopLeft | edge_corners.dds | 0 | 0 | −44 | −44 | 44 | 44 |
| Background_Top | edge_horizontal.dds | 0 | 0 | 0 | −44 | W | 44 |
| Background_TopRight | edge_corners.dds | 64 | 0 | W | −44 | 44 | 44 |
| Background_LeftCenter | edge_vertical.dds | 0 | 0 | −44 | 0 | 44 | H |
| Background_Center | center_background.dds | – | – | 0 | 0 | W | H |
| Background_RightCenter | edge_vertical.dds | 64 | 0 | W | 0 | 44 | H |
| Background_BottomLeft | edge_corners.dds | 0 | 64 | −44 | H | 44 | 44 |
| Background_Bottom | edge_horizontal.dds | 0 | 64 | 0 | H | W | 44 |
| Background_BottomRight | edge_corners.dds | 64 | 64 | W | H | 44 | 44 |

- 辺（Top/Bottom）の w=W は `_rounded_width`、h=44 は `_border_thickness`。辺（Left/Right）の h=H、w=44。
- 角は 44×44。crop は 64 px グリッド（`edge_corners.dds`=128×128 / `edge_horizontal.dds`=1024×128 / `edge_vertical.dds`=128×1024）。
- `Background_Center` のみ `<zoom>−1</zoom>`（1 px 内縮＝seam 回避）と `<depth>2</depth>` を持つ。他は zoom/depth 未指定（0）。
- `[確定(XML)]`

### 4. rect が 2×border より小さい場合

- prefab は角を 4 隅（(0,0)/(W,0)/(0,H)/(W,H)）に 44 で置き、辺は W/H の全長にする。**縮小・クランプは無い**。矩形が 88 px 未満だと角同士・角と辺が**重なる（はみ出す）**。XML 順（TL→T→TR→…）で後の要素が先を上書きする。
- engine 側にも clamp 命令は無い（`FUN_0058E870` の crop 経路に min/max クランプ無し）。`[確定(命令)]`

### 5. border 値は canvas（スケール乗算あり）

- `_border_thickness`=44、`user0/user1`=560/740 等は **canvas 単位**（仮想解像度は設計箱 1280×960、v596）。engine は ortho 投影（`0x57E7C0`）で実画面へ写す。
- → 44 は device px ではない。device では `44 × (実H/仮想H)` 相当にスケールする。`[確定(命令)]`

### 6. 上下左右は単一値

- `_border_thickness` は **1 値**（上下左右共通）。per-side 変種は無い。`_tile_size`（=1）は繰り返し長で、厚みとは別物。`[確定(XML)]`

### 7. crop → UV の伸縮

- `cropx`/`cropy` は**ソース画素 offset**。`filewidth`/`fileheight` は実行時計算（**正規化 UV にのみ必要**）。
- → source の `width×height` px 副矩形を `(cropx,cropy)` から取り、declared の矩形へ **1:1（伸縮なし）**で貼る、が最有力。`[部分確定]`
  - 傍証: `FUN_0058E870` の matrix 組立（`0x58EEEC`〜`0x58EF7D`）は size 正規化の `fdiv` を含まない（pixel 空間）。`filewidth` を計算するのは `cropx/filewidth` を作るため（=正規化 UV）で、これは 1:1 前提。
  - 反証候補: engine が length 軸に UV 0..1 を張るなら、この限りではない（下記 未確認）。 **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: この反証候補は**棄却済み**。v755/v775 の命令実読で、engine の UV は **crop 副矩形の正規化**（`u0=cropx/filewidth`, `du=width/filewidth`、`0x58F1AC`）で、**engine が length 軸に UV `0..1` 全体を張る経路は無い**（`0x58F1AC`〜`0x58F25A`）。`0..1` になるのは `filewidth==width` のときだけ＝ **Center（`zoom=-1`）のみ**。→ 9-slice の UV は **crop 副矩形**が正（Center だけ `0..1`）。

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 border trait のヒット | **0 件**（trait 表・exe とも） | `[確定(命令)(negative)]` |
| 2 consumer | **prefab XML の 9 `<image>`**。engine の consumer は read(`FUN_00590420`) と TileImage render(`0x591600`)・crop 設定(`FUN_0058E870`) | `[確定(命令)]` |
| 3 分割規則 | 上表（角 44、辺 W/H×44、crop 64 グリッド、center のみ zoom−1/depth2） | `[確定(XML)]` |
| 4 小矩形 | clamp 無し。**はみ出し／重なり** | `[確定(命令)]` |
| 5 スケール | canvas 単位 → ortho で device へ **scale あり** | `[確定(命令)]` |
| 6 単一/個別 | **単一値** | `[確定(XML)]` |
| 7 伸縮 | 幅×高 px 副矩形を 1:1。伸縮なし（最有力） | `[部分確定]` |

### port との差分（`kGenericBorder 44.0f`）

- **一致**: `kGenericBorder 44.0f` = `_border_thickness` 44。border が内側矩形の外側（`x-solid` / `x+w`）に来る点も prefab と一致（prefab `x = 0 − me().width = −44`）。
- **差1（影）**: port は bottom/right を `bottomSpan=44×52/45`・`rightSpan=44×51/45`（≈50.8 / 49.9）で描き shadow を含む。prefab の bottom/right 辺の h/w = **44**（`_border_thickness`）。→ **port の方が 6〜7 px 厚い**。`[部分確定]`
- **差2（横伸縮）**: port は辺の長さ軸に UV `0..1`（1024 px 全幅を w へ伸縮）。prefab が 1:1（上記 7）なら、port は `1024→w` に squeeze している（w=560 なら約 0.55 倍）。`[部分確定]`
- **差3（center）**: port の center は zoom 無し。prefab は `zoom=−1`（1 px 内縮）。`[確定(XML)]`
- **差4（順序）**: port は center を最初に描く。prefab の子順は `TL,T,TR,LeftCenter,Center,RightCenter,BL,B,BR`（center が 5 番目）。重なり部（小矩形時）で差が出る。`[確定(XML)]`

---

## 陰性対照

- **border trait 不在**: `.text` 全体 grep（`border`/`thickness`）= 0 件、`trait_names.tsv` 224 行にも border/thickness/slice 無し。両面で 0。
- **固定 offset 読み手不在**: `[reg+0xFD9]`/`[reg+0xFDA]` = 0 件。`[reg+0xFD4]` の 4 件は無関係な構造体の書き込み（`0x77B260`/`0x959560`）と stack 参照（`[esp+0xFD4]`）で、trait 値の読みではない。
- **幾何一致**: prefab `x = 0 − me().width = −44` と port `x − solid` が一致。border が rect の外側に出る点で両者一致。

---

## 未確認

- crop → UV が **1:1 か length 軸 stretch か**の最終確定。`FUN_0058E870` の matrix（`0x58EEEC`〜`0x58EF7D`）と draw 側の UV 構築（`0x58F072` 以降の texture repeat 計算）を全読すれば閉じる。
- `<tile>`(0xFCF) の既定値（prefab は未設定）。length 軸の repeat/tile の有無に効く。
- DDS `edge_*` の shadow 画素幅（port `52`/`51` の根拠。`kGenericBottomAxis=52` 等は port 側の実測）。

---

## 来歴

- 台帳で **v723 が未割当**（レーン割当が v722 → v725 と飛び、v723 を誰も取っていない）だったため本便で採番。
- 先行: v273（XML タグ→typecode 全量表 / `TileImage` vt `0xA69110`）・v596（`cropx`=0xFDA / `cropy`=0xFD9・仮想解像度）・v679（wrap 規則）・v681（枠厚 44 は canvas、port は device 直書き）。
- 結論: **9-slice は engine ロジックではなく prefab データ**。engine は各 `<image>` を汎用に描くだけ。port の `kGenericBorder 44` は `_border_thickness` と一致するが、影 span・長さ軸 UV・center の zoom・描画順で差がある。

---

## canon 追記（9-slice 節）— port 要件（2026-12-08 裁定）

**方針**: port は **engine 側で 9-slice を組む構造を維持**し、数値と規則を原作へ合わせる。prefab 駆動へ作り替えない（Part B と衝突するため、いまは構造を変えない）。

| # | port 要件 | 現行 port の状態 |
|---|---|---|
| 1 | bottom/right の span は **52 / 51**（一律 44 にしない） | `kGenericBottomAxis=52`/`kGenericRightAxis=51` を保持。実効 span=`44×52/45≈50.8`/`44×51/45≈49.9`。目安 52/51 との差（約 6〜7 px）を詰める |
| 2 | UV は **crop 副矩形の正規化**（`u0=cropx/filewidth`・`du=width/filewidth`、v も同様。`0x58F1AC`）。**テクスチャ全体の `0..1` ではない**。`filewidth`(0xFE7)/`fileheight`(0xFE8) を保持 | 現行は**全体 `0..1`**（crop 無視）→ **要修正: crop 副矩形 UV へ**。port は crop=別位置を引き伸ばしている（v755） |
| 3 | center に **`zoom−1` と `depth2`** を適用 | 現行 **無し** → 追加 |
| 4 | center の描画順（**center を先に描く**） | 現行 `slice[0]=center` を最初に描く → **一致（維持）** |
| 5 | **clamp しない**（小矩形でははみ出す） | 現行 clamp 無し → **一致（維持）** |
| 6 | **構造差の明記**: 原作=XML の 9 分割 / port=engine 実装。**数値合わせで近似**している | 明記済み（下記） |

- 要件 1 の補足: prefab `_border_thickness`=44 を基準に、bottom/right は DDS の bevel+shadow 実寸 **52 / 51** を使う（一律 44 では約 6〜7 px の差）。
- **覆し（要件2 の是正・2026-12-08, v755）**: 当初の「要件2 = 長さ軸 UV `0..1` 伸縮」は**裁定文の書き方の誤り**（依頼者の誤りとして canon に残す）。正典は **UV = crop 副矩形の正規化**（`0x58F1AC`: `u0=cropx/filewidth`, `du=width/filewidth`; `filewidth=texW×(zoom/100)÷[esi+0x40]`、既定 `filewidth=texW`）。`width=800`/`filewidth=1024`→`0.781` で `0..1` にならない。→ **当初の v723 事実「差2（横伸縮）」が正**（撤回を再撤回）。争点は「UV 範囲が **crop か全体か**」で、両者とも dest は伸縮する。→ **決定: port を crop 副矩形 UV に直す＋`filewidth`/`fileheight` を保持**（好みの問題ではない）。
- **差4（順序）は撤回のまま**（center 先描きが正しく、port 側が正しい）。差1 は要件 1 の数値（52/51）に、差3 は要件 3（center zoom）に吸収。
- 要件 2 の伸縮の実体は v755 で `[確定(命令)]`。

---

## 追記（2026-12-09）— trait id の補完（filewidth/fileheight の id と UV 分母）`[確定(命令)]`

- **本節の趣旨（補完）**: v723 本文は「crop 設定 = `0xFDA`/`0xFD9`、`filewidth`/`fileheight` は実行時計算」と**正しく**書いており、ラベル混同は無い。欠けていたのは**実行時計算の分母の id が trait `0xFE7`/`0xFE8`** という点。以下で id を補完する。
- `0xFDA`/`0xFD9` を `filewidth`/`fileheight` とする読みは**誤り**（`[確定(命令)(negative)]`）。`0xFDA`/`0xFD9` は **crop 4 値の側**（`cropx`/`cropy`）。
- **正の対応**:
  - crop 4 値: `cropx`=`0xFDA`（別名 `cropoffsetx`）/ `cropy`=`0xFD9`（別名 `cropoffsety`）/ `width`=`0xFCB` / `height`=`0xFCA`。
  - UV の分母: `filewidth`=**`0xFE7`** / `fileheight`=**`0xFE8`**。
  - `zoom`=`0xFD2`。
- **`0x58F1AC` は命令**: `fdivp st(2),st`（= `u0=cropx/filewidth`）。関数入口ではない。実体 = `FUN_0058E870`（`0x58E870`〜`0x58FBA0`）、caller = **12 関数 / 13 箇所**、**1 呼び出し=1 区画**（区画セレクタ・9 回ループは **0 件**）→ **engine に 9-slice ロジックは無い**（v775）。
- **UV の分母は素のテクスチャ幅ではない**: `filewidth = texW × (zoom/100) ÷ [esi+0x40]`（`zoom`=`0xFD2` 既定 `100.0`、`[esi+0x40]` は TileImage ctor `0x581882` で `1.0f`）→ 既定で `filewidth=texW`。`zoom<0`（center の `-1`）で `filewidth := width` になり **center のみ `0..1`**（v745 D10 事実 2 の分岐）。
- **構造差の明記**: 原作 = prefab XML の 9 `<image>` を engine が汎用描画（分割ロジックなし）。port = engine が 9 区画の crop を合成する（D10 はこの構造差を前提に数値を合わせる近似）。
