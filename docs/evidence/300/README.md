# #300 RACE 体部・尾部 bind pose 実機確認

計測日: 2026-12-16。端末: `emulator-5554`（`Pixel_API34`、`wm size` 1920x1200 / `wm density` 240、Android 14、`device.txt`）。
APK: `app/build/outputs/apk/debug/app-debug.apk` を `adb install -r` で導入（成功）。

## 対象

- セル: `Border Watch Inn`（interior cell 14687 / `0x00093CE0`）。`teleportinterior BorderWatchInn` で進入。
- NPC: `NPC 1490`（Race: Khajiit / Class: Publican、Position `(266.9, -117.95, 213.58)`、`npcinfo_1490.png`）。
  5 部位: `meshes/characters/_male/femaleupperbody.nif` / `femalelowerbody.nif` / `femalehand.nif` / `femalefoot.nif` / `meshes/characters/khajiit/khajiittail.nif`。
- 頭部 9 パーツは #293 基準どおり FaceGen 待ちのため対象外（空で可）。

## 操作（同一条件）

1. 起動 → New Game → console `show1stperson`。
2. `teleportinterior BorderWatchInn` → `moverel 267 586`（プレイヤー `(267.0, 0.0, 586.0)`、NPC 方向 -Z を注視）。
3. before: 同一 APK ソースから `Renderer::renderNpcMeshes()` の呼び出し 1 行のみコメントアウトしてビルド（NIF ロード・`bodyMeshes` 構築は同じ）→ 同手順で撮影。
4. after: 呼び出しを戻した最終 APK → 同手順で撮影。

## 事実

- ロード（before/after 共通、`before_log.txt` / `after_log.txt`）:
  - `NPC 1490 bind-pose parts: 5/5 loaded from 5 paths`
  - `femaleupperbody.nif (skin=1, verts=1316, indices=6780)`
  - `femalelowerbody.nif (skin=1, verts=693, indices=3522)`
  - `femalehand.nif (skin=1, verts=1708, indices=8418)`
  - `femalefoot.nif (skin=1, verts=440, indices=1878)`
  - `khajiittail.nif (skin=1, verts=145, indices=744)`
- 描画（after、`after_log.txt`）: `renderNpcMeshes: actors=1 parts=5`。
- 画面差分（1920x1200、before vs after）:
  - `before_borderwatch_inn.png`: 室内のみ、人物なし。
  - `after_borderwatch_inn.png`: 同位置・同構図に T-pose 人物が出現。
  - 体部領域 `x=600..1400, y=650..1150` の変更画素: `20902`、バウンディングボックス `(797,784)-(1123,1143)`。
  - 全画面変更画素: `25660 / 2304000`（`1.11%`、HUD の FPS 表示差を含む）。
  - 人物部の拡大: `before_borderwatch_body_2x.png` / `after_borderwatch_body_2x.png`。
- after の人物に写っている部位: 胴＋腕（femaleupperbody）、手（femalehand）、脚（femalelowerbody）、足（femalefoot）、骨盤中央から足元へ垂下する尾部（khajiittail、連節が見える）。

## 判定

- 5 部位（胴・脚・手・足・尾）が bind pose で表示される: PASS（after スクリーンショット、`renderNpcMeshes: actors=1 parts=5`、5/5 ロード）。
- before では同一位置に人物が表示されない: PASS（before スクリーンショット、変更画素 20902）。
- 停止条件（5 部位の 1 つでも欠落）: 該当なし。

## 未確認

- 屋外セル Tamriel (14,7) の Khajiit Highwayman NPC 1006 は 5/5 ロード・`renderNpcMeshes: actors=1 parts=5` まで確認したが、実機スクリーンショットでは画面に現れなかった。同地点の NPC 座標 y=1606.8 に対しプレイヤーの接地 y は 400（`checkGroundCollision` の地形高さ）で、屋外の地形高さ・遮蔽との関係は未解決（#300 のスコープ外として残す）。
- Argonian の実機可視確認は本計測では未実施（Khajiit 女性のみ）。
- bind pose のみ。骨格ノードへのアタッチ・アニメーション・頭部 FaceGen は対象外。
