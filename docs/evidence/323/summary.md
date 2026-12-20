# #323 M-a スクリプト VM 本体（dispatch・stack・変数・ScriptEventList・実行トリガ）証跡

正典: `tmp/re/v1013_script_vm.md` / `tmp/re/v1013_script_opcodes.tsv` /
`tmp/re/v1016_opcode_freq.tsv` / `tmp/re/v1016_opcode_semantics.md` / `tmp/re/v1022_quest_journal.md`。

## 実装範囲

- 命令ディスパッチ（`native_scda_vm.*` / `native_scda_bridge.*`）
  - 制御 10 種: `0x0010 Begin` / `0x0011 End` / `0x0015 Set` / `0x0016 If` /
    `0x0017 Else` / `0x0018 ElseIf` / `0x0019 EndIf` / `0x001C RefPrefix` /
    `0x001D Prologue` / `0x001E Return`。
  - 確定 function/console 40 種（`kConfirmedNativeCommands`）:
    v1013 `確定(表+命令)` 20 種（`0x1000 MessageBox` / `0x1002 AddItem` /
    `0x100D Activate` / `0x100F SetActorValue` / `0x1013 PlayGroup` /
    `0x1016 StartCombat` / `0x101C AddSpell` / `0x101D RemoveSpell` /
    `0x101E Cast` / `0x1021 Enable` / `0x1022 Disable` / `0x1033 Say` /
    `0x1034 SayTo` / `0x1039 SetStage` / `0x1052 RemoveItem` / `0x1059 Message` /
    `0x105E EvaluatePackage` / `0x1089 SetFactionRank` / `0x1097 AddScriptPackage` /
    `0x109E MoveToMarker`）と、v1016 §2 上位 20 種（`0x1056 StartConversation` /
    `0x1123 PlayMagicShaderVisuals` / `0x1064 PickIdle` / `0x112B DisableLinkedPathPoints` /
    `0x1146 Reset3DState` / `0x108B KillActor` / `0x1053 ModDisposition` /
    `0x1026 PlaySound` / `0x105A SetAlert` / `0x1072 Lock` / `0x10EE EquipItem` /
    `0x1124 PlayMagicEffectVisuals` / `0x1073 UnLock` / `0x1025 PlaceAtMe` /
    `0x112A EnableLinkedPathPoints` / `0x1117 SetOwnership` / `0x1017 StopCombat` /
    `0x1125 StopMagicShaderVisuals` / `0x105C Look` / `0x10EC SetGhost`）。
  - 既存 bridge 37 種は維持（確定 40 と 25 種重複、union 52 種、観測 141 種のうち
    関数系 51 種 + 制御 10 種 = 61 種がハンドラを持つ）。
  - 未実装の観測関数系 80 種と未使用制御 5 種（`0x0012`/`0x0013`/`0x0014`/`0x001A`/`0x001B`）は
    推測実装せず `unimplemented opcode 0xXXXX (...)` の `NativeVmResult::Error` で明示的に落とす。
    opcode `0x0000` は decode で `invalid opcode 0x0000` として拒否（v1016 §3 陰性対照）。
  - v1013 上位 30 種は 30/30 が制御 switch または確定 dispatch にある（テストで検証）。
  - v1016 上位 20 種の引数は argn と optional フラグに従い、`evaluateNativeTokens` が
    トークンを評価（`f/s/l/r` ローカル、`G` GLOB、`Z` 参照リテラル、`X` 式関数、
    `MessageBox`/`Message` は文字列ペイロードの本文と format token）。
- スタック・変数（v1013 §4）
  - 式評価スタックは RPN 式評価の一時スタック（既存）。if 状態は `NativeIfFrame` の深度スタック
    （frame+0x20 / +0x24 相当）。
  - ローカルは `ScriptEventList` の +0x0C レコードリスト（`ScriptVariableRecord`:
    index / double value / type byte）に格納。`NativeScdaVm::variables()` はそのビュー。
    別のローカル変数領域は持たない。
  - グローバルは FormID キーの float 表（GLOB+0x24 float 相当）のみ。
  - `ScriptEventList` の +0x08 に `(form, bitmask)` イベントリストを実装。
    `addEvent` は OR 集積（0x4FB580）、`testEvent` はビット判定（0x4FB5F0）。
- 実行トリガ（`script_vm_trigger.*` / `script_manager.*`）
  - オブジェクトスクリプトはイベント駆動。`fireEvent(formID, bit)` が
    `ScriptEventList` に OR し、`update` で `0x4FBE00` 相当として実行。
    `0x4F9EC0` 相当のイベントリスト空時の初回起動を実装。毎フレーム実行しない。
  - イベント付き Begin ブロックは `nativeBlockEventBit` でビット照合し、
    未設定なら本体を実行せず `wasLastRunSkippedByEvent()` を立てる（s57 §5.1 の確定ビット:
    onadd/onequip/ondrop/onunequip/ondeath/onhit/onhitwith/onpackagestart/onpackagedone/
    onpackagechange/onload/onreset）。OnActivate（extra type 0x13 latch）、OnAlarm
    （種別ビット）、gamemode/menumode/scripteffect はイベントリスト外として未ゲート。
  - クエストスクリプトは `running`（`QuestFlowController::getQuestState == ACTIVE`）のみ実行。
    周期は `fQuestScriptDelayTime` 既定 5.0 s（0xB09E28）、スクリプト変数 `fQuestDelayTime` で上書き。
    実行入口は `0x529AA0 -> 0x4FBE00` 相当。
  - `ScriptManager` は孤立した最小経路のみ接続（`fireEvent` と native script の初期/イベント/
    クエスト周期分岐）。エンジン側の 77 箇所の `0x4FBF90` 送出元、SCPT/QUST ロード、実機経路は未接続。
  - イベント実行後のキュー消費（clear）は v1013 に解除箇所の記載がないためトリガ側で所有。
- S4 V5 との接続
  - `ScriptFunctionConditionRuntime` に任意の `NativeScdaVm*` を追加。
    条件名 → FunctionID → 条件用 native opcode（29 種）→ VM 式関数ディスパッチを優先し、
    未登録時は既存 `ScriptFunctions` 34/169 ブリッジへフォールバック。
    `global_value` は VM の GLOB float 表を読む。既存コンストラクタ（2 引数）は互換維持。

## 検証コマンドと結果

```text
$ OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_HOST_JOBS=12 \
  bash tools/host_tests/run_host_tests.sh
EXIT=0
ScriptVMTests: Total 130 | Pass 130 | Fail 0
Phase 38 Script VM Test Results: 130 passed, 0 failed
Conditions/Pack/Dialogue: ConditionTests 19 passed / PackStateMachineTests 10 passed /
  DialogueAiTests 14 passed
SUITE RESULT: 60 suites PASSED, 0 FAILED, 0 INCONCLUSIVE
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

- ログ: `docs/evidence/323/host_tests.log`
- `bash scripts/syntax_check_ui.sh` → `syntax_check_ui: OK (6 device-only TU(s))`（exit 0）
  - ログ: `docs/evidence/323/syntax_check.log`
- `python3 scripts/precheck.py <変更ファイル一覧>` → `precheck: OK`（exit 0）
  - ログ: `docs/evidence/323/precheck.log`
- `git diff --check 9ca342bc`（commit 後は `9ca342bc..HEAD`）→ exit 0（差分なし）
  - ログ: `docs/evidence/323/diff_check.log`

## 陰性対照

1. ディスパッチから命令 1 つ除去（`native_scda_bridge.cpp` の確定表から `0x1039 SetStage` 行を一時削除）
   - `ScriptVMTests` FAILED、`EXIT=1`、他 suite PASS、`SUITE RESULT: 60` 中 1 suite failed。
   - FAIL 3 件: `NativeVm: top-30 opcode coverage` / `NativeVm: confirmed 40 opcode dispatch` /
     `NativeVm: SetStage dispatch effect`。登録数は 39 に減少。
   - ログ: `docs/evidence/323/negative_control_dispatch_removal.log`
2. スコープ入替（`native_scda_vm.cpp` の `evaluateToken` / `executeSet` で
   `f/s/l/r` ローカルと `G` グローバルを一時入替）
   - `ScriptVMTests` FAILED、`EXIT=1`、他 suite PASS。
   - FAIL 5 件: `NativeVm: Set local` / `NativeVm: expression function` /
     `NativeVm: reference literal` / `NativeVm: global variable` /
     `NativeVm: local and global scopes`。
   - ログ: `docs/evidence/323/negative_control_scope_swap.log`
3. 両方ともソースを元へ復元し、上記 `EXIT=0` の全ホストテストを再実行して ALL GREEN。

## 未確認・範囲外

- 実機・エミュレータ未実施（スクリプト VM はロード未接続のため画面経路なし）。
- エンジン側イベント送出元 77 箇所 (`0x4FBF90` caller) と SCPT/QUST ローダ接続は未接続。
- `fQuestDelayTime` 変数の実行時更新値の反映は `ScriptEventList` 登録時の値を読む最小経路。
- 未実装観測 opcode 80 種は明示エラー。確定 40 種のうち既存 `ScriptFunctions` に
  対応が無い命令は、引数評価・引数数検証・sink 呼び出し後に戻り値 1 を返す
  （エンジン副作用は `ConfirmedCommandSink` に委譲、既定 sink なしでは成功扱い）。
- `SetStage` は `ScriptFunctions` 経由で実クエスト段階を更新（テストで確認）。
  `MessageBox`/`Message`/`PlayGroup`/`StartConversation` 等のゲーム側副作用自体は
  既存ハンドラまたは sink 側の責務で、本ユニットではディスパッチと引数評価までを実装。
- OnActivate の extra type 0x13 ラッチ、OnAlarm の種別ビット、block 実行順の
  フレーム内順序、イベントリストのクリア実体は v1013 に記載が無く未モデル/トリガ所有。
