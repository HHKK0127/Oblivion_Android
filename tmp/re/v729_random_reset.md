id: v729
title: v729/v730 — chargen Random / Reset ボタン（Random=id 227 / Reset=id 228）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定] / [確定(命令)(negative)]。アドレスは 6 桁。
status: confirmed
kind: 確定
targets: 0xFB1, 0xfa8, 0x5C9CD0, 0x5273a0, 0x5C28F0, 0x5c4480, 0x5c9c70, 0x880, 0x884, 0xb3b4c8, 0x47df80, 0x5CC8BA
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象アーティファクト: `Oblivion.exe` v1.2.0416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- 既存裁定: `v701_click_timing.md`（UP=just-released 発火）／`v660_random_reset_eyes_race_ruling.md`／`v663_random_reset_impl_ruling.md`（本体・乱数源・Reset 既定値）／`v600 §10.7`＝`docs/chargen_ui_spec.md`／`v691_appearance_apply.md`（menu フィールド表・apply tick）／`v696_commit_path.md`（`0x5C28F0`）。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "### v729 — Random（id 227・本体 `0x5C9CD0`）"}
  - {target: 005CA010, status: hypothesis, text: "- **Random = id 227** `[確定(命令)]`: Face pane builder（`FUN_005CA010`、pane 生成は `0x5CA726 call 0x5c4340`）が 4 ボタンを **`call 0x5c4480`** で生成する。名前引数（EDX で load される直後文字列）と生成コードで並べると:"}
  - {target: 0x5CA76D, status: hypothesis, text: "| `0x5CA76D` | `0x3` | `[0xB38FE0]` | Shape | 225 |"}
  - {target: 0x5CA7B1, status: hypothesis, text: "| `0x5CA7B1` | `0x4` | `[0xB38FE8]` | Tone | 226 |"}
  - {target: 0x5CA7F5, status: hypothesis, text: "| `0x5CA7F5` | `0x5` | **`[0xB38FF0]`** | **Random** | **227** |"}
  - {target: 0x5CA839, status: hypothesis, text: "| `0x5CA839` | `0x6` | **`[0xB38FF8]`** | **Reset** | **228** |"}
  - {target: 0xb38fe0, status: hypothesis, text: "根拠（raw）: `5ca735 mov edx,[0xb38fe0]`／`5ca76d call 0x5c4480`、`5ca772 mov edx,[0xb38fe8]`／`5ca7b1 call 0x5c4480`、`5ca7a7…5ca7b6 mov edx,[0xb38ff0]`／`5ca7f5 call 0x5c4480`、`5ca7d4…5ca7fa mov edx,[0xb38ff8]`／`5ca839 call 0x5c4480`。生成コードは `mov [esp+0x4c],0x3/0x4/0x5/0x6`（`0x5CA756`/`0x5CA79A`/`0x5CA7DE`/`0x5CA822`）。"}
  - {target: 005c4480, status: hypothesis, text: "- **id は XML でなく実行時の連番カウンタが決める** `[確定(命令)]`: `FUN_005c4480`（ボタン生成器）は先頭で `mov eax,ds:0xb3b5d4`（`0x5C44A9`）→ `add eax,0x1`（`0x5C44B5`）→ `mov ds:0xb3b5d4,eax`（`0x5C44C6`）し、`5c452c push 0xfa8; call 0x58ceb0` で **`SetFloat(tile, 0xFA8(id), counter)`** する（`0x5C452C`）。生成器の増分は button `0x5C4480`(+1)／slider `0x5C93F0`(+2)（`docs/chargen_ui_spec.md:69`）。Face pane id=224 の直後 4 button が 225/226/227/228。"}
  - {target: 0xFA8, status: hypothesis, text: "- `0xFA8`(`id`) = カウンタ値（`0x5C452C SetFloat`）"}
  - {target: 0xFB0, status: hypothesis, text: "- `0xFB0`(`user2`) = label（`0x5C4586 SetString`、EDX 引数）"}
  - {target: 0xFB1, status: hypothesis, text: "- `0xFB1`(`user3`) = `[0xa6d2d8]`(sentinel) → `0.0`（`0x5C45A1`/`0x5C45B3 SetFloat`）"}
  - {target: 0xFB4, status: hypothesis, text: "- `0xFB4`(`user6`) = ボタン名/本文（`0x5C45C4 SetString`、EBP 引数）"}
  - {target: 0xFF0, status: hypothesis, text: "- `0xFF0` = 条件付き `2.0`（`0x5C45E0 SetFloat`。tsv では `xdefault`＝用途 `[未確定]`）"}
  - {target: 0xFE1, status: hypothesis, text: "- 加えて template 由来で `clicked`(`0xFE1`)・`mouseover`(`0xFDD`)・`xlist/xup/xdown/xscroll`（XML L313–337）。"}
  - {target: 0xFA8, status: hypothesis, text: "trait 名は読み取り専用 `D:\\re\\trait_names.tsv` と一致（`0xFA8`=id L127／`0xFB0`=user2 L135／`0xFB1`=user3 L136／`0xFB4`=user6 L139／`0xFDD`=mouseover L183／`0xFE1`=clicked L187／`0xFF0`=xdefault L202）。"}
  - {target: 0xFB0, status: hypothesis, text: "- ラベル実文字列は XML に無い: `string` は `<copy src=\"parent()\" trait=\"user2\"/>`（L340）で、`user2`(0xFB0) は EXE が書く `[確定(XML)]`（`v662 §2`）。"}
  - {target: 0xFA8, status: hypothesis, text: "- 通知 id（クリック要素の `0xFA8`）を `FUN_005CC200` の arg1 として受ける。Random/Reset は「Face pane 内 tile 名の `0xFA8` と arg1 の浮動小数比較」ブロック（`v570 §3`の线性 dispatch、`0x5CC8BA` 以降）。"}
  - {target: 0x5CC8BA, status: hypothesis, text: "- **Random ブロック**（`0x5CC8BA`）:"}
  - {target: 0xb38ff0, status: hypothesis, text: "- `5cc8ba mov eax,ds:0xb38ff0`（tile 名）＋`5cc8e0 mov eax,ds:0xb38f80`（Face pane 名）→ `5cc910 call 0x5c3440`（GetTile）。"}
  - {target: 0x5ccbf4, status: hypothesis, text: "- `5cc936 jp 0x5ccbf4`（不一致→次ブロック）。一致時 `5cc93c cmp BYTE ds:0xb3b4c8,0`。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- `[0xB3B4C8]==0`（未 armed）: `5cc954 mov ecx,ds:0xb39450`（sRandomizeFace）＋`5cc960 push 0x5c9fc0`(cb)＋`5cc966 call 0x579c10`（ダイアログ表示）→ `5cc96e mov BYTE ds:0xb3b4c8,1`（arm）→ `5cc97a jmp 0x5cd9c5`。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- `[0xB3B4C8]!=0`（armed）: `5cc943 jne 0x5ccbe5` → `5ccbe5 call 0x5c9cd0`（**本体直行**）。"}
  - {target: 0x5CCC1C, status: hypothesis, text: "- **Reset ブロック**（`0x5CCC1C`）:"}
  - {target: 0xb38ff8, status: hypothesis, text: "- `5ccc1c mov eax,ds:0xb38ff8`＋`5ccc42 mov eax,ds:0xb38f80`(Face) → `5ccc6f call 0x5c3440`。"}
  - {target: 0x5cccd2, status: hypothesis, text: "- `5ccc8e jp 0x5cccd2`（不一致→次（Age ブロック））。一致時 `5ccc90 cmp BYTE ds:0xb3b4c9,0`。"}
  - {target: 0xb39448, status: hypothesis, text: "- 未 armed: `5ccca4 mov eax,ds:0xb39448`（sResetFace）＋`5cccae push 0x5c9f70`(cb)＋`5cccb4 call 0x579c10`→ `5cccbc mov BYTE ds:0xb3b4c9,1`→ `5cccc3 jmp 0x5cd9d3`。"}
  - {target: 0x5cccc8, status: hypothesis, text: "- armed: `5ccc96 jne 0x5cccc8` → `5cccc8 call 0x5c9c70`（**本体直行**）。"}
  - {target: 0xB39450, status: hypothesis, text: "- ダイアログ本文: Random=`[0xB39450]`＝sRandomizeFace \"Randomize face?\"／Reset=`[0xB39448]`＝sResetFace \"Reset face?\"。Yes/No = `[0xB38CF8]`/`[0xB38D00]`。"}
  - {target: 0x5C9FC0, status: hypothesis, text: "- コールバック: Random `0x5C9FC0`（`5c9ff3 call 0x578d70`→`5c9ff8 cmp al,2`→`5c9ffc jmp 0x5c9cd0`、否 `5ca001 mov BYTE ds:0xb3b4c8,0`）／Reset `0x5C9F70`（`5c9fa3 call 0x578d70`→`5c9fa8 cmp al,2`→`5c9fac jmp 0x5c9c70`、否 `5c9fb1 mov BYTE ds:0xb3b4c9,0`）。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "#### X4. Random 本体 `0x5C9CD0`（raw）`[確定(命令)]`"}
  - {target: 0x40c, status: hypothesis, text: "- `5c9cfa push 0x40c; 5c9cff call 0x589b70`（FindMenu）→ `5c9d25 call 0x9832e6`（→ `esi`＝menu）→ `5c9d3f mov edx,[eax+0x170]; 5c9d45 call edx`（→ actor `edi`）。"}
  - {target: 0x5273a0, status: hypothesis, text: "- `5c9d4e call 0x5273a0`（**actor 外見の乱数生成**、下記）。"}
  - {target: 0x5c91e0, status: hypothesis, text: "- `5c9d55 call 0x5c91e0`（menu UI 再構築）。"}
  - {target: 0x5221c0, status: hypothesis, text: "- `5c9d80 call 0x5221c0`（morph 既定ブロック構築）→ `5c9d8c call 0x553b30` → **`5c9dbf fstp DWORD PTR [esi+0x880]`**。"}
  - {target: 0xb38f98, status: hypothesis, text: "- Age tile: `5c9dc5 mov eax,ds:0xb38f98`(Age)＋`5c9dda mov eax,ds:0xb38f70`(Main) → `5c9e0a call 0x5c3440`。`5c9e2c`/`5c9e40`/`5c9e52` `push 0xfb1; call 0x58ceb0`（sentinel→値→`0.0` の 3 連 SetFloat）。"}
  - {target: 0x522230, status: hypothesis, text: "- `5c9e6d call 0x522230` → `5c9dbf` と同型で **`5c9e9e fstp DWORD PTR [esi+0x884]`**。"}
  - {target: 0xb38fa0, status: hypothesis, text: "- Complexion tile: `5c9ea4 mov eax,ds:0xb38fa0`＋`5c9eb9 mov eax,ds:0xb38f70`(Main) → `5c9ee9 call 0x5c3440`。`5c9f0b`/`5c9f1f`/`5c9f31` `push 0xfb1 SetFloat` 3 連。`5c9f6d ret`。"}
  - {target: 0x880, status: hypothesis, text: "- **変更フィールド集合（直接書込）** `[確定(命令)]`: `RaceSexMenu[+0x880]`（age）・`RaceSexMenu[+0x884]`（complexion）＋ trait `0xFB1`(user3) を (Main,Age)/(Main,Complexion) の 2 tile へ各 3 回。`v691 §5` の field 表（`[+0x880]` age／`[+0x884]` complexion）と一致。**メニュー側の直接書込はこの 2 フィールドのみ**。"}
  - {target: 0x5273A0, status: hypothesis, text: "- **乱数源** `[確定(命令)]`: `0x5273A0` が `call 0x47df80`（seed/rand wrapper）を **3 回**（`0x527481`/`0x5275FC`/`0x527735`）。`5c27491 fdiv QWORD PTR ds:0xa3d5a8`(=32767.0) `dc0d` … `5c27497 fmul QWORD PTR ds:0xa3f3d0`(=50.0) `5c2749d fld QWORD PTR ds:0xa492f0`(=15.0) `fadd` → **`v = rand()/32767*50 + 15`**、`fld [0xa468fc]`(=15)/`fld [0xa47800]`(=65) で **[15,65] クランプ**。`0x47DF80` は更に `0x9859DD`（MSVC CRT LCG: `*0x343FD +0x269EC3`、`>>0x10 &0x7FFF` ∈ [0,32767]）へ（`v663 §A2`）。actor 側書込は morph 系 `0x555A00`（`5c555a3e call 0x6edd30`／`e8 0x6ede10`）を **4 回**（`0x52754E`/`0x527566`/`0x527709`/`0x527721`）。"}
  - {target: 005821F0, status: hypothesis, text: "- Random/Reset は `race_template_button`（template 101）の instance で、クリックは menu 一般の `FUN_005821F0`（per-frame）を経由する。`5c825e4 SetFloat(0xfe1,clicked,1.0)`→`5c825fa SetFloat(clicked,0.0)` の一時パルス後、**同一 call 内**で `5c8261b GetTrait(id=0xfa8)`→`0x9828c0`→`5c8262e call eax`（vtable+0xc＝コマンド送出）。送出される arg1 は当該ボタンの `0xFA8`＝227/228 `[確定(命令)]`（`v701 §1`）。"}
  - {target: 004031E0, status: hypothesis, text: "- ゲートは `FUN_004031E0(0,2)`（mode2 = **just-released**）: `5c823af push 2; 5c823b8 call 0x4031e0`、`5c8251b cmp [esp+0x48],edi; 5c8251f je 0x58264f`。mode2 は現フレーム bit 0 かつ前フレーム bit 1 = **離上（UP）** `[確定(命令)]`（`v701` 追補・逆コンパイル `docs/Oblivion_decompiled.c:288829`）。"}
  - {target: 0xB3B4C8, status: hypothesis, text: "- 連打: 初回 UP で `[0xB3B4C8]`/`[0xB3B4C9]` を 1 にしダイアログ表示。armed 中の UP は `0x5CCBE5`/`0x5CCCC8` から本体直行（再ダイアログなし）。No は cb がフラグを 0 に戻すので次回 UP で再ダイアログ `[確定(命令)]`。"}
  - {target: 0x5C9C70, status: hypothesis, text: "### v730 — Reset（id 228・本体 `0x5C9C70`）"}
  - {target: 0x5C9C70, status: hypothesis, text: "#### Y1. 本体 `0x5C9C70`（raw）`[確定(命令)]`"}
  - {target: 0x40c, status: hypothesis, text: "- `5c9c70 push 0x40c; 5c9c75 call 0x589b70`（FindMenu。0 なら `5c9cce ret`）→ `5c9c92 call 0x5898f0`；`5c9c98 call 0x9832e6`（→ `esi`＝menu）。"}
  - {target: 0xb333c4, status: hypothesis, text: "- `5c9ca6 mov ecx,ds:0xb333c4; 5c9cac mov eax,[ecx]; 5c9cae mov edx,[eax+0x170]; 5c9cb4 call edx`（→ actor）→ **`5c9cb8 call 0x521e40`**（actor 外見リセット）。"}
  - {target: 0x5c91e0, status: hypothesis, text: "- `5c9cbf call 0x5c91e0`（menu UI 再構築）→ `5c9cc4 push 0; 5c9cc8 call 0x5c7ba0`（menu の toggle/list 再充填）→ `5c9cce ret`。"}
  - {target: 0x5C9C70, status: hypothesis, text: "- **Reset 本体は trait を 1 つも書かない** `[確定(命令)]`: `0x5C9C70..0x5C9CCE` に `push 0xfb1` 等の SetFloat/SetString サイトが 0 件。"}
  - {target: 0x521E40, status: hypothesis, text: "- `0x521E40(actor)`: `[0xb333c4]` vtable+0x128 arg0x45 → `5c... call 0x5538D0` → **`[0xb39b80]+8`（グローバル morph テンプレート）** → **`call 0x5528F0(src=テンプレート, dest=actor)`** → **`call 0x552880(actor)`**（3 群 count 50/30/50 = **130** の値配列を `0.0` に初期化）。"}
  - {target: 0x521E40, status: hypothesis, text: "- 呼び出し順が「テンプレートコピー → 0.0 初期化」なので **actor のモーフ値は最終的に 0.0**。対象は **全モーフ（カレントページ非依存）**。`-2.0` は Reset 経路に無い（`v663 §A1`、`[0x521E40,0x522300)` に `[0xa3f400]`/`[0xa53954]` 参照 0 件）。"}
  - {target: 0x5C7BA0, status: hypothesis, text: "- その後の `0x5C7BA0(menu,0)` が actor 側から UI（toggles/lists/race 一覧）を再充填する。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- Random 本体 `0x5C9CD0..0x5C9F54` と Reset 本体 `0x5C9C70..0x5C9CCE` は **`0x5C28F0` を call しない**（両本体に `call 0x5c28f0` 0 件）`[確定(命令)(negative)]`。`0x5C28F0`（commit）へは `0x5C2BA0`（Done/Return の確認経路）からのみ到達する（`v696`／`v363`）。→ **Random/Reset は menu を閉じない・gameplay を確定しない**。編集中の外見は per-tick apply `FUN_005cdef0` が担う（`v691 §6`／`v696`）。"}
  - {target: 0xB3B5D4, status: hypothesis, text: "| 1 | XML での Random/Reset id | **XML に無い**。XML は button template **id 101** のみ。実 id は builder が実行時カウンタ `0xB3B5D4` で採番。Random=**227**（`0x5CA7F5`、名 `[0xB38FF0]`）／Reset=**228**（`0x5CA839`、名 `[0xB38FF8]`） | X1/X2 | `[確定(命令)]` |"}
  - {target: 0xFA8, status: hypothesis, text: "| 1b | trait 構成 | button template 101 の instance。`0xFA8`(id)・`0xFB0`(user2=label)・`0xFB1`(user3)・`0xFB4`(user6=本文)・`0xFF0`(条件 2.0)、template 由来 `clicked`/`mouseover`/`xlist` | X1 | `[確定(命令)]` |"}
  - {target: 0x5CA726, status: hypothesis, text: "| 2 | instantiator / handler 配線 | builder `0x5CA726..0x5CA85B`（`call 0x5c4480`×4）→ menu 生成。handler=`FUN_005CC200`（arg1=id）: Random ブロック `0x5CC8BA`（→ cb `0x5C9FC0`/直行 `0x5CCBE5`）／Reset ブロック `0x5CCC1C`（→ cb `0x5C9F70`/直行 `0x5CCCC8`） | X1/X3 | `[確定(命令)]` |"}
  - {target: 005821F0, status: hypothesis, text: "| 3 | 発火タイミング | **UP（just-released, mode2）**。`FUN_005821F0` パルス→同 call 内 `id(0xFA8)`→vtable+0xc。ゲート=`FUN_004031E0(0,2)` | X5 | `[確定(命令)]` |"}
  - {target: 0x880, status: hypothesis, text: "| 4 | Random 変更フィールド集合 | 直接書込は `RaceSexMenu[+0x880]`(age)・`[+0x884]`(complexion)＋ trait `0xFB1` を (Main,Age)/(Main,Complexion)。actor 側は `0x5273A0` が morph 系へ書く | X4 | `[確定(命令)]`（直接分） |"}
  - {target: 0x47DF80, status: hypothesis, text: "| 4b | Random 乱数源 | **CRT `rand()`**（`0x47DF80`→`0x9859DD` MSVC LCG `*0x343FD+0x269EC3, >>16 &0x7FFF`）。raw `v=rand()/32767*50+15`→`[15,65]` clamp | X4 | `[確定(命令)]` |"}
  - {target: 0x5273A0, status: hypothesis, text: "| 4c | 90 スライダー全部を乱数化するか | `0x5273A0` の rand は 3 回・morph setter は 4 回のみで、**「90」本の直接ドローは無い**。直接読める変更は age/complexion + actor morph。UI 反映は `0x5C91E0` | X4, 陰性対照 NC-4 | `[部分確定]` |"}
  - {target: 0xb39b80, status: hypothesis, text: "| 5 | Reset 復元元 | actor 既定 = **グローバル morph テンプレート（`[0xb39b80]+8`）コピー → 0.0 上書き → 実効 raw 0.0**（全モーフ、ページ非依存）。trait 非書込 | Y1/Y2 | `[確定(命令)]` |"}
  - {target: 0x5C28F0, status: hypothesis, text: "| 6 | commit `0x5C28F0` への影響 | 両本体は `0x5C28F0` を呼ばない（menu 閉鎖/確定なし）。編集中の外見は per-tick apply が担う | Z | `[確定(命令)(negative)]` |"}
  - {target: 0x880, status: hypothesis, text: "- Random が書く `[menu+0x880]`(age)/`[menu+0x884]`(complexion) は per-tick apply `FUN_005cdef0`（`0x5CE166` 付近）が NPC へ適用する menu フィールドそのもので、Random は NPC を直接書かず apply tick に渡す `[確定(命令)]`（`v691 §6`／`v696`）。加えて Random 本体は `0x5C91E0`（UI 再構築）を、Eyes apply も（`0x5C9A97`）呼ぶ共通ヘルパ `[確定(命令)]`（`v691 §6`）。"}
  - {target: 0xFB0, status: hypothesis, text: "- **NC-1（XML にラベル文字列が無い）** `[確定(XML)]`: `race_sex_menu.xml` を `grep -niE \"random|reset\"` して一致 **0 件**。ラベルは EXE が `user2`(0xFB0) に `SetString` する（builder `0x5C4586`）。→ 「XML から Random/Reset を同定」は不成立で、コード採番（227/228）が唯一の実 id。"}
  - {target: 0x5C9C70, status: hypothesis, text: "- **NC-2（Reset は trait 非書込、Random は書く）** `[確定(命令)]`: `0x5C9C70..0x5C9CCE` に `push 0xfb1` 等が **0 件**、`0x5C9CD0..0x5C9F54` に `push 0xfb1` が **6 件**。→ 両者を trait 書込の有無で識別できる。"}
  - {target: 0x5c28f0, status: hypothesis, text: "- **NC-3（両本体は commit を呼ばない）** `[確定(命令)(negative)]`: 両本体範囲に `call 0x5c28f0` が **0 件**。→ Random/Reset が Done とは別経路であることの対照。"}
  - {target: 0x5273A0, status: hypothesis, text: "- **NC-4（Random 本体は 90 回ドローしない）** `[確定(命令)]`: `0x5273A0` 内の `call 0x47df80`(rand) は **3 回**（`0x527481`/`0x5275FC`/`0x527735`）、`call 0x555a00`(morph setter) は **4 回**（`0x52754E`/`0x527566`/`0x527709`/`0x527721`）。本体 `0x5C9CD0` も後方ジャンプ（ループ）を持たない（全走査、`jmp` は前方のみ）。→ 「全 90 スライダーへ rand を 1 回ずつ」は直接書込からは観測できない。"}
  - {target: 0x5273A0, status: hypothesis, text: "- **V-729-1**: Random の外見ランダム化の**波及範囲**。直接読める変更は age/complexion と `0x5273A0` の actor morph（rand 3 回）のみ。「84〜90 本の顔モーフ sliders が全て乱数化される」は `0x5C91E0` 経由の UI 再構築と `0x6EDD30`/`0x6EDE10`（morph 系）の挙動を踏むまで `[未確定]`。否定条件: morph 系 setter が単一軸のみを扱い、sliders の `user0`(0xFAE) を乱数化する経路が別に無ければ「90 本」は port 側の近似。**port の `doRandom()` は全スライダー 1:1 builder 順（`race_sex_panel.cpp:1104`）で、これは `V-654-4`（morph→slider 対応未確定）の近似のまま**。"}
  - {target: 0xFF0, status: hypothesis, text: "- **V-729-2**: builder が `0xFF0` に条件付き `2.0` を書く意味（`0x5C45E0`）。tsv では `0xFF0`=`xdefault`（L202）で、ボタン活性/非活性の表現か `[未確定]`。"}
  - {target: 0x5C9CD0, status: hypothesis, text: "- **V-729-3**: Random 本体 `0x5C9CD0` で `0x5221C0`（morph 既定ブロック構築）を呼ぶ意義。`0x5273A0` の乱数結果を `[menu+0x880/0x884]` へ写す前段か、別用途か `[未確定]`。"}
  - {target: 0x5CA6C7, status: hypothesis, text: "- 2026-12-08 起票・取得（v729/v730）。手段 = `D:\\re\\objdump_text.txt`＋`D:\\re\\addr_index.tsv` の grep→read のみ。raw 参照: builder `0x5CA6C7..0x5CA85B`／`FUN_005c4480` 全域 `0x5C4480..0x5C4622`／`FUN_005c4340` 全域 `0x5C4340..0x5C446E`／`FUN_005CC200` Random/Reset ブロック `0x5CC8BA..0x5CCD2D`／Random 本体 `0x5C9CD0..0x5C9F6D`／Reset 本体 `0x5C9C70..0x5C9CCE`／cb `0x5C9F70`/`0x5C9FC0`／`0x5273A0..0x527856`（rand/morph）／`0x555A00`。XML は正典 md5 一致を `md5sum` で確認。`tmp/re/v721_text_draw_canon.md`・`tmp/re/v701*` は読み取りのみ。"}
  - {target: 0x5CA7F5, status: hypothesis, text: "`v729/v730 chargen Random/Reset ボタン`＝id **227(n=0x5CA7F5,名[0xB38FF0])/228(n=0x5CA839,名[0xB38FF8])**、XML は template **101** のみ（実ラベル/id はコード採番、カウンタ `0xB3B5D4`）`[確定(命令)]`；発火=**UP(just-released,`FUN_004031E0(0,2)`) で v701 と整合**`[確定(命令)]`；handler=`FUN_005CC200`(Random `0x5CC8BA`/cb `0x5C9FC0`、Reset `0x5CCC1C`/cb `0x5C9F70`、armed 直行 `0x5CCBE5`/`0x5CCCC8`)`[確定(命令)]`；Random 変更=**menu`[+0x880]`age/`[+0x884]`complexion`＋trait`0xFB1`×3 on (Main,Age)/(Main,Complexion)`、乱数源=**CRT rand()(`0x47DF80`→`0x9859DD` MSVC LCG),raw`rand/32767*50+15`∈[15,65]`**`[確定(命令)]`（90 本化は `[部分確定]` V-729-1）；Reset 復元=**actor 既定（`[0xb39b80]+8`テンプレコピー`0x5528F0`→`0x552880`0.0、実効 raw 0.0、trait 非書込）`[確定(命令)]`；両本体は `0x5C28F0`(commit) を呼ばない`[確定(命令)(negative)]`。成果物 `tmp/re/v729_random_reset.md`。"}
値表: claims.tsv#40122-40194, targets.tsv

# v729/v730 — chargen Random / Reset ボタン（Random=id 227 / Reset=id 228）

- 対象チケット: **v729（Random）／v730（Reset）**。chargen Face ページの Random / Reset ボタンの id・trait・instantiator 配線・handler・発火・本体フィールド・復元元を確定する。
- 対象アーティファクト: `Oblivion.exe` v1.2.0416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 取得手段: 逆アセンブル `D:\re\objdump_text.txt`（.text 全）＋索引 `D:\re\addr_index.tsv`。`grep -n`→`read` offset/limit のみ（awk/sed で全ファイル走査はしない）。GhidraMCP 不使用。
- XML 正典（読み取りのみ）: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B / raw md5 `d367341334fa89101ba4fc077edb52fe` / 705 行 / CRLF、`D:\re\XML_CANONICAL.txt` と一致）。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。アドレスは 6 桁。
- 既存裁定: `v701_click_timing.md`（UP=just-released 発火）／`v660_random_reset_eyes_race_ruling.md`／`v663_random_reset_impl_ruling.md`（本体・乱数源・Reset 既定値）／`v600 §10.7`＝`docs/chargen_ui_spec.md`／`v691_appearance_apply.md`（menu フィールド表・apply tick）／`v696_commit_path.md`（`0x5C28F0`）。

---

## 事実

### v729 — Random（id 227・本体 `0x5C9CD0`）

#### X1. id・trait・instantiator（builder）

- **Random = id 227** `[確定(命令)]`: Face pane builder（`FUN_005CA010`、pane 生成は `0x5CA726 call 0x5c4340`）が 4 ボタンを **`call 0x5c4480`** で生成する。名前引数（EDX で load される直後文字列）と生成コードで並べると:

  | 生成 site | code | 名前ポインタ | 意味 | id |
  |---:|---:|---|---|---:|
  | `0x5CA76D` | `0x3` | `[0xB38FE0]` | Shape | 225 |
  | `0x5CA7B1` | `0x4` | `[0xB38FE8]` | Tone | 226 |
  | `0x5CA7F5` | `0x5` | **`[0xB38FF0]`** | **Random** | **227** |
  | `0x5CA839` | `0x6` | **`[0xB38FF8]`** | **Reset** | **228** |

  根拠（raw）: `5ca735 mov edx,[0xb38fe0]`／`5ca76d call 0x5c4480`、`5ca772 mov edx,[0xb38fe8]`／`5ca7b1 call 0x5c4480`、`5ca7a7…5ca7b6 mov edx,[0xb38ff0]`／`5ca7f5 call 0x5c4480`、`5ca7d4…5ca7fa mov edx,[0xb38ff8]`／`5ca839 call 0x5c4480`。生成コードは `mov [esp+0x4c],0x3/0x4/0x5/0x6`（`0x5CA756`/`0x5CA79A`/`0x5CA7DE`/`0x5CA822`）。
- **id は XML でなく実行時の連番カウンタが決める** `[確定(命令)]`: `FUN_005c4480`（ボタン生成器）は先頭で `mov eax,ds:0xb3b5d4`（`0x5C44A9`）→ `add eax,0x1`（`0x5C44B5`）→ `mov ds:0xb3b5d4,eax`（`0x5C44C6`）し、`5c452c push 0xfa8; call 0x58ceb0` で **`SetFloat(tile, 0xFA8(id), counter)`** する（`0x5C452C`）。生成器の増分は button `0x5C4480`(+1)／slider `0x5C93F0`(+2)（`docs/chargen_ui_spec.md:69`）。Face pane id=224 の直後 4 button が 225/226/227/228。
- **trait 構成（button template id 101 の instance）** `[確定(命令)]`: builder が確定的に書く trait は
  - `0xFA8`(`id`) = カウンタ値（`0x5C452C SetFloat`）
  - `0xFB0`(`user2`) = label（`0x5C4586 SetString`、EDX 引数）
  - `0xFB1`(`user3`) = `[0xa6d2d8]`(sentinel) → `0.0`（`0x5C45A1`/`0x5C45B3 SetFloat`）
  - `0xFB4`(`user6`) = ボタン名/本文（`0x5C45C4 SetString`、EBP 引数）
  - `0xFF0` = 条件付き `2.0`（`0x5C45E0 SetFloat`。tsv では `xdefault`＝用途 `[未確定]`）
  - 加えて template 由来で `clicked`(`0xFE1`)・`mouseover`(`0xFDD`)・`xlist/xup/xdown/xscroll`（XML L313–337）。
  trait 名は読み取り専用 `D:\re\trait_names.tsv` と一致（`0xFA8`=id L127／`0xFB0`=user2 L135／`0xFB1`=user3 L136／`0xFB4`=user6 L139／`0xFDD`=mouseover L183／`0xFE1`=clicked L187／`0xFF0`=xdefault L202）。

#### X2. XML（正典）は Random/Reset の実体を持たない `[確定(XML)]`

- template 5 個: `race_template_pane`(100, L247) / **`race_template_button`(101, L295)** / `race_template_toggle`(102, L401) / `race_template_slider`(103, L562) / `race_template_text`(104, L685)。button template は `<rect name="race_template_button_layout">`（L296）＋`<id> 101 </id>`（L297）。
- ラベル実文字列は XML に無い: `string` は `<copy src="parent()" trait="user2"/>`（L340）で、`user2`(0xFB0) は EXE が書く `[確定(XML)]`（`v662 §2`）。
- XML 全文に文字列 `Random` / `Reset` は **0 件**（`grep -niE "random|reset" ` 一致なし）。Face の 4 ボタンはコード生成で、XML には pane 生成 place-holder しかない（L201「template PANES added here by code」／L286「template items added here by code」）`[確定(XML)]`。
- よって「XML から Random/Reset の id を読む」ことはできない。XML が与えるのは **template 101（button）の構造と trait 集合**のみ `[確定(XML)(negative)]`。XML の `<id>` は 1/2/10/20/90（`race_window`/`grab`/`race_name`/`race_scroll_bar`/`race_button_done`）と template id 100–104 に限られる。

#### X3. HandleClick（`FUN_005CC200`）の配線 `[確定(命令)]`

- 通知 id（クリック要素の `0xFA8`）を `FUN_005CC200` の arg1 として受ける。Random/Reset は「Face pane 内 tile 名の `0xFA8` と arg1 の浮動小数比較」ブロック（`v570 §3`の线性 dispatch、`0x5CC8BA` 以降）。
- **Random ブロック**（`0x5CC8BA`）:
  - `5cc8ba mov eax,ds:0xb38ff0`（tile 名）＋`5cc8e0 mov eax,ds:0xb38f80`（Face pane 名）→ `5cc910 call 0x5c3440`（GetTile）。
  - `5cc936 jp 0x5ccbf4`（不一致→次ブロック）。一致時 `5cc93c cmp BYTE ds:0xb3b4c8,0`。
  - `[0xB3B4C8]==0`（未 armed）: `5cc954 mov ecx,ds:0xb39450`（sRandomizeFace）＋`5cc960 push 0x5c9fc0`(cb)＋`5cc966 call 0x579c10`（ダイアログ表示）→ `5cc96e mov BYTE ds:0xb3b4c8,1`（arm）→ `5cc97a jmp 0x5cd9c5`。
  - `[0xB3B4C8]!=0`（armed）: `5cc943 jne 0x5ccbe5` → `5ccbe5 call 0x5c9cd0`（**本体直行**）。
- **Reset ブロック**（`0x5CCC1C`）:
  - `5ccc1c mov eax,ds:0xb38ff8`＋`5ccc42 mov eax,ds:0xb38f80`(Face) → `5ccc6f call 0x5c3440`。
  - `5ccc8e jp 0x5cccd2`（不一致→次（Age ブロック））。一致時 `5ccc90 cmp BYTE ds:0xb3b4c9,0`。
  - 未 armed: `5ccca4 mov eax,ds:0xb39448`（sResetFace）＋`5cccae push 0x5c9f70`(cb)＋`5cccb4 call 0x579c10`→ `5cccbc mov BYTE ds:0xb3b4c9,1`→ `5cccc3 jmp 0x5cd9d3`。
  - armed: `5ccc96 jne 0x5cccc8` → `5cccc8 call 0x5c9c70`（**本体直行**）。
- ダイアログ本文: Random=`[0xB39450]`＝sRandomizeFace "Randomize face?"／Reset=`[0xB39448]`＝sResetFace "Reset face?"。Yes/No = `[0xB38CF8]`/`[0xB38D00]`。
- コールバック: Random `0x5C9FC0`（`5c9ff3 call 0x578d70`→`5c9ff8 cmp al,2`→`5c9ffc jmp 0x5c9cd0`、否 `5ca001 mov BYTE ds:0xb3b4c8,0`）／Reset `0x5C9F70`（`5c9fa3 call 0x578d70`→`5c9fa8 cmp al,2`→`5c9fac jmp 0x5c9c70`、否 `5c9fb1 mov BYTE ds:0xb3b4c9,0`）。

#### X4. Random 本体 `0x5C9CD0`（raw）`[確定(命令)]`

- `5c9cfa push 0x40c; 5c9cff call 0x589b70`（FindMenu）→ `5c9d25 call 0x9832e6`（→ `esi`＝menu）→ `5c9d3f mov edx,[eax+0x170]; 5c9d45 call edx`（→ actor `edi`）。
- `5c9d4e call 0x5273a0`（**actor 外見の乱数生成**、下記）。
- `5c9d55 call 0x5c91e0`（menu UI 再構築）。
- `5c9d80 call 0x5221c0`（morph 既定ブロック構築）→ `5c9d8c call 0x553b30` → **`5c9dbf fstp DWORD PTR [esi+0x880]`**。
- Age tile: `5c9dc5 mov eax,ds:0xb38f98`(Age)＋`5c9dda mov eax,ds:0xb38f70`(Main) → `5c9e0a call 0x5c3440`。`5c9e2c`/`5c9e40`/`5c9e52` `push 0xfb1; call 0x58ceb0`（sentinel→値→`0.0` の 3 連 SetFloat）。
- `5c9e6d call 0x522230` → `5c9dbf` と同型で **`5c9e9e fstp DWORD PTR [esi+0x884]`**。
- Complexion tile: `5c9ea4 mov eax,ds:0xb38fa0`＋`5c9eb9 mov eax,ds:0xb38f70`(Main) → `5c9ee9 call 0x5c3440`。`5c9f0b`/`5c9f1f`/`5c9f31` `push 0xfb1 SetFloat` 3 連。`5c9f6d ret`。
- **変更フィールド集合（直接書込）** `[確定(命令)]`: `RaceSexMenu[+0x880]`（age）・`RaceSexMenu[+0x884]`（complexion）＋ trait `0xFB1`(user3) を (Main,Age)/(Main,Complexion) の 2 tile へ各 3 回。`v691 §5` の field 表（`[+0x880]` age／`[+0x884]` complexion）と一致。**メニュー側の直接書込はこの 2 フィールドのみ**。
- **乱数源** `[確定(命令)]`: `0x5273A0` が `call 0x47df80`（seed/rand wrapper）を **3 回**（`0x527481`/`0x5275FC`/`0x527735`）。`5c27491 fdiv QWORD PTR ds:0xa3d5a8`(=32767.0) `dc0d` … `5c27497 fmul QWORD PTR ds:0xa3f3d0`(=50.0) `5c2749d fld QWORD PTR ds:0xa492f0`(=15.0) `fadd` → **`v = rand()/32767*50 + 15`**、`fld [0xa468fc]`(=15)/`fld [0xa47800]`(=65) で **[15,65] クランプ**。`0x47DF80` は更に `0x9859DD`（MSVC CRT LCG: `*0x343FD +0x269EC3`、`>>0x10 &0x7FFF` ∈ [0,32767]）へ（`v663 §A2`）。actor 側書込は morph 系 `0x555A00`（`5c555a3e call 0x6edd30`／`e8 0x6ede10`）を **4 回**（`0x52754E`/`0x527566`/`0x527709`/`0x527721`）。

#### X5. 発火タイミング（DOWN / UP / 連打）`[確定(命令)]`

- Random/Reset は `race_template_button`（template 101）の instance で、クリックは menu 一般の `FUN_005821F0`（per-frame）を経由する。`5c825e4 SetFloat(0xfe1,clicked,1.0)`→`5c825fa SetFloat(clicked,0.0)` の一時パルス後、**同一 call 内**で `5c8261b GetTrait(id=0xfa8)`→`0x9828c0`→`5c8262e call eax`（vtable+0xc＝コマンド送出）。送出される arg1 は当該ボタンの `0xFA8`＝227/228 `[確定(命令)]`（`v701 §1`）。
- ゲートは `FUN_004031E0(0,2)`（mode2 = **just-released**）: `5c823af push 2; 5c823b8 call 0x4031e0`、`5c8251b cmp [esp+0x48],edi; 5c8251f je 0x58264f`。mode2 は現フレーム bit 0 かつ前フレーム bit 1 = **離上（UP）** `[確定(命令)]`（`v701` 追補・逆コンパイル `docs/Oblivion_decompiled.c:288829`）。
- → **Random/Reset は UP（just-released）で発火**。v701 の UP 裁定と**整合** `[確定(命令)]`。
- 連打: 初回 UP で `[0xB3B4C8]`/`[0xB3B4C9]` を 1 にしダイアログ表示。armed 中の UP は `0x5CCBE5`/`0x5CCCC8` から本体直行（再ダイアログなし）。No は cb がフラグを 0 に戻すので次回 UP で再ダイアログ `[確定(命令)]`。

### v730 — Reset（id 228・本体 `0x5C9C70`）

#### Y1. 本体 `0x5C9C70`（raw）`[確定(命令)]`

- `5c9c70 push 0x40c; 5c9c75 call 0x589b70`（FindMenu。0 なら `5c9cce ret`）→ `5c9c92 call 0x5898f0`；`5c9c98 call 0x9832e6`（→ `esi`＝menu）。
- `5c9ca6 mov ecx,ds:0xb333c4; 5c9cac mov eax,[ecx]; 5c9cae mov edx,[eax+0x170]; 5c9cb4 call edx`（→ actor）→ **`5c9cb8 call 0x521e40`**（actor 外見リセット）。
- `5c9cbf call 0x5c91e0`（menu UI 再構築）→ `5c9cc4 push 0; 5c9cc8 call 0x5c7ba0`（menu の toggle/list 再充填）→ `5c9cce ret`。
- **Reset 本体は trait を 1 つも書かない** `[確定(命令)]`: `0x5C9C70..0x5C9CCE` に `push 0xfb1` 等の SetFloat/SetString サイトが 0 件。

#### Y2. 復元元 `[確定(命令)]`

- `0x521E40(actor)`: `[0xb333c4]` vtable+0x128 arg0x45 → `5c... call 0x5538D0` → **`[0xb39b80]+8`（グローバル morph テンプレート）** → **`call 0x5528F0(src=テンプレート, dest=actor)`** → **`call 0x552880(actor)`**（3 群 count 50/30/50 = **130** の値配列を `0.0` に初期化）。
- 呼び出し順が「テンプレートコピー → 0.0 初期化」なので **actor のモーフ値は最終的に 0.0**。対象は **全モーフ（カレントページ非依存）**。`-2.0` は Reset 経路に無い（`v663 §A1`、`[0x521E40,0x522300)` に `[0xa3f400]`/`[0xa53954]` 参照 0 件）。
- その後の `0x5C7BA0(menu,0)` が actor 側から UI（toggles/lists/race 一覧）を再充填する。
- → **復元元 = actor の既定（グローバル morph テンプレートをコピーしたのち 0.0 で上書き）＝実効は raw 0.0**。XML 既定でも軸別既定値テーブルでもない `[確定(命令)]`。port の `doReset()`（全スライダー `0.0`）と一致。

### Z. 共通 — commit への影響

- Random 本体 `0x5C9CD0..0x5C9F54` と Reset 本体 `0x5C9C70..0x5C9CCE` は **`0x5C28F0` を call しない**（両本体に `call 0x5c28f0` 0 件）`[確定(命令)(negative)]`。`0x5C28F0`（commit）へは `0x5C2BA0`（Done/Return の確認経路）からのみ到達する（`v696`／`v363`）。→ **Random/Reset は menu を閉じない・gameplay を確定しない**。編集中の外見は per-tick apply `FUN_005cdef0` が担う（`v691 §6`／`v696`）。

---

## 判定

| # | 問い | 答え | 根拠 | ラベル |
|---|---|---|---|---|
| 1 | XML での Random/Reset id | **XML に無い**。XML は button template **id 101** のみ。実 id は builder が実行時カウンタ `0xB3B5D4` で採番。Random=**227**（`0x5CA7F5`、名 `[0xB38FF0]`）／Reset=**228**（`0x5CA839`、名 `[0xB38FF8]`） | X1/X2 | `[確定(命令)]` |
| 1b | trait 構成 | button template 101 の instance。`0xFA8`(id)・`0xFB0`(user2=label)・`0xFB1`(user3)・`0xFB4`(user6=本文)・`0xFF0`(条件 2.0)、template 由来 `clicked`/`mouseover`/`xlist` | X1 | `[確定(命令)]` |
| 2 | instantiator / handler 配線 | builder `0x5CA726..0x5CA85B`（`call 0x5c4480`×4）→ menu 生成。handler=`FUN_005CC200`（arg1=id）: Random ブロック `0x5CC8BA`（→ cb `0x5C9FC0`/直行 `0x5CCBE5`）／Reset ブロック `0x5CCC1C`（→ cb `0x5C9F70`/直行 `0x5CCCC8`） | X1/X3 | `[確定(命令)]` |
| 3 | 発火タイミング | **UP（just-released, mode2）**。`FUN_005821F0` パルス→同 call 内 `id(0xFA8)`→vtable+0xc。ゲート=`FUN_004031E0(0,2)` | X5 | `[確定(命令)]` |
| 3b | v701 との整合 | **整合**（同じ `FUN_004031E0(0,2)` just-released ゲート） | X5 | `[確定(命令)]` |
| 4 | Random 変更フィールド集合 | 直接書込は `RaceSexMenu[+0x880]`(age)・`[+0x884]`(complexion)＋ trait `0xFB1` を (Main,Age)/(Main,Complexion)。actor 側は `0x5273A0` が morph 系へ書く | X4 | `[確定(命令)]`（直接分） |
| 4b | Random 乱数源 | **CRT `rand()`**（`0x47DF80`→`0x9859DD` MSVC LCG `*0x343FD+0x269EC3, >>16 &0x7FFF`）。raw `v=rand()/32767*50+15`→`[15,65]` clamp | X4 | `[確定(命令)]` |
| 4c | 90 スライダー全部を乱数化するか | `0x5273A0` の rand は 3 回・morph setter は 4 回のみで、**「90」本の直接ドローは無い**。直接読める変更は age/complexion + actor morph。UI 反映は `0x5C91E0` | X4, 陰性対照 NC-4 | `[部分確定]` |
| 5 | Reset 復元元 | actor 既定 = **グローバル morph テンプレート（`[0xb39b80]+8`）コピー → 0.0 上書き → 実効 raw 0.0**（全モーフ、ページ非依存）。trait 非書込 | Y1/Y2 | `[確定(命令)]` |
| 6 | commit `0x5C28F0` への影響 | 両本体は `0x5C28F0` を呼ばない（menu 閉鎖/確定なし）。編集中の外見は per-tick apply が担う | Z | `[確定(命令)(negative)]` |

### 外見適用 tick ヘルパとの重なり（1 行）

- Random が書く `[menu+0x880]`(age)/`[menu+0x884]`(complexion) は per-tick apply `FUN_005cdef0`（`0x5CE166` 付近）が NPC へ適用する menu フィールドそのもので、Random は NPC を直接書かず apply tick に渡す `[確定(命令)]`（`v691 §6`／`v696`）。加えて Random 本体は `0x5C91E0`（UI 再構築）を、Eyes apply も（`0x5C9A97`）呼ぶ共通ヘルパ `[確定(命令)]`（`v691 §6`）。

---

## 陰性対照

- **NC-1（XML にラベル文字列が無い）** `[確定(XML)]`: `race_sex_menu.xml` を `grep -niE "random|reset"` して一致 **0 件**。ラベルは EXE が `user2`(0xFB0) に `SetString` する（builder `0x5C4586`）。→ 「XML から Random/Reset を同定」は不成立で、コード採番（227/228）が唯一の実 id。
- **NC-2（Reset は trait 非書込、Random は書く）** `[確定(命令)]`: `0x5C9C70..0x5C9CCE` に `push 0xfb1` 等が **0 件**、`0x5C9CD0..0x5C9F54` に `push 0xfb1` が **6 件**。→ 両者を trait 書込の有無で識別できる。
- **NC-3（両本体は commit を呼ばない）** `[確定(命令)(negative)]`: 両本体範囲に `call 0x5c28f0` が **0 件**。→ Random/Reset が Done とは別経路であることの対照。
- **NC-4（Random 本体は 90 回ドローしない）** `[確定(命令)]`: `0x5273A0` 内の `call 0x47df80`(rand) は **3 回**（`0x527481`/`0x5275FC`/`0x527735`）、`call 0x555a00`(morph setter) は **4 回**（`0x52754E`/`0x527566`/`0x527709`/`0x527721`）。本体 `0x5C9CD0` も後方ジャンプ（ループ）を持たない（全走査、`jmp` は前方のみ）。→ 「全 90 スライダーへ rand を 1 回ずつ」は直接書込からは観測できない。

---

## 未確定

- **V-729-1**: Random の外見ランダム化の**波及範囲**。直接読める変更は age/complexion と `0x5273A0` の actor morph（rand 3 回）のみ。「84〜90 本の顔モーフ sliders が全て乱数化される」は `0x5C91E0` 経由の UI 再構築と `0x6EDD30`/`0x6EDE10`（morph 系）の挙動を踏むまで `[未確定]`。否定条件: morph 系 setter が単一軸のみを扱い、sliders の `user0`(0xFAE) を乱数化する経路が別に無ければ「90 本」は port 側の近似。**port の `doRandom()` は全スライダー 1:1 builder 順（`race_sex_panel.cpp:1104`）で、これは `V-654-4`（morph→slider 対応未確定）の近似のまま**。
- **V-729-2**: builder が `0xFF0` に条件付き `2.0` を書く意味（`0x5C45E0`）。tsv では `0xFF0`=`xdefault`（L202）で、ボタン活性/非活性の表現か `[未確定]`。
- **V-729-3**: Random 本体 `0x5C9CD0` で `0x5221C0`（morph 既定ブロック構築）を呼ぶ意義。`0x5273A0` の乱数結果を `[menu+0x880/0x884]` へ写す前段か、別用途か `[未確定]`。

---

## 来歴

- 2026-12-08 起票・取得（v729/v730）。手段 = `D:\re\objdump_text.txt`＋`D:\re\addr_index.tsv` の grep→read のみ。raw 参照: builder `0x5CA6C7..0x5CA85B`／`FUN_005c4480` 全域 `0x5C4480..0x5C4622`／`FUN_005c4340` 全域 `0x5C4340..0x5C446E`／`FUN_005CC200` Random/Reset ブロック `0x5CC8BA..0x5CCD2D`／Random 本体 `0x5C9CD0..0x5C9F6D`／Reset 本体 `0x5C9C70..0x5C9CCE`／cb `0x5C9F70`/`0x5C9FC0`／`0x5273A0..0x527856`（rand/morph）／`0x555A00`。XML は正典 md5 一致を `md5sum` で確認。`tmp/re/v721_text_draw_canon.md`・`tmp/re/v701*` は読み取りのみ。
- 本裁定は `v663` の「Random=全 90 スライダー」を**直接書込の範囲で限定**（V-729-1）。`v660`/`v663` の Reset 既定値（raw 0.0）と乱数源（CRT rand）を再確認して採用。

---

## 台帳追記用（1 行）

`v729/v730 chargen Random/Reset ボタン`＝id **227(n=0x5CA7F5,名[0xB38FF0])/228(n=0x5CA839,名[0xB38FF8])**、XML は template **101** のみ（実ラベル/id はコード採番、カウンタ `0xB3B5D4`）`[確定(命令)]`；発火=**UP(just-released,`FUN_004031E0(0,2)`) で v701 と整合**`[確定(命令)]`；handler=`FUN_005CC200`(Random `0x5CC8BA`/cb `0x5C9FC0`、Reset `0x5CCC1C`/cb `0x5C9F70`、armed 直行 `0x5CCBE5`/`0x5CCCC8`)`[確定(命令)]`；Random 変更=**menu`[+0x880]`age/`[+0x884]`complexion`＋trait`0xFB1`×3 on (Main,Age)/(Main,Complexion)`、乱数源=**CRT rand()(`0x47DF80`→`0x9859DD` MSVC LCG),raw`rand/32767*50+15`∈[15,65]`**`[確定(命令)]`（90 本化は `[部分確定]` V-729-1）；Reset 復元=**actor 既定（`[0xb39b80]+8`テンプレコピー`0x5528F0`→`0x552880`0.0、実効 raw 0.0、trait 非書込）`[確定(命令)]`；両本体は `0x5C28F0`(commit) を呼ばない`[確定(命令)(negative)]`。成果物 `tmp/re/v729_random_reset.md`。
