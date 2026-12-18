id: v688
title: v688 裁定書 — chargen `vertical_scroll_marker`（束縛スロット 21 / #227・#217）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [確定(データ)] / [部分確定] / [未確定]。各結論の「知り方」は散文で添える。
status: confirmed
kind: 裁定
targets: 0xFA1, 0x7DE, 0xFB0, 0xFB6, 0xFD9, 0x1389, 0x138C, 0x138D, 0x7D1, 0x7D2, 0x7DD, 0xFAF
evidence: 確定(命令), 確定(データ), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\re\\Oblivion.exe`、**7,898,624 B**、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）と"}
  - {target: 0xEB4, status: hypothesis, text: "- マーカー定義: `vertical_scroll.xml` L108-159（file offset `0xEB4` = `<image name=\"vertical_scroll_marker\">`）:"}
  - {target: 0xF6E, status: hypothesis, text: "- `<cropy> 32 </cropy>`（L112、file offset `0xF6E`）／`<cropx>` は**無し**"}
  - {target: 0xFB2, status: hypothesis, text: "- `<depth> 6 </depth>`、`<width> 20 </width>`、`<height> 42 </height>`（L113-115、height は offset `0xFB2`）"}
  - {target: 0x1619, status: hypothesis, text: "- `<id> <copy src=\"parent()\" trait=\"user6\"/> </id>`（L109）→ 親（バー）の `user6` = **21**（`race_sex_menu.xml` L191、offset `0x1619`）"}
  - {target: 0x1293, status: hypothesis, text: "- 親（バー）側 `race_sex_menu.xml` L169-196（`<image name=\"race_scroll_bar\">` offset `0x1293`、`<include src=\"vertical_scroll.xml\" />` offset `0x12B4`）:"}
  - {target: 0x169C, status: hypothesis, text: "- `<user1> 0 </user1>`（L183）／`<user2> RaceSexMenu.user1 − 6 </user2>`（L184-187）／`<user6> 21 </user6>`（L191）／`<user8> 6 </user8>`（L193、offset `0x169C`）"}
  - {target: 0058A1C0, status: hypothesis, text: "trait 名の実体文字列（`.rdata`）と、trait レジストリ `FUN_0058A1C0` の登録 site（`push <id>; push <nameptr>; mov ecx,esi; call 0x58A0A0`）:"}
  - {target: 0xA69E80, status: hypothesis, text: "| `visible` | `0xA69E80` | `0x58AE3B` `push 0xFA1` / `0x58AE40` push name | **0xFA1** |"}
  - {target: 0xA6A3B8, status: hypothesis, text: "| `user1` | `0xA6A3B8` | `0x58AC92` | **0xFAF** |"}
  - {target: 0xA6A3B0, status: hypothesis, text: "| `user2` | `0xA6A3B0` | `0x58ACA3` | **0xFB0** |"}
  - {target: 0xA6A3A8, status: hypothesis, text: "| `user3` | `0xA6A3A8` | `0x58ACB4` | **0xFB1** |"}
  - {target: 0xA6A3A0, status: hypothesis, text: "| `user4` | `0xA6A3A0` | `0x58ACC5` | **0xFB2** |"}
  - {target: 0xA6A398, status: hypothesis, text: "| `user5` | `0xA6A398` | `0x58ACD6` | **0xFB3** |"}
  - {target: 0xA6A390, status: hypothesis, text: "| `user6` | `0xA6A390` | `0x58ACE7` | **0xFB4** |"}
  - {target: 0xA6A388, status: hypothesis, text: "| `user7` | `0xA6A388` | `0x58ACF8` | **0xFB5** |"}
  - {target: 0xA6A380, status: hypothesis, text: "| `user8` | `0xA6A380` | `0x58AD09` | **0xFB6** |"}
  - {target: 0xA6A378, status: hypothesis, text: "| `user9` | `0xA6A378` | `0x58AD1A` | **0xFB7** |"}
  - {target: 0xA6A370, status: hypothesis, text: "| `user10` | `0xA6A370` | `0x58AD2B` | **0xFB8** |"}
  - {target: 0xA6A4D0, status: hypothesis, text: "| `filename` | `0xA6A4D0` | `0x58AAC7` | **0xFE6** |"}
  - {target: 0xA6A518, status: hypothesis, text: "| `cropx` | `0xA6A518` | `0x58AA3F` | **0xFDA** |"}
  - {target: 0xA6A510, status: hypothesis, text: "| `cropy` | `0xA6A510` | `0x58AA50` | **0xFD9** |"}
  - {target: 0xFAE, status: hypothesis, text: "（`userN = 0xFAE + N`。`v662` 裁定の `user2=0xFB0` と一致。）"}
  - {target: 0x58A736, status: hypothesis, text: "演算子タグ（同レジストリ `0x58A736..0x58A824`）: `add`=**0x7D2**（`0x58A731`）/ `copy`=**0x7D1**（`0x58A764`）/ `sub`=**0x7D3**（`0x58A8DA`）/ `mul`=**0x7D4**（`0x58A841`）/ `div`=**0x7D5**（`0x58A775`）/ `gt`=**0x7D8**（`0x58A7A8`）/ `min`=**0x7DD**（`0x58A81F`）/ `max`=**0x7DE**（`0x58A80E`）。"}
  - {target: 0x1389, status: hypothesis, text: "スコープタグ: `parent`=**0x1389**（`0x58AFF5`）/ `sibling`=**0x138C**（`0x58B017`）/ `child`=**0x138D**（`0x58AFD3`）。"}
  - {target: 0xFD9, status: hypothesis, text: "`vertical_scroll.xml` L117-125（offset `0xFD9`）:"}
  - {target: 0x7A5, status: hypothesis, text: "`_scrollable_range`（L40-44、offset `0x7A5`）= `max(user2 − user1, 0)`。"}
  - {target: 0xFA1, status: hypothesis, text: "- **U-1**: `<visible>` が無い子タイルへ親の不可視が伝播する正確な機構。`visible`=trait `0xFA1` は `.text` に `push 0xFA1` が 332 件あり広く使われるが、その中から「親不可視なら子を描かない」カリング箇所を静的に特定できていない。→ 伝播そのものは `[部分確定]`（バーが不可視なら children も出ない、という標準挙動を前提に置く）。"}
  - {target: 0058A1C0, status: hypothesis, text: "- **U-4**: `_value_scrolled_to` のスタック式（`<add>`×5 の足し込み順と `<min>`/`<max>` の適用順）の厳密な意味論。閉形式（加算→`[0, user2−user1]` クランプ）は XML コメントと式構造から読めるが、式評価器 `FUN_0058A1C0` 系の `add`/`min`/`max` 実装（0x7D2/0x7DD/0x7DE）を逆読して確定してはいない。"}
  - {target: 005C93F0, status: hypothesis, text: "- **U-5**: `race_scroll_bar.user7`（現在値）を原作がコードからも書くか。`FUN_005C93F0`（一覧行ヘルパ、`0x5C94A1 push 0xFA8`〜`0x5C9576 push 0xFB6`）は**行タイル**の `id/listindex/user1..user8` を書く（`v688_probe4`）が、これはスクロールバーの `user6/user7/user8` ではない。バー側の `user7` がコードで書かれるかは未確認。"}
  - {target: 0xFA1, status: hypothesis, text: "| `D:\\re\\v688_probe2.py` | `D:\\re\\out\\v688_probe2_out.txt` | 各登録 site の逆アセンブル → trait id 即値（`0xFA1`/`0xFAF..0xFB8`/`0xFE6`/`0xFDA`/`0xFD9`、演算子 `0x7D1..0x7DE`、`0x1389/0x138C/0x138D`） |"}
  - {target: 0xFA1, status: hypothesis, text: "| `D:\\re\\v688_probe3.py` | `D:\\re\\out\\v688_probe3_out.txt` | `push 0xFA1/0xFB4/0xFB5/0xFB6/…` の site 列挙（`visible` 332 件） |"}
  - {target: 0xFB0, status: hypothesis, text: "- 既存裁定との整合: `race_sex_panel.cpp:650-660`（バー rect `x=parent.w-20, y=25, w=20, h=parent.h-50`）、`tmp/re/v662_toggle_slider_label_rect.md`（trait `user2=0xFB0`）、`docs/chargen_ui_spec.md` §4（束縛スロット 20/21）・§9.3。"}
値表: claims.tsv#38163-38195, targets.tsv

# v688 裁定書 — chargen `vertical_scroll_marker`（束縛スロット 21 / #227・#217）

- 対象: `Oblivion.exe`（`D:\re\Oblivion.exe`、**7,898,624 B**、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）と
  `race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe` — `D:\re\XML_CANONICAL.txt` の `raw_match = True` と一致）＋
  `vertical_scroll.xml`（prefab、5,579 B、md5 `ebd9690769a84663261e369c1cff3d05`）。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone`）による `.text` 逆アセンブル＋`push imm32` 即値走査。EXE 根拠は `0xXXXXXX [capstone]`、XML は `[XML]`、atlas 画素は `[atlas]`。
- probe: `D:\re\v688_probe.py` / `v688_probe2.py` / `v688_probe3.py` / `v688_probe4.py` / `v688_atlas.py` / `v688_math.py`（すべて **EXIT=0**）。出力 `D:\re\out\v688_*_out.txt`。`%TEMP%` に成果物なし。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[確定(データ)]` / `[部分確定]` / `[未確定]`。各結論の「知り方」は散文で添える。

---

## 事実

### 0. 骨子

- `vertical_scroll_marker` は **`race_scroll_bar` の子**（prefab `include` で注入）で、バーの**中を動く**。別要素ではない。
- rect は **親ローカル `x=0, y=<式>, w=20, h=42`**、テクスチャはブランド共通の **`Menus\Shared\all_general_scrollbar.dds`**（cropx 既定 = 0、cropy = 32）。
- 表示条件はバーの `<visible>` = **`user2 > 0`**（＝項目数が可視数を超えるときだけ）。マーカー自身は `<visible>` を持たず親に従う。
- 位置式は **`y = (parent.height − me.height) × ((_value_scrolled_to − parent.user1) / parent._scrollable_range)`**。すべて XML の式で与えられ、EXE は汎用の式評価器で解く。

### 1. 幾何とテクスチャ `[確定(XML)]`

- マーカー定義: `vertical_scroll.xml` L108-159（file offset `0xEB4` = `<image name="vertical_scroll_marker">`）:
  - `<filename> Menus\Shared\all_general_scrollbar.dds </filename>`（L111）
  - `<cropy> 32 </cropy>`（L112、file offset `0xF6E`）／`<cropx>` は**無し**
  - `<depth> 6 </depth>`、`<width> 20 </width>`、`<height> 42 </height>`（L113-115、height は offset `0xFB2`）
  - `<x> 0 </x>`（L116）
  - `<id> <copy src="parent()" trait="user6"/> </id>`（L109）→ 親（バー）の `user6` = **21**（`race_sex_menu.xml` L191、offset `0x1619`）
  - `<target> &true; </target>`（L110）= クリック/ドラッグ対象
- 親（バー）側 `race_sex_menu.xml` L169-196（`<image name="race_scroll_bar">` offset `0x1293`、`<include src="vertical_scroll.xml" />` offset `0x12B4`）:
  - `<x> parent.width − 20 </x>` / `<y> 25 </y>` / `<height> parent.height − 50 </height>`（L173-181）
  - 親 = `race_window`（500×558、L149-156）→ **バー rect = `(480, 25, 20, 508)`**（`[XML]`。`500−20=480`、`558−50=508` は python 検算済み）
  - `<user1> 0 </user1>`（L183）／`<user2> RaceSexMenu.user1 − 6 </user2>`（L184-187）／`<user6> 21 </user6>`（L191）／`<user8> 6 </user8>`（L193、offset `0x169C`）
- `RaceSexMenu.user1` の意味は XML L13 のコメント `<!-- how many items are in the currently visible pane -->`。→ **`user2 = 項目数 − 6`**。

### 2. trait / 演算子の EXE アドレス `[確定(命令)]`

trait 名の実体文字列（`.rdata`）と、trait レジストリ `FUN_0058A1C0` の登録 site（`push <id>; push <nameptr>; mov ecx,esi; call 0x58A0A0`）:

| 名前 | 文字列 VA | push id site | **id** |
|---|---|---|---|
| `visible` | `0xA69E80` | `0x58AE3B` `push 0xFA1` / `0x58AE40` push name | **0xFA1** |
| `user1` | `0xA6A3B8` | `0x58AC92` | **0xFAF** |
| `user2` | `0xA6A3B0` | `0x58ACA3` | **0xFB0** |
| `user3` | `0xA6A3A8` | `0x58ACB4` | **0xFB1** |
| `user4` | `0xA6A3A0` | `0x58ACC5` | **0xFB2** |
| `user5` | `0xA6A398` | `0x58ACD6` | **0xFB3** |
| `user6` | `0xA6A390` | `0x58ACE7` | **0xFB4** |
| `user7` | `0xA6A388` | `0x58ACF8` | **0xFB5** |
| `user8` | `0xA6A380` | `0x58AD09` | **0xFB6** |
| `user9` | `0xA6A378` | `0x58AD1A` | **0xFB7** |
| `user10` | `0xA6A370` | `0x58AD2B` | **0xFB8** |
| `filename` | `0xA6A4D0` | `0x58AAC7` | **0xFE6** |
| `cropx` | `0xA6A518` | `0x58AA3F` | **0xFDA** |
| `cropy` | `0xA6A510` | `0x58AA50` | **0xFD9** |

（`userN = 0xFAE + N`。`v662` 裁定の `user2=0xFB0` と一致。）

演算子タグ（同レジストリ `0x58A736..0x58A824`）: `add`=**0x7D2**（`0x58A731`）/ `copy`=**0x7D1**（`0x58A764`）/ `sub`=**0x7D3**（`0x58A8DA`）/ `mul`=**0x7D4**（`0x58A841`）/ `div`=**0x7D5**（`0x58A775`）/ `gt`=**0x7D8**（`0x58A7A8`）/ `min`=**0x7DD**（`0x58A81F`）/ `max`=**0x7DE**（`0x58A80E`）。
スコープタグ: `parent`=**0x1389**（`0x58AFF5`）/ `sibling`=**0x138C**（`0x58B017`）/ `child`=**0x138D**（`0x58AFD3`）。

### 3. 幾何・式は「データ」であって「コード」ではない `[確定(データ)]`

`grep -aob` で `Oblivion.exe` を走査した結果、次の文字列は **0 件**:

- タイル名 `vertical_scroll_marker` / `vertical_scroll_topside` / `vertical_scroll_bottomside` / `vertical_scroll_top` / `vertical_scroll_bottom`
- カスタム trait タグ `_value_scrolled_to` / `_scrollable_range`
- テクスチャ名 `all_general_scrollbar`

→ **幾何・表示条件・位置式は XML（prefab）が持ち、EXE は §2 の汎用 trait/演算子で解釈するだけ**。原作にマーカー専用の描画コードは無い（`race_sex_panel.cpp:661 scrollBarRectDevice` のようなマーカー式を探しても見つからない理由がこれ）。

### 4. 位置式（原文）`[確定(XML)]`

`vertical_scroll.xml` L117-125（offset `0xFD9`）:

```
<y> <!-- set my position relative to the current scroll -->
    <copy src="parent()" trait="height"/>
    <sub src="me()" trait="height"/>
    <mul>
        <copy src="me()" trait="_value_scrolled_to"/>
        <sub src="parent()" trait="user1"/>
        <div src="parent()" trait="_scrollable_range"/>
    </mul>
</y>
```

`_scrollable_range`（L40-44、offset `0x7A5`）= `max(user2 − user1, 0)`。

**閉形式**: `y = (parent.height − 42) × (value − parent.user1) / max(0, parent.user2 − parent.user1)`。
race では `parent.user1 = 0` なので **`y = 466 × value / user2`**（`508−42=466`、python 検算）。

`value` = マーカーの `_value_scrolled_to`（L126-150）= `(bottom.clicked − top.clicked)×user3 ＋ (bottomside.clicked − topside.clicked)×user4 ＋ (me.user9 + me.user10)×user3 ＋ parent.user5 ＋ parent.user10` を **`[0, user2 − user1]` にクランプ**。

バーの現在値はマーカーから取る: `vertical_scroll.xml` L22-24 の `<user7>` = `<copy src="child(vertical_scroll_marker)" trait="_value_scrolled_to"/>`。
→ **マーカーが値の保持者、`race_scroll_bar.user7`（＝ port の `scroll_rows`）はその報告値**。

ドラッグ換算も XML: マーカーの `<user8>`（L151-155）= `(parent.height − me.height) / _scrollable_range` = **1 値あたりのピクセル間隔**。

### 5. テクスチャ atlas 実測 `[確定(データ)]`

`app/src/main/assets/textures/ui/menus/shared__all_general_scrollbar.png` を PNG 復号した実測（`[atlas]`、`v688_atlas.py`）:

- 寸法 **64×128**、8-bit RGBA（colortype 6）。
- **col 32..52** は全 y で alpha≈5 の**連続した縦帯＝トラック（線）**。→ バー本体（root の `<cropx> 32 </cropx>`、L6）の crop 列。
- **col 0..20** に 3 帯:
  - y=0..31: 上矢印（`vertical_scroll_top`、cropy 既定 0 / h=32）
  - y=32..70: **マーカー**（cropy=32, h=42 → `[32,74)` と整合）
  - y≈96..118: 下矢印（`vertical_scroll_bottom`、cropy=98 / h=32）

→ マーカーは **cropx を継承せず既定 0** を使う（継承すると col 32..52 の「ただの線」を切り、マーカー形状が描けない）。マーカーの切り出しは **`[0,20) × [32,74)`**。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| マーカーの rect | 親ローカル `x=0, y=式, w=20, h=42, depth=6`。絶対 x = バー x = `parent.w−20` = 480 | [確定(XML)] |
| テクスチャと切り出し | `Menus\Shared\all_general_scrollbar.dds`、`cropx`(既定 0)〜+20 × `cropy`=32〜+42。atlas 実測 col0..20 / y 32..70 の帯と一致 | [確定(XML)+確定(データ)] |
| 表示条件 | バーの `<visible>` = `(user2 + user8) > user8` → **`user2 > 0`**（厳密不等）。マーカー自身は `<visible>` 無しで親に従う | [確定(XML)]（伝播は下記） |
| スクロール量→マーカー位置 | `y = (parent.height − me.height) × (value − parent.user1) / max(0, parent.user2 − parent.user1)`。race は `user1=0` で `y = 466 × value / user2` | [確定(XML)] |
| 値の出所 | マーカーの `_value_scrolled_to`（クリック/ドラッグ/初期値を加算し `[0, user2−user1]` にクランプ）。`race_scroll_bar.user7` はこの値の copy | [確定(XML)] |
| 非表示条件 | バーが不可視（`user2 ≤ 0`＝項目数 ≤ 可視数）ならマーカーも出ない。`_scrollable_range` の `max(0,…)` が 0 除算を防ぐ | [確定(XML)] |
| `race_scroll_bar` との関係 | **バーの子（バー内を動く）**。x はバー左端（`[480,500)`）、y は `[25,491]`（下端 `533`=バー下端）。ドラッグ id = `バー.user6 = 21` | [確定(XML)] |
| 幾何・式はコードかデータか | **データ**。タイル名・`_value_scrolled_to`・`_scrollable_range`・`all_general_scrollbar` は EXE に 0 件 | [確定(データ)] |

- 「知り方」: rect・式・visible は XML の該当行を命令（`file offset`）で確認した（命令で確認）。trait id・演算子 opcode は逆行（capstone）で確認した（命令で確認）。atlas は PNG を復号して画素で確認した（実行で観測）。EXE に文字列が無いことは `grep -aob` のヒット 0 件で確認した（データで確認）。

---

## 陰性対照

- **A. スクロール不要な Main（6 項目）でバーもマーカーも出ないこと** `[確定(XML)]`: `race_sex_panel.cpp:129-139 build_main()` は Main に 6 個（`Race`/`Face`/`Hair`/`Eyes`/`Age`/`Complexion`）を push する（ソースで確認）。→ `user2 = 6 − 6 = 0`、`visible = (0 + 6) > 6 = false`。`_scrollable_range = max(0, 0−0) = 0` なので、仮に描いても `y` は 0 除算域。**可視条件は「6 超過」で、Main は境界そのもの**。
  - 対照に落ちるページ: Hair=6 / Tone=6（いずれも `= 6` で非表示）、Shape=9 / Chin=7 / Mouth=10 / Nose=14（`> 6` で表示）。知り方はソースの push 数（`build_*()`）を数えて確認。
- **B. `race_scroll_bar` の rect と重なること** `[確定(XML)]`: バー x 範囲 `[480, 500)`（`500−20`〜`500`）に対し、マーカー x 範囲は `0`〜`20`（バー左端から）＝ **`[480, 500)` で完全一致**。マーカー y 下端は `value=user2` のとき `25 + 466 + 42 = 533` で、バー下端（`25 + 508 = 533`）に一致。→ **マーカーはバー矩形の内側から出ない**（python 検算済み）。
- **C. cropx を継承すると形状が消える** `[確定(データ)]`: atlas の col 32..52 は全 y で alpha≈5 の一様な線（`v688_atlas.py`）でマーカー形状を含まない。マーカー形状は col 0..20 / y=32..70 にある。→ 「cropx=親の 32 を継承」仮説は画素で反証される（継承しない／既定 0）。

---

## 未確定

- **U-1**: `<visible>` が無い子タイルへ親の不可視が伝播する正確な機構。`visible`=trait `0xFA1` は `.text` に `push 0xFA1` が 332 件あり広く使われるが、その中から「親不可視なら子を描かない」カリング箇所を静的に特定できていない。→ 伝播そのものは `[部分確定]`（バーが不可視なら children も出ない、という標準挙動を前提に置く）。
- **U-2**: 原作 DDS の実寸と crop。PNG は 64×128 だが、下矢印 `cropy=98`＋`h=32` = **130 > 128** で 2px 食い違う（atlas 実測の下矢印帯は y≈96..118）。DDS 原本の寸法か export 差分のどちらかは未確認。
- **U-3**: `cropx` に一般的な「未設定時の既定」があるか（0 なのか、親継承なのか）。マーカーについては atlas 画素から「既定 0・非継承」を推定したが、他の prefab で同様かは未確認。
- **U-4**: `_value_scrolled_to` のスタック式（`<add>`×5 の足し込み順と `<min>`/`<max>` の適用順）の厳密な意味論。閉形式（加算→`[0, user2−user1]` クランプ）は XML コメントと式構造から読めるが、式評価器 `FUN_0058A1C0` 系の `add`/`min`/`max` 実装（0x7D2/0x7DD/0x7DE）を逆読して確定してはいない。
- **U-5**: `race_scroll_bar.user7`（現在値）を原作がコードからも書くか。`FUN_005C93F0`（一覧行ヘルパ、`0x5C94A1 push 0xFA8`〜`0x5C9576 push 0xFB6`）は**行タイル**の `id/listindex/user1..user8` を書く（`v688_probe4`）が、これはスクロールバーの `user6/user7/user8` ではない。バー側の `user7` がコードで書かれるかは未確認。

---

## 効くチケット

- **#227（スクロール実装）**: port は `race_sex_panel.cpp:661 scrollBarRectDevice` でバーの外枠を出し、`race_sex_panel_instantiator.cpp:264-269` で `scroll_bar_widget_`（単色矩形）を置くだけで、**マーカーを描いていない**。本裁定の式（`y = 466 × value / user2`、切り出し `[0,20)×[32,74)`、表示条件 `user2 > 0`）で `scrollMarkerRect()` を追加できる。
- **#217（chargen ラベル/描画）**: マーカーは text ではなく image（trait `filename`/`cropx`/`cropy`）であり、#217 の text レーンとは別系統。描画順は `depth`=6（バー root の depth=1、top/bottom=4）で、矢印の上・他要素の下。

---

## 来歴（probe / 成果物）

| probe | 出力 | 内容 |
|---|---|---|
| `D:\re\v688_probe.py` | `D:\re\out\v688_probe_out.txt` | trait/演算子/スコープ名の文字列 VA と `push imm` xref、タイル名の非存在確認 |
| `D:\re\v688_probe2.py` | `D:\re\out\v688_probe2_out.txt` | 各登録 site の逆アセンブル → trait id 即値（`0xFA1`/`0xFAF..0xFB8`/`0xFE6`/`0xFDA`/`0xFD9`、演算子 `0x7D1..0x7DE`、`0x1389/0x138C/0x138D`） |
| `D:\re\v688_probe3.py` | `D:\re\out\v688_probe3_out.txt` | `push 0xFA1/0xFB4/0xFB5/0xFB6/…` の site 列挙（`visible` 332 件） |
| `D:\re\v688_probe4.py` | `D:\re\out\v688_probe4_out.txt` | `FUN_005C93F0`（一覧行ヘルパ）逆アセンブル＋ SetFloat/SetString 注記 |
| `D:\re\v688_atlas.py` | `D:\re\out\v688_atlas_out.txt` | `shared__all_general_scrollbar.png` 復号、行/列 alpha で band 同定 |
| `D:\re\v688_math.py` | `D:\re\out\v688_math_out.txt` | XML バイト offset、rect 算術（`466`・`533`）の検算 |

- XML: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（L149-206 = `race_window`＋`race_scroll_bar`）／`tools/BSAFileExtractor/extracted/menus/prefabs/vertical_scroll.xml`（L1-160 全部、マーカーは L108-159）。
- 既存裁定との整合: `race_sex_panel.cpp:650-660`（バー rect `x=parent.w-20, y=25, w=20, h=parent.h-50`）、`tmp/re/v662_toggle_slider_label_rect.md`（trait `user2=0xFB0`）、`docs/chargen_ui_spec.md` §4（束縛スロット 20/21）・§9.3。
- 作成: 2026-12-04、サブエージェント（read-only、`tmp/re/` と `STATE.md` 以外は不変更）。
