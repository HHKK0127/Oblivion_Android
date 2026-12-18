id: v638a
title: v638 — Hair / Eyes のリストと髪色パレットの出所（#210 の RE 裁定）
claim: 判定語彙**: [確定(命令)]（命令列で確認）/ [部分確定]（命令は確認、意味は推定）/ [不確定]。
status: confirmed
kind: 裁定
targets: 0x8F0, 0xB33A98, 0xB393B8, 0x7e7e7e, 0x930, 0x254, 0x4d414e48, 0xA638E4, 0xB39338, 0xa639bc, 0xfb3, 0x00b393b8
evidence: 確定(命令), 部分確定
part: a
created: 2026-11-30
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- **対象**: `OblivionStandalone.exe`（Ghidra 12.1.4 PUBLIC / プロジェクト `OblivionRe` / program `/OblivionStandalone.exe`、language `x86:LE:32:default`、base `0x400000`、21824 関数）"}
  - {target: 0xE8, status: hypothesis, text: "### C-1-1. `[obj+0xE8]+0x8C` はどこで充填されるか `[確定(命令)]`"}
  - {target: 0xE8, status: hypothesis, text: "`[obj+0xE8]` は **RACE オブジェクト**（`obj` は `+0xE8` に race を持つアクター/chargen オブジェクト）。`race+0x8C` は **race の hair フォームのリンクリスト先頭**。"}
  - {target: 0052d800, status: hypothesis, text: "1. **RACE ローダ `FUN_0052d800`** の `case 0x4d414e48`（= \"HNAM\"、逆コンパイル 135–157 行）:"}
  - {target: 0x4d414e48, status: hypothesis, text: "case 0x4d414e48:                                   // HNAM"}
  - {target: 0x254, status: hypothesis, text: "if (((*(uint *)(param_2 + 0x254) & 3) == 0) &&    // size は 4 の倍数"}
  - {target: 0x254, status: hypothesis, text: "(uVar9 = *(uint *)(param_2 + 0x254) >> 2, uVar9 != 0)) {  // 個数 = size/4"}
  - {target: 0052b550, status: hypothesis, text: "else { FUN_0052b550(); }                      // ← race に hair を追加（site 0x52DB16）"}
  - {target: 0052b550, status: hypothesis, text: "2. **`FUN_0052b550(param_1=race, param_2=hairフォーム)`**（0x0052B550）: `piVar2 = (int *)(param_1 + 0x8c)` を辿り、`*(int *)(iVar1 + 0xc)`（= formID）で重複を弾き、未登録なら `FUN_0067b1e0(param_2)` で追加する。**`+0x8C` が hair リスト**である直接の根拠。"}
  - {target: 0x4d414e45, status: hypothesis, text: "参考（対になる eyes）: `case 0x4d414e45`（= \"ENAM\"、86–108 行）が同型で `FUN_0052b610`（0x0052B610、`param_1 + 0xa8`）を呼ぶ。メッセージは `\"Could not find eyes (%08X) for race '%s' (%08X).\"`。→ **`race+0x8C` = hair、`race+0xA8` = eyes**。"}
  - {target: 005c7ba0, status: hypothesis, text: "補足: `FUN_005c7ba0` の `0x5C847F` の列"}
  - {target: 005c847f, status: hypothesis, text: "005c847f MOV EDX, dword ptr [ESP + 0x18]     ; obj"}
  - {target: 005c8483, status: hypothesis, text: "005c8483 MOV EAX, dword ptr [EDX + 0xe8]     ; race"}
  - {target: 005c8489, status: hypothesis, text: "005c8489 ADD EAX, 0x8c                        ; race->hair list head"}
  - {target: 0x8C, status: hypothesis, text: "はこの `race+0x8C` を走査する側（充填側ではない）。"}
  - {target: 0x4d414e48, status: hypothesis, text: "**タグ名 = `HNAM`**（`0x4d414e48`）。性別の区別は**サブレコード種別ではなく、hair フォーム側のフラグ `[node+0x48]` の bit 2 / bit 4**で行う（下記 C-1-5）。HNAM は 1 本の配列で、男女別のサブレコードには分かれていない。"}
  - {target: 0052d800, status: hypothesis, text: "**グローバルではない。** 充填は RACE レコード単位（`FUN_0052d800` の HNAM ケース）で、`race+0x8C` に入る。よって `#210` の性格は「**ESM の RACE.HNAM を読む**」で成立する（コード定数ではない）。"}
  - {target: 00519d20, status: hypothesis, text: "`FUN_00519d20`（0x00519D20）:"}
  - {target: 0x28, status: hypothesis, text: "if (*(char *)(param_1 + 4) == '#') { return *(byte *)(param_1 + 0x28) & 1; }"}
  - {target: 0xffffffff, status: hypothesis, text: "return 0xffffffff;"}
  - {target: 0051ffd0, status: hypothesis, text: "呼び出し側 `FUN_0051ffd0` では `ECX = param_2`（= `obj`、`+0xE8` に race を持つアクター）でこの関数に入る（0x0051FFD4 で `ECX=[ESP+0xc]`、以降 ECX 不変、0x00520002 で CALL）。"}
  - {target: 0x28, status: hypothesis, text: "→ **メニュー状態ではなく、オブジェクト（アクター）の `+0x28` bit1** で 0/1 が決まる（`+4=='#'` の型ガード付き。`'#'`=0x23 の意味は `[不確定]`）。プレイヤーの性別フラグと解釈するのが自然だが、`obj` の型タグ `'#'` の意味は未確定。"}
  - {target: 0x48, status: hypothesis, text: "### C-1-5. `[node+0x48]` の bit 1/2/4 の意味 `[確定(命令)]`（意味は `[部分確定]`）"}
  - {target: 0051fe80, status: hypothesis, text: "| `FUN_0051fe80`（0x0051FE80） | `return [param_1+0x48] & 1` | **bit1** = 採用条件（これが立っている hair だけ数える） |"}
  - {target: 0051ffd0, status: hypothesis, text: "| `FUN_0051ffd0`（0x0051FFD0） | `FUN_00519d20()==0` → `[node+0x48]&2` が立っていれば**除外**／`==1` → `[node+0x48]&4` が立っていれば**除外** | **bit2 / bit4** = 性別による除外フラグ（bit2 は gender0 を、bit4 は gender1 を弾く） |"}
  - {target: 0051ffd0, status: hypothesis, text: "`FUN_0051ffd0` は先に `param_2->[+0xE8]+0x8C`（race の hair リスト）を辿り、`node` がそこに**含まれること**を要求してから上記フラグを見る（`0x0051FFDE`〜`0x0051FFF2`）。つまり「race の HNAM に入っている」かつ「その gender 向け」の hair だけが件数に入る。"}
  - {target: 0xB33A98, status: hypothesis, text: "### `[0xB33A98]+0x3C` を `FUN_0051ed80` で数える述語 `[確定(命令)]`"}
  - {target: 0051ed80, status: hypothesis, text: "`FUN_0051ed80`（0x0051ED80）:"}
  - {target: 0x30, status: hypothesis, text: "return *(byte *)(param_1 + 0x30) & 1;"}
  - {target: 0x30, status: hypothesis, text: "→ **`[node+0x30]` の bit1 単独**。性別でも race でも絞らない（`[node+0x48]` は見ない）。bit1 の意味（playable 相当か、単なる有効フラグか）は `[部分確定]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "充填側は C-2 の範囲外（グローバルリスト `[0xB33A98]+0x3C` の構築）。なお `FUN_005c7ba0` は race に `+0xA8` の eyes リストがあればそちらを優先し、無ければ `[0xB33A98]+0x3C` にフォールバックする（逆コンパイル 30–45 行）。"}
  - {target: 0xB393B8, status: hypothesis, text: "`iHairColor00..15` の**値は `0xB393B8 + i*8`**（i=0..15 → `0xB393B8, 0xB393C0, …, 0xB39430`）。"}
  - {target: 0x9F7910, status: hypothesis, text: "登録コード（`0x9F7910` 付近、`FUN_00419a70` で登録）:"}
  - {target: 009f7910, status: hypothesis, text: "009f7910 PUSH 0x7e7e7e          ; 既定値"}
  - {target: 009f7915, status: hypothesis, text: "009f7915 PUSH 0xa639bc          ; 名前 \"iHairColor00\""}
  - {target: 009f791a, status: hypothesis, text: "009f791a MOV  ECX, 0xb393b8     ; GameSetting 実体"}
  - {target: 009f791f, status: hypothesis, text: "009f791f CALL 0x00419a70"}
  - {target: 009f7930, status: hypothesis, text: "009f7930 PUSH 0x373739 / PUSH 0xa639cc / MOV ECX,0xb393c0   ; iHairColor01"}
  - {target: 009f7950, status: hypothesis, text: "009f7950 PUSH 0x1f1f21 / PUSH 0xa639dc / MOV ECX,0xb393c8   ; iHairColor02"}
  - {target: 0xA639BC, status: hypothesis, text: "名前文字列は `0xA639BC`（00）, `0xA639CC`（01）, `0xA639DC`（02）…（`search_strings \"iHairColor\"` で 00–15 を確認）。"}
  - {target: 0x5CA1DE, status: hypothesis, text: "`0x5CA1DE MOV ECX, dword ptr [0x00b393b8]` がこの値を読む（下記 C-3-3）。"}
  - {target: 0xB39338, status: hypothesis, text: "**別ブロック**: `sHairColor0..15` の値は **`0xB39338 + i*8`**（`0xB39338, 0xB39340, …`）。登録は `0x9F7710` 付近、名前は `0xA638E4`（0）, `0xA638F0`（1）, `0xA638FC`（2）…。"}
  - {target: 0x7E7E7E, status: hypothesis, text: "- **型**: 整数（`i` 接頭辞の GameSetting、既定値は `PUSH 0x7E7E7E` の即値）。"}
  - {target: 0x7E7E7E, status: hypothesis, text: "- **意味**: packed RGB。既定値は `0x7E7E7E`（00）, `0x373739`（01）, `0x1F1F21`（02）… でグレー系。**バイト順（0xRRGGBB か 0xBBGGRR か）と、これが色そのものか髪テクスチャへの明度 tint かは `[不確定]`**（既定がグレーであることのみ確認）。"}
  - {target: 0x8F0, status: hypothesis, text: "### C-3-3. `[+0x8F0 + idx*4]` にどう入るか `[確定(命令)]`"}
  - {target: 005ca010, status: hypothesis, text: "`FUN_005ca010`（0x005CA010、chargen パネル本体）で、**値そのもの**をコピーする（変換なし）:"}
  - {target: 005ca1de, status: hypothesis, text: "005ca1de MOV ECX, [0x00b393b8]        ; iHairColor00"}
  - {target: 005ca1e4, status: hypothesis, text: "005ca1e4 LEA EBX, [ESI + 0x8f0]       ; パレット先頭（actor+0x8F0）"}
  - {target: 005ca1ea, status: hypothesis, text: "005ca1ea MOV [EBX], ECX               ; palette[0] = iHairColor00"}
  - {target: 005ca204, status: hypothesis, text: "005ca204 MOV ECX, [0x00b393c0]        ; iHairColor01"}
  - {target: 005ca20a, status: hypothesis, text: "005ca20a MOV [ESI + 0x8f4], ECX       ; palette[1] = iHairColor01"}
  - {target: 005ca228, status: hypothesis, text: "005ca228 MOV ECX, [0x00b393c8]        ; iHairColor02"}
  - {target: 005ca22e, status: hypothesis, text: "005ca22e MOV [ESI + 0x8f8], ECX       ; palette[2] = iHairColor02"}
  - {target: 0x8F0, status: hypothesis, text: "→ **`[actor+0x8F0 + i*4] = [0xB393B8 + i*8]`（= iHairColor_i の生値）**。"}
  - {target: 005ca1ec, status: hypothesis, text: "005ca1ec MOV EDX, [0x00b39338]        ; sHairColor0 の値（文字列）"}
  - {target: 005ca1f3, status: hypothesis, text: "005ca1f3 LEA EAX, [ESI + 0x930]"}
  - {target: 005ca1f9, status: hypothesis, text: "005ca1f9 PUSH 0xa2f864                ; 書式 \"%s\""}
  - {target: 005ca1ff, status: hypothesis, text: "005ca1ff CALL 0x00402e30              ; [actor+0x930] = \"%s\"(sHairColor0)"}
  - {target: 005ca210, status: hypothesis, text: "005ca210 MOV EDX, [0x00b39340]  → [ESI+0x938] ; sHairColor1"}
  - {target: 0x930, status: hypothesis, text: "→ `[actor+0x930 + i*8]` に `sHairColor_i` の文字列が入る。"}
  - {target: 005c5f00, status: hypothesis, text: "選択色の書き込みは `FUN_005c5f00`（0x005C5F00）: `*(param_1 + 0x878) = *(param_1 + 0x8f0 + iVar2*4)`（`iVar2` は UI の選択 index）。"}
  - {target: 0xA638E4, status: hypothesis, text: "**表示用の文字列**。文字列 GameSetting（`s` 接頭辞）で、値は char* を保持し（登録既定は名前文字列 `0xA638E4` 等）、C-3-3 で `[actor+0x930+i*8]` に `\"%s\"` でコピーされる。"}
  - {target: 005c7fbc, status: hypothesis, text: "| Eyes（204） | `005c7fbc ADD EBP, -0x1` → `005c7fc3 FILD dword ptr [ESP + 0x24]` → `005c7fcd PUSH 0xfb3`（スライダ max） |"}
  - {target: 005c8811, status: hypothesis, text: "| Style（214） | `005c8811 MOV EDX, [ESP + 0x14]`（件数）→ `005c8815 ADD EDX, -0x1` → `005c881c FILD [ESP+0x24]` → `005c8826 PUSH 0xfb3` |"}
  - {target: 0xFB3, status: hypothesis, text: "両者とも件数から `-1` してから float 化して `0xFB3`（UI 要素）へ渡す。`件数−1` が max。"}
  - {target: 0xA8, status: hypothesis, text: "- **C-1（port が読む ESM タグ）**: RACE レコードの **`HNAM`**（hair form ID の 4byte 配列）。性別は HNAM の分岐ではなく **HAIR フォーム側のフラグ（bit2 = gender0 を除外、bit4 = gender1 を除外）** で選別する。eyes は RACE の **`ENAM`**（`race+0xA8`）だが、chargen は race に無ければグローバル `[0xB33A98]+0x3C` を使う。"}
  - {target: 0x7E7E7E, status: hypothesis, text: "- **C-3（port が持つべき値の型）**: `iHairColor00..15` は **int（packed RGB、既定は `0x7E7E7E` 等のグレー）を 16 個**、`[+0x8F0 + i*4]` に**そのまま**。表示は `sHairColor0..15`（文字列）。"}
  - {target: 0052d800, status: hypothesis, text: "- `FUN_0052d800` の `param_2+0x254` がサブレコード size である直接確認（size/4 = 個数の根拠）。`[部分確定]`。"}
  - {target: 00519d20, status: hypothesis, text: "- `FUN_00519d20` の型ガード `[obj+4]=='#'`（0x23）の意味。`obj` のクラス同定（`DAT_00b333c4` は実行時初期化で静的解決不可）。`[不確定]`。"}
  - {target: 0x30, status: hypothesis, text: "- `[node+0x30]`（eyes）・`[node+0x48]`（hair）のビットが ESM のどのフラグに由来するか（TESForm flags か HAIR/EYES 固有か）。`[部分確定]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "- グローバル eyes リスト `[0xB33A98]+0x3C` の構築元（本ノートは述語のみ）。`[不確定]`。"}
  - {target: 0xB393B8, status: hypothesis, text: "- データ: `0xB393B8`（iHairColor00 値）, `0xB39338`（sHairColor0 値）, `0x9F7910`/`0x9F7710`（登録）, `0xA639BC`/`0xA638E4`（名前）, `0xA2F864`（\"%s\"）。"}
値表: claims.tsv#35387-35458, targets.tsv

# v638 — Hair / Eyes のリストと髪色パレットの出所（#210 の RE 裁定）

- **対象**: `OblivionStandalone.exe`（Ghidra 12.1.4 PUBLIC / プロジェクト `OblivionRe` / program `/OblivionStandalone.exe`、language `x86:LE:32:default`、base `0x400000`、21824 関数）
- **方法**: 逆アセンブル・逆コンパイル・xref のみ。**コード変更なし・既存ノート変更なし**。
- **判定語彙**: `[確定(命令)]`（命令列で確認）/ `[部分確定]`（命令は確認、意味は推定）/ `[不確定]`。
- **注意**: 12.1.4 は x86 language version 4.9。12.1.2（4.7）では `LanguageNotFoundException` でこの program を開けない。

---

## C-1. Style（214）のリストの出所

### C-1-1. `[obj+0xE8]+0x8C` はどこで充填されるか `[確定(命令)]`

`[obj+0xE8]` は **RACE オブジェクト**（`obj` は `+0xE8` に race を持つアクター/chargen オブジェクト）。`race+0x8C` は **race の hair フォームのリンクリスト先頭**。

充填元は **RACE レコードのサブレコード `HNAM`**（form ID の 4byte 配列）。グローバル髪リストではない。

経路:
1. **RACE ローダ `FUN_0052d800`** の `case 0x4d414e48`（= "HNAM"、逆コンパイル 135–157 行）:
   ```
   case 0x4d414e48:                                   // HNAM
     if (((*(uint *)(param_2 + 0x254) & 3) == 0) &&    // size は 4 の倍数
        (uVar9 = *(uint *)(param_2 + 0x254) >> 2, uVar9 != 0)) {  // 個数 = size/4
       puVar6 = (undefined4 *)FUN_00401f00();          // サブレコード先頭
       FUN_00450c20();
       for (; uVar9 != 0; uVar9 = uVar9 - 1) {         // form ID ごとに
         FUN_0046bb20();
         uVar7 = FUN_004471a0(*puVar6);                // formID 解決
         iVar5 = FUN_009832e6(uVar7);
         if (iVar5 == 0) { ... "Could not find hair (%08X) for race '%s' (%08X)." }
         else { FUN_0052b550(); }                      // ← race に hair を追加（site 0x52DB16）
         puVar6 = puVar6 + 1;
       }
     }
     break;
   ```
2. **`FUN_0052b550(param_1=race, param_2=hairフォーム)`**（0x0052B550）: `piVar2 = (int *)(param_1 + 0x8c)` を辿り、`*(int *)(iVar1 + 0xc)`（= formID）で重複を弾き、未登録なら `FUN_0067b1e0(param_2)` で追加する。**`+0x8C` が hair リスト**である直接の根拠。

参考（対になる eyes）: `case 0x4d414e45`（= "ENAM"、86–108 行）が同型で `FUN_0052b610`（0x0052B610、`param_1 + 0xa8`）を呼ぶ。メッセージは `"Could not find eyes (%08X) for race '%s' (%08X)."`。→ **`race+0x8C` = hair、`race+0xA8` = eyes**。

補足: `FUN_005c7ba0` の `0x5C847F` の列
```
005c847f MOV EDX, dword ptr [ESP + 0x18]     ; obj
005c8483 MOV EAX, dword ptr [EDX + 0xe8]     ; race
005c8489 ADD EAX, 0x8c                        ; race->hair list head
```
はこの `race+0x8C` を走査する側（充填側ではない）。

### C-1-2. サブレコード種別か、フラグ bit 2/4 か `[確定(命令)]`

**タグ名 = `HNAM`**（`0x4d414e48`）。性別の区別は**サブレコード種別ではなく、hair フォーム側のフラグ `[node+0x48]` の bit 2 / bit 4**で行う（下記 C-1-5）。HNAM は 1 本の配列で、男女別のサブレコードには分かれていない。

### C-1-3. グローバル髪リストか `[確定(命令)(negative)]`

**グローバルではない。** 充填は RACE レコード単位（`FUN_0052d800` の HNAM ケース）で、`race+0x8C` に入る。よって `#210` の性格は「**ESM の RACE.HNAM を読む**」で成立する（コード定数ではない）。

### C-1-4. `FUN_00519d20()` の 0/1 は何で決まるか `[部分確定]`

`FUN_00519d20`（0x00519D20）:
```
if (*(char *)(param_1 + 4) == '#') { return *(byte *)(param_1 + 0x28) & 1; }
return 0xffffffff;
```
呼び出し側 `FUN_0051ffd0` では `ECX = param_2`（= `obj`、`+0xE8` に race を持つアクター）でこの関数に入る（0x0051FFD4 で `ECX=[ESP+0xc]`、以降 ECX 不変、0x00520002 で CALL）。
→ **メニュー状態ではなく、オブジェクト（アクター）の `+0x28` bit1** で 0/1 が決まる（`+4=='#'` の型ガード付き。`'#'`=0x23 の意味は `[不確定]`）。プレイヤーの性別フラグと解釈するのが自然だが、`obj` の型タグ `'#'` の意味は未確定。

### C-1-5. `[node+0x48]` の bit 1/2/4 の意味 `[確定(命令)]`（意味は `[部分確定]`）

| 関数 | 命令 | 意味 |
|---|---|---|
| `FUN_0051fe80`（0x0051FE80） | `return [param_1+0x48] & 1` | **bit1** = 採用条件（これが立っている hair だけ数える） |
| `FUN_0051ffd0`（0x0051FFD0） | `FUN_00519d20()==0` → `[node+0x48]&2` が立っていれば**除外**／`==1` → `[node+0x48]&4` が立っていれば**除外** | **bit2 / bit4** = 性別による除外フラグ（bit2 は gender0 を、bit4 は gender1 を弾く） |

`FUN_0051ffd0` は先に `param_2->[+0xE8]+0x8C`（race の hair リスト）を辿り、`node` がそこに**含まれること**を要求してから上記フラグを見る（`0x0051FFDE`〜`0x0051FFF2`）。つまり「race の HNAM に入っている」かつ「その gender 向け」の hair だけが件数に入る。

---

## C-2. Eyes（204）のリストの述語

### `[0xB33A98]+0x3C` を `FUN_0051ed80` で数える述語 `[確定(命令)]`

`FUN_0051ed80`（0x0051ED80）:
```
return *(byte *)(param_1 + 0x30) & 1;
```
→ **`[node+0x30]` の bit1 単独**。性別でも race でも絞らない（`[node+0x48]` は見ない）。bit1 の意味（playable 相当か、単なる有効フラグか）は `[部分確定]`。
充填側は C-2 の範囲外（グローバルリスト `[0xB33A98]+0x3C` の構築）。なお `FUN_005c7ba0` は race に `+0xA8` の eyes リストがあればそちらを優先し、無ければ `[0xB33A98]+0x3C` にフォールバックする（逆コンパイル 30–45 行）。

---

## C-3. `iHairColor00..15` と `sHairColor0..15`

### C-3-1. GameSetting の実アドレス `[確定(命令)]`

`iHairColor00..15` の**値は `0xB393B8 + i*8`**（i=0..15 → `0xB393B8, 0xB393C0, …, 0xB39430`）。
登録コード（`0x9F7910` 付近、`FUN_00419a70` で登録）:
```
009f7910 PUSH 0x7e7e7e          ; 既定値
009f7915 PUSH 0xa639bc          ; 名前 "iHairColor00"
009f791a MOV  ECX, 0xb393b8     ; GameSetting 実体
009f791f CALL 0x00419a70
009f7930 PUSH 0x373739 / PUSH 0xa639cc / MOV ECX,0xb393c0   ; iHairColor01
009f7950 PUSH 0x1f1f21 / PUSH 0xa639dc / MOV ECX,0xb393c8   ; iHairColor02
```
名前文字列は `0xA639BC`（00）, `0xA639CC`（01）, `0xA639DC`（02）…（`search_strings "iHairColor"` で 00–15 を確認）。

`0x5CA1DE MOV ECX, dword ptr [0x00b393b8]` がこの値を読む（下記 C-3-3）。

**別ブロック**: `sHairColor0..15` の値は **`0xB39338 + i*8`**（`0xB39338, 0xB39340, …`）。登録は `0x9F7710` 付近、名前は `0xA638E4`（0）, `0xA638F0`（1）, `0xA638FC`（2）…。

### C-3-2. `iHairColor00` の型と意味 `[部分確定]`

- **型**: 整数（`i` 接頭辞の GameSetting、既定値は `PUSH 0x7E7E7E` の即値）。
- **意味**: packed RGB。既定値は `0x7E7E7E`（00）, `0x373739`（01）, `0x1F1F21`（02）… でグレー系。**バイト順（0xRRGGBB か 0xBBGGRR か）と、これが色そのものか髪テクスチャへの明度 tint かは `[不確定]`**（既定がグレーであることのみ確認）。

### C-3-3. `[+0x8F0 + idx*4]` にどう入るか `[確定(命令)]`

`FUN_005ca010`（0x005CA010、chargen パネル本体）で、**値そのもの**をコピーする（変換なし）:
```
005ca1de MOV ECX, [0x00b393b8]        ; iHairColor00
005ca1e4 LEA EBX, [ESI + 0x8f0]       ; パレット先頭（actor+0x8F0）
005ca1ea MOV [EBX], ECX               ; palette[0] = iHairColor00
005ca204 MOV ECX, [0x00b393c0]        ; iHairColor01
005ca20a MOV [ESI + 0x8f4], ECX       ; palette[1] = iHairColor01
005ca228 MOV ECX, [0x00b393c8]        ; iHairColor02
005ca22e MOV [ESI + 0x8f8], ECX       ; palette[2] = iHairColor02
...
```
→ **`[actor+0x8F0 + i*4] = [0xB393B8 + i*8]`（= iHairColor_i の生値）**。

同時に、別ブロックから**表示文字列**を作る:
```
005ca1ec MOV EDX, [0x00b39338]        ; sHairColor0 の値（文字列）
005ca1f3 LEA EAX, [ESI + 0x930]
005ca1f9 PUSH 0xa2f864                ; 書式 "%s"
005ca1ff CALL 0x00402e30              ; [actor+0x930] = "%s"(sHairColor0)
005ca210 MOV EDX, [0x00b39340]  → [ESI+0x938] ; sHairColor1
```
→ `[actor+0x930 + i*8]` に `sHairColor_i` の文字列が入る。

選択色の書き込みは `FUN_005c5f00`（0x005C5F00）: `*(param_1 + 0x878) = *(param_1 + 0x8f0 + iVar2*4)`（`iVar2` は UI の選択 index）。

### C-3-4. `sHairColor0..15` は表示用の文字列か `[確定(命令)]`

**表示用の文字列**。文字列 GameSetting（`s` 接頭辞）で、値は char* を保持し（登録既定は名前文字列 `0xA638E4` 等）、C-3-3 で `[actor+0x930+i*8]` に `"%s"` でコピーされる。

---

## C-4. 範囲（user5 = max）と件数の関係 `[確定(命令)]`

**Eyes / Style とも `user5 = 件数 − 1`**。

| 種別 | 命令 |
|---|---|
| Eyes（204） | `005c7fbc ADD EBP, -0x1` → `005c7fc3 FILD dword ptr [ESP + 0x24]` → `005c7fcd PUSH 0xfb3`（スライダ max） |
| Style（214） | `005c8811 MOV EDX, [ESP + 0x14]`（件数）→ `005c8815 ADD EDX, -0x1` → `005c881c FILD [ESP+0x24]` → `005c8826 PUSH 0xfb3` |

両者とも件数から `-1` してから float 化して `0xFB3`（UI 要素）へ渡す。`件数−1` が max。

---

## 実装（port）向けの要点

- **C-1（port が読む ESM タグ）**: RACE レコードの **`HNAM`**（hair form ID の 4byte 配列）。性別は HNAM の分岐ではなく **HAIR フォーム側のフラグ（bit2 = gender0 を除外、bit4 = gender1 を除外）** で選別する。eyes は RACE の **`ENAM`**（`race+0xA8`）だが、chargen は race に無ければグローバル `[0xB33A98]+0x3C` を使う。
- **C-3（port が持つべき値の型）**: `iHairColor00..15` は **int（packed RGB、既定は `0x7E7E7E` 等のグレー）を 16 個**、`[+0x8F0 + i*4]` に**そのまま**。表示は `sHairColor0..15`（文字列）。

## 未確定（次に潰すなら）

- `FUN_0052d800` の `param_2+0x254` がサブレコード size である直接確認（size/4 = 個数の根拠）。`[部分確定]`。
- `FUN_00519d20` の型ガード `[obj+4]=='#'`（0x23）の意味。`obj` のクラス同定（`DAT_00b333c4` は実行時初期化で静的解決不可）。`[不確定]`。
- `[node+0x30]`（eyes）・`[node+0x48]`（hair）のビットが ESM のどのフラグに由来するか（TESForm flags か HAIR/EYES 固有か）。`[部分確定]`。
- `iHairColor` のバイト順（RRGGBB / BBGGRR）と、色か tint か。`[不確定]`。
- グローバル eyes リスト `[0xB33A98]+0x3C` の構築元（本ノートは述語のみ）。`[不確定]`。

## 参照（Ghidra 実読）

- 関数: `FUN_0052d800`（RACE ローダ）, `FUN_0052b550`（hair 追加）, `FUN_0052b610`（eyes 追加）, `FUN_00519d20`, `FUN_0051fe80`, `FUN_0051ffd0`, `FUN_0051ed80`, `FUN_005c7ba0`, `FUN_005c5f00`, `FUN_005ca010`。
- データ: `0xB393B8`（iHairColor00 値）, `0xB39338`（sHairColor0 値）, `0x9F7910`/`0x9F7710`（登録）, `0xA639BC`/`0xA638E4`（名前）, `0xA2F864`（"%s"）。
