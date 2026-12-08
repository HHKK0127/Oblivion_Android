# #232 canvasScale 集約 — port 側（lane J）調査

対象チケット: **#232**「canvasScale への集約（UIInventoryPanel / ui_container_menu / loading_screen / ui_sleep_wait_menu）」。
関連: **#234 ⑤**（`UIDrawHelper::canvasScale` 新設・`drawGenericBackground`／`RaceSexPanel::layoutScale()` の委譲）／`v675`（スケーリング規則）／`v681`（枠厚 44 の単位）／`v672`（surface 高さ）。

> **L1 制約（Loop Mode = report-only）**: 本レポートは調査と置換案の提示のみ。`app/` のソースは**編集していない**。ビルド・テストも**実施していない**。実際の書換は人間が L2 を明示した後に、本稿の `## 置換案（L2 用）` のスニペットで行う。書いたファイルは本稿 `tmp/re/232_canvas_scale.md` のみ。

判定語: `[確定(コード)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### F1 — 対象 4 ファイルの同定（コードで確認）

| 対象 | ファイル | スケール算出箇所 |
|---|---|---|
| `UIInventoryPanel` | `app/src/main/cpp/ui/ui_inventory_panel.cpp` | `onScreenResize()` :366-380（式 :372-375） |
| `ui_container_menu` | `app/src/main/cpp/ui/ui_container_menu.cpp` | `setScreenSize()` :273-285（式 :278-279） |
| `loading_screen` | `app/src/main/cpp/ui/loading_screen.cpp` | `render()` :117-119 / `renderSymbol()` :168-170 / `renderProgressBar()` :186-188 / `renderMessage()` :220-222 |
| `ui_sleep_wait_menu` | `app/src/main/cpp/ui/ui_sleep_wait_menu.cpp` | `scaleX()` / `scaleY()` :293-299 |

4 ファイルとも `ui_draw_helper.h` を既に include 済み（`ui_inventory_panel.cpp:3` / `ui_container_menu.cpp:4` / `ui_sleep_wait_menu.cpp:3` / `loading_screen.cpp:3`）。

### F2 — 現行式（コードで確認）

- `UIInventoryPanel::onScreenResize`（単一・min）:
  ```
  layoutScale = std::min(static_cast<float>(width) / kCanvasWidth,
                         static_cast<float>(height) / kCanvasHeight);  // 1280 / 960
  ```
- `loading_screen`（単一・min、同一 3 行を **4 箇所**に重複コピー）:
  ```
  const float scaleX = static_cast<float>(screenWidth) / kCanvasWidth;
  const float scaleY = static_cast<float>(screenHeight) / kCanvasHeight;
  const float scale = std::min(scaleX, scaleY);
  ```
- `ui_container_menu::setScreenSize`（**軸別**）:
  ```
  scaleX_ = static_cast<float>(width) / kCanvasWidth;   // 1280
  scaleY_ = static_cast<float>(height) / kCanvasHeight; // 960
  ```
- `ui_sleep_wait_menu::scaleX() / scaleY()`（**軸別**）:
  ```
  scaleX() = static_cast<float>(screenWidth_)  / static_cast<float>(kCanvasWidth);   // 1280
  scaleY() = static_cast<float>(screenHeight_) / static_cast<float>(kCanvasHeight);  // 960
  ```

### F3 — `canvasScale` は現行ツリーに**存在しない**（命令で確認）

- `grep -rn canvasScale` / `git grep` の一致は **`docs/todo.md:94-95` のみ**。C++ ソース・ヘッダに `UIDrawHelper::canvasScale` の宣言も定義も無い。
- `git log -S "canvasScale" -- app/src/main/cpp` = **0 件**（過去に一度もコミットされていない）。
- 作業ツリーを全探索（`/mnt/c/.../Oblivion_Android` と worktree `234-rect-alpha-default` / `before230`、`tmp/`）しても 0 件。
- `RaceSexPanel::layoutScale()`（`race_sex_panel.cpp:598-604`）は**委譲しておらず**、現行は依然インラインの `std::min(sw/CANVAS_WIDTH, sh/CANVAS_HEIGHT)`。
- → `docs/todo.md:95` の「`UIDrawHelper::canvasScale` を新設し…これへ委譲した（#234 ⑤）」は**文書が先行した記述**で、コードは未反映 `[確定(コード)]`。**docs と code の食い違い**（AGENTS「矛盾したら指摘」）。

### F4 — 正典のスケール規則（`v675`。命令＋コードで確認）

- base は 1280x960。倍率は **一様（等方）** で `s = min(W/1280, H/960)`（横長 `H/960` / 縦長 `W/1280`）。`v675` 判定 `[確定(命令)]`。
- 原作の仮想キャンバスは**実画面と同じアスペクト**を持ち（横長: 高さ 960 固定・幅 `960·(W/H)`）、原点は `(0,0)`。**letterbox オフセット `(W − 1280·s)/2` は原作メニュー経路に無い**（`v675` 補1〜補6・恒等式）。
- 枠厚 44 は **canvas 単位**（`v681` 判定 `[確定(XML)+コード]`）→ device 厚 = `44 · s`。
- port の既存 `RaceSexPanel::canvasOriginX()` は `v675` 反映で **0.0f に修正済み**（現行コード :606-610 のコメント参照）。

### F5 — `drawGenericBackground` の現状（コードで確認）

`ui_draw_helper.cpp:452-500`。枠厚は **device 直書き固定**:
```
const float solid = kGenericBorder;   // kGenericBorder = 44.0f（:444）  ← s を掛けていない
```
`v681` §⑤ の修正方針は「`kGenericBorder` に `s` を掛ける」。`s` の出所が `canvasScale(screenW, screenH)`（`#234 ⑤`）。`drawGenericBackground` は受け取った `x,y,w,h` を**そのまま device px として描く**（`w,h` を再スケールしない）。

### F6 — 検算（実行で観測。python3。式と代入値を引用）

```
A 1920x1200: sx=1.5 sy=1.25 min=1.25
   UIInventoryPanel/loading_screen: before=min=1.25 after=canvasScale=1.25 diff=0
   ui_container_menu/sleep_wait: sx before=1.5 after=1.25 diff=0.25 / sy before=1.25 after=1.25 diff=0.0
   background width 1280*sx=1920.0 vs 1280*min=1600.0 diff=320.0
   background height 960*sy=1200.0 vs 960*min=1200.0 diff=0.0
   originX before=(1920-1280*1.5)/2=0.0 after=(1920-1280*1.25)/2=160.0
   border 44(canvas)*1.25 = 55.0 device
   panel 400*sx=600.0 / 360*sy=450.0  ->  *min: 400*1.25=500.0 360*1.25=450.0
B 1280x960: sx=1.0 sy=1.0 min=1.0
   UIInventoryPanel/loading_screen: before=min=1.0 after=canvasScale=1.0 diff=0
   ui_container_menu/sleep_wait: sx before=1.0 after=1.0 diff=0.0 / sy before=1.0 after=1.0 diff=0.0
   background width 1280*sx=1280.0 vs 1280*min=1280.0 diff=0.0
   originX before=0.0 after=0.0
   border 44(canvas)*1.0 = 44.0 device
```

---

## 判定

### J1 — 4 箇所の分類（引数出所 × 出力）

| # | 呼び出し | 現行式 | 引数の出所 | 出力 | 式の型 |
|---|---|---|---|---|---|
| 1 | `UIInventoryPanel::onScreenResize` | `min(w/1280, h/960)` | **生 device**（`width,height`） | 単一 `layoutScale` | min |
| 2 | `loading_screen::render`（他 3 箇所も同型） | `min(sw/1280, sh/960)` | **生 device**（`screenWidth,screenHeight`） | 単一 `scale` | min |
| 3 | `ui_container_menu::setScreenSize` | `w/1280`, `h/960` | **生 device**（`width,height`） | 軸別 `scaleX_`,`scaleY_` | 軸別 |
| 4 | `ui_sleep_wait_menu::scaleX/scaleY` | `sw/1280`, `sh/960` | **生 device**（`screenWidth_,screenHeight_`） | 軸別 2 値 | 軸別 |

- **生 device を入力にする site は 4/4**。`canvasScale` へ渡すべき引数は `int screenW, screenH`（device px）。
- **既スケール値が流れるのは 1 箇所だけ**: `ui_container_menu.cpp:750-752` が `drawGenericBackground(bgSlices, ox, oy, 1280.0f * sx, 960.0f * sy, screenWidth_, screenHeight_, alpha)` に **`1280*sx`（= device 幅 W）** を渡す。`sx = W/1280` なので `1280*sx = W`、`ox = (W − 1280*sx)/2 = 0`（ui_container_menu は**画面全体に伸張**しており letterbox が無い）。
- 判定 `[確定(コード)]`（知り方: コードで確認）。

### J2 — `canvasScale` の期待する引数空間（＃234 ⑤ の仕様＋呼び出し側から確定）

```
static float UIDrawHelper::canvasScale(int screenW, int screenH);
```
- **引数空間 = 生 device px（整数の surface 寸法）**。正規化（0..1）でも、既スケール値でもない。`drawGenericBackground(screenW,screenH)` と `RaceSexPanel::layoutScale` の既存入力と一致する。
- **戻り値 = 単一の一様倍率 `s = min(screenW/1280, screenH/960)`**。`screenW<=0 || screenH<=0` は `1.0f`。base は 1280x960 固定。
- **軸別（sx と sy）は返せない**。2 軸の比 `sx=W/1280`・`sy=H/960` のうち **大きい方（= min の逆）を捨てる**設計。site 1/2 は min なので厳密一致、site 3/4 は軸別なので**潰すと値が変わる**（F6）。
- 判定 `[確定(コード)]`（仕様は `docs/todo.md:95`＋`v675`、呼び出し側は現行コード。知り方: コードで確認＋文書で確認）。
- **注**: この関数は**現行ツリーに未実装**（F3）。移植は `#234 ⑤` 側で行う前提。本稿は L2 で使うスニペットまで。

### J3 — site 3/4 を `canvasScale`（min）へ潰すと数値が変わる

- `1920x1200`: `sx=1.5 → 1.25`（Δ0.25）、背景幅 `1280*sx=1920 → 1280*min=1600`（**Δ320px**）、`originX 0 → 160`。パネル幅も `400*sx=600 → 400*min=500`。
- `1280x960`（4:3）: `sx=sy=min=1.0` で**全一致**。
- → site 1/2 は**完全一致**、site 3/4 は**4:3 以外で不一致** `[確定(コード)]`（知り方: 実行で観測・F6）。
- これは `v675` の「原作は一様スケール・原点(0,0)」と、port の site 3/4（画面全体へ軸伸張）の divergence が表に出たもの。**潰す＝可視の幾何変更**。

### J4 — 実装の現状まとめ

- `canvasScale` は**新設されていない**（F3）。「`#234 ⑤` で委譲済み」は**文書のみ**。→ L2 で移す際の前提条件。
- 判定 `[確定(コード)]`。

---

## 置換案（L2 用）

前提（`#234 ⑤` と同一）: `ui_draw_helper.h` に宣言、`ui_draw_helper.cpp` に定義を追加。
```
// ui_draw_helper.h（class UIDrawHelper 内に追加）
    /** Uniform canvas scale for the 1280x960 reference: min(screenW/1280, screenH/960); <=0 -> 1.0f */
    static float canvasScale(int screenW, int screenH);
```
```
// ui_draw_helper.cpp（末尾の namespace 外へ追加。#include <algorithm> が無ければ追加）
float UIDrawHelper::canvasScale(int screenW, int screenH) {
    if (screenW <= 0 || screenH <= 0) return 1.0f;
    const float s = std::min(static_cast<float>(screenW) / 1280.0f,
                             static_cast<float>(screenH) / 960.0f);
    return s > 0.0f ? s : 1.0f;
}
```

### 置換① UIInventoryPanel（`ui_inventory_panel.cpp:366-380`）— 厳密 drop-in

before:
```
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
after:
```
void UIInventoryPanel::onScreenResize(int width, int height) {
    UIPanel::onScreenResize(width, height);
    layoutScale = UIDrawHelper::canvasScale(width, height);
    refreshLayout();
}
```
- `kCanvasWidth` / `kCanvasHeight`（`ui_inventory_panel.cpp:39-40`）は本関数でのみ使用 → L2 で削除可 `[確定(コード)]`。
- 数値一致: `1920x1200 → 1.25`、`1280x960 → 1.0`（F6）。

### 置換② loading_screen（`loading_screen.cpp:117-119, 168-170, 186-188, 220-222`）— 厳密 drop-in ×4

各所の before（同一 3 行）:
```
    const float scaleX = static_cast<float>(screenWidth) / kCanvasWidth;
    const float scaleY = static_cast<float>(screenHeight) / kCanvasHeight;
    const float scale = std::min(scaleX, scaleY);
```
after（4 箇所とも同じ 1 行に集約）:
```
    const float scale = UIDrawHelper::canvasScale(screenWidth, screenHeight);
```
- `loading_screen.h:75-76` の `kCanvasWidth` / `kCanvasHeight` は **`render()` :122-123（`canvasW = kCanvasWidth * scale`, `canvasH = kCanvasHeight * scale`。`load_in_game_default` オーバーレイの矩形）でも使用** → 置換②では**定数を残す** `[確定(コード)]`（:122-123 は変更しない）。
- 数値一致: `1920x1200 → 1.25`、`1280x960 → 1.0`。

### 置換③ ui_container_menu（`ui_container_menu.cpp:273-285`）— **軸別なので min へ潰さない**（J4/task4 の選択）

**採択: `sx` を落とさず、「`canvasScale` 側で吸収」する（レイアウトは現行維持）。**
- `ui_container_menu` 側の差分は**無し**（`scaleX_`/`scaleY_` も `1280.0f * sx` も維持）。
- `canvasScale` は `drawGenericBackground` の**枠厚 44 の算出にだけ**効く（`#234 ⑤` の `solid = kGenericBorder * canvasScale(screenW, screenH)`）。渡す rect は device px のまま再スケールしない。
- 理由（J3/F6）:
  - ui_container_menu は `1280*sx = W`・`ox=0` の**全画面伸張**。`canvasScale` は min なので `1920x1200` では `1280*min=1600`（**320px 狭い**）→ 左右に letterbox の隙間が出る。現行に無い幾何変更で、#232（重複除去）の範囲を超える**可視の変更**。
  - `canvasScale` は**軸別を返せない**ため、`scaleX_≠scaleY_` の site 3 は**数値中立な置換が存在しない**。
  - `1280*sx` は「既にスケール済みの device 値」であり、`drawGenericBackground` が入力 rect を再スケールしない契約（F5）と整合する。ここで `sx` を落とす（=`1280` を渡す）と、ヘルパ側で scale を掛け直す設計変更が必要になり、**全呼び出し元の契約が変わる**（#232 の範囲外）。
- 代替案（採択しない・別チケット向け。可視変更なので L2 でも before/after 必須）:
  ```
  // ui_container_menu.cpp:278-279
  -        scaleX_ = static_cast<float>(width) / kCanvasWidth;
  -        scaleY_ = static_cast<float>(height) / kCanvasHeight;
  +        const float s = UIDrawHelper::canvasScale(width, height);
  +        scaleX_ = s;
  +        scaleY_ = s;
  ```
  この場合 `originX()`（:710-711）が `(W − 1280·s)/2 ≠ 0` になり、`drawBackground`（:750-752）の幅も `1280*sx=W → 1280*s` に狭まる。**可視の幾何変更**。

### 置換④ ui_sleep_wait_menu（`ui_sleep_wait_menu.cpp:293-299`）— **軸別なので min へ潰さない**

**採択: 現行維持（`canvasScale` へは潰さない）。** 理由は置換③と同一（`400*sx=600 → 400*min=500`、`originX 0 → 160`。J3/F6）。
- 代替案（採択しない・別チケット向け。可視変更）:
  ```
  float UISleepWaitMenu::scaleX() const {
  -    return static_cast<float>(screenWidth_) / static_cast<float>(kCanvasWidth);
  +    return UIDrawHelper::canvasScale(screenWidth_, screenHeight_);
  }
  float UISleepWaitMenu::scaleY() const {
  -    return static_cast<float>(screenHeight_) / static_cast<float>(kCanvasHeight);
  +    return UIDrawHelper::canvasScale(screenWidth_, screenHeight_);
  }
  ```

### task5 — 1920x1200/s=1.25 と 1280x960/s=1.0 の机上一致（式と代入値）

`1280x960 → 1280x960`（base なので `s=1.0`）と `1920x1200 → s=min(1.5,1.25)=1.25`。

| site | 置換前 | 置換後（採択） | `1920x1200` | `1280x960` |
|---|---|---|---|---|
| ① UIInventoryPanel | `min(w/1280,h/960)` | `canvasScale(w,h)` | `1.25`＝`1.25` **一致** | `1.0`＝`1.0` **一致** |
| ② loading_screen | `min(sw/1280,sh/960)` | `canvasScale(sw,sh)` | `1.25`＝`1.25` **一致** | `1.0`＝`1.0` **一致** |
| ③ ui_container_menu | `sx=1.5,sy=1.25` | 現行維持（`sx`,`sy`） | `1.5/1.25`＝`1.5/1.25` **一致**（無変更） | `1.0/1.0` **一致** |
| ④ ui_sleep_wait_menu | `sx=1.5,sy=1.25` | 現行維持（`sx`,`sy`） | `1.5/1.25` **一致**（無変更） | `1.0/1.0` **一致** |

- **採択案では 4/4 が両解像度で数値一致**する（site 3/4 は無変更なので自明一致）。
- 参考（採択しない「min へ潰す」案の非一致）: `1920x1200` で site 3/4 は `sx: 1.5→1.25`、背景幅 `1920→1600`、`originX 0→160`。`1280x960`(4:3) では全一致。
- 式: `s = min(W/1280, H/960)`、`sx = W/1280`、`sy = H/960`。代入: `(1920/1280, 1200/960)=(1.5,1.25)`、`(1280/1280, 960/960)=(1.0,1.0)`。

---

## 未確定

- `canvasScale` の**実装が現行ツリーに無い**（F3）。本稿の置換①〜④は `#234 ⑤` が同契約（`static float canvasScale(int,int)`、min、base 1280x960）で実装されることを前提とする。**契約が違えば置換案は再計算が必要**。
- site 3/4 を `canvasScale`（min）へ潰すか否かは**要件判断**（可視の幾何変更）。本稿は「潰さない」を採択したが、`v675` の正典（一様スケール・原点(0,0)）へ寄せるなら別チケットで device before/after を取る必要がある。人間裁定待ち。
- `docs/todo.md:95` の「委譲した（`#234 ⑤`）」が**コード未反映**であることの是正（文書の「した」→「予定」）は本稿では行っていない（#234 側の記録）。
- `ui_container_menu` が `originX=0` で全画面伸張する設計自体が `v675` の原作（仮想キャンバスが画面アスペクトに一致）を port の 1280x960 固定で近似したものか、意図的な port 独自設計かは**コメントに根拠が無く未確認**。

---

## 来歴

- 2026-12-08 起票（lane J / #232）。`app/` 非編集・非ビルド（L1）。
- 読んだ正典: `docs/todo.md:94-95`（#232 ノート）、`tmp/re/v675_scaling_rule.md`、`tmp/re/v681_rect_alpha_border.md`、`tmp/re/v672_scale_0439.md`。
- 読んだコード: `ui_inventory_panel.cpp:366-380`、`loading_screen.cpp:113-236`、`ui_container_menu.cpp:273-285,598-606,710-716,718-755`、`ui_sleep_wait_menu.cpp:293-307,377-509`、`ui_draw_helper.cpp:452-500`、`race_sex_panel.cpp:598-610`、各 `.h`。
- 検算: `python3`（F6 の式と代入値。暗算せず出力を引用）。
- 探索で確認: `canvasScale` は `docs/todo.md` のみ（`git log -S` = 0 件、worktree `234-rect-alpha-default` / `before230` も 0 件）。

---

台帳追記用（1 行）: `#232 lane J = #234⑤ の UIDrawHelper::canvasScale(screenW,screenH)=min(base 1280x960) は未実装（docs/todo.md:95 のみ）。4 site 中 UIInventoryPanel::onScreenResize/loading_screen(min形) は drop-in 一致、ui_container_menu/ui_sleep_wait_menu(軸別) は 1920x1200 で 1280*sx=1920 vs 1280*min=1600 ゆえ潰さず維持（canvasScale 側は drawGenericBackground の枠厚44のみ吸収）。`
