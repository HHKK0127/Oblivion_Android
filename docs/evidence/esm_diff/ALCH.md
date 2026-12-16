# ALCH レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(ALCH) / UESP `Mod File Format/ALCH` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料と実測

```text
ALCH records=253
DATA {4: 253}       float weight（一致）
ENIT {8: 253}       Value s32 @0, Flags u8 @4, 未使用 3B @5..@7
  flags@4: {0: 227, 1: 8, 3: 18} ; @5..@7 は 000000 / ffffff / cd.. 等のゴミ
EFID {4: 330} / EFIT {24: 330}
ICON 246 (zstring), SCRI 3 (4 B FormID), SCIT 16B 9 件（1 レコード最大 1）
```

## 判定

- DATA 4 B float weight: 一致（変更なし）。
- ENIT Flags は u8 @4（@5..@7 は未初期化）で確定 → `enitFlags` を実装。
  Value の符号（xEdit s32 / UESP dword）は実測で判別不能、現行 u32 維持。
- EFIT actorValue@20 を追加。type@16 は未実装（記録のみ）。
- ICON / SCRI / SCIT（SPEL と同一 16 B 構成）を実装。

## テスト pin

- 0x0007FC0F SE39DrinkMead: weight=1.0, value=2, enitFlags=3,
  ICON=`Clutter\IconBeer.dds`, SCRI=0x00042BF5, 3 effects, EFID[0]=DRAT, actorValue[0]=1。
- 0x00013205 SE02MaidensTearsPoison: SCIT script=0x0001337A school=2 code=STRP hostile=1。
- 2026-12-16 #279 再確認: xEdit は `itS32`（`tmp/wbDefinitionsTES4.pas:3630`）、UESP は dword。
  実 ESM の ENIT Value は ALCH 全 253 件で 0..1055（負値・2^31 超なし）。
  s32 と u32 は全件で同一値になり、実データからは判別不能のまま（現行 u32 維持）。
