id: v887
title: v887 AN — inline `<font face=N>` の寸法・送り（read-only RE）
claim: v887 AN — inline `<font face=N>` の寸法・送り（read-only RE）
status: confirmed
kind: 確定
targets: 0x128, 0x573f10, 0x3928, 0x576a30, 0x9828c0, 0x577120, 0x850, 0x575ba6, 0x576C79, 0x576F30, 0x577840, 0xb3a6bc
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "逆アセンブル: capstone 5.0.7（WSL python3、PE→VA はセクション表から算出。image_base=0x00400000）"}
  - {target: -, status: hypothesis, text: "### F0 描画点は 0x576C79 で確定（依頼文の前提どおり）"}
  - {target: -, status: hypothesis, text: "576c81 e8aafdffff call 0x576a30 ; フォントマネージャ(singleton ds:0xb3a6bc)"}
  - {target: -, status: hypothesis, text: "576c86 837e1c00 cmp dword [esi+0x1c],0 ; リンク文字列の有無で 2 分岐"}
  - {target: -, status: hypothesis, text: "576cb8 8b540458 mov edx,[esp+eax+0x58] ; face 別グリフ数カウンタ"}
  - {target: -, status: hypothesis, text: "576cc3 8b44046c mov eax,[esp+eax+0x6c] ; face 別スプライト(0x574200 で作成済み)"}
  - {target: -, status: hypothesis, text: "576cd1 0fb64604 movzx eax,byte [esi+4] ; 文字コード"}
  - {target: -, status: hypothesis, text: "576cdf 8b4138 mov eax,[ecx+0x38] ; ★ FontData = font->+0x38"}
  - {target: -, status: hypothesis, text: "576ce2 8d94d028010000 lea edx,[eax+edx*8+0x128] ; ★ グリフ = FontData + 0x128 + char*56"}
  - {target: -, status: hypothesis, text: "576cee e81dd2ffff call 0x573f10 ; 1 文字を配置（引数 5 個・ret 0x14）"}
  - {target: -, status: hypothesis, text: "- 0x576a30 は `ds:0xb3a6bc` のマネージャを返し、中身は `0x576420` が作る 5 個の"}
  - {target: -, status: hypothesis, text: "フォント物体（`0x5757a0`、0x3C B）へのポインタ配列。v886 F9 の 1..5 対応と一致。"}
  - {target: -, status: hypothesis, text: "- `font->+0x38` の先は **FontData**（0x3928 B）で、`+0x128 + char*0x38` が"}
  - {target: -, status: hypothesis, text: "グリフエントリ（0x38 B）。ストライド 0x38 は `lea [eax*8] / sub eax / *8` の実バイトで確認。"}
  - {target: -, status: hypothesis, text: "`0x573F10`（1 文字配置。引数: 1=グリフ, 2=通し番号, 3=スプライト, 4=位置構造体, 5=ラン+8）"}
  - {target: -, status: hypothesis, text: "573f10 8b4c2404 mov ecx,[esp+4] ; ecx = グリフエントリ"}
  - {target: -, status: hypothesis, text: "573f14 d9412c fld dword [ecx+0x2c] ; ★ +0x2c"}
  - {target: -, status: hypothesis, text: "573f17 8b542410 mov edx,[esp+0x10] ; edx = 位置構造体"}
  - {target: -, status: hypothesis, text: "573f2b d91a fstp dword [edx] ; 位置.x += グリフ[+0x2c]"}
  - {target: -, status: hypothesis, text: "573f6a d94134 fld dword [ecx+0x34] ; ★ +0x34"}
  - {target: -, status: hypothesis, text: "573fb6 d86128 fsub dword [ecx+0x28] ; - グリフ[+0x28]（= 高さ）"}
  - {target: -, status: hypothesis, text: "; → 箱の上下 = base+0x34-0x28 .. base+0x34"}
  - {target: -, status: hypothesis, text: "573fce d94124 fld dword [ecx+0x24] ; ★ +0x24"}
  - {target: -, status: hypothesis, text: "573fd1 d802 fadd dword [edx] ; 位置.x + グリフ[+0x24] = 箱の右端"}
  - {target: -, status: hypothesis, text: "5741e1 d94124 fld dword [ecx+0x24]"}
  - {target: -, status: hypothesis, text: "5741e4 d8442414 fadd dword [esp+0x14] ; +（条件付きでグリフ[+0x30]）"}
  - {target: -, status: hypothesis, text: "5741ea d91a fstp dword [edx] ; 位置.x += グリフ[+0x24] + グリフ[+0x30]"}
  - {target: -, status: hypothesis, text: "5741ef c21400 ret 0x14"}
  - {target: -, status: hypothesis, text: "- **0x573F10 には mul/imul/fmul/fimul/div が 1 個も無い**（機械走査で 0 件、下の陰性対照 [N1]）。"}
  - {target: -, status: hypothesis, text: "- したがって 1 文字の送り = `グリフ[+0x2c]（入口） + グリフ[+0x24] + グリフ[+0x30]（出口）`、"}
  - {target: -, status: hypothesis, text: "箱の幅 = `グリフ[+0x24]`、箱の高さ = `グリフ[+0x28]`、ベースラインから箱上端 = `グリフ[+0x34]`。"}
  - {target: -, status: hypothesis, text: "574554 385f24 cmp byte [edi+0x24],bl"}
  - {target: -, status: hypothesis, text: "57455d 6828390000 push 0x3928 ; 14632 B"}
  - {target: -, status: hypothesis, text: "574562 e899d9e8ff call 0x401f00 ; malloc"}
  - {target: -, status: hypothesis, text: "574567 894638 mov [esi+0x38],eax ; font->+0x38 = その領域"}
  - {target: -, status: hypothesis, text: "57456c 8b501c mov edx,[eax+0x1c]"}
  - {target: -, status: hypothesis, text: "574577 8b4638 mov eax,[esi+0x38]"}
  - {target: -, status: hypothesis, text: "57457d e85e83ebff call 0x42c8e0 ; ★ size バイトをその領域へ read"}
  - {target: -, status: hypothesis, text: "- その後に `0x574591/0x5745AA` 以降で FontData を**読むだけ**（全グリフの範囲計算）。"}
  - {target: -, status: hypothesis, text: "- つまり FontData の float（+0x00 行高、グリフ +0x24/+0x28/+0x2c/+0x30/+0x34）は"}
  - {target: -, status: hypothesis, text: "book 本文のタグ解析 `0x577C10` は 1 文字ごとに `0x577120`（文字セット＋寸法再計算）を呼ぶ"}
  - {target: -, status: hypothesis, text: "（v886 F6: `577ef9 lea ecx,[style]` → `577f00 call 0x577120`）。その本体:"}
  - {target: -, status: hypothesis, text: "57713b e8f0f8ffff call 0x576a30"}
  - {target: -, status: hypothesis, text: "577145 0fb64604 movzx eax,byte [esi+4] ; char"}
  - {target: -, status: hypothesis, text: "577149 8b5238 mov edx,[edx+0x38] ; ★ FontData"}
  - {target: -, status: hypothesis, text: "577155 8d8cca28010000 lea ecx,[edx+ecx*8+0x128] ; ★ グリフ = FontData+0x128+char*56"}
  - {target: -, status: hypothesis, text: "57715c d85924 fcomp dword [ecx+0x24]"}
  - {target: -, status: hypothesis, text: "577166 d94130 fld dword [ecx+0x30]"}
  - {target: -, status: hypothesis, text: "577169 d8412c fadd dword [ecx+0x2c]"}
  - {target: -, status: hypothesis, text: "577170 d84124 fadd dword [ecx+0x24] ; ★ 送り = 0x30+0x2c+0x24（0x24==0 のときは 0x24 のみ）"}
  - {target: -, status: hypothesis, text: "577173 e848b74000 call 0x9828c0 ; float→int"}
  - {target: -, status: hypothesis, text: "57717a 894624 mov [esi+0x24],eax ; style/run+0x24 = 送り幅(int)"}
  - {target: -, status: hypothesis, text: "577185 8b4838 mov ecx,[eax+0x38] ; FontData"}
  - {target: -, status: hypothesis, text: "577188 d901 fld dword [ecx] ; ★ FontData+0x00"}
  - {target: -, status: hypothesis, text: "57718a e831b74000 call 0x9828c0"}
  - {target: -, status: hypothesis, text: "577191 894628 mov [esi+0x28],eax ; style/run+0x28 = 行高(int) ← face ごと"}
  - {target: -, status: hypothesis, text: "57719c d94230 fld dword [edx+0x30]"}
  - {target: -, status: hypothesis, text: "5771a1 e81ab74000 call 0x9828c0"}
  - {target: -, status: hypothesis, text: "5771a6 89462c mov [esi+0x2c],eax ; style/run+0x2c = -(font+0x30)"}
  - {target: -, status: hypothesis, text: "- 計測の送りは **描画と同じ `グリフ[+0x24] + グリフ[+0x2c] + グリフ[+0x30]`**（F1 と一致。"}
  - {target: -, status: hypothesis, text: "0x577116→0x577170 の順序が違うだけ）。"}
  - {target: -, status: hypothesis, text: "- 行高は `f2i(FontData+0x00)` で、**run の face の FontData から取る**（run+0x28 に保持。"}
  - {target: -, status: hypothesis, text: "- 生成時（`0x576F30`）も同じ: `576ff0 mov eax,[ecx+0x38]` → `577029 fld dword [edx]` →"}
  - {target: -, status: hypothesis, text: "`577030 mov [esi+0x28],eax`（＝同一の規則）。"}
  - {target: -, status: hypothesis, text: "book レイアウト側（`0x577840`、run を語/行へ積む関数）:"}
  - {target: -, status: hypothesis, text: "5778ef e83cf1ffff call 0x576a30"}
  - {target: -, status: hypothesis, text: "5778f7 0fb64604 movzx eax,byte [esi+4] ; char"}
  - {target: -, status: hypothesis, text: "5778fb 8b5538 mov edx,[ebp+0x38] ; FontData"}
  - {target: -, status: hypothesis, text: "577909 8dacca28010000 lea ebp,[edx+ecx*8+0x128] ; ★ グリフ = FontData+0x128+char*56"}
  - {target: -, status: hypothesis, text: "577914 e817f1ffff call 0x576a30"}
  - {target: -, status: hypothesis, text: "57791d d94528 fld dword [ebp+0x28] ; ★ グリフ高"}
  - {target: -, status: hypothesis, text: "577923 d86534 fsub dword [ebp+0x34] ; - グリフ上端オフセット"}
  - {target: -, status: hypothesis, text: "577926 8b5038 mov edx,[eax+0x38] ; FontData"}
  - {target: -, status: hypothesis, text: "577929 d802 fadd dword [edx] ; + FontData+0x00（行高）"}
  - {target: -, status: hypothesis, text: "57792b e890af4000 call 0x9828c0 ; float→int"}
  - {target: -, status: hypothesis, text: "577930 894720 mov [edi+0x20],eax ; 行/語の高さ = この face の実寸"}
  - {target: -, status: hypothesis, text: "57786c 83f801 cmp eax,1 ; eax = 保留改行数（F+0x18）"}
  - {target: -, status: hypothesis, text: "57786f 7e0b jle 0x57787c"}
  - {target: -, status: hypothesis, text: "577871 8b5f20 mov ebx,[edi+0x20] ; 行の高さ"}
  - {target: -, status: hypothesis, text: "57793b 8b4318 mov eax,[ebx+0x18]"}
  - {target: -, status: hypothesis, text: "57793e 034714 add eax,[edi+0x14]"}
  - {target: -, status: hypothesis, text: "577943 034320 add eax,[ebx+0x20]"}
  - {target: -, status: hypothesis, text: "577946 3b471c cmp eax,[edi+0x1c] ; 折返し幅"}
  - {target: -, status: hypothesis, text: "577949 7e51 jle 0x57799c ; 超えたときだけ折る（排他）"}
  - {target: -, status: hypothesis, text: "単一フォント描画系（メニュー用の `0x575B40`、全文字が同一 face）の行送り:"}
  - {target: -, status: hypothesis, text: "575b94 83790803 cmp dword [ecx+8],3 ; font 番号 == 3 ?"}
  - {target: -, status: hypothesis, text: "575b9c 7508 jne 0x575ba6"}
  - {target: -, status: hypothesis, text: "575b9e c744244006000000 mov dword [esp+0x40],6 ; ★ +6（face 3 のみ）"}
  - {target: -, status: hypothesis, text: "575ba6 8b4138 mov eax,[ecx+0x38]"}
  - {target: -, status: hypothesis, text: "575ba9 d98050080000 fld dword [eax+0x850] ; FontData+0x850（= entry(space)+0x28）"}
  - {target: -, status: hypothesis, text: "575bbf e8fccc4000 call 0x9828c0"}
  - {target: -, status: hypothesis, text: "5768c4 d9442438 fld dword [esp+0x38] ; y"}
  - {target: -, status: hypothesis, text: "5768c8 8b5738 mov edx,[edi+0x38] ; FontData"}
  - {target: -, status: hypothesis, text: "5768cb db44247c fild dword [esp+0x7c] ; 6 または 0"}
  - {target: -, status: hypothesis, text: "5768cf d802 fadd dword [edx] ; + FontData+0x00"}
  - {target: -, status: hypothesis, text: "5768d3 d95c2438 fstp dword [esp+0x38]"}
  - {target: -, status: hypothesis, text: "- 行送りの決め手は **face ごとの `f2i(FontData+0x00)`**（と、メニュー系のみ face 3 の +6）。"}
  - {target: -, status: hypothesis, text: "- 参考: 計測結果の高さは `0x578960` で `esi+0x1c` に最大値として畳まれる（`578bc0..578bce`）。"}
  - {target: -, status: hypothesis, text: "全 5 本とも 14632 B = 0x3928（v882 と一致。F2 の malloc サイズと同じ = 構造体 = ファイル）"}
  - {target: -, status: hypothesis, text: "グリフ = 0x128 + char*56 の float（0x24/0x28/0x2c/0x30/0x34）"}
  - {target: -, status: hypothesis, text: "送り(描画・計測共通) = +0x24 + +0x2c + +0x30"}
  - {target: -, status: hypothesis, text: "空白(0x20) は別枝（`5772e0 80 7f 04 20 cmp byte [edi+4],0x20 / 5772e4 je 0x5774ff`）"}
  - {target: -, status: hypothesis, text: "語/行の高さ = f2i(グリフ[+0x28] - グリフ[+0x34] + FontData+0x00)"}
  - {target: -, status: hypothesis, text: "- **FontData+0x00 は 28.0 で、32 ではない。** したがって「本の行送り 32」は"}
  - {target: -, status: hypothesis, text: "1 描画点 0x576c79、face→FontData を per-run で引く PASS F0（576c79/576c8a/576cdf/576ce2）"}
  - {target: -, status: hypothesis, text: "3 送り = グリフ +0x24/+0x2c/+0x30 PASS F1（573f14/573f1b/5741e1-5741ea）+ F3（577170）"}
  - {target: -, status: hypothesis, text: "5 行高の素が face ごと（FontData+0x00 とグリフ実寸） PASS F3（577188-577191）+ F4 + F5"}
  - {target: -, status: hypothesis, text: "`mov eax,[ecx+0x38]`（FontData）→ `FontData+0x128+char*56`。基準フォント（fonts[0]）を"}
  - {target: -, status: hypothesis, text: "- **2**: グリフの箱・送りはすべて `fld dword` + `fadd`/`fsub`。`0x573F10` 全体で乗除算 0 件。"}
  - {target: -, status: hypothesis, text: "FontData は .fnt をそのまま read した領域（`57455d` push 0x3928 → `57457d` read）。"}
  - {target: -, status: hypothesis, text: "- **3**: 送り = `+0x2c`（入口で 1 回） + `+0x24` + `+0x30`（出口で 1 回）。"}
  - {target: -, status: hypothesis, text: "計測側 `0x577120` は `+0x30 + 0x2c` に `+0x24` を足して `f2i`（同じ和）。"}
  - {target: -, status: hypothesis, text: "- **4**: `0x577120` は `manager->fonts[style+0]` を引き、`+0x38` からグリフを選ぶ。"}
  - {target: -, status: hypothesis, text: "`0x576F30`・`0x577840` も同型（`577029`・`577909`）。"}
  - {target: -, status: hypothesis, text: "- **5**: 行の高さ = `f2i(グリフ[+0x28] - グリフ[+0x34] + FontData+0x00)`。run の face ごと。"}
  - {target: -, status: hypothesis, text: "段落は `高さ × (改行数-1)`（`577879 imul`）。メニュー系は `FontData+0x850` と face3 の +6。"}
  - {target: -, status: hypothesis, text: "グリフ = manager->fonts[face]->+0x38 (FontData) + 0x128 + char*0x38"}
  - {target: -, status: hypothesis, text: "送り(px) = グリフ[+0x2c] + グリフ[+0x24] + グリフ[+0x30] ← float のまま（正規化しない）"}
  - {target: -, status: hypothesis, text: "箱 = 幅 グリフ[+0x24], 高 グリフ[+0x28],"}
  - {target: -, status: hypothesis, text: "縦は baseline+グリフ[+0x34]-グリフ[+0x28] .. baseline+グリフ[+0x34]"}
  - {target: -, status: hypothesis, text: "行高(px) = f2i(グリフ[+0x28] - グリフ[+0x34] + FontData+0x00) ← その run の face"}
  - {target: -, status: hypothesis, text: "32 = 本経路の値ではない（FontData+0x00 は Kingthings で 28.0。F5）"}
  - {target: -, status: hypothesis, text: "0x576cd6 8d14c500000000 lea edx,[eax*8] ; グリフ添字 → *56 の途中（番地計算）"}
  - {target: -, status: hypothesis, text: "0x57714c 8d0cc500000000 lea ecx,[eax*8] ; 同上（計測側）"}
  - {target: -, status: hypothesis, text: "0x576fe7 8d14c500000000 lea edx,[eax*8] ; 同上（run 生成側）"}
  - {target: -, status: hypothesis, text: "0x573f7e 03f6 / 03f6 add esi,esi ×2 ; 通し番号*4（頂点番号）"}
  - {target: -, status: hypothesis, text: "0x573f83 8d3c76 lea edi,[esi+esi*2] ; *3"}
  - {target: -, status: hypothesis, text: "0x573f86 03ff / 03ff add edi,edi ×2 ; 合計 *12 = 1 クアッド 48B（番地計算）"}
  - {target: -, status: hypothesis, text: "0x57423c f7e2 mul edx (edx=0xc) ; 頂点配列のバイト数（alloc）"}
  - {target: -, status: hypothesis, text: "0x57425c f7e2 mul edx (0xc) ; 同"}
  - {target: -, status: hypothesis, text: "0x574276 f7e2 mul edx (8) ; UV 配列のバイト数（alloc）"}
  - {target: -, status: hypothesis, text: "0x574296 f7e2 mul edx (0x10) ; 色配列のバイト数（alloc）"}
  - {target: -, status: hypothesis, text: "0x57443f f7e2 mul edx ; 同（別配列）"}
  - {target: -, status: hypothesis, text: "0x577879 0fafd9 imul ebx,ecx ; 行高 × (改行数-1)（縦の積み上げ）"}
  - {target: -, status: hypothesis, text: "0x573F10 内の fld/fadd/fsub は座標と UV だけで、色 alpha の乗算も無い"}
  - {target: -, status: hypothesis, text: "（色は 0x5741XX の `fld dword [ecx+4]` 系で UV として、`0xb3a6c0..c8` から色として"}
  - {target: -, status: hypothesis, text: "per-run face 経路: 576c79 mov edi,[esi] → 576c8a [eax+edi*4] → 576cdf [ecx+0x38]"}
  - {target: -, status: hypothesis, text: "577139 mov edi,[esi] → 577142 [eax+edi*4] → 577149 [edx+0x38]"}
  - {target: -, status: hypothesis, text: "5778ed mov ebp,[esi] → 5778f4 [eax+ebp*4] → 5778fb [ebp+0x38]"}
  - {target: -, status: hypothesis, text: "固定フォント経路（対照）: 0x575BA6 `mov eax,[ecx+0x38]` の ecx は呼び出し元が渡す"}
  - {target: -, status: hypothesis, text: "0x576ab0..0x576f20 と 0x577a00..0x578c10 の全命令から `0x20` を機械抽出した。"}
  - {target: -, status: hypothesis, text: "寸法としての 0x20 は 0 件で、出てくるのは次の 3 種だけ:"}
  - {target: -, status: hypothesis, text: "577d4a 6a20 / 578a42 6a20 push 0x20 ; 文字 ' '（初期文字・空行の素）"}
  - {target: -, status: hypothesis, text: "578b18 3c20 cmp al,0x20 ; 空白判定"}
  - {target: -, status: hypothesis, text: "577a7c c7462023000000 mov [esi+0x20],0x23 ; '#'（0x20 はオフセット）"}
  - {target: -, status: hypothesis, text: "よって「32 = 行送り」は本経路では成立しない（検出器は即値 0x20 を拾える形で空振りしている）。"}
  - {target: -, status: hypothesis, text: "- **.fnt のファイルサイズと offset 0**は実データで確定（F5: 5 本すべて 14632 B = 0x3928、"}
  - {target: -, status: hypothesis, text: "- **book 本文の描画側の縦位置**: `FUN_00576AB0` が `0x573F10` に渡す位置構造体は"}
  - {target: -, status: hypothesis, text: "`F-0x60`(x) / `F-0x5C`(=0 を格納) / `F-0x58` の 3 要素だが、**`F-0x58` を書く命令が"}
  - {target: -, status: hypothesis, text: "0x573F10 は 3 番目を頂点 z（= 縦）に使うので、縦位置はどこか別の経路で入るはずだが"}
  - {target: -, status: hypothesis, text: "- ランの `+0x30`（`0x577710` が受ける値の格納先）と、その後 `0x573F10` の"}
  - {target: -, status: hypothesis, text: "送り = `+0x24 + +0x2c + +0x30`、行高 = `f2i(グリフ[+0x28] - グリフ[+0x34] + FontData[0])`、"}
  - {target: -, status: hypothesis, text: "- 残る確認は 2 点: (a) `FUN_00576AB0` の `F-0x58`（縦）の供給元と、1 回で 1 行だけ描く"}
  - {target: -, status: hypothesis, text: "構造の呼び出し側（BookMenu 0x5928A4 周辺）での行カーソル 32 の消費箇所、"}
値表: claims.tsv#45240-45393, targets.tsv

# v887 AN — inline `<font face=N>` の寸法・送り（read-only RE）

```text
対象(exe) : /home/hirokikogarumai/zword/samples/Oblivion.exe
            md5 cdd2f0c5eff198d4f26b7b5b54ce4930（v886 と同じ。docs/Oblivion_decompiled.c 冒頭の md5 と一致）
逆アセンブル: capstone 5.0.7（WSL python3、PE→VA はセクション表から算出。image_base=0x00400000）
探索補助   : docs/Oblivion_decompiled.c は関数の当たり付けにのみ使用。主張は実命令で示す
作業日     : 2026-12-13
書いた物   : このファイル 1 個のみ（app/ rust/ tools/ 台帳 STATE.md は未変更）
```

## 事実

### F0 描画点は 0x576C79 で確定（依頼文の前提どおり）

```text
576c76 8b7508            mov  esi,[ebp+8]          ; esi = ラン
576c79 8b3e              mov  edi,[esi]            ; edi = ラン+0 = face 添字(0..5)
576c7b 8d4508            lea  eax,[ebp+8]
576c7e 8b6d00            mov  ebp,[ebp]
576c81 e8aafdffff        call 0x576a30             ; フォントマネージャ(singleton ds:0xb3a6bc)
576c86 837e1c00          cmp  dword [esi+0x1c],0   ; リンク文字列の有無で 2 分岐
576c8a 8b0cb8            mov  ecx,[eax+edi*4]      ; ★ font = manager->fonts[face]
576c97 ...               （リンク無し = 通常のグリフ配置）
576ca6 8b06              mov  eax,[esi]            ; face
576cac 03c0              add  eax,eax
576cae 03c0              add  eax,eax              ; face*4
576cb8 8b540458          mov  edx,[esp+eax+0x58]   ; face 別グリフ数カウンタ
576cc3 8b44046c          mov  eax,[esp+eax+0x6c]   ; face 別スプライト(0x574200 で作成済み)
576cd1 0fb64604          movzx eax,byte [esi+4]    ; 文字コード
576cd6 8d14c500000000    lea  edx,[eax*8]
576cdd 2bd0              sub  edx,eax              ; 7*char
576cdf 8b4138            mov  eax,[ecx+0x38]       ; ★ FontData = font->+0x38
576ce2 8d94d028010000    lea  edx,[eax+edx*8+0x128] ; ★ グリフ = FontData + 0x128 + char*56
576cee e81dd2ffff        call 0x573f10             ; 1 文字を配置（引数 5 個・ret 0x14）
```

- 0x576a30 は `ds:0xb3a6bc` のマネージャを返し、中身は `0x576420` が作る 5 個の
  フォント物体（`0x5757a0`、0x3C B）へのポインタ配列。v886 F9 の 1..5 対応と一致。
- `font->+0x38` の先は **FontData**（0x3928 B）で、`+0x128 + char*0x38` が
  グリフエントリ（0x38 B）。ストライド 0x38 は `lea [eax*8] / sub eax / *8` の実バイトで確認。

### F1 グリフの箱と送りは FontData の float をそのまま加算する（スケール無し）

`0x573F10`（1 文字配置。引数: 1=グリフ, 2=通し番号, 3=スプライト, 4=位置構造体, 5=ラン+8）

```text
573f10 8b4c2404          mov  ecx,[esp+4]          ; ecx = グリフエントリ
573f14 d9412c            fld  dword [ecx+0x2c]     ; ★ +0x2c
573f17 8b542410          mov  edx,[esp+0x10]       ; edx = 位置構造体
573f1b d802              fadd dword [edx]
573f2b d91a              fstp dword [edx]          ; 位置.x += グリフ[+0x2c]

573f6a d94134            fld  dword [ecx+0x34]     ; ★ +0x34
573f6e d84208            fadd dword [edx+8]        ; + 位置[+8]（= ベースライン）
573fb6 d86128            fsub dword [ecx+0x28]     ; - グリフ[+0x28]（= 高さ）
                                                      ; → 箱の上下 = base+0x34-0x28 .. base+0x34
573fce d94124            fld  dword [ecx+0x24]     ; ★ +0x24
573fd1 d802              fadd dword [edx]          ; 位置.x + グリフ[+0x24] = 箱の右端

5741e1 d94124            fld  dword [ecx+0x24]
5741e4 d8442414          fadd dword [esp+0x14]     ; +（条件付きでグリフ[+0x30]）
5741e8 d802              fadd dword [edx]
5741ea d91a              fstp dword [edx]          ; 位置.x += グリフ[+0x24] + グリフ[+0x30]
5741ef c21400            ret  0x14
```

- **0x573F10 には mul/imul/fmul/fimul/div が 1 個も無い**（機械走査で 0 件、下の陰性対照 [N1]）。
- したがって 1 文字の送り = `グリフ[+0x2c]（入口） + グリフ[+0x24] + グリフ[+0x30]（出口）`、
  箱の幅 = `グリフ[+0x24]`、箱の高さ = `グリフ[+0x28]`、ベースラインから箱上端 = `グリフ[+0x34]`。
- 数値はすべて `fld dword` で読んだ float を足しているだけで、**基準フォントや 28 で割る処理は無い**。

### F2 FontData は .fnt ファイルを丸ごと読んだ領域（正規化の工程が存在しない）

```text
574554 385f24            cmp  byte [edi+0x24],bl
57455d 6828390000        push 0x3928               ; 14632 B
574562 e899d9e8ff        call 0x401f00             ; malloc
574567 894638            mov  [esi+0x38],eax       ; font->+0x38 = その領域
57456a 8b07              mov  eax,[edi]
57456c 8b501c            mov  edx,[eax+0x1c]
574574 ffd2              call edx                  ; ファイルサイズ取得
574576 50                push eax
574577 8b4638            mov  eax,[esi+0x38]
57457a 50                push eax
57457d e85e83ebff        call 0x42c8e0             ; ★ size バイトをその領域へ read
574582..57458a           （vtable[0] で close）
```

- その後に `0x574591/0x5745AA` 以降で FontData を**読むだけ**（全グリフの範囲計算）。
  バイト列を書き換える計算（fdiv/スケール）は無い。
- つまり FontData の float（+0x00 行高、グリフ +0x24/+0x28/+0x2c/+0x30/+0x34）は
  **.fnt ファイル内の生値**がそのまま使われる。

### F3 計測側も per-run の face で FontData を引き、同じ和を送りにする

book 本文のタグ解析 `0x577C10` は 1 文字ごとに `0x577120`（文字セット＋寸法再計算）を呼ぶ
（v886 F6: `577ef9 lea ecx,[style]` → `577f00 call 0x577120`）。その本体:

```text
577139 8b3e              mov  edi,[esi]            ; face
57713b e8f0f8ffff        call 0x576a30
577142 8b14b8            mov  edx,[eax+edi*4]      ; ★ font = manager->fonts[face]
577145 0fb64604          movzx eax,byte [esi+4]    ; char
577149 8b5238            mov  edx,[edx+0x38]       ; ★ FontData
57714c 8d0cc500000000    lea  ecx,[eax*8]
577153 2bc8              sub  ecx,eax
577155 8d8cca28010000    lea  ecx,[edx+ecx*8+0x128] ; ★ グリフ = FontData+0x128+char*56
57715c d85924            fcomp dword [ecx+0x24]
577166 d94130            fld  dword [ecx+0x30]
577169 d8412c            fadd dword [ecx+0x2c]
57716e d9ee              fldz
577170 d84124            fadd dword [ecx+0x24]     ; ★ 送り = 0x30+0x2c+0x24（0x24==0 のときは 0x24 のみ）
577173 e848b74000        call 0x9828c0             ; float→int
57717a 894624            mov  [esi+0x24],eax       ; style/run+0x24 = 送り幅(int)
577185 8b4838            mov  ecx,[eax+0x38]       ; FontData
577188 d901              fld  dword [ecx]          ; ★ FontData+0x00
57718a e831b74000        call 0x9828c0
577191 894628            mov  [esi+0x28],eax       ; style/run+0x28 = 行高(int) ← face ごと
577199 8b14b8            mov  edx,[eax+edi*4]      ; font
57719c d94230            fld  dword [edx+0x30]
57719f d9e0              fchs
5771a1 e81ab74000        call 0x9828c0
5771a6 89462c            mov  [esi+0x2c],eax       ; style/run+0x2c = -(font+0x30)
```

- 計測の送りは **描画と同じ `グリフ[+0x24] + グリフ[+0x2c] + グリフ[+0x30]`**（F1 と一致。
  0x577116→0x577170 の順序が違うだけ）。
- 行高は `f2i(FontData+0x00)` で、**run の face の FontData から取る**（run+0x28 に保持。
  実際の語/行の高さは F4 の式で別に積む）。
- 生成時（`0x576F30`）も同じ: `576ff0 mov eax,[ecx+0x38]` → `577029 fld dword [edx]` →
  `577030 mov [esi+0x28],eax`（＝同一の規則）。

### F4 行送りの消費者（縦）

book レイアウト側（`0x577840`、run を語/行へ積む関数）:

```text
5778ed 8b2e              mov  ebp,[esi]            ; face
5778ef e83cf1ffff        call 0x576a30
5778f4 8b2ca8            mov  ebp,[eax+ebp*4]      ; font = manager->fonts[face]
5778f7 0fb64604          movzx eax,byte [esi+4]    ; char
5778fb 8b5538            mov  edx,[ebp+0x38]       ; FontData
5778fe 8d0cc500000000    lea  ecx,[eax*8]
577905 2bc8              sub  ecx,eax
577907 8b06              mov  eax,[esi]
577909 8dacca28010000    lea  ebp,[edx+ecx*8+0x128] ; ★ グリフ = FontData+0x128+char*56
577914 e817f1ffff        call 0x576a30
57791d d94528            fld  dword [ebp+0x28]     ; ★ グリフ高
577920 8b0488            mov  eax,[eax+ecx*4]      ; font
577923 d86534            fsub dword [ebp+0x34]     ; - グリフ上端オフセット
577926 8b5038            mov  edx,[eax+0x38]       ; FontData
577929 d802              fadd dword [edx]          ; + FontData+0x00（行高）
57792b e890af4000        call 0x9828c0             ; float→int
577930 894720            mov  [edi+0x20],eax       ; 行/語の高さ = この face の実寸
```

段落の空行数の反映:

```text
57786c 83f801            cmp  eax,1                ; eax = 保留改行数（F+0x18）
57786f 7e0b              jle  0x57787c
577871 8b5f20            mov  ebx,[edi+0x20]       ; 行の高さ
577874 8d48ff            lea  ecx,[eax-1]
577877 2bc1              sub  eax,ecx
577879 0fafd9            imul ebx,ecx              ; ★ 高さ × (改行数-1)
```

折返し判定（幅だけ。高さのクランプは無い）:

```text
57793b 8b4318            mov  eax,[ebx+0x18]
57793e 034714            add  eax,[edi+0x14]
577943 034320            add  eax,[ebx+0x20]
577946 3b471c            cmp  eax,[edi+0x1c]       ; 折返し幅
577949 7e51              jle  0x57799c             ; 超えたときだけ折る（排他）
```

単一フォント描画系（メニュー用の `0x575B40`、全文字が同一 face）の行送り:

```text
575b94 83790803          cmp  dword [ecx+8],3      ; font 番号 == 3 ?
575b9c 7508              jne  0x575ba6
575b9e c744244006000000  mov  dword [esp+0x40],6   ; ★ +6（face 3 のみ）
575ba6 8b4138            mov  eax,[ecx+0x38]
575ba9 d98050080000      fld  dword [eax+0x850]    ; FontData+0x850（= entry(space)+0x28）
575bbf e8fccc4000        call 0x9828c0
5768c4 d9442438          fld  dword [esp+0x38]     ; y
5768c8 8b5738            mov  edx,[edi+0x38]       ; FontData
5768cb db44247c          fild dword [esp+0x7c]     ; 6 または 0
5768cf d802              fadd dword [edx]          ; + FontData+0x00
5768d1 dee9              fsubp st(1)               ; ★ y -= (offset + 行高)
5768d3 d95c2438          fstp dword [esp+0x38]
```

- 行送りの決め手は **face ごとの `f2i(FontData+0x00)`**（と、メニュー系のみ face 3 の +6）。
  32 という固定値・基準フォント 28 への正規化・上限クリップは、この経路のどこにも無い。
- 参考: 計測結果の高さは `0x578960` で `esi+0x1c` に最大値として畳まれる（`578bc0..578bce`）。

### F5 実データ（`app/src/main/assets/fonts/*.fnt`）で数値を突き合わせる

read-only で 5 本を読み、F1〜F4 の式に当てはめた（ファイルは変更していない）。

```text
全 5 本とも 14632 B = 0x3928（v882 と一致。F2 の malloc サイズと同じ = 構造体 = ファイル）
offset 0 の float:
  kingthings_regular 28.0 / kingthings_shadowed 35.0 / tahoma_bold_small 22.0
  daedric_font       55.0 / handwritten        57.0

グリフ = 0x128 + char*56 の float（0x24/0x28/0x2c/0x30/0x34）
  kingthings_regular 'A'(41): 27.0 / 27.0 / 0.0 / -1.0 / 21.0
  kingthings_regular 'a'(61): 22.0 / 18.0 / 0.0 / -1.0 / 13.0
  kingthings_regular ' '(20): 0.0 / 0.0 / 0.0 / 11.0 / 0.0
  daedric_font       'A'(41): 25.0 / 50.0 / 0.0 /  0.0 / 44.0
```

F1〜F4 の式をこの値に当てると:

```text
送り(描画・計測共通) = +0x24 + +0x2c + +0x30
  Kingthings 'A' = 27 + 0 + (-1) = 26 px
  Kingthings 'a' = 22 + 0 + (-1) = 21 px
  空白(0x20) は別枝（`5772e0 80 7f 04 20 cmp byte [edi+4],0x20 / 5772e4 je 0x5774ff`）

語/行の高さ = f2i(グリフ[+0x28] - グリフ[+0x34] + FontData+0x00)
  Kingthings 'A' = 27 - 21 + 28 = 34
  Kingthings 'a' = 18 - 13 + 28 = 33
  Daedric 'A'    = 50 - 44 + 55 = 61
```

- **FontData+0x00 は 28.0 で、32 ではない。** したがって「本の行送り 32」は
  基準 face の FontData[0] では説明できない（F3/F4 の式でも 33〜34、Daedric で 61 になる）。
- どの値も「28 で割る」「22 で割る」等の正規化を受けておらず、.fnt の生 px が
  そのまま仮想 px として式に入る（F2 の read だけ、F1 の加算だけ、と整合）。
- 55/57 の face は、送り 25/26 級・高さ 50/57 級の値を **そのまま**持ち込む
  （Daedric 'A' の高さ 61 > 32）。

## 判定

```text
条件                                                  結果        根拠
----------------------------------------------------  ----------  --------------------------------------
1 描画点 0x576c79、face→FontData を per-run で引く     PASS        F0（576c79/576c8a/576cdf/576ce2）
2 グリフ寸法が raw .fnt 値のまま（スケール無し）        PASS        F1（加算のみ・乗除算 0 件）+ F2（read のみ）
3 送り = グリフ +0x24/+0x2c/+0x30                       PASS        F1（573f14/573f1b/5741e1-5741ea）+ F3（577170）
4 計測も per-run の face の .fnt を引く                PASS        F3（577142/577149/577155）
5 行高の素が face ごと（FontData+0x00 とグリフ実寸）   PASS        F3（577188-577191）+ F4 + F5
6 32 へのスケール／クリップが存在する                  FAIL（無い） F1・F4 に該当命令 0 件
7 「本の行送り 32」の消費者                            未確認      F4/F5 の式は 28・33・34・61 を出す
```

- **1**: 描画は `mov edi,[esi]`（ラン+0 = face）→ `mov ecx,[eax+edi*4]`（manager->fonts[face]）→
  `mov eax,[ecx+0x38]`（FontData）→ `FontData+0x128+char*56`。基準フォント（fonts[0]）を
  差し込む命令は無い。face 別スプライトも同じ添字（`576cb8`/`576cc3` の `face*4`）。
- **2**: グリフの箱・送りはすべて `fld dword` + `fadd`/`fsub`。`0x573F10` 全体で乗除算 0 件。
  FontData は .fnt をそのまま read した領域（`57455d` push 0x3928 → `57457d` read）。
- **3**: 送り = `+0x2c`（入口で 1 回） + `+0x24` + `+0x30`（出口で 1 回）。
  計測側 `0x577120` は `+0x30 + 0x2c` に `+0x24` を足して `f2i`（同じ和）。
- **4**: `0x577120` は `manager->fonts[style+0]` を引き、`+0x38` からグリフを選ぶ。
  `0x576F30`・`0x577840` も同型（`577029`・`577909`）。
- **5**: 行の高さ = `f2i(グリフ[+0x28] - グリフ[+0x34] + FontData+0x00)`。run の face ごと。
  段落は `高さ × (改行数-1)`（`577879 imul`）。メニュー系は `FontData+0x850` と face3 の +6。
  実データでは Kingthings 'a' = 33、'A' = 34、Daedric 'A' = 61（F5）。
- **6**: 32 は「本の行送り」としてコード上の定数では出てこない（[N3]）。仮に user7=32 が
  本ページの trait だとしても、本レーンで追った本文レイアウト／描画経路はそれを使わず
  face の実寸で積む（F4・F5）。55/57 px の face を 32 の行に押し込む scale も clip も無い。
- **7**: 32 は、本文レイアウトの式とも基準 face の FontData[0]（= 28.0、F5）とも一致しない。
  したがって 32 は呼び出し側（BookMenu の tile 寸法／行カーソル）が持つ値である可能性が高いが、
  その消費命令は本レーンでは特定できていない（未確認）。

### 4 の答え（stage 2 の規則）

```text
run ごと:
  face      = 最後に一致した <font face=N> の添字 (N-1)。</font> で 0。入れ子なし（v886）
  グリフ    = manager->fonts[face]->+0x38 (FontData) + 0x128 + char*0x38
  送り(px)  = グリフ[+0x2c] + グリフ[+0x24] + グリフ[+0x30]         ← float のまま（正規化しない）
  箱        = 幅 グリフ[+0x24], 高 グリフ[+0x28],
              縦は baseline+グリフ[+0x34]-グリフ[+0x28] .. baseline+グリフ[+0x34]
  行高(px)  = f2i(グリフ[+0x28] - グリフ[+0x34] + FontData+0x00)     ← その run の face
  段落改行  = 行高 × (改行数-1)（<p>/<hr> の 2 は 1 行ぶん空ける）
  32        = 本経路の値ではない（FontData+0x00 は Kingthings で 28.0。F5）
```

- 移植側は「基準フォント 28 で正規化して 32 行に収める」ことをしない。
  face が変わったら **送りも行高もその face の値に切り替える**（1 行の中で混在してよい）。
  実数（F5）: Kingthings 'a' 送り 21 / 高さ 33、Daedric 'A' 送り 25 / 高さ 61。
- 32 の行送りが呼び出し側から来るなら、55/57 の face はその行に**はみ出して重なる**
  （scale も clip も無い）。移植で 32 を維持するなら重なりを許容するのが原作準拠。
- スプライト（文字バッチ）は face 単位で分ける（原作は 5 個を事前生成し、face 添字で選ぶ）。

## 陰性対照

```text
[N1] 描画点周辺の「掛け算」を全数列挙し、どれがフォント倍率かを切り分ける
  0x576cd6  8d14c500000000  lea  edx,[eax*8]        ; グリフ添字 → *56 の途中（番地計算）
  0x57714c  8d0cc500000000  lea  ecx,[eax*8]        ; 同上（計測側）
  0x576fe7  8d14c500000000  lea  edx,[eax*8]        ; 同上（run 生成側）
  0x573f7e  03f6 / 03f6     add esi,esi ×2          ; 通し番号*4（頂点番号）
  0x573f83  8d3c76          lea  edi,[esi+esi*2]    ; *3
  0x573f86  03ff / 03ff     add edi,edi ×2          ; 合計 *12 = 1 クアッド 48B（番地計算）
  0x57423c  f7e2            mul  edx (edx=0xc)      ; 頂点配列のバイト数（alloc）
  0x57425c  f7e2            mul  edx (0xc)          ; 同
  0x574276  f7e2            mul  edx (8)            ; UV 配列のバイト数（alloc）
  0x574296  f7e2            mul  edx (0x10)         ; 色配列のバイト数（alloc）
  0x57443f  f7e2            mul  edx                ; 同（別配列）
  0x577879  0fafd9          imul ebx,ecx            ; 行高 × (改行数-1)（縦の積み上げ）
  → グリフ寸法に掛かる乗算は 0 個。「フォント倍率」に相当する命令は存在しない。
    0x573F10 内の fld/fadd/fsub は座標と UV だけで、色 alpha の乗算も無い
    （色は 0x5741XX の `fld dword [ecx+4]` 系で UV として、`0xb3a6c0..c8` から色として
      それぞれ無変換で書き込まれる）。

[N2] グリフ表ポインタが本当に「その face」か（基準フォントとの取り違え検査）
  per-run face 経路: 576c79 mov edi,[esi] → 576c8a [eax+edi*4] → 576cdf [ecx+0x38]
                     577139 mov edi,[esi] → 577142 [eax+edi*4] → 577149 [edx+0x38]
                     5778ed mov ebp,[esi] → 5778f4 [eax+ebp*4] → 5778fb [ebp+0x38]
  固定フォント経路（対照）: 0x575BA6 `mov eax,[ecx+0x38]` の ecx は呼び出し元が渡す
                     単一フォント物体。ここだけは face 添字を引かない（メニュー文字列用）。
  → 本文経路は必ず添字引きを経由する。基準フォント固定の経路とは命令形が違うので、
    「常に fonts[0] を引いている」検出器は両者を区別できる（常時緑ではない）。
  → manager->fonts の並びは v886 F9（0=Kingthings_Regular, 1=Shadowed, 2=Tahoma_Bold_Small,
    3=Daedric_Font, 4=Handwritten）。face=4 は fonts[3]。

[N3] 「32」を探す検査が空振りしないことの確認
  0x576ab0..0x576f20 と 0x577a00..0x578c10 の全命令から `0x20` を機械抽出した。
  寸法としての 0x20 は 0 件で、出てくるのは次の 3 種だけ:
    577d4a 6a20 / 578a42 6a20          push 0x20   ; 文字 ' '（初期文字・空行の素）
    578b18 3c20                        cmp  al,0x20 ; 空白判定
    577a7c c7462023000000              mov  [esi+0x20],0x23 ; '#'（0x20 はオフセット）
  よって「32 = 行送り」は本経路では成立しない（検出器は即値 0x20 を拾える形で空振りしている）。
```

## 未確認

- **.fnt のファイルサイズと offset 0**は実データで確定（F5: 5 本すべて 14632 B = 0x3928、
  28.0/35.0/22.0/55.0/57.0）。ただし CWD 側の `Data\Fonts` が同じ 5 本かは未確認
  （読んだのはリポジトリ同梱の `app/src/main/assets/fonts/*.fnt`。v882 も同じ 5 本）。
- **「本の行送り 32」の消費者**: 32 を寸法として使う命令を本レーンの経路で特定できていない
  （[N3]）。基準 face の FontData[0] は 28.0（F5）、語/行の高さの式も 33〜34 を出すので、
  32 は呼び出し側（BookMenu の tile 行カーソル）由来と推定するが、命令では示せていない。
- **book 本文の描画側の縦位置**: `FUN_00576AB0` が `0x573F10` に渡す位置構造体は
  `F-0x60`(x) / `F-0x5C`(=0 を格納) / `F-0x58` の 3 要素だが、**`F-0x58` を書く命令が
  この関数内に 1 個も無い**（esp 伝播で全 `[esp+disp]` を列挙して確認。342 命令）。
  0x573F10 は 3 番目を頂点 z（= 縦）に使うので、縦位置はどこか別の経路で入るはずだが
  その供給元を特定できていない（同関数が 1 回で 1 行だけ描く構造であることまでは確認）。
- ランの `+0x30`（`0x577710` が受ける値の格納先）と、その後 `0x573F10` の
  位置にどう合流するかは未確認（引数→フィールドの対応は push 順から推定した）。
- 55/57 px の face を 32 px 行に置いたときの**見た目の重なり**は、実機未確認。
  コード上は scale も clip も無いので「行高が face の実寸に広がる」と読めるが、
  ページ矩形での切り取り（tile 側）は本経路の外で未確認。
- `user7=32` の出所（trait か XML か）は本レーンでは特定していない。

## 次

- stage 2 の実装仕様は「face ごとに `.fnt` の生メトリクスをそのまま使い、
  送り = `+0x24 + +0x2c + +0x30`、行高 = `f2i(グリフ[+0x28] - グリフ[+0x34] + FontData[0])`、
  段落は `行高 × (改行数-1)`」で固定する。32/28 での正規化は入れない。
- 残る確認は 2 点: (a) `FUN_00576AB0` の `F-0x58`（縦）の供給元と、1 回で 1 行だけ描く
  構造の呼び出し側（BookMenu 0x5928A4 周辺）での行カーソル 32 の消費箇所、
  (b) ページ矩形での切り取りの有無（見た目の重なり）。→ (a) は #RE で起票する。
- v886 の F9 の 3 = Tahoma_Bold_Small は本レーンの命令でも矛盾しない
  （face 3 だけ +6 の補正が入る経路がある）。

## 追記（2026-12-24, v1038 / #270）

- 上記「`F-0x58` を書く命令がこの関数内に 0 個」は S 基準のオフセット取り違え。
  `0x576CEA: mov [esp+0x48],ebx`（5 push 後 esp=S-0x14 → S+0x34 = 構造体+8 = `F-0x58`）が書く。
  ebx は `0x576C70: mov ebx,[esp+0x28]` の行 z（`0x576C62 fisub` で (line+0x18)+(line+0x20) を減算、
  初期値 `0x576BDC` ← ds:0xB3F9B0=0）。詳細 `tmp/re/v1038_book_lineheight_and_z.md`。`[確定(命令)]`
- 上記「32 の消費命令は未確認」は、`BookMenu` root `user7`(0xFB5)=32 の XML consumer 0 / BookMenu C++ consumer 0
  で確定（`0x595DA0` の 0xFB5 読みは bar `[esi+0x28]` の user7）。実経路は `0xB12E08[font]=35` + glyph 実寸。
  `[確定(命令)(negative)]`＋`[確定(XML)]`（v1038 §1）。
