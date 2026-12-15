# LSCR レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(LSCR) / UESP `Mod File Format/LSCR` /
実 ESM（337 件、無圧縮）。

## 実測

```text
LSCR count=337 (compressed 0)
  EDID 337, ICON 337, DESC 337, LNAM 457 (全件 12B)
LNAM 数/レコード: 0件=191, 1件=84, 2=14, 3=8, 4=1, 5=6, 6=2, 7=9, 8=10, 9=6, 11=2, 14=4
LNAM 12B (UESP): word0=CELL FormID (or 0), word1=WRLD FormID (座標時),
                 @8 s16 X, @10 s16 Y
代表: 0x000552C8 LNAM=[cell 0x00010349]
      0x000525A1 LNAM=[world 0x00009F18 grid(-16,-1), cell 0x00010336]
      0x00052594 LNAM=[world 0x00009F18 grid(9,-1), world grid(8,-1)]
```

- **現行コードは最初の LNAM 1 件だけを `lnamFormID` と raw 12B に保持し、2 件目以降を
  捨てていた**（337 件中 46 件が複数 LNAM、合計 457 件）。
- LNAM の CELL 指定／WRLD+grid 指定の 2 形態を `LoadScreenData::Location
  {cellFormID, worldspaceFormID, gridX, gridY}` の配列として全件保持するよう修正。

## 現行コードとの差分（修正した実バグ）

- 単一 `lnamFormID`/`lnam` raw を廃止し、`locations` 配列に変更（全 457 件）。
- EDID/ICON/DESC は現行一致。

## 未実装・記録のみ

- `locations` の消費側は無し（ロード画面の地域判定は別作業）。

## テスト pin

- LSCR count 337、LNAM 合計 457。
- 0x000552C8 の cell 1 件、0x000525A1 の world grid(-16,-1) + cell 2 件。
