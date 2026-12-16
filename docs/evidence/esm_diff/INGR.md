# INGR レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(INGR) / UESP `Mod File Format/INGR` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料と実測

```text
INGR records=173
DATA {4: 173}       float weight（両資料・実測一致、現行一致）
ENIT {8: 173}       Value s32 @0, Flags u8 @4, 未使用 3B @5..@7
  flags@4: {0: 6, 1: 121, 3: 46} ; @5..@7 は 000000 / cdcdcd 等のゴミ
EFID {4: 656} / EFIT {24: 656}  code, mag, area, dur, type, actorValue
ICON 173 (zstring), SCRI 15 (4 B FormID), SCIT 16B 5 件（1 レコード最大 1）
FULL 178（複数 FULL はスクリプト効果名）
```

## 判定

- DATA 4 B float weight: 一致（変更なし）。
- ENIT: Value @0、Flags は u8 @4（高 3 バイトは未初期化ゴミ）で確定 → `enitFlags` を実装。
  Value は xEdit s32 / UESP dword で符号が食い違うが、実測は全て非負で実データ判別不能。現行 u32 維持。
- EFIT: mag@4 / area@8 / duration@12 は一致。actorValue@20 が未読だったので `effectActorValues` を追加。
  type@16 は未実装（記録のみ）。
- ICON / SCRI を追加。
- SCIT 16 B（SPEL と同一レイアウト）を初回のみ parse（0x0005589A: script=0x000558C8 school=4 code=COHU hostile=1）。

## テスト pin

- 0x00097613 SEMFlameStalkBruscusDannus: weight=0.1, value=1, enitFlags=1,
  ICON=`Clutter\FlameStalk.dds`, SCRI=0x00040CBD, 4 effects, EFID[0]=REHE, actorValue[0]=8。
- 0x0005589A SE07Greenmote: SCIT script=0x000558C8 school=4 code=COHU hostile=1。
- 2026-12-16 #279 再確認: xEdit は `itS32`（`tmp/wbDefinitionsTES4.pas:3630`）、UESP は dword。
  実 ESM の ENIT Value は INGR 全 173 件で 0..300（負値・2^31 超なし）。
  s32 と u32 は全件で同一値になり、実データからは判別不能のまま（現行 u32 維持）。
