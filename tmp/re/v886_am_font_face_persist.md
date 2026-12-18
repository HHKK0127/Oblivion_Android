id: v886
title: v886 AM — book `<font face=N>` の保持範囲（read-only RE）
claim: v886 AM — book `<font face=N>` の保持範囲（read-only RE）
status: confirmed
kind: 確定
targets: 0x577c10, 0x98262d, 0x577120, 0x576f30, 0x577690, 0x576a30, 0x577060, 0xb12e1c, 0x577b40, 0x578c10, 0x983479, 0xb12e3c
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "### F0 前提: `0x577c10` は book 本文のタグ解析関数で確定"}
  - {target: -, status: hypothesis, text: "0x578c10 (text レイアウト API, thiscall)"}
  - {target: -, status: hypothesis, text: "578c6d call 0x578960"}
  - {target: -, status: hypothesis, text: "0x578960"}
  - {target: -, status: hypothesis, text: "5789b9 call 0x577c10"}
  - {target: -, status: hypothesis, text: "5789c0 jne 0x578be8 ; 非 NULL なら以降の平文パスを飛ばす"}
  - {target: -, status: hypothesis, text: "0x578c10 の唯一の呼び出し元"}
  - {target: -, status: hypothesis, text: "5928a4 call 0x578c10"}
  - {target: -, status: hypothesis, text: "592895 call 0x576a30 ; 直前にフォントマネージャ取得"}
  - {target: -, status: hypothesis, text: "- `0x577c10` の `this`（`577c42 mov DWORD PTR [esp+0x2c],ecx`）は **フォントマネージャ**"}
  - {target: -, status: hypothesis, text: "（singleton `ds:0xb3a6bc`、`0x576a30` が返す）。`this->[0..4]` は 5 個のフォント物体。"}
  - {target: -, status: hypothesis, text: "- したがって `0x577c10` は book DESC の HTML 風タグ解析器で確定（メニュー XML 用の"}
  - {target: -, status: hypothesis, text: "`0x58dbd0` とは別物）。ここで止める必要は無い。"}
  - {target: -, status: hypothesis, text: "### F1 スタック配置（esp 追跡の結果。フレーム基準 F = `0x577c42` 時点の esp）"}
  - {target: -, status: hypothesis, text: "F+0x2c this（フォントマネージャ） 577c42 mov [esp+0x2c],ecx"}
  - {target: -, status: hypothesis, text: "F+0x24 FACE の値文字列（SRC/WIDTH/HEIGHT/ALIGN と同一スロット）"}
  - {target: -, status: hypothesis, text: "F+0x3c 属性名の文字列（\"FACE\"/\"COLOR\"/\"ALIGN\"/...）"}
  - {target: -, status: hypothesis, text: "F+0x44 タグ名の文字列（\"IMG\"/\"FONT\"/\"BR\"/\"P\"/...）"}
  - {target: -, status: hypothesis, text: "F+0xbc ★ style オブジェクト先頭（0x38 バイト, F+0xbc..F+0xf3）"}
  - {target: -, status: hypothesis, text: "F+0xc0 style+0x04（文字 1 バイトを dword 読み）"}
  - {target: -, status: hypothesis, text: "F+0x18 保留改行カウント（BR/P/HR/DIV が触る。★とは別物）"}
  - {target: -, status: hypothesis, text: "F+0xd4 DIV の ALIGN 値"}
  - {target: -, status: hypothesis, text: "F+0xf8 SEH チェーン節（577c35 lea eax,[esp+0xf8]）"}
  - {target: -, status: hypothesis, text: "`style` への参照は 4 箇所すべて同じ実効アドレス `F+0xbc` に落ちる（下の陰性対照 [A]）。"}
  - {target: -, status: hypothesis, text: "5784b7: 68 b4 8a a6 00 push 0xa68ab4 ; \"FONT\""}
  - {target: -, status: hypothesis, text: "5784bd: e8 6b a1 40 00 call 0x98262d ; 文字列比較（大文字小文字無視）"}
  - {target: -, status: hypothesis, text: "5784c7: 0f 85 d7 02 00 00 jne 0x5787a4 ; FONT でなければ次へ"}
  - {target: -, status: hypothesis, text: "5784cf: 0f 84 cf 02 00 00 je 0x5787a4"}
  - {target: -, status: hypothesis, text: "5784d5: 68 ac 8a a6 00 push 0xa68aac ; \"FACE\""}
  - {target: -, status: hypothesis, text: "5784db: e8 4d a1 40 00 call 0x98262d"}
  - {target: -, status: hypothesis, text: "5784e5: 75 5d jne 0x578544 ; FACE でなければ COLOR へ"}
  - {target: -, status: hypothesis, text: "5784f0: 8b 4c 24 2c mov ecx,[esp+0x2c] ; this = フォントマネージャ"}
  - {target: -, status: hypothesis, text: "5784f7: 8b 42 04 mov eax,[edx+0x4] ; font->name（+4）"}
  - {target: -, status: hypothesis, text: "5784fb: 8b 44 24 28 mov eax,[esp+0x28] ; FACE の値文字列"}
  - {target: -, status: hypothesis, text: "578500: e8 28 a1 40 00 call 0x98262d ; 名前一致?"}
  - {target: -, status: hypothesis, text: "57850a: 74 1d je 0x578529 ; 一致 -> i を採用"}
  - {target: -, status: hypothesis, text: "57850c: 8b 4c 24 24 mov ecx,[esp+0x24] ; FACE の値文字列"}
  - {target: -, status: hypothesis, text: "578511: 8d 7e 01 lea edi,[esi+0x1] ; i+1"}
  - {target: -, status: hypothesis, text: "578514: e8 60 af 40 00 call 0x983479 ; atol(value)"}
  - {target: -, status: hypothesis, text: "57851e: 74 09 je 0x578529 ; i+1 == 値 -> i を採用（1 始まり）"}
  - {target: -, status: hypothesis, text: "578522: 83 fe 05 cmp esi,0x5"}
  - {target: -, status: hypothesis, text: "578525: 7c c9 jl 0x5784f0 ; i < 5 の間"}
  - {target: -, status: hypothesis, text: "578527: eb 1b jmp 0x578544 ; どれにも一致せず -> face 据え置き"}
  - {target: -, status: hypothesis, text: "578529: 8b 94 24 c0 00 00 00 mov edx,DWORD PTR [esp+0xc0] ; style+4（現在の文字）"}
  - {target: -, status: hypothesis, text: "578531: 8d 8c 24 c0 00 00 00 lea ecx,[esp+0xc0] ; ecx = style（F+0xbc）"}
  - {target: -, status: hypothesis, text: "578538: 89 b4 24 c0 00 00 00 mov DWORD PTR [esp+0xc0],esi ; ★style+0 = i"}
  - {target: -, status: hypothesis, text: "57853f: e8 dc eb ff ff call 0x577120 ; 文字を新しい face で再適用"}
  - {target: -, status: hypothesis, text: "- `0x98262d` は **大文字小文字を無視する比較**（既定経路 `0x982525` が"}
  - {target: -, status: hypothesis, text: "`lea ecx,[eax-0x41]; cmp ecx,0x19; ja; add eax,0x20` で A-Z を畳む）。"}
  - {target: -, status: hypothesis, text: "- `0x983479` は `0x983468`（`push 0xa` = `strtol(s, NULL, 10)`）への thunk。数値は 10 進。"}
  - {target: -, status: hypothesis, text: "`style+0x00` に書く命令は、関数本体で 1 個・呼び先で 2 個。すべて列挙する。"}
  - {target: -, status: hypothesis, text: "1 576f9e mov DWORD PTR [esi],eax (0x576f30 内) new obj face = clamp(arg0,0..5)"}
  - {target: -, status: hypothesis, text: "2 578538 mov DWORD PTR [esp+0xc0],esi (0x577c10 内) F+0xbc face = i（FACE 属性）"}
  - {target: -, status: hypothesis, text: "3 5776d3 mov DWORD PTR [esi],0x0 (0x577690 内) F+0xbc face = 0（</font>）"}
  - {target: -, status: hypothesis, text: "577d4a: 6a 20 push 0x20 ; arg1 = ' '（初期文字）"}
  - {target: -, status: hypothesis, text: "577d4d: 8d 8c 24 d8 00 00 00 lea ecx,[esp+0xd8] ; ecx = F+0xbc（style）"}
  - {target: -, status: hypothesis, text: "577d5f: e8 cc f1 ff ff call 0x576f30 ; 構築 -> face=0, char=' '"}
  - {target: -, status: hypothesis, text: "5770bf: 0f b6 56 04 movzx edx,BYTE PTR [esi+0x4] ; clone 元の文字"}
  - {target: -, status: hypothesis, text: "5770c9: e8 62 fe ff ff call 0x576f30 ; 0x38B のランを複製"}
  - {target: -, status: hypothesis, text: "2 が「保持」の実体で、3 が「解除」。`0x577120` は `57712b mov BYTE PTR [esi+4],al`"}
  - {target: -, status: hypothesis, text: "（文字だけ）で、**`style+0` は書かない**。`0x577060`（ラン複製）は `[esi]` を読むだけで"}
  - {target: -, status: hypothesis, text: "57882b: 68 94 8a a6 00 push 0xa68a94 ; \"/FONT\""}
  - {target: -, status: hypothesis, text: "578831: e8 f7 9d 40 00 call 0x98262d"}
  - {target: -, status: hypothesis, text: "57883b: 0f 85 b7 f5 ff ff jne 0x577df8 ; 次のタグへ"}
  - {target: -, status: hypothesis, text: "578841: 8d 8c 24 bc 00 00 00 lea ecx,[esp+0xbc] ; ecx = style（F+0xbc）"}
  - {target: -, status: hypothesis, text: "578848: e8 43 ee ff ff call 0x577690 ; style を既定へ戻す"}
  - {target: -, status: hypothesis, text: "`0x577690` の全体（`esi = ecx = style`）:"}
  - {target: -, status: hypothesis, text: "5776b8: 89 46 08 mov [esi+0x8],eax ; .rdata 0xa68a90 -> 既定色 r"}
  - {target: -, status: hypothesis, text: "5776c5: 89 4e 0c mov [esi+0xc],ecx ; .rdata 0xa68a8c -> 既定色 g"}
  - {target: -, status: hypothesis, text: "5776cc: 89 56 10 mov [esi+0x10],edx ; .rdata 0xa68a88 -> 既定色 b"}
  - {target: -, status: hypothesis, text: "5776d3: c7 06 00 00 00 00 mov DWORD PTR [esi],0x0 ; ★ face = 0"}
  - {target: -, status: hypothesis, text: "5776d9: 89 46 14 mov [esi+0x14],eax ; fld1 -> alpha 1.0"}
  - {target: -, status: hypothesis, text: "5776dc: c7 46 18 01 00 00 00 mov DWORD PTR [esi+0x18],0x1"}
  - {target: -, status: hypothesis, text: "5776e3: 8b 4e 1c mov ecx,[esi+0x1c] ; 保留文字列を free"}
  - {target: -, status: hypothesis, text: "5776e7: e8 34 a8 e8 ff call 0x401f20"}
  - {target: -, status: hypothesis, text: "5776f3: c7 46 1c 00 00 00 00 mov DWORD PTR [esi+0x1c],0x0"}
  - {target: -, status: hypothesis, text: "5776fa: 66 c7 46 22 00 00 mov WORD PTR [esi+0x22],0x0"}
  - {target: -, status: hypothesis, text: "577700: 66 c7 46 20 00 00 mov WORD PTR [esi+0x20],0x0"}
  - {target: -, status: hypothesis, text: "577706: e8 15 fa ff ff call 0x577120 ; ' ' を face=0 で再計算"}
  - {target: -, status: hypothesis, text: "前値のスタックは存在しない（`0x577690` 内に push/配列アクセスは無い）。"}
  - {target: -, status: hypothesis, text: "BR / P / HR / DIV が書くのは `F+0x18`（保留改行数）と `F+0x34`（罫線フラグ）だけ:"}
  - {target: -, status: hypothesis, text: "57841e: 83 84 24 18 00 00 00 01 add DWORD PTR [esp+0x18],0x1 ; DIV (esp=F)"}
  - {target: -, status: hypothesis, text: "5787cf: 83 84 24 18 00 00 00 01 add DWORD PTR [esp+0x18],0x1 ; BR"}
  - {target: -, status: hypothesis, text: "5787eb: 83 84 24 18 00 00 00 02 add DWORD PTR [esp+0x18],0x2 ; P"}
  - {target: -, status: hypothesis, text: "578813: 83 84 24 18 00 00 00 02 add DWORD PTR [esp+0x18],0x2 ; HR（無限幅のみ）"}
  - {target: -, status: hypothesis, text: "57881d: c6 44 24 34 01 mov BYTE PTR [esp+0x34],0x1 ; HR の罫線フラグ"}
  - {target: -, status: hypothesis, text: "578822: 89 5c 24 18 mov DWORD PTR [esp+0x18],ebx ; HR が保留改行を 0 に"}
  - {target: -, status: hypothesis, text: "保留改行は可視文字を積むときに消費される（`577f25 mov DWORD PTR [esp+0x18],ebx`）。"}
  - {target: -, status: hypothesis, text: "上の 6 命令の `esp` はすべて `F`（相対値 `-0x108`）で、実効アドレスは `F+0x18`/`F+0x34`。"}
  - {target: -, status: hypothesis, text: "**`F+0xbc` とは別。**"}
  - {target: -, status: hypothesis, text: "`0x577c10` の文字ループは、style を `0x577120` で更新したあと `0x577060` で"}
  - {target: -, status: hypothesis, text: "0x38 バイトのランを複製し、`0x577b40` で行へ積む:"}
  - {target: -, status: hypothesis, text: "577ef9: 8d 8c 24 c0 00 00 00 lea ecx,[esp+0xc0] ; style（F+0xbc）"}
  - {target: -, status: hypothesis, text: "577f00: e8 1b f2 ff ff call 0x577120"}
  - {target: -, status: hypothesis, text: "577f0f: 8d 8c 24 c4 00 00 00 lea ecx,[esp+0xc4] ; 同じ style"}
  - {target: -, status: hypothesis, text: "577f16: e8 45 f1 ff ff call 0x577060 ; 複製（face を引き継ぐ）"}
  - {target: -, status: hypothesis, text: "577f20: e8 1b fc ff ff call 0x577b40 ; 行/語へ追加"}
  - {target: -, status: hypothesis, text: "576c76: 8b 75 08 mov esi,[ebp+0x8] ; esi = ラン"}
  - {target: -, status: hypothesis, text: "576c81: e8 aa fd ff ff call 0x576a30 ; フォントマネージャ"}
  - {target: -, status: hypothesis, text: "576c86: 83 7e 1c 00 cmp DWORD PTR [esi+0x1c],0"}
  - {target: -, status: hypothesis, text: "576cd1: 0f b6 46 04 movzx eax,BYTE PTR [esi+0x4] ; 文字"}
  - {target: -, status: hypothesis, text: "576cdf: 8b 41 38 mov eax,[ecx+0x38] ; .fnt グリフ表"}
  - {target: -, status: hypothesis, text: "576ce2: 8d 94 d0 28 01 00 00 lea edx,[eax+edx*8+0x128] ; +296 + char*56"}
  - {target: -, status: hypothesis, text: "576cee: e8 1d d2 ff ff call 0x573f10 ; 1 文字描画"}
  - {target: -, status: hypothesis, text: "576cb8: 8b 54 04 58 mov edx,[esp+eax*1+0x58]"}
  - {target: -, status: hypothesis, text: "576cc3: 8b 44 04 6c mov eax,[esp+eax*1+0x6c] ; 事前ロード済みの face 別描画器"}
  - {target: -, status: hypothesis, text: "576b5d: e8 ce fe ff ff call 0x576a30"}
  - {target: -, status: hypothesis, text: "576b6d: e8 8e d6 ff ff call 0x574200 ; ロード"}
  - {target: -, status: hypothesis, text: "576b8a: 89 44 b4 6c mov [esp+esi*4+0x6c],eax"}
  - {target: -, status: hypothesis, text: "576b94: 83 fe 05 cmp esi,0x5"}
  - {target: -, status: hypothesis, text: "576b97: 7c 8e jl 0x576b27"}
  - {target: -, status: hypothesis, text: "F3-1 のとおり `0x577d5f` は arg0=0 / arg1=`' '` で構築する。`0x576f30` 側の格納:"}
  - {target: -, status: hypothesis, text: "576f76: 8b 44 24 28 mov eax,[esp+0x28] ; arg0 = font 添字"}
  - {target: -, status: hypothesis, text: "576f7a: 83 f8 05 cmp eax,0x5"}
  - {target: -, status: hypothesis, text: "576f81: 7d 0e jge 0x576f91 ; >=5 -> 5"}
  - {target: -, status: hypothesis, text: "576f8a: 83 e9 01 sub ecx,0x1"}
  - {target: -, status: hypothesis, text: "`0x576a30` が返す singleton（`0x18` バイト、`0xb3a6bc`）を `0x576420` が構築する。"}
  - {target: -, status: hypothesis, text: "57645f: 8b 0d 1c 2e b1 00 mov ecx,ds:0xb12e1c ; パス変数（中身は文字列ポインタ）"}
  - {target: -, status: hypothesis, text: "576465: 6a 01 push 0x1 ; arg2 = load フラグ"}
  - {target: -, status: hypothesis, text: "576468: 6a 01 push 0x1 ; arg0 = face 番号"}
  - {target: -, status: hypothesis, text: "57646c: e8 2f f3 ff ff call 0x5757a0 ; フォント物体を作る"}
  - {target: -, status: hypothesis, text: "57649a..5764a5: ctor(arg0=2, ds:0xb12e24) -> 5764b4 mov [esi+0x4],eax"}
  - {target: -, status: hypothesis, text: "5764d1..5764dc: ctor(arg0=3, ds:0xb12e2c) -> 5764eb mov [esi+0x8],eax"}
  - {target: -, status: hypothesis, text: "576508..576513: ctor(arg0=4, ds:0xb12e34) -> 576522 mov [esi+0xc],eax"}
  - {target: -, status: hypothesis, text: "57653d..57654a: ctor(arg0=5, ds:0xb12e3c) -> 576553 mov [esi+0x10],eax"}
  - {target: -, status: hypothesis, text: "576556: c6 46 14 00 mov BYTE PTR [esi+0x14],0x0 ; 6 個目はポインタでない"}
  - {target: -, status: hypothesis, text: "`0x5757a0` は `arg1` を `strlen`+`malloc`+`strcpy` して `+4` に置き（`575821 mov [esi+4],eax`）、"}
  - {target: -, status: hypothesis, text: "0xb12e1c -> 0xa68af8 \"Data\\Fonts\\Kingthings_Regular.fnt\" fonts[0] face 1"}
  - {target: -, status: hypothesis, text: "0xb12e24 -> 0xa68b30 \"Data\\Fonts\\Kingthings_Shadowed.fnt\" fonts[1] face 2"}
  - {target: -, status: hypothesis, text: "0xb12e2c -> 0xa68b68 \"Data\\Fonts\\Tahoma_Bold_Small.fnt\" fonts[2] face 3"}
  - {target: -, status: hypothesis, text: "0xb12e34 -> 0xa68ba0 \"Data\\Fonts\\Daedric_Font.fnt\" fonts[3] face 4"}
  - {target: -, status: hypothesis, text: "0xb12e3c -> 0xa68bd0 \"Data\\Fonts\\Handwritten.fnt\" fonts[4] face 5"}
  - {target: -, status: hypothesis, text: "1 face の保存先 PASS F3: style+0x00（実効 F+0xbc）"}
  - {target: -, status: hypothesis, text: "- **1**: 保存先は `0x577c10` のスタック上 `style` オブジェクト（`0x38` バイト、`F+0xbc`）の"}
  - {target: -, status: hypothesis, text: "先頭 dword。書くのは `578538 mov DWORD PTR [esp+0xc0],esi`（esp=`F-4`）のみ。"}
  - {target: -, status: hypothesis, text: "- **2**: `<br>` `<p>` `<div>` `<hr>` は `F+0x18`/`F+0x34`/`F+0xd4` だけを触り、`F+0xbc` は触らない。"}
  - {target: -, status: hypothesis, text: "- **3**: ラン+0 はそのまま `manager->fonts[face]` の添字。`+0x38` が `.fnt` グリフ表"}
  - {target: -, status: hypothesis, text: "（`0x128` + `char*56` のオフセットは `tahoma_bold_small.fnt` の実レイアウトと一致）。"}
  - {target: -, status: hypothesis, text: "- **5**: 解除は `</font>`（`578848` → `0x577690` → `5776d3 mov DWORD PTR [esi],0x0`）だけ。"}
  - {target: -, status: hypothesis, text: "次の `0x577c10` 呼び出しが新しい style を作るので、保持範囲は"}
  - {target: -, status: hypothesis, text: "**1 回の `0x577c10` 呼び出し（＝1 本の文字列のレイアウト）全体**。"}
  - {target: -, status: hypothesis, text: "esp 伝播表から [esp+disp] の実効アドレスを全件計算し、F+0xbc/-0x48 を列挙:"}
  - {target: -, status: hypothesis, text: "577d4d lea ecx,[esp+0xd8] eff=-0x4c -> style 構築（0x576f30 へ）"}
  - {target: -, status: hypothesis, text: "577e82 lea ecx,[esp+0xc4] eff=-0x4c -> ラン複製（0x577060 へ）"}
  - {target: -, status: hypothesis, text: "577ef9 lea ecx,[esp+0xc0] eff=-0x4c -> 文字（0x577120 へ）"}
  - {target: -, status: hypothesis, text: "577f0f lea ecx,[esp+0xc4] eff=-0x4c -> ラン複製"}
  - {target: -, status: hypothesis, text: "5783c1 lea ecx,[esp+0xc4] eff=-0x4c -> ラン複製（IMG 分岐）"}
  - {target: -, status: hypothesis, text: "578529 mov edx,[esp+0xc0] eff=-0x48 -> style+4 の読み（文字）"}
  - {target: -, status: hypothesis, text: "578531 lea ecx,[esp+0xc0] eff=-0x4c -> style"}
  - {target: -, status: hypothesis, text: "578538 mov [esp+0xc0],esi eff=-0x4c -> ★唯一の store"}
  - {target: -, status: hypothesis, text: "578841 lea ecx,[esp+0xbc] eff=-0x4c -> </font> の解除"}
  - {target: -, status: hypothesis, text: "[B] F+0xbc 付近の別スロットは別物（取り違えの除外）"}
  - {target: -, status: hypothesis, text: "578756 mov [esp+0xc4],ecx eff=-0x44 -> style+8（COLOR の赤 float）"}
  - {target: -, status: hypothesis, text: "57876d mov [esp+0xc8],edx eff=-0x40 -> style+0xc（緑 float）"}
  - {target: -, status: hypothesis, text: "577e8d mov BYTE [esp+0xc8],bl eff=-0x48 -> style+4 の文字バイトを 0（IMG 分岐）"}
  - {target: -, status: hypothesis, text: "→ これらは face ではない。face は +0x00 のみ。"}
  - {target: -, status: hypothesis, text: "577f25: 89 5c 24 18 mov DWORD PTR [esp+0x18],ebx"}
  - {target: -, status: hypothesis, text: "esp=F なので実効 F+0x18 = 保留改行カウント。可視文字を積んだ直後に 0 へ戻す命令で、"}
  - {target: -, status: hypothesis, text: "face（F+0xbc）とは 0xa4 バイト離れている。ここを face のリセットと読むのは誤り。"}
  - {target: -, status: hypothesis, text: "0x577690 の本体に face 以外の書き込み（色 3 個・alpha・+0x18・文字列）が並ぶため、"}
  - {target: -, status: hypothesis, text: "578841 lea ecx,[esp+0xbc] -> ecx = F+0xbc（style）"}
  - {target: -, status: hypothesis, text: "呼び先の `ret imm`（0x576f30=0x1c, 0x577120=4, 0x577b40=0xc, 0x574e00=0x20,"}
  - {target: -, status: hypothesis, text: "0x4028d0=8, 0x98262d=0, 0x983479=0）を解決しないと +0x20 以上ずれる。"}
  - {target: -, status: hypothesis, text: "実際、素朴な線形追跡では同じ `[esp+0xc0]` が +0x68 ずれた（＝この検査は落ちる）。"}
  - {target: -, status: hypothesis, text: "578511: 8d 7e 01 lea edi,[esi+0x1] ; i+1"}
  - {target: -, status: hypothesis, text: "- パス変数 `0xb12e1c..0xb12e3c` は ini で上書きされ得る。`0xa242e0` が"}
  - {target: -, status: hypothesis, text: "`push 0xb12e1c; mov ecx,0xb07cfc; call 0x65c620` を 5 回呼ぶ（設定読み込み）。"}
  - {target: -, status: hypothesis, text: "どちらでも face は変わらない（F2 の 2 分岐）が、NULL 値だと `0x98262d` が"}
  - {target: -, status: hypothesis, text: "0x7fffffff を返し `atol(NULL)` に進む可能性があり、その実害は未確認。"}
  - {target: -, status: hypothesis, text: "- book DESC 全体が 1 回の `0x577c10` 呼び出しに渡るか（ページ分割が前段か後段か）は未確認。"}
  - {target: -, status: hypothesis, text: "呼び出し元は `0x5928a4`（book メニュー描画）で、そこへ渡る文字列が"}
  - {target: -, status: hypothesis, text: "- `0x98262d` の locale 分岐（`ds:0xba9e10 != 0` → `0x98255a`）側の挙動は未確認。"}
  - {target: -, status: hypothesis, text: "既定（setlocale 無し）では `0x982525` の ASCII 畳み込み経路。"}
  - {target: -, status: hypothesis, text: "「`_stricmp`（大小無視、0x98262d）」へ訂正する（`<FONT` 3 件が効くため実害あり）。"}
  - {target: -, status: hypothesis, text: "（`0x5928a4` の呼び出し元で文字列が分割済みか）。未確定のまま実装すると、"}
  - {target: -, status: hypothesis, text: "- ini 上書き（`0x65c620`）のキー名は別チケット。既定値で進めて問題ない範囲かは、"}
値表: claims.tsv#45052-45227, targets.tsv

# v886 AM — book `<font face=N>` の保持範囲（read-only RE）

```text
対象(exe) : /home/hirokikogarumai/zword/samples/Oblivion.exe
            md5 cdd2f0c5eff198d4f26b7b5b54ce4930（docs/Oblivion_decompiled.c 冒頭の md5 と一致）
逆アセンブル: objdump -d -M intel（/mnt/d/re/Oblivion.exe, WSL objdump）
探索補助   : docs/Oblivion_decompiled.c（Ghidra 出力。名前の対応付けにのみ使用し、主張は実命令で示す）
作業日     : 2026-12-13
書いた物   : このファイル 1 個のみ（app/ rust/ tools/ 台帳 STATE.md は未変更）
```

## 事実

### F0 前提: `0x577c10` は book 本文のタグ解析関数で確定

```text
0x578c10 (text レイアウト API, thiscall)
  578c66  mov ecx,esi             ; this = 呼び出し元の ecx
  578c6d  call 0x578960
0x578960
  5789b7  push esi                ; arg: layout params
  5789b8  push edi                ; arg: 文字列
  5789b9  call 0x577c10
  5789be  cmp  eax,ebx
  5789c0  jne  0x578be8           ; 非 NULL なら以降の平文パスを飛ばす
0x578c10 の唯一の呼び出し元
  5928a4  call 0x578c10
  592895  call 0x576a30           ; 直前にフォントマネージャ取得
  59289a  mov  ecx,eax            ; this = フォントマネージャ
```

- `0x577c10` の `this`（`577c42 mov DWORD PTR [esp+0x2c],ecx`）は **フォントマネージャ**
  （singleton `ds:0xb3a6bc`、`0x576a30` が返す）。`this->[0..4]` は 5 個のフォント物体。
- したがって `0x577c10` は book DESC の HTML 風タグ解析器で確定（メニュー XML 用の
  `0x58dbd0` とは別物）。ここで止める必要は無い。

### F1 スタック配置（esp 追跡の結果。フレーム基準 F = `0x577c42` 時点の esp）

`push imm` / `add esp` / 呼び先の `ret imm` を織り込んで CFG 上で esp を伝播させた
（コンフリクト 0 件）。主要ローカルの実効アドレス:

```text
F+0x2c  this（フォントマネージャ）            577c42 mov [esp+0x2c],ecx
F+0x24  FACE の値文字列（SRC/WIDTH/HEIGHT/ALIGN と同一スロット）
F+0x3c  属性名の文字列（"FACE"/"COLOR"/"ALIGN"/...）
F+0x44  タグ名の文字列（"IMG"/"FONT"/"BR"/"P"/...）
F+0xbc  ★ style オブジェクト先頭（0x38 バイト, F+0xbc..F+0xf3）
F+0xc0  style+0x04（文字 1 バイトを dword 読み）
F+0x18  保留改行カウント（BR/P/HR/DIV が触る。★とは別物）
F+0xd4  DIV の ALIGN 値
F+0xf8  SEH チェーン節（577c35 lea eax,[esp+0xf8]）
```

`style` への参照は 4 箇所すべて同じ実効アドレス `F+0xbc` に落ちる（下の陰性対照 [A]）。

### F2 `<font>` / `FACE` 分岐（実命令）

```text
5784b7: 68 b4 8a a6 00     push 0xa68ab4            ; "FONT"
5784bc: 56                 push esi                 ; タグ名
5784bd: e8 6b a1 40 00     call 0x98262d            ; 文字列比較（大文字小文字無視）
5784c5: 3b c3              cmp  eax,ebx
5784c7: 0f 85 d7 02 00 00  jne  0x5787a4            ; FONT でなければ次へ
5784cd: 3b fb              cmp  edi,ebx             ; 属性名が無い <font> はここで抜ける
5784cf: 0f 84 cf 02 00 00  je   0x5787a4
5784d5: 68 ac 8a a6 00     push 0xa68aac            ; "FACE"
5784da: 57                 push edi                 ; 属性名
5784db: e8 4d a1 40 00     call 0x98262d
5784e3: 3b c3              cmp  eax,ebx
5784e5: 75 5d              jne  0x578544            ; FACE でなければ COLOR へ

5784e7: 33 f6              xor  esi,esi             ; i = 0
5784f0: 8b 4c 24 2c        mov  ecx,[esp+0x2c]      ; this = フォントマネージャ
5784f4: 8b 14 b1           mov  edx,[ecx+esi*4]     ; font = manager->fonts[i]
5784f7: 8b 42 04           mov  eax,[edx+0x4]       ; font->name（+4）
5784fa: 50                 push eax
5784fb: 8b 44 24 28        mov  eax,[esp+0x28]      ; FACE の値文字列
5784ff: 50                 push eax
578500: e8 28 a1 40 00     call 0x98262d            ; 名前一致?
578508: 85 c0              test eax,eax
57850a: 74 1d              je   0x578529            ;   一致 -> i を採用
57850c: 8b 4c 24 24        mov  ecx,[esp+0x24]      ; FACE の値文字列
578510: 51                 push ecx
578511: 8d 7e 01           lea  edi,[esi+0x1]       ; i+1
578514: e8 60 af 40 00     call 0x983479            ; atol(value)
57851c: 3b f8              cmp  edi,eax
57851e: 74 09              je   0x578529            ;   i+1 == 値 -> i を採用（1 始まり）
578520: 8b f7              mov  esi,edi
578522: 83 fe 05           cmp  esi,0x5
578525: 7c c9              jl   0x5784f0            ; i < 5 の間
578527: eb 1b              jmp  0x578544            ; どれにも一致せず -> face 据え置き

578529: 8b 94 24 c0 00 00 00  mov edx,DWORD PTR [esp+0xc0]   ; style+4（現在の文字）
578530: 52                    push edx
578531: 8d 8c 24 c0 00 00 00  lea ecx,[esp+0xc0]             ; ecx = style（F+0xbc）
578538: 89 b4 24 c0 00 00 00  mov DWORD PTR [esp+0xc0],esi    ; ★style+0 = i
57853f: e8 dc eb ff ff        call 0x577120                  ; 文字を新しい face で再適用
```

- `0x98262d` は **大文字小文字を無視する比較**（既定経路 `0x982525` が
  `lea ecx,[eax-0x41]; cmp ecx,0x19; ja; add eax,0x20` で A-Z を畳む）。
  既存 doc（`tmp/re/v891_af_book_tags_port.md` の F5/#9「`strcmp`＝大小区別」）は誤り。
- `0x983479` は `0x983468`（`push 0xa` = `strtol(s, NULL, 10)`）への thunk。数値は 10 進。
- **face 値 → 添字**: `face="1"` → `i=0`。名前一致経路もあるが、比較相手は
  `font->+4`＝**`.fnt` のフルパス文字列**（F9）。ESM の値は 1..5 の数値のみなので数値経路が本線。
- `face` が無い `<font>`（ESM に 10 個）: `5784cd` で属性名 NULL なら即抜け。属性名があり値が
  空文字なら `atol("")=0` で `i+1(1..5)` と一致せず **1 バイトも書かれない**（＝face 据え置き）。

### F3 face の保存先と、それを書く命令は 3 個だけ

`style+0x00` に書く命令は、関数本体で 1 個・呼び先で 2 個。すべて列挙する。

```text
#  アドレス   命令                                             実効      役割
-- ---------  -----------------------------------------------  --------  --------------------------
1  576f9e     mov DWORD PTR [esi],eax     (0x576f30 内)        new obj   face = clamp(arg0,0..5)
2  578538     mov DWORD PTR [esp+0xc0],esi (0x577c10 内)        F+0xbc    face = i（FACE 属性）
3  5776d3     mov DWORD PTR [esi],0x0     (0x577690 内)        F+0xbc    face = 0（</font>）
```

1 の呼び出しは 2 箇所、用途が違う:

```text
577d4a: 6a 20              push 0x20        ; arg1 = ' '（初期文字）
577d4c: 53                 push ebx         ; arg0 = 0（ebx は 577c4d xor ebx,ebx で 0）
577d4d: 8d 8c 24 d8 00 00 00  lea ecx,[esp+0xd8]   ; ecx = F+0xbc（style）
577d5f: e8 cc f1 ff ff     call 0x576f30    ; 構築 -> face=0, char=' '

5770bf: 0f b6 56 04        movzx edx,BYTE PTR [esi+0x4]   ; clone 元の文字
5770c3: 8b 0e              mov  ecx,DWORD PTR [esi]       ; clone 元の face
5770c5: 52                 push edx
5770c6: 51                 push ecx                       ; 新オブジェクトの arg0 = face
5770c9: e8 62 fe ff ff     call 0x576f30                  ; 0x38B のランを複製
```

2 が「保持」の実体で、3 が「解除」。`0x577120` は `57712b mov BYTE PTR [esi+4],al`
（文字だけ）で、**`style+0` は書かない**。`0x577060`（ラン複製）は `[esi]` を読むだけで
`[esi]` へ書く命令を持たない（書き先は新規 `edi`）。

### F4 `</font>` の解除（単段・スタック無し）

```text
57882b: 68 94 8a a6 00     push 0xa68a94          ; "/FONT"
578830: 56                 push esi
578831: e8 f7 9d 40 00     call 0x98262d
578839: 3b c3              cmp  eax,ebx
57883b: 0f 85 b7 f5 ff ff  jne  0x577df8          ; 次のタグへ
578841: 8d 8c 24 bc 00 00 00  lea ecx,[esp+0xbc]    ; ecx = style（F+0xbc）
578848: e8 43 ee ff ff     call 0x577690         ; style を既定へ戻す
```

`0x577690` の全体（`esi = ecx = style`）:

```text
5776b8: 89 46 08           mov [esi+0x8],eax      ; .rdata 0xa68a90 -> 既定色 r
5776c5: 89 4e 0c           mov [esi+0xc],ecx      ; .rdata 0xa68a8c -> 既定色 g
5776cc: 89 56 10           mov [esi+0x10],edx     ; .rdata 0xa68a88 -> 既定色 b
5776d3: c7 06 00 00 00 00  mov DWORD PTR [esi],0x0    ; ★ face = 0
5776d9: 89 46 14           mov [esi+0x14],eax     ; fld1 -> alpha 1.0
5776dc: c7 46 18 01 00 00 00  mov DWORD PTR [esi+0x18],0x1
5776e3: 8b 4e 1c           mov ecx,[esi+0x1c]     ; 保留文字列を free
5776e7: e8 34 a8 e8 ff     call 0x401f20
5776f3: c7 46 1c 00 00 00 00  mov DWORD PTR [esi+0x1c],0x0
5776fa: 66 c7 46 22 00 00  mov WORD PTR [esi+0x22],0x0
577700: 66 c7 46 20 00 00  mov WORD PTR [esi+0x20],0x0
577706: e8 15 fa ff ff     call 0x577120          ; ' ' を face=0 で再計算
```

- **`</font>` は「直前の face に戻す」のではなく、常に既定（face=0）へ戻す。**
  前値のスタックは存在しない（`0x577690` 内に push/配列アクセスは無い）。
- 初期構築（F3-1）も同じ既定値を入れるので、`<font face=1><font face=4>…</font>` は
  `</font>` 後に **face 1 ではなく face 0（Kingthings_Regular）** になる。

### F5 改行・段落タグは face を触らない

BR / P / HR / DIV が書くのは `F+0x18`（保留改行数）と `F+0x34`（罫線フラグ）だけ:

```text
57841e: 83 84 24 18 00 00 00 01  add DWORD PTR [esp+0x18],0x1  ; DIV  (esp=F)
5787cf: 83 84 24 18 00 00 00 01  add DWORD PTR [esp+0x18],0x1  ; BR
5787eb: 83 84 24 18 00 00 00 02  add DWORD PTR [esp+0x18],0x2  ; P
578813: 83 84 24 18 00 00 00 02  add DWORD PTR [esp+0x18],0x2  ; HR（無限幅のみ）
57881d: c6 44 24 34 01           mov BYTE PTR [esp+0x34],0x1  ; HR の罫線フラグ
578822: 89 5c 24 18              mov DWORD PTR [esp+0x18],ebx ; HR が保留改行を 0 に
```

保留改行は可視文字を積むときに消費される（`577f25 mov DWORD PTR [esp+0x18],ebx`）。
上の 6 命令の `esp` はすべて `F`（相対値 `-0x108`）で、実効アドレスは `F+0x18`/`F+0x34`。
**`F+0xbc` とは別。**

### F6 1 文字ごとのランは現在の face を複製する

`0x577c10` の文字ループは、style を `0x577120` で更新したあと `0x577060` で
0x38 バイトのランを複製し、`0x577b40` で行へ積む:

```text
577ef8: 51                 push ecx                  ; 文字
577ef9: 8d 8c 24 c0 00 00 00  lea ecx,[esp+0xc0]     ; style（F+0xbc）
577f00: e8 1b f2 ff ff     call 0x577120
577f0f: 8d 8c 24 c4 00 00 00  lea ecx,[esp+0xc4]     ; 同じ style
577f16: e8 45 f1 ff ff     call 0x577060           ; 複製（face を引き継ぐ）
577f20: e8 1b fc ff ff     call 0x577b40           ; 行/語へ追加
```

→ 行をまたいでも、各行のランは**その時点の style の face**を持つ。
段落の先頭で face を初期化し直す処理は無い。

### F7 描画時の消費（face 添字 → フォント表）

```text
576c76: 8b 75 08           mov  esi,[ebp+0x8]     ; esi = ラン
576c79: 8b 3e              mov  edi,[esi]         ; edi = ラン+0 = face 添字
576c81: e8 aa fd ff ff     call 0x576a30          ; フォントマネージャ
576c86: 83 7e 1c 00        cmp  DWORD PTR [esi+0x1c],0
576c8a: 8b 0c b8           mov  ecx,[eax+edi*4]   ; ★ font = manager->fonts[face]
...
576cd1: 0f b6 46 04        movzx eax,BYTE PTR [esi+0x4]      ; 文字
576cdf: 8b 41 38           mov  eax,[ecx+0x38]               ; .fnt グリフ表
576ce2: 8d 94 d0 28 01 00 00  lea edx,[eax+edx*8+0x128]      ; +296 + char*56
576cee: e8 1d d2 ff ff     call 0x573f10                     ; 1 文字描画
```

face 別の描画キャッシュも face 添字で引く:

```text
576ca6: 8b 06              mov  eax,[esi]         ; face
576cac: 03 c0              add  eax,eax
576cae: 03 c0              add  eax,eax           ; face*4
576cb8: 8b 54 04 58        mov  edx,[esp+eax*1+0x58]
576cc3: 8b 44 04 6c        mov  eax,[esp+eax*1+0x6c]   ; 事前ロード済みの face 別描画器
```

同関数の入口で 5 個ぶんを先にロードしている（`esi<5` のループ）:

```text
576b5d: e8 ce fe ff ff     call 0x576a30
576b62: 8b 04 b0           mov  eax,[eax+esi*4]   ; fonts[i]
576b6d: e8 8e d6 ff ff     call 0x574200          ; ロード
576b8a: 89 44 b4 6c        mov [esp+esi*4+0x6c],eax
576b94: 83 fe 05           cmp esi,0x5
576b97: 7c 8e              jl  0x576b27
```

### F8 初期値は face=0（＝先頭の `<font>` より前の本文）

F3-1 のとおり `0x577d5f` は arg0=0 / arg1=`' '` で構築する。`0x576f30` 側の格納:

```text
576f76: 8b 44 24 28        mov eax,[esp+0x28]     ; arg0 = font 添字
576f7a: 83 f8 05           cmp eax,0x5
576f81: 7d 0e              jge 0x576f91           ; >=5 -> 5
576f87: 0f 9c c1           setl cl                ; <0 -> 0
576f8a: 83 e9 01           sub ecx,0x1
576f8d: 23 c1              and eax,ecx
576f9e: 89 06              mov DWORD PTR [esi],eax   ; style+0 = 添字
576fb2: 88 56 04           mov BYTE PTR [esi+4],dl   ; style+4 = 文字
```

### F9 フォント表の中身（1..5 の対応）

`0x576a30` が返す singleton（`0x18` バイト、`0xb3a6bc`）を `0x576420` が構築する。
5 個のフォント物体を順に作り、face 番号 1..5 を第 1 引数で渡す:

```text
57645f: 8b 0d 1c 2e b1 00  mov ecx,ds:0xb12e1c        ; パス変数（中身は文字列ポインタ）
576465: 6a 01              push 0x1                   ; arg2 = load フラグ
576467: 51                 push ecx                   ; arg1 = パス
576468: 6a 01              push 0x1                   ; arg0 = face 番号
57646c: e8 2f f3 ff ff     call 0x5757a0              ; フォント物体を作る
57647e: 89 06              mov [esi],eax              ; fonts[0]

57649a..5764a5: ctor(arg0=2, ds:0xb12e24)  -> 5764b4 mov [esi+0x4],eax
5764d1..5764dc: ctor(arg0=3, ds:0xb12e2c)  -> 5764eb mov [esi+0x8],eax
576508..576513: ctor(arg0=4, ds:0xb12e34)  -> 576522 mov [esi+0xc],eax
57653d..57654a: ctor(arg0=5, ds:0xb12e3c)  -> 576553 mov [esi+0x10],eax
576556: c6 46 14 00        mov BYTE PTR [esi+0x14],0x0   ; 6 個目はポインタでない
```

`0x5757a0` は `arg1` を `strlen`+`malloc`+`strcpy` して `+4` に置き（`575821 mov [esi+4],eax`）、
`arg0` を `+8` に置く（`57583f mov [esi+8],ecx`）。パス変数の初期値（`pe.py` で実読）:

```text
0xb12e1c -> 0xa68af8 "Data\Fonts\Kingthings_Regular.fnt"   fonts[0] face 1
0xb12e24 -> 0xa68b30 "Data\Fonts\Kingthings_Shadowed.fnt"  fonts[1] face 2
0xb12e2c -> 0xa68b68 "Data\Fonts\Tahoma_Bold_Small.fnt"    fonts[2] face 3
0xb12e34 -> 0xa68ba0 "Data\Fonts\Daedric_Font.fnt"         fonts[3] face 4
0xb12e3c -> 0xa68bd0 "Data\Fonts\Handwritten.fnt"          fonts[4] face 5
```

→ **face 3 は Handwriting ではなく `Tahoma_Bold_Small.fnt`。**
（`tmp/re/v891` の「`3->Handwriting` 系の仮定」および依頼文の 1..5 対応は要訂正。）

## 判定

```text
条件                                            結果   根拠
----------------------------------------------  -----  ---------------------
1 face の保存先                                 PASS   F3: style+0x00（実効 F+0xbc）
2 改行/段落をまたいで保持するか                 PASS   保持（F5・F6）
3 描画時に face 添字でフォント表を引くか        PASS   F7（576c8a / 576cb8）
4 face 1..5 と .fnt の対応                      PASS   F9（3 は Tahoma_Bold_Small）
5 リセット点                                    PASS   `</font>` のみ（F4）。行末・文字列末では解除しない
```

- **1**: 保存先は `0x577c10` のスタック上 `style` オブジェクト（`0x38` バイト、`F+0xbc`）の
  先頭 dword。書くのは `578538 mov DWORD PTR [esp+0xc0],esi`（esp=`F-4`）のみ。
- **2**: `<br>` `<p>` `<div>` `<hr>` は `F+0x18`/`F+0x34`/`F+0xd4` だけを触り、`F+0xbc` は触らない。
  各文字のランは複製時に現在 face を引き継ぐ（`5770c3 mov ecx,[esi]` → `5770c6 push ecx`）。
  **段落境界で face を戻す処理は存在しない。**
- **3**: ラン+0 はそのまま `manager->fonts[face]` の添字。`+0x38` が `.fnt` グリフ表
  （`0x128` + `char*56` のオフセットは `tahoma_bold_small.fnt` の実レイアウトと一致）。
- **4**: 表の並びが face 1..5 と 1 対 1（F9）。`fonts[i]` の `+8` にも face 番号 1..5 が入る。
- **5**: 解除は `</font>`（`578848` → `0x577690` → `5776d3 mov DWORD PTR [esi],0x0`）だけ。
  しかも**既定値へ戻す単段**で、直前値へは戻らない。文字列の末尾では解除せず、
  次の `0x577c10` 呼び出しが新しい style を作るので、保持範囲は
  **1 回の `0x577c10` 呼び出し（＝1 本の文字列のレイアウト）全体**。

## 陰性対照

```text
[A] 「style+0 を書く」検出器の両方向
  esp 伝播表から [esp+disp] の実効アドレスを全件計算し、F+0xbc/-0x48 を列挙:
    577d4d lea ecx,[esp+0xd8]   eff=-0x4c  -> style 構築（0x576f30 へ）
    577e82 lea ecx,[esp+0xc4]   eff=-0x4c  -> ラン複製（0x577060 へ）
    577ef9 lea ecx,[esp+0xc0]   eff=-0x4c  -> 文字（0x577120 へ）
    577f0f lea ecx,[esp+0xc4]   eff=-0x4c  -> ラン複製
    5783c1 lea ecx,[esp+0xc4]   eff=-0x4c  -> ラン複製（IMG 分岐）
    578529 mov edx,[esp+0xc0]   eff=-0x48  -> style+4 の読み（文字）
    578531 lea ecx,[esp+0xc0]   eff=-0x4c  -> style
    578538 mov [esp+0xc0],esi   eff=-0x4c  -> ★唯一の store
    578841 lea ecx,[esp+0xbc]   eff=-0x4c  -> </font> の解除
  → 「読む/渡す」8 件と「書く」1 件が分離できる（検出器は常時緑ではない）。

[B] F+0xbc 付近の別スロットは別物（取り違えの除外）
    578756 mov [esp+0xc4],ecx   eff=-0x44  -> style+8（COLOR の赤 float）
    57876d mov [esp+0xc8],edx   eff=-0x40  -> style+0xc（緑 float）
    577e8d mov BYTE [esp+0xc8],bl eff=-0x48 -> style+4 の文字バイトを 0（IMG 分岐）
  → これらは face ではない。face は +0x00 のみ。

[C] 「リセットに見えるが face ではない」store
    577f25: 89 5c 24 18   mov DWORD PTR [esp+0x18],ebx
  esp=F なので実効 F+0x18 = 保留改行カウント。可視文字を積んだ直後に 0 へ戻す命令で、
  face（F+0xbc）とは 0xa4 バイト離れている。ここを face のリセットと読むのは誤り。

[D] 「解除」の実体が本当に face を消しているか
  0x577690 の本体に face 以外の書き込み（色 3 個・alpha・+0x18・文字列）が並ぶため、
  5776d3 が「たまたま近くの store」でないことを、呼び出し規約で確認:
    578841 lea ecx,[esp+0xbc]  -> ecx = F+0xbc（style）
    5776a8 mov esi,ecx        -> esi = style
    5776d3 mov DWORD [esi],0  -> style+0 = 0
  ecx と esi の受け渡しが 1 本で、他のオフセット計算が挟まらない。

[E] esp 伝播そのものの健全性
  CFG 上で esp を伝播させ、合流点の不一致（CONFLICT）は 0 件。
  呼び先の `ret imm`（0x576f30=0x1c, 0x577120=4, 0x577b40=0xc, 0x574e00=0x20,
  0x4028d0=8, 0x98262d=0, 0x983479=0）を解決しないと +0x20 以上ずれる。
  実際、素朴な線形追跡では同じ `[esp+0xc0]` が +0x68 ずれた（＝この検査は落ちる）。

[F] 数値経路の向き（1 始まり）の確認
  578511: 8d 7e 01   lea edi,[esi+0x1]   ; i+1
  57851c: 3b f8      cmp edi,eax         ; 比較相手は atol(値)
  → 値 "1" が i=0 に落ちる。値 "0" や "6" は一致せず store に到達しない
    （578522 cmp esi,5 / 578525 jl の上限と、57851e の下限が両侧で効く）。
```

## 未確認

- パス変数 `0xb12e1c..0xb12e3c` は ini で上書きされ得る。`0xa242e0` が
  `push 0xb12e1c; mov ecx,0xb07cfc; call 0x65c620` を 5 回呼ぶ（設定読み込み）。
  **どのキー名で、既定の 5 パスが実際に書き換わるかは未確認**。F9 の対応は「既定値」。
- 名前一致経路の比較相手は `fonts[i]+4`＝`.fnt` フルパス。`face="4"` ではなく
  `face="Data\Fonts\Daedric_Font.fnt"` を書いたときに一致する、という**コード上の**結論で、
  実データでの使用例は未確認（ESM の face は数値のみ、という既測に依存）。
- ESM の `<font>` 10 個（face 無し）が「属性そのものが無い」のか「値が空」なのかは未確認。
  どちらでも face は変わらない（F2 の 2 分岐）が、NULL 値だと `0x98262d` が
  0x7fffffff を返し `atol(NULL)` に進む可能性があり、その実害は未確認。
- book DESC 全体が 1 回の `0x577c10` 呼び出しに渡るか（ページ分割が前段か後段か）は未確認。
  保持範囲は「1 回の呼び出し内」なので、分割が前段ならページ毎に face が 0 に戻る。
  呼び出し元は `0x5928a4`（book メニュー描画）で、そこへ渡る文字列が
  ページ分割前か後かは追っていない。
- `</font>` 後の見た目（face 0 に落ちる）はコード上の結論で、実機描画は未確認。
- `0x98262d` の locale 分岐（`ds:0xba9e10 != 0` → `0x98255a`）側の挙動は未確認。
  既定（setlocale 無し）では `0x982525` の ASCII 畳み込み経路。

## 次

- stage 2 の face 実装は「最後に一致した `<font face=N>` を文字列末まで保持、
  `</font>` で既定（face 1 = Kingthings_Regular）へ戻す、`<font>`（face 無し）は無変化」
  を仕様にする。**入れ子スタックは作らない**（原作に無い）。
- `tmp/re/v891_af_book_tags_port.md` の #9「`strcmp`（大小区別）」を
  「`_stricmp`（大小無視、0x98262d）」へ訂正する（`<FONT` 3 件が効くため実害あり）。
- 上記「未確認」のうち、ページ分割の前後だけは stage 2 の前に決める必要がある
  （`0x5928a4` の呼び出し元で文字列が分割済みか）。未確定のまま実装すると、
  見開き 2 ページ目以降で face が 0 に戻る可能性がある。
- ini 上書き（`0x65c620`）のキー名は別チケット。既定値で進めて問題ない範囲かは、
  実機の `Data\Fonts\*.fnt` の存在確認で足りる。
