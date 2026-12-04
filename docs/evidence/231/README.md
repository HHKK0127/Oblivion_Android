# #231 chargen 全画面化（immersive）— 実機証拠

- チケット: `#231`（`#217` とは分離した単独コミット）
- 端末: Echo Show 5 `192.168.16.157:5555` / Android 11 (API 30) / `Physical size: 960x480` / `Physical density: 195`
- APK: worktree `imm-231` の `app/build/outputs/apk/debug/app-debug.apk`（HEAD `c499e302` + `MainActivity.kt` の immersive 追加）
- 変更: `MainActivity.kt` に `SYSTEM_UI_FLAG_IMMERSIVE_STICKY | HIDE_NAVIGATION | LAYOUT_FULLSCREEN | LAYOUT_HIDE_NAVIGATION | LAYOUT_STABLE` を設定（`onCreate` と `onWindowFocusChanged`）

## 結果

| | GL surface | layoutScale = `min(sw/1280, sh/960)` |
|---|---|---|
| before | `960x421`（nav bar 59px 控除） | `min(960/1280, 421/960)` = **0.4385** |
| after | `960x480` | `min(960/1280, 480/960)` = **0.5** |

## ファイル

| ファイル | 内容 |
|---|---|
| `00_before_logcat.txt` / `00_before_insets.txt` / `00_before_wm_size.txt` / `00_before_screen.png` | 変更前（インストール済み旧 APK） |
| `01_after_logcat.txt` / `01_after_insets.txt` / `01_after_wm_size.txt` / `01_after_screen.png` | 変更後（imm-231 APK） |
| `02_after_navbar_swipe_insets.txt` / `02_after_navbar_swipe_logcat.txt` / `02_after_navbar_swipe_screen.png` | 陰性対照（nav bar をスワイプで出したとき） |

## 根拠（原文抜粋）

- `00_before_logcat.txt`: `=== onSurfaceChanged: 960x421 ===` / `nativeSetViewport called: 960 x 421` / `View size set: 960x421`
- `01_after_logcat.txt`: `=== onSurfaceChanged: 960x480 ===` / `nativeSetViewport called: 960 x 480` / `View size set: 960x480`
- `00_before_insets.txt`: `ITYPE_NAVIGATION_BAR frame=[0,421][960,480] visible=true`（nav bar 表示 → content は 421 まで）
- `01_after_insets.txt`: `ITYPE_NAVIGATION_BAR frame=[0,421][960,480] visible=false`（nav bar 非表示）
- `02_after_navbar_swipe_insets.txt`: スワイプ直後 `ITYPE_NAVIGATION_BAR frame=[0,421][960,480] visible=true`（bar 出現）
- `02_after_navbar_swipe_logcat.txt`: 0 バイト = `onSurfaceChanged` の一致 **0 件**（`logcat | grep` の出力。キャプチャ失敗ではない）。同時刻の `02_after_navbar_swipe_insets.txt` が bar 出現（`visible=true`）を記録しているので、スワイプ自体は成立している。

## 画素（下部 59px の平均色、`00..02_screen.png` を python で復号）

| 画像 | rows 425-475 | 解釈 |
|---|---|---|
| before | `(2,2,2)` | nav bar（黒） |
| after | `(104,69,42)` | タイトル画面の content（nav bar が消えた） |
| after swipe | `(103,68,41)` | content のまま（bar 出現でも押し下げられない） |

## 一次資料（寸法）

`adb shell wm size` / `adb shell wm density` / `adb shell dumpsys window | grep -i inset` の出力を上記 `.txt` に保存（`wm size` = `Physical size: 960x480`、`density` = `Physical density: 195`）。

## merge 後の追加確認（2026-12-04）

### IME（chargen の NAME 欄）

- 手順: `MainActivity` 起動 → title の `New`（`(353,371)`）→ chargen → NAME 欄（`race_name`, id 10、矩形 x[228.75..441.25] y[65..80]）を `(335,72)` タップ。
- 結果: `CharacterNameBridge: Character name input opened` で IME 起動。**`onSurfaceChanged` は再発火せず 960x480 のまま**（`05_ime_logcat.txt`）。`ITYPE_IME frame=[0,227][960,480] visible=true` / `ITYPE_NAVIGATION_BAR visible=false`（`05_ime_insets.txt`）。`wm size` 不変。
- 判定: **IME は surface を縮めない（scale 0.5 のまま）→ `adjustPan` は不要**。GL 内容は不変で IME が下部をオーバーレイ（pan 挙動、`05_ime_tap_name.png`）。

### 下部 59px の色の出所

- `01_after_screen.png` の下部 59px 平均 `(104,69,42)` は **title 画面の背景（パーチメント）**であり、**chargen パネルではない**。`01_after_screen.png` は `MainActivity` 起動直後の title 画面（IV ロゴ＋Continue/New/Load/Options/Credits/Exit）。
- before の下部 59px `(2,2,2)` は nav bar（黒）。after は title 背景が nav bar 領域まで伸びる。

