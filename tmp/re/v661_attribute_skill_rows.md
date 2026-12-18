id: v661
title: v661 裁定書 — chargen の属性行・技能行の所有者（#217 C / R2）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。
status: confirmed
kind: 裁定
targets: 0x408, 0x40C, 0x5D6390, 0x565BE0, 0x565CC0, 0xA69718, 0x3EB, 0x406, 0x5D6270, 0x5DC630, 0xA6973C, 0xA6D758
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-02
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、image base `0x400000`）。"}
  - {target: 0x40C, status: hypothesis, text: "**属性行（8）と技能行（21）は、port が実装している RaceSex メニュー（`race_sex_menu.xml`、menu id `0x40C`）には存在しない**。両者は **別の chargen メニュー `SkillsMenu`（menu id `0x408`、`Data\\Menus\\CharGen\\skills_menu.xml`）** の別モードページに分かれて構築される `[確定(命令)]`。"}
  - {target: 0x40C, status: hypothesis, text: "### 1. RaceSex メニュー（0x40C）に属性/技能行は無い `[確定(命令)(negative)]`"}
  - {target: 005ca010, status: hypothesis, text: "- builder `FUN_005ca010` は `Data\\Menus\\CharGen\\race_sex_menu.xml`（`0xA6973C`）を読み、21 pane（`0x5C4340` を 21 回）を生成する。pane 名は `Main/Race/Hair/Face/Shape/Tone/GeneralFace/Brow/Cheeks/Chin/Eyes/Forehead/Jaw/Mouth/Nose/GeneralSkin/Beard/EyesTex/Eyebrows/MouthLips/NoseTex`（`tmp/re/v627` / `v634`）。"}
  - {target: 0x408, status: hypothesis, text: "### 2. 所有者 = `SkillsMenu`（menu id `0x408`）`[確定(命令)]`"}
  - {target: 005d6390, status: hypothesis, text: "- builder `FUN_005d6390`（`0x5D6390`）:"}
  - {target: 0x5D6397, status: hypothesis, text: "- `0x5D6397 push 0x408; call 0x589B70`（既存 menu 取得）。"}
  - {target: 0x5D63CD, status: hypothesis, text: "- `0x5D63CD push 0xA69718; call 0x590420`（`this+0x68` 経由）→ **`Data\\Menus\\CharGen\\skills_menu.xml`**（`0xA69718`）。"}
  - {target: 0x5D63FB, status: hypothesis, text: "- `0x5D63FB cmp eax, 0x408`（`vt[0x34]()` の型検証）。"}
  - {target: 0x5D6453, status: hypothesis, text: "- `0x5D6453` 失敗時は `push 0xA6D770` = `\"Attribute Menu Creation Failed...\"`。"}
  - {target: 0xA6D758, status: hypothesis, text: "- 行テンプレート = **`chargen_skill_template`**（`0xA6D758`）。`0x5D6295 push 0xA6D758; call 0x585410`（テンプレート名引き）は行 builder `FUN_005d6270` の中。"}
  - {target: 0x406, status: hypothesis, text: "- メニュー ID の正典（`tmp/re/s58_chargen.md` §1.3 `[s58]` と一致）: `ClassMenu=0x406`, `SkillsMenu=0x408`, `RaceSexMenu=0x40C`, `TextEditMenu=0x41B`, `LevelUpMenu=0x403`。`0x58A621` で `&SkillsMenu;`（`0xA6A758`）が登録される。"}
  - {target: 0x3C, status: hypothesis, text: "builder は arg2（= mode）を `[obj+0x3C]` に保存（`0x5D652A`/`0x5D6537`）し、mode で分岐する。"}
  - {target: 0x44, status: hypothesis, text: "| mode | 行数 | ループ命令 | 見出し | `[obj+0x44]` |"}
  - {target: 0x5D6590, status: hypothesis, text: "| **0** | **21（技能）** | `0x5D6590`〜`0x5D65B0`（`edi<0x15`） | `sMajorSkills` `0xB38630` | 7（`0x5D656A`） |"}
  - {target: 0x5D6697, status: hypothesis, text: "| **1** | **8（属性）** | `0x5D6697`〜`0x5D66C7`（`ebp<8`） | `sFavoredAttributes` `0xB38638` | 2（`0x5D6678`） |"}
  - {target: 0x5D6746, status: hypothesis, text: "| 2 | 3 | `0x5D6746`/`0x5D6756`/`0x5D6765` | `0xB38640` | — |"}
  - {target: 0x5D67D0, status: hypothesis, text: "| 3 | 星座リスト | `0x5D67D0`〜`0x5D680A`（`[0xB33A98]+0x8C` の BSSimpleList 走査） | — | — |"}
  - {target: 0x5D6598, status: hypothesis, text: "- mode 0 の各行: `0x5D6598 call 0x565BE0(2, i)`（i=0..20）→ AV 添字 `0xC..0x20`。名前は `0x5D65BA call 0x565CC0(avID)`。行生成は `0x5D65C5 call 0x5D6270`。"}
  - {target: 0x5D669A, status: hypothesis, text: "- mode 1 の各行: `0x5D669A call 0x565BE0(0, i)`（i=0..7）→ AV 添字 `0..7`。名前は `0x5D66A6 call 0x565CC0(avID)`。行生成は `0x5D66B1 call 0x5D6270`。"}
  - {target: 0x408, status: hypothesis, text: "- → **属性行と技能行は同一メニュー（0x408）の別モードページ**であり、1 ページに混在しない。"}
  - {target: 00565be0, status: hypothesis, text: "`FUN_00565be0(kind, index)`（`0x565BE0`）は jump table（`0x565C30`）で AV 添字へ変換する。オフセットは kind 0..6 = `{0x00, 0x08, 0x0C, 0x21, 0x25, 0x28, 0x2A}`（`0x565BF0`〜`0x565C2B`）。"}
  - {target: 0x00, status: hypothesis, text: "| **0** | `0x00`–`0x07` | **8 属性**（Strength..Luck） | **8** |"}
  - {target: 0x08, status: hypothesis, text: "| 1 | `0x08`–`0x0B` | 派生値（Health/Magicka/Fatigue/Encumbrance） | 4 |"}
  - {target: 0x0C, status: hypothesis, text: "| **2** | `0x0C`–`0x20` | **21 技能** | **21** |"}
  - {target: 0x21, status: hypothesis, text: "| 3..6 | `0x21`– | その他 AV 群 | — |"}
  - {target: 00565c50, status: hypothesis, text: "- 逆変換 `FUN_00565c50(kind, avIdx)`（`0x565C98`）も同型（`tmp/re/s58_chargen.md` §0.1 `[s58]`）。"}
  - {target: 0xC, status: hypothesis, text: "- → **属性 = AV 0..7 の 8 件、技能 = AV 0xC..0x20 の 21 件** `[確定(命令)]`。mode 1 のループ上限 8、mode 0 のループ上限 `0x15`(21) と一致。"}
  - {target: 005d6270, status: hypothesis, text: "`FUN_005d6270`（`0x5D6270`）は `chargen_skill_template` から 1 行 tile を生成し、次を書く:"}
  - {target: 0xFAE, status: hypothesis, text: "| `0xFAE`(user0) | 行 index | `0x5D62EA` |"}
  - {target: 0xFAA, status: hypothesis, text: "| `0xFAA`(user2) | 行数−1 | `0x5D62D8` |"}
  - {target: 0xFAF, status: hypothesis, text: "| `0xFAF`(user3) | ラベル文字列（**空白→`_` 変換**） | `0x5D6339`（`0x5D6307 cmp cl,0x20` / `0x5D630E mov byte,0x5F`） |"}
  - {target: 0xFB0, status: hypothesis, text: "| `0xFB0`(user4) | index | `0x5D6352` |"}
  - {target: 0xFB1, status: hypothesis, text: "| `0xFB1`(user5) | `1.0` | `0x5D635C` |"}
  - {target: 0xFF0, status: hypothesis, text: "- **行の widget 種類**は単一テンプレート `chargen_skill_template` で決まる。行は index（user0）と選択状態（`0xFF0`＝選択フラグ、`0x5D6616`）を持ち、クリックで選択する行。**button 相当の選択行** `[部分確定]`（XML 未抽出のため toggle/slider でないことまでは確定できない → §未確定 U-3）。"}
  - {target: 005976b0, status: hypothesis, text: "- ウィザード: `FUN_005976b0`（ClassMenu ハンドラ、`0x5976B0`）が `this[0x16]`（step）で分岐（`tmp/re/s58_chargen.md` §1.2 `[s58]`、capstone で同一）:"}
  - {target: 0x5D6390, status: hypothesis, text: "- step 1 → `0x5D6390(this[0x14], 2)`"}
  - {target: 0x5D6390, status: hypothesis, text: "- step 2 → `0x5D6390(this[0x13], 1)`（属性 8 行）"}
  - {target: 0x5D6390, status: hypothesis, text: "- step 3 → `0x5D6390(this[0x12], 0)`（技能 21 行）"}
  - {target: 0x41B, status: hypothesis, text: "- step 4 → TextEditMenu(0x41B)（クラス名入力）"}
  - {target: 0x579C10, status: hypothesis, text: "- step 5 → 確認ダイアログ（`0x579C10`）"}
  - {target: 0x57A9B0, status: hypothesis, text: "- ラッパ: `0x57A9B0`（SkillsMenu 0x408）→ `0x5D6390(0, 3)`（星座ピッカー）。`0x57AA20`（ClassMenu 0x406）。"}
  - {target: 0x408, status: hypothesis, text: "| **SkillsMenu** | **0x408** | `Data\\Menus\\CharGen\\skills_menu.xml` (`0xA69718`) | `FUN_005d6390` | 技能 21 / 属性 8 / 3 / 星座 |"}
  - {target: 0x406, status: hypothesis, text: "| ClassMenu | 0x406 | `Data\\Menus\\Chargen\\class_menu.xml` (`0xA6B53C`) | `FUN_005973f0` (`0x597579`) | クラス一覧 + 詳細（特化 + 属性 2 + 技能 7） |"}
  - {target: 0x3EB, status: hypothesis, text: "| StatsMenu | 0x3EB | `Data\\Menus\\Main\\stats_menu.xml` (`0xA6DBD4`) | `FUN_005dcb70` (`0x5DCBA9`) | 5 タブ（`stat_p1..p5`）／`0x5DC630` が技能 21 行 |"}
  - {target: 0x40C, status: hypothesis, text: "| RaceSexMenu | 0x40C | `Data\\Menus\\CharGen\\race_sex_menu.xml` (`0xA6973C`) | `FUN_005ca010` | 顔モーフ（属性/技能行なし） |"}
  - {target: 00596cf0, status: hypothesis, text: "- ClassMenu の詳細行: `FUN_00596cf0`（`0x596CF0`）が `ebx<7`（`0x596D58`）で **7 技能行**（trait `0xFB9..0xFBF`）を、`0x596D71`（`0xFB6`/`0xFC0`）と `0x596DB3`（`0xFB7`/`0xFC1`）で**特化＋属性 2**を設定する。→ **同一ページに「属性でも技能でもない行」（特化）が同居**する。"}
  - {target: 0x5DCBDC, status: hypothesis, text: "- StatsMenu: `0x5DCBDC cmp eax,0x3EB`（型検証）。`0x5DC630`（`0x5DCC08 call`）が `esi<0x15`（`0x5DC6B9`）で **技能 21 行**を構築。`stat_p2` = 8 属性（`tmp/re/v364_stats_credits_supply_ruling.md` `[s58/既裁定]`）。"}
  - {target: 0xB12758, status: hypothesis, text: "- AV 名は**実行時テーブル** `0xB12758`（statID 0..0x27）/ `0xB12868`（statID 0x28..0x47）から `FUN_00565cc0`（`0x565CC0`）が読む。両テーブルは `.data` の BSS（ファイル実体なし）で、**静的には名前を読めない** `[確定(命令)]`。"}
  - {target: 0xA51EA8, status: hypothesis, text: "- EXE には 8 属性 + 21 技能の名前文字列が存在する（属性ブロック `0xA51EA8..0xA51EF4`: `Luck/Personality/Endurance/Speed/Agility/Willpower/Intelligence/Strength`、技能 `0xA51E00..0xA51E7C` ほか）。ただし 1 ブロックに 21 技能が揃わず、**statID→名前の並びは静的には確定できない** `[未確定]`。"}
  - {target: 0xC, status: hypothesis, text: "- 正典の AV 並び（属性 0=Strength..7=Luck、技能 0xC=Armorer..0x20=Speechcraft）は `tmp/re/s58_chargen.md` §0.1 の AV 空間と整合するが、**順序の実データ裏取りは未実施** `[部分確定]`。"}
  - {target: 0x408, status: hypothesis, text: "| 属性行・技能行の所有者 | **`SkillsMenu`（menu id `0x408`、`Data\\Menus\\CharGen\\skills_menu.xml`）**。port の RaceSex メニュー（0x40C）ではない |"}
  - {target: 0x3C, status: hypothesis, text: "| 属性行のページ | **mode 1**（`[obj+0x3C]==1`）。8 行。見出し `sFavoredAttributes` |"}
  - {target: 0x3C, status: hypothesis, text: "| 技能行のページ | **mode 0**（`[obj+0x3C]==0`）。21 行。見出し `sMajorSkills` |"}
  - {target: 0xC, status: hypothesis, text: "| 0（技能） | 0..20 | 技能 | `0xC..0x20`（= 12..32） |"}
  - {target: 0xB385D8, status: hypothesis, text: "| 2 | 0..2 | 特化/その他 | `0xB385D8`/`0xE0`/`0xE8` の GameSetting |"}
  - {target: 0xB33A98, status: hypothesis, text: "| 3 | 0..n | 星座 | `[0xB33A98]+0x8C` の birthsign リスト |"}
  - {target: 0x565BE0, status: hypothesis, text: "- 行 index は `0x565BE0(kind, i)` の昇順。属性 8 件・技能 21 件 `[確定(命令)]`。"}
  - {target: 0xFF0, status: hypothesis, text: "- 全行が単一テンプレート **`chargen_skill_template`** から生成される選択行（index と選択フラグ `0xFF0` を持つ）。**button 相当** `[部分確定]`（toggle/slider ではない。XML 未抽出のため確定は button 相当まで → §未確定 U-3）。"}
  - {target: 0xB385D8, status: hypothesis, text: "- **A. 同ページに属性でも技能でもない行（分類が混ざっていないこと）**: SkillsMenu は mode ごとに**行種が均一**（mode 0=技能のみ 21、mode 1=属性のみ 8、mode 2=`0xB385D8/E0/E8` の 3 行、mode 3=星座）。→ 属性ページ・技能ページに非属性/非技能行は混ざらない `[確定(命令)]`。混在する例は別メニュー ClassMenu の詳細（`FUN_00596cf0` が 7 技能 + 特化 + 属性 2 を同一ページに構築、`0x596D04` ループ）で、SkillsMenu の属性/技能行とは別物。"}
  - {target: 0x565CC0, status: hypothesis, text: "- **B. Hair ページの行集合と重複しないこと**: RaceSex Hair ページ（`tmp/re/v610` §1.2）の行 = `Style`(toggle) / `Hair Color`(toggle) / `Red` / `Green` / `Blue` / `Length`(slider) の 6 行。SkillsMenu の行は属性名・技能名（`0x565CC0(avID)` が返す文字列）で、**集合として重複 0 件** `[確定(命令)]`。RaceSex 側 builder（`FUN_005ca010`）は属性/技能名グローバルを参照しない（§1）ので、両者は別名前空間。"}
  - {target: 0xB385D8, status: hypothesis, text: "- **U-1**: mode 2 の 3 行ラベル（GameSetting `0xB385D8`/`0xB385E0`/`0xB385E8`）の実値。実行時初期化でファイルからは読めない（`0xB38640` の見出しも同様）。"}
  - {target: 0xB12758, status: hypothesis, text: "- **U-2**: statID→AV 名の並び。実行時テーブル `0xB12758`/`0xB12868` が BSS のため静的取得不能。正典順序は `[s58]` §0.1 の AV 空間と整合するが実データ裏取りは未実施。"}
  - {target: 0x590, status: hypothesis, text: "- **U-4**: mode 3（星座ピッカー）の完全レイアウトと、星座選択の保存（`[player+0x590]`）以降の付与経路（`tmp/re/s58_chargen.md` W5.5-1 が未確定のまま）。"}
  - {target: 0x3EB, status: hypothesis, text: "- **U-5**: StatsMenu（0x3EB）の `stat_p2`（8 属性）行の構築命令。本裁定は `0x5DC630` の技能 21 行までを確認（属性行は `tmp/re/v364` の `[s58/既裁定]` 依存）。"}
  - {target: 0xA69718, status: hypothesis, text: "- データ/文字列: `0xA69718`（`Data\\Menus\\CharGen\\skills_menu.xml`）, `0xA6D758`（`chargen_skill_template`）, `0xA6D770`（`Attribute Menu Creation Failed...`）, `0xA6B53C`（`class_menu.xml`）, `0xA6DBD4`（`stats_menu.xml`）, `0xA6973C`（`race_sex_menu.xml`）, `0xB38630`/`0xB38638`/`0xB38640`（見出し GMST）, `0xB12758`/`0xB12868`（AV 名テーブル）."}
値表: claims.tsv#36160-36225, targets.tsv

# v661 裁定書 — chargen の属性行・技能行の所有者（#217 C / R2）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、image base `0x400000`）。
- 取得手段: **GhidraMCP は 8089/8080 とも ECONNREFUSED**（不使用）。全根拠は **capstone 5.0.9** による PE `.text` の線形逆アセンブル＋即値走査で取得。根拠アドレスは `0xXXXXXX [capstone]` と付記する。先行の `tmp/re/s58_chargen.md`（同一 md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）を補助根拠として引用（`[s58]`）。
- probe: `D:\re\v661_probe.py`〜`v661_11.py`（すべて **EXIT=0**、assert ベース）。`%TEMP%` に成果物なし。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 0. 結論の骨子

**属性行（8）と技能行（21）は、port が実装している RaceSex メニュー（`race_sex_menu.xml`、menu id `0x40C`）には存在しない**。両者は **別の chargen メニュー `SkillsMenu`（menu id `0x408`、`Data\Menus\CharGen\skills_menu.xml`）** の別モードページに分かれて構築される `[確定(命令)]`。

- RaceSex メニュー = 顔生成（21 pane、`Main` は 6 項目）。`tmp/re/v610_racesexmenu_page_rows_ruling.md` §1.2 の 139 行は全て顔モーフ。
- SkillsMenu = クラス作成ウィザードの「属性/技能/特化」選択画面（`Data\Menus\CharGen\` 配下）。

### 1. RaceSex メニュー（0x40C）に属性/技能行は無い `[確定(命令)(negative)]`

- builder `FUN_005ca010` は `Data\Menus\CharGen\race_sex_menu.xml`（`0xA6973C`）を読み、21 pane（`0x5C4340` を 21 回）を生成する。pane 名は `Main/Race/Hair/Face/Shape/Tone/GeneralFace/Brow/Cheeks/Chin/Eyes/Forehead/Jaw/Mouth/Nose/GeneralSkin/Beard/EyesTex/Eyebrows/MouthLips/NoseTex`（`tmp/re/v627` / `v634`）。
- `Main` の 6 行 = `Race`(button) / `Face`(button) / `Hair`(button) / `Eyes`(toggle) / `Age`(slider) / `Complexion`(slider)（`tmp/re/v610` §1.2）。
- builder が参照する GMST グローバルは顔モーフ名（`sStyle`/`sRed`/…）のみで、**属性名・技能名のグローバルを 1 つも参照しない** `[確定(命令)]`。→ 属性/技能行はこのメニューに無い。

### 2. 所有者 = `SkillsMenu`（menu id `0x408`）`[確定(命令)]`

- builder `FUN_005d6390`（`0x5D6390`）:
  - `0x5D6397 push 0x408; call 0x589B70`（既存 menu 取得）。
  - `0x5D63CD push 0xA69718; call 0x590420`（`this+0x68` 経由）→ **`Data\Menus\CharGen\skills_menu.xml`**（`0xA69718`）。
  - `0x5D63FB cmp eax, 0x408`（`vt[0x34]()` の型検証）。
  - `0x5D6453` 失敗時は `push 0xA6D770` = `"Attribute Menu Creation Failed..."`。
- 行テンプレート = **`chargen_skill_template`**（`0xA6D758`）。`0x5D6295 push 0xA6D758; call 0x585410`（テンプレート名引き）は行 builder `FUN_005d6270` の中。
- メニュー ID の正典（`tmp/re/s58_chargen.md` §1.3 `[s58]` と一致）: `ClassMenu=0x406`, `SkillsMenu=0x408`, `RaceSexMenu=0x40C`, `TextEditMenu=0x41B`, `LevelUpMenu=0x403`。`0x58A621` で `&SkillsMenu;`（`0xA6A758`）が登録される。

### 3. モードごとの行集合 `[確定(命令)]`

builder は arg2（= mode）を `[obj+0x3C]` に保存（`0x5D652A`/`0x5D6537`）し、mode で分岐する。

| mode | 行数 | ループ命令 | 見出し | `[obj+0x44]` |
|---|---|---|---|---|
| **0** | **21（技能）** | `0x5D6590`〜`0x5D65B0`（`edi<0x15`） | `sMajorSkills` `0xB38630` | 7（`0x5D656A`） |
| **1** | **8（属性）** | `0x5D6697`〜`0x5D66C7`（`ebp<8`） | `sFavoredAttributes` `0xB38638` | 2（`0x5D6678`） |
| 2 | 3 | `0x5D6746`/`0x5D6756`/`0x5D6765` | `0xB38640` | — |
| 3 | 星座リスト | `0x5D67D0`〜`0x5D680A`（`[0xB33A98]+0x8C` の BSSimpleList 走査） | — | — |

- mode 0 の各行: `0x5D6598 call 0x565BE0(2, i)`（i=0..20）→ AV 添字 `0xC..0x20`。名前は `0x5D65BA call 0x565CC0(avID)`。行生成は `0x5D65C5 call 0x5D6270`。
- mode 1 の各行: `0x5D669A call 0x565BE0(0, i)`（i=0..7）→ AV 添字 `0..7`。名前は `0x5D66A6 call 0x565CC0(avID)`。行生成は `0x5D66B1 call 0x5D6270`。
- → **属性行と技能行は同一メニュー（0x408）の別モードページ**であり、1 ページに混在しない。

### 4. AV 添字空間（属性 8 / 技能 21 の「実件数」）`[確定(命令)]`

`FUN_00565be0(kind, index)`（`0x565BE0`）は jump table（`0x565C30`）で AV 添字へ変換する。オフセットは kind 0..6 = `{0x00, 0x08, 0x0C, 0x21, 0x25, 0x28, 0x2A}`（`0x565BF0`〜`0x565C2B`）。

| kind | AV 範囲 | 内容 | 件数 |
|---|---|---|---|
| **0** | `0x00`–`0x07` | **8 属性**（Strength..Luck） | **8** |
| 1 | `0x08`–`0x0B` | 派生値（Health/Magicka/Fatigue/Encumbrance） | 4 |
| **2** | `0x0C`–`0x20` | **21 技能** | **21** |
| 3..6 | `0x21`– | その他 AV 群 | — |

- 逆変換 `FUN_00565c50(kind, avIdx)`（`0x565C98`）も同型（`tmp/re/s58_chargen.md` §0.1 `[s58]`）。
- → **属性 = AV 0..7 の 8 件、技能 = AV 0xC..0x20 の 21 件** `[確定(命令)]`。mode 1 のループ上限 8、mode 0 のループ上限 `0x15`(21) と一致。

### 5. 行 builder `FUN_005d6270` と行 trait `[確定(命令)]`

`FUN_005d6270`（`0x5D6270`）は `chargen_skill_template` から 1 行 tile を生成し、次を書く:

| trait | 値 | 命令 |
|---|---|---|
| `0xFAE`(user0) | 行 index | `0x5D62EA` |
| `0xFAA`(user2) | 行数−1 | `0x5D62D8` |
| `0xFAF`(user3) | ラベル文字列（**空白→`_` 変換**） | `0x5D6339`（`0x5D6307 cmp cl,0x20` / `0x5D630E mov byte,0x5F`） |
| `0xFB0`(user4) | index | `0x5D6352` |
| `0xFB1`(user5) | `1.0` | `0x5D635C` |

- ラベルの空白→アンダースコア変換は、属性名/技能名を tile 名（editor id）へ写すための処理 `[部分確定]`。
- **行の widget 種類**は単一テンプレート `chargen_skill_template` で決まる。行は index（user0）と選択状態（`0xFF0`＝選択フラグ、`0x5D6616`）を持ち、クリックで選択する行。**button 相当の選択行** `[部分確定]`（XML 未抽出のため toggle/slider でないことまでは確定できない → §未確定 U-3）。

### 6. ページ送りと境界 `[確定(命令)]`

- SkillsMenu 自体にタブは無い。**「ページ」= クラス作成ウィザードのステップ**で、呼出側が mode を切り替える。
- ウィザード: `FUN_005976b0`（ClassMenu ハンドラ、`0x5976B0`）が `this[0x16]`（step）で分岐（`tmp/re/s58_chargen.md` §1.2 `[s58]`、capstone で同一）:
  - step 1 → `0x5D6390(this[0x14], 2)`
  - step 2 → `0x5D6390(this[0x13], 1)`（属性 8 行）
  - step 3 → `0x5D6390(this[0x12], 0)`（技能 21 行）
  - step 4 → TextEditMenu(0x41B)（クラス名入力）
  - step 5 → 確認ダイアログ（`0x579C10`）
- ラッパ: `0x57A9B0`（SkillsMenu 0x408）→ `0x5D6390(0, 3)`（星座ピッカー）。`0x57AA20`（ClassMenu 0x406）。
- 境界: 行数は mode で固定（21 / 8 / 3 / リスト）。**スクロール/タブによる分割は本メニューには無い**。

### 7. 近傍メニュー（所有者の切り分け）`[確定(命令)]`

| メニュー | id | XML | builder | 行 |
|---|---|---|---|---|
| **SkillsMenu** | **0x408** | `Data\Menus\CharGen\skills_menu.xml` (`0xA69718`) | `FUN_005d6390` | 技能 21 / 属性 8 / 3 / 星座 |
| ClassMenu | 0x406 | `Data\Menus\Chargen\class_menu.xml` (`0xA6B53C`) | `FUN_005973f0` (`0x597579`) | クラス一覧 + 詳細（特化 + 属性 2 + 技能 7） |
| StatsMenu | 0x3EB | `Data\Menus\Main\stats_menu.xml` (`0xA6DBD4`) | `FUN_005dcb70` (`0x5DCBA9`) | 5 タブ（`stat_p1..p5`）／`0x5DC630` が技能 21 行 |
| RaceSexMenu | 0x40C | `Data\Menus\CharGen\race_sex_menu.xml` (`0xA6973C`) | `FUN_005ca010` | 顔モーフ（属性/技能行なし） |

- ClassMenu の詳細行: `FUN_00596cf0`（`0x596CF0`）が `ebx<7`（`0x596D58`）で **7 技能行**（trait `0xFB9..0xFBF`）を、`0x596D71`（`0xFB6`/`0xFC0`）と `0x596DB3`（`0xFB7`/`0xFC1`）で**特化＋属性 2**を設定する。→ **同一ページに「属性でも技能でもない行」（特化）が同居**する。
- StatsMenu: `0x5DCBDC cmp eax,0x3EB`（型検証）。`0x5DC630`（`0x5DCC08 call`）が `esi<0x15`（`0x5DC6B9`）で **技能 21 行**を構築。`stat_p2` = 8 属性（`tmp/re/v364_stats_credits_supply_ruling.md` `[s58/既裁定]`）。

### 8. 属性名・技能名 `[部分確定]`

- AV 名は**実行時テーブル** `0xB12758`（statID 0..0x27）/ `0xB12868`（statID 0x28..0x47）から `FUN_00565cc0`（`0x565CC0`）が読む。両テーブルは `.data` の BSS（ファイル実体なし）で、**静的には名前を読めない** `[確定(命令)]`。
- EXE には 8 属性 + 21 技能の名前文字列が存在する（属性ブロック `0xA51EA8..0xA51EF4`: `Luck/Personality/Endurance/Speed/Agility/Willpower/Intelligence/Strength`、技能 `0xA51E00..0xA51E7C` ほか）。ただし 1 ブロックに 21 技能が揃わず、**statID→名前の並びは静的には確定できない** `[未確定]`。
- 正典の AV 並び（属性 0=Strength..7=Luck、技能 0xC=Armorer..0x20=Speechcraft）は `tmp/re/s58_chargen.md` §0.1 の AV 空間と整合するが、**順序の実データ裏取りは未実施** `[部分確定]`。

---

## 判定

### 所有者

| 問い | 答え |
|---|---|
| 属性行・技能行の所有者 | **`SkillsMenu`（menu id `0x408`、`Data\Menus\CharGen\skills_menu.xml`）**。port の RaceSex メニュー（0x40C）ではない |
| 属性行のページ | **mode 1**（`[obj+0x3C]==1`）。8 行。見出し `sFavoredAttributes` |
| 技能行のページ | **mode 0**（`[obj+0x3C]==0`）。21 行。見出し `sMajorSkills` |
| タブ id | SkillsMenu にタブは無い。区別子は **mode（0/1/2/3）** と、呼出側の **ウィザード step（3=技能 / 2=属性 / 1=特化）** |

### 行の総数と順序（index → 種類 → ラベル id）

| mode | index | 種類 | ラベル id（AV 添字） |
|---|---|---|---|
| 0（技能） | 0..20 | 技能 | `0xC..0x20`（= 12..32） |
| 1（属性） | 0..7 | 属性 | `0..7` |
| 2 | 0..2 | 特化/その他 | `0xB385D8`/`0xE0`/`0xE8` の GameSetting |
| 3 | 0..n | 星座 | `[0xB33A98]+0x8C` の birthsign リスト |

- 行 index は `0x565BE0(kind, i)` の昇順。属性 8 件・技能 21 件 `[確定(命令)]`。

### 行ごとの widget 種類

- 全行が単一テンプレート **`chargen_skill_template`** から生成される選択行（index と選択フラグ `0xFF0` を持つ）。**button 相当** `[部分確定]`（toggle/slider ではない。XML 未抽出のため確定は button 相当まで → §未確定 U-3）。

### ページ送りの有無と境界

- **SkillsMenu 内にタブ/スクロール分割は無い**。ページ切替 = 呼出側ウィザードの step（`FUN_005976b0`）。境界は mode で固定（21 / 8 / 3 / リスト）。

---

## 陰性対照

- **A. 同ページに属性でも技能でもない行（分類が混ざっていないこと）**: SkillsMenu は mode ごとに**行種が均一**（mode 0=技能のみ 21、mode 1=属性のみ 8、mode 2=`0xB385D8/E0/E8` の 3 行、mode 3=星座）。→ 属性ページ・技能ページに非属性/非技能行は混ざらない `[確定(命令)]`。混在する例は別メニュー ClassMenu の詳細（`FUN_00596cf0` が 7 技能 + 特化 + 属性 2 を同一ページに構築、`0x596D04` ループ）で、SkillsMenu の属性/技能行とは別物。
- **B. Hair ページの行集合と重複しないこと**: RaceSex Hair ページ（`tmp/re/v610` §1.2）の行 = `Style`(toggle) / `Hair Color`(toggle) / `Red` / `Green` / `Blue` / `Length`(slider) の 6 行。SkillsMenu の行は属性名・技能名（`0x565CC0(avID)` が返す文字列）で、**集合として重複 0 件** `[確定(命令)]`。RaceSex 側 builder（`FUN_005ca010`）は属性/技能名グローバルを参照しない（§1）ので、両者は別名前空間。

---

## 未確定

- **U-1**: mode 2 の 3 行ラベル（GameSetting `0xB385D8`/`0xB385E0`/`0xB385E8`）の実値。実行時初期化でファイルからは読めない（`0xB38640` の見出しも同様）。
- **U-2**: statID→AV 名の並び。実行時テーブル `0xB12758`/`0xB12868` が BSS のため静的取得不能。正典順序は `[s58]` §0.1 の AV 空間と整合するが実データ裏取りは未実施。
- **U-3**: `chargen_skill_template` の widget 種類（button か toggle か）。XML `Data\Menus\CharGen\skills_menu.xml` を未抽出（`Oblivion - Misc.bsa` 収録）のため、trait 構成からの「選択行」までの確定。
- **U-4**: mode 3（星座ピッカー）の完全レイアウトと、星座選択の保存（`[player+0x590]`）以降の付与経路（`tmp/re/s58_chargen.md` W5.5-1 が未確定のまま）。
- **U-5**: StatsMenu（0x3EB）の `stat_p2`（8 属性）行の構築命令。本裁定は `0x5DC630` の技能 21 行までを確認（属性行は `tmp/re/v364` の `[s58/既裁定]` 依存）。

### 参照（capstone 実読）

- 関数: `FUN_005d6390`（SkillsMenu builder, mode 分岐）, `FUN_005d6270`（行 builder）, `FUN_00565be0`/`FUN_00565c50`（AV 添字変換）, `FUN_00565cc0`（AV 名 getter）, `FUN_005976b0`（ウィザード step）, `FUN_005973f0`/`FUN_00596cf0`（ClassMenu）, `FUN_005dcb70`/`FUN_005dc630`（StatsMenu）, `FUN_005ca010`（RaceSexMenu）。
- データ/文字列: `0xA69718`（`Data\Menus\CharGen\skills_menu.xml`）, `0xA6D758`（`chargen_skill_template`）, `0xA6D770`（`Attribute Menu Creation Failed...`）, `0xA6B53C`（`class_menu.xml`）, `0xA6DBD4`（`stats_menu.xml`）, `0xA6973C`（`race_sex_menu.xml`）, `0xB38630`/`0xB38638`/`0xB38640`（見出し GMST）, `0xB12758`/`0xB12868`（AV 名テーブル）.
