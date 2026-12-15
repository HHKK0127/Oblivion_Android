# INFO レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(INFO) / 実 ESM（19278 件、無圧縮）。

## 実測

```text
INFO count=19278 (compressed 0)
  DATA 19278 (3B×19276 / 2B×2), QSTI 19278 (4B), TRDT 23877 (16B),
  NAM1 23877 (response text), NAM2 23877 (acting notes),
  NAME 1342 (4B Add Topics), TCLT 9698 (4B Choices), TCLF 4141 (4B Link From),
  CTDA 48531 (24B), CTDT 72 (20B 旧条件),
  SCHR 19231 (20B), SCHD 47 (24/28B 旧ヘッダ、SCHR 無しレコード),
  SCDA 5552 (合計 132,859B), SCTX 5718 (合計 284,370B), SCRO 8405 (4B)
DATA: Type u8@0, NextSpeaker u8@1 (実測値 0/1/2 のみ), Flags u8@2 (bit flags)
TRDT 16B: Emotion Type u32@0 (0..6), Emotion Value s32@4, unused@8,
          Response Number u8@12 (1..10), unused3
代表 0x0018B2A8: DATA=03 00 02 → type=3 nextSpeaker=0 flags=2,
  QSTI=0x00010602, TRDT emotion=(0, 50) responseNumber=1,
  NAM1="Don't talk such rot.", NAM2="REC - Nord male, Orc male"
```

- **DATA のフラグ誤読**: 現行は byte1 を `infoFlags` としていたが、xEdit は
  Type@0 / NextSpeaker@1 / Flags@2。実測でも byte1 は 0/1/2 の enum のみ、byte2 が
  0/2/10/1/4/16/8/34 のビットフラグ。`nextSpeaker` を追加し `infoFlags` を byte2 に修正
  （dialogue_integration の `info.flags` が正しい値を受けるようになる）。
- **TRDT の型**: emotionType は u32@0、emotionValue は s32@4（旧実装は byte@0/@4）。
  値域は現状同じだが型を一致させた。
- **INFO のリンクリスト欠落**: NAME(Add Topics) / TCLT(Choices) / TCLF(Link From) を
  保持する `addTopicFormIDs` / `choiceFormIDs` / `linkFromFormIDs` を追加。
- **SCHD 47 件**: SCHR の旧形式（先頭 20B は同じヘッダ）。SCHR が無い 47 件で
  結果スクリプトヘッダが 0 のままだったのを decodeInlineScriptHeader で読むよう修正。
- QSTI / NAM1 / NAM2 / CTDA の GetFactionRank/GetStage 抽出 / SCHR/SCDA/SCTX/SCRO は
  既存読みと一致（変更なし）。

## 現行コードとの差分（修正した実バグ）

- `InfoData`: `nextSpeaker` / `addTopicFormIDs` / `choiceFormIDs` / `linkFromFormIDs`
  を追加、`infoFlags` を DATA[2] に、TRDT を u32/s32 読みに修正。
- `decodeInfoRecord`: SCHD をヘッダとして受けるよう修正。

## 未実装・記録のみ

- CTDT 72 件（20B 旧条件形式）は未パース。
- dialogue/dialogue_record.cpp の別パーサは今回触っていない（ESM 経路の InfoData のみ）。

## テスト pin

- INFO 合計 19278、NAME/TCLT/TCLF 1342/9698/4141、scripts 132859/284370/8405。
- 0x0018B2A8 の DATA (type=3 nextSpeaker=0 flags=2) / TRDT / NAM1 / NAM2 / QSTI。
