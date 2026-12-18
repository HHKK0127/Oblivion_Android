id: v791
title: v791 — 残る census 盲点の分類（click / repeat / line / returnvalue）
claim: v791 — 残る census 盲点の分類（click / repeat / line / returnvalue）
status: hypothesis
kind: 推測
targets: 0xFE1, 0x58B220, 0xFA8, 0xFEE, 0x588BD0, 0x7D1, 0xFE2, 0xFE3, 0xFE5, 0x57FBF1, 0x57FC27, 0x5898f0
evidence: 本文参照
created: 2026-12-09
split: none
claims:
  - {target: -, status: hypothesis, text: "| **`clickedfunc`** | `0xFE4` | **0**（登録のみ） | **0** | 0 | **両方 0（dead）** |"}
  - {target: -, status: hypothesis, text: "| **`linecount`** | `0xFEE` | **0**（登録のみ） | **0** | 0 | **両方 0（dead）** |"}
  - {target: -, status: hypothesis, text: "| `returnvalue` | `0xFEB` | **0**（登録のみ） | **0** | 2 | 両方 0（consumer なし）/ **XML set-only** |"}
  - {target: -, status: hypothesis, text: "| `repeatvertical` | `0xFE9` | **0**（登録のみ） | **0** | 48 | **XML set-only（dead）** |"}
  - {target: -, status: hypothesis, text: "| `repeathorizontal` | `0xFEA` | **0**（登録のみ） | **0** | 27 | **XML set-only（dead）** |"}
  - {target: -, status: hypothesis, text: "| `clicked` | `0xFE1` | 10 | **218** | 0 | **consumer あり**（`ref`/`copy`） |"}
  - {target: -, status: hypothesis, text: "| `clicksound` | `0xFE5` | 5 | 0 | 186 | C++ reader あり / XML set-only |"}
  - {target: -, status: hypothesis, text: "| `clickcountbefore` | `0xFE2` | 5 | 0 | 0 | C++ reader あり |"}
  - {target: -, status: hypothesis, text: "| `clickcountafter` | `0xFE3` | 5 | 0 | 0 | C++ reader あり |"}
  - {target: -, status: hypothesis, text: "| `focusinset` | `0xFE0` | 11 | 0 | 15 | C++ reader あり / XML set-only |"}
  - {target: -, status: hypothesis, text: "- 「登録のみ」= `push 0x<id>` が登録 site（`0x58A0A0`）**1 件のみ**。→ C++ は値を読まない。"}
  - {target: -, status: hypothesis, text: "- `clicked` は **`ref` 演算子**（他 tile の trait 値参照）で消費される。エンジンが 0xFE1 を書く（後述）。"}
  - {target: -, status: hypothesis, text: "- `GetFloat(tile, id)` `0x588BD0`: `tile+0x18` の slot リストを辿り **`WORD [slot+0x18] == id`** の slot の **`[slot+0x4]`(float)** を返す（無ければ `0.0`）。"}
  - {target: -, status: hypothesis, text: "588bd0: mov eax,[ecx+0x18] ; tile+0x18 = slot list head"}
  - {target: -, status: hypothesis, text: "588be6: movzx ecx,WORD [edx+0x18] ; slot id"}
  - {target: -, status: hypothesis, text: "588bfc: fld DWORD PTR [edx+0x4] ; return slot value"}
  - {target: -, status: hypothesis, text: "- `0x58B220(this, id)` は同型の **find-or-create**（`SetFloat` `0x58CEB0` が `push id; call 0x58B220` → `0x58CA00`）。"}
  - {target: -, status: hypothesis, text: "- → **eval 時は name は残らず id だけ**（`+0x18`(word)）。v790 の経路を補強（2 例目）。"}
  - {target: -, status: hypothesis, text: "### 3.2 実際のボタン発火 = `id`(0xFA8) → メニュー cmd テーブル（**`clickedfunc` ではない**）"}
  - {target: -, status: hypothesis, text: "- クリックハンドラ（`0x57FC27`〜、`esi`=menu）:"}
  - {target: -, status: hypothesis, text: "57fc27: cmp eax,0xfe1 ; trait == clicked ?"}
  - {target: -, status: hypothesis, text: "57fc32: push 0xfe5 ; GetFloat(0xFE5=clicksound) ; call 0x57de50（再生）"}
  - {target: -, status: hypothesis, text: "57fc50: push 0xfe2 ; GetFloat(0xFE2=clickcountbefore) ; +1.0"}
  - {target: -, status: hypothesis, text: "57fc70: push 0xfe3 ; SetFloat(0xFE3=clickcountafter) = before + 1"}
  - {target: -, status: hypothesis, text: "57fc80: push 0xfe1 ; SetFloat(0xFE1=clicked) = 1"}
  - {target: -, status: hypothesis, text: "57fc92: push 0xfe1 ; SetFloat(0xFE1=clicked) = 0"}
  - {target: -, status: hypothesis, text: "57fc9e: call 0x5898f0 ; メニュー cmd テーブル取得 -> ebp"}
  - {target: -, status: hypothesis, text: "57fcab: push 0xfa8 ; GetFloat(0xFA8=id) ; f2i"}
  - {target: -, status: hypothesis, text: "57fcbf: mov edx,[ebx] ; ebx = vtable + 0xC"}
  - {target: -, status: hypothesis, text: "- 別経路 `0x57FBF1` も同型（`xdefault`(0xFF0) 分岐後 `[vtable+0x10]` を `id` 付きで呼ぶ）。"}
  - {target: -, status: hypothesis, text: "- → **ボタン発火は `id`(0xFA8) を引数に、メニューのコマンドテーブル（vtable `+0xC` / `+0x10`）を呼ぶ**。`clickedfunc` はこの経路に現れない。"}
  - {target: -, status: hypothesis, text: "### 3.3 eval 演算子の列挙（`0x58C381`/`0x58C595` 以外）"}
  - {target: -, status: hypothesis, text: "- dispatch `0x58C33E`（`cmp ecx,0x7D1` / `jg 0x58C411`、`0x58C411 lea eax,[ecx-0x7D2]`、jump table `0x58C998`）。トークン登録列 `0x58A6F0-0x58A960`（`push <token>; push <name>; call 0x58A0A0`）＋ `s56_xml_onlyif.md` §1.3。"}
  - {target: -, status: hypothesis, text: "| `0x7D1` | `copy` | `0x58C381` |"}
  - {target: -, status: hypothesis, text: "| `0x7D2` | `add` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7D3` | `sub` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7D4` | `mul`(mult) | — |"}
  - {target: -, status: hypothesis, text: "| `0x7D5` | `div` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7D6` | `rand` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7D7` | `user` | **ハンドラ無し**（\"Unknown action enumeration\" ログのみ） |"}
  - {target: -, status: hypothesis, text: "| `0x7D8` | `gt` | `0x58C4DD` |"}
  - {target: -, status: hypothesis, text: "| `0x7D9` | `gte` | `0x58C50B` |"}
  - {target: -, status: hypothesis, text: "| `0x7DA` | `eq` | `0x58C539` |"}
  - {target: -, status: hypothesis, text: "| `0x7DB` | `lte` | `0x58C567` |"}
  - {target: -, status: hypothesis, text: "| `0x7DC` | `lt` | `0x58C595` |"}
  - {target: -, status: hypothesis, text: "| `0x7DD` | `min` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7DE` | `max` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7DF` | `and` | `0x58C613` |"}
  - {target: -, status: hypothesis, text: "| `0x7E0` | `or` | `0x58C651` |"}
  - {target: -, status: hypothesis, text: "| `0x7E1` | `neq` | `0x58C68F` |"}
  - {target: -, status: hypothesis, text: "| `0x7E2` | `mod` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7E3` | `floor`(trunc) | `0x58C720` |"}
  - {target: -, status: hypothesis, text: "| `0x7E4` | `abs` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7E5` | `onlyif` | `0x58C798` |"}
  - {target: -, status: hypothesis, text: "| `0x7E6` | `onlyifnot` | `0x58C7B6` |"}
  - {target: -, status: hypothesis, text: "| `0x7E7` | `ln` | `call 0x986B80` |"}
  - {target: -, status: hypothesis, text: "| `0x7E8` | `log` | `call 0x986CD0` |"}
  - {target: -, status: hypothesis, text: "| `0x7E9` | `ceil` | — |"}
  - {target: -, status: hypothesis, text: "| `0x7EA` | `not` | `0x58C4B5` |"}
  - {target: -, status: hypothesis, text: "| `0x7EB` | `ref` | `<ref .../>`（他 tile の trait 参照） |"}
  - {target: -, status: hypothesis, text: "- `clicked` の消費に使われるのは **`ref`(0x7EB)** と `copy`(0x7D1)。「—」は token 登録は確認したがハンドラ本体アドレスを本便で個別確認していないもの（`s56` は `add`=0x58C5D0 帯を例示）。"}
  - {target: -, status: hypothesis, text: "## 4. `linecount` と `0x591600`（TileImage render）"}
  - {target: -, status: hypothesis, text: "- `linecount`(0xFEE) の site は **登録 1 件のみ**（`0x58AB60 push 0xFEE`）。`0x591600`（TileImage::render）は `0xFEE` を読まない。→ **接続なし**（実効無し）。"}
  - {target: -, status: hypothesis, text: "- `0x588BD0`/`0x58B220` の `[slot+0x18]==id` 一致は v790 と同一機構（独立 2 例目）。"}
  - {target: -, status: hypothesis, text: "- メニュー cmd テーブル（`vtable+0xC` / `+0x10`）の各 id ハンドラ一覧（本便は dispatch site を 2 本確認。ハンドラ表そのものは未列挙）。"}
  - {target: -, status: hypothesis, text: "- `0x5898F0` の戻り `ebp` のクラス名。"}
  - {target: -, status: hypothesis, text: "- ユーザー指示 2026-12-09（v790 の残り census 盲点）。XML = `menus/` 実測、C++ = `/tmp/opencode/objdump_text.txt` 実読（`0x588BD0`/`0x58B220`/`0x57FC27`/`0x57FBF1`/`0x58A6F0-0x58A960`/`0x58A9EA`）。`app/` 非接触・読み取り専用。"}
値表: claims.tsv#43500-43566, targets.tsv

# v791 — 残る census 盲点の分類（click / repeat / line / returnvalue）

- 目的: v790 の 3 値分類を、即値 census で 0 だった残りの trait（click/repeat/line/returnvalue 系）へ拡張する。特に **`clickedfunc` のボタン発火経路**を実際に確認する。
- 手段: XML = `tools/BSAFileExtractor/extracted/menus/`（89 XML）。C++ = ローカル objdump 複製 `/tmp/opencode/objdump_text.txt`。`app/` 非接触。

---

## 1. 分類（3 値）

| trait | id | C++ 即値 reader | XML read | XML set | 分類 |
|---|---|---:|---:|---:|---|
| **`clickedfunc`** | `0xFE4` | **0**（登録のみ） | **0** | 0 | **両方 0（dead）** |
| **`linecount`** | `0xFEE` | **0**（登録のみ） | **0** | 0 | **両方 0（dead）** |
| `returnvalue` | `0xFEB` | **0**（登録のみ） | **0** | 2 | 両方 0（consumer なし）/ **XML set-only** |
| `repeatvertical` | `0xFE9` | **0**（登録のみ） | **0** | 48 | **XML set-only（dead）** |
| `repeathorizontal` | `0xFEA` | **0**（登録のみ） | **0** | 27 | **XML set-only（dead）** |
| `repeat` / `repeatcount` / `repeatinterval` | — | — | — | — | **trait として不在**（trait 表・XML とも 0） |
| `clicked` | `0xFE1` | 10 | **218** | 0 | **consumer あり**（`ref`/`copy`） |
| `clicksound` | `0xFE5` | 5 | 0 | 186 | C++ reader あり / XML set-only |
| `clickcountbefore` | `0xFE2` | 5 | 0 | 0 | C++ reader あり |
| `clickcountafter` | `0xFE3` | 5 | 0 | 0 | C++ reader あり |
| `focusinset` | `0xFE0` | 11 | 0 | 15 | C++ reader あり / XML set-only |

- 「登録のみ」= `push 0x<id>` が登録 site（`0x58A0A0`）**1 件のみ**。→ C++ は値を読まない。
- **「XML set のみ」は consumer 扱いにしない**（`wraplimit` と同じ規則）。

## 2. XML site（ファイル・行・演算子）

### 2.1 `clickedfunc` / `linecount`
- `trait="clickedfunc"` / `<clickedfunc>` / `trait="linecount"` / `<linecount>` すべて **0 件**（`master_menu_file.txt` も 0）。**XML 不在**。

### 2.2 `returnvalue`（set 2）
```
menus/generic/test_menu.xml:150  <returnvalue> <copy src="first_text"  trait="_final_value"/> </returnvalue>
menus/generic/test_menu.xml:233  <returnvalue> <copy src="second_text" trait="_final_value"/> </returnvalue>
```
- read 0。テスト用 `test_menu.xml` で設定されるのみ。

### 2.3 `repeatvertical`（set 48）/ `repeathorizontal`（set 27）
```
menus/book_menu.xml:388              <repeatvertical> &true; </repeatvertical>
menus/chargen/class_menu.xml:482     <repeatvertical> &true; </repeatvertical>
menus/chargen/race_sex_menu.xml:566  <repeathorizontal> &true; </repeathorizontal>
…（`&true;`=2.0 を設定するのみ。read 0）
```

### 2.4 `clicked`（read 218、`ref`/`copy`）
```
menus/book_menu.xml:26  <xbuttonb>  <ref src="book_exit"  trait="clicked"/> </xbuttonb>
menus/book_menu.xml:27  <xbuttonx>  <ref src="book_take"  trait="clicked"/> </xbuttonx>
menus/book_menu.xml:28  <xbuttonlt> <ref src="book_prev"  trait="clicked"/> </xbuttonlt>
```
- `clicked` は **`ref` 演算子**（他 tile の trait 値参照）で消費される。エンジンが 0xFE1 を書く（後述）。

## 3. ボタン発火の経路（slot 解決 → 実際の呼び出し）

### 3.1 trait 値の解決（id が唯一の鍵）

- `GetFloat(tile, id)` `0x588BD0`: `tile+0x18` の slot リストを辿り **`WORD [slot+0x18] == id`** の slot の **`[slot+0x4]`(float)** を返す（無ければ `0.0`）。
  ```
  588bd0: mov eax,[ecx+0x18]        ; tile+0x18 = slot list head
  588be6: movzx ecx,WORD [edx+0x18] ; slot id
  588bea: cmp ecx,esi               ; == arg id ?
  588bfc: fld DWORD PTR [edx+0x4]   ; return slot value
  588bf6: fldz                      ; not found -> 0.0
  ```
- `0x58B220(this, id)` は同型の **find-or-create**（`SetFloat` `0x58CEB0` が `push id; call 0x58B220` → `0x58CA00`）。
- → **eval 時は name は残らず id だけ**（`+0x18`(word)）。v790 の経路を補強（2 例目）。

### 3.2 実際のボタン発火 = `id`(0xFA8) → メニュー cmd テーブル（**`clickedfunc` ではない**）

- クリックハンドラ（`0x57FC27`〜、`esi`=menu）:
  ```
  57fc27: cmp eax,0xfe1             ; trait == clicked ?
  57fc32: push 0xfe5 ; GetFloat(0xFE5=clicksound) ; call 0x57de50（再生）
  57fc50: push 0xfe2 ; GetFloat(0xFE2=clickcountbefore) ; +1.0
  57fc70: push 0xfe3 ; SetFloat(0xFE3=clickcountafter) = before + 1
  57fc80: push 0xfe1 ; SetFloat(0xFE1=clicked) = 1
  57fc92: push 0xfe1 ; SetFloat(0xFE1=clicked) = 0
  57fc9e: call 0x5898f0             ; メニュー cmd テーブル取得 -> ebp
  57fcab: push 0xfa8 ; GetFloat(0xFA8=id) ; f2i
  57fcbf: mov edx,[ebx]             ; ebx = vtable + 0xC
  57fcc4: call edx                  ; cmd_table[id](this=ebp, id)
  ```
- 別経路 `0x57FBF1` も同型（`xdefault`(0xFF0) 分岐後 `[vtable+0x10]` を `id` 付きで呼ぶ）。
- → **ボタン発火は `id`(0xFA8) を引数に、メニューのコマンドテーブル（vtable `+0xC` / `+0x10`）を呼ぶ**。`clickedfunc` はこの経路に現れない。
- → **`clickedfunc` は「ボタン発火の中心」ではない**（dead。C++ 即値も XML も 0）。

### 3.3 eval 演算子の列挙（`0x58C381`/`0x58C595` 以外）

- dispatch `0x58C33E`（`cmp ecx,0x7D1` / `jg 0x58C411`、`0x58C411 lea eax,[ecx-0x7D2]`、jump table `0x58C998`）。トークン登録列 `0x58A6F0-0x58A960`（`push <token>; push <name>; call 0x58A0A0`）＋ `s56_xml_onlyif.md` §1.3。

| token | 演算子 | 実装 |
|---|---|---|
| `0x7D1` | `copy` | `0x58C381` |
| `0x7D2` | `add` | — |
| `0x7D3` | `sub` | — |
| `0x7D4` | `mul`(mult) | — |
| `0x7D5` | `div` | — |
| `0x7D6` | `rand` | — |
| `0x7D7` | `user` | **ハンドラ無し**（"Unknown action enumeration" ログのみ） |
| `0x7D8` | `gt` | `0x58C4DD` |
| `0x7D9` | `gte` | `0x58C50B` |
| `0x7DA` | `eq` | `0x58C539` |
| `0x7DB` | `lte` | `0x58C567` |
| `0x7DC` | `lt` | `0x58C595` |
| `0x7DD` | `min` | — |
| `0x7DE` | `max` | — |
| `0x7DF` | `and` | `0x58C613` |
| `0x7E0` | `or` | `0x58C651` |
| `0x7E1` | `neq` | `0x58C68F` |
| `0x7E2` | `mod` | — |
| `0x7E3` | `floor`(trunc) | `0x58C720` |
| `0x7E4` | `abs` | — |
| `0x7E5` | `onlyif` | `0x58C798` |
| `0x7E6` | `onlyifnot` | `0x58C7B6` |
| `0x7E7` | `ln` | `call 0x986B80` |
| `0x7E8` | `log` | `call 0x986CD0` |
| `0x7E9` | `ceil` | — |
| `0x7EA` | `not` | `0x58C4B5` |
| `0x7EB` | `ref` | `<ref .../>`（他 tile の trait 参照） |

- `clicked` の消費に使われるのは **`ref`(0x7EB)** と `copy`(0x7D1)。「—」は token 登録は確認したがハンドラ本体アドレスを本便で個別確認していないもの（`s56` は `add`=0x58C5D0 帯を例示）。

## 4. `linecount` と `0x591600`（TileImage render）

- `linecount`(0xFEE) の site は **登録 1 件のみ**（`0x58AB60 push 0xFEE`）。`0x591600`（TileImage::render）は `0xFEE` を読まない。→ **接続なし**（実効無し）。

## 5. 文書 vs コード（UESP `Unused` 節）

| trait | 文書（UESP `:591-603`） | コード（本便） | 判定 |
|---|---|---|---|
| `clickedfunc` | Unused（"never actually used"） | C++ 0 / XML 0 | **一致**（dead） |
| `linecount` | Unused | C++ 0 / XML 0 | **一致**（dead） |
| `repeathorizontal` | Unused | C++ 0 / XML read 0（set 27 のみ） | **一致**（dead） |
| `repeatvertical` | Unused | C++ 0 / XML read 0（set 48 のみ） | **一致**（dead） |
| `returnvalue` | Unused | C++ 0 / XML read 0（set 2 のみ） | **一致**（dead） |

- **5 件すべて一致**（乖離なし）。「set されているが read されない」は文書の "Unused" と整合（set 側はノード生成のみで実効なし）。

## 陰性対照

- 走査器は生存: `clickedfunc`/`linecount` は XML 0・即値 1（登録）を検出。同時に `clicked`（read 218）/`clicksound`（C++ 5）/`focusinset`（C++ 11）を非 0 として観測 → 両側を同一手法で。
- `0x588BD0`/`0x58B220` の `[slot+0x18]==id` 一致は v790 と同一機構（独立 2 例目）。

## 未確認

- メニュー cmd テーブル（`vtable+0xC` / `+0x10`）の各 id ハンドラ一覧（本便は dispatch site を 2 本確認。ハンドラ表そのものは未列挙）。
- `0x5898F0` の戻り `ebp` のクラス名。

## 来歴

- ユーザー指示 2026-12-09（v790 の残り census 盲点）。XML = `menus/` 実測、C++ = `/tmp/opencode/objdump_text.txt` 実読（`0x588BD0`/`0x58B220`/`0x57FC27`/`0x57FBF1`/`0x58A6F0-0x58A960`/`0x58A9EA`）。`app/` 非接触・読み取り専用。
