# QUST レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(QUST) / 実 ESM（390 件、無圧縮）。

## 実測

```text
QUST count=390 (compressed 0)
  EDID 390, FULL 343, ICON 283, SCRI 255 (4B), DATA 390 (全件2B flags/priority),
  CTDA 3784 (24B), INDX 2516 (2B s16), QSDT 2978 (1B), CNAM 2338 (log text),
  QSTA 1154 (8B), SCHR 2978 (20B), SCDA 1701 (合計 88,212B),
  SCTX 1881 (合計 246,996B), SCRO 6119 (4B)
CTDA 内訳: クエスト直下 719 / ステージブロック内 950 / QSTA 配下 2115
QSTA 8B: Target FormID u32@0, Compass Marker Ignores Locks u8@4, unused 3B
代表 0x00081DD5 SE46 "The Great Divide":
  SCRI=0x00081F5B, ICON="Quests\iconSEMisc.dds", DATA=01 28 (flags=1 prio=40)
  stages 0: INDX=10, CNAM="A resident of Split has told me...",
  targets[0]: QSTA=0x0001656A flags=0, 直後 CTDA 2 件
```

- **現行 decodeQuest の欠落**:
  1. クエスト直下の CTDA 719 件を全て捨てていた（stage/block が無いため）。
  2. QSTA 1154 件を読まず、付随する CTDA 2115 件も捨てていた。
  3. stage レベルの CTDA バケットが無かった。
  4. SCRI 255 / ICON 283 を QuestData に持っていなかった。
- xEdit の QSTA は 8B（target FormID + compass marker ignores locks u8@4 + unused3）。
  `QuestRecordParser::parse` も @4..7 を objectiveIndex u32 として誤読していたため、
  `flags` と `conditions` を `QuestTarget` に追加して両パーサを修正。
- INDX は xEdit `itS16` のため signed 16 で読むよう修正。
- QSDT/SCHR/SCDA/SCTX/SCRO/CNAM のブロック処理は実測と一致（変更なし）。
- CNAM は末尾 NUL を全除去するよう統一（1 バイト NUL のみ除去していた）。

## 現行コードとの差分（修正した実バグ）

- `decodeQuest`: クエスト直下 CTDA / QSTA targets + conditions / stage CTDA /
  SCRI / ICON / INDX s16 を追加。SCHD もヘッダとして受ける。
- `quest_record.h/.cpp`: `QuestTarget` に `conditions` を追加し、QSTA の flags を
  byte4 から読むよう修正、QSTA 配下 CTDA を保持。

## 未実装・記録のみ

- QUST に CTDT は 0 件。QSDT の run-once 以外の追加解釈なし。
- QuestRecordParser と ESMFile::decodeQuest は依然として二重実装（挙動は揃えた）。

## テスト pin

- QUST count 390、stages 2516 / blocks 2978 / targets 1154。
- CTDA 719 + 950 + 2115 = 3784、bytecode 88212 / source 246996 / refs 6119、
  SCRI 255 / ICON 283。
- 0x00081DD5 の SCRI/ICON/DATA/stage 0/targets[0..1]。
