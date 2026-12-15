# BOOK レコード差分

出典: xEdit `wbDefinitionsTES4.pas`（dev-4.1.6、`sources/xedit-tes4-defs-416.md` 保存）と UESP MFF（`sources/uesp-mff-<tag>.md` 保存）。実 ESM は read-only（`docs/evidence/esm_diff/probe_layouts.py`）。

## 資料

- xEdit 1736-1757: EDID/FULL/MODL/MODB/MODT/ICON/SCRI/ENAM/ANAM/DESC/DATA 10 B（flags u8, teaches s8, value u32, weight f32）。
- UESP: DATA 10 B、同順。

## 実測（既存 #ESM 修正の再確認）

- 887 冊すべて DATA 10 B（`docs/evidence` の既存ログと同じ）。

## 現行コード（`decodeBook`)

- flags @0、teaches @1（0xFF=-1）、value @2、weight @6。一致。

## 判定

| 項目 | 判定 |
|---|---|
| DATA 10 B の型/オフセット | 一致 |
| ICON (zstring) | 884/887、実装済み |
| SCRI (4 B FormID) | 112/887、実装済み |
| ENAM (4 B FormID) | 307/887、実装済み |
| ANAM (2 B u16) | 17/887、実装済み（全 17 件が 1） |
| MODT | 未実装（消費側未接続）。詳細は `02_probe_verdicts.md` |
