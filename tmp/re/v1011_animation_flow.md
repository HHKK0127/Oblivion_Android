id: v1011
title: v1011 — アニメーション再生経路（KF 読込→グループ index 確定→AnimController スロット→更新→ブレンド→速度・ループ・イベント）
claim: 再生経路は KF 読込（0x6C8E40/0x6C8820）→ TESAnimGroup 生成と 43 表名前照合（0x436DA0/0x51B490）→ AnimController 5 スロット確定（0x474530/0x477B60）→ アクティベート（0x6C9BA0/0x6C9D30→0x6C6A50/0x73A5E0）→ 毎フレーム更新（0x6C4200→0x6CA950→0x6C5FC0→0x6C6DC0）→ 正規化・合成（0x6CD0F0/0x6CC5C0→0x6CBEE0）の順。43 表 index は KF シーケンス名の一致で決まり、43 表 +0x08 は AnimController の 0..4 スロットで biped 16 スロット表 0xB06588 とは非紐づけ。
status: confirmed
kind: 部分確定
targets: 0xB102E0, 0x51B490, 0x474530, 0x477B60, 0x5107A0, 0x6C4200, 0x6CA950, 0x6C6DC0, 0x6CD0F0, 0x6CC5C0, 0x476D10, 0x51AF70
evidence: 確定(命令), 部分確定, 未確認
created: 2026-12-19
split: none
claims: []

# v1011 — アニメーション再生経路（実命令追跡）

対象: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
probe: `/tmp/opencode/v1011_probe.py`（capstone 5.0.7 出力 `/tmp/opencode/v1011_dis.txt`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`（参照のみ）。
前提（再導出しない）: `0xB102E0` の 43 グループ表は `tmp/re/v927_anim_struct.md` / `tmp/re/v945_anim_groups.md`（`docs/data/anim_groups.tsv`）を引用。biped 16 要素表 `0xB06588` と body local 対応は `docs/data/biped_slots.tsv` / `tmp/re/v926_biped_slots.md` / `tmp/re/v936_attach_nodes.md` を引用。`NiKeyframeController` 系は known_out_of_corpus として扱い、本ファイルでは再生経路の担当アドレスのみ確認する。

## 1. 再生経路の段分解

```text
段 名称                      入力                                     出力                                                              担当アドレス（実命令）
S0 KF パス解決・ファイル読込 モデルパス / KFFZ / IDLE MODL / Idle.KF 等 生 KF パス → ロード済み NiControllerSequence ブロック        0x4E3A21 call 0x475D80 / 0x4E39CA call 0x434850 / 0x6693AD call 0x434850 / 0x66951A call 0x475D80
S1 Sequence バイナリ読込     KF の NiControllerSequence ブロック        seq 名 +8 / block 数 +C / 配列 +14,+18 / weight +1C / cycle +24 / 0x6C8E40 push -1 (entry) ; 0x6C926F call 0x6C8820 ; 0x6C927A call 0x6C8A60
                             各 ControlledBlock                          freq +28 / begin +2C / end +30 / 累積ルート名 +5C / priority +D   0x6C92EE mov [esi+0x24],ecx ; 0x6C92FB lea ecx,[esi+0x28] ; 0x6C9343 lea edx,[esi+0x2c] ; 0x6C935F lea edx,[esi+0x30]
S2 TESAnimGroup 生成         seq 名 / KF パス / text keys (+20)          seq+0x68 の TESAnimGroup: packed word +8, action times +C/+10,     0x439269 call 0x436DA0 → 0x436DCD call 0x51B490 ; 0x51B82A mov edx,[ecx*4+0xb102e0] ; 0x51B8EB/0x51B914 call 0x51AB30
                             ループ種別 +24                              m: +20, Blend: +21, Sound/Enum 表 +24/+28                         0x51B796 push 6 (Blend:) ; 0x51B7E0 push 6 (Sound:) ; 0x51B7F8 push 5 (Enum:) ; 0x51B92E fld -1.0 ; 0x51B953 fstp [eax+edx*4]
S3 AnimController 登録       ロード済み seq + TESAnimGroup               packed word キーのマップ登録 / manager 生成                       0x475F93 call 0x474070 ; 0x4740C0 call 0x51AC70 ; 0x4740CB call 0x51A9F0 ; 0x474398 call 0x6C5760 ; 0x475E7C call 0x6C5610
S4 再生要求・スロット確定     group ID / 移動・戦闘フラグ / IDLE low7     AnimController の 5 スロット（群 +3C, +70, +A0, +48）へ配置        0x5107A0 (PlayGroup) ; 0x510869 call 0x477B60（AnimController 有経路）/ 0x510955 mov edx,[ecx*4+0xb102e0]（名前経路）
                              pending idle (low7)                        pending 要求 +C/+10                                                0x4763C9 call 0x51AC70 → 0x4763D1 call 0x476260 → 0x47629A call 0x474530 ; 0x477DB0 (pending 生成, low7 は 5/6 を 5→3 補正)
S5 アクティベート・登録      seq / 遷移時間 / weight                    seq+0x44 状態 1/2/5, seq+0x1C weight, manager active 配列 +4C/+54      0x6C9BA0 ; 0x6C9C0E/0x6C9C2E/0x6C9C68 状態書込 ; 0x6C9C41 mov ecx,[esi+0x40] ; 0x6C9C4B call 0x73A5E0 ; 0x6C9BEA call 0x6C6A50
                             クロスフェード（Blend: 由来）              temp シーケンス生成 + 遷移付き起動                                  0x6C5C7B call 0x6C5860 → 0x6C5CA8 call 0x6C9D30 ; 0x6C9DC4 call 0x6C9BA0
                             ControlledBlock ターゲット解決             各 block の target ポインタ +8 へ解決                              0x6C5797 mov [esi+0x40],ebp ; 0x6C57B7 call 0x6C9590 ; 0x6C95C1 call 0x6C8220 ; 0x6C9616 call edx
S6 毎フレーム更新           絶対時刻（manager 引数）                   active 各 seq の状態遷移・重み計算                                0x6C4200 ; 0x6C4228 call 0x6CA950 ; 0x6C4233 add [esi+0x54],-1（終了除去）
                             現在時刻 / seq フィールド                  ramp 係数 local_4（縦）/local_8（横）と ease 時刻                       0x6CA950 ; 0x6CAC00 call 0x6C5FC0 ; 0x6CAC16 fld [esi+0x1c] ; 0x6CAC19 fmul [esp+0x14] ; 0x6CAC28 call 0x6C6DC0
S7 重み伝播                 seq weight(+1C) × ramp / ease / phase      blend interpolator 各 unit の weight +4 / ease +10 / phase +14      0x6C6DC0 ; 0x6C6E0E fst [ebx+esi*8+4] ; 0x6C6E52 fst [ebx+esi*8+0x10] ; 0x6C6E9F fst [edx+eax*8+0x14]
S8 ブレンド正規化・合成      unit 配列 / priority / threshold / flags   normalized weight +8 → Transform / Float 合成                      0x6CC3A0 ; 0x6CC3C1 call 0x6CBDF0（1 体）; 0x6CC3D7 call 0x6CD0F0（正規化）; 0x6CC3F0 call 0x6CBEE0（複数合成）; 0x6CC207 fmul [esi+0x8]
S9 骨格ターゲットへ適用      合成済み Transform / 各 interpolator      骨格 NiNode の TRS / morph float へ適用                            0x6CCBC0 ; 0x6CCC06 call edx（unit vtable+0x38）
S10 アクター側イベント      action times / Sound・Enum 表 / slot 時刻  スロット遷移・音・morph 発火・root motion 速度                      0x476D10 ; 0x4770F9 call 0x51AE20 ; 0x477AB1 call 0x51AF70 ; 0x472469 fdiv/fmul [ebx+0xbc]
```

段の根拠命令（原文抜粋）:

```text
0x4E3A21: e8 5a 23 f9 ff       call   0x475D80
0x4E39CA: e8 81 0e f5 ff       call   0x434850
0x6693AD: e8 9e b4 dc ff       call   0x434850
0x66951A: e8 61 c8 e0 ff       call   0x475D80
0x475EBE: e8 2d 41 fc ff       call   0x439FF0
0x475E7C: e8 8f f7 24 00       call   0x6C5610
0x475F93: e8 d8 e0 ff ff       call   0x474070
0x4740C0: e8 ab 6b 0a 00       call   0x51AC70
0x4740CB: e8 20 69 0a 00       call   0x51A9F0
0x474398: e8 c3 13 25 00       call   0x6C5760
0x6C8E40: 6a ff                push   -1          ; NiControllerSequence::LoadBinary 入口
0x6C9269: 8b 4e 14 57 03 cd    mov    ecx,[esi+0x14]; push edi; add ecx,ebp ; 0x6C926F: e8 ac f5 ff ff call 0x6C8820
0x6C927A: e8 e1 f7 ff ff       call   0x6C8A60
0x6C8820: 51 53 55 8b 6c 24 10  push ecx; push ebx; push ebp; mov ebp,[esp+0x10]  ; 入口
0x6C88FB: 83 c3 0d                add    ebx,0xd
0x6C8908: ff d2                   call   edx          ; stream read 1B → ControlledBlock priority (+0xd)
0x6C92EE: 89 4e 24                mov    [esi+0x24],ecx  ; CycleType
0x6C92FB: 8d 4e 28                lea    ecx,[esi+0x28]   ; Frequency
0x6C9343: 8d 56 2c                lea    edx,[esi+0x2c]   ; Begin
0x6C935F: 8d 56 30                lea    edx,[esi+0x30]   ; End
0x6C9BA0: 56 8b f1 83 7e 44 00 74 06  push esi; mov esi,ecx; cmp dword [esi+0x44],0; je ...
0x6C9BEA: e8 61 ce ff ff          call   0x6C6A50
0x6C9C0E: c7 46 44 05 00 00 00    mov    dword [esi+0x44],5
0x6C9C2E: c7 46 44 02 00 00 00    mov    dword [esi+0x44],2
0x6C9C68: c7 46 44 01 00 00 00    mov    dword [esi+0x44],1
0x6C9C41: 8b 4e 40 83 c1 4c 89 74 24 24  mov ecx,[esi+0x40]; add ecx,0x4c; mov [esp+0x24],esi ; 0x6C9C4B: e8 90 09 07 00 call 0x73A5E0
0x73A5E0: 53 8b 5c 24 08 56 8b f1  push ebx; mov ebx,[esp+8]; push esi; mov esi,ecx
0x73A631: 83 46 08 01             add    dword [esi+8],1   ; manager+0x54 count++
0x6C5760: 6a ff ...             ; AddSequence 入口
0x6C5797: 89 6e 40                mov    [esi+0x40],ebp   ; seq->manager
0x6C57B7: e8 d4 3d 00 00          call   0x6C9590         ; StoreTargets
0x6C95C1: e8 5a ec ff ff          call   0x6C8220
0x6C9616: ff d2                   call   edx              ; target lookup
0x6C6A50: 51 55 57 33 ed 8b f9     push ecx; push ebp; push edi; xor ebp,ebp; mov edi,ecx ; 入口
0x6C6A75: 8a 56 0d                mov    dl,byte [esi+0xd]   ; ControlledBlock priority
0x6C6A78: 80 fa ff                cmp    dl,0xff
0x6C6A7D: 0f be 54 24 18          movsx  edx,byte [esp+0x18] ; 0xff は呼出元既定値
0x6C6A97: 8b 83 98 00 00 00       mov    eax,[ebx+0x98]     ; target vtable+0x98
0x6C6A9D: ff d0                   call   eax
```

S0–S2 の補足:
- `FUN_004E3490` / `FUN_00668D00` がモデルパスから `Idle.KF` / `Death.KF` / `<weapon>Idle.KF` 等のパスを作り、`0x434850`（`FUN_00431970` ラッパ: `0x434850: 8b 44 24 0c 8b 4c 24 08 8b 54 24 04 50 6a 01 51`）で読込、`0x475D80` が `0x439FF0` で KF を取得して `0x474070` で AnimController へ登録する（`0x475EBE call 0x439FF0`, `0x475F93 call 0x474070`）。
- KF の `NiControllerSequence` は vtable +0x1C 経由の `0x6C8E40`（`0x6C8E40: 6a ff push -1`）で読まれ、ControlledBlock 配列 +0x14 / +0x18 を各 0x10 B で確保する（`0x6C8F29 mov [esi+0x14],eax`, `0x6C8F98 mov [esi+0x18],eax`, 新書式側 `0x6C9141`/`0x6C91A7`）。各ブロックは `0x6C8820` が priority 1 B を +0xD へ読み（`0x6C88E3: 83 7d 04 00 cmp dword [ebp+4],0` → `0x6C88FB add ebx,0xd` → `0x6C8908 call edx`）、`0x6C8A60` が 5 本の文字列オフセット（+0x18 配列の +4,+6,+8,+A,+C）を読む。
- `0x436DA0` は `FUN_0051B490` へ渡す前にシーケンス名の最初の `_` を NUL 終端する（`0x436DB1: 6a 5f push 0x5f`; `0x436DB4: e8 07 c1 54 00 call 0x982EC0` (strchr) ; `0x436DC0: c6 00 00 mov byte [eax],0`）。これにより `Forward_SheogorathWith_Cane` 等のサフィックス付き seq 名も 43 表の `Forward` に一致する。

## 2. グループ表 index の決定箇所と biped スロットの関係

### 2.1 43 表 index（group ID）が決まる場所 [確定(命令)]

- ロード期: `FUN_0051B490 @ 0x51B490` が `seq+8` のシーケンス名を `0xB102E0` の 43 行と `__stricmp` で照合し、一致した行 index を group ID とする。

```text
0x51B816: 81 ff ff 00 00 00    cmp    edi,0xff
0x51B81E: 8b f7                mov    esi,edi
0x51B820: 8b 54 24 20          mov    edx,[esp+0x20]      ; seq
0x51B824: 8b 42 08             mov    eax,[edx+8]         ; seq->name
0x51B827: 8d 0c f6             lea    ecx,[esi+esi*8]     ; si*9
0x51B82A: 8b 14 8d e0 02 b1 00 mov    edx,[ecx*4+0xb102e0]; 43 表 name
0x51B833: e8 f5 6d 46 00       call   0x98262D            ; 名前比較
0x51B83F: 3b f7                cmp    esi,edi
0x51B84A: 83 fe 2b             cmp    esi,0x2b            ; 0..42 (43 行) ループ
```

- 同じ `0x51B490` で、KF ファイル名（basename）の先頭接頭辞 from `0xB102B8[1..3]`（Sneak/Swim/Fly）を state に（`0x51B5F0: 8b 14 b5 b8 02 b1 00 mov edx,[esi*4+0xb102b8]`; `0x51B612: e8 c2 ae 46 00 call 0x9864D9`）、`0xB102C8[1..5]`（HandToHand/OneHand/TwoHand/Staff/Bow）を weapon に（`0x51B650: 8b 14 b5 c8 02 b1 00 mov edx,[esi*4+0xb102c8]`; `0x51B66E: e8 66 ae 46 00 call 0x9864D9`）取り、packed word を `(state*16+weapon)*0x100+group` で作る。

```text
0x51B8D0: 83 fe 02             cmp    esi,2                ; SpecialIdle?
0x51B8E8: 56                   push   esi
0x51B8EB: e8 40 f2 ff ff       call   0x51AB30             ; TESAnimGroup(2)
0x51B901: 8b 4c 24 60          mov    ecx,[esp+0x60]       ; state
0x51B905: c1 e1 04             shl    ecx,4
0x51B908: 03 4c 24 54          add    ecx,[esp+0x54]       ; + weapon
0x51B90C: c1 e1 08             shl    ecx,8
0x51B90F: 03 ce                add    ecx,esi              ; + group
0x51B911: 51                   push   ecx
0x51B914: e8 17 f2 ff ff       call   0x51AB30             ; TESAnimGroup(packed)
0x51AC70: 0f b6 41 08          movzx  eax,byte [ecx+8]    ; group ID getter (low byte)
0x51AC60: 0f b7 41 08 c1 e8 08 83 e0 0f  movzx eax,word [ecx+8]; shr eax,8; and eax,0xf  ; weapon
0x51AC50: 0f b7 41 08 c1 e8 0c  movzx eax,word [ecx+8]; shr eax,0xc ; state
0x51AA00: 0f b6 44 24 04       movzx  eax,byte [esp+4]   ; low byte 取り出し
0x51A9B0: 8b 44 24 04 c1 e0 04 03 44 24 08 c1 e0 08 03 44 24 0c  ; (state<<4+weapon)<<8+group
```
- `0x51AB30` は TESAnimGroup を生成し、+8 packed word、+0xC action 数、+0x10 action time 配列、+0x20/+0x21/+0x24/+0x28 を初期化する（`0x51AB30` 入口: `*param_1 = &PTR_FUN_00a3fcf8`, `0x51AB30` 内で `FUN_0051AA10(param_2)` を呼び、`0x51AA10` が category 表 `0xB102EC` から期待 action 数と配列を確保する）。
- 実行時: グループ選択は `FUN_005FCAB0 @ 0x5FCAB0`。動きの flags を `actor+0x58` の vtable+0x2C0 から読み（`0x5FDC06: 8b 4e 58 mov ecx,[esi+0x58]` → `0x5FDC0B: 8b 90 c0 02 00 00 mov edx,[eax+0x2c0]` → `0x5FDC11: ff d2 call edx` → `0x5FDC13: 0f b7 d8 movzx ebx,ax`）、state を `0x800`(Swim)→2 / `0x2000`(Fly)→3 / `0x400`(Sneak)→1（`0x5FDC16 test ebx,0x800`, `0x5FDC28 test ebx,0x2000`, `0x5FDC3A test ebx,0x400`）、方向・fast bit 0x200 から group 3..10（`0x5FDCE9: f7 c3 00 02 00 00 test ebx,0x200`; `0x5FDCF6: bd 07 00 00 00 mov ebp,7`; `0x5FDD62: bd 03 00 00 00 mov ebp,3`）、turn bit 0x10/0x20 から 15/16（`0x5FDDCE mov ebp,0xf`; `0x5FDDDA mov ebp,0x10`）。packed word を作って `0x470D20` でロード済みグループへフォールバック解決する（`0x5FDE33..0x5FDE64` で `call 0x51A9B0` → `call 0x470D20` → `call 0x51AA00`; `0x470E4A` の fast 7..10→3..6 切替は v945 参照）。
- プレイヤー/actor の再生 API `FUN_005107A0 @ 0x5107A0`: AnimController 有経路では `0x5E5690` で packed word を取得し `0x477B60` を呼ぶ（`0x51085A: 8b cf mov ecx,edi` → `0x510865: ff d2 call edx` → `0x510869: e8 f2 72 f6 ff call 0x477B60`）。名前経路では 43 表 name を読み（`0x510955: 8b 14 8d e0 02 b1 00 mov edx,[ecx*4+0xb102e0]`）、`0x4715A0` で seq 検索（`0x51095F: e8 3c 0c f6 ff call 0x4715A0`）、既存同名を `0x6C9CB0` で停止（`0x5109A7: e8 04 93 1b 00 call 0x6C9CB0`）後、`0x470B20`（`0x510A01 call 0x470B20`）または `0x6C5C70`（`0x5109E7 call 0x6C5C70`）で起動する。

### 2.2 43 表 +0x08 は AnimController の 5 スロットであり biped 16 スロットではない [確定(命令)]

- 43 表の +0x08 を読むのは `0x47457C: 8b 14 8d e8 02 b1 00 mov edx,[ecx*4+0xb102e8]`（`FUN_00474530`）と `0x477B77: 8b 94 09 e8 02 b1 00 mov edx,[ecx+ecx*1+0xb102e8]`（`FUN_00477B60`）。どちらも `5→0`, `6→3` に正規化する（`0x47458F: 83 e8 05; 0x474592: 74 0f je`、`0x474594: 83 e8 01; 0x474597: 75 12 jne`; `0x477B85: 83 ef 05; 0x477B8A: 83 ef 01`）。
- 正規化後 0..4 のスロットは `FUN_00474530` の AnimController 配列を索引する:
  - `0x4745AF: 8b bc 86 a0 00 00 00 mov edi,[esi+eax*4+0xa0]`（slot の現在 seq ポインタ）
  - `0x474783: 89 ac 9e a0 00 00 00 mov [esi+ebx*4+0xa0],ebp`（slot の seq 書込）、`0x47477E: 66 89 4c 5e 3c mov [esi+ebx*2+0x3c],cx`（現在 packed word）、`0x47461D: c7 44 8e 48 00 00 00 00 mov dword [esi+ecx*4+0x48],0`（action index 初期化）、`0x4749A0` 前後の `0x474B49: 89 84 9e a0 00 00 00 mov [esi+ebx*4+0xa0],eax` / `0x474BAA: 89 44 9e 48 mov [esi+ebx*4+0x48],eax` / `0x474BB2: 66 89 6c 5e 3c mov [esi+ebx*2+0x3c],bp`。
  - `0x477B60` は category 0/1 で `0x70+slot*2` に packed word を置き、category 2..7 は `0x476260` 経由で即時切替（`0x477BA3: 8b 89 ec 02 b1 00 mov ecx,[ecx+0xb102ec]`; `0x477BB5: ff 24 85 30 7c 47 00 jmp [eax*4+0x477c30]`）。
- `0xB06588`（biped 16 スロット名表）と `0xB06574`（body local 0..4→biped slot `{2,3,4,5,15}`）は、再生経路の確認範囲（`0x5107A0-0x510B00`, `0x51B490-0x51BE50`, `0x474530-0x474C50`, `0x477B60-0x477C40`, `0x5FCAB0-0x5FEAB0`, `0x6C4200-0x6C42B0`, `0x6CA950-0x6CAC60`, `0x6C5760-0x6C5860`, `0x6C9590-0x6C9BA0`, `0x476D10-0x477B60`）に 1 件も出現しない（`/mnt/d/re/objdump_text.txt` の該当範囲を `b06588|b06574|b065c8` で走査して 0 件）。既存 RE の参照は `0x524493: 8b 0c b5 88 65 b0 00 mov ecx,[esi*4+0xb06588]`、`0x47ABDB: be 74 65 b0 00 mov esi,0xb06574`、`0x47ABE2: 8b 0c 85 c8 65 b0 00 mov ecx,[eax*4+0xb065c8]`（v926/v936 の RACE/装着側）。
- 実際のトラック→骨格の紐づけはスロットではなく **KF 内のターゲット名文字列** を `0x6C9590`（StoreTargets）がオブジェクト名で解決して行う（`0x6C95C1 call 0x6C8220`、`0x6C9613 push eax`（文字列）→ `0x6C9616 call edx`（vtable+0x8C 照合））。したがって「43 表 index → biped スロット」の直接の対応は存在せず、43 表 +0x08 は AnimController のアニメーションレイヤ番号（0..5→0..4）である。

## 3. ブレンド（複数アニメの重み）の供給元と正規化

### 3.1 重みの供給元

1. **ControlledBlock priority（静的、KF 由来）**: `0x6C8820` が KF の 1 B priority を sequence+0x14 の 0x10 B エントリ +0xD に読む（`0x6C88FB add ebx,0xd`; `0x6C8908 call edx`）。`0x6C6A50` がその値を target の vtable+0x98（`0x6C6A97 mov eax,[ebx+0x98]; 0x6C6A9D call eax`）へ渡し、`0xFF` のときは呼出元既定値（`0x6C6A78 cmp dl,0xff` → `0x6C6A7D movsx edx,byte [esp+0x18]`、`FUN_00470B20` 経路では `0x470B30: 6a 00 push 0` の 0）に置換する。`0x6CC5C0`（blend interpolator の AddInterpolator）は空き unit を探し（`0x6CC5D6: 83 3c c1 00 cmp dword [ecx+eax*8],0`）、unit の priority byte +0xC に保存する（`0x6CC65C: 88 45 0c mov [ebp+0xc],al`）、同時に weight +4 へ 1.0（`0x6CC651: d9 44 24 18 fld [esp+0x18]; 0x6CC659: d9 5d 04 fstp [ebp+4]`）、ease +0x10 へ 0（`0x6CC664: d9 5d 10 fstp [ebp+0x10]`）。priority の最小/最大 byte は +0x11/+0x10 に更新（`0x6CC667: 3a 46 11; 0x6CC674/0x6CC67E`）。
2. **シーケンス weight（KF `Weight` / 起動引数）**: seq+0x1C は KF の Weight 読込（`0x6C92A5 lea edx,[esi+0x1c]` → stream read）で入り、起動時は `0x6C9BEF: d9 44 24 14 fld [esp+0x14]` → `0x6C9BF3: d9 5e 1c fstp [esi+0x1c]` で設定される。`FUN_00470B20` 経路は `0x3F800000`（1.0f）を渡す（`0x5109F7: d9 e8 fld1` を push）。
3. **毎フレームのフェード/ランプ係数**: `0x6CA950` の状態機械が local_4（縦係数）と local_8（横係数）を作る（fadeStart +0x4C / fadeEnd +0x50 と現在時刻の線形ランプ計算は `0x6CA9DA..0x6CA9ED` と `0x6CAA07..0x6CAA2D` に見える。状態値 0..6 の文字列表は `0x6C6140`: `INACTIVE/ANIMATING/EASEIN/EASEOUT/TRANSSOURCE/TRANSDEST/MORPHSOURCE`。`0x6CAB3D..0x6CAB50` は別のランプ計算ブロック）。`0x6CAC16: d9 46 1c fld dword [esi+0x1c]` → `0x6CAC19: d8 4c 24 14 fmul dword [esp+0x14]`（× local_4）→ `0x6CAC28: e8 93 c1 ff ff call 0x6C6DC0` で伝播する。
4. **クロスフェード時間**: ブレンド開始時間そのものは `0x474530` が旧/新アニメグループの `Blend:` byte（+0x21）の最大値 / 30.0（`0xA3AA50` = double 30.0） / `0xB06530`（= 1.0f）で決める（`0x474862: 8b 4f 68 mov ecx,[edi+0x68]`; `0x474865: 8a 41 21 mov al,[ecx+0x21]`; `0x47486B: 8a 4a 21 mov cl,[edx+0x21]`; `0x474882: db 44 24 34 fild`; `0x474883: dc 35 50 aa a3 00 fdiv qword [0xa3aa50]`; `0x4748D7: d8 35 30 65 b0 00 fdiv dword [0xb06530]`; 閾値 `0x4748ED: d9 05 a0 4b a3 00 fld [0xa34ba0]` = 0.01f）。0.01 未満なら即時 `0x47491C call 0x6C9BA0`、以上なら `0x47496D call 0x6C4060`（morph）/`0x474999 call 0x6C4000`（既存 active との遷移）/`0x474A2F call 0x6C5C70`（クロスフェード）へ分岐する。

### 3.2 重み伝播 0x6C6DC0 [確定(命令)]

- `0x6C6DC0` は seq+0xC 個のバインドを走査し（`0x6C6DC7: 39 6f 0c cmp [edi+0xc],ebp`）、各バインド target (`[edx+8]`) の blend interpolator（`unit array = +0x14, stride 0x18`）の unit へ:
  - weight（unit+4） ← 引数 2（seq weight × ramp）: `0x6C6E0E: d9 54 f3 04 fst dword [ebx+esi*8+4]`（`esi = slot*3`、`*8` = 0x18 stride）
  - easeSpinner（unit+0x10） ← 引数 3: `0x6C6E52: d9 54 f3 10 fst dword [ebx+esi*8+0x10]`
  - phase（unit+0x14） ← 引数 4: `0x6C6E9F: d9 54 c2 14 fst dword [edx+eax*8+0x14]`
  - cache +0x24/+0x28/+0x2C を -FLT_MAX にリセット（`0x6C6E12..0x6C6E34`, `0x6C6E56..0x6C6E78`）、flags +0xC bit2 を立てる（`0x6C6E2E: 80 48 0c 04 or byte [eax+0xc],4`, `0x6C6E72: 80 48 0c 04`）。

### 3.3 正規化 0x6CD0F0 [確定(命令)]

- 入口で flags & 4 を検査し（`0x6CD0F1: 8a 41 0c mov al,[ecx+0xc]`; `0x6CD0F4: a8 04 test al,4`）、bit2 をクリア（`0x6CD0FC: 24 fb and al,0xfb; 0x6CD0FE: 88 41 0c mov [ecx+0xc],al`）。
- interpCount（byte +0xE）:
  - `==1`: `0x6CD104: 3c 01 cmp al,1` → unit[singleIdx(+0xF)]+8 に 1.0 を書く（`0x6CD10C: d9 e8 fld1`; `0x6CD114: d9 5c c1 08 fstp dword [ecx+eax*8+8]`）。
  - `==2`: `0x6CD11A: 3c 02 cmp al,2` → `0x6CD121: e9 da f7 ff ff jmp 0x6CC900`（2 体専用式。`0x6CC900: 83 ec 08 sub esp,8` 入口で、priority 比較と正規化を行う）。
  - `>=3`: 以下。
- 複数体の正規化式:
  - `0x6CD126` で cache +0x24 == -FLT_MAX を確認、`0x6CD145` で sum +0x24/+0x28/+0x2C を 0 リセット。
  - 各 unit で `w = unit.weight(+4) * unit.easeSpinner(+0x10)`（`0x6CD167: d9 42 04 fld [edx+4]`; `0x6CD170: d8 4a 10 fmul [edx+0x10]`; `0x6CD173: d9 5c 24 0c fstp [esp+0xc]`）。
  - priority == `+0x10`（高群）: sumHigh(+0x24) に加算（`0x6CD16D: 3a 41 10 cmp al,[ecx+0x10]`; `0x6CD17C: d8 44 24 0c fadd [esp+0xc]`; `0x6CD180: d9 59 24 fstp [ecx+0x24]`）、最大 ease を +0x2C に記録（`0x6CD189: fcompp`; `0x6CD192: d9 42 10 fld [edx+0x10]; 0x6CD195 fstp [ecx+0x2c]`）、群メンバ数を edi で数える（`0x6CD198: 83 c7 01 add edi,1`）。
  - priority == `+0x11`（低群）: sumLow(+0x28) に加算（`0x6CD19D: 3a 41 11 cmp al,[ecx+0x11]`; `0x6CD1A5: fadd [esp+0xc]`; `0x6CD1A9: d9 59 28 fstp [ecx+0x28]`）。
  - **高群が 2 体以上かつ sumHigh != 0 なら sumLow = 0**: `0x6CD1B4: 83 ff 01 cmp edi,1`; `0x6CD1B9: d8 51 24 fcom dword [ecx+0x24]`; `0x6CD1C1: 7b 03 jnp`; `0x6CD1C3: d9 51 28 fst dword [ecx+0x28]`（0 代入）。
  - 分母 `denom = sumHigh*maxEase + (1-maxEase)*sumLow`（`0x6CD1C6`〜`0x6CD1EA`: `fld [ecx+0x2c]`、`fld1`、`fsubrp`、`fmul`、`faddp`、`fstp [esp+0xc]`）、`denom <= 0` なら recip=0、そうでなければ `1/denom`（`0x6CD1F2: d8 d3 fcom st(3)`; `0x6CD1FD: fdivrp st(2),st`; `0x6CD203: fldz`）。
  - 高群の normalized(+8) = `weight * maxEase * easeSpinner * recip`（`0x6CD22C: 8a 42 0c mov al,[edx+0xc]`; `0x6CD22F: 3a 41 10 cmp al,[ecx+0x10]`; `0x6CD234: d9 42 04 fld [edx+4]`; `0x6CD237: d8 49 2c fmul [ecx+0x2c]`; `0x6CD23A: d8 4a 10 fmul [edx+0x10]`; `0x6CD23D: d8 c9 fmul st,st(1)`; `0x6CD23F: d9 5a 08 fstp [edx+8]`）。
  - 低群の normalized(+8) = `weight * (1-maxEase) * easeSpinner * recip`（`0x6CD244: 3a 41 11 cmp al,[ecx+0x11]`; `0x6CD255: d9 42 04 fld [edx+4]`; `0x6CD258: d8 cb fmul st,st(3)`; `0x6CD25A: d8 4a 10 fmul [edx+0x10]`; `0x6CD25D: d8 c9 fmul st,st(1)`; `0x6CD25F: d9 5a 08 fstp [edx+8]`）。
  - 他の priority: normalized=0（`0x6CD264: d9 cc fxch st(4)`; `0x6CD266: d9 52 08 fst [edx+8]`）。
  - 閾値 +0x1C > 0: 各 normalized が閾値未満なら 0、合計が 1 でなければ `1/sum` を再乗算（`0x6CD279: d8 51 1c fcom [ecx+0x1c]`; `0x6CD2B8: fcompp`; `0x6CD2C1: fst [edx+8]`; `0x6CD2F9: fdivrp st(3),st`; `0x6CD32A: d9 c0 fld st(0)`; `0x6CD32C: d8 4e 08 fmul [esi+8]`; `0x6CD32F: fstp [esi+8]`）。
  - flags & 2（OnlyUseHighestWeight）: 最大 normalized の unit 1 体を 1.0、全他を 0（`0x6CD33E: f6 41 0c 02 test byte [ecx+0xc],2`; `0x6CD344: d9 05 34 06 a3 00 fld [0xa30634]`（初期 -1.0）; `0x6CD38F..0x6CD3A5` 最大探索と全 zero 化; `0x6CD3BA: d9 5c d0 08 fstp [eax+edx*8+8]`）。
- 合成は `0x6CC3A0` が interpCount で分岐: `==1` → `0x6CC3C1: e8 2a fa ff ff call 0x6CBDF0`（単体）、`>=2` → `0x6CC3D7: e8 14 0d 00 00 call 0x6CD0F0` → `0x6CC3F0: e8 eb fa ff ff call 0x6CBEE0`（複数合成）。`0x6CBEE0` は各 unit の time で interp を評価し（`0x6CBE4C: 8b 40 4c mov eax,[eax+0x4c]`; `0x6CBE5A: ff d0 call eax`）、normalized weight を乗算（`0x6CC207: d8 4e 08 fmul dword [esi+8]`）、クォータニオン半球反転（`0x6CC15B: e8 60 8b 04 00 call 0x714CC0`）、Transform 合成（`0x6CC2ED: e8 4e 90 04 00 call 0x715340`）を行う。`0x6CCBC0` が unit ごとに vtable+0x38 を呼んで適用する（`0x6CCC05: 57 push edi`; `0x6CCC06: ff d2 call edx`）。

## 4. 再生速度・ループ・イベント通知

### 4.1 再生速度 [確定(命令) + 未確認項目あり]

- シーケンス時間は KF `Frequency`（seq+0x28）で進む。`0x6C8E40` が `Frequency` を +0x28 に読込（`0x6C92FB: 8d 4e 28 lea ecx,[esi+0x28]`）、`0x6C5FC0` がイベント時刻/累積時間を計算する際に `0x6C5FFC: d9 46 28 fld dword [esi+0x28]` → `0x6C5FFF: d8 4c 24 04 fmul dword [esp+0x4]`（前回時刻との差分） → `0x6C6003: d8 44 24 08 fadd dword [esp+0x8]`（累積 +0x38）→ `0x6C6007: d9 5c 24 08 fstp [esp+0x8]` で時間を進める。終了予約時刻も `0x6C9DDE: d9 46 3c fld [esi+0x3c]`; `0x6C9DE1: d8 76 28 fdiv [esi+0x28]`; `0x6C9DE6: d9 5e 54 fstp [esi+0x54]` で Frequency で割る。
- 更新時刻そのものは manager Update `0x6C4200` の引数（`0x6C4219: d9 44 24 10 fld [esp+0x10]` → `0x6C4228: e8 23 67 00 00 call 0x6CA950`）で、`0x6CA950` は絶対時刻として +0x34 に前回値を保存しつつ、`0x6C5FC0` で差分を頻度倍する（`0x6C5FED: d8 66 34 fsub [esi+0x34]`; `0x6C5FF1: d9 54 24 04 fst [esp+4]`; `0x6C60E5: d9 5e 38 fstp [esi+0x38]`; `0x6C60EC: d9 5e 34 fstp [esi+0x34]`）。**manager の vtable +0x54（= `0x6C4200`）を呼んでこの時刻を渡す上位エンジン側は未確認**（本タスクでは呼出元を特定していない）。
- actor の移動速度スカラ `AnimController+0xBC` は `0x5FCAB0` が書く（`0x5FDF90: d9 9b bc 00 00 00 fstp dword [ebx+0xbc]`、slow/fast 速度は `0x5FDD35 call 0x5E3590` / `0x5FDD43 call 0x5E3750`）が、その利用は root motion 速度計算 `0x4723A0` の `0x472469: d8 8b bc 00 00 00 fmul dword [ebx+0xbc]` であり、シーケンスの Frequency や時刻へは書かれていない（再生速度を actor 速度で直接スケールする命令は確認されない）。
- 結論: 再生速度は KF の `Frequency`（+0x28）とフェードランプで決まり、動的な速度倍率でシーケンス時刻を伸縮する処理は今回の経路では未確認（別経路の有無は未確認）。

### 4.2 ループ [確定(命令)]

- KF `CycleType` は seq+0x24。`0x6C8E40` が読込（`0x6C92EE: 89 4e 24 mov [esi+0x24],ecx`）。
- `0x6C5FC0` の時間クランプ/ラップ: `0x6C5FF4: 83 7e 24 00 cmp dword [esi+0x24],0`。
  - `==0`（ループ）: 区間 `[+0x2C, +0x30]` の長さ `0x6C6019: d9 46 30; 0x6C601C: d8 66 2c` で剰余を計算（`0x6C605B: e8 9a cb 2b 00 call 0x982BFA`、`0x6C6068: d8 46 2c fadd dword [esi+0x2c]`）し、+0x2C/+0x30 にクランプ。
  - `!=0`（非ループ/クランプ）: `0x6C6013: 0f 85 9e 00 00 00 jne 0x6C60B7` でラップを飛ばし、端点クランプのみ（`0x6C607B`〜`0x6C60A3` の比較）。
- 43 表 category +0x0C との整合検証: `0x51B962: 8b 04 85 ec 02 b1 00 mov eax,[eax*4+0xb102ec]`（category）、`0x51B969: 83 f8 01 cmp eax,1`。category==1 で seq+0x24 != 0 なら `0x51B972: 83 7a 24 00 cmp dword [edx+0x24],0` の結果 0 でなく、`0x51B97D: 68 88 2b a5 00 push 0xa52b88`（`'%s' should be a looping animation.`）を警告。非 loop category で seq+0x24 == 0 なら `0x51B98D: 83 79 24 00 cmp dword [ecx+0x24],0` が 0 → `0x51B998: 68 60 2b a5 00 push 0xa52b60`（`'%s' should NOT be a looping animation.`）を警告。SpecialIdle（group==2）は検証除外（`0x51B95A: 83 fe 02 cmp esi,2; 0x51B95D: 74 4b je`）。
- 0x6C6140 の状態名表（0..6）は `INACTIVE/ANIMATING/EASEIN/EASEOUT/TRANSSOURCE/TRANSDEST/MORPHSOURCE`。0 でない間は manager の active 配列に残り、`0x6CA950` が 0 へ戻すと `0x6C4200` が除去する（`0x6C422D: 83 7b 44 00 cmp dword [ebx+0x44],0`; `0x6C4233: 83 46 54 ff add dword [esi+0x54],-1`）。

### 4.3 イベント通知 [確定(命令)]

イベント通知は 2 系統ある。いずれも KF の `NiTextKeyExtraData`（seq+0x20）をロード期 `0x51B490` が読み、TESAnimGroup にコンパイルした表を実行時にポーリングする方式で、`NiControllerSequence` の更新ループ（`0x6CA950`）から直接 text-key コールバックを呼ぶ経路は確認されない。

1. **action time 表（Start/End/Hit/Attach/Detach/Hold/Release/Attack 等）**
   - ロード期: `0x51B68C: 8b 42 20 mov eax,[edx+0x20]`（text keys ブロック）、`0x51B697: 8b 50 0c mov edx,[eax+0xc]`（件数）、`0x51B69A: 8b 40 10 mov eax,[eax+0x10]`（配列）。期待キー文字列は 43 表 category と key 行から `0x51B883: 8b 0c 85 ec 02 b1 00 mov ecx,[eax*4+0xb102ec]` + `0x51B88D: 8b 0c 85 00 09 b1 00 mov ecx,[eax*4+0xb10900]` で取得。時刻が有効なら `0x51B92E: d9 05 34 06 a3 00 fld dword [0xa30634]`（-1.0f 基準）と比較し、`0x51B94A: 8b 54 24 2c mov edx,[esp+0x2c]`（action index）を index に `0x51B953: d9 1c 90 fstp dword [eax+edx*4]` へ格納。取得関数は `0x51AE20`（`0x51AE56: 8b 4e 0c mov ecx,[esi+0xc]`（count 比較）、`0x51AE8F: d9 04 b8 fld dword [eax+edi*4]` で返す）。
   - 実行時: AnimController 更新 `0x476D10` がスロットごとの seq 時刻 `[edi+0x48] + [esi+0x94]` を action time と比較し（`0x4770D4: 8b 44 9e 48 mov eax,[esi+ebx*4+0x48]`; `0x4770F9: e8 22 3d 0a 00 call 0x51AE20`; `0x4770FE: dc 5c 24 20 fcomp qword [esp+0x20]`; `0x477109: 83 44 9e 48 01 add dword [esi+ebx*4+0x48],1`）、Hit/End 等で pending シーケンス起動（`0x477158: e8 03 f1 ff ff call 0x476260`）や次 action へ遷移する（分岐先は `0x4770CD: ff 24 85 38 7b 47 00 jmp [eax*4+0x477b38]` の jump table）。
2. **Sound:/Enum: イベント表（+0x24/+0x28）**
   - ロード期: `0x51B796: 6a 06 push 6; 0x51B79A: 68 bc 2b a5 00 push 0xa52bbc`（`Blend:`）は長さ 6 の数値を animgroup+0x21 へ（`0x51B7C0: 88 42 21 mov [edx+0x21],al` / `0x51B7D8: 88 41 21 mov [ecx+0x21],al`）。`0x51B7E0: 6a 06; push 0xa52bb4`（`Sound:`）と `0x51B7F8: 6a 05; push 0xa52bac`（`Enum:`）は `0x51BA82` 側へ分岐し、`0x51ACF0`（配列再確保: `0x51BC43: e8 a8 f0 ff ff call 0x51ACF0` / `0x51BCAD call 0x51ACF0`）で +0x24 件数と +0x28 16 B エントリ配列を拡張し、時刻・種別 byte(+4)・ID/値(+8/+C) を格納する（`0x51BC5D: d9 1c 01 fstp [ecx+eax*1]`; `0x51BC77: 88 5c 06 04 mov [esi+eax*1+4],bl`; `0x51BC7E: 89 7c 16 08 mov [esi+edx*1+8],edi`、Sound 側は `0x51BC95: e8 f6 b7 f2 ff call 0x447490` で文字列→ID、`0x51BCC7: d9 1c 02 fstp [edx+eax*1]`、`0x51BCDB: 89 5c 01 0c mov [ecx+eax*1+0xc],ebx`）。Enum の 16 名表は `0x51BB70: 8b 0c 9d c0 09 b1 00 mov ecx,[ebx*4+0xb109c0]` で照合。
   - 実行時: `0x476D10` から `0x477AB1: e8 ba 34 0a 00 call 0x51AF70` へ dispatch。`0x51AF70` は animgroup の +0x24 件数（`0x51AF92: 8b 41 24 mov eax,[ecx+0x24]`）と +0x28 配列（`0x51AFBD: 8b 69 28 mov ebp,[ecx+0x28]`）を走査し、前回時刻〜現在時刻の区間に入ったエントリの時刻 `0x51AFCD: d9 45 00 fld [ebp]` と種別 byte を判定して効果を実行する（`0x51AFF2: f6 c4 41 test ah,0x41; 0x51AFF5: 0f 85 10 04 00 00 jne 0x51B40B` で区間外 skip。種別 0..3 → `0x51B262: e8 a9 5f 19 00 call 0x6B1210`、9/10 → `0x51B390/0x51B39D call 0x6B07F0`、Sound 実行 → `0x51B059 call 0x6AE0A0` や `0x51B0C9 call 0x6B7280` / `0x51B0D7 call 0x6B7310` / `0x51B0E2 call 0x6AC3E0`、case 0xC → `0x51B180 call 0x6AC420`、case 0xD → `0x51B12B call 0x65DC50`、case 0xE/0xF → `0x51B1E3 call 0x65A970`）。
- 結論: イベント通知は「ある」（action time の状態遷移ポーリング + Sound/Enum の時刻トリガ発火）。ただし通知主体は TESAnimGroup（0x476D10/0x51AF70）であり、NiControllerSequence 本体の text-key コールバックではない。`Blend:` byte（+0x21）は blend 遷移時間、`m:` prefix（`0x51B74B: 8b 15 c4 41 b2 00 mov edx,ds:0xb241c4` = `"m:"`、`0x51B785: 88 48 20 mov [eax+0x20],cl`）は morph 互換フラグとして 0x474530 の分岐（`0x4749AA..`）に使われる。

## 5. 未確認・残件

- manager Update vtable +0x54 = `0x6C4200` を呼ぶ上位エンジンのコールサイトと、渡される絶対時刻の生成源（ゲーム時刻 / フレーム delta のどちらを意味するか）は本タスクで未追跡。
- BlendInterpolator の flags +0xC（bit0 ManagerControlled / bit1 OnlyUseHighestWeight / bit2 再計算要求）と閾値 +0x1C の初期化・設定元は未追跡（使用側 `0x6CD0F0` と `0x6CBDF0` の参照のみ確認）。
- `0x6C5860` が生成する `__TempBlendSequence__`（クロスフェード用一時シーケンス）の内部の重み配分式と、`0x6C9D30` の引数全ての意味は未確定（呼び出し関係 `0x6C5C70 → 0x6C5860 / 0x6C9D30` は確認）。
- KF ControlledBlock Priority byte（+0xD）の値ごとの実効差（同一 priority と min/max 群の境界、0xFF→既定値 0 の実測確認）は静的コードのみで、実機挙動は未確認。
- `0x6CC900`（2 体専用正規化）は priority 順と閾値分岐を読んだが、multithread/浮動小数の丸め差は未検証。
- `NiKeyframeController`（KF 内 NiTransformInterpolator / NiFloatInterpolator / NiBSpline 等）の評価関数本体は known_out_of_corpus のため未展開。0x6CA950 から 0x6C6DC0 までと、0x6CBEE0 の interp vcall +0x4C / 0x6CCBC0 の +0x38 呼び出しまでを境界とする。

## 6. 停止条件

**非該当。** 段 S0–S10 の入力元・出力・担当アドレスを実命令で特定した。ただし上記のとおり外部供給 2 点（manager Update の時刻源、BlendInterpolator flags/threshold の設定元）は未確認として明記し、段の分解自体は止まっていない。

## 7. 判定

- 条件1（段分解・入力/出力/担当アドレス）: PASS（S0–S10 を実命令付きで列挙。外部時刻源・flags 初期化元は未確認として分離）。
- 条件2（グループ表 index の決定箇所）: PASS（ロード期 0x51B490 の 0x51B82A 名前照合、実行時 0x5FCAB0 + 0x51A9B0/0x51AC70/0x470D20）。PASS。
- 条件2b（biped スロットとの関係）: PASS（43 表 +0x08 は AnimController 5 スロット。0xB06588/0xB06574 は再生経路に出現せず非紐づけ）。
- 条件3（ブレンド重みの供給元・正規化）: PASS（KF Priority +0xD → 0x6CC5C0 unit priority +0xC、seq weight +0x1C × 0x6CA950 ramp → 0x6C6DC0 unit weight +4、0x6CD0F0 の優先度群・分母・閾値・OnlyUseHighestWeight 式を実命令で確認）。
- 条件4（再生速度・ループ・イベント通知）: PASS（speed = KF Frequency +0x28 / 0x6C5FC0、loop = CycleType +0x24 の 0 ラップ else クランプ + 0x51B490 の category 検証、event = 0x51B490 が text key を TESAnimGroup 化し 0x476D10/0x51AE20 と 0x51AF70 が実行時処理）。
