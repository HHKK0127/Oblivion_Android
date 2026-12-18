id: v773
title: v773 — `Oblivion.esm` の GMST 実値（read-only 全件抽出）
claim: 既存解析 relcheck_20261029/rel6_gmst3way.md §2.1 の結論（EXE 登録表と ESM は別レジストリで、ESM が持つ 378 件のうち **226 件 (60%) で値が異なる**）と整合する。
status: hypothesis
kind: 推測
targets: 0x00000000, 0x00000001, 0x000008c3, 0x00000f4e, 0x00000f4f, 0x00000f50, 0x00000f51, 0x00000f52, 0x00000f54, 0x000017e0, 0x00002333, 0x000038bc
evidence: 本文参照
created: 2026-12-09
split: none
claims:
  - {target: -, status: hypothesis, text: "- ファイル先頭 16 B: `TES4` + dataSize=744 + flags=0x00000001 + formID=0x00000000。直後に `HEDR`（= offset 20）。"}
  - {target: -, status: hypothesis, text: "| `sMiscSEBounty` | s | 'Shivering Isles Bounty:' | 0x00045d2f |"}
  - {target: -, status: hypothesis, text: "| `fDialogSpeachDelay` | f | 0.15000000596046448 | 0x000181a5 |"}
  - {target: -, status: hypothesis, text: "| `fClothingJewelryBase` | f | 5.0 | 0x00018143 |"}
  - {target: -, status: hypothesis, text: "| `fWeatherFlashDuration` | f | 0.30000001192092896 | 0x0000ce32 |"}
  - {target: -, status: hypothesis, text: "| `fWeatherFlashAmbient` | f | 0.05000000074505806 | 0x0000ce31 |"}
  - {target: -, status: hypothesis, text: "| `iMagicMaxPotionsMaster` | i | 4 | 0x0000cbd9 |"}
  - {target: -, status: hypothesis, text: "| `iMagicMaxPotionsJourneyman` | i | 4 | 0x0000cbd8 |"}
  - {target: -, status: hypothesis, text: "| `iMagicMaxPotionsExpert` | i | 4 | 0x0000cbd7 |"}
  - {target: -, status: hypothesis, text: "| `iMagicMaxPotionsApprentice` | i | 4 | 0x0000cbd6 |"}
  - {target: -, status: hypothesis, text: "| `iMagicMaxPotionsNovice` | i | 4 | 0x0000cbd5 |"}
  - {target: -, status: hypothesis, text: "| `fAISocialRadiusToTriggerConversation` | f | 1800.0 | 0x0000c6c1 |"}
  - {target: -, status: hypothesis, text: "| `fMasserAngleFadeEnd` | f | 75.0 | 0x0000c632 |"}
  - {target: -, status: hypothesis, text: "| `fMasserAngleFadeStart` | f | 60.0 | 0x0000c631 |"}
  - {target: -, status: hypothesis, text: "| `fMasserAngleShadowEarlyFade` | f | 4.0 | 0x0000c630 |"}
  - {target: -, status: hypothesis, text: "| `fSecundaAngleShadowEarlyFade` | f | 4.0 | 0x0000c62f |"}
  - {target: -, status: hypothesis, text: "| `fSecundaAngleFadeStart` | f | 80.0 | 0x0000c62e |"}
  - {target: -, status: hypothesis, text: "| `fSecundaAngleFadeEnd` | f | 65.0 | 0x0000c62d |"}
  - {target: -, status: hypothesis, text: "| `iMasserSize` | i | 100 | 0x0000c56c |"}
  - {target: -, status: hypothesis, text: "| `fSpellCastingDetectionMod` | f | 20.0 | 0x0000c1db |"}
  - {target: -, status: hypothesis, text: "| `fDistanceProjectileExplosionDetection` | f | 600.0 | 0x0000bde5 |"}
  - {target: -, status: hypothesis, text: "| `iNumberActorsInCombatPlayer` | i | 10 | 0x0000aa07 |"}
  - {target: -, status: hypothesis, text: "| `iCrimeGoldJailBreak` | i | 50 | 0x0000aa00 |"}
  - {target: -, status: hypothesis, text: "| `sVarlaStoneMessage` | s | \"You have used a Varla Stone's power to restore your enchanted items' charge, and now it is gone.\" | 0x0000a9ee |"}
  - {target: -, status: hypothesis, text: "| `fTorchLightLevelMorning` | f | 0.800000011920929 | 0x0000c3d7 |"}
  - {target: -, status: hypothesis, text: "| `fTorchLightLevelNight` | f | 0.800000011920929 | 0x0000c3d6 |"}
  - {target: -, status: hypothesis, text: "| `fLockPickAutoBase` | f | 45.0 | 0x0000c326 |"}
  - {target: -, status: hypothesis, text: "| `fPickPocketActorSkillMult` | f | 0.6000000238418579 | 0x0000aa93 |"}
  - {target: -, status: hypothesis, text: "| `fPickPocketMaxChance` | f | 85.0 | 0x0000aa92 |"}
  - {target: -, status: hypothesis, text: "| `fPickPocketTargetSkillMult` | f | -0.6000000238418579 | 0x0000aa91 |"}
  - {target: -, status: hypothesis, text: "| `fDetectionSneakLightMod` | f | -5.0 | 0x0000aa64 |"}
  - {target: -, status: hypothesis, text: "| `fLockPickAutoDifficulty` | f | 0.30000001192092896 | 0x000097a8 |"}
  - {target: -, status: hypothesis, text: "| `fDetectionCommentTimer` | f | 30.0 | 0x00009709 |"}
  - {target: -, status: hypothesis, text: "| `fPotionT2AleDurMult` | f | -0.019999999552965164 | 0x00005151 |"}
  - {target: -, status: hypothesis, text: "| `fPotionT3AleMagMult` | f | -0.019999999552965164 | 0x00005146 |"}
  - {target: -, status: hypothesis, text: "| `sAddItemtoSpellList` | s | 'added.' | 0x000086c9 |"}
  - {target: -, status: hypothesis, text: "| `sVampireFeedQuestion` | s | 'What would you like to do with this person?' | 0x000086b7 |"}
  - {target: -, status: hypothesis, text: "| `iSoulLevelValuePetty` | i | 150 | 0x00007e9b |"}
  - {target: -, status: hypothesis, text: "| `iSoulLevelValueLesser` | i | 300 | 0x00007e9a |"}
  - {target: -, status: hypothesis, text: "| `iSoulLevelValueGreater` | i | 1200 | 0x00007e99 |"}
  - {target: -, status: hypothesis, text: "| `iSoulLevelValueGrand` | i | 1600 | 0x00007e98 |"}
  - {target: -, status: hypothesis, text: "| `iSoulLevelValueCommon` | i | 800 | 0x00007e97 |"}
  - {target: -, status: hypothesis, text: "| `fRepairArmorerMult` | f | 1.0 | 0x00007e8c |"}
  - {target: -, status: hypothesis, text: "| `fSneakSleepBonus` | f | -10.0 | 0x00007e8b |"}
  - {target: -, status: hypothesis, text: "| `fSkillUseFactor` | f | 0.3499999940395355 | 0x00007e4c |"}
  - {target: -, status: hypothesis, text: "| `fDamageToArmorPercentage` | f | 9.0 | 0x000052be |"}
  - {target: -, status: hypothesis, text: "| `iLevItemLevelDifferenceMax` | i | 8 | 0x000052b6 |"}
  - {target: -, status: hypothesis, text: "| `iLevCreaLevelDifferenceMax` | i | 8 | 0x000052b5 |"}
  - {target: -, status: hypothesis, text: "| `fDamagePowerAttackForwardBonus` | f | 2.5 | 0x0000525a |"}
  - {target: -, status: hypothesis, text: "| `fDamagePowerAttackSideBonus` | f | 2.5 | 0x00005259 |"}
  - {target: -, status: hypothesis, text: "| `fDamagePowerAttackStandBonus` | f | 3.0 | 0x00005258 |"}
  - {target: -, status: hypothesis, text: "| `fDamagePowerAttackBackBonus` | f | 2.5 | 0x00005257 |"}
  - {target: -, status: hypothesis, text: "| `fPotionT1RetDurMult` | f | 0.009999999776482582 | 0x000051ab |"}
  - {target: -, status: hypothesis, text: "| `fPotionT1CalDurMult` | f | 0.009999999776482582 | 0x000051aa |"}
  - {target: -, status: hypothesis, text: "| `fPotionT1AleMagMult` | f | -0.019999999552965164 | 0x000051a9 |"}
  - {target: -, status: hypothesis, text: "| `fPotionT1AleDurMult` | f | -0.019999999552965164 | 0x000051a8 |"}
  - {target: -, status: hypothesis, text: "| `fDamageSkillMult` | f | 1.5 | 0x000051a7 |"}
  - {target: -, status: hypothesis, text: "| `fDamageStrengthMult` | f | 0.5 | 0x000051a5 |"}
  - {target: -, status: hypothesis, text: "| `fDamageStrengthBase` | f | 0.75 | 0x000051a4 |"}
  - {target: -, status: hypothesis, text: "| `fSkillUseExp` | f | 1.5 | 0x000051a1 |"}
  - {target: -, status: hypothesis, text: "| `iPerkExtraBarterGoldMaster` | i | 500 | 0x0000517f |"}
  - {target: -, status: hypothesis, text: "| `sLockLevelNameImpossible` | s | 'Needs a key' | 0x0000517e |"}
  - {target: -, status: hypothesis, text: "| `sCanNotEquipQuestArrows` | s | 'You can not fire this quest arrow.' | 0x00004848 |"}
  - {target: -, status: hypothesis, text: "| `fImpactShaderMaxMagnitude` | f | 2.0 | 0x00003a04 |"}
  - {target: -, status: hypothesis, text: "| `fBarterSellBase` | f | -20.0 | 0x00002333 |"}
  - {target: -, status: hypothesis, text: "| `fAbsorbCoreColorR` | f | 0.949999988079071 | 0x00000f54 |"}
  - {target: -, status: hypothesis, text: "| `fAbsorbCoreColorG` | f | 0.6399999856948853 | 0x00000f52 |"}
  - {target: -, status: hypothesis, text: "| `fAbsorbCoreColorB` | f | 0.0 | 0x00000f51 |"}
  - {target: -, status: hypothesis, text: "| `fAbsorbGlowColorB` | f | 0.0 | 0x00000f50 |"}
  - {target: -, status: hypothesis, text: "| `fAbsorbGlowColorG` | f | 0.0 | 0x00000f4f |"}
  - {target: -, status: hypothesis, text: "| `fAbsorbGlowColorR` | f | 0.625 | 0x00000f4e |"}
  - {target: -, status: hypothesis, text: "| `fDaytimeColorExtension` | f | 1.0 | 0x00014ebb |"}
  - {target: -, status: hypothesis, text: "| `fLeafRustleAmountSwayInfluence` | f | 0.009999999776482582 | 0x00014eb7 |"}
  - {target: -, status: hypothesis, text: "| `sEssentialCharacterDown` | s | 'is unconscious.' | 0x00014d3a |"}
  - {target: -, status: hypothesis, text: "| `fLeafRustleSpeedSwayInfluence` | f | 1.5 | 0x00014c82 |"}
  - {target: -, status: hypothesis, text: "| `fLeafRustleTimeScale` | f | 0.75 | 0x00014c81 |"}
  - {target: -, status: hypothesis, text: "| `fLeafRockTimeScale` | f | 1.0 | 0x00014c80 |"}
  - {target: -, status: hypothesis, text: "| `fLeafRockSpeedSwayInfluence` | f | 0.8500000238418579 | 0x00014c7f |"}
  - {target: -, status: hypothesis, text: "| `fLeafRockAmountSwayInfluence` | f | 0.009999999776482582 | 0x00014c7e |"}
  - {target: -, status: hypothesis, text: "| `fTreeWindVariance` | f | 0.05000000074505806 | 0x00014c7d |"}
  - {target: -, status: hypothesis, text: "| `fMagicLightRadiusBase` | f | 0.0 | 0x00014c75 |"}
  - {target: -, status: hypothesis, text: "| `fMagicLightHeightOffset` | f | -96.0 | 0x00014c74 |"}
  - {target: -, status: hypothesis, text: "| `fMagicTelekinesisLiftPowerMult` | f | 1.0 | 0x00014c61 |"}
  - {target: -, status: hypothesis, text: "| `fMagicTelekinesiDistanceMult` | f | 2.0 | 0x00014c60 |"}
  - {target: -, status: hypothesis, text: "| `fPlayerDeathReloadTime` | f | 4.0 | 0x00014c4d |"}
  - {target: -, status: hypothesis, text: "| `fPotionGoldValueMult` | f | 0.44999998807907104 | 0x00014690 |"}
  - {target: -, status: hypothesis, text: "| `sFavoredAttributes` | s | 'Choose your 2 favored attributes. You will gain +5 to each one.' | 0x000cd59a |"}
  - {target: -, status: hypothesis, text: "| `sMajorSkills` | s | 'Choose your 7 major skills. You will start at 25 (Apprentice Level) in each one.' | 0x000cd599 |"}
  - {target: -, status: hypothesis, text: "| `sNoSleepInOwnedBed` | s | 'You cannot sleep in an owned bed.' | 0x000cd598 |"}
  - {target: -, status: hypothesis, text: "| `sNoTalkFleeing` | s | 'is fleeing.' | 0x000cd593 |"}
  - {target: -, status: hypothesis, text: "| `sSpecialization` | s | 'Choose your Specialization. Specialized skills get +10 and increase faster.' | 0x000cd591 |"}
  - {target: -, status: hypothesis, text: "| `fPersuasionReactionDislike` | f | -50.0 | 0x000cd4bd |"}
  - {target: -, status: hypothesis, text: "| `fPersuasionReactionHate` | f | -150.0 | 0x000cd4bc |"}
  - {target: -, status: hypothesis, text: "| `fMaxArmorRating` | f | 85.0 | 0x000cd4ba |"}
  - {target: -, status: hypothesis, text: "| `fRechargeGoldMult` | f | 1.0 | 0x000cd41f |"}
  - {target: -, status: hypothesis, text: "| `fPerkSneakAttackMarksmanApprenticeMult` | f | 3.0 | 0x000cd3f8 |"}
  - {target: -, status: hypothesis, text: "| `fPerkSneakAttackMarksmanExpertMult` | f | 3.0 | 0x000cd3f7 |"}
  - {target: -, status: hypothesis, text: "| `fPerkSneakAttackMarksmanJourneymanMult` | f | 3.0 | 0x000cd3f6 |"}
  - {target: -, status: hypothesis, text: "| `fPerkSneakAttackMarksmanMasterMult` | f | 3.0 | 0x000cd3f5 |"}
  - {target: -, status: hypothesis, text: "| `fPerkSneakAttackMarksmanNoviceMult` | f | 2.0 | 0x000cd3f4 |"}
  - {target: -, status: hypothesis, text: "| `sSuccessfulSneakAttackEnd` | s | 'x damage!' | 0x000cd3f3 |"}
  - {target: -, status: hypothesis, text: "| `fSunMinimumGlareScale` | f | 0.17499999701976776 | 0x000cd3ee |"}
  - {target: -, status: hypothesis, text: "| `fStarsRotateZAxis` | f | 0.9986000061035156 | 0x000cd3ed |"}
  - {target: -, status: hypothesis, text: "| `fStarsRotateDays` | f | 1.9793000221252441 | 0x000cd3ec |"}
  - {target: -, status: hypothesis, text: "| `fStarsRotateYAxis` | f | 0.9724000096321106 | 0x000cd3eb |"}
  - {target: -, status: hypothesis, text: "| `fStarsRotateXAxis` | f | 0.0027000000700354576 | 0x000cd3ea |"}
  - {target: -, status: hypothesis, text: "| `fSunAlphaTransTime` | f | 0.5 | 0x000cd3e9 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor15` | s | 'Satin Blonde' | 0x000cd3e0 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor14` | s | 'Grey' | 0x000cd3df |"}
  - {target: -, status: hypothesis, text: "| `sHairColor13` | s | 'Dark Brown' | 0x000cd3de |"}
  - {target: -, status: hypothesis, text: "| `sHairColor12` | s | 'Blue Black' | 0x000cd3dd |"}
  - {target: -, status: hypothesis, text: "| `sHairColor11` | s | 'Mahogany' | 0x000cd3dc |"}
  - {target: -, status: hypothesis, text: "| `sHairColor10` | s | 'Bright Copper' | 0x000cd3db |"}
  - {target: -, status: hypothesis, text: "| `sHairColor9` | s | 'Golden Blonde' | 0x000cd3da |"}
  - {target: -, status: hypothesis, text: "| `sHairColor8` | s | 'Copper' | 0x000cd3d9 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor7` | s | 'Auburn' | 0x000cd3d8 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor6` | s | 'Cool Brown' | 0x000cd3d7 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor5` | s | 'Light Brown' | 0x000cd3d6 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor4` | s | 'Rose Blonde' | 0x000cd3d5 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor3` | s | 'Bright Blonde' | 0x000cd3d4 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor2` | s | 'Black' | 0x000cd3d3 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor1` | s | 'Charcoal' | 0x000cd3d2 |"}
  - {target: -, status: hypothesis, text: "| `sHairColor0` | s | 'Bright Grey' | 0x000cd3d1 |"}
  - {target: -, status: hypothesis, text: "| `fDyingTimer` | f | 2.0 | 0x000cd32a |"}
  - {target: -, status: hypothesis, text: "| `fMagicCostScale` | f | 1.2799999713897705 | 0x000cd320 |"}
  - {target: -, status: hypothesis, text: "| `sMiscNumPlacesDiscovered` | s | 'Places Found: ' | 0x000cd2d5 |"}
  - {target: -, status: hypothesis, text: "| `fHandReachMult` | f | 0.6000000238418579 | 0x000cc1e4 |"}
  - {target: -, status: hypothesis, text: "| `fBribeScale` | f | 1.0 | 0x000cb61f |"}
  - {target: -, status: hypothesis, text: "| `fDifficultyDamageMultiplier` | f | 5.0 | 0x000cad59 |"}
  - {target: -, status: hypothesis, text: "| `sNoFastTravelCombat` | s | 'You cannot fast travel with enemies nearby.' | 0x000ca0f6 |"}
  - {target: -, status: hypothesis, text: "| `fMagicFogOptimalDistance` | f | 1000.0 | 0x000c9fc2 |"}
  - {target: -, status: hypothesis, text: "| `fMagicFogMaximumDistance` | f | 2000.0 | 0x000c9fc1 |"}
  - {target: -, status: hypothesis, text: "| `iPCStartSpellSkillLevel` | i | 25 | 0x000c8bc7 |"}
  - {target: -, status: hypothesis, text: "| `fSneakRunningMult` | f | 1.2999999523162842 | 0x000c89ab |"}
  - {target: -, status: hypothesis, text: "| `sReturnToMainMenu` | s | 'Return to the main menu? Unsaved data will be lost.' | 0x000c7959 |"}
  - {target: -, status: hypothesis, text: "| `fLowLevelNPCBaseHealthMult` | f | 0.4000000059604645 | 0x000c7913 |"}
  - {target: -, status: hypothesis, text: "| `iLowLevelNPCMaxLevel` | i | 4 | 0x000c7912 |"}
  - {target: -, status: hypothesis, text: "| `iNPCBasePerLevelHealthMult` | i | 4 | 0x000c7911 |"}
  - {target: -, status: hypothesis, text: "| `fChase3rdPersonXYMult` | f | 4.0 | 0x000c761c |"}
  - {target: -, status: hypothesis, text: "| `fDamageWeaponConditionMult` | f | 0.5 | 0x000c7618 |"}
  - {target: -, status: hypothesis, text: "| `fDamageWeaponConditionBase` | f | 0.5 | 0x000c7617 |"}
  - {target: -, status: hypothesis, text: "| `sSoulGemTooSmall` | s | 'There is no Soul Gem in your inventory large enough to capture the soul.' | 0x000c58cf |"}
  - {target: -, status: hypothesis, text: "| `fBribeBase` | f | 2.0 | 0x000c529a |"}
  - {target: -, status: hypothesis, text: "| `fCrimeAlarmRespMult` | f | 2.0 | 0x000c4a28 |"}
  - {target: -, status: hypothesis, text: "| `iCrimeGoldAttackMin` | i | 500 | 0x000c4a27 |"}
  - {target: -, status: hypothesis, text: "| `fMagicDiseaseTransferMult` | f | 0.15000000596046448 | 0x000c4286 |"}
  - {target: -, status: hypothesis, text: "| `fSunReduceGlareSpeed` | f | 6.0 | 0x000c4282 |"}
  - {target: -, status: hypothesis, text: "| `sMonthMidYear` | s | 'Mid-Year' | 0x000c4262 |"}
  - {target: -, status: hypothesis, text: "| `sMonthRainsHand` | s | \"Rain's Hand\" | 0x000c4261 |"}
  - {target: -, status: hypothesis, text: "| `sMonthHeartFire` | s | 'Heartfire' | 0x000c4260 |"}
  - {target: -, status: hypothesis, text: "| `sNoWaitInCombat` | s | 'You cannot wait when enemies are nearby.' | 0x000c01ab |"}
  - {target: -, status: hypothesis, text: "| `fWortcraftChanceLuckDenom` | f | 0.0 | 0x000c01aa |"}
  - {target: -, status: hypothesis, text: "| `fWortcraftChanceIntDenom` | f | 0.0 | 0x000c01a9 |"}
  - {target: -, status: hypothesis, text: "| `fNPCGeneticVariation` | f | 0.5 | 0x00073433 |"}
  - {target: -, status: hypothesis, text: "| `fDamageToWeaponPercentage` | f | 0.05999999865889549 | 0x0009417e |"}
  - {target: -, status: hypothesis, text: "| `fPickPocketActorSkillBase` | f | 40.0 | 0x00094046 |"}
  - {target: -, status: hypothesis, text: "| `fPickPocketAmountMult` | f | -0.10000000149011612 | 0x00094045 |"}
  - {target: -, status: hypothesis, text: "| `fNPCAttributeHealthMult` | f | 0.5 | 0x00094042 |"}
  - {target: -, status: hypothesis, text: "| `iPerkBlockStaggerChance` | i | 25 | 0x00089000 |"}
  - {target: -, status: hypothesis, text: "| `fCombatSpeakHitThreshold` | f | 0.10000000149011612 | 0x00088fff |"}
  - {target: -, status: hypothesis, text: "| `fCombatSpeakHitChance` | f | 0.20000000298023224 | 0x00088ffe |"}
  - {target: -, status: hypothesis, text: "| `fCombatSpeakPowerAttackChance` | f | 1.0 | 0x00088ffd |"}
  - {target: -, status: hypothesis, text: "| `fVanityModeAutoDelay` | f | 120.0 | 0x0007be55 |"}
  - {target: -, status: hypothesis, text: "| `fSecundaSpeed` | f | 0.30000001192092896 | 0x000711b6 |"}
  - {target: -, status: hypothesis, text: "| `fFatigueJumpMult` | f | 0.0 | 0x0006ee21 |"}
  - {target: -, status: hypothesis, text: "| `fFatigueJumpBase` | f | 30.0 | 0x0006ee20 |"}
  - {target: -, status: hypothesis, text: "| `fJumpFallTimeMult` | f | 80.0 | 0x0006ee1f |"}
  - {target: -, status: hypothesis, text: "| `fJumpHeightMax` | f | 164.0 | 0x0006ee1e |"}
  - {target: -, status: hypothesis, text: "| `fJumpDoubleMult` | f | 0.0 | 0x0006ee1d |"}
  - {target: -, status: hypothesis, text: "| `fPersuasionCurve` | f | 1.2999999523162842 | 0x0006e6ab |"}
  - {target: -, status: hypothesis, text: "| `fMagicCasterSkillCostMult` | f | 1.2000000476837158 | 0x0006c64d |"}
  - {target: -, status: hypothesis, text: "| `fMagicCasterSkillCostBase` | f | 0.20000000298023224 | 0x0006c64c |"}
  - {target: -, status: hypothesis, text: "| `fInfamyBountyMod` | f | 500.0 | 0x0006c64b |"}
  - {target: -, status: hypothesis, text: "| `sUnequipItemOnPlayer` | s | 'was unequipped on you' | 0x0006c174 |"}
  - {target: -, status: hypothesis, text: "| `sTravelQuestion` | s | 'Travel to' | 0x0006c173 |"}
  - {target: -, status: hypothesis, text: "| `sPlayerLeavingBorderRegion` | s | 'You cannot go that way. Turn back.' | 0x0006c172 |"}
  - {target: -, status: hypothesis, text: "| `sOpenWithKey` | s | 'Door opened with ' | 0x0006c171 |"}
  - {target: -, status: hypothesis, text: "| `sNoWaitUnderWater` | s | 'You cannot wait while underwater.' | 0x0006c170 |"}
  - {target: -, status: hypothesis, text: "| `sNoWaitHostilActorsNear` | s | 'You cannot wait when enemies are nearby.' | 0x0006c16f |"}
  - {target: -, status: hypothesis, text: "| `sNoSleepHostilActorsNear` | s | 'You cannot sleep with enemies nearby.' | 0x0006c16e |"}
  - {target: -, status: hypothesis, text: "| `sNoSleepCombat` | s | 'You cannot sleep with enemies nearby.' | 0x0006c16d |"}
  - {target: -, status: hypothesis, text: "| `sLoadWhilePlaying` | s | 'Are you sure you want to load this game? All unsaved progress will be lost.' | 0x0006c16c |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp11` | s | \"Being smart doesn't hurt. And a little luck now and then is nice. But the key is patience and hard work.\" | 0x0006c16b |"}
  - {target: -, status: hypothesis, text: "| `sLevelDoneWarning` | s | 'You need to finish distributing attribute points before leaving.' | 0x0006c16a |"}
  - {target: -, status: hypothesis, text: "| `sLevelDefault` | s | \"The results of hard work and dedication always look like luck. But you know you've earned every ounce of your success.\" | 0x0006c169 |"}
  - {target: -, status: hypothesis, text: "| `sDiscoveredText` | s | 'You found' | 0x0006c168 |"}
  - {target: -, status: hypothesis, text: "| `sContinueText` | s | 'Continue Playing?' | 0x0006c167 |"}
  - {target: -, status: hypothesis, text: "| `sCanNotTrainHigher` | s | 'This character cannot help you train any higher.' | 0x0006c166 |"}
  - {target: -, status: hypothesis, text: "| `sCanNotReadBood` | s | 'You cannot read when enemies are nearby.' | 0x0006c165 |"}
  - {target: -, status: hypothesis, text: "| `sCanNotEquipSoulGem` | s | 'You cannot recharge enchanted items during combat.' | 0x0006c164 |"}
  - {target: -, status: hypothesis, text: "| `sCanNotEquipRepairHammer` | s | 'You cannot repair items when enemies are nearby.' | 0x0006c163 |"}
  - {target: -, status: hypothesis, text: "| `sCanNotEquipAlchemy` | s | 'You cannot create potions when enemies are nearby.' | 0x0006c162 |"}
  - {target: -, status: hypothesis, text: "| `sAddItemtoInventoryText` | s | 'removed.' | 0x0006c161 |"}
  - {target: -, status: hypothesis, text: "| `sAddItemtoInventory` | s | 'added.' | 0x0006c160 |"}
  - {target: -, status: hypothesis, text: "| `fMagicFatigueDrainBase` | f | 1.0 | 0x0006b346 |"}
  - {target: -, status: hypothesis, text: "| `fMagicFatigueDrainMult` | f | 0.0 | 0x0006b345 |"}
  - {target: -, status: hypothesis, text: "| `fCombatGiantCreatureReachMult` | f | 2.200000047683716 | 0x000699ff |"}
  - {target: -, status: hypothesis, text: "| `fFightFriendDispBase` | f | -25.0 | 0x00068dc7 |"}
  - {target: -, status: hypothesis, text: "| `fAutoDoorActivateDistance` | f | 150.0 | 0x000685a5 |"}
  - {target: -, status: hypothesis, text: "| `fFatigueCastBase` | f | 1.0 | 0x00067dcb |"}
  - {target: -, status: hypothesis, text: "| `sMagicDescription` | s | 'Allows you to progress more quickly in these skills as you use them: Alchemy, Alteration, Conjuration, Destruction, Illusion, Mysticism, Restoration.' | 0x00067c4f |"}
  - {target: -, status: hypothesis, text: "| `sStealthDescription` | s | 'Allows you to progress more quickly in these skills as you use them: Acrobatics, Light Armor, Marksman, Mercantile, Security, Sneak, Speechcraft.' | 0x00067c4e |"}
  - {target: -, status: hypothesis, text: "| `sCombatDescription` | s | 'Allows you to progress more quickly in these skills as you use them: Armorer, Athletics, Blade, Block, Blunt, Hand to Hand, Heavy Armor.' | 0x00067c4d |"}
  - {target: -, status: hypothesis, text: "| `fClothingJewelryScale` | f | 0.10000000149011612 | 0x00066a2e |"}
  - {target: -, status: hypothesis, text: "| `fClothingClassScale` | f | 3.0 | 0x00066a2d |"}
  - {target: -, status: hypothesis, text: "| `iMapMarkerVisibleDistance` | i | 12000 | 0x00064f96 |"}
  - {target: -, status: hypothesis, text: "| `iMapMarkerRevealDistance` | i | 1800 | 0x00064f95 |"}
  - {target: -, status: hypothesis, text: "| `sNoWaitWhileAlarmSounding` | s | 'You cannot wait while guards are coming.' | 0x000624e6 |"}
  - {target: -, status: hypothesis, text: "| `sNoSoulInGem` | s | 'This Soul Gem is empty. You can only equip a Soul Gem that has a soul in it.' | 0x000624e5 |"}
  - {target: -, status: hypothesis, text: "| `sNoSoul` | s | 'You need to select a Soul Gem filled with a soul to enchant an object.' | 0x000624e4 |"}
  - {target: -, status: hypothesis, text: "| `sNoFastTravelScriptBlock` | s | 'Fast travel is currently unavailable from this location.' | 0x000624e3 |"}
  - {target: -, status: hypothesis, text: "| `sLowSoul` | s | 'Enchantment is too strong for this soul gem.' | 0x000624e2 |"}
  - {target: -, status: hypothesis, text: "| `sKeyLocked` | s | 'That key cannot be remapped.' | 0x000624e1 |"}
  - {target: -, status: hypothesis, text: "| `sDropEquippedItemWarning` | s | 'You cannot drop an equiped item until you complete your current action.' | 0x000624e0 |"}
  - {target: -, status: hypothesis, text: "| `sAnimationCanNotUnequip` | s | 'You cannot change weapons while attacking.' | 0x000624df |"}
  - {target: -, status: hypothesis, text: "| `fActorSwimBreathMult` | f | 0.30000001192092896 | 0x0018afd3 |"}
  - {target: -, status: hypothesis, text: "| `fActorSwimBreathBase` | f | 4.0 | 0x0018afd2 |"}
  - {target: -, status: hypothesis, text: "| `fMagicExplosionAgilityMult` | f | 0.5 | 0x0018a808 |"}
  - {target: -, status: hypothesis, text: "| `sOverEncumbered` | s | 'You are over-encumbered.' | 0x00185e30 |"}
  - {target: -, status: hypothesis, text: "| `fTrainingCostMult` | f | 10.0 | 0x001193d4 |"}
  - {target: -, status: hypothesis, text: "| `fStatsHealthStartMult` | f | 1.0 | 0x000ffa81 |"}
  - {target: -, status: hypothesis, text: "| `iLowResponsiblityLevel` | i | 30 | 0x000f5839 |"}
  - {target: -, status: hypothesis, text: "| `fPersuasionMod` | f | 0.30000001192092896 | 0x0009e654 |"}
  - {target: -, status: hypothesis, text: "| `fBribeCurve` | f | 0.75 | 0x0009e653 |"}
  - {target: -, status: hypothesis, text: "| `fNPCBaseMagickaMult` | f | 1.5 | 0x0009e642 |"}
  - {target: -, status: hypothesis, text: "| `fPCBaseMagickaMult` | f | 1.0 | 0x0009e62f |"}
  - {target: -, status: hypothesis, text: "| `fActorArmorDesirabilityDamageMult` | f | 0.0 | 0x00097000 |"}
  - {target: -, status: hypothesis, text: "| `fIdleChatterCommentTimer` | f | 100.0 | 0x00096fff |"}
  - {target: -, status: hypothesis, text: "| `sStrengthDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c44c |"}
  - {target: -, status: hypothesis, text: "| `sWillPowerDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c44b |"}
  - {target: -, status: hypothesis, text: "| `sPersonalityDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c44a |"}
  - {target: -, status: hypothesis, text: "| `sLuckDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c449 |"}
  - {target: -, status: hypothesis, text: "| `sIntellegenceDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c448 |"}
  - {target: -, status: hypothesis, text: "| `sEnduranceDescription` | s | 'MESSAGE' | 0x0005c447 |"}
  - {target: -, status: hypothesis, text: "| `fSpellmakingGoldMult` | f | 3.0 | 0x0005c06c |"}
  - {target: -, status: hypothesis, text: "| `fHandFatigueDamageMult` | f | 0.5 | 0x0005c006 |"}
  - {target: -, status: hypothesis, text: "| `fHandFatigueDamageBase` | f | 1.0 | 0x0005c005 |"}
  - {target: -, status: hypothesis, text: "| `fActorTeleportFadeSeconds` | f | 1.0 | 0x00037b23 |"}
  - {target: -, status: hypothesis, text: "| `fMagickaReturnMult` | f | 0.019999999552965164 | 0x00037b22 |"}
  - {target: -, status: hypothesis, text: "| `fMagickaReturnBase` | f | 0.75 | 0x00037b21 |"}
  - {target: -, status: hypothesis, text: "| `fSneakLightMult` | f | 1.399999976158142 | 0x0009f902 |"}
  - {target: -, status: hypothesis, text: "| `fMagicSpellLevelMasterMin` | f | 399.5 | 0x00060362 |"}
  - {target: -, status: hypothesis, text: "| `fMagicSpellLevelExpertMin` | f | 149.5 | 0x00060361 |"}
  - {target: -, status: hypothesis, text: "| `fMagicSpellLevelJourneymanMin` | f | 62.5 | 0x00060360 |"}
  - {target: -, status: hypothesis, text: "| `fMagicSpellLevelApprenticeMin` | f | 25.5 | 0x0006035f |"}
  - {target: -, status: hypothesis, text: "| `iCrimeGoldStealHorse` | i | 250 | 0x00047acc |"}
  - {target: -, status: hypothesis, text: "| `sAgilityDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0004f65c |"}
  - {target: -, status: hypothesis, text: "| `sAnimationCanNotEquipWeapon` | s | 'You cannot change weapons while attacking.' | 0x0004f65b |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescWillpower` | s | 'Affects how quickly you regenerate Magicka, and how much Fatigue you have. Governs the skills of Destruction, Alteration, and Restoration.' | 0x0004f65a |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescStrength` | s | 'Affects how much you can carry, how much Fatigue you have, and how much damage you can do with melee weapons such as swords and axes. Governs the skills of Blunt, Blade, and Hand to Hand.' | 0x0004f659 |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescSpeed` | s | 'Determines how fast you move. Governs the skills of Athletics, Light Armor, and Acrobatics.' | 0x0004f658 |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescPersonality` | s | 'Affects how much people like you, which leads to better information-gathering. Governs the skills of Speechcraft, Mercantile, and Illusion.' | 0x0004f657 |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescLuck` | s | 'Luck has an effect on everything you do, but governs no skills.' | 0x0004f656 |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescIntelligence` | s | 'Affects your total Magicka and magic use. Governs the skills of Alchemy, Conjuration, and Mysticism.' | 0x0004f655 |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescEndurance` | s | 'Affects how much Fatigue you have, your Health, and how much your Health will increase when you sleep and raise levels. Governs the skills of Block, Armorer, and Heavy Armor.' | 0x0004f654 |"}
  - {target: -, status: hypothesis, text: "| `sAttributeDescAgility` | s | 'Affects your ability to maneuver and balance, your total Fatigue, and damage done by bows. Governs the skills of Security, Sneak, and Marksman.' | 0x0004f653 |"}
  - {target: -, status: hypothesis, text: "| `fAIDefaultAttackDuringRecoilStaggerBonus` | f | 30.0 | 0x0004f124 |"}
  - {target: -, status: hypothesis, text: "| `fSneakSkillMult` | f | 0.5 | 0x0004ce38 |"}
  - {target: -, status: hypothesis, text: "| `fSneakSoundLosMult` | f | 1.0 | 0x0004ce37 |"}
  - {target: -, status: hypothesis, text: "| `fSneakBaseValue` | f | -25.0 | 0x0004ce36 |"}
  - {target: -, status: hypothesis, text: "| `fSneakMaxDistance` | f | 1500.0 | 0x0004cad4 |"}
  - {target: -, status: hypothesis, text: "| `sDerivedAttributeDescMagicka` | s | 'Casting spells uses Magicka. Magicka regenerates based on your Willpower. Sleeping, potions or spells can restore your Magicka.' | 0x0004b6db |"}
  - {target: -, status: hypothesis, text: "| `sDerivedAttributeDescHealth` | s | 'The amount of damage you can take. Sleeping, potions or spells can restore your Health.' | 0x0004b6da |"}
  - {target: -, status: hypothesis, text: "| `sDerivedAttributeDescFatigue` | s | 'Fatigue is how tired you are. Low Fatigue hurts your effectiveness, especially when doing melee attacks. Fatigue returns faster if you are walking. ' | 0x0004b6d9 |"}
  - {target: -, status: hypothesis, text: "| `sDerivedAttributeDescEncumbrance` | s | 'Represents the total weight you can carry. When full, you cannot move until you drop some items.' | 0x0004b6d8 |"}
  - {target: -, status: hypothesis, text: "| `fWeatherTransMax` | f | 0.9900000095367432 | 0x000493bb |"}
  - {target: -, status: hypothesis, text: "| `fSneakTargetInCombatBonus` | f | 25.0 | 0x00047989 |"}
  - {target: -, status: hypothesis, text: "| `fSneakTargetAttackBonus` | f | 100.0 | 0x0003c395 |"}
  - {target: -, status: hypothesis, text: "| `fSneakBootWeightMult` | f | 1.0 | 0x0003c176 |"}
  - {target: -, status: hypothesis, text: "| `fSneakBootWeightBase` | f | 14.0 | 0x0003c175 |"}
  - {target: -, status: hypothesis, text: "| `sHitParticleMetal` | s | 'Effects\\\\metalSparks.NIF' | 0x0003e28c |"}
  - {target: -, status: hypothesis, text: "| `sHitParticleWood` | s | 'Effects\\\\woodDustCloud.NIF' | 0x0003e28b |"}
  - {target: -, status: hypothesis, text: "| `sHitParticleStone` | s | 'Effects\\\\stoneDustCloud.NIF' | 0x0003e28a |"}
  - {target: -, status: hypothesis, text: "| `fEnchantmentGoldMult` | f | 10.0 | 0x0003d069 |"}
  - {target: -, status: hypothesis, text: "| `fAISocialchanceForConversation` | f | 100.0 | 0x0003a8f6 |"}
  - {target: -, status: hypothesis, text: "| `sNoSoulGem` | s | 'You need a Soul Gem.' | 0x00037e8c |"}
  - {target: -, status: hypothesis, text: "| `sNoMortor` | s | 'You need a Mortar and Pestle to make potions.' | 0x00037e8b |"}
  - {target: -, status: hypothesis, text: "| `sNoLockPickKey` | s | 'You need a lockpick or the key.' | 0x00037e8a |"}
  - {target: -, status: hypothesis, text: "| `sNoLockPick` | s | 'You have no lockpicks.' | 0x00037e89 |"}
  - {target: -, status: hypothesis, text: "| `sNoHammer` | s | 'You need more hammers.' | 0x00037e88 |"}
  - {target: -, status: hypothesis, text: "| `sImpossibleLock` | s | 'This lock cannot be picked. You need a key.' | 0x00037e87 |"}
  - {target: -, status: hypothesis, text: "| `sCanNotTrainAnymore` | s | 'You have reached your training limit for your current level.' | 0x00037e86 |"}
  - {target: -, status: hypothesis, text: "| `iDeathDropWeaponChance` | i | 100 | 0x0003fd40 |"}
  - {target: -, status: hypothesis, text: "| `fPathAvoidanceCreatureIntLimit` | f | 25.0 | 0x00033e6f |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp20` | s | \"By superhuman effort, you can avoid slipping backwards for a while. But one day, you'll lose a step, or drop a beat, or miss a detail... and you'll be gone forever.\" | 0x0001e6a1 |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp17` | s | \"Life isn't over. You can still get smarter, or cleverer, or more experienced, or meaner... but your body and soul just aren't going to get any younger.\" | 0x0001e6a0 |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp12` | s | \"You can't believe how easy it is. You just have to go... a little crazy. And then, suddenly, it all makes sense, and everything you do turns to gold.\" | 0x0001e69f |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp4` | s | \"You've done things the hard way. But without taking risks, taking responsibility for failure... how could you have understood?\" | 0x0001e69e |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp6` | s | \"You've learned a lot about Cyrodiil... and about yourself. It's hard to believe how ignorant you were, but now you have so much more to learn.\" | 0x0001e69d |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp19` | s | \"You're really good. Maybe the best. And that's why it's so hard to get better. But you just keep trying, because that's the way you are.\" | 0x0001e69c |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp18` | s | \"With the life you've been living, the punishment your body has taken... there are limits, and maybe you've reached them. Is this what it's like to grow old?\" | 0x0001e69b |"}
  - {target: -, status: hypothesis, text: "| `sLevelUp15` | s | \"Now you just stay at your peak as long as you can. There's no one stronger in Tamriel, but there's always someone younger... a new challenger.\" | 0x0001e69a |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker03HeadingDelta` | f | -1.5707999467849731 | 0x0001d5c8 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker03DeltaZ` | f | -56.49599838256836 | 0x0001d5c7 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker03DeltaY` | f | 75.51640319824219 | 0x0001d5c6 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker03DeltaX` | f | 2.5827999114990234 | 0x0001d5c5 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker04HeadingDelta` | f | -0.0 | 0x0001d5c4 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker04DeltaZ` | f | -56.49599838256836 | 0x0001d5c3 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker04DeltaY` | f | 108.77040100097656 | 0x0001d5c2 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker04DeltaX` | f | 2.5827999114990234 | 0x0001d5c1 |"}
  - {target: -, status: hypothesis, text: "| `fFightAggrBase` | f | -55.0 | 0x00016595 |"}
  - {target: -, status: hypothesis, text: "| `fMoveWeightMax` | f | 150.0 | 0x00016594 |"}
  - {target: -, status: hypothesis, text: "| `fMoveSneakMult` | f | 0.6000000238418579 | 0x00016593 |"}
  - {target: -, status: hypothesis, text: "| `fAITrespassWarningTimer` | f | 30.0 | 0x00005682 |"}
  - {target: -, status: hypothesis, text: "| `fAIDefaultBlockNoAttackMult` | f | 1.0 | 0x000038c4 |"}
  - {target: -, status: hypothesis, text: "| `fAIDefaultBlockDuringAttackMult` | f | 2.0 | 0x000038c3 |"}
  - {target: -, status: hypothesis, text: "| `fAIDefaultAttackSkillMult` | f | 20.0 | 0x000038c2 |"}
  - {target: -, status: hypothesis, text: "| `fAIDefaultBlockSkillMult` | f | 20.0 | 0x000038c1 |"}
  - {target: -, status: hypothesis, text: "| `iAIDefaultBlockChance` | i | 30 | 0x000038c0 |"}
  - {target: -, status: hypothesis, text: "| `iAIDefaultAttackChance` | i | 40 | 0x000038bf |"}
  - {target: -, status: hypothesis, text: "| `fMoveNoWeaponMult` | f | 1.100000023841858 | 0x000038bd |"}
  - {target: -, status: hypothesis, text: "| `fMoveEncumEffect` | f | 0.4000000059604645 | 0x000038bc |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker13HeadingDelta` | f | -0.0 | 0x000313aa |"}
  - {target: -, status: hypothesis, text: "| `iCrimeAlarmRecDistance` | i | 4000 | 0x0002be94 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker02HeadingDelta` | f | 1.5707999467849731 | 0x0002d31c |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker14HeadingDelta` | f | 3.1415998935699463 | 0x0002b7e6 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker12HeadingDelta` | f | 1.5707999467849731 | 0x0002b7e5 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker11HeadingDelta` | f | -1.5707999467849731 | 0x0002b7e4 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker01HeadingDelta` | f | -1.5707999467849731 | 0x0002b7cb |"}
  - {target: -, status: hypothesis, text: "| `fKnockdownDamageMult` | f | 0.30000001192092896 | 0x0002b576 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker02DeltaZ` | f | -25.163999557495117 | 0x0002b3a2 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker02DeltaY` | f | 70.59410095214844 | 0x0002b3a1 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker02DeltaX` | f | 13.104399681091309 | 0x0002b3a0 |"}
  - {target: -, status: hypothesis, text: "| `fFirstPersonCameraMult` | f | 0.5 | 0x0002b37e |"}
  - {target: -, status: hypothesis, text: "| `iArmorWeightHelmet` | i | 10 | 0x0002b37c |"}
  - {target: -, status: hypothesis, text: "| `iArmorWeightShield` | i | 20 | 0x0002b37b |"}
  - {target: -, status: hypothesis, text: "| `fCombatSoundArmorPct` | f | 0.8999999761581421 | 0x0002b37a |"}
  - {target: -, status: hypothesis, text: "| `fCombatSoundFleshPct` | f | 0.8999999761581421 | 0x0002b379 |"}
  - {target: -, status: hypothesis, text: "| `fCombatSoundWeaponPct` | f | 0.8999999761581421 | 0x0002b378 |"}
  - {target: -, status: hypothesis, text: "| `fFatigueMult` | f | 0.5 | 0x0002a0cd |"}
  - {target: -, status: hypothesis, text: "| `fFatigueBase` | f | 1.0 | 0x0002a0cc |"}
  - {target: -, status: hypothesis, text: "| `fPowerAttackFatiguePenalty` | f | 5.0 | 0x0002a0cb |"}
  - {target: -, status: hypothesis, text: "| `fHandHealthMax` | f | 15.0 | 0x0002a0ca |"}
  - {target: -, status: hypothesis, text: "| `fAIPowerAttackRecoilBonus` | f | 25.0 | 0x0002a0c7 |"}
  - {target: -, status: hypothesis, text: "| `fDamageWeaponMult` | f | 0.5 | 0x0002a0c5 |"}
  - {target: -, status: hypothesis, text: "| `fDamagePowerAttackBonus` | f | 2.5 | 0x0002a0c4 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker14DeltaX` | f | 2.4809000492095947 | 0x00029906 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker14DeltaY` | f | 57.357200622558594 | 0x00029902 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker14DeltaZ` | f | -28.947999954223633 | 0x00029901 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker11DeltaX` | f | 2.606800079345703 | 0x000298fc |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker11DeltaY` | f | 53.96099853515625 | 0x000298f4 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker11DeltaZ` | f | -28.947999954223633 | 0x000298f3 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker13DeltaX` | f | 2.7927000522613525 | 0x000298f1 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker13DeltaY` | f | 57.417301177978516 | 0x000298ef |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker13DeltaZ` | f | -28.947999954223633 | 0x000298ed |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker12DeltaX` | f | 2.6668999195098877 | 0x000298ec |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker12DeltaY` | f | 53.649200439453125 | 0x000298eb |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker12DeltaZ` | f | -28.947999954223633 | 0x000298ea |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker01DeltaX` | f | -7.991700172424316 | 0x000298e5 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker01DeltaY` | f | 71.36869812011719 | 0x000298e2 |"}
  - {target: -, status: hypothesis, text: "| `fFurnitureMarker01DeltaZ` | f | -25.163999557495117 | 0x000298e0 |"}
  - {target: -, status: hypothesis, text: "| `fSpeechDelay` | f | 0.10999999940395355 | 0x000287a7 |"}
  - {target: -, status: hypothesis, text: "| `fDispActorPerMult` | f | 1.5 | 0x000287a6 |"}
  - {target: -, status: hypothesis, text: "| `fDispTargetPerMult` | f | 0.5 | 0x000287a5 |"}
  - {target: -, status: hypothesis, text: "| `fDispTargetFactionRankBase` | f | 1.0 | 0x000287a4 |"}
  - {target: -, status: hypothesis, text: "| `fCombatHitConeAngle` | f | 35.0 | 0x000287a3 |"}
  - {target: -, status: hypothesis, text: "| `fAIFleeConfBase` | f | 30.0 | 0x000287a2 |"}
  - {target: -, status: hypothesis, text: "| `fAIYieldBase` | f | -20.0 | 0x000287a1 |"}
  - {target: -, status: hypothesis, text: "| `fAIFleeHealthMult` | f | 10.0 | 0x000287a0 |"}
  - {target: -, status: hypothesis, text: "| `fFatigueBlockSkillMult` | f | 0.0 | 0x00027f9e |"}
  - {target: -, status: hypothesis, text: "| `fFatigueBlockSkillBase` | f | 20.0 | 0x00027f9d |"}
  - {target: -, status: hypothesis, text: "| `fKnockdownChance` | f | 0.30000001192092896 | 0x00027f9c |"}
  - {target: -, status: hypothesis, text: "| `fRegionGenTexPlacedNotMatch` | f | 1.0 | 0x00027dfd |"}
  - {target: -, status: hypothesis, text: "| `fRegionGenTexPlacedMatch` | f | 1.0 | 0x00027dfc |"}
  - {target: -, status: hypothesis, text: "| `fRegionGenTexGenNotMatch` | f | 0.949999988079071 | 0x00027dfb |"}
  - {target: -, status: hypothesis, text: "| `fRegionGenTexGenMatch` | f | 1.100000023841858 | 0x00027dfa |"}
  - {target: -, status: hypothesis, text: "| `fFatigueReturnMult` | f | 0.0 | 0x0002751d |"}
  - {target: -, status: hypothesis, text: "| `fFatigueAttackWeaponMult` | f | 0.10000000149011612 | 0x0002751c |"}
  - {target: -, status: hypothesis, text: "| `fFatigueAttackWeaponBase` | f | 7.0 | 0x0002751b |"}
  - {target: -, status: hypothesis, text: "| `fFatigueRunMult` | f | 0.0 | 0x000274da |"}
  - {target: -, status: hypothesis, text: "| `fFatigueRunBase` | f | 8.0 | 0x000274d9 |"}
  - {target: -, status: hypothesis, text: "| `fFatigueReturnBase` | f | 10.0 | 0x000274d8 |"}
  - {target: -, status: hypothesis, text: "| `fCombatSpeakAttackChance` | f | 0.07999999821186066 | 0x00024763 |"}
  - {target: -, status: hypothesis, text: "| `fAIMaxHeadTrackDistance` | f | 300.0 | 0x0002466d |"}
  - {target: -, status: hypothesis, text: "| `fAIMaxSmileDistance` | f | 128.0 | 0x0002466c |"}
  - {target: -, status: hypothesis, text: "| `fTreeNearDistanceBase` | f | 512.0 | 0x00023e57 |"}
  - {target: -, status: hypothesis, text: "| `fTreeFarDistanceBase` | f | 8192.0 | 0x00023e55 |"}
  - {target: -, status: hypothesis, text: "| `fMoveCreatureWalkMax` | f | 300.0 | 0x000017e0 |"}
  - {target: -, status: hypothesis, text: "| `fMoveCreatureWalkMin` | f | 5.0 | 0x000008c3 |"}
  - {target: -, status: hypothesis, text: "| `fActorStrengthEncumbranceMult` | f | 5.0 | 0x00010554 |"}
  - {target: -, status: hypothesis, text: "| `fMoveRunMult` | f | 3.0 | 0x000104cc |"}
  - {target: -, status: hypothesis, text: "| `fMoveCharWalkMax` | f | 130.0 | 0x000104ca |"}
  - {target: -, status: hypothesis, text: "| `fMoveCharWalkMin` | f | 90.0 | 0x000104c8 |"}
値表: claims.tsv#42469-42851, targets.tsv

# v773 — `Oblivion.esm` の GMST 実値（read-only 全件抽出）

- 対象: `/mnt/d/re/Oblivion.esm`（277,504,985 B / 264.6 MB、md5 `1d276c84cbefb66cb420150801f49f3d`）。**read-only** で開いた（`open(ESM, "rb")`、書き込み・rename なし）。
- 抽出器: `/mnt/d/re/v773_gmst_extract.py` → 生データ `/mnt/d/re/v773_gmst_all.txt`（392 行）
- 検算器: `/mnt/d/re/v773_compare.py`
- 作成年: 2026-12-09（v773 セッション / RE サブエージェント）

## 事実

### 1. レコード構造（抽出前に実測で確認）

- ファイル先頭 16 B: `TES4` + dataSize=744 + flags=0x00000001 + formID=0x00000000。直後に `HEDR`（= offset 20）。
- **レコード/GRUP ヘッダは 20 B**。レコード = `tag(4) + dataSize(4) + flags(4) + formID(4) + version(2) + unknown(2)`、GRUP = `tag(4) + size(4) + label(4) + type(4) + unknown(4)`。16 B で歩くと先頭レコードで壊れる。
  - 根拠1（実バイト）: offset 20 が `HEDR`。GMST 第1レコードは offset 784 の `GMST`、`EDID` は offset 804 = 784+20。GRUP size 27459 は 20 B ヘッダ込みで `[764, 28223)`。
  - 根拠2（既存実装）: `rust/crates/esm-parser/src/lib.rs:12-36` に `RECORD_HEADER_SIZE=20` / `GROUP_HEADER_SIZE=20` / `SUBRECORD_HEADER_SIZE=6`。
- 最初のトップレベル `GRUP` = **764** = `16 + 744 + 4`。Oblivion の TES4 `dataSize` は実データ量より 4 B 少ない。bytes = `GRUP`+`43 6b 00 00`（size 27459）+`GMST`+type 0。
- サブレコード = `tag(4) + size(u16, 2) + payload`（長さは **u16**。u32 で読むと全 382 件がガードで落ちる）。
- **GMST レコード** = 20 B ヘッダ + `EDID`（editorID、NUL 終端）+ `DATA`（値 4 B、または NUL 終端文字列）。値の型は **editorID の接頭辞** `f`=float32(4B) / `i`=int32(4B) / `s`=NUL 終端文字列。
- 全レコード走査結果: **1,167,016 records / 0 errors**。

### 2. 件数（受入の核）

- **GMST 総数 = 382**（f=243 / i=31 / s=108）。`DATA` 欠落・解析失敗 0 件。
- EXE 登録表（`tmp/re/s50_gmst_full.txt`, 2304 件）と名前一致しない ESM 固有 = **4 件**: `fRegionGenTexGenMatch` / `fRegionGenTexGenNotMatch` / `fRegionGenTexPlacedMatch` / `fRegionGenTexPlacedNotMatch`。

### 3. 優先 GMST の実値（ESM = 実ゲーム値が正）

| editorID | ESM 実値（正） | EXE 登録既定（s50） |
|---|---|---|
| `fPCBaseMagickaMult` | 1.0 | 0.5 |
| `fNPCBaseMagickaMult` | 1.5 | 0.20000000298023224 |
| `fSkillUseFactor` | 0.3499999940395355 | 1.0 |
| `fSkillUseExp` | 1.5 | 1.0 |
| `fSkillUseMinorMult` | 不存在（ESM 未登録） | 1.25 |
| `fSkillUseMajorMult` | 不存在（ESM 未登録） | 0.75 |
| `fSkillUseSpecMult` | 不存在（ESM 未登録） | 0.75 |
| `fPCBaseHealthMult` | 不存在（ESM 未登録） | 2.0 |
| `fNPCHealthMult` | 不存在（ESM 未登録） | 不存在（EXE 未登録） |
| `fNewFormulaFatigueMult` | 不存在（ESM 未登録） | 不存在（EXE 未登録） |
| `fNPCAttributeHealthMult` | 0.5 | 0.5 |
| `iNPCBasePerLevelHealthMult` | 4 | 4 |
| `fLowLevelNPCBaseHealthMult` | 0.4000000059604645 | 0.25 |
| `iLowLevelNPCMaxLevel` | 4 | 3 |
| `fStatsHealthStartMult` | 1.0 | 0.5 |
| `iPCStartSpellSkillLevel` | 25 | 30 |

### 4. 突合（ESM 実値 ⟷ 既定層）

- **v772 の CS 既定値ファイル `tmp/re/v772_research_gmst.md` は本リポジトリに存在しない**（`find . -name '*772*'` = 0 件）。よって CS 既定との突合は後回しとし、ここではリポジトリに既存の **EXE 登録既定層**（`tmp/re/s50_gmst_full.txt` / `tmp/re/s50_gmst_esm2.txt`、事前解析）を基準層として併記する。
- 既存解析 `relcheck_20261029/rel6_gmst3way.md` §2.1 の結論（EXE 登録表と ESM は別レジストリで、ESM が持つ 378 件のうち **226 件 (60%) で値が異なる**）と整合する。

一致（ESM = EXE 登録既定）:

| GMST | ESM 実値 | EXE 既定 |
|---|---|---|
| `fNPCAttributeHealthMult` | 0.5 | 0.5 |
| `iNPCBasePerLevelHealthMult` | 4 | 4 |

不一致（**ESM を正**とする）:

| GMST | ESM 実値 | EXE 既定 |
|---|---|---|
| `fPCBaseMagickaMult` | 1.0 | 0.5 |
| `fNPCBaseMagickaMult` | 1.5 | 0.20000000298023224 |
| `fSkillUseFactor` | 0.3499999940395355 | 1.0 |
| `fSkillUseExp` | 1.5 | 1.0 |
| `fLowLevelNPCBaseHealthMult` | 0.4000000059604645 | 0.25 |
| `iLowLevelNPCMaxLevel` | 4 | 3 |
| `fStatsHealthStartMult` | 1.0 | 0.5 |
| `iPCStartSpellSkillLevel` | 25 | 30 |

ESM 未登録（ESM に無い → EXE 既定が常時有効）:

| GMST | ESM | EXE 既定 |
|---|---|---|
| `fSkillUseMinorMult` | 不存在 | 1.25 |
| `fSkillUseMajorMult` | 不存在 | 0.75 |
| `fSkillUseSpecMult` | 不存在 | 0.75 |
| `fPCBaseHealthMult` | 不存在 | 2.0 |
| `fNPCHealthMult` | 不存在 | 不存在 |
| `fNewFormulaFatigueMult` | 不存在 | 不存在 |

### 5. 全 382 GMST（editorID | 型 | 値 | formID）

| editorID | 型 | 値 | formID |
|---|---|---|---|
| `sMiscSEBounty` | s | 'Shivering Isles Bounty:' | 0x00045d2f |
| `fDialogSpeachDelay` | f | 0.15000000596046448 | 0x000181a5 |
| `fClothingJewelryBase` | f | 5.0 | 0x00018143 |
| `fWeatherFlashDuration` | f | 0.30000001192092896 | 0x0000ce32 |
| `fWeatherFlashAmbient` | f | 0.05000000074505806 | 0x0000ce31 |
| `iMagicMaxPotionsMaster` | i | 4 | 0x0000cbd9 |
| `iMagicMaxPotionsJourneyman` | i | 4 | 0x0000cbd8 |
| `iMagicMaxPotionsExpert` | i | 4 | 0x0000cbd7 |
| `iMagicMaxPotionsApprentice` | i | 4 | 0x0000cbd6 |
| `iMagicMaxPotionsNovice` | i | 4 | 0x0000cbd5 |
| `fAISocialRadiusToTriggerConversation` | f | 1800.0 | 0x0000c6c1 |
| `fMasserAngleFadeEnd` | f | 75.0 | 0x0000c632 |
| `fMasserAngleFadeStart` | f | 60.0 | 0x0000c631 |
| `fMasserAngleShadowEarlyFade` | f | 4.0 | 0x0000c630 |
| `fSecundaAngleShadowEarlyFade` | f | 4.0 | 0x0000c62f |
| `fSecundaAngleFadeStart` | f | 80.0 | 0x0000c62e |
| `fSecundaAngleFadeEnd` | f | 65.0 | 0x0000c62d |
| `iMasserSize` | i | 100 | 0x0000c56c |
| `fSpellCastingDetectionMod` | f | 20.0 | 0x0000c1db |
| `fDistanceProjectileExplosionDetection` | f | 600.0 | 0x0000bde5 |
| `iNumberActorsInCombatPlayer` | i | 10 | 0x0000aa07 |
| `iCrimeGoldJailBreak` | i | 50 | 0x0000aa00 |
| `sVarlaStoneMessage` | s | "You have used a Varla Stone's power to restore your enchanted items' charge, and now it is gone." | 0x0000a9ee |
| `fTorchLightLevelMorning` | f | 0.800000011920929 | 0x0000c3d7 |
| `fTorchLightLevelNight` | f | 0.800000011920929 | 0x0000c3d6 |
| `fLockPickAutoBase` | f | 45.0 | 0x0000c326 |
| `fPickPocketActorSkillMult` | f | 0.6000000238418579 | 0x0000aa93 |
| `fPickPocketMaxChance` | f | 85.0 | 0x0000aa92 |
| `fPickPocketTargetSkillMult` | f | -0.6000000238418579 | 0x0000aa91 |
| `fDetectionSneakLightMod` | f | -5.0 | 0x0000aa64 |
| `fLockPickAutoDifficulty` | f | 0.30000001192092896 | 0x000097a8 |
| `fDetectionCommentTimer` | f | 30.0 | 0x00009709 |
| `fPotionT2AleDurMult` | f | -0.019999999552965164 | 0x00005151 |
| `fPotionT3AleMagMult` | f | -0.019999999552965164 | 0x00005146 |
| `sAddItemtoSpellList` | s | 'added.' | 0x000086c9 |
| `sVampireFeedQuestion` | s | 'What would you like to do with this person?' | 0x000086b7 |
| `iSoulLevelValuePetty` | i | 150 | 0x00007e9b |
| `iSoulLevelValueLesser` | i | 300 | 0x00007e9a |
| `iSoulLevelValueGreater` | i | 1200 | 0x00007e99 |
| `iSoulLevelValueGrand` | i | 1600 | 0x00007e98 |
| `iSoulLevelValueCommon` | i | 800 | 0x00007e97 |
| `fRepairArmorerMult` | f | 1.0 | 0x00007e8c |
| `fSneakSleepBonus` | f | -10.0 | 0x00007e8b |
| `fSkillUseFactor` | f | 0.3499999940395355 | 0x00007e4c |
| `fDamageToArmorPercentage` | f | 9.0 | 0x000052be |
| `iLevItemLevelDifferenceMax` | i | 8 | 0x000052b6 |
| `iLevCreaLevelDifferenceMax` | i | 8 | 0x000052b5 |
| `fDamagePowerAttackForwardBonus` | f | 2.5 | 0x0000525a |
| `fDamagePowerAttackSideBonus` | f | 2.5 | 0x00005259 |
| `fDamagePowerAttackStandBonus` | f | 3.0 | 0x00005258 |
| `fDamagePowerAttackBackBonus` | f | 2.5 | 0x00005257 |
| `fPotionT1RetDurMult` | f | 0.009999999776482582 | 0x000051ab |
| `fPotionT1CalDurMult` | f | 0.009999999776482582 | 0x000051aa |
| `fPotionT1AleMagMult` | f | -0.019999999552965164 | 0x000051a9 |
| `fPotionT1AleDurMult` | f | -0.019999999552965164 | 0x000051a8 |
| `fDamageSkillMult` | f | 1.5 | 0x000051a7 |
| `fDamageStrengthMult` | f | 0.5 | 0x000051a5 |
| `fDamageStrengthBase` | f | 0.75 | 0x000051a4 |
| `fSkillUseExp` | f | 1.5 | 0x000051a1 |
| `iPerkExtraBarterGoldMaster` | i | 500 | 0x0000517f |
| `sLockLevelNameImpossible` | s | 'Needs a key' | 0x0000517e |
| `sCanNotEquipQuestArrows` | s | 'You can not fire this quest arrow.' | 0x00004848 |
| `fImpactShaderMaxMagnitude` | f | 2.0 | 0x00003a04 |
| `fBarterSellBase` | f | -20.0 | 0x00002333 |
| `fAbsorbCoreColorR` | f | 0.949999988079071 | 0x00000f54 |
| `fAbsorbCoreColorG` | f | 0.6399999856948853 | 0x00000f52 |
| `fAbsorbCoreColorB` | f | 0.0 | 0x00000f51 |
| `fAbsorbGlowColorB` | f | 0.0 | 0x00000f50 |
| `fAbsorbGlowColorG` | f | 0.0 | 0x00000f4f |
| `fAbsorbGlowColorR` | f | 0.625 | 0x00000f4e |
| `fDaytimeColorExtension` | f | 1.0 | 0x00014ebb |
| `fLeafRustleAmountSwayInfluence` | f | 0.009999999776482582 | 0x00014eb7 |
| `sEssentialCharacterDown` | s | 'is unconscious.' | 0x00014d3a |
| `fLeafRustleSpeedSwayInfluence` | f | 1.5 | 0x00014c82 |
| `fLeafRustleTimeScale` | f | 0.75 | 0x00014c81 |
| `fLeafRockTimeScale` | f | 1.0 | 0x00014c80 |
| `fLeafRockSpeedSwayInfluence` | f | 0.8500000238418579 | 0x00014c7f |
| `fLeafRockAmountSwayInfluence` | f | 0.009999999776482582 | 0x00014c7e |
| `fTreeWindVariance` | f | 0.05000000074505806 | 0x00014c7d |
| `fMagicLightRadiusBase` | f | 0.0 | 0x00014c75 |
| `fMagicLightHeightOffset` | f | -96.0 | 0x00014c74 |
| `fMagicTelekinesisLiftPowerMult` | f | 1.0 | 0x00014c61 |
| `fMagicTelekinesiDistanceMult` | f | 2.0 | 0x00014c60 |
| `fPlayerDeathReloadTime` | f | 4.0 | 0x00014c4d |
| `fPotionGoldValueMult` | f | 0.44999998807907104 | 0x00014690 |
| `sFavoredAttributes` | s | 'Choose your 2 favored attributes. You will gain +5 to each one.' | 0x000cd59a |
| `sMajorSkills` | s | 'Choose your 7 major skills. You will start at 25 (Apprentice Level) in each one.' | 0x000cd599 |
| `sNoSleepInOwnedBed` | s | 'You cannot sleep in an owned bed.' | 0x000cd598 |
| `sNoTalkFleeing` | s | 'is fleeing.' | 0x000cd593 |
| `sSpecialization` | s | 'Choose your Specialization. Specialized skills get +10 and increase faster.' | 0x000cd591 |
| `fPersuasionReactionDislike` | f | -50.0 | 0x000cd4bd |
| `fPersuasionReactionHate` | f | -150.0 | 0x000cd4bc |
| `fMaxArmorRating` | f | 85.0 | 0x000cd4ba |
| `fRechargeGoldMult` | f | 1.0 | 0x000cd41f |
| `fPerkSneakAttackMarksmanApprenticeMult` | f | 3.0 | 0x000cd3f8 |
| `fPerkSneakAttackMarksmanExpertMult` | f | 3.0 | 0x000cd3f7 |
| `fPerkSneakAttackMarksmanJourneymanMult` | f | 3.0 | 0x000cd3f6 |
| `fPerkSneakAttackMarksmanMasterMult` | f | 3.0 | 0x000cd3f5 |
| `fPerkSneakAttackMarksmanNoviceMult` | f | 2.0 | 0x000cd3f4 |
| `sSuccessfulSneakAttackEnd` | s | 'x damage!' | 0x000cd3f3 |
| `fSunMinimumGlareScale` | f | 0.17499999701976776 | 0x000cd3ee |
| `fStarsRotateZAxis` | f | 0.9986000061035156 | 0x000cd3ed |
| `fStarsRotateDays` | f | 1.9793000221252441 | 0x000cd3ec |
| `fStarsRotateYAxis` | f | 0.9724000096321106 | 0x000cd3eb |
| `fStarsRotateXAxis` | f | 0.0027000000700354576 | 0x000cd3ea |
| `fSunAlphaTransTime` | f | 0.5 | 0x000cd3e9 |
| `sHairColor15` | s | 'Satin Blonde' | 0x000cd3e0 |
| `sHairColor14` | s | 'Grey' | 0x000cd3df |
| `sHairColor13` | s | 'Dark Brown' | 0x000cd3de |
| `sHairColor12` | s | 'Blue Black' | 0x000cd3dd |
| `sHairColor11` | s | 'Mahogany' | 0x000cd3dc |
| `sHairColor10` | s | 'Bright Copper' | 0x000cd3db |
| `sHairColor9` | s | 'Golden Blonde' | 0x000cd3da |
| `sHairColor8` | s | 'Copper' | 0x000cd3d9 |
| `sHairColor7` | s | 'Auburn' | 0x000cd3d8 |
| `sHairColor6` | s | 'Cool Brown' | 0x000cd3d7 |
| `sHairColor5` | s | 'Light Brown' | 0x000cd3d6 |
| `sHairColor4` | s | 'Rose Blonde' | 0x000cd3d5 |
| `sHairColor3` | s | 'Bright Blonde' | 0x000cd3d4 |
| `sHairColor2` | s | 'Black' | 0x000cd3d3 |
| `sHairColor1` | s | 'Charcoal' | 0x000cd3d2 |
| `sHairColor0` | s | 'Bright Grey' | 0x000cd3d1 |
| `fDyingTimer` | f | 2.0 | 0x000cd32a |
| `fMagicCostScale` | f | 1.2799999713897705 | 0x000cd320 |
| `sMiscNumPlacesDiscovered` | s | 'Places Found: ' | 0x000cd2d5 |
| `fHandReachMult` | f | 0.6000000238418579 | 0x000cc1e4 |
| `fBribeScale` | f | 1.0 | 0x000cb61f |
| `fDifficultyDamageMultiplier` | f | 5.0 | 0x000cad59 |
| `sNoFastTravelCombat` | s | 'You cannot fast travel with enemies nearby.' | 0x000ca0f6 |
| `fMagicFogOptimalDistance` | f | 1000.0 | 0x000c9fc2 |
| `fMagicFogMaximumDistance` | f | 2000.0 | 0x000c9fc1 |
| `iPCStartSpellSkillLevel` | i | 25 | 0x000c8bc7 |
| `fSneakRunningMult` | f | 1.2999999523162842 | 0x000c89ab |
| `sReturnToMainMenu` | s | 'Return to the main menu?  Unsaved data will be lost.' | 0x000c7959 |
| `fLowLevelNPCBaseHealthMult` | f | 0.4000000059604645 | 0x000c7913 |
| `iLowLevelNPCMaxLevel` | i | 4 | 0x000c7912 |
| `iNPCBasePerLevelHealthMult` | i | 4 | 0x000c7911 |
| `fChase3rdPersonXYMult` | f | 4.0 | 0x000c761c |
| `fDamageWeaponConditionMult` | f | 0.5 | 0x000c7618 |
| `fDamageWeaponConditionBase` | f | 0.5 | 0x000c7617 |
| `sSoulGemTooSmall` | s | 'There is no Soul Gem in your inventory large enough to capture the soul.' | 0x000c58cf |
| `fBribeBase` | f | 2.0 | 0x000c529a |
| `fCrimeAlarmRespMult` | f | 2.0 | 0x000c4a28 |
| `iCrimeGoldAttackMin` | i | 500 | 0x000c4a27 |
| `fMagicDiseaseTransferMult` | f | 0.15000000596046448 | 0x000c4286 |
| `fSunReduceGlareSpeed` | f | 6.0 | 0x000c4282 |
| `sMonthMidYear` | s | 'Mid-Year' | 0x000c4262 |
| `sMonthRainsHand` | s | "Rain's Hand" | 0x000c4261 |
| `sMonthHeartFire` | s | 'Heartfire' | 0x000c4260 |
| `sNoWaitInCombat` | s | 'You cannot wait when enemies are nearby.' | 0x000c01ab |
| `fWortcraftChanceLuckDenom` | f | 0.0 | 0x000c01aa |
| `fWortcraftChanceIntDenom` | f | 0.0 | 0x000c01a9 |
| `fNPCGeneticVariation` | f | 0.5 | 0x00073433 |
| `fDamageToWeaponPercentage` | f | 0.05999999865889549 | 0x0009417e |
| `fPickPocketActorSkillBase` | f | 40.0 | 0x00094046 |
| `fPickPocketAmountMult` | f | -0.10000000149011612 | 0x00094045 |
| `fNPCAttributeHealthMult` | f | 0.5 | 0x00094042 |
| `iPerkBlockStaggerChance` | i | 25 | 0x00089000 |
| `fCombatSpeakHitThreshold` | f | 0.10000000149011612 | 0x00088fff |
| `fCombatSpeakHitChance` | f | 0.20000000298023224 | 0x00088ffe |
| `fCombatSpeakPowerAttackChance` | f | 1.0 | 0x00088ffd |
| `fVanityModeAutoDelay` | f | 120.0 | 0x0007be55 |
| `fSecundaSpeed` | f | 0.30000001192092896 | 0x000711b6 |
| `fFatigueJumpMult` | f | 0.0 | 0x0006ee21 |
| `fFatigueJumpBase` | f | 30.0 | 0x0006ee20 |
| `fJumpFallTimeMult` | f | 80.0 | 0x0006ee1f |
| `fJumpHeightMax` | f | 164.0 | 0x0006ee1e |
| `fJumpDoubleMult` | f | 0.0 | 0x0006ee1d |
| `fPersuasionCurve` | f | 1.2999999523162842 | 0x0006e6ab |
| `fMagicCasterSkillCostMult` | f | 1.2000000476837158 | 0x0006c64d |
| `fMagicCasterSkillCostBase` | f | 0.20000000298023224 | 0x0006c64c |
| `fInfamyBountyMod` | f | 500.0 | 0x0006c64b |
| `sUnequipItemOnPlayer` | s | 'was unequipped on you' | 0x0006c174 |
| `sTravelQuestion` | s | 'Travel to' | 0x0006c173 |
| `sPlayerLeavingBorderRegion` | s | 'You cannot go that way. Turn back.' | 0x0006c172 |
| `sOpenWithKey` | s | 'Door opened with ' | 0x0006c171 |
| `sNoWaitUnderWater` | s | 'You cannot wait while underwater.' | 0x0006c170 |
| `sNoWaitHostilActorsNear` | s | 'You cannot wait when enemies are nearby.' | 0x0006c16f |
| `sNoSleepHostilActorsNear` | s | 'You cannot sleep with enemies nearby.' | 0x0006c16e |
| `sNoSleepCombat` | s | 'You cannot sleep with enemies nearby.' | 0x0006c16d |
| `sLoadWhilePlaying` | s | 'Are you sure you want to load this game? All unsaved progress will be lost.' | 0x0006c16c |
| `sLevelUp11` | s | "Being smart doesn't hurt. And a little luck now and then is nice. But the key is patience and hard work." | 0x0006c16b |
| `sLevelDoneWarning` | s | 'You need to finish distributing attribute points before leaving.' | 0x0006c16a |
| `sLevelDefault` | s | "The results of hard work and dedication always look like luck. But you know you've earned every ounce of your success." | 0x0006c169 |
| `sDiscoveredText` | s | 'You found' | 0x0006c168 |
| `sContinueText` | s | 'Continue Playing?' | 0x0006c167 |
| `sCanNotTrainHigher` | s | 'This character cannot help you train any higher.' | 0x0006c166 |
| `sCanNotReadBood` | s | 'You cannot read when enemies are nearby.' | 0x0006c165 |
| `sCanNotEquipSoulGem` | s | 'You cannot recharge enchanted items during combat.' | 0x0006c164 |
| `sCanNotEquipRepairHammer` | s | 'You cannot repair items when enemies are nearby.' | 0x0006c163 |
| `sCanNotEquipAlchemy` | s | 'You cannot create potions when enemies are nearby.' | 0x0006c162 |
| `sAddItemtoInventoryText` | s | 'removed.' | 0x0006c161 |
| `sAddItemtoInventory` | s | 'added.' | 0x0006c160 |
| `fMagicFatigueDrainBase` | f | 1.0 | 0x0006b346 |
| `fMagicFatigueDrainMult` | f | 0.0 | 0x0006b345 |
| `fCombatGiantCreatureReachMult` | f | 2.200000047683716 | 0x000699ff |
| `fFightFriendDispBase` | f | -25.0 | 0x00068dc7 |
| `fAutoDoorActivateDistance` | f | 150.0 | 0x000685a5 |
| `fFatigueCastBase` | f | 1.0 | 0x00067dcb |
| `sMagicDescription` | s | 'Allows you to progress more quickly in these skills as you use them: Alchemy, Alteration, Conjuration, Destruction, Illusion, Mysticism, Restoration.' | 0x00067c4f |
| `sStealthDescription` | s | 'Allows you to progress more quickly in these skills as you use them: Acrobatics, Light Armor, Marksman, Mercantile, Security, Sneak, Speechcraft.' | 0x00067c4e |
| `sCombatDescription` | s | 'Allows you to progress more quickly in these skills as you use them: Armorer, Athletics, Blade, Block, Blunt, Hand to Hand, Heavy Armor.' | 0x00067c4d |
| `fClothingJewelryScale` | f | 0.10000000149011612 | 0x00066a2e |
| `fClothingClassScale` | f | 3.0 | 0x00066a2d |
| `iMapMarkerVisibleDistance` | i | 12000 | 0x00064f96 |
| `iMapMarkerRevealDistance` | i | 1800 | 0x00064f95 |
| `sNoWaitWhileAlarmSounding` | s | 'You cannot wait while guards are coming.' | 0x000624e6 |
| `sNoSoulInGem` | s | 'This Soul Gem is empty. You can only equip a Soul Gem that has a soul in it.' | 0x000624e5 |
| `sNoSoul` | s | 'You need to select a Soul Gem filled with a soul to enchant an object.' | 0x000624e4 |
| `sNoFastTravelScriptBlock` | s | 'Fast travel is currently unavailable from this location.' | 0x000624e3 |
| `sLowSoul` | s | 'Enchantment is too strong for this soul gem.' | 0x000624e2 |
| `sKeyLocked` | s | 'That key cannot be remapped.' | 0x000624e1 |
| `sDropEquippedItemWarning` | s | 'You cannot drop an equiped item until you complete your current action.' | 0x000624e0 |
| `sAnimationCanNotUnequip` | s | 'You cannot change weapons while attacking.' | 0x000624df |
| `fActorSwimBreathMult` | f | 0.30000001192092896 | 0x0018afd3 |
| `fActorSwimBreathBase` | f | 4.0 | 0x0018afd2 |
| `fMagicExplosionAgilityMult` | f | 0.5 | 0x0018a808 |
| `sOverEncumbered` | s | 'You are over-encumbered.' | 0x00185e30 |
| `fTrainingCostMult` | f | 10.0 | 0x001193d4 |
| `fStatsHealthStartMult` | f | 1.0 | 0x000ffa81 |
| `iLowResponsiblityLevel` | i | 30 | 0x000f5839 |
| `fPersuasionMod` | f | 0.30000001192092896 | 0x0009e654 |
| `fBribeCurve` | f | 0.75 | 0x0009e653 |
| `fNPCBaseMagickaMult` | f | 1.5 | 0x0009e642 |
| `fPCBaseMagickaMult` | f | 1.0 | 0x0009e62f |
| `fActorArmorDesirabilityDamageMult` | f | 0.0 | 0x00097000 |
| `fIdleChatterCommentTimer` | f | 100.0 | 0x00096fff |
| `sStrengthDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c44c |
| `sWillPowerDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c44b |
| `sPersonalityDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c44a |
| `sLuckDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c449 |
| `sIntellegenceDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0005c448 |
| `sEnduranceDescription` | s | 'MESSAGE' | 0x0005c447 |
| `fSpellmakingGoldMult` | f | 3.0 | 0x0005c06c |
| `fHandFatigueDamageMult` | f | 0.5 | 0x0005c006 |
| `fHandFatigueDamageBase` | f | 1.0 | 0x0005c005 |
| `fActorTeleportFadeSeconds` | f | 1.0 | 0x00037b23 |
| `fMagickaReturnMult` | f | 0.019999999552965164 | 0x00037b22 |
| `fMagickaReturnBase` | f | 0.75 | 0x00037b21 |
| `fSneakLightMult` | f | 1.399999976158142 | 0x0009f902 |
| `fMagicSpellLevelMasterMin` | f | 399.5 | 0x00060362 |
| `fMagicSpellLevelExpertMin` | f | 149.5 | 0x00060361 |
| `fMagicSpellLevelJourneymanMin` | f | 62.5 | 0x00060360 |
| `fMagicSpellLevelApprenticeMin` | f | 25.5 | 0x0006035f |
| `iCrimeGoldStealHorse` | i | 250 | 0x00047acc |
| `sAgilityDescription` | s | 'YOU ARE USING WRONG GAMESETTING' | 0x0004f65c |
| `sAnimationCanNotEquipWeapon` | s | 'You cannot change weapons while attacking.' | 0x0004f65b |
| `sAttributeDescWillpower` | s | 'Affects how quickly you regenerate Magicka, and how much Fatigue you have. Governs the skills of Destruction, Alteration, and Restoration.' | 0x0004f65a |
| `sAttributeDescStrength` | s | 'Affects how much you can carry, how much Fatigue you have, and how much damage you can do with melee weapons such as swords and axes. Governs the skills of Blunt, Blade, and Hand to Hand.' | 0x0004f659 |
| `sAttributeDescSpeed` | s | 'Determines how fast you move. Governs the skills of Athletics, Light Armor, and Acrobatics.' | 0x0004f658 |
| `sAttributeDescPersonality` | s | 'Affects how much people like you, which leads to better information-gathering. Governs the skills of Speechcraft, Mercantile, and Illusion.' | 0x0004f657 |
| `sAttributeDescLuck` | s | 'Luck has an effect on everything you do, but governs no skills.' | 0x0004f656 |
| `sAttributeDescIntelligence` | s | 'Affects your total Magicka and magic use. Governs the skills of Alchemy, Conjuration, and Mysticism.' | 0x0004f655 |
| `sAttributeDescEndurance` | s | 'Affects how much Fatigue you have, your Health, and how much your Health will increase when you sleep and raise levels. Governs the skills of Block, Armorer, and Heavy Armor.' | 0x0004f654 |
| `sAttributeDescAgility` | s | 'Affects your ability to maneuver and balance, your total Fatigue, and damage done by bows. Governs the skills of Security, Sneak, and Marksman.' | 0x0004f653 |
| `fAIDefaultAttackDuringRecoilStaggerBonus` | f | 30.0 | 0x0004f124 |
| `fSneakSkillMult` | f | 0.5 | 0x0004ce38 |
| `fSneakSoundLosMult` | f | 1.0 | 0x0004ce37 |
| `fSneakBaseValue` | f | -25.0 | 0x0004ce36 |
| `fSneakMaxDistance` | f | 1500.0 | 0x0004cad4 |
| `sDerivedAttributeDescMagicka` | s | 'Casting spells uses Magicka. Magicka regenerates based on your Willpower. Sleeping, potions or spells can restore your Magicka.' | 0x0004b6db |
| `sDerivedAttributeDescHealth` | s | 'The amount of damage you can take. Sleeping, potions or spells can restore your Health.' | 0x0004b6da |
| `sDerivedAttributeDescFatigue` | s | 'Fatigue is how tired you are. Low Fatigue hurts your effectiveness, especially when doing melee attacks. Fatigue returns faster if you are walking. ' | 0x0004b6d9 |
| `sDerivedAttributeDescEncumbrance` | s | 'Represents the total weight you can carry. When full, you cannot move until you drop some items.' | 0x0004b6d8 |
| `fWeatherTransMax` | f | 0.9900000095367432 | 0x000493bb |
| `fSneakTargetInCombatBonus` | f | 25.0 | 0x00047989 |
| `fSneakTargetAttackBonus` | f | 100.0 | 0x0003c395 |
| `fSneakBootWeightMult` | f | 1.0 | 0x0003c176 |
| `fSneakBootWeightBase` | f | 14.0 | 0x0003c175 |
| `sHitParticleMetal` | s | 'Effects\\metalSparks.NIF' | 0x0003e28c |
| `sHitParticleWood` | s | 'Effects\\woodDustCloud.NIF' | 0x0003e28b |
| `sHitParticleStone` | s | 'Effects\\stoneDustCloud.NIF' | 0x0003e28a |
| `fEnchantmentGoldMult` | f | 10.0 | 0x0003d069 |
| `fAISocialchanceForConversation` | f | 100.0 | 0x0003a8f6 |
| `sNoSoulGem` | s | 'You need a Soul Gem.' | 0x00037e8c |
| `sNoMortor` | s | 'You need a Mortar and Pestle to make potions.' | 0x00037e8b |
| `sNoLockPickKey` | s | 'You need a lockpick or the key.' | 0x00037e8a |
| `sNoLockPick` | s | 'You have no lockpicks.' | 0x00037e89 |
| `sNoHammer` | s | 'You need more hammers.' | 0x00037e88 |
| `sImpossibleLock` | s | 'This lock cannot be picked. You need a key.' | 0x00037e87 |
| `sCanNotTrainAnymore` | s | 'You have reached your training limit for your current level.' | 0x00037e86 |
| `iDeathDropWeaponChance` | i | 100 | 0x0003fd40 |
| `fPathAvoidanceCreatureIntLimit` | f | 25.0 | 0x00033e6f |
| `sLevelUp20` | s | "By superhuman effort, you can avoid slipping backwards for a while. But one day, you'll lose a step, or drop a beat, or miss a detail... and you'll be gone forever." | 0x0001e6a1 |
| `sLevelUp17` | s | "Life isn't over. You can still get smarter, or cleverer, or more experienced, or meaner... but your body and soul just aren't going to get any younger." | 0x0001e6a0 |
| `sLevelUp12` | s | "You can't believe how easy it is. You just have to go... a little crazy. And then, suddenly, it all makes sense, and everything you do turns to gold." | 0x0001e69f |
| `sLevelUp4` | s | "You've done things the hard way. But without taking risks, taking responsibility for failure... how could you have understood?" | 0x0001e69e |
| `sLevelUp6` | s | "You've learned a lot about Cyrodiil... and about yourself. It's hard to believe how ignorant you were, but now you have so much more to learn." | 0x0001e69d |
| `sLevelUp19` | s | "You're really good. Maybe the best. And that's why it's so hard to get better. But you just keep trying, because that's the way you are." | 0x0001e69c |
| `sLevelUp18` | s | "With the life you've been living, the punishment your body has taken... there are limits, and maybe you've reached them. Is this what it's like to grow old?" | 0x0001e69b |
| `sLevelUp15` | s | "Now you just stay at your peak as long as you can. There's no one stronger in Tamriel, but there's always someone younger... a new challenger." | 0x0001e69a |
| `fFurnitureMarker03HeadingDelta` | f | -1.5707999467849731 | 0x0001d5c8 |
| `fFurnitureMarker03DeltaZ` | f | -56.49599838256836 | 0x0001d5c7 |
| `fFurnitureMarker03DeltaY` | f | 75.51640319824219 | 0x0001d5c6 |
| `fFurnitureMarker03DeltaX` | f | 2.5827999114990234 | 0x0001d5c5 |
| `fFurnitureMarker04HeadingDelta` | f | -0.0 | 0x0001d5c4 |
| `fFurnitureMarker04DeltaZ` | f | -56.49599838256836 | 0x0001d5c3 |
| `fFurnitureMarker04DeltaY` | f | 108.77040100097656 | 0x0001d5c2 |
| `fFurnitureMarker04DeltaX` | f | 2.5827999114990234 | 0x0001d5c1 |
| `fFightAggrBase` | f | -55.0 | 0x00016595 |
| `fMoveWeightMax` | f | 150.0 | 0x00016594 |
| `fMoveSneakMult` | f | 0.6000000238418579 | 0x00016593 |
| `fAITrespassWarningTimer` | f | 30.0 | 0x00005682 |
| `fAIDefaultBlockNoAttackMult` | f | 1.0 | 0x000038c4 |
| `fAIDefaultBlockDuringAttackMult` | f | 2.0 | 0x000038c3 |
| `fAIDefaultAttackSkillMult` | f | 20.0 | 0x000038c2 |
| `fAIDefaultBlockSkillMult` | f | 20.0 | 0x000038c1 |
| `iAIDefaultBlockChance` | i | 30 | 0x000038c0 |
| `iAIDefaultAttackChance` | i | 40 | 0x000038bf |
| `fMoveNoWeaponMult` | f | 1.100000023841858 | 0x000038bd |
| `fMoveEncumEffect` | f | 0.4000000059604645 | 0x000038bc |
| `fFurnitureMarker13HeadingDelta` | f | -0.0 | 0x000313aa |
| `iCrimeAlarmRecDistance` | i | 4000 | 0x0002be94 |
| `fFurnitureMarker02HeadingDelta` | f | 1.5707999467849731 | 0x0002d31c |
| `fFurnitureMarker14HeadingDelta` | f | 3.1415998935699463 | 0x0002b7e6 |
| `fFurnitureMarker12HeadingDelta` | f | 1.5707999467849731 | 0x0002b7e5 |
| `fFurnitureMarker11HeadingDelta` | f | -1.5707999467849731 | 0x0002b7e4 |
| `fFurnitureMarker01HeadingDelta` | f | -1.5707999467849731 | 0x0002b7cb |
| `fKnockdownDamageMult` | f | 0.30000001192092896 | 0x0002b576 |
| `fFurnitureMarker02DeltaZ` | f | -25.163999557495117 | 0x0002b3a2 |
| `fFurnitureMarker02DeltaY` | f | 70.59410095214844 | 0x0002b3a1 |
| `fFurnitureMarker02DeltaX` | f | 13.104399681091309 | 0x0002b3a0 |
| `fFirstPersonCameraMult` | f | 0.5 | 0x0002b37e |
| `iArmorWeightHelmet` | i | 10 | 0x0002b37c |
| `iArmorWeightShield` | i | 20 | 0x0002b37b |
| `fCombatSoundArmorPct` | f | 0.8999999761581421 | 0x0002b37a |
| `fCombatSoundFleshPct` | f | 0.8999999761581421 | 0x0002b379 |
| `fCombatSoundWeaponPct` | f | 0.8999999761581421 | 0x0002b378 |
| `fFatigueMult` | f | 0.5 | 0x0002a0cd |
| `fFatigueBase` | f | 1.0 | 0x0002a0cc |
| `fPowerAttackFatiguePenalty` | f | 5.0 | 0x0002a0cb |
| `fHandHealthMax` | f | 15.0 | 0x0002a0ca |
| `fAIPowerAttackRecoilBonus` | f | 25.0 | 0x0002a0c7 |
| `fDamageWeaponMult` | f | 0.5 | 0x0002a0c5 |
| `fDamagePowerAttackBonus` | f | 2.5 | 0x0002a0c4 |
| `fFurnitureMarker14DeltaX` | f | 2.4809000492095947 | 0x00029906 |
| `fFurnitureMarker14DeltaY` | f | 57.357200622558594 | 0x00029902 |
| `fFurnitureMarker14DeltaZ` | f | -28.947999954223633 | 0x00029901 |
| `fFurnitureMarker11DeltaX` | f | 2.606800079345703 | 0x000298fc |
| `fFurnitureMarker11DeltaY` | f | 53.96099853515625 | 0x000298f4 |
| `fFurnitureMarker11DeltaZ` | f | -28.947999954223633 | 0x000298f3 |
| `fFurnitureMarker13DeltaX` | f | 2.7927000522613525 | 0x000298f1 |
| `fFurnitureMarker13DeltaY` | f | 57.417301177978516 | 0x000298ef |
| `fFurnitureMarker13DeltaZ` | f | -28.947999954223633 | 0x000298ed |
| `fFurnitureMarker12DeltaX` | f | 2.6668999195098877 | 0x000298ec |
| `fFurnitureMarker12DeltaY` | f | 53.649200439453125 | 0x000298eb |
| `fFurnitureMarker12DeltaZ` | f | -28.947999954223633 | 0x000298ea |
| `fFurnitureMarker01DeltaX` | f | -7.991700172424316 | 0x000298e5 |
| `fFurnitureMarker01DeltaY` | f | 71.36869812011719 | 0x000298e2 |
| `fFurnitureMarker01DeltaZ` | f | -25.163999557495117 | 0x000298e0 |
| `fSpeechDelay` | f | 0.10999999940395355 | 0x000287a7 |
| `fDispActorPerMult` | f | 1.5 | 0x000287a6 |
| `fDispTargetPerMult` | f | 0.5 | 0x000287a5 |
| `fDispTargetFactionRankBase` | f | 1.0 | 0x000287a4 |
| `fCombatHitConeAngle` | f | 35.0 | 0x000287a3 |
| `fAIFleeConfBase` | f | 30.0 | 0x000287a2 |
| `fAIYieldBase` | f | -20.0 | 0x000287a1 |
| `fAIFleeHealthMult` | f | 10.0 | 0x000287a0 |
| `fFatigueBlockSkillMult` | f | 0.0 | 0x00027f9e |
| `fFatigueBlockSkillBase` | f | 20.0 | 0x00027f9d |
| `fKnockdownChance` | f | 0.30000001192092896 | 0x00027f9c |
| `fRegionGenTexPlacedNotMatch` | f | 1.0 | 0x00027dfd |
| `fRegionGenTexPlacedMatch` | f | 1.0 | 0x00027dfc |
| `fRegionGenTexGenNotMatch` | f | 0.949999988079071 | 0x00027dfb |
| `fRegionGenTexGenMatch` | f | 1.100000023841858 | 0x00027dfa |
| `fFatigueReturnMult` | f | 0.0 | 0x0002751d |
| `fFatigueAttackWeaponMult` | f | 0.10000000149011612 | 0x0002751c |
| `fFatigueAttackWeaponBase` | f | 7.0 | 0x0002751b |
| `fFatigueRunMult` | f | 0.0 | 0x000274da |
| `fFatigueRunBase` | f | 8.0 | 0x000274d9 |
| `fFatigueReturnBase` | f | 10.0 | 0x000274d8 |
| `fCombatSpeakAttackChance` | f | 0.07999999821186066 | 0x00024763 |
| `fAIMaxHeadTrackDistance` | f | 300.0 | 0x0002466d |
| `fAIMaxSmileDistance` | f | 128.0 | 0x0002466c |
| `fTreeNearDistanceBase` | f | 512.0 | 0x00023e57 |
| `fTreeFarDistanceBase` | f | 8192.0 | 0x00023e55 |
| `fMoveCreatureWalkMax` | f | 300.0 | 0x000017e0 |
| `fMoveCreatureWalkMin` | f | 5.0 | 0x000008c3 |
| `fActorStrengthEncumbranceMult` | f | 5.0 | 0x00010554 |
| `fMoveRunMult` | f | 3.0 | 0x000104cc |
| `fMoveCharWalkMax` | f | 130.0 | 0x000104ca |
| `fMoveCharWalkMin` | f | 90.0 | 0x000104c8 |

## 判定

- 条件1（GMST 全件の件数）: **PASS**。382 件（f=243/i=31/s=108）、0 errors。既存解析の 382 と一致。
- 条件2（優先 GMST の実値）: **PASS**。§3 表のとおり `fPCBaseMagickaMult`=1.0、`fSkillUseFactor`=0.35、`fSkillUseExp`=1.5 等を実値で出した。
- 条件3（v772 突合表）: **FAIL（前提不在）**。`tmp/re/v772_research_gmst.md` が存在しないため CS 既定との突合は未実施。代替として既存の EXE 登録既定層との突合（§4）を出した。
- 条件4（原本 read-only）: **PASS**。抽出器は `rb` のみ、`md5` は抽出前後で不変（`1d276c84cbefb66cb420150801f49f3d`）。
- 条件5（MSVC RTTI / 簡体字検査に触れる文字を書かない）: **PASS**。本文に `.AV...` 形式の文字列・簡体字専用字を含めない。

## 陰性対照

- 検出器の陰性対照（壊した入力で落ちること）: 16 B ヘッダで歩くと**先頭レコードで即エラー**（`bad record size`）。20 B ヘッダで歩くと 0 errors。→ 計測器（ヘッダ幅）が効いている。
- 「ESM に無い」主張の陰性対照（生バイト走査）: 下表の名前を `Oblivion.esm` 全バイトから検索。不在主張はバイト 0 件で裏取り（既存 `rel6` の「ESM に文字列自体が無い」手法と同一）。

| 名前 | ESM 内バイト数 |
|---|---|
| `fPCBaseHealthMult` | 0 |
| `fNewFormulaFatigueMult` | 0 |
| `fSkillUseMinorMult` | 0 |
| `fSkillUseMajorMult` | 0 |
| `fSkillUseSpecMult` | 0 |
| `fNPCHealthMult` | 0 |
| `fPCBaseMagickaMult` | 1 |
| `fSkillUseFactor` | 1 |
| `fSkillUseExp` | 1 |

- 独立測定との突合（別手法の陰性対照）: 本抽出の ESM 値と、リポジトリに既存の独立測定 `tmp/re/s50_gmst_esm2.txt`（ESM 列）を全キーで機械比較 → **378 / 378 一致、不一致 0**（`/mnt/d/re/v773_compare.py`）。→ 2 つの独立抽出が一致。
- `fRegionGenTex*` 4 件は EXE 文字列にも存在しない（`s50_gmst.md` §3 のバイト走査 0 件）。ESM 固有であることと整合。

## 未確認

- **CS 既定値**（Construction Set が新規プラグインに出す値）そのものは未取得。v772 コーパス（`tmp/re/v772_research_gmst.md`）不在のため突合不可。§4 の「EXE 登録既定」は CS 既定とは別レイヤー（EXE 内蔵フォールバック）である可能性がある。
- HP 式の **`+40` に相当する単独 GMST** は ESM に見つからない（`iPCHealth*` / `i*StartHealth` 系は不在）。`iPCStartSpellSkillLevel` は ESM=25 だが HP とは別。
- `fSkillUseMinorMult` / `fSkillUseMajorMult` / `fSkillUseSpecMult` は ESM 未登録。実ゲームで使われる値が EXE 既定（1.25/0.75/0.75）か、別経路かを実行で確認していない。
- `s` 型 108 件の値は NUL 終端文字列として出したが、`DATA` 長と文字数の全件突合は未実施（先頭・末尾サンプルのみ目視）。
- `iNPCBasePerLevelHealthMult` 等 int 型 31 件の値は `DATA` 先頭 4 B を int32 として読んだ。バイト長 4 は全件で確認していない。

## 来歴

- 2026-12-09 v773: 本 md と抽出器（`/mnt/d/re/v773_gmst_extract.py`）を新規作成。原本 ESM は read-only。commit せず（メインが代行）。
- 前史（引用・突合に使用）: `tmp/re/s50_gmst.md`（EXE 2304 件）、`tmp/re/s50_gmst_esm2.txt`（ESM×EXE 全 382）、`tmp/re/relcheck_20261029/rel6_gmst3way.md`（3 層照合）、`app/src/main/cpp/game/gmst_defaults.h`（移植静的テーブル 41 件 / EXE 既定写像）。
- 環境: WSL `python3`（stdlib のみ）。作業ディレクトリ `/mnt/d/re/`。

