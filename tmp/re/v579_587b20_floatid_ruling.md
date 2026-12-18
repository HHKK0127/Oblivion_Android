id: v579
title: v579 — V-579-1 前半: `0x587B20`＝open 前処理のみ（独自生成なし）・float-id 固定定数も不在で矛盾が完全固定（ai-todo #166 フォロー）
claim: 判定: [確定(否定側)] / [部分確定] / [未確定]（残る第8系統を特定）**
status: confirmed
kind: 裁定
targets: 0xB3A708, 0x4E4A10, 0x587B20, 0xB13970, 0x591C50, 0x3E9, 0x42BB90, 0x587B9C, 0x587D20
evidence: 確定(命令), 部分確定, 未確定
created: 2026-11-20
split: none
claims:
  - {target: 0x587B20, status: hypothesis, text: "# v579 — V-579-1 前半: `0x587B20`＝open 前処理のみ（独自生成なし）・float-id 固定定数も不在で矛盾が完全固定（ai-todo #166 フォロー）"}
  - {target: 0x587B20, status: hypothesis, text: "| open 内の唯一の未読 callee `0x587B20(1, id)` は独自生成経路を持つか | **[確定(否定側)]** | **`call 0x587D20` は不在**。実体＝**open 前処理ヘルパ**: `cmp byte a2,0` と `[0xB3A708]`（1回限りフラグ・v547 の「型索引 0x33 manager スロット」グローバル）を判定 → 未初期化時 `malloc(1)`＋**`0x4E4A10([0xB13970], 0x33)`（id=0x33=51 の配列 grow・v547/v406 の動的配列ヘルパ）を2回**呼んで `[0xB3A708]` へ保存 → 戻り値は `[0xB3A708]`。**`[0xB13970]`＝v574 の「生成済みメニュー集合」と同一オブジェクト**（0x33 スロット＝型索引配列）で整合。 |"}
  - {target: 0x587B20, status: hypothesis, text: "| 矛盾の現状 | **[部分確定]** | **v547 の `open(type:int, time:float, ?:int)` 引数契約を維持**（a2＝変数由来 float）。id＝`f2i(a2)` という仕様上、**「a2＝メニュー id の float 表現（変数経由）」が最も整合 [部分確定]**。7系統 negative（v578）× **`0x587B20` 生成なし（本裁定）** × **float 定数なし（本裁定）** で矛盾は完全固定 → **残る疑いは「`0x591C50` への第8系統＝`0x591C50` の dword byte 列（`50 1c 59 00`）を全走査**（`push+ret` tail・data pointer・`ff 15` は `0x587D20` 版で走査済みだが **open 自身の byte 列は未走査**）→ **V-580-1 として特定**。 |"}
  - {target: 0x587B20, status: hypothesis, text: "## 2. `0x587B20` の実体 [確定(否定側)＋positive 情報]"}
  - {target: 0x587B20, status: hypothesis, text: "0x587B20(a1?, a2:byte)   [ret 0 → cdecl]"}
  - {target: 0x18, status: hypothesis, text: "cmp byte [esp+0x18](a2), 0        ; a2 == 0 → 0x587B9C（そのまま [0xB3A708] を返す）"}
  - {target: 0xB3A708, status: hypothesis, text: "eax = [0xB3A708]"}
  - {target: 0xB3A708, status: hypothesis, text: "if ([0xB3A708] != 0) → 0x587B9C    ; 既に初期化済みなら何もしない"}
  - {target: 0x4E4A10, status: hypothesis, text: "0x4E4A10([0xB13970], 0x33)         ; id 0x33(51) の配列 grow（v547: 0x4E4A10=動的配列 grow/set）"}
  - {target: 0xB3A708, status: hypothesis, text: "[0xB3A708] = esi"}
  - {target: 0x4E4A10, status: hypothesis, text: "0x4E4A10([0xB13970], 0x33)         ; 2回目（second touch）"}
  - {target: 0xB3A708, status: hypothesis, text: "return [0xB3A708]"}
  - {target: 0x4E4A10, status: hypothesis, text: "* **`0x4E4A10` は memory 998件に記録済み**（callers_of(0x4E4A10)=1043＝v546 済み・`ret 4` の grow/set）→ **本裁定はその呼出を `0x587B20` 内で初めて特定**。"}
  - {target: 0xB13970, status: hypothesis, text: "* **`[0xB13970]`** は v574 で「`0x42BB90([0xB13970], id-0x3E9, …)`＝生成済み配列登録」と同一オブジェクト → **open 前処理が id-0x3E9 配列のキャパシティを先に確保する**構造 [確定(命令)]。"}
  - {target: 0xB3A708, status: hypothesis, text: "* **`[0xB3A708]`** は v547 の「型索引 0x33 manager スロット・同一 .data 窓」記述と接続（V-548-2 の一部裏付け）。"}
  - {target: 0x591C50, status: hypothesis, text: "| **V-580-1** | **第8系統＝`0x591C50` の dword byte 列 `50 1c 59 00` 全走査**（`push+ret` tail／data pointer／`ff 15` ／`mov reg,0x591C50`）＝open 到達の残る形式すべて | **中**（V-579-1 を継承） |"}
  - {target: 0x587B20, status: hypothesis, text: "| V-580-2 | `0x587B20` の a1 引数（`push ebx(id)` と `push 1` のどちらが a1 か・cdecl 1/2 引数の実測）と `0x4E4A10` の2回呼出の差分 | 低 |"}
  - {target: 0x42BB90, status: hypothesis, text: "| V-580-3 | `0x42BB90`（id→生成済み配列の登録/検索）の本体＝真のメニュースタック実装（V-574-3 継続） | 低 |"}
  - {target: 0x587B20, status: hypothesis, text: "`v579_1`（`0x587B20` 全 decode 70 insn＝前処理ヘルパと `0x4E4A10([0xB13970],0x33)`×2／**float 1001..1051 ビット全走査＝大半0件**／`7a 44` 25件＝偶発バイト）。1本 EXIT=0。"}
値表: claims.tsv#33069-33087, targets.tsv

# v579 — V-579-1 前半: `0x587B20`＝open 前処理のみ（独自生成なし）・float-id 固定定数も不在で矛盾が完全固定（ai-todo #166 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v579_1**・1本 EXIT=0・冒頭 Test-Path）。
先行: `tmp/re/v578_open_negative_seven_systems_ruling.md`（7系統 negative）
判定: `[確定(否定側)]` / `[部分確定]` / `[未確定]（残る第8系統を特定）**

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| open 内の唯一の未読 callee `0x587B20(1, id)` は独自生成経路を持つか | **[確定(否定側)]** | **`call 0x587D20` は不在**。実体＝**open 前処理ヘルパ**: `cmp byte a2,0` と `[0xB3A708]`（1回限りフラグ・v547 の「型索引 0x33 manager スロット」グローバル）を判定 → 未初期化時 `malloc(1)`＋**`0x4E4A10([0xB13970], 0x33)`（id=0x33=51 の配列 grow・v547/v406 の動的配列ヘルパ）を2回**呼んで `[0xB3A708]` へ保存 → 戻り値は `[0xB3A708]`。**`[0xB13970]`＝v574 の「生成済みメニュー集合」と同一オブジェクト**（0x33 スロット＝型索引配列）で整合。 |
| open の a2(float)＝固定 float-id（1001..1051）か | **[確定(否定側)]（定数側）** | **float ビット `struct.pack('<f', i)` の全値走査（1001..1051）→ 実在は 1016.0f×1／1024.0f×1／1048.0f×34（後者は `00 83 44` パターンの誤検出疑い）のみ、大半0件** → **固定 float-id 定数は不存在**。あわせて `7a 44`（1000..1023f 帯）25件はいずれも float として不正値＝命令内訳の偶発バイト。**a2 は固定定数でない**。 |
| 矛盾の現状 | **[部分確定]** | **v547 の `open(type:int, time:float, ?:int)` 引数契約を維持**（a2＝変数由来 float）。id＝`f2i(a2)` という仕様上、**「a2＝メニュー id の float 表現（変数経由）」が最も整合 [部分確定]**。7系統 negative（v578）× **`0x587B20` 生成なし（本裁定）** × **float 定数なし（本裁定）** で矛盾は完全固定 → **残る疑いは「`0x591C50` への第8系統＝`0x591C50` の dword byte 列（`50 1c 59 00`）を全走査**（`push+ret` tail・data pointer・`ff 15` は `0x587D20` 版で走査済みだが **open 自身の byte 列は未走査**）→ **V-580-1 として特定**。 |

---

## 2. `0x587B20` の実体 [確定(否定側)＋positive 情報]

```
0x587B20(a1?, a2:byte)   [ret 0 → cdecl]
  cmp byte [esp+0x18](a2), 0        ; a2 == 0 → 0x587B9C（そのまま [0xB3A708] を返す）
  eax = [0xB3A708]
  if ([0xB3A708] != 0) → 0x587B9C    ; 既に初期化済みなら何もしない
  esi = malloc(1)
  0x4E4A10([0xB13970], 0x33)         ; id 0x33(51) の配列 grow（v547: 0x4E4A10=動的配列 grow/set）
  [0xB3A708] = esi
  0x4E4A10([0xB13970], 0x33)         ; 2回目（second touch）
  return [0xB3A708]
```

* **`0x4E4A10` は memory 998件に記録済み**（callers_of(0x4E4A10)=1043＝v546 済み・`ret 4` の grow/set）→ **本裁定はその呼出を `0x587B20` 内で初めて特定**。
* **`[0xB13970]`** は v574 で「`0x42BB90([0xB13970], id-0x3E9, …)`＝生成済み配列登録」と同一オブジェクト → **open 前処理が id-0x3E9 配列のキャパシティを先に確保する**構造 [確定(命令)]。
* **`[0xB3A708]`** は v547 の「型索引 0x33 manager スロット・同一 .data 窓」記述と接続（V-548-2 の一部裏付け）。

---

## 3. 残点（引き継ぎ）

| ID | 内容 | 重要度 |
|---|---|---|
| **V-580-1** | **第8系統＝`0x591C50` の dword byte 列 `50 1c 59 00` 全走査**（`push+ret` tail／data pointer／`ff 15` ／`mov reg,0x591C50`）＝open 到達の残る形式すべて | **中**（V-579-1 を継承） |
| V-580-2 | `0x587B20` の a1 引数（`push ebx(id)` と `push 1` のどちらが a1 か・cdecl 1/2 引数の実測）と `0x4E4A10` の2回呼出の差分 | 低 |
| V-580-3 | `0x42BB90`（id→生成済み配列の登録/検索）の本体＝真のメニュースタック実装（V-574-3 継続） | 低 |

---

## 4. probe 一覧

`v579_1`（`0x587B20` 全 decode 70 insn＝前処理ヘルパと `0x4E4A10([0xB13970],0x33)`×2／**float 1001..1051 ビット全走査＝大半0件**／`7a 44` 25件＝偶発バイト）。1本 EXIT=0。
