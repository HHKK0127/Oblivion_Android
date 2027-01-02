# #004 uMax 再計測 — D10 エッジ UV を 3 水準 × before/after × n=3

v1.0 ルール（`docs/evidence/_env/EMULATOR_RULES.md`、adoption_commit `3b786d60`）に従い、
v1.0 適用前の `docs/evidence/004/`（legacy、枠厚のみ・s=1.0 なし・生データ sha256 なし）を置き換える
エッジ uMax/vMax の 3 水準計測。before/after は D10 修正（`743df919`）の親子 commit で、
before = master `235032e0`、after = master `c2fee3a1`（app コードは `743df919` と同一）。

主張: D10（`drawGenericBackground` の length 軸 UV を canvas 単位へ戻す）により uMax/vMax は
全水準で 560/1024 = 0.546875 / 740/1024 = 0.722656 になり、s=1.25 と s=0.5 で上・右エッジ帯に
画素差分（>20）が出る一方、s=1.0 では 0 px（陰性対照）で、内側用紙領域は max diff 1 以下で不変。
変更: 743df919b5a2ecdc6287edde1fa251d5ab375f8c
APK(before): md5 dc63ab425703c9c623cbd5a9794f2210 / sha256 1f8a549f01866b7e795ca44ff517320575f47a9eb7b74ad0f88899084c8b26a8 / built (mtime) 2027-01-01T13:11:31Z（保存コピーの mtime。ビルド時刻そのものではない。main にあった既存 before APK の保存コピー。master 235032e0 / x86_64） / versionName 0.1.0 / versionCode 1000
APK(after): md5 caeb6635d4e3f816d777425b9d33f0c9 / sha256 d13970ebe45cef53c01bba2045559674a8771360ee8495fc48a3b74a0f925e8c / built (mtime) 2027-01-01T13:12:32Z（保存コピーの mtime。ビルド時刻そのものではない） / x86_64 / versionName 0.1.0 / versionCode 1000（source master c2fee3a1、app コード 743df919）
APK 実機(撮影前): before pm path=package:/data/app/~~PBJRvuCsz2yXNfhMMg_G5w==/com.example.oblivion-OktfoxBmxuN_mvgnBCtumA==/base.apk / sha256=1f8a549f01866b7e795ca44ff517320575f47a9eb7b74ad0f88899084c8b26a8 / install ts 2027-01-01T14:37:04Z（端末時計、UTC）; after pm path=package:/data/app/~~yKzOSIcQAiVbM2r504D5JA==/com.example.oblivion-2rtL3LgUrl2DutYSgnB85w==/base.apk / sha256=d13970ebe45cef53c01bba2045559674a8771360ee8495fc48a3b74a0f925e8c / install ts 2027-01-01T14:53:24Z（端末時計、UTC）
APK 実機(撮影後): before series 終了時は before_device.txt で sha256=1f8a549f01866b7e795ca44ff517320575f47a9eb7b74ad0f88899084c8b26a8 を確認（2027-01-01T14:53:17Z）; after series 終了時 pm path=/data/app/~~yKzOSIcQAiVbM2r504D5JA==/com.example.oblivion-2rtL3LgUrl2DutYSgnB85w==/base.apk / sha256=d13970ebe45cef53c01bba2045559674a8771360ee8495fc48a3b74a0f925e8c（2027-01-01T15:10:15Z、撮影後の再取得でも一致）
AVD: emulator-5554 / Pixel_API34 / 1920x1200 native / 240dpi / x86_64 / Android 14 (API 34) / avd_config_sha256 bc28ff78bc30188052493cc80f6f9ccd2f978dd710f32f09c1c9b793cb33f545
avd_config_version: 0
launch_args: -no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save / avd_launch_mismatch: yes（avd_config.ini は -no-snapshot 系を含まない。cold boot のため追加）
screen: 3 水準（wm size override）: 1280x960 (s=1.0) / 1920x1200 (s=1.25) / 960x480 (s=0.5) / wm density=240 / rotation=0 / insets=各 run の env.txt [insets]（RAW_MANIFEST.tsv） / AVD native size=1920x1200。撮影後 `wm size reset` で Physical size: 1920x1200・density 240・rotation 0 を確認
起動条件: cold boot / sys.boot_completed=1 / readiness gate=title `Found 15 races` → chargen-main `Game started! Opening character creation`（各 run logcat.txt に記録）
hud: on (debug build 既定。ROI と HUD 箱 x<320s・y<300s は重なる（ROI 外ではない）が、measure_umax.py の hud_guard が重なりを差分 0 にして集計し、残る A/A max 10 < 20 で changed>20 には寄与しない)
stage: chargen-main（New 後）
scale_level: 1280x960 (s=1.0 wm size override) / 1920x1200 (s=1.25) / 960x480 (s=0.5)
省略軸: stage（レイアウト変更のため chargen-main に固定。他 stage は未検証）
入力: physical px（origin top-left）。各 run で `wm size <WxH>` → `am force-stop` → `am start -n com.example.oblivion/.MainActivity` → title gate → `input tap` で title New: 1280x960 (490,758) / 1920x1200 (740,955) / 960x480 (350,380) → chargen gate → 3 秒待機 → `adb exec-out screencap -p`。hold なし。
測定量: 撮影前に確定。RaceSexPanel 背景 rect は canvas 560x740（x=70,y=110,w=560,h=740）。uMax=w_canvas/1024（edge_top 1024x64）、vMax=h_canvas/1024（edge_left 64x1024）。before 期待 = w_dev/1024（560s/1024, 740s/1024）、after 期待 = 560/1024=0.546875, 740/1024=0.722656。max-channel abs diff >20 を changed とし、device px の半開区間 ROI で数える（ROI と HUD 箱 x<320s・y<300s の重なりは measure_umax.py の hud_guard が差分 0 にし、top_total/right_total/inner_total は ROI 全体の画素数）: 上エッジ x[70s,630s) y[66s,110s)、右エッジ x[630s,674s) y[110s,850s)、内側用紙 x[74s,626s) y[114s,846s) は max diff <=1 期待。期待 bbox: 1920x1200 の上エッジ差分は x[88,788) y[82,138) 内、960x480 は x[35,315) y[33,55) 内（外へ出たら失敗）。before/after は同じ run 番号を対比、A/A は before r1 vs before r2。
計測スクリプト: docs/evidence/004_umax/capture_004.py sha256 0a93866afd1f4b9db60415e40766eb38d825190adbe29fb63ddb2ad4560cddd3 + docs/evidence/004_umax/measure_umax.py sha256 9763d9ddfc4ae31cf3654841b2e91e83ae47543561173b9776d72c26e978a420
raw: RAW_MANIFEST.tsv（生の置き場 D:/Oblivion_work/evidence_raw/004/<apk>_<WxH>_r<N>/）
陰性対照 / A-A: s=1.0 (1280x960) before/after の上・右エッジ changed>20 = 0 / 0 px（max 1、s=1 では UV が変わらない）。A/A（before r1 vs r2）は 3 水準とも changed>20 = 0（top max: 1280 1 / 1920 10 / 960 3、right max: 1/1/5）。
除外条件（撮影前定義）: readiness gate timeout（title 180s / chargen 30s）、起動失敗、screencap サイズ不一致。適用: なし。
run: n=3 / APK 2 × scale_level 3 × r1..r3 = 18 run / 除外=なし
結果: uMax/vMax は 1280x960 (s=1.0) 0.546875/0.722656 不変、1920x1200 (s=1.25) uMax 0.683594→0.546875・vMax 0.903320→0.722656、960x480 (s=0.5) uMax 0.273438→0.546875・vMax 0.361328→0.722656。上エッジ changed>20: 1280x960 0/0/0（/24,640）、1920x1200 11,536/11,536/11,535（/39,200、bbox (400,83,786,135)）、960x480 1,581/1,581/1,581（/6,160、bbox (160,33,314,53)）。右エッジ: 0/0/0、27,602/27,601/27,603（/49,896）、3,573/3,590/3,583（/8,140）。内側用紙は全 run max diff 1、changed>20 = 0。
エミュレータで判定不能: 実機 GPU/ドライバのサンプラ・フィルタ挙動。swiftshader_indirect のソフトウェア GL で観測した幾何量（uMax/vMax とエッジ画素差分）のみで、実機の見た目は未確認。

## 結果（生キャプチャから算出、3 run 全記録）

```text
scale_level  s     w_dev  h_dev  uMax before -> after      vMax before -> after      top changed>20 (/total, max)            top bbox         right changed>20 (/total, max)         inner max  A/A top>20
1280x960     1.00  560    740    0.546875 -> 0.546875       0.722656 -> 0.722656      0 / 0 / 0 (/24,640, max 1)              -                0 / 0 / 0 (/32,560, max 1)             1          0
1920x1200    1.25  700    925    0.683594 -> 0.546875       0.903320 -> 0.722656      11,536 / 11,536 / 11,535 (/39,200, 136) (400,83,786,135)  27,602 / 27,601 / 27,603 (/49,896, 136)  1          0
960x480      0.50  280    370    0.273438 -> 0.546875       0.361328 -> 0.722656      1,581 / 1,581 / 1,581 (/6,160, 114)     (160,33,314,53)  3,573 / 3,590 / 3,583 (/8,140, 123)    1          0
```

- 各 run の値は `results.tsv`。`columns` の `top_changed` / `right_changed` / `inner_changed` が changed>20 の画素数、`top_max` 等が max abs diff。
- 内側用紙の changed>20 は全 run 0（`inner_total` 404,064 / 632,040 / 101,016）。A/A 行は `results.tsv` の `run=A/A`。
- 量子化は保存物のみ（256 colors median cut、`*_q256_<WxH>.png`）。数値は無量子化の生 `screen.png` から算出。
- 旧 `#241` の n=1 値（1920 top 11,535、960 top 1,581）と一致する範囲で、n=3 のばらつきは上エッジ 0〜1 px・右エッジ 2 px。
- uMax/vMax は canon の式 `w_canvas/1024`・`h_canvas/1024` から算出した値（before は device の `w_dev/1024`・`h_dev/1024`）。画素差分は方向の確認（s>1 で減る / s<1 で増える）であり、0.546875 を画素から測ったものではない。

## 生データ（リポジトリ外）

`D:/Oblivion_work/evidence_raw/004/`（WSL: `/mnt/d/Oblivion_work/evidence_raw/004/`）。
各 run の `screen.png` / `logcat.txt` / `env.txt`、series 情報 `before_device.txt` / `after_device.txt`。
サイズ・sha256・captured_at は `RAW_MANIFEST.tsv`。再取得は `capture_004.py` → `measure_umax.py`。
