# ANIO レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(ANIO) / 実 ESM（34 件、無圧縮）。

## 実測

```text
ANIO count=34 (compressed 0)
  EDID 34, MODL 34, MODB 34, DATA 34 (全件 4B)
DATA = IDLE FormID; 34/34 が既存 IDLE レコードに解決（欠落 0）
代表: 0x00096231 DATA=0x0006079D, 0x00093842 DATA=0x000935CD
```

- xEdit: EDID / MODEL / DATA(Idle Animation FormID u32)。現行 `decodeAnimationObject` は
  `readI32` → uint32_t で正しく読んでいる（値域は FormID なので符号問題なし）。
- 変更なし。

## 未実装・記録のみ

- なし。

## テスト pin

- ANIO count 34、0x00096231=0x0006079D、0x00093842=0x000935CD。
