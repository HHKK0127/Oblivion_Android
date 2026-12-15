# LTEX レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(LTEX) / 実 ESM（229 件、無圧縮）。

## 実測

```text
LTEX count=229 (compressed 0)
  EDID 229, ICON 229, HNAM 218 (全件3B), SNAM 218 (全件1B), GNAM 166 (全件4B)
HNAM 3B: Material Type u8@0, Friction u8@1, Restitution u8@2
SNAM 1B: Texture Specular Exponent u8
GNAM 4B: Grass FormID (166 総件すべて GRAS 108 件に解決、欠落 0)
代表 0x00045981: ICON="Dementia\DementiaMoss01.dds",
  HNAM=04 1e 1e → material=4 friction=30 restitution=30, SNAM=10
```

- **materialType の取り違え**: 現行は SNAM を materialType として読んでいた
  （0x045981 で 10）。正しくは materialType = HNAM byte0 (4)、
  SNAM は specular exponent (10)。HNAM の friction/restitution も未読だった。
- GNAM（Grass FormID 配列）は未読だった → `grassFormIDs` に保持。

## 現行コードとの差分（修正した実バグ）

- `LandscapeTextureData` に friction/restitution/specularExponent/grassFormIDs を追加し、
  materialType を HNAM[0] から読むよう修正。
- ICON の `textures\landscape\` 正規化は現行どおり維持。

## 未実装・記録のみ

- なし。

## テスト pin

- LTEX count 229、GNAM 合計 166、0x00045981 の material/friction/restitution/specular。
