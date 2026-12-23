# ムアイク通し検体（device: emulator、2026-12-21）

- `device: emulator`（`emulator-5554`）でのみ実施。実機 `G0011K0602760BPN` は `adb devices` に表示されていたが未使用。実機受入の代替ではない。
- 状態: **停止（停止条件該当）**。ムアイクを対象にした会話が開かず、トピック一覧・INFO 条件評価・トピック選択・スクリプト実行へ到達できなかった。
- 対象: master `e249be3d7fc66ae9d394bf7994b80a8078c257de`、x86_64 debug APK（md5 `a8d6fcf92bb7487b4bfccdafd8b8d70e`）。
- `app/` は編集していない。確認は console と画面・logcat のみで行った。

## 環境（一次記録: `00_env.txt`, `00_inset.txt`）

| 項目 | 値 |
|---|---|
| serial | `emulator-5554` |
| AVD / model | `Pixel_API34` / `sdk_gphone64_x86_64` |
| Android / ABI | 14 / `x86_64` |
| `wm size` | `1920x1200`（起動時のまま。寸法変更なし） |
| `wm density` | `240` |
| `user_rotation` / `accelerometer_rotation` | `0` / `0` |
| `/sdcard/OblivionData` | 18 件 |
| アプリ `files/data` | 18 件 |
| boot / PID | `sys.boot_completed=1`、`pidof com.example.oblivion=11938` |

注: AGENTS.md の固定条件は 1280x960 / 240dpi / rotation 1 だが、今回は起動時状態（1920x1200 / 240dpi / rotation 0）を変更せず記録して実施した。

## ビルド・install（`01_build_install.txt`）

- ビルド: Windows 側で `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64 -Poblivion.rust.dir=C:/Users/hiroki.kogarumai/Oblivion_Android/rust -Poblivion.rust.offline=true --console=plain`
- 結果: `BUILD SUCCESSFUL in 14m 10s`（39 actionable tasks: 9 executed, 30 up-to-date）
- APK: `app/build/intermediates/apk/debug/app-debug.apk`（231,682,201 B、md5 `a8d6fcf92bb7487b4bfccdafd8b8d70e`、sha256 `d73b6d9b557396f7509761b63565971c90eb652dfec1828aa4bb6a918d6eb634`）
  - `app/build/outputs/apk/debug/app-debug.apk` は 2026-12-17 の古い成果物（md5 `b4b0aa51...`）だったため、既存の #288/#313 と同じく最新の `intermediates` APK を install した。
- install: `adb -s emulator-5554 install -r -t <最新 x86_64 APK>` → `Success`
- 端末側 md5: `package:/data/app/.../base.apk` = `a8d6fcf92bb7487b4bfccdafd8b8d70e`（ホストと一致）、`versionCode=1000` / `versionName=0.1.0`

## 結果

### 2. ムアイクの配置・外見

- 配置ログ（`20_logcat_maiq.txt`）:
  `Placed NPC: 0x0000AA5B 'M'aiq the Liar' at (133148.3, 6468.5, 12984.6)`
- `npcinfo 1002`（`11_npcinfo_1002.png`）: `ID: 1002` / `Name: M'aiq the Liar` / `Race: Khajiit` / `Class: Savant` / `HP: 246/246` / `Mana: 250/250` / `Stamina: 333/333` / `Position: (133148.343750, 6468.457031, 12984.554688)` / `AI State: 0` / `In Combat: No` / `Move Speed: 5.000000`
- **確認できた**: ボディメッシュ（胴・両腕・両脚・尻尾）が正面に描画される（`10_maiq_body_headless_tpose.png`）。
- **確認できなかった**: 頭部（FaceGen）が描画されない。首から上が無い状態で、腕を左右一直線に伸ばした T ポーズ（バインド姿勢）のまま。
- 待機アニメーション（手順 5）: 複数時点の撮影（`10`, `12`, `15`）で T ポーズのまま。待機アニメーションの再生は確認できなかった。

### 3. 話しかけ・トピック一覧・INFO 条件評価

- 1 回目（ムアイクが 200 ユニットより遠い位置に移動していたとき、`talk`）:
  - `openDialogueWithNearestNpc: no NPC within 200 units`
  - `openDialogueWithAnyNpc: no spawned NPC has dialogue, using 0x0018D923`
  - `Dialogue opened with NPC 0x0018D923 'Wine' (5 topics)`
  - ムアイクではなく先頭の DIAL `0x0018D923 'Wine'` が開き、画面左上に小型のダイアログ UI（既存不具合のレイアウト）が出た（`12_dialogue_fallback_wine.png`）。
- 2 回目（ムアイク近傍へ移動後、`talk`）:
  - プレイヤー `Player Pos: X=133121 Y=6472 Z=12960`
  - ムアイク `npcinfo 1002`: `Position: (133115.453125, 6468.457031, 13150.538086)`（距離 190.65 < 200、`13_talk_failed_console.png`）
  - ログ: `openDialogueWithNpc: no dialogue for NPC 0x000C47EC`
  - ダイアログは開かず、**ムアイクのトピック一覧は空（生成されない）**。`talk` を実行したコンソールには `Started dialogue with nearest NPC` と出るが、実際にはダイアログ未生成（`15_no_dialogue_after_talk.png` にダイアログ UI なし）。
- INFO 条件評価（手順 3 の後半）: 実行されなかった。実行ログなし（`21_scan.txt`: `DialogueFilterEngine_count=0`, `Evaluated_count=0`）。該当経路のコードは DIAL/INFO を全件トピック化し、ダイアログ検索キーに DIAL の FormID を使う一方、最寄り NPC からは NPC_ の FormID `0x000C47EC` を渡している（読取り確認: `app/src/main/cpp/game/dialogue.cpp:132`、`app/src/main/cpp/engine/renderer.cpp:5496`、フォールバック `renderer.cpp:5516-5523`）。
- 手順 4（トピック選択→応答→スクリプト→クエスト段階）: ムアイクのダイアログが開かないため**未実行**。スクリプト・クエスト段階の変化は確認できていない（停止条件により中止）。

### 6. AI パッケージによる移動

- 観察できた（`11_npcinfo_1002.png`, `14_maiq_moved_state1.png`, `13_talk_failed_console.png`）:
  - 01:45:04 `(133148.343750, 6468.457031, 12984.554688)`、AI State 0
  - 01:59:52 `(133120.656250, 6468.457031, 13109.728516)`、AI State 1
  - 02:00:27 `(133115.453125, 6468.457031, 13150.538086)`、AI State 1
- 01:59:52.581 → 02:00:27.018（34.437 s）の水平移動: dx `-5.203125`、dz `+40.809570`、距離 `41.14`。AI パッケージによる移動は確認できた。

## 停止条件と判定

| 項目 | 判定 | 根拠 |
|---|---|---|
| APK ビルド・install・md5 一致 | PASS | `01_build_install.txt`（md5 一致） |
| ムアイク配置・ボディ視認 | PASS | `10`, `11`, `20` |
| 頭部（FaceGen）視認 | FAIL | `10`, `15`（頭部なし） |
| 待機アニメーション | FAIL（確認できず） | `10`, `12`, `15`（T ポーズのまま） |
| ムアイクのトピック一覧 | **停止条件該当（空）** | `13`, `20`（`no dialogue for NPC 0x000C47EC`） |
| INFO 条件評価 | 未実行 | `21_scan.txt`（評価ログ 0 件） |
| トピック選択・応答・スクリプト・クエスト段階 | 未実行（停止） | ダイアログ未生成のため |
| AI パッケージ移動 | PASS | 位置変化 41.14 単位/34.437 s |
| エミュレータ安定性 | PASS | `21_scan.txt`: FATAL / Fatal signal / ANR / GL error 0x501 / E/AndroidRuntime すべて 0、PID 11938 生存 |

## 証跡ファイル

| ファイル | 内容 |
|---|---|
| `00_env.txt` | adb devices・model・Android・abi・wm size/density/rotation・OblivionData/files/data 件数・PID |
| `00_inset.txt` | `dumpsys window \| grep -i inset` 出力 |
| `01_build_install.txt` | git HEAD・build コマンド/結果・APK md5/sha256/size・端末 md5・version |
| `10_maiq_body_headless_tpose.png` | ムアイクの全身（頭部なし・T ポーズ） |
| `11_npcinfo_1002.png` | `npcinfo 1000/1001/1002`（1002 の名前・種族・クラス・HP/MP/ST・位置・AI State） |
| `12_dialogue_fallback_wine.png` | 200 ユニット外での誤フォールバック（`Wine` ダイアログ、左上小型表示） |
| `13_talk_failed_console.png` | 近傍移動後の `playerpos` / `npcinfo 1002` / `talk` 実行画面（`Started dialogue with nearest NPC` 表示） |
| `14_maiq_moved_state1.png` | 後続時刻の `npcinfo 1002`（移動後、AI State 1、nearby 0） |
| `15_no_dialogue_after_talk.png` | `talk` 後の画面（ダイアログ UI なし、ムアイクの頭部なし T ポーズ） |
| `20_logcat_maiq.txt` | logcat 抜粋（配置・DialogueManager 読込・console コマンド・openDialogue ログ） |
| `21_scan.txt` | logcat 全体の異常件数・評価ログ件数・PID/起動状態 |

## 確認できた / できなかった項目

- 確認できた: APK 最新化・install・md5 一致、`emulator-5554` 環境、ムアイクの ACHR `0xAA5B` 配置、NPC_ `0xC47EC` の `ID:1002` 生成、ボディメッシュ描画、AI パッケージによる移動、異常クラッシュなし。
- できなかった / 未確認: FaceGen 頭部の描画、待機アニメーション再生、ムアイクとの会話開始、ムアイクの DIAL/INFO トピック一覧生成、INFO 条件評価の採用/不採用理由、トピック選択・応答、スクリプト実行、クエスト段階変化。
- 実機 `G0011K0602760BPN` での受入は未実施（本ファイルは `device: emulator` の検証記録であり実機受入ではない）。

## #341（#A）FaceGen 頭部未描画の切り分け・修正（2026-12-21 追記）

- 原因は `Renderer` が `loadNpcHeadPart(assets, part.spec, coeffs, part)` と `out.spec` に別名になる引数を渡していたこと。`out = HeadPartRuntime{}` のリセットで `spec` が空になり全 head part が失敗していた。
- 修正は `d027239d`（`loadNpcHeadPart` 冒頭で `spec` をコピーしてから `out` をリセット + 別名呼び出しの回帰テスト）。
- 切り分け・修正後エミュレータ検証の詳細は `30_facegen_head_fix.md`、ログは `30_facegen_head_fix_log.txt`、after 画像は `31_after_fix_maiq_head.png` / `32_after_fix_cell10_heads.png` を参照。

## #342（#B）DIAL/INFO 検索キー・先頭 DIAL 誤フォールバック修正（2026-12-21 追記）

- `DialogueManager::resolveDialogueForNpc` が ESM の NPC/種族/派閥/クエスト条件を評価して候補 DIAL を解決。0 件なら `nullptr`、Renderer はダイアログを開かず `talk` は失敗を返す。
- 詳細・負の対照（遠距離 talk / talk 1）・陽性（M'aiq ダイアログ開閉）は `33_dialogue_query_fix.md`、ログ `33_dialogue_query_fix_log.txt`、画像 `34`〜`37` を参照。

## #343（#C）スポーン NPC の待機アニメーション T ポーズ修正（2026-12-21 追記）

- `NpcAnimationRuntime` を追加し、スポーン NPC の body/head パーツを骨格 rest・`skeletonbeast.nif` 80 ノード（human 71 ノード）で CPU スキニングし、`meshes/characters/_male/idle.kf` を `AnimController` の Idle slot 0（word `0x0000`）+ `AnimationPlayer` で再生するようにした。
- 併せて `keyframeDataToClip` の疎な回転キー（`Bip01 NonAccum` rotation 124 / translation 181）で identity を挿入していた問題と、`NiBSplineCompTransformInterpolator` 未評価（compact カーブの De Boor サンプル + `validMask`）を修正。
- 詳細は `38_idle_animation_fix.md`、ログ `38_idle_animation_fix_log.txt`、環境 `38_idle_animation_fix_env.txt`、最終 after 画像 `40_final_idle_pose_a.png` / `41_final_idle_pose_b.png`（参考: 初回ビルド `38`/`39`）を参照（待機で腕が下り、ログは `seq=Idle time=...` が 6 秒で wrap）。
- `40_final_idle_pose_a.png` の頭部描画は `#341` の `d027239d`（`loadNpcHeadPart` の spec コピー修正）で解消済みであり、`#343` の idle 修正によるものではない（`#343` は T ポーズ→待機姿勢の修正）。
- CI 赤は artifact quota 由来（`Android CI` run `51008573435` の upload 失敗）。artifact の保持期間短縮（14→1/2 日）で quota を抑えた。成功時アップロードは維持し、Release と PR smoke の依存を壊さない。

## 2026-12-23 再実行（master 97d797d4、device: emulator）

- `device: emulator`（`emulator-5554`、`wm size` 1920x1200 / density 240 / rotation 0）。実機 `G0011K0602760BPN` は未使用。
- 詳細: `42_maiq_rerun.md`、環境: `42_maiq_rerun_env.txt`、logcat: `42_maiq_rerun_log.txt`、crash: `42_maiq_rerun_crash.txt`。
- 前回失敗項目の 1 対 1:
  - 頭部未描画 → ログで FaceGen head part 適用と `parts=13` 描画を確認（新規正面画像はカメラ画角外、既存 `40_final_idle_pose_a.png` と同一実装）。
  - 会話不成立 → `resolveDialogueForNpc` matched=21 / 20 topics、`Dialogue opened`、画面にトピック一覧を確認。
  - T ポーズ → `NpcAnim` の `seq=Idle time=1.000..6.000` wrap と `maxVertexDelta=61.25..61.41`、腕が体側に下りた姿勢を確認。
- トピック選択（`selecttopic 0` / `selecttopic 5`）で応答文表示・音声解決・lip-sync を確認。
- **未確認/FAIL**: スクリプト実行・クエスト段階はトピック選択経路に未接続。`endtalk` で `UIDialogue::renderTopicList()` の SIGSEGV を新たに確認（`42_maiq_rerun_crash.txt`）。
- 証跡画像: `42_rerun_maiq_topics_idle.png`（トピック一覧・待機姿勢）、`43_rerun_maiq_topic5_response.png`（contract 応答）、`44_rerun_maiq_console_talk.png`（talk 実行 console）、`45_rerun_maiq_topic0_response.png`（topic 0 応答）。

## 2026-12-23 #340 通し検体 再実行（master 86752581、device: emulator）

- `device: emulator`（`emulator-5554`、`wm size` Override 1280x960 / density 240、activity landscape 固定のため実測 rotation 0）。実機 `G0011K0602760BPN` は未使用（実機受入の代替ではない）。
- 詳細: `48_maiq_full_run.md`、環境: `48_maiq_full_run_env.txt`、主要ログ: `48_maiq_full_run_log.txt`。APK md5 `32dd20d6d49bf83e4ac4d4fa05570315`（ホスト/端末一致、`versionCode=1000` / `versionName=0.1.0`）。一次寸法資料: `../340/wm_size.txt` / `../340/inset.txt`。
- クリーン起動: `pm clear` 後、`/sdcard/OblivionData`（18 件）を `files/data` へ復元。New Game → キャラ作成 Done/Yes → 開始メッセージ OK → HUD。
- ムアイク: `talk` で `resolveDialogueForNpc matched=21 topics=20` / `Dialogue opened ... (20 topics)`、トピック一覧表示（`48_maiq_topics.png`）。`selecttopic 5`（contract）で `no result script ... bytes=0` → `flag update INFO+0x22=1` → `quest state ... changed=0`、`Voice resolved` / `Lip-sync started` と応答表示（`48_maiq_topic5_response.png`）。
- ムアイクの 20 トピックは SCDA 0 のため result script とクエスト段階変化を持たない。同一セッションの Jauffre（`talk 145817` → `selecttopic 13`）で `run result script info=0x00020076 bytes=14` → `Quest flag update running=1` → `Quest stage changed 0->20` → `Quest journal update` / `CNAM notify` → `result script done ok=1` を確認し、`New Quest: Spies` を表示（`48_jauffre_quest_response.png`）。
- 待機アニメ: `NpcAnim` の `idle ready ... skeletonbeast bones=80 kf=idle.kf blocks=75 stop=6.000`、`seq=Idle time=1.000..6.000` wrap、`maxVertexDelta=61.2353..61.4144`（実行行 516、`seq=Idle` を含む行 517）。
- AI 移動: `npcinfo 1002` 2 回（15.152 s、11:06:49.927 → 11:07:05.079）で Position X `132997.812500 -> 133013.437500`（`+15.625`）。Y は先頭 `6468.457` の一致まで確認、右端切れで Z 以降は未確認（`48_maiq_npcinfo_positions.png`）。raw の `NpcAnim` には `npc=1002 aiState=IDLE` 125 行 / `OTHER` 124 行。
- 安定性: `endtalk`（M'aiq / Jauffre）後も PID `14965` 生存、`logcat -b crash` 0 行、Fatal/SIGSEGV/FATAL EXCEPTION 0。実機受入は未実施。
