id: v1012
title: v1012 — #288 残段の実命令確定: S2(si.ctl 更新)・S6(EGT テクスチャ)・S7(TRI Md/Ms)・RACE head[1..8] のメッシュ参照
claim: v1007 のスコープ外（S2 / S6 / S7 / head[1..8]）を実命令と実データで確定。head[0..8] は RACE head セクションの INDX+MODL を引くメッシュ参照で、手続き生成は容器 BSFaceGenNiNodeBiped/Skinned と名前・アタッチのみ。head[1..8] は MODL を `Meshes\%s` に結合してロードし、slot0..2 は .egt/.tri/.egm、slot3..6 は .tri/.egm、slot7..8 は FUN_005547f0 で目モデルをロードする。S2 は UI 値・selector/control と si.ctl group0/2 行・RACE PNAM(+0xa0)/UNAM(+0xa4) clamp から係数ブロックを更新し、Shape は 0x558840 へ BlockB を渡して EGM 増分を適用、Tone は 0x5c7800→0x5551c0 で S6 を再構築する。S6 は FGTS x_2 と EGT（3 チャンネル平面、face 経路は先頭 30 モードのみ）を int32 累積→/65536→RGBA8（clamp -255..255、floor、*0.5、trunc）でテクスチャ化し、head[0] ICON から `Textures\%s%c%d.dds` を解決する。S7 は TRI Md/Ms と animData C 配列（13/17/16/1）を 0x55d4c0→0x54c090→0x55d1b0→0x55a3b0/0x55a800 で毎フレーム適用し、EGM/EGT は読まない。停止条件は該当なし。
status: confirmed
kind: 確定
targets: 0x52bc50, 0x52bd00, 0x52d89a, 0x52d8a3, 0x52da07, 0x52da1a, 0x52dd8c, 0x52dd9f, 0x52ddc5, 0x52de36, 0x52de4b, 0x52ded0, 0x52df6f, 0x52dfd8, 0x52e04f, 0x52e069, 0x52e076, 0x553140, 0x5531f3, 0x5539e0, 0x553b30, 0x553bb0, 0x553d66, 0x554260, 0x5547f0, 0x554ac8, 0x554efc, 0x554f56, 0x5551c0, 0x555430, 0x555457, 0x555491, 0x55551b, 0x555547, 0x555570, 0x555a80, 0x555b40, 0x555c17, 0x555c2c, 0x555c42, 0x555c6c, 0x555c81, 0x555cc2, 0x555eed, 0x555f4f, 0x556199, 0x5561fc, 0x55622d, 0x556300, 0x556320, 0x557bb0, 0x557e60, 0x551a00, 0x54a3e0, 0x54bec0, 0x54bf10, 0x54bf70, 0x54bfe0, 0x54c090, 0x54caf0, 0x54da40, 0x55a3b0, 0x55a800, 0x55c850, 0x55c900, 0x55caa0, 0x55cb50, 0x55d1b0, 0x55d3ae, 0x55d3c3, 0x55d3cf, 0x55d3db, 0x55d4c0, 0x55d63b, 0x55d64f, 0x55d85f, 0x559330, 0x5595e3, 0x559605, 0x55960f, 0x559720, 0x559870, 0x5598a0, 0x5c6390, 0x5c65c0, 0x5c6741, 0x5c7800, 0x5c7ae1, 0x5c7b04, 0x5c9ab0, 0x5c9b2b, 0x5c9b67, 0x6efa20, 0x6efbd0, 0x6efc58, 0x6efc92, 0x6efd2b, 0x6f4b50, 0x404f70, 0x9828c0
evidence: 確定(命令), 確定(データ), 確定(ソース), 部分確定, 推定, 未確定
created: 2026-12-19
split: none

# v1012 — #288 残段の実命令確定（S2 / S6 / S7 / RACE head[1..8]）

計測日: 2026-12-19。read-only 解析。`app/`・`rust/` は編集していない。commit なし。
対象 EXE: `/mnt/d/re/Oblivion.exe`（1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）。
入力正典（再導出しない）: `tmp/re/v1002_facegen_remaining.md`、`tmp/re/v1004_facegen_residual_ab.md`、`tmp/re/v1007_288_design.md`、`tmp/re/v942_facegen_apply.md`、`tmp/re/v937_si_ctl.md`、`tmp/re/v938_egm_targets.md`、`tmp/re/v980_facegen_struct_s1.md`、`tmp/re/v669_race_dnam.md`、`docs/evidence/288/filename_rule.md`、`docs/evidence/295/facegen_arrays.md`。
記号: `[確定(命令)]` = 実命令/逆コンパイル、`[確定(データ)]` = ESM/BSA 実測、`[確定(ソース)]` = app ソース読取、`[部分確定]`、`[推定]`、`[未確定]`。
probe / 中間物（repo 外）: `/tmp/opencode/v1012_dis.py`、`/tmp/opencode/v1012_esm.py`、`/tmp/opencode/v1012_bsa.py` とその抽出結果。ESM 対象は `Oblivion.esm`、BSA は `Oblivion - Meshes.bsa` / `Oblivion - Misc.bsa`。

---

## 1. v1007 スコープ外段の確定（S2 / S6 / S7 / head[1..8]）

```text
段          入力                                  出力                                        担当アドレス（実命令）
----------  ------------------------------------  ------------------------------------------  ------------------------------------------------------------
S2          UI 値 u0(0..1, 0xfae)、selector(0xfb6)、 係数ブロック x_0/x_2 更新（x_1 は不変）、     tick 0x5c9ab0: 0x5c9b17 read 0xfb4,
            0xfb4, si.ctl group0/1/2 行、           BlockB=BlockA-BlockC を NPC ブロックへ加算、 0x5c9b2b call 0x5c6390, 0x5c9b67 call 0x5c7800
            RACE PNAM(+0xa0)/UNAM(+0xa4) clamp、    Shape: EGM 増分を 0x558840 へ、              0x5c65c0 call 0x5539e0,
            S1 の RACE+NPC 初期ブロック             Tone: 0x5c7800→0x5551c0 で S6 を再構築      0x5c6741 call 0x558840,
            (UI 値は S0/S1 の既存値。TRI は読まない)                                             Tone 再構築 0x5c7ae1/0x5c7b04 call 0x5551c0
                                                                                          （既存: v942 §2, v937。S1 和は 0x552990）
S6          x_2 = FGTS cell2 50 f32（S1/S2）、        幅×高さの RGBA8 テクスチャ 1 枚             EGT holder 0x557bb0→0x6efa20（loader）,
            EGT ファイル（FREGT003、50 モード）、    （FUN_00554da40 が生成、FUN_00557e60 が返す） 適用 0x557e60, 出力生成 0x54da40,
            head[0] ICON から作る顔 DDS パス、        顔 DDS ベーステクスチャ（0x551a00）は別に    call 0x555491/0x55551b→0x555547..0x555570,
            gender (+0x70) と age 整数                ロードし head モデルへ付与                   0x555457 call 0x551a00
            (EGM/TRI は読まない)
S7          TRI の Md/Ms 表と K 追加頂点、            メッシュ CPU 頂点（表情・瞬き・修飾・音素・   0x55d4c0→0x55d63b/0x55d64f call 0x54c090,
            animData C 配列 13/17/16/1 float、         custom を加算/線形補間した V 頂点）→ S5     0x55d85f call 0x55d1b0,
            S3/S4 が作ったメッシュ頂点バッファ          （EGM/EGT は読まない）                       0x55d3ae/c3/cf/db → 0x55c850/0x55c900/0x55caa0/0x55cb50
            (EGM/EGT は読まない)                                                              → Md 0x55a3b0 / Ms 0x55a800（v942/v1002）
head[1..8]  RACE head section NAM0..NAM1 の        FaceGenEars/Mouth/TeethLower/TeethUpper/      RACE load: 0x52d89a/0x52d8a3, 0x52de36 INDX,
            INDX 1..8 + MODL(+ICON)、              Tongue/EyeLeft/EyeRight の NIF モデル        0x52dd9f ICON→+0x1b8, 0x52ddc5 MODL→+0xe0,
            slot 別サイドカー (.egt/.tri/.egm)      を BSFaceGenNiNodeBiped/Skinned へアタッチ     attach: 0x555a80 loop 0..8 (0x556199),
            (手続き生成ではない。§2 で確定)          （各モデルに自身の EGM/TRI もロード）         slot0..2: 0x555c81/98/a8, slot3..6: 0x555cc2/d5,
                                                                                           eye: 0x55622d call 0x5547f0 (0x554ac8/0x554efc)
```

補足（v1007 記述との関係）:
- v1007 S4 の「head 9 手続き生成」は**容器ノード側**の記述であって、head 9 個のメッシュを手続き生成する意味ではない。メッシュ本体は RACE head 9 スロットの MODL 参照である（§2）。`FUN_0052ded0` が作るのは `BSFaceGenNiNodeBiped` / `BSFaceGenNiNodeSkinned` の 2 容器と animData であり、`FUN_00555a80` が head[0..8] の既存 NIF モデルをそこへアタッチする。
- EGM/TRI（および slot0..2 の EGT）は head[0] 専用ではなく、head スロットごとの MODL パスから派生するサイドカーとしてロードされる。v938 §4.1/4.5 のとおり RACE head 参照のユニークサイドカーは EGM 31 / EGT 10 / TRI 27 ある。最小受入は head[0] だけを使うが、実装はスロット別サイドカーを扱える必要がある。
- S2 の本体は係数更新と EGM/EGT の再適用トリガであり、EGM/TRI/EGT のパース自体は S3/S6/S7 側にある（S2 は 0x558840 を直接呼ぶ Shape 経路で EGM を、0x5c7800→0x5551c0 経由で EGT を消費する）。

---

## 2. head[1..8] の実体: RACE head section のメッシュ参照（手続きではない）[確定(命令)] [確定(データ)]

### 2.1 ESM RACE の head 9 スロット実測

`v1012_esm.py`（`/mnt/d/re/Oblivion.esm` 走査）で全 15 RACE が head スロット 0..8（計 9）を持つことを確認。Khajiit RACE `0x000223C7` の実値:

```text
slot  名前(EXE 0xb10ca8 配列)  MODL（ESM 生文字列）                                  ICON（ESM 生文字列）
----  ----------------------  ------------------------------------------------------  ----------------------------------------------------
0     FaceGenFace             Characters\Khajiit\HeadKhajiit.NIF                    Characters\Khajiit\HeadKhajiit.dds
1     FaceGenEars             Characters\Khajiit\EarsKhajiit.NIF                    Characters\Khajiit\EarKhajiit.dds
2     FaceGenEars             Characters\Khajiit\EarsKhajiit.NIF                    Characters\Khajiit\EarKhajiit.dds
3     FaceGenMouth            Characters\Khajiit\KhajiitMouth.NIF                   Characters\Imperial\MouthHuman.dds
4     FaceGenTeethLower       Characters\Khajiit\KhajiitTeethLower.NIF              Characters\Khajiit\TeethKhajiit.dds
5     FaceGenTeethUpper       Characters\Khajiit\KhajiitTeethUpper.NIF              Characters\Khajiit\TeethKhajiit.dds
6     FaceGenTongue           Characters\Khajiit\KhajiitTongue.NIF                 Characters\Imperial\TongueHuman.dds
7     FaceGenEyeLeft          Characters\Imperial\EyeLeftHuman.nif                 (ICON なし)
8     FaceGenEyeRight         Characters\Imperial\EyeRightHuman.nif                (ICON なし)
```

- 全 15 RACE で head_slots=9、MODL は全スロットに存在。Khajiit の PNAM/UNAM は ESM に無く、S2 の clamp は既定 5.0/3.0 になる。PNAM/UNAM が存在する 7 RACE はすべて PNAM=5.0, UNAM=3.0。 [確定(データ)]
- 目スロット 7/8 が Imperial パスを指すのは v938 NC-1 の再掲どおり。 [確定(データ)]
- EXE のスロット名 9 ポインタ配列 `0xb10ca8` の PE 実読（`/mnt/d/re/Oblivion.exe`）: 0:0xa5478c "FaceGenFace" / 1:0xa53f14 "FaceGenEars" / 2:0xa53f14 "FaceGenEars" / 3:0xa5477c "FaceGenMouth" / 4:0xa54768 "FaceGenTeethLower" / 5:0xa54754 "FaceGenTeethUpper" / 6:0xa54744 "FaceGenTongue" / 7:0xa53c58 "FaceGenEyeLeft" / 8:0xa53c48 "FaceGenEyeRight"。`0xb10cac`/`0xb10cb0` は Ears 名を指す（v938 §3/4 の名称と一致）。 [確定(データ)]

### 2.2 RACE loader が INDX/MODL/ICON を格納する実命令

`FUN_0052d800`（TESRace vtable+0x1c、v1004 §1.1）:

```text
0x52d89a  c6 45 fb 00              mov BYTE PTR [ebp-0x5],0x0   ; NAM1 で head セクション終了
0x52d8a3  c6 45 fb 01              mov BYTE PTR [ebp-0x5],0x1   ; NAM0 で head セクション開始
0x52de36  8d 55 e8                 lea edx,[ebp-0x18]
0x52de3a  8b cf                    mov ecx,edi
0x52de3c  e8 9f 32 f2 ff           call 0x4510e0                ; INDX u32 → [ebp-0x18]（slot index）
0x52de4b  8b 45 e8                 mov eax,[ebp-0x18]
0x52de4e  8d 04 40                 lea eax,[eax+eax*2]          ; idx*3
0x52de51  8b 94 c3 e0 00 00 00     mov edx,[ebx+eax*8+0xe0]     ; RACE+0xe0+idx*0x18 の model obj
0x52de58  8d 8c c3 e0 00 00 00     lea ecx,[ebx+eax*8+0xe0]
0x52de5f  8b 02                    mov eax,[edx]
0x52de61  ff d0                    call eax                     ; vtable entry (初期化/確定)
0x52de63  8b 45 e8                 mov eax,[ebp-0x18]
0x52de66  8d 0c 40                 lea ecx,[eax+eax*2]
0x52de69  8b 94 8b b8 01 00 00     mov edx,[ebx+ecx*4+0x1b8]    ; RACE+0x1b8+idx*0xc の icon obj
0x52de72  8d 8c 8b b8 01 00 00     lea ecx,[ebx+ecx*4+0x1b8]
0x52de79  ff d0                    call eax
0x52dd8c  56                       push esi
0x52dd8d  e8 6e 21 f4 ff           call 0x46ff00                ; ICON 判定 (0x46ff00: cmp [esp+4],0x4e4f4349)
0x52dd9b  84 c0                    test al,al
0x52dd9f  8b 45 e8                 mov eax,[ebp-0x18]
0x52dda2  8d 14 40                 lea edx,[eax+eax*2]          ; idx*3
0x52dda5  8d 84 93 b8 01 00 00     lea eax,[ebx+edx*4+0x1b8]    ; RACE+0x1b8+idx*0xc
0x52ddac  57                       push edi
0x52ddad  50                       push eax
0x52ddae  e8 2d 23 f4 ff           call 0x4700e0                ; ICON 文字列を格納
0x52ddb8  56                       push esi
0x52ddb9  e8 12 f6 f3 ff           call 0x46d3d0                ; MODB/MODL/MODT 判定 (0x42444f4d/0x4c444f4d/0x54444f4d)
0x52ddc5  8b 45 e8                 mov eax,[ebp-0x18]
0x52ddc8  8d 0c 40                 lea ecx,[eax+eax*2]          ; idx*3
0x52ddcb  8d 94 cb e0 00 00 00     lea edx,[ebx+ecx*8+0xe0]     ; RACE+0xe0+idx*0x18
0x52ddd2  57                       push edi
0x52ddd3  52                       push edx
0x52ddd4  e8 27 fd f3 ff           call 0x46db00                ; MODL 文字列を model obj へ
```

- RACE の head モデル配列は `+0xe0`（9×0x18）、ICON 配列は `+0x1b8`（9×0xc）。`FUN_0046d3d0` は `0x46d3d4 3d 4d 4f 44 42` (MODB) / `0x46d3db 3d 4d 4f 44 4c` (MODL) / `0x46d3e2 3d 4d 4f 44 54` (MODT)。`FUN_0046ff00` は ICON のみ。 [確定(命令)]
- 取得ヘルパ `FUN_0052bc50(slot)` は `0x52bcdf..0x52bceb` で `lea eax,[ecx+eax*8+0xe0]`（idx*0x18）を返す。Ears の重複スロット 1/2 は片方が空なら他方を返すフォールバック: slot1（+0xf8）の文字列 +0xfc/+0x100 が空なら `0x52bc95 lea eax,[ecx+0x110]`（slot2）、slot2 は `0x52bcd5 lea eax,[ecx+0xf8]`（slot1）。`FUN_0052bd00(slot)` は `0x52bd8f..0x52bd9a` で `lea eax,[ecx+eax*4+0x1b8]`（idx*0xc）を返し、同様に slot1 空→+0x1d0（slot2）、slot2 空→+0x1c4（slot1）。 [確定(命令)]
- `FUN_00528550`（0x528550）は `(&PTR_s_FaceGenFace_00b10ca8)[i]` を i=0..8 で使い、`FUN_0052bc50(i)`/`FUN_0052bd00(i)` のモデル/アイコンと名前を per-NPC の顔データ構造（+0x78/+0x88/+0x98 配列）へ移す。 [確定(命令)]

### 2.3 パス解決とスロット別ロード（FUN_00555a80 / FUN_005547f0）

`FUN_0052ded0`（v1007 S4）は `0x52df6f 68 c0 6e a4 00 push 0xa46ec0`（"BSFaceGenNiNodeBiped"）と `0x52dfd8 68 d8 6e a4 00 push 0xa46ed8`（"BSFaceGenNiNodeSkinned"）で容器を 2 個作り、`0x52e04f e8 2c 7a 02 00 call 0x555a80` で head パーツのアタッチ、`0x52e069 e8 52 71 02 00 call 0x5551c0` / `0x52e076 e8 45 71 02 00 call 0x5551c0` で EGT/テクスチャ設定を行う（後半 2 呼出は条件付き、§4）。

`FUN_00555a80`（0x555a80）の実命令:

```text
0x555b40  83 fd 02                 cmp ebp,0x2                 ; スロット 2(FaceGenEars 女側)
0x555b43  75 0c                    jne 0x555b51
0x555b4c  39 58 70                 cmp [eax+0x70],ebx          ; gender==0 なら slot2 を skip
0x555b4f  eb 0f                    jmp 0x555b60
0x555b51  83 fd 01                 cmp ebp,0x1                 ; スロット 1(FaceGenEars 男側)
0x555b56  8b 8c 24 a8 00 00 00     mov ecx,[esp+0xa8]
0x555b5d  39 69 70                 cmp [ecx+0x70],ebp          ; gender==1 なら slot1 を skip
0x555b60  0f 84 33 06 00 00        je 0x556199                 ; いずれかが skip 先
0x555b77  8b 48 78                 mov ecx,[eax+0x78]          ; head モデル配列
0x555b88  8b 08                    mov ecx,[eax]               ; model obj
0x555c0b  8b 01                    mov eax,[ecx]
0x555c0d  8b 50 14                 mov edx,[eax+0x14]
0x555c10  ff d2                    call edx                    ; model path 取得
0x555c12  50                       push eax
0x555c17  68 ac 86 a3 00           push 0xa386ac               ; "Meshes\\%s"
0x555c1c  50                       push eax
0x555c1d  e8 0e d2 ea ff           call 0x402e30               ; パス結合
0x555c2c  39 9f c0 00 00 00        cmp [edi+0xc0],ebx          ; LOD 許可フラグ
0x555c34  3b eb                    cmp ebp,ebx                 ; slot0 のみ
0x555c42  e8 f9 be ff ff           call 0x551b40               ; _50.NIF 候補生成 "%s_50.NIF" @0xa64838
0x555c50  e8 8b 61 ed ff           call 0x42bde0               ; 存在確認。あれば _50 を採用
0x555c6c  83 fd 06                 cmp ebp,0x6                 ; slot 0..6 のみ本ループで処理
0x555c6f  0f 87 62 02 00 00        ja 0x555ed7                 ; slot 7/8(目)はあとで FUN_005547f0
0x555c81  6a 01                    push 0x1
0x555c89  e8 32 a4 ff ff           call 0x5500c0               ; .egt
0x555c98  e8 73 a3 ff ff           call 0x550010               ; .tri
0x555ca8  e8 03 a2 ff ff           call 0x54feb0               ; .egm
0x555cb1  e8 6a d9 ff ff           call 0x553620               ; NIF+sidecar モデル取得
0x555cc8  e8 43 a3 ff ff           call 0x550010               ; slot3..6: .tri
0x555cd5  e8 d6 a1 ff ff           call 0x54feb0               ; slot3..6: .egm
0x555eed  e8 7e 39 00 00           call 0x559870               ; FUN_00559870: EGM 適用付きアタッチ
0x555f10  e8 0b 95 1a 00           call 0x6ff420               ; ノード名 = [param+0x98][slot]
0x555f4f  68 34 4a a5 00           push 0xa54a34               ; "Textures\\%s"
0x555f55  e8 d6 ce ea ff           call 0x402e30               ; ICON テクスチャパス
0x556199  83 c5 01                 add ebp,0x1
0x55619c  83 fd 09                 cmp ebp,0x9
0x5561a3  0f 82 97 f9 ff ff        jb 0x555b40                 ; slot 0..8 ループ
0x5561fc  e8 5f e0 ff ff           call 0x554260               ; FaceGenHair (param[0x60]!=0)
0x55622d  e8 be e5 ff ff           call 0x5547f0               ; Eyes (param[0xb8]/[0xbc]!=0)
```

- `FUN_00559870` は `0x559892 d9 e8 fld1` / `0x5598a0 e8 9b ef ff ff call 0x558840` で EGM を再適用する（diff は `*param_2` の EGM/モデル）。したがって head[0..6] と目も自身の EGM サイドカーを持てば同じ係数経路で変形される（v942 §4 の式）。 [確定(命令)]
- slot7/8 の目は本ループではスキップされ、`FUN_005547f0` が `param_3[0x2e]`（RACE head[7]）/ `param_3[0x2f]`（head[8]）からロードする（`FUN_0052cd50` が `param_3+0xb8 = RACE+0x188`、`+0xbc = RACE+0x1a0` を設定）。名前は `0x554ac8 68 58 3c a5 00 push 0xa53c58`（"FaceGenEyeLeft"）、`0x554efc 68 48 3c a5 00 push 0xa53c48`（"FaceGenEyeRight"）。ICON が無い場合は `0x554f56 68 a8 48 a6 00 push 0xa648a8`（"Textures\\Characters\\Eyes\\EyeDefault.dds"）を使う。 [確定(命令)]
- LOD `%s_50.NIF` は slot0 かつ `param+0xc0==0` のときだけ検討される（`0x555c2c..0x555c62`）。head[1..8] は LOD しない。 [確定(命令)]
- 結論: **head[1..8] は手続き生成ではなく、RACE head section の MODL をパス解決してロードするメッシュ参照**。手続き側は `FUN_0052ded0` の容器（BSFaceGenNiNodeBiped/Skinned）と、`FUN_0052cd50`/`FUN_00528550` が作る名前・アタッチ配列だけである。参照の深さは MODL → "Meshes\\%s" → モデルキャッシュ（0x553620/0x5515b0/0x559b50）の 1 段で、3 段以上先ではない。 [確定(命令)]

---

## 3. S2: chargen スライダ → si.ctl 行更新（入出力・前後段）

既存の式・正典（再導出しない）: `k = selector*2 + 0`（UI は selector=0→k=0、selector=1→k=2、param3=0 固定: v942 §2.1/2.3）、`c = w_{k,i}·x_k`、`t = selector==0 ? S*(2u0-1) : 20u0-10`、`x_k += (t-c)*w_{k,i}`、S の上限は RACE+0xa4（>0 ならその値、else 3.0f）か RACE+0xa0（>0 ならその値、else 5.0f）で、分岐は 0xfae 値 2 個の一致（v942 §2.1。命令 0x5c650f..0x5c6556）。`FUN_005539e0` の構成は v942 §2.2/2.3（0x553a79→0x5538f0、0x553a90 fsub、0x553ab8 転置、0x553ad2 スカラ倍、0x553ae4 加算）。 [確定(命令)]

### 3.1 段の前後関係（新規に確定した接続）

```text
0x5c9ab0  83 ec 0c                 sub esp,0xc
0x5c9ad7  68 c2 0f 00 00           push 0xfc2                  ; スライダ有効/変更判定
0x5c9af0  68 ae 0f 00 00           push 0xfae                  ; u0 (UI 値)
0x5c9b00  68 b8 0f 00 00           push 0xfb8                  ; 比較対象
0x5c9b17  68 b4 0f 00 00           push 0xfb4                  ; user6 (row/widget)
0x5c9b1e  e8 ad f0 fb ff           call 0x588bd0
0x5c9b23  e8 98 8d 3b 00           call 0x9828c0               ; float→int
0x5c9b28  50                       push eax
0x5c9b2b  e8 60 c8 ff ff           call 0x5c6390               ; 係数ブロック更新（Shape は EGM 増分）
0x5c9b30  68 b6 0f 00 00           push 0xfb6                  ; user8 (selector)
0x5c9b3e  e8 8d f0 fb ff           call 0x588bd0
0x5c9b43  d8 1d 48 f9 a2 00        fcomp DWORD PTR [0xa2f948]  ; selector != 0 で Tone フラグ
0x5c9b50  c6 44 24 12 01           mov BYTE PTR [esp+0x12],0x1
0x5c9b67  e8 94 dc ff ff           call 0x5c7800               ; Tone 変更時の顔モデル再構築
```

- `FUN_005c6390` の末尾: 0x5c65c0 `call 0x5539e0` で `x_k` を更新 → 0x5c65f5 `call 0x5221c0`（BlockC=RACE+NPC 旧）→ 0x5c660f `call 0x552c10`（BlockB=BlockA-BlockC）→ 0x5c6633 `call 0x552990`（NPC ブロックへ BlockB 加算）→ selector==0 のとき 0x5c6741 `call 0x558840`（BlockB を重み 1.0、param5=0 で EGM に適用: v942 §2.4）。 [確定(命令)]（既存式は v942）
- `FUN_005c7800` は係数ブロックを `0x5c790c call 0x552990`、`0x5c7a6f call 0x552c10`、`0x5c7a96 call 0x552990` で作り直し、`0x5c7ac1 call 0x52cd50`（顔データ構造再構築）、`0x5c7ae1 call 0x5551c0` / `0x5c7b04 call 0x5551c0`（Biped/Skinned の EGT・テクスチャ再構築）を呼ぶ。Tone 変化はこの経路で S6 の `FUN_00557e60` を再実行する。 [確定(命令)]
- 消費/渡し先: S2 は S0/S1 の係数ブロック（x_0 Shape / x_1 FGGA / x_2 Tone）と RACE clamp  (PNAM→RACE+0xa0, UNAM→RACE+0xa4: v669、`0x52da07 8d 83 a0 00 00 00 lea eax,[ebx+0xa0]` / `0x52da10 call 0x4510e0`、`0x52da1a 8d 8b a4 00 00 00 lea ecx,[ebx+0xa4]` / `0x52da23 call 0x4510e0`) を消費し、更新後の NPC 係数ブロックを S3（0x558840 の EGM 増分）と S6（0x5c7800→0x5551c0 の EGT/テクスチャ再構築）へ渡す。x_1 は UI から変更されず、TRI は S2 では読まない。 [確定(命令)] [部分確定: UI 分岐 0xfae 2 値の意味は v942 のまま未確定]

### 3.2 S2 の最小データ

```text
データ                       ファイル / 格納先             オフセット / サイズ              内容・備考
--------------------------  ----------------------------  -------------------------------  ------------------------------------------------
si.ctl                       Oblivion - Misc.bsa          BSA off 6708535, size 338421      FRCTL001。md5 ecbedb8508409b78f33a24431f7d8b9a
  header                     si.ctl                        +0x00..0x20 (0x20 B)            magic, geom ver 0x7745c425, tex ver 0x51,
                                                                                           mode counts 50/30/50/0 (u32×4)
  group0 (Shape)             si.ctl                        +0x20..0x3226 (0x3206 B)        count=56, M=50, 各 rec=200 B f32 + u32 len + label
    先頭レコード g0[0]       si.ctl                        +0x24, size 227                  label "Brow Ridge - high / low" (v937)
  group1 (FGGA 用)           si.ctl                        +0x3226..0x416e (0x0f48 B)      count=26, M=30。UI からは呼ばれない (v942)
  group2 (Tone)              si.ctl                        +0x416e..0x5ec1 (0x1d53 B)      count=33, M=50
  group3                     si.ctl                        +0x5ec1..0x5ec5 (4 B)           count=0
  tail                       si.ctl                        +0x5ec5..0x529f5 (314160 B)     S2 は使わない（v1002 §2.3: BlockA は S4/S6 の age 系のみ）
UI スライダ表                 docs/data/facegen_sliders.tsv  90 行（header 1 行）            Shape 55 (selector=0, control 0..54)、
                                                                                           Tone 29 (selector=1, control {0..19,22..26,28..31})、
                                                                                           非モーフ 6 (selector=-1)。builder 0x5ca010 の
                                                                                           90×call 0x5c93f0 順と一致 (v937/v942)
RACE PNAM                     Oblivion.esm (RACE)           subrecord 4 B f32 (+0xa0)        7/15 RACE に存在、値 5.0。Khajiit/Imperial は無し→既定 5.0
RACE UNAM                     Oblivion.esm (RACE)           subrecord 4 B f32 (+0xa4)        7/15 RACE に存在、値 3.0。無し→既定 3.0
既定 clamp 定数               Oblivion.exe                  0xa31e2c f32=5.0, 0xa46c30 f32=3.0
Tone 変換定数                 Oblivion.exe                  0xa46e48 f64=20.0, 0xa3f3e8 f64=10.0
```

---

## 4. S6: EGT テクスチャ適用の実式（v942 の [部分確定] を確定へ）

### 4.1 入力・出力・呼出経路

```text
入力 1: x_2 = 係数ブロック cell2（50 f32、FGTS）。param_2+0x30=rows(50), +0x3c=data(+0x40=end)（v1002 §2.3）
入力 2: EGT (FREGT003) を lazy load: this+0x0c holder の +8 を 0x557c80→0x557bb0→0x6efa20 で構築
出力:   幅×高さ (R×C) の RGBA8 テクスチャ 1 枚。0x557e60 が打ち終わり *param_3 (スマートポインタ) に格納
呼出:   FUN_005551c0 内 0x555491 / 0x55551b (call 0x557e60, 第4引数=0, すなわち face 経路)
        0x555547..0x555570 で出力テクスチャを 0x442890 / 0x55e2a0 経由でモデルへ付与
        Tone 変更時は 0x5c9ab0→0x5c9b67 call 0x5c7800→0x5c7ae1/0x5c7b04 call 0x5551c0 で再実行
顔 DDS: FUN_005551c0 は別に 0x555457 call 0x551a00 で Face DDS パスを作り 0x5554b2 call 0x442890 で読む。
        face DDS のベースは head[0] ICON（0x555430..0x555438: [local_80+0x88][0]+4）を渡す。
```

### 4.2 実命令（E0 0x557e60 と 0x6efa20 / 0x54da40）

EGT loader `FUN_006efa20`（0x557bb0 から呼ばれる `FUN_00557bb0` の先）:

```text
0x6efafe  6a 38                    push 0x38
0x6efb00  6a 01                    push 0x1
0x6efb02  8d 44 24 3c              lea eax,[esp+0x3c]
0x6efb06  50                       push eax
0x6efb07  e8 44 63 00 00           call 0x6f5e50            ; magic 後の 0x38 B ヘッダ読込
0x6efc03  8b 56 04                 mov edx,[esi+4]
0x6efc06  8b 44 24 38              mov eax,[esp+0x38]
0x6efc0a  89 44 17 04              mov [edi+edx+4],eax      ; mode record +0x04 (col/幅)
0x6efc26  8b 4e 04                 mov ecx,[esi+4]
0x6efc29  8b 54 24 34              mov edx,[esp+0x34]
0x6efc2d  89 54 0f 08              mov [edi+ecx+8],edx      ; mode record +0x08 (row/高さ)
0x6efc58  89 4c 07 0c              mov [edi+eax+0xc],ecx    ; mode record +0x0c (row pad)
0x6efc92  8b 56 04                 mov edx,[esi+4]
0x6efc99  8d 4c 10 10              lea ecx,[eax+edx+0x10]   ; チャンネル ch の vector 先頭 (+0x10+ch*0x10)
0x6efca4  e8 07 f8 ff ff           call 0x6ef4b0            ; ch のバッファ確保 (R*pitch)
0x6efd08  e8 33 60 00 00           call 0x6f5d40            ; 1 行 C バイトをファイルから読む (ch ごとに R 行)
0x6efd2b  83 44 24 20 10           add DWORD PTR [esp+0x20],0x10  ; ch 0→1→2
0x6efd37  83 f8 30                 cmp eax,0x30
0x6efd3e  0f 82 2c ff ff ff        jb 0x6efc70              ; 3 チャンネル
0x6efd48  83 44 24 28 40           add DWORD PTR [esp+0x28],0x40  ; 次モード (stride 0x40)
```

- ファイル形式（v980 §2.2 + 実測 `v1012_bsa.py` で Khajiit `headkhajiit.egt` を抽出確認）: 64 B ヘッダ（magic "FREGT003" + u32×5 [256,256,50,0,81] + reserved 36 B）の後、モード数 `S+A` 個。1 モード = `f32 scale` + **チャンネル平面 3 枚**（ch0: R×C s8、ch1: R×C s8、ch2: R×C s8。ファイルは RGB インターリーブではなく平面）。実測 Khajiit: 64 + 50*(4+256*256*3) = 9,830,664 B、plane0 先頭 = 80、plane1 先頭 = 93、plane2 先頭 = 109。 [確定(データ)]
- ランタイムのモード record は 0x40 B（`0x556320: 8b c7 / c1 e0 06 / 03 46 04` = idx<<6 + begin）。+0x00 scale f32、+0x04 col、+0x08 row、+0x0c pad、+0x10+ch*0x10 に vector（データポインタは +0x14+ch*0x10、終端は +0x18+ch*0x10。0x5582b1 / 0x5582bd）。 [確定(命令)]

適用 `FUN_00557e60`:

```text
0x557ed8  83 7d 0c 00              cmp DWORD PTR [ebp+0xc],0        ; this+0x0c EGT holder
0x557f1e  8b 36                    mov esi,[esi]
0x557f21  e8 5a fd ff ff           call 0x557c80                   ; EGT model 遅延生成
0x557f2c  89 41 08                 mov [ecx+0x8],eax
0x557fc4  8b 2b                    mov ebp,[ebx]                   ; cell2.rows (50)
0x557fc8  8b 48 04                 mov ecx,[eax+4]
0x557fcb  2b ca                    sub ecx,edx
0x557fcd  c1 f9 06                 sar ecx,0x6                     ; EGT slot モード数
0x557fd0  3b e9                    cmp ebp,ecx
0x557fd2  72 42                    jb 0x558016                     ; cell.rows < count なら 0xa64ad8 エラー
0x5580fc  e8 ff e1 ff ff           call 0x556300                   ; モード数取得
0x558101  8b f0                    mov esi,eax
0x558103  83 fe 1e                 cmp esi,0x1e
0x55810a  76 09                    jbe 0x558115
0x55810c  be 1e 00 00 00           mov esi,0x1e                    ; face 経路は 30 モードに clamp!
0x5581df  d9 04 90                 fld DWORD PTR [eax+edx*4]       ; x_2[m]
0x5581e2  dc 0d b8 b1 a3 00        fmul QWORD PTR ds:0xa3b1b8       ; *256.0 (double)
0x5581eb  e8 d0 a6 42 00           call 0x9828c0                   ; float→int
0x5581f0  85 c0                    test eax,eax
0x5581f2  89 44 24 3c              mov [esp+0x3c],eax
0x5581f6  0f 84 3b 01 00 00        je 0x558337                     ; 0 ならモード skip
0x55826e  d9 04 02                 fld DWORD PTR [edx+eax*1]       ; mode[m].scale
0x558271  dc 0d b8 b1 a3 00        fmul QWORD PTR ds:0xa3b1b8       ; *256.0
0x558277  e8 44 a6 42 00           call 0x9828c0
0x558285  8b e8                    mov ebp,eax
0x55828a  0f af 6c 24 3c           imul ebp,DWORD PTR [esp+0x3c]    ; f = a*b (i32)
0x5582b1  8b 44 31 14              mov eax,[ecx+esi+0x14]          ; ch のデータ先頭 (+0x14+ch*0x10)
0x5582b7  8d 5c 31 14              lea ebx,[ecx+esi+0x14]
0x5582bd  8b 54 31 18              mov edx,[ecx+esi+0x18]          ; ch の終端
0x5582f6  0f be 1c 10              movsx ebx,BYTE PTR [eax+edx*1]  ; s8 delta
0x5582fa  0f af dd                 imul ebx,ebp
0x5582fd  01 19                    add DWORD PTR [ecx],ebx         ; int32 accum (RGB 各 DWORD、stride 12 B/pixel)
0x558302  83 c1 0c                 add ecx,0xc                     ; 次 pixel (out は 3 DWORD 間隔)
0x558322  83 44 24 2c 04           add DWORD PTR [esp+0x2c],4       ; 次 ch
0x55832a  83 f8 30                 cmp eax,0x30
0x558331  0f 82 09 ff ff ff        jb 0x558240                    ; 3 ch
0x558351  dd 05 a0 4a a6 00        fld QWORD PTR ds:0xa64aa0        ; 1/65536 = 1.52587890625e-5
0x5583e6  db 00                    fild DWORD PTR [eax]            ; accum_int
0x5583f1  d8 c9                    fmul st,st(1)                   ; *1/65536
0x5583f3  d9 59 c0                 fstp DWORD PTR [ecx-0x40]       ; float RGBA (16 B/pixel、先行 ch のみ)
0x558463  83 fb 03                 cmp ebx,0x3
0x558466  0f 8c ed fe ff ff        jl 0x558359                    ; ch 0..2
0x558485  68 40 60 b2 00           push 0xb26040                   ; texture flags/param
0x558491  8b cb                    mov ecx,ebx                     ; pixel data object
0x558493  d9 05 98 00 a4 00        fld DWORD PTR ds:0xa40098       ; 255.0
0x55849d  d9 05 9c 4a a6 00        fld DWORD PTR ds:0xa64a9c       ; -255.0
0x5584a6  e8 95 55 ff ff           call 0x54da40                   ; float RGBA → 8bit texture 生成
0x558518  b0 01                    mov al,0x1                      ; 成功
```

- 定数（PE 実読）: `0xa3b1b8` = double 256.0（bytes `00 00 00 00 00 00 70 40`）、`0xa64aa0` = double 1/65536（`00 00 00 00 00 00 f0 3e`）、`0xa64a9c` = f32 -255.0、`0xa40098` = f32 255.0、`0xa3d65c` = f32 0.5。 [確定(データ)]
- 式: モード `m` ごとに
  - `a = ftol_i32(x_2[m] * 256.0)`（0x9828c0。a==0 なら skip）
  - `b = ftol_i32(scale[m] * 256.0)`、`f = a * b`（i32 乗算）
  - 画素 `(x,y)`、ch `0..2`: `acc[y*C+x][ch] += (int8)plane[ch][y*pitch+x] * f`（`pitch = C + pad`、`pad = align8(C)-C`、0x55820e..0x558228）
  - 全モード後: `out_f[y*C+x][ch] = (float)acc[y*C+x][ch] * (1.0/65536.0)`（4 番目 comp は書き込まれない）
  - `0x54da40` で 4 成分それぞれ `u8 = trunc_toward_zero((floor(clamp(v,-255,255)) + 255) * 0.5)`。`floor` は `0x404f70`（`0x404f6c..: call 0x9828c0`、差が 0 未満なら -1.0: 0x404f9e `fsub QWORD [0xa2f928]`）。x87 制御語 `0x0c00` を OR して切り捨て: `0x54dbd2 fnstcw` / `0x54dbe0 0d 00 0c 00 00 or eax,0xc00` / `0x54dbf1 db 5c 24 64 fistp` / `0x54dbf5 8a 54 24 64` / `0x54dbf9 88 17`。テクスチャ生成は `0x54db3c 68 00 5e b2 00 push 0xb25e00` → `0x54db45 call 0x70e560`（幅=[edi+0x1c]、高さ=[edi+0x20] × 1,1）。 [確定(命令)]
- **face 経路の 30 モード上限**: 0x5580fc で EGT の先頭 slot モード数（ヘッダ S=50）を取り、0x558103 `cmp esi,0x1e` / 0x55810c `mov esi,0x1e` により先頭 30 モード（0..29）だけを適用する。EGT ヘッダは S=50 でもこの経路は 30 で切る。 [確定(命令)]
- **現行 app との差（実装注意）**: `app/src/main/cpp/character/facegen_sidecar.cpp` の `parseEgt`/`applyEgt` は EGT の s8 を `p*3+k` の RGB インターリーブとして読み、モード数も `S+A=50` 全件を回す。原典は上記のとおり (1) チャンネル平面 (ch0→ch1→ch2)、(2) face 経路は 30 モード上限、(3) `ftol(*256)` の i32 累積と `1/65536` のスケール、(4) 8bit 化（clamp -255..255→floor→*0.5→切り捨て、バイアス 127.5 相当）である。 [確定(ソース)] [確定(命令)]（app は read-only で未編集）
- **顔 DDS パス**: `0x551a8e 68 24 48 a6 00 push 0xa64824`（"Textures\\%s%c%d.dds"）→ 0x551a94 call 0x402e30。%s は head[0] ICON パス（例 Khajiit `Characters\Khajiit\HeadKhajiit.dds`）から拡張子を切ったもの。`%c` は 0x551a30 `b3 4d` ('M') / 0x551a82 `b3 46` ('F'、param_2==1)。`%d` は byte 上限 0x64 (0x551a38 `83 ff 64`) で、0x551aa4..0x551b03 の DAT_00b33a04 存在チェック経路、無ければ `d = (d/10)*10` から 10 ずつ減らして 0 まで試す（0x551abe..0x551b0a）。 [確定(命令)] [部分確定: `%d` の値のゲーム的意味]

### 4.3 S6 の最小データ

```text
データ                         ファイル / BSA エントリ                 オフセット / サイズ            内容
-----------------------------  --------------------------------------  -----------------------------  ----------------------------------------
head[0] EGT (Khajiit 代表)     Oblivion - Meshes.bsa                  BSA off 379300054              抽出 9,830,664 B =
                               meshes\characters\khajiit\headkhajiit.egt  size_field 3093550           64 + 50*(4+256*256*3)
  EGT header                   同上                                    +0x00..0x40 (64 B)             magic "FREGT003", R=256,C=256,S=50,A=0,ver=81,reserved 36
  mode m (m=0..49)             同上                                    +0x40 + m*(196,612)            4 B f32 scale + 3 平面 (各 65536 B s8、ch0→ch1→ch2)
head[0] EGT (Imperial 代表)    meshes\characters\imperial\headhuman.egt BSA off 369864101, size_field 3084994  同寸法 9,830,664 B (v942)
head[0] EGT (Argonian 代表)    meshes\characters\argonian\headargonian.egt BSA off 335307949, size_field 2918852 同寸法 (v942)
EGT ランタイム record          EGT model (0x6efa20 が構築)              stride 0x40                     +0x00 scale, +0x04 col, +0x08 row, +0x0c pad,
                                                                                                      +0x14+ch*0x10 data ptr, +0x18+ch*0x10 end (ch=0..2)
coefficients x_2 (FGTS)        S1/S2 係数ブロック cell2               +0x30 rows(50), +0x3c data ptr 50 f32。S2 の Tone 更新で書き換わる
Face DDS テンプレート         EXE .rdata 0xa64824                    —                               "Textures\\%s%c%d.dds" (%c=M/F、%d=0..100、10 単位 fallback)
Face DDS ベース                head[0] ICON (ESM RACE head[0])        zstring                         Khajiit: Characters\Khajiit\HeadKhajiit.dds
Eye default テクスチャ         EXE .rdata 0xa648a8                    —                               "Textures\\Characters\\Eyes\\EyeDefault.dds"
```

---

## 5. S7: TRI Md/Ms per-frame（入出力・前後段・最小データ）

### 5.1 入出力と消費タイミング（既存 v1002/v1004 の引用 + 接続の実命令）

- 消費: TRI の `Md`（differential）と `Ms`（statistical）表、TRI の `K` 追加頂点（`V..V+K-1`）、TRI ローダが作る morph 表 `[model+8]+0x1c`（`0x55970d..0x55971b`: `add ecx,0x1c; call 0x75fa90`）、animData C 配列（expression 13 / modifier 17 / phoneme 16 / custom 1、v1004 §2.1）、メッシュ頂点バッファ（S3/S4）。EGM/EGT は参照しない（v942 §5.3 / v1002 §3.2）。 [確定(命令)]（既存）
- 出力: メッシュ CPU 頂点（`v'`）を更新し、S5 の描画へ渡す。静的顔（全重み 0）では ctor の C 配列 0 初期化 + `0<w<=1` 判定により全モード skip で頂点不変（v1004 §2.6）。 [確定(命令)]
- 毎フレームの鎖（実命令）:

```text
0x55d63b  8b 92 dc 00 00 00        mov edx,[edx+0xdc]              ; animData vtable+0xdc (0x54c090)
0x55d64f  ff d2                    call edx                        ; dt 付き C 配列/keyframe 更新
0x55d615  8b 0d b0 9d b3 00        mov ecx,[0xb39db0]
0x55d61b  2b 0d b4 9d b3 00        sub ecx,[0xb39db4]
0x55d635  dc 0d 40 0e a3 00        fmul QWORD PTR [0xa30e40]       ; dt
0x55d85f  e8 4c f9 ff ff           call 0x55d1b0                   ; 頂点モーフ適用
0x55d3ae  e8 ed f6 ff ff           call 0x55caa0                   ; phoneme (animData+0x68)
0x55d3c3  e8 88 f4 ff ff           call 0x55c850                   ; expression (animData+0x54)
0x55d3cf  e8 2c f5 ff ff           call 0x55c900                   ; modifier (animData+0x5c)
0x55d3db  e8 70 f7 ff ff           call 0x55cb50                   ; custom (animData+0x70)
0x5595e3  e8 68 b5 19 00           call 0x6f4b50                   ; TRI parser (FUN_00559330 内)
0x559605  e8 f6 d1 ff ff           call 0x556800                   ; TRI 基準 V (V+K と Ms +0x1c 最小)
0x55960d  3b d0                    cmp edx,eax
0x55960f  75 6b                    jne 0x55967c                    ; 不一致なら morph 構築 skip
0x559704  e8 f7 18 00 00           call 0x55b000                   ; ラベル別モーフ表 (13/17/16/1 分類)
0x559748  89 43 18                 mov [ebx+0x18],eax              ; K 保存
```

- 適用側: 0x55a3b0（Md: vtable 0xa64c48、重み 0..1 を検査、float3 差分×w を加算）、0x55a800（Ms: vtable 0xa64c58、VtxIdxList の宛先 `idx` へ `(source[K_start+k]-source[idx])*w` を加算）は v942 §5.2 / v1002 §3.1 の確定の再掲。重量範囲 `0<w<=1` は各ヘルパで検査（v1002 §3.2）。 [確定(命令)]（既存）
- 重量源: animData vtable +0x54 0x54bec0 / +0x5c 0x54bf10 / +0x68 0x54bf70 / +0x70 0x54bfe0 → subobj getter 0x54ea70、setter 0x54a3e0。C 配列は ctor 0x54caf0 が 0x54ea00→0x54e860→0x54f630 memset(0) で 0 初期化（v1004 §2.2/2.3/2.6）。 [確定(命令)]（既存）

### 5.2 S7 の最小データ（TRI 実測 + ランタイム配列）

`v1012_bsa.py` で Khajiit `headkhajiit.tri` を抽出して確認（v942 の Imperial/Argonian 実測と一致）:

```text
データ                         ファイル / ランタイム                  オフセット / サイズ            内容
-----------------------------  --------------------------------------  -----------------------------  ----------------------------------------
TRI (Khajiit head[0])          Oblivion - Meshes.bsa                  BSA off 382453227              抽出 413,625 B（v942）
                               meshes\characters\khajiit\headkhajiit.tri size_field 128484
  header                       TRI                                     +0x00..0x40 (64 B)             magic "FRTRI003" + i32×10 [V,T,Q,LV,LS,X,ext,Md,Ms,K]
                               Khajiit 実値                            V=1501 T=2608 Q=0 LV=0 LS=0 X=1501 ext=1 Md=35 Ms=6 K=319
  vertices (V+K)               TRI                                     +0x40..0x5590 (21,840 B)       (1501+319)×12 B: 先頭 V がメッシュ、後半 K が Ms target
  triangles T                  TRI                                     +0x5590..0xcfd0 (31,296 B)     2608 × i32×3
  quads Q                      TRI                                     (0 B; Q=0)
  UV (X 個 f32×2)              TRI                                     +0xcfd0..0xfeb8 (12,008 B)     1501×8 B
  triangle UV indices          TRI                                     +0xfeb8..0x178f8 (31,296 B)    2608×12 B
  Md (35 件)                   TRI                                     +0x178f8..0x64a51 (315,737 B)  4+N+4+V*6 B/件。N は NUL を含む (Md0 N=11 "DispAnger1\0")
  Ms (6 件)                    TRI                                     +0x64a51..0x64fb9 (1,384 B)    4+N+4+4*L B/件 (Ms0 N=10 "BlinkLeft\0", L=42)
  K 開始 index                 runtime [model+8]+0x1c の Ms entry      +0x1c (i32)                    累積: 初期値 V、各 Ms で +L (v942)
TRI (Imperial head[0])         meshes\characters\imperial\headhuman.tri BSA off 373003269, size_field 143836  抽出 366,644 B; V=1275,T=2402,Md=36,Ms=6,K=461;
                                                                                                      Md +0x15aa8, Ms +0x59094, end 0x59834 (v942)
TRI (Argonian head[0])         meshes\characters\argonian\headargonian.tri BSA off 338328179, size_field 145627 抽出 525,474 B; V=1918,T=2802,Md=35,Ms=8,K=1022 (v942)
Md レコード                    TRI                                    可変 4+N+4+V*6                   u32 N + label[N] (NUL 込) + f32 scale + V×(s16 dx,dy,dz)
Ms レコード                    TRI                                    可変 4+N+4+4*L                   u32 N + label[N] (NUL 込) + i32 L + L×i32 VtxIdxList
animData C 配列               BSFaceGenAnimationData (0x1e0 B)        expression 13 f32 / modifier 17 f32 / 3 本ずつ (A/B/C subobj)
                                                                       phoneme 16 f32 / custom 1 f32   合計 12 配列 = 564 B (v1004 §2.3)
label 分類表                  EXE データ                              0xb11ff0 (13) / 0xb12028 (17) / 0xb12070 (16) / 0xb12024 (1)  v942 §5.2
```

- ラベル 13/17/16/1 は `FUN_0055b000` の 4 テーブル（表情/修飾/音素/custom）へ分類される（v942 §5.2）。Md/Ms に同名ラベルがある場合は Ms が優先される（v942 のメッセージ文字列）。 [確定(命令)]（既存）
- 重量の外部供給（どのゲーム状態がどの animData list 投入 API +0xa0 0x54a6a0 / +0xa4 0x54a8a0 / +0xc4 0x54abc0 等を呼ぶか）は v1004 §3 のとおり未列挙 [部分確定]。静的モーフ（全重み 0）は C 配列 0 初期化のみで成立する。

---

## 6. 停止条件・未確認

- 停止条件の該当有無: **該当なし**。
  - 入力元: S2（UI 0xfae/0xfb4/0xfb6、si.ctl group0/1/2、RACE PNAM/UNAM、係数ブロック）・S6（x_2 cell2、EGT、head[0] ICON、gender/age）・S7（TRI Md/Ms/K、animData C 配列、メッシュ頂点）・head[1..8]（RACE head INDX+MODL/MODB/ICON）をすべて実命令/実データで特定。特定できない入力元は 0 件。 [部分確定] の残りは値の意味・外部呼出列挙であり入力元の不在ではない（下記）。
  - head[1..8] の参照先: MODL 文字列 → `Meshes\%s` → モデルロードの 1 段で、3 段以上先の参照は無い。
  - 実データ: Oblivion - Meshes.bsa に EGM 141 / EGT 20 / TRI 85、SI に EGM 13 / TRI 1 があり、Khajiit/Imperial の EGT/TRI を抽出して本報告の値と一致（v938/v942 実測とも一致）。検体不在の停止条件なし。
- 未確認 / 部分確定:
  - S6 の顔 DDS 接尾辞 `%d`（FUN_00551a00 の byte 引数）のゲーム的意味と、FUN_005551c0 入口の `FUN_006edd30(0,0,0,param_2)` → `FUN_00985a00`/`FUN_009828c0` で作られる値との対応は [部分確定]（値域 0..100、10 単位 fallback、%c M/F の命令は確定）。また `FUN_006edd30` は si.ctl tail BlockA を読むため、顔 DDS の年齢接尾辞を忠実にするには BlockA のロードが必要になる [部分確定]（v1007 §4 の「BlockA は S4 の head スケールのみ」という区分の訂正点）。
  - S6 の EGT 出力テクスチャの最終的なシェーダ/マテリアルスロット名（0x555547..0x555581 の 0x442890/0x55e2a0 と 0x555586.. の virtual +0x84/+0x8c の先）は [部分確定]。画素式・8bit 化・寸法は確定。
  - EGT ヘッダの +8/+12 の R/C 呼称: 全 20 EGT が正方形（256×256 が 8 本、32×32 が 12 本）なので、どちらが幅/高さかの区別は実データで検証不能。loader は record+4=col/record+8=row として扱う [確定(命令)]、ヘッダとの対応名は [部分確定]。
  - S7 の animData list 投入 API（+0xa0 0x54a6a0 / +0xa4 0x54a8a0 / +0xa8 0x549640 / +0xac 0x549750 / +0xc4 0x54abc0 / +0xc8 0x5499e0 / +0xcc 0x549910 / +0xd0 0x549b00 / +0xd8 0x54cdd0）の外部呼出元と、修飾 8/11・9/10 の連動関数 0x54f5e0 の詳細は v1004 §3 のまま [部分確定]。S7 の静的経路（全重み 0）と適用関数・C 配列・TRI レイアウトは確定。
  - head[1..8] のスキニング/ボーン・アタッチ行列・描画順は本解析の範囲外（レコードとパス解決・ロード経路のみ確定） [部分確定]。
  - head[0] の LOD `_50.NIF` は `param+0xc0==0` のときだけ使われるが、フラグ +0xc0 の上位条件（どのロードモードで 0/非0 か）は [未確定]。
  - 「RACE head[1..8] も EGM/TRI を持つ」点は v1007 S3 の「EGM/EGT の標的は head[0]」という最小受入の記述を補正する（v938 のサイドカー実在と §2.3 の sidecar ロード命令で確定）。
