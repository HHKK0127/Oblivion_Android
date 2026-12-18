id: v746b
title: v746 — xOBSE 参照（xOBSE 仮説の供給 → バイト裏取り）
claim: 方針**: xOBSE は仮説の供給元。単独根拠にせず、objdump_text.txt / trait_names.tsv で裏取りできたものだけ [確定(命令)]、できなければ [部分確定]。
status: confirmed
kind: 確定
targets: 0x57E82A, 0x588B80, 0x70AF00, 0x00000FA1, 0x00000FA6, 0x00000FA7, 0x00000FA8, 0x00000FAB, 0x00000FAC, 0x00000FAD, 0x00000FCA, 0x00000FCB
evidence: 確定(命令), 部分確定
part: b
created: 2026-12-18
split: none
claims:
  - {target: 0x00000FA6, status: hypothesis, text: "- `GameTiles.cpp:117` `case 0x00000FA6: return \"locus\";`"}
  - {target: 0x00000FAB, status: hypothesis, text: "- `GameTiles.cpp:126` `0x00000FAB: return \"depth\";` / `:127` `0x00000FAC: return \"y\";` / `:128` `0x00000FAD: return \"x\";`"}
  - {target: 0x00000FD4, status: hypothesis, text: "- `GameTiles.cpp:163` `0x00000FD4: return \"wrapwidth\";` / `:164` `0x00000FD5: return \"wraplimit\";` / `:165` `0x00000FD6: return \"wraplines\";` / `:166` `0x00000FD7: return \"pagenum\";` / `:167` `0x00000FD8: return \"ishtml\";`"}
  - {target: 0x00000FEF, status: hypothesis, text: "- `GameTiles.cpp:190` `0x00000FEF: return \"pagecount\";`"}
  - {target: 0x00000FA1, status: hypothesis, text: "- 併せて: `0x00000FA1 visible` / `0x00000FA7 alpha` / `0x00000FA8 id` / `0x00000FCA height` / `0x00000FCB width` / `0x00000FD1 justify` / `0x00000FD3 font` / `0x00000FDE string`。"}
  - {target: 0x58A1C0, status: hypothesis, text: "**裏取り**: 自前 `trait_names.tsv`（v733、`0x58A1C0` の登録表＋`push 0xFDx` site）と**全一致**。→ `[確定(命令)]`（名前）"}
  - {target: 0x24, status: hypothesis, text: "- **`Tile::unk24` = `NiNode *`**。**裏取り**: v738 が `[esi+0x24]` = NiNode（RTTI `.?AVNiNode@@`）と確定済み。**一致**。`[確定(命令)]`"}
  - {target: 0x04, status: hypothesis, text: "- → **trait slot の `+0x04`=値(float) / `+0x18`=id / `+0x1A`=`bIsNum`**。"}
  - {target: 0x54, status: hypothesis, text: "**裏取り**: v738/v744 が `+0x54/58/5c` = translate x/y/z と確定（`0x57E82A/2D/834` が `[eax+0x54/58/5c]` を x/y/z として読み、`0x57E956/958/95B` が書く）。**一致**。`[確定(命令)]`"}
  - {target: 0x84, status: hypothesis, text: "- → v738 の「`vtable+0x84` = `0x70AF00` = `NiNode::AttachChild`」は **xOBSE で裏取り不能**。RTTI/挙動由来（v738）のまま。`[部分確定]`"}
  - {target: 0x54, status: hypothesis, text: "| `+0x54/58/5c` = `m_localTranslate` x/y/z | NiObjects.h:97 | v738/v744 | **一致** | `[確定(命令)]` |"}
  - {target: 0x1A, status: hypothesis, text: "| `Value::+0x1A` = `bIsNum`（0=string,1=number） | GameTiles.h | v743「modified」 | **不一致** | **訂正**（下記） |"}
  - {target: 0x04, status: hypothesis, text: "| `Value::+0x04` = `num`(float) / `+0x18` = `id` | GameTiles.h | v742/v743 | 一致 | `[確定(命令)]` |"}
  - {target: 0x84, status: hypothesis, text: "| `vtable+0x84` = `AttachChild` | 名前なし | v738 RTTI/挙動 | 裏取り不能 | `[部分確定]` |"}
  - {target: 0x1A, status: hypothesis, text: "### 訂正（`+0x1A`）"}
  - {target: 0x1a, status: hypothesis, text: "- v743 は trait slot の `+0x1a` を「明示設定（modified）フラグ」と読んだ。**xOBSE は `bIsNum`（0=string / 1=number の型フラグ）**と定義（`GameTiles.h:395`）。"}
  - {target: 0x58CA06, status: hypothesis, text: "- バイト整合: `0x58CA06 c6 46 1a 01`（`SetFloat` が **1** を書く）/ `0x58CA88 c6 46 1a 00`（`SetString` 側が **0** を書く）。→ **「number 型に設定」＝1、「string 型」＝0**。**xOBSE が正しく、v743 の「modified」は誤り**。`[確定(命令)]`（訂正）"}
  - {target: 0x58CA00, status: hypothesis, text: "- 変更検出（差分時のみ更新）は `0x58CA00` の `fucompp` 比較側の話であり、`+0x1a` とは別。Tile レベルの変化フラグは `Tile::unk05`（xOBSE: \"possibly bModified\"）。`[部分確定]`"}
  - {target: 0x588B80, status: hypothesis, text: "- → canon の「`0x588B80` は明示設定 or 非0」を「**`0x588B80` は `bIsNum(!=0) または値!=0` を返す（number 型 or 非ゼロ値）**」に訂正する。"}
  - {target: 0x57E82A, status: hypothesis, text: "- `m_localTranslate // 054` は、v738/v744 が `0x57E82A` で `[eax+0x54]` を `x`、`[eax+0x58]` を `y`、`[eax+0x5c]` を `z` として読み書きした事実と整合（連続 3 float）。"}
  - {target: 0x84, status: hypothesis, text: "- v738 の `vtable+0x84` = `0x70AF00` = AttachChild の**名前**（xOBSE に無し。RTTI 名は NiNode の型記述子のみ）。"}
  - {target: 0x10, status: hypothesis, text: "- `Tile::Value::exprList`(10) と v743 の `+0x10`（行ウィンドウ開始）の関係（別構造体の可能性）。"}
  - {target: 0x24, status: hypothesis, text: "- xOBSE の `NiVector3`/`NiMatrix33` の正確なバイト長（`m_localRotate` 030 → `m_localTranslate` 054 = 0x24 = 3x3 float。整合）。"}
  - {target: 0x54, status: hypothesis, text: "- 本便: xOBSE clone（`~/xobse`）、`GameTiles.{h,cpp}` / `NiObjects.h` / `NiNodes.h` の読取り。trait 名・`+0x54/58/5c`・`Tile::unk24` を裏取り、`+0x1A` を訂正。"}
  - {target: 0x1A, status: hypothesis, text: "- **xOBSE は「名前」と「フィールドオフセット」の供給に有効。`AttachChild` の名前は供給せず。`+0x1A` は自前の誤りを訂正（= bIsNum）。**"}
値表: claims.tsv#41295-41319, targets.tsv

# v746 — xOBSE 参照（xOBSE 仮説の供給 → バイト裏取り）

- 対象: `https://github.com/llde/xOBSE`（clone 先 `~/xobse`、`/mnt/d` は chmod 不可のため Linux 側。read-only、改変なし）。
- 対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。xOBSE は 1.2.0416 の OBSE プラグイン。
- **方針**: xOBSE は仮説の供給元。単独根拠にせず、`objdump_text.txt` / `trait_names.tsv` で裏取りできたものだけ `[確定(命令)]`、できなければ `[部分確定]`。

---

## 事実（引いた定義）

### R-1 trait 名（`obse/obse/GameTiles.cpp` / `GameTiles.h`）

- `GameTiles.cpp:117` `case 0x00000FA6: return "locus";`
- `GameTiles.cpp:126` `0x00000FAB: return "depth";` / `:127` `0x00000FAC: return "y";` / `:128` `0x00000FAD: return "x";`
- `GameTiles.cpp:163` `0x00000FD4: return "wrapwidth";` / `:164` `0x00000FD5: return "wraplimit";` / `:165` `0x00000FD6: return "wraplines";` / `:166` `0x00000FD7: return "pagenum";` / `:167` `0x00000FD8: return "ishtml";`
- `GameTiles.cpp:190` `0x00000FEF: return "pagecount";`
- 併せて: `0x00000FA1 visible` / `0x00000FA7 alpha` / `0x00000FA8 id` / `0x00000FCA height` / `0x00000FCB width` / `0x00000FD1 justify` / `0x00000FD3 font` / `0x00000FDE string`。
- `GameTiles.h:132/179-183/208`（同名の `eTileValue` enum・doc コメント）。

**裏取り**: 自前 `trait_names.tsv`（v733、`0x58A1C0` の登録表＋`push 0xFDx` site）と**全一致**。→ `[確定(命令)]`（名前）

### R-2 `Tile` クラス（`GameTiles.h:337-433`）

- `class Tile` virtual: `Destructor` / `Unk_01` / `Unk_02` / `GetTypeID` / `GetType` / `UpdateField` / `Unk_06`。
- フィールド: `unk04`(04) / `unk05`(05, "possibly bModified", x/y/width/height 変化) / `unk06`(06) / `name`(08 BSStringT) / **`parent`(10)** / `valueList`(14) / **`unk24`(24) `// NiNode *`** / `unk28`(28) / `flags`(2C) / `childList`(30)。
- **`Tile::unk24` = `NiNode *`**。**裏取り**: v738 が `[esi+0x24]` = NiNode（RTTI `.?AVNiNode@@`）と確定済み。**一致**。`[確定(命令)]`
- 併せて **`Tile::Value` 構造体**（`GameTiles.h:369-`）: `parentTile`(00) / **`num`(04 float)** / `str`(08 BSStringT) / `exprList`(10) / **`id`(18 UInt16)** / **`bIsNum`(1A: 0=string, 1=number)** / `pad1B`。
  - → **trait slot の `+0x04`=値(float) / `+0x18`=id / `+0x1A`=`bIsNum`**。

### R-3 `NiAVObject` の transform（`NiObjects.h:96-101`）

- `NiMatrix33 m_localRotate; // 030`
- **`NiVector3 m_localTranslate; // 054`**
- `NiMatrix33 m_worldRotate; // 064`
- `NiVector3 m_worldTranslate; // 088`
- `float m_worldScale; // 094`

**裏取り**: v738/v744 が `+0x54/58/5c` = translate x/y/z と確定（`0x57E82A/2D/834` が `[eax+0x54/58/5c]` を x/y/z として読み、`0x57E956/958/95B` が書く）。**一致**。`[確定(命令)]`

### R-4 NiNode の AttachChild

- xOBSE 全体に **`AttachChild` の文字列は 0 件**（`grep -rniE AttachChild obse/` = 0）。
- → v738 の「`vtable+0x84` = `0x70AF00` = `NiNode::AttachChild`」は **xOBSE で裏取り不能**。RTTI/挙動由来（v738）のまま。`[部分確定]`

---

## 判定

| 項目 | xOBSE | 自前/バイト | 一致 | ラベル |
|---|---|---|---|---|
| trait 名（locus/depth/wrapwidth/wraplimit/wraplines/pagenum/ishtml/width/height/pagecount…） | GameTiles.cpp | trait_names.tsv（v733） | **一致** | `[確定(命令)]` |
| `Tile::unk24` = `NiNode *` | GameTiles.h | v738 RTTI | **一致** | `[確定(命令)]` |
| `+0x54/58/5c` = `m_localTranslate` x/y/z | NiObjects.h:97 | v738/v744 | **一致** | `[確定(命令)]` |
| `Value::+0x1A` = `bIsNum`（0=string,1=number） | GameTiles.h | v743「modified」 | **不一致** | **訂正**（下記） |
| `Value::+0x04` = `num`(float) / `+0x18` = `id` | GameTiles.h | v742/v743 | 一致 | `[確定(命令)]` |
| `vtable+0x84` = `AttachChild` | 名前なし | v738 RTTI/挙動 | 裏取り不能 | `[部分確定]` |

### 訂正（`+0x1A`）

- v743 は trait slot の `+0x1a` を「明示設定（modified）フラグ」と読んだ。**xOBSE は `bIsNum`（0=string / 1=number の型フラグ）**と定義（`GameTiles.h:395`）。
- バイト整合: `0x58CA06 c6 46 1a 01`（`SetFloat` が **1** を書く）/ `0x58CA88 c6 46 1a 00`（`SetString` 側が **0** を書く）。→ **「number 型に設定」＝1、「string 型」＝0**。**xOBSE が正しく、v743 の「modified」は誤り**。`[確定(命令)]`（訂正）
- 変更検出（差分時のみ更新）は `0x58CA00` の `fucompp` 比較側の話であり、`+0x1a` とは別。Tile レベルの変化フラグは `Tile::unk05`（xOBSE: "possibly bModified"）。`[部分確定]`
- → canon の「`0x588B80` は明示設定 or 非0」を「**`0x588B80` は `bIsNum(!=0) または値!=0` を返す（number 型 or 非ゼロ値）**」に訂正する。

---

## 陰性対照

- trait 名の一致は「xOBSE と自前表の両方が同じバイナリ文字列を読んでいる」ことの裏付け（xOBSE `GameTiles.cpp` の `StrIDToStr` はゲームから引く表ではなく OBSE 内の定数表だが、自前はバイナリから抽出済み）。
- `m_localTranslate // 054` は、v738/v744 が `0x57E82A` で `[eax+0x54]` を `x`、`[eax+0x58]` を `y`、`[eax+0x5c]` を `z` として読み書きした事実と整合（連続 3 float）。
- `AttachChild` が 0 件である以上、「xOBSE が AttachChild を名付けた」とは言えない（命名の裏取りにはならない）。

---

## 未確認 / 持ち越し

- v738 の `vtable+0x84` = `0x70AF00` = AttachChild の**名前**（xOBSE に無し。RTTI 名は NiNode の型記述子のみ）。
- `Tile::Value::exprList`(10) と v743 の `+0x10`（行ウィンドウ開始）の関係（別構造体の可能性）。
- xOBSE の `NiVector3`/`NiMatrix33` の正確なバイト長（`m_localRotate` 030 → `m_localTranslate` 054 = 0x24 = 3x3 float。整合）。

---

## 来歴

- 前便: zword 校正（`tmp/re/v746c_zword_calib.md`）。
- 本便: xOBSE clone（`~/xobse`）、`GameTiles.{h,cpp}` / `NiObjects.h` / `NiNodes.h` の読取り。trait 名・`+0x54/58/5c`・`Tile::unk24` を裏取り、`+0x1A` を訂正。
- **xOBSE は「名前」と「フィールドオフセット」の供給に有効。`AttachChild` の名前は供給せず。`+0x1A` は自前の誤りを訂正（= bIsNum）。**
