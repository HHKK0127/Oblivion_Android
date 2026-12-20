# LT-1 v1022 クエスト段階遷移・ジャーナル・SCRI/ICON 実装 証跡

正典: `tmp/re/v1022_quest_journal.md` / `tmp/re/v1022_quest_journal.tsv`

## 実装

- `app/src/main/cpp/quest/quest_record.h` / `quest_record.cpp`
  - `QuestRecord::scriptFormID`（QUST SCRI 4B）を追加し、`QuestRecordParser::parse` で読む。
  - `QuestStageBlock::hasCnam`（CNAM 有無）と record-wide QSDT 序数（`scriptIndex`、前はステージ毎に 0 リセット）を v1022 §1 に合わせた。
  - `QuestRecord::findJournalText(qsdtOrdinal)` が 0x52AF40 相当（record-wide QSDT 序数 → CNAM 本文）を返す。
- `app/src/main/cpp/assets/esm_reader.cpp`
  - `decodeQuest` の `scriptFormID` を `QuestRecordParser` の結果と一致させた。
- `app/src/main/cpp/quest/quest_stage_manager.h` / `.cpp`
  - `SetStage` 0x529AC0: stage byte 一致 entry 走査、running bit0 / completed bit1 / bit3 re-resolve ゲート、GetStage byte 単調最大、0x529B30 GetStageDone = entry+1（CTDA 失敗でも 1）。
  - `0x52B080` → `0x52ADF0`: block+0x64 日付の二重確定防止、block CTDA を `game::evaluate_list`（0x56A950→0x56A510/0x56AC50/0x56A3B0）で評価、通過時のみ日付・QSDT bit0 CompleteQuest・CNAM 通知・SCHR/SCDA スクリプト実行。
  - `0x56A950` 用ランタイムで 46 GetDead / 47 GetItemCount / 56 GetQuestRunning / 58 GetStage / 59 GetStageDone / 74 GetGlobalValue / 79 GetQuestVariable を接続。
  - per-frame 自動段階前進（旧 app 独自）を廃止（v1022 §5）。
- `app/src/main/cpp/quest/quest_flow_controller.h` / `.cpp`
  - running/completed flags と journal 履歴（player+0x5ec 相当）、選択中クエスト（player+0x5f4 相当、0x660450）、通知 callback（0x6697A0 の UIQuestNew/Update/Complete 分類）。
  - 0x52AF40 本文・0x52A8A0 一覧抽出（selectedQuest フィルタ、selectedQuest=0 の completed bit1 フィルタと quest 重複除去、日付/CNAM 必須）を実装。
  - `QuestJournalEntry` に quest 名・本文・日付文字列・`iconPath`（quest+0x28）・`Icons\` 前置パス・更新種別を持たせた。
  - QSDT bit0 の CTDA 通過後だけ完了（旧: 段階 index 到達だけで完了判定）、StartQuest は running bit0 のみ（初期段階自動 setStage を廃止）。
  - SCRI `scriptFormID` を ScriptManager へ解決し、running ゲート付きで起動（0x529860/0x529AA0 接続）。
  - `activateQuest` の QuestManager 連番 ID 未使用（v1022 §5 の既知差）を保存して complete/fail/stop へ渡すよう修正。
- `app/src/main/cpp/script/script_manager.h` / `.cpp`
  - SCPT/QUST スクリプトを running quest のみ実行（`isQuestRunning` 判定）、quest スクリプト変数取得（GetQuestVariable 79 用）を追加。VM 本体（native_scda_* / script_vm_*）は未変更。
- `app/src/main/cpp/script/script_functions.cpp`
  - `GetStageDone` / `IsQuestStageDone` を entry+1 の完全一致（`isStageDone`）に修正。
- `app/src/main/cpp/ui/ui_quest_log.h` / `.cpp`
  - `QuestFlowController` の journal 一覧（0x52A8A0）を表示する経路を追加（旧 QuestManager 経路は未設定時フォールバック）。本文・日付・ICON パスを詳細に表示。
- `app/src/main/cpp/engine/renderer.h` / `.cpp`
  - 触った関数: `applyDeferredUiLayoutResize`, `initDeferredConsoleRefsAndDebugTools`, `initDeferredAudioScriptPhysics`, `initDeferredMapAndInventoryUi`, `loadQuestsFromESM`, `render`, `cleanup`, `anyMenuOpen`, `handleBackKey`。
  - ESM SCPT を ScriptManager へロード（deferred 順序の両方向をカバー）、`UIQuestLog` を UISystem に登録し `openmenu journal|quests|questlog` で開閉、`UIToast` に 10 秒通知を表示、journal 更新で一覧を refresh。
- `scripts/syntax_check_ui.sh`
  - device-only TU に `ui/ui_quest_log.cpp` / `ui/ui_toast.cpp` を追加。

## 既存テストの正典合わせ（記録）

- `ScriptFunctions: Quest flow` / `SetStage/GetStage`: StartQuest は stage を設定しない、SetStage は一致 entry で常に al=1（重複も成功、未一致は 0）。
- `QuestStageManager: entry+1 resolve gate`: 旧 run-once 期待を 0x52B080 の entry+1 ゲートに置換。
- `QuestStageManager does not auto-advance stages`: 旧 `evaluateStageConditions` テストを per-frame 自動前進なしの確認に置換。
- `NativeBridge: command forwarded`: bridge が selector 参照を先頭に足す挙動に合わせ SetStage の token を stage 1 個に修正し、stage 到達も確認。
- `sameQuestRecord` に `scriptFormID` / `hasCnam` を追加。

## 新規ホストテスト

- `QuestJournal: SCRI/ICON/CNAM/record-wide ordinal`
- `QuestJournal: SetStage/GetStage/GetStageDone + block CTDA`
- `QuestJournal: 0x52AF40/0x52A8A0 journal list + notification + ICON`
- `QuestJournal: block without CNAM`
- `QuestJournal: bit3 re-resolve gate`
- `QuestJournal: block script after CTDA`
- `QuestJournal: SCRI quest script running gate`
- `QUST SCRI/CNAM/QSDT ordinal mapping (255/2338/2978)`（実 ESM: `QuestRecord.scriptFormID` 255、ICON 283、CNAM block 2338、QSDT 2978、SE46 `0x00081F5B` / `Quests\iconSEMisc.dds`）

## 検証

```text
$ OBLIVION_HOST_JOBS=16 OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_RUST_SKIP_BUILD=1 \
  OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
  OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh
EXIT=0
61 suites PASSED, 0 FAILED, 0 INCONCLUSIVE
ScriptVMTests: Total 139 | Pass 139 | Fail 0
EsmLayoutTests: Total 396 | Pass 396 | Fail 0
EsmBehaviorTests: Total 34 | Pass 34 | Fail 0
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
（全文: docs/evidence/lt1-quest/host_tests.log）

$ OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust bash scripts/syntax_check_ui.sh
syntax_check_ui: OK (8 device-only TU(s))

$ python3 scripts/precheck.py <変更ファイル>
precheck: OK

$ git diff --check
(exit 0)
```

## 陰性対照 2 種

いずれも一時的なソース改変 → `run_host_tests.sh` が生成した `compile_one.sh` で該当 TU を再コンパイルし、同じオブジェクト群・リンク条件で全スイートを実行 → ソース復元。

1. 遷移飛ばし: `quest_stage_manager.cpp` の `resolveStageEntry(questFormID, *entry);` をコメントアウト。
   - `ScriptVMTests Total: 139 | Pass: 132 | Fail: 7`、`EXIT=1`、`HOST RUNNER: FAILED (1 suite(s) failed, 0 suite(s) inconclusive)`。
   - 落ちたテスト: `ScriptFunctions: Quest flow` / `QuestStageManager: entry+1 resolve gate` / `QuestJournal: SetStage/GetStage/GetStageDone + block CTDA` / `QuestJournal: 0x52AF40/0x52A8A0 journal list + notification + ICON` / `QuestJournal: block without CNAM` / `QuestJournal: bit3 re-resolve gate` / `QuestJournal: block script after CTDA`。
   - ログ: `docs/evidence/lt1-quest/negative_control_transition_skip.log`
2. SCRI 未実行: `quest_flow_controller.cpp::tryStartQuestScript` の先頭で `return;`（スクリプト起動を無効化）。
   - `ScriptVMTests Total: 139 | Pass: 138 | Fail: 1`、`EXIT=1`、`HOST RUNNER: FAILED (1 suite(s) failed, 0 suite(s) inconclusive)`。
   - 落ちたテスト: `QuestJournal: SCRI quest script running gate` のみ。
   - ログ: `docs/evidence/lt1-quest/negative_control_scri_not_run.log`

復元後、上記全ホストテストを再実行して ALL GREEN（`docs/evidence/lt1-quest/host_tests.log`）。

## UI 変更の見える進捗（見えない宣言と代替証跡）
- **画面差分は「見えない」**: 実機 `G0011K0602760BPN` は受入未実施、`emulator-5554` は再作業時点の
  `adb devices` に `device` として表示されたが、本ブランチでの APK ビルド・install・データ復元・
  画面撮影・logcat 取得は行っていない。したがって UI の before/after スクリーンショットと画素差分は
  未取得（未確認）。
- **代替証跡**:
  - `docs/evidence/lt1-quest/ui_visible_alternatives.md` / `.log`: UIQuestLog と UIToast に渡る
    表示データ（quest 名・CNAM 本文・日付文字列・`iconPath` / `Icons\` 前置パス・通知種別）を
    検証するホストテスト `QuestJournal: 0x52AF40/0x52A8A0 journal list + notification + ICON` の
    PASS 出力、および `ui_quest_log.cpp` / `ui_toast.cpp` の `syntax_check_ui` 通過を記録。
  - `docs/evidence/lt1-quest/acceptance_runbook.md`: 実機・エミュレータの APK/データ配置、
    `pm clear` 3 run、固定解像度/rotation、`wm size`/inset 一次資料、operations、
    期待 logcat 行、before/after 撮影観点（一覧・詳細・日付・ICON パス・UIToast 通知）を定義。
  - 表示結線（`app/src/main/cpp/ui/ui_quest_log.cpp:339-429`, `renderer.cpp:3147-3177`）:
    list = `e.questName` / `e.dateText` / `"In Progress"` or `"Completed"`、
    detail = `e.questName` / `e.dateText` / `e.iconFullPath` / `e.logText`（32 文字折返し）、
    notification = `UIToast` に `New Quest:` / `Quest Updated:` / `Quest Completed:` + quest 名（10 秒）。
- **既存テストの弱体化なし**: 新規テスト 1 本の追加は不要と判断（既存の QuestJournal テストが
  UI に渡る全フィールドを検証済み）。既存テストのアサーションは緩めていない。

## 未確認・残課題
- 実機・エミュレータ未実施（実機 `G0011K0602760BPN` 未接続/不在、`emulator-5554` は再作業時点で `adb devices` に `device` 表示があったが受入操作は未実施。NDK ビルド・UI 画面・通知表示の実機確認なし）。
- v1022 の日付表示形式 `%d%s of %s, 3E%d` は実装したが、暦テーブル（月長・開始日）は正典に数値記載がなく、app 既存時計 `dayCount+1` と 30 日/360 日換算・固定 3E427 の近似。実データとの暦一致は未確認。
- 0x52AF40 は QUST バイト列の再シークではなく、パース済み `QuestRecord` から record-wide QSDT ordinal で CNAM を引く（照合結果は同一、生バイト再走査はしない）。
- `quest_added.xml` の GenericMenu 実体は作らず、通知データを `UIToast`（10 秒）と `UIQuestLog` へ流す app 側の経路で接続した。HUD 通知の原作 XML レイアウト一致は未確認。
- ICON は journal/notification/UI データへ流したが、`Icons\...dds` から既存 `textures/ui/icons/menus/icons_quest__*.png` への対応表は未確定のため画像描画までは未接続（UI 詳細はパス表示）。
- quest-level CTDA（quest+0x50）と QSTA target CTDA の実行時評価経路は本タスクでは未接続（block CTDA のみ）。
- 影響範囲外の既存 app 状態: `failQuest` / `StageTransition::isFailure` / QuestManager `FAILED` は app 独自のまま（段階経路からは呼ばない）。
- ゲーム全体の SCPT ロードは Renderer の deferred 順序に依存（ESM 後・初回ロジック）。ホストテストは ScriptManager::loadScripts を直接使用。
- **UIQuestLog の行選択**: 行タップは `selectedQuestIndex`（ローカル UI 状態）のみを更新し、
  `QuestFlowController::setSelectedQuest` を呼んでいない。原作 `0x5BB880` → `0x660450` の
  選択クエスト（player+0x5f4）更新は UI 操作から未接続。追跡クエストはスクリプト/フロー側の
  新規・完了通知経由でのみ更新される。
- **`0x5BACB0` の page 3/4/5 相当フィルタ**: 現行 UIQuestLog の ALL / ACTIVE / COMPLETED タブは
  `collectJournal(selectedQuest, completedFlag)` を近似適用したもので、原作の page trait
  `0xFae` 切替・`0x5B8FC0` の GMST タイトル 4 種・詳細ページ区分とは一致しない（近似）。
- `UIQuestLog` は `QuestFlowController` 未設定時に旧 QuestManager 経路へフォールバックする
  （renderer は常に設定する）。
