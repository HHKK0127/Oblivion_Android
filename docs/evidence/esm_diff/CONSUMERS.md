# ESM フィールド消費棚卸し（CONSUMERS）

- 作成日: 2026-12-16（Phase 2, #284 残り掃討の後）
- 対象ヘッダ: `app/src/main/cpp/assets/esm_reader.h`、`app/src/main/cpp/quest/quest_record.h`、`app/src/main/cpp/dialogue/dialogue_record.h` の全データ構造体
- 方法: 各構造体のメンバ宣言を抽出し、`app/src/main/cpp` のテスト以外から識別子を grep。
  読み手からは生成側（`assets/esm_reader.cpp/.h`、`quest/quest_record.cpp/.h`、`dialogue/dialogue_record.cpp/.h`）を除外し、`app/src/main/cpp/tests` は別集計（「テスト pin のみ」）。
- 注意: grep はフィールド名単位のため、複数構造体で同名のフィールド（`flags`、`formID`、`conditions`、`relations` など）は別構造体のヒットを含む場合がある。
  `RaceData.relations` のように同名の別構造体ヒットで「読み手あり」に分類され得るものは、候補表で個別注記する。
- 追加コミット: ヘッダ宣言行の `git blame` による短縮ハッシュ（`?` は blame 取得失敗）。

## サマリ

```text
フィールド総数: 959
  本番読み手あり: 618
  本番読み手なし: 341（うちテスト pin のみ 252 / 完全未参照 89）
```

## 2026-12-17 接続済み（#284 消費側）

上記サマリは 2026-12-16 時点のスナップショット。2026-12-17 に以下を本番コードへ接続した。

- `QuestData.questRecord` → `quest/quest_flow_controller.cpp` の `registerQuest` が
  最小 `QuestRecord` を `activeESMManager()` の `QuestData.questRecord`（stages/objectives/targets/conditions）で補完。
  `AssetManager` が ESM の active pointer を登録/解除。`QuestStageManager` は空 conditions の stage を自動前進しない。
- `InfoData.conditions` → `dialogue/dialogue_record.cpp` の `DialogueRecordParser::fromInfoData` が
  CTDA を `DialogueCondition` へ変換し `decodeFilterConditions` で filter 項目を復元。
  `dialogue/dialogue_integration.cpp::loadFromESM` も同関数を通す。
- REFR `Extra` の `XLOC`/`XOWN`/`XRNK`（`hasLock/lockLevel/lockKeyFormID/lockFlags/ownerFormID/ownerRank/hasOwnerRank`）→
  `world/object_placer.cpp`、`game/container.cpp`、`game/door.cpp`、`game/lockpick_system.cpp`、
  `game/crime_reputation_system.cpp`（鍵開け difficulty/鍵開放、窃盗判定）。
- `AIPackageData.conditions` → `game/ai_package.cpp::applyEsmConditions` と
  `game/ai_scheduler.cpp::applyEsmPackageConditions` が runtime `AIPackage.ctdaConditions` へ遅延反映し
  `PackageStack::evaluate` の選択条件に使用。

## 2026-12-20 接続済み（#016 段2a）

- `RaceData.maleHeight/femaleHeight/maleWeight/femaleWeight` → `game/npc_manager.cpp::applyRaceToPlayer` が
  `player.isFemale()` で male/female を選び `Player::RaceBonus.height/weight` へ渡し、
  `game/player.cpp::applyRace` が `Player::raceHeight/raceWeight` に設定（<=0 は未設定として 1.0 へフォールバック）。
- `RaceData.startingHealth` → `RaceData::startingHealthFor(bool)`（2×Endurance、V-664-3）を追加し、
  `ui/ui_character_creation.cpp::loadRacesFromESM` が `displayRace.startingHealth` を設定
  （Legacy UI は性別トグル無しのため男性行）。

## 読み手 0 件のうちゲーム挙動に効く候補（#284 用）

| 分類 | 構造体.フィールド | 追加 | メモ |
|---|---|---|---|
| 体格・外見 | `RaceData.maleHeight/femaleHeight/maleWeight/femaleWeight` | 4806e9d3 他 | #016 段2 で applyRaceToPlayer に適用予定 |
| 体格・外見 | `RaceData.facegenMainClamp/facegenFaceClamp` | 90a7e383/b686913d | FaceGen スライダ clamp |
| 体格・外見 | `RaceData.faceGenGeometrySymmetric/Asymmetric/TextureSymmetric` | aff85726 | FGGS/FGGA/FGTS の hash+prefix 保持のみ |
| 体格・外見 | `NPCData.faceGenGeometrySymmetric/Asymmetric/TextureSymmetric` | aff85726 | NPC_ 顔生成。CREA は 0 件 |
| 体格・外見 | `NPCData.hairLength / hairColor / faceRace` | e58be032 | キャラ作成・表示側へ未接続 |
| 体格・外見 | `RaceData.maleVoiceFormID/femaleVoiceFormID/defaultHairMaleFormID/defaultHairFemaleFormID/defaultHairColor` | 7bceac77 他 | 音声・既定髪・髪色 |
| 体格・外見 | `RaceData.relations` | aff85726 | XNAM 対人関係。同名 FactionData.relations のヒットとは別で RaceData へは未接続 |
| 体格・外見 | `RaceData.snam` | aff85726 | raw 2B のみ。意味未確立 |
| 移動・当たり判定 | `CreatureData.turningSpeed/baseScale/footWeight` | b54cb7c9 | 移動速度・スケール・接地。CREA 13 種 |
| 移動・当たり判定 | `CreatureData.attackReach / modelList / animationFiles / soundTypes` | b54cb7c9/2df42175 | リーチ・モデル列挙・アニメ・効果音 |
| 移動・当たり判定 | `NPCData.animationFiles` | 2df42175 | KFFZ 3 件 |
| 移動・当たり判定 | `ReferenceData.hasLod/lod (XLOD)` | aff85726 | 42981 件。描画 LOD 未使用 |
| 移動・当たり判定 | `ReferenceData.enableParent/lock/ownership/teleportMarker/levelModifier/openByDefault` | 2df42175 | 配置の有効/施錠/所有/テレポート先/AI レベル補正 |
| 移動・当たり判定 | `ReferenceData.xact/xpci/xmrc/xhrs` | aff85726 | 反射・LOD 以外の希少配置データ |
| 移動・当たり判定 | `WeaponData.ignoresResistance` | 33d2e766 | #236/#245 戦闘式で消費予定 |
| 移動・当たり判定 | `NPCData.calcMin/calcMax/combatStyleFormID` | e58be032 | レベル/戦闘スタイル。Calc Min/Max 未適用 |
| 対話 | `InfoData.nextSpeaker / addTopicFormIDs` | 12db3e43 | 次話者と追加トピック |
| 対話 | `InfoData.conditionFunction / resultScript` | 7ba33dd8/1d7fb0a5 | 情報条件・結果スクリプト |
| 対話 | `DialogueInfoRecord.filterSkillMin/Max/ID, filterLevelMin/Max, filterFactionFormID/filterFactionRankMin` | 7086db52 | 対話フィルタの表示条件へ未接続 |
| クエスト | `QuestData.questRecord` | 1d7fb0a5 | QUST の stages/conditions/scripts が本番から未参照 |
| クエスト | `QuestObjectiveEntry.displayPriority / QuestRecord.extendedFlags/questType/altName` | c7fcfa90 | クエスト UI 表示候補 |
| AI | `AIPackageData.packageFlags / scheduleMonth/DayOfWeek/Date / targetKind` | 16f691b2 他 | スケジュールと対象 |
| AI | `AIPackageData.conditionCount / ctdtCount` | 2df42175 | 条件数。conditions 本体は同名ヒットに注意 |
| AI | `CreatureData.confidence / servicesFlags / maxTrainingLevel / deathItemFormID` | b54cb7c9 | AI 性格・店・訓練・死体アイテム |
| 世界・描画 | `WorldData.map*/climate/water, RegionData.map*/weather/objectFormIDs/grassFormIDs, ClimateData.*` | 164f7002 他 | マップ・気候・地域 |
| 世界・描画 | `CellData.hasLighting/directionalColor/fogClip/climateFormID/owner*/regionFormIDs` | 21d62d48 | セル照明・所有 |
| 世界・描画 | `WeatherData.*（18 件）` | df2b9272 他 | 天候補間・描画 |
| 魔法 | `MagicEffectData.*（14 件）` | 918ccc00 他 | 魔法効果実装へ未接続 |
| 魔法 | `SpellData/EnchantmentData/IngredientData/AlchemyData の scriptEffect*` | fcdaea32 他 | スクリプト効果 |
| アイテム | `ArmorData/ClothingData のモデル・テクスチャ・female*` | 83359cd1/3cc21706 | 外見・装備表示 |
| 音 | `DoorData.openSoundFormID/closeSoundFormID/loopSoundFormID` | 012a5bb4/d1fa9f12 | 開閉音 |

## 全フィールド一覧

### GroupHeader（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `recType` | `38254575` | なし（テスト pin のみ） |
| `groupSize` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:16`, `app/src/main/cpp/assets/esm_integrity.h:20`, `app/src/main/cpp/assets/esm_integrity.h:21` 他5件 |
| `groupLabel` | `ea0fa293` | なし |
| `groupType` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:16` |

### CellData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `worldspaceID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:115`, `app/src/main/cpp/assets/world_data_loader.cpp:120`, `app/src/main/cpp/assets/world_data_loader.cpp:170` 他5件 |
| `gridX` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:129`, `app/src/main/cpp/assets/world_data_loader.cpp:141`, `app/src/main/cpp/assets/world_data_loader.cpp:155` 他5件 |
| `gridY` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:129`, `app/src/main/cpp/assets/world_data_loader.cpp:142`, `app/src/main/cpp/assets/world_data_loader.cpp:155` 他5件 |
| `flags` | `21d62d48` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `isExterior` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:1496`, `app/src/main/cpp/engine/renderer.cpp:3671`, `app/src/main/cpp/engine/renderer.cpp:3871` 他5件 |
| `waterLevel` | `9cd78580` | `app/src/main/cpp/engine/renderer.cpp:3950`, `app/src/main/cpp/engine/renderer.cpp:3951`, `app/src/main/cpp/engine/renderer.cpp:6413` 他5件 |
| `hasWaterLevel` | `9cd78580` | `app/src/main/cpp/engine/renderer.cpp:3950` |
| `waterTypeFormID` | `b7222f25` | `app/src/main/cpp/engine/renderer.cpp:3953`, `app/src/main/cpp/engine/renderer.cpp:6488`, `app/src/main/cpp/engine/renderer.cpp:6490` 他1件 |
| `hasLighting` | `21d62d48` | なし（テスト pin のみ） |
| `ambientColor` | `21d62d48` | `app/src/main/cpp/assets/mesh_loader.h:39`, `app/src/main/cpp/character/face_gen_shader.h:52`, `app/src/main/cpp/engine/material_system.h:76` 他2件 |
| `directionalColor` | `21d62d48` | なし（テスト pin のみ） |
| `fogColor` | `21d62d48` | `app/src/main/cpp/world/distant_lod/distant_lod_manager.cpp:313`, `app/src/main/cpp/world/distant_lod/distant_lod_manager.cpp:314`, `app/src/main/cpp/world/distant_lod/distant_lod_manager.h:78` 他3件 |
| `fogNear` | `21d62d48` | `app/src/main/cpp/world/distant_lod/distant_lod_manager.h:183`, `app/src/main/cpp/world/distant_lod/distant_lod_manager.h:185`, `app/src/main/cpp/world/distant_lod/distant_lod_manager.h:189` |
| `fogFar` | `21d62d48` | `app/src/main/cpp/engine/renderer.cpp:6467`, `app/src/main/cpp/engine/renderer.cpp:6472`, `app/src/main/cpp/engine/renderer.cpp:6477` 他5件 |
| `directionalRotXY` | `21d62d48` | なし |
| `directionalRotZ` | `21d62d48` | なし |
| `directionalFade` | `21d62d48` | なし（テスト pin のみ） |
| `fogClip` | `21d62d48` | なし（テスト pin のみ） |
| `music` | `21d62d48` | `app/src/main/cpp/jni_audio_bridge.h:26`, `app/src/main/cpp/audio/audio_manager.cpp:266`, `app/src/main/cpp/audio/audio_manager.h:80` 他5件 |
| `climateFormID` | `21d62d48` | なし（テスト pin のみ） |
| `ownerFormID` | `21d62d48` | なし（テスト pin のみ） |
| `ownerGlobalFormID` | `21d62d48` | なし |
| `ownerRank` | `21d62d48` | なし |
| `regionFormIDs` | `21d62d48` | なし（テスト pin のみ） |

### AIPackageData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `packageFlags` | `f36352ab` | なし（テスト pin のみ） |
| `packageType` | `f36352ab` | `app/src/main/cpp/engine/renderer.cpp:3718` |
| `scheduleMonth` | `16f691b2` | なし（テスト pin のみ） |
| `scheduleDayOfWeek` | `16f691b2` | なし（テスト pin のみ） |
| `scheduleDate` | `16f691b2` | なし（テスト pin のみ） |
| `startHour` | `f36352ab` | `app/src/main/cpp/engine/renderer.cpp:3717`, `app/src/main/cpp/engine/renderer.cpp:3732`, `app/src/main/cpp/engine/renderer.cpp:3734` 他5件 |
| `scheduleDuration` | `f36352ab` | `app/src/main/cpp/engine/renderer.cpp:3730`, `app/src/main/cpp/engine/renderer.cpp:3732`, `app/src/main/cpp/engine/renderer.cpp:3768` 他1件 |
| `locationType` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:3669`, `app/src/main/cpp/engine/renderer.cpp:3680` |
| `locationFormID` | `f36352ab` | `app/src/main/cpp/engine/renderer.cpp:3670`, `app/src/main/cpp/engine/renderer.cpp:3681`, `app/src/main/cpp/quest/quest_objective_tracker.cpp:222` 他2件 |
| `locationRadius` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:3776`, `app/src/main/cpp/engine/renderer.cpp:3777`, `app/src/main/cpp/engine/renderer.cpp:3792` 他1件 |
| `targetKind` | `f36352ab` | なし（テスト pin のみ） |
| `targetFormID` | `f36352ab` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:306`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:308`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:310` 他5件 |
| `targetCount` | `012a5bb4` | `app/src/main/cpp/script/native_scda_decoder.cpp:1106`, `app/src/main/cpp/script/native_scda_decoder.cpp:1110`, `app/src/main/cpp/script/native_scda_decoder.cpp:1131` |
| `conditionCount` | `2df42175` | なし（テスト pin のみ） |
| `ctdtCount` | `2df42175` | なし（テスト pin のみ） |
| `conditions` | `2df42175` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |
| `resolved` | `f36352ab` | `app/src/main/cpp/animation/animation_player.h:18`, `app/src/main/cpp/animation/animation_player.h:20`, `app/src/main/cpp/animation/animation_player.h:42` 他5件 |

### NPCData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `race` | `38254575` | `app/src/main/cpp/character/face_gen_data.h:35`, `app/src/main/cpp/character/face_gen_morpher.h:128`, `app/src/main/cpp/character/face_gen_morpher.h:251` 他5件 |
| `raceID` | `38254575` | `app/src/main/cpp/character/face_gen_data.h:277`, `app/src/main/cpp/character/face_gen_data.h:285`, `app/src/main/cpp/game/npc_manager.cpp:233` 他5件 |
| `classFormID` | `19fafb7f` | `app/src/main/cpp/game/chargen_commit.cpp:49`, `app/src/main/cpp/game/chargen_commit.cpp:59`, `app/src/main/cpp/game/chargen_commit.h:35` 他1件 |
| `className` | `38254575` | `app/src/main/cpp/game/npc_manager.cpp:229` |
| `acbsFlags` | `e58be032` | なし（テスト pin のみ） |
| `level` | `e58be032` | `app/src/main/cpp/assets/dds_loader.cpp:101`, `app/src/main/cpp/assets/dds_loader.cpp:285`, `app/src/main/cpp/assets/dds_loader.cpp:286` 他5件 |
| `isFemale` | `e58be032` | `app/src/main/cpp/character/face_gen_morpher.cpp:385`, `app/src/main/cpp/character/face_gen_morpher.cpp:484`, `app/src/main/cpp/character/face_gen_morpher.h:252` 他4件 |
| `baseSpellPoints` | `e58be032` | なし（テスト pin のみ） |
| `fatigue` | `e58be032` | `app/src/main/cpp/game/combat_formulas.h:15`, `app/src/main/cpp/game/combat_formulas.h:19`, `app/src/main/cpp/game/combat_formulas.h:69` 他5件 |
| `barterGold` | `1068cc44` | `app/src/main/cpp/game/merchant_factory.cpp:37`, `app/src/main/cpp/game/merchant_factory.cpp:39`, `app/src/main/cpp/game/merchant_factory.cpp:61` 他2件 |
| `calcMin` | `e58be032` | なし（テスト pin のみ） |
| `calcMax` | `e58be032` | なし（テスト pin のみ） |
| `factionID` | `aff85726` | `app/src/main/cpp/game/npc_manager.cpp:254`, `app/src/main/cpp/game/npc_manager.cpp:255`, `app/src/main/cpp/game/npc_manager.cpp:285` 他1件 |
| `factions` | `aff85726` | `app/src/main/cpp/engine/renderer.cpp:4561`, `app/src/main/cpp/engine/renderer.cpp:4564`, `app/src/main/cpp/engine/renderer.cpp:4566` 他5件 |
| `faceGenGeometrySymmetric` | `aff85726` | なし（テスト pin のみ） |
| `faceGenGeometryAsymmetric` | `aff85726` | なし（テスト pin のみ） |
| `faceGenTextureSymmetric` | `aff85726` | なし（テスト pin のみ） |
| `health` | `38254575` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:117`, `app/src/main/cpp/engine/memory_pool.h:195`, `app/src/main/cpp/engine/memory_pool.h:201` 他5件 |
| `stamina` | `38254575` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:119`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:490`, `app/src/main/cpp/engine/renderer.cpp:960` 他5件 |
| `magicka` | `38254575` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:118`, `app/src/main/cpp/engine/renderer.cpp:958`, `app/src/main/cpp/engine/renderer.cpp:4055` 他5件 |
| `skills` | `e58be032` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:15`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:81`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:84` 他5件 |
| `attributes` | `e58be032` | `app/src/main/cpp/assets/mesh_loader.cpp:170`, `app/src/main/cpp/character/face_gen_cache.cpp:192`, `app/src/main/cpp/character/face_gen_shader.h:67` 他5件 |
| `aggression` | `913a54eb` | `app/src/main/cpp/engine/renderer.cpp:1300`, `app/src/main/cpp/ui/debug_menu.h:24` |
| `confidence` | `913a54eb` | なし（テスト pin のみ） |
| `energy` | `913a54eb` | `app/src/main/cpp/third_party/JoltPhysics/Jolt/Physics/Constraints/ContactConstraintManager.cpp:92`, `app/src/main/cpp/third_party/JoltPhysics/Jolt/Physics/Constraints/SpringSettings.h:82`, `app/src/main/cpp/third_party/JoltPhysics/UnitTests/Physics/ContactListenerTests.cpp:510` |
| `responsibility` | `913a54eb` | `app/src/main/cpp/game/crime_reputation_system.cpp:139`, `app/src/main/cpp/include/stb_image.h:1268`, `app/src/main/cpp/include/stb_image.h:1294` 他5件 |
| `servicesFlags` | `e58be032` | なし（テスト pin のみ） |
| `teaches` | `e58be032` | `app/src/main/cpp/engine/renderer.cpp:4285`, `app/src/main/cpp/game/book_reader.cpp:44`, `app/src/main/cpp/game/book_reader.cpp:45` 他4件 |
| `maxTrainingLevel` | `e58be032` | なし（テスト pin のみ） |
| `deathItemFormID` | `e58be032` | なし（テスト pin のみ） |
| `scriptFormID` | `e58be032` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `spellFormIDs` | `e58be032` | `app/src/main/cpp/game/npc_manager.cpp:438` |
| `hairFormID` | `e58be032` | `app/src/main/cpp/character/face_gen_data.h:209`, `app/src/main/cpp/character/face_gen_data.h:282` |
| `hairLength` | `e58be032` | なし（テスト pin のみ） |
| `eyeFormID` | `e58be032` | `app/src/main/cpp/character/face_gen_data.h:210`, `app/src/main/cpp/character/face_gen_data.h:283` |
| `hairColor` | `e58be032` | `app/src/main/cpp/character/face_gen_morpher.h:159` |
| `combatStyleFormID` | `e58be032` | なし（テスト pin のみ） |
| `faceRace` | `e58be032` | なし（テスト pin のみ） |
| `modelPath` | `2df42175` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `animationFiles` | `2df42175` | なし（テスト pin のみ） |
| `aiPackages` | `913a54eb` | `app/src/main/cpp/engine/renderer.cpp:3703`, `app/src/main/cpp/engine/renderer.cpp:3707` |
| `itemFormID` | `19fafb7f` | `app/src/main/cpp/game/barter.cpp:136`, `app/src/main/cpp/game/barter.cpp:139`, `app/src/main/cpp/game/barter.cpp:144` 他5件 |
| `count` | `19fafb7f` | `app/src/main/cpp/jni_bridge.cpp:207`, `app/src/main/cpp/jni_bridge.cpp:208`, `app/src/main/cpp/jni_bridge.cpp:212` 他5件 |
| `items` | `19fafb7f` | `app/src/main/cpp/assets/asset_manager.cpp:1007`, `app/src/main/cpp/assets/asset_manager.cpp:1016`, `app/src/main/cpp/engine/renderer.cpp:1212` 他5件 |

### CreatureData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `modelList` | `2df42175` | なし（テスト pin のみ） |
| `modelListTextureInfo` | `2df42175` | なし（テスト pin のみ） |
| `hasModelListTextureInfo` | `2df42175` | なし（テスト pin のみ） |
| `animationFiles` | `2df42175` | なし（テスト pin のみ） |
| `type` | `2df42175` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |
| `soundFormID` | `2df42175` | `app/src/main/cpp/script/script_functions.cpp:2039`, `app/src/main/cpp/script/script_functions.cpp:2044`, `app/src/main/cpp/script/script_functions.cpp:2058` 他3件 |
| `chance` | `2df42175` | `app/src/main/cpp/game/ai_scheduler.cpp:576`, `app/src/main/cpp/game/barter.cpp:64`, `app/src/main/cpp/game/barter.cpp:68` 他5件 |
| `soundTypes` | `2df42175` | なし（テスト pin のみ） |
| `bloodSprayPath` | `2df42175` | なし（テスト pin のみ） |
| `bloodDecalPath` | `2df42175` | なし |
| `acbsFlags` | `b54cb7c9` | なし（テスト pin のみ） |
| `level` | `b54cb7c9` | `app/src/main/cpp/assets/dds_loader.cpp:101`, `app/src/main/cpp/assets/dds_loader.cpp:285`, `app/src/main/cpp/assets/dds_loader.cpp:286` 他5件 |
| `baseSpellPoints` | `b54cb7c9` | なし（テスト pin のみ） |
| `fatigue` | `b54cb7c9` | `app/src/main/cpp/game/combat_formulas.h:15`, `app/src/main/cpp/game/combat_formulas.h:19`, `app/src/main/cpp/game/combat_formulas.h:69` 他5件 |
| `barterGold` | `b54cb7c9` | `app/src/main/cpp/game/merchant_factory.cpp:37`, `app/src/main/cpp/game/merchant_factory.cpp:39`, `app/src/main/cpp/game/merchant_factory.cpp:61` 他2件 |
| `calcMin` | `b54cb7c9` | なし（テスト pin のみ） |
| `calcMax` | `b54cb7c9` | なし（テスト pin のみ） |
| `creatureType` | `b54cb7c9` | なし（テスト pin のみ） |
| `health` | `b54cb7c9` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:117`, `app/src/main/cpp/engine/memory_pool.h:195`, `app/src/main/cpp/engine/memory_pool.h:201` 他5件 |
| `combat` | `b54cb7c9` | `app/src/main/cpp/animation/animation_player.cpp:248`, `app/src/main/cpp/animation/animation_subscriber.cpp:26`, `app/src/main/cpp/audio/audio_subscriber.cpp:10` 他5件 |
| `magic` | `b54cb7c9` | `app/src/main/cpp/assets/bsa_reader.cpp:166`, `app/src/main/cpp/assets/bsa_reader.h:18`, `app/src/main/cpp/assets/bsa_reader.h:27` 他5件 |
| `stealth` | `b54cb7c9` | なし（テスト pin のみ） |
| `attackDamage` | `b54cb7c9` | `app/src/main/cpp/game/npc_manager.cpp:279` |
| `soulLevel` | `b54cb7c9` | `app/src/main/cpp/game/enchanting_system.cpp:525`, `app/src/main/cpp/game/enchanting_system.cpp:530`, `app/src/main/cpp/game/enchanting_system.cpp:537` 他4件 |
| `attributes` | `b54cb7c9` | `app/src/main/cpp/assets/mesh_loader.cpp:170`, `app/src/main/cpp/character/face_gen_cache.cpp:192`, `app/src/main/cpp/character/face_gen_shader.h:67` 他5件 |
| `aggression` | `b54cb7c9` | `app/src/main/cpp/engine/renderer.cpp:1300`, `app/src/main/cpp/ui/debug_menu.h:24` |
| `confidence` | `b54cb7c9` | なし（テスト pin のみ） |
| `energy` | `b54cb7c9` | `app/src/main/cpp/third_party/JoltPhysics/Jolt/Physics/Constraints/ContactConstraintManager.cpp:92`, `app/src/main/cpp/third_party/JoltPhysics/Jolt/Physics/Constraints/SpringSettings.h:82`, `app/src/main/cpp/third_party/JoltPhysics/UnitTests/Physics/ContactListenerTests.cpp:510` |
| `responsibility` | `b54cb7c9` | `app/src/main/cpp/game/crime_reputation_system.cpp:139`, `app/src/main/cpp/include/stb_image.h:1268`, `app/src/main/cpp/include/stb_image.h:1294` 他5件 |
| `servicesFlags` | `b54cb7c9` | なし（テスト pin のみ） |
| `teaches` | `b54cb7c9` | `app/src/main/cpp/engine/renderer.cpp:4285`, `app/src/main/cpp/game/book_reader.cpp:44`, `app/src/main/cpp/game/book_reader.cpp:45` 他4件 |
| `maxTrainingLevel` | `b54cb7c9` | なし（テスト pin のみ） |
| `factionID` | `aff85726` | `app/src/main/cpp/game/npc_manager.cpp:254`, `app/src/main/cpp/game/npc_manager.cpp:255`, `app/src/main/cpp/game/npc_manager.cpp:285` 他1件 |
| `factions` | `aff85726` | `app/src/main/cpp/engine/renderer.cpp:4561`, `app/src/main/cpp/engine/renderer.cpp:4564`, `app/src/main/cpp/engine/renderer.cpp:4566` 他5件 |
| `scriptFormID` | `b54cb7c9` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `deathItemFormID` | `b54cb7c9` | なし（テスト pin のみ） |
| `spellFormIDs` | `b54cb7c9` | `app/src/main/cpp/game/npc_manager.cpp:438` |
| `attackReach` | `b54cb7c9` | なし（テスト pin のみ） |
| `combatStyleFormID` | `b54cb7c9` | なし（テスト pin のみ） |
| `turningSpeed` | `b54cb7c9` | なし（テスト pin のみ） |
| `baseScale` | `b54cb7c9` | なし（テスト pin のみ） |
| `footWeight` | `b54cb7c9` | なし（テスト pin のみ） |
| `inheritsSoundsFrom` | `b54cb7c9` | なし（テスト pin のみ） |
| `aiPackages` | `f36352ab` | `app/src/main/cpp/engine/renderer.cpp:3703`, `app/src/main/cpp/engine/renderer.cpp:3707` |

### WeaponData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `damage` | `38254575` | `app/src/main/cpp/engine/renderer.cpp:1685`, `app/src/main/cpp/engine/renderer.cpp:1720`, `app/src/main/cpp/engine/renderer.cpp:2475` 他5件 |
| `value` | `38254575` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `0a587452` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `health` | `0a587452` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:117`, `app/src/main/cpp/engine/memory_pool.h:195`, `app/src/main/cpp/engine/memory_pool.h:201` 他5件 |
| `enchantID` | `38254575` | なし |
| `weaponType` | `7b11356e` | `app/src/main/cpp/audio/audio_subscriber.cpp:126`, `app/src/main/cpp/audio/audio_subscriber.cpp:127`, `app/src/main/cpp/audio/audio_subscriber.cpp:150` 他5件 |
| `speed` | `33d2e766` | `app/src/main/cpp/animation/animation_player.cpp:31`, `app/src/main/cpp/animation/animation_player.cpp:41`, `app/src/main/cpp/animation/animation_player.cpp:53` 他5件 |
| `reach` | `33d2e766` | `app/src/main/cpp/jni_bridge.cpp:1064`, `app/src/main/cpp/engine/renderer.cpp:58`, `app/src/main/cpp/engine/renderer.cpp:3240` 他5件 |
| `ignoresResistance` | `33d2e766` | なし（テスト pin のみ） |

### QuestData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `flags` | `38254575` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `priority` | `38254575` | `app/src/main/cpp/assets/archive_list.h:89`, `app/src/main/cpp/assets/archive_list.h:92`, `app/src/main/cpp/assets/asset_manager.cpp:478` 他5件 |
| `scriptFormID` | `12db3e43` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `iconPath` | `12db3e43` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `questRecord` | `1d7fb0a5` | なし（テスト pin のみ） |

### InfoData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `dialFormID` | `7ba33dd8` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:70` |
| `responseText` | `7ba33dd8` | `app/src/main/cpp/dialogue/dialogue_history.cpp:24`, `app/src/main/cpp/dialogue/dialogue_history.cpp:57`, `app/src/main/cpp/dialogue/dialogue_history.cpp:62` 他5件 |
| `actingNotes` | `05d0cecc` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:72`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:84` |
| `responseType` | `05d0cecc` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:73`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:82` |
| `nextSpeaker` | `12db3e43` | なし（テスト pin のみ） |
| `infoFlags` | `12db3e43` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:74` |
| `emotionType` | `12db3e43` | なし（テスト pin のみ） |
| `emotionValue` | `12db3e43` | なし（テスト pin のみ） |
| `responseNumber` | `05d0cecc` | `app/src/main/cpp/dialogue/voice_sound_db.cpp:25`, `app/src/main/cpp/dialogue/voice_sound_db.cpp:26`, `app/src/main/cpp/dialogue/voice_sound_db.cpp:94` 他5件 |
| `addTopicFormIDs` | `12db3e43` | なし（テスト pin のみ） |
| `choiceFormIDs` | `12db3e43` | なし（テスト pin のみ） |
| `linkFromFormIDs` | `12db3e43` | なし（テスト pin のみ） |
| `factionFormID` | `05d0cecc` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:349`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:364`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:410` 他5件 |
| `factionRank` | `05d0cecc` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:455`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:76`, `app/src/main/cpp/dialogue/dialogue_tree.cpp:59` 他4件 |
| `questFormID` | `7ba33dd8` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:385`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:388`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:396` 他5件 |
| `questStage` | `05d0cecc` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:444`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:78`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:91` 他2件 |
| `conditionFunction` | `7ba33dd8` | なし |
| `conditions` | `d4324c80` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |
| `resultScript` | `1d7fb0a5` | なし（テスト pin のみ） |

### DialogData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `questName` | `38254575` | なし |
| `flags` | `12db3e43` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `dialogType` | `12db3e43` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:62`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:73` |
| `questFormIDs` | `12db3e43` | `app/src/main/cpp/quest/quest_rewards.cpp:211`, `app/src/main/cpp/quest/quest_rewards.cpp:212`, `app/src/main/cpp/quest/quest_rewards.cpp:218` 他1件 |
| `infos` | `7ba33dd8` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:66`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:93`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:110` 他5件 |

### WorldData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `flags` | `164f7002` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `minX` | `164f7002` | `app/src/main/cpp/assets/world_data_loader.cpp:74`, `app/src/main/cpp/assets/world_data_loader.cpp:81`, `app/src/main/cpp/assets/world_data_loader.h:83` 他5件 |
| `maxX` | `164f7002` | `app/src/main/cpp/assets/world_data_loader.cpp:76`, `app/src/main/cpp/assets/world_data_loader.cpp:81`, `app/src/main/cpp/assets/world_data_loader.h:84` 他5件 |
| `parentWorldspaceFormID` | `9cd78580` | なし（テスト pin のみ） |
| `climateFormID` | `164f7002` | なし（テスト pin のみ） |
| `waterFormID` | `164f7002` | なし（テスト pin のみ） |
| `music` | `164f7002` | `app/src/main/cpp/jni_audio_bridge.h:26`, `app/src/main/cpp/audio/audio_manager.cpp:266`, `app/src/main/cpp/audio/audio_manager.h:80` 他5件 |
| `mapImagePath` | `164f7002` | なし（テスト pin のみ） |
| `hasMapData` | `164f7002` | なし（テスト pin のみ） |
| `mapWidth` | `164f7002` | なし（テスト pin のみ） |
| `mapHeight` | `164f7002` | なし（テスト pin のみ） |
| `mapNorthwestX` | `164f7002` | なし（テスト pin のみ） |
| `mapNorthwestY` | `164f7002` | なし（テスト pin のみ） |
| `mapSoutheastX` | `164f7002` | なし（テスト pin のみ） |
| `mapSoutheastY` | `164f7002` | なし（テスト pin のみ） |

### SpellData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `spellType` | `00ad6f1c` | なし |
| `cost` | `38254575` | `app/src/main/cpp/character/face_lod_manager.h:253`, `app/src/main/cpp/collision/aabb_tree.cpp:301`, `app/src/main/cpp/collision/aabb_tree.cpp:310` 他5件 |
| `level` | `38254575` | `app/src/main/cpp/assets/dds_loader.cpp:101`, `app/src/main/cpp/assets/dds_loader.cpp:285`, `app/src/main/cpp/assets/dds_loader.cpp:286` 他5件 |
| `flags` | `fcdaea32` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `hasScriptEffect` | `fcdaea32` | なし（テスト pin のみ） |
| `scriptEffectFormID` | `fcdaea32` | なし（テスト pin のみ） |
| `scriptEffectSchool` | `fcdaea32` | なし（テスト pin のみ） |
| `scriptEffectCode` | `fcdaea32` | なし（テスト pin のみ） |
| `scriptEffectHostile` | `fcdaea32` | なし（テスト pin のみ） |
| `effectFormIDs` | `38254575` | `app/src/main/cpp/game/alchemy_system.cpp:72`, `app/src/main/cpp/game/alchemy_system.cpp:73`, `app/src/main/cpp/game/alchemy_system.cpp:75` 他5件 |
| `effectMagnitudes` | `38254575` | `app/src/main/cpp/game/alchemy_system.cpp:81`, `app/src/main/cpp/game/alchemy_system.cpp:82`, `app/src/main/cpp/game/alchemy_system.cpp:227` 他5件 |
| `effectAreas` | `38254575` | `app/src/main/cpp/game/spell_manager.cpp:142` |
| `effectDurations` | `38254575` | `app/src/main/cpp/game/enchanting_system.cpp:325`, `app/src/main/cpp/game/enchanting_system.cpp:326`, `app/src/main/cpp/game/spell_manager.cpp:143` 他1件 |
| `effectType` | `012a5bb4` | `app/src/main/cpp/engine/memory_pool.h:212`, `app/src/main/cpp/engine/memory_pool.h:218`, `app/src/main/cpp/game/alchemy_system.cpp:88` 他1件 |
| `effectCodes` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:316`, `app/src/main/cpp/game/enchanting_system.cpp:317`, `app/src/main/cpp/game/enchanting_system.cpp:335` |
| `effectActorValues` | `e6723d84` | `app/src/main/cpp/game/enchanting_system.cpp:330`, `app/src/main/cpp/game/enchanting_system.cpp:331` |
| `school` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:737`, `app/src/main/cpp/engine/renderer.cpp:739`, `app/src/main/cpp/engine/renderer.cpp:1702` 他5件 |
| `actorValue` | `012a5bb4` | `app/src/main/cpp/game/alchemy_system.cpp:89`, `app/src/main/cpp/game/enchanting_system.cpp:329`, `app/src/main/cpp/game/enchanting_system.cpp:331` 他5件 |

### EnchantmentData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `enchantType` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:272`, `app/src/main/cpp/game/enchanting_system.cpp:311`, `app/src/main/cpp/game/enchanting_system.cpp:346` |
| `chargeAmount` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:312`, `app/src/main/cpp/game/enchanting_system.cpp:346` |
| `enchantCost` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:313`, `app/src/main/cpp/game/enchanting_system.cpp:346`, `app/src/main/cpp/game/enchanting_system.h:179` |
| `flags` | `7057c23c` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `effectFormIDs` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:72`, `app/src/main/cpp/game/alchemy_system.cpp:73`, `app/src/main/cpp/game/alchemy_system.cpp:75` 他5件 |
| `effectMagnitudes` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:81`, `app/src/main/cpp/game/alchemy_system.cpp:82`, `app/src/main/cpp/game/alchemy_system.cpp:227` 他5件 |
| `effectAreas` | `7ba33dd8` | `app/src/main/cpp/game/spell_manager.cpp:142` |
| `effectDurations` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:325`, `app/src/main/cpp/game/enchanting_system.cpp:326`, `app/src/main/cpp/game/spell_manager.cpp:143` 他1件 |
| `effectCodes` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:316`, `app/src/main/cpp/game/enchanting_system.cpp:317`, `app/src/main/cpp/game/enchanting_system.cpp:335` |
| `effectActorValues` | `e6723d84` | `app/src/main/cpp/game/enchanting_system.cpp:330`, `app/src/main/cpp/game/enchanting_system.cpp:331` |
| `hasScriptEffect` | `7057c23c` | なし（テスト pin のみ） |
| `scriptEffectFormID` | `7057c23c` | なし（テスト pin のみ） |
| `scriptEffectSchool` | `7057c23c` | なし（テスト pin のみ） |
| `scriptEffectCode` | `7057c23c` | なし（テスト pin のみ） |
| `scriptEffectHostile` | `7057c23c` | なし（テスト pin のみ） |

### MagicEffectData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `7ba33dd8` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `school` | `7ba33dd8` | `app/src/main/cpp/engine/renderer.cpp:737`, `app/src/main/cpp/engine/renderer.cpp:739`, `app/src/main/cpp/engine/renderer.cpp:1702` 他5件 |
| `baseCost` | `012a5bb4` | なし（テスト pin のみ） |
| `flags` | `7ba33dd8` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `resistValue` | `918ccc00` | なし（テスト pin のみ） |
| `counterEffectCount` | `918ccc00` | なし（テスト pin のみ） |
| `counterEffects` | `918ccc00` | なし（テスト pin のみ） |
| `lightFormID` | `918ccc00` | なし（テスト pin のみ） |
| `projectileSpeed` | `918ccc00` | なし（テスト pin のみ） |
| `effectShaderFormID` | `918ccc00` | なし（テスト pin のみ） |
| `enchantEffectFormID` | `918ccc00` | なし（テスト pin のみ） |
| `castingSoundFormID` | `918ccc00` | なし（テスト pin のみ） |
| `boltSoundFormID` | `918ccc00` | なし（テスト pin のみ） |
| `hitSoundFormID` | `918ccc00` | なし |
| `areaSoundFormID` | `918ccc00` | なし（テスト pin のみ） |
| `ceEnchantFactor` | `918ccc00` | なし（テスト pin のみ） |
| `ceBarterFactor` | `918ccc00` | なし（テスト pin のみ） |
| `baseMagnitude` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:561`, `app/src/main/cpp/game/enchanting_system.cpp:578`, `app/src/main/cpp/game/enchanting_system.cpp:600` 他3件 |
| `baseDuration` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:624`, `app/src/main/cpp/game/enchanting_system.cpp:635`, `app/src/main/cpp/game/enchanting_system.cpp:642` 他2件 |
| `range` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.h:123`, `app/src/main/cpp/animation/skeleton.cpp:194`, `app/src/main/cpp/animation/skeleton.cpp:203` 他5件 |
| `effectType` | `7ba33dd8` | `app/src/main/cpp/engine/memory_pool.h:212`, `app/src/main/cpp/engine/memory_pool.h:218`, `app/src/main/cpp/game/alchemy_system.cpp:88` 他1件 |
| `actorValue` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:89`, `app/src/main/cpp/game/enchanting_system.cpp:329`, `app/src/main/cpp/game/enchanting_system.cpp:331` 他5件 |
| `linkedFormID` | `012a5bb4` | `app/src/main/cpp/game/spell_manager.cpp:62` |

### SkillData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `7ba33dd8` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `iconPath` | `fbe7aaf3` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `skillID` | `fbe7aaf3` | `app/src/main/cpp/game/book_reader.cpp:102` |
| `specialization` | `7ba33dd8` | `app/src/main/cpp/game/gmst_defaults.h:206`, `app/src/main/cpp/third_party/JoltPhysics/Jolt/Core/Array.h:32`, `app/src/main/cpp/third_party/JoltPhysics/Jolt/Math/Matrix.h:231` |
| `useMult` | `fbe7aaf3` | なし（テスト pin のみ） |
| `offsetMult` | `fbe7aaf3` | なし（テスト pin のみ） |
| `improveMult` | `fbe7aaf3` | なし |
| `governingAttribute` | `fbe7aaf3` | なし（テスト pin のみ） |
| `apprenticeText` | `fbe7aaf3` | なし（テスト pin のみ） |
| `journeymanText` | `fbe7aaf3` | なし |
| `expertText` | `fbe7aaf3` | なし |
| `masterText` | `fbe7aaf3` | なし（テスト pin のみ） |

### BirthsignData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `7ba33dd8` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `texturePath` | `7ba33dd8` | `app/src/main/cpp/game/npc.h:154`, `app/src/main/cpp/game/npc_manager.cpp:576`, `app/src/main/cpp/ui/ui_quick_keys_menu.cpp:130` 他2件 |
| `spellFormIDs` | `7ba33dd8` | `app/src/main/cpp/game/npc_manager.cpp:438` |

### ContainerData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `weight` | `0a587452` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `flags` | `0a587452` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `openSoundID` | `0a587452` | なし（テスト pin のみ） |
| `closeSoundID` | `0a587452` | なし（テスト pin のみ） |
| `scriptFormID` | `0a587452` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `itemFormID` | `7ba33dd8` | `app/src/main/cpp/game/barter.cpp:136`, `app/src/main/cpp/game/barter.cpp:139`, `app/src/main/cpp/game/barter.cpp:144` 他5件 |
| `count` | `7ba33dd8` | `app/src/main/cpp/jni_bridge.cpp:207`, `app/src/main/cpp/jni_bridge.cpp:208`, `app/src/main/cpp/jni_bridge.cpp:212` 他5件 |
| `items` | `7ba33dd8` | `app/src/main/cpp/assets/asset_manager.cpp:1007`, `app/src/main/cpp/assets/asset_manager.cpp:1016`, `app/src/main/cpp/engine/renderer.cpp:1212` 他5件 |

### LightData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `7ba33dd8` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `duration` | `ced2471e` | `app/src/main/cpp/jni_bridge.cpp:247`, `app/src/main/cpp/native_activity.cpp:210`, `app/src/main/cpp/animation/animation_player.cpp:83` 他5件 |
| `radius` | `ced2471e` | `app/src/main/cpp/assets/mesh_loader.cpp:121`, `app/src/main/cpp/assets/mesh_loader.h:137`, `app/src/main/cpp/assets/nif_parser.cpp:100` 他5件 |
| `color` | `ced2471e` | `app/src/main/cpp/assets/mesh_builder.cpp:77`, `app/src/main/cpp/assets/mesh_builder.cpp:78`, `app/src/main/cpp/assets/mesh_builder.cpp:79` 他5件 |
| `flags` | `7ba33dd8` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `falloff` | `7ba33dd8` | `app/src/main/cpp/ui/title_screen.cpp:754`, `app/src/main/cpp/ui/ui_draw_helper.cpp:221`, `app/src/main/cpp/ui/ui_draw_helper.cpp:235` 他3件 |
| `fov` | `7ba33dd8` | `app/src/main/cpp/engine/camera.cpp:16`, `app/src/main/cpp/engine/camera.cpp:25`, `app/src/main/cpp/engine/camera.cpp:26` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `value` | `ced2471e` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `fadeValue` | `ced2471e` | なし（テスト pin のみ） |
| `soundFormID` | `ced2471e` | `app/src/main/cpp/script/script_functions.cpp:2039`, `app/src/main/cpp/script/script_functions.cpp:2044`, `app/src/main/cpp/script/script_functions.cpp:2058` 他3件 |
| `scriptFormID` | `ced2471e` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |

### SoundData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `soundPath` | `7ba33dd8` | `app/src/main/cpp/script/script_functions.cpp:2059`, `app/src/main/cpp/script/script_functions.cpp:2070`, `app/src/main/cpp/script/script_functions.cpp:2072` |
| `minAttenuation` | `df2b9272` | なし（テスト pin のみ） |
| `maxAttenuation` | `df2b9272` | なし（テスト pin のみ） |
| `frequencyAdjust` | `df2b9272` | なし |
| `flags` | `df2b9272` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `staticAttenuation` | `df2b9272` | なし（テスト pin のみ） |
| `stopTime` | `df2b9272` | `app/src/main/cpp/animation/animation_player.cpp:220`, `app/src/main/cpp/animation/animation_player.cpp:310`, `app/src/main/cpp/animation/animation_player.cpp:314` 他4件 |
| `startTime` | `df2b9272` | `app/src/main/cpp/animation/animation_player.cpp:220`, `app/src/main/cpp/animation/animation_player.cpp:310`, `app/src/main/cpp/animation/animation_player.cpp:318` 他5件 |
| `hasSoundData` | `df2b9272` | なし（テスト pin のみ） |

### TreeData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `7ba33dd8` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `seeds` | `df2b9272` | `app/src/main/cpp/ui/menu_xml_interpreter.h:13`, `app/src/main/cpp/ui/race_sex_panel.h:234`, `app/src/main/cpp/ui/video_display_ui.h:29` |
| `leafCurvature` | `df2b9272` | なし（テスト pin のみ） |
| `minLeafAngle` | `df2b9272` | なし（テスト pin のみ） |
| `maxLeafAngle` | `df2b9272` | なし（テスト pin のみ） |
| `branchDimming` | `df2b9272` | なし |
| `leafDimming` | `df2b9272` | なし |
| `shadowRadius` | `df2b9272` | なし（テスト pin のみ） |
| `rockSpeed` | `df2b9272` | なし |
| `rustleSpeed` | `df2b9272` | なし |
| `billboardWidth` | `df2b9272` | なし（テスト pin のみ） |
| `billboardHeight` | `df2b9272` | なし（テスト pin のみ） |

### FloraData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `ingredientFormID` | `63a420a4` | なし（テスト pin のみ） |
| `seasonProduction` | `63a420a4` | なし（テスト pin のみ） |
| `scriptFormID` | `63a420a4` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |

### ActivatorData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `scriptFormID` | `7ba33dd8` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `soundFormID` | `fcdaea32` | `app/src/main/cpp/script/script_functions.cpp:2039`, `app/src/main/cpp/script/script_functions.cpp:2044`, `app/src/main/cpp/script/script_functions.cpp:2058` 他3件 |

### ApparatusData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `7ba33dd8` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `type` | `0da0d013` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |
| `value` | `0da0d013` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `quality` | `0da0d013` | `app/src/main/cpp/engine/frame_budget_manager.h:22`, `app/src/main/cpp/engine/frame_budget_manager.h:88`, `app/src/main/cpp/engine/frame_budget_manager.h:181` 他5件 |
| `scriptFormID` | `0da0d013` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |

### EyesData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `iconPath` | `7ba33dd8` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `flags` | `7ba33dd8` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |

### HairData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `7ba33dd8` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `flags` | `f86d3f5f` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |

### ClimateData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `weatherFormID` | `e04ab43d` | なし（テスト pin のみ） |
| `chance` | `e04ab43d` | `app/src/main/cpp/game/ai_scheduler.cpp:576`, `app/src/main/cpp/game/barter.cpp:64`, `app/src/main/cpp/game/barter.cpp:68` 他5件 |
| `weathers` | `e04ab43d` | `app/src/main/cpp/engine/sky_weather_system.h:335`, `app/src/main/cpp/engine/sky_weather_system.h:339`, `app/src/main/cpp/engine/sky_weather_system.h:624` |
| `sunriseBegin` | `e04ab43d` | なし（テスト pin のみ） |
| `sunriseEnd` | `7ba33dd8` | なし（テスト pin のみ） |
| `sunsetBegin` | `7ba33dd8` | なし（テスト pin のみ） |
| `sunsetEnd` | `7ba33dd8` | なし（テスト pin のみ） |
| `volatility` | `7ba33dd8` | なし（テスト pin のみ） |
| `moons` | `7ba33dd8` | なし（テスト pin のみ） |

### RegionData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `mapColor` | `7ba33dd8` | なし（テスト pin のみ） |
| `worldSpaceFormID` | `7ba33dd8` | なし（テスト pin のみ） |
| `iconPath` | `164f7002` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `weatherFormID` | `7ba33dd8` | なし（テスト pin のみ） |
| `chance` | `7ba33dd8` | `app/src/main/cpp/game/ai_scheduler.cpp:576`, `app/src/main/cpp/game/barter.cpp:64`, `app/src/main/cpp/game/barter.cpp:68` 他5件 |
| `weathers` | `7ba33dd8` | `app/src/main/cpp/engine/sky_weather_system.h:335`, `app/src/main/cpp/engine/sky_weather_system.h:339`, `app/src/main/cpp/engine/sky_weather_system.h:624` |
| `type` | `164f7002` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |
| `overrideFlag` | `164f7002` | なし（テスト pin のみ） |
| `priority` | `164f7002` | `app/src/main/cpp/assets/archive_list.h:89`, `app/src/main/cpp/assets/archive_list.h:92`, `app/src/main/cpp/assets/asset_manager.cpp:478` 他5件 |
| `musicType` | `164f7002` | なし |
| `mapName` | `164f7002` | なし |
| `objectFormIDs` | `164f7002` | なし（テスト pin のみ） |
| `grassFormIDs` | `164f7002` | なし（テスト pin のみ） |
| `entries` | `164f7002` | `app/src/main/cpp/assets/archive_list.h:17`, `app/src/main/cpp/assets/archive_list.h:61`, `app/src/main/cpp/assets/asset_manager.cpp:100` 他5件 |

### StaticData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |

### LeveledListEntry（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `referencedFormID` | `7ba33dd8` | `app/src/main/cpp/game/npc_manager.cpp:407`, `app/src/main/cpp/game/npc_manager.cpp:409`, `app/src/main/cpp/game/npc_manager.cpp:414` |
| `level` | `7ba33dd8` | `app/src/main/cpp/assets/dds_loader.cpp:101`, `app/src/main/cpp/assets/dds_loader.cpp:285`, `app/src/main/cpp/assets/dds_loader.cpp:286` 他5件 |
| `count` | `7ba33dd8` | `app/src/main/cpp/jni_bridge.cpp:207`, `app/src/main/cpp/jni_bridge.cpp:208`, `app/src/main/cpp/jni_bridge.cpp:212` 他5件 |

### LeveledListData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `chanceNone` | `df2b9272` | `app/src/main/cpp/game/npc_manager.cpp:381`, `app/src/main/cpp/game/npc_manager.cpp:383`, `app/src/main/cpp/game/npc_manager.cpp:384` |
| `flags` | `df2b9272` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `entries` | `7ba33dd8` | `app/src/main/cpp/assets/archive_list.h:17`, `app/src/main/cpp/assets/archive_list.h:61`, `app/src/main/cpp/assets/asset_manager.cpp:100` 他5件 |
| `templateFormID` | `df2b9272` | なし（テスト pin のみ） |
| `scriptFormID` | `df2b9272` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |

### NavMeshTriangle（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `vertex` | `7ba33dd8` | `app/src/main/cpp/assets/mesh_builder.cpp:28`, `app/src/main/cpp/assets/mesh_builder.cpp:34`, `app/src/main/cpp/assets/mesh_builder.cpp:54` 他5件 |
| `adjacentEdge` | `7ba33dd8` | `app/src/main/cpp/game/navmesh_manager.cpp:183` |

### NavMeshData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `cellFormID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:105`, `app/src/main/cpp/assets/world_data_loader.cpp:108`, `app/src/main/cpp/assets/world_data_loader.cpp:110` 他5件 |
| `numVertices` | `7ba33dd8` | `app/src/main/cpp/assets/nif_parser.cpp:552`, `app/src/main/cpp/assets/nif_types.h:342`, `app/src/main/cpp/geometry/skin_partition_packer.cpp:154` 他5件 |
| `numTriangles` | `7ba33dd8` | `app/src/main/cpp/assets/nif_parser.cpp:553`, `app/src/main/cpp/assets/nif_types.h:343`, `app/src/main/cpp/geometry/mesh.cpp:151` 他1件 |
| `vertices` | `7ba33dd8` | `app/src/main/cpp/jni_bridge.cpp:711`, `app/src/main/cpp/assets/asset_manager.cpp:778`, `app/src/main/cpp/assets/asset_manager.cpp:779` 他5件 |
| `triangles` | `7ba33dd8` | `app/src/main/cpp/assets/mesh_builder.cpp:41`, `app/src/main/cpp/assets/mesh_builder.cpp:83`, `app/src/main/cpp/assets/mesh_builder.cpp:84` 他5件 |

### ArmorData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `value` | `e2c24a5c` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `e2c24a5c` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `armorRating` | `e2c24a5c` | `app/src/main/cpp/engine/renderer.cpp:9182`, `app/src/main/cpp/game/combat_formulas.h:141`, `app/src/main/cpp/game/combat_formulas.h:142` 他5件 |
| `health` | `e2c24a5c` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:117`, `app/src/main/cpp/engine/memory_pool.h:195`, `app/src/main/cpp/engine/memory_pool.h:201` 他5件 |
| `enchantmentID` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:394`, `app/src/main/cpp/game/enchanting_system.cpp:438`, `app/src/main/cpp/game/enchanting_system.cpp:462` 他1件 |
| `bipedModelID` | `2df42175` | `app/src/main/cpp/inventory/armor_biped.h:14`, `app/src/main/cpp/inventory/armor_biped.h:15`, `app/src/main/cpp/inventory/item_factory.cpp:30` |
| `bmdtFlags` | `e2c24a5c` | なし（テスト pin のみ） |
| `flags` | `7ba33dd8` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `armorType` | `e2c24a5c` | `app/src/main/cpp/inventory/item_factory.cpp:29`, `app/src/main/cpp/inventory/item_factory.cpp:45` |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `scriptID` | `83359cd1` | なし（テスト pin のみ） |
| `enchantmentPoints` | `83359cd1` | なし（テスト pin のみ） |
| `questItem` | `83359cd1` | `app/src/main/cpp/engine/renderer.cpp:2857`, `app/src/main/cpp/engine/renderer.cpp:2858`, `app/src/main/cpp/engine/renderer.cpp:2859` 他5件 |
| `iconPath` | `83359cd1` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `iconPath2` | `83359cd1` | なし（テスト pin のみ） |
| `worldModelPath` | `83359cd1` | なし（テスト pin のみ） |
| `femaleModelPath` | `83359cd1` | なし（テスト pin のみ） |
| `femaleWorldModelPath` | `83359cd1` | なし |
| `boundRadius` | `83359cd1` | なし（テスト pin のみ） |
| `worldBoundRadius` | `83359cd1` | なし（テスト pin のみ） |
| `femaleBoundRadius` | `83359cd1` | なし |
| `femaleWorldBoundRadius` | `83359cd1` | なし |
| `hasBoundRadius` | `83359cd1` | なし（テスト pin のみ） |
| `hasWorldBoundRadius` | `83359cd1` | なし（テスト pin のみ） |
| `hasFemaleBoundRadius` | `83359cd1` | なし |
| `hasFemaleWorldBoundRadius` | `83359cd1` | なし |
| `modelTextures` | `83359cd1` | なし（テスト pin のみ） |
| `worldModelTextures` | `83359cd1` | なし |
| `femaleModelTextures` | `83359cd1` | なし |
| `femaleWorldModelTextures` | `83359cd1` | なし |

### BookData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `7ba33dd8` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `flags` | `8b277722` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `teaches` | `8b277722` | `app/src/main/cpp/engine/renderer.cpp:4285`, `app/src/main/cpp/game/book_reader.cpp:44`, `app/src/main/cpp/game/book_reader.cpp:45` 他4件 |
| `value` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `fcdaea32` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `scriptFormID` | `fcdaea32` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `enchantmentFormID` | `fcdaea32` | なし（テスト pin のみ） |
| `enchantmentPoints` | `a7950fbe` | なし（テスト pin のみ） |

### FactionData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `flags` | `fbe7aaf3` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `crimeGoldMultiplier` | `fbe7aaf3` | なし（テスト pin のみ） |
| `ranks` | `fbe7aaf3` | `app/src/main/cpp/game/dialogue.h:77`, `app/src/main/cpp/game/faction_manager.cpp:112`, `app/src/main/cpp/game/faction_manager.cpp:113` |
| `relations` | `fbe7aaf3` | `app/src/main/cpp/game/faction_manager.cpp:137` |

### RaceData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `7ba33dd8` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `skillBonuses` | `71551088` | `app/src/main/cpp/game/npc_manager.cpp:437`, `app/src/main/cpp/game/npc_manager.cpp:447`, `app/src/main/cpp/game/npc_manager.cpp:448` 他3件 |
| `hasAttr` | `f049ceee` | `app/src/main/cpp/game/npc_manager.cpp:439`, `app/src/main/cpp/game/npc_manager.cpp:440`, `app/src/main/cpp/game/npc_manager.cpp:449` 他3件 |
| `maleVoiceFormID` | `7bceac77` | なし（テスト pin のみ） |
| `femaleVoiceFormID` | `7ba33dd8` | なし（テスト pin のみ） |
| `defaultHairMaleFormID` | `7bceac77` | なし（テスト pin のみ） |
| `defaultHairFemaleFormID` | `7bceac77` | なし（テスト pin のみ） |
| `defaultHairColor` | `6b6e1b12` | なし（テスト pin のみ） |
| `facegenMainClamp` | `90a7e383` | なし（テスト pin のみ） |
| `facegenFaceClamp` | `b686913d` | なし（テスト pin のみ） |
| `maleHeight` | `4806e9d3` | なし（テスト pin のみ） |
| `femaleHeight` | `457baadf` | なし（テスト pin のみ） |
| `maleWeight` | `877e2244` | なし（テスト pin のみ） |
| `femaleWeight` | `ec323cc3` | なし（テスト pin のみ） |
| `indx` | `44484307` | なし（テスト pin のみ） |
| `present` | `44484307` | `app/src/main/cpp/assets/asset_manager.cpp:40`, `app/src/main/cpp/assets/asset_manager.h:32`, `app/src/main/cpp/assets/formid_index.h:32` 他5件 |
| `boundRadius` | `44484307` | なし（テスト pin のみ） |
| `modelPath` | `44484307` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `44484307` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `kBodyGlobalBipedSlot` | `44484307` | なし |
| `maleModelPath` | `7ba33dd8` | なし（テスト pin のみ） |
| `femaleModelPath` | `7ba33dd8` | なし（テスト pin のみ） |
| `spellFormIDs` | `7ba33dd8` | `app/src/main/cpp/game/npc_manager.cpp:438` |
| `relations` | `aff85726` | `app/src/main/cpp/game/faction_manager.cpp:137` |
| `snam` | `aff85726` | なし（テスト pin のみ） |
| `faceGenGeometrySymmetric` | `aff85726` | なし（テスト pin のみ） |
| `faceGenGeometryAsymmetric` | `aff85726` | なし（テスト pin のみ） |
| `faceGenTextureSymmetric` | `aff85726` | なし（テスト pin のみ） |
| `startingHealth` | `7ba33dd8` | `app/src/main/cpp/ui/ui_character_creation.cpp:484`, `app/src/main/cpp/ui/ui_character_creation.cpp:485` |
| `hairFormIDs` | `8bf6cf4f` | なし（テスト pin のみ） |
| `eyeFormIDs` | `8bf6cf4f` | なし（テスト pin のみ） |
| `maleHairCount` | `8bf6cf4f` | `app/src/main/cpp/engine/renderer.cpp:3522`, `app/src/main/cpp/ui/race_sex_panel.cpp:888`, `app/src/main/cpp/ui/race_sex_panel.h:261` 他1件 |
| `femaleHairCount` | `8bf6cf4f` | `app/src/main/cpp/engine/renderer.cpp:3523`, `app/src/main/cpp/ui/race_sex_panel.cpp:889`, `app/src/main/cpp/ui/race_sex_panel.h:265` |
| `eyeCount` | `8bf6cf4f` | `app/src/main/cpp/engine/renderer.cpp:3524`, `app/src/main/cpp/ui/race_sex_panel.cpp:890`, `app/src/main/cpp/ui/race_sex_panel.h:263` 他1件 |
| `flags` | `1e203e1b` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |

### ClassData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `7ba33dd8` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `primaryAttribute1` | `584bd28e` | なし（テスト pin のみ） |
| `primaryAttribute2` | `584bd28e` | なし（テスト pin のみ） |
| `majorSkills` | `584bd28e` | なし（テスト pin のみ） |
| `flags` | `584bd28e` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `services` | `fcdaea32` | `app/src/main/cpp/engine/imperial_weave.cpp:113` |
| `teaches` | `fcdaea32` | `app/src/main/cpp/engine/renderer.cpp:4285`, `app/src/main/cpp/game/book_reader.cpp:44`, `app/src/main/cpp/game/book_reader.cpp:45` 他4件 |
| `maxTrainingLevel` | `fcdaea32` | なし（テスト pin のみ） |

### ReferenceData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `38254575` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `baseFormID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:208`, `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:220` 他5件 |
| `cellFormID` | `38254575` | `app/src/main/cpp/assets/world_data_loader.cpp:105`, `app/src/main/cpp/assets/world_data_loader.cpp:108`, `app/src/main/cpp/assets/world_data_loader.cpp:110` 他5件 |
| `scale` | `38254575` | `app/src/main/cpp/jni_bridge.cpp:254`, `app/src/main/cpp/animation/animation_player.cpp:170`, `app/src/main/cpp/animation/animation_player.cpp:182` 他5件 |
| `flags` | `38254575` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `refType` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:4019`, `app/src/main/cpp/engine/renderer.cpp:4038`, `app/src/main/cpp/engine/renderer.cpp:6986` 他2件 |
| `hasXtel` | `ad9dfa28` | `app/src/main/cpp/engine/renderer.cpp:6990` |
| `doorTargetFormID` | `ad9dfa28` | `app/src/main/cpp/engine/renderer.cpp:6990`, `app/src/main/cpp/engine/renderer.cpp:6995` |
| `hasEnableParent` | `2df42175` | なし（テスト pin のみ） |
| `enableParentFormID` | `2df42175` | なし（テスト pin のみ） |
| `enableParentFlags` | `2df42175` | なし（テスト pin のみ） |
| `hasLock` | `2df42175` | なし（テスト pin のみ） |
| `lockLevel` | `2df42175` | なし（テスト pin のみ） |
| `lockKeyFormID` | `2df42175` | なし（テスト pin のみ） |
| `lockFlags` | `2df42175` | なし（テスト pin のみ） |
| `ownerFormID` | `2df42175` | なし（テスト pin のみ） |
| `ownerRank` | `2df42175` | なし |
| `ownerGlobalFormID` | `2df42175` | なし |
| `isMapMarker` | `2df42175` | なし（テスト pin のみ） |
| `mapFlags` | `2df42175` | なし（テスト pin のみ） |
| `mapMarkerType` | `2df42175` | なし（テスト pin のみ） |
| `fullName` | `2df42175` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `targetFormID` | `2df42175` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:306`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:308`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:310` 他5件 |
| `teleportMarkerFormID` | `2df42175` | なし |
| `levelModifier` | `2df42175` | なし |
| `itemCount` | `2df42175` | `app/src/main/cpp/save_system/save_manager.cpp:792`, `app/src/main/cpp/save_system/save_manager.cpp:800`, `app/src/main/cpp/save_system/save_manager.cpp:802` 他5件 |
| `openByDefault` | `2df42175` | なし |
| `hasSpeedTreeSeed` | `2df42175` | なし |
| `speedTreeSeed` | `2df42175` | なし |
| `hasRagdoll` | `2df42175` | なし（テスト pin のみ） |
| `ragdollData` | `2df42175` | なし（テスト pin のみ） |
| `hasLod` | `aff85726` | なし（テスト pin のみ） |
| `hasXact` | `aff85726` | なし（テスト pin のみ） |
| `xactValue` | `aff85726` | なし（テスト pin のみ） |
| `hasXpci` | `aff85726` | なし（テスト pin のみ） |
| `xpciFormID` | `aff85726` | なし（テスト pin のみ） |
| `hasXmrc` | `aff85726` | なし（テスト pin のみ） |
| `xmrcValue` | `aff85726` | なし（テスト pin のみ） |
| `hasXhrs` | `aff85726` | なし（テスト pin のみ） |
| `xhrsValue` | `aff85726` | なし（テスト pin のみ） |
| `extra` | `2df42175` | `app/src/main/cpp/assets/asset_extensions.h:28`, `app/src/main/cpp/dialogue/topic_resolver.cpp:23`, `app/src/main/cpp/engine/frame_budget_manager.h:187` 他5件 |

### TerrainData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `dataFlags` | `164f7002` | なし（テスト pin のみ） |
| `heightDeltas` | `012a5bb4` | なし（テスト pin のみ） |
| `heightOffset` | `012a5bb4` | なし（テスト pin のみ） |
| `baseTextures` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:4153` |
| `textureFormIDs` | `012a5bb4` | なし |
| `textureFormID` | `660985dd` | `app/src/main/cpp/engine/renderer.cpp:3194`, `app/src/main/cpp/engine/renderer.cpp:8139`, `app/src/main/cpp/world/world_data.h:62` |
| `quadrant` | `660985dd` | `app/src/main/cpp/engine/renderer.cpp:3139`, `app/src/main/cpp/engine/renderer.cpp:3146`, `app/src/main/cpp/engine/renderer.cpp:3148` 他5件 |
| `layer` | `660985dd` | `app/src/main/cpp/audio/audio_decoder.cpp:369`, `app/src/main/cpp/character/face_expression_system.h:336`, `app/src/main/cpp/character/face_expression_system.h:345` 他5件 |
| `positions` | `660985dd` | `app/src/main/cpp/assets/mesh_builder.cpp:37`, `app/src/main/cpp/assets/mesh_builder.cpp:53`, `app/src/main/cpp/assets/mesh_builder.cpp:55` 他5件 |
| `opacities` | `660985dd` | `app/src/main/cpp/engine/renderer.cpp:3199`, `app/src/main/cpp/engine/renderer.cpp:3202`, `app/src/main/cpp/world/world_data.h:57` |
| `addedLayers` | `660985dd` | `app/src/main/cpp/engine/renderer.cpp:3191`, `app/src/main/cpp/engine/renderer.cpp:3192`, `app/src/main/cpp/engine/renderer.cpp:4160` |

### ClothingData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `value` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `enchantmentID` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:394`, `app/src/main/cpp/game/enchanting_system.cpp:438`, `app/src/main/cpp/game/enchanting_system.cpp:462` 他1件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `bmdtFlags` | `3cc21706` | なし（テスト pin のみ） |
| `scriptID` | `3cc21706` | なし（テスト pin のみ） |
| `enchantmentPoints` | `3cc21706` | なし（テスト pin のみ） |
| `iconPath` | `3cc21706` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `iconPath2` | `3cc21706` | なし（テスト pin のみ） |
| `worldModelPath` | `3cc21706` | なし（テスト pin のみ） |
| `femaleModelPath` | `3cc21706` | なし（テスト pin のみ） |
| `femaleWorldModelPath` | `3cc21706` | なし |
| `boundRadius` | `3cc21706` | なし（テスト pin のみ） |
| `worldBoundRadius` | `3cc21706` | なし（テスト pin のみ） |
| `femaleBoundRadius` | `3cc21706` | なし |
| `femaleWorldBoundRadius` | `3cc21706` | なし |
| `hasBoundRadius` | `3cc21706` | なし（テスト pin のみ） |
| `hasWorldBoundRadius` | `3cc21706` | なし（テスト pin のみ） |
| `hasFemaleBoundRadius` | `3cc21706` | なし |
| `hasFemaleWorldBoundRadius` | `3cc21706` | なし |
| `modelTextures` | `3cc21706` | なし（テスト pin のみ） |
| `worldModelTextures` | `3cc21706` | なし |
| `femaleModelTextures` | `3cc21706` | なし |
| `femaleWorldModelTextures` | `3cc21706` | なし |

### IngredientData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `value` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `6cddac12` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `scriptFormID` | `6cddac12` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `enitFlags` | `6cddac12` | なし（テスト pin のみ） |
| `effectFormIDs` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:72`, `app/src/main/cpp/game/alchemy_system.cpp:73`, `app/src/main/cpp/game/alchemy_system.cpp:75` 他5件 |
| `effectMagnitudes` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:81`, `app/src/main/cpp/game/alchemy_system.cpp:82`, `app/src/main/cpp/game/alchemy_system.cpp:227` 他5件 |
| `effectAreas` | `7ba33dd8` | `app/src/main/cpp/game/spell_manager.cpp:142` |
| `effectDurations` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:325`, `app/src/main/cpp/game/enchanting_system.cpp:326`, `app/src/main/cpp/game/spell_manager.cpp:143` 他1件 |
| `effectActorValues` | `6cddac12` | `app/src/main/cpp/game/enchanting_system.cpp:330`, `app/src/main/cpp/game/enchanting_system.cpp:331` |
| `effectCodes` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:316`, `app/src/main/cpp/game/enchanting_system.cpp:317`, `app/src/main/cpp/game/enchanting_system.cpp:335` |
| `hasScriptEffect` | `6cddac12` | なし（テスト pin のみ） |
| `scriptEffectFormID` | `6cddac12` | なし（テスト pin のみ） |
| `scriptEffectSchool` | `6cddac12` | なし（テスト pin のみ） |
| `scriptEffectCode` | `6cddac12` | なし（テスト pin のみ） |
| `scriptEffectHostile` | `6cddac12` | なし（テスト pin のみ） |

### AlchemyData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `value` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `e7a5d717` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `scriptFormID` | `e7a5d717` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `enitFlags` | `e7a5d717` | なし（テスト pin のみ） |
| `effectFormIDs` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:72`, `app/src/main/cpp/game/alchemy_system.cpp:73`, `app/src/main/cpp/game/alchemy_system.cpp:75` 他5件 |
| `effectMagnitudes` | `7ba33dd8` | `app/src/main/cpp/game/alchemy_system.cpp:81`, `app/src/main/cpp/game/alchemy_system.cpp:82`, `app/src/main/cpp/game/alchemy_system.cpp:227` 他5件 |
| `effectAreas` | `7ba33dd8` | `app/src/main/cpp/game/spell_manager.cpp:142` |
| `effectDurations` | `7ba33dd8` | `app/src/main/cpp/game/enchanting_system.cpp:325`, `app/src/main/cpp/game/enchanting_system.cpp:326`, `app/src/main/cpp/game/spell_manager.cpp:143` 他1件 |
| `effectActorValues` | `e7a5d717` | `app/src/main/cpp/game/enchanting_system.cpp:330`, `app/src/main/cpp/game/enchanting_system.cpp:331` |
| `effectCodes` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:316`, `app/src/main/cpp/game/enchanting_system.cpp:317`, `app/src/main/cpp/game/enchanting_system.cpp:335` |
| `hasScriptEffect` | `e7a5d717` | なし（テスト pin のみ） |
| `scriptEffectFormID` | `e7a5d717` | なし（テスト pin のみ） |
| `scriptEffectSchool` | `e7a5d717` | なし（テスト pin のみ） |
| `scriptEffectCode` | `e7a5d717` | なし（テスト pin のみ） |
| `scriptEffectHostile` | `e7a5d717` | なし（テスト pin のみ） |

### MiscItemData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `value` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `7ba33dd8` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `modelPath` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `eef3d9d2` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `scriptFormID` | `eef3d9d2` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |

### RoadData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7ba33dd8` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `cellFormID` | `7ba33dd8` | `app/src/main/cpp/assets/world_data_loader.cpp:105`, `app/src/main/cpp/assets/world_data_loader.cpp:108`, `app/src/main/cpp/assets/world_data_loader.cpp:110` 他5件 |
| `nodes` | `df2b9272` | `app/src/main/cpp/animation/skeleton.cpp:31`, `app/src/main/cpp/animation/skeleton.cpp:57`, `app/src/main/cpp/animation/skeleton.cpp:58` 他5件 |
| `connectionPoints` | `df2b9272` | なし（テスト pin のみ） |

### GameSettingData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `valueType` | `012a5bb4` | `app/src/main/cpp/assets/asset_manager.cpp:207`, `app/src/main/cpp/assets/asset_manager.cpp:217` |
| `stringValue` | `012a5bb4` | `app/src/main/cpp/assets/asset_manager.cpp:218` |
| `numericValue` | `012a5bb4` | `app/src/main/cpp/assets/asset_manager.cpp:208` |

### GlobalVariableData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `valueType` | `012a5bb4` | `app/src/main/cpp/assets/asset_manager.cpp:207`, `app/src/main/cpp/assets/asset_manager.cpp:217` |
| `value` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |

### DoorData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `scriptFormID` | `012a5bb4` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `openSoundFormID` | `012a5bb4` | なし（テスト pin のみ） |
| `closeSoundFormID` | `012a5bb4` | なし（テスト pin のみ） |
| `loopSoundFormID` | `d1fa9f12` | なし（テスト pin のみ） |
| `teleportDestinations` | `d1fa9f12` | なし（テスト pin のみ） |
| `flags` | `012a5bb4` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |

### PathGridData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `cellFormID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:105`, `app/src/main/cpp/assets/world_data_loader.cpp:108`, `app/src/main/cpp/assets/world_data_loader.cpp:110` 他5件 |
| `gridX` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:129`, `app/src/main/cpp/assets/world_data_loader.cpp:141`, `app/src/main/cpp/assets/world_data_loader.cpp:155` 他5件 |
| `gridY` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:129`, `app/src/main/cpp/assets/world_data_loader.cpp:142`, `app/src/main/cpp/assets/world_data_loader.cpp:155` 他5件 |
| `points` | `012a5bb4` | `app/src/main/cpp/assets/dds_decode.h:75`, `app/src/main/cpp/assets/formid_index.h:56`, `app/src/main/cpp/assets/nif_parser.cpp:689` 他5件 |
| `pointFlags` | `012a5bb4` | なし |
| `edges` | `012a5bb4` | `app/src/main/cpp/engine/ni_stencil_property.h:152`, `app/src/main/cpp/game/navmesh_manager.cpp:180`, `app/src/main/cpp/include/stb_image.h:3902` 他5件 |
| `roadData` | `012a5bb4` | なし |
| `byte` | `012a5bb4` | `app/src/main/cpp/jni_bridge.cpp:834`, `app/src/main/cpp/jni_bridge.cpp:851`, `app/src/main/cpp/assets/asset_manager.cpp:36` 他5件 |

### IdleAnimationData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `animationGroup` | `012a5bb4` | なし（テスト pin のみ） |
| `parentFormID` | `f86d3f5f` | なし（テスト pin のみ） |
| `previousFormID` | `f86d3f5f` | なし（テスト pin のみ） |
| `conditionCount` | `f86d3f5f` | なし（テスト pin のみ） |

### KeyData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `value` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `scriptFormID` | `e55d19d1` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |

### AmmoData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `enchantmentFormID` | `012a5bb4` | なし（テスト pin のみ） |
| `enchantmentPoints` | `0394d931` | なし（テスト pin のみ） |
| `speed` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:31`, `app/src/main/cpp/animation/animation_player.cpp:41`, `app/src/main/cpp/animation/animation_player.cpp:53` 他5件 |
| `flags` | `0394d931` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `value` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `damage` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:1685`, `app/src/main/cpp/engine/renderer.cpp:1720`, `app/src/main/cpp/engine/renderer.cpp:2475` 他5件 |

### SigilStoneData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `scriptFormID` | `012a5bb4` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `uses` | `dab661a7` | `app/src/main/cpp/assets/dds_loader.cpp:264`, `app/src/main/cpp/assets/nif_block_type_map.h:9`, `app/src/main/cpp/assets/plugin_list.h:14` 他5件 |
| `value` | `dab661a7` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `effectFormIDs` | `012a5bb4` | `app/src/main/cpp/game/alchemy_system.cpp:72`, `app/src/main/cpp/game/alchemy_system.cpp:73`, `app/src/main/cpp/game/alchemy_system.cpp:75` 他5件 |
| `effectCodes` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:316`, `app/src/main/cpp/game/enchanting_system.cpp:317`, `app/src/main/cpp/game/enchanting_system.cpp:335` |
| `effectMagnitudes` | `012a5bb4` | `app/src/main/cpp/game/alchemy_system.cpp:81`, `app/src/main/cpp/game/alchemy_system.cpp:82`, `app/src/main/cpp/game/alchemy_system.cpp:227` 他5件 |
| `effectAreas` | `012a5bb4` | `app/src/main/cpp/game/spell_manager.cpp:142` |
| `effectDurations` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:325`, `app/src/main/cpp/game/enchanting_system.cpp:326`, `app/src/main/cpp/game/spell_manager.cpp:143` 他1件 |
| `effectActorValues` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:330`, `app/src/main/cpp/game/enchanting_system.cpp:331` |

### SoulGemData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `iconPath` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `scriptFormID` | `012a5bb4` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:374`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:375`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:377` 他5件 |
| `value` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:230`, `app/src/main/cpp/animation/animation_player.cpp:231`, `app/src/main/cpp/assets/nif_parser.cpp:200` 他5件 |
| `weight` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:84`, `app/src/main/cpp/assets/nif_parser.cpp:527`, `app/src/main/cpp/assets/nif_types.h:310` 他5件 |
| `currentSoul` | `012a5bb4` | なし（テスト pin のみ） |
| `soulCapacity` | `012a5bb4` | `app/src/main/cpp/game/enchanting_system.cpp:419`, `app/src/main/cpp/game/enchanting_system.cpp:422`, `app/src/main/cpp/game/enchanting_system.cpp:423` 他1件 |

### FurnitureData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `rawMnam` | `012a5bb4` | なし |
| `furnitureType` | `012a5bb4` | なし |

### LandscapeTextureData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `iconPath` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `hnam` | `df2b9272` | なし（テスト pin のみ） |
| `materialType` | `df2b9272` | なし（テスト pin のみ） |
| `friction` | `df2b9272` | `app/src/main/cpp/assets/nif_parser.cpp:147`, `app/src/main/cpp/assets/nif_types.h:270`, `app/src/main/cpp/collision/character_controller.cpp:107` 他5件 |
| `restitution` | `df2b9272` | `app/src/main/cpp/assets/nif_parser.cpp:148`, `app/src/main/cpp/assets/nif_types.h:271`, `app/src/main/cpp/collision/character_controller.cpp:108` 他5件 |
| `specularExponent` | `df2b9272` | `app/src/main/cpp/assets/mesh_loader.h:41` |
| `grassFormIDs` | `df2b9272` | なし（テスト pin のみ） |

### GrassData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `density` | `012a5bb4` | `app/src/main/cpp/character/face_hair_system.h:136`, `app/src/main/cpp/debug/light_ctl.h:15`, `app/src/main/cpp/engine/frame_budget_manager.h:76` 他5件 |
| `minSlope` | `012a5bb4` | なし |
| `maxSlope` | `012a5bb4` | なし（テスト pin のみ） |
| `unitFromWaterAmount` | `df2b9272` | なし（テスト pin のみ） |
| `unitFromWaterType` | `df2b9272` | なし（テスト pin のみ） |
| `positionRange` | `012a5bb4` | なし（テスト pin のみ） |
| `heightRange` | `012a5bb4` | `app/src/main/cpp/world/distant_lod/distant_lod_horizon.cpp:164`, `app/src/main/cpp/world/distant_lod/distant_lod_horizon.cpp:168` |
| `colorRange` | `012a5bb4` | なし |
| `wavePeriod` | `012a5bb4` | なし（テスト pin のみ） |
| `flags` | `df2b9272` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |

### WaterData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `texturePath` | `012a5bb4` | `app/src/main/cpp/game/npc.h:154`, `app/src/main/cpp/game/npc_manager.cpp:576`, `app/src/main/cpp/ui/ui_quick_keys_menu.cpp:130` 他2件 |
| `opacity` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:4148`, `app/src/main/cpp/engine/renderer.cpp:4156`, `app/src/main/cpp/engine/renderer.cpp:6495` 他5件 |
| `flags` | `012a5bb4` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `materialID` | `df2b9272` | なし（テスト pin のみ） |
| `soundFormID` | `012a5bb4` | `app/src/main/cpp/script/script_functions.cpp:2039`, `app/src/main/cpp/script/script_functions.cpp:2044`, `app/src/main/cpp/script/script_functions.cpp:2058` 他3件 |
| `shaderFloats` | `012a5bb4` | なし |
| `shaderData` | `012a5bb4` | なし |
| `relatedWaterFormIDs` | `df2b9272` | なし（テスト pin のみ） |
| `dataDamage` | `df2b9272` | なし（テスト pin のみ） |
| `shallowColor` | `76184356` | `app/src/main/cpp/engine/water_renderer.h:48`, `app/src/main/cpp/engine/water_renderer.h:297`, `app/src/main/cpp/engine/water_renderer.h:298` 他1件 |
| `deepColor` | `76184356` | `app/src/main/cpp/engine/renderer.cpp:6492`, `app/src/main/cpp/engine/renderer.cpp:6493`, `app/src/main/cpp/engine/renderer.cpp:6494` |
| `reflectionColor` | `76184356` | `app/src/main/cpp/engine/renderer.cpp:6487`, `app/src/main/cpp/engine/renderer.cpp:6498`, `app/src/main/cpp/engine/renderer.cpp:6499` 他2件 |
| `hasColorBlock` | `091b9d51` | なし（テスト pin のみ） |

### WeatherNam0Field（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `slot` | `36021dc5` | `app/src/main/cpp/audio/sound_effect_manager.cpp:329`, `app/src/main/cpp/audio/sound_effect_manager.cpp:352`, `app/src/main/cpp/collision/collision_world.h:129` 他5件 |

### WeatherSound（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `type` | `012a5bb4` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |

### WeatherData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `cloudTextureUpper` | `36021dc5` | なし |
| `cloudTextureLower` | `36021dc5` | なし |
| `nam0` | `36021dc5` | `app/src/main/cpp/engine/sky_weather_system.h:354`, `app/src/main/cpp/engine/sky_weather_system.h:355`, `app/src/main/cpp/engine/sky_weather_system.h:356` 他3件 |
| `fogDayNear` | `012a5bb4` | なし |
| `fogDayFar` | `012a5bb4` | `app/src/main/cpp/engine/sky_weather_system.h:387`, `app/src/main/cpp/engine/sky_weather_system.h:388` |
| `fogNightNear` | `012a5bb4` | なし |
| `fogNightFar` | `012a5bb4` | なし |
| `hnamFloats` | `012a5bb4` | なし |
| `rawData` | `012a5bb4` | なし |
| `windSpeed` | `012a5bb4` | `app/src/main/cpp/engine/sky_weather_system.h:96`, `app/src/main/cpp/engine/sky_weather_system.h:206`, `app/src/main/cpp/engine/sky_weather_system.h:392` 他5件 |
| `cloudSpeedLower` | `df2b9272` | なし（テスト pin のみ） |
| `cloudSpeedUpper` | `df2b9272` | なし（テスト pin のみ） |
| `transDelta` | `df2b9272` | なし |
| `sunGlare` | `df2b9272` | なし（テスト pin のみ） |
| `sunDamage` | `df2b9272` | なし（テスト pin のみ） |
| `precipBeginFadeIn` | `df2b9272` | なし |
| `precipEndFadeOut` | `df2b9272` | なし |
| `thunderBeginFadeIn` | `df2b9272` | なし |
| `thunderEndFadeOut` | `df2b9272` | なし |
| `thunderFrequency` | `df2b9272` | なし |
| `flags` | `df2b9272` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `lightningColor` | `df2b9272` | なし（テスト pin のみ） |
| `sounds` | `012a5bb4` | `app/src/main/cpp/jni_audio_bridge.h:32`, `app/src/main/cpp/audio/audio_manager.cpp:929`, `app/src/main/cpp/audio/audio_manager.cpp:943` 他5件 |

### CombatStyleData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `dodgeChance` | `df2b9272` | `app/src/main/cpp/game/combat_manager.cpp:764`, `app/src/main/cpp/game/combat_manager.cpp:765`, `app/src/main/cpp/game/combat_manager.cpp:767` |
| `lrChance` | `df2b9272` | なし（テスト pin のみ） |
| `styleFlags` | `df2b9272` | なし |
| `doNotAcquire` | `df2b9272` | なし |
| `data` | `df2b9272` | `app/src/main/cpp/jni_bridge.cpp:214`, `app/src/main/cpp/jni_bridge.cpp:215`, `app/src/main/cpp/jni_bridge.cpp:220` 他5件 |
| `advancedData` | `df2b9272` | なし（テスト pin のみ） |
| `off` | `012a5bb4` | `app/src/main/cpp/assets/archive_list.h:16`, `app/src/main/cpp/character/face_lod_manager.h:273`, `app/src/main/cpp/engine/renderer.cpp:2023` 他5件 |
| `v` | `012a5bb4` | `app/src/main/cpp/assets/archive_list.h:41`, `app/src/main/cpp/assets/mesh_loader.cpp:107`, `app/src/main/cpp/assets/mesh_loader.cpp:108` 他5件 |

### LoadScreenData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `iconPath` | `012a5bb4` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `description` | `012a5bb4` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `cellFormID` | `f86d3f5f` | `app/src/main/cpp/assets/world_data_loader.cpp:105`, `app/src/main/cpp/assets/world_data_loader.cpp:108`, `app/src/main/cpp/assets/world_data_loader.cpp:110` 他5件 |
| `worldspaceFormID` | `f86d3f5f` | `app/src/main/cpp/world/world_data.h:122`, `app/src/main/cpp/world/world_data.h:176`, `app/src/main/cpp/world/world_manager.cpp:607` 他5件 |
| `gridX` | `f86d3f5f` | `app/src/main/cpp/assets/world_data_loader.cpp:129`, `app/src/main/cpp/assets/world_data_loader.cpp:141`, `app/src/main/cpp/assets/world_data_loader.cpp:155` 他5件 |
| `gridY` | `f86d3f5f` | `app/src/main/cpp/assets/world_data_loader.cpp:129`, `app/src/main/cpp/assets/world_data_loader.cpp:142`, `app/src/main/cpp/assets/world_data_loader.cpp:155` 他5件 |
| `locations` | `f86d3f5f` | `app/src/main/cpp/character/face_gen_shader.h:74`, `app/src/main/cpp/debug/teleport.h:4`, `app/src/main/cpp/engine/renderer.cpp:3615` 他5件 |

### EffectShaderData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fillTexture` | `012a5bb4` | なし |
| `particleTexture` | `012a5bb4` | なし |
| `flags` | `f86d3f5f` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `data` | `f86d3f5f` | `app/src/main/cpp/jni_bridge.cpp:214`, `app/src/main/cpp/jni_bridge.cpp:215`, `app/src/main/cpp/jni_bridge.cpp:220` 他5件 |

### AnimationObjectData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `modelPath` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:213`, `app/src/main/cpp/assets/world_data_loader.cpp:225`, `app/src/main/cpp/assets/world_data_loader.cpp:228` 他5件 |
| `animationGroupFormID` | `012a5bb4` | なし（テスト pin のみ） |

### SubspaceData（esm_reader.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `012a5bb4` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `012a5bb4` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `x` | `012a5bb4` | `app/src/main/cpp/jni_bridge.cpp:171`, `app/src/main/cpp/jni_bridge.cpp:187`, `app/src/main/cpp/jni_bridge.cpp:344` 他5件 |
| `y` | `012a5bb4` | `app/src/main/cpp/jni_bridge.cpp:345`, `app/src/main/cpp/jni_bridge.cpp:347`, `app/src/main/cpp/jni_bridge.cpp:351` 他5件 |
| `z` | `012a5bb4` | `app/src/main/cpp/animation/animation_player.cpp:167`, `app/src/main/cpp/animation/animation_player.cpp:169`, `app/src/main/cpp/animation/animation_player.cpp:179` 他5件 |

### QuestCondition（quest_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `functionIndex` | `56e703fd` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:244`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:285`, `app/src/main/cpp/quest/quest_stage_manager.cpp:20` 他1件 |
| `flags` | `56e703fd` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `comparisonOp` | `56e703fd` | `app/src/main/cpp/quest/quest_stage_manager.cpp:83`, `app/src/main/cpp/quest/quest_stage_manager.cpp:132`, `app/src/main/cpp/quest/quest_stage_manager.cpp:133` |
| `comparisonValue` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:316`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:358`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:386` 他2件 |
| `param1` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:306`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:325`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:334` 他5件 |
| `param2` | `c7fcfa90` | `app/src/main/cpp/game/condition_system.cpp:29`, `app/src/main/cpp/game/condition_system.cpp:110`, `app/src/main/cpp/game/condition_system.h:30` 他2件 |

### QuestStageEntry（quest_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `stageIndex` | `c7fcfa90` | `app/src/main/cpp/quest/quest_flow_controller.cpp:209`, `app/src/main/cpp/quest/quest_stage_manager.cpp:289`, `app/src/main/cpp/quest/quest_stage_manager.cpp:297` 他5件 |
| `flags` | `c7fcfa90` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `logText` | `c7fcfa90` | `app/src/main/cpp/quest/quest_stage_manager.cpp:265`, `app/src/main/cpp/quest/quest_stage_manager.h:42` |
| `conditions` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |
| `nextQuestFormID` | `c7fcfa90` | `app/src/main/cpp/quest/quest_flow_controller.cpp:456` |
| `blocks` | `1d7fb0a5` | `app/src/main/cpp/animation/animation_player.cpp:113`, `app/src/main/cpp/assets/dds_loader.cpp:102`, `app/src/main/cpp/assets/mesh_builder.cpp:127` 他5件 |
| `false` | `dc258a4b` | `app/src/main/cpp/jni_audio_bridge.cpp:23`, `app/src/main/cpp/jni_bridge.cpp:30`, `app/src/main/cpp/jni_bridge.cpp:59` 他5件 |

### QuestObjectiveEntry（quest_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `objectiveIndex` | `c7fcfa90` | `app/src/main/cpp/quest/quest_flow_controller.cpp:202`, `app/src/main/cpp/quest/quest_flow_controller.cpp:322`, `app/src/main/cpp/quest/quest_flow_controller.cpp:323` 他5件 |
| `description` | `c7fcfa90` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `targetFormID` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:306`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:308`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:310` 他5件 |
| `type` | `c7fcfa90` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |
| `isOptional` | `c7fcfa90` | `app/src/main/cpp/quest/quest_objective_tracker.cpp:68`, `app/src/main/cpp/quest/quest_objective_tracker.cpp:180`, `app/src/main/cpp/quest/quest_objective_tracker.h:42` |
| `displayPriority` | `c7fcfa90` | なし |
| `conditions` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |

### QuestTarget（quest_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `targetFormID` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:306`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:308`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:310` 他5件 |
| `objectiveIndex` | `12db3e43` | `app/src/main/cpp/quest/quest_flow_controller.cpp:202`, `app/src/main/cpp/quest/quest_flow_controller.cpp:322`, `app/src/main/cpp/quest/quest_flow_controller.cpp:323` 他5件 |
| `flags` | `12db3e43` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `conditions` | `12db3e43` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |
| `targetName` | `c7fcfa90` | `app/src/main/cpp/assets/nif_parser.cpp:166`, `app/src/main/cpp/assets/nif_parser.cpp:658`, `app/src/main/cpp/assets/nif_types.h:291` 他1件 |

### QuestRecord（quest_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `c7fcfa90` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `c7fcfa90` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `c7fcfa90` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `description` | `c7fcfa90` | `app/src/main/cpp/character/face_hair_system.h:111`, `app/src/main/cpp/engine/renderer.cpp:1833`, `app/src/main/cpp/engine/renderer.cpp:1838` 他5件 |
| `iconPath` | `c7fcfa90` | `app/src/main/cpp/engine/renderer.cpp:7800`, `app/src/main/cpp/engine/renderer.cpp:7801`, `app/src/main/cpp/engine/renderer.cpp:7809` 他1件 |
| `questFlags` | `c7fcfa90` | `app/src/main/cpp/engine/renderer.cpp:4877` |
| `priority` | `c7fcfa90` | `app/src/main/cpp/assets/archive_list.h:89`, `app/src/main/cpp/assets/archive_list.h:92`, `app/src/main/cpp/assets/asset_manager.cpp:478` 他5件 |
| `stages` | `c7fcfa90` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:272`, `app/src/main/cpp/quest/quest_flow_controller.cpp:206`, `app/src/main/cpp/quest/quest_stage_manager.cpp:287` 他2件 |
| `objectives` | `c7fcfa90` | `app/src/main/cpp/engine/renderer.cpp:1822`, `app/src/main/cpp/engine/renderer.cpp:1837`, `app/src/main/cpp/engine/renderer.cpp:1850` 他5件 |
| `targets` | `c7fcfa90` | `app/src/main/cpp/jni_bridge.cpp:712`, `app/src/main/cpp/character/face_gen_morpher.cpp:146`, `app/src/main/cpp/character/face_gen_morpher.cpp:148` 他5件 |
| `conditions` | `dc258a4b` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |
| `nextQuestFormID` | `c7fcfa90` | `app/src/main/cpp/quest/quest_flow_controller.cpp:456` |
| `extendedFlags` | `c7fcfa90` | なし |
| `questType` | `c7fcfa90` | なし |
| `altName` | `c7fcfa90` | なし |

### DialogueCondition（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `runOnType` | `56e703fd` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:307`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:309`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:317` 他5件 |
| `comparisonValue` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:316`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:358`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:386` 他2件 |
| `functionIndex` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:244`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:285`, `app/src/main/cpp/quest/quest_stage_manager.cpp:20` 他1件 |
| `param1` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:306`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:325`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:334` 他5件 |
| `param2` | `7086db52` | `app/src/main/cpp/game/condition_system.cpp:29`, `app/src/main/cpp/game/condition_system.cpp:110`, `app/src/main/cpp/game/condition_system.h:30` 他2件 |
| `op` | `7086db52` | `app/src/main/cpp/engine/gl_check.h:26`, `app/src/main/cpp/engine/renderer.cpp:1363`, `app/src/main/cpp/engine/renderer.cpp:1372` 他5件 |
| `reference` | `7086db52` | `app/src/main/cpp/jni_audio_bridge.cpp:86`, `app/src/main/cpp/jni_bridge.cpp:144`, `app/src/main/cpp/jni_bridge.cpp:147` 他5件 |

### ResponseData（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `type` | `cf15d7e5` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |
| `emotionType` | `cf15d7e5` | なし（テスト pin のみ） |
| `emotionValue` | `cf15d7e5` | なし（テスト pin のみ） |
| `responseNumber` | `cf15d7e5` | `app/src/main/cpp/dialogue/voice_sound_db.cpp:25`, `app/src/main/cpp/dialogue/voice_sound_db.cpp:26`, `app/src/main/cpp/dialogue/voice_sound_db.cpp:94` 他5件 |
| `speakerFormID` | `cf15d7e5` | `app/src/main/cpp/dialogue/dialogue_runner.cpp:43`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:79`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:154` 他2件 |
| `soundFormID` | `cf15d7e5` | `app/src/main/cpp/script/script_functions.cpp:2039`, `app/src/main/cpp/script/script_functions.cpp:2044`, `app/src/main/cpp/script/script_functions.cpp:2058` 他3件 |
| `useEmotionAnimation` | `cf15d7e5` | なし |
| `responseText` | `cf15d7e5` | `app/src/main/cpp/dialogue/dialogue_history.cpp:24`, `app/src/main/cpp/dialogue/dialogue_history.cpp:57`, `app/src/main/cpp/dialogue/dialogue_history.cpp:62` 他5件 |
| `actingNotes` | `cf15d7e5` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:72`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:84` |

### ScriptVariableCondition（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `variableFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:292` |
| `variableName` | `7086db52` | なし |
| `variableType` | `7086db52` | なし |
| `comparisonValue` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:316`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:358`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:386` 他2件 |
| `op` | `7086db52` | `app/src/main/cpp/engine/gl_check.h:26`, `app/src/main/cpp/engine/renderer.cpp:1363`, `app/src/main/cpp/engine/renderer.cpp:1372` 他5件 |
| `actualValue` | `7086db52` | なし |
| `false` | `7086db52` | `app/src/main/cpp/jni_audio_bridge.cpp:23`, `app/src/main/cpp/jni_bridge.cpp:30`, `app/src/main/cpp/jni_bridge.cpp:59` 他5件 |

### TopicLink（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `topicFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:192`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:193`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:229` 他5件 |
| `linkType` | `7086db52` | なし |

### TopicFlag（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `flagFormID` | `7086db52` | なし（テスト pin のみ） |
| `flagValue` | `7086db52` | `app/src/main/cpp/engine/bsx_flags.h:144`, `app/src/main/cpp/engine/bsx_flags.h:145` |

### DialogueInfoRecord（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7086db52` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7086db52` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `dialFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:70` |
| `responses` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.h:89`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:85`, `app/src/main/cpp/third_party/JoltPhysics/Jolt/Physics/Body/Body.h:72` 他2件 |
| `promptText` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_history.cpp:23`, `app/src/main/cpp/dialogue/dialogue_history.h:25`, `app/src/main/cpp/dialogue/dialogue_runner.cpp:36` 他5件 |
| `responseText` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_history.cpp:24`, `app/src/main/cpp/dialogue/dialogue_history.cpp:57`, `app/src/main/cpp/dialogue/dialogue_history.cpp:62` 他5件 |
| `actingNotes` | `05d0cecc` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:72`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:84` |
| `actorFormID` | `7086db52` | なし |
| `infoCount` | `7086db52` | なし |
| `conditions` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:13`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:160`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:161` 他5件 |
| `scriptConditions` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:170`, `app/src/main/cpp/dialogue/dialogue_tree.cpp:55`, `app/src/main/cpp/dialogue/dialogue_tree.h:53` |
| `topicLinks` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_tree.cpp:64`, `app/src/main/cpp/dialogue/dialogue_tree.cpp:257`, `app/src/main/cpp/dialogue/dialogue_tree.h:85` |
| `topicFlags` | `7086db52` | なし（テスト pin のみ） |
| `flags` | `7086db52` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `dialogType` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:62`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:73` |
| `questFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:385`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:388`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:396` 他5件 |
| `questStage` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:444`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:78`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:91` 他2件 |
| `factionFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:349`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:364`, `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:410` 他5件 |
| `factionRank` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:455`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:76`, `app/src/main/cpp/dialogue/dialogue_tree.cpp:59` 他4件 |
| `filterNPCFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_filter_engine.cpp:434`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:111`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:112` 他2件 |
| `filterGender` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_tree.cpp:61`, `app/src/main/cpp/dialogue/dialogue_tree.h:69` |
| `filterRaceFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_tree.cpp:62`, `app/src/main/cpp/dialogue/dialogue_tree.h:70` |
| `filterClassFormID` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_tree.cpp:63`, `app/src/main/cpp/dialogue/dialogue_tree.h:71` |
| `filterSkillMin` | `7086db52` | なし |
| `filterSkillMax` | `7086db52` | なし |
| `filterSkillID` | `7086db52` | なし |
| `filterLevelMin` | `7086db52` | なし |
| `filterLevelMax` | `7086db52` | なし |
| `filterFactionFormID` | `7086db52` | なし |
| `filterFactionRankMin` | `7086db52` | なし |
| `priority` | `7086db52` | `app/src/main/cpp/assets/archive_list.h:89`, `app/src/main/cpp/assets/archive_list.h:92`, `app/src/main/cpp/assets/asset_manager.cpp:478` 他5件 |

### DialogueDialRecord（dialogue_record.h）

| フィールド | 追加コミット | 読み手 |
|---|---|---|
| `formID` | `7086db52` | `app/src/main/cpp/assets/esm_integrity.h:15`, `app/src/main/cpp/assets/formid_index.cpp:70`, `app/src/main/cpp/assets/formid_index.cpp:71` 他5件 |
| `editorID` | `7086db52` | `app/src/main/cpp/assets/world_data_loader.cpp:72`, `app/src/main/cpp/assets/world_data_loader.cpp:80`, `app/src/main/cpp/assets/world_data_loader.h:81` 他5件 |
| `fullName` | `7086db52` | `app/src/main/cpp/assets/world_data_loader.cpp:73`, `app/src/main/cpp/assets/world_data_loader.cpp:143`, `app/src/main/cpp/assets/world_data_loader.cpp:561` 他5件 |
| `type` | `7086db52` | `app/src/main/cpp/jni_bridge.cpp:90`, `app/src/main/cpp/animation/animation_player.cpp:253`, `app/src/main/cpp/animation/animation_player.cpp:255` 他5件 |
| `flags` | `7086db52` | `app/src/main/cpp/assets/bsa_reader.h:21`, `app/src/main/cpp/assets/bsa_reader.h:35`, `app/src/main/cpp/assets/dds_loader.h:56` 他5件 |
| `infos` | `7086db52` | `app/src/main/cpp/dialogue/dialogue_integration.cpp:66`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:93`, `app/src/main/cpp/dialogue/dialogue_integration.cpp:110` 他5件 |

