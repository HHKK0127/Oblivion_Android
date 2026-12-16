# NPC_ レコード差分（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(NPC_) / UESP `Mod File Format/NPC` / 実 ESM（`probe_npc_crea.py`、全件圧縮 0x40000 を復号して実測）。

## 実測（2482 件）

```text
ACBS 16B (2482): Flags u32@0, Base spell points u16@4, Fatigue u16@6,
                 Barter gold u16@8, Level s16@10, Calc min u16@12, Calc max u16@14
                 Level 値: 10(449), 1(371), 0(268), 4(215), -2(209), ...（負は PC level offset）
AIDT 12B (2482): Aggression@0, Confidence@1, Energy@2, Responsibility@3,
                 Buys/Sells and Services u32@4, Teaches s8@8, Max training level u8@9, unused 2B
DATA 33B (2482): skill[21] @0..20, Health u16@21, unused 2B @23..24,
                 attributes[8] @25..32
CNAM 4B (2482): CLAS formID（NPC_class.md で 2482/2482 解決済み）
RNAM 4B (2482): RACE FormID（15 種すべて既存 RACE）
SNAM 8B x4594（2255 レコード）: FACT FormID + rank u8 + 3 バイト（全 5954 件中 430 種すべて FACT に存在）
INAM 200, SCRI 1089, SPLO 3687 (1182 レコード), HNAM 2373, LNAM 2373,
ENAM 1866 (1 レコード 1 件), HCLR 2482, ZNAM 451, FNAM 2482 (u16)
FGGS 200B / FGGA 120B / FGTS 200B (2482), KFFZ 3, PKID 10467, CNTO 17152
```

代表 0x00096765 SEKnightOfOrderPatrol1:
```text
ACBS: flags=0x100098 baseSpell=102 fatigue=162 barter=5 level=-5 calc=3/0
AIDT: agg=90 conf=100 energy=50 resp=0 services=0 teach=0 max=0
DATA: skills[0..4]=11,33,38,33,16 health=42 attributes=49,41,31,33,44,49,20,50
CNAM=0x00081E0B, RNAM=0x00000907, SNAM=[0x000134D4 (first), 0x0000AA3C],
INAM=0x000134E0,
HNAM=0x0018A891, LNAM=0.58, ENAM=0x00027306, HCLR=0x00464B4F,
ZNAM=0x00078C35, FNAM=0x358E, SPLO=[0x00041F3E]
```

## 現行コードとの差分（修正した実バグ）

- ACBS level を byte@4（base spell points の下位バイト）から読んでいた → s16@10 に修正。
  NpcData::level を int16_t に変更。負値は PC level offset で player level 文脈が無いため
  NpcManager では status.level に max(1, level) を渡す（offset 解決は未実装・記録）。
- ACBS の flags / baseSpellPoints / fatigue / calcMin / calcMax を追加し、
  magicka/stamina を base spell points / fatigue から取るように変更。
- AIDT は旧コードが mood@4 / aiFlags@5（実体は service flags の下位バイト）を読んでいた。
  正しい servicesFlags u32@4、teaches s8@8、maxTrainingLevel u8@9 に修正。
- DATA 33 B が未解析で、health/stamina/magicka を 10*level+50 の式で埋めていた。
  skills[21] / health u16@21 / attributes[8]@25 を解析し、health を DATA から取る。
- RNAM は 4B FormID なのに getString で文字列として読んでいた（ゴミ文字列）。
  FormID のときは raceID のみとし、NpcManager 側で RACE の editorID に解決。
- SNAM（先頭 FACT FormID）を factionID に読む（従来 NPC の factionID は常に 0）。
- 追加: INAM(200) / SCRI(1089) / SPLO(3687) / HNAM(2373) / LNAM(2373) /
  ENAM(1866) / HCLR(2482) / ZNAM(451) / FNAM(2482)。

## 未実装・記録のみ

- 各 NPC の装備/顔アクセサリ等の追加処理（消費側未接続）。
- 2026-12-16 #284: FaceGen 3 種（FGGS 200B / FGGA 120B / FGTS 200B、各 2482 件）を
  `FaceGenBlob`（長さ + SHA-1 20B + 先頭 32B）に保持。SNAM は全 4594 件（2255 レコード、
  8B = FACT FormID + rank u8 + 3B raw）を `factions` ベクタに配列化（`factionID` は先頭互換）。
  代表 0x00096765: SNAM [0x134D4, 0xAA3C]、FGGS sha1 5da2f59b… / FGGA 0d058a66… /
  FGTS f490ab3c…。CREA には FGGS/FGGA/FGTS が 0 件。
- 2026-12-16 #284: `MODL`（2482件）を `modelPath`、`KFFZ`（3件、1 サブレコード内に
  複数の NUL 区切りアニメーション名）を `animationFiles` に保持。NPC_ に NIFZ/NIFT/
  CSDT/CSDI/MOD2..4 は 0 件（CREA 側のみ）。
- PC level offset 負値の実解決は 2026-12-16 に部分実装: レベルドリスト経由の spawn では
  playerLevel を渡して `max(1, playerLevel + level)`（UESP 準拠、最小 1）を適用。
  直接配置（renderer の createNPCFromESM 呼び出し）は playerLevel 未渡しのため従来どおり clamp 1。
  Calc Min/Calc Max の適用は未検証のため未実装。

## テスト pin

- 0x00096765 の上記 ACBS/AIDT/DATA/scalar 値。
- 件数: SCRI 1089 / HNAM 2373 / ENAM 1866 / ZNAM 451 / INAM 200 /
  SNAM 2255 / SPLO total 3687。
