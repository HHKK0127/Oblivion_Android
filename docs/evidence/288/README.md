# #288 FaceGen 保持と適用

計測日: 2026-12-16。根拠: `tmp/re/v928_facegen_struct.md`、`tmp/re/v937_si_ctl.md`、`tmp/re/v938_egm_targets.md`、`docs/evidence/295/facegen_arrays.md`、`docs/evidence/288/filename_rule.md`。

## 実装内容

- `assets/esm_reader.h` / `.cpp`
  - `NPCData` に固定長 `fggs[50]` / `fgga[30]` / `fgts[50]`（`std::array<float, N>`）と `hasFggs/hasFgga/hasFgts` を追加。
  - `decodeNPC` が FGGS/FGGA/FGTS の実バイト長（200/120/200 B）を確認し f32 LE を固定配列へ格納（既存 `FaceGenBlob` の length/SHA-1 検証は維持）。
  - FNAM は既存 `faceRace`（u16）のまま固定長で保持。
- `character/facegen_sidecar.h` / `.cpp`
  - `sidecarPathForNif(X.nif, ext)` で `.egm/.egt/.tri` を生成（§1.2 ファイル名規則）。
  - `parseEgm`（FREGM002、V/S/A、64 B + 80*(4+V*6)）、`parseEgt`（FREGT003、R/C/S/A、64 B + モード*(4+R*C*3)）、`parseTri`（FRTRI003、V/T/Q/…/K、V+K 頂点・T 三角形・Q 四角形）を実装。
  - `loadSidecars` が AssetManager 経由で NIF パスのサイドカーを解決（無い形式はエラーにしない）。
  - `applyEgm`: `vertex += s16_delta * mode_scale * coeff`（sym 50 → asym 30）。`applyEgt`: RGB 画素へ `s8_delta * mode_scale * coeff`。
- host テスト `tests/facegen_sidecar_tests.*` を追加し、`run_host_tests.sh` / `host_runner_main.cpp` / `CMakeLists.txt` に登録。

## 検証（受入）

実行: `TMPDIR=/tmp/opencode/host_288b OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh`

- `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped) ===`
- `FaceGenSidecarTests`: `Total: 39 | Pass: 39 | Fail: 0`
- 実 ESM: FGGS/FGGA/FGTS を 2482/2482 で固定長保持、Abhuki/Amusei/Adamus の先頭 3 要素と FNAM を v928 実測値と照合。
- 実 Meshes BSA: `EGM 141 / EGT 20 / TRI 85` 件、Imperial `headhuman` は EGM 1736/50/30、EGT 256×256/50/0 (v081)、TRI V=1275/T=2402/K=461/Md=36/Ms=6、Khajiit `headkhajiit` は EGM/TRI 双方 1820 頂点。
- 決定性: Adamus の実 FGGS/FGGA で Imperial TRI の 1736 頂点へ 2 回適用して完全一致。
- スライダ 0: 全係数 0 で EGM 適用前の頂点と完全一致（EGT も全 0 で不変）。
- 欠落サイドカー（存在しない NIF）はエラーにならない。
- 注: TRI のラベル/テクスチャ座標/Md/Ms の本体適用は AI レーン（v942）の結果で別途精緻化する範囲。今回はヘッダ・頂点・トポロジの対象メッシュ適用まで。

## 注記（v1012 残段以降との関係）

- この README は初回実装時点（`FaceGenSidecarTests` 39 件、EGT RGB インターリーブ、全モード適用）の記録。現行実装は `tmp/re/v1012_facegen_stages.md` に従い、EGT 3 チャンネル平面・face 先頭 30 モード clamp・`ftol(*256)` i32 累積→`/65536`→4 成分 RGBA8（4 成分目 float=0→alpha 127）、TRI Md/Ms、S2 si.ctl 更新、head[1..8] スロット別サイドカーを実装済み。
- 最新の検証結果は `docs/evidence/288/v1012_residual_report.md` と `v1012_residual_*.log` を参照。
