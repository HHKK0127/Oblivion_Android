id: v1034
title: v1034 — #349/#350/#351 解析残件: script handler 名・debug text page 10・[player+0x654]
claim: `0x50D020` は script 関数テーブルで `AdvancePCSkill`/`AdvSkill`（opid 0x10D4、entry 0xB0E9E0）と `ModPCSkill`/`ModPCS`（opid 0x110F、entry 0xB0F318）の共通 impl。`0x662750` と `0x5222D0` は script テーブルに無い内部関数で、前者は `GetIsClassDefault`/`GetClassDefaultMatch`/`ShowClassMenu` から呼ぶ CharactergenClass 時の既定クラス算出、後者は class→derived 属性・技能の初期値再計算。`FUN_00407AE0` は `iDebugText:Display`（`0xB02E0C`）をページ番号とするデバッグテキスト HUD で、case 10 は `FUN_00666BB0`（PLAYER CHARACTER / Skill Usage）を `0x40A94B` で呼ぶ。`[player+0x654]` は xOBSE `unk654` の TESClass* で、ClassMenu wizard confirm `0x5973FD` が選択クラスを保存し、StatsMenu `FUN_005DBBD0` の `0x5DC128` が `iPlayerCustomClass`（0xB37C88）時のクラスアイコン参照先として読み、PlayerCharacter の保存/ロード `0x662287`/`0x666475` が formID で永続化する（v1032 の read 0 件を訂正）。
status: confirmed
kind: 部分確定
targets: 0x50D020, 0xB0E9E0, 0xB0F318, 0x662750, 0x5222D0, 0x4F5880, 0x4F83D0, 0x505810, 0x407AE0, 0x40A94B, 0xB02E0C, 0x5081F0, 0x501000, 0x5DBBD0, 0x5DC128, 0x5973FD, 0x662287, 0x666475, 0x66A94D, 0xB37C88
evidence: 確定(命令), 確定(データ), 部分確定, 未確定
created: 2026-12-23
split: none

# v1034 — #349/#350/#351 解析残件: script handler 名・debug text page 10・[player+0x654]

計測日: 2026-12-23。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
根拠: capstone 逆アセンブル、`docs/Oblivion_decompiled.c`、`docs/RE_EXE_REPORT.md`、`tmp/re/v1031_skillsmenu_wizard.md`、`v1032_chargen_class.md`、`v1033_player_184_1dc.md`、`v244_port_saveslot_residuals.md`、`v091_ini_defaults.md`。

## 1. #349: `0x50D020` / `0x662750` / `0x5222D0` の正式名と役割

- **`0x50D020`（正式名あり）**: script 関数テーブルの 2 entry が共通 impl `0x50D020` を指す `[確定(命令)+データ]`。
  - `0xB0E9E0`: name `"AdvancePCSkill"`、alias `"AdvSkill"`、opid `0x10D4`、flags `0x20000`、struct `0xB0A900`、impl `0x50D020`、dispatcher `0x4FDE30`。
  - `0xB0F318`: name `"ModPCSkill"`、alias `"ModPCS"`、opid `0x110F`、help `"Modify the Players Skill. [modpcs Blunt, 10]"`、impl `0x50D020`。
  - 役割は `v1033` / `s58_chargen.md` のとおり、`isClassSkill` ゲート後のスキル進捗加算・しきい値判定。正式な呼称は `AdvancePCSkill` / `ModPCSkill`（impl 共通）。
- **`0x662750`（正式シンボル名なし）**: script 関数テーブルと `.rdata`/`.data` の関数ポインタ表に `0x662750` の entry は 0 件 `[確定(命令)(negative)]`。内部関数 `FUN_00662750` で、現在クラスが `CharactergenClass`（`0xB37D00`=0x230E6）のときだけ既定クラス候補を `[player+0x650]` に保存して返す。呼出元は条件式の評価体 2 件と script impl 1 件 `[確定(命令)]`:
  - `0x4F5890` in `FUN_004F5880`: `GetClassDefaultMatch`（opid `0x10E5`、impl `0x5059F0`、debug string `GetIsMyClassDefault >> %0.2f` @ `0xA48C84`）。既定クラスと現在クラスを比較する。
  - `0x4F83DF` in `FUN_004F83D0`: `GetIsClassDefault`（opid `0x10E4`、impl `0x505990`、debug string `GetIsClass >> %0.2f` @ `0xA49078`）。既定クラスと引数のクラス form を比較する。
  - `0x505833` in `FUN_00505810`: `ShowClassMenu`（opid `0x10D9`）が現在クラス `0x51BEC0` false のとき既定クラスへフォールバックして `0x57AA20`（ClassMenu ラッパ）へ渡す。
  - 意味名は「CharactergenClass 時の既定クラス算出」であり、xOBSE `PlayerCharacter::wtfClass // 650` に対応する。
- **`0x5222D0`（正式シンボル名なし）**: script 関数テーブルに entry なし `[確定(命令)(negative)]`。内部関数 `FUN_005222D0(playerBase, bool)` で、クラス（`[playerBase+0x104]`）から属性・技能のベース値を計算・再適用する。呼出元に `SetClass` script impl `0x50C6E0` 内 `0x50C77C`、RaceSex 初期化、ClassMenu Done `0x596AE5`、chargen commit `0x5C29E6`/`0x5C2AC0` 等がある（`v1032`/`s58_chargen.md`）。意味名は「class→derived 属性・技能の初期値再計算」。

## 2. #350: `FUN_00407AE0` switch case 10 のデバッグ表示

- `FUN_00407AE0`（`0x407AE0`）はメインループ `FUN_0040D4D0` の `0x40DEFC` から毎フレーム呼ばれるデバッグテキスト HUD 描画関数 `[確定(命令)]`。
- ページ選択子は `DAT_00B02E0C` = INI `iDebugText:Display`（既定 2、`v091_ini_defaults.md`）`[確定(データ)]`。`sdt`（`SetDebugText`、opid `0x0166`、impl `0x5081F0`）が `0x508231 mov [0xB02E0C], edx` で値を書く `[確定(命令)]`。`TDT`（`ToggleDebugText`、opid `0x010E`、impl `0x501000`）は `0x57C200` を呼び `[menu+0x50]` をトグルする `[確定(命令)]`。
- `FUN_00407AE0` 冒頭は `DAT_00B3BD9A != 0` なら即 return する。`DAT_00B3BD9A` は `tds`（`ToggleDetectionStats`、0x500F70）が立てるフラグで、検出統計表示中はデバッグテキスト HUD を抑止する `[確定(命令)]`。
- 関数内 `0x407C..` 付近の `switch(DAT_00B02E0C)` で case 10 は `0x40A94B call 0x666BB0` に分岐し、`FUN_00666BB0` が `PLAYER CHARACTER` / `Skill Usage` / `Major Skills Advanced: %d/%d` / `Ready to Level Up` を出力する（`v1033`）。したがって case 10 の表示ページ名は **debug text page 10（`iDebugText:Display=10`、`sdt 10` で選択）**、内容は **PLAYER CHARACTER / Skill Usage**。

## 3. #351: `[player+0x654]` の読み手・用途・保存形式

- xOBSE `GameObjects.h` は `PlayerCharacter::unk654 // 654`（UInt32）とする。実体は **TESClass\*** で、`FUN_0066A740`（PlayerCharacter ctor）`0x66A94D mov [esi+0x654], ebx(0)` で 0 初期化される `[確定(命令)]`。
- **write（ClassMenu wizard confirm）**: `FUN_005973F0` の先頭 `0x5973FA mov eax,[esi+0x3C]; 0x5973FD mov [ecx+0x654],eax`（`ecx=[0xB333C4]`=player）で、選択中のクラス `[ClassMenu+0x3C]` を `[player+0x654]` に保存する。その後 `[ClassMenu+0x40]`（ctor `0x596F50` で GMST `iPlayerCustomClass` `0xB37C88` から引いた custom class form、文字列 `0xA5B3B4`）へ texture/name/specialization/attributes/major skills を設定し、`0x5974B7` で `[ClassMenu+0x3C] = [ClassMenu+0x40]` とする `[確定(命令)]`。
- **read（StatsMenu）**: `FUN_005DBBD0`（StatsMenu vtable `0xA6D9DC` 系、`v792`）の `0x5DC0FA..0x5DC128` で、`0x5E3320()` の現在クラスが `0x4473A0(0xB33A98, [0xB37C88])`（`iPlayerCustomClass`）と一致する場合に `mov edi,[edx+0x654]`（`edx=[0xB333C4]`）で置き換える `[確定(命令)]`。以後 `0x51BEC0(edi)`（playable bit）と `[edi+0x30]`（TESTexture パス）でクラスアイコンを決め、`0x5DC237` で trait `0xFB0` を設定する。v1032 の「decompiled C で read 0 件」は誤りで、`objdump_text.txt` の `0x5DC128` が実在の read `[確定(命令)(negative)]`（decompiled 側は別表現で欠落）。
- **保存/ロード**: `FUN_00661540`（PlayerCharacter vtable slot20 `0x661540`、セーブ writer）の `0x662287..0x6622A9` は `[esi+0x654]` が非 0 なら `[ptr+0x0C]`（TESForm formID）を 4B 書出し、セーブ版 byte `[0xB33B00]+0x7C >= 0x45` のときだけ行う `[確定(命令)]`。ロード側 `0x6663C0..0x666475` は formID を `0x46ACA0` で読み、`0x46B250`/`0x9832E6` でフォーム解決して `0x666475 mov [esi+0x654],eax` に保存する `[確定(命令)]`。したがって `[player+0x654]` は**カスタムクラス選択時の参照クラス（TESClass*）をセーブに永続化するフィールド**で、StatsMenu のカスタムクラスアイコン表示に使われる。

## 4. #352: SkillsMenu `chargen_skill_template` 不一致の原典実機確認（未実行）

- v1031 の静的結論（EXE は `chargen_skill_template`、出荷 XML は `skills_template`、`0x585410` は `strcmp 0x98262D` 完全一致、別名登録 0 件）は不変 `[確定(命令)+データ]`。原典実機での SkillsMenu 表示確認はこの環境では実行できないため `[未確定]`。確認に必要な観測は、原典クライアントで New Game → Race/Class → SkillsMenu を開き、属性/技能行 tile が表示されるか（表示されるなら実行時別名 or 別 BSA/版差の証拠、表示されないなら静的結論の実証）をスクリーンショットとログで記録すること。

## 5. 検証

- `0x50D020`: script table 実読 `0xB0E9E0` / `0xB0F318`（name/alias/opid/help/impl）、`.text`/`.data` の dword 参照 `0xB0E9F8` / `0xB0F330` を確認。`0x5222D0` / `0x662750` は script table entry 0、`.rdata`/`.data` の関数ポインタ参照も 0 `[確定(命令)(negative)]`。
- `0x407AE0`: `0x40DEFC call`、`0x407AE0` 冒頭の `0xB3BD9A` 分岐、`0x407C` 帯の switch、`0x40A94B call 0x666BB0`、`0x5081F0` の `0xB02E0C` write、`0x501000` の `0x57C200` 呼出を確認。
- `[player+0x654]`: `objdump_text.txt` の `0x654]` 参照を全列挙し、player 由来の `0x5973FD`（write）、`0x5DC128`（StatsMenu read）、`0x662287`（save）、`0x666475`（load）、`0x66A94D`（ctor init）を確認。他は stack または別クラスの offset。
- `python3 scripts/precheck.py tmp/re/v1034_re_task_residuals.md` で OK を確認（横幅・CN 検査を含む）。
