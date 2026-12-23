# #9 stage 3 — ClassMenu 行モデルと単一選択モデル（純ロジック）

計測日: 2026-12-23。対象: `app/src/main/cpp/ui/class_menu_rows.h`（ヘッダオンリー純ロジック）、
`app/src/main/cpp/tests/class_menu_rows_tests.{h,cpp}`（新スイート `ClassMenuRowsTests`）。
UI 描画・`renderer.cpp`・`race_sex_panel*`・`chargen_*`・`skills_menu_*` は触っていない。

## 1. 根拠（RE 正典・行番号）

- `tmp/re/v692_classmenu_rows.md` §1: ClassMenu = menu id `0x406`、vtable `0xA6B49C`、
  XML `Data\Menus\Chargen\class_menu.xml`。
- 同 §2（`FUN_00597340` = `0x597340`）: 行ソース = `[TESDataHandler 0xB33A98]+0x54`
  （`0x59734E mov eax,[0xb33a98]` → `0x597357 add eax,0x54`）。有効判定
  `0x597373 call 0x51bec0`（= `[node+0x60] & 1`）で **bit0 の立つノードだけが行**。
  順序は comparator `0x596C20`（`0x596C48 jmp 0x9836c9` = `strcmp`、`[node+0x1c]`）で
  **名前昇順**。
- 同 §2/§3: 行 builder `FUN_005971E0`（`0x5971E0`）が `0x59720C push 0xa6b4e0` →
  `0x597218 call 0x585410` で **`class_template`（`0xA6B4E0`）を実体化**。
- 同 §3（trait）: `0x597277 push 0xfaa`=listindex / `0x597282 push 0xfaf`=user1=クラス名 /
  `0x5972C5 push 0xfb0`=user2=selected / `0x5972E5 push 0xfc3`=user21=画像。
- 同 §3（rect, `[XML]`）: `class_menu.xml` の `<template name="class_template">`
  → `<rect name="class_template">`（L478-491）: `<id> 99 </id>` / `<height> 50 </height>` /
  `<width> <copy src="parent()" trait="width"/> </width>`（= `class_list_window` の width）。
- `class_menu.xml` L104-108: `<rect name="class_list_window">` は `<height> 600 </height>` /
  `<width> 250 </width>`。
- `class_menu.xml` L86-97（`class_list_scroll_bar`）: `<user2>` = `childcount − 12`（最大スクロール）/
  `<user3> 1 </user3>` / `<user4> 11 </user4>` / `<user8> 12 </user8>`（同時表示行数）。
- `class_menu.xml` L488-491: 行 y = `me().listindex * 50`。L125-131: `class_list_pane` の y =
  `0 − class_list_scroll_bar.user7 * 50`（= スクロール値 × 50 px 上へ移動）。
- 同 §5（選択）: 行クリック `FUN_00596FE0`（`id == 0x63`）が `0x59711B mov [esi+0x44], eax`
  （選択 index）と `0x59711E mov [esi+0x3c], ebx`（選択クラス form）を書き、クリック行の
  `0xFB0`(user2)=2.0 / 他=1.0 に更新する（`0x5970D4 fld [0xa379b4]`=2.0）。→ **単一選択**。
- 同 §7: 同時表示行数 = `600 / 50 = 12`、最大スクロール = `childcount − 12`、行 i の y = `i × 50`。
- `tmp/re/v716_clas_bsgn.md` §1: 選択可否フラグ = CLAS DATA byte `0x28` bit0（= `form+0x60` bit0
  = `FUN_0051BEC0` = `[class+0x60] & 1`）。bit0=1 が 21 件（標準クラス）、bit0=0 が 90 件。
  → `ClassEntry::playable` はこのビットをモデル化する。

## 2. 行モデル（`class_menu_rows.h`）

```text
項目                    値          根拠
----------------------  ----------  --------------------------------------------
menu id                 0x406       v692 §1
row template            class_template  v692 §2/§3（0xA6B4E0, 0x59720C）
row source              [0xB33A98]+0x54 の有効ノード  v692 §2（0x51BEC0）
row 有効条件            [class+0x60] bit0 = playable  v716 §1
row 順序                名前昇順（strcmp）           v692 §2（0x596C20）
rect height             50          class_menu.xml L486
rect width              250         class_menu.xml L485 + L108
同時表示行数            12          600/50 = 12, user8 = 12  L107/L486, L86-97
```

- `buildClassRowOrder(classes)`: `playable == true` の index のみを集め、`name` 昇順に
  **stable sort**（同名は元の index 昇順を保持）。戻り値は値（`inline`）。
- `classRowTemplateName()` = `"class_template"`。EXE の実体化名と XML の `<template name>` が
  一致するため、SkillsMenu のような primary/fallback 分割は無い。

## 3. 行 trait

```text
trait  ID     XML 名      意味                    根拠
-----  -----  ----------  ----------------------  -----------------
0xFAA  listindex          行 index                 v692 §3
0xFAF  user1              クラス名                 v692 §3
0xFB0  user2              selected（選択行 2.0）   v692 §3/§5
0xFC3  user21             画像パス                 v692 §3
```

## 4. 単一選択モデル（`ClassSelection`）

- 原典は選択行 index を `[menu+0x44]`、選択クラス form を `[menu+0x3c]` に 1 つだけ持つ
  （v692 §5）。→ `ClassSelection` は `rowCount_` と `selectedIndex_` のみを持つ。
- `setRows(count)`: 行数を設定し `selectedIndex_` を範囲へクランプ。空リスト（`count<=0`）は
  未選択 `-1`。
- `setSelected(index)`: 範囲外（`index<0` / `index>=rowCount()`）は変更せず `false`。
  範囲内で値が変わったときだけ `true`。
- `isSelected(index)`: `selectedIndex_` と一致し範囲内のときのみ `true`。
- `visibleStart(scrollRow=-1)`: スクロール値 = 先頭可視行。スクロール値は行単位
  （arrow=1 / bar=11 / max=childcount−12、`class_menu.xml` L86-97）で、行は `i×50` にあり
  pane が `scroll_value×50` 上へ移動する（L488-491, L125-131）ため、スクロール値 = 先頭可視行。
  負値は先頭（0）、上限は `rowCount − kClassVisibleRows`。

## 5. 新スイート `ClassMenuRowsTests`（ピン 34 件）

```text
buildClassRowOrder: 非 playable 除外（size==3）/ 名前昇順（[1,2,0]）/ index3 除外 /
                    同名は index 昇順（[1,0,2]）/ 全非 playable → 空
classRowTemplateName()=="class_template"
kClassRowHeight==50 / kClassRowWidth==250 / kClassVisibleRows==12
kListIndexTrait==0xFAA / kNameTrait==0xFAF / kSelectedTrait==0xFB0 / kImageTrait==0xFC3
ClassSelection: setRows(3)→rowCount==3,selectedIndex==0 / setSelected(2)→true,isSelected(2),index==2 /
                setSelected(5)→false,unchanged / setSelected(-1)→false,unchanged /
                setSelected(2) 再→false / setRows(1)→クランプ index==0,rowCount==1,isSelected(0) /
                setRows(0)→rowCount==0,index==-1,isSelected(0)==false
visibleStart: (-1)==0 / (5)==5 / (999)→8 / 5 行で (3)→0 / (0)==0
```

## 6. ホスト結果

```text
--- SUITE: ClassMenuRowsTests ---
ClassMenuRows Test Results
Total: 34 | Pass: 34 | Fail: 0
--- SUITE RESULT: ClassMenuRowsTests PASSED ---
--- SUITE: SkillsMenuRowsTests ---
SkillsMenuRows Test Results
Total: 52 | Pass: 52 | Fail: 0
--- SUITE RESULT: SkillsMenuRowsTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

## 7. 検証ゲート

```text
python3 scripts/precheck.py        -> precheck: OK (exit 0)
bash scripts/syntax_check_ui.sh    -> syntax_check_ui: OK (exit 0)
git diff --check                   -> exit 0
```

## 8. 未確認

- `firstVisibleRow(scrollTop)` は独立関数として**実装していない**。RE で接地できる
  スクロール→先頭行の写像は `visibleStart` が担う（§4）。`class_template` の
  `xscroll` = `listindex − ceil(user8/2) + 1`（`class_menu.xml` L504-512、user8=12 →
  `listindex − 5`）は「行を中央付近へ寄せるスクロール値」であり、先頭可視行とは別概念。
  `-1` 既定を「選択行に追従させる」挙動は RE に無いため実装していない `[未確定]`。
- `setRows` の範囲縮小時のクランプ先（末尾 `rowCount-1`）はモデル上の選択で、RE に
  対応する命令は無い（原典は再構築時に `[menu+0x3c]`=0 を設定するのみ、v692 §7）。
- 実機での表示（12 行スクロール・選択マーカー）は未確認 `[未確定]`。本スイートは純ロジックのみ。
