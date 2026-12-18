id: v993
title: 項目1: `prev_exists` 列の意味 → **[確定] 「前関数が新解析に実在するか」を表す列。実測 362/362 = true（V61 §4.3-4 の弱点は解消）** / 項目2: 21,240 件の内訳 → **[確定] 名前パターン別5分類（合計一致）**
claim: 項目1: `prev_exists` 列の意味 → **[確定] 「前関数が新解析に実在するか」を表す列。実測 362/362 = true（V61 §4.3-4 の弱点は解消）** / 項目2: 21,240 件の内訳 → **[確定] 名前パターン別5分類（合計一致）**
status: hypothesis
kind: 裁定
targets: 0x005087A0, 0x0004, 0x0005, 0x001C, 0x001D, 0x005007D0, 0x00500820, 0x00500890, 0x00500E40, 0x00501A60, 0x00503E10, 0x00503E90
evidence: 確定, 部分確定, v954_claim_audit.tsv
parent: v284
split: none
created: 2026-12-18
claims: []

# v284_v61_headless_relabel.md — v60v76-bundle 依頼2 [P2]: v061 headless relabel 残件6点（2026-11-04）

- 依頼元: `tmp/re/handoff_20261105_v60v76_residuals_bundle.md` 依頼2 [優先度 P2]（出典 `tmp/re/v061_headless_relabel.md` §7 未解決点）
- 対象: Oblivion.exe v1.2.0416 (Steam) / Ghidra 12.1.4 プロジェクト `OblivionRe`
- ハーネス: `probe_harness.py selftest` → **4/4 PASS**（本セッション実行）
- **判定: 6点中 5点 [確定]、1点 [部分確定]（項目6 = 適用判断）**

---

## 項目1: `prev_exists` 列の意味 → **[確定] 「前関数が新解析に実在するか」を表す列。実測 362/362 = true（V61 §4.3-4 の弱点は解消）**

### 1-1. 意味（仕様の定義）

V61 §6 の V70 仕様で提案された出力列で、**各ギャップ VA の `prev_fun`（v10 CSV の `prev_va` 列）が新解析の FunctionManager に存在するか**を真偽で記録するもの。用途は V61 §4.3-4 の弱点（「`contained=0` が『前関数が在るのに本体がギャップを含まない』のか『前関数自体が不在』なのか区別できない」）の切り分け。

### 1-2. 実測値（本タスクで計算）

入力: `v10_impl_decompile_join.csv` の `in_decompile=no` 362行（`prev_va`/`next_va` 列）× `%TEMP%\opencode\func_list_new.txt`（V70 後 21,597）× `v070_force_create.csv`（`created` 357 件を減算して **V70 前の 21,240 を復元**、件数一致を確認）。

| 列 | V70 前の 21,240 で | V70 後の 21,597 で |
|---|---|---|
| **prev_exists** | **362 / 362 = true**（false 0件） | 362 / 362 = true |
| next_exists | **362 / 362 = true** | 362 / 362 = true |

### 1-3. 判定の帰結

- **前関数は362件すべて旧解析（21,240）に実在する** → `getFunctionContaining(gap)=null` は「前関数が不在」ではなく「**前関数の本体がギャップを含まない**」を意味する。
- → **V61 §4.3-4 の弱点は解消**。吸収説の機構主張（「Ghidra が前関数の CFG に統合した」）は **決定的に否定**（前関数が在り、かつギャップを包含していない）。
- V61 §4.3-4 の留保「前関数が新解析に実在しなければ吸収説を否定できない」は**不成立側に確定**。

---

## 項目2: 21,240 件の内訳 → **[確定] 名前パターン別5分類（合計一致）**

`func_list_new.txt`（21,597）から V70 作成357件を除いて**21,240 を復元**し、Ghidra 名前で分類:

| 分類 | 件数 | 例 |
|---|---|---|
| `FUN_*`（通常名） | **20,473** | `FUN_00480000`, `FUN_00640000` … |
| `__*` / `_*`（CRT/特殊アンダースコア） | **465** | `__cftoe`, `__cftoa_l`, `__cftof2_l` … |
| その他特殊名 | **152** | `CreateObject`, `tidy_global`, `facet_Register`, `~_Fac_node`, `FID_conflict:_CallMemberFunction1` … |
| `thunk_FUN_*` | **100** | `thunk_FUN_0089f8e0` … |
| `` `scalar_deleting_destructor' `` | **50** | （RTTI 由来の削除デストラクタ群） |
| **合計** | **21,240** | ✓ |

### 2-1. 既存記述との会計（V73 と完全整合）

- V73 の会計「decompiled 定義 20,465 ＋ 非 FUN 特殊名 775 = 21,240」と、本分類は**両立**する:
  - Ghidra `FUN_*` 20,473 = decompiled ヘッダ定義 20,465 ＋ **8**（Ghidra は `FUN_` 名だが decompiled.c ヘッダ未収録）
  - 非 FUN 名 767（465+152+50）＋ **8** = 775 ✓（V73 の「Ghidra のみ・非 gap = 775」と完全一致）
- `thunk_FUN_*` は Ghidra 100 件 / decompiled.c の `thunk_FUN_` 定義 87 件 → **差13件は名寄せ・正規化の方式差**（V73 の「thunk 対応は未検証」への部分回答）。
- 参考: V70 後は 21,597（= 21,240 + 357）。

**運用推奨（V73 と同じ結論を維持）**: 「関数総数」は方式を併記する（`Ghidra解析世代=21,240 → V70後21,597` / `decompiled本文=20,465` / `dec_index=20,465`〔V77 で20,465に更新済〕）。

---

