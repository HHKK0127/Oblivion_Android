id: v1037
title: v1037 — #252 SpellSelectMenu（原作 MagicMenu 0x3FE）の仕様 4 点確定: menu id・layout XML・item 供給元・cast 呼び先
claim: 原作に SpellSelectMenu というクラス/文字列は無く（exe 内 'SpellSelectMenu' 0 件）、ポートの SpellSelect 相当は MagicMenu（menu id 0x3FE = 1022、vtable 0xA6C974、slot13 の 0x5B1F60 が 0x3FE を返す）である。layout XML は文字列 0xA6CA2C の Data\Menus\Main\magic_menu.xml を 0x5B3760 が読み込む（root id == 0x3FE 検証）。item 供給元は (a) player の MagicCaster spellbook（0x5E02E0(player,0)+0x58）を callback 0x5B2430 付き 0x5B27A0 で走査して known spell/power を分類追加し、(b) inventory を 0x4D8950/0x4D88F0 で走査して TESObjectBOOK（0xB084F0）のうち byte[+0x88]&1 かつ dword[+0x64]!=0 を追加する。equipped は供給元ではなく選択/装備判定で使うだけ（0x65D4A0/0x664700）。0x548030 系の cost フィルタは一覧再構築 0x5B2B70 では呼ばれない（exe 全体の E8 caller は 0x663CF5 の 1 件のみ、abs dword 参照 0 件）。MagicMenu 自身は cast せず、item click 0x5B3990 は 0x664700 で装備するだけ。cast の実体は Cast キー経路 0x6728FC → 0x699190、および準備済み item [player+0x628] 経路 0x6728B9 → Actor vt+0x2D0。
status: confirmed
kind: 部分確定
targets: 0x3FE, 0xA6C974, 0x5B1F60, 0xA6CA2C, 0x5B3760, 0x5B2B70, 0x5B2430, 0x5B27A0, 0x5B3990, 0x5E02E0, 0x4D8950, 0x4D88F0, 0x548030, 0x663CF5, 0xB084F0, 0xB03248, 0x699190, 0x6728FC, 0x6728B9, 0x664700, 0x65D4A0
evidence: 確定(命令), 確定(文字列), 確定(データ), 部分確定
created: 2026-12-24
split: none

# v1037 — #252 SpellSelectMenu の原作仕様（4 点限定）

計測日: 2026-12-24。read-only 解析。`app/`・`rust/` は編集していない。範囲は 4 点（menu id / layout XML / item 供給元 / cast 呼び先）に限定し、layout 全 trait には広げない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
参照: `tmp/re/x004_spell_870.md`（旧解析の再確認元）、`docs/RE_EXE_REPORT.md`（MagicMenu 節・menu 表）、`tmp/re/v544_menu_classes_ruling.md`、`tmp/re/v163_gt_slot_semantics.md`（TD 名: `0xB03248=TESBoundObject`, `0xB084F0=TESObjectBOOK`）。

## 1. menu id — **1022 (0x3FE) / MagicMenu**

- `0x5B1F60`: `b8 fe 03 00 00; c3`（`mov eax,0x3fe; ret`）。
- `0xA6C974`（MagicMenu vtable）の slot 13 (`0xA6C9A8`) が `0x5B1F60`、slot 3 (`0xA6C980`) が `0x5B3990`。vtable ref は `0x5B1F2E` / `0x5B1F9D`（ctor 側）。
- `0x5B2B70`（一覧再構築）冒頭 `0x5B2BB0: push 0x3fe; call 0x589b70` で MagicMenu を取得。`0x5B3760` も `0x5B3761: push 0x3fe; call 0x589b70`。
- exe 内の `SpellSelectMenu` 文字列・クラスは 0 件。原典の名称は **MagicMenu**（`MagicMenu` 文字列 2 件）。

## 2. layout XML — **`Data\Menus\Main\magic_menu.xml`**

- exe 文字列 `0xA6CA2C` = `Data\Menus\Main\magic_menu.xml`（実読）。
- `FUN_005B3760` 内: `0x5B3798: push 0xA6CA2C; call 0x590420`、`0x5B37AE: push 0xA6CA2C; push edi; call 0x584670`。読み込み後 `0x5B37C5: vtable+0x34`（ウィンドウ ID 取得）→ `0x5B37CC: cmp eax,0x3fe; jne 0x5B396f` で root ID を検証。
- BSA 内の実体パスは `menus/main/magic_menu.xml`（`docs/RE_EXE_REPORT.md:5664` の表は `Data\Menus\Main\magic_menu.xml`、`tmp/re/v797_user_traits.md` は `main/magic_menu.xml`）。MagicMenu の XML であり HUDMainMenu の XML ではない。

## 3. item 供給元 — **known spellbook 走査 + inventory の scroll 相当 BOOK 走査（equipped は供給元でない）**

`0x5B2B70` の一覧再構築を実読:

1. **known spells / powers（spellbook）**: `0x5B2C5B: call 0x5E02E0`（MagicCaster 取得）→ `0x5B2C60: add eax,0x58`（spellbook リスト）→ `0x5B2C63: push 0x5B2430; mov ecx,eax; call 0x5B27A0`。
   - callback `0x5B2430` は spell の vtable+0x18（種別）を読んで分類文字を付与する。`[0xB3B404]` bit7=0 の分岐 (`0x5B2496..0x5B24E1`) と low7!=0 の分岐 (`0x5B2670..`) は 2→`'A'`, 3→`'B'`, 0/5→`'C'`, 6→`'D'`, その他→`'E'`。bit7=1 の分岐 (`0x5B256B..0x5B25B6`) は 2→`'E'`, 3→`'D'`, 0/5→`'C'`, 6→`'B'`, その他→`'A'`。MagicMenu XML の greater/lesser/spells ヘッダ分類と対応する。
   - `0x5B27A0` は spellbook のリンクリストを数えて配列化し、引数で受けた callback `0x5B2430` を `0x5B280F-0x5B2817: push [ebp+8]; ... call 0x506F00` で渡して走査する。
2. **inventory の scroll 枠**: `0x5B2C7D: call 0x4D8950(player,0)` の件数分、`0x5B2C9E: call 0x4D88F0(player,index,0)` で entry 取得。`entry+8` の form を `0x5B2CBD: call 0x9832E6(form,0,&0xB03248,&0xB084F0,0)` で TESBoundObject→TESObjectBOOK にキャストし、`0x5B2CCD: test byte [eax+0x88],0x1` と `0x5B2CDA: cmp dword [eax+0x64],0` が両方成立したものだけ `0x5B2D58: call 0x589640` で一覧追加（`0x5B2D53` は `mov ecx,0xb1435c`）。
3. **equipped は供給元ではない**: `0x5B2B70` の一覧生成は `[player+0x624]`（装備中スペル）を供給リストとして走査しない。`0x65D4A0` は一覧側でも `0x5B30CE: call 0x65D4A0`（現在装備との比較 `cmp esi,eax` でハイライト判定）に使われ、`0x5B32DB: call 0x65D4C0` も呼ばれる。MagicMenu item click 側でも `0x5B3C62: call 0x65D4A0` で装備比較し、`0x664700` は `0x5B3C92` で選択 item を装備するために呼ばれる。spellbook (known) と inventory scroll が 2 つの supply、powers は spellbook 側の type 分類に含まれる。
4. **`0x548030` 系フィルタは無し（negative）**:
   - `0x548030` への E8 caller は `0x663CF5` の 1 件のみ（exe 全体 E8 スキャン）。`0x5B2B70` 内は 0 件。
   - `0x548030` の abs dword 参照は 0 件（関数ポインタ経由の呼出しもなし）。同関数は浮動小数演算と `0x985B70` 呼出しからなる別系統（cost 計算系）で、MagicMenu 一覧供給には使われない。

## 4. cast 呼び先 — **MagicMenu は cast しない。Cast は Cast キー経路（0x699190 / Actor vt+0x2D0）**

- **MagicMenu item click `0x5B3990`** の実命令:
  - `0x5B3C62: call 0x65D4A0`（現在の装備/準備対象との比較）、`0x5B3C84: push 0; 0x5B3C86: call 0x664850(player,0)`（準備スロット [player+0x628] クリア）、`0x5B3BD1..D8: call 0x664850(player, リスト要素)`（リスト要素 eax を push）、`0x5B3C92: call 0x664700(player,item)`（装備：`[player+0x624]` へ設定）。cast 関数への直接 call は無い。
  - `0x699190` の E8 caller 13 箇所（0x5020D6/0x50212F/0x514942/0x5E4496/0x601439/0x6033F2/0x6174C2/0x62B3F3/0x62B539/0x634FAE/0x64AE06/0x64D786/0x6728FC）に `0x5Bxxxx` は含まれない。
- **Cast キー経路（player 入力更新）**:
  - action 7（`sUActnCast`、既定 C=0x2E）の押下を `0x672845: push 1; push 7; call 0x403520` で判定（`0x4039BD` の既定キー表 index 7 = 0x2E。x004 F1a）。
  - `0x6728A2: mov eax,[player+0x628]` が非 0 なら `0x6728B1: mov eax,[Actor vt+0x2D0]; 0x6728B9: call eax`（準備済み item の詠唱）。
  - 準備済みが無い場合は `0x6728F4: call 0x65D4A0`（現在選択 item 取得）→ `0x6728FC: call 0x699190`（MagicCaster の詠唱実体）。
- したがって「SpellSelectMenu で選択した spell を cast する呼び先」は、メニュー内の関数ではなく **Cast キー入力の `0x699190`**（準備スロットがある場合は Actor vtable+0x2D0）である。

## 5. 検証

- exe 検索: `SpellSelectMenu` = 0 件、`MagicMenu` = 2 件。文字列 `Data\Menus\Main\magic_menu.xml` を `0xA6CA2C` から実読。
- vtable `0xA6C974` の dword 列を実読し slot13=0x5B1F60、slot3=0x5B3990 を確認。`0x5B1F60` の即値 0x3FE を実命令で確認。
- E8 スキャン（`.text` 全体）: `0x548030` caller = 1 (`0x663CF5`)、`0x699190` caller = 13（MagicMenu 領域 0 件）、`0x5B2B70` caller = 5（0x57A2BC jmp / 0x5B3910 / 0x5B3B45 / 0x5B3B5F / 0x5B3C0A）。
- abs dword 参照: `0x548030` = 0、`0x5B2B70` = 0、`0x699190` = 0。
- 逆アセンブル: `0x5B1F60`, `0x5B3760..0x5B37D1`, `0x5B2B70..0x5B2F40`, `0x5B2430..0x5B2570`, `0x5B3990..0x5B3D40`, `0x6727F0..0x672930`, `0x699190..0x699292`, `0x548030..0x548190`。
- `python3 scripts/precheck.py` / `git diff --check` / `python3 scripts/test_data_tsv.py` はコミット前確認（本票追加後に `gen_data_tsv.py` 再生成）。

## 6. 未確認・残点

- XML `magic_menu.xml` の全 trait・レイアウト詳細は #252 の範囲外（layout XML 名と root id のみ確定）。BSA 抽出物は本セッションで再展開しておらず、XML 行数 1150 等は v797/x004 の既存記録を引用。
- `0x5B2430` の種別文字分類は vtable+0x18 の返り値と 0xB3B404 のフラグ分岐の一部のみ実読（全 type 分類表は未作成）。#252 の 4 点（供給元）には影響しない。
- `Actor vt+0x2D0` のスロット名（準備済み item 詠唱）は未同定。`0x699190` は MagicCaster の詠唱実体として Cast キー経路から呼ばれることを確認。
