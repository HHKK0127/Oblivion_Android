# APPA レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(APPA) / UESP `Mod File Format/APPA` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料と実測

```text
APPA records=23
DATA {13: 23}   Type u8 @0, Value u32 @1 (unaligned), Weight f32 @5, Quality f32 @9
  types: {0: 8, 1: 5, 2: 5, 3: 5}
  quality: 10.0(5) 25.0(6) 50.0(4) 75.0(4) 100.0(4)  （float 値）
ICON 23 (zstring), SCRI 3 (4 B FormID), MODL/MODB/MODT 既存
"APPA" という subrecord は 0 件
```

- 0x0006EE6A RetortMaster: DATA=`03e8030000 00008040 0000c842`
  → type=3, value=1000, weight=4.0, quality=100.0。
- 0x000C7968 CGMortarPestle: type=0, value=25, weight=1.0, quality=10.0。

## 現行コードとの差（型ずれ）

- 現行は存在しない `APPA` subrecord から quality を読んでいた（常に 0）。
- 現行 DATA は weight@0 / value@4 で、正しくは Type@0(1B) / Value@1 / Weight@5 / Quality@9。
  → APPA は DATA の型ずれ（WEAP/CONT と同種）。

## 判定

- DATA 13 B を xEdit/UESP/実測一致どおりに修正。
- ApparatusData の `quality` を uint32_t → float に変更し、`type` を追加（旧 quality の
  「0-3」というコメントは実際には type の値だった）。
- `scriptFormID`（SCRI）を追加。

## テスト pin

- 0x0006EE6A RetortMaster: type=3 value=1000 weight=4.0 quality=100.0。
- 0x000C7968 CGMortarPestle: type=0 value=25 weight=1.0 quality=10.0。
- 0x00081E6F SE38MuseumItem8: SCRI=0x00043431, ICON=`Clutter\IconLowerPot01.dds`。
- SCRI 3/23 件。
