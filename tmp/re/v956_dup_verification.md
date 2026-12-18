id: v956
title: v956_dup_verification — V172 重複実行セッションの検証記録（新規保存ファイル）
claim: 2. 末尾へ §7 結論（3行） / §8 残留不明点 / §9 自己検証 / §10 Android 移植への示唆（いずれも契約 §6 の必須 section）を追加。
status: confirmed
kind: 記録
targets: 0x1BD5, 0x403520, 0xA785E8, 0x0015, 0x1BCA, 0x1BD1, 0x401F20, 0x403B00, 0x403B02, 0x446CB0, 0x450550, 0x4FB580
evidence: 本文参照
alias_of: v184
id_prev: v184
created: 2026-10-29
split: none
claims:
  - {target: -, status: hypothesis, text: "- `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（`bytes@0x504050` / `bytes@0x4FB580` / `string@0xA7035C` / `opid0x0015 impl`。2026-10-29 12:19:28 実行）。"}
  - {target: -, status: hypothesis, text: "- **call_targets.json キャッシュ照合 17 件**: `0x6AC210`=6（F2-7 呼出6件）/ `0x403520`=95（O4-1）/ inflate `0x7425A0`=2・`inflate_fast 0x745010`=1・`0x450550`=3（3-4）/ sin `0x986300`=69・cos `0x986000`=98・pow `0x985B70`=23・fmod `0x982BFA`=63・exp `0x9866BC`=13・tan `0x983AF0`=12・atan `0x9870A0`=9・atan2 `0x98598A`=24・asin `0x985870`=11・acos `0x986130`=18（3-3）+ GT サニティ `0x446CB0`=347・`0x401F20`=7,573。"}
  - {target: -, status: hypothesis, text: "- **生バイト 6 件**: `call @0x65A9C6`/`@0x65AC82` → ともに `0x6AE0A0`（F2-6）/ `0x403B00` = `C6 81 D5 1B 00 00 0B`（O4-4 の mov byte [ecx+0x1BD5],0x0B）/ `0x58372F` = `push 1 / push 0x1E / mov ecx,ebx / call 0x403520`（O4-1）/ `0x6ACB14` = `cmp byte [edi+0xA6],0`（disp32 エンコード、F2-1）/ f64 `[0xA785E8]` = **1e-05**（F2-5）。"}
  - {target: -, status: hypothesis, text: "- **disp32 全走査 4 件**: `0x1BD5` = .text 1 hit `@0x403B02` / `0xA785E8` = .text 1 hit `@0x6B6FA8`・.rdata 0・.data 0。"}
  - {target: -, status: hypothesis, text: "- **capstone 2 件 + 既定表 1 件**: `0x6AD030..0x6ADE30` の `test ?,0x4` = **0**（F2-2）・同範囲 `[esi+0xDC]` 参照 = **24** / ResetBindings の `0x1BCA..0x1BD1` → `0x20..0x27` = 8/8（O4-6）。"}
値表: claims.tsv#49587-49591, targets.tsv

# v956_dup_verification — V172 重複実行セッションの検証記録（新規保存ファイル）

- 日付: 2026-10-29 / 発行: V172 再実行サブセッション（重複と判明した側）
- 位置づけ: 他セッションからの注意依頼（12:29 発・13:02 再送 `warn_duplicate_v170_v172.md`）への対応記録。**既存成果物 `v184a_engine_small_residuals.md` への追記・上書きは本ファイル作成時点で即時中止済み**。`TODO_re49.md` は一切編集していない（契約 §2 でも禁止）。

---

## 1. 経緯（事実・タイムライン）

| 時刻 (2026-10-29) | 事象 |
|---|---|
| 07:37:17 | ReverseEngineering セッションA が V170/V172 をディスパッチ（他セッション実測、opencode.db read-only 照合） |
| 11:59:11 | A側成果物 `v184a_engine_small_residuals.md`（35,936 B / 243行）完成 |
| 12:00:04 | V172 が A側で `succeeded` 完走 |
| 12:19:28 | **本セッション**（spawn 時は重複を知らず）が継続実行: probe_harness selftest 4/4 PASS |
| 12:29 / 13:02 | 他セッションから注意依頼を受領（本セッションは受領後に §2 の2回の追記が終了済みだった） |
| 12:43:15 | 監視側が A版を `v184b_engine_small_residuals_completed_1200.md`（35,936 B）へ退避 |
| 現在 | `v184a_engine_small_residuals.md` = 43,151 B（12:37:44）= A版 244行を保持した**継承版**（A版の行は改変・削除せず全追加） |

- 依頼の3点への対応: (1) v184 へは**これ以上書き換えない**、(2) `TODO_re49.md` は**未編集**（V172 行の状態に関わらず触らない）、(3) 独自の知見は**本新規ファイルに保存**。

## 2. 本セッションが継承版 v184 に実施した追記（受領前の既成事実・以降無変更）

1. ヘッダ L8 証跡表記の訂正 + 「手法 / 入力」節の追加。
2. 末尾へ `§7 結論（3行）` / `§8 残留不明点` / `§9 自己検証` / `§10 Android 移植への示唆`（いずれも契約 §6 の必須 section）を追加。
- A版の分析本文（§0〜§6 の結論・訂正一覧 12 件・新規残点 10 件）は**一切変更していない**。

## 3. 独立検証結果（A版結論の裏取り — 本セッションの独自寄与）

### 3.1 selftest
- `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（`bytes@0x504050` / `bytes@0x4FB580` / `string@0xA7035C` / `opid0x0015 impl`。2026-10-29 12:19:28 実行）。

### 3.2 内部整合 30/30 PASS（`%TEMP%\opencode\v184_verify.py` の再実測）

- **call_targets.json キャッシュ照合 17 件**: `0x6AC210`=6（F2-7 呼出6件）/ `0x403520`=95（O4-1）/ inflate `0x7425A0`=2・`inflate_fast 0x745010`=1・`0x450550`=3（3-4）/ sin `0x986300`=69・cos `0x986000`=98・pow `0x985B70`=23・fmod `0x982BFA`=63・exp `0x9866BC`=13・tan `0x983AF0`=12・atan `0x9870A0`=9・atan2 `0x98598A`=24・asin `0x985870`=11・acos `0x986130`=18（3-3）+ GT サニティ `0x446CB0`=347・`0x401F20`=7,573。
- **生バイト 6 件**: `call @0x65A9C6`/`@0x65AC82` → ともに `0x6AE0A0`（F2-6）/ `0x403B00` = `C6 81 D5 1B 00 00 0B`（O4-4 の mov byte [ecx+0x1BD5],0x0B）/ `0x58372F` = `push 1 / push 0x1E / mov ecx,ebx / call 0x403520`（O4-1）/ `0x6ACB14` = `cmp byte [edi+0xA6],0`（disp32 エンコード、F2-1）/ f64 `[0xA785E8]` = **1e-05**（F2-5）。
- **disp32 全走査 4 件**: `0x1BD5` = .text 1 hit `@0x403B02` / `0xA785E8` = .text 1 hit `@0x6B6FA8`・.rdata 0・.data 0。
- **capstone 2 件 + 既定表 1 件**: `0x6AD030..0x6ADE30` の `test ?,0x4` = **0**（F2-2）・同範囲 `[esi+0xDC]` 参照 = **24** / ResetBindings の `0x1BCA..0x1BD1` → `0x20..0x27` = 8/8（O4-6）。
- → **A版の引用値と 30/30 全一致。新たな矛盾・新規残点は検出されず。**

## 4. A版への指摘（親セッションの docs/TODO 反映判断用）

1. A版（35,936 B）には契約 §6 の必須 section 5 点（手法/入力・結論（3行）・残留不明点・自己検証・Android 移植への示唆）が欠落していた。継承版に追記済み（A版単体でも §0〜§6 は内容として完結）。
2. A版ヘッダ L8 の証跡表記 `v184_{…,s81a..s81l,….txt}` は誤り — 実在は `v184_s81a.txt` のみ（`misc.txt`/`misc2.txt` が未記載）。継承版で訂正済み。
3. A版 §5 の新規残点 10 件は A版記載済みのため転記しない（本ファイル §3 は検証記録が主体）。

## 5. 中間物（%TEMP%\opencode\ = `C:\Users\hiroki.kogarumai\AppData\Local\Temp\opencode\`）

- A側既存: `v184_{util,f2,f2b,o4a..o4e,s81a,f,g,h,i,j,k,l,m,n,o,misc,misc2}.*`（本セッションは継承して読取のみ）。
- 本セッション新規: `v184_verify.py`（内部整合 30 項目の再実測スクリプト、30/30 PASS 出力）。
- ESM 再スキャンなし / cache は読取のみ / docs・TODO・台帳・git・Supermemory・sync 無編集。

（本ファイル = 重複注意依頼への対応記録。以降 v184・TODO_re49.md は無変更で終了）
