id: v595
title: v595 — V-595-1/2 クローズ: MessageMenu init `0x5BC450`（`[+0x60]=1` 確定）・`0x5894F0`（id trait 検索）の callers は notify を送らない（ai-todo #166 フォロー）
claim: 判定: [確定(命令)] / [確定(命令)（negative）]
status: confirmed
kind: 裁定
targets: 0x5894F0, 0x5A7CD0, 0x5A8000, 0x57DE50, 0x5BC450, 0xB3B350, 0xB3B358, 0xB3B360, 0x121, 0x57E0C0, 0x584640, 0x65C620
evidence: 確定(命令), 未確定
created: 2026-11-20
split: none
claims:
  - {target: 0x5BC450, status: hypothesis, text: "# v595 — V-595-1/2 クローズ: MessageMenu init `0x5BC450`（`[+0x60]=1` 確定）・`0x5894F0`（id trait 検索）の callers は notify を送らない（ai-todo #166 フォロー）"}
  - {target: 0x5BC450, status: hypothesis, text: "| **V-595-1** `0x5BC450`（MessageMenu init）の全体 | **[確定(命令)]** | `0x584640`（基底 init）→ `[esi+0x28..+0x5c]` を `0` クリア → **`[esi]=0xA6CE5C`（vtable 設定）** → **`[esi+0x60]=1`**（base）→ ret。**＝`[+0x60]` は常に `1`（他に書き手なし・v594 で確認）**。 |"}
  - {target: 0x5894F0, status: hypothesis, text: "| **V-595-2** `0x5894F0`（id trait 検索）の callers | **[確定(命令)（negative）]** | callers は **3関数のみ**: `0x5894F0` 自身（自己再帰的グルー）／**`0x5A7CD0`（`0x5A7F7F`）**／**`0x5A8000`（`0x5A800C`/`0x5A8019`/`0x5A8026`）**。**いずれにも notify ディスパッチ（4条件: `mov r2,[r+0xc]`+2連 push+`call r2`）は存在しない** → **`0x5894F0` は notify 送信元ではない**（id98 の解決候補としては残るが、送信側ではない）。 |"}
  - {target: 0x5A8000, status: hypothesis, text: "| `0x5A8000` の用途 | **[確定(命令)]** | **`0x5894F0(tile, 1/2/3)` を3連呼して結果を `[0xB3B350]`/`[0xB3B358]`/`[0xB3B360]` に保存**＝**「id trait が 1/2/3 のタイルを探してグローバルに記録」する初期化/インデックス処理**（notify ではない）。 |"}
  - {target: 0x5A7CD0, status: hypothesis, text: "| `0x5A7CD0` の用途 | **[確定(命令)]** | **`edi+0x7c` の配列（要素リスト）を `edi+0x84` 件走査**し、`[+0x98]`/`[+0x58]` フラグ比較・`0x65C620`・`0xFA7`/`0xFDB` trait 操作 → **要素リストの描画/選択処理**（notify ディスパッチは無し）。 |"}
  - {target: 0xFA8, status: hypothesis, text: "| **id98 の発生源（最終）** | **[未確定]（静的 RE 打切り・確定）** | v589-v595 で**全候補経路を否定**: ①静的定数なし（v589）②`0xFA8` 経由なし（v590）③`0x5821F0` 経由なし（v591）④`0x5894F0`（id trait 検索）経由なし（本裁定）。→ **id98 は「要素クリック→親メニュー vtable[3]」の汎用ループが実行時に生成する値で、静的 RE では特定不能**（実装は v570 で act 確定済みのため影響なし）。 |"}
  - {target: 0x57DE50, status: hypothesis, text: "| 副次（`0x57DE50`） | **[確定(命令)]** | `0x5BCDD0` の `id>=4` 分岐が呼ぶ `0x57DE50` は **`'MenuStart'`/`'MenuEnd'` を `0x121` トレイトへ設定するメニュー開始/終了処理**（`[eax*4+0x57E0C0]` の jump table）＝**ダイアログ確定時のメニュー状態遷移**。 |"}
  - {target: 0x5BC450, status: hypothesis, text: "(a) MessageMenu init 0x5BC450:"}
  - {target: 0x584640, status: hypothesis, text: "5BC453  call 0x584640            ; 基底 init"}
  - {target: 0x28, status: hypothesis, text: "5BC45A..5BC481  mov dword [esi+0x28..+0x5c], 0   ; フィールドクリア"}
  - {target: 0xA6CE5C, status: hypothesis, text: "5BC484  mov dword [esi], 0xA6CE5C ; vtable"}
  - {target: 0x60, status: hypothesis, text: "5BC48A  mov byte [esi+0x60], 1    ; ★ base = 1（唯一の書き手）"}
  - {target: 0x5A8000, status: hypothesis, text: "(b) 0x5A8000:"}
  - {target: 0x5894F0, status: hypothesis, text: "5A800C  call 0x5894F0 (push 1) ; mov [0xB3B350], eax"}
  - {target: 0x5894F0, status: hypothesis, text: "5A8019  call 0x5894F0 (push 2) ; mov [0xB3B358], eax"}
  - {target: 0x5894F0, status: hypothesis, text: "5A8026  call 0x5894F0 (push 3) ; → [0xB3B360]"}
  - {target: 0x5A7CD0, status: hypothesis, text: "(c) 0x5A7CD0: edi+0x7c の要素配列を edi+0x84 件走査（[+0x98]/[+0x58] 比較・0x65C620・0xFA7/0xFDB）"}
  - {target: 0x57DE50, status: hypothesis, text: "(d) 0x57DE50: jmp [eax*4+0x57E0C0]（eax=arg-1, arg 1..0x24）→ 'MenuStart'/'MenuEnd' を 0x121 へ"}
  - {target: 0xB3B350, status: hypothesis, text: "| V-596-1 | `[0xB3B350]`/`[0xB3B358]`/`[0xB3B360]`（`0x5A8000` が記録する id trait 1/2/3 のタイル）の読み手 | 低 |"}
  - {target: 0x5A7CD0, status: hypothesis, text: "| V-596-2 | `0x5A7CD0` の `[+0x98]`/`[+0x58]` フラグの意味 | 低 |"}
  - {target: 0x5BC450, status: hypothesis, text: "`v595_1`（`0x5BC450` 全 decode＝`[+0x60]=1` 唯一／`0x5894F0` callers 3関数／`0x57DE50`＝'MenuStart'/'MenuEnd' jump table）／`v595_2`（`0x5A7CD0`＝要素リスト走査／`0x5A8000`＝id trait 1/2/3 検索／4条件 notify なし）。2本 EXIT=0。"}
値表: claims.tsv#33430-33450, targets.tsv

# v595 — V-595-1/2 クローズ: MessageMenu init `0x5BC450`（`[+0x60]=1` 確定）・`0x5894F0`（id trait 検索）の callers は notify を送らない（ai-todo #166 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v595_1・v595_2**・2本 全 EXIT=0・冒頭 Test-Path）。
先行: `tmp/re/v594_residual_low_priority_ruling.md`（V-595-1/2 の起票元）
判定: `[確定(命令)]` / `[確定(命令)（negative）]`

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| **V-595-1** `0x5BC450`（MessageMenu init）の全体 | **[確定(命令)]** | `0x584640`（基底 init）→ `[esi+0x28..+0x5c]` を `0` クリア → **`[esi]=0xA6CE5C`（vtable 設定）** → **`[esi+0x60]=1`**（base）→ ret。**＝`[+0x60]` は常に `1`（他に書き手なし・v594 で確認）**。 |
| **V-595-2** `0x5894F0`（id trait 検索）の callers | **[確定(命令)（negative）]** | callers は **3関数のみ**: `0x5894F0` 自身（自己再帰的グルー）／**`0x5A7CD0`（`0x5A7F7F`）**／**`0x5A8000`（`0x5A800C`/`0x5A8019`/`0x5A8026`）**。**いずれにも notify ディスパッチ（4条件: `mov r2,[r+0xc]`+2連 push+`call r2`）は存在しない** → **`0x5894F0` は notify 送信元ではない**（id98 の解決候補としては残るが、送信側ではない）。 |
| `0x5A8000` の用途 | **[確定(命令)]** | **`0x5894F0(tile, 1/2/3)` を3連呼して結果を `[0xB3B350]`/`[0xB3B358]`/`[0xB3B360]` に保存**＝**「id trait が 1/2/3 のタイルを探してグローバルに記録」する初期化/インデックス処理**（notify ではない）。 |
| `0x5A7CD0` の用途 | **[確定(命令)]** | **`edi+0x7c` の配列（要素リスト）を `edi+0x84` 件走査**し、`[+0x98]`/`[+0x58]` フラグ比較・`0x65C620`・`0xFA7`/`0xFDB` trait 操作 → **要素リストの描画/選択処理**（notify ディスパッチは無し）。 |
| **id98 の発生源（最終）** | **[未確定]（静的 RE 打切り・確定）** | v589-v595 で**全候補経路を否定**: ①静的定数なし（v589）②`0xFA8` 経由なし（v590）③`0x5821F0` 経由なし（v591）④`0x5894F0`（id trait 検索）経由なし（本裁定）。→ **id98 は「要素クリック→親メニュー vtable[3]」の汎用ループが実行時に生成する値で、静的 RE では特定不能**（実装は v570 で act 確定済みのため影響なし）。 |
| 副次（`0x57DE50`） | **[確定(命令)]** | `0x5BCDD0` の `id>=4` 分岐が呼ぶ `0x57DE50` は **`'MenuStart'`/`'MenuEnd'` を `0x121` トレイトへ設定するメニュー開始/終了処理**（`[eax*4+0x57E0C0]` の jump table）＝**ダイアログ確定時のメニュー状態遷移**。 |

---

## 2. 根拠（命令逐語）[確定(命令)]

```
(a) MessageMenu init 0x5BC450:
  5BC453  call 0x584640            ; 基底 init
  5BC45A..5BC481  mov dword [esi+0x28..+0x5c], 0   ; フィールドクリア
  5BC484  mov dword [esi], 0xA6CE5C ; vtable
  5BC48A  mov byte [esi+0x60], 1    ; ★ base = 1（唯一の書き手）
  5BC491  ret

(b) 0x5A8000:
  5A800C  call 0x5894F0 (push 1) ; mov [0xB3B350], eax
  5A8019  call 0x5894F0 (push 2) ; mov [0xB3B358], eax
  5A8026  call 0x5894F0 (push 3) ; → [0xB3B360]
  → id trait 1/2/3 のタイル検索・記録（notify なし）

(c) 0x5A7CD0: edi+0x7c の要素配列を edi+0x84 件走査（[+0x98]/[+0x58] 比較・0x65C620・0xFA7/0xFDB）
  → 要素リスト描画（4条件 notify なし）

(d) 0x57DE50: jmp [eax*4+0x57E0C0]（eax=arg-1, arg 1..0x24）→ 'MenuStart'/'MenuEnd' を 0x121 へ
```

---

## 3. 残点（すべて低優先・打切り可）

| ID | 内容 | 重要度 |
|---|---|---|
| V-596-1 | `[0xB3B350]`/`[0xB3B358]`/`[0xB3B360]`（`0x5A8000` が記録する id trait 1/2/3 のタイル）の読み手 | 低 |
| V-596-2 | `0x5A7CD0` の `[+0x98]`/`[+0x58]` フラグの意味 | 低 |
| V-596-3 | id98 の発生源は**動的解析領域**（静的 RE では打切り・確定） | 低 |

---

## 4. probe 一覧

`v595_1`（`0x5BC450` 全 decode＝`[+0x60]=1` 唯一／`0x5894F0` callers 3関数／`0x57DE50`＝'MenuStart'/'MenuEnd' jump table）／`v595_2`（`0x5A7CD0`＝要素リスト走査／`0x5A8000`＝id trait 1/2/3 検索／4条件 notify なし）。2本 EXIT=0。
