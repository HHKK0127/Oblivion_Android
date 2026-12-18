id: v136
title: V136: 台帳追記提案の適用ドラフト（RE_EXE_REPORT §70.16 (4c) 追加 + func_list 追記行別紙）
claim: gap 内ブロックの独立性（V127 §3・v096 残点 2 の解消）**: **I1 = 140 個の独立スタブ**（.rdata 0xA2EFF0–0xA2F22C の連続ポインタテーブル 1:1 登録。v081/v096 の「gap = 1 関数」仮定は I1 のみ不成立）/ **I3・I5・I6 = 単一独立関数*
status: confirmed
kind: 確定
targets: 0x40DF80, 0x66c580, 0x6A6A9B, 0x00405439, 0x00405440, 0x0040DF73, 0x0040DF80, 0x004375FE, 0x00437600, 0x00656C7F, 0x00656C90, 0x006710A4
evidence: 本文参照
created: 2026-10-27
split: none
claims:
  - {target: -, status: hypothesis, text: "- 前提: `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl）。"}
  - {target: -, status: hypothesis, text: "- 検証対象 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B。VA = 0x400C00 + file_off (.text)、capstone 5.0.7）。"}
  - {target: -, status: hypothesis, text: "- **L1 Ghidra 台帳 21,597: 0/10 収録**（全件が無名 gap）。**L2 dec_index 20,465: 0/10**。header-bisect はいずれも前の関数へ誤帰属する（例: `0x437600` → `FUN_00437590`、`0xA10EB0` → `FUN_00a10e50`、`0x40DF80` → `FUN_0040d4d0`）。※dec_index は `// FUN_* @ 0x` ヘッダのみの口径。名前付きヘッダ（V127 実測 767 / v090 記載 684 の乖離は V143 の対象）は含まず、全ヘッダ 21,232 = 20,465 + 767。"}
  - {target: -, status: hypothesis, text: "- **L3 Copilot 全数列挙 V86: 10/10 収録**（A 節 1 = `0x40DF80` / B 節 9 = imm32 参照のみ）。したがって本節 (3) の「B 節は確定リストに含めない」方針のままでは、この 9 件は**確定扱いにならない**。"}
  - {target: -, status: hypothesis, text: "| I1 | 0xA10EB0（call at 0xA10EB5） | `0x00A10EB0` | 12×CC | ret @`0x00A10EA3` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I2 | 0x40F5xx（gap [0x40DF74, 0x40F640) 内） | `0x0040DF80` | 12×CC | ret @`0x0040DF73` | ok | A |"}
  - {target: -, status: hypothesis, text: "| I3 | 0x437600（call at 0x437658） | `0x00437600` | 1×CC | ret @`0x004375FE` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I4 | 0x656C82..（sites 0x656F80 / 0x656FAF） | `0x00656C90` | 14×CC | ret imm16 (c2 iw) @`0x00656C7F` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I5 | 0x6710A5..（site 0x6710DA） | `0x006710B0` | 11×CC | ret @`0x006710A4` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I6 | 0x7B14BE（FUN_007b13a0 ret@0x7B14BA + 3CC の後） | `0x007B14C0` | 3×CC | ret imm16 (c2 iw) @`0x007B14BA` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I7 | 0x7C53B0（FUN_007c5340 ret 8 @0x7C53AB の後） | `0x007C53B0` | 2×CC | ret imm16 (c2 iw) @`0x007C53AB` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I8 | 0x40543A..（FUN_004053e0 ret@0x405439 の後） | `0x00405440` | 6×CC | ret @`0x00405439` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I9 | 0x6A6A9B.. | `0x006A6AA0` | 5×CC | ret imm16 (c2 iw) @`0x006A6A98` | ok | B |"}
  - {target: -, status: hypothesis, text: "| I10 | 0x6A6A9B.. 系の第 2 読手（v081 本文 0x6A6D39） | `0x006A6D10` | 8×CC | ret imm16 (c2 iw) @`0x006A6D05` | ok | B |"}
  - {target: -, status: hypothesis, text: "- **gap 内ブロックの独立性（V127 §3・v096 残点 2 の解消）**: **I1 = 140 個の独立スタブ**（.rdata `0xA2EFF0`–`0xA2F22C` の連続ポインタテーブル 1:1 登録。v081/v096 の「gap = 1 関数」仮定は I1 のみ不成立）/ **I3・I5・I6 = 単一独立関数**（各 1 ブロック）/ **I2・I4・I7・I8・I9・I10 = 同一関数の multi-block・multi-exit**（到達性 BFS で全ブロック到達または死コードと判定）。外部 E8/E9 が gap 中間・末尾ブロックを参照する例は **0/10**（唯一の外部 E8 は I2 の WinMain entry への CRT 呼出し `0x98780E` のみ）。"}
  - {target: -, status: hypothesis, text: "- **V140（本節 (5)-4）との突合**: 新規 66 件は確定 60 / 保留 6 / 除外 0、A 節 214 件は site 検証 pass 150 / fail 64（うち A=41 / B=15 / C=8 はサイト検証の厳しさ起因でデータ由来 E8 は 0）。**I1–I10 は 66 件と重複 0/10**（`0x40DF80` は A 節 214 の pass 150 側）。V140 は「(2)(4b) の記述は独立再検証と一致・報告書改訂不要」と結論しており本節と矛盾しない。"}
  - {target: -, status: hypothesis, text: "00a10eb0,FUN_00a10eb0"}
  - {target: -, status: hypothesis, text: "0040df80,FUN_0040df80"}
  - {target: -, status: hypothesis, text: "00437600,FUN_00437600"}
  - {target: -, status: hypothesis, text: "00656c90,FUN_00656c90"}
  - {target: -, status: hypothesis, text: "006710b0,FUN_006710b0"}
  - {target: -, status: hypothesis, text: "007b14c0,FUN_007b14c0"}
  - {target: -, status: hypothesis, text: "007c53b0,FUN_007c53b0"}
  - {target: -, status: hypothesis, text: "00405440,FUN_00405440"}
  - {target: -, status: hypothesis, text: "006a6aa0,FUN_006a6aa0"}
  - {target: -, status: hypothesis, text: "006a6d10,FUN_006a6d10"}
  - {target: -, status: hypothesis, text: "（表記規則は現行台帳に準拠: アドレス 8 桁ゼロ埋め小文字 hex（例末尾行 `00baf2ed,entry`）、名前 `FUN_` + 8 桁小文字 hex（例 `00401000,FUN_00401000`）。役割名が要る場合は B の拡張ラベル案を使う。）"}
  - {target: -, status: hypothesis, text: "| I1 | `0x00A10EB0` | `FUN_00a10eb0__crt_init_stub` | 12×CC / ret @`0x00A10EA3` | `call 0x7b7250` @`0xA10EB5`（.rdata 登録表 `0xA2EFF0` 経由で起動）/ accept=ok / imm32 参照 1 | **本行のみ追記。残 139 スタブは別途（V148）** | B |"}
  - {target: -, status: hypothesis, text: "| I2 | `0x0040DF80` | `FUN_0040df80__winmain`（**v096 案 `__gap_A` から補正**） | 12×CC / ret @`0x0040DF73` | `call 0x40c350` @`0x40F580`、外部唯一の E8 = CRT `0x98780E` → entry。V127 で「同一関数（WinMain）multi-block・28/30 到達、残 2 は死コード」と判定 | 不要（witness `0x40F488` は同一関数到達可能） | A |"}
  - {target: -, status: hypothesis, text: "| I3 | `0x00437600` | `FUN_00437600__map_owner` | 1×CC / ret @`0x004375FE` | `call 0x7b4010` @`0x437658`（+0x0C map owner）/ accept=ok / 1 ブロック・独立 1 関数 | 必要（単一独立関数） | B |"}
  - {target: -, status: hypothesis, text: "| I4 | `0x00656C90` | `FUN_00656c90__0x66c580_caller_A` | 14×CC / ret imm16 @`0x00656C7F` | `call 0x66c580` @`0x656F80` / `0x656FAF`。V127: スイッチテーブル `0x65731C` 内包で 1 関数仮定が正しい（8 コードブロック全到達） | 不要（witness `0x656F29` は同一関数の内部ブロック） | B |"}
  - {target: -, status: hypothesis, text: "| I5 | `0x006710B0` | `FUN_006710b0__0x66c580_caller_B` | 11×CC / ret @`0x006710A4` | `call 0x66c580` @`0x6710DA` / accept=ok / 1 ブロック・独立 1 関数 | 必要（単一独立関数） | B |"}
  - {target: -, status: hypothesis, text: "| I6 | `0x007B14C0` | `FUN_007b14c0__b43070_reader` | 3×CC / ret imm16 @`0x007B14BA` | `cmp byte ptr [0xb43070],0` disp32 @`0x7B1513`（命令先頭 `0x7B1511`）/ accept=ok / 1 ブロック | 必要（単一独立関数） | B |"}
  - {target: -, status: hypothesis, text: "| I7 | `0x007C53B0` | `FUN_007c53b0__b43070_reader` | 2×CC / ret imm16 @`0x007C53AB` | 同上 disp32 @`0x7C53B2`。V127: 2 ブロック到達 = 同一関数 multi-exit | 必要（entry として登録） | B |"}
  - {target: -, status: hypothesis, text: "| I8 | `0x00405440` | `FUN_00405440__b43070_reader` | 6×CC / ret @`0x00405439` | 同上 disp32 @`0x405588`。V127: head から 2/2 到達・head への imm32 参照 2 本は WinMain 内コード（`0x40E88A` / `0x40F5AF`） | 不要（witness `0x405550` は同一関数の内部ブロック） | B |"}
  - {target: -, status: hypothesis, text: "| I9 | `0x006A6AA0` | `FUN_006a6aa0__b43070_reader` | 5×CC / ret imm16 @`0x006A6A98` | 同上 disp32 @`0x6A6AA2`。V127: 2/2 到達 = 同一関数 multi-exit（前台帳 `FUN_006a6920` の直後 gap） | 必要（entry として登録） | B |"}
  - {target: -, status: hypothesis, text: "| I10 | `0x006A6D10` | `FUN_006a6d10__b43070_reader` | 8×CC / ret imm16 @`0x006A6D05` | 同上 disp32 @`0x6A6D39`。V127: 4/4 到達 = 同一関数 multi-exit 4 経路（前台帳 `FUN_006a6af0` の直後 gap。v081 の `0x6A6A9B..` 一括記載は別 gap の粒度不足） | 必要（entry として登録） | B |"}
  - {target: -, status: hypothesis, text: "- v096 (d)-2 の末尾注記「追記時は witness ブロックの先頭も併記すること」は **V127 の独立性判定により不要化**（I2 `0x40F488` / I4 `0x656F29` / I8 `0x405550` の 3 件はいずれも同一関数の内部ブロック）。参考情報として記録する場合は「独立追記 = 不要」と明示すること。"}
  - {target: -, status: hypothesis, text: "| `v140_e8_66_finalization.md`（新規 66 件 = 確定 60 / 保留 6 / 除外 0、A 節 64 件 = A41/B15/C8、報告書改訂不要） | (4c) と数値体系 | **矛盾なし** — 本タスクで 66 件リストと I1–I10 の重複 **0/10** を機械照合（`0x40DF80` は A 節 pass 150 側）。v140 自身が「(2)(4b) は独立再検証と一致」と宣言 | **V140 突合行を追加**（整合の明示） |"}
  - {target: -, status: hypothesis, text: "| `v132_exception_dispatcher.md`（opcode table 533 行 / 第 2 センチネル opid `0x1171`） | §70.16 (4c) | **無関係（別トピック）・矛盾なし** — 同ファイルは全 361 行で「533 行」は opcode_table.json の行数を指す | 該当なし |"}
  - {target: -, status: hypothesis, text: "5. **書込後検証（差分の局所化）**: (a) bare LF == 0、(b) `(4c)` 出現 == 1、(c) 行数増分 == 挿入行数（挿入前 12,318+1 行相当から +N、N は実挿入行数）、(d) old/new バイト差分が「anchor 直前の挿入テキストのみ」であること（前半一致 + 差分 + 後半一致の 3 分割で照合）、(e) SHA256 が事前 `1B9E3DFF…40627` から意図どおり変化していること。"}
値表: claims.tsv#7958-7998, targets.tsv

# V136: 台帳追記提案の適用ドラフト（RE_EXE_REPORT §70.16 (4c) 追加 + func_list 追記行別紙）

- 作成: 2026-10-27 / タスク: V136（**提案のみ・docs 本体は一切未編集**）/ 優先度: 低。
- 前提: `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl）。
- 出典: `tmp/re/v096_gap_instances_crosscheck.md` (d)-1 / (d)-2（提案のみ・実編集なし）＋ 本ラウンド新知見での補正（§4）。
- 検証対象 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B。VA = 0x400C00 + file_off (.text)、capstone 5.0.7）。
- **docs 未変更証跡（本タスク着手時実測）**: `docs/RE_EXE_REPORT.md` = 1,029,892 B / SHA256 `1B9E3DFFA550478587031E4495A7EE7AF01145F1C3B4771A2E40E75C3FD40627`。本ファイル作成後も同一であること。
- 改行コード: **本ファイルは全行 CRLF**（docs 挿入素材のため。bare LF 0 を書込後に検証済み）。

---

## §1 挿入位置の特定（anchor 実測）

| 項目 | 実測結果 |
|---|---|
| 挿入 anchor 見出し | `#### (5) 残作業`（§70.16 内、現行 (5) 小節の見出し） |
| **anchor 出現回数（docs 全体）** | **1** — 行 12309。ripgrep literal 検索（1 件）と PowerShell `[regex]::Escape` カウント（1 件）の **2 独立手段で一致**。行バイト列 = `23 23 23 23 20 28 35 29 20 E6 AE 81 E4 BD 9C E6 A5 AD`（=`#### (5) 残作業`、半角括弧・半角スペース各 1 個） |
| 直前コンテキスト | 12307 = (4b) の証跡行 `証跡（Git 管理外）: tmp/re/v95b_recall_fix.py …` / 12308 = 空行 / 12309 = anchor 見出し |
| 連番衝突確認 (4b) | `#### (4b) 派生 B` = 出現 **1**（現行小節。無変更） |
| 連番衝突確認 (4c) | `(4c)` = 出現 **0**（未使用 = 追記番号と衝突なし） |
| 改行コード | **CRLF 12,318 / bare LF 0**（完全 CRLF。`(?<!\r)\n` で 0 を実測） |
| 挿入方法 | anchor 行（12309）の**直前**へ (4c) 全文＋末尾 1 空行を挿入。挿入後は anchor が (+N 行) 下方移動するのみで他テキストは無変更（§5 の差分検証で確定させる）。 |

---

## §2 `docs/RE_EXE_REPORT.md` に挿入する新小節 (4c) 全文ドラフト（補正版）

挿入位置: §70.16 (4b) の証跡行＋空行の後、`#### (5) 残作業` の直前。

```markdown
#### (4c) 無名 gap 新实例 10 件の台帳突合（V96・2026-10-25 / V136 補正 2026-10-27）[検証済]

V81 §7-7 の残点 7 に挙がった無名 gap 関数の新实例 10 件（I1–I10）を probe_harness（capstone 5.0.7）で実測し、dec_index 20,465 / Ghidra 台帳 21,597 / V86 UNLABELED 10,175 / V85 18,947 / V92 214 / V96 565 と突合した（出典 `tmp/re/v096_gap_instances_crosscheck.md` (b)(c)(d)。V136 で V127/V140 の知見を反映して補正）。

- **L1 Ghidra 台帳 21,597: 0/10 収録**（全件が無名 gap）。**L2 dec_index 20,465: 0/10**。header-bisect はいずれも前の関数へ誤帰属する（例: `0x437600` → `FUN_00437590`、`0xA10EB0` → `FUN_00a10e50`、`0x40DF80` → `FUN_0040d4d0`）。※dec_index は `// FUN_* @ 0x` ヘッダのみの口径。名前付きヘッダ（V127 実測 767 / v090 記載 684 の乖離は V143 の対象）は含まず、全ヘッダ 21,232 = 20,465 + 767。
- **L3 Copilot 全数列挙 V86: 10/10 収録**（A 節 1 = `0x40DF80` / B 節 9 = imm32 参照のみ）。したがって本節 (3) の「B 節は確定リストに含めない」方針のままでは、この 9 件は**確定扱いにならない**。
- **L4 Cat-3（V127）: 10/10 採用**（`start=YES acc=ok / led=0 / v86=1`）。10 件はいずれも「全ヘッダ 21,232 と台帳 21,597 の双方に不在」= Cat-3a（デコンパイル無領域のエントリ）である。
- 実測 entry と直前境界（V136 で EXE から独立再検証 10/10 PASS。pad 長・terminator アドレスとも v096 実測と一致）:

  | id | v081 記載 | entry | pad | terminator | accept600 | V86 |
  |---|---|---|---:|---|---|---|
  | I1 | 0xA10EB0（call at 0xA10EB5） | `0x00A10EB0` | 12×CC | ret @`0x00A10EA3` | ok | B |
  | I2 | 0x40F5xx（gap [0x40DF74, 0x40F640) 内） | `0x0040DF80` | 12×CC | ret @`0x0040DF73` | ok | A |
  | I3 | 0x437600（call at 0x437658） | `0x00437600` | 1×CC | ret @`0x004375FE` | ok | B |
  | I4 | 0x656C82..（sites 0x656F80 / 0x656FAF） | `0x00656C90` | 14×CC | ret imm16 (c2 iw) @`0x00656C7F` | ok | B |
  | I5 | 0x6710A5..（site 0x6710DA） | `0x006710B0` | 11×CC | ret @`0x006710A4` | ok | B |
  | I6 | 0x7B14BE（FUN_007b13a0 ret@0x7B14BA + 3CC の後） | `0x007B14C0` | 3×CC | ret imm16 (c2 iw) @`0x007B14BA` | ok | B |
  | I7 | 0x7C53B0（FUN_007c5340 ret 8 @0x7C53AB の後） | `0x007C53B0` | 2×CC | ret imm16 (c2 iw) @`0x007C53AB` | ok | B |
  | I8 | 0x40543A..（FUN_004053e0 ret@0x405439 の後） | `0x00405440` | 6×CC | ret @`0x00405439` | ok | B |
  | I9 | 0x6A6A9B.. | `0x006A6AA0` | 5×CC | ret imm16 (c2 iw) @`0x006A6A98` | ok | B |
  | I10 | 0x6A6A9B.. 系の第 2 読手（v081 本文 0x6A6D39） | `0x006A6D10` | 8×CC | ret imm16 (c2 iw) @`0x006A6D05` | ok | B |

- **gap 内ブロックの独立性（V127 §3・v096 残点 2 の解消）**: **I1 = 140 個の独立スタブ**（.rdata `0xA2EFF0`–`0xA2F22C` の連続ポインタテーブル 1:1 登録。v081/v096 の「gap = 1 関数」仮定は I1 のみ不成立）/ **I3・I5・I6 = 単一独立関数**（各 1 ブロック）/ **I2・I4・I7・I8・I9・I10 = 同一関数の multi-block・multi-exit**（到達性 BFS で全ブロック到達または死コードと判定）。外部 E8/E9 が gap 中間・末尾ブロックを参照する例は **0/10**（唯一の外部 E8 は I2 の WinMain entry への CRT 呼出し `0x98780E` のみ）。
- **規則検証**: 成果物に `ret+4×CC` 規則は存在しない（実装は terminator + 1..31×CC）。`ret + 1..3×int3` の細境界で取り逃す实例は **0 件**（pad 1..3 は規則の範囲内）。実際の可視性損失は witness ブロックが adjacent / pad=0 である 3 件（**I2・I4・I8**）= v95b の `adjacent` クラスと同型。
- **台帳追記の単位（V96 (d)-1 からの補正）**: 後続ブロックを別関数として併記すべきは **I1 のみ**（残り 139 スタブの扱いは V148 の対象）。**I2–I10 の 9 件は gap 先頭 entry の登録のみで足りる**（後続ブロックは同一関数の内部ブロックであり、独立追記は誤登録になる）。func_list 相当の追記行は別紙（`tmp/re/v136_doc_append.md` §3）を参照。
- **V140（本節 (5)-4）との突合**: 新規 66 件は確定 60 / 保留 6 / 除外 0、A 節 214 件は site 検証 pass 150 / fail 64（うち A=41 / B=15 / C=8 はサイト検証の厳しさ起因でデータ由来 E8 は 0）。**I1–I10 は 66 件と重複 0/10**（`0x40DF80` は A 節 214 の pass 150 側）。V140 は「(2)(4b) の記述は独立再検証と一致・報告書改訂不要」と結論しており本節と矛盾しない。
```

（この (4c) ブロック = **実測 26 行**（31〜56 行目: 見出し 1 + 空行 2 + 冒頭 1 + 箇条書き 3 + 表導入 1 + 表 12 + 末尾箇条書き 4 + 空行 2、閉じ ` ``` ` フェンスを除く）。適用時は anchor 直前へ **26 行 + 末尾空行 1 行 = 計 27 行**を挿入する（既存の空行 12308 が (4b) との区切りになる）。§5 の行数増分 assert はこの 27 と突き合わせること。）

---

## §3 `func_list_new.txt` 追記行の別紙（I1–I10・本体は未編集）

### A. Ghidra 台帳形式（`<addr小文字8桁>,<name>`。そのまま貼れる 10 行）

```
00a10eb0,FUN_00a10eb0
0040df80,FUN_0040df80
00437600,FUN_00437600
00656c90,FUN_00656c90
006710b0,FUN_006710b0
007b14c0,FUN_007b14c0
007c53b0,FUN_007c53b0
00405440,FUN_00405440
006a6aa0,FUN_006a6aa0
006a6d10,FUN_006a6d10
```

（表記規則は現行台帳に準拠: アドレス 8 桁ゼロ埋め小文字 hex（例末尾行 `00baf2ed,entry`）、名前 `FUN_` + 8 桁小文字 hex（例 `00401000,FUN_00401000`）。役割名が要る場合は B の拡張ラベル案を使う。）

### B. 拡張ラベル案（v096 (d)-2 を V127 補正版へ補正）

| # | entry VA | 推定関数名（拡張ラベル案） | pad / terminator | 根拠（実測） | 独立追記 | V86 |
|---|---|---|---|---|---|---|
| I1 | `0x00A10EB0` | `FUN_00a10eb0__crt_init_stub` | 12×CC / ret @`0x00A10EA3` | `call 0x7b7250` @`0xA10EB5`（.rdata 登録表 `0xA2EFF0` 経由で起動）/ accept=ok / imm32 参照 1 | **本行のみ追記。残 139 スタブは別途（V148）** | B |
| I2 | `0x0040DF80` | `FUN_0040df80__winmain`（**v096 案 `__gap_A` から補正**） | 12×CC / ret @`0x0040DF73` | `call 0x40c350` @`0x40F580`、外部唯一の E8 = CRT `0x98780E` → entry。V127 で「同一関数（WinMain）multi-block・28/30 到達、残 2 は死コード」と判定 | 不要（witness `0x40F488` は同一関数到達可能） | A |
| I3 | `0x00437600` | `FUN_00437600__map_owner` | 1×CC / ret @`0x004375FE` | `call 0x7b4010` @`0x437658`（+0x0C map owner）/ accept=ok / 1 ブロック・独立 1 関数 | 必要（単一独立関数） | B |
| I4 | `0x00656C90` | `FUN_00656c90__0x66c580_caller_A` | 14×CC / ret imm16 @`0x00656C7F` | `call 0x66c580` @`0x656F80` / `0x656FAF`。V127: スイッチテーブル `0x65731C` 内包で 1 関数仮定が正しい（8 コードブロック全到達） | 不要（witness `0x656F29` は同一関数の内部ブロック） | B |
| I5 | `0x006710B0` | `FUN_006710b0__0x66c580_caller_B` | 11×CC / ret @`0x006710A4` | `call 0x66c580` @`0x6710DA` / accept=ok / 1 ブロック・独立 1 関数 | 必要（単一独立関数） | B |
| I6 | `0x007B14C0` | `FUN_007b14c0__b43070_reader` | 3×CC / ret imm16 @`0x007B14BA` | `cmp byte ptr [0xb43070],0` disp32 @`0x7B1513`（命令先頭 `0x7B1511`）/ accept=ok / 1 ブロック | 必要（単一独立関数） | B |
| I7 | `0x007C53B0` | `FUN_007c53b0__b43070_reader` | 2×CC / ret imm16 @`0x007C53AB` | 同上 disp32 @`0x7C53B2`。V127: 2 ブロック到達 = 同一関数 multi-exit | 必要（entry として登録） | B |
| I8 | `0x00405440` | `FUN_00405440__b43070_reader` | 6×CC / ret @`0x00405439` | 同上 disp32 @`0x405588`。V127: head から 2/2 到達・head への imm32 参照 2 本は WinMain 内コード（`0x40E88A` / `0x40F5AF`） | 不要（witness `0x405550` は同一関数の内部ブロック） | B |
| I9 | `0x006A6AA0` | `FUN_006a6aa0__b43070_reader` | 5×CC / ret imm16 @`0x006A6A98` | 同上 disp32 @`0x6A6AA2`。V127: 2/2 到達 = 同一関数 multi-exit（前台帳 `FUN_006a6920` の直後 gap） | 必要（entry として登録） | B |
| I10 | `0x006A6D10` | `FUN_006a6d10__b43070_reader` | 8×CC / ret imm16 @`0x006A6D05` | 同上 disp32 @`0x6A6D39`。V127: 4/4 到達 = 同一関数 multi-exit 4 経路（前台帳 `FUN_006a6af0` の直後 gap。v081 の `0x6A6A9B..` 一括記載は別 gap の粒度不足） | 必要（entry として登録） | B |

- **「独立追記」列の意味**: 本別紙 A の行として台帳に 1 行追加してよい単位（= 実在の関数エントリ）。`不要` は「gap 先頭 entry の行には含めるが、witness ブロック先頭を**別行として追加しない**」（V127 判定で同一関数の内部ブロック = 別登録すると二重登録になる）。
- v096 (d)-2 の末尾注記「追記時は witness ブロックの先頭も併記すること」は **V127 の独立性判定により不要化**（I2 `0x40F488` / I4 `0x656F29` / I8 `0x405550` の 3 件はいずれも同一関数の内部ブロック）。参考情報として記録する場合は「独立追記 = 不要」と明示すること。
- 全 10 件は (4c) 表のとおり台帳 0/10・dec_index 0/10 で、追記は「新規行の追加」のみ（既存行の変更・削除は発生しない）。

---

## §4 補正の要否判定（本ラウンド新知見との突合）

| 新知見 | 与件 | 突合結果 | 要否 |
|---|---|---|---|
| `v127_labelless_cat3.md` §1（Cat-3 規則・名前付きヘッダ 767 vs v090 の 684 = +83 乖離、全ヘッダ 21,232） | (d)-1 の「dec_index 20,465 / 台帳 21,597」口径 | **矛盾なし**（20,465・21,597 は v127 と一致。767/684 は Cat-2 口径の問題で本節数値に影響なし） | **注記を追加**（(4c) 冒頭の ※注。V143 の対象であること明記） |
| `v127_labelless_cat3.md` §1-4 / Cat-3 出力（`v127_cat3_out.txt`） | 10 件の Cat-3 収録 | **矛盾なし・むしろ強化** — 本タスクで 10/10 が `start=YES acc=ok / led=0 / v86=1` で採用済みを実測（pad 値・insns も v096 と一致） | **L4 行を追加**（(d)-1 に無かった収録段階） |
| `v127_labelless_cat3.md` §3（gap 内複数ブロックの独立性 I1–I10 全数判定） | (d)-1 の「親関数単位」記述・v096 残点 2「ブロックの独立性は未判定」・最終文「後続ブロックも対象に含める必要がある」 | **矛盾あり → 補正** — 判定済み（I1=140 独立スタブ / I3・I5・I6=単一独立 / I2・I4・I7・I8・I9・I10=同一関数 multi-block、外部 E8/E9 の中間・末尾参照 0/10）。最終文の一般論は **I1 のみ該当**に限定 | **補正 C1・C2**（独立性ブロックを追記、追記単位文を書き換え） |
| `v127_labelless_cat3.md` R6（V148: I1 の 139 ブロックは V136 案 1 行でカバー不能） | (d)-2 の I1 行 | **矛盾あり → 補正** — I1 行の注記に「残 139 スタブは別途（V148）」を明記 | **補正 C3** |
| (d)-2 末尾「witness ブロック先頭も併記」 | V127 判定 | **矛盾あり → 補正** — witness 3 件（I2/I4/I8）は同一関数の内部ブロック = 独立追記は誤登録。「独立追記」列を設けて不要と明示 | **補正 C4** |
| (d)-2 I2 の推定名 `FUN_0040df80__gap_A (…later block)` | V127 の「同一関数（WinMain）multi-block」判定 | **矛盾あり → 補正** — `FUN_0040df80__winmain` に変更（v090 CFG「境界外転移 0」と整合） | **補正 C5** |
| `v140_e8_66_finalization.md`（新規 66 件 = 確定 60 / 保留 6 / 除外 0、A 節 64 件 = A41/B15/C8、報告書改訂不要） | (4c) と数値体系 | **矛盾なし** — 本タスクで 66 件リストと I1–I10 の重複 **0/10** を機械照合（`0x40DF80` は A 節 pass 150 側）。v140 自身が「(2)(4b) は独立再検証と一致」と宣言 | **V140 突合行を追加**（整合の明示） |
| `v132_exception_dispatcher.md`（opcode table 533 行 / 第 2 センチネル opid `0x1171`） | §70.16 (4c) | **無関係（別トピック）・矛盾なし** — 同ファイルは全 361 行で「533 行」は opcode_table.json の行数を指す | 該当なし |
| `v133` ファイル | 参照予定 | **不存在**（`tmp/re/` に v133–v136 の既存ファイル無し。v132 の次は v137） | 該当なし |
| `x001_data_relmap.md` L49 / L117 / L254 | 「(4c) 追記案は V136 で承認待ち」「台帳追記提案（v096 (d)）は V136 承認待ちのまま未適用」 | **整合**（本タスクがまさにその適用提案）。L254 の「V140 未着手」は同ファイル作成時点の記述で現状（v140 完了）より古いが docs 本体に波及しないため提案修正不要 | 該当なし（親セッション判断で L254 更新可） |

**総合判定: 補正あり（5 箇所 C1–C5）＋追記 3 箇所（L4 / V140 突合 / 767 注記）。v096 (d)-1/-2 の数値（10 件の entry・pad・terminator・収録段階）は全面的に維持。**

---

## §5 適用手順チェックリスト（ユーザー承認後に親セッションが実施）

1. **.bak 排番**: `docs/` 直下の既存は `RE_EXE_REPORT.md.bak15` のみを確認済み → **`RE_EXE_REPORT.md.bak16`** を作成（バイト完全コピー。作成前に `RE_EXE_REPORT.md.bak*` を再列挙し 16 が未使用であることを確認。既に存在したら 17 以降へ）。
2. **anchor assert（書込前）**: `docs/RE_EXE_REPORT.md` 中で `#### (5) 残作業` の出現回数 **== 1**、`(4c)` の出現回数 **== 0**。いずれも不一致なら**即中止**（本提案の実測は 1 / 0。ファイルが他セッションで変わっていないかの再確認を兼ねる）。
3. **挿入素材の CRLF 正規化**: §2 の (4c) ブロックを行分割し、全行末を `\r\n` に正規化（bare LF == 0 を事前 assert。bare LF が混入したまま書くと docs の完全 CRLF 性が壊れる）。
4. **原子書込**: 全体を一時ファイル（例 `RE_EXE_REPORT.md.tmp_v136`）へ書込 → 一時ファイル側で CRLF / 行数 / anchor 位置を再 assert → `os.replace`（または `[IO.File]::Replace`）で本体へ移し替え。途中失敗で本体が半端にならないこと。
5. **書込後検証（差分の局所化）**: (a) bare LF == 0、(b) `(4c)` 出現 == 1、(c) 行数増分 == 挿入行数（挿入前 12,318+1 行相当から +N、N は実挿入行数）、(d) old/new バイト差分が「anchor 直前の挿入テキストのみ」であること（前半一致 + 差分 + 後半一致の 3 分割で照合）、(e) SHA256 が事前 `1B9E3DFF…40627` から意図どおり変化していること。
6. **`python "%TEMP%\opencode\round_verify.py"` → `== RESULT: ALL OK ==`**（`docs\RE_EXE_REPORT.md` の CRLF=True 判定・行数・baks 数を含む統合チェック）。
7. **変更範囲の宣言**: 変更は `docs/RE_EXE_REPORT.md` のみ。`docs/` 他ファイル・`tmp/re/` 既存ファイル・`func_list_new.txt`（読取専用）・`TODO_re49.md`・`session-memory.json`・`plan.md`・git 操作は**一切なし**。§3 別紙の適用（func_list 追記）自体は別タスク（現行仕様では func_list_new.txt は読取専用のまま）。
8. **不達時のフォールバック**: 5・6 のいずれか失敗時は `RE_EXE_REPORT.md.bak16` から復元し、本提案ファイル §2 と実ファイルの差分を報告して再提案。

---

## §6 本タスクの成果物・証跡（docs は未編集）

| 種別 | パス / 内容 |
|---|---|
| **本成果物（新規）** | `C:\Users\hiroki.kogarumai\Oblivion_Android\tmp\re\v136_doc_append.md`（UTF-8 / CRLF） |
| VA 再検証スクリプト（新規・%TEMP%） | `%TEMP%\opencode\v136_verify.py` → `v136_verify_out.txt`（10/10 PASS: pad 12/12/1/14/11/3/2/6/5/8、terminator アドレスも v096 完全一致） |
| 読取のみの参照 | `docs/RE_EXE_REPORT.md` §70.16、`tmp/re/v096_gap_instances_crosscheck.md`、`v127_labelless_cat3.md`、`v140_e8_66_finalization.md`、`v132_exception_dispatcher.md`、`x001_data_relmap.md`、`%TEMP%\opencode\func_list_new.txt`（読取専用・無改変）、`docs/Oblivion_decompiled.c`（ヘッダ検索のみ）、`v86_unlabeled_scan.txt` |
| 独立再検証の結果 | 台帳収録 0/10・decompiled ヘッダ収録 0/10・V86 収録 10/10・V127 Cat-3 採用 10/10・V140 66 件との重複 0/10・EXE 直前境界 10/10 PASS |
| 未実施（禁止事項） | docs 本体の編集、git、`TODO_re49.md` / `session-memory.json` / `plan.md` / `func_list_new.txt` の編集、既存 tmp/re ファイルの上書き |
