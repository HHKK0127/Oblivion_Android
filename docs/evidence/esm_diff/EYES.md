# EYES レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(EYES) / 実 ESM（13 件、無圧縮）。

## 実測

```text
EYES count=13 (compressed 0)
  EDID 13, FULL 13, ICON 13 (zstring 29B 前後), DATA 13 (全件 1B)
  DATA values: 0x00=6, 0x01=7
RACE ENAM 参照: 30 件すべて EYES 13 件に解決（欠落 0）
```

- レイアウトは xEdit と一致: EDID / FULL / ICON / DATA(Playable u8)。
- 現行 `decodeEyes` は `flags = DATA[0]` として正しく読んでいる（変更なし）。

## 未実装・記録のみ

- なし（全サブレコードを読む）。

## テスト pin

- EYES count 13、playable(bit0) = 7。
- RACE ENAM 30 参照が全件 EYES に解決する。
