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

## DATA 30 B の全バイト

```text
オフセット  型      内容
@0          u8      type（0=Blade1H, 1=Blade2H, 2=Blunt1H, 3=Blunt2H, 4=Staff, 5=Bow）
@1..@3      u8×3   padding（実測 1319 件すべて 00 00 00。u32 type の上位 3 バイトではない）
@4..@7      f32     speed（実測 0.80 / 1.30 など）
@8..@11     f32     reach
@12..@15    u32     ignores normal weapon resistance（bool 0/1）
@16..@19    u32     value
@20..@23    u32     health
@24..@27    f32     weight
@28..@29    u16     damage（30 B の終端）
```

- @0 は u8 で 1 バイトのみ。@1..@3 は常に 0 の埋め草で、読むフィールドは無い（xEdit は `wbUnused(3)`、UESP も type を 1 バイト＋同様の並び）。後で別フィールドを足すときもこの 3 バイトを再利用しない。
- 2026-12-16 (#284 phase 5): @4 speed (f32) / @8 reach (f32) / @12 ignores (u32) を
  `WeaponData::speed` / `reach` / `ignoresResistance` に保持するよう追加（値の意味・適用は
  #236/#245 の戦闘式検証側。テスト pin: 0x000966A9 speed=0.80 reach=1.30 ignores=1）。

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
