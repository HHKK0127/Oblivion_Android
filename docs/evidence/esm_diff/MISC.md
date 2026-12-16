# MISC レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(MISC) / UESP `Mod File Format/MISC` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料と実測

```text
MISC records=407
DATA {8: 407}
  value@0: 0..5000（上位 0,50,2,10,4,5,3,25）
  weight@4: 0..1000 の通常 float（weight==1000.0 が 1 件: 0x0002A60B）
ICON 400 (zstring), SCRI 96 (4 B FormID)
MODL/MODB/MODT は既存どおり
```

- xEdit は DATA の 2 フィールドを `wbUnion`（value は s32 / Actor Value FormID、weight は
  float / Group u32、decider は `wbMISCActorValueDecider`）とするが、UESP は value dword +
  weight float の 8 バイト。
- 実 ESM 407 件はすべて UESP の value (0..5000) / weight (0.0..1000.0) として整合し、
  Actor Value / Group 分岐に見える値は 0 件。分岐条件は実データ判別不能だが、
  通常経路は一致しているため DATA は変更なし。
- 2026-12-16 #279 再確認: xEdit `wbMISCActorValueDecider`（`tmp/wbDefinitionsTES4.pas:664-679`）は
  `(MainRecord.Flags._Flags and $000000C0) = $000000C0` のときだけ union case 1
  （Actor Value FormID / Group u32）を選ぶ。実 ESM の MISC 407 件の record flags は
  0x0 が 332 件・0x400 が 75 件のみで、bits 6+7 (0xC0) を両方持つレコードは 0 件。
  したがって vanilla では常に case 0 = Value s32 / Weight f32（= UESP の dword/float と
  同値域）で確定。DATA は変更なし（0x00C0 フラグ付きプラグインのみ別レイアウト）。

## 判定

- DATA 8 B（value u32 @0 / weight f32 @4）: 現行一致（変更なし）。
- ICON / SCRI: 未実装だったので追加。

## テスト pin

- 0x00081E61 SE38Item5 "Din's Ashes": value=25, weight=3.0,
  ICON=`Clutter\IconBonemeal.dds`, SCRI=0x0004340F。
- ICON 400 / SCRI 96 件。
