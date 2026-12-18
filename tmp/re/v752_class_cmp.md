id: v752
title: v752 — `iClassCharactergenClass`（`0xB37D00`）の比較相手 5 件と書き込み元
claim: 判定語: [確定(命令)] / [部分確定] / [未確定] / [確定(命令)(negative)]。xOBSE は仮説供給元（~/xobse）。
status: confirmed
kind: 確定
targets: 0xB37D00, 0x104, 0x5E3320, 0x230E6, 0x419AA3, 0x419a70, 0x170, 0x51c097, 0x522321, 0x5C2986, 0x5c297f, 0x66275d
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0xB37D00, status: hypothesis, text: "# v752 — `iClassCharactergenClass`（`0xB37D00`）の比較相手 5 件と書き込み元"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`、file offset = VA − `0x400C00`）。先頭で md5 再確認済み。"}
  - {target: 0xB37D00, status: hypothesis, text: "- 先行（再開しない）: v719（`[0xB37D00]` = `iClassCharactergenClass` = `0x230E6`）／v731（changes guard `0x5C2983`）／v732（読取 7 件・書き 0 件の内訳）。"}
  - {target: 0xB37D00, status: hypothesis, text: "`0xB37D00` の LE 絶対（`00 7d b3 00`）は `.text` に 7 件（zword `search_bytes`、`total=7`, `status=complete`）:"}
  - {target: 0x51c097, status: hypothesis, text: "| 1 | `0x51c097` | 値読取（compare） | `0x51C090` |"}
  - {target: 0x522321, status: hypothesis, text: "| 2 | `0x522321` | 値読取（load） | `0x5222D0` |"}
  - {target: 0x5c297f, status: hypothesis, text: "| 3 | `0x5c297f` | 値読取（load） | `0x5C28F0` |"}
  - {target: 0x66275d, status: hypothesis, text: "| 4 | `0x66275d` | 値読取（load） | `0x6623D0` |"}
  - {target: 0x663cb4, status: hypothesis, text: "| 5 | `0x663cb4` | 値読取（compare） | `0x663AA0` |"}
  - {target: 0x9edeab, status: hypothesis, text: "| 6 | `0x9edeab` | アドレス取得（`mov ecx,0xb37d00`／ctor 呼出） | `0x9EDEA0` |"}
  - {target: 0xa20121, status: hypothesis, text: "| 7 | `0xa20121` | アドレス取得（thunk `mov ecx,0xb37d00`） | thunk `0xA20120` |"}
  - {target: 0x51C097, status: hypothesis, text: "**site #1 `0x51C097`**（objdump 415219-415223） — `FUN_0051C090`（TESClass::isClassSkill, v261/v719）:"}
  - {target: 0xc, status: hypothesis, text: "51c090: 8b 51 0c              mov    edx,DWORD PTR [ecx+0xc]"}
  - {target: 0xb37d00, status: hypothesis, text: "51c095: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00   ; ← 0x51C097"}
  - {target: 0x51c0a0, status: hypothesis, text: "51c09b: 75 03                 jne    0x51c0a0"}
  - {target: 0x4, status: hypothesis, text: "51c09d: c2 04 00              ret    0x4"}
  - {target: 0x51C090, status: hypothesis, text: "- 相手オペランド = **`edx`**（`cmp` の左辺）。`edx` は `0x51C090 mov edx,[ecx+0xc]` で読込。`ecx` = `FUN_0051C090` の this。呼出元 `0x663CE1` は `mov ecx,eax`（`eax` = `0x5E3320` 戻り）。"}
  - {target: 0x104, status: hypothesis, text: "- 相手 = **`[[npcBase+0x104]+0xC]`**（TESClass formID スロット）。"}
  - {target: 0x522321, status: hypothesis, text: "**site #2 `0x522321`**（objdump 424751-424764） — `FUN_005222D0`（class→derived 再適用, v406/v411/v709）:"}
  - {target: 0x104, status: hypothesis, text: "5222f5: 8b 87 04 01 00 00     mov    eax,DWORD PTR [edi+0x104]"}
  - {target: 0xc, status: hypothesis, text: "522303: 83 7f 0c 07           cmp    DWORD PTR [edi+0xc],0x7"}
  - {target: 0xb37d00, status: hypothesis, text: "52231f: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00   ; ← 0x522321"}
  - {target: 0xc, status: hypothesis, text: "522325: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]"}
  - {target: 0x52232f, status: hypothesis, text: "522328: 75 05                 jne    0x52232f"}
  - {target: 0xc, status: hypothesis, text: "- 相手オペランド = **`[eax+0xc]`**。`eax` = `[edi+0x104]`（`0x5222F5`）。`edi` = `FUN_005222D0` の this（`0x5222D4 mov edi,ecx`）。"}
  - {target: 0x104, status: hypothesis, text: "- 相手 = **`[[edi+0x104]+0xC]`** = `[[npcBase+0x104]+0xC]`（`edi` = npcBase）。"}
  - {target: 0x5C2986, status: hypothesis, text: "**site #3（= 変化ガード `0x5C2986` の load）`0x5C297F`**（objdump 647116-647122） — `FUN_005C28F0`（chargen commit, v731）:"}
  - {target: 0xb333c4, status: hypothesis, text: "5c2970: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4"}
  - {target: 0x5e3320, status: hypothesis, text: "5c2978: e8 a3 09 02 00        call   0x5e3320"}
  - {target: 0xb37d00, status: hypothesis, text: "5c297d: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00   ; ← 0x5C297F"}
  - {target: 0xc, status: hypothesis, text: "5c2983: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]"}
  - {target: 0x5c2abc, status: hypothesis, text: "5c2986: 0f 84 30 01 00 00     je     0x5c2abc"}
  - {target: 0xc, status: hypothesis, text: "- 相手オペランド = **`[eax+0xc]`**。`eax` = `0x5E3320` 戻り（`0x5C2978` の call、引数 `ecx = ds:0xb333c4`）。"}
  - {target: 0x5E3320, status: hypothesis, text: "- 相手 = **`[[0x5E3320]+0xC]`** = `[[npcBase+0x104]+0xC]`。"}
  - {target: 0x5C2986, status: hypothesis, text: "- `0x5C2986 je 0x5C2ABC` が v731 の変化ガード。**この直前で `0xB37D00` は読取のみ（書込なし）**。"}
  - {target: 0x66275D, status: hypothesis, text: "**site #4 `0x66275D`**（objdump 870146-870152） — `FUN_00662750`（PC クラス変更, v719）:"}
  - {target: 0x10, status: hypothesis, text: "662750: 83 ec 10              sub    esp,0x10"}
  - {target: 0x5e3320, status: hypothesis, text: "662756: e8 c5 0b f8 ff        call   0x5e3320"}
  - {target: 0xb37d00, status: hypothesis, text: "66275b: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00   ; ← 0x66275D"}
  - {target: 0xc, status: hypothesis, text: "662761: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]"}
  - {target: 0x662a61, status: hypothesis, text: "662764: 0f 85 f7 02 00 00     jne    0x662a61"}
  - {target: 0xc, status: hypothesis, text: "- 相手オペランド = **`[eax+0xc]`**。`eax` = `0x5E3320` 戻り（`0x662756` の call、引数 `ecx` = 関数の this）。"}
  - {target: 0x5E3320, status: hypothesis, text: "- 相手 = **`[[0x5E3320]+0xC]`** = `[[npcBase+0x104]+0xC]`。"}
  - {target: 0x663CB4, status: hypothesis, text: "**site #5 `0x663CB4`**（objdump 872164-872168） — `FUN_00663C50`（class/actor 経路, v732 無名）:"}
  - {target: 0x5e3320, status: hypothesis, text: "663caa: e8 71 f6 f7 ff        call   0x5e3320"}
  - {target: 0xc, status: hypothesis, text: "663caf: 8b 50 0c              mov    edx,DWORD PTR [eax+0xc]"}
  - {target: 0xb37d00, status: hypothesis, text: "663cb2: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00   ; ← 0x663CB4"}
  - {target: 0x663cea, status: hypothesis, text: "663cb8: 74 30                 je     0x663cea"}
  - {target: 0xc, status: hypothesis, text: "- 相手オペランド = **`edx`**（`cmp` の左辺）。`edx` = `[eax+0xc]`（`0x663CAF`）。`eax` = `0x5E3320` 戻り（`0x663CAA` の call、`ecx = edi`）。"}
  - {target: 0x5E3320, status: hypothesis, text: "- 相手 = **`[[0x5E3320]+0xC]`** = `[[npcBase+0x104]+0xC]`。"}
  - {target: 0x663CE1, status: hypothesis, text: "- 直後の不一致枝 `0x663CE1` が site #1 の `FUN_0051C090` を呼ぶ（`mov ecx,eax`）。"}
  - {target: 0x5E3320, status: hypothesis, text: "`0x5E3320` の実体（objdump 690819-690835、v731 と同一。再掲）:"}
  - {target: 0x4d7f80, status: hypothesis, text: "5e3323: e8 58 4c ef ff        call   0x4d7f80"}
  - {target: 0x170, status: hypothesis, text: "5e332e: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]"}
  - {target: 0x170, status: hypothesis, text: "5e3336: ff d2                 call   edx                        ; eax = this->vfunc_0x170() = npcBase"}
  - {target: 0x104, status: hypothesis, text: "5e333c: 8b 80 04 01 00 00     mov    eax,DWORD PTR [eax+0x104]  ; eax = [npcBase+0x104] = npcClass"}
  - {target: 0x5E3320, status: hypothesis, text: "→ `0x5E3320` は **`[npcBase+0x104]`**（`npcBase` = `this->vfunc_0x170()` 戻り）を返す。各呼出元は `[戻り+0xC]` を読む。"}
  - {target: 0x104, status: hypothesis, text: "**全 5 site の相手は同一 1 種**（`[npcBase+0x104]+0xC` = NPC のクラス formID スロット）。差は (a) `npcBase` の取得方法（`0x5E3320` 経由 / `[edi+0x104]` 直読み / helper 引数）と (b) INI 値が左辺か右辺かのみ。"}
  - {target: 0xB37D00, status: hypothesis, text: "#### 2a. `0xB37D00` に値を入れる唯一の式"}
  - {target: 0xb37d00, status: hypothesis, text: "`.text` 内に `mov ds:0xb37d00,reg`（`89 05 00 7d b3 00`）／`mov ds:...,eax`（`a3 00 7d b3 00`）形の**絶対ストアは存在しない**（search_bytes の 7 件に該当なし）。値を入れるのは**ポインタ経由のストア 1 件**のみ。"}
  - {target: 0x230e6, status: hypothesis, text: "9edea0: 68 e6 30 02 00        push   0x230e6        ; arg2 = 値 0x230E6"}
  - {target: 0xa5b4a8, status: hypothesis, text: "9edea5: 68 a8 b4 a5 00        push   0xa5b4a8       ; arg1 = 名前 \"iClassCharactergenClass\""}
  - {target: 0xb37d00, status: hypothesis, text: "9edeaa: b9 00 7d b3 00        mov    ecx,0xb37d00   ; this = 0xB37D00"}
  - {target: 0x419a70, status: hypothesis, text: "9edeaf: e8 bc bb a2 ff        call   0x419a70"}
  - {target: 0xa20120, status: hypothesis, text: "9edeb4: 68 20 01 a2 00        push   0xa20120"}
  - {target: 0x981fb4, status: hypothesis, text: "9edeb9: e8 f6 40 f9 ff        call   0x981fb4       ; dtor thunk 登録"}
  - {target: 0x419A70, status: hypothesis, text: "ストア側（objdump 34265-34270、`0x419A70`）:"}
  - {target: 0xB37D00, status: hypothesis, text: "419a92: 8b f1                 mov    esi,ecx            ; esi = this = 0xB37D00"}
  - {target: 0x1c, status: hypothesis, text: "419a98: 8b 44 24 1c           mov    eax,DWORD PTR [esp+0x1c]   ; eax = arg1 = 0xa5b4a8 (name)"}
  - {target: 0x20, status: hypothesis, text: "419a9c: 8b 4c 24 20           mov    ecx,DWORD PTR [esp+0x20]   ; ecx = arg2 = 0x230e6 (value)"}
  - {target: 0x4, status: hypothesis, text: "419aa0: 89 46 04              mov    DWORD PTR [esi+0x4],eax    ; [0xB37D04] = 名前ポインタ"}
  - {target: 0xB37D00, status: hypothesis, text: "419aa3: 89 0e                 mov    DWORD PTR [esi],ecx        ; [0xB37D00] = 0x230E6   ← 書き込み元の式"}
  - {target: 0x18, status: hypothesis, text: "（prologue は 6 push = `0x18` → `ret` が `[esp+0x18]`、arg1 が `[esp+0x1c]`、arg2 が `[esp+0x20]`。）"}
  - {target: 0x419AA3, status: hypothesis, text: "- **書き込み元の式** = `0x419AA3 mov DWORD PTR [esi],ecx`（`esi` = `this` = `0xB37D00`、`ecx` = arg2 = `0x230E6`）。"}
  - {target: 0x9EDEA0, status: hypothesis, text: "- 値の供給は `0x9EDEA0 push 0x230e6`（caller 側）+ `0x9EDEAF call 0x419a70`（`ecx = 0xB37D00`）。"}
  - {target: 0xa5b4a8, status: hypothesis, text: "- 名前側: `0xa5b4a8` = `iClassCharactergenClass`（file offset `0x65A6A8`、実測: `69 43 6c 61 73 73 …` = `\"iClassCharactergenClass\\0\"`）。"}
  - {target: 0xA20120, status: hypothesis, text: "- 残り 1 件 `0xA20120` は dtor thunk（`b9 00 7d b3 00  e9 b6 54 9e ff` = `mov ecx,0xb37d00; jmp 0x4055e0`）。`0x9EDEB4 push 0xa20120` で登録されるのみで、**実行時ライターではない**。"}
  - {target: 0xB37D00, status: hypothesis, text: "- → `0xB37D00` の値は **static init（`0x9EDEAA`）で `0x230E6` に確定**し、commit ガード（`0x5C2986` 周辺）では**読取のみ**。commit 直前に `0xB37D00` へ値を入れる経路は**無い**（`[確定(命令)(negative)]`）。"}
  - {target: 0x5E3320, status: hypothesis, text: "相比される値の取得経路（site #2 と `0x5E3320` で同形）:"}
  - {target: 0x5222F5, status: hypothesis, text: "- site #2: `0x5222F5 mov eax,[edi+0x104]` → `0x522325 cmp ecx,[eax+0xc]`"}
  - {target: 0x5E3320, status: hypothesis, text: "- site #3/#4/#5/#1: `0x5E3320` 戻り（= `[npcBase+0x104]`）→ `[戻り+0xC]`"}
  - {target: 0x104, status: hypothesis, text: "→ **class 経路 = `[ [npcBase+0x104] + 0xC ]`**（`npcBase` = NPC ベース）。"}
  - {target: 005222D0, status: hypothesis, text: "- `npcBase` の取得: site #2 は `edi`（= `FUN_005222D0` の this）、site #3/#4/#5 は `0x5E3320` 内部の `this->vfunc_0x170()`。"}
  - {target: 0x104, status: hypothesis, text: "- `2749: TESClass* npcClass; // 104`（`class TESNPC : public TESActorBase`）→ `[npcBase+0x104]` = `TESNPC::npcClass`（`TESClass*`）。"}
  - {target: 0xC, status: hypothesis, text: "- `450: UInt32 refID; // 00C`（`class TESForm`）→ `[npcClass+0xC]` = `TESClass` の formID。"}
  - {target: 0xC, status: hypothesis, text: "- → 比較値は **アクタ NPC の `TESClass` formID**。v731 の「`+0xC` は TESForm formID スロット」と一致。hint の `[npcBase+0x104]+0xC` と同形。"}
  - {target: 005C28F0, status: hypothesis, text: "- 変化ガード（`FUN_005C28F0` `0x5C2986`）は、5 読取すべてと同一の対で判定する:"}
  - {target: 0xB37D00, status: hypothesis, text: "**`[0xB37D00]`（`iClassCharactergenClass`, static init `0x9EDEAA`→`0x419AA3` で `0x230E6` を格納、commit 中は書込なし）` vs [[npcBase+0x104]+0xC]`（NPC の TESClass formID）**。"}
  - {target: 0x51C097, status: hypothesis, text: "| #1 `0x51C097` の相手 | `edx=[ecx+0xc]`、`ecx`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 415219-415223 / `0x663CE1` | `[確定(命令)]` |"}
  - {target: 0x522321, status: hypothesis, text: "| #2 `0x522321` の相手 | `[eax+0xc]`、`eax=[edi+0x104]` → `[[edi+0x104]+0xC]` | 424751-424764 | `[確定(命令)]` |"}
  - {target: 0x5C297F, status: hypothesis, text: "| #3 `0x5C297F`（ガード）の相手 | `[eax+0xc]`、`eax`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 647116-647122 | `[確定(命令)]` |"}
  - {target: 0x66275D, status: hypothesis, text: "| #4 `0x66275D` の相手 | `[eax+0xc]`、`eax`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 870146-870152 | `[確定(命令)]` |"}
  - {target: 0x663CB4, status: hypothesis, text: "| #5 `0x663CB4` の相手 | `edx=[eax+0xc]`、`eax`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 872164-872168 | `[確定(命令)]` |"}
  - {target: 0xB37D00, status: hypothesis, text: "| `0xB37D00` の書き込み元の式 | `0x419AA3 mov [esi],ecx`（`esi`=this=`0xB37D00`, `ecx`=arg2=`0x230E6`）、caller `0x9EDEAA/0x9EDEAF` | 2175115-2175119 / 34265-34270 | `[確定(命令)]` |"}
  - {target: 0x104, status: hypothesis, text: "| actor class 経路 | `[[npcBase+0x104]+0xC]` = `TESNPC::npcClass`(104) の formID(00C) | §2b / xOBSE GameForms.h 2749,450 | `[確定(命令)+xOBSE]` |"}
  - {target: 0x104, status: hypothesis, text: "- **N1（5 件の相手がばらばらでない）**: 5 site すべて `cmp` の反対側の実体は同一の `[[npcBase+0x104]+0xC]`（NPC の `TESClass` formID）で、相違は `npcBase` の取得法および INI 値の左右辺のみ（#1/#5 は class 左辺、#2/#3/#4 は INI 左辺）。→ 「site ごとに別オブジェクトと比較」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。"}
  - {target: 0x104, status: hypothesis, text: "- **N2（片方の site だけを見て結論しない）**: #2（`[edi+0x104]` 直読み）と #3/#4/#5（`0x5E3320` 経由）は取得法が異なるが、`0x5E3320` 実体が `[npcBase+0x104]` を返すため実体は一致。#1 は helper 引数経由で同じ値を渡される（`0x663CE1 mov ecx,eax`、`eax`= `0x5E3320` 戻り）。→ 全 5 件で独立に確認 `[確定(命令)]`。判定: PASS。"}
  - {target: 0xB37D00, status: hypothesis, text: "- **N3（commit 直前に `0xB37D00` へ書く経路がある）**: `0xB37D00` の絶対ストア（`89 05`/`a3`）は `.text` に 0 件。static init の `0x419AA3` 以外に値を入れる式は無い。`0x5C298C..` の commit 本体にも `0xB37D00` 宛の書込は無い。→ 「commit が設定値を書き戻す」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。"}
  - {target: 0x522303, status: hypothesis, text: "- **U-1**: site #2 の `0x522303 cmp DWORD PTR [edi+0xc],0x7`（`+0xC` を `7` と比較）の意味。xOBSE では `TESForm +0x0C = refID` のため、値 `7` は特殊 formID（player 判定等）と推定されるが、断定はしない `[未確定]`（本項の判定には不要）。"}
  - {target: 0x5E3320, status: hypothesis, text: "- **U-2**: `0x5E3320` 内部 `0x4D7F80`（前置判定）と `this->vfunc_0x170()` の正確な仮想関数名。`this` = `ds:0xb333c4`（g_thePlayer）で、戻りが NPC ベース（v731）とは一致するが、仮想関数名は未確定 `[未確定]`。"}
  - {target: 0x419A70, status: hypothesis, text: "- **U-3**: `0x419A70` の他呼出元（`xrefs` 不可のため未列挙）。`0xB37D00` 宛の stores が他にもあるか（`this`=`0xB37D00` で呼ばれる別箇所）は未確認 `[未確定]`。ただし `0xB37D00` の絶対参照は 7 件で全列挙済みのため、別箇所から書かれても式は同一形。"}
  - {target: 0xB37D00, status: hypothesis, text: "- 2026-12-08 起票（item 4 新規 2 点のみ）。md5 再確認 → `0xB37D00` の LE 絶対 7 件を zword `search_bytes` で全列挙 → 5 site の前後 raw を objdump から引用 → 指示「片方だけ見て結論しない」に従い 5 件を独立に確認。"}
  - {target: 0x104, status: hypothesis, text: "- 結果: 5 site の比較相手は同一（`[[npcBase+0x104]+0xC]` = NPC の `TESClass` formID）。書き込み元の式 = `0x419AA3 mov DWORD PTR [esi],ecx`（static init `0x9EDEAF call 0x419A70`、`esi`=this=`0xB37D00`, `ecx`=`0x230E6`）。commit（`0x5C2986` 周辺）で `0xB37D00` への書込は無し。actor class 経路の xOBSE 照合 = `TESNPC::npcClass // 104` / `TESForm::refID // 00C`。"}
  - {target: 0xB37D00, status: hypothesis, text: "- 台帳追記用（1 行）: `v752 = iClassCharactergenClass(0xB37D00) の相比相手 5 site（0x51C097/0x522321/0x5C297F/0x66275D/0x663CB4）は全て [[npcBase+0x104]+0xC]（NPC の TESClass formID, xOBSE GameForms.h:2749 npcClass@104 / :450 refID@00C）で同一。npcBase 取得法のみ差（#2=[edi+0x104]直読み、#3/#4/#5=0x5E3320 戻り、#1=その helper 引数）。0xB37D00 の唯一の値書込 = 0x419AA3 mov [esi],ecx（esi=this=0xB37D00, ecx=arg2=0x230E6）、呼出 0x9EDEAA mov ecx,0xb37d00 / 0x9EDEAF call 0x419a70（name 0xa5b4a8=\"iClassCharactergenClass\"）。絶対ストア 0 件、commit 直前の書込なし [確定(命令)]`"}
値表: claims.tsv#41496-41599, targets.tsv

# v752 — `iClassCharactergenClass`（`0xB37D00`）の比較相手 5 件と書き込み元

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`、file offset = VA − `0x400C00`）。先頭で md5 再確認済み。
- 正典: `/mnt/d/re/objdump_text.txt`（行引用）＋ `/mnt/d/re/addr_index.tsv`（VA→行）。参照探索は zword `search_bytes`（`00 7d b3 00`、LE 絶対）で 7 件を全列挙。**`xrefs` は使わない**（32-bit で incomplete）。
- 先行（再開しない）: v719（`[0xB37D00]` = `iClassCharactergenClass` = `0x230E6`）／v731（changes guard `0x5C2983`）／v732（読取 7 件・書き 0 件の内訳）。
- 判定語: `[確定(命令)]` / `[部分確定]` / `[未確定]` / `[確定(命令)(negative)]`。xOBSE は仮説供給元（`~/xobse`）。
- 本項の新規 2 点のみ: (1) 5 site の相比相手オペランド、(2) 書き込み元の式＋ actor class 経路。

---

## 事実

### 1. 5 site の比較相手オペランド `[確定(命令)]`

`0xB37D00` の LE 絶対（`00 7d b3 00`）は `.text` に 7 件（zword `search_bytes`、`total=7`, `status=complete`）:

| # | VA | 種別 | 所属関数 |
|---|---|---|---|
| 1 | `0x51c097` | 値読取（compare） | `0x51C090` |
| 2 | `0x522321` | 値読取（load） | `0x5222D0` |
| 3 | `0x5c297f` | 値読取（load） | `0x5C28F0` |
| 4 | `0x66275d` | 値読取（load） | `0x6623D0` |
| 5 | `0x663cb4` | 値読取（compare） | `0x663AA0` |
| 6 | `0x9edeab` | アドレス取得（`mov ecx,0xb37d00`／ctor 呼出） | `0x9EDEA0` |
| 7 | `0xa20121` | アドレス取得（thunk `mov ecx,0xb37d00`） | thunk `0xA20120` |

site の VA は **命令開始でなく絶対アドレスオペランドの先頭**（命令開始 = VA − 2）。各サイトの前後（raw 引用、objdump 行番号付き）:

**site #1 `0x51C097`**（objdump 415219-415223） — `FUN_0051C090`（TESClass::isClassSkill, v261/v719）:
```
51c090: 8b 51 0c              mov    edx,DWORD PTR [ecx+0xc]
51c093: 32 c0                 xor    al,al
51c095: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00   ; ← 0x51C097
51c09b: 75 03                 jne    0x51c0a0
51c09d: c2 04 00              ret    0x4
```
- 相手オペランド = **`edx`**（`cmp` の左辺）。`edx` は `0x51C090 mov edx,[ecx+0xc]` で読込。`ecx` = `FUN_0051C090` の this。呼出元 `0x663CE1` は `mov ecx,eax`（`eax` = `0x5E3320` 戻り）。
- 相手 = **`[[npcBase+0x104]+0xC]`**（TESClass formID スロット）。

**site #2 `0x522321`**（objdump 424751-424764） — `FUN_005222D0`（class→derived 再適用, v406/v411/v709）:
```
5222f5: 8b 87 04 01 00 00     mov    eax,DWORD PTR [edi+0x104]
522303: 83 7f 0c 07           cmp    DWORD PTR [edi+0xc],0x7
52231f: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00   ; ← 0x522321
522325: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]
522328: 75 05                 jne    0x52232f
```
- 相手オペランド = **`[eax+0xc]`**。`eax` = `[edi+0x104]`（`0x5222F5`）。`edi` = `FUN_005222D0` の this（`0x5222D4 mov edi,ecx`）。
- 相手 = **`[[edi+0x104]+0xC]`** = `[[npcBase+0x104]+0xC]`（`edi` = npcBase）。

**site #3（= 変化ガード `0x5C2986` の load）`0x5C297F`**（objdump 647116-647122） — `FUN_005C28F0`（chargen commit, v731）:
```
5c2970: 8b 0d c4 33 b3 00     mov    ecx,DWORD PTR ds:0xb333c4
5c2976: 8b e8                 mov    ebp,eax
5c2978: e8 a3 09 02 00        call   0x5e3320
5c297d: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00   ; ← 0x5C297F
5c2983: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]
5c2986: 0f 84 30 01 00 00     je     0x5c2abc
```
- 相手オペランド = **`[eax+0xc]`**。`eax` = `0x5E3320` 戻り（`0x5C2978` の call、引数 `ecx = ds:0xb333c4`）。
- 相手 = **`[[0x5E3320]+0xC]`** = `[[npcBase+0x104]+0xC]`。
- `0x5C2986 je 0x5C2ABC` が v731 の変化ガード。**この直前で `0xB37D00` は読取のみ（書込なし）**。

**site #4 `0x66275D`**（objdump 870146-870152） — `FUN_00662750`（PC クラス変更, v719）:
```
662750: 83 ec 10              sub    esp,0x10
662754: 8b d9                 mov    ebx,ecx
662756: e8 c5 0b f8 ff        call   0x5e3320
66275b: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00   ; ← 0x66275D
662761: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]
662764: 0f 85 f7 02 00 00     jne    0x662a61
```
- 相手オペランド = **`[eax+0xc]`**。`eax` = `0x5E3320` 戻り（`0x662756` の call、引数 `ecx` = 関数の this）。
- 相手 = **`[[0x5E3320]+0xC]`** = `[[npcBase+0x104]+0xC]`。

**site #5 `0x663CB4`**（objdump 872164-872168） — `FUN_00663C50`（class/actor 経路, v732 無名）:
```
663caa: e8 71 f6 f7 ff        call   0x5e3320
663caf: 8b 50 0c              mov    edx,DWORD PTR [eax+0xc]
663cb2: 3b 15 00 7d b3 00     cmp    edx,DWORD PTR ds:0xb37d00   ; ← 0x663CB4
663cb8: 74 30                 je     0x663cea
```
- 相手オペランド = **`edx`**（`cmp` の左辺）。`edx` = `[eax+0xc]`（`0x663CAF`）。`eax` = `0x5E3320` 戻り（`0x663CAA` の call、`ecx = edi`）。
- 相手 = **`[[0x5E3320]+0xC]`** = `[[npcBase+0x104]+0xC]`。
- 直後の不一致枝 `0x663CE1` が site #1 の `FUN_0051C090` を呼ぶ（`mov ecx,eax`）。

`0x5E3320` の実体（objdump 690819-690835、v731 と同一。再掲）:
```
5e3320: 56                    push   esi
5e3321: 8b f1                 mov    esi,ecx
5e3323: e8 58 4c ef ff        call   0x4d7f80
5e332c: 8b 06                 mov    eax,DWORD PTR [esi]
5e332e: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]
5e3336: ff d2                 call   edx                        ; eax = this->vfunc_0x170() = npcBase
5e333c: 8b 80 04 01 00 00     mov    eax,DWORD PTR [eax+0x104]  ; eax = [npcBase+0x104] = npcClass
5e3343: c3                    ret
```
→ `0x5E3320` は **`[npcBase+0x104]`**（`npcBase` = `this->vfunc_0x170()` 戻り）を返す。各呼出元は `[戻り+0xC]` を読む。

**全 5 site の相手は同一 1 種**（`[npcBase+0x104]+0xC` = NPC のクラス formID スロット）。差は (a) `npcBase` の取得方法（`0x5E3320` 経由 / `[edi+0x104]` 直読み / helper 引数）と (b) INI 値が左辺か右辺かのみ。

### 2. 書き込み元の式と actor class 経路 `[確定(命令)]`

#### 2a. `0xB37D00` に値を入れる唯一の式

`.text` 内に `mov ds:0xb37d00,reg`（`89 05 00 7d b3 00`）／`mov ds:...,eax`（`a3 00 7d b3 00`）形の**絶対ストアは存在しない**（search_bytes の 7 件に該当なし）。値を入れるのは**ポインタ経由のストア 1 件**のみ。

呼出側（objdump 2175115-2175119、static init）:
```
9edea0: 68 e6 30 02 00        push   0x230e6        ; arg2 = 値 0x230E6
9edea5: 68 a8 b4 a5 00        push   0xa5b4a8       ; arg1 = 名前 "iClassCharactergenClass"
9edeaa: b9 00 7d b3 00        mov    ecx,0xb37d00   ; this = 0xB37D00
9edeaf: e8 bc bb a2 ff        call   0x419a70
9edeb4: 68 20 01 a2 00        push   0xa20120
9edeb9: e8 f6 40 f9 ff        call   0x981fb4       ; dtor thunk 登録
```
ストア側（objdump 34265-34270、`0x419A70`）:
```
419a92: 8b f1                 mov    esi,ecx            ; esi = this = 0xB37D00
419a98: 8b 44 24 1c           mov    eax,DWORD PTR [esp+0x1c]   ; eax = arg1 = 0xa5b4a8 (name)
419a9c: 8b 4c 24 20           mov    ecx,DWORD PTR [esp+0x20]   ; ecx = arg2 = 0x230e6 (value)
419aa0: 89 46 04              mov    DWORD PTR [esi+0x4],eax    ; [0xB37D04] = 名前ポインタ
419aa3: 89 0e                 mov    DWORD PTR [esi],ecx        ; [0xB37D00] = 0x230E6   ← 書き込み元の式
```
（prologue は 6 push = `0x18` → `ret` が `[esp+0x18]`、arg1 が `[esp+0x1c]`、arg2 が `[esp+0x20]`。）

- **書き込み元の式** = `0x419AA3 mov DWORD PTR [esi],ecx`（`esi` = `this` = `0xB37D00`、`ecx` = arg2 = `0x230E6`）。
- 値の供給は `0x9EDEA0 push 0x230e6`（caller 側）+ `0x9EDEAF call 0x419a70`（`ecx = 0xB37D00`）。
- 名前側: `0xa5b4a8` = `iClassCharactergenClass`（file offset `0x65A6A8`、実測: `69 43 6c 61 73 73 …` = `"iClassCharactergenClass\0"`）。
- 残り 1 件 `0xA20120` は dtor thunk（`b9 00 7d b3 00  e9 b6 54 9e ff` = `mov ecx,0xb37d00; jmp 0x4055e0`）。`0x9EDEB4 push 0xa20120` で登録されるのみで、**実行時ライターではない**。
- → `0xB37D00` の値は **static init（`0x9EDEAA`）で `0x230E6` に確定**し、commit ガード（`0x5C2986` 周辺）では**読取のみ**。commit 直前に `0xB37D00` へ値を入れる経路は**無い**（`[確定(命令)(negative)]`）。

#### 2b. actor の class を指す経路 `[確定(命令)+xOBSE]`

相比される値の取得経路（site #2 と `0x5E3320` で同形）:
- site #2: `0x5222F5 mov eax,[edi+0x104]` → `0x522325 cmp ecx,[eax+0xc]`
- site #3/#4/#5/#1: `0x5E3320` 戻り（= `[npcBase+0x104]`）→ `[戻り+0xC]`

→ **class 経路 = `[ [npcBase+0x104] + 0xC ]`**（`npcBase` = NPC ベース）。
- `npcBase` の取得: site #2 は `edi`（= `FUN_005222D0` の this）、site #3/#4/#5 は `0x5E3320` 内部の `this->vfunc_0x170()`。
- xOBSE 照合（`~/xobse/obse/obse/GameForms.h`）:
  - `2749: TESClass* npcClass; // 104`（`class TESNPC : public TESActorBase`）→ `[npcBase+0x104]` = `TESNPC::npcClass`（`TESClass*`）。
  - `450: UInt32 refID; // 00C`（`class TESForm`）→ `[npcClass+0xC]` = `TESClass` の formID。
- → 比較値は **アクタ NPC の `TESClass` formID**。v731 の「`+0xC` は TESForm formID スロット」と一致。hint の `[npcBase+0x104]+0xC` と同形。

### 3. `#16` 受入条件に反映できる 1 行 `[確定(命令)]`

- 変化ガード（`FUN_005C28F0` `0x5C2986`）は、5 読取すべてと同一の対で判定する:
  **`[0xB37D00]`（`iClassCharactergenClass`, static init `0x9EDEAA`→`0x419AA3` で `0x230E6` を格納、commit 中は書込なし）` vs [[npcBase+0x104]+0xC]`（NPC の TESClass formID）**。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| #1 `0x51C097` の相手 | `edx=[ecx+0xc]`、`ecx`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 415219-415223 / `0x663CE1` | `[確定(命令)]` |
| #2 `0x522321` の相手 | `[eax+0xc]`、`eax=[edi+0x104]` → `[[edi+0x104]+0xC]` | 424751-424764 | `[確定(命令)]` |
| #3 `0x5C297F`（ガード）の相手 | `[eax+0xc]`、`eax`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 647116-647122 | `[確定(命令)]` |
| #4 `0x66275D` の相手 | `[eax+0xc]`、`eax`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 870146-870152 | `[確定(命令)]` |
| #5 `0x663CB4` の相手 | `edx=[eax+0xc]`、`eax`=`0x5E3320` 戻り → `[[npcBase+0x104]+0xC]` | 872164-872168 | `[確定(命令)]` |
| 5 site の相手は同一か | 同一 1 種（NPC の TESClass formID）。差は `npcBase` 取得法と左右辺のみ | §1 | `[確定(命令)]` |
| `0xB37D00` の書き込み元の式 | `0x419AA3 mov [esi],ecx`（`esi`=this=`0xB37D00`, `ecx`=arg2=`0x230E6`）、caller `0x9EDEAA/0x9EDEAF` | 2175115-2175119 / 34265-34270 | `[確定(命令)]` |
| commit 直前の書込 | 無し（読取のみ）。絶対ストアも 0 件 | §2a | `[確定(命令)(negative)]` |
| actor class 経路 | `[[npcBase+0x104]+0xC]` = `TESNPC::npcClass`(104) の formID(00C) | §2b / xOBSE GameForms.h 2749,450 | `[確定(命令)+xOBSE]` |

---

## 陰性対照

- **N1（5 件の相手がばらばらでない）**: 5 site すべて `cmp` の反対側の実体は同一の `[[npcBase+0x104]+0xC]`（NPC の `TESClass` formID）で、相違は `npcBase` の取得法および INI 値の左右辺のみ（#1/#5 は class 左辺、#2/#3/#4 は INI 左辺）。→ 「site ごとに別オブジェクトと比較」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。
- **N2（片方の site だけを見て結論しない）**: #2（`[edi+0x104]` 直読み）と #3/#4/#5（`0x5E3320` 経由）は取得法が異なるが、`0x5E3320` 実体が `[npcBase+0x104]` を返すため実体は一致。#1 は helper 引数経由で同じ値を渡される（`0x663CE1 mov ecx,eax`、`eax`= `0x5E3320` 戻り）。→ 全 5 件で独立に確認 `[確定(命令)]`。判定: PASS。
- **N3（commit 直前に `0xB37D00` へ書く経路がある）**: `0xB37D00` の絶対ストア（`89 05`/`a3`）は `.text` に 0 件。static init の `0x419AA3` 以外に値を入れる式は無い。`0x5C298C..` の commit 本体にも `0xB37D00` 宛の書込は無い。→ 「commit が設定値を書き戻す」仮説を否定 `[確定(命令)(negative)]`。判定: PASS。

---

## 未確認

- **U-1**: site #2 の `0x522303 cmp DWORD PTR [edi+0xc],0x7`（`+0xC` を `7` と比較）の意味。xOBSE では `TESForm +0x0C = refID` のため、値 `7` は特殊 formID（player 判定等）と推定されるが、断定はしない `[未確定]`（本項の判定には不要）。
- **U-2**: `0x5E3320` 内部 `0x4D7F80`（前置判定）と `this->vfunc_0x170()` の正確な仮想関数名。`this` = `ds:0xb333c4`（g_thePlayer）で、戻りが NPC ベース（v731）とは一致するが、仮想関数名は未確定 `[未確定]`。
- **U-3**: `0x419A70` の他呼出元（`xrefs` 不可のため未列挙）。`0xB37D00` 宛の stores が他にもあるか（`this`=`0xB37D00` で呼ばれる別箇所）は未確認 `[未確定]`。ただし `0xB37D00` の絶対参照は 7 件で全列挙済みのため、別箇所から書かれても式は同一形。
- **U-4**: site #5 所属関数の正式名（`FUN_00663C50` は v732 も無名）`[未確定]`。

---

## 来歴

- 2026-12-08 起票（item 4 新規 2 点のみ）。md5 再確認 → `0xB37D00` の LE 絶対 7 件を zword `search_bytes` で全列挙 → 5 site の前後 raw を objdump から引用 → 指示「片方だけ見て結論しない」に従い 5 件を独立に確認。
- 結果: 5 site の比較相手は同一（`[[npcBase+0x104]+0xC]` = NPC の `TESClass` formID）。書き込み元の式 = `0x419AA3 mov DWORD PTR [esi],ecx`（static init `0x9EDEAF call 0x419A70`、`esi`=this=`0xB37D00`, `ecx`=`0x230E6`）。commit（`0x5C2986` 周辺）で `0xB37D00` への書込は無し。actor class 経路の xOBSE 照合 = `TESNPC::npcClass // 104` / `TESForm::refID // 00C`。
- 台帳追記用（1 行）: `v752 = iClassCharactergenClass(0xB37D00) の相比相手 5 site（0x51C097/0x522321/0x5C297F/0x66275D/0x663CB4）は全て [[npcBase+0x104]+0xC]（NPC の TESClass formID, xOBSE GameForms.h:2749 npcClass@104 / :450 refID@00C）で同一。npcBase 取得法のみ差（#2=[edi+0x104]直読み、#3/#4/#5=0x5E3320 戻り、#1=その helper 引数）。0xB37D00 の唯一の値書込 = 0x419AA3 mov [esi],ecx（esi=this=0xB37D00, ecx=arg2=0x230E6）、呼出 0x9EDEAA mov ecx,0xb37d00 / 0x9EDEAF call 0x419a70（name 0xa5b4a8="iClassCharactergenClass"）。絶対ストア 0 件、commit 直前の書込なし [確定(命令)]`
