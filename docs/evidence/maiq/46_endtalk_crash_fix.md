# #353 endtalk 後 UIDialogue::renderTopicList SIGSEGV 修正（device: emulator、2026-12-23）

- `device: emulator`（`emulator-5554`、`wm size` 1920x1200 / density 240 / rotation 0）。実機 `G0011K0602760BPN` は未使用。
- 対象: `353-endtalk-fix`（master `ada71798` ベース）。APK md5 `2eea8e99ae48fc0ca207ed26c036a69c`、install 成功・端末側 `base.apk` md5 一致。
- 再現手順（固定）: `emulator-5554` で New Game → キャラ作成 Done/Yes/OK → HUD → debug console で `moverel 131100 10937` → `talk`（M'aiq the Liar、20 topics）→ `selecttopic 5`（contract 応答・voice resolved・lip-sync）→ `endtalk`。
- 修正前のスタック: `42_maiq_rerun_crash.txt`（`Fatal signal 11 (SIGSEGV), fault addr 0x38`, `UIDialogue::renderTopicList()+919`）。
- 修正内容: `UIDialogue::render` / `renderTopicList` に `canRenderDialogueState(visible, hasDialogue, dialogueActive)` の明示ガードを追加（ポインタ null だけに依存しない）。`openDialogue` / `closeDialogue` / `selectTopic` / `render` / `onTouchDown` / `hasDialogue` は `std::recursive_mutex` で会話状態を保護し、破棄と描画の競合を防ぐ。
- 検証（host）: `UIComponentTests: Total 5 | Pass 5 | Fail 0`（追加: `closed dialogue render returns safely`。live `TextRenderer` で `UIDialogue::initialize` 後に `closeDialogue()` → `render()` を実行し、`renderTopicList` が破棄済み会話を参照しないことを確認）、`HOST RUNNER: ALL GREEN`。陰性対照: `render()` / `renderTopicList()` の `canRenderDialogueState` ガードを外したビルドでは `closed_render_test` が `Segmentation fault (core dumped)` / exit 139 で落ちる（ガードありは exit 0）。ヘルパ単体でも `dialogueActive` 判定を外すと `guard_ok=0` / exit 1。
- 検証（emulator after）: `talk` で `resolveDialogueForNpc matched=21 topics=20` / `Dialogue opened`、`selecttopic 5` で `Voice resolved ... contract` / `Lip-sync started`、`endtalk` 後も `pidof com.example.oblivion` = `4590` 生存、`logcat -b crash` 0 行、`Fatal signal` / `SIGSEGV` なし。詳細 `46_endtalk_crash_fix_log.txt`。
