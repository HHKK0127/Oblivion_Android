# DIAL レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(DIAL) / 実 ESM（3817 件、無圧縮）。

## 実測

```text
DIAL count=3817 (compressed 0)
  EDID 3814 (3件欠落), FULL 3813 (4件欠落), DATA 3817 (全件1B type),
  QSTI 4372 (全件4B QUST FormID、1 レコードに複数; 全件 QUST に存在)
DATA type 分布: 0 Topic=3184, 1=555, 2=16, 3=39, 4=4, 5=14, 6=5
代表 0x000000AA ADMIRE_HATE: DATA=3,
  QSTI=[0x0001E722, 0x00010602], FULL="ADMIRE_HATE"
```

- xEdit: EDID / wbQSTI (repeating) / wbQSTR / FULL / DATA(Type u8) / wbINOM / wbINOA。
- **QSTI の欠落**: 現行 decodeDialog は QSTI 4372 件を読んでいなかった →
  `DialogData::questFormIDs` を追加し全件読む。
- DATA は 1 バイトの type のみ。現行は `>=2` のとき flags を読む形だったが一度も成立せず
  `flags` は常に 0（xEdit に flags フィールドは無い）。API 互換のためフィールドは残す。

## 現行コードとの差分（修正した実バグ）

- `DialogData` に `questFormIDs` を追加し QSTI を全件保持。
- DATA 1B の dialogType 読みは維持。

## 未実装・記録のみ

- QSTR/TPIC/PNAM 等は実コーパスに 0 件。`flags` は未使用（常に 0）。

## テスト pin

- DIAL count 3817、QSTI 合計 4372。
- 0x000000AA の dialogType=3 / QSTI 2 件 / FULL。
