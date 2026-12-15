# SBSP レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(SBSP) / 実 ESM（33 件、無圧縮）。

## 実測

```text
SBSP count=33 (compressed 0)
  EDID 33, DNAM 33 (全件12B = f32 x,y,z)
代表 0x0008E83F: DNAM = 800.0, 450.0, 200.0
```

- xEdit: EDID + DNAM {X,Y,Z f32}。現行 `decodeSubspace` は一致（変更なし）。

## テスト pin

- SBSP count 33、0x0008E83F の DNAM (800,450,200)。
