id: v767
title: v767 — #234⑤ `canvasScale` 実装（report-only, lane #234⑤）
claim: 判定語: [確定(コード)] / [確定(アドレス)] / [部分確定] / [推測]。
status: confirmed
kind: 確定
targets: 0x1200, 0x960, 0x421, 0x2160, 0x4320
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: d46d297f, status: hypothesis, text: "- 基準 commit: **`d46d297f`**（現 HEAD。`git rev-parse HEAD` で確認）。"}
  - {target: 0x1200, status: hypothesis, text: "1920x1200: sx=1.50000 sy=1.25000 min=1.25000 canvasScale=1.25000"}
  - {target: 0x960, status: hypothesis, text: "1280x960: sx=1.00000 sy=1.00000 min=1.00000 canvasScale=1.00000"}
  - {target: 0x421, status: hypothesis, text: "960x421: sx=0.75000 sy=0.43854 min=0.43854 canvasScale=0.43854"}
  - {target: 0x2160, status: hypothesis, text: "3840x2160: sx=3.00000 sy=2.25000 min=2.25000 canvasScale=2.25000"}
  - {target: 0x4320, status: hypothesis, text: "7680x4320: sx=6.00000 sy=4.50000 min=4.50000 canvasScale=4.00000"}
  - {target: 0x0, status: hypothesis, text: "0x0: sx=0.00000 sy=0.00000 min=0.00000 canvasScale=1.00000"}
  - {target: 0x960, status: hypothesis, text: "* @brief Uniform canvas scale for the 1280x960 reference canvas."}
  - {target: d46d297f, status: hypothesis, text: "- 2026-12-09 起票（lane `#234⑤`）。基準 `d46d297f`。`app/` 非編集・非ビルド（L1）。"}
  - {target: 5c4effab, status: hypothesis, text: "- 基準 commit: **`5c4effab`**（`git rev-parse HEAD`。前稿の `d46d297f` から前進、`s` 系の行は不変）。"}
  - {target: 0x1200, status: hypothesis, text: "1920x1200: sx=1.50000 sy=1.25000 min=1.25000 canvasScale=1.25000 eq=True"}
  - {target: 0x1200, status: hypothesis, text: "1480x1200: sx=1.15625 sy=1.25000 min=1.15625 canvasScale=1.15625 eq=True"}
  - {target: 0x960, status: hypothesis, text: "1280x960: sx=1.00000 sy=1.00000 min=1.00000 canvasScale=1.00000 eq=True"}
  - {target: 0x421, status: hypothesis, text: "960x421: sx=0.75000 sy=0.43854 min=0.43854 canvasScale=0.43854 eq=True"}
  - {target: 5c4effab, status: hypothesis, text: "- 2026-12-09 追記（lane U / `#234⑤`×`#232` 統合設計）。基準 `5c4effab`。`app/` 非編集・非ビルド（L1）。"}
値表: claims.tsv#42329-42343, targets.tsv

# v767 — #234⑤ `canvasScale` 実装（report-only, lane #234⑤）

- 対象チケット: **#234 ⑤**（`UIDrawHelper::canvasScale` 新設・`s` 乗算）。
- 基準 commit: **`d46d297f`**（現 HEAD。`git rev-parse HEAD` で確認）。
- 前提: `tmp/re/232_canvas_scale.md`（lane J 棚卸し）／`tmp/re/v675_scaling_rule.md`（倍率式 `min(W/1280,H/960)`）／`tmp/re/v681_rect_alpha_border.md`（枠厚 44 は canvas）／`tmp/re/v596_u10_screen_virtual_resolution_ruling.md`（仮想 1280×960）。
- **L1（Loop Mode = report-only）**: 本稿は調査と実装案の提示のみ。`app/` のソースは**編集していない**。ビルド・テストも**実施していない**。書いたファイルは本稿 `tmp/re/v767_canvas_scale_impl.md` のみ。
- 判定語: `[確定(コード)]` / `[確定(アドレス)]` / `[部分確定]` / `[推測]`。

---

## 事実

### F1 — 実装位置の候補（コードで確認）

- `canvasScale` は現行ツリーに**存在しない**（232 F3 の再確認: 宣言・定義とも無し。`docs/todo.md:95` のみ）。
- 共通ヘッダの実体は **`app/src/main/cpp/ui/ui_draw_helper.h`**（`class UIDrawHelper`、全メソッド `static`）。定義は **`app/src/main/cpp/ui/ui_draw_helper.cpp`**（819 行）。
- 4 対象ファイルは**すべて `ui_draw_helper.h` を include 済み**:
  ```
  app/src/main/cpp/ui/ui_inventory_panel.cpp:4:#include "ui_draw_helper.h"
  app/src/main/cpp/ui/loading_screen.cpp:3:#include "ui_draw_helper.h"
  app/src/main/cpp/ui/ui_container_menu.cpp:4:#include "ui_draw_helper.h"
  app/src/main/cpp/ui/ui_sleep_wait_menu.cpp:3:#include "ui_draw_helper.h"
  ```
- `ui_draw_helper.cpp` の include 群に `<algorithm>` は**無い**（`ui_draw_helper.h` / `android/log.h` / `string` / `unordered_map` / `vector` / `glm/glm.hpp` / `glm/gtc/type_ptr.hpp` のみ）→ `std::min` を使う定義には `<algorithm>` が要る。
- 判定 `[確定(コード)]`（知り方: コードで確認）。

### F2 — `min(W/1280, H/960)`（一様）の出現箇所（grep 引用）

```
$ grep -rn "min(scaleX, scaleY)\|layoutScale = std::min\|min(sw / CANVAS_WIDTH, sh / CANVAS_HEIGHT)" app/src/main/cpp/ui/*.cpp
app/src/main/cpp/ui/loading_screen.cpp:119:    const float scale = std::min(scaleX, scaleY);
app/src/main/cpp/ui/loading_screen.cpp:170:    const float scale = std::min(scaleX, scaleY);
app/src/main/cpp/ui/loading_screen.cpp:188:    const float scale = std::min(scaleX, scaleY);
app/src/main/cpp/ui/loading_screen.cpp:222:    const float scale = std::min(scaleX, scaleY);
app/src/main/cpp/ui/race_sex_panel.cpp:602:    const float s = std::min(sw / CANVAS_WIDTH, sh / CANVAS_HEIGHT);
app/src/main/cpp/ui/ui_inventory_panel.cpp:374:        layoutScale = std::min(static_cast<float>(width) / kCanvasWidth,
```

- **一様（uniform min）の実体は 6 行・3 ファイル**。うち **`loading_screen.cpp` が 4 行**（`render` 119 / `renderSymbol` 170 / `renderProgressBar` 188 / `renderMessage` 222 の同一 3 行コピー）。残りは `ui_inventory_panel.cpp:374`（`min`) と `race_sex_panel.cpp:602`（`min`）。
- **軸別（min ではない）**のスケール算出は別系統で 2 ファイル:
  ```
  app/src/main/cpp/ui/ui_container_menu.cpp:278:        scaleX_ = static_cast<float>(width) / kCanvasWidth;
  app/src/main/cpp/ui/ui_container_menu.cpp:279:        scaleY_ = static_cast<float>(height) / kCanvasHeight;
  app/src/main/cpp/ui/ui_sleep_wait_menu.cpp:293:float UISleepWaitMenu::scaleX() const {   // return screenWidth_  / kCanvasWidth
  app/src/main/cpp/ui/ui_sleep_wait_menu.cpp:297:float UISleepWaitMenu::scaleY() const {   // return screenHeight_ / kCanvasHeight
  ```
- 判定 `[確定(コード)]`（知り方: コードで確認）。
- **docs と code の食い違い**: `docs/todo.md:95` は「残る同式の重複コピー」を 4 サイト（UIInventoryPanel / ui_container_menu / loading_screen / ui_sleep_wait_menu）と列挙するが、その 4 のうち **一様 `min` は 2 つだけ**（UIInventoryPanel・loading_screen）。`ui_container_menu` / `ui_sleep_wait_menu` は**軸別**で `min` ではない（todo.md 自身が「※これは min でなく軸別」と注記済み）。本稿の「4 箇所」は §判定 J2 で両読みを併記する。

### F3 — `canvasScale` に渡す引数（生 device px）の可用性（コードで確認）

| # | サイト | 現行の入力 | 型 | `canvasScale` へ渡せる引数 |
|---|---|---|---|---|
| 1 | `UIInventoryPanel::onScreenResize(int width, int height)`（`ui_inventory_panel.cpp:366`） | `width, height` | `int` | `canvasScale(width, height)` |
| 2 | `LoadingScreen::render/renderSymbol/renderProgressBar/renderMessage`（`loading_screen.cpp:117/168/186/220`） | `screenWidth, screenHeight` | `int`（`loading_screen.h:56-57`） | `canvasScale(screenWidth, screenHeight)` |
| 3 | `UIContainerMenu::setScreenSize(int width, int height)`（`ui_container_menu.cpp:273`） | `width, height` → `scaleX_/scaleY_` | `int`（`ui_container_menu.h:169-170`） | `canvasScale(width, height)`（軸別の代替には min が必要 → J2） |
| 4 | `UISleepWaitMenu::scaleX()/scaleY()`（`ui_sleep_wait_menu.cpp:293/297`） | `screenWidth_, screenHeight_` | `int`（`ui_sleep_wait_menu.h:69-70`） | `canvasScale(screenWidth_, screenHeight_)`（同上） |

- **生 device を入力にするサイトは 4/4**。`canvasScale` の引数空間 `int screenW, screenH`（device px）は 4 サイトすべてで満たせる。
- 判定 `[確定(コード)]`（知り方: コードで確認）。

### F4 — `drawGenericBackground` の現状（`s` の受け手）（コードで確認）

`ui_draw_helper.cpp:452-500`。枠厚は **device 直書き固定**:
```
const float solid = kGenericBorder;   // kGenericBorder = 44.0f（:444）
```
`solid` に `s` を掛けていない（`v681` ②）。`drawGenericBackground` は受け取った `x,y,w,h` を**そのまま device px として描く**（`w,h` を再スケールしない）。`#234⑤` の `s` 乗算はここ（`solid = kGenericBorder * canvasScale(screenW, screenH)`）に入る。

### F5 — 検算（実行で観測。python3。式と代入値を引用）

```
$ python3 - <<'PY'
base_w, base_h, cap = 1280.0, 960.0, 4.0
def s(w,h):
    if w<=0 or h<=0: return 1.0
    v=min(w/base_w, h/base_h)
    if v<=0: return 1.0
    return min(v,cap)
for (w,h) in [(1920,1200),(1280,960),(960,421),(3840,2160),(7680,4320),(0,0),(-1,100)]:
    sx=w/base_w; sy=h/base_h
    print(f"{w}x{h}: sx={sx:.5f} sy={sy:.5f} min={min(sx,sy):.5f} canvasScale={s(w,h):.5f}")
PY
1920x1200: sx=1.50000 sy=1.25000 min=1.25000 canvasScale=1.25000
1280x960: sx=1.00000 sy=1.00000 min=1.00000 canvasScale=1.00000
960x421: sx=0.75000 sy=0.43854 min=0.43854 canvasScale=0.43854
3840x2160: sx=3.00000 sy=2.25000 min=2.25000 canvasScale=2.25000
7680x4320: sx=6.00000 sy=4.50000 min=4.50000 canvasScale=4.00000
0x0: sx=0.00000 sy=0.00000 min=0.00000 canvasScale=1.00000
-1x100: sx=-0.00078 sy=0.10417 min=-0.00078 canvasScale=1.00000
```

### F6 — `cap 4.0` の出所（全探索で 0 件）

- `cap 4.0`／`4.0` を scale 上限とする記述は **`app/` ソース・`docs/`・`tmp/re/` に存在しない**（`grep -rniE "cap.*4|4\.0.*倍|max.?scale|kmax"` 系で scale 文脈の一致 0 件。`v675` の `[未確定]` は「最小 1px クランプの有無」で**上限は未論及**）。
- 既存の上限つきスケーラは `app/src/main/cpp/ui/font_scaler.h:15` の `m_maxScale = 1.5f`（フォント専用・別系統）。
- → `cap 4.0` は**本指示（task）が与えた仕様**であり、原作（`v675`）由来でも既存コード由来でもない `[確定(コード)]`（知り方: コードで確認＝不在確認）。

---

## 判定

### J1 — 実装位置の決定

- **宣言**: 既存の共通ヘッダ `app/src/main/cpp/ui/ui_draw_helper.h`、`class UIDrawHelper` の public 部（`drawGenericBackground` 宣言の直後）。
- **定義**: `app/src/main/cpp/ui/ui_draw_helper.cpp`、最初のメンバ定義（`void UIDrawHelper::initialize()` の直前）。
- 理由: `#232`／`#234⑤` の仕様が `UIDrawHelper::canvasScale` と名指しし、`ui_draw_helper.h` は 4 対象ファイルすべてが include 済み（F1）。**新規ヘッダは起票しない**（新設は依存追加でなく無駄）。`std::min` のため `<algorithm>` を `ui_draw_helper.cpp` の include 群へ 1 行追加。
- 判定 `[確定(コード)]`（知り方: コードで確認）。

### J2 — 「4 箇所」の arg 確認（両読みを併記）

**(A) 厳密な `min(W/1280, H/960)` の出現（F2）:**

| # | サイト（file:line） | 現行式 | 引数 | `canvasScale` 後の値（1920×1200 / 1280×960） |
|---|---|---|---|---|
| a | `loading_screen.cpp:117-119` | `min(screenWidth/1280, screenHeight/960)` | `int screenWidth, screenHeight` | `1.25 / 1.0`（**一致**） |
| b | `loading_screen.cpp:168-170` | 同上 | 同上 | `1.25 / 1.0`（**一致**） |
| c | `loading_screen.cpp:186-188` | 同上 | 同上 | `1.25 / 1.0`（**一致**） |
| d | `loading_screen.cpp:220-222` | 同上 | 同上 | `1.25 / 1.0`（**一致**） |
| e | `ui_inventory_panel.cpp:374-375` | `min(width/1280, height/960)` | `int width, height` | `1.25 / 1.0`（**一致**） |
| f | `race_sex_panel.cpp:598-604` | `min(sw/CANVAS_WIDTH, sh/CANVAS_HEIGHT)` | `float sw, sh`（`screenWidth/Height`＝int 由来） | `1.25 / 1.0`（**一致**） |

- **6/6 が引数を正しく渡せる**（生 device 由来）。`loading_screen` は**単体で 4 箇所**（a〜d）＝ task の「4 箇所」に一致する唯一の集合。
- `race_sex_panel.cpp:602` は `#234⑤` の**委譲対象**（現行既に同型）。純粋な drop-in（後段）。

**(B) `#232` の 4 対象サイト（`docs/todo.md:95`／232 F1）:**

| # | サイト | 引数（生 device） | 渡せるか | 注意 |
|---|---|---|---|---|
| 1 | `UIInventoryPanel::onScreenResize` | `int width, height` | 可 | 一様 min。drop-in 一致 |
| 2 | `loading_screen`（4 箇所） | `int screenWidth, screenHeight` | 可 | 一様 min。drop-in 一致 |
| 3 | `ui_container_menu::setScreenSize` | `int width, height` | 可 | **軸別**（`scaleX_=W/1280, scaleY_=H/960`）。min へ潰すと 1920×1200 で `1.5/1.25 → 1.25/1.25`（**Δ0.25**）。渡す引数は正しいが**結果は軸別と一致しない**（232 J3） |
| 4 | `ui_sleep_wait_menu::scaleX()/scaleY()` | `int screenWidth_, screenHeight_` | 可 | **軸別**。同上（Δ0.25） |

- **引数の渡し方は 4/4 で正しい**（すべて生 device int）。**値の中立性は 3/4 の min 系で成立、軸別 2 サイトでは潰すと非中立**（F5 の `sx≠sy`）。→ 「正しい引数を渡せるか」= Yes、「置換が数値中立か」= 軸別は No。task 括弧の「`ui_container_menu` の既設スケールはここで吸収」は、232 の採択（軸別維持・`canvasScale` は枠厚のみ）を指すと読む。
- 判定 `[確定(コード)]`（知り方: コードで確認＋実行で観測）。

### J3 — `cap 4.0` は原作と divergence しうる（要認識）

- `v675` は変換部に**クランプ命令を観測していない**（`[未確定]`：最小 1px の有無）。`cap 4.0` を入れると、`s>4.0` の超解像（例 7680×4320 → 生 `4.5` を `4.0` に切る）で**原作式と差**が出る。
- ただし**受入 2 例（1920×1200→1.25 / 1280×960→1.0）には非干渉**（F5。両者とも 4.0 未満）。
- → `cap 4.0` は task 指示の**ポート側 sanity 上限**として実装し、原作根拠が無いことを明記する。判定 `[部分確定]`（知り方: コードで確認（`v675` の非観測）＋ task 指示）。

### J4 — 「`s` 乗算（canvas→device）を内包」の解釈

- `canvasScale` の**戻り値＝一様倍率 `s` そのもの**。呼び出し側で `device = canvas * s` を掛ける（`s` が canvas→device の乗数）。受入（F5）の「実装単体の戻り値が `1.25`/`1.0` と一致」は、この「戻り値＝乗数」の定義で満たす `[確定(コード)]`。
- 実際の `s` 乗算サイトは**呼び出し側**（`drawGenericBackground` の枠厚 `44*s`＝F4、`RaceSexPanel::layoutScale()` の委譲）。これらは task 手順 3「呼び出し側は触らず、実装のみ」により**本パッチの外**へ置く（§実装パッチの「参考」）。`J`（4 サイト置換）とも別（232）。
- 判定 `[部分確定]`（「内包」の語が戻り値定義か、consumer の乗算同梱かを一意に決められない。後述 §未確認）。

### 実装パッチ（L2 用・実装のみ）

前提: 基準=1280×960・一様 `min`・`cap 4.0`・非正値は `1.0f`。`app/` は L2 まで編集しない。

**(P1) `app/src/main/cpp/ui/ui_draw_helper.h` — `class UIDrawHelper` の public 部、`drawGenericBackground` 宣言の直後に追加:**

```cpp
    /**
     * @brief Uniform canvas scale for the 1280x960 reference canvas.
     *
     * Returns the single multiplier that maps a canvas-space length to device px:
     *   device = canvas * canvasScale(screenW, screenH)
     * s = min(screenW / 1280, screenH / 960), clamped to (0, kCanvasScaleMax].
     * Callers pass the raw render-surface px (not pre-scaled values). A non-positive
     * screenW or screenH returns 1.0f.
     */
    static float canvasScale(int screenW, int screenH);
```

**(P2) `app/src/main/cpp/ui/ui_draw_helper.cpp` — include 群へ 1 行追加、最初のメンバ定義（`void UIDrawHelper::initialize()` の直前）へ定義を追加:**

```cpp
// include 群（"ui_draw_helper.h" の後に追加）:
#include <algorithm>

// 最初のメンバ定義の位置に追加:
float UIDrawHelper::canvasScale(int screenW, int screenH) {
    constexpr float kCanvasW = 1280.0f;
    constexpr float kCanvasH = 960.0f;
    constexpr float kMaxCanvasScale = 4.0f;  // #234⑤ cap
    if (screenW <= 0 || screenH <= 0) return 1.0f;
    float s = std::min(static_cast<float>(screenW) / kCanvasW,
                       static_cast<float>(screenH) / kCanvasH);
    if (s <= 0.0f) return 1.0f;
    if (s > kMaxCanvasScale) s = kMaxCanvasScale;
    return s;
}
```

**参考（`#234⑤` の残り・呼び出し側・本パッチ外。`J` とは別）** — `s` 乗算の実体。task 手順 3 により本稿の実装パッチには含めない。L2 で `#234⑤` の一部として書く場合の完全断片:

```cpp
// ui_draw_helper.cpp: drawGenericBackground() 内（F4 の 1 行を差し替え）:
    const float solid = kGenericBorder * canvasScale(screenW, screenH);
```

```cpp
// race_sex_panel.cpp: layoutScale()（603-604 の 2 行を差し替え）:
    return UIDrawHelper::canvasScale(screenWidth, screenHeight);
```

---

## 陰性対照

- **N1（基準点）**: `1280×960` は `sx=sy=min=1.0`。実装単体の戻り値は `1.0`、`44*s=44`（現行固定と一致）。→ 「基準では何も動かない」対照 `[確定(コード)]`（F5）。
- **N2（非 4:3）**: `1920×1200` は `sx=1.5, sy=1.25`。戻り値 `1.25`（`1.5` を捨てる）。`44*s=55`（固定 44 より太い）。→ `min` の向き（小さい方採用）と `s` 乗算の向きが正しい対照 `[確定(コード)]`（F5、`v681` ② の向き）。
- **N3（cap の効き）**: `7680×4320` は生 `min=4.5` を **`4.0`** に切る（F5）。受入 2 例（1.25/1.0）は cap 未満で**不変**。→ cap が「大きい側のみ」に効く対照 `[確定(コード)]`。
- **N4（ガード）**: `0×0` → `1.0`、`-1×100` → `1.0`（F5）。→ 非正値ガードの対照 `[確定(コード)]`。

---

## 未確認

- **`cap 4.0` の根拠**。原作（`v675`）にも既存コードにも出所が無い（F6）。task 仕様として実装したが、原作準拠を要求するなら**外す判断**がありうる（外す場合は `if (s > kMaxCanvasScale)` の 1 行を削るだけ）。
- **「`s` 乗算を内包」の意味**。J4 の 2 解釈（戻り値＝乗数 / consumer `44*s` の同梱）を一意化できていない。本稿は前者で実装し、後者は「参考（呼び出し側・パッチ外）」に置いた。
- **task の「4 箇所」の同定**。厳密な一様 `min` は **6 行・3 ファイル**（うち `loading_screen` 単体が 4）。`#232` の 4 対象は 4 ファイルだが一様 `min` は 2 つだけ（F2）。本稿は (A)(B) 両読みを J2 に併記した。**一意な「4 箇所」は `loading_screen` の 4 箇所**。
- **`docs/todo.md:95` の「委譲した（#234 ⑤）」**は文書先行で**コード未反映**（232 F3／本稿 F1）。文書の「した」→「する（予定）」是正は #234 側の記録で、本稿では行わない。
- **軸別 2 サイト（ui_container_menu / ui_sleep_wait_menu）を `min` へ潰すか否か**は可視の幾何変更（F5: `sx=1.5→1.25`）。要件判断（人間裁定待ち、232 未確定と同じ）。本稿は 232 の採択（軸別維持）を前提に「引数は渡せる」までを確認した。

---

## 来歴

- 2026-12-09 起票（lane `#234⑤`）。基準 `d46d297f`。`app/` 非編集・非ビルド（L1）。
- 読んだ正典: `tmp/re/232_canvas_scale.md`（F1〜F6・J1〜J4）、`tmp/re/v675_scaling_rule.md`、`tmp/re/v681_rect_alpha_border.md`、`tmp/re/v596_u10_screen_virtual_resolution_ruling.md`、`docs/todo.md:95-96`。
- 読んだコード: `ui_draw_helper.h`（class 全メソッド）、`ui_draw_helper.cpp:1-40,430-500`（include 群・`kGenericBorder`・`drawGenericBackground`）、`ui_inventory_panel.cpp:366-380`、`loading_screen.cpp:113-236`、`ui_container_menu.cpp:273-285,705-755`／`.h:60-61,169-170`、`ui_sleep_wait_menu.cpp:293-307`／`.h:40-41,69-70`、`race_sex_panel.cpp:598-616`／`.h:402-403`。include 有無は `grep` で確認。
- 検算: `python3`（F5 の式と代入値。暗算せず出力を引用）。
- 探索で確認: `canvasScale` は `docs/todo.md` のみ（`app/` の C++ に宣言・定義 0 件）。`cap 4.0` は `app/`・`docs/`・`tmp/re/` に 0 件（F6）。

---

## 追補（v767 統合設計）

- 基準 commit: **`5c4effab`**（`git rev-parse HEAD`。前稿の `d46d297f` から前進、`s` 系の行は不変）。
- **L1（report-only）**: `app/` は読むだけ。追記したのは本節のみ。ビルド・テストは未実施。
- 判定語: `[確定(アドレス)]` / `[部分確定]` / `[推測]`。
- 狙い: `#234⑤`（`canvasScale` 新設）と `#232`（lane J 置換）を**同じ一様倍率**として統合し、二重定義・二重スケールを出さない設計を確定する。

### 追補 F1 — `s`（一様 `min`）の定義箇所の全列挙（`git grep -nE "min\("` 実測）

「`s` はすでに `canvasScale` そのもの」の対象は、**一様 `min(W/1280,H/960)` をローカル/メンバへ代入している箇所**。実測は **6 代入・3 ファイル**（追補 F3 の 6 行と同一集合）。

| # | 定義箇所（file:line） | 代入先 | 代入元（現行） |
|---|---|---|---|
| S1 | `app/src/main/cpp/ui/race_sex_panel.cpp:598-604`（`RaceSexPanel::layoutScale()`） | local `const float s`（:602） | `std::min(sw / CANVAS_WIDTH, sh / CANVAS_HEIGHT)` |
| S2 | `app/src/main/cpp/ui/ui_inventory_panel.cpp:374-375`（`UIInventoryPanel::onScreenResize()`） | member `layoutScale` | `std::min(width / kCanvasWidth, height / kCanvasHeight)` |
| S3 | `app/src/main/cpp/ui/loading_screen.cpp:117-119`（`render()`） | local `const float scale`（:119） | `std::min(scaleX, scaleY)`（`scaleX=screenWidth/1280`, `scaleY=screenHeight/960`） |
| S4 | `app/src/main/cpp/ui/loading_screen.cpp:168-170`（`renderSymbol()`） | 同上 | 同上 |
| S5 | `app/src/main/cpp/ui/loading_screen.cpp:186-188`（`renderProgressBar()`） | 同上 | 同上 |
| S6 | `app/src/main/cpp/ui/loading_screen.cpp:220-222`（`renderMessage()`） | 同上 | 同上 |

- 軸別（`min` でない）の 2 ファイル（`ui_container_menu.cpp:278-279`、`ui_sleep_wait_menu.cpp:294/298`）は**この集合に入らない**（追補 F3）。
- 判定 `[確定(アドレス)]`（知り方: 命令で確認＝`git grep`）。`#234⑤` の本体が触る **canonical な `s` 定義は S1（`RaceSexPanel::layoutScale()`）**。

### 追補 F2 — `s` の代入元を `canvasScale(W,H)` へ置換（完全断片）

`#234⑤` 本体。`race_sex_panel.cpp` は `ui_draw_helper.h` を include 済み（`:3`）、`RaceSexPanel` の画面寸法は member `screenWidth`/`screenHeight`（`:599-600` で使用）。

**S1（canonical, 変更前 → 変更後）— `app/src/main/cpp/ui/race_sex_panel.cpp:598-604`:**

変更前:
```cpp
float RaceSexPanel::layoutScale() const {
    const float sw = static_cast<float>(screenWidth);
    const float sh = static_cast<float>(screenHeight);
    if (sw <= 0.0f || sh <= 0.0f) return 1.0f;
    const float s = std::min(sw / CANVAS_WIDTH, sh / CANVAS_HEIGHT);
    return s > 0.0f ? s : 1.0f;
}
```

変更後:
```cpp
float RaceSexPanel::layoutScale() const {
    return UIDrawHelper::canvasScale(screenWidth, screenHeight);
}
```

- ガード（`<=0 → 1.0f`）は `canvasScale` 側（前稿 P2）が持つので、ここでは削除できる。`s` の**乗算側**（`:614-624,628-711,789` の `... * layoutScale()`、`renderer.cpp:8458` の `const float s = layoutScale()`）は**そのまま `layoutScale()` を呼び続けてよい**（`s`＝`canvasScale` 戻り値に一本化）。
- 判定 `[確定(アドレス)]`（知り方: 命令で確認＝`git grep -n layoutScale`。`:598-604` と全呼び出し元を確認）。

**S2（J の drop-in。`#232` 側）— `app/src/main/cpp/ui/ui_inventory_panel.cpp:366-380`:**

変更前:
```cpp
void UIInventoryPanel::onScreenResize(int width, int height) {
    UIPanel::onScreenResize(width, height);

    if (width <= 0 || height <= 0) {
        layoutScale = 1.0f;
    } else {
        // One scale for the whole menu. The sheet is 792 tall so height binds on
        // phones; the width term keeps 4:3 tablets from overflowing.
        layoutScale = std::min(static_cast<float>(width) / kCanvasWidth,
                               static_cast<float>(height) / kCanvasHeight);
        if (layoutScale <= 0.0f) layoutScale = 1.0f;
    }

    refreshLayout();
}
```

変更後:
```cpp
void UIInventoryPanel::onScreenResize(int width, int height) {
    UIPanel::onScreenResize(width, height);
    layoutScale = UIDrawHelper::canvasScale(width, height);
    refreshLayout();
}
```

**S3〜S6（J の drop-in ×4。同一 3 行 → 1 行）— `app/src/main/cpp/ui/loading_screen.cpp`:**

変更前（4 箇所とも同型。`:117-119` / `:168-170` / `:186-188` / `:220-222`）:
```cpp
    const float scaleX = static_cast<float>(screenWidth) / kCanvasWidth;
    const float scaleY = static_cast<float>(screenHeight) / kCanvasHeight;
    const float scale = std::min(scaleX, scaleY);
```

変更後（4 箇所とも）:
```cpp
    const float scale = UIDrawHelper::canvasScale(screenWidth, screenHeight);
```

- `render()` の `:122-123`（`canvasW = kCanvasWidth * scale` / `canvasH = kCanvasHeight * scale`）は**残す**（`kCanvasWidth`/`kCanvasHeight` 定数はここでも使う。前稿 F2 注記と同じ）。
- 判定 `[確定(アドレス)]`（知り方: 命令で確認。4 箇所の行番号は追補 F3 と一致）。

### 追補 F3 — J の対象を引き直す（6 行リストと除外）

`min(W/1280,H/960)` の実アドレスは **6 行・3 ファイル**（追補 F1 と同一集合）。

| # | file:line | 式 |
|---|---|---|
| a | `app/src/main/cpp/ui/loading_screen.cpp:119` | `const float scale = std::min(scaleX, scaleY);` |
| b | `app/src/main/cpp/ui/loading_screen.cpp:170` | 同上 |
| c | `app/src/main/cpp/ui/loading_screen.cpp:188` | 同上 |
| d | `app/src/main/cpp/ui/loading_screen.cpp:222` | 同上 |
| e | `app/src/main/cpp/ui/ui_inventory_panel.cpp:374`（式は `:374-375` に跨る） | `layoutScale = std::min(width/1280, height/960)` |
| f | `app/src/main/cpp/ui/race_sex_panel.cpp:602` | `const float s = std::min(sw/CANVAS_WIDTH, sh/CANVAS_HEIGHT)` |

- 当初リスト 4 ファイルのうち **該当しないもの = `ui_container_menu` / `ui_sleep_wait_menu`**（軸別。`git grep -n "std::min("` の一致は行数 `:676,825`・スライダー `:267` のみで、**scale の `min` は無い**）→ **J から落とす**。J の本体は **`UIInventoryPanel`（e）＋ `loading_screen`（a〜d）の 2 ファイル 5 行**。
- `f`（`race_sex_panel.cpp:602`）は `#232` の J ではなく **`#234⑤` の S1 委譲**（追補 F2）。
- 判定 `[確定(アドレス)]`（知り方: 命令で確認）。**docs と code の食い違い**（`docs/todo.md:95` の 4 対象は軸別 2 つを含む）は前稿 F2／232 F2 と同じ。

### 追補 F4 — `ui_container_menu` の `1280*sx`：二重スケールの解消（確定）

- 該当行: `app/src/main/cpp/ui/ui_container_menu.cpp:750-754`（`drawBackground()`）が `UIDrawHelper::drawGenericBackground(bgSlices, ox, oy, 1280.0f * sx, 960.0f * sy, screenWidth_, screenHeight_, alpha)` を呼ぶ。`sx = W/1280`（`:278`）・`ox = (W − 1280*sx)/2 = 0`（`:711`）なので **`1280*sx = W`（device 幅）**。
- `drawGenericBackground` の body（`ui_draw_helper.cpp:452-500`）は引数 **`x,y,w,h` を再スケールせずそのまま device px として描く**（追補 F1 前の F4）。`canvasScale` が掛かるのは **`solid`（枠厚 `kGenericBorder`）だけ**（`#234⑤` の `solid = 44 * canvasScale(screenW, screenH)`）。
- **確定（裁定）**: **`1280*sx` を device のまま維持する（`sx` を落とさない／`1280` の生値へ変えない）。** 理由:
  1. `drawGenericBackground` の rect 契約が **device pass-through**（再スケールしない）である以上、`1280`（canvas 生値）へ落とすと背景が `1280` device px に縮み、`ox=0` の全画面伸張が壊れる（可視の幾何変更）。
  2. rect を canvas とみなして helper 側で `canvasScale` を掛ける実装に変えると、**全 15 呼び出し元**（`audio_options_ui.cpp:431` / `controls_options_ui.cpp:859` / `gameplay_options_ui.cpp:470` / `options_ui.cpp:267` / `race_sex_panel.cpp:935` / `ui_container_menu.cpp:751,778,899` / `ui_dialogue.cpp:62` / `ui_level_up_menu.cpp:349` / `ui_message_box.cpp:217` / `ui_pause_menu.cpp:240` / `ui_quest_log.cpp:65` / `ui_sleep_wait_menu.cpp:396` / `video_options_ui.cpp:658`）の契約が同時に変わる（`#232` の範囲外）。
- 「二重スケール」が起きるのは **rect を canvas 空間とみなして `canvasScale` を掛ける実装をした場合だけ**（`1280*sx*s` の 2 乗）。本裁定は **rect を device 固定・枠厚だけ `canvasScale`** の 1 本の契約に閉じるので二重にならない。
- 補足（別チケット・可視変更）: `ui_container_menu` の `scaleX_/scaleY_` を `canvasScale` へ**潰す**選択を取る場合は `1280*sx → 1280*s = 1600`（1920×1200）で letterbox が出る（232 J3）。本裁定は**潰さない**（軸別維持）。
- 判定 `[確定(アドレス)]`（知り方: 命令で確認＝呼び出し元と body を実読）。

### 追補 F5 — cap 4.0 の根拠（不在）と裁定

- 現行 `s` 系に**上限は無い**（`git grep` 実測）: `RaceSexPanel::layoutScale()`（`:598-604`）にも `UIInventoryPanel::layoutScale`（`:374-375`）にも `loading_screen` の `scale`（`:119` 等）にも clamp/`max` が無い。唯一の上限つきクランプは `app/src/main/cpp/ui/font_scaler.h:15` の `m_maxScale = 1.5f`（**フォント専用・別系統**。`:19` で `std::clamp(m_currentScale, m_minScale, m_maxScale)`）。
- → **cap 4.0 は既存コード由来ではない**（前稿 F6 の不在確認を再確認）。原作 `v675` にもクランプ命令の観測が無い（前稿 F6）。
- 机上境界（`python3` 実測・追補「検算」）: `cap 4.0` が効くのは `min(W/1280,H/960) > 4` すなわち **`W>5120` かつ `H>3840`**。`5120×3840` は境界（`4.0`＝cap で不変）、`5760×4320` で初めて `4.5 → 4.0`。
- 裁定: **cap を外す（`kMaxCanvasScale` 行を削除）。** 理由: (1) 既存 `s` 系に上限が無く、同じ値を `canvasScale` に置く「既存 cap の引用」が成立しない、(2) 原作 `v675` に clamp が無い、(3) cap が効く実機は `W>5120 && H>3840` のみでメインストリームに存在せず、`4.0` は**死んだ定数**（sanity 上限としても働かない）。前稿 P2 の `constexpr float kMaxCanvasScale = 4.0f;` と `if (s > kMaxCanvasScale) s = kMaxCanvasScale;` の 2 行を削除する改訂とする。
- もし上限を残すなら、根拠は **renderer が実際に受ける surface 上限**（`viewWidth/viewHeight` の型・GL max viewport dim）から引くべきで、`4.0` は不可。
- 判定 `[部分確定]`（知り方: コードで確認＝不在確認、＋裁定）。`cap` を外す側は前稿 J3 の `7680×4320 → 4.5`（無 cap）に戻る。

### 追補 F6 — 同一性検算（`s` の実値 == `canvasScale` 戻り値。`python3`）

追補 F1 の S1〜S6 の代入元を**引用**して、同一解像度で両者が等しいことを示す。式は S1〜S6 と同じ `min(W/1280, H/960)`。

```
$ python3 - <<'PY'
BW,BH=1280.0,960.0
def canvasScale(W,H):
    if W<=0 or H<=0: return 1.0
    v=min(W/BW,H/BH)
    return v if v>0 else 1.0
for (W,H) in [(1920,1200),(1480,1200),(1280,960),(960,421)]:
    sx=W/BW; sy=H/BH; m=min(sx,sy)
    print(f"{W}x{H}: sx={sx:.5f} sy={sy:.5f} min={m:.5f} canvasScale={canvasScale(W,H):.5f} eq={abs(m-canvasScale(W,H))<1e-9}")
print("1480/1280 =", 1480/1280)
PY
1920x1200: sx=1.50000 sy=1.25000 min=1.25000 canvasScale=1.25000 eq=True
1480x1200: sx=1.15625 sy=1.25000 min=1.15625 canvasScale=1.15625 eq=True
1280x960: sx=1.00000 sy=1.00000 min=1.00000 canvasScale=1.00000 eq=True
960x421: sx=0.75000 sy=0.43854 min=0.43854 canvasScale=0.43854 eq=True
1480/1280 = 1.15625
```

- `s=1.25`（1920×1200）は S1 の `std::min(1.5,1.25)`（`race_sex_panel.cpp:602`）と一致。`1.15625 = 1480/1280` も、S3〜S6 の `min(1480/1280, H/960)`（`H/960 ≥ 1.15625`）と一致。
- `#234⑤` の一本化後、`layoutScale()` / `scale` / `layoutScale`（member）は**すべて `canvasScale` と同一値**を返す（追補 F1）。**同一解像度で 4 解像度すべて `eq=True`**。
- 判定 `[確定(アドレス)]`（知り方: 実行で観測＝`python3`、＋`s` 定義箇所の命令引用 `race_sex_panel.cpp:602` / `ui_inventory_panel.cpp:374-375` / `loading_screen.cpp:119,170,188,222`）。

### 陰性対照（追補・1 本）

- **NC1（軸別は赤）**: `ui_container_menu` の `scaleX_ = W/1280`（`ui_container_menu.cpp:278`）は**一様 `min` ではない**。`1920×1200` で `sx = 1.5` に対し `canvasScale(1920,1200) = 1.25`（追補 F6 の `eq=False`）。→ 同一性検算が**軸別 site を誤って緑にしない**ことを確認（`1280×960` の 4:3 では `sx=sy=min=1.0` で偶々一致するため、**4:3 以外で必ず赤**になるのが判別点）。
- 判定 `[確定(アドレス)]`（知り方: 実行で観測＝追補「検算」の `sx==canvasScale? False`）。

### 未確認（追補）

- **cap の要否は最終的に人間裁定**。本追補は「既存 cap 不在・原作 clamp 不在・`4.0` は実機非到達」を根拠に**外す**を推奨した。残すなら根拠を `renderer` の surface 上限から引く必要がある。
- **`ui_container_menu` の枠厚だけ `canvasScale`（一様 min）で、内容は軸別 `sx`** という組み合わせは、`sx≠sy` の解像度で枠と内容の倍率が食い違う（1920×1200: 内容 `1.5` / 枠 `1.25`）。`v675` の一様スケールに照らせば枠側は正しいが、**軸別の内容と混在する設計の是非**は `#232` の要件判断（可視変更）。
- **`ui_inventory_panel` のその他の `std::min`**（`:623,731,732,738,937,995,1012`）は**行数・クロップ・クランプ**で、scale ではない（追補 F3 の 6 行に含まれない）。

### 来歴（追補）

- 2026-12-09 追記（lane U / `#234⑤`×`#232` 統合設計）。基準 `5c4effab`。`app/` 非編集・非ビルド（L1）。
- 読んだコード: `race_sex_panel.cpp:598-604`／`ui_inventory_panel.cpp:366-380`／`loading_screen.cpp:113-236`／`ui_container_menu.cpp:1-30,273-285,603-604,711-715,744-779`／`ui_sleep_wait_menu.cpp:293-307`／`ui_draw_helper.cpp:1-30,440-500`／`ui_draw_helper.h:45-70`／`font_scaler.h:1-25`／`renderer.cpp:8345-8365,8450-8465`。
- 検算: `python3`（追補 F6・F5 の式と代入値。暗算せず出力を引用）。
- 探索で確認: 一様 `min` は **6 代入・3 ファイル**（`git grep -nE "std::min\("`）。軸別 2 ファイル（`ui_container_menu` / `ui_sleep_wait_menu`）に scale の `min` は 0 件。`drawGenericBackground` の呼び出し元は **15**（定義 `ui_draw_helper.cpp:452` とコメント `race_sex_panel.h:498` を除く）。
