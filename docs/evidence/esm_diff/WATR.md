# WATR レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(WATR) / 実 ESM（23 件、無圧縮）。

## 実測

```text
WATR count=23 (compressed 0)
  EDID 23, TNAM 23, ANAM 23 (1B), FNAM 23 (1B), MNAM 20 (1B×18 / 5B×2),
  SNAM 18 (4B), DATA 23 (102B×17, 86B×2, 42B×2, 2B×1, 62B×1),
  GNAM 16 (12B)
DATA 102B の色ブロック: shallow@44 / deep@48 / reflection@52 (RGBA u8)、
  Texture Blend u8@56、Rain Simulator 5 floats@60..79、
  Displacement Simulator 5 floats@80..99、Damage u16@100
GNAM 12B: Daytime/Nighttime/Underwater の WATR FormID 3 件（float ではない）
MNAM: Material ID zstring（"lava" など、サイズ1は空）
代表 0x00000018 DefaultWater: GNAM=[0x18, 0x84D0, 0x84D1], MNAM="", damage=0
     0x000CD4EA: MNAM="lava"
```

- **GNAM の誤り**: 現行は GNAM 12B を `damage[3]` の 3 floats として読んでいた。
  実体は 3 つの WATR FormID（関連水面）→ `relatedWaterFormIDs[3]` に修正。
- **MNAM の誤り**: 現行は先頭 1 バイトだけを `materialType` に保持して "lava" が
  'l' に化けていた → `materialID` 文字列に修正。
- DATA 末尾の Damage u16@100 は未読だった → `dataDamage` 追加（102B レコードのみ）。
- 色ブロックのオフセット（44/48/52）は既存実装と一致（変更なし）。

## 現行コードとの差分（修正した実バグ）

- `WaterData`: `relatedWaterFormIDs[3]` / `materialID` / `dataDamage` を追加し、
  誤っていた `damage[3]` / `materialType` を削除。

## 未実装・記録のみ

- DATA 内の各シェーダーフィールド（wind/wave/rain/displacement）は
  `shaderFloats`/`shaderData` の raw 保持のみで型付きフィールド未追加。

## テスト pin

- WATR count 23、0x00000018 の GNAM 3 FormID と damage=0、0x000CD4EA の materialID="lava"。
