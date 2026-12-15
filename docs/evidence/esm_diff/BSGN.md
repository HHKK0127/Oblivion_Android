# BSGN レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(BSGN) / 実 ESM（13 件、無圧縮）。

## 実測

```text
BSGN count=13 (compressed 0)
  EDID 13, FULL 13, DESC 13, ICON 13, SPLO 16 (全件 4B FormID)
代表 0x0001FD9C The Tower: SPLO=[0x00022A6C, 0x000CB623]
```

- xEdit: EDID / FULL / ICON / DESC / wbSPLOs。現行 `decodeBirthsign` は全 SPLO
  サブレコードを配列で読んでおり一致（変更なし）。

## テスト pin

- BSGN count 13、SPLO 合計 16、0x0001FD9C の 2 スペル ID。
