# #330 LIGH 24 B tail as Falloff / FOV

Branch: `330-ligh-falloff-fov` (base `18189bf8`).
Source of truth: `tmp/re/v1028_esm_decider_loader.md` / `.tsv`
(loader `0x4B0D10` -> `0x46BDA0` -> defaults `0x4B0EA0..0x4B0ECA`).

## 変更

- `app/src/main/cpp/assets/esm_reader.cpp` `ESMFile::decodeLight`:
  24 B DATA branch reads `@16` as Falloff f32 and `@20` as FOV f32; each 0 is
  replaced by the loader default (1.0 / 90.0). The 32 B branch is unchanged:
  `@16/@20` Falloff/FOV, `@24` Value (TESValueForm), `@28` Weight
  (TESWeightForm).
- `app/src/main/cpp/assets/esm_reader.h` `LightData`: comments updated from
  the old `[inferred]` UESP layout to the confirmed loader layout.
- `app/src/main/cpp/tests/esm_layout_tests.cpp`: keeps the real-ESM checks
  (0x000948E5 -> 0.6 / 100.0, 0x000CA213 -> 1.0 / 90.0 with value=weight=0)
  and adds a synthetic 24 B record whose DATA is the leading 24 bytes of
  0x000948E5 (v1028 negative-control values). Its non-zero tail must decode
  as Falloff 0.6 / FOV 100.0 with Value 0 / Weight 0.

## 検証

### 関連 suite (EsmLayoutTests, real ESM + synthetic 24 B)

Compiled `esm_layout_tests.cpp` + `esm_reader.cpp` with the host runner's
`DEFINES`/`INCLUDES` from `tools/host_tests/run_host_tests.sh`, linked with
the Rust FFI archives and `quest_record.cpp` / `condition_system.cpp`.

Command: `OBLIVION_TEST_ESM=/mnt/d/re/Oblivion.esm /tmp/opencode/esm_layout_driver`

Result: `exit=0`, `Total: 408 | Pass: 408 | Fail: 0`, including:

```text
PASS LIGH 0x000948E5 found
PASS LIGH Falloff at DATA+16 0.600000
PASS LIGH FOV at DATA+20 100.000000
PASS LIGH Value at DATA+24 0
PASS LIGH Weight at DATA+28 0.000000
PASS LIGH 0x000CA213 found
PASS LIGH 24B Value/Weight + default Falloff/FOV 1.000000/90.000000
PASS LIGH synthetic 24B parses
PASS LIGH synthetic 24B record found
PASS LIGH 24B tail reads Falloff/FOV, not Value/Weight 0.600000/100.000000 value=0 weight=0.000000
```

Log: `esm_layout_ligh_fixed.log`.

### 陰性対照 (旧 `[inferred]` 実装)

Temporarily restored the old 24 B branch
(`light.value = readU32(d + 16); std::memcpy(&light.weight, d + 20, 4);`),
rebuilt the same focused driver, and ran it against the same ESM.

Result: `exit=1`, `Total: 408 | Pass: 407 | Fail: 1`:

```text
FAIL LIGH 24B tail reads Falloff/FOV, not Value/Weight 1.000000/90.000000 value=1058642330 weight=100.000000
FAILED: LIGH 24B tail reads Falloff/FOV, not Value/Weight (1.000000/90.000000 value=1058642330 weight=100.000000)
```

Log: `negative_control_old_inferred.log`.

### Full host test runner

Command: `OBLIVION_ALLOW_WSL=1 OBLIVION_HOST_JOBS=8 bash tools/host_tests/run_host_tests.sh`

Result: `exit=0`; 62 suites PASSED, `EsmLayoutTests` 408/408,
`=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`.

Log: `host_tests_full.log`.

### Other checks

- `bash scripts/syntax_check_ui.sh`: `syntax_check_ui: OK (8 device-only TU(s))`
  (`syntax_check_ui.log`).
- `python3 scripts/precheck.py`: OK (`precheck.log`).
- `git diff --check`: exit 0 (`git_diff_check.log`).

## 未確認

- 実機 / エミュレータでの描画確認は未実施 (本チケットはデコード修正のみ)。
