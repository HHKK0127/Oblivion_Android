# MGEF レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(MGEF) / UESP `Mod File Format/MGEF` / 実 ESM（`probe_batch2.py`、読み取り専用）。

## 資料と実測

xEdit と UESP の DATA 構成は一致（36 B 必須 + 28 B 任意 = 64 B）:

```text
+0  Flags u32            (+0 例: 0x01000870 / 0x21001C75)
+4  Base cost f32
+8  Assoc item (actorValue か FormID; xEdit wbUnion)
+12 Magic school u32     (0..5)
+16 Resist value s32     (-1:104, 64:35, 61..68:各1)
+20 Counter Effect Count u16
+22 unused 2B            (cdcd)
+24 Light FormID
+28 Projectile speed f32
+32 Effect shader FormID
+36 Enchant effect FormID (64B のみ)
+40 Casting sound FormID
+44 Bolt sound FormID
+48 Hit sound FormID
+52 Area sound FormID
+56 CE enchant factor f32
+60 CE barter factor f32
ESCE: Counter Effect Count 個の 4-char コード（41 件、4..20B、全件 count と一致）
```

```text
MGEF records=145
DATA {64: 144, 36: 1}
ESCE 41（8B:11, 4B:8, 16B:12, 12B:8, 20B:2）
ICON 137, MODL 141, MODB 141
```

- 代表:
  - 0x0000188C REHE: flags=0x01000870 cost=10.0 school=5 resist=-1 count=0
    light=0x0003AB82 proj=1.0 shader=0x000562C3 enchant=0x0018B577
    casting=0x00146831 bolt=0x00146833 area=0x00146832。
  - 0x00001872 FIDG: flags=0x21001C75 cost=7.5 assoc=8 (actorValue 8) school=2
    resist=61 count=3 ESCE=`DSPL`,`RSFI`,`FISH`。
  - 0x0003ABF5 DARK (36 B): flags=0x01000072 cost=0.0 assoc=0x46 school=3
    resist=-1、任意フィールドは無し。

## 現行コードとの差（型ずれ）

- 現行は DATA の Flags を +16（実体は Resist value）から読んでいた。
  例: REHE の旧 flags = 0xFFFFFFFF（-1）、正しくは 0x01000870。
- 現行は DATA 36 B 未満しか使っておらず、resist/counter/light/proj/shader/任意 28 B と
  ESCE は未実装だった。

## 判定

- DATA を 36 B 必須 / 64 B 任意の xEdit・UESP 一致レイアウトで読み、Flags を @0 に修正。
- resistValue / counterEffectCount / lightFormID / projectileSpeed /
  effectShaderFormID / 任意 7 フィールドと ESCE counterEffects を追加。
- Assoc item の actorValue/FormID 判別は既存の `av <= 200` を維持（実データの
  FIDG=8 actorValue、REHE=8、DARK=0x46 は既存どおり）。分岐規則は xEdit の
  wbMGEFFAssocItemDecider と同義だが、実データでの境界検証は未実施（記録）。

## テスト pin

- 0x0000188C REHE: flags=0x01000870 cost=10.0 school=5 resist=-1 light/proj/shader/任意値。
- 0x00001872 FIDG: flags=0x21001C75 school=2 resist=61 count=3 actorValue=8 ESCE 3 コード。
- 0x0003ABF5 DARK: 36 B で flags=0x01000072、任意フィールド 0。
