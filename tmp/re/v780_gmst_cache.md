id: v780
title: v780 — GMST グローバルキャッシュの全件対応表（global → editorID → 値）
claim: 関連裁定: tmp/re/v774_derived_recalc.md（0x41BAE0 系 GMST キャッシュと 0xB37670/78/80/90/98 の 5 スロット）、tmp/re/v769_name_unchanged.md（ctor 0x419A70）。
status: confirmed
kind: 確定
targets: 0x419A70, 0x41BAE0, 0x981fb4, 0xB37670, 0x9ebaa0, 0xa2f7ec, 0x10b, 0x400000, 0x401000, 0x401f00, 0x4055e0, 0x419AA3
evidence: 確定, 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**、ImageBase `0x400000`、PE 32-bit magic `0x10b`、7898624 B）。先頭で md5 再確認済み（下記 §検証）。"}
  - {target: 0x41BAE0, status: hypothesis, text: "- 関連裁定: `tmp/re/v774_derived_recalc.md`（`0x41BAE0` 系 GMST キャッシュと `0xB37670/78/80/90/98` の 5 スロット）、`tmp/re/v769_name_unchanged.md`（ctor `0x419A70`）。"}
  - {target: 0x419a70, status: hypothesis, text: "GMST はコード内で**グローバルスロットへキャッシュ**される。書き込みは**共有 ctor 2 本**を通す `[確定(0x419a70)][確定(0x41bae0)]`。"}
  - {target: 0x4, status: hypothesis, text: "| int / 文字列ポインタ用 ctor | `419a70` | `419aa0 mov [esi+0x4],eax`（=arg1）/ `419aa3 mov [esi],ecx`（=arg2） | `+0`=値, `+4`=editorID 文字列番地 |"}
  - {target: 0x4, status: hypothesis, text: "| float 用 ctor | `41bae0` | `41bb10 fstp DWORD PTR [esi]`（=arg2）/ `41bb12 mov [esi+0x4],eax`（=arg1） | `+0`=float 値, `+4`=editorID 文字列番地 |"}
  - {target: 0x9ebaa0, status: hypothesis, text: "**登録スタブ**（1 GMST = 1 スタブ）の形 `[確定(0x9ebaa0)][確定(0x9da160)][確定(0x9d9d60)]`:"}
  - {target: 0xa41328, status: hypothesis, text: "9ebaa0: fld  DWORD PTR ds:0xa41328   ; 既定 float 0.75"}
  - {target: 0xa5a3a0, status: hypothesis, text: "9ebaaa: push 0xa5a3a0                 ; 第1引数=editorID \"fSkillUseSpecMult\""}
  - {target: 0xb37670, status: hypothesis, text: "9ebaaf: mov  ecx,0xb37670             ; this = スロット global"}
  - {target: 0x41bae0, status: hypothesis, text: "9ebab4: call 0x41bae0                 ; ← float ctor（本ルーチンに集約）"}
  - {target: 0xa1f400, status: hypothesis, text: "9ebab9: push 0xa1f400                 ; selector thunk（後述）"}
  - {target: 0x981fb4, status: hypothesis, text: "9ebabe: call 0x981fb4                 ; thunk 登録ヘルパ"}
  - {target: 0xa, status: hypothesis, text: "9da160: push 0xa                        ; 第2引数=int 値 10"}
  - {target: 0xa34250, status: hypothesis, text: "9da162: push 0xa34250                   ; 第1引数=editorID"}
  - {target: 0xb33554, status: hypothesis, text: "9da167: mov  ecx,0xb33554"}
  - {target: 0x419a70, status: hypothesis, text: "9da16c: call 0x419a70                   ; ← int/文字列 ctor"}
  - {target: 0xa325e8, status: hypothesis, text: "9d9d60: push 0xa325e8                   ; 第2引数=値文字列 'for'"}
  - {target: 0xa325d4, status: hypothesis, text: "9d9d65: push 0xa325d4                   ; 第1引数=editorID 'sMagicEffectItemFor'"}
  - {target: 0xb33460, status: hypothesis, text: "9d9d6a: mov  ecx,0xb33460"}
  - {target: 0x419a70, status: hypothesis, text: "9d9d6f: call 0x419a70"}
  - {target: 0x419AA3, status: hypothesis, text: "- 起点（タスク指定）`0x419AA3` は int/文字列 ctor `0x419A70` の**値書込み命令そのもの**。同じ形の書込みは ctor 2 本に集約され、**呼出し総数 = 2304**（float `0x41BAE0` = 992 / int・文字列 `0x419A70` = 1312）`[確定]`。"}
  - {target: 0x981fb4, status: hypothesis, text: "- 各スタブは更に `call 0x981fb4` で**同スロットの getter thunk**（`mov ecx,<slot>; jmp 0x4055e0` 形）を登録する。`0x981FB4` 自体は GMST 専用ではなく他クラスにも使われる汎用ヘルパ（全 2944 呼出、うち 2304 が本 ctor 直後）。"}
  - {target: 0x401f00, status: hypothesis, text: "- **DYN(ヒープ) 形**（248 件）: `push 8; call 0x401f00`(=operator new) で 8 B を確保し、その `eax` を `ecx` にして ctor を呼び、直後に `mov ds:0x<b39xxx>,eax` で**ポインタ変数**へ格納する（例 `iHairColor15`→`b39430`, `fEnchantPettyLimit`→`b39534`）。固定スロット形（2056 件）は `mov ecx,0x<b33xxx>` の即値。`[確定(0x9f1c4d)]`"}
  - {target: 0x41bae0, status: hypothesis, text: "- 抽出器: `/tmp/opencode/re_canon/v780_extract.py`（objdump_text.txt を走査）。各 `call 0x41bae0|0x419a70` について、直前に遡って `mov ecx,<slot>` の即値と `push <imm>`（=editorID）を対で取得し、editorID 文字列は**サンプル `Oblivion.exe`（同一 md5）の `.rdata` から実読**。既定値は `fld [addr]`/`fld1`/`fldz` と値 push から取得。"}
  - {target: 0xa2f7ec, status: hypothesis, text: "b3351c sMagicCastOKText raw 0xa2f7ec"}
  - {target: 0xa2f7ec, status: hypothesis, text: "b34d94 sRestoreName raw 0xa2f7ec"}
  - {target: 0x41BAE0, status: hypothesis, text: "| 1. GMST 初期化ルーチン | **`0x41BAE0`（float）/ `0x419A70`（int・文字列）の 2 ctor に集約**。各 GMST は登録スタブが `mov ecx,<slot>; call ctor` で書く | §1 | `[確定(0x41bae0)][確定(0x419a70)]` |"}
  - {target: 0x9ebaa0, status: hypothesis, text: "| 5. v774 の 5 件 | 同一スロットへ着地（`b37670/78/80/90/98`）。再走せず引用 | §2 | `[確定(0x9ebaa0)]` |"}
  - {target: 0x41bae0, status: hypothesis, text: "- **NC-1（検出器が過剰検出しないこと／直接 store 形の不在）**: 正例 — ctor 即値 grep `call 0x41bae0` = 992、`call 0x419a70` = 1312（計 2304 = s50 行数と一致）。負例 — 存在しない ctor `call 0x41bae1` = **0 件**、`call 0x419a71` = **0 件**。さらに代表スロット `b37670` への直接 store 形 `mov DWORD PTR ds:0xb37670,…` = **0 件**（v774 §1 の「直接 store 無し」と独立に整合）。→ 検出器は実在の登録を拾い、架空のアドレス・直接 store は拾わない。"}
  - {target: 0x981FB4, status: hypothesis, text: "- `0x981FB4` を呼ぶ全 2944 サイトのうち ctor 直後でない 888 件（`call 0x401000`/`call 0x44d720` 等の別 ctor 直後、および global 直接初期化 `mov ds:0xb33a24,…` 近傍）の素性は本タスク範囲外。GMST 以外の登録クラスが混在する。"}
値表: claims.tsv#43044-43073, targets.tsv, gmst_names.tsv

# v780 — GMST グローバルキャッシュの全件対応表（global → editorID → 値）

- 対象: `/mnt/d/re/Oblivion.exe`（md5 **`cdd2f0c5eff198d4f26b7b5b54ce4930`**、ImageBase `0x400000`、PE 32-bit magic `0x10b`、7898624 B）。先頭で md5 再確認済み（下記 §検証）。
- 正典: `/mnt/d/re/objdump_text.txt` ＋ `/mnt/d/re/addr_index.tsv`。caller/関数境界は objdump 正。
- ESM 正典: `tmp/re/v773_esm_gmst.md`（ESM GMST 382 件、実ゲーム値）。抽出は v773 の経路を再利用、原本 ESM は read-only（上書きなし）。
- 関連裁定: `tmp/re/v774_derived_recalc.md`（`0x41BAE0` 系 GMST キャッシュと `0xB37670/78/80/90/98` の 5 スロット）、`tmp/re/v769_name_unchanged.md`（ctor `0x419A70`）。
- 判定語: `[確定(0x…)]` / `[確定(0x…)(negative)]` / `[部分確定]` / `[推測]` / `[未確定]`。アドレスは 6 桁小文字。`app/` は読むだけ（編集なし）。

---

## 事実

### 1. GMST 初期化ルーチンの特定

GMST はコード内で**グローバルスロットへキャッシュ**される。書き込みは**共有 ctor 2 本**を通す `[確定(0x419a70)][確定(0x41bae0)]`。

| 役割 | アドレス | 構造体書込み命令 | 格納 |
|---|---|---|---|
| int / 文字列ポインタ用 ctor | `419a70` | `419aa0 mov [esi+0x4],eax`（=arg1）/ `419aa3 mov [esi],ecx`（=arg2） | `+0`=値, `+4`=editorID 文字列番地 |
| float 用 ctor | `41bae0` | `41bb10 fstp DWORD PTR [esi]`（=arg2）/ `41bb12 mov [esi+0x4],eax`（=arg1） | `+0`=float 値, `+4`=editorID 文字列番地 |

スロットは 8 B 構造 `{ 値(4B); editorID 文字列番地(4B) }`（v774 §1 と一致）。ctor は標準 thiscall（`ecx`=スロット番地）＋ 2 引数（スタック）、`ret 8`。

**登録スタブ**（1 GMST = 1 スタブ）の形 `[確定(0x9ebaa0)][確定(0x9da160)][確定(0x9d9d60)]`:

```asm
; float 型スタブ（例 fSkillUseSpecMult @9ebaa0）
 9ebaa0: fld  DWORD PTR ds:0xa41328   ; 既定 float 0.75
 9ebaa6: push ecx
 9ebaa7: fstp DWORD PTR [esp]         ; 第2引数=float 値
 9ebaaa: push 0xa5a3a0                 ; 第1引数=editorID "fSkillUseSpecMult"
 9ebaaf: mov  ecx,0xb37670             ; this = スロット global
 9ebab4: call 0x41bae0                 ; ← float ctor（本ルーチンに集約）
 9ebab9: push 0xa1f400                 ; selector thunk（後述）
 9ebabe: call 0x981fb4                 ; thunk 登録ヘルパ
 9ebac3: pop  ecx
 9ebac4: ret

; int 型スタブ（例 iMagicMaxSummonedCreatureTypes @9da160）
 9da160: push 0xa                        ; 第2引数=int 値 10
 9da162: push 0xa34250                   ; 第1引数=editorID
 9da167: mov  ecx,0xb33554
 9da16c: call 0x419a70                   ; ← int/文字列 ctor

; 文字列型スタブ（例 sMagicEffectItemFor @9d9d60）
 9d9d60: push 0xa325e8                   ; 第2引数=値文字列 'for'
 9d9d65: push 0xa325d4                   ; 第1引数=editorID 'sMagicEffectItemFor'
 9d9d6a: mov  ecx,0xb33460
 9d9d6f: call 0x419a70
```

- 起点（タスク指定）`0x419AA3` は int/文字列 ctor `0x419A70` の**値書込み命令そのもの**。同じ形の書込みは ctor 2 本に集約され、**呼出し総数 = 2304**（float `0x41BAE0` = 992 / int・文字列 `0x419A70` = 1312）`[確定]`。
- 各スタブは更に `call 0x981fb4` で**同スロットの getter thunk**（`mov ecx,<slot>; jmp 0x4055e0` 形）を登録する。`0x981FB4` 自体は GMST 専用ではなく他クラスにも使われる汎用ヘルパ（全 2944 呼出、うち 2304 が本 ctor 直後）。
- **DYN(ヒープ) 形**（248 件）: `push 8; call 0x401f00`(=operator new) で 8 B を確保し、その `eax` を `ecx` にして ctor を呼び、直後に `mov ds:0x<b39xxx>,eax` で**ポインタ変数**へ格納する（例 `iHairColor15`→`b39430`, `fEnchantPettyLimit`→`b39534`）。固定スロット形（2056 件）は `mov ecx,0x<b33xxx>` の即値。`[確定(0x9f1c4d)]`

### 2. 抽出方法と検算

- 抽出器: `/tmp/opencode/re_canon/v780_extract.py`（objdump_text.txt を走査）。各 `call 0x41bae0|0x419a70` について、直前に遡って `mov ecx,<slot>` の即値と `push <imm>`（=editorID）を対で取得し、editorID 文字列は**サンプル `Oblivion.exe`（同一 md5）の `.rdata` から実読**。既定値は `fld [addr]`/`fld1`/`fldz` と値 push から取得。
- editorID 読取: 2304 件すべてが識別子形（`^[fis][A-Za-z0-9_]+$`）、欠落 0 件、非識別子 0 件。
- **独立再抽出と既存 `tmp/re/s50_gmst_full.txt` の突合**: 2304 件すべて editorID が一致、**global アドレスの不一致 0 件**、重複 0 件 `[確定]`。
- v774 で同定済みの 5 件は本表でも同一スロットに着地（再走せず引用）: `fSkillUseSpecMult`=`b37670` / `fSkillUseMajorMult`=`b37678` / `fSkillUseMinorMult`=`b37680` / `fSkillUseExp`=`b37d90` / `fSkillUseFactor`=`b37d98`。

### 3. ESM 突合（主表）/ 分離（別表）

- ESM（v773）GMST 総数 = **382**。うち EXE static init が登録するもの = **378**（主表）。ESM にあって EXE 未登録 = **4**（`fRegionGenTexGenMatch` / `fRegionGenTexGenNotMatch` / `fRegionGenTexPlacedMatch` / `fRegionGenTexPlacedNotMatch`）。
- EXE static init が焼くが **ESM に無い** キャッシュ = **1926**（別表）。
- 値の一致/不一致（主表の f/i、ESM 実値 ⟷ EXE 登録既定）: 一致 = **44** 件 / 不一致 = **226** 件。
- EXE 登録既定の内訳（主表）: f32=167, fld1=27, fldz=45, int=31, str=108。
- EXE 登録既定の内訳（別表）: f32=563, fld1=86, fldz=104, int=196, raw=2, str=975。
- **実測値の出所**: スロット global は全て `.data` の初期化領域外（VA ≥ `b33460`、`.data` raw 終端 VA `b32c00`）にあり、ファイル上は 0。実行時に登録スタブが書くため、**実測値 = スタブが焼く登録既定値**（`fld [addr]` / `fld1` / `fldz` / 即値 push / 値文字列）とする。`[確定]`
- 主表（ESM 在＝値は ESM を正とする）: **378 件**。下記は `global<TAB>editorID<TAB>ESM値<TAB>実測値(EXE登録既定)`。

```tsv
global	editorID	ESM値	実測値
b336bc	fMagicFogOptimalDistance	1000.0	300.0
b336c4	fMagicFogMaximumDistance	2000.0	500.0
b338b0	sLockLevelNameImpossible	'Needs a key'	Impossible
b34dd4	sContinueText	'Continue Playing?'	Continue Running Executable?
b35104	sMonthRainsHand	"Rain's Hand"	Rains Hand
b35114	sMonthMidYear	'Mid-Year'	Mid Year
b3512c	sMonthHeartFire	'Heartfire'	Heart Fire
b355e8	iAIDefaultBlockChance	30	30
b355f0	iAIDefaultAttackChance	40	40
b355f8	fAIDefaultAttackDuringRecoilStaggerBonus	30.0	5.0
b356f0	fAIDefaultBlockSkillMult	20.0	20.0
b356f8	fAIDefaultBlockDuringAttackMult	2.0	2.0
b35700	fAIDefaultBlockNoAttackMult	1.0	1.0
b35710	fAIDefaultAttackSkillMult	20.0	20.0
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
b35a28	fFurnitureMarker04HeadingDelta	-0.0	0.0
b35a60	fFurnitureMarker11HeadingDelta	-1.5707999467849731	0.0
b35a68	fFurnitureMarker12HeadingDelta	1.5707999467849731	0.0
b35a70	fFurnitureMarker13HeadingDelta	-0.0	0.0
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
b36284	fCombatSoundArmorPct	0.8999999761581421	0.8999999761581421
b3628c	fCombatSoundFleshPct	0.8999999761581421	0.800000011920929
b362d4	fNPCGeneticVariation	0.5	0.5
b365c8	fMasserAngleFadeStart	60.0	55.0
b365d0	fMasserAngleFadeEnd	75.0	45.0
b365d8	fMasserAngleShadowEarlyFade	4.0	0.5
b365f0	iMasserSize	100	94
b365f8	fSecundaAngleFadeStart	80.0	55.0
b36600	fSecundaAngleFadeEnd	65.0	40.0
b36608	fSecundaAngleShadowEarlyFade	4.0	0.5
b36610	fSecundaSpeed	0.30000001192092896	0.30000001192092896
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
b366e0	fSneakTargetAttackBonus	100.0	100.0
b366e8	fSneakTargetInCombatBonus	25.0	25.0
b366f0	fSneakBootWeightBase	14.0	7.0
b366f8	fSneakBootWeightMult	1.0	1.0
b36700	fSneakBaseValue	-25.0	-25.0
b36708	fSneakMaxDistance	1500.0	1500.0
b36710	fSneakSkillMult	0.5	0.75
b36718	fSneakSoundLosMult	1.0	0.5
b36720	fSneakRunningMult	1.2999999523162842	1.5
b36728	fSneakSleepBonus	-10.0	-25.0
b36738	fSneakLightMult	1.399999976158142	1.2000000476837158
b36768	iCrimeGoldJailBreak	50	100
b367a8	fActorTeleportFadeSeconds	1.0	0.5
b367c0	fDispActorPerMult	1.5	1.0
b367d0	fDispTargetPerMult	0.5	1.0
b36820	fDispTargetFactionRankBase	1.0	1.0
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
b36b00	fDialogSpeachDelay	0.15000000596046448	0.15000000596046448
b36b30	fAITrespassWarningTimer	30.0	10.0
b36b98	fVanityModeAutoDelay	120.0	30.0
b36bd0	fFirstPersonCameraMult	0.5	1.0
b36be0	fChase3rdPersonXYMult	4.0	4.0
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
b36f58	fCombatSpeakHitThreshold	0.10000000149011612	0.10000000149011612
b36f98	fKnockdownDamageMult	0.30000001192092896	-3.0
b36fa0	fKnockdownChance	0.30000001192092896	0.25
b36fd8	fFatigueAttackWeaponBase	7.0	8.0
b36fe0	fFatigueAttackWeaponMult	0.10000000149011612	0.10000000149011612
b36fe8	fPowerAttackFatiguePenalty	5.0	5.0
b37000	fFatigueBlockSkillBase	20.0	5.0
b37008	fFatigueBlockSkillMult	0.0	-0.03999999910593033
b37150	sHitParticleStone	'Effects\\stoneDustCloud.NIF'	Effects\DustCloud.NIF
b37178	sHitParticleMetal	'Effects\\metalSparks.NIF'	Effects\DustCloud.NIF
b37198	sHitParticleWood	'Effects\\woodDustCloud.NIF'	Effects\DustCloud.NIF
b37238	iPerkBlockStaggerChance	25	5
b37268	fCombatGiantCreatureReachMult	2.200000047683716	2.0
b37340	fPerkSneakAttackMarksmanNoviceMult	2.0	6.0
b37350	fPerkSneakAttackMarksmanApprenticeMult	3.0	8.0
b37360	fPerkSneakAttackMarksmanJourneymanMult	3.0	8.0
b37370	fPerkSneakAttackMarksmanExpertMult	3.0	8.0
b37380	fPerkSneakAttackMarksmanMasterMult	3.0	8.0
b373b8	fActorArmorDesirabilityDamageMult	0.0	0.5
b373d0	fMoveEncumEffect	0.4000000059604645	0.4000000059604645
b373e8	fMoveRunMult	3.0	3.0
b373f0	fMoveCharWalkMin	90.0	90.0
b373f8	fMoveCharWalkMax	130.0	130.0
b37400	fMoveCreatureWalkMin	5.0	5.0
b37408	fMoveCreatureWalkMax	300.0	300.0
b37418	fMoveWeightMax	150.0	100.0
b37420	fMoveNoWeaponMult	1.100000023841858	1.2000000476837158
b37428	fMoveSneakMult	0.6000000238418579	0.75
b37468	fJumpFallTimeMult	80.0	20.0
b374a0	fJumpHeightMax	164.0	600.0
b374a8	fJumpDoubleMult	0.0	0.5
b37530	fFatigueBase	1.0	1.25
b37538	fFatigueMult	0.5	0.5
b37540	fFatigueReturnBase	10.0	10.0
b37548	fFatigueReturnMult	0.0	0.0
b37550	fFatigueRunBase	8.0	8.0
b37558	fFatigueRunMult	0.0	0.0
b37560	fFatigueJumpBase	30.0	4.0
b37568	fFatigueJumpMult	0.0	4.0
b37570	fActorStrengthEncumbranceMult	5.0	5.0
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
b37a28	fPotionT2AleDurMult	-0.019999999552965164	-0.019999999552965164
b37a40	fPotionT3AleMagMult	-0.019999999552965164	-0.009999999776482582
b37a48	fPotionGoldValueMult	0.44999998807907104	1.0
b37a70	iPCStartSpellSkillLevel	25	30
b37b88	fDifficultyDamageMultiplier	5.0	10.0
b37b90	fClothingJewelryBase	5.0	5.0
b37b98	fClothingJewelryScale	0.10000000149011612	0.05000000074505806
b37ba8	fClothingClassScale	3.0	2.0
b37bc0	iMapMarkerRevealDistance	1800	1000
b37bc8	iMapMarkerVisibleDistance	12000	20000
b37bd0	fLowLevelNPCBaseHealthMult	0.4000000059604645	0.25
b37bd8	iLowLevelNPCMaxLevel	4	3
b37be0	iNPCBasePerLevelHealthMult	4	4
b37be8	fNPCAttributeHealthMult	0.5	0.5
b37d20	fMaxArmorRating	85.0	90.0
b37d90	fSkillUseExp	1.5	1.0
b37d98	fSkillUseFactor	0.3499999940395355	1.0
b37db0	fImpactShaderMaxMagnitude	2.0	5.0
b37dc0	fMagicFatigueDrainBase	1.0	0.0
b37dc8	fMagicFatigueDrainMult	0.0	0.25
b37de8	fMagicCasterSkillCostBase	0.20000000298023224	0.10000000149011612
b37df0	fMagicCasterSkillCostMult	1.2000000476837158	1.2000000476837158
b37e08	fMagicSpellLevelApprenticeMin	25.5	25.0
b37e10	fMagicSpellLevelJourneymanMin	62.5	50.0
b37e18	fMagicSpellLevelExpertMin	149.5	75.0
b37e20	fMagicSpellLevelMasterMin	399.5	100.0
b37eb0	fMagicExplosionAgilityMult	0.5	0.0
b37f30	fMagickaReturnBase	0.75	0.75
b37f38	fMagickaReturnMult	0.019999999552965164	0.019999999552965164
b37f40	fFatigueCastBase	1.0	15.0
b37f60	fWortcraftChanceIntDenom	0.0	5.0
b37f68	fWortcraftChanceLuckDenom	0.0	10.0
b37fe0	fSpellmakingGoldMult	3.0	1.0
b37fe8	fEnchantmentGoldMult	10.0	1.0
b38018	fMagicLightHeightOffset	-96.0	10.0
b38020	fMagicLightRadiusBase	0.0	0.0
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
b382a0	sAddItemtoInventory	'added.'	added to the player's inventory
b382a8	sAddItemtoSpellList	'added.'	added to the player's spell list
b382b0	sAddItemtoInventoryText	'removed.'	removed from the player's inventory
b382c0	sUnequipItemOnPlayer	'was unequipped on you'	was unequipped on the player
b38310	sLevelUp4	"You've done things the hard way. But without taking risks, taking responsibility for failure... how could you have understood?"	It's all suddenly obvious to you. You just have to concentrate. All the energy and time you've wasted -- it's a sin. But without the experience you've gained, taking risks, taking responsibility for failure, how could you have understood?
b38320	sLevelUp6	"You've learned a lot about Cyrodiil... and about yourself. It's hard to believe how ignorant you were, but now you have so much more to learn."	You sense yourself more aware, more open to new ideas. You've learned a lot about Cyrodiil. It's hard to believe how ignorant you were -- but now you have so much more to learn.
b38348	sLevelUp11	"Being smart doesn't hurt. And a little luck now and then is nice. But the key is patience and hard work."	Being smart doesn't hurt. And a little luck now and then is nice. But the key is patience and hard work. And when it pays off, it's SWEET!
b38350	sLevelUp12	"You can't believe how easy it is. You just have to go... a little crazy. And then, suddenly, it all makes sense, and everything you do turns to gold."	You can't believe how easy it is. You just have to go -- a little crazy. And then, suddenly, it all makes sense, and everything you do turns to gold.
b38368	sLevelUp15	"Now you just stay at your peak as long as you can. There's no one stronger in Tamriel, but there's always someone younger... a new challenger."	Today you suddenly realized the life you've been living, the punishment your body has taken -- there are limits to what the body can do, and perhaps you have reached them. You've wondered what it is like to grow old. Well, now you know.
b38378	sLevelUp17	"Life isn't over. You can still get smarter, or cleverer, or more experienced, or meaner... but your body and soul just aren't going to get any younger."	Life isn't over. You can still get smarter, or cleverer, or more experienced, or meaner -- but your body and soul just aren't going to get any younger.
b38380	sLevelUp18	"With the life you've been living, the punishment your body has taken... there are limits, and maybe you've reached them. Is this what it's like to grow old?"	Today you suddenly realized the life you've been living, the punishment your body has taken -- there are limits to what the body can do, and perhaps you have reached them. You've wondered what it is like to grow old. Well, now you know.
b38388	sLevelUp19	"You're really good. Maybe the best. And that's why it's so hard to get better. But you just keep trying, because that's the way you are."	You've been trying too hard, thinking too much. Relax. Trust your instincts. Just be yourself. Do the little things, and the big things take care of themselves.
b38390	sLevelUp20	"By superhuman effort, you can avoid slipping backwards for a while. But one day, you'll lose a step, or drop a beat, or miss a detail... and you'll be gone forever."	Life isn't over. You can still get smarter, or cleverer, or more experienced, or meaner -- but your body and soul just aren't going to get any younger.
b38398	sLevelDefault	"The results of hard work and dedication always look like luck. But you know you've earned every ounce of your success."	The results of hard work and dedication always look like luck to saps. But you know you've earned every ounce of your success.
b383a0	sLevelDoneWarning	'You need to finish distributing attribute points before leaving.'	You need to finish distributing attribute points before leaving the menu.
b38408	sMiscSEBounty	'Shivering Isles Bounty:'	Shivering Isles Bounty
b38478	sMiscNumPlacesDiscovered	'Places Found: '	Places Discovered: 
b38570	sCanNotEquipQuestArrows	'You can not fire this quest arrow.'	You can not fire this quest arrows.
b38578	sCanNotTrainAnymore	'You have reached your training limit for your current level.'	You have reached your training limit for you current level.
b38580	sCanNotTrainHigher	'This character cannot help you train any higher.'	This NPC cannot help you train any higher.
b38590	sStrengthDescription	'YOU ARE USING WRONG GAMESETTING'	Need a gamesetting description.
b38598	sIntellegenceDescription	'YOU ARE USING WRONG GAMESETTING'	Need a gamesetting description.
b385a0	sWillPowerDescription	'YOU ARE USING WRONG GAMESETTING'	Need a gamesetting description.
b385a8	sAgilityDescription	'YOU ARE USING WRONG GAMESETTING'	Need a gamesetting description.
b385b8	sEnduranceDescription	'MESSAGE'	Need a gamesetting description.
b385c0	sPersonalityDescription	'YOU ARE USING WRONG GAMESETTING'	Need a gamesetting description.
b385c8	sLuckDescription	'YOU ARE USING WRONG GAMESETTING'	Need a gamesetting description.
b385f0	sCombatDescription	'Allows you to progress more quickly in these skills as you use them: Armorer, Athletics, Blade, Block, Blunt, Hand to Hand, Heavy Armor.'	Need a gamesetting description.
b385f8	sMagicDescription	'Allows you to progress more quickly in these skills as you use them: Alchemy, Alteration, Conjuration, Destruction, Illusion, Mysticism, Restoration.'	Need a gamesetting description.
b38600	sStealthDescription	'Allows you to progress more quickly in these skills as you use them: Acrobatics, Light Armor, Marksman, Mercantile, Security, Sneak, Speechcraft.'	Need a gamesetting description.
b38630	sMajorSkills	'Choose your 7 major skills. You will start at 25 (Apprentice Level) in each one.'	You will start at 25 (Apprentice Level) in each of your major skills.
b38638	sFavoredAttributes	'Choose your 2 favored attributes. You will gain +5 to each one.'	You will gain +10 to each of your favored attributes.
b38640	sSpecialization	'Choose your Specialization. Specialized skills get +10 and increase faster.'	You will gain +10 in all specialization skills. Those skills will also increase faster.
b38690	sImpossibleLock	'This lock cannot be picked. You need a key.'	This lock cannot be picked. It requires a key to open.
b38698	sNoLockPickKey	'You need a lockpick or the key.'	Door is locked you don't have the key or a lockpick.
b386a0	sOpenWithKey	'Door opened with '	You opened the door with 
b386a8	sNoLockPick	'You have no lockpicks.'	Door is locked and you don't have a lockpick
b38780	sLoadWhilePlaying	'Are you sure you want to load this game? All unsaved progress will be lost.'	Are you sure you want to load this game?  All unsaved progress will be lost.
b38860	sNoHammer	'You need more hammers.'	You have run out of hammers.
b38868	sNoSoulGem	'You need a Soul Gem.'	You need a soul gem to recharge.
b38870	sNoSoulInGem	'This Soul Gem is empty. You can only equip a Soul Gem that has a soul in it.'	This soul gem is empty. You can only equip a soul gem that has a soul in it.
b38890	sVarlaStoneMessage	"You have used a Varla Stone's power to restore your enchanted items' charge, and now it is gone."	You have used a Varla Stone's power to restore your enchanted items charge, and now it is gone.
b388d8	sNoMortor	'You need a Mortar and Pestle to make potions.'	You need a mortor and pestal to make potions.
b38908	sEssentialCharacterDown	'is unconscious.'	is unconscious.
b389b8	sNoSoul	'You need to select a Soul Gem filled with a soul to enchant an object.'	You need to select a Soul Gem filled with a soul in order to enchant an object.
b389c8	sLowSoul	'Enchantment is too strong for this soul gem.'	You have exceeded the maximum enchantment level for this soul gem.
b38a08	sDropEquippedItemWarning	'You cannot drop an equiped item until you complete your current action.'	You cannot drop an equiped item until you complete your current action.
b38a20	sAnimationCanNotEquipWeapon	'You cannot change weapons while attacking.'	You cannot change weapons while attacking.
b38a38	sAnimationCanNotUnequip	'You cannot change weapons while attacking.'	You cannot change weapons while attacking.
b38a48	sOverEncumbered	'You are over-encumbered.'	You are over-encumbered.
b38a60	sCanNotEquipAlchemy	'You cannot create potions when enemies are nearby.'	You cannot create potions during combat!
b38a68	sCanNotReadBood	'You cannot read when enemies are nearby.'	You cannot read a book/scroll during combat!
b38a70	sCanNotEquipSoulGem	'You cannot recharge enchanted items during combat.'	You cannot recharge enchanted items during combat!
b38a78	sCanNotEquipRepairHammer	'You cannot repair items when enemies are nearby.'	You cannot repair items during combat!
b38aa8	sNoSleepInOwnedBed	'You cannot sleep in an owned bed.'	You cannot interact with owned furniture.
b38ab8	sNoSleepCombat	'You cannot sleep with enemies nearby.'	You cannot sleep while in combat.
b38ac0	sNoSleepHostilActorsNear	'You cannot sleep with enemies nearby.'	You cannot sleep when enemies are near by.
b38ad8	sNoWaitWhileAlarmSounding	'You cannot wait while guards are coming.'	You are unable to wait here. An alarm is sounding with your name one it.
b38ae0	sNoWaitInCombat	'You cannot wait when enemies are nearby.'	You cannot wait while in combat.
b38af0	sNoWaitUnderWater	'You cannot wait while underwater.'	You cannot wait while under water.
b38af8	sNoWaitHostilActorsNear	'You cannot wait when enemies are nearby.'	You cannot wait when enemies are near by.
b38b20	sNoTalkFleeing	'is fleeing.'	 is fleeing for their life.
b38b38	sNoFastTravelCombat	'You cannot fast travel with enemies nearby.'	You cannot fast travel during combat!
b38b48	sNoFastTravelScriptBlock	'Fast travel is currently unavailable from this location.'	Fast travel is currently unavaliable from this location.
b38bf0	sPlayerLeavingBorderRegion	'You cannot go that way. Turn back.'	You cannot go that way.
b38c20	sDiscoveredText	'You found'	You have discovered
b38c28	sSoulGemTooSmall	'There is no Soul Gem in your inventory large enough to capture the soul.'	There is no Soul Gem large enough to capture the soul.
b38c60	sTravelQuestion	'Travel to'	Do you want to travel to
b38c98	sReturnToMainMenu	'Return to the main menu?  Unsaved data will be lost.'	Return to the main menu?
b38e18	fPersuasionMod	0.30000001192092896	0.10000000149011612
b38e20	fPersuasionCurve	1.2999999523162842	1.0
b38e30	fBribeCurve	0.75	0.699999988079071
b38e38	fBribeScale	1.0	2.0
b38e68	fPersuasionReactionDislike	-50.0	-50.0
b38e70	fPersuasionReactionHate	-150.0	-100.0
b38ed0	sKeyLocked	'That key cannot be remapped.'	That key cannot be remapped
b38f10	sSuccessfulSneakAttackEnd	'x damage!'	X damage!
b39338	sHairColor0	'Bright Grey'	sHairColor0
b39340	sHairColor1	'Charcoal'	sHairColor1
b39348	sHairColor2	'Black'	sHairColor2
b39350	sHairColor3	'Bright Blonde'	sHairColor3
b39358	sHairColor4	'Rose Blonde'	sHairColor4
b39360	sHairColor5	'Light Brown'	sHairColor5
b39368	sHairColor6	'Cool Brown'	sHairColor6
b39370	sHairColor7	'Auburn'	sHairColor7
b39378	sHairColor8	'Copper'	sHairColor8
b39380	sHairColor9	'Golden Blonde'	sHairColor9
b39388	sHairColor10	'Bright Copper'	sHairColor10
b39390	sHairColor11	'Mahogany'	sHairColor11
b39398	sHairColor12	'Blue Black'	sHairColor12
b393a0	sHairColor13	'Dark Brown'	sHairColor13
b393a8	sHairColor14	'Grey'	sHairColor14
b393b0	sHairColor15	'Satin Blonde'	sHairColor15
b39490	fLockPickAutoDifficulty	0.30000001192092896	0.44999998807907104
b39498	fLockPickAutoBase	45.0	50.70000076293945
b394a8	sVampireFeedQuestion	'What would you like to do with this person?'	What would you like to do with this innocent townsperson?
b39ac8	fSpeechDelay	0.10999999940395355	0.008299999870359898
b39e08	fTreeNearDistanceBase	512.0	2048.0
b39e10	fTreeFarDistanceBase	8192.0	16384.0
b39e20	fTreeWindVariance	0.05000000074505806	0.05000000074505806
b39e28	fLeafRockTimeScale	1.0	2.0
b39e30	fLeafRustleTimeScale	0.75	0.5
b39e38	fLeafRockSpeedSwayInfluence	0.8500000238418579	1.0
b39e40	fLeafRustleSpeedSwayInfluence	1.5	1.0
b39e48	fLeafRockAmountSwayInfluence	0.009999999776482582	1.0
b39e50	fLeafRustleAmountSwayInfluence	0.009999999776482582	1.0
b3a174	sAttributeDescStrength	'Affects how much you can carry, how much Fatigue you have, and how much damage you can do with melee weapons such as swords and axes. Governs the skills of Blunt, Blade, and Hand to Hand.'	Strength Description
b3a17c	sAttributeDescIntelligence	'Affects your total Magicka and magic use. Governs the skills of Alchemy, Conjuration, and Mysticism.'	Intelligence Description
b3a184	sAttributeDescWillpower	'Affects how quickly you regenerate Magicka, and how much Fatigue you have. Governs the skills of Destruction, Alteration, and Restoration.'	Willpower Description
b3a18c	sAttributeDescAgility	'Affects your ability to maneuver and balance, your total Fatigue, and damage done by bows. Governs the skills of Security, Sneak, and Marksman.'	Agility Description
b3a194	sAttributeDescSpeed	'Determines how fast you move. Governs the skills of Athletics, Light Armor, and Acrobatics.'	Speed Description
b3a19c	sAttributeDescEndurance	'Affects how much Fatigue you have, your Health, and how much your Health will increase when you sleep and raise levels. Governs the skills of Block, Armorer, and Heavy Armor.'	Endurance Description
b3a1a4	sAttributeDescPersonality	'Affects how much people like you, which leads to better information-gathering. Governs the skills of Speechcraft, Mercantile, and Illusion.'	Personality Description
b3a1ac	sAttributeDescLuck	'Luck has an effect on everything you do, but governs no skills.'	Luck Description
b3a1b4	sDerivedAttributeDescHealth	'The amount of damage you can take. Sleeping, potions or spells can restore your Health.'	Health Description
b3a1bc	sDerivedAttributeDescMagicka	'Casting spells uses Magicka. Magicka regenerates based on your Willpower. Sleeping, potions or spells can restore your Magicka.'	Magicka Description
b3a1c4	sDerivedAttributeDescFatigue	'Fatigue is how tired you are. Low Fatigue hurts your effectiveness, especially when doing melee attacks. Fatigue returns faster if you are walking. '	Fatigue Description
b3a1cc	sDerivedAttributeDescEncumbrance	'Represents the total weight you can carry. When full, you cannot move until you drop some items.'	Encumbrance Description
b3a4a0	fPathAvoidanceCreatureIntLimit	25.0	30.0
```

### 4. 別表（EXE static init が焼くが ESM に無いキャッシュ）

**この別表は port に写さない**（EXE 既定の幻の層。焼き込むと値がずれる）。`global<TAB>editorID<TAB>実測値`。

```tsv
global	editorID	実測値
b33460	sMagicEffectItemFor	for
b33468	sMagicEffectItemOn	on
b33470	sMagicEffectItemIn	in
b33478	sMagicEffectItemSecondsSingular	sec
b33480	sMagicEffectItemPercent	%
b33488	sMagicEffectItemPointsSingular	pt
b33490	sMagicEffectItemSecondsPlural	secs
b33498	sMagicEffectItemPointsPlural	pts
b334a0	sMagicEffectItemFeet	ft
b334a8	sMagicEffectItemLock	Lock
b334b0	sMagicEffectItemCreateLock	Create
b334b8	sMagicEffectItemUpToLevel	up to level
b334c0	sMagicEffectItemFortify	Fortify
b334c8	sMagicEffectItemRestore	Restore
b334d0	sMagicEffectItemDrain	Drain
b334d8	sMagicEffectItemDamage	Damage
b334e0	sMagicEffectItemAbsorb	Absorb
b334e8	sMagicRangeStrike	Strike
b334f0	sMagicCostliestEffectRequires	Requires 
b334f8	sMagicCostliestEffectSkillOf	 Skill of 
b33500	sMagicSchool	Magic School
b3351c	sMagicCastOKText	raw 0xa2f7ec
b33524	sMagicCastInsufficientMagicka	You don't have enough Magicka
b3352c	sMagicCastInsufficientSkill	Your Skill level is too low
b33534	sMagicCastSilenced	You are currently Silenced
b3353c	sMagicCastPowerUsed	You can only cast Powers once per day
b33544	sMagicCastMultipleBoundEffects	You already have that kind of Bound Item
b3354c	sMagicCastRangedUnderwater	You cannot cast ranged spells underwater
b33554	iMagicMaxSummonedCreatureTypes	10
b335bc	sMagicSchoolAlteration	Alteration
b335c4	sMagicSchoolConjuration	Conjuration
b335cc	sMagicSchoolDestruction	Destruction
b335d4	sMagicSchoolIllusion	Illusion
b335dc	sMagicSchoolMysticism	Mysticism
b335e4	sMagicSchoolRestoration	Restoration
b335ec	sMagicTypeSpell	Spell
b335f4	sMagicTypeAbility	Ability
b335fc	sMagicTypeDisease	Disease
b33604	sMagicTypeLesserPower	Lesser Power
b3360c	sMagicTypePower	Power
b33614	sMagicTypePoison	Poison
b3361c	sMagicTypeEnchantment	Enchantment
b33624	sMagicTypePotion	Potion
b3362c	sMagicTypeWortcraft	Wortcraft
b33634	sMagicCastOnce	Scroll
b3363c	sMagicCastWhenStrikes	Weapon
b33644	sMagicCastWhenUsed	Staff
b3364c	sMagicCastConstant	Apparel
b33654	sMagicRangeSelf	Self
b3365c	sMagicRangeTouch	Touch
b33664	sMagicRangeTarget	Target
b3366c	sMagicProjectileTypeBall	Ball
b33674	sMagicProjectileTypeBolt	Bolt
b3367c	sMagicProjectileTypeSpray	Spray
b33684	sMagicProjectileTypeFog	Fog
b3368c	fMagicBallOptimalDistance	1000.0
b33694	fMagicBallMaximumDistance	2000.0
b3369c	fMagicBoltOptimalDistance	1000.0
b336a4	fMagicBoltMaximumDistance	2000.0
b336ac	fMagicSprayOptimalDistance	500.0
b336b4	fMagicSprayMaximumDistance	1000.0
b336cc	iWortcraftMaxEffectsNovice	1
b336d4	iWortcraftMaxEffectsApprentice	2
b336dc	iWortcraftMaxEffectsJourneyman	3
b336e4	iWortcraftMaxEffectsExpert	4
b336ec	iWortcraftMaxEffectsMaster	5
b336f4	fChameleonMaxRefraction	1.0
b336fc	fChameleonMinRefraction	0.009999999776482582
b33704	fMagicDefaultCEEnchantFactor	1.0
b3370c	fMagicDefaultCEBarterFactor	1.0
b33880	fLeveledLockMult	1.5
b33888	sLockLevelNameVeryEasy	Very Easy
b33890	sLockLevelNameEasy	Easy
b33898	sLockLevelNameAverage	Average
b338a0	sLockLevelNameHard	Hard
b338a8	sLockLevelNameVeryHard	Very Hard
b338b8	iLockLevelMaxVeryEasy	7
b338c0	iLockLevelMaxEasy	20
b338c8	iLockLevelMaxAverage	40
b338d0	iLockLevelMaxHard	80
b338d8	iLockLevelMaxVeryHard	99
b33a38	fDebrisMinExtent	2.0
b33a40	fDebrisMaxVelocity	25.0
b33a48	fFadeToBlackFadeSeconds	0.30000001192092896
b33a50	fCharacterControllerMultipleStepSpeed	25.0
b33d84	sHandToHandIcon	Icons\Weapons\HandToHand.dds
b34d94	sRestoreName	raw 0xa2f7ec
b34d9c	sYesText	Yes
b34da4	sNoText	No
b34dac	sYesToAllText	Yes to all
b34db4	sAbortText	Abort
b34dbc	sRetryText	Retry
b34dc4	sIgnoreText	Ignore
b34dcc	sOKText	OK
b350ec	sMonthMorningStar	Morning Star
b350f4	sMonthSunsDawn	Sun's Dawn
b350fc	sMonthFirstSeed	First Seed
b3510c	sMonthSecondSeed	Second Seed
b3511c	sMonthSunsHeight	Sun's Height
b35124	sMonthLastSeed	Last Seed
b35134	sMonthFrostFall	Frost Fall
b3513c	sMonthSunsDusk	Sun's Dusk
b35144	sMonthEveningStar	Evening Star
b3514c	sDaySundas	Sundas
b35154	sDayMorndas	Morndas
b3515c	sDayTirdas	Tirdas
b35164	sDayMiddas	Middas
b3516c	sDayTurdas	Turdas
b35174	sDayFredas	Fredas
b3517c	sDayLoredas	Loredas
b35184	sHolidayNewLifeFestival	New Life Festival
b3518c	sHolidaySouthWindsPrayer	South Wind's Prayer
b35194	sHolidayFirstPlanting	First Planting
b3519c	sHolidayJestersDay	Jester's Day
b351a4	sHolidaySecondPlanting	Second Planting
b351ac	sHolidayMidYearCelebration	Mid Year Celebration
b351b4	sHolidayMerchantsFestival	Merchant's Festival
b351bc	sHolidaySunsRest	Sun's Rest
b351c4	sHolidayHarvestsEnd	Harvest's End
b351cc	sHolidayTalesAndTallows	Tales and Tallows
b351d4	sHolidayWitchesFestival	Witches' Festival
b351dc	sHolidayEmperorsBirthday	Emperor's Birthday
b351e4	sHolidayWarriorsFestival	Warrior's Festival
b351ec	sHolidayNorthWindsPrayer	North Wind's Prayer
b351f4	sHolidayOldLifeFestival	Old Life Festival
b351fc	sSeasonSpring	Spring
b35204	sSeasonSummer	Summer
b3520c	sSeasonFall	Fall
b35214	sSeasonWinter	Winter
b35588	iMaxArrowsInQuiver	20
b35590	iAIDefaultDodgeChance	75
b35598	iAIDefaultAcrobaticDodgeChance	0
b355a0	iAIDefaultDodgeLeftRightChance	50
b355a8	fAIDefaultDodgeLeftRightMinTime	0.5
b355b0	fAIDefaultDodgeLeftRightMaxTime	1.5
b355b8	fAIDefaultDodgeForwardMinTime	0.5
b355c0	fAIDefaultDodgeForwardMaxTime	1.0
b355c8	fAIDefaultDodgeBackwardMinTime	0.25
b355d0	fAIDefaultDodgeBackwardMaxTime	0.75
b355d8	fAIDefaultIdleMinTime	0.5
b355e0	fAIDefaultIdleMaxTime	1.5
b35600	fAIDefaultAttackDuringUnconsciousBonus	5.0
b35608	fAIDefaultAttackHandBonus	5.0
b35610	iAIDefaultPowerAttackChance	25
b35618	fAIDefaultPowerAttackRecoilStaggerBonus	5.0
b35620	fAIDefaultPowerAttackUnconsciousBonus	5.0
b35628	iAIDefaultPowerAttackNormalChance	20
b35630	iAIDefaultPowerAttackForwardChance	20
b35638	iAIDefaultPowerAttackBackwardChance	20
b35640	iAIDefaultPowerAttackLeftChance	20
b35648	iAIDefaultPowerAttackRightChance	20
b35650	fAIDefaultHoldMinTime	0.5
b35658	fAIDefaultHoldMaxTime	1.5
b35660	fAIDefaultOptimalRangeMult	1.0
b35668	fAIDefaultMaximumRangeMult	1.0
b35670	fAIDefaultSwitchToMeleeDistance	250.0
b35678	fAIDefaultSwitchToRangedDistance	1000.0
b35680	fAIDefaultBuffStandoffDistance	325.0
b35688	fAIDefaultRangedStandoffDistance	500.0
b35690	fAIDefaultGroupStandoffDistance	325.0
b35698	fAIDefaultDodgeFatigueBase	0.0
b356a0	fAIDefaultDodgeFatigueMult	-20.0
b356a8	fAIDefaultDodgeSpeedBase	-110.0
b356b0	fAIDefaultDodgeSpeedMult	1.0
b356b8	fAIDefaultDodgeDuringAttackMult	1.0
b356c0	fAIDefaultDodgeNoAttackMult	0.75
b356c8	fAIDefaultDodgeBackDuringAttackMult	1.0
b356d0	fAIDefaultDodgeBackNoAttackMult	0.699999988079071
b356d8	fAIDefaultDodgeForwardWhileAttackingMult	1.0
b356e0	fAIDefaultDodgeForwardNotAttackingMult	0.5
b356e8	fAIDefaultBlockSkillBase	0.0
b35708	fAIDefaultAttackSkillBase	0.0
b35718	fAIDefaultAttackDuringAttackMult	0.75
b35720	fAIDefaultAttackDuringBlockMult	0.5
b35728	fAIDefaultAttackNoAttackMult	1.0
b35730	fAIDefaultPowerAttackFatigueBase	5.0
b35738	fAIDefaultPowerAttackFatigueMult	-10.0
b35740	iAIDefaultFleeDisabled	0
b35748	iAIDefaultYieldEnabled	0
b35750	iAIDefaultRejectYield	0
b35758	iAIDefaultPrefersRangedAttacks	0
b35760	iAIDefaultMeleeAlertAllowed	0
b35768	iAIDefaultIgnoreAlliesInArea	0
b35770	iAIDefaultDoNotAcquire	0
b35778	iAIDefaultRushingAttackPercentChance	25
b35780	fAIDefaultRushingAttackDistanceMult	1.0
b35820	sFloraSuccessMessage	You successfully harvest %s.
b35828	sFloraFailureMessage	You find nothing of use.
b35890	fFurnitureMarker05DeltaX	0.0
b35898	fFurnitureMarker05DeltaY	0.0
b358a0	fFurnitureMarker05DeltaZ	0.0
b358a8	fFurnitureMarker06DeltaX	0.0
b358b0	fFurnitureMarker06DeltaY	0.0
b358b8	fFurnitureMarker06DeltaZ	0.0
b358c0	fFurnitureMarker07DeltaX	0.0
b358c8	fFurnitureMarker07DeltaY	0.0
b358d0	fFurnitureMarker07DeltaZ	0.0
b358d8	fFurnitureMarker08DeltaX	0.0
b358e0	fFurnitureMarker08DeltaY	0.0
b358e8	fFurnitureMarker08DeltaZ	0.0
b358f0	fFurnitureMarker09DeltaX	0.0
b358f8	fFurnitureMarker09DeltaY	0.0
b35900	fFurnitureMarker09DeltaZ	0.0
b35908	fFurnitureMarker10DeltaX	0.0
b35910	fFurnitureMarker10DeltaY	0.0
b35918	fFurnitureMarker10DeltaZ	0.0
b35980	fFurnitureMarker15DeltaX	0.0
b35988	fFurnitureMarker15DeltaY	0.0
b35990	fFurnitureMarker15DeltaZ	0.0
b35998	fFurnitureMarker16DeltaX	0.0
b359a0	fFurnitureMarker16DeltaY	0.0
b359a8	fFurnitureMarker16DeltaZ	0.0
b359b0	fFurnitureMarker17DeltaX	0.0
b359b8	fFurnitureMarker17DeltaY	0.0
b359c0	fFurnitureMarker17DeltaZ	0.0
b359c8	fFurnitureMarker18DeltaX	0.0
b359d0	fFurnitureMarker18DeltaY	0.0
b359d8	fFurnitureMarker18DeltaZ	0.0
b359e0	fFurnitureMarker19DeltaX	0.0
b359e8	fFurnitureMarker19DeltaY	0.0
b359f0	fFurnitureMarker19DeltaZ	0.0
b359f8	fFurnitureMarker20DeltaX	0.0
b35a00	fFurnitureMarker20DeltaY	0.0
b35a08	fFurnitureMarker20DeltaZ	0.0
b35a30	fFurnitureMarker05HeadingDelta	0.0
b35a38	fFurnitureMarker06HeadingDelta	0.0
b35a40	fFurnitureMarker07HeadingDelta	0.0
b35a48	fFurnitureMarker08HeadingDelta	0.0
b35a50	fFurnitureMarker09HeadingDelta	0.0
b35a58	fFurnitureMarker10HeadingDelta	0.0
b35a80	fFurnitureMarker15HeadingDelta	0.0
b35a88	fFurnitureMarker16HeadingDelta	0.0
b35a90	fFurnitureMarker17HeadingDelta	0.0
b35a98	fFurnitureMarker18HeadingDelta	0.0
b35aa0	fFurnitureMarker19HeadingDelta	0.0
b35aa8	fFurnitureMarker20HeadingDelta	0.0
b35adc	sArmorWeightLight	Light
b35ae4	sArmorWeightHeavy	Heavy
b35af4	iArmorWeightCuirass	30
b35afc	iArmorWeightGreaves	15
b35b04	iArmorWeightGauntlets	5
b35b0c	iArmorWeightBoots	20
b35b24	fRandomDoorDistance	150.0
b35b34	sRandomDoorTeleportFailureMessage	This door leads nowhere.
b35b3c	sSoulLevelNamePetty	Petty
b35b4c	sSoulLevelNameLesser	Lesser
b35b5c	sSoulLevelNameCommon	Common
b35b6c	sSoulLevelNameGreater	Greater
b35b7c	sSoulLevelNameGrand	Grand
b35c0c	sDefaultCellName	Wilderness
b35c14	fSeenDataUpdateRadius	1024.0
b35c1c	iHoursToRespawnCell	72
b3629c	fCreatureCalcDamage	1.0
b362a4	fCreatureCalcCombat	2.0
b362ac	fCreatureCalcMagic	2.0
b362b4	fCreatureCalcStealth	2.0
b362dc	iVampirismAgeOffset	20
b362e4	fAttributeClassPrimaryBonus	5.0
b362ec	fAttributeClassSecondaryBonus	5.0
b36310	sRaceMaleUpperBodyModel	Characters\_Male\UpperBody.NIF
b36318	sRaceMaleLowerBodyModel	Characters\_Male\LowerBody.NIF
b36320	sRaceMaleHandModel	Characters\_Male\Hand.NIF
b36328	sRaceMaleFootModel	Characters\_Male\Foot.NIF
b36330	sRaceFemaleUpperBodyModel	Characters\_Male\FemaleUpperBody.NIF
b36338	sRaceFemaleLowerBodyModel	Characters\_Male\FemaleLowerBody.NIF
b36340	sRaceFemaleHandModel	Characters\_Male\FemaleHand.NIF
b36348	sRaceFemaleFootModel	Characters\_Male\FemaleFoot.NIF
b36350	sRaceLeftEyeModel	Characters\Imperial\EyeLeftHuman.NIF
b36358	sRaceRightEyeModel	Characters\Imperial\EyeRightHuman.NIF
b36360	sRaceMaleUpperBodyTextureModel	Characters\_Male\UpperBodyHumanMale.egt
b36368	sRaceFemaleUpperBodyTextureModel	Characters\_Male\UpperBodyHumanFemale.egt
b36370	sRaceBodyTextureModel	Characters\_Male\Body.egt
b36378	fRaceGeneticVariation	0.5
b364e8	sSpecNameCombat	Combat
b364f0	sSpecNameMagic	Magic
b364f8	sSpecNameStealth	Stealth
b36500	sNoviceSkillLevelText	You have a basic understanding of this skill.
b365b4	fWeatherCloudSpeedMax	0.10000000149011612
b365e0	fMasserSpeed	0.25
b365e8	fMasserZOffset	35.0
b36618	fSecundaZOffset	50.0
b36620	iSecundaSize	40
b36630	fWeatherTransMin	0.009999999776482582
b36638	fWeatherTransAccel	4.0
b36648	fWeatherFlashDirectional	1.0
b36658	fSecondsBetweenWindowUpdate	10.0
b36660	fUnderwaterFullDepth	1000.0
b366c8	fSunXExtreme	-400.0
b366d0	fSunYExtreme	25.0
b366d8	fSunZExtreme	-100.0
b36730	fSneakSwimmingLightMult	0.5
b36740	fSneakSoundsMult	1.600000023841858
b36748	fSneakExteriorDistanceMult	2.0
b36750	fPickUpWeaponDelay	0.800000011920929
b36758	fCrimeSoundBase	1.0
b36760	fCrimeSoundMult	1.0
b36770	fSneakNoticedMin	-20.0
b36778	fSneakSeenMin	0.0
b36780	fSneakUnseenMin	0.0
b36788	fSneakLostMin	-20.0
b36790	iSneakSkillUseDistance	1000
b36798	iSpeakSoundLipDistance	750
b367a0	iBoneLODDistMult	1000
b367b0	fPlayerTeleportFadeSeconds	0.0010000000474974513
b367b8	fDispActorPerBase	0.0
b367c8	fDispTargetPerBase	0.0
b367d8	fDispTargetFameMult	0.30000001192092896
b367e0	fDispTargetInfamyMult	-0.30000001192092896
b367e8	fDispActorInfamyBase	-1.0
b367f0	fDispActorInfamyMult	0.019999999552965164
b367f8	fDispTargetBountyMult	-0.003000000026077032
b36800	fDispActorBountyBase	-1.0
b36808	fDispActorBountyMult	0.019999999552965164
b36810	fDispTargetRaceMult	1.0
b36818	fDispTargetFactionMult	1.0
b36828	fDispTargetFactionRankMult	0.5
b36830	fDispTargetWeaponBase	-10.0
b36838	fDispTargetDiseaseBase	-10.0
b36840	fFightDispBase	50.0
b36848	fFightDispMult	-1.0
b36858	fFightAggrMult	1.0
b36860	fFightDistanceBase	1.0
b36868	fFightDistanceMult	-0.004999999888241291
b36878	fFightFriendDispMult	1.0
b36880	fFightAbleToDetectTimer	3.0
b36888	iAIFriendlyHitMinDisposition	15
b36890	fSearchPackageTimer	10.0
b36898	fSearchPackageDistanceToTarget	350.0
b368a0	fFriendHitTimer	10.0
b368a8	iFriendHitAllowed	3
b368b0	fAiAquireStealBase	0.0
b368b8	fAiAquireStealMult	-1.0
b368c0	fAiAquirePickBase	0.0
b368c8	fAiAquirePickMult	-1.0
b368d0	fAiAquireKillBase	50.0
b368d8	fAiAquireKillMult	-1.0
b368e0	iAllyHitAllowed	5
b368e8	fAIAcquireObjectDistance	4000.0
b368f8	fAISocialRadiusToTriggerConversationInterior	500.0
b36908	fAISocialchanceForConversationInterior	25.0
b36910	fAIRadiusToRunDetectionExterior	2000.0
b36918	fAIRadiusToRunDetectionInterior	800.0
b36920	fAISpectatorCommentTimer	20.0
b36930	fDistancetoPlayerforConversations	3000.0
b36938	iDistancetoAttackedTarget	384
b36960	fPickPocketTargetSkillBase	0.0
b36970	fPickPocketAmountBase	0.0
b36980	fAIEnergyLevelBase	0.0
b36988	fAIEngergyLevelMult	1.0
b36990	fAIMaxWanderTime	100.0
b36998	fAIIdleWaitTime	0.0
b369a0	fPickPocketMinChance	5.0
b369b0	fPickNumBase	1.0
b369b8	fPickNumMult	0.10000000149011612
b369c0	fPickSpring1	5.0
b369c8	fPickSpring2	4.0
b369d0	fPickSpring3	3.0
b369d8	fPickSpring4	2.0
b369e0	fPickSpring5	1.0
b369e8	fPickLevelBase	0.0
b369f0	fPickLevelMult	0.0
b369f8	fLockSkillBase	0.0
b36a00	fLockSkillMult	1.0
b36a08	fLockLevelBase	0.0
b36a10	fLockLevelMult	-1.0
b36a18	fLockPickQualityBase	1.0
b36a20	fLockPickQualityMult	0.019999999552965164
b36a28	fLockPickBreakBase	0.05000000074505806
b36a30	fLockPickBreakMult	-0.0010000000474974513
b36a38	fLockTrapGoOffBase	0.019999999552965164
b36a40	fLockTrapGoOffMult	-0.0020000000949949026
b36a48	iAlertAgressionMin	50
b36a70	iNumberGuardsCrimeResponse	4
b36a80	iNumberActorsAllowedToFollowPlayer	6
b36a88	fAIMoveDistanceToRecalcFollowPath	300.0
b36a90	fAIPursueDistanceLineOfSight	2500.0
b36a98	fAIEscortWaitDistanceExterior	2.0
b36aa0	fAIEscortWaitDistanceInterior	512.0
b36aa8	fAItalktosameNPCtimer	120.0
b36ab0	fAItalktoNPCtimer	60.0
b36ab8	fAIMaxHeadTrackDistanceFromPC	2000.0
b36ac8	fAIBestHeadTrackDistance	500.0
b36ad0	fAIInteriorHeadTrackMult	0.5
b36ad8	fAIMinGreetingDistance	150.0
b36ae8	fAIGreetingTimer	20.0
b36af0	fAIDefaultSpeechMult	0.05000000074505806
b36af8	fAINPCSpeechMult	0.05000000074505806
b36b08	fAIExteriorSpectatorDetection	1000.0
b36b10	fAIExteriorSpectatorDistance	450.0
b36b18	fAIInteriorSpectatorDetection	600.0
b36b20	fAIInteriorSpectatorDistance	200.0
b36b28	iAIDistanceRadiusMinLocation	100
b36b38	fAIAwareofPlayerTimer	10.0
b36b40	fAIConversationExploreTime	0.25
b36b48	fPowerAttackDelay	0.30000001192092896
b36b50	fVanityModeDelay	0.5
b36b58	fVanityModeWheelMult	0.10000000149011612
b36b60	fVanityModeWheelMin	30.0
b36b68	fVanityModeWheelMax	600.0
b36b70	fVanityModeWheelDefault	150.0
b36b78	fVanityModeForceDefault	300.0
b36b80	fVanityModeWheelDeadMin	75.0
b36b88	fVanityModeXMult	30.0
b36b90	fVanityModeYMult	10.0
b36ba0	fVanityModeAutoXSpeed	7.0
b36ba8	fVanityModeAutoYSpeed	2.0
b36bb0	fVanityModeAutoYDegrees	22.0
b36bb8	sFirstPersonSkeleton	Characters\_1stPerson\Skeleton.NIF
b36bc0	fFirstPersonHandFollowMult	0.75
b36bc8	fFirstPersonScaleSeconds	2.0
b36bd8	fChase3rdPersonVanityXYMult	0.5
b36be8	fChase3rdPersonZUnitsPerSecond	300.0
b36bf0	iInventoryMenuIdleDelay	10
b36bf8	fPCTurnAnimDeltaThreshold	0.15000000596046448
b36c00	fPCTurnAnimMinTime	0.10000000149011612
b36c08	fActorTurnAnimMinTime	0.30000001192092896
b36c10	iActorTurnDegree	90
b36c18	iActorKeepTurnDegree	10
b36c20	fMountedMaxLookingDown	40.0
b36c28	fSittingMaxLookingDown	40.0
b36c38	iMediumResponsiblityLevel	50
b36c40	iHighResponsibility	90
b36c48	fDistanceExteriorReactCombat	600.0
b36c50	fDistanceInteriorReactCombat	300.0
b36c58	fFleeIsSafeTimer	30.0
b36c60	fBowHoldTimer	0.800000011920929
b36c68	fCombatRoundAmount	3.0
b36c70	iCurrentTargetBonus	50
b36c78	fRemoteCombatMissedAttack	4.0
b36c88	fReEquipArmorTime	1.0
b36c98	fObjectWeightPickupDetectionMult	1.0
b36ca8	fSpellCastingDetectionHitActorMod	40.0
b36cb0	fDetectionActionTimer	1.2000000476837158
b36cc0	fCheckDeadBodyTimer	20.0
b36cc8	fAIIdleAnimationDistance	2000.0
b36cd0	iAINumberActorsComplexScene	20
b36cd8	fShaderShadowUpdateDistance	3000.0
b36ce0	fSortActorDistanceListTimer	3.0
b36ce8	iDispFameMax	20
b36cf0	iDispBountyMax	20
b36cf8	fDispInfamyMax	20.0
b36d00	fAIMeleeWeaponMult	2.0
b36d08	fAIMeleeArmorMult	1.0
b36d10	fAIMeleeHandMult	1.2999999523162842
b36d18	fAIRangedWeaponMult	5.0
b36d20	fAIMagicSpellMult	3.0
b36d28	fAIRangMagicSpellMult	5.0
b36d40	fAIFleeConfMult	-0.5
b36d48	iAIFleeMaxHitCount	3
b36d50	fAIFleeSuccessTimeout	120.0
b36d60	fAIYieldMult	1.0
b36d68	fAIYieldDurationBase	1.0
b36d70	fAIYieldDurationMult	3.0
b36d78	iAIYieldMaxHitCount	2
b36d80	fAIDodgeFavorLeftRightMult	2.0
b36d88	fAIDodgeDecisionBase	10.0
b36d90	fAIDodgeWalkChance	75.0
b36d98	fAIDodgeVerticalRangedAttackMult	0.10000000149011612
b36da0	fAIFaceTargetAnimationAngle	35.0
b36da8	fAIPowerAttackCreatureChance	75.0
b36db0	fAIPowerAttackNPCChance	20.0
b36dc0	fAIPowerAttackKnockdownBonus	15.0
b36dc8	fAIPowerAttackFatigueBase	15.0
b36dd0	fAIPowerAttackFatigueMult	-15.0
b36de0	fDamageSkillBase	0.20000000298023224
b36e48	fDamageSneakAttackMult	4.0
b36e50	fHandDamageSkillBase	0.0
b36e58	fHandDamageSkillMult	1.0
b36e60	fHandDamageStrengthBase	0.0
b36e68	fHandDamageStrengthMult	0.75
b36e70	fHandHealthMin	1.0
b36e98	fArmorRatingBase	0.3499999940395355
b36ea0	fArmorRatingMax	1.0
b36ea8	fArmorRatingConditionBase	0.0
b36eb0	fArmorRatingConditionMult	1.0
b36eb8	iArmorDamageCuirassChance	25
b36ec0	iArmorDamageGreavesChance	15
b36ec8	iArmorDamageHelmChance	10
b36ed0	iArmorDamageGauntletsChance	10
b36ed8	iArmorDamageBootsChance	10
b36ee0	iArmorDamageShieldChance	30
b36ee8	fBlockSkillBase	0.0
b36ef0	fBlockSkillMult	1.0
b36ef8	fBlockMax	0.75
b36f00	fBlockAmountWeaponMult	0.5
b36f08	fBlockAmountHandToHandMult	0.25
b36f10	fBlockScoreNoShieldMult	0.5
b36f18	fCombatMinEngageDistance	64.0
b36f20	fCombatDistance	128.0
b36f30	fCombatStepAdvanceDistance	128.0
b36f48	fCombatSpeakTauntChance	0.009999999776482582
b36f60	fCombatForwardAttackChance	0.25
b36f68	fCombatAdvanceNormalAttackChance	0.25
b36f70	fCombatBetweenAdvanceTimer	2.0
b36f78	fCombatStaffTimer	2.0
b36f80	fKnockdownAgilBase	0.0
b36f88	fKnockdownAgilMult	1.0
b36f90	fKnockdownDamageBase	0.0
b36fa8	fKnockbackAgilBase	1.0
b36fb0	fKnockbackAgilMult	-0.00800000037997961
b36fb8	fKnockbackDamageBase	50.0
b36fc0	fKnockbackDamageMult	10.0
b36fc8	fKnockbackForceMax	512.0
b36fd0	fKnockbackTime	1.0
b36ff0	fFatigueBlockBase	0.0
b36ff8	fFatigueBlockMult	1.0
b37010	fMarksmanFatigueBurnPerSecond	15.0
b37018	iMarksmanFatigueBurnPerSecondSkill	20
b37020	fMarksmanFatigueBurnPerShot	5.0
b37028	fFleeDistanceExterior	2000.0
b37030	fFleeDistanceInterior	300.0
b37038	fAICombatFleeScoreThreshold	10.0
b37040	fArrowSpeedMult	1500.0
b37048	fArrowAgeMax	90.0
b37050	fArrowBounceRotateSpeed	7.5
b37058	fArrowBounceLinearSpeed	0.10000000149011612
b37060	fArrowBounceBlockPercentage	0.949999988079071
b37068	fArrowGravityBase	0.30000001192092896
b37070	fArrowGravityMult	0.0020000000949949026
b37078	fArrowGravityMin	0.05000000074505806
b37080	fArrowBowTimerBase	0.25
b37088	fArrowBowTimerMult	0.4000000059604645
b37090	fArrowWeakSpeed	0.009999999776482582
b37098	fArrowWeakGravity	1.75
b370a0	fArrowFOVZoom	30.0
b370a8	fArrowFOVTimeChange	0.25
b370b0	fArrowFOVTimeStart	2.75
b370b8	fProjectileMaxDistance	32768.0
b370c0	iAimingNumIterations	10
b370c8	iArrowInventoryChance	50
b370d0	iArrowMaxRefCount	15
b370d8	fArrowFakeMass	0.25
b370e0	fProjectileCollisionImpulseScale	1.0
b370e8	fProjectileKnockMultClutter	0.15000000596046448
b370f0	fProjectileKnockMultProp	1.0
b370f8	fProjectileKnockMultBiped	1.75
b37100	fProjectileKnockMultTrap	0.05000000074505806
b37108	fProjectileKnockMinMass	5.0
b37110	fArrowOptimalDistance	1000.0
b37118	fArrowMaxDistance	2000.0
b37120	fEnemyHealthBarTimer	2.5
b37128	fCombatMaxHoldScore	30.0
b37130	fWeaponClutterKnockMult	100.0
b37138	fWeaponClutterKnockMaxWeaponMass	15.0
b37140	fWeaponClutterKnockMinClutterMass	7.5
b37148	fWeaponClutterKnockBipedScale	5.0
b37158	sHitParticleCloth	Effects\DustCloud.NIF
b37160	sHitParticleDirt	Effects\DustCloud.NIF
b37168	sHitParticleGlass	Effects\DustCloud.NIF
b37170	sHitParticleGrass	Effects\DustCloud.NIF
b37180	sHitParticleOrganic	Effects\DustCloud.NIF
b37188	sHitParticleSkin	Effects\DustCloud.NIF
b37190	sHitParticleWater	Effects\DustCloud.NIF
b371a0	sHitParticleChain	Effects\DustCloud.NIF
b371a8	sHitParticleSnow	Effects\DustCloud.NIF
b371b0	sBloodParticleDefault	Effects\BloodSpray.nif
b371b8	sBloodParticleExtra1	Effects\lichBloodSpray.nif
b371c0	sBloodParticleExtra2	Effects\skeletonBloodSpray.nif
b371c8	sBloodTextureDefault	Effects\blooddecal.dds
b371d0	sBloodTextureExtra1	Effects\lichBloodDecal.dds
b371d8	sBloodTextureExtra2	Effects\willothewispBloodDecal.dds
b371e0	fDeathForceForceMin	35.0
b371e8	fDeathForceForceMax	85.0
b371f0	fDeathForceDamageMin	0.0
b371f8	fDeathForceDamageMax	50.0
b37200	iAINPCRacePowerChance	5
b37208	sNormalWeaponsResisted	Your attack has no effect.
b37210	iCombatHighPriorityModifier	100
b37218	fAICombatUnreachableTargetPriorityMult	0.8999999761581421
b37220	fAICombatNoTargetLOSPriorityMult	1.0
b37228	iPerkAttackDisarmChance	5
b37230	iPerkBlockDisarmChance	5
b37240	iPerkMarksmanKnockdownChance	5
b37248	iPerkMarksmanParalyzeChance	5
b37250	iPerkHandToHandBlockRecoilChance	25
b37258	fPerkLightArmorMasterRatingMult	1.5
b37260	iPerkLightArmorMasterMinSum	5
b37270	iCombatCastDrainMinimumValue	1
b37278	fCombatLineOfSightTimer	0.25
b37280	fCombatCollectAlliesTimer	1.0
b37288	fCombatMonitorBuffsTimer	3.0
b37290	fCombatInTheWayTimer	1.0
b37298	fCombatBuffStandoffTimer	3.0
b372a0	fCombatBuffMaxTimer	6.0
b372a8	fCombatRangedStandoffTimer	6.0
b372b0	iAICombatMaxAllySummonCount	3
b372b8	fAICombatNoAreaEffectAllyDistance	350.0
b372c0	fAICombatTargetUnreachablePriorityMult	0.25
b372c8	fAIUpdateMovementRestrictionsDistance	48.0
b372d0	iAICombatRestoreHealthPercentage	30
b372d8	iAICombatRestoreMagickaPercentage	30
b372e0	iAICombatRestoreFatiguePercentage	30
b372e8	fAIMagicTimer	3.0
b372f0	iAICombatMinDetection	-50
b372f8	sActivateNPCCalmed	is calmed and cannot respond.
b37300	sActivateCreatureCalmed	The creature is calmed and cannot respond.
b37308	fCombatVulnerabilityMod	0.10000000149011612
b37310	fCombatRelativeDamageMod	100.0
b37318	fCombatDamageScale	0.5
b37320	fCombatDistanceMin	400.0
b37328	fCheckPositionFallDistance	72.0
b37330	fAICombatSlopeDifference	48.0
b37338	fPerkSneakAttackMeleeNoviceMult	4.0
b37348	fPerkSneakAttackMeleeApprenticeMult	6.0
b37358	fPerkSneakAttackMeleeJourneymanMult	6.0
b37368	fPerkSneakAttackMeleeExpertMult	6.0
b37378	fPerkSneakAttackMeleeMasterMult	6.0
b37388	iActorLuckSkillBase	-20
b37390	fActorLuckSkillMult	0.4000000059604645
b37398	fArmorWeightLightMaxMod	0.6000000238418579
b373a0	iArmorBaseSkill	50
b373a8	fActorWeaponDesirabilityDamageMult	0.5
b373b0	fActorWeaponDesirabilitySkillMult	10.0
b373c0	fActorArmorDesirabilitySkillMult	10.0
b373c8	fValueofItemForNoOwnership	45.0
b373d8	fMoveEncumEffectNoWea	0.30000001192092896
b373e0	fMoveRunAthleticsMult	1.0
b37410	fMoveWeightMin	0.0
b37430	fMoveSwimWalkBase	0.5
b37438	fMoveSwimWalkAthleticsMult	0.019999999552965164
b37440	fMoveSwimRunBase	0.5
b37448	fMoveSwimRunAthleticsMult	0.10000000149011612
b37450	fMoveMinFlySpeed	5.0
b37458	fMoveMaxFlySpeed	300.0
b37460	fJumpFallTimeBase	0.0
b37470	fJumpFallVelocityMin	600.0
b37478	fJumpFallTimeMin	0.20000000298023224
b37480	fJumpFallSkillBase	1.25
b37488	fJumpFallSkillMult	-0.009999999776482582
b37490	fJumpFallRiderMult	0.0
b37498	fJumpHeightMin	64.0
b374b0	fJumpMoveBase	0.0
b374b8	fJumpMoveMult	0.30000001192092896
b374c0	iPerkHeavyArmorJumpSum	35
b374c8	iPerkHeavyArmorSinkSum	35
b374d0	fPerkHeavyArmorSinkGravityMult	15.0
b374d8	fPerkHeavyArmorExpertSpeedMult	0.5
b374e0	fPerkHeavyArmorMasterSpeedMult	0.0
b374e8	fPerkLightArmorExpertSpeedMult	0.0
b374f0	fPerkLightArmorNoviceDamageMult	1.5
b374f8	fPerkHeavyArmorNoviceDamageMult	1.5
b37500	fPerkHeavyArmorJourneymanDamageMult	0.5
b37508	fPerkLightArmorJourneymanDamageMult	0.5
b37510	fPerkJumpFatigueExpertMult	0.5
b37518	iHorseTurnDegreesPerSecond	45
b37520	iHorseTurnDegreesRampUpPerSecond	80
b37528	fMinDistanceUseHorse	10000.0
b37588	fActorSwimBreathDamage	0.20000000298023224
b37590	fBarterDispBase	1.5
b37598	fBarterHaggleDispMult	0.5
b375a0	fBarterBuyBase	300.0
b375b0	fBarterBuyMult	9.899999618530273
b375b8	fBarterSellMult	5.0
b375c0	fBarterHaggleBase	0.550000011920929
b375c8	fBarterHaggleMax	40.0
b375d0	fBarterHaggleCurve	1.0
b375d8	fBarterDispositionMod	0.009999999776482582
b375e0	iBarterDispositionPenalty	-1
b375f0	fPerkAthleticsNoviceFatigueMult	1.0
b375f8	fPerkAthleticsApprenticeFatigueMult	0.75
b37600	fPerkAthleticsJourneymanFatigueMult	0.5
b37608	fPerkAthleticsExpertFatigueMult	0.25
b37610	fPerkAthleticsMasterFatigueMult	0.0
b37618	iLevelUpSkillCount	10
b37620	iLevelUp01Mult	2
b37628	iLevelUp02Mult	2
b37630	iLevelUp03Mult	2
b37638	iLevelUp04Mult	2
b37640	iLevelUp05Mult	3
b37648	iLevelUp06Mult	3
b37650	iLevelUp07Mult	3
b37658	iLevelUp08Mult	4
b37660	iLevelUp09Mult	4
b37668	iLevelUp10Mult	5
b37670	fSkillUseSpecMult	0.75
b37678	fSkillUseMajorMult	0.75
b37680	fSkillUseMinorMult	1.25
b37688	iCrimeGoldAttack	40
b37690	iCrimeGoldMurder	1000
b37698	fCrimeGoldSteal	0.5
b376a0	iCrimeGoldPickpocket	25
b376a8	iCrimeGoldTresspass	5
b376b8	iCrimeGoldMinValue	10
b376c0	fCrimeDispAttack	-10.0
b376c8	fCrimeDispMurder	-50.0
b376d0	fCrimeDispSteal	-0.5
b376d8	fCrimeDispPickpocket	-25.0
b376e0	fCrimeDispTresspass	-20.0
b376e8	fCrimeDispPersonal	2.0
b376f0	iCrimeDaysInPrisonMod	100
b376f8	fMaximumWind	256.0
b37708	fStatsHealthLevelMult	0.10000000149011612
b37720	fPCBaseHealthMult	2.0
b37728	iTrainingSkills	5
b37740	fTorchLightLevelInterior	40.0
b37750	fPersAdmireAggr	-5.0
b37758	fPersAdmireConf	1.0
b37760	fPersAdmireEner	-2.0
b37768	fPersAdmireResp	2.0
b37770	fPersAdmireStre	1.0
b37778	fPersAdmireIntel	-1.0
b37780	fPersAdmireWillp	-2.0
b37788	fPersAdmirePers	-1.0
b37790	fPersJokeAggr	5.0
b37798	fPersJokeConf	-1.0
b377a0	fPersJokeEner	2.0
b377a8	fPersJokeResp	-2.0
b377b0	fPersJokeStre	1.0
b377b8	fPersJokeIntel	-2.0
b377c0	fPersJokeWillp	2.0
b377c8	fPersJokePers	1.0
b377d0	fPersBullyAggr	-10.0
b377d8	fPersBullyConf	2.0
b377e0	fPersBullyEner	1.0
b377e8	fPersBullyResp	-1.0
b377f0	fPersBullyStre	2.0
b377f8	fPersBullyIntel	-1.0
b37800	fPersBullyWillp	1.0
b37808	fPersBullyPers	-2.0
b37810	fPersBoastAggr	10.0
b37818	fPersBoastConf	-2.0
b37820	fPersBoastEner	-1.0
b37828	fPersBoastResp	1.0
b37830	fPersBoastStre	1.0
b37838	fPersBoastIntel	2.0
b37840	fPersBoastWillp	-1.0
b37848	fPersBoastPers	-2.0
b37850	iPersuasionPower1	5
b37858	iPersuasionPower2	20
b37860	iPersuasionPower3	40
b37868	iPersuasionAngleMin	10
b37870	iPersuasionAngleMax	90
b37878	iPersuasionBribeGold	10
b37880	iPersuasionDemandGold	10
b37888	iPersuasionOuter	50
b37890	iPersuasionMiddle	25
b37898	iPersuasionInner	15
b378a0	iPersuasionDemandDisposition	-2
b378a8	fDetectionTimerSetting	0.30000001192092896
b378b8	fSpeechCraftBase	100.0
b378c0	fSpeechCraftMult	1.0
b378d0	fBribeMult	0.30000001192092896
b378d8	fDemandBase	10.0
b378e0	fDemandMult	0.30000001192092896
b378e8	fPersuasionShape	10.0
b378f0	fPersuasionMinDispostion	5.0
b378f8	fPersuasionMaxDisposition	50.0
b37900	fPersuasionBaseValueShape	14.5
b37908	fPersuasionBaseValueMinDispostion	0.4000000059604645
b37910	fPersuasionBaseValueMaxDisposition	5.0
b37918	fPersuasionAccuracyMinDispostion	0.05000000074505806
b37920	fPersuasionAccuracyMaxDisposition	1.0
b37928	fPersuasionAccuracyMinSelect	0.0
b37930	fPersuasionAccuracyMaxSelect	100.0
b37938	fPersuasionBaseValueMinSelect	0.0
b37940	fPersuasionBaseValueMaxSelect	100.0
b37948	fPersuasionMinSelect	0.0
b37950	fPersuasionMaxSelect	100.0
b37958	iPersuasionBribeScale	5
b37960	iPersuasionBribeRefuse	60
b37968	iPersuasionBribeCrime	90
b37970	iPersuasionDemandScale	5
b37978	iPersuasionDemandRefuse	75
b37980	fPersuasionMaxInput	100.0
b37988	fPersuasionMinInput	0.0
b37990	fPersuasionMinPercentCircle	25.0
b37998	fRepairArmorerBase	0.0
b379a8	fRepairStrengthMult	0.10000000149011612
b379b0	fRepairCostMult	0.8999999761581421
b379b8	fRepairSkillBreakBase	30.0
b379c0	fRepairSkillBreakMult	-0.20000000298023224
b379c8	fRepairBreakApprenticeMult	0.5
b379d8	fPotionMortPestleMult	0.25
b379e0	fPotionT1MagMult	2.5
b379e8	fPotionT1RetMagMult	0.004999999888241291
b379f8	fPotionT1CalMagMult	0.0035000001080334187
b37a18	fPotionT2RetDurMult	0.0035000001080334187
b37a20	fPotionT2CalDurMult	0.0024999999441206455
b37a30	fPotionT3RetMagMult	0.004999999888241291
b37a38	fPotionT3CalMagMult	0.003000000026077032
b37a50	fDetectionNightEyeBonus	3.0
b37a58	fTorchEvaluationTimer	5.0
b37a60	fEnchantmentPointsMult	0.4000000059604645
b37a68	fEnchantmentEffectPointsMult	0.4000000059604645
b37a78	fBuoyancyStone	-0.75
b37a80	fBuoyancyCloth	0.75
b37a88	fBuoyancyDirt	0.25
b37a90	fBuoyancyGlass	-0.20000000298023224
b37a98	fBuoyancyGrass	0.25
b37aa0	fBuoyancyMetal	-1.0
b37aa8	fBuoyancyOrganic	0.75
b37ab0	fBuoyancySkin	0.75
b37ab8	fBuoyancyWater	0.0
b37ac0	fBuoyancyWood	1.0
b37ac8	fBuoyancyMultBody	1.0
b37ad0	fBuoyancyMultExtremity	-0.30000001192092896
b37ad8	fSubmergedMaxSpeed	2.0
b37ae0	fSubmergedLODDistance	384.0
b37ae8	fSubmergedMaxWaterDistance	48.0
b37af0	fSubmergedLinearDampingH	2.0
b37af8	fSubmergedLinearDampingV	4.0
b37b00	fSubmergedAngularDamping	0.75
b37b08	fSplashSoundHeavy	50.0
b37b10	fSplashSoundMedium	25.0
b37b18	fSplashSoundLight	5.0
b37b20	fSplashSoundTimer	0.25
b37b28	fSplashSoundVelocityMult	0.05000000074505806
b37b30	fSplashSoundOutMult	0.5
b37b38	sSplashParticles	Effects\waterSplash.NIF
b37b40	fSplashScale1	1.0
b37b48	fSplashScale2	0.75
b37b50	fSplashScale3	0.4000000059604645
b37b58	fGrabPower	2.0
b37b60	fHostileActorInteriorDistance	2000.0
b37b68	fHostileActorExteriorDistance	3000.0
b37b70	fDifficultyMinValue	-1.0
b37b78	fDifficultyMaxValue	1.0
b37b80	fDifficultyDefaultValue	0.0
b37ba0	fClothingBase	0.0
b37bb0	fClothingArmorScale	0.25
b37bb8	fClothingArmorBase	0.0
b37bf0	fPainDelay	1.5
b37bf8	fRumblePainTime	0.5
b37c00	fRumblePainStrength	0.75
b37c08	fRumbleStruckTime	0.30000001192092896
b37c10	fRumbleStruckStrength	0.75
b37c18	fRumbleBlockTime	0.30000001192092896
b37c20	fRumbleBlockStrength	0.5
b37c28	fRumbleHitBlockedTime	0.30000001192092896
b37c30	fRumbleHitBlockedStrength	1.0
b37c38	fRumbleHitTime	0.30000001192092896
b37c40	fRumbleHitStrength	0.5
b37c48	iClassAcrobat	145320
b37c50	iClassAgent	145298
b37c58	iClassAssassin	145299
b37c60	iClassPilgrim	2098
b37c68	iClassKnight	2102
b37c70	iClassHealer	2320
b37c78	iClassMage	67030
b37c80	iClassBard	116772
b37c88	iPlayerCustomClass	141379
b37c90	iClassPriest	145285
b37c98	iClassWarrior	145287
b37ca0	iClassBarbarian	145288
b37ca8	iClassCrusader	145289
b37cb0	iClassScout	145290
b37cb8	iClassArcher	145291
b37cc0	iClassRogue	145292
b37cc8	iClassThief	145295
b37cd0	iClassMonk	145321
b37cd8	iClassSorcerer	145324
b37ce0	iClassBattlemage	145815
b37ce8	iClassWitchhunter	145816
b37cf0	iClassSpellsword	146439
b37cf8	iClassNightblade	146440
b37d00	iClassCharactergenClass	143590
b37d08	fEssentialDeathTime	10.0
b37d10	fEssentialHealthPercentReGain	0.30000001192092896
b37d18	iNumberActorsGoThroughLoadDoorInCombat	2
b37d28	fPlayerDropDistance	100.0
b37d30	iActivatePickLength	150
b37d38	fObjectHitWeaponReach	150.0
b37d40	fRemoveExcessDeadTime	10.0
b37d48	iRemoveExcessDeadCount	15
b37d50	iRemoveExcessDeadTotalActorCount	20
b37d58	fRemoveExcessComplexDeadTime	2.5
b37d60	iRemoveExcessDeadComplexCount	3
b37d68	iRemoveExcessDeadComplexTotalActorCount	20
b37d70	fActorAnimZAdjust	1.7999999523162842
b37d78	fDeathSoundMaxDistance	1000.0
b37d80	iMerchantRespawnDay1	0
b37d88	iMerchantRespawnDay2	3
b37da0	fImpactShaderMaxDistance	5000.0
b37da8	fImpactShaderMinMagnitude	0.10000000149011612
b37db8	fMagicUnitsPerFoot	22.0
b37dd0	fMagicAreaBaseCostMult	0.15000000596046448
b37dd8	fMagicDurMagBaseCostMult	0.10000000149011612
b37de0	fMagicRangeTargetCostMult	1.5
b37df8	fMagicSpellLevelCostBase	0.0
b37e00	fMagicSpellLevelCostMult	1.0
b37e28	fMagicEnchantmentChargeBase	0.0
b37e30	fMagicEnchantmentChargeMult	1.0
b37e38	fMagicEnchantmentDrainBase	0.0
b37e40	fMagicEnchantmentDrainMult	0.25
b37e48	fMagicResistActorSkillBase	0.0
b37e50	fMagicResistActorSkillMult	-0.0024999999441206455
b37e58	fMagicResistTargetWillpowerBase	0.0
b37e60	fMagicResistTargetWillpowerMult	0.004999999888241291
b37e68	fMagicDefaultTouchDistance	256.0
b37e70	fMagicAbsorbDistanceReachMult	3.0
b37e78	fMagicBoltSegmentLength	300.0
b37e80	fMagicBoltDuration	1.5
b37e88	fMagicProjectileMaxDistance	10000.0
b37e90	fMagicExplosionPowerMin	0.0
b37e98	fMagicExplosionPowerMax	100.0
b37ea0	fMagicExplosionPowerBase	100.0
b37ea8	fMagicExplosionPowerMult	0.4000000059604645
b37eb8	fMagicExplosionIncorporealMult	600.0
b37ec0	fMagicExplosionIncorporealTime	1.25
b37ec8	fMagicExplosionClutterMult	6.5
b37ed0	fMagicAreaScale	1.75
b37ed8	fMagicAreaScaleMax	100.0
b37ee0	fMagicAreaScaleMin	2.5
b37ee8	fMagicProjectileBaseSpeed	1000.0
b37ef0	fMagicCloudSpeedBase	750.0
b37ef8	fMagicCloudLifeScale	0.5
b37f00	fMagicCloudSpeedScale	0.75
b37f08	fMagicCloudSizeScale	2.0
b37f10	fMagicCloudSlowdownRate	0.20000000298023224
b37f18	fMagicCloudFindTargetTime	0.25
b37f20	fMagicCloudDurationMin	5.0
b37f28	fMagicCloudAreaMin	1.0
b37f48	fFatigueCastMult	0.0
b37f50	fMagicArmorPenaltyMin	0.05000000074505806
b37f58	fMagicArmorPenaltyMax	0.30000001192092896
b37f70	fWortcraftStrChanceDenom	4.0
b37f78	fWortcraftStrCostDenom	10.0
b37f80	fWortalchmult	1.0
b37f88	fWortStrMult	0.20000000298023224
b37f90	fWortcraftFatigueMag	5.0
b37f98	fMagicSunDamageBaseDamage	2.0
b37fa0	fMagicSunDamageWaterScale	0.20000000298023224
b37fa8	fMagicSunDamageSunHiddenScale	0.20000000298023224
b37fb0	fMagicSunDamageMinWeather	0.0
b37fb8	fMagicSunDamageScreenGlowMult	3.0
b37fc0	fMagicSunDamageScreenGlowRateUp	1.0
b37fc8	fMagicSunDamageScreenGlowRateDown	1.0
b37fd0	fMagicSunDamagePainTimer	999999995904.0
b37fd8	fMagicSunDamagePainInitialDelay	2.0
b37ff0	fAlchemyGoldMult	1.0
b37ff8	fItemPointsMult	1.0
b38000	fMagicPlayerMinimumInvisibility	0.10000000149011612
b38008	iMagicLightMaxCount	4
b38010	fMagicLightForwardOffset	22.0
b38028	fMagicTelekinesisMoveBase	50.0
b38030	fMagicTelekinesisMoveAccelerate	400.0
b38038	fMagicTelekinesisMoveMax	1000.0
b38040	fMagicTelekinesisDistanceMin	48.0
b38048	fMagicTelekinesisThrow	1000.0
b38050	fMagicTelekinesisSpringDamping	0.5
b38058	fMagicTelekinesisSpringElasticity	0.07500000298023224
b38060	fMagicTelekinesisObjectDamping	0.949999988079071
b38068	fMagicTelekinesisMaxForce	1000.0
b38070	fMagicTelekinesisComplexSpringDamping	0.8999999761581421
b38078	fMagicTelekinesisComplexSpringElasticity	0.10000000149011612
b38080	fMagicTelekinesisComplexObjectDamping	0.699999988079071
b38088	fMagicTelekinesisComplexMaxForce	1000.0
b380a0	fMagicNightEyeAmbient	0.75
b380d0	fMagicLevelMagnitudeMult	0.25
b380d8	fMagicDispelMagnitudeMult	5.0
b380e0	fMagicCEEnchantMagOffset	5.0
b380e8	fMagicDiseaseTransferBase	0.0
b380f8	fMagicTrackingLimit	3.0
b38100	fMagicTrackingLimitComplex	1.0
b38108	fMagicTrackingMultBall	1.0
b38110	fMagicTrackingMultBolt	0.5
b38118	fMagicTrackingMultFog	1.0
b38120	fShockBoltsLength	1024.0
b38128	fShockBoltsRadius	48.0
b38130	fShockBoltsRadiusStrength	3.0
b38138	fShockBoltSmallWidth	3.0
b38140	fShockBoltGrowWidth	1.0
b38148	iShockNumBolts	8
b38150	fShockCastVOffset	-5.0
b38158	fShockCoreColorR	1.0
b38160	fShockCoreColorG	1.0
b38168	fShockCoreColorB	1.0
b38170	fShockGlowColorR	0.0
b38178	fShockGlowColorG	0.6000000238418579
b38180	fShockGlowColorB	1.0
b38188	iShockSegmentsPerBolt	25
b38190	fShockSegmentLength	32.0
b38198	fShockSegmentVariance	20.0
b381a0	iShockSubSegments	1
b381a8	fShockSubSegmentVariance	0.0
b381b0	iShockBranchNumBolts	3
b381b8	fShockBranchBoltsRadius	24.0
b381c0	fShockBranchBoltsRadiusStrength	3.0
b381c8	iShockBranchSegmentsPerBolt	50
b381d0	fShockBranchSegmentLength	32.0
b381d8	fShockBranchSegmentVariance	20.0
b381e0	fSubSegmentVariance	0.0
b381e8	fShockBranchLifetime	1.0
b381f0	iShockDebug	0
b381f8	fAbsorbBoltsRadius	5.0
b38200	fAbsorbBoltsRadiusStrength	3.0
b38208	fAbsorbSegmentVariance	7.0
b38210	fAbsorbTortuosityVariance	2.0
b38218	fAbsorbBoltSmallWidth	7.0
b38220	fAbsorbBoltGrowWidth	0.0
b38228	iAbsorbNumBolts	1
b38260	fAbsorbMoveSpeed	-500.0
b38268	fAbsorbSegmentLength	10.0
b38278	fScrollCostMult	0.5
b38280	iMaxPlayerSummonedCreatures	1
b38288	iMagnitudeLevelAffectsAll	25
b38290	fReflectedAbsorbChanceReduction	0.5
b38298	sPlural	(s)
b382b8	sEquipItemOnPlayer	was equipped on the player
b382c8	sQuestAddedText	Quest added
b382d0	sQuestCompletedText	Quest completed
b382d8	sQuestUpdatedText	Quest updated
b382e0	sTopicAddedText	New topic
b382e8	sSwitch	Make this my active quest
b382f0	sContinue	Continue
b382f8	sTitleText	You have ascended to level
b38300	sLevelUp2	You realize that all your life you have been coasting along as if you were in a dream. Suddenly, facing the trials of the last few days, you have come alive.
b38308	sLevelUp3	You realize that you are catching on to the secret of success. It's just a matter of concentration.
b38318	sLevelUp5	Everything you do is just a bit easier, more instinctive, more satisfying. It is as though you had suddenly developed keen senses and instincts.
b38328	sLevelUp7	You resolve to continue pushing yourself. Perhaps there's more to you than you thought.
b38330	sLevelUp8	The secret does seem to be hard work, yes, but it's also a kind of blind passion, an inspiration.
b38338	sLevelUp9	So that's how it works. You plod along, putting one foot before the other, look up, and suddenly, there you are. Right where you wanted to be all along.
b38340	sLevelUp10	You woke today with a new sense of purpose. You're no longer afraid of failure. Failure is just an opportunity to learn something new.
b38358	sLevelUp13	It's the most amazing thing. Yesterday it was hard, and today it is easy. Just a good night's sleep, and yesterday's mysteries are today's masteries.
b38360	sLevelUp14	Today you wake up, full of energy and ideas, and you know, somehow, that overnight everything has changed. What a difference a day makes.
b38370	sLevelUp16	You've been trying too hard, thinking too much. Relax. Trust your instincts. Just be yourself. Do the little things, and the big things take care of themselves.
b383a8	sSkillIncreased	skill increased
b383b0	sSkillDecreased	skill decreased
b383b8	sMeditate	You should rest and meditate on what you've learned.
b383c0	sCantRaiseAnyAttributes	Perfection cannot be improved upon. Your attributes are as high as they can go.
b383c8	sGoverningAttribute	Governing Attribute: 
b383d0	sSkillLevel	Level: 
b383d8	sClassSpecialization	Specialization: 
b383e0	sLevelPopUpText	To increase your level, make progress learning your class's major skills.
b383e8	sMiscGameDaysPlayed	Days Passed:
b383f0	sMiscInfamy	Infamy:
b383f8	sMiscFame	Fame:
b38400	sMiscBounty	Bounty:
b38410	sMiscNumMurders	Murders: 
b38418	sMiscNumKills	Creatures Killed: 
b38420	sMiscNumPersonKills	People Killed: 
b38428	sMiscNumLocksPicked	Locks Picked: 
b38430	sMiscHighLockLevel	Highest Lock Level Picked: 
b38438	sMiscNumPicksBroken	Lockpicks Broken: 
b38440	sMiscDaysJailed	Days Jailed: 
b38448	sMiscNumThefts	Items Stolen: 
b38450	sMiscNumTrespasses	Trespasses: 
b38458	sMiscNumAssaults	Assaults: 
b38460	sMiscNumPocketsPicked	Items Pickpocketed: 
b38468	sMiscLargestBounty	Largest Bounty: 
b38470	sMiscNumHorsesStolen	Horses Stolen: 
b38480	sMiscSoulsTrapped	Souls Trapped: 
b38488	sMiscPotionsMade	Potions Made: 
b38490	sMiscNoviceSkills	Novice Skills: 
b38498	sMiscApprenticeSkills	Apprentice Skills: 
b384a0	sMiscJourneymanSkills	Journeyman Skills: 
b384a8	sMiscExpertSkills	Expert Skills: 
b384b0	sMiscMasterSkills	Master Skills: 
b384b8	sMiscTrainingSessions	Training Sessions: 
b384c0	sMiscSkillAdvances	Skill Increases: 
b384c8	sMiscHoursSlept	Hours Slept: 
b384d0	sMiscHoursWaited	Hours Waited: 
b384d8	sMiscJokesTold	Jokes Told: 
b384e0	sMiscDiseasesContracted	Diseases Contracted: 
b384e8	sMiscPeopleFedOn	Necks Bitten: 
b384f0	sMiscNumBooksRead	Books Read: 
b384f8	sMiscNumSkillBooksRead	Skill Books Read: 
b38500	sMiscIngredientsEaten	Ingredients Eaten: 
b38508	sMiscOblivionGatesShut	Oblivion Gates Shut: 
b38510	sMiscHorsesOwned	Horses Owned: 
b38518	sMiscHousesOwned	Houses Owned: 
b38520	sMiscStoresInvestedIn	Stores Invested In: 
b38528	sMiscDaysAsAVampire	Days as a Vampire: 
b38530	sMiscTimesCured	Times Cured: 
b38538	sMiscNirnrootsFound	Nirnroots Found: 
b38540	sMiscActiveQuests	Active Quests: 
b38548	sMiscQuestsCompleted	Quests Completed: 
b38550	sMiscArtifactsFound	Artifacts Found: 
b38558	sCantEquipBrokenItem	Broken items cannot be equipped until they have been repaired.
b38560	sCantRemoveWornItem	Unable to remove the worn item.
b38568	sDropQuestItemWarning	You cannot remove Quest Items from your Inventory.
b38588	sScrollEquipped	 equipped.
b385b0	sSpeedDescription	Need a gamesetting description.
b385d0	sSort	Sort
b385d8	sCombatName	Combat
b385e0	sMagicName	Magic
b385e8	sStealthName	Stealth
b38608	sCombatImage	Menus\Level_up\class_creation\class_creation_warrior.dds
b38610	sMagicImage	Menus\Level_up\class_creation\class_creation_mage.dds
b38618	sStealthImage	Menus\Level_up\class_creation\class_creation_thief.dds
b38620	sSlotsFull	You have already made the maximum number of selections.
b38628	sCustomClassDefaultName	Adventurer
b38648	sCreate	Create
b38650	sReplace	Replace
b38658	sClassMenuPrompt	Enter a name for your custom class:
b38660	sConfirmChoice1	Are you sure you want to be a
b38668	sConfirmChoice2	Are you sure you want to be an
b38670	sConfirmBirthsign1	Are you sure you want to be born under the sign of
b38678	sSummonedCreatureFit	The Summoned Creature is not able to fit in summoned area.
b38680	fInventoryDropTimer	0.5
b38688	iInventoryAskQuantityAt	3
b386b0	sNoLockPickIfCrimeAlert	You can't pick a lock while being pursued by guards.
b386b8	sAutoSaveDisabledDueToLackOfSpace	Save location full. Disabling Autosave.
b386c0	sSaveGameContentIsMissing	This save relies on content that is no longer present. Some objects may no longer be available. Continue Loading?
b386c8	sSaveGameDeviceError	There was an error accessing the device.  Please try again.
b386d0	sSaveGameOutOfDiskSpace	%s does not have sufficent disk space available.  Please select another device or delete some of your existing data.
b386d8	sSaveNotAvailable	That save is no longer available.
b386e0	sMenuDisplayXBoxSaveMessage	Saving content. Please don't turn off your console.
b386e8	sMenuDisplayShortXBoxSaveMessage	Saving...
b386f0	sMenuDisplaySave	Save
b386f8	sMenuDisplayPlayTime	Play Time
b38700	sMenuDisplayNoSaves	No saved games.
b38708	sMenuDisplayNewSave	New Save
b38710	sMenuDisplayQuicksaveName	Quicksave
b38718	sMenuDisplayAutosaveName	Autosave
b38720	sMenuDisplayLevelString	Level
b38728	sMenuDisplayUnknownLocationString	Unknown Location
b38730	sMenuDisplayDayString	Day
b38738	sSaveGameNoMasterFilesFound	None of the master files used in this save game are loaded.  Returning to game.
b38740	sSaveGameIsCorrupt	The save game is corrupt.  Returning to game.
b38748	sSaveGameNoLongerAvailable	The save game is no longer available.  Returning to game.
b38750	sSaveGameCorruptMenuMessage	The save game is corrupt and cannot be loaded.
b38758	sSaveOverSaveGame	Are you sure you want to overwrite this save game?
b38760	sDeleteSaveGame	Are you sure you want to delete this save game?
b38768	sLoadFromMainMenu	Are you sure you want to load this game?
b38770	sContinueLastSave	Continue from your last saved game?
b38778	sStartNewGame	Start new game?
b38788	sCantSaveNow	You cannot save right now.
b38790	sQuickSaving	Quicksaving...
b38798	sQuickLoading	Quickloading...
b387a0	sCantQuickSave	You can't Quicksave while the game is paused.
b387a8	sCantQuickLoad	You can't Quickload while the game is paused.
b387b0	sFileNotFound	File does not exist
b387b8	sAutoSaving	Autosaving...
b387c0	sAutoLoading	Autoloading...
b387c8	sNewGame	New Game
b387d0	sSaveSuccessful	Save successful.
b387d8	sSaveFailed	Save failed.
b387e0	sDeleteSuccessful	Save game deleted.
b387e8	sDeviceRemoved	The save device you selected is no longer available.  You will need to select a new device the next time you save.  Until then, Autosave is disabled.
b387f0	sNoDeviceSelected	You have not selected a storage device.  You will need to select one before you can save.  Until then, Autosave is disabled.
b387f8	sRestartToUseNewContent	New content has been added.  You will need to restart to use this content.  All unsaved progress will be lost.
b38800	sYesRestart	Yes, restart the game.
b38808	sNoRestart	No, keep playing.
b38810	sCorruptContentMessage	Some of your downloaded content is corrupt and could not be loaded.
b38818	sRestartToUseProfileContent	In order to use the downloaded content associated with this profile, you will need to restart.
b38820	sRestartBecauseContentRemoved	The game must restart now because downloaded content has been removed.
b38828	sNoProfileSelected	You have not signed in to a Gamer Profile.  You will need to sign in to a Gamer Profile and then select a storage device before you can save.  Until then, Autosave is disabled.
b38830	sLoadingContentMessage	Loading extra content. Please wait.
b38838	sFindingContentMessage	Looking for content.  Please wait.
b38840	sConfirmRepair	Repair this item for
b38848	sRepairAll	Repair all
b38850	sConfirmRepairAll	Repair all items for
b38858	sConfirmRecharge	Recharge this item for
b38878	sNoItemsToRecharge	You have no items that need to be recharged.
b38880	sNoRepairMagic	Only a journeyman armorer or higher may repair magic items.
b38888	sWelkyndStoneMessage	You have used a Welkynd Stone's power to restore your magicka, and now it is gone.
b38898	sFilter	Filter
b388a0	sViewAll	View All
b388a8	sAll	All
b388b0	sPoisonNoWeaponMessage	You must first equip a weapon to poison it.
b388b8	sPoisonAlreadyPoisonedMessage	The current weapon is already poisoned.
b388c0	sPoisonConfirmMessage	Do you want to poison the 
b388c8	sPoisonBowConfirmMessage	Do you want to poison your next shot with the 
b388d0	sPoisonStaffsNotAllowedMessage	Staffs cannot be poisoned.
b388e0	sPotionFailed	Your potion failed and your ingredients were lost
b388e8	sPotionSucceded	You have created a new potion
b388f0	sMaxPotionsExceeded	You cannot drink any more potions right now.
b388f8	sAddIngredient	Add Ingredient
b38900	sNamePotion	Name Potion
b38910	sKnownEffects	Known Effects
b38918	sAddedEffects	Added Effects
b38920	sCloseButton	Close
b38928	sAutoAttempt	Auto Attempt
b38930	sMagnitudeText	Magnitude
b38938	sDurationText	Duration
b38940	sLockLevelText	Lock Level
b38948	sMagnitudeIsLevelText	Target Level
b38950	sAreaText	Area
b38958	sRangeText	Range
b38960	sSelfRange	Self
b38968	sTargetRange	Target
b38970	sTouchRange	Strike
b38978	sSpellmakingRequire	Requires
b38980	sSpellmakingRequire2	skill of
b38988	sSkillLevelTooLow	Your skill level is not high enough to create this spell
b38990	sDuplicateName	A spell with this name already exists.
b38998	sAddAnEffect	You must add at least one effect in order to create a spell.
b389a0	sMissingSpellName	You must first enter a valid name for this spell.
b389a8	sSpellmakingSuccess	Congratulations!  You have created a new spell.
b389b0	sNoItem	You must first select an item to enchant.
b389c0	sNoFX	You need to add at least one effect in order to create an enchantment.
b389d0	sNoName	You must first enter a valid name for this enchantment.
b389d8	sNoCharge	The enchanted item does not have enough charge.
b389e0	sEnchantmentSuccess	Congratulations!  You have created a new enchanted item.
b389e8	sAttributeText	Attribute
b389f0	sSkillText	Skill
b389f8	sEffectAlreadyAdded	Effect has already been added.  Edit the effect instead.
b38a00	sConfirmBuySpell	Are you sure you want to buy
b38a10	sNotEnoughRoomWarning	You do not have enough room to drop this object.
b38a18	sNoJumpWarning	You can not drop objects while in the air.
b38a28	sAnimationCanNotEquipArmor	You cannot change armor while attacking.
b38a30	sCantEquipGeneric	You cannot equip this item.
b38a40	sCantUnequipGeneric	You cannot unequip this item.
b38a50	sHeavyArmorNoJump	Your heavy armor prevents you from jumping.
b38a58	sHeavyArmorSink	Your heavy armor is causing you to sink.
b38a80	sCanNotEquipWornEnchantment	You cannot equip this enchanted item right now.
b38a88	iAllowRechargeDuringCombat	1
b38a90	iAllowRepairDuringCombat	0
b38a98	iAllowAlchemyDuringCombat	0
b38aa0	sNoSleepTrespass	You cannot sleep while trespassing.
b38ab0	sNoSitOnOwnedFurniture	You cannot sit on owned furniture.
b38ac8	sWait	Wait
b38ad0	sNoWaitInJail	You must sleep in a jail bed in order to serve your sentence.
b38ae8	sNoWaitTrespass	You cannot wait while trespassing.
b38b00	sNoWaitInAir	You cannot wait while in the air.
b38b08	sNoWaitInCell	You cannot wait in this location.
b38b10	sGetAllConfiscatedItems	You get all the items that were confiscated by the Guards.
b38b18	sNoTalkUnConscious	 is unconscious.
b38b28	sNoPickPocketAgain	 has already caught you.
b38b30	sServeTimeQuestion	Do you just want to serve your time?
b38b40	sNoFastTravelCell	You cannot fast travel from this location.
b38b50	sFastTravelHorseatGate	Your horse is stabled outside the city gate.
b38b58	sFastTravelNoTravelHealthDamage	You can't fast travel while taking health damage
b38b60	sNoFastTravelAlarm	You cannot fast travel while guards are pursuing you.
b38b68	sNPCModelBeast	Characters\_Male\SkeletonBeast.NIF
b38b70	sNPCModel	Characters\_Male\Skeleton.NIF
b38b78	sNoRace	NO RACE
b38b80	sBald	Bald
b38b88	sQuickKeyString	Hotkey
b38b90	sQuickKeySelectedString	equipped.
b38b98	sQuickKeyUnSelectedString	unequipped.
b38ba0	sQuickKeyConsumed	consumed.
b38ba8	sQuickKeyUsedString	used.
b38bb0	fQuickKeyDownTimer	0.5
b38bb8	sQuickKeyCantEquipBound	Cannot quick key bound item.
b38bc0	sMiscCharge	Charge
b38bc8	sMiscUses	Uses
b38bd0	sMiscUnknownEffect	(Unknown Effect)
b38bd8	sMiscConstantEffect	Constant Effect
b38be0	sCurrentSoul	Current Soul Level
b38be8	sArmor	Armor
b38bf8	sLoadingArea	Loading area...
b38c00	sLoadingLOD	Loading distant LOD...
b38c08	sMiscPlayerDeadMessage	Reload the current save game?
b38c10	sMiscPlayerDeadLoadOption	Reload
b38c18	sMiscPlayerDeadMenuOption	Main Menu
b38c30	sOpenedContainer	Opened the container with a key.
b38c38	sLockedContainer	Container is locked.  You need the key or a lockpick.
b38c40	sInvalidPickpocket	You cannot place items in a container while pickpocketing.
b38c48	sOutOfLockpicks	You have run out of lockpicks.
b38c50	sExitGameQuestion	Exit the game?
b38c58	sExitGameAffirm	Exit Game
b38c68	sSetMarkerQuestion	Do you want to set your marker?
b38c70	sMoveMarkerQuestion	Do you want to move your marker or remove it?
b38c78	sMoveMarker	Move It
b38c80	sLeaveMarker	Leave It
b38c88	sRemoveMarker	Remove It
b38c90	sMapMarkerNotFound	You have not found this location yet.
b38ca0	sQuitPastMainMenu	Are you sure you want to exit the game?  All unsaved progress will be lost.
b38ca8	sMainMenu	Main Menu
b38cb0	sBuy	Buy
b38cb8	sSell	Sell
b38cc0	sGiveAway	Give away
b38cc8	sMerchantNoGold	Merchant does not have enough gold.
b38cd0	sVideo	Video
b38cd8	sDownloads	Downloads
b38ce0	sVideoChange	You must exit and restart Oblivion for the new resolution to take effect.
b38ce8	sMustRestart	You must exit and restart Oblivion for changes in this setting to take effect.
b38cf0	sOk	Ok
b38cf8	sYes	Yes
b38d00	sNo	No
b38d08	sCancel	Cancel
b38d10	sFor	for
b38d18	sTo	to
b38d20	sGold	gold
b38d28	sYour	Your
b38d30	sMissingName	<Missing Name>
b38d38	sDone	Done
b38d40	sSmall	Small
b38d48	sMedium	Medium
b38d50	sLarge	Large
b38d58	sChoose	Choose
b38d60	sBack	Back
b38d68	sSteal	Steal
b38d70	sPickpocket	Pickpocket
b38d78	sSearch	Search
b38d80	sOff	Off
b38d88	sLow	Low
b38d90	sHigh	High
b38d98	sNone	None
b38da0	sOnButtonText	On
b38da8	sOffButtonText	Off
b38db0	sNotEnoughGold	You do not have enough gold.
b38db8	sOfferRefused	Offer refused
b38dc0	sStealHorse	Do you want to steal this horse?
b38dc8	sCreaturesDontYield	Creatures never accept a yield!
b38dd0	sYieldAccepted	accepts your yield.
b38dd8	sYieldRejected	rejects your yield!
b38de0	sIngredientFail	 Ingredient had no effect.
b38de8	sCanNotSummonInWater	Can't summon while in water
b38df0	sSoulCaptured	You have captured a soul!
b38df8	sContractedDisease	You have contracted
b38e00	sAttributeDamaged	has been damaged
b38e08	sAttributeDrained	is being drained
b38e10	sDefaultMessage	DEFAULT MESSAGE TEXT
b38e28	fDispositionReduction	3000.0
b38e40	fBribeCostCurve	1.5
b38e48	fBribeNPCLevelMult	0.10000000149011612
b38e50	iBribeAmountMax	10000
b38e58	fPersuasionReactionLove	100.0
b38e60	fPersuasionReactionLike	50.0
b38e78	fPersuasionReactionHatePerk	-100.0
b38e80	iPersuasionMaxDisp	65
b38e88	fBribeSpeechcraftMult	0.029999999329447746
b38e90	sCantChangeResolution	You must close your current game to change resolutions.
b38e98	sMagicAlreadyFull	Because your Magicka is at maximum, the Welkynd Stone remains charged.
b38ea0	sMagicEffectResisted	effect resisted
b38ea8	sGotAwayWithStealing	got away with stealing
b38eb0	sButton	Button
b38eb8	sLook	Look
b38ec0	sMove	Move
b38ec8	sNoDevice	No active devices were detected
b38ed8	sButtonLocked	That button cannot be remapped
b38ee0	sControlsMenuInstructions1	Press the
b38ee8	sControlsMenuInstructions2	button you want mapped to this action.
b38ef0	sControlsMenuConfirmReset1	Reset all
b38ef8	sControlsMenuConfirmReset2	mappings to their default values
b38f00	sXBox360Controller	Xbox 360 Controller
b38f08	sSuccessfulSneakAttackMain	Sneak attack for 
b38f18	sPCControlsTextPrefix	push
b38f20	sPCControlsTextNone	assign a button in the Controls menu
b38f28	sEntryInstructions1	Enter a name for the
b38f30	sEntryInstructions2	you are trying to create.
b38f38	sPotion	potion
b38f40	sClass	class
b38f48	sEnchantedItem	enchanted item
b38f50	sPlayer	player
b38f58	sSpell	spell
b38f60	sTheElderScrolls	The Elder Scrolls
b38f68	sOblivionCaps	OBLIVION
b38f70	sMain	Main
b38f78	sRace	Race
b38f80	sFace	Face
b38f88	sHair	Hair
b38f90	sEyes	Eyes
b38f98	sAge	Age
b38fa0	sComplexion	Complexion
b38fa8	sGender	Gender
b38fb0	sRaceDescription	Race Description
b38fb8	sStyle	Style
b38fc0	sRed	Red
b38fc8	sGreen	Green
b38fd0	sBlue	Blue
b38fd8	sLength	Length
b38fe0	sShape	Shape
b38fe8	sTone	Tone
b38ff0	sRandom	Random
b38ff8	sReset	Reset
b39000	sGeneralFace	General(Face)
b39008	sBrow	Brow
b39010	sCheeks	Cheeks
b39018	sChin	Chin
b39020	sForehead	Forehead
b39028	sJaw	Jaw
b39030	sMouth	Mouth
b39038	sNose	Nose
b39040	sGeneralSkin	General(Skin)
b39048	sSkin	Skin
b39050	sBeard	Beard
b39058	sEyebrows	Eyebrows
b39060	sMouthLips	Mouth(Lips)
b39068	sLips	Lips
b39070	sFacebrow	Face brow/nose/chin ratio
b39078	sFaceforehead	Face forehead/sellion/nose ratio
b39080	sFaceheavy	Face heavy/light
b39088	sFaceround	Face round/gaunt
b39090	sFacethin	Face thin/wide
b39098	sBrowRidge	Brow Ridge high/low
b390a0	sBrowRidgeInner	Brow Ridge Inner up/down
b390a8	sBrowRidgeOuter	Brow Ridge Outer up/down
b390b0	sCheekboneslow	Cheekbones low/high
b390b8	sCheekbonesshallow	Cheekbones shallow/pronounced
b390c0	sCheekbonesthin	Cheekbones thin/wide
b390c8	sCheeksconcave	Cheeks concave/convex
b390d0	sCheeksround	Cheeks round/gaunt
b390d8	sChinforward	Chin forward/backward
b390e0	sChinpronounced	Chin pronounced/recessed
b390e8	sChinretracted	Chin retracted/jutting
b390f0	sChinshallow	Chin shallow/deep
b390f8	sChinsmall	Chin small/large
b39100	sChintall	Chin tall/short
b39108	sChinwide	Chin wide/thin
b39110	sEyesdown	Eyes down/up
b39118	sEyessmall	Eyes small/large
b39120	sEyestilt	Eyes tilt inward/outward
b39128	sEyestogether	Eyes together/apart
b39130	sForeheadsmall	Forehead small/large
b39138	sForeheadtall	Forehead tall/short
b39140	sForeheadtilt	Forehead tilt forward/back
b39148	sJawretracted	Jaw retracted/jutting
b39150	sJawwide	Jaw wide/thin
b39158	sJawNeck	Jaw-Neck slope high/low
b39160	sJawline	Jawline concave/convex
b39168	sMouthdrawn	Mouth drawn/pursed
b39170	sMouthhappy	Mouth happy/sad
b39178	sMouthhigh	Mouth high/low
b39180	sMouthlipsdeflated	Mouth lips deflated/inflated
b39188	sMouthlipslarge	Mouth lips large/small
b39190	sMouthlipspuckered	Mouth lips puckered/retracted
b39198	sMouthprotruding	Mouth protruding/retracted
b391a0	sMouthtilt	Mouth tilt up/down
b391a8	sMouthunderbite	Mouth underbite/overbite
b391b0	sMouthChin	Mouth-Chin distance short/long
b391b8	sNosebridgeshallow	Nose bridge shallow/deep
b391c0	sNosebridgeshort	Nose bridge short/long
b391c8	sNosedown	Nose down/up
b391d0	sNoseflat	Nose flat/pointed
b391d8	sNosenostriltilt	Nose nostril tilt down/up
b391e0	sNosenostrilssmall	Nose nostrils small/large
b391e8	sNosenostrilswide	Nose nostrils wide/thin
b391f0	sNoseregion	Nose region concave/convex
b391f8	sNoseselliondown	Nose sellion down/up
b39200	sNosesellionshallow	Nose sellion shallow/deep
b39208	sNosesellionlower	Nose sellion lower shallow/deep
b39210	sNosesellionthin	Nose sellion thin/wide
b39218	sNoseshort	Nose short/long
b39220	sNosetilt	Nose tilt down/up
b39228	sSkinflushed	Skin flushed/pale
b39230	sSkinshade	Skin shade dark/light
b39238	sSkintintorange	Skin tint orange/blue
b39240	sSkintintpurple	Skin tint purple/yellow
b39248	sCheekblush	Cheek blush light/red
b39250	sBeardflushed	Beard flushed/pale
b39258	sBeardlight	Beard light/dark
b39260	sBeardcheeks	Beard cheeks light/dark
b39268	sBeardcircle	Beard circle light/dark
b39270	sBeardgoatee	Beard goatee light/dark
b39278	sBeardmoustache	Beard moustache light/dark
b39280	sEyesocketsbruised	Eye sockets bruised/bright
b39288	sEyesocketsdark	Eye sockets dark/light
b39290	sEyelidslight	Eyelids light/dark
b39298	sEyelidspale	Eyelids pale/red
b392a0	sEyeliner	Eyeliner light/dark
b392a8	sEyeshadow	Eyeshadow light/dark
b392b0	sEyesdark	Eyes dark brown/light blue
b392b8	sEyeswhites	Eyes whites dim/bright
b392c0	sEyebrowsdark	Eyebrows dark/light
b392c8	sEyebrowslow	Eyebrows low/high
b392d0	sEyebrowsthick	Eyebrows thick/thin
b392d8	sEyebrowsvery	Eyebrows very thin/thick
b392e0	sEyebrowslower	Eyebrows lower light/dark
b392e8	sEyebrowsouter	Eyebrows outer light/dark
b392f0	sEyebrowsuppert	Eyebrows upper dark/light
b392f8	sLipsflushed	Lips flushed/pale
b39300	sLipstickdarkred	Lipstick dark red/light blue
b39308	sLipstickdarkblue	Lipstick dark blue/light red
b39310	sNasolabiallines	Naso labial lines light/dark
b39318	sNares	Nares small/large
b39320	sEyesTex	Eye shades
b39328	sNoseTex	Nose shades
b39330	sColor	Hair Color
b393b8	iHairColor00	8289918
b393c0	iHairColor01	3618617
b393c8	iHairColor02	2039585
b393d0	iHairColor03	4289146
b393d8	iHairColor04	4680837
b393e0	iHairColor05	3557724
b393e8	iHairColor06	3360589
b393f0	iHairColor07	2830157
b393f8	iHairColor08	2965094
b39400	iHairColor09	4287105
b39408	iHairColor10	1000298
b39410	iHairColor11	1974080
b39418	iHairColor12	2958114
b39420	iHairColor13	2239537
b39428	iHairColor14	7237230
b39430	iHairColor15	5400188
b39438	sNoNameCharacter	You must first enter a valid name.
b39440	sEnterName	Enter character name.
b39448	sResetFace	Reset face?
b39450	sRandomizeFace	Randomize face?
b39458	sJournalTitleActive	Active Quest
b39460	sJournalTitleCurrent	Current Quests
b39468	sJournalTitleCompleted	Completed Quests
b39470	sJournalTitleCompletedDetails	Completed Quest Detail
b39478	sDownloadsAvailable	New Content Available
b39480	sOldDownloadsAvailable	View Available Content
b39488	sDownloadsNotAvail	No New Content Available
b394a0	fLockPickAutoOffset	-4.0
b394b0	sVampireFeed	Feed
b394b8	sVampireTalk	Talk
b394c0	sNoEatQuestItem	You can not eat quest items.
b394c8	iQuickKeyIgnoreMillis	150
b394d0	sPauseText	Pause
b394d8	sCustomColor	Custom color
b394e0	sMapMarkerAdded	Map marker added.
b394e8	sNoMoreFollowers	You have too many followers.
b394f0	fDefaultNoticeTextDisplayTime	0.5
b394f8	fNoticeTextTimePerCharacter	0.07999999821186066
b39500	sMakeDefaults	Make these your default settings?
b39508	sSigilStoneCharge	Charge:
b39510	sSigilStoneConstantEffect	Constant effect.
b39518	sSpellEffectiveness	Spell effectiveness
b39520	sMale	Male
b39528	sFemale	Female
b39534	fEnchantPettyLimit	15.0
b39538	fEnchantLesserLimit	25.0
b3953c	fEnchantCommonLimit	40.0
b39540	fEnchantGreaterLimit	60.0
b39544	fEnchantGrandLimit	85.0
b39548	sDeviceKeyboard	Keyboard
b3954c	sDeviceMouse	Mouse
b39550	sDeviceJoystick	Joystick
b39554	sMouseLeftButton	L-Button
b39558	sMouseRightButton	R-Button
b3955c	sMouseMiddleButton	Wheel
b39560	sMouseButton3	Button 3
b39564	sMouseButton4	Button 4
b39568	sMouseButton5	Button 5
b3956c	sMouseButton6	Button 6
b39570	sMouseButton7	Button 7
b39574	sMouseButton8	Button 8
b3957c	sKBEsc	Esc
b39580	sKB1	1
b39584	sKB2	2
b39588	sKB3	3
b3958c	sKB4	4
b39590	sKB5	5
b39594	sKB6	6
b39598	sKB7	7
b3959c	sKB8	8
b395a0	sKB9	9
b395a4	sKB0	0
b395a8	sKBMinus	-
b395ac	sKBEquals	=
b395b0	sKBBack	Backspace
b395b4	sKBTab	Tab
b395b8	sKBQ	Q
b395bc	sKBW	W
b395c0	sKBE	E
b395c4	sKBR	R
b395c8	sKBT	T
b395cc	sKBY	Y
b395d0	sKBU	U
b395d4	sKBI	I
b395d8	sKBO	O
b395dc	sKBP	P
b395e0	sKBLBracket	[
b395e4	sKBRBracket	]
b395e8	sKBReturn	Enter
b395ec	sKBLControl	L-Ctrl
b395f0	sKBA	A
b395f4	sKBS	S
b395f8	sKBD	D
b395fc	sKBF	F
b39600	sKBG	G
b39604	sKBH	H
b39608	sKBJ	J
b3960c	sKBK	K
b39610	sKBL	L
b39614	sKBSemicolon	;
b39618	sKBApostrophe	'
b3961c	sKBTilde	~
b39620	sKBLShift	L-Shift
b39624	sKBBackslash	\
b39628	sKBZ	Z
b3962c	sKBX	X
b39630	sKBC	C
b39634	sKBV	V
b39638	sKBB	B
b3963c	sKBN	N
b39640	sKBM	M
b39644	sKBComma	,
b39648	sKBPeriod	.
b3964c	sKBSlash	/
b39650	sKBRShift	R-Shift
b39654	sKBMultiply	Pad *
b39658	sKBLMenu	L-Alt
b3965c	sKBSpace	Space
b39660	sKBCapital	Caps
b39664	sKBF1	F1
b39668	sKBF2	F2
b3966c	sKBF3	F3
b39670	sKBF4	F4
b39674	sKBF5	F5
b39678	sKBF6	F6
b3967c	sKBF7	F7
b39680	sKBF8	F8
b39684	sKBF9	F9
b39688	sKBF10	F10
b3968c	sKBNumlock	Num
b39690	sKBScroll	Scroll
b39694	sKBNumpad7	Pad 7
b39698	sKBNumpad8	Pad 8
b3969c	sKBNumpad9	Pad 9
b396a0	sKBSubtract	Pad -
b396a4	sKBNumpad4	Pad 4
b396a8	sKBNumpad5	Pad 5
b396ac	sKBNumpad6	Pad 6
b396b0	sKBAdd	Pad +
b396b4	sKBNumpad1	Pad 1
b396b8	sKBNumpad2	Pad 2
b396bc	sKBNumpad3	Pad 3
b396c0	sKBNumpad0	Pad 0
b396c4	sKBDecimal	Pad .
b396d0	sKBOEM102	<>
b396d4	sKBF11	F11
b396d8	sKBF12	F12
b39708	sKBF13	F13
b3970c	sKBF14	F14
b39710	sKBF15	F15
b39744	sKBABNTC1	/
b39770	sKBABNTC2	Pad .
b397ac	sKBNumPadEquals	Pad =
b397b8	sKBPrevtrack	Prev
b397bc	sKBAt	@
b397c0	sKBColon	:
b397c4	sKBUnderline	_
b397cc	sKBStop	Stop
b397d4	sKBUnlabeled	Unlabeled
b397dc	sKBNextTrack	Next
b397e8	sKBNumPadEnter	Pad Enter
b397ec	sKBRControl	R-Ctrl
b397f8	sKBMute	Mute
b397fc	sKBCalculator	Calc
b39800	sKBPlayPause	Play
b39808	sKBMediaStop	Stop
b39830	sKBVolumeDown	Vol -
b39838	sKBVolumeUp	Vol +
b39840	sKBWebHome	Web
b39844	sKBNumPadComma	Pad ,
b3984c	sKBDivide	Pad /
b39854	sKBSysRq	PrntScrn
b39858	sKBRMenu	R-Alt
b3988c	sKBPause	Pause
b39894	sKBHome	Home
b39898	sKBUp	Up
b3989c	sKBPrior	PgUp
b398a4	sKBLeft	Left
b398ac	sKBRight	Right
b398b4	sKBEnd	End
b398b8	sKBDown	Down
b398bc	sKBNext	PgDn
b398c0	sKBInsert	Insert
b398c4	sKBDelete	Delete
b398e4	sKBLWin	LWin
b398e8	sKBRWin	RWin
b398ec	sKBApps	Apps
b398f0	sKBPower	Power
b398f4	sKBSleep	Sleep
b39904	sKBWake	Wake
b3990c	sKBWebSearch	Search
b39910	sKBWebFavorites	Fav
b39914	sKBWebRefresh	Refresh
b39918	sKBWebStop	Web Stop
b3991c	sKBWebForward	Web ->
b39920	sKBWebBack	Web <-
b39924	sKBMyComputer	My Comp
b39928	sKBMail	Mail
b3992c	sKBMediaSelect	Select
b39930	sJoyUp	Up
b39934	sJoyUpRight	Up-Rt
b39938	sJoyRight	Right
b3993c	sJoyDownRight	Dn-Rt
b39940	sJoyDown	Down
b39944	sJoyDownLeft	Dn-Left
b39948	sJoyLeft	Left
b3994c	sJoyUpLeft	Up-Left
b39950	sXboxDPadY	tilt the D-Pad up or down
b39954	sXboxDPadUp	tilt the D-Pad up
b39958	sXboxDPadDown	tilt the D-Pad down
b3995c	sXboxDPadX	tilt the D-Pad left or right
b39960	sXboxDPadRight	tilt the D-Pad right
b39964	sXboxDPadLeft	tilt the D-Pad left
b39968	sXboxStart	press the Start button
b3996c	sXboxBack	press the Back button
b39970	sXboxLThumb	click the Left Stick
b39974	sXboxRThumb	click the Right Stick
b39978	sXboxA	press the A button
b3997c	sXboxB	press the B button
b39980	sXboxX	press the X button
b39984	sXboxY	press the Y button
b39988	sXboxRBumper	press the Right Bumper
b3998c	sXboxLBumper	press the Left Bumper
b39990	sXboxLTrigger	pull the Left Trigger
b39994	sXboxRTrigger	pull the Right Trigger
b39998	sXboxLThumbY	move the Left Stick up or down
b3999c	sXboxLThumbUp	move the Left Stick up
b399a0	sXboxLThumbDown	move the Left Stick down
b399a4	sXboxLThumbX	move the Left Stick left or right
b399a8	sXboxLThumbLeft	move the Left Stick left
b399ac	sXboxLThumbRight	move the Left Stick right
b399b0	sXboxRThumbY	move the Right Stick up or down
b399b4	sXboxRThumbUp	move the Right Stick up
b399b8	sXboxRThumbDown	move the Right Stick down
b399bc	sXboxRThumbX	move the Right Stick left or right
b399c0	sXboxRThumbLeft	move the Right Stick left
b399c4	sXboxRThumbRight	move the Right Stick right
b399c8	sXboxNone	assign a button in the Controls menu
b399d0	sUActnForward	Forward
b399d4	sUActnBack	Back
b399d8	sUActnSldleft	Slide Left
b399dc	sUActnSldright	Slide Right
b399e0	sUActnUse	Attack
b399e4	sUActnActivate	Activate
b399e8	sUActnBlock	Block
b399ec	sUActnCast	Cast
b399f0	sUActnRdyitem	Ready Weapon
b399f4	sUActnCrouch	Sneak
b399f8	sUActnRun	Run
b399fc	sUActnTogglerun	Always Run
b39a00	sUActnAutomove	Auto Move
b39a04	sUActnJump	Jump
b39a08	sUActnTogglepov	Change View
b39a0c	sUActnMenumode	Journal
b39a10	sUActnRestmenu	Wait
b39a14	sUActnQuickmenu	Quick Menu
b39a18	sUActnQuick1	Quick1
b39a1c	sUActnQuick2	Quick2
b39a20	sUActnQuick3	Quick3
b39a24	sUActnQuick4	Quick4
b39a28	sUActnQuick5	Quick5
b39a2c	sUActnQuick6	Quick6
b39a30	sUActnQuick7	Quick7
b39a34	sUActnQuick8	Quick8
b39a38	sUActnQuicksave	QuickSave
b39a3c	sUActnQuickload	QuickLoad
b39a40	sUActnGrab	Grab
b39a44	sBladeOneHand	Blade - One Hand
b39a48	sBladeTwoHand	Blade - Two Hand
b39a4c	sBluntOneHand	Blunt - One Hand
b39a50	sBluntTwoHand	Blunt - Two Hand
b39a54	sStaff	Staff
b39a58	sBow	Bow
b39a64	sTargetTypeTake	Take
b39a68	sTargetTypeOpen	Open
b39a6c	sTargetTypeSit	Sit
b39a70	sTargetTypeActivate	Activate
b39a74	sTargetTypeSleep	Sleep
b39a78	sTargetTypeRead	Read
b39a7c	sTargetTypeTalk	Talk
b39a80	sTargetTypeOpenDoor	Open
b39a84	sTargetTypeHorse	Ride
b39a88	sTargetTypeCrown	Talk
b39a8c	sTargetTypeVampire	Feed/Talk
b39a90	sTargetTypeEquip	Equip
b39a94	sTargetTypeUnequip	Unequip
b39a98	sTargetTypeDrink	Drink
b39a9c	sTargetTypeEat	Eat
b39aa0	sTargetTypeRecharge	Recharge
b39aa4	sTargetTypeBrew	Brew
b39aa8	sTargetTypeApply	Apply
b39aac	sTargetTypeRepair	Repair
b39ab8	fExpressionChangePerSec	2.0
b39ac0	fExpressionStrengthAdd	1.0
b39ad0	fBlinkDownTime	0.20000000298023224
b39ad8	fBlinkUpTime	0.17000000178813934
b39ae0	fBlinkDelayMin	1.5
b39ae8	fBlinkDelayMax	4.0
b39af0	fTrackSpeed	4.0
b39af8	fTrackXY	60.0
b39b00	fTrackMinZ	-60.0
b39b08	fTrackMaxZ	60.0
b39b10	fTrackEyeXY	28.0
b39b18	fTrackEyeZ	20.0
b39b20	fTrackDeadZoneXY	20.0
b39b28	fTrackDeadZoneZ	10.0
b39b30	fTrackFudgeXY	0.0
b39b38	fTrackFudgeZ	0.0
b39b40	fTrackJustAquiredDuration	2.0
b39e18	fTreeSizeConversion	10.0
b3a004	iCollFreq	2
b3a00c	iLowDamp	50
b3a014	iHighDamp	80
b3a01c	iUpdateGroups	5
b3a024	fUpdateInterval	0.25
b3a034	sAttributeNameStrength	Strength
b3a03c	sAttributeNameIntelligence	Intelligence
b3a044	sAttributeNameWillpower	Willpower
b3a04c	sAttributeNameAgility	Agility
b3a054	sAttributeNameSpeed	Speed
b3a05c	sAttributeNameEndurance	Endurance
b3a064	sAttributeNamePersonality	Personality
b3a06c	sAttributeNameLuck	Luck
b3a074	sDerivedAttributeNameHealth	Health
b3a07c	sDerivedAttributeNameMagicka	Magicka
b3a084	sDerivedAttributeNameFatigue	Fatigue
b3a08c	sDerivedAttributeNameEncumbrance	Encumbrance
b3a094	sSkillNameArmorer	Armorer
b3a09c	sSkillNameAthletics	Athletics
b3a0a4	sSkillNameBlade	Blade
b3a0ac	sSkillNameBlock	Block
b3a0b4	sSkillNameBlunt	Blunt
b3a0bc	sSkillNameHandToHand	Hand To Hand
b3a0c4	sSkillNameHeavyArmor	Heavy Armor
b3a0cc	sSkillNameAlchemy	Alchemy
b3a0d4	sSkillNameAlteration	Alteration
b3a0dc	sSkillNameConjuration	Conjuration
b3a0e4	sSkillNameDestruction	Destruction
b3a0ec	sSkillNameIllusion	Illusion
b3a0f4	sSkillNameMysticism	Mysticism
b3a0fc	sSkillNameRestoration	Restoration
b3a104	sSkillNameAcrobatics	Acrobatics
b3a10c	sSkillNameLightArmor	Light Armor
b3a114	sSkillNameMarksman	Marksman
b3a11c	sSkillNameMercantile	Mercantile
b3a124	sSkillNameSecurity	Security
b3a12c	sSkillNameSneak	Sneak
b3a134	sSkillNameSpeechcraft	Speechcraft
b3a13c	sTraitNameAggression	Aggression
b3a144	sTraitNameConfidence	Confidence
b3a14c	sTraitNameEnergy	Energy
b3a154	sTraitNameResponsibility	Responsibility
b3a15c	sVirtueNameBounty	Bounty
b3a164	sVirtueNameFame	Fame
b3a16c	sVirtueNameInfamy	Infamy
b3a1d4	sSkillDescArmorer	Armorer Description
b3a1dc	sSkillDescAthletics	Athletics Description
b3a1e4	sSkillDescBlade	Blade Description
b3a1ec	sSkillDescBlock	Block Description
b3a1f4	sSkillDescBlunt	Blunt Description
b3a1fc	sSkillDescHandToHand	Hand To Hand Description
b3a204	sSkillDescHeavyArmor	Heavy Armor Description
b3a20c	sSkillDescAlchemy	Alchemy Description
b3a214	sSkillDescAlteration	Alteration Description
b3a21c	sSkillDescConjuration	Conjuration Description
b3a224	sSkillDescDestruction	Destruction Description
b3a22c	sSkillDescIllusion	Illusion Description
b3a234	sSkillDescMysticism	Mysticism Description
b3a23c	sSkillDescRestoration	Restoration Description
b3a244	sSkillDescAcrobatics	Acrobatics Description
b3a24c	sSkillDescLightArmor	Light Armor Description
b3a254	sSkillDescMarksman	Marksman Description
b3a25c	sSkillDescMercantile	Mercantile Description
b3a264	sSkillDescSecurity	Security Description
b3a26c	sSkillDescSneak	Sneak Description
b3a274	sSkillDescSpeechcraft	Speechcraft Description
b3a27c	sAttributeIconStrength	Menus\Stats\stat_pop_icon_strength.dds
b3a284	sAttributeIconIntelligence	Menus\Stats\stat_pop_icon_intelligence.dds
b3a28c	sAttributeIconWillpower	Menus\Stats\stat_pop_icon_willpower.dds
b3a294	sAttributeIconAgility	Menus\Stats\stat_pop_icon_agility.dds
b3a29c	sAttributeIconSpeed	Menus\Stats\stat_pop_icon_speed.dds
b3a2a4	sAttributeIconEndurance	Menus\Stats\stat_pop_icon_endurance.dds
b3a2ac	sAttributeIconPersonality	Menus\Stats\stat_pop_icon_personality.dds
b3a2b4	sAttributeIconLuck	Menus\Stats\stat_pop_icon_luck.dds
b3a2bc	sAttributeIconSmallStrength	Menus\Level_up\attributes_icons\attributes_icon_strength.dds
b3a2c4	sAttributeIconSmallIntelligence	Menus\Level_up\attributes_icons\attributes_icon_intelligence.dds
b3a2cc	sAttributeIconSmallWillpower	Menus\Level_up\attributes_icons\attributes_icon_willpower.dds
b3a2d4	sAttributeIconSmallAgility	Menus\Level_up\attributes_icons\attributes_icon_agility.dds
b3a2dc	sAttributeIconSmallSpeed	Menus\Level_up\attributes_icons\attributes_icon_speed.dds
b3a2e4	sAttributeIconSmallEndurance	Menus\Level_up\attributes_icons\attributes_icon_endurance.dds
b3a2ec	sAttributeIconSmallPersonality	Menus\Level_up\attributes_icons\attributes_icon_personality.dds
b3a2f4	sAttributeIconSmallLuck	Menus\Level_up\attributes_icons\attributes_icon_luck.dds
b3a2fc	sDerivedAttributeIconHealth	Menus\Stats\stat_pop_icon_health.dds
b3a304	sDerivedAttributeIconMagicka	Menus\Stats\stat_pop_icon_magica.dds
b3a30c	sDerivedAttributeIconFatigue	Menus\Stats\stat_pop_icon_fatigue.dds
b3a314	sDerivedAttributeIconEncumbrance	Menus\Stats\stat_pop_icon_encumbrance.dds
b3a31c	sSkillIconArmorer	Menus\Stats\stat_pop_icon_armorer.dds
b3a324	sSkillIconAthletics	Menus\Stats\stat_pop_icon_athletics.dds
b3a32c	sSkillIconBlade	Menus\Stats\stat_pop_icon_blade.dds
b3a334	sSkillIconBlock	Menus\Stats\stat_pop_icon_block.dds
b3a33c	sSkillIconBlunt	Menus\Stats\stat_pop_icon_blunt.dds
b3a344	sSkillIconHandToHand	Menus\Stats\stat_pop_icon_hand To Hand.dds
b3a34c	sSkillIconHeavyArmor	Menus\Stats\stat_pop_icon_heavy Armor.dds
b3a354	sSkillIconAlchemy	Menus\Stats\stat_pop_icon_alchemy.dds
b3a35c	sSkillIconAlteration	Menus\Stats\stat_pop_icon_alteration.dds
b3a364	sSkillIconConjuration	Menus\Stats\stat_pop_icon_conjuration.dds
b3a36c	sSkillIconDestruction	Menus\Stats\stat_pop_icon_destruction.dds
b3a374	sSkillIconIllusion	Menus\Stats\stat_pop_icon_illusion.dds
b3a37c	sSkillIconMysticism	Menus\Stats\stat_pop_icon_mysticism.dds
b3a384	sSkillIconRestoration	Menus\Stats\stat_pop_icon_restoration.dds
b3a38c	sSkillIconAcrobatics	Menus\Stats\stat_pop_icon_acrobatics.dds
b3a394	sSkillIconLightArmor	Menus\Stats\stat_pop_icon_light Armor.dds
b3a39c	sSkillIconMarksman	Menus\Stats\stat_pop_icon_marksman.dds
b3a3a4	sSkillIconMercantile	Menus\Stats\stat_pop_icon_mercantile.dds
b3a3ac	sSkillIconSecurity	Menus\Stats\stat_pop_icon_security.dds
b3a3b4	sSkillIconSneak	Menus\Stats\stat_pop_icon_sneak.dds
b3a3bc	sSkillIconSpeechcraft	Menus\Stats\stat_pop_icon_speechcraft.dds
b3a3c8	fTargetSearchRadius	20000.0
b3a3d0	sCrimeTypeSteal	Steal
b3a3d8	sCrimeTypePickpocket	Pickpocket
b3a3e0	sCrimeTypeTrespass	Trespass
b3a3e8	sCrimeTypeAttack	Attack
b3a3f0	sCrimeTypeMurder	Murder
b3a3f8	sCrimeTypeStealHorse	Steal Horse
b3a400	fPathPreferredPointBonus	1.0
b3a408	fPathInvalidMovementTypePenalty	20000.0
b3a410	fPathNPCWadingPenalty	5000.0
b3a418	fPathNonFishSwimmingPenalty	7500.0
b3a420	fPathWaterExitPenalty	20000.0
b3a428	fPathSpaceExitPenalty	20000.0
b3a430	fPathImpassableDoorPenalty	409600.0
b3a438	fPathMustLockpickPenalty	40960.0
b3a440	fPathMinimalUseDoorPenalty	40960.0
b3a448	fPathPointStartCheckDistance	512.0
b3a450	fPathPointWalkTime	0.20000000298023224
b3a458	fPathPointReachDistance	20.0
b3a460	fRoadPointReachDistance	500.0
b3a468	fPathPointForceAngleSnapDistance	100.0
b3a470	fPathPointZDistanceAllowance	128.0
b3a478	fPathPointReachDistanceError	10.0
b3a480	fPathPointTurnDistanceExterior	50.0
b3a488	fPathPointTurnDistanceInterior	50.0
b3a490	fPathPointMaxAngleDeltaTurnSpeedScalar	0.5
b3a498	fPathPointFailureTimeLimit	1.0
b3a4a8	fPathAvoidanceWaitTimeLimit	1.0
b3a4b0	fPathAvoidanceObstacleCheckTimeLimit	0.10000000149011612
b3a4b8	fPathAvoidanceTimeOut	5.0
b3a4c0	fPathPointTurningSpeed	180.0
b3a4c8	fLowActorSpeedBoost	2.0
b3a4d0	sSkillLevelNovice	Novice
b3a4d8	sSkillLevelApprentice	Apprentice
b3a4e0	sSkillLevelJourneyman	Journeyman
b3a4e8	sSkillLevelExpert	Expert
b3a4f0	sSkillLevelMaster	Master
b3a4f8	iSkillApprenticeMin	25
b3a500	iSkillJourneymanMin	50
b3a508	iSkillExpertMin	75
b3a510	iSkillMasterMin	100
b3b29c	fMinCreatedArea	10.0
b3b2a4	fMaxCreatedArea	100.0
b3b2ac	fMinCreatedMag	3.0
b3b2b4	fMaxCreatedMag	100.0
b3b2bc	fMinCreatedDur	1.0
b3b2c4	fMaxCreatedDur	120.0
b3b2cc	fSigilStoneUseFactor	1.0
b3b348	fEffectTimerBeginsCountdown	60.0
b3b3d0	fSubtitleSpeachDelay	0.15000000596046448
b3b748	sNormal	Normal
b3b750	sNotSupported	is not supported when
b3b758	sTurnedOn	is turned on
b3b760	sAntiAliasing	Anti-aliasing
b3b768	sHDR	HDR
b3b770	sBloom	Bloom
b3b7c8	fActorLookForce	500.0
```

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| 1. GMST 初期化ルーチン | **`0x41BAE0`（float）/ `0x419A70`（int・文字列）の 2 ctor に集約**。各 GMST は登録スタブが `mov ecx,<slot>; call ctor` で書く | §1 | `[確定(0x41bae0)][確定(0x419a70)]` |
| 1b. ctor 呼出総数 = 登録数 | **2304**（float 992 + int/文字列 1312） | §1・§2 | `[確定]` |
| 2. global→editorID 対応 | 2304 件全件で editorID を `.rdata` から抽出、既存 s50 と global 不一致 0 | §2 | `[確定]` |
| 3. 主表 = ESM 在 | **378 件**（ESM 382 − 未登録 4） | §3 | `[確定]` |
| 4. 別表 = ESM 無 | **1926 件**（port に写さない） | §4 | `[確定]` |
| 5. v774 の 5 件 | 同一スロットへ着地（`b37670/78/80/90/98`）。再走せず引用 | §2 | `[確定(0x9ebaa0)]` |

---

## 陰性対照

- **NC-1（検出器が過剰検出しないこと／直接 store 形の不在）**: 正例 — ctor 即値 grep `call 0x41bae0` = 992、`call 0x419a70` = 1312（計 2304 = s50 行数と一致）。負例 — 存在しない ctor `call 0x41bae1` = **0 件**、`call 0x419a71` = **0 件**。さらに代表スロット `b37670` への直接 store 形 `mov DWORD PTR ds:0xb37670,…` = **0 件**（v774 §1 の「直接 store 無し」と独立に整合）。→ 検出器は実在の登録を拾い、架空のアドレス・直接 store は拾わない。

---

## 未確認

- `0x981FB4` を呼ぶ全 2944 サイトのうち ctor 直後でない 888 件（`call 0x401000`/`call 0x44d720` 等の別 ctor 直後、および global 直接初期化 `mov ds:0xb33a24,…` 近傍）の素性は本タスク範囲外。GMST 以外の登録クラスが混在する。
- 別表 1926 件のうち「真の engine GMST（f/i 名）」と「UI/その他の名前付き文字列（s 名）」の峻別は機械的（editorID 接頭辞）には行えるが、意味分類（ESM に無い理由がゲーム既定か UI か）は人間裁定が必要。
- DYN(ヒープ) 形 248 件の `b39xxx` ポインタ変数から実体スロットへの間接（起動タイミング）は実機未観測。
- ESM 側の 4 件（`fRegionGenTex*`）は EXE 未登録であり、port での扱いは本表の対象外。

---

## 来歴

- 正典: `/mnt/d/re/objdump_text.txt`（行参照）+ `/mnt/d/re/addr_index.tsv`。WSL の `D:` 9p が断線（`No such device`）のため、objdump/ESM 抽出物は Windows 側 `powershell.exe` で `/tmp/opencode/re_canon/` へ複製して走査した。バイナリ直読は同一 md5 の `/home/hirokikogarumai/zword/samples/Oblivion.exe`（`md5 cdd2f0c5eff198d4f26b7b5b54ce4930`）を使用。
- 抽出器: `/tmp/opencode/re_canon/v780_extract.py` → `v780_records.json`。突合器: `v780_build.py` → `v780_tables.json`。ESM 経路は v773 を再利用（`/mnt/d/re/v773_gmst_all.txt` を複製して使用、原本 ESM は read-only）。
- 独立検算: 既存 `tmp/re/s50_gmst_full.txt`（2304 件）と global 不一致 0、editorID 差異 0。v774 の 5 スロットと一致。
- precheck 配慮: 簡体字専用字・MSVC RTTI の `?` 落ち（`.AV…`）を書かない。
