# U1 — horse.nif + idle.kf 単一シーケンス再生（A1 / L-a）

## 目的

v1019 の最小受入 U1 を通す。対象は既存 testNifs の
`meshes/creatures/horse/horse.nif` と companion
`meshes/creatures/horse/idle.kf`（same-directory 規約）の単一シーケンス再生。

## rebase 後の状態（master `55da0b6e`）

- rebase 後の A1 コード commit: `03b7ad7c1bfc3c5f4db1e9334282918d8722c14a`
  （base: `55da0b6ec0c901575b08201a2f9e52d076976434`、未 push / 未 merge）。
- 競合解消（A2 `f6b4d354` と A1 を両立）:
  - `rust/crates/nif-core/src/block.rs`: A2 の 5 型 decoder / レガシー sequence 分岐を保持し、
    A1 の `parse_interpolator_at` / quaternion w,x,y,z 補正を追加。
  - `rust/crates/nif-core/src/lib.rs`: A2 の `BSplineCompFloatInterpolator` /
    `BSplineTransformInterpolator` / `BoolInterpolator` / `BoolKey` / `BoolKeyGroup` /
    `Point3Interpolator` と A1 の `BSplineCompTransformInterpolator` / `FloatInterpolator` /
    `Interpolator` / `TransformInterpolator` を両方 re-export。A2 の公開 API を保持。
  - `rust/crates/nif-ffi/{include/nif_ffi.h,src/lib.rs}`: A2 の 5 FFI
    （bool / bool data / point3 / bspline transform / bspline comp float）と A1 の
    3 FFI（`nif_parse_keyframe_data_at` / `nif_parse_interpolator` /
    `nif_string_palette_name`）を両方宣言・実装。POD レコードと静的 assert も両方保持。
  - `tools/host_tests/run_host_tests.sh`: T-7 の `Original artifacts` ブロックを保持し、
    SOURCES に `animation_u1_tests.cpp` を追加。T-7 / A2 の変更は不変。
- 再検証（rebase 後コード）:
  - host suite: exit 0、`HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive)`、
    60 suite PASSED。`Original artifacts: OK: original artifacts verified (3/3)`。
    `AnimationU1Tests` 11/11 PASS（`host_tests_full.log`）。
  - `cd rust && OBLIVION_KF_CORPUS=/tmp/opencode/v1027_kf cargo test --offline --workspace`:
    exit 0、31 suites / 215 passed / 0 failed（nif-core 61 tests、retail KF corpus の
    `retail_kf_expansion_walks_all_and_decodes_every_new_type` と
    `retail_kf_representative_values_match_walker` を含む）。
    `OBLIVION_KF_CORPUS` なしも 31 suites / 215 passed / 0 failed
    （`rust_cargo_test.log` / `rust_cargo_test_corpus.log`）。
  - C ABI check（`gcc -std=c11 ... rust/crates/nif-ffi/tests/c_abi_check.c`）:
    `nif-ffi C ABI check: all assertions passed`（`c_abi_check.log`）。
  - 陰性対照 2 種も rebase 後コードで再実測し、復元後に host suite ALL GREEN を再確認
    （下記「陰性対照」、ログは rebase 後の実行で更新）。
  - `python3 scripts/precheck.py <変更ファイル>`: `precheck: OK`
  - `bash scripts/syntax_check_ui.sh`: `syntax_check_ui: OK (6 device-only TU(s))`
  - `git diff --check 55da0b6e..HEAD`: exit 0

## 実装した段 / 未実装段（v1019 の S0–S10）

```text
段   状態  内容
---- ----- ---------------------------------------------------------------------
S0   実装  モデルディレクトリ規約の idle.kf を AssetManager::loadFileData から
           読み、NIFParser::parseKFData へ渡す（WorldLoader::getOrParseNIF）。
           asset_extensions: kf を supported へ移動。
S1   部分  KF の NiControllerSequence / NiStringPalette 名前解決 /
           NiTransformInterpolator（静的 TRS および Data 参照） /
           NiTransformData（quaternion + Translations + Scales）を読む。
           NiBSplineCompTransformInterpolator はブロックを読むが評価式未確定の
           ため適用しない。NiFloatInterpolator（morph 名）も不適用。
S2   未実装 TESAnimGroup 43 表・Blend:/Sound:/Enum: 解釈。
S3   未実装 AnimController 登録・group ID マップ。
S4   未実装 5 スロット確定。U1 は sequence index 0 を直接 play。
S5   部分  StoreTargets の名前照合のうち U1 に必要な palette Node Name offset →
           骨格 bone 名の一致のみ。0xFFFF 未設定 offset を empty、Bip01→Bip02 は
           完全一致 "Bip01" の fallback として別計数。crossfade 未実装。
S6   部分  単一 sequence の relative-time update / stop での loop wrap。
           KF Frequency・状態機械・EASEIN/TRANSDEST は未実装。
S7   未実装 重み伝播。
S8   未実装 複数シーケンスの正規化・合成。
S9   部分  骨格 bone への localTransform 適用（既存
           Skeleton::setBoneLocalTransform / update）。骨格 bone→NiNode の
           対応は v940 裁定どおり NiSkinInstance.Bones（boneNodeIndices）を
           使うよう修正。skin 描画数学の全面改修は U1 外。
S10  未実装 action times / Sound・Enum / root motion 速度。
```

## host 検証（実データ: Steam Data）

実行コマンド（worktree ルート）:

```sh
OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
OBLIVION_RUST_DIR=$PWD/rust OBLIVION_RUST_SKIP_BUILD=1 \
OBLIVION_HOST_JOBS=12 bash tools/host_tests/run_host_tests.sh
```

結果: exit 0、`HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive)`、
60 suite PASSED。`AnimationU1Tests` は 11/11 PASS、内訳は
`host_tests_full.log` の `[PASS] U1_...` を参照。

実データ不在時は `AnimationU1Tests` は `skipped=true` を返し、裁定 22 のとおり
`OBLIVION_ALLOW_NO_REAL_DATA=1` が無ければ host runner は FAILED、付与時は
INCONCLUSIVE として集計される（summary に `INCONCLUSIVE` を明記）。

### 検証した U1 条件

- `U1_S0_LoadBsaAndFiles`: `Oblivion - Meshes.bsa` から
  `horse.nif` 263229 B / `idle.kf` 59433 B を `loadFileData` で取得。
- `U1_S1_KfSequence`: seq 名 `Idle`、127 controlled blocks、stop 3.333333、
  loop=1。
- `U1_S5_TargetResolution`: nameResolved=127/127、skeleton 一致
  boneResolved=40、emptyOffsets=0、`Bip02 L UpperArm` の clip 38 keys。
- `U1_S1_QuatOrderAndScaleSentinel`: ストリームの quaternion 順序 w,x,y,z と
  -FLT_MAX sentinel の既定値補正（`Bip02 Spine1` が rotation=w1 xyz0 / scale=1）。
- `U1_S9_PoseMatchesKeyframe`: `Bip02 L UpperArm` の localTransform が
  t=0.1 の clip key から作った TRS と一致（maxDiff=0.000000）。
- `U1_S9_PoseDiffersFromBind`: bind との差 maxDiffFromBind=41.158028。
- `U1_S6_PoseAdvancesWithTime`: t=0.1→0.6 で姿勢が変化（maxDiff=0.003208）。
- `U1_S6_LoopWrapsAtStop`: stop 3.333333 を越える update で 0.5 に wrap。

## 陰性対照（実測、復元後に full host tests 再実行済み）

1. KF ロード無効（`NIFParser::parseKFData` を即 false）:
   `negative_control_a_kf_disabled.log`。`AnimationU1Tests` は
   `Total: 4 | Pass: 3 | Fail: 1`、`U1_S1_KfSequence` FAILED、host runner exit 1。
2. tick しない（`AnimationPlayer::update` を即 return）:
   `negative_control_b_no_tick.log`。`AnimationU1Tests` は
   `Total: 11 | Pass: 7 | Fail: 4`（PoseMatchesKeyframe/PoseDiffersFromBind/
   PoseAdvancesWithTime/LoopWrapsAtStop FAILED）、host runner exit 1。

復元後の再実行結果は `host_tests_full.log`（ALL GREEN、exit 0）。

Rust workspace ゲート: `rust/` で `cargo test --offline --workspace` を実行し
31 suites / 215 passed / 0 failed（`rust_cargo_test.log`）。実データ付きは
`OBLIVION_KF_CORPUS=/tmp/opencode/v1027_kf` で再実行し 31 suites / 215 passed /
0 failed（`rust_cargo_test_corpus.log`）。C ABI check は `c_abi_check.log`。

## エミュレータ確認手順（実機は未実施）

実機は未接続・未実施。エミュレータでの確認手順は以下（プロジェクト既定の
`1280x960 / 240dpi / rotation 1` を前提とし、実機と同じく `pm clear` から
既定経路で起動する）。

1. APK をビルド・インストールする（NDK ビルドはこの worktree では未実施）。
2. 既存 run 手順に従い `/sdcard/OblivionData` に Data ファイル
   （`Oblivion - Meshes.bsa` を含む 18 件）を配置し、端末/エミュレータで
   `adb shell wm size` と `adb shell dumpsys window | grep -i inset` を
   `docs/evidence/u1_animation/emulator/` に保存する。
3. `adb logcat -c` の後、アプリを起動し、既定経路でワールドへ入る
   （New Game → chargen → world。キャラクター作成の操作は既存 runbook に従う）。
4. U1 検証アクター（`meshes/creatures/horse/horse.nif`）は
   `Renderer::initGameSystems` の testNifs 経路でロードされ、`WorldLoader` が
   companion `meshes/creatures/horse/idle.kf` を読んで `AnimationPlayer` を
   生成する。以下の logcat 行が出ることを確認する:

```text
adb logcat -d | grep -E "WorldLoader|NIFParser|AnimPlayer|Skeleton|AssetManager"
```

期待行:

```text
[AssetManager] Loaded file from BSA: meshes/creatures/horse/idle.kf (59433 bytes)
[NIFParser] KF parsed: seq=Idle blocks=127 stop=3.333333 loop=1
[WorldLoader] KF loaded path=meshes/creatures/horse/idle.kf bytes=59433 seq=Idle blocks=127 stop=3.333333
[AnimPlayer] AnimationPlayer initialized with 1 sequences
[AnimPlayer] Built 34 tracks for sequence 'Idle' (targets resolved=40/127 unresolved=87 fallback=0 empty=0)
[AnimPlayer] Playing sequence 0 ('Idle'), loop=1, speed=1.00
[AnimPlayer] seq=Idle time=...
[AnimPlayer] bone=<bone name> delta=<non-zero>
```

`[AnimPlayer] seq=Idle time=...` が複数フレーム出て、`time` が 3.3333 を越えて
wrap すること、`bone=` の `delta` が 0 でないことを確認する。

5. horse が画面に入るカメラ位置へ移動（既存デバッグ/テレポート手段を使用）し、
   同一カメラ・同一解像度で `t0`（KF 開始直後）と `t1`（~0.8s 後）の
   `adb exec-out screencap -p` を 2 枚撮り、画面 bounding box 内の画素差分が
   0 でないことを確認する。スクリーンショットと logcat は
   `docs/evidence/u1_animation/emulator/` に保存する。
6. 未確認項目: 実機未接続のため実機受入は未実施。エミュレータでの実 run
   （画面差分 2 枚、logcat、APK ビルド）も本 subagent では未実施。host 緑は
   実機/エミュレータの代替にならない。
