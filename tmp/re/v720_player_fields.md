id: v720
title: v720 — `[player+0x184]` / `[player+0x1DC]`（採番 v720 / 効くチケット: #224・#211 / t#021）
claim: [Ghidra:不可] = list_instances = instances 0。全根拠 capstone＋先行裁定。
status: confirmed
kind: 確定
targets: 0x184, 0x1DC, 0xB333C4, 0x50D2B1, 0x5C2A01, 0x50D1BA, 0x5C29F1, 0x50D201, 0x50D1C0, 0x50D2BD, 0x51C090, 0x5222D0
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x184, status: hypothesis, text: "# v720 — `[player+0x184]` / `[player+0x1DC]`（採番 v720 / 効くチケット: #224・#211 / t#021）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0x184, status: hypothesis, text: "- 目的: PlayerCharacter の **`+0x184`** と **`+0x1DC`** の書き手・読み手・意味。`+0x184` は `v406` で「major カウンタ」とされたので**裏取り**する。出力 `tmp/re/v720_player_fields.md`。"}
  - {target: 0x184, status: hypothesis, text: "- 先行: `v406_clas_specialization_ruling.md`（PlayerCharacter 構造・`+0x184`=major カウンタ・`FUN_0050D020`=advance 系）、`v709_save_name_and_race0_guard.md`（chargen commit `FUN_005c28f0` が両者を 0 にする）、`s50_sleep_events`/`s55_section`/`s56_section`（`[player+0x1DC]`=sleep/level-up 系）、`s58_chargen`（level-up `[player+0x184] -= iLevelUpSkillCount`）。"}
  - {target: 0x184, status: hypothesis, text: "- **`[player+0x184]` = 「major（クラス）技能の上昇カウンタ」**。`v406` の記述を実読で裏取り。`iLevelUpSkillCount`（=10）に達すると **`[player+0x1DC] = 1`** を立てる。"}
  - {target: 0x1DC, status: hypothesis, text: "- **`[player+0x1DC]` = 「レベルアップ可能フラグ」（byte）**。`+0x184` が 10 に達したとき `1`、レベルアップ／chargen commit で `0`。"}
  - {target: 0xB333C4, status: hypothesis, text: "- いずれも **`[0xB333C4]`（g_thePlayer）を base にした時だけ**が player フィールド。`+0x184`/`+0x1DC` は**他のオブジェクトにも同名 offset が大量にある**（下 §4 の陰性対照）。"}
  - {target: 0x184, status: hypothesis, text: "### 2. `+0x184`（major カウンタ）`[確定(命令)]`"}
  - {target: 0050d19e, status: hypothesis, text: "0050d19e  mov  ecx,[0xB333C4]        ; player"}
  - {target: 0050d1a5, status: hypothesis, text: "0050d1a5  call 0x5E3320              ; player -> class/base"}
  - {target: 0050d1ac, status: hypothesis, text: "0050d1ac  call 0x51C090              ; TESClass::isClassSkill  （v719）"}
  - {target: 0050d1b1, status: hypothesis, text: "0050d1b1  test al,al"}
  - {target: 0050d1b3, status: hypothesis, text: "0050d1b3  je   0x50D1C0              ; クラス技能でなければ増やさない"}
  - {target: 0050d1b5, status: hypothesis, text: "0050d1b5  mov  eax,[0xB333C4]        ; player"}
  - {target: 0050d1ba, status: hypothesis, text: "0050d1ba  add  dword ptr [eax+0x184], edi   ; ★ [player+0x184] += edi（クラス技能の上昇）"}
  - {target: 0050d201, status: hypothesis, text: "0050d201  mov  eax,[ecx+0x184]       ; [player+0x184]"}
  - {target: 0050d207, status: hypothesis, text: "0050d207  cmp  ebx,eax ; je 0x50D2BD ; （ebx=前回値）"}
  - {target: 0050d20f, status: hypothesis, text: "0050d20f  cmp  eax, 0xa ; jl 0x50D2BD  ; ★ >= 10 (= iLevelUpSkillCount)"}
  - {target: 0x98208B, status: hypothesis, text: "...        （\"rest and meditate\" メッセージ組み立て 0x98208B/0x57ACC0）"}
  - {target: 0050d2ab, status: hypothesis, text: "0050d2ab  mov  ecx,[0xB333C4]"}
  - {target: 0050d2b1, status: hypothesis, text: "0050d2b1  mov  byte ptr [ecx+0x1DC], 1  ; ★ レベルアップ可能フラグを立てる"}
  - {target: 0x184, status: hypothesis, text: "- → `+0x184` が **10 に達したら `+0x1DC`=1**。"}
  - {target: 005c29eb, status: hypothesis, text: "005c29eb  mov  ecx,[0xB333C4]"}
  - {target: 005c29f1, status: hypothesis, text: "005c29f1  mov  dword ptr [ecx+0x184], 0   ; ★ [player+0x184] = 0"}
  - {target: 005c2a01, status: hypothesis, text: "005c2a01  mov  byte ptr [edx+0x1DC], 0    ; ★ [player+0x1DC] = 0"}
  - {target: 0x50D1BA, status: hypothesis, text: "- → 本フィールドの**書き手は `0x50D1BA`（+=edi）と `0x5C29F1`（=0）の 2 系統**。"}
  - {target: 0x1DC, status: hypothesis, text: "### 3. `+0x1DC`（レベルアップ可能フラグ）`[確定(命令)]`"}
  - {target: 0xB333C4, status: hypothesis, text: "- 書き手（player base = `[0xB333C4]`）:"}
  - {target: 0x50D2B1, status: hypothesis, text: "- `0x50D2B1 mov byte ptr [ecx+0x1DC], 1`（`+0x184`>=10 のとき。§2）"}
  - {target: 0x5C2A01, status: hypothesis, text: "- `0x5C2A01 mov byte ptr [edx+0x1DC], 0`（chargen commit のリセット）"}
  - {target: 0xB14E88, status: hypothesis, text: "- 読み手: sleep/level-up 経路（`s50`/`s55`/`s56`: ベッド睡眠完走のレベルアップ判定、`[0xB14E88]=bInstantLevelUp` ガード）。ただし `+0x1DC` の base が `[0xB333C4]` である直接読みは本稿の全走査では `0x50D201` 近傍以外に薄い `[部分確定]`。"}
  - {target: 0x184, status: hypothesis, text: "`.text` 全走査（disp `+0x184`）= **171 site**、`+0x1DC` = **26 site**。うち **base が `[0xB333C4]`（player）以外**が多数:"}
  - {target: 0x184, status: hypothesis, text: "- `+0x184`: `[esp+0x184]`（スタック局所）/ `[edx+0x184]`（他オブジェクト。例 `HighProcess+0x184` = 攻撃アクションキュー。`s56`）/ `[esi/edi+0x184]`（process 系 0x64xxxx）。"}
  - {target: 0x1DC, status: hypothesis, text: "- `+0x1DC`: `[esp+0x1dc]`（スタック局所）/ 0x521xxx・0x525xxx・0x527xxx 帯（別オブジェクト）。"}
  - {target: 0x184, status: hypothesis, text: "- → **`+0x184`/`+0x1DC` という数値だけでは player フィールドを特定できない**。player 判定は base=`[0xB333C4]` で行う。"}
  - {target: 0x184, status: hypothesis, text: "| `[player+0x184]` の意味 | **major（クラス）技能の上昇カウンタ**。`isClassSkill` ゲート付き増分、`iLevelUpSkillCount`=10 でしきい値 | `[確定(命令)]` §2 |"}
  - {target: 0x184, status: hypothesis, text: "| `+0x184` の書き手 | `0x50D1BA`（`+=edi`, FUN_0050D020）／`0x5C29F1`（`=0`, FUN_005c28f0） | `[確定(命令)]` §2 |"}
  - {target: 0x184, status: hypothesis, text: "| `+0x184` の読み手 | `0x50D201`（>=10 判定）。growth/review/report 系多数（v406） | `[確定(命令)]` §2 |"}
  - {target: 0x1DC, status: hypothesis, text: "| `[player+0x1DC]` の意味 | **レベルアップ可能フラグ（byte）**。10 到達で 1、確定/レベルアップで 0 | `[確定(命令)]` §3 |"}
  - {target: 0x1DC, status: hypothesis, text: "| `+0x1DC` の書き手 | `0x50D2B1`（`=1`）／`0x5C2A01`（`=0`） | `[確定(命令)]` §3 |"}
  - {target: 0xB333C4, status: hypothesis, text: "| offset の一意性 | **無し**（多数オブジェクトが同名 offset を持つ）。base=`[0xB333C4]` で選別 | `[確定(命令)(negative)]` §4 |"}
  - {target: 0x184, status: hypothesis, text: "- **N1（同名 offset は player 専用でない）**: `+0x184` は 171 site 中、base が `[0xB333C4]` でないものが大半（`[esp+…]`・process 系 0x64xxxx・HighProcess 攻撃キュー）。→ 「disp=0x184 なら player」仮説を否定 `[確定(命令)]` §4。"}
  - {target: 0x50D1B3, status: hypothesis, text: "- **N2（増分は major 限定）**: `0x50D1B3 je 0x50D1C0` は `isClassSkill` が偽なら `add [player+0x184]` を**飛ばす**。→ 「全技能がカウント」仮説を否定 `[確定(命令)]` §2。"}
  - {target: 0x50D20F, status: hypothesis, text: "- **N3（しきい値は 10）**: `0x50D20F cmp eax, 0xa`（=10=`iLevelUpSkillCount`）に達しないと `+0x1DC` を立てない `[確定(命令)]` §2。"}
  - {target: 0066C3E0, status: hypothesis, text: "- **U-1**: レベルアップ（`FUN_0066C3E0` ApplyLevelUp, `s58`）が `[player+0x184] -= iLevelUpSkillCount` する**正確な site**。全走査の書き込み site（add/mov）に `sub [..+0x184]` が出ない（computed base 経由の可能性）`[部分確定]`。"}
  - {target: 0x1DC, status: hypothesis, text: "- **U-2（解消・byte 確定）**: **`[player+0x1DC]` は byte**（`0x50D2B1 mov byte ptr [ecx+0x1DC], 1` / `0x5C2A01 mov byte ptr [edx+0x1DC], 0`）。他オブジェクトの `mov dword ptr [..+0x1dc], 0` site は**別オブジェクト**（§4）で player フィールドではない。→ U から除外。"}
  - {target: 0x1DC, status: hypothesis, text: "- **U-3**: `[player+0x1DC]` の player-base 読み手の完全列挙（sleep 経路は `[部分確定]`）。"}
  - {target: 0x184, status: hypothesis, text: "disp +0x184 sites in .text = 171 ; disp +0x1DC = 26        # v720_probe1.py"}
  - {target: 0x184, status: hypothesis, text: "[player+0x184] writers (base=0xB333C4): 0x50D1BA (+=edi), 0x5C29F1 (=0)"}
  - {target: 0x1DC, status: hypothesis, text: "[player+0x1DC] writers (base=0xB333C4): 0x50D2B1 (=1), 0x5C2A01 (=0)"}
  - {target: 0x184, status: hypothesis, text: "threshold: cmp [player+0x184], 0xa  -> set +0x1DC=1"}
  - {target: 0050D020, status: hypothesis, text: "- 命令: `FUN_0050D020`（skill advance 系, 増分 `0x50D1BA`／しきい値 `0x50D201`／フラグ `0x50D2B1`）、`FUN_005c28f0`（chargen commit cb, リセット `0x5C29F1`/`0x5C2A01`）、`0x5E3320`（player→base）、`0x51C090`（TESClass::isClassSkill）、`0x6A2280`（camera reset）、`0x5222D0`（class 再適用）、`0x65FBB0`/`0x65D610`（カウンタ reset 系）。"}
  - {target: 005c28f0, status: hypothesis, text: "- chargen commit（`FUN_005c28f0`）は **`[player+0x184]=0` と `[player+0x1DC]=0` の両方をリセット**する（新規キャラで major/level-up 状態を初期化）。クラス再適用（`0x5222D0`）・カメラリセット（`0x6A2280`）と同じ塊。"}
値表: claims.tsv#38982-39034, targets.tsv

# v720 — `[player+0x184]` / `[player+0x1DC]`（採番 v720 / 効くチケット: #224・#211 / t#021）

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: PlayerCharacter の **`+0x184`** と **`+0x1DC`** の書き手・読み手・意味。`+0x184` は `v406` で「major カウンタ」とされたので**裏取り**する。出力 `tmp/re/v720_player_fields.md`。
- 先行: `v406_clas_specialization_ruling.md`（PlayerCharacter 構造・`+0x184`=major カウンタ・`FUN_0050D020`=advance 系）、`v709_save_name_and_race0_guard.md`（chargen commit `FUN_005c28f0` が両者を 0 にする）、`s50_sleep_events`/`s55_section`/`s56_section`（`[player+0x1DC]`=sleep/level-up 系）、`s58_chargen`（level-up `[player+0x184] -= iLevelUpSkillCount`）。
- 手法: capstone 5.0.7（`uv run --with capstone python`、probe `D:\re\v720_probe1.py`/`probe3.py`、EXIT=0、出力 `out\v720_probe*.txt`）。**読み取りのみ**。
- `[Ghidra:不可]` = `list_instances` = instances 0。全根拠 capstone＋先行裁定。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。範囲は半開区間。

---

## 事実

### 1. 骨子（1 行結論）`[確定(命令)]`

- **`[player+0x184]` = 「major（クラス）技能の上昇カウンタ」**。`v406` の記述を実読で裏取り。`iLevelUpSkillCount`（=10）に達すると **`[player+0x1DC] = 1`** を立てる。
- **`[player+0x1DC]` = 「レベルアップ可能フラグ」（byte）**。`+0x184` が 10 に達したとき `1`、レベルアップ／chargen commit で `0`。
- いずれも **`[0xB333C4]`（g_thePlayer）を base にした時だけ**が player フィールド。`+0x184`/`+0x1DC` は**他のオブジェクトにも同名 offset が大量にある**（下 §4 の陰性対照）。

### 2. `+0x184`（major カウンタ）`[確定(命令)]`

増分は **`FUN_0050D020`**（skill advance 系。v406 の同定と一致）:
```
0050d19e  mov  ecx,[0xB333C4]        ; player
0050d1a5  call 0x5E3320              ; player -> class/base
0050d1ac  call 0x51C090              ; TESClass::isClassSkill  （v719）
0050d1b1  test al,al
0050d1b3  je   0x50D1C0              ; クラス技能でなければ増やさない
0050d1b5  mov  eax,[0xB333C4]        ; player
0050d1ba  add  dword ptr [eax+0x184], edi   ; ★ [player+0x184] += edi（クラス技能の上昇）
```
- → **増分は `isClassSkill` ゲート付き**＝**クラス（major）技能だけがカウント**される。「major カウンタ」の裏取り完了。

読み手＋しきい値判定（同関数の後段）:
```
0050d201  mov  eax,[ecx+0x184]       ; [player+0x184]
0050d207  cmp  ebx,eax ; je 0x50D2BD ; （ebx=前回値）
0050d20f  cmp  eax, 0xa ; jl 0x50D2BD  ; ★ >= 10 (= iLevelUpSkillCount)
...        （"rest and meditate" メッセージ組み立て 0x98208B/0x57ACC0）
0050d2ab  mov  ecx,[0xB333C4]
0050d2b1  mov  byte ptr [ecx+0x1DC], 1  ; ★ レベルアップ可能フラグを立てる
```
- → `+0x184` が **10 に達したら `+0x1DC`=1**。

リセット（chargen commit cb `FUN_005c28f0`、v709）:
```
005c29eb  mov  ecx,[0xB333C4]
005c29f1  mov  dword ptr [ecx+0x184], 0   ; ★ [player+0x184] = 0
005c2a01  mov  byte ptr [edx+0x1DC], 0    ; ★ [player+0x1DC] = 0
```
- → 本フィールドの**書き手は `0x50D1BA`（+=edi）と `0x5C29F1`（=0）の 2 系統**。

### 3. `+0x1DC`（レベルアップ可能フラグ）`[確定(命令)]`

- 書き手（player base = `[0xB333C4]`）:
  - `0x50D2B1 mov byte ptr [ecx+0x1DC], 1`（`+0x184`>=10 のとき。§2）
  - `0x5C2A01 mov byte ptr [edx+0x1DC], 0`（chargen commit のリセット）
- 読み手: sleep/level-up 経路（`s50`/`s55`/`s56`: ベッド睡眠完走のレベルアップ判定、`[0xB14E88]=bInstantLevelUp` ガード）。ただし `+0x1DC` の base が `[0xB333C4]` である直接読みは本稿の全走査では `0x50D201` 近傍以外に薄い `[部分確定]`。
- → **意味 = 「休んでレベルアップできる状態か」**（byte フラグ）。`s50` の「ベッド実行情報」はこのフラグを含む sleep ゲートの記述。

### 4. offset の曖昧さ `[確定(命令)(negative)]`

`.text` 全走査（disp `+0x184`）= **171 site**、`+0x1DC` = **26 site**。うち **base が `[0xB333C4]`（player）以外**が多数:
- `+0x184`: `[esp+0x184]`（スタック局所）/ `[edx+0x184]`（他オブジェクト。例 `HighProcess+0x184` = 攻撃アクションキュー。`s56`）/ `[esi/edi+0x184]`（process 系 0x64xxxx）。
- `+0x1DC`: `[esp+0x1dc]`（スタック局所）/ 0x521xxx・0x525xxx・0x527xxx 帯（別オブジェクト）。
- → **`+0x184`/`+0x1DC` という数値だけでは player フィールドを特定できない**。player 判定は base=`[0xB333C4]` で行う。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| `[player+0x184]` の意味 | **major（クラス）技能の上昇カウンタ**。`isClassSkill` ゲート付き増分、`iLevelUpSkillCount`=10 でしきい値 | `[確定(命令)]` §2 |
| `+0x184` の書き手 | `0x50D1BA`（`+=edi`, FUN_0050D020）／`0x5C29F1`（`=0`, FUN_005c28f0） | `[確定(命令)]` §2 |
| `+0x184` の読み手 | `0x50D201`（>=10 判定）。growth/review/report 系多数（v406） | `[確定(命令)]` §2 |
| `[player+0x1DC]` の意味 | **レベルアップ可能フラグ（byte）**。10 到達で 1、確定/レベルアップで 0 | `[確定(命令)]` §3 |
| `+0x1DC` の書き手 | `0x50D2B1`（`=1`）／`0x5C2A01`（`=0`） | `[確定(命令)]` §3 |
| `v406` の「major カウンタ」 | **実読で裏取り（isClassSkill ゲート＝major のみ加算）** | `[確定(命令)]` §2 |
| offset の一意性 | **無し**（多数オブジェクトが同名 offset を持つ）。base=`[0xB333C4]` で選別 | `[確定(命令)(negative)]` §4 |

---

## 陰性対照

- **N1（同名 offset は player 専用でない）**: `+0x184` は 171 site 中、base が `[0xB333C4]` でないものが大半（`[esp+…]`・process 系 0x64xxxx・HighProcess 攻撃キュー）。→ 「disp=0x184 なら player」仮説を否定 `[確定(命令)]` §4。
- **N2（増分は major 限定）**: `0x50D1B3 je 0x50D1C0` は `isClassSkill` が偽なら `add [player+0x184]` を**飛ばす**。→ 「全技能がカウント」仮説を否定 `[確定(命令)]` §2。
- **N3（しきい値は 10）**: `0x50D20F cmp eax, 0xa`（=10=`iLevelUpSkillCount`）に達しないと `+0x1DC` を立てない `[確定(命令)]` §2。

---

## 未確定

- **U-1**: レベルアップ（`FUN_0066C3E0` ApplyLevelUp, `s58`）が `[player+0x184] -= iLevelUpSkillCount` する**正確な site**。全走査の書き込み site（add/mov）に `sub [..+0x184]` が出ない（computed base 経由の可能性）`[部分確定]`。
- **U-2（解消・byte 確定）**: **`[player+0x1DC]` は byte**（`0x50D2B1 mov byte ptr [ecx+0x1DC], 1` / `0x5C2A01 mov byte ptr [edx+0x1DC], 0`）。他オブジェクトの `mov dword ptr [..+0x1dc], 0` site は**別オブジェクト**（§4）で player フィールドではない。→ U から除外。
- **U-3**: `[player+0x1DC]` の player-base 読み手の完全列挙（sleep 経路は `[部分確定]`）。
- **U-4**: `FUN_0050D020` の正式名（v406 は advance 系と推定）`[未確定]`。

### 検算（python）

```
disp +0x184 sites in .text = 171 ; disp +0x1DC = 26        # v720_probe1.py
[player+0x184] writers (base=0xB333C4): 0x50D1BA (+=edi), 0x5C29F1 (=0)
[player+0x1DC] writers (base=0xB333C4): 0x50D2B1 (=1), 0x5C2A01 (=0)
threshold: cmp [player+0x184], 0xa  -> set +0x1DC=1
```

---

## 参照

- 命令: `FUN_0050D020`（skill advance 系, 増分 `0x50D1BA`／しきい値 `0x50D201`／フラグ `0x50D2B1`）、`FUN_005c28f0`（chargen commit cb, リセット `0x5C29F1`/`0x5C2A01`）、`0x5E3320`（player→base）、`0x51C090`（TESClass::isClassSkill）、`0x6A2280`（camera reset）、`0x5222D0`（class 再適用）、`0x65FBB0`/`0x65D610`（カウンタ reset 系）。
- probe: `D:\re\v720_probe1.py`（`.text` 全走査）/ `v720_probe3.py`、出力 `D:\re\out_v720_probe*.txt`。
- 先行: `tmp/re/v406_clas_specialization_ruling.md`、`tmp/re/v709_save_name_and_race0_guard.md`、`tmp/re/v719_b37d00.md`（isClassSkill）、`s50_sleep_events`/`s55_section`/`s58_chargen`。

### `#224` / `#211` への含意

- chargen commit（`FUN_005c28f0`）は **`[player+0x184]=0` と `[player+0x1DC]=0` の両方をリセット**する（新規キャラで major/level-up 状態を初期化）。クラス再適用（`0x5222D0`）・カメラリセット（`0x6A2280`）と同じ塊。
