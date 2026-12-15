# AMMO レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(AMMO) / UESP `Mod File Format/AMMO` / 実 ESM（`probe_batch2.py`、読み取り専用）。

## 資料と実測

```text
AMMO records=128
DATA {18: 128}
  Speed f32 @0, Ignores resistance u8 @4, 未使用3B @5..@7（全 128 件 000000）,
  Value u32 @8, Weight f32 @12, Damage u16 @16
ENAM 65 (4B FormID), ANAM 65 (2B u16), ICON 128, MODL/MODB 128, MODT 62
SCRI 0 件
```

- xEdit は DATA の flag を `itU8`（Ignores Normal Weapon Resistance）とし、UESP も
  Flags は ulong 表記だが実データは byte @4 + 000000 パディング。u8 読みが一致。
- xEdit の `wbEnchantment(True)` は ENAM + ANAM（enchantment points, ushort）。UESP も
  ANAM を ushort と明記。実測 ENAM 65 / ANAM 65 で両方同数。
- サンプル:
  - 0x00092784 SE30MadnessMagicArrowC: DATA=`0000803f 00 000000 04000000 cdcccc3d 0b00`
    → speed=1.0 flag=0 value=4 weight=0.1 damage=11 ENAM=0x00092768。
  - 0x0000BAD9 EncArrow6GlassFireDamageLight: value=12 weight=0.1 damage=13
    ENAM=0x00008A4A ANAM=30。

## 判定

- DATA 18 B のレイアウト: xEdit/UESP と実測が一致。現行は flag を i32 で読んでいたため
  u8 @4 + 3 パディングの正しい読みに変更。
- ANAM (u16 enchantmentPoints) が未実装だったので追加。

## テスト pin

- 0x00092784: speed=1.0 flags=0 value=4 weight=0.1 damage=11 ENAM=0x00092768。
- 0x0000BAD9: ANAM=30 ENAM=0x00008A4A value=12 damage=13。
- ENAM 65 / ANAM 65 件。
