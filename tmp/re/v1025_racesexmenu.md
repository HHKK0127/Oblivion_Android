id: v1025
title: v1025 — RaceSexMenu 三点の整理（#23 説明文・#24 Random/Reset・#27 tile 木実測の環境待ち）
claim: #23 の Race 説明文は RACE の DESC サブレコード（0x43534544）が供給元で、0x5C7BA0 が pane [0xB38F78]('Race') × tile [0xB38FB0]('Race Description') = text id 212 の user6(0xFB4) へ SetString（DESC 無しは ' '）する。見出し GMST sRaceDescription は別用途。種族変更時の 0x5C7BA0 再充填で更新される（v660 §C / v663 §C1）。#24 の Random 本体は 0x5C9CD0、Reset 本体は 0x5C9C70 で、Random は CRT rand()（MSVC LCG 0x9859DD、[0,32767]）から value=rand()/32767 を各スライダーへ書き user3(0xFB1) を (Main,Age)/(Main,Complexion) に3連書きする。Reset は 0x521E40→0x5538D0→0x5528F0→0x552880 で全モーフを 0.0 に戻す。確認ダイアログ FUN_00579C10 は Yes 判定 0x578D70()==2、No/キャンセルはフラグ解除のみで状態不変（v660 §A / v663 §A1-A2 / v664）。#27 の tile 木 user* 実値は Windows 稼働中 Oblivion.exe の ReadProcessMemory が必要で、Android エミュレータでは代替不能。既存 dump e32d866… は objdump_text.txt（静的逆アセンブリ）で実行時メモリを含まない。現在環境待ち（blocked）で、u47_1.py と runbook を準備済み、実測未実施。
status: confirmed
kind: 部分確定
targets: 0x5c7ba0, 0x5c3440, 0xb38f78, 0xb38fb0, 0xfb4, 0x5c9cd0, 0x5c9c70, 0x579c10, 0x5c9fc0, 0x5c9f70, 0x9859dd, 0x5273a0, 0x521e40, 0x5538d0, 0x5528f0, 0x552880, 0xb13970, 0xb13974, 0xb1397a, 0xb1397c
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-19
split: none

# v1025 — RaceSexMenu 三点（RE レーン依頼 #23 / #24 / #27）

対象: `/mnt/d/re/Oblivion.exe` v1.2.0.416（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。read-only。既存裁定 v660 / v663 / v664 と port 実装を確認し、未解消の #27 を環境待ちとして分離した。

## 1. #23 Race ページ説明文（選択種族の DESC）

**[確定(命令)]**（v660 §C、v663 §C1 の確認）

- 供給元は ESM の **RACE レコードの `DESC` サブレコード**（`0x43534544`）。GMST の見出し `sRaceDescription` は項目見出し用で、本文の供給元ではない。
- 書手は `0x5C7BA0`: `0x43534544`（`DESC`）を取得し、`[0xB38FB0]`（tile 「Race Description」）を引いて `0x5C3440` 経由で `SetString(0xFB4, desc)` を実行する。`DESC` が無い場合は `0xA36430`（`" "`）を入れる。
- 受け先は pane `[0xB38F78]`（`"Race"`）× tile `[0xB38FB0]`（`"Race Description"`）＝ Race ページの text **id 212**（builder `0x5CA60B` が同 tile で生成）。race 名は別 tile（`{[0xB38F78],[0xB38F70]}`）で、DESC とは別。
- 更新タイミングは種族変更時の `0x5C7BA0` 再充填。port 実装では `esm_reader.cpp:2436` が RACE `DESC` を `race.description` へ読み、`RaceSexPanel::selectedRaceDescription()` と `race_sex_panel_instantiator.cpp:301` が `RACE_DESC_ID` のテキストへ `setText` する。
- 既存出力: `tmp/re/v660_random_reset_eyes_race_ruling.md` §C、`tmp/re/v663_random_reset_impl_ruling.md` §C1。

## 2. #24 RaceSexMenu の Random / Reset 実行本体

**[確定(命令)]**（v660 §A、v663 §A1-A2、v664 の確認）

- 確認ダイアログは汎用 `FUN_00579C10`（message_menu.xml）。コールバック `0x5C9FC0`（Random）/`0x5C9F70`（Reset）は `0x578D70()==2`（Yes）のときだけ実行本体 `0x5C9CD0`（Random）/`0x5C9C70`（Reset）へ jmp し、それ以外はフラグ `[0xB3B4C8]`/`[0xB3B4C9]` を 0 に戻して return する（キャンセル時は状態不変）。
- **Random 本体 `0x5C9CD0`**: 触る trait は `0xFB1`（user3）のみで、`(Main, Age)` と `(Main, Complexion)` の 2 tile に各 3 回書く（sentinel `[0xA6D2D8]` → 算出値 → `0.0` の順、最終 0.0）。顔モーフ軸 `0xFB5` 等への直接書込はない。乱数源は CRT `rand()` の MSVC LCG（`0x9859DD`: `seed = seed*214013 + 2531011; (seed>>16)&0x7FFF`）で `[0,32767]`。`0x5273A0` で `raw = rand()/32767*50 + 15` を `[15,65]` に clamp し、`value = (raw-15)/50 ∈ [0,1]` とする。スライダー値はこの `value` を全スライダー（builder 順）へ書く。
- **Reset 本体 `0x5C9C70`**: trait は書かず、`0x521E40(player actor)` → `0x5C91E0(base)` → `0x5C7BA0(base, 0)` へ委譲。`0x521E40` は `0x5538D0`（`[0xB39B80]+8` のグローバル・モーフテンプレート）→ `0x5528F0(src=テンプレート, dest=actor)` → `0x552880(actor)` の順で、`0x552880` が 3 群 50/30/50＝130 個の値配列を `0.0` に初期化する。最終状態は全スライダー/全モーフ `0.0`（ページ非依存）。`-2.0` は Reset 経路に存在しない。
- ダイアログ文字列は GameSetting `sRandomizeFace` の既定値 `"Randomize face?"`（`[0xB39450]`）と `sResetFace` の既定値 `"Reset face?"`（`[0xB39448]`）。ボタンは message_menu.xml の `button_1..button_10`＝id 4..13、コールバック規約 `al==2` が Yes。
- port 実装: commit `43af438d`（doRandom/doReset/handleRandom/handleReset/rngNext）、`2fb59854`/`a865411b`（armed 順序・No 再確認・GameSetting 既定値）。`RaceSexPanelTests` に Random/Reset/armed/No/seed 再現/Reset/Eyes リセットのテストがある。
- 既存出力: `tmp/re/v660_random_reset_eyes_race_ruling.md` §A、`tmp/re/v663_random_reset_impl_ruling.md` §A1-A2、`tmp/re/v664_label_color_and_scale.md`。

## 3. #27 RaceSexMenu tile 木の実行時 user* 実値（未実施・blocked）

**[未確定] / 環境待ち**

- 依頼内容は、稼働中の原作 `Oblivion.exe` プロセスの `g_TileMenuArray`（`0x00B13970`）から `RaceSexMenu`（menuId `0x40C`、index `0x40C-0x3E9=35`）の tile 木を DFS 走査し、各 tile の全 trait（特に `user7=0xFB5` / `user8=0xFB6`）を `tmp/re/v1025_tiles.tsv` に採取すること（v612 §8 / v613 §8 / v614 §7）。
- **Android エミュレータ `emulator-5554` では代替できない**: エミュレータ上に存在するのは Android 版アプリのプロセスであり、原作 `Oblivion.exe` のプロセス・メモリ（`g_TileMenuArray` を含む 32-bit アドレス空間）は存在しない。実測には Windows 側で `Oblivion.exe` を起動した状態での `ReadProcessMemory` が必要。
- **既存 dump の確認**: `e32d8669108dab85c334ce1a8d6f9f7c` は `D:\re\objdump_text.txt`（112,544,890 B、2,278,001 行）の md5 であり、**静的逆アセンブリのテキスト**であって実行時メモリのスナップショットではない。静的には `g_TileMenuArray` の data ptr は 0（v612 §8 / v613 §8）なので、この dump から tile 木を引くことはできない。
- 現在 Windows 側に起動中の `Oblivion.exe` は無く、本タスクは **blocked**。準備済み:
  - `tmp/re/u47_1.py` — 仕様から再構築した `--pid` 走査 probe（実行は未実施。`--pid` なしの静的モードのみ可能）。全 trait dump、`USER{userN}` フラグ、未知 trait は `0xXXXX`、子リスト差分 STOP、null slot / index 範囲 / trait 0 警告を実装。
  - `tmp/re/u47_runbook.md` — Windows での起動手順・PID 取得・実行コマンド・検証条件・失敗時 STOP・代替（`Menu::RegisterTile 0x584880` ブレークポイント）。
- 未実施のため `tmp/re/v1025_tiles.tsv` は未生成。Windows で `Oblivion.exe` を起動できるセッションができたら `u47_1.py --pid <PID> --menu-id 0x40C` を実行し、本ファイル §3 と tsumugi `#27` を更新する。

## 4. 未確定

- #27 の実測値（`tmp/re/v1025_tiles.tsv`）は上記環境待ちで未取得。XML 既定値や builder からの静的推定で代替しない（依頼の趣旨は原作の実行時実値採取）。
- #27 の `Menu::RegisterTile 0x584880` ブレークポイント代替は未実装・未実施。
- #23 / #24 は既存裁定と port 実装で解消済みで、追加の未確定はない。
