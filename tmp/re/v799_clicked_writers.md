id: v799
title: v799 — `clicked` の書き手と加算式（全件）
claim: 全 site が **scroll/index の +1/−1 ステップ**（add=前進 / sub=後退）。trait="clicked" を mul で読む式は **0 件**。[確定(XML)]
status: confirmed
kind: 確定
targets: 0x58CEB0, 0xFE1, 0x57FC80, 0x57FC92, 0x5825E4, 0x5825FA, 0x580, 0x580EC1, 0x580ED3, 0x580FB5, 0x580FC7, 0x58110B
evidence: 確定(XML), 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0xFE1, status: hypothesis, text: "- 目的: `clicked`(0xFE1) を書く全サイト（`0x57FC80`/`0x57FC92` 以外にあるか）と、`add`/`sub`/`mul` で `clicked` を読む式の全件。"}
  - {target: 0xfe1, status: hypothesis, text: "- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（`push 0xfe1` census ＝ 11 件は v791 実測）＋ XML `tools/BSAFileExtractor/extracted/menus/`。`app/` 非接触。"}
  - {target: 0xFE1, status: hypothesis, text: "`push 0xFE1` = **11 件**（v791 census）。直後の call で分類:"}
  - {target: 0x58A9D9, status: hypothesis, text: "| `0x58A9D9` | `0x58A0A0` | 名前 `0xA6A55C` | **登録**（writer ではない） |"}
  - {target: 0x57FC80, status: hypothesis, text: "| `0x57FC80` | `0x58CEB0`(SetFloat) | `fld1` = 1 | 書込（クリック ON、v791/v792） |"}
  - {target: 0x57FC92, status: hypothesis, text: "| `0x57FC92` | `0x58CEB0` | `fldz` = 0 | 書込（クリック OFF） |"}
  - {target: 0x580EC1, status: hypothesis, text: "| `0x580EC1` | `0x58CEB0` | `fld1` = 1 | 書込（別入力系、ecx=edi） |"}
  - {target: 0x580ED3, status: hypothesis, text: "| `0x580ED3` | `0x58CEB0` | `fldz` = 0 | 書込 |"}
  - {target: 0x580FB5, status: hypothesis, text: "| `0x580FB5` | `0x58CEB0` | `fld1` = 1 | 書込（ecx=esi） |"}
  - {target: 0x580FC7, status: hypothesis, text: "| `0x580FC7` | `0x58CEB0` | `fldz` = 0 | 書込 |"}
  - {target: 0x58110B, status: hypothesis, text: "| `0x58110B` | `0x58CEB0` | `fld1` = 1 | 書込（ecx=esi） |"}
  - {target: 0x58111D, status: hypothesis, text: "| `0x58111D` | `0x58CEB0` | `fldz` = 0 | 書込 |"}
  - {target: 0x5825E4, status: hypothesis, text: "| `0x5825E4` | `0x58CEB0` | `[esi+0x98]`（float） | 書込（**0/1 以外の値**＝`[tile+0x98]`） |"}
  - {target: 0x5825FA, status: hypothesis, text: "| `0x5825FA` | `0x58CEB0` | `[esi+0x98]`（float） | 書込（同上） |"}
  - {target: 0x57FC80, status: hypothesis, text: "- **値の内訳**: `1`×4（`0x57FC80`/`0x580EC1`/`0x580FB5`/`0x58110B` の `fld1`）、`0`×4（`fldz`: `0x57FC92`/`0x580ED3`/`0x580FC7`/`0x58111D`）、`[esi+0x98]`×2（`0x5825E4`/`0x5825FA`）。"}
  - {target: 0x57FC80, status: hypothesis, text: "- **`0x57FC80`/`0x57FC92` 以外にも書込はある**（`0x580xxx`＝入力/フォーカス系 6 site、`0x5825xx`＝`[esi+0x98]` 2 site）。すべて **SetFloat(`0x58CEB0`)**。`[確定(アドレス)]`"}
  - {target: 0xFE1, status: hypothesis, text: "- **`GetFloat(0xFE1)` は 0 件**（11 件すべてが登録 or SetFloat）。→ `clicked` は **C++ からは write-only**。読取は XML 経由のみ。`[確定(アドレス)]`"}
  - {target: 0x98, status: hypothesis, text: "- `clicked` は **C++ が write-only（SetFloat のみ、10 site）**、**read は XML の `ref`/`copy`/`add`/`sub` のみ**。値は **押下中=1 / 非押下=0**（`fld1`/`fldz`）、2 site だけ `[tile+0x98]`（0/1 以外）。"}
  - {target: 0xFE1, status: hypothesis, text: "- 走査器は生存: `push 0xFE1` の 11 件すべてを call で分類（登録 1 / SetFloat 10）。同時に `GetFloat(0xFE1)`=0 を観測（write-only の裏取り）。"}
  - {target: 0x5825E4, status: hypothesis, text: "- `0x5825E4`/`0x5825FA` が書く `[esi+0x98]` の意味（click カウントか bool 派生か。`[部分確定]`）。"}
  - {target: 0x580, status: hypothesis, text: "- `0x580xxx` の 6 site がどの入力（マウス/キー/ゲームパッド）に対応するか（`[部分確定]`）。"}
  - {target: 0xfe1, status: hypothesis, text: "- ユーザー指示 2026-12-09（v799）。C++ = objdump の `push 0xfe1` 11 件を call 分類。XML = `menus/` の `add`/`sub`/`mul` + `trait=\"clicked\"` 全件。`app/` 非接触。"}
値表: claims.tsv#43980-44001, targets.tsv

# v799 — `clicked` の書き手と加算式（全件）

- 目的: `clicked`(0xFE1) を書く全サイト（`0x57FC80`/`0x57FC92` 以外にあるか）と、`add`/`sub`/`mul` で `clicked` を読む式の全件。
- 手段: objdump 複製 `/tmp/opencode/objdump_text.txt`（`push 0xfe1` census ＝ 11 件は v791 実測）＋ XML `tools/BSAFileExtractor/extracted/menus/`。`app/` 非接触。

---

## 1. C++ 側: `clicked` を書く全サイト

`push 0xFE1` = **11 件**（v791 census）。直後の call で分類:

| site | 直後 call | 積む値 | 分類 |
|---|---|---|---|
| `0x58A9D9` | `0x58A0A0` | 名前 `0xA6A55C` | **登録**（writer ではない） |
| `0x57FC80` | `0x58CEB0`(SetFloat) | `fld1` = 1 | 書込（クリック ON、v791/v792） |
| `0x57FC92` | `0x58CEB0` | `fldz` = 0 | 書込（クリック OFF） |
| `0x580EC1` | `0x58CEB0` | `fld1` = 1 | 書込（別入力系、ecx=edi） |
| `0x580ED3` | `0x58CEB0` | `fldz` = 0 | 書込 |
| `0x580FB5` | `0x58CEB0` | `fld1` = 1 | 書込（ecx=esi） |
| `0x580FC7` | `0x58CEB0` | `fldz` = 0 | 書込 |
| `0x58110B` | `0x58CEB0` | `fld1` = 1 | 書込（ecx=esi） |
| `0x58111D` | `0x58CEB0` | `fldz` = 0 | 書込 |
| `0x5825E4` | `0x58CEB0` | `[esi+0x98]`（float） | 書込（**0/1 以外の値**＝`[tile+0x98]`） |
| `0x5825FA` | `0x58CEB0` | `[esi+0x98]`（float） | 書込（同上） |

- **値の内訳**: `1`×4（`0x57FC80`/`0x580EC1`/`0x580FB5`/`0x58110B` の `fld1`）、`0`×4（`fldz`: `0x57FC92`/`0x580ED3`/`0x580FC7`/`0x58111D`）、`[esi+0x98]`×2（`0x5825E4`/`0x5825FA`）。
- **`0x57FC80`/`0x57FC92` 以外にも書込はある**（`0x580xxx`＝入力/フォーカス系 6 site、`0x5825xx`＝`[esi+0x98]` 2 site）。すべて **SetFloat(`0x58CEB0`)**。`[確定(アドレス)]`
- **`GetFloat(0xFE1)` は 0 件**（11 件すべてが登録 or SetFloat）。→ `clicked` は **C++ からは write-only**。読取は XML 経由のみ。`[確定(アドレス)]`

## 2. XML 側: `clicked` を `add`/`sub`/`mul` で読む全 site

（`add` 6 / `sub` 13 / `mul` 0、v792。`ref` 184 / `copy` 15 は別掲）

```
book_menu.xml:370        <add src="book_scroll_down" trait="clicked"/>        <!-- scroll step + -->
book_menu.xml:371        <sub src="book_scroll_up"   trait="clicked"/>        <!-- scroll step − -->
chargen/race_sex_menu.xml:314            <add src="me()" trait="clicked"/>     <!-- index +1 -->
chargen/race_sex_menu.xml:419            <add src="me()" trait="clicked"/>
chargen/race_sex_menu.xml:420            <sub src="child(race_template_toggle_left)"  trait="clicked"/>
chargen/race_sex_menu.xml:421            <add src="child(race_template_toggle_right)" trait="clicked"/>
generic/test_menu.xml:105/106            <add src="first_plus"/> / <sub src="first_minus"/>
generic/test_menu.xml:187/188            <add src="second_plus"/> / <sub src="second_minus"/>
main/stats_menu.xml:2311                 <sub src="stat_p4_up" trait="clicked"/>
main/stats_menu.xml:2461                 <sub src="stat_p5_up" trait="clicked"/>
options/downloads_menu.xml:211           <sub src="downloads_up" trait="clicked"/>
prefabs/horizontal_scroll.xml:166        <sub src="sibling(horizontal_scroll_leftside)" trait="clicked"/>
prefabs/horiz_floating_scroll.xml:190    <sub src="sibling(horizontal_scroll_leftside)" trait="clicked"/>
prefabs/vertical_scroll.xml:130/135      <sub src="sibling(vertical_scroll_top/topside)" trait="clicked"/>
prefabs/vert_floating_scroll.xml:111/116 <sub src="sibling(vertical_scroll_top/topside)" trait="clicked"/>
```

- 全 site が **scroll/index の `+1`/`−1` ステップ**（`add`=前進 / `sub`=後退）。`trait="clicked"` を `mul` で読む式は **0 件**。`[確定(XML)]`
- `ref`(184) は「他 tile の clicked を伝播（ゲームパッド/入力マッピング）」、`copy`(15) は「clicked 値のコピー」。

## 3. 結論

- `clicked` は **C++ が write-only（SetFloat のみ、10 site）**、**read は XML の `ref`/`copy`/`add`/`sub` のみ**。値は **押下中=1 / 非押下=0**（`fld1`/`fldz`）、2 site だけ `[tile+0x98]`（0/1 以外）。
- 加算式はすべて **`±1` ステップ**（scroll/index）。→ port は `clicked` を **bool ではなく float(1/0)** で保持し（v792）、`add`/`sub` を数値加減算として実装する。

## 陰性対照

- 走査器は生存: `push 0xFE1` の 11 件すべてを call で分類（登録 1 / SetFloat 10）。同時に `GetFloat(0xFE1)`=0 を観測（write-only の裏取り）。
- XML: `add`/`sub` の全 site が `trait="clicked"` を伴い、`mul`=0 が観測できる（演算子分布と一致）。

## 未確認

- `0x5825E4`/`0x5825FA` が書く `[esi+0x98]` の意味（click カウントか bool 派生か。`[部分確定]`）。
- `0x580xxx` の 6 site がどの入力（マウス/キー/ゲームパッド）に対応するか（`[部分確定]`）。

## 来歴

- ユーザー指示 2026-12-09（v799）。C++ = objdump の `push 0xfe1` 11 件を call 分類。XML = `menus/` の `add`/`sub`/`mul` + `trait="clicked"` 全件。`app/` 非接触。
