# #293 Khajiit / Argonian の RACE 19 部品・骨格選択 実機確認

## 2026-12-17 再検証（有効） — 屋外 PASS・旧判定は無効

### 旧判定の無効化

- 2026-12-16 の旧「5 部位欠落」判定（下記「初回計測」）は **worldspace 不一致のため無効**。
  - 旧 Khajiit 対象 ACHR `0x000823B6` M'desi は WRLD `0x9f18` `SEWorld`（grid `(-1,2)`）の REFR で、カメラの Tamriel 主世界 `(-704.4, 1038.1, 8918.9)` には不在。
  - 旧 Argonian 対象 ACHR `0x00018FEE` Adventurer は WRLD `0x11f7b` `SETheFringe`（grid `(-9,-1)`）の REFR。
  - 旧実測座標も (x, z, y) の取り違えを含んでいた。以下は歴史的記録として残す。

### 軸の確認（取り違えなし）

- 配置は `renderer.cpp` の `worldPos(ref.position.x, ref.position.z, ref.position.y)`（ESM Z-up → engine Y-up、鉛直 = ESM DATA 3 float 目）。
- 地面は `TerrainData::expandHeights()` の VHGT 33x33 を cell-local `(x=DATA.x, y=DATA.y)` で展開し、`worldX=baseX+x*step / worldZ=baseZ+y*step / height` で同じ軸。
- Tamriel の LAND 付き ACHR 8 体の実測: 7 体は `|z - land(x,y)| <= 18`（中央値 3.5、例: `0x26b57` 0・`0x9823c` 0・`0xc5360` 2・`0xa349a` 3・`0xc5361` 4・`0xc5362` 18）。例外は `0x000C535F` Highwayman のみ `LAND 304 vs z 1606.8`（diff 1303、ESM 側の外れ値）。同一セル (14,7) の REFR 99 体も 71 体が `|diff|<=50`（中央値 -14.7）。
- 結論: 軸の取り違えではなく、下記 3 件の実装/エンジン欠陥が屋外で NPC を見えなくしていた。

### 修正 1: world-persistent ACHR の配置スキップ

- Tamriel の world-persistent ACHR 224 体（GRUP type 6 label `0x00023777`、record flags `0x400`。Vajhira `0x26b57`・Hunting Tail `0x9823c` 等）は、cell registry が疑似セル `0x23777` を実セル `0x0000808B`（grid 0,0 の LAND 保持）に置換するため `getCellByFormID(0x23777)==null` となり、placement で全スキップされていた。
- `ReferenceData::worldspaceFormID` を追加し（`esm_reader.cpp` の decodeReference / decodeActorReference で `rec.worldspaceFormID` を保持）、main worldspace の actor ref は所有 cell が未登録でも絶対座標で配置するよう修正。AI package 位置索引も同じ条件へ。
- 修正後ログ: `Placed NPC: 0x0001A118 'S'fara' at (89032.2, 566.9, -34488.9)` 等、先頭から persistent actors が配置（`Placed 344 actors ...`）。

### 修正 2: RetroFilter sceneFBO の深度アタッチメント欠落（屋外描画の主因）

- `RetroFilter::createFramebuffers()` の sceneFBO は `GL_COLOR_ATTACHMENT0` のテクスチャのみで **depth renderbuffer が無かった**。そのため scene パスの `GL_DEPTH_TEST` は実効せず、描画順の後のパスが常に上書き:
  - 屋外: 地平線より上は最後の sky dome が上書き、下は terrain が上書き → NPC の全身が消え、地形の丘も空に潰れて地平線が一直線に見えていた。
  - 屋内: terrain / sky pass が無いため NPC は見えていた（#300 の屋内証拠と整合）。
- 診断（一時ログ）: NPC draw 直後の `glReadPixels` は `px=(749,667)` で `rgba=(115,105,90,255)`（NPC の色）を返し、`glIsEnabled(GL_DEPTH_TEST)=1 / GL_DEPTH_WRITEMASK=1 / depthFunc=0x203` だが最終画面は地形色 `(24,28,33)`。sceneFBO に深度が無いことと一致。
- 修正: `sceneDepthRBO` を生成し `GL_DEPTH_COMPONENT24` で `GL_DEPTH_ATTACHMENT` へアタッチ（生成・resolution 変更時の削除・cleanup を追加。`retro_filter.h/.cpp`）。
- 修正後: 屋外で地形の丘が正しく陰影付きで見え、T-pose の NPC が地形・空に上書きされず表示（`outdoor_after_fp.png`）。修正前の同一条件スクショは `outdoor_before_depthfix_fp.png`（平坦な地平線と NPC 不在）。

### 修正 3: BSA 重複ファイルハッシュ（Argonian Tail.NIF）

- `bsa-core::Archive::parse()` は `HashMap<u64, usize>` に hash→1 entry を上書き登録していた。BSA の 64-bit ファイルハッシュは **フォルダを含まないファイル名のみ**から計算されるため、`meshes\creatures\horse\tail.nif` と `meshes\characters\argonian\tail.nif` が同じ hash を持ち、後勝ちで片方が照合不能になっていた。
- 実機ログ: `resolveNpcBodyPartPaths: RACE body MODL not found: meshes/characters/argonian/tail.nif`（ファイルは `Oblivion - Meshes.bsa` に size 11300 / off 338562882 で実在。v930 CSV とも一致）。このため Argonian だけ 4/4 ロード（tail 欠落）だった。
- 修正: `hash_index: HashMap<u64, Vec<usize>>` の bucket にし、`find_file` は同一 hash の全候補から正規化フルパス一致を返す。`bsa-core` に同一ファイル名・別フォルダの回帰テストを追加（`find_file_resolves_same_name_across_folders`）。
- 修正後: `NPC 1093 bind-pose parts: 5/5 loaded from 5 paths`（Argonian）、`NPC 1147 bind-pose parts: 5/5 loaded from 5 paths`（Khajiit）。

### 再選定条件と結果（2026-12-17 実機 `emulator-5554`、1920x1200 / 240dpi）

- 条件: カメラと同じ worldspace・同じセル（座標の属する Tamriel cell）、XESP 親なし/有効、屋外 Khajiit 1 + Argonian 1、撮影前にセル・座標・地面高さ差を確認。
- 候補（`tmp/opencode/probe_candidates2.py` 出力、ESM raw）:
  - Khajiit Vajhira: ACHR `0x00026B57` / base `0x0001EC5D`、Tamriel cell grid `(10,2)`、pos `(43155.5, 10455.9, 4296.0)`、LAND height 4296（diff 0）、XESP なし。
  - Argonian Hunting Tail: ACHR `0x0009823C` / base `0x00098295`、同 cell `(10,2)`、pos `(43059.2, 10302.8, 4296.0)`、LAND height 4296（diff 0）、XESP なし。
- 操作: `settime 12` → `show1stperson`（ログ確認）→ `teleportcell 10 2`（listener `(43008,4296,10240)`）→ `moverel 148 616`（listener `(43156,4296,10856)`）。
- 実機ログ（`outdoor_log_excerpt.txt`）: `NPC 1147 bind-pose parts: 5/5 loaded from 5 paths`、`NPC 1093 bind-pose parts: 5/5 loaded from 5 paths`、`renderNpcMeshes: actors=4 parts=17`。
- npcinfo（`outdoor_npcinfo_1147_khajiit.png` / `outdoor_npcinfo_1093_argonian.png`）:
  - NPC 1147: `Race: Khajiit` / `Class: Hunter` / Position `(43107.957031, 4296.0, 10300.340820)`。
  - NPC 1093: `Race: Argonian` / `Class: Sharpshooter`（Name Hunting Tail）/ Position `(43257.664062, 4296.0, 10197.833008)`。
- 画面（`outdoor_after_fp.png`）: 緑の丘と空を背景に T-pose の屋外人型 NPC 複数（Khajiit/Argonian を含む）が表示。頭部は FaceGen 待ちで対象外、bind pose のみ。

### 判定（2026-12-17）

- 条件1（Khajiit 屋外 5/5 bind pose 表示）: PASS（`outdoor_after_fp.png`、`NPC 1147 5/5`、npcinfo Khajiit）
- 条件2（Argonian 屋外 5/5 bind pose 表示）: PASS（`outdoor_after_fp.png`、`NPC 1093 5/5`、npcinfo Argonian）
- 条件3（旧判定の無効化）: 済み（上記、SEWorld/SETheFringe の worldspace 不一致）
- 停止条件なし（旧判定は無効）。

### 未確認

- 他の Tamriel 屋外 Khajiit/Argonian 候補（Highwayman 各家、M'aiq、Peejeen 等）の個別実機確認は未実施。
- 屋外 NPC のアニメーション・ノードアタッチ・FaceGen は本チケット対象外。
- 深度アタッチメント修正は引擎全体の描画順に影響するため、他セルの屋外/屋内スクリーンの回帰は未取得。

---

# #293 Khajiit / Argonian 5 部位 bind pose 実機確認（v3 §1.1 基準）

計測日: 2026-12-16。端末: `emulator-5554`（`wm size` 1920x1200 / density 240 / rotation 0、`docs/evidence/293/00_device.txt`）。
APK: `app/build/outputs/apk/debug/app-debug.apk`（mtime 2026-12-16 17:58、234.2 MB）を `adb install -r` で導入（成功）。
端末データ: `files/data/Oblivion.esm`（277,504,985 B）、`Oblivion - Misc.bsa`、`Oblivion - Meshes.bsa`（新規配置 671,405,897 B）。

## 基準（§1.1）

- 5 部位（胴・脚・手・足・尾）が bind pose の正しい位置に出ること。ノードアタッチ・名前一致は問わない。
- Tail は `Bip01 TailRoot` + `Tail01..08` へスキンフォロー（今回は bind pose のみ）。
- 頭 9 は Head 直付けで FaceGen 待ちのため空で可。
- 停止条件: 5 部位のうち 1 つでも出ない。

## 結果（判定: FAIL / 停止条件該当）

**Khajiit・Argonian とも 5 部位すべて画面に出なかった（5/5 欠落）。**

### 起動・ログ

- `run4_attempt1_log.txt`: 起動失敗（`merge_geometry` 系の SIGSEGV）を 1 回挟んだ後、2 回目でタイトル到達。
- `12-16 11:16:43.996 I/WorldManager(22671): Player spawned in cell 12950 (0x0000808B) grid=(0,0) ground=3080.0`
- `12-16 11:16:48.122 I/MainActivity(22671): BGM playing: Special/tes4title.mp3`
- 骨格選択ログ（`NpcManager` DEBUG）:
  - `0x000223C7`（Khajiit）: `beast=1 (sNPCModelBeast): Characters\_Male\SkeletonBeast.NIF` を 6 件。
  - `0x00023FE9`（Argonian）: `beast=1 (sNPCModelBeast): Characters\_Male\SkeletonBeast.NIF` を 5 件。
  - 非 beast 例: `0x00000907`（Imperial）: `beast=0 (sNPCModel): Characters\_Male\Skeleton.NIF`。
- `12-16 11:17:00.937 D/Renderer(22671): NPC mesh streaming: 400 loaded, 0 unresolved (radius 6000)`（起動直後）。

### 操作（console は既知の D → Debug Console）

`/etc/...` ではなく装置内 console コマンドで移動。既知の `teleport` は `cmdTeleport` が `appendOutput` のみで位置を変更しないため使わず、`moverel` を使用。

- タイトル → New（`(720,938)`）→ Done（`(650,1007)`）→ 確認 Yes（`(960,605)`）→ OK（`(960,755)`）で HUD（`34_hud.png`）。
- Khajiit 対象: ACHR `0x000823B6` / base NPC `0x000823BE` `M'desi`（ESM 実測 render `(-704.4, 1038.1, 8918.9)`）。
  - `11:19:40.152 I/ConsoleInputBridge(22671): Console command: moverel -2752 6871`（初期スポーン `(2048, x, 2048)` から移動）。
  - `35_khajiit_move.png`: 新しい地形は描かれたが NPC の胴・脚・手・足・尾は 1 つも見えない（画面中央に地面のみ）。
- Argonian 対象: ACHR `0x00018FEE` / base NPC `0x00018FDA` `Adventurer`（ESM 実測 render `(-35155.0, 1336.0, -3835.2)`）。
  - `11:21:45.982 Console command: moverel -34451 -12`（入力が末尾 `-12` で切れたため）、`11:22:40.617 Console command: moverel 0 -12742` で目的位置へ。
  - `38_argonian_move2.png`: 地形のみで 5 部位は見えない。
  - `11:22:42.030 D/Renderer(22671): NPC mesh streaming: 0 loaded, 1 unresolved (radius 6000)`（移動先での新規メッシュ 1 件が unresolved）。
  - 移動中に `Rust NIF parse failed: -4` が複数回（distantlod/地形系の読み込み、`38_argonian_move2_log.txt`）。

### スクリーンショット・ログ（保存分）

- `34_hud.png`: HUD 到達（chargen 完了後）。
- `35_khajiit_move.png`: Khajiit 位置（M'desi 付近）。
- `38_argonian_move2.png`: Argonian 位置（Adventurer 付近）。
- `run4_attempt1_log.txt`: 起動〜ワールド生成・骨格選択・HUD 到達の連続ログ。
- `35_khajiit_move_log.txt` / `38_argonian_move2_log.txt`: 移動とクラッシュ/未解決の記録。
- その他の試行画面・ログは作業領域 `/tmp/opencode/293_extra/` に退避。

## 原因分類（§5、AG 結果まで）

- **パス**: 起動直後は `400 loaded, 0 unresolved` で NIF 解決自体は成立。Argonian 移動先で `1 unresolved` はあるが、Khajiit 位置の時点で既に 5 部位欠落しているため主因ではない。
- **スキン / 属性**: AG（`tmp/re/v940_skin_struct.md`）で体部 NIF は `NiSkinInstance` → `NiSkinData` / `NiSkinPartition` を持ち、`NiSkinInstance.Bones` 明示配列 + f32 非量子化 4 影響/頂点。ボーン索引は NiNode 子順ではなく明示配列（停止条件該当）。
- **実装（主因、現時点の確定範囲）**: `resolveNpcMeshPath` は beast で `Characters\_Male\SkeletonBeast.NIF` を返しており、`NPC::meshAssetPath` は骨格 NIF のみ。骨格 NIF は 71/80 NiNode でメッシュ形状を持たず、RACE の `headParts[9]` / `maleBodyParts[5]` / `femaleBodyParts[5]`（`KhajiitTail.NIF` / `Tail.NIF` 等）をロード・アタッチ・スキニング描画する経路が実装されていない。したがって 5 部位は描画されない。
- AH（頂点属性形式）の結果待ち。ただし本欠落は属性形式以前に「体部・尾部パーツを描画対象に載せていない」実装欠落によるもの。
