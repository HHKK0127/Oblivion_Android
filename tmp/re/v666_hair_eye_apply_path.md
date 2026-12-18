id: v666
title: v666 裁定書 — chargen Hair/Eyes の適用経路・範囲外処理・0 件時・性別絞り（#211 R4）
claim: 注: 依頼は v660 を指定していたが、v660 は Random/Reset 裁定が使用中（tmp/re/v660_random_reset_eyes_race_ruling.md）のため、衝突規則に従い次番 **v666** へずらした。
status: confirmed
kind: 裁定
targets: 0x870, 0x519D20, 0x000019, 0x038010, 0x05308E, 0x51ED80, 0x1C8, 0x4DB6B0, 0xffffffff, 0x170, 0x520017, 0x5CE53C
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、image base `0x400000`）と `Oblivion.esm`（`D:\\re\\Oblivion.esm`、277,504,985 B）。"}
  - {target: 005cdef0, status: hypothesis, text: "per-tick の menu→actor 同期は `FUN_005cdef0`（`0x5CDEF0`〜`0x5CE561`、`ret`）が行う。1 関数で全 trait を順に読む `[確定(命令)]`。"}
  - {target: 0xB38F90, status: hypothesis, text: "- Eyes: tile `{要素 sEyes=0xB38F90, 頁 sMain=0xB38F70}` を `0x5CE4A8 call 0x5C3440`（GetTile）で解決 → `0x5CE4AF call 0x588BD0`（GetFloat, trait `0xFAE`=user0）→ `0x5CE4B4 call 0x9828C0`（float→int）→ `0x5CE4B9 cmp eax, [edi+0x87C]` → 不一致なら `0x5CE4C5 mov [edi+0x87C], eax` → `0x5CE4CB call 0x5C9980`（Eyes apply）。"}
  - {target: 0xB38FB8, status: hypothesis, text: "- Style: tile `{要素 sStyle=0xB38FB8, 頁 sHair=0xB38F88}` を `0x5CE521 call 0x5C3440`（GetTile）で解決 → `0x5CE528 call 0x588BD0`（GetFloat(user0)）→ `0x5CE52D call 0x9828C0`（int）→ `0x5CE532 cmp eax,[edi+0x870]` → 不一致なら `0x5CE53C mov [edi+0x870],eax` → `0x5CE542 call 0x5C5B00`（Style apply）。"}
  - {target: 0x5CE1C3, status: hypothesis, text: "- Hair Color: `0x5CE1C3` GetFloat(user0) → `0x5CE1C8 fild [edi+0x88C]` と比較 → 不一致なら `0x5CE1D9 call 0x5C5F00`（HairColor apply）→ `0x5CE240 mov [edi+0x88C],eax`。"}
  - {target: 0x870, status: hypothesis, text: "**適用経路は `[+0x870]` / `[+0x87C]` / `[+0x88C]`（actor 側フィールド）を直接読む**。メニュー側 tile の user0 は per-tick で actor フィールドへコピーされ、apply 関数は actor フィールドを読む `[確定(命令)]`。"}
  - {target: 005c5b00, status: hypothesis, text: "- `FUN_005c5b00`（Style apply）先頭: `0x5C5B27 push 1; 0x5C5B29 call 0x5C50A0`（前提チェック）→ `0x5C5B89 call 0x5C3440`（tile 解決）→ `0x5C5B8E fild [esi+0x870]` → `0x5C5B9A GetFloat(tile,user0)` と比較 → 不一致で `0x5C5C0C call 0x5C2B50`。"}
  - {target: 005c9980, status: hypothesis, text: "- `FUN_005c9980`（Eyes apply）: `0x5C99A7 call 0x5C3E10`（前提チェック）→ `0x5C9A0C fild [esi+0x87C]` → `0x5C9A18 GetFloat(tile,user0)` と比較 → 不一致で `0x5C9A8A call 0x5C2B50`。**Style apply と命令形が同一**（構造的対）。"}
  - {target: 0x5C2B50, status: hypothesis, text: "- `0x5C2B50` は「user3(`0xFB1`) へ `-user0` → 値 → `0.0` を 3 連書き」する通知関数（`0x5C2B5C` GetFloat(user0) / `0x5C2B61 fchs` / `0x5C2B6E`/`0x5C2B82`/`0x5C2B94` SetFloat(user3)）。"}
  - {target: 0x870, status: hypothesis, text: "### 1. `[+0x870]` を読む/書く全命令（capstone 全走査）"}
  - {target: 0x870, status: hypothesis, text: "`.text` 全線形逆アセンブル（`skipdata`、2,258,215 命令）で `[reg+0x870]` を op_str に含む命令は **16 件**。chargen 帯（`0x5Cxxxx`）は次の **12 件** `[確定(命令)]`。"}
  - {target: 0x5C4BC2, status: hypothesis, text: "| `0x5C4BC2` | `mov [ebx+0x870], ecx` | write（`FUN_005c4920`、値 = `[esp+0x14]`） |"}
  - {target: 0x5C5005, status: hypothesis, text: "| `0x5C5005` | `mov [esi+0x870], ebx` | write 0（`FUN_005c4e40`、ctor 初期化。`ebx=0`） |"}
  - {target: 0x5C5200, status: hypothesis, text: "| `0x5C5200` | `cmp ebp, [edi+0x870]` | read 比較（`FUN_005c50a0`、`ebp=-1`） |"}
  - {target: 0x5C522E, status: hypothesis, text: "| `0x5C522E` | `cmp ebp, [edi+0x870]` | read 比較（同） |"}
  - {target: 0x5C5B8E, status: hypothesis, text: "| `0x5C5B8E` | `fild [esi+0x870]` | read（`FUN_005c5b00` Style apply） |"}
  - {target: 0x5C5BAA, status: hypothesis, text: "| `0x5C5BAA` | `fild [esi+0x870]` | read（同） |"}
  - {target: 0x5C85AD, status: hypothesis, text: "| `0x5C85AD` | `mov [esi+0x870], ebx` | write 0（`FUN_005c7ba0`、`ebx=0`） |"}
  - {target: 0x5C86AC, status: hypothesis, text: "| `0x5C86AC` | `mov [esi+0x870], edx` | write（`FUN_005c7ba0`、値 = `[esp+0x14]`） |"}
  - {target: 0x5C888C, status: hypothesis, text: "| `0x5C888C` | `fild [esi+0x870]` | read（`FUN_005c7ba0`、tile user0 と比較） |"}
  - {target: 0x5C88A8, status: hypothesis, text: "| `0x5C88A8` | `fild [esi+0x870]` | read（同） |"}
  - {target: 0x5CE532, status: hypothesis, text: "| `0x5CE532` | `cmp eax, [edi+0x870]` | read 比較（`FUN_005cdef0` tick） |"}
  - {target: 0x5CE53C, status: hypothesis, text: "| `0x5CE53C` | `mov [edi+0x870], eax` | write（`FUN_005cdef0` tick、値 = menu user0 の int） |"}
  - {target: 0x870, status: hypothesis, text: "**`[+0x870]` を HAIR 配列の添字に直接使う箇所は無い**。`[+0x870]` はあくまで「Style トグルの index」であり、髪メッシュ配列の添字ではない。髪の選択は `[actor+0x1C8]`（hair form ポインタ）が担う（§2・§6）`[確定(命令)]`。"}
  - {target: 0x870, status: hypothesis, text: "`[+0x870]` の全 write（chargen 帯）は 5 件。"}
  - {target: 0x5C4BC2, status: hypothesis, text: "| 1 | `0x5C4BC2` | 派生コピー | `[esp+0x14]` = 新規適格 hair の index | `FUN_005c4920` ← `0x5C993F`（gender 変更ハンドラ `FUN_005c9770`） |"}
  - {target: 0x5C5005, status: hypothesis, text: "| 2 | `0x5C5005` | **0 ストア** | `ebx=0` | `FUN_005c4e40`（chargen オブジェクト ctor） |"}
  - {target: 0x5C85AD, status: hypothesis, text: "| 3 | `0x5C85AD` | **0 ストア** | `ebx=0` | `FUN_005c7ba0` ← `0x5CDED2`（race 変更 `FUN_005cda30` の末尾） |"}
  - {target: 0x5C86AC, status: hypothesis, text: "| 4 | `0x5C86AC` | 派生コピー | `[esp+0x14]` = `[actor+0x1C8]` の適格 index | 同上 |"}
  - {target: 0x5CE53C, status: hypothesis, text: "| 5 | `0x5CE53C` | menu 由来コピー | `int(GetFloat(tile,user0))` | tick `FUN_005cdef0`（毎フレーム） |"}
  - {target: 0x5CE2AA, status: hypothesis, text: "**順序（race 変更時）**: tick が race 差を検出（`0x5CE2AA cmp ebp,[edi+0x86C]` → `0x5CE2B4 call 0x5CDA30` → `0x5CE2B9 mov [edi+0x86C],ebp`）し、`FUN_005cda30` の実行中に次が起きる `[確定(命令)]`:"}
  - {target: 0x5CDBDD, status: hypothesis, text: "1. `0x5CDBDD call 0x5C6EA0` → `FUN_005c6ea0` が `[actor+0x1C8] = FUN_0052b490(race, gender)` を書く（`0x5C6F09`）。`FUN_0052b490` は `[race + gender*4 + 0x94]` を返す（`0x52B494`）。"}
  - {target: 0x5CDED2, status: hypothesis, text: "2. `0x5CDED2 call 0x5C7BA0` → `FUN_005c7ba0` がリスト再構築と同時に `[0x870]` を再導出（`0x5C85AD`=0 または `0x5C86AC`=`[actor+0x1C8]` の適格 index）。"}
  - {target: 0x5CE4D0, status: hypothesis, text: "3. その後 tick の Style ブロック（`0x5CE4D0`〜`0x5CE542`）が `[0x870]` を読んで `FUN_005c5b00` を呼ぶ。"}
  - {target: 0x94, status: hypothesis, text: "### 3. `[race+0x94]` = 既定 hair（RACE `DNAM`）`[確定(ESM)]`／`[確定(命令)]`"}
  - {target: 0052d800, status: hypothesis, text: "- RACE ローダ `FUN_0052d800` の NAM ジャンプテーブル（`0x52DE80`/`0x52DEAC`、capstone で復号）で **`DNAM` → `0x52DA2D`**。`0x52DA2D` は 8 B サブレコードを読み `0x52DA40 mov [ebx+0x94],eax` / `0x52DA46 mov [ebx+0x98],ecx`（`ebx`=RACE オブジェクト）。"}
  - {target: 0052b490, status: hypothesis, text: "- `FUN_0052b490(race, gender)` = `[race + gender*4 + 0x94]`（`0x52B494`）＝ DNAM の 2 dword 目/1 dword 目。"}
  - {target: 0x23FE9, status: hypothesis, text: "- ESM 実測（`[ESM]`）: RACE 15 件中 12 件が `DNAM`（8 B）を持ち、**全件が HAIR レコードに解決**（例 Argonian `0x23FE9` = `0x064F32,0x064F33`、WoodElf `0x223C8` = `0x0690BC,0x069473`）。`DNAM` 欠落は Sheogorath `0x5308E` / VampireRace `0x19` / Dremora `0x38010` の 3 件。"}
  - {target: 0x94, status: hypothesis, text: "- → **`race+0x94` = 男性既定 hair、`race+0x98` = 女性既定 hair**（DNAM = 既定 hair の formID 対。実行時は form ポインタに解決される。§6 の比較が form ポインタ同士で成立するため）。"}
  - {target: 005c5b00, status: hypothesis, text: "- **Style / Eyes の apply に clamp / 生添字検査 / 早期 return は無い**。`FUN_005c5b00`・`FUN_005c9980` は `[+0x870]` / `[+0x87C]` をそのまま `fild` して tile user0 と比較するだけ（§0）。"}
  - {target: 0x870, status: hypothesis, text: "- tick は menu user0 の int をそのまま `[+0x870]` に書く（`0x5CE53C`）。範囲検査は無い。"}
  - {target: 0x5C87A8, status: hypothesis, text: "- Style: `0x5C87A8 fldz` + `0x5C87AE push 0xFB2`（user4=min=**0.0**）、`0x5C8811 mov edx,[esp+0x14]`（適格 hair 件数）+ `0x5C8815 add edx,-1` + `0x5C8826 push 0xFB3`（user5=max=**件数−1**）。"}
  - {target: 0x5C7F53, status: hypothesis, text: "- Eyes: `0x5C7F53 fldz` + `0x5C7F59 push 0xFB2`（min=0）、`0x5C7FBC add ebp,-1` + `0x5C7FCD push 0xFB3`（max=件数−1）。"}
  - {target: 0x870, status: hypothesis, text: "- **cmp 右辺の由来**: Style の `[+0x870]` 比較 `0x5C5200 cmp ebp,[edi+0x870]` の右辺は **`ebp=-1`（`0x5C51F0 or ebp,0xffffffff`）** という**件数由来でない定数**（負の sentinel）。件数との比較ではない（陰性対照 §A）。UI リスト件数と max は一致する（`user5 = 件数−1` をコードが書く）。"}
  - {target: 0x88C, status: hypothesis, text: "### 5. `[+0x88C]` = hair color index `[確定(命令)]`"}
  - {target: 0x88C, status: hypothesis, text: "- `[+0x88C]` は **hair color の index**。write は `0x5C8A56`（`FUN_005c7ba0`、`int(GetFloat(HairColor tile,user0))`）と `0x5CE240`（`FUN_005cdef0` tick、同）の 2 件（chargen 帯）。"}
  - {target: 0x5CE1C8, status: hypothesis, text: "- cmp 右辺は `0x5CE1C8 fild [edi+0x88C]` と `GetFloat(HairColor tile,0xFAE)` の比較（**動的なメニュー値**。定数ではない）。"}
  - {target: 0x5C89D1, status: hypothesis, text: "- slider 上限 = **15.0**（`tmp/re/v638_hair_eye_esm_counts_supplement.md` §3: `0x5C89D1 fld [0xa468fc]=15.0` → `push 0xFB3`）。色数 16（`iHairColor00..15`）。"}
  - {target: 0x878, status: hypothesis, text: "- `[+0x878]` は packed color 値（`0x5C5FA3` と `0x5C8A66` が write）。**index（`0x88C`）と値（`0x878`）は別フィールド**。"}
  - {target: 005c5c30, status: hypothesis, text: "- 合成（`FUN_005c5c30`、`0x5C5C30`〜`0x5C5EF5`、Red/Green/Blue スライダ → `[actor+0x1E8]`）:"}
  - {target: 0x14, status: hypothesis, text: "- Blue 値 `fld [esp+0x14]` ×255 → `0x5C5DAC mov ch,al`（bits 8–15）→ `0x5C5DDC shl ecx,8`（→ bits 16–23）"}
  - {target: 0x5C5DD2, status: hypothesis, text: "- Green 値 → `0x5C5DD2 mov dl,...; 0x5C5DD6 mov cl,dl`（bits 0–7）→ `shl ecx,8`（→ bits 8–15）"}
  - {target: 0x5C5E02, status: hypothesis, text: "- Red 値 → `0x5C5E02 movzx edx,al` → `0x5C5E09 or ecx,edx`（bits 0–7）"}
  - {target: 0x5C5ED4, status: hypothesis, text: "- `0x5C5ED4 mov [ebp+0x1E8],ecx`（packed = `R | G<<8 | B<<16` = **0x00BBGGRR**、Windows COLORREF 順）。"}
  - {target: 0x5C5F8C, status: hypothesis, text: "- `0x5C5F8C mov eax,[esi+eax*4+0x8F0]`（`[+0x8F0+idx*4]` = 色テーブル）→ `0x5C5FA3 mov [esi+0x878],eax`"}
  - {target: 0x5C5F93, status: hypothesis, text: "- R = `al`（`0x5C5F93 movzx ecx,al`）、G = `[esi+0x879]`（`0x5C603D`）、B = `[esi+0x87A]`（`0x5C60E5`）"}
  - {target: 0xB38FC0, status: hypothesis, text: "- **3 チャネルの行き先 = 3 つのスライダ tile**（`SetFloat(user0)`）: Red `0xB38FC0`（`0x5C5FA9`）、Green `0xB38FC8`（`0x5C6048`）、Blue `0xB38FD0`（`0x5C60F0`）。"}
  - {target: 0x23, status: hypothesis, text: "### 7. `[obj+4] == 0x23` は form type 35 = **NPC_**（HAIR ではない）`[確定(命令)]`"}
  - {target: 00519d20, status: hypothesis, text: "- `FUN_00519d20`（`0x519D20`）: `0x519D20 cmp byte [ecx+4],0x23` → 一致なら `movzx eax,[ecx+0x28]; and eax,1`、不一致なら `or eax,0xffffffff`（-1）。呼出元は `[0xB333C4]->vt[0x170]()` の戻り（actor。`[actor+0xE8]`=race）`[確定(命令)]`。"}
  - {target: 0x0a, status: hypothesis, text: "- **`[obj+4]` は form type バイト**。`mov byte [reg+4], imm` は `.text` 全体で 145 サイトあり、即値分布は **0x0a〜0x5c**（form type enum 全域）`[確定(命令)]`。例: `0x429B48 mov byte [esi+4],0x23`（vtable `0xA357C4` を同時にストアする form ctor）、`0x52734B` も同値。"}
  - {target: 0xA3BA80, status: hypothesis, text: "- **form type 名テーブル**（capstone で 8 B 文字列を読む）: `0xA3BA80`〜`0xA3BC78` が降順 enum。`0xA3BC78`=`GRUP`(=2)、`0xA3BC40`=`RACE`(=9)、`0xA3BC48`=`EYES`(=8)、`0xA3BC50`=`HAIR`(=7)、`0xA3BB70`=`NPC_`(**=35=0x23**)。→ **`0x23` = 35 = `NPC_`**。"}
  - {target: 0x23, status: hypothesis, text: "- → **`[obj+4]==0x23` は「obj は NPC_（TESNPC）form」の型ガード**。依頼の仮説「35=HAIR」は**否定**される（HAIR=7）。obj はプレイヤの NPC ベースで、`[obj+0x28]` bit0 = 性別フラグ、`[obj+0xE8]`=race、`[obj+0x1C8]`=hair、`[obj+0x1E8]`=hair color。"}
  - {target: 0x30, status: hypothesis, text: "- **EYES 側の値**: `[eyes+0x30]`（`FUN_0051ed80` が bit0 を読む）。型ガード `0x23` は HAIR/EYES ではなく **list 所有者（actor=NPC_）** に掛かる。EYES 自身の型判定は本経路に無い。"}
  - {target: 0x519D2E, status: hypothesis, text: "- **追補で訂正**: ガードの否定側は `-1` を返す（`0x519D2E or eax,0xffffffff`）。これは「obj が NPC_ でない」を表し、`FUN_0051ffd0` は `-1` を「不適格」として扱う（追補 E）。ガードの**両側とも `[+0x870]` を読み書きしない**（追補 D）。`obj` に来るのは Player actor（`0x5C4963`/`0x5C6EE3`/`0x5C8D44` 等、`[0xB333C4]→vt[0x170]()`）だけではなく、型 `0x23` を確認してから渡す NPC_ ベース／lookup 戻り（`0x4355D7`/`0x69059F` 等）も含む（追補 E）。"}
  - {target: 0xA3BC88, status: hypothesis, text: "- **追補で訂正（テーブル範囲）**: form type テーブルの起点は `0xA3BC88`（`NONE`=0）。`0xA3BA80` は idx 65=`ANIO`。上の「`0xA3BA80`〜`0xA3BC78`」という範囲表記は idx 2..65 のみを指す（全 66 行の dump は `v666_17_out.txt`、追補 A）。"}
  - {target: 0xA3BC88, status: hypothesis, text: "- **→ 追補（R4 追加解析）§1**: form type テーブルを全 dump（`0xA3BC88`=NONE 起点の降順、stride 8 B）。**EYES=8** / HAIR=7 / RACE=9 / NPC_=35 を確定。`0x23`=NPC_ は維持。"}
  - {target: 0x48, status: hypothesis, text: "### 8. `[node+0x48]` bit の意味と ESM 由来 `[確定(命令)]`／`[確定(ESM)]`"}
  - {target: 0051fe80, status: hypothesis, text: "| `FUN_0051fe80` | `mov al,[ecx+0x48]; and al,1` | **bit0(0x1) = usable**（これが立つ hair のみ数える） |"}
  - {target: 0051fe90, status: hypothesis, text: "| `FUN_0051fe90` | `movzx eax,[ecx+0x48]; shr eax,3; and al,1` | **bit3(0x8)**（`FUN_005c5f00` `0x5C61A3` と `FUN_005c5c30` `0x5C5E31` が参照） |"}
  - {target: 0051ffd0, status: hypothesis, text: "| `FUN_0051ffd0` | `test byte [esi+0x48],2`（`FUN_00519d20`==0 のとき）/ `test byte [esi+0x48],4`（==1 のとき） | **bit1(0x2) = not-male、bit2(0x4) = not-female**（立っていれば除外） |"}
  - {target: 0x48, status: hypothesis, text: "- **ESM 由来**: HAIR レコードの `DATA` サブレコード = **1 バイトのフラグ** `[ESM]`。`[node+0x48]` の各ビットがこの 1 バイトに対応する。"}
  - {target: 0x00, status: hypothesis, text: "- 実測フラグ分布（HAIR 57 件）: `{0x00:5, 0x01:15, 0x02:1, 0x03:12, 0x05:12, 0x08:1, 0x09:4, 0x0b:2, 0x0d:5}`。"}
  - {target: 0x1, status: hypothesis, text: "- bit0(0x1) 欠落 = 7 件（例 `KhajiitEarrings 0x0C4820` DATA=0x00、`DarkElfTopknot 0x0690BB` DATA=0x02、`dremoraHair 0x03832E` DATA=0x00）。"}
  - {target: 0x8, status: hypothesis, text: "- bit1/bit2 は男女除外（HAIR にのみ存在）。bit3(0x8) は 4 件（`KhajiitWisps 0x0C4821` 0x08、ほか 0x09/0x0b/0x0d）。"}
  - {target: 0051ffd0, status: hypothesis, text: "- **追補で追記**: `FUN_0051ffd0` は `0x519D20` の 3 値（0 / 1 / -1）を 2 段の `sub` で振り分ける（`0x520002`〜`0x52001F`）。`0x520007 sub eax,0` が 0 なら `0x520017 test [esi+0x48],2`、`0x52000C sub eax,1` が 1 なら `0x520011 test [esi+0x48],4`、`-1` は `0x52000F jne 0x52001F` で `bl=0` のまま返る。`0x519D20` の 0 側が男性（`[race+0x94]` = 男性既定 hair、§3）なので、bit1(0x2)=not-male / bit2(0x4)=not-female という §8 の対応と整合する（追補 D）。"}
  - {target: 0x48, status: hypothesis, text: "- **→ 追補（R4 追加解析）§2**: この `[+0x48]`（HAIR フラグ）は **別 form（HAIR レコード）のフィールド**。`0x519d20` が読む `[+0x28]` は **NPC_ のフラグ**（bit0=性別 / bit4）。両者を混同しない。"}
  - {target: 0x30, status: hypothesis, text: "### 9. `[node+0x30]&1` と eyeCount の性別絞り `[確定(命令)]`／`[確定(ESM)]`"}
  - {target: 0051ed80, status: hypothesis, text: "- `FUN_0051ed80`（`0x51ED80`）: `mov al,[ecx+0x30]; and al,1` → **`[+0x30]` bit0 のみ**。性別も race も見ない。"}
  - {target: 005c7ba0, status: hypothesis, text: "- `FUN_005c7ba0` の eyes カウントループ: `0x5C7E19 call 0x51ED80` → `0x5C7E26 add ebp,1`。**性別分岐は無い**。Eyes の min/max は `0x5C7F53`（min=0）/ `0x5C7FBC`（max=件数−1）。"}
  - {target: 0x00, status: hypothesis, text: "- ESM `EYES.DATA` も **1 バイト、値は 0x00 か 0x01 のみ**（13 件、`{0x00:6, 0x01:7}`）。**性別ビットは存在しない** `[ESM]`。"}
  - {target: 0x23, status: hypothesis, text: "- **追補で追記**: EYES 経路に `0x23` 型ガードは無い。`FUN_0051ed80` は 6 B（`0x51ED80`〜`0x51ED85`）で比較命令を持たず、`0x519D20` を呼ばない。呼出元は `0x5C3EA6`（`FUN_005c3e10`）/ `0x5C7CFF` / `0x5C7E19`（`FUN_005c7ba0`）の 3 箇所のみ。`.text` に `cmp byte ptr [reg+4], 0x8`（EYES 型比較）は 0 件（追補 G）。"}
  - {target: 0051ed80, status: hypothesis, text: "- **→ 追補（R4 追加解析）§2**: `FUN_0051ed80` は 3 命令（`[+0x30]&1`）で `cmp byte [reg+4],0x23` を**含まない**（同型ガード無し）ことを追認。callers_of(0x51ed80) は `0x519d20` を呼ばない。"}
  - {target: 0x5308E, status: hypothesis, text: "- RACE 実測（`probe_race_counts.py`、`[ESM]`）: 15 race。`HNAM`（=HAIR リスト）が **0 件の race は `Sheogorath 0x5308E` と `VampireRace 0x19`**。加えて `Dremora 0x38010` は `HNAM=3` だが **適格（usable+性別適格）=0**。よって「HAIR 0 件」は実データで起こる（いずれも非プレイアブル）。"}
  - {target: 0x5C82A5, status: hypothesis, text: "- **プレイアブル 10 race は male>0 かつ female>0**（例 Imperial male=12 female=13）。chargen の Race トグルは `0x5C82A5 test byte [ebp+0x70],1`（playable）で絞るので、既定ゲームでは Style の 0 件は選択され得ない `[確定(命令)]`。"}
  - {target: 005ca010, status: hypothesis, text: "- Style 行の生成は builder `FUN_005ca010`（`0x5CA640` で `sStyle=0xB38FB8` から toggle 生成）。**件数で生成を分岐する命令は無い**（無条件に生成）`[確定(命令)]`。"}
  - {target: 005c7ba0, status: hypothesis, text: "- 空リスト時: `FUN_005c7ba0` は `0x5C86E7`（Hair 要素の user6 ラベルを空文字 `[0xB38B80]`）へ分岐し、その後 `0x5C8751` で Style min/max を **0 / 件数−1 = 0 / -1** に設定する（`0x5C87A8`/`0x5C8826`）。**行を隠す分岐は無い**。"}
  - {target: 0xB33A98, status: hypothesis, text: "### 11. グローバル eyes リスト `[0xB33A98]+0x3C` `[部分確定]`"}
  - {target: 005c7ba0, status: hypothesis, text: "- `FUN_005c7ba0` は race の eyes リスト `race+0xA8` が空（`0x5C7BF5 je 0x5C7E3D`）のとき、**フォールバック**として `0x5C7E3D mov eax,[0xB33A98]; add eax,0x3C` のリストを辿る。"}
  - {target: 0x28, status: hypothesis, text: "- フォールバックは各要素の `[+0x28]` を文字列 `0xA549D8 = \"Characters\\\\Eyes\\\\EyeDefault.dds\"` と `stricmp`（`0x5C7E69 call 0x98262D`）し、**`EyeDefault` の要素**を採用する。見つからなければ `ebp=0`（`0x5C7E84 mov ebp,ebx`）。"}
  - {target: 0xB33A98, status: hypothesis, text: "- `0xB33A98` は `.text` 全体で 550 超の参照を持つグローバル（form/データハンドラ相当）。`[0xB33A98]+0x3C` の**構築元と寿命は本裁定では未追跡**（ハンドラ init 側）`[未確定]`。空/未検出時は eyes 件数 0（早期 skip `0x5C7E4B je 0x5C7EFC`）。"}
  - {target: 0x5C5B8E, status: hypothesis, text: "| Style 添字の範囲外処理（clamp / 生 / return） | **生添字**（clamp も return も無い）。範囲は UI の `<mod>` wrap（min=0, max=件数−1）が担保 | §4 `0x5C5B8E`/`0x5CE53C`、§4 min/max `0x5C87A8`/`0x5C8826` |"}
  - {target: 0x1C8, status: hypothesis, text: "| race 変更時の index（0 リセット / 保持+clamp）と順序 | **保持+clamp ではない**。`[actor+0x1C8] ← race->DNAM[gender]`（新 race の既定 hair）に再設定し、`[0x870]` をその適格 index に再導出。順序は race apply（`0x5CE2B4`）→ style apply（`0x5CE542`） | §2, §3 |"}
  - {target: 0x5CA640, status: hypothesis, text: "| HAIR 0 件時に Style 行を出すか隠すか | **出す**（無条件生成）。0 件時は min/max = 0/−1 の縮退 | §10 `0x5CA640`、`0x5C87A8`/`0x5C8826` |"}
  - {target: 0x30, status: hypothesis, text: "| eyeCount を性別で絞るか | **絞らない**（`[node+0x30]&1` のみ。ESM `EYES.DATA` に性別ビット無し） | §9 `0x51ED80`、`0x5C7E19` |"}
  - {target: 0x870, status: hypothesis, text: "- **A. `[+0x870]` の cmp で件数由来でない定数との比較**: `0x5C5200 cmp ebp,[edi+0x870]`（および `0x5C522E`）。`ebp` は `0x5C51F0 or ebp,0xffffffff` = **-1**。件数（Hair 数）ではなく負の sentinel との比較 `[確定(命令)]`。"}
  - {target: 005c5c30, status: hypothesis, text: "- **B. シフト量 0 と 16 の両方**: 合成 `FUN_005c5c30` で **Red は `or`（shift 0、`0x5C5E09`）**、**Blue は `mov ch,al`（bits 8–15）→ `shl ecx,8`（bits 16–23、`0x5C5DDC`）**。分解 `FUN_005c5f00` でも byte offset 0（R=`al`）/ 1（G=`[+0x879]`）/ 2（B=`[+0x87A]`）が出る。片方だけではないので `0x00RRGGBB` の可能性は残らない `[確定(命令)]`。ESM 側でも v638 §3-3 の色名整合（BBGGRR）と一致。"}
  - {target: 0x23, status: hypothesis, text: "- **C. `#`(0x23) 比較が出ない近傍関数 + EYES 側の反転**: `FUN_0051ed80`（`0x51ED80`、eyes 述語）は `[node+0x30]&1` のみで `cmp byte [reg+4],0x23` を**含まない**（`0x519D20` を呼ばない）。対して hair 経路 `FUN_0051ffd0` は `0x519D20` を呼び bit1/bit2 で性別分岐する。**EYES 側では性別分岐が存在せず、分岐が反転しない**（＝性別で絞らない）`[確定(命令)]`。"}
  - {target: 0x23, status: hypothesis, text: "- **追補で訂正（C）**: 「EYES 側で分岐が反転する」は `0x23` を HAIR/EYES の型分類器とみなした表現で、その前提は §7 で否定済み。実測では `0x23` は所有者（NPC_）の型ガードで、HAIR 経路だけが `FUN_0051ffd0` 経由で `0x519D20` を使う。EYES 経路は `0x519D20` を一度も呼ばず、`FUN_0051ed80` の `[+0x30]&1` のみ。よって「反転」ではなく「**EYES 側には対応する型ガードが存在しない**」（追補 G）。"}
  - {target: 0x23, status: hypothesis, text: "- **→ 追補（R4 追加解析）§3**: この対比は `0x23` を HAIR/EYES 分類器とみなしていた点で不正確（`0x23`=NPC_、`0x519d20` は NPC_ の性別ゲッタ）。書き換え版は追補 §3。"}
  - {target: 0x0690BB, status: hypothesis, text: "- **D. usable ビットを立てない HAIR の実データ例**: `DarkElfTopknot`（`0x0690BB`）`DATA=0x02`。bit0(usable)=0 のため `FUN_0051fe80` で除外される（bit1=not-male は立っているが usable で先に落ちる）。`KhajiitEarrings`（`0x0C4820`）は `DATA=0x00`（全ビット 0）`[ESM]`。※ 依頼の「fixture の 0x43 相当」: ESM HAIR の `DATA` に `0x43` は存在しない（分布の最大ビットは 0x8）。仮に `0x43`（bit0 立、bit1 立、bit6 未使用）を渡した場合、コードは bit0=usable・bit1=not-male のみ見るので「male 除外の usable hair」として扱われる。"}
  - {target: 0x03B379, status: hypothesis, text: "- **E. EYES 側の 0 件を HAIR と混同しない**: 同一スクリプト（`v666_12.py`）で HAIR と EYES を別々に集計。HAIR 57 件（bit0 欠落 7 件）/ EYES 13 件（bit0 欠落 6 件、例 `eyeVampire 0x03B379` DATA=0x00）。race 別では `Sheogorath`/`VampireRace` が **HNAM=0 かつ ENAM=0**、`Dremora` は **HNAM=3（適格0）/ ENAM=1（適格0）**。HAIR の 0 と EYES の 0 は別カウントである `[ESM]`。"}
  - {target: 0x000019, status: hypothesis, text: "- **追補で訂正（E）**: 旧文の「`Sheogorath`/`VampireRace` が HNAM=0 かつ ENAM=0」は ENAM 生値が誤り。実測（`v666_18.py`）は `VampireRace 0x000019` が `ENAM=1`（`EYES.DATA` bit0 欠落で usable 0）、`Sheogorath 0x05308E` のみ `ENAM=0`。EYES usable 0 はさらに `DarkSeducer 0x01208E` / `GoldenSaint 0x01208F` / `Dremora 0x038010`（各 ENAM=1）を含む。HAIR は `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3、usable 0）/ `Sheogorath 0x05308E`（HNAM=0）で 0。0 件カウントは 0x23 ではなく ESM 署名（`probe_race_counts.py:94`/`:97`、`v666_12.py:58`）で行っていた（追補 B/C）。"}
  - {target: 0x23, status: hypothesis, text: "- **→ 追補（R4 追加解析）§3**: 分類は ESM 署名（`probe_race_counts.py:94` の `rtype in (b\"HAIR\", b\"EYES\")`）で、`0x23` は関与しない。書き換え版 E は追補 §3。"}
  - {target: 0x48, status: hypothesis, text: "- **U-1**: `[node+0x48]` bit3(0x8) の意味。`FUN_0051fe90` が返し、`FUN_005c5f00`（`0x5C61A3`）と `FUN_005c5c30`（`0x5C5E31`）が Hair Color トグルのラベル分岐に使う（bit3 立 → ラベルを空 `0xA2F7EC`、下 → 色名）。語義は未確定 `[部分確定]`。"}
  - {target: 0x94, status: hypothesis, text: "- **U-2**: `race+0x94/0x98`（RACE `DNAM` の formID 対）が実行時に form ポインタへ解決される手順。命令上は生 8 B ストア（`0x52DA40`）で、比較（`0x5C85BC`）が form ポインタ同士で成立するには fixup が要る。fixup 本体は未追跡 `[部分確定]`。"}
  - {target: 005c5f00, status: hypothesis, text: "- **U-3**: packed hair color を「頂点色/マテリアル/シェーダ定数」へ分解する描画系コード。本経路（`FUN_005c5f00`/`FUN_005c5c30`）の 3 行き先は **UI スライダ 3 個**であり、描画ターゲットではない。`[actor+0x1E8]` の描画側消費（`FUN_0052cd50` `0x52CDAD` が外見構造体へコピーする等）は確認したが、3 分解は未確認 `[未確定]`。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **U-4**: グローバル `[0xB33A98]+0x3C` リストの構築元・寿命。フォールバックで `[+0x28] == \"Characters\\Eyes\\EyeDefault.dds\"` の要素を探すことまで確認 `[部分確定]`。"}
  - {target: 005c50a0, status: hypothesis, text: "- **U-5**: `FUN_005c50a0`（Style 前提）と `FUN_005c3e10`（Eyes 前提）の全条件。`[+0x870]` の範囲検査が無いことは確認済みだが、前提条件（`0x519D20` ガード等）の網羅は本裁定の範囲外 `[未確定]`。"}
  - {target: 0x30, status: hypothesis, text: "| eyeCount を性別で絞るか | 絞らない（`[node+0x30]&1` のみ、ESM EYES.DATA に性別ビット無し） | [確定(命令)] |"}
  - {target: 0x23, status: hypothesis, text: "| HAIR/EYES の分類器（追補で追加） | `0x23` ではない。ESM 署名 `HAIR`/`EYES`（＝EXE 型値 7/8） | [確定(命令)]／[確定(ESM)] |"}
  - {target: 0x870, status: hypothesis, text: "| ガード両側の `[+0x870]`（追補で追加） | どちらも `[+0x870]` を触らない。書き込みは同一 chargen オブジェクト | [確定(命令)] |"}
  - {target: 0x23, status: hypothesis, text: "- **→ 追補（R4 追加解析）**: `0x23`=NPC_ の確定と ESM 署名分類の再確認により、判定表の各行は維持。HAIR 0 件の根拠は ESM 署名＋`HNAM` 解決であり `0x23` は関与しない。"}
  - {target: 0x870, status: hypothesis, text: "- **Style トグル（214）**: 範囲 = `[0, 適格Hair件数−1]`、wrap 動作（`<mod>`）。index の実体は actor 側 `[+0x870]` 相当のフィールド 1 個。"}
  - {target: 00519d20, status: hypothesis, text: "- **Style の件数** = 対象 race の `HNAM` のうち `HAIR.DATA` bit0(usable)=1 かつ `FUN_00519d20` 相当の性別で `bit1/bit2` 除外に当たらないもの。プレイヤ性別は NPC_ の `[+0x28]` bit0。"}
  - {target: 0x00BB, status: hypothesis, text: "- **Hair Color**: index `[0,15]`、値は `iHairColor00..15`（EXE 既定、0x00BBGGRR）。色テーブルは `[+0x8F0+idx*4]`。"}
  - {target: 0x48, status: hypothesis, text: "- **`[node+0x48]` bit3(0x8) の意味**（`FUN_0051fe90`、Hair Color ラベル分岐に使用）→ U-1。"}
  - {target: 0x94, status: hypothesis, text: "- **`[race+0x94/0x98]`（DNAM）の実行時解決の実装**（formID→form ポインタの fixup 手順）→ U-2。"}
  - {target: 0xB33A98, status: hypothesis, text: "- **`[0xB33A98]+0x3C`（グローバル eyes/テクスチャ リスト）の構築元** → U-4。"}
  - {target: 005cdef0, status: hypothesis, text: "- 関数: `FUN_005cdef0`（tick 同期）, `FUN_005c5b00`（Style apply）, `FUN_005c9980`（Eyes apply）, `FUN_005c5f00`（HairColor apply）, `FUN_005c5c30`（HairColor 合成）, `FUN_005c50a0`/`FUN_005c3e10`（前提）, `FUN_005c7ba0`（リスト再構築）, `FUN_005c4920`/`FUN_005c9770`（gender 変更）, `FUN_005cda30`/`FUN_005c6ea0`（race 変更）, `FUN_00519d20`/`FUN_0051fe80`/`FUN_0051fe90`/`FUN_0051ffd0`/`FUN_0051ed80`（述語）, `FUN_0052b490`/`FUN_0052d800`（RACE DNAM）, `FUN_00429b20`（type 0x23 ctor）。"}
  - {target: 0xA3BA80, status: hypothesis, text: "- データ: `0xA3BA80..0xA3BC78`（form type 名）, `0xB333C4`（player 取得）, `0xB33A98`（グローバル）, `0xA549D8`（\"Characters\\\\Eyes\\\\EyeDefault.dds\"）, `0xB39330`/`0xB38FB8`/`0xB38F88`/`0xB38F90`/`0xB38F70`（tile 名 GameSetting）。"}
  - {target: 0x23, status: hypothesis, text: "- 目的: `0x23` が HAIR 分類器でない（§7）ことを前提に、(1) 0 件カウントが HAIR/EYES をどう分類したか、(2) `0x23` ガードの意味、(3) EYES 側に同型ガードがあるか、を実測で確定する。"}
  - {target: 0x4DB6B0, status: hypothesis, text: "- probe: `D:\\re\\v666_18.py`（ESM 署名→型 index・再集計）, `v666_19.py`（ガード本体・47 呼出元・EYES）, `v666_20.py`（`0x4DB6B0`/`0x9832E6`/兄弟ガード）, `v666_21.py`（`[+0x870]` 再導出領域）。出力 `v666_18_out.txt`〜`v666_21_out.txt`。すべて **EXIT=0**。"}
  - {target: 0xA3BC88, status: hypothesis, text: "`0xA3BC88 - idx*8` を 8 B 文字列で読む `[確定(命令)]`。"}
  - {target: 0x00A3BC50, status: hypothesis, text: "| 7 | `HAIR` | `0x00A3BC50` | `b'HAIR'` |"}
  - {target: 0x00A3BC48, status: hypothesis, text: "| 8 | `EYES` | `0x00A3BC48` | `b'EYES'` |"}
  - {target: 0x00A3BC40, status: hypothesis, text: "| 9 | `RACE` | `0x00A3BC40` | `b'RACE'` |"}
  - {target: 0x00A3BB70, status: hypothesis, text: "| 35 | `NPC_` | `0x00A3BB70` | `b'NPC_'` |"}
  - {target: 0x07, status: hypothesis, text: "- `mov byte [reg+4], imm` の直接ストアは `imm=0x07` が **0 件**、`imm=0x08` が **0 件**、`imm=0x23` が **2 件**（`0x429B48`/`0x52734B`、`v666_18` §2）`[確定(命令)]`。HAIR/EYES の型バイトは即値ストアではなくローダ経由で書かれる。型名テーブルが正準。"}
  - {target: 0x23, status: hypothesis, text: "旧 probe は **ESM レコード署名**で判定しており、`0x23` も型値 7/8 も使っていない `[確定(ESM)]`。"}
  - {target: 0x23, status: hypothesis, text: "- 両スクリプトにリテラル `0x23`・`== 7`・`form_type` は存在しない（`v666_18.py` が assert）。"}
  - {target: 0x23, status: hypothesis, text: "- 署名 → EXE 型 index の対応は `HAIR→7` / `EYES→8` で一致（`v666_18.py` が assert）。したがって「署名で数えた 57/13」と「型 index 7/8 で数えた 57/13」は同値（`v666_18` §4/§5）。**0 件カウントは `0x23` に依存していない。**"}
  - {target: 0x000907, status: hypothesis, text: "| Imperial `0x000907` | 18 | 12 | 13 |"}
  - {target: 0x000D43, status: hypothesis, text: "| Redguard `0x000D43` | 20 | 15 | 16 |"}
  - {target: 0x01208E, status: hypothesis, text: "| DarkSeducer `0x01208E` | 15 | 9 | 13 |"}
  - {target: 0x01208F, status: hypothesis, text: "| GoldenSaint `0x01208F` | 14 | 8 | 13 |"}
  - {target: 0x0191C0, status: hypothesis, text: "| Orc `0x0191C0` | 10 | 6 | 6 |"}
  - {target: 0x0191C1, status: hypothesis, text: "| DarkElf `0x0191C1` | 22 | 18 | 13 |"}
  - {target: 0x019204, status: hypothesis, text: "| HighElf `0x019204` | 22 | 18 | 13 |"}
  - {target: 0x0223C7, status: hypothesis, text: "| Khajiit `0x0223C7` | 9 | 5 | 4 |"}
  - {target: 0x0223C8, status: hypothesis, text: "| WoodElf `0x0223C8` | 22 | 18 | 13 |"}
  - {target: 0x0224FC, status: hypothesis, text: "| Breton `0x0224FC` | 18 | 12 | 13 |"}
  - {target: 0x0224FD, status: hypothesis, text: "| Nord `0x0224FD` | 18 | 13 | 14 |"}
  - {target: 0x023FE9, status: hypothesis, text: "| Argonian `0x023FE9` | 6 | 4 | 4 |"}
  - {target: 0x038010, status: hypothesis, text: "| Dremora `0x038010` | 3 | 0 | 0 |"}
  - {target: 0x05308E, status: hypothesis, text: "| Sheogorath `0x05308E` | 0 | 0 | 0 |"}
  - {target: 0x000019, status: hypothesis, text: "| VampireRace `0x000019` | 0 | 0 | 0 |"}
  - {target: 0x000907, status: hypothesis, text: "| Imperial `0x000907` | 3 | 3 |"}
  - {target: 0x000D43, status: hypothesis, text: "| Redguard `0x000D43` | 3 | 3 |"}
  - {target: 0x0191C0, status: hypothesis, text: "| Orc `0x0191C0` | 1 | 1 |"}
  - {target: 0x0191C1, status: hypothesis, text: "| DarkElf `0x0191C1` | 2 | 1 |"}
  - {target: 0x019204, status: hypothesis, text: "| HighElf `0x019204` | 3 | 3 |"}
  - {target: 0x0223C7, status: hypothesis, text: "| Khajiit `0x0223C7` | 1 | 1 |"}
  - {target: 0x0223C8, status: hypothesis, text: "| WoodElf `0x0223C8` | 4 | 3 |"}
  - {target: 0x0224FC, status: hypothesis, text: "| Breton `0x0224FC` | 4 | 3 |"}
  - {target: 0x0224FD, status: hypothesis, text: "| Nord `0x0224FD` | 4 | 3 |"}
  - {target: 0x023FE9, status: hypothesis, text: "| Argonian `0x023FE9` | 1 | 1 |"}
  - {target: 0x01208E, status: hypothesis, text: "| DarkSeducer `0x01208E` | 1 | 0 |"}
  - {target: 0x01208F, status: hypothesis, text: "| GoldenSaint `0x01208F` | 1 | 0 |"}
  - {target: 0x038010, status: hypothesis, text: "| Dremora `0x038010` | 1 | 0 |"}
  - {target: 0x000019, status: hypothesis, text: "| VampireRace `0x000019` | 1 | 0 |"}
  - {target: 0x05308E, status: hypothesis, text: "| Sheogorath `0x05308E` | 0 | 0 |"}
  - {target: 0x000019, status: hypothesis, text: "- **HAIR が 0 件になる race**: `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3 だが全件 usable=0）/ `Sheogorath 0x05308E`（HNAM=0）。"}
  - {target: 0x000019, status: hypothesis, text: "- **EYES の usable が 0 になる race**: `VampireRace 0x000019`（ENAM=1, DATA bit0=0）/ `DarkSeducer 0x01208E`（1, 0）/ `GoldenSaint 0x01208F`（1, 0）/ `Dremora 0x038010`（1, 0）/ `Sheogorath 0x05308E`（0）。"}
  - {target: 00519d20, status: hypothesis, text: "00519d20  80 79 04 23        cmp   byte ptr [ecx + 4], 0x23"}
  - {target: 00519d24, status: hypothesis, text: "00519d24  75 08              jne   0x519d2e"}
  - {target: 00519d26, status: hypothesis, text: "00519d26  0f b6 41 28        movzx eax, byte ptr [ecx + 0x28]"}
  - {target: 00519d2a, status: hypothesis, text: "00519d2a  83 e0 01           and   eax, 1"}
  - {target: 00519d2d, status: hypothesis, text: "00519d2d  c3                 ret"}
  - {target: 00519d2e, status: hypothesis, text: "00519d2e  83 c8 ff           or    eax, 0xffffffff"}
  - {target: 00519d31, status: hypothesis, text: "00519d31  c3                 ret"}
  - {target: 0x23, status: hypothesis, text: "- 側 A（`[ecx+4]==0x23`）= `[ecx+0x28]&1`（NPC_ の性別ビット）。側 B（`!=0x23`）= `-1`。"}
  - {target: 0x870, status: hypothesis, text: "- **両側とも `[+0x870]` を触らない**。関数全体の `op_str` は `byte ptr [ecx + 4], 0x23` / `byte ptr [ecx + 0x28]` / `0xffffffff` のみ（`v666_19` §1 が assert）。"}
  - {target: 0x870, status: hypothesis, text: "- `.text` の `[reg+0x870]` は 16 件で、内訳は chargen 帯 12 件（`0x5C4BC2`〜`0x5CE53C`）＋ `0x769C61`/`0x7DB84D`/`0x7E7001`/`0x808B06`。後半 3 件は `[esp+0x870]`（スタック）で、actor フィールドではない。**ガード内（`0x519D20..0x519D31`）には 1 件も無い**（`v666_19` §2）。"}
  - {target: 0xB333C4, status: hypothesis, text: "- **Player actor 経路**: `[0xB333C4]` → `vt[0x170]()` の戻りをそのまま `ecx` に置く。"}
  - {target: 0x5C4963, status: hypothesis, text: "- `0x5C4963` / `0x5C497C`（`FUN_005c4920`、`0x5C4949 mov ecx,[0xB333C4]` → `0x5C4957 call edx` → `0x5C4961 mov ecx,ebp`）"}
  - {target: 0x5C6EE3, status: hypothesis, text: "- `0x5C6EE3` / `0x5C6EFC`（`FUN_005c6ea0`、`0x5C6EC9` から同経路）"}
  - {target: 0x5C8D44, status: hypothesis, text: "- `0x5C8D44` / `0x5C8D57` / `0x5C90B1`（`FUN_005c7ba0`。`[esp+0x18]` は `0x5C7BDF mov [esp+0x18],eax` で同経路の戻りを保存）"}
  - {target: 0x23, status: hypothesis, text: "- **NPC_ ベース経路**: 型 `0x23` を確認してから（または lookup 戻りをそのまま）`ecx` に置く。"}
  - {target: 0x4355D7, status: hypothesis, text: "- `0x4355D7`: `0x4355C6 call 0x4DB6B0` → `0x4355CF cmp byte [eax+4],0x23` → `0x4355D5 mov ecx,eax`"}
  - {target: 0x46942B, status: hypothesis, text: "- `0x46942B` / `0x46948D` / `0x4694E4`: 同型（`0x4DB6B0` → `[eax+4]==0x23`）"}
  - {target: 0x69059F, status: hypothesis, text: "- `0x69059F` / `0x690940` / `0x690E09` / `0x69124B` / `0x691672`: `call 0x9832E6`（マップ風 lookup）の戻り"}
  - {target: 0x48521A, status: hypothesis, text: "- `0x48521A`: `0x48520C call 0x9832E6` の戻り"}
  - {target: 0x23, status: hypothesis, text: "- **二重ガード**: 呼出元が `[eax+4]==0x23` を確認した後に `0x519D20` が同じ `[ecx+4]` を再確認する箇所がある（`0x4355CF` と `0x519D20`、`0x490204` 群と `0x519D20` 等）。ガードの否定側（`-1`）は「呼出元が型チェックを省いた lookup 戻り」用に残っている、と読める（意味の断定は U-6/U-7）。"}
  - {target: 0x4DB6B0, status: hypothesis, text: "- 補助関数: `0x4DB6B0` は内部で `vt[0x170]` の戻りの型を `0x20`/`0x18`/`0x12` と比較して戻りを決める（`0x4DB714`/`0x4DB726`/`0x4DB738`）。`0x9832E6` は `[ebp+8]`/`[ebp+0xc]` をキーに form を返す lookup（`0x9832F2`〜`0x98334B`）。"}
  - {target: 0x870, status: hypothesis, text: "### F. `[+0x870]` の書き込みとガードの関係（`FUN_005c7ba0`）`[確定(命令)]`"}
  - {target: 0x5C7BCD, status: hypothesis, text: "`esi` = chargen オブジェクト（`0x5C7BCD mov esi,ecx`）。`[esp+0x18]` = Player actor（E 節）。`ebp` = race の hair リストのノード。"}
  - {target: 0x51fe80, status: hypothesis, text: "5c84cc  call 0x51fe80            ; usable?"}
  - {target: 0x5c85b8, status: hypothesis, text: "5c84d3  je   0x5c85b8"}
  - {target: 0x18, status: hypothesis, text: "5c84d9  mov  ecx, [esp+0x18]     ; actor"}
  - {target: 0x51ffd0, status: hypothesis, text: "5c84e0  call 0x51ffd0            ; 0x519d20 経由の性別判定"}
  - {target: 0x5c85b8, status: hypothesis, text: "5c84e7  je   0x5c85b8"}
  - {target: 0x870, status: hypothesis, text: "5c85ad  mov  [esi+0x870], ebx    ; actor->[0x1c8]==0 のとき 0"}
  - {target: 0x14, status: hypothesis, text: "5c86a8  mov  edx, [esp+0x14]     ; 適格カウンタ"}
  - {target: 0x870, status: hypothesis, text: "5c86ac  mov  [esi+0x870], edx    ; actor->[0x1c8]==ebp のとき index"}
  - {target: 0x51ffd0, status: hypothesis, text: "5c86c4  call 0x51ffd0            ; 適格なら"}
  - {target: 0x5c86d2, status: hypothesis, text: "5c86cb  je   0x5c86d2"}
  - {target: 0x14, status: hypothesis, text: "5c86cd  add  dword [esp+0x14], 1 ; カウンタ +1"}
  - {target: 0x870, status: hypothesis, text: "- ガードは「カウンタを進めるか／最初の適格エントリか」に効くだけで、**書き込み先は常に同一オブジェクト `esi` の `[+0x870]`**。actor 側と record 側で別フィールドを見る分岐は無い。"}
  - {target: 0051ffd0, status: hypothesis, text: "- 非 NPC_（`-1`）では `FUN_0051ffd0` が 0 を返す（`0x52000F jne 0x52001f` → `bl=0`）。この場合カウンタは進まず、`0x5C86AC` の一致書き込みも起きない。"}
  - {target: 0x5C86E7, status: hypothesis, text: "- 空リスト時は `0x5C86E7`（user6 ラベル空文字）→ `0x5C8751` 以降で min/max を 0/−1 にする（§10 の再確認）。"}
  - {target: 0051ed80, status: hypothesis, text: "0051ed80  8a 41 30   mov al, byte ptr [ecx + 0x30]"}
  - {target: 0051ed83, status: hypothesis, text: "0051ed83  24 01      and al, 1"}
  - {target: 0051ed85, status: hypothesis, text: "0051ed85  c3         ret"}
  - {target: 0x51ED80, status: hypothesis, text: "- `callers_of(0x51ED80)` = `0x5C3EA6`（`FUN_005c3e10`）/ `0x5C7CFF` / `0x5C7E19`（`FUN_005c7ba0`）の 3 件のみ。いずれも `[+0x30]&1` をテストするだけで、`0x519D20` を呼ばない。"}
  - {target: 0x7, status: hypothesis, text: "- `.text` に `cmp byte ptr [reg+4], 0x7` は **0 件**、`0x8` も **0 件**。`0x23` は **61 件**あるが、EYES 述語・EYES カウントループには 1 件も無い（`v666_19` §5d）。"}
  - {target: 0xA8, status: hypothesis, text: "- → EYES 側のガードは「同じ比較値でも、違う値でもなく、**存在しない**」。EYES は `race+0xA8` の要素を `[+0x30]&1` で数えるだけ。"}
  - {target: 0x23, status: hypothesis, text: "| HAIR/EYES の分類器 | `0x23` ではない。ESM 署名 `HAIR`/`EYES`（＝EXE 型値 7/8） | [確定(命令)]／[確定(ESM)] |"}
  - {target: 0x23, status: hypothesis, text: "| `0x23` ガードの意味 | 「obj が NPC_ 型か」。NPC_ なら性別ビット（0/1）、非 NPC_ なら -1 | [確定(命令)] |"}
  - {target: 0x870, status: hypothesis, text: "| ガード両側の `[+0x870]` | どちらも触らない。書き込みは常に同一 chargen オブジェクト | [確定(命令)] |"}
  - {target: 0x000019, status: hypothesis, text: "- **E（書き換え後）**: HAIR 0 と EYES 0 は別カウント。HAIR 0 は `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3, usable 0）/ `Sheogorath 0x05308E`（HNAM=0）。EYES usable 0 は `VampireRace 0x000019`（ENAM=1）/ `DarkSeducer 0x01208E`（1）/ `GoldenSaint 0x01208F`（1）/ `Dremora 0x038010`（1）/ `Sheogorath 0x05308E`（0）。旧文の「VampireRace は ENAM=0」は誤り（ENAM=1、usable 0）。"}
  - {target: 0x23, status: hypothesis, text: "- **0x23 を分類器にした場合の反証**: 型 index 35（`0x23`）で ESM を絞ると **HAIR 0 件 / NPC_ 2482 件**。型 index 7 で絞ると HAIR 57 件（`v666_18` §6 が assert）。旧 E の「EYES 側で分岐が反転」は、`0x23` が所有者（NPC_）の型ガードである以上成立しない。反証後は「EYES 経路は `0x519D20` を呼ばない（同型ガードが無い）」に置き換えた（G 節）。"}
  - {target: 0x4DB6B0, status: hypothesis, text: "- **U-6**: `0x4DB6B0` の正確な役割。内部で `vt[0x170]` の戻りを型 `0x20`/`0x18`/`0x12` と比較する所まで確認。reference→base form の解決か、別の処理かは名称未確定 `[部分確定]`。"}
  - {target: 0x9832E6, status: hypothesis, text: "- **U-7**: `0x9832E6` のキー（`[ebp+8]`/`[ebp+0xc]`）と戻り form の型。呼出元で `0x23` を確認する箇所（`0x4355CF` 等）と確認しない箇所（`0x69059F` 等）が混在する理由は未確定 `[部分確定]`。"}
  - {target: 0x28, status: hypothesis, text: "- **U-10**: `[+0x28]` bit4 の意味。`0x519D40` が `([ecx+0x28]>>4)&1` を返すゲッタ、`0x519D60` が `add ecx,0x24` 後の `[ecx+4]`（元 `[+0x28]`）bit4 を `or 0x10` / `and 0xffffffef` で set/clear するセッタ。用途は未確定 `[部分確定]`（並行ドラフト V-1 を統合）。"}
  - {target: 0x870, status: hypothesis, text: "| `v666_19.py` | `v666_19_out.txt` | ガード全命令 / `[+0x870]` 16 件 / 47 呼出元 / EYES 述語と 61 件の `0x23` |"}
  - {target: 0x4DB6B0, status: hypothesis, text: "| `v666_20.py` | `v666_20_out.txt` | `0x4DB6B0` / `0x9832E6` / 兄弟ガード `0x519D40`・`0x519D60` |"}
  - {target: 005c7ba0, status: hypothesis, text: "| `v666_21.py` | `v666_21_out.txt` | `FUN_005c7ba0` の `[+0x870]` 再導出領域 |"}
  - {target: 0xA3BC88, status: hypothesis, text: "**EYES の form type 値 = 8**。form type 名テーブルは `0xA3BC88` を `NONE=0` 起点に **降順**（address が 8 B 減るごとに index +1）で並ぶ。全 66 index（0..65）を dump（`v666_17.py`、EXIT=0）`[capstone]`:"}
  - {target: 0xA3BA80, status: hypothesis, text: "- **訂正**: §7 の「`0xA3BA80..0xA3BC78` が降順 enum」は範囲の起点が誤り。起点は `0xA3BC88`（NONE）、`0xA3BA80` は idx 65 = ANIO。EYES=8 の値自体は不変。"}
  - {target: 0x23, status: hypothesis, text: "- → **exe の型値 7/8 では判定していない。`0x23` も使っていない。** 分類は ESM 署名。したがって「`0x23` が分類器でない」ことは 0 件カウントに影響しない。"}
  - {target: 0x000019, status: hypothesis, text: "| 0x000019 | VampireRace | 0 | 0 | 0 | 0 | 1 | 1 | 0 |"}
  - {target: 0x038010, status: hypothesis, text: "| 0x038010 | Dremora | 3 | 3 | 0 | 0 | 1 | 1 | 0 |"}
  - {target: 0x05308E, status: hypothesis, text: "| 0x05308E | Sheogorath | 0 | 0 | 0 | 0 | 0 | 0 | 0 |"}
  - {target: 0x023FE9, status: hypothesis, text: "| 0x023FE9 | Argonian | 6 | 6 | 4 | 4 | 1 | 1 | 1 |"}
  - {target: 0x0223C7, status: hypothesis, text: "| 0x0223C7 | Khajiit | 9 | 9 | 5 | 4 | 1 | 1 | 1 |"}
  - {target: 0x0191C0, status: hypothesis, text: "| 0x0191C0 | Orc | 10 | 10 | 6 | 6 | 1 | 1 | 1 |"}
  - {target: 0x01208F, status: hypothesis, text: "| 0x01208F | GoldenSaint | 14 | 14 | 8 | 13 | 1 | 1 | 0 |"}
  - {target: 0x01208E, status: hypothesis, text: "| 0x01208E | DarkSeducer | 15 | 15 | 9 | 13 | 1 | 1 | 0 |"}
  - {target: 0x000907, status: hypothesis, text: "| 0x000907 | Imperial | 18 | 18 | 12 | 13 | 3 | 3 | 3 |"}
  - {target: 0x0224FC, status: hypothesis, text: "| 0x0224FC | Breton | 18 | 18 | 12 | 13 | 4 | 4 | 3 |"}
  - {target: 0x0224FD, status: hypothesis, text: "| 0x0224FD | Nord | 18 | 18 | 13 | 14 | 4 | 4 | 3 |"}
  - {target: 0x000D43, status: hypothesis, text: "| 0x000D43 | Redguard | 20 | 20 | 15 | 16 | 3 | 3 | 3 |"}
  - {target: 0x0191C1, status: hypothesis, text: "| 0x0191C1 | DarkElf | 22 | 22 | 18 | 13 | 2 | 2 | 1 |"}
  - {target: 0x019204, status: hypothesis, text: "| 0x019204 | HighElf | 22 | 22 | 18 | 13 | 3 | 3 | 3 |"}
  - {target: 0x0223C8, status: hypothesis, text: "| 0x0223C8 | WoodElf | 22 | 22 | 18 | 13 | 4 | 4 | 3 |"}
  - {target: 0x05308E, status: hypothesis, text: "- `Sheogorath 0x05308E`: HNAM=0（ENAM=0、eyes=0）。"}
  - {target: 0x000019, status: hypothesis, text: "- `VampireRace 0x000019`: HNAM=0（ENAM=1、eyes=0）。"}
  - {target: 0x038010, status: hypothesis, text: "- `Dremora 0x038010`: HNAM=3 だが適格 male=0 / female=0（ENAM=1、eyes=0）。"}
  - {target: 00519d20, status: hypothesis, text: "`FUN_00519d20`（`0x519D20`）完全形（`v666_17.py`）`[capstone]`:"}
  - {target: 0x519d20, status: hypothesis, text: "0x519d20  cmp byte ptr [ecx + 4], 0x23"}
  - {target: 0x519d24, status: hypothesis, text: "0x519d24  jne 0x519d2e"}
  - {target: 0x519d26, status: hypothesis, text: "0x519d26  movzx eax, byte ptr [ecx + 0x28]"}
  - {target: 0x519d2a, status: hypothesis, text: "0x519d2a  and eax, 1"}
  - {target: 0x519d2d, status: hypothesis, text: "0x519d2d  ret"}
  - {target: 0x519d2e, status: hypothesis, text: "0x519d2e  or eax, 0xffffffff"}
  - {target: 0x519d31, status: hypothesis, text: "0x519d31  ret"}
  - {target: 0x23, status: hypothesis, text: "→ **NPC_（`[+4]==0x23`）なら `[+0x28]` bit0（性別）を返し、非 NPC_ なら -1 を返す性別ゲッタ**。HAIR/EYES の分類器ではない。`[+0x870]` は読み書きしない。"}
  - {target: 0x519D20, status: hypothesis, text: "同アドレス帯の関連関数（`0x519D20` から 0x20 間隔で 3 つ並ぶ）:"}
  - {target: 0x519D40, status: hypothesis, text: "- `0x519D40`: `cmp [ecx+4],0x23` → NPC_ なら `([ecx+0x28]>>4)&1`、else 0。**bit4 のゲッタ**。"}
  - {target: 0x519D60, status: hypothesis, text: "- `0x519D60`: `cmp [ecx+4],0x23` → NPC_ なら `add ecx,0x24`（→ `[+0x28]`）の bit4 を `or 0x10` / `and ~0x10` で set/clear し vt[0x50] を呼ぶ**セッタ**。"}
  - {target: 0x28, status: hypothesis, text: "- → **`[+0x28]` = NPC_ のフラグバイト**（bit0 = 性別、bit4 = フラグ）。HAIR の `[+0x48]`（bit0 usable / bit1 not-male / bit2 not-female）とは**別 form の別フィールド**。"}
  - {target: 0x870, status: hypothesis, text: "**分岐の両側と `[+0x870]`**: `FUN_00519d20` の両 exit（NPC_ 側 = 性別、非 NPC_ 側 = -1）とも `[+0x870]` を触らない。`[+0x870]` を read/write するのは**呼出元**（§1 の 12 サイト: write `0x5C4BC2`/`0x5C5005`/`0x5C85AD`/`0x5C86AC`/`0x5CE53C`、read `0x5C5B8E`/`0x5C5BAA`/`0x5C888C`/`0x5C88A8`/`0x5CE532`）。ガードは「性別スロット `[race+gender*4+0x94]`（`FUN_0052b490`）のどちらを読むか」を決めるだけで、**actor 側/record 側で別フィールドを見ているわけではない**。"}
  - {target: 0xB333C4, status: hypothesis, text: "**Player が来る経路**: `mov ecx,[0xB333C4]`（player グローバル）→ `mov eax,[ecx]`（vtable）→ `call [eax+0x170]` → player actor（PlayerCharacter）。chargen 帯の vt[0x170] 呼出（`v666_18.py`）: `0x5C2968`/`0x5C2F51`/`0x5C30E5`/`0x5C3501`/`0x5C3E41`/`0x5C4951`/`0x5C50D7`/`0x5C5E17`/`0x5C6195`/`0x5C6362`/`0x5C6407`/`0x5C68A8`/`0x5C6B3C`/`0x5C6ED1`/`0x5C70FF`/`0x5C788B`/`0x5C7BD7`/`0x5C9215`/`0x5C97A1`/`0x5C9CAE`/`0x5C9D3F`/`0x5CA1AB`/`0x5CCC01`/`0x5CDA61`/`0x5CDF21`。この後 `call 0x519d20`（例 `0x5C4963`, `0x5C6EE3`, `0x5C8D44`）。"}
  - {target: 00435580, status: hypothesis, text: "**NPC_（テンプレート record）が来る経路**: `FUN_00435580`（`0x4355C0`）は `call 0x4db6b0` の戻りを `cmp byte [eax+4],0x23; jne skip; mov ecx,eax; call 0x519d20`（`0x4355CF` → `0x4355D7`）でガードして呼ぶ。→ **NPC_ form（record を含む）にも同じガード**。`0x52CDBF`（`FUN_0052cd50`）は actor（`esi`）に対して呼ぶ。callers_of(0x519d20)=47 件、うち chargen 帯 7 件（`0x5C4963,0x5C497C,0x5C6EE3,0x5C6EFC,0x5C8D44,0x5C8D57,0x5C90B1`）。"}
  - {target: 0051ed80, status: hypothesis, text: "**EYES 側に同型ガードがあるか**: 無い。`FUN_0051ed80`（`0x51ED80`、EYES 述語）は `mov al,[ecx+0x30]; and al,1; ret` の 3 命令のみで `cmp [reg+4],0x23` を**含まない**。callers_of(0x51ed80) = `0x5C3EA6`（`FUN_005c3e10` EYES 前提）/ `0x5C7CFF` / `0x5C7E19`（`FUN_005c7ba0` eyes ループ）で、いずれも `0x519d20` を呼ばない。→ EYES に性別ガードは無い。"}
  - {target: 0x520002, status: hypothesis, text: "0x520002  call 0x519d20            ; eax = gender (0=male / 1=female / -1=unknown)"}
  - {target: 0x520007, status: hypothesis, text: "0x520007  sub eax, 0 ; je 0x520017       ; gender==0 → test [esi+0x48], 0x2 (not-male)"}
  - {target: 0x52000c, status: hypothesis, text: "0x52000c  sub eax, 1 ; jne 0x52001f      ; gender==1 → test [esi+0x48], 0x4 (not-female) / else skip"}
  - {target: 0x519d20, status: hypothesis, text: "→ HAIR は `0x519d20` の性別で bit1/bit2 を選んで除外する。EYES には対応する分岐が無い（§9 を補強）。"}
  - {target: 0x23, status: hypothesis, text: "#### 並行ドラフト §3 陰性対照 E の書き換え（0x23 前提の反証）"}
  - {target: 0x23, status: hypothesis, text: "旧 陰性対照 C / E は「`0x23` 比較の有無で HAIR/EYES が反転する」という枠組みを含んでいたが、**`0x23` = NPC_（form type 35）であり、`0x519d20` は NPC_ の性別ゲッタ**である。この前提は §7 / 追補 §2 で否定された。書き換え:"}
  - {target: 0x23, status: hypothesis, text: "- **書き換え E（新）**: HAIR と EYES の 0 件は **ESM 署名分類**（`probe_race_counts.py:94` の `rtype in (b\"HAIR\", b\"EYES\")`）で別々に数えており、`0x23` は関与しない。両者の区別は (a) ESM レコード署名 `HAIR`/`EYES`、(b) 適格述語が読むフィールドが別（HAIR = `FUN_0051fe80` の `[+0x48]&1` と `FUN_0051ffd0` の `[+0x48]` bit1/bit2、EYES = `FUN_0051ed80` の `[+0x30]&1`）による。`0x519d20` の `0x23` 分岐は NPC_ 性別の取得であって分類ではない。→ HAIR の 0（`Sheogorath`/`VampireRace`/`Dremora` 適格0）と EYES の 0 は別カウントで混同しない、という結論は維持されるが、**根拠は `0x23` ではなく ESM 署名＋別フィールド**。"}
  - {target: 0x23, status: hypothesis, text: "- **旧 C の「EYES 側で分岐が反転しない」**: `0x23` を分類器とみなしていた表現を撤回。正しくは「EYES 述語 `FUN_0051ed80` は `[+0x30]&1` のみで、HAIR の性別分岐（`FUN_0051ffd0` → `0x519d20`）に相当する分岐を持たない」。これは `0x23` の有無ではなく、述語が読むフィールドの違いによる。"}
  - {target: 0x28, status: hypothesis, text: "- **V-1**: `[+0x28]` bit4 の意味（`0x519D40` / `0x519D60` が扱う）。性別 bit0 以外の用途は未確定。"}
  - {target: 00435580, status: hypothesis, text: "- **V-2**: `FUN_00435580` の `call 0x4db6b0` が返す form がテンプレート record か actor か（`[+4]==0x23` でガードされるため NPC_ であることは確定）。取得元の同定は未確定。"}
  - {target: 0x52CDBF, status: hypothesis, text: "- **V-3**: `0x52CDBF`（`FUN_0052cd50`）の `esi` が actor か record か（外見構造体コピー経路の同定）は未確定。"}
  - {target: 00519d20, status: hypothesis, text: "- 関数: `FUN_00519d20`（性別ゲッタ、0x23=NPC_ ガード）, `0x519D40`（bit4 ゲッタ）, `0x519D60`（bit4 セッタ）, `FUN_0051fe80`/`FUN_0051fe90`/`FUN_0051ffd0`（HAIR 述語）, `FUN_0051ed80`（EYES 述語）, `FUN_005c4920`/`FUN_005c6ea0`/`FUN_005c7ba0`（chargen 帯の性別取得）, `FUN_00435580`（NPC_ record 経路）, `FUN_0052cd50`（actor 経路）, `FUN_0052b490`（`[race+gender*4+0x94]`）。"}
  - {target: 0xA3BC88, status: hypothesis, text: "- データ: form type 名テーブル `0xA3BC88`（NONE=0）… `0xA3BA80`（ANIO=65）; `0xB333C4`（player グローバル）。"}
  - {target: 005c7ba0, status: hypothesis, text: "- **行1（生添字）**: `FUN_005c7ba0` が `0x5C8811 add edx,-1` で **max = 適格件数 − 1** を供給（min=0）。UI の wrap（min=0 / max=件数−1）が生添字を担保する、を命令で確認。→ **[確定(命令)]**"}
  - {target: 0x5C86E7, status: hypothesis, text: "- **行3（常時描画・0/−1 縮退）**: 0 件時は空分岐 `0x5C86E7` → `0x5C8751` で **min=0 / max=−1 を供給**（skip も隠蔽もしない）。→ **[確定(命令)]**"}
  - {target: 0x51fe80, status: hypothesis, text: "- 追加確定（v670）: 弾くビット順 = **bit0(usable, `0x51fe80`) → bit1(not-male)/bit2(not-female)（`0x51ffd0`）**、bit4 不使用。性別の出所 = `0x519d20(actor)`=`[actor+4]==0x23`(NPC_)→`[actor+0x28]&1`。リスト並び = **ESM HNAM 記載順（sort しない）**。寿命 = RACE 所有キャッシュ（race 変更で再構築しない）。EYES = `[+0x30]&1` のみ（性別なし）＋ ENAM 空時の `EyeDefault` グローバルフォールバック（HAIR に無い）。"}
  - {target: 005c7ba0, status: hypothesis, text: "- **v670 の訂正**: 依頼文の「フィルタを持たないリスト構築（race リスト `FUN_005c7ba0` 等）」は誤り。`FUN_005c7ba0` は無フィルタではなく `[race+0x70]&1`(playable) の 1 ビットのみ。無フィルタは HNAM ローダ `0x52DA89`。"}
  - {target: 0x48, status: hypothesis, text: "- probe: `D:\\re\\v666_22.py`（出力 `D:\\re\\out\\v666_22.txt`）。`.text` を線形逆アセンブルし `[+reg+0x48]` を全列挙。"}
  - {target: 0x52DA89, status: hypothesis, text: "HNAM ローダ `0x52DA89`（`FUN_0052d800` の差分テーブル slot）:"}
  - {target: 0x254, status: hypothesis, text: "52da89  mov  eax, [edi + 0x254]   ; サブレコード残長"}
  - {target: 0x14, status: hypothesis, text: "52da91  mov  [ebp - 0x14], eax"}
  - {target: 0x52dd4c, status: hypothesis, text: "52da94  jne  0x52dd4c             ; 4 の倍数でなければ skip"}
  - {target: 0051fe80, status: hypothesis, text: "0051fe80  mov  al, [ecx + 0x48]   ; FUN_0051fe80"}
  - {target: 0051fe83, status: hypothesis, text: "0051fe83  and  al, 1              ; → bit0"}
  - {target: 0051fe85, status: hypothesis, text: "0051fe85  ret"}
  - {target: 0051fe90, status: hypothesis, text: "0051fe90  movzx eax, [ecx + 0x48] ; FUN_0051fe90"}
  - {target: 0051fe94, status: hypothesis, text: "0051fe94  shr  eax, 3"}
  - {target: 0051fe97, status: hypothesis, text: "0051fe97  and  al, 1              ; → bit3（Hair Color ラベル分岐）"}
  - {target: 00519d20, status: hypothesis, text: "00519d20  cmp  byte [ecx+4], 0x23 ; FUN_00519d20 = NPC_ ガード"}
  - {target: 00519d24, status: hypothesis, text: "00519d24  jne  0x519d2e"}
  - {target: 00519d26, status: hypothesis, text: "00519d26  movzx eax, byte [ecx+0x28]"}
  - {target: 00519d2a, status: hypothesis, text: "00519d2a  and  eax, 1             ; 0=male / 1=female"}
  - {target: 00519d2e, status: hypothesis, text: "00519d2e  or   eax, 0xffffffff    ; 非 NPC_ は -1"}
  - {target: 00520002, status: hypothesis, text: "00520002  call 0x519d20           ; FUN_0051ffd0"}
  - {target: 00520007, status: hypothesis, text: "00520007  sub  eax, 0"}
  - {target: 0052000a, status: hypothesis, text: "0052000a  je   0x520017           ; gender == 0 (male)"}
  - {target: 0052000c, status: hypothesis, text: "0052000c  sub  eax, 1"}
  - {target: 0052000f, status: hypothesis, text: "0052000f  jne  0x52001f           ; != 1 (-1) → 不適格（bl=0）"}
  - {target: 00520011, status: hypothesis, text: "00520011  test byte [esi+0x48], 4 ; female → bit2"}
  - {target: 00520017, status: hypothesis, text: "00520017  test byte [esi+0x48], 2 ; male   → bit1"}
  - {target: 0052001b, status: hypothesis, text: "0052001b  jne  0x52001f           ; ビットが立っていれば不適格"}
  - {target: 0052001d, status: hypothesis, text: "0052001d  mov  bl, 1"}
  - {target: 0x01, status: hypothesis, text: "| 0 (0x01) | usable | `FUN_0051fe80`: `and al,1` |"}
  - {target: 0x02, status: hypothesis, text: "| 1 (0x02) | **not-male**（male では立っていれば不適格） | `0x520017 test [esi+0x48],2` |"}
  - {target: 0x04, status: hypothesis, text: "| 2 (0x04) | **not-female**（female では立っていれば不適格） | `0x520011 test [esi+0x48],4` |"}
  - {target: 0x08, status: hypothesis, text: "| 3 (0x08) | 別用途（Hair Color ラベル） | `FUN_0051fe90`: `shr eax,3; and al,1` |"}
  - {target: 0x10, status: hypothesis, text: "| 4 (0x10) 以上 | **不使用** | — |"}
  - {target: 0x48, status: hypothesis, text: "- `.text` の `[+reg+0x48]` 参照 **113 件**を列挙（`v666_22.py`）。"}
  - {target: 0x10, status: hypothesis, text: "- うち `test`/`and` で imm が **`0x10`（bit4）/ `0x20`（bit5）のものは 0 件**。"}
  - {target: 0x48, status: hypothesis, text: "- `[+0x48]` のバイト即値テストは **`0x520011`（0x04）と `0x520017`（0x02）の 2 件のみ**（`v670` §7 と一致）。"}
  - {target: 0x01, status: hypothesis, text: "- `app/src/main/cpp/assets/esm_reader.cpp:3226-3228` は `&0x01u`(usable) / `&0x02u`(not-male) / `&0x04u`(not-female) で、**本追補の極性と一致**（git `8bf6cf4f` の導入時点から同値）。"}
  - {target: 0x01, status: hypothesis, text: "- fixture `make_fixture_esm.py:124-126`（0x01/0x02/0x04）と期待値 `maleHairCount==3 / femaleHairCount==2`（`race_decode_tests.cpp:343-346`）も整合。"}
  - {target: 0051ffd0, status: hypothesis, text: "- **bit0 のみ（bit1=bit2=0）**: `FUN_0051ffd0` が male/female 双方で 1 → 両方に数える。fixture `hair(0x40,0x01)` が male/female 双方に寄与。"}
  - {target: 0x41, status: hypothesis, text: "- **bit0+bit1（`0x41,0x03`）**: male は `0x520017 test 0x02` が立つ → 不適格、female は `0x520011 test 0x04` が 0 → 適格。→ female のみ。"}
  - {target: 0x42, status: hypothesis, text: "- **bit0+bit2（`0x42/0x44,0x05`）**: male のみ。"}
  - {target: 0x43, status: hypothesis, text: "- **bit0 無し（`0x43,0x00`）**: `0x5C84CC call 0x51FE80` → 0 で `0x5C84D3 je 0x5C85B8` → `FUN_0051ffd0` に到達せず、どちらの性別でも数えない。"}
  - {target: 0051fe80, status: hypothesis, text: "- **`FUN_0051fe80` を通らない適格経路は無い**: `0x5C84CA`（bit0）→ `0x5C84E0`（性別）は直列で、bit0 は性別判定で再評価されない。"}
  - {target: 3781af05, status: hypothesis, text: "- **実機値**（`docs/evidence/210/device.md`、commit `3781af05`）: Argonian Style 男女 4 / Eyes 1、WoodElf Style 男 18 女 13 / Eyes 3、Khajiit 女 4 男 5 / Eyes 1。"}
  - {target: 0x40, status: hypothesis, text: "- **fixture の導出**（`make_fixture_esm.py:124-126`）: `hair(0x40,0x01)`=bit0 → 男女両方、`hair(0x41,0x03)`=bit0+bit1 → female のみ、`hair(0x42,0x05)`/`hair(0x44,0x05)`=bit0+bit2 → male のみ、`hair(0x43,0x00)`=除外。→ **male 3（0x40/0x42/0x44）/ female 2（0x40/0x41）**。`race_decode_tests.cpp:343-346` の期待値と一致。"}
  - {target: 0x520017, status: hypothesis, text: "- **原典の食い違い**: `TODO.md` の `#210` 項（v638 由来）は性別ビットを **bit2/bit4** と記載。実際のバイトは `0x520017 test [esi+0x48],2`（bit1）/ `0x520011 test [esi+0x48],4`（bit2）＝ **bit1/bit2**。v638 の「bit2/bit4」は誤記（port のコメントも同系統）。→ 追補3 が正。"}
値表: claims.tsv#36429-36743, targets.tsv

# v666 裁定書 — chargen Hair/Eyes の適用経路・範囲外処理・0 件時・性別絞り（#211 R4）

- 注: 依頼は `v660` を指定していたが、`v660` は Random/Reset 裁定が使用中（`tmp/re/v660_random_reset_eyes_race_ruling.md`）のため、衝突規則に従い次番 **v666** へずらした。
- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、image base `0x400000`）と `Oblivion.esm`（`D:\re\Oblivion.esm`、277,504,985 B）。
- 取得手段: **GhidraMCP は 8089/8080 とも ECONNREFUSED**（不使用）。全根拠は **capstone 5.0.9** による PE `.text` の線形逆アセンブル＋即値走査で取得した。根拠アドレスはすべて `0xXXXXXX [capstone]` と付記する。ESM 側は自作パーサで走査（`[ESM]`）。
- probe: `D:\re\v666_probe.py`, `v666_2.py`〜`v666_16.py`（すべて **EXIT=0**、assert ベース）。`%TEMP%` に成果物なし。
- 追補（R4 追加解析）: `D:\re\v666_17.py`〜`v666_21.py` を追加（すべて **EXIT=0**）。出力は同名 `_out.txt`。本文 §7/§8/§9・判定表・陰性対照 C/E に「追補で訂正／追記」を付し、末尾に `## 追補（R4 追加解析）` を追加した。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`（既存 5 段階を踏襲。知り方は散文のみ）。

---

## 事実

### 0. 適用経路の全体（capstone）

per-tick の menu→actor 同期は `FUN_005cdef0`（`0x5CDEF0`〜`0x5CE561`、`ret`）が行う。1 関数で全 trait を順に読む `[確定(命令)]`。

- Eyes: tile `{要素 sEyes=0xB38F90, 頁 sMain=0xB38F70}` を `0x5CE4A8 call 0x5C3440`（GetTile）で解決 → `0x5CE4AF call 0x588BD0`（GetFloat, trait `0xFAE`=user0）→ `0x5CE4B4 call 0x9828C0`（float→int）→ `0x5CE4B9 cmp eax, [edi+0x87C]` → 不一致なら `0x5CE4C5 mov [edi+0x87C], eax` → `0x5CE4CB call 0x5C9980`（Eyes apply）。
- Style: tile `{要素 sStyle=0xB38FB8, 頁 sHair=0xB38F88}` を `0x5CE521 call 0x5C3440`（GetTile）で解決 → `0x5CE528 call 0x588BD0`（GetFloat(user0)）→ `0x5CE52D call 0x9828C0`（int）→ `0x5CE532 cmp eax,[edi+0x870]` → 不一致なら `0x5CE53C mov [edi+0x870],eax` → `0x5CE542 call 0x5C5B00`（Style apply）。
- Hair Color: `0x5CE1C3` GetFloat(user0) → `0x5CE1C8 fild [edi+0x88C]` と比較 → 不一致なら `0x5CE1D9 call 0x5C5F00`（HairColor apply）→ `0x5CE240 mov [edi+0x88C],eax`。

**適用経路は `[+0x870]` / `[+0x87C]` / `[+0x88C]`（actor 側フィールド）を直接読む**。メニュー側 tile の user0 は per-tick で actor フィールドへコピーされ、apply 関数は actor フィールドを読む `[確定(命令)]`。

- `FUN_005c5b00`（Style apply）先頭: `0x5C5B27 push 1; 0x5C5B29 call 0x5C50A0`（前提チェック）→ `0x5C5B89 call 0x5C3440`（tile 解決）→ `0x5C5B8E fild [esi+0x870]` → `0x5C5B9A GetFloat(tile,user0)` と比較 → 不一致で `0x5C5C0C call 0x5C2B50`。
- `FUN_005c9980`（Eyes apply）: `0x5C99A7 call 0x5C3E10`（前提チェック）→ `0x5C9A0C fild [esi+0x87C]` → `0x5C9A18 GetFloat(tile,user0)` と比較 → 不一致で `0x5C9A8A call 0x5C2B50`。**Style apply と命令形が同一**（構造的対）。
- `0x5C2B50` は「user3(`0xFB1`) へ `-user0` → 値 → `0.0` を 3 連書き」する通知関数（`0x5C2B5C` GetFloat(user0) / `0x5C2B61 fchs` / `0x5C2B6E`/`0x5C2B82`/`0x5C2B94` SetFloat(user3)）。

### 1. `[+0x870]` を読む/書く全命令（capstone 全走査）

`.text` 全線形逆アセンブル（`skipdata`、2,258,215 命令）で `[reg+0x870]` を op_str に含む命令は **16 件**。chargen 帯（`0x5Cxxxx`）は次の **12 件** `[確定(命令)]`。

| アドレス | 命令 | 役割 |
|---|---|---|
| `0x5C4BC2` | `mov [ebx+0x870], ecx` | write（`FUN_005c4920`、値 = `[esp+0x14]`） |
| `0x5C5005` | `mov [esi+0x870], ebx` | write 0（`FUN_005c4e40`、ctor 初期化。`ebx=0`） |
| `0x5C5200` | `cmp ebp, [edi+0x870]` | read 比較（`FUN_005c50a0`、`ebp=-1`） |
| `0x5C522E` | `cmp ebp, [edi+0x870]` | read 比較（同） |
| `0x5C5B8E` | `fild [esi+0x870]` | read（`FUN_005c5b00` Style apply） |
| `0x5C5BAA` | `fild [esi+0x870]` | read（同） |
| `0x5C85AD` | `mov [esi+0x870], ebx` | write 0（`FUN_005c7ba0`、`ebx=0`） |
| `0x5C86AC` | `mov [esi+0x870], edx` | write（`FUN_005c7ba0`、値 = `[esp+0x14]`） |
| `0x5C888C` | `fild [esi+0x870]` | read（`FUN_005c7ba0`、tile user0 と比較） |
| `0x5C88A8` | `fild [esi+0x870]` | read（同） |
| `0x5CE532` | `cmp eax, [edi+0x870]` | read 比較（`FUN_005cdef0` tick） |
| `0x5CE53C` | `mov [edi+0x870], eax` | write（`FUN_005cdef0` tick、値 = menu user0 の int） |

**`[+0x870]` を HAIR 配列の添字に直接使う箇所は無い**。`[+0x870]` はあくまで「Style トグルの index」であり、髪メッシュ配列の添字ではない。髪の選択は `[actor+0x1C8]`（hair form ポインタ）が担う（§2・§6）`[確定(命令)]`。

### 2. 既知 write の再確認（0 ストア / 派生コピー）と race 変更経路 `[確定(命令)]`

`[+0x870]` の全 write（chargen 帯）は 5 件。

| # | アドレス | 種別 | 値の出所 | race 変更からの到達 |
|---|---|---|---|---|
| 1 | `0x5C4BC2` | 派生コピー | `[esp+0x14]` = 新規適格 hair の index | `FUN_005c4920` ← `0x5C993F`（gender 変更ハンドラ `FUN_005c9770`） |
| 2 | `0x5C5005` | **0 ストア** | `ebx=0` | `FUN_005c4e40`（chargen オブジェクト ctor） |
| 3 | `0x5C85AD` | **0 ストア** | `ebx=0` | `FUN_005c7ba0` ← `0x5CDED2`（race 変更 `FUN_005cda30` の末尾） |
| 4 | `0x5C86AC` | 派生コピー | `[esp+0x14]` = `[actor+0x1C8]` の適格 index | 同上 |
| 5 | `0x5CE53C` | menu 由来コピー | `int(GetFloat(tile,user0))` | tick `FUN_005cdef0`（毎フレーム） |

**順序（race 変更時）**: tick が race 差を検出（`0x5CE2AA cmp ebp,[edi+0x86C]` → `0x5CE2B4 call 0x5CDA30` → `0x5CE2B9 mov [edi+0x86C],ebp`）し、`FUN_005cda30` の実行中に次が起きる `[確定(命令)]`:

1. `0x5CDBDD call 0x5C6EA0` → `FUN_005c6ea0` が `[actor+0x1C8] = FUN_0052b490(race, gender)` を書く（`0x5C6F09`）。`FUN_0052b490` は `[race + gender*4 + 0x94]` を返す（`0x52B494`）。
2. `0x5CDED2 call 0x5C7BA0` → `FUN_005c7ba0` がリスト再構築と同時に `[0x870]` を再導出（`0x5C85AD`=0 または `0x5C86AC`=`[actor+0x1C8]` の適格 index）。
3. その後 tick の Style ブロック（`0x5CE4D0`〜`0x5CE542`）が `[0x870]` を読んで `FUN_005c5b00` を呼ぶ。

→ **race 変更時は「保持+clamp」でも「単純 0 リセット」でもなく、新 race の既定 hair に再導出される**。

### 3. `[race+0x94]` = 既定 hair（RACE `DNAM`）`[確定(ESM)]`／`[確定(命令)]`

- RACE ローダ `FUN_0052d800` の NAM ジャンプテーブル（`0x52DE80`/`0x52DEAC`、capstone で復号）で **`DNAM` → `0x52DA2D`**。`0x52DA2D` は 8 B サブレコードを読み `0x52DA40 mov [ebx+0x94],eax` / `0x52DA46 mov [ebx+0x98],ecx`（`ebx`=RACE オブジェクト）。
- `FUN_0052b490(race, gender)` = `[race + gender*4 + 0x94]`（`0x52B494`）＝ DNAM の 2 dword 目/1 dword 目。
- ESM 実測（`[ESM]`）: RACE 15 件中 12 件が `DNAM`（8 B）を持ち、**全件が HAIR レコードに解決**（例 Argonian `0x23FE9` = `0x064F32,0x064F33`、WoodElf `0x223C8` = `0x0690BC,0x069473`）。`DNAM` 欠落は Sheogorath `0x5308E` / VampireRace `0x19` / Dremora `0x38010` の 3 件。
- → **`race+0x94` = 男性既定 hair、`race+0x98` = 女性既定 hair**（DNAM = 既定 hair の formID 対。実行時は form ポインタに解決される。§6 の比較が form ポインタ同士で成立するため）。

### 4. 範囲外処理と cmp 右辺の由来 `[確定(命令)]`

- **Style / Eyes の apply に clamp / 生添字検査 / 早期 return は無い**。`FUN_005c5b00`・`FUN_005c9980` は `[+0x870]` / `[+0x87C]` をそのまま `fild` して tile user0 と比較するだけ（§0）。
- tick は menu user0 の int をそのまま `[+0x870]` に書く（`0x5CE53C`）。範囲検査は無い。
- **範囲は UI（XML トグル式）側で wrap される**。Style/Eyes の min/max は `FUN_005c7ba0` がコードで供給する:
  - Style: `0x5C87A8 fldz` + `0x5C87AE push 0xFB2`（user4=min=**0.0**）、`0x5C8811 mov edx,[esp+0x14]`（適格 hair 件数）+ `0x5C8815 add edx,-1` + `0x5C8826 push 0xFB3`（user5=max=**件数−1**）。
  - Eyes: `0x5C7F53 fldz` + `0x5C7F59 push 0xFB2`（min=0）、`0x5C7FBC add ebp,-1` + `0x5C7FCD push 0xFB3`（max=件数−1）。
  - `race_template_toggle`（XML template 102）の user0 式は `<mod>` による wrap（`tmp/re/v635_style_haircolor_ruling.md` §2）。**min/max = [0, 件数−1] の wrap なので範囲外は原理的に生じない**。
- **cmp 右辺の由来**: Style の `[+0x870]` 比較 `0x5C5200 cmp ebp,[edi+0x870]` の右辺は **`ebp=-1`（`0x5C51F0 or ebp,0xffffffff`）** という**件数由来でない定数**（負の sentinel）。件数との比較ではない（陰性対照 §A）。UI リスト件数と max は一致する（`user5 = 件数−1` をコードが書く）。

### 5. `[+0x88C]` = hair color index `[確定(命令)]`

- `[+0x88C]` は **hair color の index**。write は `0x5C8A56`（`FUN_005c7ba0`、`int(GetFloat(HairColor tile,user0))`）と `0x5CE240`（`FUN_005cdef0` tick、同）の 2 件（chargen 帯）。
- cmp 右辺は `0x5CE1C8 fild [edi+0x88C]` と `GetFloat(HairColor tile,0xFAE)` の比較（**動的なメニュー値**。定数ではない）。
- slider 上限 = **15.0**（`tmp/re/v638b_hair_eye_esm_counts_supplement.md` §3: `0x5C89D1 fld [0xa468fc]=15.0` → `push 0xFB3`）。色数 16（`iHairColor00..15`）。
- `[+0x878]` は packed color 値（`0x5C5FA3` と `0x5C8A66` が write）。**index（`0x88C`）と値（`0x878`）は別フィールド**。

### 6. packed int の分解・合成と 3 チャネルの行き先 `[確定(命令)]`

- 合成（`FUN_005c5c30`、`0x5C5C30`〜`0x5C5EF5`、Red/Green/Blue スライダ → `[actor+0x1E8]`）:
  - Blue 値 `fld [esp+0x14]` ×255 → `0x5C5DAC mov ch,al`（bits 8–15）→ `0x5C5DDC shl ecx,8`（→ bits 16–23）
  - Green 値 → `0x5C5DD2 mov dl,...; 0x5C5DD6 mov cl,dl`（bits 0–7）→ `shl ecx,8`（→ bits 8–15）
  - Red 値 → `0x5C5E02 movzx edx,al` → `0x5C5E09 or ecx,edx`（bits 0–7）
  - `0x5C5ED4 mov [ebp+0x1E8],ecx`（packed = `R | G<<8 | B<<16` = **0x00BBGGRR**、Windows COLORREF 順）。
- 分解（`FUN_005c5f00`、HairColor apply）:
  - `0x5C5F8C mov eax,[esi+eax*4+0x8F0]`（`[+0x8F0+idx*4]` = 色テーブル）→ `0x5C5FA3 mov [esi+0x878],eax`
  - R = `al`（`0x5C5F93 movzx ecx,al`）、G = `[esi+0x879]`（`0x5C603D`）、B = `[esi+0x87A]`（`0x5C60E5`）
  - **3 チャネルの行き先 = 3 つのスライダ tile**（`SetFloat(user0)`）: Red `0xB38FC0`（`0x5C5FA9`）、Green `0xB38FC8`（`0x5C6048`）、Blue `0xB38FD0`（`0x5C60F0`）。
- **注意**: 依頼の「頂点色/マテリアル/シェーダ定数」という 3 行き先は、命令列には現れない（行き先は UI スライダ 3 個）。描画系への分解は本関数群には無い（§未確定 U-3）。

### 7. `[obj+4] == 0x23` は form type 35 = **NPC_**（HAIR ではない）`[確定(命令)]`

- `FUN_00519d20`（`0x519D20`）: `0x519D20 cmp byte [ecx+4],0x23` → 一致なら `movzx eax,[ecx+0x28]; and eax,1`、不一致なら `or eax,0xffffffff`（-1）。呼出元は `[0xB333C4]->vt[0x170]()` の戻り（actor。`[actor+0xE8]`=race）`[確定(命令)]`。
- **`[obj+4]` は form type バイト**。`mov byte [reg+4], imm` は `.text` 全体で 145 サイトあり、即値分布は **0x0a〜0x5c**（form type enum 全域）`[確定(命令)]`。例: `0x429B48 mov byte [esi+4],0x23`（vtable `0xA357C4` を同時にストアする form ctor）、`0x52734B` も同値。
- **form type 名テーブル**（capstone で 8 B 文字列を読む）: `0xA3BA80`〜`0xA3BC78` が降順 enum。`0xA3BC78`=`GRUP`(=2)、`0xA3BC40`=`RACE`(=9)、`0xA3BC48`=`EYES`(=8)、`0xA3BC50`=`HAIR`(=7)、`0xA3BB70`=`NPC_`(**=35=0x23**)。→ **`0x23` = 35 = `NPC_`**。
- → **`[obj+4]==0x23` は「obj は NPC_（TESNPC）form」の型ガード**。依頼の仮説「35=HAIR」は**否定**される（HAIR=7）。obj はプレイヤの NPC ベースで、`[obj+0x28]` bit0 = 性別フラグ、`[obj+0xE8]`=race、`[obj+0x1C8]`=hair、`[obj+0x1E8]`=hair color。
- **EYES 側の値**: `[eyes+0x30]`（`FUN_0051ed80` が bit0 を読む）。型ガード `0x23` は HAIR/EYES ではなく **list 所有者（actor=NPC_）** に掛かる。EYES 自身の型判定は本経路に無い。
- **追補で訂正**: ガードの否定側は `-1` を返す（`0x519D2E or eax,0xffffffff`）。これは「obj が NPC_ でない」を表し、`FUN_0051ffd0` は `-1` を「不適格」として扱う（追補 E）。ガードの**両側とも `[+0x870]` を読み書きしない**（追補 D）。`obj` に来るのは Player actor（`0x5C4963`/`0x5C6EE3`/`0x5C8D44` 等、`[0xB333C4]→vt[0x170]()`）だけではなく、型 `0x23` を確認してから渡す NPC_ ベース／lookup 戻り（`0x4355D7`/`0x69059F` 等）も含む（追補 E）。
- **追補で訂正（テーブル範囲）**: form type テーブルの起点は `0xA3BC88`（`NONE`=0）。`0xA3BA80` は idx 65=`ANIO`。上の「`0xA3BA80`〜`0xA3BC78`」という範囲表記は idx 2..65 のみを指す（全 66 行の dump は `v666_17_out.txt`、追補 A）。
- **→ 追補（R4 追加解析）§1**: form type テーブルを全 dump（`0xA3BC88`=NONE 起点の降順、stride 8 B）。**EYES=8** / HAIR=7 / RACE=9 / NPC_=35 を確定。`0x23`=NPC_ は維持。

### 8. `[node+0x48]` bit の意味と ESM 由来 `[確定(命令)]`／`[確定(ESM)]`

| 述語 | 命令 | 意味 |
|---|---|---|
| `FUN_0051fe80` | `mov al,[ecx+0x48]; and al,1` | **bit0(0x1) = usable**（これが立つ hair のみ数える） |
| `FUN_0051fe90` | `movzx eax,[ecx+0x48]; shr eax,3; and al,1` | **bit3(0x8)**（`FUN_005c5f00` `0x5C61A3` と `FUN_005c5c30` `0x5C5E31` が参照） |
| `FUN_0051ffd0` | `test byte [esi+0x48],2`（`FUN_00519d20`==0 のとき）/ `test byte [esi+0x48],4`（==1 のとき） | **bit1(0x2) = not-male、bit2(0x4) = not-female**（立っていれば除外） |

- **ESM 由来**: HAIR レコードの `DATA` サブレコード = **1 バイトのフラグ** `[ESM]`。`[node+0x48]` の各ビットがこの 1 バイトに対応する。
  - 実測フラグ分布（HAIR 57 件）: `{0x00:5, 0x01:15, 0x02:1, 0x03:12, 0x05:12, 0x08:1, 0x09:4, 0x0b:2, 0x0d:5}`。
  - bit0(0x1) 欠落 = 7 件（例 `KhajiitEarrings 0x0C4820` DATA=0x00、`DarkElfTopknot 0x0690BB` DATA=0x02、`dremoraHair 0x03832E` DATA=0x00）。
  - bit1/bit2 は男女除外（HAIR にのみ存在）。bit3(0x8) は 4 件（`KhajiitWisps 0x0C4821` 0x08、ほか 0x09/0x0b/0x0d）。
- → **bit0=usable / bit1=not-male / bit2=not-female** は ESM `HAIR.DATA` のフラグに由来 `[部分確定]`（bit3 の意味は `[未確定]`）。
- **追補で追記**: `FUN_0051ffd0` は `0x519D20` の 3 値（0 / 1 / -1）を 2 段の `sub` で振り分ける（`0x520002`〜`0x52001F`）。`0x520007 sub eax,0` が 0 なら `0x520017 test [esi+0x48],2`、`0x52000C sub eax,1` が 1 なら `0x520011 test [esi+0x48],4`、`-1` は `0x52000F jne 0x52001F` で `bl=0` のまま返る。`0x519D20` の 0 側が男性（`[race+0x94]` = 男性既定 hair、§3）なので、bit1(0x2)=not-male / bit2(0x4)=not-female という §8 の対応と整合する（追補 D）。
- **→ 追補（R4 追加解析）§2**: この `[+0x48]`（HAIR フラグ）は **別 form（HAIR レコード）のフィールド**。`0x519d20` が読む `[+0x28]` は **NPC_ のフラグ**（bit0=性別 / bit4）。両者を混同しない。

### 9. `[node+0x30]&1` と eyeCount の性別絞り `[確定(命令)]`／`[確定(ESM)]`

- `FUN_0051ed80`（`0x51ED80`）: `mov al,[ecx+0x30]; and al,1` → **`[+0x30]` bit0 のみ**。性別も race も見ない。
- `FUN_005c7ba0` の eyes カウントループ: `0x5C7E19 call 0x51ED80` → `0x5C7E26 add ebp,1`。**性別分岐は無い**。Eyes の min/max は `0x5C7F53`（min=0）/ `0x5C7FBC`（max=件数−1）。
- ESM `EYES.DATA` も **1 バイト、値は 0x00 か 0x01 のみ**（13 件、`{0x00:6, 0x01:7}`）。**性別ビットは存在しない** `[ESM]`。
- → **eyeCount を性別で絞る根拠は無い（絞らない）** `[確定(命令)]`。
- **追補で追記**: EYES 経路に `0x23` 型ガードは無い。`FUN_0051ed80` は 6 B（`0x51ED80`〜`0x51ED85`）で比較命令を持たず、`0x519D20` を呼ばない。呼出元は `0x5C3EA6`（`FUN_005c3e10`）/ `0x5C7CFF` / `0x5C7E19`（`FUN_005c7ba0`）の 3 箇所のみ。`.text` に `cmp byte ptr [reg+4], 0x8`（EYES 型比較）は 0 件（追補 G）。
- **→ 追補（R4 追加解析）§2**: `FUN_0051ed80` は 3 命令（`[+0x30]&1`）で `cmp byte [reg+4],0x23` を**含まない**（同型ガード無し）ことを追認。callers_of(0x51ed80) は `0x519d20` を呼ばない。

### 10. HAIR 0 件は実 ESM で起きるか／Style 行の出し隠し `[確定(ESM)]`／`[確定(命令)]`

- RACE 実測（`probe_race_counts.py`、`[ESM]`）: 15 race。`HNAM`（=HAIR リスト）が **0 件の race は `Sheogorath 0x5308E` と `VampireRace 0x19`**。加えて `Dremora 0x38010` は `HNAM=3` だが **適格（usable+性別適格）=0**。よって「HAIR 0 件」は実データで起こる（いずれも非プレイアブル）。
- **プレイアブル 10 race は male>0 かつ female>0**（例 Imperial male=12 female=13）。chargen の Race トグルは `0x5C82A5 test byte [ebp+0x70],1`（playable）で絞るので、既定ゲームでは Style の 0 件は選択され得ない `[確定(命令)]`。
- Style 行の生成は builder `FUN_005ca010`（`0x5CA640` で `sStyle=0xB38FB8` から toggle 生成）。**件数で生成を分岐する命令は無い**（無条件に生成）`[確定(命令)]`。
- 空リスト時: `FUN_005c7ba0` は `0x5C86E7`（Hair 要素の user6 ラベルを空文字 `[0xB38B80]`）へ分岐し、その後 `0x5C8751` で Style min/max を **0 / 件数−1 = 0 / -1** に設定する（`0x5C87A8`/`0x5C8826`）。**行を隠す分岐は無い**。
- → **Style 行は常に描かれる（隠さない）**。0 件時は max=-1（範囲幅 0）という縮退値になる。

### 11. グローバル eyes リスト `[0xB33A98]+0x3C` `[部分確定]`

- `FUN_005c7ba0` は race の eyes リスト `race+0xA8` が空（`0x5C7BF5 je 0x5C7E3D`）のとき、**フォールバック**として `0x5C7E3D mov eax,[0xB33A98]; add eax,0x3C` のリストを辿る。
- フォールバックは各要素の `[+0x28]` を文字列 `0xA549D8 = "Characters\\Eyes\\EyeDefault.dds"` と `stricmp`（`0x5C7E69 call 0x98262D`）し、**`EyeDefault` の要素**を採用する。見つからなければ `ebp=0`（`0x5C7E84 mov ebp,ebx`）。
- `0xB33A98` は `.text` 全体で 550 超の参照を持つグローバル（form/データハンドラ相当）。`[0xB33A98]+0x3C` の**構築元と寿命は本裁定では未追跡**（ハンドラ init 側）`[未確定]`。空/未検出時は eyes 件数 0（早期 skip `0x5C7E4B je 0x5C7EFC`）。

---

## 判定

### 4 判断

| 決定 | 答え | 根拠 |
|---|---|---|
| Style 添字の範囲外処理（clamp / 生 / return） | **生添字**（clamp も return も無い）。範囲は UI の `<mod>` wrap（min=0, max=件数−1）が担保 | §4 `0x5C5B8E`/`0x5CE53C`、§4 min/max `0x5C87A8`/`0x5C8826` |
| race 変更時の index（0 リセット / 保持+clamp）と順序 | **保持+clamp ではない**。`[actor+0x1C8] ← race->DNAM[gender]`（新 race の既定 hair）に再設定し、`[0x870]` をその適格 index に再導出。順序は race apply（`0x5CE2B4`）→ style apply（`0x5CE542`） | §2, §3 |
| HAIR 0 件時に Style 行を出すか隠すか | **出す**（無条件生成）。0 件時は min/max = 0/−1 の縮退 | §10 `0x5CA640`、`0x5C87A8`/`0x5C8826` |
| eyeCount を性別で絞るか | **絞らない**（`[node+0x30]&1` のみ。ESM `EYES.DATA` に性別ビット無し） | §9 `0x51ED80`、`0x5C7E19` |

---

## 陰性対照

- **A. `[+0x870]` の cmp で件数由来でない定数との比較**: `0x5C5200 cmp ebp,[edi+0x870]`（および `0x5C522E`）。`ebp` は `0x5C51F0 or ebp,0xffffffff` = **-1**。件数（Hair 数）ではなく負の sentinel との比較 `[確定(命令)]`。
- **B. シフト量 0 と 16 の両方**: 合成 `FUN_005c5c30` で **Red は `or`（shift 0、`0x5C5E09`）**、**Blue は `mov ch,al`（bits 8–15）→ `shl ecx,8`（bits 16–23、`0x5C5DDC`）**。分解 `FUN_005c5f00` でも byte offset 0（R=`al`）/ 1（G=`[+0x879]`）/ 2（B=`[+0x87A]`）が出る。片方だけではないので `0x00RRGGBB` の可能性は残らない `[確定(命令)]`。ESM 側でも v638 §3-3 の色名整合（BBGGRR）と一致。
- **C. `#`(0x23) 比較が出ない近傍関数 + EYES 側の反転**: `FUN_0051ed80`（`0x51ED80`、eyes 述語）は `[node+0x30]&1` のみで `cmp byte [reg+4],0x23` を**含まない**（`0x519D20` を呼ばない）。対して hair 経路 `FUN_0051ffd0` は `0x519D20` を呼び bit1/bit2 で性別分岐する。**EYES 側では性別分岐が存在せず、分岐が反転しない**（＝性別で絞らない）`[確定(命令)]`。
- **追補で訂正（C）**: 「EYES 側で分岐が反転する」は `0x23` を HAIR/EYES の型分類器とみなした表現で、その前提は §7 で否定済み。実測では `0x23` は所有者（NPC_）の型ガードで、HAIR 経路だけが `FUN_0051ffd0` 経由で `0x519D20` を使う。EYES 経路は `0x519D20` を一度も呼ばず、`FUN_0051ed80` の `[+0x30]&1` のみ。よって「反転」ではなく「**EYES 側には対応する型ガードが存在しない**」（追補 G）。
- **→ 追補（R4 追加解析）§3**: この対比は `0x23` を HAIR/EYES 分類器とみなしていた点で不正確（`0x23`=NPC_、`0x519d20` は NPC_ の性別ゲッタ）。書き換え版は追補 §3。
- **D. usable ビットを立てない HAIR の実データ例**: `DarkElfTopknot`（`0x0690BB`）`DATA=0x02`。bit0(usable)=0 のため `FUN_0051fe80` で除外される（bit1=not-male は立っているが usable で先に落ちる）。`KhajiitEarrings`（`0x0C4820`）は `DATA=0x00`（全ビット 0）`[ESM]`。※ 依頼の「fixture の 0x43 相当」: ESM HAIR の `DATA` に `0x43` は存在しない（分布の最大ビットは 0x8）。仮に `0x43`（bit0 立、bit1 立、bit6 未使用）を渡した場合、コードは bit0=usable・bit1=not-male のみ見るので「male 除外の usable hair」として扱われる。
- **E. EYES 側の 0 件を HAIR と混同しない**: 同一スクリプト（`v666_12.py`）で HAIR と EYES を別々に集計。HAIR 57 件（bit0 欠落 7 件）/ EYES 13 件（bit0 欠落 6 件、例 `eyeVampire 0x03B379` DATA=0x00）。race 別では `Sheogorath`/`VampireRace` が **HNAM=0 かつ ENAM=0**、`Dremora` は **HNAM=3（適格0）/ ENAM=1（適格0）**。HAIR の 0 と EYES の 0 は別カウントである `[ESM]`。
- **追補で訂正（E）**: 旧文の「`Sheogorath`/`VampireRace` が HNAM=0 かつ ENAM=0」は ENAM 生値が誤り。実測（`v666_18.py`）は `VampireRace 0x000019` が `ENAM=1`（`EYES.DATA` bit0 欠落で usable 0）、`Sheogorath 0x05308E` のみ `ENAM=0`。EYES usable 0 はさらに `DarkSeducer 0x01208E` / `GoldenSaint 0x01208F` / `Dremora 0x038010`（各 ENAM=1）を含む。HAIR は `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3、usable 0）/ `Sheogorath 0x05308E`（HNAM=0）で 0。0 件カウントは 0x23 ではなく ESM 署名（`probe_race_counts.py:94`/`:97`、`v666_12.py:58`）で行っていた（追補 B/C）。
- **→ 追補（R4 追加解析）§3**: 分類は ESM 署名（`probe_race_counts.py:94` の `rtype in (b"HAIR", b"EYES")`）で、`0x23` は関与しない。書き換え版 E は追補 §3。

---

## 未確定

- **U-1**: `[node+0x48]` bit3(0x8) の意味。`FUN_0051fe90` が返し、`FUN_005c5f00`（`0x5C61A3`）と `FUN_005c5c30`（`0x5C5E31`）が Hair Color トグルのラベル分岐に使う（bit3 立 → ラベルを空 `0xA2F7EC`、下 → 色名）。語義は未確定 `[部分確定]`。
- **U-2**: `race+0x94/0x98`（RACE `DNAM` の formID 対）が実行時に form ポインタへ解決される手順。命令上は生 8 B ストア（`0x52DA40`）で、比較（`0x5C85BC`）が form ポインタ同士で成立するには fixup が要る。fixup 本体は未追跡 `[部分確定]`。
- **U-3**: packed hair color を「頂点色/マテリアル/シェーダ定数」へ分解する描画系コード。本経路（`FUN_005c5f00`/`FUN_005c5c30`）の 3 行き先は **UI スライダ 3 個**であり、描画ターゲットではない。`[actor+0x1E8]` の描画側消費（`FUN_0052cd50` `0x52CDAD` が外見構造体へコピーする等）は確認したが、3 分解は未確認 `[未確定]`。
- **U-4**: グローバル `[0xB33A98]+0x3C` リストの構築元・寿命。フォールバックで `[+0x28] == "Characters\Eyes\EyeDefault.dds"` の要素を探すことまで確認 `[部分確定]`。
- **U-5**: `FUN_005c50a0`（Style 前提）と `FUN_005c3e10`（Eyes 前提）の全条件。`[+0x870]` の範囲検査が無いことは確認済みだが、前提条件（`0x519D20` ガード等）の網羅は本裁定の範囲外 `[未確定]`。

### 判定表（固定）

| 決定 | 答え | ラベル |
|---|---|---|
| Style 添字の範囲外処理（clamp / 生 / return） | 生添字（範囲は UI の wrap、min=0/max=件数−1） | [確定(命令)] |
| race 変更時の index（0 リセット / 保持+clamp）と順序 | 新 race の既定 hair（RACE.DNAM[gender]）に再設定し index を再導出。race apply → style apply の順 | [確定(命令)]／DNAM の解決手順は U-2 |
| HAIR 0 件時に Style 行を出すか隠すか | 出す（常時描画。0 件時 min/max=0/−1 の縮退） | [確定(命令)] |
| eyeCount を性別で絞るか | 絞らない（`[node+0x30]&1` のみ、ESM EYES.DATA に性別ビット無し） | [確定(命令)] |
| HAIR/EYES の分類器（追補で追加） | `0x23` ではない。ESM 署名 `HAIR`/`EYES`（＝EXE 型値 7/8） | [確定(命令)]／[確定(ESM)] |
| ガード両側の `[+0x870]`（追補で追加） | どちらも `[+0x870]` を触らない。書き込みは同一 chargen オブジェクト | [確定(命令)] |
| EYES 側の同型ガード（追補で追加） | 無い（`FUN_0051ed80` は 6 B、型比較なし） | [確定(命令)] |

- **→ 追補（R4 追加解析）**: `0x23`=NPC_ の確定と ESM 署名分類の再確認により、判定表の各行は維持。HAIR 0 件の根拠は ESM 署名＋`HNAM` 解決であり `0x23` は関与しない。

### `#211` で実装してよい範囲

- **Style トグル（214）**: 範囲 = `[0, 適格Hair件数−1]`、wrap 動作（`<mod>`）。index の実体は actor 側 `[+0x870]` 相当のフィールド 1 個。
- **Eyes トグル（204）**: 範囲 = `[0, 適格Eyes件数−1]`。件数は **性別で絞らない**（`EYES.DATA & 1` のみ）。
- **Style の件数** = 対象 race の `HNAM` のうち `HAIR.DATA` bit0(usable)=1 かつ `FUN_00519d20` 相当の性別で `bit1/bit2` 除外に当たらないもの。プレイヤ性別は NPC_ の `[+0x28]` bit0。
- **race 変更**: `Hair := RACE.DNAM[gender]`（男性=`DNAM` 1 dword 目 / 女性=2 dword 目）、`Style index := その hair の適格 index`。`DNAM` 欠落 race は既定 hair 無し。
- **Hair Color**: index `[0,15]`、値は `iHairColor00..15`（EXE 既定、0x00BBGGRR）。色テーブルは `[+0x8F0+idx*4]`。
- **Style 行は常に描画**（0 件でも隠さない）。

### 追加 RE が要る範囲

- **`[node+0x48]` bit3(0x8) の意味**（`FUN_0051fe90`、Hair Color ラベル分岐に使用）→ U-1。
- **`[race+0x94/0x98]`（DNAM）の実行時解決の実装**（formID→form ポインタの fixup 手順）→ U-2。
- **「頂点色/マテリアル/シェーダ定数」への packed color 分解**（本関数群には無い）→ U-3。
- **`[0xB33A98]+0x3C`（グローバル eyes/テクスチャ リスト）の構築元** → U-4。
- **`FUN_005c50a0` / `FUN_005c3e10`（前提チェック）の非空リスト時の厳密分岐**（本裁定は「範囲外処理は無い」までで、前提条件の全条件は未網羅）→ U-5。

### 参照（capstone 実読）

- 関数: `FUN_005cdef0`（tick 同期）, `FUN_005c5b00`（Style apply）, `FUN_005c9980`（Eyes apply）, `FUN_005c5f00`（HairColor apply）, `FUN_005c5c30`（HairColor 合成）, `FUN_005c50a0`/`FUN_005c3e10`（前提）, `FUN_005c7ba0`（リスト再構築）, `FUN_005c4920`/`FUN_005c9770`（gender 変更）, `FUN_005cda30`/`FUN_005c6ea0`（race 変更）, `FUN_00519d20`/`FUN_0051fe80`/`FUN_0051fe90`/`FUN_0051ffd0`/`FUN_0051ed80`（述語）, `FUN_0052b490`/`FUN_0052d800`（RACE DNAM）, `FUN_00429b20`（type 0x23 ctor）。
- データ: `0xA3BA80..0xA3BC78`（form type 名）, `0xB333C4`（player 取得）, `0xB33A98`（グローバル）, `0xA549D8`（"Characters\\Eyes\\EyeDefault.dds"）, `0xB39330`/`0xB38FB8`/`0xB38F88`/`0xB38F90`/`0xB38F70`（tile 名 GameSetting）。

---

## 追補（R4 追加解析）

- 目的: `0x23` が HAIR 分類器でない（§7）ことを前提に、(1) 0 件カウントが HAIR/EYES をどう分類したか、(2) `0x23` ガードの意味、(3) EYES 側に同型ガードがあるか、を実測で確定する。
- probe: `D:\re\v666_18.py`（ESM 署名→型 index・再集計）, `v666_19.py`（ガード本体・47 呼出元・EYES）, `v666_20.py`（`0x4DB6B0`/`0x9832E6`/兄弟ガード）, `v666_21.py`（`[+0x870]` 再導出領域）。出力 `v666_18_out.txt`〜`v666_21_out.txt`。すべて **EXIT=0**。
- 参照は既存と同じ `0xXXXXXX [capstone]` / `[ESM]`。

### A. form type 値の実 dump（EYES=8 / HAIR=7 の確認）

`0xA3BC88 - idx*8` を 8 B 文字列で読む `[確定(命令)]`。

| idx | 名前 | アドレス | raw |
|---:|---|---|---|
| 7 | `HAIR` | `0x00A3BC50` | `b'HAIR'` |
| 8 | `EYES` | `0x00A3BC48` | `b'EYES'` |
| 9 | `RACE` | `0x00A3BC40` | `b'RACE'` |
| 35 | `NPC_` | `0x00A3BB70` | `b'NPC_'` |

- `mov byte [reg+4], imm` の直接ストアは `imm=0x07` が **0 件**、`imm=0x08` が **0 件**、`imm=0x23` が **2 件**（`0x429B48`/`0x52734B`、`v666_18` §2）`[確定(命令)]`。HAIR/EYES の型バイトは即値ストアではなくローダ経由で書かれる。型名テーブルが正準。

### B. 0 件カウントの HAIR/EYES 判定（ファイル:行）

旧 probe は **ESM レコード署名**で判定しており、`0x23` も型値 7/8 も使っていない `[確定(ESM)]`。

| ファイル:行 | 内容 |
|---|---|
| `probe_race_counts.py:94` | `if rtype in (b"HAIR", b"EYES", b"RACE"):` |
| `probe_race_counts.py:97` | `if rtype == b"HAIR":` |
| `probe_race_counts.py:101` | `elif rtype == b"EYES":` |
| `probe_race_counts.py:135` | `hres = [f for f in r["hnam"] if f in hair]` |
| `probe_race_counts.py:136` | `male = ... (hair[f] & 1) and not (hair[f] & 2)` |
| `probe_race_counts.py:137` | `female = ... (hair[f] & 1) and not (hair[f] & 4)` |
| `v666_12.py:58` | `if kind != "record" or rtype not in (b"HAIR", b"EYES"):` |
| `v666_12.py:72` | `(hair if rtype == b"HAIR" else eyes).append(rec)` |

- 両スクリプトにリテラル `0x23`・`== 7`・`form_type` は存在しない（`v666_18.py` が assert）。
- 署名 → EXE 型 index の対応は `HAIR→7` / `EYES→8` で一致（`v666_18.py` が assert）。したがって「署名で数えた 57/13」と「型 index 7/8 で数えた 57/13」は同値（`v666_18` §4/§5）。**0 件カウントは `0x23` に依存していない。**

### C. 再実行数字（署名判定のまま、EXE の DATA 意味論で集計）`[確定(ESM)]`

ESM 実測: `HAIR=57` / `EYES=13` / `RACE=15` / `NPC_=2482`（全 1,167,017 レコード、`v666_18` §4）。

| race (formID) | HNAM | male | female |
|---|---|---:|---:|
| Imperial `0x000907` | 18 | 12 | 13 |
| Redguard `0x000D43` | 20 | 15 | 16 |
| DarkSeducer `0x01208E` | 15 | 9 | 13 |
| GoldenSaint `0x01208F` | 14 | 8 | 13 |
| Orc `0x0191C0` | 10 | 6 | 6 |
| DarkElf `0x0191C1` | 22 | 18 | 13 |
| HighElf `0x019204` | 22 | 18 | 13 |
| Khajiit `0x0223C7` | 9 | 5 | 4 |
| WoodElf `0x0223C8` | 22 | 18 | 13 |
| Breton `0x0224FC` | 18 | 12 | 13 |
| Nord `0x0224FD` | 18 | 13 | 14 |
| Argonian `0x023FE9` | 6 | 4 | 4 |
| Dremora `0x038010` | 3 | 0 | 0 |
| Sheogorath `0x05308E` | 0 | 0 | 0 |
| VampireRace `0x000019` | 0 | 0 | 0 |

| race (formID) | ENAM | eyes |
|---|---|---:|
| Imperial `0x000907` | 3 | 3 |
| Redguard `0x000D43` | 3 | 3 |
| Orc `0x0191C0` | 1 | 1 |
| DarkElf `0x0191C1` | 2 | 1 |
| HighElf `0x019204` | 3 | 3 |
| Khajiit `0x0223C7` | 1 | 1 |
| WoodElf `0x0223C8` | 4 | 3 |
| Breton `0x0224FC` | 4 | 3 |
| Nord `0x0224FD` | 4 | 3 |
| Argonian `0x023FE9` | 1 | 1 |
| DarkSeducer `0x01208E` | 1 | 0 |
| GoldenSaint `0x01208F` | 1 | 0 |
| Dremora `0x038010` | 1 | 0 |
| VampireRace `0x000019` | 1 | 0 |
| Sheogorath `0x05308E` | 0 | 0 |

- **HAIR が 0 件になる race**: `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3 だが全件 usable=0）/ `Sheogorath 0x05308E`（HNAM=0）。
- **EYES の usable が 0 になる race**: `VampireRace 0x000019`（ENAM=1, DATA bit0=0）/ `DarkSeducer 0x01208E`（1, 0）/ `GoldenSaint 0x01208F`（1, 0）/ `Dremora 0x038010`（1, 0）/ `Sheogorath 0x05308E`（0）。
- 数値は `D:\re\race_counts_210.md` と一致（全 15 行で同値）。

### D. ガード `FUN_00519d20` の両側（全命令）`[確定(命令)]`

```text
00519d20  80 79 04 23        cmp   byte ptr [ecx + 4], 0x23
00519d24  75 08              jne   0x519d2e
00519d26  0f b6 41 28        movzx eax, byte ptr [ecx + 0x28]
00519d2a  83 e0 01           and   eax, 1
00519d2d  c3                 ret
00519d2e  83 c8 ff           or    eax, 0xffffffff
00519d31  c3                 ret
```

- 側 A（`[ecx+4]==0x23`）= `[ecx+0x28]&1`（NPC_ の性別ビット）。側 B（`!=0x23`）= `-1`。
- **両側とも `[+0x870]` を触らない**。関数全体の `op_str` は `byte ptr [ecx + 4], 0x23` / `byte ptr [ecx + 0x28]` / `0xffffffff` のみ（`v666_19` §1 が assert）。
- `.text` の `[reg+0x870]` は 16 件で、内訳は chargen 帯 12 件（`0x5C4BC2`〜`0x5CE53C`）＋ `0x769C61`/`0x7DB84D`/`0x7E7001`/`0x808B06`。後半 3 件は `[esp+0x870]`（スタック）で、actor フィールドではない。**ガード内（`0x519D20..0x519D31`）には 1 件も無い**（`v666_19` §2）。

### E. 呼出元 47 件の 2 経路（Player actor / NPC_ ベース）`[確定(命令)]`

- **Player actor 経路**: `[0xB333C4]` → `vt[0x170]()` の戻りをそのまま `ecx` に置く。
  - `0x5C4963` / `0x5C497C`（`FUN_005c4920`、`0x5C4949 mov ecx,[0xB333C4]` → `0x5C4957 call edx` → `0x5C4961 mov ecx,ebp`）
  - `0x5C6EE3` / `0x5C6EFC`（`FUN_005c6ea0`、`0x5C6EC9` から同経路）
  - `0x5C8D44` / `0x5C8D57` / `0x5C90B1`（`FUN_005c7ba0`。`[esp+0x18]` は `0x5C7BDF mov [esp+0x18],eax` で同経路の戻りを保存）
- **NPC_ ベース経路**: 型 `0x23` を確認してから（または lookup 戻りをそのまま）`ecx` に置く。
  - `0x4355D7`: `0x4355C6 call 0x4DB6B0` → `0x4355CF cmp byte [eax+4],0x23` → `0x4355D5 mov ecx,eax`
  - `0x46942B` / `0x46948D` / `0x4694E4`: 同型（`0x4DB6B0` → `[eax+4]==0x23`）
  - `0x69059F` / `0x690940` / `0x690E09` / `0x69124B` / `0x691672`: `call 0x9832E6`（マップ風 lookup）の戻り
  - `0x48521A`: `0x48520C call 0x9832E6` の戻り
- **二重ガード**: 呼出元が `[eax+4]==0x23` を確認した後に `0x519D20` が同じ `[ecx+4]` を再確認する箇所がある（`0x4355CF` と `0x519D20`、`0x490204` 群と `0x519D20` 等）。ガードの否定側（`-1`）は「呼出元が型チェックを省いた lookup 戻り」用に残っている、と読める（意味の断定は U-6/U-7）。
- 補助関数: `0x4DB6B0` は内部で `vt[0x170]` の戻りの型を `0x20`/`0x18`/`0x12` と比較して戻りを決める（`0x4DB714`/`0x4DB726`/`0x4DB738`）。`0x9832E6` は `[ebp+8]`/`[ebp+0xc]` をキーに form を返す lookup（`0x9832F2`〜`0x98334B`）。

### F. `[+0x870]` の書き込みとガードの関係（`FUN_005c7ba0`）`[確定(命令)]`

`esi` = chargen オブジェクト（`0x5C7BCD mov esi,ecx`）。`[esp+0x18]` = Player actor（E 節）。`ebp` = race の hair リストのノード。

```text
5c84ca  mov  ecx, ebp
5c84cc  call 0x51fe80            ; usable?
5c84d3  je   0x5c85b8
5c84d9  mov  ecx, [esp+0x18]     ; actor
5c84dd  push ecx
5c84de  mov  ecx, ebp            ; hair
5c84e0  call 0x51ffd0            ; 0x519d20 経由の性別判定
5c84e5  test al, al
5c84e7  je   0x5c85b8
...
5c85ad  mov  [esi+0x870], ebx    ; actor->[0x1c8]==0 のとき 0
...
5c86a8  mov  edx, [esp+0x14]     ; 適格カウンタ
5c86ac  mov  [esi+0x870], edx    ; actor->[0x1c8]==ebp のとき index
...
5c86c4  call 0x51ffd0            ; 適格なら
5c86c9  test al, al
5c86cb  je   0x5c86d2
5c86cd  add  dword [esp+0x14], 1 ; カウンタ +1
```

- ガードは「カウンタを進めるか／最初の適格エントリか」に効くだけで、**書き込み先は常に同一オブジェクト `esi` の `[+0x870]`**。actor 側と record 側で別フィールドを見る分岐は無い。
- 非 NPC_（`-1`）では `FUN_0051ffd0` が 0 を返す（`0x52000F jne 0x52001f` → `bl=0`）。この場合カウンタは進まず、`0x5C86AC` の一致書き込みも起きない。
- 空リスト時は `0x5C86E7`（user6 ラベル空文字）→ `0x5C8751` 以降で min/max を 0/−1 にする（§10 の再確認）。

### G. EYES 側に同型ガードは無い `[確定(命令)]`

```text
0051ed80  8a 41 30   mov al, byte ptr [ecx + 0x30]
0051ed83  24 01      and al, 1
0051ed85  c3         ret
```

- `FUN_0051ed80` は 6 B。比較命令も呼出も無い。
- `callers_of(0x51ED80)` = `0x5C3EA6`（`FUN_005c3e10`）/ `0x5C7CFF` / `0x5C7E19`（`FUN_005c7ba0`）の 3 件のみ。いずれも `[+0x30]&1` をテストするだけで、`0x519D20` を呼ばない。
- `.text` に `cmp byte ptr [reg+4], 0x7` は **0 件**、`0x8` も **0 件**。`0x23` は **61 件**あるが、EYES 述語・EYES カウントループには 1 件も無い（`v666_19` §5d）。
- → EYES 側のガードは「同じ比較値でも、違う値でもなく、**存在しない**」。EYES は `race+0xA8` の要素を `[+0x30]&1` で数えるだけ。

### 判定（追補）

| 決定 | 答え | ラベル |
|---|---|---|
| HAIR/EYES の分類器 | `0x23` ではない。ESM 署名 `HAIR`/`EYES`（＝EXE 型値 7/8） | [確定(命令)]／[確定(ESM)] |
| 0 件カウントの再現性 | 署名判定で HAIR 57 / EYES 13、型 index 7/8 判定でも同値 | [確定(ESM)] |
| `0x23` ガードの意味 | 「obj が NPC_ 型か」。NPC_ なら性別ビット（0/1）、非 NPC_ なら -1 | [確定(命令)] |
| ガード両側の `[+0x870]` | どちらも触らない。書き込みは常に同一 chargen オブジェクト | [確定(命令)] |
| EYES 側の同型ガード | 無い（`FUN_0051ed80` は 6 B、型比較なし） | [確定(命令)] |

### 陰性対照（追補で訂正）

- **E（書き換え後）**: HAIR 0 と EYES 0 は別カウント。HAIR 0 は `VampireRace 0x000019`（HNAM=0）/ `Dremora 0x038010`（HNAM=3, usable 0）/ `Sheogorath 0x05308E`（HNAM=0）。EYES usable 0 は `VampireRace 0x000019`（ENAM=1）/ `DarkSeducer 0x01208E`（1）/ `GoldenSaint 0x01208F`（1）/ `Dremora 0x038010`（1）/ `Sheogorath 0x05308E`（0）。旧文の「VampireRace は ENAM=0」は誤り（ENAM=1、usable 0）。
- **0x23 を分類器にした場合の反証**: 型 index 35（`0x23`）で ESM を絞ると **HAIR 0 件 / NPC_ 2482 件**。型 index 7 で絞ると HAIR 57 件（`v666_18` §6 が assert）。旧 E の「EYES 側で分岐が反転」は、`0x23` が所有者（NPC_）の型ガードである以上成立しない。反証後は「EYES 経路は `0x519D20` を呼ばない（同型ガードが無い）」に置き換えた（G 節）。
- **C の追記**: `FUN_0051ffd0` の 3 値分岐は D 節に全命令を掲載。`-1` は不適格（0）であり、「性別が反転」ではない。

### 未確定（追補）

- **U-6**: `0x4DB6B0` の正確な役割。内部で `vt[0x170]` の戻りを型 `0x20`/`0x18`/`0x12` と比較する所まで確認。reference→base form の解決か、別の処理かは名称未確定 `[部分確定]`。
- **U-7**: `0x9832E6` のキー（`[ebp+8]`/`[ebp+0xc]`）と戻り form の型。呼出元で `0x23` を確認する箇所（`0x4355CF` 等）と確認しない箇所（`0x69059F` 等）が混在する理由は未確定 `[部分確定]`。
- **U-8**: `mov byte [reg+4], 7/8` が 0 件の理由（ローダが型テーブル index から型バイトを書く手順）。型テーブルが正準であることは確定だが、書き込み命令は未特定 `[未確定]`。
- **U-9**: 非 NPC_ 所有者（`-1` 経路）が実データでどの form か（CREA か、別か）。実機到達は未確認 `[未確定]`。
- **U-10**: `[+0x28]` bit4 の意味。`0x519D40` が `([ecx+0x28]>>4)&1` を返すゲッタ、`0x519D60` が `add ecx,0x24` 後の `[ecx+4]`（元 `[+0x28]`）bit4 を `or 0x10` / `and 0xffffffef` で set/clear するセッタ。用途は未確定 `[部分確定]`（並行ドラフト V-1 を統合）。

### 追補の probe と成果物

| probe | 出力 | 内容 |
|---|---|---|
| `v666_18.py` | `v666_18_out.txt` | 型テーブル dump / 署名→index / 0 件カウント行 / 再集計 / 陰性対照 |
| `v666_19.py` | `v666_19_out.txt` | ガード全命令 / `[+0x870]` 16 件 / 47 呼出元 / EYES 述語と 61 件の `0x23` |
| `v666_20.py` | `v666_20_out.txt` | `0x4DB6B0` / `0x9832E6` / 兄弟ガード `0x519D40`・`0x519D60` |
| `v666_21.py` | `v666_21_out.txt` | `FUN_005c7ba0` の `[+0x870]` 再導出領域 |

---

### 並行ドラフト（R4・統合済み）

- 注: この節は同一ファイルへの並行作業で先に追加されたドラフトを、重複する `##` 見出しを避けるため `###` に降格して保存したもの。当時の `v666_18.py` は本追補の `v666_18.py`（ESM 署名→型 index・再集計）で上書きされたため、ここの「`v666_18.py`」はそのままでは再現できない。**再現手順は本追補 §A〜§G（`v666_18.py`〜`v666_21.py`）を正とする。** この節の数値・アドレスは `v666_17_out.txt` と本追補の実測で裏取り済み（相違なし）。

#### 並行ドラフト §1 分類の再確認（0 件カウントに直撃）

**EYES の form type 値 = 8**。form type 名テーブルは `0xA3BC88` を `NONE=0` 起点に **降順**（address が 8 B 減るごとに index +1）で並ぶ。全 66 index（0..65）を dump（`v666_17.py`、EXIT=0）`[capstone]`:

| idx | name | addr | idx | name | addr | idx | name | addr |
|---|---|---|---|---|---|---|---|---|
| 0 | NONE | A3BC88 | 22 | CLOT | A3BBD8 | 44 | SNDG | A3BB28 |
| 1 | TES4 | A3BC80 | 23 | CONT | A3BBD0 | 45 | WTHR | A3BB20 |
| 2 | GRUP | A3BC78 | 24 | DOOR | A3BBC8 | 46 | CLMT | A3BB18 |
| 3 | GMST | A3BC70 | 25 | INGR | A3BBC0 | 47 | REGN | A3BB10 |
| 4 | GLOB | A3BC68 | 26 | LIGH | A3BBB8 | 48 | CELL | A3BB08 |
| 5 | CLAS | A3BC60 | 27 | MISC | A3BBB0 | 49 | REFR | A3BB00 |
| 6 | FACT | A3BC58 | 28 | STAT | A3BBA8 | 50 | ACHR | A3BAF8 |
| **7** | **HAIR** | A3BC50 | 29 | GRAS | A3BBA0 | 51 | ACRE | A3BAF0 |
| **8** | **EYES** | A3BC48 | 30 | TREE | A3BB98 | 52 | PGRD | A3BAE8 |
| **9** | **RACE** | A3BC40 | 31 | FLOR | A3BB90 | 53 | WRLD | A3BAE0 |
| 10 | SOUN | A3BC38 | 32 | FURN | A3BB88 | 54 | LAND | A3BAD8 |
| 11 | SKIL | A3BC30 | 33 | WEAP | A3BB80 | 55 | TLOD | A3BAD0 |
| 12 | MGEF | A3BC28 | 34 | AMMO | A3BB78 | 56 | ROAD | A3BAC8 |
| 13 | SCPT | A3BC20 | **35** | **NPC_** | A3BB70 | 57 | DIAL | A3BAC0 |
| 14 | LTEX | A3BC18 | 36 | CREA | A3BB68 | 58 | INFO | A3BAB8 |
| 15 | ENCH | A3BC10 | 37 | LVLC | A3BB60 | 59 | QUST | A3BAB0 |
| 16 | SPEL | A3BC08 | 38 | SLGM | A3BB58 | 60 | IDLE | A3BAA8 |
| 17 | BSGN | A3BC00 | 39 | KEYM | A3BB50 | 61 | PACK | A3BAA0 |
| 18 | ACTI | A3BBF8 | 40 | ALCH | A3BB48 | 62 | CSTY | A3BA98 |
| 19 | APPA | A3BBF0 | 41 | SBSP | A3BB40 | 63 | LSCR | A3BA90 |
| 20 | ARMO | A3BBE8 | 42 | SGST | A3BB38 | 64 | LVSP | A3BA88 |
| 21 | BOOK | A3BBE0 | 43 | LVLI | A3BB30 | 65 | ANIO | A3BA80 |

- 検算（assert）: `tab[7]==b"HAIR"`, `tab[8]==b"EYES"`, `tab[9]==b"RACE"`, `tab[35]==b"NPC_"`, `tab[2]==b"GRUP"`。`v666_17.py` で EXIT=0。
- **訂正**: §7 の「`0xA3BA80..0xA3BC78` が降順 enum」は範囲の起点が誤り。起点は `0xA3BC88`（NONE）、`0xA3BA80` は idx 65 = ANIO。EYES=8 の値自体は不変。

**0 件カウントのスクリプトと HAIR 判定**: `D:\re\probe_race_counts.py`。
- HAIR/EYES 判定は **ESM レコード署名**。該当行: **`probe_race_counts.py:94`** `if rtype in (b"HAIR", b"EYES", b"RACE"):`。
- DATA フラグ: `probe_race_counts.py:100`（HAIR `hair[formid]=val[0]`）/ `:104`（EYES `eyes[formid]=val[0]`）。
- race 別件数: `probe_race_counts.py:135-139`（HNAM/ENAM を DATA フラグで解決）。
- → **exe の型値 7/8 では判定していない。`0x23` も使っていない。** 分類は ESM 署名。したがって「`0x23` が分類器でない」ことは 0 件カウントに影響しない。

**再実行数字**（`v666_18.py`、署名分類を再現、assert ベース、EXIT=0）`[ESM]`: HAIR records=57 / EYES records=13 / RACE records=15。

| formID | EDID | HNAM | hres | male | fem | ENAM | eres | eyes |
|---|---|---|---|---|---|---|---|---|
| 0x000019 | VampireRace | 0 | 0 | 0 | 0 | 1 | 1 | 0 |
| 0x038010 | Dremora | 3 | 3 | 0 | 0 | 1 | 1 | 0 |
| 0x05308E | Sheogorath | 0 | 0 | 0 | 0 | 0 | 0 | 0 |
| 0x023FE9 | Argonian | 6 | 6 | 4 | 4 | 1 | 1 | 1 |
| 0x0223C7 | Khajiit | 9 | 9 | 5 | 4 | 1 | 1 | 1 |
| 0x0191C0 | Orc | 10 | 10 | 6 | 6 | 1 | 1 | 1 |
| 0x01208F | GoldenSaint | 14 | 14 | 8 | 13 | 1 | 1 | 0 |
| 0x01208E | DarkSeducer | 15 | 15 | 9 | 13 | 1 | 1 | 0 |
| 0x000907 | Imperial | 18 | 18 | 12 | 13 | 3 | 3 | 3 |
| 0x0224FC | Breton | 18 | 18 | 12 | 13 | 4 | 4 | 3 |
| 0x0224FD | Nord | 18 | 18 | 13 | 14 | 4 | 4 | 3 |
| 0x000D43 | Redguard | 20 | 20 | 15 | 16 | 3 | 3 | 3 |
| 0x0191C1 | DarkElf | 22 | 22 | 18 | 13 | 2 | 2 | 1 |
| 0x019204 | HighElf | 22 | 22 | 18 | 13 | 3 | 3 | 3 |
| 0x0223C8 | WoodElf | 22 | 22 | 18 | 13 | 4 | 4 | 3 |

0 件の race と formID（HNAM 解決後）:
- `Sheogorath 0x05308E`: HNAM=0（ENAM=0、eyes=0）。
- `VampireRace 0x000019`: HNAM=0（ENAM=1、eyes=0）。
- `Dremora 0x038010`: HNAM=3 だが適格 male=0 / female=0（ENAM=1、eyes=0）。
- assert: `Sheogorath HNAM=0` / `VampireRace HNAM=0` / `Dremora male=female=eyes=0` / `Argonian HNAM=6` / `WoodElf HNAM=22` / `hair=57, eyes=13`。EXIT=0。

#### 並行ドラフト §2 ガードの意味の書き直し

`FUN_00519d20`（`0x519D20`）完全形（`v666_17.py`）`[capstone]`:

```
0x519d20  cmp byte ptr [ecx + 4], 0x23
0x519d24  jne 0x519d2e
0x519d26  movzx eax, byte ptr [ecx + 0x28]
0x519d2a  and eax, 1
0x519d2d  ret
0x519d2e  or eax, 0xffffffff
0x519d31  ret
```

→ **NPC_（`[+4]==0x23`）なら `[+0x28]` bit0（性別）を返し、非 NPC_ なら -1 を返す性別ゲッタ**。HAIR/EYES の分類器ではない。`[+0x870]` は読み書きしない。

同アドレス帯の関連関数（`0x519D20` から 0x20 間隔で 3 つ並ぶ）:
- `0x519D40`: `cmp [ecx+4],0x23` → NPC_ なら `([ecx+0x28]>>4)&1`、else 0。**bit4 のゲッタ**。
- `0x519D60`: `cmp [ecx+4],0x23` → NPC_ なら `add ecx,0x24`（→ `[+0x28]`）の bit4 を `or 0x10` / `and ~0x10` で set/clear し vt[0x50] を呼ぶ**セッタ**。
- → **`[+0x28]` = NPC_ のフラグバイト**（bit0 = 性別、bit4 = フラグ）。HAIR の `[+0x48]`（bit0 usable / bit1 not-male / bit2 not-female）とは**別 form の別フィールド**。

**分岐の両側と `[+0x870]`**: `FUN_00519d20` の両 exit（NPC_ 側 = 性別、非 NPC_ 側 = -1）とも `[+0x870]` を触らない。`[+0x870]` を read/write するのは**呼出元**（§1 の 12 サイト: write `0x5C4BC2`/`0x5C5005`/`0x5C85AD`/`0x5C86AC`/`0x5CE53C`、read `0x5C5B8E`/`0x5C5BAA`/`0x5C888C`/`0x5C88A8`/`0x5CE532`）。ガードは「性別スロット `[race+gender*4+0x94]`（`FUN_0052b490`）のどちらを読むか」を決めるだけで、**actor 側/record 側で別フィールドを見ているわけではない**。

**Player が来る経路**: `mov ecx,[0xB333C4]`（player グローバル）→ `mov eax,[ecx]`（vtable）→ `call [eax+0x170]` → player actor（PlayerCharacter）。chargen 帯の vt[0x170] 呼出（`v666_18.py`）: `0x5C2968`/`0x5C2F51`/`0x5C30E5`/`0x5C3501`/`0x5C3E41`/`0x5C4951`/`0x5C50D7`/`0x5C5E17`/`0x5C6195`/`0x5C6362`/`0x5C6407`/`0x5C68A8`/`0x5C6B3C`/`0x5C6ED1`/`0x5C70FF`/`0x5C788B`/`0x5C7BD7`/`0x5C9215`/`0x5C97A1`/`0x5C9CAE`/`0x5C9D3F`/`0x5CA1AB`/`0x5CCC01`/`0x5CDA61`/`0x5CDF21`。この後 `call 0x519d20`（例 `0x5C4963`, `0x5C6EE3`, `0x5C8D44`）。

**NPC_（テンプレート record）が来る経路**: `FUN_00435580`（`0x4355C0`）は `call 0x4db6b0` の戻りを `cmp byte [eax+4],0x23; jne skip; mov ecx,eax; call 0x519d20`（`0x4355CF` → `0x4355D7`）でガードして呼ぶ。→ **NPC_ form（record を含む）にも同じガード**。`0x52CDBF`（`FUN_0052cd50`）は actor（`esi`）に対して呼ぶ。callers_of(0x519d20)=47 件、うち chargen 帯 7 件（`0x5C4963,0x5C497C,0x5C6EE3,0x5C6EFC,0x5C8D44,0x5C8D57,0x5C90B1`）。

**EYES 側に同型ガードがあるか**: 無い。`FUN_0051ed80`（`0x51ED80`、EYES 述語）は `mov al,[ecx+0x30]; and al,1; ret` の 3 命令のみで `cmp [reg+4],0x23` を**含まない**。callers_of(0x51ed80) = `0x5C3EA6`（`FUN_005c3e10` EYES 前提）/ `0x5C7CFF` / `0x5C7E19`（`FUN_005c7ba0` eyes ループ）で、いずれも `0x519d20` を呼ばない。→ EYES に性別ガードは無い。

**HAIR 側の性別分岐の実体**: `FUN_0051ffd0`（HAIR 適格述語）`[capstone]`:
```
0x520002  call 0x519d20            ; eax = gender (0=male / 1=female / -1=unknown)
0x520007  sub eax, 0 ; je 0x520017       ; gender==0 → test [esi+0x48], 0x2 (not-male)
0x52000c  sub eax, 1 ; jne 0x52001f      ; gender==1 → test [esi+0x48], 0x4 (not-female) / else skip
```
→ HAIR は `0x519d20` の性別で bit1/bit2 を選んで除外する。EYES には対応する分岐が無い（§9 を補強）。

#### 並行ドラフト §3 陰性対照 E の書き換え（0x23 前提の反証）

旧 陰性対照 C / E は「`0x23` 比較の有無で HAIR/EYES が反転する」という枠組みを含んでいたが、**`0x23` = NPC_（form type 35）であり、`0x519d20` は NPC_ の性別ゲッタ**である。この前提は §7 / 追補 §2 で否定された。書き換え:

- **書き換え E（新）**: HAIR と EYES の 0 件は **ESM 署名分類**（`probe_race_counts.py:94` の `rtype in (b"HAIR", b"EYES")`）で別々に数えており、`0x23` は関与しない。両者の区別は (a) ESM レコード署名 `HAIR`/`EYES`、(b) 適格述語が読むフィールドが別（HAIR = `FUN_0051fe80` の `[+0x48]&1` と `FUN_0051ffd0` の `[+0x48]` bit1/bit2、EYES = `FUN_0051ed80` の `[+0x30]&1`）による。`0x519d20` の `0x23` 分岐は NPC_ 性別の取得であって分類ではない。→ HAIR の 0（`Sheogorath`/`VampireRace`/`Dremora` 適格0）と EYES の 0 は別カウントで混同しない、という結論は維持されるが、**根拠は `0x23` ではなく ESM 署名＋別フィールド**。
- **旧 C の「EYES 側で分岐が反転しない」**: `0x23` を分類器とみなしていた表現を撤回。正しくは「EYES 述語 `FUN_0051ed80` は `[+0x30]&1` のみで、HAIR の性別分岐（`FUN_0051ffd0` → `0x519d20`）に相当する分岐を持たない」。これは `0x23` の有無ではなく、述語が読むフィールドの違いによる。

#### 並行ドラフト §4 残る未確定（R4 追補で新規）

- **V-1**: `[+0x28]` bit4 の意味（`0x519D40` / `0x519D60` が扱う）。性別 bit0 以外の用途は未確定。
- **V-2**: `FUN_00435580` の `call 0x4db6b0` が返す form がテンプレート record か actor か（`[+4]==0x23` でガードされるため NPC_ であることは確定）。取得元の同定は未確定。
- **V-3**: `0x52CDBF`（`FUN_0052cd50`）の `esi` が actor か record か（外見構造体コピー経路の同定）は未確定。

#### 並行ドラフト 参照（capstone / ESM）

- 関数: `FUN_00519d20`（性別ゲッタ、0x23=NPC_ ガード）, `0x519D40`（bit4 ゲッタ）, `0x519D60`（bit4 セッタ）, `FUN_0051fe80`/`FUN_0051fe90`/`FUN_0051ffd0`（HAIR 述語）, `FUN_0051ed80`（EYES 述語）, `FUN_005c4920`/`FUN_005c6ea0`/`FUN_005c7ba0`（chargen 帯の性別取得）, `FUN_00435580`（NPC_ record 経路）, `FUN_0052cd50`（actor 経路）, `FUN_0052b490`（`[race+gender*4+0x94]`）。
- データ: form type 名テーブル `0xA3BC88`（NONE=0）… `0xA3BA80`（ANIO=65）; `0xB333C4`（player グローバル）。
- probe: `D:\re\v666_17.py`（enum dump + guard 逆アセンブル）, `v666_18.py`（ESM 再カウント + 非 chargen 呼出元）。両者 EXIT=0。出力 `v666_17_out.txt` / `v666_18_out.txt`。

---

## 追補2（v670 による 行1 / 行3 の条件解消・2026-12-02）

- v670（`tmp/re/v670_hair_list_build.md`）で判定表の条件付き 2 行が閉じた。
- **行1（生添字）**: `FUN_005c7ba0` が `0x5C8811 add edx,-1` で **max = 適格件数 − 1** を供給（min=0）。UI の wrap（min=0 / max=件数−1）が生添字を担保する、を命令で確認。→ **[確定(命令)]**
- **行3（常時描画・0/−1 縮退）**: 0 件時は空分岐 `0x5C86E7` → `0x5C8751` で **min=0 / max=−1 を供給**（skip も隠蔽もしない）。→ **[確定(命令)]**
- 追加確定（v670）: 弾くビット順 = **bit0(usable, `0x51fe80`) → bit1(not-male)/bit2(not-female)（`0x51ffd0`）**、bit4 不使用。性別の出所 = `0x519d20(actor)`=`[actor+4]==0x23`(NPC_)→`[actor+0x28]&1`。リスト並び = **ESM HNAM 記載順（sort しない）**。寿命 = RACE 所有キャッシュ（race 変更で再構築しない）。EYES = `[+0x30]&1` のみ（性別なし）＋ ENAM 空時の `EyeDefault` グローバルフォールバック（HAIR に無い）。
- **v670 の訂正**: 依頼文の「フィルタを持たないリスト構築（race リスト `FUN_005c7ba0` 等）」は誤り。`FUN_005c7ba0` は無フィルタではなく `[race+0x70]&1`(playable) の 1 ビットのみ。無フィルタは HNAM ローダ `0x52DA89`。
- → **判定表（固定）の 4 行はすべて `[確定(命令)]` に到達**（行1/行3 の条件が解消）。

---

## 追補3（HAIR フラグのビット極性の確定・2026-12-02）

- probe: `D:\re\v666_22.py`（出力 `D:\re\out\v666_22.txt`）。`.text` を線形逆アセンブルし `[+reg+0x48]` を全列挙。
- 目的: v670 の「bit0=usable / bit1・bit2=性別 / bit4 不使用」と port の現行解釈の食い違いを、命令で決着する。

### 1. `test al,3` の語義（v670 U-2 の決着）`[確定(命令)]`

HNAM ローダ `0x52DA89`（`FUN_0052d800` の差分テーブル slot）:

```text
52da89  mov  eax, [edi + 0x254]   ; サブレコード残長
52da8f  test al, 3                ; len & 3
52da91  mov  [ebp - 0x14], eax
52da94  jne  0x52dd4c             ; 4 の倍数でなければ skip
52da9a  shr  eax, 2               ; count = len / 4
```

- `test al,3` は **(サブレコード長 mod 4) の検査**（formID = 4 B の個数にする前段）。**フラグビットの同時判定ではない**。
- → **usable と性別は独立**（bit0 と bit1 を同時に test していない）。

### 2. 極性の確定 `[確定(命令)]`

```text
0051fe80  mov  al, [ecx + 0x48]   ; FUN_0051fe80
0051fe83  and  al, 1              ; → bit0
0051fe85  ret

0051fe90  movzx eax, [ecx + 0x48] ; FUN_0051fe90
0051fe94  shr  eax, 3
0051fe97  and  al, 1              ; → bit3（Hair Color ラベル分岐）

00519d20  cmp  byte [ecx+4], 0x23 ; FUN_00519d20 = NPC_ ガード
00519d24  jne  0x519d2e
00519d26  movzx eax, byte [ecx+0x28]
00519d2a  and  eax, 1             ; 0=male / 1=female
00519d2e  or   eax, 0xffffffff    ; 非 NPC_ は -1

00520002  call 0x519d20           ; FUN_0051ffd0
00520007  sub  eax, 0
0052000a  je   0x520017           ; gender == 0 (male)
0052000c  sub  eax, 1
0052000f  jne  0x52001f           ; != 1 (-1) → 不適格（bl=0）
00520011  test byte [esi+0x48], 4 ; female → bit2
00520017  test byte [esi+0x48], 2 ; male   → bit1
0052001b  jne  0x52001f           ; ビットが立っていれば不適格
0052001d  mov  bl, 1
```

| bit | 意味 | 読む命令 |
|---|---|---|
| 0 (0x01) | usable | `FUN_0051fe80`: `and al,1` |
| 1 (0x02) | **not-male**（male では立っていれば不適格） | `0x520017 test [esi+0x48],2` |
| 2 (0x04) | **not-female**（female では立っていれば不適格） | `0x520011 test [esi+0x48],4` |
| 3 (0x08) | 別用途（Hair Color ラベル） | `FUN_0051fe90`: `shr eax,3; and al,1` |
| 4 (0x10) 以上 | **不使用** | — |

- → **male は bit1、female は bit2** を弾く。bit1 = not-male、bit2 = not-female。

### 3. bit4 不使用の証明 `[確定(命令)]`

- `.text` の `[+reg+0x48]` 参照 **113 件**を列挙（`v666_22.py`）。
- うち `test`/`and` で imm が **`0x10`（bit4）/ `0x20`（bit5）のものは 0 件**。
- `[+0x48]` のバイト即値テストは **`0x520011`（0x04）と `0x520017`（0x02）の 2 件のみ**（`v670` §7 と一致）。
- → **bit4 は HAIR/EYES 経路で読まれない**。

### 4. 現行 port との一致 `[確定(命令)]`

- `app/src/main/cpp/assets/esm_reader.cpp:3226-3228` は `&0x01u`(usable) / `&0x02u`(not-male) / `&0x04u`(not-female) で、**本追補の極性と一致**（git `8bf6cf4f` の導入時点から同値）。
- 食い違っていたのは**コメント 2 か所**（`esm_reader.cpp:3215-3220` / `race_sex_panel.cpp:156` の "bit1 usable / bit2 not male / bit4 not female"）。→ 追補3 で **bit0/1/2 へ訂正済み**。
- fixture `make_fixture_esm.py:124-126`（0x01/0x02/0x04）と期待値 `maleHairCount==3 / femaleHairCount==2`（`race_decode_tests.cpp:343-346`）も整合。
- → **実装・fixture の修正箇所は無い**（コメントのみ既訂正）。

### 5. 陰性対照（追補3）

- **bit0 のみ（bit1=bit2=0）**: `FUN_0051ffd0` が male/female 双方で 1 → 両方に数える。fixture `hair(0x40,0x01)` が male/female 双方に寄与。
- **bit0+bit1（`0x41,0x03`）**: male は `0x520017 test 0x02` が立つ → 不適格、female は `0x520011 test 0x04` が 0 → 適格。→ female のみ。
- **bit0+bit2（`0x42/0x44,0x05`）**: male のみ。
- **bit0 無し（`0x43,0x00`）**: `0x5C84CC call 0x51FE80` → 0 で `0x5C84D3 je 0x5C85B8` → `FUN_0051ffd0` に到達せず、どちらの性別でも数えない。
- **`FUN_0051fe80` を通らない適格経路は無い**: `0x5C84CA`（bit0）→ `0x5C84E0`（性別）は直列で、bit0 は性別判定で再評価されない。

### 6. 実 ESM による独立検証（実機値と一致）`[確定(ESM)]`

- probe: `/mnt/d/re/v666_23.py`（port コード・fixture を使わず `D:/re/Oblivion.esm` を直接 parse。RACE/HAIR/EYES を再帰走査）。
- 再帰構文の注意: **Oblivion.esm の TES4 ヘッダは 20 B**（24 B ではない）。TES4 レコード = 20 B ヘッダ + 744 B data。`GRUP` = 20 B ヘッダ + 子。GRUP サイズはヘッダ込み。
- 極性 bit0/1/2 で再計算した結果（`v666_23.py` 出力）:

| race | HNAM | male | female | ENAM | eyes |
|---|---:|---:|---:|---:|---:|
| Argonian | 6 | 4 | 4 | 1 | 1 |
| WoodElf | 22 | 18 | 13 | 4 | 3 |
| Khajiit | 9 | 5 | 4 | 1 | 1 |
| Imperial | 18 | 12 | 13 | 3 | 3 |

- **実機値**（`docs/evidence/210/device.md`、commit `3781af05`）: Argonian Style 男女 4 / Eyes 1、WoodElf Style 男 18 女 13 / Eyes 3、Khajiit 女 4 男 5 / Eyes 1。
- → **独立再計算 = 実機値**（port コードも fixture も経由しない）。**bit0=usable / bit1=not-male / bit2=not-female を実データが支持**。
- **fixture の導出**（`make_fixture_esm.py:124-126`）: `hair(0x40,0x01)`=bit0 → 男女両方、`hair(0x41,0x03)`=bit0+bit1 → female のみ、`hair(0x42,0x05)`/`hair(0x44,0x05)`=bit0+bit2 → male のみ、`hair(0x43,0x00)`=除外。→ **male 3（0x40/0x42/0x44）/ female 2（0x40/0x41）**。`race_decode_tests.cpp:343-346` の期待値と一致。
- **原典の食い違い**: `TODO.md` の `#210` 項（v638 由来）は性別ビットを **bit2/bit4** と記載。実際のバイトは `0x520017 test [esi+0x48],2`（bit1）/ `0x520011 test [esi+0x48],4`（bit2）＝ **bit1/bit2**。v638 の「bit2/bit4」は誤記（port のコメントも同系統）。→ 追補3 が正。
