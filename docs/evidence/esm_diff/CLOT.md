# CLOT レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(CLOT) / UESP `Mod File Format/CLOT` / 実 ESM（`probe_8records.py`、読み取り専用）。

## 資料と実測

```text
CLOT records=604
DATA {8: 604}    value u32 @0 + weight f32 @4（両資料一致、現行一致）
BMDT {4: 604}    u16 biped flags + u8 general flags + 1 pad
                 （byte3 は 0xCD 等のゴミ: 例 3c0002cd。3 バイトのみ保持）
ENAM 404 (4B), ANAM 8 (2B: 100/10/6700/3400/1650/850/450), SCRI 26 (4B)
ICON 599, ICO2 124
MOD2 600 / MOD3 192 / MOD4 140（zstring）
MODB 603 / MO2B 600 / MO3B 192 / MO4B 140（4B float 半径）
MODT 494 / MO2T 494 / MO3T 144 / MO4T 106（24..216B raw）
```

- BMDT general flags: 0x01 hide rings, 0x02 hide amulets, 0x40 non-playable（xEdit/UESP 一致）。
- ANAM は xEdit の `wbEnchantment(True)` に含まれる enchantment points (u16) で、
  UESP の表には記載がないが実測 8 件・2 バイトで ARMO の ANAM と同型。
- DATA 8 B は現行一致。値は 0x000148D4: value=400 weight=1.5。

## 判定

- DATA: 変更なし（一致）。
- BMDT / ANAM / SCRI / ICON / ICO2 / MOD2-4 / *B / *T を ARMO と同様に追加。

## テスト pin

- 0x000148D4 TG10SpringheelJakBoots: value=400 weight=1.5, BMDT=0x000020,
  SCRI=0x000152F9, ENAM=0x000055AD, ANAM=100, ICON=`Clothes\MiddleClass\05\M\Shoes.dds`,
  ICO2=`...\F\Shoes.dds`, MOD2=`...\M\Shoes_gnd.NIF`, MODB≈13.4, MODT=24 B。
