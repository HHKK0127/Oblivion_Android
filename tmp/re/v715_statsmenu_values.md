id: v715
title: v715 — StatsMenu の値列（`0xFB1`）（採番 v715 / 効くチケット: #224 / t#021）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算。
status: confirmed
kind: 確定
targets: 0xFDE, 0x58CEB0, 0xFB1, 0x588c10, 0x58CED0, 0xFB5, 0xa6b1a4, 0x284, 0x402e30, 0x5F1910, 0xA6AEC4, 0xB333C4
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0xFB1, status: hypothesis, text: "# v715 — StatsMenu の値列（`0xFB1`）（採番 v715 / 効くチケット: #224 / t#021）"}
  - {target: 0xFB1, status: hypothesis, text: "Skills タブ（p3）の行 `stat_item`（`<id> 34</id>`、`stat_skill_template`）の値列は **`<text name=\"stat_item_value\">`**。**`<id>` を持たない**（値要素に `<id>` 子なし。行 rect の id 34 のみ）。`<string>` = **`<copy src=\"parent()\" trait=\"user3\"/>`**（= trait `0xFB1` = skill current、整数値 float）。位置 **x=555 / y=20**、**`<justify> center`**、**wrapwidth 250**、alpha 255、depth 1、clips true。色は **user3 と user7（= skill base）の比較**で under/even/over の 3 態。**表示は `sprintf(\"%0.f\", 値)` = 整数（小数なし）**。知り方: XML の該当要素を全文読取（L3099-3294）＋ render `FUN_00592390` の 0xFDE 分岐を線形逆アセンブル。"}
  - {target: 0x5DC83E, status: hypothesis, text: "| `0x5DC83E mov ecx,[0xB333C4]` → `0x5DC846 mov edx,[eax+0x284]` → `0x5DC84D call edx` → `0x5DC853 fild dword` → `0x5DC85D push 0xFB1` → `0x5DC862 call 0x58CEB0` | `68b10f0000` | `0xFB1` user3 | **skill current**（player の vtable+0x284 戻り int を float 化, SetFloat） |"}
  - {target: 0x5DC8A2, status: hypothesis, text: "| `0x5DC8A2 mov ecx,[0xB333C4]` → `0x5DC8A9 call 0x5F1910`（AV base getter, arg=edi） → `0x5DC8B2 fild dword` → `0x5DC8BC push 0xFB5` → `0x5DC8C1 call 0x58CEB0` | `68b50f0000` | `0xFB5` user7 | **skill base**（`0x5F1910` の戻り int を float 化, SetFloat） |"}
  - {target: 0x5DC871, status: hypothesis, text: "| `0x5DC871 push 0xFB2` → `0x5DC878 call 0x58CED0` | `68b20f0000` | `0xFB2` user4 | AV 名（SetString, `0x565CC0`） |"}
  - {target: 0x5DC882, status: hypothesis, text: "| `0x5DC882 push 0xFB3` → `0x5DC889 call 0x58CED0` | `68b30f0000` | `0xFB3` user5 | icon（SetString） |"}
  - {target: 0x5DC898, status: hypothesis, text: "| `0x5DC898 push 0xFB4` → `0x5DC89D call 0x58CEB0` | `68b40f0000` | `0xFB4` user6 | internal（SetFloat） |"}
  - {target: 0x5DC834, status: hypothesis, text: "| `0x5DC834 push 0xFAA` → `0x5DC839 call 0x58CEB0` | `68aa0f0000` | `0xFAA` listindex | 行 index |"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `0x58CEB0` = SetFloat（`0x58B220`(trait 検索) → `0x58CA00`）、`0x58CED0` = SetString（→ `0x58CA50`）。知り方: `FUN_005dc630` を線形逆アセンブルし `push` 即値と `call` を全列挙（probe4 / probe11）。"}
  - {target: 00592390, status: hypothesis, text: "TileText render **`FUN_00592390`**（TileText vtable `0xA6AEC4` slot+08、`0xA6AEC4+8 = 0x00592390`）の `<string>`（trait `0xFDE`）処理:"}
  - {target: 0059261c, status: hypothesis, text: "0059261c  push 0xfde"}
  - {target: 0059262a, status: hypothesis, text: "0059262a  call 0x588c10          ; GetString(0xFDE)"}
  - {target: 0059262f, status: hypothesis, text: "0059262f  test eax,eax"}
  - {target: 00592631, status: hypothesis, text: "00592631  je   0x59265c          ; (null -> float path)"}
  - {target: 00592633, status: hypothesis, text: "00592633  push 0xfde"}
  - {target: 0059263a, status: hypothesis, text: "0059263a  call 0x588c10          ; GetString(0xFDE)"}
  - {target: 0059263f, status: hypothesis, text: "0059263f  cmp  byte ptr [eax],bl ; *str == 0 ?"}
  - {target: 00592641, status: hypothesis, text: "00592641  je   0x59265c          ; 空 -> float path"}
  - {target: 00592643, status: hypothesis, text: "00592643  push 0xfde"}
  - {target: 0059264a, status: hypothesis, text: "0059264a  call 0x588c10"}
  - {target: 0059264f, status: hypothesis, text: "0059264f  push ebx               ; 0"}
  - {target: 00592650, status: hypothesis, text: "00592650  push eax               ; 文字列"}
  - {target: 00592651, status: hypothesis, text: "00592651  lea  ecx,[esp+0x28]"}
  - {target: 00592655, status: hypothesis, text: "00592655  call 0x4028d0          ; BSStringT 代入（文字列採用）"}
  - {target: 0059265a, status: hypothesis, text: "0059265a  jmp  0x592680"}
  - {target: 0059265c, status: hypothesis, text: "0059265c  push 0xfde"}
  - {target: 00592663, status: hypothesis, text: "00592663  call 0x588bd0          ; GetFloat(0xFDE)"}
  - {target: 00592668, status: hypothesis, text: "00592668  sub  esp,8"}
  - {target: 0059266b, status: hypothesis, text: "0059266b  fstp qword ptr [esp]   ; double 化"}
  - {target: 0059266e, status: hypothesis, text: "0059266e  lea  eax,[esp+0x28]"}
  - {target: 00592672, status: hypothesis, text: "00592672  push 0xa6b1a4          ; format リテラル"}
  - {target: 00592677, status: hypothesis, text: "00592677  push eax"}
  - {target: 00592678, status: hypothesis, text: "00592678  call 0x402e30          ; sprintf"}
  - {target: 0xA6B1A4, status: hypothesis, text: "- format リテラル **`0xA6B1A4` = `\"%0.f\"`**（probe8 実読、近傍に `\"ant find menu class!\"` と float 定数 3 個）。`%`＋flag `0`＋精度 `.`（数字なし＝精度 0）＋`f`、**幅なし**（flag `0` は幅が無いため無効）。→ **整数へ丸め・小数なし・ゼロ詰めなし・正値は符号なし（負のみ `-`）**。"}
  - {target: 00592390, status: hypothesis, text: "- **per-tile の format 上書きは無い**: `FUN_00592390` 内の trait push は `0xFA1`(visible)/`0xFAC`(y)/`0xFAD`(x)/`0xFD1`/`0xFD3`/`0xFD4`(wrapwidth)/`0xFD5`/`0xFD6`/`0xFD7`/`0xFD8`/`0xFDE`(string)/`0xFA7`(alpha)/`0xFAB`/`0xFCA`(height)/`0xFCB`(width)/`0xFC8`/`0xFCC`(red)/`0xFCD`(green)/`0xFCE`(blue)/`0xFEF` のみ。**format を読む trait は 0 件**。`stats_menu.xml` に `<format>` 要素も **0 件**。→ format は**グローバル既定 `%0.f`**。知り方: `FUN_00592390` を線形逆アセンブル（probe6/7/9）。"}
  - {target: 0xFB1, status: hypothesis, text: "| 値の供給元 | user3(`0xFB1`) = skill current（`fild dword`＝整数値 float）。base は user7(`0xFB5`) | `[確定(命令)]` §3 |"}
  - {target: 00592390, status: hypothesis, text: "- **N2（format は値要素固有でない＝グローバル）**: 同一 `FUN_00592390` が全 text tile の `0xFDE` を扱い、format は 1 箇所の即値 `\"%0.f\"` のみ。値要素だけ別 format という分岐は存在しない `[確定(命令)]` §4。"}
  - {target: 0xFDE, status: hypothesis, text: "- **N3（string と float の 2 経路）**: `stat_item_value` の `<string>` は float trait の `<copy>`。GetString(`0xFDE`) が非空なら文字列採用、空なら GetFloat → `%0.f`。→ 「文字列で入っていればそのまま、数値なら `%0.f`」の 2 経路 `[確定(命令)]` §4。"}
  - {target: 0xA6B1A4, status: hypothesis, text: "- **N4（format 文字列は実在する固有値）**: `0xA6B1A4` は `%0.f`（近傍は `\"ant find menu class!\"` と float 定数）。`%.0f`/`%.1f`/`%.2f` は別 VA（`0xA30940`/`0xA30647`/`0xA30515`）に存在し、`FUN_00592390` はそれらを参照しない `[確定(命令)]` §4。"}
  - {target: 0058cf40, status: hypothesis, text: "- **U-1（loader の型）**: loader（`FUN_0058cf40`、caller = menu loader `0x590420` / template 実体化 `0x585410`）が、数値 `<string>` を **float のまま 0xFDE に入れる**か、**文字列化して入れる**か。`FUN_0058cf40` 内に sprintf（`0x402E30`）は 0 件で float→string 整形は無いため「float のまま（render が `%0.f` で整形）」が有力だが、同関数は trait `0xFDE`/`0xFE6` を string 経路へ振る分岐（`0x58D017`/`0x58D083`）を持つ。**最終確認は実機（ゲーム内 StatsMenu p3 の値表示）で要** `[部分確定]`。"}
  - {target: 0xFB1, status: hypothesis, text: "0xFB1 - 0xFAE = 3  -> user3 ; 0xFB5 - 0xFAE = 5 -> user7            # python 検算"}
  - {target: 005dc630, status: hypothesis, text: "- 関数: 行 builder `FUN_005dc630`（`0x5DC630`）、TileText render `FUN_00592390`（`0x592390`）、TileText vtable `0xA6AEC4`（slot+04 `0x592250`／slot+08 `0x592390`）、SetFloat `0x58CEB0`→impl `0x58CA00`、SetString `0x58CED0`→impl `0x58CA50`、trait 検索 `0x58B220`、GetString `0x588C10`、GetFloat `0x588BD0`、BSStringT 代入 `0x4028D0`、sprintf thunk `0x402E30`、AV base getter `0x5F1910`、player `0xB333C4`、vtable AV getter slot `+0x284`、trait 適用 `FUN_0058cf40`（`0x58CF40`）、menu loader `0x590420`、template 実体化 `0x585410`。"}
  - {target: 0xA6B1A4, status: hypothesis, text: "- データ: `0xA6B1A4` = `\"%0.f\"`（format）、`0xA379B4`（float 2.0）、`0xA3DDD8`（double）、`0xA2F7EC`（空文字列）、`0xA6A3D8`（trait 名 `\"string\"`）。"}
値表: claims.tsv#38818-38860, targets.tsv

# v715 — StatsMenu の値列（`0xFB1`）（採番 v715 / 効くチケット: #224 / t#021）

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）＋ `menus\main\stats_menu.xml`（md5 `d93099459ed60a01c3ed555931fe0c71`、100.4 KB / 3478 行）。
- 目的: Skills タブ（p3）の値列 `stat_item_value` の **id・位置・幅・整列・整形（符号、桁）** と、**未訓練/0/上限**の表示。陰性対照: 値を持たない行。
- 先行: `v687`（値要素の存在・供給の一次確認）、`v559`（p2 の値/色対応・タブ仕様）、`v677`（値スロット `user6`）、`v688`（scroll マーカー）。
- 手法: capstone 5.0.7（`uv run --with capstone python 'D:\re\v715_probeN.py'`、ハーネス `D:\re\v307_common.py`）。probe `v715_probe1..18` 全 EXIT=0、出力 `D:\re\out_v715_probe*.txt`。
- `[Ghidra:不可]`: `list_instances` = **instances 0**（起動インスタンス無し）。**Ghidra 由来の根拠は 0 件**、全根拠 capstone ＋ XML。
- `%TEMP%` に成果物なし（probe・出力とも `D:\re\`）。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。各結論に「知り方」を散文で添える。範囲は半開区間。算術は python で検算。

---

## 事実

### 1. 骨子（1 行結論）`[確定(XML)+命令]`

Skills タブ（p3）の行 `stat_item`（`<id> 34</id>`、`stat_skill_template`）の値列は **`<text name="stat_item_value">`**。**`<id>` を持たない**（値要素に `<id>` 子なし。行 rect の id 34 のみ）。`<string>` = **`<copy src="parent()" trait="user3"/>`**（= trait `0xFB1` = skill current、整数値 float）。位置 **x=555 / y=20**、**`<justify> center`**、**wrapwidth 250**、alpha 255、depth 1、clips true。色は **user3 と user7（= skill base）の比較**で under/even/over の 3 態。**表示は `sprintf("%0.f", 値)` = 整数（小数なし）**。知り方: XML の該当要素を全文読取（L3099-3294）＋ render `FUN_00592390` の 0xFDE 分岐を線形逆アセンブル。

### 2. XML（値要素の素性）`[確定(XML)]`

`stat_skill_template`（L3099）の行 `<rect name="stat_item">`（`<id> 34`、`<target> true`、`repeatvertical`、`<alpha> 0`、depth 3、width 600、height 69、clips/locus true、y = listindex×70）の子は 5 個:

| 子 | 種類 | 読む trait |
|---|---|---|
| `stat_item_icon` | image | `parent().user5`（icon）, x3 y3 w64 h64 |
| `stat_item_label` | text | `parent().user4`（AV 名）, justify left, (117,59,33), wrap 300, x75 |
| `temp_fill_bar` | image | user0 = parent().user2 / parent().user1（進捗）, x330 y22 |
| **`stat_item_value`** | **text** | **`parent().user3`（値）**, justify center, x555 y20, wrap 250 |
| `stat_item_line` | image | 罫線, x−30 y68 w636 h3 |

- **`stat_item_value`（L3200-3274）**: `<id>` **なし** / depth 1 / `<string>` = `<copy src="parent()" trait="user3"/>` / `<justify> &center;` / alpha 255 / `<wrapwidth> 250` / clips true / **x 555** / **y 20**。
- **色（3 態）**: red/green/blue は各 `<copy src="StatsMenu" trait="_red_under"/>` を基底に、`<onlyif>`（user3 `<`/`==`/`>` user7）で under/even/over を `<add>`（L3206-3268）。
- **ルート定数（L13-23）**: `_red_under/_green_under/_blue_under` = **208/0/0**（赤）／`_red_even/_green_even/_blue_even` = **51/79/142**（青灰）／`_red_over/_green_over/_blue_over` = **0/128/0**（緑）。
- 知り方: `stats_menu.xml` L13-23 / L3099-3294 を全文読取。

### 3. 供給（行 builder `FUN_005dc630`）`[確定(命令)]`

`ret 8`（arg1 = ラベル, arg2 = AV 添字）。値と base の供給（probe4 実読、`D:\re\out\v687_probe4.txt`）:

| 命令（原文） | 生バイト | trait | 値 |
|---|---|---|---|
| `0x5DC83E mov ecx,[0xB333C4]` → `0x5DC846 mov edx,[eax+0x284]` → `0x5DC84D call edx` → `0x5DC853 fild dword` → `0x5DC85D push 0xFB1` → `0x5DC862 call 0x58CEB0` | `68b10f0000` | `0xFB1` user3 | **skill current**（player の vtable+0x284 戻り int を float 化, SetFloat） |
| `0x5DC8A2 mov ecx,[0xB333C4]` → `0x5DC8A9 call 0x5F1910`（AV base getter, arg=edi） → `0x5DC8B2 fild dword` → `0x5DC8BC push 0xFB5` → `0x5DC8C1 call 0x58CEB0` | `68b50f0000` | `0xFB5` user7 | **skill base**（`0x5F1910` の戻り int を float 化, SetFloat） |
| `0x5DC871 push 0xFB2` → `0x5DC878 call 0x58CED0` | `68b20f0000` | `0xFB2` user4 | AV 名（SetString, `0x565CC0`） |
| `0x5DC882 push 0xFB3` → `0x5DC889 call 0x58CED0` | `68b30f0000` | `0xFB3` user5 | icon（SetString） |
| `0x5DC898 push 0xFB4` → `0x5DC89D call 0x58CEB0` | `68b40f0000` | `0xFB4` user6 | internal（SetFloat） |
| `0x5DC834 push 0xFAA` → `0x5DC839 call 0x58CEB0` | `68aa0f0000` | `0xFAA` listindex | 行 index |

- `0x58CEB0` = SetFloat（`0x58B220`(trait 検索) → `0x58CA00`）、`0x58CED0` = SetString（→ `0x58CA50`）。知り方: `FUN_005dc630` を線形逆アセンブルし `push` 即値と `call` を全列挙（probe4 / probe11）。

### 4. 整形（float trait → 表示文字列）`[確定(命令)]`

TileText render **`FUN_00592390`**（TileText vtable `0xA6AEC4` slot+08、`0xA6AEC4+8 = 0x00592390`）の `<string>`（trait `0xFDE`）処理:

```
0059261c  push 0xfde
0059262a  call 0x588c10          ; GetString(0xFDE)
0059262f  test eax,eax
00592631  je   0x59265c          ; (null -> float path)
00592633  push 0xfde
0059263a  call 0x588c10          ; GetString(0xFDE)
0059263f  cmp  byte ptr [eax],bl ; *str == 0 ?
00592641  je   0x59265c          ; 空 -> float path
00592643  push 0xfde
0059264a  call 0x588c10
0059264f  push ebx               ; 0
00592650  push eax               ; 文字列
00592651  lea  ecx,[esp+0x28]
00592655  call 0x4028d0          ; BSStringT 代入（文字列採用）
0059265a  jmp  0x592680
0059265c  push 0xfde
00592663  call 0x588bd0          ; GetFloat(0xFDE)
00592668  sub  esp,8
0059266b  fstp qword ptr [esp]   ; double 化
0059266e  lea  eax,[esp+0x28]
00592672  push 0xa6b1a4          ; format リテラル
00592677  push eax
00592678  call 0x402e30          ; sprintf
```

- format リテラル **`0xA6B1A4` = `"%0.f"`**（probe8 実読、近傍に `"ant find menu class!"` と float 定数 3 個）。`%`＋flag `0`＋精度 `.`（数字なし＝精度 0）＋`f`、**幅なし**（flag `0` は幅が無いため無効）。→ **整数へ丸め・小数なし・ゼロ詰めなし・正値は符号なし（負のみ `-`）**。
- **per-tile の format 上書きは無い**: `FUN_00592390` 内の trait push は `0xFA1`(visible)/`0xFAC`(y)/`0xFAD`(x)/`0xFD1`/`0xFD3`/`0xFD4`(wrapwidth)/`0xFD5`/`0xFD6`/`0xFD7`/`0xFD8`/`0xFDE`(string)/`0xFA7`(alpha)/`0xFAB`/`0xFCA`(height)/`0xFCB`(width)/`0xFC8`/`0xFCC`(red)/`0xFCD`(green)/`0xFCE`(blue)/`0xFEF` のみ。**format を読む trait は 0 件**。`stats_menu.xml` に `<format>` 要素も **0 件**。→ format は**グローバル既定 `%0.f`**。知り方: `FUN_00592390` を線形逆アセンブル（probe6/7/9）。

### 5. 未訓練・0・上限の表示 `[確定(XML)+命令]`

- **0（未訓練）**: user3 = 0 → `sprintf("%0.f", 0.0)` = **`"0"`**。色 = user3(0) vs user7(base)。base > 0 なら `_red_under`（赤 208,0,0）。
- **上限**: user3 = 100 → **`"100"`**。色 = 100 vs base（over なら緑 0,128,0）。
- **進捗バー `temp_fill_bar`（user0 = user2/user1）は「値」ではなく進捗**。値列とは別要素（幅 250 の数値テキスト vs x330 のバー）。知り方: XML §2 ＋ builder §3。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| 値要素の id | **無し**（`stat_item_value` に `<id>` 子なし。行 rect の id 34 のみ） | `[確定(XML)]` §2 |
| 位置 | **x=555 / y=20** | `[確定(XML)]` §2 |
| 幅 | **wrapwidth 250**（text tile の実幅は文字列実測、250 は上限） | `[確定(XML)]` §2 |
| 整列 | **center** | `[確定(XML)]` §2 |
| 整形（符号・桁） | **`%0.f`** → 整数、0 桁、ゼロ詰めなし、正値は符号なし（負のみ `-`） | `[確定(命令)]` §4 |
| 未訓練・0・上限 | 0→`"0"` / 100→`"100"`、色 = user3 vs user7 で under(赤 208,0,0)/even(青灰 51,79,142)/over(緑 0,128,0) | `[確定(XML)]` §2/§5 |
| 値の供給元 | user3(`0xFB1`) = skill current（`fild dword`＝整数値 float）。base は user7(`0xFB5`) | `[確定(命令)]` §3 |
| 色の比較 | user3（現在）と user7（base）の `<`/`==`/`>` | `[確定(XML)]` §2 |
| `v687` U-4（値の丸め） | **`%0.f` で解消**（整数・小数なし） | `[確定(命令)]` §4 |
| 値列の有無の決め方 | 「子 text が数値 value trait を `<copy>` するか」で決まる | `[確定(XML)]` §2 ＋ 陰性対照 N1 |

---

## 陰性対照

- **N1（値を持たない行）**: `stat_faction_template`（`stats_menu.xml` L3297、`<id> 44`）の行 `stat_faction_item` の子 text は `stat_faction_item_name`（`parent().user1`）/`stat_faction_item_rank`（`parent().user2`）/次ランク（`parent().user3`）で、**数値 value trait を読む値要素が 0 個**（すべて文字列）。→ 値列の有無は「子 text が数値 trait を `<copy>` するか」で決まり、faction 行は**持たない側** `[確定(XML)]`。
- **N2（format は値要素固有でない＝グローバル）**: 同一 `FUN_00592390` が全 text tile の `0xFDE` を扱い、format は 1 箇所の即値 `"%0.f"` のみ。値要素だけ別 format という分岐は存在しない `[確定(命令)]` §4。
- **N3（string と float の 2 経路）**: `stat_item_value` の `<string>` は float trait の `<copy>`。GetString(`0xFDE`) が非空なら文字列採用、空なら GetFloat → `%0.f`。→ 「文字列で入っていればそのまま、数値なら `%0.f`」の 2 経路 `[確定(命令)]` §4。
- **N4（format 文字列は実在する固有値）**: `0xA6B1A4` は `%0.f`（近傍は `"ant find menu class!"` と float 定数）。`%.0f`/`%.1f`/`%.2f` は別 VA（`0xA30940`/`0xA30647`/`0xA30515`）に存在し、`FUN_00592390` はそれらを参照しない `[確定(命令)]` §4。

---

## 未確定

- **U-1（loader の型）**: loader（`FUN_0058cf40`、caller = menu loader `0x590420` / template 実体化 `0x585410`）が、数値 `<string>` を **float のまま 0xFDE に入れる**か、**文字列化して入れる**か。`FUN_0058cf40` 内に sprintf（`0x402E30`）は 0 件で float→string 整形は無いため「float のまま（render が `%0.f` で整形）」が有力だが、同関数は trait `0xFDE`/`0xFE6` を string 経路へ振る分岐（`0x58D017`/`0x58D083`）を持つ。**最終確認は実機（ゲーム内 StatsMenu p3 の値表示）で要** `[部分確定]`。
- **U-2（丸め tie）**: `%0.f` の x.5 の丸め（MSVC printf の round-half-away vs 最近接偶数）。値は `fild dword`＝整数値 float なので**実害なし** `[未確定]`。
- **U-3（center の基準）**: text tile の実幅（wrapwidth 250 は上限）と、center 整列時の x=555 の基準（tile 幅 0 か文字列幅か）。表示位置の最終確認は実機で要 `[部分確定]`。
- **U-4（`stat_item_line` の `_file_`）**: 罫線 image は `listindex mod 3 + 1` で `_file_1..3`（3 種の DDS）を選ぶ。値列とは無関係 `[確定(XML)]`（付記）。

### 検算（python）

```
%0.f = flag '0' (no width -> no effect) + precision '.'(0) + 'f'   # -> 整数, 0 桁
0xFB1 - 0xFAE = 3  -> user3 ; 0xFB5 - 0xFAE = 5 -> user7            # python 検算
under=(208,0,0) even=(51,79,142) over=(0,128,0)                     # stats_menu.xml L13-23
```

---

## 参照（capstone 実読／XML）

- 関数: 行 builder `FUN_005dc630`（`0x5DC630`）、TileText render `FUN_00592390`（`0x592390`）、TileText vtable `0xA6AEC4`（slot+04 `0x592250`／slot+08 `0x592390`）、SetFloat `0x58CEB0`→impl `0x58CA00`、SetString `0x58CED0`→impl `0x58CA50`、trait 検索 `0x58B220`、GetString `0x588C10`、GetFloat `0x588BD0`、BSStringT 代入 `0x4028D0`、sprintf thunk `0x402E30`、AV base getter `0x5F1910`、player `0xB333C4`、vtable AV getter slot `+0x284`、trait 適用 `FUN_0058cf40`（`0x58CF40`）、menu loader `0x590420`、template 実体化 `0x585410`。
- データ: `0xA6B1A4` = `"%0.f"`（format）、`0xA379B4`（float 2.0）、`0xA3DDD8`（double）、`0xA2F7EC`（空文字列）、`0xA6A3D8`（trait 名 `"string"`）。
- XML: `tools/BSAFileExtractor/extracted/menus/main/stats_menu.xml`（md5 `d93099459ed60a01c3ed555931fe0c71`）: ルート定数 L13-23、`stat_p3` L1898、`stat_skill_template` L3099、`stat_item_value` L3200、`stat_faction_template` L3297。
- probe: `D:\re\v715_probe1..18.py`（EXIT=0）、出力 `D:\re\out_v715_probe*.txt`、先行 `D:\re\v687_probe4.py`。
- 先行裁定: `tmp/re/v687_skill_value_column.md`、`tmp/re/v559_statsmenu_tabs_ruling.md`、`tmp/re/v677_toggle_value_text.md`。

### `#224` / `t#021` への含意

- Skills タブ（p3）の行は**値要素を持たない**（`v687`）が、行テンプレートの**別メニュー（StatsMenu）**の値列は `stat_item_value` = user3（skill current）を **`%0.f`（整数）** で中央表示する。移植で数値を出すなら format は `%0.f`（整数・小数なし）。
- 色は user3 と user7（base）の比較 3 態（under 赤 / even 青灰 / over 緑）。
