# ムアイク通し検体 再実行（device: emulator、2026-12-23）

- `device: emulator`（`emulator-5554` / `Pixel_API34` / x86_64 / `wm size` 1920x1200 / density 240 / rotation 0）。実機 `G0011K0602760BPN` は `adb devices` に表示されていたが未使用（実機受入の代替ではない）。
- 対象: master `97d797d4fbc27f34120f6be4f381c60506333a49`（#341 / #342 / #343 すべて included）。
- APK: `app/build/intermediates/apk/debug/app-debug.apk`（md5 `d52e7effb7f532590280c2dc6a6ba133`、141,923,345 B、sha256 `c6f798e73aa36963c3443230c499258a380cac5e336e5992ce8f4c6618a2a159`）。install 成功・端末側 `base.apk` md5 一致（`42_maiq_rerun_env.txt`）。
- 環境・ビルド・install の一次記録: `42_maiq_rerun_env.txt`。キー logcat: `42_maiq_rerun_log.txt`。crash stack: `42_maiq_rerun_crash.txt`。

## 前回（2026-12-21）停止項目との 1 対 1 対応

| 前回の失敗項目 | 今回の結果 | 根拠 |
|---|---|---|
| 頭部（FaceGen）が描画されない | 解消（ログ確認） | `facegen head part: slot=1..8 mesh=... applied_verts=...`、`NPC 1002 idle animation runtime attached parts=13`、`renderNpcMeshes: candidates=163 drawn=1 parts=13`。新規正面スクショはカメラ近接で頭部が画角外のため、見た目の頭部は既存 `40_final_idle_pose_a.png` と同じ実装。 |
| 会話が開かない（`openDialogueWithNpc: no dialogue for NPC 0x000C47EC`） | 解消 | `resolveDialogueForNpc: NPC 0x000C47EC 'M'aiq the Liar' matched=21 topics=20 greeting=M'aiq knows much, tells some. M'aiq knows many things others do not.` / `Dialogue opened with NPC 0x000C47EC 'M'aiq the Liar' (20 topics)`。画面にトピック一覧を表示（`42_rerun_maiq_topics_idle.png`、`44_rerun_maiq_console_talk.png`）。 |
| 待機アニメーションがない（T ポーズのまま） | 解消 | `NpcAnim: npc=1002 idle ready ... kf=meshes/characters/_male/idle.kf ... seq=Idle blocks=75 stop=6.000 word=0x0000 slot=0`、周期ログ `seq=Idle time=1.000..6.000` が複数回 wrap、`maxVertexDelta=61.25..61.41`。画面でも腕が体側に下りている（`42_rerun_maiq_topics_idle.png` は頭部が画角外だが腕下ろし姿勢を確認）。 |

## トピック一覧・INFO 条件評価・トピック選択と応答

- トピック一覧: `Dialogue opened ... (20 topics)`、画面左上のダイアログ UI に `About the Thieves Guild` / `So we all work alone?` / `Test Say Once` / `Test Random Percent` / `Test Disposition` / `Contract` などを表示（`42_rerun_maiq_topics_idle.png`）。
- INFO 条件評価: `matchNpcDialogueCandidates` の結果として `matched=21 topics=20` を確認。ただし per-INFO の採用/不採用ログは現状出力されない。
- トピック選択と応答:
  - `selecttopic 0`: `Voice resolved for topic 'TGAboutThievesGuild': sound\voice\oblivion.esm\high elf\f\tginfo_tgaboutthievesguild_00017c60_1.mp3`、`Lip-sync started for topic 'TGAboutThievesGuild'`、画面に応答文 `What do you want to know?` を表示（`45_rerun_maiq_topic0_response.png`）。
  - `selecttopic 5`: `Voice resolved for topic 'contract': sound\voice\oblivion.esm\imperial\f\dark08whodunit_contract_0002798a_1.mp3`、`Lip-sync started for topic 'contract'`、画面に応答文を表示（`43_rerun_maiq_topic5_response.png`）。
- スクリプト実行・クエスト段階: **未確認（現行経路に接続なし）**。`UIDialogue::selectTopic` は `Dialogue::selectTopic` と `onTopicSelected`（音声・字幕・lip-sync）だけを呼び、renderer の `onTopicSelected` も音声/lip-sync のみ。`ScriptManager` / `QuestFlowController` の実行・段階更新は呼ばれていない。今回のログにもスクリプト実行・quest stage 変化は出ていない。

## 新たに確認した不具合（停止条件）

- `endtalk` 実行直後、`Dialogue ended with M'aiq the Liar` の後で SIGSEGV:
  - `Fatal signal 11 (SIGSEGV), code 1 (SEGV_MAPERR), fault addr 0x38 in tid ... (GLThread)`
  - `#00 ... libnative-lib.so (UIDialogue::renderTopicList()+919)`
  - `#01 ... libnative-lib.so (UIDialogue::render()+184)`
  - 詳細: `42_maiq_rerun_crash.txt`。
- この crash 後、エミュレータ再起動を試みたが、ANR/`user request after error` で再起動が安定せず、追加スクリーンショットは取得できなかった。

## 判定（停止条件つき）

| 項目 | 判定 | 根拠 |
|---|---|---|
| 頭部（FaceGen）描画 | PASS（ログ・頭部パーツ適用確認。新規画像は画角外） | `42_maiq_rerun_log.txt` |
| 会話開始・トピック一覧 | PASS（20 topics / 画面表示） | `42_maiq_rerun_log.txt`, `42_rerun_maiq_topics_idle.png` |
| INFO 条件評価 | PASS（結果 matched=21） | `42_maiq_rerun_log.txt` |
| トピック選択・応答 | PASS（topic 0 / 5 の応答・音声・lip） | `42_maiq_rerun_log.txt`, `43_rerun_maiq_topic5_response.png` |
| スクリプト実行・クエスト段階 | FAIL（未接続・未実行） | `ui_dialogue.cpp` / `renderer.cpp` の選択経路 |
| 待機アニメーション（T ポーズ解消） | PASS（Idle 6 秒 wrap・頂点変化） | `42_maiq_rerun_log.txt`, `42_rerun_maiq_topics_idle.png` |
| エミュレータ安定性 | FAIL（`endtalk` で `renderTopicList` SIGSEGV） | `42_maiq_rerun_crash.txt` |
| 実機受入 | 未実施（device: emulator のみ） | 本ファイル冒頭 |
