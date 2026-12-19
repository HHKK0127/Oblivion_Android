# #288 FaceGen エミュレータ A/B 受入（裁定 25、device: emulator）

状態（2026-12-19）: **エミュレータ受入済み（主判定: ログ・ホスト実データ・定性）。画素差分は従判定。実機 `G0011K0602760BPN` は未実施。**
この記録は実機受入ではなく `emulator-5554` での機能検証として扱う。実機受入は端末再接続後に `docs/evidence/288/acceptance_runbook.md` で別途行う。

## 1. 対象と環境

- 環境: `emulator-5554`（`sdk_gphone64_x86_64`、Android 14、`x86_64`、`wm size 1920x1200`、density 240、`user_rotation=0`、`accelerometer_rotation=1`、`screen_off_timeout=2147483647`、`hide_error_dialogs=1`）。一次記録 `docs/evidence/288/emulator_before_after/00_env.txt`。
- 旧 APK（before）: commit `452f42be` 系 `tmp_306_build`、size `148324695`、md5 `627f50fdb7a0421f724e1d7958977675`、sha256 `aa33f678b1e648cb04d8b9cc05dd25328f0aa28bcabf43ef2b73fd3a81d05667`。端末 `pm path` の base.apk と md5/sha256 一致（`01_old_apk_install.txt`）。
- 新 APK（after）: `e76504f1` 系 `tmp_head_build`、size `148353823`、md5 `426a6a108020146b20f309610704a391`、sha256 `08a47170ca323f517d39898a4241ec72a737e1094791485561be0690c5385e76`。端末 base.apk と md5/sha256 一致（`02_new_apk_install.txt`）。
- データ: `files/data` 18 件（`/sdcard/OblivionData` 復元済み）。
- 正典: `docs/evidence/288/acceptance_runbook.md` §3、`tmp/re/v1007_288_design.md`。

## 2. 撮影手順（旧・新で同一スクリプト）

1. 対象 APK を `adb install -r -t` で入れ、`pm path` の md5 を確認。
2. `am start` → 35 秒待機 → Title `New` → chargen `Done` → 確認 `Yes` → `OK` → HUD。
3. Debug Console を開き、同一コマンド列を送る:
   `settime 12` → `show1stperson` → `teleportcell 10 2` → `moverel 148 616` → `readbook 0x00002DAB` → `closebook` → `readbook 0x00002DAB` → `closebook`（ダミー open 2 回のウォームアップ）。
4. console を閉じ、5 秒後に before/after を撮影し、さらに約 10 秒後にドリフト確認用を撮影（`10_old_before.png` / `20_new_after.png` は採用ペア、`11_old_drift_3s.png` / `21_new_drift_3s.png` は参考）。
5. 旧 APK では `tai` が console に無いことを確認（`05_old_tai_console.png`、`05_old_tai_log.txt`: `Console command: tai` のみ）。
6. 裁定 24 方式 1 の `setai` 固定は停止条件に該当したため不採用。理由は §6。

## 3. 主判定

### 3.1 ログ（`facegen head`）

- 旧 APK: `facegen head` 行 **0 件**（`10_old_facegen_log_count.txt` = `0`、`10_old_facegen_head_log.txt` は 0 バイト）。
- 新 APK: **4 件**（`20_new_facegen_head_log.txt`）。全行:

```text
12-19 11:20:46.917 I/Renderer(13923): facegen head: mesh=1501 egm=1820 modes=80 applied_verts=1501 changed_verts=1469 max_delta=1.945457 path=meshes/characters/khajiit/headkhajiit.nif
12-19 11:20:47.028 I/Renderer(13923): facegen head: mesh=1275 egm=1736 modes=80 applied_verts=1275 changed_verts=1243 max_delta=0.738497 path=meshes/characters/imperial/headhuman.nif
12-19 11:20:47.115 I/Renderer(13923): facegen head: mesh=1918 egm=2940 modes=80 applied_verts=1918 changed_verts=1886 max_delta=1.148703 path=meshes/characters/argonian/headargonian.nif
12-19 11:20:47.232 I/Renderer(13923): facegen head: mesh=1275 egm=1736 modes=80 applied_verts=1275 changed_verts=1243 max_delta=0.785067 path=meshes/characters/imperial/headhuman.nif
```

- Vajhira 分: `mesh=1501 egm=1820 modes=80 applied_verts=1501 changed_verts=1469 max_delta=1.945457 path=meshes/characters/khajiit/headkhajiit.nif`。
- 期待値（runbook §3.2: `mesh=1501 egm=1820 modes=80 applied_verts=1501 changed_verts>0`）と一致。**PASS**。

### 3.2 ホスト実データ（参照、併記）

- 既存のホストテスト記録 `docs/evidence/304/host_tests_console_fix.log`: `FaceGenSidecarTests` **Total 73 / Pass 73 / Fail 0**、`HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive)`。
- 実 NIF 1501 頂点 vs EGM 1820 の既知期待値（runbook §3.3）: Vajhira RACE+NPC の v0 変位 `[-0.140104, 0.164535, 0.136399] ±1e-4`、NPC 単独 `[-0.064614, 0.033996, 0.002723]`。
- エミュレータ logcat の `applied_verts=1501` / `changed_verts=1469` はこの host 実データ検証と同じメッシュ頂点数・非ゼロ変位の前提に一致する（参照情報であり、本エミュレータ実行で ±1e-4 を再測定したものではない）。

### 3.3 定性（スクリーンショット目視）

- 旧 APK（`10_old_before.png`）: cell (10,2) の屋外で 2 体の body メッシュが描画されるが、どちらも頭部メッシュは無く首〜肩で終わる（顔・耳・口吻が見えない）。
- 新 APK（`20_new_after.png`）: 同じカメラ・同じ空で、手前の Khajiit（Vajhira）に耳と口吻のある頭部が描画され、奥の個体にも頭部が見える。旧 APK との差は「頭部メッシュの有無」として目視で明確に確認できる。
- 新 APK の `facegen head` ログ 4 件（Khajiit 1、Imperial 2、Argonian 1）と、近傍 4 NPC に頭部が付く事実が整合する。**PASS**。

## 4. 従判定

### 4.1 背景・カメラ一致（判定に使用）

`10_old_before.png` vs `20_new_after.png` の NPC 不在背景パッチ（チャンネル差の最大値 D = max(|dR|,|dG|,|dB|)）:

```text
sky_far_right   (1000,120)-(1500,300): n=90000  mean_abs_diff=0.0000 diff>10=0.0000% max=0
hill_far_right  (1000,300)-(1500,450): n=75000  mean_abs_diff=0.0004 diff>10=0.0000% max=8
ground_right    (1000,800)-(1500,1000): n=100000 mean_abs_diff=0.0210 diff>10=0.0000% max=9
left_hill       (250,380)-(400,450):   n=10500  mean_abs_diff=0.0882 diff>10=0.0000% max=9
```

背景の差は有意でなく、カメラ・解像度・ライティングは一致している。**背景一致 PASS**。

### 4.2 NPC bounding box 検出と整列（参考値・判定に不使用）

グレー画素（`max-min<=18`、`55<=max<=200`）の連結成分を統合して NPC bbox を検出（`pixel_compare_reference.txt`）:

```text
old_before: [[12183, 329, 477, 603, 742], [11367, 712, 484, 952, 734]]
old_drift:  [[10707, 368, 484, 626, 734], [10260, 692, 499, 924, 728]]
new_after:  [[53310, 381, 380, 832, 859]]
new_drift:  [[45801, 425, 380, 881, 835]]
```

- NPC は `tai` 不在かつ `setai` が no-op stub のため歩き続け、ドリフト画像との比較で bbox 中心が `(+31.0,-0.5)` / `(-24.0,+4.5)` / `(+46.5,-12.0)` px 移動（撮影間隔は約 10 秒）。旧は 2 クラスタ、新は重なりで 1 クラスタとなり、位置・個体数・スケールが一致しない。
- 従判定として bbox 頭部帯（bbox 上端 25%）を 96x48 に正規化して比較した参考値は `old_cluster0 vs new: mean_abs_diff=16.3414, diff>10=39.8980%`、`old_cluster1 vs new: mean_abs_diff=16.6251, diff>10=41.6558%`。**位置ずれと個体対応の不確かさを含む参考値であり、合否判定には使用しない。**

## 5. body 5 部位と代替

- body 5 部位の画素回帰差分は**実施しない**。NPC が位置・姿勢とも一致せず、固定座標 diff は #288 由来でない移動差を含むため回帰の根拠にできない（裁定 25  prohibition）。
- 代替根拠: ホストの実データテスト（`FaceGenSidecarTests` 73/73 PASS、`HOST RUNNER: ALL GREEN`）と、既存の #304 エミュレータ受入記録 `docs/evidence/304/emulator_acceptance.md`（console/UI 3/3 一致、BMDT 不変、body 経路の退行なし）。本記録は body 5 部位の画素回帰を「未実施」と明記し、PASS とは書かない。

## 6. 経緯（裁定 24 方式 1 の停止）

- `setai` は両 APK で no-op stub（旧 `452f42be` の `app/src/main/cpp/engine/renderer.cpp:1276-1280`、新 `16fc3b99` の `renderer.cpp:1328-1332`）。console は「NPC <id> AI set to idle」と表示するが状態は変わらない。
- `settimescale` は存在（コマンド名は `settimescale`）だが NPC の歩行は止まらない。
- `setnpcspeed 0` は `Set all NPC speed to 0.000000` をログするが、legacy `NPC::update` の WANDER/PATROL が `moveSpeed` を無視した固定移動（`app/src/main/cpp/game/npc.cpp:166-185`、`npc_manager.cpp:55` から毎フレーム呼出）のため止まらない。3 秒後の比較でも npcscene `diff>10 = 4.25%`。
- これは別チケット #316（console の setai / setnpcspeed が no-op stub）として起票済み。このため裁定 25 の主判定（ログ・ホスト・定性）で受入を記録した。

## 7. 停止条件の判定

| 条件 | 結果 | 根拠 |
|---|---|---|
| 新 APK で facegen head が出ない | 該当なし | 4 件、Vajhira 行の全期待値一致（§3.1） |
| 頭部が描画されていない | 該当なし | 新 after に Khajiit の頭部（耳・口吻）と他個体頭部を目視確認、旧 before は頭部なし（§3.3） |
| 背景の不一致 | 該当なし | 4 背景パッチすべて `diff>10=0.0000%`、mean 0.0〜0.0882（§4.1） |

## 8. 未確認・残差

- 実機 `G0011K0602760BPN` での同判定（runbook で実施）。
- body 5 部位の画素回帰（位置固定手段が無いため未実施。#316 後に再検討可能）。
- 旧/新 APK の NPC 個体対応と位置固定（`setai` stub のため参考値のみ）。
- host の実データテストの個別変位値は既存の runbook 既知値の併記であり、本 A/B 実行中の再測定ではない。

## 9. 証跡ファイル

すべて `docs/evidence/288/emulator_before_after/` 配下:

- `00_env.txt`、`01_old_apk_install.txt`、`02_new_apk_install.txt`
- `05_old_tai_console.png`、`05_old_tai_log.txt`
- `10_old_before.png`（採用 before）、`11_old_drift_3s.png`、`10_old_log_excerpt.txt`、`10_old_facegen_log_count.txt`、`10_old_facegen_head_log.txt`
- `20_new_after.png`（採用 after）、`21_new_drift_3s.png`、`20_new_log_excerpt.txt`、`20_new_facegen_head_log.txt`
- `pixel_compare_reference.txt`（背景一致・bbox・参考頭部比較の数値）
