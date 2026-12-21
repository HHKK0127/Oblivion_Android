# #325 証跡・履歴運用 runbook（裁定32）

## 状態（2026-12-21）

- GitHub `HHKK0127/Oblivion_Android` を private 化した。確認出力は `docs/evidence/325/private_visibility.log`（`"isPrivate":true`, `"visibility":"PRIVATE"`）。
- 履歴の書き換えは行わない。履歴には Bethesda 実データ（extracted）2160 件（NIF 1546 / KF 609 / DDS 5、合計 270,833,558 B）が残るが、private 化により公開露出は停止している。書き換えると `38254575`（2026-08-21）以降の commit SHA がすべて変わり、evidence と vNNN 文書の参照が広範囲に失効するため。
- 履歴混入の分類と SHA 一覧は `docs/evidence/325/history_extracted.md`、詳細な分類結果は `docs/evidence/325/summary.md`。
- `--history` は `scripts/data/content_guard_history_baseline.tsv`（extracted 2160 + fixture 1 = 2161 行）に対する部分集合判定。ベースラインに無い禁止拡張子 blob が出た時点で FAIL。履歴は書き換えない。
- `--history` は重いため CI の常時ジョブにせず、手動実行（`python3 scripts/content_guard.py --history`）または定期実行に分ける。
- README の法的注意書き（再配布しない / No commercial distribution, Not licensed for commercial use or redistribution）と、履歴に実ゲームデータ 2160 件が残っている実態は一致しない（記録のみ、README は変更しない）。

## public に戻す場合の runbook（順序厳守）

1. 事前作業: 全作業を停止し、全 worktree と clone の一覧を取る。履歴書き換えは破壊的であるため、作業用の fresh clone で実施する。
2. 履歴からゲームデータを除去する:
   ```
   git filter-repo --path app/src/main/assets/meshes --path textures_extracted --invert-paths
   ```
3. force-push で全 refs を更新する（例: `git push --force --all`、`git push --force --tags`）。
4. 全 worktree と clone を再作成する。古い複製や作業コピーを残さない。
5. docs に「commit SHA 参照が失効した」旨を注記する（vNNN 文書・evidence の SHA は旧履歴を指す）。
6. 公開前に `python3 scripts/content_guard.py --history` 等で禁止拡張子 blob が履歴に残っていないことを確認する（`git rev-list --objects --all` に `.nif` / `.kf` / `.dds` 等が 0 件）。
7. 上記が完了するまで GitHub の可視性を public に戻さない。

注意: この runbook は「public に戻す前」に実施する。private 状態で履歴を書き換えない現行判断（裁定32）と、履歴を消してから公開する順序を混同しない。
