# LT-1 v1022 クエスト・ジャーナル受入 runbook（実機 / エミュレータ）

対象 branch: `lt1-quest`（`819f90e5`、base `f17ddb0f`）。
正典: `tmp/re/v1022_quest_journal.md` / `.tsv`。
共通の実機操作・座標・ログ取得の注意は `docs/agent/device_testing.md`、既存の端末受入書式は
`docs/evidence/288/acceptance_runbook.md`、実機復帰手順は `docs/evidence/306/runbook.md` に従う。

## 0. 実施状態（2026-12-20 再作業時点）

- **未実施**: 本 runbook の APK ビルド・install・データ復元・起動・画面撮影・logcat 取得は
  本レーンでは実行していない。実機受入は未実施、エミュレータ受入も未実施。
- 再作業時点の `adb devices` 実測: `emulator-5554	device` のみ表示（`G0011K0602760BPN` は表示なし）。
  ただし emulator-5554 でも以下の受入操作は未実施であり、画面差分は取得していない（「見えない」）。
- `docs/evidence/lt1-quest/ui_visible_alternatives.md` に、画面差分の代替となるホストテスト出力と
  画面へ渡る表示文字列・ICON パスを記録した。

## 1. 共通変数と保存先

```bash
ADB=/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe
PKG=com.example.oblivion
OUT=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/docs/evidence/lt1-quest/acceptance
```

- 端末/エミュレータごとに `$OUT/emulator/run{1,2,3}/`、`$OUT/real_device/run{1,2,3}/` を作る。
- 実機 serial: `G0011K0602760BPN`（KFMAWI、実 GPU）。
- エミュレータ serial: `emulator-5554`（固定条件: 1280x960 / 240dpi / rotation 1）。
- APK は **Windows 側でビルド**する（WSL で `./gradlew` を回さない。`docs/agent/device_testing.md`）。
  Windows から参照可能な branch checkout で `gradlew.bat assembleDebug` を実行し、
  出力 `app/build/outputs/apk/debug/app-debug.apk` を Windows 可視パスへ置く。
  `adb.exe` は WSL の `/tmp` 等を読めないため、install には Windows パスを渡す。

## 2. 環境の一次資料と停止条件

各 device の受入開始前に必ず保存する（AGENTS.md の画面寸法一次資料ルール）:

```bash
"$ADB" devices
"$ADB" -s <SERIAL> shell getprop ro.product.model
"$ADB" -s <SERIAL> shell wm size > "$RUN/00_wm_size_before.txt"
"$ADB" -s <SERIAL> shell wm density > "$RUN/00_wm_density_before.txt"
"$ADB" -s <SERIAL> shell dumpsys window | grep -i inset > "$RUN/00_inset_before.txt"
"$ADB" -s <SERIAL> shell settings get system user_rotation > "$RUN/00_rotation_before.txt"
"$ADB" -s <SERIAL> shell settings get system accelerometer_rotation >> "$RUN/00_rotation_before.txt"
```

- 実機 `G0011K0602760BPN`: `"$ADB" devices` に `G0011K0602760BPN device` が出ること。
  出ない場合・unauthorized/offline の場合は開始しない（エミュレータ結果で実機受入を代用しない）。
- エミュレータ `emulator-5554`: `"$ADB" devices` に `emulator-5554 device` が出ること。
  以下の固定条件へ設定し、変更前の値を `00_*` に残して終了時に戻す:

```bash
"$ADB" -s emulator-5554 shell wm size 1280x960
"$ADB" -s emulator-5554 shell wm density 240
"$ADB" -s emulator-5554 shell settings put system accelerometer_rotation 0
"$ADB" -s emulator-5554 shell settings put system user_rotation 1
# 設定後に再度 wm size / dumpsys window | grep -i inset を撮り 00_* に保存
```

- 停止条件: APK md5 不一致 / `files/data` の必須データ欠落 / `Fatal signal`・`ANR in`・
  `GL error 0x501` 等の異常 / logcat と画面表示の不一致 / 3 run で再現しない / 端末切断。

## 3. APK ビルド・install と同一性確認

```bash
# Windows 側: branch lt1-quest の checkout で
#   gradlew.bat assembleDebug
# 得た app-debug.apk を Windows 可視パスへコピーし、md5/sha256/size を記録
md5sum app-debug.apk > "$RUN/01_apk_host_md5.txt"
"$ADB" -s <SERIAL> install -r -t 'C:\path\to\app-debug.apk'
"$ADB" -s <SERIAL> shell pm path "$PKG" > "$RUN/01_pm_path.txt"
# pm path が示す端末側 APK の md5sum を取得しホストと一致することを確認
"$ADB" -s <SERIAL> shell md5sum <device_apk_path> > "$RUN/01_apk_device_md5.txt"
```

- 端末 APK md5 とホスト APK md5 が一致しなければ停止。
- `versionCode` / `versionName` を `dumpsys package "$PKG"` から `$RUN/01_package.txt` に保存。

## 4. ESM / BSA データ配置（`pm clear` ごとに復元）

- 必要なデータ: `Oblivion.esm`、`Oblivion - Meshes.bsa`、`Oblivion - Misc.bsa`、
  `DLCShiveringIsles - Meshes.bsa` ほか Steam Data の 18 ファイル。
- 端末/エミュレータの `/sdcard/OblivionData` に無い場合は Steam Data から push する:

```bash
"$ADB" -s <SERIAL> shell mkdir -p /sdcard/OblivionData
"$ADB" -s <SERIAL> push "<SteamData>/Oblivion.esm" /sdcard/OblivionData/
"$ADB" -s <SERIAL> push "<SteamData>/Oblivion - Meshes.bsa" /sdcard/OblivionData/
"$ADB" -s <SERIAL> push "<SteamData>/Oblivion - Misc.bsa" /sdcard/OblivionData/
"$ADB" -s <SERIAL> push "<SteamData>/DLCShiveringIsles - Meshes.bsa" /sdcard/OblivionData/
"$ADB" -s <SERIAL> shell ls -1 /sdcard/OblivionData | wc -l > "$RUN/02_sdcard_count.txt"
```

- アプリ内配置は Debug → `GAME DATA` → `Select Steam Data Folder` → `/sdcard/OblivionData` →
  `USE THIS FOLDER` → コピー完了 → `Restart App (Load Data)`（`docs/evidence/306/runbook.md`）。
- `"$ADB" -s <SERIAL> shell run-as "$PKG" sh -c 'ls -1 files/data | wc -l'` が 18 であることを
  `$RUN/02_files_data_count.txt` に保存。
- `pm clear` は `files/data` を消すため、**各 run の `pm clear` 後に復元して 18 件を確認**してから
  受入を始める。復元できない場合・件数不足は停止。

## 5. 3 run 共通の起動と操作

各 run の最初:

```bash
"$ADB" -s <SERIAL> shell pm clear "$PKG"
# ↑ で消えた files/data を §4 の手順で復元し、18 件を確認
"$ADB" -s <SERIAL> logcat -c
# 端末側で logcat を保存（例: logcat -v time > /sdcard/.../logcat.txt を pull）
```

1. アプリを起動し、既定経路 `New` → chargen（Race/Face/Hair/Eyes/Age/Complexion）→ `Done` →
   確認 `Yes` で HUD へ到達する（`docs/agent/device_testing.md` §起動とゲームデータ）。
2. Console を開く: `D` ボタン（`(42,42)`）→ Debug Console（`(210,169)`）、
   または `docs/agent/device_testing.md` の Debug Console 座標。
3. Console に `openmenu journal` を入力して Enter（`openmenu quests` / `openmenu questlog` も同じ
   経路。入力は `adb shell input text openmenu%20journal` → `keyevent 66`）。
   タイトル `Quest Log` の UIQuestLog パネルが表示されることを確認する。
4. 開けない・空表示の場合は `No quests to display` を記録。journal 更新を見るため、
   CNAM ブロックを持つクエストを進行させ（ゲーム内クエスト進行、または QUST スクリプトの
   `SetStage`）、段階確定で `Quest journal update:` が出る状態にする。
   現行 console に QuestFlowController の SetStage を直接叩く経路が無く、ゲーム内で
   該当 journal 更新へ到達できない場合は、**その事実を停止/未確認として記録**し、
   ホストテストの代替証跡（`ui_visible_alternatives.md`）を使う。推測で別挙動を足さない。
5. UIQuestLog を BACK / `keyevent 4` で閉じる（`handleBackKey: Closed UIQuestLog`）。
6. logcat を停止・保存し、以下を確認する:
   - `Renderer` tag: `UIQuestLog connected to QuestFlowController journal`
   - `Renderer` tag: `UIToast initialized for quest journal notifications`
   - `Renderer` tag: `Menu open requested: journal`
   - `Renderer` tag: `Quest journal update: type=<0|1|2> quest=0x... name=... date=... icon=Icons\... body=...`
   - `QuestFlowCtrl` tag: `Selected quest: 0x...`（新規クエスト選択時）
   - `QuestFlowCtrl` tag: `Quest script started: quest=0x... script=0x...`（SCRI 起動時）
   - `QuestFlowCtrl` tag: `Quest completed: FormID=0x... Name=...`（完了ブロック通過時）
   - `Renderer` tag: `handleBackKey: Closed UIQuestLog`

## 6. before / after 撮影観点と保存先

各 run で同一条件・同一構図・同一解像度のスクショを `$RUN/` に保存する
（`adb exec-out screencap -p > file.png`。スリープ時は `KEYCODE_WAKEUP` 後に撮る）:

| ファイル例 | 状態 | 確認する表示 |
|---|---|---|
| `10_journal_closed_before.png` | HUD、journal 未表示 | before（パネル非表示） |
| `11_journal_open_before_update.png` | `openmenu journal` 直後 | 一覧の空表示または更新前一覧（`No quests to display` / 既存行） |
| `12_journal_list_after_update.png` | CNAM 更新後、一覧を開いた状態 | 行: `questName`、`dateText`、`"In Progress"` / `"Completed"` |
| `13_journal_detail_after.png` | 行をタップして詳細表示 | 詳細: `questName`、`dateText`、`iconFullPath`（`Icons\...dds`）、`logText`（CNAM 本文） |
| `14_toast_quest_updated_after.png` | 更新直後 10 秒以内 | UIToast 通知（`New Quest: <name>` / `Quest Updated: <name>` / `Quest Completed: <name>`） |
| `15_journal_completed_after.png` | 完了後、Completed タブ | 完了クエスト一覧・完了本文 |

- before/after で解像度・向き・HUD 状態・カメラ・UI 位置を揃える。変えた場合は撮り直す。
- 画面差分の数値（差分画素数・平均輝度差）または目視結果と、layout が読めることを記録する。
- 3 run で同じ画面状態・同じログ行が出ることを `$OUT/.../run_consistency.txt` にまとめる。

## 7. 後始末

```bash
"$ADB" -s <SERIAL> shell wm size reset      # エミュレータで変更した場合
"$ADB" -s <SERIAL> shell wm density reset   # エミュレータで変更した場合
"$ADB" -s <SERIAL> shell settings put system user_rotation <元の値>
"$ADB" -s <SERIAL> shell settings put system accelerometer_rotation <元の値>
"$ADB" -s <SERIAL> shell am force-stop "$PKG"
```

- 一時設定・一時コピーを元に戻したことを記録する。元値不明の設定は推測で上書きせず「変更した」と記録する。
- 受入結果は `docs/evidence/lt1-quest/acceptance/.../summary.md` に、run ごとのログ・スクショ・
  失敗有無・未確認を記録する。本ファイルは手順書であり、実施記録ではない。
