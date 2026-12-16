# PACK レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(PACK) / UESP `Mod File Format/PACK` / 実 ESM（`probe_pack.py`、読み取り専用）。

## 実測（7209 件、無圧縮）

```text
PKDT 8B (6648): Flags u32@0, Type u8@4, 3B pad（000000 4150 / cdcdcd 919 等のゴミ）
PKDT 4B (561):  Flags u16@0, Type u8@2, 1B pad
PLDT 12B (6576): Type u32@0, FormID/ObjectType u32@4, Radius i32@8（Type 0..5）
PTDT 12B (1776): Type u32@0, FormID/ObjectType u32@4, Count i32@8（Type 0..2）
PSDT 8B (7209): Month u8@0 (全件 0xFF=Any), DayOfWeek u8@1 (0xFF/0..10),
                Date u8@2 (0 等), Time u8@3 (0xFF=Any 3295 件, 0..23),
                Duration u32@4 (hours)
CTDA 24B 6172 件, CTDT 20B 18 件（旧条件形式、未実装・記録のみ）
EDID 7202 件（7 件は EDID 欠落）
```

代表:
- 0x00097641 SEBhishaWorship19x2: PKDT=`00000000 06 cdcdcd` → flags=0 type=6,
  PSDT=`ffff00 13 02000000` → month=FF, dayOfWeek=FF, date=0, time=19, duration=2,
  PLDT=`00000000 136d0600 00000000` → type=0 formID=0x00066D13 radius=0。
- 0x00097640 SE10DyloraForceGreetPlayerDeath: PKDT=`00000000 00 000000` → type=0,
  PSDT=`ffff00 ff 00000000` → time=FF duration=0, PTDT=type 0 formID=0x14 count=0。

## 現行コードとの差分

- PKDT 8B/4B の flags/type 読みは実測一致（8B の type は byte@4、後ろ 3B はゴミ。
  UESP の long Type 表記より xEdit の u8+unused が実データに合う）。
- PLDT/PTDT の 12B レイアウトは一致（type/formid/radius or count）。
- PSDT は Time@3 / Duration@4 のみ読んでいた。Month@0 / DayOfWeek@1 / Date@2 を
  `scheduleMonth` / `scheduleDayOfWeek` / `scheduleDate` として追加（既存 startHour は維持）。
- CTDA は conditionCount に数えている（6172 件一致）。
- 2026-12-16 #284: CTDT 18 件を実装（20B 旧条件形式、先頭 20B は CTDA と同一レイアウトで
  `QuestRecordParser::parseCondition` がそのまま読める）。`AIPackageData` に
  `ctdtCount` と `conditions`（CTDA+CTDT 合計 6190、subrecord 順）を追加。
  `conditionCount` は既存互換のため CTDA のみ 6172 のまま。
  代表 0x0002930D: CTDT 2 件（function 45/value 1.0/param1 20、function 67/param1 0x280AA）。

## テスト pin

- 0x00097641: flags=0 type=6 PSDT month/day=FF date=0 time=19 duration=2、
  PLDT type=0 formID=0x00066D13 radius=0。
- 0x00097640: type=0 time=0xFF duration=0、PTDT type=0 formID=0x14 count=0。
- conditionCount 合計 6172。
