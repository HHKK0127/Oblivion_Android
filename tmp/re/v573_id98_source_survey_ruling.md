id: v573
title: v573 — V-571-1 の絞込み（id98 の発生源探索）: 即値送信は不存在・3候補すべて無関係・vtable 全スロット同定（ai-todo #161 フォロー）
claim: 判定: [確定(命令)] / [部分確定] / [未確定]
status: confirmed
kind: 裁定
targets: 0x5B87D0, 0x5BA4D0, 0x7E2370, 0x3FF, 0x5BB1B0, 0x5C2790, 0x60CF60, 0x772630, 0xA6D38C, 0x174, 0x401F00, 0x4CCE20
evidence: 確定(命令), 部分確定, 未確定
created: 2026-11-19
split: none
claims:
  - {target: 0x62, status: hypothesis, text: "| id98（`0x62`）は「即値で push されて送られているか」 | **[確定(命令)]（negative）** | **EXE 全域で `push 0x62`（`6a 62`）は3件のみ・`push imm32 0x62` は0件・`mov reg,0x62`（`b8..bf`+`62000000`）は0件**。3件の文脈はいずれも通知送信の形ではない（§2）。→ **id98 は変数/フィールド経由で送られる**（即値送信なし）。 |"}
  - {target: 0x0c, status: hypothesis, text: "| `call [reg+0x0c]`（通知ハンドラ vtable+0x0C 呼び出し）247 件に id98 の痕跡はあるか | **[確定(命令)]（negative）** | **247 件すべての直前文脈に `0x62` の出現なし** → 通知 id は呼び出し直前の即値として現れない（前後28バイトの線形確認）。 |"}
  - {target: 0x62, status: hypothesis, text: "| 3つの `push 0x62` の正体 | **[部分確定]** | いずれも **RaceSexMenu 通知と無関係**（§2 の同定）。 |"}
  - {target: 0x04, status: hypothesis, text: "| id98 の発生源 | **[未確定]（前提を確定）** | **送信側＝UIMenu 系 message 配線（v265 で「vtable+0x04 汎用ディスパッチ経由・送信元特定は [推定・低]」のまま）の解析が前提**。残点を **V-573-1** として引き継ぐ。 |"}
  - {target: 0x62, status: hypothesis, text: "## 2. `push 0x62` 3件の同定 [部分確定]"}
  - {target: 0x5BAA0D, status: hypothesis, text: "| 1 | `0x5BAA0D`（head `0x5BA4D0`） | `0x589B70(0x3FF)` でメニュー取得 → push 列 `(0,0,0xff,0,4,0,0x62,'local_player')` + float×2 → `call 0x5B87D0`。`0x5B87D0` 内部 = `0x6ECC80([0xB333C4], …)` → `0x4CCE20` → vfunc+0x174(player)…。`0x5BA4D0` の callers は **`0x5BB1B0`/`0x5BB210`/`0x5BB350`（0x5BBxxx＝マップ/ワールド系メニュー周辺）** | **'local_player'＋player 系ヘルパ＝ワールド/キャラクタ系メニューの処理。`0x62` は構造体のフィールド/コード値と見られ RaceSexMenu 通知ではない** |"}
  - {target: 0x82AEA2, status: hypothesis, text: "| 2 | `0x82AEA2`（head `0x828280`） | `call 0x772630` = `[0xB4275C]` のダブルバッファ・リスト挿入ヘルパ | **リスト操作の定数。無関係** |"}
  - {target: 0x856703, status: hypothesis, text: "| 3 | `0x856703`（head `0x856510`） | `push ecx; push 3; push 1; push 0x62; push edx; push eax; call 0x7E2370`。`0x7E2370` = **構造体コピー/初期化**（`[esi]=eax; [esi+4]=cx; [esi+6]=dl; [esi+8]=al; [esi+0xc]=malloc(0x401F00)+配列コピー`）→ `0x62` は**構造体のフィールド値（サイズ/種別）** | **無関係** |"}
  - {target: 0xA6D38C, status: hypothesis, text: "## 3. 副次成果: RaceSexMenu vtable `0xA6D38C` の全スロット同定 [確定(命令)]"}
  - {target: 0x5C4E20, status: hypothesis, text: "| 0 | `0x5C4E20` | ctor/dtor 系（`0x5C4E40` ctor 近傍） |"}
  - {target: 0x5C26D0, status: hypothesis, text: "| 1 | `0x5C26D0`（head `0x5C25C0`） | UI メニュー基本系 |"}
  - {target: 0x5C2790, status: hypothesis, text: "| 2 | `0x5C2790` | 同上 |"}
  - {target: 0x5CC200, status: hypothesis, text: "| **3** | **`0x5CC200`** | **通知ハンドラ（v561 で確定の [+0x0C]）✓** |"}
  - {target: 0x60CF60, status: hypothesis, text: "| 4,5,9 | `0x60CF60`（共通） | **v265 の「vtable+0x04 汎用ディスパッチ」＝3スロット共有の汎用実装**（送信側か既定実装かは V-573-1） |"}
  - {target: 0x890B90, status: hypothesis, text: "| 6,7 | `0x890B90`（共通） | メニュー汎用（0x89 系） |"}
  - {target: 0x5C3BE0, status: hypothesis, text: "| 8 | `0x5C3BE0` | UI 系 |"}
  - {target: 0x5C2870, status: hypothesis, text: "| 10 | `0x5C2870`（head `0x5C2790`） | UI 系 |"}
  - {target: 0x5CE570, status: hypothesis, text: "| 11 | `0x5CE570`（head `0x5CDEF0`） | UI 系 |"}
  - {target: 0x5C3DD0, status: hypothesis, text: "| 12 | `0x5C3DD0` | UI 系 |"}
  - {target: 0x5C4E10, status: hypothesis, text: "| 13 | `0x5C4E10`（head `0x5C4BF0`） | UI 系 |"}
  - {target: 0x725DA0, status: hypothesis, text: "| 14 | `0x725DA0`（head `0x725D80`） | 共通（0x72 系） |"}
  - {target: 0x04, status: hypothesis, text: "| **V-573-1** | **id98 の発生源＝送信側 UIMenu message 配線の解析**（v265 の「vtable+0x04 汎用ディスパッチ経由 [推定・低]」を確定させる。`0x60CF60`（vtable[4/5/9] 共通）の中身と、id をフィールド/変数から読む push 形式の探索が入口） | **中**（V-571-1 を再定義して継承） |"}
  - {target: 0x5BA4D0, status: hypothesis, text: "| V-573-2 | `0x5BA4D0`（メニュー `0x3FF`）の用途と `0x5B87D0` の引数契約（'local_player'＋0x62 の意味） | 低 |"}
  - {target: 0x62, status: hypothesis, text: "`v573_1`（`push 0x62` 全走査＝3件・文脈表示）／`v573_2`（3件の callee decode＝`0x7E2370` 構造体コピー／`0x772630` リスト挿入／heads）／`v573_3`（**vtable 0xA6D38C 全16スロット**・`mov reg,0x62`＝0件・`call [reg+0x0c]`＝247件に 0x62 文脈0件）／`v573_4`（hit2/3 callee 同定＝無関係確定・hit3 文脈）／`v573_5`（hit1 callee `0x5B87D0`＝player 系・callers `0x5BB1B0/210/350`）。全 5 本 EXIT=0。"}
値表: claims.tsv#32968-32991, targets.tsv

# v573 — V-571-1 の絞込み（id98 の発生源探索）: 即値送信は不存在・3候補すべて無関係・vtable 全スロット同定（ai-todo #161 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v573_1〜v573_5**・5本 全 EXIT=0）。
先行: `tmp/re/v571_race_id_allocation_ruling.md`（V-571-1 の起票元）／`tmp/re/v570_racenotify_dispatch_ruling.md`（id98 act）／`v265_opcode_gt_names14.md`（message 配線＝[推定・低]のまま）
判定: `[確定(命令)]` / `[部分確定]` / `[未確定]`

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| id98（`0x62`）は「即値で push されて送られているか」 | **[確定(命令)]（negative）** | **EXE 全域で `push 0x62`（`6a 62`）は3件のみ・`push imm32 0x62` は0件・`mov reg,0x62`（`b8..bf`+`62000000`）は0件**。3件の文脈はいずれも通知送信の形ではない（§2）。→ **id98 は変数/フィールド経由で送られる**（即値送信なし）。 |
| `call [reg+0x0c]`（通知ハンドラ vtable+0x0C 呼び出し）247 件に id98 の痕跡はあるか | **[確定(命令)]（negative）** | **247 件すべての直前文脈に `0x62` の出現なし** → 通知 id は呼び出し直前の即値として現れない（前後28バイトの線形確認）。 |
| 3つの `push 0x62` の正体 | **[部分確定]** | いずれも **RaceSexMenu 通知と無関係**（§2 の同定）。 |
| id98 の発生源 | **[未確定]（前提を確定）** | **送信側＝UIMenu 系 message 配線（v265 で「vtable+0x04 汎用ディスパッチ経由・送信元特定は [推定・低]」のまま）の解析が前提**。残点を **V-573-1** として引き継ぐ。 |

---

## 2. `push 0x62` 3件の同定 [部分確定]

| # | 呼出頭 | 文脈 | 判定 |
|---|---|---|---|
| 1 | `0x5BAA0D`（head `0x5BA4D0`） | `0x589B70(0x3FF)` でメニュー取得 → push 列 `(0,0,0xff,0,4,0,0x62,'local_player')` + float×2 → `call 0x5B87D0`。`0x5B87D0` 内部 = `0x6ECC80([0xB333C4], …)` → `0x4CCE20` → vfunc+0x174(player)…。`0x5BA4D0` の callers は **`0x5BB1B0`/`0x5BB210`/`0x5BB350`（0x5BBxxx＝マップ/ワールド系メニュー周辺）** | **'local_player'＋player 系ヘルパ＝ワールド/キャラクタ系メニューの処理。`0x62` は構造体のフィールド/コード値と見られ RaceSexMenu 通知ではない** |
| 2 | `0x82AEA2`（head `0x828280`） | `call 0x772630` = `[0xB4275C]` のダブルバッファ・リスト挿入ヘルパ | **リスト操作の定数。無関係** |
| 3 | `0x856703`（head `0x856510`） | `push ecx; push 3; push 1; push 0x62; push edx; push eax; call 0x7E2370`。`0x7E2370` = **構造体コピー/初期化**（`[esi]=eax; [esi+4]=cx; [esi+6]=dl; [esi+8]=al; [esi+0xc]=malloc(0x401F00)+配列コピー`）→ `0x62` は**構造体のフィールド値（サイズ/種別）** | **無関係** |

---

## 3. 副次成果: RaceSexMenu vtable `0xA6D38C` の全スロット同定 [確定(命令)]

| idx | アドレス | 同定 |
|---|---|---|
| 0 | `0x5C4E20` | ctor/dtor 系（`0x5C4E40` ctor 近傍） |
| 1 | `0x5C26D0`（head `0x5C25C0`） | UI メニュー基本系 |
| 2 | `0x5C2790` | 同上 |
| **3** | **`0x5CC200`** | **通知ハンドラ（v561 で確定の [+0x0C]）✓** |
| 4,5,9 | `0x60CF60`（共通） | **v265 の「vtable+0x04 汎用ディスパッチ」＝3スロット共有の汎用実装**（送信側か既定実装かは V-573-1） |
| 6,7 | `0x890B90`（共通） | メニュー汎用（0x89 系） |
| 8 | `0x5C3BE0` | UI 系 |
| 10 | `0x5C2870`（head `0x5C2790`） | UI 系 |
| 11 | `0x5CE570`（head `0x5CDEF0`） | UI 系 |
| 12 | `0x5C3DD0` | UI 系 |
| 13 | `0x5C4E10`（head `0x5C4BF0`） | UI 系 |
| 14 | `0x725DA0`（head `0x725D80`） | 共通（0x72 系） |

---

## 4. 残点（引き継ぎ）

| ID | 内容 | 重要度 |
|---|---|---|
| **V-573-1** | **id98 の発生源＝送信側 UIMenu message 配線の解析**（v265 の「vtable+0x04 汎用ディスパッチ経由 [推定・低]」を確定させる。`0x60CF60`（vtable[4/5/9] 共通）の中身と、id をフィールド/変数から読む push 形式の探索が入口） | **中**（V-571-1 を再定義して継承） |
| V-573-2 | `0x5BA4D0`（メニュー `0x3FF`）の用途と `0x5B87D0` の引数契約（'local_player'＋0x62 の意味） | 低 |

---

## 5. probe 一覧

`v573_1`（`push 0x62` 全走査＝3件・文脈表示）／`v573_2`（3件の callee decode＝`0x7E2370` 構造体コピー／`0x772630` リスト挿入／heads）／`v573_3`（**vtable 0xA6D38C 全16スロット**・`mov reg,0x62`＝0件・`call [reg+0x0c]`＝247件に 0x62 文脈0件）／`v573_4`（hit2/3 callee 同定＝無関係確定・hit3 文脈）／`v573_5`（hit1 callee `0x5B87D0`＝player 系・callers `0x5BB1B0/210/350`）。全 5 本 EXIT=0。
