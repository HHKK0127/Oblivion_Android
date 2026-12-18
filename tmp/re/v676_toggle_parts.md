id: v676
title: v676 裁定書 — chargen toggle/slider のトラック・マーカー・checkbox 正典定義（R8 / #227）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。
status: confirmed
kind: 裁定
targets: 0xFDD, 0x58C4DD, 0x58C998, 0x7D2, 0x7D3, 0x7D8, 0xB3B5D4, 0x7D4, 0xFA7, 0xFA8, 0x58A1C0, 0x58C411
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（7,898,624 B 相当、image base `0x400000`）。"}
  - {target: 005c4630, status: hypothesis, text: "- **builder 側にも無い**: toggle builder `FUN_005c4630`（`0x5C4630`、`v676_2` 出力）は **tile を 1 個だけ生成**して trait を書く（子 tile を生成する loop 無し）。生成直後は `0x585410`（tile ctor）→ `0x58A020`（SetName）→ trait `0xFA8`(id) にグローバル counter `0xB3B5D4`、`0xFAE`(user0)/`0xFB0`(user2)… を格納するのみ。checkbox を作る命令は無い `[確定(命令)]`。"}
  - {target: 0058a1c0, status: hypothesis, text: "trait id（trait/entity registry `FUN_0058a1c0`, `0x58A1C0`）:"}
  - {target: 0xFA7, status: hypothesis, text: "| `alpha` | `0xFA7` | `0x58A951` | `push 0xfa7; push 0xa6a5b4; call 0x58a0a0` |"}
  - {target: 0xFDD, status: hypothesis, text: "| `mouseover` | `0xFDD` | `0x58ABB5` | `push 0xfdd; push 0xa6a448; call 0x58a0a0` |"}
  - {target: 0x7D1, status: hypothesis, text: "| `copy` | `0x7D1` | `0x58A764` | `push 0x7d1; push 0xa6a654` |"}
  - {target: 0x7D2, status: hypothesis, text: "| `add` | `0x7D2` | `0x58A731` | `push 0x7d2; push 0xa6a668` |"}
  - {target: 0x7D3, status: hypothesis, text: "| `sub` | `0x7D3` | `0x58A8DA` | `push 0x7d3; push 0xa6a5e8` |"}
  - {target: 0x7D4, status: hypothesis, text: "| `mul` | `0x7D4` | `0x58A841` | `push 0x7d4; push 0xa6a61c` |"}
  - {target: 0x7D8, status: hypothesis, text: "| `gt` | `0x7D8` | `0x58A7A8` | `push 0x7d8; push 0xa6a640` |"}
  - {target: 0x58C411, status: hypothesis, text: "- **演算子評価器** `[capstone]`: dispatcher `0x58C411 lea eax,[ecx−0x7d2]; 0x58C417 cmp eax,0x19; 0x58C41A ja 0x58C813; 0x58C420 jmp dword [eax*4+0x58C998]`。**ジャンプテーブル = `0x58C998`（26 エントリ）**。"}
  - {target: 0x7d8, status: hypothesis, text: "- `gt`(0x7d8) = idx6 → handler **`0x58C4DD`**: `mov [esp+0x14],2`（既定）→ `fld [ebx]; fld [esp+0x1c]; fcompp; test ah,5; jnp 0x58C500`（条件成立で 2 のまま）→ 不成立で `mov [esp+0x14],1`。"}
  - {target: 0x7d3, status: hypothesis, text: "- `sub`(0x7d3) = idx1 → handler **`0x58C438`**: `fld [ebx]; fsub [esp+0x1c]; fstp [ebx]`（acc = acc−operand）。"}
  - {target: 0x7d2, status: hypothesis, text: "- `add`(0x7d2) = idx0 → `0x58C427`（acc = acc+operand）、`mul`(0x7d4) = idx2 → `0x58C449`。"}
  - {target: 0xFDD, status: hypothesis, text: "- → **`alpha = 255 × _mouseover_any = 255（hover）/ 0（非 hover）`**。`mouseover`(0xFDD) は engine が per-frame に cursor 位置から `SetFloat(tile,0xfdd, 0.0|1.0)`（`call 0x58CEB0`）で設定する（`push 0xfdd` 33 sites、代表 `0x5826F9` は `fld1` で 1.0、多数は `fldz` で 0.0）。`[確定(命令)]`"}
  - {target: 0xB3B5D4, status: hypothesis, text: "- **XML に `<id>` 指定が無い**（`race_template_toggle_value` は id 無し。report `RE_EXE_REPORT.md:4528` の id 列も空）。tile id は builder と共通のグローバル counter `0xB3B5D4` から parse 時に払い出される（builder の `0xFA8` 格納が同 counter、`0x5C4659/0x5C4664`）。実値は静的には決まらない `[未確定]`（V-676-2）。"}
  - {target: 0xFB4, status: hypothesis, text: "- **内容 trait = `user6` = `0xFB4`**（`userN = 0xFAE + N`、`race_template_toggle` の `<user6> Value </user6>` L436）。"}
  - {target: 005c4630, status: hypothesis, text: "- toggle builder `FUN_005c4630`（`0x5C4630`）: `0x5C4659 mov eax,[0xB3B5D4]; add eax,1`（id counter）→ `0x5C46CE..` で `push 0xfa8`(id)／`push 0xfaa`(listindex=`0xFD0`−1.0)／`push 0xfaf`(user1=0)／`push 0xfb0`(user2=label, `call 0x58CED0`)／`push 0xfb1`(user3=−user0)。**子 tile を生成しない**。"}
  - {target: 005c93f0, status: hypothesis, text: "- slider builder `FUN_005c93f0`（`0x5C93F0`）: counter を **2 回**進め（`0x5C9419 add eax,1` → `0x5C9425 add eax,1`。slider は id を 2 消費）、同様に `0xfa8/0xfaa/0xfaf/0xfb0` を書く。**値テキスト tile を作らない**。"}
  - {target: 0x58C4DD, status: hypothesis, text: "| 比較演算子 `gt` の戻り値 | **真=2.0 / 偽=1.0**（`0x58C4DD`：既定 2、条件不成立で 1）。`sub 1` で {1,0} に正規化 | [確定(命令)] |"}
  - {target: 0x58C4DD, status: hypothesis, text: "- **NC-4（比較は 2/1、1/0 ではない）** `[確定(命令)]`: `gt` handler `0x58C4DD` は `mov [esp+0x14],2` を既定にし条件不成立でのみ 1 を書く。もし 1/0 なら `<sub> 1 </sub>` が真で 0 を作り「hover 時に alpha 0」となり、既知の hover ハイライト挙動と矛盾する。2/1 なら真→1。"}
  - {target: 0xB3B5D4, status: hypothesis, text: "- **V-676-2**: 値テキスト `race_template_toggle_value` の tile id 実値。XML に `<id>` が無く、parse 時 counter（`0xB3B5D4`）依存で静的確定不可。"}
  - {target: 0x58C998, status: hypothesis, text: "- **V-676-4**: `0x58C998` テーブルの idx5（`0x58C813`）と idx14 以降（trait 0x7e0..0x7eb）の名前対応。`and`(0x7df)=idx13 までは確定だが、0x7e0.. の登録名は本裁定で未列挙。"}
  - {target: 0x58A1C0, status: hypothesis, text: "| `v676_2.py` | `v676_2_out.txt` | trait registry `0x58A1C0` 線形 dump + toggle/slider builder head |"}
  - {target: 0xFDD, status: hypothesis, text: "| `v676_4.py` | `v676_4_out.txt` | registry 拡張 dump（`mouseover`=0xFDD 登録 `0x58ABB5` を捕捉） |"}
  - {target: 0xfdd, status: hypothesis, text: "| `v676_6.py` | `v676_6_out.txt` | `push 0xfdd`/`0xfa7` 生バイト走査＋ windowed context（SetFloat 0.0/1.0） |"}
  - {target: 0x7d8, status: hypothesis, text: "| `v676_7.py` | `v676_7_out.txt` | 演算子/trait 名テーブル 203 件（`gt`=0x7d8, `sub`=0x7d3, `copy`=0x7d1, `add`=0x7d2, `mul`=0x7d4） |"}
  - {target: 0x58C998, status: hypothesis, text: "| `v676_11.py` | `v676_11_out.txt` | UI 範囲ポインタ連続列 → テーブル `0x58C998`（26 entries）を同定 |"}
  - {target: 0x58C411, status: hypothesis, text: "| `v676_12.py` | `v676_12_out.txt` | dispatcher `0x58C411` + handlers（`gt`=`0x58C4DD`, `sub`=`0x58C438`） |"}
  - {target: 0058a1c0, status: hypothesis, text: "- 主要アドレス: `FUN_0058a1c0`(trait/entity registry, `0x58A1C0`), dispatcher `0x58C411`, table `0x58C998`, `gt` handler `0x58C4DD`, `sub` handler `0x58C438`, `SetFloat` `0x58CEB0`, `SetString` `0x58CED0`, toggle builder `FUN_005c4630`(`0x5C4630`), slider builder `FUN_005c93f0`(`0x5C93F0`), id counter `0xB3B5D4`。"}
  - {target: 0xFA7, status: hypothesis, text: "- データ: `alpha`→`0xFA7`(`0xA6A5B4`), `mouseover`→`0xFDD`(`0xA6A448`), `gt`→`0x7D8`(`0xA6A640`), `sub`→`0x7D3`(`0xA6A5E8`)。"}
値表: claims.tsv#37464-37494, targets.tsv

# v676 裁定書 — chargen toggle/slider のトラック・マーカー・checkbox 正典定義（R8 / #227）

- 対象アーティファクト:
  - XML 正典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、CRLF、705 行 — 正典一致）。
  - XML include: `tools/BSAFileExtractor/extracted/menus/prefabs/horiz_floating_scroll.xml`（7.0K、`race_template_slider_bar` が `<include>` するスライダ本体）。
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（7,898,624 B 相当、image base `0x400000`）。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`）による `.text` 逆アセンブル＋即値／生バイト走査。EXE 根拠は `0xXXXXXX [capstone]`、XML は `[XML]`。Ghidra MCP は不使用。
- probe: `D:\re\v676_1.py`〜`v676_12.py`（出力 `D:\re\v676_<n>_out.txt`）。`%TEMP%` に成果物なし。抽出物は `/mnt/d/re/`。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。
- 依頼: `#227`（toggle/slider のマーカー・値テキスト・トラックを XML 準拠に）。関連: `#229`（checkbox/矢印の DDS 化）、`#234`（alpha 既定・汎用経路の塗り）、`#235`（矢印 DDS）。

---

## 事実

### 0. 結論の骨子

- **toggle template に checkbox は無い**。子は 6 個だけ（label / toggle_left / toggle_value / toggle_right / toggle_marker / toggle_marker_2）。checkbox に相当する要素は XML にも builder にも存在しない `[確定(XML)+確定(命令)]`。
- **bool toggle（Gender 210）の状態表示は値テキスト（`user6`）だけ**。checkbox も状態セルも無い。値テキストは row 中央寄せ・justify center。`[確定(XML)]`。
- **toggle に「トラック」画像は無い**。左右の矢印（`shared_arrow_left/right.dds`, y=35）の間が実質のトラックで、独立したトラック要素はスライダだけにある `[確定(XML)]`。
- **slider のトラック = `race_template_slider_bar`**（= `horiz_floating_scroll.xml` の本体画像 `\Menus\Shared\horizontal_scrollbar_line.dds`, h=16）。`y=45`、左右 inset = 左右矢印幅 50 / 51（`x=50`, `w=parent.width−101`）`[確定(XML)]`。
- **マーカー（ハイライト枠）`race_template_toggle_marker / _marker_2`** は `y=25`, `h=64`、幅 = `parent.width`（toggle）/ `parent.width+10`（slider）。alpha = `255 × parent._mouseover_any`（**hover 時のみ 255**）`[確定(XML)+確定(命令)]`。
- **`_mouseover_any` = 1（hover 中）/ 0（非 hover）**。比較演算子 `gt` は **真=2.0 / 偽=1.0** を返し、XML の `<sub> 1 </sub>` が {2,1}→{1,0} に正規化する。**タッチ端末は hover を持たないため、マーカーは常時 alpha=0 で非表示** `[確定(命令)]`。

### 1. template の子要素列挙 — checkbox 非在の根拠 `[確定(XML)]`

`<template name="race_template_toggle">`（L401）の `<rect name="race_template_toggle">`（L402〜L556、閉じコメント `<!--race_eyes_layout-->`）の子は **6 個**:

| 子要素 | 行 | 種別 | src / string |
|---|---|---|---|
| `race_template_toggle_label` | L464 | text | `parent().user2`、font 3、x=0, y=0, depth 2 |
| `race_template_toggle_left` | L473 | image | `\Menus\Shared\shared_arrow_left.dds`、124×36, x=0, y=35, depth 4 |
| `race_template_toggle_value` | L490 | text | `parent().user6`、justify center、wrap 250, depth 5 |
| `race_template_toggle_right` | L508 | image | `\Menus\Shared\shared_arrow_right.dds`、121×36, x=`parent.width−me.width`, y=35, depth 4 |
| `race_template_toggle_marker` | L529 | image | `Menus\dialog\dialog_selection_full.dds`、w=`parent.width`, 64, x=−10, y=25, depth 1 |
| `race_template_toggle_marker_2` | L541 | image | `dialog\dialog_selection_cut.dds`、104×64, x=`parent.width+15−me.width`, y=25, depth 2 |

- `check` / `checkbox` / `check_off` / `check_on` を XML 全文で検索 → **0 件**（`tools/BSAFileExtractor/extracted/menus/chargen/` 全域で `check` を含むファイル 0 件）。`[XML]`
- 同型の `race_template_slider`（L562〜L679）の子は **4 個**（label L615 / bar L624 / marker L650 / marker_2 L665）。こちらにも checkbox は無い。
- **builder 側にも無い**: toggle builder `FUN_005c4630`（`0x5C4630`、`v676_2` 出力）は **tile を 1 個だけ生成**して trait を書く（子 tile を生成する loop 無し）。生成直後は `0x585410`（tile ctor）→ `0x58A020`（SetName）→ trait `0xFA8`(id) にグローバル counter `0xB3B5D4`、`0xFAE`(user0)/`0xFB0`(user2)… を格納するのみ。checkbox を作る命令は無い `[確定(命令)]`。

### 2. slider トラックの rect・inset・色・テクスチャ src `[確定(XML)]`

`race_template_slider_bar`（L624）は `<include src="horiz_floating_scroll.xml"/>`（L625）で prefab を取り込み、幅・x・y・depth を上書きする。prefab 本体（`prefabs/horiz_floating_scroll.xml` L1-11）:

| 項目 | 値 | 出典 |
|---|---|---|
| テクスチャ src | `\Menus\Shared\horizontal_scrollbar_line.dds` | prefab L7 |
| 高さ | 16 | prefab L8 |
| alpha | `copy 128; onlyif user13; add 127` → **128（無効）/ 255（有効）** | prefab L12-16 |
| `repeathorizontal` | `&true;`（横方向にタイル引き伸ばし） | prefab L5 |
| 既定幅 / x / y | 400 / 0 / 0（race_sex が上書き） | prefab L9-11 |

race_sex_menu 側の上書き（L627-634）:

| 項目 | XML 式 | 実値 |
|---|---|---|
| `x` | `child(horizontal_scroll_left).width` | **50**（左 inset） |
| `width` | `parent().width − child(horizontal_scroll_left).width − child(horizontal_scroll_right).width` | **`parent.width − 101`** |
| `y` | 45 | **45** |
| `depth` | 6 | 6 |

→ **トラック矩形 = x∈[50, parent.width−51]、y∈[45, 61]（h=16）**。左右 inset は prefab 子画像の幅 `horizontal_scroll_left`=50（L117）/ `horizontal_scroll_right`=51（L139）。**色は texture 由来（RGB tint 無し）、alpha は `user13` で 128/255**。

- prefab の他の子（トラックの端点/ノブ）: `horizontal_scroll_left` = `horizontal_scrollbar_parts.dds` cropx 0, 50×37, x=−49, y=−11 / `horizontal_scroll_right` = cropx 128, 51×42, x=`parent.width−1`, y=−11 / `horizontal_scroll_marker`（ノブ）= cropx 64, 39×34, x=`(parent.width−me.width)×比率`, y=−10, depth 6。`[XML]`
- **port との差**: `UISlider::render()`（`app/src/main/cpp/ui/ui_slider.cpp:35-46`）は `trackH = size.y*0.25`、`trackY = abs.y+(size.y−trackH)*0.5` の**縦中央・全幅**。XML は y=45（row 中央 46.5 より 6.5px 下）・左右 inset 50/51。`[確定(命令)]`（`ui_slider.cpp` 実測）+ `[確定(XML)]`。

### 3. toggle の「トラック」は画像ではなく矢印間の空隙 `[確定(XML)]`

- toggle template に `*_bar`/`*_track` 要素は **無い**（§1 の 6 子に含まれない）。左右矢印が row 端に置かれ、その間が実質トラック:
  - 左矢印 `x∈[0,124]`, y∈[35,71]（w=124,h=36,y=35）
  - 右矢印 `x∈[parent.width−121, parent.width]`, y∈[35,71]（w=121）
  - **トラック空隙 = x∈[124, parent.width−121]**
- 矢印 alpha は `copy 128; onlyif parent.user13; add 128` → 128（無効=half）/ 256（有効）`[XML]`（L484-488 / L522-526）。

### 4. マーカー rect と `alpha = parent._mouseover_any` の意味（touch）`[確定(命令)+XML]`

マーカー矩形（toggle / slider）:

| 要素 | src | w | h | x | y | depth | alpha |
|---|---|---|---|---|---|---|---|
| `toggle_marker` | `dialog_selection_full.dds` | `parent.width` | 64 | −10 | 25 | 1 | `255 × parent._mouseover_any` |
| `toggle_marker_2` | `dialog_selection_cut.dds` | 104 | 64 | `parent.width+15−104` | 25 | 2 | `sibling(marker).alpha` |
| `slider_marker` | `dialog_selection_full.dds` | `parent.width+10` | 64 | −10 | 25 | 4 | `255 × parent._mouseover_any` |
| `slider_marker_2` | `dialog_selection_cut.dds` | 104 | 64 | `parent.width+15−104` | 25 | 5 | `sibling(marker).alpha` |

trait id（trait/entity registry `FUN_0058a1c0`, `0x58A1C0`）:

| 名前 | id | 登録 site | 命令 |
|---|---|---|---|
| `alpha` | `0xFA7` | `0x58A951` | `push 0xfa7; push 0xa6a5b4; call 0x58a0a0` |
| `mouseover` | `0xFDD` | `0x58ABB5` | `push 0xfdd; push 0xa6a448; call 0x58a0a0` |
| `copy` | `0x7D1` | `0x58A764` | `push 0x7d1; push 0xa6a654` |
| `add` | `0x7D2` | `0x58A731` | `push 0x7d2; push 0xa6a668` |
| `sub` | `0x7D3` | `0x58A8DA` | `push 0x7d3; push 0xa6a5e8` |
| `mul` | `0x7D4` | `0x58A841` | `push 0x7d4; push 0xa6a61c` |
| `gt` | `0x7D8` | `0x58A7A8` | `push 0x7d8; push 0xa6a640` |

- `_mouseover_any` は XML で定義される **動的 trait**（EXE に文字列 `_mouseover_any` は存在しない＝XML パーサが `_` 前置で動的登録する。v640 §4 と整合）。toggle 側（L438-444）と slider 側（L590-595）:

```
<_mouseover_any>
  <copy src="me()" trait="mouseover"/>
  <add  src="child(...left/bar)" trait="mouseover"/>
  <add  src="child(...right/...)" trait="mouseover"/>
  <gt> 0 </gt>
  <sub> 1 </sub>
</_mouseover_any>
```
- **演算子評価器** `[capstone]`: dispatcher `0x58C411 lea eax,[ecx−0x7d2]; 0x58C417 cmp eax,0x19; 0x58C41A ja 0x58C813; 0x58C420 jmp dword [eax*4+0x58C998]`。**ジャンプテーブル = `0x58C998`（26 エントリ）**。
  - `gt`(0x7d8) = idx6 → handler **`0x58C4DD`**: `mov [esp+0x14],2`（既定）→ `fld [ebx]; fld [esp+0x1c]; fcompp; test ah,5; jnp 0x58C500`（条件成立で 2 のまま）→ 不成立で `mov [esp+0x14],1`。
  - `sub`(0x7d3) = idx1 → handler **`0x58C438`**: `fld [ebx]; fsub [esp+0x1c]; fstp [ebx]`（acc = acc−operand）。
  - `add`(0x7d2) = idx0 → `0x58C427`（acc = acc+operand）、`mul`(0x7d4) = idx2 → `0x58C449`。
- **比較演算子の戻り値は 真=2.0 / 偽=1.0**（`gt`/`eq` handler が共に既定=2・条件不成立=1）。したがって `gt 0`（sum>0 のとき真）→ 2、`sub 1` → **hover 時 1.0 / 非 hover 時 0.0**。
- → **`alpha = 255 × _mouseover_any = 255（hover）/ 0（非 hover）`**。`mouseover`(0xFDD) は engine が per-frame に cursor 位置から `SetFloat(tile,0xfdd, 0.0|1.0)`（`call 0x58CEB0`）で設定する（`push 0xfdd` 33 sites、代表 `0x5826F9` は `fld1` で 1.0、多数は `fldz` で 0.0）。`[確定(命令)]`

**touch での扱い** `[確定(命令)]`:
- Android タッチには cursor/hover が無い。したがって `me.mouseover`/子 mouseover は常に 0 → `_mouseover_any` = 0 → **マーカー alpha = 0（常時非表示）**。
- 原作は PC の cursor hover でハイライト枠を出す設計。port（`app/src/main/cpp/ui/race_sex_panel*`）に hover 概念は無く、`UIButton::setHovered` を owner が明示的に駆動する方式のみ（`ui_button.h:44-50`）。chargen パネルはそれを呼んでいない。
- → **「hover ハイライトを touch でどう見せるか」は推測実装できない裁定事項**（#227 の「次」で人間が決める。既存 TODO #227 追記 2026-12-03（b）と同じ）。

### 5. 値テキスト（`user6`）の要素と位置 `[確定(XML)]`

- 要素 = **`race_template_toggle_value`**（L490）。`<string><copy src="parent()" trait="user6"/></string>`。
  - **XML に `<id>` 指定が無い**（`race_template_toggle_value` は id 無し。report `RE_EXE_REPORT.md:4528` の id 列も空）。tile id は builder と共通のグローバル counter `0xB3B5D4` から parse 時に払い出される（builder の `0xFA8` 格納が同 counter、`0x5C4659/0x5C4664`）。実値は静的には決まらない `[未確定]`（V-676-2）。
  - **内容 trait = `user6` = `0xFB4`**（`userN = 0xFAE + N`、`race_template_toggle` の `<user6> Value </user6>` L436）。
- 位置（L495-505）: `<x> parent().width / 2 </x>`（+`<justify> &center; </justify>`）／`<y> (parent().height − me().height)/2 + 5 </y>`／`wrapwidth 250`／`depth 5`／`clips`。
  - row 高 93 のとき `y = (93 − me.height)/2 + 5`。text 実高を 22〜28 とすると **y ≈ 37.5〜40.5**（`python` 検算、§陰性対照）。
- **slider template には値テキスト要素が無い**（子は label/bar/marker/marker_2 の 4 個）。slider の現在値は本文テキストとして描かれず、`race_template_slider_bar` の `user8 = false`（prefab L31 `<user8> is text value field visible`、race_sex L646 で false）で数値表示を切っている `[確定(XML)]`。
- port は **値テキストを全く描いていない**（instantiator は label widget のみ生成、`race_sex_panel_instantiator.cpp:124-137`。`render()` も arrows→label のみで値テキスト要素なし、`race_sex_panel.cpp:932-949`）。→ #227 の「値テキスト」段が未実装 `[確定(命令)]`。
- **bool toggle（Gender 210）の状態表示はこの値テキストのみ**（`user6` にコードが index から "Male"/"Female" を `SetString`）。checkbox は無い `[確定(XML)+部分確定(命令)]`。

### 6. builder が書く trait（checkbox 非在の補強）`[確定(命令)]`

- toggle builder `FUN_005c4630`（`0x5C4630`）: `0x5C4659 mov eax,[0xB3B5D4]; add eax,1`（id counter）→ `0x5C46CE..` で `push 0xfa8`(id)／`push 0xfaa`(listindex=`0xFD0`−1.0)／`push 0xfaf`(user1=0)／`push 0xfb0`(user2=label, `call 0x58CED0`)／`push 0xfb1`(user3=−user0)。**子 tile を生成しない**。
- slider builder `FUN_005c93f0`（`0x5C93F0`）: counter を **2 回**進め（`0x5C9419 add eax,1` → `0x5C9425 add eax,1`。slider は id を 2 消費）、同様に `0xfa8/0xfaa/0xfaf/0xfb0` を書く。**値テキスト tile を作らない**。
- → **視覚子は全て XML template 由来**。builder に checkbox を作る経路は無い。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| toggle template に checkbox 要素はあるか | **無い**。子 6 個（label/left/value/right/marker/marker_2）のみ。builder も子を生成しない | [確定(XML)+確定(命令)] |
| bool toggle（Gender 210）の状態表示要素 | **値テキスト `race_template_toggle_value`（`user6`）のみ**。別 template でも checkbox でもない | [確定(XML)] |
| toggle にトラック画像はあるか | **無い**。左右矢印（y=35）間の空隙が実質トラック（x∈[124, P−121]） | [確定(XML)] |
| slider トラックの rect | `race_template_slider_bar`: **x∈[50, P−51], y∈[45, 61], h=16**（P=parent.width） | [確定(XML)] |
| slider トラックの inset | 左 **50**（`horizontal_scroll_left.width`）/ 右 **51**（`horizontal_scroll_right.width`） | [確定(XML)] |
| slider トラックの色・テクスチャ src | RGB tint 無し、`\Menus\Shared\horizontal_scrollbar_line.dds`、alpha 128/255（`user13`） | [確定(XML)] |
| マーカー rect（toggle） | w=`parent.width`, h=64, x=−10, y=25, depth 1（_2 は 104×64, x=P−89, depth 2） | [確定(XML)] |
| `alpha = parent._mouseover_any` の意味 | **hover ハイライト**。`_mouseover_any` = 1（hover）/ 0（非 hover）。alpha = 255/0 | [確定(命令)+確定(XML)] |
| 比較演算子 `gt` の戻り値 | **真=2.0 / 偽=1.0**（`0x58C4DD`：既定 2、条件不成立で 1）。`sub 1` で {1,0} に正規化 | [確定(命令)] |
| touch でのマーカー | hover 不可 → `_mouseover_any`=0 → **常時 alpha=0（非表示）** | [確定(命令)] |
| 値テキスト（`user6`）の要素・位置 | `race_template_toggle_value`、x=`parent.width/2`(center), y=`(93−me.h)/2+5`, wrap 250, depth 5。**XML に id 無し** | [確定(XML)] / id 値 [未確定] |
| port の checkbox 箱 | XML に根拠なし（`UIToggle::render()` の 3 quad は port 発明） | [確定(命令)] |

---

## 陰性対照

- **NC-1（label とトラック矩形は重ならない）** `[確定(XML)]`+`python` 検算: label text は row 原点 `(0, 0)`（L467-468）。font 3 の行高は 22（`Tahoma_Bold_Small.fnt` em size、v662b §B）+ font3 行送り補正 6 = 最大 28（v667 §2）。よって label y∈[0, 28]。slider トラックは y∈[45, 61] → **gap = 45 − 28 = 17 px ≥ 1**（重ならない）。toggle 矢印帯 y∈[35, 71] でも gap = 35 − 28 = 7 px ≥ 1。→ 「label 矩形 = track 矩形」ではない数値根拠。
- **NC-2（トラックは row 縦中央ではない）** `[確定(XML)]`: XML トラック中心 = 45 + 16/2 = **53.0**、row 中心 = 93/2 = **46.5** → **差 6.5 px**。port の `UISlider::render` は縦中央（`trackY = abs.y+(size.y−trackH)*0.5`）なので、**port の中央トラック ≠ canon**。
- **NC-3（toggle と slider は別物）** `[確定(XML)]`: toggle 子 = 6（bar 無し）、slider 子 = 4 のうち `race_template_slider_bar` が唯一のトラック画像。toggle に `*_bar`/`*_track` は 0 件 → 「トラック」を toggle に描くと XML 逸脱。
- **NC-4（比較は 2/1、1/0 ではない）** `[確定(命令)]`: `gt` handler `0x58C4DD` は `mov [esp+0x14],2` を既定にし条件不成立でのみ 1 を書く。もし 1/0 なら `<sub> 1 </sub>` が真で 0 を作り「hover 時に alpha 0」となり、既知の hover ハイライト挙動と矛盾する。2/1 なら真→1。

---

## 未確定

- **V-676-1**: `_mouseover_any` の他用途（`horizontal_scroll.xml` の `_mouseover_any` を `add` で親に合成する経路、`enchantmentsetting_menu.xml:447` 等）での意味の一致。同じ 2/1 正規化で動く想定だが、その合成側の最終 consumer（`visible`/`target`）での値域は未確認。
- **V-676-2**: 値テキスト `race_template_toggle_value` の tile id 実値。XML に `<id>` が無く、parse 時 counter（`0xB3B5D4`）依存で静的確定不可。
- **V-676-3**: font 3 の text tile 実高。§5/NC-1 は v662b の em size 22 と v667 の行送り補正から上限 28 を仮定。tile 高 `me.height` の厳密値は layout 戻り依存で、y ≈ 37.5〜40.5 の幅が残る。
- **V-676-4**: `0x58C998` テーブルの idx5（`0x58C813`）と idx14 以降（trait 0x7e0..0x7eb）の名前対応。`and`(0x7df)=idx13 までは確定だが、0x7e0.. の登録名は本裁定で未列挙。
- **V-676-5**: 矢印 alpha の `copy 128; …add 128` は無効時 128、有効時 256。alpha=256 の engine clamp（255 か 256 か）は未確認（本裁定のマーカーとは別）。

---

## 来歴（probe / アドレス / ファイル）

| probe | 出力 | 内容 |
|---|---|---|
| `v676_1.py` | `v676_1_out.txt` | `mouseover`/`alpha`/`_mouseover_any` の文字列探索（`_mouseover_any` は文字列 0 件＝動的 trait を確認） |
| `v676_2.py` | `v676_2_out.txt` | trait registry `0x58A1C0` 線形 dump + toggle/slider builder head |
| `v676_4.py` | `v676_4_out.txt` | registry 拡張 dump（`mouseover`=0xFDD 登録 `0x58ABB5` を捕捉） |
| `v676_6.py` | `v676_6_out.txt` | `push 0xfdd`/`0xfa7` 生バイト走査＋ windowed context（SetFloat 0.0/1.0） |
| `v676_7.py` | `v676_7_out.txt` | 演算子/trait 名テーブル 203 件（`gt`=0x7d8, `sub`=0x7d3, `copy`=0x7d1, `add`=0x7d2, `mul`=0x7d4） |
| `v676_9.py` | `v676_9_out.txt` | 演算子ジャンプテーブル探索 |
| `v676_11.py` | `v676_11_out.txt` | UI 範囲ポインタ連続列 → テーブル `0x58C998`（26 entries）を同定 |
| `v676_12.py` | `v676_12_out.txt` | dispatcher `0x58C411` + handlers（`gt`=`0x58C4DD`, `sub`=`0x58C438`） |

- 主要アドレス: `FUN_0058a1c0`(trait/entity registry, `0x58A1C0`), dispatcher `0x58C411`, table `0x58C998`, `gt` handler `0x58C4DD`, `sub` handler `0x58C438`, `SetFloat` `0x58CEB0`, `SetString` `0x58CED0`, toggle builder `FUN_005c4630`(`0x5C4630`), slider builder `FUN_005c93f0`(`0x5C93F0`), id counter `0xB3B5D4`。
- データ: `alpha`→`0xFA7`(`0xA6A5B4`), `mouseover`→`0xFDD`(`0xA6A448`), `gt`→`0x7D8`(`0xA6A640`), `sub`→`0x7D3`(`0xA6A5E8`)。
- XML: `race_sex_menu.xml`（toggle L401-556、slider L562-679）、`prefabs/horiz_floating_scroll.xml`（L1-206）。
- port: `app/src/main/cpp/ui/ui_toggle.cpp`（`render()` の checkbox 箱 L10-31 / `renderIndex()` のセル）、`app/src/main/cpp/ui/ui_slider.cpp`（L35-46 縦中央トラック）、`race_sex_panel_instantiator.cpp:82-137`（`setArrowGeometry` L91-93、label widget L124-137、値テキスト無し）、`race_sex_panel.cpp:932-964`（arrows→label のみ）。

## 効くチケット

| チケット | 本裁定の効き方 |
|---|---|
| **#227** | 主対象。①トラック = `race_template_slider_bar`（y=45, inset 50/51, `horizontal_scrollbar_line.dds`）→ `UISlider::render` を XML に合わせる。②checkbox 箱の撤去裁定材料（XML に無し、§1/§6）。③値テキスト `user6`（`race_template_toggle_value`, center, y=(93−me.h)/2+5）の追加。④マーカーは hover ハイライトで touch では出ない → 人間裁定（§4）。順序: トラック→checkbox→値テキスト→マーカー。 |
| **#229** | checkbox/マーカー/トラックの DDS 化先。必要テクスチャは既に抽出済み（`assets/textures/ui/menus/shared__horizontal_scrollbar_line.png`, `shared__horizontal_scrollbar_parts.png`, `dialog__dialog_selection_full/cut.png`）。 |
| **#234** | alpha 既定・汎用経路の塗り（項目 (5) alpha 未指定→原作は塗らない、kGenericBorder 44 固定）。マーカーの alpha が `_mouseover_any`（XML trait）で決まる＝既定 alpha とは別レイヤー、の切り分け材料。 |
| **#235** | 矢印 DDS。本裁定の NC-1（label y∈[0,28] vs arrow y∈[35,71]）は #225/#235 の「矢印が label を隠さない」数値根拠。 |
