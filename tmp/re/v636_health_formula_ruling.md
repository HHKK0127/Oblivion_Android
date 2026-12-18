id: v636
title: v636 — #200 health 定数の確定: PC base health = Endurance × fPCBaseHealthMult(2.0)
claim: v636 — #200 health 定数の確定: PC base health = Endurance × fPCBaseHealthMult(2.0)
status: confirmed
kind: 裁定
targets: 0xA3D65C, 0xB37BE8, 0x00400000, 0x00548020, 0x009828c0, 0x00b37720, 0x522624, 0x52262f, 0x52263C, 0x547F92, 0xA2FAAC, 0xA379B4
evidence: 本文参照
created: 2026-11-28
split: none
claims:
  - {target: -, status: hypothesis, text: "対象: `Oblivion.exe` v1.2.0416 (Steam) 7,898,624B / sha256 `A8F313845C1545E9A60E1E995961EEF4C033115DA9443F6D756341DF3C2B7DC6`。Ghidra 12.1.4 + GhidraMCP、program `/OblivionStandalone.exe`、base `0x00400000`。"}
  - {target: -, status: hypothesis, text: "| `fPCBaseHealthMult` | `0xB37720` | **2.0** | `0xA379B4` |"}
  - {target: -, status: hypothesis, text: "| `fStatsHealthStartMult` | `0xB37700` | 0.5 | `0xA3D65C` |"}
  - {target: -, status: hypothesis, text: "| `fStatsHealthLevelMult` | `0xB37708` | 0.1 | `0xA2FAAC` |"}
  - {target: -, status: hypothesis, text: "| `fNPCAttributeHealthMult` | `0xB37BE8` | 0.5 | `0xA3D65C` |"}
  - {target: -, status: hypothesis, text: "00548020 FILD dword ptr [ESP + 0x8] ; 引数（属性値）"}
  - {target: -, status: hypothesis, text: "00548024 FMUL float ptr [0x00b37720] ; × fPCBaseHealthMult = 2.0"}
  - {target: -, status: hypothesis, text: "0054802a JMP 0x009828c0 ; float を返す"}
  - {target: -, status: hypothesis, text: "- **呼び出し元 `FUN_005222d0` @0x52263C**: `0x522624 getAttr(5)` と `0x52262f getAttr(0)` を取り、`PUSH getAttr(5); PUSH getAttr(0); CALL 0x00548020`。関数内 `[ESP+8]` に入るのは **`getAttr(5)`**。"}
  - {target: -, status: hypothesis, text: "- **`FUN_00547f80`（NPC base health）** @0x547F92: `(arg4+arg8) × [0xB37BE8]`（`fNPCAttributeHealthMult`=0.5）。"}
  - {target: -, status: hypothesis, text: "- **属性名テーブル** `0xA65B78`〜: `sAttributeNameStrength, sAttributeNameIntelligence, sAttributeNameWillpower, sAttributeNameAgility, sAttributeNameSpeed, sAttributeNameEndurance, sAttributeNamePersonality, sAttributeNameLuck` → **index 5 = Endurance**。"}
値表: claims.tsv#35235-35245, targets.tsv

# v636 — #200 health 定数の確定: PC base health = Endurance × fPCBaseHealthMult(2.0)

対象: `Oblivion.exe` v1.2.0416 (Steam) 7,898,624B / sha256 `A8F313845C1545E9A60E1E995961EEF4C033115DA9443F6D756341DF3C2B7DC6`。Ghidra 12.1.4 + GhidraMCP、program `/OblivionStandalone.exe`、base `0x00400000`。

## 結論

- **PC の base health（level 1） = Endurance × 2.0**。`fPCBaseHealthMult` の既定値は **2.0**（推測ではなく init thunk の既定値実読）。
- NPC 側は別式: `(arg4 + arg8) × fNPCAttributeHealthMult(0.5)`（`FUN_00547f80`）。
- 属性インデックス順は名前テーブルで確認: Str(0)/Int(1)/Wil(2)/Agi(3)/Spd(4)/**End(5)**/Per(6)/Luck(7)。

## 根拠（命令実読）

GameSetting 実体と既定値（init thunk 実読。各 EDID の xref は init thunk 1 本）:

| EDID | 実体 | 既定値 | 既定値リテラル |
|---|---|---|---|
| `fPCBaseHealthMult` | `0xB37720` | **2.0** | `0xA379B4` |
| `fStatsHealthStartMult` | `0xB37700` | 0.5 | `0xA3D65C` |
| `fStatsHealthLevelMult` | `0xB37708` | 0.1 | `0xA2FAAC` |
| `fNPCAttributeHealthMult` | `0xB37BE8` | 0.5 | `0xA3D65C` |

- **`FUN_00548020`（PC base health）**:
  ```
  00548020 FILD dword ptr [ESP + 0x8]     ; 引数（属性値）
  00548024 FMUL float ptr [0x00b37720]    ; × fPCBaseHealthMult = 2.0
  0054802a JMP 0x009828c0                 ; float を返す
  ```
- **呼び出し元 `FUN_005222d0` @0x52263C**: `0x522624 getAttr(5)` と `0x52262f getAttr(0)` を取り、`PUSH getAttr(5); PUSH getAttr(0); CALL 0x00548020`。関数内 `[ESP+8]` に入るのは **`getAttr(5)`**。
- **`FUN_00547f80`（NPC base health）** @0x547F92: `(arg4+arg8) × [0xB37BE8]`（`fNPCAttributeHealthMult`=0.5）。
- **属性名テーブル** `0xA65B78`〜: `sAttributeNameStrength, sAttributeNameIntelligence, sAttributeNameWillpower, sAttributeNameAgility, sAttributeNameSpeed, sAttributeNameEndurance, sAttributeNamePersonality, sAttributeNameLuck` → **index 5 = Endurance**。

## 含意（#197）

- `player.h` の `BASE_MAX_HEALTH=100` は誤り。**level 1 の maxHealth = 2 × Endurance**（Imperial End40→80 / Argonian End30→60 / Nord End50→100）。
- 実装は `applyRace` で Endurance を確定した後に `maxHealth = 2 * endurance`。

## 未確定（本ノートの範囲外）

- level 項（`fStatsHealthLevelMult`=0.1）の式。本ノートは level 1 のみ。#200 の範囲外（level-up health は別）。
