id: v1016
title: v1016 — SCPT 全走査の命令コード頻度と v1013 未確定上位 20 命令のハンドラ実命令確定
claim: vanilla Oblivion.esm の SCPT 2,393 件を v1013 の SCDA 形式（0x001C のみ固定 4B）で全件走査し、65,628 命令・141 種・807,893 B を再現できた。頻度表は 511 コード（実出現 141 + 出現 0 の 370）を tmp/re/v1016_opcode_freq.tsv に出力した。v1013 で confidence=確定(表) だった 111 命令のうち頻度上位 20 件（0x1056 StartConversation 160 回 〜 0x10EC SetGhost 75 回、合計 2,217 回）は、関数表の argdesc とハンドラ 0x4FAE80 引数取り込み・実命令列から引数数/型と副作用呼出を確定できた。走査対象を 1 スクリプト（0x0009764C）に絞ると 42 命令へ減り、コード 0 の 00 00 00 00 を混ぜた入力は invalid opcode 0x0000 で拒否された。
status: confirmed
kind: 部分確定
targets: 0x4FAE80, 0x50AE10, 0x505FE0, 0x511FA0, 0x5062D0, 0x50E320, 0x501960, 0x503A50, 0x509490, 0x503BC0, 0x504A10, 0x5162B0, 0x512CA0, 0x504B00, 0x514B50, 0x5062B0, 0x5075A0, 0x501D30, 0x5061B0, 0x50AFD0, 0x505A30, 0x4E51F0, 0x4DA4F0, 0x4212E0, 0x5E0E10, 0x5E8EC0, 0x6005F0, 0x4F4E20, 0x423660, 0x423970, 0x678D30, 0x678E70, 0x6AE0A0, 0x44A7D0, 0x4F9FB0
evidence: 確定(命令), 確定(表+命令), 確定(表), 確定(データ), 部分確定
created: 2026-12-19
split: none

# v1016 — SCPT 全走査の命令コード頻度と v1013 未確定上位 20 命令の意味

対象: `/mnt/d/re/Oblivion.esm`、`/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/objdump_text.txt`。前提は `tmp/re/v1013_script_vm.md` と `tmp/re/v1013_script_opcodes.tsv`。read-only（repo 外 probe は `/tmp/opencode/v1016_*.py`、`app/`・`rust/` 未編集、commit なし）。

## 1. 全 SCPT 走査と頻度表

走査 probe: `/tmp/opencode/v1016_scan.py`。SCDA は `[u16 opcode][u16 argLen][argLen bytes]`、`0x001C` のみ固定 4 B `[1C 00][u16 refSlot]`。opcode は制御 `0x10..0x1E` と、EXE 関数表 `0xB0AF48` の idx 31..531（impl 非 0）から読んだ opid を有効集合にした。block 用 idx 0..30、fence idx 162、sentinel idx 532 は SCDA 命令として扱わない。

実測（probe 出力原文）:

```text
table rows=533 FUNC_OPIDS=496 CONTROL_OPIDS=15 VALID=511
SCPT=2393 decoded=2393 fail=0 bytes=807893 insns=65628 distinct=141
CHECK v1013 insns_match=True distinct_match=True bytes_match=True
WROTE /mnt/c/Users/hiroki.kogarumai/Oblivion_Android/tmp/re/v1016_opcode_freq.tsv rows=511 zero_rows=370
```

- 出力: `tmp/re/v1016_opcode_freq.tsv`（列 `コード / 出現数 / スクリプト数`、511 行 + ヘッダ。出現数降順・コード昇順）。
- 内訳（実測）: 制御 10 種 = 52,966 回、関数/コンソール 131 種 = 12,662 回、合計 65,628 回・141 種。テーブル 511 行のうち出現 0 は 370 行（未使用制御 5 + 未出現の関数/コンソール 365）。
- 頻度上位 10: `0x0015 Set 12098 (1770 script)`, `0x0019 EndIf 10530 (2024)`, `0x0016 If 10480 (2021)`, `0x001C RefPrefix 5647 (1173)`, `0x0010 Begin 4344 (2321)`, `0x0011 End 4344 (2321)`, `0x001D Prologue 2393 (2393)`, `0x0018 ElseIf 1986 (503)`, `0x1039 SetStage 1391 (727)`, `0x0017 Else 953 (571)`。

## 2. v1013 未確定上位 20 件の確定

`tmp/re/v1013_script_opcodes.tsv` で `confidence=確定(表)` の 111 行を頻度降順に並べ、上位 20 件を対象にした（20 位 0x10EC の 75 回、21 位 0x10CC は 68 回）。共通 ABI はハンドラ呼出 `0x5172C6: ff d1 call ecx` の 8 引数で、スクリプト側実引数は `0x4FAE80` が関数表 entry+0x14 の argdesc（各 12 B = 名前ポインタ / 型番号 / フラグ）に従って評価しローカルへ書く。以下で `param_3` は暗黙オブジェクト（handler 第 3 引数、`[esp+0xc]`）。

| opcode | 名前 | impl | 出現 / script | argn | argdesc（名前, 型番号, フラグ） | 判定 |
|---|---|---|---:|---:|---|---|
| 0x1056 | StartConversation | 0x50AE10 | 160 / 107 | 2 | Actor(6,0), Topic(13,1) | 確定(表+命令) |
| 0x1123 | PlayMagicShaderVisuals | 0x505FE0 | 148 / 110 | 2 | Effect Shader ID(37,0), Time(optional)(2,1) | 確定(表+命令) |
| 0x1064 | PickIdle | 0x511FA0 | 146 / 56 | 0 | - | 確定(表+命令) |
| 0x112B | DisableLinkedPathPoints | 0x5062D0 | 130 / 69 | 0 | - | 確定(表+命令) |
| 0x1146 | Reset3DState | 0x50E320 | 125 / 123 | 0 | - | 確定(表+命令) |
| 0x108B | KillActor | 0x501960 | 121 / 73 | 1 | Actor (optional)(6,1) | 確定(表+命令) |
| 0x1053 | ModDisposition | 0x503A50 | 120 / 53 | 2 | Actor(6,0), Value(1,0) | 確定(表+命令) |
| 0x1026 | PlaySound | 0x509490 | 111 / 46 | 1 | Sound(12,0) | 確定(表+命令) |
| 0x105A | SetAlert | 0x503BC0 | 105 / 54 | 1 | Integer(1,0) | 確定(表+命令) |
| 0x1072 | Lock | 0x504A10 | 105 / 72 | 2 | Integer (Optional)(1,1) x2 | 確定(表+命令) |
| 0x10EE | EquipItem | 0x5162B0 | 105 / 27 | 2 | ObjectID(3,0), Flag(1,1) | 確定(表+命令) |
| 0x1124 | PlayMagicEffectVisuals | 0x512CA0 | 104 / 52 | 2 | Magic Effect(31,0), Time(optional)(2,1) | 確定(表+命令) |
| 0x1073 | UnLock | 0x504B00 | 102 / 85 | 1 | Integer (Optional)(1,1) | 確定(表+命令) |
| 0x1025 | PlaceAtMe | 0x514B50 | 97 / 41 | 4 | ObjectID(21,0), Count(1,1), Distance(1,1), Direction(1,1) | 確定(表+命令) |
| 0x112A | EnableLinkedPathPoints | 0x5062B0 | 97 / 71 | 0 | - | 確定(表+命令) |
| 0x1117 | SetOwnership | 0x5075A0 | 96 / 48 | 1 | Owner(optional)(36,1) | 確定(表+命令) |
| 0x1017 | StopCombat | 0x501D30 | 93 / 49 | 0 | - | 確定(表+命令) |
| 0x1125 | StopMagicShaderVisuals | 0x5061B0 | 90 / 50 | 1 | Effect Shader ID(37,0) | 確定(表+命令) |
| 0x105C | Look | 0x50AFD0 | 87 / 28 | 1 | ObjectReferenceID(4,0) | 確定(表+命令) |
| 0x10EC | SetGhost | 0x505A30 | 75 / 46 | 1 | Integer(1,0) | 確定(表+命令) |

### 0x1056 StartConversation — impl 0x0050AE10（132 insns）
- 引数: 2 個（`Actor` 型 6、`Topic` 型 13）。`0x50AE51` の `call 0x4FAE80` で 2 値をローカルへ取り込む。
- 副作用: `param_3` と Actor 引数をそれぞれ `0x9832E6` で解決し（`0x50AE72` / `0x50AE8C`）、両者のフォームフラグ bit11 を `shr eax,0xb; test al,1`（`0x50AEA9` / `0x50AEAC`、`0x50AEBA`）で拒否、`param_3` の vtable+0x18C が 9 なら拒否（`0x50AECD` / `0x50AECF`）。続いて `param_3` の vtable+0x2F4 を `(Actor値, 0, Topic値)` で call（`0x50AEEE`）。成功時は player 比較と同一性検査後、`0x5660A0`・`0x4268B0`・`0x5E0380`・`0x5F1590` を経て vtable+0x188 を `(Topic値, 1)` で call（`0x50AF7C`）。`mov al,1`。
- 実命令抜粋:
```text
0x0050AE51: e8 2a 00 ff ff  call 0x004FAE80
0x0050AE72: e8 6f 84 47 00  call 0x009832E6
0x0050AE8C: e8 55 84 47 00  call 0x009832E6
0x0050AEA9: c1 e8 0b        shr eax,0xb
0x0050AEAC: a8 01           test al,0x1
0x0050AECD: ff d0           call eax
0x0050AECF: 83 f8 09        cmp eax,0x9
0x0050AEEE: ff d2           call edx
0x0050AF10: e8 8b b1 05 00  call 0x005660A0
0x0050AF4F: e8 5c b9 f1 ff  call 0x004268B0
0x0050AF5B: e8 20 54 0d 00  call 0x005E0380
0x0050AF63: e8 28 66 0e 00  call 0x005F1590
0x0050AF7C: ff d2           call edx
0x0050AF7F: b0 01           mov al,0x1
```

### 0x1123 PlayMagicShaderVisuals — impl 0x00505FE0（150 insns）
- 引数: 2 個（`Effect Shader ID` 型 37、`Time(optional)` 型 2）。時間の既定値は `0x506009: fld DWORD PTR ds:0xa30634`（実データ `00 00 80 bf` = -1.0f）。
- 副作用: `0x506044` で `call 0x4FAE80`。`param_3` が null なら player `0xb333C4`（`0x506066`）。`0x6ECC80` と `0x43F8C0` の確認後、`push 0x4c; call 0x401F00` で 0x4c B 確保（`0x50609D` / `0x50609F`）、`0x6A0980` でシェーダ効果オブジェクト生成（`0x5060C7`）。`vtable+0x68` が真なら `0x678D30` で登録（`0x5060ED`）、偽なら vtable[0](1) で破棄（`0x506142`）。デバッグ時は文字列 `0xA4BCB8` / `0xA4BC60` / `0xA4BC8C` / `0xA4BC2C` を `0x579B60` で出す。
- 実命令抜粋:
```text
0x00506009: d9 05 34 06 a3 00  fld DWORD PTR ds:0xa30634
0x00506044: e8 37 4e ff ff     call 0x004FAE80
0x00506066: 8b 3d c4 33 b3 00  mov edi,DWORD PTR ds:0xb333c4
0x0050606E: e8 0d 6c 1e 00     call 0x006ECC80
0x0050607C: e8 3f 98 f3 ff     call 0x0043F8C0
0x0050609D: 6a 4c              push 0x4c
0x0050609F: e8 5c be ef ff     call 0x00401F00
0x005060C7: e8 b4 a8 19 00     call 0x006A0980
0x005060E1: ff d0              call eax
0x005060ED: e8 3e 2c 17 00     call 0x00678D30
```

### 0x1064 PickIdle — impl 0x00511FA0（89 insns）
- 引数: 0 個（`0x4FAE80` 呼出なし）。
- 副作用: `0x511FB7` で `call 0x9832E6` により `param_3` を解決。actor+0x58 が非 null であることを確認（`0x511FC9`）し、vtable+0xCC の結果を用いて `0x521450`（`0x511FE6`）でアイドル/パッケージを解決。無ければ即 `mov al,1` で返る。`0x472EA0`（`0x512010`）、条件付き `0x520200`（`push 3` at `0x51204B` / call `0x51204F`）、`0x477DB0`（`0x512059`）を呼び、デバッグ時は `0xA4D498`（`"Picked Idle '%s' (%08X) file: %s"`）を `0x579B60` で出す（`0x512089`）。
- 実命令抜粋:
```text
0x00511FA0: 8b 44 24 0c     mov eax,DWORD PTR [esp+0xc]
0x00511FB7: e8 2a 13 47 00  call 0x009832E6
0x00511FC9: 8b 4d 58        mov ecx,DWORD PTR [ebp+0x58]
0x00511FE6: e8 65 f4 00 00  call 0x00521450
0x00512010: e8 8b 0e f6 ff  call 0x00472EA0
0x0051204B: 6a 03           push 0x3
0x0051204F: e8 ac e1 00 00  call 0x00520200
0x00512059: e8 52 5d f6 ff  call 0x00477DB0
0x00512089: e8 d2 7a 06 00  call 0x00579B60
```

### 0x112B DisableLinkedPathPoints — impl 0x005062D0（9 insns）
- 引数: 0 個。
- 副作用: `param_3` が非 null のときだけ `0x4E51F0(param_3, 0)` を呼ぶ（`0x5062D8` / `0x5062DA` / `0x5062DB`）。`0x4E51F0` は `[0xB333A0]+0x34` 経由で `0x4E5170` を呼ぶヘルパ。`mov al,1`。
- 実命令（全文）:
```text
0x005062D0: 8b 44 24 0c  mov eax,DWORD PTR [esp+0xc]
0x005062D4: 85 c0        test eax,eax
0x005062D8: 6a 00        push 0x0
0x005062DA: 50           push eax
0x005062DB: e8 10 ef fd ff  call 0x004E51F0
0x005062E3: b0 01        mov al,0x1
0x005062E5: c3           ret
```

### 0x112A EnableLinkedPathPoints — impl 0x005062B0（9 insns）
- 引数: 0 個。
- 副作用: 0x112B と同一構造で第 2 引数だけ 1（`0x5062B8: push 0x1` / `0x5062BB: call 0x4E51F0`）。`param_3` 非 null 時のみ。
- 実命令（全文）:
```text
0x005062B0: 8b 44 24 0c  mov eax,DWORD PTR [esp+0xc]
0x005062B4: 85 c0        test eax,eax
0x005062B8: 6a 01        push 0x1
0x005062BA: 50           push eax
0x005062BB: e8 30 ef fd ff  call 0x004E51F0
0x005062C3: b0 01        mov al,0x1
0x005062C5: c3           ret
```

### 0x1146 Reset3DState — impl 0x0050E320（11 insns）
- 引数: 0 個。
- 副作用: `param_3` 非 null 時、`0x4DA4F0(param_3)`（`0x50E32B`）を呼んでから `lea ecx,[param_3+0x44]; call 0x4212E0`（`0x50E330` / `0x50E333`）。`0x4212E0` は `push 0x4B; call 0x41E160` で extra type 0x4B を処理する。`mov al,1`。
- 実命令（全文）:
```text
0x0050E320: 56           push esi
0x0050E321: 8b 74 24 10  mov esi,DWORD PTR [esp+0x10]
0x0050E325: 85 f6        test esi,esi
0x0050E327: 74 0f        je 0x50E338
0x0050E329: 8b ce        mov ecx,esi
0x0050E32B: e8 c0 c1 fc ff  call 0x004DA4F0
0x0050E330: 8d 4e 44     lea ecx,[esi+0x44]
0x0050E333: e8 a8 2f f1 ff  call 0x004212E0
0x0050E338: b0 01        mov al,0x1
0x0050E33A: 5e           pop esi
0x0050E33B: c3           ret
```

### 0x108B KillActor — impl 0x00501960（47 insns）
- 引数: 1 個 optional（`Actor (optional)` 型 6、フラグ 1）。
- 副作用: `0x501992` で `call 0x4FAE80`。`param_3` を `0x9832E6` で解決（`0x5019B0`）し、非 null なら `0x5019C9` で `0x6005F0` を `ecx=actor`、スタックに optional Actor 値と `fldz` で作った 0.0f（`0x5019BC` / `0x5019C3`）で呼ぶ。`mov al,1`。
- 実命令抜粋:
```text
0x00501992: e8 e9 94 ff ff  call 0x004FAE80
0x005019B0: e8 31 19 48 00  call 0x009832E6
0x005019BC: d9 ee           fldz
0x005019BE: 51              push ecx
0x005019C3: d9 1c 24        fstp DWORD PTR [esp]
0x005019C6: 51              push ecx
0x005019C9: e8 22 ec 0f 00  call 0x006005F0
0x005019CE: b0 01           mov al,0x1
```

### 0x1053 ModDisposition — impl 0x00503A50（63 insns）
- 引数: 2 個（`Actor` 型 6、`Value` 型 1）。
- 副作用: `0x503A91` で `call 0x4FAE80`。`0x9832E6(param_3)` で暗黙オブジェクトを解決（`0x503AAC`）、`fild DWORD PTR [esp+8]`（`0x503AC0`）で Value を float 化し、解決オブジェクトの vtable+0x374 を `(Actor値, float(Value))` で call（`0x503ACD` / `0x503AD3`）。続けて `0x4F4E20`（`0x503AE2`）を呼ぶ。失敗時は `xor al,al`（`0x503AEF`）、成功時は `0x4F4E20` の戻り値をそのまま返す。
- 実命令抜粋:
```text
0x00503A91: e8 ea 73 ff ff  call 0x004FAE80
0x00503AAC: e8 35 f8 47 00  call 0x009832E6
0x00503AC0: db 44 24 08     fild DWORD PTR [esp+0x8]
0x00503ACD: 8b 82 74 03 00 00  mov eax,DWORD PTR [edx+0x374]
0x00503AD3: ff d0           call eax
0x00503AE2: e8 39 13 ff ff  call 0x004F4E20
0x00503AEF: 32 c0           xor al,al
```

### 0x1026 PlaySound — impl 0x00509490（50 insns）
- 引数: 1 個（`Sound` 型 12）。
- 副作用: `0x50949F` で `ds:0xB33398` の `+0x24` を取り、null なら即 `mov al,1`（`0x5094A4` / `0x50950F`）。`0x5094CE` で `call 0x4FAE80`。評価値のフォーム `+0xC`（`0x5094DA` / `0x5094DE`）を、`ecx=receiver`・スタック `(value, 0x101, 0)`（push 順は `0`, `0x101`, `value`）で `0x6AE0A0` に渡し（`0x5094E1..EB`）、返ったハンドルを非 null なら `0x6B7190`（`0x5094FA`）、`0x6B73E0`（`0x509501`）、`0x401F20`（`0x509507`）へ順に渡す。`mov al,1`。
- 実命令抜粋:
```text
0x0050949F: 8b 70 24        mov esi,DWORD PTR [eax+0x24]
0x005094CE: e8 ad 19 ff ff  call 0x004FAE80
0x005094DA: 8b 44 24 04     mov eax,DWORD PTR [esp+0x4]
0x005094DE: 8b 40 0c        mov eax,DWORD PTR [eax+0xc]
0x005094E1: 6a 00           push 0x0
0x005094E3: 68 01 01 00 00  push 0x101
0x005094EB: e8 b0 4b 1a 00  call 0x006AE0A0
0x005094FA: e8 91 dc 1a 00  call 0x006B7190
0x00509501: e8 da de 1a 00  call 0x006B73E0
0x00509507: e8 14 8a ef ff  call 0x00401F20
```

### 0x105A SetAlert — impl 0x00503BC0（47 insns）
- 引数: 1 個（`Integer` 型 1）。
- 副作用: `0x503BF2` で `call 0x4FAE80`。`0x9832E6(param_3)`（`0x503C14`）で解決した actor に対し、引数 `> 0` を `setg cl`（`0x503C20` / `0x503C25`）で bool 化し、`0x5E0E10` を `ecx=actor` で call（`0x503C2B`）。`0x5E0E10` は `[ecx+0x58]` があればその vtable+0x214 へ jmp する。`mov al,1`。
- 実命令抜粋:
```text
0x00503BF2: e8 89 72 ff ff  call 0x004FAE80
0x00503C14: e8 cd f6 47 00  call 0x009832E6
0x00503C20: 83 7c 24 04 00  cmp DWORD PTR [esp+0x4],0x0
0x00503C25: 0f 9f c1        setg cl
0x00503C29: 8b c8           mov ecx,eax
0x00503C2B: e8 e0 d1 0d 00  call 0x005E0E10
0x00503C30: b0 01           mov al,0x1
```

### 0x1072 Lock — impl 0x00504A10（85 insns）
- 引数: 2 個 optional（どちらも `Integer (Optional)` 型 1、フラグ 1）。
- 副作用: `0x504A58` で `call 0x4FAE80`。`0x4D8260(param_3, 4)` が真なら `(param_3, 0, 1)` で `0x4DE460` を呼ぶ（`0x504A64..77`）。`0x4D7740(param_3)` で鍵データを取得し、無ければ `0x4DBDF0(param_3)` で生成（`0x504A7E` / `0x504A89`）。2 つ目の引数 `[esp+0x14]` が非 0 なら鍵データ `+0` の byte に書き（`0x504A8E..96`）、`+8` bit0 を `or` で立て（`0x504A98`）、`0x4D9070`（`0x504A9E`）を呼ぶ。1 つ目の引数 `[esp+4] > 0` なら `0x4D7630` → `0x42B5F0(..., 0)`（`0x504AA3..BA`）。最後に vtable+0x90 を `(param_3, 1)` で call（`0x504ACB`）、デバッグ時 `0xA4BB40`（`"Locked %s with lock level %d"`）を `0x579B60`。
- 実命令抜粋:
```text
0x00504A58: e8 23 64 ff ff  call 0x004FAE80
0x00504A64: 6a 04           push 0x4
0x00504A68: e8 f3 37 fd ff  call 0x004D8260
0x00504A71: 6a 01           push 0x1
0x00504A77: e8 e4 99 fd ff  call 0x004DE460
0x00504A7E: e8 bd 2c fd ff  call 0x004D7740
0x00504A89: e8 62 73 fd ff  call 0x004DBDF0
0x00504A8E: 8b 4c 24 14     mov ecx,DWORD PTR [esp+0x14]
0x00504A96: 88 08           mov BYTE PTR [eax],cl
0x00504A98: 80 48 08 01     or BYTE PTR [eax+0x8],0x1
0x00504A9E: e8 cd 45 fd ff  call 0x004D9070
0x00504AA3: 83 7c 24 04 00  cmp DWORD PTR [esp+0x4],0x0
0x00504AAC: e8 7f 2b fd ff  call 0x004D7630
0x00504AB5: 6a 00           push 0x0
0x00504ABA: e8 31 6b f2 ff  call 0x0042B5F0
0x00504ACB: ff d0           call eax
0x00504AE8: e8 73 50 07 00  call 0x00579B60
```

### 0x10EE EquipItem — impl 0x005162B0（174 insns）
- 引数: 2 個（`ObjectID` 型 3、`Flag` 型 1）。
- 副作用: `0x51630E` で `call 0x4FAE80`。`param_3` を `0x9832E6` で解決（`0x516343`）。ObjectID が 0 なら `0xA4DA88`（`"EquipItem in script '%s' failed to generate an item."`）を push して `0x4A7A60` を call（`0x51648F` / `0x516494`）。actor が居る場合は `0x41E6F0`（`0x516371`）、`0x485E80(item, 1, 0)`（`0x516384`）、装備済み判定 `0x41DF10`（`0x51639C`）を行い、装備済みなら `0x41F370(flag)`（`0x51647B`）、そうでなければ `0x5FAEA0(item, 1, 0, 1, flag)`（`0x5163C1`）。対象が player なら `"%s %s."` を組んで `0x57ACC0`・`0x5E7230`・`0x668CC0`、player vtable+0x42C を `(player,1,0,0)` で call（`0x516456`）、`0x57A3B0(0)`（`0x516459`）。`mov al,1`。
- 実命令抜粋:
```text
0x0051630E: e8 6d 4b fe ff  call 0x004FAE80
0x00516343: e8 9e cf 46 00  call 0x009832E6
0x00516371: e8 7a 83 f0 ff  call 0x0041E6F0
0x00516384: e8 f7 fa f6 ff  call 0x00485E80
0x0051639C: e8 6f 7b f0 ff  call 0x0041DF10
0x005163C1: e8 da 4a 0e 00  call 0x005FAEA0
0x0051648F: 68 88 da a4 00  push 0xa4da88
0x00516494: e8 c7 15 f9 ff  call 0x004A7A60
0x0051647B: e8 f0 8e f0 ff  call 0x0041F370
0x0051641D: e8 9e 48 06 00  call 0x0057ACC0
0x00516431: e8 fa 0d 0d 00  call 0x005E7230
0x00516456: ff d0           call eax
0x00516459: e8 52 3f 06 00  call 0x0057A3B0
```

### 0x1124 PlayMagicEffectVisuals — impl 0x00512CA0（250 insns）
- 引数: 2 個（`Magic Effect` 型 31、`Time(optional)` 型 2）。時間の既定値は `0x512CCB: fld DWORD PTR ds:0xa30634`（-1.0f）。
- 副作用: `0x512D06` で `call 0x4FAE80`。`param_3` が null なら player `0xB333C4`（`0x512D2A`）。`0x43F8C0`（`0x512D40`）と vtable+0x154（`0x512D57`）の結果で経路分岐。分岐先 `0x512ECF` では効果オブジェクト補助 `0x449190`、`push 0x38; call 0x401F00`（`0x512EE3`）、`0x69E4F0`（`0x512F1A`）を使う。もう一方は座標・回転計算後、`push 0x20; call 0x401F00`（`0x512DF9`）、`0x5713F0`（`0x512E69`）を使う。両経路とも `0xA4D620`（`"SpecialIdle_HitEffect"`）を push して `0x570C00`（`0x512E74` / `0x512E83`）、`0x678D30` で登録（`0x512E8E`）。デバッグ時は `0xA4D5F8` / `0xA4D5A0` / `0xA4D5CC` / `0xA4D56C` を `0x579B60` で出す。
- 実命令抜粋:
```text
0x00512CCB: d9 05 34 06 a3 00  fld DWORD PTR ds:0xa30634
0x00512D06: e8 75 81 fe ff     call 0x004FAE80
0x00512D2A: 8b 35 c4 33 b3 00  mov esi,DWORD PTR ds:0xb333c4
0x00512D40: e8 7b cb f2 ff     call 0x0043F8C0
0x00512ECF: 8b 44 24 14        mov eax,DWORD PTR [esp+0x14]
0x00512ED7: 8d 48 18           lea ecx,[eax+0x18]
0x00512EE3: 6a 38              push 0x38
0x00512F1A: e8 d1 b5 18 00     call 0x0069E4F0
0x00512DF9: e8 02 f1 ee ff     call 0x00401F00
0x00512E69: e8 82 e5 05 00     call 0x005713F0
0x00512E74: 68 20 d6 a4 00     push 0xa4d620
0x00512E83: e8 78 dd 05 00     call 0x00570C00
0x00512E8E: e8 9d 5e 16 00     call 0x00678D30
```

### 0x1073 UnLock — impl 0x00504B00（61 insns）
- 引数: 1 個 optional（`Integer (Optional)` 型 1、フラグ 1）。
- 副作用: `0x504B39` で `call 0x4FAE80`。`0x4D7740(param_3)`（`0x504B47`）が非 null なら鍵データ `+8` から bit0 を `and 0xFE` で落とす（`0x504B50`）。`0x4D9070`（`0x504B56`）を呼び、引数 `[esp+0x10] > 0` なら `0x4D7630` → `0x42B5F0(..., 1)`（`0x504B5B..72`）。vtable+0x90 を `(param_3, 1)` で call（`0x504B83`）。デバッグ時は `0xA4BB60`（`"Unlocked %s "`）を push（`0x504B96`）して `0x579B60`。`mov al,1`。
- 実命令抜粋:
```text
0x00504B39: e8 42 63 ff ff  call 0x004FAE80
0x00504B47: e8 f4 2b fd ff  call 0x004D7740
0x00504B50: 80 60 08 fe     and BYTE PTR [eax+0x8],0xfe
0x00504B56: e8 15 45 fd ff  call 0x004D9070
0x00504B5B: 83 7c 24 10 00  cmp DWORD PTR [esp+0x10],0x0
0x00504B64: e8 c7 2a fd ff  call 0x004D7630
0x00504B6D: 6a 01           push 0x1
0x00504B72: e8 79 6a f2 ff  call 0x0042B5F0
0x00504B83: ff d0           call eax
0x00504B96: 68 60 bb a4 00  push 0xa4bb60
```

### 0x1025 PlaceAtMe — impl 0x00514B50（ret 0x51532F まで）
- 引数: 4 個（`ObjectID` 型 21、`Count` 型 1 フラグ 1、`Distance` 型 1 フラグ 1、`Direction` 型 1 フラグ 1）。呼出前に `0x514BEB..BFE` で既定値（ObjectID=0, Count=1, Distance=0, Direction=0 相当の 4 スロット）を設定し、`0x514C05` で `call 0x4FAE80`。
- 副作用: `param_3` の位置・向きを vtable+0x174 で取得し（`0x514C4C`）、角度計算（`0x47DF80` / `0x469690` / `0x986300` / `0x986000`）を経て、Count 個の参照を `0x44A7D0` で生成する経路を持つ（`0x514F58`、もう一経路 `0x5152A9`）。生成した参照に `0x4D7A90(1)`（`0x514F81`）、名前取得の `0x4D6670` / `0x6ECC80` などを呼ぶ。最後に `0x515302` の `call 0x4F9FB0`（dword コピー）を実行し、`0x51530A: mov al,1`、`0x51532F: ret`。
- 実命令抜粋:
```text
0x00514BEB: 89 74 24 78              mov DWORD PTR [esp+0x78],esi
0x00514BEF: c7 44 24 7c 01 00 00 00  mov DWORD PTR [esp+0x7c],0x1
0x00514BF7: 89 b4 24 94 00 00 00     mov DWORD PTR [esp+0x94],esi
0x00514BFE: 89 b4 24 b4 00 00 00     mov DWORD PTR [esp+0xb4],esi
0x00514C05: e8 76 62 fe ff           call 0x004FAE80
0x00514F3B: e8 40 7d 1d 00           call 0x006ECC80
0x00514F58: e8 73 58 f3 ff           call 0x0044A7D0
0x00514F81: e8 0a 2b fc ff           call 0x004D7A90
0x005152A9: e8 22 55 f3 ff           call 0x0044A7D0
0x00515302: e8 a9 4c fe ff           call 0x004F9FB0
0x0051530A: b0 01                    mov al,0x1
0x0051532F: c3                       ret
```

### 0x1117 SetOwnership — impl 0x005075A0（49 insns）
- 引数: 1 個 optional（`Owner(optional)` 型 36、フラグ 1）。
- 副作用: `0x5075D2` で `call 0x4FAE80`。Owner が 0 なら player `0xB333C4` の vtable+0x170 で解決（`0x5075E9` / `0x5075F7`）。`param_3` 非 null なら `0x423660(&param_3+0x44, owner)`（extra type 0x27 を `push 0x27; call 0x41E210` で扱うヘルパ）を call（`0x507601` / `0x507605`）し、vtable+0x40 を `(param_3, 0x80)` で call（`0x50760F` / `0x507616`）。`mov al,1`。
- 実命令抜粋:
```text
0x005075D2: e8 a9 38 ff ff  call 0x004FAE80
0x005075E9: 8b 0d c4 33 b3 00  mov ecx,DWORD PTR ds:0xb333c4
0x005075F7: ff d0           call eax
0x00507601: 50              push eax
0x00507605: e8 56 c0 f1 ff  call 0x00423660
0x0050760F: 68 80 00 00 00  push 0x80
0x00507616: ff d0           call eax
0x00507618: b0 01           mov al,0x1
```

### 0x1017 StopCombat — impl 0x00501D30（31 insns）
- 引数: 0 個。
- 副作用: `param_3`（`[esp+0xc]`）が非 null のとき `0x9832E6` で解決（`0x501D48`）。解決結果に対し vtable+0x334 を `(1)` で call（`0x501D58` / `0x501D5E` / `0x501D62`）、その戻り al が真なら vtable+0x340 を `(0)` で call（`0x501D6A` / `0x501D70` / `0x501D74`）。`mov al,1`。
- 実命令抜粋:
```text
0x00501D30: 8b 44 24 0c  mov eax,DWORD PTR [esp+0xc]
0x00501D34: 85 c0        test eax,eax
0x00501D48: e8 99 15 48 00  call 0x009832E6
0x00501D58: 8b 90 34 03 00 00  mov edx,DWORD PTR [eax+0x334]
0x00501D5E: 6a 01        push 0x1
0x00501D62: ff d2        call edx
0x00501D6A: 8b 90 40 03 00 00  mov edx,DWORD PTR [eax+0x340]
0x00501D70: 6a 00        push 0x0
0x00501D74: ff d2        call edx
0x00501D76: b0 01        mov al,0x1
```

### 0x1125 StopMagicShaderVisuals — impl 0x005061B0（60 insns）
- 引数: 1 個（`Effect Shader ID` 型 37）。
- 副作用: `0x5061F3` で `call 0x4FAE80`。`param_3` が null なら player `0xB333C4`（`0x506208`）。`0x50620E` で評価値 `[esp+4]` を取り、`ecx=0xB3BD00`、スタックに `(target, 効果ID)` を積んで `0x678E70` を call（`0x506214` / `0x506219`）。デバッグ時は `0xA4BD10` / `0xA4BCE0` を `0x579B60` で出力（`0x506245` は `0xA4BCE0` 側）。`mov al,1`。
- 実命令抜粋:
```text
0x005061F3: e8 88 4c ff ff  call 0x004FAE80
0x00506208: 8b 35 c4 33 b3 00  mov esi,DWORD PTR ds:0xb333c4
0x0050620E: 8b 54 24 04     mov edx,DWORD PTR [esp+0x4]
0x00506214: b9 00 bd b3 00  mov ecx,0xb3bd00
0x00506219: e8 52 2c 17 00  call 0x00678E70
0x00506245: 68 e0 bc a4 00  push 0xa4bce0
0x00506252: b0 01           mov al,0x1
```

### 0x105C Look — impl 0x0050AFD0（57 insns）
- 引数: 1 個（`ObjectReferenceID` 型 4）。
- 副作用: `0x50B002` で `call 0x4FAE80`。`param_3` と評価値が非 0 のとき `0x9832E6(param_3)` で actor を解決（`0x50B02B`）。actor+0x58 が非 null なら、その vtable+0x488 を評価値で call（`0x50B039..4D`）。続いて `0x423970(&actor+0x44, 評価値)`（extra type 0x4F を `push 0x4F; call 0x41E210` で扱うヘルパ）を call（`0x50B054` / `0x50B057`）。`mov al,1`。
- 実命令抜粋:
```text
0x0050B002: e8 79 fe fe ff  call 0x004FAE80
0x0050B015: 83 7c 24 04 00  cmp DWORD PTR [esp+0x4],0x0
0x0050B02B: e8 b6 82 47 00  call 0x009832E6
0x0050B039: 8b 4e 58        mov ecx,DWORD PTR [esi+0x58]
0x0050B040: 8b 11           mov edx,DWORD PTR [ecx]
0x0050B046: 8b 92 88 04 00 00  mov edx,DWORD PTR [edx+0x488]
0x0050B04D: ff d2           call edx
0x0050B054: 8d 4e 44        lea ecx,[esi+0x44]
0x0050B057: e8 14 89 f1 ff  call 0x00423970
0x0050B05C: b0 01           mov al,0x1
```

### 0x10EC SetGhost — impl 0x00505A30（52 insns）
- 引数: 1 個（`Integer` 型 1）。
- 副作用: `0x505A62` で `call 0x4FAE80`。`0x505A80` で `call 0x9832E6`。引数 `[esp+4] > 0` を `setg cl`（`0x505A8C` / `0x505A91`）し、`0x5E8EC0(actor, bool)` を call（`0x505A97`）。`0x5E8EC0` は `add ecx,0x44; jmp 0x41F150`。デバッグ時は `0xA4BC00`（`"SetGhost >> %d"`）を `0x579B60` で出力（`0x505AAF`）。`mov al,1`。
- 実命令抜粋:
```text
0x00505A62: e8 19 54 ff ff  call 0x004FAE80
0x00505A80: e8 61 d8 47 00  call 0x009832E6
0x00505A8C: 83 7c 24 04 00  cmp DWORD PTR [esp+0x4],0x0
0x00505A91: 0f 9f c1        setg cl
0x00505A97: e8 24 34 0e 00  call 0x005E8EC0
0x00505AAF: e8 ac 40 07 00  call 0x00579B60
0x00505AB7: b0 01           mov al,0x1
```

## 3. 陰性対照（実行コマンドと出力）

probe `/tmp/opencode/v1016_scan.py` 内で 2 種を実行。

1. 走査対象を 1 スクリプト `0x0009764C`（EDID `SE09RootGateMania02SCRIPT`、SCDA 42 命令）に絞る:

```text
NEG1 script=0x0009764C edid=SE09RootGateMania02SCRIPT single_insns=42 single_distinct=14 full_insns=65628 equal_full_minus_rest=65628
NEG1_CHECK single_total=42 < full_total=65628 : True ; single_local_counter={'0x15': 13, '0x16': 7, '0x19': 7, '0x10': 2, '0x1013': 2, '0x112b': 2, '0x11': 2, '0x1d': 1, '0x1059': 1, '0x18': 1, '0x112a': 1, '0x17': 1, '0x1c': 1, '0x100d': 1}
NEG1_CHECK per_opcode_full_ge_single=True
```

全体 65,628 命令から 42 命令に減り、単一スクリプトの内訳（14 種）が全体件数を超えないことを確認（`per_opcode_full_ge_single=True`）。

2. 実 SCDA の先頭に `00 00 00 00`（opcode 0, len 0）を混ぜる:

```text
NEG2 injected=00 00 00 00 at offset 0 into SCPT 0x0009764C (SE09RootGateMania02SCRIPT)
NEG2_RESULT err='invalid opcode 0x0000 at 0x0' decoded_insns_before_fail=0 rejected=True
NEG2b alone err='invalid opcode 0x0000 at 0x0' rejected=True
```

opcode 0 は有効集合（制御 `0x10..0x1E` + 関数表 impl 非 0 の opid 496 種）に含めていないため、`invalid opcode 0x0000 at 0x0` で即拒否された。

## 4. 頻度 0 の命令一覧（一覧のみ、個別解析なし）

TSV の出現数 0 は 370 行（スクリプト数 0）。制御 5 件: `0x0012`, `0x0013`, `0x0014`, `0x001A`, `0x001B`。関数/コンソール表の未出現 365 件は以下のとおり（すべて `tmp/re/v1016_opcode_freq.tsv` に 0 行として存在）:

```text
0x0100 0x0101 0x0102 0x0103 0x0104 0x0105 0x0106 0x0107 0x0108 0x0109 0x010A 0x010B
0x010C 0x010D 0x010E 0x010F 0x0110 0x0111 0x0112 0x0113 0x0114 0x0115 0x0116 0x0117
0x0118 0x0119 0x011A 0x011B 0x011C 0x011D 0x011E 0x011F 0x0120 0x0121 0x0122 0x0123
0x0124 0x0125 0x0126 0x0127 0x0128 0x0129 0x012A 0x012B 0x012C 0x012D 0x012E 0x012F
0x0130 0x0131 0x0132 0x0133 0x0134 0x0135 0x0136 0x0137 0x0138 0x0139 0x013A 0x013B
0x013C 0x013D 0x013E 0x013F 0x0140 0x0141 0x0142 0x0143 0x0144 0x0145 0x0146 0x0147
0x0148 0x0149 0x014A 0x014B 0x014C 0x014D 0x014E 0x014F 0x0150 0x0151 0x0152 0x0153
0x0154 0x0155 0x0156 0x0157 0x0158 0x0159 0x015A 0x015B 0x015C 0x015D 0x015E 0x015F
0x0160 0x0161 0x0162 0x0163 0x0164 0x0165 0x0166 0x0167 0x0168 0x0169 0x016A 0x016B
0x016C 0x016D 0x016E 0x016F 0x0170 0x0171 0x0172 0x0173 0x0174 0x0175 0x0176 0x0177
0x0178 0x0179 0x017A 0x017B 0x017C 0x017D 0x017E 0x017F 0x0180 0x0181 0x0182 0x1001
0x1005 0x1006 0x1008 0x100A 0x100B 0x100C 0x100E 0x1011 0x1012 0x1014 0x1015 0x1018
0x101B 0x101F 0x1020 0x1023 0x1024 0x1027 0x1028 0x1029 0x102A 0x102B 0x102C 0x102D
0x102E 0x102F 0x1030 0x1031 0x1032 0x1038 0x103A 0x103B 0x103C 0x103D 0x103E 0x103F
0x1040 0x1041 0x1042 0x1043 0x1044 0x1045 0x1046 0x1047 0x1048 0x1049 0x104A 0x104B
0x104C 0x104D 0x104E 0x1050 0x1051 0x1054 0x105B 0x105F 0x1062 0x1063 0x1065 0x1066
0x1067 0x1068 0x1069 0x106A 0x106B 0x106C 0x106D 0x106E 0x106F 0x1070 0x1074 0x1077
0x1078 0x1079 0x107A 0x107B 0x107C 0x107D 0x107E 0x107F 0x1080 0x1081 0x1082 0x1083
0x1084 0x1085 0x1086 0x1087 0x1088 0x108A 0x108D 0x108E 0x108F 0x1090 0x1091 0x1092
0x1093 0x1094 0x1095 0x1096 0x1099 0x109A 0x109B 0x109C 0x109D 0x109F 0x10A0 0x10A1
0x10A2 0x10A3 0x10A4 0x10A6 0x10A7 0x10AA 0x10AB 0x10AC 0x10AF 0x10B0 0x10B3 0x10B4
0x10B5 0x10B6 0x10B8 0x10B9 0x10BA 0x10BC 0x10BD 0x10BE 0x10BF 0x10C1 0x10C3 0x10C5
0x10C7 0x10C9 0x10CA 0x10CB 0x10CD 0x10CE 0x10CF 0x10D0 0x10D2 0x10D4 0x10D5 0x10D6
0x10D7 0x10DC 0x10DE 0x10DF 0x10E0 0x10E1 0x10E2 0x10E3 0x10E4 0x10E5 0x10E6 0x10E7
0x10E8 0x10E9 0x10ED 0x10F2 0x10F4 0x10F5 0x10F6 0x10F7 0x10F9 0x10FA 0x10FB 0x10FE
0x10FF 0x1100 0x1102 0x1103 0x1105 0x1106 0x1107 0x1108 0x1109 0x110A 0x110B 0x1110
0x1112 0x1113 0x1114 0x1115 0x1116 0x1118 0x1119 0x111A 0x111B 0x111D 0x111E 0x111F
0x1120 0x1121 0x1127 0x1128 0x112C 0x112E 0x112F 0x1130 0x1131 0x1132 0x1133 0x1135
0x1136 0x1138 0x1139 0x113A 0x113B 0x113D 0x113E 0x113F 0x1140 0x1143 0x1147 0x1148
0x1149 0x114B 0x114C 0x114F 0x1152 0x1153 0x1157 0x115F 0x1160 0x1161 0x1162 0x1163
0x1166 0x1167 0x1169 0x116A 0x116D
```

## 5. 自己検証・未確認

- 自己検証: `python3 /tmp/opencode/v1016_scan.py` の再実行で `SCPT=2393 decoded=2393 fail=0 bytes=807893 insns=65628 distinct=141`、v1013 との一致 3 項すべて True、`WROTE ... rows=511 zero_rows=370`。
- 自己検証: `python3 /tmp/opencode/v1016_dis.py` と `/tmp/opencode/v1016_dump20.py`（`/mnt/d/re/objdump_text.txt` から実命令抽出）。上位 20 件すべてで `0x4FAE80` 呼出（0 引数 5 件を除く）または引数なし処理を確認し、argn と argdesc の型を EXE テーブル `0xB0AF48` から読み出した。
- 未確認: 呼出先エンジン関数（`0x44A7D0`、`0x69E4F0`、`0x5713F0`、`0x521450`、`0x477DB0` 等）の内部処理そのもの。本ファイルではハンドラの実命令から確認できる引数・型・書込み・呼出関係までを確定とし、呼出先内部のゲーム内効果名は部分確定に留めた。
- 停止条件: 該当なし（全 2,393 スクリプト完走・例外 0、上位 20 件すべての引数/型/副作用呼出を確定）。

## 6. v1036 続編（#327）: 残り 80 function/console opcode と未使用制御 5 種の確定

v1013 TSV で `confidence=確定(表)` のままだった観測 80 opcode（観測 function/console 131 種のうち、確定 40 種（v1013 `確定(表+命令)` 20 種 + §2 の上位 20 種）+ 既存 bridge 37 種の union 52 種（重複 25）のうち観測済み 51 種を除く 80 種）を、関数表 `0xB0AF48` の argdesc と各 impl の実命令から確定した。`tmp/re/v1013_script_opcodes.tsv` は本 80 行を `確定(表+命令)` に更新し、未使用制御 5 種の意味も確定した。詳細な handler 根拠・呼出先・文字列は `tmp/re/v1036_opcode_semantics_80.md`。

- 引数形: 引数数は関数表 entry の argn（`table_args`）、min..max は argdesc の optional flag（各 12 B descriptor の `flag & 1`）から「必須数..argn」で確定。argdesc は `名前(type, opt|req)`。
- 戻り値: VM の通常 function/console 実行では handler の AL が成否（1=成功、0=失敗/停止）。個別に結果 double を書く handler は動作欄に明記した。
- 特別例: `0x10A5 RemoveMe` は除去実行経路で AL=0、`0x1168 DeleteFullActorCopy` も削除実行経路で AL=0（いずれもスクリプト停止方向）。`0x110C TrapUpdate` と `0x114A AddAchievement` は共有 no-op stub `0x977C50`（`mov al,1; ret`、引数評価なし）。`0x110F ModPCSkill` は v1034 で確定済みの `0x50D020` 共通 impl（AdvancePCSkill/ModPCSkill）。

| opcode | name | impl | argn | min..max | argdesc (name, type, optional) | 動作 / 戻り値 |
|---|---|---|---|---:|---|---|
| 0x1004 | Rotate | 0x00510620 | 2 | 2..2 | Axis(8, req), Speed(1, req) | 0x4FAE80 で Axis, Speed を評価。暗黙参照の vtable+0x154 から取得した回転対象で、Axis 文字 (X/Y/Z) に応じ現在角 [obj+0x20/24/28] を選び、Speed*[0xA31C78]*[0xB33E9C] (フレーム dt) を加算して 0x4D89D0/0x4D89F0/0x4D8A10 で設定。0x4D7AF0 の 9 dword を [内部+0x30] へコピーし、vtable+0x164 が 0 なら 0x707370 を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。結果 double は書かない。 |
| 0x1009 | SetAngle | 0x00509110 | 2 | 2..2 | Axis(8, req), Float(2, req) | 0x4FAE80 で Axis, Float を評価。Axis 文字 (X/Y/Z) に応じ Float*[0xA31C78] を 0x4D89D0/0x4D89F0/0x4D8A10 で設定し、0x4D7AF0 の 9 dword コピー、0x897A20、vtable+0x164 未成立時の 0x707370 を実行。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1010 | ModActorValue | 0x005017E0 | 2 | 2..2 | Actor Value(5, req), Amount(1, req) | 0x4FAE80 で Actor Value, Amount を評価。暗黙参照 (param_3) を 0x9832E6 で解決し、actor の vtable+0x2A0(ActorValue, Amount, 0)（デバッグ時 vtable+0x2A8）を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗または解決失敗時は AL=0。 |
| 0x1055 | ShowMap | 0x0050AD00 | 2 | 1..2 | Map Marker(24, req), Integer (Optional)(1, opt) | 0x4FAE80 で Map Marker と任意 Integer を評価。Marker を 0x4D7730 で取得し 0x42B310/0x42B320 で発見状態を操作、vtable+0x40 に 0x400 を通知。任意引数が非 0 なら 0x42B340/0x42B350 も実行。変化があれば 0x57ADD0([0xB394E0],0,0,[0xA30634]) を呼び、結果 double に 1.0 を書く。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1057 | Drop | 0x00500650 | 2 | 2..2 | ObjectID(3, req), Count(1, req) | 0x4FAE80 で ObjectID, Count を評価。暗黙参照が非 0 なら vtable+0x100 を (ObjectID, Count を含む 10 引数) で呼びドロップ処理を委譲。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x105D | StopLook | 0x0050B070 | 0 | 0..0 | - | 引数なし。param_3 (暗黙参照) を 0x9832E6 で解決し、非 0 なら BaseExtraList (+0x44) に 0x423970(0) を適用し、[ref+0x58] が非 0 なら vtable+0x4A0 を呼ぶ。 戻り値: 常に AL=1。 |
| 0x1060 | EnablePlayerControls | 0x005047E0 | 0 | 0..0 | - | 引数なし。player ([0xB333C4]) を ecx に 0x663070(player, 0) を呼ぶ。 戻り値: 常に AL=1。 |
| 0x1061 | DisablePlayerControls | 0x005047F0 | 0 | 0..0 | - | 引数なし。player ([0xB333C4]) を ecx に 0x663070(player, 1) を呼ぶ。 戻り値: 常に AL=1。 |
| 0x1098 | RemoveScriptPackage | 0x0050B6A0 | 0 | 0..0 | - | 引数なし。param_3 を 0x9832E6 で解決し、0x5E03A0(ref) (現在パッケージ) が非 0 なら 0x4FBF90(ref+0x44, pkg, 0x400) で OnPackageDone ビットを送信。[ref+0x58]+8=0 と vtable+0x18(1, ref) を呼ぶ。 戻り値: 常に AL=1。 |
| 0x10A5 | RemoveMe | 0x00500450 | 1 | 0..1 | Container (optional)(26, opt) | 0x4FAE80 で任意 Container を評価。暗黙参照と引数 Container が非 0 なら 0x9832E6 で Container を解決し、0x4D8880/0x5E02E0/0x485E00/0x485FA0 でインベントリから除去、vtable 呼出しと 0x665260(player, self) を実行、self が player なら 0x57A3B0 を呼ぶ。 戻り値: 除去実行経路は AL=0 (スクリプト停止方向)。ref/引数欠如時は AL=1。 |
| 0x10A8 | SetFactionReaction | 0x00503810 | 3 | 3..3 | Faction(17, req), Faction(17, req), Value(1, req) | 0x4FAE80 で Faction A, Faction B, Value を評価。両 Faction 非 0 なら 0x51F0C0 を (this=Faction A, Faction B, Value) で呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10A9 | ModFactionReaction | 0x005038A0 | 3 | 3..3 | Faction(17, req), Faction(17, req), Value(1, req) | 0x4FAE80 で Faction A, Faction B, Value を評価。両 Faction 非 0 なら 0x51F0F0 を (this=Faction A, Faction B, Value) で呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10AD | RemoveAllItems | 0x005074F0 | 2 | 0..2 | Container (optional)(26, opt), Ownership Added (optional)(1, opt) | 0x4FAE80 で任意 Container, 任意 Ownership Added を評価。暗黙参照の +0x44 で 0x41E6F0 の返すコンテナを取得し、非 0 なら 0x492E70 を呼び、最後に 0x665260(player, ref) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10AE | WakeUpPC | 0x0050B700 | 1 | 0..1 | Integer (Optional)(1, opt) | 0x4FAE80 で任意 Integer を評価。player の [0x594] が非 0 のとき、負値は 0 に丸めて [0x590]=値, [0x594]=1 とし、値が 0 なら 0x57B4C0 を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10B1 | SetCombatStyle | 0x00505250 | 1 | 0..1 | Combat Style (optional)(30, opt) | 0x4FAE80 で任意 Combat Style を評価。暗黙参照を 0x9832E6 で解決し、非 0 なら 0x5E0FB0(style) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10B2 | PlaySound3D | 0x00509520 | 1 | 1..1 | Sound(12, req) | 0x4FAE80 で Sound を評価。[sound+0xC] と [0xB33398]+0x24 を使って 0x6AE0A0(sound, 0x102, 0) で再生オブジェクトを得て、暗黙参照の vtable+0x174 が返す位置ベクトルで 0x6B7360/0x6AC3E0/0x6B7190/0x6B73E0 を呼び、temp を解放する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10B7 | Wait | 0x0050B810 | 1 | 1..1 | Package(29, req) | 0x4FAE80 で Package を評価。暗黙参照を 0x9832E6 で解決し、現在パッケージ 0x5E03A0 と比較。パッケージ種別 byte [pkg+0x20] が 2 なら 0x5668E0(1) と vtable+0x17C(2)、7 または 1 なら 0x5668E0(1) を呼ぶ。不適時は 0x4A7A60 で警告文字列を出力。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10BB | SetCellPublicFlag | 0x005031A0 | 2 | 2..2 | Cell(9, req), Flag(1, req) | 0x4FAE80 で Cell, Flag を評価。Cell が非 0 なら 0x4C9840(Cell, Flag > 0) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10C0 | CloseCurrentOblivionGate | 0x00515D20 | 1 | 0..1 | Integer (Optional)(1, opt) | 0x4FAE80 で任意 Integer を評価。player の vtable+0x198(0) が偽のとき 0x4D8E40 で取得したゲートを 0x4B8420(0x25) に続く 0x4CC070/0x4F2770/0x7C2A40/0x4B7DB0/0x4B8470 のシーケンスで閉じ、player 側カウンタ [0xB333C4+0x68C] を +1 する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10C2 | SetPCExpelled | 0x0050BB70 | 2 | 2..2 | Faction(17, req), Value(1, req) | 0x4FAE80 で Faction, Value を評価。Faction の byte+0x34 bit3 (0x8) を Value の真偽で clear/set し vtable+0x40 を呼ぶ。Value 非 0 時は追加で player の faction 追放・犯罪状態を 0x6ECC80/0x4CA970/0x675D50/0x67F0A0..D0/0x68A9F0/0x68B030 等で更新する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10C4 | SetPCFactionMurder | 0x0050BD80 | 2 | 2..2 | Faction(17, req), Value(1, req) | 0x4FAE80 で Faction, Value を評価。Faction の byte+0x34 bit6 (0x40) を Value の真偽で set/clear し、直後に vtable+0x40 を引数 4 で呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10C6 | SetPCFactionSteal | 0x0050BE00 | 2 | 2..2 | Faction(17, req), Value(1, req) | 0x4FAE80 で Faction, Value を評価。Faction の byte+0x34 bit4 (0x10) を Value の真偽で set/clear し、直後に vtable+0x40 を引数 4 で呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10C8 | SetPCFactionAttack | 0x0050BE80 | 2 | 2..2 | Faction(17, req), Value(1, req) | 0x4FAE80 で Faction, Value を評価。Faction の byte+0x34 bit5 (0x20) を Value の真偽で set/clear し、直後に vtable+0x40 を引数 4 で呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10CC | SetDestroyed | 0x00505680 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。暗黙参照が非 0 なら 0x46AA50(ref, Value != 0 の bool) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10D1 | SetForceRun | 0x0050C290 | 1 | 1..1 | Integer(1, req) | 暗黙参照を 0x9832E6 で解決して結果 double に 1.0 を設定後、0x4FAE80 で Integer を評価。[ref+0xC8] = (Value != 0)。デバッグ時 "SetForceRun >> %0.2f"。 戻り値: 成功時 AL=1。解決/引数評価失敗時は AL=0。 |
| 0x10D3 | SetForceSneak | 0x0050C390 | 1 | 1..1 | Integer(1, req) | 暗黙参照を 0x9832E6 で解決して結果 double に 1.0 を設定後、0x4FAE80 で Integer を評価。[ref+0xC9] = (Value != 0)。デバッグ時 "SetForceSneak >> %0.2f"。 戻り値: 成功時 AL=1。解決/引数評価失敗時は AL=0。 |
| 0x10D8 | SetDoorDefaultOpen | 0x0050C430 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。extra type 0x13 の bit3 (0x8) を 0x4D82E0/0x4D8270(8) で clear/set し、form flags 0x40000/0x80000 と vtable+0x44/+0x40、0x4533F0/0x4212F0/0x420FF0/0x4D6E60 を実行する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10D9 | ShowClassMenu | 0x00505810 | 0 | 0..0 | - | 引数なし。player が非 0 なら 0x5E3320 で現在クラスを取得し 0x51BEC0 で有効判定。無効なら player の 0x662750 で既定クラスを取得し、0x57AA20(menu, class) を呼ぶ。 戻り値: 常に AL=1。 |
| 0x10DA | ShowRaceMenu | 0x00505850 | 0 | 0..0 | - | 引数なし。player ([0xB333C4]) が非 0 なら 0x57B7E0 を呼ぶ。 戻り値: 常に AL=1。 |
| 0x10DB | ShowBirthSignMenu | 0x00505870 | 0 | 0..0 | - | 引数なし。player ([0xB333C4]) が非 0 なら 0x57A9B0 を呼ぶ。 戻り値: 常に AL=1。 |
| 0x10DD | SetOpenState | 0x0050C560 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。暗黙参照が非 0 のとき、Value 非 0 なら 0x4DE660 の結果 >2 を条件に 0x4DD260 を呼び 0x4D90D0("Open") と 0x4212F0 を実行。Value 0 なら 0x4DE660 の結果 <3 を条件に 0x4DD260 を呼び 0x4D90D0("Close") と 0x4212F0 を実行。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10EA | ShowSpellMaking | 0x00505890 | 0 | 0..0 | - | 引数なし。player ([0xB333C4]) が非 0 なら 0x5D86C0 を呼ぶ。 戻り値: 常に AL=1。 |
| 0x10EB | ShowEnchantment | 0x005058B0 | 0 | 0..0 | - | 引数なし。player ([0xB333C4]) が非 0 なら 0x5A1EC0 を呼ぶ。 戻り値: 常に AL=1。 |
| 0x10EF | UnequipItem | 0x005164C0 | 2 | 1..2 | ObjectID(3, req), Flag(1, opt) | 0x4FAE80 で ObjectID, 任意 Flag を評価。暗黙参照を 0x9832E6 で解決し、0x5E02E0/0x485E00/0x485FA0 で所持品を特定して 0x41F370/0x5F2E70/0x469CD0/0x668CC0/0x5E7230/0x422EE0 等の装備解除処理を実行。デバッグ表示 "%s %s."。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10F0 | SetClass | 0x0050C6E0 | 1 | 1..1 | Class(16, req) | 0x4FAE80 で Class を評価。暗黙参照側のクラスを解決し [obj+0x104] に Class を設定、0x5222D0(obj, 0) で属性・技能の初期値を再計算。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10F3 | SetRestrained | 0x00505B70 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。暗黙参照を 0x9832E6 で解決し非 0 なら 0x5E8E60(Value != 0) と 0x5E02B0 を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10F8 | ModPCFame | 0x0050C980 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。player の現 Fame (vtable+0x204) に Value を加算し [player+0x6F4] へ書く。デバッグ "Player Fame is %d"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10FC | SetPCFame | 0x0050CA10 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [player+0x6F4] = Value を書く。デバッグ "Player Fame is %d"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x10FD | SetPCInfamy | 0x0050CB20 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。現 Infamy (vtable+0x208) との差を計算して [player+0x6F8] に加算し [player+0x6FC]=0 にする。デバッグ "Player infamy is %d"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1101 | StopCombatAlarmOnActor | 0x00501D80 | 0 | 0..0 | - | 引数なし。param_3 を 0x9832E6 で解決し非 0 なら 0x675D50(0, resolved) を呼び、actor の vtable+0x340(0) を呼ぶ。 戻り値: 常に AL=1。 |
| 0x1104 | SetWeather | 0x00507AE0 | 2 | 1..2 | Weather ID(34, req), Integer (Optional)(1, opt) | 0x4FAE80 で Weather ID, 任意 Integer を評価。0x542EA0() の weather オブジェクトを取得し、[+0x10]==0 なら 0x542260(weather, 任意引数!=0)、非 0 なら任意引数 0 のとき [+0x18]=weather と [player+0x6E8]=0、任意引数非 0 のとき [+0x1C]=weather を設定し 0x53FB60(1) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x110C | TrapUpdate | 0x00977C50 | 0 | 0..0 | - | impl 0x977C50 は mov al,1; ret の共有 no-op スタブ。引数評価を行わず、AL=1 を返すのみ。 戻り値: 常に AL=1。 |
| 0x110D | SetQuestObject | 0x005052D0 | 2 | 2..2 | Object(21, req), Integer(1, req) | 0x4FAE80 で Object, Integer を評価し結果 double を 0.0 に初期化。Object が非 0 ならその vtable+0x94(Value > 0) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x110E | ForceActorValue | 0x00501890 | 2 | 2..2 | Actor Value(5, req), Amount(1, req) | 0x4FAE80 で Actor Value, Amount を評価。暗黙参照を 0x9832E6 で解決し、actor の vtable+0x288(ActorValue) が返す現在値との差 (Amount - 現在) を計算して vtable+0x29C（デバッグ時 +0x2A4）へ渡す。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x110F | ModPCSkill | 0x0050D020 | 2 | 2..2 | Actor Value(5, req), Amount(1, req) | impl 0x50D020 は v1034 の確定どおり AdvancePCSkill/AdvSkill と ModPCSkill/ModPCS の共通 impl。0x4FAE80 で Actor Value(t=5), Amount を評価し、isClassSkill ゲートに従って player 技能の進捗・しきい値判定を更新する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1111 | EnableFastTravel | 0x0050D460 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [player+0x5A9] = (Value != 0)。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x111C | SetActorFullName | 0x00512BB0 | 1 | 1..1 | String(0, req) | 0x4FAE80 で String を評価。暗黙参照を 0x9832E6 で解決後、0x5E02E0 の指す名前領域 (+0xA0/+4) へ 0x4028D0 で文字列をコピーし 0x46ABF0 を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1122 | SetPackDuration | 0x0050D5E0 | 1 | 1..1 | Float(2, req) | 0x4FAE80 で Float を評価。暗黙参照を 0x9832E6 で解決し、[ref+0x58] のオブジェクトの vtable+0x3E0(Float) を呼ぶ。デバッグ "Package duration is set to %.02f"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1126 | StopMagicEffectVisuals | 0x00512FA0 | 1 | 1..1 | Magic Effect(31, req) | 0x4FAE80 で Magic Effect を評価。暗黙参照（無ければ player）を対象に、Magic Effect の名前 ([effect+0x18] の vtable+0x14) を取得し 0x678F50([0xB3BD00], ref, 名前) で視覚効果を停止。デバッグ "Visual effect has been removed from %s"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1129 | SetActorAlpha | 0x0050D680 | 1 | 1..1 | Float(2, req) | 0x4FAE80 で Float を評価。暗黙参照（無ければ player）の生存と描画オブジェクト (+0x58) を確認し、[0xA2FC68]..[0xA2F928] にクランプした値を +0x58 の vtable+0x434(Float) へ渡し 0x5EE1B0 を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x112D | ForceWeather | 0x00500D90 | 2 | 1..2 | Weather ID(34, req), Integer (Optional)(1, opt) | 0x4FAE80 で Weather ID, 任意 Integer を評価。0x542EA0() と 0x542260(weather, 任意引数 != 0) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1134 | ResetFallDamageTimer | 0x0050CFB0 | 0 | 0..0 | - | 引数なし。param_3 を 0x9832E6 で解決し、0x65A2C0 が返すオブジェクトの [obj+0x320] を 0 にクリア。デバッグ " Actor's fall timer is %.02f"。 戻り値: 常に AL=1。 |
| 0x1137 | ModPCMiscStat | 0x0050D740 | 2 | 2..2 | Integer(1, req), Integer(1, req) | 0x4FAE80 で Integer, Integer を評価。[player + 0x658 + arg1*4] に arg2 を加算する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x113C | SetScale | 0x005093B0 | 1 | 1..1 | Float(2, req) | 0x4FAE80 で Float を評価。値を [0xA379B4]..[0xA3D65C] にクランプして 0x4DB520(ref, Float) を呼び、0x9832E6 系列で得た 0x65A2C0 オブジェクトの +0x334 を更新、vtable+0x90(1) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1141 | SetNoRumors | 0x0050D7B0 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。暗黙参照を 0x9832E6 → 0x5E02E0 で解決し、[obj+0x28] bit13 (>>13 &1) と Value の真偽を比較。不一致なら 0x420920(extraList, Value)、一致なら 0x4209C0(extraList) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1142 | Dispel | 0x00502140 | 1 | 1..1 | Magic Item(11, req) | 0x4FAE80 で Magic Item を評価。暗黙参照を 0x9832E6 で解決し 0x6A1F70(対象+0x68, MagicItem, 0) と 0x414F80 を呼ぶ。 戻り値: 0x414F80 が非 0 なら AL=0。0 または解決失敗時は AL=1。引数評価失敗時は AL=0。 |
| 0x1144 | TriggerHitShader | 0x00506450 | 1 | 0..1 | Float (Optional)(2, opt) | 0x4FAE80 で任意 Float (既定 1.0) を評価し、その値を 0x7EB080(Float) へ渡す。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1145 | RefreshTopicList | 0x005064A0 | 0 | 0..0 | - | 引数なし。0x59F970() を呼ぶ。 戻り値: 常に AL=1。 |
| 0x114A | AddAchievement | 0x00977C50 | 1 | 1..1 | Integer(1, req) | impl 0x977C50 は mov al,1; ret の共有 no-op スタブ。引数評価を行わず（Integer 引数は無視）、AL=1 を返すのみ。 戻り値: 常に AL=1。 |
| 0x114D | EssentialDeathReload | 0x005071D0 | 1 | 1..1 | String(0, req) | 0x4FAE80 で String を評価。0x579C10 へ String と、[0xB33B00]+0x1C0 と [0xB38CF0] に応じた関数ポインタ (0x662ED0 または 0x65DC00)・引数 1 を渡す。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0 相当（早期 return）。 |
| 0x114E | SetShowQuestItems | 0x0050AA40 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [player+0x200] = (Value > 0)。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1150 | ResetHealth | 0x005028F0 | 0 | 0..0 | - | 引数なし。param_3 が非 0 かつ生存なら、現在 Health (vtable+0x288 に 8) と最大 Health (0x5F1910(ref, 8)) の差を計算し、vtable+0x2A4(8, 差, 0) を呼んで全回復する。 戻り値: 常に AL=1。 |
| 0x1151 | SetIgnoreFriendlyHits | 0x00506750 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。値が -1 なら何もせず、それ以外は 0x46AB20(ref, Value != 0) を呼び vtable+0x40(1) を呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1154 | SetActorRefraction | 0x0050E340 | 1 | 1..1 | Float(2, req) | 0x4FAE80 で Float を評価。値を [0xA31C80] の範囲にクランプして暗黙参照（無ければ player）を解決し、actor の視覚/魔法効果コンポーネント (+0x16 経由) の vtable+0x43C を呼ぶ。状態により +0x288/+0x270/+0x324 等の補正も実行。デバッグ "%s refraction has been set to %f"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1155 | SetItemValue | 0x00506810 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価。暗黙参照の vtable+0x170 から基底フォームを取得し 0x9832E6 で解決、0x4703C0(item, Value) を呼ぶ。デバッグ "%s has been set to a VALUE of %i"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1156 | SetRigidBodyMass | 0x005131F0 | 1 | 1..1 | Float(2, req) | 0x4FAE80 で Float を評価。暗黙参照が非 0 なら vtable+0x154 で取得した対象の剛体質量を、スタックに組んだ構造体と 0x88BBE0 で設定する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1158 | ReleaseWeatherOverride | 0x00507B90 | 0 | 0..0 | - | 引数なし。0x542EA0() が返す weather オブジェクトの [+0x1C] を 0 にクリア。 戻り値: 常に AL=1。 |
| 0x1159 | SetAllReachable | 0x005012F0 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [0xB3C089] = (Value != 0)。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x115A | SetAllVisible | 0x00501340 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [0xB3B77C] = (Value != 0)。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x115B | SetNoAvoidance | 0x00501390 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [0xBA7A04] = (Value != 0)。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x115C | SendTrespassAlarm | 0x00506AF0 | 1 | 1..1 | Actor(6, req) | 0x4FAE80 で Actor を評価。暗黙参照を 0x9832E6 で解決し、Actor 引数（ecx）の vtable+0x248 を (解決済み参照, baseForm, -1) で呼ぶ。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x115E | Autosave | 0x0050A3E0 | 0 | 0..0 | - | 引数なし。[0xB05BA4] が非 0 のとき、[0xB33B00] を ecx に 0x466B70 を呼ぶ。 戻り値: 常に AL=1。 |
| 0x1164 | ShowDialogSubtitles | 0x005007D0 | 1 | 0..1 | Integer (Optional)(1, opt) | 0x4FAE80 で任意 Integer を評価し [0xB3BDA5] = (Value != 0)。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1165 | ForceCloseOblivionGate | 0x005160D0 | 1 | 0..1 | Integer (Optional)(1, opt) | 0x4FAE80 で任意 Integer を評価。暗黙参照の vtable+0x170 からゲート form を取得して 0x9832E6 で解決し、0x4B6CF0/0x4D7630/0x4B8420(0x25)/0x4CC070/0x4F2770/0x7C2A40/0x4B7DB0/0x4B8470 で強制クローズする。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1168 | DeleteFullActorCopy | 0x0050A340 | 0 | 0..0 | - | 引数なし。結果 double を 0.0 に初期化。param_3 の生存確認 (vtable+0x190)、0x446B80 によるコピー判定、vtable+0x10(1) と 0x449D20 でフルアクターコピーを削除する。 戻り値: 実行経路は AL=0、対象外/失敗経路は AL=1。 |
| 0x116B | PurgeCellBuffers | 0x00500C60 | 0 | 0..0 | - | 引数なし。0x442630([0xB333A0], 1, 0)、0x43FC20([0xB333A0], 0)、0x404C60([0xB33398], 1) を呼ぶ。 戻り値: 常に AL=1。 |
| 0x116C | SetPlayerInSEWorld | 0x0050EA30 | 1 | 1..1 | Integer(1, req) | 0x4FAE80 で Integer を評価し [player+0x116] = (Value != 0)。デバッグ "The player %s in the SE world"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x116E | PushActorAway | 0x0050EAB0 | 2 | 2..2 | ObjectReferenceID(4, req), Integer(1, req) | 0x4FAE80 で ObjectReferenceID, Integer を評価。暗黙参照と対象の有効性を確認し、0x5F4880(Value) の値を vtable+0x284(7/3) 経由で 0x547690 に渡す押し出し処理を実行する。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x116F | SetActorsAI | 0x00506DE0 | 1 | 1..1 | Integer(1, req) | param_3 の生存確認後 0x4FAE80 で Integer を評価。0x9832E6 で解決した actor の [actor+0x78] = (Value != 0)。デバッグ "%s processing is  %s"。 戻り値: 成功時 AL=1。引数評価失敗時は AL=0。 |
| 0x1170 | ClearOwnership | 0x00507620 | 0 | 0..0 | - | 引数なし。param_3 が非 0 なら BaseExtraList (+0x44) に 0x41F600 を呼び、vtable+0x40(0x80) を呼ぶ。 戻り値: 常に AL=1。 |

未使用制御 5 種（`0x0012`, `0x0013`, `0x0014`, `0x001A`, `0x001B`）: `0x516B76` の class 表で class 7（default）→ `0x517036` のコマンド ID 経路へ入る。関数表 `0x4FCA30` は `0x100..0x182` と `0x1000..0x1170` のみを引くためこれらは 0 を返し、「Unable to find function definition for command %d in script '%s'.」のエラー経路（`0x5170C2 xor al,al`）で AL=0 終了になる。vanilla SCDA 出現 0（`tmp/re/v1016_opcode_freq.tsv`）。
