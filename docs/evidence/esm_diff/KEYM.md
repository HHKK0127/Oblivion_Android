# KEYM レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(KEYM) / UESP `Mod File Format/KEYM` / 実 ESM（`probe_batch2.py`、読み取り専用）。

## 資料と実測

```text
KEYM records=464
DATA {8: 464}   Value @0 + Weight f32 @4（値は全件 0、weight 0.0..1.0）
ICON 463 (zstring), SCRI 11 (4B FormID), MODL/MODB 464, MODT 396
```

- 0x00081E64 SE38MuseumItem9: value=0 weight=0.0 ICON=`Clutter\HoundTooth.dds`
  SCRI=0x00043431。
- 0x00019DA7 SE12OrderKey: weight=1.0。
- Value の符号: xEdit itS32 / UESP dword で食い違うが、全件 0 のため実データ判別不能。
  現行 readI32 + uint32_t 保持を維持（記録のみ）。

## 判定

- DATA 8 B（value@0 / weight@4）は両資料・実測とも一致（変更なし）。
- SCRI (4 B script FormID) が未実装だったので KeyData に `scriptFormID` を追加。

## テスト pin

- 0x00081E64: SCRI=0x00043431 ICON=`Clutter\HoundTooth.dds` value=0 weight=0.0。
- 0x00019DA7: weight=1.0。
- ICON 463 / SCRI 11 件。
- 2026-12-16 #279 再確認: KEYM DATA Value は全 464 件で 0（xEdit itS32 / UESP dword の差は全件同一）。判別不能のまま u32 維持。
