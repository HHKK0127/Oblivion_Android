# #331 INGR / ALCH / KEYM の Value s32 実装 証跡

正典: `tmp/re/v1028_esm_decider_loader.md` §3 / `tmp/re/v1028_esm_decider_loader.tsv`（point 3a / 3b）。

## 変更内容

- `app/src/main/cpp/assets/esm_reader.h`
  - `IngredientData::value` / `AlchemyData::value` / `KeyData::value` を `uint32_t` から `int32_t` へ変更。
  - KEYM のコメントを `Value s32 @0` に更新（INGR/ALCH は既に `Value s32 @0`）。
- `app/src/main/cpp/assets/esm_reader.cpp`
  - `decodeIngredient` / `decodeAlchemy` の ENIT Value 読み出しを `readU32` から `readI32` へ変更（raw 32-bit をそのまま読む点は不変）。
  - `decodeKey` は既に `readI32`（変更なし）。
- `app/src/main/cpp/tests/value_s32_decode_tests.{h,cpp}`（新規）
  - 合成 ESM で INGR ENIT `-5` / `INT32_MIN` / `42`、ALCH ENIT `-1` / `7`、KEYM DATA `-1234` / `3` を復号し、負値が signed int32 として解釈されることを検証（負値は `int64_t` 比較で u32 なら 4294967291 / 4294967295 / 2147483648 となり落ちる）。
- テスト登録: `tools/host_tests/host_runner_main.cpp`、`tools/host_tests/run_host_tests.sh`、`app/src/main/cpp/CMakeLists.txt`、`tools/host_tests/README.md`。

## 実行コマンドと結果

```text
$ OBLIVION_RUST_DIR=/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/rust \
  OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_HOST_JOBS=12 \
  bash tools/host_tests/run_host_tests.sh
EXIT=0
SUITE RESULT: ValueS32DecodeTests PASSED (Total: 16 | Pass: 16 | Fail: 0)
SUITE RESULT: EsmLayoutTests PASSED (Total: 405 | Pass: 405 | Fail: 0)
SUITE RESULT: EsmBehaviorTests PASSED
62 suites PASSED / 0 FAILED / 0 INCONCLUSIVE
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

ログ: `docs/evidence/331/host_tests.log`

## 陰性対照（u32 解釈に戻す）

`esm_reader.h` の 3 フィールドを `uint32_t`、`decodeIngredient` / `decodeAlchemy` を `readU32` に戻して
（`decodeKey` も `uint32_t` フィールドへ戻る）同一コマンドを実行。負値 4 件（INGR -5 / INT32_MIN、
ALCH -1、KEYM -1234）が落ち、既存レイアウトテストは緑のまま。

```text
$ ... bash tools/host_tests/run_host_tests.sh
EXIT=1
[ValueS32DecodeTests] 12/16 passed in 0.3 ms
SUITE RESULT: ValueS32DecodeTests FAILED (Total: 16 | Pass: 12 | Fail: 4)
SUITE RESULT: EsmLayoutTests PASSED
=== HOST RUNNER: FAILED (1 suite(s) failed, 0 suite(s) inconclusive) ===
```

ログ: `docs/evidence/331/host_tests_negative_control_u32.log`

## その他ゲート

```text
$ python3 scripts/precheck.py <変更 8 ファイル>
precheck: OK
EXIT=0
```

ログ: `docs/evidence/331/precheck.log`

```text
$ bash scripts/syntax_check_ui.sh
syntax_check_ui: OK (8 device-only TU(s))
EXIT=0
```

ログ: `docs/evidence/331/syntax_check.log`

```text
$ git diff --check
EXIT=0（出力なし）
```

ログ: `docs/evidence/331/diff_check.log`

## 未確認

- 実機確認は未実施（本タスクはホストテスト・自己検証まで）。
- 既存 ESM データの Value は非負（INGR 0..300 / ALCH 0..1055 / KEYM 全部 0）のため、負値の検証は合成レコードのみ。
