# LT-4b — v1019 S7 / S8 / S10 実装（blend weight / normalization / actor events）

worktree: `/home/hirokikogarumai/.local/share/opencode/worktree/a81be0/lt4b-animation-s7810`
branch: `lt4b-animation-s7810`（base `18189bf8`）
正典: `tmp/re/v1019_animation_design.md`（v1011 §3 / §4 を実装の根拠として参照）

## 変更ファイル

- `app/src/main/cpp/animation/animation_blend.h` / `.cpp`（新規）
  - S7: `propagateBlendWeights` — 0x6C6DC0。sequence weight * ramp を unit
    weight (+4)、ease (+0x10)、phase (+0x14) へ伝播し、cache
    (+0x24/+0x28/+0x2C) を -FLT_MAX、flags bit2 を立てる。single unit の
    高速経路 (interpCount==1 && unit==singleIndex) は weight/ease/cache を
    触らず singlePhase (+0x20) のみ更新。
  - S8: `BlendInterpolator::addInterpolator` (0x6CC5C0)、`resetCache`、
    `removeInterpolator` (vtable +0x9C 経路)、`normalizeBlend`
    (0x6CD0F0 / count==2 は 0x6CC900)、`composeBlendTransform` /
    `composeBlendFloat` (0x6CBEE0 の normalized weight 乗算・quaternion
    半球反転・Transform/Float 合成)。
  - `resolvePriorityByte` (0x6C6A50: 0xFF -> caller default 0)。
- `app/src/main/cpp/animation/animation_player.h` / `.cpp`
  - S7/S8 を再生経路へ結線: `BoneTrack.priority` を ControlledBlock から
    解決し、play 時に bone ごとの `BlendInterpolator` へ `addInterpolator`。
    update で `propagateBlendWeights` → `normalizeBlend` →
    `composeBlendTransform` → `Skeleton::setBoneLocalTransform`。
    単一 sequence / 単一 unit は count==1 経路で従来と同一の pose を適用する。
- `app/src/main/cpp/animation/animation_actor_events.h` / `.cpp`（新規）
  - S10: `ActionTimeTable::get` (0x51AE20: 範囲外/NaN は 0)、
    `SoundEnumTable::update` (0x51AF70: `(prev, cur]`、wrap は
    `(prev, +inf) U (-inf, cur]`、0x476D10 の -FLT_MAX/同値ガード)、
    `SlotActionState::update` (0x476D10: category 0/1/2/3/5/6/4/7 の
    action index +0x48 前進と terminal action time 超過の due 出力)、
    `computeRootMotionSpeed` / `computeRootMotionSpeedWithSecondary`
    (0x4723A0: action rate * actor+0xBC * 195.06265f、secondary は max)。
- テスト・ビルド登録:
  `app/src/main/cpp/tests/animation_s7810_tests.{h,cpp}`（新規）、
  `tools/host_tests/host_runner_main.cpp`、
  `tools/host_tests/run_host_tests.sh`、`app/src/main/cpp/CMakeLists.txt`。
- S2〜S4（TESAnimGroup 生成・AnimController 登録・5 スロット）と B スプラインは
  触っていない。S10 の slot 遷移は「due」出力までで、実際の pending 切替は S4 側。

## テスト内容（`AnimationS7810Tests`、合成データ・実データ不要）

- S7: `S7_PropagateWeightTimesRampAndPhase`（weight = 0.4*0.5 = 0.2、
  ease=0.75、phase=1.25、cache -FLT_MAX、flags bit2）、
  `S7_SinglePathStoresPhaseOnly`（single 経路は singlePhase のみ更新）。
- S8: `S8_AddRemoveInterpolatorSlotsAndPriority`（slot 再利用・priority
  min/max・0xFF->0）、`S8_NormalizeSingleUnit`、
  `S8_NormalizeTwoEqualPriority`、`S8_NormalizeTwoHigherFirstPriorityEase`、
  `S8_NormalizeTwoSecondHigherPriorityEase`、
  `S8_NormalizeTwoOnlyHighestWeight`、`S8_NormalizeMultiHighSuppressesLow`、
  `S8_NormalizeMultiLowContributes`、`S8_NormalizeThresholdRenormalize`、
  `S8_NormalizeMultiOnlyHighestWeight`、`S8_ComposeTransformAndFloat`。
- S10: `S10_ActionTimeGetterBoundsAndNaN`、
  `S10_SlotActionIndexProgressAndDue`（category 0/1/2/3/5/6/4/7）、
  `S10_SoundEnumIntervalAndPayload`、`S10_SoundEnumIntervalWrap`、
  `S10_RootMotionSpeedFromActorSpeed`。

## 実行コマンドと結果

### full host suite（実データ: Steam Data）

```sh
OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
OBLIVION_RUST_DIR=$PWD/rust OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_HOST_JOBS=8 \
bash tools/host_tests/run_host_tests.sh
```

結果: exit 0、`HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive)`、
63 suite PASSED。`AnimationU1Tests` 11/11 PASS（回帰なし）、
`AnimationS7810Tests` 18/18 PASS。`Original artifacts: OK` (3/3)。
ログ: `host_tests_full.log`。

注記: 並行セッション負荷中の途中 run で、本レーン変更外の既存テスト
`SurfaceRebuildTests`（deferred max frame > 7.0 ms の閾値）と
`EsmBehaviorTests`（`/mnt/c` の ESM 一時 ENOENT）がそれぞれ単独で落ちた。
同負荷下の陰性対照 A/B の full run では両 suite とも PASSED、最終 run は
63/63 PASSED・exit 0。

### 単体スイート（合成入力、実データ不要）

`AnimationS7810Tests` 単体の実行（quick runner）: 18/18 PASS
（`s7810_tests_only.log`）。陰性対照で使う host suite 本体のログは
`negative_control_a_s7_input_drop_ramp.log` /
`negative_control_b_s8_output_fixed_normalize.log`。

### precheck / syntax_check_ui / git diff --check

- `python3 scripts/precheck.py` → `precheck: OK`（exit 0、`precheck.log`）。
- `bash scripts/syntax_check_ui.sh` →
  `syntax_check_ui: OK (8 device-only TU(s))`（exit 0、`syntax_check.log`）。
- `git diff --check` → exit 0（`diff_check.log`）。

## 陰性対照 2 種

### A. 段の入力落とし（S7: ramp 入力の落とし）

`animation_blend.cpp` の `propagateBlendWeights` で
`effectiveWeight = sequenceWeight * ramp` を `sequenceWeight` に一時変更し、
full host suite を実行。

- `AnimationS7810Tests`: Total 18 / Pass 17 / Fail 1
  （`S7_PropagateWeightTimesRampAndPhase` FAIL、weight=0.400000）。
- `AnimationU1Tests`: PASSED 11/11。
- `HOST RUNNER: FAILED (1 suite(s) failed, 0 suite(s) inconclusive)`、exit 1。
- ログ: `negative_control_a_s7_input_drop_ramp.log`。
- 復元後は同じテストが PASS（下の full host suite 再実行と
  `s7810_tests_only.log`）。

### B. 段の出力固定（S8: normalized weight を全 unit 1.0 固定）

`animation_blend.cpp` の `normalizeBlend` の出力を、active な全 unit について
`normalizedWeight = 1.0f` に固定して即 return するよう一時変更し、
full host suite を実行。

- `AnimationS7810Tests`: Total 18 / Pass 10 / Fail 8
  （TwoEqualPriority / TwoHigherFirstPriorityEase / TwoSecondHigherPriorityEase /
  TwoOnlyHighestWeight / MultiHighSuppressesLow / MultiLowContributes /
  ThresholdRenormalize / MultiOnlyHighestWeight が FAIL）。
- `AnimationU1Tests`: PASSED 11/11（単一 unit は normalized 1.0 のため U1 は緑）。
- `HOST RUNNER: FAILED (1 suite(s) failed, 0 suite(s) inconclusive)`、exit 1。
- ログ: `negative_control_b_s8_output_fixed_normalize.log`。
- 復元後は 18/18 PASS、full host suite ALL GREEN。

## 実装メモ・正典との差分

- v1011 §3.1 は `0x6CC5C0` (AddInterpolator) の初期値を「weight +4 = 1.0 /
  ease +0x10 = 0」と書くが、call site `0x6C6A87..0x6C6A96` の push 順
  (1.0 -> priority -> 0.0 -> arg1) と callee `0x6CC60C..0x6CC664` の
  スタックオフセットでは arg2 (+4) = 0.0、arg4 (+0x10) = 1.0 になる。
  本実装は実命令側（weight=0 / ease=1）を採用し、`AnimationPlayer` は同じ frame の
  S7 伝播で weight/ease を上書きするため再生結果は変わらない。
- `normalizeTwoUnits` の threshold 分岐は 0x6CC900 の x87 スタック後半が
  decompile で確定しづらいため、複数体正規化と同じ「閾値未満を 0、残りを
  合計 1 に再正規化」を共有する（閾値の 2 体専用分岐は未確定）。
- `S10` の slot action-index 前進は 0x476D10 の category 0/1/2/3/5/6/4/7 の
  比較を写した。pending sequence の実際の切替・復元 (S4) は本段の外で、
  本実装は terminal action time 超過を due=true で返す。

## 未確認

- 実機・エミュレータでの実 run は未実施（host 緑は実機確認の代替にしない）。
- v1019 §5 の未確認事項はそのまま: BlendInterpolator flags bit0/1/2 と
  threshold +0x1C の初期化元、KF Priority byte の実効差と unit priority 写像、
  S6 の EASEIN/EASEOUT/TRANSDEST 状態機械、絶対時刻源。
  本実装は flags 既定 0 / threshold 0、AnimationPlayer は自身が毎フレーム
  phase を書くため bit0 を立てる（原典の初期化元は未確認と明記）。
- S10 の Sound/Enum の実音再生・Enum 効果・morph 効果・slot pending 切替の
  実行（S4 語彙）は本段の外（コールバック / due 出力まで）。
