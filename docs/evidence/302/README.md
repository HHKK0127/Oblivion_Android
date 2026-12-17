# #302 CI 復旧と直近修正の副作用確認（2026-12-17）

## CI 復旧（d19b5ada で赤 → 26752e67 で緑）

- 失敗原因と修正:
  - Real-data gates / Synthetic fixture gates: `tools/host_tests/run_host_tests.sh` の引数検証が
    `HOST_TESTS_SOURCE_ONLY` の return より前にあり、`run_fixture_parse.sh` が source するとき
    呼出元の位置引数（陰性対照の fixture パス）で `unknown argument` exit 2 になっていた。
    検証ループを return の後へ移動（4eff70d6）。`scripts/run_fixture_gates.sh` に source/--bogus
    の回帰チェックを追加。
  - Android CI / NIF block-type coverage・NIF oracle coverage: `9434a22e` (#236) の
    `bhkCylinderShape` が `scripts/data/known_out_of_corpus.txt` に未登録で stray 1 > 0。
    検体 0（FormID なし）、exe 型名/RTTI と nif.xml / 合成テストを根拠に登録（26752e67）。
- 検証:
  - d19b5ada checkout: `nif_coverage.py` EXIT=2（stray 1 bhkCylinderShape）、
    `run_fixture_gates.sh` EXIT=1（陰性対照 4 件が unknown argument で失敗）。
  - 修正後 HEAD: `nif_coverage.py` EXIT=0（除外 17、stray 0）、`run_fixture_gates.sh` EXIT=0
    （陰性対照 4 件 PASS、source/--bogus チェック PASS）。
  - host: `tools/host_tests/run_host_tests.sh` ALL GREEN（57 suites, EXIT=0）。
  - push 後 CI（26752e67）: Android CI run 49987910822 success（NIF block-type coverage /
    NIF oracle / Native C++ host tests / Build debug APK / New game host smoke / WIP limit）、
    Real-data gates run 49987910832 success（Synthetic fixture gates）。

## 2.1 bsa-core 重複 hash

- `parse()` の `HashMap<u64, Vec<usize>>` bucket は entry index 昇順（`push` 順）で、
  `find_file` は最初のフルパス一致を返す。別フォルダ同名（tail.nif）と同一アーカイブ内重複パスを
  `rust/crates/bsa-core/tests/parse.rs` に追加（3099ed1）。
- sticky / アーカイブ順は `ArchiveListTests` の既存 9 番（先頭ヒット・sticky が last-listed を
  上書き・first-listed 切替後も sticky 維持・closeAllArchives で -1）と 3 番（昇順/降順）で固定済み。

## 2.2 RetroFilter 深度・resize

- `apply()` の resolution_scale 変更で FBO（scene/work と depth RBO）を再作成していなかったため
  `destroyFramebuffers()` へ集約し recreate。`setNativeResolution()` も同じ破棄経路へ統一。
- Activity 再生成（wm size 変更）で `Renderer::cleanup()` の cleanup() と呼出し元 unique_ptr の
  ~RetroFilter が二重 cleanup になり SIGSEGV（`RetroFilter::cleanup()+229`）していたのを
  cleanup() の冪等化で修正（cf937d1）。
- 後段パスは色テクスチャのみ読み、深度 sampler なし。深度 RBO は scene パスの
  `GL_DEPTH_TEST` 用で標準 NDC 深度。
- 実機 `emulator-5554`（1920x1200 / 240dpi）:
  - 修正前: `wm size 1280x720` で SIGSEGV（Fatal signal 11, tid GLThread）。
  - 修正後: `wm size 1280x720` → 同じ PID 生存（12955）、cleanup 2 回とも完走、1280x720 で
    タイトル描画（`resize_1280x720_title.png`）、reset 後も同じ PID 生存・物理サイズ 1920x1200。
    `resize_log.txt`。ただし再生成直後の createFramebuffers で `GL Error INVALID_VALUE` が 1 回
    記録される（描画は正常。詳細未確認）。

## 2.3 persistent ACHR 距離カリング

- `renderNpcMeshes()` は player からの距離 `> NPC_MESH_STREAM_RADIUS (6000.0f)` を skip
  （`renderer.cpp:7722-7723`）。メッシュ streaming も同 6000（`5597`, `8425`）。
- ESM 実測: CellChild GRUP label `0x00023777`（groupType 6/8, XCLC(0,0) の疑似 persistent cell）は
  REFR 1977 + ACHR 224 + ACRE 169 = 2370 体で、x -223623..203310 / y -182407..172320 と
  Tamriel 全域に分散。グリッド (0,0) のセルではなく world-persistent 用のため、セルロード状態での
  出し分け（グリッド所属判定）は不要。描画は距離で絞る。
- 実機（final APK, pid 12371）実測:
  - cell (10,2) listener (43156,4296,10856) → `renderNpcMeshes: actors=4 parts=18`
    （`outdoor_10_2_actors4.png`）
  - cell (14,7) listener (59392,400,30720) → `renderNpcMeshes: actors=1 parts=5`
    （`outdoor_14_7_actors1.png`、地平線あり）
  - 屋内 Aichan Prison → `renderInteriorObjects: cell 'Aichan Prison' drew 62 meshes (502 still loading)`
    （`interior_aichan_prison.png`）

## 2.4 0x000C535F の外れ値

- ESM raw 実測: ACHR `0x000C535F` flags 0x0、NAME NPC_ `0x000C5229`
  （EDID `BanditHighwayman03` / FULL `Highwayman`）、DATA pos `(59228.746, 29906.080, 1606.834)`、
  回転 0。周辺 2500 以内に Skingrad の橋: `00188699` `SkingradBridgeSup01` z=730.8（dist 123）、
  `00188659` `SkingradBridgeTorch01` z=1594.8（188）、`0018866F` `SkingradBridgeEdge01` z=1626.8（320）、
  `001886C9` `SkingradBridgeTop01` z=1530.8（469）。
- 結論: z=1606.8 は橋上（torch 1594.8 / edge 1626.8 の間）、LAND 304 は橋下の谷/川面であり
  軸ずれでも浮遊でもない（原作どおりの橋上配置）。LAND 側の読みを疑う必要はない。

## 2.5 #299 受入経路

- console の equip/unequip callback は stub（`renderer.cpp:1203-1209`）、`UIInventoryPanel` にも
  equip を呼ぶ経路がない。実機 UI 装着は未実施のため、tsumugi #299 に
  「**UI 経路 未検証**」を note 追記（ArmorBipedTests 71/71・host ALL GREEN・Android ビルドまで）。
