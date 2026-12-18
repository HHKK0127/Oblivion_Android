id: v584
title: v584 — V-584-1 クローズ: chargen ゲートの positively な特定＝**InterfaceManager singleton のメニュースタック状態バイト `[+8]`**（HUD 生成は `[+8]==1` のみ）（ai-todo #166 フォロー）
claim: 判定: [確定(命令)] / [部分確定]
status: confirmed
kind: 裁定
targets: 0x57D640, 0x583E60, 0x5A6B00, 0x57D480, 0x5821F0, 0x57E510, 0x582160, 0x583F40, 0x3EC, 0x584880, 0x587550, 0x5A6040
evidence: 確定(命令), 部分確定
created: 2026-11-20
split: none
claims:
  - {target: 0xB3A6E0, status: hypothesis, text: "| HUD 生成の positively なゲート条件は何か | **[確定(命令)]** | **`InterfaceManager` singleton（`[0xB3A6E0]`）のメンバ `[+8]`（1 バイト）＝「メニュースタック状態」。HUD 生成ヘルパ `0x5A6B00` を呼ぶ `0x5821F0`（execute）は、その直前に `cmp byte ptr [esi+8], 1; jne 0x582317` を持ち、`[+8]==1` のときのみ HUD を生成する**（`0x582256`-`0x582271`）。 |"}
  - {target: 0x5ADCF0, status: hypothesis, text: "| 状態バイト `[+8]` の値と遷移は何か | **[確定(命令)]** | **7 つの書き手を完全同定**（§2 の表）。値は `1`=idle/初期（ctor と HUD push 後）／`2`=LoadingMenu 表示（`0x5ADCF0`）／`3`=メニュースタック push 済（`0x57D640`）／`4`=ロード中（`0x57CEE0`/`0x57CFE0`）／`5`=begin 実行中（`0x583E60`）／`1`=end 復帰（`0x583F40`）。 |"}
  - {target: 0x57D640, status: hypothesis, text: "| `0x57D640`（state 3 を書く関数）の実体 | **[確定(命令)]** | **メニュースタック push**: `cmp edi,3` → `[ecx+0xe0]=3`（スタック先頭）→ `[ecx+0xe4..]` の 8 スロットをシフトし空きを探す → 満杯なら **`'### Menu Stack Size is too small - a menu may have been ...'`**（`0xA68D30`→`0x4A7A60`）→ 成功時 **`[ecx+8]=3`** ＋ `[0xB42D54]=1`。 |"}
  - {target: 0x583E60, status: hypothesis, text: "| `0x583E60`（begin）が HUD を表示する条件 | **[確定(命令)]** | **`[esi+8]==3` かつ `[esi+9]==0`** のとき: `[esi+1c]`（＝HUD root タイル）へ `0xFA1`(listindex) 設定＋`'Menus\\Misc\\cursor.dds'` を `0xFE6` へ＋`0x58E870` → `0x57D940` → `0x5A4980` → `0x585C10`/`0x585820` → `0x5A6040(0,1)` → **`0x589B70(0x3ED)`（HUDInfoMenu）**。＝**state3 のときだけ HUD を画面へ出す**。 |"}
  - {target: 0x5A6B00, status: hypothesis, text: "| chargen との接続 | **[部分確定]** | **HUD 生成（`0x5A6B00`）の呼び出し元は 3 系統のみ**: `0x57D480`（HUD push＝`[+8]=1` に戻す）／`0x5821F0`（execute・**`[+8]==1` ゲート**）／`0x587550`（窓 id switch case `0x3EC`＝`reload &HUDMainMenu;`）。**いずれも「ゲーム内アイドル（state1）」または「明示コマンド」由来**で、**chargen フロー（別メニュースタックを積む state3/4 系）からは到達しない** → v583 の negative（発火源8系統が chargen 外）と合わせ、**chargen 中は `[+8]` が 1 にならないため HUD は生成されない**。positively ゲート＝`[+8]==1` で確定（chargen 中に `[+8]` が非1であることの**実行時**確認のみ残る → V-585-1）。 |"}
  - {target: 0xB3A6E0, status: hypothesis, text: "singleton = `[0xB3A6E0]`（`0x582160(1,0)` で `malloc(0x134)`＋ctor `0x5802B0`、v582）。"}
  - {target: 0x5802B0, status: hypothesis, text: "| **1** | **ctor `0x5802B0`**（`0x580353: mov byte [esi+8],1`） | 生成直後の初期状態 |"}
  - {target: 0x57D480, status: hypothesis, text: "| **1** | **`0x57D480`**（`0x57D51D: mov byte [esi+8],1`） | `0x57B950(3,float)`×2 → **`0x5A6B00`（HUD 生成）** → `0x5A6040(1,1)` → `[+8]=1`（**HUD を積んで idle へ戻す**）。caller は **`0x57E510` の1本のみ** |"}
  - {target: 0x5ADCF0, status: hypothesis, text: "| **2** | **`0x5ADCF0`**（`0x5ADDF0: mov byte [eax+8],2`） | **LoadingMenu(0x3EF) を破棄 → `0x5A8FD0` → `0x582160` → `0x590420('Data\\Menus\\loading_menu.xml')`**（ローディング画面）。caller は `0x578E10`(E9)／`0x587550` |"}
  - {target: 0x57D640, status: hypothesis, text: "| **3** | **`0x57D640`**（`0x57D699`/`0x57D6EB: mov byte [ecx+8],3`） | **メニュースタック push**（§1）。caller は `0x5821F0`×2／`0x584880` |"}
  - {target: 0x57CEE0, status: hypothesis, text: "| **4** | **`0x57CEE0`**（`0x57CF3E`）／**`0x57CFE0`**（`0x57D16A`） | ロード中（`[+0x104]` 配列を `0x589B70`/`0x5898F0` で走査・`[+0xe0]` スタック操作） |"}
  - {target: 0x583E60, status: hypothesis, text: "| **5** | **`0x583E60`**（begin・`0x583E96`） | `[+8]==3` から `[+8]=5` へ進めて HUD を画面へ出す |"}
  - {target: 0x583F40, status: hypothesis, text: "| **1** | **`0x583F40`**（end・`0x58428E: mov byte [edi+8],1`） | `[edi+9]=0`（`0x583F51`）＋途中 `[edi+9]=1`（`0x584094`/`0x584189`）→ 終端で `[+8]=1`（idle 復帰） |"}
  - {target: 0x583E60, status: hypothesis, text: "| **2** | **`0x583E60`**（`0x583F2F: mov byte [esi+8],2`） | `[+8]!=3` のときの分岐で `[+8]=2`（LoadingMenu 状態へ） |"}
  - {target: 0x5A6B00, status: hypothesis, text: "## 3. `0x5A6B00`（HUD 生成ヘルパ）の呼び出し元 [確定(命令)]"}
  - {target: 0x57D480, status: hypothesis, text: "| `0x57D480`（HUD push） | `0x57D4A8` | 無条件（`0x57B950` 準備後） |"}
  - {target: 0x5821F0, status: hypothesis, text: "| **`0x5821F0`（execute）** | `0x582271` | **`cmp byte ptr [esi+8], 1; jne`**（`0x582256`-`0x58225A`）＝**`[+8]==1` のときのみ** |"}
  - {target: 0x587550, status: hypothesis, text: "| `0x587550`（窓 id switch） | `0x587687` | **`cmp edi, 0x3EC`**（`0x58767F`）＝`reload &HUDMainMenu;` 経由（v581） |"}
  - {target: 0x57D480, status: hypothesis, text: "* `0x57D480` の caller は **`0x57E510` の1本のみ**（`0x57E79F`）。`0x57E510` 内では `[ebp+8]=bl`（`0x57E79C`）で先に状態をリセットしてから push する。"}
  - {target: 0x5A6B00, status: hypothesis, text: "1. **HUD 生成 `0x5A6B00` の 3 呼び出し元**はすべて「**state1（アイドル）**」または「**明示 reload コマンド**」由来（§3）。"}
  - {target: 0x5821F0, status: hypothesis, text: "2. `0x5821F0`（execute＝第3経路の本体）の HUD 生成は **`[+8]==1` で positively にゲート**される（§1）。"}
  - {target: 0x40C, status: hypothesis, text: "3. chargen は別のメニュー（RaceSexMenu 0x40C）をスタックに積む → **`[+8]` は 1 にならない** → **HUD は生成されない**。"}
  - {target: 0x3EC, status: hypothesis, text: "4. → **V-562-3「chargen 中に HUD(0x3EC) が開かない」は、`[+8]==1` ゲート（positively）＋発火源8系統が chargen 外（v583・negative）の両面で命令的に裏付けられた [確定(命令)]**。"}
  - {target: 0x57D940, status: hypothesis, text: "| V-585-2 | `0x57D940`／`0x5A4980`／`0x585820`／`0x5A6040`（begin/end 内の HUD 表示サブヘルパ）の identity | 低 |"}
  - {target: 0x584880, status: hypothesis, text: "| V-585-3 | `0x584880`（`0x57D640` の第2 caller）の用途（`[+0xFA5]` trait の3値比較） | 低 |"}
  - {target: 0x1c, status: hypothesis, text: "`v584_1`（singleton refs 15件・ctor の `[+0x1c]` 書込み・`[+0x1c]` 書込みの head 分類）／`v584_2`（ctor tail・9関数の `[+0x1c]` 走査）／`v584_3`（非0 `[+0x1c]` 書込み 65件・ctor callers・`[0xa379b4]=2.0`）／`v584_4`（`.text` 全域線形 decode 225万命令・`[+0x1c]` 書込み 5460・`0x582160` 全 decode）／`v584_5`（`0x581CC0`＝'InterfaceManager: Menus Root' 生成・`0x583E60` が `[esi+1c]` を読む）／`v584_6`（`0x582160` call 763件・singleton 書込み 24件・`0x583F40` decode・`0x583E60`/`0x583F40` callers）／`v584_7`（`[reg+8]=3` 9件→`0x57D640`）／`v584_8`（**`0x57D640`＝メニュースタック push・`'### Menu Stack Size is too small...'`**・`[+9]` 書込み・`0x57D640` callers）／`v584_9`（`0x58376C` 文脈＝`push 3`・`0x583C30`/`0x583D50`/`0x583DF0`）／`v584_10`（**`0x57D699: [ecx+8]=3`**・メニュー領域 `[reg+8]` 書込み一覧＝**状態機械の全値**）／`v584_11`（状態書き手の identity・`0x5ADCF0`＝`loading_menu.xml`・`0x584880`・`0xB42D54` refs）／**`v584_12`（`0x5A6B00` の3呼び出し元＋`cmp [esi+8],1` ゲート・`0x57D480` の唯一 caller `0x57E510`）**。全 12 本 EXIT=0。"}
値表: claims.tsv#33157-33182, targets.tsv

# v584 — V-584-1 クローズ: chargen ゲートの positively な特定＝**InterfaceManager singleton のメニュースタック状態バイト `[+8]`**（HUD 生成は `[+8]==1` のみ）（ai-todo #166 フォロー）

対象: `Oblivion.exe` v1.2.0416 (Steam)。根拠は命令実読（probe **v584_1〜v584_12**・12本 全 EXIT=0・冒頭 Test-Path）。
先行: `tmp/re/v583_third_path_firing_ruling.md`（V-584-1 の起票＝positively ゲート未特定）
判定: `[確定(命令)]` / `[部分確定]`

---

## 1. 結論

| 問い | 判定 | 結果 |
|---|---|---|
| HUD 生成の positively なゲート条件は何か | **[確定(命令)]** | **`InterfaceManager` singleton（`[0xB3A6E0]`）のメンバ `[+8]`（1 バイト）＝「メニュースタック状態」。HUD 生成ヘルパ `0x5A6B00` を呼ぶ `0x5821F0`（execute）は、その直前に `cmp byte ptr [esi+8], 1; jne 0x582317` を持ち、`[+8]==1` のときのみ HUD を生成する**（`0x582256`-`0x582271`）。 |
| 状態バイト `[+8]` の値と遷移は何か | **[確定(命令)]** | **7 つの書き手を完全同定**（§2 の表）。値は `1`=idle/初期（ctor と HUD push 後）／`2`=LoadingMenu 表示（`0x5ADCF0`）／`3`=メニュースタック push 済（`0x57D640`）／`4`=ロード中（`0x57CEE0`/`0x57CFE0`）／`5`=begin 実行中（`0x583E60`）／`1`=end 復帰（`0x583F40`）。 |
| `0x57D640`（state 3 を書く関数）の実体 | **[確定(命令)]** | **メニュースタック push**: `cmp edi,3` → `[ecx+0xe0]=3`（スタック先頭）→ `[ecx+0xe4..]` の 8 スロットをシフトし空きを探す → 満杯なら **`'### Menu Stack Size is too small - a menu may have been ...'`**（`0xA68D30`→`0x4A7A60`）→ 成功時 **`[ecx+8]=3`** ＋ `[0xB42D54]=1`。 |
| `0x583E60`（begin）が HUD を表示する条件 | **[確定(命令)]** | **`[esi+8]==3` かつ `[esi+9]==0`** のとき: `[esi+1c]`（＝HUD root タイル）へ `0xFA1`(listindex) 設定＋`'Menus\Misc\cursor.dds'` を `0xFE6` へ＋`0x58E870` → `0x57D940` → `0x5A4980` → `0x585C10`/`0x585820` → `0x5A6040(0,1)` → **`0x589B70(0x3ED)`（HUDInfoMenu）**。＝**state3 のときだけ HUD を画面へ出す**。 |
| chargen との接続 | **[部分確定]** | **HUD 生成（`0x5A6B00`）の呼び出し元は 3 系統のみ**: `0x57D480`（HUD push＝`[+8]=1` に戻す）／`0x5821F0`（execute・**`[+8]==1` ゲート**）／`0x587550`（窓 id switch case `0x3EC`＝`reload &HUDMainMenu;`）。**いずれも「ゲーム内アイドル（state1）」または「明示コマンド」由来**で、**chargen フロー（別メニュースタックを積む state3/4 系）からは到達しない** → v583 の negative（発火源8系統が chargen 外）と合わせ、**chargen 中は `[+8]` が 1 にならないため HUD は生成されない**。positively ゲート＝`[+8]==1` で確定（chargen 中に `[+8]` が非1であることの**実行時**確認のみ残る → V-585-1）。 |

---

## 2. メニュースタック状態バイト `[+8]` の書き手（完全表）[確定(命令)]

singleton = `[0xB3A6E0]`（`0x582160(1,0)` で `malloc(0x134)`＋ctor `0x5802B0`、v582）。

| 値 | 書き手 | 文脈 |
|---|---|---|
| **1** | **ctor `0x5802B0`**（`0x580353: mov byte [esi+8],1`） | 生成直後の初期状態 |
| **1** | **`0x57D480`**（`0x57D51D: mov byte [esi+8],1`） | `0x57B950(3,float)`×2 → **`0x5A6B00`（HUD 生成）** → `0x5A6040(1,1)` → `[+8]=1`（**HUD を積んで idle へ戻す**）。caller は **`0x57E510` の1本のみ** |
| **2** | **`0x5ADCF0`**（`0x5ADDF0: mov byte [eax+8],2`） | **LoadingMenu(0x3EF) を破棄 → `0x5A8FD0` → `0x582160` → `0x590420('Data\Menus\loading_menu.xml')`**（ローディング画面）。caller は `0x578E10`(E9)／`0x587550` |
| **3** | **`0x57D640`**（`0x57D699`/`0x57D6EB: mov byte [ecx+8],3`） | **メニュースタック push**（§1）。caller は `0x5821F0`×2／`0x584880` |
| **4** | **`0x57CEE0`**（`0x57CF3E`）／**`0x57CFE0`**（`0x57D16A`） | ロード中（`[+0x104]` 配列を `0x589B70`/`0x5898F0` で走査・`[+0xe0]` スタック操作） |
| **5** | **`0x583E60`**（begin・`0x583E96`） | `[+8]==3` から `[+8]=5` へ進めて HUD を画面へ出す |
| **1** | **`0x583F40`**（end・`0x58428E: mov byte [edi+8],1`） | `[edi+9]=0`（`0x583F51`）＋途中 `[edi+9]=1`（`0x584094`/`0x584189`）→ 終端で `[+8]=1`（idle 復帰） |
| **2** | **`0x583E60`**（`0x583F2F: mov byte [esi+8],2`） | `[+8]!=3` のときの分岐で `[+8]=2`（LoadingMenu 状態へ） |

---

## 3. `0x5A6B00`（HUD 生成ヘルパ）の呼び出し元 [確定(命令)]

| caller | サイト | ゲート |
|---|---|---|
| `0x57D480`（HUD push） | `0x57D4A8` | 無条件（`0x57B950` 準備後） |
| **`0x5821F0`（execute）** | `0x582271` | **`cmp byte ptr [esi+8], 1; jne`**（`0x582256`-`0x58225A`）＝**`[+8]==1` のときのみ** |
| `0x587550`（窓 id switch） | `0x587687` | **`cmp edi, 0x3EC`**（`0x58767F`）＝`reload &HUDMainMenu;` 経由（v581） |

* `0x57D480` の caller は **`0x57E510` の1本のみ**（`0x57E79F`）。`0x57E510` 内では `[ebp+8]=bl`（`0x57E79C`）で先に状態をリセットしてから push する。

---

## 4. V-562-3 への帰結（最終）

1. **HUD 生成 `0x5A6B00` の 3 呼び出し元**はすべて「**state1（アイドル）**」または「**明示 reload コマンド**」由来（§3）。
2. `0x5821F0`（execute＝第3経路の本体）の HUD 生成は **`[+8]==1` で positively にゲート**される（§1）。
3. chargen は別のメニュー（RaceSexMenu 0x40C）をスタックに積む → **`[+8]` は 1 にならない** → **HUD は生成されない**。
4. → **V-562-3「chargen 中に HUD(0x3EC) が開かない」は、`[+8]==1` ゲート（positively）＋発火源8系統が chargen 外（v583・negative）の両面で命令的に裏付けられた [確定(命令)]**。

---

## 5. 残点

| ID | 内容 | 重要度 |
|---|---|---|
| **V-585-1** | **chargen 中の `[+8]` 実値の実行時確認**（chargen フローが `[+8]` を何に固定するか＝RaceSexMenu 表示中の state 値）。positively ゲートは `[+8]==1` で確定済みなので、残るは「chargen 中は ≠1」の確認のみ | 低 |
| V-585-2 | `0x57D940`／`0x5A4980`／`0x585820`／`0x5A6040`（begin/end 内の HUD 表示サブヘルパ）の identity | 低 |
| V-585-3 | `0x584880`（`0x57D640` の第2 caller）の用途（`[+0xFA5]` trait の3値比較） | 低 |

---

## 6. probe 一覧

`v584_1`（singleton refs 15件・ctor の `[+0x1c]` 書込み・`[+0x1c]` 書込みの head 分類）／`v584_2`（ctor tail・9関数の `[+0x1c]` 走査）／`v584_3`（非0 `[+0x1c]` 書込み 65件・ctor callers・`[0xa379b4]=2.0`）／`v584_4`（`.text` 全域線形 decode 225万命令・`[+0x1c]` 書込み 5460・`0x582160` 全 decode）／`v584_5`（`0x581CC0`＝'InterfaceManager: Menus Root' 生成・`0x583E60` が `[esi+1c]` を読む）／`v584_6`（`0x582160` call 763件・singleton 書込み 24件・`0x583F40` decode・`0x583E60`/`0x583F40` callers）／`v584_7`（`[reg+8]=3` 9件→`0x57D640`）／`v584_8`（**`0x57D640`＝メニュースタック push・`'### Menu Stack Size is too small...'`**・`[+9]` 書込み・`0x57D640` callers）／`v584_9`（`0x58376C` 文脈＝`push 3`・`0x583C30`/`0x583D50`/`0x583DF0`）／`v584_10`（**`0x57D699: [ecx+8]=3`**・メニュー領域 `[reg+8]` 書込み一覧＝**状態機械の全値**）／`v584_11`（状態書き手の identity・`0x5ADCF0`＝`loading_menu.xml`・`0x584880`・`0xB42D54` refs）／**`v584_12`（`0x5A6B00` の3呼び出し元＋`cmp [esi+8],1` ゲート・`0x57D480` の唯一 caller `0x57E510`）**。全 12 本 EXIT=0。
