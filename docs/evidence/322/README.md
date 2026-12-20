# 322 / L-b — KF 残 302 本パーサ拡張（Python walker → app 型付き decode / FFI）

作業日: 2026-12-20。base master: `9ca342bc`。branch: `322-kf-parser`。
worktree: `/home/hirokikogarumai/.local/share/opencode/worktree/a81be0/322-kf-parser`。

入力（read-only 実データ）: `/tmp/opencode/v1027_kf`（`Oblivion - Meshes.bsa` 1843 本 +
`DLCShiveringIsles - Meshes.bsa` 614 本の抽出、計 2457 本。v1027 と同じ抽出物）。
比較用の正典: `tmp/re/v1027_kf_unparsed.md` / `.tsv`、`tmp/re/v927_anim_struct.md`、
`tmp/re/v1019_animation_design.md`。

## 変更ファイル

- `tools/kf_walker.py`（新規）: 16 型 + レガシー版の解析用 Python walker。
  `--mode base10` で v927 の 10 型/20.0.0.4 のみの再構成版を再現できる。
- `rust/crates/nif-core/src/block.rs`: 5 型の型付き decoder（`NiBoolInterpolator` /
  `NiBoolData` / `NiPoint3Interpolator` / `NiBSplineTransformInterpolator` /
  `NiBSplineCompFloatInterpolator`。`NiPosData` は既存）と、`NiControllerSequence` の
  レガシー版分岐（10.2.0.0 / 10.1.0.106）。B スプライン評価式は実装していない。
- `rust/crates/nif-core/src/lib.rs`: 上記の公開 API とテスト（合成 + 実データ）。
- `rust/crates/nif-core/src/walk.rs`: 既存の版定数を `pub(crate)` にしただけ（計測挙動は不変）。
- `rust/crates/nif-ffi/src/lib.rs`: 5 本の FFI（`nif_parse_bool_interpolator` /
  `nif_parse_bool_data` / `nif_parse_point3_interpolator` /
  `nif_parse_bspline_transform_interpolator` / `nif_parse_bspline_comp_float_interpolator`）と
  POD レコード。
- `rust/crates/nif-ffi/include/nif_ffi.h`: 上記レコードの宣言・静的 assert・関数宣言。
- `rust/crates/nif-ffi/tests/c_abi_check.c`: 新 FFI のサイズ・NULL・非整列・NO_BLOCK 検査。
- `rust/README.md`: crate 行数と workspace テストベースラインを実測値へ更新。
- `docs/evidence/322/`: 本ファイルと実測ログ。

## 実装方針（v1027 準拠）

- Python walker は `rust/crates/nif-core/src/walk.rs` と同じ版分岐・型レイアウトを使う。
  10.0.1.x〜10.1.0.106 の 4B block prefix、`NiControllerSequence` の
  Phase（10.1.0.106〜10.4.0.1）・Play Backwards（10.1.0.106 のみ）・String Palette
  （10.1.0.113〜20.1.0.0）・ControlledBlock の palette オフセット/文字列差、
  `NiTransformInterpolator` の TRS Valid 3B（〜10.1.0.109）を含む。
- 追加 6 型のレイアウト: `NiBSplineCompFloatInterpolator` 32B 固定、
  `NiBoolInterpolator` 5B、`NiBoolData` `KeyGroup<byte>`（実測 81 ブロックすべて
  Interpolation=5、キーは Time f32 + byte）、`NiBSplineTransformInterpolator` 60B 固定、
  `NiPoint3Interpolator` 16B、`NiPosData` `KeyGroup<Vector3>`（既存 decoder）。
- Rust 型付き `NiControllerSequence` は 10.2.0.0 と 10.1.0.106 の 9 本を読める。
  10.1.0.106 の ControlledBlock は 5 本の SizedString を読んで消費し、palette/offset は
  存在しないため `0xFFFF_FFFF` を入れる。10.1.0.106 未満の旧 NiSequence（出荷 .kf に無く
  v1027 の 9 本にも含まれない）は型付き decoder では `None`（walker は計測する）。

## 解析結果

### Python walker（`tools/kf_walker.py`）

```text
$ python3 tools/kf_walker.py --mode full /tmp/opencode/v1027_kf
mode=full files=2457 ok=2457 fail=0

$ python3 tools/kf_walker.py --mode base10 --allow-failures /tmp/opencode/v1027_kf
mode=base10 files=2457 ok=2155 fail=302
  unsupported_type:NiBSplineCompFloatInterpolator 207
  unsupported_type:NiBoolInterpolator 85
  legacy_version:NiControllerSequence 9
  unsupported_type:NiBSplineTransformInterpolator 1
```

- 既存 10 型（2155 本側）の `base10` 結果は v1027 の 2155 / 302 と一致し、失敗内訳も
  v1027 と同じ 4 区分（207 / 85 / 9 / 1）。
- 拡張後 `full` は 2457 本すべて成功（停止 0）。

### Rust 型付き decoder（ホストテスト）

```text
retail KF corpus: files=2457 v20.0.0.4=2448 v10.2.0.0=8 v10.1.0.106=1 other=0
new_type_files=293 legacy_files=9 previously_failing=302
type_files=[207, 89, 17, 1, 3, 3]
```

`type_files` の順は `NiBSplineCompFloatInterpolator`, `NiBoolInterpolator`,
`NiBoolData`, `NiBSplineTransformInterpolator`, `NiPoint3Interpolator`, `NiPosData`。
302 本すべてで walk 成功 + 該当型の型付き decode 成功を assert している
（`retail_kf_expansion_walks_all_and_decodes_every_new_type`）。件数は v1027 と一致:
型の出現ファイル数 207 / 89 / 17 / 1 / 3 / 3、レガシー 9（10.2.0.0 8 + 10.1.0.106 1）、
新型 293 + レガシー 9 = 302。

### 代表 5 本の値一致（Python walker と Rust 型付き decoder）

Python は `tools/kf_walker.py --values` の出力、Rust は
`retail_kf_representative_values_match_walker` の assertion による。
浮動小数は f32 の丸めがあるため、Rust 側は値と許容差で照合している。

```text
ファイル                                                      一致させた主な値
----------------------------------------------------------  ------------------------------------------------------
Oblivion: creatures/wraith/death.kf                         NiBoolInterpolator value=1 data_index=20;
                                                            NiBoolData count=63 interpolation=5 先頭 key (0.0,1) 末尾 (3.6666667,0);
                                                            NiPoint3Interpolator value=(0,0,0) data_index=44;
                                                            NiPosData count=2 interpolation=2
Oblivion: creatures/bear/handtohandattackrightpower.kf      NiBSplineCompFloatInterpolator start=0 stop=1.3333334
                                                            spline=4 basis=5 value=-1.343974316306879e20 handle=903
                                                            float_offset=0.5095227 float_half_range=0.5956169
DLCShiveringIsles: creatures/baliwog/                       NiBSplineTransformInterpolator start=0 stop=1.3333334
  swimhandtohandattackbackpower.kf                          spline=6 basis=7 translation/rotation/scale=-f32::MAX
                                                            handles=(0,63,65535)
Oblivion: creatures/deer/idleanims/graze.kf (10.2.0.0)      name=SpecialIdle_Graze ncb=40 accum=Bip01 phase=0
                                                            stop=3.3333335 loop=true
                                                            cb0 interp=1 ctrl=0xFFFFFFFF priority=34 palette=2
                                                            offsets=[0,0xFFFFFFFF,6,0xFFFFFFFF,0xFFFFFFFF]
Oblivion: creatures/sheep/idleanims/sleep.kf (10.1.0.106)   name=SpecialIdle ncb=45 accum=Bip01 phase=0 stop=10
                                                            loop=false cb0 interp=1 ctrl=0xFFFFFFFF priority=0
                                                            palette/offsets=0xFFFFFFFF（旧レイアウトは文字列）
```

Python 出力の生値は `docs/evidence/322/kf_values.json`。

## 陰性対照（復元後の再実行を含む）

### (a) 型 1 つを落とす

- Python walker: `NiBoolInterpolator` の処理を外すと
  `files=2457 ok=2368 fail=89`、`unsupported_type:NiBoolInterpolator 89`。
  302 本のうち該当 89 本が FAIL（exit 1）。復元後 `ok=2457 fail=0`。
- Rust host test: `walk.rs` の `NiBoolInterpolator` arm を外すと
  `retail_kf_expansion_walks_all_and_decodes_every_new_type` が FAIL
  （`ascension.kf: walk failed: cannot measure block 102 (NiBoolInterpolator)`）。
  復元後に対象テスト PASS。

### (b) 版判定を外す

- Python walker: 全版を 20.0.0.4 レイアウトで読むように版分岐を外すと
  `files=2457 ok=2448 fail=9`、`eof:NiControllerSequence 9`。
  legacy 9 本が FAIL（exit 1）。復元後 `ok=2457 fail=0`。
- Rust host test: 型付き sequence の version を 20.0.0.4 固定にすると
  `boxtest/idle.kf: legacy NiControllerSequence did not decode` で FAIL。
  復元後に対象テスト PASS。

生ログ: `docs/evidence/322/negative_controls.txt`。

## テスト

```text
cargo test --offline --workspace（OBLIVION_KF_CORPUS=/tmp/opencode/v1027_kf）
  suites=31 passed=215 failed=0
cargo test --offline --workspace（OBLIVION_KF_CORPUS なし、必須ゲート）
  suites=31 passed=215 failed=0
C ABI check（gcc -std=c11，rust/target/debug/libnif_ffi.a）
  nif-ffi C ABI check: all assertions passed
tools/host_tests/run_host_tests.sh --shared（OBLIVION_RUST_SKIP_BUILD=1）
  === HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

- 実データテストは `OBLIVION_KF_CORPUS` 未設定時は既存の retail test と同じく skip する。
- `run_host_tests.sh` は既存 C++ 60 スイートすべて PASSED（`host_tests_summary.txt`）。

## 検証コマンド（commit 前に実行）

```text
$ python3 scripts/precheck.py <変更ファイル>
precheck: OK

$ git diff --check 9ca342bc..HEAD
（出力なし、exit 0）

$ PYTHONPATH=. python3 -m py_compile tools/kf_walker.py
（出力なし、exit 0）

$ git status --short
（意図した変更のみ。一時変更・未追跡の作業ファイルは残さない）
```

## C++ 側から接続可能な範囲（明記）

- **接続済み（既存経路で自動的に効く）**: `nif_parse_controller_manager` /
  `nif_parse_controller_sequence` は Rust の型付き `parse_controller_sequence` を呼ぶため、
  C++ `NIFParser::parseNiControllerManager` / `parseNiControllerSequence` は今回の
  `NiControllerSequence` レガシー版分岐（10.2.0.0 / 10.1.0.106）を C++ 側の変更なしで
  読める。既存 `nif_parse_pos_data` は C ABI 済み。
- **C ABI 済み・C++ 側の API 未実装（今回範囲外）**: `nif_parse_bool_interpolator` /
  `nif_parse_bool_data` / `nif_parse_point3_interpolator` /
  `nif_parse_bspline_transform_interpolator` / `nif_parse_bspline_comp_float_interpolator`
  は `nif_ffi.h` からそのまま呼べる。一方、`app/src/main/cpp/assets/nif_parser.h` に
  対応する `NIFParser` 公開 API は無く、`parseNiKeyframeData` /
  `parseNiKeyframeController` / `parseNiTextKeyExtraData` / `parseNiTransformController` /
  `resolveControllerReferences` は既存どおり stub のまま（変更なし）。
- `.kf` のロード経路・`AnimationPlayer` 結線は引き続き未実装（v1019 S0〜S10 の範囲）。
- `NiBSplineData` / `NiBSplineBasisData` は長さ計測のみのままで、型付き decode や
  B スプライン評価式（compact 値展開・基底評価）は実装していない（後段）。

## 未確認

- `NiBSplineCompFloatInterpolator` / `NiBSplineTransformInterpolator` の B スプライン
  数値評価式（v1011 §5 で未確定。本次は型付き decode と長さ計測のみ）。
- C++ `NIFParser` 側の新 API 結線と `.kf` ロード・再生（v1019 U1 本体の別作業）。
- 実機での動作（本変更はパーサ/FFI のみで、実機ロード経路は未変更）。
- 10.1.0.106 未満の旧 NiSequence の型付き decode（出荷 .kf 0 本、v1027 の 9 本にも
  含まれない。walker は計測可能）。
- `NiBoolTimelineInterpolator` など v1027 に無い型の実装（禁止範囲のため未着手）。
