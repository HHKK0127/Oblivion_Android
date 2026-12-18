id: v582
title: v582 — V-582-1（第3経路の callers chain 4本まで確定）: `reload` コマンド→`&name` 解決の構造と `0x582160` の identity（ai-todo #166 フォロー）
claim: 判定: [確定(命令)] / [部分確定] / [未確定]（上流4段）
status: confirmed
kind: 裁定
targets: 0x582160, 0x587B20, 0xFA1, 0x134, 0x57CFE0, 0x583E60, 0x588EF0, 0xB3A6E0, 0x5802B0, 0x583550, 0x586610, 0x5866BF
evidence: 確定(命令), 部分確定, 未確定
created: 2026-11-20
split: none
claims:
  - {target: 0x582160, status: hypothesis, text: "# v582 — V-582-1（第3経路の callers chain 4本まで確定）: `reload` コマンド→`&name` 解決の構造と `0x582160` の identity（ai-todo #166 フォロー）"}
  - {target: 00586000, status: hypothesis, text: "| (a) 第3経路の callers chain | **[確定(命令)]（4段目まで）** | **`FUN_00586000` の E8+E9 callers は1関数＝`FUN_005821F0`（@0x583550）** → **`FUN_005821F0` の callers は4関数**: **`FUN_005791E0`（E9 tail-jmp・薄ラッパ）／`FUN_00579CF0`（3段チェック型）／`FUN_005AB980`（`0x57CFE0`→`0x583E60` 通過型）／`FUN_005B8DC0`（`FUN_005AB980` と同一パターン）**。全4本とも直前で **`0x582160(1,0)`（型オブジェクト取得）→ 条件チェック → `ecx=eax` で this を渡す**。named_funcs は全関数 `FUN_` 番号のみ（DB 未具名）。 |"}
  - {target: 0xA69EE0, status: hypothesis, text: "| (b) `'&xxx'` 文字列の内容 | **[確定(命令)]** | **`'reload '` コマンド比較（`0xA69EE0`）→ 一致で `'reload %s'`(`sscanf`) から引数取得 → 先頭が `&`(0x26) なら即 `0x5866BF`、非 `&` なら **末尾に `';'`(0x3b) を付け＋先頭に `'&'` を書き込む**（`mov byte [esp+0x958],0x26`）→ **`\"&<name>;\"` 形式を `0x588EF0`（解決ヘルパ）へ** → `0x587B20(1, 解決値)` → `FUN_00587550(id)`。→ **`reload` コマンド＝ `&HUDMainMenu;` 等のエンティティ名を解決して窓 id を得る仕組み**（v576 の entity 機構と直結）[確定(命令)]。あわせて同一関数に `'delete '`／`'delete %s'` と **`push 0xFA1(4001)` → `0x58CEB0`（type4001 を trait へ）** のブロックも実測。 |"}
  - {target: 0x582160, status: hypothesis, text: "| (c) `0x582160` の identity | **[部分確定]** | **`[0xB3A6E0]`（v547 の型別グローバル帯）の lazy 初期化ヘルパ**: 1回目は `malloc(0x134)`＋`0x5802B0`（ctor 相当）で生成し `[0xB3A6E0]` へ保存、2回目以降は返す。**「型オブジェクトの取得（未生成なら生成）」＝`0x587B20`（メニュー準備・`[0xB3A708]`）と対になる型別 singleton グループ**（v574/v581 の `0x582160(1,0)` 使用と整合）。 |"}
  - {target: 005821F0, status: hypothesis, text: "| 第3経路の全体（現時点） | **[部分確定]** | 4 callers（メッセージ系2・UI 系2）→ **`FUN_005821F0`** → **`FUN_00586000`（コマンドパーサ）** → `&name;` 解決（`0x588EF0`）→ `0x587B20`（メニュー準備）→ **`FUN_00587550`（窓 id switch）** → 生成ヘルパ（HUD＝`0x5A6B00`：破棄→`hud_main_menu.xml` ロード）。**v580 矛盾の⑤を支える経路の静的構造はここまで確定**（残るは4 callers の上流＝発火タイミング）。 |"}
  - {target: 0x57CFE0, status: hypothesis, text: "| V-583-2 | `0x57CFE0`/`0x583E60`（#3/#4 が通る2ヘルパ）と `0x599EE0`/`0x5B6040` 等の各生成/セットアップヘルパの identity（V-582-2 継承） | 低 |"}
  - {target: 0xFA1, status: hypothesis, text: "| V-583-3 | `push 0xFA1(4001)` ブロック（`0x586610`）の trait `0xFA1` の意味と type4001 の用途（v547 の type enum 系） | 低 |"}
  - {target: 00586000, status: hypothesis, text: "`v582_1`（`FUN_00586000` callers＝1関数・`'reload '` 文脈の `'&'` prepend と `';'` 付与を実測・`0x582160` head＝`malloc(0x134)` lazy 初期化）／**`v582_2`（`FUN_005821F0` の E8+E9 callers＝4関数と各文脈＝4本とも `0x582160(1,0)`→条件→`ecx=eax` で this 渡し）**／`v582_3`（9関数の named 備考取得＝全 `FUN_` 番号）。3本 EXIT=0。"}
値表: claims.tsv#33124-33131, targets.tsv

# v582 — V-582-1（第3経路の callers chain 4本まで確定）: `reload` コマンド→`&name` 解決の構造と `0x582160` の identity（ai-todo #166 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v582_1〜v582_3**・3本 全 EXIT=0・冒頭 Test-Path）。
先行: `tmp/re/v581_third_path_ruling.md`（V-582-1 の起票）
判定: `[確定(命令)]` / `[部分確定]` / `[未確定]（上流4段）`

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| (a) 第3経路の callers chain | **[確定(命令)]（4段目まで）** | **`FUN_00586000` の E8+E9 callers は1関数＝`FUN_005821F0`（@0x583550）** → **`FUN_005821F0` の callers は4関数**: **`FUN_005791E0`（E9 tail-jmp・薄ラッパ）／`FUN_00579CF0`（3段チェック型）／`FUN_005AB980`（`0x57CFE0`→`0x583E60` 通過型）／`FUN_005B8DC0`（`FUN_005AB980` と同一パターン）**。全4本とも直前で **`0x582160(1,0)`（型オブジェクト取得）→ 条件チェック → `ecx=eax` で this を渡す**。named_funcs は全関数 `FUN_` 番号のみ（DB 未具名）。 |
| (b) `'&xxx'` 文字列の内容 | **[確定(命令)]** | **`'reload '` コマンド比較（`0xA69EE0`）→ 一致で `'reload %s'`(`sscanf`) から引数取得 → 先頭が `&`(0x26) なら即 `0x5866BF`、非 `&` なら **末尾に `';'`(0x3b) を付け＋先頭に `'&'` を書き込む**（`mov byte [esp+0x958],0x26`）→ **`"&<name>;"` 形式を `0x588EF0`（解決ヘルパ）へ** → `0x587B20(1, 解決値)` → `FUN_00587550(id)`。→ **`reload` コマンド＝ `&HUDMainMenu;` 等のエンティティ名を解決して窓 id を得る仕組み**（v576 の entity 機構と直結）[確定(命令)]。あわせて同一関数に `'delete '`／`'delete %s'` と **`push 0xFA1(4001)` → `0x58CEB0`（type4001 を trait へ）** のブロックも実測。 |
| (c) `0x582160` の identity | **[部分確定]** | **`[0xB3A6E0]`（v547 の型別グローバル帯）の lazy 初期化ヘルパ**: 1回目は `malloc(0x134)`＋`0x5802B0`（ctor 相当）で生成し `[0xB3A6E0]` へ保存、2回目以降は返す。**「型オブジェクトの取得（未生成なら生成）」＝`0x587B20`（メニュー準備・`[0xB3A708]`）と対になる型別 singleton グループ**（v574/v581 の `0x582160(1,0)` 使用と整合）。 |
| 第3経路の全体（現時点） | **[部分確定]** | 4 callers（メッセージ系2・UI 系2）→ **`FUN_005821F0`** → **`FUN_00586000`（コマンドパーサ）** → `&name;` 解決（`0x588EF0`）→ `0x587B20`（メニュー準備）→ **`FUN_00587550`（窓 id switch）** → 生成ヘルパ（HUD＝`0x5A6B00`：破棄→`hud_main_menu.xml` ロード）。**v580 矛盾の⑤を支える経路の静的構造はここまで確定**（残るは4 callers の上流＝発火タイミング）。 |

---

## 2. 残点（引き継ぎ）

| ID | 内容 | 重要度 |
|---|---|---|
| **V-583-1** | **4 callers（`FUN_005791E0`/`FUN_00579CF0`/`FUN_005AB980`/`FUN_005B8DC0`）の上流と name**＝コマンド実行の発火タイミング（起動フロー/ダイアログ応答/メニュー操作のどれか）＝**第3経路の実行時証拠の最終段** | **中**（V-582-1 継承） |
| V-583-2 | `0x57CFE0`/`0x583E60`（#3/#4 が通る2ヘルパ）と `0x599EE0`/`0x5B6040` 等の各生成/セットアップヘルパの identity（V-582-2 継承） | 低 |
| V-583-3 | `push 0xFA1(4001)` ブロック（`0x586610`）の trait `0xFA1` の意味と type4001 の用途（v547 の type enum 系） | 低 |

---

## 3. probe 一覧

`v582_1`（`FUN_00586000` callers＝1関数・`'reload '` 文脈の `'&'` prepend と `';'` 付与を実測・`0x582160` head＝`malloc(0x134)` lazy 初期化）／**`v582_2`（`FUN_005821F0` の E8+E9 callers＝4関数と各文脈＝4本とも `0x582160(1,0)`→条件→`ecx=eax` で this 渡し）**／`v582_3`（9関数の named 備考取得＝全 `FUN_` 番号）。3本 EXIT=0。
