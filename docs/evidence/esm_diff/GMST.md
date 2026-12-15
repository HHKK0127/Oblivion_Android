# GMST レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(GMST) / 実 ESM（382 件、無圧縮）。

## 実測

```text
GMST count=382 (compressed 0)
  EDID 382, DATA 382
EDID 先頭文字: 's'=108, 'f'=243, 'i'=31（'b' は 0 件）
  'i' 31 件は DATA 全件 4B、'f' 243 件も全件 4B
  's' 108 件は DATA 5..188B、全件 NUL 終端
代表: fDialogSpeachDelay (0x181A5) = 0.15 (9a99193e)
      iMagicMaxPotionsMaster (0xCBD9) = 4
      sMiscSEBounty (0x45D2F) = "Shivering Isles Bounty:"
```

- xEdit の wbUnion は EDID 先頭文字（s/f/i）で型が決まる。現行 `decodeGameSetting` は
  EDID[0] を見て、's' は文字列、'i'/'u' は s32、それ以外は f32 として読む。
  実測で全件一致（変更なし）。
- 数値の整数値は float に変換して保持（既存仕様）。全 31 件の 'i' は小さな値で精度問題なし。

## 未実装・記録のみ

- なし（全サブレコードを読む）。

## テスト pin

- GMST count 382、fDialogSpeachDelay=0.15 / iMagicMaxPotionsMaster=4 /
  sMiscSEBounty="Shivering Isles Bounty:"。
