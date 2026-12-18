id: v783
title: v783 — `0x522303 cmp [edi+0xc],0x7` と `0x5e3320` vfunc_0x170 の同定
claim: 先行（**再走しない・引用のみ**）: v752（5 site = [[npcBase+0x104]+0xC]、書き込み元 0x419aa3）、v719（0xB37D00 = iClassCharactergenClass = 0x230e6）、s58（0x780f70/0x422de0 = クラス属性判定）、#16。
status: confirmed
kind: 確定
targets: 0x104, 0x522303, 0x5e3320, 0x170, 0x4d9b40, 0x00000007, 0xB37D00, 0xa73a0c, 0x200, 0xa73b7c, 0x1e4, 0x4067f2
evidence: 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x522303, status: hypothesis, text: "# v783 — `0x522303 cmp [edi+0xc],0x7` と `0x5e3320` vfunc_0x170 の同定"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。先頭で md5 を再確認済み。"}
  - {target: 0x104, status: hypothesis, text: "- 先行（**再走しない・引用のみ**）: v752（5 site = `[[npcBase+0x104]+0xC]`、書き込み元 `0x419aa3`）、v719（`0xB37D00` = iClassCharactergenClass = `0x230e6`）、s58（`0x780f70`/`0x422de0` = クラス属性判定）、`#16`。"}
  - {target: 0x522303, status: hypothesis, text: "### 1. `0x522303` の `edi` と `+0xc` の正体 `[確定(0x522303)]`"}
  - {target: 005222d0, status: hypothesis, text: "`edi` = `FUN_005222d0` の `this`（`0x5222d4 mov edi,ecx`）。`edi` は関数内で再代入されない。"}
  - {target: 0x104, status: hypothesis, text: "| `mov ecx,[edi+0x104]; call 0x780f70` / `call 0x422de0` | `0x52239c`・`0x5223b3` | `[edi+0x104]` は TESClass*。0x780f70/0x422de0 = クラスの継承元/副次属性判定（s58） |"}
  - {target: 0xec, status: hypothesis, text: "| 21 バイト書込 `mov BYTE PTR [edi+ebx+0xec],dl`（`cmp ebx,0x15`） | `0x5225ca`・`0x5225d4`（424xxx） | `TESNPC::skillLevels[0x15] // 0EC`（xOBSE `GameForms.h`） |"}
  - {target: 0x200, status: hypothesis, text: "| `push 0x200; mov ecx,edi; call 0x46abf0` | `0x5225dd`・`0x5225e4` | `MarkAsModified(kChanged_TESNPC_EC_15 = 0x200)`（= +0xEC の 0x15 バイト変更フラグ） |"}
  - {target: 0xb37d00, status: hypothesis, text: "| class 比較 `mov ecx,[0xb37d00]; cmp ecx,[eax+0xc]`（`eax=[edi+0x104]`） | `0x52231f`・`0x522325` | `[[npcBase+0x104]+0xC]` = クラス formID（v752 の site #2） |"}
  - {target: 0xc, status: hypothesis, text: "`[edi+0xc]` = **`TESForm::refID`**（formID）。xOBSE `GameForms.h` `class TESForm`: `typeID // 004`, `flags // 008`, `refID // 00C`。兄弟 site `0x51c090`（TESClass::isClassSkill）が `mov edx,[ecx+0xc]; cmp edx,[0xb37d00]` とクラスの refID を読むのと同型。"}
  - {target: 0x522303, status: hypothesis, text: "`0x522303` の実体（objdump 424754-424764、生引用）:"}
  - {target: 0x104, status: hypothesis, text: "5222f5: 8b 87 04 01 00 00     mov    eax,DWORD PTR [edi+0x104]     ; eax = npcClass"}
  - {target: 0x522759, status: hypothesis, text: "5222fd: 0f 84 56 04 00 00     je     0x522759"}
  - {target: 0xc, status: hypothesis, text: "522303: 83 7f 0c 07           cmp    DWORD PTR [edi+0xc],0x7       ; refID == 7 ?"}
  - {target: 0x7, status: hypothesis, text: "522307: c6 44 24 07 00        mov    BYTE PTR [esp+0x7],0x0"}
  - {target: 0x522313, status: hypothesis, text: "52230c: 75 05                 jne    0x522313"}
  - {target: 0x7, status: hypothesis, text: "52230e: c6 44 24 07 01        mov    BYTE PTR [esp+0x7],0x1        ; v7 = (refID==7)"}
  - {target: 0x7, status: hypothesis, text: "522313: 80 7c 24 07 00        cmp    BYTE PTR [esp+0x7],0x0"}
  - {target: 0x6, status: hypothesis, text: "522318: c6 44 24 06 01        mov    BYTE PTR [esp+0x6],0x1        ; v6 = 1"}
  - {target: 0x52232f, status: hypothesis, text: "52231d: 74 10                 je     0x52232f"}
  - {target: 0xb37d00, status: hypothesis, text: "52231f: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00    ; iClassCharactergenClass"}
  - {target: 0xc, status: hypothesis, text: "522325: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]       ; class formID == iClassCharactergenClass ?"}
  - {target: 0x52232f, status: hypothesis, text: "522328: 75 05                 jne    0x52232f"}
  - {target: 0x6, status: hypothesis, text: "52232a: c6 44 24 06 00        mov    BYTE PTR [esp+0x6],0x0        ; v6 = 0"}
  - {target: 0xc, status: hypothesis, text: "- 判定は **`cmp dword ptr [edi+0xc], 7` + `jne`（等値）のみ**。`test`/`and`/`bt` によるビット分解は無い（byte 幅の `mov BYTE PTR [esp+7]` は結果フラグの退避であって、フィールドの検査ではない）。"}
  - {target: 0x00000007, status: hypothesis, text: "- 値 `7` = **プレイヤーNPC の formID `0x00000007`**。UESP \"Oblivion:Bendu Olo\"（既定プレイヤー）: **RefID `00000014` / BaseID `00000007` / Class CharactergenClass**。実行時の裏取り:"}
  - {target: 0x4067f2, status: hypothesis, text: "- プレイヤー初期化で `0x4067f2 push 0x7; 0x4067f4 call 0x46b250; 0x4067fd call 0x9832e6`（formID→form 解決）。直前に `0x4067a6 mov ds:0xb333c4,eax`（g_thePlayer 設定）。"}
  - {target: 0x5284da, status: hypothesis, text: "- `0x5284da cmp [esi+0xc],0x7; jne ...` の等値枝で `0x5284e0 mov ecx,ds:0xb333c4`（g_thePlayer）を使う。→ `+0xc` の 7 は「プレイヤー」を指す。"}
  - {target: 0xc, status: hypothesis, text: "**結論（1）**: `edi` = **TESNPC**、`+0xc` = **`TESForm::refID`（formID）**。`7` は**フラグのビット合成でも列挙値でもない**（`0x1|0x2|0x4` ではない）。**プレイヤーNPC の formID `0x00000007` との同一性判定**。"}
  - {target: 0xc, status: hypothesis, text: "### 2. `+0xc` を読む箇所と値分布 `[確定(0x522303)]`"}
  - {target: 0xc, status: hypothesis, text: "`cmp DWORD PTR [reg+0xc],<imm>` は `.text` 全域で **350 件**（objdump へ `Select-String`）。値の分布（上位、全件は末尾 `来歴` のコマンドで再現可）:"}
  - {target: 4b4f4c42, status: hypothesis, text: "| **`7`** | **8** | ポインタ/特殊（`aa489c`, `4b4f4c42` …） | 各 1 |"}
  - {target: 0xc, status: hypothesis, text: "- `cmp DWORD PTR [reg+0xc],0x7` は **8 件**:"}
  - {target: 0x4d7de5, status: hypothesis, text: "| `0x4d7de5` | 314128 | `FUN_004d7dd0`（vfunc 0x170/0x190 を併用する actor メソッド） |"}
  - {target: 0x522303, status: hypothesis, text: "| `0x522303` | 424754 | `FUN_005222d0`（TESNPC class 再適用。本稿 §1） |"}
  - {target: 0x5239c6, status: hypothesis, text: "| `0x5239c6` | 426848 | `FUN_005239c0`（TESNPC の AV 再計算。player なら即 return） |"}
  - {target: 0x5240b2, status: hypothesis, text: "| `0x5240b2` | 427523 | `FUN_00523de0` 近傍（`+0x1e4`=TESNPC フィールドを持つ物体） |"}
  - {target: 0x5253eb, status: hypothesis, text: "| `0x5253eb` | 429169 | `0x5253xx`（`mov [esi+0x1e4],eax` の直後） |"}
  - {target: 0x5284da, status: hypothesis, text: "| `0x5284da` | 433293 | `0x527exx`（等値枝で g_thePlayer 使用） |"}
  - {target: 0x52e082, status: hypothesis, text: "| `0x52e082` | 441220 | `0x52exxx`（`[ebp+0xc]`、等値枝で `[obj+0x111]=1`） |"}
  - {target: 0x5303a7, status: hypothesis, text: "| `0x5303a7` | 444719 | `0x5303xx`（`[edi+0xc]`、vtable `0xb05e20` 照合後） |"}
  - {target: 0x522000, status: hypothesis, text: "- 8 件のうち **7 件が `0x522000`–`0x530500` の NPC/actor 領域**（残り 1 件 `0x4d7de5` も Character メソッド）。`0x5240b2`/`0x5253eb`/`0x5284da` の物体は `+0x1e4`（TESNPC）や g_thePlayer を伴い、**同一クラス（TESNPC/Character）の refID** を `==7` で見る。"}
  - {target: 0xc, status: hypothesis, text: "- ビット操作（`test`/`and`/`or`/`bt`）で `[reg+0xc]` を触る命令は `.text` にある（`0x4295e5`, `0x42b327`, `0x42b357`, `0x42c2f6`, `0x43ab86`, `0x4b806f`, `0x4cebd1`, `0x539e4f`, `0x642d96` 等）が、**`0x522000`–`0x530500` には 1 件も無い**（別クラスの flags フィールド）。"}
  - {target: 0x5e3320, status: hypothesis, text: "### 3. `0x5e3320` と vfunc_0x170 の実体 `[確定(0x5e3320)]`"}
  - {target: 0x5e3320, status: hypothesis, text: "`0x5e3320`（objdump 690819-690835、生引用）:"}
  - {target: 0x4d7f80, status: hypothesis, text: "5e3323: e8 58 4c ef ff        call   0x4d7f80                   ; 前置判定 (bool)"}
  - {target: 0x5e3344, status: hypothesis, text: "5e332a: 74 18                 je     0x5e3344"}
  - {target: 0x170, status: hypothesis, text: "5e332e: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]  ; slot 0x170"}
  - {target: 0x170, status: hypothesis, text: "5e3336: ff d2                 call   edx                        ; eax = this->vfunc_0x170()"}
  - {target: 0x5e3344, status: hypothesis, text: "5e333a: 74 08                 je     0x5e3344"}
  - {target: 0x104, status: hypothesis, text: "5e333c: 8b 80 04 01 00 00     mov    eax,DWORD PTR [eax+0x104]  ; eax = [base + 0x104]"}
  - {target: 0x505810, status: hypothesis, text: "- `this` = 実行時アクター（`Character`）。呼出元 `0x505810 mov ecx,DWORD PTR ds:0xb333c4`（g_thePlayer）→ `0x50581b call 0x5e3320`（s58 の `0x505810` と一致）。"}
  - {target: 0xa73a0c, status: hypothesis, text: "- g_thePlayer の primary vtable = **`0xa73a0c`**: g_thePlayer は `0x406793 call 0x66a740` の戻り（`0x4067a6` で代入）。ctor `0x66a740` の `0x66a774 mov DWORD PTR [esi],0xa73a0c`（objdump 881178）。"}
  - {target: 0x170, status: hypothesis, text: "- vtable slot `+0x170` = `[0xa73a0c + 0x170]` = `[0xa73b7c]`。zword `resolve_data 0xa73b7c`: section `.rdata`、file_offset `6761852`、bytes `40 9b 4d 00` → **`0x4d9b40`**（関数）。"}
  - {target: 0x4d9b40, status: hypothesis, text: "- `0x4d9b40`（zword `decompile`, 完備）: `mov eax,DWORD PTR [ecx+0x1c]; ret` = **base form getter**（`this->baseForm`）。"}
  - {target: 0x104, status: hypothesis, text: "- したがって `[base + 0x104]` の `base` は TESNPC であり、`+0x104` = **`TESNPC::npcClass`（TESClass*）**（xOBSE `GameForms.h:2749` `TESClass* npcClass; // 104`）。"}
  - {target: 0x170, status: hypothesis, text: "**結論（3）**: vfunc_0x170 = **`0x4d9b40`** = `this->baseForm`（`TESObjectREFR +0x1C`）を返す getter。`0x5e3320` は **アクターのクラス（`TESClass*` = `[baseForm+0x104]`）** を返す。`+0x104` の構造体は **TESNPC**（`npcClass` メンバ）。"}
  - {target: 0x522303, status: hypothesis, text: "### 4. `#16` の class 比較経路との整合 `[確定(0x522303)]`"}
  - {target: 0x5e3320, status: hypothesis, text: "`0x5e3320` の戻りは `[baseForm+0x104]` = TESClass* で、呼出元は `[戻り+0xC]` を読む → **`[[npcBase+0x104]+0xC]` = NPC のクラス formID**（`#16`/v752 の経路と同一）。`0x522303` 側も `edi`=npcBase・`[edi+0x104]`=npcClass・`[edi+0xc]`=npcBase 自身の refID で、両者は矛盾しない（`[edi+0xc]` は**別フィールド**で「プレイヤーか」を見る追加ガード）。"}
  - {target: 0x522303, status: hypothesis, text: "| `0x522303` の `edi` | **TESNPC**（アクター基底 = \"npcBase\"） | §1（`[edi+0x104]`=TESClass*、`+0xEC` 21B skill、MarkAsModified 0x200） | `[確定(0x522303)]` |"}
  - {target: 0xc, status: hypothesis, text: "| `+0xc` のフィールド | **`TESForm::refID`（formID）** | §1（xOBSE TESForm `refID // 00C`、兄弟 `0x51c090`） | `[確定(0x522303)]` |"}
  - {target: 0x00000007, status: hypothesis, text: "| `7` の性質 | **フラグのビット合成でも列挙値でもない**。プレイヤーNPC の formID `0x00000007` との同一性判定 | §1（等値 `cmp`+`jne` のみ、`0x4067f2 push 0x7`、UESP BaseID 00000007） | `[確定(0x522303)]` |"}
  - {target: 0xc, status: hypothesis, text: "| `+0xc` の他値分布 | `cmp [reg+0xc],<imm>` = 350 件（`0`=244、`7`=8）。NPC 領域は `==7` のみ、ビット検査 0 件 | §2 | `[確定(0x522303)]` |"}
  - {target: 0x5e3320, status: hypothesis, text: "| `0x5e3320` の vfunc_0x170 | slot `0x170` = `0x4d9b40` = `this->baseForm`（`+0x1C`）getter | §3（vtable `0xa73a0c` → `[0xa73b7c]`=`0x4d9b40`） | `[確定(0x5e3320)]` |"}
  - {target: 0x5e3320, status: hypothesis, text: "| `0x5e3320` の戻り | **アクターのクラス `TESClass*`** = `[baseForm+0x104]` | §3 | `[確定(0x5e3320)]` |"}
  - {target: 0x104, status: hypothesis, text: "| `+0x104` の構造体 | **TESNPC**（`npcClass` メンバ） | §3（xOBSE `GameObjects.h:2749`） | `[確定(0x5e3320)]` |"}
  - {target: 0x5e3320, status: hypothesis, text: "| `#16` との整合 | `0x5e3320` は `[[npcBase+0x104]+0xC]` と一致。`0x522303` の `[edi+0xc]==7` は同経路への追加ガードで矛盾なし | §4 | `[確定(0x522303)]` |"}
  - {target: 0xc, status: hypothesis, text: "- **N1（`+0xc` はビットフィールドである）**: もし `[edi+0xc]` がフラグなら、対象オブジェクトで `test`/`and`/`bt` が現れるはず。`.text` 全域のビット操作付き `[reg+0xc]` は `0x4295e5`・`0x42b327`・`0x42b357`・`0x42c2f6`・`0x43ab86`・`0x4b806f`・`0x4cebd1`・`0x539e4f`・`0x642d96` 等に存在するが、**NPC/actor 領域 `0x522000`–`0x530500` には 0 件**。本 site は `cmp ...,7`（等値）のみ。→ **flag 仮説は落ちる**。判定: PASS（反例が無い）。"}
  - {target: 0xc, status: hypothesis, text: "- **N2（`7` は列挙状態値である）**: もし `7` が状態 enum なら、同フィールドに `1`/`2`/`3`/`4` 等の等値比較が並ぶはず。NPC 領域の `+0xc` 等値は **`==7` のみ**。かつ `7` は実行時に g_thePlayer（`0x5284e0`）と結び付く formID（`0x4067f2 push 0x7`）。→ **enum 仮説は落ちる**。判定: PASS。"}
  - {target: 0x5e3320, status: hypothesis, text: "- **U-1**: `0x5e3320` の `this` クラスの正式名（`PlayerCharacter` と `Character` の別）は PDB 不在（`pdb.state=not_found`）で名前を断定できない。vtable `0xa73a0c` と slot `0x170`=`0x4d9b40` は実測 `[部分確定]`。"}
  - {target: 0x52e082, status: hypothesis, text: "- **U-2**: `0x52e082` の `[ebp+0xc]` の物体（別クラスの refID の可能性）。`0x4d7de5` と同じ「refID==7→プレイヤー」系かは未確認 `[未確定]`。"}
  - {target: 0xc, status: hypothesis, text: "- 2026-12-09 起票。md5 再確認 → `objdump_text.txt` 行引用 + zword（`function_at`/`callers`/`decompile`/`resolve_data`/`search_bytes`）。`edi`=TESNPC、`+0xc`=TESForm::refID、`7`=プレイヤーNPC formID `0x00000007`。`0x5e3320` の slot `0x170`=`0x4d9b40`（`[ecx+0x1c]` getter）。"}
  - {target: 0xc, status: hypothesis, text: "- `Select-String -Path 'D:\\re\\objdump_text.txt' -Pattern 'cmp    DWORD PTR \\[e..\\+0xc\\],0x'`（件数・分布）"}
  - {target: 0xc, status: hypothesis, text: "- `Select-String -Path 'D:\\re\\objdump_text.txt' -Pattern 'cmp    DWORD PTR \\[e..\\+0xc\\],0x7$'`（8 件）"}
  - {target: 0xa73b7c, status: hypothesis, text: "- zword: `resolve_data 0xa73b7c`（slot 0x170 = `0x4d9b40`）、`decompile 0x4d9b40`（`mov eax,[ecx+0x1c]; ret`）"}
  - {target: 00000014, status: hypothesis, text: "- 外部照合: UESP \"Oblivion:Bendu Olo\"（RefID 00000014 / BaseID 00000007 / Class CharactergenClass）。xOBSE `obse/obse/GameForms.h`（TESForm `refID // 00C`、TESNPC `npcClass // 104`、`skillLevels[0x15] // 0EC`、`kChanged_TESNPC_EC_15 = 0x200`）、`GameObjects.h`（`TESObjectREFR::baseForm // 01C`）。"}
  - {target: 0x104, status: hypothesis, text: "- **#16 への含意（1 行）**: 変化ガードの class 比較（`[[npcBase+0x104]+0xC]` vs `0xB37D00`）に加え、`FUN_005222d0` は `[npcBase+0xc]==0x7`（プレイヤーNPC formID = 0x00000007）で「プレイヤーかつ既定クラスのまま」を別途判定する。port は `npcClass.formID == iClassCharactergenClass` に併せて `npcBase.formID == 0x00000007`（isPlayer）を持つ。"}
値表: claims.tsv#43173-43249, targets.tsv

# v783 — `0x522303 cmp [edi+0xc],0x7` と `0x5e3320` vfunc_0x170 の同定

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。先頭で md5 を再確認済み。
- 正典: `/mnt/d/re/objdump_text.txt`（行引用）＋ `/mnt/d/re/addr_index.tsv`（VA→行）。`xrefs` は 32-bit で `incomplete` のため、参照は objdump と zword `callers` で補う。
- 先行（**再走しない・引用のみ**）: v752（5 site = `[[npcBase+0x104]+0xC]`、書き込み元 `0x419aa3`）、v719（`0xB37D00` = iClassCharactergenClass = `0x230e6`）、s58（`0x780f70`/`0x422de0` = クラス属性判定）、`#16`。
- 判定語彙: `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。範囲は半開区間。

---

## 事実

### 1. `0x522303` の `edi` と `+0xc` の正体 `[確定(0x522303)]`

`edi` = `FUN_005222d0` の `this`（`0x5222d4 mov edi,ecx`）。`edi` は関数内で再代入されない。

`edi` が **TESNPC（アクター基底 = "npcBase"）** である根拠:

| 観測 | アドレス（objdump 行） | 意味 |
|---|---|---|
| `mov ecx,[edi+0x104]; call 0x780f70` / `call 0x422de0` | `0x52239c`・`0x5223b3` | `[edi+0x104]` は TESClass*。0x780f70/0x422de0 = クラスの継承元/副次属性判定（s58） |
| 21 バイト書込 `mov BYTE PTR [edi+ebx+0xec],dl`（`cmp ebx,0x15`） | `0x5225ca`・`0x5225d4`（424xxx） | `TESNPC::skillLevels[0x15] // 0EC`（xOBSE `GameForms.h`） |
| `push 0x200; mov ecx,edi; call 0x46abf0` | `0x5225dd`・`0x5225e4` | `MarkAsModified(kChanged_TESNPC_EC_15 = 0x200)`（= +0xEC の 0x15 バイト変更フラグ） |
| class 比較 `mov ecx,[0xb37d00]; cmp ecx,[eax+0xc]`（`eax=[edi+0x104]`） | `0x52231f`・`0x522325` | `[[npcBase+0x104]+0xC]` = クラス formID（v752 の site #2） |

`[edi+0xc]` = **`TESForm::refID`**（formID）。xOBSE `GameForms.h` `class TESForm`: `typeID // 004`, `flags // 008`, `refID // 00C`。兄弟 site `0x51c090`（TESClass::isClassSkill）が `mov edx,[ecx+0xc]; cmp edx,[0xb37d00]` とクラスの refID を読むのと同型。

`0x522303` の実体（objdump 424754-424764、生引用）:

```
5222f5: 8b 87 04 01 00 00     mov    eax,DWORD PTR [edi+0x104]     ; eax = npcClass
5222fb: 85 c0                 test   eax,eax
5222fd: 0f 84 56 04 00 00     je     0x522759
522303: 83 7f 0c 07           cmp    DWORD PTR [edi+0xc],0x7       ; refID == 7 ?
522307: c6 44 24 07 00        mov    BYTE PTR [esp+0x7],0x0
52230c: 75 05                 jne    0x522313
52230e: c6 44 24 07 01        mov    BYTE PTR [esp+0x7],0x1        ; v7 = (refID==7)
522313: 80 7c 24 07 00        cmp    BYTE PTR [esp+0x7],0x0
522318: c6 44 24 06 01        mov    BYTE PTR [esp+0x6],0x1        ; v6 = 1
52231d: 74 10                 je     0x52232f
52231f: 8b 0d 00 7d b3 00     mov    ecx,DWORD PTR ds:0xb37d00    ; iClassCharactergenClass
522325: 3b 48 0c              cmp    ecx,DWORD PTR [eax+0xc]       ; class formID == iClassCharactergenClass ?
522328: 75 05                 jne    0x52232f
52232a: c6 44 24 06 00        mov    BYTE PTR [esp+0x6],0x0        ; v6 = 0
52232f: ...
```

- 判定は **`cmp dword ptr [edi+0xc], 7` + `jne`（等値）のみ**。`test`/`and`/`bt` によるビット分解は無い（byte 幅の `mov BYTE PTR [esp+7]` は結果フラグの退避であって、フィールドの検査ではない）。
- 値 `7` = **プレイヤーNPC の formID `0x00000007`**。UESP "Oblivion:Bendu Olo"（既定プレイヤー）: **RefID `00000014` / BaseID `00000007` / Class CharactergenClass**。実行時の裏取り:
  - プレイヤー初期化で `0x4067f2 push 0x7; 0x4067f4 call 0x46b250; 0x4067fd call 0x9832e6`（formID→form 解決）。直前に `0x4067a6 mov ds:0xb333c4,eax`（g_thePlayer 設定）。
  - `0x5284da cmp [esi+0xc],0x7; jne ...` の等値枝で `0x5284e0 mov ecx,ds:0xb333c4`（g_thePlayer）を使う。→ `+0xc` の 7 は「プレイヤー」を指す。

**結論（1）**: `edi` = **TESNPC**、`+0xc` = **`TESForm::refID`（formID）**。`7` は**フラグのビット合成でも列挙値でもない**（`0x1|0x2|0x4` ではない）。**プレイヤーNPC の formID `0x00000007` との同一性判定**。

### 2. `+0xc` を読む箇所と値分布 `[確定(0x522303)]`

`cmp DWORD PTR [reg+0xc],<imm>` は `.text` 全域で **350 件**（objdump へ `Select-String`）。値の分布（上位、全件は末尾 `来歴` のコマンドで再現可）:

| 値 | 件数 | 値 | 件数 |
|---:|---:|---:|---:|
| `0` | 244 | `9` | 7 |
| `1` | 16 | `2`/`c`/`f` | 5 |
| `6` | 14 | `a`/`8` | 4 |
| `4` | 9 | `12`/`10`/`11` … | 1 |
| **`7`** | **8** | ポインタ/特殊（`aa489c`, `4b4f4c42` …） | 各 1 |

- `0` が 244 件で全体の約 7 割（refID の null 検査）。`1`〜`c` は散在し、**密な `1..n` の連番にはならない** → 単一フィールドの列挙では説明できない。
- `cmp DWORD PTR [reg+0xc],0x7` は **8 件**:

| VA | objdump 行 | 所属・物体 |
|---|---|---|
| `0x4d7de5` | 314128 | `FUN_004d7dd0`（vfunc 0x170/0x190 を併用する actor メソッド） |
| `0x522303` | 424754 | `FUN_005222d0`（TESNPC class 再適用。本稿 §1） |
| `0x5239c6` | 426848 | `FUN_005239c0`（TESNPC の AV 再計算。player なら即 return） |
| `0x5240b2` | 427523 | `FUN_00523de0` 近傍（`+0x1e4`=TESNPC フィールドを持つ物体） |
| `0x5253eb` | 429169 | `0x5253xx`（`mov [esi+0x1e4],eax` の直後） |
| `0x5284da` | 433293 | `0x527exx`（等値枝で g_thePlayer 使用） |
| `0x52e082` | 441220 | `0x52exxx`（`[ebp+0xc]`、等値枝で `[obj+0x111]=1`） |
| `0x5303a7` | 444719 | `0x5303xx`（`[edi+0xc]`、vtable `0xb05e20` 照合後） |

- 8 件のうち **7 件が `0x522000`–`0x530500` の NPC/actor 領域**（残り 1 件 `0x4d7de5` も Character メソッド）。`0x5240b2`/`0x5253eb`/`0x5284da` の物体は `+0x1e4`（TESNPC）や g_thePlayer を伴い、**同一クラス（TESNPC/Character）の refID** を `==7` で見る。
- ビット操作（`test`/`and`/`or`/`bt`）で `[reg+0xc]` を触る命令は `.text` にある（`0x4295e5`, `0x42b327`, `0x42b357`, `0x42c2f6`, `0x43ab86`, `0x4b806f`, `0x4cebd1`, `0x539e4f`, `0x642d96` 等）が、**`0x522000`–`0x530500` には 1 件も無い**（別クラスの flags フィールド）。

**結論（2）**: 同じフィールド（TESForm::refID）は、NPC/actor 領域では **`==7` の同一性判定のみ**（値 `1/2/3/4` との比較もビット検査も無い）。値分布は「formID（`0` の null 検査が支配的）」で、**フラグでも列挙でもない**。

### 3. `0x5e3320` と vfunc_0x170 の実体 `[確定(0x5e3320)]`

`0x5e3320`（objdump 690819-690835、生引用）:

```
5e3320: 56                    push   esi
5e3321: 8b f1                 mov    esi,ecx                    ; esi = this
5e3323: e8 58 4c ef ff        call   0x4d7f80                   ; 前置判定 (bool)
5e3328: 84 c0                 test   al,al
5e332a: 74 18                 je     0x5e3344
5e332c: 8b 06                 mov    eax,DWORD PTR [esi]        ; vtable
5e332e: 8b 90 70 01 00 00     mov    edx,DWORD PTR [eax+0x170]  ; slot 0x170
5e3334: 8b ce                 mov    ecx,esi
5e3336: ff d2                 call   edx                        ; eax = this->vfunc_0x170()
5e3338: 85 c0                 test   eax,eax
5e333a: 74 08                 je     0x5e3344
5e333c: 8b 80 04 01 00 00     mov    eax,DWORD PTR [eax+0x104]  ; eax = [base + 0x104]
5e3342: 5e                    pop    esi
5e3343: c3                    ret
5e3344: 33 c0                 xor    eax,eax
5e3346: 5e                    pop    esi
5e3347: c3                    ret
```

- `this` = 実行時アクター（`Character`）。呼出元 `0x505810 mov ecx,DWORD PTR ds:0xb333c4`（g_thePlayer）→ `0x50581b call 0x5e3320`（s58 の `0x505810` と一致）。
- g_thePlayer の primary vtable = **`0xa73a0c`**: g_thePlayer は `0x406793 call 0x66a740` の戻り（`0x4067a6` で代入）。ctor `0x66a740` の `0x66a774 mov DWORD PTR [esi],0xa73a0c`（objdump 881178）。
- vtable slot `+0x170` = `[0xa73a0c + 0x170]` = `[0xa73b7c]`。zword `resolve_data 0xa73b7c`: section `.rdata`、file_offset `6761852`、bytes `40 9b 4d 00` → **`0x4d9b40`**（関数）。
- `0x4d9b40`（zword `decompile`, 完備）: `mov eax,DWORD PTR [ecx+0x1c]; ret` = **base form getter**（`this->baseForm`）。
  - xOBSE `GameObjects.h:601` `TESForm * baseForm; // 01C`（`class TESObjectREFR : public TESForm`, 同 465）。character の `baseForm` = その **TESNPC**。
- したがって `[base + 0x104]` の `base` は TESNPC であり、`+0x104` = **`TESNPC::npcClass`（TESClass*）**（xOBSE `GameForms.h:2749` `TESClass* npcClass; // 104`）。

**結論（3）**: vfunc_0x170 = **`0x4d9b40`** = `this->baseForm`（`TESObjectREFR +0x1C`）を返す getter。`0x5e3320` は **アクターのクラス（`TESClass*` = `[baseForm+0x104]`）** を返す。`+0x104` の構造体は **TESNPC**（`npcClass` メンバ）。

### 4. `#16` の class 比較経路との整合 `[確定(0x522303)]`

`0x5e3320` の戻りは `[baseForm+0x104]` = TESClass* で、呼出元は `[戻り+0xC]` を読む → **`[[npcBase+0x104]+0xC]` = NPC のクラス formID**（`#16`/v752 の経路と同一）。`0x522303` 側も `edi`=npcBase・`[edi+0x104]`=npcClass・`[edi+0xc]`=npcBase 自身の refID で、両者は矛盾しない（`[edi+0xc]` は**別フィールド**で「プレイヤーか」を見る追加ガード）。

---

## 判定

| 問い | 答え | 根拠 | ラベル |
|---|---|---|---|
| `0x522303` の `edi` | **TESNPC**（アクター基底 = "npcBase"） | §1（`[edi+0x104]`=TESClass*、`+0xEC` 21B skill、MarkAsModified 0x200） | `[確定(0x522303)]` |
| `+0xc` のフィールド | **`TESForm::refID`（formID）** | §1（xOBSE TESForm `refID // 00C`、兄弟 `0x51c090`） | `[確定(0x522303)]` |
| `7` の性質 | **フラグのビット合成でも列挙値でもない**。プレイヤーNPC の formID `0x00000007` との同一性判定 | §1（等値 `cmp`+`jne` のみ、`0x4067f2 push 0x7`、UESP BaseID 00000007） | `[確定(0x522303)]` |
| `+0xc` の他値分布 | `cmp [reg+0xc],<imm>` = 350 件（`0`=244、`7`=8）。NPC 領域は `==7` のみ、ビット検査 0 件 | §2 | `[確定(0x522303)]` |
| `0x5e3320` の vfunc_0x170 | slot `0x170` = `0x4d9b40` = `this->baseForm`（`+0x1C`）getter | §3（vtable `0xa73a0c` → `[0xa73b7c]`=`0x4d9b40`） | `[確定(0x5e3320)]` |
| `0x5e3320` の戻り | **アクターのクラス `TESClass*`** = `[baseForm+0x104]` | §3 | `[確定(0x5e3320)]` |
| `+0x104` の構造体 | **TESNPC**（`npcClass` メンバ） | §3（xOBSE `GameObjects.h:2749`） | `[確定(0x5e3320)]` |
| `#16` との整合 | `0x5e3320` は `[[npcBase+0x104]+0xC]` と一致。`0x522303` の `[edi+0xc]==7` は同経路への追加ガードで矛盾なし | §4 | `[確定(0x522303)]` |

---

## 陰性対照

- **N1（`+0xc` はビットフィールドである）**: もし `[edi+0xc]` がフラグなら、対象オブジェクトで `test`/`and`/`bt` が現れるはず。`.text` 全域のビット操作付き `[reg+0xc]` は `0x4295e5`・`0x42b327`・`0x42b357`・`0x42c2f6`・`0x43ab86`・`0x4b806f`・`0x4cebd1`・`0x539e4f`・`0x642d96` 等に存在するが、**NPC/actor 領域 `0x522000`–`0x530500` には 0 件**。本 site は `cmp ...,7`（等値）のみ。→ **flag 仮説は落ちる**。判定: PASS（反例が無い）。
- **N2（`7` は列挙状態値である）**: もし `7` が状態 enum なら、同フィールドに `1`/`2`/`3`/`4` 等の等値比較が並ぶはず。NPC 領域の `+0xc` 等値は **`==7` のみ**。かつ `7` は実行時に g_thePlayer（`0x5284e0`）と結び付く formID（`0x4067f2 push 0x7`）。→ **enum 仮説は落ちる**。判定: PASS。

---

## 未確認

- **U-1**: `0x5e3320` の `this` クラスの正式名（`PlayerCharacter` と `Character` の別）は PDB 不在（`pdb.state=not_found`）で名前を断定できない。vtable `0xa73a0c` と slot `0x170`=`0x4d9b40` は実測 `[部分確定]`。
- **U-2**: `0x52e082` の `[ebp+0xc]` の物体（別クラスの refID の可能性）。`0x4d7de5` と同じ「refID==7→プレイヤー」系かは未確認 `[未確定]`。
- **U-3**: `FUN_005222d0` 内 `[esp+7]`（isPlayer）/`[esp+6]` の下流での使われ方（関数後半を未読） `[部分確定]`。
- **U-4**: v752 の U-2/U-3/U-4 は本稿でも未解決のまま（対象外、引用のみ）。

---

## 来歴

- 2026-12-09 起票。md5 再確認 → `objdump_text.txt` 行引用 + zword（`function_at`/`callers`/`decompile`/`resolve_data`/`search_bytes`）。`edi`=TESNPC、`+0xc`=TESForm::refID、`7`=プレイヤーNPC formID `0x00000007`。`0x5e3320` の slot `0x170`=`0x4d9b40`（`[ecx+0x1c]` getter）。
- 再現コマンド（Windows PowerShell、objdump は `/mnt/d` 9p 断のため Windows 側で読む）:
  - `Select-String -Path 'D:\re\objdump_text.txt' -Pattern 'cmp    DWORD PTR \[e..\+0xc\],0x'`（件数・分布）
  - `Select-String -Path 'D:\re\objdump_text.txt' -Pattern 'cmp    DWORD PTR \[e..\+0xc\],0x7$'`（8 件）
  - zword: `resolve_data 0xa73b7c`（slot 0x170 = `0x4d9b40`）、`decompile 0x4d9b40`（`mov eax,[ecx+0x1c]; ret`）
- 外部照合: UESP "Oblivion:Bendu Olo"（RefID 00000014 / BaseID 00000007 / Class CharactergenClass）。xOBSE `obse/obse/GameForms.h`（TESForm `refID // 00C`、TESNPC `npcClass // 104`、`skillLevels[0x15] // 0EC`、`kChanged_TESNPC_EC_15 = 0x200`）、`GameObjects.h`（`TESObjectREFR::baseForm // 01C`）。
- **#16 への含意（1 行）**: 変化ガードの class 比較（`[[npcBase+0x104]+0xC]` vs `0xB37D00`）に加え、`FUN_005222d0` は `[npcBase+0xc]==0x7`（プレイヤーNPC formID = 0x00000007）で「プレイヤーかつ既定クラスのまま」を別途判定する。port は `npcClass.formID == iClassCharactergenClass` に併せて `npcBase.formID == 0x00000007`（isPlayer）を持つ。
