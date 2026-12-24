# t#235 再現 — title 上に描かれた chargen パネルはタッチを受け取らない

- 対象: tsumugi `#235`（`t#235`。旧 ai-todo `#235`＝矢印 DDS とは別）。
- 目的: 「`showTitleScreen` が真のまま `chargenpanel` で RaceSexPanel を重ねた状態」で、パネル行の押下が title 枝に消費され、パネルに届かないことを実測で示す。
- 判定語彙: `[確定(実行)]` / `[確定(コード)]` / `[未確定]`。
- 前提: L1（report-only）。`app/` は変更していない。

---

## 事実

### 0. 環境

| 項目 | 値 | 出所 |
|---|---|---|
| 端末 | `emulator-5554` / `sdk_gphone64_x86_64` | `adb devices` / `getprop ro.product.model` |
| Android | SDK 34 | `getprop ro.build.version.sdk` |
| 画面 | `Physical size: 1920x1200` / `Physical density: 240` / rotation 0 | `wm size` / `wm density` |
| アプリ | `com.example.oblivion` | `applicationId` |

- 注: プロジェクトの実機確認既定は「エミュレータ 1280x960 / 240dpi / rotation 1 固定」だが、今回の実測は **1920x1200 / rotation 0** で行った。入力分岐（title 枝の順序）は解像度非依存だが、矩形値はこの画面のもの。`[未確定]` は末尾に記載。

### 1. title 有効（`showTitleScreen` 真）で RaceSexPanel を重ねる

手順（上から順に実行）:

```sh
adb -s emulator-5554 shell am force-stop com.example.oblivion
adb -s emulator-5554 shell am start -n com.example.oblivion/.MainActivity
# Title screen active を確認した後、デバッグパネル (22,22) → Debug Console (210,169)
adb -s emulator-5554 shell input text chargenpanel
adb -s emulator-5554 shell input keyevent 66      # Enter
adb -s emulator-5554 shell input keyevent 111     # ESC: コンソールを閉じる（開いたままだと GameConsole がタッチを先取りする）
adb -s emulator-5554 shell input tap 1878 42      # デバッグパネルを閉じる
```

状態の確認（ログ原文）:

```
12-08 07:23:34.884 19448 19482 I Renderer: Title screen active (frame 120), titleStarted=0
12-08 07:23:46.063 19448 19482 I Renderer: Title screen active (frame 240), titleStarted=0
```

- `titleStarted=0` かつ title メニュー（`Continue`〜`Exit`）が描画されている → `showTitleScreen` 真。`[確定(実行)]`
- RaceSexPanel の行 `Player` / `Race` / `Face` / `Hair` が title の上に描画されている（`title_on_before_face.png`）。`[確定(実行)]`

### 2. 押下中の画素差（title 有効）

- 座標: `Face` 行の中央 `(360, 407)`（パネル矩形 `x=127..748`, `Face` 行 `y=371..443`）。
- 手順: `input motionevent DOWN 360 407` → 1.5 s 保持中に screencap → `UP`。
- ログ原文:

```
12-08 07:25:05.460 19448 19448 I Renderer: === Touch event detected === ID: 0, Action: 0, Coords: (360.0, 407.0)
12-08 07:25:05.479 19448 19448 I TitleScreen: Menu touch DOWN at (360.0, 407.0), panel pos=(0.0, 0.0), panel size=(1920.0, 1200.0)
12-08 07:25:11.558 19448 19448 I Renderer: === Touch event detected === ID: 0, Action: 1, Coords: (360.0, 407.0)
```

- パネル行の DOWN なのに `TitleScreen: Menu touch DOWN` が出る＝ **title 枝が消費**。`[確定(実行)]`
- 画素差（`title_on_before_face.png` vs `title_on_hold_face.png`、閾値 16、純 Python PNG デコード）:

| 領域 | 差のある画素 / 面積 | 最大差 | 平均差 |
|---|---:|---:|---:|
| Face 行 `(127,371)-(748,444)` | 0 / 45333 | 1 | 0.165 |
| Race 行 `(127,239)-(748,371)` | 0 / 81972 | 8 | 0.229 |
| 全画面 `(0,0)-(1920,1200)` | 0 / 2304000 | 12 | 1.625 |

- Face 行の保持中フィードバック（marker/押下色）は **0 画素**。押しても見た目が変わらない。`[確定(実行)]`

### 3. 陽性対照（title 無効＝通常の New Game 経路）

- title メニューの `New` `(727,930)` をタップして New Game を開始:

```
12-08 07:21:02.626 16378 16378 I TitleScreen: Menu touch DOWN at (727.0, 930.0), panel pos=(0.0, 0.0), panel size=(1920.0, 1200.0)
12-08 07:21:02.785 16378 16378 I TitleScreen: Menu selection: New Game
12-08 07:21:03.205 16378 16378 I Renderer: Game started! Opening character creation (Panel, experimental).
```

- `showTitleScreen` が偽になり、同じ `(360,407)`（この時の Face 行）を 1.5 s 保持:

```
12-08 07:21:30.428 16378 16378 I Renderer: === Touch event detected === ID: 0, Action: 0, Coords: (360.0, 407.0)
12-08 07:21:34.579 16378 16378 I Renderer: === Touch event detected === ID: 0, Action: 1, Coords: (360.0, 407.0)
```

- `TitleScreen` の行は出ない（title 枝に入っていない）。`[確定(実行)]`
- 画素差（`title_off_before_face.png` vs `title_off_hold_face.png`）:

| 領域 | 差のある画素 / 面積 | 最大差 | 平均差 |
|---|---:|---:|---:|
| Face 行 `(127,371)-(748,444)` | 45101 / 45333 | 45 | 44.409 |
| Race 行 `(127,239)-(748,371)` | 6831 / 81972 | 45 | 3.726 |
| 全画面 | 72268 / 2304000 | 46 | 1.472 |
| 右余白 `(1500,150)-(1900,700)` | 0 / 220000 | 0 | 0.0 |

- Face 行が押下色（暗い行）に変わる（`title_off_hold_face.png`）。同じ座標・同じ保持時間で、title 有効時だけ 0 画素＝**描画と入力の非対称**。`[確定(実行)]`

### 4. パネル外のタップ（陰性対照）

- title 有効、パネル外の右余白 `(1750,200)` をタップ:

```
12-08 07:17:15.755 16378 16378 I Renderer: === Touch event detected === ID: 0, Action: 0, Coords: (1750.0, 200.0)
12-08 07:17:15.775 16378 16378 I TitleScreen: Menu touch DOWN at (1750.0, 200.0), panel pos=(0.0, 0.0), panel size=(1920.0, 1200.0)
12-08 07:17:15.811 16378 16378 I Renderer: === Touch event detected === ID: 0, Action: 1, Coords: (1750.0, 200.0)
```

- パネル外は title が反応する（現状の期待どおり。修正後もこの経路は維持する）。`[確定(実行)]`

### 5. コード上の根拠

- `app/src/main/cpp/engine/renderer.cpp:8424-8430`: `if (showTitleScreen && titleScreen) { ... titleScreen->onTouchEvent(x, y, action); return; }` が chargen ゲートより前。
- `app/src/main/cpp/engine/renderer.cpp:8434`: `isLegacyChargenActive()`、`:8440`: `isPanelChargenActive()` は上記 return の後ろなので到達しない。
- `app/src/main/cpp/engine/renderer.cpp:5183`: New Game の data 到着時に `showTitleScreen = false`。`:5192` の `Game started!` はこの経路。
- `app/src/main/cpp/engine/renderer.cpp:5238-5246`: chargen パネルは `showTitleScreen` に関係なく描画される（描画と入力の非対称の出所）。

`[確定(コード)]`

---

## 判定

- 条件1（title 有効でパネル行のタップが title に消費される）: PASS（`TitleScreen: Menu touch DOWN` がパネル行座標で出る）
- 条件2（title 有効でパネル行の保持フィードバックが 0）: PASS（Face 行 0 / 45333 画素）
- 条件3（同じ座標・同じ保持で title 無効時はフィードバックが出る）: PASS（45101 / 45333 画素、最大差 45）
- 条件4（パネル外は title が反応する）: PASS（`(1750,200)` で `Menu touch DOWN`）
- 条件5（`showTitleScreen` の真偽）: PASS（`Title screen active ... titleStarted=0` と title メニュー描画）

---

## 陰性対照

- 同じ `input motionevent` 系列で、title 無効時は同一座標が 45,101 画素変化する。測器（PNG デコード＋閾値 16）が空振りしていない。
- title 有効時の全画面差が最大 12・平均 1.625 なのは背景アニメーション（パーチメント/ロゴの揺れ）で、Face 行に限定すると最大 1・平均 0.165。marker 不在の判定に使える。
- GameConsole を開いたままだと `renderer.cpp:8412-8415` がタッチを先取りし、title にも chargen にも届かない（最初の試行で `TitleScreen` ログが出なかった原因）。ESC で閉じてから測った。

---

## 未確認

- 画面条件が既定の 1280x960 / rotation 1 ではなく 1920x1200 / rotation 0。入力分岐の結論は解像度に依存しないが、矩形値はこの条件のもの。
- 修正（title 枝の前にパネル矩形判定を置き、DOWN で gesture owner をラッチする案）は L1 のため未実装。したがって「修正後に marker が出る」「パネル外タップが title に落ちる」は未確認（本ファイルは修正前の再現のみ）。
- `showTitleScreen` 真のまま `chargenpanel` を重ねた状態は開発用の合成状態であり、通常の New Game 経路（title 無効）では発生しない。

## 修正後検証（2026-12-24 追記）

- 修正 commit `454d3c5f` の後、`emulator-5554`（1280x960 / 240dpi）で受入 3 点を確認した。詳細は `after_fix_t235.md`、ログ `after_fix_t235_log.txt`、画像 `after_fix_before_face.png` / `after_fix_hold_face.png` / `after_fix_panel.png`。
