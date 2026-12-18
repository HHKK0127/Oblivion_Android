id: v005
title: Ghidra ギャップ対応表 (v005) — Oblivion.exe v1.2.0416 Steam版
claim: Ghidra ギャップ対応表 (v005) — Oblivion.exe v1.2.0416 Steam版
status: confirmed
kind: 記録
targets: 0x504820, 0x500d90, 0x501040, 0x5050b0, 0x500650, 0x505990, 0x504310, 0x50c430, 0x503c60, 0x504150, 0x505dd0, 0x506310
evidence: 本文参照
created: 2026-10-23
split: none
claims:
  - {target: -, status: hypothesis, text: "> マッピング: ImageBase=0x400000, .text RVA=0x1000, PointerToRawData=0x400"}
  - {target: -, status: hypothesis, text: "> `VA = 0x400C00 + file_off` (.text) / セクション別: .rdata VA=0xA28000 Raw=0x627200"}
  - {target: -, status: hypothesis, text: "| 1 | `bytes@0x504050` | `51 8b 4c 24 18 8b 54 24` | `518b4c24188b5424` | **PASS** |"}
  - {target: -, status: hypothesis, text: "| 2 | `bytes@0x4FB580` | `57 8b 79 08` | `578b7908` | **PASS** |"}
  - {target: -, status: hypothesis, text: "| 3 | `string@0xA7035C` | `.\\AI\\CombatController.cpp` | `.\\AI\\CombatController.cpp` | **PASS** |"}
  - {target: -, status: hypothesis, text: "| .text | 0x1000 | 0x626C39 | 0x400 | 0x626E00 |"}
  - {target: -, status: hypothesis, text: "| .rdata | 0x628000 | 0xD98D2 | 0x627200 | 0xD9A00 |"}
  - {target: -, status: hypothesis, text: "| .data | 0x702000 | 0xA9C1C | 0x700C00 | 0x30C00 |"}
  - {target: -, status: hypothesis, text: "| .tls | 0x7AC000 | 0x1B9 | 0x731800 | 0x200 |"}
  - {target: -, status: hypothesis, text: "| .rsrc | 0x7AD000 | 0x166C | 0x731A00 | 0x1800 |"}
  - {target: -, status: hypothesis, text: "| .bind | 0x7AF000 | 0x56000 | 0x733200 | 0x55400 |"}
  - {target: -, status: hypothesis, text: "## 3. P1 ギャップ (オペコードテーブル 0xB0AF48 由来)"}
  - {target: -, status: hypothesis, text: "オペコードテーブル (基底 0xB0AF48, stride 0x28, 532エントリ) の impl フィールド (+0x18) のうち、"}
  - {target: -, status: hypothesis, text: "| 0 | 0x005022d0 | GameMode | `51e88a6c0700f6d81bc083c001890424` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 2 | 0x00503f90 | OnActivate | `8b4c2418d9ee8b542414568b74241057` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 3 | 0x00503d10 | OnAdd | `518b4c24188b542414568b742414578b` | cc×2 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 4 | 0x00503e10 | OnEquip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 5 | 0x00503e90 | OnUnequip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 6 | 0x00503f10 | OnDrop | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 7 | 0x00504010 | OnYield_unused | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 8 | 0x00504050 | OnHit | `518b4c24188b542414568b742414578b` | cc×2 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 9 | 0x005040d0 | OnHitWith | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 11 | 0x00504250 | OnMurder | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |"}
  - {target: -, status: hypothesis, text: "| 12 | 0x005042d0 | OnKnockout | `837c240c00d9ee568b742420dd1e741d` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |"}
  - {target: -, status: hypothesis, text: "| 15 | 0x005043e0 | OnPackageStart | `518b4c24188b542414568b742414578b` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 16 | 0x00504460 | OnPackageDone | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 17 | 0x005022f0 | ScriptEffectStart | `d9ee8b44241885c08b4c241cdd197413` | cc×3 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 18 | 0x00502320 | ScriptEffectFinish | `d9ee8b44241885c08b4c241cdd197414` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 19 | 0x0050a120 | ScriptEffectUpdate | `d9ee8b44241485c08b4c241cdd197414` | cc×5 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 20 | 0x005044e0 | OnPackageChange | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 21 | 0x00504560 | OnLoad | `837c240c00d9ee568b742420dd1e7420` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 22 | 0x005045e0 | OnMagicEffectHit | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 23 | 0x00503d90 | OnSell | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 24 | 0x00504660 | OnTrigger | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 25 | 0x005041d0 | OnStartCombat | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |"}
  - {target: -, status: hypothesis, text: "| 26 | 0x005046e0 | OnTriggerActor | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 27 | 0x00504760 | OnTriggerMob | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 28 | 0x00503e10 | OnActorEquip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 29 | 0x00503e90 | OnActorUnequip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 30 | 0x005045a0 | OnReset | `837c240c00d9ee568b742420dd1e7420` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 31 | 0x00502210 | Show | `518b4c241cd9ee8b542418d91c248d04` | (0) | 吸収 | FUN_00502140(0x502140) | FUN_00502270(0x502270) |"}
  - {target: -, status: hypothesis, text: "| 34 | 0x00509d10 | ShowQuests | `578b3d983ab30081c784000000744455` | cc×6 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 35 | 0x00500770 | ToggleCombatStats | `6838b7a400e8e693070083c404b001c3` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 36 | 0x00500f60 | ToggleSafeZone | `6a02e88989070083c404b001c3cccccc` | cc×8 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 37 | 0x005011f0 | ToggleAI | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 38 | 0x00500e30 | ToggleCollisionGeometry | `8b0da033b300e8d5f6f3ffb001c3cccc` | cc×7 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 39 | 0x00500e40 | ToggleMaterialGeometry | `8b0da033b300c605747dba0001e8bef6` | cc×2 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 40 | 0x00507c60 | ToggleBorders | `8b0da033b3008035fc61b30001837934` | cc×6 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 41 | 0x00507cb0 | ToggleSky | `a1a033b3008035fd61b3000185c0743d` | cc×3 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 42 | 0x00507dc0 | ToggleLeaves | `803de825b1000074276a01e8107a0500` | (0) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 43 | 0x0050fca0 | ToggleWireframe | `a1cc33b3008035fe61b300016683b8b6` | cc×2 | 欠落 | FUN_0050ef90(0x50ef90) | FUN_0050fd10(0x50fd10) |"}
  - {target: -, status: hypothesis, text: "| 44 | 0x00507d30 | ToggleCollision | `568b74241085f6744e538b5e08c1eb04` | cc×6 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 45 | 0x00501000 | ToggleDebugText | `e8fbb10700803dac61b300007421e8cd` | cc×8 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 46 | 0x00500f10 | ToggleMenus | `0fb605589fb0003401a2589fb00050e8` | cc×7 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 48 | 0x00507bd0 | ToggleMagicStats | `803d5c35b300000f94c0a25c35b30084` | cc×2 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 49 | 0x00509d70 | ShowAnim | `538b5c241085db0f84cf0200008b038b` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 50 | 0x0050a050 | Show1stPerson | `8b0dc433b30080b988050000000f8498` | (0) | 吸収 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 51 | 0x00501540 | Help | `5153565768c0baa400e81286070083c4` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 52 | 0x00501650 | TogglePathGrid | `e8bb66feffb001c3cccccccccccccccc` | cc×4 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 53 | 0x00501660 | TogglePathLine | `e87b251800b001c3cccccccccccccccc` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 55 | 0x005101e0 | SetLightingPasses | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_0050ff70(0x50ff70) | FUN_00510480(0x510480) |"}
  - {target: -, status: hypothesis, text: "| 56 | 0x00508240 | ToggleLODLand | `803d7730b400008b0da033b3000f94c0` | cc×5 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 57 | 0x00501a60 | ToggleGrassUpdate | `803de49ab000000f94c0a2e49ab000b0` | cc×7 | 欠落 | FUN_00501a00(0x501a00) | FUN_00501a80(0x501a80) |"}
  - {target: -, status: hypothesis, text: "| 58 | 0x005083c0 | CenterOnCell | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 59 | 0x00514100 | SetGameSetting | `81ec08040000a1ac0ab30033c4898424` | (0) | 吸収 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |"}
  - {target: -, status: hypothesis, text: "| 60 | 0x005143c0 | SetINISetting | `81ec08040000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |"}
  - {target: -, status: hypothesis, text: "| 61 | 0x00514230 | GetINISetting | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |"}
  - {target: -, status: hypothesis, text: "| 67 | 0x005087a0 | ToggleShadowVolumes | `b00138053c2fb4000f95c1880d3c2fb4` | cc×2 | 欠落 | FUN_005084a0(0x5084a0) | FUN_005087c0(0x5087c0) |"}
  - {target: -, status: hypothesis, text: "| 68 | 0x00508860 | SetImageSpaceGlow | `83ec10d9ee8d042450d954240c8d4c24` | (0) | 吸収 | FUN_005087c0(0x5087c0) | FUN_00508980(0x508980) |"}
  - {target: -, status: hypothesis, text: "| 69 | 0x005010e0 | ToggleDetection | `803d99bdb300000f94c0803dac61b300` | cc×7 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 70 | 0x005013f0 | ToggleHighProcess | `803da0bdb300000f94c0803dac61b300` | cc×2 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 71 | 0x00501440 | ToggleLowProcess | `803da1bdb300000f94c0803dac61b300` | cc×6 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 72 | 0x00501480 | ToggleMiddleLowProcess | `803da3bdb300000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 73 | 0x005014c0 | ToggleMiddleHighProcess | `803da2bdb300000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 74 | 0x00501500 | ToggleAiSchedules | `803da4bdb300000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 78 | 0x0050a9a0 | ToggleTrees | `803de825b1000074176a01e8304e0500` | cc×4 | 欠落 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |"}
  - {target: -, status: hypothesis, text: "| 80 | 0x00507930 | Verbose | `803d08b9b300000f94c0a208b9b30084` | (1) | 吸収 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |"}
  - {target: -, status: hypothesis, text: "| 81 | 0x00500d10 | ToggleGodMode | `e80bcb150084c00f94c050e8f0ca1500` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 82 | 0x0050aa20 | RefreshShaders | `568b358c2eb400c7058c2eb40010aa50` | cc×4 | 欠落 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |"}
  - {target: -, status: hypothesis, text: "| 83 | 0x00500d50 | ToggleScripts | `e84b92ffff84c00f94c050e83092ffff` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 85 | 0x00507ba0 | ToggleConversations | `803d0865b300000f94c0a20865b30084` | (1) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 86 | 0x00500e00 | ToggleFullHelp | `e8ab850700e8f685070084c0b8f8b8a4` | cc×2 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 87 | 0x005120a0 | ShowQuestLog | `81ec14010000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |"}
  - {target: -, status: hypothesis, text: "| 88 | 0x00512220 | ShowFullQuestLog | `81ec14010000a1ac0ab30033c4898424` | cc×5 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |"}
  - {target: -, status: hypothesis, text: "| 90 | 0x005085d0 | CenterOnWorld | `83ec0c8d442404508b4424288d4c240c` | (1) | 吸収 | FUN_005084a0(0x5084a0) | FUN_005087c0(0x5087c0) |"}
  - {target: -, status: hypothesis, text: "| 91 | 0x0050ec90 | ToggleGrass | `8b0d9460b30085c9743d8a4118f6d024` | cc×5 | 欠落 | FUN_0050ebd0(0x50ebd0) | FUN_0050ed50(0x50ed50) |"}
  - {target: -, status: hypothesis, text: "| 92 | 0x00505120 | AddFaceAnimNote | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 93 | 0x00513bb0 | RefreshINI | `81ec08010000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00513810(0x513810) | FUN_00513c90(0x513c90) |"}
  - {target: -, status: hypothesis, text: "| 94 | 0x00507a00 | ToggleEmotions | `803d6c20b100000f94c0a26c20b10084` | cc×8 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |"}
  - {target: -, status: hypothesis, text: "| 98 | 0x00507740 | PlayerSpellBook | `568b35983ab3005783c62c33ff85f674` | cc×8 | 欠落 | FUN_00507650(0x507650) | FUN_00507800(0x507800) |"}
  - {target: -, status: hypothesis, text: "| 99 | 0x005007a0 | PrintAiList | `6a00b900bdb300e894631700688cb7a4` | cc×4 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 102 | 0x005023d0 | SaveGame | `81ec10030000a1ac0ab30033c4898424` | cc×6 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 103 | 0x00502500 | LoadGame | `81ec10030000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 104 | 0x00507960 | TestAllCells | `518b4c241c8b5424188d0424508b4424` | cc×2 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |"}
  - {target: -, status: hypothesis, text: "| 105 | 0x00500e60 | SaveWorld | `81ec08020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 106 | 0x00507a30 | ReloadCurrentClimate | `56e86ab403008b700c6aff8bcee83e3c` | cc×2 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |"}
  - {target: -, status: hypothesis, text: "| 107 | 0x00507a90 | ReloadCurrentWeather | `56e80ab403008b70106aff8bcee8de3b` | cc×6 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |"}
  - {target: -, status: hypothesis, text: "| 110 | 0x00512910 | MoveToQuestTarget | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |"}
  - {target: -, status: hypothesis, text: "| 111 | 0x005007c0 | PrintNPCDialog | `b900bdb300e8c6651700b001c3cccccc` | cc×4 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 112 | 0x005007d0 | ShowSubtitle | `518b4c241c8b5424188d0424508b4424` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 113 | 0x00500820 | ShowRenderPasses | `b001a2d82cb400c3cccccccccccccccc` | (1) | 吸収 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 114 | 0x00500830 | FreezeRenderAccumulation | `803dda2cb400000f94c0a2da2cb40084` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 115 | 0x00500860 | ToggleOcclusion | `803d972eb400000f94c0a2972eb40084` | cc×2 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 116 | 0x00500890 | OutputMemContexts | `81ec08020000a1ac0ab30033c4898424` | cc×2 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 117 | 0x005009e0 | OutputMemStats | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 118 | 0x00500f70 | ToggleDetectionStats | `51803d9abdb300008b54241c0f94c08d` | cc×3 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |"}
  - {target: -, status: hypothesis, text: "| 120 | 0x00507ff0 | SetTargetRefractionFire | `83ec0c803d3e2fb40000570f845b0100` | (1) | 吸収 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 121 | 0x00508180 | ToggleRefractionDebug | `803d3e2fb400007421803d842eb40000` | cc×4 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 122 | 0x00507c00 | ToggleCharControllerShape | `8b44240c85c0744f6a00687030b00068` | cc×2 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 123 | 0x00508340 | ShowHeadTrackTarget | `8b44240c566a00687030b000685430b0` | cc×8 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 128 | 0x00503ce0 | ToggleHDRDebug | `803d7030b400007412803de431b40000` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 129 | 0x00500c90 | RevertWorld | `a1c433b3008b0d003bb300566a0050e8` | cc×4 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 130 | 0x00500ae0 | OutputArchiveProfile | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 131 | 0x005077e0 | QuitGame | `6884c0a400e876230700a19833b300c6` | cc×3 | 欠落 | FUN_00507650(0x507650) | FUN_00507800(0x507800) |"}
  - {target: -, status: hypothesis, text: "| 132 | 0x00513b60 | SaveIniFiles | `b9f47bb0008a01880183c10184c075f5` | cc×4 | 欠落 | FUN_00513810(0x513810) | FUN_00513c90(0x513c90) |"}
  - {target: -, status: hypothesis, text: "| 133 | 0x005081f0 | SetDebugText | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 134 | 0x005081b0 | ToggleLiteBrite | `803d862eb400000f94c0803dac61b300` | cc×3 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 136 | 0x00500890 | ResetMemContexts | `81ec08020000a1ac0ab30033c4898424` | cc×2 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 137 | 0x0050d860 | ToggleWaterSystem | `803d3c70b00000742b6840cda400e8ed` | (0) | 吸収 | FUN_0050d7b0(0x50d7b0) | FUN_0050d8e0(0x50d8e0) |"}
  - {target: -, status: hypothesis, text: "| 138 | 0x0050d8c0 | ToggleWaterRadius | `803d3c70b00000b0017405a22a52b300` | cc×4 | 欠落 | FUN_0050d7b0(0x50d7b0) | FUN_0050d8e0(0x50d8e0) |"}
  - {target: -, status: hypothesis, text: "| 139 | 0x00500780 | ShowWhoDetectsPlayer | `6a01b900bdb300e8b46317006874b7a4` | (0) | 吸収 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 140 | 0x00508300 | ToggleCombatAI | `803d744bb100000f94c0803dac61b300` | (1) | 吸収 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |"}
  - {target: -, status: hypothesis, text: "| 141 | 0x005013e0 | ToggleFlyCam | `8b0dc433b300e805561600b001c3cccc` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 143 | 0x0050e250 | WaterShallowColor | `83ec1c8d442408508b4424388d4c2408` | (0) | 吸収 | FUN_0050d8e0(0x50d8e0) | FUN_0050e340(0x50e340) |"}
  - {target: -, status: hypothesis, text: "| 147 | 0x005068c0 | RunCellTest | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 148 | 0x0050e5a0 | StartAllQuests | `568b35983ab30081c684000000741c90` | cc×8 | 欠落 | FUN_0050e340(0x50e340) | FUN_0050e6a0(0x50e6a0) |"}
  - {target: -, status: hypothesis, text: "| 149 | 0x0050e600 | CompleteAllQuestStages | `5157e899b9feff6a0088442408e87eb9` | cc×8 | 欠落 | FUN_0050e340(0x50e340) | FUN_0050e6a0(0x50e6a0) |"}
  - {target: -, status: hypothesis, text: "| 150 | 0x00506920 | FlushNonPersistActors | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 151 | 0x00506990 | ToggleFogOfWar | `803d7c43b100000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 153 | 0x0050e950 | SetGamma | `518b4c241cd9ee8b542418d91c248d04` | cc×6 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |"}
  - {target: -, status: hypothesis, text: "| 155 | 0x00506ad0 | ClearAdaptedLight | `803d7030b400007405e802982b00b001` | cc×5 | 欠落 | FUN_005069d0(0x5069d0) | FUN_00506b80(0x506b80) |"}
  - {target: -, status: hypothesis, text: "| 157 | 0x00506c80 | ShowSubSpaces | `8b0dc433b300e8051ffdff84c08b0dc4` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 159 | 0x00508a20 | CloseFile | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00508980(0x508980) | FUN_00508b80(0x508b80) |"}
  - {target: -, status: hypothesis, text: "| 160 | 0x00514500 | SetTreeMipmapBias | `6aff68482a9c0064a1000000005083ec` | (0) | 吸収 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |"}
  - {target: -, status: hypothesis, text: "| 161 | 0x00506e90 | ClearFaceGenModelData | `68b4bfa400e8c62c07008b0da033b300` | cc×6 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 166 | 0x0050b780 | SetEssential | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 167 | 0x00510620 | Rotate | `83ec308b542448538b5c24408d44240c` | (1) | 吸収 | FUN_00510580(0x510580) | FUN_005107a0(0x5107a0) |"}
  - {target: -, status: hypothesis, text: "| 168 | 0x00502390 | GetLocked | `8b44241c8b4c24188b54240c506a0051` | cc×6 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 175 | 0x00501c20 | GetSecondsPassed | `8b44241c8b4c2414506a00516a00e8dd` | cc×8 | 欠落 | FUN_00501ba0(0x501ba0) | FUN_00501c40(0x501c40) |"}
  - {target: -, status: hypothesis, text: "| 181 | 0x00501c00 | GetCurrentTime | `8b44241c506a006a006a00e8d02affff` | cc×8 | 欠落 | FUN_00501ba0(0x501ba0) | FUN_00501c40(0x501c40) |"}
  - {target: -, status: hypothesis, text: "| 184 | 0x00501cf0 | SkipAnim | `568b74241085f674258b068b90640100` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 186 | 0x00501d30 | StopCombat | `8b44240c85c07442566a00687030b000` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 187 | 0x00501e20 | GetScale | `8b44241c8b4c240c506a006a0051e8ed` | (0) | 吸収 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 192 | 0x00510b90 | RemoveSpell | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_005107a0(0x5107a0) | FUN_00510c70(0x510c70) |"}
  - {target: -, status: hypothesis, text: "| 194 | 0x005072b0 | GetButtonPressed | `8b44240c85c0740b8b4808c1e90ef6c1` | cc×8 | 欠落 | FUN_005071a0(0x5071a0) | FUN_00507320(0x507320) |"}
  - {target: -, status: hypothesis, text: "| 196 | 0x0050a150 | Enable | `568b74241085f60f84ce0000008bcee8` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 197 | 0x0050a240 | Disable | `578b7c241085ff0f84d90000008b4708` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 198 | 0x00502370 | GetDisabled | `8b44241c8b4c24188b54240c506a0051` | (1) | 吸収 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 201 | 0x00509490 | PlaySound | `51a19833b30056c7442404000000008b` | cc×6 | 欠落 | FUN_00509220(0x509220) | FUN_00509520(0x509520) |"}
  - {target: -, status: hypothesis, text: "| 202 | 0x00502630 | GetDisease | `8b44241c8b4c240c506a006a0051e8bd` | (1) | 吸収 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 203 | 0x00502650 | GetVampire | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 204 | 0x00502670 | GetClothingValue | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 209 | 0x00502870 | GetDead | `8b44241c8b4c240c506a006a0051e80d` | cc×7 | 欠落 | FUN_00502810(0x502810) | FUN_00502890(0x502890) |"}
  - {target: -, status: hypothesis, text: "| 211 | 0x005029c0 | GetGold | `8b44241c8b4c240c506a006a0051e82d` | cc×7 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |"}
  - {target: -, status: hypothesis, text: "| 212 | 0x005029e0 | GetSleeping | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |"}
  - {target: -, status: hypothesis, text: "| 213 | 0x00502b00 | GetTalkedToPC | `8b44241c8b4c240c506a006a0051e8fd` | cc×7 | 欠落 | FUN_00502aa0(0x502aa0) | FUN_00502b20(0x502b20) |"}
  - {target: -, status: hypothesis, text: "| 217 | 0x00502d30 | StartQuest | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 218 | 0x00502d80 | StopQuest | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 220 | 0x00502cb0 | SetStage | `518b54241cd9ee578b7c24248d442404` | cc×7 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 223 | 0x00502e20 | GetFactionRankDifference | `83ec088b542420568b74241833c08944` | (0) | 吸収 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 224 | 0x00502e90 | GetAlarmed | `8b44241c8b4c240c506a006a0051e86d` | cc×7 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 225 | 0x00502ef0 | IsRaining | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 226 | 0x00502fd0 | GetAttacked | `8b44241c8b4c240c506a006a0051e89d` | cc×7 | 欠落 | FUN_00502f70(0x502f70) | FUN_00503010(0x503010) |"}
  - {target: -, status: hypothesis, text: "| 227 | 0x00502ff0 | GetIsCreature | `8b44241c8b4c240c506a006a0051e8fd` | cc×8 | 欠落 | FUN_00502f70(0x502f70) | FUN_00503010(0x503010) |"}
  - {target: -, status: hypothesis, text: "| 228 | 0x005023b0 | GetLockLevel | `8b44241c8b4c24188b54240c506a0051` | cc×6 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 238 | 0x00502f10 | IsSnowing | `8b44241c8b4c240c506a006a0051e8fd` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 240 | 0x005039f0 | GetRandomPercent | `8b44241c8b4c240c506a006a0051e8ed` | cc×7 | 欠落 | FUN_00503990(0x503990) | FUN_00503a50(0x503a50) |"}
  - {target: -, status: hypothesis, text: "| 241 | 0x00509610 | StreamMusic | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00509520(0x509520) | FUN_005097a0(0x5097a0) |"}
  - {target: -, status: hypothesis, text: "| 243 | 0x00503a10 | GetLevel | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00503990(0x503990) | FUN_00503a50(0x503a50) |"}
  - {target: -, status: hypothesis, text: "| 244 | 0x00503a30 | GetArmorRating | `8b44241c8b4c240c506a006a0051e86d` | cc×8 | 欠落 | FUN_00503990(0x503990) | FUN_00503a50(0x503a50) |"}
  - {target: -, status: hypothesis, text: "| 248 | 0x0050ad00 | ShowMap | `83ec088b542420538d442408508b4424` | (0) | 吸収 | FUN_0050ac40(0x50ac40) | FUN_0050ae10(0x50ae10) |"}
  - {target: -, status: hypothesis, text: "| 251 | 0x00503b60 | AddTopic | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |"}
  - {target: -, status: hypothesis, text: "| 253 | 0x00503bc0 | SetAlert | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |"}
  - {target: -, status: hypothesis, text: "| 254 | 0x00503c40 | GetIsAlerted | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |"}
  - {target: -, status: hypothesis, text: "| 255 | 0x0050afd0 | Look | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |"}
  - {target: -, status: hypothesis, text: "| 256 | 0x0050b070 | StopLook | `8b44240c85c0743d566a00687030b000` | cc×8 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |"}
  - {target: -, status: hypothesis, text: "| 257 | 0x0050af90 | EvaluatePackage | `8b44240c6a00687030b000685430b000` | cc×8 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |"}
  - {target: -, status: hypothesis, text: "| 258 | 0x00501dd0 | Yield | `8b44240c85c07445566a00687030b000` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 259 | 0x005047e0 | EnablePlayerControls | `8b0dc433b3006a00e883e81500b001c3` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 260 | 0x005047f0 | DisablePlayerControls | `8b0dc433b3006a01e873e81500b001c3` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 261 | 0x00504800 | GetPlayerControlsDisabled | `8b44241c506a006a006a00e8602cffff` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 263 | 0x00511fa0 | PickIdle | `8b44240c535556576a00687030b00068` | cc×8 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |"}
  - {target: -, status: hypothesis, text: "| 264 | 0x00504890 | IsWeaponOut | `8b44240c85c074138b4c241c516a006a` | cc×8 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 265 | 0x005048b0 | IsTorchOut | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 266 | 0x005048d0 | IsShieldOut | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 267 | 0x005048f0 | IsYielding | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 268 | 0x005006e0 | IsActionRef | `8b4c2418d9ee8b542414568b74241057` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 269 | 0x00504910 | IsFacingUp | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 270 | 0x00504950 | GetKnockedState | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 271 | 0x00504970 | GetWeaponAnimType | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 272 | 0x00504990 | GetWeaponSkillType | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 273 | 0x005049b0 | GetCurrentAIPackage | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 274 | 0x005049d0 | IsWaiting | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 275 | 0x005049f0 | IsIdlePlaying | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 276 | 0x00502dd0 | CompleteQuest | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 277 | 0x00504a10 | Lock | `51568b74241485f6750532c05e59c38b` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 278 | 0x00504b00 | UnLock | `568b74241085f6750432c05ec38b4c24` | cc×8 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 279 | 0x00504ce0 | GetCrimeGold | `8b44240c85c0750332c0c38b4c241c51` | cc×6 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 280 | 0x0050b4a0 | SetCrimeGold | `51578b7c241485ff750532c05f59c356` | (1) | 吸収 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 281 | 0x00504d00 | ModCrimeGold | `578b7c241085ff750432c05fc3566a00` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 286 | 0x0050b590 | PayFine | `8b44240c85c0750332c0c36a00687030` | cc×5 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 287 | 0x00504db0 | PayFineThief | `8b44240c85c0750332c0c3566a006870` | cc×8 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 288 | 0x00504e10 | IsGuard | `8b44240c85c0750332c0c38b4c241c51` | cc×8 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 289 | 0x0050b620 | GoToJail | `8b44240c85c0750332c0c36a00687030` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 290 | 0x00504e30 | CanPayCrimeGold | `8b44240c85c0750332c0c38b4c241c51` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 291 | 0x005019e0 | GetFatiguePercentage | `8b44241c8b4c240c506a006a0051e84d` | cc×8 | 欠落 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |"}
  - {target: -, status: hypothesis, text: "| 296 | 0x005027b0 | SameFactionAsPC | `8b4c241ca1c433b3008b54240c516a00` | cc×7 | 欠落 | FUN_00502750(0x502750) | FUN_00502810(0x502810) |"}
  - {target: -, status: hypothesis, text: "| 297 | 0x005027d0 | SameRaceAsPC | `8b4c241ca1c433b3008b54240c516a00` | cc×5 | 欠落 | FUN_00502750(0x502750) | FUN_00502810(0x502810) |"}
  - {target: -, status: hypothesis, text: "| 298 | 0x005027f0 | SameSexAsPC | `8b4c241ca1c433b3008b54240c516a00` | cc×5 | 欠落 | FUN_00502750(0x502750) | FUN_00502810(0x502810) |"}
  - {target: -, status: hypothesis, text: "| 302 | 0x00501960 | KillActor | `518b4c241c8b542418568b7424148d44` | cc×6 | 欠落 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |"}
  - {target: -, status: hypothesis, text: "| 303 | 0x00510150 | ResurrectActor | `5156578b7c24186a00687030b0006854` | (1) | 吸収 | FUN_0050ff70(0x50ff70) | FUN_00510480(0x510480) |"}
  - {target: -, status: hypothesis, text: "| 304 | 0x00504e50 | IsTalking | `8b44240c85c0750332c0c38b4c241c51` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 305 | 0x00504e70 | GetWalkSpeed | `8b44240c85c0750332c0c38b4c241c51` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 306 | 0x00504e90 | GetCurrentAIProcedure | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 307 | 0x00504eb0 | GetTrespassWarningLevel | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 308 | 0x00504ed0 | IsTrespassing | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 309 | 0x00504ef0 | IsInMyOwnedCell | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 310 | 0x00502f30 | GetWindSpeed | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 311 | 0x00502f50 | GetCurrentWeatherPercent | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 313 | 0x00504f10 | IsContinuingPackagePCNear | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 315 | 0x0050b6a0 | RemoveScriptPackage | `8b44240c566a00687030b000685430b0` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 316 | 0x00504f30 | CanHaveFlames | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 317 | 0x00504f50 | HasFlames | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 318 | 0x00504f70 | AddFlames | `568b74241085f60f84970000008b068b` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 319 | 0x00505020 | RemoveFlames | `568b74241085f674618b068b90540100` | cc×8 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 320 | 0x00505090 | GetOpenState | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |"}
  - {target: -, status: hypothesis, text: "| 322 | 0x00502a00 | GetSitting | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |"}
  - {target: -, status: hypothesis, text: "| 323 | 0x00502a20 | GetFurnitureMarkerID | `8b44241c8b4c240c506a006a0051e87d` | cc×8 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |"}
  - {target: -, status: hypothesis, text: "| 327 | 0x00501760 | SetSize | `518b4c241cd9ee8b542418d91c24568b` | cc×6 | 欠落 | FUN_005016d0(0x5016d0) | FUN_005017e0(0x5017e0) |"}
  - {target: -, status: hypothesis, text: "| 328 | 0x00500450 | RemoveMe | `518b4c241c8b54241855568b74241857` | cc×7 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |"}
  - {target: -, status: hypothesis, text: "| 329 | 0x005005f0 | DropMe | `568b74241085f65774468b7c241885ff` | cc×8 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |"}
  - {target: -, status: hypothesis, text: "| 333 | 0x005051d0 | GetDayOfWeek | `8b44241c506a006a006a00e89003ffff` | cc×5 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 334 | 0x005051f0 | IsPlayerInJail | `8b44241c506a006a006a00e8c003ffff` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 337 | 0x0050b700 | WakeUpPC | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 338 | 0x00505210 | IsPCSleeping | `8b44241c506a006a006a00e8302effff` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 339 | 0x00505230 | IsPCAMurderer | `8b44241c506a006a006a00e8c003ffff` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 340 | 0x00505250 | SetCombatStyle | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 342 | 0x005129e0 | SelectPlayerSpell | `518b4c241c8b5424188d0424508b4424` | cc×4 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |"}
  - {target: -, status: hypothesis, text: "| 344 | 0x005053d0 | IsActorDetected | `518b442410566a00687030b000685430` | cc×2 | 欠落 | FUN_00505350(0x505350) | FUN_00505480(0x505480) |"}
  - {target: -, status: hypothesis, text: "| 346 | 0x0050b810 | Wait | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 347 | 0x0050b920 | StopWaiting | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 348 | 0x005053b0 | IsSwimming | `8b44240c85c0750332c0c38b4c241c51` | cc×7 | 欠落 | FUN_00505350(0x505350) | FUN_00505480(0x505480) |"}
  - {target: -, status: hypothesis, text: "| 349 | 0x00502350 | ScriptEffectElapsedSeconds | `d9ee8b44241885c08b4c241cdd19740c` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 351 | 0x0050baa0 | GetPCSleepHours | `a1c433b300db80900500008b4c241cb0` | cc×7 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 352 | 0x0050bac0 | SetPCSleepHours | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 353 | 0x00505460 | GetAmountSoldStolen | `8b44241c8b4c240c506a006a0051e82d` | cc×4 | 欠落 | FUN_00505350(0x505350) | FUN_00505480(0x505480) |"}
  - {target: -, status: hypothesis, text: "| 354 | 0x0050bb20 | ModAmountSoldStolen | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 361 | 0x0050be00 | SetPCFactionSteal | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 363 | 0x0050be80 | SetPCFactionAttack | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 365 | 0x0050bf00 | SetPCFactionSubmitAuthority | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 366 | 0x00505660 | GetDestroyed | `8b44241c8b4c240c506a006a0051e84d` | cc×5 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |"}
  - {target: -, status: hypothesis, text: "| 367 | 0x00505680 | SetDestroyed | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |"}
  - {target: -, status: hypothesis, text: "| 368 | 0x0050bf80 | GetActionRef | `d9ee568b74241085f6578b7c2424dd1f` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 369 | 0x0050bff0 | GetSelf | `d9ee568b74241085f6578b7c2424dd1f` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 370 | 0x0050c160 | GetContainer | `837c240c00d9ee8b4c241cdd19c74424` | (1) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 371 | 0x0050c230 | GetForceRun | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 372 | 0x0050c290 | SetForceRun | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 373 | 0x0050c330 | GetForceSneak | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 374 | 0x0050c390 | SetForceSneak | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 375 | 0x0050d020 | AdvancePCSkill | `81ec0c020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |"}
  - {target: -, status: hypothesis, text: "| 376 | 0x005056f0 | AdvancePCLevel | `833dc433b300007405e822770a00b001` | cc×8 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |"}
  - {target: -, status: hypothesis, text: "| 378 | 0x005057d0 | GetDoorDefaultOpen | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 380 | 0x00505810 | ShowClassMenu | `8b0dc433b30085c9742a56e800db0d00` | (1) | 吸収 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 381 | 0x00505850 | ShowRaceMenu | `833dc433b300007405e8825f0700b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 382 | 0x00505870 | ShowBirthSignMenu | `833dc433b300007405e832510700b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 384 | 0x0050c560 | SetOpenState | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |"}
  - {target: -, status: hypothesis, text: "| 388 | 0x00505930 | GetPersuasionNumber | `8b44241c8b4c240c506a006a0051e88d` | cc×7 | 欠落 | FUN_005058d0(0x5058d0) | FUN_00505990(0x505990) |"}
  - {target: -, status: hypothesis, text: "| 389 | 0x0050c620 | VampireFeed | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |"}
  - {target: -, status: hypothesis, text: "| 390 | 0x00505970 | HasVampireFed | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_005058d0(0x5058d0) | FUN_00505990(0x505990) |"}
  - {target: -, status: hypothesis, text: "| 392 | 0x005059f0 | GetClassDefaultMatch | `8b44241c8b4c240c506a006a0051e87d` | cc×7 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 394 | 0x005032d0 | SetInChargen | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_00503270(0x503270) | FUN_00503330(0x503330) |"}
  - {target: -, status: hypothesis, text: "| 395 | 0x0050c070 | GetCombatTarget | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 396 | 0x0050c0f0 | GetPackageTarget | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 397 | 0x00505890 | ShowSpellMaking | `833dc433b300007405e8222e0d00b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 398 | 0x005058b0 | ShowEnchantment | `833dc433b300007405e802c60900b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 399 | 0x00505a30 | SetGhost | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 400 | 0x00505a10 | GetIsGhost | `8b44241c8b4c240c506a006a0051e8dd` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 403 | 0x0050c6e0 | SetClass | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |"}
  - {target: -, status: hypothesis, text: "| 404 | 0x00505ac0 | SetUnconscious | `518b4c241c8b542418568b7424148d44` | cc×4 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 405 | 0x00505b50 | GetUnconscious | `8b44241c8b4c240c506a006a0051e80d` | cc×6 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 406 | 0x00505b70 | SetRestrained | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 407 | 0x00505c00 | GetRestrained | `8b44241c8b4c240c506a006a0051e8dd` | cc×6 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 411 | 0x0050c980 | ModPCFame | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 412 | 0x00505c20 | GetPCFame | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 413 | 0x0050ca90 | ModPCInfamy | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 414 | 0x00505c40 | GetPCInfamy | `8b44241c8b4c240c506a006a0051e85d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 415 | 0x0050ca10 | SetPCFame | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 416 | 0x0050cb20 | SetPCInfamy | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 417 | 0x005033f0 | GetIsPlayableRace | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00503390(0x503390) | FUN_00503410(0x503410) |"}
  - {target: -, status: hypothesis, text: "| 418 | 0x00505c60 | GetOffersServicesNow | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 419 | 0x00513fc0 | GetGameSetting | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |"}
  - {target: -, status: hypothesis, text: "| 420 | 0x00501d80 | StopCombatAlarmOnActor | `8b44240c85c0743d566a00687030b000` | cc×3 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 421 | 0x00503710 | GetUsedItemLevel | `8b44241c8b4c240c506a006a0051e87d` | cc×8 | 欠落 | FUN_005036b0(0x5036b0) | FUN_00503750(0x503750) |"}
  - {target: -, status: hypothesis, text: "| 422 | 0x00503730 | GetUsedItemActivate | `8b44241c8b4c240c506a006a0051e89d` | cc×8 | 欠落 | FUN_005036b0(0x5036b0) | FUN_00503750(0x503750) |"}
  - {target: -, status: hypothesis, text: "| 425 | 0x00505c80 | ModBarterGold | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 426 | 0x0050cbc0 | SetBarterGold | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 427 | 0x00505d10 | GetBarterGold | `8b44241c8b4c240c506a006a0051e85d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 428 | 0x00505d90 | IsTimePassing | `8b44241c8b4c240c506a006a0051e83d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 429 | 0x00502eb0 | IsPleasant | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 430 | 0x00502ed0 | IsCloudy | `8b44241c8b4c240c506a006a0051e87d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |"}
  - {target: -, status: hypothesis, text: "| 432 | 0x005052d0 | SetQuestObject | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 433 | 0x00501890 | ForceActorValue | `83ec108b542428568b7424208d442408` | (0) | 吸収 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |"}
  - {target: -, status: hypothesis, text: "| 434 | 0x0050d020 | ModPCSkill | `81ec0c020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |"}
  - {target: -, status: hypothesis, text: "| 436 | 0x0050d460 | EnableFastTravel | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 437 | 0x00505db0 | GetArmorRatingUpperBody | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 438 | 0x0050c1c0 | GetParentRef | `d9ee568b74241085f6578b7c2424dd1f` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 439 | 0x0050d4c0 | PlayBink | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 441 | 0x00500570 | IsOwner | `8b4c2418d9ee8b542414568b74242057` | cc×5 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |"}
  - {target: -, status: hypothesis, text: "| 442 | 0x005075a0 | SetOwnership | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |"}
  - {target: -, status: hypothesis, text: "| 445 | 0x00505ee0 | IsHorseStolen | `8b44241c8b4c240c506a006a0051e82d` | cc×3 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |"}
  - {target: -, status: hypothesis, text: "| 446 | 0x00512ae0 | SetCellFullName | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |"}
  - {target: -, status: hypothesis, text: "| 447 | 0x00512bb0 | SetActorFullName | `81ec14020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |"}
  - {target: -, status: hypothesis, text: "| 448 | 0x00504930 | IsLeftUp | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |"}
  - {target: -, status: hypothesis, text: "| 449 | 0x00505f20 | IsSneaking | `8b44241c8b4c240c506a006a0051e8bd` | cc×7 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |"}
  - {target: -, status: hypothesis, text: "| 450 | 0x00505f40 | IsRunning | `8b44241c8b4c240c506a006a0051e85d` | cc×7 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |"}
  - {target: -, status: hypothesis, text: "| 452 | 0x00505fc0 | IsInCombat | `8b44241c8b4c240c506a006a0051e85d` | cc×5 | 欠落 | FUN_00505f60(0x505f60) | FUN_00505fe0(0x505fe0) |"}
  - {target: -, status: hypothesis, text: "| 453 | 0x0050d5e0 | SetPackDuration | `51d9ee5657d95c24088b7c24186a0068` | cc×8 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 458 | 0x00506260 | ResetInterior | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |"}
  - {target: -, status: hypothesis, text: "| 459 | 0x00510a90 | IsAnimPlaying | `d9ee538b5c2420dd1b568b74241485f6` | cc×8 | 欠落 | FUN_005107a0(0x5107a0) | FUN_00510c70(0x510c70) |"}
  - {target: -, status: hypothesis, text: "| 460 | 0x0050d680 | SetActorAlpha | `518b4c241cd9ee8b542418d91c24568b` | cc×6 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 461 | 0x005062b0 | EnableLinkedPathPoints | `8b44240c85c0740b6a0150e830effdff` | (0) | 吸収 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |"}
  - {target: -, status: hypothesis, text: "| 462 | 0x005062d0 | DisableLinkedPathPoints | `8b44240c85c0740b6a0050e810effdff` | cc×8 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |"}
  - {target: -, status: hypothesis, text: "| 463 | 0x005062f0 | IsInInterior | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |"}
  - {target: -, status: hypothesis, text: "| 465 | 0x00501120 | ToggleActorsAI | `8b44240c6a00687030b000685430b000` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 466 | 0x00501180 | IsActorsAIOff | `8b44240c6a00687030b000685430b000` | cc×7 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 467 | 0x0050cc80 | SetInvestmentGold | `5156578b7c24186a00687030b0006854` | cc×7 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 468 | 0x00505d50 | GetInvestmentGold | `8b44241c8b4c240c506a006a0051e8bd` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 469 | 0x00505d70 | IsActorUsingATorch | `8b44241c8b4c240c506a006a0051e8fd` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 471 | 0x0050cfb0 | ResetFallDamageTimer | `518b442410566a00687030b000685430` | cc×5 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |"}
  - {target: -, status: hypothesis, text: "| 472 | 0x00505d30 | IsXBox | `8b44241c8b4c240c506a006a0051e83d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 476 | 0x00506370 | IsActorEvil | `8b44241c8b4c240c506a006a0051e8ad` | cc×5 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 477 | 0x00506390 | IsActorAVictim | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 478 | 0x00505950 | GetTotalPersuasionNumber | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_005058d0(0x5058d0) | FUN_00505990(0x505990) |"}
  - {target: -, status: hypothesis, text: "| 479 | 0x005093b0 | SetScale | `518b4c241cd9ee8b542418d91c24568b` | cc×8 | 欠落 | FUN_00509220(0x509220) | FUN_00509520(0x509520) |"}
  - {target: -, status: hypothesis, text: "| 480 | 0x00501e40 | ModScale | `518b4c241cd9ee8b542418d91c24568b` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 481 | 0x005063b0 | GetIdleDoneOnce | `8b44241c8b4c240c506a006a0051e81d` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 482 | 0x00508700 | KillAllActors | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_005084a0(0x5084a0) | FUN_005087c0(0x5087c0) |"}
  - {target: -, status: hypothesis, text: "| 483 | 0x005063d0 | GetNoRumors | `8b44240c53568b742424566a006a0050` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 486 | 0x00506410 | WhichServiceMenu | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 487 | 0x00506450 | TriggerHitShader | `518b4c241cd9e88b542418d91c248d04` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 488 | 0x005064a0 | RefreshTopicList | `e8cb940900b001c3cccccccccccccccc` | cc×2 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 489 | 0x0050e320 | Reset3DState | `568b74241085f6740f8bcee8c0c1fcff` | cc×7 | 欠落 | FUN_0050d8e0(0x50d8e0) | FUN_0050e340(0x50e340) |"}
  - {target: -, status: hypothesis, text: "| 490 | 0x005064b0 | IsRidingHorse | `8b44240c53568b742424566a006a0050` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 491 | 0x005021e0 | DispelAllSpells | `8b44240c85c074256a00687030b00068` | (1) | 吸収 | FUN_00502140(0x502140) | FUN_00502270(0x502270) |"}
  - {target: -, status: hypothesis, text: "| 492 | 0x00506570 | IsTurnArrest | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 495 | 0x00506530 | IsInDangerousWater | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 496 | 0x005071d0 | EssentialDeathReload | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_005071a0(0x5071a0) | FUN_00507320(0x507320) |"}
  - {target: -, status: hypothesis, text: "| 497 | 0x0050aa40 | SetShowQuestItems | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |"}
  - {target: -, status: hypothesis, text: "| 498 | 0x0050aaa0 | DuplicateNPCStats | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |"}
  - {target: -, status: hypothesis, text: "| 499 | 0x005028f0 | ResetHealth | `51568b74241485f674538b068b909001` | cc×7 | 欠落 | FUN_00502890(0x502890) | FUN_00502960(0x502960) |"}
  - {target: -, status: hypothesis, text: "| 500 | 0x00506750 | SetIgnoreFriendlyHits | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 501 | 0x005067c0 | GetIgnoreFriendlyHits | `8b44240c53568b742424566a006a0050` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 502 | 0x005064f0 | IsPlayersLastRiddenHorse | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 504 | 0x00506810 | SetItemValue | `518b4c241c8b542418568b7424148d44` | cc×5 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 505 | 0x005131f0 | SetRigidBodyMass | `8b4c24188b54241483ec20568b742430` | cc×8 | 欠落 | FUN_00513090(0x513090) | FUN_00513280(0x513280) |"}
  - {target: -, status: hypothesis, text: "| 507 | 0x00507b90 | ReleaseWeatherOverride | `e80bb30300c7401c00000000b001c3cc` | (1) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 508 | 0x005012f0 | SetAllReachable | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 509 | 0x00501340 | SetAllVisible | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 510 | 0x00501390 | SetNoAvoidance | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 511 | 0x00506af0 | SendTrespassAlarm | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005069d0(0x5069d0) | FUN_00506b80(0x506b80) |"}
  - {target: -, status: hypothesis, text: "| 512 | 0x0050e9d0 | SetSceneIsComplex | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |"}
  - {target: -, status: hypothesis, text: "| 513 | 0x0050a3e0 | Autosave | `803da45bb00000740b8b0d003bb300e8` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 516 | 0x00506d00 | IsActor | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 517 | 0x00506cc0 | IsEssential | `8b44240c568b742420566a006a0050e8` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 519 | 0x005007d0 | ShowDialogSubtitles | `518b4c241c8b5424188d0424508b4424` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 521 | 0x00506d40 | IsPlayerMovingIntoNewSpace | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 522 | 0x00511570 | CreateFullActorCopy | `d9ee558b6c2420dd5d00578b7c241485` | cc×8 | 欠落 | FUN_00510e60(0x510e60) | FUN_00511720(0x511720) |"}
  - {target: -, status: hypothesis, text: "| 523 | 0x0050a340 | DeleteFullActorCopy | `d9ee8b44241c56dd188b74241085f674` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 524 | 0x00506d80 | GetTimeDead | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 525 | 0x00505f00 | GetPlayerHasLastRiddenHorse | `8b44241c8b4c240c506a006a0051e81d` | cc×7 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |"}
  - {target: -, status: hypothesis, text: "| 526 | 0x00500c60 | PurgeCellBuffers | `8b0da033b3006a006a01e8c119f4ff8b` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 527 | 0x0050ea30 | SetPlayerInSEWorld | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |"}
  - {target: -, status: hypothesis, text: "| 528 | 0x00506dc0 | GetPlayerInSEWorld | `8b44241c8b4c240c506a006a0051e81d` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 530 | 0x00506de0 | SetActorsAI | `568b7424108b068b90900100008bceff` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 531 | 0x00507620 | ClearOwnership | `568b74241085f674168d4e44e8cf7ff1` | cc×3 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |"}
  - {target: -, status: hypothesis, text: "| 0x0015 | OnLoad | 0x00504560 | svm_495_miss_addrs | `837c240c00d9ee568b742420dd1e7420` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 0x0019 | OnStartCombat | 0x005041d0 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |"}
  - {target: -, status: hypothesis, text: "| 0x001C | OnActorEquip | 0x00503e10 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 0x0010 | OnPackageDone | 0x00504460 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 0x001D | OnActorUnequip | 0x00503e90 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 0x0011 | ScriptEffectStart | 0x005022f0 | svm_495_miss_addrs | `d9ee8b44241885c08b4c241cdd197413` | cc×3 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |"}
  - {target: -, status: hypothesis, text: "| 0x0018 | OnTrigger | 0x00504660 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 0x0017 | OnSell | 0x00503d90 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 0x101D | RemoveSpell | 0x00510b90 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_005107a0(0x5107a0) | FUN_00510c70(0x510c70) |"}
  - {target: -, status: hypothesis, text: "| 0x1064 | PickIdle | 0x00511fa0 | svm_495_miss_addrs | `8b44240c535556576a00687030b00068` | cc×8 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |"}
  - {target: -, status: hypothesis, text: "| 0x112B | DisableLinkedPathPoints | 0x005062d0 | svm_495_miss_addrs | `8b44240c85c0740b6a0050e810effdff` | cc×8 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |"}
  - {target: -, status: hypothesis, text: "| 0x1146 | Reset3DState | 0x0050e320 | svm_495_miss_addrs | `568b74241085f6740f8bcee8c0c1fcff` | cc×7 | 欠落 | FUN_0050d8e0(0x50d8e0) | FUN_0050e340(0x50e340) |"}
  - {target: -, status: hypothesis, text: "| 0x105A | SetAlert | 0x00503bc0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |"}
  - {target: -, status: hypothesis, text: "| 0x112A | EnableLinkedPathPoints | 0x005062b0 | svm_495_miss_addrs | `8b44240c85c0740b6a0150e830effdff` | (0) | 吸収 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |"}
  - {target: -, status: hypothesis, text: "| 0x1117 | SetOwnership | 0x005075a0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |"}
  - {target: -, status: hypothesis, text: "| 0x1017 | StopCombat | 0x00501d30 | svm_495_miss_addrs | `8b44240c85c07442566a00687030b000` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 0x105C | Look | 0x0050afd0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |"}
  - {target: -, status: hypothesis, text: "| 0x10EC | SetGhost | 0x00505a30 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 0x10CC | SetDestroyed | 0x00505680 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |"}
  - {target: -, status: hypothesis, text: "| 0x108C | ResurrectActor | 0x00510150 | svm_495_miss_addrs | `5156578b7c24186a00687030b0006854` | (1) | 吸収 | FUN_0050ff70(0x50ff70) | FUN_00510480(0x510480) |"}
  - {target: -, status: hypothesis, text: "| 0x1061 | DisablePlayerControls | 0x005047f0 | svm_495_miss_addrs | `8b0dc433b3006a01e873e81500b001c3` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 0x10DD | SetOpenState | 0x0050c560 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |"}
  - {target: -, status: hypothesis, text: "| 0x1058 | AddTopic | 0x00503b60 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |"}
  - {target: -, status: hypothesis, text: "| 0x1060 | EnablePlayerControls | 0x005047e0 | svm_495_miss_addrs | `8b0dc433b3006a00e883e81500b001c3` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |"}
  - {target: -, status: hypothesis, text: "| 0x1003 | SetEssential | 0x0050b780 | svm_495_miss_addrs | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 0x1101 | StopCombatAlarmOnActor | 0x00501d80 | svm_495_miss_addrs | `8b44240c85c0743d566a00687030b000` | cc×3 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |"}
  - {target: -, status: hypothesis, text: "| 0x1144 | TriggerHitShader | 0x00506450 | svm_495_miss_addrs | `518b4c241cd9e88b542418d91c248d04` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 0x1129 | SetActorAlpha | 0x0050d680 | svm_495_miss_addrs | `518b4c241cd9ee8b542418d91c24568b` | cc×6 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 0x105D | StopLook | 0x0050b070 | svm_495_miss_addrs | `8b44240c85c0743d566a00687030b000` | cc×8 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |"}
  - {target: -, status: hypothesis, text: "| 0x10F3 | SetRestrained | 0x00505b70 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 0x1151 | SetIgnoreFriendlyHits | 0x00506750 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 0x110E | ForceActorValue | 0x00501890 | svm_495_miss_addrs | `83ec108b542428568b7424208d442408` | (0) | 吸収 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |"}
  - {target: -, status: hypothesis, text: "| 0x10F1 | SetUnconscious | 0x00505ac0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×4 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |"}
  - {target: -, status: hypothesis, text: "| 0x10F8 | ModPCFame | 0x0050c980 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 0x10B1 | SetCombatStyle | 0x00505250 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 0x1158 | ReleaseWeatherOverride | 0x00507b90 | svm_495_miss_addrs | `e80bb30300c7401c00000000b001c3cc` | (1) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |"}
  - {target: -, status: hypothesis, text: "| 0x113C | SetScale | 0x005093b0 | svm_495_miss_addrs | `518b4c241cd9ee8b542418d91c24568b` | cc×8 | 欠落 | FUN_00509220(0x509220) | FUN_00509520(0x509520) |"}
  - {target: -, status: hypothesis, text: "| 0x1055 | ShowMap | 0x0050ad00 | svm_495_miss_addrs | `83ec088b542420538d442408508b4424` | (0) | 吸収 | FUN_0050ac40(0x50ac40) | FUN_0050ae10(0x50ae10) |"}
  - {target: -, status: hypothesis, text: "| 0x110F | ModPCSkill | 0x0050d020 | svm_495_miss_addrs | `81ec0c020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |"}
  - {target: -, status: hypothesis, text: "| 0x1150 | ResetHealth | 0x005028f0 | svm_495_miss_addrs | `51568b74241485f674538b068b909001` | cc×7 | 欠落 | FUN_00502890(0x502890) | FUN_00502960(0x502960) |"}
  - {target: -, status: hypothesis, text: "| 0x1004 | Rotate | 0x00510620 | svm_495_miss_addrs | `83ec308b542448538b5c24408d44240c` | (1) | 吸収 | FUN_00510580(0x510580) | FUN_005107a0(0x5107a0) |"}
  - {target: -, status: hypothesis, text: "| 0x115D | SetSceneIsComplex | 0x0050e9d0 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |"}
  - {target: -, status: hypothesis, text: "| 0x1170 | ClearOwnership | 0x00507620 | svm_495_miss_addrs | `568b74241085f674168d4e44e8cf7ff1` | cc×3 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |"}
  - {target: -, status: hypothesis, text: "| 0x1098 | RemoveScriptPackage | 0x0050b6a0 | svm_495_miss_addrs | `8b44240c566a00687030b000685430b0` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 0x10A5 | RemoveMe | 0x00500450 | svm_495_miss_addrs | `518b4c241c8b54241855568b74241857` | cc×7 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |"}
  - {target: -, status: hypothesis, text: "| 0x10C6 | SetPCFactionSteal | 0x0050be00 | svm_495_miss_addrs | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 0x110D | SetQuestObject | 0x005052d0 | svm_495_miss_addrs | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |"}
  - {target: -, status: hypothesis, text: "| 0x1156 | SetRigidBodyMass | 0x005131f0 | svm_495_miss_addrs | `8b4c24188b54241483ec20568b742430` | cc×8 | 欠落 | FUN_00513090(0x513090) | FUN_00513280(0x513280) |"}
  - {target: -, status: hypothesis, text: "| 0x10AE | WakeUpPC | 0x0050b700 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 0x10D1 | SetForceRun | 0x0050c290 | svm_495_miss_addrs | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 0x114E | SetShowQuestItems | 0x0050aa40 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |"}
  - {target: -, status: hypothesis, text: "| 0x116F | SetActorsAI | 0x00506de0 | svm_495_miss_addrs | `568b7424108b068b90900100008bceff` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |"}
  - {target: -, status: hypothesis, text: "| 0x10D3 | SetForceSneak | 0x0050c390 | svm_495_miss_addrs | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 0x1145 | RefreshTopicList | 0x005064a0 | svm_495_miss_addrs | `e8cb940900b001c3cccccccccccccccc` | cc×2 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |"}
  - {target: -, status: hypothesis, text: "| 0x114D | EssentialDeathReload | 0x005071d0 | svm_495_miss_addrs | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_005071a0(0x5071a0) | FUN_00507320(0x507320) |"}
  - {target: -, status: hypothesis, text: "| 0x116B | PurgeCellBuffers | 0x00500c60 | svm_495_miss_addrs | `8b0da033b3006a006a01e8c119f4ff8b` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 0x116C | SetPlayerInSEWorld | 0x0050ea30 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |"}
  - {target: -, status: hypothesis, text: "| 0x1159 | SetAllReachable | 0x005012f0 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 0x1164 | ShowDialogSubtitles | 0x005007d0 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |"}
  - {target: -, status: hypothesis, text: "| 0x10B7 | Wait | 0x0050b810 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |"}
  - {target: -, status: hypothesis, text: "| 0x10C8 | SetPCFactionAttack | 0x0050be80 | svm_495_miss_addrs | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |"}
  - {target: -, status: hypothesis, text: "| 0x10FC | SetPCFame | 0x0050ca10 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 0x10FD | SetPCInfamy | 0x0050cb20 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |"}
  - {target: -, status: hypothesis, text: "| 0x111C | SetActorFullName | 0x00512bb0 | svm_495_miss_addrs | `81ec14020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |"}
  - {target: -, status: hypothesis, text: "| 0x1122 | SetPackDuration | 0x0050d5e0 | svm_495_miss_addrs | `51d9ee5657d95c24088b7c24186a0068` | cc×8 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 0x1134 | ResetFallDamageTimer | 0x0050cfb0 | svm_495_miss_addrs | `518b442410566a00687030b000685430` | cc×5 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |"}
  - {target: -, status: hypothesis, text: "| 0x115A | SetAllVisible | 0x00501340 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |"}
  - {target: -, status: hypothesis, text: "| 0x115C | SendTrespassAlarm | 0x00506af0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005069d0(0x5069d0) | FUN_00506b80(0x506b80) |"}
  - {target: -, status: hypothesis, text: "| 0x115E | Autosave | 0x0050a3e0 | svm_495_miss_addrs | `803da45bb00000740b8b0d003bb300e8` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 0x10EA | ShowSpellMaking | 0x00505890 | svm_495_miss_addrs | `833dc433b300007405e8222e0d00b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 0x10EB | ShowEnchantment | 0x005058b0 | svm_495_miss_addrs | `833dc433b300007405e802c60900b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |"}
  - {target: -, status: hypothesis, text: "| 0x10F0 | SetClass | 0x0050c6e0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |"}
  - {target: -, status: hypothesis, text: "| 0x1111 | EnableFastTravel | 0x0050d460 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |"}
  - {target: -, status: hypothesis, text: "| 0x1155 | SetItemValue | 0x00506810 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×5 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |"}
  - {target: -, status: hypothesis, text: "| 0x1168 | DeleteFullActorCopy | 0x0050a340 | svm_495_miss_addrs | `d9ee8b44241c56dd188b74241085f674` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |"}
  - {target: -, status: hypothesis, text: "| 0x1000 | MessageBox | 0x00981630 | svm_495_miss_addrs | `8b54240c8b4c240485d2746933c08a44` | cc×8 | 欠落 | FUN_0098129a(0x98129a) | FUN_009816f0(0x9816f0) |"}
  - {target: -, status: hypothesis, text: "| 0x1000 | MessageBox | 0x00984bcf | svm_495_miss_addrs | `6a106878faaf00e8c579000033c08945` | (0) | 吸収 | FUN_00984a82(0x984a82) | FUN_00984c1c(0x984c1c) |"}
  - {target: -, status: hypothesis, text: "| 0x112B | DisableLinkedPathPoints | 0x004e51f0 | svm_495_miss_addrs | `a1a033b3008b483485c9741be86f9ffc` | cc×8 | 欠落 | FUN_004e5170(0x4e5170) | FUN_004e5280(0x4e5280) |"}
  - {target: -, status: hypothesis, text: "| 0x1061 | DisablePlayerControls | 0x004f7470 | svm_495_miss_addrs | `d9ee8b442410dd188b0dc433b30080b9` | cc×8 | 欠落 | FUN_004f7330(0x4f7330) | FUN_004f74b0(0x4f74b0) |"}
  - {target: -, status: hypothesis, text: "| 0x10F3 | SetRestrained | 0x005e8e60 | svm_495_miss_addrs | `807c240400568bf174236a05e80fd8ff` | cc×3 | 欠落 | FUN_005e8de0(0x5e8de0) | FUN_005e8eb0(0x5e8eb0) |"}
  - {target: -, status: hypothesis, text: "| 0x1151 | SetIgnoreFriendlyHits | 0x0046ab20 | svm_495_miss_addrs | `807c240400740a81490800001000c204` | cc×5 | 欠落 | FUN_0046aa50(0x46aa50) | FUN_0046ab40(0x46ab40) |"}
  - {target: -, status: hypothesis, text: "| 0x10F1 | SetUnconscious | 0x005e8e30 | svm_495_miss_addrs | `807c240400740dc744240403000000e9` | cc×8 | 欠落 | FUN_005e8de0(0x5e8de0) | FUN_005e8eb0(0x5e8eb0) |"}
  - {target: -, status: hypothesis, text: "| 0x110F | ModPCSkill | 0x0065fa90 | svm_495_miss_addrs | `518b442408d9ee56d95c24048bf18d48` | cc×8 | 欠落 | FUN_0065fa40(0x65fa40) | FUN_0065fad0(0x65fad0) |"}
  - {target: -, status: hypothesis, text: "| 0x1156 | SetRigidBodyMass | 0x0088bbe0 | svm_495_miss_addrs | `53568b74240c32db85f6742a56e87eed` | cc×8 | 欠落 | FUN_0088bbb0(0x88bbb0) | FUN_0088bc20(0x88bc20) |"}
  - {target: -, status: hypothesis, text: "| 0x10AE | WakeUpPC | 0x0057b4c0 | svm_495_miss_addrs | `6a016a00e8976c000083c40885c00f84` | (1) | 吸収 | FUN_0057b420(0x57b420) | FUN_0057b560(0x57b560) |"}
  - {target: -, status: hypothesis, text: "| 0x1145 | RefreshTopicList | 0x0059f970 | svm_495_miss_addrs | `5668f1030000e8f5a1feff83c4048bf0` | cc×8 | 欠落 | FUN_0059f640(0x59f640) | FUN_0059f9b0(0x59f9b0) |"}
  - {target: -, status: hypothesis, text: "| 0x114D | EssentialDeathReload | 0x009811e2 | svm_495_miss_addrs | `3b0dac0ab3007502f3c3e9abb200006a` | (0) | 吸収 | FUN_00980dca(0x980dca) | FUN_0098129a(0x98129a) |"}
  - {target: -, status: hypothesis, text: "| 0x10EA | ShowSpellMaking | 0x005d86c0 | svm_495_miss_addrs | `516811040000e8a514fbff83c40485c0` | cc×8 | 欠落 | FUN_005d8660(0x5d8660) | FUN_005d8900(0x5d8900) |"}
  - {target: -, status: hypothesis, text: "| 0x005e61b0 | `FUN_005E61B0` | ✗ 不存在 | 0 | `51568bf18b0db0a6b3006a02e8dfccf8ffd81da8faa200df` | cc×8 | 欠落 | FUN_005e6110(0x5e6110) | FUN_005e65b0(0x5e65b0) |"}
  - {target: -, status: hypothesis, text: "| 0x006135f0 | `FUN_006135F0` | ✓ 存在 | 211 | `568bf18b4e4033c085c974113941047504390174088b0185` | (1) | 定義あり | FUN_006134c0(0x6134c0) | FUN_006135f0(0x6135f0) |"}
  - {target: -, status: hypothesis, text: "| 0x00613640 | `FUN_00613640` | ✓ 存在 | 3 | `8b494033c085c97421568b7424088bff8b510485d2750439` | (0) | 定義あり | FUN_006135f0(0x6135f0) | FUN_00613640(0x613640) |"}
  - {target: -, status: hypothesis, text: "| 0x00503d10 | `FUN_00503D10` | ✗ 不存在 | 0 | `518b4c24188b542414568b742414578b7c24248d44240850` | cc×2 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |"}
  - {target: -, status: hypothesis, text: "| 0x005041d0 | `FUN_005041D0` | ✗ 不存在 | 0 | `518b4c24188b542414568b742414578b7c24248d44240850` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |"}
  - {target: -, status: hypothesis, text: "| 0x005e1870 | `FUN_005E1870` | ✗ 不存在 | 0 | `8d4198c3cccccccccccccccccccccccc6aff6897259c0064` | cc×8 | 欠落 | FUN_005e1850(0x5e1850) | FUN_005e1880(0x5e1880) |"}
  - {target: -, status: hypothesis, text: "判定基準: gap VA 直前の連続 `0xCC` (int3) バイト数で判別。"}
  - {target: -, status: hypothesis, text: "- P2 call-list の一部アドレス (例: 0x981630, 0x984bcf) は .rdata/.data 範囲の可能性があり、"}
  - {target: -, status: hypothesis, text: "3. **P3実例5件中2件は実在**: FUN_006135f0 (GetFirst) と FUN_00613640 (Search) はデコンパイルに定義済み。残り3件 (0x5E61B0, 0x503D10, 0x5041D0) は不存在で確認。"}
値表: claims.tsv#33-504, targets.tsv

# Ghidra ギャップ対応表 (v005) — Oblivion.exe v1.2.0416 Steam版

> 作成日: 2026-10-23
> 対象バイナリ: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`
> デコンパイル: `docs\Oblivion_decompiled.c` (1,066,496行 / 20,465関数)
> マッピング: ImageBase=0x400000, .text RVA=0x1000, PointerToRawData=0x400
> `VA = 0x400C00 + file_off` (.text) / セクション別: .rdata VA=0xA28000 Raw=0x627200

---

## 1. セルフテスト3件

| # | 検証内容 | 期待値 | 実測値 | 結果 |
|---|---------|--------|--------|------|
| 1 | `bytes@0x504050` | `51 8b 4c 24 18 8b 54 24` | `518b4c24188b5424` | **PASS** |
| 2 | `bytes@0x4FB580` | `57 8b 79 08` | `578b7908` | **PASS** |
| 3 | `string@0xA7035C` | `.\AI\CombatController.cpp` | `.\AI\CombatController.cpp` | **PASS** |

PE セクション情報 (struct 解析):

| Section | VirtualAddress | VirtualSize | PointerToRawData | SizeOfRawData |
|---------|---------------|-------------|-----------------|---------------|
| .text | 0x1000 | 0x626C39 | 0x400 | 0x626E00 |
| .rdata | 0x628000 | 0xD98D2 | 0x627200 | 0xD9A00 |
| .data | 0x702000 | 0xA9C1C | 0x700C00 | 0x30C00 |
| .tls | 0x7AC000 | 0x1B9 | 0x731800 | 0x200 |
| .rsrc | 0x7AD000 | 0x166C | 0x731A00 | 0x1800 |
| .bind | 0x7AF000 | 0x56000 | 0x733200 | 0x55400 |

---

## 2. デコンパイル抽出結果

- **FUN_* 定義数**: 20,465 件 (`// FUN_XXXXXXXX @ 0xYYYYYYYY` 形式)
- **本文中の FUN_* 参照ラベル数** (distinct): 20,471 件
- **参照のみで定義なし**: 6 件

参照のみラベル一覧:

| ラベル | 参照回数 |
|--------|---------|
| `FUN_00815DB0` | 2 |
| `FUN_00820C00` | 2 |
| `FUN_00828280` | 2 |
| `FUN_0082D990` | 2 |
| `FUN_00836810` | 2 |
| `FUN_0085E660` | 2 |

---

## 3. P1 ギャップ (オペコードテーブル 0xB0AF48 由来)

オペコードテーブル (基底 0xB0AF48, stride 0x28, 532エントリ) の impl フィールド (+0x18) のうち、
`FUN_{impl:08X}` がデコンパイルに**存在しない**もの。

- 非ゼロ impl 総数: 527 / 532
- デコンパイルに存在: 165
- **ギャップ (欠落)**: **362** 件
  - 前関数に吸収 (absorbed): 43 件
  - デコンパイル完全欠落 (missing): 319 件

### 3.1 全ギャップリスト

| opid | impl | name | prologue hex (先頭16B) | CC前置 | 判定 | 直前ラベル | 直後ラベル |
|------|------|------|----------------------|--------|------|-----------|-----------|
| 0 | 0x005022d0 | GameMode | `51e88a6c0700f6d81bc083c001890424` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 2 | 0x00503f90 | OnActivate | `8b4c2418d9ee8b542414568b74241057` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 3 | 0x00503d10 | OnAdd | `518b4c24188b542414568b742414578b` | cc×2 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 4 | 0x00503e10 | OnEquip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 5 | 0x00503e90 | OnUnequip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 6 | 0x00503f10 | OnDrop | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 7 | 0x00504010 | OnYield_unused | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 8 | 0x00504050 | OnHit | `518b4c24188b542414568b742414578b` | cc×2 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 9 | 0x005040d0 | OnHitWith | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 11 | 0x00504250 | OnMurder | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |
| 12 | 0x005042d0 | OnKnockout | `837c240c00d9ee568b742420dd1e741d` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |
| 15 | 0x005043e0 | OnPackageStart | `518b4c24188b542414568b742414578b` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 16 | 0x00504460 | OnPackageDone | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 17 | 0x005022f0 | ScriptEffectStart | `d9ee8b44241885c08b4c241cdd197413` | cc×3 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 18 | 0x00502320 | ScriptEffectFinish | `d9ee8b44241885c08b4c241cdd197414` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 19 | 0x0050a120 | ScriptEffectUpdate | `d9ee8b44241485c08b4c241cdd197414` | cc×5 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 20 | 0x005044e0 | OnPackageChange | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 21 | 0x00504560 | OnLoad | `837c240c00d9ee568b742420dd1e7420` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 22 | 0x005045e0 | OnMagicEffectHit | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 23 | 0x00503d90 | OnSell | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 24 | 0x00504660 | OnTrigger | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 25 | 0x005041d0 | OnStartCombat | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |
| 26 | 0x005046e0 | OnTriggerActor | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 27 | 0x00504760 | OnTriggerMob | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 28 | 0x00503e10 | OnActorEquip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 29 | 0x00503e90 | OnActorUnequip | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 30 | 0x005045a0 | OnReset | `837c240c00d9ee568b742420dd1e7420` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 31 | 0x00502210 | Show | `518b4c241cd9ee8b542418d91c248d04` | (0) | 吸収 | FUN_00502140(0x502140) | FUN_00502270(0x502270) |
| 34 | 0x00509d10 | ShowQuests | `578b3d983ab30081c784000000744455` | cc×6 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 35 | 0x00500770 | ToggleCombatStats | `6838b7a400e8e693070083c404b001c3` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 36 | 0x00500f60 | ToggleSafeZone | `6a02e88989070083c404b001c3cccccc` | cc×8 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 37 | 0x005011f0 | ToggleAI | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 38 | 0x00500e30 | ToggleCollisionGeometry | `8b0da033b300e8d5f6f3ffb001c3cccc` | cc×7 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 39 | 0x00500e40 | ToggleMaterialGeometry | `8b0da033b300c605747dba0001e8bef6` | cc×2 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 40 | 0x00507c60 | ToggleBorders | `8b0da033b3008035fc61b30001837934` | cc×6 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 41 | 0x00507cb0 | ToggleSky | `a1a033b3008035fd61b3000185c0743d` | cc×3 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 42 | 0x00507dc0 | ToggleLeaves | `803de825b1000074276a01e8107a0500` | (0) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 43 | 0x0050fca0 | ToggleWireframe | `a1cc33b3008035fe61b300016683b8b6` | cc×2 | 欠落 | FUN_0050ef90(0x50ef90) | FUN_0050fd10(0x50fd10) |
| 44 | 0x00507d30 | ToggleCollision | `568b74241085f6744e538b5e08c1eb04` | cc×6 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 45 | 0x00501000 | ToggleDebugText | `e8fbb10700803dac61b300007421e8cd` | cc×8 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 46 | 0x00500f10 | ToggleMenus | `0fb605589fb0003401a2589fb00050e8` | cc×7 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 48 | 0x00507bd0 | ToggleMagicStats | `803d5c35b300000f94c0a25c35b30084` | cc×2 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 49 | 0x00509d70 | ShowAnim | `538b5c241085db0f84cf0200008b038b` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 50 | 0x0050a050 | Show1stPerson | `8b0dc433b30080b988050000000f8498` | (0) | 吸収 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 51 | 0x00501540 | Help | `5153565768c0baa400e81286070083c4` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 52 | 0x00501650 | TogglePathGrid | `e8bb66feffb001c3cccccccccccccccc` | cc×4 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 53 | 0x00501660 | TogglePathLine | `e87b251800b001c3cccccccccccccccc` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 55 | 0x005101e0 | SetLightingPasses | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_0050ff70(0x50ff70) | FUN_00510480(0x510480) |
| 56 | 0x00508240 | ToggleLODLand | `803d7730b400008b0da033b3000f94c0` | cc×5 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 57 | 0x00501a60 | ToggleGrassUpdate | `803de49ab000000f94c0a2e49ab000b0` | cc×7 | 欠落 | FUN_00501a00(0x501a00) | FUN_00501a80(0x501a80) |
| 58 | 0x005083c0 | CenterOnCell | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 59 | 0x00514100 | SetGameSetting | `81ec08040000a1ac0ab30033c4898424` | (0) | 吸収 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |
| 60 | 0x005143c0 | SetINISetting | `81ec08040000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |
| 61 | 0x00514230 | GetINISetting | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |
| 67 | 0x005087a0 | ToggleShadowVolumes | `b00138053c2fb4000f95c1880d3c2fb4` | cc×2 | 欠落 | FUN_005084a0(0x5084a0) | FUN_005087c0(0x5087c0) |
| 68 | 0x00508860 | SetImageSpaceGlow | `83ec10d9ee8d042450d954240c8d4c24` | (0) | 吸収 | FUN_005087c0(0x5087c0) | FUN_00508980(0x508980) |
| 69 | 0x005010e0 | ToggleDetection | `803d99bdb300000f94c0803dac61b300` | cc×7 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 70 | 0x005013f0 | ToggleHighProcess | `803da0bdb300000f94c0803dac61b300` | cc×2 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 71 | 0x00501440 | ToggleLowProcess | `803da1bdb300000f94c0803dac61b300` | cc×6 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 72 | 0x00501480 | ToggleMiddleLowProcess | `803da3bdb300000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 73 | 0x005014c0 | ToggleMiddleHighProcess | `803da2bdb300000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 74 | 0x00501500 | ToggleAiSchedules | `803da4bdb300000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 78 | 0x0050a9a0 | ToggleTrees | `803de825b1000074176a01e8304e0500` | cc×4 | 欠落 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |
| 80 | 0x00507930 | Verbose | `803d08b9b300000f94c0a208b9b30084` | (1) | 吸収 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |
| 81 | 0x00500d10 | ToggleGodMode | `e80bcb150084c00f94c050e8f0ca1500` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 82 | 0x0050aa20 | RefreshShaders | `568b358c2eb400c7058c2eb40010aa50` | cc×4 | 欠落 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |
| 83 | 0x00500d50 | ToggleScripts | `e84b92ffff84c00f94c050e83092ffff` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 85 | 0x00507ba0 | ToggleConversations | `803d0865b300000f94c0a20865b30084` | (1) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 86 | 0x00500e00 | ToggleFullHelp | `e8ab850700e8f685070084c0b8f8b8a4` | cc×2 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 87 | 0x005120a0 | ShowQuestLog | `81ec14010000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |
| 88 | 0x00512220 | ShowFullQuestLog | `81ec14010000a1ac0ab30033c4898424` | cc×5 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |
| 90 | 0x005085d0 | CenterOnWorld | `83ec0c8d442404508b4424288d4c240c` | (1) | 吸収 | FUN_005084a0(0x5084a0) | FUN_005087c0(0x5087c0) |
| 91 | 0x0050ec90 | ToggleGrass | `8b0d9460b30085c9743d8a4118f6d024` | cc×5 | 欠落 | FUN_0050ebd0(0x50ebd0) | FUN_0050ed50(0x50ed50) |
| 92 | 0x00505120 | AddFaceAnimNote | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 93 | 0x00513bb0 | RefreshINI | `81ec08010000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00513810(0x513810) | FUN_00513c90(0x513c90) |
| 94 | 0x00507a00 | ToggleEmotions | `803d6c20b100000f94c0a26c20b10084` | cc×8 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |
| 98 | 0x00507740 | PlayerSpellBook | `568b35983ab3005783c62c33ff85f674` | cc×8 | 欠落 | FUN_00507650(0x507650) | FUN_00507800(0x507800) |
| 99 | 0x005007a0 | PrintAiList | `6a00b900bdb300e894631700688cb7a4` | cc×4 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 102 | 0x005023d0 | SaveGame | `81ec10030000a1ac0ab30033c4898424` | cc×6 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 103 | 0x00502500 | LoadGame | `81ec10030000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 104 | 0x00507960 | TestAllCells | `518b4c241c8b5424188d0424508b4424` | cc×2 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |
| 105 | 0x00500e60 | SaveWorld | `81ec08020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 106 | 0x00507a30 | ReloadCurrentClimate | `56e86ab403008b700c6aff8bcee83e3c` | cc×2 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |
| 107 | 0x00507a90 | ReloadCurrentWeather | `56e80ab403008b70106aff8bcee8de3b` | cc×6 | 欠落 | FUN_00507800(0x507800) | FUN_00507ae0(0x507ae0) |
| 110 | 0x00512910 | MoveToQuestTarget | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |
| 111 | 0x005007c0 | PrintNPCDialog | `b900bdb300e8c6651700b001c3cccccc` | cc×4 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 112 | 0x005007d0 | ShowSubtitle | `518b4c241c8b5424188d0424508b4424` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 113 | 0x00500820 | ShowRenderPasses | `b001a2d82cb400c3cccccccccccccccc` | (1) | 吸収 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 114 | 0x00500830 | FreezeRenderAccumulation | `803dda2cb400000f94c0a2da2cb40084` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 115 | 0x00500860 | ToggleOcclusion | `803d972eb400000f94c0a2972eb40084` | cc×2 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 116 | 0x00500890 | OutputMemContexts | `81ec08020000a1ac0ab30033c4898424` | cc×2 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 117 | 0x005009e0 | OutputMemStats | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 118 | 0x00500f70 | ToggleDetectionStats | `51803d9abdb300008b54241c0f94c08d` | cc×3 | 欠落 | FUN_00500d90(0x500d90) | FUN_00501040(0x501040) |
| 120 | 0x00507ff0 | SetTargetRefractionFire | `83ec0c803d3e2fb40000570f845b0100` | (1) | 吸収 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 121 | 0x00508180 | ToggleRefractionDebug | `803d3e2fb400007421803d842eb40000` | cc×4 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 122 | 0x00507c00 | ToggleCharControllerShape | `8b44240c85c0744f6a00687030b00068` | cc×2 | 欠落 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 123 | 0x00508340 | ShowHeadTrackTarget | `8b44240c566a00687030b000685430b0` | cc×8 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 128 | 0x00503ce0 | ToggleHDRDebug | `803d7030b400007412803de431b40000` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 129 | 0x00500c90 | RevertWorld | `a1c433b3008b0d003bb300566a0050e8` | cc×4 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 130 | 0x00500ae0 | OutputArchiveProfile | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 131 | 0x005077e0 | QuitGame | `6884c0a400e876230700a19833b300c6` | cc×3 | 欠落 | FUN_00507650(0x507650) | FUN_00507800(0x507800) |
| 132 | 0x00513b60 | SaveIniFiles | `b9f47bb0008a01880183c10184c075f5` | cc×4 | 欠落 | FUN_00513810(0x513810) | FUN_00513c90(0x513c90) |
| 133 | 0x005081f0 | SetDebugText | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 134 | 0x005081b0 | ToggleLiteBrite | `803d862eb400000f94c0803dac61b300` | cc×3 | 欠落 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 136 | 0x00500890 | ResetMemContexts | `81ec08020000a1ac0ab30033c4898424` | cc×2 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 137 | 0x0050d860 | ToggleWaterSystem | `803d3c70b00000742b6840cda400e8ed` | (0) | 吸収 | FUN_0050d7b0(0x50d7b0) | FUN_0050d8e0(0x50d8e0) |
| 138 | 0x0050d8c0 | ToggleWaterRadius | `803d3c70b00000b0017405a22a52b300` | cc×4 | 欠落 | FUN_0050d7b0(0x50d7b0) | FUN_0050d8e0(0x50d8e0) |
| 139 | 0x00500780 | ShowWhoDetectsPlayer | `6a01b900bdb300e8b46317006874b7a4` | (0) | 吸収 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 140 | 0x00508300 | ToggleCombatAI | `803d744bb100000f94c0803dac61b300` | (1) | 吸収 | FUN_00507e60(0x507e60) | FUN_005084a0(0x5084a0) |
| 141 | 0x005013e0 | ToggleFlyCam | `8b0dc433b300e805561600b001c3cccc` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 143 | 0x0050e250 | WaterShallowColor | `83ec1c8d442408508b4424388d4c2408` | (0) | 吸収 | FUN_0050d8e0(0x50d8e0) | FUN_0050e340(0x50e340) |
| 147 | 0x005068c0 | RunCellTest | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 148 | 0x0050e5a0 | StartAllQuests | `568b35983ab30081c684000000741c90` | cc×8 | 欠落 | FUN_0050e340(0x50e340) | FUN_0050e6a0(0x50e6a0) |
| 149 | 0x0050e600 | CompleteAllQuestStages | `5157e899b9feff6a0088442408e87eb9` | cc×8 | 欠落 | FUN_0050e340(0x50e340) | FUN_0050e6a0(0x50e6a0) |
| 150 | 0x00506920 | FlushNonPersistActors | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 151 | 0x00506990 | ToggleFogOfWar | `803d7c43b100000f94c0803dac61b300` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 153 | 0x0050e950 | SetGamma | `518b4c241cd9ee8b542418d91c248d04` | cc×6 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |
| 155 | 0x00506ad0 | ClearAdaptedLight | `803d7030b400007405e802982b00b001` | cc×5 | 欠落 | FUN_005069d0(0x5069d0) | FUN_00506b80(0x506b80) |
| 157 | 0x00506c80 | ShowSubSpaces | `8b0dc433b300e8051ffdff84c08b0dc4` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 159 | 0x00508a20 | CloseFile | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00508980(0x508980) | FUN_00508b80(0x508b80) |
| 160 | 0x00514500 | SetTreeMipmapBias | `6aff68482a9c0064a1000000005083ec` | (0) | 吸収 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |
| 161 | 0x00506e90 | ClearFaceGenModelData | `68b4bfa400e8c62c07008b0da033b300` | cc×6 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 166 | 0x0050b780 | SetEssential | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 167 | 0x00510620 | Rotate | `83ec308b542448538b5c24408d44240c` | (1) | 吸収 | FUN_00510580(0x510580) | FUN_005107a0(0x5107a0) |
| 168 | 0x00502390 | GetLocked | `8b44241c8b4c24188b54240c506a0051` | cc×6 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 175 | 0x00501c20 | GetSecondsPassed | `8b44241c8b4c2414506a00516a00e8dd` | cc×8 | 欠落 | FUN_00501ba0(0x501ba0) | FUN_00501c40(0x501c40) |
| 181 | 0x00501c00 | GetCurrentTime | `8b44241c506a006a006a00e8d02affff` | cc×8 | 欠落 | FUN_00501ba0(0x501ba0) | FUN_00501c40(0x501c40) |
| 184 | 0x00501cf0 | SkipAnim | `568b74241085f674258b068b90640100` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 186 | 0x00501d30 | StopCombat | `8b44240c85c07442566a00687030b000` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 187 | 0x00501e20 | GetScale | `8b44241c8b4c240c506a006a0051e8ed` | (0) | 吸収 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 192 | 0x00510b90 | RemoveSpell | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_005107a0(0x5107a0) | FUN_00510c70(0x510c70) |
| 194 | 0x005072b0 | GetButtonPressed | `8b44240c85c0740b8b4808c1e90ef6c1` | cc×8 | 欠落 | FUN_005071a0(0x5071a0) | FUN_00507320(0x507320) |
| 196 | 0x0050a150 | Enable | `568b74241085f60f84ce0000008bcee8` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 197 | 0x0050a240 | Disable | `578b7c241085ff0f84d90000008b4708` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 198 | 0x00502370 | GetDisabled | `8b44241c8b4c24188b54240c506a0051` | (1) | 吸収 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 201 | 0x00509490 | PlaySound | `51a19833b30056c7442404000000008b` | cc×6 | 欠落 | FUN_00509220(0x509220) | FUN_00509520(0x509520) |
| 202 | 0x00502630 | GetDisease | `8b44241c8b4c240c506a006a0051e8bd` | (1) | 吸収 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 203 | 0x00502650 | GetVampire | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 204 | 0x00502670 | GetClothingValue | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 209 | 0x00502870 | GetDead | `8b44241c8b4c240c506a006a0051e80d` | cc×7 | 欠落 | FUN_00502810(0x502810) | FUN_00502890(0x502890) |
| 211 | 0x005029c0 | GetGold | `8b44241c8b4c240c506a006a0051e82d` | cc×7 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |
| 212 | 0x005029e0 | GetSleeping | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |
| 213 | 0x00502b00 | GetTalkedToPC | `8b44241c8b4c240c506a006a0051e8fd` | cc×7 | 欠落 | FUN_00502aa0(0x502aa0) | FUN_00502b20(0x502b20) |
| 217 | 0x00502d30 | StartQuest | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 218 | 0x00502d80 | StopQuest | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 220 | 0x00502cb0 | SetStage | `518b54241cd9ee578b7c24248d442404` | cc×7 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 223 | 0x00502e20 | GetFactionRankDifference | `83ec088b542420568b74241833c08944` | (0) | 吸収 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 224 | 0x00502e90 | GetAlarmed | `8b44241c8b4c240c506a006a0051e86d` | cc×7 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 225 | 0x00502ef0 | IsRaining | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 226 | 0x00502fd0 | GetAttacked | `8b44241c8b4c240c506a006a0051e89d` | cc×7 | 欠落 | FUN_00502f70(0x502f70) | FUN_00503010(0x503010) |
| 227 | 0x00502ff0 | GetIsCreature | `8b44241c8b4c240c506a006a0051e8fd` | cc×8 | 欠落 | FUN_00502f70(0x502f70) | FUN_00503010(0x503010) |
| 228 | 0x005023b0 | GetLockLevel | `8b44241c8b4c24188b54240c506a0051` | cc×6 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 238 | 0x00502f10 | IsSnowing | `8b44241c8b4c240c506a006a0051e8fd` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 240 | 0x005039f0 | GetRandomPercent | `8b44241c8b4c240c506a006a0051e8ed` | cc×7 | 欠落 | FUN_00503990(0x503990) | FUN_00503a50(0x503a50) |
| 241 | 0x00509610 | StreamMusic | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00509520(0x509520) | FUN_005097a0(0x5097a0) |
| 243 | 0x00503a10 | GetLevel | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00503990(0x503990) | FUN_00503a50(0x503a50) |
| 244 | 0x00503a30 | GetArmorRating | `8b44241c8b4c240c506a006a0051e86d` | cc×8 | 欠落 | FUN_00503990(0x503990) | FUN_00503a50(0x503a50) |
| 248 | 0x0050ad00 | ShowMap | `83ec088b542420538d442408508b4424` | (0) | 吸収 | FUN_0050ac40(0x50ac40) | FUN_0050ae10(0x50ae10) |
| 251 | 0x00503b60 | AddTopic | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |
| 253 | 0x00503bc0 | SetAlert | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |
| 254 | 0x00503c40 | GetIsAlerted | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |
| 255 | 0x0050afd0 | Look | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |
| 256 | 0x0050b070 | StopLook | `8b44240c85c0743d566a00687030b000` | cc×8 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |
| 257 | 0x0050af90 | EvaluatePackage | `8b44240c6a00687030b000685430b000` | cc×8 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |
| 258 | 0x00501dd0 | Yield | `8b44240c85c07445566a00687030b000` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 259 | 0x005047e0 | EnablePlayerControls | `8b0dc433b3006a00e883e81500b001c3` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 260 | 0x005047f0 | DisablePlayerControls | `8b0dc433b3006a01e873e81500b001c3` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 261 | 0x00504800 | GetPlayerControlsDisabled | `8b44241c506a006a006a00e8602cffff` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 263 | 0x00511fa0 | PickIdle | `8b44240c535556576a00687030b00068` | cc×8 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |
| 264 | 0x00504890 | IsWeaponOut | `8b44240c85c074138b4c241c516a006a` | cc×8 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 265 | 0x005048b0 | IsTorchOut | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 266 | 0x005048d0 | IsShieldOut | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 267 | 0x005048f0 | IsYielding | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 268 | 0x005006e0 | IsActionRef | `8b4c2418d9ee8b542414568b74241057` | cc×8 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 269 | 0x00504910 | IsFacingUp | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 270 | 0x00504950 | GetKnockedState | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 271 | 0x00504970 | GetWeaponAnimType | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 272 | 0x00504990 | GetWeaponSkillType | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 273 | 0x005049b0 | GetCurrentAIPackage | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 274 | 0x005049d0 | IsWaiting | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 275 | 0x005049f0 | IsIdlePlaying | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 276 | 0x00502dd0 | CompleteQuest | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 277 | 0x00504a10 | Lock | `51568b74241485f6750532c05e59c38b` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 278 | 0x00504b00 | UnLock | `568b74241085f6750432c05ec38b4c24` | cc×8 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 279 | 0x00504ce0 | GetCrimeGold | `8b44240c85c0750332c0c38b4c241c51` | cc×6 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 280 | 0x0050b4a0 | SetCrimeGold | `51578b7c241485ff750532c05f59c356` | (1) | 吸収 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 281 | 0x00504d00 | ModCrimeGold | `578b7c241085ff750432c05fc3566a00` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 286 | 0x0050b590 | PayFine | `8b44240c85c0750332c0c36a00687030` | cc×5 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 287 | 0x00504db0 | PayFineThief | `8b44240c85c0750332c0c3566a006870` | cc×8 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 288 | 0x00504e10 | IsGuard | `8b44240c85c0750332c0c38b4c241c51` | cc×8 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 289 | 0x0050b620 | GoToJail | `8b44240c85c0750332c0c36a00687030` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 290 | 0x00504e30 | CanPayCrimeGold | `8b44240c85c0750332c0c38b4c241c51` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 291 | 0x005019e0 | GetFatiguePercentage | `8b44241c8b4c240c506a006a0051e84d` | cc×8 | 欠落 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |
| 296 | 0x005027b0 | SameFactionAsPC | `8b4c241ca1c433b3008b54240c516a00` | cc×7 | 欠落 | FUN_00502750(0x502750) | FUN_00502810(0x502810) |
| 297 | 0x005027d0 | SameRaceAsPC | `8b4c241ca1c433b3008b54240c516a00` | cc×5 | 欠落 | FUN_00502750(0x502750) | FUN_00502810(0x502810) |
| 298 | 0x005027f0 | SameSexAsPC | `8b4c241ca1c433b3008b54240c516a00` | cc×5 | 欠落 | FUN_00502750(0x502750) | FUN_00502810(0x502810) |
| 302 | 0x00501960 | KillActor | `518b4c241c8b542418568b7424148d44` | cc×6 | 欠落 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |
| 303 | 0x00510150 | ResurrectActor | `5156578b7c24186a00687030b0006854` | (1) | 吸収 | FUN_0050ff70(0x50ff70) | FUN_00510480(0x510480) |
| 304 | 0x00504e50 | IsTalking | `8b44240c85c0750332c0c38b4c241c51` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 305 | 0x00504e70 | GetWalkSpeed | `8b44240c85c0750332c0c38b4c241c51` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 306 | 0x00504e90 | GetCurrentAIProcedure | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 307 | 0x00504eb0 | GetTrespassWarningLevel | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 308 | 0x00504ed0 | IsTrespassing | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 309 | 0x00504ef0 | IsInMyOwnedCell | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 310 | 0x00502f30 | GetWindSpeed | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 311 | 0x00502f50 | GetCurrentWeatherPercent | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 313 | 0x00504f10 | IsContinuingPackagePCNear | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 315 | 0x0050b6a0 | RemoveScriptPackage | `8b44240c566a00687030b000685430b0` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 316 | 0x00504f30 | CanHaveFlames | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 317 | 0x00504f50 | HasFlames | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 318 | 0x00504f70 | AddFlames | `568b74241085f60f84970000008b068b` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 319 | 0x00505020 | RemoveFlames | `568b74241085f674618b068b90540100` | cc×8 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 320 | 0x00505090 | GetOpenState | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504c60(0x504c60) | FUN_005050b0(0x5050b0) |
| 322 | 0x00502a00 | GetSitting | `8b44241c8b4c240c506a006a0051e8cd` | cc×8 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |
| 323 | 0x00502a20 | GetFurnitureMarkerID | `8b44241c8b4c240c506a006a0051e87d` | cc×8 | 欠落 | FUN_00502960(0x502960) | FUN_00502a40(0x502a40) |
| 327 | 0x00501760 | SetSize | `518b4c241cd9ee8b542418d91c24568b` | cc×6 | 欠落 | FUN_005016d0(0x5016d0) | FUN_005017e0(0x5017e0) |
| 328 | 0x00500450 | RemoveMe | `518b4c241c8b54241855568b74241857` | cc×7 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |
| 329 | 0x005005f0 | DropMe | `568b74241085f65774468b7c241885ff` | cc×8 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |
| 333 | 0x005051d0 | GetDayOfWeek | `8b44241c506a006a006a00e89003ffff` | cc×5 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 334 | 0x005051f0 | IsPlayerInJail | `8b44241c506a006a006a00e8c003ffff` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 337 | 0x0050b700 | WakeUpPC | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 338 | 0x00505210 | IsPCSleeping | `8b44241c506a006a006a00e8302effff` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 339 | 0x00505230 | IsPCAMurderer | `8b44241c506a006a006a00e8c003ffff` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 340 | 0x00505250 | SetCombatStyle | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 342 | 0x005129e0 | SelectPlayerSpell | `518b4c241c8b5424188d0424508b4424` | cc×4 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |
| 344 | 0x005053d0 | IsActorDetected | `518b442410566a00687030b000685430` | cc×2 | 欠落 | FUN_00505350(0x505350) | FUN_00505480(0x505480) |
| 346 | 0x0050b810 | Wait | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 347 | 0x0050b920 | StopWaiting | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 348 | 0x005053b0 | IsSwimming | `8b44240c85c0750332c0c38b4c241c51` | cc×7 | 欠落 | FUN_00505350(0x505350) | FUN_00505480(0x505480) |
| 349 | 0x00502350 | ScriptEffectElapsedSeconds | `d9ee8b44241885c08b4c241cdd19740c` | cc×8 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 351 | 0x0050baa0 | GetPCSleepHours | `a1c433b300db80900500008b4c241cb0` | cc×7 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 352 | 0x0050bac0 | SetPCSleepHours | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 353 | 0x00505460 | GetAmountSoldStolen | `8b44241c8b4c240c506a006a0051e82d` | cc×4 | 欠落 | FUN_00505350(0x505350) | FUN_00505480(0x505480) |
| 354 | 0x0050bb20 | ModAmountSoldStolen | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 361 | 0x0050be00 | SetPCFactionSteal | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 363 | 0x0050be80 | SetPCFactionAttack | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 365 | 0x0050bf00 | SetPCFactionSubmitAuthority | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 366 | 0x00505660 | GetDestroyed | `8b44241c8b4c240c506a006a0051e84d` | cc×5 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |
| 367 | 0x00505680 | SetDestroyed | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |
| 368 | 0x0050bf80 | GetActionRef | `d9ee568b74241085f6578b7c2424dd1f` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 369 | 0x0050bff0 | GetSelf | `d9ee568b74241085f6578b7c2424dd1f` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 370 | 0x0050c160 | GetContainer | `837c240c00d9ee8b4c241cdd19c74424` | (1) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 371 | 0x0050c230 | GetForceRun | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 372 | 0x0050c290 | SetForceRun | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 373 | 0x0050c330 | GetForceSneak | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 374 | 0x0050c390 | SetForceSneak | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 375 | 0x0050d020 | AdvancePCSkill | `81ec0c020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |
| 376 | 0x005056f0 | AdvancePCLevel | `833dc433b300007405e822770a00b001` | cc×8 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |
| 378 | 0x005057d0 | GetDoorDefaultOpen | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 380 | 0x00505810 | ShowClassMenu | `8b0dc433b30085c9742a56e800db0d00` | (1) | 吸収 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 381 | 0x00505850 | ShowRaceMenu | `833dc433b300007405e8825f0700b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 382 | 0x00505870 | ShowBirthSignMenu | `833dc433b300007405e832510700b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 384 | 0x0050c560 | SetOpenState | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |
| 388 | 0x00505930 | GetPersuasionNumber | `8b44241c8b4c240c506a006a0051e88d` | cc×7 | 欠落 | FUN_005058d0(0x5058d0) | FUN_00505990(0x505990) |
| 389 | 0x0050c620 | VampireFeed | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |
| 390 | 0x00505970 | HasVampireFed | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_005058d0(0x5058d0) | FUN_00505990(0x505990) |
| 392 | 0x005059f0 | GetClassDefaultMatch | `8b44241c8b4c240c506a006a0051e87d` | cc×7 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 394 | 0x005032d0 | SetInChargen | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_00503270(0x503270) | FUN_00503330(0x503330) |
| 395 | 0x0050c070 | GetCombatTarget | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 396 | 0x0050c0f0 | GetPackageTarget | `8b44240cd9ee568b7424206a00dd1e68` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 397 | 0x00505890 | ShowSpellMaking | `833dc433b300007405e8222e0d00b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 398 | 0x005058b0 | ShowEnchantment | `833dc433b300007405e802c60900b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 399 | 0x00505a30 | SetGhost | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 400 | 0x00505a10 | GetIsGhost | `8b44241c8b4c240c506a006a0051e8dd` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 403 | 0x0050c6e0 | SetClass | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |
| 404 | 0x00505ac0 | SetUnconscious | `518b4c241c8b542418568b7424148d44` | cc×4 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 405 | 0x00505b50 | GetUnconscious | `8b44241c8b4c240c506a006a0051e80d` | cc×6 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 406 | 0x00505b70 | SetRestrained | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 407 | 0x00505c00 | GetRestrained | `8b44241c8b4c240c506a006a0051e8dd` | cc×6 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 411 | 0x0050c980 | ModPCFame | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 412 | 0x00505c20 | GetPCFame | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 413 | 0x0050ca90 | ModPCInfamy | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 414 | 0x00505c40 | GetPCInfamy | `8b44241c8b4c240c506a006a0051e85d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 415 | 0x0050ca10 | SetPCFame | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 416 | 0x0050cb20 | SetPCInfamy | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 417 | 0x005033f0 | GetIsPlayableRace | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00503390(0x503390) | FUN_00503410(0x503410) |
| 418 | 0x00505c60 | GetOffersServicesNow | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 419 | 0x00513fc0 | GetGameSetting | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00513e90(0x513e90) | FUN_00514660(0x514660) |
| 420 | 0x00501d80 | StopCombatAlarmOnActor | `8b44240c85c0743d566a00687030b000` | cc×3 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 421 | 0x00503710 | GetUsedItemLevel | `8b44241c8b4c240c506a006a0051e87d` | cc×8 | 欠落 | FUN_005036b0(0x5036b0) | FUN_00503750(0x503750) |
| 422 | 0x00503730 | GetUsedItemActivate | `8b44241c8b4c240c506a006a0051e89d` | cc×8 | 欠落 | FUN_005036b0(0x5036b0) | FUN_00503750(0x503750) |
| 425 | 0x00505c80 | ModBarterGold | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 426 | 0x0050cbc0 | SetBarterGold | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 427 | 0x00505d10 | GetBarterGold | `8b44241c8b4c240c506a006a0051e85d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 428 | 0x00505d90 | IsTimePassing | `8b44241c8b4c240c506a006a0051e83d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 429 | 0x00502eb0 | IsPleasant | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 430 | 0x00502ed0 | IsCloudy | `8b44241c8b4c240c506a006a0051e87d` | cc×8 | 欠落 | FUN_00502c40(0x502c40) | FUN_00502f70(0x502f70) |
| 432 | 0x005052d0 | SetQuestObject | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 433 | 0x00501890 | ForceActorValue | `83ec108b542428568b7424208d442408` | (0) | 吸収 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |
| 434 | 0x0050d020 | ModPCSkill | `81ec0c020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |
| 436 | 0x0050d460 | EnableFastTravel | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 437 | 0x00505db0 | GetArmorRatingUpperBody | `8b44241c8b4c240c506a006a0051e82d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 438 | 0x0050c1c0 | GetParentRef | `d9ee568b74241085f6578b7c2424dd1f` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 439 | 0x0050d4c0 | PlayBink | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 441 | 0x00500570 | IsOwner | `8b4c2418d9ee8b542414568b74242057` | cc×5 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |
| 442 | 0x005075a0 | SetOwnership | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |
| 445 | 0x00505ee0 | IsHorseStolen | `8b44241c8b4c240c506a006a0051e82d` | cc×3 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |
| 446 | 0x00512ae0 | SetCellFullName | `81ec0c020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |
| 447 | 0x00512bb0 | SetActorFullName | `81ec14020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |
| 448 | 0x00504930 | IsLeftUp | `8b44240c85c074138b4c241c516a006a` | cc×2 | 欠落 | FUN_00504820(0x504820) | FUN_00504bb0(0x504bb0) |
| 449 | 0x00505f20 | IsSneaking | `8b44241c8b4c240c506a006a0051e8bd` | cc×7 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |
| 450 | 0x00505f40 | IsRunning | `8b44241c8b4c240c506a006a0051e85d` | cc×7 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |
| 452 | 0x00505fc0 | IsInCombat | `8b44241c8b4c240c506a006a0051e85d` | cc×5 | 欠落 | FUN_00505f60(0x505f60) | FUN_00505fe0(0x505fe0) |
| 453 | 0x0050d5e0 | SetPackDuration | `51d9ee5657d95c24088b7c24186a0068` | cc×8 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 458 | 0x00506260 | ResetInterior | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |
| 459 | 0x00510a90 | IsAnimPlaying | `d9ee538b5c2420dd1b568b74241485f6` | cc×8 | 欠落 | FUN_005107a0(0x5107a0) | FUN_00510c70(0x510c70) |
| 460 | 0x0050d680 | SetActorAlpha | `518b4c241cd9ee8b542418d91c24568b` | cc×6 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 461 | 0x005062b0 | EnableLinkedPathPoints | `8b44240c85c0740b6a0150e830effdff` | (0) | 吸収 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |
| 462 | 0x005062d0 | DisableLinkedPathPoints | `8b44240c85c0740b6a0050e810effdff` | cc×8 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |
| 463 | 0x005062f0 | IsInInterior | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |
| 465 | 0x00501120 | ToggleActorsAI | `8b44240c6a00687030b000685430b000` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 466 | 0x00501180 | IsActorsAIOff | `8b44240c6a00687030b000685430b000` | cc×7 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 467 | 0x0050cc80 | SetInvestmentGold | `5156578b7c24186a00687030b0006854` | cc×7 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 468 | 0x00505d50 | GetInvestmentGold | `8b44241c8b4c240c506a006a0051e8bd` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 469 | 0x00505d70 | IsActorUsingATorch | `8b44241c8b4c240c506a006a0051e8fd` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 471 | 0x0050cfb0 | ResetFallDamageTimer | `518b442410566a00687030b000685430` | cc×5 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |
| 472 | 0x00505d30 | IsXBox | `8b44241c8b4c240c506a006a0051e83d` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 476 | 0x00506370 | IsActorEvil | `8b44241c8b4c240c506a006a0051e8ad` | cc×5 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 477 | 0x00506390 | IsActorAVictim | `8b44241c8b4c240c506a006a0051e80d` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 478 | 0x00505950 | GetTotalPersuasionNumber | `8b44241c8b4c240c506a006a0051e88d` | cc×8 | 欠落 | FUN_005058d0(0x5058d0) | FUN_00505990(0x505990) |
| 479 | 0x005093b0 | SetScale | `518b4c241cd9ee8b542418d91c24568b` | cc×8 | 欠落 | FUN_00509220(0x509220) | FUN_00509520(0x509520) |
| 480 | 0x00501e40 | ModScale | `518b4c241cd9ee8b542418d91c24568b` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 481 | 0x005063b0 | GetIdleDoneOnce | `8b44241c8b4c240c506a006a0051e81d` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 482 | 0x00508700 | KillAllActors | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_005084a0(0x5084a0) | FUN_005087c0(0x5087c0) |
| 483 | 0x005063d0 | GetNoRumors | `8b44240c53568b742424566a006a0050` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 486 | 0x00506410 | WhichServiceMenu | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 487 | 0x00506450 | TriggerHitShader | `518b4c241cd9e88b542418d91c248d04` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 488 | 0x005064a0 | RefreshTopicList | `e8cb940900b001c3cccccccccccccccc` | cc×2 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 489 | 0x0050e320 | Reset3DState | `568b74241085f6740f8bcee8c0c1fcff` | cc×7 | 欠落 | FUN_0050d8e0(0x50d8e0) | FUN_0050e340(0x50e340) |
| 490 | 0x005064b0 | IsRidingHorse | `8b44240c53568b742424566a006a0050` | cc×8 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 491 | 0x005021e0 | DispelAllSpells | `8b44240c85c074256a00687030b00068` | (1) | 吸収 | FUN_00502140(0x502140) | FUN_00502270(0x502270) |
| 492 | 0x00506570 | IsTurnArrest | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 495 | 0x00506530 | IsInDangerousWater | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 496 | 0x005071d0 | EssentialDeathReload | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_005071a0(0x5071a0) | FUN_00507320(0x507320) |
| 497 | 0x0050aa40 | SetShowQuestItems | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |
| 498 | 0x0050aaa0 | DuplicateNPCStats | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |
| 499 | 0x005028f0 | ResetHealth | `51568b74241485f674538b068b909001` | cc×7 | 欠落 | FUN_00502890(0x502890) | FUN_00502960(0x502960) |
| 500 | 0x00506750 | SetIgnoreFriendlyHits | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 501 | 0x005067c0 | GetIgnoreFriendlyHits | `8b44240c53568b742424566a006a0050` | cc×8 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 502 | 0x005064f0 | IsPlayersLastRiddenHorse | `8b44240c53568b742424566a006a0050` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 504 | 0x00506810 | SetItemValue | `518b4c241c8b542418568b7424148d44` | cc×5 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 505 | 0x005131f0 | SetRigidBodyMass | `8b4c24188b54241483ec20568b742430` | cc×8 | 欠落 | FUN_00513090(0x513090) | FUN_00513280(0x513280) |
| 507 | 0x00507b90 | ReleaseWeatherOverride | `e80bb30300c7401c00000000b001c3cc` | (1) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 508 | 0x005012f0 | SetAllReachable | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 509 | 0x00501340 | SetAllVisible | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 510 | 0x00501390 | SetNoAvoidance | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 511 | 0x00506af0 | SendTrespassAlarm | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005069d0(0x5069d0) | FUN_00506b80(0x506b80) |
| 512 | 0x0050e9d0 | SetSceneIsComplex | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |
| 513 | 0x0050a3e0 | Autosave | `803da45bb00000740b8b0d003bb300e8` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 516 | 0x00506d00 | IsActor | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 517 | 0x00506cc0 | IsEssential | `8b44240c568b742420566a006a0050e8` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 519 | 0x005007d0 | ShowDialogSubtitles | `518b4c241c8b5424188d0424508b4424` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 521 | 0x00506d40 | IsPlayerMovingIntoNewSpace | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 522 | 0x00511570 | CreateFullActorCopy | `d9ee558b6c2420dd5d00578b7c241485` | cc×8 | 欠落 | FUN_00510e60(0x510e60) | FUN_00511720(0x511720) |
| 523 | 0x0050a340 | DeleteFullActorCopy | `d9ee8b44241c56dd188b74241085f674` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 524 | 0x00506d80 | GetTimeDead | `8b44240c568b742420566a006a0050e8` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 525 | 0x00505f00 | GetPlayerHasLastRiddenHorse | `8b44241c8b4c240c506a006a0051e81d` | cc×7 | 欠落 | FUN_00505e60(0x505e60) | FUN_00505f60(0x505f60) |
| 526 | 0x00500c60 | PurgeCellBuffers | `8b0da033b3006a006a01e8c119f4ff8b` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 527 | 0x0050ea30 | SetPlayerInSEWorld | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |
| 528 | 0x00506dc0 | GetPlayerInSEWorld | `8b44241c8b4c240c506a006a0051e81d` | cc×7 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 530 | 0x00506de0 | SetActorsAI | `568b7424108b068b90900100008bceff` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 531 | 0x00507620 | ClearOwnership | `568b74241085f674168d4e44e8cf7ff1` | cc×3 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |

---

## 4. P2 ギャップ (台帳表由来)

`tmp\re\svm_495_miss_addrs.md` と `docs\RE_EXE_REPORT.md` のオペコード台帳表の
Impl Addr 列および外部呼出(先頭5)列に現れるアドレスのうち、FUN_* が存在しないもの。

### 4.1 Impl Addr 列ギャップ (75件)

| opid | name | impl | 出典 | prologue hex | CC | 判定 | 直前ラベル | 直後ラベル |
|------|------|------|------|-------------|-----|------|-----------|-----------|
| 0x0015 | OnLoad | 0x00504560 | svm_495_miss_addrs | `837c240c00d9ee568b742420dd1e7420` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 0x0019 | OnStartCombat | 0x005041d0 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |
| 0x001C | OnActorEquip | 0x00503e10 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 0x0010 | OnPackageDone | 0x00504460 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 0x001D | OnActorUnequip | 0x00503e90 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 0x0011 | ScriptEffectStart | 0x005022f0 | svm_495_miss_addrs | `d9ee8b44241885c08b4c241cdd197413` | cc×3 | 欠落 | FUN_00502270(0x502270) | FUN_00502690(0x502690) |
| 0x0018 | OnTrigger | 0x00504660 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 0x0017 | OnSell | 0x00503d90 | svm_495_miss_addrs | `518b4c24188b542414568b742414578b` | cc×8 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 0x101D | RemoveSpell | 0x00510b90 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_005107a0(0x5107a0) | FUN_00510c70(0x510c70) |
| 0x1064 | PickIdle | 0x00511fa0 | svm_495_miss_addrs | `8b44240c535556576a00687030b00068` | cc×8 | 欠落 | FUN_00511c10(0x511c10) | FUN_005123a0(0x5123a0) |
| 0x112B | DisableLinkedPathPoints | 0x005062d0 | svm_495_miss_addrs | `8b44240c85c0740b6a0050e810effdff` | cc×8 | 欠落 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |
| 0x1146 | Reset3DState | 0x0050e320 | svm_495_miss_addrs | `568b74241085f6740f8bcee8c0c1fcff` | cc×7 | 欠落 | FUN_0050d8e0(0x50d8e0) | FUN_0050e340(0x50e340) |
| 0x105A | SetAlert | 0x00503bc0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |
| 0x112A | EnableLinkedPathPoints | 0x005062b0 | svm_495_miss_addrs | `8b44240c85c0740b6a0150e830effdff` | (0) | 吸収 | FUN_005061b0(0x5061b0) | FUN_00506310(0x506310) |
| 0x1117 | SetOwnership | 0x005075a0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |
| 0x1017 | StopCombat | 0x00501d30 | svm_495_miss_addrs | `8b44240c85c07442566a00687030b000` | cc×8 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 0x105C | Look | 0x0050afd0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×2 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |
| 0x10EC | SetGhost | 0x00505a30 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 0x10CC | SetDestroyed | 0x00505680 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00505600(0x505600) | FUN_00505710(0x505710) |
| 0x108C | ResurrectActor | 0x00510150 | svm_495_miss_addrs | `5156578b7c24186a00687030b0006854` | (1) | 吸収 | FUN_0050ff70(0x50ff70) | FUN_00510480(0x510480) |
| 0x1061 | DisablePlayerControls | 0x005047f0 | svm_495_miss_addrs | `8b0dc433b3006a01e873e81500b001c3` | (0) | 吸収 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 0x10DD | SetOpenState | 0x0050c560 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |
| 0x1058 | AddTopic | 0x00503b60 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_00503b00(0x503b00) | FUN_00503c60(0x503c60) |
| 0x1060 | EnablePlayerControls | 0x005047e0 | svm_495_miss_addrs | `8b0dc433b3006a00e883e81500b001c3` | cc×8 | 欠落 | FUN_00504310(0x504310) | FUN_00504820(0x504820) |
| 0x1003 | SetEssential | 0x0050b780 | svm_495_miss_addrs | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 0x1101 | StopCombatAlarmOnActor | 0x00501d80 | svm_495_miss_addrs | `8b44240c85c0743d566a00687030b000` | cc×3 | 欠落 | FUN_00501c40(0x501c40) | FUN_00501ef0(0x501ef0) |
| 0x1144 | TriggerHitShader | 0x00506450 | svm_495_miss_addrs | `518b4c241cd9e88b542418d91c248d04` | cc×3 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 0x1129 | SetActorAlpha | 0x0050d680 | svm_495_miss_addrs | `518b4c241cd9ee8b542418d91c24568b` | cc×6 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 0x105D | StopLook | 0x0050b070 | svm_495_miss_addrs | `8b44240c85c0743d566a00687030b000` | cc×8 | 欠落 | FUN_0050ae10(0x50ae10) | FUN_0050b0c0(0x50b0c0) |
| 0x10F3 | SetRestrained | 0x00505b70 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 0x1151 | SetIgnoreFriendlyHits | 0x00506750 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×7 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 0x110E | ForceActorValue | 0x00501890 | svm_495_miss_addrs | `83ec108b542428568b7424208d442408` | (0) | 吸収 | FUN_005017e0(0x5017e0) | FUN_00501a00(0x501a00) |
| 0x10F1 | SetUnconscious | 0x00505ac0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×4 | 欠落 | FUN_00505990(0x505990) | FUN_00505dd0(0x505dd0) |
| 0x10F8 | ModPCFame | 0x0050c980 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 0x10B1 | SetCombatStyle | 0x00505250 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 0x1158 | ReleaseWeatherOverride | 0x00507b90 | svm_495_miss_addrs | `e80bb30300c7401c00000000b001c3cc` | (1) | 吸収 | FUN_00507ae0(0x507ae0) | FUN_00507e60(0x507e60) |
| 0x113C | SetScale | 0x005093b0 | svm_495_miss_addrs | `518b4c241cd9ee8b542418d91c24568b` | cc×8 | 欠落 | FUN_00509220(0x509220) | FUN_00509520(0x509520) |
| 0x1055 | ShowMap | 0x0050ad00 | svm_495_miss_addrs | `83ec088b542420538d442408508b4424` | (0) | 吸収 | FUN_0050ac40(0x50ac40) | FUN_0050ae10(0x50ae10) |
| 0x110F | ModPCSkill | 0x0050d020 | svm_495_miss_addrs | `81ec0c020000a1ac0ab30033c4898424` | cc×4 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |
| 0x1150 | ResetHealth | 0x005028f0 | svm_495_miss_addrs | `51568b74241485f674538b068b909001` | cc×7 | 欠落 | FUN_00502890(0x502890) | FUN_00502960(0x502960) |
| 0x1004 | Rotate | 0x00510620 | svm_495_miss_addrs | `83ec308b542448538b5c24408d44240c` | (1) | 吸収 | FUN_00510580(0x510580) | FUN_005107a0(0x5107a0) |
| 0x115D | SetSceneIsComplex | 0x0050e9d0 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |
| 0x1170 | ClearOwnership | 0x00507620 | svm_495_miss_addrs | `568b74241085f674168d4e44e8cf7ff1` | cc×3 | 欠落 | FUN_005074f0(0x5074f0) | FUN_00507650(0x507650) |
| 0x1098 | RemoveScriptPackage | 0x0050b6a0 | svm_495_miss_addrs | `8b44240c566a00687030b000685430b0` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 0x10A5 | RemoveMe | 0x00500450 | svm_495_miss_addrs | `518b4c241c8b54241855568b74241857` | cc×7 | 欠落 | FUN_005003f0(0x5003f0) | FUN_00500650(0x500650) |
| 0x10C6 | SetPCFactionSteal | 0x0050be00 | svm_495_miss_addrs | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 0x110D | SetQuestObject | 0x005052d0 | svm_495_miss_addrs | `518b442420d9ee8d0c24dd188b44241c` | cc×8 | 欠落 | FUN_005050b0(0x5050b0) | FUN_00505350(0x505350) |
| 0x1156 | SetRigidBodyMass | 0x005131f0 | svm_495_miss_addrs | `8b4c24188b54241483ec20568b742430` | cc×8 | 欠落 | FUN_00513090(0x513090) | FUN_00513280(0x513280) |
| 0x10AE | WakeUpPC | 0x0050b700 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×6 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 0x10D1 | SetForceRun | 0x0050c290 | svm_495_miss_addrs | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 0x114E | SetShowQuestItems | 0x0050aa40 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | (0) | 吸収 | FUN_0050a8a0(0x50a8a0) | FUN_0050ab80(0x50ab80) |
| 0x116F | SetActorsAI | 0x00506de0 | svm_495_miss_addrs | `568b7424108b068b90900100008bceff` | cc×8 | 欠落 | FUN_00506b80(0x506b80) | FUN_00506f00(0x506f00) |
| 0x10D3 | SetForceSneak | 0x0050c390 | svm_495_miss_addrs | `5156578b7c24186a00687030b0006854` | cc×8 | 欠落 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 0x1145 | RefreshTopicList | 0x005064a0 | svm_495_miss_addrs | `e8cb940900b001c3cccccccccccccccc` | cc×2 | 欠落 | FUN_00506310(0x506310) | FUN_005065b0(0x5065b0) |
| 0x114D | EssentialDeathReload | 0x005071d0 | svm_495_miss_addrs | `81ec08020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_005071a0(0x5071a0) | FUN_00507320(0x507320) |
| 0x116B | PurgeCellBuffers | 0x00500c60 | svm_495_miss_addrs | `8b0da033b3006a006a01e8c119f4ff8b` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 0x116C | SetPlayerInSEWorld | 0x0050ea30 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050e6a0(0x50e6a0) | FUN_0050eab0(0x50eab0) |
| 0x1159 | SetAllReachable | 0x005012f0 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 0x1164 | ShowDialogSubtitles | 0x005007d0 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×3 | 欠落 | FUN_00500650(0x500650) | FUN_00500d90(0x500d90) |
| 0x10B7 | Wait | 0x0050b810 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050b3e0(0x50b3e0) | FUN_0050bb70(0x50bb70) |
| 0x10C8 | SetPCFactionAttack | 0x0050be80 | svm_495_miss_addrs | `83ec088b5424208d442404508b442420` | (0) | 吸収 | FUN_0050bd80(0x50bd80) | FUN_0050c430(0x50c430) |
| 0x10FC | SetPCFame | 0x0050ca10 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 0x10FD | SetPCInfamy | 0x0050cb20 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×8 | 欠落 | FUN_0050c8d0(0x50c8d0) | FUN_0050cd30(0x50cd30) |
| 0x111C | SetActorFullName | 0x00512bb0 | svm_495_miss_addrs | `81ec14020000a1ac0ab30033c4898424` | cc×8 | 欠落 | FUN_00512870(0x512870) | FUN_00512ca0(0x512ca0) |
| 0x1122 | SetPackDuration | 0x0050d5e0 | svm_495_miss_addrs | `51d9ee5657d95c24088b7c24186a0068` | cc×8 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 0x1134 | ResetFallDamageTimer | 0x0050cfb0 | svm_495_miss_addrs | `518b442410566a00687030b000685430` | cc×5 | 欠落 | FUN_0050cd30(0x50cd30) | FUN_0050d3e0(0x50d3e0) |
| 0x115A | SetAllVisible | 0x00501340 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | (1) | 吸収 | FUN_00501040(0x501040) | FUN_00501670(0x501670) |
| 0x115C | SendTrespassAlarm | 0x00506af0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_005069d0(0x5069d0) | FUN_00506b80(0x506b80) |
| 0x115E | Autosave | 0x0050a3e0 | svm_495_miss_addrs | `803da45bb00000740b8b0d003bb300e8` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |
| 0x10EA | ShowSpellMaking | 0x00505890 | svm_495_miss_addrs | `833dc433b300007405e8222e0d00b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 0x10EB | ShowEnchantment | 0x005058b0 | svm_495_miss_addrs | `833dc433b300007405e802c60900b001` | cc×8 | 欠落 | FUN_00505770(0x505770) | FUN_005058d0(0x5058d0) |
| 0x10F0 | SetClass | 0x0050c6e0 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×8 | 欠落 | FUN_0050c430(0x50c430) | FUN_0050c790(0x50c790) |
| 0x1111 | EnableFastTravel | 0x0050d460 | svm_495_miss_addrs | `518b4c241c8b5424188d0424508b4424` | cc×7 | 欠落 | FUN_0050d3e0(0x50d3e0) | FUN_0050d740(0x50d740) |
| 0x1155 | SetItemValue | 0x00506810 | svm_495_miss_addrs | `518b4c241c8b542418568b7424148d44` | cc×5 | 欠落 | FUN_00506680(0x506680) | FUN_005069d0(0x5069d0) |
| 0x1168 | DeleteFullActorCopy | 0x0050a340 | svm_495_miss_addrs | `d9ee8b44241c56dd188b74241085f674` | cc×8 | 欠落 | FUN_00509b30(0x509b30) | FUN_0050a400(0x50a400) |

### 4.2 外部呼出リストギャップ (13件)

| opid | name | call_addr | 出典 | prologue hex | CC | 判定 | 直前ラベル | 直後ラベル |
|------|------|-----------|------|-------------|-----|------|-----------|-----------|
| 0x1000 | MessageBox | 0x00981630 | svm_495_miss_addrs | `8b54240c8b4c240485d2746933c08a44` | cc×8 | 欠落 | FUN_0098129a(0x98129a) | FUN_009816f0(0x9816f0) |
| 0x1000 | MessageBox | 0x00984bcf | svm_495_miss_addrs | `6a106878faaf00e8c579000033c08945` | (0) | 吸収 | FUN_00984a82(0x984a82) | FUN_00984c1c(0x984c1c) |
| 0x112B | DisableLinkedPathPoints | 0x004e51f0 | svm_495_miss_addrs | `a1a033b3008b483485c9741be86f9ffc` | cc×8 | 欠落 | FUN_004e5170(0x4e5170) | FUN_004e5280(0x4e5280) |
| 0x1061 | DisablePlayerControls | 0x004f7470 | svm_495_miss_addrs | `d9ee8b442410dd188b0dc433b30080b9` | cc×8 | 欠落 | FUN_004f7330(0x4f7330) | FUN_004f74b0(0x4f74b0) |
| 0x10F3 | SetRestrained | 0x005e8e60 | svm_495_miss_addrs | `807c240400568bf174236a05e80fd8ff` | cc×3 | 欠落 | FUN_005e8de0(0x5e8de0) | FUN_005e8eb0(0x5e8eb0) |
| 0x1151 | SetIgnoreFriendlyHits | 0x0046ab20 | svm_495_miss_addrs | `807c240400740a81490800001000c204` | cc×5 | 欠落 | FUN_0046aa50(0x46aa50) | FUN_0046ab40(0x46ab40) |
| 0x10F1 | SetUnconscious | 0x005e8e30 | svm_495_miss_addrs | `807c240400740dc744240403000000e9` | cc×8 | 欠落 | FUN_005e8de0(0x5e8de0) | FUN_005e8eb0(0x5e8eb0) |
| 0x110F | ModPCSkill | 0x0065fa90 | svm_495_miss_addrs | `518b442408d9ee56d95c24048bf18d48` | cc×8 | 欠落 | FUN_0065fa40(0x65fa40) | FUN_0065fad0(0x65fad0) |
| 0x1156 | SetRigidBodyMass | 0x0088bbe0 | svm_495_miss_addrs | `53568b74240c32db85f6742a56e87eed` | cc×8 | 欠落 | FUN_0088bbb0(0x88bbb0) | FUN_0088bc20(0x88bc20) |
| 0x10AE | WakeUpPC | 0x0057b4c0 | svm_495_miss_addrs | `6a016a00e8976c000083c40885c00f84` | (1) | 吸収 | FUN_0057b420(0x57b420) | FUN_0057b560(0x57b560) |
| 0x1145 | RefreshTopicList | 0x0059f970 | svm_495_miss_addrs | `5668f1030000e8f5a1feff83c4048bf0` | cc×8 | 欠落 | FUN_0059f640(0x59f640) | FUN_0059f9b0(0x59f9b0) |
| 0x114D | EssentialDeathReload | 0x009811e2 | svm_495_miss_addrs | `3b0dac0ab3007502f3c3e9abb200006a` | (0) | 吸収 | FUN_00980dca(0x980dca) | FUN_0098129a(0x98129a) |
| 0x10EA | ShowSpellMaking | 0x005d86c0 | svm_495_miss_addrs | `516811040000e8a514fbff83c40485c0` | cc×8 | 欠落 | FUN_005d8660(0x5d8660) | FUN_005d8900(0x5d8900) |

---

## 5. P3 実例5件の確認結果

背景で挙げられた既知アドレスがデコンパイルに本当に存在しないかを生バイト検証。

| VA | ラベル | 存在 | refs | prologue hex (24B) | CC | 判定 | 直前ラベル | 直後ラベル |
|----|--------|------|------|-------------------|-----|------|-----------|-----------|
| 0x005e61b0 | `FUN_005E61B0` | ✗ 不存在 | 0 | `51568bf18b0db0a6b3006a02e8dfccf8ffd81da8faa200df` | cc×8 | 欠落 | FUN_005e6110(0x5e6110) | FUN_005e65b0(0x5e65b0) |
| 0x006135f0 | `FUN_006135F0` | ✓ 存在 | 211 | `568bf18b4e4033c085c974113941047504390174088b0185` | (1) | 定義あり | FUN_006134c0(0x6134c0) | FUN_006135f0(0x6135f0) |
| 0x00613640 | `FUN_00613640` | ✓ 存在 | 3 | `8b494033c085c97421568b7424088bff8b510485d2750439` | (0) | 定義あり | FUN_006135f0(0x6135f0) | FUN_00613640(0x613640) |
| 0x00503d10 | `FUN_00503D10` | ✗ 不存在 | 0 | `518b4c24188b542414568b742414578b7c24248d44240850` | cc×2 | 欠落 | FUN_00503c60(0x503c60) | FUN_00504150(0x504150) |
| 0x005041d0 | `FUN_005041D0` | ✗ 不存在 | 0 | `518b4c24188b542414568b742414578b7c24248d44240850` | cc×8 | 欠落 | FUN_00504150(0x504150) | FUN_00504310(0x504310) |
| 0x005e1870 | `FUN_005E1870` | ✗ 不存在 | 0 | `8d4198c3cccccccccccccccccccccccc6aff6897259c0064` | cc×8 | 欠落 | FUN_005e1850(0x5e1850) | FUN_005e1880(0x5e1880) |

### 5.1 判定サマリ

- 定義あり (デコンパイルに存在): 2 件
- 不存在 + 前関数に吸収: 0 件
- 不存在 + 完全欠落: 4 件

**注意**: `FUN_006135f0` と `FUN_00613640` はデコンパイルに**存在**する（大文字/小文字の区別あり、Ghidra ラベルは小文字hex）。
背景の「存在しない」記述は 2件を除き正しい。

---

## 6. P4: 「前関数に吸収」vs「デコンパイル完全欠落」の区別

判定基準: gap VA 直前の連続 `0xCC` (int3) バイト数で判別。

- **吸収 (absorbed)**: CC前置 < 2 → gap VA が前関数のコード本体に連続。Ghidra が前関数の一部と誤認識。
- **完全欠落 (missing)**: CC前置 ≥ 2 → gap VA 直前に int3 パディング。独立関数として存在するが FUN ラベル未生成。

| 区分 | P1 | P2 impl | P2 call | 計 |
|------|----|---------|---------|----|
| 前関数に吸収 (absorbed) | 43 | 11 | 3 | 57 |
| 完全欠落 (missing) | 319 | 64 | 10 | 393 |
| **合計** | **362** | **75** | **13** | **450** |

### 6.1 P3実例の内訳

- 前関数に吸収: 0 件
- 完全欠落: 4 件
- 定義あり (存在): 2 件

---

## 7. 判定できなかった項目と理由

- P1/P2/P3 とも判定不能 (unknown) は 0 件。全ギャップVAでプロローグ読出とCC前置判定が完了。
- P2 call-list の一部アドレス (例: 0x981630, 0x984bcf) は .rdata/.data 範囲の可能性があり、
  .text 外のアドレスは FUN_* 定義対象外だがプロローグ読出は成功 (エビデンスhex添付済み)。
- `ref_only` の6件 (FUN_00815DB0 等) は本文中の参照だが関数定義なし。デコンパイル外のアドレス領域 (.bind 境界付近) の可能性。

---

## 8. 主要発見

1. **P1ギャップ362件中319件 (88%) が「完全欠落」**: オペコードテーブルの impl が独立関数として存在するが、Ghidra が FUN ラベルを生成していない。特にイベントハンドラ群 (OnActivate, OnAdd, OnEquip 等) は int3 パディングで明確に区切られているのに未ラベル化。
2. **43件が「前関数に吸収」**: CC前置なしで前関数のコードに連続。Ghidra が前関数の CFG に統合。
3. **P3実例5件中2件は実在**: FUN_006135f0 (GetFirst) と FUN_00613640 (Search) はデコンパイルに定義済み。残り3件 (0x5E61B0, 0x503D10, 0x5041D0) は不存在で確認。
4. **参照のみラベルは僅か6件**: デコンパイル内部の参照整合性は高い。ギャップは主に「外部データテーブル由来のアドレスがデコンパイルに未反映」の型。

---

*Report generated by v5_ghidra_gaps_analysis. All hex evidence from direct binary reads.*
