id: v683
title: v683 裁定書 — `_mouseover_any` の全式・書き手・評価時期（#227）
claim: 判定語彙: [確定(命令)] / [確定(XML)] / [部分確定] / [未確定]。各結論の「知り方」を散文で付す。
status: confirmed
kind: 裁定
targets: 0x58C4DD, 0x7d2, 0x7d8, 0xFDD, 0x581390, 0x58CEB0, 0x7d1, 0x58C50B, 0x58c998, 0x7d3, 0x7d9, 0x7dd
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 原作 EXE: `D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`（image base `0x400000`）。"}
  - {target: 0x7d8, status: hypothesis, text: "- `gt`(0x7d8) の handler **`0x58C4DD`** は「acc > operand なら 2.0、そうでなければ 1.0」を返す（既定 2、条件不成立のときだけ 1）。`[確定(命令)]`＋`[python]` 検算。"}
  - {target: 0xFDD, status: hypothesis, text: "- **行/ペインの選択状態は式に入らない**。`mouseover`(0xFDD) は 33 箇所すべてで「定数 0.0/1.0 の書き込み」であり、代表 updater `FUN_005821F0` は前フレームの hover tile に 0、今回 hover した tile に 1 を書く（カーソル hit-test `0x581390` 起点）。`[部分確定]`"}
  - {target: 0x58CEB0, status: hypothesis, text: "- **評価タイミング**: 値の書き込みは `SetFloat`(`0x58CEB0`) → `FUN_0058CA00`（変化検出）→ 評価器 `FUN_0058BEE0`（`0x58CA40`）。`mouseover` は menu update が **毎フレーム書き直す**ので、`_mouseover_any` は hover の変化に追従して更新される。**マウスボタンの押下イベントには結び付かない**。`[部分確定]`"}
  - {target: 0058A1C0, status: hypothesis, text: "- op 名→id の同定 `[確定(命令)]`（registry `FUN_0058A1C0` 系、`v676_7_out.txt`）: `copy`=`0x7d1`、`add`=`0x7d2`、`sub`=`0x7d3`、`gt`=`0x7d8`。`and`=`0x7df`、`gte`=`0x7d9`、`min`=`0x7dd`、`not`=`0x7ea`、`onlyif`=`0x7e5`、`onlyifnot`=`0x7e6`、`rand`=`0x7d6`。"}
  - {target: 0x7d1, status: hypothesis, text: "- 5 定義の投げる op id 集合は **{0x7d1, 0x7d2, 0x7d3, 0x7d8}** のみ。`and`/`or`/`not`/`onlyif`/`min` は出現 0。→ **「AND/OR の連鎖」は存在しない**。式は「加算で束ね、1 回の `gt 0` で真偽化」だけ。`[確定(XML)]`"}
  - {target: 0xfdd, status: hypothesis, text: "- `v683_1_out.txt`: `mouseover count=1` / `_mouseover count=0` / `_mouseover_any count=0` / `_scrollable_range count=0` / `_value_scrolled_to count=0`。EXE に残るのは registry が登録する `mouseover` のみ（`push 0xfdd; push 0xA6A448`＝文字列 `\"mouseover\"`、site `0x58ABB5`）。`[確定(命令)]`"}
  - {target: 0058BEE0, status: hypothesis, text: "- 式評価器 `FUN_0058BEE0`（head `0x58BEE0`）の内側に演算子 dispatcher `0x58C411` がある。dispatcher 生バイト（`v683_2_out.txt`）:"}
  - {target: 0058c411, status: hypothesis, text: "0058c411  8d812ef8ffff     lea  eax,[ecx-0x7d2]"}
  - {target: 0058c417, status: hypothesis, text: "0058c417  83f819           cmp  eax,0x19"}
  - {target: 0058c41a, status: hypothesis, text: "0058c41a  0f87f3030000     ja   0x58c813"}
  - {target: 0058c420, status: hypothesis, text: "0058c420  ff248598c95800   jmp  dword ptr [eax*4+0x58c998]"}
  - {target: 0x58C998, status: hypothesis, text: "- ジャンプテーブル **`0x58C998`（26 entries、idx = op_id − 0x7d2）** `[確定(命令)]`:"}
  - {target: 0x7d2, status: hypothesis, text: "| 0 | 0x7d2 add | `0x58C427` | 13 | 0x7df and | `0x58C613` |"}
  - {target: 0x7d3, status: hypothesis, text: "| 1 | 0x7d3 sub | `0x58C438` | 14 | 0x7e0 | `0x58C651` |"}
  - {target: 0x7d4, status: hypothesis, text: "| 2 | 0x7d4 mul | `0x58C449` | 15 | 0x7e1 | `0x58C68F` |"}
  - {target: 0x7d5, status: hypothesis, text: "| 3 | 0x7d5 | `0x58C45A` | 16 | 0x7e2 | `0x58C6BD` |"}
  - {target: 0x7d6, status: hypothesis, text: "| 4 | 0x7d6 rand | `0x58C478` | 17 | 0x7e3 | `0x58C720` |"}
  - {target: 0x7d7, status: hypothesis, text: "| 5 | 0x7d7 | `0x58C813` | 18 | 0x7e4 | `0x58C76A` |"}
  - {target: 0x7d8, status: hypothesis, text: "| 6 | **0x7d8 gt** | **`0x58C4DD`** | 19 | 0x7e5 onlyif | `0x58C798` |"}
  - {target: 0x7d9, status: hypothesis, text: "| 7 | 0x7d9 gte | `0x58C50B` | 20 | 0x7e6 onlyifnot | `0x58C7B6` |"}
  - {target: 0x7da, status: hypothesis, text: "| 8 | 0x7da | `0x58C539` | 21 | 0x7e7 | `0x58C7D5` |"}
  - {target: 0x7db, status: hypothesis, text: "| 9 | 0x7db | `0x58C567` | 22 | 0x7e8 | `0x58C7F4` |"}
  - {target: 0x7dc, status: hypothesis, text: "| 10 | 0x7dc | `0x58C595` | 23 | 0x7e9 | `0x58C745` |"}
  - {target: 0x7dd, status: hypothesis, text: "| 11 | 0x7dd min | `0x58C5C3` | 24 | 0x7ea not | `0x58C4B5` |"}
  - {target: 0x7de, status: hypothesis, text: "| 12 | 0x7de | `0x58C5EB` | 25 | 0x7eb | `0x58C827` |"}
  - {target: 0x7d1, status: hypothesis, text: "- → `_mouseover_any` の 4 op はすべて idx6 以下（`copy`=`0x7d1` は dispatcher のレンジ外＝別経路）。**`and`(idx13)/`or` 相当は式に含まれない**。`[確定(命令)]`"}
  - {target: 0x58C4DD, status: hypothesis, text: "### 3. `0x58C4DD`（`gt` handler）の全命令と演算"}
  - {target: 0x58C4DD, status: hypothesis, text: "`v683_2_out.txt`（`0x58C4DD..0x58C540`）:"}
  - {target: 0058c4dd, status: hypothesis, text: "0058c4dd  ddd9                 fstp  st(1)"}
  - {target: 0058c4df, status: hypothesis, text: "0058c4df  c744241402000000     mov   dword ptr [esp+0x14],2     ; 既定 = 2"}
  - {target: 0058c4e7, status: hypothesis, text: "0058c4e7  ddd8                 fstp  st(0)"}
  - {target: 0058c4e9, status: hypothesis, text: "0058c4e9  d903                 fld   dword ptr [ebx]            ; st0 = acc"}
  - {target: 0058c4eb, status: hypothesis, text: "0058c4eb  d944241c             fld   dword ptr [esp+0x1c]       ; st0 = operand, st1 = acc"}
  - {target: 0058c4ef, status: hypothesis, text: "0058c4ef  ded9                 fcompp"}
  - {target: 0058c4f1, status: hypothesis, text: "0058c4f1  dfe0                 fnstsw ax"}
  - {target: 0058c4f3, status: hypothesis, text: "0058c4f3  f6c405               test  ah,5                         ; C0|C2"}
  - {target: 0058c4f6, status: hypothesis, text: "0058c4f6  7b08                 jnp   0x58c500                   ; PF=0 -> 2 のまま"}
  - {target: 0058c4f8, status: hypothesis, text: "0058c4f8  c744241401000000     mov   dword ptr [esp+0x14],1     ; 不成立 -> 1"}
  - {target: 0058c500, status: hypothesis, text: "0058c500  db442414             fild  dword ptr [esp+0x14]"}
  - {target: 0058c504, status: hypothesis, text: "0058c504  d91b                 fstp  dword ptr [ebx]            ; acc = 結果"}
  - {target: 0x7d8, status: hypothesis, text: "- `gt`（`0x7d8`）の handler は **`acc > operand` のとき 2.0、それ以外は 1.0** を返す。`fcompp` は st0=operand, st1=acc を比較するので「st0 < st1（= operand < acc = acc > operand）」が `test ah,5`→`jnp` を成立させ、既定 2 を保つ。`[確定(命令)]`"}
  - {target: 0x7d9, status: hypothesis, text: "- 同じ handler 族で `gte`(`0x7d9`, idx7 → `0x58C50B`) は `test ah,0x41`（C0|C3）を使い、等号で 2 を返す（`acc >= operand`）。**マスクを 0x5 と 0x41 で読み分ける必要がある**ことの対照（§陰性対照 NC-D）。`[確定(命令)]`"}
  - {target: 0x58C438, status: hypothesis, text: "- `gt` の結果（2/1）に `_mouseover_any` の `<sub> 1 </sub>`（handler `0x58C438`: `acc = acc − operand`）を掛けると **{2,1}→{1,0}**。`[確定(命令)]`＋`[python]`:"}
  - {target: 0xFDD, status: hypothesis, text: "- `mouseover`(0xFDD) の書き込みは 33 箇所（`v683_3_out.txt`）。すべて「定数 0.0 / 1.0 の書き込み」で、head は menu update 系（`FUN_005821F0`, `FUN_0059ED30`, `FUN_0057F9F0`, `FUN_005AB980` …）。`[確定(命令)]`"}
  - {target: 005821F0, status: hypothesis, text: "- 代表 updater `FUN_005821F0`（head `0x5821F0`）の hover 書込（`v683_2_out.txt`）:"}
  - {target: 0x582434, status: hypothesis, text: "- `0x582434`: `push 0xfdd; call 0x58CEB0`（直前 `d9ee` = `fldz`）→ 旧 hover tile に **0.0**。"}
  - {target: 0x5826F3, status: hypothesis, text: "- `0x5826F3`: `d9e8` = `fld1` → `0x5826F9 push 0xfdd; call 0x58CEB0` → 新 hover tile に **1.0**。"}
  - {target: 0x582406, status: hypothesis, text: "- 新 hover tile は `0x582406 call 0x581390`（ecx=menu, arg=0）で取得。`0x581390` はカーソル hit-test（`or word [eax+0x18],1` / `call 0x959bc0`）。呼び出し元は `FUN_00579970` と `FUN_005821F0` の 2 箇所のみ。`[部分確定]`"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `SetFloat`(`0x58CEB0`) は trait node を引き（`0x58CEB5 call 0x58B220`）、`FUN_0058CA00` を呼ぶ（`0x58CEC8 call 0x58CA00`）。`[確定(命令)]`"}
  - {target: 0058CA00, status: hypothesis, text: "- `FUN_0058CA00`（`v683_3_out.txt`）は新値と旧値を `fucompp; test ah,0x44; jp` で比較し、**等しければ書込をスキップ**（str trait `0xFDE` のみ例外、`0x58CA17 cmp word [esi+0x18],0xfde`）。変化時のみ値を格納し `0x58CA40 call 0x58BEE0`（評価器）を呼ぶ。`[確定(命令)]`"}
  - {target: 005821F0, status: hypothesis, text: "- `mouseover` は menu update（`FUN_005821F0` 等）が前フレーム値のクリアと今回値のセットを **毎回**行う（`0x582434`/`0x5826F9`）。値が変われば `FUN_0058CA00` の変化検出を通過して再評価される。`[部分確定]`（menu update が毎フレーム走ることは caller 連鎖 `FUN_005821F0 ← FUN_00579CF0 ← FUN_0045C9C0` まで確認。最外周の frame loop は未到達）"}
  - {target: 0x7d8, status: hypothesis, text: "| `gt`(0x7d8) handler `0x58C4DD` | `acc > operand` → 2.0、他 → 1.0（既定 2） | capstone＋python 検算 | [確定(命令)] |"}
  - {target: 0x7dd, status: hypothesis, text: "- **NC-C（別構成の marker alpha が hover であること）** `[確定(XML)]`: `options/audio_menu.xml:64-77` の `audio_master_slider_marker` alpha = `255 × min(me().mouseover + audio_master_slider._mouseover_any, 1)`。合成に `min`（=`0x7dd`）を使うが、**項はすべて hover**（`mouseover` / `_mouseover_any`）。→ `_mouseover_any` の意味はメニュー間で一貫して「カーソルが widget かその子の上」であることの裏取り。"}
  - {target: 0x58C4DD, status: hypothesis, text: "- **NC-D（`gt` と `gte` のマスク読み分け）** `[確定(命令)]`＋`[python]`: `gt` handler `0x58C4DD` は `test ah,5`（C0|C2、等号で偽）。`gte` handler `0x58C50B`（同じ既定 2）は `test ah,0x41`（C0|C3、等号で真）。→ 単なる「既定 2/不成立 1」ではなく、**マスクが述語を決めている**ことの対照。読み取りが恣意的でない証拠。"}
  - {target: 0x58C411, status: hypothesis, text: "- **V-683-4**: dispatcher `0x58C411` の `copy`(`0x7d1`) 経路。`0x7d2` 未満はレンジ外（`ja 0x58C813` の前段で `ecx` に別処理）。`copy` handler のアドレス・命令列は本裁定で未列挙。"}
  - {target: 005821F0, status: hypothesis, text: "| `v683_1.py` | `v683_1_out.txt` | 文字列走査（`_mouseover_any`=0）、dispatcher+handler、`FUN_005821F0` body、caller、`push 0xfdd` 33 sites |"}
  - {target: 0x58C998, status: hypothesis, text: "| `v683_2.py` | `v683_2_out.txt` | `gt` handler 全命令＋tail、jump table `0x58C998` 26 entries、評価器 head `FUN_0058BEE0`＋callers、`0x5826F3` 付近 |"}
  - {target: 0x58CEB0, status: hypothesis, text: "| `v683_4.py` | `v683_4_out.txt` | `SetFloat 0x58CEB0`/`SetString 0x58CED0`/getter `0x588BD0`、`FUN_0058E7D0`、評価器 callers、`FUN_0059ED30` head |"}
  - {target: 0x581390, status: hypothesis, text: "| `v683_6.py` | `v683_6_out.txt` | hover hit-test `0x581390` head、`0x582160` head、`FUN_005821F0` 端、`0x581390` callers |"}
  - {target: 0x58C411, status: hypothesis, text: "- 主要アドレス: dispatcher `0x58C411`、jump table `0x58C998`、`gt` handler `0x58C4DD`（既定 2 の即値 `0x58C4DF`、不成立 1 の即値 `0x58C4F8`）、`gte` handler `0x58C50B`、`add` `0x58C427`、`sub` `0x58C438`、`mul` `0x58C449`、評価器 `FUN_0058BEE0`、`SetFloat` `0x58CEB0`、`SetValue` `FUN_0058CA00`（再評価 `0x58CA40`）、getter `0x588BD0`、hover updater `FUN_005821F0`、hover hit-test `0x581390`。"}
  - {target: 0xFDD, status: hypothesis, text: "- データ: `mouseover`=`0xFDD`（文字列 site `0x58ABB5`）、`copy`=`0x7d1`、`add`=`0x7d2`、`sub`=`0x7d3`、`gt`=`0x7d8`、`gte`=`0x7d9`、`min`=`0x7dd`、`and`=`0x7df`。"}
値表: claims.tsv#37942-38003, targets.tsv

# v683 裁定書 — `_mouseover_any` の全式・書き手・評価時期（#227）

- 対象アーティファクト:
  - XML 正典: `tools/BSAFileExtractor/extracted/menus/chargen/race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe`、705 行 — v676 正典と一致）。
  - XML prefab: `prefabs/horiz_floating_scroll.xml`（7,151 B、md5 `a8d4045b3e3e16ea6b94100b182a6e18`）、`prefabs/horizontal_scroll.xml`（6,252 B、md5 `a4f5688954db90b2dad804f833520ba9`）、`master_menu_file.txt`（1,083,306 B、md5 `6db15131eb17c74ad4596a04fd7d113d`）。
  - 原作 EXE: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`（image base `0x400000`）。
- 取得手段: **capstone 5.0.7**（`uv run --with capstone python`）による `.text` 逆アセンブル、生バイト走査、`call` 逆引き。Ghidra MCP は停止中（`list_instances` → `{"instances":[]}`）のため不使用。
- probe: `D:\re\v683_1.py`〜`v683_6.py`（出力 `D:\re\v683_<n>_out.txt`）。`%TEMP%` に成果物なし。抽出物は `/mnt/d/re/`。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。各結論の「知り方」を散文で付す。
- 来歴: XML は `[XML]`、EXE は `0xXXXXXX [capstone]`、python 検算は `[python]`。
- 依頼: `#227`（toggle/slider の XML 準拠）。関連: `#234`（alpha 既定経路）、`#236`（Age 数値・分離）。

---

## 事実

### 0. 結論の骨子

- **`_mouseover_any` に代入する命令は、EXE 内にハードコードされていない**（識別子 `_mouseover_any` の文字列は EXE に **0 件**）。値は XML の `<trait>` ブロック（op 列）を engine が評価して求める。→ 代入命令の全列挙 = **XML の 5 定義**（後述 §1）。`[確定(XML)+確定(命令)]`
- **式の全項は `mouseover` 系のみ**。5 定義すべてが「`mouseover` の和 > 0」を `gt 0` → `sub 1` で 1/0 に正規化する形で、項に `clicked` / `listindex` / `user*` / 選択状態は **1 つも入らない**。AND/OR/`not`/`onlyif`/`min` は **1 つも使われない**（使うのは `copy` / `add` / `sub` / `gt` の 4 op のみ）。`[確定(XML)]`
- `gt`(0x7d8) の handler **`0x58C4DD`** は「acc > operand なら 2.0、そうでなければ 1.0」を返す（既定 2、条件不成立のときだけ 1）。`[確定(命令)]`＋`[python]` 検算。
- **行/ペインの選択状態は式に入らない**。`mouseover`(0xFDD) は 33 箇所すべてで「定数 0.0/1.0 の書き込み」であり、代表 updater `FUN_005821F0` は前フレームの hover tile に 0、今回 hover した tile に 1 を書く（カーソル hit-test `0x581390` 起点）。`[部分確定]`
- **選択中に別の alpha 経路は無い**。`race_sex_menu.xml` の `alpha` は全 12 箇所で列挙でき、ハイライト（marker）はすべて `mouseover` 系。`clicked` は `alpha` に一度も入らない。`[確定(XML)]`
- **評価タイミング**: 値の書き込みは `SetFloat`(`0x58CEB0`) → `FUN_0058CA00`（変化検出）→ 評価器 `FUN_0058BEE0`（`0x58CA40`）。`mouseover` は menu update が **毎フレーム書き直す**ので、`_mouseover_any` は hover の変化に追従して更新される。**マウスボタンの押下イベントには結び付かない**。`[部分確定]`
- → 原作のマーカーは **hover で出る**（ボタン押下は無関係）。port の #227 裁定「その行の上でポインタ押下中のみ alpha 255」は **意図的逸脱**であり、原作 `式` の項（hover）とは一致しない。`[確定(XML)+部分確定(命令)]`

### 1. `_mouseover_any` に代入する命令の全列挙（= 5 つの XML 定義）

`_mouseover_any` という文字列は EXE に存在しない（`v683_1_out.txt`: `_mouseover_any count=0`）。したがって「代入する命令」は engine 内の固定コードではなく、XML の各 `<trait>` ブロックが持つ op 列である。grep 生カウントで全 13 ファイル 70 箇所の `_mouseover_any` 出現のうち、**定義タグ `<_mouseover_any>…</_mouseover_any>` は 5 箇所**（実体 4 + master 複製 1）、`trait="_mouseover_any"` の読み出しは 56 箇所である。`[確定(XML)]`

| # | ファイル:行 | 所属要素 | 定義ブロック |
|---|---|---|---|
| D1 | `chargen/race_sex_menu.xml:438-444` | `race_template_toggle`（row, id 102） | `copy me().mouseover` / `add child(race_template_toggle_left).mouseover` / `add child(race_template_toggle_right).mouseover` / `gt 0` / `sub 1` |
| D2 | `chargen/race_sex_menu.xml:590-595` | `race_template_slider`（row, id 103） | `copy me().mouseover` / `add child(race_template_slider_bar)._mouseover_any` / `gt 0` / `sub 1` |
| D3 | `prefabs/horiz_floating_scroll.xml:45-53` | `horiz_floating_scroll`（slider bar） | `copy child(horizontal_scroll_leftside).mouseover` / `add child(horizontal_scroll_rightside).mouseover` / `add child(horizontal_scroll_left).mouseover` / `add child(horizontal_scroll_right).mouseover` / `add child(horizontal_scroll_marker).mouseover` / `gt 0` / `sub 1` |
| D4 | `prefabs/horizontal_scroll.xml:25-33` | `horizontal_scroll`（scroll bar） | D3 と同一本文（5× `mouseover`） |
| D5 | `master_menu_file.txt:1705-1713` | `horiz_floating_scroll`（master 連結） | D3 の複製 |

- op 名→id の同定 `[確定(命令)]`（registry `FUN_0058A1C0` 系、`v676_7_out.txt`）: `copy`=`0x7d1`、`add`=`0x7d2`、`sub`=`0x7d3`、`gt`=`0x7d8`。`and`=`0x7df`、`gte`=`0x7d9`、`min`=`0x7dd`、`not`=`0x7ea`、`onlyif`=`0x7e5`、`onlyifnot`=`0x7e6`、`rand`=`0x7d6`。
- 5 定義の投げる op id 集合は **{0x7d1, 0x7d2, 0x7d3, 0x7d8}** のみ。`and`/`or`/`not`/`onlyif`/`min` は出現 0。→ **「AND/OR の連鎖」は存在しない**。式は「加算で束ね、1 回の `gt 0` で真偽化」だけ。`[確定(XML)]`

### 2. `_mouseover_any` の値の担い手と評価器（EXE）

- `v683_1_out.txt`: `mouseover count=1` / `_mouseover count=0` / `_mouseover_any count=0` / `_scrollable_range count=0` / `_value_scrolled_to count=0`。EXE に残るのは registry が登録する `mouseover` のみ（`push 0xfdd; push 0xA6A448`＝文字列 `"mouseover"`、site `0x58ABB5`）。`[確定(命令)]`
- 式評価器 `FUN_0058BEE0`（head `0x58BEE0`）の内側に演算子 dispatcher `0x58C411` がある。dispatcher 生バイト（`v683_2_out.txt`）:

```
0058c411  8d812ef8ffff     lea  eax,[ecx-0x7d2]
0058c417  83f819           cmp  eax,0x19
0058c41a  0f87f3030000     ja   0x58c813
0058c420  ff248598c95800   jmp  dword ptr [eax*4+0x58c998]
```

- ジャンプテーブル **`0x58C998`（26 entries、idx = op_id − 0x7d2）** `[確定(命令)]`:

| idx | op id | handler | idx | op id | handler |
|---:|---|---|---:|---|---|
| 0 | 0x7d2 add | `0x58C427` | 13 | 0x7df and | `0x58C613` |
| 1 | 0x7d3 sub | `0x58C438` | 14 | 0x7e0 | `0x58C651` |
| 2 | 0x7d4 mul | `0x58C449` | 15 | 0x7e1 | `0x58C68F` |
| 3 | 0x7d5 | `0x58C45A` | 16 | 0x7e2 | `0x58C6BD` |
| 4 | 0x7d6 rand | `0x58C478` | 17 | 0x7e3 | `0x58C720` |
| 5 | 0x7d7 | `0x58C813` | 18 | 0x7e4 | `0x58C76A` |
| 6 | **0x7d8 gt** | **`0x58C4DD`** | 19 | 0x7e5 onlyif | `0x58C798` |
| 7 | 0x7d9 gte | `0x58C50B` | 20 | 0x7e6 onlyifnot | `0x58C7B6` |
| 8 | 0x7da | `0x58C539` | 21 | 0x7e7 | `0x58C7D5` |
| 9 | 0x7db | `0x58C567` | 22 | 0x7e8 | `0x58C7F4` |
| 10 | 0x7dc | `0x58C595` | 23 | 0x7e9 | `0x58C745` |
| 11 | 0x7dd min | `0x58C5C3` | 24 | 0x7ea not | `0x58C4B5` |
| 12 | 0x7de | `0x58C5EB` | 25 | 0x7eb | `0x58C827` |

- → `_mouseover_any` の 4 op はすべて idx6 以下（`copy`=`0x7d1` は dispatcher のレンジ外＝別経路）。**`and`(idx13)/`or` 相当は式に含まれない**。`[確定(命令)]`

### 3. `0x58C4DD`（`gt` handler）の全命令と演算

`v683_2_out.txt`（`0x58C4DD..0x58C540`）:

```
0058c4dd  ddd9                 fstp  st(1)
0058c4df  c744241402000000     mov   dword ptr [esp+0x14],2     ; 既定 = 2
0058c4e7  ddd8                 fstp  st(0)
0058c4e9  d903                 fld   dword ptr [ebx]            ; st0 = acc
0058c4eb  d944241c             fld   dword ptr [esp+0x1c]       ; st0 = operand, st1 = acc
0058c4ef  ded9                 fcompp
0058c4f1  dfe0                 fnstsw ax
0058c4f3  f6c405               test  ah,5                         ; C0|C2
0058c4f6  7b08                 jnp   0x58c500                   ; PF=0 -> 2 のまま
0058c4f8  c744241401000000     mov   dword ptr [esp+0x14],1     ; 不成立 -> 1
0058c500  db442414             fild  dword ptr [esp+0x14]
0058c504  d91b                 fstp  dword ptr [ebx]            ; acc = 結果
```

- `gt`（`0x7d8`）の handler は **`acc > operand` のとき 2.0、それ以外は 1.0** を返す。`fcompp` は st0=operand, st1=acc を比較するので「st0 < st1（= operand < acc = acc > operand）」が `test ah,5`→`jnp` を成立させ、既定 2 を保つ。`[確定(命令)]`
- `[python]` 検算（x87 フラグ → `test ah,5` → パリティ → `jnp`）:

```
greater    C0=0 C2=0 C3=0 ah&5=0 PF=1 jnp_taken=False => result=1
less       C0=1 C2=0 C3=0 ah&5=1 PF=0 jnp_taken=True  => result=2
equal      C0=0 C2=0 C3=1 ah&5=0 PF=1 jnp_taken=False => result=1
unordered  C0=1 C2=1 C3=1 ah&5=5 PF=1 jnp_taken=False => result=1
```
- 同じ handler 族で `gte`(`0x7d9`, idx7 → `0x58C50B`) は `test ah,0x41`（C0|C3）を使い、等号で 2 を返す（`acc >= operand`）。**マスクを 0x5 と 0x41 で読み分ける必要がある**ことの対照（§陰性対照 NC-D）。`[確定(命令)]`
- `gt` の結果（2/1）に `_mouseover_any` の `<sub> 1 </sub>`（handler `0x58C438`: `acc = acc − operand`）を掛けると **{2,1}→{1,0}**。`[確定(命令)]`＋`[python]`:

```
toggle vals (0,0,0) sum 0 gt0->1 sub1->0
toggle vals (1,0,0) sum 1 gt0->2 sub1->1
marker alpha = 255 * _mouseover_any -> [0, 255]
```

### 4. 式の全項（展開した源）

- **D1（toggle）**: 3 項。`me().mouseover` ＋ `child(race_template_toggle_left).mouseover` ＋ `child(race_template_toggle_right).mouseover`。row 本体と左右矢印のいずれかにカーソルが乗れば真。`[確定(XML)]`
- **D2（slider）**: 2 項。`me().mouseover` ＋ `child(race_template_slider_bar)._mouseover_any`。後者は D3 に展開され、**合計 6 項**（row + バーの 5 子: leftside/rightside/left/right/marker）。`[確定(XML)]`
- **D3/D4/D5（scroll prefab）**: 5 項。すべて `mouseover`: `horizontal_scroll_leftside` / `horizontal_scroll_rightside` / `horizontal_scroll_left` / `horizontal_scroll_right` / `horizontal_scroll_marker`。`[確定(XML)]`
- 合成は **`add` の直列 → `gt 0` → `sub 1`**。比較は `> 0` の 1 回のみ、AND/OR なし。`[確定(XML)]`

### 5. 行/ペインの選択状態が式に入るか — **入らない**

- 5 定義の項はすべて `src=me()/child(...)` の `trait="mouseover"`（またはそれを束ねた `_mouseover_any`）で、**選択系 trait（`listindex` / `RaceSexMenu.user0` / `clicked`）は 1 つも現れない**。`[確定(XML)]`
  - 参考: `race_sex_menu.xml:250-253` でペインの `<visible>` は `<eq src="RaceSexMenu" trait="user0"/>`（= 選択中ペイン）を使うが、これは **`visible`** であって `_mouseover_any` ではない。
- `mouseover`(0xFDD) の書き込みは 33 箇所（`v683_3_out.txt`）。すべて「定数 0.0 / 1.0 の書き込み」で、head は menu update 系（`FUN_005821F0`, `FUN_0059ED30`, `FUN_0057F9F0`, `FUN_005AB980` …）。`[確定(命令)]`
- 代表 updater `FUN_005821F0`（head `0x5821F0`）の hover 書込（`v683_2_out.txt`）:
  - `0x582434`: `push 0xfdd; call 0x58CEB0`（直前 `d9ee` = `fldz`）→ 旧 hover tile に **0.0**。
  - `0x5826F3`: `d9e8` = `fld1` → `0x5826F9 push 0xfdd; call 0x58CEB0` → 新 hover tile に **1.0**。
  - 新 hover tile は `0x582406 call 0x581390`（ecx=menu, arg=0）で取得。`0x581390` はカーソル hit-test（`or word [eax+0x18],1` / `call 0x959bc0`）。呼び出し元は `FUN_00579970` と `FUN_005821F0` の 2 箇所のみ。`[部分確定]`
- → `_mouseover_any` の真偽は **カーソル位置**で決まり、行の「選択/フォーカス」状態とは独立。`[部分確定]`（代表関数を精査。33 箇所すべての意味は未精査）

### 6. 選択中に別の alpha 経路があるか — **無い**

`race_sex_menu.xml` の `<alpha>` 全 12 箇所（`v683` grep）:

| 行 | 要素 | alpha 式 | 依存輸入 |
|---|---|---|---|
| 9 | `RaceSexMenu`（menu 本体） | `0` | 定数（engine の fade は別） |
| 70-73 | `race_name_marker` | `255 × race_name.mouseover` | `mouseover` |
| 91 | `race_name_marker_2` | `copy parent().alpha` | parent |
| 300 | `race_template_button_layout` | `0` | 定数 |
| 363-366 | `race_template_button_marker` | `255 × parent().mouseover` | `mouseover` |
| 383 | `race_template_button_marker_2` | `copy parent().alpha` | parent |
| 484-488 | `race_template_toggle_left`（矢印） | `copy 128; onlyif parent.user13; add 128` | `user13` |
| 522-526 | `race_template_toggle_right`（矢印） | 同上 | `user13` |
| 531-534 | `race_template_toggle_marker` | `255 × parent()._mouseover_any` | `_mouseover_any` |
| 543-545 | `race_template_toggle_marker_2` | `copy sibling(toggle_marker).alpha` | sibling |
| 652-655 | `race_template_slider_marker` | `255 × parent()._mouseover_any` | `_mouseover_any` |
| 667 | `race_template_slider_marker_2` | `copy sibling(slider_marker).alpha` | sibling |

- `clicked` の出現（grep）は `user0` 計算（L314/419-421）・`xleft/xright/xbuttonlb/xbuttonrb`（L452-453/587-588/603-604）・`xbuttonb`（L15）のみで、**`<alpha>` には一度も現れない**。`[確定(XML)]`
- → ハイライト（dialog_selection_full 系 marker）はすべて `mouseover` 系。**選択中だけ点く別 alpha 経路は存在しない**。`[確定(XML)]`

### 7. 式が評価されるタイミング

- `SetFloat`(`0x58CEB0`) は trait node を引き（`0x58CEB5 call 0x58B220`）、`FUN_0058CA00` を呼ぶ（`0x58CEC8 call 0x58CA00`）。`[確定(命令)]`
- `FUN_0058CA00`（`v683_3_out.txt`）は新値と旧値を `fucompp; test ah,0x44; jp` で比較し、**等しければ書込をスキップ**（str trait `0xFDE` のみ例外、`0x58CA17 cmp word [esi+0x18],0xfde`）。変化時のみ値を格納し `0x58CA40 call 0x58BEE0`（評価器）を呼ぶ。`[確定(命令)]`
- 評価器 `FUN_0058BEE0` の呼び出し元は 8 箇所（`v683_4_out.txt`）: `FUN_0058BDD0` / `FUN_0058CA00` / `FUN_0058CA50` / `FUN_0058CB70` / `FUN_0058CBE0`(×2) / `FUN_0058CC60` / `FUN_0058CF40`。＝ **trait を書く/挿す操作が式の再評価を起こす**。`[確定(命令)]`
- `mouseover` は menu update（`FUN_005821F0` 等）が前フレーム値のクリアと今回値のセットを **毎回**行う（`0x582434`/`0x5826F9`）。値が変われば `FUN_0058CA00` の変化検出を通過して再評価される。`[部分確定]`（menu update が毎フレーム走ることは caller 連鎖 `FUN_005821F0 ← FUN_00579CF0 ← FUN_0045C9C0` まで確認。最外周の frame loop は未到達）
- → `_mouseover_any` は **hover の変化のたび（≒毎フレーム）**更新され、**マウスボタンの押下/離上イベントには結び付かない**。ボタンを押しても `mouseover` が変わらなければ `_mouseover_any` も変わらない → マーカーも出ない。`[部分確定]`

---

## 判定

| 問い | 答え | 知り方 | ラベル |
|---|---|---|---|
| `_mouseover_any` を代入する命令は何か | EXE 固定コードに無し（文字列 0 件）。XML の 5 定義（D1-D5）が op 列として代入する | 文字列走査で0件＋XML | [確定(XML)+確定(命令)] |
| 5 定義が使う op | `copy`/`add`/`sub`/`gt` のみ。`and`/`or`/`not`/`onlyif`/`min` は 0 | XML＋registry id | [確定(XML)] |
| 式の全項 | D1=3項 / D2=2項(展開6項) / D3-D5=5項。全項が `mouseover` | XML | [確定(XML)] |
| 項の結合（AND/OR/比較連鎖） | 加算直列 → `gt 0` 1 回 → `sub 1`。AND/OR 無し | XML | [確定(XML)] |
| `gt`(0x7d8) handler `0x58C4DD` | `acc > operand` → 2.0、他 → 1.0（既定 2） | capstone＋python 検算 | [確定(命令)] |
| 行/ペインの選択状態が式に入るか | 入らない（`listindex`/`user0`/`clicked` は項に無し） | XML＋mouseover 書込元 | [確定(XML)+部分確定] |
| `mouseover` の書き手 | 33 箇所すべて定数 0.0/1.0。代表 `FUN_005821F0` は cursor hit-test の旧/新 tile を 0/1 更新 | capstone | [部分確定] |
| 選択中に別 alpha 経路があるか | 無い。alpha 12 箇所すべて `mouseover`/`user13`/定数/親コピー。`clicked` は alpha に入らない | XML | [確定(XML)] |
| 評価タイミング | 値変化時に `FUN_0058CA00`→`FUN_0058BEE0`。`mouseover` は毎フレーム更新 → 毎フレーム相当。ボタンイベント非依存 | capstone caller 連鎖 | [部分確定] |
| 原作マーカーの表示条件 | **hover で出る**（押下は無関係）。port の「押下中のみ」は意図的逸脱 | 総合 | [確定(XML)+部分確定(命令)] |

---

## 陰性対照

- **NC-A（`_mouseover_any` を使わない alpha 式）** `[確定(XML)]`: `race_template_toggle_left`（L484-488）/ `_right`（L522-526）の矢印 alpha = `copy 128; onlyif parent.user13; add 128` → **128（user13=false）/ 256（true）**。`_mouseover_any` も `mouseover` も参照しない（依存は `user13`）。→ 「alpha は常に `_mouseover_any` 経由」ではないことの対照。
- **NC-B（押下と無関係に alpha が変わる要素）** `[確定(XML)]`: `race_name_marker`（L70-73）alpha = `255 × race_name.mouseover`。**直接 `mouseover` を読む別経路**で、値は hover にのみ依存し、押下に依存しない。→ `_mouseover_any` は `mouseover` そのものではなく、複数項を束ねた別 trait であることの対照。`race_template_slider_bar`（prefab L12-16）alpha = `copy 128; onlyif user13; add 127` → 128/255 も同型（user13 依存）。
- **NC-C（別構成の marker alpha が hover であること）** `[確定(XML)]`: `options/audio_menu.xml:64-77` の `audio_master_slider_marker` alpha = `255 × min(me().mouseover + audio_master_slider._mouseover_any, 1)`。合成に `min`（=`0x7dd`）を使うが、**項はすべて hover**（`mouseover` / `_mouseover_any`）。→ `_mouseover_any` の意味はメニュー間で一貫して「カーソルが widget かその子の上」であることの裏取り。
- **NC-D（`gt` と `gte` のマスク読み分け）** `[確定(命令)]`＋`[python]`: `gt` handler `0x58C4DD` は `test ah,5`（C0|C2、等号で偽）。`gte` handler `0x58C50B`（同じ既定 2）は `test ah,0x41`（C0|C3、等号で真）。→ 単なる「既定 2/不成立 1」ではなく、**マスクが述語を決めている**ことの対照。読み取りが恣意的でない証拠。
- **NC-E（`_mouseover_any` の consumer は marker alpha のみ）** `[確定(XML)]`: `trait="_mouseover_any"` の読み出し 56 箇所は、`<mul>`（marker alpha, race L533/L654）と `<add>`（slider 自己合成, race L592 ほか slider テンプレートの 1 行）に限られる。別 consumer（選択/visible/座標）は 0。→ 「選択時に別経路で読まれる」可能性の否定。

---

## 未確定

- **V-683-1**: 33 個の `mouseover` 書込元のうち、代表 `FUN_005821F0` 以外が menu の「選択行」を特別扱いしていないか（`FUN_0059ED30` 等は hit-test に見えるが、選択 index との突き合わせまでは未精査）。§5/§7 の [部分確定] の根拠。
- **V-683-2**: menu update（`FUN_005821F0`）が最外周 frame loop から毎フレーム呼ばれることの直接証拠。caller 連鎖は `FUN_005821F0 ← FUN_00579CF0 ← FUN_0045C9C0` まで確認したが、frame loop 本体までは到達していない。
- **V-683-3**: `FUN_0058BEE0`（評価器）が「渡された node の式だけ」を評価するのか「その node を含む tile の式群」を再評価するのか。`_mouseover_any` が `mouseover` と同一 tile 上にあるため、後者なら書込ごとに再計算される。前者でも consumer 読み出し時に遅延評価され、結果の毎フレーム性は変わらない見込みだが、eager/lazy は未確定。
- **V-683-4**: dispatcher `0x58C411` の `copy`(`0x7d1`) 経路。`0x7d2` 未満はレンジ外（`ja 0x58C813` の前段で `ecx` に別処理）。`copy` handler のアドレス・命令列は本裁定で未列挙。
- **V-683-5**: `master_menu_file.txt` に race_sex 系 `_mouseover_any` 定義が含まれない理由（master が base menu 連結で chargen を含まない、の確認は未実施）。D5 は prefab の複製のみ。

---

## 来歴（probe / アドレス / ファイル）

| probe | 出力 | 内容 |
|---|---|---|
| `v683_1.py` | `v683_1_out.txt` | 文字列走査（`_mouseover_any`=0）、dispatcher+handler、`FUN_005821F0` body、caller、`push 0xfdd` 33 sites |
| `v683_2.py` | `v683_2_out.txt` | `gt` handler 全命令＋tail、jump table `0x58C998` 26 entries、評価器 head `FUN_0058BEE0`＋callers、`0x5826F3` 付近 |
| `v683_3.py` | `v683_3_out.txt` | 33 setter の値分類（fld1/fldz）、評価器 wrapper 7 関数の head＋callers |
| `v683_4.py` | `v683_4_out.txt` | `SetFloat 0x58CEB0`/`SetString 0x58CED0`/getter `0x588BD0`、`FUN_0058E7D0`、評価器 callers、`FUN_0059ED30` head |
| `v683_5.py` | `v683_5_out.txt` | `FUN_00590420`/`FUN_00585410`/`FUN_00579CF0`/`FUN_0045C9C0` head＋callers |
| `v683_6.py` | `v683_6_out.txt` | hover hit-test `0x581390` head、`0x582160` head、`FUN_005821F0` 端、`0x581390` callers |

- 主要アドレス: dispatcher `0x58C411`、jump table `0x58C998`、`gt` handler `0x58C4DD`（既定 2 の即値 `0x58C4DF`、不成立 1 の即値 `0x58C4F8`）、`gte` handler `0x58C50B`、`add` `0x58C427`、`sub` `0x58C438`、`mul` `0x58C449`、評価器 `FUN_0058BEE0`、`SetFloat` `0x58CEB0`、`SetValue` `FUN_0058CA00`（再評価 `0x58CA40`）、getter `0x588BD0`、hover updater `FUN_005821F0`、hover hit-test `0x581390`。
- データ: `mouseover`=`0xFDD`（文字列 site `0x58ABB5`）、`copy`=`0x7d1`、`add`=`0x7d2`、`sub`=`0x7d3`、`gt`=`0x7d8`、`gte`=`0x7d9`、`min`=`0x7dd`、`and`=`0x7df`。
- XML: `chargen/race_sex_menu.xml`（toggle L401-557 / slider L562-679）、`prefabs/horiz_floating_scroll.xml`（L45-53）、`prefabs/horizontal_scroll.xml`（L25-33）、`master_menu_file.txt`（L1705-1713）、`options/audio_menu.xml`（L64-77）。

## 効くチケット

| チケット | 本裁定の効き方 |
|---|---|
| **#227** | 主対象。`_mouseover_any` の全項が `mouseover` のみ（選択/押下の項は無し）で、評価は hover 変化時（毎フレーム相当）・押下イベント非依存と確定。→ 現行裁定「押下中のみ alpha 255」は**意図的逸脱**として維持（原作は hover で出る）。port 実装では `_mouseover_any` を「row 上の押下」で供給してよいが、これは原作一致ではなく touch 代替である旨を受入に明記する。toggle=3項（row+左右矢印）/ slider=6項（row+バー5子）という項構成も転記。 |
| **#234** | alpha 既定経路。marker の alpha は `_mouseover_any`（XML trait）で決まり、矢印/バーの alpha（`user13` で 128/255-256）とは別レイヤー。両者の切り分け材料。 |
| **#236** | Age 数値の分離。本裁定は marker の表示条件（hover）を確定し、数値要素の有無とは独立であることを補強。 |

## 裁定の要約（#227 への回答）

- `_mouseover_any` の **式に第 2 項はあるが、それは hover の第 2 項**（左矢印/バー等）であり、押下/選択の項ではない。
- したがって原作のマーカー表示は **hover 条件**であり、port の「押下中だけ表示」は **原作と食い違う＝意図的逸脱**である。逸脱として維持するか原作（touch では常時 alpha0）に寄せるかは人間裁定（v676 §4 と同じ）。
