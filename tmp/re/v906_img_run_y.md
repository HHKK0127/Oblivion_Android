id: v906
title: v906 — book `<IMG>` の y は上端か、高さを引くか（RE L2 裁定）
claim: 5. **停止条件に該当**（共通経路でない＋減算あり）。port への反映は人間裁定に回す。
status: confirmed
kind: 裁定
targets: 0x575000, 0x577b40, 0x576ab0, 0x577060, 0x573f10, 0x576c62, 0x576c70, 0x5772a0, 0x577840, 0x578c10, 0x5928a4, 0x3f800000
evidence: 本文参照
created: 2026-12-14
split: none
claims:
  - {target: -, status: hypothesis, text: "計測日: 2026-12-14。対象: `/mnt/d/re/Oblivion.exe`（VA はすべて image base 0x400000 込みの VA）、"}
  - {target: -, status: hypothesis, text: "0x577060 / 0x577840 / 0x576ab0 で objdump と命令列が一致することを確認して使用）。"}
  - {target: -, status: hypothesis, text: "1. **前提の訂正（引数の数）**: `0x577060` はスタック引数を取らない（`0x57711c c3 ret`）。"}
  - {target: -, status: hypothesis, text: "呼び出し元 `0x5783d3` の push 2 個は `0x577b40` の引数（`0x577c0b c2 0c 00 ret 0xc`）。"}
  - {target: -, status: hypothesis, text: "2. **`[esi+8]..[esi+0x14]` の 4 dword は x / y / w / h ではない。RGBA 色**（float 0..1）。"}
  - {target: -, status: hypothesis, text: "ラン構造体に y という値は存在しない。画像の寸法は **`+0x24` = W / `+0x28` = H**。"}
  - {target: -, status: hypothesis, text: "`[esi+0x18]` は**行揃え**（LEFT=1 / CENTER=2 / RIGHT=4）。"}
  - {target: -, status: hypothesis, text: "3. **画像の縦位置は描画時に作る**（`0x576ab0` → `0x575000`）。基準は「行カーソル z」で、"}
  - {target: -, status: hypothesis, text: "### A. 呼び出し元 0x5783d3 の push 列（1 個ずつ）"}
  - {target: -, status: hypothesis, text: "`ecx` は `lea ecx,[esp+0xc4]` で作るスタック上の spec。`esp` 基準 S = 0x5783b1 の esp。"}
  - {target: -, status: hypothesis, text: "5783b1: 38 5c 24 13 cmp BYTE PTR [esp+0x13],bl ; <IMG> フラグ（0x57815a で 1）"}
  - {target: -, status: hypothesis, text: "5783b5: 74 45 je 0x5783fc"}
  - {target: -, status: hypothesis, text: "5783b7: 8b 54 24 34 mov edx,DWORD PTR [esp+0x34] ; → 0x577b40 arg3（char: 強制改ページ）"}
  - {target: -, status: hypothesis, text: "5783bb: 8b 44 24 18 mov eax,DWORD PTR [esp+0x18] ; → 0x577b40 arg2（int: 改行数 n）"}
  - {target: -, status: hypothesis, text: "5783bf: 52 push edx ; (1) 0x577b40 arg3"}
  - {target: -, status: hypothesis, text: "5783c0: 50 push eax ; (2) 0x577b40 arg2"}
  - {target: -, status: hypothesis, text: "5783c1: 8d 8c 24 c4 00 00 00 lea ecx,[esp+0xc4] ; S-8+0xc4 = S+0xbc = spec 先頭"}
  - {target: -, status: hypothesis, text: "5783c8: 88 5c 24 1b mov BYTE PTR [esp+0x1b],bl ; S-8+0x1b = S+0x13 = <IMG> フラグを 0 に戻す"}
  - {target: -, status: hypothesis, text: "5783cc: 88 9c 24 c8 00 00 00 mov BYTE PTR [esp+0xc8],bl ; spec+0x04 = 0"}
  - {target: -, status: hypothesis, text: "5783d3: e8 88 ec ff ff call 0x577060 ; run* make(spec) ecx=spec, 引数なし"}
  - {target: -, status: hypothesis, text: "5783d8: 8b 4c 24 54 mov ecx,DWORD PTR [esp+0x54] ; ページ容器"}
  - {target: -, status: hypothesis, text: "5783dc: 50 push eax ; (3) 0x577b40 arg1 = run*"}
  - {target: -, status: hypothesis, text: "5783dd: e8 5e f7 ff ff call 0x577b40 ; append(容器, run, n, 強制)"}
  - {target: -, status: hypothesis, text: "- 根拠（別サイトでも同一）: `0x577e80/e81` も同じ 2 push → `0x577e82 lea ecx` → `0x577e94 call 0x577060`。"}
  - {target: -, status: hypothesis, text: "`0x578b2a/2c` は `push 0` / `push ebx` → `0x578b31 call 0x577060`。"}
  - {target: -, status: hypothesis, text: "- `0x577b40` の復帰は `ret 0xc`（3 引数）。`0x577b6b cmp BYTE [esp+0x24]` が arg3、`0x577b85` で"}
  - {target: -, status: hypothesis, text: "- `[esp+0x18]` = 改行数: `0x57841e add DWORD [esp+0x18],1`（`<BR>`/`<DIV>`）、"}
  - {target: -, status: hypothesis, text: "`0x5787eb`/`0x578813 add 2`（`<P>`）、`0x578822 mov DWORD [esp+0x18],0`。"}
  - {target: -, status: hypothesis, text: "- `[esp+0x34]` = 強制改ページ: `0x57881d mov BYTE [esp+0x34],1`（`<HR>`）。"}
  - {target: -, status: hypothesis, text: "### B. 0x577060 が読むもの（引数なし・spec のフィールドのみ）"}
  - {target: -, status: hypothesis, text: "57709f: 8b 4e 18 mov ecx,DWORD PTR [esi+0x18] ; arg5 → run+0x18"}
  - {target: -, status: hypothesis, text: "5770a3: 8b 4e 08 mov ecx,DWORD PTR [esi+0x8] ; 4 dword をスタックへ"}
  - {target: -, status: hypothesis, text: "5770a6: 83 ec 10 sub esp,0x10"}
  - {target: -, status: hypothesis, text: "5770ab: 89 0a mov [edx],ecx ; [esi+0x08]"}
  - {target: -, status: hypothesis, text: "5770ad: 8b 4e 0c mov ecx,[esi+0xc]"}
  - {target: -, status: hypothesis, text: "5770b0: 89 4a 04 mov [edx+0x4],ecx ; [esi+0x0c]"}
  - {target: -, status: hypothesis, text: "5770b3: 8b 4e 10 mov ecx,[esi+0x10]"}
  - {target: -, status: hypothesis, text: "5770b6: 89 4a 08 mov [edx+0x8],ecx ; [esi+0x10]"}
  - {target: -, status: hypothesis, text: "5770b9: 8b 4e 14 mov ecx,[esi+0x14]"}
  - {target: -, status: hypothesis, text: "5770bc: 89 4a 0c mov [edx+0xc],ecx ; [esi+0x14]"}
  - {target: -, status: hypothesis, text: "5770bf: 0f b6 56 04 movzx edx,BYTE PTR [esi+0x4]"}
  - {target: -, status: hypothesis, text: "5770c5: 52 push edx ; arg6 → run+0x04"}
  - {target: -, status: hypothesis, text: "5770c6: 51 push ecx ; arg7 → run+0x00（0..5 にクランプ）"}
  - {target: -, status: hypothesis, text: "5770c9: e8 62 fe ff ff call 0x576f30 ; run ctor"}
  - {target: -, status: hypothesis, text: "5770ea: 8b 46 24 mov eax,[esi+0x24]"}
  - {target: -, status: hypothesis, text: "5770ed: 89 47 24 mov [edi+0x24],eax ; run+0x24 = spec+0x24"}
  - {target: -, status: hypothesis, text: "5770f0: 8b 4e 28 mov ecx,[esi+0x28]"}
  - {target: -, status: hypothesis, text: "5770f3: 89 4f 28 mov [edi+0x28],ecx ; run+0x28 = spec+0x28"}
  - {target: -, status: hypothesis, text: "5770f6: 8b 56 2c mov edx,[esi+0x2c]"}
  - {target: -, status: hypothesis, text: "5770f9: 89 57 2c mov [edi+0x2c],edx ; run+0x2c = spec+0x2c"}
  - {target: -, status: hypothesis, text: "5770fc: 8b 46 34 mov eax,[esi+0x34]"}
  - {target: -, status: hypothesis, text: "5770ff: 89 47 34 mov [edi+0x34],eax ; run+0x34 = spec+0x34"}
  - {target: -, status: hypothesis, text: "577102: c7 47 30 00 00 00 00 mov [edi+0x30],0 ; run+0x30 = 0"}
  - {target: -, status: hypothesis, text: "`0x576f30` の本体が 4 dword を `run+8/+0xc/+0x10/+0x14` に、arg5 を `run+0x18` に書く"}
  - {target: -, status: hypothesis, text: "（`0x576fa4/0x576fab/0x576fb9/0x576fbc/0x576fbf`）。"}
  - {target: -, status: hypothesis, text: "+0x00 フォント番号 0..5 0x578538（FACE）, 0x576f9e（クランプ）, run+0x00"}
  - {target: -, status: hypothesis, text: "+0x04 文字コード 0x577120, 0x5783cc（画像は 0）"}
  - {target: -, status: hypothesis, text: "+0x08 色 R (float) 0x578756（16進→/255）, 0x5776b8（既定）"}
  - {target: -, status: hypothesis, text: "+0x0c 色 G 0x57876d, 0x5776c5（既定）"}
  - {target: -, status: hypothesis, text: "+0x10 色 B 0x57878f, 0x5776cc（既定）"}
  - {target: -, status: hypothesis, text: "+0x14 色 A = 1.0f 0x57879d, 0x5776d9（既定 0x3f800000）"}
  - {target: -, status: hypothesis, text: "+0x18 行揃え 1/2/4 0x57845f=1 / 0x578481=2 / 0x5784a7=4, 既定 1（0x5776dc）, 0x57709f で run+0x18"}
  - {target: -, status: hypothesis, text: "+0x1c std::string 0x5783e8（空）, テクスチャパスは run+0x1c"}
  - {target: -, status: hypothesis, text: "+0x24 W（画像幅） 0x578361 lea [esp+0xe0] → WIDTH の %i"}
  - {target: -, status: hypothesis, text: "+0x28 H（画像高） 0x578392 lea [esp+0xe4] → HEIGHT の %i"}
  - {target: -, status: hypothesis, text: "+0x2c 0（画像時） 0x5783a8 mov DWORD [esp+0xe8],ebx"}
  - {target: -, status: hypothesis, text: "+0x34 予備 0x5770fc（後で 0x5772a0 が run+0x34 = x に上書き）"}
  - {target: -, status: hypothesis, text: "`lea [esp+0xe0]`（= spec+0x24）は 3 push 後の `[esp+0xe4]`（= spec+0x28）と対で、"}
  - {target: -, status: hypothesis, text: "`0x98629e((\"%i\"), 値, &出力)` の出力先。タグ名の文字列は"}
  - {target: -, status: hypothesis, text: "`0xa68ae8 \"WIDTH\"` / `0xa68ae0 \"HEIGHT\"`（0x57834b / 0x57837c で比較）。"}
  - {target: -, status: hypothesis, text: "578736: db 44 24 68 fild DWORD PTR [esp+0x68] ; 赤（16進 2 桁を数値化）"}
  - {target: -, status: hypothesis, text: "57873a: dd 05 d8 dd a3 00 fld QWORD PTR ds:0xa3ddd8 ; 255.0"}
  - {target: -, status: hypothesis, text: "578744: d9 9c 24 ac 00 00 00 fstp DWORD PTR [esp+0xac]"}
  - {target: -, status: hypothesis, text: "57874f: 8b 8c 24 ac 00 00 00 mov ecx,[esp+0xac]"}
  - {target: -, status: hypothesis, text: "578756: 89 8c 24 c4 00 00 00 mov [esp+0xc4],ecx ; spec+0x08 = R"}
  - {target: -, status: hypothesis, text: "57876d: 89 94 24 c8 00 00 00 mov [esp+0xc8],edx ; spec+0x0c = G"}
  - {target: -, status: hypothesis, text: "57879d: 89 8c 24 d0 00 00 00 mov [esp+0xd0],ecx ; spec+0x14 = 1.0"}
  - {target: -, status: hypothesis, text: "- `0xa3ddd8` の 8 バイトは `255.0`（実測: `d= 255.0`）。`0x578736` の前後は"}
  - {target: -, status: hypothesis, text: "`[edi+0]`..`[edi+5]` の 16 進 2 桁×2 を数値化する（`0x98664d` = toupper 系）。"}
  - {target: -, status: hypothesis, text: "- 既定値も色 + 1.0: `0x577690`（spec リセット）で"}
  - {target: -, status: hypothesis, text: "`param_1[2]=_DAT_00a68a90 / [3]=_DAT_00a68a8c / [4]=_DAT_00a68a88 / [5]=0x3f800000`。"}
  - {target: -, status: hypothesis, text: "`0xa68a90/8c/88` は float `0.4588 / 0.2314 / 0.1294`。"}
  - {target: -, status: hypothesis, text: "### E. `spec+0x18` = 行揃え（`LEFT`/`CENTER`/`RIGHT`）"}
  - {target: -, status: hypothesis, text: "57844d: 68 cc 8a a6 00 push 0xa68acc ; \"LEFT\""}
  - {target: -, status: hypothesis, text: "57845f: c7 84 24 d4 00 00 00 01 00 00 00 mov DWORD PTR [esp+0xd4],0x1"}
  - {target: -, status: hypothesis, text: "57846f: 68 c4 8a a6 00 push 0xa68ac4 ; \"CENTER\""}
  - {target: -, status: hypothesis, text: "578481: ... [esp+0xd4],0x2"}
  - {target: -, status: hypothesis, text: "578491: 68 bc 8a a6 00 push 0xa68abc ; \"RIGHT\""}
  - {target: -, status: hypothesis, text: "5784a7: ... [esp+0xd4],0x4"}
  - {target: -, status: hypothesis, text: "直前でタグ名 `0xa68adc \"DIV\"` / 属性名 `0xa68ad4 \"ALIGN\"` を比較している。"}
  - {target: -, status: hypothesis, text: "描画側は行の `+0x24`（= 最初のランの `+0x18`。行 ctor の `param_1[9] = *(param_3+0x18)`）"}
  - {target: -, status: hypothesis, text: "を 4 / 2 と比較して x を寄せる（`0x576c19`〜`0x576c47`）。"}
  - {target: -, status: hypothesis, text: "### F. 画像ランの描画（`0x576ab0`）: z の作り方（区間を丸ごと）"}
  - {target: -, status: hypothesis, text: "`0x576ab0` は `ecx` = ページ容器、arg1 = 要素、arg2 = spec。呼び出し元は `0x578c80` の 1 件だけ。"}
  - {target: -, status: hypothesis, text: "576bbc: a1 a8 f9 b3 00 mov eax,ds:0xb3f9a8"}
  - {target: -, status: hypothesis, text: "576bc3: 8b 0d ac f9 b3 00 mov ecx,ds:0xb3f9ac"}
  - {target: -, status: hypothesis, text: "576bc9: 8b 15 b0 f9 b3 00 mov edx,ds:0xb3f9b0"}
  - {target: -, status: hypothesis, text: "576bcf: 89 44 24 20 mov DWORD PTR [esp+0x20],eax ; 初期 x スロット"}
  - {target: -, status: hypothesis, text: "576bd3: 8b 45 04 mov eax,DWORD PTR [ebp+0x4] ; ページ先頭の行ノード"}
  - {target: -, status: hypothesis, text: "576bd8: 89 4c 24 24 mov DWORD PTR [esp+0x24],ecx ; 初期 y スロット"}
  - {target: -, status: hypothesis, text: "576bdc: 89 54 24 28 mov DWORD PTR [esp+0x28],edx ; 初期 z スロット"}
  - {target: -, status: hypothesis, text: "576be0: 0f 84 d0 01 00 00 je 0x576db6"}
  - {target: -, status: hypothesis, text: "576be6: eb 04 jmp 0x576bec"}
  - {target: -, status: hypothesis, text: "576be8: 8b 44 24 14 mov eax,DWORD PTR [esp+0x14]"}
  - {target: -, status: hypothesis, text: "576bec: 8b 94 24 94 00 00 00 mov edx,DWORD PTR [esp+0x94] ; arg2"}
  - {target: -, status: hypothesis, text: "576bf3: 39 5a 28 cmp DWORD PTR [edx+0x28],ebx"}
  - {target: -, status: hypothesis, text: "576bf6: 0f 8e ba 01 00 00 jle 0x576db6"}
  - {target: -, status: hypothesis, text: "576bfc: 8d 48 08 lea ecx,[eax+0x8] ; &(行ノードの行)"}
  - {target: -, status: hypothesis, text: "576bff: d9 54 24 20 fst DWORD PTR [esp+0x20] ; x = 0.0"}
  - {target: -, status: hypothesis, text: "576c07: 89 44 24 14 mov DWORD PTR [esp+0x14],eax"}
  - {target: -, status: hypothesis, text: "576c0d: 38 42 34 cmp BYTE PTR [edx+0x34],al ; 揃え有効か"}
  - {target: -, status: hypothesis, text: "576c10: 74 07 je 0x576c19"}
  - {target: -, status: hypothesis, text: "576c12: 8b 54 24 18 mov edx,DWORD PTR [esp+0x18] ; 容器"}
  - {target: -, status: hypothesis, text: "576c16: 8b 42 10 mov eax,DWORD PTR [edx+0x10] ; 510"}
  - {target: -, status: hypothesis, text: "576c19: 8b 51 24 mov edx,DWORD PTR [ecx+0x24] ; 行の揃え"}
  - {target: -, status: hypothesis, text: "576c1c: 83 fa 04 cmp edx,0x4"}
  - {target: -, status: hypothesis, text: "576c1f: 75 11 jne 0x576c32"}
  - {target: -, status: hypothesis, text: "576c23: 2b 71 10 sub esi,DWORD PTR [ecx+0x10] ; 幅 - 行幅"}
  - {target: -, status: hypothesis, text: "576c26: 89 74 24 1c mov [esp+0x1c],esi"}
  - {target: -, status: hypothesis, text: "576c2a: db 44 24 1c fild DWORD PTR [esp+0x1c]"}
  - {target: -, status: hypothesis, text: "576c2e: d9 5c 24 20 fstp DWORD PTR [esp+0x20]"}
  - {target: -, status: hypothesis, text: "576c32: 83 fa 02 cmp edx,0x2"}
  - {target: -, status: hypothesis, text: "576c35: 75 14 jne 0x576c4b"}
  - {target: -, status: hypothesis, text: "576c37: 2b 41 10 sub eax,DWORD PTR [ecx+0x10]"}
  - {target: -, status: hypothesis, text: "576c3f: 89 44 24 1c mov [esp+0x1c],eax"}
  - {target: -, status: hypothesis, text: "576c43: db 44 24 1c fild DWORD PTR [esp+0x1c]"}
  - {target: -, status: hypothesis, text: "576c47: d9 5c 24 20 fstp DWORD PTR [esp+0x20]"}
  - {target: -, status: hypothesis, text: "576c4b: 8b 41 20 mov eax,DWORD PTR [ecx+0x20] ; 行+0x20 = (n-1)*35"}
  - {target: -, status: hypothesis, text: "576c4e: d9 54 24 24 fst DWORD PTR [esp+0x24] ; y = 0.0（奥行き）"}
  - {target: -, status: hypothesis, text: "576c52: 03 41 18 add eax,DWORD PTR [ecx+0x18] ; + 行高（画像行は 0）"}
  - {target: -, status: hypothesis, text: "576c55: d9 44 24 28 fld DWORD PTR [esp+0x28]"}
  - {target: -, status: hypothesis, text: "576c59: 8b 69 04 mov ebp,DWORD PTR [ecx+0x4] ; 行の先頭ラン"}
  - {target: -, status: hypothesis, text: "576c5e: 89 44 24 1c mov DWORD PTR [esp+0x1c],eax"}
  - {target: -, status: hypothesis, text: "576c62: da 64 24 1c fisub DWORD PTR [esp+0x1c] ; ★ z = z - (行+0x20 + 行+0x18)"}
  - {target: -, status: hypothesis, text: "576c66: d9 5c 24 28 fstp DWORD PTR [esp+0x28]"}
  - {target: -, status: hypothesis, text: "576c6a: 0f 84 3c 01 00 00 je 0x576dac"}
  - {target: -, status: hypothesis, text: "576c70: 8b 5c 24 28 mov ebx,DWORD PTR [esp+0x28] ; ★ ebx = 今の z"}
  - {target: -, status: hypothesis, text: "576c76: 8b 75 08 mov esi,DWORD PTR [ebp+0x8] ; ラン"}
  - {target: -, status: hypothesis, text: "この区間の減算は `0x576c62` の 1 個だけ（他は add/sub が 0x576c23 と 0x576c37 の x 用）。"}
  - {target: -, status: hypothesis, text: "画像ラン（`run+0x1c` が非空 = テクスチャパス）の四角の引数:"}
  - {target: -, status: hypothesis, text: "576cf8: 8b 44 24 20 mov eax,DWORD PTR [esp+0x20] ; x（揃え後）"}
  - {target: -, status: hypothesis, text: "576cfc: db 46 34 fild DWORD PTR [esi+0x34] ; run の x"}
  - {target: -, status: hypothesis, text: "576cff: 8b 4c 24 24 mov ecx,DWORD PTR [esp+0x24] ; 0（奥行き）"}
  - {target: -, status: hypothesis, text: "576d03: 89 44 24 38 mov [esp+0x38],eax"}
  - {target: -, status: hypothesis, text: "576d07: 8b 46 2c mov eax,DWORD PTR [esi+0x2c] ; 0"}
  - {target: -, status: hypothesis, text: "576d0a: d8 44 24 20 fadd DWORD PTR [esp+0x20] ; x + runX"}
  - {target: -, status: hypothesis, text: "576d0e: 03 46 28 add eax,DWORD PTR [esi+0x28] ; + H → 四角の高さ"}
  - {target: -, status: hypothesis, text: "576d11: 8b d3 mov edx,ebx ; ★ z（0x576c70 の値）"}
  - {target: -, status: hypothesis, text: "576d14: d9 5c 24 3c fstp DWORD PTR [esp+0x3c]"}
  - {target: -, status: hypothesis, text: "576d18: 8b 46 24 mov eax,DWORD PTR [esi+0x24] ; W"}
  - {target: -, status: hypothesis, text: "576d1b: 8b 7c 24 3c mov edi,DWORD PTR [esp+0x3c]"}
  - {target: -, status: hypothesis, text: "576d20: 83 ec 0c sub esp,0xc"}
  - {target: -, status: hypothesis, text: "576d25: 83 ec 08 sub esp,0x8"}
  - {target: -, status: hypothesis, text: "576d2a: 89 48 04 mov DWORD PTR [eax+0x4],ecx ; vec.y = 0"}
  - {target: -, status: hypothesis, text: "576d31: 89 64 24 38 mov DWORD PTR [esp+0x38],esp"}
  - {target: -, status: hypothesis, text: "576d3f: 8b 76 1c mov esi,DWORD PTR [esi+0x1c] ; テクスチャパス"}
  - {target: -, status: hypothesis, text: "576d47: e8 84 bb e8 ff call 0x4028d0 ; path を string へ"}
  - {target: -, status: hypothesis, text: "576d63: e8 98 e2 ff ff call 0x575000 ; quad(path, vec{x,0,z}, W, H)"}
  - {target: -, status: hypothesis, text: "576c97: 8b 44 24 20 mov eax,DWORD PTR [esp+0x20] ; x"}
  - {target: -, status: hypothesis, text: "576c9b: db 46 34 fild DWORD PTR [esi+0x34] ; run の x"}
  - {target: -, status: hypothesis, text: "576c9e: 8b 54 24 24 mov edx,DWORD PTR [esp+0x24] ; 0（奥行き）"}
  - {target: -, status: hypothesis, text: "576ca2: 89 44 24 2c mov DWORD PTR [esp+0x2c],eax"}
  - {target: -, status: hypothesis, text: "576ca8: d8 44 24 20 fadd DWORD PTR [esp+0x20]"}
  - {target: -, status: hypothesis, text: "576cb0: 89 54 24 30 mov DWORD PTR [esp+0x30],edx ; pos.y = 0"}
  - {target: -, status: hypothesis, text: "576cb4: d9 5c 24 2c fstp DWORD PTR [esp+0x2c] ; pos.x = x + runX"}
  - {target: -, status: hypothesis, text: "576cc7: 8d 7e 08 lea edi,[esi+0x8] ; &run の色"}
  - {target: -, status: hypothesis, text: "576ccb: 8d 7c 24 30 lea edi,[esp+0x30] ; 1 push 後 → &pos = S+0x2c"}
  - {target: -, status: hypothesis, text: "576cea: 89 5c 24 48 mov DWORD PTR [esp+0x48],ebx ; 5 push 後 → S+0x34 = pos.z = z"}
  - {target: -, status: hypothesis, text: "### G. `0x575000` の四角（z .. z+H）と UV"}
  - {target: -, status: hypothesis, text: "`0x575000` の xref は **`0x576d63` の 1 件のみ**。テクスチャ名は `0x5752d2 push 0xa68a40`"}
  - {target: -, status: hypothesis, text: "pfVar5[0xb] = param_5;"}
  - {target: -, status: hypothesis, text: "該当命令（`0x575082`〜`0x57514f`、浮動小数の退避が挟まるため要点だけ）:"}
  - {target: -, status: hypothesis, text: "575082: d9 44 24 54 fld DWORD PTR [esp+0x54] ; param_3 (x)"}
  - {target: -, status: hypothesis, text: "57508c: d9 44 24 58 fld DWORD PTR [esp+0x58] ; param_4 (y)"}
  - {target: -, status: hypothesis, text: "57509c: db 44 24 64 fild DWORD PTR [esp+0x64] ; (int)param_7 = H"}
  - {target: -, status: hypothesis, text: "5750a2: 89 57 04 mov [edi+0x4],edx ; v0.y = y"}
  - {target: -, status: hypothesis, text: "5750a8: dd 54 24 24 fst QWORD PTR [esp+0x24]"}
  - {target: -, status: hypothesis, text: "5750cc: 89 47 08 mov [edi+0x8],eax ; v0.z = z + H"}
  - {target: -, status: hypothesis, text: "57514f: 89 57 2c mov [edi+0x2c],edx ; v3.z = z"}
  - {target: -, status: hypothesis, text: "UV（`0x5752xx` 以降、同逆コンパイル `277963-277991`）: 頂点 0（z+H）に `(0, 0)`、"}
  - {target: -, status: hypothesis, text: "`0x573f10`（テキストの 1 グリフ分の四角）:"}
  - {target: -, status: hypothesis, text: "573f6a: d9 41 34 fld DWORD PTR [ecx+0x34] ; glyph+0x34"}
  - {target: -, status: hypothesis, text: "573f6e: d8 42 08 fadd DWORD PTR [edx+0x8] ; + vec.z"}
  - {target: -, status: hypothesis, text: "573f7a: d9 5c 24 14 fstp DWORD PTR [esp+0x14] ; v0.z = z + g34"}
  - {target: -, status: hypothesis, text: "573fb0: d9 41 34 fld DWORD PTR [ecx+0x34]"}
  - {target: -, status: hypothesis, text: "573fb3: d8 42 08 fadd DWORD PTR [edx+0x8]"}
  - {target: -, status: hypothesis, text: "573fb6: d8 61 28 fsub DWORD PTR [ecx+0x28] ; - glyph+0x28"}
  - {target: -, status: hypothesis, text: "573fc3: d9 5c 24 18 fstp DWORD PTR [esp+0x18] ; v1.z = z + g34 - g28"}
  - {target: -, status: hypothesis, text: "行高の式は `0x57791d-0x577930`: `f2i(g28 - g34 + FontData[0])`。"}
  - {target: -, status: hypothesis, text: "`FontData[0] = 28`（Kingthings, `v900` の実測）、行高 = 35（`0xB12E08`）→ `g28 - g34 = 7`。"}
  - {target: -, status: hypothesis, text: "1. 行送りは z を減算する（0x576c62 fisub）。2 行目は 1 行目より小さい z。"}
  - {target: -, status: hypothesis, text: "画像行は高さを積まない（`line+0x18 = 0` は `0x577710` の ctor 初期化のみで、`0x5772a0` が"}
  - {target: -, status: hypothesis, text: "`line+0x18` を書くのは文字ランの分岐 `279595-279599` だけ）。したがって画像のベースラインは"}
  - {target: -, status: hypothesis, text: "(a) 画像が直前の本文行に連結される（改行数 0、0x577b40 → 0x577840(n=0) → 0x5772a0）"}
  - {target: -, status: hypothesis, text: "`ebx = z` は 0x576c70 で入り、0x576d11（画像の vec.z）と 0x576cea（テキストの pos.z）で使われ、"}
  - {target: -, status: hypothesis, text: "行の終わりに `0x576da8 fldz / 0x576daa xor ebx,ebx` で 0 に戻る（ebx が 0 定数でない証拠）。"}
  - {target: -, status: hypothesis, text: "0x575000 の xref : 0x576d63 の 1 件のみ"}
  - {target: -, status: hypothesis, text: "0x576ab0 の xref : 0x578c80 の 1 件のみ（FUN_00578c10 内）"}
  - {target: -, status: hypothesis, text: "0x578c10 の xref : 0x5928a4 の 1 件のみ（TileText 0x592xxx）"}
  - {target: -, status: hypothesis, text: "0x577c10 の xref : 0x5789b9 の 1 件のみ（FUN_00578960 内）"}
  - {target: -, status: hypothesis, text: "- book のラングラフは `0x5928a4` → `0x578c10` → `0x578960` → `0x577c10` → `0x577b40` → `0x577840`"}
  - {target: -, status: hypothesis, text: "→ 描画 `0x576ab0` → 画像 `0x575000` の 1 本道。menu の `<image>`（紙 1152x856, design y52）は"}
  - {target: -, status: hypothesis, text: "この道を通らない（`0x575000` の呼び出し元は 1 件だけ）。"}
  - {target: -, status: hypothesis, text: "- 画像テクスチャ名も `(BookIMG)`（`0x5752d2`）で book 専用の名前空間。"}
  - {target: -, status: hypothesis, text: "- テキストの四角（`0x573f10`）と画像の四角（`0x575000`）は**同じ vec{x, 0, z}** を受け、"}
  - {target: -, status: hypothesis, text: "上下の向きは z の符号 1 つで共有される（F 節の `0x576c70` → `0x573f10` の `[esp+0x34]` と"}
  - {target: -, status: hypothesis, text: "`0x575000` の `vec.z` が同じ ebx）。テキストが正立している以上、画像も同じ +z が上。"}
  - {target: -, status: hypothesis, text: "`0x575000` は **menu の `<image>` と共通経路ではない**。かつ **減算がある**"}
  - {target: -, status: hypothesis, text: "（`0x576c62 fisub` で行カーソルの z を毎行引き、四角の上端は `z + H` = 画面上は `−H`）。"}
  - {target: -, status: hypothesis, text: "存在しない（フォントは BSA 内）。`Oblivion - Misc.bsa` の簡易パースではサイズ 0x3928 の"}
  - {target: -, status: hypothesis, text: "- 要素ノードの配置（`0x578c10` の arg1 = 要素、`vtable+0x84`）。テキスト塊の原点が"}
  - {target: -, status: hypothesis, text: "- menu `<image>`（紙）の実装関数そのもの（`0x575000` を通らないことは確定、実体は未特定）。"}
  - {target: -, status: hypothesis, text: "2. 要素の配置（テキスト塊の原点が上端か下端か）を 1 点読む（`0x5928a4` の前後と"}
  - {target: -, status: hypothesis, text: "`vtable+0x84` の実装）。1 行画像の本の見え方がこれで決まる。"}
値表: claims.tsv#45935-46148, targets.tsv

# v906 — book `<IMG>` の y は上端か、高さを引くか（RE L2 裁定）

計測日: 2026-12-14。対象: `/mnt/d/re/Oblivion.exe`（VA はすべて image base 0x400000 込みの VA）、
`/mnt/d/re/objdump_text.txt`、`docs/Oblivion_decompiled.c`（同一バイナリの逆コンパイル。
0x577060 / 0x577840 / 0x576ab0 で objdump と命令列が一致することを確認して使用）。

---

## 裁定

1. **前提の訂正（引数の数）**: `0x577060` はスタック引数を取らない（`0x57711c c3 ret`）。
   呼び出し元 `0x5783d3` の push 2 個は `0x577b40` の引数（`0x577c0b c2 0c 00 ret 0xc`）。
2. **`[esi+8]..[esi+0x14]` の 4 dword は x / y / w / h ではない。RGBA 色**（float 0..1）。
   ラン構造体に y という値は存在しない。画像の寸法は **`+0x24` = W / `+0x28` = H**。
   `[esi+0x18]` は**行揃え**（LEFT=1 / CENTER=2 / RIGHT=4）。
3. **画像の縦位置は描画時に作る**（`0x576ab0` → `0x575000`）。基準は「行カーソル z」で、
   四角は **z .. z+H**、**+z が画面の上**。したがって
   **画面上端 = ベースライン z − H（高さを引く）**。y が上端ではない。
4. 帰結: 1024 の画像は**上へ**抜ける（下へ伸びて画面下端で切れる、ではない）。
   `docs/evidence/pilot_1a/58_img_dds.md` §5 の「y は上端で `-h` は無く、下へ伸びる」は**誤り**。
   紙（menu の `<image>`）はこの経路を通らないため、根拠にならない（陰性対照の節）。
5. **停止条件に該当**（共通経路でない＋減算あり）。port への反映は人間裁定に回す。

---

## 事実

### A. 呼び出し元 0x5783d3 の push 列（1 個ずつ）

`ecx` は `lea ecx,[esp+0xc4]` で作るスタック上の spec。`esp` 基準 S = 0x5783b1 の esp。

```text
5783b1: 38 5c 24 13       cmp  BYTE PTR [esp+0x13],bl      ; <IMG> フラグ（0x57815a で 1）
5783b5: 74 45             je   0x5783fc
5783b7: 8b 54 24 34       mov  edx,DWORD PTR [esp+0x34]    ; → 0x577b40 arg3（char: 強制改ページ）
5783bb: 8b 44 24 18       mov  eax,DWORD PTR [esp+0x18]    ; → 0x577b40 arg2（int: 改行数 n）
5783bf: 52                push edx                         ; (1) 0x577b40 arg3
5783c0: 50                push eax                         ; (2) 0x577b40 arg2
5783c1: 8d 8c 24 c4 00 00 00  lea ecx,[esp+0xc4]           ; S-8+0xc4 = S+0xbc = spec 先頭
5783c8: 88 5c 24 1b       mov  BYTE PTR [esp+0x1b],bl      ; S-8+0x1b = S+0x13 = <IMG> フラグを 0 に戻す
5783cc: 88 9c 24 c8 00 00 00  mov BYTE PTR [esp+0xc8],bl    ; spec+0x04 = 0
5783d3: e8 88 ec ff ff    call 0x577060                    ; run* make(spec)   ecx=spec, 引数なし
5783d8: 8b 4c 24 54       mov  ecx,DWORD PTR [esp+0x54]    ; ページ容器
5783dc: 50                push eax                         ; (3) 0x577b40 arg1 = run*
5783dd: e8 5e f7 ff ff    call 0x577b40                    ; append(容器, run, n, 強制)
```

- 根拠（別サイトでも同一）: `0x577e80/e81` も同じ 2 push → `0x577e82 lea ecx` → `0x577e94 call 0x577060`。
  `0x578b2a/2c` は `push 0` / `push ebx` → `0x578b31 call 0x577060`。
- `0x577b40` の復帰は `ret 0xc`（3 引数）。`0x577b6b cmp BYTE [esp+0x24]` が arg3、`0x577b85` で
  `FUN_00577840(run, arg2)` を呼ぶ（逆コンパイル `FUN_00577b40(param_1,param_2,param_3,char param_4)`）。
- `[esp+0x18]` = 改行数: `0x57841e add DWORD [esp+0x18],1`（`<BR>`/`<DIV>`）、
  `0x5787eb`/`0x578813 add 2`（`<P>`）、`0x578822 mov DWORD [esp+0x18],0`。
- `[esp+0x34]` = 強制改ページ: `0x57881d mov BYTE [esp+0x34],1`（`<HR>`）。

### B. 0x577060 が読むもの（引数なし・spec のフィールドのみ）

```text
57709f: 8b 4e 18     mov  ecx,DWORD PTR [esi+0x18]   ; arg5 → run+0x18
5770a2: 51           push ecx
5770a3: 8b 4e 08     mov  ecx,DWORD PTR [esi+0x8]    ; 4 dword をスタックへ
5770a6: 83 ec 10     sub  esp,0x10
5770a9: 8b d4        mov  edx,esp
5770ab: 89 0a        mov  [edx],ecx                  ; [esi+0x08]
5770ad: 8b 4e 0c     mov  ecx,[esi+0xc]
5770b0: 89 4a 04     mov  [edx+0x4],ecx              ; [esi+0x0c]
5770b3: 8b 4e 10     mov  ecx,[esi+0x10]
5770b6: 89 4a 08     mov  [edx+0x8],ecx              ; [esi+0x10]
5770b9: 8b 4e 14     mov  ecx,[esi+0x14]
5770bc: 89 4a 0c     mov  [edx+0xc],ecx              ; [esi+0x14]
5770bf: 0f b6 56 04  movzx edx,BYTE PTR [esi+0x4]
5770c3: 8b 0e        mov  ecx,DWORD PTR [esi]
5770c5: 52           push edx                        ; arg6 → run+0x04
5770c6: 51           push ecx                        ; arg7 → run+0x00（0..5 にクランプ）
5770c9: e8 62 fe ff ff  call 0x576f30               ; run ctor
5770ea: 8b 46 24     mov  eax,[esi+0x24]
5770ed: 89 47 24     mov  [edi+0x24],eax             ; run+0x24 = spec+0x24
5770f0: 8b 4e 28     mov  ecx,[esi+0x28]
5770f3: 89 4f 28     mov  [edi+0x28],ecx             ; run+0x28 = spec+0x28
5770f6: 8b 56 2c     mov  edx,[esi+0x2c]
5770f9: 89 57 2c     mov  [edi+0x2c],edx             ; run+0x2c = spec+0x2c
5770fc: 8b 46 34     mov  eax,[esi+0x34]
5770ff: 89 47 34     mov  [edi+0x34],eax             ; run+0x34 = spec+0x34
577102: c7 47 30 00 00 00 00  mov [edi+0x30],0       ; run+0x30 = 0
57711c: c3           ret                             ; ← 引数なし
```

`0x576f30` の本体が 4 dword を `run+8/+0xc/+0x10/+0x14` に、arg5 を `run+0x18` に書く
（`0x576fa4/0x576fab/0x576fb9/0x576fbc/0x576fbf`）。

### C. spec のフィールド同定

```text
off      意味                根拠（書き手 / 読み手）
+0x00    フォント番号 0..5    0x578538（FACE）, 0x576f9e（クランプ）, run+0x00
+0x04    文字コード          0x577120, 0x5783cc（画像は 0）
+0x08    色 R (float)        0x578756（16進→/255）, 0x5776b8（既定）
+0x0c    色 G                0x57876d, 0x5776c5（既定）
+0x10    色 B                0x57878f, 0x5776cc（既定）
+0x14    色 A = 1.0f         0x57879d, 0x5776d9（既定 0x3f800000）
+0x18    行揃え 1/2/4        0x57845f=1 / 0x578481=2 / 0x5784a7=4, 既定 1（0x5776dc）, 0x57709f で run+0x18
+0x1c    std::string         0x5783e8（空）, テクスチャパスは run+0x1c
+0x24    W（画像幅）         0x578361 lea [esp+0xe0] → WIDTH の %i
+0x28    H（画像高）         0x578392 lea [esp+0xe4] → HEIGHT の %i
+0x2c    0（画像時）         0x5783a8 mov DWORD [esp+0xe8],ebx
+0x34    予備                0x5770fc（後で 0x5772a0 が run+0x34 = x に上書き）
```

`lea [esp+0xe0]`（= spec+0x24）は 3 push 後の `[esp+0xe4]`（= spec+0x28）と対で、
`0x98629e(("%i"), 値, &出力)` の出力先。タグ名の文字列は
`0xa68ae8 "WIDTH"` / `0xa68ae0 "HEIGHT"`（0x57834b / 0x57837c で比較）。

### D. 4 dword が色である証拠（`#RRGGBB` の正規化）

```text
578736: db 44 24 68        fild   DWORD PTR [esp+0x68]    ; 赤（16進 2 桁を数値化）
57873a: dd 05 d8 dd a3 00  fld    QWORD PTR ds:0xa3ddd8   ; 255.0
578740: dc f9              fdiv   st(1),st
578744: d9 9c 24 ac 00 00 00  fstp DWORD PTR [esp+0xac]
57874f: 8b 8c 24 ac 00 00 00  mov ecx,[esp+0xac]
578756: 89 8c 24 c4 00 00 00  mov [esp+0xc4],ecx          ; spec+0x08 = R
57875d: d8 f1              fdiv   st,st(1)
57876d: 89 94 24 c8 00 00 00  mov [esp+0xc8],edx          ; spec+0x0c = G
57877f: d9 e8              fld1
57879d: 89 8c 24 d0 00 00 00  mov [esp+0xd0],ecx          ; spec+0x14 = 1.0
```

- `0xa3ddd8` の 8 バイトは `255.0`（実測: `d= 255.0`）。`0x578736` の前後は
  `[edi+0]`..`[edi+5]` の 16 進 2 桁×2 を数値化する（`0x98664d` = toupper 系）。
- 既定値も色 + 1.0: `0x577690`（spec リセット）で
  `param_1[2]=_DAT_00a68a90 / [3]=_DAT_00a68a8c / [4]=_DAT_00a68a88 / [5]=0x3f800000`。
  `0xa68a90/8c/88` は float `0.4588 / 0.2314 / 0.1294`。

### E. `spec+0x18` = 行揃え（`LEFT`/`CENTER`/`RIGHT`）

```text
57844d: 68 cc 8a a6 00     push   0xa68acc        ; "LEFT"
57845f: c7 84 24 d4 00 00 00 01 00 00 00  mov DWORD PTR [esp+0xd4],0x1
57846f: 68 c4 8a a6 00     push   0xa68ac4        ; "CENTER"
578481: ... [esp+0xd4],0x2
578491: 68 bc 8a a6 00     push   0xa68abc        ; "RIGHT"
5784a7: ... [esp+0xd4],0x4
```

直前でタグ名 `0xa68adc "DIV"` / 属性名 `0xa68ad4 "ALIGN"` を比較している。
描画側は行の `+0x24`（= 最初のランの `+0x18`。行 ctor の `param_1[9] = *(param_3+0x18)`）
を 4 / 2 と比較して x を寄せる（`0x576c19`〜`0x576c47`）。

### F. 画像ランの描画（`0x576ab0`）: z の作り方（区間を丸ごと）

`0x576ab0` は `ecx` = ページ容器、arg1 = 要素、arg2 = spec。呼び出し元は `0x578c80` の 1 件だけ。

```text
576bbc: a1 a8 f9 b3 00     mov    eax,ds:0xb3f9a8
576bc1: d9 ee              fldz
576bc3: 8b 0d ac f9 b3 00  mov    ecx,ds:0xb3f9ac
576bc9: 8b 15 b0 f9 b3 00  mov    edx,ds:0xb3f9b0
576bcf: 89 44 24 20        mov    DWORD PTR [esp+0x20],eax   ; 初期 x スロット
576bd3: 8b 45 04           mov    eax,DWORD PTR [ebp+0x4]    ; ページ先頭の行ノード
576bd6: 3b c3              cmp    eax,ebx
576bd8: 89 4c 24 24        mov    DWORD PTR [esp+0x24],ecx   ; 初期 y スロット
576bdc: 89 54 24 28        mov    DWORD PTR [esp+0x28],edx   ; 初期 z スロット
576be0: 0f 84 d0 01 00 00  je     0x576db6
576be6: eb 04              jmp    0x576bec
576be8: 8b 44 24 14        mov    eax,DWORD PTR [esp+0x14]
576bec: 8b 94 24 94 00 00 00  mov  edx,DWORD PTR [esp+0x94]  ; arg2
576bf3: 39 5a 28           cmp    DWORD PTR [edx+0x28],ebx
576bf6: 0f 8e ba 01 00 00  jle    0x576db6
576bfc: 8d 48 08           lea    ecx,[eax+0x8]              ; &(行ノードの行)
576bff: d9 54 24 20        fst    DWORD PTR [esp+0x20]       ; x = 0.0
576c03: 8b 00              mov    eax,DWORD PTR [eax]        ; 次の行ノード
576c05: 8b 09              mov    ecx,DWORD PTR [ecx]        ; 行
576c07: 89 44 24 14        mov    DWORD PTR [esp+0x14],eax
576c0b: 33 c0              xor    eax,eax
576c0d: 38 42 34           cmp    BYTE PTR [edx+0x34],al     ; 揃え有効か
576c10: 74 07              je     0x576c19
576c12: 8b 54 24 18        mov    edx,DWORD PTR [esp+0x18]   ; 容器
576c16: 8b 42 10           mov    eax,DWORD PTR [edx+0x10]   ; 510
576c19: 8b 51 24           mov    edx,DWORD PTR [ecx+0x24]   ; 行の揃え
576c1c: 83 fa 04           cmp    edx,0x4
576c1f: 75 11              jne    0x576c32
576c21: 8b f0              mov    esi,eax
576c23: 2b 71 10           sub    esi,DWORD PTR [ecx+0x10]   ; 幅 - 行幅
576c26: 89 74 24 1c        mov    [esp+0x1c],esi
576c2a: db 44 24 1c        fild   DWORD PTR [esp+0x1c]
576c2e: d9 5c 24 20        fstp   DWORD PTR [esp+0x20]
576c32: 83 fa 02           cmp    edx,0x2
576c35: 75 14              jne    0x576c4b
576c37: 2b 41 10           sub    eax,DWORD PTR [ecx+0x10]
576c3a: 99                 cdq
576c3b: 2b c2              sub    eax,edx
576c3d: d1 f8              sar    eax,1
576c3f: 89 44 24 1c        mov    [esp+0x1c],eax
576c43: db 44 24 1c        fild   DWORD PTR [esp+0x1c]
576c47: d9 5c 24 20        fstp   DWORD PTR [esp+0x20]
576c4b: 8b 41 20           mov    eax,DWORD PTR [ecx+0x20]   ; 行+0x20 = (n-1)*35
576c4e: d9 54 24 24        fst    DWORD PTR [esp+0x24]       ; y = 0.0（奥行き）
576c52: 03 41 18           add    eax,DWORD PTR [ecx+0x18]   ; + 行高（画像行は 0）
576c55: d9 44 24 28        fld    DWORD PTR [esp+0x28]
576c59: 8b 69 04           mov    ebp,DWORD PTR [ecx+0x4]    ; 行の先頭ラン
576c5c: 3b eb              cmp    ebp,ebx
576c5e: 89 44 24 1c        mov    DWORD PTR [esp+0x1c],eax
576c62: da 64 24 1c        fisub  DWORD PTR [esp+0x1c]       ; ★ z = z - (行+0x20 + 行+0x18)
576c66: d9 5c 24 28        fstp   DWORD PTR [esp+0x28]
576c6a: 0f 84 3c 01 00 00  je     0x576dac
576c70: 8b 5c 24 28        mov    ebx,DWORD PTR [esp+0x28]   ; ★ ebx = 今の z
576c74: dd d8              fstp   st(0)
576c76: 8b 75 08           mov    esi,DWORD PTR [ebp+0x8]    ; ラン
```

この区間の減算は `0x576c62` の 1 個だけ（他は add/sub が 0x576c23 と 0x576c37 の x 用）。

画像ラン（`run+0x1c` が非空 = テクスチャパス）の四角の引数:

```text
576cf8: 8b 44 24 20     mov    eax,DWORD PTR [esp+0x20]   ; x（揃え後）
576cfc: db 46 34        fild   DWORD PTR [esi+0x34]       ; run の x
576cff: 8b 4c 24 24     mov    ecx,DWORD PTR [esp+0x24]   ; 0（奥行き）
576d03: 89 44 24 38     mov    [esp+0x38],eax
576d07: 8b 46 2c        mov    eax,DWORD PTR [esi+0x2c]   ; 0
576d0a: d8 44 24 20     fadd   DWORD PTR [esp+0x20]       ; x + runX
576d0e: 03 46 28        add    eax,DWORD PTR [esi+0x28]   ; + H  → 四角の高さ
576d11: 8b d3           mov    edx,ebx                    ; ★ z（0x576c70 の値）
576d13: 50              push   eax                        ; arg = H
576d14: d9 5c 24 3c     fstp   DWORD PTR [esp+0x3c]
576d18: 8b 46 24        mov    eax,DWORD PTR [esi+0x24]   ; W
576d1b: 8b 7c 24 3c     mov    edi,DWORD PTR [esp+0x3c]
576d1f: 50              push   eax                        ; arg = W
576d20: 83 ec 0c        sub    esp,0xc
576d23: 8b c4           mov    eax,esp
576d25: 83 ec 08        sub    esp,0x8
576d28: 89 38           mov    DWORD PTR [eax],edi        ; vec.x = x + runX
576d2a: 89 48 04        mov    DWORD PTR [eax+0x4],ecx    ; vec.y = 0
576d2d: 8b cc           mov    ecx,esp
576d2f: 33 ff           xor    edi,edi
576d31: 89 64 24 38     mov    DWORD PTR [esp+0x38],esp
576d35: 89 39           mov    DWORD PTR [ecx],edi        ; std::string 0 初期化
576d3f: 8b 76 1c        mov    esi,DWORD PTR [esi+0x1c]   ; テクスチャパス
576d42: 57              push   edi
576d43: 56              push   esi
576d44: 89 50 08        mov    DWORD PTR [eax+8],edx      ; ★ vec.z = z
576d47: e8 84 bb e8 ff  call   0x4028d0                   ; path を string へ
576d63: e8 98 e2 ff ff  call   0x575000                   ; quad(path, vec{x,0,z}, W, H)
```

同じ行カーソル z がテキスト側の位置にも入る（`pos` は `{x, 0, z}` の 3 float）:

```text
576c97: 8b 44 24 20     mov    eax,DWORD PTR [esp+0x20]   ; x
576c9b: db 46 34        fild   DWORD PTR [esi+0x34]       ; run の x
576c9e: 8b 54 24 24     mov    edx,DWORD PTR [esp+0x24]   ; 0（奥行き）
576ca2: 89 44 24 2c     mov    DWORD PTR [esp+0x2c],eax
576ca8: d8 44 24 20     fadd   DWORD PTR [esp+0x20]
576cb0: 89 54 24 30     mov    DWORD PTR [esp+0x30],edx   ; pos.y = 0
576cb4: d9 5c 24 2c     fstp   DWORD PTR [esp+0x2c]       ; pos.x = x + runX
576cc7: 8d 7e 08        lea    edi,[esi+0x8]              ; &run の色
576ccb: 8d 7c 24 30     lea    edi,[esp+0x30]             ; 1 push 後 → &pos = S+0x2c
576cea: 89 5c 24 48     mov    DWORD PTR [esp+0x48],ebx   ; 5 push 後 → S+0x34 = pos.z = z
```

### G. `0x575000` の四角（z .. z+H）と UV

`0x575000` の xref は **`0x576d63` の 1 件のみ**。テクスチャ名は `0x5752d2 push 0xa68a40`
= 文字列 **`(BookIMG)`**。

逆コンパイル（同バイナリ、`docs/Oblivion_decompiled.c:277896-277907`）:

```c
*pfVar5 = param_3;                        /* v0 = (x, y, z + H) */
pfVar5[1] = param_4;
pfVar5[2] = param_5 + (float)(int)param_7;
pfVar5[3] = param_3;                      /* v1 = (x, y, z)     */
pfVar5[4] = param_4;
pfVar5[5] = param_5;
pfVar5[6] = (float)(int)param_6 + param_3;/* v2 = (x + W, y, z + H) */
pfVar5[7] = param_4;
pfVar5[8] = param_5 + (float)(int)param_7;
pfVar5[9] = (float)(int)param_6 + param_3;/* v3 = (x + W, y, z) */
pfVar5[10] = param_4;
pfVar5[0xb] = param_5;
```

該当命令（`0x575082`〜`0x57514f`、浮動小数の退避が挟まるため要点だけ）:

```text
575082: d9 44 24 54     fld   DWORD PTR [esp+0x54]      ; param_3 (x)
57508c: d9 44 24 58     fld   DWORD PTR [esp+0x58]      ; param_4 (y)
57509c: db 44 24 64     fild  DWORD PTR [esp+0x64]      ; (int)param_7 = H
5750a0: 89 07           mov   [edi],eax                 ; v0.x = x
5750a2: 89 57 04        mov   [edi+0x4],edx             ; v0.y = y
5750a8: dd 54 24 24     fst   QWORD PTR [esp+0x24]
5750b6: de c2           faddp st(2),st                    ; z + H 側
5750cc: 89 47 08        mov   [edi+0x8],eax             ; v0.z = z + H
...
57514f: 89 57 2c        mov   [edi+0x2c],edx            ; v3.z = z
```

UV（`0x5752xx` 以降、同逆コンパイル `277963-277991`）: 頂点 0（z+H）に `(0, 0)`、
頂点 1（z）に `(0, H/texH)`。**テクスチャの v=0（上端）が z+H 側**。

### H. グリフの z 範囲（基準点がベースラインである根拠）

`0x573f10`（テキストの 1 グリフ分の四角）:

```text
573f6a: d9 41 34        fld    DWORD PTR [ecx+0x34]      ; glyph+0x34
573f6e: d8 42 08        fadd   DWORD PTR [edx+0x8]       ; + vec.z
573f7a: d9 5c 24 14     fstp   DWORD PTR [esp+0x14]      ; v0.z = z + g34
573fb0: d9 41 34        fld    DWORD PTR [ecx+0x34]
573fb3: d8 42 08        fadd   DWORD PTR [edx+0x8]
573fb6: d8 61 28        fsub   DWORD PTR [ecx+0x28]      ; - glyph+0x28
573fc3: d9 5c 24 18     fstp   DWORD PTR [esp+0x18]      ; v1.z = z + g34 - g28
```

グリフの z 範囲 = `[z + g34 - g28, z + g34]`。
行高の式は `0x57791d-0x577930`: `f2i(g28 - g34 + FontData[0])`。
`FontData[0] = 28`（Kingthings, `v900` の実測）、行高 = 35（`0xB12E08`）→ `g28 - g34 = 7`。
**ascent 28 / descent 7 = 行高 35** が成立する。よって z は**ベースライン**、インクは z の上側。

### I. 符号の決め手（独立 3 点）

```text
1. 行送りは z を減算する（0x576c62 fisub）。2 行目は 1 行目より小さい z。
   本は上→下に読むので −z が画面下。→ +z が画面の上。
2. グリフは [z−7, z+28]（H 節）。ascender ≫ descender の非対称から z はベースライン。
   インクは z より上。→ +z が上。
3. UV: z+H の頂点に v=0（テクスチャ上端）。画像が正立なら z+H が上。→ +z が上。
```

画像四角は `z .. z+H`（+z 方向）なので、**上端 = z + H = ベースライン + H**。
画面座標（下向き y）では **上端 = ベースライン − H**。→ **高さを引く**。

画像行は高さを積まない（`line+0x18 = 0` は `0x577710` の ctor 初期化のみで、`0x5772a0` が
`line+0x18` を書くのは文字ランの分岐 `279595-279599` だけ）。したがって画像のベースラインは
「その画像行を描く時点の z」で、次の 2 通りになる。

```text
(a) 画像が直前の本文行に連結される（改行数 0、0x577b40 → 0x577840(n=0) → 0x5772a0）
    → その本文行のベースライン（z は既に 35 下げてある）
(b) 画像が自分の行を作る（<BR>/<P>/<DIV> の改行数 n）
    → z -= (n-1)*35 + 0。先頭なら z = ブロック原点 0 のまま
```

`ebx = z` は 0x576c70 で入り、0x576d11（画像の vec.z）と 0x576cea（テキストの pos.z）で使われ、
行の終わりに `0x576da8 fldz / 0x576daa xor ebx,ebx` で 0 に戻る（ebx が 0 定数でない証拠）。

---

## 陰性対照

### 紙（menu の `<image>`）は同じ経路ではない

```text
0x575000 の xref : 0x576d63 の 1 件のみ
0x576ab0 の xref : 0x578c80 の 1 件のみ（FUN_00578c10 内）
0x578c10 の xref : 0x5928a4 の 1 件のみ（TileText 0x592xxx）
0x577c10 の xref : 0x5789b9 の 1 件のみ（FUN_00578960 内）
```

- book のラングラフは `0x5928a4` → `0x578c10` → `0x578960` → `0x577c10` → `0x577b40` → `0x577840`
  → 描画 `0x576ab0` → 画像 `0x575000` の 1 本道。menu の `<image>`（紙 1152x856, design y52）は
  この道を通らない（`0x575000` の呼び出し元は 1 件だけ）。
- 画像テクスチャ名も `(BookIMG)`（`0x5752d2`）で book 専用の名前空間。
- よって「紙が下へ伸びる → IMG も下」という `58_img_dds.md` §5 の陰性対照は**成立しない**。
  紙の y52→908 は menu 要素の描画の話で、book IMG の y の証拠にならない。

### 内部陰性対照（同一座標系のテキストと画像）

- テキストの四角（`0x573f10`）と画像の四角（`0x575000`）は**同じ vec{x, 0, z}** を受け、
  同じ z に対して「−g28/+g34」と「+H」で張る。両者は同一の XZ 平面上の別レイヤーで、
  上下の向きは z の符号 1 つで共有される（F 節の `0x576c70` → `0x573f10` の `[esp+0x34]` と
  `0x575000` の `vec.z` が同じ ebx）。テキストが正立している以上、画像も同じ +z が上。

---

## 停止条件の宣言

`0x575000` は **menu の `<image>` と共通経路ではない**。かつ **減算がある**
（`0x576c62 fisub` で行カーソルの z を毎行引き、四角の上端は `z + H` = 画面上は `−H`）。
指示の停止条件「共通経路でない、かつ減算が見つかった」に該当するため、ここで止める。
1024 の行き先は「上」に変わる（`58_img_dds.md` §5 の「下」は撤回対象）。

---

## 未確認

- `.fnt` の実値は未取得。`/mnt/d/re/fnt/*.fnt` は **0 B**（コピー失敗）で、`Data/Fonts` は
  存在しない（フォントは BSA 内）。`Oblivion - Misc.bsa` の簡易パースではサイズ 0x3928 の
  レコードが見つからず（圧縮/レイアウトの切り分け未完）。`FontData[0]=28` / 行高 35 は
  `v900` の既測値に依存（逆コンパイルの式 `g28-g34+FontData[0]` は一致）。
- 要素ノードの配置（`0x578c10` の arg1 = 要素、`vtable+0x84`）。テキスト塊の原点が
  要素の上端か下端かは未読。**行内の相対位置（画像上端 = ベースライン − H）は変わらない**が、
  1 行だけの本で画像が画面のどこに落ちるかは要素の配置次第。
  特に (b) の先頭行（改行 0）では z = ブロック原点 0 なので、画像の**下端がブロック上端**に来る
  （画像は丸ごとブロックの外・上）。この形が原作の見え方として正しいかは画素で未確認。
- menu `<image>`（紙）の実装関数そのもの（`0x575000` を通らないことは確定、実体は未特定）。
- 実機画素（原作 PC の 1024 画像の本のスクショ）。本裁定はコード上の帰結のみ。

---

## 次

1. 人間裁定: port は `imageTop = lineBaseline - H`（ベースライン基準・上へ伸びる）で実装するか。
   `58_img_dds.md` §5 の記述を撤回するか。
2. 要素の配置（テキスト塊の原点が上端か下端か）を 1 点読む（`0x5928a4` の前後と
   `vtable+0x84` の実装）。1 行画像の本の見え方がこれで決まる。
3. 原作 PC のスクショ 1 枚（1024 の 4 冊のどれか）で画素確認。
