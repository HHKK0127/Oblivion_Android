id: v677
title: v677 裁定書 — chargen 値テキスト（user6）の供給元（#227）
claim: 判定語彙: [確定(命令)] / [確定(ESM)] / [確定(XML)] / [部分確定] / [未確定]。知り方は各結論の散文に付す。
status: confirmed
kind: 裁定
targets: 0xFB4, 0xFB0, 0xB38B80, 0x930, 0xA2F7EC, 0x58CED0, 0xB38F88, 0xB38F78, 0x5C86E7, 0x5C94EE, 0x5C953E, 0xA6D30C
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe` v1.2.0416（7,898,624 B、image base `0x400000`）／`Oblivion.esm`（277,504,985 B、read-only）／`race_sex_menu.xml`（`D:\\re\\race_sex_menu.xml`）。"}
  - {target: 0x27308, status: hypothesis, text: "- 先行: `tmp/re/v666_hair_eye_apply_path.md`（適格フィルタ／bit0,1,2）・`tmp/re/v670_hair_list_build.md`（リスト構築）・`tmp/re/v671_eye_default.md`（EyeDefault=EYES `0x27308`）・`tmp/re/v635_style_haircolor_ruling.md`（toggle 式・min/max はコード供給）・`docs/chargen_ui_spec.md` §4/§10。"}
  - {target: 0xFB4, status: hypothesis, text: "- **1 行結論**: 行の「値」は tile **user6（trait `0xFB4`）**、ラベルは **user2（`0xFB0`）**。値は `FUN_005c7ba0`（Race/Hair/Style/Eyes）と `FUN_005c5f00`/`FUN_005c5c30`（HairColor）が **`SetString`** で書き、レコードの **`[form+0x1C]`（FULL 名 data ポインタ）** を渡す。slider（Age/Complexion）の user6 は**文字列ではなく数値（marker id を `SetFloat`）**で、template に値テキスト子が無い。"}
  - {target: 0xFB0, status: hypothesis, text: "### 0. スロットの同定: label=user2(`0xFB0`) / value=user6(`0xFB4`) `[確定(XML)]`／`[確定(命令)]`"}
  - {target: 0xFB0, status: hypothesis, text: "- trait 値（v635 §4.1 / XOBSE `eTileValue`）: **`0xFB0` = user2（label）**、**`0xFB4` = user6（value, \"current string - set by code from current index\"）**。XML の `<user2> Label </user2>`（L432）と `<user6> Value </user6>`（L436）が既定。"}
  - {target: 0x58CED0, status: hypothesis, text: "- `SetString` = **`0x58CED0`**（`ret 8`、`0x58CED5 call 0x58B220` で trait→tile 解決 → `0x58CA50`。既知サイト `0x5CBC6F`＝`race_name` の `SetString(tile,0xFDE,name)` と一致）`[確定(命令)]`。"}
  - {target: 0x5CBC67, status: hypothesis, text: "- 生バイト（`0x5CBC67`）: `8b 4e 30 68 de 0f 00 00` ＝ `mov ecx,[esi+0x30]; push 0xFDE`。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `SetFloat` = **`0x58CEB0`**（`ret 8`、`0x58CAC8 call 0x58CA00`）`[確定(命令)]`。"}
  - {target: 005ca010, status: hypothesis, text: "builder `FUN_005ca010`（Main ページ 0x5CA3xx-0x5CA58x）は 3 種のジェネレータを呼ぶ。呼出順と要素（`GameSetting` 実体）:"}
  - {target: 005c4480, status: hypothesis, text: "| Race（button） | `FUN_005c4480` | `0x5CA491` | `[0xB38F78]`(sRace) |"}
  - {target: 005c4480, status: hypothesis, text: "| Face（button） | `FUN_005c4480` | `0x5CA4D5` | `[0xB38F80]`(sFace) |"}
  - {target: 005c4480, status: hypothesis, text: "| Hair（button） | `FUN_005c4480` | `0x5CA518` | `[0xB38F88]`(sHair) |"}
  - {target: 005c4630, status: hypothesis, text: "| Eyes（toggle） | `FUN_005c4630` | `0x5CA53A` | `[0xB38F90]`(sEyes) |"}
  - {target: 005c93f0, status: hypothesis, text: "| Age（slider） | `FUN_005c93f0` | `0x5CA55E` | `[0xB38F98]`(sAge) |"}
  - {target: 005c93f0, status: hypothesis, text: "| Complexion（slider） | `FUN_005c93f0` | `0x5CA582` | `[0xB38FA0]`(sComplexion) |"}
  - {target: 005c4630, status: hypothesis, text: "- **toggle 生成 `FUN_005c4630`**: label を **`0x5C4721 push 0xFB0`** で、値の初期 placeholder を **`0x5C4798 push 0xFB4`**（文字列 `0xA6D30C`）で書く `[確定(命令)]`。"}
  - {target: 0x5C4720, status: hypothesis, text: "- 生バイト `0x5C4720`: `55 68 b0 0f 00 00`（`push ebp`（ラベル文字列）; `push 0xFB0`）→ `0x5C4728 call 0x58CED0`。"}
  - {target: 0x5C4793, status: hypothesis, text: "- 生バイト `0x5C4793`: `68 0c d3 a6 00 68`（`push 0xA6D30C`; `push 0xFB4`）→ `0x5C479F call 0x58CED0`。"}
  - {target: 0xA6D30C, status: hypothesis, text: "- `0xA6D30C` = **10 個の空白 `'          '`**（初期値テキストは空白。後で `FUN_005c7ba0` が上書き）。"}
  - {target: 005c93f0, status: hypothesis, text: "- **slider 生成 `FUN_005c93f0`**: label を **`0x5C94EE push 0xFB0`**（`SetString`、要素名＝\"Age\" 等）で、user6 を **`0x5C953E push 0xFB4`（`SetFloat`）** で書く `[確定(命令)]`。"}
  - {target: 0x5C94EE, status: hypothesis, text: "- 生バイト `0x5C94EE`: `68 b0 0f 00 00 8b`（`push 0xFB0`）→ `0x5C94F5 call 0x58CED0`。"}
  - {target: 0x5C9534, status: hypothesis, text: "- 生バイト `0x5C9534`: `db 44 24 18 51 8b ce d9 1c 24 68 b4`（`fild [esp+0x18]`; `push ecx`; `mov ecx,esi`; `fstp [esp]`; `push 0xFB4`）→ `0x5C9543 call 0x58CEB0`（**数値＝marker id**）。"}
  - {target: 005c4480, status: hypothesis, text: "- **button 生成 `FUN_005c4480`**: label を `0x5C4586 push 0xFB0`（`SetString`）、user6 を `0x5C45BD push 0xFB4`（`SetString`、button 名）で書く `[確定(命令)]`。"}
  - {target: 005c7ba0, status: hypothesis, text: "`FUN_005c7ba0`（`0x5C7BA0`〜`0x5C91E0`）内の `push 0xFB4`（値）サイトは **13 件**、`push 0xFB0`（ラベル）サイトは **0 件**。値は要素ごとに次の要素実体へ `SetString` される:"}
  - {target: 0x5C7D26, status: hypothesis, text: "| 1 | `0x5C7D26` | `[0xB38F90]`(sEyes) × `[0xB38F70]`(Main) | `[eyes+0x1C]`（EYES FULL 名） |"}
  - {target: 0x5C7DB1, status: hypothesis, text: "| 2 | `0x5C7DB1` | `[0xB38F90]` × Main | `[eyes+0x1C]`（現在の eye） |"}
  - {target: 0x5C7E9A, status: hypothesis, text: "| 3 | `0x5C7E9A` | `[0xB38F90]` × Main | `[eyeDefault+0x1C]`（ENAM 空時のフォールバック） |"}
  - {target: 0x5C8100, status: hypothesis, text: "| 4 | `0x5C8100` | `[0xB38F78]`(sRace) × Main | `[race+0x1C]`（RACE FULL 名） |"}
  - {target: 0x5C8170, status: hypothesis, text: "| 5 | `0x5C8170` | `[0xB38F78]` × `[0xB38F78]`(Race 頁) | `[race+0x1C]` |"}
  - {target: 0x5C8209, status: hypothesis, text: "| 6 | `0x5C8209` | `[0xB38FB0]`(sRaceDescription) × Race | `DESC` サブレコード（成功時） |"}
  - {target: 0x5C823F, status: hypothesis, text: "| 7 | `0x5C823F` | `[0xB38FB0]` × Race | `0xA36430`（`\" \"`、DESC 不在時） |"}
  - {target: 0x5C850A, status: hypothesis, text: "| 8 | `0x5C850A` | `[0xB38F88]`(sHair) × Main | `[hair+0x1C]`（HAIR FULL 名） |"}
  - {target: 0x5C8565, status: hypothesis, text: "| 9 | `0x5C8565` | `[0xB38FB8]`(sStyle) × `[0xB38F88]`(Hair 頁) | `[hair+0x1C]` |"}
  - {target: 0x5C85DA, status: hypothesis, text: "| 10 | `0x5C85DA` | `[0xB38F88]` × Main | `[hair+0x1C]`（現在の hair） |"}
  - {target: 0x5C864A, status: hypothesis, text: "| 11 | `0x5C864A` | `[0xB38FB8]` × Hair | `[hair+0x1C]` |"}
  - {target: 0x5C86F3, status: hypothesis, text: "| 12 | `0x5C86F3` | `[0xB38F88]` × Main | `[0xB38B80]`（**空リスト時 = GMST `sBald` = \"Bald\"**、§4） |"}
  - {target: 0x5C8D70, status: hypothesis, text: "| 13 | `0x5C8D70` | `[0xB38FA8]`(sGender) × `[0xB38F78]`(Race) | `[0xB39520]`/`[0xB39528]`（Male/Female） |"}
  - {target: 0x5C7D10, status: hypothesis, text: "- 代表バイト列 `0x5C7D10`: `8b 4c 24 14`(`mov ecx,[esp+0x14]`=form) ; `8b 41 1c`(`mov eax,[ecx+0x1C]`) ; `3b c3 75 05`(`cmp eax,ebx; jne +5`) ; `b8 ec f7 a2 00`(`mov eax,0xA2F7EC`) ; `50`(`push eax`) … `0x5C7D26 push 0xFB4`（`68 b4 0f 00 00`）。"}
  - {target: 005c5b00, status: hypothesis, text: "- スタイル／Eyes の値経路は対（v666 §1 の構造的対）で、`FUN_005c5b00`（Style apply）→ `FUN_005c50a0`／`FUN_005c9980`（Eyes apply）→ `FUN_005c3e10` が採用レコードを決め、その form の `+0x1C` を表示する。"}
  - {target: 0x1C, status: hypothesis, text: "### 3. EYES / HAIR の FULL 名の読み方 = `[form + 0x1C]` `[確定(命令)]`／`[部分確定]`"}
  - {target: 0x5C7D14, status: hypothesis, text: "- Eyes: `0x5C7D14 mov eax,[ecx+0x1C]`（`ecx` = EYES レコード。`0x5C7CE1 mov ecx,[eax]` で list node→form）。"}
  - {target: 0x5C84F7, status: hypothesis, text: "- Hair/Style: `0x5C84F7 mov eax,[ebp+0x1C]`（`ebp` = HAIR レコード。`0x5C84B0 mov ebp,[eax]` で node→form）。"}
  - {target: 0x5C80EE, status: hypothesis, text: "- Race: `0x5C80EE mov eax,[ebp+0x1C]`。"}
  - {target: 0x5C7E88, status: hypothesis, text: "- EyeDefault: `0x5C7E88 mov eax,[ebp+0x1C]`。"}
  - {target: 0x1C, status: hypothesis, text: "- `+0x1C` は **`TESFullName.name` の BSFixedString data ポインタ**（TESForm の先頭メンバ）。**null なら `0xA2F7EC`（`00 00 00 00` = 空文字列）に差し替える**（`0x5C7D1B`/`0x5C7DA6`/`0x5C84FE`/`0x5C8559`/`0x5C80F5`/`0x5C8165` の各 `mov eax,0xA2F7EC`）`[確定(命令)]`。"}
  - {target: 0x27308, status: hypothesis, text: "- **ESM の FULL サブレコードと一致**（実測）: `EyeDefault`（EYES `0x27308`）`FULL = \"Blue\"`、`ICON = \"Characters\\Eyes\\EyeDefault.dds\"`（v671 §1）。→ 表示名は **EDID ではなく FULL** `[確定(ESM)]`。"}
  - {target: 0x5C8505, status: hypothesis, text: "- 生バイト `0x5C8505`: `88 8f b3 00`（`[0xB38F88]` の一部）`50 68 b4 0f`（`push eax; push 0xFB4`）。"}
  - {target: 0x930, status: hypothesis, text: "### 4. HairColor の値テキスト = 色名テーブル `[this + 0x930 + idx*8]` `[確定(命令)]`／`[確定(ESM)]`"}
  - {target: 005c5f00, status: hypothesis, text: "- **適用（index 変更）`FUN_005c5f00`**（`0x5C5F00`〜`0x5C62C2`）:"}
  - {target: 0x5C620D, status: hypothesis, text: "- `0x5C620D call 0x9828C0`（GetFloat(user0)→int idx）→ `0x5C6212 lea eax,[esi+eax*8+0x930]` → `0x5C6219 mov eax,[eax]`（**色名文字列**）→ `0x5C621B push eax` → `0x5C6221 push 0xFB4` → `SetString`。"}
  - {target: 0x5C6212, status: hypothesis, text: "- 生バイト `0x5C6212`: `8d 84 c6 30 09 00 00 8b 00 50 a1 30`。"}
  - {target: 0x48, status: hypothesis, text: "- 現在 hair の `[hair+0x48]` **bit3(0x8) が立つときは空文字**（`0x5C624A push 0xA2F7EC`; `0x5C624F push 0xFB4`）`[確定(命令)]`。bit3 は v666 §8 の 4 件（`KhajiitWisps` 等）。"}
  - {target: 005c5c30, status: hypothesis, text: "- **RGB 合成 `FUN_005c5c30`**（`0x5C5C30`〜`0x5C5EF5`）: bit3 非立なら **`0x5C5E3A mov eax,[0xB394D8]`**（= GMST **`sCustomColor` の値 \"Custom color\"**）を `0x5C5E45 push 0xFB4` で書く。bit3 立なら `0x5C5E73 push 0xA2F7EC`（空）`[確定(命令)]`。"}
  - {target: 0x5C5E3A, status: hypothesis, text: "- 生バイト `0x5C5E3A`: `a1 d8 94 b3 00 50 a1 30 93 b3`。"}
  - {target: 005c34d0, status: hypothesis, text: "- `FUN_005c34d0` も `0x5C3A26 mov eax,[0xB394D8]`（\"Custom color\"）→ `0x5C3A31 push 0xFB4` で同値を書く（hair 再適用時の経路）。"}
  - {target: 0x930, status: hypothesis, text: "- **色名テーブル `[this+0x930]` の構築**（builder Main 頁 `0x5CA1DE`〜`0x5CA45x`）`[確定(命令)]`:"}
  - {target: 0x5CA1DE, status: hypothesis, text: "- `0x5CA1DE mov ecx,[0xB393B8]`(`iHairColor00`) → `0x5CA1EA mov [esi+0x8F0],ecx`（packed 色）。"}
  - {target: 0x5CA1EC, status: hypothesis, text: "- `0x5CA1EC mov edx,[0xB39338]`(**string GMST `sHairColor0`**) → `0x5CA1F3 lea eax,[esi+0x930]` → `0x5CA1FF call 0x402E30`（**`sprintf(+0x930, \"%s\", 色名)`**、`0xA2F864`=\"%s\"）。"}
  - {target: 0x5CA204, status: hypothesis, text: "- 以降 `0x5CA204`/`0x5CA210`/`0x5CA217`… が `+0x8F4/+0x938`, `+0x8F8/+0x940` … と 16 色ぶん繰り返す。**`+0x8F0+i*4` = packed 色（`iHairColorN` GMST）／`+0x930+i*8` = 名前（`sHairColorN` GMST）**。"}
  - {target: 005c5f00, status: hypothesis, text: "- `FUN_005c5f00` は `[this+0x930+idx*8]`、`FUN_005c3xxx`（`0x5C39EE`）と builder 末尾（`0x5CBD19`）も同テーブルを読む。"}
  - {target: 0x9F7710, status: hypothesis, text: "- **色名の実体 = GMST `sHairColorN`（string）**、EXE の登録 thunk は `0x9F7710`(`sHairColor0`)・`0x9F7730`(`sHairColor1`)… `0x9F78F0`(`sHairColor15`)（stride `0x20`）、オブジェクトは `0xB39338 + i*8`。EXE 既定値は `sHairColorN` 自身（placeholder）だが、**ESM が実名で上書き**する `[確定(ESM)]`:"}
  - {target: 0xB394D8, status: hypothesis, text: "- 補助: `0xB394D8` = GMST **`sCustomColor`**（EDID `0xA63DB0`、値 `0xA63DC0`=\"Custom color\"、thunk `0x9F7DC0`）。"}
  - {target: 005c7ba0, status: hypothesis, text: "- **HAIR リストが空**（`FUN_005c7ba0` `0x5C86E7`）: 値を **`[0xB38B80]`** にする。`0xB38B80` は GMST **`sBald`**（EDID `0xA60810`）で、値は **`\"Bald\"`**（`0xA60818`、thunk `0x9F23D0`）`[確定(ESM)]`。"}
  - {target: 0x5C86E7, status: hypothesis, text: "- 生バイト `0x5C86E7`: `8b 0d 80 8b b3 00`(`mov ecx,[0xB38B80]`) ; `a1 88 8f b3 00`(`mov eax,[0xB38F88]`) ; `51 68 b4 0f 00 00`(`push ecx; push 0xFB4`)。"}
  - {target: 0x5C8751, status: hypothesis, text: "- この分岐は **Main 頁の `sHair`(button) の値だけ**を \"Bald\" にする（続く `0x5C8751` は `sStyle` の min/max を `[0,-1]` にするだけで、`sStyle` の値は書かない→ Hair 頁の Style トグルは placeholder の 10 空白のまま）。"}
  - {target: 0xB38B80, status: hypothesis, text: "- **訂正（v670 §3 の記述）**: v670 は「空文字 `[0xB38B80]`」と記したが、実体は GMST `sBald` の値 **\"Bald\"** であり空文字ではない（v670 は「空文字」の語のみ誤り、分岐アドレスは正しい）。"}
  - {target: 0x5C7E3D, status: hypothesis, text: "- **EYES リストが空**: `ENAM` 空なら `0x5C7E3D` のグローバル eye フォールバックで `EyeDefault` を探し、見つかれば `[eyeDefault+0x1C]`＝**FULL 名 \"Blue\"**（`0x5C7E9A`）を書く（v671）。フォールバックも見つからなければ（`0x5C7E84 mov ebp,ebx`）Eyes の値は**書かれない**＝toggle 生成時の placeholder（10 空白）のまま `[部分確定]`。"}
  - {target: 0xA2F7EC, status: hypothesis, text: "- **レコードは在るが FULL が null**: `0xA2F7EC`（空文字列）を書く（§3）。"}
  - {target: 005c93f0, status: hypothesis, text: "- 0. のとおり slider template（103）に**値テキスト子が無い**。slider の user6 は marker id で、`FUN_005c93f0` が **`SetFloat`**（`0x5C953E`）で書く `[確定(命令)]`。"}
  - {target: 0xB38F98, status: hypothesis, text: "- Age の要素実体は `0xB38F98`（GMST `sAge`、EDID `0xA6298C`、既定値 `0xA62994`=\"Age\"、thunk `0x9F6890`）。**\"Age\" はラベル（user2）であって値テキストではない**。"}
  - {target: 0x5273A0, status: hypothesis, text: "- Age の実値（内部）は正規化スライダ `[0,1]` で、ゲーム年齢は既存裁定 `V-660-A2`（`tmp/re/v660_random_reset_eyes_race_ruling.md`）の `raw = value*50 + 15 ∈ [15,65]`（`0x5273A0` clamp）で得る。**数値として表示するなら port 側の整形**（原作は描かない）。ここで port が「Age は数値」を出すなら、その整数化は port 固有の追加で、原作アドレスに対応物は無い `[確定(命令)(negative)]`。"}
  - {target: 005c7ba0, status: hypothesis, text: "| 値文字列を決める関数とアドレス | **`FUN_005c7ba0`**（Race `0x5C8100`/`0x5C8170`、Hair `0x5C850A`/`0x5C85DA`、Style `0x5C8565`/`0x5C864A`、Eyes `0x5C7D26`/`0x5C7DB1`/`0x5C7E9A`、Description `0x5C8209`/`0x5C823F`、Gender `0x5C8D70`）。HairColor は **`FUN_005c5f00`**（`0x5C6212`/`0x5C6221`）と **`FUN_005c5c30`**（`0x5C5E3A`）。書込先は全件 **trait `0xFB4`=user6**、`SetString 0x58CED0` | `[確定(命令)]` |"}
  - {target: 0x1C, status: hypothesis, text: "| EYES/HAIR の NAME（FULL）の読み方 | **`[form+0x1C]`**（`TESFullName.name` の data ポインタ）。null → `0xA2F7EC`（空）。EDID ではない（ESM `EyeDefault` FULL=\"Blue\" と一致） | `[確定(命令)]`／`[部分確定]`（`+0x1C`=`TESFullName` の同定は構造推定） |"}
  - {target: 0x930, status: hypothesis, text: "| HairColor の色名 | テーブル **`[this+0x930+idx*8]`**（builder が GMST `sHairColorN` の値を `sprintf` で格納）。RGB 変更時は GMST **`sCustomColor`**=\"Custom color\"。hair bit3 立 → 空 | `[確定(命令)]`／`[確定(ESM)]` |"}
  - {target: 0xB38B80, status: hypothesis, text: "| 値が無い場合（リスト空） | HAIR 空 → **\"Bald\"**（GMST `sBald` `0xB38B80`、`0x5C86F3`）。EYES 空 → EyeDefault の FULL 名、無ければ未書込（placeholder 10 空白）。行は常時描画 | `[確定(命令)]`／`[確定(ESM)]` |"}
  - {target: 0x5C953E, status: hypothesis, text: "| Age の数値整形 | **原作に無い**。slider の user6 は marker id（`SetFloat 0x5C953E`）で、値テキスト子も無い。表示するなら port 固有（実値は `value*50+15`） | `[確定(命令)(negative)]` |"}
  - {target: 0xFB0, status: hypothesis, text: "| label と value のスロット分離 | label=`user2`(`0xFB0`)、value=`user6`(`0xFB4`)。同一関数が両者を別命令で書く | `[確定(命令)]`／`[確定(XML)]` |"}
  - {target: 005c4630, status: hypothesis, text: "- **A. 同一関数がラベルと値を別スロットへ書く（toggle 生成 `FUN_005c4630`）**: `0x5C4721 push 0xFB0`（label・ラベル文字列 `ebp`）と `0x5C4798 push 0xFB4`（value・placeholder `0xA6D30C`）が別命令・別 trait。生バイト `55 68 b0 0f 00 00` と `68 b4 0f 00 00`。→ 「値は label と同一スロット」仮説は成立しない `[確定(命令)]`。"}
  - {target: 005c7ba0, status: hypothesis, text: "- **B. 値関数は label を書かない**: `FUN_005c7ba0`（`0x5C7BA0`〜`0x5C91E0`）に `push 0xFB4` は **13 件**、`push 0xFB0` は **0 件**（最近傍は前 `0x5C4721`／後 `0x5C94EE`）。→ 値の書き手は label を触らない `[確定(命令)]`。"}
  - {target: 005c93f0, status: hypothesis, text: "- **C. slider は label=文字列／user6=数値で別種**: `FUN_005c93f0` の `0x5C94EE push 0xFB0`→`call 0x58CED0`（`SetString`）に対し `0x5C953E push 0xFB4`→`call 0x58CEB0`（`SetFloat`）。同じ tile でも書込先 trait と値型が異なる `[確定(命令)]`。"}
  - {target: 0x5C86E7, status: hypothesis, text: "- **E. 空リストは「空文字」ではなく \"Bald\"**: `0x5C86E7` が渡す `[0xB38B80]` は GMST `sBald`（値 \"Bald\"）であって `0xA2F7EC`（空文字列）ではない。両者は別アドレス・別用途（`0xA2F7EC` は FULL=null のフォールバック、`0xB38B80` はリスト空の値）`[確定(命令)]`／`[確定(ESM)]`。"}
  - {target: 0x5C7EFC, status: hypothesis, text: "- **U-1**: Eyes が「ENAM 空 ∧ EyeDefault 不在」のとき、値（user6）が **書かれない**のか、別経路で書かれるのか。`0x5C7EFC` 以降（Eyes range 設定 0x5C7F53/0x5C7FBC）に `SetString(…,0xFB4,…)` が無いことは確認したが、他関数（`FUN_005c3e10` 系）からの補完は未追跡 `[部分確定]`。"}
  - {target: 0xB38B80, status: hypothesis, text: "- **U-2**: `0xB38B80`（GMST `sBald`）の値が実行時に ESM で上書きされるか（vanilla ESM に `sBald` GMST があるかは未確認。EXE 既定は \"Bald\"）`[部分確定]`。"}
  - {target: 0x1C, status: hypothesis, text: "- **U-3**: `[form+0x1C]` が TESFullName 先頭（data ポインタ）である直接の型根拠。`+0x1C` の値が `FUN_005c3440`/`0x58CED0` の文字列引数として使われることと、ESM FULL 名との一致で同定したに留まる `[部分確定]`。"}
  - {target: 0xB39520, status: hypothesis, text: "- **U-4**: Gender の値テキスト源 `[0xB39520]`/`[0xB39528]`（\"Male\"/\"Female\"）の実体（GMST 名と登録 thunk）は本裁定の範囲外 `[未確定]`。"}
  - {target: 0x5CA1DE, status: hypothesis, text: "- **U-5**: 0x5CA1DE 以降の色名テーブル構築ループが 16 色を一括生成する単位（unroll の終端）と、`0x5CBD19` の `[this+idx*8+0x930]` 読者の役割 `[部分確定]`。"}
  - {target: 0xFB4, status: hypothesis, text: "- port が描くべき「値テキスト」の受け皿は **user6（`0xFB4`）に相当する値文字列**で、label（user2）とは別フィールド。toggle 行（Eyes/Style/HairColor/Race/Gender）は値文字列を表示、slider 行（Age/Complexion）には原作の値テキストは無い（描くなら port 固有）。"}
  - {target: 005c7ba0, status: hypothesis, text: "- probe `v677_probe.py`（`FUN_005c7ba0` 全域＋`push 0xFB4`/`0xFB0` 全走査）、`v677_probe2.py`（SetString/SetFloat 同定・toggle 生成・HairColor 経路・文字列 bytes）、`v677_probe3.py`（button/slider 生成・0x930 テーブル・GMST thunk）、`v677_probe4.py`（`sHairColorN` EDID の push 全走査・builder call census）、`v677_probe5.py`（builder 呼出表・GMST 既定値・即値参照）、`v677_probe6.py`（slider 生成 `FUN_005c93f0`）、`v677_probe7.py`（`0xB394D8`=`sCustomColor`・ESM 色名抽出）、`v677_probe8.py`（`0xB38B80`=`sBald`・空 Eyes 経路）。すべて EXIT=0。"}
  - {target: 0x5C86E7, status: hypothesis, text: "- 先行裁定との整合: v666 §1/§10（値は user6、行は常時描画）、v670 §3（空分岐アドレス `0x5C86E7`。**「空文字」の語のみ訂正**）、v671 §1/§4（EyeDefault=FULL \"Blue\"）、v635 §2（toggle 式）、`docs/chargen_ui_spec.md` §4（user2=label / user6=value）。"}
  - {target: 0xB38B80, status: hypothesis, text: "- 訂正の記録: v670 §3 の「空リスト → 空文字 `[0xB38B80]`」は実体 **\"Bald\"**（GMST `sBald`）。v670 の分岐アドレス・機構は維持。"}
値表: claims.tsv#37495-37584, targets.tsv

# v677 裁定書 — chargen 値テキスト（user6）の供給元（#227）

- チケット: **#227**（toggle/slider 行の「マーカー／値テキスト／トラック」を正典 XML に合わせる）。
- 対象: `Oblivion.exe` v1.2.0416（7,898,624 B、image base `0x400000`）／`Oblivion.esm`（277,504,985 B、read-only）／`race_sex_menu.xml`（`D:\re\race_sex_menu.xml`）。
- 取得手段: **capstone 5.0.7**（PE `.text` 断片逆アセンブル＋即値走査）と自作 ESM 走査。GhidraMCP 不使用。
- 参考 XML: `race_sex_menu.xml` L402-560（toggle template 102）／L562-684（slider template 103）／L685-705（text template 104）。
- 先行: `tmp/re/v666_hair_eye_apply_path.md`（適格フィルタ／bit0,1,2）・`tmp/re/v670_hair_list_build.md`（リスト構築）・`tmp/re/v671_eye_default.md`（EyeDefault=EYES `0x27308`）・`tmp/re/v635_style_haircolor_ruling.md`（toggle 式・min/max はコード供給）・`docs/chargen_ui_spec.md` §4/§10。
- 判定語彙: `[確定(命令)]` / `[確定(ESM)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。知り方は各結論の散文に付す。
- probe（`D:\re\`、すべて EXIT=0、capstone 5.0.7）: `v677_probe.py`〜`v677_probe8.py`、出力は同名 `_out.txt`。`%TEMP%` 不使用。
- **1 行結論**: 行の「値」は tile **user6（trait `0xFB4`）**、ラベルは **user2（`0xFB0`）**。値は `FUN_005c7ba0`（Race/Hair/Style/Eyes）と `FUN_005c5f00`/`FUN_005c5c30`（HairColor）が **`SetString`** で書き、レコードの **`[form+0x1C]`（FULL 名 data ポインタ）** を渡す。slider（Age/Complexion）の user6 は**文字列ではなく数値（marker id を `SetFloat`）**で、template に値テキスト子が無い。

---

## 事実

### 0. スロットの同定: label=user2(`0xFB0`) / value=user6(`0xFB4`) `[確定(XML)]`／`[確定(命令)]`

- XML template `race_template_toggle`（id 102）は 2 つの `<text>` 子を持つ `[確定(XML)]`（`race_sex_menu.xml`）:
  - `race_template_toggle_label`（L464-472）: `<string> <copy src="parent()" trait="user2"/> </string>`。
  - `race_template_toggle_value`（L490-506）: `<string> <copy src="parent()" trait="user6"/> </string>`、`<justify> center`、`wrapwidth 250`、`x = parent.width/2`、`y = (parent.height - me.height)/2 + 5`。
- trait 値（v635 §4.1 / XOBSE `eTileValue`）: **`0xFB0` = user2（label）**、**`0xFB4` = user6（value, "current string - set by code from current index"）**。XML の `<user2> Label </user2>`（L432）と `<user6> Value </user6>`（L436）が既定。
- slider template `race_template_slider`（id 103、L562-684）には **値テキスト子が無い**。あるのは `race_template_slider_label`（L615、`parent().user2` を読む）のみ。`user6` は `<!-- id for marker -->`（L581）で、子バーが `<user6> <copy src="parent()" trait="user6"/> </user6>`（L645）と読む。
- `SetString` = **`0x58CED0`**（`ret 8`、`0x58CED5 call 0x58B220` で trait→tile 解決 → `0x58CA50`。既知サイト `0x5CBC6F`＝`race_name` の `SetString(tile,0xFDE,name)` と一致）`[確定(命令)]`。
  - 生バイト（`0x5CBC67`）: `8b 4e 30 68 de 0f 00 00` ＝ `mov ecx,[esi+0x30]; push 0xFDE`。
- `SetFloat` = **`0x58CEB0`**（`ret 8`、`0x58CAC8 call 0x58CA00`）`[確定(命令)]`。

### 1. 行ジェネレータ（builder）が書くスロット `[確定(命令)]`

builder `FUN_005ca010`（Main ページ 0x5CA3xx-0x5CA58x）は 3 種のジェネレータを呼ぶ。呼出順と要素（`GameSetting` 実体）:

| 行（Main） | ジェネレータ | 呼出 | 要素実体 |
|---|---|---|---|
| Race（button） | `FUN_005c4480` | `0x5CA491` | `[0xB38F78]`(sRace) |
| Face（button） | `FUN_005c4480` | `0x5CA4D5` | `[0xB38F80]`(sFace) |
| Hair（button） | `FUN_005c4480` | `0x5CA518` | `[0xB38F88]`(sHair) |
| Eyes（toggle） | `FUN_005c4630` | `0x5CA53A` | `[0xB38F90]`(sEyes) |
| Age（slider） | `FUN_005c93f0` | `0x5CA55E` | `[0xB38F98]`(sAge) |
| Complexion（slider） | `FUN_005c93f0` | `0x5CA582` | `[0xB38FA0]`(sComplexion) |

- **toggle 生成 `FUN_005c4630`**: label を **`0x5C4721 push 0xFB0`** で、値の初期 placeholder を **`0x5C4798 push 0xFB4`**（文字列 `0xA6D30C`）で書く `[確定(命令)]`。
  - 生バイト `0x5C4720`: `55 68 b0 0f 00 00`（`push ebp`（ラベル文字列）; `push 0xFB0`）→ `0x5C4728 call 0x58CED0`。
  - 生バイト `0x5C4793`: `68 0c d3 a6 00 68`（`push 0xA6D30C`; `push 0xFB4`）→ `0x5C479F call 0x58CED0`。
  - `0xA6D30C` = **10 個の空白 `'          '`**（初期値テキストは空白。後で `FUN_005c7ba0` が上書き）。
- **slider 生成 `FUN_005c93f0`**: label を **`0x5C94EE push 0xFB0`**（`SetString`、要素名＝"Age" 等）で、user6 を **`0x5C953E push 0xFB4`（`SetFloat`）** で書く `[確定(命令)]`。
  - 生バイト `0x5C94EE`: `68 b0 0f 00 00 8b`（`push 0xFB0`）→ `0x5C94F5 call 0x58CED0`。
  - 生バイト `0x5C9534`: `db 44 24 18 51 8b ce d9 1c 24 68 b4`（`fild [esp+0x18]`; `push ecx`; `mov ecx,esi`; `fstp [esp]`; `push 0xFB4`）→ `0x5C9543 call 0x58CEB0`（**数値＝marker id**）。
- **button 生成 `FUN_005c4480`**: label を `0x5C4586 push 0xFB0`（`SetString`）、user6 を `0x5C45BD push 0xFB4`（`SetString`、button 名）で書く `[確定(命令)]`。

### 2. 値テキストの書き手 `FUN_005c7ba0`（Race/Hair/Style/Eyes/Description/Gender）`[確定(命令)]`

`FUN_005c7ba0`（`0x5C7BA0`〜`0x5C91E0`）内の `push 0xFB4`（値）サイトは **13 件**、`push 0xFB0`（ラベル）サイトは **0 件**。値は要素ごとに次の要素実体へ `SetString` される:

| # | アドレス | 要素実体（pane × tile） | 渡す文字列 |
|---|---|---|---|
| 1 | `0x5C7D26` | `[0xB38F90]`(sEyes) × `[0xB38F70]`(Main) | `[eyes+0x1C]`（EYES FULL 名） |
| 2 | `0x5C7DB1` | `[0xB38F90]` × Main | `[eyes+0x1C]`（現在の eye） |
| 3 | `0x5C7E9A` | `[0xB38F90]` × Main | `[eyeDefault+0x1C]`（ENAM 空時のフォールバック） |
| 4 | `0x5C8100` | `[0xB38F78]`(sRace) × Main | `[race+0x1C]`（RACE FULL 名） |
| 5 | `0x5C8170` | `[0xB38F78]` × `[0xB38F78]`(Race 頁) | `[race+0x1C]` |
| 6 | `0x5C8209` | `[0xB38FB0]`(sRaceDescription) × Race | `DESC` サブレコード（成功時） |
| 7 | `0x5C823F` | `[0xB38FB0]` × Race | `0xA36430`（`" "`、DESC 不在時） |
| 8 | `0x5C850A` | `[0xB38F88]`(sHair) × Main | `[hair+0x1C]`（HAIR FULL 名） |
| 9 | `0x5C8565` | `[0xB38FB8]`(sStyle) × `[0xB38F88]`(Hair 頁) | `[hair+0x1C]` |
| 10 | `0x5C85DA` | `[0xB38F88]` × Main | `[hair+0x1C]`（現在の hair） |
| 11 | `0x5C864A` | `[0xB38FB8]` × Hair | `[hair+0x1C]` |
| 12 | `0x5C86F3` | `[0xB38F88]` × Main | `[0xB38B80]`（**空リスト時 = GMST `sBald` = "Bald"**、§4） |
| 13 | `0x5C8D70` | `[0xB38FA8]`(sGender) × `[0xB38F78]`(Race) | `[0xB39520]`/`[0xB39528]`（Male/Female） |

- 代表バイト列 `0x5C7D10`: `8b 4c 24 14`(`mov ecx,[esp+0x14]`=form) ; `8b 41 1c`(`mov eax,[ecx+0x1C]`) ; `3b c3 75 05`(`cmp eax,ebx; jne +5`) ; `b8 ec f7 a2 00`(`mov eax,0xA2F7EC`) ; `50`(`push eax`) … `0x5C7D26 push 0xFB4`（`68 b4 0f 00 00`）。
- スタイル／Eyes の値経路は対（v666 §1 の構造的対）で、`FUN_005c5b00`（Style apply）→ `FUN_005c50a0`／`FUN_005c9980`（Eyes apply）→ `FUN_005c3e10` が採用レコードを決め、その form の `+0x1C` を表示する。

### 3. EYES / HAIR の FULL 名の読み方 = `[form + 0x1C]` `[確定(命令)]`／`[部分確定]`

- 読取命令（すべて同型）:
  - Eyes: `0x5C7D14 mov eax,[ecx+0x1C]`（`ecx` = EYES レコード。`0x5C7CE1 mov ecx,[eax]` で list node→form）。
  - Hair/Style: `0x5C84F7 mov eax,[ebp+0x1C]`（`ebp` = HAIR レコード。`0x5C84B0 mov ebp,[eax]` で node→form）。
  - Race: `0x5C80EE mov eax,[ebp+0x1C]`。
  - EyeDefault: `0x5C7E88 mov eax,[ebp+0x1C]`。
- `+0x1C` は **`TESFullName.name` の BSFixedString data ポインタ**（TESForm の先頭メンバ）。**null なら `0xA2F7EC`（`00 00 00 00` = 空文字列）に差し替える**（`0x5C7D1B`/`0x5C7DA6`/`0x5C84FE`/`0x5C8559`/`0x5C80F5`/`0x5C8165` の各 `mov eax,0xA2F7EC`）`[確定(命令)]`。
- **ESM の FULL サブレコードと一致**（実測）: `EyeDefault`（EYES `0x27308`）`FULL = "Blue"`、`ICON = "Characters\Eyes\EyeDefault.dds"`（v671 §1）。→ 表示名は **EDID ではなく FULL** `[確定(ESM)]`。
- 生バイト `0x5C8505`: `88 8f b3 00`（`[0xB38F88]` の一部）`50 68 b4 0f`（`push eax; push 0xFB4`）。

### 4. HairColor の値テキスト = 色名テーブル `[this + 0x930 + idx*8]` `[確定(命令)]`／`[確定(ESM)]`

- **適用（index 変更）`FUN_005c5f00`**（`0x5C5F00`〜`0x5C62C2`）:
  - `0x5C620D call 0x9828C0`（GetFloat(user0)→int idx）→ `0x5C6212 lea eax,[esi+eax*8+0x930]` → `0x5C6219 mov eax,[eax]`（**色名文字列**）→ `0x5C621B push eax` → `0x5C6221 push 0xFB4` → `SetString`。
  - 生バイト `0x5C6212`: `8d 84 c6 30 09 00 00 8b 00 50 a1 30`。
  - 現在 hair の `[hair+0x48]` **bit3(0x8) が立つときは空文字**（`0x5C624A push 0xA2F7EC`; `0x5C624F push 0xFB4`）`[確定(命令)]`。bit3 は v666 §8 の 4 件（`KhajiitWisps` 等）。
- **RGB 合成 `FUN_005c5c30`**（`0x5C5C30`〜`0x5C5EF5`）: bit3 非立なら **`0x5C5E3A mov eax,[0xB394D8]`**（= GMST **`sCustomColor` の値 "Custom color"**）を `0x5C5E45 push 0xFB4` で書く。bit3 立なら `0x5C5E73 push 0xA2F7EC`（空）`[確定(命令)]`。
  - 生バイト `0x5C5E3A`: `a1 d8 94 b3 00 50 a1 30 93 b3`。
  - `FUN_005c34d0` も `0x5C3A26 mov eax,[0xB394D8]`（"Custom color"）→ `0x5C3A31 push 0xFB4` で同値を書く（hair 再適用時の経路）。
- **色名テーブル `[this+0x930]` の構築**（builder Main 頁 `0x5CA1DE`〜`0x5CA45x`）`[確定(命令)]`:
  - `0x5CA1DE mov ecx,[0xB393B8]`(`iHairColor00`) → `0x5CA1EA mov [esi+0x8F0],ecx`（packed 色）。
  - `0x5CA1EC mov edx,[0xB39338]`(**string GMST `sHairColor0`**) → `0x5CA1F3 lea eax,[esi+0x930]` → `0x5CA1FF call 0x402E30`（**`sprintf(+0x930, "%s", 色名)`**、`0xA2F864`="%s"）。
  - 以降 `0x5CA204`/`0x5CA210`/`0x5CA217`… が `+0x8F4/+0x938`, `+0x8F8/+0x940` … と 16 色ぶん繰り返す。**`+0x8F0+i*4` = packed 色（`iHairColorN` GMST）／`+0x930+i*8` = 名前（`sHairColorN` GMST）**。
  - `FUN_005c5f00` は `[this+0x930+idx*8]`、`FUN_005c3xxx`（`0x5C39EE`）と builder 末尾（`0x5CBD19`）も同テーブルを読む。
- **色名の実体 = GMST `sHairColorN`（string）**、EXE の登録 thunk は `0x9F7710`(`sHairColor0`)・`0x9F7730`(`sHairColor1`)… `0x9F78F0`(`sHairColor15`)（stride `0x20`）、オブジェクトは `0xB39338 + i*8`。EXE 既定値は `sHairColorN` 自身（placeholder）だが、**ESM が実名で上書き**する `[確定(ESM)]`:

| idx | EDID | ESM 値 |
|---:|---|---|
| 0 | `sHairColor0` | `Bright Grey` |
| 1 | `sHairColor1` | `Charcoal` |
| 2 | `sHairColor2` | `Black` |
| 3 | `sHairColor3` | `Bright Blonde` |
| 4 | `sHairColor4` | `Rose Blonde` |
| 5 | `sHairColor5` | `Light Brown` |
| 6 | `sHairColor6` | `Cool Brown` |
| 7 | `sHairColor7` | `Auburn` |
| 8 | `sHairColor8` | `Copper` |
| 9 | `sHairColor9` | `Golden Blonde` |
| 10 | `sHairColor10` | `Bright Copper` |
| 11 | `sHairColor11` | `Mahogany` |
| 12 | `sHairColor12` | `Blue Black` |
| 13 | `sHairColor13` | `Dark Brown` |
| 14 | `sHairColor14` | `Grey` |
| 15 | `sHairColor15` | `Satin Blonde` |

- 補助: `0xB394D8` = GMST **`sCustomColor`**（EDID `0xA63DB0`、値 `0xA63DC0`="Custom color"、thunk `0x9F7DC0`）。

### 5. 値が無い場合（リスト空）の表示 `[確定(命令)]`／`[確定(ESM)]`

- **HAIR リストが空**（`FUN_005c7ba0` `0x5C86E7`）: 値を **`[0xB38B80]`** にする。`0xB38B80` は GMST **`sBald`**（EDID `0xA60810`）で、値は **`"Bald"`**（`0xA60818`、thunk `0x9F23D0`）`[確定(ESM)]`。
  - 生バイト `0x5C86E7`: `8b 0d 80 8b b3 00`(`mov ecx,[0xB38B80]`) ; `a1 88 8f b3 00`(`mov eax,[0xB38F88]`) ; `51 68 b4 0f 00 00`(`push ecx; push 0xFB4`)。
  - この分岐は **Main 頁の `sHair`(button) の値だけ**を "Bald" にする（続く `0x5C8751` は `sStyle` の min/max を `[0,-1]` にするだけで、`sStyle` の値は書かない→ Hair 頁の Style トグルは placeholder の 10 空白のまま）。
  - **訂正（v670 §3 の記述）**: v670 は「空文字 `[0xB38B80]`」と記したが、実体は GMST `sBald` の値 **"Bald"** であり空文字ではない（v670 は「空文字」の語のみ誤り、分岐アドレスは正しい）。
- **EYES リストが空**: `ENAM` 空なら `0x5C7E3D` のグローバル eye フォールバックで `EyeDefault` を探し、見つかれば `[eyeDefault+0x1C]`＝**FULL 名 "Blue"**（`0x5C7E9A`）を書く（v671）。フォールバックも見つからなければ（`0x5C7E84 mov ebp,ebx`）Eyes の値は**書かれない**＝toggle 生成時の placeholder（10 空白）のまま `[部分確定]`。
- **レコードは在るが FULL が null**: `0xA2F7EC`（空文字列）を書く（§3）。
- いずれの場合も**行は常に描画**（値テキストが空になるだけ。行を隠す分岐は無い＝v670 §10/v666 §10 追認）。

### 6. Age（slider）は数値テキストではない `[確定(命令)]`

- 0. のとおり slider template（103）に**値テキスト子が無い**。slider の user6 は marker id で、`FUN_005c93f0` が **`SetFloat`**（`0x5C953E`）で書く `[確定(命令)]`。
- Age の要素実体は `0xB38F98`（GMST `sAge`、EDID `0xA6298C`、既定値 `0xA62994`="Age"、thunk `0x9F6890`）。**"Age" はラベル（user2）であって値テキストではない**。
- → **原作に Age の数値値テキスト（user6 文字列）は存在しない**。原作の Age 行は「label "Age"（user2）＋ バー／マーカー（user6=marker id 数値）」のみ。
- Age の実値（内部）は正規化スライダ `[0,1]` で、ゲーム年齢は既存裁定 `V-660-A2`（`tmp/re/v660_random_reset_eyes_race_ruling.md`）の `raw = value*50 + 15 ∈ [15,65]`（`0x5273A0` clamp）で得る。**数値として表示するなら port 側の整形**（原作は描かない）。ここで port が「Age は数値」を出すなら、その整数化は port 固有の追加で、原作アドレスに対応物は無い `[確定(命令)(negative)]`。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| 値文字列を決める関数とアドレス | **`FUN_005c7ba0`**（Race `0x5C8100`/`0x5C8170`、Hair `0x5C850A`/`0x5C85DA`、Style `0x5C8565`/`0x5C864A`、Eyes `0x5C7D26`/`0x5C7DB1`/`0x5C7E9A`、Description `0x5C8209`/`0x5C823F`、Gender `0x5C8D70`）。HairColor は **`FUN_005c5f00`**（`0x5C6212`/`0x5C6221`）と **`FUN_005c5c30`**（`0x5C5E3A`）。書込先は全件 **trait `0xFB4`=user6**、`SetString 0x58CED0` | `[確定(命令)]` |
| EYES/HAIR の NAME（FULL）の読み方 | **`[form+0x1C]`**（`TESFullName.name` の data ポインタ）。null → `0xA2F7EC`（空）。EDID ではない（ESM `EyeDefault` FULL="Blue" と一致） | `[確定(命令)]`／`[部分確定]`（`+0x1C`=`TESFullName` の同定は構造推定） |
| HairColor の色名 | テーブル **`[this+0x930+idx*8]`**（builder が GMST `sHairColorN` の値を `sprintf` で格納）。RGB 変更時は GMST **`sCustomColor`**="Custom color"。hair bit3 立 → 空 | `[確定(命令)]`／`[確定(ESM)]` |
| 値が無い場合（リスト空） | HAIR 空 → **"Bald"**（GMST `sBald` `0xB38B80`、`0x5C86F3`）。EYES 空 → EyeDefault の FULL 名、無ければ未書込（placeholder 10 空白）。行は常時描画 | `[確定(命令)]`／`[確定(ESM)]` |
| Age の数値整形 | **原作に無い**。slider の user6 は marker id（`SetFloat 0x5C953E`）で、値テキスト子も無い。表示するなら port 固有（実値は `value*50+15`） | `[確定(命令)(negative)]` |
| label と value のスロット分離 | label=`user2`(`0xFB0`)、value=`user6`(`0xFB4`)。同一関数が両者を別命令で書く | `[確定(命令)]`／`[確定(XML)]` |

---

## 陰性対照

- **A. 同一関数がラベルと値を別スロットへ書く（toggle 生成 `FUN_005c4630`）**: `0x5C4721 push 0xFB0`（label・ラベル文字列 `ebp`）と `0x5C4798 push 0xFB4`（value・placeholder `0xA6D30C`）が別命令・別 trait。生バイト `55 68 b0 0f 00 00` と `68 b4 0f 00 00`。→ 「値は label と同一スロット」仮説は成立しない `[確定(命令)]`。
- **B. 値関数は label を書かない**: `FUN_005c7ba0`（`0x5C7BA0`〜`0x5C91E0`）に `push 0xFB4` は **13 件**、`push 0xFB0` は **0 件**（最近傍は前 `0x5C4721`／後 `0x5C94EE`）。→ 値の書き手は label を触らない `[確定(命令)]`。
- **C. slider は label=文字列／user6=数値で別種**: `FUN_005c93f0` の `0x5C94EE push 0xFB0`→`call 0x58CED0`（`SetString`）に対し `0x5C953E push 0xFB4`→`call 0x58CEB0`（`SetFloat`）。同じ tile でも書込先 trait と値型が異なる `[確定(命令)]`。
- **D. XML テンプレートの読取先が別**: `race_template_toggle_label` L465 は `parent().user2`、`race_template_toggle_value` L491 は `parent().user6`。値テキスト子は `user2` を読まない `[確定(XML)]`。
- **E. 空リストは「空文字」ではなく "Bald"**: `0x5C86E7` が渡す `[0xB38B80]` は GMST `sBald`（値 "Bald"）であって `0xA2F7EC`（空文字列）ではない。両者は別アドレス・別用途（`0xA2F7EC` は FULL=null のフォールバック、`0xB38B80` はリスト空の値）`[確定(命令)]`／`[確定(ESM)]`。

---

## 未確定

- **U-1**: Eyes が「ENAM 空 ∧ EyeDefault 不在」のとき、値（user6）が **書かれない**のか、別経路で書かれるのか。`0x5C7EFC` 以降（Eyes range 設定 0x5C7F53/0x5C7FBC）に `SetString(…,0xFB4,…)` が無いことは確認したが、他関数（`FUN_005c3e10` 系）からの補完は未追跡 `[部分確定]`。
- **U-2**: `0xB38B80`（GMST `sBald`）の値が実行時に ESM で上書きされるか（vanilla ESM に `sBald` GMST があるかは未確認。EXE 既定は "Bald"）`[部分確定]`。
- **U-3**: `[form+0x1C]` が TESFullName 先頭（data ポインタ）である直接の型根拠。`+0x1C` の値が `FUN_005c3440`/`0x58CED0` の文字列引数として使われることと、ESM FULL 名との一致で同定したに留まる `[部分確定]`。
- **U-4**: Gender の値テキスト源 `[0xB39520]`/`[0xB39528]`（"Male"/"Female"）の実体（GMST 名と登録 thunk）は本裁定の範囲外 `[未確定]`。
- **U-5**: 0x5CA1DE 以降の色名テーブル構築ループが 16 色を一括生成する単位（unroll の終端）と、`0x5CBD19` の `[this+idx*8+0x930]` 読者の役割 `[部分確定]`。

---

## #227 への含意

- port が描くべき「値テキスト」の受け皿は **user6（`0xFB4`）に相当する値文字列**で、label（user2）とは別フィールド。toggle 行（Eyes/Style/HairColor/Race/Gender）は値文字列を表示、slider 行（Age/Complexion）には原作の値テキストは無い（描くなら port 固有）。
- 値の内容:
  - **Race/Hair/Style/Eyes** = 選択レコードの **FULL 名**（EYES/HAIR/RACE の `FULL` サブレコード）。null は空。
  - **HairColor** = GMST **`sHairColorN`**（ESM 実名 16 種 §4 の表）／RGB 手動時は **"Custom color"**（`sCustomColor`）。hair bit3 立は空。
  - **リスト空の Hair** = **"Bald"**（`sBald`）。
  - **Eyes 空** = EyeDefault の FULL 名（例 "Blue"）。
  - **Age** = 原作に数値テキスト無し。
- port 側の次作業: ESM から GMST `sHairColor0..15` / `sBald` / `sCustomColor` を読み、EYES/HAIR/RACE の FULL 名を値スロットへ流す。`UIToggle` の値テキスト描画は `race_template_toggle_value`（user6, justify center, wrap 250, x=w/2, y=(H−h)/2+5）に合わせる。checkbox 箱の撤去／マーカー置換の裁定は #227 の「次」で人間が決める（TODO.md #227 の裁定事項）。

---

## 来歴

- 2026-12-04 起票（採番 v677）。依頼 R7: 値テキストの供給元（#227）。
- probe `v677_probe.py`（`FUN_005c7ba0` 全域＋`push 0xFB4`/`0xFB0` 全走査）、`v677_probe2.py`（SetString/SetFloat 同定・toggle 生成・HairColor 経路・文字列 bytes）、`v677_probe3.py`（button/slider 生成・0x930 テーブル・GMST thunk）、`v677_probe4.py`（`sHairColorN` EDID の push 全走査・builder call census）、`v677_probe5.py`（builder 呼出表・GMST 既定値・即値参照）、`v677_probe6.py`（slider 生成 `FUN_005c93f0`）、`v677_probe7.py`（`0xB394D8`=`sCustomColor`・ESM 色名抽出）、`v677_probe8.py`（`0xB38B80`=`sBald`・空 Eyes 経路）。すべて EXIT=0。
- 先行裁定との整合: v666 §1/§10（値は user6、行は常時描画）、v670 §3（空分岐アドレス `0x5C86E7`。**「空文字」の語のみ訂正**）、v671 §1/§4（EyeDefault=FULL "Blue"）、v635 §2（toggle 式）、`docs/chargen_ui_spec.md` §4（user2=label / user6=value）。
- 訂正の記録: v670 §3 の「空リスト → 空文字 `[0xB38B80]`」は実体 **"Bald"**（GMST `sBald`）。v670 の分岐アドレス・機構は維持。
