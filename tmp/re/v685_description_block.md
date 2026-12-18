id: v685
title: v685 裁定書 — 説明文ブロック（template 104）の描画定義（#218）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。知り方は各結論の散文に付す（判定列には使わない）。
status: confirmed
kind: 裁定
targets: 0xA6D330, 0xfaa, 0xFCB, 0x585410, 0x5C4800, 0xFB4, 0xFD4, 0xfa8, 0x5CA60B, 0xA36430, 0xFD0, 0x5C4630
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B、image base `0x400000`）`[命令]`"}
  - {target: 005c4800, status: hypothesis, text: "| `D:\\re\\v685_probe2.py` | `D:\\re\\out\\v685_02.txt` | 説明文生成 `FUN_005c4800`・toggle 生成 `FUN_005c4630`・`0xA6D330` xref |"}
  - {target: 0x585410, status: hypothesis, text: "| `D:\\re\\v685_probe3.py` | `D:\\re\\out\\v685_03.txt` | テンプレート実体化 `0x585410`（途中で例外、成果不要） |"}
  - {target: 0x14, status: hypothesis, text: "- 先行裁定: `tmp/re/v667_wrap_break_rule.md`（折返し境界 = `params+8` = 生 wrapwidth、race_name は 425）・`tmp/re/v679_wrap_rules.md`（分割規則／行数上限 = `params+0x14` = wraplines）・`tmp/re/v677_toggle_value_text.md`（値 = user6、`FUN_005c7ba0` DESC `0x5C8209`）・`tmp/re/v664_label_color_and_scale.md`（text 既定色 `RGB(117,59,33)`）。"}
  - {target: 005ca010, status: hypothesis, text: "- builder `FUN_005ca010`（RaceSexMenu）の Race 頁領域は 3 item を生成する（`v685_01.txt` 0x5ca580..）:"}
  - {target: 0x5CA5C9, status: hypothesis, text: "| `0x5CA5C9 call 0x5C4630` | toggle 生成器 | `[0xB38FA8]`(sGender) | 210 Gender |"}
  - {target: 0x5CA5EB, status: hypothesis, text: "| `0x5CA5EB call 0x5C4630` | toggle 生成器 | `[0xB38F78]`(sRace) | 211 Race |"}
  - {target: 0x5CA60B, status: hypothesis, text: "| `0x5CA60B call 0x5C4800` | **text 生成器** | `[0xB38FB0]`(sRaceDescription) | **212 説明文** |"}
  - {target: 0x5C4800, status: hypothesis, text: "- `callers_of(0x5C4800) = ['0x5ca60b']`（`v685_02.txt` 末尾）＝ **説明文は Race 頁で 1 回だけ生成**される。他頁に同型なし。"}
  - {target: 005c4800, status: hypothesis, text: "`v685_02.txt`（`FUN_005c4800` = `0x5C4800..0x5C490F`、`ret 0xC`）:"}
  - {target: 005c483f, status: hypothesis, text: "005c483f  push  0xa6d330            ; ★ \"race_template_text\"（template 104 の名前）"}
  - {target: 005c4844, status: hypothesis, text: "005c4844  push  eax                 ; (親 = Race pane)"}
  - {target: 005c484d, status: hypothesis, text: "005c484d  call  0x585410            ; ★ テンプレート名から tile を実体化"}
  - {target: 005c48aa, status: hypothesis, text: "005c48aa  push  0xfa8               ; id（trait 0xFA8=\"id\"）"}
  - {target: 005c48d6, status: hypothesis, text: "005c48d6  push  0xfaa               ; listindex（trait 0xFAA=\"listindex\"）"}
  - {target: 005c48e1, status: hypothesis, text: "005c48e1  mov   dword ptr [edi+ebp*4+0x94], esi   ; id→tile 表へ格納"}
  - {target: 0xA6D330, status: hypothesis, text: "- `push 0xA6D330` は `\"race_template_text\"`（`v685_01.txt` の文字列走査、EXE 内で 1 件）。"}
  - {target: 0xA6D330, status: hypothesis, text: "- `0xA6D330` の xref は **`0x5C4840` の 1 件のみ**（`v685_02.txt`）。他 4 テンプレートも同型（pane `0xA6D2DC`@`0x5C4371` / button `0xA6D2F4`@`0x5C44B9` / toggle `0xA6D318`@`0x5C4672` / slider `0xA6D3D0`@`0x5C9437`）→ `0x585410` はテンプレート名実体化。"}
  - {target: 0xFA8, status: hypothesis, text: "- 生成器が tile に書く trait は **id(`0xFA8`) と listindex(`0xFAA`) のみ**。**width(`0xFCB`) も wrapwidth(`0xFD4`) も書かない**。→ 幅・折返し幅は XML テンプレート由来のみ。"}
  - {target: 0xFCB, status: hypothesis, text: "- 説明文の `<wrapwidth>` は **`<copy src=\"parent()\" trait=\"width\"/>`**（親の width trait = `0xFCB` を動的にコピー）。**定数ではない**。"}
  - {target: 005c4800, status: hypothesis, text: "- 説明文 item は Race pane の list 子（生成器 `FUN_005c4800` は親の `0xFD0`=childcount を読んで listindex を出す: `0x5C48B8 push 0xFD0; call 0x588bd0` → `0x5C48D6 push 0xFAA`）。→ item の `parent()` = pane。"}
  - {target: 0xFD6, status: hypothesis, text: "- template 104 に **`<wraplines>` が無い** → trait `0xFD6`(wraplines) 未設定 → 折返し本体 `FUN_00575b40` の `params+0x14` = 0 → `0x575B8C` の clamp で `0x7fffffff` → **行数上限なし（実質無制限）**（v679 追補 v679-2 §B）。"}
  - {target: 0xFB4, status: hypothesis, text: "- `<string> <copy src=\"me()\" trait=\"user6\"/> </string>`、既定 `<user6> Text </user6>`。**user6（`0xFB4`）**で、ラベルの user2（`0xFB0`）ではない。"}
  - {target: 0x5C8209, status: hypothesis, text: "- `0x5C8209 push 0xFB4`（DESC 取得成功時、`0x5C81E5 push 0x43534544`=\"DESC\" の後）"}
  - {target: 0x5C823F, status: hypothesis, text: "- `0x5C823F push 0xFB4` ＋ `0x5C823A push 0xA36430`（DESC 不在時のフォールバック。`0xA36430` = `\" \"` 1 文字）"}
  - {target: 0xB38FB0, status: hypothesis, text: "- 書込先 tile = `[0xB38FB0]`(sRaceDescription)。"}
  - {target: 0xFD4, status: hypothesis, text: "| 説明文 wrapwidth の出所 | **trait `0xFD4`(wrapwidth) に `parent().width`(`0xFCB`=width) を動的コピー**。定数ではない（生成器は width/wrapwidth を書かない） | [確定(XML)]／[確定(命令)] |"}
  - {target: 0x14, status: hypothesis, text: "| 行数上限 | **無し**（`<wraplines>` 不在 → `params+0x14`=0 → `0x7fffffff`） | [確定(XML)]／[確定(命令)] |"}
  - {target: 0xFB4, status: hypothesis, text: "| 説明文のスロット | **user6（`0xFB4`）**。user2 ではない | [確定(XML)]／[確定(命令)] |"}
  - {target: 005c4800, status: hypothesis, text: "- **B. 生成器が幅を書かないことの確認**: `FUN_005c4800` 内の trait 書込みは `0xFA8`(id)・`0xFAA`(listindex) の 2 件のみ（`v685_02.txt`）。`0xFCB`(width)・`0xFD4`(wrapwidth) の push は無い。→ 説明文の幅が「定数コード値」である余地はなく、`parent().width` コピーが唯一の供給源 `[確定(命令)]`。"}
  - {target: 0x5C823F, status: hypothesis, text: "- **C. 説明文が空の race の描画**: DESC サブレコード不在でも `0x5C823F` が `0x5C823A push 0xA36430`（= **`\" \"` 1 文字**、`v685_01.txt`/実読）を user6 へ書く。→ 文字列は空にならず、行は常に描画される（v677 §5 の追認。空 `0xA2F7EC` は他要素の FULL=null 用で、DESC フォールバックは `\" \"`）`[確定(命令)]`。"}
  - {target: 0x5C4800, status: hypothesis, text: "- **D. template 104 の使用範囲**: `callers_of(0x5C4800) = ['0x5ca60b']` の 1 件のみ、`race_template_text`(0xA6D330) の xref も `0x5C4840` の 1 件のみ。→ 説明文は Race 頁で 1 幅のみ（他頁で別幅にならない）`[確定(命令)]`。"}
  - {target: 0xFD0, status: hypothesis, text: "- **U-1. `parent()` の実行時同一性**: 生成器が親の `0xFD0`(childcount) を読むことと、spec §9.1 の「item width = parent().width = pane 幅」から parent = pane と推定した。pane か race_window かの厳密な区別は静的には閉じないが、Race 頁では両者 500 で値は不変 `[部分確定]`。"}
  - {target: 0x5CA580, status: hypothesis, text: "- 2026-12-04: R8（採番 v685）。`#218`。capstone 5.0.7 で builder Race 頁（`0x5CA580..`）と説明文生成器 `FUN_005c4800` を逆アセンブルし、テンプレート名 `race_template_text`(0xA6D330)→`0x585410` 実体化を追跡（`v685_probe1/2`）。属性レジストリ `FUN_0058A1C0` から `0xFAA=listindex` / `0xFCB=width` / `0xFCA=height` / `0xFD4=wrapwidth` / `0xFD6=wraplines` を確認（`v685_probe4b`）。XML template 104（L685-702）と `race_name`（L48-65）、`race_window` 幅 500（L150）、pane 幅閉形式（L254-262）から、説明文 wrapwidth = `parent().width` = 500、race_name = 425 を確定。両者は別で `#218` は 2 幅。`%TEMP%` 不使用、既存ファイルは上書きせず新規作成。"}
値表: claims.tsv#38053-38086, targets.tsv

# v685 裁定書 — 説明文ブロック（template 104）の描画定義（#218）

- 対象チケット: **`#218`**（MenuTextComponent の折り返し実装。race 説明文が右端で切れる）。
- 依頼: 説明文の wrapwidth が `race_name` の **425** と同じか別か。同じでないなら `#218` は 2 つの幅を持つ。
- 対象:
  - XML 正典: `D:\re\race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — 正典一致）`[XML]`
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B、image base `0x400000`）`[命令]`
- 取得手段: **capstone 5.0.7**（WSL の `python3` に capstone 5.0.7 が導入済。`uv.exe`（旧手順）は本セッションで不在のため、`/mnt/d/re/v307_common.py` の `EXE_PATH`/`HEADS_PATH` を `/mnt/...` へ差し替えて実行）。PE 逆アセンブル＋即値走査。**Ghidra MCP 不使用**。
- probe / 出力（すべて EXIT=0、`%TEMP%` 不使用、`D:\re\` 配下）:

| probe | 出力 | 内容 |
|---|---|---|
| `D:\re\v685_probe1.py` | `D:\re\out\v685_01.txt` | builder Race 頁領域・`FUN_005c7ba0` desc 領域・テンプレート名の文字列走査 |
| `D:\re\v685_probe2.py` | `D:\re\out\v685_02.txt` | 説明文生成 `FUN_005c4800`・toggle 生成 `FUN_005c4630`・`0xA6D330` xref |
| `D:\re\v685_probe3.py` | `D:\re\out\v685_03.txt` | テンプレート実体化 `0x585410`（途中で例外、成果不要） |
| `D:\re\v685_probe4.py`/`4b.py` | `D:\re\out\v685_04.txt` | 属性レジストリ `FUN_0058A1C0` の (id, 名前) 対（216 件） |

- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。知り方は各結論の散文に付す（判定列には使わない）。
- 先行裁定: `tmp/re/v667_wrap_break_rule.md`（折返し境界 = `params+8` = 生 wrapwidth、race_name は 425）・`tmp/re/v679_wrap_rules.md`（分割規則／行数上限 = `params+0x14` = wraplines）・`tmp/re/v677_toggle_value_text.md`（値 = user6、`FUN_005c7ba0` DESC `0x5C8209`）・`tmp/re/v664_label_color_and_scale.md`（text 既定色 `RGB(117,59,33)`）。

---

## 事実

### 0. 説明文 tile の生成チェーン `[確定(命令)]`

- builder `FUN_005ca010`（RaceSexMenu）の Race 頁領域は 3 item を生成する（`v685_01.txt` 0x5ca580..）:

| サイト | 呼出先 | 要素名グローバル | 生成される item |
|---|---|---|---|
| `0x5CA5C9 call 0x5C4630` | toggle 生成器 | `[0xB38FA8]`(sGender) | 210 Gender |
| `0x5CA5EB call 0x5C4630` | toggle 生成器 | `[0xB38F78]`(sRace) | 211 Race |
| `0x5CA60B call 0x5C4800` | **text 生成器** | `[0xB38FB0]`(sRaceDescription) | **212 説明文** |

- 説明文だけが **`FUN_005c4800`**（text 生成器）で作られる。toggle 生成器 `FUN_005c4630` とは別関数。
- `callers_of(0x5C4800) = ['0x5ca60b']`（`v685_02.txt` 末尾）＝ **説明文は Race 頁で 1 回だけ生成**される。他頁に同型なし。

### 1. 生成器 `FUN_005c4800` がテンプレート 104 を実体化する `[確定(命令)]`

`v685_02.txt`（`FUN_005c4800` = `0x5C4800..0x5C490F`、`ret 0xC`）:

```text
005c483f  push  0xa6d330            ; ★ "race_template_text"（template 104 の名前）
005c4844  push  eax                 ; (親 = Race pane)
005c484d  call  0x585410            ; ★ テンプレート名から tile を実体化
005c48aa  push  0xfa8               ; id（trait 0xFA8="id"）
005c48d6  push  0xfaa               ; listindex（trait 0xFAA="listindex"）
005c48e1  mov   dword ptr [edi+ebp*4+0x94], esi   ; id→tile 表へ格納
```

- `push 0xA6D330` は `"race_template_text"`（`v685_01.txt` の文字列走査、EXE 内で 1 件）。
- `0xA6D330` の xref は **`0x5C4840` の 1 件のみ**（`v685_02.txt`）。他 4 テンプレートも同型（pane `0xA6D2DC`@`0x5C4371` / button `0xA6D2F4`@`0x5C44B9` / toggle `0xA6D318`@`0x5C4672` / slider `0xA6D3D0`@`0x5C9437`）→ `0x585410` はテンプレート名実体化。
- 生成器が tile に書く trait は **id(`0xFA8`) と listindex(`0xFAA`) のみ**。**width(`0xFCB`) も wrapwidth(`0xFD4`) も書かない**。→ 幅・折返し幅は XML テンプレート由来のみ。

### 2. XML template 104（`race_sex_menu.xml` L685-702）`[確定(XML)]`

```xml
<template name="race_template_text">
    <text name="race_template_text">
        <id> 104 </id>
        <string> <copy src="me()" trait="user6"/> </string>
        <font> 1 </font>
        <wrapwidth> <copy src="parent()" trait="width"/> </wrapwidth>
        <x> 0 </x>
        <y>
            <copy src="me()" trait="listindex"/>
            <mul> 93 </mul>
            <add> 20 </add>
        </y>
        <depth> 2 </depth>
        <listindex> 0 </listindex>
        <user6> Text </user6>
        <clips> &true; </clips>
    </text>
</template>
```

対照（race_name、L48-65）:

```xml
<text name="race_name">
    <id> 10 </id>
    ...
    <wrapwidth> 425 </wrapwidth>
    <wraplines>1</wraplines>
    ...
</text>
```

- 説明文の `<wrapwidth>` は **`<copy src="parent()" trait="width"/>`**（親の width trait = `0xFCB` を動的にコピー）。**定数ではない**。
- `race_name` の `<wrapwidth>` は **リテラル `425`**。両者は出所が異なる。

### 3. `parent()` の解決と値 `[確定(命令)]`／`[部分確定]`

- 説明文 item は Race pane の list 子（生成器 `FUN_005c4800` は親の `0xFD0`=childcount を読んで listindex を出す: `0x5C48B8 push 0xFD0; call 0x588bd0` → `0x5C48D6 push 0xFAA`）。→ item の `parent()` = pane。
- pane 幅の閉形式（`race_sex_menu.xml` L254-262 / spec §9.2 / `race_sex_panel.cpp:527 paneWidth`）:
  `pane.width = parent().width − (childcount > 6 ? 40 : 0)`。
- Race pane の子は 3（210/211/212）。→ `childcount = 3 ≤ 6` → pane 幅 = `parent().width`（= race_window 幅）。
- `race_window` の `<width> 500 </width>`（`race_sex_menu.xml` L150）。→ **pane 幅 = 500**。
- → **説明文の `<wrapwidth>` = `parent().width` = 500（キャンバス px）**。
  - 注: parent が pane でも race_window でも、Race 頁では両方 500 なので値は 500 で一意。pane か window かの厳密な同一性は [部分確定]（値には影響しない）。

### 4. rect / ジオメトリ / font / depth / clips `[確定(XML)]`

| 項目 | 値 | 備考 |
|---|---|---|
| `<rect>` | **無し** | template 104 は `<text>` が根（100/101/102/103 は `<rect>` 根） |
| `<width>`/`<height>` | **無し** | text は計測で自動サイズ（幅は wrapwidth で決まる） |
| `<x>` | `0` | |
| `<y>` | `listindex*93 + 20` | 他テンプレは `listindex*93`（+20 オフセットが説明文だけ） |
| `<depth>` | `2` | |
| `<font>` | `1` | = Kingthings_Regular（本文系）。ラベルは `<font>3`=Tahoma_Bold_Small |
| `<clips>` | `&true;` | |

### 5. 行数上限 / スクロール `[確定(XML)]`／`[確定(命令)]`

- template 104 に **`<wraplines>` が無い** → trait `0xFD6`(wraplines) 未設定 → 折返し本体 `FUN_00575b40` の `params+0x14` = 0 → `0x575B8C` の clamp で `0x7fffffff` → **行数上限なし（実質無制限）**（v679 追補 v679-2 §B）。
- `<xscroll>` は **無い**。text 自体に独立スクロールは無い（行は pane の `y = −race_scroll_bar.user7*93` で pane ごと動く）。
- `<clips>&true;`（text）＋ pane `<clips>` ＋ race_window `<clipwindow>`。

### 6. 非アクティブ時の alpha `[確定(XML)]`

- template 104 に **`<alpha>` が無い**。他テンプレのように `user13`/`_mouseover_any` で alpha を変える子も無い。
- → 説明文の alpha は**既定 255（不透明）で状態依存なし**（menu root のフェード `<alpha>0`＋`<explorefade>` は別）。
- 対照: template 102/103 の子 `image` は `<alpha>` を `user13`（有効 128/無効 0）や `_mouseover_any`（0/255）で動かす（v664 追補）。text 104 にはこの機構が無い。

### 7. 説明文のスロット = user6（user2 ではない）`[確定(XML)]`／`[確定(命令)]`

- `<string> <copy src="me()" trait="user6"/> </string>`、既定 `<user6> Text </user6>`。**user6（`0xFB4`）**で、ラベルの user2（`0xFB0`）ではない。
- 値の供給（v677 追認）: `FUN_005c7ba0`
  - `0x5C8209 push 0xFB4`（DESC 取得成功時、`0x5C81E5 push 0x43534544`="DESC" の後）
  - `0x5C823F push 0xFB4` ＋ `0x5C823A push 0xA36430`（DESC 不在時のフォールバック。`0xA36430` = `" "` 1 文字）
  - 書込先 tile = `[0xB38FB0]`(sRaceDescription)。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| 説明文 wrapwidth の出所 | **trait `0xFD4`(wrapwidth) に `parent().width`(`0xFCB`=width) を動的コピー**。定数ではない（生成器は width/wrapwidth を書かない） | [確定(XML)]／[確定(命令)] |
| 説明文 wrapwidth の値 | **500**（parent = pane/race_window。Race 頁は 3 item で pane 幅 = race_window 幅 = 500） | [確定(XML)] |
| race_name の wrapwidth | **425**（リテラル） | [確定(XML)] |
| 425 と同じか | **別**（425 は定数、説明文は `parent().width`=500）→ **`#218` は 2 つの幅を持つ** | [確定(XML)] |
| rect | **無し**（`<text>` が根。width/height は自動） | [確定(XML)] |
| font | **1** = Kingthings_Regular（ラベルは 3=Tahoma_Bold_Small） | [確定(XML)] |
| 行数上限 | **無し**（`<wraplines>` 不在 → `params+0x14`=0 → `0x7fffffff`） | [確定(XML)]／[確定(命令)] |
| スクロール | **独立スクロール無し**（`<xscroll>` 不在。行は pane ごと動く） | [確定(XML)] |
| 非アクティブ時の alpha | **既定 255 のまま。状態依存なし**（`<alpha>` 不在） | [確定(XML)] |
| 説明文のスロット | **user6（`0xFB4`）**。user2 ではない | [確定(XML)]／[確定(命令)] |

- `#218` 明記: 説明文は `race_name` の 425 とは**別の幅**（pane 幅 500）で折り返す。実装は (a) race_name = 425 固定、(b) 説明文 = pane 幅（Race 頁 500）の 2 経路を持つ。折返し規則自体（語分割→`~`→文字分割、境界排他、行送り）は v667/v679 のまま共通。

---

## 陰性対照

- **A. 数値比較（425 vs 500）**: `race_sex_menu.xml` L53 は `425`（定数）、L690 は `parent().width`。Race 頁の pane 幅 500（`race_window` L150 = 500、3 item ≤ 6 でガター 0）→ 説明文 500。**425 ≠ 500**。→ 「説明文 = race_name と同じ 425」仮説は成立しない `[確定(XML)]`。
- **B. 生成器が幅を書かないことの確認**: `FUN_005c4800` 内の trait 書込みは `0xFA8`(id)・`0xFAA`(listindex) の 2 件のみ（`v685_02.txt`）。`0xFCB`(width)・`0xFD4`(wrapwidth) の push は無い。→ 説明文の幅が「定数コード値」である余地はなく、`parent().width` コピーが唯一の供給源 `[確定(命令)]`。
- **C. 説明文が空の race の描画**: DESC サブレコード不在でも `0x5C823F` が `0x5C823A push 0xA36430`（= **`" "` 1 文字**、`v685_01.txt`/実読）を user6 へ書く。→ 文字列は空にならず、行は常に描画される（v677 §5 の追認。空 `0xA2F7EC` は他要素の FULL=null 用で、DESC フォールバックは `" "`）`[確定(命令)]`。
- **D. template 104 の使用範囲**: `callers_of(0x5C4800) = ['0x5ca60b']` の 1 件のみ、`race_template_text`(0xA6D330) の xref も `0x5C4840` の 1 件のみ。→ 説明文は Race 頁で 1 幅のみ（他頁で別幅にならない）`[確定(命令)]`。

---

## 未確定

- **U-1. `parent()` の実行時同一性**: 生成器が親の `0xFD0`(childcount) を読むことと、spec §9.1 の「item width = parent().width = pane 幅」から parent = pane と推定した。pane か race_window かの厳密な区別は静的には閉じないが、Race 頁では両者 500 で値は不変 `[部分確定]`。
- **U-2. 実行時の 500 の実測**: wrapwidth = 500 は XML 閉形式からの導出で、原作 EXE 実行中の tile trait を観測してはいない `[部分確定]`。
- **U-3. 93 行ピッチでの複数行の扱い**: 説明文が wrap で複数行になると、行の高さ 93 を超えて下へ描画される。`<clips>`（text/pane）＋ `<clipwindow>`（race_window）がどこで切るかは本裁定の範囲外 `[未確定]`。
- **U-4. port 現状の差分**: port は `menu_ui_builder.cpp:127` が `wrap_width = traitNumber(...,"wrapwidth",0)` を読むが、説明文の `<wrapwidth>` は動的コピーなので **0 になる**。`MenuTextComponent` の折返し自体も未実装（`menu_text_component.h:47-49`）。`#218` の実装で、説明文は pane 幅（Race 頁 500）を別途与える必要がある `[確定(code)]`（読みのみ）。

---

## 来歴

- 2026-12-04: R8（採番 v685）。`#218`。capstone 5.0.7 で builder Race 頁（`0x5CA580..`）と説明文生成器 `FUN_005c4800` を逆アセンブルし、テンプレート名 `race_template_text`(0xA6D330)→`0x585410` 実体化を追跡（`v685_probe1/2`）。属性レジストリ `FUN_0058A1C0` から `0xFAA=listindex` / `0xFCB=width` / `0xFCA=height` / `0xFD4=wrapwidth` / `0xFD6=wraplines` を確認（`v685_probe4b`）。XML template 104（L685-702）と `race_name`（L48-65）、`race_window` 幅 500（L150）、pane 幅閉形式（L254-262）から、説明文 wrapwidth = `parent().width` = 500、race_name = 425 を確定。両者は別で `#218` は 2 幅。`%TEMP%` 不使用、既存ファイルは上書きせず新規作成。
