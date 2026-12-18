id: v772
title: v772 コーパス補完: 4 FAIL 再取得 / cs.uesp.net GMST 全一覧 / NewFormula 抽出
claim: v772 コーパス補完: 4 FAIL 再取得 / cs.uesp.net GMST 全一覧 / NewFormula 抽出
status: confirmed
kind: 確定
targets: 0x104, 0xFD5, 0xFD6
evidence: 確定(命令)
created: 2026-12-09
split: none
claims:
  - {target: -, status: hypothesis, text: "- → 2006 の chargen class は **整数（formID）設定**。`#16` の class ガード（`tmp/re/v752_class_cmp.md`: 比較相手=`[[npcBase+0x104]+0xC]`）の意図に対応。"}
  - {target: -, status: hypothesis, text: "- コード側: **`wraplimit`(`0xFD5`) は完全不活性**（`tmp/re/v679_wrap_rules.md` / `v736_wrap_split.md` / `v737_wrap_stop_trim.md`: 比較 0 件・clamp dead）。→ 文書が「行数を制限」と書いてもコードは使わない＝**乖離候補（文書未取得のため未確定）**。`wraplines`(`0xFD6`) はハード停止＋trim で有効。"}
値表: claims.tsv#42467-42468, targets.tsv

# v772 コーパス補完: 4 FAIL 再取得 / cs.uesp.net GMST 全一覧 / NewFormula 抽出

対象: imozuru コーパス `~/research/oblivion-game-spec/`（既存 `sources/` 67 → 78）。
成果物: 本ファイルのみ。`app/` は読むだけ（未編集）。原本 exe/ESM/BSA は未操作。commit なし（メインが代行）。

## 事実

### 1. 4 FAIL の再取得（直接 HTTP、1〜2 秒間隔）

取得器: `~/src/imozuru/skills/imozuru/scripts/fetch.py <sources_dir> <name> <url>`（PDF 3,000 字 / HTML 1,000 字の下限と確認画面検査つき）。4 件すべて FAIL / HTTP 404。`curl -s -o /dev/null -w "%{http_code}"` でも同じ 404 を確認。

| URL | 結果 | status | 前回記録 (fetch-log) |
|---|---|---|---|
| `https://en.uesp.net/wiki/Oblivion:Glitches/Archive` | FAIL | 404 | FAIL 404 (00:17:18Z) |
| `https://en.uesp.net/wiki/Oblivion:Official_Patches` | FAIL | 404 | FAIL 404 (00:17:22Z) |
| `https://en.uesp.net/wiki/Oblivion:Xbox_360_Glitches` | FAIL | 404 | FAIL 404 (00:17:26Z) |
| `https://en.uesp.net/wiki/Oblivion:PS3_Glitches` | FAIL | 404 | FAIL 404 (00:17:27Z) |

再取得は `~/research/oblivion-game-spec/fetch-log.jsonl` に 01:33:48Z〜01:34:02Z で追記済み。

内容の移転先（いずれも 200、取得済み）:

| 元 URL | 移転先 | 取得ファイル |
|---|---|---|
| Glitches/Archive | 独立ページ無し | `sources/uesp-glitches.md`（既存） |
| Official_Patches | `Oblivion:Patch` | `sources/uesp-patch.md`（既存） |
| Xbox_360_Glitches | `Oblivion:Xbox_360` | `sources/uesp-xbox-360.md`（新規） |
| PS3_Glitches | `Oblivion:PS3` → `Oblivion:PlayStation` | `sources/uesp-ps3.md`（新規） |

- 移転先の裏取り: `sources/uesp-xbox-360.md:17` "the quests are the same, the [glitches] are the same"、同:89 "the cached game data can become fragmented, leading to a gradual deterioration of game performance, including lagging and screen freezes"。
- `sources/uesp-ps3.md:17` "the glitches are similar"、同:79 "The PS3 GotY version introduces a significant new bug to the Vampire Cure quest"。
- `Glitches/Archive` は独立ページも Wayback スナップショットも無し（`archive.org/wayback/available` が空）。

### 2. cs.uesp.net の GMST 全一覧（名前＋既定値）

URL の特定:
- `https://cs.uesp.net/wiki/Comprehensive_Settings_List` … 索引（Floating / Integer / String の 3 テンプレートを展開）。
- `https://cs.uesp.net/wiki/Settings` … `#REDIRECT [[:Category:Settings]]`。
- 名前一覧の実体は 3 テンプレート: `Template:Floating_Point_Settings_List` / `Template:Integer_Settings_List` / `Template:String_Settings_List`。
- 既定値は各 GMST の個別ページの「Default Value」欄、概念別ページ（`Fatigue Game Settings` / `Hand to Hand Game Settings` 等）、family ページ（`fPerkAthleticsXXFatigueMult` 等）の表。

取得（すべて OK、`sources/` に保存）: `cs-comprehensive-settings-list.md` / `cs-template-floating-point-settings-list.md` / `cs-template-integer-settings-list.md` / `cs-template-string-settings-list.md` / `cs-fatigue-game-settings.md` / `cs-hand-to-hand-game-settings.md`。

実測（2267 名の全リストは末尾〔付録〕）:

| 項目 | 件数 |
|---|---|
| GMST 名（重複除去・表記ゆれ補正後） | 2267 |
| 既定値を取得できた名 | 612 |
| 既定値が cs.uesp.net に無い名 | 1655 |
| うち個別ページ自体が無い（赤リンク） | 1535 |
| 実ページあり | 732 |
| 接頭辞 f / i / s の内訳 | 986 / 205 / 1076 |

- 既定値を持つ 612 名の内訳: f 449 / i 80 / s 83。抽出経路は個別ページ 510、概念別ページ 45、family ページ 57。
- 例（`sources/cs-fatigue-game-settings.md:14` "Default Value"、同:18 "fFatigueBase"、同:30 "fFatigueReturnBase"）。

### 3. 要求された部分集合（名前＋既定値）

FSkillUse 系（スキル上昇式の手掛かり）:

| 名前 | 既定値 | 出典 |
|---|---|---|
| fSkillUseExp | 1.5000 | 個別ページ `FSkillUseExp` |
| fSkillUseFactor | 0.3500 | 個別ページ `FSkillUseFactor` |
| fSkillUseMajorMult | 0.750 | 個別ページ `FSkillUseMajorMult` |
| fSkillUseMinorMult | 1.2500 | 個別ページ `FSkillUseMinorMult` |
| fSkillUseSpecMult | 0.7500 | 個別ページ `FSkillUseSpecMult` |
| iSneakSkillUseDistance | 1000 | 個別ページ |

- `sources/cs-fskilluseexp.md:20` "( [FSkillUseFactor] * skillValue ) ^ FSkillUseExp"。
- `sources/uesp-increasing-skills.md:545` "FSkillUseFactor (default value 0.35), FSkillUseExp (default value 1.5), and FSkillUseMinor (default value 1.25)" と本取得値 0.3500 / 1.5000 / 1.2500 が一致。

Magicka 系:

| 名前 | 既定値 |
|---|---|
| fPCBaseMagickaMult | 1.0000 |
| fNPCBaseMagickaMult | 1.500 |
| fMagickaReturnBase | 0.7500 |
| fMagickaReturnMult | 0.020 |

- `sources/uesp-magicka.md:39` "Magicka = Intelligence + (Intelligence × [fPCBaseMagickaMult: 1.0])" と一致。

Fatigue 系（概念別ページ `sources/cs-fatigue-game-settings.md` の表より）:

| 名前 | 既定値 |
|---|---|
| fFatigueBase | 1.0 |
| fFatigueMult | 0.5 |
| fFatigueReturnBase | 10.0 |
| fFatigueReturnMult | 0.0 |
| fFatigueRunBase | 8.0 |
| fFatigueRunMult | 0.0 |
| fFatigueJumpBase | 30.0 |
| fFatigueJumpMult | 0.0 |
| fFatigueCastBase | 1.0 |
| fFatigueCastMult | 0.0 |
| fFatigueAttackWeaponBase | 7.0 |
| fFatigueAttackWeaponMult | 0.1 |
| fFatigueBlockBase | 0.0 |
| fFatigueBlockMult | 1.0 |
| fFatigueBlockSkillBase | 20.0 |
| fFatigueBlockSkillMult | 0.0 |

- `sources/uesp-fatigue.md:43` "FatigueRegen = (Endurance × [fFatigueReturnMult: 0.0]) + [fFatigueReturnBase: 10.0]" と 10.0 / 0.0 が一致。

HP 関連:

| 名前 | 既定値 |
|---|---|
| fPCBaseHealthMult | 2 |
| fNPCAttributeHealthMult | 0.500 |
| fLowLevelNPCBaseHealthMult | 0.400 |
| fStatsHealthLevelMult | 0.1 |
| fAIFleeHealthMult | 10.0000 |
| fEnemyHealthBarTimer | 2.5000 |
| fHandHealthMax | 15.0 |
| fHandHealthMin | 1.0 |

### 4. `NewFormula` を含む GMST 名（全抽出）

- cs.uesp.net の 2267 名には `NewFormula` を含む名が 0 件（`Formula` の部分一致も 0 件）。
- `NewFormula*` は Oblivion Remastered（2025）の GMST。コーパスの UESP Remastered 式から 8 名を抽出:

| 名前 | 既定値 | 出典 (sources/) |
|---|---|---|
| NewFormulaAgilityMult | 0.3333 | uesp-fatigue.md:51 |
| NewFormulaWillpowerMult | 0.6666 | uesp-fatigue.md:51 |
| NewFormulaFatigueMult | 4.0 / 8.0 | uesp-fatigue.md:51,55 |
| NewFormulaMagickaReturnQuadraticMult | 0.0003 | uesp-magicka.md:49 |
| NewFormulaMagickaReturnLinearMult | 0.015 | uesp-magicka.md:49 |
| PCHealthNewFormulaStrengthMult | 0.3333 | uesp-health.md:412 |
| PCHealthNewFormulaEnduranceMult | 0.6666 | uesp-health.md:412 |
| PCHealthNewFormulaLevelEnduranceMult | 0.1 | uesp-health.md:412 |

- 引用: `sources/uesp-fatigue.md:51` "Fatigue = ((Agility × [NewFormulaAgilityMult: 0.3333]) + (Willpower × [NewFormulaWillpowerMult: 0.6666])) × [NewFormulaFatigueMult: 4.0]"、`sources/uesp-health.md:412` "Health = (Strength × [PCHealthNewFormulaStrengthMult: 0.3333] × 2) + (Endurance × [PCHealthNewFormulaEnduranceMult: 0.6666] × 2) + (Endurance × [PCHealthNewFormulaLevelEnduranceMult: 0.1] × (Level - 1))"。
- 新旧 2 式分岐の手掛かり: classic は `fFatigueReturnMult` 0.0 / `fMagickaReturnMult` 0.020、Remastered は別名の `NewFormula*` を追加。推定: 分岐は既存名の値替えではなく、別名 GMST の追加で実現。
- 接頭辞: UESP の式表記は `f`/`i` を付けずに書く（原文どおり。`sources/uesp-fatigue.md:51`）。実 GMST の接頭辞は未確認。cs.uesp.net に `FNewFormula*` 等のページは無い（404）。

### 5. 追加・更新したコーパス原本（`~/research/oblivion-game-spec/sources/`）

新規 11 ファイル + 更新 1（`uesp-spell-making.md`、既存を再取得）。総数 67 → 78。

| ファイル | URL |
|---|---|
| cs-comprehensive-settings-list.md | cs.uesp.net/wiki/Comprehensive_Settings_List |
| cs-template-floating-point-settings-list.md | cs.uesp.net/wiki/Template:Floating_Point_Settings_List |
| cs-template-integer-settings-list.md | cs.uesp.net/wiki/Template:Integer_Settings_List |
| cs-template-string-settings-list.md | cs.uesp.net/wiki/Template:String_Settings_List |
| cs-fatigue-game-settings.md | cs.uesp.net/wiki/Fatigue_Game_Settings |
| cs-hand-to-hand-game-settings.md | cs.uesp.net/wiki/Hand_to_Hand_Game_Settings |
| uesp-xbox-360.md | en.uesp.net/wiki/Oblivion:Xbox_360 |
| uesp-ps3.md | en.uesp.net/wiki/Oblivion:PS3 |
| uesp-health.md | en.uesp.net/wiki/Oblivion:Health |
| uesp-oblivion-remastered.md | en.uesp.net/wiki/Oblivion:Oblivion_Remastered |
| uesp-enchanting.md | en.uesp.net/wiki/Oblivion:Enchanting |

## 判定

- 条件1「4 FAIL の OK/FAIL＋status」: PASS。4/4 が FAIL（HTTP 404）。fetch.py と curl の両方で確認（根拠: 事実1）。
- 条件2「GMST 全一覧（名前＋既定値）」: PASS（既定値に欠落あり）。名前は 2267 名を全列挙（付録）。既定値は 612 名。cs.uesp.net に既定値が無い 1655 名は空欄とし「無い」ことを明示（根拠: 事実2・付録）。
- 条件3「NewFormula 名の全抽出」: PASS（対象は Remastered のみ）。8 名を列挙（根拠: 事実4）。classic の GMST 一覧には 0 件。

## 陰性対照

- grep の健全性: `gmst_final_map.tsv` に対し `Formula` は 0 ヒット、`Fatigue` は 41 ヒット。0 件は grep 故障ではなく実在しないこと。
- 既定値抽出の陽性対照: `FSkillUseExp`=1.5000 / `FSkillUseFactor`=0.3500 / `fSkillUseMinorMult`=1.2500 / `fPCBaseMagickaMult`=1.0000 を取得。既存コーパス `uesp-increasing-skills.md:545`・`uesp-magicka.md:39` の記載と一致（抽出器が本物の値を読めている）。
- 「Default Value」の大文字小文字: 初回は小文字 "value" のみ検索し 189 名を誤って空欄にした。`Default\s*Values?`（大文字小文字無視）に修正して再取得し、`FSkillUseMajorMult`=0.750 を回復（誤判定が直ることを確認）。
- 404 検査: fetch.py は 404 を FAIL として返す（OK と誤判定しない）。代替ページ `Oblivion:Xbox_360` は 200 で OK。

## 未確認

- NewFormula 名の網羅性。UESP の検索 API（`srsearch`）が無関係語でも 0 件を返し機能しない。Web 検索は 2026-12-09 にクォータ超過で使用不可。8 名はコーパス既存 3 ページ（fatigue / magicka / health）由来。他の Remastered ページ（戦闘・呪文コスト等）に NewFormula があるかは未確認。
- `NewFormula*` の実 GMST 接頭辞（`f` 付きか否か）。UESP 原文は接頭辞なしで表記。cs.uesp.net に該当ページ無し。
- 1655 名分の既定値。cs.uesp.net は 2267 名中 612 名にしか既定値を載せていない。ゲーム実データ（ESM）の全 GMST とは一致しない可能性（本調査では ESM 未読）。
- 表記ゆれ 7 件（`fAIEngergyLevelMult` 等の wiki 側 " (sic)" 付きリンク）は正規化して数えたが、正規化後の実ページの既定値は未取得（空欄）。
- Xbox/PS3 の glitch 内容は元 URL が 404 のため移転先ページの内容のみ確認。`Glitches/Archive` は独立ページも Wayback スナップショットも無し。

## 来歴

- 日付: 2026-12-09。担当: v772 コーパス補完（サブエージェント）。親: Oblivion_Android メイン。
- 目的: imozuru コーパス `~/research/oblivion-game-spec/` の補完。4 FAIL 再取得、cs.uesp.net の GMST 全一覧取得、NewFormula 名の抽出。
- 取得器: `~/src/imozuru/skills/imozuru/scripts/fetch.py`（検査つき）、cs.uesp.net / en.uesp.net の MediaWiki API（`action=query`）。
- 環境: WSL。`app/` は読むだけ（未編集）。原本 exe/ESM/BSA 未操作。commit なし。取得原本はコーパス側 `sources/`（repo へ 5.6MB を取り込まない）。
- 補助スクリプト（repo 外・一時）: `/tmp/opencode/gmst_fetch.py`（2267 名の名前＋既定値抽出）、`/tmp/opencode/gmst_final_map.tsv`。
- 成果物: 本ファイル `tmp/re/v772_research_gmst.md` のみ。

## 付録: GMST 全一覧（名前＋既定値、2267 名）

`name`＋TAB＋`default` 形式。既定値が空欄の名は cs.uesp.net に既定値が無い（赤リンク等）。

```
fAIAcquireObjectDistance	4000.0000
fAIAquireKillBase	50.0000
fAIAquireKillMult	-1.0000
fAIAquirePickBase	0.0000
fAIAquirePickMult	-1.0000
fAIAquireStealBase	0.0000
fAIAquireStealMult	-1.0000
fAIAwareofPlayerTimer	10.0000
fAIBestHeadTrackDistance	500.0000
fAICombatFleeScoreThreshold	10.0000
fAICombatNoAreaEffectAllyDistance	350.0000
fAICombatNoTargetLOSPriorityMult	1.0000
fAICombatSlopeDifference	48.0000
fAICombatTargetUnreachablePriorityMult	0.2500
fAICombatUnreachableTargetPriorityMult	0.9000
fAIConversationExploreTime	0.2500
fAIDefaultAttackDuringAttackMult	0.7500
fAIDefaultAttackDuringBlockMult	0.5000
fAIDefaultAttackDuringRecoilStaggerBonus	30.0000
fAIDefaultAttackDuringUnconsciousBonus	5.0000
fAIDefaultAttackHandBonus	5.0000
fAIDefaultAttackNoAttackMult	1.0000
fAIDefaultAttackSkillBase	0.0000
fAIDefaultAttackSkillMult	20.0000
fAIDefaultBlockDuringAttackMult	2.0000
fAIDefaultBlockNoAttackMult	1.0000
fAIDefaultBlockSkillBase	0.0000
fAIDefaultBlockSkillMult	20.0000
fAIDefaultBuffStandoffDistance	325.0000
fAIDefaultDodgeBackDuringAttackMult	1.0000
fAIDefaultDodgeBackNoAttackMult	0.7000
fAIDefaultDodgeBackwardMaxTime	0.7500
fAIDefaultDodgeBackwardMinTime	0.2500
fAIDefaultDodgeDuringAttackMult	1.0000
fAIDefaultDodgeFatigueBase	0.0000
fAIDefaultDodgeFatigueMult	-20.0000
fAIDefaultDodgeForwardNotAttackingMult	0.5000
fAIDefaultDodgeForwardWhileAttackingMult	1.0000
fAIDefaultDodgeFowardMaxTime	1.0000
fAIDefaultDodgeFowardMinTime	0.5000
fAIDefaultDodgeLeftRightMaxTime	1.5000
fAIDefaultDodgeLeftRightMinTime	0.5000
fAIDefaultDodgeNoAttackMult	0.7500
fAIDefaultDodgeSpeedBase	-110.0000
fAIDefaultDodgeSpeedMult	1.0000
fAIDefaultGroupStandoffDistance	325.0000
fAIDefaultHoldMaxTime	1.5000
fAIDefaultHoldMinTime	0.5000
fAIDefaultIdleMaxTime	1.5000
fAIDefaultIdleMinTime	0.5000
fAIDefaultMaximumRangeMult	1.0000
fAIDefaultOptimalRangeMult	1.0000
fAIDefaultPowerAttackFatigueBase	5.0000
fAIDefaultPowerAttackFatigueMult	-10.0000
fAIDefaultPowerAttackRecoilStaggerBonus	5.0000
fAIDefaultPowerAttackUnconsciousBonus	5.0000
fAIDefaultRangedStandoffDistance	500.0000
fAIDefaultRushingAttackDistanceMult	1.0000
fAIDefaultSpeechMult	0.0500
fAIDefaultSwitchToMeleeDistance	250.0000
fAIDefaultSwitchToRangedDistance	1000.0000
fAIDodgeDecisionBase	10.0000
fAIDodgeFavorLeftRightMult	2.0000
fAIDodgeVerticalRangedAttackMult	0.1000
fAIDodgeWalkChance	75.0000
fAIEnergyLevelBase	0.0000
fAIEngergyLevelMult	
fAIEscortWaitDistanceExterior	2.0000
fAIEscortWaitDistanceInterior	512.0000
fAIExteriorSpectatorDetection	1000.0000
fAIExteriorSpectatorDistance	450.0000
fAIFaceTargetAnimationAngle	35.0000
fAIFleeConfBase	30.0000
fAIFleeConfMult	-0.5000
fAIFleeHealthMult	10.0000
fAIFleeSuccessTimeout	120.00
fAIGreetingTimer	20.0000
fAIIdleAnimationDistance	2000.0000
fAIIdleWaitTime	0.0000
fAIInteriorHeadTrackMult	0.5000
fAIInteriorSpectatorDetection	600.0000
fAIInteriorSpectatorDistance	200.0000
fAIMagicSpellMult	3.0000
fAIMagicTimer	3.0000
fAIMaxHeadTrackDistance	300.0000
fAIMaxHeadTrackDistanceFromPC	2000.0000
fAIMaxSmileDistance	128.0000
fAIMaxWanderTime	100.0000
fAIMeleeArmorMult	1.0000
fAIMeleeHandMult	1.3000
fAIMeleeWeaponMult	2.0000
fAIMinGreetingDistance	150.0000
fAIMoveDistanceToRecalcFollowPath	300.0000
fAINPCSpeechMult	0.0500
fAIPowerAttackCreatureChance	75.0000
fAIPowerAttackFatigueBase	15.0000
fAIPowerAttackFatigueMult	-15.0000
fAIPowerAttackKnockdownBonus	15.0000
fAIPowerAttackNPCChance	20.0000
fAIPowerAttackRecoilBonus	25.0000
fAIPursueDistanceLineOfSight	2500.0000
fAIRadiusToRunDetectionExterior	
fAIRadiusToRunDetectionInterior	
fAIRangMagicSpellMult	
fAIRangedWeaponMult	5.0000
fAISocialRadiusToTriggerConversation	1800.0000
fAISocialRadiusToTriggerConversationInterior	500.0000
fAISocialchanceForConversation	100.0000
fAISocialchanceForConversationInterior	25.0000
fAISpectatorCommentTimer	20.0000
fAITrespassWarningTimer	30.0000
fAIUpdateMovementRestrictionsDistance	48.0000
fAIYieldBase	-20.0000
fAIYieldDurationBase	1.0000
fAIYieldDurationMult	3.0000
fAIYieldMult	1.0000
fAItalktoNPCtimer	60.000
fAItalktosameNPCtimer	120.000
fAbsorbBoltGrowWidth	0.0000
fAbsorbBoltSmallWidth	7.0000
fAbsorbBoltsRadius	5.0000
fAbsorbBoltsRadiusStrength	3.0000
fAbsorbCoreColorB	0.0000
fAbsorbCoreColorG	0.6400
fAbsorbCoreColorR	0.9500
fAbsorbGlowColorB	0.0000
fAbsorbGlowColorG	0.0000
fAbsorbGlowColorR	0.6250
fAbsorbMoveSpeed	-500.0000
fAbsorbSegmentLength	10.0000
fAbsorbSegmentVariance	7.0000
fAbsorbTortuosityVariance	2.0000
fActorAnimZAdjust	1.800
fActorArmorDesirabilityDamageMult	0.0000
fActorArmorDesirabilitySkillMult	10.0000
fActorLuckSkillMult	0.4000
fActorStrengthEncumbranceMult	5.0000
fActorSwimBreathBase	4.000
fActorSwimBreathDamage	0.2000 (percentage)
fActorSwimBreathMult	0.3000
fActorTeleportFadeSeconds	1.0000
fActorTurnAnimMinTime	0.3000
fActorWeaponDesirabilityDamageMult	0.5000
fActorWeaponDesirabilitySkillMult	10.0000
fAlchemyGoldMult	1.0000
fArmorRatingBase	0.3500
fArmorRatingConditionBase	0.0000
fArmorRatingConditionMult	1.0000
fArmorRatingMax	1.0000
fArmorWeightLightMaxMod	0.6
fArrowAgeMax	90.0000
fArrowBounceBlockPercentage	
fArrowBounceLinearSpeed	0.1000
fArrowBounceRotateSpeed	7.5000
fArrowBowTimerBase	0.2500
fArrowBowTimerMult	0.4000
fArrowFOVTimeChange	0.2500
fArrowFOVTimeStart	2.7500
fArrowFOVZoom	30.0000
fArrowFakeMass	0.2500
fArrowGravityBase	0.3000
fArrowGravityMin	0.0500
fArrowGravityMult	0.0020
fArrowMaxDistance	2000.0000
fArrowOptimalDistance	1000.0000
fArrowSpeedMult	1500.0000
fArrowWeakGravity	1.7500
fArrowWeakSpeed	0.0100
fAttributeClassPrimaryBonus	5.0000
fAttributeClassSecondaryBonus	5.0000
fAutoDoorActivateDistance	150.0000
fBarterBuyBase	300.0000
fBarterBuyMult	9.9000
fBarterDispBase	1.5000
fBarterDispositionMod	
fBarterHaggleBase	0.5500
fBarterHaggleCurve	1.0000
fBarterHaggleDispMult	0.5000
fBarterHaggleMax	40.0000
fBarterSellBase	-20.0000
fBarterSellMult	5.0000
fBlinkDelayMax	4.0000
fBlinkDelayMin	1.500
fBlinkDownTime	0.2000
fBlinkUpTime	0.1700
fBlockAmountHandToHandMult	0.2500
fBlockAmountWeaponMult	0.5000
fBlockMax	0.7500
fBlockScoreNoShieldMult	0.5000
fBlockSkillBase	0.0000
fBlockSkillMult	1.0000
fBowHoldTimer	
fBribeBase	
fBribeCostCurve	
fBribeCurve	
fBribeMult	
fBribeNPCLevelMult	
fBribeScale	
fBribeSpeechcraftMult	
fBuoyancyCloth	
fBuoyancyDirt	
fBuoyancyGlass	
fBuoyancyGrass	
fBuoyancyMetal	
fBuoyancyMultBody	
fBuoyancyMultExtremity	
fBuoyancyOrganic	
fBuoyancySkin	
fBuoyancyStone	
fBuoyancyWater	
fBuoyancyWood	
fChameleonMaxRefraction	1.0000
fChameleonMinRefraction	0.0100
fCharacterControllerMultipleStepSpeed	
fChase3rdPersonVanityXYMult	
fChase3rdPersonXYMult	
fChase3rdPersonZUnitsPerSecond	300.0000
fCheckDeadBodyTimer	
fCheckPositionFallDistance	
fClothingArmorBase	0.0000
fClothingArmorScale	0.2500
fClothingBase	0.0000
fClothingClassScale	3.0000
fClothingJewelryBase	5.0000
fClothingJewelryScale	0.1000
fCombatAdvanceNormalAttackChance	
fCombatBetweenAdvanceTimer	
fCombatBuffMaxTimer	
fCombatBuffStandoffTimer	
fCombatCollectAlliesTimer	
fCombatDamageScale	
fCombatDistance	
fCombatDistanceMin	
fCombatForwardAttackChance	
fCombatGiantCreatureReachMult	
fCombatHitConeAngle	
fCombatInTheWayTimer	
fCombatLineOfSightTimer	
fCombatMaxHoldScore	
fCombatMinEngageDistance	
fCombatMonitorBuffsTimer	
fCombatRangedStandoffTimer	
fCombatRelativeDamageMod	
fCombatRoundAmount	
fCombatSoundArmorPct	
fCombatSoundFleshPct	
fCombatSoundWeaponPct	
fCombatSpeakAttackChance	0.0800
fCombatSpeakHitChance	0.2000
fCombatSpeakHitThreshold	
fCombatSpeakPowerAttackChance	1.0000
fCombatSpeakTauntChance	
fCombatStaffTimer	
fCombatStepAdvanceDistance	
fCombatVulnerabilityMod	
fCreatureCalcCombat	
fCreatureCalcDamage	1.0000
fCreatureCalcMagic	
fCreatureCalcStealth	
fCrimeAlarmRespMult	
fCrimeDispAttack	-10.000
fCrimeDispMurder	-50.000
fCrimeDispPersonal	2.000
fCrimeDispPickpocket	-25.000
fCrimeDispSteal	-0.500
fCrimeDispTresspass	-20.000
fCrimeGoldSteal	0.5000
fCrimeSoundBase	
fCrimeSoundMult	
fDamagePowerAttackBackBonus	2.5000
fDamagePowerAttackBonus	2.5000
fDamagePowerAttackForwardBonus	2.5000
fDamagePowerAttackSideBonus	2.5000
fDamagePowerAttackStandBonus	3.0000
fDamageSkillBase	0.2000
fDamageSkillMult	1.5000
fDamageSneakAttackMult	
fDamageStrengthBase	0.7500
fDamageStrengthMult	0.5000
fDamageToArmorPercentage	9.0000
fDamageToWeaponPercentage	0.0600
fDamageWeaponConditionBase	0.5000
fDamageWeaponConditionMult	0.500
fDamageWeaponMult	0.5000
fDaytimeColorExtension	
fDeathForceDamageMax	
fDeathForceDamageMin	
fDeathForceForceMax	85.0000
fDeathForceForceMin	35.0000
fDeathSoundMaxDistance	
fDebricMinExtent	
fDebrisMaxVelocity	
fDefaultNoticeTextDisplayTime	
fDemandBase	
fDemandMult	
fDetectionActionTimer	
fDetectionCommentTimer	
fDetectionNightEyeBonus	3.0000
fDetectionSneakLightMod	-5.0000
fDetectionTimerSetting	0.3000
fDifficultyDamageMultiplier	5.0000
fDifficultyDefaultValue	0.0000
fDifficultyMaxValue	1.0000
fDifficultyMinValue	-1.0000
fDispActorBountyBase	
fDispActorBountyMult	
fDispActorInfamyBase	
fDispActorInfamyMult	
fDispActorPerBase	
fDispActorPerMult	
fDispInfamyMax	
fDispTargetBountyMult	
fDispTargetDiseaseBase	
fDispTargetFactionMult	
fDispTargetFactionRankBase	
fDispTargetFactionRankMult	
fDispTargetFameMult	
fDispTargetInfamyMult	
fDispTargetPerBase	
fDispTargetPerMult	
fDispTargetRaceMult	
fDispTargetWeaponBase	
fDispositionReduction	
fDistanceExteriorReactCombat	600.0000
fDistanceInteriorReactCombat	300.0000
fDistanceProjectileExplosionDetection	
fDistancetoPlayerforConversations	
fDyingTimer	
fEnchantCommonLimit	40.0000
fEnchantEffectPointsMult	
fEnchantGrandLimit	85.0000
fEnchantGreaterLimit	60.0000
fEnchantLesserLimit	25.0000
fEnchantPettyLimit	15.0000
fEnchantmentGoldMult	10.0000
fEnchantmentPointsMult	0.4000
fEnemyHealthBarTimer	2.5000
fEssentialDeathTime	10.0000
fEssentialHealthPercentReGain	
fExpressionChangePerSex	
fExpressionStrengthAdd	
fFadeToBlackFadeSeconds	
fFatigueAttackWeaponBase	7.0
fFatigueAttackWeaponMult	0.1
fFatigueBase	1.0
fFatigueBlockBase	0.0
fFatigueBlockMult	1.0
fFatigueBlockSkillBase	20.0
fFatigueBlockSkillMult	0.0
fFatigueCastBase	1.0
fFatigueCastMult	0.0
fFatigueJumpBase	30.0
fFatigueJumpMult	0.0
fFatigueMult	0.5
fFatigueReturnBase	10.0
fFatigueReturnMult	0.0
fFatigueRunBase	8.0
fFatigueRunMult	0.0
fFightAbleToDetectTimer	
fFightAggrBase	
fFightAggrMult	
fFightDispMult	
fFightDistanceBase	
fFightDistanceMult	
fFightFriendDispBase	
fFightFriendDispMult	
fFirstPersonCameraMult	
fFirstPersonHandFollowMult	
fFirstPersonScaleSeconds	
fFleeDistanceExterior	2000.0000
fFleeDistanceInterior	300.0000
fFleeIsSafeTimer	
fFriendHitTimer	
fFurnitureMarker01DeltaX	
fFurnitureMarker01DeltaY	
fFurnitureMarker01DeltaZ	
fFurnitureMarker01HeadingDelta	
fFurnitureMarker02DeltaX	
fFurnitureMarker02DeltaY	
fFurnitureMarker02DeltaZ	
fFurnitureMarker02HeadingDelta	
fFurnitureMarker03DeltaX	
fFurnitureMarker03DeltaY	
fFurnitureMarker03DeltaZ	
fFurnitureMarker03HeadingDelta	
fFurnitureMarker04DeltaX	
fFurnitureMarker04DeltaY	
fFurnitureMarker04DeltaZ	
fFurnitureMarker04HeadingDelta	
fFurnitureMarker05DeltaX	
fFurnitureMarker05DeltaY	
fFurnitureMarker05DeltaZ	
fFurnitureMarker05HeadingDelta	
fFurnitureMarker06DeltaX	
fFurnitureMarker06DeltaY	
fFurnitureMarker06DeltaZ	
fFurnitureMarker06HeadingDelta	
fFurnitureMarker07DeltaX	
fFurnitureMarker07DeltaY	
fFurnitureMarker07DeltaZ	
fFurnitureMarker07HeadingDelta	
fFurnitureMarker08DeltaX	
fFurnitureMarker08DeltaY	
fFurnitureMarker08DeltaZ	
fFurnitureMarker08HeadingDelta	
fFurnitureMarker09DeltaX	
fFurnitureMarker09DeltaY	
fFurnitureMarker09DeltaZ	
fFurnitureMarker09HeadingDelta	
fFurnitureMarker10DeltaX	
fFurnitureMarker10DeltaY	
fFurnitureMarker10DeltaZ	
fFurnitureMarker10HeadingDelta	
fFurnitureMarker11DeltaX	
fFurnitureMarker11DeltaY	
fFurnitureMarker11DeltaZ	
fFurnitureMarker11HeadingDelta	
fFurnitureMarker12DeltaX	
fFurnitureMarker12DeltaY	
fFurnitureMarker12DeltaZ	
fFurnitureMarker12HeadingDelta	
fFurnitureMarker13DeltaX	
fFurnitureMarker13DeltaY	
fFurnitureMarker13DeltaZ	
fFurnitureMarker13HeadingDelta	
fFurnitureMarker14DeltaX	
fFurnitureMarker14DeltaY	
fFurnitureMarker14DeltaZ	
fFurnitureMarker14HeadingDelta	
fFurnitureMarker15DeltaX	
fFurnitureMarker15DeltaY	
fFurnitureMarker15DeltaZ	
fFurnitureMarker15HeadingDelta	
fFurnitureMarker16DeltaX	
fFurnitureMarker16DeltaY	
fFurnitureMarker16DeltaZ	
fFurnitureMarker16HeadingDelta	
fFurnitureMarker17DeltaX	
fFurnitureMarker17DeltaY	
fFurnitureMarker17DeltaZ	
fFurnitureMarker17HeadingDelta	
fFurnitureMarker18DeltaX	
fFurnitureMarker18DeltaY	
fFurnitureMarker18DeltaZ	
fFurnitureMarker18HeadingDelta	
fFurnitureMarker19DeltaX	
fFurnitureMarker19DeltaY	
fFurnitureMarker19DeltaZ	
fFurnitureMarker19HeadingDelta	
fFurnitureMarker20DeltaX	
fFurnitureMarker20DeltaY	
fFurnitureMarker20DeltaZ	
fFurnitureMarker20HeadingDelta	
fGrabPower	2.0000
fHandDamageSkillBase	0.0
fHandDamageSkillMult	1.0
fHandDamageStrengthBase	0.0
fHandDamageStrengthMult	0.75
fHandFatigueDamageBase	1.0
fHandFatigueDamageMult	0.5
fHandHealthMax	15.0
fHandHealthMin	1.0
fHandReachMult	0.6
fHostileActorExteriorDistance	3000.0000
fHostileActorInteriorDistance	2000.0000
fIdleChatterCommentTimer	
fImpactShaderMaxDistance	
fImpactShaderMaxMagnitude	
fImpactShaderMinMagnitude	
fInfamyBountyMod	
fInventoryDropTimer	
fItemPointsMult	
fJumpDoubleMult	0.0000
fJumpFallRiderMult	0.0000
fJumpFallSkillBase	1.2500
fJumpFallSkillMult	-0.0100
fJumpFallTimeBase	0.0000
fJumpFallTimeMin	0.2000
fJumpFallTimeMult	80.0000
fJumpFallVelocityMin	600.0000
fJumpHeightMax	164.0000
fJumpHeightMin	64.0000
fJumpMoveBase	0.0000
fJumpMoveMult	0.3000
fKnockbackAgilBase	1.0000
fKnockbackAgilMult	-0.008
fKnockbackDamageBase	50
fKnockbackDamageMult	10
fKnockbackForceMax	512.0000
fKnockbackTime	1.0000
fKnockdownAgilBase	
fKnockdownAgilMult	
fKnockdownChance	The chance to stagger the target is further modified by the damage of the attack and the agility of the victim.
fKnockdownDamageBase	
fKnockdownDamageMult	
fLeafRockAmountSwayInfluence	
fLeafRockSpeedSwayInfluence	
fLeafRockTimeScale	
fLeafRustleAmountSwayInfluence	
fLeafRustleSpeedSwayInfluence	
fLeafRustleTimeScale	
fLeveledLockMult	
fLockLevelBase	
fLockLevelMult	
fLockPickAutoBase	45.0000
fLockPickAutoDifficulty	
fLockPickAutoOffset	
fLockPickBreakBase	
fLockPickBreakMult	
fLockPickQualityBase	
fLockPickQualityMult	
fLockSkillBase	
fLockSkillMult	
fLockTrapGoOffBase	
fLockTrapGoOffMult	
fLowActorSpeedBoost	
fLowLevelNPCBaseHealthMult	0.400
fMagicAbsorbDistanceReachMult	
fMagicAreaBaseCostMult	0.15
fMagicAreaScale	
fMagicAreaScaleMax	
fMagicAreaScaleMin	
fMagicArmorPenaltyMax	0.300
fMagicArmorPenaltyMin	0.05
fMagicBallMaximumDistance	2000.0000
fMagicBallOptimalDistance	1000.0000
fMagicBoltDuration	
fMagicBoltMaximumDistance	2000.0000
fMagicBoltOptimalDistance	1000.0000
fMagicBoltSegmentLength	
fMagicCEEnchantMagOffset	5.000
fMagicCasterSkillCostBase	0.2000
fMagicCasterSkillCostMult	1.2000
fMagicCloudAreaMin	
fMagicCloudDurationMin	
fMagicCloudFindTargetTime	
fMagicCloudLifeScale	
fMagicCloudSizeScale	
fMagicCloudSlowdownRate	
fMagicCloudSpeedBase	
fMagicCloudSpeedScale	
fMagicCostScale	1.280
fMagicDefaultCEBarterFactor	1.000
fMagicDefaultCEEnchantFactor	1.000
fMagicDefaultTouchDistance	
fMagicDiseaseTransferBase	0.000
fMagicDiseaseTransferMult	0.250
fMagicDispelMagnitudeMult	
fMagicDurMagBaseCostMult	0.100
fMagicEnchantmentChargeBase	
fMagicEnchantmentChargeMult	
fMagicEnchantmentDrainBase	
fMagicEnchantmentDrainMult	
fMagicExplosionAgilityMult	
fMagicExplosionClutterMult	
fMagicExplosionIncorporealMult	
fMagicExplosionIncorporealTime	
fMagicExplosionPowerBase	
fMagicExplosionPowerMax	100.0000
fMagicExplosionPowerMin	0.0000
fMagicExplosionPowerMult	0.4000
fMagicFatigueDrainBase	1.0000
fMagicFatigueDrainMult	0.0000
fMagicFogMaximumDistance	2000.0000
fMagicFogOptimalDistance	1000.0000
fMagicLevelMagnitudeMult	0.250
fMagicLightForwardOffset	22.000
fMagicLightHeightOffset	-96.000
fMagicLightRadiusBase	
fMagicNightEyeAmbient	0.7500
fMagicPlayerMinimumInvisibility	
fMagicProjectileBaseSpeed	1000.000
fMagicProjectileMaxDistance	10000.000
fMagicRangeTargetCostMult	1.5
fMagicResistActorSkillBase	
fMagicResistActorSkillMult	
fMagicResistTargetWillpowerBase	
fMagicResistTargetWillpowerMult	
fMagicSpellLevelApprenticeMin	25.5000
fMagicSpellLevelCostBase	
fMagicSpellLevelCostMult	
fMagicSpellLevelExpertMin	149.5000
fMagicSpellLevelJourneymanMin	62.5000
fMagicSpellLevelMasterMin	399.5000
fMagicSprayMaximumDistance	1000.0000
fMagicSprayOptimalDistance	500.0000
fMagicSunDamageBaseDamage	
fMagicSunDamageMinWeather	
fMagicSunDamagePainInitialDelay	
fMagicSunDamagePainTimer	
fMagicSunDamageScreenGlowMult	
fMagicSunDamageScreenGlowRateDown	
fMagicSunDamageScreenGlowRateUp	
fMagicSunDamageSunHiddenScale	0.200
fMagicSunDamageWaterScale	0.200
fMagicTelekinesiDistanceMult	
fMagicTelekinesisComplexMaxForce	
fMagicTelekinesisComplexObjectDamping	
fMagicTelekinesisComplexSpringDamping	
fMagicTelekinesisComplexSpringElasticity	
fMagicTelekinesisDistanceMin	
fMagicTelekinesisLiftPowerMult	
fMagicTelekinesisMaxForce	
fMagicTelekinesisMoveAccelerate	
fMagicTelekinesisMoveBase	
fMagicTelekinesisMoveMax	
fMagicTelekinesisObjectDamping	
fMagicTelekinesisSpringDamping	
fMagicTelekinesisSpringElasticity	
fMagicTelekinesisThrow	
fMagicTrackingLimit	
fMagicTrackingLimitComplex	
fMagicTrackingMultBall	
fMagicTrackingMultBolt	
fMagicTrackingMultFog	
fMagicUnitsPerFoot	Units are discussed in more detail here: http://cs.elderscrolls.com/index.php?title=Oblivion_Units
fMagickaReturnBase	0.7500
fMagickaReturnMult	0.020
fMarksmanFatigueBurnPerSecond	15.0
fMarksmanFatigueBurnPerShot	5.0
fMasserAngleFadeEnd	
fMasserAngleFadeStart	
fMasserAngleShadowEarlyFade	
fMasserSpeed	
fMasserZOffset	
fMaxArmorRating	85.0000
fMaximumWind	
fMinDistanceUseHorse	10000.0000
fMountedMaxLookingDown	
fMoveCharWalkMax	130.0
fMoveCharWalkMin	90.0
fMoveCreatureWalkMax	300.0
fMoveCreatureWalkMin	5.0
fMoveEncumEffect	0.4
fMoveEncumEffectNoWea	0.3
fMoveMaxFlySpeed	300.0
fMoveMinFlySpeed	5.0
fMoveNoWeaponMult	1.1
fMoveRunAthleticsMult	1.0
fMoveRunMult	3.0
fMoveSneakMult	0.6
fMoveSwimRunAthleticsMult	0.1
fMoveSwimRunBase	0.5
fMoveSwimWalkAthleticsMult	0.02
fMoveSwimWalkBase	0.5
fMoveWeightMax	150.0
fMoveWeightMin	0.0
fNPCAttributeHealthMult	0.500
fNPCBaseMagickaMult	1.500
fNPCGeneticVariation	
fNoticeTextTimePerCharacter	
fObjectHitWeaponReach	150.0000
fObjectWeightPickupDetectionMult	
fPCBaseHealthMult	2
fPCBaseMagickaMult	1.0000
fPainDelay	
fPathAvoidanceCreatureIntLimit	
fPathAvoidanceObstacleCheckTimeLimit	
fPathAvoidanceTimeOut	
fPathAvoidanceWaitTimeLimit	
fPathImpassableDoorPenalty	
fPathInvalidMovementTypePenalty	
fPathMinimalUseDoorPenalty	
fPathMustLockpickPenalty	
fPathNPCWadingPenalty	
fPathNonFishSwimmingPenalty	
fPathPointFailureTimeLimit	
fPathPointForceAngleSnapDistance	
fPathPointMaxAngleDeltaTurnSpeedScalar	
fPathPointReachDistance	
fPathPointReachDistanceError	
fPathPointStartCheckDistance	
fPathPointTurnDistanceExterior	
fPathPointTurnDistanceInterior	
fPathPointTurningSpeed	
fPathPointWalkTime	
fPathPointZDistanceAllowance	
fPathPreferredPointBonus	
fPathSpaceExitPenalty	
fPathWaterExitPenalty	
fPerkAthleticsApprenticeFatigueMult	0.7500
fPerkAthleticsExpertFatigueMult	0.2500
fPerkAthleticsJouneymanFatigueMult	
fPerkAthleticsMasterFatigueMult	0.0000
fPerkAthleticsNoviceFatigueMult	1.0000
fPerkHeavyArmorExpertSpeedMult	0.5
fPerkHeavyArmorJourneymanDamageMult	
fPerkHeavyArmorMasterSpeedMult	0.0
fPerkHeavyArmorNoviceDamageMult	
fPerkHeavyArmorSinkGravityMult	15.0
fPerkJumpFatigueExpertMult	0.5
fPerkLightArmorExpertSpeedMult	0.0
fPerkLightArmorJourneymanDamageMult	
fPerkLightArmorMasterRatingMult	
fPerkLightArmorNoviceDamageMult	
fPerkSneakAttackMarksmanApprenticeMult	3.0000
fPerkSneakAttackMarksmanExpertMult	3.0000
fPerkSneakAttackMarksmanJourneymanMult	3.0000
fPerkSneakAttackMarksmanMasterMult	3.0000
fPerkSneakAttackMarksmanNoviceMult	2.0000
fPerkSneakAttackMeleeApprenticeMult	6.0000
fPerkSneakAttackMeleeExpertMult	6.0000
fPerkSneakAttackMeleeJourneymanMult	6.0000
fPerkSneakAttackMeleeMasterMult	6.0000
fPerkSneakAttackMeleeNoviceMult	4.0000
fPersAdmireAggr	
fPersAdmireConf	
fPersAdmireEner	
fPersAdmireIntel	
fPersAdmirePers	
fPersAdmireResp	
fPersAdmireStre	
fPersAdmireWillp	
fPersBoastAggr	
fPersBoastConf	
fPersBoastEner	
fPersBoastIntel	
fPersBoastPers	
fPersBoastResp	
fPersBoastStre	
fPersBoastWillp	
fPersBullyAggr	
fPersBullyConf	
fPersBullyEner	
fPersBullyIntel	
fPersBullyPers	
fPersBullyResp	
fPersBullyStre	
fPersBullyWillp	
fPersJokeAggr	
fPersJokeConf	
fPersJokeEner	
fPersJokeIntel	
fPersJokePers	
fPersJokeResp	
fPersJokeStre	
fPersJokeWillp	
fPersuasionAccuracyMaxDisposition	
fPersuasionAccuracyMaxSelect	
fPersuasionAccuracyMinDisposition	
fPersuasionAccuracyMinSelect	
fPersuasionBaseValueMaxDisposition	
fPersuasionBaseValueMaxSelect	
fPersuasionBaseValueMinDisposition	
fPersuasionBaseValueMinSelect	
fPersuasionBaseValueShape	
fPersuasionCurve	
fPersuasionMaxDisposition	
fPersuasionMaxInput	
fPersuasionMaxSelect	
fPersuasionMinDisposition	
fPersuasionMinInput	
fPersuasionMinPercentCircle	
fPersuasionMinSelect	
fPersuasionMod	
fPersuasionReactionDislike	
fPersuasionReactionHate	
fPersuasionReactionHatePerk	
fPersuasionReactionLike	
fPersuasionReactionLove	
fPersuasionShape	
fPickLevelBase	
fPickLevelMult	
fPickNumBase	
fPickNumMult	
fPickPocketActorSkillBase	
fPickPocketActorSkillMult	
fPickPocketAmountBase	
fPickPocketAmountMult	
fPickPocketMaxChance	85.0000
fPickPocketMinChance	5.0000
fPickPocketTargetSkillBase	
fPickPocketTargetSkillMult	
fPickSpring1	
fPickSpring2	
fPickSpring3	
fPickSpring4	
fPickSpring5	
fPickUpWeaponDelay	
fPlayerDeathReloadTime	4.0000
fPlayerDropDistance	100.0000
fPlayerTeleportFadeSeconds	
fPotionGoldValueMult	0.4500
fPotionMortPestleMult	0.250
fPotionT1AleDurMult	-0.0200
fPotionT1AleMagMult	-0.0200
fPotionT1CalDurMult	0.0100
fPotionT1CalMagMult	0.0035
fPotionT1MagMult	2.500
fPotionT1RetDurMult	0.0100
fPotionT1RetMagMult	0.0050
fPotionT2AleDurMult	-0.0200
fPotionT2CalDurMult	0.0025
fPotionT2RetDurMult	0.0100
fPotionT3AleMagMult	-0.0200
fPotionT3CalMagMult	0.0030
fPotionT3RetMagMult	0.0050
fPowerAttackDelay	0.3000
fPowerAttackFatiguePenalty	5.0
fProjectileCollisionImpulseScale	
fProjectileKnockMinMass	
fProjectileKnockMultBiped	
fProjectileKnockMultClutter	
fProjectileKnockMultProp	
fProjectileKnockMultTrap	
fProjectileMaxDistance	
fQuickKeyDownTimer	
fRaceGeneticVariation	
fRandomDoorDistance	
fReEquipArmorTime	
fRechargeGoldMult	
fReflectedAbsorbChanceReduction	
fRegionGenNoiseFactor	
fRegionGenTexGenMatch	
fRegionGenTexGenNotMatch	
fRegionGenTexPlacedMatch	
fRegionGenTexPlacedNotMatch	
fRegionGenTreeSinkPower	
fRegionObjectDensityPower	
fRemoteCombatMissedAttack	
fRemoveExcessiveComplexDeadTime	2.500
fRemoveExcessiveDeadTime	10.0000
fRepairArmorerBase	0
fRepairArmorerMult	1.0
fRepairBreakApprenticeMult	
fRepairCostMult	0.9000
fRepairSkillBreakBase	30.0000
fRepairSkillBreakMult	-0.2000
fRepairStrengthMult	0.1
fRoadPointReachDistance	
fRumbleBlockStrength	
fRumbleBlockTime	
fRumbleHitBlockedStrength	
fRumbleHitBlockedTime	
fRumbleHitStrength	
fRumbleHitTime	
fRumblePainStrength	
fRumblePainTime	
fRumbleStruckStrength	
fRumbleStruckTime	
fScrollCostMult	
fSearchPackageDistanceToTarget	
fSearchPackageTimer	
fSecondsBetweenWindowUpdate	
fSecundaAngleFadeEnd	
fSecundaAngleFadeStart	
fSecundaAngleShadowEarlyFade	
fSecundaSpeed	
fSecundaZOffset	
fSeenDataUpdateRadius	
fShaderShadowUpdateDistance	
fShockBoltGrowWidth	
fShockBoltSmallWidth	
fShockBoltsLength	
fShockBoltsRadius	48
fShockBoltsRadiusStrength	
fShockBranchBoltsRadius	
fShockBranchBoltsRadiusStrength	
fShockBranchLifetime	
fShockBranchSegmentLength	
fShockBranchSegmentVariance	
fShockCastVOffset	-5
fShockCoreColorB	
fShockCoreColorG	
fShockCoreColorR	
fShockGlowColorB	
fShockGlowColorG	
fShockGlowColorR	
fShockSegmentLength	
fShockSegmentVariance	
fShockSubSegmentVariance	
fSittingMaxLookingDown	
fSkillUseExp	1.5000
fSkillUseFactor	0.3500
fSkillUseMajorMult	0.750
fSkillUseMinorMult	1.2500
fSkillUseSpecMult	0.7500
fSneakBaseValue	-25.0000
fSneakBootWeightBase	14.0000
fSneakBootWeightMult	1.0000
fSneakExteriorDistanceMult	2.0000
fSneakLightMult	1.4000
fSneakLostMin	-20.0000
fSneakMaxDistance	1500.0000
fSneakNoticedMin	-20.0000
fSneakRunningMult	1.3000
fSneakSeenMin	0.0000
fSneakSkillMult	0.5000
fSneakSleepBonus	-10.0000
fSneakSoundLosMult	1.0000
fSneakSoundsMult	1.6
fSneakSwimmingLightMult	0.5000
fSneakTargetAttackBonus	100.0000
fSneakTargetInCombatBonus	25.0000
fSneakUnseenMin	0.0000
fSortActorDistanceListTimer	
fSpeechCraftBase	
fSpeechCraftMult	
fSpeechDelay	
fSpellCastingDetectionHitActorMod	
fSpellCastingDetectionMod	
fSpellmakingGoldMult	3.0000
fSplashScale1	
fSplashScale2	
fSplashScale3	
fSplashSoundHeavy	
fSplashSoundLight	
fSplashSoundMedium	
fSplashSoundOutMult	
fSplashSoundTimer	
fSplashSoundVelocityMult	
fStarsRotateDays	4.0000
fStarsRotateXAxis	0.0000
fStarsRotateYAxis	0.000
fStarsRotateZAxis	1.000
fStatsHealthLevelMult	0.1
fStatsHealthStartMult	
fSubSegmentVariance	
fSubmergedAngularDamping	
fSubmergedLODDistance	
fSubmergedLinearDampingH	
fSubmergedLinearDampingV	
fSubmergedMaxSpeed	2.0
fSubmergedMaxWaterDistance	
fSunAlphaTransTime	
fSunMinimumGlareScale	
fSunReduceGlareSpeed	
fSunXExtreme	
fSunYExtreme	
fSunZExtreme	
fTargetSearchRadius	
fTorchEvaluationTimer	
fTorchLightLevelInterior	
fTorchLightLevelMorning	
fTorchLightLevelNight	
fTrackDeadZoneXY	
fTrackDeadZoneZ	
fTrackEyeXY	
fTrackEyeZ	
fTrackFudgeXY	
fTrackFudgeZ	
fTrackJustAquiredDuration	
fTrackMaxZ	
fTrackMinZ	
fTrackSpeed	
fTrackXY	
fTrainingCostMult	10.0000
fTreeFarDistanceBase	8192.000000
fTreeNearDistanceBase	512.000000
fTreeSizeConversion	
fTreeTrunkToFoliageMultiplier	
fTreeWindVariance	
fUnderwaterFullDepth	
fUpdateInterval	
fValueofItemForNoOwnership	
fVanityModeAutoDelay	
fVanityModeAutoXSpeed	
fVanityModeAutoYDegrees	
fVanityModeAutoYSpeed	
fVanityModeDelay	0.5000
fVanityModeForceDefault	
fVanityModeWheelDeadMin	
fVanityModeWheelDefault	
fVanityModeWheelMax	600.0000
fVanityModeWheelMin	30.000
fVanityModeWheelMult	0.1000
fVanityModeXMult	30.0000
fVanityModeYMult	10
fWeaponClutterKnockBipedScale	
fWeaponClutterKnockMaxWeaponMass	
fWeaponClutterKnockMinClutterMass	
fWeaponClutterKnockMult	
fWeatherCloudSpeedMax	
fWeatherFlashAmbient	
fWeatherFlashDirectional	
fWeatherFlashDuration	
fWeatherTransAccel	
fWeatherTransMax	
fWeatherTransMin	
fWortStrMult	
fWortalchmult	1.0000
fWortcraftChanceIntDenom	
fWortcraftChanceLuckDenom	
fWortcraftFatigueMag	5.0000
fWortcraftStrChanceDenom	
fWortcraftStrCostDenom	
iAICombatMaxAllySummonCount	
iAICombatMinDetection	-50
iAICombatRestoreFatiguePercentage	
iAICombatRestoreHealthPercentage	
iAICombatRestoreMagickaPercentage	
iAIDefaultAcrobaticsDodgeChance	
iAIDefaultAttackChance	
iAIDefaultBlockChance	
iAIDefaultDoNotAcquire	
iAIDefaultDodgeChance	
iAIDefaultFleeDisabled	
iAIDefaultIgnoreAlliesInArea	
iAIDefaultLeftRightChance	
iAIDefaultMeleeAlertAllowed	0
iAIDefaultPowerAttackBackwardChance	20
iAIDefaultPowerAttackChance	
iAIDefaultPowerAttackForwardChance	
iAIDefaultPowerAttackLeftChance	
iAIDefaultPowerAttackNormalChance	
iAIDefaultPowerAttackRightChance	
iAIDefaultPrefersRangedAttacks	
iAIDefaultRejectYield	
iAIDefaultRushingAttackPercentChance	
iAIDefaultYieldEnabled	
iAIDistanceRadiusMinLocation	
iAIFleeMaxHitCount	
iAIFriendlyHitMinDisposition	
iAINPCRacePowerChance	5
iAINumberActorsComplexScene	
iAIYieldMaxHitCount	
iAbsorbNumBolts	
iActivatePickLength	150
iActorKeepTurnDegree	
iActorLuckSkillBase	-20
iActorTurnDegree	
iAimingNumIterations	
iAlertAgressionMin	
iAllowAlchemyDuringCombat	0
iAllowRechargeDuringCombat	1
iAllowRepairDuringCombat	0
iAllyHitAllowed	5
iArmorBaseSkill	
iArmorDamageBootsChance	10
iArmorDamageCuirassChance	25
iArmorDamageGauntletsChance	10
iArmorDamageGreavesChance	15
iArmorDamageHelmChance	10
iArmorDamageShieldChance	30
iArmorWeightBoots	
iArmorWeightCuirass	
iArmorWeightGauntlets	
iArmorWeightGreaves	
iArmorWeightHelmet	
iArmorWeightShield	
iArrowInventoryChance	50
iArrowMaxRefCount	15
iBarterDispositionPenalty	
iBoneLODDistMult	
iBribeAmountMax	
iCollFreq	
iCombatCastDrainMinimumValue	
iCombatHighPriorityModifier	
iCrimeAlarmRecDistance	4000
iCrimeDaysInPrisonMod	100
iCrimeGoldAttack	40
iCrimeGoldAttackMin	
iCrimeGoldJailBreak	50
iCrimeGoldMinValue	
iCrimeGoldMurder	1000
iCrimeGoldPickpocket	25
iCrimeGoldStealHorse	250
iCrimeGoldTresspass	
iCurrentTargetBonus	
iDeathDropWeaponChance	100
iDispBountyMax	
iDispFameMax	
iDistancetoAttackedTarget	
iFriendHitAllowed	3
iHairColor00	
iHairColor01	
iHairColor02	
iHairColor03	
iHairColor04	
iHairColor05	
iHairColor06	
iHairColor07	
iHairColor08	
iHairColor09	
iHairColor10	
iHairColor11	
iHairColor12	
iHairColor13	
iHairColor14	
iHairColor15	
iHighDamp	
iHighResponsibility	
iHorseTurnDegreesPerSecond	
iHorseTurnDegreesRampUpPerSecond	
iHoursToRespawnCell	72
iInventoryAskQuantityAt	3
iInventoryMenuIdleDelay	
iLevCreaLevelDifferenceMax	For example:
iLevItemLevelDifferenceMax	For example:
iLevelUp01Mult	
iLevelUp02Mult	
iLevelUp03Mult	
iLevelUp04Mult	
iLevelUp05Mult	
iLevelUp06Mult	
iLevelUp07Mult	
iLevelUp08Mult	
iLevelUp09Mult	
iLevelUp10Mult	
iLevelUpSkillCount	10
iLockLevelMaxAverage	40
iLockLevelMaxEasy	20
iLockLevelMaxHard	80
iLockLevelMaxVeryEasy	7
iLockLevelMaxVeryHard	99
iLowDamp	
iLowLevelNPCMaxLevel	4
iLowResponsibilityLevel	
iMagicLightMaxCount	
iMagicMaxPotionsApprentice	4
iMagicMaxPotionsExpert	4
iMagicMaxPotionsJourneyman	4
iMagicMaxPotionsMaster	4
iMagicMaxPotionsNovice	4
iMagicMaxSummonedCreatureTypes	
iMagnitudeLevelAffectsAll	25
iMapMarkerRevealDistance	1800
iMapMarkerVisibleDistance	12000
iMarksmanFatigueBurnPerSecondSkill	20
iMasserSize	
iMaxArrowsInQuiver	20
iMaxPlayerSummonedCreatures	1
iMediumResponsibilityLevel	
iMerchantRespawnDay1	0
iMerchantRespawnDay2	3
iNumberActorsAllowedToFollowPlayer	6
iNumberActorsGoThroughLoadDoorInCombat	
iNumberActorsInCombatPlayer	10
iNumberGuardsCrimeResponse	4
iPCStartSpellSkillLevel	
iPerkAttackDisarmChance	5
iPerkBlockDisarmChance	5
iPerkBlockStaggerChance	25
iPerkExtraBarterGoldMaster	500
iPerkHandToHandBlockRecoilChance	25
iPerkHeavyArmorSinkSum	
iPerkHeavyarmorJumpSum	
iPerkLightArmorMasterMinSum	
iPerkMarksmanKnockdownChance	5
iPerkMarksmanParalyzeChance	5 (percentage)
iPersuasionAngleMax	
iPersuasionAngleMin	
iPersuasionBribeCrime	
iPersuasionBribeGold	
iPersuasionBribeRefuse	
iPersuasionBribeScale	
iPersuasionDemandDisposition	
iPersuasionDemandGold	
iPersuasionDemandRefuse	
iPersuasionDemandScale	
iPersuasionInner	
iPersuasionMaxDisp	
iPersuasionMiddle	
iPersuasionOuter	
iPersuasionPower1	
iPersuasionPower2	
iPersuasionPower3	
iQuickKeyIgnoreMillis	
iRegionGenClusterAttempts	
iRegionGenClusterPasses	
iRegionGenRandomnessType	
iRemoveExcessDeadComplexCount	3
iRemoveExcessDeadComplexTotalActorCount	
iRemoveExcessDeadCount	15
iRemoveExcessDeadTotalActorCount	
iSecundaSize	
iShockBranchNumBolts	
iShockBranchSegmentsPerBolt	
iShockDebug	
iShockNumBolts	
iShockSegmentsPerBolt	
iShockSubSegments	
iSkillApprenticeMin	25
iSkillExpertMin	75
iSkillJourneymanMin	50
iSkillMasterMin	100
iSneakSkillUseDistance	1000
iSoulLevelValueCommon	800
iSoulLevelValueGrand	1600
iSoulLevelValueGreater	1200
iSoulLevelValueLesser	300
iSoulLevelValuePetty	150
iSpeakSoundLipDistance	
iTrainingSkills	5
iUpdateGroups	
iVampirismAgeOffset	20
iWortcraftMaxEffectsApprentice	2
iWortcraftMaxEffectsExpert	4
iWortcraftMaxEffectsJourneyman	3
iWortcraftMaxEffectsMaster	4
iWortcraftMaxEffectsNovice	1
sAbortText	
sActivateCreatureCalmed	
sActivateNPCCalmed	
sAddAnEffect	
sAddIngredient	
sAddItemtoInventory	
sAddItemtoInventoryText	
sAddItemtoSpellList	
sAge	
sAgilityDescription	
sAll	
sAnimationCanNotEquipArmor	
sAnimationCanNotEquipWeapon	
sAnimationCanNotUnequip	
sAreaText	
sArmor	
sArmorWeightHeavy	
sArmorWeightLight	
sAttributeDamaged	
sAttributeDescAgility	
sAttributeDescEndurance	
sAttributeDescIntelligence	
sAttributeDescLuck	
sAttributeDescPersonality	
sAttributeDescSpeed	
sAttributeDescStrength	
sAttributeDescWillpower	
sAttributeDrained	
sAttributeIconAgility	
sAttributeIconEndurance	
sAttributeIconIntelligence	
sAttributeIconLuck	
sAttributeIconPersonality	
sAttributeIconSmallAgility	
sAttributeIconSmallEndurance	
sAttributeIconSmallIntelligence	
sAttributeIconSmallLuck	
sAttributeIconSmallPersonality	
sAttributeIconSmallSpeed	
sAttributeIconSmallStrength	
sAttributeIconSmallWillpower	
sAttributeIconSpeed	
sAttributeIconStrength	
sAttributeIconWillpower	
sAttributeNameAgility	
sAttributeNameEndurance	
sAttributeNameIntelligence	
sAttributeNameLuck	
sAttributeNamePersonality	
sAttributeNameSpeed	
sAttributeNameStrength	
sAttributeNameWillpower	
sAttributeText	
sAutoAttempt	
sAutoLoading	
sAutoSaveDisabledDueToLackOfSpace	
sAutoSaving	
sBack	
sBald	
sBeard	
sBeardcheeks	
sBeardcircle	
sBeardflushed	
sBeardgoatee	
sBeardlight	
sBeardmoustache	
sBladeOneHand	
sBladeTwoHand	
sBloodParticleDefault	
sBloodParticleExtra1	
sBloodParticleExtra2	
sBloodTextureDefault	
sBloodTextureExtra1	
sBloodTextureExtra2	
sBlue	
sBluntOneHand	
sBluntTwoHand	
sBow	
sBrow	
sBrowRidge	
sBrowRidgeInner	
sBrowRidgeOuter	
sButton	
sButtonLocked	
sBuy	
sCanNotEquipAlchemy	
sCanNotEquipQuestArrows	
sCanNotEquipRepairHammer	
sCanNotEquipSoulGem	
sCanNotEquipWornEnchantment	
sCanNotReadBood	
sCanNotSummonInWater	
sCanNotTrainAnymore	
sCanNotTrainHigher	
sCancel	
sCantChangeResolution	
sCantEquipBrokenItems	
sCantEquipGeneric	"You cannot equip this item."
sCantQuickLoad	
sCantQuickSave	
sCantRaiseAnyAttributes	
sCantRemoveWornItem	
sCantSaveNow	
sCantUnequipGeneric	
sCheekblush	
sCheekboneslow	
sCheekbonesshallow	
sCheekbonesthin	
sCheeks	
sCheeksconcave	
sCheeksround	
sChin	
sChinforward	
sChinpronounced	
sChinretracted	
sChinshallow	
sChinsmall	
sChintall	
sChinwide	
sChoose	
sClass	
sClassMenuPrompt	
sClassSpecialization	
sCloseButton	
sColor	
sCombatDescription	
sCombatImage	
sCombatName	
sComplexion	
sConfirmBirthsign1	
sConfirmBuySpell	
sConfirmChoice1	
sConfirmChoice2	
sConfirmRecharge	
sConfirmRepair	
sConfirmRepairAll	
sContinue	
sContinueLastSave	
sContinueText	
sContractedDisease	
sControlsMenuConfirmReset1	
sControlsMenuConfirmReset2	
sControlsMenuInstructions1	
sControlsMenuInstructions2	
sCorruptContentMessage	
sCreate	
sCreaturesDontYield	
sCrimeTypeAttack	
sCrimeTypeMurder	
sCrimeTypePickpocket	
sCrimeTypeSteal	
sCrimeTypeStealHorse	
sCrimeTypeTrespass	
sCurrentSoul	
sCustomClassDefaultName	
sCustomColor	
sDayFredas	
sDayLoredas	
sDayMiddas	
sDayMorndas	
sDaySundas	
sDayTirdas	
sDayTurdas	
sDefaultCellName	
sDefaultMessage	
sDeleteSaveGame	
sDeleteSuccessful	
sDerivedAttributeDescEncumbrance	
sDerivedAttributeDescFatigue	
sDerivedAttributeDescHealth	
sDerivedAttributeDescMagicka	
sDerivedAttributeIconEncumbrance	
sDerivedAttributeIconFatigue	
sDerivedAttributeIconHealth	
sDerivedAttributeIconMagicka	
sDerivedAttributeNameEncumbrance	
sDerivedAttributeNameFatigue	
sDerivedAttributeNameHealth	
sDerivedAttributeNameMagicka	
sDeviceJoystick	
sDeviceKeyboard	
sDeviceMouse	
sDeviceRemoved	
sDiscoveredText	
sDone	
sDownloads	
sDownloadsAvailable	
sDownloadsNotAvail	
sDropEquippedItemWarning	
sDropQuestItemWarning	
sDuplicateName	
sDurationText	
sEffectAlreadyAdded	
sEnchantItem	
sEnchantmentSuccess	
sEnduranceDescription	
sEnterName	
sEntryInstructions1	
sEntryInstructions2	
sEquipItemOnPlayer	
sEssentialCharacterDown	
sExitGameAffirm	
sExitGameQuestion	
sEyebrows	
sEyebrowsdark	
sEyebrowslow	
sEyebrowslower	
sEyebrowsouter	
sEyebrowsthick	
sEyebrowsuppert	
sEyebrowsvery	
sEyelidslight	
sEyelidspale	
sEyeliner	
sEyes	
sEyesTex	
sEyesTilt	
sEyesdark	
sEyesdown	
sEyeshadow	
sEyesocketsbruised	
sEyesocketsdark	
sEyessmall	
sEyestogether	
sEyeswhites	
sFace	
sFacebrow	
sFaceforehead	
sFaceheavy	
sFaceround	
sFacethin	
sFastTravelHorseatGate	"Your horse is stabled outside the city gate."
sFastTravelNoTravelHealthDamage	
sFavoredAttributes	
sFemale	
sFileNotFound	
sFilter	
sFindingContentMessage	
sFirstPersonSkeleton	
sFlorSuccessMessage	
sFloraFailureMessage	
sFor	
sForehead	
sForeheadsmall	
sForeheadtall	
sForeheadtilt	
sGender	
sGeneralFace	
sGeneralSkin	
sGetAllConfiscatedItems	
sGiveAway	
sGold	
sGotAwayWithStealing	
sGoverningAttributes	
sGreen	
sHair	
sHairColor0	
sHairColor1	
sHairColor10	
sHairColor11	
sHairColor12	
sHairColor13	
sHairColor14	
sHairColor15	
sHairColor2	
sHairColor3	
sHairColor4	
sHairColor5	
sHairColor6	
sHairColor7	
sHairColor8	
sHairColor9	
sHandToHandIcon	
sHeavyArmorNoJump	
sHeavyArmorSink	
sHigh	
sHitParticlesChain	
sHitParticlesCloth	
sHitParticlesDirt	
sHitParticlesGlass	
sHitParticlesGrass	
sHitParticlesMetal	
sHitParticlesOrganic	
sHitParticlesSkin	
sHitParticlesSnow	
sHitParticlesStone	
sHitParticlesWater	
sHitParticlesWood	
sHolidayEmperorsBirthday	
sHolidayFirstPlanting	
sHolidayHarvestsEnd	
sHolidayJestersDay	
sHolidayMerchantsFestival	
sHolidayMidYearCelebration	
sHolidayNewLifeFestival	
sHolidayNorthWindsPrayer	
sHolidayOldLifeFestival	
sHolidaySecondPlanting	
sHolidaySouthWindsPrayer	
sHolidaySunsRest	
sHolidayTalesAndTallows	
sHolidayWarriorsFestival	
sHolidayWitchesFestival	
sIgnoreText	
sImpossibleLock	
sIngredientFail	
sIntellegenceDescription	
sInvalidPickpocket	
sJaw	
sJawNeck	
sJawline	
sJawretracted	
sJawwide	
sJournalTitleActive	
sJournalTitleCompleted	
sJournalTitleCompletedDetails	
sJournalTitleCurrent	
sJoyDown	
sJoyDownLeft	
sJoyDownRight	
sJoyLeft	
sJoyRight	
sJoyUp	
sJoyUpLeft	
sJoyUpRight	
sKB0	
sKB1	
sKB2	
sKB3	
sKB4	
sKB5	
sKB6	
sKB7	
sKB8	
sKB9	
sKBA	
sKBABNTC1	
sKBABNTC2	
sKBAdd	
sKBApostrophe	
sKBApps	
sKBAt	
sKBB	
sKBBW	
sKBBack	
sKBBackslash	
sKBC	
sKBCalculator	
sKBCapital	
sKBColon	
sKBComma	
sKBD	
sKBDecimal	
sKBDelete	
sKBDivide	
sKBDown	
sKBE	
sKBEnd	
sKBEquals	
sKBEsc	
sKBF	
sKBF1	
sKBF10	
sKBF11	
sKBF12	
sKBF13	
sKBF14	
sKBF15	
sKBF2	
sKBF3	
sKBF4	
sKBF5	
sKBF6	
sKBF7	
sKBF8	
sKBF9	
sKBG	
sKBH	
sKBHome	
sKBI	
sKBInsert	
sKBJ	
sKBK	
sKBL	
sKBLBracket	
sKBLControl	
sKBLMenu	
sKBLShift	
sKBLWin	
sKBLeft	
sKBM	
sKBMail	
sKBMediaSelect	
sKBMediaStop	
sKBMinus	
sKBMultiply	
sKBMute	
sKBMyComputer	
sKBN	
sKBNext	
sKBNextTrack	
sKBNumlock	
sKBNumpad0	
sKBNumpad1	
sKBNumpad2	
sKBNumpad3	
sKBNumpad4	
sKBNumpad5	
sKBNumpad6	
sKBNumpad7	
sKBNumpad8	
sKBNumpad9	
sKBNumpadComma	
sKBNumpadEnter	
sKBNumpadEquals	
sKBO	
sKBOEM102	
sKBP	
sKBPause	
sKBPeriod	
sKBPlayPause	
sKBPower	
sKBPrevtrack	
sKBPrior	
sKBQ	
sKBR	
sKBRBracket	
sKBRControl	
sKBRMenu	
sKBRShift	
sKBRWin	
sKBReturn	
sKBRight	
sKBS	
sKBScroll	
sKBSemicolon	
sKBSlash	
sKBSleep	
sKBSpace	
sKBStop	
sKBSubtract	
sKBSysRq	
sKBT	
sKBTab	
sKBTilde	
sKBU	
sKBUnderline	
sKBUnlabeled	
sKBUp	
sKBV	
sKBVolumeDown	
sKBVolumeup	
sKBWake	
sKBWebBack	
sKBWebFavorites	
sKBWebForward	
sKBWebHome	
sKBWebRefresh	
sKBWebSearch	
sKBWebStop	
sKBX	
sKBY	
sKBZ	
sKeyLocked	
sKnownEffects	
sLarge	
sLeaveMarker	
sLength	
sLevelDefault	
sLevelDoneWarning	
sLevelPopUpText	
sLevelUp10	
sLevelUp11	
sLevelUp12	
sLevelUp13	
sLevelUp14	
sLevelUp15	
sLevelUp16	
sLevelUp17	
sLevelUp18	
sLevelUp19	
sLevelUp2	
sLevelUp20	
sLevelUp3	
sLevelUp4	
sLevelUp5	
sLevelUp6	
sLevelUp7	
sLevelUp8	
sLevelUp9	
sLips	
sLipsflushed	
sLipstickdarkblue	
sLipstickdarkred	
sLoadFromMainMenu	
sLoadWhilePlaying	
sLoadingArea	Loading area...
sLoadingContentMessage	
sLoadingLOD	
sLockLevelNameAverage	
sLockLevelNameEasy	
sLockLevelNameHard	
sLockLevelNameImpossible	
sLockLevelNameVeryEasy	
sLockLevelNameVeryHard	
sLockLevelText	
sLockedContainer	
sLook	
sLow	
sLowSoul	
sLuckDescription	
sMagicAlreadyFull	
sMagicCastConstant	
sMagicCastInsufficientMagicka	
sMagicCastInsufficientSkill	
sMagicCastMultipleBoundEffects	
sMagicCastOKText	
sMagicCastOnce	
sMagicCastPowerUsed	
sMagicCastRangedUnderwater	
sMagicCastSilenced	
sMagicCastWhenStrikes	
sMagicCastWhenUsed	
sMagicCostliestEffectRequires	
sMagicCostliestEffectSkillOf	
sMagicDescription	
sMagicEffectItemAbsorb	
sMagicEffectItemCreateLock	
sMagicEffectItemDamage	
sMagicEffectItemDrain	
sMagicEffectItemFeet	
sMagicEffectItemFor	
sMagicEffectItemFortify	
sMagicEffectItemIn	
sMagicEffectItemLock	
sMagicEffectItemOn	
sMagicEffectItemPercent	
sMagicEffectItemPointsPlural	
sMagicEffectItemPointsSingular	
sMagicEffectItemRestore	
sMagicEffectItemSecondsPlural	
sMagicEffectItemSecondsSingular	
sMagicEffectItemUpToLevel	
sMagicEffectResisted	
sMagicImage	
sMagicName	
sMagicProjectileTypeBall	
sMagicProjectileTypeBolt	
sMagicProjectileTypeFog	
sMagicProjectileTypeSpray	
sMagicRangeSelf	
sMagicRangeStrike	
sMagicRangeTarget	
sMagicRangeTouch	
sMagicSchool	
sMagicSchoolAlteration	
sMagicSchoolConjuration	
sMagicSchoolDestruction	
sMagicSchoolIllusion	
sMagicSchoolMysticism	
sMagicSchoolRestoration	
sMagicTypeAbility	
sMagicTypeDisease	
sMagicTypeEnchantment	
sMagicTypeLesserPower	
sMagicTypePoison	
sMagicTypePotion	
sMagicTypePower	
sMagicTypeSpell	
sMagicTypeWortcraft	
sMagnitudeIsLevelText	
sMagnitudeText	
sMain	
sMainMenu	
sMajorSkills	
sMakeDefaults	
sMale	
sMapMarkerAdded	
sMapMarkerNotFound	
sMaxPotionsExceeded	
sMeditate	
sMedium	
sMenuDisplayAutosaveName	
sMenuDisplayDayString	
sMenuDisplayLevelString	
sMenuDisplayNewSave	
sMenuDisplayNoSaves	
sMenuDisplayPlayTime	
sMenuDisplayQuicksaveName	
sMenuDisplaySave	
sMenuDisplayShortXBoxSaveMessage	
sMenuDisplayUnknownLocationString	
sMenuDisplayXBoxSaveMessage	
sMerchantNoGold	
sMiscActiveQuests	
sMiscApprenticeSkills	
sMiscArtifactsFound	
sMiscBounty	
sMiscCharge	
sMiscConstantEffect	
sMiscDaysAsAVampire	
sMiscDaysJailed	
sMiscDiseasesContracted	
sMiscExpertSkills	
sMiscFame	
sMiscGameDaysPlayed	
sMiscHighLockLevel	
sMiscHorsesOwned	
sMiscHoursSlept	
sMiscHoursWaited	
sMiscHousesOwned	
sMiscInfamy	
sMiscIngredientsEaten	
sMiscJokesTold	
sMiscJourneymanSkills	
sMiscLargestBounty	
sMiscMasterSkills	
sMiscNirnrootsFound	
sMiscNoviceSkills	
sMiscNumAssaults	
sMiscNumBooksRead	
sMiscNumHorsesStolen	
sMiscNumKills	
sMiscNumLocksPicked	
sMiscNumMurders	
sMiscNumPersonKills	
sMiscNumPicksBroken	
sMiscNumPlacesDiscovered	
sMiscNumPocketsPicked	
sMiscNumSkillBooksRead	
sMiscNumThefts	
sMiscNumTrespasses	
sMiscOblivionGatesShut	
sMiscPeopleFedOn	
sMiscPlayerDeadLoadOption	
sMiscPlayerDeadMenuOption	
sMiscPlayerDeadMessage	
sMiscPotionsMade	
sMiscQuestsCompleted	
sMiscSkillAdvances	
sMiscSoulsTrapped	
sMiscStoresInvestedIn	
sMiscTimesCured	
sMiscTrainingSessions	
sMiscUnknownEffect	
sMiscUses	
sMissingName	
sMissingSpellName	
sMonthEveningStar	
sMonthFirstSeed	
sMonthFrostFall	
sMonthHeartFire	
sMonthLastSeed	
sMonthMidYear	
sMonthMorningStar	
sMonthRainsHand	
sMonthSecondSeed	
sMonthSunsDawn	
sMonthSunsDusk	
sMonthSunsHeight	
sMouseButton3	
sMouseButton4	
sMouseButton5	
sMouseButton6	
sMouseButton7	
sMouseButton8	
sMouseLeftButton	
sMouseMiddleButton	
sMouseRightButton	
sMouth	
sMouthChin	
sMouthLips	
sMouthdrawn	
sMouthhappy	
sMouthhigh	
sMouthlipsdeflated	
sMouthlipslarge	
sMouthlipspuckered	
sMouthprotruding	
sMouthtilt	
sMouthunderbite	
sMove	
sMoveMarker	
sMoveMarkerQuestion	
sMustRestart	
sNPCModel	Characters\_Male\Skeleton.NIF
sNPCModelBeast	Characters\_Male\SkeletonBeast.NIF
sNamePotion	
sNares	
sNasolabiallines	
sNewGame	
sNo	
sNoChange	
sNoDevice	
sNoDeviceSelected	
sNoEatQuestItem	
sNoFX	
sNoFastTravelAlarm	
sNoFastTravelCell	
sNoFastTravelCombat	
sNoFastTravelScriptBlock	
sNoHammer	
sNoItem	
sNoItemsToRecharge	
sNoJumpWarning	
sNoLockPick	
sNoLockPickIfCrimeAlert	
sNoLockPickKey	
sNoMoreFollowers	
sNoMortor	
sNoName	
sNoNameCharacter	
sNoPickPocketAgain	
sNoProfileSelected	
sNoRace	
sNoRepairMagic	
sNoRestart	
sNoSitOnOwnedFurniture	
sNoSleepCombat	
sNoSleepHostilActorsNear	
sNoSleepInOwnedBed	
sNoSleepTrespass	
sNoSoul	
sNoSoulGem	
sNoSoulInGem	
sNoTalkFleeing	
sNoTalkUnConscious	
sNoText	
sNoWaitHostilActorsNear	
sNoWaitInAir	
sNoWaitInCell	
sNoWaitInCombat	
sNoWaitInJail	
sNoWaitTrespass	
sNoWaitUnderWater	
sNoWaitWhileAlarmSounding	
sNone	
sNormalWeaponsResisted	
sNose	
sNoseTex	
sNosebridgeshallow	
sNosebridgeshort	
sNosedown	
sNoseflat	
sNosenostrilssmall	
sNosenostrilswide	
sNosenostriltilt	
sNoseregion	
sNoseselliondown	
sNosesellionlower	
sNosesellionshallow	
sNosesellionthin	
sNoseshort	
sNosetilt	
sNotEnoughGold	
sNotEnoughRoomWarning	
sNoviceSkillLevelText	
sOKText	
sOblivionCaps	
sOff	
sOffButtonText	
sOfferRefused	
sOk	
sOldDownloadsAvailable	
sOnButtonText	
sOpenWithKey	
sOpenedContainer	
sOutOfLockpicks	
sOverEncumbered	
sPCControlsTextNone	
sPCControlstextPrefix	
sPauseText	
sPersonalityDescription	
sPickpocket	
sPlayer	
sPlayerLeavingBorderRegion	
sPlural	
sPoisonAlreadyPoisonedMessage	
sPoisonBowConfirmMessage	
sPoisonConfirmMessage	
sPoisonNoWeaponMessage	
sPoisonStaffsNotAllowedMessage	
sPotion	
sPotionFailed	
sPotionSucceded	
sQuestAddedText	
sQuestCompletedText	
sQuestUpdatedText	
sQuickKeyCantEquipBound	
sQuickKeyConsumed	
sQuickKeySelectedString	
sQuickKeyString	
sQuickKeyUnSelectedString	
sQuickKeyUsedString	
sQuickLoading	
sQuickSaving	
sQuitPastMainMenu	
sRace	
sRaceBodyTextureModel	
sRaceDescription	
sRaceFemaleFootModel	
sRaceFemaleHandModel	
sRaceFemaleLowerBodyModel	
sRaceFemaleUpperBodyModel	
sRaceFemaleUpperBodyTextureModel	
sRaceLeftEyeModel	
sRaceMaleFootModel	
sRaceMaleHandModel	
sRaceMaleLowerBodyModel	
sRaceMaleUpperBodyModel	
sRaceMaleUpperBodyTextureModel	
sRaceRightEyeModel	
sRandom	
sRandomDoorTeleportFailureMessage	
sRandomizeFace	
sRangeText	
sRed	
sRemoveMarker	
sRepairAll	
sReplace	
sReset	
sResetFace	
sRestartBecauseContentRemoved	
sRestartToUseNewContent	
sRestartToUseProfileContent	
sRestoreName	
sRetryText	
sReturnToMainMenu	
sSaveFailed	
sSaveGameContentIsMissing	
sSaveGameCorruptMenuMessage	
sSaveGameDeviceError	
sSaveGameIsCorrupt	
sSaveGameNoLongerAvailable	
sSaveGameNoMasterFilesFound	
sSaveGameOutOfDiskSpace	
sSaveNotAvailable	
sSaveOverSaveGame	
sSaveSuccessful	
sScrollEquipped	
sSearch	
sSeasonFall	
sSeasonSpring	
sSeasonSummer	
sSeasonWinter	
sSell	
sSellRange	
sServeTimeQuestion	
sSetMarkerQuestion	
sShape	
sSigilStoneCharge	
sSigilStrongConstantEffect	
sSkillDecreased	
sSkillDescAcrobatics	
sSkillDescAlchemy	
sSkillDescAlteration	
sSkillDescArmorer	
sSkillDescAthletics	
sSkillDescBlade	
sSkillDescBlock	
sSkillDescBlunt	
sSkillDescConjuration	
sSkillDescDestruction	
sSkillDescHandToHand	
sSkillDescHeavyArmor	
sSkillDescIllusion	
sSkillDescLightArmor	
sSkillDescMarksman	
sSkillDescMercantile	
sSkillDescMysticism	
sSkillDescRestoration	
sSkillDescSecurity	
sSkillDescSneak	
sSkillDescSpeechcraft	
sSkillIconAcrobatics	Menus\Stats\stat_pop_icon_acrobatics.dds
sSkillIconAlchemy	Menus\Stats\stat_pop_icon_alchemy.dds
sSkillIconAlteration	Menus\Stats\stat_pop_icon_alteration.dds
sSkillIconArmorer	Menus\Stats\stat_pop_icon_armorer.dds
sSkillIconAthletics	Menus\Stats\stat_pop_icon_athletics.dds
sSkillIconBlade	Menus\Stats\stat_pop_icon_blade.dds
sSkillIconBlock	Menus\Stats\stat_pop_icon_block.dds
sSkillIconBlunt	Menus\Stats\stat_pop_icon_blunt.dds
sSkillIconConjuration	Menus\Stats\stat_pop_icon_conjuration.dds
sSkillIconDestruction	Menus\Stats\stat_pop_icon_destruction.dds
sSkillIconHandToHand	Menus\Stats\stat_pop_icon_hand to hand.dds
sSkillIconHeavyArmor	Menus\Stats\stat_pop_icon_heavy armor.dds
sSkillIconIllusion	Menus\Stats\stat_pop_icon_illusion.dds
sSkillIconLightArmor	Menus\Stats\stat_pop_icon_light armor.dds
sSkillIconMarksman	Menus\Stats\stat_pop_icon_marksman.dds
sSkillIconMercantile	Menus\Stats\stat_pop_icon_mercantile.dds
sSkillIconMysticism	Menus\Stats\stat_pop_icon_mysticism.dds
sSkillIconRestoration	Menus\Stats\stat_pop_icon_restoration.dds
sSkillIconSecurity	Menus\Stats\stat_pop_icon_security.dds
sSkillIconSneak	Menus\Stats\stat_pop_icon_sneak.dds
sSkillIconSpeechcraft	Menus\Stats\stat_pop_icon_speechcraft.dds
sSkillIncreased	
sSkillLevel	
sSkillLevelApprentice	
sSkillLevelExpert	
sSkillLevelJourneyman	
sSkillLevelMaster	
sSkillLevelNovice	
sSkillLevelTooLow	
sSkillNameAcrobatics	Acrobatics
sSkillNameAlchemy	Alchemy
sSkillNameAlteration	Alteration
sSkillNameArmorer	Armorer
sSkillNameAthletics	Athletics
sSkillNameBlade	Blade
sSkillNameBlock	Block
sSkillNameBlunt	Blunt
sSkillNameConjuration	Conjuration
sSkillNameDestruction	Destruction
sSkillNameHandToHand	Hand To Hand
sSkillNameHeavyArmor	Heavy Armor
sSkillNameIllusion	Illusion
sSkillNameLightArmor	Light Armor
sSkillNameMarksman	Marksman
sSkillNameMercantile	Mercantile
sSkillNameMysticism	Mysticism
sSkillNameRestoration	Restoration
sSkillNameSecurity	Security
sSkillNameSneak	Sneak
sSkillNameSpeechcraft	Speechcraft
sSkillText	
sSkin	
sSkinflushed	
sSkinshade	
sSkintintorange	
sSkintintpurple	
sSlotsFull	
sSmall	
sSort	
sSoulCaptured	
sSoulGemTooSmall	
sSoulLevelNameCommon	
sSoulLevelNameGrand	
sSoulLevelNameGreater	
sSoulLevelNameLesser	
sSoulLevelNamePetty	
sSpecNameCombat	
sSpecNameMagic	
sSpecNameStealth	
sSpecialization	
sSpeedDescription	
sSpell	
sSpellEffectiveness	
sSpellmakingRequire	
sSpellmakingRequire2	
sSpellmakingSuccess	
sSplashParticles	
sStaff	
sStartNewGame	
sSteal	
sStealhorse	
sStealthDescription	Allows you to progress more quickly in these skills as you use them: Acrobatics, Light Armor, Marksman, Mercantile, Security, Sneak, Speechcraft.
sStealthImage	Menus\Level_up\class_creation\class_creation_thief.dds
sStealthName	
sStrengthDescription	
sStyle	
sSuccessfulSneakAttackEnd	
sSuccessfulSneakAttackMain	
sSummonedCreatureFit	
sSwitch	
sTargetRange	
sTargetTypeActivate	
sTargetTypeApply	
sTargetTypeBrew	
sTargetTypeCrown	
sTargetTypeDrink	
sTargetTypeEat	
sTargetTypeEquip	
sTargetTypeHorse	
sTargetTypeOpen	
sTargetTypeOpenDoor	
sTargetTypeRead	
sTargetTypeRecharge	
sTargetTypeRepair	
sTargetTypeSit	
sTargetTypeSleep	
sTargetTypeTake	
sTargetTypeTalk	
sTargetTypeUnequip	
sTargetTypeVampire	
sTheElderScrolls	
sTitleText	
sTo	
sTone	
sTopicAddedText	
sTouchRange	
sTraitNameAggression	
sTraitNameConfidence	
sTraitNameEnergy	
sTraitNameResponsibility	
sTravelQuestion	
sUActnActivate	push Space
sUActnAutomove	push Q
sUActnBack	push S
sUActnBlock	push R-Button
sUActnCast	push C
sUActnCrouch	push L-Ctrl
sUActnForward	push W
sUActnGrab	push Z
sUActnJump	push E
sUActnMenumode	push Tab
sUActnQuick1	push 1
sUActnQuick2	push 2
sUActnQuick3	push 3
sUActnQuick4	push 4
sUActnQuick5	push 5
sUActnQuick6	push 6
sUActnQuick7	push 7
sUActnQuick8	push 8
sUActnQuickload	push F9
sUActnQuickmenu	push F1
sUActnQuicksave	push F5
sUActnRdyitem	push F
sUActnRestmenu	push T
sUActnRun	push L-Shift
sUActnSldleft	push A
sUActnSldright	push D
sUActnTogglepov	push Wheel
sUActnTogglerun	push Caps
sUActnUse	push L-Button
sUnequipItemOnPlayer	
sVampireFeed	
sVampireFeedQuestion	
sVampireTalk	
sVarlaStoneMessage	
sVideo	
sVieoChange	
sViewAll	
sVirtueNameBounty	
sVirtueNameFame	
sVirtueNameInfamy	
sWait	
sWelkyndStoneMessage	
sWillPowerDescription	
sXBox360Controller	
sXboxA	
sXboxB	
sXboxBack	
sXboxDPadDown	
sXboxDPadLeft	
sXboxDPadRight	
sXboxDPadUp	
sXboxDPadX	
sXboxDPadY	
sXboxLBumper	
sXboxLThumb	
sXboxLThumbDown	
sXboxLThumbLeft	
sXboxLThumbRight	
sXboxLThumbUp	
sXboxLThumbX	
sXboxLTrigger	
sXboxNone	
sXboxRBumper	
sXboxRThumb	
sXboxRThumbDown	
sXboxRThumbLeft	
sXboxRThumbRight	
sXboxRThumbUp	
sXboxRThumbX	
sXboxRThumbY	
sXboxRTrigger	
sXboxStart	
sXboxX	
sXboxY	
sYes	
sYesRestart	
sYesText	Yes
sYesToAllText	Yes to all
sYieldAccepted	accepts your yield.
sYieldRejected	rejects your yield!
sYour	Your
```

---

## 追記（メイン）— A1〜A4 文書⇔コード（2026-12-09）

原則: 文書は意図・コードは実装。**一致より乖離の検出**が価値。文書一致は `[確定(命令)]` に上げない（補強止まり）。

### A1 — 文書側 `NewFormula*` は **Remastered(2025) 専用**（2006 非在）
- cs.uesp.net の **classic GMST 一覧に `NewFormula` は 0 件**。8 名は **Oblivion Remastered のみ**（`NewFormulaAgilityMult`/`WillpowerMult`/`FatigueMult`/`MagickaReturnQuadraticMult`/`MagickaReturnLinearMult`/`PCHealthNewFormulaStrengthMult`/`EnduranceMult`/`LevelEnduranceMult`）。
- 突合: `tmp/re/v773_esm_gmst.md` の ESM/EXE 走査でも `fNewFormulaFatigueMult`=**0 件**（Oblivion 非存在）。→ **2006 に式切替 GMST は無い**（どの GMST が式を切り替えるか＝該当なし）。

### A2 — HP / 疲労 / マジカは**形が違う**
- classic: `Fatigue = Endurance + Strength + Agility + Willpower`（`sources/uesp-fatigue.md:41`）、`Magicka = Intelligence + (Intelligence × [fPCBaseMagickaMult: 1.0])`（`sources/uesp-magicka.md:39`）。
- HP = `End×2.0 + 40`（`tmp/re/v714_attr_layout.md`, `v754_derived_recalc.md`）。→ **和 vs 積**。port は**ステータスごとに別式**。
- **混在注意（実例）**: `sources/uesp-fatigue.md:51` / `sources/uesp-health.md:412` / `sources/uesp-magicka.md:49` の `NewFormula*` 式は **Remaster 由来**＝**2006 に混ぜない**。

### A3 — `iClassCharactergenClass` = 整数設定（2006 の chargen class ガード `#16`）
- cs.uesp.net **Integer Settings** に記載（`sources/cs-template-integer-settings-list.md:148`、`sources/cs-comprehensive-settings-list.md:2314`）。リンク先 = **`Built-in_Class_Settings`**。
- → 2006 の chargen class は **整数（formID）設定**。`#16` の class ガード（`tmp/re/v752_class_cmp.md`: 比較相手=`[[npcBase+0x104]+0xC]`）の意図に対応。
- **gap**: `Built-in_Class_Settings` の本文（意味の記述）は未取得。

### A4 — `ishtml`/`wrapwidth`/`wraplimit`/`wraplines` の**文書定義は未取得**（コーパス 0 件）
- sources に該当ページ無し（`grep` 0 件）。→ **要取得**（CS wiki の Element Codes / Tile traits 等）。
- コード側: **`wraplimit`(`0xFD5`) は完全不活性**（`tmp/re/v679_wrap_rules.md` / `v736_wrap_split.md` / `v737_wrap_stop_trim.md`: 比較 0 件・clamp dead）。→ 文書が「行数を制限」と書いてもコードは使わない＝**乖離候補（文書未取得のため未確定）**。`wraplines`(`0xFD6`) はハード停止＋trim で有効。
- **（v777 追記・2026-12-09）**: 文書は取得済み（`sources/uesp-oblivion-xml-traits.md:559-561`）。**乖離確定（コードを正）**: 文書は `wraplimit`=行数制限・`wraplines`=alias だが、**コードは逆**（`wraplines` が実効上限、`wraplimit` は dead）。`isHTML`=整合、`wrapwidth`<1 は viewport 比。詳細 `tmp/re/v777_xml_traits.md`。

### 規約の再確認
- 引用は `ファイル名＋行` まで。`tmp/re/` には引用だけ（本文コピー・5.6MB 取込なし）。
- 文書⇔コードが食い違えば**コードを正**とし乖離を 1 行で残す。文書に合わせて裁定を書き換えない。
