id: v708b
title: v708b — 押下中 tab marker が現行 emulator で画素差 0（切り分け `[未確定]`）
claim: 判定語彙: [確定(実行)] / [確定(コード)] / [未確定]。
status: confirmed
kind: 確定
targets: 0x1200
evidence: 確定, 部分確定, 未確定
part: b
created: 2026-12-08
split: none
claims:
  - {target: 0x1200, status: hypothesis, text: "- 根拠: `[実行]`（emulator-5554, 1920x1200）＋ `[コード]`（`ui_button.cpp`）。"}
  - {target: 725b5f20, status: hypothesis, text: "- `ui_button.cpp:290` `if (markerTexture != 0 || hoverOverlayTexture != 0) { setBackgroundColor(0,0,0,0); return; }` ＝ **marker/overlay 付き行は fill 透明**（#234 ③、`725b5f20` 由来）。"}
  - {target: 725b5f20, status: hypothesis, text: "| `725b5f20` の回帰か | **未確定**。コード上の透過条件（290）・ラベル金（345）・marker 描画（137）はいずれも存在。描画自体が止まっているなら分岐以前（instantiator が marker を付けない／ヒットしない） | §2 | `[未確定]` |"}
  - {target: 725b5f20, status: hypothesis, text: "- **原因の切り分け**（座標 / marker 未装着 / `725b5f20` 回帰）。要: `#225` と同一 APK での再取得、または遷移しない marker 行（Face Random）の安定撮影。"}
値表: claims.tsv#38743-38746, targets.tsv

# v708b — 押下中 tab marker が現行 emulator で画素差 0（切り分け `[未確定]`）

- 対象: **#234 ③**・**t#228**。`v708` の追補（tail とは別の「押下中 marker」検証）。
- 目的: `#225` の証拠（`02` = 5222px、tab DOWN 保持で marker）と矛盾する「2 s 保持でも tab marker の画素差 0」を切り分ける。
- 根拠: `[実行]`（emulator-5554, 1920x1200）＋ `[コード]`（`ui_button.cpp`）。
- 判定語彙: `[確定(実行)]` / `[確定(コード)]` / `[未確定]`。

---

## 事実

### 1. 実機（押下保持の画素差）`[確定(実行)]`

`base`（無押下）と `hold`（DOWN 保持中に screencap）の差分（閾値 40）:

| 座標 | 保持 | hold vs base |
|---|---|---|
| **Race tab (424,283)** | 2.0 s（DOWN 23:41:00.110 → UP 23:41:02.132） | **差分 0（完全同一）** |
| **Race tab (250,302)**（#225 の押下座標） | 3.5 s（DOWN 23:45:55.451 → UP 23:45:58.970） | **差分 0（完全同一）** |
| Face tab → Random (436,534) | — | ページ遷移の過渡で全画面差分（marker 抽出不能） |

- いずれもタッチは受理（`Renderer: === Touch event detected === Action:0/1`）。

### 2. コード（marker 行の押下フィードバック）`[確定(コード)]`

- `ui_button.cpp:290` `if (markerTexture != 0 || hoverOverlayTexture != 0) { setBackgroundColor(0,0,0,0); return; }` ＝ **marker/overlay 付き行は fill 透明**（#234 ③、`725b5f20` 由来）。
- `ui_button.cpp:137-165` marker 描画 `if (markerTexture != 0) { ... if (isPressed() || tail) draw }`。
- `ui_button.cpp:345` `if (normalColor.w == 0.0f) { if (pressed||hovered) drawColor = (0.95,0.88,0.65); }` ＝ 透明行は**ラベル金ハイライト**も出す。
- → marker 行を保持すれば **marker ＋ ラベル金** の 2 つが変わるはず。**画素差 0 はどちらも出ていない**ことを意味する。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| 現行 emulator で tab 保持の画素差 | **0**（(424,283) 2s / (250,302) 3.5s とも） | §1 | `[確定(実行)]` |
| 座標か回帰か | **未確定**。座標は #225 の bbox x[384..490] y[263..342] 内で、#225 の押下座標 (250,302) も再試行済。→ 座標ミスなら両方外すのは不自然 | §1 | `[未確定]` |
| ページ違いか | 撮影時は **Main ページ**（Race/Face/Hair タブ表示）。Race ページではない | §1 | `[確定(実行)]` |
| `725b5f20` の回帰か | **未確定**。コード上の透過条件（290）・ラベル金（345）・marker 描画（137）はいずれも存在。描画自体が止まっているなら分岐以前（instantiator が marker を付けない／ヒットしない） | §2 | `[未確定]` |

- **含意**: 現行 emulator ビルドは `#225` のビルドと**同一でない可能性**（別レーンが `#234` ⑤/v695 を進行中）。画素差 0 の原因は (a) 座標/ページ、(b) marker 未装着、(c) 回帰 のいずれか。**同一 APK での再取得**が必要。

## 陰性対照

- **NC-1（無押下 vs 無押下）**: base 同士は当然 0。→ 保持 0 は「変化なし」を意味する（撮影系の失敗ではない）。
- **NC-2（タッチは届いている）**: logcat に Action:0/1 が記録。→ 「入力が来ていない」ではない。
- **NC-3（遷移しないボタン）**: Face の Random は遷移しないが、Face タブ切替の過渡と重なり抽出不能（再撮影が要る）。

## 未確定

- **原因の切り分け**（座標 / marker 未装着 / `725b5f20` 回帰）。要: `#225` と同一 APK での再取得、または遷移しない marker 行（Face Random）の安定撮影。
- `race_sex_panel_instantiator.cpp` が tab 行に marker を付けているか（現行ビルド）。
- `screenrecord` は当 emulator で空動画（`Video: none`）＝ frame 実測不可（`v708` 追補と同じ計測器不足）。

## 追記（2026-12-08）— drag-claim 仮説の検証 `[確定(コード)]`

- 仮説（ユーザ）: DOWN で無条件に scroll drag が始まり、押下枝に入らない。
- 検証:
  - `beginScrollDrag`（`race_sex_panel.cpp:775`）は `isScrollBarHit`（`:776`）でゲート。
  - `isScrollBarHit`（`:766-773`）は **`itemCount(current_page_) <= SCROLL_VISIBLE` なら `return false`**（`:769`）。Main は 6 項目＝スクロール不能 → **false**。
  - → `renderer.cpp:8449 if (!raceSexPanel->beginScrollDrag(x, y)) { …押下… }` の**押下枝は Main のタブで実行される**。
- → **drag-claim 仮説は [確定負]**。
- 補: タブ行（`ElemType::Button`）には `button->setMarkerTexture(buttonMarkerTex)` が付く（`race_sex_panel_instantiator.cpp:90`）。→ marker 未装着でもない。
- → 画素差 0 の原因は**下流**（`hitTest` がタブ id を返すか／`widgetForId(id)`／`onTouchDown` の戻り／marker の描画）で **[未確定]**。要: ログ 1 行（`hitTestScreen` の戻り id）か、#225 と同一 APK での再取得。

## 追記2（2026-12-08）— 混在ビルド確認と Random 切り分けの保留

- **混在ビルド確認** `[確定]`: `git status -- 'app/src/main/cpp/ui/race_sex_panel*' 'app/src/main/cpp/engine/renderer.cpp'` は**空**（未コミット無し）。→ テスト対象 APK は（`race_sex_panel`/`renderer` については）HEAD と混在していない。`hitTest`/`hitTestScreen` は同一ファイルで、未コミットではない。
- **Random の型** `[確定(コード)]`: `add_button(PAGE_FACE, "Random")`（`race_sex_panel.cpp:187`）＝ `ElemType::Button` → `setMarkerTexture(buttonMarkerTex)` の対象。タブ（201-203, `add_button(PAGE_MAIN, ...)`）と同じ型。
- **Random 切り分け** `[未確定/保留]`: emulator のアプリ PID が **10831 → 14528** に変化（**別レーンが再起動/再インストール**）。Face タブ tap も Random 保持も chargen に届かず（logcat は (720,943) の別タップのみ）。→ **端末が別レーンに占有されている間は切り分け保留**（検証直列ルール）。次手: 端末が空いたら Face ページの Random（(436,534) 目安）を保持して marker の有無を 1 枚撮る。
  - Random で marker が出る → `hitTest` 正常、タブ固有（id 201-203 経路）の問題。
  - 出ない → `hitTestScreen`/`widgetForId`/`onTouchDown` の共通経路。ログ 1 行の価値あり。

## 追記3（2026-12-08）— タブ id 経路のコード精査 `[確定(コード)]`

- `hitTestScreen`（`:627`）→ `hitTest`（`:558-596`）の早期 return は **Done(90) / race_name(10) / `x>=pane_w` / `ey<0` / `row>=itemCount` / Text 行** のみ。**タブ専用の早期 return は無い**。Main のタブ行は `elementIdAt(current_page_, row)` で **201/202/203** を返す。
- DOWN ブロック（`renderer.cpp:8444-8486`）の分岐順: `beginScrollDrag` → `hitTestScreen` → **toggle id（211/204/214/215）のみ toggle 枝** → `else if (id>=0)` → `widgetForId(id)` → `onTouchDown`。**FAMILY/CHAIN の前消費は無い**（renderer の touch 経路に FAMILY/CHAIN 処理自体が無い）。
- → タブ 201-203 は**正しく button 押下枝に到達する**。仮説「タブ id が CHAIN/FAMILY で前消費」は **[確定負]**。
- → 画素差 0 は **id 経路では説明できない**。残候補: `widgetForId(201)` が null / `onTouchDown` が false / marker 描画 / 撮影対象が Panel でない（legacy `UICharacterCreation`）。`[未確定]`。要: Random の 1 枚 or ログ 1 行。

## 追記4（2026-12-08）— `widgetForId` の id マップ検証 `[確定(コード)]`

- 仮説（ユーザ）: `#217 A` で各行に足したラベルが**同じ id** で登録され、`widgetForId(id)` がラベル（`MenuTextComponent`）を返すため `dynamic_cast<UIButton*>` が null になり `onTouchDown` に到達しない。
- 検証:
  - `widgetForId`（`race_sex_panel.cpp:29-35`）= `find_element(id)->widget.get()`（`id==DONE_ID` は `done_widget_`）。`find_element`（`:19-27`）は **`id_to_index_`** を引く。
  - `id_to_index_` を埋めるのは **`add_element`（`:42-56`）のみ**（`id_to_index_[e.id] = idx;`）。ラベルは `e.label_widget`（`race_sex_panel_instantiator.cpp:144-157`）に入り、**`elements_` にも `id_to_index_` にも入れない**（`#217 A` の設計どおり）。
  - さらに、**Button 行（タブ 201-203）はラベルを生成しない**（`instantiator.cpp:144` の条件は `ElemType::Toggle || ElemType::Slider` のみ）。タブは `ElemType::Button`（`:83`）。
- → `widgetForId(201)` は **`e.widget` = `UIButton`（タブ）** を返す。`dynamic_cast<UIButton*>`（`renderer.cpp:8478`）は成功。**仮説は [確定負]**。
- → 画素差 0 の原因は **id マップでもない**。残候補: `onTouchDown` → `onEvent` の `contains(event.x,event.y)`（ボタンの position/size）が false / 撮影対象が Panel でない（legacy `UICharacterCreation`）/ marker 描画。`[未確定]`。

## 追記5（2026-12-08）— 撮影対象と `contains` の静的確認 `[確定(コード)]`

- 仮説（ユーザ）: 動いているのが **Legacy `UICharacterCreation`** なら `hitTest` が −1 を返し、見た目は似たまま押下だけ死ぬ。
- 検証:
  - **`ChargenUi` の既定 = `ChargenUi::None`**（`renderer.h:240`）。New Game 経路は **`setChargenUi(ChargenUi::Panel)`**（`renderer.cpp:5191`、コメントも「Default chargen UI is the RaceSexPanel」）。→ New Game で動くのは **Panel**（= `raceSexPanel`）。**Legacy 仮説は [確定負]**（`chargenpanel` コンソールコマンド `refs.toggleChargenPanel`（`:2037-2041`）は Panel↔Legacy の切替で、既定は Panel。`:2038` のコメント「default Legacy」は**古い**）。
  - `isPanelChargenActive()`（`renderer.h:248`）= `chargenUi_==Panel && raceSexPanel && raceSexPanel->isVisible()`。タッチ DOWN は `renderer.cpp:8440 if (isPanelChargenActive())` に入る（`:8434` の Legacy 枝は別）。
- `contains`（`ui_component.cpp:158-164`）と座標系:
  - `contains` は `getAbsolutePosition()`（= applyLayout が `itemRectDevice` で設定した **device 座標**）±8 px で判定。
  - `hitTestScreen`（`:627`）= `(screen_x - panelOriginX())/layoutScale()` → `hitTest`。`itemRectDevice`（`:648-657`）= `panelOriginX() + canvas.x*layoutScale()`。**両者は同じ `panelOriginX()`／`layoutScale()` を使う** → 座標系は一致。ヒットした点は device でも行 rect の内側（±8 px 以内）→ **`contains` は通る**。→ **canvas/device 取り違え仮説は [確定負]**。
- → 残候補: Button の `onEvent`（`ui_button.cpp:203`）の `!isVisible()`（applyLayout の `isElementVisible`）／marker 描画／**タップ座標が別の行（Text/Slider）に落ちている**。`[未確定]`。

## 追記6（2026-12-08）— marker 描画条件式の実読（tail 単独仮説 `[確定負]`）`[確定(コード)]`

- 仮説（ユーザ）: `MARKER_TAIL_MS`＝DOWN 起点 120 ms のため、描画条件が **tail 単独**なら 2〜3.5 s 保持では窓外で marker も金ハイライトも出ない（症状と一致）。
- 実読（`ui_button.cpp` 現物）:
  - marker（`:137-140`）: `if (markerTexture != 0) { tail = (steadyMillis()−pressedAtMs) < MARKER_TAIL_MS; markerVisible = isPressed() || tail; if (markerVisible) draw; }` → **`isPressed() || tail`**（tail 単独ではない）。
  - Done hover overlay（`:172-174`）: `if (isPressed() || tail) draw;` → 同じ。
  - 金ハイライト（`:345-348`）: `if (normalColor.w == 0.0f) { if (pressed || hovered) drawColor = gold; }` → **`pressed || hovered`**（tail を見ない）。
- → **「tail 単独」仮説は [確定負]**。保持中（2〜3.5 s）は `isPressed()==true` のはずで、marker も金も出る条件。**どちらも出ない = `pressed` が false**。
- → 原因は描画条件ではなく **押下状態が入っていない**側。`onTouchDown`→`onEvent`（`:203`）の早期 return（`!isVisible() || !enabled`）／`contains`（既に [確定負] 追記5）／`hitTestScreen`・`widgetForId`（既に [確定負]）のいずれか。残るは **`!isVisible()`**（applyLayout の `isElementVisible`）or 撮影対象。`[未確定]`。
- → `#225` の証拠（2 s 保持で 5222px）は、条件式上は**現行コードでも成立するはず**。よって「tail 実装前のビルド」ではなく、**`pressed` が立たない別要因**（ビルド差 or 対象差）。

## 追記7（2026-12-08）— `isVisible()` と描画/イベントの対称性 `[確定(コード)]`

- 問い（ユーザ）: (a) `isVisible()` は親を辿るか (b) 行ボタンの `visible` を誰がいつ false にするか (c) `render()` は `visible` を見るか（非対称の有無）。
- 実読:
  - **(a) 親を辿らない**: `UIComponent::isVisible()` = `return visible;`（`ui_component.h:136`）。**自身のフラグのみ**。
  - **(c) `render()` も `visible` を見る（対称）**: `UIComponent::render()` = `if (!visible || !initialized) return;`（`ui_component.cpp:35`）。`renderChildren()` = `if (child && child->isVisible()) child->render();`（`:293`）。`UIButton::render()` = `if (!isVisible()) return;`（`ui_button.cpp:87`）。→ **描画とイベントは同じ `visible` を見る**。**「描画はされるが `onEvent` では弾かれる」非対称は [確定負]**。
  - **(b) `visible` の設定元**: `applyLayout`（`race_sex_panel_instantiator.cpp:260`）= `e.widget->setVisible(isElementVisible(e.page_slot, row))`。`isElementVisible(slot,row)` = **`slot == current_page_ && isRowVisible(row)`**（`race_sex_panel.cpp:736-737`）。→ **ページコンテナは無く、widget 単位の `visible`**。Main のタブ行は `slot==PAGE_MAIN==current_page_` かつ窓内 → **`visible=true`**（描画されている以上 false ではない）。
  - **返り値経路**: `UIButton::onEvent` の `!isVisible() || !enabled` は **早期 `return false`**（`ui_button.cpp:203-214`）。`onTouchDown` = `return onEvent(TOUCH_DOWN,…)`（`:259-262`）。renderer は true のときだけ `chargenPressedButton` を立てる（`renderer.cpp:8479-8482`）。→ **false が返れば押下は入らない**（あなたの指摘どおり）。
- → **`!isVisible()` も [確定負]**（タブは描画＝visible=true）。`!enabled` も既定 true で [確定負]。→ `onEvent` の早期 return 3 条件（visible/enabled/contains）はすべて否定。
- → 残候補: (i) **タップ座標 → 行の対応**（`hitTestScreen` がタブ 201 を返しているか。返っていれば `contains` も通るはず）、(ii) **別 APK での撮影**（別レーン再起動中のビルド）。`[未確定]`。

## 追記8（2026-12-08）— `onTouchEvent` の早期 return（title 枝が chargen ゲートを飛ばす）`[確定(コード)]`

- **ログ位置**: `"=== Touch event detected ==="` は `renderer.cpp:8346` = **`Renderer::onTouchEvent` の最初の行**（座標変換・全ゲートより前）。→ **このログは「renderer がタッチを受け取った」ことしか示さない**。パネル到達の証明にはならない。
- **早期 return の実在**（`renderer.cpp:8417-8430`）:
  ```
  8424  if (showTitleScreen && titleScreen) {
  8425      if (dispatchTitleDialogTouch(x, y, action)) return;
  8428      titleScreen->onTouchEvent(x, y, action);
  8429      return;   // ← ここで抜ける。chargen ゲート(8440)へ到達しない
  8430  }
  8434  if (isLegacyChargenActive()) { ...; return; }
  8440  if (isPanelChargenActive()) { ... 押下 ... }
  ```
- **描画は title パスにもある**: `renderer.cpp:5238-5245`「Character creation overlay on top of title screen」＝ **`showTitleScreen` 真でも `raceSexPanel` を描画**する（`isPanelChargenActive()` のとき）。ゲームパス（`:5832-5838`）にも別に描画。
- → **`showTitleScreen == true` のとき、パネルは「描画されるがタッチは title が消費」する**。= 「ログには座標が出るが panel は押下を受けない」症状と完全一致。
- `showTitleScreen` が false になるのは **New Game でデータ到着後**（`:5183`）。→ 通常の New Game 経路なら false で、chargen ゲートに届く。**この罠にかかるのは、title 画面のまま `chargenpanel` コンソールコマンド等で panel を重ねたとき**（`setChargenUi(Panel)` は `showTitleScreen` を触らない）。
- 修正方向: `onTouchEvent` の title 枝（8424）の**前**に `isChargenUiActive()`（または `isPanelChargenActive()`）を置き、chargen が active なら chargen ゲートへ回す（描画 5238 と対称にする）。

- → **tsumugi `#235` 起票**（2026-12-08）: 本項を欠陥としてチケット化（priority high。対象 `:8424-8430` 早期 return ／ `:5238-5245` 描画。修正方向 = title 枝の前に chargen ゲート＋パネル外は title へ、陰性対照 = パネル外タップで title 反応、関連 `#217`/`#234`/`t#225`）。

### ユーザ 3 点の回答

1. **log にタブ座標の Action 0/1 があるか** → **ある**（`(424,283)` Action 0 @23:41:00.110 / Action 1 @23:41:02.132、`(250,302)` も同様）。ただし §ログ位置のとおり **renderer 到達のみ**を示す。
2. **DOWN→UP の実時間** → **2022 ms**（424,283）/ **3519 ms**（250,302）。`input motionevent DOWN … sleep … UP` で**実保持**。数十 ms ではない。→ 「保持していない」は [確定負]（renderer 視点）。
3. **`input swipe x y x y 2000` での再取得** → **未実施**（端末は並行レーン待ち）。ただし §早期 return が原因なら、保持方法を変えても **title 枝が消費する限り panel には届かない**（= swipe でも出ない可能性）。

## 来歴

- 2026-12-08 起票。emulator-5554 で tab 保持 2 回（座標 2 種）＋ Face/Random。`ui_button.cpp` の透過/ラベル条件を確認。画素差 0、原因は [未確定]。
- 2026-12-08 追記: drag-claim 仮説を `beginScrollDrag`/`isScrollBarHit`/`renderer.cpp:8449` の読みで **[確定負]**。タブは marker 装着済み。原因は下流 [未確定]。
- 2026-12-08 追記2: `race_sex_panel`/`renderer` は未コミット無し（混在否定）。Random は Button 型。端末が別レーンに占有され Random 切り分けは保留。
- 2026-12-08 追記3: タブ id 経路（`hitTest` の早期 return・DOWN 分岐順）を精査し「CHAIN/FAMILY 前消費」を **[確定負]**。原因は id 経路以外で [未確定]。
- 2026-12-08 追記4: `widgetForId` の id マップ（`id_to_index_`）は `add_element` のみが埋め、ラベルは入れない。Button 行はラベル自体を作らない。→ **「ラベルが id を上書き」仮説は [確定負]**。
- 2026-12-08 追記5: `ChargenUi` 既定=None・New Game=Panel（**Legacy 仮説 [確定負]**）。`contains` と `hitTestScreen`/`itemRectDevice` は同じ `panelOriginX`/`layoutScale` を使い座標系一致（**canvas/device 取り違え [確定負]**）。
- 2026-12-08 追記6: marker 条件式 = **`isPressed() || tail`**（tail 単独ではない）／金 = `pressed || hovered`。→ **「tail 単独」仮説 [確定負]**。
- 2026-12-08 追記7: `isVisible()` は**親を辿らない**。`render` も `visible` を見る（非対称 [確定負]）。→ `!isVisible()`/`!enabled`/`contains` [確定負]。
- 2026-12-08 追記8: **`onTouchEvent` は `showTitleScreen && titleScreen` で早期 return（`:8424-8429`）し chargen ゲート（`:8440`）へ届かない**。panel は title パスでも描画（`:5238`）→ **title 重ね時に「描画されるがタッチ死」**。ログは `onTouchEvent` 先頭（`:8346`）で panel 到達を示さない。保持は実 2.0/3.5 s。→ **最有力候補（title 枝の消費）**。`[部分確定]`（showTitleScreen 真での撮影だったかは未確認）。
- 効くチケット: **#234 ③**・**t#228**。`#225` 証拠との矛盾は同一 APK 再取得で解消する見込み。
