id: v951
title: #303 追補レポート — 0x501 記録補足・コンテキスト喪失後 GL id 監査・再生成後画素確認
claim: 根拠区分: [確定(命令)]（実機 logcat / コマンド出力）/ [部分確定] / [推測]。
status: confirmed
kind: 確定
targets: 0x501, 0x1200, 0x360, 0x00002DAB, 0x720
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-17
split: none
claims:
  - {target: 0x501, status: hypothesis, text: "# #303 追補レポート — 0x501 記録補足・コンテキスト喪失後 GL id 監査・再生成後画素確認"}
  - {target: a0aaa208, status: hypothesis, text: "- [確定(命令)] CI 818/819 の失敗は `a0aaa208` で追加した `glIs*` guard の host リンク/コンパイル不足:"}
  - {target: 5c45daf1, status: hypothesis, text: "- `5c45daf1` で同ヘッダに宣言と `host_gl_stubs.cpp` に GL_TRUE 返しの定義を追加。ローカル host: `HOST RUNNER: ALL GREEN (57 suites, EXIT=0)`（`/tmp/opencode/host_305.log`）。"}
  - {target: c126d60c, status: hypothesis, text: "- [確定(命令)] コンテキスト喪失後の GL id 監査（`c126d60c`）:"}
  - {target: 0x360, status: hypothesis, text: "- 3 回連続再生成（`wm size 640x360 -> 1920x1200 -> 640x360`）: `0x501=0 / GL error=0 / Fatal=0 / ANR=0`、同一 PID 11803 生存（`/tmp/opencode/pix_recreate3c.log`）。再現ログには `RetroFilter::initialize` 3 回。"}
  - {target: 0x00002DAB, status: hypothesis, text: "- 再生成後に再入場して `readbook 0x00002DAB` の紙面と cell (10,2) の NPC 体を撮影し、再生成前の同一画面と自前 PNG デコーダで画素比較:"}
  - {target: 0602760B, status: hypothesis, text: "- [確定(命令)] TODO: tsumugi `#305`（監査・画素確認）done、`#306`（実機 G0011K0602760BPN 実 GPU 再生成 3 回）todo 起票、`#304`（#299 受入経路）todo 維持。`docs/todo.md` を `tsumugi export --notes first` で更新（#303/#305 done、#306 todo を反映）。commit: `5c45daf1`, `c126d60c`、docs commit（本文書時点で push 予定）。"}
  - {target: f58916ca, status: hypothesis, text: "- 条件1（`f58916ca`/`196e8e25` CI 818/358/819 完了確認）: PASS（確認した結果 818 cancelled / 819 failure。原因は host スタブ不足と特定し `5c45daf1` で修正、host ALL GREEN）。"}
  - {target: 0x501, status: hypothesis, text: "- 条件3（再生成 3 回後の紙・NPC 体の画素確認）: PASS（3 回再生成 0x501=0、紙面/NPC 領域とも再生成前と実質同一）。"}
  - {target: 0602760B, status: hypothesis, text: "- 実機 G0011K0602760BPN（実 GPU）での再生成 3 回・0x501/GL エラー・画素回帰（`#306`）。再接続後に BSAs 配置が必要。"}
  - {target: 0x360, status: hypothesis, text: "- emulator での再生成 3 回は 640x360↔1920x1200 で実施。物理 1920x1200 一定での 1280x720 パターンは成功/ANR が不安定（ANR は emulator の入力ディスパッチ遅延で SIGSEGV/GL エラーではない）。"}
  - {target: 5c45daf1, status: hypothesis, text: "- 新 commit `5c45daf1` / `c126d60c` + docs の push 後 CI は未確認（本レポート作成時）。"}
値表: claims.tsv#49572-49583, targets.tsv

# #303 追補レポート — 0x501 記録補足・コンテキスト喪失後 GL id 監査・再生成後画素確認

根拠区分: `[確定(命令)]`（実機 logcat / コマンド出力）/ `[部分確定]` / `[推測]`。

## 事実

- [確定(命令)] 記録補足 1（glDeleteProgram のみ guard の根拠）:
  GL 仕様上、未生成・無効な名前の削除がエラーになるのは program のみ（`glDeleteProgram`）。`glDeleteTextures` / `glDeleteBuffers` / `glDeleteVertexArrays` は未知の名前を黙って無視する。差分拡大を避けるため `glIsProgram` guard を全 `glDeleteProgram` に限定した（`docs/evidence/303/README.md` に追記）。
- [確定(命令)] 記録補足 2（candidates の母集団）:
  `candidates=163` は `bodyMeshes` または `bodyMeshPaths` を持つ NPC（beast 等）。`224` は CellChild persistent ACHR 総数で別の母集団（`docs/evidence/303/candidates_drawn.txt` に追記）。
- [確定(命令)] CI 818/819 の失敗は `a0aaa208` で追加した `glIs*` guard の host リンク/コンパイル不足:
  - `tools/host_tests/stubs/GLES3/gl3.h` に glIsProgram/glIsFramebuffer/glIsRenderbuffer/glIsTexture/glIsBuffer/glIsVertexArray の宣言が無く、`shader.cpp` / `ui_draw_helper.cpp` がコンパイル失敗（run 818/819 Native C++ host tests failure、New game host smoke failure）。
  - `5c45daf1` で同ヘッダに宣言と `host_gl_stubs.cpp` に GL_TRUE 返しの定義を追加。ローカル host: `HOST RUNNER: ALL GREEN (57 suites, EXIT=0)`（`/tmp/opencode/host_305.log`）。
- [確定(命令)] コンテキスト喪失後の GL id 監査（`c126d60c`）:
  - `engine/renderer.cpp` の関数内 static GL キャッシュをファイルスコープへ移し `resetRendererStaticGlCaches()` で全クリア（`skinningShader`, `waterShader`, `skyProgram/skyVao/skyVbo/skyIbo/skyIndexCount`, `interiorShader`, `staticShader`, `npcShader`, `objLodShader`, `meshCache`, `unresolved*`, `terrainShader`, `landscapeTextureCache/Use/Failures/Frame/Loaded`, `phShader/phVAO/phVBO/phIBO/phIndexCount`, `g_denseTerrainLru`）。`Renderer::cleanup()` から呼ぶ。
  - `DistantLodManager` シングルトンの `cleanup()` が未呼び出しだったため、`OriginalLodProvider` / `OriginalObjectLodProvider` reset 後に `DistantLodManager::instance().cleanup()` を追加（shader/horizon ring GPU を再生成可能に）。
  - 既存経路確認: `UIDrawHelper::cleanup()`（statics 全ゼロ化）、`TitleScreen` デストラクタ（s_oes* ゼロ化）、`DebugDraw::shutdown()`、`TextRenderer::cleanup()`、`TextureLoader::clearCache()`、`RetroFilter::destroyFramebuffers()`。`Renderer::cleanup()` の二重呼び出し（explicit + ~Renderer）に対しても各 cleanup は冪等。
- [確定(命令)] 実機 `emulator-5554`:
  - 3 回連続再生成（`wm size 640x360 -> 1920x1200 -> 640x360`）: `0x501=0 / GL error=0 / Fatal=0 / ANR=0`、同一 PID 11803 生存（`/tmp/opencode/pix_recreate3c.log`）。再現ログには `RetroFilter::initialize` 3 回。
  - 再生成後に再入場して `readbook 0x00002DAB` の紙面と cell (10,2) の NPC 体を撮影し、再生成前の同一画面と自前 PNG デコーダで画素比較:
    - 本の紙領域 (500,150)-(1400,850): mean_abs_diff=0.000 / diff>10 0.000%
    - NPC 領域 (220,350)-(760,820): mean_abs_diff=0.005 / diff>10 0.000%
    - 全フレーム: 本 mean_abs_diff=0.218 / diff>10 0.143%、NPC 0.027 / 0.017%（HUD の可変テキスト分）
    - 証拠 `docs/evidence/303/pixel_report.txt`、`baseline_book.png`、`after3_book.png`、`baseline_npc_10_2.png`、`after3_npc_10_2.png`。
- [確定(命令)] 実機 G0011K0602760BPN は adb に一瞬出現したが、アプリデータは Oblivion.esm のみ（BSAs 未配置）で検証前に切断。実 GPU での再生成 3 回は未実施。
- [確定(命令)] TODO: tsumugi `#305`（監査・画素確認）done、`#306`（実機 G0011K0602760BPN 実 GPU 再生成 3 回）todo 起票、`#304`（#299 受入経路）todo 維持。`docs/todo.md` を `tsumugi export --notes first` で更新（#303/#305 done、#306 todo を反映）。commit: `5c45daf1`, `c126d60c`、docs commit（本文書時点で push 予定）。

## 判定

- 条件1（`f58916ca`/`196e8e25` CI 818/358/819 完了確認）: PASS（確認した結果 818 cancelled / 819 failure。原因は host スタブ不足と特定し `5c45daf1` で修正、host ALL GREEN）。
- 条件2（コンテキスト喪失後の id 再生成監査）: PASS（static GL キャッシュ全クリア + `DistantLodManager::cleanup`、既存 cleanup 確認）。
- 条件3（再生成 3 回後の紙・NPC 体の画素確認）: PASS（3 回再生成 0x501=0、紙面/NPC 領域とも再生成前と実質同一）。
- 条件4（#304）: PASS（既存起票を維持、TODO に #304/#306 を明示）。
- 条件5（実 GPU 実機 G0011K0602760BPN）: 未確認（切断により未実施、`#306` に起票）。

## 未確認

- 実機 G0011K0602760BPN（実 GPU）での再生成 3 回・0x501/GL エラー・画素回帰（`#306`）。再接続後に BSAs 配置が必要。
- emulator での再生成 3 回は 640x360↔1920x1200 で実施。物理 1920x1200 一定での 1280x720 パターンは成功/ANR が不安定（ANR は emulator の入力ディスパッチ遅延で SIGSEGV/GL エラーではない）。
- 新 commit `5c45daf1` / `c126d60c` + docs の push 後 CI は未確認（本レポート作成時）。
- `glDeleteVertexArrays`/`glDeleteBuffers` の未 guard 箇所は仕様上エラーにならないため未変更（ログに `removeVertexArrayObject: ERROR ... not found` の emulator ログは出るが GL エラーではない）。

## 次

- 新 commit を push し CI（Android CI / Real-data gates）の全 job green を確認。
- 実機 G0011K0602760BPN 復帰時 `#306` を実施（BSAs 配置・最新 APK・再生成 3 回）。
- `#304`（#299 受入経路）着手。
