# CLMT レコード差分（2026-12-16）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(CLMT) / UESP `Mod File Format/CLMT` /
実 ESM（19 件、無圧縮、`/mnt/d/re/Oblivion.esm` sha256 `a26e21ea...`）。

## 実測

```text
CLMT count=19 (compressed 0)
  EDID 19, WLST 18 (全件 8 の倍数: 8×14, 24×2, 40×1, 56×1),
  FNAM 17 (12B×13 / 13B×4), GNAM 17 (17B×13 / 18B×4),
  MODL 15 (14B×13 / 16B×2), MODB 15 (4B), TNAM 19 (全件 6B)
WLST entries: 14*1 + 2*3 + 1*5 + 1*7 = 32 entries
```

- `WLST` は 1 サブレコード内に **8 B {Weather FormID u32, Chance s32} の配列**が
  入る。18/18 が 8 の倍数で、xEdit の `wbArrayS(WLST, wbStructSK(...))` と一致。
- 現行コードは `WLST >= 64B` を前提に 16 FormID として読んでいた。実データ最大は 56B で
  条件が一度も成立せず、`weatherTypes` は常に全ゼロだった（天候遷移が壊れていた）。
- 代表 0x00044F57 SEWorldClimate:
  WLST 40B = [0x00044F5A 30, 0x00078801 10, 0x00044F59 10, 0x00044F5D 10, 0x00044F5C 10]、
  TNAM = `24 3c 60 78 00 03`（sunrise 0x24/0x3c, sunset 0x60/0x78, volatility 0, moons 3）。
- 0x000C099A ClimateSigil: WLST = [0x000C0999 100]。

## 現行コードとの差分（修正した実バグ）

- `ClimateData::weatherTypes[16]` を廃止し `weathers`（`WeatherEntry { weatherFormID, chance }`）に変更。
- `decodeClimate` は WLST の 8B ストライドを全件展開するよう修正（18 レコード / 32 entries）。
- TNAM 6B の読みは現行一致（変更なし）。

## 未実装・記録のみ

- `FNAM`（Sun Texture）/ `GNAM`（Sun Glare Texture）/ `MODL`/`MODB`（model）は未デコード。
- `weathers` の消費側は現状なし（天候遷移の接続は別作業）。

## テスト pin

- CLMT count 19 / WLST entries total 32。
- 0x00044F57 の WLST 5 件と TNAM の値。
