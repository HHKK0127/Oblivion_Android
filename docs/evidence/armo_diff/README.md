# ARMO: esm_reader × xEdit/UESP 差分（2026-12-13、read-only）

一次資料:
- xEdit `wbDefinitionsTES4.pas`（branch `dev-4.1.6`、`RegisterRecordDef(ARMO, ...)` は 1696 行）
- UESP `sources/uesp-mff-armo.md`
- 実データ: `Oblivion.esm` の先頭 3 ARMO（`probe_armo.py`）

## 実データ（先頭 1 件）

```
ARMO 0x000972BB
  ENAM size=4   58 72 09 00
  BMDT size=4   03 00 80 00      u16 biped=0x0003, u8 general=0x80(heavy), unused=0
  MODL size=31
  MODB size=4
  MOD2 size=35
  MO2B size=4
  ICON size=38
  DATA size=14  3f 02 | 90 01 00 00 | 07 03 00 00 | cd cc 1c 41
                armor=0x023f(575 -> 5.75) value=400 health=775 weight=9.8
```

## 突き合わせ

```text
subrecord   UESP / xEdit                         port (decodeArmor)                  分類
-------------------------------------------------------------------------------------------------
EDID        string                               read                                 一致
FULL        string                               read                                 一致
SCRI        formid                               -                                    未実装
ENAM        dword (wbEnchantment)                read as enchantmentID                一致（ANAM が無い）
ANAM        word (enchant points)                -                                    未実装
BMDT        4B: u16 biped / u8 general / u8 pad  u32 生値、armorType=bits4-5           型違い（誤分類）
MODL        male biped model                     read as modelPath                    一致
MODB        4B after MODL                        -                                    未実装
MOD2/MO2B   male world model                     -                                    未実装
MOD3/MO3B   female biped model                   -                                    未実装
MOD4/MO4B   female world model                   -                                    未実装
MODT/MO2T/MO3T/MO4T  variable                    -                                    未実装
ICON/ICO2   icon paths                           -                                    未実装
DATA        14B: u16 armor/100, u32 value,       u32@0, u32@4, float@8               型違い（全ずれ）
            u32 health, float weight
record flag 0x400 Quest Item                     -                                    未実装
```

- 実データで port の読みは `armorRating=0x0190023F`、`value=775`（実際は health）、`weight≈0` になる。DATA の全フィールドがずれる。
- `armorType` は BMDT の bit4-5（biped flags）を見ており、heavy の判定は general flags の bit7（`0x00800000`）。実データ `03 00 80 00` は heavy だが port は light と判定する。

## 処方（次増分、コードは未変更）

- BMDT: u32 生値を保持し、`bipedFlags = v & 0xFFFF`、`generalFlags = (v >> 16) & 0xFF` に分解。heavy = `generalFlags & 0x80`、non-playable = `generalFlags & 0x40`。
- DATA: `size == 14` を要求し、`u16 armor`（/100.0f）、`u32 value @2`、`u32 health @6`、`float weight @10`。
- ENAM/ANAM: formID + enchant points（word）。
- 未実装のモデル/アイコン系は、消費側が必要になった時点で追加（現状 `modelPath` は MODL のみ）。
- `ArmorData::flags` は record flags（0x400 Quest Item）に割り当てる（現状未設定）。

## 型修正後（2026-12-13）

`decodeArmor` は DATA を 14B として読み、BMDT の heavy は general flags bit7 で判定する。
実 ESM の先頭 3 件で期待値:

```text
0x000972BB armor=5.75 value=400 health=775 weight=9.8 heavy=True
0x000972B4 armor=5.25 value=190 health=500 weight=8.5 heavy=True
0x000972AA armor=4.75 value=80  health=325 weight=7.5 heavy=True
```

未実装（SCRI / ANAM / MOD2-4 / MODB 系 / MODT 系 / ICON / ICO2 / record flag 0x400）は別増分。
