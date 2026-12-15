# TREE レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(TREE) / UESP `Mod File Format/TREE` / 実 ESM（142 件、無圧縮）。

## 実測

```text
TREE count=142 (compressed 0)
  EDID 142, MODL 142, MODB 142, MODT 116, ICON 136,
  SNAM 140 (u32 配列: 4B×83, 16B×4, 20B×49, 24B×3, 28B×1 = 合計 369 seeds),
  CNAM 142 (全件32B), BNAM 142 (全件8B)
CNAM 32B: LeafCurvature f32@0, MinLeafAngle f32@4, MaxLeafAngle f32@8,
          BranchDimming f32@12, LeafDimming f32@16, ShadowRadius s32@20,
          RockSpeed f32@24, RustleSpeed f32@28
BNAM 8B: Billboard Width f32@0, Height f32@4
代表 0x0001F392: SNAM=[0x000F0B46], CNAM (2.5,5,85,0.5,0.7,-842150464,1,1),
  BNAM=(270,270)
```

- **現行コードは存在しない INGR/CNTO を探していた**（ingredientFormID / harvestChance は
  常に 0）。正しくは SNAM（seeds）/ CNAM（8値）/ BNAM（2値）。
- 実コーパスに INGR/CNTO は 0 件。

## 現行コードとの差分（修正した実バグ）

- `TreeData` から `ingredientFormID` / `harvestChance` を削除し、seeds / CNAM 8 値 /
  billboard 2 値を追加。
- `decodeTree` を SNAM/CNAM/BNAM レイアウトに修正。

## 未実装・記録のみ

- MODB/MODT は未保持。

## テスト pin

- TREE count 142、seeds 合計 369。
- 0x0001F392 の SNAM/CNAM/BNAM 値。
