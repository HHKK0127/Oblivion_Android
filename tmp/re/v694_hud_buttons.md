id: v694
title: v694 — HUD の UIButton 4 箇所の由来（#234 ③）
claim: 取得手段: **XML 正典の直接読み**（[XML]）＋ **port ソースの読み**（[ソース]、読むだけ）。**バイナリ命令は本裁定では踏まない**（HUD の由来は UI 定義と port 構築コードで決まるため）。**GhidraMCP は起動インスタンス無し**（list_instances → {"in
status: confirmed
kind: 確定
targets: none
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-07
split: none
claims: []

# v694 — HUD の UIButton 4 箇所の由来（#234 ③）

- 対象チケット: **#234 ③**（button 行の塗りを共有既定から消すか／HUD が原作由来かで判断が変わる）。
- 対象アーティファクト:
  - 原作 HUD XML（正典）: `tools/BSAFileExtractor/extracted/menus/main/hud_main_menu.xml`（**889 行**）、同 `hud_info_menu.xml` / `hud_reticle.xml` / `hud_subtitle_menu.xml`。
  - chargen 比較（正典）: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B / raw md5 `d367341334fa89101ba4fc077edb52fe` / 705 行 / CRLF、`D:\re\race_sex_menu.xml` と一致 — v676/v683/v686 正典一致）。
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、`D:\re\Oblivion.exe` と同一）。
  - port（**読むだけ**）: `app/src/main/cpp/engine/renderer.cpp`（329/362/384/461）／`app/src/main/cpp/ui/ui_button.cpp`・`ui_button.h`／`app/src/main/cpp/engine/renderer.h:291`。
- 取得手段: **XML 正典の直接読み**（`[XML]`）＋ **port ソースの読み**（`[ソース]`、読むだけ）。**バイナリ命令は本裁定では踏まない**（HUD の由来は UI 定義と port 構築コードで決まるため）。**GhidraMCP は起動インスタンス無し**（`list_instances` → `{"instances":[],"note":"No running Ghidra instances found."}`）。probe 無し（`D:\re\` に新規ファイル無し）。EXE は md5 同定のみに使用。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[確定(ソース)]` / `[部分確定]` / `[未確定]`。
- 関連既存裁定: `tmp/re/v686_button_feedback.md`（template 101 = 無地・marker=`255×parent().mouseover`、押下は視覚に接続せず）／`tmp/re/v674_background_occlusion.md`。

---

## 事実

### 0. 結論の骨子

- port の HUD ボタン 4 サイト（ATK / BLK / MAG / F1–F4）は **port 独自の発明**。原作 XML に対応要素は無く、原作 HUD は `button` を 1 つも持たない `[確定(XML)]`。
- 4 ボタンはすべて **`filename`（テクスチャ）を持たない**。背景は `setNormalColor` の塗りのみ `[確定(ソース)]`。
- よって **共有既定の塗り（`UIButton::normalColor`）を削除すると HUD が壊れる**。`#234` ③ の「chargen 行のみ透明化」は HUD を壊さない正しい切り分け `[確定(ソース)]`。
- 陰性対照: chargen template 101 は **塗り無し（`<alpha> 0 </alpha>`）＋ marker（mouseover）** で、HUD ボタン（塗り有り・marker 無し）と逆 `[確定(XML)]`。

### (a) port 側の UIButton 4 サイト（`renderer.cpp`）

出典: `app/src/main/cpp/engine/renderer.cpp`（行番号は現行）`[ソース]`。

| # | 行 | 名前 | ラベル | `setNormalColor`（RGBA） | テクスチャ | 役割 |
|---:|---:|---|---|---|---|---|
| 1 | 329 | `AttackButton` | `ATK` | `0.8,0.2,0.2,0.7` | 無し | `playerController->attack()` |
| 2 | 362 | `BlockButton` | `BLK` | `0.2,0.4,0.8,0.7` | 無し | `toggleCombatStance()` |
| 3 | 384 | `CastSpellButton` | `MAG` | `0.6,0.2,0.8,0.7` | 無し | 呪文選択パネルを開く |
| 4 | 461 | `QuickSlot1..4` | `F1..F4` | `0.2,0.2,0.3,0.6` | 無し | クイックスロット（`QUICK_SLOT_COUNT=4`、`renderer.h:291`） |

- 4 サイトすべて `std::make_shared<UIButton>(...)` で**直接構築**。`<template>` 番号の指定も XML ロードも無い `[ソース]`。
- `renderer.cpp` 全体に `setNormalTexture` / `setHoverTexture` / `setPressedTexture` / `setDisabledTexture` / `setMarkerTexture` は **0 件**（`grep` = 0 行）`[確定(ソース)]`。→ 4 ボタンの `normalTexture` 等は 0 のまま、**塗りが唯一の背景**。
- 位置・寸法は `uiScale`／safe-area から算出（`btnSize=120*uiScale`、`slotSize=70*uiScale`）。既定で `setVisible(false)`（ゲーム開始後に表示）`[ソース]`。
- 押下フィードバックは `normalColor → pressedColor`（`ui_button.cpp:255-265 updateVisualState()`）と、`normalColor.w != 0` 経路の label 白化（`ui_button.cpp:313-318`）`[ソース]`。

### (b) 原作 HUD XML は `button` を持たない（`[確定(XML)]`）

出典: `tools/BSAFileExtractor/extracted/menus/main/hud_main_menu.xml`（889 行）`[XML]`。

- 要素タイプ集計: `copy` 85 / `image` 22 / `rect` 9 / `template` 2 / `text` 4。**`button` は 0**。`<button>` 開きタグも `</button>` も 1 件も無い。
- `template` は 2 つだけ: `icon_template`（L58）と `hudmain_compass_icon`（L668）。いずれも**アイコン画像のテンプレート**で、clickable な button テンプレートではない。
- `filename` 一覧（抜粋、すべてテクスチャ）: `hud_back.dds` / `hud_frame.dds` / `hud_compass_face.dds` / `hud_compass_frame.dds` / `hud_ribbon_{health,magic,fatigue}_{full,empty}.dds` / `ribbon_slider.dds` / `icon_hud_default_{weapon,magic}.dds` / `hud_xbox_{lt,rt}.dds`、NIF は `Enemy Health Bar\Health_Bar01.NIF` / `hud_brackets\A_B_C_D_seq.NIF`。
- HUD の `alpha` は要素ごとに指定（L5 root=0、L25/L118=128、他は式）。**`mouseover` を読む要素は hud_main_menu.xml に無い**（`grep mouseover` = 0）。HUD は入力を持たない受動表示 `[確定(XML)]`。
- `hud_info_menu.xml` は `image` 9 / `text` 11 で `button` 0。`hud_reticle.xml` は `rect`/`image`（`user2=128` = alpha、`_red/green/blue_stealing`）で `button` 0。
- `hud_main_menu.xml` に `user10`〜`user12`（load door 判定・コンパスの方位フラグ等）はあるが、**button の hover/押下に相当する trait 消費は無い** `[確定(XML)]`。

### (c) 原作 HUD 相当の描画（対応が無い場合）

- 原作 HUD は **XML の `image`（DDS テクスチャ）＋ `rect`（レイアウト）＋ NIF（compass bracket / enemy health bar）** で描かれる。インタラクティブな塗り quad ではない `[確定(XML)]`。
- port 側の HUD（`HUDRenderer` / `UIHudCompass` / `hudStatusDisplay`）は別系統で、ATK/BLK/MAG/F1–F4 の 4 ボタンは **`uiSystem` に registerComponent された port 専用オーバーレイ**。原作 XML に対応物が無い `[ソース]`。

---

## 判定

- 条件1（各ボタンに対応する XML 要素・template/rect/色/alpha の有無）: **対応無し** `[確定(XML)]`。原作 HUD に 4 ボタン相当の要素は存在しない。
- 条件2（各ボタンの `filename` テクスチャ有無）: **4 サイトすべて無し**（`renderer.cpp` に texture setter 0 件）`[確定(ソース)]`。塗りが唯一の背景。
- 条件3（HUD が原作 XML 由来か / port 独自か）: **port 独自** `[確定(ソース)]`＋`[確定(XML)]`。原作 XML に構築元は無く、コードで直接 `new`。
- 条件4（原作で HUD 相当がどう描かれるか）: **DDS 画像＋NIF**（受動表示）`[確定(XML)]`。
- 条件5（HUD 側に hover / 押下の視覚があるか）: 原作 **無し**（`mouseover` 0 件・button 0 件）`[確定(XML)]`。port は `normalColor→pressedColor` と label 白化で代替（port 独自）`[確定(ソース)]`。
- 条件6（陰性対照: template 101 と相違）: **相違**（後述）`[確定(XML)]`。
- 条件7（`#234` ③ への含意）: 共有 `normalColor` 既定（alpha 0、`ui_button.cpp:45`）は HUD には効かない（HUD は自前の `setNormalColor` を持つ）が、**HUD はその塗り seam に依存**している。共有 fill 能力を消すと HUD が無背景化するため、**「chargen 行のみ透明化」は必要かつ十分** `[確定(ソース)]`。

---

## 陰性対照

- **chargen template 101**（`race_sex_menu.xml:296-307`）: 行 rect は `<alpha> 0 </alpha>`（無地）、子は `text`×2 と `image`（`race_template_button_marker` = `dialog_selection_full.dds`、alpha=`255×parent().mouseover`）×2 のみ。塗り quad 無し・marker 有り `[確定(XML)]`（v686 裏取り）。
- **port HUD 4 ボタン**: 塗り（`setNormalColor` alpha 0.6–0.7）有り・marker 無し `[確定(ソース)]`。
- 差分: **塗りの有無が逆、marker の有無も逆**。両者は同じ `UIButton` クラスを使うが、塗り既定の扱いが正反対であることを確認。→ 陰性対照 成立。
- 追加の陰性対照（原作 HUD に button が無いことの確認）: `grep -c '<button' main/hud_main_menu.xml` = **0**、`grep -c mouseover main/hud_main_menu.xml` = **0**。対して `main/stats_menu.xml` / `main/inventory_menu.xml` / `main/magic_menu.xml` / `main/map_menu.xml` は `button` 文字列を含む（`all_xbox_buttons.dds` 等の参照を含むため、テンプレート有無は別途要確認）`[確定(XML)]`。

---

## 未確定

- **原作 HUD にコード側で生成される clickable 要素があるか**は未調査（HUD 更新ルーチン `0x??????` を踏んでいない）。本裁定は「**原作 HUD XML に button が無い**」までを確定とする。HUD 相当の入力がコードで生成される可能性は残る（Ghidra 停止中のため未取得）。否定条件: HUD 更新関数内に button/target 生成呼び出しが見つかれば本裁定の条件3/5 を訂正する。
- `main/*.xml` の `button` 文字列出現（`stats_menu` 等）が実 `<button>` 要素か `all_xbox_buttons.dds` 等の参照のみかは本裁定のスコープ外（v699 側で扱う）。
- port HUD の押下フィードバックが原作準拠か（原作に押下視覚が無い以上、**port 独自の意図的逸脱**である点の明文化）は未裁定。必要なら別番号。
