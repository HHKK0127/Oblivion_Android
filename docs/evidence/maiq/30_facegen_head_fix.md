# #341（#A）FaceGen 頭部未描画の切り分け・修正（device: emulator、2026-12-21）

- 環境: `emulator-5554`（`Pixel_API34` / x86_64 / `wm size` 1920x1200 / density 240 / rotation 0）。実機 `G0011K0602760BPN` は `adb devices` に表示されるが未使用（実機受入の代替ではない）。
- before: 現行 master 系 APK（md5 `a8d6fcf92bb7487b4bfccdafd8b8d70e`）の `docs/evidence/maiq/README.md` の証跡。M'aiq は頭部なしの T ポーズ（`10_maiq_body_headless_tpose.png`）。
- after: 修正ブランチ `341-facegen-head`（commit `d027239d36d567e3598a91398b7ba0187493eff1`）の APK（md5 `e7b1b0b5a30034c0b50126ac1df8b527`、134,148,967 B、sha256 `47279bbf6eed7a1b66edb66d0c516c2fc88b152073eb4f373833507b6d43452c`）。
  - ビルド: `gradlew.bat :app:assembleDebug -Pandroid.injected.build.abi=x86_64 -Poblivion.rust.dir=C:/Users/hiroki.kogarumai/Oblivion_Android/rust -Poblivion.rust.offline=true --console=plain` → `BUILD SUCCESSFUL in 3m 27s`（39 actionable tasks: 6 executed, 33 up-to-date）。
  - install: `adb -s emulator-5554 install -r -t <app-debug.apk>` → `Success`。端末側 `/data/app/.../base.apk` の md5 も `e7b1b0b5a30034c0b50126ac1df8b527`（env: `30_facegen_head_fix_env.txt`）。

## 原因（切り分け結果）

- 症状: 現行 master APK では M'aiq・Vajhira とも `facegen head:` ログが出ず、`renderNpcMeshes` は体パーツのみだった（M'aiq: `drawn=1 parts=5` / Vajhira 近傍: `drawn=3 parts=14`）。
- ホスト診断（`ESMManager` 実 ESM から `createNPCFromESM(0x000C47EC)`）: `headParts=9`、slot0 active、`headPath=meshes/characters/khajiit/headkhajiit.nif` を構築。ESM 読込・`buildNpcHeadPartSpecs` は正常。
- Android 実行時の計測ログ（一時 DIAG）: `Renderer::render()` の `facegenHeadParts` ループは入っており `parts=9 active=8 headPath=...headkhajiit.nif` だが、`loadNpcHeadPart` の成功ログ（`facegen head:` / パーツロード）が一切出ない。
- 原因（コード）: `renderer.cpp:6386` は `facegen::loadNpcHeadPart(*assetManager, part.spec, npc->facegenCoefficients, part)` と、**`part.spec` を `spec` 引数に、`part` を `out` 引数に同じオブジェクトで渡す**。`facegen_head.cpp:64` 冒頭の
  `out = HeadPartRuntime{}; out.spec = spec;`
  が `out` をリセットした時点で別名 `spec`（`part.spec`）も空になり、直後の `if (spec.modelPath.empty()) return false;` で全スロットが失敗していた。
- 既存ホストテスト（`facegen_sidecar_tests.cpp:1647`）は `spec` と `rt` を別オブジェクトで渡していたため、この別名呼び出しを検出できなかった。
- 回帰の導入点: `e1825755`（#288）で `facegenHeadParts` 経路が追加され、旧 `facegenHeadPath` 単独経路を置き換えた。`e76504f1` では Vajhira の頭部描画が成功していた（比較: `docs/evidence/288/emulator_before_after/10_old_before.png`（旧 APK、頭部なし）と `20_new_after.png`（e76504f1、Khajiit 頭部あり））。

## 修正

- commit `d027239d` `fix(facegen): #341 copy HeadPartSpec before clearing runtime`（コード差分: 2 files changed, 20 insertions(+), 4 deletions(-)）。なお worktree の pre-commit hook が `docs/todo.md` を空 export して混入したため、続く commit `129cfae1` で base `bde02ea1` の内容へ復元した。ブランチ正味差分 `bde02ea1..HEAD` の `docs/todo.md` 差分は 0。
- `app/src/main/cpp/character/facegen_head.cpp`: `loadNpcHeadPart` 冒頭で `const HeadPartSpec specCopy = spec;` を **`out` リセット前**にコピーし、`out.spec = specCopy;` として以後は `out.spec` を参照する。
- `app/src/main/cpp/tests/facegen_sidecar_tests.cpp`: 別名呼び出しの回帰テストを追加。
  `facegen::HeadPartRuntime aliased; aliased.spec = khajiitMaleHeadSpecs[0]; loadNpcHeadPart(assets, aliased.spec, vajhiraCombined, aliased);`
  記録名: `#341 head slot0 loads with aliased spec/out`。
- 切り分け用の一時 DIAG ログ（`npc_manager.cpp` / `renderer.cpp` / `facegen_head.cpp`）は修正コミットに含めていない。

## 検証

### ホスト

- `python3 scripts/precheck.py` → `precheck: OK`（rc=0）。
- host runner（`OBLIVION_DATA_DIR` = 実 Oblivion Data）: `FaceGenSidecarTests` は
  `Total: 169 | Pass: 169 | Fail: 0`（修正前 168 件 → 追加 1 件、全件 PASS）。
- 同回の全 suite は 1 suite FAIL: `SurfaceRebuildTests` 24/25。失敗は
  `negative control 1: deferred path needs multiple bounded frames`（`deferred max frame <= 7.0ms` のタイミング条件）。
  未変更ソースの単体実行でも 5 回中 4 回再現（`deferred max frame` = 7.21 / 7.46 / 7.90 / 9.98 ms、1 回のみ 7.00 ms で PASS）。
  #341 の差分とは無関係な既存のタイミングフレークとして記録する（ALL GREEN とは書かない）。

### エミュレータ after（`device: emulator`）

- M'aiq 近傍へ移動（`moverel 131100 10937` → `playerpos` で `X=133148 Y=6472 Z=12985`、M'aiq 配置 `(133148.3, 6468.5, 12984.6)`）:
  - `facegen head: mesh=1501 egm=1820 modes=50 applied_verts=1501 changed_verts=1469 max_delta=1.861477 path=meshes/characters/khajiit/headkhajiit.nif`
  - `facegen head part` slot 1,3,4,5,6,7,8 をロード、`renderNpcMeshes: candidates=163 drawn=1 parts=13 egt_tex_parts=2 fallback_tex_parts=6`（体 5 + 頭部 8 = 13）。
  - 撮影: `31_after_fix_maiq_head.png`（M'aiq 全身、頭部あり。T ポーズは #343 の別件）。
- 細胞 `10 2` へ `teleportcell 10 2`:
  - Khajiit / Imperial / Argonian の頭部がロードされ、`facegen head:` が 4 件（`headkhajiit.nif`、`headhuman.nif` ×2、`headargonian.nif`）、`renderNpcMeshes: candidates=163 drawn=4 parts=49 egt_tex_parts=7 fallback_tex_parts=24`。
  - 撮影: `32_after_fix_cell10_heads.png`（複数 NPC の頭部が描画）。
- ログ抜粋: `30_facegen_head_fix_log.txt`（98 行、logcat 全体から関連行のみ）。

## 証跡ファイル（追加）

| ファイル | 内容 |
|---|---|
| `30_facegen_head_fix.md` | 本ファイル（切り分け・修正・検証） |
| `30_facegen_head_fix_log.txt` | 修正 APK 実行時の `facegen head:` / `facegen texture:` / `renderNpcMeshes` / console ログ抜粋 |
| `30_facegen_head_fix_env.txt` | 端末・wm size/density/rotation・端末 APK md5・画像サイズ |
| `31_after_fix_maiq_head.png` | M'aiq の頭部描画 after（1920×1200） |
| `32_after_fix_cell10_heads.png` | 細胞 10 2 の複数種族頭部描画 after（1920×1200） |

既存の before 証跡: `10_maiq_body_headless_tpose.png`（#340）、Vajhira 比較: `docs/evidence/288/emulator_before_after/10_old_before.png` / `20_new_after.png`。
