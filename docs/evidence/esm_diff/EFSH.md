# EFSH レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(EFSH) / 実 ESM（102 件、無圧縮）。

## 実測

```text
EFSH count=102 (compressed 0)
  EDID 102, ICON 100 (Fill Texture, zstring, 空文字 1B を含む),
  ICO2 100 (Particle Shader Texture, zstring, 空文字 1B を含む),
  DATA 102: 224B×100 / 96B×2
DATA 先頭 4B = Flags u8 + unused 3B（フラグ値は 0x00 等）
代表 224B: 0x00094CC1 ICON="" ICO2="Magic\frostVapors.dds"
代表 96B:  0x0004B6D6, 0x0004B6D5（DATA は 96B で末尾が途切れる）
```

- xEdit の DATA は Flags(1+3) + Membrane Shader(12) + Fill/Texture Effect(36) +
  Edge Effect(36) + ratios/blend などを含む長い構造で、`SetOptionalFrom(8)` により
  96B レコードは後半（Particle Shader 以降）を省略した形。
- 現行 `decodeEffectShader` は ICON/ICO2 と DATA raw を保持しており、長さと内容は一致。
  Flags u8@0 だけ `flags` に取り出すよう追加（raw はそのまま保持）。
- 102 件と小さいため上限規則の対象外（全件走査）。

## 未実装・記録のみ

- DATA の各シェーダーフィールド（blend mode, color, alpha timing, particle params）は
  raw 保持のみで型付きデコードは未実施。消費側も無し。

## テスト pin

- EFSH count 102、DATA サイズ 224B×100 / 96B×2。
