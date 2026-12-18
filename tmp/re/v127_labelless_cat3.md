id: v127
title: V127: ラベルなし関数列挙の第3カテゴリ（デコンパイル無領域）と gap 内複数ブロックの独立性判定
claim: Seed A（既存規則の再現）**: terminator（ret / ret imm16 / jmp / jmp[abs] / jmp reg / iret / hlt / ud2）+ 直後に **1..63×0xCC** → 境界候補 **33,098**。※V86 の「terminator + 1..31×CC」
status: confirmed
kind: 確定
targets: 0x40D800, 0x98769C, 0x98787C, 0x40DF80, 0x497B50, 0x980000, 0xA2EFF0, 0x401000, 0x405150, 0x40F640, 0x600000, 0x65731C
evidence: 本文参照
created: 2026-10-26
split: none
claims:
  - {target: -, status: hypothesis, text: "- 前提: `python \"%TEMP%\\opencode\\probe_harness.py\" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl）。"}
  - {target: -, status: hypothesis, text: "- 対象: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B）。.text = VA 0x401000–0xA27C39（6,450,233 B、`probe_harness` のセクションテーブルから取得、const=0x400C00）。decompiled.c = `docs/Oblivion_decompiled.c` 1,066,496 行を enumerate(f,1) で 1 回走査。"}
  - {target: -, status: hypothesis, text: "| 台帳に登録済だが **decompiled ヘッダが 1 件も無い**関数 | **365**（全員 FUN 名義） | 例 FUN_00500450/00500570/005005f0…。該当 VA を本文全文検索 → **0 言及**（＝デコンパイル出力自体が欠落）。→ **Cat-3b**（§1-7） |"}
  - {target: -, status: hypothesis, text: "- **Seed A（既存規則の再現）**: terminator（ret / ret imm16 / jmp / jmp[abs] / jmp reg / iret / hlt / ud2）+ 直後に **1..63×0xCC** → 境界候補 **33,098**。※V86 の「terminator + 1..31×CC」の境界候補 33,098 と**完全一致**（pad 32..63 は 0 件 = 上位拡張しても増分なし）。ただし本規則は terminator 判定を **term_kind（命令長整合バージョン）**に統一（後述 2-1）。"}
  - {target: -, status: hypothesis, text: "- **Seed B（新規・pad 非依存）**: .text 内の **E8/E9 直接分岐先 17,921**（E8 14,186 / E9 4,600。E8 の総数は v096 の「E8 ターゲット 14,186」と一致）。台帳外に着地するもの: E8 565（v096 の 565 と一致）/ E9 3,388。**pad=0・prologue 無しの入口（0x40D800, 0x98769C 型）を拾う**ための系統。"}
  - {target: -, status: hypothesis, text: "| 0x4052F0 | A(12×CC)+B(E8@0x40E865) | term=ret / accept=ok / dist=608（前台帳 FUN_00405090 = v090 の誤帰属先と一致） | **採用** | [0x405150, 0x405370) 3 エントリ |"}
  - {target: -, status: hypothesis, text: "| 0x40D800 | **B のみ**（E8@0x40F270。pad=0 = V86 規則では不可視） | term=ret 直前隣接 / accept=ok | **採用** | [0x40D800, 0x40F640) 2 エントリ（WinMain 域） |"}
  - {target: -, status: hypothesis, text: "| 0x40DF80 | A(12×CC)+B(E8@0x98780E) | term=ret / accept=ok | **採用** | 同上 |"}
  - {target: -, status: hypothesis, text: "| 0x497B50 | A(13×CC)+B(E8@0x40F5CA) | term=ret / accept=ok / dist=48（前台帳 FUN_00497b20 = 誤帰属先と一致） | **採用** | [0x497B50, 0x497BF0) |"}
  - {target: -, status: hypothesis, text: "| 0x98769C | **B のみ**（E9@0x987881。pad=0） | term=ret 直前隣接 / accept=ok | **採用** | [0x987637, 0x987886) 3 エントリ — **v090 記載の 0x98769C–0x98787B を完全包含**、entry スタブ 0x98787C–0x987885 も領域内 |"}
  - {target: -, status: hypothesis, text: "追加確認: v080 既知の **0x7B8530（A+B）・0x405150（A）も採用**、**0x50AA20 は台帳登録済 → Cat-3b**（ヘッダ無し）。"}
  - {target: -, status: hypothesis, text: "**既知の検出不能例**: `0x98787C`（CRT entry スタブ `call ___security_init_cookie; jmp 0x98769C`）は **Seed A/B とも該当なし**（pad=0 かつ E8/E9 先頭でもない = v090 §5-1 の動的接続）。ただし上記のとおり**領域 [0x987637, 0x987886) には包含される**（エントリ点としては未検出 = 残点 R4）。"}
  - {target: -, status: hypothesis, text: "- **除外 47 件**: 43 件は V86 の `is_terminator` が x87/即値バイトで誤一致した**偽境界**（例 0x47C6D5: 直前 `…de e5 d9` の 0xE5 が E0-E7 一致 / 0x59F081: `8b cf e8` の 0xCF が iret 一致）。**全 43 件が V86 C 節（無参照）**＝ V86 が自己申告していた \"boundary false positives\" の実体。term_kind（命令長整合）版では terminator 扱いしない → 第3カテゴリから正しく除外。残る 4 件は dist<16（V87 の interior 4 と同一集合: 0x73863C / 0x73EF3B / 0x990D10 / 0x9A9D50）。"}
  - {target: -, status: hypothesis, text: "- **追加 133 件**: すべて pad 非依存（Seed B のみ）で、E8/E9 分岐先 + terminator 直前隣接 + accept ok。例: 0x40D800 / 0x42C970 / 0x42F610 / 0x4F5060（fldz 先頭群 8 件）/ 0x7B81A0 / 0x98769C / 0x98349C ほか。"}
  - {target: -, status: hypothesis, text: "領域 = **最初の Cat-3 エントリ から 直近のヘッダ/台帳境界（.text 端で clamp）まで**。総バイト = **891,072 B（0xD98C0、.text の 13.81%、平均領域 392 B）**。※これは「decompiled.c にコードが存在しない」バイト数の**下限**（前台帳本体の終端より前は数えていない）。"}
  - {target: -, status: hypothesis, text: "| 0x401000–0x600000 | 1,078 | 700 | 162,022 |"}
  - {target: -, status: hypothesis, text: "| 0x600000–0x800000 | 1,561 | 859 | 229,821 |"}
  - {target: -, status: hypothesis, text: "| 0x800000–0x980000 | 747 | 496 | 88,631 |"}
  - {target: -, status: hypothesis, text: "| 0x980000–0x9C0000 | 399 | 72 | 206,397 |"}
  - {target: -, status: hypothesis, text: "| 0x9C0000–0xA00000 | 1,692 | 64 | 87,616 |"}
  - {target: -, status: hypothesis, text: "| 0xA00000–0xA27C39 | 4,784 | 81 | 116,585 |"}
  - {target: -, status: hypothesis, text: "- 最大領域: `[0x9A9D80, 0x9D8020)` 189,088 B / 668 エントリ（前台帳 D3DXVec4Transform @0x9A9D44 直後〜次境界まで**189KB に Ghidra 関数が 1 件も無い**）/ `[0x9E6310, 0x9F1C00)` 47,344 B / 832 / `[0xA001F0, 0xA0A290)` 41,120 B / 2,294（**16B 揃えの微型スタブ列**、byte probe で `call X; mov [global],eax; ret` + CC パッドを確認）/ `[0xA0A300, 0xA10E50)` 27,472 B / 1,450 / `[0x40D800, 0x40F640)` 7,744 B / 2（= 0x40D800 + WinMain 0x40DF80、v090 の知見と一致）。"}
  - {target: -, status: hypothesis, text: "- byte probe 例: `00A00200 e8ebb8cbff a368c2b300 c3 cc…` → `call 0x6bbaf0 ; mov dword ptr [0xb3c268], eax ; ret`（実コード）。`009E6310` → `fld dword ptr [0xa2fe7c]; …`（実コード）。"}
  - {target: -, status: hypothesis, text: "- **Cat-3 から無作為に 30 件**（seed=20261026）を抽出し、直近ヘッダ関数の decompiled 本文と、エントリ直後 64B の命令オペランド（アドレス範囲の即値/disp）を照合。**一致 3/30**。"}
  - {target: -, status: hypothesis, text: "- 3 件を個別精査: ①0x981E0B / ②0x749FE0 は**直近ヘッダ自身のアドレス（0x981DDC / 0x749EE0）をオペランドに持つ**（＝むしろ独立関数が encloser を参照している構造）、③0x6A4560 は共有グローバル 0xB30AAC の一致。**いずれも本文包含の証拠ではなく見かけ一致 → 実質 0/30**。"}
  - {target: -, status: hypothesis, text: "- **positive control**: 台帳関数の体内点（関数先頭 +0x30）20 件で同じ照合 → 8/20 一致（ヒューリスティックの感度 40%。低感度なので 0/30 は「包含なし」の十分な証拠になる）。"}
  - {target: -, status: hypothesis, text: "| I1 | 140 | **0**（raw jcc 1 件は命令中 = 偽） | **1/140** | **全 140 ブロックに 1 本ずつ**、参照先は .rdata 0xA2EFF0–0xA2F22C の**連続ポインタテーブル** | **独立関数群（140 個の登録スタブ）** — multi-exit ではない |"}
  - {target: -, status: hypothesis, text: "| I2 | 30 | E8 **1 件のみ = CRT 0x98780E → head 0x40DF80**（v090 検証済の `push 0x400000/push 0/push eax/push ecx; call`）。内部 E9 7 本（tail-jmp） | **28/30**（死: block5=37 命令, block7=3 命令 = 40 命令） | head 0 / 非 head 0 | **同一関数（WinMain）multi-block**。witness ブロック 29 @0x40F488 も先頭から到達。到達不能 2 ブロックは外部入力・imm32 皆無 = 死コード（独立エントリの証拠なし） |"}
  - {target: -, status: hypothesis, text: "| I3 | 1 | 0 | 1/1 | 1（0xA36C0C = .rdata） | **単一ブロック = 独立 1 関数**（multi-exit 論点なし） |"}
  - {target: -, status: hypothesis, text: "| I4 | 9 | **0**（raw jcc 4 件すべて命令中 = 偽） | **8/8（コード 8 ブロック）**。block3 の `jmp dword ptr [edx*4 + 0x65731C]` = スイッチテーブル 3 エントリ `0x656ED2 / 0x656F29 / 0x656F30` → block4,5 へ辺を張って到達化。残る block8 = **テーブル本体（データ領域）**で code 非該当 | head の imm32 2 本 = 自テーブル 0x65731C/0x657320 | **同一関数（スイッチ分岐含む multi-block）**。v081 の「無名 gap 関数 A = [0x656C82,0x657340) は 1 関数」仮定は**正しい**（witness 2 箇所の `call 0x66c580` は同一関数内） |"}
  - {target: -, status: hypothesis, text: "| I5 | 1 | 0 | 1/1 | 1（0xA73A68） | **単一ブロック = 独立 1 関数** |"}
  - {target: -, status: hypothesis, text: "| I6 | 1 | 0 | 1/1 | 1（0xA8D084） | **単一ブロック = 独立 1 関数** |"}
  - {target: -, status: hypothesis, text: "| I8 | 2 | 0（raw jcc 1 件偽） | **2/2（witness ブロック 1 @0x405550 到達）** | head 2 = **WinMain 内コード 0x40E88A / 0x40F5AF** からの絶対参照 | **同一関数 multi-block**。v096 の「witness は別ブロック・規則 NG」も、ブロックとしては head から到達可能と解消 |"}
  - {target: -, status: hypothesis, text: "| I9 | 2 | 0（raw EB 1 件偽） | 2/2 | head 1（0xA76C90） | **同一関数 multi-exit** |"}
  - {target: -, status: hypothesis, text: "| I10 | 4 | 0（raw jcc 8 件すべて偽） | 4/4 | head 1（0xA76C70） | **同一関数 multi-exit（4 経路、全部 ret 4）** |"}
  - {target: -, status: hypothesis, text: "2. **raw バイト走査の E8/E9 以外（EB・条件 jcc）は 19 件すべて命令境界検証で偽**（分岐オペコードに見える 0x7x/0xEB バイトが ModRM/即値として命令の中に埋まっていた）。→ gap 判定で使える外部分岐は **E8/E9 のみ**、というタスク指示の妥当性が定量的に確認された。"}
  - {target: -, status: hypothesis, text: "3. **I1 は v081/v096 の「1 関数」仮定と最も異なる**: gap 先頭は `.rdata` テーブル 0xA2EFF0 起動の 6 命令スタブ、残り 139 ブロックは先頭から到達不能かつ**すべてが .rdata テーブル登録済み**（各 16B 前後の微型スタブ、`push 文字列; call 0x981FB4; pop; ret` 型等）。**140 個の独立関数**。"}
  - {target: -, status: hypothesis, text: "| スクリプト（すべて新規・%TEMP%\\opencode 配下） | `v127_scan.py`（全 .text 再走査 + サンプル照合）/ `v127_reconcile.py`（V86 突合・named/台帳調査）/ `v127_gap_indep.py`（10 gap 全ブロック解析）/ `v127_gap_validate.py`（テーブル辺・命令境界検証・imm32 追跡）/ `v127_stats.py`（領域統計・0x98787C/I2 死ブロック・サンプル精査）/ `v127_fix.py`（領域 clamp 再計算）/ `v127_named_check.py`（named 767 口径確認） |"}
  - {target: -, status: hypothesis, text: "| R3 | **V145: seed-B 新規 133 件の個別 triage と台帳追記候補化** | 高 | pad 非依存で新たに検出した 133 エントリ（0x40D800/0x497B50/0x98769C 等 v090 役割判明済 3 件 + 残 130 件）。呼び出し元分類（E8/E9 site の実在検証込み）で V86 A/B/C 相当の確定ラベルを付与し、V136 の台帳追記提案リストへ合流。 |"}
  - {target: -, status: hypothesis, text: "| R4 | **V146: pad=0 かつ非分岐先エントリ（0x98787C 型）の第 3 シード要否検討** | 中 | CRT entry スタブ 0x98787C は Seed A/B とも不該当（ret 直後隣接 + 外部分岐先ではない + v090 §5-1 の動的接続）。領域には包含されるがエントリ点として可視化するには「terminator 直後隣接 + accept」の無条件許容が必要。誤検出率（data 混入）見積もりを先に出すことを条件に。 |"}
  - {target: -, status: hypothesis, text: "| R5 | **V147: tail 帯域の巨大 Cat-3 領域（D3DX/CRT/16B スタブ帯）の同定と Ghidra 欠落理由の調査** | 高 | `[0x9A9D80,0x9D8020)` 189KB/668 エントリ、`[0xA001F0,0xA0A290)` 41KB/2,294 エントリ等、0x980000 以降に全 Cat-3 の 63%（6,475 件）が集中。Ghidra が 189KB に 1 関数も登録していない理由（分析未到達か関数削除履歴か）と、帯域の正体（D3DX ライブラリ/CRT/16B 揃えスロット）の同定。 |"}
  - {target: -, status: hypothesis, text: "| R6 | **V148: I1 の 140 スタブ群（0xA10EB0–0xA12380 + .rdata テーブル 0xA2EFF0–0xA2F22C）の役割解読と登録** | 中 | 各スタブはテーブル 1 エントリ対 1 スタブで独立登録。テーブルの読み手（dispatcher）特定と、func_list 相当への追記（V136 案の I1 1 行ではカバーできない 139 ブロックの扱いを含む）。 |"}
値表: claims.tsv#6588-6629, targets.tsv

# V127: ラベルなし関数列挙の第3カテゴリ（デコンパイル無領域）と gap 内複数ブロックの独立性判定

- 作成: 2026-10-26 / タスク: V127（優先度: 高）/ 出典: `tmp/re/v090_b350d8_triangle.md` §5-3 + `tmp/re/v096_gap_instances_crosscheck.md` 残点 2。
- 前提: `python "%TEMP%\opencode\probe_harness.py" selftest` → **4/4 PASS**（bytes@0x504050 / bytes@0x4FB580 / string@0xA7035C / opid0x0015 impl）。
- 対象: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B）。.text = VA 0x401000–0xA27C39（6,450,233 B、`probe_harness` のセクションテーブルから取得、const=0x400C00）。decompiled.c = `docs/Oblivion_decompiled.c` 1,066,496 行を enumerate(f,1) で 1 回走査。
- 編集範囲: 既存ファイルは一切読取のみ。成果物は本新規 1 ファイルのみ。新規スクリプトは `%TEMP%\opencode\v127_*.py`。`func_list_new.txt`（共有台帳）は読み取り専用。git / docs / TODO_re49.md / session-memory.json は無変更。

---

## (0) 前提事実: ヘッダ・台帳の清点

decompiled.c のヘッダは全種を突合して数えた（`^// (.+?) @ 0x(HEX)$`、1 回走査）。

| 台帳 | 件数 | 備考 |
|---|---:|---|
| `// FUN_* @ 0x` ヘッダ = **dec_index** | **20,465** | v090/v096 の記載と一致 |
| `// 名前付き @ 0x` ヘッダ | **767** | v090 は 684 と記載（→ **+83 の乖離。残点 R1**）。VA 集合は台帳 non-FUN 行 767 と**完全一致**（named-only 0 / ledger-only 0）。distinct name = 659（22 名が複数 VA、余剰 108） |
| 全ヘッダ | **21,232** | v090 記載 21,149（差 +83） |
| Ghidra FunctionManager 台帳 `func_list_new.txt` | **21,597**（VA ユニーク 21,597） | FUN 名義 20,830 / 非 FUN 名義 767 |
| 台帳に登録済だが **decompiled ヘッダが 1 件も無い**関数 | **365**（全員 FUN 名義） | 例 FUN_00500450/00500570/005005f0…。該当 VA を本文全文検索 → **0 言及**（＝デコンパイル出力自体が欠落）。→ **Cat-3b**（§1-7） |
| ヘッダはあるが台帳に無い | 0 | ― |

名前付きヘッダの内訳: plain 597 / `thunk_*` 100 / `` `name' ``（rtti/dtor）50 / `FID_conflict:*` 20。

---

## (1) 第3カテゴリの定義と全 .text 再走査結果

### 1-1 カテゴリ体系

| カテゴリ | 定義 | 件数 |
|---|---|---:|
| Cat-1 | `// FUN_* @ 0x` ヘッダあり（dec_index 収録） | 20,465 |
| Cat-2 | `// 名前付き @ 0x` ヘッダあり（**dec_index が無視する**） | 767 |
| **Cat-3b** | 台帳登録済・**ヘッダ無し**（Ghidra は関数だが decompiled.c に無い） | 365 |
| **Cat-3a（本タスクの第3カテゴリ）** | **ヘッダ 21,232 全て無し ∧ 台帳 21,597 全て無し ∧ 前台帳関数の本体外（≥16B）∧ 境界証拠 ∧ コード検証通過** = 「decompiled 自体が存在しない領域」のエントリ | **10,261** |

### 1-2 検出規則（機械的・ret+int3 規則を E8/E9 で補完）

**シード（2 系統の和集合、38,375 点）**

- **Seed A（既存規則の再現）**: terminator（ret / ret imm16 / jmp / jmp[abs] / jmp reg / iret / hlt / ud2）+ 直後に **1..63×0xCC** → 境界候補 **33,098**。※V86 の「terminator + 1..31×CC」の境界候補 33,098 と**完全一致**（pad 32..63 は 0 件 = 上位拡張しても増分なし）。ただし本規則は terminator 判定を **term_kind（命令長整合バージョン）**に統一（後述 2-1）。
- **Seed B（新規・pad 非依存）**: .text 内の **E8/E9 直接分岐先 17,921**（E8 14,186 / E9 4,600。E8 の総数は v096 の「E8 ターゲット 14,186」と一致）。台帳外に着地するもの: E8 565（v096 の 565 と一致）/ E9 3,388。**pad=0・prologue 無しの入口（0x40D800, 0x98769C 型）を拾う**ための系統。

**フィルタ（5 条件すべて充足で Cat-3 採用）**

1. エントリ VA に **ヘッダ（FUN 20,465 ∪ 名前付き 767 = 21,232）が無い**。
2. **台帳 21,597 に無い**（Ghidra 関数開始点ではない）。
3. 直近前台帳開始点から **≥16B 離れている**（V87 の gap 判定と同じ閾値）。
4. **境界証拠**: 直前に well-formed terminator があり（CC/90/00 パッド経由、または直前バイトが terminator）、かつ**その terminator が自分を先頭にする jmp ではない**（fall-in 排除）。
5. **capstone accept600**: 600B 窓で int3/ud2/hlt/iret/invalid が先頭に出ない + ≥3 命令で ret/jmp に到達。

### 1-3 件数

**raw union 38,375 → Cat-3 = 10,261 件 / 2,272 領域 / 891,072 B（.text の 13.81%）**

| bucket | 件数 | 割合(raw) | 意味 |
|---|---:|---:|---|
| x-fun-header | 20,124 | 52.4% | Cat-1（既知 FUN ヘッダに着地）→ 設計上除外 |
| **CAT3** | **10,261** | 26.7% | **第3カテゴリ** |
| x-accept-short | 3,549 | 9.2% | 1..2 命令で ret/jmp（V86 の min3 と同條件で除外） |
| x-no-boundary-term | 3,283 | 8.6% | 直前に terminator なし（E8/E9 生バイト走査の命令中着地が大半） |
| x-named-header | 748 | 1.9% | **Cat-2 に着地（dec_index-only なら誤検出）** |
| x-ledger-no-header | 339 | 0.9% | **Cat-3b**（台帳のみ） |
| x-accept-no-term | 27 | 0.1% | 600B で ret/jmp 不到達 |
| x-interior(<16B) | 27 | 0.1% | 前台帳から 16B 未満（V87 interior に相当） |
| x-int3/invalid-first | 16 | 0.04% | **int3/データ領域への着地** |
| x-fallin-jmp-target | 1 | 0.003% | 直前 jmp の先頭 = 内部ブロック |

**内訳**: seed A のみ 9,761 / 両方 367 / **seed B のみ 133（新規・pad 非依存）** → seed A 系 10,128 + 133 = 10,261。
**参照証拠**（Cat-3 全体）: V86-B（imm32 参照のみ）**9,808** / V86-A（E8 呼出し先）**213** / 新規 seed-B（E8/E9 分岐先）**133** / V86-C（無参照）**107**。
**first mnemonic**: call 3,482 / push 2,761 / mov 2,234（上位 3 で 82.6%）、fld・fldz・fld1 等 x87 系 1,190（11.6%）。

### 1-4 v090 の 5 件: **5/5 収録**

| VA (v090) | seed | 境界実測 | Cat-3 | 収まる領域 |
|---|---|---|---|---|
| 0x4052F0 | A(12×CC)+B(E8@0x40E865) | term=ret / accept=ok / dist=608（前台帳 FUN_00405090 = v090 の誤帰属先と一致） | **採用** | [0x405150, 0x405370) 3 エントリ |
| 0x40D800 | **B のみ**（E8@0x40F270。pad=0 = V86 規則では不可視） | term=ret 直前隣接 / accept=ok | **採用** | [0x40D800, 0x40F640) 2 エントリ（WinMain 域） |
| 0x40DF80 | A(12×CC)+B(E8@0x98780E) | term=ret / accept=ok | **採用** | 同上 |
| 0x497B50 | A(13×CC)+B(E8@0x40F5CA) | term=ret / accept=ok / dist=48（前台帳 FUN_00497b20 = 誤帰属先と一致） | **採用** | [0x497B50, 0x497BF0) |
| 0x98769C | **B のみ**（E9@0x987881。pad=0） | term=ret 直前隣接 / accept=ok | **採用** | [0x987637, 0x987886) 3 エントリ — **v090 記載の 0x98769C–0x98787B を完全包含**、entry スタブ 0x98787C–0x987885 も領域内 |

追加確認: v080 既知の **0x7B8530（A+B）・0x405150（A）も採用**、**0x50AA20 は台帳登録済 → Cat-3b**（ヘッダ無し）。
**既知の検出不能例**: `0x98787C`（CRT entry スタブ `call ___security_init_cookie; jmp 0x98769C`）は **Seed A/B とも該当なし**（pad=0 かつ E8/E9 先頭でもない = v090 §5-1 の動的接続）。ただし上記のとおり**領域 [0x987637, 0x987886) には包含される**（エントリ点としては未検出 = 残点 R4）。

### 1-5 V86 UNLABELED 10,175 との突合

```
V86 10,175 − 偽境界 43 − interior 4 + seed-B 新規 133 = 10,261
```

- **除外 47 件**: 43 件は V86 の `is_terminator` が x87/即値バイトで誤一致した**偽境界**（例 0x47C6D5: 直前 `…de e5 d9` の 0xE5 が E0-E7 一致 / 0x59F081: `8b cf e8` の 0xCF が iret 一致）。**全 43 件が V86 C 節（無参照）**＝ V86 が自己申告していた "boundary false positives" の実体。term_kind（命令長整合）版では terminator 扱いしない → 第3カテゴリから正しく除外。残る 4 件は dist<16（V87 の interior 4 と同一集合: 0x73863C / 0x73EF3B / 0x990D10 / 0x9A9D50）。
- **追加 133 件**: すべて pad 非依存（Seed B のみ）で、E8/E9 分岐先 + terminator 直前隣接 + accept ok。例: 0x40D800 / 0x42C970 / 0x42F610 / 0x4F5060（fldz 先頭群 8 件）/ 0x7B81A0 / 0x98769C / 0x98349C ほか。

### 1-6 領域構造（エントリの集合 → 連続する「ヘッダ無・台帳無」区間）

領域 = **最初の Cat-3 エントリ から 直近のヘッダ/台帳境界（.text 端で clamp）まで**。総バイト = **891,072 B（0xD98C0、.text の 13.81%、平均領域 392 B）**。※これは「decompiled.c にコードが存在しない」バイト数の**下限**（前台帳本体の終端より前は数えていない）。

| 帯域 | エントリ | 領域 | バイト |
|---|---:|---:|---:|
| 0x401000–0x600000 | 1,078 | 700 | 162,022 |
| 0x600000–0x800000 | 1,561 | 859 | 229,821 |
| 0x800000–0x980000 | 747 | 496 | 88,631 |
| 0x980000–0x9C0000 | 399 | 72 | 206,397 |
| 0x9C0000–0xA00000 | 1,692 | 64 | 87,616 |
| 0xA00000–0xA27C39 | 4,784 | 81 | 116,585 |

- **単一エントリ領域 1,523 / 複数エントリ領域 749（最大 2,294 エントリ）**、**≥100 エントリの巨大領域 7 つで全エントリの 54.6%（5,599 件）**を占める二層構造。
- 最大領域: `[0x9A9D80, 0x9D8020)` 189,088 B / 668 エントリ（前台帳 D3DXVec4Transform @0x9A9D44 直後〜次境界まで**189KB に Ghidra 関数が 1 件も無い**）/ `[0x9E6310, 0x9F1C00)` 47,344 B / 832 / `[0xA001F0, 0xA0A290)` 41,120 B / 2,294（**16B 揃えの微型スタブ列**、byte probe で `call X; mov [global],eax; ret` + CC パッドを確認）/ `[0xA0A300, 0xA10E50)` 27,472 B / 1,450 / `[0x40D800, 0x40F640)` 7,744 B / 2（= 0x40D800 + WinMain 0x40DF80、v090 の知見と一致）。
- byte probe 例: `00A00200 e8ebb8cbff a368c2b300 c3 cc…` → `call 0x6bbaf0 ; mov dword ptr [0xb3c268], eax ; ret`（実コード）。`009E6310` → `fld dword ptr [0xa2fe7c]; …`（実コード）。

### 1-7 Cat-3b（参考・別クラス）: 台帳登録済・ヘッダ無し 365 件

本規則の seed + accept を通過するものは **339/365（93%）**。Cat-3a は「台帳にも無い」ので定義上これを含まないが、decompiled.c 単独で見ると同じ「ヘッダ無し」。Ghidra が関数として登録済み＝FunctionManager 上はラベルあり、**decompiled.c 出力のみ欠落**している点が Cat-3a と異なる（→ 残点 R2）。

---

## (2) 誤検出率の見積もり

### 2-1 構造的根拠（なぜ境界は「本体外」を意味するか）

Cat-3 採用には **CC パッド + well-formed terminator**（seed A）か **terminator 直後隣接**（seed B）が必須。Ghidra の逆アスは ret/jmp の後の int3 ランで停止するため、**直前に CC ランがある位置は定義上どの前台帳関数の本体にも含まれない**（＝ヘッダ無 = デコンパイル無）。これは V87 の「interior 4 件」とは独立した強い構造証拠で、残る interior は前台帳が 12–13B のジャンク/微型関数である場合の距離閾値起因（4 件すべて除外済み）。

### 2-2 指定された重複指標

| 指標 | 件数 | 評価 |
|---|---:|---|
| **named-header 767 件との重複** | **748**（着地率 97.5%） | **dec_index（FUN のみ）で第3カテゴリ判定をすると 748 件が「ヘッダ無し」と誤判定**される。本規則は全ヘッダ 21,232 を使うため 0 件。 |
| 台帳のみ（Cat-3b）との重複 | 339 | dec_index-only では同じく誤検出。本規則で除外。 |
| **int3 領域への着地** | 16 | accept が int3/invalid 先頭で棄却。 |
| FUN ヘッダ着地 | 20,124 | 設計上除外（Cat-1）。 |
| interior（前台帳から <16B） | 27 | うち V86 由来 4 = V87 interior と同一。 |
| 偽境界（terminator 誤一致） | 43 | V86 C 節由来。term_kind で全件除外（2-1 の精密化）。 |

**素朴規則（dec_index のみ、フィルタなし）に対する誤検出 = 748 + 339 = 1,087 件**（素朴出力 11,348 件に対し 9.6%）。本規則ではこれらを構造的に 0 にしている。

### 2-3 サンプル本文照合（Cat-3 の「decompiled 無」主張に対する直接検証）

- **Cat-3 から無作為に 30 件**（seed=20261026）を抽出し、直近ヘッダ関数の decompiled 本文と、エントリ直後 64B の命令オペランド（アドレス範囲の即値/disp）を照合。**一致 3/30**。
- 3 件を個別精査: ①0x981E0B / ②0x749FE0 は**直近ヘッダ自身のアドレス（0x981DDC / 0x749EE0）をオペランドに持つ**（＝むしろ独立関数が encloser を参照している構造）、③0x6A4560 は共有グローバル 0xB30AAC の一致。**いずれも本文包含の証拠ではなく見かけ一致 → 実質 0/30**。
- **positive control**: 台帳関数の体内点（関数先頭 +0x30）20 件で同じ照合 → 8/20 一致（ヒューリスティックの感度 40%。低感度なので 0/30 は「包含なし」の十分な証拠になる）。
- **誤検出率の結論**: 第3カテゴリ主張（「decompiled 無」）に対する誤検出は **点推定 0%（0/30）、95% 信頼上限 ≈ 10%（rule of three）**。付加的に、参照証拠あり（E8/E9 346 + imm32 9,808 = 98.96%）が「本物のコード＝関数候補」性を、無参照 107 件（1.04%）が最大の残余リスクを示す。
- 補足: raw union からの除外率 73.3%（28,114/38,375）は「誤検出」ではなく設計上の除外（既知ヘッダ 20,872 を含む）である点に注意。

---

## (3) gap 内複数ブロックの独立性判定（I1–I10 全 10 件）

### 3-1 手法（v096 残点 2 の解消 = 「CC-pad 規則は gap 先頭 1 点しか可視化しない」問題）

1. **全ブロック列挙**: v096 の `chain()`（線形デコードを ret/jmp で分割、CC/90/00 パッドをスキップ）を**逐語再実装** → ブロック数 **10/10 一致**（I1=140 / I2=30 / I3=1 / I4=9 / I5=1 / I6=1 / I7=2 / I8=2 / I9=2 / I10=4）。
2. **外部 E8/E9 参照**: gap 外のサイト → gap 内ターゲットを全 .text から走査。あわせて raw スキャン由来の外部 EB/条件 jcc も**線形逆アスで命令境界検証**（enclosing 関数先頭からデコードして site が命令先頭か）。
3. **到達性**: 各ブロックを capstone でデコードし内部 jmp/jcc/call 辺を抽出、gap 先頭から BFS。**間接 `jmp [reg*4+表]` はテーブルを実読みして辺に加算**。
4. **imm32 参照**: 各ブロック先頭への絶対ポインタ参照数（参照先 VA の実位置も特定しテーブル性を確認）。

### 3-2 判定表

| id | blocks | 外部 E8/E9（命境界検証済） | 到達（先頭起点） | imm32 参照 | **判定** |
|---|---:|---|---:|---|---|
| I1 | 140 | **0**（raw jcc 1 件は命令中 = 偽） | **1/140** | **全 140 ブロックに 1 本ずつ**、参照先は .rdata 0xA2EFF0–0xA2F22C の**連続ポインタテーブル** | **独立関数群（140 個の登録スタブ）** — multi-exit ではない |
| I2 | 30 | E8 **1 件のみ = CRT 0x98780E → head 0x40DF80**（v090 検証済の `push 0x400000/push 0/push eax/push ecx; call`）。内部 E9 7 本（tail-jmp） | **28/30**（死: block5=37 命令, block7=3 命令 = 40 命令） | head 0 / 非 head 0 | **同一関数（WinMain）multi-block**。witness ブロック 29 @0x40F488 も先頭から到達。到達不能 2 ブロックは外部入力・imm32 皆無 = 死コード（独立エントリの証拠なし） |
| I3 | 1 | 0 | 1/1 | 1（0xA36C0C = .rdata） | **単一ブロック = 独立 1 関数**（multi-exit 論点なし） |
| I4 | 9 | **0**（raw jcc 4 件すべて命令中 = 偽） | **8/8（コード 8 ブロック）**。block3 の `jmp dword ptr [edx*4 + 0x65731C]` = スイッチテーブル 3 エントリ `0x656ED2 / 0x656F29 / 0x656F30` → block4,5 へ辺を張って到達化。残る block8 = **テーブル本体（データ領域）**で code 非該当 | head の imm32 2 本 = 自テーブル 0x65731C/0x657320 | **同一関数（スイッチ分岐含む multi-block）**。v081 の「無名 gap 関数 A = [0x656C82,0x657340) は 1 関数」仮定は**正しい**（witness 2 箇所の `call 0x66c580` は同一関数内） |
| I5 | 1 | 0 | 1/1 | 1（0xA73A68） | **単一ブロック = 独立 1 関数** |
| I6 | 1 | 0 | 1/1 | 1（0xA8D084） | **単一ブロック = 独立 1 関数** |
| I7 | 2 | 0（raw EB/jcc 5 件すべて偽） | 2/2 | head 1 | **同一関数 multi-exit**（block1 = 2 命令の末尾片、block0 の内部分岐から到達） |
| I8 | 2 | 0（raw jcc 1 件偽） | **2/2（witness ブロック 1 @0x405550 到達）** | head 2 = **WinMain 内コード 0x40E88A / 0x40F5AF** からの絶対参照 | **同一関数 multi-block**。v096 の「witness は別ブロック・規則 NG」も、ブロックとしては head から到達可能と解消 |
| I9 | 2 | 0（raw EB 1 件偽） | 2/2 | head 1（0xA76C90） | **同一関数 multi-exit** |
| I10 | 4 | 0（raw jcc 8 件すべて偽） | 4/4 | head 1（0xA76C70） | **同一関数 multi-exit（4 経路、全部 ret 4）** |

**判定内訳: 独立関数群 = I1（140 独立スタブ） / 単一独立関数 = I3・I5・I6（各 1 ブロック） / 同一関数 multi-block・multi-exit = I2・I4・I7・I8・I9・I10**。

### 3-3 主要所見

1. **外部 E8/E9 が gap 中間・末尾ブロックを参照している例は 0/10**。唯一の外部 E8（I2）も gap 先頭（WinMain entry）への CRT 呼出しのみ。→ v096 残点 2 の「外部呼出し証拠が無く未判定」は、**全 10 件について「外部分岐入力は gap 先頭にしか無く、中間/末尾は内部到達性またはテーブル参照で決まる」**ことが判明し、判定不能が解消。
2. **raw バイト走査の E8/E9 以外（EB・条件 jcc）は 19 件すべて命令境界検証で偽**（分岐オペコードに見える 0x7x/0xEB バイトが ModRM/即値として命令の中に埋まっていた）。→ gap 判定で使える外部分岐は **E8/E9 のみ**、というタスク指示の妥当性が定量的に確認された。
3. **I1 は v081/v096 の「1 関数」仮定と最も異なる**: gap 先頭は `.rdata` テーブル 0xA2EFF0 起動の 6 命令スタブ、残り 139 ブロックは先頭から到達不能かつ**すべてが .rdata テーブル登録済み**（各 16B 前後の微型スタブ、`push 文字列; call 0x981FB4; pop; ret` 型等）。**140 個の独立関数**。
4. **I4 は 1 関数仮定が正しい**（スイッチテーブルで内部 8 コードブロックがすべて先頭から到達）。I2 も WinMain 1 関数で、v090 の命令 CFG「到達 1,445/1,536・境界外転移 0」と整合（本調査は到達 1,490/1,530、差分は線形デコードのアラインメントと「ジャンプ先 mid-block の prefix 命令」の数え方の差。**独立エントリなし**という結論は一致）。
5. I3/I5/I6 は 1 ブロックで E8/E9 外部入力ゼロ・imm32 のみ → 単一関数。I7/I9/I10 は全ブロック到達 + 複数 `ret` = **multi-exit の同一関数**（先頭だけがポインタ参照）。

---

## (4) 成果物

| 種別 | パス |
|---|---|
| **本成果物** | `C:\Users\hiroki.kogarumai\Oblivion_Android\tmp\re\v127_labelless_cat3.md` |
| スクリプト（すべて新規・%TEMP%\opencode 配下） | `v127_scan.py`（全 .text 再走査 + サンプル照合）/ `v127_reconcile.py`（V86 突合・named/台帳調査）/ `v127_gap_indep.py`（10 gap 全ブロック解析）/ `v127_gap_validate.py`（テーブル辺・命令境界検証・imm32 追跡）/ `v127_stats.py`（領域統計・0x98787C/I2 死ブロック・サンプル精査）/ `v127_fix.py`（領域 clamp 再計算）/ `v127_named_check.py`（named 767 口径確認） |
| 中間出力 | `%TEMP%\opencode\v127_scan_out.txt` / `v127_scan_out2.txt` / `v127_gap_out.txt` / `v127_gap_validate.txt` / `v127_stats_out.txt` / `v127_fix_out.txt` |
| 読取のみの参照 | `docs/Oblivion_decompiled.c`、`%TEMP%\opencode\func_list_new.txt`（読取専用・無改変）、`tmp/re/v86_unlabeled_scan.txt`、`tmp/re/v090_b350d8_triangle.md`、`tmp/re/v096_gap_instances_crosscheck.md`、`%TEMP%\opencode\probe_harness.py` |

再現: `python "%TEMP%\opencode\v127_scan.py"` → `python "%TEMP%\opencode\v127_gap_indep.py"` → `python "%TEMP%\opencode\v127_gap_validate.py"`（前提: `probe_harness.py selftest` 4/4 PASS）。

---

## (5) 新規残点（V143+ 起票粒度）

| # | 提案 V-id タイトル | 優先 | 出典と内容 |
|---|---|---|---|
| R1 | **V143: 名前付きヘッダ件数の口径統一（実測 767 vs v090 記載 684）と報告類への影響調査** | 低 | 本タスクで 767（台帳 non-FUN 767 と VA 完全一致・distinct name 659）を実測。v090 §1-2 の 684/21,149 は再現せず（+83）。`docs/RE_EXE_REPORT.md` 等の 684 表記の訂正要否を裁定（docs 編集を伴うため承認制）。 |
| R2 | **V144: 台帳登録済・decompiled ヘッダ無し 365 件（Cat-3b）の原因究明** | 中 | FUN_00500450 系 365 件は decompiled.c に 0 言及（本文含め）。Ghidra デコンパイル失敗/スキップか、二重登録かの裁定。うち 339 件が本規則を通過 = コードとして実在。 |
| R3 | **V145: seed-B 新規 133 件の個別 triage と台帳追記候補化** | 高 | pad 非依存で新たに検出した 133 エントリ（0x40D800/0x497B50/0x98769C 等 v090 役割判明済 3 件 + 残 130 件）。呼び出し元分類（E8/E9 site の実在検証込み）で V86 A/B/C 相当の確定ラベルを付与し、V136 の台帳追記提案リストへ合流。 |
| R4 | **V146: pad=0 かつ非分岐先エントリ（0x98787C 型）の第 3 シード要否検討** | 中 | CRT entry スタブ 0x98787C は Seed A/B とも不該当（ret 直後隣接 + 外部分岐先ではない + v090 §5-1 の動的接続）。領域には包含されるがエントリ点として可視化するには「terminator 直後隣接 + accept」の無条件許容が必要。誤検出率（data 混入）見積もりを先に出すことを条件に。 |
| R5 | **V147: tail 帯域の巨大 Cat-3 領域（D3DX/CRT/16B スタブ帯）の同定と Ghidra 欠落理由の調査** | 高 | `[0x9A9D80,0x9D8020)` 189KB/668 エントリ、`[0xA001F0,0xA0A290)` 41KB/2,294 エントリ等、0x980000 以降に全 Cat-3 の 63%（6,475 件）が集中。Ghidra が 189KB に 1 関数も登録していない理由（分析未到達か関数削除履歴か）と、帯域の正体（D3DX ライブラリ/CRT/16B 揃えスロット）の同定。 |
| R6 | **V148: I1 の 140 スタブ群（0xA10EB0–0xA12380 + .rdata テーブル 0xA2EFF0–0xA2F22C）の役割解読と登録** | 中 | 各スタブはテーブル 1 エントリ対 1 スタブで独立登録。テーブルの読み手（dispatcher）特定と、func_list 相当への追記（V136 案の I1 1 行ではカバーできない 139 ブロックの扱いを含む）。 |
| R7 | **V149: I2 死ブロック 40 命令 vs v090 CFG 91 命令の線形デコード差の裁定** | 低 | 同一 gap で数値が異なる（本調査: chain 線形 1,530 命令・到達不能 40 / v090: 線形 1,536・到達不能 91）。アラインメント差（pad スキップ再開 vs 連続線形）と mid-block 到達の prefix 数え方の統一。独立性判定への影響はなし（結論一致）。 |

---
生成物: `tmp/re/v127_labelless_cat3.md`（新規 1 ファイル） / 生成スクリプト: `%TEMP%\opencode\v127_scan.py`, `v127_reconcile.py`, `v127_gap_indep.py`, `v127_gap_validate.py`, `v127_stats.py`, `v127_fix.py`, `v127_named_check.py` / 前提: `probe_harness.py selftest` 4/4 PASS
