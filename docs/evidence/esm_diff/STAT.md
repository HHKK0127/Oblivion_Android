# STAT レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(STAT) / 実 ESM（6014 件、無圧縮）。

## 実測

```text
STAT count=6014 (compressed 0)
  EDID 6013, MODL 6012, MODB 6012, MODT 5118
代表 0x0009493C: EDID=SE13TrophySword, MODL="Weapons\Jyygylag\Claymore.NIF"
```

- STAT は EDID / MODL / MODB / MODT のみ。現行 `decodeStatic` は EDID と modelPath
  を読んで一致（MODB/MODT は未保持）。変更なし。

## 未実装・記録のみ

- MODB（4B bound radius）と MODT（テクスチャ）は未保持。

## テスト pin

- STAT count 6014、0x0009493C の EDID/MODL。
