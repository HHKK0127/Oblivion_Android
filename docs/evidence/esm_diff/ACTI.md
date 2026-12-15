# ACTI レコード差分

出典: xEdit `wbDefinitionsTES4.pas`（dev-4.1.6、`sources/xedit-tes4-defs-416.md` 保存）と UESP MFF（`sources/uesp-mff-<tag>.md` 保存）。実 ESM は read-only（`docs/evidence/esm_diff/probe_layouts.py`）。

## 資料

- xEdit 1614-1624: EDID/FULL/MODL/MODB/MODT/SCRI/SNAM（sound FormID）。
- UESP: EDID/FULL/MODL/MODB/MODT/SCRI/SNAM。

## 現行コード（`decodeActivator`)

- EDID/FULL/MODL/SCRI のみ。SNAM 未実装。

## 判定

| 項目 | 判定 |
|---|---|
| EDID/FULL/MODL/SCRI | 一致 |
| SNAM (sound) | 4 B SOUN FormID、50/1252 で実装済み（2026-12-15 実測、詳細 `02_probe_verdicts.md`） |
