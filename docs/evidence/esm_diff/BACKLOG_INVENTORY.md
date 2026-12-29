# #284 ESM 未実装・未消費フィールド棚卸し（read-only 解析）

- 調査日: 2026-12-29
- 対象リポジトリ: `/mnt/c/Users/hiroki.kogarumai/Oblivion_Android` HEAD `465d9028`（作業ツリー clean）
- 制約: リポジトリは編集していない。`Oblivion.esm` の全体再走査は行わず、件数は既存実測 `docs/evidence/esm_diff/*.md` の記載を引用した。
- `tsumugi show 284.1`: `error: NOT_FOUND: task "284.1"`（サブタスクなし）
- 参照: `tsumugi show 284` の notes（2026-12-15〜2026-12-20）、`docs/evidence/esm_diff/INDEX.md`、`docs/evidence/esm_diff/CONSUMERS.md`、各 `TAG.md`、`app/src/main/cpp/assets/esm_reader.{h,cpp}`、`quest/quest_record.*`、`dialogue/dialogue_record.*`、および消費側コード。

## 1. 集計と前提

### 1.1 CONSUMERS.md のサマリ（2026-12-16 時点）

`docs/evidence/esm_diff/CONSUMERS.md:13-17`:

```text
フィールド総数: 959
  本番読み手あり: 618
  本番読み手なし: 341（うちテスト pin のみ 252 / 完全未参照 89）
```

同じ集計を `CONSUMERS.md` の表から再計算した結果も `959 / used 618 / pin_only 252 / zero 89` で一致した（Python で `| \`field\` |` 行を集計）。

### 1.2 重要な前提: CONSUMERS.md は 2026-12-16 スナップショットで、HEAD では一部が解消済み

`CONSUMERS.md:19-44`（2026-12-17 / 2026-12-20 接続済み）に加え、HEAD のコードを `git grep` で再確認した。今回の短リストは「2026-12-16 時点の読み手 0 件」をそのまま転記せず、HEAD で消費側が 0 件のままのものだけを挙げている。主な差分は §4 に除外理由としてまとめた。

- 例: `WeatherData` は `sky_weather_system.h:418-431`（NAM0）、`:451-452`（fogDayFar）、`:641`（precipitationModelPath）、`:833`（transDelta）で消費済み。`ClimateData` は `:791`（volatility）、`:537-543`（weathers）で消費済み。
- 例: `WorldData.climateFormID` は `renderer.cpp:4697` で消費済み。
- 例: `RACE` の体格 4 floats は `npc_manager.cpp:566-567`、`startingHealth` は `ui_character_creation.cpp:749` で消費済み。
- 例: `INFO` の `nextSpeaker` は `dialogue_ai_canon.cpp:691`、`resultScript` は `game/dialogue.cpp:361`、`choiceFormIDs`/`linkFromFormIDs` は `dialogue_record.cpp:115-123` を経由して `dialogue_tree.cpp:64,257` で消費済み。

## 2. 優先度付きショートリスト（20 件）

判定は「リーダが読むが消費側が 0 件」または「リーダ未実装」。消費側 0 件は原則として次のコマンドで `tests`・`third_party`・生成側（`esm_reader.*`、`quest_record.*`、`dialogue_record.*`）を除いて確認した（ヒット 0 はその旨を記載）。

```text
git grep -n -w <field> -- app/src/main/cpp \
  ':!app/src/main/cpp/tests' ':!app/src/main/cpp/third_party' \
  ':!app/src/main/cpp/assets/esm_reader.*' \
  ':!app/src/main/cpp/quest/quest_record.*' \
  ':!app/src/main/cpp/dialogue/dialogue_record.*'
```

1. **P1 NPC_ / CREA — ACBS `calcMin` / `calcMax` と直接配置 PC level offset**
   - リーダ: 実装済み。`esm_reader.cpp:736-737`（NPC_）、`esm_reader.cpp:851-852`（CREA）、`esm_reader.h:305-306`、`:420-421`。
   - 消費側: なし（`calcMin`/`calcMax` は上記 grep で 0 件）。`npc_manager.cpp:207-215` の `resolveNpcLevel` は leveled-list 経路 `npc_manager.cpp:532` からは `playerLevel` 付きで呼ばれるが、直接配置 `renderer.cpp:4885` / `:8224` は `createNPCFromESM(baseFormID, pos)` で `playerLevel=0` の既定値を使う（`npc_manager.h:63-64`）。
   - 根拠: `NPC_.md:8-12`（2482 件、負 level 多数）、`CREA.md:8-12`（914 件、負 level あり）、`NPC_.md:63-65` / `CREA.md:55`（直接配置は clamp 1 のまま、Calc Min/Max 未適用）。

2. **P1 NPC_ / CREA — AIDT `confidence` / `servicesFlags` / `maxTrainingLevel`、INAM `deathItemFormID`**
   - リーダ: 実装済み。`esm_reader.cpp:750-763`（NPC_）、`:870-879`、`:912`（CREA）、`esm_reader.h:339-350`、`:432-442`。
   - 消費側: なし（各フィールドの grep 0 件）。商人は `merchant_factory.cpp:37-61` が `barterGold` 等を使うが、`servicesFlags` と `maxTrainingLevel` は未消費。
   - 根拠: `NPC_.md:11-18`（AIDT 2482 / INAM 200）、`CREA.md:15-18`（AIDT 914 / INAM 9）。

3. **P1 CREA / NPC_ — 移動・戦闘スカラー: CREA `attackReach`(RNAM) / `turningSpeed`(TNAM) / `baseScale`(BNAM) / `footWeight`(WNAM) / `combatStyleFormID`(ZNAM)、NPC_ `combatStyleFormID`(ZNAM)**
   - リーダ: 実装済み。`esm_reader.cpp:884-894`（CREA）、`:778`（NPC_）、`esm_reader.h:444-448`、`:357`。
   - 消費側: なし（各フィールドの grep 0 件）。`npc_manager.cpp` の spawn は `health`/`attackDamage` 等のみ設定（`:315-325`）。
   - 根拠: `CREA.md:16-18`（RNAM 914 / ZNAM 883 / TNAM・BNAM・WNAM 各 914）、`NPC_.md:70`（ZNAM 451）。

4. **P1 WEAP — `ignoresResistance`（読取済み・未消費）と `enchantID` / SCRI / ENAM / ANAM / ICON / MODT（未実装）**
   - リーダ: `ignoresResistance` は実装済み（`esm_reader.cpp:968`、`esm_reader.h:481`）。`enchantID` はフィールド宣言のみ（`esm_reader.h:475`）で `decodeWeapon`（`esm_reader.cpp:952-973`）に代入なし。SCRI/ENAM/ANAM/ICON/MODT は未読（`WEAP.md:51`）。
   - 消費側: `ignoresResistance` と `enchantID` は grep 0 件。`combat_manager.cpp:661-672` は `damage` と型のみ、`item_catalog.cpp:83-89` は名前・重量・価格のみ使用。
   - 根拠: `WEAP.md:14`（1319 件）、`WEAP.md:35-38`（DATA 30 B の実測）。

5. **P1 MGEF — `baseCost` / `resistValue` / `counterEffects` / `lightFormID` / `projectileSpeed` / `effectShaderFormID` / `enchantEffectFormID` / 4 効果音 / `ceEnchantFactor` / `ceBarterFactor` と、SPEL/ENCH/INGR/ALCH の `scriptEffect*`**
   - リーダ: 実装済み。MGEF は `esm_reader.cpp:1692-1755`、`esm_reader.h:674-698`。scriptEffect は `esm_reader.cpp:1581-1591`（SPEL）、`:1650-1656`（ENCH）、`:2819-2825`（INGR）、`:2898-2904`（ALCH）、ヘッダ `esm_reader.h:611-615`、`:660-664`、`:1512-1516`、`:1542-1546`。
   - 消費側: MGEF は `school` / `editorID` / `linkedFormID` のみ `spell_manager.cpp:30-68` で使用。上記の残りフィールドと `counterEffects` は grep 0 件。`scriptEffect*` も grep 0 件（`hasScriptEffect` / `scriptEffectFormID` / `scriptEffectHostile`）。
   - 根拠: `MGEF.md:31-33`（145 件、DATA 64B 144 + 36B 1、ESCE 41）、`MGEF.md:38-42`（REHE/FIDG 代表値）。

6. **P2 REFR/ACHR/ACRE — Extra の `levelModifier`(XLCM) / `openByDefault`(ONAM) / `teleportMarkerFormID`(XRTM) / `speedTreeSeed`(XSED)**
   - リーダ: 実装済み。`esm_reader.cpp:1204-1214`（XRTM / XLCM / ONAM / XSED）、`esm_reader.h:1347-1352`。
   - 消費側: なし。`levelModifier` / `openByDefault` / `teleportMarkerFormID` / `hasSpeedTreeSeed` / `speedTreeSeed` は grep 0 件。
   - 根拠: `REFR.md:10-15`（XLOD 42,981 / XSED 129,302 / XLCM 240 / XRTM 167 / ONAM 106）。

7. **P2 CELL — XCLL 照明・霧（`hasLighting` / `ambientColor` / `directionalColor` / `fogColor` / `fogNear` / `fogFar` / `directionalRotXY` / `directionalRotZ` / `directionalFade` / `fogClip`）と XCCM `climateFormID` / XOWN / XGLB / XRNK / XCLR `regionFormIDs`**
   - リーダ: 実装済み。`esm_reader.cpp:641-655`（XCLL 36 B）、`:660-669`（XCCM/XOWN/XGLB/XRNK/XCLR）、`esm_reader.h:140-158`。
   - 消費側: なし（`CellData` の `hasLighting` / `ambientColor` / `directionalColor` / `fogClip` / `regionFormIDs` 等を参照する非テストコードは grep 0 件。同名の `fogColor`/`ambientColor` ヒットは `distant_lod_manager.h` や `material_system.h` の別構造体）。
   - 根拠: `CELL.md:8-18`（CELL 35494 / XCLL 1770 / XCCM 55 / XOWN 820 / XGLB 1 / XRNK 32 / XCLR 25685）。

8. **P2 INFO — `addTopicFormIDs`（NAME）と未実装 `CTDT` 72 件（20 B 旧条件）**
   - リーダ: `addTopicFormIDs` は実装済み（`esm_reader.cpp:1068-1075`、`esm_reader.h:521`）。CTDT は未実装（`decodeInfoRecord` は CTDA のみ `esm_reader.cpp:1080-1108`、CTDT の grep は `esm_reader.cpp:3271` の PACK のみ；`INFO.md:44`）。
   - 消費側: `addTopicFormIDs` は grep 0 件。`DialogueRecordParser::fromInfoData`（`dialogue_record.cpp:90-136`）は `choiceFormIDs` / `linkFromFormIDs` は変換するが `addTopicFormIDs` をコピーしない。CTDA の `conditions` 自体は `dialogue_filter_engine.cpp:161` で消費済み。
   - 根拠: `INFO.md:8-13`（INFO 19278 / NAME 1342 / CTDT 72 / CTDA 48531）。

9. **P2 REFR/ACHR — XLOD `hasLod` / `lod`（42,981 件）と XACT/XPCI/XMRC/XHRS（希少）**
   - リーダ: 実装済み。`esm_reader.cpp:1234-1254`、`esm_reader.h:1365-1378`。
   - 消費側: なし（`hasLod` / `lod` / `hasXact` / `hasXpci` / `hasXmrc` / `hasXhrs` は grep 0 件）。
   - 根拠: `REFR.md:8-19`（XLOD 42,981 件、XACT 107、XPCI 24、XMRC 101、XHRS 35）。XLOD は REFR の約 4% に付く LOD 配置データ。

10. **P2 WTHR / CLMT — 天候・気候の残り描画フィールド**
    - リーダ: 実装済み。WTHR は `esm_reader.cpp:3641-3728`（DNAM/CNAM/MODL/MODB/NAM0/FNAM/HNAM/DATA/SNAM）、`esm_reader.h:1831-1860`。CLMT は `esm_reader.cpp:2040-2082`（FNAM/GNAM/MODL 含む）、`esm_reader.h:910-938`。
    - 消費側: 一部のみ。`sky_weather_system.h:418-431`（NAM0）、`:451-452`（fogDayFar）、`:641`（precipitationModelPath）、`:833`（transDelta）、`:651-661`（stars/sun/glare getter）は消費済み。WTHR の `cloudTextureUpper/Lower` / `fogDayNear` / `fogNightNear` / `fogNightFar` / `hnamFloats` / `rawData` / `cloudSpeedLower/Upper` / `sunGlare` / `sunDamage` / `precipBeginFadeIn` / `precipEndFadeOut` / `thunderBeginFadeIn` / `thunderEndFadeOut` / `thunderFrequency` / `lightningColor`、および CLMT の `sunriseBegin/End` / `sunsetBegin/End` / `moons` は grep 0 件。`sounds`（WeatherSound）も非生成コードで参照 0 件。
    - 根拠: `WTHR.md:8-20`（37 件、DATA 15B、pin 0x0008EF42）、`CLMT.md:9-22`（19 件、TNAM 6B、pin 0x00044F57）、`sky_weather_system.h:850-864`（現行の時刻判定は 5/7/10/14/17/19 時のハードコード）。

11. **P2 ARMO / CLOT — 女性・ワールド用モデル、テクスチャ、バウンド半径**
    - リーダ: 実装済み。ARMO `esm_reader.cpp:2254-2332`、`esm_reader.h:1056-1070`。CLOT `esm_reader.cpp:2719-2788`、`esm_reader.h:1468-1482`。
    - 消費側: 基本 `modelPath` は `world_data_loader.cpp:242-246`、`bmdtFlags` は `clothing_converter.cpp:36` で消費済み。一方で `worldModelPath` / `femaleModelPath`（CLOT/ARMO 側）/ `femaleWorldModelPath` / `worldModelTextures` / `femaleModelTextures` / `femaleWorldModelTextures` / `femaleBoundRadius` は grep 0 件（`femaleModelPath` の唯一のヒットは `RaceData` の同名フィールド `npc_manager.cpp:442`）。
    - 根拠: `CLOT.md:8-16`（CLOT 604 件、MOD2/3/4 = 600/192/140、MODT/MO2T/MO3T/MO4T = 494/494/144/106）。

12. **P2 SOUN / DOOR / CONT — 音響パラメータと開閉・ループ音 FormID**
    - リーダ: 実装済み。SOUN `esm_reader.cpp:1888-1912`、`esm_reader.h:809-811`。DOOR `esm_reader.cpp:3212-3214`、`esm_reader.h:1603-1609`。CONT `esm_reader.cpp:1818-1819`、`esm_reader.h:750-751`。
    - 消費側: SOUN は `script_functions.cpp:2059-2075` が `soundPath` のみ使用。`minAttenuation` / `maxAttenuation` / `frequencyAdjust` と `openSoundFormID` / `closeSoundFormID` / `loopSoundFormID` / `openSoundID` / `closeSoundID` は grep 0 件。
    - 根拠: `SOUN.md:8-12`（1140 件、SNDX 12 B）、`DOOR.md:18-20`（501 件、SNAM 417 / ANAM 406 / BNAM 20）。

13. **P3 CSTY — CombatStyleData の `dodgeChance` / `lrChance` / `styleFlags` / `doNotAcquire` / `advancedData`**
    - リーダ: 実装済み。`esm_reader.cpp:3729-3746`、`esm_reader.h:1865-1880`。
    - 消費側: なし（`CombatStyleData` の各フィールド参照は非生成コードで 0 件。`dodgeChance` の grep ヒットは `combat_manager.cpp:764-767` の同名ローカル変数で、CSTY を参照しない）。
    - 根拠: `CSTY.md:8-11`（126 件、CSTD 124B×97 等、CSAD 68 件）。

14. **P3 RACE — XNAM `relations`（34 件 / 9 レース）**
    - リーダ: 実装済み。`esm_reader.cpp:2596-2601`、`esm_reader.h:1216`。
    - 消費側: なし（`relations` のヒットは `FactionData.relations` を扱う `faction_manager.cpp:137` のみ。`RaceData.relations` を読む非テストコードは 0 件）。
    - 根拠: `RACE.md:78-80`（34 件 / 9 レース）。

15. **P3 GRAS — `minSlope` / `maxSlope` / `positionRange` / `heightRange` / `colorRange` / `wavePeriod` 等**
    - リーダ: 実装済み。`esm_reader.cpp:3522-3544`、`esm_reader.h:1754-1763`。
    - 消費側: なし（`GrassData` の各フィールド参照は非生成コードで 0 件。`heightRange` のヒットは `distant_lod_horizon.cpp:164` の同名ローカル変数）。
    - 根拠: `GRAS.md:8-12`（108 件、DATA 32 B）。

16. **P3 WATR — `shaderFloats` / `shaderData`（raw 保持のみ）と未消費の関連フィールド**
    - リーダ: 実装済み。`esm_reader.cpp:3545-3615`、`esm_reader.h:1774-1775`。
    - 消費側: `deepColor` / `reflectionColor` / `opacity` は `renderer.cpp:7592-7601` で消費済み。`shaderFloats` / `shaderData` は grep 0 件（`shallowColor` / `dataDamage` / `relatedWaterFormIDs` / `soundFormID` も非生成コードで 0 件。`shallowColor` のヒットは `engine/water_renderer.h:48` の別構造体）。
    - 根拠: `WATR.md:8-12,35-36`（23 件、DATA 102 B、shaderFloats/shaderData は raw 保持のみ）。

17. **P3 REGN / WRLD — RegionData / WorldData のマップ・地域フィールド、および REGN 未実装 `RPLI`/`RPLD`/`RDSD`/`RDOT` 残り 48 B**
    - リーダ: RegionData の RDAT/RDWT/RDOT/RDGS は実装済み（`esm_reader.cpp:2089-2152`、`esm_reader.h:942-984`）。`RPLI`/`RPLD`/`RDSD` は未読（`REGN.md:44-46`、`esm_reader.cpp:2148`）。WorldData の `mapImagePath` / `mapWidth` / `mapHeight` / `mapNorthwestX/Y` / `mapSoutheastX/Y` / `waterFormID` は実装済み（`esm_reader.cpp:1516-1540`、`esm_reader.h:574-580`）。
    - 消費側: WorldData の `climateFormID` は `renderer.cpp:4697` で消費済み。それ以外の WorldData マップ系・`waterFormID`、RegionData の各エントリ、REGN の RPLI/RPLD/RDSD は非生成コードで参照 0 件。
    - 根拠: `WRLD.md:10-15,43-46`（84 件、OFST は保持しない方針）、`REGN.md:9-16,44-46`（211 件、RDWT 262 / RDOT 3506 / RDSD 127）。

18. **P3 FACT — `crimeGoldMultiplier`（CNAM f32）**
    - リーダ: 実装済み。`esm_reader.cpp:2401`、`esm_reader.h:1117`。
    - 消費側: なし（grep 0 件）。`crime_reputation_system.cpp:162,179,324` は FactionData を引くが `crimeGoldMultiplier` を使わない。
    - 根拠: `INDEX.md:48`（FACT 修正済み）、`esm_reader.h:1113-1117`（347/476 件、1 件が 1.5）。

19. **P3 QUST — QuestObjectiveEntry `displayPriority`（未パース）、QuestRecord `extendedFlags` / `altName`（読み取り済み・未消費、`questType` は getter 経由で消費済み）**
    - リーダ: `extendedFlags`(FNAM) / `altName`(ANAM) / `questType`(VNAM) は実装済み（`quest_record.cpp:145-157`、`quest_record.h:160-162`）。`displayPriority` は宣言のみ（`quest_record.h:123`）で代入箇所なし（`git grep -n displayPriority` は宣言 1 件のみ）。
    - 消費側: `displayPriority` / `extendedFlags` / `altName` は grep 0 件。`questType` は `quest_record.h:171-173` の getter を `quest_flow_controller.cpp:498-504` が使用。
    - 根拠: `INDEX.md:69`（QUST 390 件）、`quest_record.h:123,160-162`。

20. **P4 低優先・記録のみ: IDLE `CTDT` 3 件、INGR/ALCH `EFIT type@16`、BOOK/DOOR/ACTI/STAT/TREE/HAIR/CREA の `MODB`/`MODT` 未保持、WRLD `OFST`**
    - リーダ: IDLE CTDT 未実装（`decodeIdleAnimation` `esm_reader.cpp:3336-3354` は CTDA のみ；`IDLE.md:21,30`）。INGR/ALCH EFIT type@16 未実装（`INGR.md:22-23`、`ALCH.md:21`）。MODB/MODT は `BOOK.md:27`、`DOOR.md:34`、`INDEX.md:24,31,52,60,61`、`CREA.md:48`（CREA MODT は #290 で raw 保持済み。WTHR MODL/MODB は HEAD で実装済みのため除外）。WRLD OFST は「消費側が無く重いので保持しない」方針（`WRLD.md:33-34,45`、`INDEX.md:76`）。
    - 消費側: IDLE/EFIT は未実装のため消費対象なし。MODB/MODT は既存の基本 `modelPath` 以外の視覚用途が未接続。OFST は意図的未保持。
    - 根拠: `IDLE.md:10`（CTDT 3）、`INGR.md:12,22-23` / `ALCH.md:12,21`（EFIT 24 B）、各 `TAG.md` の上記行。

## 3. 個別チケット提案（上位 8 件・募集は提案のみ）

### T1. NPC_/CREA の直接配置 PC level offset と ACBS Calc Min/Max を解決する
- 目的: 直接配置（`renderer.cpp:4885,8224`）でも leveled-list 経路と同じ `resolveNpcLevel` を使い、ACBS の負 level を `max(1, playerLevel + level)` で解決する。`calcMin`/`calcMax` は RE 正典で規則を確定してから適用する。
- 受入条件（テスト可能）:
  1. `grep` で直接配置の `createNPCFromESM` 呼び出し 2 箇所が実効 `playerLevel` を渡すことを確認し、host test で `resolveNpcLevel(-5, 10) == 5`、`resolveNpcLevel(-20, 1) == 1`、`resolveNpcLevel(0, 10) == 1` を固定する。
  2. NPC_/CREA 両方で、直接配置由来の runtime NPC の `status.level` が 1 のままにならない境界テストを追加する。
  3. Calc Min/Max は UESP/xEdit/EXE の正典を先に 1 行で確定し、`calcMax == 0` / `level < calcMin` / `level > calcMax` の 3 境界を table-driven test で固定する（規則が確定できない間は条件 3 を別チケットとして残し、推測実装しない）。
- 関連ファイル: `app/src/main/cpp/game/npc_manager.cpp/.h`、`app/src/main/cpp/engine/renderer.cpp`、`app/src/main/cpp/assets/esm_reader.h`、host tests。
- 難易度/優先度: 中 / 高。

### T2. CREA/NPC_ の移動・戦闘メタデータを spawn から runtime へ接続する
- 目的: `CreatureData` の `turningSpeed` / `baseScale` / `footWeight` / `attackReach` / `combatStyleFormID` と `NPCData.combatStyleFormID` を runtime の NPC/戦闘・移動へ反映する。
- 受入条件（テスト可能）:
  1. host ESM pin 0x0009661A（`CREA.md:23-29`）を spawn した runtime NPC が `attackReach=60`、`turningSpeed=0`、`baseScale=1.0`、`footWeight=9.0`、`combatStyleFormID=0x00086E39` を保持するテストを追加する。
  2. `baseScale` が描画/物理スケール、`attackReach` が近接攻撃リーチ、`turningSpeed` が旋回速度へ実際に使われることを unit test で観測する（未設定時の既定値 1.0 / 0 / 1.0 / 3.0 を確認）。
  3. `combatStyleFormID` が CSTY レコードへ解決できる場合、runtime combat style が参照され、未解決でもクラッシュせず安全に既定挙動を維持する。
- 関連ファイル: `game/npc_manager.cpp/.h`、`game/combat_manager.cpp/.h`、`game/npc.h`、`assets/esm_reader.*`、host tests。
- 難易度/優先度: 中 / 高。

### T3. MGEF の魔法効果メタデータと scriptEffect* を魔法実行系へ接続する
- 目的: `MagicEffectData` の `baseCost` / `resistValue` / `counterEffects` / `lightFormID` / `projectileSpeed` / `effectShaderFormID` / 効果音 4 種 / `ceEnchantFactor` / `ceBarterFactor` と、SPEL/ENCH/INGR/ALCH の `scriptEffect*` を spell/alchemy/enchant の実行系で使う。
- 受入条件（テスト可能）:
  1. `MGEF.md:38-42` の pin（REHE: cost=10, resist=-1, light=0x3AB82, proj=1.0, shader=0x562C3, 音 3 種、FIDG: cost=7.5, resist=61, ESCE 3 コード）を読み込み、runtime の効果記述子へ値が載る host test を追加する。
  2. SCIT を含む synthetic SPEL/ENCH/INGR/ALCH で、`scriptEffectFormID` が script VM の起動 hook へ渡り、`scriptEffectHostile` / school / code が伝播することを確認する（副作用は mock hook で検証）。
  3. FormID 未解決の光・音・シェーダが nil のままでも安全に処理され、既存の `spell_manager` テストが通る。
- 関連ファイル: `assets/esm_reader.*`、`game/spell_manager.cpp`、`game/alchemy_system.cpp`、`game/enchanting_system.cpp`、`engine/renderer.cpp`、`script/`、host tests。
- 難易度/優先度: 大 / 高。

### T4. WEAP の残り subrecord を読み、ignoresResistance と enchantID を戦闘・エンチャントへ接続する
- 目的: `decodeWeapon` に SCRI / ENAM / ANAM / ICON / MODT を追加し、`ignoresResistance` を戦闘式へ、`enchantID` をエンチャント・装備表示へ接続する。
- 受入条件（テスト可能）:
  1. synthetic WEAP レコード（SCRI/ENAM/ANAM/ICON/MODT 付き）で `scriptFormID` / `enchantID` / `enchantmentPoints` / `iconPath` / `modelTextures` が保持される host test を追加する。既存 pin 0x000966A9 の DATA 値も回帰確認する。
  2. `ignoresResistance=1` と `0` で、対象の抵抗値（通常武器/魔法抵抗）に対するダメージ計算結果が異なることを unit test で固定する。
  3. `enchantID != 0` の武器を runtime inventory に変換すると `EnchantmentData` が解決され、装備時に参照されることをテストする。
- 関連ファイル: `assets/esm_reader.*`、`game/combat_manager.cpp/.h`、`game/enchanting_system.cpp`、`inventory/item_factory.*` / `game/item_catalog.cpp`、host tests。
- 難易度/優先度: 中 / 高。

### T5. REFR Extra のゲームプレイ系フィールド（XLCM/ONAM/XRTM/XSED）を実行時へ接続する
- 目的: 既に保持済みの `levelModifier` / `openByDefault` / `teleportMarkerFormID` / `speedTreeSeed` をオブジェクト配置・NPC spawn・コンテナ/ドア・植生へ渡す。
- 受入条件（テスト可能）:
  1. synthetic REFR に XLCM (`levelModifier=5`) を付け、`object_placer` から NPC spawn するテストで runtime level が offset 付きで解決される。
  2. synthetic REFR の ONAM 有無で runtime container/door の初期 open 状態が変わる unit test を追加する（ONAM ありで開、なしで閉）。
  3. XRTM の `teleportMarkerFormID` が runtime teleport/door 先へ渡り、未解決時は安全に無視されるテストを追加する。
  4. XSED の `speedTreeSeed` が `PlacedObject` 等 runtime 配置構造へ保持されることを確認する（描画側が未実装なら保持だけをテストする）。
- 関連ファイル: `assets/esm_reader.*`、`world/object_placer.cpp`、`world/world_data.h`、`game/npc_manager.cpp`、`game/container.cpp`、`game/door.cpp`、host tests。
- 難易度/優先度: 中 / 高。

### T6. CELL の XCLL 照明・霧とセル所有/気候/地域フィールドを実行時へ接続する
- 目的: interior cell の XCLL 36 B（ambient/directional/fog color、fog near/far、向き・fade、fog clip）と XCCM/XOWN/XGLB/XRNK/XCLR を runtime のセル状態・描画へ反映する。
- 受入条件（テスト可能）:
  1. `CELL.md:23-27` の pin 0x00010360 を decode し、ambient=0x00191716、fog=0x00161b1d、fogNear=0、fogFar=3000、dirRot=0/0、dirFade=1、fogClip=3000 を runtime セル照明構造体へ正しいバイト順で渡す host test を追加する。
  2. `hasLighting=true` の interior cell へ入るとセル固有の照明/霧が使われ、`hasLighting=false` はグローバル既定へフォールバックする描画状態の unit test を追加する。
  3. XCMM/XOWN/XGLB/XRNK/XCLR の値が runtime cell 状態へ載ることを pin 値で確認する。
- 関連ファイル: `assets/esm_reader.*`、`assets/world_data_loader.cpp`、`world/world_data.h`、`world/cell_loader.cpp`、`engine/renderer.cpp`、host tests。
- 難易度/優先度: 中 / 高。

### T7. WTHR/CLMT の残り天候・気候フィールドを空の描画と遷移へ接続する
- 目的: WTHR の残り DATA/FNAM/HNAM/DNAM/CNAM/SNAM と CLMT の日の出・日の入り・月相を `SkyWeatherSystem` の状態へ反映する。
- 受入条件（テスト可能）:
  1. `WTHR.md:17-20` の pin 0x0008EF42 を読み、cloudSpeedLower=42、cloudSpeedUpper=19、sunGlare=255、sunDamage=255、thunderFrequency=255、lightningColor=(255,255,255)、flags=1 などが sky 状態へ載る host test を追加する。
  2. `CLMT.md:20-22` の pin 0x00044F57 の sunriseBegin=0x24 / sunriseEnd=0x3c / sunsetBegin=0x60 / sunsetEnd=0x78 / moons=3 を入力し、`updateTimeOfDay` がハードコード 5/7/10/14/17/19 ではなく TNAM の境界から時刻帯を決める境界テストを追加する。
  3. `cloudTextureUpper` / `cloudTextureLower` / `fogNightNear` / `fogNightFar` / `hnamFloats` / `rawData` / 各 fade・thunder・lightningColor を消費するコードを追加し、フィールドごとの grep で consumer が 1 件以上見える状態にする。
- 関連ファイル: `engine/sky_weather_system.h`、`engine/renderer.cpp`、`assets/esm_reader.*`、`audio/`、host tests。
- 難易度/優先度: 中〜大 / 高。

### T8. INFO の addTopicFormIDs と CTDT 旧条件 72 件を対話評価へ接続する
- 目的: `NAME`（Add Topics）で追加される DIAL トピックを会話後に開放し、未パースの `CTDT` 20 B（旧条件形式）を `parseCondition` 経路で `InfoData.conditions` へ載せる。
- 受入条件（テスト可能）:
  1. `esm_reader.cpp` の `decodeInfoRecord` に CTDT 20 B の分岐を追加し、PACK の旧条件処理（`esm_reader.cpp:3265-3280`）と共有できる `parseCondition` で synthetic CTDT を読み込む host test を追加する。実コーパスの 72 件が取り込まれたことを件数テストまたは pin テストで確認する。
  2. `DialogueRecordParser::fromInfoData` が `addTopicFormIDs` を runtime のノード/トピック構造へ写し、synthetic INFO（NAME に DIAL FormID）の選択後に該当 DIAL トピックが利用可能トピック集合へ入る unit test を追加する。
  3. 既存の CTDA 条件評価・`choiceFormIDs`/`linkFromFormIDs` の変換、既存の dialogue filter テストが回帰しない。
- 関連ファイル: `assets/esm_reader.cpp/.h`、`dialogue/dialogue_record.cpp/.h`、`dialogue/dialogue_tree.*`、`dialogue/dialogue_filter_engine.*`、host tests。
- 難易度/優先度: 中 / 高。

## 4. 除外理由（「未実装」と混同しないもの）

### 4.1 すでに実装・消費側接続済み（HEAD で確認）

- RACE 体格 4 floats（`maleHeight`/`femaleHeight`/`maleWeight`/`femaleWeight`）: `npc_manager.cpp:566-567` で消費。`startingHealth` は `ui_character_creation.cpp:749` の caller 接続済み（2026-12-20 #016 段 2a）。
- RACE `facegenMainClamp` / `facegenFaceClamp`: `renderer.cpp:4271,4275` で消費済み（CONSUMERS の pin_only は 2026-12-16 時点の古い情報）。
- RACE `hairFormIDs` / `eyeFormIDs`: `renderer.cpp:4179,4191` で消費済み。
- RACE MNAM/FNAM: 実体は 0 B マーカーで、モデルパスは body section の MODL から取得する仕様（`esm_reader.h:1205-1212`、`RACE.md:71-73`）。「fallback 未実装」ではなく、「実データが 0 B のため fallback 不要」と整理。`#003` の実機確認は別途待ち。
- REFR `XLOC` / `XOWN` / `XRNK`: 2026-12-17 に接続済み。`container.cpp:46-55`、`door.cpp:47-55`、`object_placer.cpp:303-312`、`lockpick_system.cpp:48-75`、`crime_reputation_system.cpp:110-111`。`XGLB` も `container.cpp:55` / `door.cpp` / `object_placer.cpp:312` へ伝播。
- REFR `XESP` / `XRGD`: #291（commit `291700bc`）で `resolveReferenceEnableStates`（`esm_reader.cpp:3938-3980` 付近）と `ragdollElements` を接続済み。
- PACK 条件・スケジュール・対象: `renderer.cpp:4491-4554`（packageFlags / scheduleMonth/DayOfWeek/Date / targetKind）、`ai_package.cpp:147-148`、`pack_state_machine.cpp:184-185`。conditions は 2026-12-17 に `ai_package.cpp` / `ai_scheduler.cpp` へ接続済み。
- `QuestData.questRecord`: 2026-12-17 に `quest_flow_controller.cpp::registerQuest` から `activeESMManager()` 経由で接続済み（`CONSUMERS.md:23-25`）。
- `InfoData.conditions`: `dialogue_record.cpp:100-112` で `DialogueCondition` へ変換され、`dialogue_filter_engine.cpp:161` で評価。`DialogueInfoRecord.filterSkill*` / `filterLevel*` / `filterFaction*` は CTDA から派生した重複フィールドで、本体の `conditions` が評価されているため「未消費の挙動欠落」ではない（除外）。
- `InfoData.nextSpeaker` / `resultScript` / `choiceFormIDs` / `linkFromFormIDs`: `dialogue_ai_canon.cpp:691`、`game/dialogue.cpp:361`、`dialogue_record.cpp:115-123`、`dialogue_tree.cpp:64,257` で消費済み。`emotionType` / `emotionValue` は `ResponseData` へ写るが、`ResponseData` の感情フィールドを読む非テストコードは 0 件で、`useEmotionAnimation` は TRDT に存在しない（`dialogue_record.h:250-255`）ため低優先の除外候補。
- `WorldData.climateFormID`: `renderer.cpp:4697` で消費済み（`skyWeatherSystem->setClimate`）。
- `WTHR` MODL/MODB: `esm_reader.cpp:3641-3648` で `precipitationModelPath` / `precipitationBoundRadius` として実装済み。`sky_weather_system.h:641`、`renderer.cpp:4708-4719` で参照。`INDEX.md:65` の「MODL/MODB 未保持」は旧記述。
- `CLMT` FNAM/GNAM/MODL: `esm_reader.cpp:2080-2082` でデコード済みで、`sky_weather_system.h:648-663` の getter が参照。`MODB` は RE v1023 で EXE が読まないと確認済みのため意図的に未読（`esm_reader.cpp:2083-2084`）。`INDEX.md:72` の「未接続」は旧記述。

### 4.2 実コーパス 0 件・意図的未保持（ランタイム要件と切り分け）

- AMMO `SCRI`（実コーパス 0 件、`INDEX.md:33`）、SGST `SCIT`/`SCRI`（0 件、`INDEX.md:36`）、REFR `XCHG`/`XHLT`/`XSOL`（0 件、`INDEX.md:73`）、ACRE `XMRC`/`XHRS`（0 件、`INDEX.md:75`）、QUST `CTDT`（0 件、`INDEX.md:69`）、SCPT `SCDA` zlib 圧縮（0 件、`INDEX.md:49`）。これらは「読めないと困る実データが無い」ため個別チケットの優先対象外。
- `LAND` の `VNML`/`VCLR` は既存方針で保持しない（`INDEX.md:78`、`esm_reader.h` の `TerrainData` コメント）。`WRLD` `OFST` は消費側が無く重いので保持しない方針（`WRLD.md:33-34,45`、`INDEX.md:76`）。
- `CONSUMERS.md` の「テスト pin のみ」には、構造体の補助定数・識別子や、同名フィールドの grep 衝突で「読み手あり」と誤分類されたものも含まれる（`CONSUMERS.md:7-8` の注意書き）。上記ショートリストは個別に HEAD の `git grep -w` で再確認したものだけを採用した。
- `RACE.kBodyGlobalBipedSlot`（`CONSUMERS.md` の zero 1 件）は ESM フィールドではなく内部の biped slot 定数（`esm_reader.h:1199`）で、チケット対象外。

## 5. テスト pin / 検証コマンドの記録

```text
tsumugi show 284          # note 9件（最終 2026-12-20 移管）
tsumugi show 284.1        # error: NOT_FOUND: task "284.1"
git rev-parse --short HEAD   # 465d9028
git status --porcelain       # 出力なし（clean）
python3 (CONSUMERS.md 表集計) # 959 / used 618 / pin_only 252 / zero 89
git grep -n -w <各field> -- app/src/main/cpp ...  # 個別ヒット数を §2 に記載
```

未確認事項:
- `Calc Min/Max` の厳密な適用式（RE 正典の再確認が必要）。本レポートでは「未確認」であり、実装は T1 の条件 3 で分離した。
- 実機での挙動（#284 notes の device queue 項目）は本解析では未実行。
- `Oblivion.esm` の件数は `docs/evidence/esm_diff/*.md` の既存実測を引用しており、本タスクでは再計測していない。
