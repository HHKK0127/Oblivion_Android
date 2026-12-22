# #342（#B）DIAL/INFO 検索キー不一致と先頭 DIAL 誤フォールバックの修正（device: emulator、2026-12-21）

- 環境: `emulator-5554`（`Pixel_API34` / x86_64 / `wm size` 1920x1200 / density 240 / rotation 0）。実機 `G0011K0602760BPN` は未使用（実機受入の代替ではない）。
- 修正ブランチ `342-dialogue`（#341 の `341-facegen-head` 上に作成）、commit `31bd8334`。
- APK: `app/build/intermediates/apk/debug/app-debug.apk`（md5 `8ddd83dff4023616f3fe6956f84aba55`、141,894,220 B、sha256 `32687aab95295ce9bcb905bdfd558e449605dc88009fe9d3055dee850f602544`）。
  - ビルド: `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64 -Poblivion.rust.dir=C:/Users/hiroki.kogarumai/Oblivion_Android/rust -Poblivion.rust.offline=true --console=plain` → `BUILD SUCCESSFUL in 1m 26s`（39 actionable tasks: 6 executed, 33 up-to-date）。
  - install: `adb -s emulator-5554 install -r -t <app-debug.apk>` → `Success`、端末側 `base.apk` md5 一致（`33_dialogue_query_fix_env.txt`）。

## 原因（#340 実測の再確認）

- `DialogueManager::loadDialoguesFromESM()`（`game/dialogue.cpp:132`）は DIAL の FormID をキーに `dialogues[npcId]` を作成していた。
- `Renderer::openDialogueWithNpc(npcFormID)`（`renderer.cpp:5377`）は最寄り NPC の NPC_ FormID（M'aiq `0x000C47EC`）で `getDialogue()` を引き、失敗して `openDialogueWithNpc: no dialogue for NPC 0x000C47EC` になっていた。
- `openDialogueWithNearestNpc()` の範囲外分岐と `openDialogueWithAnyNpc()` の末尾が、`getFirstDialogueFormID()` で先頭 DIAL（`0x0018D923 'Wine'`）を開いていた（`docs/evidence/maiq/12_dialogue_fallback_wine.png`）。
- `GameConsole::cmdTalk` はコールバックの成否を見ず常に `Started dialogue with nearest NPC` を表示していた。

## 修正（commit `31bd8334`）

- `dialogue/dialogue_ai_canon.{h,cpp}`:
  - `NpcDialogueQueryContext` / `NpcDialogueConditionRuntime` を追加。`game::evaluate_list` を再利用し、4 カテゴリの条件関数を評価する。
    - NPC: `GetIsID` (72)
    - 種族: `GetIsRace` (69) / `GetPCIsRace` (130)
    - 派閥: `GetInFaction` (71) / `GetFactionRank` (73) / `GetPCInFaction` (132)
    - クエスト: `GetStage` (58) / `GetStageDone` (59) / `GetQuestRunning` (56)
  - 上記以外の条件関数は unsupported → `evaluate_list` の skip で保守的に不成立。
  - `matchNpcDialogueCandidates`: DIAL type 0（Topic）のみを走査し、少なくとも 1 つの INFO 条件リストが通る DIAL を候補にする。0 件なら空結果。
- `game/dialogue.{h,cpp}`:
  - `DialogueManager::resolveDialogueForNpc(npcFormID, npcName)` を追加。ESM の NPCData から `raceID` / 全 SNAM factions（formID+rank）を取り、`QuestFlowController` の `isQuestRunning` / `getCurrentStage` / `getStageManager()->isStageDone` を条件評価へ渡す。
  - 一致した DIAL の INFO から、GREETING (`0x000000C8`) があれば `greeting` に応答文を設定、それ以外は DIAL 名を topic として `Dialogue` を構築。**一致 0 件なら `nullptr`**。
- `engine/renderer.cpp`（触った関数: `loadDialoguesFromESM` / `openDialogueWithNpc` / `openDialogueWithNearestNpc` / `openDialogueWithAnyNpc` / `initDeferredConsoleRefsAndDebugTools`）:
  - `loadDialoguesFromESM`: `dialogueManager->setQuestFlowController(questFlowController.get())`。
  - `openDialogueWithNpc`: `resolveDialogueForNpc` を使い、0 件なら警告ログを出して `false`。
  - `openDialogueWithNearestNpc`: 200 ユニット内に NPC が居ない場合は `false`（`openDialogueWithAnyNpc` へフォールバックしない）。
  - `openDialogueWithAnyNpc`: 各 spawn NPC に `openDialogueWithNpc` を試し、全滅なら `false`（先頭 DIAL を開かない）。
- `ui/game_console.{h,cpp}`:
  - `startDialogueWith` / `startDialogueWithNearest` の型を `std::function<bool(...)>` に変更。
  - `cmdTalk`: 成功時のみ従来の `Started dialogue...`、失敗時は `Failed to start dialogue: no matching dialogue for nearest NPC` / `Failed to start dialogue with NPC <id>` を出力。

## 検証

### ホスト

- `python3 scripts/precheck.py` → `precheck: OK`（WARN: 共用ファイル `renderer.cpp` の関数宣言をコミット本文に記載して解消）。
- host runner（変更 TU を再コンパイルした既存 harness objects で再リンク、`OBLIVION_DATA_DIR` 実データ）:
  - `DialogueAiTests: 15 passed, 0 failed`（`--- SUITE RESULT: DialogueAiTests PASSED ---`）。
  - 追加テスト `npc_dialogue_candidate_query`: NPC / 種族 / 派閥 / クエストの各一致、非一致、unsupported skip、**一致 0 件で `matched()==false`・`matches.empty()` の陰性対照**を確認。
  - 同ログで `SurfaceRebuildTests` は既存の `deferred max frame <= 7.0ms` タイミングフレークで FAIL（#341 の証跡 `30_facegen_head_fix.md` に単体再現記録）。ALL GREEN とは書かない。
  - 抜粋: `33_dialogue_query_fix_host.txt`。

### エミュレータ（`device: emulator`）

- 起動〜`talk` 遠距離（プレイヤー `X=2048 Y=3144 Z=2048`、200 ユニット内 NPC なし）:
  - log: `openDialogueWithNearestNpc: no NPC within 200 units`
  - console: `Failed to start dialogue: no matching dialogue for nearest NPC`
  - ダイアログなし、`openDialogueWithAnyNpc` / `Dialogue opened` ログなし（旧 `Wine 0x18D923` フォールバック削除の陰性対照）。画像 `34_after_fix_talk_far_no_dialog.png`。
- 明示 ID `talk 1`（NPC 不在の 0 件ケース）:
  - log: `openDialogueWithNpc: no dialogue for NPC 0x00000001`
  - console: `Failed to start dialogue with NPC 1`、ダイアログなし。画像 `35_after_fix_talk_console.png` / `37_after_fix_talk_unknown_no_dialog.png`。
- `moverel 131100 10937` で M'aiq 近傍（`playerpos`: `X=133148 Y=6472 Z=12985`）→ `talk`:
  - log: `resolveDialogueForNpc: NPC 0x000C47EC 'M'aiq the Liar' matched=21 topics=20 greeting=M'aiq knows much, tells some. M'aiq knows many things others do not.`
  - log: `Dialogue opened with NPC 0x000C47EC 'M'aiq the Liar' (20 topics)`
  - console: `Started dialogue with nearest NPC`
  - 画像 `36_after_fix_maiq_dialog.png`: ダイアログ UI が開き、greeting に M'aiq の固有応答、topic 一覧が表示される。
- 証跡ログ: `33_dialogue_query_fix_log.txt`、環境: `33_dialogue_query_fix_env.txt`。

## 未確認・範囲外（正直な記録）

- 候補抽出は DIAL/INFO の条件リスト評価（v1015 §2.1/§2.2）を対象とし、`0x52F010` のクエストグループ実行中ゲート（`TESQuest+0x3c bit0`、§4.1）および TCLF/前情報一致フィルタは本 query では未実装。
  - そのため、条件リストが空の INFO を持つ type 0 DIAL は v1015 §2.2 の「空リストは true」に従い候補に含まれ、M'aiq の候補 21 件（20 topics）には無関係なクエストトピックが含まれる。クエストグループ実行中ゲートを入れるには QuestFlowController の初期 running 状態（Start Game Enabled クエストの起動）を含む別途の裁定・修正が必要。
- 実機 `G0011K0602760BPN` での受入は未実施。
- `docs/evidence/maiq/` の既存 #340 停止条件（トピック一覧が空）は、本修正後エミュレータではダイアログ生成まで到達することを確認したが、#340 の全停止条件の再判定（トピック選択・INFO 条件評価・スクリプト実行）は本タスクの範囲外。
