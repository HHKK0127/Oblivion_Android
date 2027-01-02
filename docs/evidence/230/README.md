# #230 押下中 hover / pressed marker をポインタ位置に追従（タッチ）— 3 水準 before/after × n=3

`#230`（押下中に指が行外へ出たら marker を消し、戻れば再表示する。UP は行外で発火しない）を v1.0 ルール
（`docs/evidence/_env/EMULATOR_RULES.md`、adoption_commit `3b786d60`）に沿って計測した証跡。
before は master `9986b895`、after は `f8e03986`（`#229` + `#230` を同一ブランチで実装）。
このファイルの後半（2026-12-04 の `#230` label colour = canon RGB(117,59,33) 等）は adoption 前の旧証跡（legacy、
`MANIFEST.tsv` の旧行は status=tracked/kept）であり、本 v1.0 シリーズとは別系列。混在させない。

主張: before（`9986b895`）は tab / Done / Race toggle 行で押下中にポインタをパネル外へ動かしても marker が残り
（move_out=0 px）、行内へ戻しても変化しない（move_back=0 px）。after（`f8e03986`）は DOWN 中にポインタが行外へ出ると
marker が消え（1280x960 tab 3780 / done 6489 / toggle 14246 px、1920x1200 5878 / 10585 / 22473 px、960x480 900 / 901 / 3711 px）、
行内へ戻すと再表示される（move_back は shown と同値）。行外で UP した後は画面が変化しない（main_after_up=0 px）。
Race タブの通常タップ（DOWN→UP 行内）で Race 画面へ遷移でき（10_race_base 撮影と toggle 行 ROI の marker 差分が成立）、
toggle 行でも押下中 marker がポインタに追従する。
変更: f8e039860aae308ae3ecc92a1eb3d21a722d915f（#229 + #230; parent 9986b89566f3c189e5b05dba9b27d7671d9d7e43）
APK(before): md5 28713ff323383c764f58482534cf8b9c / sha256 01d71fae7e5e6b74178daa7c2485f1a7c63b6609750f1150505177f8d589cdf2 / built 2027-01-02 04:58:40 +0900（CI 53190209058 Build debug APK success, 2027-01-01T19:47:42Z–19:58:40Z） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`） / versionName 0.1.0 / versionCode 1000
APK(after): md5 b4c39cc267bdb6e93c83c57e65aa1540 / sha256 e1daf379c5a9a99bc53821a2d32fe70bffdfecbbf70022c82ab36d8ba85d64b8 / built 2027-01-02 08:52:25 +0900（CI 53217829373 Build debug APK success, 2027-01-01T23:41:41Z–23:52:25Z） / ABIs arm64-v8a, armeabi-v7a, x86_64（`unzip -l`） / versionName 0.1.0 / versionCode 1000
APK 実機(撮影前): before pm path=package:/data/app/~~BdwKclQCQLfVIH96Q3BtzA==/com.example.oblivion-FemXULv_JWnASgnuECkazw==/base.apk / sha256=01d71fae7e5e6b74178daa7c2485f1a7c63b6609750f1150505177f8d589cdf2 / install ts 2027-01-02 00:13:54（`lastUpdateTime`）; after pm path=package:/data/app/~~lrHRqnv4b9ww7R9KroH-DQ==/com.example.oblivion-yW_Z1_KS8v4Y8KaF5USpkg==/base.apk / sha256=e1daf379c5a9a99bc53821a2d32fe70bffdfecbbf70022c82ab36d8ba85d64b8 / install ts 2027-01-02 00:41:28（`lastUpdateTime`）
APK 実機(撮影後): before series 終了時 `before_device_post.txt` で同じ pm path / sha256=01d71fae7e5e6b74178daa7c2485f1a7c63b6609750f1150505177f8d589cdf2（00:40:23Z）、after series 終了時 `after_device_post.txt` で同じ pm path / sha256=e1daf379c5a9a99bc53821a2d32fe70bffdfecbbf70022c82ab36d8ba85d64b8（01:14:41Z）（各 run の env.txt も同一 sha256）
AVD: emulator-5554 / Pixel_API34 / 1920x1200 native / 240dpi / x86_64 / Android 14 (API 34) / avd_config_sha256 bc28ff78bc30188052493cc80f6f9ccd2f978dd710f32f09c1c9b793cb33f545
avd_config_version: 0
launch_args: `-no-window -no-audio -no-boot-anim -gpu swiftshader_indirect -no-snapshot-load -no-snapshot-save` / avd_launch_mismatch: yes（avd_config.ini は -no-snapshot 系を含まない。cold boot のため追加）
screen: 3 水準（wm size override）: 1280x960 (s=1.0) / 1920x1200 (s=1.25, native と同値) / 960x480 (s=0.5) / wm density=240 / rotation=0 / insets=各 run の env.txt [insets]（RAW_MANIFEST.tsv） / AVD native size=1920x1200。撮影後 `wm size reset` / `wm density reset` で Physical 1920x1200 / density 240 / rotation 0 を確認
起動条件: cold boot（-no-snapshot-load -no-snapshot-save） / sys.boot_completed=1 / readiness gate=title:`Found 15 races` → chargen:`Game started! Opening character creation`（各 run の renderer_stages.txt / logcat.txt に記録）
hud(native): off（chargen-main では native DebugHUD テキストは描画されない）
hud_overlay: btn_debug_toggle の device rect x[15,69) y[15,69)（固定 device px、非表示不可）。本 ROI（canvas 最小 x=90, y=195）と重ならない。
stage: chargen-main（Main、Race タブ）
scale_level: 1280x960 (s=1.0 wm size override) / 1920x1200 (s=1.25) / 960x480 (s=0.5)
省略軸: なし
入力: physical px（origin top-left）。各 run で `wm size <WxH>` / `wm density 240` → `am force-stop` → wakeup/dismiss-keyguard → `logcat -c` → `am start -n com.example.oblivion/.MainActivity` → title gate → `input tap` New: 1280x960 (490,758) / 1920x1200 (740,955) / 960x480 (350,380) → chargen gate → 01_main_base 撮影 → A: Race タブ (350,242)/(438,302)/(175,121) を DOWN → 0.4s → MOVE outside (800,400)/(1000,500)/(400,200) → 0.4s → MOVE タブ → 0.4s → MOVE outside → 0.25s → UP outside → 0.4s; B: Done (512,808)/(639,1010)/(256,404) で同じ DOWN/MOVE/UP 列; その後に Race タブを DOWN→UP（行内タップ 0.15s/0.8s）で Race 画面へ遷移; C: Race toggle 右半 (450,334)/(562,418)/(225,167) で同じ DOWN→MOVE outside→MOVE back→MOVE outside→UP outside 列。hold は `input motionevent DOWN`→固定待機→`MOVE`/`UP`。各段の間に `screencap`。
測定量: 撮影前に確定。canvas=1280x960、s=min(W/1280,H/960)、oy=(H-960s)/2。ROI=tab canvas [100,600)×[195,288)、done [400,602)×[780,842)、toggle [90,602)×[310,380)、panel [100,600)×[195,753)（x1/y1 は exclusive、device px は floor/ceil 変換）。差分は max-channel |diff|>20 の画素数と bbox。指標: (shown) base→DOWN 中: tab 01→02、done 01→06、toggle 10→11; (move_out) DOWN 中→MOVE outside: tab 02→03、done 06→07、toggle 11→12; (move_back) MOVE outside→MOVE back: tab 03→04、done 07→08、toggle 12→13; (main_after_up) 01→05（tab）/ 01→09（done）を panel ROI。期待: after は move_out>0・move_back>0（marker 消滅→再表示）、main_after_up=0（行外 UP で発火しない）、before は move_out=0・move_back=0 の対照。bbox は各 ROI 内。
計測スクリプト: docs/evidence/230/capture_230.py sha256 bfb3aa2a9d07bc2bf7fec3096c9c5af83ba771f9add2028faf609aa039f2deea + docs/evidence/230/measure_230.py sha256 a2c7f950f95ae71de5a2e0ac3f2e29d64693449de4b41788000cbe9f927b54d1
raw: RAW_MANIFEST.tsv（生の置き場 D:/Oblivion_work/evidence_raw/230/<apk>_<WxH>_r<N>/。各 run は 14 枚の PNG / env.txt / events.txt / renderer_stages.txt / logcat.txt、series 情報は before_device_pre.txt / before_device_post.txt / after_device_pre.txt / after_device_post.txt）
陰性対照 / A-A: A/A（before r1 vs r2、after r1 vs r2）は 3 水準とも 4 ショット × ROI で changed>20 = 0 px。before は move_out / move_back = 0 px（変更前の marker 残留）、after は shown / move_out / move_back が同値（同一マーカー領域の消滅・再表示）で main_after_up = 0 px。
除外条件（撮影前定義）: readiness gate timeout（title 180s / chargen 30s）、起動失敗、screencap サイズ不一致、A/A 非再現（同一入力の反復で A/A 差分>0 の run は無効）。適用: after 1920x1200 r2 の初回 attempt は `01_main_base.png` のみラベル（Race/Face/Hair）が約 1.25 倍の大きさで描画される一時的な初回フレームで A/A panel diff 11463 px が発生（直後のショットは正常）。`D:/Oblivion_work/evidence_raw/230/invalid/after_1920x1200_r2_attempt1/` に退避し r2 を再取得。置換前後で他の run の中央値は不変、結論に影響なし。最終シリーズ 18 run は全 run 成功。
run: n=3 / APK 2 × scale_level 3 × r1..r3 = 18 run / 除外=after 1920x1200 r2 初回 attempt（初回フレーム一時描画の A/A 非再現、r2 再取得）
結果: 3 run とも同一値（min=max=中央値）。after: tab shown/move_out/move_back 3780 / 5878 / 900 px、done 6489 / 10585 / 901 px、toggle 14246 / 22473 / 3711 px（各水準で move_out=move_back=shown、bbox は後述）。before: shown 同上（tab 3780 / 5878 / 900、done 6489 / 10585 / 901、toggle 15786 / 24954 / 4145 px）だが move_out=move_back=0 px。main_after_up は両 APK 全水準 0 px。各値の全 run は results.tsv、bbox と A/A は diff_results.tsv。
エミュレータで判定不能: 実機タッチの遅延・指の接触面積・実機 GPU/フォントラスタ。swiftshader_indirect のソフトウェア GL で観測した画素のみを根拠とする。実機 `G0011K0602760BPN` でのタッチ感・hover 代替挙動は未確認。

## 結果（生キャプチャから算出、3 run 全記録）

```text
level      apk     tab shown/out/back px   done shown/out/back px   toggle shown/out/back px   main_after_up px   A/A
1280x960   before  3780 / 0 / 0            6489 / 0 / 0             15786 / 0 / 0              0 px               0 px
1280x960   after   3780 / 3780 / 3780      6489 / 6489 / 6489       14246 / 14246 / 14246      0 px               0 px
1920x1200  before  5878 / 0 / 0            10585 / 0 / 0            24954 / 0 / 0              0 px               0 px
1920x1200  after   5878 / 5878 / 5878      10585 / 10585 / 10585    22473 / 22473 / 22473      0 px               0 px
960x480    before  900 / 0 / 0             901 / 0 / 0              4145 / 0 / 0               0 px               0 px
960x480    after   900 / 900 / 900         901 / 901 / 901          3711 / 3711 / 3711         0 px               0 px
```

- 3 run の値は min=max=中央値（`results.tsv`）。差分 bbox は `diff_results.tsv` に全 run 分（3 run 同一）。
- after の move_out / move_back / shown の bbox: tab 1280 `(307,210,85,64)` / 1920 `(384,263,107,80)` / 960 `(154,105,42,32)`、done `(423,786,173,46)` / `(529,983,216,57)` / `(211,393,87,23)`、toggle `(90,313,512,63)` / `(112,391,641,79)` / `(45,157,256,32)`。すべて撮影前に宣言した ROI（tab `[100,600)×[195,288)`、done `[400,602)×[780,842)`、toggle `[90,602)×[310,380)` canvas）内。
- before の shown bbox は tab / done で after と同一、toggle は 1280 `(90,313,512,63)` / 1920 `(112,391,641,79)` / 960 `(45,157,256,32)` で、move_out / move_back は 0 px（marker が残留し続ける）。
- toggle の shown 画素数は before 15786 / 24954 / 4145、after 14246 / 22473 / 3711（押下中描画の差分。move_out / move_back が shown と同値であることが追従の指標）。
- DebugHUD（debug build 既定）と旧タッチボタンは各 ROI 外にあり、A/A 0 px で差分に寄与しないことを確認。
- Gender 行は未対応: Gender toggle 行の pressed marker 非描画（t#368）と hidden release の `pressedAtMs` 未消去（t#369）は #230 の対象外。

## 生データ（リポジトリ外）

`D:/Oblivion_work/evidence_raw/230/`（WSL: `/mnt/d/Oblivion_work/evidence_raw/230/`）。
各 run の `*.png` / `env.txt` / `events.txt` / `renderer_stages.txt` / `logcat.txt`、series 情報 `before_device_pre.txt` / `before_device_post.txt` / `after_device_pre.txt` / `after_device_post.txt`、無効 attempt `invalid/`。
サイズ・sha256・captured_at は `RAW_MANIFEST.tsv`。再取得は `capture_230.py` → `measure_230.py`。

---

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

## `#230` before/after の確定（2026-12-04, emulator-5554 / 1920x1200 / s=1.25）

- **before** = `326a575f`（master）＋ `1608e7c1` の**色のみ revert**（`race_sex_panel_instantiator.cpp` の `kLabelColor` のみ。evidence 追加分は revert から除外）。→ `before_meta_1920x1200.txt`。
- **after** = `326a575f`（master、色 `(117,59,33)` 適用）。→ `after_meta_1920x1200.txt`。APK sha256 は別（`987d95bc…` / `3e038fba…`）。
- `1608e7c1` の**コード変更は `race_sex_panel_instantiator.cpp` 1 本のみ**（色）。残り 8 ファイルは #230 の evidence 追加。
- **フルフレームの外部背景は非決定的**: `race`/`hair` の before/after でパネル外が実測 2 値（例 `(173,174,206)` vs `(181,174,198)`）で一致しない（フレーム依存）。→ **色の比較はパネル矩形内に限定**。フルフレーム（`before_*.png` / `after_*.png`）は raw として残す。
- **クロップ比較**（`x=125..750, y=122..819` → `before_*_panelcrop.png` / `after_*_panelcrop.png`）:

| page | crop diff px | bbox (crop 座標) | crop 左端列（global x=125）diff |
|---|---:|---|---:|
| main | 1771 | x[2..77] y[472..613] | **0** |
| race | 2379 | x[1..115] y[123..262] | **0** |
| hair | 5840 | x[1..161] y[123..612] | **0** |

  - 差分はすべて**ラベル帯**（crop x 1..161 → global x 126..286）に閉じ、**crop 左端列は 0**。
- **`after_*` は `#234` ③ の before を兼ねる**（同じファイルを両チケットから参照し、二重撮影しない）。

## emulator 1920x1200・dx=0 の after（当方・2026-12-04）

- **帰属**: `#237`（dx 撤去）の後。`#231` で surface が 1920x1200（`s=1.25`）になり、`#237` でパネルが左へ 160px 移動した。
- `after_race_dx0.png`（`emulator-5554`, `Pixel_API34`, 1920x1200, フルフレーム）: ラベル色は **`(117,59,33)`**（1765 px）= `#230` canon。`race_background` 左端 88px / Gender toggle box 左端 125px で **dx=0** を確認。
- **用途**: `#234` ③（button 塗り削除）の before。
- `wm-size-dx0.txt` = 面の一次資料（`Physical size: 1920x1200` / `Physical density: 240`）。

> 方針変更（2026-12-04・人間指示）: 以後は**エミュレータ専用**（adb は `-s emulator-5554`、面 1920x1200）。Echo Show 5（960x480）は `adb connect` して fixture の下限確認のみに使う。上の「after を撮る側へ」の Echo 撮影指示はこの変更で不要。
