# WEAP レコード差分

出典: xEdit `wbDefinitionsTES4.pas`（dev-4.1.6、`sources/xedit-tes4-defs-416.md` 保存）と UESP MFF（`sources/uesp-mff-<tag>.md` 保存）。実 ESM は read-only（`docs/evidence/esm_diff/probe_layouts.py`）。

## 資料

- xEdit 3568-3597: EDID/FULL/MODL/MODB/MODT/ICON/SCRI/ENAM/ANAM/DATA 30 B（type u8 +3, speed f32, reach f32, ignores u32, value u32, health u32, weight f32, damage u16）。
- UESP: DATA 30 B、フィールド順は同じ。

## 実測

```text
WEAP 1319 件、DATA 30 B が全件
0x000966A9 type=1 speed=0.80 reach=1.30 ignores=1 value=500 health=300 weight=35.00 damage=14
0x000966A7 value=550 health=400 weight=35.00 damage=16
```

## 修正前 → 修正後

| 読取 | 修正前 | 修正後 |
|---|---|---|
| type | u16 @0 | u8 @0 |
| damage | u16 @2 | u16 @28 |
| value | u32 @12 | u32 @16 |
| health | 未読（既定100） | u32 @20 |
| weight | `WNAM`（存在しない）→ 0 なら 5.0 | f32 @24 |

## 判定

型違い・サイズ違い（両資料一致、実測 1319/1319 で 30 B）。修正済み。
未実装: SCRI / ENAM / ANAM / ICON / MODT（既存の未接続項目）。
