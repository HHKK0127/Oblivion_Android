# #9 stage 2 — SkillsMenu 選択モデル（純ロジック）

計測日: 2026-12-23。対象: `app/src/main/cpp/ui/skills_menu_selection.h`（ヘッダオンリー純ロジック）、
`app/src/main/cpp/tests/skills_menu_rows_tests.{h,cpp}`（ピン追加）。UI 描画・`renderer.cpp`・
`race_sex_panel*`・`chargen_*` は触っていない。

## 1. 根拠（RE 正典）

- `tmp/re/v678_skillsmenu_rows.md` §7: `[SkillsMenu+0x44]` = 選択必須数。mode 0 で `7`
  （`0x5D656A mov [esi+0x44],7`）、mode 1 で `2`（`0x5D6678 mov [esi+0x44],2`）。
- `tmp/re/v692_classmenu_rows.md`: クラス内訳 = **特化 + 得意属性 2 + 主要技能 7**（特化は単数 = 1）。
- `tmp/re/v1031_skillsmenu_wizard.md` §2: SkillsMenu ハンドラ `0x5D5E50` は行クリックで
  選択 trait をトグルし、確定時に「主要技能 7 件」「得意属性」を `[ClassMenu+0x60/+0x64]` 等へ保存。
- `tmp/re/v687_skill_value_column.md` §4: ハンドラ `0x5D5E50` が書く trait は
  **`0xFB0`(user2, AV 添字) / `0xFB1`(user3, selected トグル)** のみ（`fld1` / `fld [0xA379B4]`=2.0）。
- `tmp/re/v668_skillsmenu_scope.md` §3: mode は呼出側が所有（SkillsMenu 自身は `[obj+0x3C]` を書かない）。

## 2. 選択必須数（mode → 数）

```text
mode                       必須数  根拠
-------------------------  ------  ------------------------------------------
0 MajorSkills                 7    v678 §7（[obj+0x44]=7）
1 FavoredAttributes           2    v678 §7（[obj+0x44]=2）
2 Specialization              1    v692「特化 + 得意属性 2 + 主要技能 7」
3 BirthSign                   0    データ駆動リスト（必須数なし, v678 §1）
```

`requiredSelectionCount(mode)` がこの表を返す。`Selection::isComplete()` は
`selectedCount() == requiredCount()`。

## 3. 選択状態（行のトグル）

- 行の選択状態は trait `0xFB1`（user3）で、行 builder `FUN_005d6270` が `1.0` を書く（v678 §4）。
- 行クリックは SkillsMenu ハンドラ `0x5D5E50` がその行の `0xFB1` をトグルする（v687 §4）。
- `Selection::toggle(row)` はこの 1 行トグルをモデル化する。範囲外（`row<0` / `row>=rowCount()`）は
  変更せず `false` を返す。
- `setMode(mode)` は選択を全消去する（元実装は builder `0x5D6390` がページを丸ごと作り直す）。

## 4. 最大選択数の強制について（未確認 → 強制しない）

- RE 正典は「必須数を超える選択を原典が拒否する」ことを**確認していない**。
  - `[SkillsMenu+0x44]` に必須数（7/2）が入ることは v678 §7 で確定だが、この値と選択数を
    比較してクリックを弾く命令は正典中に見つかっていない。
  - ハンドラ `0x5D5E50` が書く trait は `0xFB0`/`0xFB1` のみで、上限比較・拒否の分岐は
    記述されていない（v687 §4）。
- したがって `toggle()` は**最大数を強制しない**（`requiredCount()` を超える追加も許可）。
  header 冒頭のコメントにこの方針と 未確認 の所在を明記した。
- この点は **未確認 `[未確定]`**。確定には「`0x5D5E50` に選択数と `[obj+0x44]` の比較分岐が
  無いことの実命令走査」または「実機で 7 件超選択が可能/不能であることの観測」が要る。
  ピンは推測を符号化しない（最大数ピンは置かない）。

## 5. 追加ピン（`SkillsMenuRowsTests`、既存 24 → 52）

```text
requiredSelectionCount: MajorSkills==7 / FavoredAttributes==2 / Specialization==1 / BirthSign==0
Selection(MajorSkills): rowCount()==21 / selectedCount()==0 / !isComplete()
toggle(3): true / selects row 3 / selectedCount()==1
toggle(3) 再度: true / deselects / selectedCount()==0
setMode: selectedCount()==0 / rowCount()==8 / mode() 追従
範囲外: toggle(-1)==false / no change / toggle(rowCount())==false / no change / isSelected(999)==false
isComplete: Specialization 0 で false → 1 で true / FavoredAttributes 1 で false → 2 で true /
            MajorSkills 6 で false → 7 で true
selectedRows(): 昇順（{0,7,20}）
```

## 6. ホスト結果

```text
--- SUITE: SkillsMenuRowsTests ---
SkillsMenuRows Test Results
Total: 52 | Pass: 52 | Fail: 0
--- SUITE RESULT: SkillsMenuRowsTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

## 7. 検証ゲート

```text
python3 scripts/precheck.py        -> precheck: OK (exit 0)
bash scripts/syntax_check_ui.sh    -> syntax_check_ui: OK (8 device-only TU(s)) (exit 0)
git diff --check                   -> exit 0
```

## 8. 未確認

- 最大選択数の強制の有無（§4）は未確認 `[未確定]`。本モデルは強制しない。
- `toggle()` の「状態が変わったか」の戻り値は、最大数を強制しない現状では範囲内なら常に `true`。
  上限強制が RE で確認できたら、上限到達時の追加 `toggle` を `false` に変える余地がある（未確認）。
