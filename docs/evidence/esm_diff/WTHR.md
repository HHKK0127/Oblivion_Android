# WTHR レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(WTHR) / 実 ESM（37 件、無圧縮）。

## 実測

```text
WTHR count=37 (compressed 0)
  EDID 37, CNAM 36 (zstring), DNAM 35 (zstring), MODL 7, MODB 7,
  NAM0 37 (全件160B), FNAM 37 (全件16B), HNAM 37 (全件56B),
  DATA 37 (全件15B), SNAM 91 (全件8B: FormID + type)
DATA 15B: windSpeed u8@0, cloudSpeedLower@1, cloudSpeedUpper@2,
  transDelta@3, sunGlare@4, sunDamage@5, precipBeginFadeIn@6,
  precipEndFadeOut@7, thunderBeginFadeIn@8, thunderEndFadeOut@9,
  thunderFrequency@10, flags u8@11 (bit0..3 weather type),
  lightningColor RGB 3B@12..14
代表 0x0008EF42: DATA=19 2a 13 00 ff ff 00 00 00 00 ff 01 ff ff ff
  → wind=25 cloudLower=42 cloudUpper=19 sunGlare=255 sunDamage=255
    thunderFreq=255 flags=1 lightning=(255,255,255)
  SNAM 2 件 [0x00067748 type2, 0x00067749 type2]
```

- **weatherClassification の誤読**: 現行は DATA@12 を `weatherClassification` と
  していたが、@12..14 は lightning color の RGB 3 バイト。@11 が flags u8。
  型付き DATA フィールドを追加し、誤変数を廃止。
- NAM0 160B（field-major 10 fields × 4 slots）・FNAM 16B（fog day/night near/far）・
  HNAM 56B（14 floats）・CNAM/DNAM の向き・SNAM 8B（FormID+type）は実測と一致（変更なし）。

## 現行コードとの差分（修正した実バグ）

- `WeatherData`: DATA の 11 u8 + flags@11 + lightningColor[3] を追加、
  `weatherClassification` を削除。
- NAM0/FNAM/HNAM/SNAM は既存読みを維持。

## 未実装・記録のみ

- MODL/MODB は未保持。

## テスト pin

- WTHR count 37、0x0008EF42 の DATA 各値・lightningColor・SNAM 2 件。
