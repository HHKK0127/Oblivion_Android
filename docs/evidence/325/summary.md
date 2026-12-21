# #325 T-1 content guard（裁定 29 の 2 層 allowlist）

## 実装

- `scripts/data/content_guard_allowlist.tsv`: 434 画像（`tier=verified` 140 / `tier=legacy` 294）。列は裁定 29 固定:
  `path, sha256, size_bytes, tier, commit_added, device, apk_md5, reason, approved_by`。
- `commit_added`: `git log --all --diff-filter=A --name-only -- docs/evidence` の一括走査で全 434 件が各 1 件取得でき、`git log --all --diff-filter=R -M --name-status -- docs/evidence` で画像の rename が 0 件であることを確認した（`docs/evidence/225/after_hair.png` と `docs/evidence/288/emulator_acceptance/run1/11_chargen.png` は個別の `--follow` 実行でも一致）。
- verified 140 = `288/emulator_acceptance` 107 + `288/emulator_before_after` 5 + `306` 18 + `313/emulator` 8 + `313/negative_controls` 2。端末・APK md5・手順・出典を各証跡から転記。
- legacy 294 = 残余 32 ディレクトリ。`reason` は `legacy: 撮影時に APK md5 未記録 (commit_added=<hash>)`、device/apk_md5 は空。
- `scripts/content_guard.py`: 通常モードで追跡ファイル + ステージ済みを検査し、(a) 許可リストと完全一致しない画像、(b) 禁止拡張子、(c) 2 MB 超バイナリを FAIL。`--history` は `git rev-list --objects --all` で履歴を検査し、禁止拡張子の非許可リスト履歴を検出した時点で件数・パスを出して停止（履歴は書き換えない）。tier 必須項目（verified は device/apk_md5/reason/commit_added、legacy は reason の marker + commit_added）を検証。
- CI 組み込み: `tools/host_tests/run_host_tests.sh` の `Original artifacts` 後に `Content guard` グループを追加。`--history` は重いので手動実行に分離。
- 既存成果物の扱い: `app/src/main/assets/audio/**` と `.gitignore` の fixture 例外（`docs/evidence/fixtures/**`, `docs/evidence/*/fixture*.esm`）は禁止拡張子検査の除外。production assets (`app/src/main/assets/**`, `app/src/main/res/**`, `app/src/main/cpp/third_party/**`) は画像 allowlist と 2 MB 超バイナリ検査の対象外。

## 検証

- `python3 scripts/content_guard.py` → `content_guard: OK (6122 tracked path(s), 0 staged path(s), 434 allowlist row(s))`（`positive.log`）
- `python3 scripts/test_content_guard.py` → `CONTENT GUARD CONTROLS: ALL PASS`（`test_content_guard.log`）
  - 陰性対照 4 種: ダミー `.bsa` 一時 commit / 許可リスト外 PNG / 許可済み PNG バイト改変 / verified の apk_md5 空欄
  - 追加: ステージ済みのみの許可リスト外 PNG
- `python3 scripts/precheck.py <changed files>` → OK、`git diff --check` → exit 0
- `--history` 走査 (`docs/evidence/325/history.log`):
  - 停止条件該当: `content_guard --history: FAILED: 2161 forbidden-extension path(s) in history (stopped; history not rewritten)`
  - 内訳: `.nif` 1547 / `.kf` 609 / `.dds` 5（`app/src` 2156、`textures_extracted/textures` 5）
  - 履歴の書き換え・ファイル削除は行っていない。許可リスト外の履歴が存在するため、#325 はここで停止し裁定待ち。

## 未確認

- 履歴混入 2161 件の扱い（削除不要 / 履歴書き換え禁止のため裁定待ち）。
- ホストテスト全体の CI 結果は push 後に確認する（#325 は未 merge・未 push）。
- 実機・エミュレータ確認は対象外（スクリプト検査のみ）。

## 裁定31 分類結果（停止）

- 2161 件を分類: fixture 1（`test_cube.nif`）、extracted 2160（NIF 1546 / KF 609 / DDS 5、合計 270,833,558 B）、other 0。
- extracted 2160 件のパス・blob_sha256・導入 commit・削除 commit は `docs/evidence/325/history_extracted.md` に保存。
- 停止条件「extracted 1 件以上・処遇未定」に該当したため、baseline TSV / content_guard.py --history の変更・merge・push は未実施で停止。
