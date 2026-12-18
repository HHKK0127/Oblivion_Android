id: v949
title: 指示書 v1 レポート — CI 復旧と直近修正の副作用確認（2026-12-17）
claim: 対象: /mnt/c/Users/hiroki.kogarumai/Oblivion_Android。根拠区分: [確定(命令)] / [部分確定] / [推測]。
status: confirmed
kind: 確定
targets: 0x720, 0x501, 0x00023777, 0x000C535F, 0x000C5229, 0x1200, 0x400
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-17
split: none
claims:
  - {target: d19b5ada, status: hypothesis, text: "- [確定(命令)] `origin/master` = `d19b5ada` の CI（失敗ステップ名は jobs API、本文ログは 403 のためローカル再現で代替）:"}
  - {target: d19b5ada, status: hypothesis, text: "- [確定(命令)] d19b5ada checkout（`/tmp/opencode/wt_d19`）で 2 コマンドを実行:"}
  - {target: 4eff70d6, status: hypothesis, text: "- 1.1 `tools/host_tests/run_host_tests.sh`: 引数検証ループが `HOST_TESTS_SOURCE_ONLY` の return（旧 461 行付近）より前にあり、source 時に呼出元の `\"$@\"` を検査して exit 2。検証ループを return 後に移動し、`--shared` の直接実行時再ターゲット・source 時の TMPDIR/HOST_LOG_DIR 既定は維持。commit `4eff70d6`（パス: `tools/host_tests/run_host_tests.sh`, `scripts/run_fixture_gates.sh`）。回帰チェック（ダミー位置引数付き source 成功、直接実行 `--bogus` exit 2）を `run_fixture_gates.sh` に追加。"}
  - {target: 26752e67, status: hypothesis, text: "- 1.2 `scripts/data/known_out_of_corpus.txt`: `bhkCylinderShape` を登録。commit `26752e67`。コメント規則に従い根拠を 1 行（4 行コメント）記載。**検体は実コーパス 0 件（FormID なし）**のため、指示の「検体 FormID」は存在せず、Oblivion.exe 型名テーブル/RTTI `.?AVbhkCylinderShape@@`（`tmp/re/v779_bhk_residuals.md:34,39`）、nif.xml 64 B レイアウト（`tmp/re/v771_bhk_table.md:119,236`）、合成テスト `docs/evidence/236/01_cylinder_synthetic.md` を根拠として記載した。"}
  - {target: d19b5ada, status: hypothesis, text: "- [確定(命令)] push: `d19b5ada..26752e67` の 8 commit（既存 6 + CI 修正 2）を `git push origin master`。CI on `26752e67`: Android CI run 49987910822 success（NIF block-type coverage / NIF oracle / Native C++ host tests / Build debug APK / New game host smoke / WIP limit すべて success、Default path smoke skipped）、Real-data gates run 49987910832 success（Synthetic fixture gates success）。"}
  - {target: 3099ed18, status: hypothesis, text: "- [確定(命令)] 追加 push（`3099ed18`, `cf937d1`）: CI on `cf937d1`: Android CI run 49992569570 success（全 6 blocking job success）、Real-data gates run 49992569617 success。"}
  - {target: 3099ed18, status: hypothesis, text: "- 回帰テストを `rust/crates/bsa-core/tests/parse.rs` に追加、commit `3099ed18`:"}
  - {target: 0x720, status: hypothesis, text: "- [確定(命令)] Activity 再生成時クラッシュを発見・修正: `wm size 1280x720` で `Renderer::cleanup()` の `retroFilter->cleanup()` と `unique_ptr` reset の `~RetroFilter()` が二重 cleanup し、`RetroFilter::cleanup()+229` で SIGSEGV（Fatal signal 11, tid GLThread, pid 10957）。`cleanup()` を冪等化（destroyFramebuffers 再利用・ハンドル/シェーダポインタの 0/null 化）し `cf937d1`。"}
  - {target: 0x720, status: hypothesis, text: "- `wm size 1280x720` → 同一 PID 12955 生存、`RetroFilter::cleanup()` 2 回とも `cleanup complete`、`RetroFilter::initialize(1280, 720)` 成功、1280x720 タイトル描画（`docs/evidence/302/resize_1280x720_title.png`）、Fatal signal/ANR なし。reset 後も PID 12955 生存、Physical size 1920x1200 に復帰（`docs/evidence/302/resize_log.txt`）。"}
  - {target: 0x501, status: hypothesis, text: "- [部分確定] 再生成直後の新規 `createFramebuffers()` で `RetroFilter: GL Error in createFramebuffers: INVALID_VALUE (0x501)` が 1 回記録される（初回起動時は 0、再生成時のみ。描画結果は正常）。発生元の GL コールは未特定（既存 cleanup 由来の可能性）。"}
  - {target: 0x00023777, status: hypothesis, text: "- ESM raw 実測: CellChild GRUP label `0x00023777`（groupType 6/8）配下は REFR 1977 + ACHR 224 + ACRE 169 = 2370 体、座標範囲 x -223623..203310 / y -182407..172320 で Tamriel 全域。CELL `0x00023777` は flags 0x400, DATA 0x02, XCLC (0,0) の疑似 persistent cell であり特定グリッド用セルではない。→ グリッド別のセルロード状態で出し分けるのではなく world-persistent として常時配置、描画は距離カリングが妥当。"}
  - {target: 0x000C535F, status: hypothesis, text: "- **2.4 0x000C535F の外れ値** [確定(命令)]（ESM raw 実測）:"}
  - {target: 0x000C535F, status: hypothesis, text: "- ESM raw: ACHR `0x000C535F` flags 0x0, NAME `NPC_ 0x000C5229`（EDID `BanditHighwayman03` / FULL `Highwayman`）, DATA pos `(59228.746, 29906.080, 1606.834)`, rotation 0。"}
  - {target: 00188699, status: hypothesis, text: "- 周辺 2500 の Skingrad 橋 REFR: `00188699` SkingradBridgeSup01 z=730.8 (dist 123)、`00188659` SkingradBridgeTorch01 z=1594.8 (188)、`0018866F` SkingradBridgeEdge01 z=1626.8 (320)、`001886C9` SkingradBridgeTop01 z=1530.8 (469)。"}
  - {target: 9e0c9114, status: hypothesis, text: "- tsumugi #293 note（version 13）に `9e0c9114` が `ReferenceData::worldspaceFormID` 保持（`e55af92b` 同梱）に依存する旨を明記。"}
  - {target: 4eff70d6, status: hypothesis, text: "- 条件 1.1（引数検証を return 後へ・source caller 全数確認・--bogus exit 2・回帰 1 ケース）: PASS（`4eff70d6`、source 2 箇所、`--bogus` EXIT=2、gate 回帰 PASS）。"}
  - {target: 26752e67, status: hypothesis, text: "- 条件 1.2（known_out_of_corpus 登録・根拠 1 行）: PASS（`26752e67`。検体 0 件のため FormID なしを明記し RTTI/nif.xml/合成テストを記載）。"}
  - {target: d19b5ada, status: hypothesis, text: "- 条件 1.3（nif_coverage EXIT=0/stray 0、fixture gates EXIT=0 陰性 4 件、host 緑、--bogus exit 2、d19b5ada checkout で 2 コマンド）: PASS（全 5 項目を実測。d19b5ada は nif EXIT=2 / gates EXIT=1）。"}
  - {target: 3099ed18, status: hypothesis, text: "- 条件 2.1（Vec 昇順・先頭勝ち・sticky 先頭・フルパス選別の回帰テスト）: PASS（`3099ed18`、rust 2 テスト + 既存 ArchiveListTests sticky/order テスト）。"}
  - {target: e55af92b, status: hypothesis, text: "- 条件 3（e55af92b 依存の明記・CI 403 手順）: PASS（#293 note 追記）。"}
  - {target: 0x501, status: hypothesis, text: "- 2.2: 再生成直後の `createFramebuffers` で `INVALID_VALUE (0x501)` が 1 回記録される原因（初回起動では出ない）。実描画は正常。"}
  - {target: 09414877, status: hypothesis, text: "- 最終 docs commit `09414877` を push（`docs/evidence/302/` と `STATE.md`）。`origin/master` = `09414877`。CI: Real-data gates run 356 success、Android CI run 817 success（全 job green を確認済み）。"}
  - {target: 4eff70d6, status: hypothesis, text: "- commit `4eff70d6` は tsumugi hook が生成/更新した `docs/todo.md` を同梱しているが、message に対応 ID（#302）が無い（履歴書き換え禁止のため記録のみ）。"}
  - {target: 0x501, status: hypothesis, text: "- `INVALID_VALUE (0x501)` の発生元調査（既存 cleanup 系の GL 呼び出しの drain 確認）。"}
値表: claims.tsv#49524-49547, targets.tsv

# 指示書 v1 レポート — CI 復旧と直近修正の副作用確認（2026-12-17）

対象: `/mnt/c/Users/hiroki.kogarumai/Oblivion_Android`。根拠区分: `[確定(命令)]` / `[部分確定]` / `[推測]`。

## 事実

### 1. CI 復旧（1.1 / 1.2 / 1.3 / 1.4）

- [確定(命令)] `origin/master` = `d19b5ada` の CI（失敗ステップ名は jobs API、本文ログは 403 のためローカル再現で代替）:
  - Android CI run 814 failure: `NIF block-type coverage (fixture)` の `Check NIF block-type coverage`、`NIF oracle (fixture vs expected dumps)` の `Check oracle-verified type coverage (fixture oracle)` が failure。`Build debug APK` / `Native C++ host tests` / `New game host smoke` / `WIP limit` は success、`Default path smoke` は skipped。
  - Real-data gates run 353 failure: `Synthetic fixture gates` の `Regenerate fixtures and check for drift` が failure。
- [確定(命令)] d19b5ada checkout（`/tmp/opencode/wt_d19`）で 2 コマンドを実行:
  - `python3 scripts/nif_coverage.py --corpus docs/evidence/fixtures/nif --expect-corpus-types 119 --expect-corpus-files 104 --min-impl 119 --max-missing 0 --max-stray 0 --min-oracle-versions 10` → EXIT=2、`stray 1 > 0` / `bhkCylinderShape`、除外 16。
  - `OBLIVION_ALLOW_WSL=1 bash scripts/run_fixture_gates.sh` → EXIT=1。`fixture_parse: ok` の後、陰性対照 4 件が `run_host_tests.sh: unknown argument: <fixture path>` → `::error::陰性対照[*-magic/type-swap] が期待の落ち方をしない`。
- [確定(命令)] 原因と修正:
  - 1.1 `tools/host_tests/run_host_tests.sh`: 引数検証ループが `HOST_TESTS_SOURCE_ONLY` の return（旧 461 行付近）より前にあり、source 時に呼出元の `"$@"` を検査して exit 2。検証ループを return 後に移動し、`--shared` の直接実行時再ターゲット・source 時の TMPDIR/HOST_LOG_DIR 既定は維持。commit `4eff70d6`（パス: `tools/host_tests/run_host_tests.sh`, `scripts/run_fixture_gates.sh`）。回帰チェック（ダミー位置引数付き source 成功、直接実行 `--bogus` exit 2）を `run_fixture_gates.sh` に追加。
  - 1.2 `scripts/data/known_out_of_corpus.txt`: `bhkCylinderShape` を登録。commit `26752e67`。コメント規則に従い根拠を 1 行（4 行コメント）記載。**検体は実コーパス 0 件（FormID なし）**のため、指示の「検体 FormID」は存在せず、Oblivion.exe 型名テーブル/RTTI `.?AVbhkCylinderShape@@`（`tmp/re/v779_bhk_residuals.md:34,39`）、nif.xml 64 B レイアウト（`tmp/re/v771_bhk_table.md:119,236`）、合成テスト `docs/evidence/236/01_cylinder_synthetic.md` を根拠として記載した。
- [確定(命令)] source 元の全数確認: `HOST_TESTS_SOURCE_ONLY=1 source tools/host_tests/run_host_tests.sh` は `tools/host_tests/run_fixture_parse.sh:20` と `tools/host_tests/run_smoke.sh:44` の 2 箇所。位置引数が渡りうる caller は `run_fixture_parse.sh`（`run_fixture_gates.sh` の陰性対照が fixture パスを渡す）と `run_smoke.sh`（省略可の `[fixture.esm]`）。
- [確定(命令)] 修正後検証（working tree = `cf937d1` 系）:
  - `nif_coverage.py` CI と同一引数 → EXIT=0、`impl_covered 119 (100.0%)`、除外 17、stray なし。
  - `OBLIVION_ALLOW_WSL=1 bash scripts/run_fixture_gates.sh` → EXIT=0。ログ: `OK: source with positional args does not fail`、`OK: direct --bogus exits 2`、`fixture_parse: ok`、陰性対照 4 件（dds-magic / nif-magic / nif-type-swap / bsa-magic）すべて `期待どおり落ちた`。
  - `OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh` → `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped) ===`、57 suites、EXIT=0（`/tmp/opencode/host_302.log`）。
  - `HOST_ARTIFACTS_DIR=/tmp/opencode/rht_bogus bash tools/host_tests/run_host_tests.sh --bogus` → EXIT=2、`unknown argument: --bogus`。
  - `cd rust && cargo test --offline --workspace` → EXIT=0（bsa-core 41 passed、新規 2 テスト含む）。
- [確定(命令)] push: `d19b5ada..26752e67` の 8 commit（既存 6 + CI 修正 2）を `git push origin master`。CI on `26752e67`: Android CI run 49987910822 success（NIF block-type coverage / NIF oracle / Native C++ host tests / Build debug APK / New game host smoke / WIP limit すべて success、Default path smoke skipped）、Real-data gates run 49987910832 success（Synthetic fixture gates success）。
- [確定(命令)] 追加 push（`3099ed18`, `cf937d1`）: CI on `cf937d1`: Android CI run 49992569570 success（全 6 blocking job success）、Real-data gates run 49992569617 success。

### 2. 副作用確認

- **2.1 bsa-core 重複 hash** [確定(命令)]:
  - `parse()` の `HashMap<u64, Vec<usize>>` は `entries` を index 順に `push` するため bucket は entry index 昇順。`find_file` は先頭からフルパス一致を返す。
  - 回帰テストを `rust/crates/bsa-core/tests/parse.rs` に追加、commit `3099ed18`:
    - `same_file_name_in_two_folders_shares_a_hash_but_resolves_both_paths`: `meshes\creatures\horse\tail.nif` と `meshes\characters\argonian\tail.nif` が同一 hash、entries[0]/[1] の順、`find_file` が horse=Some(0) / argonian=Some(1)、抽出バイトも別個。
    - `duplicate_path_in_one_archive_returns_the_first_entry_in_the_bucket`: 同一パス 2 件で `find_file`=Some(0)（bucket が逆順・非順序なら Some(1) になるため先頭勝ちと昇順を固定）。
  - sticky 参照・アーカイブ順は `ArchiveListTests` の既存テスト（`archiveSearchOrder` の昇順/降順、`rotateSearchOrder` で sticky 先頭・-1 で通常順、AssetManager の lastHit sticky が kLastListed を上書き・kFirstListed 切替後も維持・closeAllArchives で -1）で確認済み（`cargo test` の host 側 suite に含まれ ALL GREEN）。
  - `cargo test --offline --workspace` EXIT=0（`bsa-core` 41 passed）。
- **2.2 深度アタッチ** [確定(命令)]/[部分確定]:
  - [確定(命令)] `RetroFilter::setNativeResolution()` は `sceneDepthRBO` を破棄して `createFramebuffers()` で `GL_DEPTH_COMPONENT24` RBO を新サイズで再生成する経路に接続済み。`apply()` の `resolution_scale` 変更も FBO/RBO を再作成するよう `destroyFramebuffers()` に統一（`cf937d1`）。
  - [確定(命令)] 後段パス（`apply()` の各エフェクト、`renderToScreen()`）は `sceneTex`/`workTex` の色テクスチャのみをサンプルし深度テクスチャ/RBO を読まない。深度は scene パスの `GL_DEPTH_TEST`（標準 NDC クリップ空間深度、`glDepthFunc(GL_LEQUAL)`）専用。
  - [確定(命令)] Activity 再生成時クラッシュを発見・修正: `wm size 1280x720` で `Renderer::cleanup()` の `retroFilter->cleanup()` と `unique_ptr` reset の `~RetroFilter()` が二重 cleanup し、`RetroFilter::cleanup()+229` で SIGSEGV（Fatal signal 11, tid GLThread, pid 10957）。`cleanup()` を冪等化（destroyFramebuffers 再利用・ハンドル/シェーダポインタの 0/null 化）し `cf937d1`。
  - [確定(命令)] 実機 `emulator-5554` 検証（最終 APK）:
    - `wm size 1280x720` → 同一 PID 12955 生存、`RetroFilter::cleanup()` 2 回とも `cleanup complete`、`RetroFilter::initialize(1280, 720)` 成功、1280x720 タイトル描画（`docs/evidence/302/resize_1280x720_title.png`）、Fatal signal/ANR なし。reset 後も PID 12955 生存、Physical size 1920x1200 に復帰（`docs/evidence/302/resize_log.txt`）。
    - 別セル屋外（14,7, listener (59392,400,30720)）で地平線・丘陵描画、`renderNpcMeshes: actors=1 parts=5`（`docs/evidence/302/outdoor_14_7_actors1.png`）。
    - 屋内 1 セル: `teleportinterior` → Aichan Prison、`renderInteriorObjects: cell 'Aichan Prison' drew 62 meshes (502 still loading), camera (2287,744,-2491)`、描画確認（`docs/evidence/302/interior_aichan_prison.png`）。
  - [部分確定] 再生成直後の新規 `createFramebuffers()` で `RetroFilter: GL Error in createFramebuffers: INVALID_VALUE (0x501)` が 1 回記録される（初回起動時は 0、再生成時のみ。描画結果は正常）。発生元の GL コールは未特定（既存 cleanup 由来の可能性）。
- **2.3 persistent ACHR の絶対配置** [確定(命令)]:
  - `renderNpcMeshes()` は `glm::length(delta) > NPC_MESH_STREAM_RADIUS (6000.0f)` を skip（`app/src/main/cpp/engine/renderer.cpp:7722-7723`）。NPC メッシュ streaming も同 6000（`renderer.cpp:5597`, `8425`）。
  - ESM raw 実測: CellChild GRUP label `0x00023777`（groupType 6/8）配下は REFR 1977 + ACHR 224 + ACRE 169 = 2370 体、座標範囲 x -223623..203310 / y -182407..172320 で Tamriel 全域。CELL `0x00023777` は flags 0x400, DATA 0x02, XCLC (0,0) の疑似 persistent cell であり特定グリッド用セルではない。→ グリッド別のセルロード状態で出し分けるのではなく world-persistent として常時配置、描画は距離カリングが妥当。
  - 実機（最終 APK pid 12371）実測: cell (10,2) listener (43156,4296,10856) → `renderNpcMeshes: actors=4 parts=18`（`docs/evidence/302/outdoor_10_2_actors4.png`）。cell (14,7) へ移動（距離 ~16k > 6000）→ `actors=1 parts=5` に減少（旧 (10,2) の 4 体は非描画、近傍 1 体のみ）。屋内 Aichan Prison は前述。
- **2.4 0x000C535F の外れ値** [確定(命令)]（ESM raw 実測）:
  - ESM raw: ACHR `0x000C535F` flags 0x0, NAME `NPC_ 0x000C5229`（EDID `BanditHighwayman03` / FULL `Highwayman`）, DATA pos `(59228.746, 29906.080, 1606.834)`, rotation 0。
  - 周辺 2500 の Skingrad 橋 REFR: `00188699` SkingradBridgeSup01 z=730.8 (dist 123)、`00188659` SkingradBridgeTorch01 z=1594.8 (188)、`0018866F` SkingradBridgeEdge01 z=1626.8 (320)、`001886C9` SkingradBridgeTop01 z=1530.8 (469)。
  - 結論: z=1606.8 は橋上（torch 1594.8 と edge 1626.8 の間）の意図的配置。LAND 304 は橋下の谷/川面の高さであり、浮遊でも LAND 読み誤りでもない（原作どおり）。
- **2.5 #299 の受入経路** [確定(命令)]:
  - console `equip`/`unequip` callback は stub（`app/src/main/cpp/engine/renderer.cpp:1203-1209`）、`UIInventoryPanel` にも equip を呼ぶ経路なし。実機 UI 装着は未実施。
  - tsumugi #299 に「**UI 経路 未検証**（ArmorBipedTests 71/71・host ALL GREEN・Android ビルドまで）」を note 追記（version 6、done 維持）。実機での console 2 スロット ARMO 装着は未実施。
- **3 記録** [確定(命令)]:
  - tsumugi #293 note（version 13）に `9e0c9114` が `ReferenceData::worldspaceFormID` 保持（`e55af92b` 同梱）に依存する旨を明記。
  - CI ログ 403（`Must have admin rights to Repository`）は失敗ステップ名（jobs API）+ ローカル再現で代替する手順で統一。

## 判定

- 条件 1.1（引数検証を return 後へ・source caller 全数確認・--bogus exit 2・回帰 1 ケース）: PASS（`4eff70d6`、source 2 箇所、`--bogus` EXIT=2、gate 回帰 PASS）。
- 条件 1.2（known_out_of_corpus 登録・根拠 1 行）: PASS（`26752e67`。検体 0 件のため FormID なしを明記し RTTI/nif.xml/合成テストを記載）。
- 条件 1.3（nif_coverage EXIT=0/stray 0、fixture gates EXIT=0 陰性 4 件、host 緑、--bogus exit 2、d19b5ada checkout で 2 コマンド）: PASS（全 5 項目を実測。d19b5ada は nif EXIT=2 / gates EXIT=1）。
- 条件 1.4（修正 2 本 + 6 commit push 後 3 ジョブ緑）: PASS（run 815 の NIF block-type coverage / NIF oracle success、run 354 の Synthetic fixture gates success）。
- 条件 2.1（Vec 昇順・先頭勝ち・sticky 先頭・フルパス選別の回帰テスト）: PASS（`3099ed18`、rust 2 テスト + 既存 ArchiveListTests sticky/order テスト）。
- 条件 2.2（surface サイズ変更経路・後段深度読み順/スケール・別セル/屋内回帰）: PASS（経路接続・後段は色のみ/NDC 深度・実機 (14,7) 屋外/屋内 Aichan Prison。resize 時の INVALID_VALUE は未確認として分離）。
- 条件 2.3（距離カリング・CellChild グリッド判定・遠方 actors 実測）: PASS（6000 距離カリング、persistent 疑似セルで全 Tamriel 分散のためロード出し分け不要、actors 4→1 実測）。
- 条件 2.4（意図的浮遊か EDID/周辺確認）: PASS（BanditHighwayman03 は Skingrad 橋上配置、LAND 304 は橋下）。
- 条件 2.5（受入経路実測または note に UI 経路 未検証）: PASS（実機装着は未実施、#299 note に「UI 経路 未検証」追記）。
- 条件 3（e55af92b 依存の明記・CI 403 手順）: PASS（#293 note 追記）。

## 未確認

- CI job logs 本文（GitHub API 403 のため読めない）: 失敗/成功ステップ名は jobs API とローカル再現で代替。push 後の CI は jobs API の conclusion=success まで確認。
- 2.2: 再生成直後の `createFramebuffers` で `INVALID_VALUE (0x501)` が 1 回記録される原因（初回起動では出ない）。実描画は正常。
- 2.2: 屋外 (10,2)/(14,7)・屋内 Aichan Prison の 3 セルのみ回帰（他セルは未取得）。resolution_scale 変更 UI 経路は設定未公開のため実機未操作（コード経路のみ修正）。
- 2.3: `renderNpcMeshes` のログは drawnActors>0 のときのみ出るため、完全に 0 体の遠方セルでの明示的な `actors=0` 行は未取得（(14,7) で 1 体・旧 4 体非描画を確認）。
- 2.5: console `equip` による実機 2 スロット ARMO 装着は未実施（UI 経路 未検証を note 済み）。
- 2.1: 実機での 146 重複キー lookup 観測は未実施（テスト/コードで固定）。
- 最終 docs commit `09414877` を push（`docs/evidence/302/` と `STATE.md`）。`origin/master` = `09414877`。CI: Real-data gates run 356 success、Android CI run 817 success（全 job green を確認済み）。
- commit `4eff70d6` は tsumugi hook が生成/更新した `docs/todo.md` を同梱しているが、message に対応 ID（#302）が無い（履歴書き換え禁止のため記録のみ）。

## 次

- 最終 docs commit（`docs/evidence/302/*`, `STATE.md`）を push し、CI 結果を STATE に追記。
- `INVALID_VALUE (0x501)` の発生元調査（既存 cleanup 系の GL 呼び出しの drain 確認）。
- #299 の UI/console equip 経路の実装と 2 スロット ARMO 実機受入（別チケット化推奨）。
