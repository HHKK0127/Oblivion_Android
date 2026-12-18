id: v995
title: 項目6: §5 relabels の適用判断 → **[部分確定] 適用可（v005 報告案A/B・v10 案B）／v10 案A は不可。ただし RE_EXE_REPORT 分は既適用** / 残点（記録） / 証跡
claim: 項目6: §5 relabels の適用判断 → **[部分確定] 適用可（v005 報告案A/B・v10 案B）／v10 案A は不可。ただし RE_EXE_REPORT 分は既適用** / 残点（記録） / 証跡
status: hypothesis
kind: 裁定
targets: 0x00500820
evidence: 部分確定, v954_claim_audit.tsv
parent: v284
split: none
created: 2026-12-18
claims:
  - {target: 0x00500820, status: hypothesis, text: "3. class3 3件（`0x00500820`/`0x00501A60`/`0x005087A0`）のバイナリ決着（V79 §6-2 のまま）。"}

## 項目6: §5 relabels の適用判断 → **[部分確定] 適用可（v005 報告案A/B・v10 案B）／v10 案A は不可。ただし RE_EXE_REPORT 分は既適用**

### 6-1. 現状の棚卸し（実測）

| 対象 | v061 §5 の案 | 現状 |
|---|---|---|
| `docs\RE_EXE_REPORT.md` §67.6.1 | 案A（行11417置換）・案B（行11415直後挿入） | **適用済み** — 現行 **L11530**（案A文）/ **L11528**（案B文）に同一文面を確認。行番号は案から **+111 シフト**（後続の追記による） |
| `tmp\re\v005_ghidra_gaps_report.md`（599行） | 案A（行60直後に1行）・案B（§9 新章） | **未適用** — 「V61」語0件・599行のまま |
| `tmp\re\v10_impl_decompile_join.csv`（528データ行） | 案A（末尾 `#v61_relabel` 行）／案B（列 `,v61_status` 追加） | **未適用** — マーカー0件 |

### 6-2. 適用可/不可の判断

| 案 | 判定 | 根拠 |
|---|---|---|
| v005 報案A（1行追記） | **適用可** | 記載値（362/362 NO_FUNCTION、defined=0/contained=0、containing_name 全空）は V61 の gap_scan.csv 実測と一致し、本タスクでも再確認。数値の誤りなし |
| v005 案B（§9 新章） | **適用可（改訂付き推奨）** | 同上。ただし V61 以降に **V70（created=357/failed=0・総数21,597）／V73（会計解消）／V79（吸収仮説=不成立）** が確定済み → 旧案のままでは「吸収説の弱化材料」止まりで最新結論を過小評価する。**V70/V73/V79 を併記した改訂版にしてから適用すべき** |
| v005 案C（区分表に V61 列） | 任意・適用可 | 数値矛盾なし |
| v10 案A（`#` 行追記） | **不可** | v061 自身の留保どおり `#` 行は `csv.DictReader` に1データ行として読まれ、後続の解析を壊す。**案B を採用** |
| v10 案B（列追加） | **適用可** | 362行に `NO_FUNCTION`、`in_decompile=yes` の165行は空欄（V61 未走査）という仕様は事実と一致 |
| （参考）RE_EXE 分 | 追加適用不要 | 既適用。**ただし L11528/11530 は V61 時点の記述で、V70/V73/V79 の後続結果が未反映** → 将来の追記候補（人間承認が必要） |

### 6-3. 適用時の必須条件（3点）

1. **行番号の再特定**: 案は 2026-10-24 時点の行番号。RE_EXE は既に +111 シフトを経験しており、v005/v10 も後続編集でずれている可能性がある → 適用直前に文面照合で再特定する。
2. **V70/V73/V79 への統合**: 「吸収説の弱化」→「**仮説不成立（V79 §5.1）＋357/357 作成成功（V70）**」に更新した文面にする。
3. **編集権限**: `docs/` および `tmp/re/` の正本編集は当方の運用上【要承認】（本依頼は判断の提示まで）。**適用は人間の承認後**。

---

## 残点（記録）

1. Ghidra ブロック単位の `isExecute` 再照会（本判定は PE セクション属性による。結果は同一と見込まれるが未実施）。
2. `thunk_FUN_*` の Ghidra100 vs decompiled87 の13件差の個別同定。
3. class3 3件（`0x00500820`/`0x00501A60`/`0x005087A0`）のバイナリ決着（V79 §6-2 のまま）。

## 証跡

| スクリプト / 入力 | 内容 |
|---|---|
| `%TEMP%\opencode\v284_p2.py` + `v284_p2_out.txt` | 本タスクの全計算（prev_exists / 21,240 分類 / PE Characteristics / cc2-3 分布 / エイリアス対） |
| `%TEMP%\opencode\func_list_new.txt` | Ghidra 21,597 関数（start,name） |
| `%TEMP%\opencode\v070_force_create.csv` | created 357 件（21,240 の復元に使用） |
| `%TEMP%\opencode\v79_classified.csv` | 357 行の cc/cls/reason |
| `tmp\re\v10_impl_decompile_join.csv` | 362 gap 行の prev_va/next_va/gap_kind |
| `docs\RE_EXE_REPORT.md` L11526-11530 | V61 案A/B 適用済みの確認 |

検証日: 2026-11-04。ハーネス: `probe_harness.py selftest` 4/4 PASS。内部整合: 21,240 復元一致 / 分類合計21,240一致 / 362行=357ユニーク再現 / prev&next 362/362 / isExecute 362/362 / cc2-3 = 59行=57U。
