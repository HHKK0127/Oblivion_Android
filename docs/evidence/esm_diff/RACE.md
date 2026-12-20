# RACE レコード差分・現行デコード一覧（2026-12-15）

資料: xEdit `wbDefinitionsTES4` RegisterRecordDef(RACE) / 実 ESM（Steam 版 Oblivion.esm、read-only、15 件。RACE は無圧縮）。
UESP MFF の RACE ページは 404 のため、xEdit と実 ESM を根拠とする。

## 1. 現行デコードが返すフィールド（`esm_reader.h: RaceData` / `decodeRace` / `resolveRaceAppearanceCounts`）

| フィールド | 入力 subrecord / 位置 | 現状 | 主な消費箇所 (grep) |
|---|---|---|---|
| formID | レコード ID | 設定 | `renderer.cpp:3519` (RaceEntry), `ui_character_creation.cpp:200` (commit raceFormID), `esm_reader.cpp` race index |
| editorID | EDID | 設定 | `ui_character_creation.cpp:738,744`, `renderer.cpp:3518,3520` (name fallback) |
| fullName | FULL | 設定 | `ui_character_creation.cpp:476,738,743,788`, `renderer.cpp:3518-3520`, `npc_manager.cpp:420` |
| description | DESC | 設定 | `renderer.cpp:3521` (RaceEntry), `race_sex_panel.cpp:911` |
| skillBonuses | DATA +0..13: 7×(u8 AV, s8 bonus), 0xFF skip | 設定 | `ui_character_creation.cpp:779` (applyRaceBonuses), `npc_manager.cpp:409` -> `player.cpp:234` |
| flags | DATA +32..35 u32 (bit0 playable) | 設定 | `ui_character_creation.cpp:735`, `renderer.cpp:3517` (playable filter) |
| attrMale/attrFemale/hasAttr | ATTR 16B = 8 male u8 + 8 female u8 | 設定（15/15 が 16B） | `npc_manager.cpp:411-415` (`race->attr()`), `player.cpp:213` (applyRace); race_decode / race_sex_panel テスト |
| attr(index, female) | 上記アクセサ | 動作 | 同上 + `race_sex_panel_tests.cpp` |
| maleModelPath/femaleModelPath | 現状 MNAM/FNAM（実体 0B）→ 先頭 2 個の MODL fallback | 設定 | `npc_manager.cpp:284,292` (`resolveNpcMeshPath`) |
| spellFormIDs | SPLO 4B × 件数 | 設定 | `npc_manager.cpp:410` -> `player.cpp` applyRace |
| hairFormIDs | HNAM 4B 配列 | 設定 | `esm_reader.cpp:3501` (`resolveRaceAppearanceCounts`) |
| eyeFormIDs | ENAM 4B 配列 | 設定 | `esm_reader.cpp` (`resolveRaceAppearanceCounts`) |
| maleHairCount/femaleHairCount/eyeCount | resolveRaceAppearanceCounts の事後計算 | 設定 | `renderer.cpp:3522-3524` (RaceEntry), `race_sex_panel.cpp:888-890` |
| maleVoiceFormID/femaleVoiceFormID | VNAM 8B（未読） | **0 のまま** | 消費箇所なし（grep 0 件） |
| startingHealth | RACE にフィールド無し（V-664-3 で caller 側） | decoder は **0 のまま**。`startingHealthFor(bool)` = 2×Endurance を追加 | `ui_character_creation.cpp` (`loadRacesFromESM` が `startingHealthFor(false)` を設定), `:484-485`（>0 のときだけ HP+ 表示） |
| maleHeight/femaleHeight/maleWeight/femaleWeight | DATA +16..+31 4 floats | 設定（15/15、値域 0.9〜1.1、0 値 0） | `npc_manager.cpp` (`applyRaceToPlayer` が `player.isFemale()` で選択) → `player.cpp` (`applyRace`、<=0 は 1.0 fallback) → `Player::raceHeight/raceWeight`。実 ESM pin: Argonian male 1.03/1.05、Breton female 0.95/0.90 |

将来フィールド（未実装）: なし（DATA +16..+31 4 floats は 2026-12-20 #016 段 2a、DNAM/CNAM/PNAM/UNAM は 2026-12-15 に実装済み）。

## 2. 実 ESM 実測（15 件）

```text
RACE records=15（無圧縮）
tags: EDID 15, FULL 14, DESC 15, DATA 15 (36B), CNAM 15 (1B), PNAM 7 (4B),
      UNAM 7 (4B), ATTR 15 (16B), VNAM 5 (8B), DNAM 12 (8B), SPLO 26 (4B),
      HNAM 15 (0..88B, 4 の倍数), ENAM 15 (0,4,8,12,16B), SNAM 15 (2B),
      INDX 285 (4B), MODL 137, MODB 137, ICON 227, FGGS/FGGA/FGTS 15,
      XNAM 34 (8B), NAM0/NAM1/MNAM/FNAM 15 (0B)
DATA 36B (15/15):
  +0..13 skill boosts 7×(AV s8, bonus s8), 例 Imperial: (16,+5)(17,+5)(18,+10)(14,+5)(29,+10)(32,+10)(FF,0)
  +16..31 4 floats: maleHeight, femaleHeight, maleWeight, femaleWeight
             例 Argonian: 1.03 / 1.0 / 1.05 / 1.0
  +32..35 u32 flags bit0 playable = 1 は 10 件、0 は 5 件（Sheogorath/GoldenSaint/DarkSeducer/Vampire/Dremora）
ATTR 16B (15/15): 8 male u8 + 8 female u8（現行読み・既存テストと一致）
VNAM 8B: 5/15（Breton: male=0 female=0x00000907、WoodElf: 0x00019204/0x00019204、
         Khajiit: 0x00023FE9×2、DarkElf: 0x000191C4×2、Orc: 0x000224FD×2）
DNAM 8B: 12/15（Male/Female HAIR FormID、例 Imperial 0x00090475 / 0x0001DA83）
CNAM 1B: 15/15（Default Hair Color。Imperial=13, Breton=5, HighElf=15）
PNAM/UNAM 4B: 7/15（float。Breton PNAM=0x40A00000=5.0, UNAM=0x40400000=3.0。
               xEdit は SetRequired だが実コーパス 8 件で欠落）
MNAM/FNAM: 全 15 件 0 バイトのマーカー（モデルパスではない）
```

## 3. 現行コードとの差分と方針（1 フィールドずつ）

- ATTR 16B: 一致（変更なし。v664 実測 / v714 系の属性基礎値テスト済み）。
- DATA skill boosts / flags: 一致（変更なし。skill AV は実測でも 0x0C..0x20）。
- SPLO / HNAM / ENAM: 一致（変更なし）。
- VNAM: 未読だった → maleVoiceFormID/femaleVoiceFormID に実装（消費なし・低リスク）。
  実装済み（実 ESM pin: Breton female=0x00000907、WoodElf male/female=0x00019204、5 件）。
- DNAM: 未実装 → defaultHairMaleFormID/FemaleFormID を追加（消費なし）。
  実装済み（実 ESM pin: Imperial male=0x00090475 female=0x0001DA83）。
- CNAM: 未実装 → defaultHairColor (u8) を追加（消費なし）。
  実装済み（実 ESM pin: Imperial=13）。
- PNAM/UNAM: 未実装 → facegenMainClamp / facegenFaceClamp (f32) を追加。xEdit の required と実データ 7/15 の食い違いは記録のみ。
  PNAM 実装済み（実 ESM pin: Breton=5.0）。
  UNAM 実装済み（実 ESM pin: Breton=3.0）。
- DATA +16..31: 実装済み maleHeight/femaleHeight/maleWeight/femaleWeight（実 ESM pin: Argonian≈1.03、Breton≈0.95 等）。
  - 2026-12-20 #016 段 2a: 消費側を接続。`NpcManager::applyRaceToPlayer` が `player.isFemale()` で
    male/female を選び `Player::RaceBonus.height/weight` に載せ、`Player::applyRace` が
    `Player::raceHeight/raceWeight` へ設定（<=0 は未設定として 1.0 にフォールバック）。
- MNAM/FNAM モデルパス扱い: 実体は 0B マーカーで、現行は先頭 2 個の MODL へ fallback している。
  `npc_manager.cpp:284` が NPC メッシュ解決に使うため、変更は実機確認（#003 とまとめる）まで保留。
  本ファイルでは「実データでは MNAM/FNAM は空マーカー」と記録のみ。
- startingHealth: RACE に供給元フィールド無し（V-664-3）。`RaceData::startingHealthFor(bool)` を追加し
  2×Endurance（level 1、fPCBaseHealthMult 2.0）を返す。`ui_character_creation.cpp::loadRacesFromESM` が
  `displayRace.startingHealth` に caller 側で代入する（Legacy UI に性別トグルが無いため男性行 false）。
  `Player::applyRace` は従来どおり Endurance から `recomputeMaxHealth(true)` で HP を再計算する。
- 2026-12-16 #284: XNAM（34 件 / 9 レース、8B = 対象レース FormID u32 + 関係値 s32;
  例 Khajiit 0x223C7 自己 +5、DarkElf 0x191C1 に 8 件）を `RaceData::relations` に保持。
  SNAM 2B（15/15、例 Imperial 0x358E / Khajiit 0x5B54）を `RaceData::snam` に raw 保持
  （意味は未確立）。FGGS/FGGA/FGTS（200/120/200 B、15/15）は長さ + SHA-1 + 先頭 32 B
  のみ `FaceGenBlob` に保持（例 Khajiit FGGS sha1 3642a2e2…）。
- body/face part の INDX+MODL+MODB+ICON 構造は #286 で実装済み（19 部品）。

## 4. 変更コミット（1 フィールドずつ）

- VNAM / DNAM / CNAM / PNAM / UNAM / maleHeight / femaleHeight / maleWeight / femaleWeight を
  それぞれ単独コミットで追加。既存フィールドの読み・意味は変更なし。
- NPC_ class 確認は `NPC_class.md`。
