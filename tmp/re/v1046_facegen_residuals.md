id: v1046
title: v1046 — #365 FaceGen 残RE: S7 外部重み供給元・修飾 8/11・9/10 連動・顔 DDS age(BlockA)・_50.NIF 到達不能・BSNiNodeBiped 容器
claim: BSFaceGenAnimationData（vtable 0xA6424C）の keyframe/list 投入 API を呼ぶ外部経路は、会話ボイス再生 FUN_005F7310 と FUN_00493D50（+0xa0/+0xa4/+0xa8/+0x7c/+0xc8/+0xd0/+0xd8/+0x78）、AI パッケージ群（+0x80/+0x9c/+0xd0 等）に限られる。修飾 8/11・9/10 は 0x54F5E0 で差分化され、いずれも 0<w<=1 のときだけ適用される。顔 DDS の age は 5551C0 が 6EDD30(T,0,0,0,F)→floor→ftol で作り、Textures\%s%c%d.dds の %d は 0..100・10 刻み fallback。T は FaceGen\si.ctl tail を 6EE270 が読んだ BlockA（20×0x20）で、age は elem0 offset + elem0×F の積。0xB120B0 は読取専用の 0xFFFFFFFF で、F+0xC0 は常に -1 のため _50.NIF 分岐は到達不能。BSFaceGenNiNodeBiped/Skinned は容器と animData のみで、メッシュ手続き生成は行わない。
status: confirmed
kind: 確定
targets: 0x54f5e0, 0x55c900, 0x55d3cf, 0x5e12b0, 0x5f7310, 0x493d50, 0x6282b0, 0x601790, 0x603500, 0x553fee, 0x5551c0, 0x551a00, 0x6edd30, 0x5523c0, 0x553140, 0x6ee270, 0xb120b0, 0x52cd50, 0x52ded0, 0xa6424c
evidence: 確定(命令), 確定(データ), 部分確定, 推定
created: 2026-12-29
split: none
claims:
  - {target: 0x54f5e0, status: confirmed, text: "`0x54F5E0` は cdecl 4 引数 (a, b, out1, out2) で、`0xA3D360` の double -1.0 を使って `x = b - a` を計算し、`x >= 0` なら `*out1 = 0.0, *out2 = x`、`x < 0` なら `*out1 = -x, *out2 = 0.0` を書く（`54f5e0..54f626`）。EXE .text 内の direct call は `55c96f` と `55c9cd` の 2 箇所のみ。`[確定(命令)]`"}
  - {target: 0x55c900, status: confirmed, text: "`0x55C900` は BSFaceGenNiNode の修飾ウェイト適用関数で、`edi=0..16` を回り、`0x55CA94` の index 表（i=8..16 の 9 バイト: 0,1,1,0,3,3,2,2,2）と jump table `0x55CA84` で分岐する。i=8,11 は `55c92a` で animData（`+0x9c` ゲッタ）の modifier getter `+0x5c` を index 0xb と 0x8 から読み、`54f5e0(w8,w11)` の結果を i=8 は out1=`max(0,w8-w11)`、i=11 は out2=`max(0,w11-w8)` として使う。i=9,10 は `55c988` で index 0xa と 0x9 を読み、i=9 は out1=`max(0,w9-w10)`、i=10 は out2=`max(0,w10-w9)`。i=12,13 は通常 getter（`55c9e0`）、i=14..16 は `55ca6e` へ飛び適用しない。いずれも `0<w<=1` と morph 対象（`param_2[4]` の vtable+0x1c）が非 0 のときだけ適用する（`55c9f6..55ca27`）。`[確定(命令)]`"}
  - {target: 0x55d3cf, status: confirmed, text: "`0x55C900` の direct call は `55d3cf` と `55d447`（どちらも `0x55D1B0` 内）のみ。`0x55D1B0` の direct call は `55d85f`（`0x55D4C0` 内）と `669028`（`0x668D00` 内、BSFaceGenNiNode の SetAnimData 直後）の 2 箇所。したがって修飾 8/11・9/10 の連動は per-frame の `55D4C0→55D1B0→55C900` と animData 付替え直後の `55D1B0` で起きる。`[確定(命令)]`"}
  - {target: 0x5e12b0, status: confirmed, text: "`0x5E12B0` は actor 風オブジェクト `ecx` の `[ecx+0x58]` が持つ vtable の +0xe8 メソッドを `this=ecx` で呼び、その戻り値（BSFaceGenAnimationData*）を返す（`5e12b0..5e12c9`）。EXE .text 内の direct call は 32 箇所あり、呼出側は戻り値の `[+0x1d4]`/`[+0x1d5]`/`[+0x1db]` を直接書くか、vtable スロット +0x78/+0x7c/+0x80/+0x9c/+0xc8/+0xd0/+0xd8 を呼ぶ。`[確定(命令)]`"}
  - {target: 0x5f7310, status: confirmed, text: "会話ボイス再生 `FUN_005F7310` は `0x5f743a` と `0x5f758a` で `5E12B0` を呼んで animData を得る。`0x5f7521` で `493D50(animData, 0.2f)` を呼び、`0x5f75a2` で animData vtable+0xd8（`54CDD0`）に `0xA6EA68` の文字列 `BigAah 0.9 0.2 0.1 0.2` を渡し、`0x5f75e7` で +0xd0（`549B00`）に `5E0DD0` の結果 f32 を渡し、`0x5f7629` で +0xc8（`5499E0`）に (int, f32) を渡し、`0x5f7644` で +0x78（`549100` リセット）を 6 引数で呼ぶ。`[確定(命令)]`"}
  - {target: 0x493d50, status: confirmed, text: "`FUN_00493D50(animData, table, 0.2f)` は `0x493df2` で animData vtable+0x7c（`549240`）、`0x493e45` で +0xa0（`54A6A0`）へ 16 float ブロック、`0x493e60` で +0xa4（`54A8A0`）へ 17 float ブロックを時間 `0xA3D9A0`=0.033333335 で渡し、`0x493e97` と `0x493eae` で +0xa8（`549640`）を (0, 0.2f, 1) と (2, 0.2f, 1) で呼ぶ（`table[0]` 個の配列を走査）。呼出元は `5f7521` のみ。`[確定(命令)]`"}
  - {target: 0x6282b0, status: confirmed, text: "`FUN_006282B0` は `0x628304` で `5E12B0` を呼び、その戻り値の vtable+0x80（`549420`）を `0x628323`/`0x628329` で `(_DAT_00a41328=0.75f, 1, 1, 1, 1)` の 5 引数で呼ぶ。5E12B0 系の外部呼出で +0x80 を直接呼ぶのはこの 1 件のみ。`[確定(命令)]`"}
  - {target: 0x601790, status: confirmed, text: "`FUN_00601790` は `0x6019cf` で animData を得て、`0x601a36`→`0x601adf` で +0xd0（`549B00`）を f32 1 引数で、`0x601ad7` で +0xc8（`5499E0`）を index 8/12 と f32 で、`0x601aa0` で +0x78（`549100`）を 6 引数で呼ぶ。`[確定(命令)]`"}
  - {target: 0x603500, status: confirmed, text: "`FUN_00603500` は `0x6035de`/`0x603610` で animData の `+0x1d4`/`+0x1d5` を更新し、`0x6038d7` で得た animData に対し `0x6039d0`/`0x6039ff` で +0xd0（`549B00`）を (f32, 0) で、`0x603a1a` で +0x78（`549100`）を 6 引数で呼ぶ。`[確定(命令)]`"}
  - {target: 0x553fee, status: confirmed, text: "`0x553FEE` の `mov eax,[edx+0xc4]; mov ecx,esi; call eax` は animData ではなく BSFaceGenNiNode vtable+0xc4（`0x55D090`）の呼出。`FUN_00553BB0` の `param_1` は FaceGen 容器ノード（`[param_1+0xb6]` 子数、`[param_1+0xb0]` 子配列、`[param_1+0x1c]` 引数）で、`55D090` は子の morph 名を解決して貼替える。`553BB0` の呼出は `55CD27`/`55CD52`（`55CC60` 内）、`55CC60` の呼出は `55D52E`（`55D4C0` 内）のみ。したがって animData +0xc4（`54ABC0`）の外部呼出は 0 件。`[確定(命令)]`"}
  - {target: 0x5551c0, status: confirmed, text: "`0x5551C0` は cdecl 2 引数 (node, F) で、冒頭 `5552ac` で `6EDD30([[0xB39B80]+0xC8], 0, 0, 0, F)` を呼び、戻り f32 を double 変換→`985A00`（floor）→`9828C0`（double→int32 切り捨て）に掛け、下位 byte を `[esp+0x60]` に保存する（`5552b1..5552ce`）。この byte は slot index が 0 のときだけ（`55541c cmp [esp+0x38],0; jne 5554f0`）、かつ signed >=0 のとき（`555426 cmp byte [esp+0x60],0; jl 5554f0`）に `551A00(dest, F[+0x70] gender, age, F[+0x88][0] icon)` へ渡される（`555444..555457`）。`[確定(命令)]`"}
  - {target: 0x551a00, status: confirmed, text: "`0x551A00(dest, gender, age, iconPath)` は iconPath が NULL、age>100、gender>=2 のいずれかで 0 を返す（`551a14..551a4b`）。iconPath をコピーして最後の `.`（`983FD0` で探索）を NUL に置換し、`.` が無ければ 0 を返す（`551a51..551a74`）。`gender==1` なら `F`、それ以外は `M`（`551a30/551a7a..551a82`）。`Textures\\%s%c%d.dds`（`0xA64824`）を `402E30` で組み、アーカイブ `0xB33A04` の vtable+4(dest,0,0,-1) が非 0 なら dest を返す（`551a84..551abc`）。無ければ `(age/10)*10`（magic 0x66666667）を初期値に 10 ずつ減らして 0 まで同じ書式で再試行し（`551abe..551b0a`）、全滅なら `4028D0(dest, 空文字列)` で空文字にして 0 を返す。`[確定(命令)]`"}
  - {target: 0x6edd30, status: confirmed, text: "`0x6EDD30(T, race, a, b, F)` は race<=4, a<=1, b<=1 を assert し、`[T]==0` なら 0.0 を返す（`6edd8a..6edd98`）。index = race*4 + a*2 + b、BlockA 要素 base = T + 0x25C + index*0x20（`6edd9b..6eddae`）。`5523C0(elem, out, F+b*0x30)` の積の先頭要素 `out[0][0]` に `elem+0x1C` の float（T + 0x25C + index*0x20 + 0x1C = T+0x278+index*0x20）を足して返す（`6eddb0..6eddfa`）。`5551C0` は (0,0,0) なので elem0（T+0x25C、offset は T+0x278）を使う。`[確定(命令)]`"}
  - {target: 0x5523c0, status: confirmed, text: "`0x5523C0(elem, out, desc)` は `[elem+4] == [desc+0]` を assert し（`5523cc..5523e5`）、`552240(out, elem[0], desc[1])` で積の寸法を (elem[0], desc[1]) に初期化してから `k=0..elem[4]-1` の内積 `out[r][c] += desc.data[k*desc[1]+c] * elem.data[elem[4]*r+k]` を計算する（`elem.data=[elem+0xC]`、`desc.data=[desc+0xC]`）。`5551C0` 経路では `elem[0]=1`, `elem[4]=desc[0]=50` なので `out[0][0]` は elem.data[0..49] と desc.data の列 0（stride desc[1]）の内積になる。`[確定(命令)]`"}
  - {target: 0x553140, status: confirmed, text: "`FUN_00553140` は FaceGen マネージャを初期化し、`0x553192` で tail サブオブジェクト T=obj+0xC8 を `552D90` で構築、`0x5531db..0x5531f3` で `6ED850(path, obj, obj+4, obj+0xd9c, obj+0x88, obj+0xC8)` を呼ぶ。`6ED850` は先頭で `FRCTL001` を確認し（`FaceGen\\si.ctl`、`553140` の `414500` 引数）、`0x6ed9c2` で `6EE270(T, stream, ...)` を呼ぶ。`6EE270` は `0x6ee2e7` で BlockA 要素 +0=1、`0x6ee2ee` で +4=50、`0x6ee320` で 50 f32 をデータ配列へ読み、`0x6ee33b` で 4B（elem+0x1C）を読み、`0x6ee359` で +0x18 にスケールを書く（20 要素 = 5×2×2、T+0x25C..T+0x4DC）。BlockB（25×0x38、T+0x4DC）と BlockC（5×0x78、T+0x04）も連続して読み、末尾 `6ee9e3` で T+0=1 にする（v1002 §2 と一致）。`[確定(命令)]`"}
  - {target: 0xb120b0, status: confirmed, text: "`0xB120B0` は .data の dword `0xFFFFFFFF`（ファイル内の dword 参照は `52D020` の 1 箇所のみで命令は `52d01e mov edx,ds:0xb120b0` の読取）。`52d028 mov [ebx+0xc0],edx` で per-NPC face data F の +0xC0 に -1 が入る。`0xB120B4` 以降は `{dword value, char* 名前:カテゴリ}` 8B 単位の INI 設定表（先頭 bUseFaceGenHeads=1）で、`0xB120B0` はその表に含まれない。F の別初期化 `527e1b` も `[esi+0xc0]=0xffffffff` を書く。`0x555C2C` は `cmp [edi+0xc0],0; jne 555c6c` で、非 0 なら `%s_50.NIF` 候補生成（`555c38..555c62`）を飛ばすため、この LOD 分岐は実 EXE の経路では到達不能。`[確定(命令)]`"}
  - {target: 0x52cd50, status: confirmed, text: "`FUN_0052CD50` は per-NPC face data F（`param_3`）を作る。NPC がある経路では `F+0x60=NPC+0x1c8`、`F+0x68=NPC+0x1cc`、`F+0x64=NPC+0x1e8`、`F+0x6c=NPC+0x1d0`、`F+0x70=519D20()`（gender）を設定し（`52cd91..52cdc4`）、9 スロット分の head model/icon 配列（`F+0x78`/`F+0x88`/`F+0x98`）を `52bc50`/`52bd00`/`0xb10ca8` で埋める。末尾で `F+0xb4=[0xb10d3c]`、`F+0xc0=[0xB120B0]`（=-1）、`F+0xb8=RACE+0x188`、`F+0xbc=RACE+0x1a0` を書く（`52d012..52d040`）。`[確定(命令)]`"}
  - {target: 0x52ded0, status: confirmed, text: "`FUN_0052DED0` は animData（`54CAF0`、0x1e0B）と BSFaceGenNiNode 2 個（`55CD70`、各 0x118B、名前 `BSFaceGenNiNodeBiped`=`0xA46EC0` / `BSFaceGenNiNodeSkinned`=`0xA46ED8` を `6FF420` で設定）を作り、各ノードの vtable+0xa0（`55CF00` SetAnimData）へ animData を付ける（`52df33..52e006`）。その後 `52CD50` で F を作り、`555A80` で RACE head[0..8] の MODL モデルをアタッチし、条件付きで `5551C0` を 2 ノードに呼ぶ（`52e04f..52e07b`）。容器と animData 以外のメッシュ幾何を手続き生成する命令は無い。`[確定(命令)]`"}
  - {target: 0xa6424c, status: confirmed, text: "BSFaceGenAnimationData の vtable は `0xA6424C`（COL の RTTI 名 `.?AVBSFaceGenAnimationData@@`）。スロットは +0x78=`549100`(reset)、+0x7c=`549240`、+0x80=`549420`、+0x9c=`549590`、+0xa0=`54A6A0`(phoneme 16f)、+0xa4=`54A8A0`(modifier 17f)、+0xa8=`549640`、+0xac=`549750`、+0xb0=`5498C0`(list clear)、+0xc4=`54ABC0`(custom)、+0xc8=`5499E0`、+0xcc=`549910`、+0xd0=`549B00`、+0xd8=`54CDD0`(文字列コマンド)、+0xdc=`54C090`(per-frame 更新)。list 投入 API の外部呼出は、+0xa0/+0xa4/+0xa8 が `493D50` のみ、+0xac/+0xb0/+0xc4/+0xcc が 0 件、+0xc8 が `5F7310`/`601790`、+0xd0 が `5F7310`/`601790`/`603500`、+0xd8 が `5F7310`、+0x78 が `5F7310`/`601790`/`603500`、+0x7c が `493D50`、+0x80 が `6282B0`、+0x9c が AI パッケージ関数群（`62d9f6`/`63cea0`/`650559`/`6507f7`/`6533b0`/`65484f`/`6548e7`/`654a2e`/`654cde`/`654fd0`/`678cbf`/`6a3ea5`/`6a3f7e`/`6a4118`/`6a42f5`/`6a43a8`）で (1,0) または (0,0) を渡す。`[確定(命令)]`"}
値表: claims.tsv#5909-5927, targets.tsv

# v1046 — #365 FaceGen 残RE: S7 外部重み供給元・修飾 8/11・9/10 連動・顔 DDS age(BlockA)・_50.NIF 到達不能・BSNiNodeBiped 容器

計測日: 2026-12-29。read-only 解析。`app/`・`rust/` は編集していない。
対象 EXE: `/mnt/d/re/Oblivion.exe`（1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
参照正典（再導出しない）: `tmp/re/v1012_facegen_stages.md`、`tmp/re/v1004_facegen_residual_ab.md`、`tmp/re/v1002_facegen_remaining.md`、`tmp/re/v937_si_ctl.md`。`.text` 逆アセンブルは `/tmp/opencode/objdump_text.txt`、逆コンパイルは `docs/Oblivion_decompiled.c`。
記号: `[確定(命令)]` = 実命令/逆コンパイルで確認、`[確定(データ)]` = EXE/実ファイルのバイト確認、`[部分確定]`、`[推定]`。

---

## 1. 結論

- **S7 外部重み供給元**: BSFaceGenAnimationData（vtable `0xA6424C`）へ keyframe/list を投入する外部経路は、会話ボイス再生 `FUN_005F7310` → `FUN_00493D50`（animData +0x7c/+0xa0/+0xa4/+0xa8）と、AI/actor 系 `FUN_006282B0`（+0x80）・`FUN_00601790`/`FUN_00603500`（+0xc8/+0xd0/+0x78）群。list API のうち +0xac/+0xb0/+0xc4/+0xcc の外部呼出は 0 件で、+0xa0/+0xa4/+0xa8 は `493D50` のみ。`54CDD0`（+0xd8）の外部呼出は `5F7310` のみで `BigAah 0.9 0.2 0.1 0.2` を渡す。以前に `553FEE` を animData +0xc4 と同定したのは誤りで、実体は BSFaceGenNiNode +0xc4（`55D090`）である。
- **修飾 8/11・9/10**: `54F5E0(a,b,out1,out2)` は `x=b-a` を `out1=max(0,-x)`, `out2=max(0,x)` に分配する。`55C900` は i=8/11 で `(w8,w11)`、i=9/10 で `(w9,w10)` を渡し、i=8→`max(0,w8-w11)`、i=11→`max(0,w11-w8)`、i=9→`max(0,w9-w10)`、i=10→`max(0,w10-w9)` だけを採用する。適用は `0<w<=1`。i=14..16 は skip。
- **顔 DDS age**: `5551C0` は `6EDD30(T,0,0,0,F)` → `985A00`(floor) → `9828C0`(int) の下位 byte を作り、slot0 のみ `551A00` へ渡す。`551A00` の `%d` は 0..100、ファイル不在時は `(age/10)*10` から 10 刻みで 0 まで再試行し、全滅なら空文字。
- **BlockA**: T は `FaceGen\si.ctl` tail を `6ED850`→`6EE270` が読んだもの。BlockA は T+0x25C に 20 要素×0x20 で、elem は `+0=1, +4=50, +0xC data(50 f32), +0x18 scale, +0x1C offset f32`。age は elem0 offset（T+0x278）＋ `5523C0(elem0, F)` の積の先頭要素。
- **`_50.NIF`**: `0xB120B0` は .data の読取専用 `0xFFFFFFFF`（参照は `52d01e` の読取 1 箇所のみ、INI 表は `0xB120B4` 開始）。F+0xC0 は ctor `527e1b` と `52cd50` の両方で -1 に設定され、`555c2c` の `cmp [F+0xc0],0; jne` により `%s_50.NIF` 分岐は実 EXE で到達不能。
- **BSNiNodeBiped**: `52DED0` が作るのは animData と `BSFaceGenNiNode` 2 容器のみ。head[0..8] のメッシュは RACE MODL から `555A80` がロードしてアタッチする。手続き生成の要否は「不要」。

---

## 2. S7 外部アニメ重み供給元（animData API 呼出の全列挙）

### 2.1 animData 取得ヘルパ `5E12B0`

```text
5e12b0: cmp DWORD PTR [ecx+0x58],0
5e12b4: je  5e12c7
5e12b6: mov eax,[ecx+0x58]
5e12b9: mov edx,[eax]
5e12bb: push ecx
5e12bc: mov ecx,eax
5e12be: mov eax,[edx+0xe8]
5e12c4: call eax
5e12c6: ret
```

`[ecx+0x58]` の vtable +0xe8 メソッドを `this=ecx` で呼び、戻り値が animData。direct call は 32 箇所。呼出側は戻り値のフィールド `+0x1d4`/`+0x1d5`/`+0x1db` を直接書くか（+0x1da を書くのは内部 549590/54CCFA のみ）、下表の vtable スロットを呼ぶ。

### 2.2 vtable スロットと外部呼出元

vtable `0xA6424C`（RTTI `.?AVBSFaceGenAnimationData@@`）のスロット:

```text
slot   関数       役割（v1004/v1012 の確定を含む）                     外部呼出元（5E12B0 / 直接）
+0x78  549100  reset（C 配列初期化）                                   5F7310(5f7644), 601790(601aa0), 603500(603a1a)
+0x7c  549240  4 チャンネル reset/値設定（6 引数）                     493D50(493df2)
+0x80  549420  list クリア(+0xb8)+keyframe 投入(+0xac)                  6282B0(628329)
+0x9c  549590  有効/無効切替（2 引数、内部で 549100 を呼ぶ）             AI パッケージ群（下記）
+0xa0  54A6A0  phoneme 16 float 投入（ptr, time）                       493D50(493e45)
+0xa4  54A8A0  modifier 17 float 投入（ptr, time）                      493D50(493e60)
+0xa8  549640  keyframe 投入（channel 0/2/3, time, ?）                   493D50(493e97, 493eae)
+0xac  549750  keyframe 投入（channel 0..3）                            外部 0 件（内部 549420 のみ）
+0xb0  5498C0  list clear（+0xb4/+0xb8 を呼ぶ）                         外部 0 件（内部 549240/54C090 のみ）
+0xc4  54ABC0  custom keyframe 追加                                      外部 0 件（内部 54C090 のみ）
+0xc8  5499E0  A 側 keyframe 設定（index -1..14, value 0..1）            5F7310(5f7629), 601790(601ad7)
+0xcc  549910  13 float 一括設定（param_2 配列）                        EXE .text 内 0 件
+0xd0  549B00  単一 f32 値設定（内部で index に写像）                    5F7310(5f75e7), 601790(601adf), 603500(6039d0,6039ff)
+0xd8  54CDD0  文字列コマンド解析（Clear / label + floats）              5F7310(5f75a2, 5f759d)
+0xdc  54C090  per-frame 更新（keyframe 評価・自動注入）                 内部呼出のみ
```

- 会話経路 `FUN_005F7310`（`0x5f743a`/`0x5f758a` で `5E12B0`）は、`5f7521` で `FUN_00493D50(animData, table, 0.2f)` を呼び、`5f759d` で `0xA6EA68`（`BigAah 0.9 0.2 0.1 0.2`）を +0xd8 に渡し、+0xd0/+0xc8/+0x78 を続けて呼ぶ。`493D50` は `493de2..493def` で +0x7c を 6 引数（float fVar3, 0,1,1,1,0）、`493e3a..493e45` で +0xa0、`493e55..493e60` で +0xa4（いずれも time は `0xA3D9A0`=0.033333335）、`493e8d..493e97` と `493ea4..493eae` で +0xa8 を (0,0.2f,1)/(2,0.2f,1) で呼ぶ。`0xA3D9A4`=0.2f。
- AI/actor 経路: `FUN_006282B0` が `628304` で `5E12B0` → `628323/628329` で +0x80 を (`_DAT_00a41328`=0.75f,1,1,1,1) で呼ぶ。`FUN_00601790` は +0xd0/+0xc8/+0x78、`FUN_00603500` は +0xd0/+0x78 を呼ぶ。+0x9c（`549590`）は `62d9f6→62da02`、`63cea0→63cea6`、`650559`、`6507f7`、`6533b0`、`65484f`/`6548e7`/`654a2e`/`654cde`、`654fd0`、`678cbf`、`6a3ea5`/`6a3f7e`/`6a4118`/`6a42f5`/`6a43a8` から (1,0)/(0,0) で呼ばれる。
- `553FEE` の +0xc4 呼出は誤同定の訂正: `FUN_00553BB0` の `param_1` は BSFaceGenNiNode 系容器（`[param+0xb6]` 子数、`[param+0xb0]` 子配列）で、`55D090`（BSFaceGenNiNode vtable+0xc4）を呼ぶ。`553BB0` の呼出は `55CC60` 内 `55CD27`/`55CD52`、`55CC60` は `55D4C0` 内 `55D52E` のみ。
- 5E12B0 を使わない経路（facegen 容器）は `BSFaceGenNiNode+0xdc` の animData を直接使い、`54C090` の内部自動注入（+0xa4/+0xb0/+0xc4）と `54A6A0` 等を呼ぶが、これらは vtable スロットが node 側の別関数（`55CE70`/`55CC10`/`55D090` 等）と衝突するため、受信クラスを vtable で分類して除外した。

### 2.3 修飾 8/11・9/10 の連動（`54F5E0` / `55C900`）

```text
54f5e0: fld [esp+4]              ; a
        fld QWORD [0xa3d360]     ; -1.0
        fmul / fadd              ; x = b - a
        ...
        x>=0 → out1([esp+0xc])=0.0, out2([esp+0x10])=x
        x<0  → out1([esp+0xc])=-x (=x*-1.0), out2=0.0
```

- `0xA3D360` の double は `-1.0`（実バイト確認）。direct call は `55c96f` と `55c9cd` のみ。
- `55C900` の jump table: `0x55CA84` = `[55c92a, 55c988, 55ca6e, 55c9e0]`、`0x55CA94` の 9 バイト（i=8..16）= `[0,1,1,0,3,3,2,2,2]`。つまり i=8,11→`55c92a`、i=9,10→`55c988`、i=12,13→`55c9e0`、i=14,15,16→`55ca6e`（skip）。
- i=8/11: animData の modifier getter vtable+0x5c（`54BF10`）で index 0xb と 0x8 を読み、`54F5E0(w8, w11, p3, p4)`。i=8 は `[esp+0x14]`=out1=`max(0, w8-w11)`、i=11 は `[esp+0x18]`=out2=`max(0, w11-w8)`。
- i=9/10: index 0xa と 0x9 を読み、`54F5E0(w9, w10, ...)`。i=9 は out1=`max(0, w9-w10)`、i=10 は out2=`max(0, w10-w9)`。
- 採用条件は `0 < w <= 1` と morph 対象（`param_2[4]` の vtable+0x1c）が非 0（`55c9fa..55ca27`）。
- 呼出チェーン: `55D4C0`（BSFaceGenNiNode vtable+0x60 オーバーライド）内 `55d85f call 55D1B0` → `55d3cf`/`55d447 call 55C900`。別経路は `668d00` の SetAnimData 直後 `669028 call 55D1B0`。

---

## 3. 顔 DDS age と BlockA

### 3.1 `5551C0` の age 計算

```text
5552a2 push ebp                      ; F (per-NPC face data)
5552a3 push ebx / push ebx / push ebx ; race=0, a=0, b=0
5552a6 add ecx,0xc8                  ; T = [0xB39B80]+0xC8
5552ac call 0x6edd30                 ; f32 age_raw = 6EDD30(T,0,0,0,F)
5552b9 sub esp,8 / fstp [esp] -> double
5552bf call 0x985a00                 ; floor(double)
5552c7 call 0x9828c0                 ; double -> int32 (cvttsd2si)
5552ce mov BYTE PTR [esp+0x60],al    ; age byte
```

- その後の適用は slot index 0 のみ（`55541c cmp [esp+0x38],0; jne 5554f0`）かつ age byte >= 0（`555426 cmp byte [esp+0x60],0; jl 5554f0`）。
- `555444..555457`: `551A00(dest=&[esp+0x5c], gender=F[+0x70], age=byte[esp+0x60], icon=F[+0x88][0] の +4 文字列ポインタ)`。

### 3.2 `551A00` のファイル名規則

- 引数: `(char *dest, int gender, int age, const char *iconPath)`（cdecl、呼出側が 4 引数を積む）。
- iconPath==NULL → 0 を返す（`551a14..551a32`）。age>100 → 0（`551a38`）。gender>=2 → 0（`551a48`）。
- iconPath をローカルへコピーし、`983FD0` で最後の `.` を探し、NUL に置換（拡張子削除）。`.` が無ければ 0（`551a51..551a74`）。
- `%c` は gender==1 なら `F`、それ以外は `M`（`551a30` `b3 4d`、`551a82` `b3 46`）。
- 書式は `0xA64824` の `Textures\\%s%c%d.dds`。`402E30` で dest へ組み立てる（`551a84..551a94`）。
- ファイル存在判定は `ds:0xB33A04` の vtable+4 を `(dest, 0, 0, -1)` で呼ぶ（`551ab0..551ab4`）。あれば dest を返す。
- 無ければ `edi = (age/10)*10`（`551abe..551ad2`、magic 0x66666667）で `402E30` を再実行し、`551b07 sub edi,0xa; jns 551ad4` で 10 刻みに 0 まで再試行。全滅なら `4028D0(dest, 空文字列)` で空文字にし 0 を返す（`551b0c..551b15`）。

### 3.3 BlockA（T+0x25C）と `6EDD30`

- T = `[[0xB39B80]+0xC8]`。`553140` が `552D90` で T を構築し、`6ED850`→`6EE270` が `FaceGen\si.ctl`（`FRCTL001`）tail を読む。BlockA は 20 要素×0x20（5×2×2、T+0x25C..T+0x4DC）。
- 要素形式（v1002 §2.3 の再確認）: `+0=1`, `+4=50`, `+0x0C=data ptr`（50 f32）, `+0x10=end ptr`, `+0x18=f32 scale`, `+0x1C=f32 offset`（ファイルから 4B そのまま読む値）。`6ee2e7` が +0=1、`6ee2ee` で +4=50、`6ee320` で 50 f32、`6ee33b` で +0x1C の 4B、`6ee359` で +0x18 を書く。末尾 `6ee9e3` で T+0=1。
- `6EDD30(T, race=0..4, a=0/1, b=0/1, F)`:
  - `[T]==0` なら 0.0（`6edd8a..6edd98`）。
  - index = race*4 + a*2 + b、elem = T+0x25C+index*0x20。
  - `5523C0(elem, out, F + b*0x30)` を呼ぶ。`5523C0` は `[elem+4]==[desc+0]` を assert し、`out = elem.data × desc.data`（`elem[0] × desc[1]`、内次元 `elem[4]`）。`out[0][0] = Σ_k desc.data[k*desc[1]] * elem.data[k]`。
  - 戻り値 = `elem+0x1C`（`[edi+0x278]`、index=0 のとき T+0x278） + `out[0][0]`。
- `5551C0` は `(race,a,b)=(0,0,0)` なので elem0 を使う。
- 最小データ（age 経路のみを再現する場合）: `si.ctl` tail BlockA の elem0（フォーマット上は全 BlockA 20 要素の読みが必要）、T+0=1、および F の先頭 0x30 バイトの 1 コンテナ（`[F+0]=50`、`[F+4]=列数`、`[F+0xC]=データ`）。F は `52CD50` が per-NPC について構築する（gender `F+0x70`、head model/icon 配列 `F+0x78/F+0x88`、`F+0xC0=-1`）。`[部分確定]`（F の 0x30B コンテナを埋める関数の詳細は `5221C0` 経路で本調査の範囲外）。
- `[T]=1` は `6EE270` が全 BlockA/B/C を成功裏に読み終えたときだけ立つため、実装で age だけを読む場合も tail の読み取り成否で flag を決めるのが忠実。

---

## 4. head[0] `_50.NIF` 分岐（`0xB120B0`）

- `.data` の `0xB120A0..0xB12118` を実バイト確認:
  - `0xB120B0 = 0xFFFFFFFF`（名前ポインタなし。直前 0xB120AC は W の文字列ポインタ、直後 0xB120B4 から `{dword value, char* 名前:カテゴリ}` 8B 単位の INI 表が始まる: `bUseFaceGenHeads:General`=1, `bFixFaceNormals:General`=0, `bUseFaceGenLOD:LOD`=0, `fLodDistance:LOD`=500.0, `fTalkingDistance:LOD`=2000.0, `bUseMultiThreadedFaceGen:BackgroundLoad`=1, `bUseEyeEnvMapping:General`=1, `uiFaceGenMaxEGMDataSize:General`=64MB, `uiFaceGenMaxEGTDataSize:General`=64MB 等）。
  - `0xB120B0` を指すファイル内の参照は `0x52D020` の 1 箇所のみ: `52d01e mov edx,ds:0xb120b0`。書込み命令・relocation・テーブル開始からの負 index は無い。
- `52d024..52d028` は `mov [ebx+0xc0],edx` で F+0xC0 に -1 を代入（`ebx` = `[esp+0x34]` = `52cd50` の param_3 = F）。
- 同フィールドの別初期化 `527e1b mov [esi+0xc0],0xffffffff` もあり、0 を書く経路は .text 内に無い（`52..57` 範囲の `+0xc0` 書込は `527e1b` と `52d028` の 2 箇所のみ）。
- `555A80` 側: `555c22 mov edi,[esp+0xb4]`（= F）、`555c2c cmp [edi+0xc0],0`、`555c32 jne 555c6c` → 非 0 なので `555c38..555c62`（`551B40` で `%s_50.NIF` 生成→`42BDE0` 存在確認→採用）へ入らない。よって `param+0xc0==0` を前提とする `_50.NIF` LOD 分岐は到達不能。`[確定(命令)]`

---

## 5. BSNiNodeBiped の手続き生成要否

- `FUN_0052DED0`（v1012 §2.3）は、animData（`54CAF0`）、`BSFaceGenNiNode` 2 容器（`55CD70` ctor、名前 `BSFaceGenNiNodeBiped`/`BSFaceGenNiNodeSkinned` を `6FF420`）、各容器への animData 付与（vtable+0xa0=`55CF00`）、フラグ設定（+0xb0/+0xb8）のみを行う。
- メッシュ本体は引き続き `555A80` が RACE head[1..8] の MODL パスを `553620` でロードしてアタッチする（`555bxx..`、v1012 §2.3）。EGM/TRI はサイドカーとして別ロードされ、S7 (`55D4C0`→`55D1B0`) はロード済みメッシュ頂点にモーフを適用するだけで頂点を手続き生成しない。
- したがって「BSNiNodeBiped の手続き生成」は **容器（ノード名・ツリー位置・animData）の生成のみで、メッシュ幾何の手続き生成は不要**。`[確定(命令)]`

---

## 6. 停止条件・未確認

- 停止条件: 該当なし。4 論点すべて命令または実データで到達した。
- 未確定:
  - F の先頭 0x30B コンテナ（`[F+0]=50, [F+4], [F+0xC]`）を埋める `5221C0`/`552880`/`552990` 経路のデータ由来は本調査で未走査（age 式の `desc` 部分）。確認方法: `FUN_005221C0` から `FUN_00552880`/`FUN_00552990` を追う。
  - `551A00` のアーカイブ vtable+4 の引数 `(-1,0,0,dest)` の意味名（`B33A04` のクラス）は確認していない。
  - `549240`/`549420`/`54A6A0` 等の引数のゲーム的意味名（攻撃/音素/修飾のチャンネル対応）は命令の検査条件以上には確定していない。
  - `0x50.NIF` 分岐の将来用途、`T+0xa54`/BlockB/BlockC の読手不在は v1002 の [未確定] を維持。
