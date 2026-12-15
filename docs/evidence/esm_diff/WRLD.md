# WRLD レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(WRLD) / UESP `Mod File Format/WRLD` /
実 ESM（84 件、無圧縮、`probe_wrld_regn_land.py`）。前半の前提メモにあった `RNAM`（月相）は
Oblivion の WRLD には存在しない（実測タグに `RNAM` は 0 件。月相は CLMT 側の項目）。

## 実測

```text
WRLD count=84 (compressed 0)
  EDID 84, FULL 66, WNAM 30 (parent WRLD FormID),
  CNAM 27 (CLMT FormID), NAM2 54 (WATR FormID), SNAM 39 (music u32),
  ICON 5 (map image zstring: 37B×1, 30B×4),
  MNAM 54 (16B), DATA 84 (全件 1B), NAM0 84 (8B), NAM9 84 (8B),
  OFST 84 (可変 36..70200B; mod8!=0 が 15 件)
```

- `DATA` は全 84 件 1 バイト（xEdit: bit0 Small world / bit1 Can't fast travel /
  bit2 Oblivion worldspace / bit4 No LOD water）。現行コードは `DATA >= 16B` の
  「2 floats offset + 4 bytes bounds」として読んでいたが、この条件は一度も成立せず
  常に 0 だった → `uint8_t flags` に修正。
- `NAM0` / `NAM9` は各 8 バイトの **2 floats**（南西 / 北東の bounds）。現行は `NAM0` を
  i32 として maxX/maxY に読み、`NAM9` を読んでいなかった（bit パターンを整数として
  扱っていたため値が壊れていた）。全 84 件の 336 座標はすべて整数値なので
  `int32_t` へ変換して保持。
- 代表 0x0000003C Tamriel:
  `DATA=00`、`NAM0=(-262144, -282624)`、`NAM9=(286720, 245760)`、
  `NAM2=0x18`、`ICON="Menus\Map\world\Cyrodiil_Resized.dds"`、
  `MNAM` = width 2055 / height 1830 / NW(-59,47) / SE(59,-58)。
- 0x00009F18 SEWorld: `MNAM` = 1024 / 1024 / NW(-32,33) / SE(31,-29)。
- `MNAM` は 16 B で、マップ画像パスではない（パスは `ICON`）。レイアウトは
  width u32@0 / height u32@4 / NW cell x,y s16@8,@10 / SE cell x,y s16@12,@14。
- `OFST` は 8 バイト要素中心の可変長オフセット表（Tamriel 70200 B = 8775 entries、
  他に 4 の倍数で 8 で割り切れない長さが 15 件）。消費側が無く重いので保持しない（記録のみ）。

## 現行コードとの差分（実装）

- `WorldData`: DATA を `flags` 1B、NAM0/NAM9 を f32→int32 の bounds に修正。
- `climateFormID`(CNAM) / `waterFormID`(NAM2) / `music`(SNAM u32) /
  `mapImagePath`(ICON) / `mapWidth/Height` と NW/SE cell 座標(MNAM) を追加。
- 既存の `parentWorldspaceFormID`(WNAM) は一致（変更なし）。

## 未実装・記録のみ

- `OFST`（ワールドオフセット表）は保持しない。
- `MNAM` の意味（マップの座標系）は実測の範囲でフィールド保持のみ、消費側なし。

## テスト pin

- WRLD count 84。
- 0x0000003C: flags=0 / bounds / NAM2=0x18 / ICON / MNAM(2055×1830, NW(-59,47), SE(59,-58))。
- 0x00009F18: MNAM(1024×1024, NW(-32,33), SE(31,-29))。
