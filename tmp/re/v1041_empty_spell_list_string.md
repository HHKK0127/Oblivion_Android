id: v1041
title: v1041 — #263 空の呪文リスト（MagicMenu 0 件）に原作文言は無い
claim: 原作 MagicMenu の空リスト（spell 0 件）に専用文言は無い。magic_menu.xml に空リスト用 text 要素は無く、一覧再構築 FUN_005b2b70 は共通前置 0x5B2E13–0x5B2E67 でヘッダ位置 user1..user4 を -2.0（0xA53954）にし、0 件分岐（0x5B2ED2/0x5B2EF0 → 0x5B3639）では user0 を -1.0 に設定するだけで、user6 への "%s: %0.0f%%"（0x5B370C/0x5B3711、呪文効果率）を書く。空リスト文言の SetString は無い。EXE 全域に "no spell(s)" / "spell(s) known" / "known spell(s)" / "no magic" / "empty spell" の大文字小文字無視検索 0、GMST の該当文字列なし（"no effect" は無関係な 2 件のみ）、menus/strings.xml と全抽出 XML に該当なし。よって port の "No spells known"（spell_selection_panel.cpp:61 と ui_spellbook.cpp:203）は原作に無い仮テキストであり、原作準拠を主張せず現行維持する。
status: confirmed
kind: 確定
targets: 0x5B2B70, 0x5B3639, 0xA53954, 0xA690E0, 0xFB4, 0xFB5
evidence: 確定(命令), 確定(文字列), 確定(XML), 確定(データ)
created: 2026-12-24
split: none

# v1041 — #263 空の呪文リストの原作文言（negative）

計測日: 2026-12-24。read-only 解析。`app/`・`rust/` 非編集。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
対象 XML/データ: `tools/BSAFileExtractor/extracted/menus/main/magic_menu.xml`、`menus/strings.xml`、`docs/data/gmst_names.tsv`、`docs/evidence/259/README.md`。
参照: `tmp/re/v871_ad_hud_magic.md`（MagicMenu 一覧再構築 0 件時の空化）、`docs/evidence/259/README.md`（port の仮テキスト）。

## 1. XML 側に空リスト文言が無い

- `magic_menu.xml` の本文 text 要素は固定見出し（`_greaterpower`/`_lesserpower`/`_spells`/`_scrolls`）と各項目テンプレート `magic_item` のみ。空リスト時に出す専用 text や string 要素は無い。
- 一覧本体 `magic_list_contents`（:957-972）は code が template item を挿入する container で、0 件時の代替表示を持たない。
- `menus/strings.xml` に空リスト系 token は 0 件。全抽出 XML への grep `no spell|spells known|known spell|no magic` = 0 件。

## 2. EXE 側（MagicMenu 一覧再構築の 0 件経路）

`MagicMenu` 一覧再構築 `FUN_005b2b70`（`0x5B2B70`）:

- 冒頭で spellbook `0x5E02E0()+0x58` を callback `0x5B27A0` で走査し inventory の scroll 可能 BOOK を追加する（v871）。0 件なら登録リストは空のまま。
- **共通前置（0x5B2E10–0x5B2E67）**: `_DAT_00a53954` = **-2.0** を `user1..user4`（`0xFAF..0xFB2`）へ SetFloat（`0x5B2E13`〜`0x5B2E67`）。0 件経路に固有の処理ではない。
- **0 件分岐**: `0x5B2ED2` / `0x5B2EF0` の `je 0x5B3639` → `0x5B3639`–`0x5B3658` は `[esp+0x44]-1`（空時 `[esp+0x44]=0`）を `0xFAE`（user0）へ SetFloat → **-1.0**。空リスト文言の設定は無い。
- **user6 書込**: `0x5B370C`（`push 0xFB4`）/ `0x5B3711`（`call 0x58CED0`）が `0x402E30` の整形結果 `"%s: %0.0f%%"`（format 文字列 `0xA6C9D0`）を書く。`magic_menu.xml:280-291` の `magic_effectivness`（`MagicMenu.user6`）の常設呪文効果率表示で、空リスト文言ではない。
- ヘッダ表示: `magic_greater_header`（`user1 != user2`）/`lesser`（`user2 != user3`）/`spells`（`user3 != user4`）は全て -2.0 で等しいため `neq` 偽で非表示。`magic_scrolls_header` の可視条件は `user4 != user5` で、`user4=-2.0`・`user5=0`（一覧件数）のため条件は真だが、`y = user4 * 81 = -162` で画面外になる。
- 正常経路でも文字列設定は項目生成時の `"%s\\%s"`（"Icons" パス合成）と上記効果率のみ（v871: 0x5B2B70 内の文字列 push は `%s\\%s` / `Icons` / `%s: %0.0f%%`）。空リスト用の `SetString` は存在しない。

## 3. 文字列・GMST の全域検索（negative）

```text
EXE バイナリ regex (case-insensitive):
  no\s+spells?      0 件
  spells?\s+known   0 件
  known\s+spells?   0 件
  no\s+magic        0 件
  empty\s+spell     0 件

docs/data/gmst_names.tsv（ESM GMST 全数）:
  no spell / spells known / known spell / no magic / empty spell / don't know / learned no = 0 件
  "no effect" は 2 件（:1530 sIngredientFail " Ingredient had no effect." /
  :1964 sNormalWeaponsResisted "Your attack has no effect."）だが空スペル一覧とは無関係
  sMagic* は cast エラー・型名・効果説明用のみ（sMagicCastInsufficientMagicka 等）
```

- 呪文 0 件で cast を押した場合も `0x67282A: je 0x672939` で無言 return（v871）。呪文 0 件専用メッセージはゲーム内に存在しない。

## 4. port への裁定

- `spell_selection_panel.cpp:61` の `kEmptyLabel = "No spells known"`、`ui_spellbook.cpp:203` の同文字列は**原作に存在しない port 固有の仮テキスト**。
- 受入条件の「原作に文言が無いと確定した場合は現行仮テキストを維持」に従い、**両箇所とも現行のまま維持**（削除・別文言への差し替えはしない）。コメントに「原作に空リスト文言なし（v1041）」を追記するかは作製レーンの任意判断。
- 原作の空 MagicMenu は空の一覧領域＋効果率表示のみで、専用メッセージは出さない。厳密な原作準拠を優先するなら空文言を消す選択肢もあるが、本チケットの裁定は現状維持。

## 5. 判定

| 条件 | 判定 | 根拠 |
|---|---|---|
| 1 原作 XML に空リスト文言がある | なし（negative） | §1（magic_menu.xml/strings.xml） |
| 2 EXE の 0 件経路が文言を書く | なし（negative） | §2（0x5B2B70 / 0x5B3639 / 0x5B370C） |
| 3 EXE 全域・GMST に空リスト文言がある | なし（negative） | §3（regex 0、GMST 該当 0） |
| 4 仮テキストの扱いを裁定 | 現行維持 | §4 |

## 6. 未確認

- 実機での空 MagicMenu 表示は未撮影（静的解析のみ）。ただし `magic_menu.xml` と 0 件経路の命令列に表示文言が無いことは上記で確定。
- port の `ui_spellbook.cpp` は port 独自画面で原作に対応物なし。文言維持の是非は作製レーン判断。
