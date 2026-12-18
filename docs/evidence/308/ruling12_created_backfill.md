# 裁定 12 ledger `created` follow 補正ログ

計測日: 2026-12-18。対象 `tmp/re/_ids/ledger.tsv`（824 行）。CI ゲート: `a0922c3b`（確認後 commit）。

## 実施

- 改名 96 件（idmap の `old_filename` 存在かつ old!=new: legacy 5 / split 25 / collision 13 / zero_pad 53）を特定。
- 96 件は rename 連鎖を idmap で遡り、旧 path の初出 commit の author date を `git log -n 20000 --reverse --format=%x1e%aI --name-only --no-renames -- tmp/re` のバッチから取得して `created` を置換（実測サンプル: `git log --follow --diff-filter=A --format=%aI -- tmp/re/v075a_findings.md` = `2026-11-12T11:32:48+09:00` と一致）。
- 非改名 728 件は現状の `created` を維持。列 `created_src` を追加し、`follow` / `direct` / `fallback` を記録。
- 結果: `id, filename, kind, state, owner, alias_of, created, created_src` の 8 列、824 行。
  - `created_src`: follow=96 / direct=728 / fallback=0
  - 欠落 0 / ISO 8601 形式不正 0 / 未来日時 0（`2026-12-18T03:39:53Z` 基準）。

## 分布（日付ごと件数、上位）

```text
date         before  after
2026-11-12     205    285
2026-12-18     186     90
2026-11-17     105    106
2026-12-08      42     46
2026-12-09      37     38
2026-11-15      36     36
2026-11-20      34     34
2026-11-18      24     24
```

- rename 日（2026-12-18）への集中は 186 → 90 に減少し、旧作成分（11-12 等）へ復帰。fallback 0 で未解決なし。
- 台帳他列・corpus 本文・next.txt は不変更。
