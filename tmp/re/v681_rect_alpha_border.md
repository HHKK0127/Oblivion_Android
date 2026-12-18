id: v681
title: v681 — rect の alpha 未指定と枠厚 44 の単位（#234 ④⑤ の前提）
claim: 判定語彙: [確定(XML)] / [確定(命令)] / [確定(コード)] / [部分確定]。
status: confirmed
kind: 確定
targets: 0x57EA20, 0x588BF6, 0xfa7
evidence: 確定(命令), 確定(XML), 部分確定
created: 2026-12-07
split: none
claims:
  - {target: 00588BD0, status: hypothesis, text: "- エンジンの trait getter `FUN_00588BD0` は**未宣言 trait を `fldz`(0.0) で返す** `[確定(命令)]`（v690 §(a) `0x588BF6 fldz`）。"}
  - {target: 0057EA20, status: hypothesis, text: "- 描画 reader `FUN_0057EA20` は `<alpha>`(`0xfa7`) を読み `mult = alpha/255`、`applied = clamp(mult×fade, 0, mult)`（v690 §(b)）`[確定(命令)]`。"}
  - {target: 0x588BF6, status: hypothesis, text: "| ① 未指定 `<alpha>` の rect を原作は描くか | **描かない**（未宣言→`fldz`=0→不可視）。port は 1.0 で描く＝逆 | getter `0x588BF6`＋reader `0x57EA20`＋port `:104` | `[確定(命令)+コード]` |"}
  - {target: 0x57EA20, status: hypothesis, text: "- ① の「未宣言→0」が**全 rect 共通の reader**（`0x57EA20`）で成立することは v690 で確認済みだが、背景 9 スライス（`drawGenericBackground` 相当）が `<alpha>` を別経路で読む可能性は本裁定で踏んでいない `[部分確定]`。"}
  - {target: 0x588BF6, status: hypothesis, text: "- 引用: `generic_background.xml`（`_border_thickness 44`、`edge_corners.dds`）／`menu_ui_builder.cpp:39-42,103-104`／`menu_ui_instantiator.cpp:16-58,89`／`menu_xml_tests.cpp:1170-1172`／`ui_draw_helper.cpp:439-444`／`hud_main_menu.xml:25,118`／`v690`（`0x588BF6`/`0x57EA20`）／`v674`。"}
値表: claims.tsv#37937-37941, targets.tsv

# v681 — rect の alpha 未指定と枠厚 44 の単位（#234 ④⑤ の前提）

- 対象チケット: **#234 ④⑤**。①`<alpha>` 未指定 rect を原作が描くか ②枠厚 44 が canvas か device か。
- 対象: `tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`（9 スライス背景）／port `app/src/main/cpp/ui/menu_ui_builder.cpp`・`ui_draw_helper.cpp`。
- 判定語彙: `[確定(XML)]` / `[確定(命令)]` / `[確定(コード)]` / `[部分確定]`。
- 既存裁定: `tmp/re/v674_background_occlusion.md`（「port は alpha 無し rect を 1.0 で塗る＝原作と逆」「44 が 2 倍ずれる」）／`v690_disablefade_mouseover.md`（GetTraitF 未宣言=`fldz`）。

---

## 事実

### ① 未指定 `<alpha>` の原作既定

- エンジンの trait getter `FUN_00588BD0` は**未宣言 trait を `fldz`(0.0) で返す** `[確定(命令)]`（v690 §(a) `0x588BF6 fldz`）。
- 描画 reader `FUN_0057EA20` は `<alpha>`(`0xfa7`) を読み `mult = alpha/255`、`applied = clamp(mult×fade, 0, mult)`（v690 §(b)）`[確定(命令)]`。
- → **未宣言 `<alpha>` の rect は alpha = 0 として描画され、不可視**（実質「描かれない」）`[確定(命令)]`。
- port は `menu_ui_builder.cpp:103-104`: `node.alpha = traitExists(widget.traits,"alpha") ? byteToUnit(widget.alpha) : 1.0f;` ＝ **未指定を 1.0（不透明）** にする → **原作と逆** `[確定(コード)]`。

### ② 枠厚 44 の単位

- 原作 `generic_background.xml`:
  - `<_border_thickness> 44 </_border_thickness>`（`<user0>=800`/`<user1>=500` は menu 幅/高、単位は **canvas**）。
  - 四隅/四辺 `image`（`edge_corners.dds` / `edge_horizontal.dds` 等）の width/height は `_border_thickness` を copy。
- → **44 は canvas px（XML 値）**。原作は他の XML 寸法と同じく `s` 倍で描く `[確定(XML)]`。
- port は `ui_draw_helper.cpp:444` `constexpr float kGenericBorder = 44.0f;`、`drawGenericBackground()` で `const float solid = kGenericBorder;` を `drawTexturedQuad(..., screenW, screenH)` に**device px として直書き**（`solid` を `s` 倍しない）`[確定(コード)]`。
- **向き（取り違え注意）**: device 厚 = 原作 `44 × s` / port `44`（固定）。
  - `s=0.5`（Echo Show 5）: 原作 22 / port 44 → **port が 2 倍太い**（v674 の指摘と一致）。
  - `s=1.25`（emulator）: 原作 55 / port 44 → **port が細い**（`s` 倍すると逆に太らせる必要がある）。
  - → 現行の証拠スケール（emulator s=1.25）ではずれは**逆方向**。「2 倍太い」は s<1 の端末だけ。

### ③ ④ 前確認 — 未指定 rect の件数と live 経路（2026-12-07 追補）

- 抽出済み全 XML（`tools/BSAFileExtractor/extracted/menus/**/*.xml`、89 ファイル）で `<rect>`/`<image>` 直下の `<alpha>` の有無を数えた `[確定(XML)]`:
  - `<rect>` 総数 **439**、うち `<alpha>` 未指定 **317（72%）**。
  - `<image>` 総数 **989**、うち `<alpha>` 未指定 **789（80%）**。
  - 未指定が多い順: `main/stats_menu.xml` rect 47/未指定 29、`main/map_menu.xml` 42/29、`main/inventory_menu.xml` 32/31、`container_menu.xml` 27/24。
- **live 経路の有無** `[確定(コード)]`: `MenuUiBuilder`／`MenuUiInstantiator`／`MenuXmlInterpreter` を **app 本体（engine/ui）で呼ぶ箇所は無い**。
  - `MenuUiInstantiator::instantiateMenu` = 宣言＋定義のみ（呼び出し元 0）。
  - `MenuUiBuilder::build` の呼び手 = `instantiateMenu` と `tests/menu_xml_tests.cpp` のみ。`MenuXmlInterpreter::resolve/resolveMenu` もテストのみ。
  - → **generic menu XML → UIComponent 経路は現行ビルドで 1 px も描いていない（テスト専用）**。
- 含意:
  - 「現行ビルドで未指定 rect が塗っているか」= **塗っていない**。chargen パネルの見えている物は `race_sex_panel.cpp`＋`ui_draw_helper.cpp` の**別経路**。
  - ④ の既定 0 化の影響は**今はテストのみ**。`menu_xml_tests.cpp:1170-1172` が `near(node.alpha, 1.0f)`（"alpha defaults to opaque when not authored"）を期待＝**要更新**。
  - `image` は別: `menu_ui_instantiator.cpp:38-40` が「image は untinted 描画で色/alpha 未適用」と明記 → image の 789 未指定は現状どのみち効かない。
  - #234 で generic 経路を live 配線した時点で、317 rect が不可視になる（初めて live）。受入で before/after 必須。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| ① 未指定 `<alpha>` の rect を原作は描くか | **描かない**（未宣言→`fldz`=0→不可視）。port は 1.0 で描く＝逆 | getter `0x588BF6`＋reader `0x57EA20`＋port `:104` | `[確定(命令)+コード]` |
| ② 枠厚 44 は canvas か device か | 原作は **canvas**（`_border_thickness` XML 値、`s` 倍）／port は **device 直書き** | `generic_background.xml`＋`ui_draw_helper.cpp:444` | `[確定(XML)+コード]` |

- **port の修正方針**: ① `menu_ui_builder.cpp:104` の既定を **0.0（不可視）** に（`1.0f` を削除）。② `kGenericBorder` を `s` 倍（canvas 基準）で描く。**device 基準なら現状維持だが、単位は canvas**（=要修正）。

## 陰性対照

- **「alpha を明示した rect は描かれる」** `[確定(XML)]`: `hud_main_menu.xml:25 <alpha> 128 </alpha>`（同 :118 も 128）→ alpha>0 なので原作でも port でも描かれる。→ 「0 になるのは**未指定のときだけ**」の対照（明示 128 は生きる）。
- **「別の 9 スライス素材で枠厚が違う」** `[部分確定]`: 抽出済み XML を走査した限り、`_border_thickness` は `generic_background.xml` と `master_menu_file.txt:1489` の**双方とも 44** で、異なる値の 9 スライスは見つからなかった。代わりの対照として、**port 自身が shadow span を `solid × (52/45)`・`(51/45)` でスケールしている**（`ui_draw_helper.cpp`）＝ authored px と描画 px の区別をコード内で持っている → 「44 だけ device 扱い」が一貫していないことの傍証。

## 未確定

- 別の 9 スライス（`vertical_scroll.xml` / dialog 枠）で枠厚が異なる例は未発見（`_border_thickness` 以外の名前で厚みを持つ可能性）。
- ① の「未宣言→0」が**全 rect 共通の reader**（`0x57EA20`）で成立することは v690 で確認済みだが、背景 9 スライス（`drawGenericBackground` 相当）が `<alpha>` を別経路で読む可能性は本裁定で踏んでいない `[部分確定]`。

## 含意（#234 ④⑤）

- ④（alpha 未指定 rect）: **原作は 0＝不可視**。port の `1.0f` 既定は**逆**。→ `menu_ui_builder.cpp:104` を 0.0 に＋`menu_xml_tests.cpp:1170-1172` を更新。
  - 前確認の結論: generic 経路は**未配線**なので、今 0 化しても live の見えは変わらない（消える物は無い）。live 配線は #234 本体。
- ⑤（枠厚 44）: **canvas 単位**。→ `kGenericBorder` に `s` を掛ける。
  - **受入**: emulator（`s=1.25`）で枠が **44 → 55 device に太る**ことを before/after＋画素で示す。
  - **陰性対照**: `s=0.5` の画面では **44 → 22 device に細る**方が正しいこと（「s 倍」が両方向に効くこと）を確認する。
  - 注意: emulator では現状 port の方が**細い**（原作 55 vs port 44）。「2 倍太い」は s<1 の端末のみ。

## 来歴

- 2026-12-07 起票。文書（XML）＋ port コード＋既存裁定（v674/v690 の命令根拠）の突き合わせ。新規 EXE probe は無し（①②とも既存の命令裁定＋XML/コードで確定）。
- 2026-12-07 追補（③）: ④ 前確認。XML 走査で rect 未指定 317/439・image 789/989 を計数し、`instantiateMenu` の呼び出し元 0 から generic 経路が live 未配線（テスト専用）と確認。⑤ の device 厚の向き（s=1.25 では port が細い）と受入（44→55 device）を明記。
- 引用: `generic_background.xml`（`_border_thickness 44`、`edge_corners.dds`）／`menu_ui_builder.cpp:39-42,103-104`／`menu_ui_instantiator.cpp:16-58,89`／`menu_xml_tests.cpp:1170-1172`／`ui_draw_helper.cpp:439-444`／`hud_main_menu.xml:25,118`／`v690`（`0x588BF6`/`0x57EA20`）／`v674`。
