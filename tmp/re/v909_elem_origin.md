id: v909
title: v909 — book 本文要素の z=0 原点（紙上端 + 45 + 16 = 紙 + 61 design の検証）
claim: [確定(命令)]）。
status: confirmed
kind: 確定
targets: 0x588BD0, 0x709F40, 0x58E870, 0x576ab0, 0xFAC, 0x578c10, 0x5894D0, 0x5923e4, 0x7100a0, 0x7101f0, 0x710490, 0xFA6
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x54, status: hypothesis, text: "- UI 平面は x-z、`+0x54`=x / `+0x58`=y（depth） / `+0x5c`=z（画面縦）。`+z` が画面の上（v738 §1、"}
  - {target: 0xFAD, status: hypothesis, text: "- trait: `x`=`0xFAD` / `y`=`0xFAC` / `locus`=`0xFA6` / `depth`=`0xFAB`。`&true;`=2.0"}
  - {target: 0x58A1DD, status: hypothesis, text: "（`0x58A1DD: push 2`、v798）。`GetFloat`（`0x588BD0`）は trait が無ければ `fldz`=0.0"}
  - {target: 0x588BF6, status: hypothesis, text: "（`0x588BF6`、v798）。"}
  - {target: 0x1200, status: hypothesis, text: "- 画面設計座標: 実機 1920x1200、`canvasScale = min(1920/1280, 1200/960) = 1.25`、"}
  - {target: 0xa7e38c, status: hypothesis, text: "各 tile は render 時に自前の `NiNode`（vtable `0xa7e38c`、`.?AVNiNode@@`、ctor `0x70B780`）を"}
  - {target: 0x24, status: hypothesis, text: "`[tile+0x24]` に作り、`0x5894D0` で探した祖先 tile の node に `AttachChild`（vtable `+0x84` ="}
  - {target: 0x70AF00, status: hypothesis, text: "`0x70AF00`）でぶら下げる。"}
  - {target: 0x24, status: hypothesis, text: "5894d0: cmp DWORD PTR [ecx+0x24],0 / jne 5894e4   ; 自分（または祖先）の node"}
  - {target: 0x10, status: hypothesis, text: "5894da: mov ecx,[ecx+0x10] / jne 5894d4            ; [tile+0x10] を親方向へ辿る"}
  - {target: 0x24, status: hypothesis, text: "5894e4: mov eax,[ecx+0x24]                         ; 最近の祖先 node を返す"}
  - {target: 0x10, status: hypothesis, text: "- 親リンク `[tile+0x10]` は祖先鎖（v786 / v662 §A、`[部分確定]`）。"}
  - {target: 0x591600, status: hypothesis, text: "- TileImage（`0x591600`）: `59193e call 0x70b780` → `591947 mov [ebp+0x24],eax`（C）。"}
  - {target: 0x591dc0, status: hypothesis, text: "- TileRect（`0x591dc0`）: `59211e mov [esi+0x24],eax`（C）、`592121..592135` で"}
  - {target: 0x592390, status: hypothesis, text: "- TileText（`0x592390`）: Path B（HTML）は `5927ad mov [esi+0x24],eax`（C_text）。"}
  - {target: 0x24, status: hypothesis, text: "共通末尾 `5929a0 mov eax,[esi+0x24]` → `5929a9 push 1` / `5929aa push eax` /"}
  - {target: 0x5894d0, status: hypothesis, text: "`5929ab call edx`（祖先 node の `AttachChild(C_text,1)`、祖先は `5923bf call 0x5894d0` の戻り"}
  - {target: 0x38, status: hypothesis, text: "`[esp+0x38]`。null なら `59298b..592998` で `[manager+0x54]` に差し替え）。"}
  - {target: 0x58E870, status: hypothesis, text: "- 各 tile の C node の local translate は `0x58E870`（rendered tile ごとの配置）が書く。"}
  - {target: 0x709F40, status: hypothesis, text: "親子の world transform 合成は `0x709F40`（NiNode vtable `+0x54`）で行う（§4）。"}
  - {target: 0x58E870, status: hypothesis, text: "`0x58E870` は slot2 render（`58e93a..58e941`）を呼んだ後、配置ブロックを実行する。"}
  - {target: 0xFA6, status: hypothesis, text: "`58f302` で `GetFloat(tile, 0xFA6 locus)` を 2.0 と比較し、"}
  - {target: 0x44, status: hypothesis, text: "`58f316 test ah,0x44`, `58f319 jnp 0x58f452`）。"}
  - {target: 0x58E870, status: hypothesis, text: "#### 段 0: メニュー根（最上位 tile）の原点合わせ — `0x58E870` `58f4d3..58f51e`"}
  - {target: 0x10, status: hypothesis, text: "`parent([tile+0x10]) == manager[0x68]`（MenuRoot `\"InterfaceManager: Menus Root\"`、`581d30`）の"}
  - {target: 0x582160, status: hypothesis, text: "tile だけに効く（`58f4d3 push 1; push 0; call 0x582160` → `58f4e2 cmp ecx,[eax+0x68]`）。"}
  - {target: 0x57d7a0, status: hypothesis, text: "58f4ef call 0x57d7a0          ; virtW = 1536"}
  - {target: 0xa2faa0, status: hypothesis, text: "58f4f4 fmul qword [0xa2faa0]  ; ×0.5 = 768"}
  - {target: 0x4c, status: hypothesis, text: "58f4fa fsubr qword [esp+0x4c] ; x' = x - 768      (58f4fe fstp [esp+0x3c])"}
  - {target: 0x57d7f0, status: hypothesis, text: "58f502 call 0x57d7f0          ; virtH = 960"}
  - {target: 0x44, status: hypothesis, text: "58f507 fadd [esp+0x44]        ; virtH + (-y) = 960 - y"}
  - {target: 0x57d7f0, status: hypothesis, text: "58f50f call 0x57d7f0 / 58f514 fmul 0.5 ; virtH/2 = 480"}
  - {target: 0x4c, status: hypothesis, text: "58f51a fsubr qword [esp+0x4c] ; z' = (960 - y) - 480 = 480 - y"}
  - {target: 0x44, status: hypothesis, text: "58f51e fstp [esp+0x44]"}
  - {target: 0x588bd0, status: hypothesis, text: "58f46c..58f476: call 0x588bd0(0xFAD) ; x"}
  - {target: 0x3c, status: hypothesis, text: "58f47b: fstp [esp+0x3c]              ; x"}
  - {target: 0xfac, status: hypothesis, text: "58f47f push 0xfac / 58f486 call 0x588bd0 ; y"}
  - {target: 0xfab, status: hypothesis, text: "58f48d push 0xfab / 58f498 call 0x588bd0 ; depth"}
  - {target: 0x48, status: hypothesis, text: "58f492: fstp [esp+0x48]              ; push中(esp=-4) → 実体 [esp0+0x44] = -y"}
  - {target: 0xa68fd0, status: hypothesis, text: "58f49d: fmul qword [0xa68fd0]        ; depth × -0.008"}
  - {target: 0x40, status: hypothesis, text: "58f4aa: fstp [esp+0x40]              ; y軸(depth)"}
  - {target: 0x24, status: hypothesis, text: "58f522: mov eax,[esi+0x24]           ; C_bg"}
  - {target: 0x3c, status: hypothesis, text: "58f525: mov edx,[esp+0x3c]           ; x"}
  - {target: 0x40, status: hypothesis, text: "58f529: mov ecx,[esp+0x40]           ; depth×-0.008"}
  - {target: 0x54, status: hypothesis, text: "58f52d: add eax,0x54"}
  - {target: 0x44, status: hypothesis, text: "58f532: mov edx,[esp+0x44]           ; -y = -52"}
  - {target: 0x58, status: hypothesis, text: "(58f58f/58f598: [child+0x58]/[child+0x5c] ← ds:0xb3f9ac/b0)"}
  - {target: 0x588BD0, status: hypothesis, text: "`[確定(命令)]`（`0x588BD0(0xFAC)` → `58f48b fchs` → `58f539`）。"}
  - {target: 0x5894D0, status: hypothesis, text: "`book_page_1_window` は `book_background` の子なので、C_window は `0x5894D0(parent)` で"}
  - {target: 0x5923d8, status: hypothesis, text: "1. `0x5923d8..0x5923eb` で trait y を読んで `fchs` する:"}
  - {target: 0xfac, status: hypothesis, text: "5923d8 push 0xfac / 5923df call 0x588bd0 ; y = 16"}
  - {target: 0xfd4, status: hypothesis, text: "5923e6 push 0xfd4"}
  - {target: 0x4c, status: hypothesis, text: "5923eb fstp DWORD PTR [esp+0x4c]         ; push中(esp=-4) → 実体 [esp0+0x48] = -16"}
  - {target: 0xFD8, status: hypothesis, text: "2. しかし book_menu.xml L99 は `<ishtml> &true; </ishtml>`（0xFD8=2.0）。"}
  - {target: 0x17, status: hypothesis, text: "`5924a3..5924b7` の ishtml 判定で `[esp+0x17] != 0` となり、"}
  - {target: 0x17, status: hypothesis, text: "`5926a4 cmp BYTE [esp+0x17],bl` / `5926a8 jne 0x592784` で **Path B（HTML）** に入る。"}
  - {target: 0x401f00, status: hypothesis, text: "Path B 冒頭 `592789 call 0x401f00`（malloc 0xdc）、`592791 mov [esp+0x48],eax`"}
  - {target: 0x48, status: hypothesis, text: "が **上と同じ [esp0+0x48] を malloc 結果（C_text ポインタ）で上書きする**。"}
  - {target: 0x5923e4, status: hypothesis, text: "→ **Path B では `0x5923e4 fchs` の -y はノード配置に使われない**（`[確定(命令)]`）。"}
  - {target: 0x24, status: hypothesis, text: "3. Path B は `5927ad mov [esi+0x24],eax`（C_text = NiNode）、"}
  - {target: 0x578c10, status: hypothesis, text: "`5928a4 call 0x578c10`（ecx=font manager、スタックから C_text を渡す。"}
  - {target: 0x578960, status: hypothesis, text: "`578c6d call 0x578960` → `578c80 call 0x576ab0`、`576ab0` の arg1 は `578c78/578c7c` で"}
  - {target: 0x576AB0, status: hypothesis, text: "渡された C_text）。`0x576AB0` は 5 フォントのページ node を作り、`576e1a..576e27`:"}
  - {target: 0x84, status: hypothesis, text: "`mov eax,[edi]` / `mov edx,[eax+0x84]` / `push 1` / `push esi` / `mov ecx,edi` /"}
  - {target: 0x54, status: hypothesis, text: "このとき `576de3..576dfa` で font page node の `+0x54/+0x58/+0x5c` に"}
  - {target: 0xb3f9a8, status: hypothesis, text: "shared transform `ds:0xb3f9a8/ac/b0`（=0）を書く。"}
  - {target: 0x58E870, status: hypothesis, text: "4. render から戻った後の `0x58E870` が配置を行う。`book_page_1_text` は `<locus>` 無し →"}
  - {target: 0xFA6, status: hypothesis, text: "`GetFloat(0xFA6)=0.0` ≠ 2.0 → **`58f337` 枝**:"}
  - {target: 0xfab, status: hypothesis, text: "58f337 push 0xfab / 58f33e call 0x588bd0      ; depth = 2"}
  - {target: 0x38, status: hypothesis, text: "58f343 fstp [esp+0x38]                        ; depth"}
  - {target: 0x24, status: hypothesis, text: "58f347 mov eax,[esi+0x24]                     ; C_text"}
  - {target: 0xb3f9a8, status: hypothesis, text: "58f34a..58f356: ds:0xb3f9a8/ac/b0             ; shared = (0,0,0)"}
  - {target: 0x54, status: hypothesis, text: "58f35c add eax,0x54"}
  - {target: 0x588bd0, status: hypothesis, text: "58f37a call 0x588bd0(0xFAD) / 58f37f fadd [esp+0x3c] ; x' = x + shared_x = 0"}
  - {target: 0x588bd0, status: hypothesis, text: "58f396 call 0x588bd0(0xFAC) / 58f39b fsubr qword [esp+0x4c] ; z' = shared_z - y = -16"}
  - {target: 0x44, status: hypothesis, text: "58f3a6 fstp [esp+0x44]                        ; z' = -16"}
  - {target: 0x40, status: hypothesis, text: "58f3ae fmul -0.008 / 58f3b4 fadd [esp+0x40]   ; y' = shared_y + depth×-0.008"}
  - {target: 0x24, status: hypothesis, text: "58f3e1 mov ebp,[esi+0x24]                     ; C_text の子リスト"}
  - {target: 0x3c, status: hypothesis, text: "58f42a: mov ecx,[esp+0x3c]                    ; x' = 0"}
  - {target: 0x40, status: hypothesis, text: "58f42e: mov edx,[esp+0x40]                    ; y' = -0.016"}
  - {target: 0x54, status: hypothesis, text: "58f432: mov [eax+0x54],ecx"}
  - {target: 0x58, status: hypothesis, text: "58f435: mov [eax+0x58],edx"}
  - {target: 0x5c, status: hypothesis, text: "58f438: mov [eax+0x5c],ebx                    ; ebx = [esp+0x44] = z' = -16"}
  - {target: 0x578c10, status: hypothesis, text: "`0x578c10 → 0x578960 → 0x577c10 → 0x577b40 → 0x577840 → 0x576ab0`"}
  - {target: 0x576ab0, status: hypothesis, text: "（v906 §H/I）。`0x576ab0` は行カーソル z を `ds:0xb3f9b0`=0 から始め、"}
  - {target: 0x20, status: hypothesis, text: "各行描画前に `line+0x20`(0) + `line+0x18`(35) を `fisub` で引く:"}
  - {target: 0xb3f9b0, status: hypothesis, text: "576bc9 mov edx,ds:0xb3f9b0"}
  - {target: 0x28, status: hypothesis, text: "576bdc mov [esp+0x28],edx        ; 行カーソル z = 0"}
  - {target: 0x20, status: hypothesis, text: "576c4b mov eax,[ecx+0x20]        ; 行の +0x20 = 0（本文）"}
  - {target: 0x18, status: hypothesis, text: "576c52 add eax,[ecx+0x18]        ; + 行高 35"}
  - {target: 0x1c, status: hypothesis, text: "576c5e mov [esp+0x1c],eax"}
  - {target: 0x1c, status: hypothesis, text: "576c62 fisub [esp+0x1c]          ; z -= 35"}
  - {target: 0x28, status: hypothesis, text: "576c66 fstp [esp+0x28]           ; 行 0 の z = -35"}
  - {target: 0x28, status: hypothesis, text: "576c70 mov ebx,[esp+0x28]"}
  - {target: 0x573f10, status: hypothesis, text: "グリフ `0x573f10` は `v0.z = z + g34` / `v1.z = z + g34 - g28`"}
  - {target: 0x34, status: hypothesis, text: "（`573f6a fld [ecx+0x34]` / `573f6e fadd [edx+8]` / `573fb0..573fb6`）。"}
  - {target: 0x709F40, status: hypothesis, text: "**`0x709F40`（NiNode vtable `+0x54`）**。`0x70A040..0x70A05E` が子の vtable `+0x54` を呼び、"}
  - {target: 0xa0, status: hypothesis, text: "709f5a mov ebp,[esp+0xa0]        ; arg1 = 親の worldRotate(3x3)*"}
  - {target: 0x30, status: hypothesis, text: "709f61 lea ebx,[esi+0x30]        ; &この node の localRotate"}
  - {target: 0x7100a0, status: hypothesis, text: "709f6a mov ecx,ebp / 709f6c call 0x7100a0 ; 回転合成"}
  - {target: 0x710490, status: hypothesis, text: "709f77 mov ecx,ebx / 709f79 call 0x710490 ; 回転合成(正規化/scale)"}
  - {target: 0x54, status: hypothesis, text: "709f7e lea edi,[esi+0x54]        ; &この node の localTranslate"}
  - {target: 0x7101f0, status: hypothesis, text: "709f81 push edi / 709f82..89 call 0x7101f0 ; 親回転 × localTranslate"}
  - {target: 0xa4, status: hypothesis, text: "709f90 mov ecx,[esp+0xa4]        ; arg2 = 親の worldTranslate(3 float)*"}
  - {target: 0x54, status: hypothesis, text: "70a040..70a05e: 子 node ごとに vtable+0x54(arg1=&worldRot, arg2=&worldTrans, 1) を呼ぶ"}
  - {target: 0x7100A0, status: hypothesis, text: "`0x7100A0` / `0x710490` は 3x3 行列積、`0x7101F0` は行列×ベクトル"}
  - {target: 0x718A50, status: hypothesis, text: "`0x718A50` で identity、localScale=1（`718a58 fld1` / `718a71 fstp [esi+0x30]`）、"}
  - {target: 0xb3f9a8, status: hypothesis, text: "shared translate は `ds:0xb3f9a8/ac/b0`=0（v738 §1）。したがって翻訳成分の合成は"}
  - {target: 0x709F40, status: hypothesis, text: "identity の UI では `[部分確定]`、`0x709F40` の加算命令自体は `[確定(命令)]`）。"}
  - {target: 0x722C60, status: hypothesis, text: "幾何 node 側の transform 更新も同型（`0x722C60`、BSScissorTriShape vtable `+0x54`）:"}
  - {target: 0x7100a0, status: hypothesis, text: "`722cb4 call 0x7100a0` / `722cc1 call 0x710490` / `722cd1 call 0x7101f0` /"}
  - {target: 0x588C50, status: hypothesis, text: "補足: tile 木には trait を祖先合算する絶対座標 getter `0x588C50`（x）/ `0x588CF0`（y）"}
  - {target: 0x10, status: hypothesis, text: "もある（v662 §A: `588D04/588D73` で `[tile+0x10]` を遡り、`588D6B fadd [esp+0x8]`、locus ゲート付き）。"}
  - {target: 0x592390, status: hypothesis, text: "ただし render/配置（`0x592390` の `5923c4/5923d8`、`0x58E870` の `58f368/58f383/58f467/58f484`）は"}
  - {target: 0x588BD0, status: hypothesis, text: "生の `0x588BD0`（GetFloat）を使うので、**描画位置の加算は scene graph の `0x709F40` の 1 回だけ**"}
  - {target: 0x5c, status: hypothesis, text: "`58f42a..438`（`child+0x5c = -16`）で加算される。"}
  - {target: 0x5923e4, status: hypothesis, text: "- **`book_page_1_text` の `0x5923e4 fchs`**: Path B（ishtml=1）では `5923eb` の -16 は"}
  - {target: 0x48, status: hypothesis, text: "`592791 mov [esp+0x48],eax`（C_text ポインタ）で上書きされ、配置に使われない（段 4-2）。"}
  - {target: 0x50, status: hypothesis, text: "Path A（プレーンテキスト）だけが `592760 fld [esp+0x50]` → `59276f mov [edi+0x5c],eax`"}
  - {target: 0x591600, status: hypothesis, text: "は TileImage (`0x591600`) 経路で、book IMG の `0x575000` とは別関数（v906）。"}
  - {target: 0x709F40, status: hypothesis, text: "- **UI の world 変換呼び出し元（毎フレームの起点）**: `0x709F40` は vtable `+0x54` の"}
  - {target: 0x709f40, status: hypothesis, text: "scene graph 合成 `0x709f40`（`709f97/709fa1/709faf fadd [ecx+8]`）が親 z + 子 z を加算し、"}
  - {target: 0xb3f9b0, status: hypothesis, text: "`576bdc` の z=ds:0xb3f9b0=0 から `576c62 fisub` で 35 を引き、行 0 は -35。"}
  - {target: 0x1200, status: hypothesis, text: "実機条件: 1920x1200 device、`canvasScale = 1.25`、design screen = 1536x960。"}
  - {target: 0x1070, status: hypothesis, text: "device `(240,65)`、大きさ 1152x856 design → 1440x1070 device。"}
  - {target: 0x386, status: hypothesis, text: "`book_next` は `book_background` の子で `<image>`（`TileImage`、typecode `0x386`）だが、"}
  - {target: 0x58E870, status: hypothesis, text: "配置経路は同じ `0x58E870` の `58f337` 枝（locus 無し=0.0）で、C_next の local z は shared=0、"}
  - {target: 0x709f40, status: hypothesis, text: "（`58f39b fsubr` / `58f438`）。x は `58f432` に 600。世界合成 `0x709f40` で親 C_bg の"}
  - {target: 0x576670, status: hypothesis, text: "`book_page_1_num` は `<text>`（TileText、ishtml なし → Path A の `0x576670` レイアウト）。"}
  - {target: 0x576763, status: hypothesis, text: "x=300（`58f432`）。`<justify> &center; </justify>`（L198）は `0x576763 cmp eax,2` で"}
  - {target: 0x68, status: hypothesis, text: "`parent == manager[0x68]` の条件で `virtW/2, virtH/2` を適用することは命令で確認したが、"}
  - {target: 0x68, status: hypothesis, text: "590420 が作る book_menu ルート tile が実際に `[manager+0x68]`（MenuRoot）の子として"}
  - {target: 0x10, status: hypothesis, text: "親リンク `[tile+0x10]` を張られる site は本便で個別に再読していない（`[部分確定]`）。"}
  - {target: 0x709F40, status: hypothesis, text: "- **`0x709F40` を menu の node 木のルートから毎フレーム呼ぶ site**: `0x709F40` 自体が"}
  - {target: 0x54, status: hypothesis, text: "vtable `+0x54` の再帰合成関数（親 translate 加算 `709f97/709fa1/709faf`、子への"}
  - {target: 0x54, status: hypothesis, text: "`70a05e call [eax+0x54]`）であることは命令で確認したが、その入口 call が menu 描画ループの"}
  - {target: 0x722C60, status: hypothesis, text: "どこか（scene graph 更新 or D3D 描画側）は未読。幾何 node 側の同型関数 `0x722C60` も確認。"}
  - {target: 0x5923E4, status: hypothesis, text: "- **`0x5923E4 fchs` の Path B での不使用**: `592791 mov [esp+0x48],eax` が同じ stack slot を"}
  - {target: 0x48, status: hypothesis, text: "上書きすることを命令で示した。Path B が別の場所で同じ -y を読む grep は 0 件（`[esp+0x48]`"}
  - {target: 0x50, status: hypothesis, text: "の読みは `592760 fld [esp+0x50]` ← Path A のみ、Path B は `592791` で上書き）。"}
  - {target: 0x578C10, status: hypothesis, text: "- **`0x578C10` の引数構造の完全マップ**: C_text が arg4 として渡り `0x576AB0` の arg1 に届く"}
  - {target: 0x58E870, status: hypothesis, text: "- **`0x58E870` の `58f337` 枝で `560920` が font page node を選ぶこと**: `560920` は"}
  - {target: 0x58, status: hypothesis, text: "- **`7 -> 8` の depth 軸の意味**: `+0x58` は depth×-0.008（画面縦ではない）。本稿の z には"}
  - {target: 0x709F40, status: hypothesis, text: "2. 必要なら menu node 木の world transform 更新の入口（`0x709F40` 呼び出し site）を 1 点読む。"}
  - {target: 0xb3fcd4, status: hypothesis, text: "vtable と `0xb3fcd4` リスト）。"}
値表: claims.tsv#46286-46430, targets.tsv

# v909 — book 本文要素の z=0 原点（紙上端 + 45 + 16 = 紙 + 61 design の検証）

計測日: 2026-12-15。入力: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、
`/mnt/d/re/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`）、
`tools/BSAFileExtractor/extracted/menus/book_menu.xml`。
先行: `tmp/re/v906_img_run_y.md`、`tmp/re/v907_img_y_axis.md`、`tmp/re/v908_row_z_store.md`、`tmp/re/v721_text_draw_canon.md`、`tmp/re/v738_depth_apply.md`、`tmp/re/v788_depth_parent.md`、`tmp/re/v662_toggle_slider_label_rect.md`。

## 質問

book の本文要素の z=0 原点（テキスト要素の配置原点）が、画面上で
「紙の上端 + 45 (window y) + 16 (text y) = 紙 + 61 design」に一致するかを命令の連鎖で示す。
併せて行 0 の z が `-(paper.y + 45 + 16 + 35)` になることを示す（#278 の前提）。

---

## 事実

### 1. 前提（座標系・trait・単位）

- UI 平面は x-z、`+0x54`=x / `+0x58`=y（depth） / `+0x5c`=z（画面縦）。`+z` が画面の上（v738 §1、
  `[確定(命令)]`）。
- trait: `x`=`0xFAD` / `y`=`0xFAC` / `locus`=`0xFA6` / `depth`=`0xFAB`。`&true;`=2.0
  （`0x58A1DD: push 2`、v798）。`GetFloat`（`0x588BD0`）は trait が無ければ `fldz`=0.0
  （`0x588BF6`、v798）。
- 画面設計座標: 実機 1920x1200、`canvasScale = min(1920/1280, 1200/960) = 1.25`、
  正規化 screen = 1536x960 design（v596 / v900 §「外部資料で screen() の実幅を確定」）。
  design→device は `×1.25`。
- `book_menu.xml` の親子（`nl -ba`）:
  `menu BookMenu`（L3-9: x0 y0 locus &true;）→ `image book_background`（L31-48: w1152 h856,
  y = `(screen.height - 856)/2`, locus &true;）→ `rect book_page_1_window`（L75-80: x45 y45
  locus &true;）→ `rect book_page_1_pane`（L82-86: x0 y0 locus &true;）→
  `text book_page_1_text`（L98-111: ishtml &true;, x0 y16, locus 無し）。
  `book_next`（L234-245: x600 y765, locus 無し）と `book_page_1_num`（L192-197: x300 y765,
  locus 無し）も `book_background` の子（v900 §「親構造の確定」、終端 `</image>` は L276）。

### 2. 要素ノードの生成と親子付け（instantiator / render）

各 tile は render 時に自前の `NiNode`（vtable `0xa7e38c`、`.?AVNiNode@@`、ctor `0x70B780`）を
`[tile+0x24]` に作り、`0x5894D0` で探した祖先 tile の node に `AttachChild`（vtable `+0x84` =
`0x70AF00`）でぶら下げる。

```text
5894d0: cmp DWORD PTR [ecx+0x24],0 / jne 5894e4   ; 自分（または祖先）の node
5894da: mov ecx,[ecx+0x10] / jne 5894d4            ; [tile+0x10] を親方向へ辿る
5894e4: mov eax,[ecx+0x24]                         ; 最近の祖先 node を返す
```

- 親リンク `[tile+0x10]` は祖先鎖（v786 / v662 §A、`[部分確定]`）。
- TileImage（`0x591600`）: `59193e call 0x70b780` → `591947 mov [ebp+0x24],eax`（C）。
  `591957..59195c` で `C->AttachChild(edi,1)`（自ジオメトリ）、
  `59197d..591986` で `祖先->AttachChild(C,1)`。
- TileRect（`0x591dc0`）: `59211e mov [esi+0x24],eax`（C）、`592121..592135` で
  `C->AttachChild(edi,1)`、`592137..59215f` で `祖先->AttachChild(C,1)`。
- TileText（`0x592390`）: Path B（HTML）は `5927ad mov [esi+0x24],eax`（C_text）。
  共通末尾 `5929a0 mov eax,[esi+0x24]` → `5929a9 push 1` / `5929aa push eax` /
  `5929ab call edx`（祖先 node の `AttachChild(C_text,1)`、祖先は `5923bf call 0x5894d0` の戻り
  `[esp+0x38]`。null なら `59298b..592998` で `[manager+0x54]` に差し替え）。
- 各 tile の C node の local translate は `0x58E870`（rendered tile ごとの配置）が書く。
  親子の world transform 合成は `0x709F40`（NiNode vtable `+0x54`）で行う（§4）。

### 3. 段ごとの z 加算（上から下へ、命令付き）

`0x58E870` は slot2 render（`58e93a..58e941`）を呼んだ後、配置ブロックを実行する。
`58f302` で `GetFloat(tile, 0xFA6 locus)` を 2.0 と比較し、
**等しい → `58f452` 枝**、**等しくない（trait 無し=0 を含む）→ `58f337` 枝**（`58f30e fcomp 2.0`,
`58f316 test ah,0x44`, `58f319 jnp 0x58f452`）。

#### 段 0: メニュー根（最上位 tile）の原点合わせ — `0x58E870` `58f4d3..58f51e`

`parent([tile+0x10]) == manager[0x68]`（MenuRoot `"InterfaceManager: Menus Root"`、`581d30`）の
tile だけに効く（`58f4d3 push 1; push 0; call 0x582160` → `58f4e2 cmp ecx,[eax+0x68]`）。
book_menu root は x=0 y=0（book_menu.xml L8-9）。

```text
58f4ef call 0x57d7a0          ; virtW = 1536
58f4f4 fmul qword [0xa2faa0]  ; ×0.5 = 768
58f4fa fsubr qword [esp+0x4c] ; x' = x - 768      (58f4fe fstp [esp+0x3c])
58f502 call 0x57d7f0          ; virtH = 960
58f507 fadd [esp+0x44]        ; virtH + (-y) = 960 - y
58f50f call 0x57d7f0 / 58f514 fmul 0.5 ; virtH/2 = 480
58f51a fsubr qword [esp+0x4c] ; z' = (960 - y) - 480 = 480 - y
58f51e fstp [esp+0x44]
```

book_menu root（x=0 y=0）は `(x', z') = (-768, 480)` になる。画面設計座標は
`design.x = worldX + virtW/2`、`design.y = virtH/2 - worldZ` で、最上位 tile の XML x/y が
そのまま設計座標になる（`[部分確定]`：MenuRoot への親子付けは 590420/58f4d3 から。実測の紙 bbox
240/65/1680/1135 がこの写像と一致、§陰性対照）。

#### 段 1: 紙 `book_background`（TileImage、locus=2.0）— `58F452` 枝

`58f48b fchs` で trait y を符号反転し、`58f539` で C_bg の local translate.z に入れる。

```text
58f46c..58f476: call 0x588bd0(0xFAD) ; x
58f47b: fstp [esp+0x3c]              ; x
58f47f push 0xfac / 58f486 call 0x588bd0 ; y
58f48b: fchs                         ; -y
58f48d push 0xfab / 58f498 call 0x588bd0 ; depth
58f492: fstp [esp+0x48]              ; push中(esp=-4) → 実体 [esp0+0x44] = -y
58f49d: fmul qword [0xa68fd0]        ; depth × -0.008
58f4aa: fstp [esp+0x40]              ; y軸(depth)
58f522: mov eax,[esi+0x24]           ; C_bg
58f525: mov edx,[esp+0x3c]           ; x
58f529: mov ecx,[esp+0x40]           ; depth×-0.008
58f52d: add eax,0x54
58f530: mov [eax],edx                ; C_bg.x = 192
58f532: mov edx,[esp+0x44]           ; -y = -52
58f536: mov [eax+4],ecx              ; C_bg.y(depth) = 30×-0.008 = -0.24
58f539: mov [eax+8],edx              ; C_bg.z = -52
58f53c..58f5a9: C_bg の子（自ジオメトリ）は shared transform (0,0,0) に戻す
                 (58f58f/58f598: [child+0x58]/[child+0x5c] ← ds:0xb3f9ac/b0)
```

trait y = `(960 - 856)/2 = 52`（book_menu.xml L43-47）→ **この段で z に -52 design が加算**。
`[確定(命令)]`（`0x588BD0(0xFAC)` → `58f48b fchs` → `58f539`）。

#### 段 2: `book_page_1_window`（TileRect、locus=2.0）— `58F452` 枝

同じく `58f48b fchs` → `58f539 mov [eax+8],edx` で C_window の local translate.z に **-45 design**。
`book_page_1_window` は `book_background` の子なので、C_window は `0x5894D0(parent)` で
C_bg に `AttachChild`（`591de9` / `59215f`）。`[確定(命令)]`。

#### 段 3: `book_page_1_pane`（TileRect、locus=2.0）— `58F452` 枝

y=0 → C_pane.z = **-0**（`58f48b fchs` / `58f539`、0 で加算なし）。C_pane は C_window に
`AttachChild`。`[確定(命令)]`。

#### 段 4: `book_page_1_text`（TileText、ishtml=true、locus 無し）— `592390` Path B + `58F337` 枝

1. `0x5923d8..0x5923eb` で trait y を読んで `fchs` する:

```text
5923d8 push 0xfac / 5923df call 0x588bd0 ; y = 16
5923e4 fchs                              ; -16
5923e6 push 0xfd4
5923eb fstp DWORD PTR [esp+0x4c]         ; push中(esp=-4) → 実体 [esp0+0x48] = -16
```

2. しかし book_menu.xml L99 は `<ishtml> &true; </ishtml>`（0xFD8=2.0）。
   `5924a3..5924b7` の ishtml 判定で `[esp+0x17] != 0` となり、
   `5926a4 cmp BYTE [esp+0x17],bl` / `5926a8 jne 0x592784` で **Path B（HTML）** に入る。
   Path B 冒頭 `592789 call 0x401f00`（malloc 0xdc）、`592791 mov [esp+0x48],eax`
   が **上と同じ [esp0+0x48] を malloc 結果（C_text ポインタ）で上書きする**。
   → **Path B では `0x5923e4 fchs` の -y はノード配置に使われない**（`[確定(命令)]`）。

3. Path B は `5927ad mov [esi+0x24],eax`（C_text = NiNode）、
   `5928a4 call 0x578c10`（ecx=font manager、スタックから C_text を渡す。
   `578c6d call 0x578960` → `578c80 call 0x576ab0`、`576ab0` の arg1 は `578c78/578c7c` で
   渡された C_text）。`0x576AB0` は 5 フォントのページ node を作り、`576e1a..576e27`:
   `mov eax,[edi]` / `mov edx,[eax+0x84]` / `push 1` / `push esi` / `mov ecx,edi` /
   `call edx` で **C_text->AttachChild(font_page_node, 1)** する（`edi`=C_text）。
   このとき `576de3..576dfa` で font page node の `+0x54/+0x58/+0x5c` に
   shared transform `ds:0xb3f9a8/ac/b0`（=0）を書く。

4. render から戻った後の `0x58E870` が配置を行う。`book_page_1_text` は `<locus>` 無し →
   `GetFloat(0xFA6)=0.0` ≠ 2.0 → **`58f337` 枝**:

```text
58f337 push 0xfab / 58f33e call 0x588bd0      ; depth = 2
58f343 fstp [esp+0x38]                        ; depth
58f347 mov eax,[esi+0x24]                     ; C_text
58f34a..58f356: ds:0xb3f9a8/ac/b0             ; shared = (0,0,0)
58f35c add eax,0x54
58f35f mov [eax],ecx                          ; C_text.z = shared (0)
58f365 mov [eax+4],edx
58f377 mov [eax+8],edi                        ; C_text local z = 0
58f37a call 0x588bd0(0xFAD) / 58f37f fadd [esp+0x3c] ; x' = x + shared_x = 0
58f396 call 0x588bd0(0xFAC) / 58f39b fsubr qword [esp+0x4c] ; z' = shared_z - y = -16
58f3a6 fstp [esp+0x44]                        ; z' = -16
58f3ae fmul -0.008 / 58f3b4 fadd [esp+0x40]   ; y' = shared_y + depth×-0.008
58f3e1 mov ebp,[esi+0x24]                     ; C_text の子リスト
58f3e6..58f447: 子 node（font page node。560920 フィルタ通過）ごとに
58f42a: mov ecx,[esp+0x3c]                    ; x' = 0
58f42e: mov edx,[esp+0x40]                    ; y' = -0.016
58f432: mov [eax+0x54],ecx
58f435: mov [eax+0x58],edx
58f438: mov [eax+0x5c],ebx                    ; ebx = [esp+0x44] = z' = -16
```

→ **C_text 自身は 0 を加算し、子の font page node の local z に -16 design が加算される**
（`[確定(命令)]`）。これは「祖先が加算しない段」の実例（§5）。
`592983..5929ab` で C_text は C_pane の子にぶら下げられる。

#### 段 5: グリフ行の z（本文レイアウト原点からの相対）— `576ab0` / `576bdc` / `573f10`

`0x578c10 → 0x578960 → 0x577c10 → 0x577b40 → 0x577840 → 0x576ab0`
（v906 §H/I）。`0x576ab0` は行カーソル z を `ds:0xb3f9b0`=0 から始め、
各行描画前に `line+0x20`(0) + `line+0x18`(35) を `fisub` で引く:

```text
576bc1 fldz
576bc9 mov edx,ds:0xb3f9b0
576bdc mov [esp+0x28],edx        ; 行カーソル z = 0
576c4b mov eax,[ecx+0x20]        ; 行の +0x20 = 0（本文）
576c52 add eax,[ecx+0x18]        ; + 行高 35
576c5e mov [esp+0x1c],eax
576c62 fisub [esp+0x1c]          ; z -= 35
576c66 fstp [esp+0x28]           ; 行 0 の z = -35
576c70 mov ebx,[esp+0x28]
```

グリフ `0x573f10` は `v0.z = z + g34` / `v1.z = z + g34 - g28`
（`573f6a fld [ecx+0x34]` / `573f6e fadd [edx+8]` / `573fb0..573fb6`）。
実 `.fnt` の 'A' は g34=21 / g28=27（v908）→ 行 0 のインク上端は要素原点から
`z=-35+21=-14`、下端 `-35+(21-27)=-41`（v908 §1-3）。

### 4. 親子の z 加算が行われる関数（scene graph の世界行列合成）

各 tile の C node は `AttachChild` で入れ子になる（§2）。世界変換の再帰合成は
**`0x709F40`（NiNode vtable `+0x54`）**。`0x70A040..0x70A05E` が子の vtable `+0x54` を呼び、
親の変換と子の local transform を合成する。

```text
709f5a mov ebp,[esp+0xa0]        ; arg1 = 親の worldRotate(3x3)*
709f61 lea ebx,[esi+0x30]        ; &この node の localRotate
709f6a mov ecx,ebp / 709f6c call 0x7100a0 ; 回転合成
709f77 mov ecx,ebx / 709f79 call 0x710490 ; 回転合成(正規化/scale)
709f7e lea edi,[esi+0x54]        ; &この node の localTranslate
709f81 push edi / 709f82..89 call 0x7101f0 ; 親回転 × localTranslate
709f8e fld [eax]
709f90 mov ecx,[esp+0xa4]        ; arg2 = 親の worldTranslate(3 float)*
709f97 fadd [ecx]                ; x = (親回転×local).x + 親.x
709f9e fld [eax+4] / 709fa1 fadd [ecx+4] ; y
709fa8 fld [eax+8] / 709faf fadd [ecx+8] ; z = ... + 親.z
70a040..70a05e: 子 node ごとに vtable+0x54(arg1=&worldRot, arg2=&worldTrans, 1) を呼ぶ
```

`0x7100A0` / `0x710490` は 3x3 行列積、`0x7101F0` は行列×ベクトル
（`7101f0: fld [ecx+...]*[edx+...]` の 3 行）。UI node の localRotate はコンストラクタ
`0x718A50` で identity、localScale=1（`718a58 fld1` / `718a71 fstp [esi+0x30]`）、
shared translate は `ds:0xb3f9a8/ac/b0`=0（v738 §1）。したがって翻訳成分の合成は
**`worldZ(child) = worldZ(parent) + localZ(child)`** に帰着する（回転・スケールが
identity の UI では `[部分確定]`、`0x709F40` の加算命令自体は `[確定(命令)]`）。

幾何 node 側の transform 更新も同型（`0x722C60`、BSScissorTriShape vtable `+0x54`）:
`722cb4 call 0x7100a0` / `722cc1 call 0x710490` / `722cd1 call 0x7101f0` /
`722cd6 fld [eax]` / `722cdf fadd [ecx]`（親回転×local + 親 translate）。

補足: tile 木には trait を祖先合算する絶対座標 getter `0x588C50`（x）/ `0x588CF0`（y）
もある（v662 §A: `588D04/588D73` で `[tile+0x10]` を遡り、`588D6B fadd [esp+0x8]`、locus ゲート付き）。
ただし render/配置（`0x592390` の `5923c4/5923d8`、`0x58E870` の `58f368/58f383/58f467/58f484`）は
生の `0x588BD0`（GetFloat）を使うので、**描画位置の加算は scene graph の `0x709F40` の 1 回だけ**
（絶対 getter の二重加算はない）。`[確定(命令)]`。

### 5. 加算しない段（親子だが座標が独立）

- **`book_page_1_text` の C_text 自身（段 4）**: locus 無し（0.0）のため `58f337` 枝。
  `58f35f/365/377` は C_text の local translate を shared transform `(0,0,0)` に設定し、
  **text の y=16 は C_text には加算されない**。y=16 は子の font page node の
  `58f42a..438`（`child+0x5c = -16`）で加算される。
- **`book_page_1_text` の `0x5923e4 fchs`**: Path B（ishtml=1）では `5923eb` の -16 は
  `592791 mov [esp+0x48],eax`（C_text ポインタ）で上書きされ、配置に使われない（段 4-2）。
  Path A（プレーンテキスト）だけが `592760 fld [esp+0x50]` → `59276f mov [edi+0x5c],eax`
  で -y を layout 子 node の z に入れる（v738、`[確定(命令)]`）。
- **`book_page_1_pane`（段 3）**: x=0 y=0 なので加算量 0（親子関係はあるが座標寄与小）。
- **`book_background_scroll` / scroll 系**: book ではないため対象外。book の紙 `book_background`
  は TileImage (`0x591600`) 経路で、book IMG の `0x575000` とは別関数（v906）。
- **UI の world 変換呼び出し元（毎フレームの起点）**: `0x709F40` は vtable `+0x54` の
  合成関数だが、menu の node 木のルートから誰が各フレームで呼ぶか（scene graph 更新ループの
  呼び出し site）は本便未読（§未確認）。合成式・親子鎖・実測の整合は上で示した。

### 6. 行 0 の z と数値例

一般式（screen.height design = `virtH`、`paper.y = (virtH - 856)/2`）:

```text
C_menu.root  worldZ = virtH/2                         (段0; x=y=0, 最上位)
C_bg         localZ = -paper.y                        (段1; 58f48b/58f539)
C_window     localZ = -45                             (段2)
C_pane       localZ = -0                              (段3)
C_text       localZ = 0                               (段4; 58f377)
font_page    localZ = -16                             (段4; 58f438)
→ 本文 z=0 面 worldZ = virtH/2 - (paper.y + 45 + 0 + 16)
screen design y = virtH/2 - worldZ = paper.y + 61

行 0 baseline localZ = -35                            (576bdc→576c62)
→ worldZ = virtH/2 - (paper.y + 61 + 35)
→ screen design y = paper.y + 61 + 35 = paper.y + 96
行 0 インク上端 localZ = -35 + g34(21) = -14
→ screen design y = paper.y + 61 + 14 = paper.y + 75
```

screen.height=960 design の数値例:

```text
virtH = 960 (57d7f0)
paper.y = (960 - 856)/2 = 52 design
paper.x = (1536 - 1152)/2 = 192 design
本文 z=0 面: worldZ = 480 - (52 + 45 + 16) = 367
             screen y = 480 - 367 = 113 design = 52 + 61
行 0 baseline: worldZ = 480 - (52 + 45 + 16 + 35) = 332
             screen y = 148 design = 113 + 35
行 0 インク上端: localZ = -14 → screen y = 127 design = 113 + 14
```

## 判定

- **条件1（z=0 原点 = 紙上端 + 45 + 16 = 紙 + 61 design）: PASS**。
  `paper.y=52`（XML L43-47）→ `58f48b fchs` / `58f539`（-52）→ window `58f48b/58f539`（-45）→
  pane（-0）→ text は `58f337` 枝で C_text に 0、子 font page に `58f39b fsubr` / `58f438`（-16）。
  scene graph 合成 `0x709f40`（`709f97/709fa1/709faf fadd [ecx+8]`）が親 z + 子 z を加算し、
  worldZ=367 → screen design y=113 (= 52+45+16)。`[確定(命令)]`（数値例は 960 design）。
  ただし最上位 tile の MenuRoot への接続のみ `[部分確定]`（§未確認）。
- **条件2（行 0 の z = -(paper.y + 45 + 16 + 35)）: PASS**。
  `576bdc` の z=ds:0xb3f9b0=0 から `576c62 fisub` で 35 を引き、行 0 は -35。
  z=0 面 screen y=113 design に対し baseline は 148 design = 52+45+16+35、
  インク上端は 127 design（=113+14）。`[確定(命令)]`。
- **#278 への含意**: port の `bodyTop = paper.y + 61 = 113 design` は原作の **z=0 面** と一致し、
  原作のインク上端は `bodyTop + 14 design`（=127 design）。port の「行 0 インク上端 = bodyTop」
  は原作より **14 design（17.5 device）上**にある。14 design 下げる根拠が命令上で成立する。
  `[確定(命令)]`（v908 の未決をこの連鎖で確定）。

---

## 陰性対照（next と num の計算 vs 実測）

実機条件: 1920x1200 device、`canvasScale = 1.25`、design screen = 1536x960。
紙: `book_background` は `book_menu.xml:36-47` より `(x,y)=(192,52)` design →
device `(240,65)`、大きさ 1152x856 design → 1440x1070 device。
これは `docs/evidence/273/03_paper.md` §2 の「矩形 design 1152x856 @ (192,52) → device
240/65/1680/1135」および §3 実測「左端 240 / 右端 1679(排他1680) / 上端 65 / 下端 1134」と一致。
`docs/evidence/pilot_1a/32_paper_2slot.md` §1 も `paper bbox = x[240,1679] y[65,1134]`。

### 1. footer next（`book_menu.xml:234-245`, x=600 / y=765, locus 無し）

`book_next` は `book_background` の子で `<image>`（`TileImage`、typecode `0x386`）だが、
配置経路は同じ `0x58E870` の `58f337` 枝（locus 無し=0.0）で、C_next の local z は shared=0、
子ジオメトリの local translate に `58f48b` 相当の符号反転で `-765` が入る
（`58f39b fsubr` / `58f438`）。x は `58f432` に 600。世界合成 `0x709f40` で親 C_bg の
`-52` と加算される。

```text
計算式:
  design.x = paper.x + next.x = 192 + 600 = 792
  design.y = paper.y + next.y = 52 + 765 = 817
  device.x = 792 × 1.25 = 990.0
  device.y = 817 × 1.25 = 1021.25 → 上端 1021（矩形 y[1021,1076) 幅55）

計算値: 990 / 1021
実測値: 990 / 1021
```

出典（実測・記録）:
- `tmp/re/v900_longrun_book_pilot.md:410`: `本文左 296 / 右 990 / 上端 141 / footer 1021、num 615/1302、prev 右 931、next 990。`
- `docs/evidence/pilot_1a/46_take_exit.md:10`: `footer y765 → device 65 + 765*1.25 = 1021.25、高さ 55`
- `docs/evidence/pilot_1a/46_take_exit.md:13`: `next  x0 = 240 + 600*1.25  = 990.0（右へ伸びる）`
- footer quad の y 実測: `docs/evidence/273/10_after_3AA3.png` / `20_after_22DB0.png` /
  `30_after_8DCCB.png` の quad 色 `(107,79,62)` の bbox は `y 1021..1075`（本便で PNG 実読）。
- 注: `docs/evidence/273` / `docs/evidence/271` のテキストを `grep -rn "990\|1021\|615"`
  しても該当値は出ず（273 は `after_run.txt` の `1021487 bytes` のみ、271 は 0 件）。
  上記の記録値は v900 と pilot_1a/46 にあり、273 のスクショは y=1021 を画素で裏付ける。
  next の quad が x=990 に写るのは next 表示条件（pages>=3/4 の spread）を満たす画面が必要で、
  273 の 3 冊（pages=2/1/2）には next が写らない。x の実測記録は v900:410 の `next 990`。

### 2. footer num（`book_menu.xml:192-211`, x=300 / y=765, locus 無し）

`book_page_1_num` は `<text>`（TileText、ishtml なし → Path A の `0x576670` レイアウト）。
配置は `58f337` 枝で C_num.z=0、レイアウト子 node の z=-765（`58f435/438`）、
x=300（`58f432`）。`<justify> &center; </justify>`（L198）は `0x576763 cmp eax,2` で
offset = `-(width/2)`（v662 §B）なので、数字のインク中心が x=300 に来る。

```text
計算式:
  design.x = paper.x + num.x = 192 + 300 = 492
  design.y = paper.y + num.y = 52 + 765 = 817
  device.x = 492 × 1.25 = 615.0（中心）
  device.y = 817 × 1.25 = 1021.25 → 上端 1021

計算値: 615 / 1021
実測値: 615 / 1021
```

出典（実測・記録）:
- `tmp/re/v900_longrun_book_pilot.md:410`: `num 615/1302`（左 num=615、右 num
  `850 → (192+850)*1.25=1302.5 → 1302`）。
- `docs/evidence/273/10_after_3AA3.png` の実画素（本便で PNG を復号して確認）:
  左 num のインク bbox `x[611,620] y[1025,1051]`（中心 x=615.5）、
  右 num のインク bbox `x[1293,1313] y[1024,1050]`（中心 x=1303、期待 1302.5）。
  数字は `justify=center` で x=615/1302.5 を中心に描かれ、要素の上端 y は 1021.25
  （インク上端はフォントの上余白分 +3〜4 device）。
- footer quad の上端 y=1021 は `docs/evidence/273/10_after_3AA3.png` ほかの bbox
  `y[1021,1075]` と一致（高さ 55 = 44 design × 1.25）。

### 3. 陰性対照の判定

- next: **PASS**（計算 990 / 1021 = 記録実測 990 / 1021、y は画素 bbox 1021..1075 と一致）。
- num: **PASS**（計算 615 / 1021 = 記録実測 615 / 1021、画素 bbox 中心 615.5・y インク 1025 と一致）。
- 停止条件（next / num が再現しない）には該当しない。ずれは無い。

---

## 未確認

- **MenuRoot への book_menu ルート tile の親子付け**: `58f4d3..58f51e` が
  `parent == manager[0x68]` の条件で `virtW/2, virtH/2` を適用することは命令で確認したが、
  590420 が作る book_menu ルート tile が実際に `[manager+0x68]`（MenuRoot）の子として
  親リンク `[tile+0x10]` を張られる site は本便で個別に再読していない（`[部分確定]`）。
  ただし紙 bbox（240/65/1680/1135）と num/next の実測がこの写像
  `design.y = virtH/2 - worldZ` を裏付ける。
- **`0x709F40` を menu の node 木のルートから毎フレーム呼ぶ site**: `0x709F40` 自体が
  vtable `+0x54` の再帰合成関数（親 translate 加算 `709f97/709fa1/709faf`、子への
  `70a05e call [eax+0x54]`）であることは命令で確認したが、その入口 call が menu 描画ループの
  どこか（scene graph 更新 or D3D 描画側）は未読。幾何 node 側の同型関数 `0x722C60` も確認。
- **`0x5923E4 fchs` の Path B での不使用**: `592791 mov [esp+0x48],eax` が同じ stack slot を
  上書きすることを命令で示した。Path B が別の場所で同じ -y を読む grep は 0 件（`[esp+0x48]`
  の読みは `592760 fld [esp+0x50]` ← Path A のみ、Path B は `592791` で上書き）。
- **`0x578C10` の引数構造の完全マップ**: C_text が arg4 として渡り `0x576AB0` の arg1 に届く
  こと、`576e1c..576e27` で C_text へ font page node を `AttachChild` することは読んだが、
  `576AB0` 内の全引数スロットの対応表は一部のみ。
- **`0x58E870` の `58f337` 枝で `560920` が font page node を選ぶこと**: `560920` は
  vtable[4] の型フィルタ（v788 §4）で、font page node が該当することは `58f42a..438` の
  書き込みと実測位置（paper+16）の一致から `[部分確定]`。型 ID の最終照合は未了。
- **`7 -> 8` の depth 軸の意味**: `+0x58` は depth×-0.008（画面縦ではない）。本稿の z には
  入らないが、`58f435` の y 軸値は画面縦と無関係。
- **次ページ / page_2_text / page_2_num**: 同じ経路（x600 window 等）で計算可能だが本便は
  page_1（本文・num）と next のみ検算した。

---

## 次

1. #278: port の本文行 0 のインク上端を `bodyTop + 14 design`（= 原作の z=0 面 + 14）に
   合わせる変更を実装する（現行 port は bodyTop 基準で 14 design 上）。
2. 必要なら menu node 木の world transform 更新の入口（`0x709F40` 呼び出し site）を 1 点読む。
3. `book_page_1_text` の `560920` 型フィルタ通過を実機相当の型 ID で確認する（font page node の
   vtable と `0xb3fcd4` リスト）。
