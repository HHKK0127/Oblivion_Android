# HAIR レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(HAIR) / 実 ESM（57 件、無圧縮）。

## 実測

```text
HAIR count=57 (compressed 0)
  EDID 57, FULL 57, MODL 57, MODB 57, ICON 57, DATA 57 (全件 1B)
  DATA bit0 playable=50, bit1 not-male=15, bit2 not-female=17, bit3 fixed=12
  DATA values: 00(5) 01(15) 02(1) 03(12) 05(12) 08(1) 09(4) 0b(2) 0d(5)
RACE HNAM 参照: 197 件すべて HAIR 57 件に解決（欠落 0）
代表: 0x000C4821 flags=0x08 (fixed), 0x000C4820 flags=0x00
```

- レイアウトは xEdit と一致: EDID / FULL / MODL / MODB / ICON / DATA(u8 flags)。
- 現行 `decodeHair` は `flags = DATA[0]` で正しい（変更なし、bit3 fixed をコメントに追記）。
- RACE `HNAM` の 197 FormID は全て HAIR に存在し、Face/Hair タブの参照整合を確認。

## 未実装・記録のみ

- MODB は読まない（未使用）。TEX 等の追加サブレコードは実コーパスに無い。

## テスト pin

- HAIR count 57、fixed=12、not-female=17（female-allowed=40）。
- 0x000C4821 flags=0x08 / 0x000C4820 flags=0x00。
- RACE HNAM 197 参照が全件 HAIR に解決する。
