id: v759
title: v759 — `0x57E7C0` の外側ループ（毎フレーム性の決着）
claim: 判定語 [確定(命令)] / [部分確定] / [未確定]。「知り方」は散文内のみ。
status: confirmed
kind: 確定
targets: 0x57E7C0, 0x582100, 0xb06b16, 0xb3a6e0, 0x579e00, 0x582360, 0x5799AA, 0x579f6c, 0x581cc0, 0x579ec4, 0x5821cc, 0x5821f0
evidence: 確定(命令), 確定(データ), 部分確定, 未確定
created: 2026-12-08
split: none
claims:
  - {target: 0x57E7C0, status: hypothesis, text: "# v759 — `0x57E7C0` の外側ループ（毎フレーム性の決着）"}
  - {target: 0x57E7C0, status: hypothesis, text: "- 対象: `0x57E7C0`（tile の `+0x5c`(z) 更新）の呼び出し元 3 件 `0x5799AA` / `0x582100` / `0x582360` の外側 **2 段**、およびフレームゲート。"}
  - {target: 0x400000, status: hypothesis, text: "- 対象バイナリ: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`。"}
  - {target: 0x57e7c0, status: hypothesis, text: "- `grep 'call.*0x57e7c0'` → **3 件のみ**: `0x5799aa` / `0x582100` / `0x582360`。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` は `.rdata`/`.data` 内の関数ポインタ表・vtable に **現れない**（全セクション 4 バイト走査で 0 件）→ **直接 call のみ**。`[確定(命令)]`"}
  - {target: 0x5799aa, status: hypothesis, text: "| `0x5799aa` | `FUN_579970` (`0x579970`–`0x579ad1`) | `0x494d17` in `FUN_4949e0` (`0x4949e0`–`0x494e87`) |"}
  - {target: 0x582100, status: hypothesis, text: "| `0x582100` | `FUN_581cc0` (`0x581cc0`–`0x582153`) | `0x5821cc` in `FUN_582160` (`0x582160`–`0x5821e5`) |"}
  - {target: 0x582360, status: hypothesis, text: "| `0x582360` | `FUN_5821f0` (`0x5821f0`–`0x583c2b`) | `0x579ec4` in `FUN_579cf0` (`0x579cf0`–`0x579f7e`) |"}
  - {target: 0x494d17, status: hypothesis, text: "- `FUN_579970` の直接 caller は `0x494d17` **1 件のみ**。`FUN_581cc0` は `0x5821cc` **1 件のみ**。`FUN_5821f0` は `0x579ec4` / `0x5abb2d` / `0x5b8f91` の 3 件（所属は `FUN_579cf0` / `FUN_5ab980` / `FUN_5b8dc0`）。`[確定(命令)]`"}
  - {target: 0xb3a6e0, status: hypothesis, text: "- すべて `ecx` = singleton（`ds:0xb3a6e0`、`FUN_582160` の戻り）を渡す thiscall。`0x57E7C0` は `[this+0x1c]` → `[[this+0x1c]+0x24]` を辿る。`[確定(命令)]`"}
  - {target: 0x582360, status: hypothesis, text: "### 2. site C（`0x582360`）の外側 = 実在するフレームループ"}
  - {target: 0x579deb, status: hypothesis, text: "`FUN_579cf0` の本体（`0x579deb`–`0x579f78`）:"}
  - {target: 0xb131fc, status: hypothesis, text: "579cfd: mov BYTE PTR ds:0xb131fc,0xff      ; ループ状態を 0xff に"}
  - {target: 0xa28264, status: hypothesis, text: "579dec: mov ebx,ds:0xa28264                ; DispatchMessageA"}
  - {target: 0xa2826c, status: hypothesis, text: "579df3: mov esi,ds:0xa2826c                ; PeekMessageA"}
  - {target: 0xa28268, status: hypothesis, text: "579dfa: mov edi,ds:0xa28268                ; TranslateMessage"}
  - {target: 0x20, status: hypothesis, text: "579e00: <loop top> ... lea eax,[esp+0x20]; push eax"}
  - {target: 0x579e35, status: hypothesis, text: "...        (MSG が尽きるまで Translate/Dispatch: 0x579e35 / 0x579e3c)"}
  - {target: 0x5821f0, status: hypothesis, text: "579ec4: call 0x5821f0                      ; ★ site C の外側"}
  - {target: 0xb131fc, status: hypothesis, text: "579f65: mov al,ds:0xb131fc"}
  - {target: 0xff, status: hypothesis, text: "579f6a: cmp al,0xff"}
  - {target: 0x579e00, status: hypothesis, text: "579f6c: je 0x579e00                        ; ★ 後方分岐（do-while）"}
  - {target: 0x579f6c, status: hypothesis, text: "- `0x579f6c je 0x579e00` は **後方分岐**。本体は `do { メッセージポンプ; 更新（`0x5821f0` 含む）; } while ([0xb131fc]==0xff)` の**明示的な反復ループ**。`[確定(命令)]`"}
  - {target: 0xa2826c, status: hypothesis, text: "- 各反復の先頭で `PeekMessageA`/`TranslateMessage`/`DispatchMessageA`（IAT `0xa2826c`/`0xa28268`/`0xa28264`、import 解決で確認）を回す = **反復境界がフレーム境界**。`[確定(命令)]`"}
  - {target: 0x579ec4, status: hypothesis, text: "- `0x579ec4`（`FUN_5821f0` 呼び出し）はループ本体 `0x579e00`–`0x579f6c` の**内側**。`[確定(命令)]`"}
  - {target: 0x8, status: hypothesis, text: "582317: mov al,BYTE PTR [esi+0x8]   ; menu 状態"}
  - {target: 0x2, status: hypothesis, text: "58231a: cmp al,0x2"}
  - {target: 0x582326, status: hypothesis, text: "58231c: je 0x582326"}
  - {target: 0x5, status: hypothesis, text: "58231e: cmp al,0x5"}
  - {target: 0x58372f, status: hypothesis, text: "582320: jne 0x58372f                ; 2/5 以外はブロック外へ"}
  - {target: 0x1c, status: hypothesis, text: "58233a: mov edx,[esi+0x1c]"}
  - {target: 0x24, status: hypothesis, text: "58233d: mov eax,[edx+0x24]"}
  - {target: 0x18, status: hypothesis, text: "582340: and WORD PTR [eax+0x18],0xfffe   ; node フラグ bit0 をクリア"}
  - {target: 0x57e7c0, status: hypothesis, text: "582360: call 0x57e7c0               ; ★ site C"}
  - {target: 0x57E7C0, status: hypothesis, text: "- site C の `0x57E7C0` 呼び出しは **`[singleton+0x8] ∈ {2,5}` のときだけ**実行される。ループ自体は毎反復だが、呼び出しは状態でゲートされる。`[確定(命令)]`"}
  - {target: 0x582100, status: hypothesis, text: "### 4. site B（`0x582100`）の外側 = singleton の遅延生成（1 回のみ）"}
  - {target: 0x14, status: hypothesis, text: "582180: cmp BYTE PTR [esp+0x14],0x0   ; 引数1（生成フラグ）"}
  - {target: 0xb3a6e0, status: hypothesis, text: "582185: mov eax,ds:0xb3a6e0            ; 既存 singleton"}
  - {target: 0x5821d6, status: hypothesis, text: "58218a: je 0x5821d6                    ; 引数1==0 なら既存を返す"}
  - {target: 0x5821d6, status: hypothesis, text: "58218e: jne 0x5821d6                   ; 既に有れば返す"}
  - {target: 0x134, status: hypothesis, text: "582190: push 0x134; call 0x401f00      ; operator new(0x134)"}
  - {target: 0x5802b0, status: hypothesis, text: "5821af: call 0x5802b0                  ; 構築（ctor、vtable 未設定）"}
  - {target: 0xb3a6e0, status: hypothesis, text: "5821c7: mov ds:0xb3a6e0,eax            ; singleton 確定"}
  - {target: 0x581cc0, status: hypothesis, text: "5821cc: call 0x581cc0                  ; ★ site B の外側（init）"}
  - {target: 0xb3a6e0, status: hypothesis, text: "- `ds:0xb3a6e0` が **null かつ 生成フラグ!=0 のときだけ** `0x581cc0` が走る。以後 `ds:0xb3a6e0` は非 null なので再入しない（この global への書込みは `0x5821c7` のみ）。`[確定(命令)]`"}
  - {target: 0x582100, status: hypothesis, text: "- → **site B（`0x582100`）は生成時の 1 回だけ。毎フレームではない**。`[確定(命令)]`"}
  - {target: 0x581cc0, status: hypothesis, text: "- `0x581cc0` 末尾で node の translate を初期化し（`0x5820c6`/`0x5820cd`/`0x5820d8` で `+0x54/58/5c`）、`0x582100 call 0x57e7c0` の直後に `or WORD PTR [eax+0x18],1`（`0x58210b`）。初期配置用。`[確定(命令)]`"}
  - {target: 0x5799aa, status: hypothesis, text: "### 5. site A（`0x5799aa`）の外側 = MessageHandler の更新ハンドラ"}
  - {target: 0xc, status: hypothesis, text: "`FUN_4949e0`（`ret 0xc`、3 引数）:"}
  - {target: 0xb06b16, status: hypothesis, text: "494a24: cmp BYTE PTR ds:0xb06b16,0x0   ; 更新フラグ（入口ゲート）"}
  - {target: 0x494e0b, status: hypothesis, text: "494a2b: je 0x494e0b                     ; 0 なら本体を飛ばす"}
  - {target: 0xb06b16, status: hypothesis, text: "...  494a67: mov BYTE PTR ds:0xb06b16,0x0   ; 本体でクリア"}
  - {target: 0xa2826c, status: hypothesis, text: "494b0a: mov ebx,ds:0xa2826c             ; PeekMessageA"}
  - {target: 0xa28268, status: hypothesis, text: "494b10: mov ebp,ds:0xa28268             ; TranslateMessage"}
  - {target: 0xa28264, status: hypothesis, text: "494b50: call DWORD PTR ds:0xa28264      ; DispatchMessageA"}
  - {target: 0x5791a0, status: hypothesis, text: "494d0a: call 0x5791a0"}
  - {target: 0xff, status: hypothesis, text: "494d13: cmp al,0xff"}
  - {target: 0x494d27, status: hypothesis, text: "494d15: jne 0x494d27"}
  - {target: 0x579970, status: hypothesis, text: "494d17: call 0x579970                   ; ★ site A"}
  - {target: 0xb06b16, status: hypothesis, text: "494e02: mov BYTE PTR ds:0xb06b16,0x1"}
  - {target: 0xc, status: hypothesis, text: "494e6d: ret 0xc"}
  - {target: 0xb06b16, status: hypothesis, text: "- `FUN_4949e0` も **PeekMessageA/Ttranslate/Dispatch のポンプ**を持つ更新ハンドラ。site A は `[0xb06b16]!=0` かつ `al==0xff` のときだけ。`[確定(命令)]`"}
  - {target: 0x4949e0, status: hypothesis, text: "- `FUN_4949e0` は直接 caller 無し（vtable 経由）。PE 走査で `0x4949e0` の 4 バイト値は `.rdata` VA `0xa3da2c` の **1 箇所のみ**。`0xa3da08` は RTTI **`.?AVMessageHandler@@`** の vtable で、`[9]=0x4949e0`、`[8]=0x4943b0` / `[7]=0x4943e0` が `call DWORD PTR [vtbl+0x24]`（=vtable[9]）で本関数を呼ぶ。`[確定(命令)]`"}
  - {target: 0xa3da08, status: hypothesis, text: "- `0xa3da08` を object に書き込むのは `0x4946c6 mov DWORD PTR [ebx],0xa3da08`。`[確定(命令)]`"}
  - {target: 0x582100, status: hypothesis, text: "- `0x582100` 直後の `0x58210b or WORD PTR [eax+0x18],0x1`: `eax = [[singleton+0x1c]+0x24]`。**node のフラグ語（16bit, `+0x18`）の bit0 を立てる**。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "- `0x57E7C0` 自身がその入口 `0x57E7F3` で同じ bit0 を**クリア**する（`and WORD PTR [eax+0x18],0xfffe`、`eax=[[this+0x1c]+0x24]`）。site C も呼ぶ直前にクリア（`0x582340`）。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "- → bit0 は **node の局所変換（`+0x54/58/5c`）を書き換えたことを示す dirty マーク**（「書き換えた→再評価せよ」）で、`+0x5c` を書く関数が入口でクリア・書込後にセットする pair。bit0 をテストして子更新の要否を決める Gamebryo 側コードが実在する（`test BYTE PTR [reg+0x18],0x1` が `.text` に 91 箇所、例 `0x40788a`/`0x407896`）。`[部分確定]`（フラグ語全体の意味体系は未読）"}
  - {target: 0x8, status: hypothesis, text: "- **呼び出し自体のフレームゲート**は上記 bit0 ではなく **menu 状態**: site C = `[singleton+0x8]∈{2,5}`、site A = `[0xb06b16]!=0` かつ `al==0xff`、site B = 生成 1 回。`[確定(命令)]`"}
  - {target: 0xb3a6e0, status: hypothesis, text: "- singleton `ds:0xb3a6e0`（0x134 B）は `0x5802b0`（ctor、vtable 未設定）＋ `FUN_581cc0`（init）で構築。`[確定(命令)]`"}
  - {target: 0xa69110, status: hypothesis, text: "- RTTI 直読（COL→TypeDescriptor）: `0xa69110`=`.?AVTileImage@@`、`0xa6aec4`=`.?AVTileText@@`（render `0x592390` は vtable[2]）、`0xa69138`=`.?AVTileRect@@`、`0xa6909c`=`.?AV?$NiTList@PAVValue@Tile@@@@`、`0xa690ac`=`.?AV?$NiTList@PAVTile@@@@`。`0xa3da08`=`.?AVMessageHandler@@`。`[確定(データ)]`"}
  - {target: 0x581810, status: hypothesis, text: "- `FUN_581cc0` は TileImage（`0x581810`, vtable `0xa69110`）を `[singleton+0x1c]` に、TileRect（0x44 B, `0x581d30` で vtable `0xa69138`）を `[singleton+0x68]` に格納。`[確定(命令)]`"}
  - {target: 0x57E7C0, status: hypothesis, text: "- → `0x57E7C0` が動かす `[tile+0x1c]` は **TileImage 系のノード**（v740/v746 の「tile の NiNode」と整合）。`[部分確定]`"}
  - {target: 0x582360, status: hypothesis, text: "| 2-1 site C（`0x582360`）は毎フレームか | **毎フレーム相当**。`FUN_579cf0` の do-while（`0x579E00`↔`0x579F6C`）内で、各反復が PeekMessageA ポンプ | `[確定(命令)]` |"}
  - {target: 0x582100, status: hypothesis, text: "| 2-2 site B（`0x582100`）は毎フレームか | **いいえ**。singleton 遅延生成の **1 回のみ** | `[確定(命令)]` |"}
  - {target: 0x5799aa, status: hypothesis, text: "| 2-3 site A（`0x5799aa`）は毎フレームか | MessageHandler のポンプ型更新ハンドラ内。level-2 では per-frame を確定できない | `[部分確定]` |"}
  - {target: 0x8, status: hypothesis, text: "| 3-1 site C のゲート | `[singleton+0x8] ∈ {2,5}`（`0x582317`–`0x582326`） | `[確定(命令)]` |"}
  - {target: 0xb06b16, status: hypothesis, text: "| 3-2 site A のゲート | `[0xb06b16]!=0`（`0x494a24`）かつ `al==0xff`（`0x494d13`） | `[確定(命令)]` |"}
  - {target: 0xb3a6e0, status: hypothesis, text: "| 3-3 site B のゲート | `ds:0xb3a6e0==null` かつ 生成フラグ!=0（`0x582180`–`0x5821cc`） | `[確定(命令)]` |"}
  - {target: 0x18, status: hypothesis, text: "| 4 `or WORD [node+0x18],1` の意味 | node フラグ語 bit0 の dirty マーク（`0x57E7C0` が入口でクリア・書込後にセット） | `[部分確定]` |"}
  - {target: 0x57E7C0, status: hypothesis, text: "**総合**: `0x57E7C0` は **UI 更新ループの各反復（＝毎フレーム相当）で呼ばれる**（site C が実在ループ内・`[確定(命令)]`）。ただし **無条件の毎フレームではなく menu 状態でゲート**され、site B は生成時 1 回のみ。→ 「毎フレーム相当（メニュー/HUD 更新が回っている間の各フレーム、状態 2/5 等でゲート）」が結論。`[部分確定]`"}
  - {target: 0x579e00, status: hypothesis, text: "- **「毎フレーム」の到達経路（site C）**: `FUN_579cf0` のループ本体 `0x579e00` →（`0x579e28 call esi`=PeekMessageA ポンプ）→ `0x579ec4 call 0x5821f0` → `0x582360 call 0x57e7c0`。後方分岐 `0x579f6c je 0x579e00` が反復を閉じる（原文 `0f 84 8e fe ff ff`）。"}
  - {target: 0x5821cc, status: hypothesis, text: "- **「毎フレームでない」の根拠（site B）**: `0x5821cc call 0x581cc0` は `test eax,eax; jne 0x5821d6`（既存なら飛ぶ）の null 判定内にあり、`ds:0xb3a6e0` は `0x5821c7` でしか書かれない ⇒ 2 回目以降は到達しない。"}
  - {target: 0x582320, status: hypothesis, text: "- **「状態ゲート」の根拠（site C）**: `0x582320 jne 0x58372f` が `al∉{2,5}` をブロック外へ落とす。呼び元のループは毎反復でも、`0x582360` は状態 2/5 でのみ。"}
  - {target: 0x57E7F3, status: hypothesis, text: "- **フラグ pair の根拠**: `0x57E7F3 and WORD [eax+0x18],0xfffe`（`0x57E7C0` 入口クリア）と `0x58210B or WORD [eax+0x18],0x1`（site B 書込後セット）が同一 node（`[[singleton+0x1c]+0x24]`）。"}
  - {target: 0x494d17, status: hypothesis, text: "- `FUN_4949e0`（site A の level-2）が**毎フレーム呼ばれるか**。MessageHandler vtable[9] の上位 caller（ループ）は未読。→ per-frame 断定には x32dbg（`0x494d17` ブレーク）実測が要る。"}
  - {target: 0x45cc29, status: hypothesis, text: "- `FUN_579cf0` の 3 caller（`FUN_45c9c0` / `FUN_45dbc0` / `FUN_66ff10`）が「毎フレーム」か「コマンド起動」か。`FUN_45c9c0@0x45cc29` は `[0xb33b00+0x18]` の `0x10000` フラグを立てて呼び、戻り後 `cmp al,2` する形（モーダル起動に見える）。→ `[未確定]`"}
  - {target: 0xb06b16, status: hypothesis, text: "- `ds:0xb06b16`（site A ゲート）の初期値と、`0xb06b16` を 1 にする契機（書込みは本関数内の 2 箇所のみ）。"}
  - {target: 0x18, status: hypothesis, text: "- node フラグ語（`+0x18`）16bit のビット体系と、bit0 の正確な名称（`.?AV…@@` に相当する NiAVObject フラグ名は文字列に存在せず）。"}
  - {target: 0x5abb2d, status: hypothesis, text: "- `0x5abb2d` / `0x5b8f91`（`FUN_5821f0` の他 2 caller）の外側ループ（`FUN_5ab980` / `FUN_5b8dc0`、両者 caller 無し=vtable 経由）は未読。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- v759（本便）: `0x57E7C0` の `call` 3 件 → 所属関数 → level-2 呼び元を objdump 実読。site C が `FUN_579cf0` の do-while（`0x579E00`↔`0x579F6C`、各反復 PeekMessageA）内にあることを確定。site B を singleton 遅延生成 1 回と確定。site A を MessageHandler vtable[9] のポンプ型ハンドラと同定（per-frame は未確定）。RTTI で TileImage/TileText/TileRect/MessageHandler を同定。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- **結論: `0x57E7C0`（tile `+0x5c` 更新）は UI 更新ループの各反復（毎フレーム相当）で呼ばれる。ただし menu 状態（site C は `[singleton+0x8]∈{2,5}`）でゲートされ、singleton 生成時の site B は 1 回のみ。`or WORD [node+0x18],1` は node 変換の dirty マーク。**"}
値表: claims.tsv#42036-42126, targets.tsv

# v759 — `0x57E7C0` の外側ループ（毎フレーム性の決着）

- 対象: `0x57E7C0`（tile の `+0x5c`(z) 更新）の呼び出し元 3 件 `0x5799AA` / `0x582100` / `0x582360` の外側 **2 段**、およびフレームゲート。
- 手段: `objdump_text.txt` 実読（`/mnt/d/re/objdump_text.txt`、objdump アドレスは絶対 VA）。zword `function_at` は補助（`partial` のため関数境界・caller は objdump 正）。PE ヘッダ / RTTI（COL → TypeDescriptor）を直読。
- 対象バイナリ: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`。
- 判定語 `[確定(命令)]` / `[部分確定]` / `[未確定]`。「知り方」は散文内のみ。

---

## 事実

### 0. 呼び出し元 3 件の確認

- `grep 'call.*0x57e7c0'` → **3 件のみ**: `0x5799aa` / `0x582100` / `0x582360`。
- `0x57E7C0` は `.rdata`/`.data` 内の関数ポインタ表・vtable に **現れない**（全セクション 4 バイト走査で 0 件）→ **直接 call のみ**。`[確定(命令)]`

### 1. 所属関数（level 1）とその呼び元（level 2）

| 呼び出し元 | 所属関数（範囲） | 呼び元（level 2） |
|---|---|---|
| `0x5799aa` | `FUN_579970` (`0x579970`–`0x579ad1`) | `0x494d17` in `FUN_4949e0` (`0x4949e0`–`0x494e87`) |
| `0x582100` | `FUN_581cc0` (`0x581cc0`–`0x582153`) | `0x5821cc` in `FUN_582160` (`0x582160`–`0x5821e5`) |
| `0x582360` | `FUN_5821f0` (`0x5821f0`–`0x583c2b`) | `0x579ec4` in `FUN_579cf0` (`0x579cf0`–`0x579f7e`) |

- `FUN_579970` の直接 caller は `0x494d17` **1 件のみ**。`FUN_581cc0` は `0x5821cc` **1 件のみ**。`FUN_5821f0` は `0x579ec4` / `0x5abb2d` / `0x5b8f91` の 3 件（所属は `FUN_579cf0` / `FUN_5ab980` / `FUN_5b8dc0`）。`[確定(命令)]`
- すべて `ecx` = singleton（`ds:0xb3a6e0`、`FUN_582160` の戻り）を渡す thiscall。`0x57E7C0` は `[this+0x1c]` → `[[this+0x1c]+0x24]` を辿る。`[確定(命令)]`

### 2. site C（`0x582360`）の外側 = 実在するフレームループ

`FUN_579cf0` の本体（`0x579deb`–`0x579f78`）:

```
579cfd: mov BYTE PTR ds:0xb131fc,0xff      ; ループ状態を 0xff に
579deb: push ebx
579dec: mov ebx,ds:0xa28264                ; DispatchMessageA
579df3: mov esi,ds:0xa2826c                ; PeekMessageA
579dfa: mov edi,ds:0xa28268                ; TranslateMessage
579e00: <loop top> ... lea eax,[esp+0x20]; push eax
579e28: call esi                           ; PeekMessageA
...        (MSG が尽きるまで Translate/Dispatch: 0x579e35 / 0x579e3c)
579e51: ...
579ec4: call 0x5821f0                      ; ★ site C の外側
579f65: mov al,ds:0xb131fc
579f6a: cmp al,0xff
579f6c: je 0x579e00                        ; ★ 後方分岐（do-while）
579f78: ret
```

- `0x579f6c je 0x579e00` は **後方分岐**。本体は `do { メッセージポンプ; 更新（`0x5821f0` 含む）; } while ([0xb131fc]==0xff)` の**明示的な反復ループ**。`[確定(命令)]`
- 各反復の先頭で `PeekMessageA`/`TranslateMessage`/`DispatchMessageA`（IAT `0xa2826c`/`0xa28268`/`0xa28264`、import 解決で確認）を回す = **反復境界がフレーム境界**。`[確定(命令)]`
- `0x579ec4`（`FUN_5821f0` 呼び出し）はループ本体 `0x579e00`–`0x579f6c` の**内側**。`[確定(命令)]`
- → **site C はループ各反復（＝毎フレーム相当）で到達する**。`[確定(命令)]`

### 3. site C のフレームゲート（`FUN_5821f0` 内）

```
582317: mov al,BYTE PTR [esi+0x8]   ; menu 状態
58231a: cmp al,0x2
58231c: je 0x582326
58231e: cmp al,0x5
582320: jne 0x58372f                ; 2/5 以外はブロック外へ
58233a: mov edx,[esi+0x1c]
58233d: mov eax,[edx+0x24]
582340: and WORD PTR [eax+0x18],0xfffe   ; node フラグ bit0 をクリア
58235e: mov ecx,esi
582360: call 0x57e7c0               ; ★ site C
```

- site C の `0x57E7C0` 呼び出しは **`[singleton+0x8] ∈ {2,5}` のときだけ**実行される。ループ自体は毎反復だが、呼び出しは状態でゲートされる。`[確定(命令)]`

### 4. site B（`0x582100`）の外側 = singleton の遅延生成（1 回のみ）

`FUN_582160`（singleton getter、直接 caller 多数）:

```
582180: cmp BYTE PTR [esp+0x14],0x0   ; 引数1（生成フラグ）
582185: mov eax,ds:0xb3a6e0            ; 既存 singleton
58218a: je 0x5821d6                    ; 引数1==0 なら既存を返す
58218c: test eax,eax
58218e: jne 0x5821d6                   ; 既に有れば返す
582190: push 0x134; call 0x401f00      ; operator new(0x134)
5821af: call 0x5802b0                  ; 構築（ctor、vtable 未設定）
5821c7: mov ds:0xb3a6e0,eax            ; singleton 確定
5821cc: call 0x581cc0                  ; ★ site B の外側（init）
```

- `ds:0xb3a6e0` が **null かつ 生成フラグ!=0 のときだけ** `0x581cc0` が走る。以後 `ds:0xb3a6e0` は非 null なので再入しない（この global への書込みは `0x5821c7` のみ）。`[確定(命令)]`
- → **site B（`0x582100`）は生成時の 1 回だけ。毎フレームではない**。`[確定(命令)]`
- `0x581cc0` 末尾で node の translate を初期化し（`0x5820c6`/`0x5820cd`/`0x5820d8` で `+0x54/58/5c`）、`0x582100 call 0x57e7c0` の直後に `or WORD PTR [eax+0x18],1`（`0x58210b`）。初期配置用。`[確定(命令)]`

### 5. site A（`0x5799aa`）の外側 = MessageHandler の更新ハンドラ

`FUN_4949e0`（`ret 0xc`、3 引数）:

```
494a24: cmp BYTE PTR ds:0xb06b16,0x0   ; 更新フラグ（入口ゲート）
494a2b: je 0x494e0b                     ; 0 なら本体を飛ばす
...  494a67: mov BYTE PTR ds:0xb06b16,0x0   ; 本体でクリア
494b0a: mov ebx,ds:0xa2826c             ; PeekMessageA
494b10: mov ebp,ds:0xa28268             ; TranslateMessage
494b3e: call ebx                        ; PeekMessageA
494b49: call ebp                        ; TranslateMessage
494b50: call DWORD PTR ds:0xa28264      ; DispatchMessageA
494d0a: call 0x5791a0
494d13: cmp al,0xff
494d15: jne 0x494d27
494d17: call 0x579970                   ; ★ site A
494e02: mov BYTE PTR ds:0xb06b16,0x1
494e6d: ret 0xc
```

- `FUN_4949e0` も **PeekMessageA/Ttranslate/Dispatch のポンプ**を持つ更新ハンドラ。site A は `[0xb06b16]!=0` かつ `al==0xff` のときだけ。`[確定(命令)]`
- `FUN_4949e0` は直接 caller 無し（vtable 経由）。PE 走査で `0x4949e0` の 4 バイト値は `.rdata` VA `0xa3da2c` の **1 箇所のみ**。`0xa3da08` は RTTI **`.?AVMessageHandler@@`** の vtable で、`[9]=0x4949e0`、`[8]=0x4943b0` / `[7]=0x4943e0` が `call DWORD PTR [vtbl+0x24]`（=vtable[9]）で本関数を呼ぶ。`[確定(命令)]`
- `0xa3da08` を object に書き込むのは `0x4946c6 mov DWORD PTR [ebx],0xa3da08`。`[確定(命令)]`
- → site A は MessageHandler のポンプ型更新ハンドラ内。**per-frame 性は level-2 では確定しない**（ハンドラ自体が毎フレーム呼ばれるかは未読）。`[部分確定]`

### 6. フレームゲート（更新フラグ）の正体

- `0x582100` 直後の `0x58210b or WORD PTR [eax+0x18],0x1`: `eax = [[singleton+0x1c]+0x24]`。**node のフラグ語（16bit, `+0x18`）の bit0 を立てる**。`[確定(命令)]`
- `0x57E7C0` 自身がその入口 `0x57E7F3` で同じ bit0 を**クリア**する（`and WORD PTR [eax+0x18],0xfffe`、`eax=[[this+0x1c]+0x24]`）。site C も呼ぶ直前にクリア（`0x582340`）。`[確定(命令)]`
- → bit0 は **node の局所変換（`+0x54/58/5c`）を書き換えたことを示す dirty マーク**（「書き換えた→再評価せよ」）で、`+0x5c` を書く関数が入口でクリア・書込後にセットする pair。bit0 をテストして子更新の要否を決める Gamebryo 側コードが実在する（`test BYTE PTR [reg+0x18],0x1` が `.text` に 91 箇所、例 `0x40788a`/`0x407896`）。`[部分確定]`（フラグ語全体の意味体系は未読）
- **呼び出し自体のフレームゲート**は上記 bit0 ではなく **menu 状態**: site C = `[singleton+0x8]∈{2,5}`、site A = `[0xb06b16]!=0` かつ `al==0xff`、site B = 生成 1 回。`[確定(命令)]`

### 7. 対象オブジェクトの同定（補助）

- singleton `ds:0xb3a6e0`（0x134 B）は `0x5802b0`（ctor、vtable 未設定）＋ `FUN_581cc0`（init）で構築。`[確定(命令)]`
- RTTI 直読（COL→TypeDescriptor）: `0xa69110`=`.?AVTileImage@@`、`0xa6aec4`=`.?AVTileText@@`（render `0x592390` は vtable[2]）、`0xa69138`=`.?AVTileRect@@`、`0xa6909c`=`.?AV?$NiTList@PAVValue@Tile@@@@`、`0xa690ac`=`.?AV?$NiTList@PAVTile@@@@`。`0xa3da08`=`.?AVMessageHandler@@`。`[確定(データ)]`
- `FUN_581cc0` は TileImage（`0x581810`, vtable `0xa69110`）を `[singleton+0x1c]` に、TileRect（0x44 B, `0x581d30` で vtable `0xa69138`）を `[singleton+0x68]` に格納。`[確定(命令)]`
- → `0x57E7C0` が動かす `[tile+0x1c]` は **TileImage 系のノード**（v740/v746 の「tile の NiNode」と整合）。`[部分確定]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 呼び出し元 3 件の所属関数 | `FUN_579970` / `FUN_581cc0` / `FUN_5821f0` | `[確定(命令)]` |
| 2-1 site C（`0x582360`）は毎フレームか | **毎フレーム相当**。`FUN_579cf0` の do-while（`0x579E00`↔`0x579F6C`）内で、各反復が PeekMessageA ポンプ | `[確定(命令)]` |
| 2-2 site B（`0x582100`）は毎フレームか | **いいえ**。singleton 遅延生成の **1 回のみ** | `[確定(命令)]` |
| 2-3 site A（`0x5799aa`）は毎フレームか | MessageHandler のポンプ型更新ハンドラ内。level-2 では per-frame を確定できない | `[部分確定]` |
| 3-1 site C のゲート | `[singleton+0x8] ∈ {2,5}`（`0x582317`–`0x582326`） | `[確定(命令)]` |
| 3-2 site A のゲート | `[0xb06b16]!=0`（`0x494a24`）かつ `al==0xff`（`0x494d13`） | `[確定(命令)]` |
| 3-3 site B のゲート | `ds:0xb3a6e0==null` かつ 生成フラグ!=0（`0x582180`–`0x5821cc`） | `[確定(命令)]` |
| 4 `or WORD [node+0x18],1` の意味 | node フラグ語 bit0 の dirty マーク（`0x57E7C0` が入口でクリア・書込後にセット） | `[部分確定]` |

**総合**: `0x57E7C0` は **UI 更新ループの各反復（＝毎フレーム相当）で呼ばれる**（site C が実在ループ内・`[確定(命令)]`）。ただし **無条件の毎フレームではなく menu 状態でゲート**され、site B は生成時 1 回のみ。→ 「毎フレーム相当（メニュー/HUD 更新が回っている間の各フレーム、状態 2/5 等でゲート）」が結論。`[部分確定]`

---

## 陰性対照

- **「毎フレーム」の到達経路（site C）**: `FUN_579cf0` のループ本体 `0x579e00` →（`0x579e28 call esi`=PeekMessageA ポンプ）→ `0x579ec4 call 0x5821f0` → `0x582360 call 0x57e7c0`。後方分岐 `0x579f6c je 0x579e00` が反復を閉じる（原文 `0f 84 8e fe ff ff`）。
- **「毎フレームでない」の根拠（site B）**: `0x5821cc call 0x581cc0` は `test eax,eax; jne 0x5821d6`（既存なら飛ぶ）の null 判定内にあり、`ds:0xb3a6e0` は `0x5821c7` でしか書かれない ⇒ 2 回目以降は到達しない。
- **「状態ゲート」の根拠（site C）**: `0x582320 jne 0x58372f` が `al∉{2,5}` をブロック外へ落とす。呼び元のループは毎反復でも、`0x582360` は状態 2/5 でのみ。
- **フラグ pair の根拠**: `0x57E7F3 and WORD [eax+0x18],0xfffe`（`0x57E7C0` 入口クリア）と `0x58210B or WORD [eax+0x18],0x1`（site B 書込後セット）が同一 node（`[[singleton+0x1c]+0x24]`）。

---

## 未確認

- `FUN_4949e0`（site A の level-2）が**毎フレーム呼ばれるか**。MessageHandler vtable[9] の上位 caller（ループ）は未読。→ per-frame 断定には x32dbg（`0x494d17` ブレーク）実測が要る。
- `FUN_579cf0` の 3 caller（`FUN_45c9c0` / `FUN_45dbc0` / `FUN_66ff10`）が「毎フレーム」か「コマンド起動」か。`FUN_45c9c0@0x45cc29` は `[0xb33b00+0x18]` の `0x10000` フラグを立てて呼び、戻り後 `cmp al,2` する形（モーダル起動に見える）。→ `[未確定]`
- `ds:0xb06b16`（site A ゲート）の初期値と、`0xb06b16` を 1 にする契機（書込みは本関数内の 2 箇所のみ）。
- node フラグ語（`+0x18`）16bit のビット体系と、bit0 の正確な名称（`.?AV…@@` に相当する NiAVObject フラグ名は文字列に存在せず）。
- `0x5abb2d` / `0x5b8f91`（`FUN_5821f0` の他 2 caller）の外側ループ（`FUN_5ab980` / `FUN_5b8dc0`、両者 caller 無し=vtable 経由）は未読。

---

## 来歴

- v747: 呼び出し元 3 件と「毎フレーム性」を `[部分確定]`（外側ループ未読）として残した。
- v759（本便）: `0x57E7C0` の `call` 3 件 → 所属関数 → level-2 呼び元を objdump 実読。site C が `FUN_579cf0` の do-while（`0x579E00`↔`0x579F6C`、各反復 PeekMessageA）内にあることを確定。site B を singleton 遅延生成 1 回と確定。site A を MessageHandler vtable[9] のポンプ型ハンドラと同定（per-frame は未確定）。RTTI で TileImage/TileText/TileRect/MessageHandler を同定。
- **結論: `0x57E7C0`（tile `+0x5c` 更新）は UI 更新ループの各反復（毎フレーム相当）で呼ばれる。ただし menu 状態（site C は `[singleton+0x8]∈{2,5}`）でゲートされ、singleton 生成時の site B は 1 回のみ。`or WORD [node+0x18],1` は node 変換の dirty マーク。**
