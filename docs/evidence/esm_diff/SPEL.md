# SPEL レコード差分

出典: xEdit `wbDefinitionsTES4.pas`（dev-4.1.6、`sources/xedit-tes4-defs-416.md` 保存）と UESP MFF（`sources/uesp-mff-<tag>.md` 保存）。実 ESM は read-only（`docs/evidence/esm_diff/probe_layouts.py`）。

## 資料

- xEdit 3430-3468: EDID/FULL/SPIT（Type u8 +3, Cost u32, Level u8 +3, Flags u8 +3）＋ Effects（EFID char4, EFIT 24 B: name char4, magnitude u32, area u32, duration u32, type u32, actorValue s32）。
- UESP: SPIT 16 B（型は dword 表記、実体は同じパック）。

## 現行コード（`decodeSpell`)

- SPIT: type @0、cost @4、level @8。flags @12 は未実装（意図的）。
- EFIT: magnitude @4 / area @8 / duration @12 / actorValue @20。xEdit と一致。

## 判定

| 項目 | 判定 |
|---|---|
| SPIT のオフセット/型 | 一致（u8 読みは u32 スロットの下位 byte） |
| SPIT flags | 未実装 |
| EFIT 24 B のフィールド | 一致 |
| SCIT / 複数 FULL | 未実装（効果音声の名前） |
