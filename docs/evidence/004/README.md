# #004 Unit C — generic 9-slice border thickness 44 × canvasScale

- v1.0 再計測（エッジ uMax/vMax、3 水準 × before/after × n=3、D10 修正）は [docs/evidence/004_umax/README.md](../004_umax/README.md) を参照。この文書は Unit C（枠厚 44 × canvasScale）の legacy 証跡。
- 対象: `app/src/main/cpp/ui/ui_draw_helper.cpp` `UIDrawHelper::drawGenericBackground` の `solid = kGenericBorder`（44 device px 固定）を `kGenericBorder * canvasScale(screenW, screenH)` へ変更（v681 / v723 / v767: `_border_thickness = 44` は 1280x960 canvas 単位）。
- 変更は 1 行（+ 理由コメント）。`canvasScale` は実装済み（`ui_draw_helper.cpp:259`）で、9-slice の shadow span（bottom 52/45, right 51/45）も `solid` に比例して拡縮される。

## 条件

- device: `emulator-5554`（Pixel_API34 / x86_64 / Android 14 / 240dpi）
- before APK: md5 `506322475f742f48b19efaa3fd84c845`（worktree `004-border-scale` を master `23ff4074` から起動し、変更前に `gradlew.bat assembleDebug -Pandroid.injected.build.abi=x86_64`）
- after APK: md5 `ea70a5d276ee9aa0ff98c4890250e6d4`（同上で 1 行変更後に同じビルド、incremental 34s）
- 手順（before / after 共通）: `wm size` を 1920x1200 または 960x480 に設定 → `am force-stop com.example.oblivion` → `am start -n com.example.oblivion/.IntroVideoActivity` → 約 85 秒待機 → title の `New`（1920x1200: 740,955 / 960x480: 350,380）をタップ → chargen を screencap。
- Options 回帰: title の `Options`（1920x1200: 1040,940）をタップ → Options パネルを screencap。

## 結果（1920x1200, s = min(1920/1280, 1200/960) = 1.25 → 44×1.25 = 55 device px）

- chargen パネル上端の枠厚を 2 列（x=450 / x=500）で計測。
  枠の外側 = 背景（空）から暖色（`r > b + 10`）へ変わる最初の y、内側 = 内側ベージュが 12 行連続で始まる y（`r>=175, g>=140, b>=95`）。
  - before: outer y=94 / inner y=138 → **44 px**（x=450, 500 とも）
  - after: outer y=83 / inner y=138 → **55 px**（x=450, 500 とも）
- Options パネル左端の枠厚を row y=600 で計測（内側ベージュ開始 x=840 固定、枠は左へ拡張）:
  - before: border 開始 x=796 → **44 px**
  - after: border 開始 x=785 → **55 px**
- 画素差分（before vs after chargen, 閾値 max-channel > 20）: changed=143,172 px, bbox=(32,83)-(849,1125)。
  差分はパネル枠の外側 11 px 帯に集中（レイアウト崩れ・クリップなし）。

## 結果（960x480, s = min(960/1280, 480/960) = 0.5 → 44×0.5 = 22 device px）

- chargen パネル上端の枠厚を 2 列（x=200 / x=250）で計測。
  - before: outer y=11 / inner y=55 → **44 px**（x=200, 250 とも）
  - after: outer y=33 / inner y=55 → **22 px**（x=200, 250 とも）
- 画素差分: changed=53,975 px, bbox=(2,11)-(364,475)。内側ベージュ開始 y=55 は before/after 不変（枠が外側へ伸縮）。

## 証跡ファイル

- `before_chargen_1920_full.png` / `after_chargen_1920_full.png`: chargen 全体（1280x800, 256 色 quantize）。
- `before_chargen_1920_topborder.png` / `after_chargen_1920_topborder.png`: 1920 原生 crop (360,60)-(720,190)、枠厚の比較用。
- `before_chargen_960_full.png` / `after_chargen_960_full.png`: 960x480 chargen 全体（256 色 quantize）。
- `before_chargen_960_topborder.png` / `after_chargen_960_topborder.png`: 960 原生 crop (150,0)-(350,90)。
- `before_options_1920_full.png` / `after_options_1920_full.png`: Options パネル（1280x800, 背景の title マップは起動位相の差で全体が変わるため、回帰判定はパネル領域と枠幅で行う）。
- `before_options_1920_leftborder.png` / `after_options_1920_leftborder.png`: 原生 crop (760,520)-(880,680)。

## 検証

- `scripts/precheck.py`: OK
- host real-data: `HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive)`（`/tmp/opencode/host_004.log:3217`、`TMPDIR=/tmp/opencode/004tmp OBLIVION_HOST_JOBS=4`、RC=0）。
