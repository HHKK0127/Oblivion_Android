id: v943
title: v943 — XESP 第 2 dword 上位ビットと XRGD 28B 要素（Lane AA）
claim: 1. XESP 第 2 dword（flags）の各ビットの意味と読み手（exe 命令・参照関数 VA）。v931 は最下位 byte bit0（oppositeState）のみ確認済み。上位 bits（bit1..31）を全数実データで分布確認し、読み手の分岐を追う。ExtraData 0x3f の格納先と有効化/無
status: confirmed
kind: 確定
targets: 0x497640, 0x497830, 0x497500, 0x41e210, 0x420340, 0x420380, 0x800, 0x00070F51, 0x41ffa0, 0x497470, 0x4978a0, 0x497950
evidence: 確定(命令), 確定(データ), 部分確定, 推測
created: 2026-12-16
split: none
claims:
  - {target: 0x3f, status: hypothesis, text: "1. XESP 第 2 dword（flags）の各ビットの意味と読み手（exe 命令・参照関数 VA）。v931 は最下位 byte bit0（oppositeState）のみ確認済み。上位 bits（bit1..31）を全数実データで分布確認し、読み手の分岐を追う。ExtraData 0x3f の格納先と有効化/無効化判定の式を示す。"}
  - {target: 0x497470, status: hypothesis, text: "2. XRGD 要素の構造（28 B 単位の内部フィールド、17/18/22 要素、476/504/616 B）とラグドール構築への渡し方（`0x497470` 以降の消費関数、ExtraData 0x19 を読む物理/アニメ側）。各 28B 要素の型・オフセット・値域を実データで確認する。"}
  - {target: 0x3f, status: hypothesis, text: "#### 1-1. ローダと格納先（ExtraData 0x3f）"}
  - {target: 0x425fc8, status: hypothesis, text: "ローダ 0x425fc8→0x4260c6（v931 の原文を再確認）:"}
  - {target: 0x50534558, status: confirmed, text: "425fc8: 3d 58 45 53 50        cmp    eax,0x50534558              ; XESP"}
  - {target: 0x4260c6, status: confirmed, text: "425fcd: 0f 84 f3 00 00 00     je     0x4260c6"}
  - {target: 0x14, status: hypothesis, text: "4260c8: 89 44 24 14           mov    DWORD PTR [esp+0x14],eax    ; dword0 = 0"}
  - {target: 0x18, status: hypothesis, text: "4260cc: 89 44 24 18           mov    DWORD PTR [esp+0x18],eax    ; dword1 = 0"}
  - {target: 0x8, status: hypothesis, text: "4260d0: 6a 08                 push   0x8"}
  - {target: 0x18, status: hypothesis, text: "4260d2: 8d 44 24 18           lea    eax,[esp+0x18]"}
  - {target: 0x450c20, status: hypothesis, text: "4260d9: e8 42 ab 02 00        call   0x450c20                    ; 8B を buf へ"}
  - {target: 0x14, status: hypothesis, text: "4260de: 8b 4c 24 14           mov    ecx,DWORD PTR [esp+0x14]    ; dword0 = parent FormID"}
  - {target: 0x420280, status: hypothesis, text: "4260e5: e8 96 a1 ff ff        call   0x420280"}
  - {target: 0x18, status: hypothesis, text: "4260ea: 8b 54 24 18           mov    edx,DWORD PTR [esp+0x18]    ; dword1"}
  - {target: 0x420380, status: hypothesis, text: "4260f1: e8 8a a2 ff ff        call   0x420380"}
  - {target: 0x3f, status: hypothesis, text: "420380: 6a 3f                 push   0x3f"}
  - {target: 0x41e210, status: hypothesis, text: "420382: e8 89 de ff ff        call   0x41e210                    ; ExtraData type 0x3f を取得"}
  - {target: 0x420392, status: hypothesis, text: "420389: 74 07                 je     0x420392"}
  - {target: 0x4, status: confirmed, text: "42038b: 8a 4c 24 04           mov    cl,BYTE PTR [esp+0x4]       ; dword1 の最下位 byte のみ"}
  - {target: 0x10, status: confirmed, text: "42038f: 88 48 10              mov    BYTE PTR [eax+0x10],cl"}
  - {target: 0x4, status: hypothesis, text: "420392: c2 04 00              ret    0x4"}
  - {target: 0x14, status: hypothesis, text: "420280: ... 4202ce: 6a 14        push   0x14                        ; ExtraData オブジェクト 0x14 B"}
  - {target: 0x401f00, status: hypothesis, text: "4202d0: e8 2b 1c fe ff        call   0x401f00"}
  - {target: 0x42a5e0, status: hypothesis, text: "4202ea: e8 f1 a2 00 00        call   0x42a5e0"}
  - {target: 0xc, status: hypothesis, text: "4202fe: 89 78 0c              mov    DWORD PTR [eax+0xc],edi     ; +0xc = parent FormID"}
  - {target: 0x4, status: hypothesis, text: "42a5e4: c6 40 04 3f           mov    BYTE PTR [eax+0x4],0x3f"}
  - {target: 0x8, status: hypothesis, text: "42a5e8: 89 48 08              mov    DWORD PTR [eax+0x8],ecx"}
  - {target: 0xa3598c, status: hypothesis, text: "42a5ef: c7 00 8c 59 a3 00     mov    DWORD PTR [eax],0xa3598c"}
  - {target: 0xc, status: hypothesis, text: "42a5f1: 89 48 0c              mov    DWORD PTR [eax+0xc],ecx"}
  - {target: 0x10, status: hypothesis, text: "42a5f4: 88 48 10              mov    BYTE PTR [eax+0x10],cl"}
  - {target: 0x3f, status: hypothesis, text: "ExtraData 0x3f のレイアウト [確定(命令)]:"}
  - {target: 0x00, status: hypothesis, text: "+0x00  vtable ptr (0xa3598c)"}
  - {target: 0x04, status: hypothesis, text: "+0x04  u8 type = 0x3f（+0x05..+0x07 は未定義）"}
  - {target: 0x08, status: hypothesis, text: "+0x08  dword（ctor で 0 初期化）"}
  - {target: 0x0c, status: hypothesis, text: "+0x0c  u32 parent FormID（0x420280 が [eax+0xc] に格納 / 0x420260 が [eax+0xc] を返す）"}
  - {target: 0x10, status: hypothesis, text: "+0x10  u8 flags（XESP dword1 の最下位 byte のみ。+0x11..+0x13 は ctor が書かない未初期化）"}
  - {target: 0x420280, status: hypothesis, text: "- `0x420280` は parent FormID が 0 のとき `4202ac: je 0x42031a`→`42031a: call 0x41e160` で ExtraData を削除する経路を持つ。実データの parent FormID==0 は 0 件（後述）[確定(命令)]。"}
  - {target: 0x420380, status: hypothesis, text: "- 0x420380 に渡されるのは `4260ea: mov edx,[esp+0x18]`（dword1 全体）だが、0x420380 は `42038b: mov cl,[esp+0x4]` で **最下位 byte だけ** を読む。したがって dword1 の bytes[5..7]（bits 8..31）は ExtraData 0x3f に保存すらされない [確定(命令)]。"}
  - {target: 0x420340, status: hypothesis, text: "flags byte の getter は 0x420340 のみ:"}
  - {target: 0x3f, status: hypothesis, text: "420340: 6a 3f                 push   0x3f"}
  - {target: 0x41e210, status: hypothesis, text: "420342: e8 c9 de ff ff        call   0x41e210"}
  - {target: 0x420351, status: hypothesis, text: "420349: 74 06                 je     0x420351"}
  - {target: 0x10, status: hypothesis, text: "42034b: 8a 40 10              mov    al,BYTE PTR [eax+0x10]"}
  - {target: 0x1, status: hypothesis, text: "42034e: 24 01                 and    al,0x1                      ; bit0 のみ"}
  - {target: 0x420360, status: hypothesis, text: "- setter 0x420360 は bit0 のみを操作する: `420372: or BYTE PTR [eax+0x10],0x1` / `420379: and BYTE PTR [eax+0x10],0xfe`。setter 0x420380 は byte 全体を書くが、呼び出し元は loader `4260f1` と複製経路 `428773` の 2 箇所のみ [確定(命令)]。"}
  - {target: 0x10, status: hypothesis, text: "- 複製経路 `42876c: movzx eax,BYTE PTR [esi+0x10]; push eax; call 0x420380` も byte をそのまま運ぶだけで、ビット検査はしない [確定(命令)]。"}
  - {target: 0xa3598c, status: hypothesis, text: "- XESP の vtable 0xa3598c 側の比較メソッド `0x429620` は `+0xc`（parent FormID）と `BYTE PTR [eax+0x10]` を `cmp dl,BYTE PTR [esi+0x10]` で不透明 byte として等値比較するのみ（ビット別の意味は見ない）[確定(命令)]。"}
  - {target: 0x420340, status: hypothesis, text: "- flags getter 0x420340 の全呼び出し元（7 箇所）: `0x4da2e8`, `0x4dbfbb`, `0x4ddad0`, `0x4def89`, `0x4dfb0c`, `0x4e0209`, `0x4e4800`。全箇所が戻り値 `al` を `test al,al` / 真偽値として扱い、bit0 以外のマスクは存在しない [確定(命令)]。"}
  - {target: 0x41e210, status: hypothesis, text: "- `0x41e210` へ type `push 0x3f` する箇所の全数列挙: `0x420262`（parent getter）, `0x4202aa`（parent setter）, `0x420342`（flags getter）, `0x420362`（bit0 setter）, `0x420382`（byte setter）, `0x4da0ea`（debug/log 用の存在確認で `0x9832e6` に渡すだけ）。XESP flags byte を読むビット分岐は `0x42034e: and al,0x1` 以外に存在しない [確定(命令)]。"}
  - {target: 0x4da2d0, status: hypothesis, text: "`0x4da2d0`（XESP を逆向きに辿って親の有効状態を反映する経路）:"}
  - {target: 0x420260, status: hypothesis, text: "4da2db: e8 80 5f f4 ff        call   0x420260                    ; eax = parent FormID"}
  - {target: 0x4da315, status: hypothesis, text: "4da2e4: 74 2f                 je     0x4da315                    ; 親なしなら何もしない"}
  - {target: 0x420340, status: hypothesis, text: "4da2e8: e8 53 60 f4 ff        call   0x420340                    ; al = oppositeState bit0"}
  - {target: 0x4da301, status: hypothesis, text: "4da2ef: 74 10                 je     0x4da301                    ; opposite=0"}
  - {target: 0x8, status: hypothesis, text: "4da2f1: 8b 47 08              mov    eax,DWORD PTR [edi+0x8]     ; parent の flags dword"}
  - {target: 0xb, status: hypothesis, text: "4da2f4: c1 e8 0b              shr    eax,0xb                     ; bit11 (0x800) を bit0 へ"}
  - {target: 0xffffff01, status: hypothesis, text: "4da2f9: 25 01 ff ff ff        and    eax,0xffffff01"}
  - {target: 0x4da30e, status: hypothesis, text: "4da2ff: eb 0d                 jmp    0x4da30e"}
  - {target: 0x8, status: hypothesis, text: "4da301: 8b 4f 08              mov    ecx,DWORD PTR [edi+0x8]"}
  - {target: 0xb, status: hypothesis, text: "4da304: c1 e9 0b              shr    ecx,0xb"}
  - {target: 0xffffff01, status: hypothesis, text: "4da307: 81 e1 01 ff ff ff     and    ecx,0xffffff01"}
  - {target: 0x46aba0, status: hypothesis, text: "4da310: e8 8b 08 f9 ff        call   0x46aba0"}
  - {target: 0x4, status: hypothesis, text: "46aba0: 80 7c 24 04 00        cmp    BYTE PTR [esp+0x4],0x0"}
  - {target: 0x46abb0, status: hypothesis, text: "46aba5: 74 09                 je     0x46abb0"}
  - {target: 0x8, status: hypothesis, text: "46aba7: 81 49 08 00 08 00 00  or     DWORD PTR [ecx+0x8],0x800"}
  - {target: 0x46abb7, status: hypothesis, text: "46abae: eb 07                 jmp    0x46abb7"}
  - {target: 0x8, status: hypothesis, text: "46abb0: 81 61 08 ff f7 ff ff  and    DWORD PTR [ecx+0x8],0xfffff7ff"}
  - {target: 0x40, status: hypothesis, text: "46abb9: 8b 50 40              mov    edx,DWORD PTR [eax+0x40]"}
  - {target: 0x4, status: hypothesis, text: "46abbc: c7 44 24 04 01 00 00 40 mov    DWORD PTR [esp+0x4],0x40000001"}
  - {target: 0x800, status: hypothesis, text: "- 判定式は **子の有効 bit = 親 REFR/ACHR/ACRE の runtime flags bit11 (0x800) XOR XESP flags byte bit0 (oppositeState)**。親が存在しない場合は更新しない。0x46aba0 は `[child+8]` の bit 0x800 を設定/解除し、`vtable+0x40` を引数 `0x40000001` で呼ぶ [確定(命令)]。"}
  - {target: 0x4dbf90, status: hypothesis, text: "- 子へ反映する他の呼び出し元（0x4dbf90 の子再帰、0x4ddad0/0x4e4800 の type 0x40 子リスト走査、0x4dfb0c/0x4e0209 の状態更新、0x4def89 の複製）も同じ `oppositeState=bit0` の反転/コピーのみを使う [確定(命令)]。"}
  - {target: 0x0, status: confirmed, text: "byte4 (flags byte) values: {'0x0': 8036, '0x1': 1625}"}
  - {target: 0xfe, status: hypothesis, text: "byte4 & 0xfe nonzero count: 0          # bit1..7 は全 9661 件で 0"}
  - {target: 0x00000000, status: confirmed, text: "dword1 == 0x00000000: 5116 / dword1 == 0x00000001: 989"}
  - {target: 0x3f, status: hypothesis, text: "- bits 1..7 は全件 0 かつ読み手なし。bits 8..31（bytes[5..7]）は 3,556 件で非零だが、loader が低 byte のみ保存するため ExtraData 0x3f に格納先が存在せず、exe の読み手も 0 [確定(命令)]。bytes[5..7] の由来（パディング残骸と見られる）は [推測]（未確認）。"}
  - {target: 0x19, status: hypothesis, text: "#### 2-1. ローダと格納先（ExtraData 0x19 + 8 B data object）"}
  - {target: 0x19, status: hypothesis, text: "425c4e: 6a 19                 push   0x19                        ; ExtraData type 0x19"}
  - {target: 0x41e210, status: hypothesis, text: "425c52: e8 b9 85 ff ff        call   0x41e210"}
  - {target: 0x10, status: hypothesis, text: "425c5d: 6a 10                 push   0x10                        ; 外側 ExtraData 0x10 B"}
  - {target: 0x42a300, status: hypothesis, text: "425c79: e8 82 46 00 00        call   0x42a300                    ; [eax+4]=0x19, [eax+0xc]=0"}
  - {target: 0x8, status: hypothesis, text: "425c84: 6a 08                 push   0x8                         ; 内側 data object 8 B"}
  - {target: 0x497210, status: hypothesis, text: "425ca8: e8 63 15 07 00        call   0x497210                    ; byte[0]=0, dword[4]=0"}
  - {target: 0xc, status: hypothesis, text: "425cbc: 89 46 0c              mov    DWORD PTR [esi+0xc],eax     ; 外側+0xc = 8B data obj"}
  - {target: 0x41e0a0, status: hypothesis, text: "425cbf: e8 dc 83 ff ff        call   0x41e0a0                    ; list へ追加"}
  - {target: 0xc, status: hypothesis, text: "425cc4: 8b 4e 0c              mov    ecx,DWORD PTR [esi+0xc]"}
  - {target: 0x497470, status: hypothesis, text: "425cc8: e8 a3 17 07 00        call   0x497470                    ; parse"}
  - {target: 0x426251, status: hypothesis, text: "425ccf: 0f 85 7c 05 00 00     jne    0x426251"}
  - {target: 0xa351cc, status: hypothesis, text: "425cd5: 68 cc 51 a3 00        push   0xa351cc                    ; \"Failed to load RagDoll Data.\""}
  - {target: 0x4, status: hypothesis, text: "42a304: mov    BYTE PTR [eax+0x4],0x19"}
  - {target: 0xa35950, status: hypothesis, text: "42a30b: mov    DWORD PTR [eax],0xa35950"}
  - {target: 0xc, status: hypothesis, text: "42a311: mov    DWORD PTR [eax+0xc],0"}
  - {target: 0x0, status: hypothesis, text: "497212: mov    BYTE PTR [eax],0x0        ; count = 0"}
  - {target: 0x4, status: hypothesis, text: "497215: mov    DWORD PTR [eax+0x4],0     ; ptr = NULL"}
  - {target: 0x4510b0, status: hypothesis, text: "497470: ... 49747d: call 0x4510b0               ; タグ XRGD 確認"}
  - {target: 0x44475258, status: hypothesis, text: "497482: cmp eax,0x44475258                    ; XRGD"}
  - {target: 0x254, status: hypothesis, text: "49748a: mov esi,[ebp+0x254]                 ; payload 長"}
  - {target: 0x24924925, status: hypothesis, text: "497490: mov eax,0x24924925"}
  - {target: 0x4, status: hypothesis, text: "49749f: shr eax,0x4                          ; eax = size / 28"}
  - {target: 0x4974e1, status: hypothesis, text: "4974af: jne 0x4974e1                         ; 不一致 → count=0 で失敗"}
  - {target: 0x1c, status: hypothesis, text: "4974b5: mov ecx,0x1c"}
  - {target: 0x401f00, status: hypothesis, text: "4974c4: call 0x401f00                          ; blob 確保"}
  - {target: 0x4, status: hypothesis, text: "4974d0: mov DWORD PTR [edi+0x4],eax         ; dataobj+4 = blob ptr"}
  - {target: 0x450c20, status: hypothesis, text: "4974d3: call 0x450c20                          ; payload 全長を読込"}
  - {target: 0x1, status: hypothesis, text: "4974db: mov al,0x1"}
  - {target: 0x0, status: hypothesis, text: "4974e1: mov BYTE PTR [edi],0x0              ; 失敗時 count=0"}
  - {target: 0x19, status: hypothesis, text: "ExtraData 0x19 の格納先 [確定(命令)]:"}
  - {target: 0x10, status: hypothesis, text: "外側 ExtraData (0x10 B, ctor 0x42a300): +0x04 u8 type=0x19, +0x0c ptr → 8B data object"}
  - {target: 0x497210, status: hypothesis, text: "内側 8B data object (ctor 0x497210): +0x00 u8 count, +0x01..+0x03 (パディング), +0x04 ptr → blob (count × 28 B)"}
  - {target: 0x497640, status: hypothesis, text: "#### 2-2. 28 B 要素のフィールド（消費関数 0x497640 と逆方向 writer 0x497500 の両方から確認）"}
  - {target: 0x497830, status: hypothesis, text: "消費側 `0x497830`（ecx = 8B data object、引数 = actor/object）:"}
  - {target: 0x0, status: hypothesis, text: "49784e: cmp BYTE PTR [edi],0x0                ; count==0 なら何もしない"}
  - {target: 0x8, status: hypothesis, text: "497855: mov edx,DWORD PTR [eax+0x8]"}
  - {target: 0xc, status: hypothesis, text: "49785d: lea eax,[esp+0xc]                     ; cursor 変数 (0)"}
  - {target: 0x497640, status: hypothesis, text: "497865: call 0x497640                         ; 28B 要素をノードへ適用"}
  - {target: 0x0, status: hypothesis, text: "497870: push 0x0 / push 0x1 / push 0x1 / push esi"}
  - {target: 0x88d070, status: hypothesis, text: "497877: call 0x88d070                          ; 失敗時通知"}
  - {target: 0x8, status: hypothesis, text: "497883: cmp DWORD PTR [esp+0x8],ecx           ; cursor == count ?"}
  - {target: 0x497640, status: hypothesis, text: "消費側 `0x497640` の要素フィールド読み取り:"}
  - {target: 0x4, status: hypothesis, text: "4976a5: mov eax,DWORD PTR [edi+0x4]            ; blob ptr (edi = 8B data object)"}
  - {target: 0x8, status: hypothesis, text: "4976a8: shr ecx,0x8"}
  - {target: 0x1f, status: hypothesis, text: "4976ae: and ecx,0x1f                            ; node から得た part/node index (0..31)"}
  - {target: 0x00, status: hypothesis, text: "4976b1: cmp BYTE PTR [eax],cl                   ; 要素 +0x00 と比較"}
  - {target: 0x4976c1, status: hypothesis, text: "4976b3: je  0x4976c1"}
  - {target: 0x4, status: hypothesis, text: "4976c1: mov ecx,DWORD PTR [eax+0x4]"}
  - {target: 0x54, status: hypothesis, text: "4976c4: mov DWORD PTR [ebx+0x54],ecx           ; +0x04 → node+0x54"}
  - {target: 0x8, status: hypothesis, text: "4976c7: mov edx,DWORD PTR [eax+0x8]"}
  - {target: 0x4, status: hypothesis, text: "4976ca: add eax,0x4"}
  - {target: 0x58, status: hypothesis, text: "4976cd: mov DWORD PTR [ebx+0x58],edx           ; +0x08 → node+0x58"}
  - {target: 0x8, status: hypothesis, text: "4976d0: mov eax,DWORD PTR [eax+0x8]"}
  - {target: 0x5c, status: hypothesis, text: "4976d3: mov DWORD PTR [ebx+0x5c],eax           ; +0x0c → node+0x5c"}
  - {target: 0x18, status: hypothesis, text: "4976e4: fld DWORD PTR [edx+ecx*4+0x18]         ; +0x18 (arg2)"}
  - {target: 0x14, status: hypothesis, text: "4976e9: ... push arg2, arg1=+0x14, arg0=+0x10"}
  - {target: 0x24, status: hypothesis, text: "4976f2: lea ecx,[esp+0x24]"}
  - {target: 0x711580, status: hypothesis, text: "497703: call 0x711580                          ; 3 角 (rad) → 3x3 行列 (9 dword)"}
  - {target: 0x30, status: hypothesis, text: "497708: lea edi,[ebx+0x30]"}
  - {target: 0x9, status: hypothesis, text: "49770b: mov ecx,0x9"}
  - {target: 0x30, status: hypothesis, text: "497714: rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]  ; node+0x30..+0x53 へ 36 B"}
  - {target: 0xc, status: hypothesis, text: "497716: ... or WORD PTR [ebp+0xc],0x40        ; node+0xc |= 0x40"}
  - {target: 0x70, status: hypothesis, text: "497727: call [vtable+0x70] (push 0, push 1)"}
  - {target: 0x44, status: hypothesis, text: "49772d: mov eax,[esp+0x44] ; add DWORD PTR [eax],1  ; cursor++"}
  - {target: 0x497500, status: hypothesis, text: "逆方向 writer `0x497500`（実行中ノードツリー → 28B blob を再構築）。呼び出し元は `0x4975ed`（自己再帰）、`0x49792e`（`0x4978a0` 内）、`0x4979ae`（`0x497950` 内）。`0x4978a0` は `0x497950` 経由で ExtraData 0x19 の set/rebuild ヘルパ `0x424870` から呼ばれる（`0x424970` は `0x497370` で blob を直接コピーする別経路）:"}
  - {target: 0x0, status: hypothesis, text: "497552: lea ecx,[eax*8+0x0]"}
  - {target: 0x1f, status: hypothesis, text: "497559: and dl,0x1f                              ; node の part index (>>8 & 0x1f)"}
  - {target: 0x4, status: hypothesis, text: "49755e: mov eax,DWORD PTR [edi+0x4]"}
  - {target: 0x00, status: hypothesis, text: "497561: mov BYTE PTR [eax+ecx*4],dl             ; 要素 +0x00 へ byte のみ書く"}
  - {target: 0x54, status: hypothesis, text: "497576: mov ecx,DWORD PTR [ebp+0x54]"}
  - {target: 0x54, status: hypothesis, text: "497579: mov DWORD PTR [eax],ecx                 ; node+0x54 → 要素 +0x04"}
  - {target: 0x58, status: hypothesis, text: "49757b: mov edx,DWORD PTR [ebp+0x58]"}
  - {target: 0x4, status: hypothesis, text: "49757e: mov DWORD PTR [eax+0x4],edx             ; node+0x58 → 要素 +0x08"}
  - {target: 0x5c, status: hypothesis, text: "497581: mov ecx,DWORD PTR [ebp+0x5c]"}
  - {target: 0x8, status: hypothesis, text: "497584: mov DWORD PTR [eax+0x8],ecx             ; node+0x5c → 要素 +0x0c"}
  - {target: 0x18, status: hypothesis, text: "497595: ... lea ecx,[eax+0x18], lea edx,[eax+0x14], add eax,0x10"}
  - {target: 0x30, status: hypothesis, text: "4975a4: lea ecx,[ebp+0x30]                       ; node+0x30 の 3x3 行列"}
  - {target: 0x711300, status: hypothesis, text: "4975a7: call 0x711300                             ; 行列 → 3 角 (rad) を +0x10/+0x14/+0x18 へ"}
  - {target: 0x00, status: hypothesis, text: "+0x00    1    u8                 part/node index。0x497640 が [index] と cmp、writer も書く  0..18（内訳は下記）"}
  - {target: 0x01, status: hypothesis, text: "+0x01    3    padding/unused     0x497640 は読まず、0x497500 も書かない。ESM 8015/13577 が非零"}
  - {target: 0x04, status: hypothesis, text: "+0x04    4    f32 (vec3.x)       → node+0x54（writer は node+0x54 → +0x04）               min -16184.807617 / max 12181.582031 / zero 687"}
  - {target: 0x08, status: hypothesis, text: "+0x08    4    f32 (vec3.y)       → node+0x58（writer は node+0x58 → +0x08）               min -15426.019531 / max 16223.791992 / zero 754"}
  - {target: 0x0c, status: hypothesis, text: "+0x0c    4    f32 (vec3.z)       → node+0x5c（writer は node+0x5c → +0x0c）               min  -4515.416992 / max  1356.604736 / zero 764"}
  - {target: 0x10, status: hypothesis, text: "+0x10    4    f32 (euler.x rad)  → 0x711580 で fsincos→行列。writer は 0x711300 で逆変換   min -3.141098 / max 3.140589 / zero 10"}
  - {target: 0x14, status: hypothesis, text: "+0x14    4    f32 (euler.y rad)  同上                                                     min -1.569105 / max 1.562840 / zero 11"}
  - {target: 0x18, status: hypothesis, text: "+0x18    4    f32 (euler.z rad)  同上                                                     min -3.141417 / max 3.140612 / zero 0"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10..+0x1b` が 3 個の角度（ラジアン）である根拠: 0x711580 が 3 引数に `fsincos` を 3 回適用し、回転行列を積算して 9 dword（3x3）を返す。実データ範囲も X が ±π、Y が ±π/2、Z が ±π に収まる [確定(命令)] / [確定(データ)]。"}
  - {target: 0x04, status: hypothesis, text: "- `+0x04..+0x0f` の 3 float は node+0x54/+0x58/+0x5c と 1 対 1 に往復する 3D ベクトル。物理的なラベル（位置/オフセット）は [部分確定]、型が 3×f32 であることは [確定(命令)]。"}
  - {target: 0x00, status: hypothesis, text: "- `+0x00` の part/index は 0x497640 で `(nodeの何か >>8) & 0x1f` と一致比較され、0..31 に収まる 5 bit index。実データは 0..18 のみ出現（0:186, 1:744, 2:1567, 17:323, 18:157、その他 3..16 が各 730〜764）[確定(データ)]。"}
  - {target: 0x01, status: hypothesis, text: "- `+0x01..+0x03` は消費側が一切読まず、writer も byte0 と 6 float だけを書く。ESM では 13,577 要素中 8,015 要素が非零で、値は一貫した構造を持たない（float の上位 3 B 断片やポインタ断片に見えるが由来未確認）。未使用パディング [確定(命令)]、由来は [推測]。"}
  - {target: 0x19, status: hypothesis, text: "#### 2-3. ExtraData 0x19 を読む箇所（物理/アニメ側）"}
  - {target: 0x41ffa0, status: hypothesis, text: "getter `0x41ffa0`:"}
  - {target: 0x19, status: hypothesis, text: "41ffa0: 6a 19                 push   0x19"}
  - {target: 0x41e210, status: hypothesis, text: "41ffa2: e8 69 e2 ff ff        call   0x41e210"}
  - {target: 0x41ffaf, status: hypothesis, text: "41ffa9: 74 04                 je     0x41ffaf"}
  - {target: 0xc, status: hypothesis, text: "41ffab: 8b 40 0c              mov    eax,DWORD PTR [eax+0xc]    ; 8B data object"}
  - {target: 0x41ffa0, status: hypothesis, text: "`0x41ffa0` の全呼び出し元は 3 箇所 [確定(命令)]:"}
  - {target: 0x4de114, status: hypothesis, text: "0x4de114（0x4de100 内）: [actor+0x3c] が非 0 のとき、引数が NULL なら getter 0x41ffa0 で"}
  - {target: 0x19, status: hypothesis, text: "ExtraData 0x19 を取得し、非 NULL なら 0x4de11d: push actor / 0x4de120: call 0x497830"}
  - {target: 0x4e078d, status: hypothesis, text: "0x4e078d（actor 更新/イベント処理 0x4e0640 付近）: 条件（global [0xb33b00]+0x44 が"}
  - {target: 0x1ffff000, status: hypothesis, text: "0x1ffff000 / 0x7ffff000、[actor+0x3c]!=0、vtable+0x198(0)==true）通過後に getter を呼び、"}
  - {target: 0x4e0796, status: hypothesis, text: "0x4e0796: push actor / 0x4e0799: call 0x497830"}
  - {target: 0x5fa6b8, status: hypothesis, text: "0x5fa6b8: getter が非 NULL ならスキップ、NULL なら vtable+0x... と 0x4212c0 を確認して"}
  - {target: 0x5e6680, status: hypothesis, text: "0x5e6680 へ落ちる判定（XRGD の有無のゲート）"}
  - {target: 0x497830, status: hypothesis, text: "- 実消費は `0x497830` → `0x497640`。`0x497830` は actor/object の node ツリーを取り、count と一致するまで 28B 要素をノードへ適用し、全件適用できたときだけ成功（1）を返す。0x497640 はノードの子配列 `[node+0xb0]` / 子数 `[node+0xb6]` を再帰的に辿り、各ノードの index と 28B 要素の `+0x00` を突き合わせる [確定(命令)]。"}
  - {target: 0x19, status: hypothesis, text: "- type 0x19 の他の参照: `0x424897` / `0x424997` は ExtraData の set/copy ヘルパ（`0x497950` / `0x497370` を呼ぶ）、ローダ `0x425c52` は生成。物理/アニメ側の読み出しは上記 getter 経由 3 箇所のみ [確定(命令)]。"}
  - {target: 0x4978a0, status: hypothesis, text: "- `0x4978a0`（`0x497950` から呼ばれる再構築）→ `0x497500` はライブのノードツリーから 8B data object と 28B blob を作り直す逆方向 writer。`0x497500` は `0x4975ed` の自己再帰と `0x49792e` / `0x4979ae` から呼ばれ、`0x4977b0` でノード数（count）を数える [確定(命令)]。"}
  - {target: 0x000997c3, status: hypothesis, text: "- ACRE 6 レコード（`0x000997c3`, `0x000997e5`, `0x000997ed`, `0x00099816`, `0x0009981a`, `0x0009984b`、すべて 476 B）は複数要素が `+0x04..+0x10` に `NaN`（`0000c07f` / `0000c0ff`）で `+0x14=1.5707963705062866 (π/2)`, `+0x18=0` のプレースホルダ。"}
  - {target: 0x000277f0, status: hypothesis, text: "- ACHR `0x000277f0`（504 B）の 1 要素（index 17）が `+0x04=2.574370509516127e+29` 等の異常値。"}
  - {target: 0x497470, status: hypothesis, text: "- `0x497470` の `size % count` 検査、`0x497830` の全件適用チェックから、28 B 固定要素の配列として読まれる [確定(命令)]。"}
  - {target: 0x0005E496, status: hypothesis, text: "- 既存テスト `app/src/main/cpp/tests/esm_layout_tests.cpp:2213-2216` は `REFR 0x0005E496` の XESP parent `0x0005E49C` / flags `0` を、`2235-2240` は `ACHR 0x0006F38D` の XRGD 504 B と `ACRE 0x00070F51` の XRGD 476 B を期待しており、本走査の実測（下記陰性対照）と一致 [確定(コード)] / [確定(データ)]。"}
  - {target: 0x0005e4dc, status: hypothesis, text: "bit0=0, upper=0           0x0005e4dc  REFR  Aichan01DartTrapFloor02aREF   0x0005e577     REFR Aichan01DartTrap02bREF    00000000     0x00000000"}
  - {target: 0x0005e496, status: hypothesis, text: "bit0=0, upper=0 (port)    0x0005e496  REFR  Aichan01StatueTrap04REF     0x0005e49c     REFR (EDID なし)               00000000     0x00000000"}
  - {target: 0x0006e62a, status: hypothesis, text: "bit0=1, upper=0           0x0006e62a  ACHR  ICPalaceGuardCryptRef       0x0004a2c0     ACHR MQ16PalaceGuard01         01000000     0x00000001"}
  - {target: 0x0009fd74, status: hypothesis, text: "bit0=1, upper=0           0x0009fd74  REFR  HackdirtMoslinsInnChest     0x000981d0     ACRE MS45HorseRef2             01000000     0x00000001"}
  - {target: 0x00037a6a, status: hypothesis, text: "bit0=0, upper!=0          0x00037a6a  ACRE  FGD01BrenusDeadREF          0x00037a69     REFR BrenusAstisJournalREF     00c54c02     0x024cc500"}
  - {target: 0x0001d5b6, status: hypothesis, text: "bit0=0, upper!=0          0x0001d5b6  ACHR  MargueriteDielRef           0x0001d5b5     ACHR StyrbjornRef              00189c00     0x009c1800"}
  - {target: 0x0006b3ef, status: hypothesis, text: "bit0=0, upper!=0          0x0006b3ef  REFR  FGTtrigger02                0x000c7633     REFR (EDID なし)               00579b00     0x009b5700"}
  - {target: 0x0003c807, status: hypothesis, text: "bit0=1, upper!=0          0x0003c807  ACHR  KathutetRef                 0x0003c38d     REFR MQ15ParadiseEntryPortal   01070000     0x00000701"}
  - {target: 0x00014d4e, status: hypothesis, text: "bit0=1, upper!=0          0x00014d4e  REFR  BlackRockDoorLightREF       0x000c575d     REFR BlackRockR03ref           01b92202     0x0222b901"}
  - {target: 0x0005e4dc, status: hypothesis, text: "- 陰性対照の要点: `0x0005e4dc`（bit0=0, parent `0x0005e577`）と `0x0006e62a`（bit0=1, parent `0x0004a2c0`）はどちらも bytes[4..7] が `00000000` / `01000000` で、上位 3 byte が 0 の通常形。bit0 だけが 0/1 で切り替わる [確定(データ)]。"}
  - {target: 0x420340, status: hypothesis, text: "- 上位 bit が立つ実例は 3,556/9,661 件に存在するが、そのすべてが bit1..7 ではなく bytes[5..7]（bit8..31）であり、exe の loader `42038b: mov cl,[esp+4]` で破棄され、0x420340 は bit0 しか見ない [確定(命令)] / [確定(データ)]。"}
  - {target: 0x000754a6, status: hypothesis, text: "17      476 B         17, 0                526 (ACHR 2 + ACRE 524)   ACHR 0x000754a6 (NAME base 0x00076467 NPC_ SE32VitharnPatriach \"Count Cirion\")"}
  - {target: 0x00070f51, status: hypothesis, text: "ACRE 0x00070f51 (NAME base 0x0001e798 CREA DeadSkeleton \"Skeleton\")"}
  - {target: 0x0006f38d, status: hypothesis, text: "18      504 B         18, 0                167 (ACHR 142 + ACRE 25)  ACHR 0x0006f38d (NAME base 0x000651a7 NPC_ DeadCaptive02 \"Dead Captive\")"}
  - {target: 0x000c880a, status: hypothesis, text: "22      616 B         22, 0                13  (ACHR 13)             ACHR 0x000c880a (NAME base 0x000c8808 NPC_ DeadScholar \"Dead Scholar\")"}
  - {target: 0x0006f38d, status: hypothesis, text: "- `0x0006f38d`（504 B）は現行テストの期待値 504 と一致、`0x00070f51`（476 B）は現行テストの期待値 476 と一致 [確定(データ)]。"}
  - {target: 0x000754a6, status: hypothesis, text: "- 476 B の先頭要素例（`0x000754a6` や `0x00070f51` の 28B 要素先頭）は `byte0` が 0..18 の index、bytes1..3 に非零パディング、+4..+0x18 に vec3 と 3 角 [確定(データ)]。"}
  - {target: 0x3f, status: hypothesis, text: "1. XESP flags のビット意味と読み手: PASS（bit0 は oppositeState として確定、bit1..7 はデータ全件 0 かつ読み手なし、bit8..31 はローダで破棄され保存先なし・読み手なし）。ExtraData 0x3f は +0xc parent FormID / +0x10 byte flags で、getter 0x420260 / 0x420340、有効化判定は `child bit11 = parent bit11 XOR flag bit0`（0x4da2d0 → 0x46aba0）。停止条件の「読めないビット」には当たらない（上位ビットは exe が意味を持たせていないことを命令・実データ両面で確認）。"}
  - {target: 0x19, status: hypothesis, text: "2. XRGD 28B 構造と渡し方: PASS。extra wrapper 0x19→8B data object（u8 count + 3B pad + ptr）→ 28B×N blob。要素は `+0x00 u8 part index`, `+0x01..0x03 unused pad`, `+0x04/+0x08/+0x0c f32 vec3`, `+0x10/+0x14/+0x18 f32 Euler angles (rad)`。0x497470 パース→0x41ffa0 getter→0x497830→0x497640 でノードへ適用（writer 0x497500 は逆方向、0x4978a0 が再構築）。476/504/616 は 17/18/22×28、全 775 件余り 0、空 0。"}
  - {target: 0x54, status: hypothesis, text: "- XRGD: **描画・配置には不要**。現行 port は raw 保持で形状成立には足りる。物理ラグドール（ノードごとの位置と回転を元データから復元する）を忠実に再現するなら、28B 要素の part index 照合と `node+0x54..0x5c` / `node+0x30` への適用（0x497830/0x497640 相当）の接続が必要。現行 Jolt は固定ヒューマノイド定義のため接続点なし。"}
  - {target: 0x3f, status: hypothesis, text: "- v931 との整合: XESP Extra 0x3f の parent FormID/+0x10 byte flags、XRGD Extra 0x19 の count/28B blob という格納値は一致。本レーンで全 ESM 走査により XESP は REFR/ACRE/ACHR 計 9,661、XRGD は ACRE 618 を追加確認し、[部分確定] だった 28B 内部フィールドを [確定(命令)] まで進めた。"}
  - {target: 0x54, status: hypothesis, text: "- XRGD の `node+0x54..0x5c` ベクトルや `node+0x30` 行列がランタイムでどの物理量（ローカルオフセット/姿勢行列）に使われるかの下流は未確認（0x497640 の格納先と 0x711580 の回転行列生成まで確認）[部分確定]。"}
  - {target: 0x497830, status: hypothesis, text: "- `0x497830` 失敗時の `0x88d070`、`node+0xc |= 0x40` の意味、`vtable+0x70` 呼び出し先の物理エンジン側処理は未追跡。"}
  - {target: 0x4dbf90, status: hypothesis, text: "- XESP `0x4dbf90` / `0x4e0e40` 等の上位呼び出し元のイベント契機は未追跡（判定式と子伝播の局所経路は確認済み）。"}
  - {target: 0x000277f0, status: hypothesis, text: "- XRGD の異常 68 要素（6 ACRE プレースホルダ + ACHR 0x000277f0 の 1 要素）がロード時にどう扱われるか（0x497640 で NaN として適用されるか）は未実行確認。"}
  - {target: 0x800, status: hypothesis, text: "- XESP 接続を実装するチケットでは、`enableParentFormID` の参照解決と `(parent.runtimeFlags >> 11) & 1 XOR (enableParentFlags & 1)` の式、子の 0x800 bit 相当の有効状態を、セル/参照 spawn と可視性に接続する。bits1..7/8..31 は無視してよい（保存もしない）。"}
  - {target: 0xc, status: hypothesis, text: "- XRGD の物理接続は、ACHR/ACRE の 8B データ（u8 count + blob）を 28B 要素配列として解釈し、part index 0..18 を骨格ノードへ照合、`+4..+0xc` を node 位置へ、`+0x10..+0x18` を回転（rad）へ渡す。NaN プレースホルダ 6 レコードの扱いを決める。"}
  - {target: 0x497640, status: hypothesis, text: "- 該当なし（不発火）。XESP bit0 は動作から確定、bit1..7 は実データ全件 0 かつ読み手なし、bits8..31 は loader が低 byte のみ保存して破棄するため exe 側に格納先・読み手が存在しないことを命令列で確認した。XRGD 28B 要素も消費関数 0x497640 と逆方向 writer 0x497500 の両方からフィールドを確定できた。"}
値表: claims.tsv#48754-48968, targets.tsv

# v943 — XESP 第 2 dword 上位ビットと XRGD 28B 要素（Lane AA）

計測日: 2026-12-16。Lane AA（read-only RE。`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし）。
正典: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`（107 MB）。
probe/出力: `/tmp/opencode/v943_probe.py`、`/tmp/opencode/v943_esm_stats.txt`、`/tmp/opencode/v943_resolve.py`、`/tmp/opencode/v943_resolve.txt`、`/tmp/opencode/v943_examples.py`、`/tmp/opencode/v943_examples2.txt`、`/tmp/opencode/v943_clean.py`、`/tmp/opencode/v943_clean.txt`、逆アセンブル抜粋 `/tmp/opencode/v943_*.txt`（すべて `/tmp/opencode/v943_*`）。
既存参照: `tmp/re/v931_achr_unread.md`（Lane U）。

## 質問

1. XESP 第 2 dword（flags）の各ビットの意味と読み手（exe 命令・参照関数 VA）。v931 は最下位 byte bit0（oppositeState）のみ確認済み。上位 bits（bit1..31）を全数実データで分布確認し、読み手の分岐を追う。ExtraData 0x3f の格納先と有効化/無効化判定の式を示す。
2. XRGD 要素の構造（28 B 単位の内部フィールド、17/18/22 要素、476/504/616 B）とラグドール構築への渡し方（`0x497470` 以降の消費関数、ExtraData 0x19 を読む物理/アニメ側）。各 28B 要素の型・オフセット・値域を実データで確認する。
3. 保持で足りるか、接続が要るかの判定（XESP は配置可否に効くので消費先接続が必要か、XRGD は物理側接続が必要か、現行 port に接続点があるか）。v931 の ExtraData 格納値（parent FormID/flags）との整合。
4. ESM 実データの代表例（XESP 上位 bit が立つ例、XRGD の典型 17/18/22 要素）を FormID 付きで示す。

## 事実

### 0. 正典確認と全数走査 [確定(命令)] / [確定(データ)]

```text
$ md5sum /mnt/d/re/Oblivion.exe /mnt/d/re/Oblivion.esm
cdd2f0c5eff198d4f26b7b5b54ce4930  /mnt/d/re/Oblivion.exe
1d276c84cbefb66cb420150801f49f3d  /mnt/d/re/Oblivion.esm
```

```text
$ python3 /tmp/opencode/v943_probe.py
ESM size 277504985 records 1167016 compressed 41789 parse_errors 0 []
XESP occurrences 9661 by type {'REFR': 9157, 'ACRE': 146, 'ACHR': 358}
XRGD occurrences 775 by type {'ACRE': 618, 'ACHR': 157}
```

- v931 は ACHR のみ（XESP 358 / XRGD 157）だった。全レコード走査では XESP は REFR 9,157 / ACRE 146 / ACHR 358 の計 9,661、XRGD は ACRE 618 / ACHR 157 の計 775 [確定(データ)]。
- 全 1,167,016 レコード（zlib 圧縮 41,789 件）を走査、subrecord パースエラー 0。全 XRGD 775 件が 28 B の整数倍（後述）。

### 1. XESP 第 2 dword のビット分布・読み手・格納先 [確定(命令)]（データ実測は [確定(データ)]）

#### 1-1. ローダと格納先（ExtraData 0x3f）

ローダ 0x425fc8→0x4260c6（v931 の原文を再確認）:

```text
  425fc8:	3d 58 45 53 50       	cmp    eax,0x50534558              ; XESP
  425fcd:	0f 84 f3 00 00 00    	je     0x4260c6
  4260c6:	33 c0                	xor    eax,eax
  4260c8:	89 44 24 14          	mov    DWORD PTR [esp+0x14],eax    ; dword0 = 0
  4260cc:	89 44 24 18          	mov    DWORD PTR [esp+0x18],eax    ; dword1 = 0
  4260d0:	6a 08                	push   0x8
  4260d2:	8d 44 24 18          	lea    eax,[esp+0x18]
  4260d6:	50                   	push   eax
  4260d7:	8b cf                	mov    ecx,edi
  4260d9:	e8 42 ab 02 00       	call   0x450c20                    ; 8B を buf へ
  4260de:	8b 4c 24 14          	mov    ecx,DWORD PTR [esp+0x14]    ; dword0 = parent FormID
  4260e2:	51                   	push   ecx
  4260e3:	8b cb                	mov    ecx,ebx
  4260e5:	e8 96 a1 ff ff       	call   0x420280
  4260ea:	8b 54 24 18          	mov    edx,DWORD PTR [esp+0x18]    ; dword1
  4260ee:	52                   	push   edx
  4260ef:	8b cb                	mov    ecx,ebx
  4260f1:	e8 8a a2 ff ff       	call   0x420380
```

```text
  420380:	6a 3f                	push   0x3f
  420382:	e8 89 de ff ff       	call   0x41e210                    ; ExtraData type 0x3f を取得
  420387:	85 c0                	test   eax,eax
  420389:	74 07                	je     0x420392
  42038b:	8a 4c 24 04          	mov    cl,BYTE PTR [esp+0x4]       ; dword1 の最下位 byte のみ
  42038f:	88 48 10             	mov    BYTE PTR [eax+0x10],cl
  420392:	c2 04 00             	ret    0x4
```

```text
  420280:	... 4202ce: 6a 14        push   0x14                        ; ExtraData オブジェクト 0x14 B
  4202d0:	e8 2b 1c fe ff       	call   0x401f00
  4202e8:	8b c8                	mov    ecx,eax
  4202ea:	e8 f1 a2 00 00       	call   0x42a5e0
  4202fe:	89 78 0c             	mov    DWORD PTR [eax+0xc],edi     ; +0xc = parent FormID

  42a5e0:	8b c1                	mov    eax,ecx
  42a5e2:	33 c9                	xor    ecx,ecx
  42a5e4:	c6 40 04 3f          	mov    BYTE PTR [eax+0x4],0x3f
  42a5e8:	89 48 08             	mov    DWORD PTR [eax+0x8],ecx
  42a5ef:	c7 00 8c 59 a3 00    	mov    DWORD PTR [eax],0xa3598c
  42a5f1:	89 48 0c             	mov    DWORD PTR [eax+0xc],ecx
  42a5f4:	88 48 10             	mov    BYTE PTR [eax+0x10],cl
  42a5f6:	c3                   	ret
```

ExtraData 0x3f のレイアウト [確定(命令)]:

```text
+0x00  vtable ptr (0xa3598c)
+0x04  u8 type = 0x3f（+0x05..+0x07 は未定義）
+0x08  dword（ctor で 0 初期化）
+0x0c  u32 parent FormID（0x420280 が [eax+0xc] に格納 / 0x420260 が [eax+0xc] を返す）
+0x10  u8 flags（XESP dword1 の最下位 byte のみ。+0x11..+0x13 は ctor が書かない未初期化）
```

- `0x420280` は parent FormID が 0 のとき `4202ac: je 0x42031a`→`42031a: call 0x41e160` で ExtraData を削除する経路を持つ。実データの parent FormID==0 は 0 件（後述）[確定(命令)]。
- 0x420380 に渡されるのは `4260ea: mov edx,[esp+0x18]`（dword1 全体）だが、0x420380 は `42038b: mov cl,[esp+0x4]` で **最下位 byte だけ** を読む。したがって dword1 の bytes[5..7]（bits 8..31）は ExtraData 0x3f に保存すらされない [確定(命令)]。

#### 1-2. 読み手（全ビットの分岐を追跡）

flags byte の getter は 0x420340 のみ:

```text
  420340:	6a 3f                	push   0x3f
  420342:	e8 c9 de ff ff       	call   0x41e210
  420347:	85 c0                	test   eax,eax
  420349:	74 06                	je     0x420351
  42034b:	8a 40 10             	mov    al,BYTE PTR [eax+0x10]
  42034e:	24 01                	and    al,0x1                      ; bit0 のみ
  420350:	c3                   	ret
  420351:	32 c0                	xor    al,al
  420353:	c3                   	ret
```

- setter 0x420360 は bit0 のみを操作する: `420372: or BYTE PTR [eax+0x10],0x1` / `420379: and BYTE PTR [eax+0x10],0xfe`。setter 0x420380 は byte 全体を書くが、呼び出し元は loader `4260f1` と複製経路 `428773` の 2 箇所のみ [確定(命令)]。
- 複製経路 `42876c: movzx eax,BYTE PTR [esi+0x10]; push eax; call 0x420380` も byte をそのまま運ぶだけで、ビット検査はしない [確定(命令)]。
- XESP の vtable 0xa3598c 側の比較メソッド `0x429620` は `+0xc`（parent FormID）と `BYTE PTR [eax+0x10]` を `cmp dl,BYTE PTR [esi+0x10]` で不透明 byte として等値比較するのみ（ビット別の意味は見ない）[確定(命令)]。
- flags getter 0x420340 の全呼び出し元（7 箇所）: `0x4da2e8`, `0x4dbfbb`, `0x4ddad0`, `0x4def89`, `0x4dfb0c`, `0x4e0209`, `0x4e4800`。全箇所が戻り値 `al` を `test al,al` / 真偽値として扱い、bit0 以外のマスクは存在しない [確定(命令)]。
- `0x41e210` へ type `push 0x3f` する箇所の全数列挙: `0x420262`（parent getter）, `0x4202aa`（parent setter）, `0x420342`（flags getter）, `0x420362`（bit0 setter）, `0x420382`（byte setter）, `0x4da0ea`（debug/log 用の存在確認で `0x9832e6` に渡すだけ）。XESP flags byte を読むビット分岐は `0x42034e: and al,0x1` 以外に存在しない [確定(命令)]。

#### 1-3. 有効化/無効化判定の式

`0x4da2d0`（XESP を逆向きに辿って親の有効状態を反映する経路）:

```text
  4da2db:	e8 80 5f f4 ff       	call   0x420260                    ; eax = parent FormID
  4da2e0:	8b f8                	mov    edi,eax
  4da2e2:	85 ff                	test   edi,edi
  4da2e4:	74 2f                	je     0x4da315                    ; 親なしなら何もしない
  4da2e6:	8b cd                	mov    ecx,ebp
  4da2e8:	e8 53 60 f4 ff       	call   0x420340                    ; al = oppositeState bit0
  4da2ed:	84 c0                	test   al,al
  4da2ef:	74 10                	je     0x4da301                    ; opposite=0
  4da2f1:	8b 47 08             	mov    eax,DWORD PTR [edi+0x8]     ; parent の flags dword
  4da2f4:	c1 e8 0b             	shr    eax,0xb                     ; bit11 (0x800) を bit0 へ
  4da2f7:	f6 d0                	not    al
  4da2f9:	25 01 ff ff ff       	and    eax,0xffffff01
  4da2fe:	50                   	push   eax
  4da2ff:	eb 0d                	jmp    0x4da30e
  4da301:	8b 4f 08             	mov    ecx,DWORD PTR [edi+0x8]
  4da304:	c1 e9 0b             	shr    ecx,0xb
  4da307:	81 e1 01 ff ff ff    	and    ecx,0xffffff01
  4da30d:	51                   	push   ecx
  4da30e:	8b ce                	mov    ecx,esi
  4da310:	e8 8b 08 f9 ff       	call   0x46aba0
```

```text
  46aba0:	80 7c 24 04 00       	cmp    BYTE PTR [esp+0x4],0x0
  46aba5:	74 09                	je     0x46abb0
  46aba7:	81 49 08 00 08 00 00 	or     DWORD PTR [ecx+0x8],0x800
  46abae:	eb 07                	jmp    0x46abb7
  46abb0:	81 61 08 ff f7 ff ff 	and    DWORD PTR [ecx+0x8],0xfffff7ff
  46abb7:	8b 01                	mov    eax,DWORD PTR [ecx]
  46abb9:	8b 50 40             	mov    edx,DWORD PTR [eax+0x40]
  46abbc:	c7 44 24 04 01 00 00 40 mov    DWORD PTR [esp+0x4],0x40000001
  46abc4:	ff e2                	jmp    edx
```

- 判定式は **子の有効 bit = 親 REFR/ACHR/ACRE の runtime flags bit11 (0x800) XOR XESP flags byte bit0 (oppositeState)**。親が存在しない場合は更新しない。0x46aba0 は `[child+8]` の bit 0x800 を設定/解除し、`vtable+0x40` を引数 `0x40000001` で呼ぶ [確定(命令)]。
- 子へ反映する他の呼び出し元（0x4dbf90 の子再帰、0x4ddad0/0x4e4800 の type 0x40 子リスト走査、0x4dfb0c/0x4e0209 の状態更新、0x4def89 の複製）も同じ `oppositeState=bit0` の反転/コピーのみを使う [確定(命令)]。

#### 1-4. 全 ESM の XESP 分布 [確定(データ)]

```text
payload len dist {8: 9661}
byte4 (flags byte) values: {'0x0': 8036, '0x1': 1625}
byte4 & 0xfe nonzero count: 0          # bit1..7 は全 9661 件で 0
bit counts over all XESP dword1 (bit0..31):
  bit0=1625, bit1..7=0, bit8..29=各 5〜1791 件で非零, bit30=0, bit31=0
dword1 が bit1..31 のどれかを立てる件数: 3556（すべて bit8..31 = bytes[5..7]）
dword1 == 0x00000000: 5116 / dword1 == 0x00000001: 989
```

カテゴリ別内訳 [確定(データ)]:

```text
bit0=0 & upper=0 : 5116  (REFR 4758 / ACRE 96  / ACHR 262)
bit0=1 & upper=0 :  989  (REFR  940 / ACRE 29  / ACHR 20 )
bit0=0 & upper!=0: 2920  (REFR 2833 / ACRE 19  / ACHR 68 )
bit0=1 & upper!=0:  636  (REFR  626 / ACRE 2   / ACHR 8  )
合計 9661
```

- 全 9,661 件の parent FormID は解決可能で、親型は `REFR 9,180 / ACHR 314 / ACRE 167`、parent FormID==0 は 0 件 [確定(データ)]。
- bits 1..7 は全件 0 かつ読み手なし。bits 8..31（bytes[5..7]）は 3,556 件で非零だが、loader が低 byte のみ保存するため ExtraData 0x3f に格納先が存在せず、exe の読み手も 0 [確定(命令)]。bytes[5..7] の由来（パディング残骸と見られる）は [推測]（未確認）。

### 2. XRGD の 28 B 要素構造・消費経路 [確定(命令)]（値域は [確定(データ)]、一部意味は [部分確定]）

#### 2-1. ローダと格納先（ExtraData 0x19 + 8 B data object）

```text
  425c4e:	6a 19                	push   0x19                        ; ExtraData type 0x19
  425c52:	e8 b9 85 ff ff       	call   0x41e210
  425c59:	85 f6                	test   esi,esi
  425c5d:	6a 10                	push   0x10                        ; 外側 ExtraData 0x10 B
  425c79:	e8 82 46 00 00       	call   0x42a300                    ; [eax+4]=0x19, [eax+0xc]=0
  425c84:	6a 08                	push   0x8                         ; 内側 data object 8 B
  425ca8:	e8 63 15 07 00       	call   0x497210                    ; byte[0]=0, dword[4]=0
  425cbc:	89 46 0c             	mov    DWORD PTR [esi+0xc],eax     ; 外側+0xc = 8B data obj
  425cbf:	e8 dc 83 ff ff       	call   0x41e0a0                    ; list へ追加
  425cc4:	8b 4e 0c             	mov    ecx,DWORD PTR [esi+0xc]
  425cc7:	57                   	push   edi
  425cc8:	e8 a3 17 07 00       	call   0x497470                    ; parse
  425ccd:	84 c0                	test   al,al
  425ccf:	0f 85 7c 05 00 00    	jne    0x426251
  425cd5:	68 cc 51 a3 00       	push   0xa351cc                    ; "Failed to load RagDoll Data."
```

```text
  42a300:	mov    eax,ecx
  42a304:	mov    BYTE PTR [eax+0x4],0x19
  42a30b:	mov    DWORD PTR [eax],0xa35950
  42a311:	mov    DWORD PTR [eax+0xc],0

  497210:	mov    eax,ecx
  497212:	mov    BYTE PTR [eax],0x0        ; count = 0
  497215:	mov    DWORD PTR [eax+0x4],0     ; ptr = NULL
```

```text
  497470:	... 49747d: call 0x4510b0               ; タグ XRGD 確認
  497482:	cmp eax,0x44475258                    ; XRGD
  49748a:	mov esi,[ebp+0x254]                 ; payload 長
  497490:	mov eax,0x24924925
  497495:	mul esi
  497497:	mov eax,esi
  497499:	sub eax,edx
  49749b:	shr eax,1
  49749d:	add eax,edx
  49749f:	shr eax,0x4                          ; eax = size / 28
  4974a2:	movzx ecx,al                         ; count = quot
  4974a5:	mov BYTE PTR [edi],al                ; dataobj[0] = count (u8)
  4974a9:	mov eax,esi
  4974ab:	div ecx                              ; size % count を検査
  4974ad:	test edx,edx
  4974af:	jne 0x4974e1                         ; 不一致 → count=0 で失敗
  4974b5:	mov ecx,0x1c
  4974ba:	mul ecx                              ; count * 28
  4974c3:	push eax
  4974c4:	call 0x401f00                          ; blob 確保
  4974cc:	push esi
  4974cd:	push eax
  4974ce:	mov ecx,ebp
  4974d0:	mov DWORD PTR [edi+0x4],eax         ; dataobj+4 = blob ptr
  4974d3:	call 0x450c20                          ; payload 全長を読込
  4974db:	mov al,0x1
  4974e1:	mov BYTE PTR [edi],0x0              ; 失敗時 count=0
```

ExtraData 0x19 の格納先 [確定(命令)]:

```text
外側 ExtraData (0x10 B, ctor 0x42a300): +0x04 u8 type=0x19, +0x0c ptr → 8B data object
内側 8B data object (ctor 0x497210): +0x00 u8 count, +0x01..+0x03 (パディング), +0x04 ptr → blob (count × 28 B)
```

- count = payload 長 / 28（u8 に丸める）。`size % count` が 0 でなければ失敗。実データは全 775 件が 28 の倍数かつ count 合致。size 0 なら quotient=0 → `div ecx` で 0 除算になる経路だが、ESM に空 XRGD / 28 B 未満は 0 件 [確定(命令)]。

#### 2-2. 28 B 要素のフィールド（消費関数 0x497640 と逆方向 writer 0x497500 の両方から確認）

消費側 `0x497830`（ecx = 8B data object、引数 = actor/object）:

```text
  49784e:	cmp BYTE PTR [edi],0x0                ; count==0 なら何もしない
  497853:	mov eax,DWORD PTR [ecx]               ; actor vtable
  497855:	mov edx,DWORD PTR [eax+0x8]
  497858:	call edx                              ; root node?
  49785b:	mov esi,eax
  49785d:	lea eax,[esp+0xc]                     ; cursor 変数 (0)
  497861:	push eax
  497862:	push esi
  497863:	mov ecx,edi                           ; ecx = 8B data object
  497865:	call 0x497640                         ; 28B 要素をノードへ適用
  49786c:	test bl,bl
  497870:	push 0x0 / push 0x1 / push 0x1 / push esi
  497877:	call 0x88d070                          ; 失敗時通知
  497880:	movzx ecx,BYTE PTR [edi]               ; count
  497883:	cmp DWORD PTR [esp+0x8],ecx           ; cursor == count ?
```

消費側 `0x497640` の要素フィールド読み取り:

```text
  4976a5:	mov eax,DWORD PTR [edi+0x4]            ; blob ptr (edi = 8B data object)
  4976a8:	shr ecx,0x8
  4976ab:	lea eax,[eax+edx*4]                    ; edx = 7 * index → 28 * index
  4976ae:	and ecx,0x1f                            ; node から得た part/node index (0..31)
  4976b1:	cmp BYTE PTR [eax],cl                   ; 要素 +0x00 と比較
  4976b3:	je  0x4976c1
  4976c1:	mov ecx,DWORD PTR [eax+0x4]
  4976c4:	mov DWORD PTR [ebx+0x54],ecx           ; +0x04 → node+0x54
  4976c7:	mov edx,DWORD PTR [eax+0x8]
  4976ca:	add eax,0x4
  4976cd:	mov DWORD PTR [ebx+0x58],edx           ; +0x08 → node+0x58
  4976d0:	mov eax,DWORD PTR [eax+0x8]
  4976d3:	mov DWORD PTR [ebx+0x5c],eax           ; +0x0c → node+0x5c
  4976e4:	fld DWORD PTR [edx+ecx*4+0x18]         ; +0x18 (arg2)
  4976e8:	lea eax,[edx+ecx*4]
  4976e9:	... push arg2, arg1=+0x14, arg0=+0x10
  4976f2:	lea ecx,[esp+0x24]
  497703:	call 0x711580                          ; 3 角 (rad) → 3x3 行列 (9 dword)
  497708:	lea edi,[ebx+0x30]
  49770b:	mov ecx,0x9
  497714:	rep movs DWORD PTR es:[edi],DWORD PTR ds:[esi]  ; node+0x30..+0x53 へ 36 B
  497716:	... or WORD PTR [ebp+0xc],0x40        ; node+0xc |= 0x40
  497727:	call [vtable+0x70] (push 0, push 1)
  49772d:	mov eax,[esp+0x44] ; add DWORD PTR [eax],1  ; cursor++
```

逆方向 writer `0x497500`（実行中ノードツリー → 28B blob を再構築）。呼び出し元は `0x4975ed`（自己再帰）、`0x49792e`（`0x4978a0` 内）、`0x4979ae`（`0x497950` 内）。`0x4978a0` は `0x497950` 経由で ExtraData 0x19 の set/rebuild ヘルパ `0x424870` から呼ばれる（`0x424970` は `0x497370` で blob を直接コピーする別経路）:

```text
  497552:	lea ecx,[eax*8+0x0]
  497559:	and dl,0x1f                              ; node の part index (>>8 & 0x1f)
  49755e:	mov eax,DWORD PTR [edi+0x4]
  497561:	mov BYTE PTR [eax+ecx*4],dl             ; 要素 +0x00 へ byte のみ書く
  497576:	mov ecx,DWORD PTR [ebp+0x54]
  497579:	mov DWORD PTR [eax],ecx                 ; node+0x54 → 要素 +0x04
  49757b:	mov edx,DWORD PTR [ebp+0x58]
  49757e:	mov DWORD PTR [eax+0x4],edx             ; node+0x58 → 要素 +0x08
  497581:	mov ecx,DWORD PTR [ebp+0x5c]
  497584:	mov DWORD PTR [eax+0x8],ecx             ; node+0x5c → 要素 +0x0c
  497595:	... lea ecx,[eax+0x18], lea edx,[eax+0x14], add eax,0x10
  4975a4:	lea ecx,[ebp+0x30]                       ; node+0x30 の 3x3 行列
  4975a7:	call 0x711300                             ; 行列 → 3 角 (rad) を +0x10/+0x14/+0x18 へ
```

28 B 要素の型・オフセット [確定(命令)]（値域は [確定(データ)]）:

```text
offset  size  type               consumer/writer での扱い                             実データ値域（異常 68 要素を除く 13,509 要素）
+0x00    1    u8                 part/node index。0x497640 が [index] と cmp、writer も書く  0..18（内訳は下記）
+0x01    3    padding/unused     0x497640 は読まず、0x497500 も書かない。ESM 8015/13577 が非零
+0x04    4    f32 (vec3.x)       → node+0x54（writer は node+0x54 → +0x04）               min -16184.807617 / max 12181.582031 / zero 687
+0x08    4    f32 (vec3.y)       → node+0x58（writer は node+0x58 → +0x08）               min -15426.019531 / max 16223.791992 / zero 754
+0x0c    4    f32 (vec3.z)       → node+0x5c（writer は node+0x5c → +0x0c）               min  -4515.416992 / max  1356.604736 / zero 764
+0x10    4    f32 (euler.x rad)  → 0x711580 で fsincos→行列。writer は 0x711300 で逆変換   min -3.141098 / max 3.140589 / zero 10
+0x14    4    f32 (euler.y rad)  同上                                                     min -1.569105 / max 1.562840 / zero 11
+0x18    4    f32 (euler.z rad)  同上                                                     min -3.141417 / max 3.140612 / zero 0
```

- `+0x10..+0x1b` が 3 個の角度（ラジアン）である根拠: 0x711580 が 3 引数に `fsincos` を 3 回適用し、回転行列を積算して 9 dword（3x3）を返す。実データ範囲も X が ±π、Y が ±π/2、Z が ±π に収まる [確定(命令)] / [確定(データ)]。
- `+0x04..+0x0f` の 3 float は node+0x54/+0x58/+0x5c と 1 対 1 に往復する 3D ベクトル。物理的なラベル（位置/オフセット）は [部分確定]、型が 3×f32 であることは [確定(命令)]。
- `+0x00` の part/index は 0x497640 で `(nodeの何か >>8) & 0x1f` と一致比較され、0..31 に収まる 5 bit index。実データは 0..18 のみ出現（0:186, 1:744, 2:1567, 17:323, 18:157、その他 3..16 が各 730〜764）[確定(データ)]。
- `+0x01..+0x03` は消費側が一切読まず、writer も byte0 と 6 float だけを書く。ESM では 13,577 要素中 8,015 要素が非零で、値は一貫した構造を持たない（float の上位 3 B 断片やポインタ断片に見えるが由来未確認）。未使用パディング [確定(命令)]、由来は [推測]。

#### 2-3. ExtraData 0x19 を読む箇所（物理/アニメ側）

getter `0x41ffa0`:

```text
  41ffa0:	6a 19                	push   0x19
  41ffa2:	e8 69 e2 ff ff       	call   0x41e210
  41ffa7:	85 c0                	test   eax,eax
  41ffa9:	74 04                	je     0x41ffaf
  41ffab:	8b 40 0c             	mov    eax,DWORD PTR [eax+0xc]    ; 8B data object
  41ffae:	c3                   	ret
  41ffaf:	33 c0                	xor    eax,eax
  41ffb1:	c3                   	ret
```

`0x41ffa0` の全呼び出し元は 3 箇所 [確定(命令)]:

```text
0x4de114（0x4de100 内）: [actor+0x3c] が非 0 のとき、引数が NULL なら getter 0x41ffa0 で
   ExtraData 0x19 を取得し、非 NULL なら 0x4de11d: push actor / 0x4de120: call 0x497830
0x4e078d（actor 更新/イベント処理 0x4e0640 付近）: 条件（global [0xb33b00]+0x44 が
   0x1ffff000 / 0x7ffff000、[actor+0x3c]!=0、vtable+0x198(0)==true）通過後に getter を呼び、
   0x4e0796: push actor / 0x4e0799: call 0x497830
0x5fa6b8: getter が非 NULL ならスキップ、NULL なら vtable+0x... と 0x4212c0 を確認して
   0x5e6680 へ落ちる判定（XRGD の有無のゲート）
```

- 実消費は `0x497830` → `0x497640`。`0x497830` は actor/object の node ツリーを取り、count と一致するまで 28B 要素をノードへ適用し、全件適用できたときだけ成功（1）を返す。0x497640 はノードの子配列 `[node+0xb0]` / 子数 `[node+0xb6]` を再帰的に辿り、各ノードの index と 28B 要素の `+0x00` を突き合わせる [確定(命令)]。
- type 0x19 の他の参照: `0x424897` / `0x424997` は ExtraData の set/copy ヘルパ（`0x497950` / `0x497370` を呼ぶ）、ローダ `0x425c52` は生成。物理/アニメ側の読み出しは上記 getter 経由 3 箇所のみ [確定(命令)]。
- `0x4978a0`（`0x497950` から呼ばれる再構築）→ `0x497500` はライブのノードツリーから 8B data object と 28B blob を作り直す逆方向 writer。`0x497500` は `0x4975ed` の自己再帰と `0x49792e` / `0x4979ae` から呼ばれ、`0x4977b0` でノード数（count）を数える [確定(命令)]。

#### 2-4. 全 ESM の XRGD 分布 [確定(データ)]

```text
XRGD payload len dist {224:11, 448:2, 476:526, 504:167, 532:1, 560:19,
                       588:25, 616:13, 700:2, 728:4, 756:3, 812:1, 980:1}
len % 28 dist {0: 775}        # 全 775 件で端数 0
empty XRGD (len 0) count 0
total elements 13577, max count/rec 35
counts:
  ACHR: 476(17)=2, 504(18)=142, 616(22)=13  計157
  ACRE: 224(8)=11, 448(16)=2, 476(17)=524, 504(18)=25, 532(19)=1, 560(20)=19,
        588(21)=25, 700(25)=2, 728(26)=4, 756(27)=3, 812(29)=1, 980(35)=1  計618
missing XRGD: ACHR 2190-157=2033, ACRE 1473-618=855, REFR 0/1025617
```

境界の実測 [確定(データ)]（python で検算）:

```text
476 = 28*17 -> True, divmod(476,28) = (17, 0)
504 = 28*18 -> True, divmod(504,28) = (18, 0)
616 = 28*22 -> True, divmod(616,28) = (22, 0)
全 775 件で len % 28 == 0、余りは 0 のみ
```

- 異常値: 13,577 要素中 68 要素（7 レコード）が NaN/Inf/|値|>1e5。
  - ACRE 6 レコード（`0x000997c3`, `0x000997e5`, `0x000997ed`, `0x00099816`, `0x0009981a`, `0x0009984b`、すべて 476 B）は複数要素が `+0x04..+0x10` に `NaN`（`0000c07f` / `0000c0ff`）で `+0x14=1.5707963705062866 (π/2)`, `+0x18=0` のプレースホルダ。
  - ACHR `0x000277f0`（504 B）の 1 要素（index 17）が `+0x04=2.574370509516127e+29` 等の異常値。
- `0x497470` の `size % count` 検査、`0x497830` の全件適用チェックから、28 B 固定要素の配列として読まれる [確定(命令)]。

### 4. 現行 port の保持状況と v931 との整合 [確定(命令)] / [確定(データ)]

- `app/src/main/cpp/assets/esm_reader.cpp:1168-1173` が XESP を読み、`enableParentFormID = readU32(sub.data.data())`、`enableParentFlags = sub.data[4]` として `ReferenceData::Extra`（`app/src/main/cpp/assets/esm_reader.h:1287-1290`）に保持する。読み出し側の runtime 利用は grep 上 0 件（`enableParentFormID|enableParentFlags|hasEnableParent` は decode とテストのみ）[確定(コード)]。
- `esm_reader.cpp:1210-1213` が XRGD を `if (... && !sub.data.empty())` で `hasRagdoll=true; ragdollData=sub.data`（`esm_reader.h:1314-1316`）として生バイト保持。利用者は decode とテストのみ [確定(コード)]。
- 既存テスト `app/src/main/cpp/tests/esm_layout_tests.cpp:2213-2216` は `REFR 0x0005E496` の XESP parent `0x0005E49C` / flags `0` を、`2235-2240` は `ACHR 0x0006F38D` の XRGD 504 B と `ACRE 0x00070F51` の XRGD 476 B を期待しており、本走査の実測（下記陰性対照）と一致 [確定(コード)] / [確定(データ)]。
- 現行 Jolt 物理の `app/src/main/cpp/physics/ragdoll_system.h:54-128` は `RagdollDefinition::createOblivionHumanoid()` の固定ヒューマノイド骨格定義で、XRGD を読まない。XRGD から骨格/姿勢を組む接続点は現行 port に存在しない [確定(コード)]。
- 現行 port の有効化/無効化（XESP）を消費する箇所も grep 上 0 件 [確定(コード)]。

## 陰性対照

### XESP: bit0=0 と bit0=1 の対比、上位 bit が 0 の通常例、上位 bit が立つ例 [確定(データ)]

```text
区分                      FormID       型    EDID                           parent FormID  parent (型, EDID)              bytes[4..7]  dword1
bit0=0, upper=0           0x0005e4dc  REFR  Aichan01DartTrapFloor02aREF   0x0005e577     REFR Aichan01DartTrap02bREF    00000000     0x00000000
bit0=0, upper=0 (port)    0x0005e496  REFR  Aichan01StatueTrap04REF     0x0005e49c     REFR (EDID なし)               00000000     0x00000000
bit0=1, upper=0           0x0006e62a  ACHR  ICPalaceGuardCryptRef       0x0004a2c0     ACHR MQ16PalaceGuard01         01000000     0x00000001
bit0=1, upper=0           0x0009fd74  REFR  HackdirtMoslinsInnChest     0x000981d0     ACRE MS45HorseRef2             01000000     0x00000001
bit0=0, upper!=0          0x00037a6a  ACRE  FGD01BrenusDeadREF          0x00037a69     REFR BrenusAstisJournalREF     00c54c02     0x024cc500
bit0=0, upper!=0          0x0001d5b6  ACHR  MargueriteDielRef           0x0001d5b5     ACHR StyrbjornRef              00189c00     0x009c1800
bit0=0, upper!=0          0x0006b3ef  REFR  FGTtrigger02                0x000c7633     REFR (EDID なし)               00579b00     0x009b5700
bit0=1, upper!=0          0x0003c807  ACHR  KathutetRef                 0x0003c38d     REFR MQ15ParadiseEntryPortal   01070000     0x00000701
bit0=1, upper!=0          0x00014d4e  REFR  BlackRockDoorLightREF       0x000c575d     REFR BlackRockR03ref           01b92202     0x0222b901
```

- 陰性対照の要点: `0x0005e4dc`（bit0=0, parent `0x0005e577`）と `0x0006e62a`（bit0=1, parent `0x0004a2c0`）はどちらも bytes[4..7] が `00000000` / `01000000` で、上位 3 byte が 0 の通常形。bit0 だけが 0/1 で切り替わる [確定(データ)]。
- 上位 bit が立つ実例は 3,556/9,661 件に存在するが、そのすべてが bit1..7 ではなく bytes[5..7]（bit8..31）であり、exe の loader `42038b: mov cl,[esp+4]` で破棄され、0x420340 は bit0 しか見ない [確定(命令)] / [確定(データ)]。

### XRGD: 28 B 境界の実測と代表例 [確定(データ)]

```text
要素数  ペイロード長  実測 (len/28, 余り)  件数                     代表 FormID (型, EDID/NAME → base 型 EDID FULL)
17      476 B         17, 0                526 (ACHR 2 + ACRE 524)   ACHR 0x000754a6 (NAME base 0x00076467 NPC_ SE32VitharnPatriach "Count Cirion")
                                                                       ACRE 0x00070f51 (NAME base 0x0001e798 CREA DeadSkeleton "Skeleton")
18      504 B         18, 0                167 (ACHR 142 + ACRE 25)  ACHR 0x0006f38d (NAME base 0x000651a7 NPC_ DeadCaptive02 "Dead Captive")
22      616 B         22, 0                13  (ACHR 13)             ACHR 0x000c880a (NAME base 0x000c8808 NPC_ DeadScholar "Dead Scholar")
```

- `0x0006f38d`（504 B）は現行テストの期待値 504 と一致、`0x00070f51`（476 B）は現行テストの期待値 476 と一致 [確定(データ)]。
- 空 XRGD は 0 件。欠落は ACHR 2,033 件 / ACRE 855 件 / REFR 1,025,617 件（XRGD は ACHR/ACRE にのみ出現）[確定(データ)]。
- 476 B の先頭要素例（`0x000754a6` や `0x00070f51` の 28B 要素先頭）は `byte0` が 0..18 の index、bytes1..3 に非零パディング、+4..+0x18 に vec3 と 3 角 [確定(データ)]。

## 判定

1. XESP flags のビット意味と読み手: PASS（bit0 は oppositeState として確定、bit1..7 はデータ全件 0 かつ読み手なし、bit8..31 はローダで破棄され保存先なし・読み手なし）。ExtraData 0x3f は +0xc parent FormID / +0x10 byte flags で、getter 0x420260 / 0x420340、有効化判定は `child bit11 = parent bit11 XOR flag bit0`（0x4da2d0 → 0x46aba0）。停止条件の「読めないビット」には当たらない（上位ビットは exe が意味を持たせていないことを命令・実データ両面で確認）。
2. XRGD 28B 構造と渡し方: PASS。extra wrapper 0x19→8B data object（u8 count + 3B pad + ptr）→ 28B×N blob。要素は `+0x00 u8 part index`, `+0x01..0x03 unused pad`, `+0x04/+0x08/+0x0c f32 vec3`, `+0x10/+0x14/+0x18 f32 Euler angles (rad)`。0x497470 パース→0x41ffa0 getter→0x497830→0x497640 でノードへ適用（writer 0x497500 は逆方向、0x4978a0 が再構築）。476/504/616 は 17/18/22×28、全 775 件余り 0、空 0。
3. 保持で足りるか / 接続要否:
   - XESP: 現行被覆の形状配置（DATA の座標・回転）には不要だが、**有効化・無効化による配置可否/表示制御を再現するには消費先接続が必要**。現行 port は parent FormID と flags byte を保持ているが、親解決・bit11 XOR bit0 の適用先がない。少なくとも `enableParentFormID` と `enableParentFlags & 1` を spawn/visibility/enable state へ接続する必要がある。
   - XRGD: **描画・配置には不要**。現行 port は raw 保持で形状成立には足りる。物理ラグドール（ノードごとの位置と回転を元データから復元する）を忠実に再現するなら、28B 要素の part index 照合と `node+0x54..0x5c` / `node+0x30` への適用（0x497830/0x497640 相当）の接続が必要。現行 Jolt は固定ヒューマノイド定義のため接続点なし。
   - v931 との整合: XESP Extra 0x3f の parent FormID/+0x10 byte flags、XRGD Extra 0x19 の count/28B blob という格納値は一致。本レーンで全 ESM 走査により XESP は REFR/ACRE/ACHR 計 9,661、XRGD は ACRE 618 を追加確認し、[部分確定] だった 28B 内部フィールドを [確定(命令)] まで進めた。
4. 代表例: PASS（上記の FormID・EDID 付きで XESP bit0/上位 bit 例、XRGD 17/18/22 要素例を提示）。

## 未確認

- Windows 実機での動的確認・実機デバッグは未実施（read-only 制約）。静的解析（objdump + ESM 全数走査）のみ。
- XESP bytes[5..7] および XRGD bytes[1..3] の非零値の生成元（Construction Set 側の未初期化パディング由来か）は未確認 [推測]。exe がこれらを読まないことのみ [確定(命令)]。
- XRGD の `node+0x54..0x5c` ベクトルや `node+0x30` 行列がランタイムでどの物理量（ローカルオフセット/姿勢行列）に使われるかの下流は未確認（0x497640 の格納先と 0x711580 の回転行列生成まで確認）[部分確定]。
- `0x497830` 失敗時の `0x88d070`、`node+0xc |= 0x40` の意味、`vtable+0x70` 呼び出し先の物理エンジン側処理は未追跡。
- XESP `0x4dbf90` / `0x4e0e40` 等の上位呼び出し元のイベント契機は未追跡（判定式と子伝播の局所経路は確認済み）。
- XRGD の異常 68 要素（6 ACRE プレースホルダ + ACHR 0x000277f0 の 1 要素）がロード時にどう扱われるか（0x497640 で NaN として適用されるか）は未実行確認。

## 次

- XESP 接続を実装するチケットでは、`enableParentFormID` の参照解決と `(parent.runtimeFlags >> 11) & 1 XOR (enableParentFlags & 1)` の式、子の 0x800 bit 相当の有効状態を、セル/参照 spawn と可視性に接続する。bits1..7/8..31 は無視してよい（保存もしない）。
- XRGD の物理接続は、ACHR/ACRE の 8B データ（u8 count + blob）を 28B 要素配列として解釈し、part index 0..18 を骨格ノードへ照合、`+4..+0xc` を node 位置へ、`+0x10..+0x18` を回転（rad）へ渡す。NaN プレースホルダ 6 レコードの扱いを決める。
- 既存 `v943` の範囲外だが、`tmp/re/v931_achr_unread.md` 側の「XRGD 内部未解析」注記を本レポート参照で更新するかは別チケットで判断（本レーンでは既存成果物を編集しない）。

## 停止条件

- 該当なし（不発火）。XESP bit0 は動作から確定、bit1..7 は実データ全件 0 かつ読み手なし、bits8..31 は loader が低 byte のみ保存して破棄するため exe 側に格納先・読み手が存在しないことを命令列で確認した。XRGD 28B 要素も消費関数 0x497640 と逆方向 writer 0x497500 の両方からフィールドを確定できた。
