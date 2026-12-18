id: v944
title: v944 — PACK 状態機械（PKDT 型分布 / +0x11D 状態遷移 / 状態 5 生成 / 中断・再開 / 優先順位）
claim: 2. 0x569020 から到達する状態値と遷移条件を命令で追う（状態値の全数・遷移元/遷移先・判定に使うフラグ/時間/距離・プロセス状態 +0x11D の関係）。
status: confirmed
kind: 確定
targets: 0x11D, 0x569020, 0x120, 0x654f10, 0x655bf0, 0x650030, 0x124, 0x136, 0x649340, 0x655590, 0x654d00, 0x656c90
evidence: 確定(命令), 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x11D, status: hypothesis, text: "# v944 — PACK 状態機械（PKDT 型分布 / +0x11D 状態遷移 / 状態 5 生成 / 中断・再開 / 優先順位）"}
  - {target: 0x569020, status: hypothesis, text: "2. `0x569020` から到達する状態値と遷移条件を命令で追う（状態値の全数・遷移元/遷移先・判定に使うフラグ/時間/距離・プロセス状態 `+0x11D` の関係）。"}
  - {target: 0x569020, status: hypothesis, text: "3. 状態値 5 の生成条件と、そこに入るパッケージ型を確定する。`0x569020` が入口でない場合は正しい入口を書く。"}
  - {target: 0x569020, status: hypothesis, text: "- **[確定(命令)] `0x569020` は +0x11D 状態機械の入口ではない。** `0x569020` はパッケージ選択関数（PackageSelect）で、`grep -n '+0x11d]' /mnt/d/re/objdump_text.txt` の 41 ヒット中に `0x569020` 関数（`0x569020-0x569214`）内の参照は 0 件。状態バイト `+0x11D` を読むのは `0x629b70`（ゲート）・`0x64b090`（getter）・`0x650030`・`0x654d00`・`0x654f10`・`0x655590`・`0x655bf0`・`0x656c90`・`0x628240` など。"}
  - {target: 0x11d, status: refuted, text: "- **[確定(命令)] 状態バイト `[process+0x11d]` の全数は 0..10 の 11 値。** 16 超の定義状態なし（停止条件「状態値が 16 超」は非該当）。setter 呼出しの即値は 0..10 を全て含む（0..10 のうち 5 は `0x655011` / `0x655e95` / `0x655ea9` の 3 箇所のみ）。"}
  - {target: 0x655009, status: refuted, text: "- `0x655009: 6a 05 ...`（`0x655011: push 0x5` → `0x654d00` 呼出し、関数 `0x654f10` 内）"}
  - {target: 0x655e95, status: confirmed, text: "- `0x655e95: ... push 0x5`（`0x655e9f`、関数 `0x655bf0` 内）"}
  - {target: 0x655ea9, status: confirmed, text: "- `0x655ea9: ... push 0x5`（`0x655eb3`、関数 `0x655bf0` 内）"}
  - {target: 0xa71814, status: hypothesis, text: "- **[確定(命令)] 状態 5 に入るパッケージ型は PKDT type 21（GetUp from Chair/Bed）と type 23（Dis-mount Horse）。** どちらも ESM PACK に 0 件（7209 件中 type 0..11 のみ）。ESM 上は状態 5 到達不能で、ランタイム内部パッケージのみ到達し得る。実行経路は HighProcess (`0xa71814`) の action22（0x654f10）・action24（0x655bf0）と base (`0xa72684`) の action22 のみ。player (`0xa72d64`) の vtable は状態 getter `+0x36c=0x6f7070`（`xor eax,eax; ret`）・setter `+0x370=0x5e1850`（`ret 0x10`）で状態機械を持たず、`+0x560/+0x564` も別関数（0x6437b0/0x64abd0）である。"}
  - {target: 0x67b1e0, status: hypothesis, text: "- **[確定(命令)] 優先順位は PKID リストの先頭優先（first-match）。** `0x67b1e0` はノードを末尾へ append、`0x569020` はリスト先頭から `[node]` / `[node+4]` を順に走査し最初に条件成立したパッケージを返す（`0x5692d5 mov eax,edi`）。`0x569020` は優先度フィールドを読まない。"}
  - {target: 0xB12988, status: hypothesis, text: "type  name(0xB12988)        total  len8  len4"}
  - {target: 0x000029BD, status: hypothesis, text: "PACK 0x000029BD EDID=MS91MogensGangSitDefault pkdtlen=8 flags=0x1000 PLDT=(3,0,128) PTDT=(1,159838,0) PSDT=(255,255,0,255,0) CTDA=0"}
  - {target: 0x0000346E, status: hypothesis, text: "PACK 0x0000346E EDID=HonmundGatherIngredients pkdtlen=8 flags=0x0 PLDT=(0,13414,5000) PTDT=(1,210620,10) PSDT=(255,8,0,8,10) CTDA=3"}
  - {target: 0x00003476, status: hypothesis, text: "PACK 0x00003476 EDID=BrumaBurdRandomPatrol1 pkdtlen=4 flags=0x402 PLDT=None PTDT=(0,221935,100) PSDT=(255,255,0,255,2) CTDA=1"}
  - {target: 0x00000A01, status: hypothesis, text: "PACK 0x00000A01 EDID=GlarthirContactPlayer pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,20,580) PSDT=(255,255,0,255,3) CTDA=7"}
  - {target: 0x0000266D, status: hypothesis, text: "PACK 0x0000266D EDID=LeyawiinMGPetFollowKalthar pkdtlen=8 flags=0x400000 PLDT=None PTDT=(0,186561,128) PSDT=(255,255,0,255,0) CTDA=0"}
  - {target: 0x00002E5C, status: hypothesis, text: "PACK 0x00002E5C EDID=FGC03MaglirFollow pkdtlen=8 flags=0x1206 PLDT=None PTDT=(0,20,0) PSDT=(255,255,0,255,0) CTDA=2"}
  - {target: 0x00003450, status: hypothesis, text: "PACK 0x00003450 EDID=FGC04Travel1 pkdtlen=8 flags=0x606 PLDT=(0,13385,350) PTDT=(0,20,500) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00003451, status: hypothesis, text: "PACK 0x00003451 EDID=FGC04Travel2 pkdtlen=8 flags=0x606 PLDT=(0,13386,350) PTDT=(0,20,500) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00003452, status: hypothesis, text: "PACK 0x00003452 EDID=FGC04Travel3 pkdtlen=8 flags=0x606 PLDT=(0,13384,350) PTDT=(0,20,500) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00002564, status: hypothesis, text: "PACK 0x00002564 EDID=BravilMGEat7x2 pkdtlen=8 flags=0x0 PLDT=(0,83599,420) PTDT=None PSDT=(255,255,0,7,2) CTDA=0"}
  - {target: 0x00002575, status: hypothesis, text: "PACK 0x00002575 EDID=BravilMGEat20x2 pkdtlen=8 flags=0x0 PLDT=(0,83599,420) PTDT=None PSDT=(255,255,0,20,2) CTDA=0"}
  - {target: 0x0000257E, status: hypothesis, text: "PACK 0x0000257E EDID=CheydinhalMGEat6x2 pkdtlen=8 flags=0x0 PLDT=(0,9431,1050) PTDT=None PSDT=(255,255,0,6,2) CTDA=0"}
  - {target: 0x0000257C, status: hypothesis, text: "PACK 0x0000257C EDID=CheydinhalMGSleep22x8 pkdtlen=8 flags=0x0 PLDT=(0,9431,1050) PTDT=None PSDT=(255,255,0,22,8) CTDA=0"}
  - {target: 0x00002585, status: hypothesis, text: "PACK 0x00002585 EDID=CheydinhalMGSleep2x6 pkdtlen=8 flags=0x0 PLDT=(0,9431,1050) PTDT=None PSDT=(255,255,0,2,6) CTDA=0"}
  - {target: 0x000028F9, status: hypothesis, text: "PACK 0x000028F9 EDID=SigridSleep pkdtlen=8 flags=0x1 PLDT=(0,153560,0) PTDT=None PSDT=(255,255,0,2,5) CTDA=0"}
  - {target: 0x00000AB7, status: hypothesis, text: "PACK 0x00000AB7 EDID=MG17FalcarWait pkdtlen=8 flags=0x1200 PLDT=(2,0,0) PTDT=None PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00000F45, status: hypothesis, text: "PACK 0x00000F45 EDID=AnvilExploreDocks0x4 pkdtlen=8 flags=0x0 PLDT=(0,49413,2100) PTDT=None PSDT=(255,255,0,0,4) CTDA=1"}
  - {target: 0x00000F90, status: hypothesis, text: "PACK 0x00000F90 EDID=DASanguineDinnerWait pkdtlen=8 flags=0x0 PLDT=(0,383345,1500) PTDT=None PSDT=(255,255,0,0,18) CTDA=3"}
  - {target: 0x0000085C, status: hypothesis, text: "PACK 0x0000085C EDID=AleswellSakeepaBackToSheepfold pkdtlen=8 flags=0x4 PLDT=(0,194536,0) PTDT=None PSDT=(255,255,0,17,0) CTDA=0"}
  - {target: 0x00000F23, status: hypothesis, text: "PACK 0x00000F23 EDID=CheydinhalBorbagraUzgashOfferServices8x12 pkdtlen=8 flags=0x351 PLDT=(3,0,0) PTDT=None PSDT=(255,255,0,8,12) CTDA=0"}
  - {target: 0x00000F29, status: hypothesis, text: "PACK 0x00000F29 EDID=MS10GuardHousePatrol pkdtlen=8 flags=0x0 PLDT=(0,3880,0) PTDT=None PSDT=(255,255,0,255,0) CTDA=0"}
  - {target: 0x00005634, status: hypothesis, text: "PACK 0x00005634 EDID=CheydinhalGuardEscortCountInCastle pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,129950,350) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00005635, status: hypothesis, text: "PACK 0x00005635 EDID=CheydinhalGuardEscortCountOutsideCastle pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,129950,350) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x0000A18A, status: hypothesis, text: "PACK 0x0000A18A EDID=BravilGuardEscortCountInCastle pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,41249,350) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00000F2A, status: hypothesis, text: "PACK 0x00000F2A EDID=RaminusPolusSitandRead pkdtlen=8 flags=0x1 PLDT=(0,85756,0) PTDT=(2,4,0) PSDT=(255,255,0,12,3) CTDA=0"}
  - {target: 0x00000F2B, status: hypothesis, text: "PACK 0x00000F2B EDID=BothielSitLobbyBench pkdtlen=8 flags=0x0 PLDT=(0,545616,0) PTDT=(2,12,0) PSDT=(255,255,0,10,8) CTDA=1"}
  - {target: 0x00000FAA, status: hypothesis, text: "PACK 0x00000FAA EDID=AnvilHasathilGarden12x4 pkdtlen=8 flags=0x0 PLDT=(0,4009,0) PTDT=(1,151809,0) PSDT=(255,255,0,12,4) CTDA=1"}
  - {target: 0x00000A1C, status: hypothesis, text: "PACK 0x00000A1C EDID=GlarthirMeetPlayer pkdtlen=8 flags=0x1400 PLDT=(0,2597,500) PTDT=(0,20,100) PSDT=(255,255,0,22,4) CTDA=3"}
  - {target: 0x0000558E, status: hypothesis, text: "PACK 0x0000558E EDID=GrommCalled pkdtlen=8 flags=0x2000 PLDT=None PTDT=(1,7,0) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x0000B1E4, status: hypothesis, text: "PACK 0x0000B1E4 EDID=CGEmperorToPlayerA pkdtlen=8 flags=0x1404 PLDT=(2,0,400) PTDT=(0,20,100) PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x0000CD8C, status: hypothesis, text: "PACK 0x0000CD8C EDID=TG06FleePrisoners pkdtlen=8 flags=0x3000 PLDT=None PTDT=(0,20,0) PSDT=(255,255,0,255,0) CTDA=2"}
  - {target: 0x0002C51E, status: hypothesis, text: "PACK 0x0002C51E EDID=MS22MaricEscape pkdtlen=8 flags=0x803000 PLDT=(3,0,500) PTDT=None PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x0003B520, status: hypothesis, text: "PACK 0x0003B520 EDID=CGGoblinRunFromLogs01 pkdtlen=8 flags=0x2000 PLDT=(0,242974,0) PTDT=None PSDT=(255,255,0,255,0) CTDA=1"}
  - {target: 0x00053F38, status: hypothesis, text: "PACK 0x00053F38 EDID=Dark10NPCRaise01 pkdtlen=8 flags=0x602 PLDT=None PTDT=(0,213403,50) PSDT=(255,255,0,255,0) CTDA=0"}
  - {target: 0x00053F39, status: hypothesis, text: "PACK 0x00053F39 EDID=Dark10CastPack pkdtlen=8 flags=0x206 PLDT=(0,343851,0) PTDT=None PSDT=(255,255,0,255,1) CTDA=0"}
  - {target: 0x00053F3A, status: hypothesis, text: "PACK 0x00053F3A EDID=Dark10CastPack02 pkdtlen=8 flags=0x206 PLDT=(0,343854,0) PTDT=None PSDT=(255,255,0,255,1) CTDA=0"}
  - {target: 0x000029BD, status: hypothesis, text: "- 代表 3 件はいずれも ESM に実在（`pack in ESM=True`）。所有 NPC_ は probe 出力の `Owners count for reps:` に記録（例: type0 `0x000029BD` 所有者 `0x8521C/0x8521B`、type5 `0x00000AB7` 所有者 `0x2CD21`、type6 `0x0000085C` 所有者 `0x2F85F`）。[確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "#### 2.1 `0x569020` の位置付けと +0x11D の非関与 [確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "- `0x569020` は第一引数 `ecx` にリスト先頭ノード、スタック引数に actor を取る（`ret 0x4`）。"}
  - {target: 0x648e4b, status: hypothesis, text: "- `0x648e4b: call 0x5e0330`（ecx=actor? 引数は `[esp+8]` の actor）"}
  - {target: 0x5e0331, status: hypothesis, text: "- `0x5e0331: call 0x468670`"}
  - {target: 0x4686a4, status: hypothesis, text: "- `0x4686a4: add eax,0x68` → `0x4686ac: lea ecx,[eax+0x10]` → `0x4686af: call 0x569020`"}
  - {target: 0x648e40, status: hypothesis, text: "- `0x648e40` は `[process+8]`（現行パッケージ）へ戻り値を設定（`0x648e84: mov [edi+8],esi`）。"}
  - {target: 0x468670, status: hypothesis, text: "- `0x468670` のリスト取得（原文抜粋）:"}
  - {target: 0x1, status: hypothesis, text: "46867c: push 0x1"}
  - {target: 0x5e02e0, status: hypothesis, text: "468680: call 0x5e02e0"}
  - {target: 0x68, status: hypothesis, text: "4686a4: add eax,0x68"}
  - {target: 0x4686b7, status: hypothesis, text: "4686a9: je 0x4686b7"}
  - {target: 0x10, status: hypothesis, text: "4686ac: lea ecx,[eax+0x10]"}
  - {target: 0x569020, status: hypothesis, text: "4686af: call 0x569020"}
  - {target: 0x5e02e0, status: hypothesis, text: "- `0x5e02e0(actor, flag)`（原文抜粋）:"}
  - {target: 0x10, status: hypothesis, text: "5e02e5: cmp BYTE PTR [esp+0x10],0x0"}
  - {target: 0x5e02fa, status: hypothesis, text: "5e02ec: je 0x5e02fa"}
  - {target: 0x128, status: hypothesis, text: "5e02f0: mov edx,[eax+0x128]"}
  - {target: 0x128, status: hypothesis, text: "5e02f6: call edx          ; flag!=0: actor vtable+0x128"}
  - {target: 0x170, status: hypothesis, text: "5e0fa.. 5e030c: mov eax,[esi]; mov edx,[eax+0x170]; call edx  ; actor vtable+0x170"}
  - {target: 0x569020, status: hypothesis, text: "- **`0x569020` の本体 `0x569020..0x569214` に `+0x11d]` / `0x654d00` / `0x64b090` / `0x650030` の参照はない**（objdump grep と関数範囲で確認）。`0x569020` が読むのは `[edi+0x1c]`（PKDT flags）、`[edi+0x2c]`（PSDT）、`[edi+0x28]`（PTDT）、`[edi+0x34]`（CTDA リスト）とリストの `[node]` / `[node+4]` のみ。"}
  - {target: 0x569020, status: hypothesis, text: "- **[確定(命令)] よって停止条件「入口が 0x569020 でなければ正しい入口を書いて止まる」に該当する。** 正しい状態機械の入口は以下 2.2。"}
  - {target: 0x11D, status: hypothesis, text: "#### 2.2 +0x11D 状態機械の正しい入口（vtable と関数）"}
  - {target: 0x598, status: hypothesis, text: "vtable は `/tmp/opencode/v944_pe.py` で exe から直接読んだ。3 つのプロセス vtable は各 0x598 バイトまで連続したコードポインタ列（`code-ptr run ends at slot 0x598`）。HighProcess 系 vtable `0xa71814` と base vtable `0xa72684`、player 系 `0xa72d64`。ベース `0xa720a4` は別クラス。"}
  - {target: 0x10, status: hypothesis, text: "vtable        +0x10        +0x14        +0x18        +0x1b0       +0x1b4       +0x36c       +0x370       +0x3f4       +0x3f8       +0x400       +0x560       +0x564       +0x58c"}
  - {target: 0xa71814, status: hypothesis, text: "0xa71814      0x63a210     0x64a380     0x629b70     0x6507c0     0x650030     0x64b090     0x654d00     0x6324f0     0x63ed20     0x656c90     0x655590     0x655bf0     0x635f10"}
  - {target: 0xa72684, status: hypothesis, text: "0xa72684      0x657cc0     0x64a380     0x64cb10     0x6507c0     0x650030     0x64b090     0x654d00     0x651140     0x6564c0     0x656c90     0x655590     0x655bf0     0x652a20"}
  - {target: 0xa72d64, status: hypothesis, text: "0xa72d64      0x659010     0x64a380     0x6588c0     0x68f970     0x6fdff0     0x6f7070     0x5e1850     0x658cb0     0x658df0     0x60cf80     0x6437b0     0x64abd0     0xac3c90"}
  - {target: 0xa720a4, status: hypothesis, text: "0xa720a4      0x6497f0     0x64a380     0x649340     0x68f970     0x6fdff0     0x6f7070     0x5e1850     0x6471a0     0x647450     0x60cf80     0x6437b0     0x64abd0     0x61652073"}
  - {target: 0x6f7070, status: hypothesis, text: "（注: `0x6f7070 = xor eax,eax; ret`、`0x5e1850 = ret 0x10`、`0x6fdff0 = mov al,1; ret 4`、`0x68f970 = ret 4` の各スタブ。player `0xa72d64` の `+0x36c/+0x370` はスタブなので状態 getter 0x64b090 / setter 0x654d00 を持たない。）"}
  - {target: 0xa71814, status: hypothesis, text: "- **状態ゲート**: HighProcess vtable `0xa71814` の `+0x18 = 0x629b70`。"}
  - {target: 0x36c, status: hypothesis, text: "629b76: mov edx,[eax+0x36c]   ; = 0x64b090 (getter +0x11d)"}
  - {target: 0x629bab, status: hypothesis, text: "629b80: je 0x629bab           ; state==0"}
  - {target: 0x4, status: hypothesis, text: "629b8e: cmp eax,0x4"}
  - {target: 0x629bab, status: hypothesis, text: "629b91: je 0x629bab           ; state==4"}
  - {target: 0x9, status: hypothesis, text: "629b9f: cmp eax,0x9"}
  - {target: 0x629bab, status: hypothesis, text: "629ba2: je 0x629bab           ; state==9"}
  - {target: 0x8, status: hypothesis, text: "629ba4: xor al,al; ret 0x8    ; 0/4/9 以外は本体へ進まず al=0"}
  - {target: 0x629b70, status: hypothesis, text: "- **パッケージ更新**: HighProcess `0x629b70` 本体は `0x629c58: call 0x649340`。base `0xa72684` の `+0x18 = 0x64cb10` も同じ状態ゲートを持つ:"}
  - {target: 0x36c, status: hypothesis, text: "64cb60: mov edx,[eax+0x36c]"}
  - {target: 0x64cb7c, status: hypothesis, text: "64cb6a: test eax,eax; je 0x64cb7c"}
  - {target: 0x4, status: hypothesis, text: "64cb6e: cmp eax,0x4; je 0x64cb7c"}
  - {target: 0x9, status: hypothesis, text: "64cb73: cmp eax,0x9"}
  - {target: 0x64cd48, status: hypothesis, text: "64cb76: jne 0x64cd48"}
  - {target: 0x649340, status: hypothesis, text: "64cbfd: call 0x649340"}
  - {target: 0xa72d64, status: hypothesis, text: "player `0xa72d64` の `+0x18 = 0x6588c0` は `0x6588fa: call 0x649340` を呼ぶが状態ゲートを持たない（`[process+0x90]` の時刻で間引く `0x6588e1-0x6588f0`）。`0x649340` が `0x648e40`（→`0x5e0330`→`0x468670`→`0x569020`）を `0x6493b7` / `0x6495bd` で呼ぶ。"}
  - {target: 0x64b090, status: hypothesis, text: "- **状態 getter**: `0x64b090: movzx eax,BYTE PTR [ecx+0x11d]; ret`（vtable `+0x36c`）。"}
  - {target: 0x654d00, status: hypothesis, text: "- **状態 setter**: `0x654d00`（vtable `+0x370`、`ret 0x10`）。引数は (ecx=process, arg1=actor, arg2=newState, arg3=targetRef/0, arg4=byte)。末尾:"}
  - {target: 0x1c, status: hypothesis, text: "654e75: mov eax,[esp+0x1c]          ; arg3"}
  - {target: 0x20, status: hypothesis, text: "654e79: mov cl,[esp+0x20]           ; arg4"}
  - {target: 0x11d, status: hypothesis, text: "654e7e: mov [esi+0x11d],bl          ; state = arg2 下位バイト"}
  - {target: 0x120, status: hypothesis, text: "654e84: mov [esi+0x120],eax         ; target reference"}
  - {target: 0x124, status: hypothesis, text: "654e8a: mov [esi+0x124],cl          ; index byte"}
  - {target: 0x10, status: hypothesis, text: "654e93: ret 0x10"}
  - {target: 0x654d35, status: hypothesis, text: "setter は旧状態/新状態が `4` か `9` かを比較（`0x654d35..0x654d4d`）、actor が player `0xb333c4` でない場合 `0x88ce30` を呼ぶ。また新状態が `3..5`（`0x654dc8: cmp ebx,0x3; 0x654dcd: cmp ebx,0x5`）かを `[this+0x17c]` のオブジェクトの word `+0x18` bit0 に反映（`0x654dec: or WORD PTR [eax+0x18],0x1` / `0x654e37: and WORD PTR [eax+0x18],0xfffe`）。"}
  - {target: 0x1b4, status: hypothesis, text: "- **プリアクション状態機械**: HighProcess vtable `+0x1b4 = 0x650030`。`0x63a210`（vtable `+0x10`）内の `0x63ab58` から `push edi; call [vtable+0x1b4]` で毎回先に呼ばれる（actor が player でない等の条件下）。`0x63ab49` の分岐は現在の action code == `0x16` なら `0x654f10` を直接呼ぶ。"}
  - {target: 0x654f10, status: hypothesis, text: "- **アクション別ハンドラ**（後述）: `0x654f10`（action 22）、`0x655590`（vtable `+0x560`、action 23）、`0x655bf0`（vtable `+0x564`、action 24）、`0x656c90`（vtable `+0x400`）。"}
  - {target: 0x651140, status: hypothesis, text: "- **保存/読込・複製**: save writer `0x651140`（`0x6324f0`→`0x632504: call 0x651140`）、reader `0x6564c0`（`0x63ed20`→`0x63ed39: call 0x6564c0`）、プロセス複製 `0x64b650`。"}
  - {target: 0xa72684, status: hypothesis, text: "- **プレイヤー/基本プロセス**: `0xa72684` の `0x657cc0`（vtable `+0x10`）と `0xa72d64` の `0x659010`（vtable `+0x10`）、`0xa720a4` の `0x6497f0`（vtable `+0x10`）。いずれも action 切替表を持つ。"}
  - {target: 0x569020, status: hypothesis, text: "#### 2.3 パッケージ選択 `0x569020` の判定順（フラグ・時間・条件）[確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "`0x569020` はリストを先頭から順に走査し、各ノードで次をこの順に判定する。全条件を満たした最初のパッケージで即 return。"}
  - {target: 0x569080, status: hypothesis, text: "1. **bit15 / bit10 (Once per day)**（`0x569080-0x5690b2`）:"}
  - {target: 0x5660e0, status: hypothesis, text: "569080: call 0x5660e0      ; getter bit15 (0x8000)"}
  - {target: 0x569094, status: hypothesis, text: "569087: jne 0x569094"}
  - {target: 0x565df0, status: hypothesis, text: "56908b: call 0x565df0      ; getter bit10 (0x0400, Once per day)"}
  - {target: 0x5690b4, status: hypothesis, text: "569092: je 0x5690b4        ; bit15=0, bit10=0 → 通過"}
  - {target: 0x565df0, status: hypothesis, text: "569094: call 0x565df0"}
  - {target: 0x5691e5, status: hypothesis, text: "56909d: je 0x5691e5        ; bit15=1 かつ bit10=0 → 除外"}
  - {target: 0x44, status: hypothesis, text: "5690a4: lea ecx,[ebp+0x44]"}
  - {target: 0x4200c0, status: hypothesis, text: "5690a7: call 0x4200c0      ; actor+0x44 と pkg で「今日実施済み」判定"}
  - {target: 0x5691e5, status: hypothesis, text: "5690ae: jne 0x5691e5       ; 0x4200c0 が真 → 除外"}
  - {target: 0x5690b4, status: hypothesis, text: "2. **bit2 (Must complete)**（`0x5690b4-0x5690d3`）:"}
  - {target: 0x1c, status: hypothesis, text: "5690b4: mov ecx,[edi+0x1c]"}
  - {target: 0x2, status: hypothesis, text: "5690b7: shr ecx,0x2"}
  - {target: 0x1, status: hypothesis, text: "5690ba: test cl,0x1"}
  - {target: 0x5690d5, status: hypothesis, text: "5690bd: je 0x5690d5"}
  - {target: 0x14, status: hypothesis, text: "5690bf: cmp DWORD PTR [esp+0x14],edi   ; [esp+0x14] = 0x5e0380(actor) の現行パッケージ"}
  - {target: 0x5690d5, status: hypothesis, text: "5690c3: jne 0x5690d5"}
  - {target: 0x567280, status: hypothesis, text: "5690c8: call 0x567280                    ; actor+0x58 process vtable+0xc0 を呼ぶ"}
  - {target: 0x5691e5, status: hypothesis, text: "5690cf: jne 0x5691e5                     ; 真 → 除外"}
  - {target: 0x5690e0, status: hypothesis, text: "3. **PSDT 月/日/曜日/時間窓**（`0x5690e0-0x5691c7`）。`esi = edi+0x2c`（PSDT）。"}
  - {target: 0x5690e0, status: hypothesis, text: "- `0x5690e0: movsx edx,BYTE PTR [esi+0x3]`（time）`0x5690e4: add edx,DWORD PTR [esi+0x4]`（duration）。`0x5690ec: cmp edx,0x18`、`0x5690f9: jle 0x56914c`。`time+duration > 24` のときだけ翌日ぶんのパターンを計算:"}
  - {target: 0x11, status: hypothesis, text: "- `[esp+0x11] = 0x567c00(pkg, 1)`（`0x567c00` は引数 1 で曜日を 1 日前へ `add al,0xff; jns; mov al,6`、`0x567c14-0x567c18`）"}
  - {target: 0x12, status: hypothesis, text: "- `[esp+0x12] = (dateフィールド == GameDay(0x402ba0)-1、負なら30)`（`0x56910d-0x569127`）"}
  - {target: 0x13, status: hypothesis, text: "- `[esp+0x13] = (monthフィールド == GameMonth(0x402b80)-1、負なら12)`（`0x56912c-0x569147`）"}
  - {target: 0x56914c, status: hypothesis, text: "- 月（`0x56914c-0x569168`）: `month != 0xFF` なら `month == GameMonth()` または `[esp+0x13]!=0` が必要。"}
  - {target: 0x56916a, status: hypothesis, text: "- 日（`0x56916a-0x569184`）: `date != 0` なら `date == GameDay()` または `[esp+0x12]!=0` が必要。"}
  - {target: 0x569186, status: hypothesis, text: "- 曜日（`0x569186-0x56919d`）: `dow != 0xFF` なら `0x567c00(pkg,0)` が真、または `[esp+0x11]!=0` が必要。"}
  - {target: 0x56919f, status: hypothesis, text: "- 時間（`0x56919f-0x5691c7`）: `time != 0xFF` なら `0x568eb0(sign_extend(time), duration, GameHour)` が真であること。"}
  - {target: 0x567c00, status: hypothesis, text: "- **`0x567c00(pkg, wrap)` の曜日パターン**（`0x567c74` の 11 ケース、`al = GameDaysPassed%7`、wrap=1 で前日に補正）:"}
  - {target: 0x568eb0, status: hypothesis, text: "- **`0x568eb0(time, duration, hour)` の時間窓**（`0x568eb0-0x568f17`。`0x9828c0` で float→int、定数 `0xa675e4 = 23.0f`、`0xa2f920 = 24.0`）:"}
  - {target: 0x9828c0, status: hypothesis, text: "h = int(hour)                       ; 0x9828c0"}
  - {target: 0x5691c9, status: hypothesis, text: "4. **CTDA**（`0x5691c9-0x5691e3`）:"}
  - {target: 0x28, status: hypothesis, text: "5691c9: mov ecx,[edi+0x28]      ; PTDT"}
  - {target: 0x569e60, status: hypothesis, text: "5691d2: call 0x569e60           ; PTDT type0 FormID（type1/2 は 0）"}
  - {target: 0x34, status: hypothesis, text: "5691d9: lea ecx,[edi+0x34]      ; CTDA リスト"}
  - {target: 0x56a950, status: hypothesis, text: "5691dc: call 0x56a950"}
  - {target: 0x569217, status: hypothesis, text: "5691e3: jne 0x569217            ; 真 → 選択確定"}
  - {target: 0x56a950, status: hypothesis, text: "- `0x56a950` は `0x56a510` を呼ぶ。`0x56a510` は冒頭 `0x56a525: mov BYTE PTR [esp+0x12],0x1`、条件リストが空（`[edi+4]==0 && [edi]==0`）なら `0x56a607 → 0x56a72b → 0x56a739 → 0x56a740: mov al,[esp+0x12]` で **1（真）を返す**。CTDA 無しパッケージは条件通過。"}
  - {target: 0x5691e5, status: hypothesis, text: "5. **ループ継続**（`0x5691e5-0x5691f2`）: `ecx=[esp+0x18]; eax=[ecx+4]; [esp+0x18]=eax; jne 0x569070`。全滅なら `0x5691f8` で `eax=[esp+0x14]`（現行パッケージ）を返す。選択時は `0x5692d5: mov eax,edi; jmp 0x5691fc`。"}
  - {target: 0x569020, status: hypothesis, text: "#### 2.4 選択後の副作用（`0x569020` 内）[確定(命令)]"}
  - {target: 0x569217, status: hypothesis, text: "- 選択時 `0x569217: call 0x579440` が actor `ebp` と等しければ、`[pkg+0x20]` の型名文字列（`0xb12988` 表）とパッケージ名を `0x98208b` で整形し `0x579b60` で出力。書式は `0xa675e8 = \"%s Picked Package %s (%s)\"`。"}
  - {target: 0x18, status: hypothesis, text: "- `[pkg+0x18] == -1` なら `0x569265: call 0x5672a0` でパッケージ分類 `+0x18` を計算。"}
  - {target: 0x14, status: hypothesis, text: "- 現行パッケージ `esi=[esp+0x14]` と選択パッケージ `edi` が異なる場合:"}
  - {target: 0x56927c, status: hypothesis, text: "- 現行型が `1`（Follow）なら `0x56927c-0x5692ac`: actor+0x58 の process vtable `+0xcc` を呼び、戻り値を `0x9832e6`（RTTI キャスト。型記述子 `0xb05538 = \"?AVMobileObject@@\"`、`0xb03070 = \"?AVActor@@\"`、`0xb03054 = \"?AVTESObjectREFR@@\"`）で Actor にキャストし、非 0 なら `0x424d00([eax+0x44], actor)` を呼ぶ。"}
  - {target: 0x5692ad, status: hypothesis, text: "- `0x5692ad: push 0x800; lea ecx,[ebp+0x44]; push ecx; push esi; call 0x4fbf90`（旧パッケージへ event 0x800）"}
  - {target: 0x5692c3, status: hypothesis, text: "- `0x5692c3: push 0x200; add ebp,0x44; push ebp; push edi; call 0x4fbf90`（新パッケージへ event 0x200）"}
  - {target: 0x4fbf90, status: hypothesis, text: "- `0x4fbf90` は `0x4fb580` へ飛ぶイベント送出（`0x4fbf9e: call 0x41e920` → `0x4fbfba: call 0x4fb580`）。"}
  - {target: 0x11D, status: hypothesis, text: "### 3. 状態値 +0x11D の全数と遷移（質問 2）"}
  - {target: 0x11d, status: hypothesis, text: "- `grep -n '+0x11d]' /mnt/d/re/objdump_text.txt` の主なヒット（HighProcess 帯）:"}
  - {target: 0x11d, status: hypothesis, text: "64b090  movzx eax,BYTE PTR [ecx+0x11d]      ; getter"}
  - {target: 0x11d, status: hypothesis, text: "64b536  mov BYTE PTR [esi+0x11d],bl         ; ctor/reset (bl=0)"}
  - {target: 0x11d, status: hypothesis, text: "64b88e  mov al,BYTE PTR [esi+0x11d]         ; clone copy"}
  - {target: 0x11d, status: hypothesis, text: "64b894  mov BYTE PTR [edi+0x11d],al"}
  - {target: 0x11d, status: hypothesis, text: "650107  cmp BYTE PTR [esi+0x11d],0x0        ; 0x650030 state 0 判定"}
  - {target: 0x11d, status: hypothesis, text: "650279  mov BYTE PTR [esi+0x11d],al         ; 0x650030 直接 0 書込み"}
  - {target: 0x11d, status: hypothesis, text: "6502e8  movzx eax,BYTE PTR [esi+0x11d]      ; 0x650030 dispatch"}
  - {target: 0x11d, status: hypothesis, text: "654d35  mov al,BYTE PTR [esi+0x11d]         ; setter 旧状態"}
  - {target: 0x11d, status: hypothesis, text: "654e7e  mov BYTE PTR [esi+0x11d],bl         ; setter 書込み"}
  - {target: 0x11d, status: hypothesis, text: "654f7d  mov al,BYTE PTR [esi+0x11d]         ; 0x654f10"}
  - {target: 0x11d, status: hypothesis, text: "655252  movzx ebx,BYTE PTR [esi+0x11d]      ; 0x654f10 退避"}
  - {target: 0x11d, status: hypothesis, text: "6553b5  mov BYTE PTR [esi+0x11d],bl         ; 0x654f10 fallback (4/9)"}
  - {target: 0x11d, status: hypothesis, text: "6556d5  movzx eax,BYTE PTR [ebp+0x11d]      ; 0x655590 dispatch"}
  - {target: 0x11d, status: hypothesis, text: "655c9f  movzx eax,BYTE PTR [ebp+0x11d]      ; 0x655bf0 dispatch"}
  - {target: 0x11d, status: hypothesis, text: "65682d  lea edx,[esi+0x11d]                 ; save reader が 1B を +0x11d へ"}
  - {target: 0x11d, status: hypothesis, text: "656eb3  mov bl,BYTE PTR [esi+0x11d]         ; 0x656c90 dispatch/退避"}
  - {target: 0x11d, status: hypothesis, text: "656f20  mov BYTE PTR [esi+0x11d],0x1"}
  - {target: 0x11d, status: hypothesis, text: "656f29  mov BYTE PTR [esi+0x11d],0x6"}
  - {target: 0x11d, status: hypothesis, text: "656fc6  mov BYTE PTR [esi+0x11d],bl         ; 退避復帰"}
  - {target: 0x11d, status: hypothesis, text: "6571c3  mov BYTE PTR [esi+0x11d],bl         ; 復帰"}
  - {target: 0x11d, status: hypothesis, text: "657246  mov BYTE PTR [esi+0x11d],al         ; al=0"}
  - {target: 0x11d, status: hypothesis, text: "6572f8  mov BYTE PTR [esi+0x11d],0x0"}
  - {target: 0x11d, status: hypothesis, text: "65138b  lea eax,[esi+0x11d]                 ; save writer が 1B を保存"}
  - {target: 0x64b400, status: hypothesis, text: "- 初期値: ctor `0x64b400` の `0x64b536: mov BYTE PTR [esi+0x11d],bl`（直前 `0x64b42f: xor ebx,ebx`）。同時に `0x64b53c: mov [esi+0x120],ebx`、`0x64b542: mov BYTE PTR [esi+0x124],0x7f`。`0x64b550: mov [esi+0x136],bl` は 0。"}
  - {target: 0x654d00, status: hypothesis, text: "- setter `0x654d00` 呼出し元（HighProcess の `this` または `[actor+0x58]` プロセスに対するもの）の即値引数として **0,1,2,3,4,5,6,7,8,9,10 の全値**を確認。16 以上はコード上に定義なし。変数渡しは以下のみ:"}
  - {target: 0x65529d, status: hypothesis, text: "- `0x65529d`（`0x654f10` 内）: 退避した旧状態 `ebx`（状態 5/10 経路での復帰なので 5 または 10）。"}
  - {target: 0x602b60, status: hypothesis, text: "- `0x602b60`（`0x602a70` 内）: 対象 `[edi+0x58]` の setter に `ebx`（対象オブジェクト vtable `+0x18c` の戻り値）を渡す。値域は実測未確認。"}
  - {target: 0x64b88e, status: hypothesis, text: "- `0x64b88e`/`0x64b894`（`0x64b650`）: 複製元の状態をコピー。"}
  - {target: 0x65682d, status: hypothesis, text: "- `0x65682d`/`0x65138b`: save/load の 1 バイト。"}
  - {target: 0x650030, status: hypothesis, text: "#### 3.2 `0x650030`（vtable +0x1b4）の遷移 [確定(命令)]"}
  - {target: 0x6502e8, status: hypothesis, text: "ディスパッチ表: `0x6502e8: movzx eax,[esi+0x11d]; 0x6502ef: add eax,-2; 0x6502f2: cmp eax,6; 0x6502f5: ja 0x650422` → 状態 2..8 を `ecx=byte[0x6505c8+eax]`、`jmp [ecx*4+0x6505bc]`。実測バイト:"}
  - {target: 0x6505bc, status: hypothesis, text: "0x6505bc: 09 03 65 00 | 2e 04 65 00 | 22 04 65 00   -> 0x650309, 0x65042e, 0x650422"}
  - {target: 0x6505c8, status: hypothesis, text: "0x6505c8: 00 01 02 02 02 00 01"}
  - {target: 0x650107, status: hypothesis, text: "- **状態 0 経路**（`0x650107: cmp [esi+0x11d],0; jne 0x6502e8`）:"}
  - {target: 0x6500e7, status: hypothesis, text: "- `bl` を計算: `0x6500e7-0x650101` で `[esi+0x120]` の vtable `+0x170` を呼んだあと `[esi+0x136]` を引数に `0x4ae5d0` を呼ぶ。`0x4ae5d0` は `cmp DWORD PTR [esp+4],0xa; jae false` → **`bl = ([this+0x136] < 10)`**（1=10 未満、0=10 以上）。"}
  - {target: 0x65016e, status: hypothesis, text: "- `0x65016e-0x65019b`: actor vtable `+0x358` が 0 のとき、`[esi+0x124] != 0` かつ `0x4d72c0([esi+0x120],[esi+0x124]) != 0` なら `setter(state=0, pkg=0, byte=0x7f)` で return 1（`0x650185-0x6501a1`、`0x650187` の setter 呼出し）。"}
  - {target: 0x358, status: hypothesis, text: "- 2 回目の actor vtable `+0x358` 判定（`0x6501a4`）:"}
  - {target: 0x6501e7, status: hypothesis, text: "- false のとき: `bl==0` → `0x6501e7` 経由 setter **state 1**（`0x6501ef: push 0x1`、pkg/byte は現在の `[esi+0x120]/[esi+0x124]`）; `bl!=0` → `0x6501c7` 経由 setter **state 6**（`0x6501cf: push 0x6`）。続けて `0x6501f8: call [vtable+0x384](actor)`、0 なら `0x650214: call 0x4a7a60(0xa72c28, [esi+0x136])`（文字列 `0xa72c28 = \"Missing furniture dynamic idle for marker %d in the editor's idle manager.\"`）。"}
  - {target: 0x65024f, status: hypothesis, text: "- true のとき: `bl==0` → `0x65024f` 経由 setter **state 2**（`0x650257: push 0x2`）; `bl!=0` → `0x65022f` 経由 setter **state 7**（`0x650237: push 0x7`）。"}
  - {target: 0x65025e, status: hypothesis, text: "- 上記の後 `0x65025e-0x650286: call 0x521450(actor, [esi+0x120])`。戻り `ebx==0` なら `0x650279: mov BYTE PTR [esi+0x11d],al`（al=0）で直接 **state 0** に戻し return 0。非 0 なら `0x650289-0x6502e4`（`0x520200`・`0x475300`・`0x65ac20(actor,1)`）を実行し、新状態で `0x6502e8` の dispatch へ。"}
  - {target: 0x650309, status: hypothesis, text: "- ディスパッチ解決後: state 2/7 → `0x650309`、state 3/8 → `0x65042e`、state 4/5/6 → `0x650422`（`mov al,1; ret 4`）。state 1 と 9 以上は `0x650422` に落ちて何も変えず return 1。"}
  - {target: 0x650309, status: hypothesis, text: "- **状態 2/7 経路**（`0x650309-0x65042b`）:"}
  - {target: 0x650309, status: hypothesis, text: "- `0x650309-0x650336`: `[esi+0x134]`（word）を float 化し `0xa2fc70`（=1000.0 double）で割り、`lea eax,[esp+0x10]; push eax; push ecx; push value; push edi(actor); call 0x683d80`。"}
  - {target: 0x65033f, status: hypothesis, text: "- `0x65033f-0x65036b`: 戻り float の `fabs` と `fild DWORD [0xb36c18] * QWORD [0xa31c78]`（`0xa31c78 = 0.01745329238474369 = π/180`）を比較。**この距離/角度閾値を満たさない（`jp 0x65038c`）**場合は `0x65036d-0x65037d` で `0x685530(actor, value, 1, ...)` を呼び return 1（**2/7 維持**）。"}
  - {target: 0x65038c, status: hypothesis, text: "- 閾値を満たす（`0x65038c` 以降）: `0x5e05f0(actor,0x30)`、actor vtable `+0x1e8(value)`、actor vtable `+0x1cc(&this+0x128)`、グローバル `0xb3f9a8/0xb3f9ac/0xb3f9b0` を `[ebp+0xc..0x14]` へコピー。`bl!=0` なら `0x6503e9` 経由 setter **state 8**（`0x6503f1: push 0x8`）で return 1、`bl==0` なら `0x650404` → `0x650415: push 0x3` → `0x650417` 経由 setter **state 3** で return 1。"}
  - {target: 0x65042e, status: hypothesis, text: "- **状態 3/8 経路**（`0x65042e-0x6505b7`）:"}
  - {target: 0x65042e, status: hypothesis, text: "- `0x65042e-0x650449`: `0x4711f0(ebp)` が真 → `[this vtable+0x2d0]`（`0x628200: movsx eax,WORD PTR [ecx+0x1f4]; ret`）が `-1` と比較。`0x6504c9` の条件を満たせば `0x65046a-0x6504c9` で `[ebp+0xc4]=1`、位置ベクタを `[ebp+0xc..0x14]` へコピー、actor vtable `+0x1cc(&this+0x128)`、`0x477e50(ebp, actor)`、`0x5fcab0(actor,1.0,1.0)` を呼び return 1（**3/8 維持**）。"}
  - {target: 0x6504cc, status: hypothesis, text: "- `0x6504cc-0x650510`: `0x472ea0(ebp)` が偽なら return 1（3/8 維持）。真なら actor vtable `+0x358` を再判定。true なら `0x6504ed` 経由 setter **state 0**（`0x6504f3: push 0x7f; push 0; push 0`）、`0x65ac20(actor,0)`、return 0。"}
  - {target: 0x650513, status: hypothesis, text: "- false なら `0x650513-0x650538`: `0x4aebe0( [this+0x120] の vtable+0x170 )` の float を `0x659b90(actor, value)` へ渡す。`0x65053d: test bl,bl`。`bl!=0` なら `0x5e12b0(actor)` 等を呼び `0x650574: push 0x9` → setter **state 9**、`bl==0` なら `0x650592: push 0x4` → setter **state 4**。その後 `0x5e7230(actor,0,0)`、return 1。"}
  - {target: 0x654f10, status: hypothesis, text: "#### 3.3 `0x654f10`（action 22 / GetUp from Chair/Bed 系）の遷移 [確定(命令)]"}
  - {target: 0x63ab49, status: hypothesis, text: "呼出し元: `0x63ab49`（`0x63a210` 内で action code `0x16` を検出したとき `0x63ab40: cmp DWORD PTR [ecx+eax*4],0x16`）、`0x63b294`（action 22 ケース）、`0x6581a2`（base `0x657cc0` の action 22 ケース）。`0x6581a2: call 0x654f10`。"}
  - {target: 0x654f1a, status: hypothesis, text: "- 冒頭 `0x654f1a-0x654f2c`: actor vtable `+0x164` の戻り `ebp` が 0 なら return 0。`[esi+0x120]==0` なら setter(state=0, pkg=0, byte=0x7f) + vtable `+0x188(actor,1)` で return 0。"}
  - {target: 0x136, status: hypothesis, text: "- `bl = ([this+0x136] < 10)`（`0x654f6e-0x654f7d`、`0x4ae5d0`）。状態 `al` を `[esi+0x11d]` から読む（`0x654f7d: mov al,BYTE PTR [esi+0x11d]`）。"}
  - {target: 0x654f86, status: hypothesis, text: "- **不整合ガード**: `0x654f86: cmp al,0x4; jne 0x654f92; 0x654f8a: test bl,bl; jne 0x6551db`（state4 かつ bl!=0 → return 0）; `0x654f92: cmp al,0x9; jne 0x654f9e; 0x654f96: test bl,bl; je 0x6551db`（state9 かつ bl==0 → return 0）。"}
  - {target: 0x654fad, status: hypothesis, text: "- ジャンプ表 `0x654fad-0x654fb4`: `eax=state-4; cmp eax,6; ja 0x6553ab`。表 `0x6553c8 = [0x654fbb,0x655207,0x6553ab]`、byte 表 `0x6553d4 = [0,1,2,2,2,0,1]`（state 4..10）:"}
  - {target: 0x654fbb, status: hypothesis, text: "- state 4,9 → `0x654fbb`"}
  - {target: 0x655207, status: hypothesis, text: "- state 5,10 → `0x655207`"}
  - {target: 0x6553ab, status: hypothesis, text: "- state 6,7,8 → `0x6553ab`"}
  - {target: 0x6553ab, status: hypothesis, text: "- 上記以外（0..3, 11..255）→ `0x6553ab`"}
  - {target: 0x654fbb, status: hypothesis, text: "- **`0x654fbb` 経路**: `0x654fbb: test bl,bl; je 0x654ffa`。"}
  - {target: 0x5e12b0, status: hypothesis, text: "- `bl!=0`: `0x5e12b0(actor)` を呼び、非 0 ならその vtable `+0x9c(0,0)`、`0x654fe9` 経由 setter **state 10**（`0x654ff1: push 0xa`、pkg=`[esi+0x120]`、byte=`[esi+0x124]`）。"}
  - {target: 0x654ffa, status: hypothesis, text: "- `bl==0`: `0x654ffa-0x655016` 経由 setter **state 5**（`0x655011: push 0x5`、同じ pkg/byte）。"}
  - {target: 0x655018, status: hypothesis, text: "- 続く `0x655018-0x655031: call 0x521450(actor,[esi+0x120])`。非 0 なら `0x6551e7`（`0x520200`・`0x475300`）で return 1（**5/10 維持**）。0 なら `0x4d7300(...)`、`[ebp+0xc4]=1`、`0x65505a` 経由 setter **state 0**（pkg=`[esi+0x120]`, byte=0x7f）、`0x5e7230(actor,0,0)`、`[esi+0x120]=0`（`0x655101`）、`[esi+0x136]=0`（`0x6550dc`）、ベクタ 0、`0x65ac20(actor,0)` で return 0。"}
  - {target: 0x655207, status: hypothesis, text: "- **`0x655207`（state 5/10 ハンドラ）**:"}
  - {target: 0x655207, status: hypothesis, text: "- `0x655207-0x655210: call 0x4711f0(ebp)`、`0x4706e0(ebp,0)` の条件が成立する場合: `0x655236: [ebp+0xc4]=1`、旧状態を `ebx` に退避（`0x655252: movzx ebx,BYTE PTR [esi+0x11d]`）、setter **state 0**（`0x655260`、pkg/byte 保持）、`0x4aebe0`→`0x659b90`、`0x65529d` 経由 setter で **旧状態 `ebx`（5/10）を復帰**、`0x477e50(ebp,actor)`、`[ebp+0xc4]=1`、return 1。"}
  - {target: 0x6552c6, status: hypothesis, text: "- `0x6552c6: call 0x472ea0(ebp)` が偽なら `0x6553bb`（return 1）。真なら `0x4d7300`、`[ebp+0xc4]=1`、`0x6552f7` 経由 setter **state 0**（pkg=0,byte=0x7f）、`0x5e7230(actor,0,0)`、`[esi+0x120]/ベクタ` クリア、`0x65ac20(actor,0)`、`0x655374-0x6553b6` で `0x65abc0?`（`vtable+0x18c`）→ `0x7016a0` → 非 0 なら `0x452a10(item,&this+0x2c)`、return 1。"}
  - {target: 0x6553ab, status: hypothesis, text: "- **`0x6553ab` fallback（全状態正規化）**:"}
  - {target: 0x5, status: hypothesis, text: "6553af: and bl,0x5"}
  - {target: 0x4, status: hypothesis, text: "6553b2: add bl,0x4"}
  - {target: 0x11d, status: hypothesis, text: "6553b5: mov BYTE PTR [esi+0x11d],bl"}
  - {target: 0x00000000, status: hypothesis, text: "`bl==0` → `0x00000000` の neg で CF=0 → `sbb=0 → and=0 → +4` = **state 4**。`bl==1`（=1..255）→ CF=1 → `sbb=0xff → and 5=5 → +4` = **state 9**。**この fallback は上記以外の状態（0,1,2,3,6,7,8,11..）を 4/9 に正規化する。**"}
  - {target: 0x655590, status: hypothesis, text: "#### 3.4 `0x655590`（vtable +0x560、action 23 Mount Horse）の遷移 [確定(命令)]"}
  - {target: 0x63b2c7, status: hypothesis, text: "呼出し元: HighProcess action 23 ケース `0x63b2c7: mov eax,[edx+0x560]; jmp 0x63b2a6`、base action 23 `0x6582bd`、player action 23 `0x6594b6`。"}
  - {target: 0x6555a4, status: hypothesis, text: "- `0x6555a4: call [esi vtable+0x380]`（actor から対象アクター取得）→ `edi`。0 なら return 0。`edi+0x58` の現行 pkg 型が `0x1e`（type 30 Clear Mount Position）なら return 1（`0x6555db: cmp BYTE PTR [eax+0x20],0x1e`）。"}
  - {target: 0x6556d5, status: hypothesis, text: "- 状態ディスパッチ（`0x6556d5: movzx eax,BYTE PTR [ebp+0x11d]`、`0x6556dc-0x6556f1`）:"}
  - {target: 0x655a70, status: hypothesis, text: "- state 0 → `0x655a70`"}
  - {target: 0x6556f7, status: hypothesis, text: "- state 1 → `0x6556f7`"}
  - {target: 0x655936, status: hypothesis, text: "- state 2 → `0x655936`"}
  - {target: 0x655b9b, status: hypothesis, text: "- その他 → `0x655b9b`（return 1）"}
  - {target: 0x6558b8, status: hypothesis, text: "- state 1 経路は条件成立時に `0x6558b8-0x655919` で `0x65591f: push 0x7f; push 0; push 4; push esi` → setter **state 4**（actor=esi, pkg=0, byte=0x7f）。state 0 経路は `0x655b85` 経由 setter **state 2**（`0x655b8b: push 2; push esi`、actor=esi, pkg=0, byte=0x7f）等、state 2 経路は `0x655ac4-0x655b8e` で対象側 process に state 2/0、`ebp` に state 2 を設定する分岐を持つ。"}
  - {target: 0x655bf0, status: hypothesis, text: "#### 3.5 `0x655bf0`（vtable +0x564、action 24 Dis-mount Horse）の遷移 [確定(命令)]"}
  - {target: 0x63b29e, status: hypothesis, text: "呼出し元: HighProcess action 24 ケース `0x63b29e: mov eax,[edx+0x564]; jmp 0x63b2a6`、player action 24 `0x6594a4`。base の action 24 は byte 表 `0x658518` で idx 30（`0x657e9f` 既定）に飛ぶだけでハンドラなし。"}
  - {target: 0x655bf0, status: hypothesis, text: "- `0x655bf0-0x655c0c`: actor vtable `+0x380` の戻り `esi` が 0 なら return 0。`esi+0x58` の現行 pkg 型が `0x1e` なら return 1（`0x655c3b: cmp BYTE PTR [eax+0x20],0x1e`）。"}
  - {target: 0x655c4c, status: hypothesis, text: "- `0x655c4c-0x655c9f`: actor vtable `+0x164`（edi）、`+0x154`（esi/edi）を取得。`[esp+0x14]==0 || eax==0` なら `0x655fb5`（`vtable+0x38c(0)`・`+0x384(0)`）で return 0。"}
  - {target: 0x655c9f, status: hypothesis, text: "- 状態ディスパッチ（`0x655c9f: movzx eax,BYTE PTR [ebp+0x11d]`）: `0x655ca6: sub eax,4; 0x655ca9: je 0x655e8a`（state 4）、`0x655caf: sub eax,1; 0x655cb2: je 0x655cdc`（state 5）。それ以外は `0x655cb4-0x655cd9` で `vtable+0x38c(0)`・`+0x384(0)` を呼び return 0。"}
  - {target: 0x655e8a, status: hypothesis, text: "- **state 4 → state 5**（`0x655e8a`）:"}
  - {target: 0x3f, status: hypothesis, text: "655e8a: push 0x3f; mov ecx,esi; call 0x5e05f0"}
  - {target: 0x58, status: hypothesis, text: "655e93: mov eax,[ebx]              ; ebx=[esi+0x58] = 対象の process"}
  - {target: 0x370, status: hypothesis, text: "655e95: mov edx,[eax+0x370]"}
  - {target: 0x7f, status: hypothesis, text: "655e9b: push 0x7f"}
  - {target: 0x0, status: hypothesis, text: "655e9d: push 0x0"}
  - {target: 0x5, status: confirmed, text: "655e9f: push 0x5                  ; state 5 (対象 process)"}
  - {target: 0x370, status: hypothesis, text: "655ea9: mov edx,[eax+0x370]"}
  - {target: 0x7f, status: hypothesis, text: "655eaf: push 0x7f; push 0x0; push 0x5; push edi"}
  - {target: 0x655eba, status: hypothesis, text: "続けて `0x655eba-0x655ec8: call 0x521450(esi,[ebp+0x120])`。結果を `[esp+0x1c]` に保存し、`0x655ed9` 経由で対象 process（ebx）を **state 0** に戻す（`0x655ecf-0x655ee2`）。`[esp+0x1c]==0` なら `0x655ef0-0x655f29` で `[ebx+8]=0`、actor vtable `+0x38c(0)`、`vtable+0x384(0)`、`0x655f1b` 経由で this（ebp）を **state 0**（pkg=`[ebp+0x120]`, byte=0x7f）へ戻し、`0x65ac20` を呼び return 0。`[esp+0x1c]!=0` なら `0x655f95` で `0x520200`・`0x475300`、`0x655fa9` で return 1（this の state 5 は維持）。"}
  - {target: 0x655cdc, status: hypothesis, text: "- **state 5 ハンドラ**（`0x655cdc-0x655d41`）: `0x655cdc-0x655d41` で `0x4711f0`/`0x4706e0`/`0x472ea0` を判定。成立時は `0x655d4c` 経由 setter **state 0**（this, pkg=0,byte=0x7f）、`0x625290`・actor vtable `+0x1cc`、`0x477e50` 等を実行し、`0x655de7` で actor へ `vtable+0x188(actor,1)`、`0x655e0f-0x655e87` で `0x5ea350`・`0x88d0e0` 等を呼んで return 1。`0x472ea0` が偽なら `0x655fa9`（return 1）。"}
  - {target: 0x656c90, status: hypothesis, text: "#### 3.6 `0x656c90`（vtable +0x400）の状態正規化・クリア [確定(命令)]"}
  - {target: 0x65bc2c, status: hypothesis, text: "呼出し元: `0x65bc2c` の 1 箇所。冒頭 `0x656c90-0x656cb2` で `0x60cf80`（基底メソッド）を呼び、`edi = 0x9832e6(arg?, ... )`（RTTI キャストで Actor 取得、`0x656cc6`）。"}
  - {target: 0x656eb3, status: hypothesis, text: "- 状態ディスパッチ（`0x656eb3: mov bl,BYTE PTR [esi+0x11d]`、`0x656eb9-0x656ecb`）: 表 `0x65731c = [0x656ed2,0x656f29,0x656f30]`、byte 表 `0x657328 = [0,0,0,0,2,1,1,1,1]`（state-1、state 1..9）:"}
  - {target: 0x656ed2, status: hypothesis, text: "- state 1..4 → `0x656ed2` → 末尾 `0x656f20: mov BYTE PTR [esi+0x11d],0x1`（**1..4 を state 1 に正規化**。途中で `[esi+0x17c]` のオブジェクトに `or WORD PTR [eax+0x18],1` を行う）"}
  - {target: 0x656f30, status: hypothesis, text: "- state 5 → `0x656f30`（変換なし）"}
  - {target: 0x656f29, status: hypothesis, text: "- state 6..9 → `0x656f29: mov BYTE PTR [esi+0x11d],0x6`（**6..9 を state 6 に正規化**）"}
  - {target: 0x656ec2, status: hypothesis, text: "- state 0 / >9 はディスパッチ外（`0x656ec2: ja 0x656f30`）"}
  - {target: 0x656f30, status: hypothesis, text: "- `0x656f30: cmp BYTE PTR [esi+0x11d],0` で非 0 なら `0x4d7300(pkg=[esi+0x120], byte=[esi+0x124], 1)` 等を実行。"}
  - {target: 0x656fc3, status: hypothesis, text: "- `0x656fc3: cmp bl,0x4; 0x656fc6: mov BYTE PTR [esi+0x11d],bl` で旧状態 `bl` を書き戻す。`bl==4 || bl==9` かつ `[esp+0x14]!=0` なら `0x656fe2-0x657161` で対象テーブル（`ebp` の word `+0x18`、`+0x10` の 16 バイト×index 配列）から位置を取得し `[esi+0x134]` を word で設定、`[esi+0x136]` を byte で設定、`0x6faee0` で位置を更新、actor vtable `+0x1cc` へ反映。"}
  - {target: 0x657163, status: hypothesis, text: "- `0x657163-0x6571c3`: `bl=旧状態; [esi+0x11d]=0` に一時クリア → `0x57?`（actor が player なら `[player+0x61c]` ではなく `0x4aebe0`→`0x659b90`）→ `0x6571c3: mov BYTE PTR [esi+0x11d],bl` で復帰。"}
  - {target: 0x6571ee, status: hypothesis, text: "- `0x6571ee-0x65721b`: 状態が `4` または `9` かつ actor vtable `+0x380`==0 なら `0x88ce30`。"}
  - {target: 0x657225, status: hypothesis, text: "- `0x657225-0x657253`: `[esi+0x11d]!=0` かつ actor vtable `+0x380`==0 かつ `[esi+0x120]==0` なら `0x657246: mov BYTE PTR [esi+0x11d],al`（al=0）で **state 0 にクリア**。"}
  - {target: 0x6572ee, status: hypothesis, text: "- `0x6572ee-0x657314`: `[esi+0x120]=0`、`0x6572f8: mov BYTE PTR [esi+0x11d],0` で **state 0 にクリア**、actor が player なら `[player+0x61c]=0`。"}
  - {target: 0x63a210, status: hypothesis, text: "#### 3.7 `0x63a210`（vtable +0x10）内の 4/9 → 0 リセット [確定(命令)]"}
  - {target: 0x63ac46, status: hypothesis, text: "`0x63ac46-0x63acb5`（action switch の直前）:"}
  - {target: 0xb333c4, status: hypothesis, text: "63ac46: cmp edi,DWORD PTR ds:0xb333c4   ; actor == player?"}
  - {target: 0x63acb7, status: hypothesis, text: "63ac4c: je 0x63acb7"}
  - {target: 0x1fc, status: hypothesis, text: "63ac4e: test BYTE PTR [esi+0x1fc],0xf  ; 何らかのフラグ nibble"}
  - {target: 0x63acb7, status: hypothesis, text: "63ac55: je 0x63acb7"}
  - {target: 0x36c, status: hypothesis, text: "63ac57-63ac77: state getter 0x36c を 2 回呼び、9 でも 4 でもなければ 0x63acb7"}
  - {target: 0x380, status: hypothesis, text: "63ac79: actor vtable+0x380 の戻りを取得"}
  - {target: 0x63ac92, status: hypothesis, text: "63ac87: je 0x63ac92"}
  - {target: 0x5f0410, status: hypothesis, text: "63ac89: mov ecx,edi; call 0x5f0410      ; 0x5f04fd/0x5f0518 で process state=0"}
  - {target: 0x63acb7, status: hypothesis, text: "63ac90: jmp 0x63acb7"}
  - {target: 0x120, status: hypothesis, text: "63ac92: cmp DWORD PTR [esi+0x120],0x0"}
  - {target: 0x63aca4, status: hypothesis, text: "63ac99: je 0x63aca4"}
  - {target: 0x5e4140, status: hypothesis, text: "63ac9b: mov ecx,edi; call 0x5e4140      ; 0x5e41b6 で process state=0 (pkg=+0x120)"}
  - {target: 0x63acb7, status: hypothesis, text: "63aca2: jmp 0x63acb7"}
  - {target: 0x370, status: hypothesis, text: "63aca4: mov edx,[esi]; mov eax,[edx+0x370]"}
  - {target: 0x7f, status: hypothesis, text: "63acac: push 0x7f; push 0; push 0; push edi; call eax  ; state 0"}
  - {target: 0x1fc, status: hypothesis, text: "つまり **actor が player でなく、`[this+0x1fc]&0xf != 0` で、現状態が 4 または 9** の場合、action switch の直前に状態を 0 にリセットする（対象アクターの有無で 3 経路）。"}
  - {target: 0x654f10, status: hypothesis, text: "1. `0x654f10` 内 `0x655011`:"}
  - {target: 0x120, status: hypothesis, text: "- 前提: `[this+0x120] != 0`、actor vtable `+0x164` の戻り非 0。"}
  - {target: 0x136, status: hypothesis, text: "- `bl = ([this+0x136] < 10)`。"}
  - {target: 0x654f86, status: hypothesis, text: "- 旧状態が `4` かつ `bl==0`（`0x654f86` のガードを通り、`0x654fad-0x654fb4` の表で `4→0x654fbb`、`0x654fbb: test bl,bl; je 0x654ffa`）のとき `0x655011: push 0x5` → setter `0x654d00` で **state=5**、pkg=`[this+0x120]`、byte=`[this+0x124]`。"}
  - {target: 0x6553ab, status: hypothesis, text: "- 旧状態が `4` 以外（例: 0,1,2,3,6,7,8）は一度 `0x6553ab` で 4（bl==0）または 9（bl==1）に正規化され、次の呼出しで 4→5（bl==0 のとき）に入る。"}
  - {target: 0x655bf0, status: hypothesis, text: "2. `0x655bf0` 内 `0x655e95`（対象 process）と `0x655ea9`（this process）:"}
  - {target: 0x380, status: hypothesis, text: "- 前提: `esi=[edi vtable+0x380] != 0`、`[esi+0x58]` の pkg 型 != `0x1e`、`[esp+0x14] != 0`（esi vtable `+0x154`）かつ `eax != 0`（edi vtable `+0x154`）。"}
  - {target: 0x655c9f, status: hypothesis, text: "- 旧状態が `4`（`0x655c9f: movzx eax,[ebp+0x11d]; 0x655ca6: sub eax,4; 0x655ca9: je 0x655e8a`）のとき、`0x655e95`/`0x655ea9` で両 process の状態を **5** に設定（pkg=0, byte=0x7f）。直後に `0x655ed9` で対象 process は state 0 に戻され、this は `0x521450` の戻りが非 0 なら 5 のまま、0 なら state 0 に戻される。"}
  - {target: 0x654d00, status: hypothesis, text: "補足: `0x654d00` setter は任意の 1 バイトを書けるが、状態 5 の即値は上記 3 箇所のみ。保存ファイル復元 `0x65682d`（1B 直接ロード）と複製 `0x64b88e` は「生成」ではなく状態 5 を保持・復元する経路。"}
  - {target: 0x18, status: hypothesis, text: "#### 4.2 パッケージ型 → 分類 `+0x18` → action 列の対応"}
  - {target: 0x5672a0, status: hypothesis, text: "- `0x5672a0` は `[pkg+0x20]`（PKDT type、符号付きバイト）を `0x56764c` の 33 エントリジャンプ表で分類 `[pkg+0x18]`（0..39）に写す。`0x5672bc: or edi,0xffffffff`、`0x5672bf: cmp eax,0x20; 0x5672c2: ja 0x567603`（type>32 は `[pkg+0x18]=-1`）。"}
  - {target: 0x18, status: hypothesis, text: "- 分類 `+0x18` は `0xb152b0` の 40 本の行（0..39）を選び、各行は `0x2c`（44）終端の行動コード列。プロセスは `[process+4]` を列インデックスとして `0x6497f0-0x649904` 等で `[row + index*4]` を読む。"}
  - {target: 0xb152b0, status: hypothesis, text: "- 重要な型の分類と行（`/tmp/opencode/v944_pe.py` で `0xb152b0` の 40 ポインタと行データを実測）:"}
  - {target: 0x5672a0, status: hypothesis, text: "PKDT type (0x5672a0 handler)   category [pkg+0x18]   row sequence (0xb152b0)"}
  - {target: 0x15, status: hypothesis, text: "21 GetUp from Chair/Bed (567561) 21 (0x15)           [22, 44]"}
  - {target: 0x17, status: hypothesis, text: "22 Mount Horse (567585)        23 (0x17)             [0, 23, 44]"}
  - {target: 0x18, status: hypothesis, text: "23 Dis-mount Horse (567579)    24 (0x18)             [24, 44]"}
  - {target: 0x654f10, status: hypothesis, text: "- action 22 の実体が `0x654f10`、action 23 が vtable `+0x560 = 0x655590`、action 24 が vtable `+0x564 = 0x655bf0` であることは、HighProcess `0x63a210` の action 表 `0x63b978` で実測:"}
  - {target: 0x63a210, status: hypothesis, text: "0x63a210 action表 0x63b978（44 dword）"}
  - {target: 0x63b291, status: hypothesis, text: "action22 -> 0x63b291: push edi; mov ecx,esi; call 0x654f10   (0x63b294)"}
  - {target: 0x63b2c7, status: hypothesis, text: "action23 -> 0x63b2c7: mov eax,[edx+0x560]; jmp 0x63b2a6      (vtable+0x560=0x655590)"}
  - {target: 0x63b29e, status: hypothesis, text: "action24 -> 0x63b29e: mov eax,[edx+0x564]; jmp 0x63b2a6      (vtable+0x564=0x655bf0)"}
  - {target: 0x657cc0, status: hypothesis, text: "- base `0x657cc0`: byte 表 `0x658518` 経由で action22 → 0x65819f（`0x6581a2: call 0x654f10`）、action23 → 0x6582bd（`vtable+0x560=0x655590`）、action24 → idx 30 の既定 0x657e9f（ハンドラなし）。"}
  - {target: 0x659010, status: hypothesis, text: "- player `0x659010`: byte 表 `0x65995c` 経由で action22 → idx 28 の既定 0x659724（ハンドラなし）、action23 → 0x6594b6（`vtable+0x560=0x6437b0`）、action24 → 0x6594a4（`vtable+0x564=0x64abd0`）。player の vtable は状態 getter/setter がスタブ（`0x6f7070`/`0x5e1850`）のため +0x11D 状態機械は走らない。"}
  - {target: 0xa71814, status: hypothesis, text: "- **[確定(命令)] したがって状態 5 に入り得るパッケージ型は type 21 と type 23**。HighProcess (`0xa71814`) では action22（`0x654f10`）と action24（`0x655bf0`）の両方、base (`0xa72684`) では action22（`0x654f10`）のみ。player (`0xa72d64`) の action23/24 は vtable スロットが別関数（0x6437b0/0x64abd0）なので +0x11D の状態 5 は生成しない。"}
  - {target: 0x655590, status: hypothesis, text: "- **ESM 実データでは type 21 と type 23 の PACK は 0 件**（§1.1 のとおり ESM は type 0..11 のみ）。したがって ESM の PACK だけからは状態 5 は生成されない。type 21/23 はランタイム内部パッケージとしてのみ存在する（例: `0x655590`/`0x655bf0` は type 0x1e/0x15/0x17/0x18 を直接チェックするコードを持つ）。"}
  - {target: 0x649340, status: hypothesis, text: "#### 5.1 パッケージ更新 `0x649340` の中断・継続・切替"}
  - {target: 0x18, status: hypothesis, text: "- 入口: HighProcess `+0x18 0x629b70` と base `+0x18 0x64cb10` は状態 `0/4/9` のときのみ本体へ進み `0x649340` を呼ぶ（`0x629c58` / `0x64cbfd`）。player `+0x18 0x6588c0` は状態ゲートなしで `0x6588fa: call 0x649340`。"}
  - {target: 0x649340, status: hypothesis, text: "- `0x649340` 冒頭（actor=`edi`、第二引数=`[esp+0x1c]` のフラグ）:"}
  - {target: 0x5e6ba0, status: hypothesis, text: "- フラグ 0 かつ `0x5e6ba0(actor)` または actor vtable `+0x334(actor,1)` が偽なら return 0（`0x649364-0x649389`）。"}
  - {target: 0x6493b7, status: hypothesis, text: "- 現行パッケージ `ebp=[esi+8]` が無い場合: `0x6493b7: call 0x648e40`（→`0x569020`）で選択し、`0x6493d3: fstp [esi+0xc]`（時刻）、`0x6493d9: mov [esi+4],ebx`（行動列 index=0）、`0x6493da: mov [esi+2c],ebx`、`0x6493df: call [vtable+0x394](0)` で初期化。"}
  - {target: 0x649417, status: hypothesis, text: "- 現行パッケージがある場合の判定（`0x649417-`）:"}
  - {target: 0x649417, status: hypothesis, text: "- `0x649417: cmp DWORD PTR [ebp+0x18],0xffffffff; jne` → -1 なら `0x5672a0` で分類計算（`0x64941d-0x64941f`）。"}
  - {target: 0x649433, status: hypothesis, text: "- **bit2 Must complete**（`0x649433: mov eax,[ebp+0x1c]; shr eax,2; test al,1`）で型 3/4/5 以外のとき、`0x649518-0x64952c` で `[pkg+0x18]` 行 × `[process+4]` の行動コードを読み、`0x2c`（44=終端）なら `0x64952b: mov BYTE PTR [esp+0x1c],1`、そうでなければ return 0 側。"}
  - {target: 0x649509, status: hypothesis, text: "- **bit1 Must reach location**（`0x649509`: bit2=0 かつ bit1=1）は `0x64954a-0x649558`: 定数 `0xa30634 = -1.0f` と `ebx=0`、actor を引数に `0x566dc0(pkg, actor, 0, -1.0f)` を呼ぶ。0x566dc0 は `0x566eb9: fld DWORD [0xa30634]` で `-1.0f` を距離閾値未指定の比較に使う。偽なら `0xb152b0` 行×index が `0x2c` か確認（`0x649561-0x649572`）。"}
  - {target: 0x800, status: hypothesis, text: "- **bit11 (0x800) 割り込み**（`0x64958f-0x6495b8`）:"}
  - {target: 0x5660a0, status: hypothesis, text: "649591: call 0x5660a0           ; getter bit11"}
  - {target: 0x6495ba, status: hypothesis, text: "649598: je 0x6495ba"}
  - {target: 0x5eae70, status: hypothesis, text: "64959c: call 0x5eae70           ; 現行パッケージを終了（process+8=0 等）"}
  - {target: 0x6495b8, status: hypothesis, text: "6495a6: je 0x6495b8"}
  - {target: 0x6495b8, status: hypothesis, text: "6495aa: jne 0x6495b8"}
  - {target: 0x10, status: hypothesis, text: "6495af: mov edx,[eax+0x10]"}
  - {target: 0x1, status: hypothesis, text: "6495b2: push 0x1                ; arg=1 = 割り込み終了"}
  - {target: 0x10, status: hypothesis, text: "6495b6: call edx                ; pkg vtable+0x10(1)"}
  - {target: 0x6495ba, status: hypothesis, text: "- その後 `0x6495ba-0x6495c2: push edi; call 0x648e40` で新パッケージを選択。"}
  - {target: 0x6495c6, status: hypothesis, text: "- **bit9 Continue if PC near（PC が近ければ現行継続）**（`0x6495c6-0x64960d`）:"}
  - {target: 0x6495cb, status: hypothesis, text: "- 旧 `ebp != 0` かつ `ebp != [esi+8]`（新選択が異なる）のとき `0x6495cb: mov eax,[ebp+0x1c]; shr eax,9; test al,1` が立っていれば player のセル `0x6ecc80(player)` と actor のセル `0x6ecc80(actor)` を比較。同一なら `[esi+4]!=0` のとき `0x6495f3-0x6495ff` で `vtable+0x38c(1)` を呼び、`0x649603: mov [esi+8],ebp` で**旧パッケージへ戻し**、`0x649607: xor al,al; ret 0x8`（切替を中止）。"}
  - {target: 0x649610, status: hypothesis, text: "- **切替確定時**（`0x649610-0x64961c`）: `[esi+0xc]=GameHour`（`0x649616: fstp [esi+0xc]`）、`[esi+4]=0`（`0x649619`）、`0x64961c: jmp 0x6493e1` で新パッケージ開始処理へ。door lock/unlock event（bit3/6/4/7/5/8 等）を `0x4bf150`/`0x565db0`/`0x565dc0`/`0x565da0` で処理（`0x6493ff-0x64946a`, `0x649634-0x6496f0`）。"}
  - {target: 0x5f1590, status: hypothesis, text: "- `0x5f1590`（別パッケージへの強制切替。actor の this、引数に新パッケージ）:"}
  - {target: 0x5f15c3, status: hypothesis, text: "- `0x5f15c3` で現行 Dialogue 系パッケージ（型 0x12）なら `0x5eae70(actor)`。"}
  - {target: 0x5f17ef, status: hypothesis, text: "- `0x5f17ef: mov [ecx+8],ebp`（新パッケージ設定）、`0x5f17f8: mov DWORD PTR [edx+4],0`（行動 index=0）、`0x5f17ff: call 0x5e8de0`。"}
  - {target: 0x5f1804, status: hypothesis, text: "- `0x5f1804-0x5f1866`: 状態 getter ではなく actor vtable `+0x164` / `+0x18c` などで条件分岐（actor が player 等）。"}
  - {target: 0x11D, status: hypothesis, text: "- **+0x11D への参照あり**: `0x5f187b: mov ecx,[esi+0x58]; mov eax,[ecx]; mov edx,[eax+0x36c]; call edx`（process の状態取得）→ `0x5f1888: cmp eax,0x4; 0x5f188b: je 0x5f18c0`（**state 4 なら対象クリア処理をスキップ**）。state 4 でなく、新 pkg 型が `0x16`/`0x17` でなければ対象アクターの vtable `+0x38c(0)` と process `+0x384(0)` を呼ぶ（`0x5f1898-0x5f18be`）。切替後 `0x5f18c0-0x5f18f8` で process vtable `+0x178(newPkg)`・`+0x17c(0)`、actor vtable `+0x40(0x80000)`、process vtable `+0xd0(0)`、`0x5e7be0`。"}
  - {target: 0x5f167e, status: hypothesis, text: "- 旧パッケージの終了: Follow 型のずれ等で `0x5f167e-0x5f1688` および `0x5f17a6-0x5f17ea` で旧 pkg vtable `+0x10(1)`（割り込み終了）を呼ぶ。"}
  - {target: 0x11D, status: hypothesis, text: "- **状態 `+0x11D` はパッケージ切替そのものでは 0 に戻されない**。`0x648e40`・`0x5f1590`・`0x649340` のいずれにも `+0x11d]` 書込みはない（`grep +0x11d]` に該当なし）。切替でリセットされるのは `[process+4]`（行動列 index）と `[process+0xc]`（時刻）が主。"}
  - {target: 0x650030, status: hypothesis, text: "- 状態のクリアは `0x650030` の条件分岐（§3.2）、`0x63ac57` の 4/9→0（§3.7）、`0x654f10` の 0 リセット（§3.3）、`0x655bf0` の 0 リセット（§3.5）、`0x656c90` の 0 クリア（§3.6）、`0x601b80` 系の cleanup setter 0（`0x601f34`、`0x5e9d40` の `0x5ea02f`、`0x5f0410` の `0x5f04fd/0x5f0518`、`0x5f1b50` の `0x5f1de9` 等）で行われる。"}
  - {target: 0x651140, status: hypothesis, text: "- **save writer**: `0x651140`（vtable `+0x3f4`、HighProcess は `0x6324f0` から `0x632504: call 0x651140`）は `0x45b9a0(保存ライタ, &field, size)` を順に呼ぶ。`0x65138b-0x651392`:"}
  - {target: 0xb33b00, status: hypothesis, text: "651383: mov ecx,ds:0xb33b00"}
  - {target: 0x1, status: hypothesis, text: "651389: push 0x1"}
  - {target: 0x11d, status: hypothesis, text: "65138b: lea eax,[esi+0x11d]"}
  - {target: 0x45b9a0, status: hypothesis, text: "651392: call 0x45b9a0        ; +0x11d を 1 バイト保存"}
  - {target: 0x138, status: hypothesis, text: "同じ並びの前後で `+0x138`（2B, `0x651377`）、`+0x124`（1B, `0x651399`）、`+0x120`（FormID 4B, `0x6513ab-0x6513cd`）、`+0x134`（word, `0x6513d2`）、`+0x136`（byte, `0x6513e7`）、`+0x128..0x130`（位置 12B）、`+0x11c`（1B, `0x651451`）を保存。"}
  - {target: 0x6564c0, status: hypothesis, text: "- **save reader**: `0x6564c0`（vtable `+0x3f8`、HighProcess は `0x63ed20` から `0x63ed39: call 0x6564c0`）は `0x4534d0(読込, &field, size)` で同じ順に戻す。`0x65682b-0x656834`:"}
  - {target: 0x1, status: hypothesis, text: "65682b: push 0x1"}
  - {target: 0x11d, status: hypothesis, text: "65682d: lea edx,[esi+0x11d]"}
  - {target: 0x4534d0, status: hypothesis, text: "656834: call 0x4534d0        ; +0x11d を 1 バイト復元"}
  - {target: 0x124, status: hypothesis, text: "続けて `+0x124`（1B, `0x656841`）、`+0x120`（4B → `[esi+0x120]`, `0x656869`）、`+0x136`（`0x6568b4-0x6568c1`）、位置 `+0x128`（`0x6568ab-0x6568d9`）を復元。**したがってセーブ/ロードを跨いでも +0x11D の状態値はそのまま復元される。**"}
  - {target: 0x64b650, status: hypothesis, text: "- **プロセス複製**: `0x64b650` は `esi`→`edi` に状態をコピー:"}
  - {target: 0x11d, status: hypothesis, text: "64b88e: mov al,BYTE PTR [esi+0x11d]"}
  - {target: 0x11d, status: hypothesis, text: "64b894: mov BYTE PTR [edi+0x11d],al"}
  - {target: 0x120, status: hypothesis, text: "64b89a: mov ecx,DWORD PTR [esi+0x120]"}
  - {target: 0x120, status: hypothesis, text: "64b8a0: mov DWORD PTR [edi+0x120],ecx"}
  - {target: 0x124, status: hypothesis, text: "64b8a6: mov dl,BYTE PTR [esi+0x124]"}
  - {target: 0x124, status: hypothesis, text: "64b8ac: mov BYTE PTR [edi+0x124],dl"}
  - {target: 0x64b88e, status: hypothesis, text: "（この関数の呼出し元は未確認。`0x64b88e` の直前 `0x64b87c-0x64b888` で vtable `+0x398` を呼び、`+0x180` 等もコピー）。"}
  - {target: 0x629b70, status: hypothesis, text: "- **プロセスリセット**: `0x629b70` のパッケージ開始側リセット（`0x629c99-0x629d38`）は `+0x38c(0)`, `+0xbc(0)`, `+0x394(0)`, `+0x594(actor)`, `[esi+0x25d]=0`, `[esi+0x1b4/0x260/0x1b0/0x1e8]=0`, `[esi+0x1cc]=0`, `[esi+0x278]=0`, `[esi+0x2c]=0`, `[esi+0x244]=0` を消すが、**`+0x11d` は消さない**。"}
  - {target: 0x51dd00, status: hypothesis, text: "- **PKID ロード時の追加**: NPC_ ローダ（`0x51dd00`）の `0x51de27: cmp eax,0x44494b50`（\"PKID\"）→ `0x51de40: mov edx,[ebp-0x8]` → `0x51de44: lea ecx,[esi+0x68]` → `0x51de47: call 0x468380`。CREA 系ローダ（`0x527e40`）も `0x528009: cmp eax,0x494b50` で同じ `0x468380` を呼ぶ。`0x468380` は `add ecx,0x10; jmp 0x568f20`、`0x568f20` は `jmp 0x67b1e0`。"}
  - {target: 0x67b1e0, status: hypothesis, text: "- **`0x67b1e0` は末尾 append**:"}
  - {target: 0x4, status: hypothesis, text: "67b1e9: cmp DWORD PTR [ecx+0x4],0x0"}
  - {target: 0x4, status: hypothesis, text: "67b1f7: cmp DWORD PTR [esi+0x4],0x0"}
  - {target: 0x67b1f5, status: hypothesis, text: "67b1fe: jne 0x67b1f5"}
  - {target: 0x0, status: hypothesis, text: "67b200: cmp DWORD PTR [esi],0x0"}
  - {target: 0x67b22e, status: hypothesis, text: "67b203: je 0x67b22e             ; 先頭未設定なら [esi]=edi"}
  - {target: 0x8, status: hypothesis, text: "67b205: push 0x8; call 0x401f00 ; 新ノード確保 (8B)"}
  - {target: 0x468670, status: hypothesis, text: "ノード構造は `{+0: item, +4: next}`。`0x468670` は `+0x68+0x10`（=オブジェクトの `+0x78` 埋込み先頭ノード）を `ecx` に渡し、`0x569020` は `0x569070: mov eax,[esp+0x18]; mov edi,[eax]`（先頭 item）、`0x5691e9: mov eax,[ecx+4]`（next node）で末尾まで順に辿る。**PKID の出現順 = 評価順**で、`0x569020` にソートや優先度比較はない。"}
  - {target: 0x5e0340, status: hypothesis, text: "- 補助: `0x5e0340`（HighProcess `+0x14 0x64a380` の `0x64a424` から呼ばれる）は `0x4686c0`→`0x5692e0` を呼び、`0x5692e0` はリストを走査して PSDT 月/日/曜日/時間を将来時刻（`0x5e0340` が `GameHour` を渡す）と比較し、`0x567b80(pkgA, &pkgB+0x2c)` の戻りで隣接ノードを入れ替える（`0x5694f3-0x569506: call 0x567b80; 0x569503: cmp eax,1; 0x56950c: mov [ebx],esi; 0x569512: mov [ebp],edi`）。この関数の起動契機（vtable `+0x14` の呼出し元）と通常の `0x569020` 優先順位との関係は未確認。"}
  - {target: 0x569020, status: hypothesis, text: "`0x569020` の各ノード判定順は §2.3 のとおり:"}
  - {target: 0x8000, status: hypothesis, text: "1) bit15(0x8000) / bit10(0x0400 Once per day) と 0x4200c0(actor+0x44, pkg)"}
  - {target: 0x0004, status: hypothesis, text: "2) bit2(0x0004 Must complete) と現行パッケージ一致 + 0x567280(actor)=process vtable+0xc0"}
  - {target: 0xff, status: hypothesis, text: "3) PSDT 月(0xff可)・日(0可)・曜日(0xff可, 0..10 パターン)・時間窓(0x568eb0)"}
  - {target: 0x56a950, status: hypothesis, text: "4) CTDA 0x56a950(pkg+0x34, actor, PTDT type0 値)（空リストは真）"}
  - {target: 0x649340, status: hypothesis, text: "- `0x649340` 側の追加制御: bit2 Must complete は型 3/4/5 なら時間窓計算（`0x64946a-0x6494b0`）、それ以外は `0xb152b0` 行 × `[process+4]` が `0x2c`（終端）になるまで切替を抑止（`0x649509-0x649532`）。bit1 Must reach location は `0x566dc0` の距離/時間判定（`0x64954a-0x649558`）。bit11 は割り込み（§5.1）、bit9 は PC 同セルなら切替中止（§5.1）。"}
  - {target: 0x569020, status: hypothesis, text: "- スケジュールは「評価候補のフィルタ」であり、同一条件成立内での順序付けには使われない（`0x569020` は最初の一致で即 return）。"}
  - {target: 0x0009761C, status: hypothesis, text: "Wander: PACK 0x0009761C EDID=SEBruscusDannusWanderAtHome type=5 (Wander) owner NPC_ 0x15594"}
  - {target: 0x00000100, status: hypothesis, text: "PKDT 8B: 00 01 00 00 05 cd cd cd -> flags=0x00000100, type=5"}
  - {target: 0x14, status: hypothesis, text: "PSDT 8B:  ff ff 00 14 0a 00 00 00 -> month=FF dow=FF date=0 time=0x14(20) duration=10"}
  - {target: 0x000970E2, status: hypothesis, text: "Travel: PACK 0x000970E2 EDID=SE32GuardBoss type=6 (Travel) owner なし（PKID 参照 0 件）"}
  - {target: 0x00002002, status: hypothesis, text: "PKDT 8B: 02 20 00 00 06 00 00 00 -> flags=0x00002002 (bit1,bit13), type=6"}
  - {target: 0x00097100, status: hypothesis, text: "PLDT 12B: type=0 (Near reference), FormID=0x00097100, radius=0"}
  - {target: 0x0000085C, status: hypothesis, text: "参考（所有者あり Travel）: PACK 0x0000085C EDID=AleswellSakeepaBackToSheepfold type=6 owner NPC_ 0x2F85F"}
  - {target: 0x4, status: hypothesis, text: "flags=0x4, PLDT=(0,194536,0), PSDT=(255,255,0,17,0), CTDA=0"}
  - {target: 0x5672a0, status: hypothesis, text: "- **分類と action 列**: `0x5672a0` の type5 ハンドラ `0x5672cf: mov [esi+0x18],1` → 行 1 = `[0,1,44]`（action 0 → action 1 → 終端）。type6 ハンドラ `0x5672db: mov [esi+0x18],0` → 行 0 = `[0,44]`（action 0 → 終端）。[確定(命令)]"}
  - {target: 0x63b356, status: hypothesis, text: "- Wander は action 0 の後 action 1 を実行する。HighProcess action 1 は `0x63b356: push edi; mov ecx,esi; call 0x6384b0`。`0x6384b0` 内の `0x63892c: mov edx,[eax+0x370]` は `0x638932: push edi` の前に `0x63892a..` の分岐で setter を呼び、**条件成立時に process state 0 を書く**（`0x63892c-0x638935`、引数は `0x63892c` 直前の push で byte=0x7f, pkg=0, state=0, actor=edi）。"}
  - {target: 0x63acdc, status: hypothesis, text: "- Travel は action 0 のみ（行 0 = `[0,44]`）。action 0 は `0x63acdc: mov edx,[esi]; mov edx,[edx+0x58c]; push -1; push 1; push [esp+0x14]; push edi; call edx` → vtable `+0x58c = 0x635f10` を呼ぶ。`0x635f10` の関数内には `+0x370]` / `+0x11d]` 参照は 0 件（grep 実測）。したがって Travel の action 0 は +0x11D を書き換えない。"}
  - {target: 0x6384b0, status: hypothesis, text: "- **両者とも action 列に 22/23/24 を含まない**（行 1 `[0,1,44]`、行 0 `[0,44]`）ため、状態 5 には到達しない。Wander は action 1 経由で `0x6384b0`（state 0 書込みの可能性）を通る点が Travel との遷移差。"}
  - {target: 0x100, status: hypothesis, text: "- 共通: どちらも PKDT に bit15/bit2/bit10 はなく（Wander flags=0x100 は bit8、Travel 0x2002 は bit1+bit13）、CTDA なし。`0x569020` では bit15/bit10/bit2 の除外に当たらず、PSDT の time/duration 判定（Wander: time=20,duration=10 → end=30>24 で月日曜の翌日フラグ計算＋`0x568eb0(20,10,hour)`。Travel: time=0xFF で時間窓チェックなし）と CTDA 空リスト真（`0x56a510`）を経て選択され得る。"}
  - {target: 0xB12988, status: hypothesis, text: "type  name(0xB12988)              ESM件数  0x5672a0 の分類結果 [pkg+0x18] / 行"}
  - {target: 0x567603, status: hypothesis, text: "13    CombatLow                    0       0x567603 -> -1（警告）"}
  - {target: 0x567603, status: hypothesis, text: "16    Flee                         0       0x567603 -> -1（警告）"}
  - {target: 0x567603, status: hypothesis, text: "20    ReactToDead                  0       0x567603 -> -1（警告）"}
  - {target: 0x567603, status: hypothesis, text: "27    Vampire Feed                 0       0x567603 -> -1（HighProcess 0x650030 が型0x1bを直接特例処理）"}
  - {target: 0x5672bf, status: hypothesis, text: "- 型 >32 は `0x5672bf: cmp eax,0x20; 0x5672c2: ja 0x567603` で同じ -1 経路。ESM には存在しない。"}
  - {target: 0x567603, status: hypothesis, text: "- **[確定(命令)] 型 13,16,20,27 の -1 経路**: `0x567603: mov [esi+0x18],edi`（edi=-1）、`0x567606: cmp [esi+0x18],edi; jne`、`0x56760b-0x567631` で `0x4a7a60` に `0xa673b8` の文字列を渡す。文字列実測: `0xa673b8 = \"Package '%s' is not a valid package because it is missing necessary Target Or Lo...\"`（NUL まで）。HighProcess `0x63ab98: cmp DWORD PTR [ebx+0x18],0xffffffff; je 0x63ad44` で action switch を実行せず終了する。"}
  - {target: 0x650030, status: hypothesis, text: "- 型 27（Vampire Feed、ESM 0 件）は分類 -1 だが HighProcess `0x650030` 冒頭の `0x650063: cmp BYTE PTR [edi+0x20],0x1b` 特例があり、`[this+0x120]==0` でも `0x650030` の状態 0 経路が動く（`0x65006d` へ）。[確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "- **条件が存在しない PACK**: 7209 件中 **3318 件**が CTDA/CTDT を 1 つも持たない（probe 実測: `zero_cond 3318`, `packs_with_cond 3891`; 型別内訳 `0:274,1:18,2:8,3:594,4:596,5:1097,6:406,7:8,8:302,9:10,10:1,11:4`）。この場合 `0x569020` は PTDT が無ければ target=0 として `0x56a950(pkg+0x34, actor, 0)` を呼び、条件リスト空のため `0x56a510` が **真（al=1）** を返し、CTDA 条件は通過する（`0x56a525` 初期値 1、`0x56a54f` 空判定、`0x56a607→0x56a72b→0x56a739→0x56a740`）。[確定(命令)]"}
  - {target: 0x650030, status: hypothesis, text: "- **範囲外状態値の安全動作**: 状態値 11..255 はコード上定義されていない。`0x650030` は状態 2..8 以外を `0x650422`（return 1）へ落とし、`0x654f10` は `0x6553ab` で 4/9 に正規化し、`0x656c90` は state-1>8 で `0x656ec2: ja 0x656f30` の既定経路を通る。いずれもテーブル外参照なし。[確定(命令)]"}
  - {target: 0x569020, status: hypothesis, text: "条件2 0x569020 の判定順・フラグ/時間/CTDA・+0x11D との関係"}
  - {target: 0x569020, status: hypothesis, text: "→ PASS（§2.3、§2.1。0x569020 は +0x11D 非参照でパッケージ選択のみ）"}
  - {target: 0x11D, status: hypothesis, text: "条件3 状態 +0x11D の全数と遷移（0..10、遷移元/先、setter、プリアクション、正規化、保存/復元）"}
  - {target: 0x655011, status: hypothesis, text: "→ PASS（§4.1-4.2、0x655011/0x655e95/0x655ea9、0x567561（type21→分類21）/0x567579（type23→分類24））"}
  - {target: 0x5f1590, status: hypothesis, text: "条件5 中断・再開（bit11 割り込み、bit9 PC 近傍継続、0x5f1590 切替、+0x11D 非リセット、save/load 1B 復元、clone コピー）"}
  - {target: 0x64b650, status: hypothesis, text: "→ PASS（§5.1-5.2。ただし 0x64b650 呼出し元・0x5f1590 呼出し元の個別用途は部分確定）"}
  - {target: 0x5e0340, status: hypothesis, text: "→ PASS（§6.1-6.2。0x5e0340/0x5692e0 の通常更新での起動契機は部分確定）"}
  - {target: 0x569020, status: hypothesis, text: "条件7 0x569020 が状態機械入口でない旨と正しい入口（0x629b70/0x650030/0x654d00/0x654f10/0x655590/0x655bf0/0x656c90）"}
  - {target: 0x9761C, status: hypothesis, text: "条件8 陰性対照（Wander 0x9761C vs Travel 0x970E2 の action 列と状態書込み差、件数0型 12..32、不正型、CTDA 空の真返し）"}
  - {target: 0x569020, status: hypothesis, text: "- 既存 v932 との差: v932 は PKDT flags/PKDT type 分布と 0x569020 の大枠・ゲート 0x629b70 の state 0/4/9・状態値の一部即値（0/1/4/6/9）まで。本調査は (a) 0x11D の全数 0..10 と全 setter 呼出し、(b) `0x650030`/`0x654f10`/`0x655590`/`0x655bf0`/`0x656c90` のジャンプ表実測、(c) 状態 5 の 3 書込箇所と type21/23 への帰着、(d) save 1B 復元と clone コピー、(e) PKID 末尾 append による first-match、(f) 型 12..32 の分類・不正型警告文字列、を追加した。[確定(命令)＋部分確定]"}
  - {target: 0x136, status: hypothesis, text: "- 状態 1..10 の高レベル名称（「GetUp from Chair/Bed」「Mount/Dismount」等は分類・action からの対応付けで、状態番号自体に文字列名は付いていない）。特に `bl = ([this+0x136] < 10)` のペア {1..5}/{6..10} の意味は未確定（`[this+0x136]` は家具/アニメのインデックスと思われる: 文字列 `0xa72c28 = \"Missing furniture dynamic idle for marker %d in the editor's idle manager.\"` と `0x650214` の呼出しが根拠。ただし `[推測]` を含む）。"}
  - {target: 0x685530, status: hypothesis, text: "- `0x685530` / `0x683d80` / `0x4aebe0` の厳密な数式（距離・角度・アニメ時間のどれか）は引数構造までで、意味名は未確認。`0xb36c18` は .data の実行時初期化グローバル（静的ファイル値は `0xba6ba9a4` で、実行時に何へ書かれるか未確認）。"}
  - {target: 0x602b60, status: hypothesis, text: "- `0x602b60` の変数 state 引数 `ebx`（対象オブジェクト vtable `+0x18c` の戻り値）の値域は未確認。state 値全数を 0..10 としたのは setter 即値・直接書込み・分岐表に基づく。"}
  - {target: 0x5e02e0, status: hypothesis, text: "- `0x5e02e0(actor,1)` / `0x5e02e0(actor,0)` が返すオブジェクトの厳密なクラス名（base の `+0x68+0x10` が PKID リスト保持先であることはローダ側 `0x51de47`/`0x528029` の `0x468380` 呼出しと `0x67b1e0` append で確認、クラス名は未確定）。"}
  - {target: 0x5e0340, status: hypothesis, text: "- `0x5e0340`（`0x64a380` から呼ぶ `0x5692e0` 経由の PSDT 比較・並べ替え）が通常の `0x569020` 選択より先に走るか後か、および `0x5f1590` の全呼出し元 34 箇所のうちどれが会話/スクリプト/パッケージ更新由来かの分類は未確認。"}
  - {target: 0x4fbf90, status: hypothesis, text: "- `0x4fbf90` の event code `0x800` / `0x200` の意味（イベント名）はイベント配送先 `0x4fb580` の内部まで未追跡。"}
  - {target: 0x5f1590, status: hypothesis, text: "- `0x5f1590` の引数 `[esp+0x14]`（bl）・`[esp+0x18]` の呼出し側での意味は一部未確認。"}
  - {target: 0x18, status: hypothesis, text: "- 型 0（Find）の分類 `+0x18` は PLDT/PTDT の型により 0..3,22,26 等へ分岐する複雑経路（`0x5672e7-0x567603`）で、本報告では代表 3 件の個別分類値は算出していない。type 0..11 の分類完全表は未作成。"}
  - {target: 0x64b650, status: hypothesis, text: "- `0x64b650`（clone copy）の呼出し元と、セーブ復元後の再開時に `0x650030`/`0x649340` が復元状態 4/9/5/10 をどう処理するかの実機確認は未実施。"}
  - {target: 0x11D, status: hypothesis, text: "- `+0x11D` は state (1B) + `+0x120` target (4B FormID/ポインタ) + `+0x124` index (1B) + `+0x134` word + `+0x136` byte の組で扱うのが実装と一致。系は 0/4/9 をゲートにした 0..10 の 11 値、save/load では 1 バイトそのまま保存・復元、clone では 0x64b88e でコピー。"}
  - {target: 0x568eb0, status: hypothesis, text: "- パッケージ選択の優先順位は PKID の出現順 first-match（優先度フィールドなし）。時間帯 PSDT は候補フィルタで、`time+duration>24` の翌日 month/date/dow 補正と `0x568eb0` の窓判定（`time==hour_int` 真、end<24 は `time< h <end`、end>=24 は `h>time || h<end-24`）を移植する必要がある。CTDA 空リストは真。"}
  - {target: 0x5e02e0, status: hypothesis, text: "1. `0x5e02e0` の戻りクラス判別（vtable 参照）と `0x64b650` 呼出し元の特定。"}
  - {target: 0x683d80, status: hypothesis, text: "2. `0x683d80`/`0x685530` の引数と角度/距離の式確定（`0xb36c18` の実行時初期化点を探す）。"}
  - {target: 0x5e0340, status: hypothesis, text: "4. `0x5e0340`/`0x5692e0` の並べ替えがどのタイミングで走るか（vtable `+0x14` 呼出し元）。"}
  - {target: 0x569020, status: hypothesis, text: "- **「入口が 0x569020 でなければ正しい入口を書いて止まる」: 該当する。** `0x569020` は +0x11D 状態機械の入口ではなくパッケージ選択関数（+0x11D 非参照）。正しい入口は `0x629b70`（HighProcess vtable `+0x18`、状態 0/4/9 ゲート）→`0x649340`（パッケージ更新）→`0x648e40`→`0x569020`（選択）、および状態更新は `0x63a210`（vtable `+0x10`）から `0x650030`（`+0x1b4`）・`0x654f10`・`0x655590`（`+0x560`）・`0x655bf0`（`+0x564`）・`0x656c90`（`+0x400`）、書込みは setter `0x654d00`（vtable `+0x370`）。本報告は上記の正しい入口を明記した上で、依頼された 1..5 と陰性対照の実測範囲を記載して停止する。"}

# v944 — PACK 状態機械（PKDT 型分布 / +0x11D 状態遷移 / 状態 5 生成 / 中断・再開 / 優先順位）

計測日: 2026-12-16。Lane AF（read-only。`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
入力:
- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）
- `/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）
- 逆アセンブリ `/mnt/d/re/objdump_text.txt`（2,278,001 行）
- ゲームデータ `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data`（本調査では未参照）

成果物/probe:
- probe: `/tmp/opencode/v944_probe.py`（出力 `/tmp/opencode/v944_probe_out.txt` / `v944_probe_out.json`）
- PE 読み出し: `/tmp/opencode/v944_pe.py`（vtable・ジャンプ表・文字列を exe から直接 read）
- objdump 索引: `/tmp/opencode/v944_dis.py`（命令列取得・呼出し元検索）
- 抜粋: `/tmp/opencode/v944_fn_*.txt`（主要関数の逆アセンブリ）
- 参照: `tmp/re/v932_pack_struct.md`

---

## 質問

1. PKDT 型 0..11 の件数分布と型ごとの代表 FormID 3 件（実 ESM から抽出。既存 v932 分布と一致確認）。
2. `0x569020` から到達する状態値と遷移条件を命令で追う（状態値の全数・遷移元/遷移先・判定に使うフラグ/時間/距離・プロセス状態 `+0x11D` の関係）。
3. 状態値 5 の生成条件と、そこに入るパッケージ型を確定する。`0x569020` が入口でない場合は正しい入口を書く。
4. 中断・再開の扱い（割り込み、別パッケージへの切替、再開時の状態復帰）を命令で示す。
5. 複数パッケージの優先順位（スケジュール/時間帯/条件/評価順）を命令で示す。

---

## 事実

### 0. 結論の骨子（先に要点）

- **[確定(命令)] `0x569020` は +0x11D 状態機械の入口ではない。** `0x569020` はパッケージ選択関数（PackageSelect）で、`grep -n '+0x11d]' /mnt/d/re/objdump_text.txt` の 41 ヒット中に `0x569020` 関数（`0x569020-0x569214`）内の参照は 0 件。状態バイト `+0x11D` を読むのは `0x629b70`（ゲート）・`0x64b090`（getter）・`0x650030`・`0x654d00`・`0x654f10`・`0x655590`・`0x655bf0`・`0x656c90`・`0x628240` など。
- **[確定(命令)] 状態バイト `[process+0x11d]` の全数は 0..10 の 11 値。** 16 超の定義状態なし（停止条件「状態値が 16 超」は非該当）。setter 呼出しの即値は 0..10 を全て含む（0..10 のうち 5 は `0x655011` / `0x655e95` / `0x655ea9` の 3 箇所のみ）。
- **[確定(命令)] 状態 5 を書く命令は 3 箇所のみ**:
  - `0x655009: 6a 05 ...`（`0x655011: push 0x5` → `0x654d00` 呼出し、関数 `0x654f10` 内）
  - `0x655e95: ... push 0x5`（`0x655e9f`、関数 `0x655bf0` 内）
  - `0x655ea9: ... push 0x5`（`0x655eb3`、関数 `0x655bf0` 内）
- **[確定(命令)] 状態 5 に入るパッケージ型は PKDT type 21（GetUp from Chair/Bed）と type 23（Dis-mount Horse）。** どちらも ESM PACK に 0 件（7209 件中 type 0..11 のみ）。ESM 上は状態 5 到達不能で、ランタイム内部パッケージのみ到達し得る。実行経路は HighProcess (`0xa71814`) の action22（0x654f10）・action24（0x655bf0）と base (`0xa72684`) の action22 のみ。player (`0xa72d64`) の vtable は状態 getter `+0x36c=0x6f7070`（`xor eax,eax; ret`）・setter `+0x370=0x5e1850`（`ret 0x10`）で状態機械を持たず、`+0x560/+0x564` も別関数（0x6437b0/0x64abd0）である。
- **[確定(命令)] 優先順位は PKID リストの先頭優先（first-match）。** `0x67b1e0` はノードを末尾へ append、`0x569020` はリスト先頭から `[node]` / `[node+4]` を順に走査し最初に条件成立したパッケージを返す（`0x5692d5 mov eax,edi`）。`0x569020` は優先度フィールドを読まない。

### 1. PKDT 型 0..11 分布と代表 FormID（質問 1）

#### 1.1 コマンドと総数 [確定(命令)]

```text
$ python3 /tmp/opencode/v944_probe.py
total_records 1167016 packs 7209 parse_errors 0
PKDT signed type counts: [(0,741),(1,208),(2,75),(3,829),(4,725),(5,1820),(6,1924),(7,40),(8,751),(9,80),(10,11),(11,5)]
PKDT type by len:
  4 [(0,82),(1,15),(2,5),(3,73),(4,49),(5,179),(6,158)]
  8 [(0,659),(1,193),(2,70),(3,756),(4,676),(5,1641),(6,1766),(7,40),(8,751),(9,80),(10,11),(11,5)]
unknown len: [] 0
types outside 0..11: {}
```

- **[確定(命令)] v932 §1.1 の 8B/4B 内訳・合計と完全一致**（8B 合計 6648、4B 合計 561、7209）。ESM 上の PKDT 型は符号付きバイトで 0..11 のみ、未知長 0、12 以上・負値 0。

```text
type  name(0xB12988)        total  len8  len4
0     Find                    741   659    82
1     Follow                  208   193    15
2     Escort                   75    70     5
3     Eat                     829   756    73
4     Sleep                   725   676    49
5     Wander                 1820  1641   179
6     Travel                 1924  1766   158
7     Accompany                40    40     0
8     UseItemAt               751   751     0
9     Ambush                   80    80     0
10    FleeNotCombat            11    11     0
11    CastMagic                 5     5     0
合計                        7209  6648   561
```

#### 1.2 型ごとの代表 FormID 3 件（FormID 昇順の最小 3 件）[確定(命令)]

抽出は `/tmp/opencode/v944_probe.py`（サブレコードは実 ESM の PACK を非圧縮 20B ヘッダ + payload から抽出、`EDID` は NUL まで、PLDT/PTDT/PSDT は v932 のレイアウト）。`pldt=(type,FormID/value,radius)`、`ptdt=(type,FormID/value,count)`、`psdt=(month,dow,date,time,duration)`。

```text
type0  count=741
  PACK 0x000029BD EDID=MS91MogensGangSitDefault pkdtlen=8 flags=0x1000 PLDT=(3,0,128) PTDT=(1,159838,0) PSDT=(255,255,0,255,0) CTDA=0
  PACK 0x0000346E EDID=HonmundGatherIngredients pkdtlen=8 flags=0x0 PLDT=(0,13414,5000) PTDT=(1,210620,10) PSDT=(255,8,0,8,10) CTDA=3
  PACK 0x00003476 EDID=BrumaBurdRandomPatrol1 pkdtlen=4 flags=0x402 PLDT=None PTDT=(0,221935,100) PSDT=(255,255,0,255,2) CTDA=1
type1  count=208
  PACK 0x00000A01 EDID=GlarthirContactPlayer pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,20,580) PSDT=(255,255,0,255,3) CTDA=7
  PACK 0x0000266D EDID=LeyawiinMGPetFollowKalthar pkdtlen=8 flags=0x400000 PLDT=None PTDT=(0,186561,128) PSDT=(255,255,0,255,0) CTDA=0
  PACK 0x00002E5C EDID=FGC03MaglirFollow pkdtlen=8 flags=0x1206 PLDT=None PTDT=(0,20,0) PSDT=(255,255,0,255,0) CTDA=2
type2  count=75
  PACK 0x00003450 EDID=FGC04Travel1 pkdtlen=8 flags=0x606 PLDT=(0,13385,350) PTDT=(0,20,500) PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x00003451 EDID=FGC04Travel2 pkdtlen=8 flags=0x606 PLDT=(0,13386,350) PTDT=(0,20,500) PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x00003452 EDID=FGC04Travel3 pkdtlen=8 flags=0x606 PLDT=(0,13384,350) PTDT=(0,20,500) PSDT=(255,255,0,255,0) CTDA=1
type3  count=829
  PACK 0x00002564 EDID=BravilMGEat7x2 pkdtlen=8 flags=0x0 PLDT=(0,83599,420) PTDT=None PSDT=(255,255,0,7,2) CTDA=0
  PACK 0x00002575 EDID=BravilMGEat20x2 pkdtlen=8 flags=0x0 PLDT=(0,83599,420) PTDT=None PSDT=(255,255,0,20,2) CTDA=0
  PACK 0x0000257E EDID=CheydinhalMGEat6x2 pkdtlen=8 flags=0x0 PLDT=(0,9431,1050) PTDT=None PSDT=(255,255,0,6,2) CTDA=0
type4  count=725
  PACK 0x0000257C EDID=CheydinhalMGSleep22x8 pkdtlen=8 flags=0x0 PLDT=(0,9431,1050) PTDT=None PSDT=(255,255,0,22,8) CTDA=0
  PACK 0x00002585 EDID=CheydinhalMGSleep2x6 pkdtlen=8 flags=0x0 PLDT=(0,9431,1050) PTDT=None PSDT=(255,255,0,2,6) CTDA=0
  PACK 0x000028F9 EDID=SigridSleep pkdtlen=8 flags=0x1 PLDT=(0,153560,0) PTDT=None PSDT=(255,255,0,2,5) CTDA=0
type5  count=1820
  PACK 0x00000AB7 EDID=MG17FalcarWait pkdtlen=8 flags=0x1200 PLDT=(2,0,0) PTDT=None PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x00000F45 EDID=AnvilExploreDocks0x4 pkdtlen=8 flags=0x0 PLDT=(0,49413,2100) PTDT=None PSDT=(255,255,0,0,4) CTDA=1
  PACK 0x00000F90 EDID=DASanguineDinnerWait pkdtlen=8 flags=0x0 PLDT=(0,383345,1500) PTDT=None PSDT=(255,255,0,0,18) CTDA=3
type6  count=1924
  PACK 0x0000085C EDID=AleswellSakeepaBackToSheepfold pkdtlen=8 flags=0x4 PLDT=(0,194536,0) PTDT=None PSDT=(255,255,0,17,0) CTDA=0
  PACK 0x00000F23 EDID=CheydinhalBorbagraUzgashOfferServices8x12 pkdtlen=8 flags=0x351 PLDT=(3,0,0) PTDT=None PSDT=(255,255,0,8,12) CTDA=0
  PACK 0x00000F29 EDID=MS10GuardHousePatrol pkdtlen=8 flags=0x0 PLDT=(0,3880,0) PTDT=None PSDT=(255,255,0,255,0) CTDA=0
type7  count=40
  PACK 0x00005634 EDID=CheydinhalGuardEscortCountInCastle pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,129950,350) PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x00005635 EDID=CheydinhalGuardEscortCountOutsideCastle pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,129950,350) PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x0000A18A EDID=BravilGuardEscortCountInCastle pkdtlen=8 flags=0x1000 PLDT=None PTDT=(0,41249,350) PSDT=(255,255,0,255,0) CTDA=1
type8  count=751
  PACK 0x00000F2A EDID=RaminusPolusSitandRead pkdtlen=8 flags=0x1 PLDT=(0,85756,0) PTDT=(2,4,0) PSDT=(255,255,0,12,3) CTDA=0
  PACK 0x00000F2B EDID=BothielSitLobbyBench pkdtlen=8 flags=0x0 PLDT=(0,545616,0) PTDT=(2,12,0) PSDT=(255,255,0,10,8) CTDA=1
  PACK 0x00000FAA EDID=AnvilHasathilGarden12x4 pkdtlen=8 flags=0x0 PLDT=(0,4009,0) PTDT=(1,151809,0) PSDT=(255,255,0,12,4) CTDA=1
type9  count=80
  PACK 0x00000A1C EDID=GlarthirMeetPlayer pkdtlen=8 flags=0x1400 PLDT=(0,2597,500) PTDT=(0,20,100) PSDT=(255,255,0,22,4) CTDA=3
  PACK 0x0000558E EDID=GrommCalled pkdtlen=8 flags=0x2000 PLDT=None PTDT=(1,7,0) PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x0000B1E4 EDID=CGEmperorToPlayerA pkdtlen=8 flags=0x1404 PLDT=(2,0,400) PTDT=(0,20,100) PSDT=(255,255,0,255,0) CTDA=1
type10 count=11
  PACK 0x0000CD8C EDID=TG06FleePrisoners pkdtlen=8 flags=0x3000 PLDT=None PTDT=(0,20,0) PSDT=(255,255,0,255,0) CTDA=2
  PACK 0x0002C51E EDID=MS22MaricEscape pkdtlen=8 flags=0x803000 PLDT=(3,0,500) PTDT=None PSDT=(255,255,0,255,0) CTDA=1
  PACK 0x0003B520 EDID=CGGoblinRunFromLogs01 pkdtlen=8 flags=0x2000 PLDT=(0,242974,0) PTDT=None PSDT=(255,255,0,255,0) CTDA=1
type11 count=5
  PACK 0x00053F38 EDID=Dark10NPCRaise01 pkdtlen=8 flags=0x602 PLDT=None PTDT=(0,213403,50) PSDT=(255,255,0,255,0) CTDA=0
  PACK 0x00053F39 EDID=Dark10CastPack pkdtlen=8 flags=0x206 PLDT=(0,343851,0) PTDT=None PSDT=(255,255,0,255,1) CTDA=0
  PACK 0x00053F3A EDID=Dark10CastPack02 pkdtlen=8 flags=0x206 PLDT=(0,343854,0) PTDT=None PSDT=(255,255,0,255,1) CTDA=0
```

- 代表 3 件はいずれも ESM に実在（`pack in ESM=True`）。所有 NPC_ は probe 出力の `Owners count for reps:` に記録（例: type0 `0x000029BD` 所有者 `0x8521C/0x8521B`、type5 `0x00000AB7` 所有者 `0x2CD21`、type6 `0x0000085C` 所有者 `0x2F85F`）。[確定(命令)]

### 2. 入口と制御鎖（質問 2・3 前半）

#### 2.1 `0x569020` の位置付けと +0x11D の非関与 [確定(命令)]

- `0x569020` は第一引数 `ecx` にリスト先頭ノード、スタック引数に actor を取る（`ret 0x4`）。
- 呼出し鎖（命令実測、v932 と一致）:
  - `0x648e4b: call 0x5e0330`（ecx=actor? 引数は `[esp+8]` の actor）
  - `0x5e0331: call 0x468670`
  - `0x4686a4: add eax,0x68` → `0x4686ac: lea ecx,[eax+0x10]` → `0x4686af: call 0x569020`
  - `0x648e40` は `[process+8]`（現行パッケージ）へ戻り値を設定（`0x648e84: mov [edi+8],esi`）。
- `0x468670` のリスト取得（原文抜粋）:
```text
46867c: push 0x1
46867e: mov ecx,esi
468680: call 0x5e02e0
...
4686a4: add eax,0x68
4686a7: test eax,eax
4686a9: je 0x4686b7
4686ab: push esi
4686ac: lea ecx,[eax+0x10]
4686af: call 0x569020
```
- `0x5e02e0(actor, flag)`（原文抜粋）:
```text
5e02e5: cmp BYTE PTR [esp+0x10],0x0
5e02ec: je 0x5e02fa
5e02ee: mov eax,[esi]
5e02f0: mov edx,[eax+0x128]
5e02f6: call edx          ; flag!=0: actor vtable+0x128
...
5e0fa.. 5e030c: mov eax,[esi]; mov edx,[eax+0x170]; call edx  ; actor vtable+0x170
```
- **`0x569020` の本体 `0x569020..0x569214` に `+0x11d]` / `0x654d00` / `0x64b090` / `0x650030` の参照はない**（objdump grep と関数範囲で確認）。`0x569020` が読むのは `[edi+0x1c]`（PKDT flags）、`[edi+0x2c]`（PSDT）、`[edi+0x28]`（PTDT）、`[edi+0x34]`（CTDA リスト）とリストの `[node]` / `[node+4]` のみ。
- **[確定(命令)] よって停止条件「入口が 0x569020 でなければ正しい入口を書いて止まる」に該当する。** 正しい状態機械の入口は以下 2.2。

#### 2.2 +0x11D 状態機械の正しい入口（vtable と関数）

vtable は `/tmp/opencode/v944_pe.py` で exe から直接読んだ。3 つのプロセス vtable は各 0x598 バイトまで連続したコードポインタ列（`code-ptr run ends at slot 0x598`）。HighProcess 系 vtable `0xa71814` と base vtable `0xa72684`、player 系 `0xa72d64`。ベース `0xa720a4` は別クラス。

```text
vtable        +0x10        +0x14        +0x18        +0x1b0       +0x1b4       +0x36c       +0x370       +0x3f4       +0x3f8       +0x400       +0x560       +0x564       +0x58c
0xa71814      0x63a210     0x64a380     0x629b70     0x6507c0     0x650030     0x64b090     0x654d00     0x6324f0     0x63ed20     0x656c90     0x655590     0x655bf0     0x635f10
0xa72684      0x657cc0     0x64a380     0x64cb10     0x6507c0     0x650030     0x64b090     0x654d00     0x651140     0x6564c0     0x656c90     0x655590     0x655bf0     0x652a20
0xa72d64      0x659010     0x64a380     0x6588c0     0x68f970     0x6fdff0     0x6f7070     0x5e1850     0x658cb0     0x658df0     0x60cf80     0x6437b0     0x64abd0     0xac3c90
0xa720a4      0x6497f0     0x64a380     0x649340     0x68f970     0x6fdff0     0x6f7070     0x5e1850     0x6471a0     0x647450     0x60cf80     0x6437b0     0x64abd0     0x61652073
```
（注: `0x6f7070 = xor eax,eax; ret`、`0x5e1850 = ret 0x10`、`0x6fdff0 = mov al,1; ret 4`、`0x68f970 = ret 4` の各スタブ。player `0xa72d64` の `+0x36c/+0x370` はスタブなので状態 getter 0x64b090 / setter 0x654d00 を持たない。）

- **状態ゲート**: HighProcess vtable `0xa71814` の `+0x18 = 0x629b70`。
```text
629b74: mov eax,[esi]
629b76: mov edx,[eax+0x36c]   ; = 0x64b090 (getter +0x11d)
629b7c: call edx
629b7e: test eax,eax
629b80: je 0x629bab           ; state==0
...
629b8e: cmp eax,0x4
629b91: je 0x629bab           ; state==4
...
629b9f: cmp eax,0x9
629ba2: je 0x629bab           ; state==9
629ba4: xor al,al; ret 0x8    ; 0/4/9 以外は本体へ進まず al=0
```
- **パッケージ更新**: HighProcess `0x629b70` 本体は `0x629c58: call 0x649340`。base `0xa72684` の `+0x18 = 0x64cb10` も同じ状態ゲートを持つ:
```text
64cb5e: mov eax,[esi]
64cb60: mov edx,[eax+0x36c]
64cb68: call edx
64cb6a: test eax,eax; je 0x64cb7c
64cb6e: cmp eax,0x4; je 0x64cb7c
64cb73: cmp eax,0x9
64cb76: jne 0x64cd48
...
64cbfd: call 0x649340
```
  player `0xa72d64` の `+0x18 = 0x6588c0` は `0x6588fa: call 0x649340` を呼ぶが状態ゲートを持たない（`[process+0x90]` の時刻で間引く `0x6588e1-0x6588f0`）。`0x649340` が `0x648e40`（→`0x5e0330`→`0x468670`→`0x569020`）を `0x6493b7` / `0x6495bd` で呼ぶ。
- **状態 getter**: `0x64b090: movzx eax,BYTE PTR [ecx+0x11d]; ret`（vtable `+0x36c`）。
- **状態 setter**: `0x654d00`（vtable `+0x370`、`ret 0x10`）。引数は (ecx=process, arg1=actor, arg2=newState, arg3=targetRef/0, arg4=byte)。末尾:
```text
654e75: mov eax,[esp+0x1c]          ; arg3
654e79: mov cl,[esp+0x20]           ; arg4
654e7d: pop edi
654e7e: mov [esi+0x11d],bl          ; state = arg2 下位バイト
654e84: mov [esi+0x120],eax         ; target reference
654e8a: mov [esi+0x124],cl          ; index byte
654e93: ret 0x10
```
  setter は旧状態/新状態が `4` か `9` かを比較（`0x654d35..0x654d4d`）、actor が player `0xb333c4` でない場合 `0x88ce30` を呼ぶ。また新状態が `3..5`（`0x654dc8: cmp ebx,0x3; 0x654dcd: cmp ebx,0x5`）かを `[this+0x17c]` のオブジェクトの word `+0x18` bit0 に反映（`0x654dec: or WORD PTR [eax+0x18],0x1` / `0x654e37: and WORD PTR [eax+0x18],0xfffe`）。
- **プリアクション状態機械**: HighProcess vtable `+0x1b4 = 0x650030`。`0x63a210`（vtable `+0x10`）内の `0x63ab58` から `push edi; call [vtable+0x1b4]` で毎回先に呼ばれる（actor が player でない等の条件下）。`0x63ab49` の分岐は現在の action code == `0x16` なら `0x654f10` を直接呼ぶ。
- **アクション別ハンドラ**（後述）: `0x654f10`（action 22）、`0x655590`（vtable `+0x560`、action 23）、`0x655bf0`（vtable `+0x564`、action 24）、`0x656c90`（vtable `+0x400`）。
- **保存/読込・複製**: save writer `0x651140`（`0x6324f0`→`0x632504: call 0x651140`）、reader `0x6564c0`（`0x63ed20`→`0x63ed39: call 0x6564c0`）、プロセス複製 `0x64b650`。
- **プレイヤー/基本プロセス**: `0xa72684` の `0x657cc0`（vtable `+0x10`）と `0xa72d64` の `0x659010`（vtable `+0x10`）、`0xa720a4` の `0x6497f0`（vtable `+0x10`）。いずれも action 切替表を持つ。

#### 2.3 パッケージ選択 `0x569020` の判定順（フラグ・時間・条件）[確定(命令)]

`0x569020` はリストを先頭から順に走査し、各ノードで次をこの順に判定する。全条件を満たした最初のパッケージで即 return。

1. **bit15 / bit10 (Once per day)**（`0x569080-0x5690b2`）:
```text
569080: call 0x5660e0      ; getter bit15 (0x8000)
569085: test al,al
569087: jne 0x569094
56908b: call 0x565df0      ; getter bit10 (0x0400, Once per day)
569090: test al,al
569092: je 0x5690b4        ; bit15=0, bit10=0 → 通過
569094: call 0x565df0
56909b: test al,al
56909d: je 0x5691e5        ; bit15=1 かつ bit10=0 → 除外
5690a3: push edi
5690a4: lea ecx,[ebp+0x44]
5690a7: call 0x4200c0      ; actor+0x44 と pkg で「今日実施済み」判定
5690ac: test al,al
5690ae: jne 0x5691e5       ; 0x4200c0 が真 → 除外
```
2. **bit2 (Must complete)**（`0x5690b4-0x5690d3`）:
```text
5690b4: mov ecx,[edi+0x1c]
5690b7: shr ecx,0x2
5690ba: test cl,0x1
5690bd: je 0x5690d5
5690bf: cmp DWORD PTR [esp+0x14],edi   ; [esp+0x14] = 0x5e0380(actor) の現行パッケージ
5690c3: jne 0x5690d5
5690c5: push ebp                         ; actor
5690c6: mov ecx,edi
5690c8: call 0x567280                    ; actor+0x58 process vtable+0xc0 を呼ぶ
5690cd: test al,al
5690cf: jne 0x5691e5                     ; 真 → 除外
```
3. **PSDT 月/日/曜日/時間窓**（`0x5690e0-0x5691c7`）。`esi = edi+0x2c`（PSDT）。
   - `0x5690e0: movsx edx,BYTE PTR [esi+0x3]`（time）`0x5690e4: add edx,DWORD PTR [esi+0x4]`（duration）。`0x5690ec: cmp edx,0x18`、`0x5690f9: jle 0x56914c`。`time+duration > 24` のときだけ翌日ぶんのパターンを計算:
     - `[esp+0x11] = 0x567c00(pkg, 1)`（`0x567c00` は引数 1 で曜日を 1 日前へ `add al,0xff; jns; mov al,6`、`0x567c14-0x567c18`）
     - `[esp+0x12] = (dateフィールド == GameDay(0x402ba0)-1、負なら30)`（`0x56910d-0x569127`）
     - `[esp+0x13] = (monthフィールド == GameMonth(0x402b80)-1、負なら12)`（`0x56912c-0x569147`）
   - 月（`0x56914c-0x569168`）: `month != 0xFF` なら `month == GameMonth()` または `[esp+0x13]!=0` が必要。
   - 日（`0x56916a-0x569184`）: `date != 0` なら `date == GameDay()` または `[esp+0x12]!=0` が必要。
   - 曜日（`0x569186-0x56919d`）: `dow != 0xFF` なら `0x567c00(pkg,0)` が真、または `[esp+0x11]!=0` が必要。
   - 時間（`0x56919f-0x5691c7`）: `time != 0xFF` なら `0x568eb0(sign_extend(time), duration, GameHour)` が真であること。
   - **`0x567c00(pkg, wrap)` の曜日パターン**（`0x567c74` の 11 ケース、`al = GameDaysPassed%7`、wrap=1 で前日に補正）:
```text
dow=0  : al==0
dow=1  : al==1
dow=2  : al==2
dow=3  : al==3
dow=4  : al==4
dow=5  : al==5
dow=6  : al==6
dow=7  : al!=0 && al!=6
dow=8  : al==0 || al==6
dow=9  : al in {1,3,5}
dow=10 : al in {2,4}
dow>10 : 0 (false)
```
   - **`0x568eb0(time, duration, hour)` の時間窓**（`0x568eb0-0x568f17`。`0x9828c0` で float→int、定数 `0xa675e4 = 23.0f`、`0xa2f920 = 24.0`）:
```text
h = int(hour)                       ; 0x9828c0
if h == time: return 1              ; 568ec1-568ece
end = time + duration (int)         ; edi
end_f = float(end); cmp end_f, 23.0 ; 568ed0-568ee8
if end_f <= 23.0:
    return (h > time) && (h < end)   ; 568f0d, 568f04-568f06
else:
    if h > time: return 1            ; 568f0f -> 568f04 -> h<end (end>23 なので常に真)
    return h < int(end_f - 24.0)     ; 568ef1-568efe
```
     すなわち `time=22,duration=5 (end=27)` は `h==22`、`h>22`、または `h<int(3)`（0,1,2）で真。
4. **CTDA**（`0x5691c9-0x5691e3`）:
```text
5691c9: mov ecx,[edi+0x28]      ; PTDT
5691d2: call 0x569e60           ; PTDT type0 FormID（type1/2 は 0）
5691d7: push eax                ; target
5691d8: push ebp                ; actor
5691d9: lea ecx,[edi+0x34]      ; CTDA リスト
5691dc: call 0x56a950
5691e1: test al,al
5691e3: jne 0x569217            ; 真 → 選択確定
```
   - `0x56a950` は `0x56a510` を呼ぶ。`0x56a510` は冒頭 `0x56a525: mov BYTE PTR [esp+0x12],0x1`、条件リストが空（`[edi+4]==0 && [edi]==0`）なら `0x56a607 → 0x56a72b → 0x56a739 → 0x56a740: mov al,[esp+0x12]` で **1（真）を返す**。CTDA 無しパッケージは条件通過。
5. **ループ継続**（`0x5691e5-0x5691f2`）: `ecx=[esp+0x18]; eax=[ecx+4]; [esp+0x18]=eax; jne 0x569070`。全滅なら `0x5691f8` で `eax=[esp+0x14]`（現行パッケージ）を返す。選択時は `0x5692d5: mov eax,edi; jmp 0x5691fc`。

#### 2.4 選択後の副作用（`0x569020` 内）[確定(命令)]

- 選択時 `0x569217: call 0x579440` が actor `ebp` と等しければ、`[pkg+0x20]` の型名文字列（`0xb12988` 表）とパッケージ名を `0x98208b` で整形し `0x579b60` で出力。書式は `0xa675e8 = "%s Picked Package %s (%s)"`。
- `[pkg+0x18] == -1` なら `0x569265: call 0x5672a0` でパッケージ分類 `+0x18` を計算。
- 現行パッケージ `esi=[esp+0x14]` と選択パッケージ `edi` が異なる場合:
  - 現行型が `1`（Follow）なら `0x56927c-0x5692ac`: actor+0x58 の process vtable `+0xcc` を呼び、戻り値を `0x9832e6`（RTTI キャスト。型記述子 `0xb05538 = "?AVMobileObject@@"`、`0xb03070 = "?AVActor@@"`、`0xb03054 = "?AVTESObjectREFR@@"`）で Actor にキャストし、非 0 なら `0x424d00([eax+0x44], actor)` を呼ぶ。
  - `0x5692ad: push 0x800; lea ecx,[ebp+0x44]; push ecx; push esi; call 0x4fbf90`（旧パッケージへ event 0x800）
  - `0x5692c3: push 0x200; add ebp,0x44; push ebp; push edi; call 0x4fbf90`（新パッケージへ event 0x200）
  - `0x4fbf90` は `0x4fb580` へ飛ぶイベント送出（`0x4fbf9e: call 0x41e920` → `0x4fbfba: call 0x4fb580`）。

### 3. 状態値 +0x11D の全数と遷移（質問 2）

#### 3.1 状態値の全数 [確定(命令)]

- `grep -n '+0x11d]' /mnt/d/re/objdump_text.txt` の主なヒット（HighProcess 帯）:
```text
64b090  movzx eax,BYTE PTR [ecx+0x11d]      ; getter
64b536  mov BYTE PTR [esi+0x11d],bl         ; ctor/reset (bl=0)
64b88e  mov al,BYTE PTR [esi+0x11d]         ; clone copy
64b894  mov BYTE PTR [edi+0x11d],al
650107  cmp BYTE PTR [esi+0x11d],0x0        ; 0x650030 state 0 判定
650279  mov BYTE PTR [esi+0x11d],al         ; 0x650030 直接 0 書込み
6502e8  movzx eax,BYTE PTR [esi+0x11d]      ; 0x650030 dispatch
654d35  mov al,BYTE PTR [esi+0x11d]         ; setter 旧状態
654e7e  mov BYTE PTR [esi+0x11d],bl         ; setter 書込み
654f7d  mov al,BYTE PTR [esi+0x11d]         ; 0x654f10
655252  movzx ebx,BYTE PTR [esi+0x11d]      ; 0x654f10 退避
6553b5  mov BYTE PTR [esi+0x11d],bl         ; 0x654f10 fallback (4/9)
6556d5  movzx eax,BYTE PTR [ebp+0x11d]      ; 0x655590 dispatch
655c9f  movzx eax,BYTE PTR [ebp+0x11d]      ; 0x655bf0 dispatch
65682d  lea edx,[esi+0x11d]                 ; save reader が 1B を +0x11d へ
656eb3  mov bl,BYTE PTR [esi+0x11d]         ; 0x656c90 dispatch/退避
656f20  mov BYTE PTR [esi+0x11d],0x1
656f29  mov BYTE PTR [esi+0x11d],0x6
656fc6  mov BYTE PTR [esi+0x11d],bl         ; 退避復帰
657163/657169 旧状態退避 → 0 クリア
6571c3  mov BYTE PTR [esi+0x11d],bl         ; 復帰
657246  mov BYTE PTR [esi+0x11d],al         ; al=0
6572f8  mov BYTE PTR [esi+0x11d],0x0
65138b  lea eax,[esi+0x11d]                 ; save writer が 1B を保存
```
- 初期値: ctor `0x64b400` の `0x64b536: mov BYTE PTR [esi+0x11d],bl`（直前 `0x64b42f: xor ebx,ebx`）。同時に `0x64b53c: mov [esi+0x120],ebx`、`0x64b542: mov BYTE PTR [esi+0x124],0x7f`。`0x64b550: mov [esi+0x136],bl` は 0。
- setter `0x654d00` 呼出し元（HighProcess の `this` または `[actor+0x58]` プロセスに対するもの）の即値引数として **0,1,2,3,4,5,6,7,8,9,10 の全値**を確認。16 以上はコード上に定義なし。変数渡しは以下のみ:
  - `0x65529d`（`0x654f10` 内）: 退避した旧状態 `ebx`（状態 5/10 経路での復帰なので 5 または 10）。
  - `0x602b60`（`0x602a70` 内）: 対象 `[edi+0x58]` の setter に `ebx`（対象オブジェクト vtable `+0x18c` の戻り値）を渡す。値域は実測未確認。
  - `0x64b88e`/`0x64b894`（`0x64b650`）: 複製元の状態をコピー。
  - `0x65682d`/`0x65138b`: save/load の 1 バイト。
- **結論: 定義された状態値は 0..10（11 値）。16 超の定義状態はなし。**

#### 3.2 `0x650030`（vtable +0x1b4）の遷移 [確定(命令)]

ディスパッチ表: `0x6502e8: movzx eax,[esi+0x11d]; 0x6502ef: add eax,-2; 0x6502f2: cmp eax,6; 0x6502f5: ja 0x650422` → 状態 2..8 を `ecx=byte[0x6505c8+eax]`、`jmp [ecx*4+0x6505bc]`。実測バイト:
```text
0x6505bc: 09 03 65 00 | 2e 04 65 00 | 22 04 65 00   -> 0x650309, 0x65042e, 0x650422
0x6505c8: 00 01 02 02 02 00 01
state:    2  3  4  5  6  7  8
handler:  650309 (2,7) / 65042e (3,8) / 650422 (4,5,6 → return 1)
```
- **状態 0 経路**（`0x650107: cmp [esi+0x11d],0; jne 0x6502e8`）:
  - `bl` を計算: `0x6500e7-0x650101` で `[esi+0x120]` の vtable `+0x170` を呼んだあと `[esi+0x136]` を引数に `0x4ae5d0` を呼ぶ。`0x4ae5d0` は `cmp DWORD PTR [esp+4],0xa; jae false` → **`bl = ([this+0x136] < 10)`**（1=10 未満、0=10 以上）。
  - `0x65016e-0x65019b`: actor vtable `+0x358` が 0 のとき、`[esi+0x124] != 0` かつ `0x4d72c0([esi+0x120],[esi+0x124]) != 0` なら `setter(state=0, pkg=0, byte=0x7f)` で return 1（`0x650185-0x6501a1`、`0x650187` の setter 呼出し）。
  - 2 回目の actor vtable `+0x358` 判定（`0x6501a4`）:
    - false のとき: `bl==0` → `0x6501e7` 経由 setter **state 1**（`0x6501ef: push 0x1`、pkg/byte は現在の `[esi+0x120]/[esi+0x124]`）; `bl!=0` → `0x6501c7` 経由 setter **state 6**（`0x6501cf: push 0x6`）。続けて `0x6501f8: call [vtable+0x384](actor)`、0 なら `0x650214: call 0x4a7a60(0xa72c28, [esi+0x136])`（文字列 `0xa72c28 = "Missing furniture dynamic idle for marker %d in the editor's idle manager."`）。
    - true のとき: `bl==0` → `0x65024f` 経由 setter **state 2**（`0x650257: push 0x2`）; `bl!=0` → `0x65022f` 経由 setter **state 7**（`0x650237: push 0x7`）。
  - 上記の後 `0x65025e-0x650286: call 0x521450(actor, [esi+0x120])`。戻り `ebx==0` なら `0x650279: mov BYTE PTR [esi+0x11d],al`（al=0）で直接 **state 0** に戻し return 0。非 0 なら `0x650289-0x6502e4`（`0x520200`・`0x475300`・`0x65ac20(actor,1)`）を実行し、新状態で `0x6502e8` の dispatch へ。
  - ディスパッチ解決後: state 2/7 → `0x650309`、state 3/8 → `0x65042e`、state 4/5/6 → `0x650422`（`mov al,1; ret 4`）。state 1 と 9 以上は `0x650422` に落ちて何も変えず return 1。
- **状態 2/7 経路**（`0x650309-0x65042b`）:
  - `0x650309-0x650336`: `[esi+0x134]`（word）を float 化し `0xa2fc70`（=1000.0 double）で割り、`lea eax,[esp+0x10]; push eax; push ecx; push value; push edi(actor); call 0x683d80`。
  - `0x65033f-0x65036b`: 戻り float の `fabs` と `fild DWORD [0xb36c18] * QWORD [0xa31c78]`（`0xa31c78 = 0.01745329238474369 = π/180`）を比較。**この距離/角度閾値を満たさない（`jp 0x65038c`）**場合は `0x65036d-0x65037d` で `0x685530(actor, value, 1, ...)` を呼び return 1（**2/7 維持**）。
  - 閾値を満たす（`0x65038c` 以降）: `0x5e05f0(actor,0x30)`、actor vtable `+0x1e8(value)`、actor vtable `+0x1cc(&this+0x128)`、グローバル `0xb3f9a8/0xb3f9ac/0xb3f9b0` を `[ebp+0xc..0x14]` へコピー。`bl!=0` なら `0x6503e9` 経由 setter **state 8**（`0x6503f1: push 0x8`）で return 1、`bl==0` なら `0x650404` → `0x650415: push 0x3` → `0x650417` 経由 setter **state 3** で return 1。
- **状態 3/8 経路**（`0x65042e-0x6505b7`）:
  - `0x65042e-0x650449`: `0x4711f0(ebp)` が真 → `[this vtable+0x2d0]`（`0x628200: movsx eax,WORD PTR [ecx+0x1f4]; ret`）が `-1` と比較。`0x6504c9` の条件を満たせば `0x65046a-0x6504c9` で `[ebp+0xc4]=1`、位置ベクタを `[ebp+0xc..0x14]` へコピー、actor vtable `+0x1cc(&this+0x128)`、`0x477e50(ebp, actor)`、`0x5fcab0(actor,1.0,1.0)` を呼び return 1（**3/8 維持**）。
  - `0x6504cc-0x650510`: `0x472ea0(ebp)` が偽なら return 1（3/8 維持）。真なら actor vtable `+0x358` を再判定。true なら `0x6504ed` 経由 setter **state 0**（`0x6504f3: push 0x7f; push 0; push 0`）、`0x65ac20(actor,0)`、return 0。
  - false なら `0x650513-0x650538`: `0x4aebe0( [this+0x120] の vtable+0x170 )` の float を `0x659b90(actor, value)` へ渡す。`0x65053d: test bl,bl`。`bl!=0` なら `0x5e12b0(actor)` 等を呼び `0x650574: push 0x9` → setter **state 9**、`bl==0` なら `0x650592: push 0x4` → setter **state 4**。その後 `0x5e7230(actor,0,0)`、return 1。

#### 3.3 `0x654f10`（action 22 / GetUp from Chair/Bed 系）の遷移 [確定(命令)]

呼出し元: `0x63ab49`（`0x63a210` 内で action code `0x16` を検出したとき `0x63ab40: cmp DWORD PTR [ecx+eax*4],0x16`）、`0x63b294`（action 22 ケース）、`0x6581a2`（base `0x657cc0` の action 22 ケース）。`0x6581a2: call 0x654f10`。

- 冒頭 `0x654f1a-0x654f2c`: actor vtable `+0x164` の戻り `ebp` が 0 なら return 0。`[esi+0x120]==0` なら setter(state=0, pkg=0, byte=0x7f) + vtable `+0x188(actor,1)` で return 0。
- `bl = ([this+0x136] < 10)`（`0x654f6e-0x654f7d`、`0x4ae5d0`）。状態 `al` を `[esi+0x11d]` から読む（`0x654f7d: mov al,BYTE PTR [esi+0x11d]`）。
- **不整合ガード**: `0x654f86: cmp al,0x4; jne 0x654f92; 0x654f8a: test bl,bl; jne 0x6551db`（state4 かつ bl!=0 → return 0）; `0x654f92: cmp al,0x9; jne 0x654f9e; 0x654f96: test bl,bl; je 0x6551db`（state9 かつ bl==0 → return 0）。
- ジャンプ表 `0x654fad-0x654fb4`: `eax=state-4; cmp eax,6; ja 0x6553ab`。表 `0x6553c8 = [0x654fbb,0x655207,0x6553ab]`、byte 表 `0x6553d4 = [0,1,2,2,2,0,1]`（state 4..10）:
  - state 4,9 → `0x654fbb`
  - state 5,10 → `0x655207`
  - state 6,7,8 → `0x6553ab`
  - 上記以外（0..3, 11..255）→ `0x6553ab`
- **`0x654fbb` 経路**: `0x654fbb: test bl,bl; je 0x654ffa`。
  - `bl!=0`: `0x5e12b0(actor)` を呼び、非 0 ならその vtable `+0x9c(0,0)`、`0x654fe9` 経由 setter **state 10**（`0x654ff1: push 0xa`、pkg=`[esi+0x120]`、byte=`[esi+0x124]`）。
  - `bl==0`: `0x654ffa-0x655016` 経由 setter **state 5**（`0x655011: push 0x5`、同じ pkg/byte）。
  - 続く `0x655018-0x655031: call 0x521450(actor,[esi+0x120])`。非 0 なら `0x6551e7`（`0x520200`・`0x475300`）で return 1（**5/10 維持**）。0 なら `0x4d7300(...)`、`[ebp+0xc4]=1`、`0x65505a` 経由 setter **state 0**（pkg=`[esi+0x120]`, byte=0x7f）、`0x5e7230(actor,0,0)`、`[esi+0x120]=0`（`0x655101`）、`[esi+0x136]=0`（`0x6550dc`）、ベクタ 0、`0x65ac20(actor,0)` で return 0。
- **`0x655207`（state 5/10 ハンドラ）**:
  - `0x655207-0x655210: call 0x4711f0(ebp)`、`0x4706e0(ebp,0)` の条件が成立する場合: `0x655236: [ebp+0xc4]=1`、旧状態を `ebx` に退避（`0x655252: movzx ebx,BYTE PTR [esi+0x11d]`）、setter **state 0**（`0x655260`、pkg/byte 保持）、`0x4aebe0`→`0x659b90`、`0x65529d` 経由 setter で **旧状態 `ebx`（5/10）を復帰**、`0x477e50(ebp,actor)`、`[ebp+0xc4]=1`、return 1。
  - `0x6552c6: call 0x472ea0(ebp)` が偽なら `0x6553bb`（return 1）。真なら `0x4d7300`、`[ebp+0xc4]=1`、`0x6552f7` 経由 setter **state 0**（pkg=0,byte=0x7f）、`0x5e7230(actor,0,0)`、`[esi+0x120]/ベクタ` クリア、`0x65ac20(actor,0)`、`0x655374-0x6553b6` で `0x65abc0?`（`vtable+0x18c`）→ `0x7016a0` → 非 0 なら `0x452a10(item,&this+0x2c)`、return 1。
- **`0x6553ab` fallback（全状態正規化）**:
```text
6553ab: neg bl
6553ad: sbb bl,bl
6553af: and bl,0x5
6553b2: add bl,0x4
6553b5: mov BYTE PTR [esi+0x11d],bl
```
  `bl==0` → `0x00000000` の neg で CF=0 → `sbb=0 → and=0 → +4` = **state 4**。`bl==1`（=1..255）→ CF=1 → `sbb=0xff → and 5=5 → +4` = **state 9**。**この fallback は上記以外の状態（0,1,2,3,6,7,8,11..）を 4/9 に正規化する。**

#### 3.4 `0x655590`（vtable +0x560、action 23 Mount Horse）の遷移 [確定(命令)]

呼出し元: HighProcess action 23 ケース `0x63b2c7: mov eax,[edx+0x560]; jmp 0x63b2a6`、base action 23 `0x6582bd`、player action 23 `0x6594b6`。

- `0x6555a4: call [esi vtable+0x380]`（actor から対象アクター取得）→ `edi`。0 なら return 0。`edi+0x58` の現行 pkg 型が `0x1e`（type 30 Clear Mount Position）なら return 1（`0x6555db: cmp BYTE PTR [eax+0x20],0x1e`）。
- 状態ディスパッチ（`0x6556d5: movzx eax,BYTE PTR [ebp+0x11d]`、`0x6556dc-0x6556f1`）:
  - state 0 → `0x655a70`
  - state 1 → `0x6556f7`
  - state 2 → `0x655936`
  - その他 → `0x655b9b`（return 1）
- state 1 経路は条件成立時に `0x6558b8-0x655919` で `0x65591f: push 0x7f; push 0; push 4; push esi` → setter **state 4**（actor=esi, pkg=0, byte=0x7f）。state 0 経路は `0x655b85` 経由 setter **state 2**（`0x655b8b: push 2; push esi`、actor=esi, pkg=0, byte=0x7f）等、state 2 経路は `0x655ac4-0x655b8e` で対象側 process に state 2/0、`ebp` に state 2 を設定する分岐を持つ。

#### 3.5 `0x655bf0`（vtable +0x564、action 24 Dis-mount Horse）の遷移 [確定(命令)]

呼出し元: HighProcess action 24 ケース `0x63b29e: mov eax,[edx+0x564]; jmp 0x63b2a6`、player action 24 `0x6594a4`。base の action 24 は byte 表 `0x658518` で idx 30（`0x657e9f` 既定）に飛ぶだけでハンドラなし。

- `0x655bf0-0x655c0c`: actor vtable `+0x380` の戻り `esi` が 0 なら return 0。`esi+0x58` の現行 pkg 型が `0x1e` なら return 1（`0x655c3b: cmp BYTE PTR [eax+0x20],0x1e`）。
- `0x655c4c-0x655c9f`: actor vtable `+0x164`（edi）、`+0x154`（esi/edi）を取得。`[esp+0x14]==0 || eax==0` なら `0x655fb5`（`vtable+0x38c(0)`・`+0x384(0)`）で return 0。
- 状態ディスパッチ（`0x655c9f: movzx eax,BYTE PTR [ebp+0x11d]`）: `0x655ca6: sub eax,4; 0x655ca9: je 0x655e8a`（state 4）、`0x655caf: sub eax,1; 0x655cb2: je 0x655cdc`（state 5）。それ以外は `0x655cb4-0x655cd9` で `vtable+0x38c(0)`・`+0x384(0)` を呼び return 0。
- **state 4 → state 5**（`0x655e8a`）:
```text
655e8a: push 0x3f; mov ecx,esi; call 0x5e05f0
655e93: mov eax,[ebx]              ; ebx=[esi+0x58] = 対象の process
655e95: mov edx,[eax+0x370]
655e9b: push 0x7f
655e9d: push 0x0
655e9f: push 0x5                  ; state 5 (対象 process)
655ea1: push esi
655ea2: mov ecx,ebx
655ea4: call edx
655ea6: mov eax,[ebp]              ; ebp=this process
655ea9: mov edx,[eax+0x370]
655eaf: push 0x7f; push 0x0; push 0x5; push edi
655eb8: call edx                   ; state 5 (this process)
```
  続けて `0x655eba-0x655ec8: call 0x521450(esi,[ebp+0x120])`。結果を `[esp+0x1c]` に保存し、`0x655ed9` 経由で対象 process（ebx）を **state 0** に戻す（`0x655ecf-0x655ee2`）。`[esp+0x1c]==0` なら `0x655ef0-0x655f29` で `[ebx+8]=0`、actor vtable `+0x38c(0)`、`vtable+0x384(0)`、`0x655f1b` 経由で this（ebp）を **state 0**（pkg=`[ebp+0x120]`, byte=0x7f）へ戻し、`0x65ac20` を呼び return 0。`[esp+0x1c]!=0` なら `0x655f95` で `0x520200`・`0x475300`、`0x655fa9` で return 1（this の state 5 は維持）。
- **state 5 ハンドラ**（`0x655cdc-0x655d41`）: `0x655cdc-0x655d41` で `0x4711f0`/`0x4706e0`/`0x472ea0` を判定。成立時は `0x655d4c` 経由 setter **state 0**（this, pkg=0,byte=0x7f）、`0x625290`・actor vtable `+0x1cc`、`0x477e50` 等を実行し、`0x655de7` で actor へ `vtable+0x188(actor,1)`、`0x655e0f-0x655e87` で `0x5ea350`・`0x88d0e0` 等を呼んで return 1。`0x472ea0` が偽なら `0x655fa9`（return 1）。

#### 3.6 `0x656c90`（vtable +0x400）の状態正規化・クリア [確定(命令)]

呼出し元: `0x65bc2c` の 1 箇所。冒頭 `0x656c90-0x656cb2` で `0x60cf80`（基底メソッド）を呼び、`edi = 0x9832e6(arg?, ... )`（RTTI キャストで Actor 取得、`0x656cc6`）。

- 状態ディスパッチ（`0x656eb3: mov bl,BYTE PTR [esi+0x11d]`、`0x656eb9-0x656ecb`）: 表 `0x65731c = [0x656ed2,0x656f29,0x656f30]`、byte 表 `0x657328 = [0,0,0,0,2,1,1,1,1]`（state-1、state 1..9）:
  - state 1..4 → `0x656ed2` → 末尾 `0x656f20: mov BYTE PTR [esi+0x11d],0x1`（**1..4 を state 1 に正規化**。途中で `[esi+0x17c]` のオブジェクトに `or WORD PTR [eax+0x18],1` を行う）
  - state 5 → `0x656f30`（変換なし）
  - state 6..9 → `0x656f29: mov BYTE PTR [esi+0x11d],0x6`（**6..9 を state 6 に正規化**）
  - state 0 / >9 はディスパッチ外（`0x656ec2: ja 0x656f30`）
- `0x656f30: cmp BYTE PTR [esi+0x11d],0` で非 0 なら `0x4d7300(pkg=[esi+0x120], byte=[esi+0x124], 1)` 等を実行。
- `0x656fc3: cmp bl,0x4; 0x656fc6: mov BYTE PTR [esi+0x11d],bl` で旧状態 `bl` を書き戻す。`bl==4 || bl==9` かつ `[esp+0x14]!=0` なら `0x656fe2-0x657161` で対象テーブル（`ebp` の word `+0x18`、`+0x10` の 16 バイト×index 配列）から位置を取得し `[esi+0x134]` を word で設定、`[esi+0x136]` を byte で設定、`0x6faee0` で位置を更新、actor vtable `+0x1cc` へ反映。
- `0x657163-0x6571c3`: `bl=旧状態; [esi+0x11d]=0` に一時クリア → `0x57?`（actor が player なら `[player+0x61c]` ではなく `0x4aebe0`→`0x659b90`）→ `0x6571c3: mov BYTE PTR [esi+0x11d],bl` で復帰。
- `0x6571ee-0x65721b`: 状態が `4` または `9` かつ actor vtable `+0x380`==0 なら `0x88ce30`。
- `0x657225-0x657253`: `[esi+0x11d]!=0` かつ actor vtable `+0x380`==0 かつ `[esi+0x120]==0` なら `0x657246: mov BYTE PTR [esi+0x11d],al`（al=0）で **state 0 にクリア**。
- `0x6572ee-0x657314`: `[esi+0x120]=0`、`0x6572f8: mov BYTE PTR [esi+0x11d],0` で **state 0 にクリア**、actor が player なら `[player+0x61c]=0`。

#### 3.7 `0x63a210`（vtable +0x10）内の 4/9 → 0 リセット [確定(命令)]

`0x63ac46-0x63acb5`（action switch の直前）:
```text
63ac46: cmp edi,DWORD PTR ds:0xb333c4   ; actor == player?
63ac4c: je 0x63acb7
63ac4e: test BYTE PTR [esi+0x1fc],0xf  ; 何らかのフラグ nibble
63ac55: je 0x63acb7
63ac57-63ac77: state getter 0x36c を 2 回呼び、9 でも 4 でもなければ 0x63acb7
63ac79: actor vtable+0x380 の戻りを取得
63ac85: test eax,eax
63ac87: je 0x63ac92
63ac89: mov ecx,edi; call 0x5f0410      ; 0x5f04fd/0x5f0518 で process state=0
63ac90: jmp 0x63acb7
63ac92: cmp DWORD PTR [esi+0x120],0x0
63ac99: je 0x63aca4
63ac9b: mov ecx,edi; call 0x5e4140      ; 0x5e41b6 で process state=0 (pkg=+0x120)
63aca2: jmp 0x63acb7
63aca4: mov edx,[esi]; mov eax,[edx+0x370]
63acac: push 0x7f; push 0; push 0; push edi; call eax  ; state 0
```
つまり **actor が player でなく、`[this+0x1fc]&0xf != 0` で、現状態が 4 または 9** の場合、action switch の直前に状態を 0 にリセットする（対象アクターの有無で 3 経路）。

### 4. 状態 5 の生成条件とパッケージ型（質問 3）[確定(命令)]

#### 4.1 状態 5 を書く命令（全 3 箇所）

1. `0x654f10` 内 `0x655011`:
   - 前提: `[this+0x120] != 0`、actor vtable `+0x164` の戻り非 0。
   - `bl = ([this+0x136] < 10)`。
   - 旧状態が `4` かつ `bl==0`（`0x654f86` のガードを通り、`0x654fad-0x654fb4` の表で `4→0x654fbb`、`0x654fbb: test bl,bl; je 0x654ffa`）のとき `0x655011: push 0x5` → setter `0x654d00` で **state=5**、pkg=`[this+0x120]`、byte=`[this+0x124]`。
   - 旧状態が `4` 以外（例: 0,1,2,3,6,7,8）は一度 `0x6553ab` で 4（bl==0）または 9（bl==1）に正規化され、次の呼出しで 4→5（bl==0 のとき）に入る。
2. `0x655bf0` 内 `0x655e95`（対象 process）と `0x655ea9`（this process）:
   - 前提: `esi=[edi vtable+0x380] != 0`、`[esi+0x58]` の pkg 型 != `0x1e`、`[esp+0x14] != 0`（esi vtable `+0x154`）かつ `eax != 0`（edi vtable `+0x154`）。
   - 旧状態が `4`（`0x655c9f: movzx eax,[ebp+0x11d]; 0x655ca6: sub eax,4; 0x655ca9: je 0x655e8a`）のとき、`0x655e95`/`0x655ea9` で両 process の状態を **5** に設定（pkg=0, byte=0x7f）。直後に `0x655ed9` で対象 process は state 0 に戻され、this は `0x521450` の戻りが非 0 なら 5 のまま、0 なら state 0 に戻される。

補足: `0x654d00` setter は任意の 1 バイトを書けるが、状態 5 の即値は上記 3 箇所のみ。保存ファイル復元 `0x65682d`（1B 直接ロード）と複製 `0x64b88e` は「生成」ではなく状態 5 を保持・復元する経路。

#### 4.2 パッケージ型 → 分類 `+0x18` → action 列の対応

- `0x5672a0` は `[pkg+0x20]`（PKDT type、符号付きバイト）を `0x56764c` の 33 エントリジャンプ表で分類 `[pkg+0x18]`（0..39）に写す。`0x5672bc: or edi,0xffffffff`、`0x5672bf: cmp eax,0x20; 0x5672c2: ja 0x567603`（type>32 は `[pkg+0x18]=-1`）。
- 分類 `+0x18` は `0xb152b0` の 40 本の行（0..39）を選び、各行は `0x2c`（44）終端の行動コード列。プロセスは `[process+4]` を列インデックスとして `0x6497f0-0x649904` 等で `[row + index*4]` を読む。
- 重要な型の分類と行（`/tmp/opencode/v944_pe.py` で `0xb152b0` の 40 ポインタと行データを実測）:

```text
PKDT type (0x5672a0 handler)   category [pkg+0x18]   row sequence (0xb152b0)
5 Wander (5672cf)              1                     [0, 1, 44]
6 Travel (5672db)              0                     [0, 44]
21 GetUp from Chair/Bed (567561) 21 (0x15)           [22, 44]
22 Mount Horse (567585)        23 (0x17)             [0, 23, 44]
23 Dis-mount Horse (567579)    24 (0x18)             [24, 44]
```

- action 22 の実体が `0x654f10`、action 23 が vtable `+0x560 = 0x655590`、action 24 が vtable `+0x564 = 0x655bf0` であることは、HighProcess `0x63a210` の action 表 `0x63b978` で実測:
```text
0x63a210 action表 0x63b978（44 dword）
action22 -> 0x63b291: push edi; mov ecx,esi; call 0x654f10   (0x63b294)
action23 -> 0x63b2c7: mov eax,[edx+0x560]; jmp 0x63b2a6      (vtable+0x560=0x655590)
action24 -> 0x63b29e: mov eax,[edx+0x564]; jmp 0x63b2a6      (vtable+0x564=0x655bf0)
```
  - base `0x657cc0`: byte 表 `0x658518` 経由で action22 → 0x65819f（`0x6581a2: call 0x654f10`）、action23 → 0x6582bd（`vtable+0x560=0x655590`）、action24 → idx 30 の既定 0x657e9f（ハンドラなし）。
  - player `0x659010`: byte 表 `0x65995c` 経由で action22 → idx 28 の既定 0x659724（ハンドラなし）、action23 → 0x6594b6（`vtable+0x560=0x6437b0`）、action24 → 0x6594a4（`vtable+0x564=0x64abd0`）。player の vtable は状態 getter/setter がスタブ（`0x6f7070`/`0x5e1850`）のため +0x11D 状態機械は走らない。
- **[確定(命令)] したがって状態 5 に入り得るパッケージ型は type 21 と type 23**。HighProcess (`0xa71814`) では action22（`0x654f10`）と action24（`0x655bf0`）の両方、base (`0xa72684`) では action22（`0x654f10`）のみ。player (`0xa72d64`) の action23/24 は vtable スロットが別関数（0x6437b0/0x64abd0）なので +0x11D の状態 5 は生成しない。
- **ESM 実データでは type 21 と type 23 の PACK は 0 件**（§1.1 のとおり ESM は type 0..11 のみ）。したがって ESM の PACK だけからは状態 5 は生成されない。type 21/23 はランタイム内部パッケージとしてのみ存在する（例: `0x655590`/`0x655bf0` は type 0x1e/0x15/0x17/0x18 を直接チェックするコードを持つ）。

### 5. 中断・再開の扱い（質問 4）[確定(命令)＋部分確定]

#### 5.1 パッケージ更新 `0x649340` の中断・継続・切替

- 入口: HighProcess `+0x18 0x629b70` と base `+0x18 0x64cb10` は状態 `0/4/9` のときのみ本体へ進み `0x649340` を呼ぶ（`0x629c58` / `0x64cbfd`）。player `+0x18 0x6588c0` は状態ゲートなしで `0x6588fa: call 0x649340`。
- `0x649340` 冒頭（actor=`edi`、第二引数=`[esp+0x1c]` のフラグ）:
  - フラグ 0 かつ `0x5e6ba0(actor)` または actor vtable `+0x334(actor,1)` が偽なら return 0（`0x649364-0x649389`）。
  - 現行パッケージ `ebp=[esi+8]` が無い場合: `0x6493b7: call 0x648e40`（→`0x569020`）で選択し、`0x6493d3: fstp [esi+0xc]`（時刻）、`0x6493d9: mov [esi+4],ebx`（行動列 index=0）、`0x6493da: mov [esi+2c],ebx`、`0x6493df: call [vtable+0x394](0)` で初期化。
  - 現行パッケージがある場合の判定（`0x649417-`）:
    - `0x649417: cmp DWORD PTR [ebp+0x18],0xffffffff; jne` → -1 なら `0x5672a0` で分類計算（`0x64941d-0x64941f`）。
    - **bit2 Must complete**（`0x649433: mov eax,[ebp+0x1c]; shr eax,2; test al,1`）で型 3/4/5 以外のとき、`0x649518-0x64952c` で `[pkg+0x18]` 行 × `[process+4]` の行動コードを読み、`0x2c`（44=終端）なら `0x64952b: mov BYTE PTR [esp+0x1c],1`、そうでなければ return 0 側。
    - **bit1 Must reach location**（`0x649509`: bit2=0 かつ bit1=1）は `0x64954a-0x649558`: 定数 `0xa30634 = -1.0f` と `ebx=0`、actor を引数に `0x566dc0(pkg, actor, 0, -1.0f)` を呼ぶ。0x566dc0 は `0x566eb9: fld DWORD [0xa30634]` で `-1.0f` を距離閾値未指定の比較に使う。偽なら `0xb152b0` 行×index が `0x2c` か確認（`0x649561-0x649572`）。
  - **bit11 (0x800) 割り込み**（`0x64958f-0x6495b8`）:
```text
64958f: mov ecx,ebp
649591: call 0x5660a0           ; getter bit11
649596: test al,al
649598: je 0x6495ba
64959a: mov ecx,edi
64959c: call 0x5eae70           ; 現行パッケージを終了（process+8=0 等）
6495a1: mov eax,[esi+8]
6495a4: test eax,eax
6495a6: je 0x6495b8
6495a8: cmp ebp,eax
6495aa: jne 0x6495b8
6495ac: mov eax,[ebp]
6495af: mov edx,[eax+0x10]
6495b2: push 0x1                ; arg=1 = 割り込み終了
6495b4: mov ecx,ebp
6495b6: call edx                ; pkg vtable+0x10(1)
6495b8: xor ebp,ebp
```
    - その後 `0x6495ba-0x6495c2: push edi; call 0x648e40` で新パッケージを選択。
  - **bit9 Continue if PC near（PC が近ければ現行継続）**（`0x6495c6-0x64960d`）:
    - 旧 `ebp != 0` かつ `ebp != [esi+8]`（新選択が異なる）のとき `0x6495cb: mov eax,[ebp+0x1c]; shr eax,9; test al,1` が立っていれば player のセル `0x6ecc80(player)` と actor のセル `0x6ecc80(actor)` を比較。同一なら `[esi+4]!=0` のとき `0x6495f3-0x6495ff` で `vtable+0x38c(1)` を呼び、`0x649603: mov [esi+8],ebp` で**旧パッケージへ戻し**、`0x649607: xor al,al; ret 0x8`（切替を中止）。
  - **切替確定時**（`0x649610-0x64961c`）: `[esi+0xc]=GameHour`（`0x649616: fstp [esi+0xc]`）、`[esi+4]=0`（`0x649619`）、`0x64961c: jmp 0x6493e1` で新パッケージ開始処理へ。door lock/unlock event（bit3/6/4/7/5/8 等）を `0x4bf150`/`0x565db0`/`0x565dc0`/`0x565da0` で処理（`0x6493ff-0x64946a`, `0x649634-0x6496f0`）。
- `0x5f1590`（別パッケージへの強制切替。actor の this、引数に新パッケージ）:
  - `0x5f15c3` で現行 Dialogue 系パッケージ（型 0x12）なら `0x5eae70(actor)`。
  - `0x5f17ef: mov [ecx+8],ebp`（新パッケージ設定）、`0x5f17f8: mov DWORD PTR [edx+4],0`（行動 index=0）、`0x5f17ff: call 0x5e8de0`。
  - `0x5f1804-0x5f1866`: 状態 getter ではなく actor vtable `+0x164` / `+0x18c` などで条件分岐（actor が player 等）。
  - **+0x11D への参照あり**: `0x5f187b: mov ecx,[esi+0x58]; mov eax,[ecx]; mov edx,[eax+0x36c]; call edx`（process の状態取得）→ `0x5f1888: cmp eax,0x4; 0x5f188b: je 0x5f18c0`（**state 4 なら対象クリア処理をスキップ**）。state 4 でなく、新 pkg 型が `0x16`/`0x17` でなければ対象アクターの vtable `+0x38c(0)` と process `+0x384(0)` を呼ぶ（`0x5f1898-0x5f18be`）。切替後 `0x5f18c0-0x5f18f8` で process vtable `+0x178(newPkg)`・`+0x17c(0)`、actor vtable `+0x40(0x80000)`、process vtable `+0xd0(0)`、`0x5e7be0`。
  - 旧パッケージの終了: Follow 型のずれ等で `0x5f167e-0x5f1688` および `0x5f17a6-0x5f17ea` で旧 pkg vtable `+0x10(1)`（割り込み終了）を呼ぶ。
- **状態 `+0x11D` はパッケージ切替そのものでは 0 に戻されない**。`0x648e40`・`0x5f1590`・`0x649340` のいずれにも `+0x11d]` 書込みはない（`grep +0x11d]` に該当なし）。切替でリセットされるのは `[process+4]`（行動列 index）と `[process+0xc]`（時刻）が主。
- 状態のクリアは `0x650030` の条件分岐（§3.2）、`0x63ac57` の 4/9→0（§3.7）、`0x654f10` の 0 リセット（§3.3）、`0x655bf0` の 0 リセット（§3.5）、`0x656c90` の 0 クリア（§3.6）、`0x601b80` 系の cleanup setter 0（`0x601f34`、`0x5e9d40` の `0x5ea02f`、`0x5f0410` の `0x5f04fd/0x5f0518`、`0x5f1b50` の `0x5f1de9` 等）で行われる。

#### 5.2 再開時の状態復帰（save/load・複製）

- **save writer**: `0x651140`（vtable `+0x3f4`、HighProcess は `0x6324f0` から `0x632504: call 0x651140`）は `0x45b9a0(保存ライタ, &field, size)` を順に呼ぶ。`0x65138b-0x651392`:
```text
651383: mov ecx,ds:0xb33b00
651389: push 0x1
65138b: lea eax,[esi+0x11d]
651391: push eax
651392: call 0x45b9a0        ; +0x11d を 1 バイト保存
```
  同じ並びの前後で `+0x138`（2B, `0x651377`）、`+0x124`（1B, `0x651399`）、`+0x120`（FormID 4B, `0x6513ab-0x6513cd`）、`+0x134`（word, `0x6513d2`）、`+0x136`（byte, `0x6513e7`）、`+0x128..0x130`（位置 12B）、`+0x11c`（1B, `0x651451`）を保存。
- **save reader**: `0x6564c0`（vtable `+0x3f8`、HighProcess は `0x63ed20` から `0x63ed39: call 0x6564c0`）は `0x4534d0(読込, &field, size)` で同じ順に戻す。`0x65682b-0x656834`:
```text
65682b: push 0x1
65682d: lea edx,[esi+0x11d]
656833: push edx
656834: call 0x4534d0        ; +0x11d を 1 バイト復元
```
  続けて `+0x124`（1B, `0x656841`）、`+0x120`（4B → `[esi+0x120]`, `0x656869`）、`+0x136`（`0x6568b4-0x6568c1`）、位置 `+0x128`（`0x6568ab-0x6568d9`）を復元。**したがってセーブ/ロードを跨いでも +0x11D の状態値はそのまま復元される。**
- **プロセス複製**: `0x64b650` は `esi`→`edi` に状態をコピー:
```text
64b88e: mov al,BYTE PTR [esi+0x11d]
64b894: mov BYTE PTR [edi+0x11d],al
64b89a: mov ecx,DWORD PTR [esi+0x120]
64b8a0: mov DWORD PTR [edi+0x120],ecx
64b8a6: mov dl,BYTE PTR [esi+0x124]
64b8ac: mov BYTE PTR [edi+0x124],dl
```
（この関数の呼出し元は未確認。`0x64b88e` の直前 `0x64b87c-0x64b888` で vtable `+0x398` を呼び、`+0x180` 等もコピー）。
- **プロセスリセット**: `0x629b70` のパッケージ開始側リセット（`0x629c99-0x629d38`）は `+0x38c(0)`, `+0xbc(0)`, `+0x394(0)`, `+0x594(actor)`, `[esi+0x25d]=0`, `[esi+0x1b4/0x260/0x1b0/0x1e8]=0`, `[esi+0x1cc]=0`, `[esi+0x278]=0`, `[esi+0x2c]=0`, `[esi+0x244]=0` を消すが、**`+0x11d` は消さない**。

### 6. 複数パッケージの優先順位（質問 5）[確定(命令)＋部分確定]

#### 6.1 追加順と走査順（first-match）[確定(命令)]

- **PKID ロード時の追加**: NPC_ ローダ（`0x51dd00`）の `0x51de27: cmp eax,0x44494b50`（"PKID"）→ `0x51de40: mov edx,[ebp-0x8]` → `0x51de44: lea ecx,[esi+0x68]` → `0x51de47: call 0x468380`。CREA 系ローダ（`0x527e40`）も `0x528009: cmp eax,0x494b50` で同じ `0x468380` を呼ぶ。`0x468380` は `add ecx,0x10; jmp 0x568f20`、`0x568f20` は `jmp 0x67b1e0`。
- **`0x67b1e0` は末尾 append**:
```text
67b1e9: cmp DWORD PTR [ecx+0x4],0x0
67b1f5: mov esi,[eax]           ; 既存ノードを +4 で辿る
67b1f7: cmp DWORD PTR [esi+0x4],0x0
67b1fe: jne 0x67b1f5
67b200: cmp DWORD PTR [esi],0x0
67b203: je 0x67b22e             ; 先頭未設定なら [esi]=edi
67b205: push 0x8; call 0x401f00 ; 新ノード確保 (8B)
67b213: mov [eax],edi           ; node[0]=item
67b21c: mov [esi+4],eax         ; 旧末尾の next=新ノード
```
  ノード構造は `{+0: item, +4: next}`。`0x468670` は `+0x68+0x10`（=オブジェクトの `+0x78` 埋込み先頭ノード）を `ecx` に渡し、`0x569020` は `0x569070: mov eax,[esp+0x18]; mov edi,[eax]`（先頭 item）、`0x5691e9: mov eax,[ecx+4]`（next node）で末尾まで順に辿る。**PKID の出現順 = 評価順**で、`0x569020` にソートや優先度比較はない。
- 補助: `0x5e0340`（HighProcess `+0x14 0x64a380` の `0x64a424` から呼ばれる）は `0x4686c0`→`0x5692e0` を呼び、`0x5692e0` はリストを走査して PSDT 月/日/曜日/時間を将来時刻（`0x5e0340` が `GameHour` を渡す）と比較し、`0x567b80(pkgA, &pkgB+0x2c)` の戻りで隣接ノードを入れ替える（`0x5694f3-0x569506: call 0x567b80; 0x569503: cmp eax,1; 0x56950c: mov [ebx],esi; 0x569512: mov [ebp],edi`）。この関数の起動契機（vtable `+0x14` の呼出し元）と通常の `0x569020` 優先順位との関係は未確認。

#### 6.2 評価順の条件（再掲・フラグ/時間/CTDA）

`0x569020` の各ノード判定順は §2.3 のとおり:
```text
1) bit15(0x8000) / bit10(0x0400 Once per day) と 0x4200c0(actor+0x44, pkg)
2) bit2(0x0004 Must complete) と現行パッケージ一致 + 0x567280(actor)=process vtable+0xc0
3) PSDT 月(0xff可)・日(0可)・曜日(0xff可, 0..10 パターン)・時間窓(0x568eb0)
4) CTDA 0x56a950(pkg+0x34, actor, PTDT type0 値)（空リストは真）
→ 最初の一致を返す（first-match）。「優先度」フィールドは存在しない
```
- `0x649340` 側の追加制御: bit2 Must complete は型 3/4/5 なら時間窓計算（`0x64946a-0x6494b0`）、それ以外は `0xb152b0` 行 × `[process+4]` が `0x2c`（終端）になるまで切替を抑止（`0x649509-0x649532`）。bit1 Must reach location は `0x566dc0` の距離/時間判定（`0x64954a-0x649558`）。bit11 は割り込み（§5.1）、bit9 は PC 同セルなら切替中止（§5.1）。
- スケジュールは「評価候補のフィルタ」であり、同一条件成立内での順序付けには使われない（`0x569020` は最初の一致で即 return）。

---

## 陰性対照

### 陰性対照 1: Wander 1 件 vs Travel 1 件（実 FormID）[確定(命令)]

v932 の対照と同じ実 PACK を用いる。

```text
Wander: PACK 0x0009761C EDID=SEBruscusDannusWanderAtHome type=5 (Wander) owner NPC_ 0x15594
  PKDT 8B: 00 01 00 00 05 cd cd cd -> flags=0x00000100, type=5
  PLDT 12B: type=3 (Near editor location), FormID=0, radius=512
  PSDT 8B:  ff ff 00 14 0a 00 00 00 -> month=FF dow=FF date=0 time=0x14(20) duration=10
  subrecords: EDID,PKDT,PLDT,PSDT（CTDA なし）

Travel: PACK 0x000970E2 EDID=SE32GuardBoss type=6 (Travel) owner なし（PKID 参照 0 件）
  PKDT 8B: 02 20 00 00 06 00 00 00 -> flags=0x00002002 (bit1,bit13), type=6
  PLDT 12B: type=0 (Near reference), FormID=0x00097100, radius=0
  PSDT 8B:  ff ff 00 ff 00 00 00 00 -> month=FF dow=FF date=0 time=FF(any) duration=0
  subrecords: EDID,PKDT,PLDT,PSDT（CTDA なし）

参考（所有者あり Travel）: PACK 0x0000085C EDID=AleswellSakeepaBackToSheepfold type=6 owner NPC_ 0x2F85F
  flags=0x4, PLDT=(0,194536,0), PSDT=(255,255,0,17,0), CTDA=0
```

- **分類と action 列**: `0x5672a0` の type5 ハンドラ `0x5672cf: mov [esi+0x18],1` → 行 1 = `[0,1,44]`（action 0 → action 1 → 終端）。type6 ハンドラ `0x5672db: mov [esi+0x18],0` → 行 0 = `[0,44]`（action 0 → 終端）。[確定(命令)]
- **遷移・状態の違い**:
  - Wander は action 0 の後 action 1 を実行する。HighProcess action 1 は `0x63b356: push edi; mov ecx,esi; call 0x6384b0`。`0x6384b0` 内の `0x63892c: mov edx,[eax+0x370]` は `0x638932: push edi` の前に `0x63892a..` の分岐で setter を呼び、**条件成立時に process state 0 を書く**（`0x63892c-0x638935`、引数は `0x63892c` 直前の push で byte=0x7f, pkg=0, state=0, actor=edi）。
  - Travel は action 0 のみ（行 0 = `[0,44]`）。action 0 は `0x63acdc: mov edx,[esi]; mov edx,[edx+0x58c]; push -1; push 1; push [esp+0x14]; push edi; call edx` → vtable `+0x58c = 0x635f10` を呼ぶ。`0x635f10` の関数内には `+0x370]` / `+0x11d]` 参照は 0 件（grep 実測）。したがって Travel の action 0 は +0x11D を書き換えない。
  - **両者とも action 列に 22/23/24 を含まない**（行 1 `[0,1,44]`、行 0 `[0,44]`）ため、状態 5 には到達しない。Wander は action 1 経由で `0x6384b0`（state 0 書込みの可能性）を通る点が Travel との遷移差。
  - 共通: どちらも PKDT に bit15/bit2/bit10 はなく（Wander flags=0x100 は bit8、Travel 0x2002 は bit1+bit13）、CTDA なし。`0x569020` では bit15/bit10/bit2 の除外に当たらず、PSDT の time/duration 判定（Wander: time=20,duration=10 → end=30>24 で月日曜の翌日フラグ計算＋`0x568eb0(20,10,hour)`。Travel: time=0xFF で時間窓チェックなし）と CTDA 空リスト真（`0x56a510`）を経て選択され得る。

### 陰性対照 2: 件数 0 の PKDT 型と不正型の扱い [確定(命令)]

- ESM 7209 件で件数 0 の型（すべて 12..32）:

```text
type  name(0xB12988)              ESM件数  0x5672a0 の分類結果 [pkg+0x18] / 行
12    Combat                       0       12 / [9,44]
13    CombatLow                    0       0x567603 -> -1（警告）
14    Activate                     0       13 / [14,2,44]
15    Alarm                        0       11 / [8,15,36,43,44]
16    Flee                         0       0x567603 -> -1（警告）
17    Trespass                     0       20 / [15,21,44]
18    Dialogue                     0       10 / [2,13,12,44]
19    Spectator                    0       15 / [18,44]
20    ReactToDead                  0       0x567603 -> -1（警告）
21    GetUp from Chair/Bed         0       21 / [22,44]   ← 状態5経路（action22）
22    Mount Horse                  0       23 / [0,23,44] ← state4生成（action23）
23    Dis-mount Horse              0       24 / [24,44]   ← 状態5経路（action24）
24    Do Nothing                   0       25 / [25,44]
25    Cast Target Spell            0       27 / [0,28,27,26,44]
26    Cast Touch Spell             0       28 / [0,27,26,44]
27    Vampire Feed                 0       0x567603 -> -1（HighProcess 0x650030 が型0x1bを直接特例処理）
28    Surface                      0       33 / [26,34,42,33,44]
29    Search for Attacker          0       36 / [38,44]
30    Clear Mount Position         0       37 / [39,44]
31    Summon Creature Defend       0       38 / [40,44]
32    Movement Blocked             0       39 / [41,44]
```
- 型 >32 は `0x5672bf: cmp eax,0x20; 0x5672c2: ja 0x567603` で同じ -1 経路。ESM には存在しない。
- **[確定(命令)] 型 13,16,20,27 の -1 経路**: `0x567603: mov [esi+0x18],edi`（edi=-1）、`0x567606: cmp [esi+0x18],edi; jne`、`0x56760b-0x567631` で `0x4a7a60` に `0xa673b8` の文字列を渡す。文字列実測: `0xa673b8 = "Package '%s' is not a valid package because it is missing necessary Target Or Lo..."`（NUL まで）。HighProcess `0x63ab98: cmp DWORD PTR [ebx+0x18],0xffffffff; je 0x63ad44` で action switch を実行せず終了する。
- 型 27（Vampire Feed、ESM 0 件）は分類 -1 だが HighProcess `0x650030` 冒頭の `0x650063: cmp BYTE PTR [edi+0x20],0x1b` 特例があり、`[this+0x120]==0` でも `0x650030` の状態 0 経路が動く（`0x65006d` へ）。[確定(命令)]
- **条件が存在しない PACK**: 7209 件中 **3318 件**が CTDA/CTDT を 1 つも持たない（probe 実測: `zero_cond 3318`, `packs_with_cond 3891`; 型別内訳 `0:274,1:18,2:8,3:594,4:596,5:1097,6:406,7:8,8:302,9:10,10:1,11:4`）。この場合 `0x569020` は PTDT が無ければ target=0 として `0x56a950(pkg+0x34, actor, 0)` を呼び、条件リスト空のため `0x56a510` が **真（al=1）** を返し、CTDA 条件は通過する（`0x56a525` 初期値 1、`0x56a54f` 空判定、`0x56a607→0x56a72b→0x56a739→0x56a740`）。[確定(命令)]
- **範囲外状態値の安全動作**: 状態値 11..255 はコード上定義されていない。`0x650030` は状態 2..8 以外を `0x650422`（return 1）へ落とし、`0x654f10` は `0x6553ab` で 4/9 に正規化し、`0x656c90` は state-1>8 で `0x656ec2: ja 0x656f30` の既定経路を通る。いずれもテーブル外参照なし。[確定(命令)]

---

## 判定

```text
条件1 PKDT 型 0..11 分布 + 代表 FormID 3 件/型（実 ESM、v932 一致）
      → PASS（§1、/tmp/opencode/v944_probe_out.txt、7209 件、未知長 0、型 0..11 のみ）
条件2 0x569020 の判定順・フラグ/時間/CTDA・+0x11D との関係
      → PASS（§2.3、§2.1。0x569020 は +0x11D 非参照でパッケージ選択のみ）
条件3 状態 +0x11D の全数と遷移（0..10、遷移元/先、setter、プリアクション、正規化、保存/復元）
      → PASS（§3.1-3.7、0..10 の全値確認、16 超なし）
条件4 状態 5 の生成条件とパッケージ型（全 3 書込箇所、type 21/23、ESM 0 件）
      → PASS（§4.1-4.2、0x655011/0x655e95/0x655ea9、0x567561（type21→分類21）/0x567579（type23→分類24））
条件5 中断・再開（bit11 割り込み、bit9 PC 近傍継続、0x5f1590 切替、+0x11D 非リセット、save/load 1B 復元、clone コピー）
      → PASS（§5.1-5.2。ただし 0x64b650 呼出し元・0x5f1590 呼出し元の個別用途は部分確定）
条件6 優先順位（PKID append 順 first-match、優先度フィールドなし、スケジュールはフィルタ）
      → PASS（§6.1-6.2。0x5e0340/0x5692e0 の通常更新での起動契機は部分確定）
条件7 0x569020 が状態機械入口でない旨と正しい入口（0x629b70/0x650030/0x654d00/0x654f10/0x655590/0x655bf0/0x656c90）
      → PASS（§2.2）
条件8 陰性対照（Wander 0x9761C vs Travel 0x970E2 の action 列と状態書込み差、件数0型 12..32、不正型、CTDA 空の真返し）
      → PASS（陰性対照 1・2）
```

- 既存 v932 との差: v932 は PKDT flags/PKDT type 分布と 0x569020 の大枠・ゲート 0x629b70 の state 0/4/9・状態値の一部即値（0/1/4/6/9）まで。本調査は (a) 0x11D の全数 0..10 と全 setter 呼出し、(b) `0x650030`/`0x654f10`/`0x655590`/`0x655bf0`/`0x656c90` のジャンプ表実測、(c) 状態 5 の 3 書込箇所と type21/23 への帰着、(d) save 1B 復元と clone コピー、(e) PKID 末尾 append による first-match、(f) 型 12..32 の分類・不正型警告文字列、を追加した。[確定(命令)＋部分確定]

---

## 未確認

- 状態 1..10 の高レベル名称（「GetUp from Chair/Bed」「Mount/Dismount」等は分類・action からの対応付けで、状態番号自体に文字列名は付いていない）。特に `bl = ([this+0x136] < 10)` のペア {1..5}/{6..10} の意味は未確定（`[this+0x136]` は家具/アニメのインデックスと思われる: 文字列 `0xa72c28 = "Missing furniture dynamic idle for marker %d in the editor's idle manager."` と `0x650214` の呼出しが根拠。ただし `[推測]` を含む）。
- `0x685530` / `0x683d80` / `0x4aebe0` の厳密な数式（距離・角度・アニメ時間のどれか）は引数構造までで、意味名は未確認。`0xb36c18` は .data の実行時初期化グローバル（静的ファイル値は `0xba6ba9a4` で、実行時に何へ書かれるか未確認）。
- `0x602b60` の変数 state 引数 `ebx`（対象オブジェクト vtable `+0x18c` の戻り値）の値域は未確認。state 値全数を 0..10 としたのは setter 即値・直接書込み・分岐表に基づく。
- `0x5e02e0(actor,1)` / `0x5e02e0(actor,0)` が返すオブジェクトの厳密なクラス名（base の `+0x68+0x10` が PKID リスト保持先であることはローダ側 `0x51de47`/`0x528029` の `0x468380` 呼出しと `0x67b1e0` append で確認、クラス名は未確定）。
- `0x5e0340`（`0x64a380` から呼ぶ `0x5692e0` 経由の PSDT 比較・並べ替え）が通常の `0x569020` 選択より先に走るか後か、および `0x5f1590` の全呼出し元 34 箇所のうちどれが会話/スクリプト/パッケージ更新由来かの分類は未確認。
- `0x4fbf90` の event code `0x800` / `0x200` の意味（イベント名）はイベント配送先 `0x4fb580` の内部まで未追跡。
- `0x5f1590` の引数 `[esp+0x14]`（bl）・`[esp+0x18]` の呼出し側での意味は一部未確認。
- 型 0（Find）の分類 `+0x18` は PLDT/PTDT の型により 0..3,22,26 等へ分岐する複雑経路（`0x5672e7-0x567603`）で、本報告では代表 3 件の個別分類値は算出していない。type 0..11 の分類完全表は未作成。
- `0x64b650`（clone copy）の呼出し元と、セーブ復元後の再開時に `0x650030`/`0x649340` が復元状態 4/9/5/10 をどう処理するかの実機確認は未実施。

---

## 次

- 実装側（#292 範囲）への示唆:
  - `PKDT.type` は 0..11 の 12 値のみ ESM に存在し、状態 5 は ESM の PACK 型 0..11 からは直接到達しない（type 21/23 はランタイム内部パッケージ）。#292 で状態 5 を扱うなら、ESM パーサではなくランタイムの action 22/24（type 21/23 相当）生成側の実装・テストデータが必要。
  - `+0x11D` は state (1B) + `+0x120` target (4B FormID/ポインタ) + `+0x124` index (1B) + `+0x134` word + `+0x136` byte の組で扱うのが実装と一致。系は 0/4/9 をゲートにした 0..10 の 11 値、save/load では 1 バイトそのまま保存・復元、clone では 0x64b88e でコピー。
  - パッケージ選択の優先順位は PKID の出現順 first-match（優先度フィールドなし）。時間帯 PSDT は候補フィルタで、`time+duration>24` の翌日 month/date/dow 補正と `0x568eb0` の窓判定（`time==hour_int` 真、end<24 は `time< h <end`、end>=24 は `h>time || h<end-24`）を移植する必要がある。CTDA 空リストは真。
- 追加 RE が必要なら:
  1. `0x5e02e0` の戻りクラス判別（vtable 参照）と `0x64b650` 呼出し元の特定。
  2. `0x683d80`/`0x685530` の引数と角度/距離の式確定（`0xb36c18` の実行時初期化点を探す）。
  3. type 0（Find）の分類完全マッピングと type 1/2 の PTDT 型別分類確定。
  4. `0x5e0340`/`0x5692e0` の並べ替えがどのタイミングで走るか（vtable `+0x14` 呼出し元）。

---

## 停止条件

- **「入口が 0x569020 でなければ正しい入口を書いて止まる」: 該当する。** `0x569020` は +0x11D 状態機械の入口ではなくパッケージ選択関数（+0x11D 非参照）。正しい入口は `0x629b70`（HighProcess vtable `+0x18`、状態 0/4/9 ゲート）→`0x649340`（パッケージ更新）→`0x648e40`→`0x569020`（選択）、および状態更新は `0x63a210`（vtable `+0x10`）から `0x650030`（`+0x1b4`）・`0x654f10`・`0x655590`（`+0x560`）・`0x655bf0`（`+0x564`）・`0x656c90`（`+0x400`）、書込みは setter `0x654d00`（vtable `+0x370`）。本報告は上記の正しい入口を明記した上で、依頼された 1..5 と陰性対照の実測範囲を記載して停止する。
- **「状態値が 16 超で全数表にして止まる」: 非該当。** 定義状態は 0..10 の 11 値（16 超の状態値なし）。
