# #313 resize 時 main スレッドブロックの段階化（2026-12-19）

## 事実

- 対象問題: 実機 `G0011K0602760BPN` の `wm size 640x360` で main スレッドが
  `GLSurfaceView$GLThread.onWindowResize(GLSurfaceView.java:1789)` の
  `GLThreadManager` wait に入り、5 秒超で入力ディスパッチ ANR（#306 証跡）。
- ANR 証跡の確認（`premise_check.txt`）:
  - main: `GLThread.onWindowResize` で `GLThreadManager` 待ち（行 40）。
  - GL thread: `GameRenderer.onSurfaceCreated(GameRenderer.kt:136)` →
    `nativeInitEngine` → `Renderer::init` → `initGameSystems` →
    `ControlsOptionsUI::initialize` → `TextureLoader::loadTextureFromAsset`
    （行 331-355）。
  - 時系列: `onDestroy 15:42:38.933` → `onCreate 15:42:39.439` →
    `RetroFilter cleanup complete 15:42:39.848` →
    `ANR 15:42:45.826` → `RetroFilter::initialize(360, 640) 15:42:46.662` →
    `onSurfaceChanged 15:42:47.373/47.382`。
- 前提との差分: 指示書の「onSurfaceChanged 内のネイティブ再初期化」は、
  ANR トレース上は **`onSurfaceCreated` → `nativeInitEngine` → `Renderer::init`**
  の経路で発生している。`onSurfaceChanged` 自体は viewport 設定と
  `Renderer::resize()`（RetroFilter FBO/RBO 再生成）で、今回の段階化対象は
  後段の GL キャッシュ再構築。`nativeInitEngine` の同期初期化は本差分では
  変更していない（未確認・次を参照）。

## 実装

- 新規 `app/src/main/cpp/engine/surface_rebuild_scheduler.h`:
  - `SurfaceRebuildScheduler` の状態機械（`Idle` / `Rebuilding` / `Complete`）。
  - 上限は既定で `maxShadersPerFrame=1` / `maxTexturesPerFrame=4` /
    `maxTerrainCellsPerFrame=1`。
  - `begin()` で遅延キューを開始し、`beginFrame()` + `shaderBudget()` /
    `textureBudget()` / `terrainBudget()` + `consume*()` で 1 フレームごとに
    上限付きで進める。カテゴリごとに `shadersReady()` / `texturesReady()` /
    `terrainReady()` を持つ。
  - テスト用に `setDeferralEnabled(false)` で全遅延分を同期ドレインする
    陰性対照モードを持つ（本番は既定 true）。
- `app/src/main/cpp/engine/renderer.{h,cpp}`:
  - `Renderer::resize()` は同期必須分（viewport は `GameRenderer.onSurfaceChanged`、
    FBO/RBO は `RetroFilter::setNativeResolution`）を従来どおり実行し、末尾で
    `queueDeferredSurfaceWork()` を呼んで遅延キューを開始。同期区間の時間を
    `surfaceChanged native sync completed: WxH in N ms (target < 2000 ms)` で
    ログ出力。
  - 遅延分は `Renderer::render()` 先頭の `advanceSurfaceRebuild()` で 1 フレーム
    あたり shader 1 本 / texture 4 枚 / dense terrain cell 1 個に制限して処理:
    - shader 9 種（skinning/water/sky/interior/static/npc/objLod/terrain/placeholder）を
      `init*ShaderCache()` に分離し、通常描画パスは `Rebuilding` 中は該当スライス
      待ちでスキップ（`isRebuilding()`）。
    - landscape texture は `loadLandscapeTextureIntoCache()` に共通化し、
      再構築中は `advanceSurfaceRebuild()` が上限付きでロード。
    - dense terrain LRU は `deferredTerrainCells_` を上限付きで
      `expandCellTerrain()`。`renderTerrainMeshes()` と
      `updateDistantLodMeshes()` も再構築中は per-frame 予算に従う。
  - `resetRendererStaticGlCaches()` のキャッシュクリア順は不変
    （`deferred*` の clear は `cleanup()` の `resetRendererStaticGlCaches()`
    呼び出し後）。
- `app/src/main/cpp/engine/gl_safe_delete.h`:
  - #303 の `glIs*` guard を `deleteIfValid()` と各
    `deleteProgram/Framebuffer/Renderbuffer/Texture/VertexArray/Buffer`
    ラッパに集約。`renderer.cpp` の `resetRendererStaticGlCaches()` と
    `retro_filter.cpp` の `destroyFramebuffers()` / `cleanup()` の guard は
    同等の predicate → delete → id=0 を維持。
  - 既存の `renderer.cpp` 内 8 箇所の program link 失敗時 `glIsProgram` guard は
    そのまま。
- `app/src/main/java/com/example/oblivion/GameRenderer.kt`:
  - `onSurfaceCreated returned in N ms (target < 2000 ms)`、
    `onSurfaceChanged WxH returned in N ms (target < 2000 ms, budget=OK|OVER)`、
    `first draw frame after surface change returned in N ms (target < 2000 ms,
    budget=OK|OVER)` を追加（`surfaceChanged` 復帰時間計測用）。
- ホストテスト `app/src/main/cpp/tests/surface_rebuild_tests.{h,cpp}` を
  `tools/host_tests/run_host_tests.sh` と `host_runner_main.cpp` に登録。

## 検証

- `bash scripts/syntax_check_ui.sh`: `syntax_check_ui: OK (6 device-only TU(s))`
  （`syntax_check.log`）。renderer.cpp を含む device-only TU を
  `g++ -std=c++17 -fsyntax-only` で確認。
- ホストテスト（`host_tests.log`）:
  `OBLIVION_RUST_DIR=.../Oblivion_Android/rust OBLIVION_RUST_SKIP_BUILD=1
  bash tools/host_tests/run_host_tests.sh` → **EXIT=0 / ALL GREEN**、
  `suite_results=58`、`0 suite(s) failed, 0 suite(s) inconclusive`。
  `SurfaceRebuildTests`: Total 21 / Pass 21 / Fail 0。
  `negative_controls.log` に抜粋。
- `python3 scripts/precheck.py <対象ファイル列>`: `precheck: OK`
  （`precheck.log`。コミット前の引数なし実行では共用 `renderer.cpp` の
  レーン WARN 1 件のみで exit 0）。
- 0x501 guard 監査（`guard_audit.log`）: `renderer.cpp` の `glIsProgram` は
  8 箇所維持 + `resetRendererStaticGlCaches()` は `gl_safe_delete.h` の
  `deleteProgram` 経由。`glIsTexture/VertexArray/Buffer` と
  `retro_filter.cpp` の FBO/RBO/Texture/VAO/VBO は `gl_safe_delete.h` の
  各ラッパ内に移動。guard の除去なし。`gl_safe_delete.h` の predicate は
  `glIsProgram/Framebuffer/Renderbuffer/Texture/VertexArray/Buffer` の 6 種。

## 陰性対照（実測値）

- 陰性対照 1（遅延分を全部同期へ戻す）:
  `[#313] negative control 1 (deferral off): sync=35.20 ms items=33 |
  deferred max frame=6.52 ms frames=12 items=33`
  （33 項目を各 1 ms 相当で処理。同期ドレイン 35.20 ms に対し、段階化の
  最大フレーム 6.52 ms。テストは `syncMs > deferredMaxFrameMs` を PASS）。
- 陰性対照 2（`glIs*` guard を外す）:
  `[#313] negative control 2 (guard off): guarded_0x501=0 unguarded_0x501=1
  log="s_glDeleteProgram: GL error 0x501 condition [!isShaderOrProgramObject]"`
  （guard ありは 0x501 ログ 0 件、guard を外した偽 GL は 0x501 相当を 1 件。
  テストは guarded=0 / unguarded=1 / log に 0x501 を含むことを PASS）。
- 復元後: 上記テストの後続ケース（直後の reset 状態確認を含む）と
  ホストテスト全体 58 suite が ALL GREEN（EXIT=0）。

## 未確認

- 実機 `G0011K0602760BPN` は未接続（2026-12-19 時点の `adb devices` は
  `emulator-5554` のみ）。実機での `wm size` 再生成、`onSurfaceCreated` /
  `onSurfaceChanged` / 初回 frame の実測 ms、ANR 再発有無、0x501 再発有無は
  **未実施・未確認**。実機受入完了とはしていない。
- エミュレータでの APK ビルド・インストール・`wm size` 検証も未実施。
- `onSurfaceCreated` → `nativeInitEngine` → `Renderer::init` →
  `initGameSystems` と旧 Renderer の destruction は同期のまま残っている。
  6.5 秒の主因がこの経路にある場合、`surfaceChanged` 復帰 2 秒未満は
  実機で満たない可能性がある（前提との差分を参照）。次段の設計判断が必要。
- 画面の見た目変更はなし（実機/エミュレータの画素比較は未実施）。

## 次

- verifier 独立検証（差分・テスト・陰性対照の再実行）。
- 実機接続後に `docs/evidence/313/` へ logcat を保存し、以下を grep:
  `onSurfaceCreated returned in`, `onSurfaceChanged .* returned in`,
  `first draw frame after surface change returned in`,
  `surfaceChanged native sync completed`, `SurfaceRebuild queued|frame=|complete`、
  `0x501`, `ANR in`, `Fatal signal`。
- `onSurfaceCreated` の 6.5 秒同期区間を次のチケットで扱う場合は、
  `nativeInitEngine` の旧 Renderer 破棄・`initGameSystems` の分割/遅延を
  別途設計する（本差分のスコープ外）。
