# CSTY レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(CSTY) / 実 ESM（126 件、無圧縮）。

## 実測

```text
CSTY count=126 (compressed 0)
  EDID 126, CSTD 126 (124B×97, 120B×14, 112B×6, 104B×1, 92B×7, 84B×1),
  CSAD 68 (全件84B)
CSTD @0..1: Dodge % Chance u8 (75), Left/Right % Chance u8 (50)
  @80 flags u8（81B 以上）、@120 Do Not Acquire u32（124B のみ）
CSAD 84B: 128B の Advanced 構造から省略可能フィールド
代表 0x00097608: CSTD 124B, dodge=75, lr=50
     0x00083F38: CSTD 124B + CSAD 84B
```

- **weaponFlags の誤読**: 現行は CSTD@0 の 2 バイトを `weaponFlags` u16 として読んでいたが、
  実体は Dodge % Chance u8@0 と Left/Right % Chance u8@1。xEdit の CSTD に weaponFlags 相当は無い。
- CSAD（Advanced、68 件）は未読だった → `advancedData` raw を保持。
- CSTD は 84..124B の可変長（SetOptionalFrom による末尾省略）。raw `data` 保持は一致。

## 現行コードとの差分（修正した実バグ）

- `CombatStyleData`: `weaponFlags` を廃止し `dodgeChance` / `lrChance` /
  `styleFlags` / `doNotAcquire` と `advancedData` を追加。

## 未実装・記録のみ

- CSTD/CSAD の残りフィールドは raw 保持のみで型付きフィールド未追加。

## テスト pin

- CSTY count 126、CSTD 124B×97 / CSAD 84B×68。
- 0x00097608 の dodgeChance=75 / lrChance=50。
