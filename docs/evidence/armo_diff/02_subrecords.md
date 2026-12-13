# #267: ARMO の残りサブレコード（2026-12-13）

`#265` で DATA/BMDT の型を通したあと、未実装だったサブレコードを読む。
UESP Mod File Format/ARMO（`https://en.uesp.net/wiki/Oblivion_Mod:Mod_File_Format/ARMO`）と
実 ESM 全走査（`probe_armo_subrecords.py`）で確認した。

## 追加したフィールド

```text
SCRI  u32          scriptID
ANAM  u16          enchantmentPoints
flag 0x400         questItem（CS の Quest Item）
ICON  string       iconPath        （male icon）
ICO2  string       iconPath2       （female icon）
MOD2  string       worldModelPath       （male world model）
MOD3  string       femaleModelPath      （female biped model）
MOD4  string       femaleWorldModelPath （female world model）
MODB  float(4B)    boundRadius
MO2B  float(4B)    worldBoundRadius
MO3B  float(4B)    femaleBoundRadius
MO4B  float(4B)    femaleWorldBoundRadius
MODT  bytes        modelTextures             （MO2T/MO3T/MO4T も同様）
```

- UESP は `MODB` 系を「4 バイト、用途不明」、`MODT` 系を「24/48/72/96/120/144/192 バイト、
  用途不明」としている。`MODB` の生ビットは float として読める（実例 `0x41684DFC` = 14.52）ため
  float で保持し、`MODT` は用途不明のまま生バイトで保持する。**推測で文字列に分解しない**。
- `MODB` 系は 0.0 の実値がある（MO2B で 41 件）ため、存在フラグ `has*BoundRadius` を別に持つ。

## 実 ESM の分布（全 996 件、`probe_armo_subrecords.py`）

```text
armo=996  quest_flag_0x400=23
present: SCRI 80, ANAM 6, ICON 987, ICO2 323, MOD2 994, MOD3 582, MOD4 364,
         MODB 996, MO2B 994, MO3B 582, MO4B 364,
         MODT 660, MO2T 660, MO3T 380, MO4T 197
modt_sizes: 24 / 48 / 72 / 96 / 120 / 144 / 192（24 の倍数）
```

既知レコード `0x000972BB`:

```text
ICON=Armor\Madness\M\SE32CirionsHelmet.dds
MOD2=Armor\Madness\HelmetCirion_gnd.NIF
MODB=0x41684DFC (14.52f)  MO2B=0x41684DFC
```

## テスト（`ArmoSubrecordTests`、実 ESM が必要）

探索順: `OBLIVION_TEST_ESM` → `OBLIVION_DATA_DIR/Oblivion.esm` → Steam 既定パス。無ければ
`0 run / SKIPPED` を出して失敗にしない。

```text
real ESM parses
996 ARMO records
23 records carry record flag 0x400
80 records carry SCRI
987 records carry ICON
994 records carry MOD2
994 records carry MO2B（存在フラグで数える。実値 0.0 が 41 件あるため値では数えない）
660 records carry MODT
ICON / MOD2 / MO2B(14.52) が既知レコードと一致
```

実行結果:

```text
--- SUITE: ArmoSubrecordTests ---
ARMO Subrecord Test Results
Total: 13 | Pass: 13 | Fail: 0
--- SUITE RESULT: ArmoSubrecordTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped) ===
```

初回は MO2B を「値 > 0」で数えて 953 になり 1 件失敗した。実データに 0.0 が 41 件あるため
存在フラグを追加し、13/13 にした（数え方の誤りであって、読み取りの誤りではない）。

## 未確認

- `MODT/MO2T/MO3T/MO4T` の中身の意味（UESP も不明）。生バイト保持のみ。
- 消費側（inventory / 表示）は今回つないでいない。`#267` の範囲は decode まで。
