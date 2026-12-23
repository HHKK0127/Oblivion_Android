# #340 ムアイク通し検体 再実行（device: emulator、2026-12-23）

- `device: emulator`（`emulator-5554` / `Pixel_API34` / `sdk_gphone64_x86_64` / Android 14 / `x86_64`）。実機 `G0011K0602760BPN` は `adb devices` に表示されたが未使用（実機受入の代替ではない）。
- 対象: master `86752581`（コードは #354 最終修正 `e5371249` と同一。以降は docs/todo のみ）。APK は `app/build/intermediates/apk/debug/app-debug.apk`、md5 `32dd20d6d49bf83e4ac4d4fa05570315`、端末側 `base.apk` md5 一致、`versionCode=1000` / `versionName=0.1.0`。コード差分がないため再ビルドなし（`dumpsys` の `lastUpdateTime` は `2026-12-23 08:04:19`、`47_dialogue_topic_result.md` の `08:04:23` とは 4 秒差だが APK md5 は同一）。
- 画面: `wm size` Override `1280x960` / `240dpi`（物理 `1920x1200`）。activity は `screenOrientation=landscape` のため、起動前に `user_rotation=1` を設定しても実行中の実測は `user_rotation=0` / `mCurrentRotation=ROTATION_0`。控除は `nonDecorFrame=[0,0][1280,870]`（bottom nav bar 90）。一次資料: `docs/evidence/340/wm_size.txt` / `docs/evidence/340/inset.txt`。
- データ: `/sdcard/OblivionData` 18 件、アプリ `files/data` 18 件。クリーン起動のため `pm clear` 後、`/sdcard/OblivionData` の 18 件を `files/data` へ復元した（所有者 `u0_a192`、`app_data_file`。復元後の再確認を `48_maiq_full_run_env.txt` 末尾に追記）。一次記録: `48_maiq_full_run_env.txt`。
- 一次ログ: `48_maiq_full_run_log.txt`（生 logcat 76,739,126 B から主要行を抽出、CRLF→LF）。

## 手順

1. `am start` → タイトル → `New` → キャラ作成 `Done` → 確認 `Yes` → 開始メッセージ `OK` → HUD。
2. debug console で `moverel 131100 10937`、続けて `moverel -250 0` / `moverel 0 -300` / `moverel 180 170`。
3. `npcinfo 1002` を 11:06:49.927 と 11:07:05.079 の 2 回実行（間隔 15.152 s）。
4. `talk` → トピック一覧 → `selecttopic 5`（`contract`）→ 応答 → `endtalk`。
5. 同一セッションで `talk 145817`（Jauffre、52 topics）→ `selecttopic 13` → 応答 → `endtalk`。

## 結果

- **ムアイク配置・視認**: `Placed NPC: 0x0000AA5B 'M'aiq the Liar' at (133148.3, 6468.5, 12984.6)`。`npcinfo 1002` は `ID: 1002 Name: M'aiq the Liar Race: Khajiit Class: Savant HP: 246/246 Mana: 250/250 Stamina: 333/333`。画面に Khajiit の胴・腕・脚・尻尾を確認（`48_maiq_visible.png` / `48_maiq_idle_back.png`）。頭部は debug overlay と画角の重なりで見えにくいが、FaceGen head part `slot=1,3,4,5,6,7,8` の適用ログ（`applied_verts` / `changed_verts` / `max_delta`）を確認。
- **トピック一覧・INFO 条件評価**: `resolveDialogueForNpc: NPC 0x000C47EC 'M'aiq the Liar' matched=21 topics=20 greeting=M'aiq knows much, tells some. M'aiq knows many things others do not.` → `Dialogue opened with NPC 0x000C47EC 'M'aiq the Liar' (20 topics)`。トピック一覧を画面に確認（`48_maiq_topics.png`）。
- **トピック選択・応答**: `selecttopic 5` で `DialogueTopicResult: no result script info=0x0002798A bit3=0 bytes=0` → `flag update info=0x0002798A INFO+0x22=1` → `quest state quest=0x000253BF running=0 completed=0 stage=0->0 changed=0` → `done info=0x0002798A script=0/0 flag=1 stage=0->0 journal_step=1`。`Voice resolved for topic 'contract': sound\voice\oblivion.esm\imperial\f\dark08whodunit_contract_0002798a_1.mp3` と `Lip-sync started for topic 'contract' (0 frames, 9976 bytes)` を確認し、応答文を画面に表示（`48_maiq_topic5_response.png`）。
- **result script 実行・クエスト段階（同一セッションの Jauffre）**: ムアイクの 20 トピックは `SCDA bytes=0`（この実行でも `no result script ... bytes=0`）で result script と段階変更を持たない。同一 APK・同一プロセスで `talk 145817` → `resolveDialogueForNpc: NPC 0x00023999 'Jauffre' matched=53 topics=52` / `Dialogue opened ... (52 topics)` → `selecttopic 13` を実行し、`run result script info=0x00020076 bytes=14` → `Quest flag update: quest=0x0001E729 running=1 completed=0` → `Quest stage changed: quest=0x0001E729 from=0 to=20` → `Quest journal update: quest=0x0001E729 stage=20 block=3 type=0 ...` → `CNAM notify: quest=0x0001E729 stage=20 ...` → `result script done info=0x00020076 ok=1` → `flag update info=0x00020076 INFO+0x22=1` → `quest state quest=0x0001E729 running=1 completed=0 stage=0->20 changed=1` を確認。`New Quest: Spies` バナーと応答文を画面に確認（`48_jauffre_quest_response.png`）。`Voice resolved` / `Lip-sync started`（`MQ07SpiesResponse`）も継続。
- **待機アニメーション**: `NpcAnim: npc=1002 idle ready model=meshes/characters/_male/skeletonbeast.nif skeleton=skeletonbeast bones=80 kf=meshes/characters/_male/idle.kf bytes=25817 seq=Idle blocks=75 stop=6.000 word=0x0000 slot=0 seqIndex=0`。`seq=Idle time=1.000..6.000` が `1.000` へ wrap し、`maxVertexDelta` は実行行 516 行で `61.2353..61.4144`。生ログ中の `npc=1002` かつ `seq=Idle` を含む行は 517（`time=` の実行行は 516、`idle ready` 行を含む）。腕が体側に下りた待機姿勢を画面で確認（`48_maiq_idle_back.png`）。
- **AI パッケージ移動**: `npcinfo 1002` の 2 サンプル（コマンド時刻 11:06:49.927 → 11:07:05.079、15.152 s）で `Position: (132997.812500, 6468.457...` → `Position: (133013.437500, 6468.457...`。X が `+15.625` 移動、Y は右端で切れる前の表示 `6468.457` が一致（桁以降は未確認）。1280 幅では行の右端が切れ、Z / AI State / In Combat / Move Speed の表示は今回のスクリーンショットで未確認。raw の `NpcAnim` には `npc=1002 aiState=IDLE` 125 行 / `aiState=OTHER` 124 行がある。画面: `48_maiq_npcinfo_positions.png`。
- **安定性**: `endtalk`（M'aiq 11:13:21.361 / Jauffre 11:15:04.854）後も `pidof com.example.oblivion` = `14965` 生存。`logcat -b crash -d` 0 行、最終 logcat の `Fatal signal` / `SIGSEGV` / `FATAL EXCEPTION` 0 件。

## 判定

| 項目 | 判定 | 根拠 |
|---|---|---|
| APK 識別・md5 一致 | PASS | ホスト/端末 md5 `32dd20d6d49bf83e4ac4d4fa05570315`（`48_maiq_full_run_env.txt`） |
| 画面 1280x960 / 240dpi | PASS（rotation は実測 0） | `wm size` Override `1280x960` / `240dpi`、activity の landscape 固定で実測 `ROTATION_0`（`docs/evidence/340/wm_size.txt`） |
| OblivionData / files/data 18 件 | PASS | `sdcard_OblivionData=18` / `app_files_data=18`（`48_maiq_full_run_env.txt`） |
| ムアイク配置・視認 | PASS | `Placed NPC: 0x0000AA5B`、`npcinfo 1002`、`48_maiq_visible.png` / `48_maiq_idle_back.png` |
| DIAL/INFO トピック一覧・INFO 条件評価 | PASS | `matched=21 topics=20`、`Dialogue opened ... (20 topics)`、`48_maiq_topics.png` |
| トピック選択・応答 | PASS | `selecttopic 5` の `DialogueTopicResult` / `Voice resolved` / `Lip-sync started`、`48_maiq_topic5_response.png` |
| result script 実行・クエスト段階 | PASS（同一 run の Jauffre） | ムアイクは SCDA 0 のため未発生。Jauffre topic 13 で `run result script` → `Quest flag/stage 0->20` → `journal/CNAM` |
| 待機アニメーション | PASS | `idle.kf` `seq=Idle` 6 秒 wrap、`maxVertexDelta=61.2353..61.4144`（実行行 516、`seq=Idle` を含む行 517） |
| AI パッケージ移動（10 秒以上観察） | PASS（X 方向） | `Position X 132997.812500 -> 133013.437500`、15.152 s で `+15.625`。Z 以降は 1280 幅で右端切れ |
| エミュレータ安定性 | PASS | `pidof=14965`、`logcat -b crash` 0 行、Fatal/SIGSEGV 0 |
| 実機受入 | 未実施 | `device: emulator` のみ。`G0011K0602760BPN` は未使用 |

## 証跡ファイル

| ファイル | 内容 |
|---|---|
| `48_maiq_full_run.md` | 本ファイル |
| `48_maiq_full_run_env.txt` | 端末・APK md5・wm size/density/rotation・件数・PID/crash |
| `48_maiq_full_run_log.txt` | 主要 logcat 行（10:54:17〜11:15:04、CRLF→LF） |
| `48_hud_1280x960.png` | New Game 後の HUD（1280x960） |
| `48_maiq_visible.png` | ムアイクの胴体・尻尾（側面〜背面） |
| `48_maiq_topics.png` | ムアイクのトピック一覧 |
| `48_maiq_topic5_response.png` | topic 5 `contract` 選択後の応答表示 |
| `48_maiq_npcinfo_positions.png` | `npcinfo 1002` 2 回（位置変化）の console 出力 |
| `48_maiq_idle_back.png` | 待機姿勢（腕下ろし） |
| `48_jauffre_quest_response.png` | Jauffre topic 13 後の `New Quest: Spies` 表示 |
| `docs/evidence/340/wm_size.txt` | `wm size` / density / rotation / display init |
| `docs/evidence/340/inset.txt` | `dumpsys window \| grep -i inset` |

## 未確認

- 実機 `G0011K0602760BPN` での受入は未実施（ `device: emulator` のみ）。
- 1280x960 の console 出力は右端が切れるため、AI 移動の Z 成分と画面の AI State / In Combat / Move Speed の全文字は今回の生スクリーンショットでは未確認（X と Y の先頭 `6468.457` は確認。raw の `NpcAnim` には aiState IDLE/OTHER のログがある）。
- `user_rotation=1` を起動前に設定したが、実行中の実測は `user_rotation=0`（activity の landscape 固定）。実効の画面寸法は `1280x960` / `240dpi` / `ROTATION_0`。
- emulator の検証 run は 1 回（`pm clear` から 3 run の実機条件は未実施）。
