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

## 裁定32: private 化・凍結ベースライン（2026-12-21）

- GitHub `HHKK0127/Oblivion_Android` を 2026-12-21 に private 化。確認（`gh repo view HHKK0127/Oblivion_Android --json nameWithOwner,visibility,isPrivate,url`）: `{"isPrivate":true,"nameWithOwner":"HHKK0127/Oblivion_Android","url":"https://github.com/HHKK0127/Oblivion_Android","visibility":"PRIVATE"}`（`private_visibility.log`）。
- 履歴の書き換えは行わない（裁定32）。extracted 2160 件は履歴に残るが private 化で露出は停止。公開に戻す場合の purge runbook（`git filter-repo --path app/src/main/assets/meshes --path textures_extracted --invert-paths`、force-push、worktree/clone 再作成、SHA 失効注記）は `docs/evidence/325/README.md`。private 化日・判断・README 法的注意書きとの不一致を `docs/evidence/325/history_extracted.md` に追記。
- `scripts/data/content_guard_history_baseline.tsv`: 2161 データ行（extracted 2160 + 分類済み fixture 1 `app/src/main/assets/meshes/test_cube.nif`）、列 `path, blob_sha256, first_commit, delete_commit, category`。
- `scripts/content_guard.py --history`: 履歴の禁止拡張子 blob（2161 件）が baseline の部分集合（path+blob_sha256）であることのみ判定。baseline に無い blob は FAIL、履歴は書き換えない。
- 履歴検査の限定（弱めた範囲の明示）: 旧実装は履歴の画像 allowlist と 2 MB 超バイナリも検査しており、実走査で 147 path（history image not in allowlist 129、history image allowlist mismatch 27、history binary over 2 MB 9 = 旧ビルド成果物 `.o`/`.ninja_deps` と `java_pid35568.hprof`）が FAIL した。裁定32の `--history` 判定定義「履歴の禁止拡張子 blob が baseline の部分集合」に合わせ、`--history` は禁止拡張子 baseline 部分集合のみを判定するよう限定した。通常検査（追跡/ステージ済みの画像 allowlist と 2 MB 超バイナリ）は維持。

### 検証（裁定32）

- `python3 scripts/content_guard.py` → `content_guard: OK (6235 tracked path(s), 0 staged path(s), 434 allowlist row(s))`（`positive.log`）
- `python3 scripts/test_content_guard.py` → `CONTENT GUARD CONTROLS: ALL PASS`（`test_content_guard.log`。既存 4 種 + staged PNG、履歴 3 種: baseline covered / unlisted `.nif` / same-path new blob）
- `python3 scripts/content_guard.py --history`（Windows Python + Windows Git で main リポジトリ全 refs 走査）→ `content_guard --history: OK (47182 reachable object entries, 2161 forbidden-extension blob(s), 2161 baseline row(s))`（`history_baseline.log`）
- `python3 scripts/precheck.py`（変更ファイル）→ OK、`git diff --check` → rc=0
- ホストテスト: branch worktree で `tools/host_tests/run_host_tests.sh` を実行 → `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`（65 suites PASSED / 0 FAILED、Content guard `content_guard: OK (6235 tracked path(s), 0 staged path(s), 434 allowlist row(s))`、`CONTENT GUARD CONTROLS: ALL PASS`）
