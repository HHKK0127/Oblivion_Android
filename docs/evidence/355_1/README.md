# #355.1 v1.0 再計測 — title / chargen-main / hud の PSS・RSS・native

v1.0 ルール（`docs/evidence/_env/EMULATOR_RULES.md`、adoption_commit `3b786d60`）適用前に取った
`#355.1` の HUD 1 run PSS は invalid として `STATE.md` に記録済み。本 evidence はその置き換えとして、
v1.0 ヘッダ・cold boot・stage 分離・n=3・生データ保存で取り直したもの。

主張: 同一 APK で cold boot から title / chargen-main / hud の 3 stage を各 n=3 計測すると、PSS と native heap は
stage 進行で増加し（中央値 title 1,017,798 → chargen-main 1,031,837 → hud 1,045,739 kB）、
同一 stage の run 間ばらつきは PSS で最大 5,691 kB（hud）である。
変更: n/a（計測タスク。APK は master `c2fee3a1`、app コードは `743df919` と同一）
APK(before): md5 caeb6635d4e3f816d777425b9d33f0c9 / sha256 d13970ebe45cef53c01bba2045559674a8771360ee8495fc48a3b74a0f925e8c / built 2027-01-01 22:12:32 +0900 / x86_64 / versionName 0.1.0 / versionCode 1000
APK(after): n/a (single series)
APK 実機(撮影前): pm path=/data/app/~~y3ovko-4p5O9kg_ad31ppg==/com.example.oblivion-uJt1--8w9k8x5W_5aihYZA==/base.apk / sha256=d13970ebe45cef53c01bba2045559674a8771360ee8495fc48a3b74a0f925e8c / install ts 2027-01-01 13:16:58（端末時計）
APK 実機(撮影後): pm path=/data/app/~~yKzOSIcQAiVbM2r504D5JA==/com.example.oblivion-2rtL3LgUrl2DutYSgnB85w==/base.apk / sha256=d13970ebe45cef53c01bba2045559674a8771360ee8495fc48a3b74a0f925e8c（#004 撮影後にも再取得して一致確認）
AVD: emulator-5554 / Pixel_API34 / 1920x1200 / 240dpi / x86_64 / Android 14 (API 34) / avd_config_sha256 bc28ff78bc30188052493cc80f6f9ccd2f978dd710f32f09c1c9b793cb33f545
avd_config_version: 0
launch_args: -no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save / avd_launch_mismatch: yes（avd_config.ini は launch_args=-no-window -no-audio -no-boot-anim -gpu swiftshader_indirect を記録。実効起動は cold boot のため -no-snapshot-load -no-snapshot-save を追加）
screen: wm size=1920x1200 / wm density=240 / rotation=0 / insets=RAW_MANIFEST.tsv の env/insets.txt / AVD native size=1920x1200
起動条件: cold boot（-no-snapshot-load -no-snapshot-save） / sys.boot_completed=1 / readiness gate=title:`Found 15 races`、chargen-main:`Game started! Opening character creation`、hud:`startGame() called - skipping launcher and title screen`
hud(native): on（stage hud の計測状態）
hud_overlay: btn_debug_toggle の device rect x[15,69) y[15,69)（固定 device px、非表示不可）。本証跡は PSS 計測で画面 ROI は無い。
stage: title / chargen-main / hud（各 n=3。run ごとに am force-stop → am start）
scale_level: 1920x1200 (s=1.25)
省略軸: scale_level（1920x1200 固定。メモリ計測であり解像度は変更対象でないため。#355.1 は stage 間の PSS/native 比較が目的）
入力: 物理 px（origin top-left、1920x1200）。title=起動のみ。chargen-main=起動→gate 後 `input tap 717 943`（title New。gate `Found 15 races` 後）→ gate。hud=chargen-main 手順→gate 後 2.5s → `input tap 625 990`（chargen Done）→ 2.5s → `input tap 958 634`（確認ダイアログ Yes）→ gate `startGame()` → 2s → `input tap 960 744`（開始ダイアログ OK）→ 5s
測定量: `dumpsys meminfo com.example.oblivion` の TOTAL PSS / TOTAL RSS / Native Heap / Graphics / GL mtrack / Unknown（kB）、`/proc/meminfo` の MemTotal（kB）、logcat の `Texture uploaded: ID=` 件数。各 stage の min / 中央値 / max。撮影前に確定。hud は debug build 既定で DebugHUD 表示（2-finger double-tap は adb から注入不可）のため `hud(native): on (debug build default; stage hud の計測状態)` として測る。
計測スクリプト: docs/evidence/355_1/measure_pss.py + sha256 d28521aef2e8a1367315819a002d887747ed18d51ec7006fc34f62ba6858c848
raw: RAW_MANIFEST.tsv（生の置き場 D:/Oblivion_work/evidence_raw/355_1/<stage>_r<N>/）
陰性対照 / A-A: 同一 APK の title r1 vs r2 は PSS 1,017,798 vs 1,017,661 kB（差 137 kB、0.013%）で、変更対象を含まない同一入力列のばらつき床を示す。stage 内 3 run の max-min は PSS で title 272 / chargen-main 901 / hud 5,691 kB。
除外条件（撮影前定義）: readiness gate timeout（title 180s / chargen 30s / hud 40s）、起動失敗、meminfo 欠落。適用: hud r1 の初回試行は Yes 座標誤り（960,635）で gate timeout となり計測値なし（raw も保存せず破棄）、`958,634` に修正して hud r1〜r3 を再取得。その他の除外なし。
run: n=3 / stage=3 / 除外=hud r1 初回 1 件（置換=hud r1 再取得）
結果: 下表（kB）。生データは results.tsv。増分は中央値差: PSS chargen-title +14,039 / hud-chargen +13,902、native heap +11,456 / +13,176、RSS +16,960 / +14,268。MemTotal は全 run 4,016,108 kB、Graphics=0、GL mtrack は行なし（null）。
エミュレータで判定不能: 実機の RAM 量・熱・実機 GPU ドライバ差。AVD は hw.ramSize=4096（MemTotal 4,016,108 kB）で、実機のメモリ構成と異なる。swiftshader のソフトウェア GL では Graphics/GL mtrack が 0 となり実機 GPU メモリを表さない。

## 結果（min / 中央値 / max、kB）

```text
stage          TOTAL PSS                    TOTAL RSS                    Native Heap                  Unknown                      Texture upload
-------------  ---------------------------  ---------------------------  ---------------------------  ---------------------------  --------------
title          1017661 / 1017798 / 1017933  1123476 / 1123676 / 1123780  969748 / 969840 / 969964    11284 / 11285 / 11292       0 / 0 / 0
chargen-main   1031592 / 1031837 / 1032493  1140408 / 1140636 / 1141204  981160 / 981296 / 982104    11292 / 11296 / 11300       8 / 8 / 9
hud            1045453 / 1045739 / 1051144  1154496 / 1154904 / 1160312  994424 / 994472 / 999796    11296 / 11296 / 11300       14 / 14 / 14
```

- Graphics は全 run 0、GL mtrack は `dumpsys meminfo` に行が無く null。
- MemTotal は全 run 4,016,108 kB（AVD hw.ramSize=4096）。
- 生の `dumpsys meminfo` / `/proc/meminfo` / `logcat` は `D:/Oblivion_work/evidence_raw/355_1/<stage>_r<N>/`。
- `chargen-hair` は EMULATOR_RULES §1.1 で readiness gate 未整備のため対象外（計測すれば invalid）。未検証。

## 生データ（リポジトリ外）

`D:/Oblivion_work/evidence_raw/355_1/`（WSL: `/mnt/d/Oblivion_work/evidence_raw/355_1/`）。
全ファイルのサイズ・sha256・captured_at は `RAW_MANIFEST.tsv`。再取得は `measure_pss.py` を
emulator-5554 で実行（`--reuse-existing` なし）。

## 注意

- `env/` に保存したのは wm size / wm density / rotation / power / insets。keyguard の生出力は
  未保存（開始ごとに `wm dismiss-keyguard` を実行）。
- hud stage の `logcat.txt` は起動〜startGame 後の logcat を丸ごと保存している。
