id: v782
title: v782 NIF scan の残差 6 件（walk 8032 / scan 8026）の原因特定
claim: 判定語彙: [確定(アドレス)] / [確定(ソース)] / [部分確定] / [推測] / [未確定]。アドレスは 6 桁小文字。
status: confirmed
kind: 確定
targets: 0x694E0000, 0x04000002, 0x621, 0x0303000D, 0x04020100, 0x05000001, 0x0A000108, 0x14000003, 0x0A000102, 0x1b7, 0x629
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x694E0000, status: hypothesis, text: "- 失敗理由は 6 件すべて同一: `Num Block Types`（`u16`、v776_negctl.py:52）を読んだ直後、先頭型名の長さ `u32`（v776_negctl.py:57）が `> 200` になり `None`（v776_negctl.py:59）。読んだ値は 6 件とも `1766719488` = `0x694E0000`（LE バイト `00 00 4E 69` = `\\x00\\x00Ni`）。"}
  - {target: 0x04000002, status: hypothesis, text: "| `meshes/marker_arrow.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |"}
  - {target: 0x04000002, status: hypothesis, text: "| `meshes/marker_divine.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |"}
  - {target: 0x04020100, status: hypothesis, text: "| `meshes/marker_map.nif` | `0x04020100` (4.2.1.0) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |"}
  - {target: 0x0303000D, status: hypothesis, text: "| `meshes/marker_radius.nif` | `0x0303000D` (3.3.0.13) | 0 | `0x33` | `typlen-too-big[0]` | `0x694E0000` |"}
  - {target: 0x04000002, status: hypothesis, text: "| `meshes/marker_temple.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |"}
  - {target: 0x04000002, status: hypothesis, text: "| `meshes/marker_travel.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |"}
  - {target: 00000020, status: hypothesis, text: "00000020: 342e 302e 302e 320a 0200 0004 0500 0000  4.0.0.2........."}
  - {target: 00000030, status: hypothesis, text: "00000030: 0600 0000 4e69 4e6f 6465 0c00 0000 6d61  ....NiNode....ma"}
  - {target: 00000040, status: hypothesis, text: "00000040: 726b 6572 5f61 7272 6f77 ffff ffff ffff  rker_arrow......"}
  - {target: 0x27, status: hypothesis, text: "| `0x27` | `0a` | magic 行の終端 |"}
  - {target: 0x28, status: hypothesis, text: "| `0x28-0x2b` | `02 00 00 04` | version `0x04000002` |"}
  - {target: 0x2c, status: hypothesis, text: "| `0x2c-0x2f` | `05 00 00 00` | Num Blocks = 5 |"}
  - {target: 0x30, status: hypothesis, text: "| `0x30-0x33` | `06 00 00 00` | ブロック 0 のインライン型名長 = 6 |"}
  - {target: 0x34, status: hypothesis, text: "| `0x34-0x39` | `4e 69 4e 6f 64 65` | `NiNode` |"}
  - {target: 0x3a, status: hypothesis, text: "| `0x3a-0x3d` | `0c 00 00 00` | ブロック 0 のオブジェクト名長 = 12 |"}
  - {target: 0x3e, status: hypothesis, text: "| `0x3e-...` | `6d 61 72 6b 65 72 5f 61 72 72 6f 77` | `marker_arrow` |"}
  - {target: 0x30, status: hypothesis, text: "- scan は `off += 4`（v776_negctl.py:40、`Num Blocks` ちょうど）の後、`off=0x30` で `u16` を読む（v776_negctl.py:52）。`0x30` は本来「ブロック 0 のインライン型名長 `u32`」の先頭で、その下位 2 バイト `06 00` を `Num Block Types = 6` と誤読する。続いて `0x32` で型名長 `u32` を読むと `00 00 4E 69`（= `0x694E0000`、本来の型名長の残り 2 バイト + `Ni`）を読み、`> 200` で `None`（v776_negctl.py:59）。"}
  - {target: 0x31, status: hypothesis, text: "- `marker_radius.nif`（3.3.0.13）は magic が 1 バイト長く（`3.3.0.13` = 8 文字）、`u16` を `0x31`・`u32` を `0x33` で読む（型名 `NiTriShape` 長 10 = `0a 00`）。u32 値 `0x694E0000` が 6 件で同一なのは、ブロック 0 の型名が `NiNode` / `NiTriShape` と `Ni` で始まるため（下位 2 バイトが `4E 69` で共通）。"}
  - {target: 0x14000003, status: hypothesis, text: "| 5.0.0.1 以上の分岐 | `header.rs:138-163`（`legacy_net_immerse` で 10.0.1.x と Gamebryo を分岐。10.0.1.2 のみ BS Header、Gamebryo は endian/user/BS Header/文字列） | v776_negctl.py:35-51（数値しきい値 `>= 0x14000003` endian、`>= 0x0A000108` user、`has_bs_header` で BS Header を近似） |"}
  - {target: 0x14000003, status: hypothesis, text: "- 質問の `header.rs:138-163` について: これは 5.0.0.1 以上の分岐であり、5.0.0.1 未満はその手前の `header.rs:128-136` で早期 return する。scan はその `header.rs:128-136` 相当を持つか? → **持たない**。scan の `if ver >= 0x14000003` / `if ver >= 0x0A000108` は `header.rs:138-163` の 5.0.0.1 以上側の一部を近似しているだけで、pre-5.0.0.1 経路（`has_block_type_table=false`）が無い。よって scan は型名表前提であり、6 件はここで落ちる。"}
  - {target: 0x0303000D, status: hypothesis, text: "- すべて `meshes/marker_*.nif`（配置マーカー）で、**版が 5.0.0.1 未満**（`0x0303000D` / `0x04000002` / `0x04020100`。すべて `< 0x05000001`）。"}
  - {target: 0x0A000102, status: hypothesis, text: "- **BS ストリームヘッダを持たない**（`has_bs_header(ver,user)` は 6 件とも偽。版が `0x0A000102` 未満）。"}
  - {target: 0x04000002, status: hypothesis, text: "version         = 0x04000002"}
  - {target: 0x30, status: hypothesis, text: "block 0: [0x30, 0xac) len=124"}
  - {target: 0x1b7, status: hypothesis, text: "block 4: [0x1b7, 0x621) len=1130"}
  - {target: 0x621, status: hypothesis, text: "- trailer 着地の算術: 最終ブロック end `0x621` + trailer（`value_count u32` + 値 1×4 = 8 B）= `0x629` = 1577 = `marker_arrow.nif` の実サイズ `1577`（`stat -c%s`）。`walk.rs:270`（`pos == len`）で `walked=true`。"}
  - {target: 0x32, status: hypothesis, text: "- `[確定(アドレス)]` **1 のファイル名と位置**: `meshes/marker_arrow.nif` `0x32` / `marker_divine.nif` `0x32` / `marker_map.nif` `0x32` / `marker_radius.nif` `0x33` / `marker_temple.nif` `0x32` / `marker_travel.nif` `0x32`。すべて先頭型名長 `u32` の誤読（`0x694E0000`）。v776 の「pre-5.0.0.1 marker」を実測で確定。"}
  - {target: 0x621, status: hypothesis, text: "- `[確定(アドレス)]` **4 の切り分け**: **scan 固有の制約**。walk は 6/6 で `walked=true` かつ trailer がちょうど EOF に着地（`marker_arrow` で `0x621`+8 = 1577 = 実サイズ）。`lib.rs:324-334` の best-effort は失敗時の話で、6 件は成功している。**walk は壊れていない → 深刻度は上げない。**"}
  - {target: 0x28, status: hypothesis, text: "- **計器が生きた計器であること** `[確定(アドレス)]`: 計装 scan（`/tmp/opencode/v782_scan_gap.py`）は `None` に至る最初のステップを返す。壊れた入力を能動的に検出する（例: `marker_arrow.nif` を `0x28` B に切詰 = `short-buffer`、`0x20` B = `magic`）ため、`0/6` は「緑固定の計器」ではない。"}
  - {target: 0x05000001, status: hypothesis, text: "- **6 件は破損でなく形式差** `[確定(アドレス)]`: 同じ scan に pre-5.0.0.1 分岐（`version < 0x05000001` で `num_objects` のみ読む、`header.rs:128-136` 相当）を足した走査（`/tmp/opencode/v782_negctl.py`）→"}
  - {target: 0x28, status: hypothesis, text: "- **分岐は無条件受理ではない** `[確定(アドレス)]`: 同分岐で `marker_arrow.nif` を `0x28` B / `0x20` B に切詰 → どちらも失敗、`notnif`（magic 後に `num_objects=0`）→ 失敗、無改変 `marker_arrow.nif` → `ver=0x04000002 num=5` で成功。壊れた入力で落ちる。"}
値表: claims.tsv#43141-43172, targets.tsv

# v782 NIF scan の残差 6 件（walk 8032 / scan 8026）の原因特定

判定語彙: `[確定(アドレス)]` / `[確定(ソース)]` / `[部分確定]` / `[推測]` / `[未確定]`。アドレスは 6 桁小文字。
目的: v776（`tmp/re/v776_bsstreamheader.md`）で walk 8032/8032・scan 8026/8032 と出た差 6 の原因を実測で確定し、`#236` を walk の緑だけで閉じないための材料にする。
`app/` と `rust/` は読むだけ。commit なし（メインが代行）。

## 事実

### 1. scan で落ちる 6 件（ファイル名と落ちた位置）`[確定(アドレス)]`

- scan は v776 のヘッダ走査スクリプト `/tmp/opencode/v776_negctl.py`（`skip_bs=True` 側）。これを計装した `/tmp/opencode/v782_scan_gap.py` で、`return None` に至る最初のステップとオフセットを記録した。
- 失敗理由は 6 件すべて同一: `Num Block Types`（`u16`、v776_negctl.py:52）を読んだ直後、先頭型名の長さ `u32`（v776_negctl.py:57）が `> 200` になり `None`（v776_negctl.py:59）。読んだ値は 6 件とも `1766719488` = `0x694E0000`（LE バイト `00 00 4E 69` = `\x00\x00Ni`）。
- 走査ログ（原文、`skip_bs=True: files=8026 unparsed=6 total=8032`）:

| ファイル | version | user | 落ちた位置 | 失敗 | 読んだ u32 |
|---|---|---|---|---|---|
| `meshes/marker_arrow.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |
| `meshes/marker_divine.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |
| `meshes/marker_map.nif` | `0x04020100` (4.2.1.0) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |
| `meshes/marker_radius.nif` | `0x0303000D` (3.3.0.13) | 0 | `0x33` | `typlen-too-big[0]` | `0x694E0000` |
| `meshes/marker_temple.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |
| `meshes/marker_travel.nif` | `0x04000002` (4.0.0.2) | 0 | `0x32` | `typlen-too-big[0]` | `0x694E0000` |

- 「落ちた位置」= 先頭型名の長さ `u32` を読んだオフセット。「どこで誤読したか」= その 2 バイト手前で `u16`（`Num Block Types`）を読んだ点。
- 版の内訳: `4.0.0.2`×4 / `4.2.1.0`×1 / `3.3.0.13`×1。v776 §3 の版ヒストグラム末尾 6 件と一致。

### 2. バイト一次資料（誤読の機序）`[確定(アドレス)]`

- `marker_arrow.nif` 先頭（`xxd -l 96`）:

```
00000020: 342e 302e 302e 320a 0200 0004 0500 0000  4.0.0.2.........
00000030: 0600 0000 4e69 4e6f 6465 0c00 0000 6d61  ....NiNode....ma
00000040: 726b 6572 5f61 7272 6f77 ffff ffff ffff  rker_arrow......
```

| off | バイト | 解釈 |
|---|---|---|
| `0x27` | `0a` | magic 行の終端 |
| `0x28-0x2b` | `02 00 00 04` | version `0x04000002` |
| `0x2c-0x2f` | `05 00 00 00` | Num Blocks = 5 |
| `0x30-0x33` | `06 00 00 00` | ブロック 0 のインライン型名長 = 6 |
| `0x34-0x39` | `4e 69 4e 6f 64 65` | `NiNode` |
| `0x3a-0x3d` | `0c 00 00 00` | ブロック 0 のオブジェクト名長 = 12 |
| `0x3e-...` | `6d 61 72 6b 65 72 5f 61 72 72 6f 77` | `marker_arrow` |

- scan は `off += 4`（v776_negctl.py:40、`Num Blocks` ちょうど）の後、`off=0x30` で `u16` を読む（v776_negctl.py:52）。`0x30` は本来「ブロック 0 のインライン型名長 `u32`」の先頭で、その下位 2 バイト `06 00` を `Num Block Types = 6` と誤読する。続いて `0x32` で型名長 `u32` を読むと `00 00 4E 69`（= `0x694E0000`、本来の型名長の残り 2 バイト + `Ni`）を読み、`> 200` で `None`（v776_negctl.py:59）。
- `marker_radius.nif`（3.3.0.13）は magic が 1 バイト長く（`3.3.0.13` = 8 文字）、`u16` を `0x31`・`u32` を `0x33` で読む（型名 `NiTriShape` 長 10 = `0a 00`）。u32 値 `0x694E0000` が 6 件で同一なのは、ブロック 0 の型名が `NiNode` / `NiTriShape` と `Ni` で始まるため（下位 2 バイトが `4E 69` で共通）。

### 3. scan と walk の読み方の差（`rust/` 行番号）`[確定(ソース)]`

- **本質差は 1 点**: 5.0.0.1 未満では型名表が無く、各ブロック本体が自分の型名をインラインで持つ。`rust` はこの分岐を持ち、scan は持たない。

| 項目 | rust 実装 | scan（v776_negctl.py） |
|---|---|---|
| 5.0.0.1 未満の分岐 | `header.rs:128-136`（`version < VERSION_5_0_0_1` で `has_block_type_table=false`・`num_objects` のみ・即 return） | **無い**（v776_negctl.py:40 の後、無条件に型名表を読む = 型名表前提） |
| 5.0.0.1 以上の分岐 | `header.rs:138-163`（`legacy_net_immerse` で 10.0.1.x と Gamebryo を分岐。10.0.1.2 のみ BS Header、Gamebryo は endian/user/BS Header/文字列） | v776_negctl.py:35-51（数値しきい値 `>= 0x14000003` endian、`>= 0x0A000108` user、`has_bs_header` で BS Header を近似） |
| 型名表 | `header.rs:165-189`（`num_block_types` `u16` + 文字列 + index 配列） | v776_negctl.py:52-60（同じ。ただし 5.0.0.1 未満でも常に読む） |
| ブロック本体の型名 | `walk.rs:171-194`。`!has_block_type_table` のとき各ブロック先頭の型名を `self.r.string()`（`reader.rs:195-214`、`u32` 長 + 本体）で読む（`walk.rs:177`）。表をブロックから再構築（`walk.rs:185-193`） | scan はブロック本体を一切読まない（ヘッダと型名表のみ） |
| 着地検証 | `walk.rs:224-231` + `walk.rs:258-291`（trailer 消費後に `pos == len` = ちょうど EOF で `walked=true`。`walk.rs:270`） | 無し |

- 質問の `header.rs:138-163` について: これは 5.0.0.1 以上の分岐であり、5.0.0.1 未満はその手前の `header.rs:128-136` で早期 return する。scan はその `header.rs:128-136` 相当を持つか? → **持たない**。scan の `if ver >= 0x14000003` / `if ver >= 0x0A000108` は `header.rs:138-163` の 5.0.0.1 以上側の一部を近似しているだけで、pre-5.0.0.1 経路（`has_block_type_table=false`）が無い。よって scan は型名表前提であり、6 件はここで落ちる。

### 4. 6 件に共通する特徴 `[確定(アドレス)]`

- すべて `meshes/marker_*.nif`（配置マーカー）で、**版が 5.0.0.1 未満**（`0x0303000D` / `0x04000002` / `0x04020100`。すべて `< 0x05000001`）。
- **型名表を持たない**（`has_block_type_table=false` 相当）。ヘッダは magic 行 + `version u32` + `num_objects u32` のみで、`Num Block Types` フィールドが存在しない。
- ブロック 0 が**インライン型名**で始まる（`marker_arrow`/`divine`/`map`/`temple`/`travel` = `NiNode`、`marker_radius` = `NiTriShape`）。
- **BS ストリームヘッダを持たない**（`has_bs_header(ver,user)` は 6 件とも偽。版が `0x0A000102` 未満）。
- ファイルは最大 4148 B（`marker_divine.nif`）。scan は先頭 8192 B のみ読む（v776_negctl.py:26）ため、切り詰めは原因ではない。
- 期の帰属 `[部分確定]`: NIF 3.3.0.13 / 4.0.0.2 / 4.2.1.0 は Morrowind 期の形式域（Oblivion は 10.x / 20.x）。版は実測、Morrowind 期という帰属は版域からの推定。**Oblivion 期の資産ではなく、優先度は低い**。

### 5. walk が通る理由と、walk でも壊れていない実測 `[確定(アドレス)]`

- walk が通る理由: `rust` は 5.0.0.1 未満で型名表を読まず（`header.rs:128-136`）、walk が各ブロック先頭の**インライン型名**を読んで表を再構築する（`walk.rs:164-194`、`walk.rs:177` の `self.r.string()`）。scan にこの経路が無いため差が出る。
- **1 件で実測**（`marker_arrow.nif`、`4.0.0.2`）。`nif-core` 直結の詳細プローブ `/tmp/opencode/v782_walkdump`（`header.rs`/`walk.rs` の値をそのまま出力）:

```
magic           = "NetImmerse File Format, Version 4.0.0.2"
version         = 0x04000002
has_type_table  = false
num_objects     = 5
block_count     = 5
parse_from_data = Ok(())
walked          = true
walk_error      = ""
trailer_count   = 1
block0 name     = Some("marker_arrow")
type names      = ["NiNode", "NiZBufferProperty", "NiTriShape", "NiMaterialProperty", "NiTriShapeData"]
  block 0: [0x30, 0xac) len=124
  block 4: [0x1b7, 0x621) len=1130
```

- 構造が読めている（型名 5 種をインラインから再構築、ブロック 0 名 `marker_arrow`、各ブロックの byte 範囲）。
- trailer 着地の算術: 最終ブロック end `0x621` + trailer（`value_count u32` + 値 1×4 = 8 B）= `0x629` = 1577 = `marker_arrow.nif` の実サイズ `1577`（`stat -c%s`）。`walk.rs:270`（`pos == len`）で `walked=true`。
- 残り 5 件も `walked=true` / `walk_error=""` / `parse_from_data=Ok(())`（`marker_map` 13 ブロック、`marker_radius` 3、`marker_divine`/`marker_temple` 9、`marker_travel` 5）。`/tmp/opencode/v776_walkprobe` でも 6 件は `total=6 walked=6 walk_fail=0 header_fail=0`。
- **walk 経路は 6 件で壊れていない**。したがって深刻度は上げない（walk の成功は best-effort の緑ではない）。

### 6. walk 結果の扱い（`lib.rs`、best-effort の確認）`[確定(ソース)]`

- `lib.rs:324-334`: walk の結果は **best effort**（失敗しても file は使用可能、ブロック固定のリーダーが無効になるだけ）。`walked` は「全ブロック計測 + trailer がちょうど EOF に着地」でのみ真（`walk.rs:213-222`、`walk.rs:270`）。
- `lib.rs:618-620` `are_blocks_walked()` = `self.walk.walked`。`lib.rs:665-667` `walk_error()`。walk 成功は end-of-file アンカー付きで判定される。
- `lib.rs:340-344`: `walked` のときだけ geometry デコードが走る。6 件は `walked=true` なのでデコード段にも進む（ただし marker は geometry 無しでも正当に空）。

## 判定

- `[確定(アドレス)]` **1 のファイル名と位置**: `meshes/marker_arrow.nif` `0x32` / `marker_divine.nif` `0x32` / `marker_map.nif` `0x32` / `marker_radius.nif` `0x33` / `marker_temple.nif` `0x32` / `marker_travel.nif` `0x32`。すべて先頭型名長 `u32` の誤読（`0x694E0000`）。v776 の「pre-5.0.0.1 marker」を実測で確定。
- `[確定(ソース)]` **2 の差分点**: 5.0.0.1 未満の分岐 `header.rs:128-136` を scan が持たない。scan は `header.rs:138-163`（5.0.0.1 以上）側の数値しきい値のみ近似し、型名表前提で無条件に読む（v776_negctl.py:52-60）。walk は `walk.rs:164-194` の `!has_block_type_table` 経路でインライン型名を読む。
- `[確定(アドレス)]` **3 の共通特徴**: 版 < 5.0.0.1（`4.0.0.2`×4 / `4.2.1.0`×1 / `3.3.0.13`×1）、型名表なし、ブロック 0 がインライン型名、BS ヘッダなし。**Morrowind 期の形式差**（`[部分確定]`）であり、優先度は低い。
- `[確定(アドレス)]` **4 の切り分け**: **scan 固有の制約**。walk は 6/6 で `walked=true` かつ trailer がちょうど EOF に着地（`marker_arrow` で `0x621`+8 = 1577 = 実サイズ）。`lib.rs:324-334` の best-effort は失敗時の話で、6 件は成功している。**walk は壊れていない → 深刻度は上げない。**
- `[確定(アドレス)]` **5 の修正要否（1 行）**: scan は診断器（ヘッダと型名表のみ、本体は walk が担う）であり、6 件は**破損ではなく形式差**だから、**scan を 8032 に合わせたい場合のみ `header.rs:128-136` 相当の分岐 1 つを足せばよい**（本体のインライン型名解釈は不要）。本体コード（`rust`）は既に pre-5.0.0.1 経路を持ち、**修正不要**。
- `[確定(アドレス)]` **対応方針（2 択）**:
  - (a) scan に**インライン型名経路**を足す（ヘッダで `has_block_type_table=false` を立て、各ブロックのインライン型名まで読む）。
  - (b) **6 件は walk 固定で通す**（scan は型名表前提のまま。walk が本体を検証済み。scan を 8032 にしたいなら最小の pre-5.0.0.1 分岐のみ追加）。
- `[確定(アドレス)]` **推奨: (b)**。理由 1 行: scan はヘッダ/型名表の診断器で本体は walk が担い、6 件は Morrowind 期の形式差。`header.rs:128-136` 相当の分岐 1 つで数は合い、(a) の本体ブロック解釈は 8026 件に不要な追加になる。

## 陰性対照

- **計器が生きた計器であること** `[確定(アドレス)]`: 計装 scan（`/tmp/opencode/v782_scan_gap.py`）は `None` に至る最初のステップを返す。壊れた入力を能動的に検出する（例: `marker_arrow.nif` を `0x28` B に切詰 = `short-buffer`、`0x20` B = `magic`）ため、`0/6` は「緑固定の計器」ではない。
- **6 件は破損でなく形式差** `[確定(アドレス)]`: 同じ scan に pre-5.0.0.1 分岐（`version < 0x05000001` で `num_objects` のみ読む、`header.rs:128-136` 相当）を足した走査（`/tmp/opencode/v782_negctl.py`）→

  | 走査 | files | unparsed | total |
  |---|---:|---:|---:|
  | scan（baseline） | 8026 | 6 | 8032 |
  | scan + pre5.0.0.1 分岐 | 8032 | 0 | 8032 |

  分岐 1 つで 6 → 0 に反転。**欠落は scan の経路であって、ファイルは壊れていない。**
- **分岐は無条件受理ではない** `[確定(アドレス)]`: 同分岐で `marker_arrow.nif` を `0x28` B / `0x20` B に切詰 → どちらも失敗、`notnif`（magic 後に `num_objects=0`）→ 失敗、無改変 `marker_arrow.nif` → `ver=0x04000002 num=5` で成功。壊れた入力で落ちる。
- **walk 側の陰性は v776 §陰性** `[確定(アドレス)]`: `v776_bsstreamheader.md` の検体細工（`trunc.nif` = `cannot measure block 30`、`tiny.nif` = `HEADER:Corrupt`、`notnif.nif` = `HEADER:BadMagic`）を引用。本測定では再走せず。

## 未確認

- `[未確定]` 6 件のブロック本体は walk が計測済みだが、`geometry` デコードの成果（メッシュ数・頂点）は個別に突き合わせていない。marker は geometry 無しが正当なので、本件の成否には影響しない。
- `[部分確定]` 「Morrowind 期の資産」は版域（3.3.0.13/4.0.0.2/4.2.1.0）からの帰属。BSA 内の出自（どのプラグインが同梱したか）は未確認。
- `[未確定]` `3.3.0.13` / `4.2.1.0` に固有の型名・構造差は 3 件で walk が緑であることのみ確認。ブロック型の網羅比較は未実施。
- `[未確定]` 6 件が実際に Oblivion で使われるか（配置マーカーの参照有無）は範囲外。

## 来歴

- 解析日: 2026-12-09。lane N 相当（NIF 解析、v782 scan 残差）。`#236` の残差（tsumugi 登録済み）。
- 対象コード（読むだけ）: `rust/crates/nif-core/src/header.rs`（pre-5.0.0.1 分岐 128-136、5.0.0.1 以上 138-163、型名表 165-189）、`rust/crates/nif-core/src/walk.rs`（`run` 137-232、`!has_block_type_table` のインライン型名 164-194、`read_trailer` 258-291、EOF 判定 270）、`rust/crates/nif-core/src/lib.rs`（`parse_from_data` 286-347、walk best-effort 324-334、`parse_object_array` 363-368、`are_blocks_walked` 618-620、`walk_error` 665-667）、`rust/crates/nif-core/src/reader.rs`（`string` 195-214）。`app/` 編集なし。
- 手法と成果物（リポジトリ外・作成したパス）: 計装 scan `/tmp/opencode/v782_scan_gap.py`、陰性対照 `/tmp/opencode/v782_negctl.py`、walk 詳細プローブ `/tmp/opencode/v782_walkdump/`（`Cargo.toml` で `nif-core` に path 依存、source からビルド）、6 件コピー `/tmp/opencode/v782_six/`。v776 の `/tmp/opencode/v776_negctl.py` と `/tmp/opencode/v776_walkprobe` を使用（無改変）。
- 検体: `tools/BSAFileExtractor/extracted/meshes/`（8032 件）。一次資料例: `marker_arrow.nif`（4.0.0.2、1577 B）、`marker_radius.nif`（3.3.0.13、1822 B）、`marker_map.nif`（4.2.1.0、3026 B）。
- 正典（照合のみ、本件は分布に不依存のため未参照）: `/mnt/d/re/objdump_text.txt`、`/mnt/d/re/addr_index.tsv`、`/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。WSL の `D:` が切断中のため md5 は本セッションで再確認できず = v776 記載値の引用）。nifxml `/tmp/opencode/nifxml/nif.xml`（md5 `47a04c9699d6003961b1703c32907329`）。
- リポジトリに追加したのは本ファイルのみ。commit なし（メインが代行）。
