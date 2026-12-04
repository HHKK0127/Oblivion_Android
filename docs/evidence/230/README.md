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
