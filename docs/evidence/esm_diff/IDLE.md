# IDLE レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(IDLE) / 実 ESM（650 件、無圧縮）。

## 実測

```text
IDLE count=650 (compressed 0)
  EDID 650, MODL 650, MODB 650, ANAM 650 (全件 1B), DATA 650 (全件 8B),
  CTDA 1627 (24B), CTDT 3 (20B)
ANAM 値: 5(155) 4(460) 6(3) 3(3) 131(1) 132(20) 0(7) 133(1)
DATA: Parent u32@0 (非ゼロ 442), Previous u32@4 (非ゼロ 525)
代表: 0x000274C9 DATA=Parent 0 / Previous 0x000477FF、ANAM=4
      0x000477FF DATA=Parent 0 / Previous 0、ANAM=5
```

- xEdit: `DATA` 8 B = `{Parent FormID u32, Previous FormID u32}`。
- **現行コードは offset 4 を parentFormID として読んでいた（Previous を Parent として
  扱っていた）** → parentFormID@0 / previousFormID@4 に修正。消費側は無し。
- ANAM 1B は `animationGroup` として一致。
- CTDA は現行 `conditionCount` に一致（合計 1627）。CTDT 3 件は PACK と同様の旧形式で
  記録のみ。

## 現行コードとの差分（修正した実バグ）

- `IdleAnimationData` に `previousFormID` を追加し、`parentFormID` を `@0` から読むよう修正。

## 未実装・記録のみ

- CTDT 3 件（20B 旧条件形式）は未デコード。
- `previousFormID` の消費側は無し。

## テスト pin

- IDLE count 650、CTDA 合計 1627。
- 0x000274C9: parent=0 / previous=0x000477FF / ANAM=4。
- 0x000477FF: parent=0 / previous=0 / ANAM=5。
