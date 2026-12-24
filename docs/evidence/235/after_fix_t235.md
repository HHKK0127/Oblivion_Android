# t#235 修正後エミュレータ検証（title 上の chargen panel タッチ所有）

- `device: emulator`（`emulator-5554` / `Pixel_API34` / `sdk_gphone64_x86_64` / Android 14 / `x86_64`）。実機 `G0011K0602760BPN` は `adb devices` に表示されたが未使用（実機受入の代替ではない）。
- 対象: master `adfda00f`。修正は commit `454d3c5f`（`feat(chargen): t#235 title/chargen gesture owner latch (renderer.cpp onTouchEvent)`）。コード変更は今回なし（検証・台帳更新のみ）。
- APK: 端末 `base.apk` md5 `32dd20d6d49bf83e4ac4d4fa05570315`、`versionCode=1000` / `versionName=0.1.0`。
- 画面: `wm size` Override `1280x960` / `240dpi`（物理 `1920x1200`）。`settings` は `user_rotation=1` / `accelerometer_rotation=0`、activity の landscape 固定により `mCurrentRotation=ROTATION_0`。一次資料: `wm_size.txt` / `inset.txt`。
- 一次ログ: `after_fix_t235_log.txt`、環境: `after_fix_t235_env.txt`。

## 手順

1. `am force-stop` → `am start` → タイトル画面（`Title screen active (frame 240/360), titleStarted=0`）を確認。
2. debug console で `chargenpanel` を実行し、title の上に chargen panel を重ねる。ESC / panel X で console と debug panel を閉じる（`after_fix_panel.png`）。
3. Face 行中心 `(350,320)`（パネル矩形 `x=101..598`、Face 行 `y=297..355`）を `input motionevent DOWN/UP` で押下保持し、before / hold を撮影。
4. パネル外 `(900,300)` を DOWN/UP し、`TitleScreen: Menu touch DOWN` を確認。
5. `DOWN (350,320) → MOVE (900,300) → UP (900,300)` を実行し、ジェスチャ中の owner と UP 後の解除を確認。
6. 直後に再度パネル外 `(900,300)` を DOWN/UP し、title が再び反応することを確認。

## 結果

- **パネル行の押下マーカー（受入 1）**: Face 行 hold 前後の画素差（閾値 16、1280x960 実画像）は `28335 / 28884` 画素（98.1%）、最大差 `26`。右余白 `(700,100)-(1200,650)` は `0 / 275000` 画素（最大差 `3` は title 背景アニメーションのみ）。DOWN イベントで `TitleScreen: Menu touch DOWN` は出ず、パネルが DOWN を所有した。画像: `after_fix_before_face.png` / `after_fix_hold_face.png`。
- **パネル外は title が反応（受入 2）**: `(900,300)` DOWN で `12-24 00:33:26.841 I/TitleScreen(19002): Menu touch DOWN at (900.0, 300.0), panel pos=(0.0, 0.0), panel size=(1280.0, 960.0)`。
- **gesture owner ラッチ（受入 3）**: `DOWN (350,320) → MOVE (900,300) → UP (900,300)`（`00:33:28.412` / `00:33:29.036` / `00:33:29.610`）では `TitleScreen: Menu touch DOWN` が出ない（owner はパネルにラッチ）。直後の `DOWN (900,300)`（`00:33:30.413`）で再び `TitleScreen: Menu touch DOWN at (900.0, 300.0)` が記録され、UP でラッチが解除されたことを確認。
- **安定性**: `pidof com.example.oblivion` = `19002` 生存、`logcat -b crash -d` 0 行。今回の検証で Fatal/SIGSEGV なし。

## 判定

| 項目 | 判定 | 根拠 |
|---|---|---|
| 受入 1: パネル行 DOWN で press marker が出る（panel が所有） | PASS | Face 行差分 `28335/28884`（>16、最大 26）、`Menu touch DOWN` なし |
| 受入 2: パネル外 DOWN は title が受ける | PASS | `TitleScreen: Menu touch DOWN at (900.0, 300.0)` |
| 受入 3: DOWN→MOVE/UP は同一 owner を維持し、UP で解除 | PASS | パネル DOWN→外 MOVE/UP 中 `Menu touch DOWN` なし、直後（UP 後）の外 DOWN で `Menu touch DOWN` 再出現 |
| 画面条件 1280x960 / 240dpi | PASS（rotation 設定は 1、実測 ROTATION_0） | `wm_size.txt` / `inset.txt` |
| 修正前の再現（参照） | 既存記録あり | `repro_t235.md`（1920x1200 で Face 行差分 0/45333、`Menu touch DOWN` がパネル行で発火） |

## 証跡ファイル

| ファイル | 内容 |
|---|---|
| `after_fix_t235.md` | 本ファイル |
| `after_fix_t235_env.txt` | 端末・wm size/density/rotation・APK md5・PID/crash |
| `after_fix_t235_log.txt` | 主要 logcat 行（chargenpanel / title active / touch / Menu touch DOWN） |
| `after_fix_panel.png` | title 上の chargen panel オーバーレイ後（1280x960） |
| `after_fix_before_face.png` | Face 行 hold 前 |
| `after_fix_hold_face.png` | Face 行 hold 中（press marker） |
| `wm_size.txt` / `inset.txt` | 画面寸法一次資料 |

## 未確認

- 実機 `G0011K0602760BPN` での確認は未実施（`device: emulator` のみ）。
- 修正前後の比較は解像度が異なる（修正前 `repro_t235.md` は 1920x1200、今回 after は 1280x960）。入力分岐（renderer の owner 判定）は解像度非依存で、after 側で受入 3 点を直接確認した。
- 設定上 `user_rotation=1` だが、activity の `screenOrientation=landscape` により実測表示は `ROTATION_0`。
