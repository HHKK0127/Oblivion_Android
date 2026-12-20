# v1023 WTHR/CLMT 遷移・MODL/MODB/GNAM・sky/water 接続（LT-2）

正典: `tmp/re/v1023_weather_water.md`（WTHR loader `0x4EDF20`、CLMT loader
`0x4BECF0`、遷移 `0x5422F0`、描画段 `0x542F20` 系）。

## 実装

- `assets/esm_reader.h` / `assets/esm_reader.cpp`
  - WTHR: `MODL` を `precipitationModelPath`、`MODB` を
    `precipitationBoundRadius` としてデコード。`DNAM`/`CNAM` は既存どおり
    upper/lower 雲テクスチャ。12 B 旧 DATA は `lightningColor` を `0xFF` 埋め
    （v1023 §1.1）。
  - CLMT: `FNAM`（sunTexturePath）、`GNAM`（glareTexturePath）、
    `MODL`（starsModelPath）をデコード。`MODB` は `0x4BECF0` に分岐が無い
    ため意図的に未読。TNAM moons コメントを bit7=Masser / bit6=Secunda /
    下位6bit=月齢周期へ訂正（raw 値は保持）。
- `engine/sky_weather_system.h`
  - `loadClimatesFromESM` / `setClimate`（0 は DefaultClimate `0x15F`）を追加。
  - `pickWeatherFormID`: `0x4EECE0` の合計・`rand % sum`・累積区間
    `[lower, upper)` を実装、合計 0 は 0 を返し DefaultWeather `0x15E` へ置換。
  - `selectionIntervalHours`: `1 + (255 - volatility) * 22 / 255`（1..23h）。
  - `transitionProgressHours`: `delta / (0.01 + transDelta/255 * 0.98)`、
    bit3 加速は `(4+1)*(p - f4) + f4`。
  - `updateClimateWeatherLocked`: `0x5422F0` の再抽選条件、candidate/forced、
    previous/current、bit4 snap、24h ラップ、完了時 `progress=1, previous=0`。
  - ホストテスト用に固定 roll（`setRollSource`）と状態 getter を公開。
- `engine/renderer.cpp`
  - ESM ロード時に CLMT を読み込み、main worldspace の climate（0 なら
    DefaultClimate `0x15F`）を適用。WTHR MODL / CLMT MODL / CLMT GNAM を
    `AssetManager::fileExists` で解決し件数をログ出力（MODB は float をログ）。
  - `renderWater`: XCWT 未設定/未解決セルは DefaultWater `0x00000018` の
    WATR（deepColor / opacity / reflectionColor）へフォールバック。
  - WaterShader の定数束縛（v1023 `[未確定]`）は未変更。
- 描画段の接続: 既存 `renderSkyDome` が読む `SkyWeatherSystem` の状態を
  CLMT 遷移が更新する。水は既存 `renderWater` の WATR 経路へ DefaultWater を接続。

## 検証コマンドと結果

```text
OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_HOST_JOBS=22 \
OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
bash tools/host_tests/run_host_tests.sh
→ exit 0、HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive)
   62 suite SUITE RESULT 全 PASSED
   WeatherWaterV1023Tests 19/19、WeatherTransitionTests 14/14、
   EsmLayoutTests 405/405（WTHR/CLMT 新規 pin 9 件: 396→405）、
   WatrDecodeTests 11/11
```

- ホストログ: `docs/evidence/317_weather_water/host_tests.log`
- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (6 device-only TU(s))`
  - `docs/evidence/317_weather_water/syntax_check.log`
- `python3 scripts/precheck.py` → `precheck: OK (1 warning(s))`（renderer.cpp レーン WARN）
  - `docs/evidence/317_weather_water/precheck.log`
- `git diff --check` → exit 0
  - `docs/evidence/317_weather_water/diff_check.log`

## 陰性対照

1. 抽選固定: `pickWeatherFormID` を一時的に chance/roll 無視で先頭 WLST 固定へ変更。
   - exit 1、`WeatherWaterV1023Tests Total: 19 | Pass: 14 | Fail: 5`。
   - FAIL: `WLST weighted pick boundaries`（roll 25 -> 768 want 769）、
     `Reroll after threshold starts Clear->Cloudy`、
     `Transition progress half at 0.495h and blends sky`、
     `Transition completes past 0.99h and switches preset`、
     `Midnight wrap counts 23.0->0.5 as 1.5h`。
   - ログ: `docs/evidence/317_weather_water/negative_control_pick_fixed.log`
2. 遷移停止: `transitionProgressHours` を一時的に常に 0 を返すへ変更。
   - exit 1、`WeatherWaterV1023Tests Total: 19 | Pass: 15 | Fail: 4`。
   - FAIL: `Progress transDelta 0/173/255`、
     `Transition progress half at 0.495h and blends sky`、
     `Transition completes past 0.99h and switches preset`、
     `Forced override starts and completes transition`。
   - ログ: `docs/evidence/317_weather_water/negative_control_transition_stopped.log`
3. 両方ともソース復元後に上記最終 ALL GREEN を再実行（exit 0）。

## 実機・エミュレータ確認手順（未実施）

以下は未実施の手順書であり、実機・エミュレータでの受入結果ではない。

### 共通準備

- 対象 APK はこの commit をビルドした debug APK。`adb install -r -t` 後、
  `pm path com.example.oblivion` と端末側 `md5sum` でホスト APK と一致を確認する。
- データは `files/data` に `Oblivion.esm` と `Oblivion - *.bsa` 18 件を配置
  （`pm clear` 後は Debug → `GAME DATA` → `/sdcard/OblivionData` から復元）。
- 各 run の前に `adb -s <serial> logcat -c` と full log の保存先を用意する。
- 停止条件: APK md5 不一致、`0x501` 再発、`Fatal signal`、`FATAL EXCEPTION`、
  `ANR in`、既存の屋外描画回帰（地形/水/空が消える・黒画面）、3 run で結果不一致。

### エミュレータ (`emulator-5554`)

1. 条件固定: `adb -s emulator-5554 shell wm size 1280x960`、
   `wm density 240`、`settings put system accelerometer_rotation 0`、
   `settings put system user_rotation 1`。`wm size` / `dumpsys window | grep -i inset`
   の出力を `docs/evidence` に保存する（nav bar 控除で layoutScale が変わるため）。
2. `adb -s emulator-5554 shell pm clear com.example.oblivion` → データ復元 →
   通常起動で HUD 到達を確認。既定経路を 3 run 実施する。
3. ログ期待値: `SkyWeatherSystem: loaded 19 CLMT records`、
   `SkyWeatherSystem: climate 0x0000015F applied weather=0x...`
   （worldspace climate があればその FormID）、
   `WTHR_MODL=7/7 CLMT_MODL=15/15 CLMT_GNAM=17/17`。
4. 天候遷移: Console で `settime 10` → `settimescale 30`（または `settime` で
   1 時間以上進める）→ Tamriel 屋外で空の色が Clear から次候補へ遷移し、
   `volatility` 閾値（TamrielClimate は 174 → 約 7.99 時間）を超えた時点で
   空色が変わることを画面とログで確認する。`setweather storm` は強制
   オーバーライド経路として遷移することを確認する。
5. 水描画: XCLW のある屋外セル（例: Console `loadcell <x> <y>` で水面セルへ移動）で
   水面が描画され、XCWT なしセルは DefaultWater の deepColor/opacity/
   reflectionColor で色が付くことを確認する。屋内セルで水面が出ないことも確認。
6. 3 run の full logcat を保存し、`grep -c 0x501` が 0、`Fatal signal`=0、
   `ANR in`=0、`FATAL EXCEPTION`=0 を確認する。各 run のスクリーンショットで
   空と水面を比較する。

### 実機 (`G0011K0602760BPN`)

1. 端末接続確認 `adb devices` に `G0011K0602760BPN device` が出ない場合は実施しない。
2. 画面寸法・inset・rotation・`hide_error_dialogs` を記録し、
   `wm size 1280x960` / `wm density 240` / `user_rotation 1` 相当の条件を
   記録したうえで APK をインストールする（端末の既定解像度を変える場合は
   検証後に元値へ戻す）。
3. エミュレータと同じ 3 run・同じ console 操作・同じ観測項目を実施する:
   - 起動ログの `loaded 19 CLMT records`、`climate 0x... applied weather=0x...`、
     `WTHR_MODL=7/7` / `CLMT_MODL=15/15` / `CLMT_GNAM=17/17`。
   - 天候遷移の空色変化と `settime`/`settimescale` 後の遷移完了。
   - XCLW セルの水面描画と XCWT なしセルの DefaultWater 色、屋内の非表示。
   - full logcat で `0x501`=0、`Fatal signal`=0、`ANR in`=0、
     `FATAL EXCEPTION`=0。
4. 実機の logcat・スクリーンショット・画面寸法/inset の一次資料を
   `docs/evidence/<ticket>/` に保存する。実 GPU の結果が出るまで受入完了としない。

## 未確認・残課題

- 実機・エミュレータでの sky/water 描画確認は未実施（ホストテストと構文検査のみ）。
- WaterShader の定数束縛（WATR DATA/ANAM/TNAM/GNAM → uniform/sampler）は
  v1023 `[未確定]` のため未変更。TNAM テクスチャ、shallowColor、FNAM/MNAM、
  relatedWaterFormIDs の描画適用も未接続。
- HNAM 14 float の個別意味、fog day/night ブレンド、SNAM/雷音、降水 MODL の
  実際の描画、地域天候 override（`[+0x6E8]+0x24`）は対象外・未実装。
