id: v950
title: #303 残件フォローアップレポート（2026-12-17）
claim: 根拠区分: [確定(命令)]（実機 logcat / コマンド出力を原文引用）/ [部分確定] / [推測]。
status: confirmed
kind: 確定
targets: 0x501, 0x720, 0x1200
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-17
split: none
claims:
  - {target: 0x501, status: hypothesis, text: "### 1. INVALID_VALUE (0x501) の発生源特定と解消"}
  - {target: 0x501, status: hypothesis, text: "`glGenFramebuffers` で既に pending 0x501 を検出した（`RetroFilter: GL error after gen sceneFBO (line 100): 0x501`）。"}
  - {target: 0x501, status: hypothesis, text: "`emuglGLESv2_enc: ... GL2Encoder.cpp:s_glDeleteProgram:2026 GL error 0x501 condition [!isShaderOrProgramObject]`。"}
  - {target: 0x0, status: hypothesis, text: "診断時の `glIsProgram` は全て 0（例: `UIDrawHelper::cleanup: color id=6 isProgram=0 pre=0x0 err=0x501`、"}
  - {target: 0x0, status: hypothesis, text: "`ShaderProgram::cleanup id=30 isProgram=0 preErr=0x0 err=0x501`）。"}
  - {target: 0x501, status: hypothesis, text: "`glDeleteProgram` が 0x501 を記録して pending になり、次回の `RetroFilter::createFramebuffers` の"}
  - {target: a0aaa208, status: hypothesis, text: "- [確定(命令)] 修正 commit `a0aaa208`:"}
  - {target: 0x720, status: hypothesis, text: "- [確定(命令)] 検証: 最終 APK を `emulator-5554` に導入し `wm size 1280x720 -> 1920x1200 -> 1280x720` で"}
  - {target: 0x501, status: hypothesis, text: "`summary: RetroFilter::initialize=4 0x501=0 GLerror=0 FatalSignal=0 ANR=0`、同一 PID 7287 生存。"}
  - {target: 0x501, status: hypothesis, text: "修正前は再生成ごとに 0x501 が記録され、初回 init に pending が漏れていた。"}
  - {target: f58916ca, status: hypothesis, text: "- [確定(命令)] commit `f58916ca`: `renderNpcMeshes` の候補数を `bodyMeshes` または `bodyMeshPaths` を持つ NPC とし、"}
  - {target: f58916ca, status: hypothesis, text: "- [確定(命令)] commit `f58916ca`: `AssetManager::describeAsset`（console `resolveasset` 経由のみ）にヒット時 1 行"}
  - {target: 09414877, status: hypothesis, text: "- [確定(命令)] `09414877`（docs commit）: Android CI run 817 success（全 blocking job）、Real-data gates run 356 success。"}
  - {target: f58916ca, status: hypothesis, text: "- [確定(命令)] `f58916ca`（本フォローアップのコード commit）: Real-data gates run 357 success、"}
  - {target: f58916ca, status: hypothesis, text: "Android CI run 818 は 17:14 時点で in_progress（`git rev-parse origin/master` = `f58916ca`）。"}
  - {target: 4eff70d6, status: hypothesis, text: "### 6. `4eff70d6` の件"}
  - {target: 4eff70d6, status: hypothesis, text: "- [確定(命令)] `4eff70d6` は push 済みのため履歴書き換えはせず、`docs/todo.md` を同梱する commit message に"}
  - {target: a0aaa208, status: hypothesis, text: "`(#NNN)` を必須とする運用を採用。今回の `a0aaa208` / `f58916ca` は message に `(#303)` を記載済み。"}
  - {target: 0x501, status: hypothesis, text: "- 条件1（0x501 の発生源を 1 行特定 → 順序/guard 修正 → 3 回連続 0）: PASS（`s_glDeleteProgram` の 0x501 と `glIsProgram=0` を特定、`a0aaa208`、再生成 3 回で 0x501=0 / GL error=0）"}
  - {target: 09414877, status: hypothesis, text: "- 条件5（09414877 の CI 完了確認）: PASS（run 817 / 356 success）"}
  - {target: f58916ca, status: hypothesis, text: "- `f58916ca` の Android CI run 818 は 17:14 時点で in_progress（Real-data gates 357 は success）。"}
  - {target: 0x501, status: hypothesis, text: "- 実機観測は `emulator-5554`（SwiftShader/goldfish encoder）のみ。実 GPU/他デバイスでの 0x501 再現性は未確認（今回の guard は GL 仕様上安全な `glIs*` 判定）。"}
  - {target: 0x501, status: hypothesis, text: "- 0x501 以外の stale 名削除（`glDeleteVertexArrays`/`glDeleteBuffers`/`glDeleteTextures` の未 guard 箇所）はエラーログを出さないため今回は触っていない（一部は guard 済み）。"}
  - {target: f58916ca, status: hypothesis, text: "- `f58916ca` の Android CI run 818 の完了確認（成功見込み）。"}
値表: claims.tsv#49548-49571, targets.tsv

# #303 残件フォローアップレポート（2026-12-17）

根拠区分: `[確定(命令)]`（実機 logcat / コマンド出力を原文引用）/ `[部分確定]` / `[推測]`。

## 事実

### 1. INVALID_VALUE (0x501) の発生源特定と解消

- [確定(命令)] 診断: `createFramebuffers` の各 GL 呼び出し直後に `glGetError()` を置くと、最初の
  `glGenFramebuffers` で既に pending 0x501 を検出した（`RetroFilter: GL error after gen sceneFBO (line 100): 0x501`）。
  `Renderer::cleanup` 入口では 0、`RetroFilter::cleanup` 入口では clean で、その間の `glDeleteProgram` 実行後に
  再現した。emulator goldfish encoder のログは
  `emuglGLESv2_enc: ... GL2Encoder.cpp:s_glDeleteProgram:2026 GL error 0x501 condition [!isShaderOrProgramObject]`。
  診断時の `glIsProgram` は全て 0（例: `UIDrawHelper::cleanup: color id=6 isProgram=0 pre=0x0 err=0x501`、
  `ShaderProgram::cleanup id=30 isProgram=0 preErr=0x0 err=0x501`）。
- [確定(命令)] 原因: `jni_bridge.cpp` の `nativeInitEngine` は新しい EGL コンテキストの `onSurfaceCreated` 上で
  旧 `g_renderer->cleanup()` を呼ぶ。旧コンテキストの program 名は新コンテキストに存在せず、
  `glDeleteProgram` が 0x501 を記録して pending になり、次回の `RetroFilter::createFramebuffers` の
  `checkGLError` に持ち越されていた。指示の「古い名前の attach」ではなく「古い名前の delete」だった。
- [確定(命令)] 修正 commit `a0aaa208`:
  - 全 `glDeleteProgram` を `glIsProgram` guard に統一（`shader.cpp`, `ui_draw_helper.cpp`, `debug_draw.cpp`,
    `text_renderer.cpp`, `title_screen.cpp`, `cube.cpp`, `renderer.cpp` の各シェーダ削除, `video_renderer.cpp`,
    `distant_lod_manager.cpp`, `gl_raii.h`）。`glDeleteVertexArrays`/`glDeleteBuffers` の一部も `glIs*` guard。
  - `RetroFilter::destroyFramebuffers` の FBO/RBO/texture 削除を `glIsFramebuffer`/`glIsRenderbuffer`/`glIsTexture` guard。
    `cleanup()` 末尾で `glBindFramebuffer/Renderbuffer/Texture/UseProgram/VertexArray/Buffer` を 0 に戻す。
  - `RetroFilter::createFramebuffers` の各 GL 呼び出し直後に `RETRO_CHECK_GL`（glGetError drain）を置き、
    失敗時に呼び出し名・行・エラーコードを 1 行で出す。
- [確定(命令)] 検証: 最終 APK を `emulator-5554` に導入し `wm size 1280x720 -> 1920x1200 -> 1280x720` で
  再生成 3 回連続（reset を含む `RetroFilter::initialize` は計 4 回）:
  `summary: RetroFilter::initialize=4 0x501=0 GLerror=0 FatalSignal=0 ANR=0`、同一 PID 7287 生存。
  修正前は再生成ごとに 0x501 が記録され、初回 init に pending が漏れていた。
  証拠: `docs/evidence/303/recreate3_log.txt` / `diagnostic_excerpt.txt`。
  `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64` BUILD SUCCESSFUL。

### 2. `candidates/drawn` ログと遠方セル `drawn=0`

- [確定(命令)] commit `f58916ca`: `renderNpcMeshes` の候補数を `bodyMeshes` または `bodyMeshPaths` を持つ NPC とし、
  `(candidates, drawnActors, drawnParts)` が変化したときに
  `renderNpcMeshes: candidates=%zu drawn=%zu parts=%zu` を 1 行出力。
- [確定(命令)] 実機最終 APK:
  - cell (10,2), listener (43156,4296,10856): `renderNpcMeshes: candidates=163 drawn=4 parts=18`
  - 遠方 cell (0,40), listener (2048,35616,165888): `renderNpcMeshes: candidates=163 drawn=0 parts=0`
  - 証拠: `docs/evidence/303/candidates_drawn.txt`。

### 3. 重複ハッシュキーの実機解決索引（sticky 有無）

- [確定(命令)] commit `f58916ca`: `AssetManager::describeAsset`（console `resolveasset` 経由のみ）にヒット時 1 行
  `AssetManager: hit archive=<index>/<archives> stickyBefore=<n> path=<candidate>` を追加。
- [確定(命令)] 端末へ `DLCShiveringIsles - Meshes.bsa`（122,339,871 B）を一時配置し、3 archives
  （index 0=`Oblivion - Meshes.bsa`, 1=`Oblivion - Misc.bsa`, 2=`DLCShiveringIsles - Meshes.bsa`）で実測:
  - `resolveasset meshes/characters/_male/skeleton.nif`（重複キー、base と SI に存在）:
    `AssetManager: hit archive=0/3 stickyBefore=0 path=meshes/characters/_male/skeleton.nif`
  - `resolveasset trees/maniabush01.spt`（SI 専用）:
    `AssetManager: hit archive=2/3 stickyBefore=0 path=trees/maniabush01.spt`
  - 同じ重複キーを再 lookup:
    `AssetManager: hit archive=2/3 stickyBefore=2 path=meshes/characters/_male/skeleton.nif`
- [確定(命令)] 上記 2 回の重複キー lookup で解決索引が 0→2 に変わることを確認（sticky 無し/有り）。
  検証後、一時 SI BSA と端末側一時ファイルを削除し元の 2 archives に復元。
  証拠: `docs/evidence/303/archive_sticky_hit.txt`。

### 4. #299 の別チケット

- [確定(命令)] tsumugi `#304` を起票（priority medium, assignee `lane:assets`, tag `#299`）:
  - 範囲: `renderer.cpp:1203-1209` の console `equip`/`unequip` stub 実装、`UIInventoryPanel` からの equip 呼出し追加。
  - 受入: 2 スロット ARMO を console と UI の両経路で装備し、`getAllEquipped` の 1 回計上と旧アイテムの全スロット解除を実機確認。
  - `#299` note の「UI 経路 未検証」は維持（version 6）。

### 5. CI 完了確認

- [確定(命令)] `09414877`（docs commit）: Android CI run 817 success（全 blocking job）、Real-data gates run 356 success。
  `tmp/re/v949_ci_recovery_side_effects.md` の未確認欄を更新済み。
- [確定(命令)] `f58916ca`（本フォローアップのコード commit）: Real-data gates run 357 success、
  Android CI run 818 は 17:14 時点で in_progress（`git rev-parse origin/master` = `f58916ca`）。

### 6. `4eff70d6` の件

- [確定(命令)] `4eff70d6` は push 済みのため履歴書き換えはせず、`docs/todo.md` を同梱する commit message に
  `(#NNN)` を必須とする運用を採用。今回の `a0aaa208` / `f58916ca` は message に `(#303)` を記載済み。
  （`docs/todo.md` は tsumugi hook が自動更新するが、今回の commit では staged 変更なし。）

## 判定

- 条件1（0x501 の発生源を 1 行特定 → 順序/guard 修正 → 3 回連続 0）: PASS（`s_glDeleteProgram` の 0x501 と `glIsProgram=0` を特定、`a0aaa208`、再生成 3 回で 0x501=0 / GL error=0）
- 条件2（`candidates/drawn` ログで遠方 `drawn=0`）: PASS（`candidates=163 drawn=4` → `candidates=163 drawn=0`）
- 条件3（重複キーの解決索引を sticky 有無で実機 2 回）: PASS（`archive=0/3 stickyBefore=0` → `archive=2/3 stickyBefore=2`）
- 条件4（#299 別チケット起票・範囲固定）: PASS（`#304`, lane:assets、#299 note 維持）
- 条件5（09414877 の CI 完了確認）: PASS（run 817 / 356 success）

## 未確認

- `f58916ca` の Android CI run 818 は 17:14 時点で in_progress（Real-data gates 357 は success）。
- 実機観測は `emulator-5554`（SwiftShader/goldfish encoder）のみ。実 GPU/他デバイスでの 0x501 再現性は未確認（今回の guard は GL 仕様上安全な `glIs*` 判定）。
- candidate 数 163 は `bodyMeshPaths` を持つ beast NPC の実測値（指示の例示 224 とは母集団が異なる。`bodyMeshes`/`bodyMeshPaths` 両方を候補に含めた結果）。
- #304 の実装・実機受入は未着手（起票のみ）。
- 0x501 以外の stale 名削除（`glDeleteVertexArrays`/`glDeleteBuffers`/`glDeleteTextures` の未 guard 箇所）はエラーログを出さないため今回は触っていない（一部は guard 済み）。

## 次

- `f58916ca` の Android CI run 818 の完了確認（成功見込み）。
- `#304`（#299 受入経路）着手時に console/UI 両経路の 2 スロット ARMO 実機検証と note 更新。
- 本文書・`STATE.md`・`docs/evidence/303/` を docs commit で push。
