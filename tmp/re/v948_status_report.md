id: v948
title: 指示書 v3 進捗レポート（2026-12-17 ループ）
claim: 本書は指示書 v3 の必須節「裁定の消化」「実装の消化と commit」「解析列の消化」「自己点検」「未確認と残件」に分けて記す。
status: confirmed
kind: 確定
targets: 0xB338E4, 0x11f7b, 0x174, 0x42de, 0x42e8e0, 0x42ea60, 0x9f18, 0x00018FEE, 0x00023777, 0x000823B6, 0x000C535F, 0x1200
evidence: 確定(命令), 確定(データ), 部分確定, 推測
created: 2026-12-17
split: none
claims:
  - {target: 0x8000, status: hypothesis, text: "- **§1.3（#289 集合 API）**: `armorBipedToSlots(mask)` と Tail(15) 受入（0x8000 付き 2 件）は commit `b49fa901` で実装済み。本ループで残件 #299（Item/EquipmentManager の複数スロット同時装着）を実装。"}
  - {target: 0c2cc51a, status: hypothesis, text: "- **2026-12-17 追加裁定 1（commit 規則）**: 生成物 `docs/todo.md` はコード commit に同梱してよい（message に対応 ID を書く）。手で入れる `docs/` 文書は従来どおり単独 commit。本ループではコード commit 9 本（メッセージに #ID）と docs commit `0c2cc51a` を分離して適用した。"}
  - {target: 0x000C535F, status: hypothesis, text: "- Tamriel の LAND 付き ACHR 8 体: 7 体が `|z - land(x,y)| <= 18`（中央値 3.5）、`0x000C535F` のみ diff 1303（LAND 304 vs z 1606.8、ESM 側外れ値）。同一セル (14,7) の REFR 99 体中 71 体が |diff| <= 50（中央値 -14.7）。"}
  - {target: 0x000823B6, status: hypothesis, text: "- **2026-12-17 追加裁定 3（#293 旧判定の無効化・再選定）**: 旧 2026-12-16 判定は worldspace 不一致のため無効。旧 Khajiit `0x000823B6` M'desi は WRLD `0x9f18` SEWorld grid `(-1,2)`、旧 Argonian `0x00018FEE` Adventurer は WRLD `0x11f7b` SETheFringe grid `(-9,-1)` で Tamriel のカメラ座標ではなかった。tsumugi #293 note（現行 id 4372 以降）に明記し、再選定条件「同 worldspace・同セル、XESP 親なし/有効、屋外 Khajiit 1 + Argonian 1、撮影前にセル/座標/地面高さ差を確認」で再検証して PASS（後述）。"}
  - {target: 87774483, status: hypothesis, text: "87774483   #288      NPC_ 固定長配列保持と EGM/EGT/TRI サイドカー適用            host ALL GREEN (#288 ゲート)"}
  - {target: b49fa901, status: hypothesis, text: "b49fa901   #289      armorBipedToSlots 集合 API と Tail(15) 受入                   ArmorBipedTests（当時 62/62）"}
  - {target: f9bb5cdb, status: hypothesis, text: "f9bb5cdb   #290      CREA CNTO 在庫と MODT raw 24B 保持                           host ALL GREEN"}
  - {target: 291700bc, status: hypothesis, text: "291700bc   #291      XESP 有効状態解決と XRGD 28B 要素保持・配置可否              host ALL GREEN"}
  - {target: e039794e, status: hypothesis, text: "e039794e   #292      PACK/PSDT/PLDT/PTDT と状態ゲートを AI へ接続、CTDT 計上     AiPackageTests 16/16 他"}
  - {target: d901ed7b, status: hypothesis, text: "d901ed7b   #300      NPC の RACE 体部・尾部 bind pose 描画（5 部位）             host ALL GREEN、室内 5/5"}
  - {target: 0e70119a, status: hypothesis, text: "0e70119a   #293      bsa-core: 同一ファイル名の重複 hash を全件照合（Vec bucket） cargo bsa-core 8/8、屋外 Argonian 5/5"}
  - {target: e0f93b28, status: hypothesis, text: "e0f93b28   #293      RetroFilter sceneFBO に depth renderbuffer を追加          実機屋外で丘・NPC 表示"}
  - {target: 9e0c9114, status: hypothesis, text: "9e0c9114   #293      main worldspace の world-persistent ACHR を配置             実機屋外で NPC 1147/1093 生成"}
  - {target: 0c2cc51a, status: hypothesis, text: "0c2cc51a   -         docs: #293 屋外再検証 PASS・旧判定無効化・evidence          docs/evidence/293 更新"}
  - {target: d113770a, status: hypothesis, text: "d113770a   #299      複数 BMDT ビット装備を全スロット同時装着へ                 ArmorBipedTests 71/71、assembleDebug 成功"}
  - {target: e55af92b, status: hypothesis, text: "- `e55af92b`（別レーン #284 の commit）に、並行作業中だった `ReferenceData::worldspaceFormID` の保持（`esm_reader.cpp/.h` の 2 代入 + フィールド）が同梱された。配置側の修正は `9e0c9114` に分離して commit した。"}
  - {target: 0e70119a, status: hypothesis, text: "1. `0e70119a` BSA hash 衝突: `bsa-core::Archive` の hash_index が `HashMap<u64, usize>` で後勝ち1件のみ保持していた。ファイル hash はフォルダを含まないファイル名のみ計算のため `creatures\\horse\\tail.nif` と `characters\\argonian\\tail.nif` が同 hash になり Argonian `Tail.NIF` が find 不能（4/4）だった。`HashMap<u64, Vec<usize>>` + 正規化フルパス照合へ修正、`find_file_resolves_same_name_across_folders` テスト追加。"}
  - {target: e0f93b28, status: hypothesis, text: "2. `e0f93b28` RetroFilter sceneFBO 深度欠落: sceneFBO に `GL_DEPTH_ATTACHMENT` が無く、屋外で後段 terrain（地平線下）と sky dome（地平線上）が常に上書きするため NPC が消え、地形の丘も空に潰れて地平線が一直線に見えていた。`sceneDepthRBO` (`GL_DEPTH_COMPONENT24`) を attach（resolution 変更・cleanup で delete）。診断: NPC draw 直後 `glReadPixels(749,667)` は `(115,105,90)`、最終画素は地形色 `(24,28,33)`。"}
  - {target: 9e0c9114, status: hypothesis, text: "3. `9e0c9114` world-persistent ACHR の配置スキップ: Tamriel の CellChild group `0x00023777`（flags 0x400、224 体）は cell registry で実セル `0x808B` に置換されるため `getCellByFormID(0x23777)==null`。main worldspace の actor ref は未登録所有 cell でも絶対座標で配置するよう修正（XESP disabled は従来どおり弾く）。"}
  - {target: 0x1200, status: hypothesis, text: "- 実機 `emulator-5554`（1920x1200 / 240dpi、device.txt は `docs/evidence/293/`）: Tamriel cell (10,2) 屋外。"}
  - {target: 0x26b57, status: hypothesis, text: "- Khajiit Vajhira（ACHR `0x26b57` / base `0x1ec5d`、cell (10,2)、pos (43155.5,10455.9,4296.0)、land diff 0、XESP なし）→ 実行時 NPC 1147。`NPC 1147 bind-pose parts: 5/5 loaded from 5 paths`、npcinfo `Race: Khajiit`。"}
  - {target: 0x9823c, status: hypothesis, text: "- Argonian Hunting Tail（ACHR `0x9823c` / base `0x98295`、cell (10,2)、pos (43059.2,10302.8,4296.0)、land diff 0、XESP なし）→ 実行時 NPC 1093。`NPC 1093 bind-pose parts: 5/5 loaded from 5 paths`、npcinfo `Race: Argonian`。"}
  - {target: 0x35, status: hypothesis, text: "- 付随: AD `v945_anim_groups.md`（43 グループ・速度選択・IDLE ANAM）、AE `v946_pack_residual.md`（PKDT 残ビット・状態5・CTDA 0x35）"}
  - {target: 0xB338E4, status: hypothesis, text: "- sticky グローバル `0xB338E4` を確認。`0x42e8e0`（ファイル読込）は `0x42e96b` で sticky を読み、`archive+0x174` のファイル種別マスク一致なら sticky を最初に試す（`0x42e989..0x42e9cd`）。ミス時は `0x42e9d4` で一覧 `0xB338E0` の先頭から走査（`0x42e9e6` で試済 sticky をスキップ）。フォールバック成功時に `0x42ea4d: mov ds:0xB338E4, esi` で sticky を更新。ミスでは不変。並列 `0x42ea60` も `0x42eaeb` 参照 / `0x42eb8f` 更新。`0x42de系` も `0x42de89` / `0x42df29`。"}
  - {target: 0x67b1e0, status: hypothesis, text: "- 一覧は `0x67b1e0` が末尾 append（`0x42f5c2` / `0x42f95f`）。静的優先は先頭勝ち（ロード順）。sticky が立つと種別一致のその 1 本が先。sticky=0/base 時は base が勝ち、sticky=SI の間は 146 重複キー（Meshes 141 / Textures 5）で SI が勝ち得る。base 専用パス検索の成功で sticky は base に戻る。"}
  - {target: 0x42e800, status: hypothesis, text: "- 非 sticky 経路 `0x42e800` は `0xB338E4` を参照せず先頭走査（呼出は `0x801a66` / `0x802254` の 2 箇所のみ）。リセットは `0x42be27` / `0x42be58`（0 代入）。"}
  - {target: d113770a, status: hypothesis, text: "- [x] commit はパス列挙のみ（partial staging は `git diff` から対象 hunk のみ抽出した patch を `git apply --cached`）。#299 の `d113770a` は 9 ファイルを明示列挙。`docs/todo.md` は生成物同梱可の新規則に従う（今回の一連のコード commit に混入なし、docs は `0c2cc51a` で単独 commit）。"}
  - {target: 0e70119a, status: hypothesis, text: "- [x] 解析列（AG/AH/AI/AA/AF/#294/#296/#298）は `tmp/re/` 出力のみで `app/`・`rust/`・端末・commit に触れていない。v947 は read-only。実装列の Rust 変更（bsa-core）は #293 修正として別 commit（`0e70119a`）。"}
  - {target: e55af92b, status: hypothesis, text: "- [注記] `esm_reader.cpp/.h` の `ReferenceData::worldspaceFormID` 追加（#293 修正の一部）は、並行レーンの `e55af92b` commit に同梱された。当方の `9e0c9114` は配置側 hunk のみ。データ欠落はなく、機能・判定への影響なし。"}
  - {target: 0x823B6, status: hypothesis, text: "- **旧 #293 判定（2026-12-16「Khajiit/Argonian 5/5 欠落」）は worldspace 不一致のため無効**。旧対象 M'desi `0x823B6` は SEWorld（WRLD 0x9f18, grid(-1,2)）、Adventurer `0x18FEE` は SETheFringe（WRLD 0x11f7b, grid(-9,-1)）。旧 evidence `docs/evidence/293/README.md` の初回計測節は歴史的記録として残し、先頭に無効・再検証 PASS を追記した。"}
  - {target: 0x174, status: hypothesis, text: "- #298 の未確認: `archive+0x174` ファイル種別マスクのビット定義、`0x42e8e0`/`0x42ea60`/`0x42de系` の上位サブシステム名、DLC BSA 複数ファイル名（`DLCShiveringIsles - Meshes.bsa` 等）の exe 内解決分岐、実機での 146 キー重複 lookup 観測（端末禁止レーン）。"}
値表: claims.tsv#49493-49523, targets.tsv

# 指示書 v3 進捗レポート（2026-12-17 ループ）

対象: `/home/hiroki.kogarumai/Oblivion_Android`（/mnt/c/...）。正典 Oblivion.exe 1.2.0.416 / ESM。出力: `tmp/re/v948_status_report.md`。
本書は指示書 v3 の必須節「裁定の消化」「実装の消化と commit」「解析列の消化」「自己点検」「未確認と残件」に分けて記す。

## 裁定の消化

- **§1.1（#293 基準置換）**: 2026-12-16 に tsumugi #293 note に §1.1 基準（5 部位 bind pose。ノード名一致数は不問、頭 9 は空で可、停止条件は 5 部位のいずれか欠落）を記録済み。以後、判定をノード名一致へ戻していない。
- **§1.2（#288 ファイル名規則）**: `docs/evidence/288/README.md` と `filename_rule.md` に `X.nif → X.egm/.egt/.tri` 規則を記録済み（`sidecarPathForNif(X.nif, ext)`）。
- **§1.3（#289 集合 API）**: `armorBipedToSlots(mask)` と Tail(15) 受入（0x8000 付き 2 件）は commit `b49fa901` で実装済み。本ループで残件 #299（Item/EquipmentManager の複数スロット同時装着）を実装。
- **§1.4（#298 sticky 解析）**: `tmp/re/v947_bsa_sticky_exe.md` で Oblivion.exe の命令を確定（下記「解析列の消化」）。
- **§1.5（AE）**: `tmp/re/v937_si_ctl.md` / `v938_egm_targets.md` に記録済み。
- **2026-12-17 追加裁定 1（commit 規則）**: 生成物 `docs/todo.md` はコード commit に同梱してよい（message に対応 ID を書く）。手で入れる `docs/` 文書は従来どおり単独 commit。本ループではコード commit 9 本（メッセージに #ID）と docs commit `0c2cc51a` を分離して適用した。
- **2026-12-17 追加裁定 2（軸確認）**: y=1606.8 対 地面 400 の 1206 差が軸取り違えかを ESM raw とコードで確認した。結果は「軸取り違えではない」:
  - 配置: `renderer.cpp` の `worldPos(ref.position.x, ref.position.z, ref.position.y)`（ESM DATA 3 float 目 = z(up) を engine Y へ）。
  - 地面: `TerrainData::expandHeights()` が VHGT 33x33 を cell-local `(x=DATA.x, y=DATA.y)` で展開し `worldX=baseX+x*step / worldZ=baseZ+y*step / height`。
  - Tamriel の LAND 付き ACHR 8 体: 7 体が `|z - land(x,y)| <= 18`（中央値 3.5）、`0x000C535F` のみ diff 1303（LAND 304 vs z 1606.8、ESM 側外れ値）。同一セル (14,7) の REFR 99 体中 71 体が |diff| <= 50（中央値 -14.7）。
- **2026-12-17 追加裁定 3（#293 旧判定の無効化・再選定）**: 旧 2026-12-16 判定は worldspace 不一致のため無効。旧 Khajiit `0x000823B6` M'desi は WRLD `0x9f18` SEWorld grid `(-1,2)`、旧 Argonian `0x00018FEE` Adventurer は WRLD `0x11f7b` SETheFringe grid `(-9,-1)` で Tamriel のカメラ座標ではなかった。tsumugi #293 note（現行 id 4372 以降）に明記し、再選定条件「同 worldspace・同セル、XESP 親なし/有効、屋外 Khajiit 1 + Argonian 1、撮影前にセル/座標/地面高さ差を確認」で再検証して PASS（後述）。

## 実装の消化と commit

```text
commit     チケット  内容                                                        検証
87774483   #288      NPC_ 固定長配列保持と EGM/EGT/TRI サイドカー適用            host ALL GREEN (#288 ゲート)
b49fa901   #289      armorBipedToSlots 集合 API と Tail(15) 受入                   ArmorBipedTests（当時 62/62）
f9bb5cdb   #290      CREA CNTO 在庫と MODT raw 24B 保持                           host ALL GREEN
291700bc   #291      XESP 有効状態解決と XRGD 28B 要素保持・配置可否              host ALL GREEN
e039794e   #292      PACK/PSDT/PLDT/PTDT と状態ゲートを AI へ接続、CTDT 計上     AiPackageTests 16/16 他
d901ed7b   #300      NPC の RACE 体部・尾部 bind pose 描画（5 部位）             host ALL GREEN、室内 5/5
0e70119a   #293      bsa-core: 同一ファイル名の重複 hash を全件照合（Vec bucket） cargo bsa-core 8/8、屋外 Argonian 5/5
e0f93b28   #293      RetroFilter sceneFBO に depth renderbuffer を追加          実機屋外で丘・NPC 表示
9e0c9114   #293      main worldspace の world-persistent ACHR を配置             実機屋外で NPC 1147/1093 生成
0c2cc51a   -         docs: #293 屋外再検証 PASS・旧判定無効化・evidence          docs/evidence/293 更新
d113770a   #299      複数 BMDT ビット装備を全スロット同時装着へ                 ArmorBipedTests 71/71、assembleDebug 成功
```

補足:
- `e55af92b`（別レーン #284 の commit）に、並行作業中だった `ReferenceData::worldspaceFormID` の保持（`esm_reader.cpp/.h` の 2 代入 + フィールド）が同梱された。配置側の修正は `9e0c9114` に分離して commit した。
- **#293 の 3 修正**:
  1. `0e70119a` BSA hash 衝突: `bsa-core::Archive` の hash_index が `HashMap<u64, usize>` で後勝ち1件のみ保持していた。ファイル hash はフォルダを含まないファイル名のみ計算のため `creatures\horse\tail.nif` と `characters\argonian\tail.nif` が同 hash になり Argonian `Tail.NIF` が find 不能（4/4）だった。`HashMap<u64, Vec<usize>>` + 正規化フルパス照合へ修正、`find_file_resolves_same_name_across_folders` テスト追加。
  2. `e0f93b28` RetroFilter sceneFBO 深度欠落: sceneFBO に `GL_DEPTH_ATTACHMENT` が無く、屋外で後段 terrain（地平線下）と sky dome（地平線上）が常に上書きするため NPC が消え、地形の丘も空に潰れて地平線が一直線に見えていた。`sceneDepthRBO` (`GL_DEPTH_COMPONENT24`) を attach（resolution 変更・cleanup で delete）。診断: NPC draw 直後 `glReadPixels(749,667)` は `(115,105,90)`、最終画素は地形色 `(24,28,33)`。
  3. `9e0c9114` world-persistent ACHR の配置スキップ: Tamriel の CellChild group `0x00023777`（flags 0x400、224 体）は cell registry で実セル `0x808B` に置換されるため `getCellByFormID(0x23777)==null`。main worldspace の actor ref は未登録所有 cell でも絶対座標で配置するよう修正（XESP disabled は従来どおり弾く）。
- **#299 の実装**:
  - `Item::bipedSlotMask` と `occupiedSlotMask()` / `occupiesSlot()` を追加。単一スロット品は `equipSlot` からビットを導出し既存挙動不変。
  - `ItemFactory::loadArmorsFromESM` と `ClothingConverter::convertToItem` が BMDT low16 を集合として保持（Clothing は BMDT zero 時のみ従来ヒューリスティックへフォールバック）。
  - `EquipmentManager::equip` は全ビット分を占有し、重なるスロットの既存アイテムはその全スロットから解除。`unequip(slot)` は同アイテムを全スロットから解除。`getAllEquipped` / `getTotalStats` は同一アイテムを 1 回だけ計上。`isEquipped(Item)` を追加し UI の装備判定を委譲。
  - `EquipmentEffectSystem::applyEquippedBonuses` の Weapon 判定を `occupiesSlot(Weapon)` に。
  - `ArmorBipedTests` に 9 テスト追加（62→71）。`run_host_tests.sh` に `inventory/equipment_manager.cpp` を追加。

### 検証（実測）

- 実機 `emulator-5554`（1920x1200 / 240dpi、device.txt は `docs/evidence/293/`）: Tamriel cell (10,2) 屋外。
  - Khajiit Vajhira（ACHR `0x26b57` / base `0x1ec5d`、cell (10,2)、pos (43155.5,10455.9,4296.0)、land diff 0、XESP なし）→ 実行時 NPC 1147。`NPC 1147 bind-pose parts: 5/5 loaded from 5 paths`、npcinfo `Race: Khajiit`。
  - Argonian Hunting Tail（ACHR `0x9823c` / base `0x98295`、cell (10,2)、pos (43059.2,10302.8,4296.0)、land diff 0、XESP なし）→ 実行時 NPC 1093。`NPC 1093 bind-pose parts: 5/5 loaded from 5 paths`、npcinfo `Race: Argonian`。
  - 操作: `settime 12` → `show1stperson`（ログ確認）→ `teleportcell 10 2`（listener (43008,4296,10240)）→ `moverel 148 616`（listener (43156,4296,10856)）。`renderNpcMeshes: actors=4 parts=17`。
  - 証拠: `docs/evidence/293/outdoor_after_fp.png`（丘の上に T-pose の人型 NPC 複数）、`outdoor_before_depthfix_fp.png`（修正前: 平坦な地平線・NPC 不在）、`outdoor_npcinfo_1147_khajiit.png`、`outdoor_npcinfo_1093_argonian.png`、`outdoor_log_excerpt.txt`。
- `cargo test --offline --workspace`（rust/）: EXIT=0（31 test result: ok）。`cargo test --offline -p bsa-core` 8/8。
- host tests（#293 修正後）: `tools/host_tests/run_host_tests.sh` → `HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped)`、57 suites PASSED、EXIT=0（`/tmp/opencode/host_293_green.log`）。
- host tests（#299 後）: `tools/host_tests/run_host_tests.sh` → `HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped)`、57 suites PASSED、ArmorBipedTests **71/71**（`Total: 71 | Pass: 71 | Fail: 0`）、EXIT=0（`/tmp/opencode/host_299b.log`）。Android `:app:assembleDebug` (x86_64 injected) BUILD SUCCESSFUL、`precheck: OK`。
- tsumugi: #293 done、#298 done、#299 done、#300 done。

## 解析列の消化

- 既存完了（Lane 出力、read-only、`tmp/re/`）:
  - AG `v940_skin_struct.md`（NiSkinInstance/NiSkinData/NiSkinPartition、Bones 明示配列、f32 非量子化、bind S=inverse(S∘W)）
  - AH `v941_vertex_format.md`（位置/法線/UV/色 f32、index u16、NiTriStrips L=Tri+2 縮退 222,800 skip）
  - AI `v942_facegen_apply.md`（FaceGen 適用計算）
  - AA `v943_xesp_xrgd.md`（XESP 第2 dword は bit0 のみ、XRGD 28B 要素）
  - AF `v944_pack_states.md`（PACK 種別・状態機構）
  - 付随: AD `v945_anim_groups.md`（43 グループ・速度選択・IDLE ANAM）、AE `v946_pack_residual.md`（PKDT 残ビット・状態5・CTDA 0x35）
- 本ループ追加: **#298 `v947_bsa_sticky_exe.md`**（Oblivion.exe 命令解析）
  - sticky グローバル `0xB338E4` を確認。`0x42e8e0`（ファイル読込）は `0x42e96b` で sticky を読み、`archive+0x174` のファイル種別マスク一致なら sticky を最初に試す（`0x42e989..0x42e9cd`）。ミス時は `0x42e9d4` で一覧 `0xB338E0` の先頭から走査（`0x42e9e6` で試済 sticky をスキップ）。フォールバック成功時に `0x42ea4d: mov ds:0xB338E4, esi` で sticky を更新。ミスでは不変。並列 `0x42ea60` も `0x42eaeb` 参照 / `0x42eb8f` 更新。`0x42de系` も `0x42de89` / `0x42df29`。
  - 一覧は `0x67b1e0` が末尾 append（`0x42f5c2` / `0x42f95f`）。静的優先は先頭勝ち（ロード順）。sticky が立つと種別一致のその 1 本が先。sticky=0/base 時は base が勝ち、sticky=SI の間は 146 重複キー（Meshes 141 / Textures 5）で SI が勝ち得る。base 専用パス検索の成功で sticky は base に戻る。
  - 非 sticky 経路 `0x42e800` は `0xB338E4` を参照せず先頭走査（呼出は `0x801a66` / `0x802254` の 2 箇所のみ）。リセットは `0x42be27` / `0x42be58`（0 代入）。
  - 結論: app の `m_lastHitArchiveIndex` + `archiveSearchOrder` 回転 + `closeAllArchives()` で -1 は原作と実効一致。**コード修正不要**。

## 自己点検

- [x] `git status`: `renderer.cpp` の他レーン hunk（`book_image_path.h` / `initGameSystems` resolver の #273、13 行）は未 stage のまま残っている（`git diff app/src/main/cpp/engine/renderer.cpp` で確認）。`.github/memory/session-memory.json` も他者変更として未 stage。
- [x] commit はパス列挙のみ（partial staging は `git diff` から対象 hunk のみ抽出した patch を `git apply --cached`）。#299 の `d113770a` は 9 ファイルを明示列挙。`docs/todo.md` は生成物同梱可の新規則に従う（今回の一連のコード commit に混入なし、docs は `0c2cc51a` で単独 commit）。
- [x] `[確定(命令)]` / `[確定(データ)]` / `[部分確定]` / `[推測]` を区別（v947 は命令根拠、v948 の軸確認はデータ実測、LIGH の [推測] は #284 側の記録を変更せず）。
- [x] #293 基準は §1.1 のまま（ノード名一致に戻していない）。tsumugi #293 の旧メモと新 note の両方に旧判定無効を明記。
- [x] #288 evidence に §1.2 ファイル名規則を記載済み。
- [x] 解析列（AG/AH/AI/AA/AF/#294/#296/#298）は `tmp/re/` 出力のみで `app/`・`rust/`・端末・commit に触れていない。v947 は read-only。実装列の Rust 変更（bsa-core）は #293 修正として別 commit（`0e70119a`）。
- [x] 実装 1 本ずつ直列: #299 実装→単体テスト（71/71）→Android ビルド→host。端末は #293 検証時のみ使用（他タスクで未使用）。
- [注記] `esm_reader.cpp/.h` の `ReferenceData::worldspaceFormID` 追加（#293 修正の一部）は、並行レーンの `e55af92b` commit に同梱された。当方の `9e0c9114` は配置側 hunk のみ。データ欠落はなく、機能・判定への影響なし。

## 未確認と残件

- **旧 #293 判定（2026-12-16「Khajiit/Argonian 5/5 欠落」）は worldspace 不一致のため無効**。旧対象 M'desi `0x823B6` は SEWorld（WRLD 0x9f18, grid(-1,2)）、Adventurer `0x18FEE` は SETheFringe（WRLD 0x11f7b, grid(-9,-1)）。旧 evidence `docs/evidence/293/README.md` の初回計測節は歴史的記録として残し、先頭に無効・再検証 PASS を追記した。
- 屋外の他候補（Highwayman 各家、M'aiq、Peejeen、Beewos 等）の個別実機確認は未実施（候補選定条件は満たすが、代表 2 体で検証）。
- RetroFilter 深度アタッチメント修正は引擎全体の描画順に影響するため、他セル（屋内/屋外）のスクリーン回帰比較は未取得。修正前後の比較は Tamriel (10,2) の 1 系統のみ。
- #299 の装備操作は console `equip`/`unequip` callback が未実装 stub のため、実機での装着 UI 確認は未実施。論理は `ArmorBipedTests` 71/71 と Android ビルドで確認。
- #298 の未確認: `archive+0x174` ファイル種別マスクのビット定義、`0x42e8e0`/`0x42ea60`/`0x42de系` の上位サブシステム名、DLC BSA 複数ファイル名（`DLCShiveringIsles - Meshes.bsa` 等）の exe 内解決分岐、実機での 146 キー重複 lookup 観測（端末禁止レーン）。
- #298/#299/#293/#300 は done 予定。#301（別レーン起票: assets/game 型重複統合）は未着手。正式な end-to-end スクショは `docs/evidence/293/` に保存済み。
