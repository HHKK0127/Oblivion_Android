# #306 実機 G0011K0602760BPN 復帰時 runbook

対象端末: `G0011K0602760BPN`（実機・実 GPU）。エミュレータ結果で代用しない。
前提: 対象 exe 1.2.0.416 md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ESM md5 `1d276c84cbefb66cb420150801f49f3d`。
実行環境: Windows 側 `adb.exe` = `/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe`、`ANDROID_HOME=~/win-sdk-shim`（ビルド/インストール時）。

## 1. 接続確認

```bash
ADB=/mnt/c/Users/hiroki.kogarumai/AppData/Local/Android/Sdk/platform-tools/adb.exe
"$ADB" devices
```

- `G0011K0602760BPN	device` を確認（unauthorized/offline なら待機）。
- `adb -s G0011K0602760BPN shell getprop ro.product.model` で機種確認（2026-12-18 時点: KFMAWI）。

## 2. BSAs / ESM の配置（未配置なら必須）

Steam Data: `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/`（read-only）。
端末に `Oblivion.esm` と必要 BSA（少なくとも `Oblivion - Meshes.bsa`, `Oblivion - Misc.bsa`, `DLCShiveringIsles - Meshes.bsa`）を配置する。
2026-12-18 時点の端末確認では `/sdcard/OblivionData` は未作成（BSAs 未配置）。

```bash
"$ADB" -s G0011K0602760BPN shell mkdir -p /sdcard/OblivionData
"$ADB" -s G0011K0602760BPN push "<SteamData>/Oblivion.esm" /sdcard/OblivionData/
"$ADB" -s G0011K0602760BPN push "<SteamData>/Oblivion - Meshes.bsa" /sdcard/OblivionData/
"$ADB" -s G0011K0602760BPN push "<SteamData>/Oblivion - Misc.bsa" /sdcard/OblivionData/
"$ADB" -s G0011K0602760BPN push "<SteamData>/DLCShiveringIsles - Meshes.bsa" /sdcard/OblivionData/
```

アプリで `Debug` → `GAME DATA` → `Select Steam Data Folder` → `/sdcard/OblivionData` → コピー完了 → `Restart App (Load Data)`。
起動後 logcat で `[BSA] Loaded: Oblivion - Meshes.bsa` 等を確認。検証後は一時配置した SI BSA を削除し、環境を元に戻す。

## 3. APK 導入

最新の debug APK を Windows パス指定で `adb -s G0011K0602760BPN install -r <apk>`（`ANDROID_HOME=~/win-sdk-shim`）。`pm clear` から既定経路を 3 run 行う（AGENTS.md の実機確認規約）。

## 4. EGL 再生成 3 回（#303/#306 受入）

- 画面寸法の一次資料を先に保存: `adb -s G0011K0602760BPN shell wm size` と `adb -s G0011K0602760BPN shell dumpsys window | grep -i inset` の出力を `docs/evidence/306/` に保存。
- `wm size` を変更する操作を 3 回連続で行う（例: 現行 → 代替 → 現行 → 代替。640x360↔1920x1200 等、emulator の実績を参考に端末実寸と整合させる）。
- 各回 logcat を保存し、以下をカウント:
  - `0x501` / `GL error` = 0
  - `Fatal signal` / `FATAL EXCEPTION` = 0
  - `ANR in` = 0
  - 同一 PID が 3 回とも生存
  - `RetroFilter::initialize` が 3 回記録される
- 画面回帰: 再生成前後で本の紙面（`readbook 0x00002DAB`）と NPC 体 cell (10,2) を同一条件で撮影し、画素比較（`docs/evidence/303/pixel_report.txt` の自前 PNG 比較手順）。差分は領域 mean_abs_diff / diff>10 を記録。

## 5. 復帰時報告

- 端末出現を確認したら、まず接続状態・モデル・既存データ配置（BSAs 有無）・最新 APK/アプリ状態を報告。
- 検証を実施した場合は `docs/evidence/306/` に logcat・スクショ・画素比較・一次資料を保存し、STATE/tsumugi #306 に記録する。
- 端末未接続のまま検証を始めない。エミュレータ結果で代用しない。
