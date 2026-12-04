# docs/evidence/230 — `#230` label colour = canon RGB(117,59,33)

このディレクトリには**解像度の違う 2 系統**があります。**混在させない**こと。

| 系統 | デバイス | 解像度 | ファイル | 撮影 |
|---|---|---|---|---|
| emulator | `emulator-5554` | 1920x1200 | `before_race.png` / `after_race.png` / `after_main.png` / `title_after.png` / `logcat-230-*.txt` / `wm-size.txt`（`Physical size: 1920x1200`） / `insets.txt` | 他レーン |
| Echo Show 5 | `192.168.16.157:5555` | 960x480 | `before_main_960x480.png` / `before_race_960x480.png` / `before_hair_960x480.png` / `before_meta.txt` | 当方（2026-12-04） |

## Echo Show 5 の before（当方・2026-12-04）

- **帰属**: `961e495b`（`#229` 背景 ＋ `#231`、`#230` の色変更**前**）でビルド。APK `sha256` と `git rev-parse HEAD` は `before_meta.txt`。
- **手順（3 枚共通）**: `MainActivity` 起動 → `New` → `Main` 撮影 → `Race` ボタン行 → `Race` 撮影 → `Done`（→ `Main`）→ `Hair` ボタン行 → `Hair` 撮影。**フル 960x480、トリミングなし**。`install -r`（`pm clear` なし、BYO データ保持）。
- `before_main_960x480.png` が最重要: **button 行 Race/Face/Hair が写る**（`#230` の劣化点。`#234` ③ の before を兼ねる）。この時点で button 行は `UIButton` 塗り `(0.25,0.25,0.3,0.9)` の上、行ラベル（Toggle/Slider）は `kLabelColor` = `COLOR_PARCHMENT (0.72,0.64,0.49)`。

## after を撮る側へ

- 色変更後（parchment → canon `(117,59,33)`）は、**実機 Echo Show 5・960x480** で、**before と同じ画角・同じ手順**（フルフレーム、トリミングなし、`Main→Race→Done→Hair`）で撮ること。
- **エミュレータ 1920x1200 は不可**（`s≈1.156` でフォント描画も違い、`before_race.png`/`after_race.png` の 1920x1200 は `s=0.5` の実機と比較できない）。960x480 の before と 1920x1200 の after を対にしない。
- `#234` ③（button 塗り削除）後の before は `before_main_960x480.png`（button 行のラベルが潰れる前）。

## `#230` before/after の確定（2026-12-04, emulator-5554 / 1920x1200 / s=1.25）

- **before** = `326a575f`（master）＋ `1608e7c1` の**色のみ revert**（`race_sex_panel_instantiator.cpp` の `kLabelColor` のみ。evidence 追加分は revert から除外）。→ `before_meta_1920x1200.txt`。
- **after** = `326a575f`（master、色 `(117,59,33)` 適用）。→ `after_meta_1920x1200.txt`。APK sha256 は別（`987d95bc…` / `3e038fba…`）。
- `1608e7c1` の**コード変更は `race_sex_panel_instantiator.cpp` 1 本のみ**（色）。残り 8 ファイルは #230 の evidence 追加。
- **フルフレームの外部背景は非決定的**: `race`/`hair` の before/after でパネル外が実測 2 値（例 `(173,174,206)` vs `(181,174,198)`）で一致しない（フレーム依存）。→ **色の比較はパネル矩形内に限定**。フルフレーム（`before_*.png` / `after_*.png`）は raw として残す。
- **クロップ比較**（`x=125..750, y=122..819` → `before_*_panelcrop.png` / `after_*_panelcrop.png`）:

| page | crop diff px | bbox (crop 座標) | crop 左端列（global x=125）diff |
|---|---:|---|---:|
| main | 1771 | x[2..77] y[472..613] | **0** |
| race | 2379 | x[1..115] y[123..262] | **0** |
| hair | 5840 | x[1..161] y[123..612] | **0** |

  - 差分はすべて**ラベル帯**（crop x 1..161 → global x 126..286）に閉じ、**crop 左端列は 0**。
- **`after_*` は `#234` ③ の before を兼ねる**（同じファイルを両チケットから参照し、二重撮影しない）。

## emulator 1920x1200・dx=0 の after（当方・2026-12-04）

- **帰属**: `#237`（dx 撤去）の後。`#231` で surface が 1920x1200（`s=1.25`）になり、`#237` でパネルが左へ 160px 移動した。
- `after_race_dx0.png`（`emulator-5554`, `Pixel_API34`, 1920x1200, フルフレーム）: ラベル色は **`(117,59,33)`**（1765 px）= `#230` canon。`race_background` 左端 88px / Gender toggle box 左端 125px で **dx=0** を確認。
- **用途**: `#234` ③（button 塗り削除）の before。
- `wm-size-dx0.txt` = 面の一次資料（`Physical size: 1920x1200` / `Physical density: 240`）。

> 方針変更（2026-12-04・人間指示）: 以後は**エミュレータ専用**（adb は `-s emulator-5554`、面 1920x1200）。Echo Show 5（960x480）は `adb connect` して fixture の下限確認のみに使う。上の「after を撮る側へ」の Echo 撮影指示はこの変更で不要。
