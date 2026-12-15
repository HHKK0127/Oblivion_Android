# ROAD レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(ROAD) / 実 ESM（2 件、無圧縮）。

## 実測

```text
ROAD count=2 (compressed 0)
  PGRP 2 (16B/点), PGRR 2
ROAD 0x00068BC3: PGRP 28016B = 1751 点（conn 合計 4478）, PGRR 53736B = 4478×12B
ROAD 0x00080EEC: PGRP 5152B = 322 点（conn 合計 746）, PGRR 8952B = 746×12B
PGRR の先頭は float 三つ組（例 106232.4, 140084.0, 22911.0）
```

- PGRP は 16 B/点（xyz f32 + connection u8 + unused3）で既存読みと一致。
- **PGRR の誤り**: 現行は PGRD と同じ 4B（u16 index 2 個）のエッジとして読んでいた。
  ROAD の PGRR は **12B の vec3 接続点配列**で、要素数が PGRP の connection 合計と一致
  （4478 / 746）。xEdit も `wbArray('Point', wbVec3('Point'), ...)`。

## 現行コードとの差分（修正した実バグ）

- `RoadData`: `edges`（4B idx pairs）を `connectionPoints`（vec3 配列 12B stride）に修正。

## 未実装・記録のみ

- PGRP 点ごとの connection バイトは保持しない。

## テスト pin

- ROAD count 2、0x00068BC3 の nodes 1751 / connectionPoints 4478。
