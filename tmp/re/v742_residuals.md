id: v742
title: v742 — 残り 3 穴と modified の読み手
claim: +0x14 の ctor 初期化は 0x576556 c6 46 14 00 mov BYTE PTR [esi+0x14],0（v724 D-3）。[未確定]（writer 特定に到らず）
status: confirmed
kind: 確定
targets: 0xB3A6BC, 0x57D7A0, 0x58BEE0, 0x588930, 0xb06c4c, 0xb06c50, 0xa688a8, 0xa68d70, 0x576A30, 0x58CA00, 0x58CA06, 0x58CA88
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0xB3A6BC, status: hypothesis, text: "- 対象: font 表 singleton `0xB3A6BC`、`0x57D7A0`、`0x588930`、`0x58BEE0`、trait slot `+0x1a`。"}
  - {target: 0x14, status: hypothesis, text: "### 1. font 表 `+0x14` を書く箇所"}
  - {target: 0xB3A6BC, status: hypothesis, text: "- singleton `0xB3A6BC` への全アクセスは **5 件のみ**:"}
  - {target: 0x576A51, status: hypothesis, text: "- `0x576A51 a1 bc a6 b3 00 mov eax,ds:0xB3A6BC`（getter `0x576A30` の load）"}
  - {target: 0x576A7B, status: hypothesis, text: "- `0x576A7B/0x576A92 a3 bc a6 b3 00 mov ds:0xB3A6BC,eax`（getter の singleton 格納）"}
  - {target: 0x577270, status: hypothesis, text: "- `0x577270 8b 0d bc a6 b3 00 mov ecx,ds:0xB3A6BC`（別関数の load）"}
  - {target: 0x57728B, status: hypothesis, text: "- `0x57728B c7 05 bc a6 b3 00 00 mov ds:0xB3A6BC,0x0`（singleton クリア）"}
  - {target: 0x14, status: hypothesis, text: "- → **グローバル経由で `[singleton+0x14]` を書く箇所は無い**。flag の writer は `0x576A30()` の戻り（ポインタ）を保持して書く。グローバル経由では列挙できない。"}
  - {target: 0x14, status: hypothesis, text: "- `+0x14` の ctor 初期化は `0x576556 c6 46 14 00 mov BYTE PTR [esi+0x14],0`（v724 D-3）。`[未確定]`（writer 特定に到らず）"}
  - {target: 0x57D7A0, status: hypothesis, text: "### 2. `0x57D7A0` の定数と式"}
  - {target: 0xa68d70, status: hypothesis, text: "- `v742_probe.py`: `0xa68d70 raw=0000000000008e40 f64=960.0` / `0xa688a8 raw=0000a044abaaaa3f`（先頭 4B `0000a044`=float **1280.0**、8B f64 読みは 0.05208335）/ `0xa688a0 raw=0000000000009440 f64=1280.0`。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0`: `fild [0xb06c4c]`/`fild [0xb06c50]` → 順に `[esp]`/`[esp+4]`。`fcom` 後、順序ありなら `fdivp`＝`[0xb06c4c]/[0xb06c50]` → `fmul [0xa68d70]`（×960.0）→ 返す。順序なしなら `fld [0xa688a8]`（float 1280.0）を返す。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- → **`0x57D7A0() = 0xb06c4c/0xb06c50 × 960.0`（順序なし時は 1280.0）**。`[確定(命令)]`"}
  - {target: 0xb06c4c, status: hypothesis, text: "- `wrapwidth`（px）代替として: `0xb06c4c/0xb06c50` は **viewport 幅/高**（v735）。比 × 960 ＝ 高さ 960 に正規化した幅スケール。`wrapwidth` の単位（px）と一致するとは限らず、**「1 未満→viewpor 由来の幅スケール」は暫定**。`[部分確定]`"}
  - {target: 0x588930, status: hypothesis, text: "### 3. `0x588930` と `0x58BEE0`"}
  - {target: 0x588930, status: hypothesis, text: "- `0x588930`: `[ebx+0x10]`（リスト）を辿り、ノードを unlink（`mov [ecx+4],edx` 等）して `call 0x401F20`（free）。→ **リスト破棄（unlink＋free）**。`[確定(命令)]`"}
  - {target: 0x58BEE0, status: hypothesis, text: "- `0x58BEE0`（`ret` は未確認だが型 `0xFA2` 判定）: `cmp byte [0xb3b0a1],0` → `cmp word [esi+0x18],0xFA2`（型）→ `[esi]`（文字列ポインタ）→ `[esi+4]`（値）を読む。→ **trait slot の値/型を見て変更を適用する dispatcher**。`0x58CA00` から `push 1` で呼ばれる（`+0x18`=型、`+4`=値）。`[部分確定]`"}
  - {target: 0x1a, status: hypothesis, text: "### 4. `+0x1a`（modified フラグ）の読み手"}
  - {target: 0x1a, status: hypothesis, text: "- `grep -niE \"(movzx|mov|cmp|test)... BYTE PTR \\[..+0x1a\\]\"` = **166 件**（`[esp+0x1a]` 等の無関係含む）。**offset `0x1a` は汎用で、trait slot オブジェクト限定に絞れない**。"}
  - {target: 0x58CA06, status: hypothesis, text: "- writer: `0x58CA06 c6 46 1a 01 mov BYTE PTR [esi+0x1a],1`（SetFloat 差分時）/ `0x58CA88 c6 46 1a 00 mov BYTE PTR [esi+0x1a],0`（SetString 側）。"}
  - {target: 0x58B220, status: hypothesis, text: "- → **読み手の全件は offset 単独では特定不能**。`[未確定]`（trait slot オブジェクト（`0x58B220` の戻り）のデータフロー追跡が必要）"}
  - {target: 0x14, status: hypothesis, text: "| 1 font `+0x14` writer | グローバル `0xB3A6BC` 経由の `[+0x14]` writer は **0 件**（アクセス 5 件は getter load/store・cleanup）。writer はポインタ保持側で未特定 | `[未確定]` |"}
  - {target: 0x57D7A0, status: hypothesis, text: "| 2 `0x57D7A0` | `0xb06c4c/0xb06c50 × 960.0`（順序なし時 1280.0）。定数 `0xa68d70`=960.0 / `0xa688a8`=float 1280.0 | `[確定(命令)]`（式）、`[部分確定]`（px 妥当性） |"}
  - {target: 0x588930, status: hypothesis, text: "| 3 `0x588930`/`0x58BEE0` | `0x588930`=リスト破棄（unlink+free）/ `0x58BEE0`=型(`+0x18`)・値(`+4`) で変更適用する dispatcher | `[確定(命令)]`/`[部分確定]` |"}
  - {target: 0x1a, status: hypothesis, text: "| 4 `+0x1a` 読み手 | offset 非一意（166 件）。writer=`0x58CA06`(1)/`0x58CA88`(0)。読み手は未特定 | `[未確定]` |"}
  - {target: 0x14, status: hypothesis, text: "- font `+0x14` writer: グローバル `0xB3A6BC` の全アクセスが 5 件である以上、`[singleton+0x14]` をグローバル経由で書く経路は存在しない（0 件＝negative の裏付け）。"}
  - {target: 0x1a, status: hypothesis, text: "- `+0x1a`: 同 offset を `[esp+0x1a]`（スタック）等が大量に使うため、166 件は trait slot の読み手数ではない（過大）。offset 単独では計器にならない。"}
  - {target: 0x14, status: hypothesis, text: "- font `+0x14` flag を非 0 にする writer と意味。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0` の値が `wrapwidth`（px）の代替として妥当か（単位整合）。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- `0x58BEE0` の引数 `1` の意味、`+0x1a` の読み手（dirty/commit 連携の有無）。"}
  - {target: 0x0, status: hypothesis, text: "- `0x0x1a` を読む関数が commit（`0x5C28F0`）と繋がるか。"}
  - {target: 0xFCA, status: hypothesis, text: "- 前提: v741（分岐条件）、v740（0xFCA/0xFCB）、v724（font 表 `+0x14`）。"}
  - {target: 0xB3A6BC, status: hypothesis, text: "- 本便: `0xB3A6BC` grep（5 件）、`0x57D7A0` 定数（probe）、`0x588930`/`0x58BEE0` 本体（probe）、`+0x1a` grep（166、非一意）。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- canon: `0x58CEB0`/`0x58CA00` を「clamp 無し／既存値比較で modified を立てる」に訂正（旧「素の SetFloat、既存値 read 無し」は `[確定(命令)(negative)]` 撤回）。"}
値表: claims.tsv#41031-41064, targets.tsv

# v742 — 残り 3 穴と modified の読み手

- 対象: font 表 singleton `0xB3A6BC`、`0x57D7A0`、`0x588930`、`0x58BEE0`、trait slot `+0x1a`。
- 手段: `objdump_text.txt` grep、`v742_probe.py`（値取得）。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。

---

## 事実

### 1. font 表 `+0x14` を書く箇所

- singleton `0xB3A6BC` への全アクセスは **5 件のみ**:
  - `0x576A51 a1 bc a6 b3 00 mov eax,ds:0xB3A6BC`（getter `0x576A30` の load）
  - `0x576A7B/0x576A92 a3 bc a6 b3 00 mov ds:0xB3A6BC,eax`（getter の singleton 格納）
  - `0x577270 8b 0d bc a6 b3 00 mov ecx,ds:0xB3A6BC`（別関数の load）
  - `0x57728B c7 05 bc a6 b3 00 00 mov ds:0xB3A6BC,0x0`（singleton クリア）
- → **グローバル経由で `[singleton+0x14]` を書く箇所は無い**。flag の writer は `0x576A30()` の戻り（ポインタ）を保持して書く。グローバル経由では列挙できない。
- `+0x14` の ctor 初期化は `0x576556 c6 46 14 00 mov BYTE PTR [esi+0x14],0`（v724 D-3）。`[未確定]`（writer 特定に到らず）

### 2. `0x57D7A0` の定数と式

- `v742_probe.py`: `0xa68d70 raw=0000000000008e40 f64=960.0` / `0xa688a8 raw=0000a044abaaaa3f`（先頭 4B `0000a044`=float **1280.0**、8B f64 読みは 0.05208335）/ `0xa688a0 raw=0000000000009440 f64=1280.0`。
- `0x57D7A0`: `fild [0xb06c4c]`/`fild [0xb06c50]` → 順に `[esp]`/`[esp+4]`。`fcom` 後、順序ありなら `fdivp`＝`[0xb06c4c]/[0xb06c50]` → `fmul [0xa68d70]`（×960.0）→ 返す。順序なしなら `fld [0xa688a8]`（float 1280.0）を返す。
- → **`0x57D7A0() = 0xb06c4c/0xb06c50 × 960.0`（順序なし時は 1280.0）**。`[確定(命令)]`
- `wrapwidth`（px）代替として: `0xb06c4c/0xb06c50` は **viewport 幅/高**（v735）。比 × 960 ＝ 高さ 960 に正規化した幅スケール。`wrapwidth` の単位（px）と一致するとは限らず、**「1 未満→viewpor 由来の幅スケール」は暫定**。`[部分確定]`

### 3. `0x588930` と `0x58BEE0`

- `0x588930`: `[ebx+0x10]`（リスト）を辿り、ノードを unlink（`mov [ecx+4],edx` 等）して `call 0x401F20`（free）。→ **リスト破棄（unlink＋free）**。`[確定(命令)]`
- `0x58BEE0`（`ret` は未確認だが型 `0xFA2` 判定）: `cmp byte [0xb3b0a1],0` → `cmp word [esi+0x18],0xFA2`（型）→ `[esi]`（文字列ポインタ）→ `[esi+4]`（値）を読む。→ **trait slot の値/型を見て変更を適用する dispatcher**。`0x58CA00` から `push 1` で呼ばれる（`+0x18`=型、`+4`=値）。`[部分確定]`

### 4. `+0x1a`（modified フラグ）の読み手

- `grep -niE "(movzx|mov|cmp|test)... BYTE PTR \[..+0x1a\]"` = **166 件**（`[esp+0x1a]` 等の無関係含む）。**offset `0x1a` は汎用で、trait slot オブジェクト限定に絞れない**。
- writer: `0x58CA06 c6 46 1a 01 mov BYTE PTR [esi+0x1a],1`（SetFloat 差分時）/ `0x58CA88 c6 46 1a 00 mov BYTE PTR [esi+0x1a],0`（SetString 側）。
- → **読み手の全件は offset 単独では特定不能**。`[未確定]`（trait slot オブジェクト（`0x58B220` の戻り）のデータフロー追跡が必要）

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 font `+0x14` writer | グローバル `0xB3A6BC` 経由の `[+0x14]` writer は **0 件**（アクセス 5 件は getter load/store・cleanup）。writer はポインタ保持側で未特定 | `[未確定]` |
| 2 `0x57D7A0` | `0xb06c4c/0xb06c50 × 960.0`（順序なし時 1280.0）。定数 `0xa68d70`=960.0 / `0xa688a8`=float 1280.0 | `[確定(命令)]`（式）、`[部分確定]`（px 妥当性） |
| 3 `0x588930`/`0x58BEE0` | `0x588930`=リスト破棄（unlink+free）/ `0x58BEE0`=型(`+0x18`)・値(`+4`) で変更適用する dispatcher | `[確定(命令)]`/`[部分確定]` |
| 4 `+0x1a` 読み手 | offset 非一意（166 件）。writer=`0x58CA06`(1)/`0x58CA88`(0)。読み手は未特定 | `[未確定]` |

---

## 陰性対照

- font `+0x14` writer: グローバル `0xB3A6BC` の全アクセスが 5 件である以上、`[singleton+0x14]` をグローバル経由で書く経路は存在しない（0 件＝negative の裏付け）。
- `+0x1a`: 同 offset を `[esp+0x1a]`（スタック）等が大量に使うため、166 件は trait slot の読み手数ではない（過大）。offset 単独では計器にならない。

---

## 未確認

- font `+0x14` flag を非 0 にする writer と意味。
- `0x57D7A0` の値が `wrapwidth`（px）の代替として妥当か（単位整合）。
- `0x58BEE0` の引数 `1` の意味、`+0x1a` の読み手（dirty/commit 連携の有無）。
- `0x0x1a` を読む関数が commit（`0x5C28F0`）と繋がるか。

---

## 来歴

- 前提: v741（分岐条件）、v740（0xFCA/0xFCB）、v724（font 表 `+0x14`）。
- 本便: `0xB3A6BC` grep（5 件）、`0x57D7A0` 定数（probe）、`0x588930`/`0x58BEE0` 本体（probe）、`+0x1a` grep（166、非一意）。
- canon: `0x58CEB0`/`0x58CA00` を「clamp 無し／既存値比較で modified を立てる」に訂正（旧「素の SetFloat、既存値 read 無し」は `[確定(命令)(negative)]` 撤回）。