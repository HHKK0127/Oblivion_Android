# SKIL レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(SKIL) / 実 ESM（21 件、無圧縮）。

## 実測

```text
SKIL count=21 (compressed 0)
  EDID 21, INDX 21 (全件 4B: 12..32), DESC 21, ICON 21,
  DATA 21 (全件 20B), ANAM/JNAM/ENAM/MNAM 各 21 (テキスト zstring)
DATA 20B: Action s32@0 (=INDX), Attribute u32@4, Specialization u32@8,
          Use Values f32×2 @12/@16
代表 0x00000044 SkillAlchemy:
  INDX=19, DATA action=19 attr=1 spec=1 use=5.0 offset=0.5
```

- xEdit: INDX Skill s32 / DESC / ICON / DATA {Action s32, Attribute u32,
  Specialization u32, Use Values[2] float} / ANAM Apprentice / JNAM Journeyman /
  ENAM Expert / MNAM Master。
- 実コーパスに `SKDT` サブレコードは存在しない。**現行コードは存在しない `SKDT` を
  探し、`ANAM` の先頭 4 バイトを属性 ID として読んでいた**ため、全 DATA フィールドが
  0 のままだった（`skill.skillID` は book_reader で使われており実害あり）。

## 現行コードとの差分（修正した実バグ）

- `decodeSkill`: `INDX` と `DATA` 20B から `skillID` / `governingAttribute` /
  `specialization` / `useMult` / `offsetMult` を読むよう修正。
- `iconPath` と ANAM/JNAM/ENAM/MNAM の 4 段階テキスト（`apprenticeText` 等）を追加。

## 未実装・記録のみ

- なし（既存の `fullName` は SKIL に FULL が無いため空のまま）。

## テスト pin

- SKIL count 21、0x00000044 Alchemy の skillID=19 / attr=1 / spec=1 /
  use=5.0 / offset=0.5、DESC/ICON/ランクテキスト非空。
