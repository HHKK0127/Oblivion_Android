# #229 toggle タップ発火を UP に限定 — 3 水準 before/after × n=3

`#229`（Race/Gender toggle のタップ確定が DOWN で起きていたのを UP に移す）を v1.0 ルール
（`docs/evidence/_env/EMULATOR_RULES.md`、adoption_commit `3b786d60`）に沿って計測した証跡。
before は master `9986b895`、after は `f8e03986`（`#229` + `#230` を同一ブランチで実装）。
このディレクトリの旧ファイル（`CORRECTION.md`・`after_*.png`・`negative_race_solid.png`・`logcat-229*.txt`）は
adoption 前の既存証跡（legacy）で、本 v1.0 シリーズとは別系列。

主張: before（`9986b895`）は Race toggle 行で DOWN した瞬間に `chargen race live apply` が発火し、
drag-away / CANCEL / 別行 release でも Race 値テキストが変化する（3 水準とも changed>0）。
after（`f8e03986`）は DOWN・MOVE・パネル外 UP・CANCEL・別行 release では発火せず（Race 値 ROI changed=0 px・log 0）、
同一行内で DOWN→UP したときだけ `chargen race live apply` が 1 回記録され Race 値テキストが変化する
（1280x960 1536 px / 1920x1200 2482 px / 960x480 427 px）。Gender 行タップは before では DOWN/UP とも変化なし（0 px）だが、
after では UP で Male/Female 値が変化する（1203 / 1916 / 337 px）。
変更: f8e039860aae308ae3ecc92a1eb3d21a722d915f（#229 + #230; parent 9986b89566f3c189e5b05dba9b27d7671d9d7e43）
APK(before): md5 28713ff323383c764f58482534cf8b9c / sha256 01d71fae7e5e6b74178daa7c2485f1a7c63b6609750f1150505177f8d589cdf2 / built 2027-01-02 04:58:40 +0900（CI 53190209058 Build debug APK success, 2027-01-01T19:47:42Z–19:58:40Z） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`） / versionName 0.1.0 / versionCode 1000
APK(after): md5 b4c39cc267bdb6e93c83c57e65aa1540 / sha256 e1daf379c5a9a99bc53821a2d32fe70bffdfecbbf70022c82ab36d8ba85d64b8 / built 2027-01-02 08:52:25 +0900（CI 53217829373 Build debug APK success, 2027-01-01T23:41:41Z–23:52:25Z） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`） / versionName 0.1.0 / versionCode 1000
APK 実機(撮影前): before pm path=package:/data/app/~~BdwKclQCQLfVIH96Q3BtzA==/com.example.oblivion-FemXULv_JWnASgnuECkazw==/base.apk / sha256=01d71fae7e5e6b74178daa7c2485f1a7c63b6609750f1150505177f8d589cdf2 / install ts 2027-01-02 00:13:54（`lastUpdateTime`）; after pm path=package:/data/app/~~lrHRqnv4b9ww7R9KroH-DQ==/com.example.oblivion-yW_Z1_KS8v4Y8KaF5USpkg==/base.apk / sha256=e1daf379c5a9a99bc53821a2d32fe70bffdfecbbf70022c82ab36d8ba85d64b8 / install ts 2027-01-02 00:41:28（`lastUpdateTime`）
APK 実機(撮影後): before series 終了時 `before_device_post.txt` で同じ pm path / sha256=01d71fae7e5e6b74178daa7c2485f1a7c63b6609750f1150505177f8d589cdf2（00:31:40Z）、after series 終了時 `after_device_post.txt` で同じ pm path / sha256=e1daf379c5a9a99bc53821a2d32fe70bffdfecbbf70022c82ab36d8ba85d64b8（00:57:05Z）（各 run の env.txt も同一 sha256）
AVD: emulator-5554 / Pixel_API34 / 1920x1200 native / 240dpi / x86_64 / Android 14 (API 34) / avd_config_sha256 bc28ff78bc30188052493cc80f6f9ccd2f978dd710f32f09c1c9b793cb33f545
avd_config_version: 0
launch_args: `-no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save` / avd_launch_mismatch: yes（avd_config.ini は -no-snapshot 系を含まない。cold boot のため追加）
screen: 3 水準（wm size override）: 1280x960 (s=1.0) / 1920x1200 (s=1.25, native と同値) / 960x480 (s=0.5) / wm density=240 / rotation=0 / insets=各 run の env.txt [insets]（RAW_MANIFEST.tsv） / AVD native size=1920x1200。撮影後 `wm size reset` / `wm density reset` で Physical 1920x1200 / density 240 / rotation 0 を確認
起動条件: cold boot（-no-snapshot-load -no-snapshot-save） / sys.boot_completed=1 / readiness gate=title:`Found 15 races` → chargen:`Game started! Opening character creation`（各 run の renderer_stages.txt / logcat.txt に記録）
hud(native): off（chargen-main では native DebugHUD テキストは描画されない）
hud_overlay: btn_debug_toggle の device rect x[15,69) y[15,69)（固定 device px、非表示不可）。本 ROI（canvas x≥220）と重ならない。
stage: chargen-main（Race タブ表示）
scale_level: 1280x960 (s=1.0 wm size override) / 1920x1200 (s=1.25) / 960x480 (s=0.5)
省略軸: なし
入力: physical px（origin top-left）。各 run で `wm size <WxH>` / `wm density 240` → `am force-stop` → wakeup/dismiss-keyguard → `logcat -c` → `am start -n com.example.oblivion/.MainActivity` → title gate → `input tap` New: 1280x960 (490,758) / 1920x1200 (740,955) / 960x480 (350,380) → chargen gate → Race ボタン tap (350,242)/(438,302)/(175,121) → A: Race toggle 右半 DOWN (450,334)/(562,418)/(225,167) → 0.4s hold → MOVE パネル外 (800,400)/(1000,500)/(400,200) → 0.4s → UP 同じ位置; B: toggle DOWN → CANCEL; C: toggle DOWN → 0.4s → UP 同位置; D: toggle DOWN → MOVE Gender 行 (350,242)/(438,302)/(175,121) → UP 同位置; E: Gender 行 DOWN → UP 同位置。hold は `input motionevent DOWN`→固定待機→`MOVE`/`CANCEL`/`UP`（間の `settle=0.4s`、D の DOWN→MOVE 直前のみ 0.25s、E の DOWN は 0.25s 待機）。各段の間に `screencap`。
測定量: 撮影前に確定。canvas=1280x960、s=min(W/1280,H/960)、oy=(H-960s)/2。ROI=Race 値テキスト canvas [220,480)×[306,366)、Gender 値テキスト canvas [220,480)×[213,273)（x1/y1 は exclusive、device px は floor/ceil 変換）。差分は max-channel |diff|>20 の画素数と bbox。(a) drag_out_race: 01 base→04 UP outside、(b) cancel_race: 04→06 CANCEL 後、(c) tap_race: 06→08 同一行 UP 後、(d) other_row_race: 08→09 Race 行 DOWN→Gender 行 UP 後、(e) gender_down: 09→10 Gender DOWN 中、(f) gender_up: 10→11 Gender UP 後、(g) gender_total: 09→11。ログは `Renderer` の `chargen race live apply` を stage 間で差分計数（log_drag_down / log_drag_move / log_drag_up_out / log_cancel_down / log_cancel_up / log_tap_down / log_tap_up / log_other_row / log_gender_down / log_gender_up）。期待: after は drag/cancel/other_row=0 px・log 0、tap_race>0・log_tap_up=1、gender_up>0（before は gender=0 の対照）。期待 bbox は Race 値テキスト ROI 内・Gender 値テキスト ROI 内に収まること。
計測スクリプト: docs/evidence/229/capture_229.py sha256 91edbf7c2867a403ede074fc47c677f87d798728ea5c7a6f43974f040a5f5294 + docs/evidence/229/measure_229.py sha256 ed99d6ae99ed04c970bd02b20771165b4dc3c3be15c17b9e77313dc52fbab5b4
raw: RAW_MANIFEST.tsv（生の置き場 D:/Oblivion_work/evidence_raw/229/<apk>_<WxH>_r<N>/。各 run は 11 枚の PNG / env.txt / events.txt / renderer_stages.txt / logcat.txt、series 情報は before_device_pre.txt / before_device_post.txt / after_device_pre.txt / after_device_post.txt）
陰性対照 / A-A: A/A（before r1 vs r2、after r1 vs r2）は 3 水準とも 4 ショット × ROI で changed>20 = 0 px。before は A/B/C/D の各段で `chargen race live apply` が増え ROI に差分が出る（変更検出の陽性対照）。Gender は before で 0 px（UP 発火が無い側の対照）。
除外条件（撮影前定義）: readiness gate timeout（title 180s / chargen 30s）、起動失敗、screencap サイズ不一致、A/A 非再現（同一入力の反復で A/A 差分>0 の run は無効）。適用: after 1280x960 r1 の初回 attempt は再インストール後に復元したデータへ SELinux context 不整合が残り title gate timeout（`D:/Oblivion_work/evidence_raw/229/invalid/after_1280x960_r1_attempt1/`、`chcon -R u:object_r:app_data_file:s0` で復旧）。attempt を除外して r1 を再取得。置換前後の中央値差は無し（元 attempt は画像なし・ゲート未達）、結論に影響なし。最終シリーズ 18 run は全 run 成功。
run: n=3 / APK 2 × scale_level 3 × r1..r3 = 18 run / 除外=after 1280x960 r1 初回 attempt（title gate timeout、r1 再取得）
結果: 3 run とも同一値（min=max=中央値）。after: tap_race 1536 / 2482 / 427 px（bbox (295,328,111,23) / (369,410,139,29) / (148,164,55,12)）で log_tap_up=1、drag_out / cancel / other_row は 0 px かつ log 0、gender_down は 0 px（09→10 Gender DOWN 中は値テキスト不変）、gender_up=gender_total 1203 / 1916 / 337 px（bbox (307,235,89,23) / (383,294,112,28) / (153,117,45,12)）。before: drag_out 1536 / 2482 / 427 px、cancel 1350 / 2149 / 356 px、tap 1666 / 2648 / 445 px、other_row 1818 / 2858 / 499 px、gender_down / gender_up / gender_total 0 px、log_drag_down=1・log_cancel_down=1・log_tap_down=1・log_other_row=1。各値の全 run は results.tsv、bbox と A/A は diff_results.tsv。
エミュレータで判定不能: 実機タッチの遅延・接触面積・実機 GPU/フォントラスタ。swiftshader_indirect のソフトウェア GL で観測した画素と Renderer ログのみを根拠とする。実機 `G0011K0602760BPN` でのタッチ感は未確認。

## 結果（生キャプチャから算出、3 run 全記録）

```text
level      apk     drag_out px   cancel px   tap px   other_row px   gender_down px   gender_up px   log per run (chargen race live apply)          A/A
1280x960   before  1536          1350        1666     1818           0                0              drag_down=1 cancel_down=1 tap_down=1 other_row=1   0 px
1280x960   after   0             0           1536     0              0                1203           tap_up=1 only                                    0 px
1920x1200  before  2482          2149        2648     2858           0                0              drag_down=1 cancel_down=1 tap_down=1 other_row=1   0 px
1920x1200  after   0             0           2482     0              0                1916           tap_up=1 only                                    0 px
960x480    before  427           356         445      499            0                0              drag_down=1 cancel_down=1 tap_down=1 other_row=1   0 px
960x480    after   0             0           427      0              0                337            tap_up=1 only                                    0 px
```

- 3 run の値は min=max=中央値（`results.tsv`）。差分 bbox は `diff_results.tsv` に全 run 分。
- after の差分 bbox（r1..r3 同一）: 1280x960 tap `(295,328,111,23)` / gender `(307,235,89,23)`、1920x1200 tap `(369,410,139,29)` / gender `(383,294,112,28)`、960x480 tap `(148,164,55,12)` / gender `(153,117,45,12)`。すべて撮影前に宣言した値テキスト ROI（Race `[220,480)×[306,366)`、Gender `[220,480)×[213,273)` canvas）内。
- before の差分 bbox: drag 1280 `(295,328,111,23)` / 1920 `(369,410,139,29)` / 960 `(148,164,55,12)`、cancel `(308,328,85,23)` / `(385,410,106,29)` / `(154,164,42,12)`、tap `(292,328,117,23)` / `(365,410,146,29)` / `(146,164,58,12)`、other_row `(292,328,117,28)` / `(365,410,146,35)` / `(146,164,58,14)`（すべて Race 値 ROI 内）。
- tap_race の差分は Race 値テキストが次レースへ切り替わった量（`log_tap_up=1`）。gender_down は before/after 全水準 0 px（09→10 Gender DOWN 中は値テキスト不変）、gender_up は Male/Female 値テキストの切り替わり（before はどちらの操作でも 0 px）。
- DebugHUD（debug build 既定）と旧タッチボタンは値テキスト ROI 外にあり、A/A 0 px で差分に寄与しないことを確認。

## 生データ（リポジトリ外）

`D:/Oblivion_work/evidence_raw/229/`（WSL: `/mnt/d/Oblivion_work/evidence_raw/229/`）。
各 run の `*.png` / `env.txt` / `events.txt` / `renderer_stages.txt` / `logcat.txt`、series 情報 `before_device_pre.txt` / `before_device_post.txt` / `after_device_pre.txt` / `after_device_post.txt`、無効 attempt `invalid/`。
サイズ・sha256・captured_at は `RAW_MANIFEST.tsv`。再取得は `capture_229.py` → `measure_229.py`。
