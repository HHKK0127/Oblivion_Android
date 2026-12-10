# u_port_scroll_850 — port のスクロール実装 全数地図（U レーン、read-only）

[2026-12-10 19:57 JST]

- 目的: 原作スクロール（engine 側 `0x5B6CC4`、入力 `0x2B`、`clicked` 非関与）に対し、port が何でスクロールしているかを `file:line` で全数化する。**修正はしない**。
- 範囲: `app/src/main/cpp`（`third_party/**` 除外）。`app/` `rust/` `tools/` は非編集。
- 走査基点 SHA: `90e47b38119397b8bb9a305d4266642c6a879bb8`（`origin/master` と一致。`git fetch` は `cannot exec 'C:/WINDOWS/System32/OpenSSH/ssh.exe'` で FAIL、refs 比較で一致を確認）。
- 判定語は依頼の 4 語のみ。本レーンは exe を読まないため、`[確定(命令)]` は「該当ソース行の直読」、`[確定(アドレス)(negative)]` は「port ツリーの grep 0 件」を指す。

---

## 事実

### 1. スクロール／リスト操作の全数

ユーザー入力でリスト位置が動く実装は次の 12 系統。`UIButton::pressed` は**どの系統でもスクロール量に使われていない**（押下インジケータのみ）。

| 対象 | 位置 | 入力 | 端クランプ |
|---|---|---|---|
| RaceSexPanel | `ui/race_sex_panel.cpp:771-794` | バー上ドラッグのみ | `:753-760` |
| DebugMenu | `ui/debug_menu.cpp:216-277` | 画面ドラッグ（閾値 10px） | `:1093-1126` |
| ControlsOptionsUI | `ui/controls_options_ui.cpp:730-743` | 上下キャップ／トラックのタップ | `:731,735,741` |
| VideoOptionsUI | `ui/video_options_ui.cpp:509-515` | 上下キャップのタップ | `:430-438` |
| UIInventoryPanel | `ui/ui_inventory_panel.cpp:1078-1125` | マーカードラッグ＋キャップ／レール | `:403,567,584` |
| UIContainerMenu | `ui/ui_container_menu.cpp:541-573` | 十字キーのみ | 選択連動（`:545-570`） |
| UIShop | `ui/ui_shop.cpp:188-199` | 上下ボタン ±1 | `:190-199` |
| UISpellbook | `ui/ui_spellbook.cpp:77-84` | 上下ボタン ±1 | `:78-84` |
| UIQuestLog | `ui/ui_quest_log.cpp:96-100` | 上下ボタン ±1 | `:96-100` |
| QuestUI | `ui/quest_ui.cpp:112-121` | 上下ボタン ±1 | `:113,119-120` |
| TitleScreen（クレジット） | `ui/title_screen.cpp:472` | 時間で自動（入力なし） | なし |
| ModelViewer | `ui/model_viewer.cpp:122-124` | **変更経路なし**（描画時 clamp のみ） | `:124` |

- `UIEventType` に scroll/wheel は無い（`ui/ui_component.h:23-31`）。移動は `TOUCH_MOVE` → `UIComponent::onTouchMove`（`ui/ui_component.h:131`, `ui/ui_component.cpp:78-79,94`）だけ。`onScroll` 相当のイベントは**存在しない** `[確定(アドレス)(negative)]`。
- ホイール／スクロール速度の語彙は 0 件（下記陰性対照）。慣性・フリック・減速は**全系統に無い** `[確定(アドレス)(negative)]`。
- ドラッグで位置が動くのは **RaceSexPanel（バーのみ）／DebugMenu（全面）／UIInventoryPanel（マーカーのみ）** の 3 系統。他はタップ／キー。
- `race_sex_panel.cpp:771-794` は行数換算 `Δy / (ROW_HEIGHT * layoutScale())` を `std::llround` で丸める（`:785,790-791`）。速度を保持するメンバは無く、`endScrollDrag()` はフラグを落とすだけ（`:794`）。
- DebugMenu は閾値超えで「スクロールモード」へ遷移し、押下ボタンの press を解除する（`ui/debug_menu.cpp:251-258`）。これは `UIButton::pressed` が**スクロールに転用されていない**ことの実例。

#### UIButton::pressed の実体

- メンバ: `ui/ui_button.h:117`（`bool pressed;`）、参照 `:43`。
- DOWN で true（`ui/ui_button.cpp:226-233`）、UP で click 発火＋false（`:235-248`）、MOVE は「押したまま」を維持するだけ（`:250-252`）。
- chargen 経路も DOWN で press（`engine/renderer.cpp:8530-8537`）、UP で `handleClick`（`:8548-8552`）。バーを掴んだ場合は DOWN で `beginScrollDrag` が先に true を返し、行の press に進まない（`:8502-8503,8539`）。
- したがって `pressed` は**選択インジケータ／押下表示**であり、スクロール位置の駆動源ではない `[確定(命令)]`。

### 2. スクロール位置の保持先

`_value_scrolled_to` に相当する engine 共通の保持先は**無い** `[確定(アドレス)(negative)]`。各 UI が自前メンバを持つ。

| クラス | メンバ | 型 | 位置 |
|---|---|---|---|
| RaceSexPanel | `scroll_rows_` | int（行） | `ui/race_sex_panel.h:594`（公開 API `:426-430`） |
| RaceSexPanel | `scroll_dragging_` / `scroll_drag_last_y_` / `scroll_drag_accum_px_` / `scroll_drag_start_rows_` | bool/float/float/int | `ui/race_sex_panel.h:599-602` |
| ControlsOptionsUI | `scroll_row_` | int | `ui/controls_options_ui.h:133` |
| VideoOptionsUI | `scroll_row_` | int | `ui/video_options_ui.h:146` |
| UIInventoryPanel | `scrollOffset` | int | `ui/ui_inventory_panel.h:114` |
| UIInventoryPanel | `draggingMarker` | bool | `ui/ui_inventory_panel.h:118` |
| UIContainerMenu | `scrollOffsetContainer_` / `scrollOffsetPlayer_` | int | `ui/ui_container_menu.h:187-188` |
| UIShop | `scrollOffset` | int | `ui/ui_shop.h:111` |
| UISpellbook | `scrollOffset` | int | `ui/ui_spellbook.h:46` |
| UIQuestLog | `scrollOffset` | int | `ui/ui_quest_log.h:36` |
| QuestUI | `scrollOffset` | int | `ui/quest_ui.h:28` |
| UIDialogue | `scrollOffset` | int | `ui/ui_dialogue.h:50` |
| DebugMenu（タブ） | `tabScrollOffset` | float | `ui/debug_menu.h:165` |
| DebugMenu（本文） | `tabContents[].scrollOffset` | float | `ui/debug_menu.h:173` |
| ModelViewer | `scrollOffset` | float | `ui/model_viewer.h:60` |
| GameConsole | `scrollOffset` | float | `ui/game_console.h:347` |
| TitleScreen（クレジット） | `creditsScrollY` | float | `ui/title_screen.h:138` |

- 原作の `user7`（0xFB5、current、読み専用）を trait として保持する経路は無い。`scroll_rows_` は「`race_scroll_bar.user7` 相当」とコメントされるが（`ui/race_sex_panel.h:426,592`）、**float trait ではなく int の C++ メンバ**で、XML 評価器にも渡らない。
- `UIDialogue::scrollOffset` は初期化（`ui/ui_dialogue.cpp:72`）以外に代入が無く、実質 0 固定。`GameConsole::scrollOffset` も初期化（`ui/game_console.cpp:57`）のみ。`ModelViewer::scrollOffset` は描画時 clamp（`ui/model_viewer.cpp:122-124`）だけで、値を変える入力経路が無い。

### 3. race_sex_panel のレース一覧の動かし方

- Race ページの行は **3 つだけ**: Gender トグル 210 / Race トグル 211 / Race Description テキスト 212（`ui/race_sex_panel.cpp:150-156`）。レースを縦に並べた**リストは存在しない**。
- Race 行は `index cycler` で、タップした**左右の半分行**で ±1 する（`ui/race_sex_panel.cpp:837-844`）。端は**クランプではなく wrap**（`:822-835`）。
- renderer は DOWN で id 211 を検出し `cycleRaceFromTap` を直呼びする（`engine/renderer.cpp:8504-8516`）。UP の `handleClick` ではない。
- したがってレース選択は「**タップ（左右半分）で前後**」であり、ドラッグでも縦スクロールでもない `[確定(命令)]`。6 行を超えるレース一覧をドラッグする経路は port に無い。
- ページ切替時は `scroll_rows_ = 0` にリセット（`ui/race_sex_panel.cpp:490,497,510`）。原作の `user7` 共有に対する port の選択で、`user5`（start）は読まない。

### 4. user1/user2（min/max）・user4（jump）・user9（manual step）に相当する概念

canonical 束は `tmp/re/v797_user_traits.md:39-55`（user1=min / user2=max / user3=step / user4=jump / user5=start / user6=marker id / user7=current / user8=可視数 / user9=manual step）。

- **user1/user2（min/max）**: スクロール用の min/max メンバは**無い**。範囲は各所で `[0, max(0, itemCount - visibleRows)]` を匿名に計算する（`ui/race_sex_panel.cpp:754`、`ui/controls_options_ui.cpp:494,735,740`、`ui/video_options_ui.cpp:405,436-437`、`ui/ui_inventory_panel.cpp:481,567,584`）。`Element::min/max`（`ui/race_sex_panel.h:161-162`）は**スライダーの trait** でスクロールとは別 `[確定(命令)]`。
- **user4（jump）**: 部分的な相当あり。`SCROLL_JUMP = 5`（`ui/controls_options_ui.cpp:93`、使用 `:741`）、インベントリのレールクリック ±5（`ui/ui_inventory_panel.cpp:1086-1089`、コメントが `user4 (5)` と明記）。VideoOptionsUI の上下キャップは ±1 のみ（`ui/video_options_ui.cpp:509-515`）、RaceSexPanel は連続ドラッグのみで jump 無し。
- **user9（manual step / lines dragged）**: **無い** `[確定(アドレス)(negative)]`。スクロール位置を数値入力する UI も、ドラッグ行数を manual step として保持するメンバも無い。`ui/ui_inventory_panel.h:38-40` の `InventoryMenu.user9` は**ゴールド行**の意味で、スクロールとは別物。
- **user3（step）**: `SCROLL_STEP = 1`（`ui/controls_options_ui.cpp:92`）、インベントリのキャップ ±1（`ui/ui_inventory_panel.cpp:1087`）。RaceSexPanel は step を持たず連続量。
- **user5（start）/user6（marker id）/user7（current）/user8（可視数）**: user8 のみ相当あり（`ui/race_sex_panel.h:358` の `SCROLL_VISIBLE=6`、`ui/video_options_ui.cpp:36` の `VISIBLE_ROWS=7`）。user6 の動的 marker id は無く、バーは `UIComponent` の矩形（`ui/race_sex_panel_instantiator.cpp:176-182`）。

### 5. vertical_scroll / horizontal_scroll prefab 相当

- `app/src/main/assets` に **XML は 0 本**（`find app/src/main/assets -name '*.xml' | wc -l` = 0）。menus の XML は同梱されておらず、prefab を実行時展開する経路も無い。
- `vertical_scroll` の文字列は**コメント 3 箇所のみ**（`ui/controls_options_ui.cpp:475`、`ui/race_sex_panel_instantiator.cpp:162`、`ui/ui_inventory_panel.cpp:839`）。`horizontal_scroll` は 0 件（`[確定(アドレス)(negative)]`）。
- 再利用可能な `UIScrollBar` クラス／`struct` は**無い** `[確定(アドレス)(negative)]`。スクロールバーはメニューごとに手書き:
  - RaceSexPanel: 矩形 `scrollBarRectDevice()`（`ui/race_sex_panel.cpp:665-675`）、当たり判定 `isScrollBarHit()`（`:762-769`）、widget は素の `UIComponent`（`ui/race_sex_panel_instantiator.cpp:176-182`）。
  - ControlsOptionsUI: `scrollLineRect/scrollTopRect/scrollBottomRect/scrollMarkerRect`（`ui/controls_options_ui.cpp:473-500`）、テクスチャ 6 枚を個別ロード（`:269-274`）。
  - VideoOptionsUI: 同 4 矩形（`ui/video_options_ui.cpp:384-409`）、テクスチャ 5 枚（`:200-204`）。
  - UIInventoryPanel: 定数 `kScrollBar*`（`ui/ui_inventory_panel.cpp:53-58`）、`hitTestScrollBar`（`:536-548`）、テクスチャ 1 枚（`:181`）。
- 結論: prefab 相当は「**メニュー別の手書き矩形＋共有 PNG**」で、`vertical_scroll.xml` の trait 束（min/max/step/jump/start/current/visible/manual）を一括で持つ部品は無い `[確定(命令)]`。

---

## 判定

- 条件1（全数の `file:line` 列挙）: PASS — §1 の 12 系統＋`UIButton::pressed` の実体を `file:line` 付きで列挙。
- 条件2（保持先）: PASS — `_value_scrolled_to` 相当は無く、17 メンバを §2 に列挙。
- 条件3（race 一覧の動かし方）: PASS — タップ左右半分の `index cycler`、wrap、ドラッグ不可（§3）。
- 条件4（user1/2/4/9）: PASS — min/max メンバ無し、jump は部分（controls/inventory の 5）、user9 無し（§4）。
- 条件5（prefab 相当）: PASS — prefab 無し、手書き矩形＋PNG（§5）。
- 依頼背景との照合: port のスクロールは `clicked` を使わない。バーは `beginScrollDrag`、行は press/UP の `handleClick` で分離されている（`engine/renderer.cpp:8497-8559`）。原作の「engine 側 scroll / clicked 非関与」と**同じ分離**になっている `[確定(命令)]`。

## 陰性対照

- 陽性（既知で存在するシンボル）: `beginScrollDrag` = **12 件**（`ui/race_sex_panel.h:437`、`ui/race_sex_panel.cpp:771`、`engine/renderer.cpp:8502`、`tests/race_sex_panel_tests.cpp` 9 件）。grep が実在シンボルを当てることを確認。
- 陽性: `UIButton::pressed` メンバ = `ui/ui_button.h:117`（`bool pressed;`）。
- 陰性（0 件）: `class UIScrollBar` / `struct UIScrollBar` = 0、`onScrollEvent` = 0、`MOUSE_WHEEL` = 0、`_value_scrolled_to` / `value_scrolled_to` = 0、`horizontal_scroll` = 0。
- 陰性の意味: 「scroll イベント型」「ホイール」「専用スクロールバークラス」「engine 共通の保持先」は port に無い。空振りではなく、代替経路（`TOUCH_MOVE`→`onTouchMove`、手書き矩形）が §1/§5 に実在することを併記した。

## 未確認

- 実機でのタッチ挙動（`beginScrollDrag` の当たり判定が指幅で足りるか、93px 行のドラッグ感）は未確認。コード上の経路のみ。
- DebugMenu の閾値 10px（`ui/debug_menu.h:184`）が実機密度で適切かは未確認。
- `video_options_ui` の `VISIBLE_ROWS = 7` はコメントが `VideoMenu.user1` とするが、canonical 束では user1=min。**コメントの trait 対応が canonical と食い違う**（値 7 自体の妥当性は未確認）。
- `race_sex_panel` のスクロールが「バーだけ」で良いのか（原作がリスト面ドラッグを受けるか）は exe 側の未確定事項で、本レーン（port 走査）では判定しない。
- `ModelViewer::scrollOffset` / `UIDialogue::scrollOffset` / `GameConsole::scrollOffset` が将来配線予定か、死にメンバかは未確認（代入経路が無いことだけ確認）。

## 次

- 原作 `0x5B6CC4` の入力 `0x2B` が「バー dragging」か「リスト面 dragging」かを RE 側で確定し、port のバー限定ドラッグと突き合わせる（別レーン）。
- レース一覧を「縦リスト＋バー」にする必要があるかは、原作 RaceSexMenu の `race_template_toggle`（211）がリストか cycler かの裁定待ち。port は cycler 実装（`ui/race_sex_panel.cpp:822-844`）。
- canonical とコメントが食い違う trait 対応（`video_options_ui.cpp:36-39` の user1/user2/user0）を、`v797` の束に合わせて訂正するかは人間判断。
