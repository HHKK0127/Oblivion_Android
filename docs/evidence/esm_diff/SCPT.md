# SCPT レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(SCPT) / 実 ESM（2393 件、無圧縮）。

## 実測

```text
SCPT count=2393 (compressed 0)
  EDID 2393, SCHR 2393 (全件 20B), SCDA 2393 (全件 1 チャンク),
  SCTX 2393 (全件非空, 合計 2,110,959B),
  SLSD 7266 (24B) / SCVR 7266, SCRV 996 (4B), SCRO 10848 (4B)
SCHR type: 0 Object=2031, 0x100 Magic=97, 1 Quest=265
SCDA 合計 807,893B。SCHR compiledLength == SCDA 長 2393/2393。
SCDA の先頭 4B は全件 1d000000（zlib ヘッダ 78 系は 0 件）。
```

- **SCDA 圧縮は実コーパスに無い**: 全 2393 件で `SCHR.compiledLength` が SCDA の
  実長と一致し、zlib マーカーも 0 件。1 レコード複数 SCDA も 0 件。
  現行 `decodeScript` は SCDA を連結保持しており、非圧縮でも将来の分割でも壊れない
  （変更なし）。
- SCHR 20B の読み（RefCount@4, CompiledSize@8, VariableCount@12, Type@16）は実測一致。
- SLSD/SCVR の変数ペア（7266）・SCRV の参照変数インデックス（996）・SCRO の参照
  FormID（10848）も現行読みで一致。
- 代表 0x0009764C SE09RootGateMania02SCRIPT:
  SCHR=(0, refCount=3, compiled=520, lastVar=7, type=0)、bytecode 520B、
  vars 7、SCRO 1、source 先頭 `scn SE09RootGateMania02SCRIPT`。

## 未実装・記録のみ

- SCDA の zlib 展開は不要（実コーパス 0 件）。将来圧縮 SCDA が出た場合は未対応。

## テスト pin

- SCPT count 2393、bytecode 合計 807893 / vars 7266 / refs 10848。
- 0x0009764C の SCHR 値・bytecode 520B・vars 7・refs 1・source 先頭。
