id: v556
title: v556 — 裁定書: 自作文字列クラス `4028D0` と埋め込み `NiTArray`（v555 の 2 主張を [確定負] に訂正）
claim: 判定: [確定] / [確定(命令)] / [部分確定] / [確定負]
status: confirmed
kind: 裁定
targets: 0xFB2, 0x401F00, 0x405790, 0x4B2D30, 0x589640, 0x58ACC5, 0x5B1E20, 0x5B7550, 0x5BB880, 0x6AA320, 0x6D7F60, 0x704100
evidence: 確定(命令), 確定, 部分確定
created: 2026-11-19
split: none
claims:
  - {target: 0xFFFF, status: hypothesis, text: "* 書き込みは容量超過時のみ再確保（grow）。上限 `0xFFFF`（word 長のため）"}
  - {target: 0xB0, status: hypothesis, text: "### 1.2 `MapMenu+0xB0` は文字列オブジェクト（[確定(命令)]）"}
  - {target: 0x0C, status: hypothesis, text: "`MapMenu` の vtable `+0x0C`（`0x5BB880`）は `588C10(tile, 0xFB2)` で **`user4` のポインタ値**を取り、`488810` → `4028D0` で文字列へ書き込む。`0xFB2` = `user4` は §v557 の trait 表（`0x58ACC5` `push 0xFB2; push \"user4\"`）で確定。"}
  - {target: 0xB0, status: hypothesis, text: "> **v555 の主張「`MapMenu+0xB0` も `NiNode` と同型の `NiTArray`」は [確定負]。** `+0xB0` は文字列クラスの buffer フィールドであり、配列ではない（たまたま同じオフセットに別型が載っている）。"}
  - {target: 0xAC, status: hypothesis, text: "### 1.3 真の配列は `NiNode+0xAC` の埋め込み `NiTArray<NiPointer<NiAVObject>>`（[確定(命令)]）"}
  - {target: 0xA43850, status: hypothesis, text: "| vtable | `0xA43850` |"}
  - {target: 0xB0, status: hypothesis, text: "| base | `+0xB0`（= `NiNode+0xB0`） |"}
  - {target: 0xB4, status: hypothesis, text: "| max | `+0xB4`（word） |"}
  - {target: 0xB6, status: hypothesis, text: "| size | `+0xB6`（word） |"}
  - {target: 0xBA, status: hypothesis, text: "| growBy | `+0xBA`（word） |"}
  - {target: 0x4B2D30, status: hypothesis, text: "| ctor | `0x4B2D30` |"}
  - {target: 0x6D7F60, status: hypothesis, text: "| GetAt | `0x6D7F60` / `0x405790` |"}
  - {target: 0xAC, status: hypothesis, text: "`NiNode+0xAC` が配列オブジェクトの先頭（vtable）で、`+0xB0/+0xB4/+0xB6/+0xBA` がそのフィールド。"}
  - {target: 0x589640, status: hypothesis, text: "| `0x589640` | **InsertBefore**（ソート済みリストの「初めて key を超えたノードの直前」へ） |"}
  - {target: 0x5B1E20, status: hypothesis, text: "| `0x5B1E20` | **Append**（末尾追加） |"}
  - {target: 0x6AA320, status: hypothesis, text: "| `0x6AA320` | **Prepend**（先頭挿入・属性名バケット用／v552） |"}
  - {target: 0x5B7550, status: hypothesis, text: "### 1.5 `0x5B7550`（MapMenu の更新）（[確定(命令)]）"}
  - {target: 0xB6, status: hypothesis, text: "`size`（`+0xB6`）回ループし、各要素に `0x70B120` を適用して **AppCulled を解除**する。"}
  - {target: 0xA7DBB4, status: hypothesis, text: "* vtable `0xA7DBB4`（RTTI `.?AVMap@NiTexturingProperty@@`）"}
  - {target: 0x704100, status: hypothesis, text: "* ctor `0x704100`。`[+0x20]` のリスト先頭が空なら `push 0x10; call 0x401F00` → `704100` → `42BB90`（`NiTArray::SetAt`）"}
  - {target: 0x2C, status: hypothesis, text: "* `589D60`（image 要素の更新）がこれを呼び、`[Tile+0x2C]` に `0x20` を OR（テクスチャ更新要求フラグ）"}
  - {target: 0x2C, status: hypothesis, text: "### 1.7 `[Tile+0x2C]` フラグの実測"}
  - {target: 0x2C, status: hypothesis, text: "`589D60` が `or dword [this+0x2C], 0x20`。消費側は v557 の範囲外（残点）。"}
  - {target: 0x2C, status: hypothesis, text: "| V-556-2 | `[Tile+0x2C]` の `0x20` を消費する側（テクスチャ再構築のトリガ） |"}
値表: claims.tsv#32329-32352, targets.tsv

# v556 — 裁定書: 自作文字列クラス `4028D0` と埋め込み `NiTArray`（v555 の 2 主張を [確定負] に訂正）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読のみ（probe `v556_1`〜`v556_12`、EXIT=0）。
判定: `[確定]` / `[確定(命令)]` / `[部分確定]` / `[確定負]`

---

## 1. 結論

### 1.1 `FUN_004028D0` = 自作文字列クラスの Set（[確定(命令)]）

`4028D0(this, src, flag)`:
* レイアウト: `+0` = `char*` buffer／`+4` = **word** 長（NUL を含まない）／`+6` = **word** 容量
* 書き込みは容量超過時のみ再確保（grow）。上限 `0xFFFF`（word 長のため）
* 返り値は書き込み成功可否

`FUN_00488810(this, src)` は `FUN_004028D0(this, src, 0)` を呼ぶだけのラッパ。

> **v555 の主張「`488810`→`4028D0` は配列への追加」は [確定負]。** 実体は文字列の代入。

### 1.2 `MapMenu+0xB0` は文字列オブジェクト（[確定(命令)]）

`MapMenu` の vtable `+0x0C`（`0x5BB880`）は `588C10(tile, 0xFB2)` で **`user4` のポインタ値**を取り、`488810` → `4028D0` で文字列へ書き込む。`0xFB2` = `user4` は §v557 の trait 表（`0x58ACC5` `push 0xFB2; push "user4"`）で確定。

> **v555 の主張「`MapMenu+0xB0` も `NiNode` と同型の `NiTArray`」は [確定負]。** `+0xB0` は文字列クラスの buffer フィールドであり、配列ではない（たまたま同じオフセットに別型が載っている）。

### 1.3 真の配列は `NiNode+0xAC` の埋め込み `NiTArray<NiPointer<NiAVObject>>`（[確定(命令)]）

| 項目 | 実測値 |
|---|---|
| vtable | `0xA43850` |
| base | `+0xB0`（= `NiNode+0xB0`） |
| max | `+0xB4`（word） |
| size | `+0xB6`（word） |
| growBy | `+0xBA`（word） |
| ctor | `0x4B2D30` |
| GetAt | `0x6D7F60` / `0x405790` |

`NiNode+0xAC` が配列オブジェクトの先頭（vtable）で、`+0xB0/+0xB4/+0xB6/+0xBA` がそのフィールド。

### 1.4 挿入経路の整理（[確定(命令)]）

| 関数 | 役割 |
|---|---|
| `0x589640` | **InsertBefore**（ソート済みリストの「初めて key を超えたノードの直前」へ） |
| `0x5B1E20` | **Append**（末尾追加） |
| `0x6AA320` | **Prepend**（先頭挿入・属性名バケット用／v552） |

→ v555 が「`488810`→`4028D0` も配列追加」としたのは挿入関数 3 種の取り違え。

### 1.5 `0x5B7550`（MapMenu の更新）（[確定(命令)]）

`size`（`+0xB6`）回ループし、各要素に `0x70B120` を適用して **AppCulled を解除**する。

### 1.6 `FUN_004057B0` = `Map@NiTexturingProperty` の遅延生成＋テクスチャ差し替え（[確定(命令)]）

* vtable `0xA7DBB4`（RTTI `.?AVMap@NiTexturingProperty@@`）
* ctor `0x704100`。`[+0x20]` のリスト先頭が空なら `push 0x10; call 0x401F00` → `704100` → `42BB90`（`NiTArray::SetAt`）
* `589D60`（image 要素の更新）がこれを呼び、`[Tile+0x2C]` に `0x20` を OR（テクスチャ更新要求フラグ）

### 1.7 `[Tile+0x2C]` フラグの実測

`589D60` が `or dword [this+0x2C], 0x20`。消費側は v557 の範囲外（残点）。

---

## 2. 残点

| ID | 内容 |
|---|---|
| V-556-1 | `4028D0` の再確保戦略（アロケータ・growBy の具体値・`flag` 引数の意味） |
| V-556-2 | `[Tile+0x2C]` の `0x20` を消費する側（テクスチャ再構築のトリガ） |
| V-556-3 | `MapMenu` が `user4` 文字列を必要とする理由（`sMainMenuMovie` との関係） |
