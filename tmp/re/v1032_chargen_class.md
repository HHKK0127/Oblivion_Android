id: v1032
title: v1032 — chargen クラス一覧の供給元とクラス確定時の player 書き込み
claim: ClassMenu のクラス行は TESDataHandler 0xB33A98 のサブリスト +0x54 を走査し、TESClass+0x60 bit0（FUN_0051BEC0）が立つノードだけを、名前 [node+0x1c] の strcmp 昇順（comparator 0x596C20・0x416650）で並べて class_template（0x585410、0xA6B4E0）から生成する（FUN_00597340 / 0x597340、行 builder 0x5971E0）。ESM CLAS は 111 件で一覧はその部分集合。クラス確定（Done id4）は callback 0x596A00 が [ClassMenu+0x3C] の TESClass* を playerBase（player vfunc+0x170）の [base+0x104] に書き、0x5222D0(base,1) で属性・技能を再計算し、[player+0x184]=0 / [player+0x1DC]=0 等をリセットする。0x662750 は現在クラスが CharactergenClass（0xB37D00=0x230E6）のときだけ既定属性/技能の組から [player+0x650] を選ぶ経路で、クラス確定書き込み自体ではない。0x5222D0 の入力は this=npcBase（[base+0x104] に TESClass* 必須、[base+0xE8] 非0）と bool（クラス変更フラグ、Done 経路は 1）。
status: confirmed
kind: 部分確定
targets: 0xB33A98, 0x597340, 0x51BEC0, 0x596C20, 0x585410, 0x5971E0, 0x596A00, 0x596ADB, 0x5222D0, 0x662750, 0xB37D00, 0x230E6
evidence: 確定(命令), 確定(データ), 部分確定
created: 2026-12-22
split: none

# v1032 — chargen クラス一覧の供給元とクラス確定時の player 書き込み

計測日: 2026-12-22。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
根拠: `docs/Oblivion_decompiled.c`、capstone 逆アセンブル、`tmp/re/v692_classmenu_rows.md`、`tmp/re/v261_clas_service_flags.md`、`tmp/re/v752_class_cmp.md`、`tmp/re/v720_player_fields.md`。

## 1. クラス一覧の供給元とフィルタ

- リストは `[0xB33A98] + 0x54` のサブリスト（TESDataHandler のサブリスト）。`0x59734E mov eax,[0xB33A98]` → `0x597357 add eax,0x54` `[確定(命令)]`。
- 再構築関数 `0x597340` は `0x597346 call 0x5893F0` で `class_list_pane` の子を破棄し、`0x59736B` から `[node+4]` の next チェーンを走査する。
- フィルタは `0x597373 call 0x51BEC0`（実体 `0x51BEC0: return byte[node+0x60] & 1`）。bit0 が 0 のノードは行にしない `[確定(命令)]`。
- ラベルは `[node+0x1C]`（名前文字列、0 なら `0xA2F7EC` の空文字）。行の選択状態は `0x597388 cmp esi,[edi+0x3c]; setne cl; sub ecx,1; and ecx,2` で選択行 2 / 非選択 0 `[確定(命令)]`。
- 順序は名前昇順。挿入 comparator `0x596C20` は両ノードの `[node+0x1C]` を取り `0x596C48 jmp 0x9836C9`（`strcmp`）する。`0x5974A9 push 0x596C20` で `0x416650` に渡す `[確定(命令)]`。
- 行テンプレートは `class_template`（`0x59720C push 0xA6B4E0` → `0x597218 call 0x585410`）。`class_menu.xml` の `<template name="class_template">` と一致する。
- ESM `Oblivion.esm` の CLAS レコードは 111 件（`/mnt/d/re/out/v692_esm.txt`）。一覧は `TESClass+0x60 bit0` を通る部分集合 `[確定(データ)]`。

## 2. クラス確定時の player 書き込み

### 2.1 Done（既存クラス選択）経路

- `0x596FE0`（ClassMenu イベントハンドラ）の id 4（Done）分岐は確認文字列を作り、`0x5970AC call 0x579C10(cb=0x596A00)` を呼ぶ。
- `0x596A00` は `0x596A3B call 0x578D70; 0x596A40 cmp al,2; 0x596A42 jne return` のゲート後、`0x596A48 cmp [ClassMenu+0x3C],0; je return` を確認する。
- `0x596A52..0x596A71` で `[0xB333C4]` の vfunc `+0x170` を呼び（戻りを `B02FB4` に RTTI cast した `ebp` = playerBase）、`0x596AD8 mov ecx,[ClassMenu+0x3C]; 0x596ADB mov [ebp+0x104],ecx` を実行する。`[ClassMenu+0x3C]` は選択済みの `TESClass*` で、クラス formID は `TESClass+0x0C` にある `[確定(命令)]`。
- 直後に `0x5222D0(ebp,1)` を呼び、`[player+0x184]=0`（`0x596AF0`）、`[player+0x1DC]=0`（`0x596AFF`）、`0x65FBB0` / `0x65D610` / `0x66C200` / `0x5B3760` / `0x5DCB70` を呼ぶ。

### 2.2 Create ウィザード確認経路

- `0x5974E0` callback は `FUN_00589B70(0x406)` → `0x5898F0` → RTTI cast で ClassMenu を取得し、`0x578D70()==1` のとき `0x5973F0` を呼ぶ。終了で step=0 / `+0x54=0` に戻す。
- `0x5973FA..0x5973FD` は `[0xB333C4+0x654] = [ClassMenu+0x3C]` を書く（`TESClass*`）。`0x5973F0` 本体は自作クラスオブジェクト `[ClassMenu+0x40]` に画像・名前（`+0x1C`）・特化（`+0x40`）・得意属性 2（`+0x38/+0x3C`）・主要技能 7（`+0x44..`）を設定し、`0x65C620`/`0x416650` で `[0xB33A98]+0x54` へ名前昇順再挿入し、`0x5974B7 [ClassMenu+0x3C] = [ClassMenu+0x40]` とする `[確定(命令)]`。
- したがってウィザード確認直後は `[0xB333C4+0x654]`、実際の player 基底クラス適用は Done 経路の `[playerBase+0x104]` が書き込み先。

## 3. 0x662750 と 0x5222D0 の入力

- `FUN_00662750(param_1)`（`0x662750`）は `0x662756 call 0x5E3320` で現在クラスを取り、`0x66275B mov ecx,[0xB37D00]; 0x662761 cmp ecx,[eax+0x0C]; jne return` で **現在クラスが CharactergenClass（`0xB37D00=0x230E6`）でなければ既存の `[player+0x650]` をそのまま返す**。一致時のみ既知の既定クラス FormID 表 `0xB37C48..0xB37CF8` から `0x4473A0` でクラスを引き、`[param_1+0x650]` に保存・返却する（書込 site `0x66296F` / `0x6629D3` / `0x662A38` / `0x662A5B`、返却 `0x662A61 mov eax,[ebx+0x650]`）`[確定(命令)]`。xOBSE `GameObjects.h` はこのフィールドを `PlayerCharacter::wtfClass // 650 - this is not the player class! use ... npcClass` と注記している `[確定(xOBSE)]`。
- `[player+0x650]` の consumer は `0x662750` の戻り値を受ける 3 呼出元のみ `[確定(命令)]`: `0x4F5890` は `FUN_004F5880`（デバッグ文字列 `0xA48C84` = `GetIsMyClassDefault >> %0.2f`、caller `0x5059FE`）で既定クラスと現在クラス（または双方の `0x6ECC80` 比較結果）を比較する。`0x4F83DF` は `FUN_004F83D0`（`GetIsClass is %0.2f`、caller `0x5059DE`）で既定クラスと条件パラメータのクラス（`[param_2+4]==5` = TESClass）を比較する。`0x505833` は `FUN_00505810`（`ShowClassMenu` script impl、`docs/RE_EXE_REPORT.md` の 0x10D9 `ShowClassMenu` = 0x505810）で、現在クラスが `0x51BEC0` false のとき既定クラスへフォールバックし `0x57AA20`（ClassMenu ラッパ）へ渡す。decompiled C で `[player+0x650]` を直接読む式は `0x662750` 内以外に 0 件。
- `FUN_005222D0(param_1, param_2)`（`0x5222D0`）は `this=param_1` = playerBase（`0x596A00` では `ebp`）、`param_2` = クラス変更フラグ（Done 経路は 1）。冒頭で `[param_1+0xE8]!=0 && [param_1+0x104]!=0` を要求し、`[param_1+0x104]` の TESClass* を読んで属性（`+0x88` 系）と技能（`+0xEC + skillLocal`）のベース値を再計算する（詳細は `v752_class_cmp.md` / `s58_chargen.md` §1.7）。
- `0x5222D0` の class 比較 `0x522321` は `[[param_1+0x104]+0xC]` と `[0xB37D00]` を比較し、`param_1+0xC == 7` のときだけ CharactergenClass 例外を扱う（`v752` の site #2）。
- `[player+0x654]`（xOBSE `PlayerCharacter::unk654`）の参照は decompiled C で **write 1 件のみ** `[確定(命令)]`: `0x5973F3..0x5973FD`（`FUN_005973F0` wizard confirm の `0x5973FA mov eax,[esi+0x3c]; 0x5973FD mov [ecx+0x654],eax`）。read 0 件。Done 経路 `FUN_00596A00` は `0x596AD8 mov ecx,[esi+0x3C]; 0x596ADB mov [ebp+0x104],ecx` と `0x596AE5 call 0x5222D0` を行い、**`[player+0x654]` は更新しない** `[確定(命令)(negative)]`。

## 3.5 iClassCharactergenClass からの遷移と chargen commit `0x5C28F0` の class 比較

- chargen commit `FUN_005C28F0`（`0x5C28F0`）の `0x5C2960..0x5C2986` は、`ecx=[0xB333C4]`（player）で `vfunc+0x170` を呼び `ebp=npcBase` を得た後、`0x5C2970 mov ecx,[0xB333C4]; 0x5C2978 call 0x5E3320` で現在クラスを取り、`0x5C297D mov ecx,[0xB37D00]`（`0x230E6`）と `0x5C2983 cmp ecx,[eax+0x0C]`、`0x5C2986 je 0x5C2ABC` を行う `[確定(命令)]`。
- **一致（まだ CharactergenClass）** の `0x5C2ABC`: `0x5C2ABC push 1; 0x5C2ABE mov ecx,ebp; 0x5C2AC0 call 0x5222D0` の 1 呼出のみで共通後処理へ進む。`0x5C298C..0x5C2AB1` の birthsign/spell 一覧処理、`0x5222D0`、`[player+0x184]=0`（`0x5C29F1`）、`[player+0x1DC]=0`（`0x5C2A01`）、`0x65FBB0`/`0x65D610`/`0x66C200` 等の再計算は **実行しない**。
- **不一致（Done で選択クラスが `[playerBase+0x104]` に適用済み）**: `0x5C298C` 以降を実行し、`0x5C29E2 push 1; 0x5C29E4 mov ecx,ebp; 0x5C29E6 call 0x5222D0` の後に `0x5C29F1` / `0x5C2A01` で `[player+0x184]=0` / `[player+0x1DC]=0` を書き、`0x65FBB0`/`0x65D610`/`0x66C200`/`0x57A7D0`/`0x5F2530` 等で再計算する `[確定(命令)]`。
- **遷移タイミング**: `iClassCharactergenClass(0x230E6)` から選択クラスへの遷移は、commit `0x5C28F0` より前に **ClassMenu Done `0x596A00` が `[playerBase+0x104]` へ `[ClassMenu+0x3C]` を書く時点**で起きる。Wizard confirm `0x5973F0` は `[player+0x654]` を書くだけで `[playerBase+0x104]` は書かない。commit の `0x5C2983` 比較は「クラス未確定（CharactergenClass のまま）」と「選択クラス適用済み」を分け、`+0x184/+0x1DC` リセットを含む後者専用クリーンアップを分岐させる `[確定(命令)]`。

## 4. 未確認

- （解消）`[ClassMenu+0x3C]` の Done 経路で `0x5222D0` 後に `[0xB333C4+0x654]` を更新するか → §3 のとおり Done 経路は更新せず、write は wizard confirm `0x5973F0` の 1 件のみ。
- （解消）`[player+0x650]` の意味と呼出元・消費者名 → xOBSE `PlayerCharacter::wtfClass`、consumer は `GetIsMyClassDefault` / `GetIsClass` / `ShowClassMenu` の 3 系統（§3）。
- `FUN_0050D020` / `0x662750` / `0x5222D0` の正式なシンボル名は未確定（命令と引数のみ確定）。

## 5. 検証

- 命令: `0x597340`、`0x5971E0`、`0x596A00`、`0x5222D0`、`0x662750`、`0x51BEC0`、`0x596C20`、`0x5C2960..0x5C2AC5`、`0x5973F0`、`0x4F5880`、`0x4F83D0`、`0x505810` を capstone / decompiled で照合。
- 追加確認: `0x596ADB`（Done の `[player+0x104]` 書込）、`0x5C2986`/`0x5C2ABC`/`0x5C29F1`/`0x5C2A01`（commit の class 分岐）、`0x5973FD`（`[player+0x654]` 唯一 write）、`0x505833`（ShowClassMenu の既定クラス参照）、xOBSE `GameObjects.h` の `PlayerCharacter::wtfClass // 650` / `unk654 // 654` を確認。
- データ: `tmp/re/v692_classmenu_rows.md` の CLAS 111 件・`out/v692_esm.txt`、`out/v692_esm2.txt`。
- `python3 scripts/precheck.py tmp/re/v1032_chargen_class.md` で OK を確認。
