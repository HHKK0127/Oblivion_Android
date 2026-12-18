id: v718
title: v718 — 行ラベルの x インデント（採番 v718 / 効くチケット: #217・#224 / t#021）
claim: 判定語彙: [確定(XML)] / [確定(コード)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x5CA010
evidence: 確定(XML), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x5CA010, status: hypothesis, text: "- **U-2**: pane が `race_window` の子か menu root の子か（コードで 21 pane を追加する経路 `0x5CA010`）は本稿で再確認していない `[未確定]`。"}
値表: claims.tsv#38945-38945, targets.tsv

# v718 — 行ラベルの x インデント（採番 v718 / 効くチケット: #217・#224 / t#021）

- 対象: `race_sex_menu.xml`（BSA 抽出）＋ port `race_sex_panel*.cpp` / `ui_button.cpp` / `menu_text_component.cpp`。
- 目的: 行の `<text>` ラベルの **x（インデント）**、**widget による rect 移動**、原作のラベル開始 x。陰性対照: button 行は中央寄せで別扱い。
- 先行: `v217`（#217 A: ラベルは `elements_` に入れない・offset (0,0)）、`v674`（race_window/race_background の s=0.5 矩形）、`v692`（class 行ラベルはデータ由来）、`v675`（port の水平中央寄せ `dx` は非正準）。
- 手法: XML 読取（`race_sex_menu.xml`）＋ port ソース読取。**コード変更なし**。
- 判定語彙: `[確定(XML)]` / `[確定(コード)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 1. 行テンプレートの label（全 3 種とも x=0, y=0）`[確定(XML)]`

`race_sex_menu.xml` の行テンプレート `race_template_{button,toggle,slider}`（id 101/102/103）は、いずれも **ラベル `<text ..._label>`（`<string>` = `parent().user2`）を `x=0 / y=0 / <font> 3`** に置く:

| テンプレート | id | ラベル要素 | x | y | font |
|---|---|---|---|---|---|
| race_template_button | 101 | `race_template_button_label` | **0** | 0 | 3 |
| race_template_toggle | 102 | `race_template_toggle_label` | **0** | 0 | 3 |
| race_template_slider | 103 | `race_template_slider_label` | **0** | 0 | 3 |

- 行 rect 自体も `<x> 0 </x>`（button/toggle/slider 共通）、`y = listindex·height`。
- pane `race_pane`（`race_template_pane`, id 100）も `<x> 0 </x>`、`y = 0 − scroll·93`。
- → **ラベルの開始 x = pane.x(0) + row.x(0) + label.x(0) = 0（pane/行の左端）**。**インデントは無い**。`<font> 3` = Tahoma_Bold_Small（v692 の xmlFont 対応）。

### 2. button 行は「中央寄せ」の別扱い `[確定(XML)]`

- button 行（101）は **ラベル以外に `<text name="race_template_button_text">`** を持つ:
  - `<string>` = `parent().user6`（button name）、**`<justify> center`**、`wrapwidth 490`、**`x = parent().width / 2`**、`y = 25`、depth 4。
- → button 行の**表示名は user6 を中央寄せ**（x=中央）。これが「button 行は別扱い」の実体。ラベル `user2`（x=0）と表示名 `user6`（中央）の 2 つを持つ。
- toggle/slider の値（`race_template_toggle_value` / `race_template_slider_value`、user6）も `<justify> center`。

### 3. widget による rect 移動 `[確定(コード)]`

- `applyLayout`（`race_sex_panel_instantiator.cpp:245-281`）が widget を **device の行 rect**（`itemRectDevice`）へ `setPosition/setSize`。toggle/slider の `label_widget` は同じ行 rect 原点 (0,0)・同行サイズ・同 scale。
- UIButton は **hover/press 時に rect を中央基準で拡大**（`ui_button.cpp:111-125`、`scaleActive` のとき `setSize(origSize*scale)`、render 後に復元）＝**一時的な rect 移動**。
- ラベル描画（`MenuTextComponent` justify、`ui_button.cpp::renderLabel`）:
  - toggle/slider ラベル = **justify left**（`instantiator.cpp:149`）→ x = rect 左端 = **0**（XML と一致）。
  - button ラベル = `textX = absPos.x + (btnSize.x − visibleWidth)*0.5`（`ui_button.cpp:339`）＝**中央**（XML user6 と一致）。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| 行ラベル（toggle/slider）の x | **0**（pan/行の左端、インデントなし） | `[確定(XML)]` §1 |
| 行ラベル（button, user2）の x | **0** | `[確定(XML)]` §1 |
| button 行の表示名 | **user6 を中央寄せ**（x=width/2）＝別扱い | `[確定(XML)]` §2 |
| `<text>` の x 系 trait | 行テンプレートの `<x>` は全て **0**（行 rect・pane も 0）。値/表示名のみ中央 | `[確定(XML)]` §1/§2 |
| widget による rect 移動 | `applyLayout` が行 rect へ配置。UIButton hover/press で**一時的に中央拡大** | `[確定(コード)]` §3 |
| port のラベル x | toggle/slider=left(x=0)、button=中央 → **XML と一致** | `[確定(コード)]` §3 |
| ラベル font | XML `<font> 3` = Tahoma_Bold_Small（port は `FontType::TahomaBoldSmall`） | `[確定(XML)+コード]` §1 |

---

## 陰性対照

- **N1（button 行は中央寄せで別扱い）**: button 行は `race_template_button_text`（user6, justify center, x=width/2）を持つ。toggle/slider の行ラベル（user2, left, x=0）とは別扱い。→ 「行ラベルは全部左」仮説は button の**表示名**については成り立たない `[確定(XML)]` §2。
- **N2（行 rect と pane は x=0）**: 行 rect・pane とも `<x> 0`（§1）。→ インデントは「親の入れ子」ではなく **0**（ラベル自身の x も 0）`[確定(XML)]`。
- **N3（port の justify）**: toggle/slider ラベルは `setJustify("left")`（`instantiator.cpp:149`）、button は `renderLabel` の中央式（`ui_button.cpp:339`）。→ port は XML の left/center を再現 `[確定(コード)]`。

---

## 未確定

- **U-1（原作実画面のラベル開始 x）**: ラベルは pane 左端（x=0）に置かれるが、pane の親（`race_window`）の device x はメニュー配置依存。v674 の s=0.5 矩形 `race_window X[210,460)` を使うとラベル開始 x ≈ **210 device**（`[部分確定]`。port は `panelOriginX()` で同一値を再現）。一次資料（実機 screencap のラベル左端画素）での確定は未実施。
- **U-2**: pane が `race_window` の子か menu root の子か（コードで 21 pane を追加する経路 `0x5CA010`）は本稿で再確認していない `[未確定]`。
- **U-3**: button 行が user2 ラベルと user6 表示名の両方を持つとき、user2 が**実際に描画されるか**（原作の実行時挙動）。XML 上は両方存在 `[部分確定]`。

---

## 来歴

- 2026-12-08 起票。`race_sex_menu.xml`（行テンプレート 101/102/103・pane 100）と port ソースの読取のみ。行ラベル（user2）は全種 **x=0**（インデントなし）、button 行の表示名（user6）のみ中央（x=width/2）。port は left/center を再現。
- 効くチケット: #217・#224 / t#021。関連: `tmp/re/v674_background_occlusion.md`、`tmp/re/v692_classmenu_rows.md`、`tmp/re/v217`。

### `#217` / `#224` への含意

- 行ラベルは **pane/行の左端 x=0** に置く（インデント無し）。button 行の**表示名**だけが中央寄せ（user6, x=width/2）。port の `label_widget` を rect 原点 (0,0)・justify left にする実装は XML と一致。
