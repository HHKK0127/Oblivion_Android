# GLOB レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(GLOB) / 実 ESM（94 件、無圧縮）。

## 実測

```text
GLOB count=94 (compressed 0)
  EDID 94, FNAM 94 (全件 1B: 's'=87, 'l'=3, 'f'=4), FLTV 94 (全件 4B float)
```

- xEdit: FNAM Type u8 ('s' short / 'l' long / 'f' float)、FLTV Value **float**（全 type 共通）。
- `l` の 3 件（SECrimeGold / MS22DealGold / MS22RewardGold）も FLTV は 0.0 の float。
- 現行 `decodeGlobalVariable` は FNAM を char、FLTV を readF32 で読んでおり一致（変更なし）。
- 代表 0x0008D9DA SEKnightSpawnTime: FNAM='s', FLTV=4.0。

## テスト pin

- GLOB count 94、0x0008D9DA type='s' value=4.0。
