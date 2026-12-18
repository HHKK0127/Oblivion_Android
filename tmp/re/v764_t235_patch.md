id: v764
title: v764 — t#235 修正パッチ（title 上の chargen パネルがタッチを受け取らない）
claim: 判定語: [確定(アドレス)] / [部分確定] / [推測]。取得は現行ファイルのソース読み。
status: confirmed
kind: 確定
targets: 0x1200, 0x960, 0x1017, 0x1920, 0x421
evidence: 部分確定, 推測
created: 2026-12-09
split: none
claims:
  - {target: 806ef22e, status: hypothesis, text: "- 基準 commit: **`806ef22e`**（HEAD。`806ef22eacd6a7e273ebe27750a1359ead7a4fac`）。基準が動いたら本パッチを再生成する。"}
  - {target: 3ad04c6e, status: hypothesis, text: "- **最終検証（2026-12-09, HEAD `3ad04c6e`）: `git apply --check` = OK**。`git log --oneline 806ef22e..HEAD -- app/src/main/cpp/engine/renderer.cpp` は**空**（`065f1f4e` 以前/以降とも変更 0 件）。→ **陳腐化なし**（再生成不要）。"}
  - {target: 0x960, status: hypothesis, text: "| 1280x960（既定エミュ） | 1.0 | `[100, 600)` | `[130, 830)` |"}
  - {target: 0x1200, status: hypothesis, text: "| 1920x1200（repro_t235） | 1.25 | `[125, 750)` | `[162.5, 1037.5)` |"}
  - {target: 0x421, status: hypothesis, text: "| 960x421（Echo Show 5 相当） | 0.4385 | `[43.85, 263.12)` | `[57.01, 363.99)` |"}
  - {target: 0x1200, status: hypothesis, text: "- repro 実測の面板 `x=127..748`（`docs/evidence/235/repro_t235.md:49`）と整合（導出 `[125,750)` が内包）。`[部分確定]`（repro は 1920x1200。矩形値はその画面のもの）"}
  - {target: 806ef22e, status: hypothesis, text: "### 4. 差分（基準 commit `806ef22e`）`[確定(アドレス)]`"}
  - {target: 0x1920, status: hypothesis, text: "// Physical screen (e.g., 1080x1920) differs from GL viewport (e.g., 1920x1017)."}
  - {target: 0x1200, status: hypothesis, text: "- 既存 repro のパネル外タップ `(1750,200)`（`docs/evidence/235/repro_t235.md:104-109`、title が反応）を導出矩形で判定すると `1920x1200` で x=1750 ≥ 750＝**外**、y=200 ∈ `[162.5,1037.5)` → `inside=False` → `Title` ラッチ → title 枝。修正後も維持される。`[確定(実行)]`"}
  - {target: 0x960, status: hypothesis, text: "- パネル行 `(360,407)`（repro Face 行）は同画面で `inside=True`（x∈[125,750), y∈[162.5,1037.5)）。既定 `1280x960` の bug 証拠座標 `(424,283)`・`(250,302)` も `inside=True`。→ 矩形が陽性側を捕れている。`[確定(実行)]`"}
  - {target: 806ef22e, status: hypothesis, text: "- 2026-12-09 作成（v764）。基準 `HEAD = 806ef22e`。手段 = ソース読み（現行 `renderer.cpp`／`race_sex_panel.cpp/.h`）＋ python 検算＋ `git apply --check`＋ `precheck`。"}
値表: claims.tsv#42301-42311, targets.tsv

# v764 — t#235 修正パッチ（title 上の chargen パネルがタッチを受け取らない）

- 目的: `t#235` の欠陥（title 枝の早期 return が chargen パネルの touch を飲む）を、title 枝の手前でパネル実矩形判定＋ DOWN での gesture owner ラッチで直す。
- 基準 commit: **`806ef22e`**（HEAD。`806ef22eacd6a7e273ebe27750a1359ead7a4fac`）。基準が動いたら本パッチを再生成する。
- **最終検証（2026-12-09, HEAD `3ad04c6e`）: `git apply --check` = OK**。`git log --oneline 806ef22e..HEAD -- app/src/main/cpp/engine/renderer.cpp` は**空**（`065f1f4e` 以前/以降とも変更 0 件）。→ **陳腐化なし**（再生成不要）。
- 対象: `app/src/main/cpp/engine/renderer.cpp`（共用ファイル）。**`app/` は読むだけ・未編集**（L1）。差分は本ファイルにのみ置く。
- 判定語: `[確定(アドレス)]` / `[部分確定]` / `[推測]`。取得は現行ファイルのソース読み。

---

## 事実

### 1. title 枝の現状（行番号付き・原文）`[確定(アドレス)]`

`Renderer::onTouchEvent`（`renderer.cpp:8345`）内。title 枝は `8424-8430`。

```
8417    // The title screen owns the full surface while it is active. Route it before
8418    // the legacy gameplay panels below; several panels are visible by default and
8419    // would otherwise consume a title-menu tap without rendering any visible UI.
8420    // The exception is a dialog the title menu itself opened (Load/Options and the
8421    // Options sub-panels): it is drawn on top of the title, so it has to see the tap
8422    // first (#160 - otherwise the LOAD GAME dialog could only be closed with BACK and
8423    // the title menu behind it never registered a press).
8424    if (showTitleScreen && titleScreen) {
8425        if (dispatchTitleDialogTouch(x, y, action)) {
8426            return;
8427        }
8428        titleScreen->onTouchEvent(x, y, action);
8429        return;
8430    }
```

- `8429 return;` で抜けるため、chargen ゲート（`:8434` legacy / `:8440` panel）へ到達しない。`[確定(アドレス)]`

### 2. chargen ゲートの現状（`8440` 付近）`[確定(アドレス)]`

```
8432    // Mirror the render gate so the panel cannot swallow touches while the
8433    // character creation flow is not active.
8434    if (isLegacyChargenActive()) {
8435        if (action == 0 || action == 5) {
8436            characterCreationUI->onTouchDown(x, y, pointerId);
8437        }
8438        return;
8439    }
8440    if (isPanelChargenActive()) {
8441        // spec §9.7: the scroll bar owns the touch first, so a drag on it never
8442        // falls through to a Done/pane hit. The pane hit uses hitTestScreen,
8443        // which shares the bar's transform.
8444        if (action == 0 || action == 5) {
8445            // #234 item 3: no press survives into a new gesture (also covers the
8446            // scroll-drag case, so no marker lingers while the list is dragged).
8447            chargenPressedButton = nullptr;
8448            chargenPressedId = -1;
8449            if (!raceSexPanel->beginScrollDrag(x, y)) {
8450                const int id = raceSexPanel->hitTestScreen(x, y);
```

- DOWN=`0||5` / MOVE=`2` / UP=CANCEL=`1||3||6`（`:8444`・`:8487`・`:8489`）。UP/CANCEL 枝の末尾は `8503 raceSexPanel->endScrollDrag();`。`[確定(アドレス)]`
- 描画側は title パスにも panel を持つ（`renderer.cpp:5238-5246`「Character creation overlay on top of title screen」）。= **描画されるが title 有効時はタッチ死**。`[確定(アドレス)]`

### 3. パネル矩形の取得方法 `[確定(アドレス)]`

`hitTestScreen`（`race_sex_panel.cpp:627-632`）と**同一の変換**で device 矩形を作る。定数（210/460 等）は焼かない。

| 辺 | 式 | 出所 |
|---|---|---|
| left | `raceSexPanel->panelOriginX()` | `race_sex_panel.cpp:618` |
| right | `left + WINDOW_WIDTH * layoutScale()` | `:598` `:356`(W=500) |
| top | `panelOriginY() + NAME_Y * layoutScale()` | `:623` `:376`(NAME_Y=-65) |
| bottom | `panelOriginY() + (DONE_Y + DONE_HEIGHT) * layoutScale()` | `:623` `:366-367` |

- `panelOriginX = canvasOriginX + PANEL_CANVAS_X*s`（`canvasOriginX`=0、`PANEL_CANVAS_X`=100、`race_sex_panel.cpp:618-621`）。`layoutScale = min(sw/1280, sh/960)`（`:598-604`）。
- span は race_name（窓の上 y=-65）から Done（窓の下 y=591+44）まで＝**操作可能なパネル画素を全部覆う**。`hitTestScreen`/`itemRectDevice` と同じ `panelOriginX`/`layoutScale` なので矩形とヒットが乖離しない。`[確定(アドレス)]`
- 検算（python、`min(sw/1280, sh/960)`）:

| 画面 | s | x 区間 | y 区間 |
|---|---:|---|---|
| 1280x960（既定エミュ） | 1.0 | `[100, 600)` | `[130, 830)` |
| 1920x1200（repro_t235） | 1.25 | `[125, 750)` | `[162.5, 1037.5)` |
| 960x421（Echo Show 5 相当） | 0.4385 | `[43.85, 263.12)` | `[57.01, 363.99)` |

- repro 実測の面板 `x=127..748`（`docs/evidence/235/repro_t235.md:49`）と整合（導出 `[125,750)` が内包）。`[部分確定]`（repro は 1920x1200。矩形値はその画面のもの）

### 4. 差分（基準 commit `806ef22e`）`[確定(アドレス)]`

```diff
--- a/app/src/main/cpp/engine/renderer.cpp
+++ b/app/src/main/cpp/engine/renderer.cpp
@@ -8339,12 +8339,20 @@
 // outlives the gesture; there is a single Renderer.
 static UIButton* chargenPressedButton = nullptr;
 // #225: the id pressed on DOWN, so the page change can fire on UP (the
 // original's clicked edge) only when the release stays inside the button.
 static int chargenPressedId = -1;
 
+// t#235: while the title screen is up the chargen panel can still be drawn on
+// top of it (see the render gate above). A gesture belongs to exactly one of the
+// two surfaces: the panel when DOWN lands in its device rect, the title menu
+// otherwise. The owner is latched on DOWN and held for MOVE/UP/CANCEL so a drag
+// that leaves the surface it started on never jumps to the other mid-gesture.
+enum class TitleChargenOwner { None, Title, ChargenPanel };
+static TitleChargenOwner titleChargenOwner = TitleChargenOwner::None;
+
 void Renderer::onTouchEvent(int pointerId, float x, float y, int action) {
     LOGI("=== Touch event detected === ID: %d, Action: %d, Coords: (%.1f, %.1f)", pointerId, action, x, y);
 
     // Convert physical touch coordinates to GL viewport coordinates.
     // Physical screen (e.g., 1080x1920) differs from GL viewport (e.g., 1920x1017).
     if (viewWidth > 0.0f && viewHeight > 0.0f) {
@@ -8418,18 +8426,63 @@
     // the legacy gameplay panels below; several panels are visible by default and
     // would otherwise consume a title-menu tap without rendering any visible UI.
     // The exception is a dialog the title menu itself opened (Load/Options and the
     // Options sub-panels): it is drawn on top of the title, so it has to see the tap
     // first (#160 - otherwise the LOAD GAME dialog could only be closed with BACK and
     // the title menu behind it never registered a press).
+    // t#235: the chargen panel is drawn on top of the title as well (see the
+    // render gate above), so a tap there must reach it instead of the title menu.
+    // On DOWN the panel's device rect decides the gesture owner (panel / title)
+    // and the choice is latched for the whole gesture, so MOVE/UP go to the same
+    // surface. A DOWN outside the panel keeps the title-first behaviour above.
+    // Acceptance (t#235):
+    //   1. a DOWN on a panel row shows its press marker (the panel owns it);
+    //   2. a DOWN outside the panel still reaches the title menu;
+    //   3. DOWN -> MOVE/UP keeps one owner (the latched surface), and the
+    //      release (UP/CANCEL) clears the latch.
+    bool chargenPanelOwnsTouch = false;
     if (showTitleScreen && titleScreen) {
         if (dispatchTitleDialogTouch(x, y, action)) {
             return;
         }
-        titleScreen->onTouchEvent(x, y, action);
-        return;
+        if (isPanelChargenActive()) {
+            if (action == 0 || action == 5) { // DOWN: latch the gesture owner
+                // Real panel rect from the panel's own transform (panelOriginX/Y
+                // plus layoutScale) - the SAME transform hitTestScreen() uses, so
+                // the rect and the hit test cannot drift; no screen constants are
+                // baked in. The span covers race_name (above the window) through
+                // the Done button (below it), i.e. every interactive panel pixel.
+                const float s = raceSexPanel->layoutScale();
+                const float panel_left = raceSexPanel->panelOriginX();
+                const float panel_right =
+                    panel_left + static_cast<float>(RaceSexPanel::WINDOW_WIDTH) * s;
+                const float panel_top =
+                    raceSexPanel->panelOriginY() +
+                    static_cast<float>(RaceSexPanel::NAME_Y) * s;
+                const float panel_bottom =
+                    raceSexPanel->panelOriginY() +
+                    static_cast<float>(RaceSexPanel::DONE_Y + RaceSexPanel::DONE_HEIGHT) * s;
+                const bool insidePanel =
+                    x >= panel_left && x < panel_right &&
+                    y >= panel_top && y < panel_bottom;
+                titleChargenOwner = insidePanel
+                                        ? TitleChargenOwner::ChargenPanel
+                                        : TitleChargenOwner::Title;
+            }
+            chargenPanelOwnsTouch =
+                (titleChargenOwner == TitleChargenOwner::ChargenPanel);
+        }
+        if (!chargenPanelOwnsTouch) {
+            titleScreen->onTouchEvent(x, y, action);
+            if (action == 1 || action == 6 || action == 3) { // UP or CANCEL: release
+                titleChargenOwner = TitleChargenOwner::None;
+            }
+            return;
+        }
+        // The panel owns this gesture: fall through to the chargen gate below so
+        // the panel row shows its press marker and navigates as usual.
     }
 
     // Mirror the render gate so the panel cannot swallow touches while the
     // character creation flow is not active.
     if (isLegacyChargenActive()) {
         if (action == 0 || action == 5) {
@@ -8498,12 +8551,14 @@
                     raceSexPanel->handleClick(chargenPressedId);
                 }
                 chargenPressedButton = nullptr;
                 chargenPressedId = -1;
             }
             raceSexPanel->endScrollDrag();
+            // t#235: the gesture is finished - drop the owner latch.
+            titleChargenOwner = TitleChargenOwner::None;
         }
         return;
     }
 
     // Modal panels: ContainerMenu, Shop, SleepWaitMenu, LevelUpMenu, QuickKeysMenu,
     // FastTravel, Dialogue — ordered by general-to-specific.
```

---

## 判定

- 条件1（1 の引用＝行番号付き原文）: PASS — title 枝 `8424-8430`、chargen ゲート `8434-8450` を原文引用。`[確定(アドレス)]`
- 条件2（2 の取得＝`hitTestScreen` と同じ `panelOriginX`/`layoutScale` 由来、定数焼きなし）: PASS — 差分は `panelOriginX()`/`panelOriginY()`/`layoutScale()` と panel 公開定数（`WINDOW_WIDTH`/`NAME_Y`/`DONE_Y`/`DONE_HEIGHT`）のみで矩形を作る。`[確定(アドレス)]`
- 条件3（5 の差分＝完全断片）: PASS — `diff` 3 ハンク、`...` 不使用。`git apply --check` = 成功、`python3 scripts/precheck.py` = `OK`（exit 0）。`[確定(実行)]`
- 内部整合（受入 3 点＝差分コメントに明記）: 
  - ①パネル行で marker: DOWN がパネル矩形内 → `TitleChargenOwner::ChargenPanel` → title 枝を抜けて `8440` ゲートへフォールスルー → `8450` `hitTestScreen` → `8479` `onTouchDown`（marker）。`[確定(アドレス)]`
  - ②パネル外は title: DOWN が矩形外 → `Title` ラッチ → `!chargenPanelOwnsTouch` → `8428` `titleScreen->onTouchEvent`。`[確定(アドレス)]`
  - ③owner 一貫: ラッチは DOWN でのみ更新、MOVE/UP はラッチ値を読むだけ。release（UP/CANCEL）で `None`。`[確定(アドレス)]`

### 実装上の裁定（差分の意図）

- **owner 判定は `dispatchTitleDialogTouch` の後に置く**。`#160`（title が開いた Load/Options ダイアログがタップを先に取る）を壊さないため。task の「title 枝の前」は「title がタップを消費する（`titleScreen->onTouchEvent`）前」と解釈した。ダイアログ判定を先に残したほうが差分が小さく、兄弟（`#160`）を壊さない。`[部分確定]`
- 分岐は既存の `8440` ゲートへ**フォールスルー**させ、パネル処理を複製しない（差分 59 行）。`[確定(アドレス)]`
- ラッチは `chargenPressedButton` と同じファイル静的（`renderer.cpp:8340-8343`）に置き、`renderer.h` を触らない。`[確定(アドレス)]`

---

## 陰性対照

- 既存 repro のパネル外タップ `(1750,200)`（`docs/evidence/235/repro_t235.md:104-109`、title が反応）を導出矩形で判定すると `1920x1200` で x=1750 ≥ 750＝**外**、y=200 ∈ `[162.5,1037.5)` → `inside=False` → `Title` ラッチ → title 枝。修正後も維持される。`[確定(実行)]`
- パネル行 `(360,407)`（repro Face 行）は同画面で `inside=True`（x∈[125,750), y∈[162.5,1037.5)）。既定 `1280x960` の bug 証拠座標 `(424,283)`・`(250,302)` も `inside=True`。→ 矩形が陽性側を捕れている。`[確定(実行)]`
- 既定ラッチ `TitleChargenOwner::None`。`isPanelChargenActive()` が偽（通常の title）のときは owner 分岐に入らず、旧挙動（`8428` title）そのまま＝回帰なし。`[確定(アドレス)]`
- precheck は差分適用後の `renderer.cpp` コピーで `OK`（RTTI 名 `?` 落ち・簡体字専用字なし）。`[確定(実行)]`

---

## 未確認

- **ビルド・ホストテスト未実行**（L1。`app/` 未編集、CMake/Gradle 未起動）。差分は `git apply --check` で HEAD 木に適用可の確認まで。`[未確認]`
- **実機/エミュレータでの修正後確認は未実施**。「①marker が出る／②パネル外 title／③owner 一貫」の実行観測は本パッチの受入であって、本便では測っていない（`docs/evidence/235/` は修正前 repro のみ）。`[未確認]`
- `#160` ダイアログが**パネル矩形上に重なる**合成状態（title 有効＋panel 有効＋title ダイアログ表示）での DOWN 優先は、`dispatchTitleDialogTouch` を先に呼ぶことで title 側が勝つ設計だが、その重なり状態での実観測は未実施。`[未確認]`
- マルチタッチ: ラッチは単一（`pointerId` を保持しない）。2 本目の DOWN が第 1 指のラッチを上書きしうる。既存 `chargenPressedButton` も単一前提。2 指同時での owner は未確認。`[未確認]`
- `NAME_Y`/`DONE_Y+DONE_HEIGHT` を矩形の上下端に使うのは、name ラベル（窓上）と Done（窓下）を含めるため。race_scroll_bar の x は `WINDOW_WIDTH` 内（`scrollBarRectDevice` `race_sex_panel.cpp:669-679`）。背景（parchment）の外縁は含めない（title 余白タップを title に残す意図）。この境界の妥当性の実観測は未実施。`[未確認]`

---

## 来歴

- 2026-12-09 作成（v764）。基準 `HEAD = 806ef22e`。手段 = ソース読み（現行 `renderer.cpp`／`race_sex_panel.cpp/.h`）＋ python 検算＋ `git apply --check`＋ `precheck`。
- 前提裁定: `tmp/re/v708b_marker_hold_check.md` 追記8（`title 枝早期 return [確定(コード)]`、`#235` 起票）／`docs/evidence/235/repro_t235.md`（実測 `[確定(実行)]`）。
- 参照: `tmp/re/v751_pressed_order.md`（DOWN/UP 順序）／`tmp/re/v672_scale_0439.md`・`tmp/re/v675_scaling_rule.md`（`panelOriginX`/`layoutScale`）／`race_sex_panel.cpp:618-679`。
- `app/` は未編集。commit していない（メインレーン代行）。成果物は本ファイル 1 点のみ。
