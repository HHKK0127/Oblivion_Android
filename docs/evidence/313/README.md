# #313 resize 時 main スレッドブロックの段階化（2026-12-19〜20、branch `313-staged-resize`）

## 事実（前提）

- 元 ANR 証跡は `premise_check.txt`（#306 `retry14`）。実機 `G0011K0602760BPN` で
  `wm size 640x360` 時に main スレッドが
  `GLSurfaceView$GLThread.onWindowResize(GLSurfaceView.java:1789)` の
  `GLThreadManager` wait に入り、5 秒超で入力ディスパッチ ANR。
  同時刻の GL thread は
  `GameRenderer.onSurfaceCreated(GameRenderer.kt:136)` → `nativeInitEngine` →
  `Renderer::init` → `initGameSystems` → `ControlsOptionsUI::initialize` →
  `TextureLoader::loadTextureFromAsset`。
- 指示書前提の「onSurfaceChanged 内のネイティブ再初期化」に対し、ANR の
  GL thread 経路は `onSurfaceCreated` 側だった（`premise_check.txt`）。
- 検証端末: `emulator-5554` のみ接続。実機 `G0011K0602760BPN` は未接続のため
  実機検証は未実施。

## 実装

- 同期必須と遅延分の分離（`app/src/main/cpp/engine/renderer.{h,cpp}`）:
  - 新規 `Renderer::initSync(width, height)` を `nativeInitEngine` から呼ぶ。
    同期必須のみ: `LocalizationManager::initializeCore()`、`SettingsManager`、
    `TextRenderer::initialize()`（core atlas/Latin shader、CJK は遅延）、
    LoadingScreen / TitleScreen（data path が使える場合は LauncherScreen を
    遅延化）、`RetroFilter::initializeFramebuffers()`（FBO/RBO のみ）。
  - 残り 18 件の startup job を `queueStartupDeferredJobs()` で登録し、
    `advanceDeferredInit()` が毎フレーム 1 job（初回フレームは描画専念のため
    skip）実行。完了まで `initialized=false`、`render()` は
    `renderStartupOnly()` で viewport clear + loading/title を描画し、
    `onTouchEvent` / `onScrollWheel` / `handleBackKey` / `nativeOnKeyPress` は
    ignore。job 名: `localization.jpwiki`, `text.cjkFonts`, `ui.launcher`,
    `retro.filterShaders`, `ui.fontsA`, `ui.fontsB`, `core.gameManagers`,
    `gameData.bsaAndScenario`, `ui.panelsA`, `ui.panelsB`, `ui.debug`,
    `console.refs.debugTools`, `options.A`, `options.B`, `saveLoadUI`,
    `audio.script.physics`, `map.inventory`, `lateIntegration`。
  - `RetroFilter`: `initializeFramebuffers()` / `initializeShadersAndQuad()` に
    分割（既存 `initialize()` は両方呼ぶ互換ラッパ）。
  - `LocalizationManager`: `initializeCore()` / `loadJpwikiDataDeferred()`。
  - `TextRenderer`: `initialize()` から CJK フォントロードを外し
    `loadCjkFonts()` を追加。
- 旧 Renderer 破棄の非ブロック化（`jni_bridge.cpp`, `renderer.cpp`,
  `texture_loader.cpp`, `asset_manager.cpp`）:
  - `nativeInitEngine` は旧 Renderer を `cleanupForContextSwitch()` で同期
    cleanup（GPU cache/DDS のみ、Launcher/Title/Loading 破棄、
    `AssetManager::cleanupForContextSwitch()`）。WorldManager の cell 破棄は
    retired destructor 側へ遅延。旧 EGL context の texture 名は新 context で
    無効なので `TextureLoader::setSuppressDeletesForContextSwitch(true)` 中は
    `glDeleteTextures` を呼ばず ID だけ内包状態から外す。
  - 旧 Renderer は `suppressDestructorCleanup()` 後に `g_retiredRenderers` へ
    retain し、`nativeRenderFrame` の frame >= 2 で
    `isReadyForDeferredDelete()`（in-flight ESM parse が終わるまで待つ）の
    ものだけを background thread の `delete` で破棄（thread_local suppress）。
    in-flight parse の join による 9〜10 秒ブロックを回避。
  - `nativeSetDataPath` は path を `g_pendingDataPath` に保存するだけにし、
    旧 Renderer 上で `loadBSAArchives()` を走らせない。
- resize の段階化（`engine/surface_rebuild_scheduler.h`, `renderer.cpp`）:
  - `SurfaceRebuildScheduler`（状態 `Idle`/`Rebuilding`/`Complete`、上限
    shader=1 / texture=4 / terrainCell=1 / layoutUpdate=1、`beginFrame()` ごとに
    予算 reset、`setDeferralEnabled(false)` はテスト用同期ドレイン）。
  - `Renderer::resize()` は同期必須（viewport, TextRenderer, PlaceholderAssets,
    RetroFilter `setNativeResolution`）のみ実行し、UI レイアウト/ボタン群は
    `deferredUiLayoutPending_` として scheduler の `LayoutUpdates` で次フレーム処理。
    同一 EGL context の resize でも pending>0。
  - `Renderer::render()` 先頭の `advanceSurfaceRebuild()` で上限付き前進。
  - `renderTerrainMeshes()` / `renderDistantLod()` / `updateDistantLodMeshes()` /
    各 shader init から Rebuilding 中の early return / texture・terrain budget
    skip を撤去し、未初期化 shader は inline init、未キャッシュ texture/terrain は
    inline load にして描画欠けを防止（prewarm の上限は維持）。
  - `resetRendererStaticGlCaches()` のクリア順は不変。
- 0x501 guard 維持（`engine/gl_safe_delete.h`）:
  - `deleteIfValid()`（`glIs*` predicate → delete → id=0）と 6 種ラッパ
    （Program/Framebuffer/Renderbuffer/Texture/VertexArray/Buffer）。
  - `resetRendererStaticGlCaches()` の 4 箇所と `retro_filter.cpp` の FBO/RBO/
    Texture/VAO/VBO 5 箇所は同ラッパへ移管。`renderer.cpp` の既存
    `glIsProgram` 8 箇所は維持。
- 計測ログ（`GameRenderer.kt`）:
  - `onSurfaceCreated returned in N ms (target < 2000 ms)`
  - `onSurfaceChanged WxH returned in N ms (target < 2000 ms, budget=OK|OVER)`
  - `first draw frame after surface change returned in N ms (target < 2000 ms, budget=OK|OVER)`
- テスト（`tests/surface_rebuild_tests.{h,cpp}`, `tools/host_tests/`）:
  - scheduler のカテゴリ上限・状態遷移・`LayoutUpdates`・陰性対照 25 tests。

## 検証

- 構文検査: `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (6 device-only TU(s))`
  （`syntax_check.log`）。
- ホストテスト（`host_tests.log`）:
  `OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust OBLIVION_RUST_SKIP_BUILD=1 bash tools/host_tests/run_host_tests.sh`
  → EXIT=0、`=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`、
  `suite_results=58`、`SurfaceRebuildTests: Total 25 | Pass 25 | Fail 0`。
- precheck（`precheck.log`）: `python3 scripts/precheck.py` → exit 0、
  `WARN: 共用ファイル: renderer.cpp — 触った関数をコミット本文に書いたか確認`、
  `precheck: OK (1 warning(s))`。`git diff --check` exit 0。
- guard 監査（`guard_audit.log`）: `gl_safe_delete.h` に 6 predicate +
  `deleteIfValid` 7 箇所、`renderer.cpp` に `glIsProgram` 8 / `gl_safe::` 4、
  `retro_filter.cpp` に `gl_safe::` 5。guard 除去なし。
- 陰性対照（unit-level 補助は `negative_controls.log`、実測は
  `negative_controls/README.md` と full log）:
  - ホスト単体テスト（補助、実 GL 証跡ではない。`FakeGl` は 0x501 文字列を模擬）:
    deferral off `sync=35.72 ms items=33 | deferred max frame=6.61 ms frames=12 items=33`、
    guard off `guarded_0x501=0 unguarded_0x501=1`。復元後 25/25。
  - 実経路 NC1（`negative_controls/nc1_deferral_off.log`、一時ビルド
    md5 `5aa19e52adccdbbf596bf314fe6bb1ec`、patch `nc1_deferral_off_and_broken_draw.patch`）:
    deferral off の実 `Renderer::initSync` で
    `NEGATIVE_CONTROL_NC1: startup deferral disabled; 18 job(s) drained synchronously`、
    `InitSync completed sync essentials in 5751.6 ms`、
    `onSurfaceCreated returned in 5772 ms (target < 2000 ms)`（通常ビルドは最大 1572 ms）。
  - 実 GL/エミュレータ 0x501 NC2（`negative_controls/nc2_guard_off.log`、一時ビルド
    md5 `c90f3b3828f3a566f6e8685cb15a7ac5`、patch `nc2_guard_off.patch`）:
    guard off で `wm size 640x360` 後、full log に
    `emuglGLESv2_enc ... s_glDeleteProgram:2026 GL error 0x501 condition [!isShaderOrProgramObject]`
    8 行 + `RetroFilter: GL error after gen sceneFBO (line 103): 0x501`（計 9 行、`nc2_guard_off_grep.txt`）。
    通常ビルドの full log は 0 行。
  - 画面差分 NC3（`negative_controls/pixel_compare_negative_control.txt`）:
    NC1 描画欠け注入フレーム（`nc1_broken_draw_magenta.png`、実 screencap）は
    `mean_rgb_sum_diff=461.122` / `pixels_diff_gt30=100.00%`（baseline 比）、
    実 emulator 黒フレーム捕獲は `143.966` / `99.99%` で検出可能。
    通常ビルドの baseline vs settled は `0.209〜0.320` / `0.49〜0.69%`。
- エミュレータ実測（`emulator/`、`emulator-5554`、x86_64 APK md5
  `26b085651a0a1a2a67c2d8ec1e936f30` / size 141444220、PID 19712）:
  - 使用 APK は `C:/Users/hiroki.kogarumai/tmp_head_build/app/build/intermediates/apk/debug/app-debug.apk`。
  - `startup`: `onSurfaceCreated returned in 1298 ms`、`onSurfaceChanged 1920x1200 returned in 63 ms`、
    `first draw frame ... 1431 ms`、合計 1360 ms、`InitSync completed ... 1253.2 ms`、
    `InitDeferred complete: 18 job(s) in 18 frame(s)`。
  - `trans1 640x360`: created 1114 / changed 16 / frame 1232 ms、合計 1128 ms、InitSync 620.8 ms。
  - `trans2 1920x1200`: created 1510 / changed 49 / frame 1695 ms、合計 1572 ms、InitSync 1150.8 ms。
  - `trans3 640x360`: created 1102 / changed 28 / frame 1203 ms、合計 1132 ms、InitSync 943.1 ms。
  - `trans4 1920x1200`: Android config 再生成連鎖で 3 cycle（各 cycle 合計 954 / 527 / 439 ms、
    created 938 / 511 / 384 ms、changed 14 / 15 / 54 ms、frame 1059 / 581 / 535 ms、
    InitSync 589.3 / 387.9 / 311.8 ms）。Retired Renderer 3 件は background dispatch、
    `still parsing` 0。
  - 全 cycle の最大 `onSurfaceCreated CALLED → onSurfaceChanged returned` = **1572 ms**（<2000 ms）。
  - 全 5 本の full log をスキャンし `0x501`=0、`GL error`=0、`GL Error`=0、
    `Fatal signal`=0、`FATAL EXCEPTION`=0、`ANR in`=0、`am_anr`=0、`am_kill`=0、
    `CRITICAL`=0（`emulator/scan_summary.txt`、full log の size/md5 も記載）。
    full log は `emulator/{startup,trans1_640x360,trans2_1920x1200,trans3_640x360,trans4_1920x1200}.log`
    に全文保存（git diff --check 用に trailing spaces/tabs のみ正規化し、size/md5 は保存後ファイルの値）。
    独立再確認: `grep -c 0x501 docs/evidence/313/emulator/*.log` → 全 0。
  - 画素比較（`emulator/pixel_compare.txt`、Pure Python PNG decode）:
    baseline / settled はすべて 1920x1200 または 640x360 で nonblack(>20)=100.00%、
    mean_rgb 47.76〜49.16。baseline vs trans2 settled:
    `mean_rgb_sum_diff=0.209`, `pixels_diff_gt30=0.49%`。
    baseline vs trans4 settled: `mean_rgb_sum_diff=0.320`, `pixels_diff_gt30=0.69%`。
    firstframe vs settled: trans1 `1.179 / 2.20%`, trans2 `0.696 / 1.32%`,
    trans3 `0.803 / 1.76%`。trans4_firstframe は Android config 再生成 cycle の合間に
    screencap が入ったため黒画像となり描画観測に使わず除外（settled と baseline で比較）。
  - 画面差分スクショは `emulator/*.png`（baseline, trans1..4 settled, trans1..3 firstframe）。
  - エミュレータ 0x501=0 と画面差分は上記 full log / 画素比較の実測。陰性対照の
    実経路・実 GL 0x501・画面差分は `negative_controls/`（NC1/NC2/NC3）参照。
- master 最新 `9cc3301e`（少なくとも要求の `cbd387f5` を含む）へ rebase（衝突なし）。
  本 worktree の branch `313-staged-resize` はローカル commit のみで未 push。

## 未確認

- 実機 `G0011K0602760BPN` は未接続。実機での `wm size` 往復、ANR 再発、0x501 再発、
  `onSurfaceCreated → onSurfaceChanged` 2 秒未満、画面差分は未実施・未確認。
- 陰性対照 NC1/NC2 は一時ビルド（patch 適用）の実測であり、NC2 の
  `onSurfaceCreated returned 3924 ms` は guard off 特有の遅延ではなく同時刻の
  emulator 負荷を含むため時間基準には使用しない（時間基準は NC1 と positive final）。
- 追加のエミュレータ反復 run は、長時間稼働 emulator の `adb exec-out screencap` が
  数十秒ブロックして GPU を止め、アプリ外要因で `InitSync` が数秒に伸びたため
  計測から除外した（上記 final 実測は screencap 完了前に取得した 1 周の full log）。
- `Retired Renderer` の background thread 実行時間はログ上 `dispatch` のみで、
  background `delete` 完了までの厳密な所要は未計測。

## 次

- verifier 独立検証（差分・MUST 指摘 6 点・テスト・陰性対照）。
- 実機接続後に `docs/evidence/313/emulator/` と同様の logcat / スクショ / 画素比較を採取。
