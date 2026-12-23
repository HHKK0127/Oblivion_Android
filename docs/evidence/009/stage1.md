# #9 stage 1 — SkillsMenu 行モデル（純ロジック）と行テンプレート名解決

計測日: 2026-12-23。対象: `app/src/main/cpp/ui/skills_menu_rows.h`（ヘッダオンリー純ロジック）、
`app/src/main/cpp/tests/skills_menu_rows_tests.{h,cpp}`。UI 描画・`renderer.cpp`・
`race_sex_panel*` は触っていない。

## 1. 根拠（RE 正典）

- `tmp/re/v678_skillsmenu_rows.md` §1（行生成ループ）・§2（AV 添字変換）・§4（行 trait）・§5（行集合）。
- `tmp/re/v1031_skillsmenu_wizard.md` §1（行テンプレート名不一致と人間裁定）。
- `tmp/re/v668_skillsmenu_scope.md`（SkillsMenu = menu `0x408`、mode は呼出側が所有）。

## 2. 行集合（mode → 行数・AV 添字）

SkillsMenu builder `FUN_005d6390`（`0x5D6390`）は第 2 引数 mode（`[SkillsMenu+0x3C]`）で行集合を切り替える。

```text
mode                       行数   行 index → AV 添字             根拠
-------------------------  ----  -----------------------------  ----------------
0 MajorSkills              21    0x0C + i（0x0C..0x20）         v678 §1/§2
1 FavoredAttributes         8    i（0x00..0x07）                v678 §1/§2
2 Specialization            3    AV なし（固定 3 行）            v678 §1
3 BirthSign                 0    データ駆動（[0xB33A98]+0x8C）   v678 §1
```

- AV 添字は `FUN_00565be0(kind,i)` の jump table `0x565C30`（kind2 = `+0x0C`、kind0 = `+0x00`）。
  範囲外は `-1` を返す（`avIndexForRow`）。
- 特化 3 行のラベルは GMST `sCombatName`/`sMagicName`/`sStealthName` の既定値
  Combat / Magic / Stealth（v1031 §5 U-3）。

## 3. 行 trait（`FUN_005d6270` が書く、v678 §4）

```text
trait  ID     XML 名      意味
-----  -----  ----------  --------------------------------
0xFAA  listindex          行 index（menu.child_count - 1）
0xFAF  user1              ラベル名（原文字列）
0xFB0  user2              AV 添字（arg2）
0xFB1  user3              selected（1.0）
0xFB3  user5              見出し GMST
```

## 4. 行テンプレート名の裁定（v1031 §1）

- 出荷 EXE の行 builder は `0xA6D758` = **`chargen_skill_template`** を引く（`0x5D6295 push 0xA6D758`）。
- 出荷 `skills_menu.xml` が登録するのは **`skills_template`** のみ（`<template name="skills_template">`）。
- `0x585410` はテンプレート列を `strcmp`（`0x98262d`）完全一致で正引きし、無ければ 0 を返す。
  静的には別名登録経路が無く、shipped データでは行 tile が実体化されない。
- 人間裁定（2026-12-23）: **`skills_template` を primary、`chargen_skill_template` を fallback**
  （両名対応）。`resolveRowTemplateName(has)` が登録済みの最初の名前を返し、どちらも無ければ `""`。
- 「どちらの名前を使ったか」のログ行は stage 2（stage 1 は名前を返すのみ）。

## 5. ホスト結果

`tools/host_tests/run_host_tests.sh` に新スイート `SkillsMenuRowsTests` を配線（`SOURCES` に
`skills_menu_rows_tests.cpp`、`host_runner_main.cpp` に include と `runSuite` 呼出）。

```text
--- SUITE: SkillsMenuRowsTests ---
SkillsMenuRows Test Results
Total: 24 | Pass: 24 | Fail: 0
--- SUITE RESULT: SkillsMenuRowsTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===
```

ピン（全 PASS）: 行数 4 種（21/8/3/0）、AV 添字 7 種（`0x0C`/`0x20`/`-1`/`0`/`7`/`-1`/`-1`）、
特化ラベル 4 種（Combat/Magic/Stealth/空）、テンプレート名解決 4 種（primary のみ／fallback のみ／
どちらも無し／両方あり→primary）、trait 定数 5 種。

## 6. 検証ゲート

```text
python3 scripts/precheck.py        -> precheck: OK (exit 0)
bash scripts/syntax_check_ui.sh    -> syntax_check_ui: OK (8 device-only TU(s))
git diff --check                   -> exit 0
```

## 7. 未確認

- 出荷データでの SkillsMenu 表示結果（static mismatch が実機でどう見えるか）は未実行 `[未確定]`。
- `chargen_skill_template` fallback は shipped データで発火しない（BSA/XML に 0 件、EXE の
  `skills_template` 参照も 0 件）。fallback 経路はピンのみで担保し、実データでは未検証。
- mode 2/3 のラベル実値は `.data` 実行時充填で静的取得不能（v678 U-2/U-3 継続）。

## 8. 環境上の注意（ゲート実行）

- ブランチ基点は master `b63cb988` で作られたが、実行時点の `origin/master` は `c3bb079e`
  （`787eea1d` docs/data 再生成＋`3fb0ab63` 件数テスト更新＋`c3bb079e` precheck）。
  data TSV ゲートは `c3bb079e` を含めて初めて緑になるため、基点を `origin/master` へ
  早送りした（作業ツリーの差分は不変）。
- 受理コマンドの `OBLIVION_RUST_DIR=/mnt/c/.../Oblivion_Android/rust` のホスト Rust
  アーカイブは `nif_sample_bspline_comp_transform_keys`（`rust/crates/nif-ffi/src/lib.rs:2455`）
  を持たず stale で、`nif_parser.cpp` のリンクが `undefined reference` で落ちた（本変更と無関係）。
  ワークツリー内 `rust/` で `scripts/build_host_rust.sh` を回してホストアーカイブを作り直し、
  `OBLIVION_RUST_DIR="$PWD/rust"` で実行して ALL GREEN を確認した。
