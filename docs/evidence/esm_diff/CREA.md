# CREA レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(CREA) / UESP `Mod File Format/CREA` / 実 ESM（`probe_npc_crea.py`、読み取り専用）。

## 実測（914 件、無圧縮）

```text
ACBS 16B (914): NPC_ と同一レイアウト
  Flags u32@0, Base spell points u16@4, Fatigue u16@6, Barter gold u16@8,
  Level s16@10, Calc min/max u16@12/@14
  Level 値: 1(308), -2(112), 0(82), 4(37), 6(35), ...（負は PC level offset）
DATA 20B (914): Type u8@0 (0 creature,1 daedra,2 undead,3 humanoid,4 horse,5 giant),
  Combat@1, Magic@2, Stealth@3, Soul@4, unused@5, Health u16@6, unused 2B @8..9,
  Attack Damage u16@10, attributes[8]@12..19
AIDT 12B (914): NPC_ と同一
RNAM 1B (914): Attack reach（NPC_ の RACE FormID とは別物）
ZNAM 883 (CSTY), TNAM 914 (f32 Turning Speed), BNAM 914 (f32 Base Scale),
WNAM 914 (f32 Foot Weight), CSCR 817 (CREA), SCRI 256, INAM 9,
SPLO 1380 (600 レコード), SNAM 1360 (805 レコード; FACT FormID+rank+3B)、
PKID 1652, CNTO 1826
```

代表 0x0009661A SEUncleLeo:
```text
ACBS: flags=0x10248 baseSpell=0 fatigue=165 barter=0 level=2 calc=1/0
AIDT: agg=5 conf=30 energy=80 resp=0
DATA: type=2 combat=40 magic=5 stealth=5 soul=2 health=80 attack=10
      attributes=50,30,35,20,12,60,10,25
RNAM=60, ZNAM=0x00086E39, TNAM=0.0, BNAM=1.0, WNAM=9.0,
CSCR=0x00097A36, SNAM first=0x00019F10, SPLO=[0x0002B53D, 0x00181D0F]
```

## 現行コードとの差分（修正した実バグ）

- ACBS level を byte@4（base spell points）から読み、health/attackDamage も
  `10*level+50` / `5+level*2` の式で作っていた → s16@10 と DATA の実値に修正。
- DATA 20B は Combat/Magic/Stealth を u16 @0/@2/@4 で読んでいた（実体は
  Type@0, Combat@1, Magic@2, Stealth@3 の u8）。例: SEUncleLeo の combat が
  10242 になっていた（正は 40）。soul も存在しない SOUL サブレコードから 0。
- factionID は SNAM の先頭 FormID で結果的に正しかったが、TNAM を
  templateFormID として f32 のビットを FormID 扱いしていた（CREA の TNAM は
  Turning Speed f32）。templateFormID を廃止し turningSpeed を追加。
- RNAM（Attack reach u8）・ZNAM・BNAM・WNAM・CSCR・SCRI・INAM・SPLO・AIDT を追加。
- NpcManager: status.level は負 offset を clamp 1、maxStamina は ACBS Fatigue を使用。

## 未実装・記録のみ

- MODB/MODT の型付き保持は未実装。
- 2026-12-16 #284: SNAM 全 1360 件（805 レコード、8B = FACT FormID + rank u8 + 3B raw）を
  `factions` ベクタに配列化（`factionID` は先頭互換）。代表 0x0009661A 0x19F10。
  FGGS/FGGA/FGTS は CREA に 0 件。
- 2026-12-16 #284: NIFZ/KFFZ（1 サブレコード内に複数 NUL 区切り、合計 modelList 4043 / animationFiles 879）、
  NIFT 4B（338件、全件 0）、CSDT/CSDI/CSDC 669 組（type/soundFormID/chance）、
  NAM0 69 / NAM1 10（blood spray/decal）を実装。
- PC level offset 負値の実解決は 2026-12-16 に部分実装（NPC_.md と同じ: leveled spawn は playerLevel+offset、直接配置は clamp 1）。

## テスト pin

- 0x0009661A SEUncleLeo / 0x00094C2B SECreatureAtronachFlesh5Boss の ACBS/AIDT/DATA/参照値。
- 件数: SCRI 256 / ZNAM 883 / SNAM 805 / INAM 9 / SPLO total 1380。
