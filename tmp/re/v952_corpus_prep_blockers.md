id: v952
title: v952 — corpus 整備（指示書 v1）§1.1 front-matter 着手前の停止条件レポート
claim: [確定(命令)] 対象 tmp/re/v*.md は **789 件**（うち git tracked 734、untracked 55）。
status: confirmed
kind: 確定
targets: none
evidence: 確定(命令)
created: 2026-12-17
split: none
claims:
  - {target: 6ca3836b, status: hypothesis, text: "- 参考（既存作業）: `6ca3836b` の CI は Android CI run 820 success / Real-data gates run 359 success（全 blocking job green）。"}
値表: claims.tsv#49584-49584, targets.tsv

# v952 — corpus 整備（指示書 v1）§1.1 front-matter 着手前の停止条件レポート

計測日: 2026-12-17。担当: 整備列（infra）。出力: `tmp/re/v952_corpus_prep_blockers.md`。

## 事実

- [確定(命令)] 対象 `tmp/re/v*.md` は **789 件**（うち git tracked 734、untracked 55）。
- [確定(命令)] ファイル名に `vNNN` が無い旧ファイルが **4 件** あります。形式 `id: vNNN` をファイル名と一致させられません:
  - `tmp/re/x001_data_relmap.md`（本文 1 行目 `# x001_data_relmap.md — RE 成果物データ関係性マップ（棚卸し）`）
  - `tmp/re/x002_data_relmap2.md`（本文 1 行目 `# x002_data_relmap2.md — RE 成果物データ関係性マップ 第2版（v155–v174 反映）`）
  - `tmp/re/x003_review_batch1_20261027.md`（本文 1 行目 `# バッチレビュー: 全28件並行解析の完了 Review（2026-10-27）`）
  - `tmp/re/x004_spell_870.md`（本文 1 行目 `# x004_spell_870 — #246 HUD magic アイコンの機能確定 ＋ 原作 MagicMenu（SpellSelect）仕様`）
- [確定(命令)] `vNNN` 接頭辞が複数ファイルで重複する組が **23 組 / 50 件**あります（先頭 8 例）:
  - `v075a_findings.md`, `v075b_findings.md`
  - `v182b_asset_integration_completed_0748.md`, `v182a_asset_integration.md`, `v955_duplicate_override_note.md`
  - `v956_dup_verification.md`, `v184b_engine_small_residuals_completed_1200.md`, `v184a_engine_small_residuals.md`
  - `v193a_opcode_gt_residuals.md`, `v193b_opid29_supplement.md`
  - `v255b_docs_re_exe_report_draft.md`, `v255a_object_lod_structure.md`
  - `v258b_docs_re_exe_report_draft2.md`, `v258a_object_lod_residuals.md`
  - `v264_bundle_residuals.md`, `v957_port_saveslot_residuals6.md`
  - `v958_sSpecialization_gmst_count.md`, `v280_slg_attr_mask_bundle.md`
- 既存 front-matter（ファイル先頭 `id: v`）は 0 件。本文は未変更（1 文字も触っていません）。
- 指示書 §1.1 の停止条件「`id:` とファイル名の vNNN が不一致なら一覧を出して止まる」に該当するため、front-matter 付与・precheck 追加は実行せず停止しています。
- 指示書 §1.3 以降（multiclaim 分割・値表 `docs/data/`・`app/` 参照）および解析列 AJ/AK/AL は未着手です。
- 参考（既存作業）: `6ca3836b` の CI は Android CI run 820 success / Real-data gates run 359 success（全 blocking job green）。

## 判定

- 条件（§1.1 を開始できるか）: **FAIL / 停止条件該当**（vNNN 無し 4 件、重複 23 組 50 件の扱い未裁定）。
- 提案:
  1. 4 件の旧ファイルは (a) `id: v000` 等の予約 id を割り当てる / (b) `vNNN` 付きへ改名する / (c) front-matter 対象外として precheck から明示除外、のいずれかを裁定してください。
  2. 重複 `vNNN`（v182 の 3 ファイル等）は、サフィックス違いを同一 id として許容するか、別 vNNN に割り当てるかを裁定してください。
  3. untracked 55 ファイルを今回の front-matter/commit 対象に含めるかを裁定してください。
- 裁定後に §1.1（789+ 件への付与、`rg -c '^id: v'` 一致確認、precheck 追加）から再開できます。

## 未確認

- 4 件の旧ファイルの正しい扱い（ユーザー裁定待ち）。
- 重複 vNNN の id 割り当て規則（ユーザー裁定待ち）。
- untracked 55 件の commit 対象可否。

## 次

- 方針裁定を受領 → §1.1 実行 → §1.3 → §2a → §2b の順で整備列を進行。
- 並行解析 AJ/AK/AL は整備列と独立に着手可能（ただし本ターンでは未着手）。


## 2026-12-18 裁定適用（実行中）

**停止理由: 裁定待ち → 実行中**（ユーザー裁定 1〜3 を受領し §1.1 を再開。本節を追記）。

### 裁定引用（2026-12-18 ユーザー裁定）

1. **vNNN 無し 4 件**: `x` 接頭辞 + 連番へ改名する（`x001_data_relmap.md`, `x002_data_relmap2.md`, `x003_review_batch1_20261027.md`, `x004_spell_870.md`）。front-matter だけに id を持たせる案は却下。名前列は `tmp/re/v953_idmap.tsv`。→ 追加検出の `v4v9_unresolved_report.md` も同様に `x005_v4v9_unresolved_report.md` とした。
2. **vNNN 重複 23 組 / 50 件**: 「分割（同一 claim の part）」と「衝突（別 claim の誤採番）」に二分。分割型は claim id を維持し `part: a/b/c`、衝突型は残りを新規 id に採番し `alias_of` / `id_prev` を残す。判定: ①主張行に継続標識、または ②対象アドレス/FormID ≥1 一致かつ主題語一致。迷う組はその組のみ停止。
3. **untracked 55 件**: commit 対象に含める。front-matter と precheck が緑になってから主題別バッチ commit。パス列挙で 1 件ずつ、`git add tmp/re` は使わない。走り書きは削除せず `tmp/re/_scratch/` へ。
4. **必須**: `tmp/re/_ids/ledger.tsv` と `next.txt` を先に作る。front-matter キーは閉集合 `id, title, claim, status, kind, targets, evidence, part, alias_of, id_prev, created`、`status` は `confirmed | hypothesis | refuted`。precheck は陰性対照 4 種（欠落・id 不一致・未知キー・重複 id）を付ける。ゼロ埋め正規化（`v75`→`v075` 等）は §1.1 基本付与の後、独立 commit に分離。

### 実行状況（この節の時点）

- `49fbf102` docs(corpus): `tmp/re/v953_idmap.tsv`・`tmp/re/_ids/ledger.tsv`・`next.txt` を作成（790 件 + 予約 v953/v954）。1 ファイル目は idmap を先に commit。
- `5089c49f` refactor(corpus): 改名 43 件（legacy 5 / 分割 27 / 衝突 13）を pure rename で実施。本文変更なし。衝突型は v955..v967、AJ 出力 v954、v953 は idmap 用。
- `c97cc4ea` docs(corpus): 改名後の旧ファイル名参照を tmp/re/*.md・docs/*.md（docs/todo.md・.bak 除く）・STATE.md で置換。スコープ内残存 0。app/ コメントと docs/todo.md の生成履歴は未置換（整備列は app を触らない）。
- 分割型 13 組: v075a/b, v182a/b, v184a/b, v193a/b, v255a/b, v258a/b, v352a/b, v353a/b, v638a/b, v640a/b, v708a/b, v745a/b, v746a/b/c。衝突型 13 件: v955..v967。曖昧で停止した組はなし（v708 は b サフィックス継続、v746 は別稿参照と共通ターゲットで分割型と判定）。
- front-matter 付与・precheck 追加・陰性対照確認は本節の直後に実行（実行中）。§1.1 完了後に §1.3 → §2a → §2b へ進む。AJ は並行で起動済み（v954_claim_audit.* を出力予定）。AK/AL は未着手。
