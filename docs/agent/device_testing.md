# デバイス検証の手引き（実機・logcat）

実機で挙動やログを取るときの落とし穴を、**踏んだ順**に列挙する。
`AGENTS.md` の「実機確認は `pm clear` から既定経路を 3 run」「`wm size` / inset を `docs/evidence/<ticket>/` に残す」の補足。

## ログレベル（最初に必ず）

- **`LOGD`（`D/` 行）は既定で出ない。** Android の既定最小ログレベルが INFO 以上で、
  `__android_log_print(ANDROID_LOG_DEBUG, ...)` はドロップされる。タグ単位で上げる:

  ```
  adb -s <serial> shell setprop log.tag.Renderer DEBUG
  adb -s <serial> shell setprop log.tag.UISystem DEBUG
  ```

  - 見たいタグを列挙する（`Renderer` / `UISystem` / `NIFParser` / `GameRenderer` など、C++ 側の `LOG_TAG` 名）。
  - **終了後は戻す**（他セッション・他検証に漏らさない）:

  ```
  adb -s <serial> shell setprop log.tag.Renderer ""
  adb -s <serial> shell setprop log.tag.UISystem ""
  ```

- 症状: 「実機で該当行が出ない」と思ったら、まず `D/` が 1 行も出ているかを確認する。
  出ていなければログを疑う前に `setprop` を疑う（2026-12-10 に `#246` で踏んだ）。

## 取得の基本

- ストリームで取る。`logcat -d`（ダンプ）は、アプリの大量ログでバッファが回転して
  目的の行が消えることがある:

  ```
  adb -s <serial> logcat -c
  adb -s <serial> logcat --pid=<pid> -v time > cap.txt &
  # 操作
  kill %1
  ```

- 画面を撮る前に**スリープを疑う**。`dumpsys power` の `mWakefulness=Asleep` /
  `Display Power: state=OFF` のときの `screencap` は**黒 1 色**を返す（同じバイト数になる）。
  `input keyevent KEYCODE_WAKEUP` で起こしてから撮る。

## 起動とゲームデータ

- `IntroVideoActivity` が黒画面のまま進まないことがある（Surface が起動しない）。
  その場合は本体へ直行してよい:

  ```
  adb -s <serial> shell am start -n <pkg>/.MainActivity
  ```

- **chargen は ESM を要求する。** ゲームデータが無いと「Game data was not found.
  Character creation has no races to choose from.」で止まり、HUD（MAG など）に到達できない。
  データは `filesDir/data`（実機では `run-as <pkg> ls files/data`）。ESM を置く例:

  ```
  adb -s <serial> push 'D:\re\Oblivion.esm' /sdcard/Download/Oblivion.esm
  adb -s <serial> shell run-as <pkg> cp /sdcard/Download/Oblivion.esm files/data/Oblivion.esm
  ```

  - 置いたら**終わったら片付ける**（`files/data` と `/sdcard/Download`）。約 277 MB。
  - ESM 配置後は `New` → chargen（Race/Face/Hair/Eyes/Age/Complexion）→ `Done` →
    確認ダイアログ `Yes` で HUD に到達する。

## 座標

- GL ビューは 1920x1200（このアプリ）。`Renderer` の touch 変換ログに
  `view=(W,H) gl=(W,H) scale=1.000` が出るので、それでタップ座標が 1:1 か確認できる。
- 画面の実寸は `adb shell wm size`、控除は `dumpsys window | grep -i inset`。
  撮った画像は `exec-out screencap -p > x.png` の実ピクセルで測る（目分量の倍率は外す）。

## ビルド完了待ち

- `pgrep -f 'gradlew.bat assembleDebug'` を待ちループに使うと、**監視スクリプト自身のコマンドラインにマッチして無限ループする**（2026-12-10 にこれで 1 時間空振り）。
  代わりに **APK の mtime を見る**（`stat -c '%y' app/build/outputs/apk/debug/app-debug.apk` を開始時の値と比較）か、
  **デーモンを見る**（`pgrep -f 'GradleDaemon'`。`-f` を使うなら自己除外を付ける）。

## 端末設定を触ったら

- 検証で `settings put` / `svc power` を変えたら、**元値に戻す**。
- 元値が分からない設定（`screen_off_timeout` など）は、**戻さず「変更した」と報告・記録に残す**（推定値で上書きしない）。
  例: `settings put system screen_off_timeout 1800000`（既定へ戻せない場合はその旨を書く）。

## adb とパス（Windows バイナリ）

- `adb.exe` は Windows の実行ファイルなので、**WSL の `/tmp/...` や `/mnt/d/...` を読めない**（`failed to stat ...`）。
  APK を退避して後から `install -r` するなら、**Windows 可視パス**（リポジトリ内 `app/build/outputs/apk/debug/` など）に置く。
- `git apply` はリポジトリ相対なので WSL 側で動く。混同しない。

## コンソール（デバッグ）を実機で開く

- デバッグパネル: `D` ボタン（`btn_debug_toggle`、bounds `[15,15][69,69]` → tap `(42,42)`）→ `Debug Console`（`btn_debug_console`、bounds `[15,142][405,196]` → tap `(210,169)`）。
- コマンド入力: コンソールが開くと `console_input_sink`（EditText）が focus を取る。`adb shell input text <cmd>` → `adb shell input keyevent 66`(Enter) で送信、`keyevent 111`(ESC) で閉じる。
- `uiautomator dump` の bounds は **1920x1128**（画面 1920x1200 から nav 72px 控除）。tap 座標はこの系で読める。
