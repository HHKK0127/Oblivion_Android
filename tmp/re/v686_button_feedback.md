id: v686
title: v686 裁定書 — chargen button 行の選択・押下フィードバック（#234 ③）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。
status: confirmed
kind: 裁定
targets: 0xfe1, 0xfdd, 0x582434, 0x5825e4, 0x5825fa, 0x5826f9, 0xfa1, 0xfa9, 0xfe2, 0xfe3, 0xffc, 0x400000
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。`D:\\re\\Oblivion.exe` は同一 md5。"}
  - {target: 0xfa1, status: hypothesis, text: "- **「選択（select）」専用 trait は存在しない**。エンジンの menu trait 語彙（id `0xfa1`〜`0xffc`）に `select`/`selected`/`disabled`/`enabled` は無い `[確定(命令)]`。"}
  - {target: 0058a0a0, status: hypothesis, text: "- trait 登録は `FUN_0058a0a0(this, strVA, id)` を連続で呼ぶ。全 `push <id>; push <strVA>` ペアを `.text` 全域走査して id↔文字列を全数化した（probe `v686_9.py`、出力 `v686_9_out.txt`）。抽出範囲 `id=0x0fa1`〜`0x0ffc` の完全対応表を得た `[確定(命令)]`:"}
  - {target: 0xfa7, status: hypothesis, text: "| `alpha` | `0xfa7` | | `mouseover` | `0xfdd` |"}
  - {target: 0xfa6, status: hypothesis, text: "| `locus` | `0xfa6` | | `clicked` | `0xfe1` |"}
  - {target: 0xfc9, status: hypothesis, text: "| `target` | `0xfc9` | | `clickcountbefore` | `0xfe2` |"}
  - {target: 0xfcc, status: hypothesis, text: "| `red/green/blue` | `0xfcc/0xfcd/0xfce` | | `clickcountafter` | `0xfe3` |"}
  - {target: 0xfe6, status: hypothesis, text: "| `filename` | `0xfe6` | | `clickedfunc` | `0xfe4` |"}
  - {target: 0xfa9, status: hypothesis, text: "| `disablefade` | `0xfa9` | | `clicksound` | `0xfe5` |"}
  - {target: 0xfbb, status: hypothesis, text: "| `user13` | `0xfbb` | | `focusinset` | `0xfe0` |"}
  - {target: 0xfa1, status: hypothesis, text: "- 全数表 `0xfa1`〜`0xffc` の中に **`select` / `selected` / `disabled` / `enabled` という name の token は 1 件も無い** `[確定(命令)]`。文字列 `select`(18 件)/`disabled`(8 件) は EXE 内に存在するが、trait レジストリには登録されていない（別用途の文字列）。**「無効」を表すのは trait ではなく各要素の `user*` 規約**（toggle/slider=`user13`、Done=`user1`、いずれも XML コメントで明示）。"}
  - {target: 005821f0, status: hypothesis, text: "### (c) hover の書き手は FUN_005821f0（mouseover 0xfdd）"}
  - {target: 005821f0, status: hypothesis, text: "- menu update `FUN_005821f0`（head `0x5821F0`）が、カーソル hit-test `call 0x581390`（`0x582406`）の結果に対し `mouseover`(0xfdd) を書く `[確定(命令)]`:"}
  - {target: 0x582434, status: hypothesis, text: "- `0x582434  push 0xfdd` — 直前 hover 要素 `[esi+0x88]` に **0.0**（`fldz`, `0x58242e`）"}
  - {target: 0x5826f9, status: hypothesis, text: "- `0x5826f9  push 0xfdd` — 今回 hover 要素 `[esi+0x98]` に **1.0**（`fld1`, `0x5826f3`）"}
  - {target: 005821f0, status: hypothesis, text: "### (d) 押下の書き手も FUN_005821f0（clicked 0xfe1）— 視覚へ未接続"}
  - {target: 005821f0, status: hypothesis, text: "- 同じ `FUN_005821f0` が `clicked`(0xfe1) を書く `[確定(命令)]`:"}
  - {target: 0x5825e4, status: hypothesis, text: "- `0x5825e4  push 0xfe1` … 直前に `fld1`(0x5825d8) → `clicked = 1`"}
  - {target: 0x5825fa, status: hypothesis, text: "- `0x5825fa  push 0xfe1` … 直前に `fldz`(0x5825ee) → `clicked = 0`"}
  - {target: 0x5825ac, status: hypothesis, text: "- 直前 `0x5825ac  push 0xfe2`(clickcountbefore) 読み、`0x5825ce push 0xfe3`(clickcountafter) 書き（クリック数の前後比較）。"}
  - {target: 0xfa9, status: hypothesis, text: "- `disablefade`(0xfa9) という trait も engine にはあるが、`race_sex_menu.xml` 内に出現 0 件 `[確定(命令)+XML]`。"}
  - {target: 00588bd0, status: hypothesis, text: "- **命令**: trait の float getter `FUN_00588bd0`（`0x588BD0`）は、未宣言 trait に対して **`fldz`（0.0）を返して ret**（`0x588bf6 fldz; 0x588bf8 pop esi; 0x588bf9 ret 4`）`[確定(命令)]`。文字列 getter `FUN_00588c10` は未宣言で空文字ポインタ `0xa2f7ec` を返す（`0x588c36`）。→ 未宣言の rgb は `(0,0,0)`、filename は空。"}
  - {target: 0xfa7, status: hypothesis, text: "- **描画**: 要素の色 quad は `alpha`(0xfa7)/`red`(0xfcc)/`green`(0xfcd)/`blue`(0xfce) を `FUN_00588bd0` で読み、`/255`（除数 `qword [0xa3ddd8]` = f64 `255.0`、`[python]` で確認）して色にする（例 `FUN_0058e870`: `0x58f926 alpha` → `0x58f938 red` → `0x58f94e green` → `0x58f964 blue`）`[確定(命令)]`。template 101 の rect は alpha が明示 0 なので、仮に quad を出しても alpha=0 で不可視 `[確定(命令)]`。"}
  - {target: 0x5826f9, status: hypothesis, text: "| 1 | hover で変わる trait を列挙 | PASS | §a/§c: `race_template_button_marker` の alpha=`255×parent().mouseover`(L363-366)、書き手 `0x5826f9`/`0x582434` |"}
  - {target: 0xfe1, status: hypothesis, text: "| 3 | 押下で変わる trait を列挙 | PASS（視覚なし） | §d: `clicked`(0xfe1) の消費者は `user0`(L314) と入力ルーティング(L15) のみ。alpha/色/テクスチャに未接続 |"}
  - {target: 0xfa1, status: hypothesis, text: "- **NC-3（無効 trait は button に無い）**: §e の通り `user13` は L437/L585 のみ。`disabled`/`enabled` という trait token は registry 全数表（`v686_9_out.txt`, 0xfa1-0xffc）に存在しない。→ button 行で「無効色に変わる」経路は XML にも engine にも無い `[確定(XML)+確定(命令)]`。"}
  - {target: 0xfe1, status: hypothesis, text: "- `clicked`(0xfe1) の `1`→`0` 隣接書き（`0x5825e4`/`0x5825fa`）が同一要素への実書込順なのか、分岐合流で到達経路が別なのか（capstone 線形逆アセンブルの合流点未特定）。視覚非接続（§d）の結論は変わらない。→ **未確定**。"}
  - {target: 0x400000, status: hypothesis, text: "EXE:       Oblivion.exe md5 cdd2f0c5eff198d4f26b7b5b54ce4930 (7898624 B, imagebase 0x400000)"}
  - {target: 0058a0a0, status: hypothesis, text: "token registry FUN_0058a0a0 (id<-str 全数表 v686_9) ; mouseover 0xfdd site 0x58abba"}
  - {target: 00588bd0, status: hypothesis, text: "getter FUN_00588bd0 @0x588bf6 fldz(未宣言=0) ; string getter FUN_00588c10 @0x588c36"}
  - {target: 005821f0, status: hypothesis, text: "update FUN_005821f0: hit-test 0x581390@0x582406 ; mouseover=0@0x582434 / =1@0x5826f9"}
  - {target: 0x5825e4, status: hypothesis, text: "clicked=1@0x5825e4 / =0@0x5825fa ; clickcount 0xfe2/0xfe3 @0x5825ac/0x5825ce"}
  - {target: 0058e870, status: hypothesis, text: "draw色読み: FUN_0058e870 @0x58f926(alpha)/0x58f938(red)/0x58f94e(green)/0x58f964(blue)"}
  - {target: 0xfa9, status: hypothesis, text: "## 追補: `disablefade`(0xfa9) → `v690` に移管（2026-12-04）"}
値表: claims.tsv#38087-38120, targets.tsv

# v686 裁定書 — chargen button 行の選択・押下フィードバック（#234 ③）

- 対象チケット: **#234 ③**（button 行の塗りを消すと押せる手掛かりが消える／原作は何で代替しているか）。
- 対象: chargen button template **101**（`race_sex_menu.xml` の `race_template_button`、L295-396）の hover/select/disabled 系 trait と、button の描画経路。
- 対象アーティファクト:
  - XML 正典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — v676/v683 正典一致）。
  - XML include: `menus/prefabs/button_long.xml`（Done ボタン。比較用）。
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。`D:\re\Oblivion.exe` は同一 md5。
  - port（**読むだけ**）: `app/src/main/cpp/ui/ui_button.cpp` / `ui_button.h` / `race_sex_panel.cpp` / `race_sex_panel_instantiator.cpp`。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`）。Ghidra MCP は停止中（`list_instances` → `{"instances":[],"note":"No running Ghidra instances found."}`）。
- probe: `D:\re\v686_1.py`〜`v686_10.py`（出力 `D:\re\v686_<n>_out.txt`）。`%TEMP%` に成果物なし。抽出物は `/mnt/d/re/`。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。
- 来歴: XML は `[XML]`、EXE は `0xXXXXXX [capstone]`、python 検算は `[python]`、port は `[code]`。
- 関連既存裁定: `tmp/re/v674_background_occlusion.md`（行 rect は塗り無し、port の button 行だけ UIButton 塗り）／`tmp/re/v676_toggle_parts.md`（checkbox 無し、marker=`255×_mouseover_any`）／`tmp/re/v683_mouseover_any.md`（式は mouseover 単項・押下非依存）。

---

## 事実

### 0. 結論の骨子

- button template 101 の行 rect は **`<alpha> 0 </alpha>` で無地**。子は `text`×2 と `image`（hover marker）×2 のみで、**塗り quad は無い**。→ v674 の裏取り成立 `[確定(XML)]`。
- **hover フィードバックは `race_template_button_marker`（`Menus\dialog\dialog_selection_full.dds`）の出現**。`alpha = 255 × parent().mouseover`（L363-366）。toggle/slider が `_mouseover_any` を使うのに対し、button は **`parent().mouseover` を直接**使う `[確定(XML)]`。
- **「選択（select）」専用 trait は存在しない**。エンジンの menu trait 語彙（id `0xfa1`〜`0xffc`）に `select`/`selected`/`disabled`/`enabled` は無い `[確定(命令)]`。
- **押下（clicked）は視覚に接続されない**。template 101 の `clicked` の唯一の消費者は `user0`（= index 計算、L313-317）。alpha/色/テクスチャを変える項は無い。押下時は `<clicksound> 2 </clicksound>`（L311）だけ `[確定(XML)]`。
- **button template に disabled 表現は無い**。無効フラグ `user13` を持つのは toggle(102)/slider(103) だけ。Done ボタン（`button_long.xml`）は `user1` で無効化し、別機構で hover 画像を差し替える `[確定(XML)]`。

### (a) template 101 の全 trait・子要素（XML で確認）

出典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml` L295-396 `[XML]`。

| 行 | 要素/属性 | 値 | 視覚への効果 |
|---:|---|---|---|
| 296 | `rect race_template_button_layout` | — | 行の器 |
| 297 | `<id>` | 101 | template id |
| 298 | `<target>` | `&true;` | クリック受付 |
| 299 | `<repeatvertical>` | `&true;` | 縦リピート |
| 300 | `<alpha>` | **`0`** | **行 rect は透明（塗り無し）** |
| 301-302 | `<width>=parent.width` / `<height>=93` | — | 行寸法 |
| 304-307 | `<y>=listindex*height` | — | 行位置 |
| 308 | `<depth>` | 2 | |
| 309 | `<locus>` | `&true;` | hit-test 対象 |
| 310 | `<clips>` | `&true;` | |
| 311 | `<clicksound>` | `2` | クリック音（視覚なし） |
| 313-317 | `<user0>` = `clicked + user3`, `<max>0</max>` | — | **index 計算（視覚なし）** |
| 321 | `<user6>` | `Button` | ボタン表示名 |
| 339-346 | `text race_template_button_label` | `parent().user2`, font3, x0 y0 depth2 | ラベル（左） |
| 347-358 | `text race_template_button_text` | `parent().user6`, justify center, wrap490, x=parent.w/2, y25 depth4 | 中央テキスト（ボタン名） |
| 360-394 | `image race_template_button_marker` | depth1, `dialog_selection_full.dds`, alpha=`255×parent().mouseover`, h64, y15, locus | **hover ハイライト** |
| 381-393 | `image race_template_button_marker_2` | `dialog_selection_cut.dds`, alpha=`parent().alpha`, 104×64, depth1 | marker の縁（marker と連動） |

- **子に塗り quad は無い**。子は `text`×2（ラベルとボタン名）と `image`×2（marker。テクスチャであって色 quad ではない）だけ。色 (`<red>/<green>/<blue>`) を持つ要素は **0 個**（`grep -c "<red>" race_sex_menu.xml` = **0**。ファイル全体で rgb を書く要素は無い）`[確定(XML)]`。
- 行 rect 自身も filename（テクスチャ）を持たず、rgb も持たず、alpha だけ `0` を明示 `[確定(XML)]`。
- marker 幾何 `[python]` 検算: `width = min(sibling(text).width + 30, 85)`、`height = 64`、`x = (parent.width − width)/2`、`y = 15`。`s=0.5`（#231）での device 寸法は幅 ≤42.5 / 高 32.0・行高 46.5。`sibling(text).width` の解決値（wrapwidth 490 か実 glyph 幅か）は [未確定]（後述）。

### (b) エンジンの menu trait 語彙に select/disabled は無い（命令で確認）

- trait 登録は `FUN_0058a0a0(this, strVA, id)` を連続で呼ぶ。全 `push <id>; push <strVA>` ペアを `.text` 全域走査して id↔文字列を全数化した（probe `v686_9.py`、出力 `v686_9_out.txt`）。抽出範囲 `id=0x0fa1`〜`0x0ffc` の完全対応表を得た `[確定(命令)]`:

| 関連 token | id | | 関連 token | id |
|---|---|---|---|---|
| `alpha` | `0xfa7` | | `mouseover` | `0xfdd` |
| `locus` | `0xfa6` | | `clicked` | `0xfe1` |
| `target` | `0xfc9` | | `clickcountbefore` | `0xfe2` |
| `red/green/blue` | `0xfcc/0xfcd/0xfce` | | `clickcountafter` | `0xfe3` |
| `filename` | `0xfe6` | | `clickedfunc` | `0xfe4` |
| `disablefade` | `0xfa9` | | `clicksound` | `0xfe5` |
| `user13` | `0xfbb` | | `focusinset` | `0xfe0` |

- 全数表 `0xfa1`〜`0xffc` の中に **`select` / `selected` / `disabled` / `enabled` という name の token は 1 件も無い** `[確定(命令)]`。文字列 `select`(18 件)/`disabled`(8 件) は EXE 内に存在するが、trait レジストリには登録されていない（別用途の文字列）。**「無効」を表すのは trait ではなく各要素の `user*` 規約**（toggle/slider=`user13`、Done=`user1`、いずれも XML コメントで明示）。

### (c) hover の書き手は FUN_005821f0（mouseover 0xfdd）

- menu update `FUN_005821f0`（head `0x5821F0`）が、カーソル hit-test `call 0x581390`（`0x582406`）の結果に対し `mouseover`(0xfdd) を書く `[確定(命令)]`:
  - `0x582434  push 0xfdd` — 直前 hover 要素 `[esi+0x88]` に **0.0**（`fldz`, `0x58242e`）
  - `0x5826f9  push 0xfdd` — 今回 hover 要素 `[esi+0x98]` に **1.0**（`fld1`, `0x5826f3`）
- つまり `mouseover` は**カーソル下の要素だけ 1、それ以外 0**。マウス押下とは独立で、毎フレーム書き直される（v683 §2 と同じ）。→ template 101 の marker は「カーソルが行の上にある間だけ出る」`[確定(命令)]`。

### (d) 押下の書き手も FUN_005821f0（clicked 0xfe1）— 視覚へ未接続

- 同じ `FUN_005821f0` が `clicked`(0xfe1) を書く `[確定(命令)]`:
  - `0x5825e4  push 0xfe1` … 直前に `fld1`(0x5825d8) → `clicked = 1`
  - `0x5825fa  push 0xfe1` … 直前に `fldz`(0x5825ee) → `clicked = 0`
  - 直前 `0x5825ac  push 0xfe2`(clickcountbefore) 読み、`0x5825ce push 0xfe3`(clickcountafter) 書き（クリック数の前後比較）。
- `clicked` の XML 消費者（`race_sex_menu.xml` 全文 grep）は **L15 と L314 の 2 箇所のみ**。L15 は入力ルーティング（`<xbuttonb> <ref src="race_button_done" trait="clicked"/>`）、L314 は template 101 の `user0`（index）。**どちらも alpha/色/テクスチャを変えない** `[確定(XML)]`。
- → **押下中に button 行の見た目は変わらない**。押下の可観測効果は `user0`（index 前進）と `clicksound`=2（音）`[確定(XML)+確定(命令)]`。

### (e) disabled は button template に無い（XML で確認）

- `race_sex_menu.xml` で `<user13>`（enabled/disabled フラグ）を持つのは **toggle 行 L437 と slider 行 L585 の 2 箇所だけ**。button 行 L295-396 に `user13` は無い `[確定(XML)]`。
- toggle の `user13` は左右矢印の alpha を 128/255 に、slider はバー alpha を 128/255 に切り替える（v676 §3）。button にはこの経路が無いので、**button 行は「無効」状態を持たない** `[確定(XML)]`。
- `disablefade`(0xfa9) という trait も engine にはあるが、`race_sex_menu.xml` 内に出現 0 件 `[確定(命令)+XML]`。

### (f) 塗りが無いことの再確認（v674 の裏取り）

- **XML**: template 101 の rect は `<alpha>0</alpha>`（L300）+ filename なし + rgb なし。子は text×2・image×2 のみで色 quad 0 個（§a）`[確定(XML)]`。
- **命令**: trait の float getter `FUN_00588bd0`（`0x588BD0`）は、未宣言 trait に対して **`fldz`（0.0）を返して ret**（`0x588bf6 fldz; 0x588bf8 pop esi; 0x588bf9 ret 4`）`[確定(命令)]`。文字列 getter `FUN_00588c10` は未宣言で空文字ポインタ `0xa2f7ec` を返す（`0x588c36`）。→ 未宣言の rgb は `(0,0,0)`、filename は空。
- **描画**: 要素の色 quad は `alpha`(0xfa7)/`red`(0xfcc)/`green`(0xfcd)/`blue`(0xfce) を `FUN_00588bd0` で読み、`/255`（除数 `qword [0xa3ddd8]` = f64 `255.0`、`[python]` で確認）して色にする（例 `FUN_0058e870`: `0x58f926 alpha` → `0x58f938 red` → `0x58f94e green` → `0x58f964 blue`）`[確定(命令)]`。template 101 の rect は alpha が明示 0 なので、仮に quad を出しても alpha=0 で不可視 `[確定(命令)]`。
- → **button 行の下地に不透明塗りは無い**。羊皮紙（`race_background` の `center_background.dds`）がそのまま見える（v674 の結論を再確認）`[確定(XML)+確定(命令)]`。

### (g) 原作の button フィードバック = hover 画像マーカーだけ

- ボタン行が「押せる」ことを示す唯一の視覚は `race_template_button_marker`（`dialog_selection_full.dds`）で、条件は **`mouseover`（PC のカーソル hover）のみ**。`race_name_marker`（L67-100）と同一の selection 画像 `[確定(XML)]`。
- タッチ端末は OS hover を持たない（v676 §0）。→ **touch では marker は常時 alpha=0 で出ない**。原作 PC でも button 行自体は無地で、hover 中だけマーカーが乗る `[確定(XML)+部分確定(命令)]`。

### (h) 別機構: Done ボタン（`button_long.xml`）は hover でテクスチャ差し替え

- `race_button_done`（L211-237）は `<include src="button_long.xml"/>`。`button_long.xml` は:
  - `button_long_on` 画像を `visible = (parent().mouseover==1 ∧ parent().user1) ∨ _is_xbox`（hover で表示）`[確定(XML)]`
  - `_filename_1 = shared_button_long_off.dds` / `_filename_2 = shared_empty.dds`、`user1`=`enabled`（`true=enabled,false=disabled`）
  - 無効時は `user1=false` で alpha 128 系に落とす `[確定(XML)]`
- つまり chargen には button フィードバックの 2 系統がある: **①template 101 のリスト行 = hover マーカー（画像）**、**②button_long = hover テクスチャ差し替え（画像）**。どちらも**塗り quad ではなく画像**で代替している `[確定(XML)]`。

---

## 判定

| # | 合格条件（依頼） | 判定 | 根拠 |
|---:|---|---|---|
| 1 | hover で変わる trait を列挙 | PASS | §a/§c: `race_template_button_marker` の alpha=`255×parent().mouseover`(L363-366)、書き手 `0x5826f9`/`0x582434` |
| 2 | select で変わる trait を列挙 | PASS（該当なし） | §b: menu trait 語彙に select/selected 無し。button 行に選択表示なし |
| 3 | 押下で変わる trait を列挙 | PASS（視覚なし） | §d: `clicked`(0xfe1) の消費者は `user0`(L314) と入力ルーティング(L15) のみ。alpha/色/テクスチャに未接続 |
| 4 | 押下中の見た目 | PASS（変化なし） | §d: 視覚 trait 未接続。`clicksound`=2 の音のみ |
| 5 | 無効時の見た目 | PASS（該当なし） | §e: button template に `user13` 無し。無効は toggle/slider と Done(`user1`) のみ |
| 6 | 塗りが本当に無い（v674 裏取り） | PASS | §a/§f: rect alpha=0・子に色 quad 0・未宣言 trait getter=`fldz` |
| 7 | 端末条件（touch）での帰結 | PASS | §g: marker は hover 依存＝touch 非表示。原作 touch 相当では feedback なし |

判定は `[確定(XML)]`＋`[確定(命令)]` を根拠にする。`sibling(text).width` の解決値のみ [未確定]（条件 6 には影響しない）。

---

## 陰性対照

- **NC-1（toggle/slider には button の hover trait が無い）**: template 101 の marker は `parent().mouseover`（単項、L365）。toggle(102) は `parent()._mouseover_any`（L533）、slider(103) も `parent()._mouseover_any`（L654）。`_mouseover_any` の定義は L438（toggle）と L590（slider）の 2 箇所のみで、**template 101 には無い**。→ button 行だけが「単項 mouseover」、toggle/slider は「多項 `_mouseover_any`」で条件が異なる `[確定(XML)]`（template 101 内の `trait="mouseover"` 読みは L365 の 1 箇所のみ、`_mouseover_any` は 0 件。`_mouseover_any` の定義/読みは L438/L533/L590/L654）。
- **NC-2（非選択時の button は無地）**: `mouseover=0` のとき §c より marker alpha = `255×0 = 0`、marker_2 alpha = `parent().alpha = 0`（L383）。行 rect は alpha 0（L300）・rgb 未宣言（getter `fldz`）。→ 非 hover の button 行に描かれるのは glyph だけ（label L339 / text L347）で、面要素はゼロ `[確定(XML)+確定(命令)]`。
- **NC-3（無効 trait は button に無い）**: §e の通り `user13` は L437/L585 のみ。`disabled`/`enabled` という trait token は registry 全数表（`v686_9_out.txt`, 0xfa1-0xffc）に存在しない。→ button 行で「無効色に変わる」経路は XML にも engine にも無い `[確定(XML)+確定(命令)]`。
- **NC-4（port は逆に塗りを足している）**: port は button 行を `UIButton`（`race_sex_panel_instantiator.cpp:69`）で生成し、既定色 `normalColor(0.25,0.25,0.3,0.9)` / `pressedColor(0.15,0.15,0.18,1.0)` / `hoverColor(0.35,0.35,0.4,0.95)` / `disabledColor(0.15,0.15,0.15,0.5)`（`ui_button.cpp:23-26`）を `updateVisualState()`（`ui_button.cpp:189-200`）で塗る。→ 原作（無地＋hover 画像）とは逆で、**port だけが塗りフィードバックを持ち込んでいる** `[code]`。☆ #234 ③ の論点はこの逸脱の後始末。

---

## 未確定

- `sibling(race_template_button_text).width`（marker 幅 `min(w+30,85)` の入力）の解決値。wrapwidth=490 なら marker 幅は 85（clamp 上限）で確定するが、`<text>` の `width` trait が wrapwidth を返すか実 glyph 幅を返すかは本 probe で取っていない。marker 実寸は幅 ≤85 canvas px（s=0.5 で ≤42.5 device px）の範囲にある（上限 42.5×32.0）。→ **未確定**。条件 6（塗り無し）とは独立。
- `clicked`(0xfe1) の `1`→`0` 隣接書き（`0x5825e4`/`0x5825fa`）が同一要素への実書込順なのか、分岐合流で到達経路が別なのか（capstone 線形逆アセンブルの合流点未特定）。視覚非接続（§d）の結論は変わらない。→ **未確定**。
- `dialog_selection_full.dds` の実ピクセル外観（色・透過）は未確認（DDS 抽出は本 probe の対象外）。「原作の代替が画像である」ことは XML で確定済み。
- 原作 PC の実機描画（button 行 hover 時に marker が出ることの実画面確認）は未実施。命令（§c の書き手）と XML（L363-366）で機序は確定しているが、実描画の取得は行っていない。→ **未確認**。

---

<!-- 来歴
  正典 XML: menus/chargen/race_sex_menu.xml md5 d367341334fa89101ba4fc077edb52fe (22156 B / CRLF / 705 行)
  include:   menus/prefabs/button_long.xml
  EXE:       Oblivion.exe md5 cdd2f0c5eff198d4f26b7b5b54ce4930 (7898624 B, imagebase 0x400000)
  probe:     D:\re\v686_1.py .. v686_10.py (out: v686_<n>_out.txt)
  主要アドレス:
    token registry FUN_0058a0a0 (id<-str 全数表 v686_9) ; mouseover 0xfdd site 0x58abba
    getter FUN_00588bd0 @0x588bf6 fldz(未宣言=0) ; string getter FUN_00588c10 @0x588c36
    update FUN_005821f0: hit-test 0x581390@0x582406 ; mouseover=0@0x582434 / =1@0x5826f9
                         clicked=1@0x5825e4 / =0@0x5825fa ; clickcount 0xfe2/0xfe3 @0x5825ac/0x5825ce
    draw色読み: FUN_0058e870 @0x58f926(alpha)/0x58f938(red)/0x58f94e(green)/0x58f964(blue)
-->

---

## 追補: `disablefade`(0xfa9) → `v690` に移管（2026-12-04）

`disablefade` の既定値・適用 alpha・`_mouseover_any` の供給は新規依頼 **`v690`**（`tmp/re/v690_disablefade_mouseover.md`）で取る。本節は骨子のみで中止（正典は v690）。

- 骨子の暫定観察（未確定）: reader の分岐 = 真 2.0 / `&true;` 2.0 / 既定 0.0、テキスト側の **128** は `user13` の `<alpha>` 由来、無効入力は `user13`（button には無し）。
- 本節は `#234` ③ の無効表現（色 → alpha）の入力として `v690` に引き継ぐ。
