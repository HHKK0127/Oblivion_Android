# #9 stage 4 — SkillsMenu リスト配置と行ヒットテスト（純ロジック）

計測日: 2026-12-23。対象: `app/src/main/cpp/ui/skills_menu_layout.h`（ヘッダオンリー純ロジック）、
`app/src/main/cpp/tests/skills_menu_layout_tests.{h,cpp}`（新スイート `SkillsMenuLayoutTests`）、
`tools/host_tests/host_runner_main.cpp` / `tools/host_tests/run_host_tests.sh`（配線）。
UI 描画・`renderer.cpp`・`race_sex_panel*`・`chargen_*`・`skills_menu_rows.h`・
`skills_menu_selection.h`・`class_menu_rows.h` は触っていない。

一次資料は**出荷 XML**（`tools/BSAFileExtractor/extracted/menus/chargen/skills_menu.xml`、
md5 `20339e75b1994a0c94ed08d217d65df5`）とし、`tmp/re/v678_skillsmenu_rows.md` と突合した。
両者は一致し、差異は無い。

## 1. 根拠（XML の生値・行番号）

- `skills_menu.xml` L104-110 `<rect name="skills_list_window">`:
  - L107 `<height> 550 </height>`
  - L108 `<width> 270 </width>`
  - L109 `<x> 10 </x>`
  - L110 `<y> 75 </y>`
- `skills_menu.xml` L112-126 `<rect name="skills_list_pane">`（行の親 = 行座標の原点）:
  - L117 `<width> <copy src="parent()" trait="width"/> </width>`（= window の 270）
  - L118 `<height> 10 </height>`
  - L119 `<x> 0 </x>`
  - L120-126 `<y>` = `0 − skills_list_scroll_bar.user7 × 55`（スクロール 1 行につき 55 px 上へ移動）
  - L138 コメント `list items are added here in code from the template`（行はこの pane に入る）
- `skills_menu.xml` L522-536 `<template name="skills_template">` → `<rect name="skills_template">`:
  - L524 `<id> 99 </id>`
  - L529 `<width> <copy src="parent()" trait="width"/> </width>`（= pane の 270）
  - L530 `<height> 55 </height>`
  - L531 `<x> 0 </x>`
  - L532-535 `<y>` = `me().listindex × 55`
- `skills_menu.xml` L63-100 `<image name="skills_list_scroll_bar">`:
  - L97 `<user8> 10 </user8>`、L97 コメント `How many items are visible at once`
  - L89-91 `<user2>` = `childcount − user8`（最大スクロール値）
- `tmp/re/v678_skillsmenu_rows.md` §4: 行 trait `0xFAA`=listindex（行 y の元）、`0xFB3`=user5=見出し。
  → 本ヘッダでは再定義しない（`ui/skills_menu_rows.h` の `kListIndexTrait` / `kHeadingTrait`）。

## 2. 配置定数（`skills_menu_layout.h`）

```text
項目                     値    根拠（XML 行）
----------------------  ----  ------------------------------------------
kRowHeight               55    L530 <height> 55 </height>
kRowWidth               270    L529 ← parent() = L117 ← parent() = L108
kRowStride               55    L534 <mult> 55 </mult>（y = listindex × 55）
kListX / kListY          10 / 75   L109 / L110
kListWidth/kListHeight  270 / 550  L108 / L107
kVisibleRows             10    L97 user8 = 10、かつ 550 / 55 = 10（python 検算、余り 0）
```

- `kRowStride == kRowHeight` のため**行間の隙間は無い**（行はリストを隙間なく敷き詰める）。
- v678 の行 rect（id99 / h55 / y = listindex×55 / w270）と一致。XML と v678 で**差異なし**。

## 3. 関数

- `rowTopY(row)` = `row × kRowStride` = `row × 55`（L532-535）。行の pane ローカル上端 y。
- `hitTestRow(localX, localY, rowCount)`: pane ローカル点を含む行 index、外側は `-1`。
  - `rowCount <= 0` → `-1`。
  - `localX < 0` または `localX >= kRowWidth(270)` → `-1`（L529）。
  - `localY < 0` → `-1`。
  - `row = floor(localY / 55)`。`row >= rowCount` → `-1`。
  - 行 rect 下端 = `rowTopY(row) + kRowHeight`。`localY >= 下端` → `-1`
    （`kRowStride == kRowHeight` のため SkillsMenu では発火しない。stride > height のメニュー向けの明示ガード）。

## 4. 新スイート `SkillsMenuLayoutTests`（ピン 32 件）

```text
kRowHeight==55 / kRowWidth==270 / kRowStride==55
kListX==10 / kListY==75 / kListWidth==270 / kListHeight==550
kVisibleRows==10 / kListHeight/kRowStride==kVisibleRows
rowTopY(0)==0 / rowTopY(1)==55 / rowTopY(4)==220 / rowTopY(20)==1100
hitTestRow(5,10,5)==0 / (5,175,5)==3 / (0,0,5)==0 / (269.9,10,5)==0
hitTestRow(5,54.9,5)==0 / (5,55,5)==1 / (5,219.9,5)==3 / (5,220,5)==4
kRowStride==kRowHeight（行間の隙間なし）
hitTestRow(-1,10,5)==-1 / (270,10,5)==-1 / (1000,10,5)==-1 / (5,-1,5)==-1
hitTestRow(5,10,0)==-1 / (5,10,-3)==-1
hitTestRow(5,275,5)==-1 / (5,1100,5)==-1 / (5,54,1)==0 / (5,55,1)==-1
```

## 5. ホスト結果

`OBLIVION_HOST_JOBS=8 OBLIVION_RUST_SKIP_BUILD=1 OBLIVION_RUST_DIR="$PWD/rust" \
OBLIVION_DATA_DIR="/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data" \
OBLIVION_ALLOW_WSL=1 bash tools/host_tests/run_host_tests.sh`

```text
--- SUITE: SkillsMenuRowsTests ---
SkillsMenuRows Test Results
Total: 52 | Pass: 52 | Fail: 0
--- SUITE RESULT: SkillsMenuRowsTests PASSED ---

--- SUITE: SkillsMenuLayoutTests ---
SkillsMenuLayout Test Results
Total: 32 | Pass: 32 | Fail: 0
--- SUITE RESULT: SkillsMenuLayoutTests PASSED ---

--- SUITE: ClassMenuRowsTests ---
ClassMenuRows Test Results
Total: 34 | Pass: 34 | Fail: 0
--- SUITE RESULT: ClassMenuRowsTests PASSED ---

=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

## 6. 検証ゲート

```text
python3 scripts/precheck.py        -> precheck: OK (exit 0)
bash scripts/syntax_check_ui.sh    -> syntax_check_ui: OK (exit 0)
git diff --check                   -> exit 0
```

## 7. 未確認

- `skills_list_pane` の `<height> 10 </height>`（L118）は window 高 550 と一致しない。
  `clips`/`clipwindow` 付きのクリップコンテナで、行 rect はこの pane の高さに依存しないため
  行配置には使わない（未モデル）。`[未確定]`
- スクロールのステップ（scroll bar `user3`/`user4`/`user9`、L92-98）と最大値
  `childcount − user8`（L89-91）はメニュースクリプト側の挙動で、純粋な行配置の事実ではない。
  接地できるのは pane の `y = −scroll × 55` のみ。**スクロール API は公開しない**。`[未確定]`
- 実機での表示（21 行スクロール・選択マーカー）は未確認 `[未確定]`。本スイートは純ロジックのみ。
