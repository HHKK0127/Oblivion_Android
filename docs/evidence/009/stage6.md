# #9 stage 6 — SkillsMenu / ClassMenu タップ→モデル コントローラ（純ロジック）

計測日: 2026-12-23。対象: `app/src/main/cpp/ui/skills_menu_controller.h` /
`app/src/main/cpp/ui/class_menu_controller.h`（ヘッダオンリー純ロジック）、
`app/src/main/cpp/tests/menu_controller_tests.{h,cpp}`（新スイート `MenuControllerTests`）、
`tools/host_tests/host_runner_main.cpp` / `tools/host_tests/run_host_tests.sh`（配線）。
UI 描画・`renderer.cpp`・`race_sex_panel*`・`chargen_*`・stage 1–5 ヘッダは触っていない。GL なし。

stage 1–5 の純ロジック（`skills_menu_rows.h` / `skills_menu_selection.h` /
`skills_menu_layout.h` / `class_menu_rows.h` / `class_menu_wizard.h`）を**再利用するだけ**で、
タップ（ローカル座標）を行 index に落とし、選択モデルへ委譲する合成層。新しい RE 事実は無い。

## 1. 接地（既存ヘッダの再利用）

```text
API / 定数                                  出所ヘッダ            根拠
-----------------------------------------  --------------------  ------------------------------
hitTestRow(localX, localY, rowCount)       skills_menu_layout.h  XML L529-535（w270/h55/y=listindex×55）
Selection::toggle(row)                     skills_menu_selection.h 0x5D5E50 が 0xFB1 を反転
requiredSelectionCount(mode)               skills_menu_selection.h v678 §7（mode0=7）、v692（特化1）
buildClassRowOrder(classes)                class_menu_rows.h     v716 §1（playable [class+0x60] bit0）+ name 昇順
ClassSelection::setSelected(index)         class_menu_rows.h     v692 §5（[menu+0x44] 単一選択）
kClassRowHeight / kClassRowWidth           class_menu_rows.h     class_menu.xml L478-491 / L107（50 / 250）
```

## 2. SkillsMenu コントローラ（`skills_menu_controller.h`）

- `Controller(RowMode mode = MajorSkills)` が `Selection` を 1 つ所有する。
- `setMode(mode)` は `Selection::setMode` へ委譲（行フラグを再構築＝選択リセット）。
- `rowCount()` / `requiredCount()` / `isComplete()` は `Selection` へ委譲。
- `selection()` は const / 非 const の両方を公開。
- `tapRow(localX, localY)` = `hitTestRow(localX, localY, rowCount())`。`row >= 0` なら
  `Selection::toggle(row)` を呼び true、`row < 0` は false（無変化）。
- 座標は pane ローカル（`skills_menu_layout.h` の doc に従い、画面点は `kListX`/`kListY` を引く）。
  スクロールオフセットはモデル化しない（`skills_menu_layout.h` の 未確認）。

## 3. ClassMenu コントローラ（`class_menu_controller.h`）

- `setClasses(classes)` = `order_ = buildClassRowOrder(classes)` の後
  `selection_.setRows(order_.size())`（`ClassSelection::setRows` が現在選択を範囲内にクランプ）。
- `rowCount()` / `selectedRow()` / `setSelectedRow(row)` は `ClassSelection` へ委譲。
- `selectedFormID(classes)` = 選択行 → `order_[row]` → `classes[index].formID`。選択なし・範囲外は 0。
- `hitTestRow(localX, localY)` = `localY / kClassRowHeight(50)`。`0 <= row < rowCount()` かつ
  `0 <= localX < kClassRowWidth(250)` のときだけ有効、外は -1。
- `tapRow(localX, localY)` = `hitTestRow` が `row >= 0` なら `setSelectedRow(row)` して true、外は false。
- **リスト原点は (0,0) に固定**。`class_list_window` の x/y は現行正典に無いため発明しない
  （未確認、§6）。

## 4. 新スイート `MenuControllerTests`（ピン 43 件）

SkillsMenu コントローラ（16 件）:

```text
Controller(MajorSkills) rowCount()==21 / requiredCount()==7 / 初期 isComplete()==false
tapRow(x=5, y=3*55+10) が true を返す / row 3 を選択（selection().isSelected(3)）
2 回目の tapRow が true を返す / row 3 を解除
tapRow x<0 / x>=270 / y<0 / y>=21*55 が false を返す
上記 4 つの外れタップで selectedRows() が不変
setMode(Specialization) -> rowCount()==3 / requiredCount()==1 / 選択リセット / row0 非選択
```

ClassMenu コントローラ（27 件）:

```text
setClasses(playable3 + 非playable1) -> rowCount()==3（フィルタ後）
rowCount() == buildClassRowOrder(classes).size()
各行の selectedFormID が buildClassRowOrder の行→entry 対応と一致（全行走査）
tapRow(x=5, y=1*50+5) が true / selectedRow()==1 / selectedFormID==order[1] の formID / ==0x102
tapRow x>=250 / y>=3*50 / y<0 / x<0 が false、selectedRow() 不変
hitTestRow(5,55)==1 / (5,49)==0 / (5,50)==1 / (249,5)==0 / (250,5)==-1 / (5,150)==-1
setSelectedRow(999)==false / (-1)==false / (2)==true / selectedRow()==2
空リスト: rowCount()==0 / selectedRow()==-1 / setClasses({}) 後も同値 / selectedFormID==0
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

--- SUITE: ClassMenuWizardTests ---
ClassMenuWizard Test Results
Total: 43 | Pass: 43 | Fail: 0
--- SUITE RESULT: ClassMenuWizardTests PASSED ---

--- SUITE: MenuControllerTests ---
MenuController Test Results
Total: 43 | Pass: 43 | Fail: 0
--- SUITE RESULT: MenuControllerTests PASSED ---

=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

## 6. 検証ゲート

```text
python3 scripts/precheck.py        -> precheck: OK (exit 0)
bash scripts/syntax_check_ui.sh    -> syntax_check_ui: OK (exit 0)
git diff --check                   -> exit 0
```

## 7. 未確認

- `class_list_window`（`class_menu.xml`）の `<x>`/`<y>` は現行正典（`tmp/re/v692_classmenu_rows.md`）
  に記載が無く、行ヒットテストの原点を接地できない。**原点を (0,0) 固定**として実装し、
  呼び手が list-local 座標を渡す前提にした（`class_menu_controller.h` の doc に明記）。`[未確定]`
- SkillsMenu / ClassMenu いずれも**スクロールオフセット**はモデル化しない（stage 4 の 未確認を継承）。
  可視行より下の行へのタップは、呼び手がスクロール分を座標に織り込む必要がある。`[未確定]`
- required-count の最大値強制は stage 2 の裁定どおり**行わない**（`skills_menu_selection.h` の
  Enforcement policy）。`[未確定]`
- 実機でのタップ挙動（選択マーカー描画・複数ページ遷移）は未確認。本スイートは純ロジックのみ。`[未確定]`
