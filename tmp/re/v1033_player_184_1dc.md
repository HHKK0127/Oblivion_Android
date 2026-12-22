id: v1033
title: v1033 — `[player+0x184]` / `[player+0x1DC]` の増分経路・読み手と port 最小要件
claim: `[player+0x184]` は `FUN_0050D020` の `0x50D1BA add dword [player+0x184], edi` と `FUN_00668070` の `0x6681E5 add dword [esi+0x184], 1` で増える。前者は直前の `0x50D1B3 je` が `TESClass::isClassSkill`（0x51C090）で false の技能加算を飛ばし、後者も `isClassSkill` 後に `0x668234/0x66823A` で `[0xB37618]` と比較して `0x66825F/0x6682FD` が `byte [player+0x1DC]=1` を立てる。`0x50D20F cmp eax,0xa` 到達かつ前回値差分でも `0x50D2B1` が `+0x1DC=1` を立てる。rollover は `0x66C3E0` の `0x66C4CF sub dword [esi+0x184],eax`（eax=[0xB37618]）で、残量 `< [0xB37618]` なら `0x66C4F4` が `+0x1DC=0` にする。`[player+0x184]`/`[player+0x1DC]` は ClassMenu Done の `0x596A00`（0x596AF0/0x596AFF）と chargen commit `0x5C28F0`（0x5C29F1/0x5C2A01）で 0 にリセットされる。player-base の読み手は `0x50D201`（しきい値）、`0x5A6E34`（UI trait 0xFA1 を 2.0/1.0 に設定）、`0x5D7200`（Sleep/level-up 経路でガード付き `[0xB3A6D1]=1`）、`0x666DD5` がある。port にフィールドを足す最小要件は `majorSkillAdvanceCount:uint32` と `levelUpReady:uint8` の 2 つを PlayerCharacter に持ち、`isClassSkill` ゲート付き増分・>=10 で ready=1・クラス確定/chargen commit で両方 0 にする経路を再現すること。
status: confirmed
kind: 部分確定
targets: 0x184, 0x1DC, 0x50D020, 0x50D1BA, 0x50D1B3, 0x50D201, 0x50D20F, 0x50D2B1, 0x51C090, 0x668070, 0x6681E5, 0x66823A, 0x66825F, 0x66C3E0, 0x66C4CF, 0xB37618, 0x596A00, 0x596AF0, 0x596AFF, 0x5C28F0, 0x5C29F1, 0x5C2A01, 0x5A6E34, 0x5D7200, 0x666DD5
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-22
split: none

# v1033 — `[player+0x184]` / `[player+0x1DC]` 増分経路・読み手

計測日: 2026-12-22。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
根拠: `docs/Oblivion_decompiled.c`、capstone 逆アセンブル、`tmp/re/v720_player_fields.md`、`tmp/re/v752_class_cmp.md`。

## 1. 増分経路

### 1a. `FUN_0050D020`（script/advance 経路）

```
0050D19E mov ecx,[0xB333C4]        ; player
0050D1A5 call 0x5E3320             ; player -> class/base
0050D1AC call 0x51C090             ; TESClass::isClassSkill
0050D1B1 test al,al
0050D1B3 je 0x50D1C0               ; 非クラス技能は加算しない
0050D1B5 mov eax,[0xB333C4]
0050D1BA add dword [eax+0x184], edi ; major 上昇カウンタ += edi
```

- しきい値判定（同じ関数内）:
```
0050D201 mov eax,[ecx+0x184]
0050D207 cmp ebx,eax ; je 0x50D2BD   ; 前回値と同一ならスキップ
0050D20F cmp eax,0xa ; jl 0x50D2BD   ; iLevelUpSkillCount = 10 未満ならスキップ
0050D2AB mov ecx,[0xB333C4]
0050D2B1 mov byte [ecx+0x1DC],1      ; level-up 可能フラグ
```

### 1b. `FUN_00668070`（技能上昇の第 2 経路）

- `0x6681E5 add dword [esi+0x184], 1`（`esi` = player）。クラス技能ゲート `isClassSkill` を通った後、`0x668234 mov ecx,[esi+0x184]; 0x66823A cmp ecx,[0xB37618]`（グローバル `iLevelUpSkillCount` 相当）で `0x66825F` / `0x6682FD` が `byte [esi+0x1DC] = 1` を立てる `[確定(命令)]`。
- この関数は caller `0x668BE2` / `0x66A3DC` / `0x66C3A4` / `0x4B585B` を持つ。v720 は `0x50D020` 側だけを記録していたため、`+0x184` の増分は **0x50D1BA（EDi 加算）と 0x6681E5（+1）の 2 系統** `[確定(命令)]`。

### 1c. ApplyLevelUp の rollover（v720 U-1 の解消）

- `0x66C3E0` 内の `0x66C4A3 mov eax,[0xB37618]` の後、`0x66C4CF sub dword [esi+0x184], eax` で `majorSkillAdvanceCount -= iLevelUpSkillCount` を行う `[確定(命令)]`。直後に `0x66C4EC cmp eax,[0xB37618]` で残量を再判定し、未満なら `0x66C4F4 mov byte [esi+0x1DC], 0` でフラグを降ろす。
- したがって rollover の正確な site は `0x66C4CF`（およびフラグ降下 `0x66C4F4`）。
- したがって増分条件は「`isClassSkill` が真」、`[player+0x1DC]=1` の条件は「`[player+0x184] >= 10` かつ前回値から変化」。`isClassSkill` の判定対象は `[[playerBase+0x104]+0xC]` と class の major 7 スキル（`v752` site #2）。

## 2. 書き込み（リセット含む）

- `0x50D2B1`: `[player+0x1DC]=1`（上記）。
- `0x5C2A01`（chargen commit `0x5C28F0`）: `[player+0x1DC]=0`、同関数 `0x5C29F1` が `[player+0x184]=0`。
- `0x596AFF`（ClassMenu Done `0x596A00`）: `[player+0x1DC]=0`、同関数 `0x596AF0` が `[player+0x184]=0`（クラス確定時の初期化）。
- `v720` はリセットを `0x5C28F0` のみ列挙していたが、`0x596A00` も同じ 2 フィールドを 0 にする `[確定(命令)]`。

## 3. player-base の読み手

- `0x50D201`: `[player+0x184]` を読み、10 未満なら `+0x1DC` を立てない（§1）。
- `0x5A6E34`（`FUN_005A6DE0` 内）: `eax=[0xB333C4]`、`cmp byte [eax+0x1DC],0`。0 でなければ trait `0xFA1` を 2.0、0 なら 1.0 にする。`FUN_005A6DE0` は HUDMainMenu vtable slot[11] の更新ハンドラ（`docs/RE_EXE_REPORT.md` §HUDMainMenu 表）。
- `0x5D7200`（SleepWaitMenu vtable `0xA6D7C4` 系 `0x5D6D00` の関数内、`0x5D71C0` 周辺）: `edx=[0xB333C4]; cmp byte [edx+0x1DC],0; je`、さらに `[0xB3B72B]==0` と `[0xB14E88]==0` を確認して `[0xB3A6D1]=1` を書く（Sleep/level-up 待ち経路）。
- `0x666DD5`: `eax=[0xB333C4]; cmp byte [eax+0x1DC],0` で分岐する player 経路 `[確定(命令)]`。所属は `FUN_00666BB0`（`0x666BB0`、スキル使用量/プレイヤー情報の画面文字列レイアウト関数）で、`0x666C02` 付近の `"PLAYER CHARACTER"`（`0xA73858`）、`0x666C38` 付近の `"Skill Usage"`（`0xA7384C`）、`0x666D95` の `"Major Skills Advanced: %d/%d"`（`0xA737F8`、`[player+0x184]` と `[0xB37618]`）、`0x666DF5` の `"Ready to Level Up"`（`0xA737E4`）を出力する。`+0x1DC` が 0 ならこの行を出さない。caller は `0x40A94B`（`FUN_00407AE0` の switch case 10、decompiled L6840）。
- `[0xB37618]` は静的 init `0x9EB940 push 0xa; 0x9EB942 push 0xA5A2EC "iLevelUpSkillCount"; 0x9EB947 mov ecx,0xB37618; 0x9EB94C call 0x419A70` で登録される GMST `iLevelUpSkillCount`、既定値 10（`0xA1F350` の thunk も同アドレスを指す）`[確定(命令)]`。
- xOBSE `GameObjects.h` の `PlayerCharacter` は `majorSkillAdvances // 184`・`bCanLevelUp // 1DC`・`GetSkillAdvanceCount()` を持ち、本稿の 2 フィールドと一致する `[確定(xOBSE)]`。
- `0x666DD5` の所属関数名は `FUN_00666BB0`（画面文字列レイアウト）、caller `0x40A94B` は `FUN_00407AE0` の switch case 10。switch 全体のデバッグ/統計表示コマンド名は未確定 `[部分確定]`。`+0x1DC` は他オブジェクトにも同名 offset があるため、`[0xB333C4]` base のものだけを player と扱う。

## 4. port にフィールドを足す場合の最小要件

1. `PlayerCharacter` に `uint32_t majorSkillAdvanceCount`（`+0x184`）と `uint8_t levelUpReady`（`+0x1DC`）を持たせる。
2. `FUN_0050D020` 相当の skill advance 入力で、対象 skill が `isClassSkill`（class の major 7 に含まれる）のときだけ `majorSkillAdvanceCount += amount`。
3. 加算後に「旧値と異なり、`majorSkillAdvanceCount >= 10`」なら `levelUpReady = 1`。未満・同値なら変更しない。
4. ClassMenu Done（クラス確定）と chargen commit で両フィールドを 0 にする（`0x596A00` / `0x5C28F0`）。
5. UI/Sleep 側は `levelUpReady != 0` でレベルアップ待ち表示・遷移を分岐させる（既存の `0xB3A6D1` / trait `0xFA1` 相当）。
6. rollover は `0x66C4CF sub [player+0x184],[0xB37618]`、残量 `< [0xB37618]` で `0x66C4F4` が `+0x1DC=0` にする。

## 5. 検証

- 命令: `0x50D19E..0x50D2BD`、`0x596AEA..0x596AFF`、`0x5C29EB..0x5C2A01`、`0x5A6E34`、`0x5D7200`、`0x666BB0..0x666E06` を capstone で確認。
- 追加確認: `0x666D89`（`[player+0x184]`）、`0x666D7D`（`[0xB37618]`）、`0x666DD5`（`[player+0x1DC]`）、`0x666DF5`（`"Ready to Level Up"` 出力）を確認。
- `python3 scripts/precheck.py tmp/re/v1033_player_184_1dc.md` で OK を確認。
