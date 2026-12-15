# CLAS レコード差分

出典: xEdit `wbDefinitionsTES4.pas`（dev-4.1.6、`sources/xedit-tes4-defs-416.md` 保存）と UESP MFF（`sources/uesp-mff-<tag>.md` 保存）。実 ESM は read-only（`docs/evidence/esm_diff/probe_layouts.py`）。

## 資料

- xEdit 1845-1876: EDID/FULL/DESC/ICON/DATA（52 B: attrs 2×u32, specialization u32, 7×skill s32, flags **u32**, services **u32**, teaches **s8**, max u8, unused u16）。
- UESP: DATA は 48 or 52 B。48 では末尾 3 フィールド（teaches/max/unused）が無い。

## 実測

```text
CLAS 111 件: DATA 52 B = 80 件 / 48 B = 31 件
0x0009712F attrs=(0,5) skills=(12,30,14,15,16,29,18) flags=0x0 services=0x0 teaches=0
```

## 現行コード（`decodeClass`）

- attrs 2×u32、skills 7×u32、flags を **u8**（+0x28）で読む。services/teaches/max は未実装。
- 48 B は guarded read で扱う（xEdit の SetOptionalFrom(5) と整合）。

## 判定

| 項目 | 判定 |
|---|---|
| attrs/skills のオフセット | 一致 |
| flags の型（u32 を u8 で読む） | 型違い（下位 byte のみ。既知 bit 0/1 は同値） |
| services (u32) | 実装済み（`+0x2C`、2026-12-15 実測） |
| teaches (s8) / max (u8) | 実装済み（`+0x30` / `+0x31`、52 B のみ） |
| DATA 48/52 の分岐 | 一致 |

2026-12-15 追記: flags の 4 バイトスロットは値 0/1/2・`+1..+3` 全 0 で u8(+pad) と u32 は判別不能
（現行 u8 読みのまま）。詳細と生値は `02_probe_verdicts.md`。
