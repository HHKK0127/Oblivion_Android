id: v668
title: v668 SkillsMenu スコープ確定（R2 の前提 / #217 C）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。
status: confirmed
kind: 確定
targets: 0x413, 0x5D6390, 0xA6D71C, 0x408, 0x57A9B0, 0x5D5E50, 0xA6D7C4, 0xB333C4, 0xB33A98, 0x5976B0, 0x59FF60, 0xA6B92C
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-02
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0x408, status: hypothesis, text: "- 目的: R2 裁定（`tmp/re/v661_attribute_skill_rows.md`）の前提「属性 8 / 技能 21 行の所有者 = SkillsMenu（menu id `0x408`）」を固定し、`#217 C`（属性行の追加）を実装可能にする。"}
  - {target: 0x408, status: hypothesis, text: "- SkillsMenu = menu id **`0x408`**、XML **`Data\\Menus\\CharGen\\skills_menu.xml`**、C++ クラス **`.?AVSkillsMenu@@`**、vtable **`0xA6D71C`** `[capstone]`。"}
  - {target: 005d6390, status: hypothesis, text: "- 行（属性 8 / 技能 21）は builder `FUN_005d6390`（`0x5D6390`）が **mode = 第 2 引数**で分けて生成する。mode は builder が `[obj+0x3C]` に、context は `[obj+0x40]` に保存する `[capstone]`。"}
  - {target: 0x413, status: hypothesis, text: "- 起動経路は (1) ClassMenu ウィザード、(2) `ShowBirthSignMenu` ラッパ、(3) 埋め込み `EffectSettingMenu`（0x413）ハンドラの 3 系統 `[capstone]`。"}
  - {target: 0xA6D7C4, status: hypothesis, text: "- **先行文書の vtable 誤同定を訂正**: `s59_cg_2_skillsmenu_vt` / `v661` / `s58` W5.1.4 が「SkillsMenu vtable = `0xA6D7C4`、slot3 = `0x5D6A80`」とするのは誤り。`0xA6D7C4` は **`SleepWaitMenu`**（COL→TypeDesc `.?AVSleepWaitMenu@@`）であり、SkillsMenu の vtable は **`0xA6D71C`**（下記 §判定 C-1）。"}
  - {target: 005d6390, status: hypothesis, text: "builder `FUN_005d6390`（`0x5D6390`）`[capstone]`:"}
  - {target: 0x5D6397, status: hypothesis, text: "| `0x5D6397` | `push 0x408; call 0x589b70` | 既存 menu 0x408 取得（あれば破棄） |"}
  - {target: 0x5D63CD, status: hypothesis, text: "| `0x5D63CD` | `push 0xA69718; call 0x590420` | `Data\\Menus\\CharGen\\skills_menu.xml` をロード |"}
  - {target: 0x5D63FB, status: hypothesis, text: "| `0x5D63FB` | `cmp eax, 0x408` | `vt[0x34]()` の型検証 |"}
  - {target: 0x5D652E, status: hypothesis, text: "| `0x5D652E` | `mov [esi+0x40], arg1` | context（クラスフォーム）を保存 |"}
  - {target: 0x5D6537, status: hypothesis, text: "| `0x5D6537` | `mov [esi+0x3c], arg2` | **mode を保存** |"}
  - {target: 0x5D6453, status: hypothesis, text: "| `0x5D6453` | `push 0xA6D770` | 失敗時 `\"Attribute Menu Creation Failed... Are your menu and art resources up to date?\"` |"}
  - {target: 0xA69718, status: hypothesis, text: "- `0xA69718` の実文字列 = `Data\\Menus\\CharGen\\skills_menu.xml` `[capstone]`。この文字列への dword 参照は `0x5D63CE` の 1 件のみ `[capstone]`。"}
  - {target: 0x34, status: hypothesis, text: "- `vt[0x34]()` の実体 = SkillsMenu vtable `0xA6D71C` +`0x34` = `0x5D56B0`（`mov eax,0x408; ret`）`[capstone]`。"}
  - {target: 0x597786, status: hypothesis, text: "| `0x597786` / `0x5977A8` / `0x5977C9` | `FUN_005976b0`（`0x5976B0`、ClassMenu ウィザード） | 2 / 1 / 0（step 由来。§3） |"}
  - {target: 0x59FF78, status: hypothesis, text: "| `0x59FF78` / `0x59FFA5` | vtable メソッド `0x59FF60`（vtable `0xA6B92C` = `.?AVEffectSettingMenu@@`） | 1 / 0（event 0x1F / 0x20。§3） |"}
  - {target: 0x57AA10, status: hypothesis, text: "| `0x57AA10` | ラッパ `0x57A9B0` | 3（`push 3; push 0; call 0x5D6390`） |"}
  - {target: 0x57A9B0, status: hypothesis, text: "- ラッパ `0x57A9B0` `[capstone]`: ガード `0x582160(0,1)` → `[eax+0x1c]!=0` → `[eax+0x68]!=0` → trait `0xFAE == 2.0`（`0xA379B4`）の厳密一致。成立時のみ `0x5D6390(0, 3)`（`0x57AA0C push 3; 0x57AA0E push 0`）。"}
  - {target: 0x57A9B0, status: hypothesis, text: "- `0x57A9B0` の唯一の E8 呼出元 = `0x505879`（head `0x505870` = `ShowBirthSignMenu` 実装）`[capstone]`。`0x505870` 自身の E8 呼出元は 0（VM テーブル登録）`[capstone]`。"}
  - {target: 0x5D5E50, status: hypothesis, text: "- 埋め込み経路: SkillsMenu ハンドラ `0x5D5E50`（vtable `0xA6D71C` +`0x0C`）の `0x5D616C` が `push 0x413; call 0x589b70` と RTTI `0xB0A018`/`0xB13FD0`（= `.?AVEffectSettingMenu@@`）で menu `0x413` を生成する `[capstone]`。→ SkillsMenu と EffectSettingMenu は相互に埋め込む複合。"}
  - {target: 0xB333C4, status: hypothesis, text: "- **actor**: SkillsMenu は player シングルトン `[0xB333C4]` を参照する。builder 内の `[0xB333C4]` 参照は `0x5D67A8` の 1 件（mode 3 の既定星座選択）`[capstone]`。RaceSex builder `FUN_005ca010` も `0x5CA086 mov eax,[0xB333C4]` を読む `[capstone]`。→ **actor はグローバル `[0xB333C4]` を両メニューが共有**（直接受渡しではなく世界共有シングルトン）。"}
  - {target: 0x40, status: hypothesis, text: "- **context（arg1）**: SkillsMenu は `[obj+0x40]` に arg1 を退避。ClassMenu ウィザードは `[esi+0x48]`/`[esi+0x4c]`/`[esi+0x50]`（クラス文脈）を、ラッパは `0` を渡す `[capstone]`。→ 渡るのはクラスフォーム相当の 1 ポインタのみ。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **リスト**: SkillsMenu はルート `[0xB33A98]` の別サブリストを使う。mode3 = `[0xB33A98]+0x8C` の BSSimpleList（星座。`s58` W5.1.3）、AV フォーム = `0x446AF0([0xB33A98], idx)`。RaceSex は `[0xB33A98]+0x44`（TESRace リスト。`v351` §2）`[capstone/s58/v351]`。→ ルートオブジェクトは同じだがサブリストは別。"}
  - {target: 0x58A0A0, status: hypothesis, text: "- **tile id 空間**: メニューごとに別名前空間。`skills_menu.xml` の `<id>` = `{1, 2, 4, 5, 6, 7, 99}`、`race_sex_menu.xml` の `<id>` = `{1, 2, 10, 20, 90, 100, 101, 102, 103, 104}` `[XML]`。数値 `1`/`2` が両者に現れるが、別メニューの別タイル（例: skills id1 = `skills_list_pane`、race_sex id1 は別タイル）。共有されるのはグローバルな trait 名レジストリ `0x58A0A0` のみで、tile id は共有されない。"}
  - {target: 0x5976B0, status: hypothesis, text: "- **直接のデータ受け渡し**: RaceSexMenu と SkillsMenu の間に直接の受け渡しは無い。chargen の調整は ClassMenu ウィザード（`0x5976B0`）とグローバル player 経由 `[capstone]`。"}
  - {target: 0x5D6537, status: hypothesis, text: "builder が mode を書く命令（唯一）: `0x5D6537 mov dword ptr [esi+0x3c], eax`（eax = 第 2 引数）`[capstone]`。読み手: 同 builder の `0x5D653A cmp eax, ebp`、ハンドラ `0x5D5E50` の `0x5D5ED2 mov eax,[esi+0x3c]`。SkillsMenu ハンドラ `0x5D5E50`〜`0x5D61D0` には `mov [reg+0x3c], ...` が **1 件も無い**（走査結果 `(none)`）`[capstone]`。→ **mode は呼出側が所有し、SkillsMenu 自身は設定しない**。"}
  - {target: 005976b0, status: hypothesis, text: "1. **ClassMenu ウィザード `FUN_005976b0`（`0x5976B0`）** `[capstone]`: step `[esi+0x58]`、`jmp [eax*4 + 0x5978B8]`（`eax = step-1`、`0x59776A`〜`0x597779`）。"}
  - {target: 0x597780, status: hypothesis, text: "- step1 `0x597780`: `push 2; push [esi+0x50]; call 0x5D6390` → **mode 2**"}
  - {target: 0x5977A2, status: hypothesis, text: "- step2 `0x5977A2`: `push 1; push [esi+0x4c]` → **mode 1**"}
  - {target: 0x5977C4, status: hypothesis, text: "- step3 `0x5977C4`: `push 0(ebx); push [esi+0x48]` → **mode 0**"}
  - {target: 0x5977E5, status: hypothesis, text: "- step4 `0x5977E5`: `0x5DCF20`（TextEditMenu クラス名入力）／step5 確認ダイアログ"}
  - {target: 0x597761, status: hypothesis, text: "- step の増減（=入力）は ClassMenu 側: `0x597761 add [esi+0x58],1` / `0x597767 add [esi+0x58],edi(-1)`。→ **mode 切替の入力は ClassMenu のウィザード送り/戻し**（SkillsMenu 内のキーではない）。"}
  - {target: 0x57A9B0, status: hypothesis, text: "2. **ラッパ `0x57A9B0`** `[capstone]`: `0x5D6390(0, 3)` → **mode 3**（ShowBirthSignMenu 経路）。"}
  - {target: 0x413, status: hypothesis, text: "3. **埋め込み `EffectSettingMenu`（0x413）ハンドラ `0x59FF60`**（vtable `0xA6B92C` = `.?AVEffectSettingMenu@@`、+`0x0C`）`[capstone]`:"}
  - {target: 0x1F, status: hypothesis, text: "- event `0x1F`(31) `0x59FF78`: `push 1; push [esi+0x94]→+0x14; call 0x5D6390` → **mode 1**"}
  - {target: 0x20, status: hypothesis, text: "- event `0x20`(32) `0x59FFA5`: `push 0; ...` → **mode 0**"}
  - {target: 0x413, status: hypothesis, text: "- → 入力は UI イベント 31 / 32。この `0x413` オブジェクトは SkillsMenu ハンドラが `0x5D616C` で生成する。"}
  - {target: 0xA6D758, status: hypothesis, text: "- EXE は行テンプレート名として **`chargen_skill_template`**（`0xA6D758`）を引く（`0x5D6295 push 0xA6D758; call 0x585410`、dword 参照は `0x5D6296` の 1 件のみ）`[capstone]`。"}
  - {target: 0xA6B4E0, status: hypothesis, text: "- 他の builder のテンプレート名は BSA と一致する: `class_template`(0xA6B4E0→クラス XML)、`levelup_template`(0xA6C2A4)、`stat_skill_template`(0xA6DB58)、`race_template_pane/button/toggle/text/slider` など `[capstone+XML]`。→ 不一致は **SkillsMenu の行テンプレートに限局**。"}
  - {target: 005d6390, status: hypothesis, text: "| SkillsMenu の open 経路（関数） | builder `FUN_005d6390`（`0x5D6390`）。menu `0x408` を `0x589b70` で取得し `0x590420(0xA69718)` で `skills_menu.xml` をロード | `[capstone]` |"}
  - {target: 005976b0, status: hypothesis, text: "| その呼出元 | (1) ClassMenu ウィザード `FUN_005976b0`（`0x5976B0`）の `0x597786`/`0x5977A8`/`0x5977C9`、(2) ラッパ `0x57A9B0` の `0x57AA10`、(3) `EffectSettingMenu`(0x413) ハンドラ `0x59FF60` の `0x59FF78`/`0x59FFA5` | `[capstone]` |"}
  - {target: 0x505870, status: hypothesis, text: "| ゲーム内の起動元 | `ShowBirthSignMenu`（impl `0x505870`）→ `0x57A9B0`（mode 3）／ClassMenu ウィザード（mode 2/1/0）／埋め込み 0x413（mode 1/0） | `[capstone]` |"}
  - {target: 0xB333C4, status: hypothesis, text: "| actor 共有 | 両メニューとも player シングルトン `[0xB333C4]` を読む（SkillsMenu `0x5D67A8` / RaceSex `0x5CA086`）。直接受渡しは無し | `[capstone]` |"}
  - {target: 0xB33A98, status: hypothesis, text: "| リスト共有 | ルート `[0xB33A98]` は共通だがサブリストは別（SkillsMenu: `+0x8C` 星座 + AV フォーム、RaceSex: `+0x44` TESRace） | `[capstone/s58/v351]` |"}
  - {target: 0x58A0A0, status: hypothesis, text: "| tile id 空間 | メニューごとに独立。共有は trait 名レジストリ `0x58A0A0` のみ | `[capstone/XML]` |"}
  - {target: 0x5D6537, status: hypothesis, text: "| mode を設定する者 | **呼出側のみ**。builder が `0x5D6537` で `[obj+0x3C]=arg2`。SkillsMenu 自身（`0x5D5E50`）は書かない | `[capstone]` |"}
  - {target: 0x597761, status: hypothesis, text: "| mode 切替の入力 | ClassMenu ウィザード step（`0x597761`/`0x597767` の `[esi+0x58]`）＋埋め込み 0x413 の UI イベント 0x1F/0x20 | `[capstone]` |"}
  - {target: 0xA6D71C, status: hypothesis, text: "| **C-1 訂正** | SkillsMenu vtable は `0xA6D71C`（COL `0xAC2E78` → TypeDesc `0xB1475C` = `.?AVSkillsMenu@@`）。`0xA6D7C4` は `SleepWaitMenu`。よって `0x5D6A80` は SkillsMenu ハンドラではなく **SleepWaitMenu のメソッド**。SkillsMenu のイベントハンドラは `0x5D5E50`（`0xA6D71C` +`0x0C`） | `[capstone]` |"}
  - {target: 0x5D6A80, status: hypothesis, text: "- 補足: `s58`/`v661` の「`0x5D6A80` が `[player+0x590]` に星座番号を保存」は **SleepWaitMenu のコード**を SkillsMenu に誤帰属していた可能性が高い（`[player+0x590]` の意味は再確認が要る。§未確定 U-6）。"}
  - {target: 0xA6D758, status: hypothesis, text: "- **N2（代替テンプレート経路なし）**: `0xA6D758` への dword 参照は `0x5D6296` の 1 件のみ。行 builder `0x5D6270` のテンプレート取得は 1 経路 `[capstone]`。"}
  - {target: 0xA6D71C, status: hypothesis, text: "- **N3（vtable 誤同定の排除）**: RTTI 逆引きで `.?AVSkillsMenu@@`→`0xA6D71C`、`.?AVSleepWaitMenu@@`→`0xA6D7C4`、`.?AVClassMenu@@`→`0xA6B49C`、`.?AVRaceSexMenu@@`→`0xA6D38C`、`.?AVStatsMenu@@`→`0xA6D9DC`（RaceSexMenu/StatsMenu は `docs/RE_EXE_REPORT.md` §28.3 と一致）。→ `0xA6D7C4` が SkillsMenu でないことは独立に確定 `[capstone]`。"}
  - {target: 0x5D5E50, status: hypothesis, text: "- **N4（mode の自己設定なし）**: SkillsMenu ハンドラ `0x5D5E50`〜`0x5D61D0` に `mov [reg+0x3c], ...` は 0 件。`[obj+0x3C]`（mode）の書き手は builder の `0x5D6537` の 1 件のみ `[capstone]`。"}
  - {target: 0x585410, status: hypothesis, text: "- **U-1**: EXE が `chargen_skill_template` を引くのに、出荷 `skills_menu.xml` は `skills_template` しか定義しない。`0x585410` は menu のテンプレート列を `strcmp`（`0x98262d`）で正引きして新規タイルを実体化する関数で、見つからなければ `0` を返す。→ **実行時に別名登録があるか、コード/データの版差かは未確定**（`skills_template` が実体化に使われるのか、行が生成されないのか）。実機での SkillsMenu 表示確認が要る。"}
  - {target: 0x59FF60, status: hypothesis, text: "- **U-2**: `0x59FF60` は vtable `0xA6B92C`（RTTI `.?AVEffectSettingMenu@@` = menu 0x413）の +`0x0C` スロットなのに SkillsMenu builder を呼ぶ。SkillsMenu ハンドラが `0x5D616C` で 0x413 を生成する事実と併せ、**両者の複合関係（サブウィンドウ／再利用）の意味は未解決**。"}
  - {target: 0xB385D8, status: hypothesis, text: "- **U-3**: mode 2 の 3 行ラベル（GMST `0xB385D8`/`0xB385E0`/`0xB385E8`）と mode 3（星座）ラベルは `.data` 実体なしで静的取得不能（v661 U-1 継続）。"}
  - {target: 0x40, status: hypothesis, text: "- **U-4**: `[obj+0x40]`（arg1）の具体型。ウィザードの `[esi+0x48/0x4c/0x50]` 由来と推定するが型は未証明。"}
  - {target: 0xB12758, status: hypothesis, text: "- **U-5**: statID→AV 名の並び（v661 U-2 継続。実行時テーブル `0xB12758`/`0xB12868` は BSS）。"}
  - {target: 0x590, status: hypothesis, text: "- **U-6**: C-1 に伴う再確認。`[player+0x590]`/`[player+0x594]`、`[0xB3B730]` 等を書く `0x5D6A80` は SleepWaitMenu のメソッドであり、「星座選択の保存」（v661/s58 W5.1.4）は誤帰属の疑い。star sign 選択の実保存経路は再特定が要る。"}
  - {target: 005d6390, status: hypothesis, text: "- 関数: `FUN_005d6390`（builder, `0x5D6390`）、`FUN_005d6270`（行 builder, `0x5D6270`）、`0x585410`（テンプレート正引き＋実体化）、`0x98262d`（strcmp）、`FUN_005976b0`（ClassMenu ウィザード, `0x5976B0`）、`0x57A9B0`（SkillsMenu ラッパ）、`0x505870`（ShowBirthSignMenu impl）、`0x5D56B0`（`vt+0x34` = 0x408 を返す）、`0x5D5E50`（SkillsMenu ハンドラ vtable `0xA6D71C`+0x0C）、`0x59FF60`（EffectSettingMenu ハンドラ vtable `0xA6B92C`+0x0C）、`FUN_005ca010`（RaceSex builder, `0x5CA010`）。"}
  - {target: 0xA6D71C, status: hypothesis, text: "- vtable/RTTI: SkillsMenu `0xA6D71C`（TypeDesc `0xB1475C`）、SleepWaitMenu `0xA6D7C4`、ClassMenu `0xA6B49C`、EffectSettingMenu `0xA6B92C`（TypeDesc `0xB13FD0`）、RaceSexMenu `0xA6D38C`、StatsMenu `0xA6D9DC`。"}
  - {target: 0xA69718, status: hypothesis, text: "- データ/文字列: `0xA69718`（`Data\\Menus\\CharGen\\skills_menu.xml`）、`0xA6D758`（`chargen_skill_template`）、`0xA6D770`（失敗メッセージ）、`0xA6A758`（`&SkillsMenu;`）、`0xB333C4`（player シングルトン）、`0xB33A98`（データハンドラルート）。"}
値表: claims.tsv#36881-36942, targets.tsv

# v668 SkillsMenu スコープ確定（R2 の前提 / #217 C）

- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: R2 裁定（`tmp/re/v661_attribute_skill_rows.md`）の前提「属性 8 / 技能 21 行の所有者 = SkillsMenu（menu id `0x408`）」を固定し、`#217 C`（属性行の追加）を実装可能にする。
- 来歴:
  - `[capstone]` = capstone 5.0.9 による PE `.text` 線形逆アセンブル＋生 E8 走査（`D:\re\v307_common.py`）。本稿の EXE アドレスはすべてこれ。
  - `[XML]` = BSA 抽出 XML（`D:\re\skills_menu.xml` / `D:\re\race_sex_menu.xml`、`D:\Cargo\Other\Oblivion\BSA\bsa_Extraction\menus\chargen\`）。
  - `[Ghidra:不可]` = GhidraMCP は本セッションで未登録（`execute` の `search` に `ghidra` 系ツールが出ない。`tools["ghidra-mcp"].list_instances` は Unknown tool）。**Ghidra 由来の根拠は 0 件**、v661 と同じく全根拠は capstone。
- probe: `D:\re\v668_probe.py`〜`v668_probe16.py`（全 EXIT=0）／出力 `D:\re\out\v668_probe*.txt`。`%TEMP%` に成果物なし。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 0. 骨子

- SkillsMenu = menu id **`0x408`**、XML **`Data\Menus\CharGen\skills_menu.xml`**、C++ クラス **`.?AVSkillsMenu@@`**、vtable **`0xA6D71C`** `[capstone]`。
- 行（属性 8 / 技能 21）は builder `FUN_005d6390`（`0x5D6390`）が **mode = 第 2 引数**で分けて生成する。mode は builder が `[obj+0x3C]` に、context は `[obj+0x40]` に保存する `[capstone]`。
- 起動経路は (1) ClassMenu ウィザード、(2) `ShowBirthSignMenu` ラッパ、(3) 埋め込み `EffectSettingMenu`（0x413）ハンドラの 3 系統 `[capstone]`。
- **先行文書の vtable 誤同定を訂正**: `s59_cg_2_skillsmenu_vt` / `v661` / `s58` W5.1.4 が「SkillsMenu vtable = `0xA6D7C4`、slot3 = `0x5D6A80`」とするのは誤り。`0xA6D7C4` は **`SleepWaitMenu`**（COL→TypeDesc `.?AVSleepWaitMenu@@`）であり、SkillsMenu の vtable は **`0xA6D71C`**（下記 §判定 C-1）。

### 1. open 経路（メニューを開く関数と呼出元）

builder `FUN_005d6390`（`0x5D6390`）`[capstone]`:

| site | 命令 | 意味 |
|---|---|---|
| `0x5D6397` | `push 0x408; call 0x589b70` | 既存 menu 0x408 取得（あれば破棄） |
| `0x5D63CD` | `push 0xA69718; call 0x590420` | `Data\Menus\CharGen\skills_menu.xml` をロード |
| `0x5D63FB` | `cmp eax, 0x408` | `vt[0x34]()` の型検証 |
| `0x5D652E` | `mov [esi+0x40], arg1` | context（クラスフォーム）を保存 |
| `0x5D6537` | `mov [esi+0x3c], arg2` | **mode を保存** |
| `0x5D6453` | `push 0xA6D770` | 失敗時 `"Attribute Menu Creation Failed... Are your menu and art resources up to date?"` |

- `0xA69718` の実文字列 = `Data\Menus\CharGen\skills_menu.xml` `[capstone]`。この文字列への dword 参照は `0x5D63CE` の 1 件のみ `[capstone]`。
- `vt[0x34]()` の実体 = SkillsMenu vtable `0xA6D71C` +`0x34` = `0x5D56B0`（`mov eax,0x408; ret`）`[capstone]`。

builder の E8 呼出元（6 サイト）`[capstone]`:

| 呼出 site | 所属（head） | mode / 入力 |
|---|---|---|
| `0x597786` / `0x5977A8` / `0x5977C9` | `FUN_005976b0`（`0x5976B0`、ClassMenu ウィザード） | 2 / 1 / 0（step 由来。§3） |
| `0x59FF78` / `0x59FFA5` | vtable メソッド `0x59FF60`（vtable `0xA6B92C` = `.?AVEffectSettingMenu@@`） | 1 / 0（event 0x1F / 0x20。§3） |
| `0x57AA10` | ラッパ `0x57A9B0` | 3（`push 3; push 0; call 0x5D6390`） |

- ラッパ `0x57A9B0` `[capstone]`: ガード `0x582160(0,1)` → `[eax+0x1c]!=0` → `[eax+0x68]!=0` → trait `0xFAE == 2.0`（`0xA379B4`）の厳密一致。成立時のみ `0x5D6390(0, 3)`（`0x57AA0C push 3; 0x57AA0E push 0`）。
- `0x57A9B0` の唯一の E8 呼出元 = `0x505879`（head `0x505870` = `ShowBirthSignMenu` 実装）`[capstone]`。`0x505870` 自身の E8 呼出元は 0（VM テーブル登録）`[capstone]`。
- 埋め込み経路: SkillsMenu ハンドラ `0x5D5E50`（vtable `0xA6D71C` +`0x0C`）の `0x5D616C` が `push 0x413; call 0x589b70` と RTTI `0xB0A018`/`0xB13FD0`（= `.?AVEffectSettingMenu@@`）で menu `0x413` を生成する `[capstone]`。→ SkillsMenu と EffectSettingMenu は相互に埋め込む複合。

### 2. 状態共有（actor / リスト / tile id 空間）

- **actor**: SkillsMenu は player シングルトン `[0xB333C4]` を参照する。builder 内の `[0xB333C4]` 参照は `0x5D67A8` の 1 件（mode 3 の既定星座選択）`[capstone]`。RaceSex builder `FUN_005ca010` も `0x5CA086 mov eax,[0xB333C4]` を読む `[capstone]`。→ **actor はグローバル `[0xB333C4]` を両メニューが共有**（直接受渡しではなく世界共有シングルトン）。
- **context（arg1）**: SkillsMenu は `[obj+0x40]` に arg1 を退避。ClassMenu ウィザードは `[esi+0x48]`/`[esi+0x4c]`/`[esi+0x50]`（クラス文脈）を、ラッパは `0` を渡す `[capstone]`。→ 渡るのはクラスフォーム相当の 1 ポインタのみ。
- **リスト**: SkillsMenu はルート `[0xB33A98]` の別サブリストを使う。mode3 = `[0xB33A98]+0x8C` の BSSimpleList（星座。`s58` W5.1.3）、AV フォーム = `0x446AF0([0xB33A98], idx)`。RaceSex は `[0xB33A98]+0x44`（TESRace リスト。`v351` §2）`[capstone/s58/v351]`。→ ルートオブジェクトは同じだがサブリストは別。
- **tile id 空間**: メニューごとに別名前空間。`skills_menu.xml` の `<id>` = `{1, 2, 4, 5, 6, 7, 99}`、`race_sex_menu.xml` の `<id>` = `{1, 2, 10, 20, 90, 100, 101, 102, 103, 104}` `[XML]`。数値 `1`/`2` が両者に現れるが、別メニューの別タイル（例: skills id1 = `skills_list_pane`、race_sex id1 は別タイル）。共有されるのはグローバルな trait 名レジストリ `0x58A0A0` のみで、tile id は共有されない。
- **直接のデータ受け渡し**: RaceSexMenu と SkillsMenu の間に直接の受け渡しは無い。chargen の調整は ClassMenu ウィザード（`0x5976B0`）とグローバル player 経由 `[capstone]`。

### 3. mode を設定する者

builder が mode を書く命令（唯一）: `0x5D6537 mov dword ptr [esi+0x3c], eax`（eax = 第 2 引数）`[capstone]`。読み手: 同 builder の `0x5D653A cmp eax, ebp`、ハンドラ `0x5D5E50` の `0x5D5ED2 mov eax,[esi+0x3c]`。SkillsMenu ハンドラ `0x5D5E50`〜`0x5D61D0` には `mov [reg+0x3c], ...` が **1 件も無い**（走査結果 `(none)`）`[capstone]`。→ **mode は呼出側が所有し、SkillsMenu 自身は設定しない**。

mode を渡す 3 系統:

1. **ClassMenu ウィザード `FUN_005976b0`（`0x5976B0`）** `[capstone]`: step `[esi+0x58]`、`jmp [eax*4 + 0x5978B8]`（`eax = step-1`、`0x59776A`〜`0x597779`）。
   - step1 `0x597780`: `push 2; push [esi+0x50]; call 0x5D6390` → **mode 2**
   - step2 `0x5977A2`: `push 1; push [esi+0x4c]` → **mode 1**
   - step3 `0x5977C4`: `push 0(ebx); push [esi+0x48]` → **mode 0**
   - step4 `0x5977E5`: `0x5DCF20`（TextEditMenu クラス名入力）／step5 確認ダイアログ
   - step の増減（=入力）は ClassMenu 側: `0x597761 add [esi+0x58],1` / `0x597767 add [esi+0x58],edi(-1)`。→ **mode 切替の入力は ClassMenu のウィザード送り/戻し**（SkillsMenu 内のキーではない）。
2. **ラッパ `0x57A9B0`** `[capstone]`: `0x5D6390(0, 3)` → **mode 3**（ShowBirthSignMenu 経路）。
3. **埋め込み `EffectSettingMenu`（0x413）ハンドラ `0x59FF60`**（vtable `0xA6B92C` = `.?AVEffectSettingMenu@@`、+`0x0C`）`[capstone]`:
   - event `0x1F`(31) `0x59FF78`: `push 1; push [esi+0x94]→+0x14; call 0x5D6390` → **mode 1**
   - event `0x20`(32) `0x59FFA5`: `push 0; ...` → **mode 0**
   - → 入力は UI イベント 31 / 32。この `0x413` オブジェクトは SkillsMenu ハンドラが `0x5D616C` で生成する。

### 4. XML md5・行数・race_sex_menu.xml との関係

`[XML]`（`D:\re\` と BSA 抽出物は md5 一致）:

| ファイル | md5 | bytes | 行（CRLF） |
|---|---|---|---|
| `skills_menu.xml` | `20339e75b1994a0c94ed08d217d65df5` | 17943 | 638 |
| `race_sex_menu.xml` | `d367341334fa89101ba4fc077edb52fe` | 22156 | 705 |

- `race_sex_menu.xml` の md5 は正典 `d367341334fa89101ba4fc077edb52fe` と一致 `[XML]`。
- 収録 BSA: `Oblivion - Misc.bsa`（7,229,551 B、md5 `2f5761282fb50ebc22ee3166fe097bf3`）。Steam 版・DISC 版の 3 コピーが md5 完全一致 `[capstone/データ]`。
- **関係**: 同一ディレクトリ `Data\Menus\CharGen\` の別ファイル。両者間に `<include>` は無い（共有 include は `generic_background.xml` / `vertical_scroll.xml` のみ。`race_sex_menu.xml` 側は `button_long.xml` / `horiz_floating_scroll.xml`、`skills_menu.xml` 側は `button_short.xml`）。`skills_menu.xml` に `race_sex`、`race_sex_menu.xml` に `skills` の相互参照は 0 件 `[XML]`。
- XML 自身が mode を明記: `skills_menu.xml` L14 `<user3> 0 </user3> <!-- mode of menu: 0=skills, 1=attributes, 2=specialization -->` `[XML]`。
- **行テンプレート名の不一致（重要）**:
  - EXE は行テンプレート名として **`chargen_skill_template`**（`0xA6D758`）を引く（`0x5D6295 push 0xA6D758; call 0x585410`、dword 参照は `0x5D6296` の 1 件のみ）`[capstone]`。
  - 出荷 `skills_menu.xml` のテンプレート名は **`skills_template`**（`<template name="skills_template">`）。`Oblivion - Misc.bsa` 全バイトに `chargen_skill_template` は **0 件** `[XML/データ]`。
  - 他の builder のテンプレート名は BSA と一致する: `class_template`(0xA6B4E0→クラス XML)、`levelup_template`(0xA6C2A4)、`stat_skill_template`(0xA6DB58)、`race_template_pane/button/toggle/text/slider` など `[capstone+XML]`。→ 不一致は **SkillsMenu の行テンプレートに限局**。
- テンプレート構造 `skills_template` `[XML]`（v661 U-3 の回答）:
  - ルート `<rect name="skills_template">` `id 99`、`<target> true`、`<repeatvertical> true`、`<height> 55`、`user0`=list index、`user1`=name、`user2`=ActorValue、`user3`=selected。
  - 子: `<text name="skills_template_name">`（ラベル）、`<image name="skills_selected">`（user3 で可視）、`<image name="skills_mouseover_marker">` / `_2`。
  - → 行 widget = **rect（list item、`target=true`）**。button / toggle / slider ではない `[XML]`。

### 5. port 有無（`app/` 配下、読取のみ）

- `app/src`（third_party 除く）に `SkillsMenu` / `skills_menu` / `SkillsPanel` / `skills_panel` / `chargen_skill` は **0 件** `[リポジトリ走査]`。→ **SkillsMenu の port 実装は無い**。
- port の chargen UI は `app/src/main/cpp/ui/ui_character_creation.cpp/.h` の **5 タブ**（`Tab` enum `ui_character_creation.h:78-84`: NAME/RACE/ATTRIBUTES/SKILLS/APPEARANCE）。属性行 = `ATTRIBUTE_NAMES[8]`（`h:105-108`）／`renderAttributesTab()`、技能行 = `SKILL_NAMES[21]`（`h:116-122`）／`renderSkillsTab()` `[リポジトリ]`。
- `app/src/main/cpp/ui/race_sex_panel.cpp/.h` は RaceSex 外見の port（SkillsMenu ではない）`[リポジトリ]`。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| SkillsMenu の open 経路（関数） | builder `FUN_005d6390`（`0x5D6390`）。menu `0x408` を `0x589b70` で取得し `0x590420(0xA69718)` で `skills_menu.xml` をロード | `[capstone]` |
| その呼出元 | (1) ClassMenu ウィザード `FUN_005976b0`（`0x5976B0`）の `0x597786`/`0x5977A8`/`0x5977C9`、(2) ラッパ `0x57A9B0` の `0x57AA10`、(3) `EffectSettingMenu`(0x413) ハンドラ `0x59FF60` の `0x59FF78`/`0x59FFA5` | `[capstone]` |
| ゲーム内の起動元 | `ShowBirthSignMenu`（impl `0x505870`）→ `0x57A9B0`（mode 3）／ClassMenu ウィザード（mode 2/1/0）／埋め込み 0x413（mode 1/0） | `[capstone]` |
| actor 共有 | 両メニューとも player シングルトン `[0xB333C4]` を読む（SkillsMenu `0x5D67A8` / RaceSex `0x5CA086`）。直接受渡しは無し | `[capstone]` |
| リスト共有 | ルート `[0xB33A98]` は共通だがサブリストは別（SkillsMenu: `+0x8C` 星座 + AV フォーム、RaceSex: `+0x44` TESRace） | `[capstone/s58/v351]` |
| tile id 空間 | メニューごとに独立。共有は trait 名レジストリ `0x58A0A0` のみ | `[capstone/XML]` |
| mode を設定する者 | **呼出側のみ**。builder が `0x5D6537` で `[obj+0x3C]=arg2`。SkillsMenu 自身（`0x5D5E50`）は書かない | `[capstone]` |
| mode 切替の入力 | ClassMenu ウィザード step（`0x597761`/`0x597767` の `[esi+0x58]`）＋埋め込み 0x413 の UI イベント 0x1F/0x20 | `[capstone]` |
| SkillsMenu XML | md5 `20339e75b1994a0c94ed08d217d65df5` / 17,943 B / 638 行。`Misc.bsa`（md5 `2f5761282fb50ebc22ee3166fe097bf3`） | `[XML]` |
| 行 widget 種類 | `rect`（list item、`target=true`）。button/toggle/slider ではない | `[XML]` |
| port | **無し**。属性/技能行は `ui_character_creation` の 5 タブに内包 | `[リポジトリ]` |
| **C-1 訂正** | SkillsMenu vtable は `0xA6D71C`（COL `0xAC2E78` → TypeDesc `0xB1475C` = `.?AVSkillsMenu@@`）。`0xA6D7C4` は `SleepWaitMenu`。よって `0x5D6A80` は SkillsMenu ハンドラではなく **SleepWaitMenu のメソッド**。SkillsMenu のイベントハンドラは `0x5D5E50`（`0xA6D71C` +`0x0C`） | `[capstone]` |

- 補足: `s58`/`v661` の「`0x5D6A80` が `[player+0x590]` に星座番号を保存」は **SleepWaitMenu のコード**を SkillsMenu に誤帰属していた可能性が高い（`[player+0x590]` の意味は再確認が要る。§未確定 U-6）。

---

## 陰性対照

- **N1（テンプレート名不一致が SkillsMenu 固有であること）**: `Misc.bsa` 全バイト走査で `chargen_skill_template` = **0 件**、一方 `skills_template` = 14 / `class_template` = 21 / `stat_skill_template` = 3。3 コピー（Steam/DISC）すべて md5 一致で同じ。→ 抽出ミスや版差ではなく、EXE 側の名前だけが SkillsMenu で食い違う `[XML/データ]`。
- **N2（代替テンプレート経路なし）**: `0xA6D758` への dword 参照は `0x5D6296` の 1 件のみ。行 builder `0x5D6270` のテンプレート取得は 1 経路 `[capstone]`。
- **N3（vtable 誤同定の排除）**: RTTI 逆引きで `.?AVSkillsMenu@@`→`0xA6D71C`、`.?AVSleepWaitMenu@@`→`0xA6D7C4`、`.?AVClassMenu@@`→`0xA6B49C`、`.?AVRaceSexMenu@@`→`0xA6D38C`、`.?AVStatsMenu@@`→`0xA6D9DC`（RaceSexMenu/StatsMenu は `docs/RE_EXE_REPORT.md` §28.3 と一致）。→ `0xA6D7C4` が SkillsMenu でないことは独立に確定 `[capstone]`。
- **N4（mode の自己設定なし）**: SkillsMenu ハンドラ `0x5D5E50`〜`0x5D61D0` に `mov [reg+0x3c], ...` は 0 件。`[obj+0x3C]`（mode）の書き手は builder の `0x5D6537` の 1 件のみ `[capstone]`。
- **N5（XML レベルの共有なし）**: `skills_menu.xml` ↔ `race_sex_menu.xml` の相互 `<include>`/参照は 0 件。共有は汎用 include のみ `[XML]`。
- **N6（port に SkillsMenu symbol なし）**: `app/src` third_party 外で `SkillsMenu`/`skills_menu`/`skills_panel` は 0 件 `[リポジトリ]`。
- **N7（Ghidra 陰性）**: 本セッションで GhidraMCP ツールは未登録。Ghidra 由来の主張 0 件（全根拠 capstone であることの陰性対照）`[Ghidra:不可]`。

---

## 未確定

- **U-1**: EXE が `chargen_skill_template` を引くのに、出荷 `skills_menu.xml` は `skills_template` しか定義しない。`0x585410` は menu のテンプレート列を `strcmp`（`0x98262d`）で正引きして新規タイルを実体化する関数で、見つからなければ `0` を返す。→ **実行時に別名登録があるか、コード/データの版差かは未確定**（`skills_template` が実体化に使われるのか、行が生成されないのか）。実機での SkillsMenu 表示確認が要る。
- **U-2**: `0x59FF60` は vtable `0xA6B92C`（RTTI `.?AVEffectSettingMenu@@` = menu 0x413）の +`0x0C` スロットなのに SkillsMenu builder を呼ぶ。SkillsMenu ハンドラが `0x5D616C` で 0x413 を生成する事実と併せ、**両者の複合関係（サブウィンドウ／再利用）の意味は未解決**。
- **U-3**: mode 2 の 3 行ラベル（GMST `0xB385D8`/`0xB385E0`/`0xB385E8`）と mode 3（星座）ラベルは `.data` 実体なしで静的取得不能（v661 U-1 継続）。
- **U-4**: `[obj+0x40]`（arg1）の具体型。ウィザードの `[esi+0x48/0x4c/0x50]` 由来と推定するが型は未証明。
- **U-5**: statID→AV 名の並び（v661 U-2 継続。実行時テーブル `0xB12758`/`0xB12868` は BSS）。
- **U-6**: C-1 に伴う再確認。`[player+0x590]`/`[player+0x594]`、`[0xB3B730]` 等を書く `0x5D6A80` は SleepWaitMenu のメソッドであり、「星座選択の保存」（v661/s58 W5.1.4）は誤帰属の疑い。star sign 選択の実保存経路は再特定が要る。

### 参照（capstone 実読／XML）

- 関数: `FUN_005d6390`（builder, `0x5D6390`）、`FUN_005d6270`（行 builder, `0x5D6270`）、`0x585410`（テンプレート正引き＋実体化）、`0x98262d`（strcmp）、`FUN_005976b0`（ClassMenu ウィザード, `0x5976B0`）、`0x57A9B0`（SkillsMenu ラッパ）、`0x505870`（ShowBirthSignMenu impl）、`0x5D56B0`（`vt+0x34` = 0x408 を返す）、`0x5D5E50`（SkillsMenu ハンドラ vtable `0xA6D71C`+0x0C）、`0x59FF60`（EffectSettingMenu ハンドラ vtable `0xA6B92C`+0x0C）、`FUN_005ca010`（RaceSex builder, `0x5CA010`）。
- vtable/RTTI: SkillsMenu `0xA6D71C`（TypeDesc `0xB1475C`）、SleepWaitMenu `0xA6D7C4`、ClassMenu `0xA6B49C`、EffectSettingMenu `0xA6B92C`（TypeDesc `0xB13FD0`）、RaceSexMenu `0xA6D38C`、StatsMenu `0xA6D9DC`。
- データ/文字列: `0xA69718`（`Data\Menus\CharGen\skills_menu.xml`）、`0xA6D758`（`chargen_skill_template`）、`0xA6D770`（失敗メッセージ）、`0xA6A758`（`&SkillsMenu;`）、`0xB333C4`（player シングルトン）、`0xB33A98`（データハンドラルート）。
- XML: `D:\re\skills_menu.xml`、`D:\re\race_sex_menu.xml`、`D:\Cargo\Other\Oblivion\BSA\bsa_Extraction\menus\chargen\{skills_menu,race_sex_menu,class_menu,attributes_menu,specilization_menu}.xml`。
