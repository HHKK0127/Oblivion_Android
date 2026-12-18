id: v769
title: v769 名前の「変更なし」判定 — chargen 名前確定
claim: 3. 「変更なし」判定 [確定(5CCAF4)]: **あり**。比較相手 = **[0xB39440] の文字列 = sEnterName「Enter character name.」（プレースホルダ＝既定値）**。入力名（tile 0xFDE の GetString）と strcmp（5CCAF4 call 0x9
status: confirmed
kind: 確定
targets: 0xb39440, 0x5C30C0, 0x98539F, 0x170, 0xFDE, 0x4DA2A0, 0x4028D0, 0x579C10, 0x580120, 0x588C10, 0x5C9CD0, 0x9F7B30
evidence: 確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`。`Get-FileHash -Algorithm MD5` = `CDD2F0C5EFF198D4F26B7B5B54CE4930`（ImageBase `0x400000`・7898624 B）。D: の 9p が断線していたため Windows 側 `powershell.exe` 経由で読んだ（v774 と同症状）。zword は同一 md5 の `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 一致確認済）を使用。"}
  - {target: 0xA6D398, status: hypothesis, text: "- 関数境界: zword `function_at 5CC200` → extent **`5CC200`..`5CEB70`**（size 10608, prologue）。objdump の `5cc200` 開始と一致。vtable 先頭 = `0xA6D398`（data_pointer → `5CC200`）。"}
  - {target: 0x5A, status: hypothesis, text: "- 通知 id 分岐: `5CC277 cmp ebx,0x5A` / `5CC27A jne 5CC8BA`。id `0x5A` は `5CC280` の float 比較列を経て **`5CCA77`**（name バンド）へ着地。"}
  - {target: 0x16, status: hypothesis, text: "- `5CCA7F mov BYTE PTR [esp+0x16],0x1`（flag 初期 1）"}
  - {target: 0x588C10, status: hypothesis, text: "- `5CCA86 call 0x588C10`（`GetString(tile,0xFDE)`）→ `5CCA90`.. strlen、`5CCAA0`..`5CCADD` 空白走査、`5CCAB3 mov BYTE PTR [esp+0x12],bl`（bl=0, 非スペース発見で 0）"}
  - {target: 0xb39440, status: hypothesis, text: "- `5CCAE2 mov edi,ds:0xb39440` / `5CCAED call 0x588C10`（入力名）/ **`5CCAF4 call 0x98539F`**（文字列比較・`__mbscmp` 系）/ **`5CCAFE je 5CCBB7`**"}
  - {target: 0x12, status: hypothesis, text: "- `5CCB04 cmp BYTE PTR [esp+0x12],bl` / `5CCB08 jne 5CCBB7`"}
  - {target: 0x402E30, status: hypothesis, text: "- 成功側 `5CCB0E`..: `5CCB7C call 0x402E30`（sprintf 書式 `0xA6B4D8`=`\"%s %s?\"`）/ `5CCB9C call 0x579C10`（callback `0x5C2BA0`）"}
  - {target: 0xb39438, status: hypothesis, text: "- エラー側 `5CCBB7`: `5CCBBC mov ecx,ds:0xb39438` / `5CCBC8 call 0x579C10`（=v722 の site）/ `5CCBE2 ret 0x8`"}
  - {target: 0x5C30C0, status: hypothesis, text: "- 名前書込み関数 **`0x5C30C0`**（engine）:"}
  - {target: 0x580120, status: hypothesis, text: "- `5C30CA call 0x580120`（editor 表示文字列）/ `5C30D8 call 0x58CED0`（`SetString(tile,0xFDE,表示)` = UI 反映）"}
  - {target: 0x170, status: hypothesis, text: "- `5C30E5 mov edx,[eax+0x170]` / `5C30EB call edx`（`[player vfunc+0x170()]`）"}
  - {target: 0x438DB0, status: hypothesis, text: "- `5C30F5 call 0x438DB0`（editor `+0x18` 生入力）"}
  - {target: 0xA4, status: hypothesis, text: "- **`5C30FD lea ecx,[edi+0xA4]`** / **`5C3103 call 0x4028D0`**（文字列 Set, `[player vfunc+0x170()]+0xA4` = TESFullName.name）"}
  - {target: 0x5C30C0, status: hypothesis, text: "- `0x5C30C0` の呼び出し元（`FUN_005CC200` 内, grep 実測 2 件）: **`5CC272`**（editor active の通知前置・無条件）と **`5CC8B5`**（id=`0x0A`）。"}
  - {target: 0xB39430, status: hypothesis, text: "- グローバル `0xB39430`..`0xB39460`: BSS 上の 8 B オブジェクト。init thunk（`0x9F7AF0` 帯）が ctor `0x419A70` で `{dword0=arg2, dword1=arg1}` に格納（`419AA0 mov [esi+4],arg1` / `419AA3 mov [esi],arg2`、`419A98`=`arg1`,`419A9C`=`arg2`）。対になる destructor thunk は `0xA22F80` 帯。"}
  - {target: 0x52667C, status: hypothesis, text: "- `B39430` ← arg2=`0x52667C`(.text ポインタ) / arg1=\"iHairColor15\""}
  - {target: 0xA63AF4, status: hypothesis, text: "- 文字列リテラル: `0xA63AF4`=\"sEnterName\" / `0xA63B00`=\"Enter character name.\" / `0xA63ABC`=\"sNoNameCharacter\" / `0xA63AD0`=\"You must first enter a valid name.\" / `0xA6B4D8`=`\"%s %s?\"`"}
  - {target: 0xB39440, status: hypothesis, text: "- `0xB39440` の静的書込みは init thunk `0x9F7B30` のみ（`findstr` で全参照 = 読 3〔`5CBC60`/`5CCAE2`/`5CCBBC`〕+ thunk 2〔`9F7B3A`/`0xA22FA0`〕）→ 実行時書換なしの定数。"}
  - {target: 0x5A, status: hypothesis, text: "- 1. 確定ハンドラ `[確定(5CCA77)]`: id `0x5A` の name バンド = `5CCA77`（`5CC277`→`5CC280` 列→`5CCA77`）。"}
  - {target: 005CC200, status: hypothesis, text: "- 2. 書込み先 `[確定(5C30FD)][確定(5C3103)]`: 確定ハンドラ `5CCA77` 自体は**名前を書かない**（engine 書出 0）。名前書込みは `FUN_005CC200` 内 `5CC272`（editor active 前置・無条件）→ `0x5C30C0` → **`[player vfunc+0x170()]+0xA4`**（プレイヤー名フィールド = TESFullName.name、別バッファではない）。書込み命令アドレス = **`5C30FD`**（`lea ecx,[edi+0xA4]`）/ **`5C3103`**（`call 0x4028D0`）。UI 側は `5C30D8`（tile `0xFDE`）。"}
  - {target: 0xB39440, status: hypothesis, text: "- 3. 「変更なし」判定 `[確定(5CCAF4)]`: **あり**。比較相手 = **`[0xB39440]` の文字列 = sEnterName「Enter character name.」（プレースホルダ＝既定値）**。入力名（tile `0xFDE` の `GetString`）と `strcmp`（`5CCAF4 call 0x98539F`）。一致（=既定のまま）→ `5CCBB7`（エラー通知）。加えて flag `5CCB04`（`[esp+0x12]`、空/全空白で非 0）→ `5CCBB7`。**保存済み名との比較ではない**（保存名 getter `0x4DA2A0` は name バンドに不在）。**FUN_005CC200 内の `call 0x98539F` は `5CCAF4` の 1 件のみ**。"}
  - {target: 0xB39430, status: hypothesis, text: "- 6. 近傍確認 `[確定]`: `0xB39430`..`B39460` の 6 個のうち name 系は **`B39438`（sNoNameCharacter=エラー文）と `B39440`（sEnterName=比較相手）の 2 個のみ**。`B39430`（iHairColor15 + .text ptr）/ `B39448` / `B39450` / `B39458` / `B39460` は name 非関連（face メッセージ・journal 見出し・hair color）。"}
  - {target: 005CC200, status: hypothesis, text: "- 陽性: `FUN_005CC200`（行 `659130`..`662323`）内の `call 0x98539F` = **1 件のみ**（`5CCAF4`）、`ds:0xb39440` 読取 = **1 件のみ**（`5CCAE2`）。"}
  - {target: 0x98539F, status: hypothesis, text: "- 陰性: 同じ関数の兄弟ハンドラ **`5CCA09` / `5CC9C4` / `5CC97F`** には `call 0x98539F` も `ds:0xb39440` も **0 件**（`5CC9C4` は `5CCCA4` で `ds:0xb39448` を読む = 別メッセージ）。→ name 比較が name バンド固有であることを、同一手法で「無い」側も観測できる（一括ヒットによる誤検出ではない）。"}
  - {target: 0x4DA2A0, status: hypothesis, text: "- 併せて `5CBC0B`/`5CBC28`（builder）の strcmp は相手が player 名（`0x4DA2A0`）と `\"Bendu Olo\"`（`0xA6D3E8`）で `0xB39440` ではない → 比較相手の取り違えがないことを確認。"}
  - {target: 0x4DA2A0, status: hypothesis, text: "- 「変更なし」を「保存済みプレイヤー名との一致」と読む解釈は採らない（name バンドに保存名 getter `0x4DA2A0` 不在）。既定（プレースホルダ）一致と読む。用語の人間裁定は未実施。"}
  - {target: 0x5C30C0, status: hypothesis, text: "- `0x5C30C0` 内 `0x580120`（editor 表示コピー）→ `5C30D8 SetString` のキャレット差（`0x7F`）は本タスク範囲外。"}
  - {target: 0x9F7B30, status: hypothesis, text: "- init thunk `0x9F7B30` の起動タイミング（menu open 前か）は未確認。"}
  - {target: 0x5A, status: hypothesis, text: "- id `0x5A` が Done 通知かは repo canon（Done=90）由来。本タスクで再測していない。"}
  - {target: 0x5CC8BA, status: hypothesis, text: "- 0x5CC8BA 路（id≠0x5A）と `0x5C9CD0`（Done 第二段 `5CCBE5`）に名前書込みが無いことは本関数内の `call 0x5C30C0` 2 件走査で確認済だが、`0x5C9CD0` 本体の網羅は部分。"}
  - {target: 0xA4, status: hypothesis, text: "- 先行 canon（repo `STATE.md` / `docs/chargen_ui_spec.md`）との照合: `5CCA77`=Done 名前検証・`5C30C0`=`+0xA4` 書出・既定名 `B39440`=\"Enter character name.\" は一致。`B39440` の「表示同期が書く」という v352 記述は本走査（読専用・定数）と矛盾し、v585/v753 の「ラベル/プレースホルダ」側を支持する。"}
値表: claims.tsv#42413-42444, targets.tsv

# v769 名前の「変更なし」判定 — chargen 名前確定

## 事実

- 対象: `/mnt/d/re/Oblivion.exe`。`Get-FileHash -Algorithm MD5` = `CDD2F0C5EFF198D4F26B7B5B54CE4930`（ImageBase `0x400000`・7898624 B）。D: の 9p が断線していたため Windows 側 `powershell.exe` 経由で読んだ（v774 と同症状）。zword は同一 md5 の `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 一致確認済）を使用。
- 関数境界: zword `function_at 5CC200` → extent **`5CC200`..`5CEB70`**（size 10608, prologue）。objdump の `5cc200` 開始と一致。vtable 先頭 = `0xA6D398`（data_pointer → `5CC200`）。
- 通知 id 分岐: `5CC277 cmp ebx,0x5A` / `5CC27A jne 5CC8BA`。id `0x5A` は `5CC280` の float 比較列を経て **`5CCA77`**（name バンド）へ着地。
- name バンド `5CCA77`（検証）:
  - `5CCA7F mov BYTE PTR [esp+0x16],0x1`（flag 初期 1）
  - `5CCA86 call 0x588C10`（`GetString(tile,0xFDE)`）→ `5CCA90`.. strlen、`5CCAA0`..`5CCADD` 空白走査、`5CCAB3 mov BYTE PTR [esp+0x12],bl`（bl=0, 非スペース発見で 0）
  - `5CCAE2 mov edi,ds:0xb39440` / `5CCAED call 0x588C10`（入力名）/ **`5CCAF4 call 0x98539F`**（文字列比較・`__mbscmp` 系）/ **`5CCAFE je 5CCBB7`**
  - `5CCB04 cmp BYTE PTR [esp+0x12],bl` / `5CCB08 jne 5CCBB7`
  - 成功側 `5CCB0E`..: `5CCB7C call 0x402E30`（sprintf 書式 `0xA6B4D8`=`"%s %s?"`）/ `5CCB9C call 0x579C10`（callback `0x5C2BA0`）
  - エラー側 `5CCBB7`: `5CCBBC mov ecx,ds:0xb39438` / `5CCBC8 call 0x579C10`（=v722 の site）/ `5CCBE2 ret 0x8`
- 名前書込み関数 **`0x5C30C0`**（engine）:
  - `5C30CA call 0x580120`（editor 表示文字列）/ `5C30D8 call 0x58CED0`（`SetString(tile,0xFDE,表示)` = UI 反映）
  - `5C30E5 mov edx,[eax+0x170]` / `5C30EB call edx`（`[player vfunc+0x170()]`）
  - `5C30F5 call 0x438DB0`（editor `+0x18` 生入力）
  - **`5C30FD lea ecx,[edi+0xA4]`** / **`5C3103 call 0x4028D0`**（文字列 Set, `[player vfunc+0x170()]+0xA4` = TESFullName.name）
- `0x5C30C0` の呼び出し元（`FUN_005CC200` 内, grep 実測 2 件）: **`5CC272`**（editor active の通知前置・無条件）と **`5CC8B5`**（id=`0x0A`）。
- グローバル `0xB39430`..`0xB39460`: BSS 上の 8 B オブジェクト。init thunk（`0x9F7AF0` 帯）が ctor `0x419A70` で `{dword0=arg2, dword1=arg1}` に格納（`419AA0 mov [esi+4],arg1` / `419AA3 mov [esi],arg2`、`419A98`=`arg1`,`419A9C`=`arg2`）。対になる destructor thunk は `0xA22F80` 帯。
  - `B39430` ← arg2=`0x52667C`(.text ポインタ) / arg1="iHairColor15"
  - `B39438` ← arg2="You must first enter a valid name." / arg1="sNoNameCharacter"（読= `5CCBBC`）
  - `B39440` ← arg2="Enter character name." / arg1="sEnterName"（読= `5CCAE2`,`5CBC60`）
  - `B39448` ← "Reset face?" / "sResetFace"（読= `5CCCA4`）
  - `B39450` ← "Randomize face?" / "sRandomizeFace"（読= `5CC954`）
  - `B39458` ← "Active Quest" / "sJournalTitleActive"
  - `B39460` ← "Current Quests" / "sJournalTitleCurrent"
  - 文字列リテラル: `0xA63AF4`="sEnterName" / `0xA63B00`="Enter character name." / `0xA63ABC`="sNoNameCharacter" / `0xA63AD0`="You must first enter a valid name." / `0xA6B4D8`=`"%s %s?"`
- `0xB39440` の静的書込みは init thunk `0x9F7B30` のみ（`findstr` で全参照 = 読 3〔`5CBC60`/`5CCAE2`/`5CCBBC`〕+ thunk 2〔`9F7B3A`/`0xA22FA0`〕）→ 実行時書換なしの定数。

## 判定

- 1. 確定ハンドラ `[確定(5CCA77)]`: id `0x5A` の name バンド = `5CCA77`（`5CC277`→`5CC280` 列→`5CCA77`）。
- 2. 書込み先 `[確定(5C30FD)][確定(5C3103)]`: 確定ハンドラ `5CCA77` 自体は**名前を書かない**（engine 書出 0）。名前書込みは `FUN_005CC200` 内 `5CC272`（editor active 前置・無条件）→ `0x5C30C0` → **`[player vfunc+0x170()]+0xA4`**（プレイヤー名フィールド = TESFullName.name、別バッファではない）。書込み命令アドレス = **`5C30FD`**（`lea ecx,[edi+0xA4]`）/ **`5C3103`**（`call 0x4028D0`）。UI 側は `5C30D8`（tile `0xFDE`）。
- 3. 「変更なし」判定 `[確定(5CCAF4)]`: **あり**。比較相手 = **`[0xB39440]` の文字列 = sEnterName「Enter character name.」（プレースホルダ＝既定値）**。入力名（tile `0xFDE` の `GetString`）と `strcmp`（`5CCAF4 call 0x98539F`）。一致（=既定のまま）→ `5CCBB7`（エラー通知）。加えて flag `5CCB04`（`[esp+0x12]`、空/全空白で非 0）→ `5CCBB7`。**保存済み名との比較ではない**（保存名 getter `0x4DA2A0` は name バンドに不在）。**FUN_005CC200 内の `call 0x98539F` は `5CCAF4` の 1 件のみ**。
- 4. 発火位置 `[確定(5CCAF4)]`: name バンド **`5CCA77` 内**（通知 dispatch `5CC277` の後の着地先）。書込み呼出 `5CC272` は同 fn の前置で判定より前・無条件。判定と書込みは別サイト。
- 5. 書込みの「変更なし」 `[確定(5CC272)(negative)]`: 名前書込み `5CC272` に変更検出比較は**無い**（editor active なら毎回書く）。`5CCA77` 側の strcmp は**エラー通知のゲート**であり、書込みのゲートではない。
- 6. 近傍確認 `[確定]`: `0xB39430`..`B39460` の 6 個のうち name 系は **`B39438`（sNoNameCharacter=エラー文）と `B39440`（sEnterName=比較相手）の 2 個のみ**。`B39430`（iHairColor15 + .text ptr）/ `B39448` / `B39450` / `B39458` / `B39460` は name 非関連（face メッセージ・journal 見出し・hair color）。
- 7. **port 受入（1 行）**: 入力名が **プレースホルダ `sEnterName`「Enter character name.」と一致する場合は拒否**する（空・全空白と同じ扱い）。書込み自体は無条件（変更検出比較を持たない）。

## 陰性対照

- 検出器 = `findstr`/`grep` による objdump 走査。
- 陽性: `FUN_005CC200`（行 `659130`..`662323`）内の `call 0x98539F` = **1 件のみ**（`5CCAF4`）、`ds:0xb39440` 読取 = **1 件のみ**（`5CCAE2`）。
- 陰性: 同じ関数の兄弟ハンドラ **`5CCA09` / `5CC9C4` / `5CC97F`** には `call 0x98539F` も `ds:0xb39440` も **0 件**（`5CC9C4` は `5CCCA4` で `ds:0xb39448` を読む = 別メッセージ）。→ name 比較が name バンド固有であることを、同一手法で「無い」側も観測できる（一括ヒットによる誤検出ではない）。
- 併せて `5CBC0B`/`5CBC28`（builder）の strcmp は相手が player 名（`0x4DA2A0`）と `"Bendu Olo"`（`0xA6D3E8`）で `0xB39440` ではない → 比較相手の取り違えがないことを確認。

## 未確認

- 「変更なし」を「保存済みプレイヤー名との一致」と読む解釈は採らない（name バンドに保存名 getter `0x4DA2A0` 不在）。既定（プレースホルダ）一致と読む。用語の人間裁定は未実施。
- `0x5C30C0` 内 `0x580120`（editor 表示コピー）→ `5C30D8 SetString` のキャレット差（`0x7F`）は本タスク範囲外。
- init thunk `0x9F7B30` の起動タイミング（menu open 前か）は未確認。
- id `0x5A` が Done 通知かは repo canon（Done=90）由来。本タスクで再測していない。
- 0x5CC8BA 路（id≠0x5A）と `0x5C9CD0`（Done 第二段 `5CCBE5`）に名前書込みが無いことは本関数内の `call 0x5C30C0` 2 件走査で確認済だが、`0x5C9CD0` 本体の網羅は部分。

## 来歴

- 正典: `/mnt/d/re/objdump_text.txt`（行参照）+ `/mnt/d/re/addr_index.tsv`。D: 断線中は `powershell.exe` 経由で抽出（`Select-Object -Skip/-First`）。
- zword: `function_at` / `xrefs` / `decompile` を同一 md5 バイナリで使用（`xrefs` は 32-bit で `incomplete`、0 件を根拠にしていない）。
- バイト直読: `/tmp/opencode/re769_pe.py`（PE セクション→VA→file offset、`.data` は rsize 内のみ有効）、文字列ダンプ同スクリプト。
- 先行 canon（repo `STATE.md` / `docs/chargen_ui_spec.md`）との照合: `5CCA77`=Done 名前検証・`5C30C0`=`+0xA4` 書出・既定名 `B39440`="Enter character name." は一致。`B39440` の「表示同期が書く」という v352 記述は本走査（読専用・定数）と矛盾し、v585/v753 の「ラベル/プレースホルダ」側を支持する。
- precheck 配慮: 簡体字専用字・MSVC RTTI の `?` 落ち（`.AV…`）を書かない。
