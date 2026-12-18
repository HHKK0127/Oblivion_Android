id: v581
title: v581 — V-581-1（矛盾解消の第3経路ほぼ確定）: **`FUN_00586000`（コマンドパーサ）→ `FUN_00587550`（窓 id switch）→ 生成ヘルパ**（`0x5A6B00`＝HUD の XML ロード再構築）（ai-todo #166 フォロー）
claim: 判定: [確定(命令)] / [部分確定] / [未確定]（残り）**
status: confirmed
kind: 裁定
targets: 0x5A6B00, 0x3F0, 0x587b20, 0x589B70, 0x3EC, 0x402, 0x588ef0, 0x582160, 0x599EE0, 0x5B6040, 0x1F70, 0x3ED
evidence: 確定(命令), 部分確定, 未確定
created: 2026-11-20
split: none
claims:
  - {target: 00586000, status: hypothesis, text: "# v581 — V-581-1（矛盾解消の第3経路ほぼ確定）: **`FUN_00586000`（コマンドパーサ）→ `FUN_00587550`（窓 id switch）→ 生成ヘルパ**（`0x5A6B00`＝HUD の XML ロード再構築）（ai-todo #166 フォロー）"}
  - {target: 0x587550, status: hypothesis, text: "先行: `tmp/re/v580_open_eighth_system_ruling.md`（V-581-1 の起票＝第3経路候補 `0x587550`）"}
  - {target: 00587550, status: hypothesis, text: "| 別 switch `FUN_00587550`（窓 id→生成ヘルパ）の正体と利用者は何か | **[確定(命令)]** | name＝**`FUN_00587550`**（named_funcs）。**E8+E9 callers は1関数のみ＝`FUN_00586000`（call @`0x5866DC`）**。`FUN_00587550` の **id 引数（edi）は a1**（呼び出し側は `0x587b20` の戻り直前に解決値を積む）。中身＝**窓 id の連番 cmp chain**（`0x3EC→0x5A6B00`／`0x3ED→0x5A4840`／`0x3F2→0x5A8E30`／`0x3EF→0x5ADCF0`／`0x414→0x5B6040`／**`0x3F0`(1008)=`0x589B70(0x3F0)`＋`0x9832E6` キャスト＋`0x599EE0`**／**`0x402`(1026)=`0x589B70(0x3F0)`＋RTTI キャスト（`0xB03248`/`0xB084F0`）**ほか）＝**「窓 id → 生成 or 取得+キャスト+特殊セットアップ」の統合ヘルパ**。 |"}
  - {target: 00586000, status: hypothesis, text: "| `FUN_00586000` は何か | **[確定(命令)]（機能）／[部分確定]（呼称）** | **巨大 `alloca(0x1F70)`＋`'delete '` の `__mbsnbicmp`＋`'delete %s'` の `sscanf`＝コマンド/コンソールパーサ型**。該当経路: **スタックに `'&'(0x26)` 先頭の文字列を構築 → `0x588ef0`（名前/式解決＝v576 の XML 値解決ヘルパと同一）→ `0x587b20(1, 解決値)`（v579 のメニュー準備）→ `FUN_00587550(id=解決値)`** → free → `al=1`。 |"}
  - {target: 0x5A6B00, status: hypothesis, text: "| `0x5A6B00`（HUD 生成ヘルパ）は「生成」か「取得」か | **[確定(命令)]＝生成（破棄→再構築）** | `0x589B70(0x3EC)` で**既存 HUD があれば `vtable[0]`（dtor）で破棄** → `0x582160(1,0)` → **`0x590420('Data\\\\Menus\\\\Main\\\\hud_main_menu.xml')` で XML ロード** → `0x5898F0` 根探索 → `vtable[+0x34]()`（窓 id 採番）→ 続行（構築）。**`&HUDMainMenu;`(0x3EC) エンティティ実行系の着地点**として整合 [確定(命令)]。 |"}
  - {target: 0x591C50, status: hypothesis, text: "| 矛盾の解消状況 | **[部分確定]** | **「open(`0x591C50`) を経由しない第3経路（`FUN_00586000` → `FUN_00587550` → 生成ヘルパ）」の存在を実測** → **⑤「それでも生成される」を支える経路を発見**。残り: (a) **`FUN_00586000` の callers**（コマンド実行の呼び出し元＝起動フローで呼ばれるか＝通常起動で HUD が生成される実行時経路か）(b) `FUN_00587550` の id=a1 と `'&xxx'` 文字列の内容（何の名前を解決しているか）(c) `0x582160` の identity。→ **V-582-1【中】**。 |"}
  - {target: 00586000, status: hypothesis, text: "FUN_00586000 (コマンド/スクリプトパーサ・alloca 0x1F70・'delete' 系文字列)"}
  - {target: 0x5866B7, status: hypothesis, text: "└ @0x5866B7: [stack] = '&' + 名前文字列"}
  - {target: 0x588EF0, status: hypothesis, text: "→ 0x588EF0(文字列) : 名前/式 → 値解決（v576 の XML 値解決ヘルパ）"}
  - {target: 0x587B20, status: hypothesis, text: "→ 0x587B20(1, 値) : メニュー準備（v579: [0xB3A708] フラグ＋[0xB13970] の 0x33 配列 grow）"}
  - {target: 00587550, status: hypothesis, text: "→ FUN_00587550(ecx=0x587b20 の戻り, a1=id) : 窓 id dispatch（連番 cmp chain）"}
  - {target: 0x3EC, status: hypothesis, text: "├ 0x3EC → 0x5A6B00 : ★HUDMainMenu 生成ヘルパ"}
  - {target: 0x590420, status: hypothesis, text: "│     vtable[0] で既存 HUD 破棄 → 0x590420('hud_main_menu.xml') → vtable[+0x34] 採番 → 構築"}
  - {target: 0x3ED, status: hypothesis, text: "├ 0x3ED → 0x5A4840 / 0x3F2 → 0x5A8E30 / 0x3EF → 0x5ADCF0 / 0x414 → 0x5B6040"}
  - {target: 0x3F0, status: hypothesis, text: "├ 0x3F0 → 0x589B70+0x9832E6+0x599EE0（取得+キャスト+セットアップ）"}
  - {target: 0x402, status: hypothesis, text: "└ 0x402 → 0x589B70+RTTI キャスト（0xB03248/0xB084F0）"}
  - {target: 0x591C50, status: hypothesis, text: "* **`open(0x591C50)` システム（v574-v580）とは独立** → v580 の矛盾5命題の**⑤を支える経路として成立**（ただし callers の実行時文脈未確認＝[部分確定]）。"}
  - {target: 00586000, status: hypothesis, text: "| **V-582-1** | **`FUN_00586000` の callers**（コマンド実行の起点＝起動フロー/コンソール/スクリプトのどれか）＋`'&xxx'` 文字列の内容（解決する名前）＋`0x582160` identity → **第3経路の実行時証拠** | **中**（V-581-1 継承） |"}
  - {target: 00587550, status: hypothesis, text: "| V-582-2 | `FUN_00587550` の id 判定列挙の残り（`0x402` 以降の続き）と `0x599EE0`/`0x5B6040` 等の各ヘルパ identity | 低 |"}
  - {target: 0x588EF0, status: hypothesis, text: "| V-582-3 | `0x588EF0`（名前/式解決）の完全仕様（`&` 参照解決か eval か）＝v576 §V-576-2 と統合 | 低 |"}
  - {target: 00587550, status: hypothesis, text: "`v581_1`（name＝`FUN_00587550`・E8+E9 callers＝1関数・id dispatch 続き `0x3F0`/`0x402`・builder `0x5A6B00` head）／**`v581_2`（`FUN_00586000` の call 文脈＝`'&'` 文字列構築→`0x588ef0`→`0x587b20`→`FUN_00587550`・`0x5A6B00` 続き＝`hud_main_menu.xml` ロードと既存破棄を実測）**。2本 EXIT=0。"}
値表: claims.tsv#33103-33123, targets.tsv

# v581 — V-581-1（矛盾解消の第3経路ほぼ確定）: **`FUN_00586000`（コマンドパーサ）→ `FUN_00587550`（窓 id switch）→ 生成ヘルパ**（`0x5A6B00`＝HUD の XML ロード再構築）（ai-todo #166 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v581_1〜v581_2**・2本 全 EXIT=0・冒頭 Test-Path）。
先行: `tmp/re/v580_open_eighth_system_ruling.md`（V-581-1 の起票＝第3経路候補 `0x587550`）
判定: `[確定(命令)]` / `[部分確定]` / `[未確定]（残り）**

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| 別 switch `FUN_00587550`（窓 id→生成ヘルパ）の正体と利用者は何か | **[確定(命令)]** | name＝**`FUN_00587550`**（named_funcs）。**E8+E9 callers は1関数のみ＝`FUN_00586000`（call @`0x5866DC`）**。`FUN_00587550` の **id 引数（edi）は a1**（呼び出し側は `0x587b20` の戻り直前に解決値を積む）。中身＝**窓 id の連番 cmp chain**（`0x3EC→0x5A6B00`／`0x3ED→0x5A4840`／`0x3F2→0x5A8E30`／`0x3EF→0x5ADCF0`／`0x414→0x5B6040`／**`0x3F0`(1008)=`0x589B70(0x3F0)`＋`0x9832E6` キャスト＋`0x599EE0`**／**`0x402`(1026)=`0x589B70(0x3F0)`＋RTTI キャスト（`0xB03248`/`0xB084F0`）**ほか）＝**「窓 id → 生成 or 取得+キャスト+特殊セットアップ」の統合ヘルパ**。 |
| `FUN_00586000` は何か | **[確定(命令)]（機能）／[部分確定]（呼称）** | **巨大 `alloca(0x1F70)`＋`'delete '` の `__mbsnbicmp`＋`'delete %s'` の `sscanf`＝コマンド/コンソールパーサ型**。該当経路: **スタックに `'&'(0x26)` 先頭の文字列を構築 → `0x588ef0`（名前/式解決＝v576 の XML 値解決ヘルパと同一）→ `0x587b20(1, 解決値)`（v579 のメニュー準備）→ `FUN_00587550(id=解決値)`** → free → `al=1`。 |
| `0x5A6B00`（HUD 生成ヘルパ）は「生成」か「取得」か | **[確定(命令)]＝生成（破棄→再構築）** | `0x589B70(0x3EC)` で**既存 HUD があれば `vtable[0]`（dtor）で破棄** → `0x582160(1,0)` → **`0x590420('Data\\Menus\\Main\\hud_main_menu.xml')` で XML ロード** → `0x5898F0` 根探索 → `vtable[+0x34]()`（窓 id 採番）→ 続行（構築）。**`&HUDMainMenu;`(0x3EC) エンティティ実行系の着地点**として整合 [確定(命令)]。 |
| 矛盾の解消状況 | **[部分確定]** | **「open(`0x591C50`) を経由しない第3経路（`FUN_00586000` → `FUN_00587550` → 生成ヘルパ）」の存在を実測** → **⑤「それでも生成される」を支える経路を発見**。残り: (a) **`FUN_00586000` の callers**（コマンド実行の呼び出し元＝起動フローで呼ばれるか＝通常起動で HUD が生成される実行時経路か）(b) `FUN_00587550` の id=a1 と `'&xxx'` 文字列の内容（何の名前を解決しているか）(c) `0x582160` の identity。→ **V-582-1【中】**。 |

---

## 2. 経路図（第3経路・[部分確定]）

```
FUN_00586000 (コマンド/スクリプトパーサ・alloca 0x1F70・'delete' 系文字列)
  └ @0x5866B7: [stack] = '&' + 名前文字列
      → 0x588EF0(文字列) : 名前/式 → 値解決（v576 の XML 値解決ヘルパ）
      → 0x587B20(1, 値) : メニュー準備（v579: [0xB3A708] フラグ＋[0xB13970] の 0x33 配列 grow）
      → FUN_00587550(ecx=0x587b20 の戻り, a1=id) : 窓 id dispatch（連番 cmp chain）
           ├ 0x3EC → 0x5A6B00 : ★HUDMainMenu 生成ヘルパ
           │     vtable[0] で既存 HUD 破棄 → 0x590420('hud_main_menu.xml') → vtable[+0x34] 採番 → 構築
           ├ 0x3ED → 0x5A4840 / 0x3F2 → 0x5A8E30 / 0x3EF → 0x5ADCF0 / 0x414 → 0x5B6040
           ├ 0x3F0 → 0x589B70+0x9832E6+0x599EE0（取得+キャスト+セットアップ）
           └ 0x402 → 0x589B70+RTTI キャスト（0xB03248/0xB084F0）
  → free → return 1
```

* **`open(0x591C50)` システム（v574-v580）とは独立** → v580 の矛盾5命題の**⑤を支える経路として成立**（ただし callers の実行時文脈未確認＝[部分確定]）。

---

## 3. 残点

| ID | 内容 | 重要度 |
|---|---|---|
| **V-582-1** | **`FUN_00586000` の callers**（コマンド実行の起点＝起動フロー/コンソール/スクリプトのどれか）＋`'&xxx'` 文字列の内容（解決する名前）＋`0x582160` identity → **第3経路の実行時証拠** | **中**（V-581-1 継承） |
| V-582-2 | `FUN_00587550` の id 判定列挙の残り（`0x402` 以降の続き）と `0x599EE0`/`0x5B6040` 等の各ヘルパ identity | 低 |
| V-582-3 | `0x588EF0`（名前/式解決）の完全仕様（`&` 参照解決か eval か）＝v576 §V-576-2 と統合 | 低 |

---

## 4. probe 一覧

`v581_1`（name＝`FUN_00587550`・E8+E9 callers＝1関数・id dispatch 続き `0x3F0`/`0x402`・builder `0x5A6B00` head）／**`v581_2`（`FUN_00586000` の call 文脈＝`'&'` 文字列構築→`0x588ef0`→`0x587b20`→`FUN_00587550`・`0x5A6B00` 続き＝`hud_main_menu.xml` ロードと既存破棄を実測）**。2本 EXIT=0。
