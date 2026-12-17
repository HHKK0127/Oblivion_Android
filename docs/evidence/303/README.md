# #303 0x501 特定・GL 名 guard・観測ログ（2026-12-17）

## 0x501 (GL_INVALID_VALUE) の発生源と修正

- 症状: 初回起動では出ず、`wm size` による Activity/EGL 再生成直後の
  `RetroFilter::createFramebuffers` の `checkGLError` で `INVALID_VALUE (0x501)` が 1 回。
- 診断: `createFramebuffers` の各 GL 呼び出し直後に `glGetError()` を置くと最初の
  `glGenFramebuffers` で既に pending 0x501 を検出。`Renderer::cleanup` 入口と
  `RetroFilter::cleanup` 入口でも pending を確認し、`glDeleteProgram` 実行直後に
  再現することを確認。emulator の goldfish encoder ログ:
  `s_glDeleteProgram:2026 GL error 0x501 condition [!isShaderOrProgramObject]`。
  診断表示では全プログラムで `glIsProgram(...)=0`（例: `UIDrawHelper::cleanup: color id=6 isProgram=0 pre=0x0 err=0x501`、
  `ShaderProgram::cleanup id=30 isProgram=0 preErr=0x0 err=0x501`）。
- 原因: `nativeInitEngine` は新しい EGL コンテキストの `onSurfaceCreated` 上で
  旧 `Renderer::cleanup()` を呼ぶ。旧コンテキストの program 名は新コンテキストに
  存在せず、`glDeleteProgram` が 0x501 を出して pending になり、次回の
  `createFramebuffers` に持ち越されていた。
- 修正（commit `a0aaa208`）:
  - すべての `glDeleteProgram` を `glIsProgram` guard 付きに変更
    （ShaderProgram, UIDrawHelper, DebugDraw, TextRenderer, TitleScreen,
    Cube, Renderer 各シェーダ, video_renderer, distant_lod_manager, gl_raii）。
  - RetroFilter の FBO/RBO/テクスチャ削除も `glIsFramebuffer`/`glIsRenderbuffer`/
    `glIsTexture` guard。cleanup 末尾で framebuffer/renderbuffer/texture/program/
    VAO/VBO のバインドを 0 に戻す。
  - createFramebuffers の各 GL 呼び出し直後に `RETRO_CHECK_GL`（glGetError drain）を置き、
    失敗した呼び出し名と行を 1 行ログにする。
- 検証（最終 APK, emulator-5554, pid 7287）: `wm size 1280x720` → `1920x1200` →
  `1280x720` の再生成 3 回連続（`RetroFilter::initialize` 計 4 回、reset 含む）で
  `0x501=0 / GL error=0 / Fatal signal=0 / ANR=0`、同一 PID 生存。`recreate3_log.txt`。
  修正前は同じ操作で 0x501 が cleanup ごとに記録され、初回は pending が次回 init に漏れていた。

## 観測ログ（commit `f58916ca`）

- `renderNpcMeshes: candidates=N drawn=M parts=P` を変化時に 1 行出力。
  - cell (10,2) listener (43156,4296,10856): `candidates=163 drawn=4 parts=18`
  - 遠方 cell (0,40) listener (2048,35616,165888): `candidates=163 drawn=0 parts=0`
  - `candidates_drawn.txt`。
- `AssetManager: hit archive=<index>/<count> stickyBefore=<n> path=<candidate>` を
  `describeAsset`（console `resolveasset`）ヒット時に 1 行出力。
  - 重複キー `meshes/characters/_male/skeleton.nif` は sticky なし（stickyBefore=0）で
    `archive=0/3`（Oblivion - Meshes.bsa）。
  - SI 専用 `trees/maniabush01.spt` を引いて sticky=2 にした後は、同じ重複キーが
    stickyBefore=2 で `archive=2/3`（DLCShiveringIsles - Meshes.bsa）。
  - 検証のため端末へ `DLCShiveringIsles - Meshes.bsa` を一時配置（122,339,871 B、検証後削除）。
  - `archive_sticky_hit.txt`。

## 端末・ビルド

- `emulator-5554`（Pixel_API34, 1920x1200 / 240dpi, Android 14, x86_64）。
- `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64` BUILD SUCCESSFUL（APK 導入は `adb install -r -t`）。
- 関連 commit: `a0aaa208`, `f58916ca`（push 済み）、CI 結果は tmp/re/v950 に記録。

## 参考: 診断ログ

`diagnostic_excerpt.txt` に、原因特定時に見えた pending 0x501 と
`glIsProgram=0` の実機ログ抜粋を残す。

## 補足: glDeleteProgram だけを guard した理由（GL 仕様）

GL 仕様上、未生成・無効な名前の削除がエラーになるのは **program のみ**（`glDeleteProgram`）。
`glDeleteTextures` / `glDeleteBuffers` / `glDeleteVertexArrays` は未知の名前を黙って無視するため、
0x501 対策として全削除を guard する必要はない。差分を膨らませないため、`glIsProgram` guard を
全 `glDeleteProgram` に限定し、RetroFilter の FBO/RBO/texture と UIDrawHelper の補助的な
`glIs*` 確認は限定的に置いた。

## コンテキスト喪失後の GL id 再生成監査（2026-12-17 追記）

- 対象: Activity/EGL 再生成後に旧コンテキストの id が残る経路。
- 監査結果（[確定(命令)] コード実読 + 実機）:
  - `engine/renderer.cpp` の関数内 static GL キャッシュをファイルスコープへ移し、
    `resetRendererStaticGlCaches()` で全クリア（`skinningShader`, `waterShader`,
    `skyProgram/skyVao/skyVbo/skyIbo/skyIndexCount`, `interiorShader`, `staticShader`,
    `npcShader`, `objLodShader`, `meshCache`, `unresolvedObjLodMeshes`, `terrainShader`,
    `landscapeTextureCache/Use/Failures/Frame/Loaded`, `phShader/phVAO/phVBO/phIBO/phIndexCount`,
    `unresolvedNpcMeshes`, `unresolvedStaticMeshes`, `g_denseTerrainLru`）。
    `Renderer::cleanup()` から呼び出し（commit `c126d60c`）。
  - `DistantLodManager` シングルトンは `cleanup()` が呼ばれておらず shader/horizon ring の
    GPU キャッシュが残るため、`OriginalLodProvider` / `OriginalObjectLodProvider` reset 後に
    `DistantLodManager::instance().cleanup()` を追加。
  - 既に再生成経路あり: `UIDrawHelper::cleanup()`（static 全 id を 0） /
    `TitleScreen` デストラクタ（s_oesProgram/VAO/VBO を 0） / `DebugDraw::shutdown()` /
    `TextRenderer::cleanup()` / `TextureLoader::clearCache()` / `RetroFilter::destroyFramebuffers()`。
  - 全員が再有効化を待つ処理は `Renderer::cleanup()` の二重呼び出し（explicit + ~Renderer）に
    対しても冪等（前回の cleanup 修正 + 各 guard）。
- 実機再生成 3 回 + 画素確認（emulator-5554）:
  - `wm size 640x360 -> 1920x1200 -> 640x360` の 3 回連続再生成（`RetroFilter::initialize` 3 回）、
    `0x501=0 / GL error=0 / Fatal signal=0 / ANR=0`、同一 PID 11803 生存。
  - 再生成後に再入場して cell (10,2) の NPC 体と `readbook 0x00002DAB` の紙面を撮影し、
    再生成前の同一カメラ・同一画面と画素比較（`pixel_report.txt`、画像は
    `baseline_npc_10_2.png` / `after3_npc_10_2.png` / `baseline_book.png` / `after3_book.png`）:
    - 本の紙領域 mean_abs_diff=0.000 / diff>10=0.000%
    - NPC 領域 mean_abs_diff=0.005 / diff>10=0.000%
  - 端末データは一時配置した SI BSA を削除済み。実機 G0011K0602760BPN は 17:4x に一瞬
    adb へ現れたが検証前に切断され、実 GPU での再生成 3 回は未実施（tsumugi #306 に起票）。

## 補足: CI の host 回帰と修正

- `a0aaa208` の `glIs*` guard 追加後、host 用 GLES3 スタブヘッダ/実装に `glIs*` が無く
  CI run 818（f58916ca）・819（196e8e25）の Native C++ host tests / New game host smoke が
  コンパイル/リンク失敗した。
- commit `5c45daf1` で `tools/host_tests/stubs/GLES3/gl3.h` に 6 関数の宣言、
  `tools/host_tests/host_gl_stubs.cpp` に定義（GL_TRUE 返し）を追加。
  ローカル host: `HOST RUNNER: ALL GREEN (57 suites, EXIT=0)`（`/tmp/opencode/host_305.log`）。
