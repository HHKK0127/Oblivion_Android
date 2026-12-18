id: v669
title: v669 裁定書 — RACE.DNAM のサブレコード処理（形式と解決手順）
claim: 依頼元: #211（判定表 行2「race 変更時は新 race の既定 hair（RACE.DNAM[gender]）に再設定し index を再導出」）
status: confirmed
kind: 裁定
targets: 0x1C8, 0x870, 0x4d414e44, 0x52DA2D, 0x46B250, 0x46B680, 0x46BB20, 0x52B490, 0x52BBA2, 0x52BFEF, 0x55E000, 0x5C84B0
evidence: 確定(命令), 部分確定
created: 2026-12-03
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe` v1.2.0416（`7898624 B`, md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、image base `0x400000`"}
  - {target: 0052d800, status: hypothesis, text: "- RACE サブレコードローダ = `FUN_0052d800`（`0x52D800`、`[Ghidra]` head）。入口ゲート `0x52D829 call 0x4511c0; 0x52D82E cmp eax,9`（form type 9 = RACE）。"}
  - {target: 0x52D97C, status: hypothesis, text: "- ディスパッチは **即値 cmp 連鎖ではなく差分ジャンプテーブル**（`0x52D97C`〜`0x52D992`）:"}
  - {target: 0x52D97C, status: hypothesis, text: "- `0x52D97C lea eax,[esi-0x4d414e44]`（`esi`=サブレコード FourCC。`'DNAM'`=0x4D414E44 を引く）"}
  - {target: 0x52D982, status: hypothesis, text: "- `0x52D982 cmp eax,0x14` / `0x52D985 ja 0x52DD8C`（範囲 `'DNAM'..'DNAM'+0x14` = `?NAM` 系のみ）"}
  - {target: 0x52D98B, status: hypothesis, text: "- `0x52D98B movzx edx,byte [eax+0x52DEAC]`（バイト表）→ `0x52D992 jmp dword [edx*4+0x52DE80]`（アドレス表）"}
  - {target: 0x52DE80, status: hypothesis, text: "- アドレス表 `0x52DE80`（21 dword）slot0=`0x52DA2D`。バイト表 `0x52DEAC`（21 B）= `00 01 02 0a 03 0a 0a 0a 0a 04 0a 0a 05 0a 0a 06 0a 07 08 0a 09`。"}
  - {target: 0x52DA2D, status: hypothesis, text: "- `'DNAM'`(idx0)→slot0→`0x52DA2D`、`'ENAM'`(1)→slot1→`0x52DB56`、`'HNAM'`(4)→slot3→`0x52DA89`、`'VNAM'`(18)→slot8、`'XNAM'`(20)→slot9。未対応 idx は `0x0a`→slot10=`0x52DD8C`（既定）。"}
  - {target: 0052d800, status: hypothesis, text: "- → **DNAM 即値 xref ではなく、`FUN_0052d800` 内の差分テーブルで到達**する。事前調査の 4 即値（`0x4BC20B`/`0x4BC5CC`/`0x4EE157`/`0x52BFEF`）のうち `0x52BFEF` は本ローダではなく RACE セーブ直列化（§5）。"}
  - {target: 0x52DA2D, status: hypothesis, text: "0x52DA2D: push 8"}
  - {target: 0x52DA2F, status: hypothesis, text: "0x52DA2F: lea  edx,[ebp-0x30]"}
  - {target: 0x52DA32, status: hypothesis, text: "0x52DA32: push edx"}
  - {target: 0x52DA33, status: hypothesis, text: "0x52DA33: mov  ecx,edi          ; edi = TESFile リーダ"}
  - {target: 0x52DA35, status: hypothesis, text: "0x52DA35: call 0x450C20         ; 現サブレコードから 8 B を [ebp-0x30] へ生コピー"}
  - {target: 0x52DA3A, status: hypothesis, text: "0x52DA3A: mov  eax,[ebp-0x30]   ; dword 目"}
  - {target: 0x52DA3D, status: hypothesis, text: "0x52DA3D: mov  ecx,[ebp-0x2C]   ; dword 目"}
  - {target: 0x52DA40, status: hypothesis, text: "0x52DA40: mov  [ebx+0x94],eax   ; ★ slot0 書き込み"}
  - {target: 0x52DA46, status: hypothesis, text: "0x52DA46: mov  [ebx+0x98],ecx   ; ★ slot1 書き込み"}
  - {target: 0x52DA4C, status: hypothesis, text: "0x52DA4C: jmp  0x52DD4C"}
  - {target: 0x94, status: hypothesis, text: "- 書き込み先 = **RACE オブジェクト（`ebx`）の `+0x94`（dword 目）と `+0x98`（dword 目）**。"}
  - {target: 0x450C20, status: hypothesis, text: "- 読み取りは汎用リーダ `0x450C20`（圧縮/サイズ検査付き生コピー）。**この時点では formID のまま**（fixup は §4）。"}
  - {target: 0x94, status: hypothesis, text: "- DNAM = **8 B = 2 dword（formID 対）**。`push 8` と `[+0x94]`/`[+0x98]` の 2 store。"}
  - {target: 0052b490, status: hypothesis, text: "- ゲッタ `FUN_0052b490`（`0x52B490`、`[Ghidra]` head）:"}
  - {target: 0x52B490, status: hypothesis, text: "0x52B490: mov eax,[esp+4]              ; gender"}
  - {target: 0x52B494, status: hypothesis, text: "0x52B494: mov eax,[ecx+eax*4+0x94]     ; = [race + gender*4 + 0x94]"}
  - {target: 0x52B49B, status: hypothesis, text: "0x52B49B: ret 4"}
  - {target: 0x94, status: hypothesis, text: "→ **gender 0 → `+0x94`（= DNAM 1 dword 目）、gender 1 → `+0x98`（= 2 dword 目）**。"}
  - {target: 00519d20, status: hypothesis, text: "- gender の実体 = `FUN_00519d20` の戻り（`0x519D20 cmp byte [ecx+4],0x23; movzx eax,[ecx+0x28]; and eax,1`）。`[NPC_+0x28]` bit0 = **female フラグ**（v666 §8: `FUN_0051ffd0` が 0→`[hair+0x48]&2`=not-male 除外、1→`&4`=not-female 除外）。→ **gender 0 = male**。"}
  - {target: 0xA547D8, status: hypothesis, text: "- `0xA547D8` = `\"Could not find male default hair (%08X) for race '%s' (%08X).\"`（`+0x94` 失敗時）"}
  - {target: 0xA54798, status: hypothesis, text: "- `0xA54798` = `\"Could not find female default hair (%08X) for race '%s' (%08X).\"`（`+0x98` 失敗時）"}
  - {target: 0x0223C8, status: hypothesis, text: "| WoodElf | 0x0223C8 | 0x0690BC | 0x05 (not-female) | 0x069473 | 0x03 (not-male) |"}
  - {target: 0x0191C0, status: hypothesis, text: "| Orc | 0x0191C0 | 0x066A27 | 0x05 (not-female) | 0x064218 | 0x03 (not-male) |"}
  - {target: 0x0223C7, status: hypothesis, text: "| Khajiit | 0x0223C7 | 0x0653D4 | 0x0d (not-female) | 0x0653D0 | 0x09 (中立) |"}
  - {target: 0x000D43, status: hypothesis, text: "| Redguard | 0x000D43 | 0x064215 | 0x01 (中立) | 0x064210 | 0x03 (not-male) |"}
  - {target: 0x05308E, status: hypothesis, text: "- DNAM 欠落（3 件）: `Sheogorath 0x05308E` / `VampireRace 0x000019` / `Dremora 0x038010`。"}
  - {target: 0052ba30, status: hypothesis, text: "- ロード直後（§2）は formID のまま。これを form ポインタへ解決する関数 = **`FUN_0052ba30`（`0x52BA30`）**。参照元は `.rdata` VA `0xA54968` = RACE メインビューテーブル `0xA548FC` + `0x6C` の **slot 27**（`[capstone]`。`find_head` キャッシュは欠落のため `head_name` は `FUN_0052b990` と誤表示するが、`0x52BA22..0x52BA2F` は int3 パディングで `0x52BA30` が独立関数先頭）。"}
  - {target: 0x300, status: hypothesis, text: "- slot27 本体（`+0x300`=VNAM 声、`+0x94`=male hair、`+0x98`=female hair の 3 つを同型で解決）:"}
  - {target: 0x52BB2C, status: hypothesis, text: "0x52BB2C: mov  eax,[esi+0x94]       ; 生 formID"}
  - {target: 0x52BB32, status: hypothesis, text: "0x52BB32: test eax,eax"}
  - {target: 0x52BB34, status: hypothesis, text: "0x52BB34: je   0x52BBA2             ; 0 はスキップ（そのまま 0）"}
  - {target: 0x52BB36, status: hypothesis, text: "0x52BB36: push -1"}
  - {target: 0x52BB38, status: hypothesis, text: "0x52BB38: mov  ecx,esi"}
  - {target: 0x52BB3A, status: hypothesis, text: "0x52BB3A: mov  [esp+8],eax"}
  - {target: 0x52BB3E, status: hypothesis, text: "0x52BB3E: call 0x46B680             ; (race,-1)=レコードの供給 TESFile を取得"}
  - {target: 0x52BB43, status: hypothesis, text: "0x52BB43: push eax"}
  - {target: 0x52BB44, status: hypothesis, text: "0x52BB44: lea  ecx,[esp+8]"}
  - {target: 0x52BB48, status: hypothesis, text: "0x52BB48: push ecx"}
  - {target: 0x52BB49, status: hypothesis, text: "0x52BB49: call 0x46BB20             ; formID を master index 補正（in-place）"}
  - {target: 0x52BB4E, status: hypothesis, text: "0x52BB4E: mov  edx,[esp+0xC]"}
  - {target: 0x52BB64, status: hypothesis, text: "0x52BB64: call 0x46B250             ; ★ formID→form マップ lookup"}
  - {target: 0x52BB77, status: hypothesis, text: "0x52BB77: mov  [esi+0x94],eax       ; ポインタ格納（失敗時は 0）"}
  - {target: 0x52BB7D, status: hypothesis, text: "0x52BB7D: jne  0x52BBA2"}
  - {target: 0x52BB7F, status: hypothesis, text: "0x52BB7F: ... push 0xA547D8 ... call 0x4A7A60   ; \"Could not find male default hair...\""}
  - {target: 0x98, status: hypothesis, text: "`+0x98` は `0x52BBA2`〜 で同型（失敗ログ `0xA54798`）。`+0x300` は `0x52BA42`〜。"}
  - {target: 0x46B250, status: hypothesis, text: "- `0x46B250`（`[capstone]`）= `mov ecx,0xB0613C; ... call 0x55E000`。`0x55E000` は **ハッシュ表探索**: `hash=[esi]->vt[+4](key)` でバケット配列 `[esi+8][hash]` を引き、チェーンを `vt[+8]` で照合。→ **formID→form 解決はハッシュ表（`0xB0613C`）。線形探索ではない**。"}
  - {target: 0052bf20, status: hypothesis, text: "- ポインタである裏取り `[capstone]`: RACE セーブ直列化 `FUN_0052bf20`（`0x52BF20`、`[Ghidra]` head、vtable slot 9）が `0x52BFB2 mov eax,[esi+0x94]` → `0x52BFC8 mov ecx,[eax+0xC]`（**form オブジェクトの `+0xC` = formID**）→ `0x52BFEE push 0x4D414E44`（`'DNAM'`）で 8 B 書き出し。`[eax+0xC]` の deref は `+0x94` が **ポインタ**である証拠。"}
  - {target: 0x94, status: hypothesis, text: "- slot27 の `+0x94`/`+0x98`: 値 0 はスキップし 0 のまま。非 0 で lookup 失敗 → **エラーログ 1 行 + フィールドに 0（NULL）を格納**。−1 でも「そのまま」でもない。"}
  - {target: 005c6ea0, status: hypothesis, text: "- `FUN_005c6ea0`（`0x5C6EA0`、race apply）: `0x5C6EE3 call 0x519D20`（gender）→ `0x5C6EEB call 0x52B490`（`race.DNAM[gender]`）→ `0x5C6EF0 test eax,eax; 0x5C6EF2 je 0x5C6F0F`。**0 なら `[actor+0x1C8]` を書かない（現在値のまま）**。非 0 のときだけ `0x5C6F09 mov [actor+0x1C8],eax`。"}
  - {target: 005c7ba0, status: hypothesis, text: "- `FUN_005c7ba0`（`0x5C7BA0`、リスト再構築 + index 再導出）: `0x5C8483 mov eax,[edx+0xE8]`（race）→ `0x5C8489 add eax,0x8C`（**HNAM リスト先頭**）を線形走査（`0x5C84B0 mov ebp,[eax]`=node->form、`0x5C86D6 mov eax,[eax+4]`=next）。"}
  - {target: 0x5C84BE, status: hypothesis, text: "- `0x5C84BE cmp [actor+0x1C8],0` → 非 0 なら `0x5C85BC cmp [actor+0x1C8],ebp`（**form ポインタ同士の比較**）。一致で `0x5C86AC mov [chargen+0x870],edx`（= 適格 index）。"}
  - {target: 0x1C8, status: hypothesis, text: "- `[actor+0x1C8]==0` のとき: 最初の適格 hair（index 0）で `0x5C85AD mov [chargen+0x870],0`。"}
  - {target: 0x870, status: hypothesis, text: "- 走査で一致しない場合 `[+0x870]` は**書かれない（前値のまま）**。HNAM リスト空なら `0x5C8498 je 0x5C86E7`（ラベル空 + Style min/max=0/−1、`[+0x870]` 書かず）。"}
  - {target: 0x1C8, status: hypothesis, text: "- → **解決手順の要約**: ① race.DNAM[gender]（formID）→ slot27 のハッシュ lookup で form ポインタ（失敗=0）→ ② `[actor+0x1C8]` へ格納（0 なら据え置き）→ ③ `FUN_005c7ba0` が当該 race の HNAM を線形走査し、`[actor+0x1C8]` と一致する適格要素の index を `[+0x870]` に再導出。"}
  - {target: 0052b840, status: hypothesis, text: "- RACE の既定値初期化 = `FUN_0052b840`（`0x52B840`、vtable slot 5、ctor `0x52D100` から `0x52D299` で呼出）。`0x52B8AA mov [ebp+0x94],ebx`（ebx=0）/ `0x52B8B0 mov [ebp+0x98],ebx` で **`+0x94`/`+0x98` = 0**。DNAM ハンドラが呼ばれなければこの 0 が残る。slot27 も 0 をスキップ。"}
  - {target: 0x05308E, status: hypothesis, text: "- `Sheogorath 0x05308E` / `VampireRace 0x000019`: DNAM 欠落 + HNAM=0 → `race.DNAM[gender]=0` → `[actor+0x1C8]` 据え置き → HNAM 空で `0x5C86E7`（Style min/max=0/−1、`[+0x870]` 不変）。"}
  - {target: 0x038010, status: hypothesis, text: "- `Dremora 0x038010`: DNAM 欠落、HNAM=3 だが適格（usable+性別）=0 → `race.DNAM[gender]=0` → `[actor+0x1C8]` 据え置き → 適格 0 のため一致せず `[+0x870]` 不変。"}
  - {target: 0x52BA34, status: hypothesis, text: "- 解決の前提ガード: slot27 冒頭 `0x52BA34 mov eax,[esi+8]; shr eax,3; test al,1; jne 0x52BC41`。`[form+8]`（TESForm フラグ）bit3 が立つフォームは解決をスキップ `[部分確定]`（bit3 の語義は §未確定）。"}
  - {target: 0052d800, status: hypothesis, text: "| DNAM ハンドラ所在 | `FUN_0052d800`(`0x52D800`) の差分テーブル経由 → `0x52DA2D` | `[確定(命令)]` |"}
  - {target: 0x94, status: hypothesis, text: "| 書き込み先オフセット | `[RACE+0x94]`=dword0、`[RACE+0x98]`=dword1 | `[確定(命令)]` |"}
  - {target: 0x94, status: hypothesis, text: "| 性別スロット順 | **male=D 先頭（+0x94）/ female=2 番目（+0x98）** | `[確定(命令)]`／`[確定(ESM)]` |"}
  - {target: 0052ba30, status: hypothesis, text: "| formID→form 解決手順 | RACE vtable **slot27 `FUN_0052ba30`**: `0x46B680`→`0x46BB20`(master 補正)→`0x46B250`(ハッシュ表 `0xB0613C`、`0x55E000`)→格納。**線形探索ではない** | `[確定(命令)]` |"}
  - {target: 0xA547D8, status: hypothesis, text: "| 解決失敗時のフォールバック | フィールドへ **0（NULL）** を格納 + ログ（male `0xA547D8` / female `0xA54798`）。−1 でも「そのまま」でもない | `[確定(命令)]` |"}
  - {target: 005c7ba0, status: hypothesis, text: "| form→添字の再導出 | `FUN_005c7ba0` が HNAM(`race+0x8C`) を**線形走査**し `[actor+0x1C8]` 一致要素の適格 index を `[chargen+0x870]` へ | `[確定(命令)]` |"}
  - {target: 0x1C8, status: hypothesis, text: "| 一致時の index 失敗フォールバック | `[actor+0x1C8]==0` → 最初の適格で index 0。一致なし → `[+0x870]` 不変（前値） | `[確定(命令)]` |"}
  - {target: 0x94, status: hypothesis, text: "| DNAM 欠落レコードの既定値 | **`+0x94`/`+0x98` = 0**（初期化 `FUN_0052b840` の 0 が残る） | `[確定(命令)]` |"}
  - {target: 0x52DC26, status: hypothesis, text: "- `SPLO`(`0x52DC26`): `lea ecx,[ebx+0x2C]; call 0x46F420` → **`[race+0x2C]`**（スペルリスト）。DNAM の `+0x94`/`+0x98` とは別オフセット `[確定(命令)]`。"}
  - {target: 0x52DA89, status: hypothesis, text: "- `HNAM`(`0x52DA89`): リスト先頭 **`[race+0x8C]`**。`CNAM`(`0x52D955`)→`[race+0x9C]`(1 B)、`PNAM`(`0x52DA07`)→`[race+0xA0]`、`UNAM`(`0x52DA1A`)→`[race+0xA4]`。いずれも DNAM と別 `[確定(命令)]`。"}
  - {target: 004edf20, status: hypothesis, text: "- `WTHR` ローダ `FUN_004edf20`（`0x4EDF20`、ゲート `0x4EDF3D cmp al,0x2D`。form type 名表 idx45=`WTHR`）。DNAM は同関数の差分テーブル（`0x4EE11C`/`0x4EE130`）で slot0=`0x4EE07F` へ → `lea eax,[edi+0x18]; call 0x4700E0`。書き込み先 **`[WTHR+0x18]`** で RACE とは別 `[確定(命令)]`。"}
  - {target: 004bc570, status: hypothesis, text: "- `FUN_004bc570`（`0x4BC570`、ゲート `0x4BC58F cmp al,0x29`、名表 idx41=`SBSP`）。DNAM(`0x4BC5CB`)は 0xC B を読み 3 浮動小数→整数化して **`[obj+0x24]`/`[obj+0x26]`/…** へ。RACE とは別構造体 `[確定(命令)]`。"}
  - {target: 0x4D414E44, status: hypothesis, text: "- **同一即値でも解決先が別**: `DNAM` 即値 `0x4D414E44` は RACE では差分テーブル（即値 cmp 無し）、`0x52BFEF` は RACE セーブ直列化の `push 0x4D414E44`（`FUN_0052bf20`）。ハンドラと直列化は別関数 `[確定(命令)]`。"}
  - {target: 0x52BA34, status: hypothesis, text: "- **U-1**: slot27 冒頭の `[form+8]` bit3（`0x52BA34 shr eax,3; test al,1`）の語義。bit3 立で解決スキップ。TESForm フラグ enum 上の名前は未確認 `[部分確定]`。"}
  - {target: 0x6C, status: hypothesis, text: "- **U-2**: slot27 の**呼び出し点**。vtable slot27 への `call dword [reg+0x6C]` は全走査で 0 件（`v669_vcall6c.py`）＝別アドレッシング（`mov eax,[vt]; call [eax+0x6C]` 以外の経路、または間接テーブル）。ESM ロード時か、オーバーライド/セーブロード時かの厳密な位相は未確定。ただし解決ロジックと失敗ログは vanilla の全 RACE に適用される前提のコード `[部分確定]`。"}
  - {target: 0x46B680, status: hypothesis, text: "- **U-3**: `0x46B680`（`[race+0x10]` の連結リストを辿る）が返す「供給 TESFile」と master index 補正 `0x46BB20` の詳細（複数 master 時の byte 変換表）は未追跡 `[部分確定]`。"}
  - {target: 0x4700E0, status: hypothesis, text: "- **U-4**: `0x4700E0`（WTHR DNAM の書手）が formID 解決か文字列かを未確認（本便は書き込み先 `+0x18` の特定まで）`[部分確定]`。"}
  - {target: 005c7ba0, status: hypothesis, text: "- 対象: `FUN_005c7ba0`（`0x5C7BA0`）の HNAM 走査ループ `0x5C84B0..0x5C86E5`。"}
  - {target: 0x5c86d6, status: hypothesis, text: "5c84b4  je   0x5c86d6                ; ノード NULL → リスト終端"}
  - {target: 0x18, status: hypothesis, text: "5c84ba  mov  eax, [esp+0x18]         ; actor"}
  - {target: 0x1c8, status: hypothesis, text: "5c84be  cmp  [eax+0x1c8], ebx        ; actor->既定 hair == 0 ?"}
  - {target: 0x5c85b8, status: hypothesis, text: "5c84c4  jne  0x5c85b8                ; !=0 → 一致判定側"}
  - {target: 0x51fe80, status: hypothesis, text: "5c84ca  call 0x51fe80 (usable?) / 5c84e0 call 0x51ffd0 (gender?)"}
  - {target: 0x14, status: hypothesis, text: "5c84ed  cmp  [esp+0x14], ebx         ; 既出の適格数 counter != 0 ?"}
  - {target: 0x5c85b8, status: hypothesis, text: "5c84f1  jne  0x5c85b8"}
  - {target: 0x870, status: hypothesis, text: "5c85ad  mov  [esi+0x870], ebx        ; ★ index = 0（最初の適格）"}
  - {target: 0x5c86b2, status: hypothesis, text: "5c85b3  jmp  0x5c86b2"}
  - {target: 0x18, status: hypothesis, text: "5c85b8  mov  ecx, [esp+0x18]         ; actor"}
  - {target: 0x1c8, status: hypothesis, text: "5c85bc  cmp  [ecx+0x1c8], ebp        ; actor->既定 hair == 現ノード ?"}
  - {target: 0x5c86b2, status: hypothesis, text: "5c85c2  jne  0x5c86b2                ; 不一致 → 書かない"}
  - {target: 0x14, status: hypothesis, text: "5c86a8  mov  edx, [esp+0x14]         ; counter"}
  - {target: 0x870, status: hypothesis, text: "5c86ac  mov  [esi+0x870], edx        ; ★ index = counter（一致）"}
  - {target: 0x51fe80, status: hypothesis, text: "5c86b4  call 0x51fe80                ; usable?"}
  - {target: 0x51ffd0, status: hypothesis, text: "5c86c4  call 0x51ffd0                ; gender?"}
  - {target: 0x14, status: hypothesis, text: "5c86cd  add  [esp+0x14], 1           ; counter++"}
  - {target: 0x1c, status: hypothesis, text: "5c86d2  mov  eax, [esp+0x1c]; mov eax, [eax+4]; cmp eax, ebx; jne 0x5c84b0"}
  - {target: 0x5c8751, status: hypothesis, text: "5c86e5  jmp  0x5c8751                ; リスト終端（min/max 0/−1 側）"}
  - {target: 0x870, status: hypothesis, text: "- `[esi+0x870]` の書き手は **`0x5C85AD`（=0）と `0x5C86AC`（=counter）の 2 件のみ**。"}
  - {target: 0x1c8, status: hypothesis, text: "- → **一致なし（`[actor+0x1c8] != 0` かつ HNAM に該当なし）では `[+0x870]` を書かない = 前値据え置き**。**−1 も 0 フォールバックもしない**。"}
  - {target: 0x1c8, status: hypothesis, text: "- `DNAM==NULL`（`[actor+0x1c8]==0`）で HNAM に適格がある場合のみ `0x5C85AD` で **index 0**。HNAM 空（Sheogorath / VampireRace）は最初の適格が無く書かない → 据え置き。"}
  - {target: 0x5C86AC, status: hypothesis, text: "- Dremora 型（DNAM の form が HNAM に無い）→ `0x5C86AC` に到達せず → 据え置き。"}
  - {target: 0x870, status: hypothesis, text: "- 実装（行2 の失敗側）: 走査失敗は「index を変更しない」。初期 index は race apply 側（`[+0x870]` の初期値）に委ねる。0/−1 の縮退は min/max 側（`0x5C8751` 以降）のみ。"}
値表: claims.tsv#36943-37051, targets.tsv

# v669 裁定書 — RACE.DNAM のサブレコード処理（形式と解決手順）

- 対象: `Oblivion.exe` v1.2.0416（`7898624 B`, md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、image base `0x400000`
- ESM: `D:\re\Oblivion.esm`（`277504985 B`、read-only）
- probe: `D:\re\v669_probe.py` / `v669_dis.py` / `v669_dump.py` / `v669_esm.py` / `v669_scan3.py` / `v669_vcall.py`（すべて EXIT=0、生バイトは `BLOB`）
- 来歴の凡例: `[Ghidra]`=既存の named_funcs キャッシュ head / `[capstone]`=逆アセンブル実読 / `[ESM]`=ESM 実測
- 依頼元: #211（判定表 行2「race 変更時は新 race の既定 hair（RACE.DNAM[gender]）に再設定し index を再導出」）
- 先行: v666 §3/§U-2（DNAM の生 8 B ストアまでは既出。fixup 本体 = 本便で特定）

---

## 事実

### 1. ハンドラ同定経路 `[capstone]` / `[Ghidra]`

- RACE サブレコードローダ = `FUN_0052d800`（`0x52D800`、`[Ghidra]` head）。入口ゲート `0x52D829 call 0x4511c0; 0x52D82E cmp eax,9`（form type 9 = RACE）。
- ディスパッチは **即値 cmp 連鎖ではなく差分ジャンプテーブル**（`0x52D97C`〜`0x52D992`）:
  - `0x52D97C lea eax,[esi-0x4d414e44]`（`esi`=サブレコード FourCC。`'DNAM'`=0x4D414E44 を引く）
  - `0x52D982 cmp eax,0x14` / `0x52D985 ja 0x52DD8C`（範囲 `'DNAM'..'DNAM'+0x14` = `?NAM` 系のみ）
  - `0x52D98B movzx edx,byte [eax+0x52DEAC]`（バイト表）→ `0x52D992 jmp dword [edx*4+0x52DE80]`（アドレス表）
- アドレス表 `0x52DE80`（21 dword）slot0=`0x52DA2D`。バイト表 `0x52DEAC`（21 B）= `00 01 02 0a 03 0a 0a 0a 0a 04 0a 0a 05 0a 0a 06 0a 07 08 0a 09`。
  - `'DNAM'`(idx0)→slot0→`0x52DA2D`、`'ENAM'`(1)→slot1→`0x52DB56`、`'HNAM'`(4)→slot3→`0x52DA89`、`'VNAM'`(18)→slot8、`'XNAM'`(20)→slot9。未対応 idx は `0x0a`→slot10=`0x52DD8C`（既定）。
- → **DNAM 即値 xref ではなく、`FUN_0052d800` 内の差分テーブルで到達**する。事前調査の 4 即値（`0x4BC20B`/`0x4BC5CC`/`0x4EE157`/`0x52BFEF`）のうち `0x52BFEF` は本ローダではなく RACE セーブ直列化（§5）。

### 2. DNAM ハンドラ本体 `[capstone]`

```
0x52DA2D: push 8
0x52DA2F: lea  edx,[ebp-0x30]
0x52DA32: push edx
0x52DA33: mov  ecx,edi          ; edi = TESFile リーダ
0x52DA35: call 0x450C20         ; 現サブレコードから 8 B を [ebp-0x30] へ生コピー
0x52DA3A: mov  eax,[ebp-0x30]   ; dword 目
0x52DA3D: mov  ecx,[ebp-0x2C]   ; dword 目
0x52DA40: mov  [ebx+0x94],eax   ; ★ slot0 書き込み
0x52DA46: mov  [ebx+0x98],ecx   ; ★ slot1 書き込み
0x52DA4C: jmp  0x52DD4C
```

- 書き込み先 = **RACE オブジェクト（`ebx`）の `+0x94`（dword 目）と `+0x98`（dword 目）**。
- 読み取りは汎用リーダ `0x450C20`（圧縮/サイズ検査付き生コピー）。**この時点では formID のまま**（fixup は §4）。

### 3. バイト数・レイアウト・性別スロット順 `[capstone]` / `[ESM]`

- DNAM = **8 B = 2 dword（formID 対）**。`push 8` と `[+0x94]`/`[+0x98]` の 2 store。
- ゲッタ `FUN_0052b490`（`0x52B490`、`[Ghidra]` head）:
  ```
  0x52B490: mov eax,[esp+4]              ; gender
  0x52B494: mov eax,[ecx+eax*4+0x94]     ; = [race + gender*4 + 0x94]
  0x52B49B: ret 4
  ```
  → **gender 0 → `+0x94`（= DNAM 1 dword 目）、gender 1 → `+0x98`（= 2 dword 目）**。
- gender の実体 = `FUN_00519d20` の戻り（`0x519D20 cmp byte [ecx+4],0x23; movzx eax,[ecx+0x28]; and eax,1`）。`[NPC_+0x28]` bit0 = **female フラグ**（v666 §8: `FUN_0051ffd0` が 0→`[hair+0x48]&2`=not-male 除外、1→`&4`=not-female 除外）。→ **gender 0 = male**。
- よって **`DNAM[0]`（先頭 dword）= male 既定 hair、`DNAM[1]` = female 既定 hair**。
- 決定打（コード内文字列、`[capstone]`）: 解決失敗ログ
  - `0xA547D8` = `"Could not find male default hair (%08X) for race '%s' (%08X)."`（`+0x94` 失敗時）
  - `0xA54798` = `"Could not find female default hair (%08X) for race '%s' (%08X)."`（`+0x98` 失敗時）
- ESM 実測（`v669_esm.py`、`[ESM]`）: RACE 15 件中 **12 件が DNAM=8 B**。全 dword が HAIR レコードに解決。`HAIR.DATA` フラグ（`&1`=usable / `&2`=not-male / `&4`=not-female）で照合:

| race | formID | DNAM[0] | f0 | DNAM[1] | f1 |
|---|---|---|---|---|---|
| WoodElf | 0x0223C8 | 0x0690BC | 0x05 (not-female) | 0x069473 | 0x03 (not-male) |
| Orc | 0x0191C0 | 0x066A27 | 0x05 (not-female) | 0x064218 | 0x03 (not-male) |
| Khajiit | 0x0223C7 | 0x0653D4 | 0x0d (not-female) | 0x0653D0 | 0x09 (中立) |
| Redguard | 0x000D43 | 0x064215 | 0x01 (中立) | 0x064210 | 0x03 (not-male) |

  - **`DNAM[0]`=male 専用/中立、`DNAM[1]`=female 専用/中立**が全 12 件で成立。
- DNAM 欠落（3 件）: `Sheogorath 0x05308E` / `VampireRace 0x000019` / `Dremora 0x038010`。

### 4. 格納値の種別と解決手順 `[capstone]`

**保存/実行時は form ポインタ。ESM/ロード直後は formID。**

- ロード直後（§2）は formID のまま。これを form ポインタへ解決する関数 = **`FUN_0052ba30`（`0x52BA30`）**。参照元は `.rdata` VA `0xA54968` = RACE メインビューテーブル `0xA548FC` + `0x6C` の **slot 27**（`[capstone]`。`find_head` キャッシュは欠落のため `head_name` は `FUN_0052b990` と誤表示するが、`0x52BA22..0x52BA2F` は int3 パディングで `0x52BA30` が独立関数先頭）。
- slot27 本体（`+0x300`=VNAM 声、`+0x94`=male hair、`+0x98`=female hair の 3 つを同型で解決）:
  ```
  0x52BB2C: mov  eax,[esi+0x94]       ; 生 formID
  0x52BB32: test eax,eax
  0x52BB34: je   0x52BBA2             ; 0 はスキップ（そのまま 0）
  0x52BB36: push -1
  0x52BB38: mov  ecx,esi
  0x52BB3A: mov  [esp+8],eax
  0x52BB3E: call 0x46B680             ; (race,-1)=レコードの供給 TESFile を取得
  0x52BB43: push eax
  0x52BB44: lea  ecx,[esp+8]
  0x52BB48: push ecx
  0x52BB49: call 0x46BB20             ; formID を master index 補正（in-place）
  0x52BB4E: mov  edx,[esp+0xC]
  0x52BB64: call 0x46B250             ; ★ formID→form マップ lookup
  0x52BB77: mov  [esi+0x94],eax       ; ポインタ格納（失敗時は 0）
  0x52BB7D: jne  0x52BBA2
  0x52BB7F: ... push 0xA547D8 ... call 0x4A7A60   ; "Could not find male default hair..."
  ```
  `+0x98` は `0x52BBA2`〜 で同型（失敗ログ `0xA54798`）。`+0x300` は `0x52BA42`〜。
- `0x46B250`（`[capstone]`）= `mov ecx,0xB0613C; ... call 0x55E000`。`0x55E000` は **ハッシュ表探索**: `hash=[esi]->vt[+4](key)` でバケット配列 `[esi+8][hash]` を引き、チェーンを `vt[+8]` で照合。→ **formID→form 解決はハッシュ表（`0xB0613C`）。線形探索ではない**。
- ポインタである裏取り `[capstone]`: RACE セーブ直列化 `FUN_0052bf20`（`0x52BF20`、`[Ghidra]` head、vtable slot 9）が `0x52BFB2 mov eax,[esi+0x94]` → `0x52BFC8 mov ecx,[eax+0xC]`（**form オブジェクトの `+0xC` = formID**）→ `0x52BFEE push 0x4D414E44`（`'DNAM'`）で 8 B 書き出し。`[eax+0xC]` の deref は `+0x94` が **ポインタ**である証拠。

### 5. 解決失敗時のフォールバック `[capstone]`

- slot27 の `+0x94`/`+0x98`: 値 0 はスキップし 0 のまま。非 0 で lookup 失敗 → **エラーログ 1 行 + フィールドに 0（NULL）を格納**。−1 でも「そのまま」でもない。
- 続く chargen 側（`[capstone]`）:
  - `FUN_005c6ea0`（`0x5C6EA0`、race apply）: `0x5C6EE3 call 0x519D20`（gender）→ `0x5C6EEB call 0x52B490`（`race.DNAM[gender]`）→ `0x5C6EF0 test eax,eax; 0x5C6EF2 je 0x5C6F0F`。**0 なら `[actor+0x1C8]` を書かない（現在値のまま）**。非 0 のときだけ `0x5C6F09 mov [actor+0x1C8],eax`。
  - `FUN_005c7ba0`（`0x5C7BA0`、リスト再構築 + index 再導出）: `0x5C8483 mov eax,[edx+0xE8]`（race）→ `0x5C8489 add eax,0x8C`（**HNAM リスト先頭**）を線形走査（`0x5C84B0 mov ebp,[eax]`=node->form、`0x5C86D6 mov eax,[eax+4]`=next）。
    - `0x5C84BE cmp [actor+0x1C8],0` → 非 0 なら `0x5C85BC cmp [actor+0x1C8],ebp`（**form ポインタ同士の比較**）。一致で `0x5C86AC mov [chargen+0x870],edx`（= 適格 index）。
    - `[actor+0x1C8]==0` のとき: 最初の適格 hair（index 0）で `0x5C85AD mov [chargen+0x870],0`。
    - 走査で一致しない場合 `[+0x870]` は**書かれない（前値のまま）**。HNAM リスト空なら `0x5C8498 je 0x5C86E7`（ラベル空 + Style min/max=0/−1、`[+0x870]` 書かず）。
  - → **解決手順の要約**: ① race.DNAM[gender]（formID）→ slot27 のハッシュ lookup で form ポインタ（失敗=0）→ ② `[actor+0x1C8]` へ格納（0 なら据え置き）→ ③ `FUN_005c7ba0` が当該 race の HNAM を線形走査し、`[actor+0x1C8]` と一致する適格要素の index を `[+0x870]` に再導出。

### 6. DNAM 欠落時の既定値・HNAM=0 / 適格 0 `[capstone]` / `[ESM]`

- RACE の既定値初期化 = `FUN_0052b840`（`0x52B840`、vtable slot 5、ctor `0x52D100` から `0x52D299` で呼出）。`0x52B8AA mov [ebp+0x94],ebx`（ebx=0）/ `0x52B8B0 mov [ebp+0x98],ebx` で **`+0x94`/`+0x98` = 0**。DNAM ハンドラが呼ばれなければこの 0 が残る。slot27 も 0 をスキップ。
- `[ESM]`/`[capstone]` の実挙動:
  - `Sheogorath 0x05308E` / `VampireRace 0x000019`: DNAM 欠落 + HNAM=0 → `race.DNAM[gender]=0` → `[actor+0x1C8]` 据え置き → HNAM 空で `0x5C86E7`（Style min/max=0/−1、`[+0x870]` 不変）。
  - `Dremora 0x038010`: DNAM 欠落、HNAM=3 だが適格（usable+性別）=0 → `race.DNAM[gender]=0` → `[actor+0x1C8]` 据え置き → 適格 0 のため一致せず `[+0x870]` 不変。
- 解決の前提ガード: slot27 冒頭 `0x52BA34 mov eax,[esi+8]; shr eax,3; test al,1; jne 0x52BC41`。`[form+8]`（TESForm フラグ）bit3 が立つフォームは解決をスキップ `[部分確定]`（bit3 の語義は §未確定）。

---

## 判定

| 決定 | 答え | ラベル |
|---|---|---|
| DNAM ハンドラ所在 | `FUN_0052d800`(`0x52D800`) の差分テーブル経由 → `0x52DA2D` | `[確定(命令)]` |
| 書き込み先オフセット | `[RACE+0x94]`=dword0、`[RACE+0x98]`=dword1 | `[確定(命令)]` |
| バイト数 | **8 B（2 dword）** | `[確定(命令)]` |
| 性別スロット順 | **male=D 先頭（+0x94）/ female=2 番目（+0x98）** | `[確定(命令)]`／`[確定(ESM)]` |
| 格納値の種別 | ESM/ロード直後 = **formID**（生 dword）。解決後 = **form ポインタ**（リスト添字ではない） | `[確定(命令)]`／`[確定(ESM)]` |
| formID→form 解決手順 | RACE vtable **slot27 `FUN_0052ba30`**: `0x46B680`→`0x46BB20`(master 補正)→`0x46B250`(ハッシュ表 `0xB0613C`、`0x55E000`)→格納。**線形探索ではない** | `[確定(命令)]` |
| 解決失敗時のフォールバック | フィールドへ **0（NULL）** を格納 + ログ（male `0xA547D8` / female `0xA54798`）。−1 でも「そのまま」でもない | `[確定(命令)]` |
| form→添字の再導出 | `FUN_005c7ba0` が HNAM(`race+0x8C`) を**線形走査**し `[actor+0x1C8]` 一致要素の適格 index を `[chargen+0x870]` へ | `[確定(命令)]` |
| 一致時の index 失敗フォールバック | `[actor+0x1C8]==0` → 最初の適格で index 0。一致なし → `[+0x870]` 不変（前値） | `[確定(命令)]` |
| DNAM 欠落レコードの既定値 | **`+0x94`/`+0x98` = 0**（初期化 `FUN_0052b840` の 0 が残る） | `[確定(命令)]` |

---

## 陰性対照

- **同一 RACE 内の別サブレコード（書き込み先が異なる）**:
  - `SPLO`(`0x52DC26`): `lea ecx,[ebx+0x2C]; call 0x46F420` → **`[race+0x2C]`**（スペルリスト）。DNAM の `+0x94`/`+0x98` とは別オフセット `[確定(命令)]`。
  - `HNAM`(`0x52DA89`): リスト先頭 **`[race+0x8C]`**。`CNAM`(`0x52D955`)→`[race+0x9C]`(1 B)、`PNAM`(`0x52DA07`)→`[race+0xA0]`、`UNAM`(`0x52DA1A`)→`[race+0xA4]`。いずれも DNAM と別 `[確定(命令)]`。
- **別レコード種の DNAM ハンドラ（同一構造体に書かない）**:
  - `WTHR` ローダ `FUN_004edf20`（`0x4EDF20`、ゲート `0x4EDF3D cmp al,0x2D`。form type 名表 idx45=`WTHR`）。DNAM は同関数の差分テーブル（`0x4EE11C`/`0x4EE130`）で slot0=`0x4EE07F` へ → `lea eax,[edi+0x18]; call 0x4700E0`。書き込み先 **`[WTHR+0x18]`** で RACE とは別 `[確定(命令)]`。
  - `FUN_004bc570`（`0x4BC570`、ゲート `0x4BC58F cmp al,0x29`、名表 idx41=`SBSP`）。DNAM(`0x4BC5CB`)は 0xC B を読み 3 浮動小数→整数化して **`[obj+0x24]`/`[obj+0x26]`/…** へ。RACE とは別構造体 `[確定(命令)]`。
- **同一即値でも解決先が別**: `DNAM` 即値 `0x4D414E44` は RACE では差分テーブル（即値 cmp 無し）、`0x52BFEF` は RACE セーブ直列化の `push 0x4D414E44`（`FUN_0052bf20`）。ハンドラと直列化は別関数 `[確定(命令)]`。

---

## 未確定

- **U-1**: slot27 冒頭の `[form+8]` bit3（`0x52BA34 shr eax,3; test al,1`）の語義。bit3 立で解決スキップ。TESForm フラグ enum 上の名前は未確認 `[部分確定]`。
- **U-2**: slot27 の**呼び出し点**。vtable slot27 への `call dword [reg+0x6C]` は全走査で 0 件（`v669_vcall6c.py`）＝別アドレッシング（`mov eax,[vt]; call [eax+0x6C]` 以外の経路、または間接テーブル）。ESM ロード時か、オーバーライド/セーブロード時かの厳密な位相は未確定。ただし解決ロジックと失敗ログは vanilla の全 RACE に適用される前提のコード `[部分確定]`。
- **U-3**: `0x46B680`（`[race+0x10]` の連結リストを辿る）が返す「供給 TESFile」と master index 補正 `0x46BB20` の詳細（複数 master 時の byte 変換表）は未追跡 `[部分確定]`。
- **U-4**: `0x4700E0`（WTHR DNAM の書手）が formID 解決か文字列かを未確認（本便は書き込み先 `+0x18` の特定まで）`[部分確定]`。

---

## port（#211 判定表 行2）への含意

- ESM パーサ: `RACE.DNAM` を **8 B = `[male:u32, female:u32]` の formID 対**として読む（順は male 先頭）。`ESM` 実測 12/15 件、欠落 3 件（Sheogorath/VampireRace/Dremora）。
- race 変更時: `hair := DNAM[gender]`（gender 0=male→male formID、1=female→female formID）を HAIR レコードへ解決（ハッシュ/マップでフォーム解決、失敗なら 0）。`DNAM` 欠落 race は既定 hair 無し（0）。
- index 再導出: 当該 race の `HNAM` を線形走査し、`HAIR.DATA &1`(usable) かつ性別適格（`&2`=not-male / `&4`=not-female を性別で除外）の要素を 0 起点で数え、`hair` と一致する要素の index を採る。actor の hair が 0 のときは最初の適格 index=0。一致なしは index 据え置き（再計算しない）。HNAM 空/適格 0 のとき Style の min/max = 0/−1。

---

## 追補（index 再導出の失敗側・2026-12-02）`[確定(命令)]`

- 対象: `FUN_005c7ba0`（`0x5C7BA0`）の HNAM 走査ループ `0x5C84B0..0x5C86E5`。

```text
5c84b0  mov  ebp, [eax]              ; ebp = 現在の hair ノード
5c84b2  cmp  ebp, ebx
5c84b4  je   0x5c86d6                ; ノード NULL → リスト終端
5c84ba  mov  eax, [esp+0x18]         ; actor
5c84be  cmp  [eax+0x1c8], ebx        ; actor->既定 hair == 0 ?
5c84c4  jne  0x5c85b8                ; !=0 → 一致判定側
        ; --- ==0 側: 最初の適格を探して index 0 ---
5c84ca  call 0x51fe80 (usable?) / 5c84e0 call 0x51ffd0 (gender?)
5c84ed  cmp  [esp+0x14], ebx         ; 既出の適格数 counter != 0 ?
5c84f1  jne  0x5c85b8
5c85ad  mov  [esi+0x870], ebx        ; ★ index = 0（最初の適格）
5c85b3  jmp  0x5c86b2
        ; --- 一致判定側 ---
5c85b8  mov  ecx, [esp+0x18]         ; actor
5c85bc  cmp  [ecx+0x1c8], ebp        ; actor->既定 hair == 現ノード ?
5c85c2  jne  0x5c86b2                ; 不一致 → 書かない
5c86a8  mov  edx, [esp+0x14]         ; counter
5c86ac  mov  [esi+0x870], edx        ; ★ index = counter（一致）
5c86b2  mov  ecx, ebp
5c86b4  call 0x51fe80                ; usable?
5c86c4  call 0x51ffd0                ; gender?
5c86cd  add  [esp+0x14], 1           ; counter++
5c86d2  mov  eax, [esp+0x1c]; mov eax, [eax+4]; cmp eax, ebx; jne 0x5c84b0
5c86e5  jmp  0x5c8751                ; リスト終端（min/max 0/−1 側）
```

- `[esi+0x870]` の書き手は **`0x5C85AD`（=0）と `0x5C86AC`（=counter）の 2 件のみ**。
- → **一致なし（`[actor+0x1c8] != 0` かつ HNAM に該当なし）では `[+0x870]` を書かない = 前値据え置き**。**−1 も 0 フォールバックもしない**。
- `DNAM==NULL`（`[actor+0x1c8]==0`）で HNAM に適格がある場合のみ `0x5C85AD` で **index 0**。HNAM 空（Sheogorath / VampireRace）は最初の適格が無く書かない → 据え置き。
- Dremora 型（DNAM の form が HNAM に無い）→ `0x5C86AC` に到達せず → 据え置き。
- 実装（行2 の失敗側）: 走査失敗は「index を変更しない」。初期 index は race apply 側（`[+0x870]` の初期値）に委ねる。0/−1 の縮退は min/max 側（`0x5C8751` 以降）のみ。
