id: v678
title: v678 SkillsMenu（`0x408`）の行定義（R9 / 採番 v678 / 効くチケット: **#224**）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算（§事実 8）。
status: confirmed
kind: 確定
targets: 0xB0A1A8, 0xFB3, 0x565be0, 0xB38640, 0xfb0, 0xfb1, 0x565c30, 0x585410, 0x5D6270, 0x5D6590, 0x98262d, 0xA6D758
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x408, status: hypothesis, text: "# v678 SkillsMenu（`0x408`）の行定義（R9 / 採番 v678 / 効くチケット: **#224**）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 005d6390, status: hypothesis, text: "- 行は builder `FUN_005d6390`（`0x5D6390`）が生成し、**mode（第 2 引数 → `[obj+0x3C]`）で行集合を丸ごと切り替える**: mode 0 = 技能 21、mode 1 = 属性 8、mode 2 = 固定 3、mode 3 = 星座リスト。"}
  - {target: 005d6270, status: hypothesis, text: "- 各モードは**同一の行 builder `FUN_005d6270`（`0x5D6270`）を行数回呼ぶ**。行のラベルは引数で渡り、値は `FUN_00565cc0(avIdx)`（AV 名 getter）が返す AV 名（AV 名テーブル `0xB0A1A8`）。"}
  - {target: 0x5D653A, status: hypothesis, text: "mode 分岐 `0x5D653A jne 0x5d6646`（mode≠0 で `0x5D6646` へ）。mode 保存は `0x5D652E mov [esi+0x40],arg1`（context）/ `0x5D6537 mov [esi+0x3c],eax`（mode）。"}
  - {target: 0x5D6590, status: hypothesis, text: "| 0（技能） | 21 | `0x5D6590`〜`0x5D65B0`（`0x5D65AD cmp edi,0x15` / `jl`） | `arg1=` AV 名 / `arg2=` AV 添字 | `0xFB3`(user5) ← `[0xB38630]`(sMajorSkills) |"}
  - {target: 0x5D6693, status: hypothesis, text: "| 1（属性） | 8 | `0x5D6693`〜`0x5D66C7`（`0x5D66C4 cmp ebp,8` / `jl`） | `arg1=` AV 名 / `arg2=` AV 添字 | `0xFB3`(user5) ← `[0xB38638]`(sFavoredAttributes) |"}
  - {target: 0x5D6746, status: hypothesis, text: "| 2（特化） | 3 | `0x5D6746`/`0x5D6756`/`0x5D6765`（固定 3 回） | `arg1=` `[0xB385D8]/[0xB385E0]/[0xB385E8]` | `0xFB3`(user5) ← `[0xB38640]` |"}
  - {target: 0x5D67D0, status: hypothesis, text: "| 3（星座） | n（リスト） | `0x5D67D0`〜`0x5D680A`（`[0xB33A98]+0x8C` の BSSimpleList） | `arg1=[node+0x1c]`（0 なら `0xA2F7EC`）/ `arg2=[node+0xc]` | — |"}
  - {target: 0x5D6585, status: hypothesis, text: "mode 0（技能）の行構築（`0x5D6585`〜`0x5D65DA`）:"}
  - {target: 005D658D, status: hypothesis, text: "005D658D  xor edi,edi                  ; i = 0"}
  - {target: 005D6590, status: hypothesis, text: "005D6590  push 0x5d56c0"}
  - {target: 005D6595, status: hypothesis, text: "005D6595  push edi"}
  - {target: 005D6596, status: hypothesis, text: "005D6596  push 2                       ; kind = 2（技能）"}
  - {target: 005D6598, status: hypothesis, text: "005D6598  call 0x565be0                ; eax = AV 添字（0x0C+i）"}
  - {target: 005D659D, status: hypothesis, text: "005D659D  add esp,8"}
  - {target: 005D65A0, status: hypothesis, text: "005D65A0  push eax"}
  - {target: 005D65A1, status: hypothesis, text: "005D65A1  lea ecx,[esp+0x20]           ; リスト（AV 添字を格納）"}
  - {target: 005D65A5, status: hypothesis, text: "005D65A5  call 0x416650"}
  - {target: 005D65AA, status: hypothesis, text: "005D65AA  add edi,1"}
  - {target: 005D65AD, status: hypothesis, text: "005D65AD  cmp edi,0x15                 ; 0x15 = 21"}
  - {target: 005D65B0, status: hypothesis, text: "005D65B0  jl 0x5d6590"}
  - {target: 005D65B2, status: hypothesis, text: "005D65B2  lea ebx,[esp+0x18]           ; リスト先頭"}
  - {target: 005D65B6, status: hypothesis, text: "005D65B6  mov edi,[ebx]                ; edi = AV 添字（0x0C..0x20）"}
  - {target: 005D65B8, status: hypothesis, text: "005D65B8  push edi"}
  - {target: 005D65B9, status: hypothesis, text: "005D65B9  push edi"}
  - {target: 005D65BA, status: hypothesis, text: "005D65BA  call 0x565cc0                ; eax = AV 名（edi の名前）"}
  - {target: 005D65BF, status: hypothesis, text: "005D65BF  add esp,4"}
  - {target: 005D65C2, status: hypothesis, text: "005D65C2  push eax                     ; arg1 = AV 名"}
  - {target: 005D65C3, status: hypothesis, text: "005D65C3  mov ecx,esi"}
  - {target: 005D65C5, status: hypothesis, text: "005D65C5  call 0x5d6270                ; arg2 = edi = AV 添字"}
  - {target: 0x5D6693, status: hypothesis, text: "mode 1（属性）の行構築（`0x5D6693`〜`0x5D66C7`）:"}
  - {target: 005D6693, status: hypothesis, text: "005D6693  xor ebx,ebx"}
  - {target: 005D6695, status: hypothesis, text: "005D6695  xor ebp,ebp                  ; i = 0"}
  - {target: 005D6697, status: hypothesis, text: "005D6697  push ebp"}
  - {target: 005D6698, status: hypothesis, text: "005D6698  push 0                       ; kind = 0（属性）"}
  - {target: 005D669A, status: hypothesis, text: "005D669A  call 0x565be0                ; eax = AV 添字（= i、0..7）"}
  - {target: 005D669F, status: hypothesis, text: "005D669F  mov edi,eax"}
  - {target: 005D66A1, status: hypothesis, text: "005D66A1  add esp,8"}
  - {target: 005D66A4, status: hypothesis, text: "005D66A4  push edi"}
  - {target: 005D66A5, status: hypothesis, text: "005D66A5  push edi"}
  - {target: 005D66A6, status: hypothesis, text: "005D66A6  call 0x565cc0                ; eax = AV 名"}
  - {target: 005D66AB, status: hypothesis, text: "005D66AB  add esp,4"}
  - {target: 005D66AE, status: hypothesis, text: "005D66AE  push eax                     ; arg1 = AV 名"}
  - {target: 005D66AF, status: hypothesis, text: "005D66AF  mov ecx,esi"}
  - {target: 005D66B1, status: hypothesis, text: "005D66B1  call 0x5d6270                ; arg2 = edi = AV 添字"}
  - {target: 005D66C1, status: hypothesis, text: "005D66C1  add ebp,1"}
  - {target: 005D66C4, status: hypothesis, text: "005D66C4  cmp ebp,8"}
  - {target: 005D66C7, status: hypothesis, text: "005D66C7  jl 0x5d6697"}
  - {target: 0x565BE0, status: hypothesis, text: "`0x565BE0 mov eax,[esp+4]; cmp eax,6; ja 0x565c2c; jmp [eax*4+0x565c30]`。jump table `0x565C30` の実読値:"}
  - {target: 0x565BF0, status: hypothesis, text: "| 0 | `0x565BF0` | `movsx eax,byte[esp+8]` | `index + 0x00` | 0x00–0x07（8 属性） |"}
  - {target: 0x565BF6, status: hypothesis, text: "| 1 | `0x565BF6` | `add eax,8` | `index + 0x08` | Health/Magicka/Fatigue/Encumbrance |"}
  - {target: 0x565BFF, status: hypothesis, text: "| **2** | `0x565BFF` | `add eax,0x0c` | `index + 0x0C` | **0x0C–0x20（21 技能）** |"}
  - {target: 0x565C08, status: hypothesis, text: "| 3 | `0x565C08` | `add eax,0x21` | `index + 0x21` | 特殊値 |"}
  - {target: 0x565C11, status: hypothesis, text: "| 4 | `0x565C11` | `add eax,0x25` | `index + 0x25` | 特殊値 |"}
  - {target: 0x565C1A, status: hypothesis, text: "| 5 | `0x565C1A` | `add eax,0x28` | `index + 0x28` | 特殊値 |"}
  - {target: 0x565C23, status: hypothesis, text: "| 6 | `0x565C23` | `add eax,0x2a` | `index + 0x2A` | 特殊値 |"}
  - {target: 0x565C2C, status: hypothesis, text: "| >6 | `0x565C2C` | `xor eax,eax` | 0 | 範囲外 |"}
  - {target: 0x00, status: hypothesis, text: "→ **属性 = AV `0x00`..`0x07`**、**技能 = AV `0x0C`..`0x20`**（`0x20-0x0C+1 = 21`、python 検算 §8）。v661 §4 の jump table offset `{0x00,0x08,0x0C,0x21,0x25,0x28,0x2A}` と一致。"}
  - {target: 00565CC0, status: hypothesis, text: "00565CC0  mov eax,[esp+4]"}
  - {target: 00565CC4, status: hypothesis, text: "00565CC4  cmp eax,0x27"}
  - {target: 00565CC7, status: hypothesis, text: "00565CC7  ja 0x565cd7"}
  - {target: 00565CC9, status: hypothesis, text: "00565CC9  mov eax,[eax*4+0xb12758]     ; AV info ポインタ配列（statID 0..0x27）"}
  - {target: 00565CD0, status: hypothesis, text: "00565CD0  test eax,eax / je"}
  - {target: 00565CD4, status: hypothesis, text: "00565CD4  mov eax,[eax]                ; *(AVinfo) = 名前 char*"}
  - {target: 00565CD6, status: hypothesis, text: "00565CD6  ret"}
  - {target: 00565CD7, status: hypothesis, text: "00565CD7  cmp eax,0x48 / jge / mov eax,[eax*4+0xb12868]   ; statID 0x28..0x47"}
  - {target: 0xB12758, status: hypothesis, text: "- `0xB12758` / `0xB12868` は実読で `0xB3A034..` を指す `.data` スロット列（BSS 相当、実行時充填）→ **名前ポインタは静的には読めない**。名前実体は AV 名テーブル `0xB0A1A8`（下記 §5）を使う。"}
  - {target: 0x5D62AD, status: hypothesis, text: "| `0x5D62AD push 0xfd0` + `0x5D62D8 push 0xfaa` | `0xFAA` | `listindex` | `menu.child_count − 1`（= 行 index） |"}
  - {target: 0x5D62EA, status: hypothesis, text: "| `0x5D62EA push 0xfae` | `0xFAE` | `user0` | 行 index（同上） |"}
  - {target: 0x5D6338, status: hypothesis, text: "| `0x5D6338 push ebx` + `0x5D6339 push 0xfaf` | `0xFAF` | `user1` | **ラベル名（原文字列）** |"}
  - {target: 0x5D6328, status: hypothesis, text: "| `0x5D6328 lea ecx,[esi+8]` + `0x5D6333 call 0x4028d0` | tile+8 | （tile 名） | ラベル名を**空白→`_` 変換**（`0x5D6307 cmp cl,0x20` / `0x5D630E mov byte,0x5f`） |"}
  - {target: 0x5D6352, status: hypothesis, text: "| `0x5D6352 push 0xfb0` | `0xFB0` | `user2` | **AV 添字**（arg2） |"}
  - {target: 0x5D6362, status: hypothesis, text: "| `0x5D6362 push 0xfb1` | `0xFB1` | `user3` | `1.0`（selected） |"}
  - {target: 0xA2F928, status: hypothesis, text: "- 定数: `0xA2F928` = double `1.0`（`fsub qword` で child_count−1）、`0xA379B4` = float `2.0`、`0xA46C30` = float `3.0`。"}
  - {target: 0xFB1, status: hypothesis, text: "- **メニュー側 trait**（builder、ecx=menu）: `0xFB1`(user3)=mode（0.0/1.0/2.0/3.0 → XML `<user3>` の \"mode of menu\" と一致）、`0xFB2`(user4)=`1.0`、`0xFB3`(user5)=見出し GMST、`0xFB6`(user8)=`2.0`/`1.0`（from class）。"}
  - {target: 0xFAF, status: hypothesis, text: "- **v661 §5 の trait↔userN 割当は誤り**: v661 は `0xFAF`=user3 / `0xFB0`=user4 / `0xFB1`=user5 としたが、正しい対応は `[report §3.2]` = `0xFAE..0xFC7` が `user0..user25`、すなわち `0xFAF`=**user1**、`0xFB0`=**user2**、`0xFB1`=**user3**。また `0xFAA` は userN ではなく **listindex**。XML の `skills_template_name` は `parent().user1`、`skills_selected` は `parent().user3`、テンプレート注記は `user0`=list position index / `user2`=ActorValue `[XML]` を満たすのはこの割当のみ（知り方: 命令の `push imm` と §3.2 の trait 名→ID 表の突合）。"}
  - {target: 0xB0A1A8, status: hypothesis, text: "ラベル名は AV 名テーブル `0xB0A1A8`（`[report §46.1]`、`§3.2`）を probe2 で実読した値。AV 添字 = 行 builder の `user2`（`0xFB0`）。"}
  - {target: 0x5D6590, status: hypothesis, text: "**mode 0 = 技能（21 行、`0x5D6590` ループ）**"}
  - {target: 0xB0A1A8, status: hypothesis, text: "| 行 index | 種類 | ラベル id（AV） | ラベル名（`0xB0A1A8[AV]`） |"}
  - {target: 0x0C, status: hypothesis, text: "| 0 | 技能 | 0x0C | Armorer |"}
  - {target: 0x0D, status: hypothesis, text: "| 1 | 技能 | 0x0D | Athletics |"}
  - {target: 0x0E, status: hypothesis, text: "| 2 | 技能 | 0x0E | Blade |"}
  - {target: 0x0F, status: hypothesis, text: "| 3 | 技能 | 0x0F | Block |"}
  - {target: 0x10, status: hypothesis, text: "| 4 | 技能 | 0x10 | Blunt |"}
  - {target: 0x11, status: hypothesis, text: "| 5 | 技能 | 0x11 | HandToHand |"}
  - {target: 0x12, status: hypothesis, text: "| 6 | 技能 | 0x12 | HeavyArmor |"}
  - {target: 0x13, status: hypothesis, text: "| 7 | 技能 | 0x13 | Alchemy |"}
  - {target: 0x14, status: hypothesis, text: "| 8 | 技能 | 0x14 | Alteration |"}
  - {target: 0x15, status: hypothesis, text: "| 9 | 技能 | 0x15 | Conjuration |"}
  - {target: 0x16, status: hypothesis, text: "| 10 | 技能 | 0x16 | Destruction |"}
  - {target: 0x17, status: hypothesis, text: "| 11 | 技能 | 0x17 | Illusion |"}
  - {target: 0x18, status: hypothesis, text: "| 12 | 技能 | 0x18 | Mysticism |"}
  - {target: 0x19, status: hypothesis, text: "| 13 | 技能 | 0x19 | Restoration |"}
  - {target: 0x1A, status: hypothesis, text: "| 14 | 技能 | 0x1A | Acrobatics |"}
  - {target: 0x1B, status: hypothesis, text: "| 15 | 技能 | 0x1B | LightArmor |"}
  - {target: 0x1C, status: hypothesis, text: "| 16 | 技能 | 0x1C | Marksman |"}
  - {target: 0x1D, status: hypothesis, text: "| 17 | 技能 | 0x1D | Mercantile |"}
  - {target: 0x1E, status: hypothesis, text: "| 18 | 技能 | 0x1E | Security |"}
  - {target: 0x1F, status: hypothesis, text: "| 19 | 技能 | 0x1F | Sneak |"}
  - {target: 0x20, status: hypothesis, text: "| 20 | 技能 | 0x20 | Speechcraft |"}
  - {target: 0x5D6697, status: hypothesis, text: "**mode 1 = 属性（8 行、`0x5D6697` ループ）**"}
  - {target: 0xB0A1A8, status: hypothesis, text: "| 行 index | 種類 | ラベル id（AV） | ラベル名（`0xB0A1A8[AV]`） |"}
  - {target: 0x00, status: hypothesis, text: "| 0 | 属性 | 0x00 | Strength |"}
  - {target: 0x01, status: hypothesis, text: "| 1 | 属性 | 0x01 | Intelligence |"}
  - {target: 0x02, status: hypothesis, text: "| 2 | 属性 | 0x02 | Willpower |"}
  - {target: 0x03, status: hypothesis, text: "| 3 | 属性 | 0x03 | Agility |"}
  - {target: 0x04, status: hypothesis, text: "| 4 | 属性 | 0x04 | Speed |"}
  - {target: 0x05, status: hypothesis, text: "| 5 | 属性 | 0x05 | Endurance |"}
  - {target: 0x06, status: hypothesis, text: "| 6 | 属性 | 0x06 | Personality |"}
  - {target: 0x07, status: hypothesis, text: "| 7 | 属性 | 0x07 | Luck |"}
  - {target: 0x565BE0, status: hypothesis, text: "- 順序は `0x565BE0(kind,i)` の昇順（技能 = `0x0C+i`、属性 = `i`）。知り方: ループ命令（`edi<0x15` / `ebp<8`）と jump table 実読。"}
  - {target: 0xC, status: hypothesis, text: "- **注意（port との差）**: エンジン名は空白なし（`HandToHand` / `HeavyArmor` / `LightArmor`）。port `ui_character_creation.h` の `SKILL_NAMES` は表示用に `Hand-to-Hand` / `Heavy Armor` / `Light Armor` と空白入り。AV 添字順（0xC 起点）は一致。"}
  - {target: 0xFB3, status: hypothesis, text: "- SkillsMenu の見出しは**リスト行ではなくメニュー trait `user5`（`0xFB3`）**に入る。`[XML]` では `skills_information_text` が `SkillsMenu.user5` を表示する。"}
  - {target: 0x5D655E, status: hypothesis, text: "- builder が mode ごとに設定する文字列（`0x5D655E` / `0x5D666C` / `0x5D6730` の `push 0xfb3; call 0x58ced0`）:"}
  - {target: 0xB38630, status: hypothesis, text: "| 0（技能） | `0xB38630`（= `sMajorSkills` 登録スロット） | `[未確定]`（実行時充填、§未確定 U-3） |"}
  - {target: 0xB38638, status: hypothesis, text: "| 1（属性） | `0xB38638`（= `sFavoredAttributes`） | `[未確定]` |"}
  - {target: 0xB38640, status: hypothesis, text: "| 2（特化） | `0xB38640` | `[未確定]` |"}
  - {target: 0x3C, status: hypothesis, text: "- **属性と技能の区切り = mode の切替**（`[obj+0x3C]`）。1 ページ内に属性行と技能行は**混在しない**（mode は排他）。リスト内に区切り行・見出し行は持たない（テンプレートは 1 種のみ）。"}
  - {target: 0x44, status: hypothesis, text: "- `[obj+0x44]` は mode 0 で `7`（`0x5D656A mov [esi+0x44],7`）、mode 1 で `2`（`0x5D6678 mov [esi+0x44],2`）= 選択必須数（major skills 7 / favored attributes 2）。区切りではなくカウント。"}
  - {target: 005976b0, status: hypothesis, text: "- **ページ = ClassMenu ウィザードの step**（呼出側が mode を切替）。`[capstone]`/`[v661 §6]`: step 1→mode 2、step 2→mode 1、step 3→mode 0（`FUN_005976b0` `0x5976B0`）。SkillsMenu 自身にタブは無い。"}
  - {target: 0x5D6295, status: hypothesis, text: "- 行 builder は `0x5D6295 push 0xA6D758; call 0x585410`。`0xA6D758` の文字列は実読で **`chargen_skill_template`**。"}
  - {target: 0x585410, status: hypothesis, text: "- `0x585410` は `[ecx+8]` のテンプレート列を `strcmp`（`0x98262d`）で正引き + 実体化する関数（`0x585462 call 0x98262d` / `0x585490 push 0x14; call 0x401f00` で確保）。"}
  - {target: 0x3C, status: hypothesis, text: "| 技能行のページ | mode 0（`[obj+0x3C]==0`）。**21 行**。ループ `0x5D6590`〜（`edi<0x15`） | `[capstone]` |"}
  - {target: 0x3C, status: hypothesis, text: "| 属性行のページ | mode 1（`[obj+0x3C]==1`）。**8 行**。ループ `0x5D6697`〜（`ebp<8`） | `[capstone]` |"}
  - {target: 0x0C, status: hypothesis, text: "| 行 index → ラベル id | 技能 `i → AV 0x0C+i`、属性 `i → AV i`（`FUN_00565be0` jump table `0x565C30`） | `[capstone]` |"}
  - {target: 00565cc0, status: hypothesis, text: "| ラベル名 | `FUN_00565cc0(AV)` が返す AV 名。実体は `0xB0A1A8[AV]`（`§46.1`） | `[capstone/report]` |"}
  - {target: 0xFAA, status: hypothesis, text: "| 行 trait | `user0`=行 index、`user1`=ラベル名、`user2`=AV 添字、`user3`=selected（1.0）、`0xFAA listindex`=行 index | `[capstone/report §3.2]` |"}
  - {target: 0xFB3, status: hypothesis, text: "| 見出し | メニュー trait `user5`（`0xFB3`）。mode 0 = `sMajorSkills`、mode 1 = `sFavoredAttributes`、mode 2 = `0xB38640` | `[capstone]` |"}
  - {target: 0xB0A1A8, status: hypothesis, text: "- **N1（Main ページ #217 と重複しない）**: port `race_sex_panel.cpp` の Main ページ行は id 201–208 = `Race`(button 201) / `Face`(202) / `Hair`(203) / `Eyes`(toggle 204) / `Age`(slider 205+206) / `Complexion`(slider 207+208)（`race_sex_panel.cpp:117-139`）。SkillsMenu のラベルは AV 名（`Strength..Luck` / `Armorer..Speechcraft`）で、**集合として重複 0 件**。加えて Main 行のラベルは `race_sex_menu.xml` のリテラル文字列、SkillsMenu のラベルは AV 名テーブル `0xB0A1A8`（コード）で、出所も別。→ Main ページ行集合と SkillsMenu 行集合は別物 `[確定(命令/リポジトリ)]`。"}
  - {target: 00565be0, status: hypothesis, text: "- **N3（同ページに属性と技能が混在しない）**: mode 0 は 21 回すべて `FUN_00565be0(2,i)`（技能）、mode 1 は 8 回すべて `FUN_00565be0(0,i)`（属性）。行 builder は共通でも、渡る AV 添字の範囲が排他（0x0C–0x20 vs 0x00–0x07）。→ 属性ページに技能行、技能ページに属性行は混ざらない `[確定(命令)]`。"}
  - {target: 00565be0, status: hypothesis, text: "- **N4（AV 添字の外挿なし）**: `FUN_00565be0` は `cmp eax,6; ja → 0`（戻り 0）、`FUN_00565cc0` は `cmp eax,0x27` / `0x48` の外で 0 を返す。よって mode 0/1 のループ上限（21 / 8）を超える呼びは発生せず、範囲外 AV 添字でラベルが別名に化ける経路は無い `[確定(命令)]`。"}
  - {target: 0xA6D758, status: hypothesis, text: "- **U-1（最重要・#224 の前提リスク）**: EXE は `chargen_skill_template`（`0xA6D758`）を引くが、出荷 `skills_menu.xml`（md5 `20339e75b1994a0c94ed08d217d65df5`）は `skills_template` しか定義しない。`0x585410` は名前の完全一致（`strcmp 0x98262d`）で探すため、**この EXE + この XML の組合せでは行 tile が実体化されず、属性/技能行が生成されない可能性が高い**（`0x5D62A4 je 0x5d6372` で 0 を返す）。実行時に別名登録があるか、EXE ビルドと XML の版差かは静的には判定できない。実機での SkillsMenu 表示確認、または別版 `Oblivion - Misc.bsa` の照合が必要。`[未確定]`"}
  - {target: 0xB385D8, status: hypothesis, text: "- **U-2**: mode 2 の 3 行ラベル `[0xB385D8]`/`[0xB385E0]`/`[0xB385E8]` の実値（`.data` 実行時充填。静的読出は非ポインタ値）。`[未確定]`"}
  - {target: 0xB38630, status: hypothesis, text: "- **U-3**: 見出し `user5` の文字列実値（`sMajorSkills` `0xB38630` / `sFavoredAttributes` `0xB38638` / `0xB38640`）。静的読出は非ポインタ値。`[未確定]`"}
  - {target: 0x1c, status: hypothesis, text: "- **U-4**: mode 3（星座）の行引数 `[node+0x1c]` / `[node+0xc]` の型と、`0xA2F7EC` の既定文字列。星座リスト `[0xB33A98]+0x8C` は BSS。`[未確定]`"}
  - {target: 0x416650, status: hypothesis, text: "- **U-5**: `0x416650`（AV 添字リストへの挿入）と `0x565be0` 第 3 引数 `0x5d56c0`（コールバック様）の正確な型。行順序は「挿入順 = AV 昇順」で一致するが、リストがソート挿入かは未確認。`[未確定]`"}
  - {target: 0x0C, status: hypothesis, text: "skills AV 0x0C..0x20 count = 21 ; attrs AV 0x00..0x07 count = 8"}
  - {target: 005d6390, status: hypothesis, text: "- 関数: builder `FUN_005d6390`（`0x5D6390`、mode 分岐 `0x5D653A`）、行 builder `FUN_005d6270`（`0x5D6270`）、AV 変換 `FUN_00565be0`（`0x565BE0`）+ jump table `0x565C30`、AV 名 getter `FUN_00565cc0`（`0x565CC0`）、テンプレート正引き `0x585410`（`strcmp 0x98262d`）、リスト挿入 `0x416650`、文字列設定 `0x4028d0`。"}
  - {target: 0xA6D758, status: hypothesis, text: "- データ/定数: `0xA6D758`（`chargen_skill_template`）、`0xA2F928`（double 1.0）、`0xA379B4`（float 2.0）、`0xA46C30`（float 3.0）、`0xB0A1A8`（AV 名テーブル 73 件）、`0xB12758`/`0xB12868`（AV info ポインタ配列 BSS）、`0xB385D8`/`0xB385E0`/`0xB385E8`/`0xB38630`/`0xB38638`/`0xB38640`（見出し GMST スロット）、`0xB333C4`（player）、`0xB33A98`（データハンドラルート、+0x8C = 星座リスト）。"}
値表: claims.tsv#37585-37724, targets.tsv

# v678 SkillsMenu（`0x408`）の行定義（R9 / 採番 v678 / 効くチケット: **#224**）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: `#224`（SkillsMenu + ClassMenu ウィザードの移植）。属性 8 行・技能 21 行の**種類・順序・ラベル id・rect**を EXE 命令から固定する。前提裁定 `tmp/re/v668_skillsmenu_scope.md` / `tmp/re/v661_attribute_skill_rows.md`。
- 来歴:
  - `[capstone]` = capstone 5.0.7（`uv run --with capstone python`）による PE 線形逆アセンブル＋dword テーブル読出。probe `D:\re\v678_probe.py` / `v678_probe2.py` / `v678_probe3.py`（全 EXIT=0）、出力 `D:\re\out\v678_probe{,2,3}.txt`。本稿の EXE アドレスはすべてこれ。
  - `[XML]` = BSA 抽出 `skills_menu.xml`。`D:\re\skills_menu.xml` と `tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml` は md5 `20339e75b1994a0c94ed08d217d65df5` で一致。
  - `[report]` = 既存 `docs/RE_EXE_REPORT.md`（§3.2 trait 名→ID、§46.1 AV 名テーブル）。
  - `[Ghidra:不可]` = 本セッションで GhidraMCP は未使用。**Ghidra 由来の根拠は 0 件**、全根拠 capstone。
  - `%TEMP%` に成果物なし（probe・出力とも `D:\re\`）。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算（§事実 8）。

---

## 事実

### 0. 骨子

- 行は builder `FUN_005d6390`（`0x5D6390`）が生成し、**mode（第 2 引数 → `[obj+0x3C]`）で行集合を丸ごと切り替える**: mode 0 = 技能 21、mode 1 = 属性 8、mode 2 = 固定 3、mode 3 = 星座リスト。
- 各モードは**同一の行 builder `FUN_005d6270`（`0x5D6270`）を行数回呼ぶ**。行のラベルは引数で渡り、値は `FUN_00565cc0(avIdx)`（AV 名 getter）が返す AV 名（AV 名テーブル `0xB0A1A8`）。
- 行 widget は**単一テンプレート `chargen_skill_template`**（EXE）から作る選択行 `rect`（list item、`target=true`）。属性行と技能行で widget 種類は同一。
- 属性ページと技能ページは**別モード = 別ページ**で、1 ページに混在しない。**ページ送りは ClassMenu ウィザードの step**（呼出側）で、SkillsMenu 内にタブは無い。リスト内は縦スクロール（同時表示 10 行）のみ。

### 1. 行生成ループ（builder `FUN_005d6390`）`[確定(命令)]`

mode 分岐 `0x5D653A jne 0x5d6646`（mode≠0 で `0x5D6646` へ）。mode 保存は `0x5D652E mov [esi+0x40],arg1`（context）/ `0x5D6537 mov [esi+0x3c],eax`（mode）。

| mode | 行数 | ループ命令（原文） | 行あたりの引数 | 見出し trait |
|---|---|---|---|---|
| 0（技能） | 21 | `0x5D6590`〜`0x5D65B0`（`0x5D65AD cmp edi,0x15` / `jl`） | `arg1=` AV 名 / `arg2=` AV 添字 | `0xFB3`(user5) ← `[0xB38630]`(sMajorSkills) |
| 1（属性） | 8 | `0x5D6693`〜`0x5D66C7`（`0x5D66C4 cmp ebp,8` / `jl`） | `arg1=` AV 名 / `arg2=` AV 添字 | `0xFB3`(user5) ← `[0xB38638]`(sFavoredAttributes) |
| 2（特化） | 3 | `0x5D6746`/`0x5D6756`/`0x5D6765`（固定 3 回） | `arg1=` `[0xB385D8]/[0xB385E0]/[0xB385E8]` | `0xFB3`(user5) ← `[0xB38640]` |
| 3（星座） | n（リスト） | `0x5D67D0`〜`0x5D680A`（`[0xB33A98]+0x8C` の BSSimpleList） | `arg1=[node+0x1c]`（0 なら `0xA2F7EC`）/ `arg2=[node+0xc]` | — |

mode 0（技能）の行構築（`0x5D6585`〜`0x5D65DA`）:

```
005D658D  xor edi,edi                  ; i = 0
005D6590  push 0x5d56c0
005D6595  push edi
005D6596  push 2                       ; kind = 2（技能）
005D6598  call 0x565be0                ; eax = AV 添字（0x0C+i）
005D659D  add esp,8
005D65A0  push eax
005D65A1  lea ecx,[esp+0x20]           ; リスト（AV 添字を格納）
005D65A5  call 0x416650
005D65AA  add edi,1
005D65AD  cmp edi,0x15                 ; 0x15 = 21
005D65B0  jl 0x5d6590
005D65B2  lea ebx,[esp+0x18]           ; リスト先頭
005D65B6  mov edi,[ebx]                ; edi = AV 添字（0x0C..0x20）
005D65B8  push edi
005D65B9  push edi
005D65BA  call 0x565cc0                ; eax = AV 名（edi の名前）
005D65BF  add esp,4
005D65C2  push eax                     ; arg1 = AV 名
005D65C3  mov ecx,esi
005D65C5  call 0x5d6270                ; arg2 = edi = AV 添字
```

mode 1（属性）の行構築（`0x5D6693`〜`0x5D66C7`）:

```
005D6693  xor ebx,ebx
005D6695  xor ebp,ebp                  ; i = 0
005D6697  push ebp
005D6698  push 0                       ; kind = 0（属性）
005D669A  call 0x565be0                ; eax = AV 添字（= i、0..7）
005D669F  mov edi,eax
005D66A1  add esp,8
005D66A4  push edi
005D66A5  push edi
005D66A6  call 0x565cc0                ; eax = AV 名
005D66AB  add esp,4
005D66AE  push eax                     ; arg1 = AV 名
005D66AF  mov ecx,esi
005D66B1  call 0x5d6270                ; arg2 = edi = AV 添字
005D66C1  add ebp,1
005D66C4  cmp ebp,8
005D66C7  jl 0x5d6697
```

### 2. AV 添字変換 `FUN_00565be0(kind, index)` `[確定(命令)]`

`0x565BE0 mov eax,[esp+4]; cmp eax,6; ja 0x565c2c; jmp [eax*4+0x565c30]`。jump table `0x565C30` の実読値:

| kind | 実読アドレス | 命令 | AV 添字 | 範囲 |
|---|---|---|---|---|
| 0 | `0x565BF0` | `movsx eax,byte[esp+8]` | `index + 0x00` | 0x00–0x07（8 属性） |
| 1 | `0x565BF6` | `add eax,8` | `index + 0x08` | Health/Magicka/Fatigue/Encumbrance |
| **2** | `0x565BFF` | `add eax,0x0c` | `index + 0x0C` | **0x0C–0x20（21 技能）** |
| 3 | `0x565C08` | `add eax,0x21` | `index + 0x21` | 特殊値 |
| 4 | `0x565C11` | `add eax,0x25` | `index + 0x25` | 特殊値 |
| 5 | `0x565C1A` | `add eax,0x28` | `index + 0x28` | 特殊値 |
| 6 | `0x565C23` | `add eax,0x2a` | `index + 0x2A` | 特殊値 |
| >6 | `0x565C2C` | `xor eax,eax` | 0 | 範囲外 |

→ **属性 = AV `0x00`..`0x07`**、**技能 = AV `0x0C`..`0x20`**（`0x20-0x0C+1 = 21`、python 検算 §8）。v661 §4 の jump table offset `{0x00,0x08,0x0C,0x21,0x25,0x28,0x2A}` と一致。

### 3. AV 名 getter `FUN_00565cc0(avIdx)` `[確定(命令)]`

```
00565CC0  mov eax,[esp+4]
00565CC4  cmp eax,0x27
00565CC7  ja 0x565cd7
00565CC9  mov eax,[eax*4+0xb12758]     ; AV info ポインタ配列（statID 0..0x27）
00565CD0  test eax,eax / je
00565CD4  mov eax,[eax]                ; *(AVinfo) = 名前 char*
00565CD6  ret
00565CD7  cmp eax,0x48 / jge / mov eax,[eax*4+0xb12868]   ; statID 0x28..0x47
```

- `0xB12758` / `0xB12868` は実読で `0xB3A034..` を指す `.data` スロット列（BSS 相当、実行時充填）→ **名前ポインタは静的には読めない**。名前実体は AV 名テーブル `0xB0A1A8`（下記 §5）を使う。

### 4. 行 builder `FUN_005d6270(this=ecx, arg1=ラベル名, arg2=AV 添字)` `[確定(命令)]`

`ret 8`（2 引数）。trait 書込の実読:

| 命令 | trait | トークン（§3.2） | 値 |
|---|---|---|---|
| `0x5D62AD push 0xfd0` + `0x5D62D8 push 0xfaa` | `0xFAA` | `listindex` | `menu.child_count − 1`（= 行 index） |
| `0x5D62EA push 0xfae` | `0xFAE` | `user0` | 行 index（同上） |
| `0x5D6338 push ebx` + `0x5D6339 push 0xfaf` | `0xFAF` | `user1` | **ラベル名（原文字列）** |
| `0x5D6328 lea ecx,[esi+8]` + `0x5D6333 call 0x4028d0` | tile+8 | （tile 名） | ラベル名を**空白→`_` 変換**（`0x5D6307 cmp cl,0x20` / `0x5D630E mov byte,0x5f`） |
| `0x5D6352 push 0xfb0` | `0xFB0` | `user2` | **AV 添字**（arg2） |
| `0x5D6362 push 0xfb1` | `0xFB1` | `user3` | `1.0`（selected） |

- 定数: `0xA2F928` = double `1.0`（`fsub qword` で child_count−1）、`0xA379B4` = float `2.0`、`0xA46C30` = float `3.0`。
- **メニュー側 trait**（builder、ecx=menu）: `0xFB1`(user3)=mode（0.0/1.0/2.0/3.0 → XML `<user3>` の "mode of menu" と一致）、`0xFB2`(user4)=`1.0`、`0xFB3`(user5)=見出し GMST、`0xFB6`(user8)=`2.0`/`1.0`（from class）。
- **v661 §5 の trait↔userN 割当は誤り**: v661 は `0xFAF`=user3 / `0xFB0`=user4 / `0xFB1`=user5 としたが、正しい対応は `[report §3.2]` = `0xFAE..0xFC7` が `user0..user25`、すなわち `0xFAF`=**user1**、`0xFB0`=**user2**、`0xFB1`=**user3**。また `0xFAA` は userN ではなく **listindex**。XML の `skills_template_name` は `parent().user1`、`skills_selected` は `parent().user3`、テンプレート注記は `user0`=list position index / `user2`=ActorValue `[XML]` を満たすのはこの割当のみ（知り方: 命令の `push imm` と §3.2 の trait 名→ID 表の突合）。

### 5. 行 index → 種類 → ラベル id（AV 添字）→ ラベル名 の全対応 `[確定(命令)]`

ラベル名は AV 名テーブル `0xB0A1A8`（`[report §46.1]`、`§3.2`）を probe2 で実読した値。AV 添字 = 行 builder の `user2`（`0xFB0`）。

**mode 0 = 技能（21 行、`0x5D6590` ループ）**

| 行 index | 種類 | ラベル id（AV） | ラベル名（`0xB0A1A8[AV]`） |
|---:|---|---:|---|
| 0 | 技能 | 0x0C | Armorer |
| 1 | 技能 | 0x0D | Athletics |
| 2 | 技能 | 0x0E | Blade |
| 3 | 技能 | 0x0F | Block |
| 4 | 技能 | 0x10 | Blunt |
| 5 | 技能 | 0x11 | HandToHand |
| 6 | 技能 | 0x12 | HeavyArmor |
| 7 | 技能 | 0x13 | Alchemy |
| 8 | 技能 | 0x14 | Alteration |
| 9 | 技能 | 0x15 | Conjuration |
| 10 | 技能 | 0x16 | Destruction |
| 11 | 技能 | 0x17 | Illusion |
| 12 | 技能 | 0x18 | Mysticism |
| 13 | 技能 | 0x19 | Restoration |
| 14 | 技能 | 0x1A | Acrobatics |
| 15 | 技能 | 0x1B | LightArmor |
| 16 | 技能 | 0x1C | Marksman |
| 17 | 技能 | 0x1D | Mercantile |
| 18 | 技能 | 0x1E | Security |
| 19 | 技能 | 0x1F | Sneak |
| 20 | 技能 | 0x20 | Speechcraft |

**mode 1 = 属性（8 行、`0x5D6697` ループ）**

| 行 index | 種類 | ラベル id（AV） | ラベル名（`0xB0A1A8[AV]`） |
|---:|---|---:|---|
| 0 | 属性 | 0x00 | Strength |
| 1 | 属性 | 0x01 | Intelligence |
| 2 | 属性 | 0x02 | Willpower |
| 3 | 属性 | 0x03 | Agility |
| 4 | 属性 | 0x04 | Speed |
| 5 | 属性 | 0x05 | Endurance |
| 6 | 属性 | 0x06 | Personality |
| 7 | 属性 | 0x07 | Luck |

- 順序は `0x565BE0(kind,i)` の昇順（技能 = `0x0C+i`、属性 = `i`）。知り方: ループ命令（`edi<0x15` / `ebp<8`）と jump table 実読。
- **注意（port との差）**: エンジン名は空白なし（`HandToHand` / `HeavyArmor` / `LightArmor`）。port `ui_character_creation.h` の `SKILL_NAMES` は表示用に `Hand-to-Hand` / `Heavy Armor` / `Light Armor` と空白入り。AV 添字順（0xC 起点）は一致。

### 6. 行の rect（widget = 選択行 `rect`）`[確定(命令)+XML]`

`[XML]` テンプレート `skills_template`（EXE が引く名前は `chargen_skill_template`、§9）。行は **`rect`（list item）**で、button / toggle / slider ではない:

| 項目 | 値 |
|---|---|
| 親 | `<template name="skills_template">` → inner `<rect name="skills_template">` |
| id | `99` |
| target | `true`（フォーカス可 / 選択行） |
| repeatvertical | `true`（縦リピート） |
| locus / clips | `true` / `true` |
| width | `parent().width`（= `skills_list_window` の 270） |
| height | `55` |
| x | `0` |
| y | `me().listindex * 55` |
| 入力 | `xdefault true` / `xlist xitem` / `xup prev` / `xdown next` |
| user0/1/2/3 | list position index / name / ActorValue / selected |

行の子（`[XML]`）: `skills_template_name`（text、`string = parent().user1`、x=10、`y = (parent.height − me.height)/2`、wrapwidth = parent.width − 10）、`skills_selected`（image `Menus\Inventory\inv_equiped_marker_1.dds`、`visible = parent().user3`）、`skills_mouseover_marker` / `_2`（`Menus\dialog\dialog_selection_full.dds` / `dialog\dialog_selection_cut.dds`）。

→ 行の**単一 rect**が、ラベル（text）＋選択マーカー＋マウスオーバーマーカーを持つ。属性/技能で widget 構成は同一。

### 7. 見出し（属性/技能の区切りとページ見出し）`[確定(命令)]`

- SkillsMenu の見出しは**リスト行ではなくメニュー trait `user5`（`0xFB3`）**に入る。`[XML]` では `skills_information_text` が `SkillsMenu.user5` を表示する。
- builder が mode ごとに設定する文字列（`0x5D655E` / `0x5D666C` / `0x5D6730` の `push 0xfb3; call 0x58ced0`）:

| mode | 見出し GMST スロット | 実値 |
|---|---|---|
| 0（技能） | `0xB38630`（= `sMajorSkills` 登録スロット） | `[未確定]`（実行時充填、§未確定 U-3） |
| 1（属性） | `0xB38638`（= `sFavoredAttributes`） | `[未確定]` |
| 2（特化） | `0xB38640` | `[未確定]` |

- **属性と技能の区切り = mode の切替**（`[obj+0x3C]`）。1 ページ内に属性行と技能行は**混在しない**（mode は排他）。リスト内に区切り行・見出し行は持たない（テンプレートは 1 種のみ）。
- `[obj+0x44]` は mode 0 で `7`（`0x5D656A mov [esi+0x44],7`）、mode 1 で `2`（`0x5D6678 mov [esi+0x44],2`）= 選択必須数（major skills 7 / favored attributes 2）。区切りではなくカウント。

### 8. ページ送りと境界（スクロール）`[確定(命令)+XML]`

- **ページ = ClassMenu ウィザードの step**（呼出側が mode を切替）。`[capstone]`/`[v661 §6]`: step 1→mode 2、step 2→mode 1、step 3→mode 0（`FUN_005976b0` `0x5976B0`）。SkillsMenu 自身にタブは無い。
- **リスト内は縦スクロール**（`[XML]` `skills_list_scroll_bar`）: 同時表示 `user8 = 10`、1 行の高さ `55`、窓 `skills_list_window.height = 550`。

| 値 | 計算（python 検算 §8） | 結果 |
|---|---|---|
| 同時表示行数 | `550 / 55` | 10 |
| 技能の最大スクロール | `21 − 10` | 11 |
| 属性の最大スクロール | `8 − 10 = −2` → clamp | 0（全 8 行が同時表示） |
| スクロール `s` の可視行 | `s ≤ i ≤ s+9` | 10 行 |
| 最終スクロールの可視行 | `11..20` | 技能末尾 10 行 |
| 行 `i` の y | `i × 55` | `i=20` で 1100 |

- `[XML]`: スクロールバー `user2 = skills_list_pane.childcount − user8`（最大値）、`user3 = 1`（矢印ステップ）、`user4 = 10`（バー ステップ）。テンプレートの `xscroll = listindex − floor(user8/2) + 1`（= `i − 4`）。
- 境界: 行数は mode で固定（21 / 8 / 3 / リスト）。タブ分割は無い。

### 9. 行テンプレート名の不一致（v668 U-1 の追認・追加証拠）`[確定(命令)+データ]`

- 行 builder は `0x5D6295 push 0xA6D758; call 0x585410`。`0xA6D758` の文字列は実読で **`chargen_skill_template`**。
- `0x585410` は `[ecx+8]` のテンプレート列を `strcmp`（`0x98262d`）で正引き + 実体化する関数（`0x585462 call 0x98262d` / `0x585490 push 0x14; call 0x401f00` で確保）。
- 出荷 `skills_menu.xml` のテンプレート名は **`skills_template`** のみ（`<template name="skills_template">`、L522）。EXE に `skills_template` は **0 件**、`chargen_skill_template` は 1 件。
- 他メニューは一致: `class_template`（EXE 1 / XML `class_menu.xml` L478）・`stat_skill_template`（EXE 1 / `stats_menu.xml` L3099）・`race_template_pane`（EXE 1）。→ **不一致は SkillsMenu の行テンプレートのみ**（陰性対照 N2）。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| 技能行のページ | mode 0（`[obj+0x3C]==0`）。**21 行**。ループ `0x5D6590`〜（`edi<0x15`） | `[capstone]` |
| 属性行のページ | mode 1（`[obj+0x3C]==1`）。**8 行**。ループ `0x5D6697`〜（`ebp<8`） | `[capstone]` |
| 行 index → ラベル id | 技能 `i → AV 0x0C+i`、属性 `i → AV i`（`FUN_00565be0` jump table `0x565C30`） | `[capstone]` |
| ラベル名 | `FUN_00565cc0(AV)` が返す AV 名。実体は `0xB0A1A8[AV]`（`§46.1`） | `[capstone/report]` |
| 行 widget 種類 | 単一テンプレート `chargen_skill_template` の `rect`（list item、`target=true`、選択行）。button/toggle/slider ではない | `[XML/capstone]` |
| 行の rect | height 55 / width 270 / y = listindex×55 / id 99 | `[XML]` |
| 行 trait | `user0`=行 index、`user1`=ラベル名、`user2`=AV 添字、`user3`=selected（1.0）、`0xFAA listindex`=行 index | `[capstone/report §3.2]` |
| 属性/技能の区切り | mode（ページ）で分離。1 ページに混在しない。リスト内に区切り行なし | `[capstone/XML]` |
| 見出し | メニュー trait `user5`（`0xFB3`）。mode 0 = `sMajorSkills`、mode 1 = `sFavoredAttributes`、mode 2 = `0xB38640` | `[capstone]` |
| ページ送り | 呼出側 ClassMenu ウィザードの step（mode 切替）。SkillsMenu 内にタブ無し | `[capstone/v661]` |
| リスト内送り | 縦スクロールのみ。同時表示 10 行。技能 max scroll 11、属性 0 | `[XML]` + python |
| 種類は 2 種か | 1 ページ 1 種（属性 or 技能）。widget は同一（rect） | `[capstone/XML]` |

---

## 陰性対照

- **N1（Main ページ #217 と重複しない）**: port `race_sex_panel.cpp` の Main ページ行は id 201–208 = `Race`(button 201) / `Face`(202) / `Hair`(203) / `Eyes`(toggle 204) / `Age`(slider 205+206) / `Complexion`(slider 207+208)（`race_sex_panel.cpp:117-139`）。SkillsMenu のラベルは AV 名（`Strength..Luck` / `Armorer..Speechcraft`）で、**集合として重複 0 件**。加えて Main 行のラベルは `race_sex_menu.xml` のリテラル文字列、SkillsMenu のラベルは AV 名テーブル `0xB0A1A8`（コード）で、出所も別。→ Main ページ行集合と SkillsMenu 行集合は別物 `[確定(命令/リポジトリ)]`。
- **N2（テンプレート名不一致が SkillsMenu 固有であること）**: EXE の `class_template` / `stat_skill_template` / `race_template_pane` は各 XML の `<template name=>` と一致（EXE 各 1 件）。`chargen_skill_template` は EXE 1 件に対し XML 0 件、`skills_template` は EXE 0 件。`chargen_class_template` / `chargen_race_template` / `chargen_levelup_template` は EXE 0 件。→ **一般的な接頭辞付与規則ではなく、SkillsMenu の行テンプレートだけが食い違う** `[確定(命令)+データ]`。
- **N3（同ページに属性と技能が混在しない）**: mode 0 は 21 回すべて `FUN_00565be0(2,i)`（技能）、mode 1 は 8 回すべて `FUN_00565be0(0,i)`（属性）。行 builder は共通でも、渡る AV 添字の範囲が排他（0x0C–0x20 vs 0x00–0x07）。→ 属性ページに技能行、技能ページに属性行は混ざらない `[確定(命令)]`。
- **N4（AV 添字の外挿なし）**: `FUN_00565be0` は `cmp eax,6; ja → 0`（戻り 0）、`FUN_00565cc0` は `cmp eax,0x27` / `0x48` の外で 0 を返す。よって mode 0/1 のループ上限（21 / 8）を超える呼びは発生せず、範囲外 AV 添字でラベルが別名に化ける経路は無い `[確定(命令)]`。

---

## 未確定

- **U-1（最重要・#224 の前提リスク）**: EXE は `chargen_skill_template`（`0xA6D758`）を引くが、出荷 `skills_menu.xml`（md5 `20339e75b1994a0c94ed08d217d65df5`）は `skills_template` しか定義しない。`0x585410` は名前の完全一致（`strcmp 0x98262d`）で探すため、**この EXE + この XML の組合せでは行 tile が実体化されず、属性/技能行が生成されない可能性が高い**（`0x5D62A4 je 0x5d6372` で 0 を返す）。実行時に別名登録があるか、EXE ビルドと XML の版差かは静的には判定できない。実機での SkillsMenu 表示確認、または別版 `Oblivion - Misc.bsa` の照合が必要。`[未確定]`
- **U-2**: mode 2 の 3 行ラベル `[0xB385D8]`/`[0xB385E0]`/`[0xB385E8]` の実値（`.data` 実行時充填。静的読出は非ポインタ値）。`[未確定]`
- **U-3**: 見出し `user5` の文字列実値（`sMajorSkills` `0xB38630` / `sFavoredAttributes` `0xB38638` / `0xB38640`）。静的読出は非ポインタ値。`[未確定]`
- **U-4**: mode 3（星座）の行引数 `[node+0x1c]` / `[node+0xc]` の型と、`0xA2F7EC` の既定文字列。星座リスト `[0xB33A98]+0x8C` は BSS。`[未確定]`
- **U-5**: `0x416650`（AV 添字リストへの挿入）と `0x565be0` 第 3 引数 `0x5d56c0`（コールバック様）の正確な型。行順序は「挿入順 = AV 昇順」で一致するが、リストがソート挿入かは未確認。`[未確定]`

### 検算（python）

```
window/row = 550/55 = 10.0 -> visible rows = 10
skills(mode0): n=21 max_scroll=11 (raw n-visible=11)
attributes(mode1): n=8 max_scroll=0 (raw n-visible=-2)
scroll=0 -> rows 0..9     scroll=11 -> rows 11..20
i=20 y=listindex*55=1100
skills AV 0x0C..0x20 count = 21 ; attrs AV 0x00..0x07 count = 8
```

---

## 参照（capstone 実読／XML／report）

- 関数: builder `FUN_005d6390`（`0x5D6390`、mode 分岐 `0x5D653A`）、行 builder `FUN_005d6270`（`0x5D6270`）、AV 変換 `FUN_00565be0`（`0x565BE0`）+ jump table `0x565C30`、AV 名 getter `FUN_00565cc0`（`0x565CC0`）、テンプレート正引き `0x585410`（`strcmp 0x98262d`）、リスト挿入 `0x416650`、文字列設定 `0x4028d0`。
- データ/定数: `0xA6D758`（`chargen_skill_template`）、`0xA2F928`（double 1.0）、`0xA379B4`（float 2.0）、`0xA46C30`（float 3.0）、`0xB0A1A8`（AV 名テーブル 73 件）、`0xB12758`/`0xB12868`（AV info ポインタ配列 BSS）、`0xB385D8`/`0xB385E0`/`0xB385E8`/`0xB38630`/`0xB38638`/`0xB38640`（見出し GMST スロット）、`0xB333C4`（player）、`0xB33A98`（データハンドラルート、+0x8C = 星座リスト）。
- probe/出力: `D:\re\v678_probe.py`→`out\v678_probe.txt`、`v678_probe2.py`→`out\v678_probe2.txt`、`v678_probe3.py`→`out\v678_probe3.txt`。
- XML: `D:\re\skills_menu.xml` = `tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml`（md5 `20339e75b1994a0c94ed08d217d65df5`）。
- report: `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）/ §46.1（AV 名テーブル）。
- 既存裁定: `tmp/re/v668_skillsmenu_scope.md`、`tmp/re/v661_attribute_skill_rows.md`。
- port: `app/src/main/cpp/ui/race_sex_panel.cpp:117-139`（Main 行 id 201–208）、`app/src/main/cpp/ui/ui_character_creation.h:105-122`（`ATTRIBUTE_NAMES[8]` / `SKILL_NAMES[21]`）。

### 効くチケット

- **#224**（SkillsMenu + ClassMenu ウィザードの移植 / `#RE` `#UI` `#chargen` `#spec`）: 本稿は mode 0/1 の行 index・AV 添字・ラベル・rect・スクロール境界を与える。実装時は U-1（テンプレート名不一致）の解決を先行させること。
- 前提: `#217`（RaceSex 行集合、close 済）+ `v668`。`#217 C` は本チケットへ分離済。
