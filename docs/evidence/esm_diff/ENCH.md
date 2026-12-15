# ENCH レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(ENCH) / UESP `Mod File Format/ENCH` / 実 ESM（`probe_batch2.py`、読み取り専用）。

## 資料と実測

```text
ENCH records=1542
ENIT {16: 1542}
  Type u32 @0: {3: 70, 2: 21, 1: 10}
  Charge u32 @4, Cost u32 @8
  Flags u8 @12: {0: 91, 1: 10}
  bytes @13..@15 は非ゼロ多数（@13:91, @14:92, @15:88）で 0xCD や "0ES" 等のゴミ
EFID {4: 2411} / EFIT {24: 2411}
SCIT 40 件（16B:37, 12B:2, 4B:1、1 レコード最大 1）
FULL 40 件（全て SCIT の直後。SCIT なしの FULL は 0 件）
```

- xEdit: ENIT = Type u32 / Charge u32 / Cost u32 / No Autocalc Cost u8 + Unused 3。
  UESP: Flags dword "通常 0xCDCDCD00 または 0x00000000、0x01 = Manual Enchant Cost"。
  実データで byte@12 が 0/1、@13..@15 がゴミ → Flags は u8 @12 で確定。
- SCIT の構成は SPEL と同一（+0 FormID, +4 school, +8 code char4, +12 hostile）。
- サンプル:
  - 0x0004FD0B SE12StaffEnchantment: ENIT=`01000000 e8030000 e8030000 01cdcdcd`
    → type=1 charge=1000 cost=1000 flags=1。SCIT=`37680400 04000000 53545250 00 485600`
    → script=0x00046837 school=4 code=STRP hostile=0。FULL='Voice of Sheogorath'。
  - 0x000975FE SE11CiirtaRobeENCH25: ENIT 末尾 `00cdcdcd` → flags=0（旧 u32 読みは 0xCDCDCD00）。
  - 0x0007D45E SE03DuskfangEnchant30A: ENIT 末尾 `01534530` → flags=1、SCIT script=0x0007D444 hostile=1。

## 現行コードとの差

- 現行は ENIT flags を +12 から u32 で読んでいたため、上位 3 バイトの未初期化ゴミが混入。
- SCIT (40 件) が未実装だった。
- FULL は実コーパスでは常に SCIT 直後（スクリプト効果名）で、ENCH 自身の FULL は 0 件。
  現行 `fullName = getString("FULL")` は最初の FULL を拾う（合成テストはトップレベル FULL を
  期待）ため変更しない。記録のみ。

## 判定

- ENIT flags を u8 @12 に修正。
- SCIT を SPEL と同様に実装（EnchantmentData に scriptEffect* を追加）。

## テスト pin

- 0x0004FD0B: type=1 charge=1000 cost=1000 flags=1, SCIT script=0x00046837 school=4 code=STRP hostile=0。
- 0x000975FE: flags=0（ゴミ上位バイト無視）。
- 0x0007D45E: flags=1, SCIT script=0x0007D444 hostile=1。
- SCIT 40 件。
