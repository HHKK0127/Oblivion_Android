# public 復帰手順書（履歴から実データを除去して公開する）

2026-12-24 作成。裁定 32（`docs/evidence/325/README.md`）の 7 手順を、実行可能な粒度まで展開したもの。
**この手順書は実行しない。** 実行は全セッション停止と人間の明示承認のうえで行う。

## 0. 前提と危険性（先に読む）

- 本手順は **履歴書き換え（filter-repo）と force push** を行う。AGENTS.md の「main への force push 禁止」に触れるため、人間の明示承認が必須。
- `38254575`（2026-08-21）以降の **全 commit SHA が変わる**。`docs/evidence/**`・`tmp/re/**`・`STATE.md`・tsumugi note の SHA 参照（例: `677d6dd8`）は広範囲に失効する。
- **並行セッションと worktree をすべて止める**。force push 後、既存の worktree / clone は旧履歴を掴んだままになる。
- 失敗時の復旧は「事前に取った bundle / mirror clone」からのみ可能。バックアップを最優先で取る。

## 1. 除去スコープの決定（人間が決める）

現状（2026-12-24 実測）:

```text
パス                                          現行 tree  履歴
app/src/main/assets/meshes                    0          extracted 2155（NIF 1546 / KF 609）
textures_extracted                            0          extracted 5（DDS）
app/src/main/assets/fonts                     17         tree に現存（Bethesda 由来の .fnt）
docs/evidence/fixtures                        217        tree に現存（nif 210 / havok 3 / minimal 4）
  docs/evidence/fixtures/nif/cover 等          —          抽出 NIF（Bethesda メッシュ由来）
scripts/data/content_guard_history_baseline.tsv  2162 行  extracted 2160 + fixture 1 + ヘッダ
```

- **最小（runbook どおり）**: `app/src/main/assets/meshes` と `textures_extracted` のみ除去。`fixtures` 217 と `fonts` 17 は公開履歴に残る。
- **拡大**: Bethesda 由来を全部除くなら `app/src/main/assets/fonts` と `docs/evidence/fixtures/nif`・`docs/evidence/fixtures/havok` も対象に加える（`minimal.*` は自作 fixture なので残せる）。README の法的注意書き（再配布しない）と一致させるなら拡大側。

> スコープは未確定。ここを決めてから §2 へ進む。

## 2. 事前準備（停止とバックアップ）

```bash
# (a) 全 worktree の一覧（force push 後に再作成が必要）
git worktree list

# (b) 全セッション停止を人間が確認（他 opencode セッション / ビルド / push を止める）

# (c) バックアップ（どちらも取る）
git bundle create /tmp/oblivion_all_$(date +%Y%m%d).bundle --all
git clone --mirror git@github.com:HHKK0127/Oblivion_Android.git /tmp/oblivion_mirror.git

# (d) 作業用 fresh clone（filter-repo は fresh clone 前提。--force は使わない）
git clone /tmp/oblivion_mirror.git /tmp/oblivion_purge
cd /tmp/oblivion_purge
```

## 3. 履歴から実データを除去

```bash
# 最小スコープ
git filter-repo \
  --path app/src/main/assets/meshes \
  --path textures_extracted \
  --invert-paths

# 拡大スコープ（§1 で「全部」を選んだ場合のみ追加）
#   --path app/src/main/assets/fonts \
#   --path docs/evidence/fixtures/nif \
#   --path docs/evidence/fixtures/havok \
#   --invert-paths
```

`git-filter-repo` は `~/.local/bin/git-filter-repo`（導入済み）。実行後 `origin` remote は外れる。

## 4. 除去の検証（ローカル）

```bash
# 禁止拡張子 blob が履歴に残っていないこと
git rev-list --objects --all \
  | grep -E '\.(nif|kf|dds|fnt)$' || echo "no forbidden blobs"

# スコープ内パスが履歴に残っていないこと
git log --all --oneline -- app/src/main/assets/meshes textures_extracted | head

# リポジトリの整合（オブジェクト破損なし）
git fsck --full
```

`python3 scripts/content_guard.py --history` は `scripts/data/content_guard_history_baseline.tsv`（旧 2162 行）に対する部分集合判定なので、**除去後はベースラインを再生成**してから回す（旧ベースラインのままだと、消えた blob を「未登録」ではなく「基準外」として扱う可能性がある）。再生成手順は `scripts/content_guard.py --help` と `docs/evidence/325/summary.md` を参照。

## 5. force push（全 refs）

```bash
git remote add origin git@github.com:HHKK0127/Oblivion_Android.git
git push --force origin --all
git push --force origin --tags
```

## 6. worktree / clone の再作成

```bash
# 旧 worktree をすべて削除（作業ツリーの未コミット変更は先に退避）
# 例: git worktree remove <path>   （または --force）
# 以後、必要な worktree を作り直す
git worktree add -b <branch> <path> <base>
```

- 39 worktree（2026-12-24 時点）を再作成するか、破棄するかを人間が決める。
- 各 clone / worktree は `git fetch --prune` ではなく **作り直す**（旧 SHA を掴んだままだと push 事故になる）。

## 7. docs への注記

- `docs/evidence/325/README.md` と `history_extracted.md` に「§3 で除去したため、記載の commit SHA（`38254575` 以降）は失効した」旨を追記する。
- `STATE.md` に日付節を 1 つ足し、実施日・除去スコープ・新 HEAD SHA・失効範囲を記録する。
- tsumugi `#325` に実施 note を追記する。

## 8. 可視性を public に戻す（最後）

```bash
gh repo edit HHKK0127/Oblivion_Android --visibility public --accept-visibility-change-consequences
gh repo view HHKK0127/Oblivion_Android --json visibility,isPrivate
curl -s -o /dev/null -w "%{http_code}\n" https://github.com/HHKK0127/Oblivion_Android   # 200 を確認
```

**§4 の検証が通るまで §8 を実行しない**（runbook 手順 7）。

## 9. ロールバック

- 公開後に問題が見つかった場合は `gh repo edit --visibility private` で即 private に戻す。
- 履歴を旧に戻す必要がある場合のみ、§2(c) の bundle / mirror から復元する（force push で再上書き）。

## 10. チェックリスト

```text
[ ] 全セッション / ビルド / push を停止した
[ ] bundle と mirror clone を取った
[ ] fresh clone で filter-repo を実行した
[ ] git rev-list --objects --all に禁止拡張子が 0 件
[ ] git fsck --full がクリーン
[ ] content_guard のベースラインを再生成して --history が PASS
[ ] force push --all / --tags を実行した
[ ] worktree / clone を再作成した
[ ] docs / STATE / tsumugi に SHA 失効を記録した
[ ] 可視性を public にし、未認証アクセスが 200 を返す
```

## 未確定

- 除去スコープ（最小 / 拡大）— §1、人間が決める。
- 39 worktree の再作成 or 破棄。
- `content_guard` ベースラインの再生成方法（除去後の期待値）。
