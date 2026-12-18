id: v942
title: v942 — FaceGen 適用経路（UI 値 → 係数コンテナ → EGM 変位・TRI 分離・左右対称）（Lane AI）
claim: /tmp/opencode/v942_sictl.py の出力（si.ctl 338,421 B、sha256 先頭 4f3f63d3e0dde332）: [確定(命令)]
status: confirmed
kind: 確定
targets: 0x5538f0, 0x55a190, 0x55a3b0, 0x55a6f0, 0x55a800, 0xfae, 0xa64c48, 0xa64c58, 0x3f800000, 0x54f6c0, 0x551da0, 0x552310
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x3226, status: hypothesis, text: "group 0 cnt 56 M 50 end_off 0x3226"}
  - {target: 0x416e, status: hypothesis, text: "group 1 cnt 26 M 30 end_off 0x416e"}
  - {target: 0x5ec1, status: hypothesis, text: "group 2 cnt 33 M 50 end_off 0x5ec1"}
  - {target: 0x5ec5, status: hypothesis, text: "group 3 cnt 0 M 0 end_off 0x5ec5"}
  - {target: 0x18, status: hypothesis, text: "- 係数ブロックは **4 個の行列コンテナ（stride 0x18）を 2×2 に並べた 96 B**。1 コンテナのレイアウトは `+0x00=rows(int32), +0x04=cols(int32), +0x0c=data(float*), +0x10=end(float*)`。 [確定(命令)]"}
  - {target: 00552880, status: hypothesis, text: "- 次元設定 `FUN_00552880`（0x552880）の命令（`/tmp/opencode/v942_fn_552880.txt`）:"}
  - {target: 0x32, status: hypothesis, text: "552892 push 0x32"}
  - {target: 0x32, status: hypothesis, text: "552894 mov DWORD PTR [esi],0x32          ; cell0 rows=50"}
  - {target: 0x4, status: hypothesis, text: "55289a mov DWORD PTR [esi+0x4],0x1       ; cell0 cols=1"}
  - {target: 0x18, status: hypothesis, text: "5528b1 mov DWORD PTR [esi+0x18],0x1e     ; cell1 rows=30"}
  - {target: 0x1c, status: hypothesis, text: "5528b8 mov DWORD PTR [esi+0x1c],0x1      ; cell1 cols=1"}
  - {target: 0x30, status: hypothesis, text: "5528cf mov DWORD PTR [esi+0x30],0x32     ; cell2 rows=50"}
  - {target: 0x34, status: hypothesis, text: "5528d6 mov DWORD PTR [esi+0x34],0x1      ; cell2 cols=1"}
  - {target: 0x48, status: hypothesis, text: "（cell3 offset 0x48 は未設定 = 0 次元）"}
  - {target: 0x00, status: hypothesis, text: "0        0x00          50×1              FGGS (200 B)     EGM 対称モード 0..49   (slot0)"}
  - {target: 0x18, status: hypothesis, text: "1        0x18          30×1              FGGA (120 B)     EGM 非対称モード 50..79 (slot1)"}
  - {target: 0x30, status: hypothesis, text: "2        0x30          50×1              FGTS (200 B)     EGT 対称モード 0..49   (テクスチャ)"}
  - {target: 0x48, status: hypothesis, text: "3        0x48          0×1 (未使用)       (なし)           テクスチャ非対称 A=0"}
  - {target: 005ca010, status: hypothesis, text: "`FUN_005ca010`（0x5ca010）は 90 個の `call 0x5c93f0` を持つ（`grep -c 'call   0x5c93f0' /tmp/opencode/v942_fn_5ca010.txt` → `90`）。`FUN_005c93f0` は引数 `param_5`/`param_6` から `user7 (0xfb5)=param_5+1`、`user8 (0xfb6)=param_6` を書き、Shape 55 本（selector=0, control 0..54） / Tone 29 本（selector=1, control `{0..19,22..26,28..31}`） / 非モーフ 6 本（selector=-1）を供給する（v937 の全件表と一致）。 [確定(命令)]"}
  - {target: 005c6390, status: hypothesis, text: "`FUN_005c6390`（0x5c6390）の UI 値→目標値変換: [確定(命令)]"}
  - {target: 0xfb6, status: hypothesis, text: "5c64e7 push 0xfb6"}
  - {target: 0x588bd0, status: hypothesis, text: "5c64ec call 0x588bd0          ; user8 (selector) 取得"}
  - {target: 0x9828c0, status: hypothesis, text: "5c64f1 call 0x9828c0          ; float→int"}
  - {target: 0xfae, status: hypothesis, text: "5c64ff push 0xfae             ; user0 (UI 値 0..1)"}
  - {target: 0x5c6539, status: hypothesis, text: "5c6504 jne 0x5c6539           ; selector != 0 → Tone 分岐"}
  - {target: 0xfae, status: hypothesis, text: "- 比較対象の 2 個の `0xfae` 値が一致する場合は `S = RACE+0xa4`（>0 のとき）それ以外 `3.0f`（EXE VA `0xa46c30`、実測 `3.0`）、不一致なら `S = RACE+0xa0`（>0 のとき）それ以外 `5.0f`（EXE VA `0xa31e2c`、実測 `5.0`）。 [確定(命令)]（分岐選択の意味は未確認）"}
  - {target: 0x14, status: hypothesis, text: "5c650f fld  DWORD PTR [esp+0x14]   ; S"}
  - {target: 0x18, status: hypothesis, text: "5c6517 fstp DWORD PTR [esp+0x18]"}
  - {target: 0x1c, status: hypothesis, text: "5c651b fld  DWORD PTR [esp+0x1c]   ; u0"}
  - {target: 0xa46e48, status: hypothesis, text: "5c6550 fmul QWORD PTR ds:0xa46e48   ; 20.0 (double 実測 20.0)"}
  - {target: 0xa3f3e8, status: hypothesis, text: "5c6556 fsub QWORD PTR ds:0xa3f3e8   ; 10.0 (double 実測 10.0)"}
  - {target: 0x5539e0, status: hypothesis, text: "- `5c65c0 call 0x5539e0` の引数はスタックから `(arg1=ローカル係数ブロック, arg2=selector, arg3=0, arg4=controlIndex, arg5=t)`（`5c656b` で push したスロットを `fstp [esp]` で t に上書きし、`5c65a1` controlIndex、`5c65a2` 0、`5c65b7` selector、`5c65bf` ブロック、`5c65c5 add esp,0x14`）。 [確定(命令)]"}
  - {target: 005539e0, status: hypothesis, text: "- `FUN_005539e0` の前に、`FUN_005538f0(block, selector, 0, controlIndex)` が呼ばれる（0x5538f0、`553a79 call 0x5538f0`）。 [確定(命令)]"}
  - {target: 005538f0, status: hypothesis, text: "- `FUN_005538f0` は `k = arg3 + arg2*2` を取り（`553919..553922 lea ebx,[eax+ecx*2]`）、`DAT_00b39b80+0x88+k*0x10` の control 配列から `FUN_0054f6c0(this, controlIndex)`（0x54f6c0、entry stride `0x34`、`54f6f0 imul eax,eax,0x34`）で entry を得て、`FUN_005523c0(entry, &temp, block+k*0x18)` を呼び、`temp` の先頭 float を返す（`55398b call 0x5523c0; 5539a8 mov edx,[esi+0xc]; 5539af fld DWORD PTR [edx]`）。 [確定(命令)]"}
  - {target: 005523c0, status: hypothesis, text: "- `FUN_005523c0`（0x5523c0）は通常の行列積: `out = entry(1×M) × blockCell(M×1)`。事前に `entry.cols == blockCell.rows` を検査（`5523d2 cmp eax,[ebp]`）、内部で"}
  - {target: 005539e0, status: hypothesis, text: "`FUN_005539e0`（0x5539e0）の手順: [確定(命令)]"}
  - {target: 0x4, status: hypothesis, text: "553a33 shl esi,0x4                  ; esi = k*16"}
  - {target: 0x8c, status: hypothesis, text: "553a38 mov eax,[esi+ecx+0x8c]       ; group k entry vector begin"}
  - {target: 0x90, status: hypothesis, text: "553a47 mov ecx,[esi+ecx+0x90]       ; end"}
  - {target: 0x34, status: hypothesis, text: "553a54..553a65                       ; count = (end-begin)/0x34, controlIndex 範囲チェック"}
  - {target: 0x5538f0, status: hypothesis, text: "553a79 call 0x5538f0                 ; current = w·x"}
  - {target: 0x54, status: hypothesis, text: "553a90 fsub DWORD PTR [esp+0x54]     ; delta = target - current"}
  - {target: 0x54f6c0, status: hypothesis, text: "553ab1 call 0x54f6c0                 ; entry = controlWeights[controlIndex]"}
  - {target: 0x552730, status: hypothesis, text: "553ab8 call 0x552730                 ; entry(1×M) → 転置 M×1 を temp へ"}
  - {target: 0x552310, status: hypothesis, text: "553ad2 call 0x552310                 ; out2 = temp * delta"}
  - {target: 0x551da0, status: hypothesis, text: "553ae4 call 0x551da0                 ; blockCell += out2"}
  - {target: 00552730, status: hypothesis, text: "- `FUN_00552730`（0x552730）は転置コピー: `5527ac add edi,1; 5527af fld DWORD PTR [ecx+edi*4-4]; 5527b3 fstp DWORD PTR [eax+ebp*4]`（転置先 dims は `[esi+4]×[esi]` で `FUN_00552240` に渡す）。 [確定(命令)]"}
  - {target: 00552310, status: hypothesis, text: "- `FUN_00552310`（0x552310）は行列×スカラ: `552384 fld DWORD PTR [esi]; 552386 fmul DWORD PTR [esp+0x1c]; 55238a fstp DWORD PTR [ebx]`（`[esp+0x1c]` = 第 2 スタック引数 = delta）。 [確定(命令)]"}
  - {target: 00551da0, status: hypothesis, text: "- `FUN_00551da0`（0x551da0）は同次元チェック後、`551e44 fld DWORD PTR [ebx]; 551e46 fadd DWORD PTR [esi]; 551e48 fstp DWORD PTR [esi]` で `this += arg`（要素ごと加算）。 [確定(命令)]"}
  - {target: 005221c0, status: hypothesis, text: "- `FUN_005221c0(npc, outBlock)`（0x5221c0）: `552880(outBlock)` で 50/30/50/0 次元を初期化。NPC に RACE が無い（`[esi+0xe8]==0`）なら `5538d0()`（`5538e3 add eax,0x8`、`DAT_00b39b80+8` を返す）を `FUN_005528f0` で複製。RACE がある場合は `vtable+0x128(0x45)` の戻りで `NPC+0x168` か `NPC+0x108` を選び（`5221fe..522206`）、`FUN_00552990(race+0x29c, npcBlock, outBlock, 0, 0.0)` を呼ぶ（`52220c..522222`）。 [確定(命令)]"}
  - {target: 00552990, status: hypothesis, text: "- `FUN_00552990`（0x552990）は引数 `(param_1, param_2, param_3=出力, param_4=0, param_5=0.0)`。2×2 の 4 セルについて出力 dims を `param_1` から取って確保し、`param_4==0` 経路では `FUN_00552530(this=param_1セル, temp, param_2セル)` の結果を `param_3` へ `FUN_005520e0` でコピー（`552c9e..552cb7`）。 [確定(命令)]"}
  - {target: 00552530, status: hypothesis, text: "- `FUN_00552530`（0x552530）は `temp[i] = param_2[i] + param_1[i]`（`5525e9 fld DWORD PTR [ebx]; 5525eb fadd DWORD PTR [esi]; 5525ed fstp DWORD PTR [ebp+0x0]`）。よって **`FUN_00552990` の利用経路（param_4=0, param_5=0）は `out = RACE既定 + NPC係数` の要素ごと和**。片方 null なら他方を `FUN_005528f0` で複製。 [確定(命令)]"}
  - {target: 0xa2faa8, status: hypothesis, text: "4. selector==0（`0xa2faa8 = 0.0f`、実測）のときだけ、顔モデルの virtual call 後に **`FUN_00558840` を `param_2 = BlockB`（ローカル delta ブロック）, `param_4 = 1.0f`（`5c6728 fld1; 5c6732 fstp [esp]`）, `param_5 = 0`（`5c672f push 0`）で呼ぶ**（`5c672d..5c6741`; 引数スタックは `push 0` / `push 1.0` / `push ebp` / `lea ecx,[esp+0x3c]`=`BlockB`）。つまり即時 EGM 適用は **全ブロックではなく増分 `BlockB` のみ**を加える（現在のメッシュは既に旧形状を保持している前提）。 [確定(命令)]"}
  - {target: 005c6860, status: hypothesis, text: "- `FUN_005c6860`（0x5c6860）は `FUN_00552990` で `RACE+NPC` のローカルブロックを作り、`FUN_005538f0` で現在値 `c = w·x` を取得する（decompiled 331638-331716 / 実命令 `5c6a03 call 0x5538f0`）。 [確定(命令)]"}
  - {target: 0xa4, status: hypothesis, text: "- 選択された上限 `S`（`RACE+0xa4` か 3.0 / `RACE+0xa0` か 5.0、5c6860 内 `5c6948..5c697a`）に対し:"}
  - {target: 0xa6d3c8, status: hypothesis, text: "- selector!=0（Tone）: `u0 = (c - (-10.0)) / 20.0 = (c + 10) / 20`（EXE `0xa6d3c8 = -10.0` double、`0xa46e48 = 20.0` double）。"}
  - {target: 0x10, status: hypothesis, text: "- Q 内に 2 本のモード配列（stride 0x10）: slot0 の `begin=[Q+8], end=[Q+0xc]`、slot1 の `begin=[Q+0x18], end=[Q+0x1c]`（`5589e4..558a14`, `558ac0..558b2f`）。各要素は **0x14 B のモードレコード**で個数 = `(end-begin)/0x14`（`0x66666667 sar 3` の divide-by-20 マジック）。 [確定(命令)]"}
  - {target: 0x10, status: hypothesis, text: "- 外側ループ `uStack_74` は 0,0x10 の 2 回（slot=0,1、`558aa8..558ab2`, `559137..559145`）。slot ごとに参照する係数セルは `param_2 + slot*0x18`（`558b53 lea edx,[esi+esi*2]; 558b5d lea esi,[eax+edx*8]`; `558b78..558b94` は `esi+0` を cell0、`slot=1` は `param_2+0x18=cell1`）。 [確定(命令)]"}
  - {target: 0xa64b60, status: hypothesis, text: "- slot のレコード数は cell.rows 以下でなければエラー: `558a14 cmp [ecx],ebx; 558a16 jb 558ae3` → 文字列 `\"FaceGen - Tried to apply a coordinate that did not match the EGM basis.\"`（0xa64b60）。cell0 rows=50、cell1 rows=30 なので **slot0 の個数 ≤50、slot1 の個数 ≤30**。EGM の S=50/A=30 と一意に対応。 [確定(命令)]"}
  - {target: 0x14, status: hypothesis, text: "- レコード選択・係数参照は **同一インデックス m**: セル要素アドレス `edi = cell.data + cell.cols * m * 4`（`558b8e..558bce`; cols=1）と EGM レコード `begin + 0x14*m`（`558c37 mov edx,[esi+4]; 558c3a mov eax,[esp+0x2c]; 558c3e mov esi,[edx+eax+8]`）が同じ `m` を使う。モード名テーブル・並び替えは無い。 [確定(命令)]"}
  - {target: 00557e60, status: hypothesis, text: "- **FGTS（cell2, 50 floats）→ EGT 50 モード（`FUN_00557e60` が `param_2 + 0x30` を指す。EGT 側エラー文字列 `\"FaceGen - Tried to apply a coordinate that did not match the EGT basis.\"`）**"}
  - {target: 00558840, status: hypothesis, text: "`FUN_00558840`（0x558840、`ret 0x10` = 4 スタック引数）の引数: [確定(命令)]"}
  - {target: 0x18, status: hypothesis, text: "[E+4]      = param_2 = 係数ブロック（4×0x18 コンテナ）"}
  - {target: 0xb4, status: hypothesis, text: "[E+8]      = param_3 = オブジェクト（+0xb4 にメッシュ/ロック情報、+8 に頂点数）"}
  - {target: 0x3f800000, status: hypothesis, text: "[E+12]     = param_4 = float 重み（全呼出で 1.0 = 0x3f800000; 5c6390 は fld1 で push）"}
  - {target: 0x20, status: hypothesis, text: "558b97 mov ecx,[esp+0x20]       ; this"}
  - {target: 0x94, status: hypothesis, text: "558bd3 fmul DWORD PTR [esp+0x94]; * param_4"}
  - {target: 0x14, status: hypothesis, text: "558be9 fstp DWORD PTR [esp+0x14]; fVar4 = x[m] * param_4 * scale[m]"}
  - {target: 0x14, status: hypothesis, text: "558bef fcomp DWORD PTR [esp+0x14]"}
  - {target: 0x44, status: hypothesis, text: "558bf5 test ah,0x44"}
  - {target: 0x559122, status: hypothesis, text: "558bf8 jnp 0x559122             ; fVar4 == 0 ならモード全体を skip"}
  - {target: 0x14, status: hypothesis, text: "- モードレコード（0x14 B）の消費フィールド: [確定(命令)]"}
  - {target: 0x00, status: hypothesis, text: "record+0x00  f32   scale（EGM ファイルのモード scale）"}
  - {target: 0x08, status: hypothesis, text: "record+0x08  s16*  delta_begin（V×3 の s16 配列）"}
  - {target: 0x0c, status: hypothesis, text: "record+0x0c  s16*  delta_end（末尾ポインタ; 境界チェック用）"}
  - {target: 0x04, status: hypothesis, text: "record+0x04/+0x10 は 558840 では未参照（ロード側 0x6f0a00 がベクタ領域を初期化）"}
  - {target: 0xc, status: hypothesis, text: "558c42 cmp esi,[edx+eax+0xc]        ; record+0xc が end"}
  - {target: 0x6, status: hypothesis, text: "558c/558d.. add esi,0x6; add dst,0xc; 頂点数分ループ"}
  - {target: 0x54, status: hypothesis, text: "- 書き込み先: `param_5 != 0` なら `base=param_5`、`param_5 == 0` なら `local_64`（virtual `+0x54` の頂点配列）または `local_30`（`FUN_00728b60` が返した頂点バッファ、stride `local_2c`）。`local_64` が非 0 のときは更新後に `local_30 + stride*i` へコピーする二重バッファ経路（`558d14..558d2e`, `558f5e..558f78`）。全経路で式は `v' = base + (float)(int16)delta * fVar4`。 [確定(命令)]"}
  - {target: 0x15aa8, status: hypothesis, text: "imperial/head  366644  1275  461   36  6  0x15aa8    0x59094    0x59834  True (461)"}
  - {target: 0x178f8, status: hypothesis, text: "khajiit/head   413625  1501  319   35  6  0x178f8    0x64a51    0x64fb9  True (319)"}
  - {target: 0x1ccb0, status: hypothesis, text: "argonian/head  525474  1918 1022   35  8  0x1ccb0    0x7f41b    0x804a2  True (1022)"}
  - {target: 006f4b50, status: hypothesis, text: "- ファイル上の 1 レコード: `Md` = `u32 N + label[N] + f32 scale + V×(s16 dx,dy,dz)`（1 本 `4+N+4+V*6` B）、`Ms` = `u32 N + label[N] + i32 L + i32[L] VtxIdxList`（1 本 `4+N+4+4*L` B）。Ms の全 `L` の合計が `K` に一致し、VtxIdxList は元メッシュ頂点 `0..V-1` を指す。V+K 頂点の後半 K 個は Ms 各エントリの移動先（target）頂点で、パーサ `FUN_006f4b50` が Ms エントリの `+0x1c` に累積開始 index（初期値 `V`、各エントリで `+L`; decompiled 532936 `local_f8=local_50` → 533036 `entry+0x1c=local_f8` → 533066 `local_f8 += L`）を保存する。 [確定(命令)]"}
  - {target: 00559330, status: hypothesis, text: "- `FUN_00559330`（0x559330）の TRI ロード:"}
  - {target: 006f4b50, status: hypothesis, text: "- `FUN_006f4b50` で TRI 本体をパース（`5595e3 call 0x6f4b50`）、`FUN_006f1080` の総頂点数からメッシュ頂点数（`word[[this+8]+0x10+0xb4+8]`）を引いた **K を `[this+8]+0x18` に保存**し、`K*0xc` 配列を `[this+8]+0x14` に確保して追加 K 頂点をコピー（`559720..5597ed`、decompiled 257492-257519）。 [確定(命令)]"}
  - {target: 0x1c, status: hypothesis, text: "- ラベル付きモーフ集合は `[this+8]+0x1c` に格納（`5596c0..5596d3` / `5596f0..55971b` の `FUN_0075fa90` 先 = `+0x1c`）。分岐 `559699 cmp BYTE PTR [esp+0x4f4],0` が非 0 なら `FUN_0055c3f0`（TRI の Md 先頭ラベル `\"HairMorph\"` だけを 12 B 差分オブジェクトへ抜粋）、0 なら `FUN_0055b000`（全ラベル）を構築（decompiled 257487-257534, 259120-259230）。 [確定(命令)]"}
  - {target: 0055b000, status: hypothesis, text: "- `FUN_0055b000`（0x55b000）のラベル分類 [確定(命令)]:"}
  - {target: 00b11ff0, status: hypothesis, text: "- 4 テーブル: 表情 13 件 `PTR_s_Anger_00b11ff0`（Anger/Fear/Happy/Sad/Surprise/DispAnger1..4/DispHappy1..4）→ `+0x8`、修飾 17 件 `PTR_s_BlinkLeft_00b12028`（BlinkLeft/Right, BrowDown/In/Up Left/Right, LookDown/Left/Right/Up, SquintLeft/Right, HeadPitch/Roll/Yaw）→ `+0xc`、音素 16 件 `PTR_s_Aah_00b12070`（Aah..W）→ `+0x10`、カスタム 1 件 `PTR_s_VampireMorph_00b12024`（VampireMorph）→ `+0x14`。ポインタ配列の実体は PE VA 0xb11ff0/0xb12028/0xb12070/0xb12024 で参照文字列を全件確認（`/tmp/opencode/v942_dis_extra.txt` + PE .rdata 読み）。"}
  - {target: 0055a0c0, status: hypothesis, text: "- 各ラベルについて、**Md（分子列）を先に** `FUN_0055a0c0` オブジェクト（vtable `0xa64c48`、`+4`=float3 差分配列、`+8`=個数 = V）へ、**Ms（統計列）を後に** `FUN_0055a010` オブジェクト（vtable `0xa64c58`、`+4`=int VtxIdxList、`+8`=L、`+0xc`=K 追加頂点の開始 index）へ構築し、同じラベルに両方あれば Ms が上書きして `\"Statistical and Differential FaceGen morphs found for ... Only statistical will be used.\"` を出す（decompiled 258414-258587, 258589-258824）。 [確定(命令)]"}
  - {target: 0xa64c48, status: hypothesis, text: "VA 0xa64c48 (Md 用, FUN_0055a0c0 が設定): slot0=0x55a150, slot+4=0x55a3b0, slot+8=0x55a190"}
  - {target: 0xa64c58, status: hypothesis, text: "VA 0xa64c58 (Ms 用, FUN_0055a010 が設定): slot0=0x55a6b0, slot+4=0x55a800, slot+8=0x55a6f0"}
  - {target: 0xa64ccc, status: hypothesis, text: "VA 0xa64ccc (TRI モーフ表 FUN_0055b000 本体): slot+0x18=0x55ae70(表情表), +0x1c=0x55ae90(修飾表), +0x20=0x55aeb0(音素表), +0x24=0x55aed0(VampireMorph 表)"}
  - {target: 0055a3b0, status: hypothesis, text: "- **Md 適用（`FUN_0055a3b0`, vtable+4）**（`/tmp/opencode/v942_55a150_6b0.txt`）: arg1 = 出力頂点ディスクリプタ `{float* base(+0), int stride(+4), ...}`、arg2 = 頂点数上限（`min(arg2, this.count)` に clamp）、arg4(float) = 重み（arg3 は本関数では未参照）。`weight` は 0..1 のみ受付（`fldz`/`fld1` 比較 `55a3cd..55a3eb`）。`this` の `+4` の float3 差分配列 (V 個) を先頭から順に `weight` 倍し、`base` を `stride` 間隔で走査した対応する頂点の XYZ に **加算**する（`55a45a fmul st(1)` → `55a477 fadd` 等）。`0x55a190`（vtable+8）も同じく float3 差分×weight を頂点バッファへ加算する別引数形。 [確定(命令)]"}
  - {target: 0055a800, status: hypothesis, text: "- **Ms 適用（`FUN_0055a800`, vtable+4）**（`/tmp/opencode/v942_55a800_b000.txt`、decompiled 258196-258233）: arg1 同じ頂点ディスクリプタ、arg2 は非 0 チェック、arg3 = ソース頂点配列を `vtable+0x54` で返すオブジェクト、arg4(float) = 重み（0..1 を検査）。`this` の VtxIdxList[k] で宛先頂点 idx を取り、`source[idx]` と追加頂点 `source[base+k]` から `dest[idx] += (source[base+k] - source[idx]) * weight` を計算する（`55a883..55a8e9` で差 `fsub` → `fmul st(1)` → `fadd`）。`0x55a6f0`（vtable+8）は同じ式を直接頂点バッファポインタに対して行う変種。 [確定(命令)]"}
  - {target: 0055d1b0, status: hypothesis, text: "- `FUN_0055d1b0`（0x55d1b0、decompiled 259752-259867）が頭部ノードの顔アニメーション更新で、`FUN_00728b60` によりメッシュ頂点バッファをロックし、`FUN_005508f0`（ベース頂点コピー）後、顔コントローラ `(**(code **)(*param_1 + 0x9c))()` の重みを読んで次を呼ぶ: [確定(命令)]"}
  - {target: 0055caa0, status: hypothesis, text: "- `FUN_0055caa0`（0x55caa0）: 音素 0..15、重みはコントローラ `vtable+0x68(i)`、モーフ表 `vtable+0x20`（=0x55aeb0）→ 個別モーフ `vtable+4` 呼出（decompiled 259431-259458）。"}
  - {target: 0055c850, status: hypothesis, text: "- `FUN_0055c850`（0x55c850）: 表情 0..12、重みはコントローラ `vtable+0x54(i)`、表 `vtable+0x18`（=0x55ae70）→ 個別モーフ `vtable+4` 呼出（decompiled 259330-259357）。実呼出 `55c8e5 call edx` は `push weight; push [esi+0x14]; push [esi+0x18]; push &esi+4` → `call [morphVt+4]`（`/tmp/opencode/v942_55c850.txt`）。"}
  - {target: 0055c900, status: hypothesis, text: "- `FUN_0055c900`（0x55c900）: 修飾 0..16、重みはコントローラ `vtable+0x5c`（8/11・9/10 は相互連動あり）、表 `vtable+0x1c`（=0x55ae90）→ `vtable+4` 呼出（decompiled 259361-259427）。"}
  - {target: 0055cb50, status: hypothesis, text: "- `FUN_0055cb50`（0x55cb50）: VampireMorph（index 0）、重みはコントローラ `vtable+0x70(0)`、表 `vtable+0x24`（=0x55aed0）→ `vtable+4` 呼出（decompiled 259462-259489）。"}
  - {target: 005539e0, status: hypothesis, text: "- **EGM スライダ経路 `FUN_005539e0` → `FUN_00558840` は TRI の `[this+8]+0x1c` や追加頂点 `+0x14`・Md/Ms を参照しない**（`FUN_00558840` が読むのは `[this+8]+8` の EGM オブジェクト Q と係数ブロック cell0/1 のみ）。`FUN_0055d1b0` 側も係数ブロックや si.ctl を参照しない。 [確定(命令)]"}
  - {target: 0x43ede9, status: hypothesis, text: "- `param_4`: 変位全体のスカラ倍率。`fVar4 = x[m] * param_4 * scale[m]` の第 2 因子。直接呼出 7 箇所（`0x43ede9`, `0x47b3d5`, `0x47c18c`, `0x527b95`, `0x5598a0`, `0x5c6741`, `0x5c753b`）すべて `fld1`/`0x3f800000` = `1.0f`。 [確定(命令)]"}
  - {target: 0x55a3b0, status: hypothesis, text: "- `param_5`: 基準頂点配列の任意ポインタ（非 null ならその頂点座標を base に取り、null なら in-place バッファ）。全 7 呼出で `push 0` = NULL。`param_5` は TRI の 0..1 重みではなく、TRI 側の重みは Md/Ms 適用メソッド（`0x55a3b0`/`0x55a800` 等）の末尾 float 引数。 [確定(命令)]"}
  - {target: 5960941e, status: hypothesis, text: "mode  0 scale=9.5960941e-06 res sym=319.5 anti=27962.3"}
  - {target: 5123758e, status: hypothesis, text: "mode 49 scale=5.5123758e-07 res sym=547.9 anti=23278.6"}
  - {target: 5274489e, status: hypothesis, text: "mode 50 scale=2.5274489e-06 res sym=24546.7 anti=260.9"}
  - {target: 9132424e, status: hypothesis, text: "mode 51 scale=1.9132424e-06 res sym=29058.9 anti=307.7"}
  - {target: 5137247e, status: hypothesis, text: "mode 79 scale=4.5137247e-07 res sym=21576.0 anti=560.3"}
  - {target: 0x14, status: hypothesis, text: "全セル（FGGS/FGGA/FGTS）を 0、`param_4=1.0` とすると、全モードで `fVar4 = 0 * 1.0 * scale[m] = 0`。`558bed fldz; 558bef fcomp [esp+0x14]; 558bf5 test ah,0x44; 558bf8 jnp 559122` により全モードが skip され、80 モード和 = `[0.0, 0.0, 0.0]`（上記 Python 出力）。変位は厳密に 0。 [確定(命令)]"}
  - {target: 00558840, status: hypothesis, text: "- `FUN_00558840` の slot ループは cell0（offset 0x00）と cell1（offset 0x18）のみを参照し、cell2（FGTS, offset 0x30）は読まない（`558b53..558b5d` の `slot*0x18`）。したがって `FGTS[0]=1.0`, `FGGS=FGGA=0` では EGM 変位は全モード 0 になる（式中 `x[0]`/`x[1]` がすべて 0）。 [確定(命令)]（式・命令列より）"}
  - {target: 0x14, status: hypothesis, text: "TRI の 559330 は K 頂点を [this+8]+0x14(K)/+0x18 に、Md/Ms モーフ表を [this+8]+0x1c に格納。"}
  - {target: 0xa64c48, status: hypothesis, text: "Md=differential は vtable 0xa64c48 (0x55a3b0/0x55a190, float3 差分×重み加算)、"}
  - {target: 0xa64c58, status: hypothesis, text: "Ms=statistical は vtable 0xa64c58 (0x55a800/0x55a6f0, VtxIdxList の頂点を K 頂点 target へ重みで線形補間)。"}
  - {target: 0xa0, status: hypothesis, text: "- **RACE+0xa0 / RACE+0xa4 のフィールド由来と分岐選択の意味**: 5c6390/5c6860 は `0xfae` 値 2 個の比較で `RACE+0xa4`（既定 3.0）と `RACE+0xa0`（既定 5.0）を切り替えるが、この 2 フィールドを ESM のどの RACE サブレコードから書くか、`0xfae` の 2 比較元（`[objective]` か pane か）の UI 的意味は本レーンで追っていない。値の読み方と式は [確定(命令)]、意味は [部分確定]。"}
  - {target: 0x14, status: hypothesis, text: "- **EGM ランタイム 0x14 B レコードの `+0x04` / `+0x10`**: `FUN_00558840` は `+0/+8/+0xc` のみ使用。ロード側 `0x6f0a00` は `+0x8/+0xc/+0x10` のベクタ領域を初期化するが、`+0x04` の意味と `+0x10` の容量/終端の区別は未確定（本経路の式には不要）。"}
  - {target: 0055b000, status: hypothesis, text: "- **TRI Md/Ms の label→頂点インデックス写像の完全展開と重み源**: `FUN_0055b000`/`FUN_0055c3f0` が構築する各ラベルの `+0x4/+0x8/+0xc` 配列の型・キーは確定したが、`FUN_0055d1b0` のどのタイマ/状態がどのラベル重み（コントローラ vtable+0x54/0x5c/0x68/0x70）を立てるか、修飾 8/11・9/10 の連動先（`FUN_0054f5e0`）の詳細は未追跡（独立経路・適用関数の所在は [確定(命令)]）。"}
  - {target: 00557e60, status: hypothesis, text: "- **EGT 側の変位式全体**: cell2/FGTS が EGT 50 モードへ渡ることは `FUN_00557e60` の `param_2+0x30` 参照と EGT エラー文字列で確認したが、EGT の RGB s8 合成式・`param_4` の詳細は本レーンの依頼範囲外として展開していない [部分確定]。"}
  - {target: 0x55a3b0, status: hypothesis, text: "- TRI の Md/Ms（表情・瞬き・視線）は形状スライダと別系統（Md は差分加算 0x55a3b0/0x55a190、Ms は K 頂点 target への補間 0x55a800/0x55a6f0）。chargen の 50/30 係数経路へ混ぜない。"}
  - {target: 0xa0, status: hypothesis, text: "2. 続きの RE が必要なら: (a) `RACE+0xa0/+0xa4` の ESM ローダ側と既定 3.0/5.0 の UI 分岐条件の解読、(b) `FUN_00557e60`/EGT の Tone 変位式、(c) TRI Md/Ms のラベル別頂点表と 55d1b0 の重み更新源（会話・瞬きタイマ）の確定。"}
値表: claims.tsv#48636-48753, targets.tsv

# v942 — FaceGen 適用経路（UI 値 → 係数コンテナ → EGM 変位・TRI 分離・左右対称）（Lane AI）

計測日: 2026-12-16。Lane AI（read-only RE。`app/`・`rust/`・`docs/` は編集せず、commit なし）。
正典: `/mnt/d/re/Oblivion.exe`（1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、`/mnt/d/re/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`）、`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`、ゲームデータ `.../Oblivion/Data/*.bsa`。
参照済み既存成果物: `tmp/re/v928_facegen_struct.md`、`tmp/re/v937_si_ctl.md`、`tmp/re/v938_egm_targets.md`、`docs/evidence/295/facegen_arrays.md`。
抽出物: `/tmp/opencode/v928_bsa/`（使用）、`tools/BSAFileExtractor/extracted/facegen/si.ctl`（使用）。probe: `/tmp/opencode/v942_slice.py`、`/tmp/opencode/v942_egm_sym.py`、`/tmp/opencode/v942_sictl.py`、`/tmp/opencode/v942_mirror_parity.py`、`/tmp/opencode/v942_nc_check.py`、`/tmp/opencode/v942_tri_layout.py`。逆アセンブル抜粋: `/tmp/opencode/v942_dis_windows.txt`、`/tmp/opencode/v942_dis_extra.txt`、`/tmp/opencode/v942_55a150_6b0.txt`、`/tmp/opencode/v942_55a800_b000.txt`、`/tmp/opencode/v942_55c850.txt`。

---

## 質問

1. スライダ UI 値（0..1、Tone は -10..+10 変換）→ 係数コンテナ（FGGS/FGGA/FGTS = 50/30/50 floats）→ si.ctl 行ベクトル（基底重み）の式を、`FUN_005c6390` / `FUN_005539e0` / `FUN_005523c0` / `FUN_00552310` / `FUN_00551da0` / `FUN_005538f0` の命令から確定する。RACE 既定値の合成（`FUN_00552990` / `FUN_005221c0`）と初期値（`FUN_005c6860`）も。
2. 50 次元基底が EGM のどのモーフ群（S=50 / A=30）に掛かるか、FGGA 30 次元・FGTS 50 次元の割り当て。
3. EGM 頂点への変位の与え方（加算か法線方向か、正規化、scale、s16 delta 展開）を `FUN_00558840` の命令列で確定。頂点ごとのモード寄与小単位（EGM の vertex-morph レコード）と全体係数の関係。
4. TRI の `Ms` / `Md` と重み引数（`param_4`/`param_5`）の役割（TRI の表情・stat モーフはスライダ形状モーフと独立か、どこで適用されるか）。
5. 左右対称の扱い（対称スライダの複製・対称性、FGGS と FGGA の使われ方の差）。

陰性対照（必須）: 1 本だけ 1.0 で変位がその基底のみから出ること（式・係数で机上確認）、全 0 で変位 0。

停止条件: 基底の並びが EGM のモーフ順と一致しなければ対応表の所在を書いて止まる／変位がシェーダ側ならシェーダ名を出して止まる。

---

## 事実

### 0. 入力データ実測（補助）

`/tmp/opencode/v942_sictl.py` の出力（`si.ctl` 338,421 B、sha256 先頭 `4f3f63d3e0dde332`）: [確定(命令)]

```text
len 338421 magic b'FRCTL001'
header dwords 2001060901 81 50 30 50 0
group 0 cnt 56 M 50 end_off 0x3226
group 1 cnt 26 M 30 end_off 0x416e
group 2 cnt 33 M 50 end_off 0x5ec1
group 3 cnt 0 M 0 end_off 0x5ec5
tail bytes 314160
group 0 norms: min 1.000000 max 1.000000 mean 1.000000 median 1.000000  (|norm2-1|<1e-3: 56/56)
group 1 norms: min 1.000000 max 1.000000 mean 1.000000 median 1.000000  (26/26)
group 2 norms: min 0.998609 max 1.001323 mean 0.999983 median 1.000071  (31/33 が |norm2-1|<1e-3)
rec 0 'Brow Ridge - high / low' norm2=1.000000
```

`/tmp/opencode/v942_egm_sym.py` の実測（BSA 抽出済み 3 種族、TRI/EGM パースは末尾残余 0 B を assert）: [確定(命令)]

```text
Imperial EGM V=1736 S=50 A=30 ver=2001060901 / TRI V=1275 K=461 T=2402 Md=36 Ms=6 / V==TRI.V+TRI.K True
Khajiit  EGM V=1820 S=50 A=30 ver=2001060901 / TRI V=1501 K=319 T=2608 Md=35 Ms=6 / V==TRI.V+TRI.K True
Argonian EGM V=2940 S=50 A=30 ver=2001060901 / TRI V=1918 K=1022 T=2802 Md=35 Ms=8 / V==TRI.V+TRI.K True
EGT 3 種族とも R=256 C=256 S=50 A=0 TextureBasisVersion=81
```

- EGM のモード列はファイル順で `S=50` 個（0..49）→ `A=30` 個（50..79）。各モード = `f32 scale` + `V×3 s16`。ファイル長式 `64+80*(4+V*6)` に一致（v928 の実測再確認）。 [確定(命令)]
- BSA からの抽出 offset/size_field（v928 §2 / v938 §4.1 の実測値; 抽出後は `/tmp/opencode/v928_bsa/meshes_characters_*`）: [確定(命令)]

```text
ファイル                                     BSA   off          size_field  抽出後bytes  sha256先頭16
imperial/headhuman.egm                       Obl   369083459    780642      833664       95a768f51bf2ba4a
khajiit/headkhajiit.egm                      Obl   378517352    782702      873984       3669e0c9ff514aba
argonian/headargonian.egm                    Obl   334116768    1191181     1411584      1dea452fcec5462d
imperial/headhuman.tri                       Obl   373003269    143836      366644       3f14fec816dc1395
khajiit/headkhajiit.tri                      Obl   382453227    128484      413625       b499e5192be97076
argonian/headargonian.tri                    Obl   338328179    145627      525474       89e1f7004b56c301
imperial/headhuman.egt                       Obl   369864101    3084994     9830664      a2b7a2239f2127fb
khajiit/headkhajiit.egt                      Obl   379300054    3093550     9830664      b2495cdabb01a7b0
argonian/headargonian.egt                    Obl   335307949    2918852     9830664      ab306cba4e1ab1ad
```

---

### 1. 係数ブロックの 4 コンテナと次元

- 係数ブロックは **4 個の行列コンテナ（stride 0x18）を 2×2 に並べた 96 B**。1 コンテナのレイアウトは `+0x00=rows(int32), +0x04=cols(int32), +0x0c=data(float*), +0x10=end(float*)`。 [確定(命令)]
- 次元設定 `FUN_00552880`（0x552880）の命令（`/tmp/opencode/v942_fn_552880.txt`）:

```text
552892 push 0x32
552894 mov DWORD PTR [esi],0x32          ; cell0 rows=50
55289a mov DWORD PTR [esi+0x4],0x1       ; cell0 cols=1
5528b1 mov DWORD PTR [esi+0x18],0x1e     ; cell1 rows=30
5528b8 mov DWORD PTR [esi+0x1c],0x1      ; cell1 cols=1
5528cf mov DWORD PTR [esi+0x30],0x32     ; cell2 rows=50
5528d6 mov DWORD PTR [esi+0x34],0x1      ; cell2 cols=1
（cell3 offset 0x48 は未設定 = 0 次元）
```

- したがって 4 セルの内容は次の通り（ESM タグ長・EGM/EGT ヘッダ・下記消費者で一致）: [確定(命令)]

```text
cell k   block offset  dims (rows×cols)  実体             EGM/EGT 側の対応
0        0x00          50×1              FGGS (200 B)     EGM 対称モード 0..49   (slot0)
1        0x18          30×1              FGGA (120 B)     EGM 非対称モード 50..79 (slot1)
2        0x30          50×1              FGTS (200 B)     EGT 対称モード 0..49   (テクスチャ)
3        0x48          0×1 (未使用)       (なし)           テクスチャ非対称 A=0
```

- コンテナは **M×1 の列ベクトル**（rows=M, cols=1）。`FUN_005523c0` は entry（1×M 行ベクトル）とセル（M×1 列ベクトル）の行列積で 1×1 のスカラを作る。 [確定(命令)]

---

### 2. UI 値 → 係数コンテナ更新の式（質問 1）

#### 2.1 UI → スライダ目標値（`FUN_005c6390`）

`FUN_005ca010`（0x5ca010）は 90 個の `call 0x5c93f0` を持つ（`grep -c 'call   0x5c93f0' /tmp/opencode/v942_fn_5ca010.txt` → `90`）。`FUN_005c93f0` は引数 `param_5`/`param_6` から `user7 (0xfb5)=param_5+1`、`user8 (0xfb6)=param_6` を書き、Shape 55 本（selector=0, control 0..54） / Tone 29 本（selector=1, control `{0..19,22..26,28..31}`） / 非モーフ 6 本（selector=-1）を供給する（v937 の全件表と一致）。 [確定(命令)]

`FUN_005c6390`（0x5c6390）の UI 値→目標値変換: [確定(命令)]

```text
5c64e7 push 0xfb6
5c64ec call 0x588bd0          ; user8 (selector) 取得
5c64f1 call 0x9828c0          ; float→int
5c64f6 test eax,eax
5c64ff push 0xfae             ; user0 (UI 値 0..1)
5c6504 jne 0x5c6539           ; selector != 0 → Tone 分岐
```

Shape（selector==0）分岐 `5c6506..5c6537`:

- 比較対象の 2 個の `0xfae` 値が一致する場合は `S = RACE+0xa4`（>0 のとき）それ以外 `3.0f`（EXE VA `0xa46c30`、実測 `3.0`）、不一致なら `S = RACE+0xa0`（>0 のとき）それ以外 `5.0f`（EXE VA `0xa31e2c`、実測 `5.0`）。 [確定(命令)]（分岐選択の意味は未確認）
- 目標値 `t = 2*S*u0 - S = S*(2*u0 - 1)`。FPU 命令の実測（`/tmp/opencode/v942_fn_5c6390.txt` 105-133 行）:

```text
5c650f fld  DWORD PTR [esp+0x14]   ; S
5c6513 fld  st(0)
5c6515 fchs                        ; -S
5c6517 fstp DWORD PTR [esp+0x18]
5c651b fld  DWORD PTR [esp+0x1c]   ; u0
5c651f fldz
5c6521 fsub st(1),st               ; (u0-0)/1 を作る
5c6523 fld1
5c6525 fsubrp st(1),st
5c6527 fdivp st(1),st
5c651f..5c652d                      ; S, -S, u0
5c652f fsubp st(3),st              ; 2S
5c6533 fmulp st(2),st              ; 2S*u0
5c6535 faddp st(1),st              ; 2S*u0 - S
```

Tone（selector!=0）分岐 `5c6539..5c6556`:

```text
5c6550 fmul QWORD PTR ds:0xa46e48   ; 20.0 (double 実測 20.0)
5c6556 fsub QWORD PTR ds:0xa3f3e8   ; 10.0 (double 実測 10.0)
```

- 目標値 `t = 20*u0 - 10`（区間 -10..+10）。 [確定(命令)]
- `5c65c0 call 0x5539e0` の引数はスタックから `(arg1=ローカル係数ブロック, arg2=selector, arg3=0, arg4=controlIndex, arg5=t)`（`5c656b` で push したスロットを `fstp [esp]` で t に上書きし、`5c65a1` controlIndex、`5c65a2` 0、`5c65b7` selector、`5c65bf` ブロック、`5c65c5 add esp,0x14`）。 [確定(命令)]

#### 2.2 現在値（`FUN_005538f0`）

- `FUN_005539e0` の前に、`FUN_005538f0(block, selector, 0, controlIndex)` が呼ばれる（0x5538f0、`553a79 call 0x5538f0`）。 [確定(命令)]
- `FUN_005538f0` は `k = arg3 + arg2*2` を取り（`553919..553922 lea ebx,[eax+ecx*2]`）、`DAT_00b39b80+0x88+k*0x10` の control 配列から `FUN_0054f6c0(this, controlIndex)`（0x54f6c0、entry stride `0x34`、`54f6f0 imul eax,eax,0x34`）で entry を得て、`FUN_005523c0(entry, &temp, block+k*0x18)` を呼び、`temp` の先頭 float を返す（`55398b call 0x5523c0; 5539a8 mov edx,[esi+0xc]; 5539af fld DWORD PTR [edx]`）。 [確定(命令)]
- `FUN_005523c0`（0x5523c0）は通常の行列積: `out = entry(1×M) × blockCell(M×1)`。事前に `entry.cols == blockCell.rows` を検査（`5523d2 cmp eax,[ebp]`）、内部で

```text
5524d5 fld  DWORD PTR [ecx+eax*4]   ; blockCell[k][c]
5524dc fmul DWORD PTR [edx+edi*4-4] ; entry[r][k]
5524e0 fadd DWORD PTR [ecx+eax*4]   ; out[r][c] += ...
5524e3 fstp DWORD PTR [ecx+eax*4]
```

を k=0..entry.cols-1 分行う。entry は 1×M なので `out` は 1×1（`5523d2` の後に `FUN_00552240` で out を `[esi] × [ebp+4]` = `1×1` に確保）。 [確定(命令)]

- よって現在値は `c = w_{k,i} · x_k`（`w` は si.ctl の行ベクトル、`x_k` はセル k の M 要素列ベクトル）。 [確定(命令)]

#### 2.3 更新（`FUN_005539e0` / `FUN_00552310` / `FUN_00551da0`）

`FUN_005539e0`（0x5539e0）の手順: [確定(命令)]

```text
553a2f lea edi,[ebp+eax*2]          ; k = arg3 + arg2*2
553a33 shl esi,0x4                  ; esi = k*16
553a38 mov eax,[esi+ecx+0x8c]       ; group k entry vector begin
553a47 mov ecx,[esi+ecx+0x90]       ; end
553a54..553a65                       ; count = (end-begin)/0x34, controlIndex 範囲チェック
553a79 call 0x5538f0                 ; current = w·x
553a90 fsub DWORD PTR [esp+0x54]     ; delta = target - current
553ab1 call 0x54f6c0                 ; entry = controlWeights[controlIndex]
553ab8 call 0x552730                 ; entry(1×M) → 転置 M×1 を temp へ
553ad2 call 0x552310                 ; out2 = temp * delta
553ae4 call 0x551da0                 ; blockCell += out2
```

- `FUN_00552730`（0x552730）は転置コピー: `5527ac add edi,1; 5527af fld DWORD PTR [ecx+edi*4-4]; 5527b3 fstp DWORD PTR [eax+ebp*4]`（転置先 dims は `[esi+4]×[esi]` で `FUN_00552240` に渡す）。 [確定(命令)]
- `FUN_00552310`（0x552310）は行列×スカラ: `552384 fld DWORD PTR [esi]; 552386 fmul DWORD PTR [esp+0x1c]; 55238a fstp DWORD PTR [ebx]`（`[esp+0x1c]` = 第 2 スタック引数 = delta）。 [確定(命令)]
- `FUN_00551da0`（0x551da0）は同次元チェック後、`551e44 fld DWORD PTR [ebx]; 551e46 fadd DWORD PTR [esi]; 551e48 fstp DWORD PTR [esi]` で `this += arg`（要素ごと加算）。 [確定(命令)]

したがって更新式は（M=50 for k=0/2、M=30 for k=1）:

```text
k = selector*2 + 0         ; UI では selector=0 → k=0 (FGGS), selector=1 → k=2 (FGTS)
c = w_{k,i} · x_k
t = (selector==0) ? S*(2*u0 - 1) : 20*u0 - 10
x_k ← x_k + (t - c) * w_{k,i}        ; 成分 j: x_k[j] += (t - c) * w_{k,i}[j]
```

- si.ctl の各 w は実測で `||w||² = 1`（group0 56/56、group1 26/26、group2 31/33 が 1±1e-3、最小 0.998609 / 最大 1.001323）。したがって `w_{k,i} · x_k(new) = c + (t-c)*||w||² = t` となり、**1 本のスライダ更新は w 方向の直交射影（1 手で目標値に一致）**。コード側に明示的 normalize は無い。 [確定(命令)]（データ実測 + 式）
- UI からは `selector=0, param3=0` → k=0、`selector=1, param3=0` → k=2 のみ。k=1（FGGA）・k=3 は UI 経路から呼ばれない（`FUN_005539e0` の k 計算に param3 があるが `5c65a2 push 0` 固定）。 [確定(命令)]

#### 2.4 RACE 既定値の合成と NPC ブロック書戻し（`FUN_00552990` / `FUN_005221c0`）

- `FUN_005221c0(npc, outBlock)`（0x5221c0）: `552880(outBlock)` で 50/30/50/0 次元を初期化。NPC に RACE が無い（`[esi+0xe8]==0`）なら `5538d0()`（`5538e3 add eax,0x8`、`DAT_00b39b80+8` を返す）を `FUN_005528f0` で複製。RACE がある場合は `vtable+0x128(0x45)` の戻りで `NPC+0x168` か `NPC+0x108` を選び（`5221fe..522206`）、`FUN_00552990(race+0x29c, npcBlock, outBlock, 0, 0.0)` を呼ぶ（`52220c..522222`）。 [確定(命令)]
- `FUN_00552990`（0x552990）は引数 `(param_1, param_2, param_3=出力, param_4=0, param_5=0.0)`。2×2 の 4 セルについて出力 dims を `param_1` から取って確保し、`param_4==0` 経路では `FUN_00552530(this=param_1セル, temp, param_2セル)` の結果を `param_3` へ `FUN_005520e0` でコピー（`552c9e..552cb7`）。 [確定(命令)]
- `FUN_00552530`（0x552530）は `temp[i] = param_2[i] + param_1[i]`（`5525e9 fld DWORD PTR [ebx]; 5525eb fadd DWORD PTR [esi]; 5525ed fstp DWORD PTR [ebp+0x0]`）。よって **`FUN_00552990` の利用経路（param_4=0, param_5=0）は `out = RACE既定 + NPC係数` の要素ごと和**。片方 null なら他方を `FUN_005528f0` で複製。 [確定(命令)]
- `FUN_005c6390` はこの合成をローカルブロック `BlockA`（frame `local_cc`）で作り（`5c6430..5c643d`）、`5539e0` で更新する。その後:
  1. `FUN_005221c0` で `BlockC = RACE + NPC旧`（frame `auStack_6c`）を作る（`5c65e3..5c65f5`）。
  2. `FUN_00552c10(BlockC, BlockA, BlockB)` で `BlockB = BlockA - BlockC` を作る（frame `local_12c`; `552c9e..552ca7` の `FUN_00552630` は `this - arg2` を計算、`FUN_005520e0` で `BlockB` へコピー; `552630` は `*pfVar3 = *pfVar4 - *pfVar2`）。 [確定(命令)]
  3. NPC の係数ブロックへ `FUN_00552990(BlockB, NPCblock, NPCblock, 0, 0.0)` で `BlockB` を加算（`5c6614..5c6633`）。 [確定(命令)]
  4. selector==0（`0xa2faa8 = 0.0f`、実測）のときだけ、顔モデルの virtual call 後に **`FUN_00558840` を `param_2 = BlockB`（ローカル delta ブロック）, `param_4 = 1.0f`（`5c6728 fld1; 5c6732 fstp [esp]`）, `param_5 = 0`（`5c672f push 0`）で呼ぶ**（`5c672d..5c6741`; 引数スタックは `push 0` / `push 1.0` / `push ebp` / `lea ecx,[esp+0x3c]`=`BlockB`）。つまり即時 EGM 適用は **全ブロックではなく増分 `BlockB` のみ**を加える（現在のメッシュは既に旧形状を保持している前提）。 [確定(命令)]

#### 2.5 初期値（`FUN_005c6860`）

- `FUN_005c6860`（0x5c6860）は `FUN_00552990` で `RACE+NPC` のローカルブロックを作り、`FUN_005538f0` で現在値 `c = w·x` を取得する（decompiled 331638-331716 / 実命令 `5c6a03 call 0x5538f0`）。 [確定(命令)]
- 選択された上限 `S`（`RACE+0xa4` か 3.0 / `RACE+0xa0` か 5.0、5c6860 内 `5c6948..5c697a`）に対し:
  - selector==0（Shape）: `u0 = (c - (-S)) / (S - (-S)) = (c + S) / (2S)`（decompiled `fVar1 = ((float)fVar5 - -fVar1) / (fVar1 - -fVar1)`）。
  - selector!=0（Tone）: `u0 = (c - (-10.0)) / 20.0 = (c + 10) / 20`（EXE `0xa6d3c8 = -10.0` double、`0xa46e48 = 20.0` double）。
  - 戻りは `fVar1 * 1.0 + 0.0`。 [確定(命令)]
- これは 2.1/2.2 の順変換の厳密な逆写像（Shape: `c=S(2u-1)`、Tone: `c=20u-10`）。 [確定(命令)]

---

### 3. 基底 50/30/50 と EGM/EGT モーフ群の対応（質問 2）

- EGM ファイル: `S=50` 対称モーフ（先頭） + `A=30` 非対称モーフ（続き）。各モードは `f32 scale + V×3 s16 delta`。実測 3 種族とも S=50/A=30。 [確定(命令)]
- EGT ファイル: `S=50` 対称テクスチャ統計モード（`A=0`）、`R=256 C=256`、各モード `f32 scale + R*C*3 s8`。 [確定(命令)]
- `FUN_00558840` の実行時 EGM オブジェクト配置（`this+8` → `[P+8]=Q`）:
  - Q 内に 2 本のモード配列（stride 0x10）: slot0 の `begin=[Q+8], end=[Q+0xc]`、slot1 の `begin=[Q+0x18], end=[Q+0x1c]`（`5589e4..558a14`, `558ac0..558b2f`）。各要素は **0x14 B のモードレコード**で個数 = `(end-begin)/0x14`（`0x66666667 sar 3` の divide-by-20 マジック）。 [確定(命令)]
  - 外側ループ `uStack_74` は 0,0x10 の 2 回（slot=0,1、`558aa8..558ab2`, `559137..559145`）。slot ごとに参照する係数セルは `param_2 + slot*0x18`（`558b53 lea edx,[esi+esi*2]; 558b5d lea esi,[eax+edx*8]`; `558b78..558b94` は `esi+0` を cell0、`slot=1` は `param_2+0x18=cell1`）。 [確定(命令)]
  - slot のレコード数は cell.rows 以下でなければエラー: `558a14 cmp [ecx],ebx; 558a16 jb 558ae3` → 文字列 `"FaceGen - Tried to apply a coordinate that did not match the EGM basis."`（0xa64b60）。cell0 rows=50、cell1 rows=30 なので **slot0 の個数 ≤50、slot1 の個数 ≤30**。EGM の S=50/A=30 と一意に対応。 [確定(命令)]
- レコード選択・係数参照は **同一インデックス m**: セル要素アドレス `edi = cell.data + cell.cols * m * 4`（`558b8e..558bce`; cols=1）と EGM レコード `begin + 0x14*m`（`558c37 mov edx,[esi+4]; 558c3a mov eax,[esp+0x2c]; 558c3e mov esi,[edx+eax+8]`）が同じ `m` を使う。モード名テーブル・並び替えは無い。 [確定(命令)]
- したがって:
  - **FGGS（cell0, 50 floats）→ EGM 対称モーフ 0..49（slot0）**
  - **FGGA（cell1, 30 floats）→ EGM 非対称モーフ 50..79（slot1）**
  - **FGTS（cell2, 50 floats）→ EGT 50 モード（`FUN_00557e60` が `param_2 + 0x30` を指す。EGT 側エラー文字列 `"FaceGen - Tried to apply a coordinate that did not match the EGT basis."`）**
  - cell3（0 次元）は未使用（EGT A=0）。 [確定(命令)]

---

### 4. EGM 頂点変位の命令列（質問 3）

`FUN_00558840`（0x558840、`ret 0x10` = 4 スタック引数）の引数: [確定(命令)]

```text
ecx        = this（顔モデルオブジェクト）
[E+4]      = param_2 = 係数ブロック（4×0x18 コンテナ）
[E+8]      = param_3 = オブジェクト（+0xb4 にメッシュ/ロック情報、+8 に頂点数）
[E+12]     = param_4 = float 重み（全呼出で 1.0 = 0x3f800000; 5c6390 は fld1 で push）
[E+16]     = param_5 = float* 任意の基準頂点配列（全呼出で 0）
```

- 実際のモード適用ループ（`/tmp/opencode/v942_fn_558840.txt`）:

```text
558b8e mov edx,[esi+4]          ; cell.cols (=1)
558b94 imul edx,ebp             ; * mode index m
558b97 mov ecx,[esp+0x20]       ; this
558b9b lea edi,[eax+edx*4]      ; &cell.data[m]（eax=cell.data）
558bce fld DWORD PTR [edi]      ; x[slot][m]
558bd3 fmul DWORD PTR [esp+0x94]; * param_4
558be2 fmul DWORD PTR [ecx+eax] ; * EGM record[m].scale（record+0）
558be9 fstp DWORD PTR [esp+0x14]; fVar4 = x[m] * param_4 * scale[m]
558bed fldz
558bef fcomp DWORD PTR [esp+0x14]
558bf5 test ah,0x44
558bf8 jnp 0x559122             ; fVar4 == 0 ならモード全体を skip
```

- モードレコード（0x14 B）の消費フィールド: [確定(命令)]

```text
record+0x00  f32   scale（EGM ファイルのモード scale）
record+0x08  s16*  delta_begin（V×3 の s16 配列）
record+0x0c  s16*  delta_end（末尾ポインタ; 境界チェック用）
record+0x04/+0x10 は 558840 では未参照（ロード側 0x6f0a00 がベクタ領域を初期化）
```

- 頂点ごとの delta 展開（`fVar4 != 0` 時、全分岐共通）:

```text
558c37 mov edx,[esi+4]              ; record array begin
558c3e mov esi,[edx+eax+8]          ; psVar18 = record[m].delta_begin (record+8)
558c42 cmp esi,[edx+eax+0xc]        ; record+0xc が end
... 各頂点:
558ca9 movsx eax,WORD PTR [esi]     ; dx (s16)
558cac..558cbf fild; fmul fVar4; fadd [base+0]   ; x' = base.x + dx*fVar4
558ccd movsx edx,WORD PTR [esi+2]   ; dy
558ce0..558ce7 fild; fmul fVar4; fadd [base+4]; fstp [dst+4]
558cf4 movsx ecx,WORD PTR [esi+4]   ; dz
558d0a..558d11 fild; fmul fVar4; fadd [base+8]; fstp [dst+8]
558c/558d.. add esi,0x6; add dst,0xc; 頂点数分ループ
```

  - **加算（既存頂点座標 float に加える）**。法線方向・正規化・clamp は無い（`fadd` のみ）。 [確定(命令)]
  - delta 配列は **頂点番号を明示しない密配列**（モードごとに V 個の `(s16 dx,dy,dz)` を順番に消費）。EGM ファイルの `V×3 s16` そのもの。 [確定(命令)]
  - `fVar4 = 0` のモードは `558bf8 jnp 559122` で丸ごと skip。モード間・slot 間はすべて加算合成（`559122..559145` で mode++, slot++）。 [確定(命令)]
  - 書き込み先: `param_5 != 0` なら `base=param_5`、`param_5 == 0` なら `local_64`（virtual `+0x54` の頂点配列）または `local_30`（`FUN_00728b60` が返した頂点バッファ、stride `local_2c`）。`local_64` が非 0 のときは更新後に `local_30 + stride*i` へコピーする二重バッファ経路（`558d14..558d2e`, `558f5e..558f78`）。全経路で式は `v' = base + (float)(int16)delta * fVar4`。 [確定(命令)]
  - `FUN_00558840` は EGM 未ロード時に `FUN_00558770`→`FUN_006f0a00` で遅延ロード（`5588b8..5588d8`, `558963..55898b`; v928 記載の経路を再確認）。 [確定(命令)]

- モード寄与小単位と全体係数の関係: 各モードレコードは「scale + 全 V 頂点分の s16×3 delta 配列」を持ち、全体係数 `x[slot][m]` がそのモード全体を一様に `x[m]*param_4*scale[m]` 倍する。頂点ごとの個別係数は持たない（V 頂点すべてに同じ fVar4 を掛ける）。 [確定(命令)]

---

### 5. TRI の Ms / Md と重み引数（質問 4）

#### 5.1 TRI ファイル内の Md / Ms と K 頂点（実測）

- TRI ヘッダ: `FRTRI003` + `V,T,Q,LV,LS,X,ext,Md,Ms,K`（各 i32）+ reserved 16 B。頂点 `(V+K)×3 f32` の後に三角形・ラベル・テクスチャ座標・Md/Ms データ。実測 Imperial `V=1275,T=2402,Md=36,Ms=6,K=461`、Khajiit `V=1501,T=2608,Md=35,Ms=6,K=319`、Argonian `V=1918,T=2802,Md=35,Ms=8,K=1022`。`EGM V = TRI V + K` が 3 種族で一致（1736/1820/2940）。 [確定(命令)]
- `/tmp/opencode/v942_tri_layout.py` の実測（BSA 抽出 3 ファイル、末尾残余 0 B を assert）: [確定(命令)]

```text
file            len     V     K    Md Ms  Md offset  Ms offset  end      sum(Ms.L)==K
imperial/head  366644  1275  461   36  6  0x15aa8    0x59094    0x59834  True (461)
khajiit/head   413625  1501  319   35  6  0x178f8    0x64a51    0x64fb9  True (319)
argonian/head  525474  1918 1022   35  8  0x1ccb0    0x7f41b    0x804a2  True (1022)
Imperial Ms: BlinkLeft L=34, BlinkRight 33, LookDown 82, LookUp 108, SquintLeft 102, SquintRight 102
Argonian Ms: BlinkLeft 43, BlinkRight 43, LookDown 240, LookLeft 158, LookRight 158, LookUp 256, SquintLeft 62, SquintRight 62
Ms の VtxIdxList は全インデックスが 0 <= idx < V（例 Imperial max=1062 < 1275）
Md の scale 範囲: Imperial 7.813e-06..4.919e-05、Khajiit 5.860e-06..8.000e-05、Argonian 4.259e-06..6.958e-05
```

- ファイル上の 1 レコード: `Md` = `u32 N + label[N] + f32 scale + V×(s16 dx,dy,dz)`（1 本 `4+N+4+V*6` B）、`Ms` = `u32 N + label[N] + i32 L + i32[L] VtxIdxList`（1 本 `4+N+4+4*L` B）。Ms の全 `L` の合計が `K` に一致し、VtxIdxList は元メッシュ頂点 `0..V-1` を指す。V+K 頂点の後半 K 個は Ms 各エントリの移動先（target）頂点で、パーサ `FUN_006f4b50` が Ms エントリの `+0x1c` に累積開始 index（初期値 `V`、各エントリで `+L`; decompiled 532936 `local_f8=local_50` → 533036 `entry+0x1c=local_f8` → 533066 `local_f8 += L`）を保存する。 [確定(命令)]
- `FUN_00559330`（0x559330）の TRI ロード:
  - `FUN_006f4b50` で TRI 本体をパース（`5595e3 call 0x6f4b50`）、`FUN_006f1080` の総頂点数からメッシュ頂点数（`word[[this+8]+0x10+0xb4+8]`）を引いた **K を `[this+8]+0x18` に保存**し、`K*0xc` 配列を `[this+8]+0x14` に確保して追加 K 頂点をコピー（`559720..5597ed`、decompiled 257492-257519）。 [確定(命令)]
  - ラベル付きモーフ集合は `[this+8]+0x1c` に格納（`5596c0..5596d3` / `5596f0..55971b` の `FUN_0075fa90` 先 = `+0x1c`）。分岐 `559699 cmp BYTE PTR [esp+0x4f4],0` が非 0 なら `FUN_0055c3f0`（TRI の Md 先頭ラベル `"HairMorph"` だけを 12 B 差分オブジェクトへ抜粋）、0 なら `FUN_0055b000`（全ラベル）を構築（decompiled 257487-257534, 259120-259230）。 [確定(命令)]
- `FUN_0055b000`（0x55b000）のラベル分類 [確定(命令)]:
  - 4 テーブル: 表情 13 件 `PTR_s_Anger_00b11ff0`（Anger/Fear/Happy/Sad/Surprise/DispAnger1..4/DispHappy1..4）→ `+0x8`、修飾 17 件 `PTR_s_BlinkLeft_00b12028`（BlinkLeft/Right, BrowDown/In/Up Left/Right, LookDown/Left/Right/Up, SquintLeft/Right, HeadPitch/Roll/Yaw）→ `+0xc`、音素 16 件 `PTR_s_Aah_00b12070`（Aah..W）→ `+0x10`、カスタム 1 件 `PTR_s_VampireMorph_00b12024`（VampireMorph）→ `+0x14`。ポインタ配列の実体は PE VA 0xb11ff0/0xb12028/0xb12070/0xb12024 で参照文字列を全件確認（`/tmp/opencode/v942_dis_extra.txt` + PE .rdata 読み）。
  - 各ラベルについて、**Md（分子列）を先に** `FUN_0055a0c0` オブジェクト（vtable `0xa64c48`、`+4`=float3 差分配列、`+8`=個数 = V）へ、**Ms（統計列）を後に** `FUN_0055a010` オブジェクト（vtable `0xa64c58`、`+4`=int VtxIdxList、`+8`=L、`+0xc`=K 追加頂点の開始 index）へ構築し、同じラベルに両方あれば Ms が上書きして `"Statistical and Differential FaceGen morphs found for ... Only statistical will be used."` を出す（decompiled 258414-258587, 258589-258824）。 [確定(命令)]

#### 5.2 実行時 vtable と適用メソッド（Md と Ms は別クラス）

- PE .rdata の vtable 実測（ファイル `/mnt/d/re/Oblivion.exe`、VA 読み）: [確定(命令)]

```text
VA 0xa64c48 (Md 用, FUN_0055a0c0 が設定): slot0=0x55a150, slot+4=0x55a3b0, slot+8=0x55a190
VA 0xa64c58 (Ms 用, FUN_0055a010 が設定): slot0=0x55a6b0, slot+4=0x55a800, slot+8=0x55a6f0
VA 0xa64ccc (TRI モーフ表 FUN_0055b000 本体): slot+0x18=0x55ae70(表情表), +0x1c=0x55ae90(修飾表), +0x20=0x55aeb0(音素表), +0x24=0x55aed0(VampireMorph 表)
```

- **Md 適用（`FUN_0055a3b0`, vtable+4）**（`/tmp/opencode/v942_55a150_6b0.txt`）: arg1 = 出力頂点ディスクリプタ `{float* base(+0), int stride(+4), ...}`、arg2 = 頂点数上限（`min(arg2, this.count)` に clamp）、arg4(float) = 重み（arg3 は本関数では未参照）。`weight` は 0..1 のみ受付（`fldz`/`fld1` 比較 `55a3cd..55a3eb`）。`this` の `+4` の float3 差分配列 (V 個) を先頭から順に `weight` 倍し、`base` を `stride` 間隔で走査した対応する頂点の XYZ に **加算**する（`55a45a fmul st(1)` → `55a477 fadd` 等）。`0x55a190`（vtable+8）も同じく float3 差分×weight を頂点バッファへ加算する別引数形。 [確定(命令)]
- **Ms 適用（`FUN_0055a800`, vtable+4）**（`/tmp/opencode/v942_55a800_b000.txt`、decompiled 258196-258233）: arg1 同じ頂点ディスクリプタ、arg2 は非 0 チェック、arg3 = ソース頂点配列を `vtable+0x54` で返すオブジェクト、arg4(float) = 重み（0..1 を検査）。`this` の VtxIdxList[k] で宛先頂点 idx を取り、`source[idx]` と追加頂点 `source[base+k]` から `dest[idx] += (source[base+k] - source[idx]) * weight` を計算する（`55a883..55a8e9` で差 `fsub` → `fmul st(1)` → `fadd`）。`0x55a6f0`（vtable+8）は同じ式を直接頂点バッファポインタに対して行う変種。 [確定(命令)]

#### 5.3 呼び出し元とスライダ形状経路との独立性

- `FUN_0055d1b0`（0x55d1b0、decompiled 259752-259867）が頭部ノードの顔アニメーション更新で、`FUN_00728b60` によりメッシュ頂点バッファをロックし、`FUN_005508f0`（ベース頂点コピー）後、顔コントローラ `(**(code **)(*param_1 + 0x9c))()` の重みを読んで次を呼ぶ: [確定(命令)]
  - `FUN_0055caa0`（0x55caa0）: 音素 0..15、重みはコントローラ `vtable+0x68(i)`、モーフ表 `vtable+0x20`（=0x55aeb0）→ 個別モーフ `vtable+4` 呼出（decompiled 259431-259458）。
  - `FUN_0055c850`（0x55c850）: 表情 0..12、重みはコントローラ `vtable+0x54(i)`、表 `vtable+0x18`（=0x55ae70）→ 個別モーフ `vtable+4` 呼出（decompiled 259330-259357）。実呼出 `55c8e5 call edx` は `push weight; push [esi+0x14]; push [esi+0x18]; push &esi+4` → `call [morphVt+4]`（`/tmp/opencode/v942_55c850.txt`）。
  - `FUN_0055c900`（0x55c900）: 修飾 0..16、重みはコントローラ `vtable+0x5c`（8/11・9/10 は相互連動あり）、表 `vtable+0x1c`（=0x55ae90）→ `vtable+4` 呼出（decompiled 259361-259427）。
  - `FUN_0055cb50`（0x55cb50）: VampireMorph（index 0）、重みはコントローラ `vtable+0x70(0)`、表 `vtable+0x24`（=0x55aed0）→ `vtable+4` 呼出（decompiled 259462-259489）。
  - 全呼出で重みは `0.0 < w <= 1.0` のときだけ適用（例 `55c87b fldz; 55c87c fcom; 55c88c fld1; fcompp`）。この float 重みが Md/Ms 適用メソッドの第 4 引数 `param_5` 相当（0..1）で、Md は差分加算、Ms は target への線形補間になる。 [確定(命令)]
- **EGM スライダ経路 `FUN_005539e0` → `FUN_00558840` は TRI の `[this+8]+0x1c` や追加頂点 `+0x14`・Md/Ms を参照しない**（`FUN_00558840` が読むのは `[this+8]+8` の EGM オブジェクト Q と係数ブロック cell0/1 のみ）。`FUN_0055d1b0` 側も係数ブロックや si.ctl を参照しない。 [確定(命令)]
- `FUN_00558840` の `param_4`/`param_5` の役割（TRI の重みとは別物）: [確定(命令)]
  - `param_4`: 変位全体のスカラ倍率。`fVar4 = x[m] * param_4 * scale[m]` の第 2 因子。直接呼出 7 箇所（`0x43ede9`, `0x47b3d5`, `0x47c18c`, `0x527b95`, `0x5598a0`, `0x5c6741`, `0x5c753b`）すべて `fld1`/`0x3f800000` = `1.0f`。 [確定(命令)]
  - `param_5`: 基準頂点配列の任意ポインタ（非 null ならその頂点座標を base に取り、null なら in-place バッファ）。全 7 呼出で `push 0` = NULL。`param_5` は TRI の 0..1 重みではなく、TRI 側の重みは Md/Ms 適用メソッド（`0x55a3b0`/`0x55a800` 等）の末尾 float 引数。 [確定(命令)]
- 以上より TRI の表情（Md）・stat/瞬き（Ms）は **EGM の 50/30 スライダ形状モーフとは独立**。形状は `FUN_00558840` が EGM 80 モードを連続係数 `x[m]` で線形合成、表情/stat は `FUN_0055d1b0` 系が TRI ラベルモーフ（Md 差分オブジェクトまたは Ms 統計オブジェクト）を 0..1 の重み・別頂点バッファで適用する。 [確定(命令)]

---

### 6. 左右対称の扱い（質問 5）

- EGM/EGT/TRI のモードデータには左右の頂点対が **両方とも格納済み**。実行時 `FUN_00558840` はミラー複製や符号反転を行わず、レコードの V 個の s16×3 をそのまま頂点順に加算する（§4 の命令列に x→-x 変換は無い）。 [確定(命令)]
- TRI 頂点座標から x ミラー対（`(-x,y,z)` との距離 < 1e-4、中心面の自己対称頂点を含む）を求め、EGM のモード別 delta のミラー変換を `/tmp/opencode/v942_mirror_parity.py` で実測（残差は成分和; `sym(-dx,+dy,+dz)` と `anti(+dx,-dy,-dz)` の平均）: [確定(命令)]

```text
== Imperial mirror_pairs(base)=1275/1275
   S0..49 parity_correct=50/50 mean_res sym(-dx,+dy,+dz)=556.3 anti(+dx,-dy,-dz)=31427.6
   A0..29 parity_correct=30/30 mean_res sym(-dx,+dy,+dz)=26942.8 anti(+dx,-dy,-dz)=492.8
   mode  0 scale=9.5960941e-06 res sym=319.5 anti=27962.3
   mode  1 scale=7.176312e-06 res sym=297.5 anti=29618.6
   mode 49 scale=5.5123758e-07 res sym=547.9 anti=23278.6
   mode 50 scale=2.5274489e-06 res sym=24546.7 anti=260.9
   mode 51 scale=1.9132424e-06 res sym=29058.9 anti=307.7
   mode 79 scale=4.5137247e-07 res sym=21576.0 anti=560.3
== Khajiit mirror_pairs(base)=1501/1501
   S0..49 parity_correct=50/50 mean_res sym(-dx,+dy,+dz)=886.4 anti(+dx,-dy,-dz)=30399.0
   A0..29 parity_correct=30/30 mean_res sym(-dx,+dy,+dz)=27380.9 anti(+dx,-dy,-dz)=791.5
== Argonian mirror_pairs(base)=1918/1918
   S0..49 parity_correct=50/50 mean_res sym(-dx,+dy,+dz)=1023.9 anti(+dx,-dy,-dz)=31407.9
   A0..29 parity_correct=30/30 mean_res sym(-dx,+dy,+dz)=28876.5 anti(+dx,-dy,-dz)=944.5
```

  - **EGM 対称モード 0..49 は鏡像パリティ `(-dx, +dy, +dz)`**、**非対称モード 50..79 は逆パリティ `(+dx, -dy, -dz)`** を持つ（3 種族とも 50/50・30/30 モードで正しいパリティの残差が 1 桁以上小さい）。 [確定(命令)]
  - 残差の非ゼロは TRI の継ぎ目重複頂点・近似ミラー対・s16 量子化による [部分確定]（反対パリティの数万 s16 とは明確に分離）。
- UI は左右 2 本に複製せず、**1 機能 1 スライダ**（Shape 55 本、その他に Tone 29 本・非モーフ 6 本）。対称モードのベクトル自体が両側の頂点 delta を持ち、パリティで左右対称変形を作る。コードに左右反転コピーやミラー頂点生成は無い。 [確定(命令)]
- **FGGS（cell0, 50）と FGGA（cell1, 30）の使われ方の差**:
  - 両者とも `FUN_00558840` で同じ式・同じ頂点に加算される（slot0/1 で順に適用）。 [確定(命令)]
  - UI スライダの更新（`FUN_005539e0`）は `k=0`（Shape/FGGS）と `k=2`（Tone/FGTS）しか触らない。k=1（FGGA）は UI から更新されず、ESM の NPC/RACE 既定ブロック（FGGA 120 B、5 例とも非ゼロ; v928）の値がそのまま使われる。 [確定(命令)]
  - Tone スライダは k=2（FGTS）で EGT（テクスチャ統計 50 モード）に作用し、EGM 形状（cell0/1）には作用しない。 [確定(命令)]

---

## 陰性対照

### NC-1: 1 モードだけ係数 1.0 → 変位はそのモード基底のみ

Imperial EGM（V=1736, S=50, A=30）に対し、係数ベクトルを `x[slot0][0]=1.0`、他 79 モード = 0.0、`param_4=1.0` とする机上計算を `python3 /tmp/opencode/v942_nc_check.py` で実施: [確定(命令)]

```text
NC1 mode0 scale 9.596094059816096e-06 delta0 (-5298, -5584, -2761)
NC1 v0 displacement [-0.050840106328905676, -0.05358458923001308, -0.02649481569915224]
mode0 alone [-0.050840106328905676, -0.05358458923001308, -0.02649481569915224]
equals mode0 alone? True
NC1b mode50 alone v0 [0.010433309231302701, 0.010605175759337726, 0.0034802971927092585]
         expected      [0.010433309231302701, 0.010605175759337726, 0.0034802971927092585]
```

- 80 モード全体の和（coeff[0]=1, 他 0）は mode0 単独と完全一致し、他 79 モードは `fVar4=0` で `558bf8 jnp` により skip される。非対称側も mode50 単独で同様に mode50 のみの寄与になる。 [確定(命令)]

- 対応する命令: `558bce` で `cell.data[m]` を読み、`558bd3` で `param_4`、`558be2` で `record[m].scale` を掛け、`558bed..558bf8` で 0 なら skip。したがって 1 本だけ 1.0 なら変位はその基底（そのモードの V 頂点 delta×scale）のみから出る。 [確定(命令)]
- スライダ経路由由の確認（別解釈）: `si.ctl` group0 rec0 `Brow Ridge - high / low` の w（50 要素、`||w||²=0.999999763493`）で、`x=0` から Shape `u0=1.0`, `S=3.0`（target=3.0）を適用すると `x_new = (3-0)w = 3w`、`w·x_new = 2.99999929048`。`x=w` から target=3.0 なら `delta=2.00000023651`, `x_new=3.00000023651*w`（`w` の定数倍）, `w·x_new=2.99999952699`。重みが単位ノルムなので更新は w 方向のみに 1 手で一致する。 [確定(命令)]（`/tmp/opencode/v942_nc_check.py` と同一の Python 演算）

### NC-2: 全係数 0 → 変位 0

全セル（FGGS/FGGA/FGTS）を 0、`param_4=1.0` とすると、全モードで `fVar4 = 0 * 1.0 * scale[m] = 0`。`558bed fldz; 558bef fcomp [esp+0x14]; 558bf5 test ah,0x44; 558bf8 jnp 559122` により全モードが skip され、80 モード和 = `[0.0, 0.0, 0.0]`（上記 Python 出力）。変位は厳密に 0。 [確定(命令)]

### NC-3: 誤ったセル（FGTS）だけ非 0 → EGM 形状変位 0

- `FUN_00558840` の slot ループは cell0（offset 0x00）と cell1（offset 0x18）のみを参照し、cell2（FGTS, offset 0x30）は読まない（`558b53..558b5d` の `slot*0x18`）。したがって `FGTS[0]=1.0`, `FGGS=FGGA=0` では EGM 変位は全モード 0 になる（式中 `x[0]`/`x[1]` がすべて 0）。 [確定(命令)]（式・命令列より）

---

## 判定

```text
条件1 UI 値→目標値→si.ctl 行ベクトル→係数コンテナ更新の式を命令付きで確定
      → PASS。Shape t=S*(2u0-1) (S=RACE+a4/3.0 か RACE+a0/5.0)、Tone t=20u0-10。
        k=selector*2+param3; c=w·x; x_k += (t-c)*w（w は単位ノルムで w·x_new=t）。
        FUN_005523c0=行列積、FUN_00552730=転置、FUN_00552310=スカラ倍、FUN_00551da0=加算。
条件2 RACE 既定値の合成と初期値
      → PASS。FUN_00552990 は out=race+npc（要素ごと和; param_4=0,param_5=0 経路）。
        FUN_005221c0 は 552880 で 50/30/50/0 初期化後、race 不在なら 5538d0 複製、在れば 552990。
        FUN_005c6860 は c=w·x から Shape u0=(c+S)/(2S)、Tone u0=(c+10)/20。
条件3 50/30/50 基底と EGM/EGT モーフ群の対応（停止条件1の確認含む）
      → PASS（停止条件1は非該当）。cell0/FGGS 50 → EGM 対称 0..49 (slot0)、
        cell1/FGGA 30 → EGM 非対称 50..79 (slot1)、cell2/FGTS 50 → EGT 50。
        係数 index m と EGM record index m は同一 offset 計算で 1:1、並び替えなし。
条件4 EGM 変位の命令列（加算・scale・s16 展開、法線/正規化なし）
      → PASS（停止条件2は非該当）。CPU 命令 fVar4=x[m]*param_4*scale[m]、
        v += (float)(int16)delta * fVar4 を V 頂点順に加算。シェーダではない。
条件5 TRI Md/Ms と param_4/param_5 の役割
      → PASS。FUN_00558840 の param_4=全体倍率（7 呼出すべて 1.0）、param_5=任意の基準頂点配列（全呼出 0）。
        TRI の 559330 は K 頂点を [this+8]+0x14(K)/+0x18 に、Md/Ms モーフ表を [this+8]+0x1c に格納。
        Md=differential は vtable 0xa64c48 (0x55a3b0/0x55a190, float3 差分×重み加算)、
        Ms=statistical は vtable 0xa64c58 (0x55a800/0x55a6f0, VtxIdxList の頂点を K 頂点 target へ重みで線形補間)。
        両者は 55d1b0 系が顔コントローラの重み (0<w<=1) で別途適用し、EGM スライダ形状経路とは独立。
条件6 左右対称・FGGS/FGGA の差
      → PASS。EGM 対称 0..49 は (-dx,+dy,+dz) パリティ、非対称 50..79 は (+dx,-dy,-dz)。
        実行時はミラー処理なし（両側の delta をそのまま加算）。UI は k=0/2 のみ更新、
        k=1(FGGA) は ESM NPC/RACE 既定値のみ。
陰性対照1 1 本だけ 1.0 で変位がその基底のみ
      → PASS。Imperial mode0 x=1 の v0 変位 = (-0.0508401,-0.0535846,-0.0264948)、
        80 モード和が mode0 単独と一致（他 79 は fVar4=0 で skip）。
陰性対照2 全 0 で変位 0
      → PASS。全モード fVar4=0、sum=[0.0,0.0,0.0]。
```

停止条件の該当有無:
- **基底の並びと EGM モーフ順の不一致**: **該当なし**。`FUN_00558840` は slot0/1 の各モード m で係数 `cell[slot].data[m*cols]` と EGM `record[m]` を同じ m で参照し（`558b8e..558bce`, `558c37..558c46`）、ファイル順 `S=50`（0..49）→ `A=30`（50..79）と cell0/cell1 の次元が一致する。対応表の不在・不一致は無い。
- **変位がシェーダ側**: **該当なし**。変位は `FUN_00558840` 内の x86/x87 命令で頂点 float 配列へ直接加算される（`558ca9..558d11` 等）。シェーダ名は存在しない。

---

## 未確認

- **RACE+0xa0 / RACE+0xa4 のフィールド由来と分岐選択の意味**: 5c6390/5c6860 は `0xfae` 値 2 個の比較で `RACE+0xa4`（既定 3.0）と `RACE+0xa0`（既定 5.0）を切り替えるが、この 2 フィールドを ESM のどの RACE サブレコードから書くか、`0xfae` の 2 比較元（`[objective]` か pane か）の UI 的意味は本レーンで追っていない。値の読み方と式は [確定(命令)]、意味は [部分確定]。
- **EGM ランタイム 0x14 B レコードの `+0x04` / `+0x10`**: `FUN_00558840` は `+0/+8/+0xc` のみ使用。ロード側 `0x6f0a00` は `+0x8/+0xc/+0x10` のベクタ領域を初期化するが、`+0x04` の意味と `+0x10` の容量/終端の区別は未確定（本経路の式には不要）。
- **`FUN_005538d0` が返す `DAT_00b39b80+8` のフォールバックブロック**: RACE 不在時（`FUN_005221c0`）や `param_2==0` 時に使われるが、その中身がゼロ初期化か si.ctl tail 由来かを本レーンでは解析していない（呼出は存在することのみ [確定(命令)]）。
- **TRI Md/Ms の label→頂点インデックス写像の完全展開と重み源**: `FUN_0055b000`/`FUN_0055c3f0` が構築する各ラベルの `+0x4/+0x8/+0xc` 配列の型・キーは確定したが、`FUN_0055d1b0` のどのタイマ/状態がどのラベル重み（コントローラ vtable+0x54/0x5c/0x68/0x70）を立てるか、修飾 8/11・9/10 の連動先（`FUN_0054f5e0`）の詳細は未追跡（独立経路・適用関数の所在は [確定(命令)]）。
- **左右ミラー残差の非ゼロ原因**: EGM 対称モードのミラー差は、TRI に同一座標の重複頂点（継ぎ目）があることと s16 量子化によるものと推定。完全一致ペアを一意に決める頂点対応表は未作成 [部分確定]。
- **EGT 側の変位式全体**: cell2/FGTS が EGT 50 モードへ渡ることは `FUN_00557e60` の `param_2+0x30` 参照と EGT エラー文字列で確認したが、EGT の RGB s8 合成式・`param_4` の詳細は本レーンの依頼範囲外として展開していない [部分確定]。

---

## 次

1. **#288 への適用示唆（実装向け）**:
   - スライダ更新は `x_k[j] += (t - w·x_k) * w[j]`（k=0 Shape/FGGS 50、k=2 Tone/FGTS 50、k=1 FGGA 30 は既定値保持）。si.ctl 重みは単位ノルムなので `w·x_new = t` を 1 手で満たせる。
   - 初期値は `RACE係数 + NPC係数` の要素ごと和（50/30/50）、UI 表示値は Shape `(c+S)/(2S)`、Tone `(c+10)/20`。
   - EGM 形状は cell0 の 50 モード（EGM 0..49, 対称）と cell1 の 30 モード（EGM 50..79, 非対称）を `coeff*scale*s16_delta` で全頂点加算。差分適用するなら `FUN_005c6390` 同様に **delta ブロックのみ**を `FUN_00558840` へ渡す方式が原典（即時性・二重適用回避）。左右ミラー処理は不要（EGM データが両側パリティ済み）。
   - TRI の Md/Ms（表情・瞬き・視線）は形状スライダと別系統（Md は差分加算 0x55a3b0/0x55a190、Ms は K 頂点 target への補間 0x55a800/0x55a6f0）。chargen の 50/30 係数経路へ混ぜない。
2. 続きの RE が必要なら: (a) `RACE+0xa0/+0xa4` の ESM ローダ側と既定 3.0/5.0 の UI 分岐条件の解読、(b) `FUN_00557e60`/EGT の Tone 変位式、(c) TRI Md/Ms のラベル別頂点表と 55d1b0 の重み更新源（会話・瞬きタイマ）の確定。
3. 既存成果物との差分: `docs/evidence/295/facegen_arrays.md` の「FGGS/FGGA/FGTS の重みは si.ctl 行ベクトル」は本レーンで **単位ノルム + 射影更新式** まで具体化した。v928 の「`FUN_00552990` で合成」は **要素ごと和 `RACE+NPC`**、5c6390 の即時 EGM 適用は **差分ブロック `BlockA-BlockC` の加算**であることを明記して補強する。
