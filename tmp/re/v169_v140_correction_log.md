id: v169
title: V169 — read_ptr バグ由来の訂正を v140/v162 成果物へ適用したログ
claim: 不変判定の明記（#1 注記に包含）**: A41/B15/C8・66 件 60/6・GT ゼロ損失（66/214/64 全段）・P3 本命の結論・P0/P1/P4/P5・coverage 公表値 78.10%（78.13% は v140c バグ版出力値）は **v165 で不変を実測済み**である旨を冒頭注記に明記。表
status: confirmed
kind: 記録
targets: 0x700A9A, 0x700F06, 0x9E27, 0x9E27B0, 0x0015, 0x4FB580, 0x504050, 0x9E4200, 0xA28090, 0xA28168, 0xA282B0, 0xA7035C
evidence: 本文参照
created: 2026-10-28
split: none
claims:
  - {target: -, status: hypothesis, text: "- 着手時 `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015）"}
  - {target: -, status: hypothesis, text: "| 5 | §3-2 origin 記述 L266 | 残余 40,724 / unreached 40,502 / call 222 / bucket 147・53・22 / 未知 22 件 0x9E27B0–0x9E4200 | **40,778 / unreached 40,628 / call 150 / 147・0・3 / 未知 3 件 0x700A9A–0x700F06（IAT 0xA28090/0xA28168/0xA282B0）**。0x9E27xx = `.CRT$XCU` 登録配列（v162 R-l）と注記 | 同文言全体 一致 1 件 |"}
  - {target: -, status: hypothesis, text: "| 7 | §4 R3 行 L281 | call-origin 222 件 / 未知 22 件（0x9E27B0 帯） | **call-origin 150 件 / 未知 3 件（0x700A9A 帯・IAT）**。0x9E27xx は CRT 配列＝誤帰属で対象消滅 | `| R3 …call-origin 222 件…` 一致 1 件 |"}
  - {target: -, status: hypothesis, text: "1. **grep 一致確認（v140）**: 主要変更値 111,305 / 93,094 / 58,989 / 40,778 / 10,828 / 40,628 / call-origin 150 / 147 + 3 / 0x700A9A–0x700F06 / -79.9% / 「read_ptr バグあり」注記 — すべて L9/L255/L256/L262/L266/L270/L281/L293/L299 に出現を確認（v165 CSV の changed=YES 10 項目と一致）。"}
値表: claims.tsv#10347-10350, targets.tsv

# V169 — read_ptr バグ由来の訂正を v140/v162 成果物へ適用したログ

- 作成日: 2026-10-28 / opencode サブエクト（分析成果物の訂正反映担当・コード作成なし）
- 起票元: `tmp/re/v165_v140_recompute.md` §5（訂正ドラフト 9 箇所 + R-k 行前提 2 箇所）＋ `%TEMP%\opencode\v165_recompute.csv`（changed=YES 10 行）
- 着手時 `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015）
- 編集対象は指定どおり **2 ファイルのみ**（`v140_e8_66_finalization.md` / `v162_gap_residuals.md`）。docs/・TODO/・GT/・共有台帳（func_list/v133/v155/v165 CSV 等）・git は一切無編集。

## 1. バックアップ

| 対象 | バックアップ | サイズ |
|---|---|---|
| `tmp/re/v140_e8_66_finalization.md` | `v140_e8_66_finalization.md.bak_apply1`（事前・番号 1 = 既存無し） | 34,019 B |
| `tmp/re/v162_gap_residuals.md` | `v162_gap_residuals.md.bak_apply1`（事前・番号 1 = 既存無し） | 41,260 B |

## 2. 適用箇所一覧 — `v140_e8_66_finalization.md`（9 箇所・全成功）

アンカーは「旧値文字列を検索して特定し、一致 1 件のときだけ置換」方式。全 9 箇所で**一致 1 件 → 置換成功（スキップ 0）**。旧値はすべて「訂正前」として併記維持。

| # | 箇所（適用後行） | 旧（訂正前） | 新（v165 fixed = 正） | アンカー実測 |
|---|---|---|---|---|
| 1 | 冒頭注記 L9（新規追加） | — | 「read_ptr バグ訂正 (2026-10-28, v165 により)」注記＋正値一覧＋**判定不変**の明記 | 追記（L7 直下） |
| 2 | §3-2 表 P2 行 L255 | P2 111,276 / 未ラベル 93,065 | **111,305** / **93,094**（84.3%・GT 61/214/64・Cat-3@P2 10,845 は不変） | `| P2 +F1…111,276 | 84.3% | 93,065 |` 一致 1 件 |
| 3 | §3-2 表 P3 行 L256 | P3 58,935 / 40,724 / Cat-3@P3 10,812 | **58,989** / **40,778** / **10,828**（84.3%・GT 61/214/64 不変） | `| P3 +F2…**58,935**…**40,724**…**10,812** |` 一致 1 件 |
| 4 | §3-2 読み方 L262 | 203,213 → 40,724（-80.0%） | 203,213 → **40,778（-79.9%）** | 同文言全体 一致 1 件 |
| 5 | §3-2 origin 記述 L266 | 残余 40,724 / unreached 40,502 / call 222 / bucket 147・53・22 / 未知 22 件 0x9E27B0–0x9E4200 | **40,778 / unreached 40,628 / call 150 / 147・0・3 / 未知 3 件 0x700A9A–0x700F06（IAT 0xA28090/0xA28168/0xA282B0）**。0x9E27xx = `.CRT$XCU` 登録配列（v162 R-l）と注記 | 同文言全体 一致 1 件 |
| 6 | §3-3 帰属 L270 | 「P2 のみ v140f 初版で F2 誤実装により 111,305/84,499 … 111,276/58,935 を再現」 | **「P2 の差は read_ptr バグ由来。v140f 初版の誤りは F2 のみ（P3=84,499）。真値 = P2 111,305 / P3 58,989（v165 実測・v162 p2fix と一致）」**（旧帰属は訂正前として記録） | 同文言全体 一致 1 件 |
| 7 | §4 R3 行 L281 | call-origin 222 件 / 未知 22 件（0x9E27B0 帯） | **call-origin 150 件 / 未知 3 件（0x700A9A 帯・IAT）**。0x9E27xx は CRT 配列＝誤帰属で対象消滅 | `| R3 …call-origin 222 件…` 一致 1 件 |
| 8 | §5 証跡表 v140f2 行 L293 | 注記なし | 「**read_ptr バグあり・§3-2 の値はバグ由来。訂正は v165_cascade.py（fixed）**」を追記 | v140f2_cascade 行 一致 1 件 |
| 9 | §5 総括 L299 | 偽陽性 203,213→40,724 | 203,213→**40,778**（訂正前 40,724 併記） | `偽陽性 203,213→40,724、ground truth ゼロ損失` 一致 1 件 |

**不変判定の明記（#1 注記に包含）**: A41/B15/C8・66 件 60/6・GT ゼロ損失（66/214/64 全段）・P3 本命の結論・P0/P1/P4/P5・coverage 公表値 78.10%（78.13% は v140c バグ版出力値）は **v165 で不変を実測済み**である旨を冒頭注記に明記。表 P0/P1/P4/P5・GT 各行は変更不要（v165 CSV で changed=NO）。

## 3. 適用箇所一覧 — `v162_gap_residuals.md`（2 箇所・全成功）

| # | 箇所（適用後行） | 旧（前提） | 追記内容 | アンカー実測 |
|---|---|---|---|---|
| 10 | §5 R-k 行 L289 | 「step2–step6 / v140b–v140f 系すべてに共通」「P0–P3 全体・coverage 78.13% が影響下」「再計算が次タスクの最優先」 | 〔2026-10-28 v165 により前提訂正・波及調査完了〕**バグは v140b/c/d/e/f2 の 5 本のみ**（step3/4/5・v140f_final・v140f3_64 は pe.get_data=正、step1/2/6 は read_ptr 無し＝旧記述は過大）。影響は **10 項目（P2/P3・未ラベル・origin mix・bucket・F2 拒否・Cat-3@P3）に限定**・他は不変。78.13% は v140c バグ版値で**公表 78.10% は正**。memabs 6,210 は未計測（代用: seen 差 1,208 / P2±33 / P3±58）。**全体再計算は v165 で完了** | R-k 行全体 一致 1 件 |
| 11 | §6 自己検証 L299（p2fix 節の直下に新規1行） | — | read_ptr 修正版 **P2=111,305 / P3=58,989** は v165 独立再計算と**完全一致（追認）**。P0 234,974↔234,975 は `.text` スライス長差（Misc_VirtualSize vs SizeOfRawData）由来で **read_ptr 無関係** | p2fix 節末尾 一致 1 件 |

## 4. 適用後検証

1. **grep 一致確認（v140）**: 主要変更値 111,305 / 93,094 / 58,989 / 40,778 / 10,828 / 40,628 / call-origin 150 / 147 + 3 / 0x700A9A–0x700F06 / -79.9% / 「read_ptr バグあり」注記 — すべて L9/L255/L256/L262/L266/L270/L281/L293/L299 に出現を確認（v165 CSV の changed=YES 10 項目と一致）。
2. **grep 一致確認（v162）**: R-k 行の前提訂正（5 本のみ / 10 項目に限定 / 波及調査完了）と §6 追記（完全一致（追認）/ スライス長差）を確認。
3. **`python "%TEMP%\opencode\round_verify.py"` → `RESULT: ALL OK`**（ARTIFACTS UTF-8 OK / EDITED DOCS INTACT: `docs\RE_EXE_REPORT.md`・`docs\RE_ANALYSIS_ROADMAP.md`・`tmp\re\TODO_re49.md`・`svm_495_miss_addrs.md` すべて OK = docs 類無変更を確認。TODO V-table total=42 done=41 open=1）。
4. 着手時 selftest **4/4 PASS**。作業は markdown 訂正のみでバイナリ・スクリプト・台帳は無編集。

## 5. スキップ・逸脱

- スキップ **0 件**（9+2 箇所すべてアンカー一致 1 件で置換/追記成功）。
- 逸脱なし。旧値はすべて「訂正前」併記で本文内に保持（誤引用防止）。

## 6. 成果物

- 本ファイル: `tmp/re/v169_v140_correction_log.md`（UTF-8）
- 適用結果: `tmp/re/v140_e8_66_finalization.md`（36,310 B）/ `tmp/re/v162_gap_residuals.md`（42,517 B）
- バックアップ: `*.bak_apply1` ×2（§1）
