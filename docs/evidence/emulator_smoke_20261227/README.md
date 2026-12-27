# エミュレータ スモーク（2026-12-27）

- 目的: x86_64 debug APK を `emulator-5554` へインストールし、コールド起動・クラッシュ有無・タイトル描画を確認する。
- 端末: `emulator-5554`（`sdk_gphone64_x86_64`、Android 14、`x86_64`、density 240）
- 画面: Physical `1920x1200` / Override `1280x960`
- APK: `app/build/intermediates/apk/debug/app-debug.apk`
  - `md5 fd9ecacd78f1fb8825df504b58389321`
  - `134,209,783` bytes
  - `versionCode=1000` / `versionName=0.1.0` / `minSdk=25` / `targetSdk=34`
  - ビルド: `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64 -Poblivion.rust.dir=C:/Users/hiroki.kogarumai/Oblivion_wt_354/rust -Poblivion.rust.offline=true --console=plain` → `BUILD SUCCESSFUL in 10m 28s`

## 手順

```sh
ADB=/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe
$ADB -s emulator-5554 install -r -t 'C:/Users/hiroki.kogarumai/Oblivion_wt_354/app/build/intermediates/apk/debug/app-debug.apk'
$ADB -s emulator-5554 shell am force-stop com.example.oblivion
$ADB -s emulator-5554 logcat -c
$ADB -s emulator-5554 shell input keyevent KEYCODE_WAKEUP
$ADB -s emulator-5554 shell am start -W -n com.example.oblivion/.MainActivity
```

## 結果

- install: `Performing Streamed Install` → `Success`（`-t` が必要。付けないと `INSTALL_FAILED_TEST_ONLY`）
- 起動（`launch.txt`）: `Status: ok` / `LaunchState: COLD` / `TotalTime: 2511` ms / `WaitTime: 2542` ms
- プロセス・画面（`state.txt`）: `pid=8025`、`topResumedActivity=com.example.oblivion/.MainActivity`、`mCurrentFocus=com.example.oblivion/com.example.oblivion.MainActivity`
- クラッシュ（`crash_lines.txt`）: `FATAL EXCEPTION` / `Fatal signal` / `AndroidRuntime` / `SIGSEGV` は **0 行**
- logcat 主要行（`logcat_key_lines.txt`）: `ActivityTaskManager: START ... cmp=com.example.oblivion/.MainActivity`、`Start proc 8025:com.example.oblivion`、`Displayed com.example.oblivion/.MainActivity ... +2s511ms`
- 画面キャプチャ:
  - `01_after_3s.png`: 1280x960、平均 RGB `[75.2, 47.1, 19.7]`、非黒画素 100.0%（タイトル画面を描画）
  - `02_after_6s.png`: 1280x960、平均 RGB `[1.5, 1.2, 0.8]`、非黒画素 1.42%（暗転。画面消灯/遷移のどちらかは未確認）

## 判定

- 条件1: `am start -W` が `Status: ok` で `MainActivity` が前面に来る → **PASS**（`launch.txt` / `state.txt`）
- 条件2: 起動後 6 秒時点でプロセスが生存しクラッシュ行がない → **PASS**（`state.txt` / `crash_lines.txt`）
- 条件3: 画面にタイトルが描画される → **PASS（+3 秒時点）**（`01_after_3s.png`）。+6 秒の暗転は未確認（`02_after_6s.png`）

## 未確認

- `02_after_6s.png` の暗転原因（スクリーン消灯か画面遷移か）。同一実行の `01_after_3s.png` は明るく描画済み。
- タイトルから `New Game` → chargen → HUD までの操作スモークは未実施。
- この実行の前に一度、署名/APK 確認用の簡易起動（`pid=7725`、`TotalTime: 847` ms、タイトル `Renderer: Title screen active (frame 360/480/600)`）を実施している。本証跡は再実行分（`pid=8025`）のみ保存。
