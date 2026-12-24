id: v1036
title: v1036 — #327 スクリプト残り 80 function/console opcode と未使用制御 5 種のハンドラ裁定
claim: v1013 TSV で 確定(表) だった観測 function/console 80 opcode（131 観測のうち確認済み union 52 種の観測済み 51 種を除く 80）を、関数表 0xB0AF48 の argdesc（argn と optional flag）と各 impl の実命令から、引数形（必須数..argn、型順、optional）、動作、戻り値 AL（成功 1 / 0=引数評価失敗・停止）まで確定した。残りの未使用制御 5 種（0x0012/0x0013/0x0014/0x001A/0x001B）は class7(default) から 0x517036 のコマンド検索へ入り、0x4FCA30 が 0 を返すため未定義コマンドエラーで AL=0 終了する。特別例として 0x110C TrapUpdate と 0x114A AddAchievement は共有 stub 0x977C50（mov al,1; ret）、0x10A5 RemoveMe と 0x1168 DeleteFullActorCopy は実行経路で AL=0、0x110F ModPCSkill は v1034 の 0x50D020 共通 impl。
status: confirmed
kind: 部分確定
targets: 0xB0AF48, 0x4FAE80, 0x4FCA30, 0x516B76, 0x517036, 0x5172D3, 0x517295, 0x977C50, 0x50D020, 0x50C430, 0x507650, 0x5017E0, 0x503F90, 0x510620, 0x509110, 0x50AD00, 0x500650, 0x50B070, 0x5047E0, 0x5047F0, 0x50B6A0, 0x500450, 0x503810, 0x5038A0, 0x5074F0, 0x50B700, 0x505250, 0x509520, 0x50B810, 0x5031A0, 0x515D20, 0x50BB70, 0x50BD80, 0x50BE00, 0x50BE80, 0x505680, 0x50C290, 0x50C390, 0x505810, 0x505850, 0x505870, 0x50C560, 0x505890, 0x5058B0, 0x5164C0, 0x50C6E0, 0x505B70, 0x50C980, 0x50CA10, 0x50CB20, 0x501D80, 0x507AE0, 0x5052D0, 0x501890, 0x50D460, 0x512BB0, 0x50D5E0, 0x512FA0, 0x50D680, 0x500D90, 0x50CFB0, 0x50D740, 0x5093B0, 0x50D7B0, 0x502140, 0x506450, 0x5064A0, 0x5071D0, 0x50AA40, 0x5028F0, 0x506750, 0x50E340, 0x506810, 0x5131F0, 0x507B90, 0x5012F0, 0x501340, 0x501390, 0x506AF0, 0x50A3E0, 0x5007D0, 0x5160D0, 0x50A340, 0x500C60, 0x50EA30, 0x50EAB0, 0x506DE0, 0x507620
evidence: 確定(表), 確定(命令), 確定(データ), 部分確定
created: 2026-12-24
split: none

# v1036 — #327 スクリプト残り 80 function/console opcode と未使用制御 5 種

計測日: 2026-12-24。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
根拠: capstone 逆アセンブル、`docs/Oblivion_decompiled.c`（24 handler 分）、関数表 `0xB0AF48`、`tmp/re/v1013_script_vm.md`、`tmp/re/v1013_script_opcodes.tsv`、`tmp/re/v1016_opcode_semantics.md`、`tmp/re/v1034_re_task_residuals.md`。
probe（repo 外）: `/tmp/opencode/v1036_*.py`、`/tmp/opencode/dis_0x*.txt`。

## 1. 対象の特定（80 opcode）

- 関数表 `0xB0AF48` の function 帯（idx 31..531、opid `0x100..0x182` / `0x1000..0x1170`）から、v1013 の観測 function/console 131 行と突合。
- 既にハンドラ確定済みの集合は、確定 40 種（v1013 `確定(表+命令)` 20 種 + v1016 §2 の上位 20 種）+ 既存 bridge 対応 `kNativeFunctionMappings` 37 種の union 52 種（重複 25）。union 52 のうち 0x1133 SetLevel は観測 131 外なので、観測 function/console の実カバーは 51 種。
- 残り = **131 - 51 = 80**。probe 実測: `bridge 37 conf 40 overlap 25 union 52 / obs fc 131 covered 51 remaining 80`（TSV 行のうち bridge/確定リストに無い行を機械抽出）。
- 追加で、未使用制御 5 種（`0x0012`, `0x0013`, `0x0014`, `0x001A`, `0x001B`）を対象にした。

## 2. 引数形・戻り値の確定規則

- 引数数と型順は関数表 entry の `argdesc`（`+0x14` ポインタ、各 12 B = `{name ptr, type u32, flag u32}`）を実読。`argn` は entry `+0x12`（u16）。
- optional は各 descriptor の `flag & 1`。**最小引数数 = 必須（flag=0）descriptor 数、最大 = argn**。実測 80 行の argn 分布: 0 個 19 行 / 1 個 40 行 / 2 個 19 行 / 3 個 2 行（0x10A8, 0x10A9）。min..max 分布: 0..0=19, 0..1=7, 0..2=1, 1..1=33, 1..2=4, 2..2=14, 3..3=2。
- 引数評価は handler 先頭の `0x4FAE80(argdesc, SCDA base, &offset, ..., &out1, &out2, ...)`。`0x4FAE80` は現在オフセットの先頭 u16（引数数）を読み、引数ごとに argdesc の型に応じて payload を評価して可変長出力ポインタへ書く。80 行のうち `0x4FAE80` を E8 呼出しするのは 60 行、しないのは 20 行（argn=0 の 19 行 + addAchievement stub 0x114A の 1 行）。
- SCDA の `[u16 opcode][u16 argLen][payload]` の長さは VM 側（`0x516830` が offset+2 の u16 を advance として読み、外周 `0x517330` が加算）が処理するため、引数を評価しない stub でも payload はスキップされる。
- 戻り値はハンドラの `AL`。通常は処理成功で `AL=1`、引数評価失敗で `AL=0`（早期 return の `test al,al` の結果をそのまま返す）。例外:
  - `0x10A5 RemoveMe`: 引数評価失敗または実際のインベントリ除去実行経路で `AL=0`、ref または Container 引数が 0 のときのみ `AL=1`。
  - `0x1168 DeleteFullActorCopy`: コピー削除を実行した経路で `AL=0`、対象外/失敗経路は `AL=1`。
  - `0x1142 Dispel`: `0x414F80` が非 0 を返した場合 `AL=0`、0/解決失敗で `AL=1`。
  - `0x110C TrapUpdate` / `0x114A AddAchievement`: 共有 stub `0x977C50`（`b0 01 c3` = `mov al,1; ret`）で常に AL=1、引数評価なし。
  - `0x110F ModPCSkill`: v1034 の `0x50D020` 共通 impl（AdvancePCSkill / ModPCSkill）。0x4FAE80 で Actor Value/Amount を評価し isClassSkill ゲート後の技能進捗・しきい値処理。
- 結果 double を書くハンドラは `0x1055 ShowMap`（Marker 発見等の変化時に 1.0）、`0x110D SetQuestObject`（0.0 初期化）、`0x10D1/0x10D3`（1.0 初期化）、`0x1168 DeleteFullActorCopy`（0.0 初期化）等。それ以外の多くは戻り値 AL のみでスクリプト値は返さない。

## 3. 80 opcode の裁定（要約）

個別の動作全文・引数注記は `tmp/re/v1016_opcode_semantics.md` §6 の 80 行表と `tmp/re/v1013_script_opcodes.tsv` の `meaning`/`confidence` に反映した。ここでは重要な根拠と特異例を列挙する。

### 3-1. 主要な engine 呼出し・書込みの型

- **form 解決**: `0x9832E6(form/number, 0, &type, ...)` を多くの handler が使用（暗黙参照 `param_3` や引数フォームの解決）。
- **暗黙参照の生存判定**: `vtable+0x190`（多数の actor 系）を呼ぶ。
- **actor 値**: `0x1010 ModActorValue` は vtable+0x2A0/+0x2A8、`0x110E ForceActorValue` は現在値取得 vtable+0x288 と差の適用 vtable+0x29C/+0x2A4、`0x1150 ResetHealth` は 0x5F1910(ref,8) と vtable+0x2A4(8, 差, 0)。
- **player 固定フィールド** (`DAT_00b333c4`):
  - 0x10F8 ModPCFame / 0x10FC SetPCFame → `[player+0x6F4]`
  - 0x10FD SetPCInfamy → `[player+0x6F8]` (+0x6FC=0)
  - 0x1111 EnableFastTravel → `[player+0x5A9]`
  - 0x114E SetShowQuestItems → `[player+0x200]`
  - 0x116C SetPlayerInSEWorld → `[player+0x116]`
  - 0x10AE WakeUpPC → `[player+0x590]/[player+0x594]`
  - 0x1137 ModPCMiscStat → `[player + 0x658 + idx*4] += delta`
- **グローバル byte フラグ**: 0x1159 → `[0xB3C089]`、0x115A → `[0xB3B77C]`、0x115B → `[0xBA7A04]`、0x1164 → `[0xB3BDA5]`（いずれも `(arg != 0)`）。
- **天候**: 0x1104 SetWeather / 0x112D ForceWeather / 0x1158 ReleaseWeatherOverride は 0x542EA0 の weather オブジェクトと 0x542260 / 0x53FB60 を使用。
- **装備/インベントリ**: 0x10EF UnequipItem は 0x5E02E0/0x485E00/0x485FA0 で項目を解決し 0x41F370/0x5F2E70/0x469CD0/0x668CC0/0x5E7230/0x422EE0 系列で解除。0x10AD RemoveAllItems は 0x41E6F0/0x492E70/0x665260。0x10A5 RemoveMe は 0x4D8880/0x5E02E0/0x485E00/0x485FA0/0x665260/0x57A3B0。
- **ファクション**: 0x10C4/0x10C6/0x10C8 SetPCFactionMurder/Steal/Attack は共通形で、Faction の byte+0x34 の bit6/bit4/bit5 を Value の真偽で set/clear し、`vtable+0x40` を引数 4 で呼ぶ（clear は `and byte [eax+0x34],~bit`）。0x10C2 SetPCExpelled は同 byte bit3 と追加の犯罪・追放処理（0x6ECC80/0x4CA970/0x675D50/0x67F0A0..D0/0x68A9F0/0x68B030）。0x10A8 SetFactionReaction / 0x10A9 ModFactionReaction は 0x51F0C0 / 0x51F0F0 を (FactionA, FactionB, Value) で呼ぶ。
- **イベント送出**: 0x1098 RemoveScriptPackage は現在パッケージがあれば `0x4FBF90(ref+0x44, pkg, 0x400)` で OnPackageDone ビットを送る。
- **アニメーション/回転/スケール**: 0x1004 Rotate / 0x1009 SetAngle は 0x4D89D0/0x4D89F0/0x4D8A10（X/Y/Z）と 0x4D7AF0/0x707370、0x113C SetScale は 0x4DB520 と 0x65A2C0 オブジェクト +0x334 更新。
- **メニュー表示**: 0x10D9 ShowClassMenu は 0x5E3320/0x51BEC0/0x662750/0x57AA20、0x10DA ShowRaceMenu=0x57B7E0、0x10DB ShowBirthSignMenu=0x57A9B0、0x10EA ShowSpellMaking=0x5D86C0、0x10EB ShowEnchantment=0x5A1EC0（player 非 0 時）。
- **Oblivion Gate**: 0x10C0 CloseCurrentOblivionGate と 0x1165 ForceCloseOblivionGate は 0x4B8420(0x25) を共通に含むゲートクローズ手順（0x4D8E40/0x4D7630/0x42B470/0x4C97F0/0x4CC070/0x4F2770/0x7C2A40/0x4B7DB0/0x4B8470）。
- **OnActivate 系ラッチ**: 0x10D8 SetDoorDefaultOpen は extra 0x13 bit3 を 0x4D8270/E0(8) で操作（v1035 の extra 0x13 と同機構）。

### 3-2. 特異例・罠

- `0x110C TrapUpdate` と `0x114A AddAchievement` は同一 impl `0x977C50` を共有する `mov al,1; ret` の stub。`AddAchievement` は argdesc 上 Integer 1 個だが handler は引数を読まない（VM の argLen でスキップ）。`trapUpdate` は引数なし。
- `0x10A5 RemoveMe` は除去実行経路と引数評価失敗経路 (`0x50048c je 0x50055d`) が `0x50055f xor al,al; ret` に合流する（除去後の脚本を継続させない）。`0x500564 mov al,1; ret` は ref または Container が 0 のときのみ。`0x1168 DeleteFullActorCopy` は `0x50a3c9 xor al,al` に削除成功経路が合流し、対象外/失敗分岐は `mov al,1; ret`。
- `0x10B7 Wait` は引数 Package を要求し、現在パッケージ `0x5E03A0` と比較して種別 byte `[pkg+0x20]`（2/7/1）で 0x5668E0 / vtable+0x17C を分岐する。警告文字列 "Package %s is not  %s current package" 等を 0x4A7A60 で出す。
- `0x1142 Dispel` は `0x414F80` の戻り値が非 0 のとき AL=0 側へ分岐する（`0x5021d5 jne 0x50218e`）。
- `0x10C4/0x10C6/0x10C8` は 46 insns で同型。`0x10C4` bit6=0x40、`0x10C6` bit4=0x10、`0x10C8` bit5=0x20 を操作し、`vtable+0x40` に `push 4` して通知する。
- `0x111C SetActorFullName` は文字列を `[0x5E02E0(ref)+0xA0]+4` へ 0x4028D0 でコピーし 0x46ABF0 を呼ぶ（名前変更は actor の +0xA0 側文字列）。
- `0x1057 Drop` は vtable+0x100 に (ObjectID, ..., Count, ...) の 10 引数を渡す薄い委譲。
- `0x1055 ShowMap` は `0x57ADD0([0xB394E0], 0, 0, [0xA30634])` を呼ぶ経路がある。

## 4. 未使用制御 5 種

| opcode | TSV table class | 経路 | 結果 |
|---|---|---|---|
| 0x0012 | class7(default) | 0x517036 → 0x4FCA30(0x12) = 0 | 未定義コマンドエラー、AL=0 |
| 0x0013 | class7(default) | 同上 | 同上 |
| 0x0014 | class7(default) | 同上 | 同上 |
| 0x001A | class7(default) | 同上 | 同上 |
| 0x001B | class7(default) | 同上 | 同上 |

- いずれも `0x516B76` の jump table class 7 で default `0x517036` へ入り、`0x4FCA30` の引く関数表は `0x100..0x182` / `0x1000..0x1170` のみのため 0 を返す。エラー文言は `0xA4DB98` の「Unable to find function definition for command %d in script '%s'.」、`0x5170C2/0x5170AA` の `xor al,al` 経由で戻る。

## 5. 更新ファイル

- `tmp/re/v1013_script_opcodes.tsv`: 80 行の `meaning` を動作・引数（name/t/opt, max/min）・戻り値に更新し `confidence` を `確定(表+命令)` へ変更。未使用制御 5 行の `meaning` を確定内容へ更新。その他 61 行は不変。
- `tmp/re/v1016_opcode_semantics.md`: §6 に 80 行の確定表（argn, min..max, argdesc, 動作/戻り値）と未使用制御 5 種の裁定を追加。
- `docs/data/corpus_index.tsv` / `docs/data/evidence.tsv`: 本ファイル追加に伴い `scripts/gen_data_tsv.py` で再生成。

## 6. 検証

- 抽出対象の機械確認: `python3 /tmp/opencode/v1036_table.py` → `rows 80`、`v1013_script_opcodes.tsv` の 146 行（観測 141 + 未使用制御 5）と一致。
- 関数表・argdesc 実読: `0xB0AF48` idx 31..531 の 532 行を読み、対象 80 opid すべてで entry・impl・argdesc（argn と optional flag）を確認。
- 逆アセンブル: 80 handler すべてを capstone で関数境界まで走査（`/tmp/opencode/dis_0x*.txt`）。うち 24 件は `docs/Oblivion_decompiled.c` の Ghidra 出力と照合（0x1009,0x1010,0x1057,0x10A8,0x10A9,0x10AD,0x10B2,0x10BB,0x10C0,0x10C2,0x10C4,0x10D8,0x10EF,0x1104,0x110C,0x1126,0x112D,0x1137,0x1141,0x1142,0x114A,0x1154,0x1165,0x116E）。
- ハンドラ別の戻り値確認: 全 80 の末尾 `ret` 前の `mov al,1` / `xor al,al` を走査。通常は AL=1、上記 §2/§3-2 の特異例だけ AL=0 経路あり。
- 文書検査: `python3 scripts/precheck.py tmp/re/v1036_opcode_semantics_80.md tmp/re/v1016_opcode_semantics.md tmp/re/v1013_script_opcodes.tsv` → `precheck: OK`、`python3 scripts/precheck.py` → `precheck: OK`、`git diff --check` → 0、`python3 scripts/test_data_tsv.py` → `DATA TSV INTEGRITY: ALL PASS`（`gen_data_tsv.py` 再生成後）。

## 7. 未確認・残点

- 呼出先の内部挙動（例: 0x4D8880 / 0x492E70 / 0x51F0C0 / 0x5E1B? など）は呼出し引数と戻り値分岐までを確定し、内部の個別フィールド更新までを全関数で逆解析してはいない（v1016 の上位 20 件と同じ範囲。ハンドラの外部契約は確定）。
- `0x110F ModPCSkill` の詳細は v1034 の裁定（0x50D020 共通 impl）を引用。
- 80 行の引数 `type` 番号の名前表記は argdesc の name 文字列をそのまま使用し、型番号 → 言語型の完全対応表は本票では作っていない。
