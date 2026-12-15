# SGST レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(SGST) / UESP `Mod File Format/SGST` / 実 ESM（`probe_batch2.py`、読み取り専用）。

## 資料と実測

```text
SGST records=150
DATA {9: 150}   Uses u8 @0, Value u32 @1 (unaligned), Weight f32 @5
  uses: 15 種（80:29, 30:26, 35:17, 70:15, 75:12, 50:11, ...）
  value: 全 150 件 0
  weight: 全 150 件 1.0
EFID {4: 300} / EFIT {24: 300}
ICON 150, MODL/MODB 150 (MODL 36B), MODT 150 (96B)
SCIT 0 件, SCRI 0 件（両資料では optional だが実コーパスに無い）
```

- xEdit: DATA [Uses u8, Value u32, Weight f32]。
- UESP: DATA 9 バイト [Uses 1, Value 4, Weight 4] で一致。
- サンプル:
  - 0x0004209F SSTurnUnDetLife4: `3c 00000000 0000803f` → uses=60 value=0 weight=1.0,
    EFID[0]=TURN。
  - 0x00042096 SSSoulTrapResistMAG1: uses=80 value=0 weight=1.0。

## 現行コードとの差（型ずれ）

- 現行は DATA の Value を @0 から readI32 で読んでいたため、@0 の Uses バイトが
  Value の下位バイトに混入していた（例: uses=60 → value=60、正しくは value=0）。
- Weight は @5 で正かった。

## 判定

- DATA 9 B を Uses@0 / Value u32@1 / Weight f32@5 に修正し、`SigilStoneData::uses` を追加。
- SCIT/SCRI は実コーパス 0 件のため未実装（記録のみ）。

## テスト pin

- 0x0004209F: uses=60 value=0 weight=1.0 EFID[0]=TURN。
- 0x00042096: uses=80 value=0。
