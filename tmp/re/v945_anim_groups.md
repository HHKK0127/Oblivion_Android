id: v945
title: v945 — アニメーショングループ 43 表・packed word・移動グループ選択・IDLE ANAM（Lane #294）
claim: +0x00 = 名前 char*（objdump 0x4722c5 lea eax,[eax+eax*8]; mov ecx,[eax*4+0xb102e0]、0x51b82a mov edx,[ecx*4+0xb102e0] で 9 dword ストライド）[確定(命令)]。
status: confirmed
kind: 確定
targets: 0x200, 0xB102E0, 0x51AC70, 0xB10290, 0x51b490, 0x520200, 0x520220, 0x6cc5c0, 0xB10900, 0x521450, 0x547C00, 0x470D20
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0xB102E0, status: hypothesis, text: "probe: `/tmp/opencode/v945_pe.py`（PE VA→file offset、`0xB102E0` dump）、`/tmp/opencode/v945_dis.py`（`addr_index.tsv` で objdump 範囲表示）、`/tmp/opencode/v945_51b490.asm`、`/tmp/opencode/v945_5fcab0_mov.asm`、`/tmp/opencode/v945_5fcab0_pre.asm`、`/tmp/opencode/v945_476d10.asm`。既存参照: `tmp/re/v927_anim_struct.md`、`/tmp/opencode/v927_idle_dump.txt`、`/tmp/opencode/v927_esm.py`。"}
  - {target: 0xB102E0, status: hypothesis, text: "1. `0xB102E0` の 43 要素（0x24 B 各）を全列挙し、全フィールドをオフセット単位で実測する。補助表 `0xB10290`・`0xB102B8`・`0xB102C8` も列挙する。"}
  - {target: 0x51AC70, status: hypothesis, text: "2. packed word（`0x51AC70`/`0x51AC60`/`0x51AC50`）と `FUN_0051B490` の生成規則を命令で確定し、Forward / FastForward の index を確定する。"}
  - {target: 0x38, status: hypothesis, text: "4. IDLE ANAM low7（v927 の「20 名表」）と bit7 の実運用、IDLE+0x38 既定値 4（getter `0x520200`/`0x520210`）との関係を確定する。"}
  - {target: 0xB102E0, status: hypothesis, text: "### 1. `0xB102E0` の 43 要素・補助表の全列挙 [確定(命令)]"}
  - {target: 0xB10280, status: hypothesis, text: "コマンド: `python3 /tmp/opencode/v945_pe.py dump43`、`python3 /tmp/opencode/v945_pe.py hex 0xB10280 0x60`、`python3 /tmp/opencode/v945_pe.py hex 0xB10290 0x60`。"}
  - {target: 0xB102E0, status: hypothesis, text: "PE VA→file offset: `va2off(0xB102E0) = 0x70EEE0`（PE imagebase `0x400000`、`va -= 0x400000` 後 `.data` RVA `0x702000`/raw `0x700c00`）。43 要素終端 = `0xB102E0 + 43*0x24 = 0xB108EC`。"}
  - {target: 0xB10280, status: hypothesis, text: "生バイト先頭（`0xB10280`、16B/行）:"}
  - {target: 00b10280, status: hypothesis, text: "00b10280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00"}
  - {target: 00b10290, status: hypothesis, text: "00b10290: 50 26 a5 00 44 26 a5 00 34 26 a5 00 24 26 a5 00"}
  - {target: 00b102a0, status: hypothesis, text: "00b102a0: 1c 26 a5 00 14 26 a5 00 0c 26 a5 00 08 26 a5 00"}
  - {target: 00b102b0, status: hypothesis, text: "00b102b0: 00 26 a5 00 dc 48 a3 00 ec f7 a2 00 0c 1e a5 00"}
  - {target: 00b102c0, status: hypothesis, text: "00b102c0: b4 29 a5 00 b0 29 a5 00 ec f7 a2 00 64 1e a5 00"}
  - {target: 00b102d0, status: hypothesis, text: "00b102d0: a8 29 a5 00 a0 29 a5 00 f8 48 a3 00 f8 51 a4 00"}
  - {target: 0x00, status: hypothesis, text: "43 要素の全フィールド（レコードは 9 dword: `+0x00` name char*、`+0x04..+0x20` の 8 int。`notes` = `+0x10,+0x14,+0x18,+0x1C,+0x20`）:"}
  - {target: 0x00B102E0, status: hypothesis, text: "0  0x00B102E0 0x00A5261C   0   0   1  [0,1,-1,0,0]          Idle"}
  - {target: 0x00B10304, status: hypothesis, text: "1  0x00B10304 0x00A52994   0   0   1  [0,1,-1,0,0]          DynamicIdle"}
  - {target: 0x00B10328, status: hypothesis, text: "2  0x00B10328 0x00A52988   0   4   0  [0,1,-1,0,0]          SpecialIdle"}
  - {target: 0x00B1034C, status: hypothesis, text: "3  0x00B1034C 0x00A2FA6C   0   0   1  [0,1,-1,0,0]          Forward"}
  - {target: 0x00B10370, status: hypothesis, text: "4  0x00B10370 0x00A5297C   0   0   1  [0,1,-1,0,0]          Backward"}
  - {target: 0x00B10394, status: hypothesis, text: "5  0x00B10394 0x00A52974   0   0   1  [0,1,-1,0,0]          Left"}
  - {target: 0x00B103B8, status: hypothesis, text: "6  0x00B103B8 0x00A5296C   0   0   1  [0,1,-1,0,0]          Right"}
  - {target: 0x00B103DC, status: hypothesis, text: "7  0x00B103DC 0x00A52960   0   0   1  [0,1,-1,0,0]          FastForward"}
  - {target: 0x00B10400, status: hypothesis, text: "8  0x00B10400 0x00A52950   0   0   1  [0,1,-1,0,0]          FastBackward"}
  - {target: 0x00B10424, status: hypothesis, text: "9  0x00B10424 0x00A52944   0   0   1  [0,1,-1,0,0]          FastLeft"}
  - {target: 0x00B10448, status: hypothesis, text: "10  0x00B10448 0x00A52938   0   0   1  [0,1,-1,0,0]          FastRight"}
  - {target: 0x00B1046C, status: hypothesis, text: "11  0x00B1046C 0x00A52928   0   0   0  [0,1,-1,0,0]          DodgeForward"}
  - {target: 0x00B10490, status: hypothesis, text: "12  0x00B10490 0x00A5291C   0   0   0  [0,1,-1,0,0]          DodgeBack"}
  - {target: 0x00B104B4, status: hypothesis, text: "13  0x00B104B4 0x00A52910   0   0   0  [0,1,-1,0,0]          DodgeLeft"}
  - {target: 0x00B104D8, status: hypothesis, text: "14  0x00B104D8 0x00A52904   0   0   0  [0,1,-1,0,0]          DodgeRight"}
  - {target: 0x00B104FC, status: hypothesis, text: "15  0x00B104FC 0x00A528F8   0   0   1  [0,1,-1,0,0]          TurnLeft"}
  - {target: 0x00B10520, status: hypothesis, text: "16  0x00B10520 0x00A528EC   0   0   1  [0,1,-1,0,0]          TurnRight"}
  - {target: 0x00B10544, status: hypothesis, text: "17  0x00B10544 0x00A528E4   0   3   2  [0,1,2,-1,0]          Equip"}
  - {target: 0x00B10568, status: hypothesis, text: "18  0x00B10568 0x00A43C10   0   3   3  [0,1,2,-1,0]          Unequip"}
  - {target: 0x00B1058C, status: hypothesis, text: "19  0x00B1058C 0x00A528D8   0   3   7  [0,1,2,3,4]           AttackBow"}
  - {target: 0x00B105B0, status: hypothesis, text: "20  0x00B105B0 0x00A528CC   1   3   4  [0,1,2,3,-1]          AttackLeft"}
  - {target: 0x00B105D4, status: hypothesis, text: "21  0x00B105D4 0x00A528C0   1   3   4  [0,1,2,3,-1]          AttackRight"}
  - {target: 0x00B105F8, status: hypothesis, text: "22  0x00B105F8 0x00A528B4   0   3   5  [0,1,2,-1,0]          AttackPower"}
  - {target: 0x00B1061C, status: hypothesis, text: "23  0x00B1061C 0x00A528A0   0   3   5  [0,1,2,-1,0]          AttackForwardPower"}
  - {target: 0x00B10640, status: hypothesis, text: "24  0x00B10640 0x00A52890   0   3   5  [0,1,2,-1,0]          AttackBackPower"}
  - {target: 0x00B10664, status: hypothesis, text: "25  0x00B10664 0x00A52880   0   3   5  [0,1,2,-1,0]          AttackLeftPower"}
  - {target: 0x00B10688, status: hypothesis, text: "26  0x00B10688 0x00A5286C   0   3   5  [0,1,2,-1,0]          AttackRightPower"}
  - {target: 0x00B106AC, status: hypothesis, text: "27  0x00B106AC 0x00A52860   0   1   1  [0,1,-1,0,0]          BlockIdle"}
  - {target: 0x00B106D0, status: hypothesis, text: "28  0x00B106D0 0x00A52854   1   3   0  [0,1,-1,0,0]          BlockHit"}
  - {target: 0x00B106F4, status: hypothesis, text: "29  0x00B106F4 0x00A52848   1   3   6  [0,1,2,-1,0]          BlockAttack"}
  - {target: 0x00B10718, status: hypothesis, text: "30  0x00B10718 0x00A52840   1   3   0  [0,1,-1,0,0]          Recoil"}
  - {target: 0x00B1073C, status: hypothesis, text: "31  0x00B1073C 0x00A52838   1   0   0  [0,1,-1,0,0]          Stagger"}
  - {target: 0x00B10760, status: hypothesis, text: "32  0x00B10760 0x00A52600   1   5   0  [0,1,-1,0,0]          Death"}
  - {target: 0x00B10784, status: hypothesis, text: "33  0x00B10784 0x00A5282C   0   2   1  [0,1,-1,0,0]          TorchIdle"}
  - {target: 0x00B107A8, status: hypothesis, text: "34  0x00B107A8 0x00A52820   1   1   5  [0,1,2,-1,0]          CastSelf"}
  - {target: 0x00B107CC, status: hypothesis, text: "35  0x00B107CC 0x00A52814   1   1   5  [0,1,2,-1,0]          CastTouch"}
  - {target: 0x00B107F0, status: hypothesis, text: "36  0x00B107F0 0x00A52808   1   1   5  [0,1,2,-1,0]          CastTarget"}
  - {target: 0x00B10814, status: hypothesis, text: "37  0x00B10814 0x00A527FC   1   1   5  [0,1,2,-1,0]          CastSelfAlt"}
  - {target: 0x00B10838, status: hypothesis, text: "38  0x00B10838 0x00A527EC   1   1   5  [0,1,2,-1,0]          CastTouchAlt"}
  - {target: 0x00B1085C, status: hypothesis, text: "39  0x00B1085C 0x00A527DC   1   1   5  [0,1,2,-1,0]          CastTargetAlt"}
  - {target: 0x00B10880, status: hypothesis, text: "40  0x00B10880 0x00A527D0   0   0   0  [0,1,-1,0,0]          JumpStart"}
  - {target: 0x00B108A4, status: hypothesis, text: "41  0x00B108A4 0x00A527C4   0   0   1  [0,1,-1,0,0]          JumpLoop"}
  - {target: 0x00B108C8, status: hypothesis, text: "42  0x00B108C8 0x00A527B8   0   0   0  [0,1,-1,0,0]          JumpLand"}
  - {target: 0x00, status: hypothesis, text: "- `+0x00` = 名前 char*（objdump 0x4722c5 `lea eax,[eax+eax*8]; mov ecx,[eax*4+0xb102e0]`、0x51b82a `mov edx,[ecx*4+0xb102e0]` で 9 dword ストライド）[確定(命令)]。"}
  - {target: 0x04, status: hypothesis, text: "- `+0x04` = action-class flag（0/1）。非 0 は 20,21,28,29,30,31,32,34..39（Attack/BlockHit/BlockAttack/Recoil/Stagger/Death/Cast*）。`0x472100 cmp BYTE PTR [eax+0xb102e4],0`、`0x4741a9 cmp BYTE PTR [ecx*4+0xb102e4],0`、`0x65d7b0 cmp BYTE PTR [esi+0xb102e4],0` で別経路（0x65d7b0 は `FUN_00474be0` 経路、0x4741a9 は `FUN_00473d90` 経路）へ分岐 [確定(命令)]。"}
  - {target: 0x08, status: hypothesis, text: "- `+0x08` = slot index（0..5）。`0x47457c mov edx,[ecx*4+0xb102e8]`（`FUN_00474530` の slot 既定値）、`0x477b77 mov edx,[ecx+ecx*1+0xb102e8]`（`FUN_00477b60`）で読み、`5→0, 6→3` に正規化（0x47458f `sub eax,5; je→0`、0x474594 `sub eax,1; jne→そのまま else 3`）。内訳: 5=[Death 32]、4=[SpecialIdle 2]、3=[Equip 17,Unequip 18,AttackBow 19,AttackLeft..AttackRightPower 20..26,BlockHit 28,BlockAttack 29,Recoil 30]、2=[TorchIdle 33]、1=[BlockIdle 27,CastSelf..CastTargetAlt 34..39]、0=他 28 件 [確定(命令)]。`0x5f003d cmp DWORD PTR [eax*4+0xb102e8],1` は slot1 判定 [確定(命令)]。"}
  - {target: 0x0C, status: hypothesis, text: "- `+0x0C` = category（0..7）。`0x51ac93/0x51acd5` は `{4,5,6,7}` で true / `==5` で true、`0x51aa21` で text-key 件数算出、`0x51b883/0x51b962/0x51ba63` で text-key 期待表の列に使用。カテゴリ別の内容（`0x51b490` の KF text-key 検証・`0x51b966` の loop 検証と `0xB10900` テーブルから）[確定(命令)]:"}
  - {target: 0xB10900, status: hypothesis, text: "cat 該当 group idx                         期待 text-key 列（0xB10900）         loop 要件"}
  - {target: 0x51b490, status: hypothesis, text: "- `0x51b490` の検証: 期待文字列 `note_table[cat + row*8]` と比較し、末尾で `(&DAT_00b102ec)[group*9]==1` なら seq の loop 状態を要求、それ以外は非 loop を要求（decompiled.c:211600-211640 付近、disasm 0x51b962 付近）[確定(命令)]。"}
  - {target: 0xB10900, status: hypothesis, text: "- `0xB10900` の text-key 期待表（5 slot × 8 cat、row stride 0x20）実測 [確定(命令)]:"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10..+0x20` = 5 dword の期待 text-key row index 列。全 43 件で「その cat の非空 row 数 k に対し `[0,1,...,k-1,-1,0,...]`」に完全一致（Python で 43/43 照合、cat ごとの k = `{0:2,1:2,2:3,3:3,4:4,5:3,6:3,7:5}`）。`0x51aa10` は `0xB10900 + cat*4` から row stride 0x20 で非空セル数を数え obj+0xC に格納、obj+0x10 に配列確保 [確定(命令)]。"}
  - {target: 0xB108EC, status: hypothesis, text: "- 43 表直後 `0xB108EC..0xB108FF` は 5 本の文字列ポインタ: `LowerBody(0xA3CBE8), LeftArm(0xA52784), LeftHand(0xA52778), RightArm(0xA5276C), SpecialIdle(0xA52988)`。続く `0xB10900` が上記 text-key 表 [確定(命令)]。"}
  - {target: 0xB10290, status: hypothesis, text: "補助表（`0xB10290..0xB102DF` の 20 ポインタは 3 表の連結）[確定(命令)]:"}
  - {target: 0xB10290, status: hypothesis, text: "T_10290 (10 ptr, 0xB10290..0xB102B7)  — exe 内 xref 0 件"}
  - {target: 0x00B10290, status: hypothesis, text: "0  0x00B10290 0x00A52650 Left Foot"}
  - {target: 0x00B10294, status: hypothesis, text: "1  0x00B10294 0x00A52644 Right Foot"}
  - {target: 0x00B10298, status: hypothesis, text: "2  0x00B10298 0x00A52634 Left Back Foot"}
  - {target: 0x00B1029C, status: hypothesis, text: "3  0x00B1029C 0x00A52624 Right Back Foot"}
  - {target: 0x00B102A0, status: hypothesis, text: "4  0x00B102A0 0x00A5261C Idle"}
  - {target: 0x00B102A4, status: hypothesis, text: "5  0x00B102A4 0x00A52614 Aware"}
  - {target: 0x00B102A8, status: hypothesis, text: "6  0x00B102A8 0x00A5260C Attack"}
  - {target: 0x00B102AC, status: hypothesis, text: "7  0x00B102AC 0x00A52608 Hit"}
  - {target: 0x00B102B0, status: hypothesis, text: "8  0x00B102B0 0x00A52600 Death"}
  - {target: 0x00B102B4, status: hypothesis, text: "9  0x00B102B4 0x00A348DC Weapon"}
  - {target: 0x51AC50, status: hypothesis, text: "T_102B8 (4 ptr, state 0..3; getter 0x51AC50 = word>>12, 0x51B490 0x51b5f0 で比較) — 参照あり"}
  - {target: 0x00B102B8, status: hypothesis, text: "0 0x00B102B8 0x00A2F7EC \"\"       1 0x00B102BC 0x00A51E0C \"Sneak\""}
  - {target: 0x00B102C0, status: hypothesis, text: "2 0x00B102C0 0x00A529B4 \"Swim\"  3 0x00B102C4 0x00A529B0 \"Fly\""}
  - {target: 0x51AC60, status: hypothesis, text: "T_102C8 (6 ptr, weapon 0..5; getter 0x51AC60 = (word>>8)&0xF, 0x51B490 0x51b650 で比較) — 参照あり"}
  - {target: 0x00B102C8, status: hypothesis, text: "0 0x00B102C8 0x00A2F7EC \"\"          1 0x00B102CC 0x00A51E64 \"HandToHand\""}
  - {target: 0x00B102D0, status: hypothesis, text: "2 0x00B102D0 0x00A529A8 \"OneHand\"   3 0x00B102D4 0x00A529A0 \"TwoHand\""}
  - {target: 0x00B102D8, status: hypothesis, text: "4 0x00B102D8 0x00A348F8 \"Staff\"     5 0x00B102DC 0x00A451F8 \"Bow\""}
  - {target: 0xB10290, status: hypothesis, text: "- `T_10290` は exe バイト列に `0xB10290` の即値・ポインタが 0 件（Python で `struct.pack('<I',0xb10290)` 検索 0 件、objdump に `0xb1028..0xb102b` 参照なし）。`T_102B8/T_102C8` は `0x51b5f0`/`0x51b650`（`mov edx,[esi*4+0xb102b8]` / `mov edx,[esi*4+0xb102c8]`）等で参照 [確定(命令)]。v927 の「20 名表」は 10+4+6 の連結であり、10 名表はコード未参照 [確定(命令)]。"}
  - {target: 0x51AC70, status: hypothesis, text: "- `0x51AC70: 0f b6 41 08 movzx eax,BYTE PTR [ecx+0x8]; c3 ret` → byte `[+8]` = group ID（0..42、43 表添字）。"}
  - {target: 0x51AC60, status: hypothesis, text: "- `0x51AC60: 0f b7 41 08 movzx eax,WORD PTR [ecx+0x8]; c1 e8 08 shr eax,0x8; 83 e0 0f and eax,0xf; c3 ret` → `(word>>8)&0xF` = weapon 0..5（T_102C8）。"}
  - {target: 0x51AC50, status: hypothesis, text: "- `0x51AC50: 0f b7 41 08 movzx eax,WORD PTR [ecx+0x8]; c1 e8 0c shr eax,0xc; c3 ret` → `word>>12` = state 0..3（T_102B8）。"}
  - {target: 0x51AC70, status: hypothesis, text: "- 0x51AC70 の生バイトは obj[+8] の下位 8 bit（`movzx eax,BYTE PTR [ecx+8]`）だが、有効値は 0..42。セッター `0x51AA10: mov WORD PTR [esi+0x8],cx`（obj+8 16bit 書き込み）。"}
  - {target: 0x51A9B0, status: hypothesis, text: "- packed word 生成: `0x51A9B0`（`FUN_0051a9b0(a,b,c)`）の命令:"}
  - {target: 0xc, status: hypothesis, text: "- `51a9b0: mov eax,[esp+4]; shl eax,4; add eax,[esp+8]; shl eax,8; add eax,[esp+0xc]; ret`"}
  - {target: 0x0003, status: hypothesis, text: "- 計算例（Python で検算）: state=0/weapon=0/group=3 → `0x0003`、group=7 → `0x0007`、state=1(Sneak)/weapon=0/group=3 → `0x1003`、state=2(Swim)/weapon=1/group=3 → `0x2103`。getter は 3 を返す。"}
  - {target: 0051B490, status: hypothesis, text: "- `FUN_0051B490`（0x51B490）の生成規則:"}
  - {target: 0x51b816, status: hypothesis, text: "- 0x51b816-0x51b83b: `esi=0..42` で `__stricmp(*(char**)(seq+8), (&PTR_DAT_00b102e0)[i*9])` を照合し、一致 index を group ID（`iVar6`）にする。一致なしは baseline の `0xFF`。"}
  - {target: 0x51b5f0, status: hypothesis, text: "- 0x51b5f0: `mov edx,[esi*4+0xb102b8]`（state 0..3）を KF ファイル名から抽出した接頭辞と比較し `local_160`（state index）を得る。0x51b650: `mov edx,[esi*4+0xb102c8]`（weapon 0..5）で `local_16c` を得る。"}
  - {target: 0x51b558, status: hypothesis, text: "- 0x51b558 付近 / decompiled.c:211558: `FUN_0051ab30((state*0x10 + weapon)*0x100 + group)`（式は `(state<<12)|(weapon<<8)|group` と一致）で `TESAnimGroup` を構築。ただし `group==2`（SpecialIdle, iVar6==2）のみ `FUN_0051ab30(2)`（state/weapon 0、group 2）にする（decompiled.c:211552）。"}
  - {target: 0xB102EC, status: hypothesis, text: "- KF 内 text-key 検証も同じ関数内（`0xB102EC` cat、`0xB102F0..` row index、`0xB10900` 期待表）。"}
  - {target: 0xB1034C, status: hypothesis, text: "- 43 表 index: **Forward = 3、FastForward = 7**（表の行 3/7: `0xB1034C` \"Forward\" / `0xB103DC` \"FastForward\"）。対になる Backward=4/FastBackward=8、Left=5/FastLeft=9、Right=6/FastRight=10 [確定(命令)]。"}
  - {target: 00470D20, status: hypothesis, text: "- フォールバック `FUN_00470D20`（0x470D20）[確定(命令)]:"}
  - {target: 0x470dd0, status: hypothesis, text: "- 見つからない場合、weapon nibble を `3→2`（0x470dd0 `and edx,0xf2ff; or 0x200`）、`4→3`（0x470da0 `and eax,0xf3ff; or 0x300`）、`5→2`、nibble 0 クリア（0x470e10）の順で再試行。"}
  - {target: 0x470e4a, status: hypothesis, text: "- group が Fast 系 7..10 なら `0x470e4a jmp [eax*4+0x470f24]` で `7→3, 8→4, 9→5, 10→6`（各 `and ebx,0xff07|3..6`）に落として再帰（0x470e51-0x470e78）。state nibble 0 クリア（0x470ecb `and ebx,0xff00`）も行う。"}
  - {target: 0x5fdbf7, status: hypothesis, text: "- フラグ取得元と分岐（disasm 0x5fdbf7-0x5fdce9 の原文抜粋）:"}
  - {target: 0x58, status: hypothesis, text: "5fdc06: 8b 4e 58            mov ecx,[esi+0x58]          ; actor+0x58 = AI/process オブジェクト"}
  - {target: 0x2c0, status: hypothesis, text: "5fdc0b: 8b 90 c0 02 00 00   mov edx,[eax+0x2c0]         ; get movement flags (uint)"}
  - {target: 0x800, status: hypothesis, text: "5fdc16: f7 c3 00 08 00 00   test ebx,0x800              ; state: 0x800 -> [esp+0x28]=2 (Swim)"}
  - {target: 0x28, status: hypothesis, text: "5fdc1e: ...                 mov DWORD [esp+0x28],2"}
  - {target: 0x2000, status: hypothesis, text: "5fdc28: f7 c3 00 20 00 00   test ebx,0x2000             ; 0x2000 -> 3 (Fly)"}
  - {target: 0x28, status: hypothesis, text: "5fdc30: ...                 mov DWORD [esp+0x28],3"}
  - {target: 0x400, status: hypothesis, text: "5fdc3a: f7 c3 00 04 00 00   test ebx,0x400              ; 0x400 -> 1 (Sneak)"}
  - {target: 0x28, status: hypothesis, text: "5fdc42: ...                 mov DWORD [esp+0x28],1"}
  - {target: 0xf, status: hypothesis, text: "5fdcd8: f6 c3 0f            test bl,0xf                 ; 方向ビットが無い"}
  - {target: 0x5fddc9, status: hypothesis, text: "5fdcdf: ...                 ; (0 なら 0x5fddc9 へ)"}
  - {target: 0x200, status: hypothesis, text: "5fdce9: f7 c3 00 02 00 00   test ebx,0x200              ; 0x200 = fast/run"}
  - {target: 0x5fdd51, status: hypothesis, text: "5fdcef: 74 60               je 0x5fdd51                 ; 0 -> slow 3..6"}
  - {target: 0x1, status: hypothesis, text: "5fdcf1: f6 c3 01            test bl,0x1                 ; fast direction"}
  - {target: 0x5fdcfd, status: hypothesis, text: "5fdcf4: 74 07               je 0x5fdcfd"}
  - {target: 0x7, status: hypothesis, text: "5fdcf6: bd 07 00 00 00      mov ebp,0x7                 ; FastForward"}
  - {target: 0x2, status: hypothesis, text: "5fdcfd: f6 c3 02            test bl,0x2"}
  - {target: 0x8, status: hypothesis, text: "5fdd02: bd 08 00 00 00      mov ebp,0x8                 ; FastBackward"}
  - {target: 0x4, status: hypothesis, text: "5fdd09: f6 c3 04            test bl,0x4"}
  - {target: 0x9, status: hypothesis, text: "5fdd0e: bd 09 00 00 00      mov ebp,0x9                 ; FastLeft"}
  - {target: 0x8, status: hypothesis, text: "5fdd15: f6 c3 08            test bl,0x8"}
  - {target: 0xa, status: hypothesis, text: "5fdd1a: bd 0a 00 00 00      mov ebp,0xa                 ; FastRight"}
  - {target: 0xff00, status: hypothesis, text: "5fdd51: f7 c3 00 ff 00 00   test ebx,0xff00"}
  - {target: 0x5fdde3, status: hypothesis, text: "5fdd57: 0f 84 86 00 00 00   je 0x5fdde3"}
  - {target: 0x1, status: hypothesis, text: "5fdd5d: f6 c3 01            test bl,0x1"}
  - {target: 0x3, status: hypothesis, text: "5fdd62: bd 03 00 00 00      mov ebp,0x3                 ; Forward"}
  - {target: 0x2, status: hypothesis, text: "5fdd78: f6 c3 02            test bl,0x2"}
  - {target: 0x4, status: hypothesis, text: "5fdd7d: bd 04 00 00 00      mov ebp,0x4                 ; Backward"}
  - {target: 0x4, status: hypothesis, text: "5fdd93: f6 c3 04            test bl,0x4"}
  - {target: 0x5, status: hypothesis, text: "5fdd98: bd 05 00 00 00      mov ebp,0x5                 ; Left"}
  - {target: 0x8, status: hypothesis, text: "5fddae: f6 c3 08            test bl,0x8"}
  - {target: 0x6, status: hypothesis, text: "5fddb3: bd 06 00 00 00      mov ebp,0x6                 ; Right"}
  - {target: 0x5fddc9, status: hypothesis, text: "- 方向ビット 0 のとき（0x5fddc9）: `test bl,0x10` → `ebp=0x0f`（15 TurnLeft）、`test bl,0x20` → `ebp=0x10`（16 TurnRight）、どちらも 0 なら `ebp` は初期値 0 のまま（Idle=0）[確定(命令)]。"}
  - {target: 0x5fde33, status: hypothesis, text: "- state/weapon/group の合成と解決（0x5fde33-0x5fde64）:"}
  - {target: 0x30, status: hypothesis, text: "- `push 0; push ebp(group); push edx([esp+0x30]=weapon); push eax([esp+0x28]=state); call 0x51a9b0` → packed word。"}
  - {target: 0x470d20, status: hypothesis, text: "- `call 0x470d20` でフォールバック解決 → `ax` を `FUN_0051aa00` で group ID 抽出。`iVar11=low byte`。"}
  - {target: 0x5fdea3, status: hypothesis, text: "- 現在 slot の group と異なり（`0x5fdea3` で `*(&DAT_00b102e8 + group*0x24)` slot → `FUN_00470720` で現 group 取得）、seq が存在すれば `0x5fe0ea call 0x477b60(uVar4,1,0xffffffff)` で再生、`0x5fe106/0x5fe124 mov eax,[edx+0x3a4]; call eax` で Actor 仮想メソッド呼び出し（disasm 0x5fe0e3-0x5fe0ea, 0x5fe124-0x5fe12c）[確定(命令)]。"}
  - {target: 005e3590, status: hypothesis, text: "- 速度値（`FUN_005e3590` slow / `FUN_005e3750` fast）はグループ決定後の再生スケール `[ebx+0xbc]` に保存される（例: 0x5fdd35 call 0x5e3590 → 0x5fdd3a `fstp [esp+0x20]`、0x5fdd43 call 0x5e3750、0x5fdf90 `fstp [ebx+0xbc]`）。**グループ選択自体は実数速度の比較ではなく入力フラグ（bit0..3, 0x10, 0x20, 0x200）で決まる** [確定(命令)]。"}
  - {target: 0xb373f0, status: hypothesis, text: "- GMST `fMoveCharWalkMin` (EDID `0xb373f0`, 既定 `0xA430CC`=float 90.0, ESM 実値 `0x42b40000`=90.0)、`fMoveCharWalkMax` (`0xb373f8`, 既定 `0xA59CB8`=float 130.0, ESM 実値 `0x43020000`=130.0)。登録: 0x9eacba `push 0xa59c90 (\"fMoveCharWalkMin\"); mov ecx,0xb373f0; call 0x41bae0`、0x9eacea `push 0xa59ca4 (\"fMoveCharWalkMax\"); mov ecx,0xb373f8; call 0x41bae0`。"}
  - {target: 0x547C00, status: hypothesis, text: "- `0x547C00` は `0x547c49 fld DWORD PTR ds:0xb373f8` / `0x547c4f fld DWORD PTR ds:0xb373f0`（slow path 0x547c79/0x547c83 も同様）で WalkMin/Max から補間し、`0x547cd1` で係数（0x547cdc `fld ds:0xb37428` 等）を掛けて返す。`FUN_005e3590` は `0x5e364a call 0x547c00`（slow）経由、`FUN_005e3750` は `0x5e3824 call 0x547d00`（fast）経由で `0x547d00`/`0x547dd0` も `0x547c00` を呼ぶ（0x547d22 / 0x547def）。"}
  - {target: 00472330, status: hypothesis, text: "- 速度はグループ固有多寡係数 `FUN_00472330`（0x472330）で正規化される（0x5fdf70/0x5fe048 で `FUN_00472330` を group に対し呼ぶ）。`FUN_00472330` は前掲 `0x4723a0` で group 3..16 のときだけ速度倍率を返す [確定(命令)]。"}
  - {target: 005FCAB0, status: hypothesis, text: "速度→ group 対応（`FUN_005FCAB0` 0x5fdcd8-0x5fddc3 の実測）[確定(命令)]:"}
  - {target: 0xf, status: hypothesis, text: "direction 0xf==0, bit0x10=1             0x0F TurnLeft (15)"}
  - {target: 0xf, status: hypothesis, text: "direction 0xf==0, bit0x10=0, bit0x20=1  0x10 TurnRight (16)"}
  - {target: 0xf, status: hypothesis, text: "direction 0xf==0, turn なし             (更新なし/既定 0 = Idle)"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=0, bit0=1 (歩き/前)            3 Forward"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=0, bit1=1 (後)                 4 Backward"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=0, bit2=1 (左)                 5 Left"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=0, bit3=1 (右)                 6 Right"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=1, bit0=1 (走り/前)            7 FastForward"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=1, bit1=1 (走り/後)            8 FastBackward"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=1, bit2=1 (走り/左)            9 FastLeft"}
  - {target: 0x200, status: hypothesis, text: "bit0x200=1, bit3=1 (走り/右)            10 FastRight"}
  - {target: 0x200, status: hypothesis, text: "- 速度 0（direction/turn フラグなし）では `ebp` は 0 のまま → packed word の group 0 = **Idle**。実数 speed の大小で 3↔7 が切り替わる分岐は存在しない。Forward(3) と FastForward(7) の差は `test ebx,0x200`（0x5fdce9）のみ。式: `packed = (state<<12) | (weapon<<8) | group`、例 state=2(Swim), weapon=1 の Forward = `0x2103`、FastForward = `0x2107`（getter 0x51AC70 は 3 / 7）。"}
  - {target: 00476D10, status: hypothesis, text: "- `FUN_00476D10`（AnimController 更新, 0x476D10）も同じフラグ源 `actor+0x58 -> vtable+0x2c0` を読み（0x4775ab-0x4775bc `movzx ebx,ax`、decompiled.c:95286）、0x4775cd `test bl,0xf`、0x47760f `test ebx,0x200`、0x47761c/0x477628/0x477634/0x477640 の direction bit から 3..10 を計算し（slow 0x47764c-0x477680、fast 0x47760f-0x477648）、0x4775db/0x47768b `call 0x51ac70` で現在グループと比較して root-motion 用の現在/期待グループの velocity を計算する（decompiled.c:95300-95358。0x47774f `call 0x5e5690` は期待グループの velocity 取得）。グループ再生は上記 `FUN_005FCAB0` 側の `FUN_00477B60` が行う [確定(命令)]。"}
  - {target: 0x51ac70, status: hypothesis, text: "全 29 呼出（`call 0x51ac70`）のうち実行時分岐は 13 サイト。他 16 はアニメーションロード/保存/検証/UI 補助（0x43beb0 内 2, 0x472030 内 2, 0x4723a0 内 2, 0x472c40 内 1, 0x474070 内 3, 0x474e90 内 3, 0x476380 内 1, 0x476d10 内 2）。"}
  - {target: 0x5ec1ad, status: hypothesis, text: "0x5ec1ad     FUN_005ec180   group-0x28 <3（40,41,42: JumpStart/Loop/Land）→ 1       ジャンプグループ判定（+ FUN_0088d370()==2 も 1）"}
  - {target: 0x5f0020, status: hypothesis, text: "0x5f0020     FUN_005effd0   state6 & param_2==2 & param_3!=0: group==0x1d(29)       BlockAttack 判定"}
  - {target: 0x5f0035, status: hypothesis, text: "0x5f0035     FUN_005effd0   state6 & param_3!=0: 43表[+0x08]==1                    slot1（BlockIdle 27 / Cast 34..39）判定"}
  - {target: 0x5f4409, status: hypothesis, text: "0x5f4409     FUN_005f43e0   group∈{0x14,0x15,0x16,0x22..0x27}                       AttackLeft/Right/Power(20..22)・Cast(34..39) 分岐"}
  - {target: 0x5fcc15, status: hypothesis, text: "0x5fcc15     FUN_005fcab0   state(case2) & 43表[+0x08]==1（slot1）                 slot1 の Block/Cast 分岐"}
  - {target: 0x5fd7c9, status: hypothesis, text: "0x5fd7c9     FUN_005fcab0   group==0x29（41 JumpLoop）                             ジャンプ状態処理（FUN_005effd0(-1,0)）"}
  - {target: 0x5fd896, status: hypothesis, text: "0x5fd896     FUN_005fcab0   group==0x2a（42 JumpLand）& flags&0xf!=0               JumpLand 分岐"}
  - {target: 0x5fd990, status: hypothesis, text: "0x5fd990     FUN_005fcab0   group==0x29（41 JumpLoop）                             ジャンプ遷移"}
  - {target: 0x5fd9af, status: hypothesis, text: "0x5fd9af     FUN_005fcab0   group==0x28（40 JumpStart）                            ジャンプ遷移"}
  - {target: 0x5fd9bc, status: hypothesis, text: "0x5fd9bc     FUN_005fcab0   group==0x29（41 JumpLoop）                             ジャンプ状態遷移"}
  - {target: 0x5fe239, status: hypothesis, text: "0x5fe239     FUN_005fcab0   group==0x21（33 TorchIdle）& player条件                 TorchIdle の slot2 クリア"}
  - {target: 0x634d4b, status: hypothesis, text: "0x634d4b     FUN_00634d10   state∈{2,4,5} & [this+0x17c]!=0 & group∈{0x22..0x27}     CastSelf..CastTargetAlt(34..39) 判定"}
  - {target: 0x63d054, status: hypothesis, text: "0x63d054     FUN_0063cfb0   [this+0x17c]!=0 & group==0x20（32 Death）               Death 時間比較・死亡処理"}
  - {target: 0x38, status: hypothesis, text: "### 4. IDLE ANAM の low7・bit7 と IDLE+0x38 既定値 4 [確定(命令)]"}
  - {target: 00520970, status: hypothesis, text: "- IDLE ローダ `FUN_00520970 @ 0x520970` は `ANAM` 1B を `FUN_00450c20(param_1+0xe,1)`（obj+0x38）へ格納（decompiled.c:215436）。コンストラクタ `FUN_005201e0 @ 0x5201e0` は `*(undefined1*)(param_1+0x38)=4`、`FUN_00520290` も同様に既定 4。"}
  - {target: 0x520200, status: hypothesis, text: "- `0x520200: 0f b6 41 38 movzx eax,BYTE PTR [ecx+0x38]; 83 e0 7f and eax,0x7f; ret` → low7。"}
  - {target: 0x520210, status: hypothesis, text: "- `0x520210: 8a 41 38 mov al,BYTE PTR [ecx+0x38]; c0 e8 07 shr al,0x7; ret` → bit7（0/1）。"}
  - {target: 0x520220, status: hypothesis, text: "- `0x520220: 8b 41 18 mov eax,[ecx+0x18]; ... call 0x983fd0`（`_strrchr(path,'.')` 相当）→ `0x98262d` で `0xA3CB20`（\".kf\"）と比較 → 末尾 `.kf` なら 1。"}
  - {target: 0x04, status: hypothesis, text: "- ESM 実測 ANAM 分布（`v927_idle_dump.txt`、650 件）[部分確定]: `0x04`=460, `0x05`=155, `0x00`=7, `0x06`=3, `0x03`=3, `0x84`=20, `0x83`=1, `0x85`=1。low7 は 0..6 のみ。"}
  - {target: 00477DB0, status: hypothesis, text: "- `FUN_00477DB0 @ 0x477db0` で low7 は `FUN_00474C50` の arg2 に渡され、オブジェクト `+0xC` に保存（`0x477df2..0x477e13`、FUN_00474c50 内 `mov [esi+0xc],ecx` = decompiled.c:93190 付近）。low7 が 0 または 5 のときは追加 param を 3 に上書き（`0x477dd9..0x477de6` `cmp edi,0x5; mov esi,0x3`）。"}
  - {target: 00476380, status: hypothesis, text: "- `FUN_00476380 @ 0x476380`: `0x4763c2 mov eax,[eax+0xc]`（low7）を push、`0x4763c5 mov ecx,[edi+0x8]`（ロード済み seq の TESAnimGroup）で `call 0x51ac70` → group ID を取得、`0x4763ce push groupID; call 0x476260`（`FUN_00476260(groupID, slot=low7)`、ret 8）。"}
  - {target: 00476260, status: hypothesis, text: "- `FUN_00476260 @ 0x476260`: [esp+0x10] の第 2 引数（low7）を `push` し `FUN_00474530(seq, groupID, slot)` へ（0x476291 `mov ecx,[esp+0x10]`→0x476295 push、0x47629a call）。`FUN_00474530` は `0x47458f sub eax,0x5; je→0`、`0x474594 sub eax,0x1; jne→... else 3` で **slot 5→0、6→3、他はそのまま**（0x4745a3）。スロット配列 +0x3c(group ID)/+0x48/+0xa0(seq) の index になる。"}
  - {target: 00475300, status: hypothesis, text: "- `FUN_00475300 @ 0x475300` も pending オブジェクト +0xC を読み `0x47533a sub edx,5; je→0x47534b(0)`、`0x47533f sub edx,1; jne→... mov ecx,3` で同じ 5→0, 6→3 正規化。"}
  - {target: 0x00, status: hypothesis, text: "- ESM 値の帰着: low7=0/5 → slot0、1→slot1、2→slot2、3/6 → slot3、4 → slot4。実例: ANAM=0x00 `NormalChair`（MODL `DynamicIdle_Sit.kf`）は slot0、既定 0x04 `EscortWaitingWave` は slot4、0x84 `BedSleepIdles` の子 0x05 `BedStirInSleep01` は slot0、0x03 `StandAround01` は slot3。"}
  - {target: 005206b0, status: hypothesis, text: "- `FUN_005206b0 @ 0x5206b0`（IDLE 候補探索）: 条件 `FUN_0056a950(param_2,param_3)` が真なら、`0x5206e4 test BYTE PTR [edi+0x38],0x80; jne 0x5206f5`（bit7 が立っていれば自分自身を候補 `iVar5=edi` にする）または `0x5206ec call 0x520220`（MODL が `.kf` なら候補にする）。その後 `edi+0x3c` の子リストを再帰探索し、非 0 の子結果があれば子を優先返却、無ければ候補を返す（decompiled.c:215100-215127）。"}
  - {target: 00521450, status: hypothesis, text: "- `FUN_00521450 @ 0x521450` の最終ゲート: 0x521543 `mov ecx,edi; call 0x520210`（候補の bit7）、bit7!=0 なら 0x52154e `mov ecx,edi; call 0x520220`（`.kf` か）、`0x521555 test al,al; jne 0x52155d`（.kf なら候補を返す）、そうでなければ `0x521559 xor eax,eax` で **破棄（0 返却）** [確定(命令)]。"}
  - {target: 0x84, status: hypothesis, text: "- 0x84 ディレクトリ MODL の実運用（ESM ツリー実測）[部分確定]: `0x84` レコードはディレクトリ MODL の容器が多く、`FUN_005206b0` の子再帰で `.kf` 子（ANAM=04/05/00 等、bit7=0）が返るため 0x521450 の最終ゲートを通過する。例: `0x0009D9E5 BedSleepIdles`(ANAM=84, MODL `Characters\\_Male\\IdleAnims`) → 子 `0x0008C836 MS05nightmareidle`(ANAM=05, `...\\Bed_Nightmare.kf`) / `0x0009D9E6` / `0x0009D9E7`。`0x00022423 SittingAndSleeping`(84, dir) → 子 `0x00022424 Sitting` → 孫 `0x0002B794 NormalChair`(ANAM=00, `DynamicIdle_Sit.kf`) 等。"}
  - {target: 0x84, status: hypothesis, text: "- ただし 0x84 で **.kf の子孫を持たない葉** 4 件は、もし `0x5206b0` がそのレコードを返せば 0x521450 の最終ゲートで 0 になる: `0x000868A2 TalkMenuMode`、`0x0007B7ED Swim`(Bear)、`0x0006E2D4 SwimIdle`(Dog)、`0x0003E44E DogCombatAnims`（ESM 実測、PARENT=0 子なし）。bit7 は「自分を候補に載せる」だけで、`.kf` でないディレクトリ MODL を再生可能にはしない。これら 4 件の別経路利用有無は未確認 [未確認]。"}
  - {target: 0x00022424, status: hypothesis, text: "- bit7 の対比（同一ディレクトリ MODL）: `0x00022424 Sitting`(ANAM=04, bit7=0, `Characters\\_Male\\IdleAnims`) は `0x5206e4` の条件が偽・`0x520220` も 0 → 自分を候補にできず子のみに委ねる。`0x00022423 SittingAndSleeping`(ANAM=84, bit7=1, 同ディレクトリ) は自分を候補にできるが、子が返らなければ final gate で破棄される。`0x0000AA62 CharactersMaleIdleAnimsIdleGuardCheckScabbard`(ANAM=84, MODL `...\\IdleGuardCheckScabbard.kf`) は bit7=1 でも `.kf` なので final gate を通る [確定(命令)]。"}
  - {target: 0x38, status: hypothesis, text: "- 既定値 4 の意味: `IDLE+0x38=4` は low7=4（bit7=0）で、ANAM タグ欠落時も 4 になる。`0x520200` は 0x04 を返し、スロットは slot4（`SpecialIdle` スロット, 43 表 index 2 が +0x08=4）になる。既定が 4 である理由は「通常 IDLE の SpecialIdle スロット」[部分確定]。実例 ANAM=0x04 460 件、うち `EscortWaitingWave` 等。"}
  - {target: 006CC5C0, status: hypothesis, text: "- unit 追加関数 `FUN_006CC5C0 @ 0x6cc5c0`: unit = `param_1[5] + idx*0x18`（`0x6cc5c0` 内 `lea`/`imul`、decompiled.c:500920-500996）。書き込み:"}
  - {target: 0x0, status: hypothesis, text: "- `[unit+0x0] = param_2`（interp ポインタ）"}
  - {target: 0x4, status: hypothesis, text: "- `[unit+0x4] = param_3`（weight float）"}
  - {target: 0xC, status: hypothesis, text: "- `[unit+0xC] = (char)param_4`（priority byte）"}
  - {target: 0x10, status: hypothesis, text: "- `[unit+0x10] = param_5`（ease）"}
  - {target: 0x6cc5c0, status: hypothesis, text: "- 0x6cc5c0 は `piVar1[3] = param_4` で byte を priority 相当位置に保存 [確定(命令)]。"}
  - {target: 0x6CC6E0, status: hypothesis, text: "- `0x6CC6E0`（解除）、`0x6CC3A0`/`0x6CD0F0`（正規化）は v927 の通り。`FUN_006CE540` が `FUN_006CC5C0(param_2,param_3,param_4,param_5)` を呼ぶ（decompiled.c:502569）が、`param_4`（priority）が KF ControlledBlock の Priority byte（0x1b490 で読む KF ブロックの +?）から来る経路は間接呼出（NiBlendInterpolator vtable 経由）で、本レーンの範囲では呼出元を特定できなかった [未確認]。v927 の測定値（idle.kf=20, bowattack.kf=25/55/95, sneakidle.kf=28/20/55, forward_sheogorath=39, forward_wolf=30/255）と unit priority byte の写像は未確定。"}
  - {target: 0xB102E0, status: hypothesis, text: "コマンド: `python3 /tmp/opencode/v945_pe.py hex 0xB102E0 0x24` 等（下記 bytes は PE raw offset `0x70EEE0` から読み出し、Python `hex()` で各レコード 0x24 B）。"}
  - {target: 0xB102E0, status: hypothesis, text: "idx 0  VA 0xB102E0  raw = 1c26a500 00000000 00000000 01000000 00000000 01000000 ffffffff 00000000 00000000"}
  - {target: 0xA5261C, status: hypothesis, text: "手読み: name ptr=0xA5261C -> \"Idle\"; +04=0; +08=0; +0C=1; +10=0; +14=1; +18=-1; +1C=0; +20=0"}
  - {target: 0xB10304, status: hypothesis, text: "idx 1  VA 0xB10304  raw = 9429a500 00000000 00000000 01000000 00000000 01000000 ffffffff 00000000 00000000"}
  - {target: 0xA52994, status: hypothesis, text: "手読み: name ptr=0xA52994 -> \"DynamicIdle\"; +04=0; +08=0; +0C=1; +10=0; +14=1; +18=-1; +1C=0; +20=0"}
  - {target: 0xB10328, status: hypothesis, text: "idx 2  VA 0xB10328  raw = 8829a500 00000000 04000000 00000000 00000000 01000000 ffffffff 00000000 00000000"}
  - {target: 0xA52988, status: hypothesis, text: "手読み: name ptr=0xA52988 -> \"SpecialIdle\"; +04=0; +08=4; +0C=0; +10=0; +14=1; +18=-1; +1C=0; +20=0"}
  - {target: 0xB10880, status: hypothesis, text: "idx 40 VA 0xB10880  raw = d027a500 00000000 00000000 00000000 00000000 01000000 ffffffff 00000000 00000000"}
  - {target: 0xA527D0, status: hypothesis, text: "手読み: name ptr=0xA527D0 -> \"JumpStart\"; +04=0; +08=0; +0C=0; +10=0; +14=1; +18=-1; +1C=0; +20=0"}
  - {target: 0xB108A4, status: hypothesis, text: "idx 41 VA 0xB108A4  raw = c427a500 00000000 00000000 01000000 00000000 01000000 ffffffff 00000000 00000000"}
  - {target: 0xA527C4, status: hypothesis, text: "手読み: name ptr=0xA527C4 -> \"JumpLoop\"; +04=0; +08=0; +0C=1; +10=0; +14=1; +18=-1; +1C=0; +20=0"}
  - {target: 0xB108C8, status: hypothesis, text: "idx 42 VA 0xB108C8  raw = b827a500 00000000 00000000 00000000 00000000 01000000 ffffffff 00000000 00000000"}
  - {target: 0xA527B8, status: hypothesis, text: "手読み: name ptr=0xA527B8 -> \"JumpLand\"; +04=0; +08=0; +0C=0; +10=0; +14=1; +18=-1; +1C=0; +20=0"}
  - {target: 0x200, status: hypothesis, text: "- 同じ direction bit0 で `ebx & 0x200 == 0` → `mov ebp,3`（Forward）、`ebx & 0x200 != 0` → `mov ebp,7`（FastForward）。差は `test ebx,0x200`（0x5fdce9）のみ。実数速度の比較命令はこの分岐に存在しない。"}
  - {target: 0x2103, status: hypothesis, text: "- 式: `packed = (state<<12)|(weapon<<8)|group`。例 state=2(Swim), weapon=1(OneHand): Forward `0x2103`（getter 0x51AC70=3, 0x51AC60=1, 0x51AC50=2）、FastForward `0x2107`（同 7,1,2）。FastForward の KF が無い場合 `FUN_00470D20` が `0x470e51 and ebx,0xff03; or ebx,3` で Forward(3) にフォールバックする。"}
  - {target: 0x10, status: hypothesis, text: "- 速度 0（direction bit0..3=0, turn bit0x10/0x20=0）では group=0 Idle。歩き（bit0=1, 0x200=0）→3、走り（bit0=1, 0x200=1）→7。再生速度側は `FUN_005e3590`（slow: 0x5e364a call 0x547c00）と `FUN_005e3750`（fast: 0x5e3824 call 0x547d00）で別系統、`0x547c00` は GMST `fMoveCharWalkMin(0xb373f0)`/`fMoveCharWalkMax(0xb373f8)` を読む（0x547c49/0x547c4f）。ESM 実値は WalkMin=90.0, WalkMax=130.0。"}
  - {target: 0x0002B794, status: hypothesis, text: "- low7=0 `0x0002B794 NormalChair`（ANAM=00, MODL `DynamicIdle_Sit.kf`）: `0x520200` が 0 を返し、`0x476380` → `0x476260` → `0x474530` の slot 正規化で slot0（+0x3c の group 配列 index 0）に再生される。"}
  - {target: 0x000274C9, status: hypothesis, text: "- low7=4（既定）`0x000274C9 EscortWaitingWave`（ANAM=04, MODL `...\\FollowMe.kf`）: `0x520200` が 4 を返し slot4（index 4）に再生される。既定 4 はコンストラクタ 0x5201e0 `mov BYTE PTR [param_1+0x38],4`。"}
  - {target: 0x00022423, status: hypothesis, text: "- bit7 の有無: `0x00022423 SittingAndSleeping`(ANAM=84, dir) は `0x5206e4 test [edi+0x38],0x80` が成立し自分を候補にできるが、子 `0x0002B794` 等の `.kf` が返る場合は子が優先。`0x00022424 Sitting`(ANAM=04, 同じ dir MODL) は bit7=0 なので `0x5206e4` 不成立・`0x520220` も 0 で自分は候補にならず、子の `.kf` のみが返る。どちらも final gate 0x521543/0x52154e を通過するのは `.kf` 子が返った場合。`.kf` でない 0x84 葉（例 `0x0007B7ED Swim`）は `0x521559 xor eax,eax` で 0 返却になる。"}
  - {target: 0xB102E0, status: hypothesis, text: "- 条件1（43 要素全列挙・補助表）: `0xB102E0` の 43×0x24 全行を名前ポインタ・8 int 全フィールド付きで列挙。`T_10290`(10)/`T_102B8`(4)/`T_102C8`(6) を全列挙。field +04/+08/+0C/+10..+20 の意味を命令で確認。PASS（[確定(命令)]）。ただし v927 の「20 名表」は 3 表の連結であり、10 名表 `0xB10290` は exe 未参照（[確定(命令)]）。"}
  - {target: 0x51A9B0, status: hypothesis, text: "- 条件2（packed word / 生成規則 / Forward・FastForward）: getter 3 本の命令、`0x51A9B0` の式、`0x51B490` の seq 名照合 + state/weapon 接頭辞 + SpecialIdle 例外、`0x470D20` のフォールバックを確認。Forward=3、FastForward=7（Backward=4/FastBackward=8, Left=5/FastLeft=9, Right=6/FastRight=10）。PASS（[確定(命令)]）。"}
  - {target: 005FCAB0, status: hypothesis, text: "- 条件3（速度→グループ選択と 13 サイト）: `FUN_005FCAB0` の flags（`[actor+0x58]->+0x2c0`）分岐で direction bit0..3 × bit0x200 から group 3..10 を選び、`0x51A9B0` pack → `0x470D20` resolve → `0x477B60` 再生 → actor vtable `+0x3a4` 通知を確認。13 サイト全分類。実数速度しきい値はなく、bit0x200（fast/run）で Forward(3)↔FastForward(7) が切り替わる。PASS（[確定(命令)]）。"}
  - {target: 0x520200, status: hypothesis, text: "- 条件4（IDLE ANAM low7/bit7）: `0x520200`（low7）、`0x520210`（bit7）、`0x520220`（.kf 判定）を実読。low7 は 10 名表 index ではなく 5 スロット番号（5→0, 6→3）として `0x477DB0`→`0x474C50`→`0x476380`→`0x476260`→`0x474530` で使用。既定 4 は slot4。bit7 は `0x5206B0` の候補許可、`0x521450` の最終ゲートで bit7&&!\\.kf を破棄。PASS（[確定(命令)] + [部分確定]）。low7 0..6 と `T_10290` の文字列対応は未確認。"}
  - {target: 0x6CC5C0, status: hypothesis, text: "- 条件5（KF Priority→blend unit priority）: unit 追加関数 `0x6CC5C0` が `param_4` を unit+0xC priority byte に書くことは確認。KF ControlledBlock Priority byte から `param_4` までの写像は未確認。部分 PASS（[確定(命令)] + [未確認]）。"}
  - {target: 0x84, status: hypothesis, text: "- 0x84 ディレクトリ MODL の葉 4 件（`TalkMenuMode`, `Swim`(Bear), `SwimIdle`(Dog), `DogCombatAnims`）が `0x521450` の最終ゲートで 0 になることの実機/実行時確認。別経路（ディレクトリ既定 Idle.KF 等）で使われるかは未確認。"}
  - {target: 0x6CC5C0, status: hypothesis, text: "- KF ControlledBlock `Priority` byte から blend unit priority（`0x6CC5C0` の param_4）までの呼出元経路（NiBlendInterpolator vtable 経由の間接呼出）は未追跡。"}
  - {target: 0x84, status: hypothesis, text: "- 0x84 葉 4 件の利用経路（`0x5206B0` を呼ぶ他サイト、または IDLE デフォルト解決の 0x5216A0 等）を追う。"}
  - {target: 0x6CC5C0, status: hypothesis, text: "- `0x6CC5C0` の param_4 priority の呼出元（vtable 経由）を追い、KF ControlledBlock Priority との一致を確認する。"}
値表: claims.tsv#48969-49192, targets.tsv, anim_groups.tsv

# v945 — アニメーショングループ 43 表・packed word・移動グループ選択・IDLE ANAM（Lane #294）

計測日: 2026-12-16。read-only レーン（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし）。
入力: `/mnt/d/re/Oblivion.exe`（1.2.0.416, md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`（read-only 参照）。
probe: `/tmp/opencode/v945_pe.py`（PE VA→file offset、`0xB102E0` dump）、`/tmp/opencode/v945_dis.py`（`addr_index.tsv` で objdump 範囲表示）、`/tmp/opencode/v945_51b490.asm`、`/tmp/opencode/v945_5fcab0_mov.asm`、`/tmp/opencode/v945_5fcab0_pre.asm`、`/tmp/opencode/v945_476d10.asm`。既存参照: `tmp/re/v927_anim_struct.md`、`/tmp/opencode/v927_idle_dump.txt`、`/tmp/opencode/v927_esm.py`。

## 質問

1. `0xB102E0` の 43 要素（0x24 B 各）を全列挙し、全フィールドをオフセット単位で実測する。補助表 `0xB10290`・`0xB102B8`・`0xB102C8` も列挙する。
2. packed word（`0x51AC70`/`0x51AC60`/`0x51AC50`）と `FUN_0051B490` の生成規則を命令で確定し、Forward / FastForward の index を確定する。
3. 移動速度から Forward / FastForward 等を選ぶ関数と、AI 状態・戦闘・速度しきい値の選択分岐を命令で追う。v927 の 13 サイトを分類し、速度→ group 3..10 の対応を確定する。
4. IDLE ANAM low7（v927 の「20 名表」）と bit7 の実運用、IDLE+0x38 既定値 4（getter `0x520200`/`0x520210`）との関係を確定する。
5. 必要なら KF ControlledBlock `Priority` → blend unit priority の写像を追う。

## 事実

### 1. `0xB102E0` の 43 要素・補助表の全列挙 [確定(命令)]

コマンド: `python3 /tmp/opencode/v945_pe.py dump43`、`python3 /tmp/opencode/v945_pe.py hex 0xB10280 0x60`、`python3 /tmp/opencode/v945_pe.py hex 0xB10290 0x60`。
PE VA→file offset: `va2off(0xB102E0) = 0x70EEE0`（PE imagebase `0x400000`、`va -= 0x400000` 後 `.data` RVA `0x702000`/raw `0x700c00`）。43 要素終端 = `0xB102E0 + 43*0x24 = 0xB108EC`。

生バイト先頭（`0xB10280`、16B/行）:

```text
00b10280: 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00 00
00b10290: 50 26 a5 00 44 26 a5 00 34 26 a5 00 24 26 a5 00
00b102a0: 1c 26 a5 00 14 26 a5 00 0c 26 a5 00 08 26 a5 00
00b102b0: 00 26 a5 00 dc 48 a3 00 ec f7 a2 00 0c 1e a5 00
00b102c0: b4 29 a5 00 b0 29 a5 00 ec f7 a2 00 64 1e a5 00
00b102d0: a8 29 a5 00 a0 29 a5 00 f8 48 a3 00 f8 51 a4 00
```

43 要素の全フィールド（レコードは 9 dword: `+0x00` name char*、`+0x04..+0x20` の 8 int。`notes` = `+0x10,+0x14,+0x18,+0x1C,+0x20`）:

```text
idx VA         ptr        +04 +08 +0C  +10..+20(notes)       name
 0  0x00B102E0 0x00A5261C   0   0   1  [0,1,-1,0,0]          Idle
 1  0x00B10304 0x00A52994   0   0   1  [0,1,-1,0,0]          DynamicIdle
 2  0x00B10328 0x00A52988   0   4   0  [0,1,-1,0,0]          SpecialIdle
 3  0x00B1034C 0x00A2FA6C   0   0   1  [0,1,-1,0,0]          Forward
 4  0x00B10370 0x00A5297C   0   0   1  [0,1,-1,0,0]          Backward
 5  0x00B10394 0x00A52974   0   0   1  [0,1,-1,0,0]          Left
 6  0x00B103B8 0x00A5296C   0   0   1  [0,1,-1,0,0]          Right
 7  0x00B103DC 0x00A52960   0   0   1  [0,1,-1,0,0]          FastForward
 8  0x00B10400 0x00A52950   0   0   1  [0,1,-1,0,0]          FastBackward
 9  0x00B10424 0x00A52944   0   0   1  [0,1,-1,0,0]          FastLeft
10  0x00B10448 0x00A52938   0   0   1  [0,1,-1,0,0]          FastRight
11  0x00B1046C 0x00A52928   0   0   0  [0,1,-1,0,0]          DodgeForward
12  0x00B10490 0x00A5291C   0   0   0  [0,1,-1,0,0]          DodgeBack
13  0x00B104B4 0x00A52910   0   0   0  [0,1,-1,0,0]          DodgeLeft
14  0x00B104D8 0x00A52904   0   0   0  [0,1,-1,0,0]          DodgeRight
15  0x00B104FC 0x00A528F8   0   0   1  [0,1,-1,0,0]          TurnLeft
16  0x00B10520 0x00A528EC   0   0   1  [0,1,-1,0,0]          TurnRight
17  0x00B10544 0x00A528E4   0   3   2  [0,1,2,-1,0]          Equip
18  0x00B10568 0x00A43C10   0   3   3  [0,1,2,-1,0]          Unequip
19  0x00B1058C 0x00A528D8   0   3   7  [0,1,2,3,4]           AttackBow
20  0x00B105B0 0x00A528CC   1   3   4  [0,1,2,3,-1]          AttackLeft
21  0x00B105D4 0x00A528C0   1   3   4  [0,1,2,3,-1]          AttackRight
22  0x00B105F8 0x00A528B4   0   3   5  [0,1,2,-1,0]          AttackPower
23  0x00B1061C 0x00A528A0   0   3   5  [0,1,2,-1,0]          AttackForwardPower
24  0x00B10640 0x00A52890   0   3   5  [0,1,2,-1,0]          AttackBackPower
25  0x00B10664 0x00A52880   0   3   5  [0,1,2,-1,0]          AttackLeftPower
26  0x00B10688 0x00A5286C   0   3   5  [0,1,2,-1,0]          AttackRightPower
27  0x00B106AC 0x00A52860   0   1   1  [0,1,-1,0,0]          BlockIdle
28  0x00B106D0 0x00A52854   1   3   0  [0,1,-1,0,0]          BlockHit
29  0x00B106F4 0x00A52848   1   3   6  [0,1,2,-1,0]          BlockAttack
30  0x00B10718 0x00A52840   1   3   0  [0,1,-1,0,0]          Recoil
31  0x00B1073C 0x00A52838   1   0   0  [0,1,-1,0,0]          Stagger
32  0x00B10760 0x00A52600   1   5   0  [0,1,-1,0,0]          Death
33  0x00B10784 0x00A5282C   0   2   1  [0,1,-1,0,0]          TorchIdle
34  0x00B107A8 0x00A52820   1   1   5  [0,1,2,-1,0]          CastSelf
35  0x00B107CC 0x00A52814   1   1   5  [0,1,2,-1,0]          CastTouch
36  0x00B107F0 0x00A52808   1   1   5  [0,1,2,-1,0]          CastTarget
37  0x00B10814 0x00A527FC   1   1   5  [0,1,2,-1,0]          CastSelfAlt
38  0x00B10838 0x00A527EC   1   1   5  [0,1,2,-1,0]          CastTouchAlt
39  0x00B1085C 0x00A527DC   1   1   5  [0,1,2,-1,0]          CastTargetAlt
40  0x00B10880 0x00A527D0   0   0   0  [0,1,-1,0,0]          JumpStart
41  0x00B108A4 0x00A527C4   0   0   1  [0,1,-1,0,0]          JumpLoop
42  0x00B108C8 0x00A527B8   0   0   0  [0,1,-1,0,0]          JumpLand
```

フィールドの意味（命令根拠）:

- `+0x00` = 名前 char*（objdump 0x4722c5 `lea eax,[eax+eax*8]; mov ecx,[eax*4+0xb102e0]`、0x51b82a `mov edx,[ecx*4+0xb102e0]` で 9 dword ストライド）[確定(命令)]。
- `+0x04` = action-class flag（0/1）。非 0 は 20,21,28,29,30,31,32,34..39（Attack/BlockHit/BlockAttack/Recoil/Stagger/Death/Cast*）。`0x472100 cmp BYTE PTR [eax+0xb102e4],0`、`0x4741a9 cmp BYTE PTR [ecx*4+0xb102e4],0`、`0x65d7b0 cmp BYTE PTR [esi+0xb102e4],0` で別経路（0x65d7b0 は `FUN_00474be0` 経路、0x4741a9 は `FUN_00473d90` 経路）へ分岐 [確定(命令)]。
- `+0x08` = slot index（0..5）。`0x47457c mov edx,[ecx*4+0xb102e8]`（`FUN_00474530` の slot 既定値）、`0x477b77 mov edx,[ecx+ecx*1+0xb102e8]`（`FUN_00477b60`）で読み、`5→0, 6→3` に正規化（0x47458f `sub eax,5; je→0`、0x474594 `sub eax,1; jne→そのまま else 3`）。内訳: 5=[Death 32]、4=[SpecialIdle 2]、3=[Equip 17,Unequip 18,AttackBow 19,AttackLeft..AttackRightPower 20..26,BlockHit 28,BlockAttack 29,Recoil 30]、2=[TorchIdle 33]、1=[BlockIdle 27,CastSelf..CastTargetAlt 34..39]、0=他 28 件 [確定(命令)]。`0x5f003d cmp DWORD PTR [eax*4+0xb102e8],1` は slot1 判定 [確定(命令)]。
- `+0x0C` = category（0..7）。`0x51ac93/0x51acd5` は `{4,5,6,7}` で true / `==5` で true、`0x51aa21` で text-key 件数算出、`0x51b883/0x51b962/0x51ba63` で text-key 期待表の列に使用。カテゴリ別の内容（`0x51b490` の KF text-key 検証・`0x51b966` の loop 検証と `0xB10900` テーブルから）[確定(命令)]:

```text
cat 該当 group idx                         期待 text-key 列（0xB10900）         loop 要件
0   2,11,12,13,14,28,30,31,32,40,42        Start, End                         非loop
1   0,1,3,4,5,6,7,8,9,10,15,16,27,33,41    Start, End                         loop必須
2   17                                     Start, Attach, End                 非loop
3   18                                     Start, Detach, End                 非loop
4   20,21                                  Start, Hit, "a:", End              非loop
5   22,23,24,25,26,34,35,36,37,38,39      Start, Hit, End                    非loop
6   29                                     Start, Attack, End                 非loop
7   19                                     Start, Attach, Hold, Release, End  非loop
```

  - `0x51b490` の検証: 期待文字列 `note_table[cat + row*8]` と比較し、末尾で `(&DAT_00b102ec)[group*9]==1` なら seq の loop 状態を要求、それ以外は非 loop を要求（decompiled.c:211600-211640 付近、disasm 0x51b962 付近）[確定(命令)]。
  - `0xB10900` の text-key 期待表（5 slot × 8 cat、row stride 0x20）実測 [確定(命令)]:

```text
row\cat 0           1      2       3       4     5     6      7
0       Start       Start  Start   Start   Start Start Start  Start
1       End         End    Attach  Detach  Hit   Hit   Attack Attach
2       ""          ""     End     End     a:    End   End    Hold
3       ""          ""     ""      ""      End   ""    ""     Release
4       ""          ""     ""      ""      ""    ""    ""     End
```

- `+0x10..+0x20` = 5 dword の期待 text-key row index 列。全 43 件で「その cat の非空 row 数 k に対し `[0,1,...,k-1,-1,0,...]`」に完全一致（Python で 43/43 照合、cat ごとの k = `{0:2,1:2,2:3,3:3,4:4,5:3,6:3,7:5}`）。`0x51aa10` は `0xB10900 + cat*4` から row stride 0x20 で非空セル数を数え obj+0xC に格納、obj+0x10 に配列確保 [確定(命令)]。
- 43 表直後 `0xB108EC..0xB108FF` は 5 本の文字列ポインタ: `LowerBody(0xA3CBE8), LeftArm(0xA52784), LeftHand(0xA52778), RightArm(0xA5276C), SpecialIdle(0xA52988)`。続く `0xB10900` が上記 text-key 表 [確定(命令)]。

補助表（`0xB10290..0xB102DF` の 20 ポインタは 3 表の連結）[確定(命令)]:

```text
T_10290 (10 ptr, 0xB10290..0xB102B7)  — exe 内 xref 0 件
 idx VA         ptr        string
  0  0x00B10290 0x00A52650 Left Foot
  1  0x00B10294 0x00A52644 Right Foot
  2  0x00B10298 0x00A52634 Left Back Foot
  3  0x00B1029C 0x00A52624 Right Back Foot
  4  0x00B102A0 0x00A5261C Idle
  5  0x00B102A4 0x00A52614 Aware
  6  0x00B102A8 0x00A5260C Attack
  7  0x00B102AC 0x00A52608 Hit
  8  0x00B102B0 0x00A52600 Death
  9  0x00B102B4 0x00A348DC Weapon

T_102B8 (4 ptr, state 0..3; getter 0x51AC50 = word>>12, 0x51B490 0x51b5f0 で比較) — 参照あり
  0 0x00B102B8 0x00A2F7EC ""       1 0x00B102BC 0x00A51E0C "Sneak"
  2 0x00B102C0 0x00A529B4 "Swim"  3 0x00B102C4 0x00A529B0 "Fly"

T_102C8 (6 ptr, weapon 0..5; getter 0x51AC60 = (word>>8)&0xF, 0x51B490 0x51b650 で比較) — 参照あり
  0 0x00B102C8 0x00A2F7EC ""          1 0x00B102CC 0x00A51E64 "HandToHand"
  2 0x00B102D0 0x00A529A8 "OneHand"   3 0x00B102D4 0x00A529A0 "TwoHand"
  4 0x00B102D8 0x00A348F8 "Staff"     5 0x00B102DC 0x00A451F8 "Bow"
```

- `T_10290` は exe バイト列に `0xB10290` の即値・ポインタが 0 件（Python で `struct.pack('<I',0xb10290)` 検索 0 件、objdump に `0xb1028..0xb102b` 参照なし）。`T_102B8/T_102C8` は `0x51b5f0`/`0x51b650`（`mov edx,[esi*4+0xb102b8]` / `mov edx,[esi*4+0xb102c8]`）等で参照 [確定(命令)]。v927 の「20 名表」は 10+4+6 の連結であり、10 名表はコード未参照 [確定(命令)]。

### 2. packed word と `FUN_0051B490` の生成規則 [確定(命令)]

- getter 実体（objdump 原文）:
  - `0x51AC70: 0f b6 41 08 movzx eax,BYTE PTR [ecx+0x8]; c3 ret` → byte `[+8]` = group ID（0..42、43 表添字）。
  - `0x51AC60: 0f b7 41 08 movzx eax,WORD PTR [ecx+0x8]; c1 e8 08 shr eax,0x8; 83 e0 0f and eax,0xf; c3 ret` → `(word>>8)&0xF` = weapon 0..5（T_102C8）。
  - `0x51AC50: 0f b7 41 08 movzx eax,WORD PTR [ecx+0x8]; c1 e8 0c shr eax,0xc; c3 ret` → `word>>12` = state 0..3（T_102B8）。
  - 0x51AC70 の生バイトは obj[+8] の下位 8 bit（`movzx eax,BYTE PTR [ecx+8]`）だが、有効値は 0..42。セッター `0x51AA10: mov WORD PTR [esi+0x8],cx`（obj+8 16bit 書き込み）。
- packed word 生成: `0x51A9B0`（`FUN_0051a9b0(a,b,c)`）の命令:
  - `51a9b0: mov eax,[esp+4]; shl eax,4; add eax,[esp+8]; shl eax,8; add eax,[esp+0xc]; ret`
  - 式: `word = (a<<12) | (b<<8) | c`。`a`=state、`b`=weapon、`c`=group [確定(命令)]。
  - 計算例（Python で検算）: state=0/weapon=0/group=3 → `0x0003`、group=7 → `0x0007`、state=1(Sneak)/weapon=0/group=3 → `0x1003`、state=2(Swim)/weapon=1/group=3 → `0x2103`。getter は 3 を返す。
- `FUN_0051B490`（0x51B490）の生成規則:
  - 0x51b816-0x51b83b: `esi=0..42` で `__stricmp(*(char**)(seq+8), (&PTR_DAT_00b102e0)[i*9])` を照合し、一致 index を group ID（`iVar6`）にする。一致なしは baseline の `0xFF`。
  - 0x51b5f0: `mov edx,[esi*4+0xb102b8]`（state 0..3）を KF ファイル名から抽出した接頭辞と比較し `local_160`（state index）を得る。0x51b650: `mov edx,[esi*4+0xb102c8]`（weapon 0..5）で `local_16c` を得る。
  - 0x51b558 付近 / decompiled.c:211558: `FUN_0051ab30((state*0x10 + weapon)*0x100 + group)`（式は `(state<<12)|(weapon<<8)|group` と一致）で `TESAnimGroup` を構築。ただし `group==2`（SpecialIdle, iVar6==2）のみ `FUN_0051ab30(2)`（state/weapon 0、group 2）にする（decompiled.c:211552）。
  - KF 内 text-key 検証も同じ関数内（`0xB102EC` cat、`0xB102F0..` row index、`0xB10900` 期待表）。
- 43 表 index: **Forward = 3、FastForward = 7**（表の行 3/7: `0xB1034C` "Forward" / `0xB103DC` "FastForward"）。対になる Backward=4/FastBackward=8、Left=5/FastLeft=9、Right=6/FastRight=10 [確定(命令)]。
- フォールバック `FUN_00470D20`（0x470D20）[確定(命令)]:
  - 完全一致 packed word で seq が見つかればそれを返す。
  - 見つからない場合、weapon nibble を `3→2`（0x470dd0 `and edx,0xf2ff; or 0x200`）、`4→3`（0x470da0 `and eax,0xf3ff; or 0x300`）、`5→2`、nibble 0 クリア（0x470e10）の順で再試行。
  - group が Fast 系 7..10 なら `0x470e4a jmp [eax*4+0x470f24]` で `7→3, 8→4, 9→5, 10→6`（各 `and ebx,0xff07|3..6`）に落として再帰（0x470e51-0x470e78）。state nibble 0 クリア（0x470ecb `and ebx,0xff00`）も行う。
  - 実例: `FastForward=7` の KF が無い場合 `Forward=3` に落ちる。逆（Forward→FastForward）はしない。

### 3. 移動グループ選択（Forward / FastForward 等）と 13 サイト分類 [確定(命令)]

#### 3-A. 選択関数本体: `FUN_005FCAB0`（Actor 側のアニメーション状態更新）+ `FUN_00476D10`（AnimController 更新）

- フラグ取得元と分岐（disasm 0x5fdbf7-0x5fdce9 の原文抜粋）:

```text
5fdc06: 8b 4e 58            mov ecx,[esi+0x58]          ; actor+0x58 = AI/process オブジェクト
5fdc09: 8b 01               mov eax,[ecx]
5fdc0b: 8b 90 c0 02 00 00   mov edx,[eax+0x2c0]         ; get movement flags (uint)
5fdc11: ff d2               call edx
5fdc13: 0f b7 d8            movzx ebx,ax
5fdc16: f7 c3 00 08 00 00   test ebx,0x800              ; state: 0x800 -> [esp+0x28]=2 (Swim)
5fdc1e: ...                 mov DWORD [esp+0x28],2
5fdc28: f7 c3 00 20 00 00   test ebx,0x2000             ; 0x2000 -> 3 (Fly)
5fdc30: ...                 mov DWORD [esp+0x28],3
5fdc3a: f7 c3 00 04 00 00   test ebx,0x400              ; 0x400 -> 1 (Sneak)
5fdc42: ...                 mov DWORD [esp+0x28],1
```

```text
5fdcd8: f6 c3 0f            test bl,0xf                 ; 方向ビットが無い
5fdcdf: ...                 ; (0 なら 0x5fddc9 へ)
5fdce9: f7 c3 00 02 00 00   test ebx,0x200              ; 0x200 = fast/run
5fdcef: 74 60               je 0x5fdd51                 ; 0 -> slow 3..6
5fdcf1: f6 c3 01            test bl,0x1                 ; fast direction
5fdcf4: 74 07               je 0x5fdcfd
5fdcf6: bd 07 00 00 00      mov ebp,0x7                 ; FastForward
5fdcfd: f6 c3 02            test bl,0x2
5fdd02: bd 08 00 00 00      mov ebp,0x8                 ; FastBackward
5fdd09: f6 c3 04            test bl,0x4
5fdd0e: bd 09 00 00 00      mov ebp,0x9                 ; FastLeft
5fdd15: f6 c3 08            test bl,0x8
5fdd1a: bd 0a 00 00 00      mov ebp,0xa                 ; FastRight
```

```text
5fdd51: f7 c3 00 ff 00 00   test ebx,0xff00
5fdd57: 0f 84 86 00 00 00   je 0x5fdde3
5fdd5d: f6 c3 01            test bl,0x1
5fdd62: bd 03 00 00 00      mov ebp,0x3                 ; Forward
5fdd78: f6 c3 02            test bl,0x2
5fdd7d: bd 04 00 00 00      mov ebp,0x4                 ; Backward
5fdd93: f6 c3 04            test bl,0x4
5fdd98: bd 05 00 00 00      mov ebp,0x5                 ; Left
5fddae: f6 c3 08            test bl,0x8
5fddb3: bd 06 00 00 00      mov ebp,0x6                 ; Right
```

- 方向ビット 0 のとき（0x5fddc9）: `test bl,0x10` → `ebp=0x0f`（15 TurnLeft）、`test bl,0x20` → `ebp=0x10`（16 TurnRight）、どちらも 0 なら `ebp` は初期値 0 のまま（Idle=0）[確定(命令)]。
- state/weapon/group の合成と解決（0x5fde33-0x5fde64）:
  - `push 0; push ebp(group); push edx([esp+0x30]=weapon); push eax([esp+0x28]=state); call 0x51a9b0` → packed word。
  - `call 0x470d20` でフォールバック解決 → `ax` を `FUN_0051aa00` で group ID 抽出。`iVar11=low byte`。
  - 現在 slot の group と異なり（`0x5fdea3` で `*(&DAT_00b102e8 + group*0x24)` slot → `FUN_00470720` で現 group 取得）、seq が存在すれば `0x5fe0ea call 0x477b60(uVar4,1,0xffffffff)` で再生、`0x5fe106/0x5fe124 mov eax,[edx+0x3a4]; call eax` で Actor 仮想メソッド呼び出し（disasm 0x5fe0e3-0x5fe0ea, 0x5fe124-0x5fe12c）[確定(命令)]。
- 速度値（`FUN_005e3590` slow / `FUN_005e3750` fast）はグループ決定後の再生スケール `[ebx+0xbc]` に保存される（例: 0x5fdd35 call 0x5e3590 → 0x5fdd3a `fstp [esp+0x20]`、0x5fdd43 call 0x5e3750、0x5fdf90 `fstp [ebx+0xbc]`）。**グループ選択自体は実数速度の比較ではなく入力フラグ（bit0..3, 0x10, 0x20, 0x200）で決まる** [確定(命令)]。
- 速度関数と GMST:
  - GMST `fMoveCharWalkMin` (EDID `0xb373f0`, 既定 `0xA430CC`=float 90.0, ESM 実値 `0x42b40000`=90.0)、`fMoveCharWalkMax` (`0xb373f8`, 既定 `0xA59CB8`=float 130.0, ESM 実値 `0x43020000`=130.0)。登録: 0x9eacba `push 0xa59c90 ("fMoveCharWalkMin"); mov ecx,0xb373f0; call 0x41bae0`、0x9eacea `push 0xa59ca4 ("fMoveCharWalkMax"); mov ecx,0xb373f8; call 0x41bae0`。
  - `0x547C00` は `0x547c49 fld DWORD PTR ds:0xb373f8` / `0x547c4f fld DWORD PTR ds:0xb373f0`（slow path 0x547c79/0x547c83 も同様）で WalkMin/Max から補間し、`0x547cd1` で係数（0x547cdc `fld ds:0xb37428` 等）を掛けて返す。`FUN_005e3590` は `0x5e364a call 0x547c00`（slow）経由、`FUN_005e3750` は `0x5e3824 call 0x547d00`（fast）経由で `0x547d00`/`0x547dd0` も `0x547c00` を呼ぶ（0x547d22 / 0x547def）。
  - 速度はグループ固有多寡係数 `FUN_00472330`（0x472330）で正規化される（0x5fdf70/0x5fe048 で `FUN_00472330` を group に対し呼ぶ）。`FUN_00472330` は前掲 `0x4723a0` で group 3..16 のときだけ速度倍率を返す [確定(命令)]。

速度→ group 対応（`FUN_005FCAB0` 0x5fdcd8-0x5fddc3 の実測）[確定(命令)]:

```text
状態（フラグ）                          選択 group
direction 0xf==0, bit0x10=1             0x0F TurnLeft (15)
direction 0xf==0, bit0x10=0, bit0x20=1  0x10 TurnRight (16)
direction 0xf==0, turn なし             (更新なし/既定 0 = Idle)
bit0x200=0, bit0=1 (歩き/前)            3 Forward
bit0x200=0, bit1=1 (後)                 4 Backward
bit0x200=0, bit2=1 (左)                 5 Left
bit0x200=0, bit3=1 (右)                 6 Right
bit0x200=1, bit0=1 (走り/前)            7 FastForward
bit0x200=1, bit1=1 (走り/後)            8 FastBackward
bit0x200=1, bit2=1 (走り/左)            9 FastLeft
bit0x200=1, bit3=1 (走り/右)            10 FastRight
```

- 速度 0（direction/turn フラグなし）では `ebp` は 0 のまま → packed word の group 0 = **Idle**。実数 speed の大小で 3↔7 が切り替わる分岐は存在しない。Forward(3) と FastForward(7) の差は `test ebx,0x200`（0x5fdce9）のみ。式: `packed = (state<<12) | (weapon<<8) | group`、例 state=2(Swim), weapon=1 の Forward = `0x2103`、FastForward = `0x2107`（getter 0x51AC70 は 3 / 7）。
- `FUN_00476D10`（AnimController 更新, 0x476D10）も同じフラグ源 `actor+0x58 -> vtable+0x2c0` を読み（0x4775ab-0x4775bc `movzx ebx,ax`、decompiled.c:95286）、0x4775cd `test bl,0xf`、0x47760f `test ebx,0x200`、0x47761c/0x477628/0x477634/0x477640 の direction bit から 3..10 を計算し（slow 0x47764c-0x477680、fast 0x47760f-0x477648）、0x4775db/0x47768b `call 0x51ac70` で現在グループと比較して root-motion 用の現在/期待グループの velocity を計算する（decompiled.c:95300-95358。0x47774f `call 0x5e5690` は期待グループの velocity 取得）。グループ再生は上記 `FUN_005FCAB0` 側の `FUN_00477B60` が行う [確定(命令)]。

#### 3-B. v927 の実行時 13 サイト全分類 [確定(命令)]

全 29 呼出（`call 0x51ac70`）のうち実行時分岐は 13 サイト。他 16 はアニメーションロード/保存/検証/UI 補助（0x43beb0 内 2, 0x472030 内 2, 0x4723a0 内 2, 0x472c40 内 1, 0x474070 内 3, 0x474e90 内 3, 0x476380 内 1, 0x476d10 内 2）。

```text
サイト VA    関数           グループ判定・状態                                      選択/結果
0x5ec1ad     FUN_005ec180   group-0x28 <3（40,41,42: JumpStart/Loop/Land）→ 1       ジャンプグループ判定（+ FUN_0088d370()==2 も 1）
0x5f0020     FUN_005effd0   state6 & param_2==2 & param_3!=0: group==0x1d(29)       BlockAttack 判定
0x5f0035     FUN_005effd0   state6 & param_3!=0: 43表[+0x08]==1                    slot1（BlockIdle 27 / Cast 34..39）判定
0x5f4409     FUN_005f43e0   group∈{0x14,0x15,0x16,0x22..0x27}                       AttackLeft/Right/Power(20..22)・Cast(34..39) 分岐
0x5fcc15     FUN_005fcab0   state(case2) & 43表[+0x08]==1（slot1）                 slot1 の Block/Cast 分岐
0x5fd7c9     FUN_005fcab0   group==0x29（41 JumpLoop）                             ジャンプ状態処理（FUN_005effd0(-1,0)）
0x5fd896     FUN_005fcab0   group==0x2a（42 JumpLand）& flags&0xf!=0               JumpLand 分岐
0x5fd990     FUN_005fcab0   group==0x29（41 JumpLoop）                             ジャンプ遷移
0x5fd9af     FUN_005fcab0   group==0x28（40 JumpStart）                            ジャンプ遷移
0x5fd9bc     FUN_005fcab0   group==0x29（41 JumpLoop）                             ジャンプ状態遷移
0x5fe239     FUN_005fcab0   group==0x21（33 TorchIdle）& player条件                 TorchIdle の slot2 クリア
0x634d4b     FUN_00634d10   state∈{2,4,5} & [this+0x17c]!=0 & group∈{0x22..0x27}     CastSelf..CastTargetAlt(34..39) 判定
0x63d054     FUN_0063cfb0   [this+0x17c]!=0 & group==0x20（32 Death）               Death 時間比較・死亡処理
```

### 4. IDLE ANAM の low7・bit7 と IDLE+0x38 既定値 4 [確定(命令)]

- IDLE ローダ `FUN_00520970 @ 0x520970` は `ANAM` 1B を `FUN_00450c20(param_1+0xe,1)`（obj+0x38）へ格納（decompiled.c:215436）。コンストラクタ `FUN_005201e0 @ 0x5201e0` は `*(undefined1*)(param_1+0x38)=4`、`FUN_00520290` も同様に既定 4。
- getter 実体:
  - `0x520200: 0f b6 41 38 movzx eax,BYTE PTR [ecx+0x38]; 83 e0 7f and eax,0x7f; ret` → low7。
  - `0x520210: 8a 41 38 mov al,BYTE PTR [ecx+0x38]; c0 e8 07 shr al,0x7; ret` → bit7（0/1）。
  - `0x520220: 8b 41 18 mov eax,[ecx+0x18]; ... call 0x983fd0`（`_strrchr(path,'.')` 相当）→ `0x98262d` で `0xA3CB20`（".kf"）と比較 → 末尾 `.kf` なら 1。
- ESM 実測 ANAM 分布（`v927_idle_dump.txt`、650 件）[部分確定]: `0x04`=460, `0x05`=155, `0x00`=7, `0x06`=3, `0x03`=3, `0x84`=20, `0x83`=1, `0x85`=1。low7 は 0..6 のみ。
- **low7 は 10 名表の文字列 index ではなく、AnimController の 5 スロット番号（0..4 + alias 5/6）として使われる** [確定(命令)]:
  - `FUN_00477DB0 @ 0x477db0` で low7 は `FUN_00474C50` の arg2 に渡され、オブジェクト `+0xC` に保存（`0x477df2..0x477e13`、FUN_00474c50 内 `mov [esi+0xc],ecx` = decompiled.c:93190 付近）。low7 が 0 または 5 のときは追加 param を 3 に上書き（`0x477dd9..0x477de6` `cmp edi,0x5; mov esi,0x3`）。
  - `FUN_00476380 @ 0x476380`: `0x4763c2 mov eax,[eax+0xc]`（low7）を push、`0x4763c5 mov ecx,[edi+0x8]`（ロード済み seq の TESAnimGroup）で `call 0x51ac70` → group ID を取得、`0x4763ce push groupID; call 0x476260`（`FUN_00476260(groupID, slot=low7)`、ret 8）。
  - `FUN_00476260 @ 0x476260`: [esp+0x10] の第 2 引数（low7）を `push` し `FUN_00474530(seq, groupID, slot)` へ（0x476291 `mov ecx,[esp+0x10]`→0x476295 push、0x47629a call）。`FUN_00474530` は `0x47458f sub eax,0x5; je→0`、`0x474594 sub eax,0x1; jne→... else 3` で **slot 5→0、6→3、他はそのまま**（0x4745a3）。スロット配列 +0x3c(group ID)/+0x48/+0xa0(seq) の index になる。
  - `FUN_00475300 @ 0x475300` も pending オブジェクト +0xC を読み `0x47533a sub edx,5; je→0x47534b(0)`、`0x47533f sub edx,1; jne→... mov ecx,3` で同じ 5→0, 6→3 正規化。
  - ESM 値の帰着: low7=0/5 → slot0、1→slot1、2→slot2、3/6 → slot3、4 → slot4。実例: ANAM=0x00 `NormalChair`（MODL `DynamicIdle_Sit.kf`）は slot0、既定 0x04 `EscortWaitingWave` は slot4、0x84 `BedSleepIdles` の子 0x05 `BedStirInSleep01` は slot0、0x03 `StandAround01` は slot3。
  - `T_10290` 10 名表（Left Foot..Weapon）は exe 未参照であり、low7 の意味付けには使われていない [確定(命令)]。low7 の 0..6 がこの 10 名とどう対応するかは未確認 [未確認]。
- bit7 の実運用:
  - `FUN_005206b0 @ 0x5206b0`（IDLE 候補探索）: 条件 `FUN_0056a950(param_2,param_3)` が真なら、`0x5206e4 test BYTE PTR [edi+0x38],0x80; jne 0x5206f5`（bit7 が立っていれば自分自身を候補 `iVar5=edi` にする）または `0x5206ec call 0x520220`（MODL が `.kf` なら候補にする）。その後 `edi+0x3c` の子リストを再帰探索し、非 0 の子結果があれば子を優先返却、無ければ候補を返す（decompiled.c:215100-215127）。
  - `FUN_00521450 @ 0x521450` の最終ゲート: 0x521543 `mov ecx,edi; call 0x520210`（候補の bit7）、bit7!=0 なら 0x52154e `mov ecx,edi; call 0x520220`（`.kf` か）、`0x521555 test al,al; jne 0x52155d`（.kf なら候補を返す）、そうでなければ `0x521559 xor eax,eax` で **破棄（0 返却）** [確定(命令)]。
  - 0x84 ディレクトリ MODL の実運用（ESM ツリー実測）[部分確定]: `0x84` レコードはディレクトリ MODL の容器が多く、`FUN_005206b0` の子再帰で `.kf` 子（ANAM=04/05/00 等、bit7=0）が返るため 0x521450 の最終ゲートを通過する。例: `0x0009D9E5 BedSleepIdles`(ANAM=84, MODL `Characters\_Male\IdleAnims`) → 子 `0x0008C836 MS05nightmareidle`(ANAM=05, `...\Bed_Nightmare.kf`) / `0x0009D9E6` / `0x0009D9E7`。`0x00022423 SittingAndSleeping`(84, dir) → 子 `0x00022424 Sitting` → 孫 `0x0002B794 NormalChair`(ANAM=00, `DynamicIdle_Sit.kf`) 等。
  - ただし 0x84 で **.kf の子孫を持たない葉** 4 件は、もし `0x5206b0` がそのレコードを返せば 0x521450 の最終ゲートで 0 になる: `0x000868A2 TalkMenuMode`、`0x0007B7ED Swim`(Bear)、`0x0006E2D4 SwimIdle`(Dog)、`0x0003E44E DogCombatAnims`（ESM 実測、PARENT=0 子なし）。bit7 は「自分を候補に載せる」だけで、`.kf` でないディレクトリ MODL を再生可能にはしない。これら 4 件の別経路利用有無は未確認 [未確認]。
  - bit7 の対比（同一ディレクトリ MODL）: `0x00022424 Sitting`(ANAM=04, bit7=0, `Characters\_Male\IdleAnims`) は `0x5206e4` の条件が偽・`0x520220` も 0 → 自分を候補にできず子のみに委ねる。`0x00022423 SittingAndSleeping`(ANAM=84, bit7=1, 同ディレクトリ) は自分を候補にできるが、子が返らなければ final gate で破棄される。`0x0000AA62 CharactersMaleIdleAnimsIdleGuardCheckScabbard`(ANAM=84, MODL `...\IdleGuardCheckScabbard.kf`) は bit7=1 でも `.kf` なので final gate を通る [確定(命令)]。
  - 既定値 4 の意味: `IDLE+0x38=4` は low7=4（bit7=0）で、ANAM タグ欠落時も 4 になる。`0x520200` は 0x04 を返し、スロットは slot4（`SpecialIdle` スロット, 43 表 index 2 が +0x08=4）になる。既定が 4 である理由は「通常 IDLE の SpecialIdle スロット」[部分確定]。実例 ANAM=0x04 460 件、うち `EscortWaitingWave` 等。

### 5. KF ControlledBlock Priority → blend unit priority [部分確定 / 未確認]

- unit 追加関数 `FUN_006CC5C0 @ 0x6cc5c0`: unit = `param_1[5] + idx*0x18`（`0x6cc5c0` 内 `lea`/`imul`、decompiled.c:500920-500996）。書き込み:
  - `[unit+0x0] = param_2`（interp ポインタ）
  - `[unit+0x4] = param_3`（weight float）
  - `[unit+0xC] = (char)param_4`（priority byte）
  - `[unit+0x10] = param_5`（ease）
  - 0x6cc5c0 は `piVar1[3] = param_4` で byte を priority 相当位置に保存 [確定(命令)]。
- `0x6CC6E0`（解除）、`0x6CC3A0`/`0x6CD0F0`（正規化）は v927 の通り。`FUN_006CE540` が `FUN_006CC5C0(param_2,param_3,param_4,param_5)` を呼ぶ（decompiled.c:502569）が、`param_4`（priority）が KF ControlledBlock の Priority byte（0x1b490 で読む KF ブロックの +?）から来る経路は間接呼出（NiBlendInterpolator vtable 経由）で、本レーンの範囲では呼出元を特定できなかった [未確認]。v927 の測定値（idle.kf=20, bowattack.kf=25/55/95, sneakidle.kf=28/20/55, forward_sheogorath=39, forward_wolf=30/255）と unit priority byte の写像は未確定。

## 陰性対照

### A. 43 要素の先頭 3（0..2）と末尾 3（40..42）の生バイト手読み [確定(命令)]

コマンド: `python3 /tmp/opencode/v945_pe.py hex 0xB102E0 0x24` 等（下記 bytes は PE raw offset `0x70EEE0` から読み出し、Python `hex()` で各レコード 0x24 B）。

```text
idx 0  VA 0xB102E0  raw = 1c26a500 00000000 00000000 01000000 00000000 01000000 ffffffff 00000000 00000000
       手読み: name ptr=0xA5261C -> "Idle"; +04=0; +08=0; +0C=1; +10=0; +14=1; +18=-1; +1C=0; +20=0
idx 1  VA 0xB10304  raw = 9429a500 00000000 00000000 01000000 00000000 01000000 ffffffff 00000000 00000000
       手読み: name ptr=0xA52994 -> "DynamicIdle"; +04=0; +08=0; +0C=1; +10=0; +14=1; +18=-1; +1C=0; +20=0
idx 2  VA 0xB10328  raw = 8829a500 00000000 04000000 00000000 00000000 01000000 ffffffff 00000000 00000000
       手読み: name ptr=0xA52988 -> "SpecialIdle"; +04=0; +08=4; +0C=0; +10=0; +14=1; +18=-1; +1C=0; +20=0
idx 40 VA 0xB10880  raw = d027a500 00000000 00000000 00000000 00000000 01000000 ffffffff 00000000 00000000
       手読み: name ptr=0xA527D0 -> "JumpStart"; +04=0; +08=0; +0C=0; +10=0; +14=1; +18=-1; +1C=0; +20=0
idx 41 VA 0xB108A4  raw = c427a500 00000000 00000000 01000000 00000000 01000000 ffffffff 00000000 00000000
       手読み: name ptr=0xA527C4 -> "JumpLoop"; +04=0; +08=0; +0C=1; +10=0; +14=1; +18=-1; +1C=0; +20=0
idx 42 VA 0xB108C8  raw = b827a500 00000000 00000000 00000000 00000000 01000000 ffffffff 00000000 00000000
       手読み: name ptr=0xA527B8 -> "JumpLand"; +04=0; +08=0; +0C=0; +10=0; +14=1; +18=-1; +1C=0; +20=0
```

上記 6 件は上記 43 行表（idx 0,1,2,40,41,42）の全フィールドと一致。

### B. Forward と FastForward の対比（速度しきい値なし・フラグ式）[確定(命令)]

`FUN_005FCAB0` の disasm 実測（上記 3-A）:
- 同じ direction bit0 で `ebx & 0x200 == 0` → `mov ebp,3`（Forward）、`ebx & 0x200 != 0` → `mov ebp,7`（FastForward）。差は `test ebx,0x200`（0x5fdce9）のみ。実数速度の比較命令はこの分岐に存在しない。
- 式: `packed = (state<<12)|(weapon<<8)|group`。例 state=2(Swim), weapon=1(OneHand): Forward `0x2103`（getter 0x51AC70=3, 0x51AC60=1, 0x51AC50=2）、FastForward `0x2107`（同 7,1,2）。FastForward の KF が無い場合 `FUN_00470D20` が `0x470e51 and ebx,0xff03; or ebx,3` で Forward(3) にフォールバックする。
- 速度 0（direction bit0..3=0, turn bit0x10/0x20=0）では group=0 Idle。歩き（bit0=1, 0x200=0）→3、走り（bit0=1, 0x200=1）→7。再生速度側は `FUN_005e3590`（slow: 0x5e364a call 0x547c00）と `FUN_005e3750`（fast: 0x5e3824 call 0x547d00）で別系統、`0x547c00` は GMST `fMoveCharWalkMin(0xb373f0)`/`fMoveCharWalkMax(0xb373f8)` を読む（0x547c49/0x547c4f）。ESM 実値は WalkMin=90.0, WalkMax=130.0。

### C. IDLE ANAM low7=0 と low7=4（既定）の対比、bit7 の有無 [確定(命令)]

- low7=0 `0x0002B794 NormalChair`（ANAM=00, MODL `DynamicIdle_Sit.kf`）: `0x520200` が 0 を返し、`0x476380` → `0x476260` → `0x474530` の slot 正規化で slot0（+0x3c の group 配列 index 0）に再生される。
- low7=4（既定）`0x000274C9 EscortWaitingWave`（ANAM=04, MODL `...\FollowMe.kf`）: `0x520200` が 4 を返し slot4（index 4）に再生される。既定 4 はコンストラクタ 0x5201e0 `mov BYTE PTR [param_1+0x38],4`。
- bit7 の有無: `0x00022423 SittingAndSleeping`(ANAM=84, dir) は `0x5206e4 test [edi+0x38],0x80` が成立し自分を候補にできるが、子 `0x0002B794` 等の `.kf` が返る場合は子が優先。`0x00022424 Sitting`(ANAM=04, 同じ dir MODL) は bit7=0 なので `0x5206e4` 不成立・`0x520220` も 0 で自分は候補にならず、子の `.kf` のみが返る。どちらも final gate 0x521543/0x52154e を通過するのは `.kf` 子が返った場合。`.kf` でない 0x84 葉（例 `0x0007B7ED Swim`）は `0x521559 xor eax,eax` で 0 返却になる。

## 判定

- 条件1（43 要素全列挙・補助表）: `0xB102E0` の 43×0x24 全行を名前ポインタ・8 int 全フィールド付きで列挙。`T_10290`(10)/`T_102B8`(4)/`T_102C8`(6) を全列挙。field +04/+08/+0C/+10..+20 の意味を命令で確認。PASS（[確定(命令)]）。ただし v927 の「20 名表」は 3 表の連結であり、10 名表 `0xB10290` は exe 未参照（[確定(命令)]）。
- 条件2（packed word / 生成規則 / Forward・FastForward）: getter 3 本の命令、`0x51A9B0` の式、`0x51B490` の seq 名照合 + state/weapon 接頭辞 + SpecialIdle 例外、`0x470D20` のフォールバックを確認。Forward=3、FastForward=7（Backward=4/FastBackward=8, Left=5/FastLeft=9, Right=6/FastRight=10）。PASS（[確定(命令)]）。
- 条件3（速度→グループ選択と 13 サイト）: `FUN_005FCAB0` の flags（`[actor+0x58]->+0x2c0`）分岐で direction bit0..3 × bit0x200 から group 3..10 を選び、`0x51A9B0` pack → `0x470D20` resolve → `0x477B60` 再生 → actor vtable `+0x3a4` 通知を確認。13 サイト全分類。実数速度しきい値はなく、bit0x200（fast/run）で Forward(3)↔FastForward(7) が切り替わる。PASS（[確定(命令)]）。
- 条件4（IDLE ANAM low7/bit7）: `0x520200`（low7）、`0x520210`（bit7）、`0x520220`（.kf 判定）を実読。low7 は 10 名表 index ではなく 5 スロット番号（5→0, 6→3）として `0x477DB0`→`0x474C50`→`0x476380`→`0x476260`→`0x474530` で使用。既定 4 は slot4。bit7 は `0x5206B0` の候補許可、`0x521450` の最終ゲートで bit7&&!\.kf を破棄。PASS（[確定(命令)] + [部分確定]）。low7 0..6 と `T_10290` の文字列対応は未確認。
- 条件5（KF Priority→blend unit priority）: unit 追加関数 `0x6CC5C0` が `param_4` を unit+0xC priority byte に書くことは確認。KF ControlledBlock Priority byte から `param_4` までの写像は未確認。部分 PASS（[確定(命令)] + [未確認]）。
- 陰性対照A（先頭3・末尾3の生バイト）: PASS（[確定(命令)]）。
- 陰性対照B（Forward/FastForward 対比・速度式）: PASS（[確定(命令)]）。
- 陰性対照C（IDLE low7 0/4・bit7 対比）: PASS（[確定(命令)]）。

## 未確認

- `T_10290` 10 名表（Left Foot..Weapon）と IDLE ANAM low7（0..6）の意味対応。exe からの参照が 0 件のため、テーブルが死データか別ローダ/エディタ用か不明。
- 0x84 ディレクトリ MODL の葉 4 件（`TalkMenuMode`, `Swim`(Bear), `SwimIdle`(Dog), `DogCombatAnims`）が `0x521450` の最終ゲートで 0 になることの実機/実行時確認。別経路（ディレクトリ既定 Idle.KF 等）で使われるかは未確認。
- KF ControlledBlock `Priority` byte から blend unit priority（`0x6CC5C0` の param_4）までの呼出元経路（NiBlendInterpolator vtable 経由の間接呼出）は未追跡。
- 実機（端末/adb）での Forward/FastForward 切替、IDLE 候補選択、ブレンド優先度の実測は禁止事項のため未実施。

## 次

- 0x84 葉 4 件の利用経路（`0x5206B0` を呼ぶ他サイト、または IDLE デフォルト解決の 0x5216A0 等）を追う。
- `0x6CC5C0` の param_4 priority の呼出元（vtable 経由）を追い、KF ControlledBlock Priority との一致を確認する。
- `T_10290` 10 名表の出所（別データ/未使用/エディタ用）を確認する。

## 停止条件

**該当なし。** 禁止編集（`app/`・`rust/`・`docs/`）なし、端末/adb 不使用、commit なし。出力は `tmp/re/v945_anim_groups.md` と `/tmp/opencode/v945_*` のみ。
