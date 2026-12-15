# SLGM レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(SLGM) / UESP `Mod File Format/SLGM` / 実 ESM（`probe_batch2.py`、読み取り専用）。

## 資料と実測

```text
SLGM records=29
DATA {8: 29}    Value u32 @0 (0..2500) + Weight f32 @4 (0.0..0.7)
SOUL {1: 29}    contained soul 0..5
SLCP {1: 29}    maximum capacity 0..5
SCRI 3 (4B FormID), ICON 29, MODL/MODB 29, MODT 27
```

- 0x000382E0 BlackSoulGemFilled: value=1200 weight=0.5 SOUL=5 SLCP=5。
- 0x00081E62 SE38MuseumItem7: value=250 weight=0.5 SOUL=0 SLCP=5 SCRI=0x00043431。
- サンプル 0x000C6988 Mg17BlackSoulGemFilled: SOUL=5 SLCP=0（filled で空の gem も存在）。

## 判定

- DATA / SOUL / SLCP / SCRI のレイアウトは xEdit・UESP・実測で一致。
  現行の `readI32` を値の定義どおり `readU32` に揃えた（正の値のみなので値は不変）。
- その他のフィールド変更なし。

## テスト pin

- 0x000382E0: value=1200 weight=0.5 SOUL=5 SLCP=5。
- 0x00081E62: value=250 weight=0.5 SOUL=0 SLCP=5 SCRI=0x00043431。
- SCRI 3 件。
