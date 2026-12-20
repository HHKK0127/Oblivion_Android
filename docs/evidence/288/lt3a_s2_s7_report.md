# #288 LT-3a: S2 chargen slider -> FaceGen input / S7 external weights per-frame 実装記録

計測日: 2026-12-20。正典: `tmp/re/v1012_facegen_stages.md`、`tmp/re/v1002_facegen_remaining.md`、`tmp/re/v1004_facegen_residual_ab.md`、`tmp/re/v937_si_ctl.md`、`tmp/re/v942_facegen_apply.md`。
ベース: `f17ddb0f`（worktree `lt3a-facegen-s2-s7` / branch `lt3a-facegen-s2-s7`）。
ホスト実行: `OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust OBLIVION_ALLOW_WSL=1 OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" HOST_ARTIFACTS_DIR=/tmp/opencode/lt3a_host HOST_LOG_DIR=/tmp/opencode/lt3a_host/logs OBLIVION_HOST_JOBS=6 bash tools/host_tests/run_host_tests.sh`。

## 実装内容

### S2: chargen スライダ値 -> FaceGen 入力

- 新規 `character/facegen_chargen.{h,cpp}`
  - 90 本の chargen スライダ（RaceSexPanel builder 順 = `docs/data/facegen_sliders.tsv` / `FUN_005ca010`）を `{selector, controlIndex}` に写す表 `chargenSliderBindings()`。内訳は non-morph 6（selector=-1）/ Shape 55（selector=0, control 0..54）/ Tone 29（selector=1, control 0..19,22..26,28..31）。
  - `ChargenFaceGenInput`: `si.ctl` + RACE clamp（PNAM `+0xa0` / UNAM `+0xa4`）+ 作業係数ブロックを保持。`onSliderChanged(ordinal, u0)` は UI 範囲 [0,1] にクランプし、`sliderTargetValue`（Shape `S*(2u0-1)`、Tone `20*u0-10`）→ 既存 `applySictlSliderUpdate`（k=selector*2、x_1=FGGA 不変）を呼び、更新後の係数ブロックと差分ブロック（Shape は EGM 増分 BlockB）を返す。
  - 計算部（`facegen_sictl` / `facegen_sidecar`）は未変更。
- `ui/race_sex_panel.{h,cpp}`
  - `Element` に `slider_applied_value`（0xFB8 相当）を追加。`update()` override で `flushSliderChanges()` を先に実行し、値が変わったスライダだけを builder 順 ordinal 付きでコールバックへ通知（FUN_005c9ab0 の値変更 tick 相当。変更が無いフレームは通知しない）。
  - `setSliderValue(id, value)` は既存の Element range [min,max]（テンプレート 0..1）へクランプし、descriptor と `UISlider` widget を同期。`sliderOrdinalForId(id)` と `setOnSliderChanged(cb)` を追加。`doRandom` / `doReset` も widget の値を同期するよう修正（値変更は次 tick で通知）。
  - 変更した Panel 関数: `RaceSexPanel::update`（新規 override）、`setSliderValue`（新規）、`sliderOrdinalForId`（新規）、`flushSliderChanges`（新規）、`doRandom` / `doReset`（widget 同期のみ）。
- `engine/renderer.{h,cpp}`
  - `Renderer::ensureChargenFaceGenInput()`: 選択中 RACE の `fggs/fgga/fgts` と `facegenMainClamp/facegenFaceClamp` から `ChargenFaceGenInput` を初期化（si.ctl は `FaceGen\si.ctl` を AssetManager 経由でロード）。
  - `Renderer::setChargenUi(Panel)` で `raceSexPanel->setOnSliderChanged(...)` を結線し、開時に `ensureChargenFaceGenInput()` を呼ぶ（Panel 作成時のみ登録）。
  - `Renderer::onChargenSliderChanged(ordinal, u)` が更新結果を受け、`facegen chargen slider: ordinal=... kind=shape|tone selector=... control=... u=... target=... delta0=...` をログする（Non-morph は no-op）。
  - 変更した renderer 関数: `Renderer::render`（S7 の per-frame update と getter 参照のみ）、`Renderer::setChargenUi`、新規 `ensureChargenFaceGenInput` / `onChargenSliderChanged`（chargen commit 系・ui_toggle 系には未接触）。

### S7: 外部重みの per-frame 供給

- 新規 `character/facegen_animation.{h,cpp}`
  - `FaceGenAnimationData`: BSFaceGenAnimationData の 4 getter 配列（expression 13 / modifier 17 / phoneme 16 / custom 1、ctor 0 初期化）と per-frame publish（v1004 の 0x54c090 系）をモデル化。
  - `updatePerFrame(dt, externalWeights)`: 外部重みが渡されたフレームはそれを getter 配列へ反映、未供給（nullptr）なら既定値（全 0）を反映する。0<w<=1 の適用判定と呼出順（phoneme→expression→modifier→custom）は既存 `applyTriMorphs` のまま。
- `game/npc.h`
  - `NPC` に `facegen::FaceGenAnimationData facegenAnimData` を追加。既存 `facegenAnimWeights` は外部入力（既定全 0）として維持。
- `engine/renderer.cpp`
  - `Renderer::render` の NPC ループで `npc->facegenAnimData.updatePerFrame(deltaTime, &npc->facegenAnimWeights)` を per-frame 実行し、S7 の `applyTriMorphs` へ `npc->facegenAnimData.getterWeights()` を渡す。外部重み未供給時は全 0 のため静的面は不変。

## 検証（実行コマンドと結果）

### ベースライン host テスト

- 上記環境で `bash tools/host_tests/run_host_tests.sh` → `EXIT=0`、`=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`（`lt3a_host_tests_baseline.log`）。
- `FaceGenSidecarTests`: `Total: 156 | Pass: 156 | Fail: 0`（既存 140 + LT-3a 新規 16。既存 FaceGen テスト回帰なし）。
- `RaceSexPanelTests`: `Total: 167 | Pass: 167 | Fail: 0`。

新規ホスト期待値（実データ、`facegen_sidecar_tests.cpp`）:
- S2 wiring 表: 90 本 = 6 non-morph / 55 Shape (0..54) / 29 Tone、ordinal 11→{0,0}、66→{1,0} 等。
- S2 wiring 合成: non-morph no-op、Shape ordinal 11 u=1.0 → target 3.0 / FGGS[0]=3.0 / delta=2.5（FGGA/FGTS 不変）、Tone ordinal 66 u=0.75 → target 5.0 / FGTS[2]=5.0 / delta=4.0、u=-1 クランプ → target -3.0。
- S2 wiring panel tick: `setSliderValue` 直後は未通知 → `update` で 1 回通知、再 `update` は再通知なし、u=5.0→1.0 / u=-2.0→0.0 にクランプ。
- S2 wiring 実データ Khajiit/Vajhira: ordinal 11 u=1.0 → Shape target 3.0、EGM v0 変位は既存期待値 `[-0.1399886, 0.1776958, 0.1551480] ±1e-4`、delta 再適用と full recompute の最大差 < 1e-3。ordinal 66 u=0.75 → Tone target 5.0、EGT pixel 29576 `[116,119,122]`。
- S7 wiring 合成: ctor 0、外部重み publish（expression[5]=0.5, modifier[0]=0.25）、未供給で 0 へ戻る。
- S7 wiring 実データ Imperial TRI: per-frame update 後 `applyTriMorphs` の DispAnger1 w=0.5 v0 変位 `[-7.9055835e-05, -0.0010830649, -0.0008221807]`、未供給は base 不変、NPC のデフォルト 0 / 供給経路も同じ期待値。
- 復元後 focused runner（FaceGenSidecarTests + RaceSexPanelTests）: `ALL GREEN`、`lt3a_baseline_restored.log`。
- 復元後の全スイート再実行（同一 binary、上記全 170 TU から再リンク）: `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`（`lt3a_host_tests_restored.log`。`FaceGenSidecarTests` 156/156、`RaceSexPanelTests` 167/167）。

### 陰性対照

1. UI 値 0 固定（`facegen_chargen.cpp` の `onSliderChanged` で `u0 = 0.0f` を強制、実測後復元）
   - `lt3a_negative_control_ui0.log`: `FaceGenSidecarTests Total: 156 | Pass: 150 | Fail: 6`
   - 失敗: `S2 wiring Shape ordinal 11 -> control 0 target 3.0`、`S2 wiring Tone ordinal 66 -> control 0 target 5.0 (FGTS only)`、`S2 wiring ordinal 11 Shape target 3.0 on Khajiit (-3.000000)`、`S2 wiring shape EGM v0 displacement known (-0.140143,0.160029,0.129975)`、`S2 wiring ordinal 66 Tone target 5.0 on Khajiit`、`S2 wiring tone rebuild pixel 29576 116/119/122 (154,149,149)`。
2. 重み未供給（`facegen_animation.cpp` の `updatePerFrame` で externalWeights を無視し常に既定 0、実測後復元）
   - `lt3a_negative_control_no_weights.log`: `FaceGenSidecarTests Total: 156 | Pass: 153 | Fail: 3`
   - 失敗: `S7 wiring per-frame update publishes external weights / defaults zero`、`S7 wiring per-frame update supplies DispAnger1 w=0.5 (0.000000,0.000000,0.000000)`、`S7 wiring NPC default zero / supplied weight path (0.000000,0.000000,0.000000)`。
- いずれも一時改変のみで、復元後のソースはベースラインと同一（`diff --no-index` で差分なし）。復元後 focused runner は上記のとおり ALL GREEN。

### 静的検査

- `python3 scripts/precheck.py <変更・追加ファイル>` → `precheck: OK`（`lt3a_precheck.log`）
- `git diff --check` → exit 0
- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (6 device-only TU(s))`（`lt3a_syntax_check_ui.log`）

## 未確認・残課題

- 実機受入は未実施（端末未接続）。Android NDK ビルドも本ブランチでは未実行（host + `syntax_check_ui` のみ）。実機 `G0011K0602760BPN` / エミュレータ `emulator-5554` の確認手順は `docs/evidence/288/lt3a_confirmation_procedure.md` に記載。
- RaceSexPanel のスライダードラッグ操作（UISlider のタッチ処理）は既存構造に無く、本レーンでは未実装。値変更は既存の `doRandom` / `doReset` と追加した `setSliderValue` API、および毎フレームの `update()` tick 経由で供給される。
- chargen 画面には FaceGen プレビュー用の head メッシュ / EGT テクスチャ描画先が app に無いため、Shape の EGM 差分と Tone の EGT 再構築は `ChargenFaceGenInput` の係数/差分出力までを結線し、S3/S6 の計算適用は実データ host テストで検証した（プレビュー描画結線は別途）。
- S7 の外部重み供給元（ゲーム状態→animData 入力の呼出元）は v1004 §3 のとおり [部分確定] のまま。本実装は `NPC::facegenAnimWeights`（既定 0）を外部入力とし、毎フレームの `FaceGenAnimationData::updatePerFrame` 経由で getter 配列へ供給する。
- `uiValuesMatch` の Shape clamp 分岐は単一 UI 値では一致（true）を既定とし、`setUiValuesMatch` で切替可能にした。
