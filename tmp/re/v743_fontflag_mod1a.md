id: v743
title: v743 — 残り 4 点（font +0x14 / +0x1a 読み手 / 0x58BEE0 引数 / 0x57D7A0）
claim: → **+0x14 を非 0 にする writer は見つからない**。ctor 初期化 0 のままで、**実質常に 0 の可能性が高い**。[部分確定]
status: confirmed
kind: 確定
targets: 0x57D7A0, 0x58BEE0, 0x576a30, 0x588B80, 0xFCB, 0x576420, 0x576A7B, 0x576A92, 0x588BAC, 0xB3A6BC, 0x588bc4, 0x58BECA
evidence: 確定(命令), 部分確定
created: 2026-12-08
split: none
claims:
  - {target: 0x14, status: hypothesis, text: "# v743 — 残り 4 点（font +0x14 / +0x1a 読み手 / 0x58BEE0 引数 / 0x57D7A0）"}
  - {target: 0xB3A6BC, status: hypothesis, text: "- 対象: font 表 singleton `0xB3A6BC`、trait slot `+0x1a`、`0x58BEE0`、`0x57D7A0`。"}
  - {target: 0x576a30, status: hypothesis, text: "- 手段: `objdump_text.txt` grep（`call 0x576a30`=27 / `test|cmp byte [reg+0x1a]`=38 / `call 0x57d7a0`=38 / `call 0x58bee0`=8）、slice 実読。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。"}
  - {target: 0x14, status: hypothesis, text: "### 1. font `+0x14` の供給元"}
  - {target: 0x576A5A, status: hypothesis, text: "- singleton 構築: `0x576A5A push 0x18; 0x576A5C call 0x401F00`（確保）→ `0x576A76 call 0x576420`（ctor）→ **`0x576A7B mov ds:0xB3A6BC,eax`（ポインタ代入）**。失敗時 **`0x576A92 mov ds:0xB3A6BC,0`**。"}
  - {target: 0x576A7B, status: hypothesis, text: "- → **`0x576A7B`/`0x576A92` が書くのは global ポインタであり、`+0x14` ではない**。`+0x14` は ctor `0x576420` が `0x576556 c6 46 14 00 mov BYTE PTR [esi+0x14],0` で **0 初期化するだけ**。"}
  - {target: 0x576A30, status: hypothesis, text: "- `call 0x576A30` の **27 site は全て戻りポインタを読むだけ**（`[eax+edi*4]` で font 配列を引く。例 `0x576FE0`/`0x577023`/`0x59247F`）。**`[table+0x14]` を書く site は 1 件も無い**。"}
  - {target: 0x14, status: hypothesis, text: "- → **`+0x14` を非 0 にする writer は見つからない**。ctor 初期化 0 のままで、**実質常に 0 の可能性が高い**。`[部分確定]`"}
  - {target: 0x5926B3, status: hypothesis, text: "- 分岐への含意: `0x5926B3 cmp bl,[eax+0x14]`（bl=0）は常に「等しい」→ **分岐 B は実質 `ishtml>0` のみで決まる**。`[部分確定]`"}
  - {target: 0x1a, status: hypothesis, text: "### 2. trait slot `+0x1a`（modified）の読み手"}
  - {target: 0x1a, status: hypothesis, text: "- 絞り込み grep（`test`/`cmp` byte [reg+0x1a]）= **38 件**。うち register 相対は約 16、残り約 20 は `[esp+0x1a]`。"}
  - {target: 0x588BAC, status: hypothesis, text: "- **確定した trait slot の読み手 = `0x588BAC`**（関数 `0x588B80`）:"}
  - {target: 0x18, status: hypothesis, text: "588b80: mov eax,[ecx+0x18]      ; trait map 根"}
  - {target: 0x1a, status: hypothesis, text: "588bac: cmp byte [edx+0x1a],0   ; ★ modified フラグ"}
  - {target: 0x588bc4, status: hypothesis, text: "588bb0: jne 0x588bc4            ; != 0 → return 1"}
  - {target: 0x588bc4, status: hypothesis, text: "588bbc: jp 0x588bc4             ; 値 != 0 → return 1"}
  - {target: 0x588B80, status: hypothesis, text: "- → **`0x588B80` = Has/set 判定**（`slot.modified(+0x1a) != 0 || slot.value(+4) != 0`）。`+0x1a` は「明示的に設定された」フラグで、**trait 問い合わせ（GetFloat `0x588BD0` の直前）が消費**する。`[確定(命令)]`"}
  - {target: 0x1a, status: hypothesis, text: "- 他の register 相対 `+0x1a`（`0x48260D`/`0x4D6580`/`0x60A55E`/`0x65BA24`/`0x696177`/`0x7AE8D2`/`0x89714C` 等）は**別構造体**（offset 0x1a は非一意）。`0x5897A5`（`[ecx+0x1a]`）は別系。`[部分確定]`"}
  - {target: 0x58BEE0, status: hypothesis, text: "### 3. `0x58BEE0` の引数"}
  - {target: 0x58BECA, status: hypothesis, text: "- 8 呼び出し元の引数値: **`0x58BECA(push 0)` / `0x58CA40(push 1)` / `0x58CB48(push 1)` / `0x58CC35(push 0)` / `0x58CC4A(push 0)` / `0x58CFC2(push 1)`** ほか。"}
  - {target: 0x58CB44, status: hypothesis, text: "- → **引数は bool（0/1）**。value を書いた後は **1**（`0x58CB44` fldz 書込→`0x58CB48`、`0x58CFC2`）、削除/初期化/リセットでは **0**（`0x58BECA` ノード削除、`0x58CC35` 既定初期化、`0x58CC4A` 0 リセット）。"}
  - {target: 0x57D7A0, status: hypothesis, text: "### 4. `0x57D7A0` の戻り値 → `0xFCB`"}
  - {target: 0x592687, status: hypothesis, text: "- `0x592687 call 0x57D7A0` → `0x59268C call 0x9828C0`（f2i）→ `0x592691 mov [esp+0x1c],eax`（E−0x9C=0xFD4 slot）→ `0x592933 fild [E−0x9C]` → `0x59293D push 0xFCB`。→ **`0x57D7A0` の戻り値は px として f2i され `0xFCB`（width）に入る**。`[確定(命令)]`"}
  - {target: 0x57E84E, status: hypothesis, text: "- 呼び出し元 **38 件**（`0x57E84E`/`0x57E9A4`/`0x583DDF`/`0x592687`/`0x5952D3`/`0x5A3480`/`0x5C27B5`… `0x6B981A` 等）。→ **汎用の「スケール済み寸法」ヘルパ**で、text 以外の UI でも使われる。`[確定(命令)]`"}
  - {target: 0x14, status: hypothesis, text: "| 1 font `+0x14` 供給元 | `0x576A7B`/`0x576A92` は **global ポインタ代入**で `+0x14` ではない。ctor が 0 初期化。**非 0 writer なし**（27 消費者は読むだけ）→ 実質常に 0 | `[部分確定]` |"}
  - {target: 0x1a, status: hypothesis, text: "| 2 `+0x1a` 読み手 | 確定 = **`0x588BAC`**（`0x588B80` Has/set 判定: `modified||value!=0`）。他は別構造体 | `[確定(命令)]` |"}
  - {target: 0x58BEE0, status: hypothesis, text: "| 3 `0x58BEE0` 引数 | bool。1=適用（value 書込後）/ 0=解除・初期化 | `[部分確定]` |"}
  - {target: 0x57D7A0, status: hypothesis, text: "| 4 `0x57D7A0`→`0xFCB` | f2i 後に E−0x9C 経由で `0xFCB`。呼び出し元 38（汎用寸法ヘルパ） | `[確定(命令)]` |"}
  - {target: 0x1a, status: hypothesis, text: "### 統合（`+0x1a` と commit の関係）"}
  - {target: 0x1a, status: hypothesis, text: "- `+0x1a` の読み手は **trait 問い合わせ（`0x588B80`）**であり、**commit `0x5C28F0` とは独立**。→ **v731（変更検出）とは別系統**。`+0x1a` は「描画/問い合わせ用の set フラグ」で、v731 は `[0xB37D00]` vs class formID の比較で独立に閉じる。`[確定(命令)]`"}
  - {target: 0x14, status: hypothesis, text: "- font `+0x14`: `call 0x576A30` の 27 site を全列挙しても `[table+0x14]` への書込みは 0 件。ctor 初期化 0 のみ。"}
  - {target: 0x1a, status: hypothesis, text: "- `+0x1a`: offset 単独では非一意（38 件の register 相対の大半は別構造体）。trait slot に確定できるのは `0x588BAC` のみ（trait map 探索直後）。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- `0x58BEE0` 引数: 「全 site が同じ値」ではない（0 と 1 が混在）→ bool の裏付け。"}
  - {target: 0x14, status: hypothesis, text: "- font `+0x14` を非 0 にする経路（本便で 0 件。0 のまま運用か、別グローバル経由の writer があるか）。"}
  - {target: 0x58BEE0, status: hypothesis, text: "- `0x58BEE0` 内部の分岐（arg 0/1 の厳密動作）。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0` の aspect 値が wrapwidth(px) として妥当か（単位整合）。"}
  - {target: 0x576a30, status: hypothesis, text: "- 本便: `call 0x576a30`=27 / `test|cmp byte [reg+0x1a]`=38 / `call 0x57d7a0`=38 / `call 0x58bee0`=8 の全列挙、`0x588B80` 本体、`0x58BEE0` 呼び出し元引数、`0x576A30` getter と ctor `0x576420` の `+0x14`。"}
  - {target: 0x14, status: hypothesis, text: "- **結論: `+0x14` writer は 0 件（実質常に 0）。`+0x1a` は trait set-flag（commit と独立）。v731 は独立に閉じる。**"}
値表: claims.tsv#41065-41102, targets.tsv

# v743 — 残り 4 点（font +0x14 / +0x1a 読み手 / 0x58BEE0 引数 / 0x57D7A0）

- 対象: font 表 singleton `0xB3A6BC`、trait slot `+0x1a`、`0x58BEE0`、`0x57D7A0`。
- 手段: `objdump_text.txt` grep（`call 0x576a30`=27 / `test|cmp byte [reg+0x1a]`=38 / `call 0x57d7a0`=38 / `call 0x58bee0`=8）、slice 実読。md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`。

---

## 事実

### 1. font `+0x14` の供給元

- singleton 構築: `0x576A5A push 0x18; 0x576A5C call 0x401F00`（確保）→ `0x576A76 call 0x576420`（ctor）→ **`0x576A7B mov ds:0xB3A6BC,eax`（ポインタ代入）**。失敗時 **`0x576A92 mov ds:0xB3A6BC,0`**。
- → **`0x576A7B`/`0x576A92` が書くのは global ポインタであり、`+0x14` ではない**。`+0x14` は ctor `0x576420` が `0x576556 c6 46 14 00 mov BYTE PTR [esi+0x14],0` で **0 初期化するだけ**。
- `call 0x576A30` の **27 site は全て戻りポインタを読むだけ**（`[eax+edi*4]` で font 配列を引く。例 `0x576FE0`/`0x577023`/`0x59247F`）。**`[table+0x14]` を書く site は 1 件も無い**。
- → **`+0x14` を非 0 にする writer は見つからない**。ctor 初期化 0 のままで、**実質常に 0 の可能性が高い**。`[部分確定]`
- 分岐への含意: `0x5926B3 cmp bl,[eax+0x14]`（bl=0）は常に「等しい」→ **分岐 B は実質 `ishtml>0` のみで決まる**。`[部分確定]`

### 2. trait slot `+0x1a`（modified）の読み手

- 絞り込み grep（`test`/`cmp` byte [reg+0x1a]）= **38 件**。うち register 相対は約 16、残り約 20 は `[esp+0x1a]`。
- **確定した trait slot の読み手 = `0x588BAC`**（関数 `0x588B80`）:
  ```
  588b80: mov eax,[ecx+0x18]      ; trait map 根
  ...    tree 探索で slot [edx] を取得 ...
  588bac: cmp byte [edx+0x1a],0   ; ★ modified フラグ
  588bb0: jne 0x588bc4            ; != 0 → return 1
  588bb2: fldz ; fcomp [edx+4]    ; 値 == 0 ?
  588bbc: jp 0x588bc4             ; 値 != 0 → return 1
  588bbe: xor eax,eax ; ret 4     ; 未設定 → 0
  588bc4: mov eax,1   ; ret 4     ; 設定済み → 1
  ```
- → **`0x588B80` = Has/set 判定**（`slot.modified(+0x1a) != 0 || slot.value(+4) != 0`）。`+0x1a` は「明示的に設定された」フラグで、**trait 問い合わせ（GetFloat `0x588BD0` の直前）が消費**する。`[確定(命令)]`
- 他の register 相対 `+0x1a`（`0x48260D`/`0x4D6580`/`0x60A55E`/`0x65BA24`/`0x696177`/`0x7AE8D2`/`0x89714C` 等）は**別構造体**（offset 0x1a は非一意）。`0x5897A5`（`[ecx+0x1a]`）は別系。`[部分確定]`

### 3. `0x58BEE0` の引数

- 8 呼び出し元の引数値: **`0x58BECA(push 0)` / `0x58CA40(push 1)` / `0x58CB48(push 1)` / `0x58CC35(push 0)` / `0x58CC4A(push 0)` / `0x58CFC2(push 1)`** ほか。
- → **引数は bool（0/1）**。value を書いた後は **1**（`0x58CB44` fldz 書込→`0x58CB48`、`0x58CFC2`）、削除/初期化/リセットでは **0**（`0x58BECA` ノード削除、`0x58CC35` 既定初期化、`0x58CC4A` 0 リセット）。
- → **arg=1 = 適用/活性、arg=0 = 解除/初期化**（推定は dispatch 内部の分岐未読のため `[部分確定]`）。

### 4. `0x57D7A0` の戻り値 → `0xFCB`

- `0x592687 call 0x57D7A0` → `0x59268C call 0x9828C0`（f2i）→ `0x592691 mov [esp+0x1c],eax`（E−0x9C=0xFD4 slot）→ `0x592933 fild [E−0x9C]` → `0x59293D push 0xFCB`。→ **`0x57D7A0` の戻り値は px として f2i され `0xFCB`（width）に入る**。`[確定(命令)]`
- 呼び出し元 **38 件**（`0x57E84E`/`0x57E9A4`/`0x583DDF`/`0x592687`/`0x5952D3`/`0x5A3480`/`0x5C27B5`… `0x6B981A` 等）。→ **汎用の「スケール済み寸法」ヘルパ**で、text 以外の UI でも使われる。`[確定(命令)]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 font `+0x14` 供給元 | `0x576A7B`/`0x576A92` は **global ポインタ代入**で `+0x14` ではない。ctor が 0 初期化。**非 0 writer なし**（27 消費者は読むだけ）→ 実質常に 0 | `[部分確定]` |
| 2 `+0x1a` 読み手 | 確定 = **`0x588BAC`**（`0x588B80` Has/set 判定: `modified||value!=0`）。他は別構造体 | `[確定(命令)]` |
| 3 `0x58BEE0` 引数 | bool。1=適用（value 書込後）/ 0=解除・初期化 | `[部分確定]` |
| 4 `0x57D7A0`→`0xFCB` | f2i 後に E−0x9C 経由で `0xFCB`。呼び出し元 38（汎用寸法ヘルパ） | `[確定(命令)]` |

### 統合（`+0x1a` と commit の関係）

- `+0x1a` の読み手は **trait 問い合わせ（`0x588B80`）**であり、**commit `0x5C28F0` とは独立**。→ **v731（変更検出）とは別系統**。`+0x1a` は「描画/問い合わせ用の set フラグ」で、v731 は `[0xB37D00]` vs class formID の比較で独立に閉じる。`[確定(命令)]`

---

## 陰性対照

- font `+0x14`: `call 0x576A30` の 27 site を全列挙しても `[table+0x14]` への書込みは 0 件。ctor 初期化 0 のみ。
- `+0x1a`: offset 単独では非一意（38 件の register 相対の大半は別構造体）。trait slot に確定できるのは `0x588BAC` のみ（trait map 探索直後）。
- `0x58BEE0` 引数: 「全 site が同じ値」ではない（0 と 1 が混在）→ bool の裏付け。

---

## 未確認

- font `+0x14` を非 0 にする経路（本便で 0 件。0 のまま運用か、別グローバル経由の writer があるか）。
- `0x58BEE0` 内部の分岐（arg 0/1 の厳密動作）。
- `0x57D7A0` の aspect 値が wrapwidth(px) として妥当か（単位整合）。

---

## 来歴

- 前提: v742（residuals）、v741（分岐）、v724（font 表）。
- 本便: `call 0x576a30`=27 / `test|cmp byte [reg+0x1a]`=38 / `call 0x57d7a0`=38 / `call 0x58bee0`=8 の全列挙、`0x588B80` 本体、`0x58BEE0` 呼び出し元引数、`0x576A30` getter と ctor `0x576420` の `+0x14`。
- **結論: `+0x14` writer は 0 件（実質常に 0）。`+0x1a` は trait set-flag（commit と独立）。v731 は独立に閉じる。**