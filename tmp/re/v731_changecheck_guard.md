id: v731
title: v731 / v732 — 変更検出（FUN_005C28F0 のガード）と `[0xB37D00]` ガード読取
claim: 先行（再開しない）: v696（0x5C28F0 の書き込み全列挙・commit 結論）／v697／v719（[0xB37D00] の同定 = iClassCharactergenClass = formID 0x230E6）／v709（race=0 ガード）／v720（[player+0x184]/[player+0
status: confirmed
kind: 確定
targets: 0xB37D00, 0x104, 0x5C2ABC, 0x184, 0x1DC, 0x170, 0x230E6, 0x5222D0, 0x5C28F0, 0x5C2983, 0x51c090, 0x650
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 005C28F0, status: hypothesis, text: "# v731 / v732 — 変更検出（FUN_005C28F0 のガード）と `[0xB37D00]` ガード読取"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。探索は `/mnt/d/re/objdump_text.txt` + `addr_index.tsv` の grep のみ（raw 行を引用）。"}
  - {target: 005C28F0, status: hypothesis, text: "- 採番: v731 = 変更検出（`FUN_005C28F0` `0x5C28F0..0x5C2A20`、実体は `..0x5C2B41`）。v732 = ガード（`[0xB37D00]` 読取）全件。"}
  - {target: 0x5C297D, status: hypothesis, text: "- 範囲重複: `0x5C297D` の `[0xB37D00]` 読取は v731 優先。`0x5C28F0..0x5C2A20` は本体、`je` 先 `0x5C2ABC` は同関数内の範囲外節。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- 先行（再開しない）: v696（`0x5C28F0` の書き込み全列挙・commit 結論）／v697／v719（`[0xB37D00]` の同定 = `iClassCharactergenClass` = formID `0x230E6`）／v709（race=0 ガード）／v720（`[player+0x184]`/`[player+0x1DC]`）。"}
  - {target: 0x5C28E5, status: hypothesis, text: "関数境界（`int3` padding で確定）: 直前 `0x5C28E5 ret 0x8`＋padding、`0x5C28F0 sub esp,0x8` を頭に、`0x5C2B41 ret`（`0x5C2B42 int3`）まで `[確定(命令)]`。"}
  - {target: 0x8, status: hypothesis, text: "5c28e5: c2 08 00              ret    0x8"}
  - {target: 0x8, status: hypothesis, text: "5c28f0: 83 ec 08              sub    esp,0x8"}
  - {target: 0x5C2986, status: hypothesis, text: "#### 1. 条件分岐の特定（`0x5C2986 je 0x5C2ABC`）`[確定(命令)]`"}
  - {target: 0x184, status: hypothesis, text: "書き込み `[player+0x184]=0`（`0x5C29F1`）/`[player+0x1DC]=0`（`0x5C2A01`）は「非等値枝（fall-through）」でのみ実行され、等値時は `0x5C2ABC` へ飛ぶ。ガード命令列（`objdump_text.txt` 647112-647121）:"}
  - {target: 0xb333c4, status: hypothesis, text: "5c2960: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4      ; ecx = g_thePlayer [0xB333C4]"}
  - {target: 0x170, status: hypothesis, text: "5c2968: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]"}
  - {target: 0x170, status: hypothesis, text: "5c296e: ff d2                 call   edx                            ; eax = player->vfunc_0x170()"}
  - {target: 0xb333c4, status: hypothesis, text: "5c2970: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4"}
  - {target: 0x170, status: hypothesis, text: "5c2976: 8b e8                 mov    ebp,eax                        ; ebp = player->vfunc_0x170()  （後段の 0x5222D0 の this）"}
  - {target: 0x5e3320, status: hypothesis, text: "5c2978: e8 a3 09 02 00        call   0x5e3320                       ; eax = [[...]+0x104]"}
  - {target: 0xb37d00, status: hypothesis, text: "5c297d: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00      ; ecx = [0xB37D00]"}
  - {target: 0xc, status: hypothesis, text: "5c2983: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]        ; cmp [0xB37D00], [[player->vfunc_170()+0x104]+0xC]"}
  - {target: 0x5c2abc, status: hypothesis, text: "5c2986: 0f 84 30 01 00 00     je     0x5c2abc                       ; 等値 → 変更不能枝へ"}
  - {target: 0x5E3320, status: hypothesis, text: "`0x5E3320` の実体（`objdump_text.txt` 690819-690835）は `[[this->vfunc_0x170()]+0x104]` を返す（`0 = NULL` 時）:"}
  - {target: 0x4d7f80, status: hypothesis, text: "5e3323: e8 58 4c ef ff        call   0x4d7f80"}
  - {target: 0x5e3344, status: hypothesis, text: "5e332a: 74 18                 je     0x5e3344"}
  - {target: 0x170, status: hypothesis, text: "5e332e: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]"}
  - {target: 0x5e3344, status: hypothesis, text: "5e333a: 74 08                 je     0x5e3344"}
  - {target: 0x104, status: hypothesis, text: "5e333c: 8b 80 04 01 00 00     mov    eax,DWORD PTR [eax+0x104]"}
  - {target: 0xB37D00, status: hypothesis, text: "**`[0xB37D00] == [ [g_thePlayer→vfunc_0x170() + 0x104] + 0xC ]`**。"}
  - {target: 0x170, status: hypothesis, text: "`vfunc_0x170()` の戻りは NPC ベース（v696 §3 / v691）、その `+0x104` の指す先の `+0xC` は TESForm formID スロット（v719 §3）。`[0xB37D00]` = `iClassCharactergenClass` = `0x230E6`（v719）。すなわち **「そのアクターのクラスが chargen 基底クラス CharactergenClass か」**。"}
  - {target: 0x5C2983, status: hypothesis, text: "- 変化判定の比較は **`0x5C2983` の 1 件のみ**（`FUN_005C28F0` 内）。フィールドパス:"}
  - {target: 0xB333C4, status: hypothesis, text: "- `[0xB333C4]`（g_thePlayer）→ `[vtable+0x170]()`（NPC ベース）→ `[+0x104]`（クラス先）→ `[+0xC]`（formID）"}
  - {target: 0xB37D00, status: hypothesis, text: "- 対する `[0xB37D00]`（`iClassCharactergenClass` = `0x230E6`）"}
  - {target: 0x5C2903, status: hypothesis, text: "- `0x5C2903 test esi,esi`（`0x589B70` 戻り）/ `0x5C2916 test edi,edi`（`0x5898F0` 戻り）/ `0x5C2941 test eax,eax`（`[edi+0x864]`）/"}
  - {target: 0x5C29A0, status: hypothesis, text: "`0x5C29A0|0x5C2A1E test edi,edi`・`0x5C29A5|0x5C2A25 test esi,esi`・`0x5C29B2|0x5C2A32 test eax,eax`・`0x5C29CA|0x5C2A4A test esi,esi`（リスト walk のヌル検査）"}
  - {target: 0x5C2B25, status: hypothesis, text: "- `0x5C2B25 cmp BYTE PTR [edi+0x894],0x0`（`sete cl` で 0x66C580 の引数）"}
  - {target: 0xB37D00, status: hypothesis, text: "- → **変化判定に使うフィールドは `[0xB37D00]` と `[[npcBase+0x104]+0xC]` の 1 対のみ**。`[player+0x184]`/`[player+0x1DC]` は**比較されていない**（下の陰性対照 N1）。"}
  - {target: 0x5C2986, status: hypothesis, text: "- 等値（クラス不変）時 `0x5C2986 je 0x5C2ABC`。`0x5C2ABC` の本体（`objdump_text.txt` 647205-647207, 647208）:"}
  - {target: 0x1, status: hypothesis, text: "5c2abc: 6a 01                 push   0x1"}
  - {target: 0x5222d0, status: hypothesis, text: "5c2ac0: e8 0b f8 f5 ff        call   0x5222d0"}
  - {target: 0x57a7d0, status: hypothesis, text: "5c2ac5: e8 06 7d fb ff        call   0x57a7d0        ; ←ここで非等値枝と合流（共通尾）"}
  - {target: 0x5dcb70, status: hypothesis, text: "5c2ab1: e8 ba a0 01 00        call   0x5dcb70"}
  - {target: 0x10, status: hypothesis, text: "5c2ab6: 8b 7c 24 10           mov    edi,DWORD PTR [esp+0x10]"}
  - {target: 0x5c2ac5, status: hypothesis, text: "5c2aba: eb 09                 jmp    0x5c2ac5"}
  - {target: 0x5C2B25, status: hypothesis, text: "- 共通尾は両枝が通り、最後に `0x5C2B25..0x5C2B41`（`cmp [edi+0x894],0` → `0x66C580` → `pop edi/ebp/esi; add esp,8; ret`）。"}
  - {target: 0x5C298C, status: hypothesis, text: "- → **「変化なし」は早期 return ではない。** revert 塊（`0x5C298C..0x5C2AB6`：リスト walk×2・カメラ `0x6A2280`・`[player+0x184]=0`・`[player+0x1DC]=0`・`0x65FBB0`/`0x65D610`・メニュー再作成 `0x5B3760`/`0x5DCB70`）を**丸ごと飛ばして `0x5C2ABC` へ合流するだけ**（＝書かないだけ）。共通尾と `0x5222D0`（class 再適用）は**両枝で実行**される。"}
  - {target: 0x5C2983, status: hypothesis, text: "- 比較 `0x5C2983` は **commit 関数 `FUN_005C28F0` の内側**（呼び出し元ではなく本体）にある。かつ **revert 塊（`0x5C298C..`）より前＝塊の外**にあり、塊へ入るかを決める**入口ガード**である。→ 「commit 内」でも「revert 塊の外」。"}
  - {target: 0x184, status: hypothesis, text: "1. commit 本体は、revert 塊（`[player+0x184]`/`[player+0x1DC]` リセット・カメラ・リスト revert・メニュー再作成）へ入る前に **`[ [g_thePlayer→vfunc_170()+0x104] + 0xC ] == [0xB37D00]`**（＝アクターのクラスが chargen 基底 CharactergenClass のまま）を比較し、**等しければ revert 塊を丸ごと飛ばす**。"}
  - {target: 005222D0, status: hypothesis, text: "2. 「変化なし」枝でも **`FUN_005222D0(_,1)`（class→derived 再適用）は必ず呼ばれる**（`0x5C29E6` 非等値尾 / `0x5C2AC0` 等値枝）。→ port は「スキップ＝何もしない」ではなく「**revert 塊だけ飛ばし、class 再適用は残す**」形にする。"}
  - {target: 0xB37D00, status: hypothesis, text: "### v732 — `[0xB37D00]` 読取の全件と所属関数"}
  - {target: 0xB37D00, status: hypothesis, text: "`.text` 内の `0xB37D00` 参照は **7 件**（指令テキスト一致）。内訳＝**値読取 5 件**＋**アドレス取得 2 件（init/dtor）**。書き込みは無し（v719 と一致、`[確定(命令)]`）。"}
  - {target: 0x51C095, status: hypothesis, text: "| 1 | `0x51C095` `cmp edx,DWORD PTR ds:0xb37d00` | `FUN_0051C090`（TESClass::isClassSkill, v261/v719） | 値読取 |"}
  - {target: 0x52231F, status: hypothesis, text: "| 2 | `0x52231F` `mov ecx,DWORD PTR ds:0xb37d00` | `FUN_005222D0`（class→derived 再適用, v406/v411/v709） | 値読取 |"}
  - {target: 0x5C297D, status: hypothesis, text: "| 3 | `0x5C297D` `mov ecx,DWORD PTR ds:0xb37d00` | `FUN_005C28F0`（chargen commit cb = v731） | 値読取（v731 優先） |"}
  - {target: 0x66275B, status: hypothesis, text: "| 4 | `0x66275B` `mov ecx,DWORD PTR ds:0xb37d00` | `FUN_00662750`（v719: PC クラス変更） | 値読取 |"}
  - {target: 0x663CB2, status: hypothesis, text: "| 5 | `0x663CB2` `cmp edx,DWORD PTR ds:0xb37d00` | `FUN_00663C50`（class/actor 経路） | 値読取 |"}
  - {target: 0x9EDEAA, status: hypothesis, text: "| 6 | `0x9EDEAA` `mov ecx,0xb37d00` | `0x9EDEA0`（static init thunk） | アドレス取得（ctor `0x419A70`） |"}
  - {target: 0xA20120, status: hypothesis, text: "| 7 | `0xA20120` `mov ecx,0xb37d00` | `0xA20120`（atexit dtor thunk） | アドレス取得（`jmp 0x4055E0`） |"}
  - {target: 0xc, status: hypothesis, text: "51c090: 8b 51 0c              mov    edx,DWORD PTR [ecx+0xc]"}
  - {target: 0xb37d00, status: hypothesis, text: "51c095: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00"}
  - {target: 0x51c0a0, status: hypothesis, text: "51c09b: 75 03                 jne    0x51c0a0"}
  - {target: 0x4, status: hypothesis, text: "51c09d: c2 04 00              ret    0x4"}
  - {target: 0x104, status: hypothesis, text: "5222f5: 8b 87 04 01 00 00     mov    eax,DWORD PTR [edi+0x104]"}
  - {target: 0xc, status: hypothesis, text: "522303: 83 7f 0c 07           cmp    DWORD PTR [edi+0xc],0x7"}
  - {target: 0xb37d00, status: hypothesis, text: "52231f: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00"}
  - {target: 0xc, status: hypothesis, text: "522325: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]"}
  - {target: 0x52232f, status: hypothesis, text: "522328: 75 05                 jne    0x52232f"}
  - {target: 0x6, status: hypothesis, text: "52232a: c6 44 24 06 00        mov    BYTE PTR [esp+0x6],0x0"}
  - {target: 0xb37d00, status: hypothesis, text: "66275b: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00"}
  - {target: 0xc, status: hypothesis, text: "662761: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]"}
  - {target: 0x662a61, status: hypothesis, text: "662764: 0f 85 f7 02 00 00     jne    0x662a61"}
  - {target: 0x650, status: hypothesis, text: "662a61: 8b 83 50 06 00 00     mov    eax,DWORD PTR [ebx+0x650]"}
  - {target: 0xc, status: hypothesis, text: "663caf: 8b 50 0c              mov    edx,DWORD PTR [eax+0xc]"}
  - {target: 0xb37d00, status: hypothesis, text: "663cb2: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00"}
  - {target: 0x663cea, status: hypothesis, text: "663cb8: 74 30                 je     0x663cea"}
  - {target: 0x51c090, status: hypothesis, text: "663ce1: e8 aa 83 eb ff        call   0x51c090"}
  - {target: 0x230e6, status: hypothesis, text: "9edea0: 68 e6 30 02 00        push   0x230e6"}
  - {target: 0xa5b4a8, status: hypothesis, text: "9edea5: 68 a8 b4 a5 00        push   0xa5b4a8"}
  - {target: 0xb37d00, status: hypothesis, text: "9edeaa: b9 00 7d b3 00        mov    ecx,0xb37d00"}
  - {target: 0x419a70, status: hypothesis, text: "9edeaf: e8 bc bb a2 ff        call   0x419a70"}
  - {target: 0xa20120, status: hypothesis, text: "9edeb4: 68 20 01 a2 00        push   0xa20120"}
  - {target: 0xb37d00, status: hypothesis, text: "a20120: b9 00 7d b3 00        mov    ecx,0xb37d00"}
  - {target: 0x4055e0, status: hypothesis, text: "a20125: e9 b6 54 9e ff        jmp    0x4055e0"}
  - {target: 0xB37D00, status: hypothesis, text: "「不一致」= `[0xB37D00] != [class+0xC]`（＝クラスが CharactergenClass でない）。"}
  - {target: 0051C090, status: hypothesis, text: "| 1 | `FUN_0051C090` | **早期 return** `ret 0x4`（`al=0`, `0x51C09D`） | フォールスルー: `[ecx+0x44+i*4]`（i∈[0,7)）を引数と照合し一致で `al=1`（`0x51C0A0..0x51C0C6`, `ret 0x4`）。**メッセージ無し** |"}
  - {target: 005222D0, status: hypothesis, text: "| 2 | `FUN_005222D0` | `[edi+0xc]==7` のときのみ比較。一致→フラグ `[esp+0x6]=0`（`0x52232A`）。後段 `0x52238D cmp BYTE [esp+0x12],0` → `je 0x52246E` で軽い枝 | フラグ `[esp+0x6]=1` のまま（`0x52231D je` のときも 1）。後段で **クラス属性加算枝**（`0x522396..`）を通る。**早期 return / メッセージ無し** |"}
  - {target: 005C28F0, status: hypothesis, text: "| 3 | `FUN_005C28F0`（v731） | `je 0x5C2ABC`（revert 塊スキップ）。**早期 return ではない**（共通尾へ合流） | revert 塊 `0x5C298C..0x5C2AB6` 実行（`[player+0x184]=0` / `[player+0x1DC]=0` 含む）。**メッセージ無し** |"}
  - {target: 00662750, status: hypothesis, text: "| 4 | `FUN_00662750` | body `0x66276A..0x662A5B` を実行し `[ebx+0x650]` を再計算（`0x662A5B mov [ebx+0x650],eax`） | `jne 0x662A61` = **共通尾**（`mov eax,[ebx+0x650]` → `ret`）。**キャッシュ値フォールバック**（既存 `[ebx+0x650]` をそのまま返す）。メッセージ無し |"}
  - {target: 00663C50, status: hypothesis, text: "| 5 | `FUN_00663C50` | `je 0x663CEA`（作業スキップ） | 作業を実行（`0x663CBA..`: `[esi+0x34]`, `0x5E3320`, `0x6ECC80`, **`0x51C090`（isClassSkill）** `0x663CE1`）。**早期 return / メッセージ無し** |"}
  - {target: 0051C090, status: hypothesis, text: "- 全体: **不一致でメッセージを出す reader は 1 件も無い**。早期 `ret` は `FUN_0051C090` の `ret 0x4` のみで、それは**一致枝**。不一致は「重い/別の枝へ落ちる」だけ。"}
  - {target: 005C28F0, status: hypothesis, text: "- 呼び出し関係: `FUN_005C28F0` の共通尾 `0x5C2B20 call 0x6670C0`、その `0x6670D4 call 0x663C50`（reader#5）。→ v731 の commit から `0x6670C0` 経由で reader#5 に到達する。"}
  - {target: 0xB37D00, status: hypothesis, text: "- セル読込/`open`（`0xB37D00` を書き換える型の経路）は存在しない（書き手は static init の 1 件のみ＝v719）。→ **「builder が書き・open が読む」という race 形ではなく、全件がクラス適用ガード**（`[確定(命令)]`）。「builder≠open のどちら側か」の二分は成立しない `[部分確定]`。"}
  - {target: 005C28F0, status: hypothesis, text: "- 原作のガード（`FUN_005C28F0` `0x5C2983`）は **race ではなく class formID**（`[[npcBase+0x104]+0xC]`）を `[0xB37D00]`(=`CharactergenClass`=0x230E6) と比較する。"}
  - {target: 0x230E6, status: hypothesis, text: "`if (npcMgr && player.raceFormID)` → `if (npcMgr && player.classFormID != chargen::kCharactergenClass /*0x230E6*/)`"}
  - {target: 0x5C2986, status: hypothesis, text: "| v731 変化時のみ分岐 | `0x5C2986 je 0x5C2ABC`（等値=不変 / 非等値=変更） | 647112-647121 | `[確定(命令)]` |"}
  - {target: 0xB37D00, status: hypothesis, text: "| v731 比較対象 | `[0xB37D00]` vs `[[g_thePlayer→vfunc_170()+0x104]+0xC]`（＝クラス==CharactergenClass か） | `0x5C2983` / `0x5E3320` | `[確定(命令)]` |"}
  - {target: 0xB37D00, status: hypothesis, text: "| v731 比較対象フィールド全件 | 変化比較は 1 対のみ（`[0xB37D00]` / `[npcBase+0x104]+0xC`）。他 `cmp/test` はヌル検査・`[edi+0x894]` | 647077-647239 | `[確定(命令)]` |"}
  - {target: 0x5C2ABC, status: hypothesis, text: "| v731 変化なし経路 | 早期 return ではなく `0x5C2ABC` へ合流（revert 塊を飛ばすだけ）。`0x5222D0` と共通尾は両枝で実行 | `0x5C2ABC` / `0x5C2ABA` | `[確定(命令)]` |"}
  - {target: 005C28F0, status: hypothesis, text: "| v731 commit 内外 | commit 関数 `FUN_005C28F0` の内側、revert 塊の外（入口ガード） | `0x5C2983` 位置 | `[確定(命令)]` |"}
  - {target: 0051C090, status: hypothesis, text: "| v732 所属関数 | `FUN_0051C090`/`FUN_005222D0`/`FUN_005C28F0`/`FUN_00662750`/`FUN_00663C50`（＋init `0x9EDEA0`/dtor `0xA20120`） | named_funcs / objdump | `[確定(命令)]` |"}
  - {target: 0x51C090, status: hypothesis, text: "| v732 不一致時挙動 | メッセージ 0 件。早期 `ret` は `0x51C090` の一致枝のみ。不一致は重い/別枝へ（#4 はキャッシュフォールバック） | §v732-2 | `[確定(命令)]` |"}
  - {target: 0x184, status: hypothesis, text: "- **N1（`[player+0x184]`/`[player+0x1DC]` は比較対象でない）**: `FUN_005C28F0` 内で `+0x184]`/`+0x1dc]` は**書き 2 件のみ**（`0x5C29F1` / `0x5C2A01`）、読取 0 件。→ 「184/1DC が分岐の比較対象」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。"}
  - {target: 0xB37D00, status: hypothesis, text: "- **N2（`[0xB37D00]` は可変でない）**: `.text` の `0xB37D00` 参照 7 件は読み 5＋アドレス 2 のみ、書きは static init `0x9EDEAA` の 1 件。→ 「実行時に書き換わる race/current グローバル」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。"}
  - {target: 0x51C09D, status: hypothesis, text: "- **N3（一致/不一致で実際に別経路）**: reader#1〜#5 すべてで等値枝と非等値枝が異なるアドレスへ分岐（`0x51C09D` / `0x52232A` / `0x5C2ABC` / `0x662A61` / `0x663CEA`）。→ 「分岐が実在せず素通り」仮説を否定 `[確定(命令)]`。判定: PASS。"}
  - {target: 005222D0, status: hypothesis, text: "- **U-1**: `FUN_005222D0` のフラグ `[esp+0x6]`（`0x522318`/`0x52232A`）の消費箇所の厳密対応。esp シフト（`push esi/ebx/ebp/esi/0` + `add esp,8`＝+12、途中 `0x52235F push ebx`＝−4）を数えると `0x52238D`/`0x5224CE` の `[esp+0x12]` が候補だが、命令単位の対応は未確定 `[部分確定]`。"}
  - {target: 0x104, status: hypothesis, text: "- **U-3**: port の `Player` に class formID フィールドがあるか（差分行の実フィールド名）。原作は NPC ベースの `+0x104` 経由クラスのため、port の Player 写像は未確認 `[未確定]`。"}
  - {target: 0x5C297F, status: hypothesis, text: "- **U-4**: v719 §3 が引用する VA（`0x5C297F`/`0x522321`）は objdump の**命令開始**（`0x5C297D`/`0x52231F`）と 2 バイトずれる（`8B 0D` の直後のオペランド先頭を指すため）。同一読取で、命令形は一致 `[確定(命令)]`（識別の再開はしない）。"}
  - {target: 005C28F0, status: hypothesis, text: "- 2026-12-08 起票。探索は `objdump_text.txt` + `addr_index.tsv` の grep のみ（capstone 不使用）。v731 = `FUN_005C28F0` の変化ガード（`0x5C2986` / `[0xB37D00]` vs `[[npcBase+0x104]+0xC]`）、変化なし枝は revert 塊スキップ＋共通尾合流。v732 = `[0xB37D00]` 読取 5 件＋addr 2 件、所属 5 関数、不一致はメッセージ無し・早期 ret は `0x51C090` 一致枝のみ。port 差分 = `chargen_commit.cpp:40` の `player.raceFormID` → class-vs-CharactergenClass。"}
  - {target: 0x5C28F0, status: hypothesis, text: "- 範囲: v731 `0x5C28F0..0x5C2A20`（実体 `..0x5C2B41`）、v732 ガード全件。`0x5C297D` は v731 優先。"}
  - {target: 005C28F0, status: hypothesis, text: "- 台帳追記用（1 行）: `v731/v732 = FUN_005C28F0 の変化ガードは [0xB37D00](CharactergenClass 0x230E6) vs [[g_thePlayer→vfunc_170()+0x104]+0xC]（0x5C2983、je 0x5C2ABC）。不変時は revert 塊（[player+0x184]/[player+0x1DC]=0 含む）を飛ばすだけで早期 return せず、0x5222D0(class 再適用) と共通尾は両枝実行。v732: [0xB37D00] 値読取 5 件=FUN_0051C090/0x5222D0/0x5C28F0/0x662750/0x663C50、addr 2 件=init 0x9EDEA0/dtor 0xA20120、書き 0。不一致でメッセージ無し、早期 ret は 0x51C090 の一致枝のみ。port 差分 1 行: chargen_commit.cpp:40 の player.raceFormID を class-vs-CharactergenClass へ [確定(命令)]`"}
値表: claims.tsv#40195-40301, targets.tsv

# v731 / v732 — 変更検出（FUN_005C28F0 のガード）と `[0xB37D00]` ガード読取

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。探索は `/mnt/d/re/objdump_text.txt` + `addr_index.tsv` の grep のみ（raw 行を引用）。
- 採番: v731 = 変更検出（`FUN_005C28F0` `0x5C28F0..0x5C2A20`、実体は `..0x5C2B41`）。v732 = ガード（`[0xB37D00]` 読取）全件。
- 範囲重複: `0x5C297D` の `[0xB37D00]` 読取は v731 優先。`0x5C28F0..0x5C2A20` は本体、`je` 先 `0x5C2ABC` は同関数内の範囲外節。
- 先行（再開しない）: v696（`0x5C28F0` の書き込み全列挙・commit 結論）／v697／v719（`[0xB37D00]` の同定 = `iClassCharactergenClass` = formID `0x230E6`）／v709（race=0 ガード）／v720（`[player+0x184]`/`[player+0x1DC]`）。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。

---

## 事実

### v731 — `FUN_005C28F0` の「変化時のみ」条件

関数境界（`int3` padding で確定）: 直前 `0x5C28E5 ret 0x8`＋padding、`0x5C28F0 sub esp,0x8` を頭に、`0x5C2B41 ret`（`0x5C2B42 int3`）まで `[確定(命令)]`。
raw（`objdump_text.txt` 647070-647077 / 647237-647239）:
```
5c28e5: c2 08 00              ret    0x8
5c28f0: 83 ec 08              sub    esp,0x8
...
5c2b41: c3                    ret
5c2b42: cc                    int3
```

#### 1. 条件分岐の特定（`0x5C2986 je 0x5C2ABC`）`[確定(命令)]`

書き込み `[player+0x184]=0`（`0x5C29F1`）/`[player+0x1DC]=0`（`0x5C2A01`）は「非等値枝（fall-through）」でのみ実行され、等値時は `0x5C2ABC` へ飛ぶ。ガード命令列（`objdump_text.txt` 647112-647121）:
```
5c2960: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4      ; ecx = g_thePlayer [0xB333C4]
5c2966: 8b 01                 mov    eax,DWORD PTR [ecx]            ; vtable
5c2968: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]
5c296e: ff d2                 call   edx                            ; eax = player->vfunc_0x170()
5c2970: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4
5c2976: 8b e8                 mov    ebp,eax                        ; ebp = player->vfunc_0x170()  （後段の 0x5222D0 の this）
5c2978: e8 a3 09 02 00        call   0x5e3320                       ; eax = [[...]+0x104]
5c297d: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00      ; ecx = [0xB37D00]
5c2983: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]        ; cmp [0xB37D00], [[player->vfunc_170()+0x104]+0xC]
5c2986: 0f 84 30 01 00 00     je     0x5c2abc                       ; 等値 → 変更不能枝へ
```
`0x5E3320` の実体（`objdump_text.txt` 690819-690835）は `[[this->vfunc_0x170()]+0x104]` を返す（`0 = NULL` 時）:
```
5e3320: 56                    push   esi
5e3321: 8b f1                 mov    esi,ecx
5e3323: e8 58 4c ef ff        call   0x4d7f80
5e3328: 84 c0                 test   al,al
5e332a: 74 18                 je     0x5e3344
5e332c: 8b 06                 mov    eax,DWORD PTR [esi]
5e332e: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]
5e3334: 8b ce                 mov    ecx,esi
5e3336: ff d2                 call   edx
5e3338: 85 c0                 test   eax,eax
5e333a: 74 08                 je     0x5e3344
5e333c: 8b 80 04 01 00 00     mov    eax,DWORD PTR [eax+0x104]
5e3342: 5e                    pop    esi
5e3343: c3                    ret
5e3344: 33 c0                 xor    eax,eax
5e3346: 5e                    pop    esi
5e3347: c3                    ret
```
→ **比較対象の断定** `[確定(命令)]`: ガードは
**`[0xB37D00] == [ [g_thePlayer→vfunc_0x170() + 0x104] + 0xC ]`**。
`vfunc_0x170()` の戻りは NPC ベース（v696 §3 / v691）、その `+0x104` の指す先の `+0xC` は TESForm formID スロット（v719 §3）。`[0xB37D00]` = `iClassCharactergenClass` = `0x230E6`（v719）。すなわち **「そのアクターのクラスが chargen 基底クラス CharactergenClass か」**。

#### 2. 比較対象フィールドの全件列挙 `[確定(命令)]`

- 変化判定の比較は **`0x5C2983` の 1 件のみ**（`FUN_005C28F0` 内）。フィールドパス:
  - `[0xB333C4]`（g_thePlayer）→ `[vtable+0x170]()`（NPC ベース）→ `[+0x104]`（クラス先）→ `[+0xC]`（formID）
  - 対する `[0xB37D00]`（`iClassCharactergenClass` = `0x230E6`）
- 同関数内の残る `cmp`/`test`（変化判定ではない）:
  - `0x5C2903 test esi,esi`（`0x589B70` 戻り）/ `0x5C2916 test edi,edi`（`0x5898F0` 戻り）/ `0x5C2941 test eax,eax`（`[edi+0x864]`）/
    `0x5C29A0|0x5C2A1E test edi,edi`・`0x5C29A5|0x5C2A25 test esi,esi`・`0x5C29B2|0x5C2A32 test eax,eax`・`0x5C29CA|0x5C2A4A test esi,esi`（リスト walk のヌル検査）
  - `0x5C2B25 cmp BYTE PTR [edi+0x894],0x0`（`sete cl` で 0x66C580 の引数）
- → **変化判定に使うフィールドは `[0xB37D00]` と `[[npcBase+0x104]+0xC]` の 1 対のみ**。`[player+0x184]`/`[player+0x1DC]` は**比較されていない**（下の陰性対照 N1）。

#### 3. 「変化なし」時の経路（書かないだけ／早期 return か）`[確定(命令)]`

- 等値（クラス不変）時 `0x5C2986 je 0x5C2ABC`。`0x5C2ABC` の本体（`objdump_text.txt` 647205-647207, 647208）:
```
5c2abc: 6a 01                 push   0x1
5c2abe: 8b cd                 mov    ecx,ebp
5c2ac0: e8 0b f8 f5 ff        call   0x5222d0
5c2ac5: e8 06 7d fb ff        call   0x57a7d0        ; ←ここで非等値枝と合流（共通尾）
```
- 非等値枝の末尾も同じ合流点へ `jmp`（`objdump_text.txt` 647201-647204）:
```
5c2ab1: e8 ba a0 01 00        call   0x5dcb70
5c2ab6: 8b 7c 24 10           mov    edi,DWORD PTR [esp+0x10]
5c2aba: eb 09                 jmp    0x5c2ac5
```
- 共通尾は両枝が通り、最後に `0x5C2B25..0x5C2B41`（`cmp [edi+0x894],0` → `0x66C580` → `pop edi/ebp/esi; add esp,8; ret`）。
- → **「変化なし」は早期 return ではない。** revert 塊（`0x5C298C..0x5C2AB6`：リスト walk×2・カメラ `0x6A2280`・`[player+0x184]=0`・`[player+0x1DC]=0`・`0x65FBB0`/`0x65D610`・メニュー再作成 `0x5B3760`/`0x5DCB70`）を**丸ごと飛ばして `0x5C2ABC` へ合流するだけ**（＝書かないだけ）。共通尾と `0x5222D0`（class 再適用）は**両枝で実行**される。

#### 4. 比較が commit 内か外か `[確定(命令)]`

- 「commit」= `FUN_005C28F0`（chargen commit cb。v660 で正典化、v696 が書き込みを列挙）。
- 比較 `0x5C2983` は **commit 関数 `FUN_005C28F0` の内側**（呼び出し元ではなく本体）にある。かつ **revert 塊（`0x5C298C..`）より前＝塊の外**にあり、塊へ入るかを決める**入口ガード**である。→ 「commit 内」でも「revert 塊の外」。

#### 5. port 要件（2 行） `[確定(命令)+canon]`

1. commit 本体は、revert 塊（`[player+0x184]`/`[player+0x1DC]` リセット・カメラ・リスト revert・メニュー再作成）へ入る前に **`[ [g_thePlayer→vfunc_170()+0x104] + 0xC ] == [0xB37D00]`**（＝アクターのクラスが chargen 基底 CharactergenClass のまま）を比較し、**等しければ revert 塊を丸ごと飛ばす**。
2. 「変化なし」枝でも **`FUN_005222D0(_,1)`（class→derived 再適用）は必ず呼ばれる**（`0x5C29E6` 非等値尾 / `0x5C2AC0` 等値枝）。→ port は「スキップ＝何もしない」ではなく「**revert 塊だけ飛ばし、class 再適用は残す**」形にする。

### v732 — `[0xB37D00]` 読取の全件と所属関数

`.text` 内の `0xB37D00` 参照は **7 件**（指令テキスト一致）。内訳＝**値読取 5 件**＋**アドレス取得 2 件（init/dtor）**。書き込みは無し（v719 と一致、`[確定(命令)]`）。

| # | VA（指令開始 / 命令） | 所属関数 | 種別 |
|---|---|---|---|
| 1 | `0x51C095` `cmp edx,DWORD PTR ds:0xb37d00` | `FUN_0051C090`（TESClass::isClassSkill, v261/v719） | 値読取 |
| 2 | `0x52231F` `mov ecx,DWORD PTR ds:0xb37d00` | `FUN_005222D0`（class→derived 再適用, v406/v411/v709） | 値読取 |
| 3 | `0x5C297D` `mov ecx,DWORD PTR ds:0xb37d00` | `FUN_005C28F0`（chargen commit cb = v731） | 値読取（v731 優先） |
| 4 | `0x66275B` `mov ecx,DWORD PTR ds:0xb37d00` | `FUN_00662750`（v719: PC クラス変更） | 値読取 |
| 5 | `0x663CB2` `cmp edx,DWORD PTR ds:0xb37d00` | `FUN_00663C50`（class/actor 経路） | 値読取 |
| 6 | `0x9EDEAA` `mov ecx,0xb37d00` | `0x9EDEA0`（static init thunk） | アドレス取得（ctor `0x419A70`） |
| 7 | `0xA20120` `mov ecx,0xb37d00` | `0xA20120`（atexit dtor thunk） | アドレス取得（`jmp 0x4055E0`） |

raw（代表。`objdump_text.txt`）:
```
51c090: 8b 51 0c              mov    edx,DWORD PTR [ecx+0xc]
51c095: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00
51c09b: 75 03                 jne    0x51c0a0
51c09d: c2 04 00              ret    0x4
```
```
5222f5: 8b 87 04 01 00 00     mov    eax,DWORD PTR [edi+0x104]
522303: 83 7f 0c 07           cmp    DWORD PTR [edi+0xc],0x7
52231f: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00
522325: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]
522328: 75 05                 jne    0x52232f
52232a: c6 44 24 06 00        mov    BYTE PTR [esp+0x6],0x0
```
```
66275b: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00
662761: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]
662764: 0f 85 f7 02 00 00     jne    0x662a61
662a61: 8b 83 50 06 00 00     mov    eax,DWORD PTR [ebx+0x650]
662a6b: c3                    ret
```
```
663caf: 8b 50 0c              mov    edx,DWORD PTR [eax+0xc]
663cb2: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00
663cb8: 74 30                 je     0x663cea
663ce1: e8 aa 83 eb ff        call   0x51c090
```
```
9edea0: 68 e6 30 02 00        push   0x230e6
9edea5: 68 a8 b4 a5 00        push   0xa5b4a8
9edeaa: b9 00 7d b3 00        mov    ecx,0xb37d00
9edeaf: e8 bc bb a2 ff        call   0x419a70
9edeb4: 68 20 01 a2 00        push   0xa20120
a20120: b9 00 7d b3 00        mov    ecx,0xb37d00
a20125: e9 b6 54 9e ff        jmp    0x4055e0
```

#### 2. 不一致時の挙動（早期 return / メッセージ / フォールバック）`[確定(命令)]`

「不一致」= `[0xB37D00] != [class+0xC]`（＝クラスが CharactergenClass でない）。

| # | 所属 | 一致時（=CharactergenClass） | 不一致時 |
|---|---|---|---|
| 1 | `FUN_0051C090` | **早期 return** `ret 0x4`（`al=0`, `0x51C09D`） | フォールスルー: `[ecx+0x44+i*4]`（i∈[0,7)）を引数と照合し一致で `al=1`（`0x51C0A0..0x51C0C6`, `ret 0x4`）。**メッセージ無し** |
| 2 | `FUN_005222D0` | `[edi+0xc]==7` のときのみ比較。一致→フラグ `[esp+0x6]=0`（`0x52232A`）。後段 `0x52238D cmp BYTE [esp+0x12],0` → `je 0x52246E` で軽い枝 | フラグ `[esp+0x6]=1` のまま（`0x52231D je` のときも 1）。後段で **クラス属性加算枝**（`0x522396..`）を通る。**早期 return / メッセージ無し** |
| 3 | `FUN_005C28F0`（v731） | `je 0x5C2ABC`（revert 塊スキップ）。**早期 return ではない**（共通尾へ合流） | revert 塊 `0x5C298C..0x5C2AB6` 実行（`[player+0x184]=0` / `[player+0x1DC]=0` 含む）。**メッセージ無し** |
| 4 | `FUN_00662750` | body `0x66276A..0x662A5B` を実行し `[ebx+0x650]` を再計算（`0x662A5B mov [ebx+0x650],eax`） | `jne 0x662A61` = **共通尾**（`mov eax,[ebx+0x650]` → `ret`）。**キャッシュ値フォールバック**（既存 `[ebx+0x650]` をそのまま返す）。メッセージ無し |
| 5 | `FUN_00663C50` | `je 0x663CEA`（作業スキップ） | 作業を実行（`0x663CBA..`: `[esi+0x34]`, `0x5E3320`, `0x6ECC80`, **`0x51C090`（isClassSkill）** `0x663CE1`）。**早期 return / メッセージ無し** |

- 全体: **不一致でメッセージを出す reader は 1 件も無い**。早期 `ret` は `FUN_0051C090` の `ret 0x4` のみで、それは**一致枝**。不一致は「重い/別の枝へ落ちる」だけ。

#### 3. builder 側か open 経路側か `[部分確定]`

- 5 読取の所属は `FUN_0051C090`（技能判定）・`FUN_005222D0`（class→derived 再適用）・`FUN_005C28F0`（chargen commit）・`FUN_00662750`・`FUN_00663C50`。いずれも **chargen / クラス適用側**（commit・再適用・技能判定・クラス変更）。
- 呼び出し関係: `FUN_005C28F0` の共通尾 `0x5C2B20 call 0x6670C0`、その `0x6670D4 call 0x663C50`（reader#5）。→ v731 の commit から `0x6670C0` 経由で reader#5 に到達する。
- セル読込/`open`（`0xB37D00` を書き換える型の経路）は存在しない（書き手は static init の 1 件のみ＝v719）。→ **「builder が書き・open が読む」という race 形ではなく、全件がクラス適用ガード**（`[確定(命令)]`）。「builder≠open のどちら側か」の二分は成立しない `[部分確定]`。

#### 4. port 現行（race=0 参照）との差分（1 行）`[確定(コード)+命令]`

- port 現行: `app/src/main/cpp/game/chargen_commit.cpp:40` `if (npcMgr && player.raceFormID) { npcMgr->applyRaceToPlayer(player, player.raceFormID); ... }`（raceFormID 非 0 を見る）。
- 原作のガード（`FUN_005C28F0` `0x5C2983`）は **race ではなく class formID**（`[[npcBase+0x104]+0xC]`）を `[0xB37D00]`(=`CharactergenClass`=0x230E6) と比較する。
- 差分行（案・1 行）: 上のガード条件の比較対象を `player.raceFormID`（非 0）→ **class formID の `CharactergenClass` 比較**へ替える。例:
  `if (npcMgr && player.raceFormID)` → `if (npcMgr && player.classFormID != chargen::kCharactergenClass /*0x230E6*/)`
  （port の `Player` が class formID を持つかは未確認 → 実フィールド名は `[未確定]`。意味は v719 §含意＝「既定クラスのままなら重い再構築を飛ばす」）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| v731 変化時のみ分岐 | `0x5C2986 je 0x5C2ABC`（等値=不変 / 非等値=変更） | 647112-647121 | `[確定(命令)]` |
| v731 比較対象 | `[0xB37D00]` vs `[[g_thePlayer→vfunc_170()+0x104]+0xC]`（＝クラス==CharactergenClass か） | `0x5C2983` / `0x5E3320` | `[確定(命令)]` |
| v731 比較対象フィールド全件 | 変化比較は 1 対のみ（`[0xB37D00]` / `[npcBase+0x104]+0xC`）。他 `cmp/test` はヌル検査・`[edi+0x894]` | 647077-647239 | `[確定(命令)]` |
| v731 変化なし経路 | 早期 return ではなく `0x5C2ABC` へ合流（revert 塊を飛ばすだけ）。`0x5222D0` と共通尾は両枝で実行 | `0x5C2ABC` / `0x5C2ABA` | `[確定(命令)]` |
| v731 commit 内外 | commit 関数 `FUN_005C28F0` の内側、revert 塊の外（入口ガード） | `0x5C2983` 位置 | `[確定(命令)]` |
| v732 読取全件 | 値読取 5 件＋アドレス 2 件（init/dtor）。書き 0 件 | §v732-1 | `[確定(命令)]` |
| v732 所属関数 | `FUN_0051C090`/`FUN_005222D0`/`FUN_005C28F0`/`FUN_00662750`/`FUN_00663C50`（＋init `0x9EDEA0`/dtor `0xA20120`） | named_funcs / objdump | `[確定(命令)]` |
| v732 不一致時挙動 | メッセージ 0 件。早期 `ret` は `0x51C090` の一致枝のみ。不一致は重い/別枝へ（#4 はキャッシュフォールバック） | §v732-2 | `[確定(命令)]` |
| v732 builder/open | 全件 chargen/クラス側。書き手は static init 1 件のみで「open が読む race」形でない | §v732-3 | `[部分確定]` |

---

## 陰性対照

- **N1（`[player+0x184]`/`[player+0x1DC]` は比較対象でない）**: `FUN_005C28F0` 内で `+0x184]`/`+0x1dc]` は**書き 2 件のみ**（`0x5C29F1` / `0x5C2A01`）、読取 0 件。→ 「184/1DC が分岐の比較対象」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。
- **N2（`[0xB37D00]` は可変でない）**: `.text` の `0xB37D00` 参照 7 件は読み 5＋アドレス 2 のみ、書きは static init `0x9EDEAA` の 1 件。→ 「実行時に書き換わる race/current グローバル」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。
- **N3（一致/不一致で実際に別経路）**: reader#1〜#5 すべてで等値枝と非等値枝が異なるアドレスへ分岐（`0x51C09D` / `0x52232A` / `0x5C2ABC` / `0x662A61` / `0x663CEA`）。→ 「分岐が実在せず素通り」仮説を否定 `[確定(命令)]`。判定: PASS。
- **N4（race=0 ガードは原作に無い）**: `FUN_005C28F0` 内に race fieldID を 0 と比較する `cmp` は無い（変化比較は class formID の 1 件）。→ v709 の `[確定(命令)(negative)]` と一致。判定: PASS。

---

## 未確認

- **U-1**: `FUN_005222D0` のフラグ `[esp+0x6]`（`0x522318`/`0x52232A`）の消費箇所の厳密対応。esp シフト（`push esi/ebx/ebp/esi/0` + `add esp,8`＝+12、途中 `0x52235F push ebx`＝−4）を数えると `0x52238D`/`0x5224CE` の `[esp+0x12]` が候補だが、命令単位の対応は未確定 `[部分確定]`。
- **U-2**: `FUN_00662750`（PC クラス変更）・`FUN_00663C50` の正式名/役割。v719 は前者を「PC クラス変更」とのみ記載、後者は無名 `[未確定]`。
- **U-3**: port の `Player` に class formID フィールドがあるか（差分行の実フィールド名）。原作は NPC ベースの `+0x104` 経由クラスのため、port の Player 写像は未確認 `[未確定]`。
- **U-4**: v719 §3 が引用する VA（`0x5C297F`/`0x522321`）は objdump の**命令開始**（`0x5C297D`/`0x52231F`）と 2 バイトずれる（`8B 0D` の直後のオペランド先頭を指すため）。同一読取で、命令形は一致 `[確定(命令)]`（識別の再開はしない）。

---

## 来歴

- 2026-12-08 起票。探索は `objdump_text.txt` + `addr_index.tsv` の grep のみ（capstone 不使用）。v731 = `FUN_005C28F0` の変化ガード（`0x5C2986` / `[0xB37D00]` vs `[[npcBase+0x104]+0xC]`）、変化なし枝は revert 塊スキップ＋共通尾合流。v732 = `[0xB37D00]` 読取 5 件＋addr 2 件、所属 5 関数、不一致はメッセージ無し・早期 ret は `0x51C090` 一致枝のみ。port 差分 = `chargen_commit.cpp:40` の `player.raceFormID` → class-vs-CharactergenClass。
- 範囲: v731 `0x5C28F0..0x5C2A20`（実体 `..0x5C2B41`）、v732 ガード全件。`0x5C297D` は v731 優先。
- 台帳追記用（1 行）: `v731/v732 = FUN_005C28F0 の変化ガードは [0xB37D00](CharactergenClass 0x230E6) vs [[g_thePlayer→vfunc_170()+0x104]+0xC]（0x5C2983、je 0x5C2ABC）。不変時は revert 塊（[player+0x184]/[player+0x1DC]=0 含む）を飛ばすだけで早期 return せず、0x5222D0(class 再適用) と共通尾は両枝実行。v732: [0xB37D00] 値読取 5 件=FUN_0051C090/0x5222D0/0x5C28F0/0x662750/0x663C50、addr 2 件=init 0x9EDEA0/dtor 0xA20120、書き 0。不一致でメッセージ無し、早期 ret は 0x51C090 の一致枝のみ。port 差分 1 行: chargen_commit.cpp:40 の player.raceFormID を class-vs-CharactergenClass へ [確定(命令)]`
