id: v1051
title: v1051 — #284/T1 Player[+0x1C] は TESNPC*（FormID 7）で ACBS level 初期値 1、setter は起動 0x40680E と NPC_ ローダ 0x5284FF の 2 件
claim: Player[+0x1C] の正体は TESNPC*（baseForm、FormID 7、EDID Player、ACBS flags=0/level=1/calcMin=1/calcMax=0）。getter 0x4D9B40 は vtable slot +0x170 共通で、書込は起動 0x4067F4→0x40680E と NPC_ ローダ末尾 0x5284FF の 2 件のみ。レベルアップ FUN_0066C3E0 と script SetLevel 0x1133 は FUN_00467270 で Player base の ACBS level を書き換える。chargen 系関数に level 書込は無く、原版初期値 1 は port の playerLevel 既定 1 と一致する。
status: confirmed
kind: 確定
targets: 0x4d9b40, 0x6c5420, 0x467344, 0x66c3e0, 0x50cd30, 0x4677f0
evidence: 確定(命令), 確定(データ), 確定(コード), 未確認
created: 2026-12-31
split: none
claims:
  - {target: 0x4d9b40, status: confirmed, text: "Player[+0x1C] は TESNPC* (TESObjectREFR::baseForm)。Player ctor 0x66A740 の vtable 0xA73A0C の slot +0x170 (0xA73B7C) は 0x4D9B40 = mov eax,[ecx+0x1C]; ret。起動時 0x4067F4 で FUN_0046B250(7) (FormID 7 ルックアップ) → 0x4067FD __RTDynamicCast(..., .?AVTESForm@@ @0xB02F9C, .?AVTESNPC@@ @0xB02FB4, 0) → 0x406802 ecx=[0xB333C4] → 0x40680E call FUN_006C5420 が [Player+0x1C] に TESNPC* を格納する。`[確定(命令)]`"}
  - {target: 0x6c5420, status: confirmed, text: "FUN_006C5420 (0x6C5420) は mov eax,[esp+4]; mov [ecx+0x1C],eax; ret 4 の汎用 +0x1C セッター。.text の call 0x6C5420 15 件のうち ecx=[0xB333C4] (Player) は 2 件: 起動 0x40680E と NPC_ ローダ FUN_00527E40 末尾 0x5284FF。後者は [esi+0xC]==7 (refID=7) かつ Player!=0 かつ Player vt+0x170()==0 のときだけ [Player+0x1C]=esi を実行する。DAT_00b333c4+0x1C への直接ストアは decompiled に 0 件。`[確定(命令)]`"}
  - {target: 0x467344, status: confirmed, text: "Player base TESNPC の ACBS level は 1 から始まる。(1) Oblivion.esm の FormID 0x00000007 NPC_ は EDID 'Player' / FULL 'Bendu Olo' / ACBS flags=0 (bit7=0) / level=1 / calcMin=1 / calcMax=0。(2) NPC_ ローダ 0x52836d-0x528385 が ACBS 16B を object+0x28 へ生コピーするので object+0x32 (base+0xE)=1。(3) TESActorBaseData ctor FUN_00467320 は 0x467344 で word[eax+0xE]=1 を設定し、FUN_0051E560 が object+0x24 で呼ぶ。`[確定(命令)][確定(データ)]`"}
  - {target: 0x66c3e0, status: confirmed, text: "レベルアップ処理 FUN_0066C3E0 は ecx=Player (FUN_005AC6A0 経由、0x5AC71D mov ecx,[0xB333C4] → 0x5AC724 call) で実行され、0x66C459/0x66C471 の FUN_005E02E0(Player,0) (vt+0x170 = Player[+0x1C] の TESNPC*) → +0x24 の TESActorBaseData に対し、FUN_004677F0 で現在 level を読み add ax,1 して FUN_00467270 で word[+0xE] へ書き戻す。call 0x467270 は .text 全体で 3 件 (0x50AB6A DuplicateNPCStats、0x50CE09 SetLevel、0x66C47B level-up) のみ。`[確定(命令)]`"}
  - {target: 0x50cd30, status: confirmed, text: "script opcode 0x1133 は SetLevel (テーブル 0xB0F8D0=0x50CD30、名前ポインタ 0xB0F8B8→0xA4E2E4 'SetLevel'、opid 0xB0F8C0=0x1133)。FUN_0050CD30 は FUN_00467270 で対象 base の level を書き (0x50CE09)、level 引数 != 0 なら TESActorBaseData+4 flags に bit7 を |=0x80 する (0x50CE37 mov ebx,0x80 / 0x50CE44 or [esi+4],ebx、Player にも適用)。calcMin(base+0x10)/calcMax(base+0x12) の設定は対象 != Player のみ (0x50CE58)。v448 の 'or [reg+4],0x80 即値形 0 hits' に反例ではなく、レジスタ経由の OR 形が存在する。`[確定(命令)]`"}
  - {target: 0x4677f0, status: confirmed, text: "chargen 時点の Player base (FormID 7) は ACBS flags bit7=0 / level=1 であり、chargen 系関数 (FUN_005CA010 / FUN_005C28F0 / FUN_005DCF20 / FUN_00678D90) に TESActorBaseData level 書込・FUN_00467270/FUN_0066C3E0/FUN_0050CD30 呼出は無い。よって chargen 中に FUN_004677F0 が bit7=1 の NPC/CREA を処理するときは Player vt+0x170→TESNPC 7 の +0x32=1 を加算し、Player base 自身 (bit7=0) は raw 1 を返す。現行 port の Player::playerLevel 既定 1 (player.h:102、player.cpp:116-130) と chargen 設定 1 (renderer.cpp:1265) は原版の初期値と一致し T1 の加算元に使える (SetLevel/レベルアップ/セーブ復元との同期が条件)。`[確定(命令)][確定(コード)]`"}
値表: claims.tsv#5914-5919, targets.tsv

# v1051 — #284/T1 Player[+0x1C] identity と ACBS level 初期化

計測日: 2026-12-31。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
対象 ESM: `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）。
詳細解析: `/tmp/opencode/analysis/284_t1_player1c.md`（414 行）。

## 1. Player[+0x1C] の正体

- `0x4D9B40` = `mov eax,[ecx+0x1C]; ret` は Player ctor `0x66A740` の vtable `0xA73A0C` の slot `+0x170`（`0xA73B7C`）。返すのは `TESObjectREFR::baseForm` = `TESNPC*`。
- 起動 `0x4067F4` で `FUN_0046B250(7)`（FormID 7）→ `0x4067FD __RTDynamicCast(.?AVTESForm@@ @0xB02F9C → .?AVTESNPC@@ @0xB02FB4)` → `0x40680E call FUN_006C5420` が格納。
- `FUN_006C5420` は `mov [ecx+0x1C],eax; ret 4`。call 15 件中 Player 宛ては `0x40680E` と NPC_ ローダ末尾 `0x5284FF` の 2 件のみ。直接ストアは 0 件。

## 2. Player base TESNPC（FormID 7）の ACBS

- ESM 実測: FormID `0x00000007` は `EDID Player`、FULL `"Bendu Olo"`、ACBS `flags=0`（bit7=0）/ `level=1` / `calcMin=1` / `calcMax=0`。
- ローダ `0x52836d-0x528385` が ACBS 16B を object+0x28 へ生コピーし `object+0x32=1`。ctor `0x467344` も既定 `word[+0xE]=1`。
- `FUN_004677F0` は bit7=1 の NPC/CREA について `[Player+0x1C]` の TESNPC の `+0x32=1` を加算する。Player base 自身は bit7=0 なので raw 1。

## 3. level 更新経路

- レベルアップ `FUN_0066C3E0`（ecx=Player、`0x5AC71D`）が `0x66C45E/0x66C471` で `FUN_005E02E0(Player,0)` → `+0x24` を `FUN_004677F0` で読み `add ax,1` → `FUN_00467270` で書戻す。
- script opcode `0x1133` = `SetLevel`（`FUN_0050CD30`）も `FUN_00467270` で書き（`0x50CE09`）、level!=0 なら flags bit7 を `or [esi+4],0x80`（`0x50CE37/0x50CE44`、Player にも適用）。calcMin/calcMax 設定は非 Player のみ（`0x50CE58`）。
- `FUN_00467270` の call は `.text` 全体で 3 件（`0x50AB6A` DuplicateNPCStats、`0x50CE09` SetLevel、`0x66C47B` level-up）。
- chargen 系関数 `FUN_005CA010` / `FUN_005C28F0` / `FUN_005DCF20` / `FUN_00678D90` に level 書込・上記 3 関数の呼出は無い。
- port: `Player::playerLevel` 既定 1（`player.h:102`）、`levelUp`/`setLevel`（`player.cpp:116-130`）、chargen 設定 1（`renderer.cpp:1265`）。原版の初期値 1 と一致し T1 の加算元に使える（SetLevel/レベルアップ/セーブ復元との同期が条件）。

## 4. 未確認

- セーブロード時の `Player[+0x1C]` 再設定経路と FormID 7 ACBS level のセーブ復元。
- chargen 中に script `SetLevel` が走る可能性、chargen が base の flags/ACBS を書き換える全経路。
- `0x4D9B40` を含む vtable 10 件のうち RTTI 名未取得の 3 件、`SetLevel` の `FUN_004FAE80` 引数解決、`FUN_0065D4A0/0x65D4C0` の対象。
