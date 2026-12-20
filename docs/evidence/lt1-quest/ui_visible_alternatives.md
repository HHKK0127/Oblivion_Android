# LT-1 UI 変更の見える進捗 — 見えない宣言と代替証跡

対象: `UIQuestLog`（`app/src/main/cpp/ui/ui_quest_log.cpp` / `.h`）と `UIToast` 通知、
`Renderer` の journal 配線（`app/src/main/cpp/engine/renderer.cpp`）。

## 見えない（画面差分）

- **実機 `G0011K0602760BPN`**: 受入未実施（本レーンの再作業時点で `adb devices` に表示なし）。
- **`emulator-5554`**: 再作業時点の `adb devices` に `device` として表示されたが、本ブランチでの
  APK ビルド・install・データ復元・起動・画面撮影・logcat 取得は実行していない。
- したがって `UIQuestLog` の一覧・詳細・`UIToast` 通知の before/after スクリーンショットおよび
  画素差分は**未取得（見えない / 未確認）**。実機・エミュレータ共に受入完了ではない。
- 実施手順と撮影観点は `docs/evidence/lt1-quest/acceptance_runbook.md` に定義した
  （実機 `G0011K0602760BPN` / `emulator-5554`、固定 1280x960 / 240dpi / rotation 1、
  `wm size`/inset 一次資料、`pm clear` 3 run、一覧・詳細・日付・ICON パス・`UIToast` の撮影）。

## 見える代替証跡（ホスト）

### 1. UI へ渡る表示データを検証するホストテスト

`docs/evidence/lt1-quest/host_tests.log`（`OBLIVION_HOST_JOBS=16 ... run_host_tests.sh`、EXIT=0）より:

```text
308:[PASS] QuestJournal: SCRI/ICON/CNAM/record-wide ordinal (...) - QuestRecordParser stores scriptFormID, iconPath and QSDT ordinals
309:[PASS] QuestJournal: SetStage/GetStage/GetStageDone + block CTDA (...) - 0x529AC0/0x529B30 semantics and 0x56A950 block gate
310:[PASS] QuestJournal: 0x52AF40/0x52A8A0 journal list + notification + ICON (...) - Journal body lazy lookup, filters, selected quest and icon path
311:[PASS] QuestJournal: block without CNAM (...) - No CNAM = no notification/journal; date and completion still apply
312:[PASS] QuestJournal: bit3 re-resolve gate (...) - bit3 re-allows entry+1 and block date resolution
313:[PASS] QuestJournal: block script after CTDA (...) - Failed CTDA skips script; passing CTDA starts inline script
314:[PASS] QuestJournal: SCRI quest script running gate (...) - SCRI starts from record.scriptFormID and 0x4FBE00 runs only when running
```

`QuestJournal: 0x52AF40/0x52A8A0 journal list + notification + ICON`
（`app/src/main/cpp/tests/script_vm_tests.cpp`）は、UIQuestLog と通知が表示に使う以下を assert している:

- `questName`: `"The Great Divide"`
- `logText`: `"Stage ten journal"`, `"Stage twenty journal"`, 完了通知
- `dateText`: 非空（時刻 0 の default date で `1st of Morning Star, 3E427`）
- `iconPath`: `"Quests\\iconSEMisc.dds"` / `iconFullPath`: `"Icons\\Quests\\iconSEMisc.dds"`
- `updateType`: `NEW_QUEST` → `UPDATE` → `COMPLETED`、選択クエストの設定/解除
- `block without CNAM`: CNAM 無しでは通知・journal に入らないこと

既存のテストを弱めていない。今回、新規テストの追加は不要と判断した（上記 assert が
UIQuestLog の表示フィールドと ICON パスをすでに固定している）。

### 2. UI translation unit の構文検証

`docs/evidence/lt1-quest/syntax_check.log`:

```text
40:::group::syntax app/src/main/cpp/ui/ui_quest_log.cpp
120:::group::syntax app/src/main/cpp/ui/ui_toast.cpp
330:syntax_check_ui: OK (8 device-only TU(s))
```

`scripts/syntax_check_ui.sh` の device-only TU に `ui/ui_quest_log.cpp` と `ui/ui_toast.cpp` を
追加したため、APK 側の UI implementation も構文ゲートの対象になった。

### 3. 表示結線（source）

`ui_visible_alternatives.log` に、表示フィールドとログ文字列の grep 出力を保存している。
要点:

- `UIQuestLog::renderJournalList`（`ui_quest_log.cpp:339`〜）:
  - 行に `e.questName`、`e.dateText`、`e.completed ? "Completed" : "In Progress"` を描画
  - 空一覧は `"No quests to display"`
- `UIQuestLog::renderJournalDetail`（`ui_quest_log.cpp:386`〜）:
  - `e.questName`、`e.dateText`、`e.iconFullPath`、`e.logText`（32 文字折返し）を描画
- `Renderer` の journal 通知 callback（`renderer.cpp:3147-3177`）:
  - ログ `Quest journal update: type=%d quest=0x%08X name=%s date=%s icon=%s body=%s`
  - `UIToast::showToast(UIToast::Toast(<prefix> + questName, QUEST_UPDATED, 10.0f))`
  - prefix は `"New Quest: "` / `"Quest Updated: "` / `"Quest Completed: "`
- 開閉:
  - `openmenu journal` / `openmenu quests` / `openmenu questlog` で toggle（`renderer.cpp:2418`）
  - BACK で `handleBackKey: Closed UIQuestLog`（`renderer.cpp:11356`）
  - 初期化ログ `UIQuestLog connected to QuestFlowController journal` /
    `UIToast initialized for quest journal notifications`

### 4. 残課題（UI 表示の未接続・近似）

- `UIQuestLog` の行選択はローカル `selectedQuestIndex` のみで、`setSelectedQuest`
  （原作 `0x5BB880` → `0x660450` の player+0x5f4 更新）を呼んでいない。
- `0x5BACB0` の page 3/4/5 相当フィルタは ALL / ACTIVE / COMPLETED タブによる近似で、
  page trait `0xFae`・`0x5B8FC0` の GMST タイトル 4 種・詳細ページ区分とは未一致。
- ICON 画像の描画は未接続（`iconFullPath` の文字列表示まで）。`Icons\...dds` と既存 PNG の
  対応表が未確定のため。
