# GRAS レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(GRAS) / 実 ESM（108 件、無圧縮）。

## 実測

```text
GRAS count=108 (compressed 0)
  EDID 108, MODL 108, MODB 108, MODT 99, DATA 108 (全件32B)
DATA 32B: density u8@0, minSlope u8@1, maxSlope u8@2, unused@3,
          unitFromWaterAmount u16@4, unused2@6, unitFromWaterType u32@8,
          positionRange f32@12, heightRange f32@16, colorRange f32@20,
          wavePeriod f32@24, flags u8@28, unused3@29..31 (0xCD ゴミあり)
代表 0x00050AA0: density=40 min=0 max=45 amount=0 type=0
  pos=40.0 height=0.3 color=0.3 wave=10.0 flags=6
代表 0x00043DE4: density=70 min=0 max=90 amount=40 type=2
  pos=60.0 height=0.5 color=0.5 wave=17.0 flags=6 (末尾 06 cd cd cd)
```

- **flags の読み間違い**: 現行は DATA@28 を readI32（u32）で読んでいたため、
  0x00043DE4 のように末尾 3 バイトが 0xCD ゴミのレコードで flags=0xCDCDCD06 に
  なっていた。正しくは u8@28。
- unitFromWaterAmount(u16@4) / unitFromWaterType(u32@8) は現行未読だった → 追加。

## 現行コードとの差分（修正した実バグ）

- `flags` を data[28] の u8 読みに修正。
- `unitFromWaterAmount` / `unitFromWaterType` を追加。

## 未実装・記録のみ

- なし（DATA 32B と MODL を保持）。

## テスト pin

- GRAS count 108、0x00050AA0 と 0x00043DE4 の DATA 値（flags=6）。
