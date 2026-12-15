# FLOR レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(FLOR) / UESP `Mod File Format/FLOR` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料と実測

- xEdit: EDID/FULL/Model(MODL,MODB,MODT)/SCRI/PFIG (INGR FormID)/wbSeasons。
- UESP: EDID/FULL/SCRI/PFIG (formid)/PFPC (4 bytes: Spring/Summer/Fall/Winter の各 ingredient
  production)/MODL/MODB/MODT。
- 実 ESM:
```text
FLOR records=155
EDID 155, FULL 154, MODL 155, MODB 155, MODT 102
PFIG 153 (4B; 153/153 が既存 INGR を指す)
PFPC 155 (4B; 値は 64646464=100*4, 50505050=80*4, 32323232=50*4,
          42424242=66*4, 21212121=33*4, 19191919=25*4, 00000000=2)
SCRI 5 (4B)
INGR タグ 0 件 / CNTO タグ 0 件
```

- サンプル: 0x00081EAE SE38Poddim02: PFIG=0x00081E9A, PFPC=0x64646464（全季 100）。
- 0x0007B7CD HarradaUpRightAttackPLANT: SCRI=0x00066707, PFIG=0x0003367D,
  PFPC=0x32323232（全季 50）。

## 現行コードとの差（タグ誤り）

- 現行 `decodeFlora` は `INGR` から ingredient FormID、`CNTO` から harvestChance (float) を読んでいたが、
  FLOR に INGR/CNTO サブレコードは存在せず、常に 0 になっていた。
- 正しくは `PFIG`（FormID）と `PFPC`（4 バイトの季別 production）。

## 判定

- `decodeFlora` を PFIG / PFPC に修正。
- FloraData の `harvestChance` を `seasonProduction[4]`（Spring/Summer/Fall/Winter の u8）に置換し、
  `scriptFormID` (SCRI) を追加。TREE の CNTO 読みは別レコードなので変更しない。

## テスト pin

- 0x00081EAE: ingredientFormID=0x00081E9A, seasonProduction={100,100,100,100}, scriptFormID=0。
- 0x0007B7CD: ingredientFormID=0x0003367D, seasonProduction={50,50,50,50},
  scriptFormID=0x00066707。
- PFIG 153 / SCRI 5 件。
