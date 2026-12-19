# v1015 DIAL/INFO 評価・会話 4 系統・DialogMenu・PACK 状態機械 証跡

正典: `tmp/re/v1015_dialogue_ai.md`（v1013 条件システム / v932 / v944 / v946 と整合）。

## 実装範囲

- INFO 条件評価: `0x530830` の早期終了（参照アクタ NULL / Form flags bit5 / `+0x25 bit2 && +0x22 != 0`）と
  `0x56A510 -> 0x56AC50` の `game::evaluate_list` 接続。
- 最小スクリプト VM 呼び出し: `ScriptFunctionConditionRuntime` が条件テーブル行名と一致する
  実装済み `FunctionID` 34 件だけを `ScriptFunctions::execute` へ転送する。未対応行は skip。
- 会話開始 4 系統: Activate `0x524660 -> 0x57AB00 -> 0x59ED30`、AI DialoguePackage
  `0x60EEE0 -> 0x6B7420 -> 0x52F830`、自動挨拶 `fAIMinGreetingDistance`（3 変種）、
  script StartConversation `0x1056 -> 0x50AE10 -> 0x5F1590` の判定・計画を実装。
- 選択肢/遷移: `TopicResolveView` のクエスト別グループ走査、`0x530830` 条件評価、
  `TopicResolver` による bit1 保留抽選・bit5 打ち切り、`0x52F830` の GOODBYE 0xD4 フォールバック、
  TCLT `rand()%count+1` 連鎖、INFO+0x24 話者入替、bit3 結果スクリプト + bit4 の `INFO+0x22=1` /
  vtable+0x40(0x10000000)、DialogMenu 0x3F1 の生成・応答表示・再構築・ボタン `>=0x64` / 4 / 7 / 8 / 9 / 0xC。
- PACK: PKDT 型 0..11 の分類 `+0x18`（`0x5672A0`）、`0xB152B0` の action 行、
  `0x63B978` の action handler VA、`+0x11D` 状態 0..10 の遷移（`0x650030` / `0x654F10` /
  `0x655590` / `0x655BF0` / `0x6553AB` 正規化）、`0x63A210` の action 22 直接 / それ以外は
  先に状態機械を呼ぶ順序。
  - state 0 は `[proc+0x120]` (`targetRefPresent`) / `[proc+0x124]` (`targetIndex`) /
    `[proc+0x136]` (`marker`, `0x4AE5D0` で `bl = marker < 10`) を読み、
    完了ゲート `0x4d72c0(targetRef, index) != 0`（`0x650185`）と
    `0x521450(actor, targetRef) == 0` -> `0x650279` で state 0 へ戻す経路を実装。
  - 入口 `0x569020` のパッケージ選択（flag -> schedule -> CTDA の first-match）は既存
    `ai::PackageStack::evaluate`（`game/ai_package.cpp`）が担う。本モジュールは選択後の
    `0x5672A0` / `0x63A210` からを扱う。v1015 §6.2 の旧パッケージ event `0x800`（`0x5692AD`）/
    新パッケージ event `0x200`（`0x5692C3`）の `0x4FBF90 -> 0x4FB580 -> 0x4FB5F0` 転送は
    未実装（定数のみ定義）。
- INFO 条件評価の参照アクタ NULL: `referenceActorFormId == 0` を `0x530830` の NULL
  早期 false として扱う（`resolveTopicInfoCandidates` でも `ctx.referenceActorPresent =
  (referenceActorFormId != 0)`）。
- 検証用 console: app 独自コマンド `dialogueai` を追加（原作 console 表 131 件に無い）。
  4 系統の計画関数・自動挨拶・DialogMenu ボタン・INFO 空リスト評価を合成入力で呼べる。
  実ゲームの ESM/NPC/Quest/ScriptFunctions 状態との結線は未実施。

## 検証コマンドと結果

```text
$ OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_HOST_JOBS=12 \
  bash tools/host_tests/run_host_tests.sh
RESTORE_EXIT=0
ConditionTests: 19 passed, 0 failed
AiPackageTests: 16 passed, 0 failed
PackStateMachineTests: 10 passed, 0 failed
DialogueAiTests: 14 passed, 0 failed
ScriptVMTests / ScriptFnTests / 他既存 suite: failed なし
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

復元後の全ログ: `docs/evidence/314_dialogue_ai/host_tests.log`

## 陰性対照

1. 条件反転: `dialogue_ai_canon.cpp` の `out.canUse = res.passed;` を `!res.passed` に一時変更。
   `DialogueAiTests` 9 件 FAIL、`NEG1_EXIT=1`、他 suite は PASS。
   ログ: `docs/evidence/314_dialogue_ai/negative_control_condition_inversion.log`
2. 遷移 1 つ飛ばし: `pack_state_machine.cpp` の state0 `actor+0x358==0 & bl==0` の遷移先を
   1（state1）から 2（state1 を飛ばす）へ一時変更。
   `PackStateMachineTests` 3 件 FAIL（state0_transitions / state0_completions /
   plan_package_action_row）、`NEG2_EXIT=1`、他 suite は PASS。
   `grep -c "[PackStateMachineTests] FAIL" docs/evidence/314_dialogue_ai/negative_control_transition_skip.log` = 3。
   ログ: `docs/evidence/314_dialogue_ai/negative_control_transition_skip.log`
3. 両方ともソースを元へ復元し、上記 RESTORE_EXIT=0 の全ホストテストを再実行して ALL GREEN。

## 未確認・範囲外

- **未実装（v1015 §4.1、コード注記あり）**: `0x52F1A3-0x52F1F5` の
  `INFO+0x30`（TCLF 側）と前情報/参照の一致フィルタ、および `0x52F206-0x52F23A` の
  追加一致フィルタ（`INFO+0x30` 要素 `+0xC` 比較、`quest+0x3c` bit4）は未実装。
  v1015 は存在と住所のみで比較規則が未確定なため推測実装しない。`InfoCandidateView` は
  TCLF を持たない。
- **未実装（v1015 §2.2、コード注記あり）**: 参照アクタ側条件リスト `+0x50/+0x54` と
  `0x5308A5/0x5308BD` の分岐選択は未モデル化。`evaluateInfoCanUse` は INFO+0x18 リスト
  （と任意の secondary リスト）だけを評価する。
- **未実装（v1015 §6.2、コード注記あり）**: `0x569020` から出る旧パッケージ event
  `0x800` / 新パッケージ event `0x200` の `0x4FBF90 -> 0x4FB580 -> 0x4FB5F0` 転送は
  未実装（`pack_state_machine.h` に定数のみ定義）。既存 `PackageStack::evaluate` の
  first-match 選択は `0x569020` の flag/schedule/CTDA 部分に対応する。
- **未確認（実機・エミュレータ）**: 未接続のため未実施。`dialogueai` の adb/console 手順は
  `docs/evidence/314_dialogue_ai/emulator_verification.md` に記載。実機受入完了ではない。
- 実機・エミュレータ未接続。実機での console `dialogueai` 実行と Android ビルドは未実施。
- `game_console.cpp` / `renderer.cpp` の console 結線はホストテスト対象外。
  renderer.cpp は `Renderer::initGameSystems()` の `refs.dialogueAiCommand` 1 行と
  `dialogue_ai_canon.h` include のみ変更。両 TU は `g++ -std=c++17 -fsyntax-only`
  （host include 構成、既存 warning のみ）と `scripts/syntax_check_ui.sh` で構文確認済み
  （Android ビルド未実施）。
- `ScriptFunctionConditionRuntime` は条件テーブル 169 行のうち実装済み `FunctionID` と名前一致する
  34 行だけを解決し、残りは skip。スクリプト VM の全面実装はしていない。
- PACK action handler（`0x63ACDC` 等）の内部フィールド読取・実効果は v1015 §5.4 のとおり未分解。
- state0 の `pkg+0x20 == 0x1B` 分岐、action23 の state2 分岐、`0x650030` の vtable+0x154/+0x170 読取は
  遷移先が v1015 に無いため変更せず注記のみ。
- 自動挨拶 variant `0x603CA0` の後続呼出先は v1015 に無いため `actionVA=0`。
- DialogMenu `subtitleAlphaFA1` は v1015 の「`bDialogueSubtitles` の有無で 1.0 か 2.0」を
  有→1.0 / 無→2.0 として実装（極性は [部分確定]）。

## verifier REJECT への追加修正（2026-12-20）

1. `resolveTopicInfoCandidates` の `ctx.referenceActorPresent = (referenceActorFormId != 0)`
   に修正し、null 参照アクタ（`referenceActorFormId=0`）で空条件 INFO も不採用になるテストを
   `topic_candidates_and_conditions` に追加。
2. state 0 に `targetRefPresent` / `targetIndex` / `marker` を実装。
   `bl = packMarkerBl(marker)`（`marker < 10`）、`0x4d72c0` 完了経路、`0x521450 -> 0x650279`
   完了経路、`actor vtable+0x384` 欠落 idle ログ注記を追加し `state0_completions` テストを追加。
3. §4.1 の TCLF/追加一致フィルタと §2.2 の参照アクタ条件リストをコード注記と上記「未確認・
   範囲外」に明記。
4. `0x569020` と既存 `PackageStack::evaluate` の役割、§6.2 の event `0x800`/`0x200` 未実装を
   `pack_state_machine.h/.cpp` と上記に明記（定数 `kPackEventOldPackageDone` /
   `kPackEventNewPackageStart` を追加）。
5. `docs/evidence/314_dialogue_ai/emulator_verification.md` に adb/console 手順と期待出力を追加。
