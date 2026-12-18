id: v687
title: v687 SkillsMenu（`0x408`）の行の「値要素」（採番 v687 / 効くチケット: **#224**）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算（§検算）。
status: confirmed
kind: 確定
targets: 0xFB4, 0x408, 0xfb0, 0xfb1, 0xfae, 0xfaf, 0x58ced0, 0x58ceb0, 0x5D6270, 0xA6D758, 0x565cc0, 0x5D5E50
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x408, status: hypothesis, text: "# v687 SkillsMenu（`0x408`）の行の「値要素」（採番 v687 / 効くチケット: **#224**）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0xFB4, status: hypothesis, text: "- `[report]` = 既存 `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）。`[v677]` = `tmp/re/v677_toggle_value_text.md`（値スロット `user6`=`0xFB4` の同定）。`[v678]` = `tmp/re/v678_skillsmenu_rows.md`。"}
  - {target: 0x408, status: hypothesis, text: "**SkillsMenu（`0x408`）の行に値要素（数値）は存在しない。** 行は「ラベル text 1 個＋選択マーカー image＋マウスオーバーマーカー image 2 個」だけで、値のスロット `user6`（`0xFB4`）を 0x408 のコードは一度も書かない。数値の値列を持つのは**別メニュー StatsMenu**（`stat_skill_template` の `stat_item_value`、`0x5DC630` が供給）であり、0x408 とは別ページ・別テンプレート・別 builder。知り方: 行テンプレート `skills_template`（§2）の子要素を全列挙し、行 builder `FUN_005d6270`（§3）とハンドラ・refresh（§4）が書く trait を全走査して `0xFB4` が 0 件であることを確認した。"}
  - {target: 005d6270, status: hypothesis, text: "### 3. 行 builder `FUN_005d6270`（`0x5D6270`）が書く trait は 4 個だけ `[確定(命令)]`"}
  - {target: 0x5D62D8, status: hypothesis, text: "| `0x5D62D8 push 0xfaa` | `68aa0f0000` | `0xFAA` listindex | `child_count − 1`（= 行 index、`0x9828c0` で int 化） |"}
  - {target: 0x5D62EA, status: hypothesis, text: "| `0x5D62EA push 0xfae` | `68ae0f0000` | `0xFAE` user0 | 行 index（同上） |"}
  - {target: 0x5D6339, status: hypothesis, text: "| `0x5D6339 push 0xfaf` | `68af0f0000` | `0xFAF` user1 | ラベル名（`arg1`、`0x58ced0` = SetString） |"}
  - {target: 0x5D6352, status: hypothesis, text: "| `0x5D6352 push 0xfb0` | `68b00f0000` | `0xFB0` user2 | AV 添字（`arg2`、`0x58ceb0` = SetFloat） |"}
  - {target: 0x5D6362, status: hypothesis, text: "| `0x5D6362 push 0xfb1` | `68b10f0000` | `0xFB1` user3 | `1.0`（selected、`d9e8 fld1`） |"}
  - {target: 0xFB4, status: hypothesis, text: "- **`0xFB4`（user6 = 値スロット、`[v677]`）を書く命令は builder 内に 0 件**。builder が実体化を呼ぶテンプレート名も 1 つだけ（`0xA6D758` = `chargen_skill_template`、`0x5D6295 push 0xA6D758` / `0x5D629B call 0x585410`）。行 rect に値を載せる第 2 テンプレート・子 text の生成は無い。知り方: `dis 0x5D6270`（`0x5D6270`〜`0x5D638B`）を線形逆アセンブルし、`push` 即値と `call 0x58ced0`/`0x58ceb0` を全列挙。"}
  - {target: 0x5D5E50, status: hypothesis, text: "### 4. ハンドラ `0x5D5E50` と refresh `FUN_005d5b40` が書く trait `[確定(命令)]`"}
  - {target: 0x5D5E50, status: hypothesis, text: "- ハンドラ `0x5D5E50`（vtable `0xA6D71C`+`0x0C`、`ret 8`）が**書く** trait（`call 0x58ced0`/`0x58ceb0` に至る `push`）は **`0xFB0`(user2) / `0xFB1`(user3)** のみ: `0x5D5F16`/`0x5D5F3E`/`0x5D5F73`/`0x5D5F94`/`0x5D5FC2 push 0xfb1`、`0x5D5F4A`/`0x5D5FCE`/`0x5D605B push 0xfb0`。**`0xFB4` は 0 件**。`0xFB1`=選択トグル（`fld1`/`fld [0xA379B4]`=2.0）、`0xFB0`=AV 添字。なお `0x5D5EAA push 0xfb7` は `0x588bd0`（getter）への**読取**で、書込ではない。"}
  - {target: 005d5b40, status: hypothesis, text: "- refresh `FUN_005d5b40`（`0x5D5B40`、ハンドラから `push -1; call` で呼ぶ）が書く trait も **`0xFAF`(user1) / `0xFB0`(user2)** のみで、いずれも文字列（`call 0x58ced0`）: `0x5D5BC3 push 0xfaf`、`0x5D5C1A push 0xfaf`、`0x5D5C33 push 0xfb0`（mode1）、`0x5D5B76 push 0xfb0`（mode0）。**`0xFB4` は 0 件**。"}
  - {target: 0xFB4, status: hypothesis, text: "- → SkillsMenu のコード全域（builder・ハンドラ・refresh）に値スロット `0xFB4` は書かれず、数値整形（`0x9828c0` の float→int は行 index 用のみ）も値の桁・符号・`+` を作る経路は無い。知り方: 各関数を `ret` まで線形逆アセンブルし `push` 即値を列挙。"}
  - {target: 0xFB4, status: hypothesis, text: "### 5. trait スキーマ上の「値スロット」= `user6`（`0xFB4`）`[確定(命令)+report]`"}
  - {target: 0xFAE, status: hypothesis, text: "- `0xFAE` = user0、`0xFB0` = user2、`0xFB4` = user6（`0xFB4 − 0xFAE = 6`、python 検算 §検算）。`[report §3.2]` の `0xFAE..0xFC7`＝user0..user25 と一致。"}
  - {target: 005c4630, status: hypothesis, text: "- 同一 EXE で値スロットを実際に書く例: RaceSex builder `FUN_005c4630` が toggle 行の値を `0x5C4798 push 0xFB4`（`68b40f0000`、SetString）で書く（`[v677]` §1）。→ `0xFB4` は「行の値」の正規スロットであり、SkillsMenu はこれを**使わない**（§3・§4）。"}
  - {target: 0x408, status: hypothesis, text: "### 6. 値列を持つ隣接メニュー＝StatsMenu（参考、`0x408` ではない）`[確定(命令)+XML]`"}
  - {target: 0x408, status: hypothesis, text: "`#224` が「値の出し方」を必要とするなら、値列を持つのは次のメニュー。**SkillsMenu `0x408` の行ではない**点に注意。"}
  - {target: 0xA6DB58, status: hypothesis, text: "- テンプレート `stat_skill_template`（`stats_menu.xml` L3099、`0xA6DB58`。dword 参照は `0x5DC6FB` の 1 件）。行 `<rect name=\"stat_item\">`（`<id> 34`、`width 600`、`height 69`、`y=listindex*70`）の user 既定（L3127-3133）: `user1`=progression max / `user2`=progression current / `user3`=**skill current（値）** / `user4`=name / `user5`=icon / `user6`=internal / `user7`=base。"}
  - {target: 005dc630, status: hypothesis, text: "- 行 builder `FUN_005dc630`（`0x5DC630`、21 技能 `0x5DC6B9 cmp esi,0x15`）が値を供給（probe4 実読）:"}
  - {target: 0x5DC83E, status: hypothesis, text: "- `0x5DC83E mov ecx,[0xB333C4]`（player）→ `0x5DC846 mov edx,[eax+0x284]`（vtable）→ `0x5DC84D call edx`（戻り int）→ `0x5DC853 fild` → `0x5DC85D push 0xfb1`（`68b10f0000`、SetFloat）**= user3 = skill current 値**。"}
  - {target: 0x5DC871, status: hypothesis, text: "- `0x5DC871 push 0xfb2`（user4 = AV 名、`0x565cc0`）、`0x5DC882 push 0xfb3`（user5 = icon）、`0x5DC898 push 0xfb4`（user6 = internal）、`0x5DC8BC push 0xfb5`（user7 = base、`0x5F1910`）。"}
  - {target: 005d6270, status: hypothesis, text: "- **どちらも値要素を持たないため、値の整形は両者とも「無し」で差は無い。** 行 builder は mode0/mode1 で同一の `FUN_005d6270` を、同一テンプレート `chargen_skill_template` で呼ぶ（`v678` §1）。違うのは渡る AV 添字（mode0 = `0x0C`..`0x20`、mode1 = `0x00`..`0x07`）と見出し trait（`user5`=`0xFB3`）だけ。"}
  - {target: 0xFB1, status: hypothesis, text: "- 行の状態要素は `user3`（selected、`0xFB1`、0/1）のみ。これは boolean の選択マーカー（`skills_selected`）で、数値の値ではない。"}
  - {target: 0xFB4, status: hypothesis, text: "| 値スロットの同定 | trait `0xFB4` = user6 が正規の値スロット。0x408 は書かない。RaceSex/Stats は書く | `[確定(命令)+v677]` |"}
  - {target: 0xFB1, status: hypothesis, text: "| 行の状態要素 | `user3`（`0xFB1`, selected, 0/1）＝選択マーカー。数値の値ではない | `[確定(命令)+XML]` |"}
  - {target: 0xFB4, status: hypothesis, text: "- **N1（「無い」は取りこぼしでない＝同 EXE 内で値スロットは書かれ得る）**: 同じ EXE の RaceSex builder は値スロット `0xFB4` を書く（`0x5C4798 push 0xFB4`＝`68b40f0000`、`[v677]` §1）。StatsMenu builder は値（user3）を `0x5DC85D push 0xFB1` で書く。SkillsMenu の builder/handler/refresh には `0xFB4` も値系 trait も 0 件。→ 走査漏れではなく **0x408 に値スロットが無い**という結論が specific `[確定(命令)]`。"}
  - {target: 0x408, status: hypothesis, text: "- **N3（0 と最大値で表示が変わること）**: StatsMenu では値 `user3` が base `user7` に対し under/even/over で色が変わる（L3206-3268 の onlyif）。SkillsMenu の行には user3 を読む色式が無く、AV 値 0 でも最大でも行の画素は変わらない（値の束縛が無い）。→ 値の 0/最大で表示が変わるのは値要素を持つメニューの性質で、0x408 には当てはまらない `[確定(XML)]`。"}
  - {target: 0xA6D758, status: hypothesis, text: "- **U-1（`#224` の既知リスクを継承）**: EXE は `chargen_skill_template`（`0xA6D758`）を引くが、出荷 `skills_menu.xml` は `skills_template` しか定義しない（`v678` U-1）。もし実行時に `chargen_skill_template` が別名で `stat_skill_template` 等の値付きテンプレートに解決されるなら行に値列が現れるが、**その別名登録の証拠は無い**。静的には 0x408 の行に値は無い `[未確定]`。"}
  - {target: 0xB127F8, status: hypothesis, text: "- **U-2**: AV 文字列テーブル `0xB127F8`（`0x565cf0` が読む）／`0xB12880`（`0x565d10` が読む）の実体。AV 名テーブル `0xB12758`（`0x565cc0`）とは別配列（BSS 実行時充填、静的読出は非ポインタ値）。mode1 refresh がこれらを user1/user2 の文字列に使うが、内容は静的取得不能 `[未確定]`。"}
  - {target: 0xFAF, status: hypothesis, text: "- **U-3**: StatsMenu `stat_skill_template` の `user1`（progression max, `0xFAF`）／`user2`（progression current, `0xFB0`）を供給する命令。行 builder `FUN_005dc630` には `0xFAF`/`0xFB0` が無いため、別ハンドラが書く `[部分確定]`。"}
  - {target: 0xFB4, status: hypothesis, text: "0xFB4 - 0xFAE = 6  -> trait 0xFB4 = user6 (value slot)   # python 検算"}
  - {target: 0xFB5, status: hypothesis, text: "0xFB5 - 0xFAE = 7  -> trait 0xFB5 = user7 (stat base)"}
  - {target: 0x0C, status: hypothesis, text: "skills AV 0x0C..0x20 count = 21 ; attrs AV 0x00..0x07 count = 8   # v678 と一致"}
  - {target: 005d6270, status: hypothesis, text: "row traits written by FUN_005d6270 = {0xFAA,0xFAE,0xFAF,0xFB0,0xFB1}; 0xFB4 present? False"}
  - {target: 005d6270, status: hypothesis, text: "- 関数: 行 builder `FUN_005d6270`（`0x5D6270`）、SkillsMenu builder `FUN_005d6390`（`0x5D6390`）、ハンドラ `0x5D5E50`、refresh `FUN_005d5b40`（`0x5D5B40`）、trait SetString `0x58CED0` / SetFloat `0x58CEB0` / getter `0x588BD0`、テンプレート実体化 `0x585410`、tile 名設定 `0x4028D0`、float→int `0x9828C0`、StatsMenu 行 builder `FUN_005dc630`（`0x5DC630`）、AV 名 getter `0x565CC0`、AV 文字列 getter `0x565CF0`/`0x565D10`。"}
  - {target: 0xA6D758, status: hypothesis, text: "- データ/文字列: `0xA6D758`（`chargen_skill_template`）、`0xA6DB58`（`stat_skill_template`）、`0xA379B4`（float 2.0）、`0xA46C30`（float 3.0）、`0xB333C4`（player）、`0xB12758`/`0xB127F8`/`0xB12880`（AV 文字列ポインタ配列、BSS）。"}
  - {target: 0x408, status: hypothesis, text: "- port が SkillsMenu の行に `Name: 値` を描いているなら、それは**原作に対応物が無い**（原作 0x408 の行はラベル＋選択マーカーのみ）。値列を出すのは原作では StatsMenu（`stat_item_value`）であり、`#224` の SkillsMenu 移植に値列を含めるなら port 固有の追加になる。"}
  - {target: 0x408, status: hypothesis, text: "- 実装判断（値列を出すか／StatsMenu 側へ回すか）は人間が決める。本稿は「0x408 に行の値は無い」ことと「値列の正規実装＝StatsMenu `stat_item_value`」を提示するに留める。"}
  - {target: 0x408, status: hypothesis, text: "- 2026-12-04 起票（採番 v687）。依頼: SkillsMenu（`0x408`）の行の値要素と値の整形（`#224`）。"}
値表: claims.tsv#38121-38162, targets.tsv

# v687 SkillsMenu（`0x408`）の行の「値要素」（採番 v687 / 効くチケット: **#224**）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: `#224`。行集合（`tmp/re/v678_skillsmenu_rows.md`）に続き、**行の値の出し方**を EXE 命令から取る。
- 来歴:
  - `[capstone]` = capstone 5.0.7（`uv run --with capstone python`、`D:\re\v307_common.py`）による PE 線形逆アセンブル。probe `D:\re\v687_probe1.py` / `v687_probe2.py` / `v687_probe3.py` / `v687_probe4.py`（全 EXIT=0）、出力 `D:\re\out\v687_probe{1,2,3,4}.txt`。本稿の EXE アドレス・バイト列はすべてこれ。
  - `[XML]` = BSA 抽出 XML。`D:\re\skills_menu.xml` = `tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml`（md5 `20339e75b1994a0c94ed08d217d65df5`、638 行）、値を持つ隣接メニューの `tools/BSAFileExtractor/extracted/menus/main/stats_menu.xml`。
  - `[report]` = 既存 `docs/RE_EXE_REPORT.md` §3.2（trait 名→ID）。`[v677]` = `tmp/re/v677_toggle_value_text.md`（値スロット `user6`=`0xFB4` の同定）。`[v678]` = `tmp/re/v678_skillsmenu_rows.md`。
  - `[Ghidra:不可]` = 本セッションで GhidraMCP は未使用。**Ghidra 由来の根拠は 0 件**、全根拠 capstone。
  - `%TEMP%` に成果物なし（probe・出力とも `D:\re\`）。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算（§検算）。

---

## 事実

### 1. 骨子（1 行結論）`[確定(命令)+XML]`

**SkillsMenu（`0x408`）の行に値要素（数値）は存在しない。** 行は「ラベル text 1 個＋選択マーカー image＋マウスオーバーマーカー image 2 個」だけで、値のスロット `user6`（`0xFB4`）を 0x408 のコードは一度も書かない。数値の値列を持つのは**別メニュー StatsMenu**（`stat_skill_template` の `stat_item_value`、`0x5DC630` が供給）であり、0x408 とは別ページ・別テンプレート・別 builder。知り方: 行テンプレート `skills_template`（§2）の子要素を全列挙し、行 builder `FUN_005d6270`（§3）とハンドラ・refresh（§4）が書く trait を全走査して `0xFB4` が 0 件であることを確認した。

### 2. 行テンプレート `skills_template` の子要素（全 4 個）`[確定(XML)]`

`skills_menu.xml` L522-637。行の親 `<rect name="skills_template">`（`<id> 99`、`height 55`、`width parent().width`）の子は次の 4 個のみ:

| 子の名前 | 種類 | 読む trait | 位置・幅・整列 |
|---|---|---|---|
| `skills_template_name` | text | `<string> parent().user1`（ラベル名） | `x=10` / `y=(parent.height − me.height)/2` / `wrapwidth=parent.width−10`（=260）/ `<font> 1` / `<justify>` 指定なし / `<depth> 8` |
| `skills_selected` | image | `<visible> parent().user3`（selected） | `x=7` / `y=−3` / `width=max(sibling(name).width, 85)+8` / `height 54` / `Menus\Inventory\inv_equiped_marker_1.dds` |
| `skills_mouseover_marker` | image | mouseover | `x=5` / `y=−2` / `width=max(sibling(name).width,85)` / `height 64` / `Menus\dialog\dialog_selection_full.dds` |
| `skills_mouseover_marker_2` | image | mouseover | `width 104` / `height 64` / `dialog\dialog_selection_cut.dds` |

- **数値を表示する子（`<string>` に任意の value trait を読む要素）は 0 個**。行に `<id>` は `99` の 1 つ（行 rect 自身）で、値用の id は無い。知り方: テンプレート全文を読取（L522-637、`<template name="skills_template">` から `</template>` まで）。
- 参考: `skills_menu.xml` の他の `<text>`（`skills_information_text` L45＝`SkillsMenu.user5` の見出し、`skill_text` L263＝`SkillsMenu.user1` の説明文）は**行ではなくメニュー trait**を読む。行の値ではない。

### 3. 行 builder `FUN_005d6270`（`0x5D6270`）が書く trait は 4 個だけ `[確定(命令)]`

`ret 8`（引数 = ラベル名, AV 添字）。trait 書込の実読（probe1 `out\v687_probe1.txt`）:

| 命令（原文） | 生バイト | trait | 値 |
|---|---|---|---|
| `0x5D62D8 push 0xfaa` | `68aa0f0000` | `0xFAA` listindex | `child_count − 1`（= 行 index、`0x9828c0` で int 化） |
| `0x5D62EA push 0xfae` | `68ae0f0000` | `0xFAE` user0 | 行 index（同上） |
| `0x5D6339 push 0xfaf` | `68af0f0000` | `0xFAF` user1 | ラベル名（`arg1`、`0x58ced0` = SetString） |
| `0x5D6352 push 0xfb0` | `68b00f0000` | `0xFB0` user2 | AV 添字（`arg2`、`0x58ceb0` = SetFloat） |
| `0x5D6362 push 0xfb1` | `68b10f0000` | `0xFB1` user3 | `1.0`（selected、`d9e8 fld1`） |

- **`0xFB4`（user6 = 値スロット、`[v677]`）を書く命令は builder 内に 0 件**。builder が実体化を呼ぶテンプレート名も 1 つだけ（`0xA6D758` = `chargen_skill_template`、`0x5D6295 push 0xA6D758` / `0x5D629B call 0x585410`）。行 rect に値を載せる第 2 テンプレート・子 text の生成は無い。知り方: `dis 0x5D6270`（`0x5D6270`〜`0x5D638B`）を線形逆アセンブルし、`push` 即値と `call 0x58ced0`/`0x58ceb0` を全列挙。

### 4. ハンドラ `0x5D5E50` と refresh `FUN_005d5b40` が書く trait `[確定(命令)]`

- ハンドラ `0x5D5E50`（vtable `0xA6D71C`+`0x0C`、`ret 8`）が**書く** trait（`call 0x58ced0`/`0x58ceb0` に至る `push`）は **`0xFB0`(user2) / `0xFB1`(user3)** のみ: `0x5D5F16`/`0x5D5F3E`/`0x5D5F73`/`0x5D5F94`/`0x5D5FC2 push 0xfb1`、`0x5D5F4A`/`0x5D5FCE`/`0x5D605B push 0xfb0`。**`0xFB4` は 0 件**。`0xFB1`=選択トグル（`fld1`/`fld [0xA379B4]`=2.0）、`0xFB0`=AV 添字。なお `0x5D5EAA push 0xfb7` は `0x588bd0`（getter）への**読取**で、書込ではない。
- refresh `FUN_005d5b40`（`0x5D5B40`、ハンドラから `push -1; call` で呼ぶ）が書く trait も **`0xFAF`(user1) / `0xFB0`(user2)** のみで、いずれも文字列（`call 0x58ced0`）: `0x5D5BC3 push 0xfaf`、`0x5D5C1A push 0xfaf`、`0x5D5C33 push 0xfb0`（mode1）、`0x5D5B76 push 0xfb0`（mode0）。**`0xFB4` は 0 件**。
- → SkillsMenu のコード全域（builder・ハンドラ・refresh）に値スロット `0xFB4` は書かれず、数値整形（`0x9828c0` の float→int は行 index 用のみ）も値の桁・符号・`+` を作る経路は無い。知り方: 各関数を `ret` まで線形逆アセンブルし `push` 即値を列挙。

### 5. trait スキーマ上の「値スロット」= `user6`（`0xFB4`）`[確定(命令)+report]`

- `0xFAE` = user0、`0xFB0` = user2、`0xFB4` = user6（`0xFB4 − 0xFAE = 6`、python 検算 §検算）。`[report §3.2]` の `0xFAE..0xFC7`＝user0..user25 と一致。
- 同一 EXE で値スロットを実際に書く例: RaceSex builder `FUN_005c4630` が toggle 行の値を `0x5C4798 push 0xFB4`（`68b40f0000`、SetString）で書く（`[v677]` §1）。→ `0xFB4` は「行の値」の正規スロットであり、SkillsMenu はこれを**使わない**（§3・§4）。

### 6. 値列を持つ隣接メニュー＝StatsMenu（参考、`0x408` ではない）`[確定(命令)+XML]`

`#224` が「値の出し方」を必要とするなら、値列を持つのは次のメニュー。**SkillsMenu `0x408` の行ではない**点に注意。

- テンプレート `stat_skill_template`（`stats_menu.xml` L3099、`0xA6DB58`。dword 参照は `0x5DC6FB` の 1 件）。行 `<rect name="stat_item">`（`<id> 34`、`width 600`、`height 69`、`y=listindex*70`）の user 既定（L3127-3133）: `user1`=progression max / `user2`=progression current / `user3`=**skill current（値）** / `user4`=name / `user5`=icon / `user6`=internal / `user7`=base。
- 値要素 `stat_item_value`（L3200-3274）:

| 項目 | 値 |
|---|---|
| 名前 | `stat_item_value`（`<id>` 無し） |
| string | `<copy src="parent()" trait="user3" />`（= skill current） |
| 整列 | `<justify> &center; </justify>` |
| 位置 | `x=555` / `y=20` / `<depth> 1` |
| 幅 | `wrapwidth 250` |
| 色 | `user3 < user7`→under / `==`→even / `>`→over の 3 態（`StatsMenu._red_under/_even/_over` 等を onlyif で加算、L3206-3268） |

- 行 builder `FUN_005dc630`（`0x5DC630`、21 技能 `0x5DC6B9 cmp esi,0x15`）が値を供給（probe4 実読）:
  - `0x5DC83E mov ecx,[0xB333C4]`（player）→ `0x5DC846 mov edx,[eax+0x284]`（vtable）→ `0x5DC84D call edx`（戻り int）→ `0x5DC853 fild` → `0x5DC85D push 0xfb1`（`68b10f0000`、SetFloat）**= user3 = skill current 値**。
  - `0x5DC871 push 0xfb2`（user4 = AV 名、`0x565cc0`）、`0x5DC882 push 0xfb3`（user5 = icon）、`0x5DC898 push 0xfb4`（user6 = internal）、`0x5DC8BC push 0xfb5`（user7 = base、`0x5F1910`）。
- 値の整形: user3 は `fild dword` で int→float した**整数値**（0〜100 級）。符号・`+` は付かない（`<string>` は `user3` を素に読むだけ）。知り方: XML 全文と builder の `push`/`fild` 実読。

### 7. mode0（技能 21 行）と mode1（属性 8 行）で整形は違うか `[確定(命令)+XML]`

- **どちらも値要素を持たないため、値の整形は両者とも「無し」で差は無い。** 行 builder は mode0/mode1 で同一の `FUN_005d6270` を、同一テンプレート `chargen_skill_template` で呼ぶ（`v678` §1）。違うのは渡る AV 添字（mode0 = `0x0C`..`0x20`、mode1 = `0x00`..`0x07`）と見出し trait（`user5`=`0xFB3`）だけ。
- 行の状態要素は `user3`（selected、`0xFB1`、0/1）のみ。これは boolean の選択マーカー（`skills_selected`）で、数値の値ではない。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| 行に値要素（数値）はあるか | **無い**。行 = ラベル text + 選択マーカー + mouseover 2 枚 | `[確定(XML)]`（§2）+ `[確定(命令)]`（§3/§4） |
| 値要素の id | 値要素が無いので該当なし（行 rect の `<id>` は `99` のみ） | `[確定(XML)]` |
| 値要素の位置・幅・整列 | 該当なし（参考: ラベル `skills_template_name` = x10 / wrap 260 / `<justify>` 指定なし） | `[確定(XML)]` |
| 値の整形（符号・桁数・`+`） | SkillsMenu に行の値整形は無い。値列を持つ StatsMenu は整数（`fild dword`）、符号・`+` なし | `[確定(命令)]`（§6） |
| 未訓練・0 のときの表示 | SkillsMenu は値を持たないため変化なし。StatsMenu では user3 が `0` でも文字 `0`＋色 under/even/over（user7 との比較） | `[確定(XML)]` |
| 上限・下限の扱い | SkillsMenu に行の上限/下限は無い。StatsMenu は fill bar（`temp_fill_bar`、user0=user2/user1）と色 3 態。bar の clamp 意味は `[部分確定]` | `[確定(XML)]` |
| mode0 と mode1 で整形が違うか | **同じ**（どちらも値要素なし。builder/テンプレート同一） | `[確定(命令)+XML]` |
| 値スロットの同定 | trait `0xFB4` = user6 が正規の値スロット。0x408 は書かない。RaceSex/Stats は書く | `[確定(命令)+v677]` |
| 行の状態要素 | `user3`（`0xFB1`, selected, 0/1）＝選択マーカー。数値の値ではない | `[確定(命令)+XML]` |

---

## 陰性対照

- **N1（「無い」は取りこぼしでない＝同 EXE 内で値スロットは書かれ得る）**: 同じ EXE の RaceSex builder は値スロット `0xFB4` を書く（`0x5C4798 push 0xFB4`＝`68b40f0000`、`[v677]` §1）。StatsMenu builder は値（user3）を `0x5DC85D push 0xFB1` で書く。SkillsMenu の builder/handler/refresh には `0xFB4` も値系 trait も 0 件。→ 走査漏れではなく **0x408 に値スロットが無い**という結論が specific `[確定(命令)]`。
- **N2（値を持たない行の対照＝値要素の有無で描画が分かれる）**: 値要素を持つ行は `stat_item_value`（user3 を center 表示、x555/wrap250、user3 と user7 の比較で色 3 態）を持つ `stat_skill_template`。値要素を持たない行の対照は `stat_faction_template`（`stats_menu.xml` L3297、name/rank/next-rank の `<text>` 3 個のみで数値 value trait を読む子が 0 個）。SkillsMenu の行は後者型（値テキスト子 0）である。→ 「値を持つ行／持たない行」の区別は**子 text が value trait を読むか否か**で決まり、SkillsMenu は持たない側 `[確定(XML)]`。
- **N3（0 と最大値で表示が変わること）**: StatsMenu では値 `user3` が base `user7` に対し under/even/over で色が変わる（L3206-3268 の onlyif）。SkillsMenu の行には user3 を読む色式が無く、AV 値 0 でも最大でも行の画素は変わらない（値の束縛が無い）。→ 値の 0/最大で表示が変わるのは値要素を持つメニューの性質で、0x408 には当てはまらない `[確定(XML)]`。
- **N4（行テンプレートの子を数え上げた陰性）**: `skills_template` の子は 4 個（§2 の表）。`<string>` を読む子は `skills_template_name`（`parent().user1`）のみ。値 trait を読む子は 0 個。→ 「行のラベルに値が混ざっている」仮説も成立しない `[確定(XML)]`。

---

## 未確定

- **U-1（`#224` の既知リスクを継承）**: EXE は `chargen_skill_template`（`0xA6D758`）を引くが、出荷 `skills_menu.xml` は `skills_template` しか定義しない（`v678` U-1）。もし実行時に `chargen_skill_template` が別名で `stat_skill_template` 等の値付きテンプレートに解決されるなら行に値列が現れるが、**その別名登録の証拠は無い**。静的には 0x408 の行に値は無い `[未確定]`。
- **U-2**: AV 文字列テーブル `0xB127F8`（`0x565cf0` が読む）／`0xB12880`（`0x565d10` が読む）の実体。AV 名テーブル `0xB12758`（`0x565cc0`）とは別配列（BSS 実行時充填、静的読出は非ポインタ値）。mode1 refresh がこれらを user1/user2 の文字列に使うが、内容は静的取得不能 `[未確定]`。
- **U-3**: StatsMenu `stat_skill_template` の `user1`（progression max, `0xFAF`）／`user2`（progression current, `0xFB0`）を供給する命令。行 builder `FUN_005dc630` には `0xFAF`/`0xFB0` が無いため、別ハンドラが書く `[部分確定]`。
- **U-4**: 値 trait（float）を text に描く際の桁・丸め（例: 整数のみか小数か）を担う描画側関数。値は builder/XML 上は float `user3` で、整数は `fild dword` 由来。表示の丸めは値要素の外（tile text の trait→文字列化）にあり、本稿では未確認 `[未確定]`。
- **U-5**: `temp_fill_bar` の `<user0> = user2/user1, <max> 0, <min> 1`（L3190-3195）の clamp 意味。比率の上下限と読めるが、XML の `max`/`min` 適用順は本稿の範囲外 `[部分確定]`。

### 検算（python）

```
0xFB4 - 0xFAE = 6  -> trait 0xFB4 = user6 (value slot)   # python 検算
0xFB5 - 0xFAE = 7  -> trait 0xFB5 = user7 (stat base)
skills AV 0x0C..0x20 count = 21 ; attrs AV 0x00..0x07 count = 8   # v678 と一致
row traits written by FUN_005d6270 = {0xFAA,0xFAE,0xFAF,0xFB0,0xFB1}; 0xFB4 present? False
```

---

## 参照（capstone 実読／XML／report）

- 関数: 行 builder `FUN_005d6270`（`0x5D6270`）、SkillsMenu builder `FUN_005d6390`（`0x5D6390`）、ハンドラ `0x5D5E50`、refresh `FUN_005d5b40`（`0x5D5B40`）、trait SetString `0x58CED0` / SetFloat `0x58CEB0` / getter `0x588BD0`、テンプレート実体化 `0x585410`、tile 名設定 `0x4028D0`、float→int `0x9828C0`、StatsMenu 行 builder `FUN_005dc630`（`0x5DC630`）、AV 名 getter `0x565CC0`、AV 文字列 getter `0x565CF0`/`0x565D10`。
- データ/文字列: `0xA6D758`（`chargen_skill_template`）、`0xA6DB58`（`stat_skill_template`）、`0xA379B4`（float 2.0）、`0xA46C30`（float 3.0）、`0xB333C4`（player）、`0xB12758`/`0xB127F8`/`0xB12880`（AV 文字列ポインタ配列、BSS）。
- XML: `D:\re\skills_menu.xml`（md5 `20339e75b1994a0c94ed08d217d65df5`、行テンプレート L522-637）、`tools/BSAFileExtractor/extracted/menus/main/stats_menu.xml`（`stat_skill_template` L3099、`stat_item_value` L3200、`stat_faction_template` L3297）。
- report/先行: `docs/RE_EXE_REPORT.md` §3.2、`tmp/re/v678_skillsmenu_rows.md`、`tmp/re/v677_toggle_value_text.md`、`tmp/re/v668_skillsmenu_scope.md`。

### `#224` への含意

- port が SkillsMenu の行に `Name: 値` を描いているなら、それは**原作に対応物が無い**（原作 0x408 の行はラベル＋選択マーカーのみ）。値列を出すのは原作では StatsMenu（`stat_item_value`）であり、`#224` の SkillsMenu 移植に値列を含めるなら port 固有の追加になる。
- 実装判断（値列を出すか／StatsMenu 側へ回すか）は人間が決める。本稿は「0x408 に行の値は無い」ことと「値列の正規実装＝StatsMenu `stat_item_value`」を提示するに留める。

### 来歴

- 2026-12-04 起票（採番 v687）。依頼: SkillsMenu（`0x408`）の行の値要素と値の整形（`#224`）。
- probe: `D:\re\v687_probe1.py`（行 builder・ハンドラ・refresh の trait 走査）、`v687_probe2.py`（refresh/count/mode3cb・trait 定数列挙）、`v687_probe3.py`（AV 文字列 getter 群・`stat_skill_template` xref）、`v687_probe4.py`（StatsMenu 行 builder `FUN_005dc630`）。全 EXIT=0、出力 `D:\re\out\v687_probe{1,2,3,4}.txt`。
