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
