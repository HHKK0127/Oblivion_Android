# #9 stage 5 — ClassMenu 作成ウィザード状態機械（純ロジック）

計測日: 2026-12-23。対象: `app/src/main/cpp/ui/class_menu_wizard.h`（ヘッダオンリー純ロジック）、
`app/src/main/cpp/tests/class_menu_wizard_tests.{h,cpp}`（新スイート `ClassMenuWizardTests`）。
`renderer.cpp`・`race_sex_panel*`・`chargen_*`・stage 1–4 ヘッダは触っていない。GL なし。

## 1. 根拠（RE 正典・行番号）

- `tmp/re/v1031_skillsmenu_wizard.md` §2: step は `[ClassMenu+0x58]`。コンストラクタ `0x596EF0` が
  `0x596F78 mov dword [esi+0x58], 0` で step=0。
- 同 §2: Create ボタン（イベント id5、`0x596FE0` 内部）は `0x59714C mov dword [esi+0x58], 1` を書き
  `0x597153 call 0x584740` を呼ぶ → `startWizard()`。
- 同 §2: ハンドラ `0x5976B0` は `0x59776A mov eax,[esi+0x58]; sub eax,1; cmp eax,4; ja return;
  jmp [eax*4+0x5978B8]`。jump table `0x5978B8` の 5 entry は step1..5。
  step1 = SkillsMenu mode 2（特化）/ step2 = mode 1（得意属性）/ step3 = mode 0（主要技能）/
  step4 = TextEditMenu `0x41B`（名前入力）/ step5 = 確認ダイアログ。step0 は jump table 外（`ja return`）。
- 同 §2: step1..3 の前後移動は SkillsMenu ハンドラ `0x5D5E50` が `[SkillsMenu+0x4C]`（`0x5D64E4` で
  保存した ClassMenu ポインタ）経由で行う。`param_2==4` または
  (`param_2==7 && GetTrait(0xfb7)==2.0`) なら `[ClassMenu+0x58] += 1`、それ以外は `-= 1`。
  step が 0 になったら `0x584390` を呼び選択値を `[ClassMenu+0x48 + mode*4]` に保存する。
- 同 §2: 名前入力の戻り経路（`0x5976B0`）は `[0xB3B738]` が非空なら `0x597761 add dword [esi+0x58], 1`、
  空なら `0x597767 add dword [esi+0x58], edi(-1)`。
- `tmp/re/v692_classmenu_rows.md`: ClassMenu = menu `0x406`、Create id5 / Done id4。

## 2. step 定数（`class_menu_wizard.h`）

```text
定数                        値  根拠
--------------------------  --  ------------------------------------------
kClassListStep              0   v1031 §2（ctor 0x596F78、jump table 外）
kSpecializationStep         1   v1031 §2（jump table[0] = 0x597780, mode 2）
kFavoredAttributesStep      2   v1031 §2（jump table[1] = 0x5977A2, mode 1）
kMajorSkillsStep            3   v1031 §2（jump table[2] = 0x5977C4, mode 0）
kNameStep                   4   v1031 §2（jump table[3] = 0x5977E5, TextEditMenu 0x41B）
kConfirmStep                5   v1031 §2（jump table[4] = 0x59781A, 確認ダイアログ）
```

## 3. API と接地

```text
API                        挙動                                    根拠
-------------------------  --------------------------------------  ------------------------------
step()                     現在 step                                [ClassMenu+0x58]
onClassList()              step==0                                 v1031 §2
onConfirm()                step==5                                 v1031 §2
startWizard()              step=1                                  0x59714C
advance()                  step+1、kConfirmStep でクランプ          add [esi+0x58],1（0x5D5E50/0x597761）
back()                     step-1、0 到達で true を返す             sub/`-= 1`（0x5D5E50）+ 0x584390 保存
stepForward(nextControl)   方向の接地プリミティブ（true=+1）        0x5D5E50 の単一ハンドラ
onNameEntered(nonEmpty)    step4: true→5 / false→3                 0x597761 +1 / 0x597767 -1
hasMode(step)              step1..3 のみ true                      jump table 1..3
modeForStep(step)          step1→Specialization / 2→Favored /       jump table 0x5978B8
                           3→MajorSkills
```

- `advance()` は「+1、5 でクランプ」の汎用モデル。`back()` は「-1、0 到達で `true`（呼び手が
  `0x584390` を呼び選択値を保存）」。
- `stepForward(bool nextControl)` は `0x5D5E50` の方向判定（`param==4` / `param==7 && trait==2.0` で
  +1、それ以外 -1）を 1 引数に畳んだ接地プリミティブ。`advance()`/`back()` はこの 2 分岐の caller。

## 4. 新スイート `ClassMenuWizardTests`（ピン 43 件）

```text
step 定数 6 件: kClassListStep==0 / kSpecializationStep==1 / kFavoredAttributesStep==2 /
               kMajorSkillsStep==3 / kNameStep==4 / kConfirmStep==5
初期状態 3 件: initial step()==0 / onClassList() / !onConfirm()
startWizard 2 件: step()==1 / !onClassList()
advance 7 件: 1->2 / 2->3 / 3->4 / 4->5（各 true）/ at 5 false / at 5 clamp 5 / onConfirm()
back 8 件: 5->4 / 4->3 / 3->2 / 2->1（各 false）/ 1->0 true / at 0 false / at 0 stays 0 /
           onClassList() after back
stepForward 3 件: (true) 1->2 / (false) 2->1 false / (false) 1->0 true
modeForStep+hasMode 9 件: mode(1)==Specialization / mode(2)==FavoredAttributes /
                          mode(3)==MajorSkills / hasMode(1,2,3) true / hasMode(0,4,5) false
onNameEntered 5 件: at 4 / (true) 4->5 / onConfirm() after / (false) 4->3 /
                    (true) at step1 no-op
```

## 5. ホスト結果

```text
--- SUITE: ClassMenuWizardTests ---
ClassMenuWizard Test Results
Total: 43 | Pass: 43 | Fail: 0
--- SUITE RESULT: ClassMenuWizardTests PASSED ---
--- SUITE: SkillsMenuRowsTests ---
SkillsMenuRows Test Results
Total: 52 | Pass: 52 | Fail: 0
--- SUITE: SkillsMenuLayoutTests ---
SkillsMenuLayout Test Results
Total: 32 | Pass: 32 | Fail: 0
--- SUITE: ClassMenuRowsTests ---
ClassMenuRows Test Results
Total: 34 | Pass: 34 | Fail: 0
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

## 6. 検証ゲート

```text
python3 scripts/precheck.py        -> precheck: OK (exit 0)
bash scripts/syntax_check_ui.sh    -> syntax_check_ui: OK (8 device-only TU(s)) (exit 0)
git diff --check                   -> exit 0
```

## 7. 未確認

- **`advance()` の 0→1**（v1031 §2）: Create ボタンは `0x59714C` で step=1 を直接書き（`startWizard()`）、
  `+= 1` の増分経路（`0x5D5E50`）は SkillsMenu が上がっている step1..3 でのみ走る。クラス一覧
  （step0）からの汎用 +1 は別途接地していない `[未確定]`。
- **`advance()` の 4→5**（v1031 §2）: 接地された 4→5 は名前入力経路 `onNameEntered(true)`
  （`0x597761 add [esi+0x58],1`）。step4 での汎用 +1 は便宜であり、別の canon 経路ではない `[未確定]`。
- **`param==4` と `param==7 && GetTrait(0xfb7)==2.0` の区別**（v1031 §2）: `0x5D5E50` の単一ハンドラが
  方向を決める。どの UI コントロールがどの param に対応するか、param7 の trait ゲート（`0xfb7==2.0`）が
  クラス作成ウィザードで到達可能かは canon で未解決。よって方向を `stepForward(bool nextControl)` に
  分離し、`advance()`/`back()` を接地された 2 分岐の caller とした。param の対応付け自体は `[未確定]`。
- **`modeForStep()` の step0/4/5**（v1031 §2）: これらに SkillsMenu mode は無い。戻り値
  `RowMode::MajorSkills` は sentinel であり、呼び手は必ず `hasMode()` でゲートすること `[未確定]`。
- 実機でのウィザード表示・遷移は未確認 `[未確定]`。本スイートは純ロジックのみ。
