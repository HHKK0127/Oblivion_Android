id: v576
title: v576 — V-575-1 の探索（[未確定] 継続）: entity 機構の確定と「open 成功呼び出しの全系統未検出」矛盾の記録（ai-todo #166 フォロー）
claim: 判定: [確定(命令)] / [部分確定] / [未確定]
status: confirmed
kind: 裁定
targets: 0xFA2, 0x42703E, 0x587D20, 0x591C50, 0x2710, 0x58B040, 0x58BEE0, 0x58D2F0, 0xB13BC4, 0x588EF0, 0x589F20, 0x58A0A0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-11-19
split: none
claims:
  - {target: 0x58A0A0, status: hypothesis, text: "| XML エンティティ機構の実体 | **[確定(命令)]** | **setter `0x58A0A0`**（名前先頭で `&`=0x1B グループ／`_`=0 グループ／英字＝A-Z 索引に分岐 → `malloc(0x10)` ノード → `0x589EB0` で name/value 連結 → ヘッド `[0xB13BC4]` へ insert）。**E8 callers は `0x58A1C0` の1関数・223 箇所**＝**entity 初期化を一括で行う定義関数**（`&class;`＝4002・`&HUDMainMenu;`＝0x3EC 等を含む 223 個）。 |"}
  - {target: 0x58B040, status: hypothesis, text: "| entity の読み手（resolver） | **[確定(命令)]** | **`0x58B040(name, id)`**: `&` 先頭→バケット（先頭文字索引・`0x1B<<4`＝16B ノード歩き）→ `0x9836C9` strcmp。**未登録なら `id==-1` のとき `word[0xB13BCE]+0x2710(=10000)` を採番**し `malloc(0x10)`＋`0x4028D0` str.Set＋`0x589F20(obj,name,id)` で作成。**callers は2関数のみ**: `0x58BEE0`@`0x58C23C`／`0x58D2F0`@`0x58D356`。 |"}
  - {target: 0x58BEE0, status: hypothesis, text: "| その2消費者の役割 | **[部分確定]** | `0x58BEE0` 内: **`'%s%i'` 連番名合成→`fldz`→`push -1` resolve（＝新規作成型）**→ノード挿入 `0x58B220`→`0x58CA00`（テンプレ/ノード複製系）。`0x58D2F0` 内: `0x588EF0`→f2i→resolve（**XML 属性値の entity 解決系**）。→ **entity の消費者はこの2関数＝XML 実行系**。 |"}
  - {target: 0xFA2, status: hypothesis, text: "| `TileMenu::open` 成功呼び出し（a1=0xFA2） | **[未確定]（矛盾を記録）** | **`.text` 全域で `0xFA2`(=a2 0f 00 00) の出現は3件のみ**: ①`0x58A9A7`（entity 登録 `push 0xfa2`）②`0x591C54`（open 内 `cmp [esp+4],0xfa2` の即値）③`0x42703E`（**`a2`＝`mov al,[imm32]` moffs オペコード or 境界ズレ**・land decode 失敗で実体未確定）。**`mov` 形式・`mov [mem],imm` 形式も含め「0xFA2 を渡す呼び出し側」は存在しない**。**E8/E9 併走査で `0x591C50` への直接呼び出し＝0 件（vtable 経由のみ）**、`0x587D20`（生成 switch）への呼出＝**open 内 `0x591C76` の1件のみ（E9 も0件）**。 |"}
  - {target: 0x587D20, status: hypothesis, text: "| 矛盾の内容 | **[未確定]** | **① メニュー生成（`0x587D20`）は open 内からしか呼ばれない（E8/E9 完全）② open の成功パスは a1==0xFA2 固定 ③ 0xFA2 を渡す呼び出し側が全系統で存在しない** → この3命題は同時に真にできない。**(a) `0x42703E` の実体、(b) `ff /2` indirect call の全 modrm+SIB+disp 完全列挙（従来は mod=01/10 のみ）、(c) `cmp [esp+4]` の引数規約再検証（`ret 0xc` の3引数と a1/a2 の対応）**のいずれかで解消する。→ **残点を V-576-1 に再定義【中】**。 |"}
  - {target: 0x587D20, status: hypothesis, text: "1. **E8 走査だけでは tail-`jmp`（E9）経由を見逃す** — 本裁定で **E9 併走査を追加し `0x587D20`/`0x591C50`/`0x591B70` の全系統を再検証**（結果: E9 は0件＝E9 ではなかったが、**併走査しないと確定できない**）。→ 以後の「callers 全走査」は **E8+E9 のセットが標準**。"}
  - {target: 0xFA2, status: hypothesis, text: "4. **`a2` は `mov al, moffs` オペコード**でもあり得る（`0xFA2` バイト列走査で境界ずれと混同し得る）→ **4バイト列走査は必ず size 付き逐語で命令境界を確認**。"}
  - {target: 0x42703E, status: hypothesis, text: "| **V-576-1** | **open 成功呼び出しの矛盾解消**: (a) `0x42703E` の実体（`mov al,[0xFA2]` か境界ずれか）／(b) `ff /2` の**全 modrm+SIB+disp 完全列挙**で `call [x+0x14]` を網羅／(c) `0x591C50` の引数規約（`ret 0xc`・a1/a2 対応、もしくは `cmp [esp+4]` の再解釈） | **中**（V-575-1 を再定義して継承） |"}
  - {target: 0x58BEE0, status: hypothesis, text: "| V-576-2 | `0x58BEE0`（連番名テンプレ展開）と `0x58D2F0`（XML 値解決）の完全同定＝**entity 223 個の実行時消費者の全容** | 中 |"}
  - {target: 0x58B040, status: hypothesis, text: "| V-576-3 | `0x58B040` の id 採番 `word[0xB13BCE]+0x2710`（10000〜）とノード配列 `0xB3B0B0`（16B/ノード・atexit `0x589880`/0x1c/0x10）の構造 | 低 |"}
  - {target: 0x58A0A0, status: hypothesis, text: "`v576_1`（setter `0x58A0A0` decode＝`&`/`_`/英字分岐・`[0xB13BC4]` insert・callers＝`0x58A1C0`×223）／`v576_2`（`[0xB13BC4]` refs＝3・getter 候補 `0x58B040` head・atexit `0xA24A40`＝`[0xB3B0B0]` ノード配列）／`v576_3`（getter callers＝2関数・getter 後半＝id 採番 `+0x2710`・`0x589F20`）／`v576_4`（2 consumer の文脈＝`'%s%i'` 連番／`0x588EF0` f2i）／`v576_5`（**2段 vtable call `mov reg,[reg+0x14];call reg`＝331件**・UI menu 系 head 分布・contexts 25件）／`v576_6`（**`0xFA2` バイト列全走査＝3件**）／`v576_7`（**E8+E9 併走査＝`0x587D20` は open 内1件のみ・`0x591C50` 直接0件・`0x42703E` 実体 land 失敗**）。全 7 本 EXIT=0。"}
値表: claims.tsv#33035-33045, targets.tsv

# v576 — V-575-1 の探索（[未確定] 継続）: entity 機構の確定と「open 成功呼び出しの全系統未検出」矛盾の記録（ai-todo #166 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v576_1〜v576_7**・7本 全 EXIT=0）。
先行: `tmp/re/v575_common_open_noop_ruling.md`（V-575-1 の起票元）
判定: `[確定(命令)]` / `[部分確定]` / `[未確定]`

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| XML エンティティ機構の実体 | **[確定(命令)]** | **setter `0x58A0A0`**（名前先頭で `&`=0x1B グループ／`_`=0 グループ／英字＝A-Z 索引に分岐 → `malloc(0x10)` ノード → `0x589EB0` で name/value 連結 → ヘッド `[0xB13BC4]` へ insert）。**E8 callers は `0x58A1C0` の1関数・223 箇所**＝**entity 初期化を一括で行う定義関数**（`&class;`＝4002・`&HUDMainMenu;`＝0x3EC 等を含む 223 個）。 |
| entity の読み手（resolver） | **[確定(命令)]** | **`0x58B040(name, id)`**: `&` 先頭→バケット（先頭文字索引・`0x1B<<4`＝16B ノード歩き）→ `0x9836C9` strcmp。**未登録なら `id==-1` のとき `word[0xB13BCE]+0x2710(=10000)` を採番**し `malloc(0x10)`＋`0x4028D0` str.Set＋`0x589F20(obj,name,id)` で作成。**callers は2関数のみ**: `0x58BEE0`@`0x58C23C`／`0x58D2F0`@`0x58D356`。 |
| その2消費者の役割 | **[部分確定]** | `0x58BEE0` 内: **`'%s%i'` 連番名合成→`fldz`→`push -1` resolve（＝新規作成型）**→ノード挿入 `0x58B220`→`0x58CA00`（テンプレ/ノード複製系）。`0x58D2F0` 内: `0x588EF0`→f2i→resolve（**XML 属性値の entity 解決系**）。→ **entity の消費者はこの2関数＝XML 実行系**。 |
| `TileMenu::open` 成功呼び出し（a1=0xFA2） | **[未確定]（矛盾を記録）** | **`.text` 全域で `0xFA2`(=a2 0f 00 00) の出現は3件のみ**: ①`0x58A9A7`（entity 登録 `push 0xfa2`）②`0x591C54`（open 内 `cmp [esp+4],0xfa2` の即値）③`0x42703E`（**`a2`＝`mov al,[imm32]` moffs オペコード or 境界ズレ**・land decode 失敗で実体未確定）。**`mov` 形式・`mov [mem],imm` 形式も含め「0xFA2 を渡す呼び出し側」は存在しない**。**E8/E9 併走査で `0x591C50` への直接呼び出し＝0 件（vtable 経由のみ）**、`0x587D20`（生成 switch）への呼出＝**open 内 `0x591C76` の1件のみ（E9 も0件）**。 |
| 矛盾の内容 | **[未確定]** | **① メニュー生成（`0x587D20`）は open 内からしか呼ばれない（E8/E9 完全）② open の成功パスは a1==0xFA2 固定 ③ 0xFA2 を渡す呼び出し側が全系統で存在しない** → この3命題は同時に真にできない。**(a) `0x42703E` の実体、(b) `ff /2` indirect call の全 modrm+SIB+disp 完全列挙（従来は mod=01/10 のみ）、(c) `cmp [esp+4]` の引数規約再検証（`ret 0xc` の3引数と a1/a2 の対応）**のいずれかで解消する。→ **残点を V-576-1 に再定義【中】**。 |

---

## 2. 教訓（システム的見落としの型）

1. **E8 走査だけでは tail-`jmp`（E9）経由を見逃す** — 本裁定で **E9 併走査を追加し `0x587D20`/`0x591C50`/`0x591B70` の全系統を再検証**（結果: E9 は0件＝E9 ではなかったが、**併走査しないと確定できない**）。→ 以後の「callers 全走査」は **E8+E9 のセットが標準**。
2. **`ff /2`（call indirect）は mod=01/10 の disp 形式だけ走査すると SIB（`ff 14 xx`）と `ff 15`(disp32) が抜ける**（v575 で補完、本裁定でも再確認）。
3. **`push imm32`/`mov reg,imm`/`mov [mem],imm` の3系統を全部やっても即値が3件なら「変数経由 or 別系統」**（v573→v575→v576 で3回連続の negative 手法、今回も矛盾検出に奏功）。
4. **`a2` は `mov al, moffs` オペコード**でもあり得る（`0xFA2` バイト列走査で境界ずれと混同し得る）→ **4バイト列走査は必ず size 付き逐語で命令境界を確認**。

---

## 3. 残点

| ID | 内容 | 重要度 |
|---|---|---|
| **V-576-1** | **open 成功呼び出しの矛盾解消**: (a) `0x42703E` の実体（`mov al,[0xFA2]` か境界ずれか）／(b) `ff /2` の**全 modrm+SIB+disp 完全列挙**で `call [x+0x14]` を網羅／(c) `0x591C50` の引数規約（`ret 0xc`・a1/a2 対応、もしくは `cmp [esp+4]` の再解釈） | **中**（V-575-1 を再定義して継承） |
| V-576-2 | `0x58BEE0`（連番名テンプレ展開）と `0x58D2F0`（XML 値解決）の完全同定＝**entity 223 個の実行時消費者の全容** | 中 |
| V-576-3 | `0x58B040` の id 採番 `word[0xB13BCE]+0x2710`（10000〜）とノード配列 `0xB3B0B0`（16B/ノード・atexit `0x589880`/0x1c/0x10）の構造 | 低 |

---

## 4. probe 一覧

`v576_1`（setter `0x58A0A0` decode＝`&`/`_`/英字分岐・`[0xB13BC4]` insert・callers＝`0x58A1C0`×223）／`v576_2`（`[0xB13BC4]` refs＝3・getter 候補 `0x58B040` head・atexit `0xA24A40`＝`[0xB3B0B0]` ノード配列）／`v576_3`（getter callers＝2関数・getter 後半＝id 採番 `+0x2710`・`0x589F20`）／`v576_4`（2 consumer の文脈＝`'%s%i'` 連番／`0x588EF0` f2i）／`v576_5`（**2段 vtable call `mov reg,[reg+0x14];call reg`＝331件**・UI menu 系 head 分布・contexts 25件）／`v576_6`（**`0xFA2` バイト列全走査＝3件**）／`v576_7`（**E8+E9 併走査＝`0x587D20` は open 内1件のみ・`0x591C50` 直接0件・`0x42703E` 実体 land 失敗**）。全 7 本 EXIT=0。
