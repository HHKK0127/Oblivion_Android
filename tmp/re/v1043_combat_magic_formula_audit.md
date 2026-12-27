id: v1043
title: v1043 — #245 戦闘・魔法・アーマー・疲労の計算式突合（UESP 一次資料 × EXE 実装 × ESM 実値）
claim: UESP の式は EXE 実装と ESM 実値で一致する。武器ダメージは FUN_00547070 が fDamageWeaponMult / fDamageStrength{Base,Mult} / fDamageSkill{Base,Mult} / fDamageWeaponCondition{Base,Mult} の積（ESM 実値 0.5/0.75/0.5/0.2/1.5/0.5/0.5）で、Luck 補正 FUN_00547b90（0.4·Luck−20, clamp 0..100）と合わせ UESP の Modifiable Settings 式に一致。疲労倍率 FUN_00547f00 は ESM 実値 fFatigueBase=1.0 / fFatigueMult=0.5 で (x+1)/2（UESP 一致、EXE 既定 1.25 のままだと不一致）。防具は FUN_00547370 が fArmorRatingBase=0.35・fArmorRatingMax=1.0 から 0.35+0.0065·Skill を作り条件項 fArmorRatingCondition{Base,Mult}=0/1 を掛け、FUN_0060e580 が合計を fMaxArmorRating=85.0（ESM）で clamp、FUN_005FEBF0 が /100・fArmorRatingMax clamp 後 (1−factor) を乗算。最大マジカ FUN_005482b0 は attr+attr·fPCBaseMagickaMult（ESM=1.0→2×Int）、マジカ回復 FUN_00548d60 は (Willpower·0.02+0.75)·(MaxMagicka/100)。最大疲労 FUN_005479d0 は Strength+Endurance+Willpower+Agility の 4 属性和。移植の calculateDamage / calculateSpellDamage / 固定 100 上限 / NPC 10%/s 回復はこれらと乖離する。呪文作成コスト式は UESP 一次資料のみで EXE 未確認。
status: confirmed
kind: 確定
targets: 0x547070, 0x547b90, 0x547f00, 0x547f20, 0x547370, 0x60e580, 0x5febf0, 0x5e46c0, 0x5482b0, 0x548d60, 0x5479d0, 0x5226b3, 0x547260
evidence: 確定(命令), 確定(データ), 部分確定, 未確認
created: 2026-12-25
split: none

# v1043 — #245 戦闘・魔法・アーマー・疲労の計算式の突合

計測日: 2026-12-25。read-only 解析。`app/`・`rust/` 非編集（移植側は読取のみ）。
対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）。
使用資料:
- 一次資料: `~/research/oblivion-game-spec/sources/` の `uesp-complete-damage-formula.md`, `uesp-armor.md`, `uesp-magicka.md`, `uesp-fatigue.md`, `uesp-spell-making.md`
- GMST 実値: `tmp/re/v773_esm_gmst.md`（ESM 382 件）、`tmp/re/v787_gmst_mismatch.md`（ESM vs EXE 登録既定 226 件）、`tmp/re/v772_research_gmst.md`（抽出値）
- 逆アセンブラ: `docs/Oblivion_decompiled.c`、`objdump -d -M intel /mnt/d/re/Oblivion.exe`（作業用コピーは `/tmp/opencode/oblivion_dis.txt`、リポジトリ外）

## 1. 結論（式ごとの突合）

| 式 | 一次資料 | EXE 実装（根拠） | 移植の現状 | 判定 |
|---|---|---|---|---|
| 武器ダメージ | UESP Complete Damage Formula:128-146 | `FUN_00547070` の 6 積（§2.1） | `combat_manager.cpp:449-492` の加法式 | **不一致** |
| スキル Luck 補正 | 同:47 `Skill + 0.4*(Luck-50)` | `FUN_00547b90` = `skill + 0.4*luck -20` clamp 0..100（§2.1） | 未使用（`skillMultiplier = 1.0` 固定） | **不一致** |
| 疲労ダメージ倍率 | 同:27 / fatigue:65 `(x+1)/2` | `FUN_00547f00` = `fFatigueBase - (1-x)*fFatigueMult`。ESM 1.0/0.5 で `(x+1)/2`（§2.2） | `fatigue_system.h` は同構造（getLive）。ただし既定 1.25 のままなら値ずれ | **ESM 実値で一致**（既定値は注意） |
| 防具 1 点の実効値 | armor:59 `(0.35+0.0065*Skill)*ArmorHealth%` | `0x547370` が `fArmorRatingBase`(0.35) と `fArmorRatingMax`(1.0) を使い `0.35+(1.0-0.35)*D/100`、続けて `fArmorRatingConditionMult*X+fArmorRatingConditionBase` を乗算（§2.3） | 計算なし。`defender.armorRating` をそのまま合計値として使用 | **不一致** |
| 防具合計上限 85% | armor:57 | `FUN_0060e580` が `fMaxArmorRating`（ESM 85.0）で clamp（`0x60e765`、§2.3） | `fMaxArmorRating` を読まない。`armorFactor` は `fArmorRatingMax`(1.0) で 100% まで通る | **不一致** |
| 防具軽減の適用 | armor:57-73 | `FUN_005FEBF0`: `vtable+0x348`(AR)/100 → `fArmorRatingMax` clamp → `damage *= (1-factor)`（`0x5ff72a-0x5ff7b9`, §2.3） | 乗算位置は同じだが AR 供給と上限が上記の独自 | **部分一致（係数・供給が不一致）** |
| 魔法ダメージ | complete:116 は効果値×耐性。防具は武器向け（armor:63） | 効果適用 `FUN_005E46C0` に防具軽減乗算なし（§2.4）。ダメージは効果 magnitude 経由 | `spell_manager.cpp:398-421` が `base + Int*1.5 + Willpower*0.5 - armorRating*0.3`、下限 1.0 | **不一致（独自式）** |
| 最大マジカ | magicka:39 `Int + Int*fPCBaseMagickaMult` | `FUN_005482b0`: `attr + attr*fPCBaseMagickaMult`。ESM 1.0→`2×Int`、NPC は `fNPCBaseMagickaMult`=1.5→`2.5×Int`（§2.5） | `player.h:74` 固定 100、`player.cpp:205-206` 再代入のみ | **不一致** |
| マジカ回復 | magicka:43 | `FUN_00548d60` = `(attr*fMagickaReturnMult + fMagickaReturnBase) * (x/100)`。ESM 0.02/0.75（§2.5） | NPC `npc.cpp:250-255` が `maxMana*0.1*dt`。Player 側の回復経路なし | **不一致** |
| 最大疲労 | fatigue:41 `End+Str+Agi+Will` | `FUN_005479d0` = 引数 4 つの和。caller `0x5226b3-0x5226fd` が AV 2,3,5,0（Agility/Willpower/Endurance/Strength）を渡す（§2.6） | `player.h:75` 固定 100、`player.cpp:207`。属性から導出しない | **不一致** |
| 疲労回復 | fatigue:45（End係数 0 で 10/s） | `FUN_00547f20` = `x*fFatigueReturnMult+fFatigueReturnBase`（`0x547f20`）。ESM 0/10 | `fatigue_system.h` の `recoverPerSecond` が同一式 | **一致** |
| 呪文作成コスト | spell-making:80-90 `B×M×D×A`、対象 ×1.5、`1.4-0.012*Skill` | EXE 側の該当計算関数は本票で未特定 | 本票の対象コードに呪文作成式なし | **[未確認(EXE)]** |

## 2. EXE 側の根拠

### 2.1 武器ダメージ `FUN_00547070`（0x547070）

`docs/Oblivion_decompiled.c:243317-243339`:

```c
fVar5 = (float10)FUN_00547b90(param_1,param_2);                 // Luck 補正済み skill (0..100)
fVar1 = (float)param_5 * _DAT_00b36dd8;                         // weaponDamage * fDamageWeaponMult
fVar2 = _DAT_00b36df8 * param_6 + _DAT_00b36df0;               // * fDamageWeaponConditionMult + Base
fVar3 = _DAT_00b36de0 + _DAT_00b36de8 * (float)fVar5 * 0.01;   // fDamageSkillBase + fDamageSkillMult*skill/100
if (99 < param_3) param_5 = 100;
fVar4 = 0.01 * (float)param_5 * _DAT_00b36e08 + _DAT_00b36e00; // fDamageStrengthBase + fDamageStrengthMult*attr/100
if (param_8 == '\0') fVar5 = FUN_00547f00(param_4); else fVar5 = 1.0;
return fVar2 * fVar1 * fVar3 * fVar4 * fVar5 * param_7;
```

`FUN_00547b90`（`:243874-243887`, `0x547b90-0x547bf4`）:

```c
fVar1 = skill + luck * fActorLuckSkillMult(0.4) + iActorLuckSkillBase(-20);
clamp(fVar1, 0.0f, 100.0f);
```

式中の `_DAT_00b36dd8` 等は下表の GMST 実体アドレスで、ESM ロード後の実値は次表のとおり（v787/v772）。ESM 実値（v787:137-142）と UESP の既定値（uesp-complete-damage-formula.md:135-146）は一致する:

| GMST | アドレス | ESM 実値 | EXE 登録既定 | 出所 |
|---|---|---|---|---|
| `fDamageWeaponMult` | `0xB36DD8` | 0.5 | 1.0 | v787:137 |
| `fDamageSkillBase` | `0xB36DE0` | 0.2 | 0.2 | v787 不一致一覧に無し / v772:482 |
| `fDamageSkillMult` | `0xB36DE8` | 1.5 | 1.7999999523162842 | v787:138 |
| `fDamageWeaponConditionBase` | `0xB36DF0` | 0.5 | 0.0 | v787:139 |
| `fDamageWeaponConditionMult` | `0xB36DF8` | 0.5 | 1.0 | v787:140 |
| `fDamageStrengthBase` | `0xB36E00` | 0.75 | 0.5 | v787:141 |
| `fDamageStrengthMult` | `0xB36E08` | 0.5 | 1.0 | v787:142 |
| `fActorLuckSkillMult` | `0xB37390` | 0.4 | 0.4 | v772:343 / 不一致なし |
| `iActorLuckSkillBase` | `0xB37388` | -20 | -20 | v772:1227 / 不一致なし |

これに UESP:128 の Modifiable Settings 式を当てはめると EXE の積と同値: `Base * 0.5 * (0.75+0.5*Attr/100) * (0.2+1.5*Skill/100) * (0.5+0.5*Health/BaseHealth)`。`fDamageWeaponMult=0.5` と health 項 0.5 が相殺して UESP の `(Health/BaseHealth+1)/4` になる。`[確定(命令)][確定(データ)]`

### 2.2 疲労倍率 `FUN_00547f00`（0x547f00）

`docs/Oblivion_decompiled.c:244021-244029`:

```c
return fFatigueBase(0xB37530) - (1.0 - x) * fFatigueMult(0xB37538);
```

ESM 実値（v787:177 と v772:561）は `fFatigueBase=1.0`, `fFatigueMult=0.5`。よって `1.0 - (1-x)*0.5 = (x+1)/2` で、UESP fatigue:65 と一致。EXE 登録既定の `fFatigueBase=1.25` のままだと `1.25 - 0.5(1-x) = 0.75+0.5x` になり、UESP とずれる（既定と実値の差に注意）。`[確定(命令)][確定(データ)]`

`0x547f20`（fatigue regen）は `(float)x * fFatigueReturnMult + fFatigueReturnBase`（`:244033-244041`）。ESM 0.0/10.0 で 10/s（UESP fatigue:45 一致）。`[確定(命令)]`

### 2.3 防具

1. 1 点のスキル係数: `0x54738d` が `fArmorRatingMax`（0xB36EA0=1.0）、`0x547398` が `fArmorRatingBase`（0xB36E98=0.35）をロードし、`0x5473b3-0x5473bd` で `(100.0 で割った skill) × (max-base) + base` を計算する。`0.35 + (1.0-0.35)*skill/100 = 0.35 + 0.0065*skill`。UESP armor:59 と一致。`[確定(命令)]`
2. 条件項: `0x54746e-0x547486` が `fArmorRatingConditionMult`（0xB36EB0=1.0）× 引数 + `fArmorRatingConditionBase`（0xB36EA8=0.0）を掛ける。ESM 実値（v772:353-356）で係数 1/0。UESP の `ArmorHealth%` に一致する形。`[部分確定]`（引数が装備 health% であることは UESP 由来。EXE の引数供給元は未追跡）
3. 合計上限: `FUN_0060e580`（`:376303-376403`）は装備スロットを走査して `FUN_00488cb0` の合計を取り、`0x60e765` / `:376394-376398` で `fMaxArmorRating`（0xB37D20）と比較して clamp する。ESM 実値は 85.0（v787:209）、EXE 登録既定は 90.0。UESP armor:57 の「85% 上限」は ESM 実値と一致。`[確定(命令)][確定(データ)]`
4. 軽減への利用: `FUN_005FEBF0`（`:365712-365825`、`0x5ff712-0x5ff7b9`）は `vtable+0x348` の値を 100.0 で割り、`fArmorRatingMax`（0xB36EA0=1.0）で clamp し、`0x5ff7b5` で running damage に `(1 - factor)` を乗算する。`fMaxArmorRating` の 85 上限は前段で既にかかるため、通常は factor ≤ 0.85。`0x5ff79b` の `call 0x547260` は `fDamageToArmorPercentage`（ESM 9.0）を使う**防具耐久ダメージ側**で、軽減係数ではない。`[確定(命令)]`
5. 魔法には適用されない（§2.4）。

### 2.4 魔法効果適用 `FUN_005E46C0`（0x5e46c0）

`docs/Oblivion_decompiled.c:348906-349021`。効果値は `FUN_004849c0`（効果 magnitude 系 getter）から取得し、`FUN_00488aa0(... fVar1 - fVar2 ...)` でアクター値へ適用する。関数内に `FUN_00547260`/`0x5ff7b5` の防具係数乗算は無い。防具軽減は `FUN_005FEBF0` の物理経路に限定される。UESP armor:63「防具は武器ダメージから守るが魔法ダメージからは守らない」と整合。`[確定(命令)]`
UESP complete:116 の耐性式 `OriginalEffectMagnitude * (100 - MagicResistance + MagicWeakness) / 100` の EXE 側の完全一致は本票で追い切っていない（§4）。

### 2.5 最大マジカ・マジカ回復

- 最大マジカ `FUN_005482b0`（`0x5482b0-0x5482e8`）:
  `0x5482b0 cmp byte [esp+8],0; je 0x5482d2`。真なら `0x5482b7 fld [0xB37710]`（`fPCBaseMagickaMult`）、偽なら `0x5482d2 fld [0xB37718]`（`fNPCBaseMagickaMult`）。続けて `fild [esp+4]`（属性値）、`fmul mem`、`fiadd [esp+4]` → `attr + attr * mult`。ESM 実値: `fPCBaseMagickaMult=1.0`（v787:186）、`fNPCBaseMagickaMult=1.5`（v787:187）。よってプレイヤーは `Int + Int*1.0 = 2×Int`、NPC は `2.5×Int`。UESP magicka:39 と一致。`[確定(命令)][確定(データ)]`
- マジカ回復 `FUN_00548d60`（`:244807-244821`、`0x548d60-0x548d96`）:
  `if (param_2 > 0) return 0; else return (param_3/100.0) * ((float)param_1 * fMagickaReturnMult(0xB37F38) + fMagickaReturnBase(0xB37F30))`。ESM 実値 `fMagickaReturnMult=0.02`, `fMagickaReturnBase=0.75`（v772:824-825）。UESP magicka:43 と一致。`param_2` の意味（詠唱/スタン等の停止条件）は未確認。`[確定(命令)][確定(データ)]`

### 2.6 最大疲労 `FUN_005479D0`（0x5479d0）

`docs/Oblivion_decompiled.c:243765-243771`:

```c
int FUN_005479d0(int a, int b, int c, int d) { return b + a + c + d; }
```

caller は `0x5226b3-0x5226fd`: AV 2(Willpower), 3(Agility), 5(Endurance), 0(Strength) を読み、`FUN_005479d0(Strength, Endurance, Agility, Willpower)` を呼んで `FUN_004672b0` に保存する（`:216906-216911`）。UESP fatigue:41 の 4 属性和と一致。`[確定(命令)]`

> 注: 属性 AV インデックスは移植側 `npc.h:72-83` の定数と `npc.cpp:90-93` の属性名配列（0 Strength, 1 Intelligence, 2 Willpower, 3 Agility, 5 Endurance, 7 Luck）と一致する。引数順は Strength, Endurance, Agility, Willpower で、加算なので順序は結果に影響しない。

## 3. 移植側との乖離（現行コード、読取のみ）

### 3.1 武器ダメージ `combat_manager.cpp:449-492`

```cpp
float baseDamage = weapon.baseDamage > 0 ? weapon.baseDamage : attacker.weaponDamage;
float attributeBonus = weapon.isRanged
    ? attacker.getAttributeBonus("Agility") * 1.5f
    : attacker.getAttributeBonus("Strength") * 2.0f;
float skillMultiplier = 1.0f;
...
float totalDamage = (baseDamage + attributeBonus) * skillMultiplier * fatigueMultiplier;
totalDamage *= (1.0f - oblivion::combat::armorFactor(defender.armorRating));
if (totalDamage < 1.0f) totalDamage = 1.0f;
```

- `getAttributeBonus` は `(value - 50)/10`（`npc.cpp:74-80`）なので、属性項は加法的な `(Strength-50)/5` や `(Agility-50)/3.3` になる。EXE は `fDamageStrengthBase + 0.5*Attr/100` の掛ける因数。
- `skillMultiplier` は 1.0 固定で、EXE/UESP の `(fDamageSkillBase + 1.5*ModifiedSkill/100)` と Luck 補正が無い。
- 武器 condition（`fDamageWeaponConditionBase + Mult*Health/BaseHealth`）が無い。
- `fDamageWeaponMult`（0.5）が無い。
- 下限 1.0 は UESP/EXE に無い；EXE は積のまま（0 になり得る）で、HP 適用側の clamp は別。
- UESP の Hand-to-Hand 式 `Health_Damage = 1 + 10.5*(Strength/100)*(ModifiedSkill/100)`（complete:102）も同じ関数を通るため乖離する。
→ **移植の武器/近接/格闘ダメージは EXE と不一致**。既存 `combat_formulas.h` の armorFactor/blockAmount を呼ぶ位置はあっても、その手前の product が別式。

### 3.2 防具 `combat_formulas.h:140-146` / `combat_manager.cpp:479-484`

```cpp
inline float armorFactor(float armorRating) {
    const float factor = armorRating / 100.0f;
    if (factor < 0.0f) return 0.0f;
    const float maxRating = gmst::getLive("fArmorRatingMax"); // 1.0
    return (factor > maxRating) ? maxRating : factor;
}
```

- `fMaxArmorRating`（ESM 85.0）の上限が無い。`armorRating` が 100 以上なら factor=1.0 → 被ダメージ 0（EXE は最大 85% 軽減）。
- `armorRating` を作る経路がない: `CharacterStatus` の初期値は `armorRating(5.0f)`（`npc.cpp:24`）、`npcAttackPlayer` は `defender.armorRating = 0.0f` に固定（`combat_manager.cpp:887-889` のコメント付き）、`EquipmentEffectSystem::initialize` は renderer で未接続と明記されている。`0.35+0.0065*Skill`/health/合計 85 clamp は未実装。

### 3.3 魔法ダメージ・マジカ・疲労

- `spell_manager.cpp:398-421`: `baseDamage + caster.getAttributeBonus("Intelligence")*1.5 + getAttributeBonus("Willpower")*0.5 - defender.armorRating*0.3`、下限 1.0。EXE の `FUN_005E46C0` は効果値×耐性で、防具軽減も Int/Willpower ボーナスも無い。**完全に独自式**。
- 最大マジカ: `player.h:74` `BASE_MAX_MAGICKA=100.0f`。`player.cpp:205-206` の `applyRace` でも `maxMagicka=BASE_MAX_MAGICKA` にするだけで `Intelligence` から算出しない。EXE は `2×Int`（ESM fPCBaseMagickaMult=1.0）なので、Int が 50 でない種族や属性変更でずれる。
- マジカ回復: `npc.cpp:250-255` が `currentMana += maxMana * 0.1f * deltaTime`（毎秒最大の 10%）。EXE/UESP は `(Willpower*0.02+0.75)*(MaxMagicka/100)`。Player 側には回復更新が無い（`rg` で `player->magicka +=` は回復効果の直接加算のみ）。
- 最大疲労: `player.h:75` `BASE_MAX_STAMINA=100.0f`、`player.cpp:207`。EXE/UESP は 4 属性和（`0x5479d0`）。NPC は ESM の `npcData->stamina`/`creature->fatigue` をそのまま使う（`npc_manager.cpp:250,322`）ので NPC 側だけは記録値依存。
- 疲労回復・各種コスト: `fatigue_system.h` の `recoverPerSecond` と `0x547f20` は同式で一致。`attackCost` / `blockCost` / `castCost` は既存 RE §57.3 の式と一致する（本票では再計算せず、法の形のみ確認）。

### 3.4 `gmst_defaults.h` の既定値に関する注意

`game/gmst_defaults.h:46` 等は EXE 登録スタブの既定値（`fFatigueBase=1.25`, `fMaxArmorRating` 不在, `fPCBaseMagickaMult` 不在）を持つ。実ゲーム値は ESM が上書きする（例: `fFatigueBase=1.0`, `fMaxArmorRating=85.0`, `fPCBaseMagickaMult=1.0`）。移植の `getLive()` が ESM 読込後に実値を引けるかは本票では未検証なので、疲労カーブの実測比較は ESM ロード後の値で行う必要がある。`[未確認]`

## 4. 判定

| 条件 | 判定 | 根拠 |
|---|---|---|
| 1 武器ダメージ式が UESP と EXE で一致 | PASS | §2.1、ESM fDamage* 実値 + `FUN_00547070` |
| 2 疲労倍率式が UESP と EXE で一致（ESM 実値） | PASS | §2.2、`(x+1)/2` |
| 3 防具スキル係数・85% 上限が EXE で確認できる | PASS | §2.3、`0x54738d-0x5473bd` / `FUN_0060e580` |
| 4 最大マジカ・マジカ回復・最大疲労が EXE で確認できる | PASS | §2.5、§2.6 |
| 5 移植の独自式との差を特定 | PASS | §3（武器・防具・魔法・最大値・回復の乖離） |
| 6 呪文作成コスト・魔法耐性式の EXE 一致 | FAIL（未確認） | §4 未確認参照 |

## 5. 未確認

- 呪文作成コスト（UESP spell-making:80-90 の `B×M×D×A`、Targeted ×1.5、`1.4-0.012×Skill`）の EXE 計算関数は本票で特定していない。`spell_manager.cpp` は ESM の SPEL を読むだけで、呪文作成 UI/式を実装していない（本票の範囲では確認）。
- 魔法耐性/弱点の合成式（complete:116）の EXE 実装と、移植の耐性未実装との差は未突合。
- 防具 1 点の `FUN_00547370` の引数（ArmorHealth% の供給元）と、`FUN_00488cb0`/装備列挙から `vtable+0x348` に至る集計経路の全結線は未確認（`fMaxArmorRating` clamp と係数は確認済み）。
- `FUN_00548d60` の `param_2`（>0 で 0 を返す条件）の意味。
- `gmst::getLive()` が ESM 実値で全対象 GMST を上書きできるか（ロード後の実測）。
- 実機/エミュレータでの数値検証は未実施。本票は静的解析のみ。
