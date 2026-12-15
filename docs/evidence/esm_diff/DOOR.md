# DOOR レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(DOOR) / UESP `Mod File Format/DOOR` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料の突き合わせ（先に実施）

- DOOR に **DATA サブレコードは無い**（xEdit・UESP とも）。
  フラグは FNAM の u8（1 バイト）、音は SNAM/ANAM/BNAM の 4 バイト FormID（SOUN）、
  TNAM はランダムテレポート先（CELL/WRLD の FormID、複数可）。
- xEdit: EDID/FULL/Model(MODL,MODB,MODT)/SCRI/SNAM Open Sound/ANAM Close Sound/
  BNAM Loop Sound/FNAM Flags(u8: 0x01 Oblivion Gate, 0x02 Automatic, 0x04 Hidden,
  0x08 Minimal Use)/TNAM random destinations。
- UESP: 同じ（SNAM/ANAM/BNAM formid、FNAM ubyte[1]、TNAM formid）。

## 実測

```text
DOOR records=501
EDID 501, FULL 491, MODL 501, MODB 501, MODT 400
SCRI 180 (4B), SNAM 417 (4B), ANAM 406 (4B), BNAM 20 (4B)
FNAM {1: 501}（すべて 1 バイト）, TNAM 98 (4B, 35 distinct)
DATA 0 件
TNAM の参照先: CELL 61 / WRLD 37 = 98/98 が既存レコード
FNAM 値分布: {0: 450, 1: 24, 4: 2, 8: 13, 12: 12}
```

- 0x000CD33B MQ11BravilOblivionGate:
  SNAM=0x00014EB5, ANAM=0x00014EB6, BNAM=0x000912BB, FNAM=0x01, TNAM=[0x0003E50A]。

## 現行コードとの評価

- SCRI / SNAM / ANAM / FNAM(u8) は一致（既存の読みで正しい）。
- BNAM (loop sound) と TNAM (teleport destinations) が未実装だった。
- MODB/MODT はこれまで通り未実装（記録のみ）。

## 判定

- DoorData に `loopSoundFormID` (BNAM) と `teleportDestinations` (TNAM 配列) を追加。
- DATA は存在しないため触らない。

## テスト pin

- 0x000CD33B: SNAM=0x00014EB5 ANAM=0x00014EB6 BNAM=0x000912BB FNAM=1
  TNAM=[0x0003E50A]。
- BNAM 20 件 / TNAM 合計 98 件。
