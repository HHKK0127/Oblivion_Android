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
