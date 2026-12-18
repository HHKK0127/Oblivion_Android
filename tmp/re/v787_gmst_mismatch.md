id: v787
title: v787 — GMST 不一致 226 件の名指し一覧（port 必須集合）
claim: 一致判定は v780 §3 と同一: abs(ESM値 − EXE既定値) <= 1e-6 × max(1, |ESM値|)。s 型（文字列）は数値比較の対象外。
status: confirmed
kind: 確定
targets: 0x10b, 0x400000
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**、ImageBase `0x400000`、PE 32-bit magic `0x10b`）。先頭で再確認済み（サンプル `/home/hirokikogarumai/zword/samples/Oblivion.exe` と同一 md5、Windows 側 `Get-FileHash` でも `CDD2F0C5EFF198D4F26B7B5B54CE4930`）。"}
値表: claims.tsv#43393-43393, targets.tsv

# v787 — GMST 不一致 226 件の名指し一覧（port 必須集合）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**、ImageBase `0x400000`、PE 32-bit magic `0x10b`）。先頭で再確認済み（サンプル `/home/hirokikogarumai/zword/samples/Oblivion.exe` と同一 md5、Windows 側 `Get-FileHash` でも `CDD2F0C5EFF198D4F26B7B5B54CE4930`）。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`（WSL の `D:` 9p 断線のため Windows 側で `/tmp/opencode/re_canon/` へ複製済みのコピーを走査）。
- データ出所: 主表 378 件 = v780 の突合表 `/tmp/opencode/re_canon/v780_tables.json`（EXE 登録スタブ ⟷ ESM 実値）。ESM 値の正典は `tmp/re/v773_esm_gmst.md`（v780 経由で再利用、再走なし）。原本 ESM は read-only。
- 一致判定は v780 §3 と同一: `abs(ESM値 − EXE既定値) <= 1e-6 × max(1, |ESM値|)`。`s` 型（文字列）は数値比較の対象外。
- 判定語: `[確定(0x…)]` / `[確定(ESM)]` / `[確定(0x…)(negative)]` / `[部分確定]` / `[推測]` / `[未確定]`。アドレスは 6 桁小文字。`app/` は読むだけ（編集なし）。

---

## 事実

### 1. 不一致 226 件の全件一覧（global / editorID / ESM値 / EXE既定値）

主表 378 のうち数値比較の対象は f/i の 270 件（f=239 / i=31）。このうち一致 44 件 / 不一致 **226 件**。下表は不一致 226 全件。
`ESM値` = ESM 実測（実ゲーム値、v773）。`EXE既定値` = EXE 登録スタブが焼く static init 既定（`fld [addr]` / `fld1` / `fldz` / 即値 push）。実行時に ESM が後から上書きするため、**実効値 = ESM値**（EXE既定値はロード前の初期値）。

```tsv
global	editorID	ESM値	EXE既定値
b336bc	fMagicFogOptimalDistance	1000.0	300.0
b336c4	fMagicFogMaximumDistance	2000.0	500.0
b355f8	fAIDefaultAttackDuringRecoilStaggerBonus	30.0	5.0
b35830	fFurnitureMarker01DeltaX	-7.991700172424316	0.0
b35838	fFurnitureMarker01DeltaY	71.36869812011719	0.0
b35840	fFurnitureMarker01DeltaZ	-25.163999557495117	0.0
b35848	fFurnitureMarker02DeltaX	13.104399681091309	0.0
b35850	fFurnitureMarker02DeltaY	70.59410095214844	0.0
b35858	fFurnitureMarker02DeltaZ	-25.163999557495117	0.0
b35860	fFurnitureMarker03DeltaX	2.5827999114990234	0.0
b35868	fFurnitureMarker03DeltaY	75.51640319824219	0.0
b35870	fFurnitureMarker03DeltaZ	-56.49599838256836	0.0
b35878	fFurnitureMarker04DeltaX	2.5827999114990234	0.0
b35880	fFurnitureMarker04DeltaY	108.77040100097656	0.0
b35888	fFurnitureMarker04DeltaZ	-56.49599838256836	0.0
b35920	fFurnitureMarker11DeltaX	2.606800079345703	0.0
b35928	fFurnitureMarker11DeltaY	53.96099853515625	0.0
b35930	fFurnitureMarker11DeltaZ	-28.947999954223633	0.0
b35938	fFurnitureMarker12DeltaX	2.6668999195098877	0.0
b35940	fFurnitureMarker12DeltaY	53.649200439453125	0.0
b35948	fFurnitureMarker12DeltaZ	-28.947999954223633	0.0
b35950	fFurnitureMarker13DeltaX	2.7927000522613525	0.0
b35958	fFurnitureMarker13DeltaY	57.417301177978516	0.0
b35960	fFurnitureMarker13DeltaZ	-28.947999954223633	0.0
b35968	fFurnitureMarker14DeltaX	2.4809000492095947	0.0
b35970	fFurnitureMarker14DeltaY	57.357200622558594	0.0
b35978	fFurnitureMarker14DeltaZ	-28.947999954223633	0.0
b35a10	fFurnitureMarker01HeadingDelta	-1.5707999467849731	0.0
b35a18	fFurnitureMarker02HeadingDelta	1.5707999467849731	0.0
b35a20	fFurnitureMarker03HeadingDelta	-1.5707999467849731	0.0
b35a60	fFurnitureMarker11HeadingDelta	-1.5707999467849731	0.0
b35a68	fFurnitureMarker12HeadingDelta	1.5707999467849731	0.0
b35a78	fFurnitureMarker14HeadingDelta	3.1415998935699463	0.0
b35ab0	iLevCreaLevelDifferenceMax	8	0
b35ab8	iLevItemLevelDifferenceMax	8	0
b35aec	iArmorWeightHelmet	10	5
b35b14	iArmorWeightShield	20	15
b35b2c	fAutoDoorActivateDistance	150.0	300.0
b35b44	iSoulLevelValuePetty	150	250
b35b54	iSoulLevelValueLesser	300	500
b35b64	iSoulLevelValueCommon	800	1000
b35b74	iSoulLevelValueGreater	1200	2000
b35b84	iSoulLevelValueGrand	1600	3000
b3627c	fCombatSoundWeaponPct	0.8999999761581421	0.8500000238418579
b3628c	fCombatSoundFleshPct	0.8999999761581421	0.800000011920929
b365c8	fMasserAngleFadeStart	60.0	55.0
b365d0	fMasserAngleFadeEnd	75.0	45.0
b365d8	fMasserAngleShadowEarlyFade	4.0	0.5
b365f0	iMasserSize	100	94
b365f8	fSecundaAngleFadeStart	80.0	55.0
b36600	fSecundaAngleFadeEnd	65.0	40.0
b36608	fSecundaAngleShadowEarlyFade	4.0	0.5
b36628	fWeatherTransMax	0.9900000095367432	0.25
b36640	fWeatherFlashDuration	0.30000001192092896	0.25
b36650	fWeatherFlashAmbient	0.05000000074505806	0.30000001192092896
b36668	fDaytimeColorExtension	1.0	0.5
b36690	fStarsRotateDays	1.9793000221252441	4.0
b36698	fStarsRotateXAxis	0.0027000000700354576	0.0
b366a0	fStarsRotateYAxis	0.9724000096321106	0.0
b366a8	fStarsRotateZAxis	0.9986000061035156	1.0
b366b0	fSunMinimumGlareScale	0.17499999701976776	0.25
b366b8	fSunReduceGlareSpeed	6.0	4.0
b366c0	fSunAlphaTransTime	0.5	2.0
b366f0	fSneakBootWeightBase	14.0	7.0
b36710	fSneakSkillMult	0.5	0.75
b36718	fSneakSoundLosMult	1.0	0.5
b36720	fSneakRunningMult	1.2999999523162842	1.5
b36728	fSneakSleepBonus	-10.0	-25.0
b36738	fSneakLightMult	1.399999976158142	1.2000000476837158
b36768	iCrimeGoldJailBreak	50	100
b367a8	fActorTeleportFadeSeconds	1.0	0.5
b367c0	fDispActorPerMult	1.5	1.0
b367d0	fDispTargetPerMult	0.5	1.0
b36850	fFightAggrBase	-55.0	-80.0
b36870	fFightFriendDispBase	-25.0	-50.0
b368f0	fAISocialRadiusToTriggerConversation	1800.0	2000.0
b36900	fAISocialchanceForConversation	100.0	60.0
b36928	fDetectionCommentTimer	30.0	20.0
b36940	fIdleChatterCommentTimer	100.0	5.0
b36948	fDistanceProjectileExplosionDetection	600.0	400.0
b36950	fPickPocketActorSkillBase	40.0	0.0
b36958	fPickPocketActorSkillMult	0.6000000238418579	1.0
b36968	fPickPocketTargetSkillMult	-0.6000000238418579	-1.0
b36978	fPickPocketAmountMult	-0.10000000149011612	-3.0
b369a8	fPickPocketMaxChance	85.0	75.0
b36a50	iCrimeAlarmRecDistance	4000	10000
b36a58	fCrimeAlarmRespMult	2.0	1.7000000476837158
b36a60	iCrimeGoldAttackMin	500	1000
b36a68	fInfamyBountyMod	500.0	2000.0
b36a78	iNumberActorsInCombatPlayer	10	20
b36ac0	fAIMaxHeadTrackDistance	300.0	400.0
b36ae0	fAIMaxSmileDistance	128.0	200.0
b36b30	fAITrespassWarningTimer	30.0	10.0
b36b98	fVanityModeAutoDelay	120.0	30.0
b36bd0	fFirstPersonCameraMult	0.5	1.0
b36c30	iLowResponsiblityLevel	30	36
b36c80	fDyingTimer	2.0	0.5
b36c90	fPlayerDeathReloadTime	4.0	2.0
b36ca0	fSpellCastingDetectionMod	20.0	10.0
b36cb8	fDetectionSneakLightMod	-5.0	0.0
b36d30	fAIFleeHealthMult	10.0	20.0
b36d38	fAIFleeConfBase	30.0	40.0
b36d58	fAIYieldBase	-20.0	0.0
b36db8	fAIPowerAttackRecoilBonus	25.0	10.0
b36dd8	fDamageWeaponMult	0.5	1.0
b36de8	fDamageSkillMult	1.5	1.7999999523162842
b36df0	fDamageWeaponConditionBase	0.5	0.0
b36df8	fDamageWeaponConditionMult	0.5	1.0
b36e00	fDamageStrengthBase	0.75	0.5
b36e08	fDamageStrengthMult	0.5	1.0
b36e10	fDamageToWeaponPercentage	0.05999999865889549	0.009999999776482582
b36e18	fDamageToArmorPercentage	9.0	0.5
b36e20	fDamagePowerAttackBonus	2.5	3.0
b36e28	fDamagePowerAttackStandBonus	3.0	4.0
b36e30	fDamagePowerAttackSideBonus	2.5	3.0
b36e38	fDamagePowerAttackBackBonus	2.5	3.0
b36e40	fDamagePowerAttackForwardBonus	2.5	3.0
b36e78	fHandHealthMax	15.0	20.0
b36e80	fHandFatigueDamageMult	0.5	0.25
b36e88	fHandFatigueDamageBase	1.0	0.0
b36e90	fHandReachMult	0.6000000238418579	0.5
b36f28	fCombatHitConeAngle	35.0	20.0
b36f38	fCombatSpeakAttackChance	0.07999999821186066	0.10000000149011612
b36f40	fCombatSpeakPowerAttackChance	1.0	0.5
b36f50	fCombatSpeakHitChance	0.20000000298023224	0.3499999940395355
b36f98	fKnockdownDamageMult	0.30000001192092896	-3.0
b36fa0	fKnockdownChance	0.30000001192092896	0.25
b36fd8	fFatigueAttackWeaponBase	7.0	8.0
b37000	fFatigueBlockSkillBase	20.0	5.0
b37008	fFatigueBlockSkillMult	0.0	-0.03999999910593033
b37238	iPerkBlockStaggerChance	25	5
b37268	fCombatGiantCreatureReachMult	2.200000047683716	2.0
b37340	fPerkSneakAttackMarksmanNoviceMult	2.0	6.0
b37350	fPerkSneakAttackMarksmanApprenticeMult	3.0	8.0
b37360	fPerkSneakAttackMarksmanJourneymanMult	3.0	8.0
b37370	fPerkSneakAttackMarksmanExpertMult	3.0	8.0
b37380	fPerkSneakAttackMarksmanMasterMult	3.0	8.0
b373b8	fActorArmorDesirabilityDamageMult	0.0	0.5
b37418	fMoveWeightMax	150.0	100.0
b37420	fMoveNoWeaponMult	1.100000023841858	1.2000000476837158
b37428	fMoveSneakMult	0.6000000238418579	0.75
b37468	fJumpFallTimeMult	80.0	20.0
b374a0	fJumpHeightMax	164.0	600.0
b374a8	fJumpDoubleMult	0.0	0.5
b37530	fFatigueBase	1.0	1.25
b37560	fFatigueJumpBase	30.0	4.0
b37568	fFatigueJumpMult	0.0	4.0
b37578	fActorSwimBreathBase	4.0	10.0
b37580	fActorSwimBreathMult	0.30000001192092896	0.5
b375a8	fBarterSellBase	-20.0	-10.0
b375e8	iPerkExtraBarterGoldMaster	500	200
b376b0	iCrimeGoldStealHorse	250	25
b37700	fStatsHealthStartMult	1.0	0.5
b37710	fPCBaseMagickaMult	1.0	0.5
b37718	fNPCBaseMagickaMult	1.5	0.20000000298023224
b37730	fTorchLightLevelMorning	0.800000011920929	0.6000000238418579
b37738	fTorchLightLevelNight	0.800000011920929	1.2000000476837158
b37748	fTrainingCostMult	10.0	1.0
b378b0	iDeathDropWeaponChance	100	30
b378c8	fBribeBase	2.0	10.0
b379a0	fRepairArmorerMult	1.0	3.0
b379d0	fRechargeGoldMult	1.0	2.0
b379f0	fPotionT1RetDurMult	0.009999999776482582	0.003000000026077032
b37a00	fPotionT1CalDurMult	0.009999999776482582	0.0024999999441206455
b37a08	fPotionT1AleMagMult	-0.019999999552965164	-0.009999999776482582
b37a10	fPotionT1AleDurMult	-0.019999999552965164	-0.009999999776482582
b37a40	fPotionT3AleMagMult	-0.019999999552965164	-0.009999999776482582
b37a48	fPotionGoldValueMult	0.44999998807907104	1.0
b37a70	iPCStartSpellSkillLevel	25	30
b37b88	fDifficultyDamageMultiplier	5.0	10.0
b37b98	fClothingJewelryScale	0.10000000149011612	0.05000000074505806
b37ba8	fClothingClassScale	3.0	2.0
b37bc0	iMapMarkerRevealDistance	1800	1000
b37bc8	iMapMarkerVisibleDistance	12000	20000
b37bd0	fLowLevelNPCBaseHealthMult	0.4000000059604645	0.25
b37bd8	iLowLevelNPCMaxLevel	4	3
b37d20	fMaxArmorRating	85.0	90.0
b37d90	fSkillUseExp	1.5	1.0
b37d98	fSkillUseFactor	0.3499999940395355	1.0
b37db0	fImpactShaderMaxMagnitude	2.0	5.0
b37dc0	fMagicFatigueDrainBase	1.0	0.0
b37dc8	fMagicFatigueDrainMult	0.0	0.25
b37de8	fMagicCasterSkillCostBase	0.20000000298023224	0.10000000149011612
b37e08	fMagicSpellLevelApprenticeMin	25.5	25.0
b37e10	fMagicSpellLevelJourneymanMin	62.5	50.0
b37e18	fMagicSpellLevelExpertMin	149.5	75.0
b37e20	fMagicSpellLevelMasterMin	399.5	100.0
b37eb0	fMagicExplosionAgilityMult	0.5	0.0
b37f40	fFatigueCastBase	1.0	15.0
b37f60	fWortcraftChanceIntDenom	0.0	5.0
b37f68	fWortcraftChanceLuckDenom	0.0	10.0
b37fe0	fSpellmakingGoldMult	3.0	1.0
b37fe8	fEnchantmentGoldMult	10.0	1.0
b38018	fMagicLightHeightOffset	-96.0	10.0
b38090	fMagicTelekinesisLiftPowerMult	1.0	0.5
b38098	fMagicTelekinesiDistanceMult	2.0	1.0
b380a8	iMagicMaxPotionsNovice	4	5
b380b0	iMagicMaxPotionsApprentice	4	5
b380b8	iMagicMaxPotionsJourneyman	4	7
b380c0	iMagicMaxPotionsExpert	4	7
b380c8	iMagicMaxPotionsMaster	4	10
b380f0	fMagicDiseaseTransferMult	0.15000000596046448	0.25
b38230	fAbsorbCoreColorR	0.949999988079071	1.0
b38238	fAbsorbCoreColorG	0.6399999856948853	1.0
b38240	fAbsorbCoreColorB	0.0	1.0
b38248	fAbsorbGlowColorR	0.625	0.0
b38250	fAbsorbGlowColorG	0.0	0.6000000238418579
b38258	fAbsorbGlowColorB	0.0	1.0
b38270	fMagicCostScale	1.2799999713897705	1.25
b38e18	fPersuasionMod	0.30000001192092896	0.10000000149011612
b38e20	fPersuasionCurve	1.2999999523162842	1.0
b38e30	fBribeCurve	0.75	0.699999988079071
b38e38	fBribeScale	1.0	2.0
b38e70	fPersuasionReactionHate	-150.0	-100.0
b39490	fLockPickAutoDifficulty	0.30000001192092896	0.44999998807907104
b39498	fLockPickAutoBase	45.0	50.70000076293945
b39ac8	fSpeechDelay	0.10999999940395355	0.008299999870359898
b39e08	fTreeNearDistanceBase	512.0	2048.0
b39e10	fTreeFarDistanceBase	8192.0	16384.0
b39e28	fLeafRockTimeScale	1.0	2.0
b39e30	fLeafRustleTimeScale	0.75	0.5
b39e38	fLeafRockSpeedSwayInfluence	0.8500000238418579	1.0
b39e40	fLeafRustleSpeedSwayInfluence	1.5	1.0
b39e48	fLeafRockAmountSwayInfluence	0.009999999776482582	1.0
b39e50	fLeafRustleAmountSwayInfluence	0.009999999776482582	1.0
b3a4a0	fPathAvoidanceCreatureIntLimit	25.0	30.0
```

### 2. ESM 382 のうち EXE キャッシュに無い 4 件

総数 382 = 主表 378（EXE 登録あり）＋ 未登録 4。未登録 4 件はいずれも `f` 型で、名前は ESM に 1 回ずつ現れるが **EXE 側には一切現れない**（`objdump_text.txt` 0 行、EXE バイト列 0、接頭辞 `RegionGenTex` も 0 件）。EXE の GMST 参照は editorID 文字列の一致で行われるため、名前が無い＝どの経路でも読めない。

| editorID | ESM値 | EXE 参照 | 判定 |
|---|---:|---:|---|
| `fRegionGenTexGenMatch` | 1.100000023841858 | 0 件 | 未使用設定（EXE は名前を参照しない → 別経路でも読めない）`[確定(negative)]` |
| `fRegionGenTexGenNotMatch` | 0.949999988079071 | 0 件 | 未使用設定（同上）`[確定(negative)]` |
| `fRegionGenTexPlacedMatch` | 1.0 | 0 件 | 未使用設定（同上）`[確定(negative)]` |
| `fRegionGenTexPlacedNotMatch` | 1.0 | 0 件 | 未使用設定（同上）`[確定(negative)]` |

`[確定(negative)]` = 名前一致 0 を objdump と EXE バイトの 2 経路で陰性確認。EXE に読取経路が無いことは確定だが、ESM に値が残っている理由（削除済み機能の残骸か）は `[推測]`（§未確認）。

### 3. 不一致 226 の内訳

| 型 | 件数 | ESM>EXE | ESM<EXE | ESM=EXE |
|---|---:|---:|---:|---:|
| f (float) | 198 | 105 | 93 | 0 |
| i (int) | 28 | 11 | 17 | 0 |
| **計** | **226** | **116** | **110** | **0** |

- EXE 既定の出所別内訳（226 中）: f32=134, fld1=24, fldz=40, int=28。
- 一致 44 件（不一致でない f/i）は主表 378 から差し引かれる（数値一致の例: `fNPCAttributeHealthMult`=0.5 / `iNPCBasePerLevelHealthMult`=4）。

### 4. port 要件

**`v787` の 226 件は ESM 値（実測 382 の突合値）を読む。1926 件（別表）は読まない。**

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| 1. 不一致 226 の全件名指し | 226 件を global/editorID/ESM値/EXE既定値 の 4 列で全件列挙（§1） | §1 | `[確定(ESM)]` |
| 2. ESM-only 4 件 | `fRegionGenTex{Gen,Placed}{Match,NotMatch}`。EXE 名前参照 0 → 未使用設定 | §2 | `[確定(negative)]` |
| 3. port 要件 1 行 | 226 は ESM 値、1926（別表）は読まない | §4 | `[確定(ESM)]` |
| 4. 内訳 | f=198（>105/<93）/ i=28（>11/<17）、計 226（>116/<110） | §3 | `[確定(ESM)]` |
| 5. 一致 44 件との整合 | 270 f/i = 一致 44 ＋ 不一致 226 | §1・§3 | `[確定(ESM)]` |

---

## 陰性対照

- **計数器の陰性対照**: 一致＋不一致 = 270 = 主表の f/i 行数（f239+i31=270）に一致し、過不足 0。比較式を緩めると（常に一致とみなす）不一致 0、厳しくすると s 型まで拾って 226 を超える。現式で v780 の報告値 44/226 を独立再計算で再現。
- **ESM-only 4 件の陰性確認（2 経路）**: 名前を `objdump_text.txt`（0 行）と EXE バイト列（0 件）で検索。EXE 内の唯一の `GenTex` は `bFaceGenTexturing:General`（無関係）で、`RegionGenTex` 接頭辞は 0。→ 「EXE が参照しない」主張を別経路で裏取り。
- **ESM 側陽性**: 同じ 4 名前を `Oblivion.esm` 全バイトから検索すると各 1 件。ESM に存在し EXE に無いことを両側で確認。
- **一致判定の感度**: `fFurnitureMarker01DeltaX`（ESM=−7.991700172424316 / EXE=0.0）のような `fldz` 由来の 0.0 既定 40 件を不一致に含めるかで件数が 226↔186 に動く。v780 の報告 226 は `fldz` を含む式（本稿と同一）を採る。

---

## 未確認

- **不一致 226 が「実効値」であることの実機未観測**: ESM ロード後に EXE 既定が ESM 値で上書きされる順序は実機で観測していない。本稿の「実効値 = ESM値」は v774/v780 の静的解析（登録スタブ = 初期化、ESM = 後着）に依拠する `[部分確定]`。
- **ESM-only 4 件を参照する mod/スクリプトの有無**: バニラ `Oblivion.esm` 内のスクリプトが `GetGameSetting` 等でこれらを参照するかは未調査。EXE 内に読取経路が無いことは確定したが、「バニラ全体で未使用」の断定は `[推測]`。
- **文字列（s 型 108 件）の差分**: 226 件には含まれない（数値比較対象外）。`s` 型にも表記差（例 `sLockLevelNameImpossible` ESM 'Needs a key' ⟷ EXE 'Impossible'）が多数あるが、本タスクの 226 定義外。件数化は未実施。
- **別表 1926 件**の読取有無: 本稿の対象外（v780 §4 が「port に写さない」と裁定済み。再走せず引用）。

---

## 来歴

- 2026-12-09 v787: 本 md を新規作成。v780 の突合表（`/tmp/opencode/re_canon/v780_tables.json`）と v773 の ESM 値を再利用し、不一致 226 を名指しで列挙。v780/v773 の再走なし、原本 ESM 上書きなし、`app/` 編集なし。commit せず（メインが代行）。
- 生成器: `/tmp/opencode/re_canon/v787_mismatch.py`（v780_md.py と同一の一致式）。
- 前史（引用）: `tmp/re/v780_gmst_cache.md`（主表 378 / 別表 1926）、`tmp/re/v773_esm_gmst.md`（ESM 382 実値）、`tmp/re/v774_derived_recalc.md`。
- precheck 配慮: 簡体字専用字・MSVC RTTI の `?` 落ち（`.AV…` 形式）を書かない。
