id: v1031
title: v1031 — SkillsMenu 行テンプレート不一致（v668 U-1）と ClassMenu ウィザード遷移・クラス確定先
claim: 出荷 Oblivion.exe 1.2.0.416 と出荷 skills_menu.xml の行テンプレート名は不一致（EXE 0x5D6295 は 0xA6D758 "chargen_skill_template" を 1 件だけ参照し、0x585410 はテンプレート列を 0x98262d の大文字小文字無視完全一致で引く。一方 0x58D4EE/0x58D508 は XML の template name をそのまま登録し、EXE に "skills_template" は 0 件、BSA/XML に "chargen_skill_template" は 0 件、別名登録経路も 0 件）。したがって静的には FUN_005d6270 の取得が常に 0 を返し、shipped データでは SkillsMenu の行 tile は実体化されない。ClassMenu の step は [ClassMenu+0x58]（ctor で 0、Create ボタン id5 で 1）で、0x5976B0 の jmp table 0x5978B8 が step1..5 を SkillsMenu mode 2/1/0、TextEditMenu 0x41B、確認ダイアログへ振り分ける。step1..3 の前後移動は SkillsMenu ハンドラ 0x5D5E50 が SkillsMenu+0x4C の ClassMenu ポインタ経由で [ClassMenu+0x58] を増減して行う。クラス確定の実書き込みは Done 経路 0x596A00 が [playerBase+0x104]（TESClass*）へ、ウィザード確認 0x5974E0→0x5973F0 が [0xB333C4+0x654]（TESClass*）へ書く。星座 mode3 の保存は 0x5D5A50→0x66A400 が [player+0x644]（TESBirthSign*）へ書く（0x5D6A80 は SleepWaitMenu で誤帰属）。
status: confirmed
kind: 部分確定
targets: 0x5D6270, 0x5D6390, 0x585410, 0xA6D758, 0x5D5E50, 0x5D64E4, 0x5976B0, 0x5974E0, 0x5973F0, 0x596A00, 0x596ADB, 0x5D5A50, 0x66A400, 0x66A441, 0x578D70
evidence: 確定(命令), 確定(データ), 部分確定, 未確定
created: 2026-12-22
split: none

# v1031 — SkillsMenu 行テンプレート不一致（v668 U-1）と ClassMenu ウィザード遷移・クラス確定先

計測日: 2026-12-22。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
対象データ: `/mnt/d/re/Oblivion.esm`、Steam `Data\Oblivion - Misc.bsa`、`tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml`。
根拠: PE 生バイトの capstone 5.0.7 逆アセンブル、`docs/Oblivion_decompiled.c`、`tmp/re/v668_skillsmenu_scope.md`、`tmp/re/v678_skillsmenu_rows.md`、`tmp/re/v692_classmenu_rows.md`、`tmp/re/v752_class_cmp.md`。
記号: `[確定(命令)]` = 実命令、`[確定(データ)]` = 実データ、`[部分確定]` = 一部未追跡、`[未確定]` = 未確認。

## 1. U-1: chargen_skill_template と skills_template の不一致

### 1.1 行 builder の参照 `[確定(命令)]`

- `0x5D6270`（行 builder）は `0x5D628E push 0`、`0x5D6292 mov eax,[edi+0x28]`、`0x5D6295 push 0xA6D758`、`0x5D629A push eax`、`0x5D629B call 0x585410` を実行する。`0xA6D758` の実文字列は `chargen_skill_template`（終端 NUL まで実読）。
- `0x585410` は `ecx`（SkillsMenu オブジェクト）の `+8` リストを `0x58544C mov ebx,[esp+0x28]`（名前）と `0x58545A mov eax,[esi]`（登録名）で `0x585460 push ebx; push eax; call 0x98262d` により比較する。`0x98262D` は `0x982525` の `_stricmp` 完全一致で、見つからない場合は `0x58551A mov eax,ebp(=0)` を返す。
- 取得失敗時 `FUN_005d6270` は `0x5D62A4 test esi,esi; je 0x5D6372` → `xor eax,eax` で 0 を返す。行 tile は生成されない。
- EXE 内の `chargen_skill_template` の dword/imm32 参照は `0x5D6296` の 1 件のみ。`skills_template` は EXE 内に 0 件。

### 1.2 XML 側の登録名 `[確定(命令)]` `[確定(データ)]`

- `0x58D4E7` の XML template 生成経路は `0x58D4EB push edi`（XML の name 文字列）→ `0x58D4EC call 0x58bc80`（登録準備）→ `0x58D505 push edi` → `0x58D508 call 0x58CE30`（テンプレート列へ追加）で、名前文字列を変換・別名化しない。
- 出荷 `Oblivion - Misc.bsa`（7,229,551 B）は無圧縮エントリで、全バイトに `skills_template` 14 件、`chargen_skill_template` 0 件。抽出済み `menus/chargen/skills_menu.xml` の `<template name="skills_template">` は L522 の 1 件のみ。
- 他メニューは一致する（`class_template` / `stat_skill_template` / `race_template_pane` 等）。不一致は SkillsMenu 行に限局する。

### 1.3 判定

- **静的には別名登録経路なし**。EXE に `skills_template` 文字列は 0 件、`chargen_skill_template` の参照は 0x5D6296 の 1 件のみ、テンプレート登録は XML の name をそのまま使用する。したがって shipped EXE + shipped BSA の組み合わせでは `0x585410` は行テンプレートを見つけられず、`FUN_005d6270` は全行で 0 を返す `[確定(命令)+データ]`。
- EXE ビルドと BSA/XML の版差か、元々の名前不一致（意図しない不整合）かは静的資料だけでは区別できない。原典実機での SkillsMenu 表示結果は未実行のため `[未確定]`。
- 移植では出荷 XML の **`skills_template` を正**として扱い、EXE の `chargen_skill_template` は古いリテラルとみなす（必要なら両対応）。

## 2. ClassMenu ウィザードの step 遷移

- ClassMenu = menu id `0x406`、vtable `0xA6B49C`、step は `[ClassMenu+0x58]`。
- コンストラクタ `0x596EF0` は `0x596F78 mov dword [esi+0x58], 0` で step=0 にし、`+0x54=0`、`+0x44=0`、`+0x48/+0x4C/+0x50`（mode 別 context）と `+0x5C/+0x60/+0x64/+0x68..0x80`（カスタムクラス値）を -1 に初期化する `[確定(命令)]`。
- Create ボタン（イベント id5、`0x596FE0` 内部）は `0x59714C mov dword [esi+0x58], 1` を書き、`0x597153 call 0x584740` を呼ぶ `[確定(命令)]`。
- イベントハンドラ `0x5976B0`（vtable +0x2C）は：
  - `0x5976D9 call 0x578FE0` の結果が `0x41B`（TextEditMenu）なら `0x5976E5 mov byte [0xB3B274], 1` を立てて return。
  - TextEditMenu から戻った後、`0x597742` で `[0xB3B738]`（入力文字列）が非空なら `0x597755 call 0x488810` で `[ClassMenu+0x84]` にコピーし `0x597761 add dword [esi+0x58], 1`、空なら `0x597767 add dword [esi+0x58], edi(-1)`。
  - `0x59776A mov eax,[esi+0x58]; sub eax,1; cmp eax,4; ja return; jmp [eax*4+0x5978B8]`。jump table `0x5978B8` の 5 entry は `[0x597780, 0x5977A2, 0x5977C4, 0x5977E5, 0x59781A]` `[確定(命令)]`。

| step | 実命令 | 処理 |
|---|---|---|
| 0 | `sub eax,1` が `ja` | ウィザード前のクラス一覧ページ（jump table 外） |
| 1 | `0x597780 mov eax,[esi+0x50]; push 2; push eax; call 0x5D6390` | SkillsMenu mode 2（特化）、context = `[ClassMenu+0x50]` |
| 2 | `0x5977A2 mov ecx,[esi+0x4C]; push 1; push ecx; call 0x5D6390` | SkillsMenu mode 1（得意属性）、context = `[ClassMenu+0x4C]` |
| 3 | `0x5977C4 mov edx,[esi+0x48]; push 0; push edx; call 0x5D6390` | SkillsMenu mode 0（主要技能）、context = `[ClassMenu+0x48]` |
| 4 | `0x5977E5`（`+0x40+0x18` の名前）→ `0x5977FE call 0x5DCF20` | TextEditMenu `0x41B` でクラス名入力 |
| 5 | `0x59781A`（`+0x54=1`、確認文 `0x402E30`）→ `0x59788F call 0x579C10(cb=0x5974E0)` | 確認ダイアログ |

- **step1→2→3 の増減は SkillsMenu ハンドラ `0x5D5E50` が行う** `[確定(命令)]`:
  - `0x5D6390` は `0x5D64DD` から `FUN_00589B70(0x406)` で ClassMenu を取得し、`0x5D64E4 mov [esi+0x4C], eax` で SkillsMenu 自身の `+0x4C` に ClassMenu ポインタを保存する。
  - `0x5D5E50` は `param_1[0x13]`（SkillsMenu+0x4C = ClassMenu）を読み、`param_2==4` または `param_2==7 && GetTrait(0xfb7)==2.0` なら `[ClassMenu+0x58] += 1`、それ以外は `-= 1` する。`[ClassMenu+0x58]` が 0 になったら `0x584390` を呼び、選択値を `[ClassMenu+0x48 + mode*4]` に保存する（mode2 は `+0x5C` へ特化値を保存、mode1 は選択した得意属性を `+0x60/+0x64` へ、mode0 は選択した主要技能 7 件を `+0x68..+0x80` へ格納）。
- **v668 U-4 の訂正**: `[obj+0x40]`（SkillsMenu の arg1）はクラスフォーム推定ではない。builder `0x5D652A..0x5D6537` が `[SkillsMenu+0x40]=arg1`、`[SkillsMenu+0x3C]=mode` を保存し、ClassMenu は `[ClassMenu+0x48/+0x4C/+0x50]`（初期値 -1）を渡す。ここには SkillsMenu の選択行の trait `0xFB0`（mode0/1 は AV index、mode2 は特化 index、mode3 は星座 formID）が入る `[確定(命令)]`。

## 3. クラス確定時の書き込み先

- **Done ボタン（id4）経路** `[確定(命令)]`:
  - `0x596FE0` の id4 分岐は `0x579C10(cb=0x596A00)` を呼ぶ。
  - `0x596A00` は `0x596A3B call 0x578D70; cmp al,2; jne return` のゲート後、`[ClassMenu+0x3C]!=0` を確認し、`0x596A52` で player から `vfunc+0x170` の戻り（`ebp`、player base）を取得して `0x596ADB mov [ebp+0x104], ecx`（`ecx=[ClassMenu+0x3C]`）を書く。
  - `[ClassMenu+0x3C]` は選択した `TESClass*`（クラス formID は `TESClass+0x0C`）。書き込み後に `0x5222D0(ebp, 1)` を呼び、`[player+0x184]=0` / `[player+0x1DC]=0`、`0x65FBB0` / `0x65D610` / `0x66C200` / `0x5B3760` / `0x5DCB70` 等で再計算・メニュー再構成を行う。
- **Create ウィザード確認（step5）経路** `[確定(命令)]`:
  - `0x5974E0`（callback）は `FUN_00589B70(0x406)` → `0x5898F0` → cast で ClassMenu を取得し、`0x578D70()==1` のとき `0x5973F0` を呼ぶ。終了時に `[ClassMenu+0x58]=0`、`[ClassMenu+0x54]=0` として `0x584390` へ跳ぶ。
  - `0x5973F0` は先頭 `0x5973FA..0x5973FD` で `[0xB333C4+0x654] = [ClassMenu+0x3C]` を書き、`[ClassMenu+0x40]` のクラスオブジェクトへ画像・名前（`+0x1c`）・特化（`+0x40`）・得意属性 2（`+0x38/+0x3C`）・主要技能 7（`+0x44..`）を設定し、`0x65C620`/`0x416650` で `[0xB33A98]+0x54` の名前昇順リストへ再挿入する。最後に `0x5974B7 mov [ClassMenu+0x3C], [ClassMenu+0x40]` として新規クラスを選択状態にし、`0x596CF0` / `0x597340` を再呼び出しする。
  - したがってウィザード確認直後に書かれるのは **`[0xB333C4+0x654]`**、その後の実プレイヤークラス適用は Done 経路の **`[playerBase+0x104]`**。どちらも `TESClass*` ポインタで、formID はその `+0x0C` から読む。

## 4. U-6: 星座選択の保存経路（0x5D6A80 の誤帰属を訂正）

- `ShowBirthSignMenu` 経路（ClassMenu 不在）では SkillsMenu の `+0x4C` が 0 になり、`0x5D5E50` の mode3 分岐が `0x5D5A50` を callback にした確認ダイアログを出す `[確定(命令)]`。
- `0x5D5A50` は `0x578D70()==2` のとき `eax=[SkillsMenu+0x40]`（選択した星座の formID）を取り、`0x5D5A95 call 0x447350`（`[0xB33A98]` から formID を `TESBirthSign*` に解決）→ `0x5D5AA1 call 0x66A400(ecx=player, arg=birthsign)` を呼ぶ。
- `0x66A400` は `0x66A441 mov [esi+0x644], eax` で **`[player+0x644]` に `TESBirthSign*` を書く**。旧記載の `0x5D6A80` は SleepWaitMenu メソッドであり、星座保存経路ではない。`0x5D6A80` が `[player+0x590]` 等へ書く経路は星座選択には使われない `[確定(命令)]`。

## 5. 未確認・範囲外

- U-1 の原典実機での SkillsMenu 表示結果（static mismatch が実機でどう見えるか）は未実行 `[未確定]`。
- **U-3 解消（静的登録の確定）**: `0xB385D8/0xB385E0/0xB385E8` は静的初期化 thunk で `0x419A70` に登録される GMST 文字列で、引数はそれぞれ `("sCombatName","Combat")` / `("sMagicName","Magic")` / `("sStealthName","Stealth")`（`0x9F0BB0..0x9F0C0E`、文字列 0xA5DF4C/0xA54FE8/0xA5DF58/0xA43628/0xA5DF64/0xA55014）。mode2 の 3 行ラベルはこれら GMST の現在値（既定値は Combat / Magic / Stealth、実行時のローカライズ値は未実行）。
- mode3 の行ラベルは星座オブジェクトの `[sign+0x1C]` 名（0 なら空文字）を `FUN_005D6270` に渡すデータ駆動で、固定ラベル表はない `[確定(命令)]`。
- **U-2（解消・意味名まで確定）**: `0x5D5E50` は `SkillsMenu+0x4C == 0`（ClassMenu 不在）かつ mode!=3 のとき `0x589B70(0x413)` → `0x5898F0` → cast `B13FD0` で既存 EffectSettingMenu を取得し、`0x5D619D mov edx,[eax+0x94]` / `0x5D61A3 mov eax,[esi+0x40]` / `0x5D61A6 mov [edx+0x14],eax` で `[[EffectSettingMenu+0x94]+0x14] = [SkillsMenu+0x40]`（選択値）を書いて `0x5D5720` を呼ぶ `[確定(命令)]`。
  - `[EffectSettingMenu+0x94]` は **0x24 バイトの `EffectItem` 互換構造体へのポインタ** `[確定(命令)+xOBSE]`: `0x5A0A75 push 0x24; call 0x401F00` で確保し `0x5A0A95 call 0x4149A0` で初期化する。`0x413320/0x413340` は `+4`（magnitude）を EffectSetting `+0x58` bit8 (`0x100` NoMagnitude) でガードして読み書き、`0x413370/0x413390` は `+8`（area）を bit9 (`0x200` NoArea) と `[+0x10]!=0` でガード、`0x4133C0/0x4133E0` は `+0xC`（duration）を bit7 (`0x80` NoDuration) でガード、`0x413410` は range 0/1/2 に対して bit4/5/6 (`0x10/0x20/0x40` OnSelf/OnTouch/OnTarget) を検査する。xOBSE `GameForms.h` の `class EffectItem`（24B）は `00 effectCode / 04 magnitude / 08 area / 0C duration / 10 range / 14 actorValueOrOther / 18 scriptEffectInfo* / 1C setting / 20 cost` で、`0x59FEC0` のフィールドコピー順（`+0x80..0x8C`→`+8/+4/+0xC`、`+0x90`→`+0x14`、`+0x94` state）とも一致する。
  - したがって `+0x14` の意味名は **`EffectItem::actorValueOrOther`**。この複合経路では SkillsMenu の選択値（mode0/1 は AV index、mode2 は特化 index）を EffectSettingMenu 側の EffectItem に運び、EffectSettingMenu ハンドラ `0x59FF60` が event `0x1F`/`0x20` で `[[esi+0x94]+0x14]` を読んで `0x5D6390(value, 1)` / `0x5D6390(value, 0)` を呼び SkillsMenu mode1/0 を再構成する戻り値受け渡しに使う `[確定(命令)+xOBSE]`。
- **U-5（解消）**: statID→AV 名の並びは先行 `v048_av_names_initializer.md` / `v678_skillsmenu_rows.md` で確定済み。`FUN_00565CC0(idx)` は `idx<=0x27` なら `[0xB12758+idx*4]` の実行時エントリ `{value,key}`（実体 `0xB3A034+8*idx`、初期化 thunk `0x9F9660+0x20*idx`、40 件）の `value` を、`0x28<=idx<0x48` なら `.rdata` の `char*` 直表 `[0xB12868+idx*4]`（32 件）を返し、範囲外は 0 を返す `[確定(命令)+v048]`。SkillsMenu 行種別→AV index は `FUN_00565BE0(kind,i)` の jump table `0x565C30` が属性 `i`（0..7）、技能 `0x0C+i`（0..20）、その他 `+0x08/+0x21/+0x25/+0x28/+0x2A` を返す。行 builder はその AV index を `0x565CC0` に渡してラベル名を得る。表A/B の割当は `0xB0A1A8` の 72 AV 名と空白差を除き全件一致する。
- `0x662750`（PC クラス変更）の内部処理と `0x5222D0` の入出力の詳細は `v752_class_cmp.md` と `v720_player_fields.md` を参照。ここでは class 確定経路の書き込み先のみ確定した。

## 6. 検証

- 実命令: `0x5D6270`、`0x585410`、`0x58D4E0..0x58D555`、`0x5D6390`、`0x5D5E50`、`0x5976B0`、`0x5973F0`、`0x596A00`、`0x5D5A50`、`0x66A400` を capstone で逆アセンブル。
- U-2 追検証: `0x5D619D..0x5D61A6`（EffectSettingMenu+0x94 経由の +0x14 書込）、`0x59FF60` event 0x1F/0x20 の `+0x94` 読み、`0x5A0A75..0x5A0A9C`（0x24B 確保と `0x4149A0` 初期化）、`0x413320..0x413410`（EffectItem 互換アクセサと EffectSetting+0x58 フラグガード）、`0x59FEC0`（state コピー）を capstone で確認。
- U-5 追検証: `0x565CC0`・`0x565BE0` の実命令と先行 `v048`/`v678` の表A/B突合を参照。
- 実データ: EXE の文字列・imm32 参照走査、`Oblivion - Misc.bsa` 全バイト走査、抽出 `skills_menu.xml` / `class_menu.xml` の template 名確認。
- 陰性対照: EXE に `skills_template` 0 件、BSA/XML に `chargen_skill_template` 0 件、`0x585410` の比較は `strcmp` 完全一致（前方一致・別名展開なし）。`python3 scripts/precheck.py tmp/re/v1031_skillsmenu_wizard.md` で OK を確認。
