# v701 — クリックの発火タイミング（DOWN / UP）（#234 ③）

- 対象チケット: **#234 ③**。port はタブを DOWN で遷移するため marker が見えない。原作が DOWN か UP かで遷移タイミングと hover の前後関係が決まる。
- 対象アーティファクト: `Oblivion.exe` v1.2.0416（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`、`D:\re\v701_probe1.py`、EXIT=0）。**GhidraMCP は起動インスタンス無し**。`FUN_005821F0`（`0x5821F0..`）を直デコード（次 head `0x583C30`）。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。根拠は `0xXXXXXX [capstone]`。
- 関連既存裁定: `tmp/re/v690_disablefade_mouseover.md` §f（`clicked` パルス＝`FUN_005821F0`）／`v683_mouseover_any.md`／`v686_button_feedback.md`／`v366_credits_unlock_esc_ruling.md`（`FUN_004031E0` の signature）／`v184_engine_small_residuals.md`（DirectInput 状態配列）。

---

## 事実

### 0. 骨子

- `clicked`(`0xfe1`) は **`FUN_005821F0` 内の一時パルス**（`=1`→`=0`）。**同じ call 内**で `id(0xfa8)` を読んで `vtable+0xc`（コマンド送出）を呼ぶ → **遷移・画面切替はクリック検出と同一フレーム**。
- `mouseover`(`0xfdd`) と `clicked`(`0xfe1`) は **同一関数内だが別 trait・別サイト**。`mouseover` は hit-test 由来で毎フレーム書かれ、押下非依存。
- クリック塊のゲートは入力クエリ `FUN_004031E0`（ボタン状態配列 `[mgr+0x1B2C]`/`[mgr+0x1B40]` のビット）に依存。**DOWN/UP のエッジ方向は [未確定]**（下記）。

### 1. `clicked` パルスと送出（`0x5825AC..0x58262E`）

```
005825AC  68e20f0000   push 0xfe2           ; clickcountbefore
005825B1  e81a660000   call 0x588bd0        ; GetTrait(clickcountbefore)
005825B6  dc0528f9a200 fadd qword [0xa2f928] ; +1.0（0xA2F928=1.0 [python]）
005825CE  68e30f0000   push 0xfe3           ; clickcountafter
005825D3  e8d8a80000   call 0x58ceb0        ; SetFloat(clickcountafter, +1)
005825D8  d9e8         fld1
005825E4  68e10f0000   push 0xfe1           ; clicked
005825E9  e8c2a80000   call 0x58ceb0        ; SetFloat(clicked, 1.0)
005825EE  d9ee         fldz
005825FA  68e10f0000   push 0xfe1
005825FF  e8aca80000   call 0x58ceb0        ; SetFloat(clicked, 0.0)
00582604  8b8e98000000 mov ecx,[esi+0x98]   ; タイル
0058260A  8b969c000000 mov edx,[esi+0x9c]
00582618  83c70c       add edi, 0xc          ; vtbl+0xc
0058261B  e8b0650000   call 0x588bd0        ; GetTrait(id=0xfa8)
00582620  e89b024000   call 0x9828c0        ; float->int
0058262E  ffd0         call eax              ; ★ コマンド送出（遷移）
```
- **`clicked=1`→`clicked=0` は分岐なしで連続**（`0x5825E4`/`0x5825FA`）。1 の状態が次フレームに残らない一時パルス（v690 §f を再確認）。
- 直後に **同一 call 内で `id(0xfa8)` → `vtable+0xc` を呼ぶ** → クリックの送出は検出と**同一フレーム** `[確定(命令)]`。

### 2. クリック塊のゲート（`0x58251B..0x582569`）

```
0058251B  397c2448   cmp [esp+0x48], edi ; je 0x58264f   ; ゲートA（入力）
00582525  39be9c000000 cmp [esi+0x9c], edi ; je 0x58263f ; 押下タイル≠0
00582531  8b86a0000000 mov eax,[esi+0xa0] ; test; je 0x582547
0058253B  3b8698000000 cmp eax,[esi+0x98] ; jne 0x58263f  ; prev hover == hover か
00582547  ... push 0xfa8 ; call 0x588b50 ; test; je 0x58263f ; trait 有無
0058255F  8b8e9c000000 mov ecx,[esi+0x9c] ; cmp [ecx+0x24],1 ; jne 0x58263f
```
- `[esi+0x98]` = 現 hover タイル、`[esi+0x9c]` = 前フレームのタイル（`0x5826C3`/`0x5826D1` で更新）、`[esi+0xa0]` = ドラッグ判定系。
- ゲートA `[esp+0x48]` は入力クエリの結果。**`[esp+0x48]` の供給命令は本関数内で `0x582CA9` 以降にしか見当たらず、`0x58251B` 到達経路での設定箇所を特定できていない**（後述 [未確定]）。

### 3. 入力クエリ `FUN_004031E0`（`id`/`mode` でボタン状態を読む）

```
005823AA  6a01 57  mov... push 1 ; push 0 ; ecx=ebx ; call 0x4031e0 → eax ; mov [esp+0x54],eax
005823B8  6a02 57         push 2 ; push 0 ; call 0x4031e0 → eax ; mov [esp+0x50],eax
005823C5  6a00 57         push 0 ; push 0 ; call 0x4031e0 → eax ; mov [esp+0x54],eax ; cmp eax,0
```
- `ecx = ebx = [0xB33398]+0x20`（入力マネージャ）。`FUN_004031E0(ecx, id, mode)` は `[id + ecx + 0x1B2C]` / `[id + ecx + 0x1B40]` の `test 0x80`（v366 §input: id0/1=マウスボタン、mode0..4、**mode4=2 配列 XOR の変化検出**）。
- クリック塊のゲートA 直前で、`(id=1,mode=0)`・`(id=2,mode=0)`・`(id=0,mode=0)` の 3 クエリを取り、`[esp+0x54]`（=最後の id=0 の結果）が `0x582491` の分岐に使われる。
- → **クリックのゲートは「入力ボタンの状態クエリ」に接続している** `[確定(命令)]`。**mode=0 が「現フレーム押下中」か「前フレーム押下」かは未確定**（配列 `[+0x1B2C]`/`[+0x1B40]` のどちらが current か、その更新命令を本裁定で踏んでいない）。

### 4. 関数の呼出し元（per-frame 更新）

- `FUN_005821F0` の E8 呼出し元は `FUN_00579CF0` / `FUN_005AB980` / `FUN_005B8DC0`（v690 §e、probe `v690_3`）＝**menu の per-frame 更新**に同居。`FUN_00583F40`（フェード駆動）もこれらから呼ばれる。
- 先頭で `[0xB33398]+0x20`（入力マネージャ）を取り、`FUN_005A6040`/`FUN_005A82D0` を呼ぶ（`0x582249`/`0x582251`）＝入力更新系。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `clicked` を立てるイベント（DOWN/UP・フレーム順序） | `FUN_005821F0`（per-frame）内の一時パルス `=1→=0`。**DOWN/UP のエッジ方向は [未確定]** | §1/§3 | `[部分確定]` |
| `mouseover` と `clicked` の前後 | **別 trait・別サイト**。`mouseover` は hit-test 由来で毎フレーム、押下非依存。`clicked` はパルス | §1/§2、v690 §e | `[確定(命令)]` |
| 遷移・切替が同一フレームか次フレームか | **同一フレーム**（`clicked` パルスと同じ call 内で `id→vtable+0xc` 送出） | §1（`0x582604`-`0x58262E`） | `[確定(命令)]` |
| クリックのゲート | 入力ボタン状態クエリ `FUN_004031E0` ＋ 押下タイル `[esi+0x9c]` ＋ hover 一致 | §2/§3 | `[部分確定]` |

---

## 陰性対照

- **NC-1（hover は立つが clicked は立たない＝押したまま移動）** `[確定(命令)+XML]`: `mouseover`（`0x5826F9`）と `clicked`（`0x5825E4`）は別サイト。行外へ move すると hit-test（`0x582406 call 0x581390`）の新タイルが変わり、旧 hover に `mouseover=0`（`0x58267D push 0xfdd`）。`clicked` は `[esi+0x9c]`（前フレーム タイル）と `[esi+0x98]`（hover）の一致ゲートで抑止（`0x58253B cmp eax,[esi+0x98]; jne 0x58263f`）→ **押したまま行外では clicked も遷移もしない**（v690 §h の `mouseover=0` と整合）。成立。
- **NC-2（同一フレームで hover と click が両方立つケースがある）** `[確定(命令)]`: 押下タイル==hover のときは `mouseover=1`（`0x5826F9`）と `clicked=1`（`0x5825E4`）が同一 call 内で両立し得る（`[esi+0x98]==[esi+0x9c]`）。→ 「hover と click は排他」ではないことの対照。

---

## 未確定

- **クリックのエッジ方向（DOWN か UP か）**。`FUN_004031E0(_, id, mode=0)` が「現フレーム押下中」（level）か「前フレーム押下」（前状態配列）かは、状態配列 `[mgr+0x1B2C]` / `[mgr+0x1B40]` の**更新命令**（DirectInput `GetDeviceState` の書き込み先と前フレーム複製）を踏むまで決まらない。**次 probe 候補**: `FUN_004031E0` の id0..4 分岐と `[mgr+0x1B2C]`/`[+0x1B40]` の書手（v184 の `FUN_004046A0` パッド poll・`0x404150` 入力初期化の近傍）。否定条件: どちらの配列も「現フレーム値」なら level、片方が前フレームなら mode0 はエッジ/前状態依存。
- **ゲートA `[esp+0x48]` の供給命令**。`0x58251B` 到達経路で `[esp+0x48]` への書込を本裁定で特定できなかった（本関数内の書込は `0x582CA9`/`0x5830E0`/`0x583133` のみ＝後方）。**直デコードの分岐合流の取り違え**の可能性（v686 §未確定 と同種）。
- `FUN_005A6040`/`FUN_005A82D0`（関数先頭の入力更新系）の identity と、`[esp+0x48]` への関与。

## 来歴

- 2026-12-07 起票・取得。probe `D:\re\v701_probe1.py`（`FUN_005821F0` 全域直デコード・`FUN_004031E0`/`FUN_00403190` 逆アセンブル・`0xA2F928` 定数検算）。**EXIT=0**。GhidraMCP は起動インスタンス無し（`list_instances`）。`%TEMP%` 不使用。
- 本裁定は v690 §f を「同一フレーム送出」まで進め、**DOWN/UP のエッジ方向は次 probe 送り**（[未確定]）。`#234` ③ の Unit A（clip）の採否は v702 が決める。
