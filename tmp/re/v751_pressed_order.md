id: v751
title: v751 — chargen タブ行タップのページ遷移と `onTouchDown` の実行順（#225）
claim: 判定式: race_sex_panel.cpp:737 return slot == current_page_ && isRowVisible(row);
status: confirmed
kind: 確定
targets: none
evidence: 未確定
created: 2026-12-08
split: none
claims:
  - {target: -, status: hypothesis, text: "- 取得手段: ソース読み（`git show 6c5bb29f`／現行ファイル）。`app/` は読むだけ・未編集。"}
  - {target: -, status: hypothesis, text: "### 2. pre-#225 の順序（commit `ad1af054`）"}
  - {target: -, status: hypothesis, text: "`git show 6c5bb29f` の差分（DOWN 分枝）が示す実装前の並び:"}
  - {target: -, status: hypothesis, text: "**1 行の断定**: ページ遷移は `onTouchDown` の**前**（pre-#225 の DOWN 処理で `handleClick` が先行し行を `setVisible(false)` に落とす）→ `#225` で **UP へ寄せれば解決**。現行 `6c5bb29f` は DOWN=`onTouchDown`・UP=`handleClick` に分離済みで、press marker は遷移前に立つ。"}
  - {target: -, status: hypothesis, text: "- 実機での現行ビルド（`6c5bb29f` 以降）の marker 描画は本件では再測していない（`tmp/re/v708b_marker_hold_check.md` が座標/ビルド差を [未確定] としている）。本裁定はソース順序の確定であり、実機再現の確認ではない。"}
  - {target: -, status: hypothesis, text: "- 2026-12-08 起票・取得（v751）。`#225`。手段 = ソース読み（`git show 6c5bb29f`＋現行ファイル）のみ。実測・probe なし。"}
  - {target: -, status: hypothesis, text: "- 引用 commit: `6c5bb29f`（`fix(chargen): navigate chargen tabs on release, not press (#225)`、親 `ad1af054`）。"}
値表: claims.tsv#41489-41495, targets.tsv

# v751 — chargen タブ行タップのページ遷移と `onTouchDown` の実行順（#225）

- 目的: タブ行タップで「ページ遷移」と「`onTouchDown`（press marker を立てる）」のどちらが先かを確定し、`#225`（遷移を UP へ寄せる）が受入に足るかを裁定する。
- 取得手段: ソース読み（`git show 6c5bb29f`／現行ファイル）。`app/` は読むだけ・未編集。
- 対象: `app/src/main/cpp/engine/renderer.cpp`・`app/src/main/cpp/ui/race_sex_panel.cpp`・`app/src/main/cpp/ui/race_sex_panel_instantiator.cpp`・`app/src/main/cpp/ui/ui_button.cpp`・`app/src/main/cpp/ui/ui_component.cpp`・`app/src/main/cpp/ui/ui_panel.cpp`。

## 事実

### 1. 行番号付きの順序（現行 = post-#225）

`Renderer::onTouchEvent`（`renderer.cpp:8345`）の chargen パネル分枝。

**TOUCH_DOWN（`action == 0 || 5`、`renderer.cpp:8444`）内**

| # | 行 | 内容 |
|---|---|---|
| 1 | `renderer.cpp:8450` | `const int id = raceSexPanel->hitTestScreen(x, y);` |
| 2 | `renderer.cpp:8451-8467` | toggle id（211/204/214/215）は cycle/step のみ。ページ切替なし |
| 3 | `renderer.cpp:8479` | `button->onTouchDown(x, y, pointerId)` → `pressed` を立てる（`chargenPressedButton`/`chargenPressedId` に記憶）|

**TOUCH_UP（`action == 1 || 3 || 6`、`renderer.cpp:8489`）内**

| # | 行 | 内容 |
|---|---|---|
| 4 | `renderer.cpp:8496` | `const bool releasedInside = chargenPressedButton->onTouchUp(...)` |
| 5 | `renderer.cpp:8497-8498` | `if (action == 1 && releasedInside && chargenPressedId >= 0) raceSexPanel->handleClick(chargenPressedId);` → ここで `current_page_` が変わる |

→ 現行の順序は **hitTest(`8450`) → onTouchDown(`8479`) →〔別イベント UP〕handleClick(`8498`)**。DOWN ではページ切替せず、press marker を立てるだけ。

### 2. pre-#225 の順序（commit `ad1af054`）

`git show 6c5bb29f` の差分（DOWN 分枝）が示す実装前の並び:

```
-                    raceSexPanel->handleClick(id);          // ページ切替が先
                      if (UIComponent* hit = raceSexPanel->widgetForId(id)) {
                          if (auto* button = dynamic_cast<UIButton*>(hit)) {
                              if (button->onTouchDown(x, y, pointerId)) {   // pressed は後
                                  chargenPressedButton = button;
```

→ pre-#225 の順序は **hitTest → handleClick(ページ切替) → onTouchDown**。差分のコメント原文: `Press AFTER handleClick: a tab that navigated on this DOWN is now hidden, and a hidden button never gets the matching TOUCH_UP`。

### 3. 切替後に `isElementVisible` が偽になる条件式

- 判定式: `race_sex_panel.cpp:737` `return slot == current_page_ && isRowVisible(row);`
- 反映: `race_sex_panel_instantiator.cpp:260` `e.widget->setVisible(isElementVisible(e.page_slot, row));`（`setOnLayoutChanged`=`applyLayout()` は `race_sex_panel_instantiator.cpp:232`）
- 切替点: FAMILY `race_sex_panel.cpp:509` `current_page_ = row.target;` / CHAIN(90) `race_sex_panel.cpp:489` `current_page_ = row.next;` / 不一致フォールバック `race_sex_panel.cpp:496` `current_page_ = PAGE_MAIN;`

条件式で書くと、タップ行の所属ページを `e.page_slot`、切替先を `current_page_` として:

```
切替後: e.page_slot != current_page_   (current_page_ は row.target / row.next へ更新)
  ⇒ isElementVisible(e.page_slot, row) == false
  ⇒ e.widget->setVisible(false)          // race_sex_panel_instantiator.cpp:260
```

描画側の遮断（`pressed` が真でも marker が出ない経路）:

- `ui_button.cpp:87` `if (!isVisible()) return;`（`UIButton::render()` 先頭。`137-140` の marker 描画へ到達しない）
- 親側: `ui_panel.cpp:40` `if (!isVisible()) return;` / `ui_component.cpp:293` `if (child && child->isVisible()) child->render();`

`pressed` を立てる側の遮断（pre-#225 で実際に起きた経路）:

- `ui_button.cpp:203` `if (!isVisible() || !enabled) { ... return false; }` → 切替で隠れた後 `onTouchDown` は `false` を返し `pressed` を立てられない。

### 4. `pressed` を立てる箇所 ↔ `ui_button.cpp:137-140`

| 役割 | `path:line` | 内容 |
|---|---|---|
| 起動 | `renderer.cpp:8479` | `button->onTouchDown(x, y, pointerId)` |
| 設定 | `ui_button.cpp:227` | `case UIEventType::TOUCH_DOWN: pressed = true;` |
| 読み | `ui_button.cpp:139` | `const bool markerVisible = isPressed() || tail;`（`isPressed()`=`ui_button.h:43` `return pressed;`）|
| 遮断 | `ui_button.cpp:87` | `if (!isVisible()) return;`（`137-140` より前で return）|

対（`ui_button.cpp:137-140` 引用）:

```
137:	if (markerTexture != 0) {
138:	    const bool tail = (steadyMillis() - pressedAtMs) < MARKER_TAIL_MS;
139:	    const bool markerVisible = isPressed() || tail;
140:	    if (markerVisible) {
```

marker の描画条件 `isPressed()`（`139`）は、`render()` 自体が `87` の可視性ガードで早期 return すると評価されない。ページ切替で widget が `setVisible(false)` になれば `137-140` へ到達しない。

## 判定

- 条件1（`1` の行番号付き順序）: PASS — 現行 `8450`→`8479`→`8498`、pre-#225 は `8450`→`handleClick`→`onTouchDown`。
- 条件2（切替が `onTouchDown` の外か内か）: **外** PASS — 切替は `raceSexPanel->handleClick(`8498`)`（RaceSexPanel のメソッド）で、`UIButton::onTouchDown`/`onEvent`(`ui_button.cpp:202-233`) は `pressed` を立てるだけで `handleClick` を呼ばない。両者は renderer 分枝内の兄弟呼び出し。
- 条件3（`isElementVisible` 条件式）: PASS — `slot == current_page_`（`race_sex_panel.cpp:737`）が切替で偽 → `setVisible(false)`（`race_sex_panel_instantiator.cpp:260`）→ `ui_button.cpp:87` で描画前に return。
- 条件5（前/後の断定）: **前** PASS — pre-#225 は **ページ遷移が `onTouchDown` より前**（同時 DOWN 処理内で `handleClick` が先行）。したがって「ページ遷移が press より先に起きて行が消える」型であり、`#225`（遷移を UP へ寄せる）で解決する。描画順（描いてから隠す）の問題ではない。

**1 行の断定**: ページ遷移は `onTouchDown` の**前**（pre-#225 の DOWN 処理で `handleClick` が先行し行を `setVisible(false)` に落とす）→ `#225` で **UP へ寄せれば解決**。現行 `6c5bb29f` は DOWN=`onTouchDown`・UP=`handleClick` に分離済みで、press marker は遷移前に立つ。

## 陰性対照

- 陰性対照1（静的条件式）: FAMILY の `target == -1` 行（例: Random id 227 / Reset id 228、`race_sex_panel.cpp:503-504`）は `current_page_` を変えない → `isElementVisible(e.page_slot,row)` は真のまま → widget は可視 → `ui_button.cpp:139` の `isPressed()` が描画される。すなわち「pressed が立っても出ない」は全行に成立する一般則ではなく、**ページが変わる行に限る**。条件 `slot == current_page_` が識別子であることを示す。
- 陰性対照2（実測・既存証拠）: `#225` の差分が同梱する `docs/evidence/234/17`（無押下）vs `20`（tab DOWN 保持）＝ 107×80 の marker 差で **DOWN 中はページ不変**（遷移していない）→ 保持中は marker が出る。`17` vs `21`＝ Race ページ（UP で遷移）。`17` vs `19`＝ 0（drag-out 離しで遷移なし）。→ 「ページが変わらなければ marker は出る／UP で初めて変わる」が観測と整合。
- 上記1・2は「行が消えるのはページ遷移が先に走るから」という結論の反証条件（ページ不変の行では marker が出る）を満たし、結論を反証しない。

## 未確認

- `hitTest`/`handleClick` の id 対応表（FAMILY/CHAIN の全行）は本件では未読。切替の有無は `race_sex_panel.cpp:489/509/496` と `505-515` の `target != -1` 判定で確認した範囲に限る。
- 実機での現行ビルド（`6c5bb29f` 以降）の marker 描画は本件では再測していない（`tmp/re/v708b_marker_hold_check.md` が座標/ビルド差を [未確定] としている）。本裁定はソース順序の確定であり、実機再現の確認ではない。
- `#235`（title 枝の早期 return でパネル外タップが title に落ちる件）は別件のため未読（task 指定の禁止事項）。

## 来歴

- 2026-12-08 起票・取得（v751）。`#225`。手段 = ソース読み（`git show 6c5bb29f`＋現行ファイル）のみ。実測・probe なし。
- 引用 commit: `6c5bb29f`（`fix(chargen): navigate chargen tabs on release, not press (#225)`、親 `ad1af054`）。
- 参照: `tmp/re/v701_click_timing.md`（`clicked` は UP=just-released、`FUN_004031E0(0,2)`）・`tmp/re/v686_button_feedback.md`・`tmp/re/v710_marker_vs_rowheight.md`・`docs/evidence/234/`（`17/19/20/21`）。
- `app/` は未編集。commit していない（メインレーン代行）。
