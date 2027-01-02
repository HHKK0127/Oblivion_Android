id: v888
title: v888 AO — ページ分割の契機と高さの積算（book pilot / TileText HTML ページング）
claim: 00577b85 e8 b6 fc ff ff call 0x577840 ; ★ 最終ページへ行追加（ここで高さ判定）
status: confirmed
kind: 確定
targets: 0xb12e08, 0x577B40, 0x5765B0, 0x577840, 0x577A10, 0x577C10, 0x7fffffff, 0x98262d, 0x5772A0, 0x577946, 0x57799c, 0x577b8c
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、PE32 i386、ImageBase `0x400000`、以下 VA）。"}
  - {target: -, status: hypothesis, text: "実行はしていない（静的解析のみ）。`.text` は VA→file `-0x400C00`。"}
  - {target: -, status: hypothesis, text: "0x575B40..0x5763FC ret 8 平文ラッパ（v736 の分割器。0x576200〜0x5763FC はこの末尾）"}
  - {target: -, status: hypothesis, text: "0x5765B0..0x576666 ret 0x10 TextPage ctor B（あふれページ用）"}
  - {target: -, status: hypothesis, text: "0x576F30..0x57711C ret 0x1c CharData ctor"}
  - {target: -, status: hypothesis, text: "0x577120..0x5771B9 ret 4 CharData の寸法計算"}
  - {target: -, status: hypothesis, text: "0x5772A0..0x5773FA ret 8 TextLine へ 1 文字追加（幅折返しはここ）"}
  - {target: -, status: hypothesis, text: "0x577690..0x57770F ret 走り（run）構造体 ctor"}
  - {target: -, status: hypothesis, text: "0x577710..0x577793 ret 0x10 TextLine ctor"}
  - {target: -, status: hypothesis, text: "0x577840..0x577A00 ret 8 ★ ページ確定／改ページ決定"}
  - {target: -, status: hypothesis, text: "0x577A10..0x577A9A ret 0x10 TextPage ctor A（新ページ生成）"}
  - {target: -, status: hypothesis, text: "0x577B40..0x577C0B ret 0xc ★ ページリストへの追記（強制改ページの入口）"}
  - {target: -, status: hypothesis, text: "0x577C10..0x57895D ret 8 HTML ページャ（クラス 1 = '<' のときだけ走る）"}
  - {target: -, status: hypothesis, text: "0x578960..0x578BFB ret 8 ページャの入口。0x577C10 を呼び、失敗時は平文ページャ"}
  - {target: -, status: hypothesis, text: "0x577840 ← 0x577A83（TextPage ctor A の末尾）, 0x577B85（追記関数の「最終ページへ」分岐） 2 件"}
  - {target: -, status: hypothesis, text: "0x577A10 ← 0x577BB6（追記関数の「新ページ」分岐） 1 件"}
  - {target: -, status: hypothesis, text: "0x577B40 ← 0x577E9E, 0x577F20, 0x5783DD（HTML ページャ）, 0x578B3B（平文ページャ） 4 件"}
  - {target: -, status: hypothesis, text: "0x577C10 ← 0x5789B9（0x578960 から） 1 件"}
  - {target: -, status: hypothesis, text: "### 1. 改ページ／同ページの判定は `0x577840` の中（`0x57793B`〜`0x577949`）"}
  - {target: -, status: hypothesis, text: "`edi` はこの関数の `this` = **TextPage**（`0x577864: 8b f9 mov edi,ecx`。"}
  - {target: -, status: hypothesis, text: "呼び出し側 `0x577B7E: 8b 48 08 mov ecx,[eax+8]` で `eax` = リスト末尾ノード、`+8` = そのデータ）。"}
  - {target: -, status: hypothesis, text: "0057793b 8b 43 18 mov eax,dword ptr [ebx+0x18] ; 新行の高さ HL（TextLine+0x18）"}
  - {target: -, status: hypothesis, text: "0057793e 03 47 14 add eax,dword ptr [edi+0x14] ; + ページの積算高さ"}
  - {target: -, status: hypothesis, text: "00577941 8b ef mov ebp,edi"}
  - {target: -, status: hypothesis, text: "00577943 03 43 20 add eax,dword ptr [ebx+0x20] ; + 追加改行分 (n-1)*lineHeight"}
  - {target: -, status: hypothesis, text: "00577946 3b 47 1c cmp eax,dword ptr [edi+0x1c] ; vs wraplimit（book は 680）"}
  - {target: -, status: hypothesis, text: "00577949 7e 51 jle 0x57799c ; <= なら同ページ、> なら改ページ"}
  - {target: -, status: hypothesis, text: "- `jle` 側 `0x57799C` = 同ページ確定:"}
  - {target: -, status: hypothesis, text: "0057799c 8d 44 24 24 lea eax,[esp+0x24]"}
  - {target: -, status: hypothesis, text: "005779a0 50 push eax"}
  - {target: -, status: hypothesis, text: "005779a1 8b cf mov ecx,edi"}
  - {target: -, status: hypothesis, text: "005779a3 e8 78 a4 03 00 call 0x5b1e20 ; page->Add(TextLine*)（NiTList::Add）"}
  - {target: -, status: hypothesis, text: "005779a8 8b 4b 18 mov ecx,[ebx+0x18]"}
  - {target: -, status: hypothesis, text: "005779ab 03 4b 20 add ecx,[ebx+0x20]"}
  - {target: -, status: hypothesis, text: "005779ae 01 4f 14 add dword ptr [edi+0x14],ecx ; ★ 積算: page+0x14 += LineH + extra"}
  - {target: -, status: hypothesis, text: "0057794b 6a 3c push 0x3c"}
  - {target: -, status: hypothesis, text: "0057794d c7 43 20 00 00 00 00 mov dword ptr [ebx+0x20],0 ; 新行の extra を捨てる"}
  - {target: -, status: hypothesis, text: "00577954 e8 a7 a5 e8 ff call 0x401f00 ; operator new(0x3c)"}
  - {target: -, status: hypothesis, text: "0057796c 8b 4f 1c mov ecx,[edi+0x1c] ; wraplimit"}
  - {target: -, status: hypothesis, text: "0057796f 8b 57 18 mov edx,[edi+0x18] ; wrapwidth"}
  - {target: -, status: hypothesis, text: "00577972 51 push ecx"}
  - {target: -, status: hypothesis, text: "00577973 8b 4f 38 mov ecx,[edi+0x38] ; page->0x38 = ページリスト"}
  - {target: -, status: hypothesis, text: "00577976 52 push edx"}
  - {target: -, status: hypothesis, text: "00577977 53 push ebx ; 新行"}
  - {target: -, status: hypothesis, text: "00577978 51 push ecx"}
  - {target: -, status: hypothesis, text: "00577979 8b c8 mov ecx,eax"}
  - {target: -, status: hypothesis, text: "0057797b e8 30 ec ff ff call 0x5765b0 ; TextPage ctor B(this, list, line, wrapwidth, wraplimit)"}
  - {target: -, status: hypothesis, text: "00577980 8b 53 18 mov edx,[ebx+0x18]"}
  - {target: -, status: hypothesis, text: "00577983 89 50 14 mov [eax+0x14],edx ; 新ページ積算 = その行の HL だけ"}
  - {target: -, status: hypothesis, text: "00577986 8b e8 mov ebp,eax"}
  - {target: -, status: hypothesis, text: "00577988 89 43 30 mov [ebx+0x30],eax ; line->0x30 = 所属ページ"}
  - {target: -, status: hypothesis, text: "- 戻り値: `> ` 経路は `ebp`（新ページ）を返し（`0x5779CC: 8b c5 mov eax,ebp`）、`<=` 経路は `0x5779EB: 33 c0 xor eax,eax` で 0。"}
  - {target: -, status: hypothesis, text: "呼び出し元 `0x577B40` はその戻り値を `0x577BC7` 以降で**リストへ append** する"}
  - {target: -, status: hypothesis, text: "（`0x577BF3: 83 46 0c 01 add dword ptr [esi+0xc],1`）。"}
  - {target: -, status: hypothesis, text: "(A) TextLine+0x18 = フォント行高（int）"}
  - {target: -, status: hypothesis, text: "0x577362: 8b 04 95 08 2e b1 00 mov eax,dword ptr [edx*4+0xb12e08] ; edx = CharData+0x00 = フォント番号"}
  - {target: -, status: hypothesis, text: "0x577373: 89 45 18 mov dword ptr [ebp+0x18],eax"}
  - {target: -, status: hypothesis, text: "（同型: 0x577401→0x577411, 0x577534→0x57753B, 0x577545→0x57754E, 0x577572→0x577579,"}
  - {target: -, status: hypothesis, text: "0x577638-0x577641 では token+0x28 との max を取る）"}
  - {target: -, status: hypothesis, text: "(B) TextLine+0x20 = (改行数 n - 1) * TextPage+0x20"}
  - {target: -, status: hypothesis, text: "0x57786c-0x577879: cmp eax,1 / jle / mov ebx,[edi+0x20] / lea ecx,[eax-1] / imul ebx,ecx"}
  - {target: -, status: hypothesis, text: "0x5778c4: 呼び出し（arg3 = ebx）→ 0x577779: 89 56 20 mov [esi+0x20],edx"}
  - {target: -, status: hypothesis, text: "`0xB12E08` は int 配列で、読みは 5 箇所すべて `[idx*4+0xb12e08]`（書き込み命令は 0 件）。"}
  - {target: -, status: hypothesis, text: "ファイル上の実値（`.data` rva `0x712e08`、機械読み）:"}
  - {target: -, status: hypothesis, text: "0xB12E08[0..4] = 35, 35, 30, 60, 60 ; 0xB12E08[5] = 0x00A68A78（ポインタ。表は 5 個で終わる）"}
  - {target: -, status: hypothesis, text: "`TextPage+0x20`（追加改行の 1 行分）は既定 `0x23` = 35 で、行追加のたびにグリフから再計算される:"}
  - {target: -, status: hypothesis, text: "00577a7c c7 46 20 23 00 00 00 mov dword ptr [esi+0x20],0x23 ; ctor A の既定"}
  - {target: -, status: hypothesis, text: "00576639 c7 46 20 23 00 00 00 mov dword ptr [esi+0x20],0x23 ; ctor B の既定"}
  - {target: -, status: hypothesis, text: "0057791d d9 45 28 fld dword ptr [ebp+0x28] ; glyph+0x28"}
  - {target: -, status: hypothesis, text: "00577923 d8 65 34 fsub dword ptr [ebp+0x34] ; - glyph+0x34"}
  - {target: -, status: hypothesis, text: "00577926 8b 50 38 mov edx,[eax+0x38] ; font+0x38（グリフ表）"}
  - {target: -, status: hypothesis, text: "00577929 d8 02 fadd dword ptr [edx] ; + 表の先頭 float"}
  - {target: -, status: hypothesis, text: "0057792b e8 90 af 40 00 call 0x9828c0 ; f2i（切り捨て）"}
  - {target: -, status: hypothesis, text: "00577930 89 47 20 mov dword ptr [edi+0x20],eax ; page+0x20 = 行高"}
  - {target: -, status: hypothesis, text: "`(B)` は「`<br>` 等で n 個ぶん改行が溜まったとき、1 本目の行は `(A)`、残り n-1 本は `page+0x20`」の意味。"}
  - {target: -, status: hypothesis, text: "`user7`(=`0xFB5`) の 32 はこの経路の入力ではない（`0xFCA`/`0xFB5` を読む `0x592390` は本件と無関係、v883）。"}
  - {target: -, status: hypothesis, text: "### 3. 改ページを起こすのは「高さ超過」だけではない — 強制フラグ（`0x577B40`）"}
  - {target: -, status: hypothesis, text: "00577b62 8b f1 mov esi,ecx ; this = NiTList<TextPage*>"}
  - {target: -, status: hypothesis, text: "00577b64 8b 46 0c mov eax,[esi+0xc] ; 既存ページ数"}
  - {target: -, status: hypothesis, text: "00577b67 85 c0 test eax,eax"}
  - {target: -, status: hypothesis, text: "00577b69 74 21 je 0x577b8c ; 0 枚 → 新ページ"}
  - {target: -, status: hypothesis, text: "00577b6b 80 7c 24 24 00 cmp byte ptr [esp+0x24],0 ; ★ 第3引数（強制改ページ byte）"}
  - {target: -, status: hypothesis, text: "00577b70 75 1a jne 0x577b8c ; 非0 → 新ページ"}
  - {target: -, status: hypothesis, text: "00577b72 8b 46 08 mov eax,[esi+8] ; 最終ノード"}
  - {target: -, status: hypothesis, text: "00577b75 8b 4c 24 20 mov ecx,[esp+0x20] ; arg2 = 改行数 n"}
  - {target: -, status: hypothesis, text: "00577b79 8b 54 24 1c mov edx,[esp+0x1c] ; arg1 = CharData*"}
  - {target: -, status: hypothesis, text: "00577b7d 51 push ecx"}
  - {target: -, status: hypothesis, text: "00577b7e 8b 48 08 mov ecx,[eax+8] ; this = 最終ページ"}
  - {target: -, status: hypothesis, text: "00577b81 83 c0 08 add eax,8"}
  - {target: -, status: hypothesis, text: "00577b84 52 push edx"}
  - {target: -, status: hypothesis, text: "00577b85 e8 b6 fc ff ff call 0x577840 ; ★ 最終ページへ行追加（ここで高さ判定）"}
  - {target: -, status: hypothesis, text: "00577b8c 6a 3c push 0x3c"}
  - {target: -, status: hypothesis, text: "00577b8e e8 6d a3 e8 ff call 0x401f00 ; operator new(0x3c)"}
  - {target: -, status: hypothesis, text: "00577bb6 e8 55 fe ff ff call 0x577a10 ; TextPage ctor A"}
  - {target: -, status: hypothesis, text: "### 4. タグ別の「改行数 n」と強制フラグ（HTML ページャ `0x577C10` の中）"}
  - {target: -, status: hypothesis, text: "タグ名は `.rdata` 実読。比較は `0x98262d`（`strcmp` 相当、`push str; push name; call`）。"}
  - {target: -, status: hypothesis, text: "0xA68ADC \"DIV\" 0xA68AD4 \"ALIGN\" 0xA68ACC \"LEFT\" 0xA68AC4 \"CENTER\" 0xA68ABC \"RIGHT\""}
  - {target: -, status: hypothesis, text: "0xA68AB4 \"FONT\" 0xA68AAC \"FACE\" 0xA68AA4 \"COLOR\" 0xA68AA0 \"BR\""}
  - {target: -, status: hypothesis, text: "0xA61EB4 \"P\" 0xA68A9C \"HR\" 0xA68A94 \"/FONT\" 0xA68AF4 \"IMG\" 0xA68AF0 \"SRC\""}
  - {target: -, status: hypothesis, text: "0xA68AE8 \"WIDTH\" 0xA68AE0 \"HEIGHT\""}
  - {target: -, status: hypothesis, text: "**`<div>`（`0x578400`〜`0x57841E`）— 改ページも段組もしない。改行 1 本でしかない。**"}
  - {target: -, status: hypothesis, text: "00578400 3b f3 cmp esi,ebx ; esi = タグ名。NULL なら"}
  - {target: -, status: hypothesis, text: "00578402 0f 84 9c 03 00 00 je 0x5787a4"}
  - {target: -, status: hypothesis, text: "00578408 68 dc 8a a6 00 push 0xa68adc ; \"DIV\""}
  - {target: -, status: hypothesis, text: "0057840d 56 push esi"}
  - {target: -, status: hypothesis, text: "0057840e e8 1a a2 40 00 call 0x98262d"}
  - {target: -, status: hypothesis, text: "00578416 3b c3 cmp eax,ebx"}
  - {target: -, status: hypothesis, text: "00578418 0f 85 99 00 00 00 jne 0x5784b7 ; DIV でなければ次のタグへ"}
  - {target: -, status: hypothesis, text: "0057841e 83 44 24 18 01 add dword ptr [esp+0x18],1 ; ★ n += 1（= <br> と同じ）"}
  - {target: -, status: hypothesis, text: "00578423 3b fb cmp edi,ebx ; 属性名"}
  - {target: -, status: hypothesis, text: "00578425 0f 84 79 03 00 00 je 0x5787a4"}
  - {target: -, status: hypothesis, text: "0057842b 68 d4 8a a6 00 push 0xa68ad4 ; \"ALIGN\""}
  - {target: -, status: hypothesis, text: "0057845f c7 84 24 d4 00 00 00 01 00 00 00 mov [esp+0xd4],1 ; LEFT"}
  - {target: -, status: hypothesis, text: "00578481 c7 84 24 d4 00 00 00 02 00 00 00 mov [esp+0xd4],2 ; CENTER"}
  - {target: -, status: hypothesis, text: "005784a7 c7 84 24 d4 00 00 00 04 00 00 00 mov [esp+0xd4],4 ; RIGHT"}
  - {target: -, status: hypothesis, text: "`<br>` / `<p>` / `<hr>`（`0x5787A4`〜`0x578826`）:"}
  - {target: -, status: hypothesis, text: "005787a4 f6 44 24 14 22 test byte ptr [esp+0x14],0x22 ; クラス（0x574E00 の戻り）"}
  - {target: -, status: hypothesis, text: "005787a9 0f 84 5c f8 ff ff je 0x57800b"}
  - {target: -, status: hypothesis, text: "005787af 39 5c 24 44 cmp dword ptr [esp+0x44],ebx ; タグ名 NULL なら次スパンへ"}
  - {target: -, status: hypothesis, text: "005787b3 0f 84 3f f6 ff ff je 0x577df8"}
  - {target: -, status: hypothesis, text: "005787bd 68 a0 8a a6 00 push 0xa68aa0 ; \"BR\""}
  - {target: -, status: hypothesis, text: "005787c3 e8 65 9e 40 00 call 0x98262d"}
  - {target: -, status: hypothesis, text: "005787cf 83 44 24 18 01 add dword ptr [esp+0x18],1 ; BR: n += 1"}
  - {target: -, status: hypothesis, text: "005787d9 68 b4 1e a6 00 push 0xa61eb4 ; \"P\""}
  - {target: -, status: hypothesis, text: "005787df e8 49 9e 40 00 call 0x98262d"}
  - {target: -, status: hypothesis, text: "005787eb 83 44 24 18 02 add dword ptr [esp+0x18],2 ; P: n += 2"}
  - {target: -, status: hypothesis, text: "005787f5 68 9c 8a a6 00 push 0xa68a9c ; \"HR\""}
  - {target: -, status: hypothesis, text: "005787fb e8 2d 9e 40 00 call 0x98262d"}
  - {target: -, status: hypothesis, text: "00578807 8b 55 0c mov edx,[ebp+0xc] ; edx = S（レイアウト構造体）"}
  - {target: -, status: hypothesis, text: "0057880a 81 7a 20 ff ff ff 7f cmp dword ptr [edx+0x20],0x7fffffff ; S+0x20 = wraplimit"}
  - {target: -, status: hypothesis, text: "00578811 75 0a jne 0x57881d"}
  - {target: -, status: hypothesis, text: "00578813 83 44 24 18 02 add dword ptr [esp+0x18],2 ; 上限なし: HR = 改行 2 本"}
  - {target: -, status: hypothesis, text: "0057881d c6 44 24 34 01 mov byte ptr [esp+0x34],1 ; ★ 強制改ページ"}
  - {target: -, status: hypothesis, text: "00578822 89 5c 24 18 mov dword ptr [esp+0x18],ebx ; n = 0"}
  - {target: -, status: hypothesis, text: "- したがって **強制改ページを立てるのは `<hr>` の 1 箇所だけ**、しかも `S+0x20 != 0x7fffffff` のときだけ。"}
  - {target: -, status: hypothesis, text: "- この byte は `0x577E78`/`0x577F05`/`0x5783B7` で読まれ、追記ごとに `0x577F29`/`0x5783EF: 88 5c 24 34 mov byte [esp+0x34],bl`（bl=0）でクリアされる**1 回限りのフラグ**。"}
  - {target: -, status: hypothesis, text: "- n（改行数）も同じく 1 回限り: 追記ごとに `0x577F25: 89 5c 24 18 mov dword ptr [esp+0x18],ebx` で 0 に戻る。"}
  - {target: -, status: hypothesis, text: "- `0x577DD9`（`c7 00 70 8a a6 00 mov dword ptr [eax],0xa68a70`）は**ページそのものではなく、"}
  - {target: -, status: hypothesis, text: "ページのリスト**（`0x577DB9: 6a 1c push 0x1c` で確保、RTTI `.?AV?$NiTList@PAVTextPage@FontManager@@@@`）。"}
  - {target: -, status: hypothesis, text: "フィールドは `+0x10` = wrapwidth（`0x577DDF` ← S+0x1c）、`+0x14` = wraplimit（`0x577DE2` ← S+0x20）、"}
  - {target: -, status: hypothesis, text: "`+0x18` = pagenum（`0x577DE5` ← S+0x24）。これが `0x577B40` の `this`。"}
  - {target: -, status: hypothesis, text: "- TextPage 本体（0x3c = 60 B）の生成は 2 箇所だけ:"}
  - {target: -, status: hypothesis, text: "0x577B8C..0x577BB6 new(0x3c) → 0x577A10 （初回ページ／強制改ページ時）"}
  - {target: -, status: hypothesis, text: "0x57794B..0x57797B new(0x3c) → 0x5765B0 （高さ超過時。0x577840 の内側）"}
  - {target: -, status: hypothesis, text: "- TextPage のフィールドは確保サイズ 0x3c と一致し、**文字範囲や行範囲を保持する枠は無い**:"}
  - {target: -, status: hypothesis, text: "+0x00 vtable 0xA68A60 = NiTList<TextLine*> +0x04 first +0x08 last +0x0c count"}
  - {target: -, status: hypothesis, text: "+0x10 最終行幅の最大（0x577683 mov [ecx+0x10],eax）"}
  - {target: -, status: hypothesis, text: "+0x14 積算高さ（本件） +0x18 wrapwidth（510）"}
  - {target: -, status: hypothesis, text: "+0x1c wraplimit（680） +0x20 lineHeight（既定 0x23、0x577930 で更新）"}
  - {target: -, status: hypothesis, text: "+0x24..+0x34 フォント番号別カウンタ 5 本（0x5779BF: 83 44 95 24 01 add dword ptr [ebp+edx*4+0x24],1）"}
  - {target: -, status: hypothesis, text: "+0x38 所属ページリスト（0x577A5F: 89 4e 38）"}
  - {target: -, status: hypothesis, text: "TextPage : NiTList<TextLine*> (vtable 0xA68A60)"}
  - {target: -, status: hypothesis, text: "TextLine : NiTList<CharData*> (vtable 0xA68A50、0x577710 が張る)"}
  - {target: -, status: hypothesis, text: "CharData : +0x00 フォント番号（0x576F7A で [0,5] にクランプ）、+0x04 文字バイト、"}
  - {target: -, status: hypothesis, text: "+0x08..0x14 色、+0x24 送り幅、+0x28 行高、+0x2c -ascent、+0x30/+0x34 x 範囲"}
  - {target: -, status: hypothesis, text: "### 6. `0x576200`〜`0x577C10` のうち、`0x57625E` の比較は 680 ではない"}
  - {target: -, status: hypothesis, text: "`0x57624C`〜`0x576271` は `0x575B40`（平文ラッパ）の末尾で、**wraplines の停止**（v736 §7）:"}
  - {target: -, status: hypothesis, text: "0057625e 83 7c 24 5c 00 cmp dword ptr [esp+0x5c],0 ; params+0x14 = wraplines（v736 §7 依拠）"}
  - {target: -, status: hypothesis, text: "00576263 7e 0e jle 0x576273"}
  - {target: -, status: hypothesis, text: "00576265 8b 54 24 5c mov edx,dword ptr [esp+0x5c]"}
  - {target: -, status: hypothesis, text: "00576269 39 54 24 2c cmp dword ptr [esp+0x2c],edx ; 行カウンタ vs wraplines"}
  - {target: -, status: hypothesis, text: "0057626d 7e 04 jle 0x576273"}
  - {target: -, status: hypothesis, text: "0057626f 85 f6 test esi,esi"}
  - {target: -, status: hypothesis, text: "00576271 77 17 ja 0x57628a ; 超過 → trim"}
  - {target: -, status: hypothesis, text: "同じ関数内の別スロットとの対応（自前の esp 追跡。`+0x18` の曖昧さは全体で一様 ±4 のため相対同一性だけを使う）:"}
  - {target: -, status: hypothesis, text: "行カウンタ +0x2c @0x575F5D / 0x576088(+2) / 0x576129 / 0x5761DB / 0x576330(=1)"}
  - {target: -, status: hypothesis, text: "上限 +0x5c @0x57625E / 0x576265 … 0x575C10 が [params+0x14] を格納したスロットと同一"}
  - {target: -, status: hypothesis, text: "book は `<wraplines>` を書かない（v883 §5）ので、`0x592390` 側で `0x7fffffff` に正規化され、"}
  - {target: -, status: hypothesis, text: "**この停止は book では不活性**。680 は `S+0x20` として `TextPage+0x1c` に入り、`0x577946` でだけ比較される。"}
  - {target: -, status: hypothesis, text: "0x577946: 3b 47 1c cmp eax,[edi+0x1c] 0x577949: 7e 51 jle 0x57799c"}
  - {target: -, status: hypothesis, text: "ただし eax = [新行+0x18] + [page+0x14] + [新行+0x20]（0x57793B〜0x577943）、"}
  - {target: -, status: hypothesis, text: "page+0x1c = wraplimit（book は 680）。jle（<=680）で同ページ、fall-through（>680）で改ページ。"}
  - {target: -, status: hypothesis, text: "`HL = *(int*)(0xB12E08 + 4*fontNo)`（実値 `{35,35,30,60,60}`、book は 35）＋"}
  - {target: -, status: hypothesis, text: "`(n-1) * page+0x20`（`page+0x20` は既定 0x23、`0x577930` でグリフから再計算）。"}
  - {target: -, status: hypothesis, text: "積算は同ページ確定時のみ `0x5779AE: add [edi+0x14],ecx`。改ページ時は**新ページの積算を"}
  - {target: -, status: hypothesis, text: "`0x577983: mov [eax+0x14],edx`（edx = 新行の HL）に置き換え、`(n-1)` 分は捨てる**（`0x57794D` で 0 化）。"}
  - {target: -, status: hypothesis, text: "- 条件3（`<div>` の挙動）: **PASS（前提を否定）** — 改ページでも段組でもない。`0x57841E: add dword ptr [esp+0x18],1`"}
  - {target: -, status: hypothesis, text: "で **`<br>` と同じ「改行 1 本」**。`align` 属性だけ `[esp+0xd4]` に 1/2/4（LEFT/CENTER/RIGHT）を置く。"}
  - {target: -, status: hypothesis, text: "改ページを強制できるタグは `<hr>` のみ（`0x57881D`、`S+0x20 != 0x7fffffff` のときだけ）。"}
  - {target: -, status: hypothesis, text: "- 条件5（ページ生成箇所と範囲の印）: **PASS** — `0x577DD9` はページリスト。ページ本体は"}
  - {target: -, status: hypothesis, text: "`0x577B8C→0x577A10`（新規／強制）と `0x57794B→0x5765B0`（高さ超過）の 2 箇所で生成。"}
  - {target: -, status: hypothesis, text: "文字範囲を保持するフィールドは無い（0x3c バイトの全フィールドを列挙、余り無し）。"}
  - {target: -, status: hypothesis, text: "cap = 680 ; wraplimit。0x5789A1..0x5789B4 で「2 未満なら 0x7fffffff」"}
  - {target: -, status: hypothesis, text: "HL[0..4] = {35,35,30,60,60} ; 0xB12E08（book は 35）"}
  - {target: -, status: hypothesis, text: "LPH = 35 ; page+0x20 の既定 0x23。以降は行追加のたびにグリフ高で更新"}
  - {target: -, status: hypothesis, text: "acc = 0 ; page+0x14"}
  - {target: -, status: hypothesis, text: "for 論理行 L in 出現順: ; ← 0x577840 が呼ばれるのは「改行」「強制」「初回」のときだけ"}
  - {target: -, status: hypothesis, text: "**重要な但し書き（実測）**: 幅による折返しで `0x5772A0` が内部生成する TextLine は `page+0x14` を触らない"}
  - {target: -, status: hypothesis, text: "（`0x5765B0`〜`0x579000` の `+0x14` 書き込みは全 16 件で、TextPage 用は 5 件のみ。§陰性対照 1）。"}
  - {target: -, status: hypothesis, text: "### 1. 積算スロット（TextPage+0x14）の変位ヒストグラム — 「grep の取りこぼし」ではないこと"}
  - {target: -, status: hypothesis, text: "`0x5765B0`〜`0x579000` で「メモリ宛先・変位 `+0x14`・mov/add/sub」を機械列挙（capstone detail、dest が mem）:"}
  - {target: -, status: hypothesis, text: "base 別件数: esp=6 esi=5 eax=4 edi=1 合計 16 件（この範囲の +0x14 書き込みは 16 件で全部）"}
  - {target: -, status: hypothesis, text: "005765fd mov [esi+0x14],eax TextPage ctor B: = line+0x1c + line+0x18 ← 積算の初期化"}
  - {target: -, status: hypothesis, text: "00577983 mov [eax+0x14],edx TextPage（改ページ先）: = line+0x18 ← 積算の置換"}
  - {target: -, status: hypothesis, text: "00577992 mov [eax+0x14],edx 同（new 失敗側の見かけ上の経路。eax=0 のまま書く＝MSVC の到達不能形）"}
  - {target: -, status: hypothesis, text: "005779ae add [edi+0x14],ecx TextPage: += line+0x18 + line+0x20 ← 積算の加算"}
  - {target: -, status: hypothesis, text: "00577a62 mov [esi+0x14],eax TextPage ctor A: = 0 ← 積算の初期化"}
  - {target: -, status: hypothesis, text: "00577de2 mov [eax+0x14],edx NiTList<TextPage*>+0x14 = wraplimit（別物）"}
  - {target: -, status: hypothesis, text: "005789ef mov [eax+0x14],edx NiTList<TextPage*>+0x14 = wraplimit（平文側、別物）"}
  - {target: -, status: hypothesis, text: "00576fbc mov [esi+0x14],eax CharData+0x14 = 色成分 float（デコイ）"}
  - {target: -, status: hypothesis, text: "005776d9 mov [esi+0x14],eax run/format 構造体 +0x14 = 色成分 1.0f（デコイ）"}
  - {target: -, status: hypothesis, text: "00577770 mov [esi+0x14],eax TextLine 自身の +0x14 = 0（別オブジェクト。デコイ）"}
  - {target: -, status: hypothesis, text: "00576c07 / 00576f57 / 00577b9c / 00577bbf / 00577cb2 / 0057828f [esp+0x14]（デコイ）"}
  - {target: -, status: hypothesis, text: "- TextPage の積算に触る命令は **5 件だけ**（`0x5765FD` / `0x577983` / `0x577992` / `0x5779AE` / `0x577A62`）、"}
  - {target: -, status: hypothesis, text: "うち加算は `0x5779AE` の 1 件。`0x5772A0`（幅折返し）の範囲 `0x5772A0..0x5773FA` には"}
  - {target: -, status: hypothesis, text: "`+0x14` 書き込みが **0 件** → 「折返し行は積算に寄与しない」は grep 漏れではなく全数列挙の結果。"}
  - {target: -, status: hypothesis, text: "- 変位だけでは足りない証拠: `+0x14` は TextPage（積算）/ TextLine（自前の 0）/ CharData と run（色 float）/"}
  - {target: -, status: hypothesis, text: "素朴な `grep \"+ 0x14\"` では積算の 5 件に到達できない。"}
  - {target: -, status: hypothesis, text: "00577946 3b 47 1c cmp eax,dword ptr [edi+0x1c] ← 唯一の「reg vs [obj+0x1c]」"}
  - {target: -, status: hypothesis, text: "00577949 7e 51 jle 0x57799c"}
  - {target: -, status: hypothesis, text: "- `0x576400`〜`0x579000` の `cmp`/`test` でメモリ変位 `0x14/0x18/0x1c/0x20` を持つものは 17 件。"}
  - {target: -, status: hypothesis, text: "このうち**非ゼロの相手と比べる `+0x1c` は `0x577946` の 1 件だけ**。"}
  - {target: -, status: hypothesis, text: "他は `cmp dword ptr [reg+0x1c],0`（文字列ポインタの NULL 検査、`0x576C86`/`0x577127`/`0x5778DF`/"}
  - {target: -, status: hypothesis, text: "`0x577556`/`0x578F0C` ほか）と、スタック／クラス値（`0x577DAE`/`0x577F32`/`0x578041`/`0x5787A4`）。"}
  - {target: -, status: hypothesis, text: "- **`+0x18`（= wrapwidth 510）を相手にする cmp は 0 件**。横の判定は別スロット:"}
  - {target: -, status: hypothesis, text: "行の幅上限 `0x5772D7: 3b 46 28 cmp eax,dword ptr [esi+0x28]`（TextLine+0x28 ← page+0x18 ← S+0x1c）、"}
  - {target: -, status: hypothesis, text: "平文ラッパ `0x576019: 3b 58 08 cmp ebx,[eax+8]`（ebx = 行幅、`eax` = params、`+8` = wrapwidth）。"}
  - {target: -, status: hypothesis, text: "- 色演算（`<color>` の 255 正規化）は `0x578740 dc f9 fdivr` / `0x57875d d8 f1 fdiv` /"}
  - {target: -, status: hypothesis, text: "`0x578774 da 7c 24 74 fidivrl` の 3 個で、書く先は `0x57878f-0x57879d` の `[esp+0xc8..0xd0]`"}
  - {target: -, status: hypothesis, text: "（色成分）。`page+0x14`/`page+0x1c` には触らない。"}
  - {target: -, status: hypothesis, text: "S+0x20 ← 0x592417 f2i(trait 0xFD5 \"wraplimit\") （v883 §1）"}
  - {target: -, status: hypothesis, text: "0x577DE2 mov [eax+0x14],edx ; ページリスト+0x14（edx = S+0x20、esi = S）"}
  - {target: -, status: hypothesis, text: "0x577BA6 mov ecx,[esi+0x14] ; 追記関数がリスト+0x14 を読む"}
  - {target: -, status: hypothesis, text: "0x577A58 mov [esi+0x1c],edx ; TextPage+0x1c = その値（0x577A10 の arg4）"}
  - {target: -, status: hypothesis, text: "0x577946 cmp eax,[edi+0x1c] ; ★ 縦の判定"}
  - {target: -, status: hypothesis, text: "（横は 0x577DDF mov [eax+0x10],esi → 0x577A51 mov [esi+0x18],ecx → 0x5778BB mov ecx,[edi+0x18] で行へ渡すだけ）"}
  - {target: -, status: hypothesis, text: "- 既知の一致で検算: `0x577DEC` の `[esp+0x4c]`（ページリスト格納）と `0x577E99` の `[esp+0x54]`"}
  - {target: -, status: hypothesis, text: "（`0x577B40` の `this`）が同一スロットになること、`0x577D95` の `[esp+0x58]` と `0x577DF0` の"}
  - {target: -, status: hypothesis, text: "`[esp+0x38]` が同一になることを、自前の esp 追跡が再現した（v884 §3 と独立に一致）。"}
  - {target: -, status: hypothesis, text: "- 注意: `and esp,0xfffffff8` の丸め量は呼び出し元のアラインメントに依存するため絶対値は一様に ±4 不定。"}
  - {target: -, status: hypothesis, text: "- `0xB12E08` の実行時の中身。ファイル上の実値 `{35,35,30,60,60}` を読んだだけで、初期化する命令は"}
  - {target: -, status: hypothesis, text: "`[idx*4+0xb12e08]` の 5 件（すべて読み）以外に見つかっていない。算出元（フォント読込）は未追跡。"}
  - {target: -, status: hypothesis, text: "また `0x576F7A` のクランプは `[0,5]` を許すが表は 5 個（index 5 = `0x00A68A78`）で、index 5 は未検証。"}
  - {target: -, status: hypothesis, text: "- book のフォント番号が 0 か 1 か（`S+0x00 = f2i(0xFD3 - 1.0)` という v884 の記述と XML の 1 の対応）。"}
  - {target: -, status: hypothesis, text: "- 平文ページャ（`0x578960` の `0x578A00` 以降）は `0x577B40` を共有するが、改行の数え方が"}
  - {target: -, status: hypothesis, text: "「改行文字（`esi+0x18`）の連続数」であり、`<p>`/`<div>` に相当する重み付けは無い。"}
  - {target: -, status: hypothesis, text: "HTML 経路と平文経路のどちらに入るかの分岐（`0x577C10` の戻り値 0 の条件）は本レーンで未確定。"}
  - {target: -, status: hypothesis, text: "- `TextPage+0x10`（最終行幅の最大）の初期化命令が見当たらない（`0x577683` の max 書き込みだけ）。"}
  - {target: -, status: hypothesis, text: "- `0x5779BC`〜`0x5779C6` のフォント別カウンタ（`page+0x24+font*4`）が何を数えるか（文字数か行数か）は未確定。"}
  - {target: -, status: hypothesis, text: "3. `0xB12E08` の書き手（フォント読込側）を `0x57xxxx` 帯で追い、`{35,35,30,60,60}` が"}
  - {target: -, status: hypothesis, text: "4. port 側は §判定の port 規則をそのまま入れ、`<hr>` の分岐（`cap != 0x7fffffff`）と"}
値表: claims.tsv#45456-45696, targets.tsv

# v888 AO — ページ分割の契機と高さの積算（book pilot / TileText HTML ページング）

Read-only RE レーン AO。対象 exe: `/home/hirokikogarumai/zword/samples/Oblivion.exe`
（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、7,898,624 B、PE32 i386、ImageBase `0x400000`、以下 VA）。
実行はしていない（静的解析のみ）。`.text` は VA→file `-0x400C00`。
作業用スクリプトは `/tmp/opencode/` に置いた（リポジトリ・app/・rust/・tools/ は無変更）。

---

## 事実

### 0. 関数の切り分け（`ret` で確定）

```text
0x575B40..0x5763FC  ret 8      平文ラッパ（v736 の分割器。0x576200〜0x5763FC はこの末尾）
0x5765B0..0x576666  ret 0x10   TextPage ctor B（あふれページ用）
0x576F30..0x57711C  ret 0x1c   CharData ctor
0x577120..0x5771B9  ret 4      CharData の寸法計算
0x5772A0..0x5773FA  ret 8      TextLine へ 1 文字追加（幅折返しはここ）
0x577690..0x57770F  ret        走り（run）構造体 ctor
0x577710..0x577793  ret 0x10   TextLine ctor
0x577840..0x577A00  ret 8      ★ ページ確定／改ページ決定
0x577A10..0x577A9A  ret 0x10   TextPage ctor A（新ページ生成）
0x577B40..0x577C0B  ret 0xc    ★ ページリストへの追記（強制改ページの入口）
0x577C10..0x57895D  ret 8      HTML ページャ（クラス 1 = '<' のときだけ走る）
0x578960..0x578BFB  ret 8      ページャの入口。0x577C10 を呼び、失敗時は平文ページャ
```

呼び出し関係（E8 全走査、`.text` 153,164 個の E8 を照合）:

```text
0x577840 ← 0x577A83（TextPage ctor A の末尾）, 0x577B85（追記関数の「最終ページへ」分岐）  2 件
0x577A10 ← 0x577BB6（追記関数の「新ページ」分岐）                                          1 件
0x577B40 ← 0x577E9E, 0x577F20, 0x5783DD（HTML ページャ）, 0x578B3B（平文ページャ）          4 件
0x577C10 ← 0x5789B9（0x578960 から）                                                        1 件
```

### 1. 改ページ／同ページの判定は `0x577840` の中（`0x57793B`〜`0x577949`）

`edi` はこの関数の `this` = **TextPage**（`0x577864: 8b f9 mov edi,ecx`。
呼び出し側 `0x577B7E: 8b 48 08 mov ecx,[eax+8]` で `eax` = リスト末尾ノード、`+8` = そのデータ）。

```text
0057793b  8b 43 18   mov  eax,dword ptr [ebx+0x18]   ; 新行の高さ HL（TextLine+0x18）
0057793e  03 47 14   add  eax,dword ptr [edi+0x14]   ; + ページの積算高さ
00577941  8b ef      mov  ebp,edi
00577943  03 43 20   add  eax,dword ptr [ebx+0x20]   ; + 追加改行分 (n-1)*lineHeight
00577946  3b 47 1c   cmp  eax,dword ptr [edi+0x1c]   ; vs wraplimit（book は 680）
00577949  7e 51      jle  0x57799c                   ; <= なら同ページ、> なら改ページ
```

- `jle` 側 `0x57799C` = 同ページ確定:

```text
0057799c  8d 44 24 24   lea  eax,[esp+0x24]
005779a0  50            push eax
005779a1  8b cf         mov  ecx,edi
005779a3  e8 78 a4 03 00 call 0x5b1e20               ; page->Add(TextLine*)（NiTList::Add）
005779a8  8b 4b 18      mov  ecx,[ebx+0x18]
005779ab  03 4b 20      add  ecx,[ebx+0x20]
005779ae  01 4f 14      add  dword ptr [edi+0x14],ecx ; ★ 積算: page+0x14 += LineH + extra
```

- fall-through（`>`）側 = 改ページ。新しい TextPage を確保し、**あふれた行は新ページのものになる**:

```text
0057794b  6a 3c         push 0x3c
0057794d  c7 43 20 00 00 00 00  mov dword ptr [ebx+0x20],0   ; 新行の extra を捨てる
00577954  e8 a7 a5 e8 ff call 0x401f00               ; operator new(0x3c)
0057796c  8b 4f 1c      mov  ecx,[edi+0x1c]           ; wraplimit
0057796f  8b 57 18      mov  edx,[edi+0x18]           ; wrapwidth
00577972  51            push ecx
00577973  8b 4f 38      mov  ecx,[edi+0x38]           ; page->0x38 = ページリスト
00577976  52            push edx
00577977  53            push ebx                      ; 新行
00577978  51            push ecx
00577979  8b c8         mov  ecx,eax
0057797b  e8 30 ec ff ff call 0x5765b0               ; TextPage ctor B(this, list, line, wrapwidth, wraplimit)
00577980  8b 53 18      mov  edx,[ebx+0x18]
00577983  89 50 14      mov  [eax+0x14],edx           ; 新ページ積算 = その行の HL だけ
00577986  8b e8         mov  ebp,eax
00577988  89 43 30      mov  [ebx+0x30],eax           ; line->0x30 = 所属ページ
```

- 戻り値: `> ` 経路は `ebp`（新ページ）を返し（`0x5779CC: 8b c5 mov eax,ebp`）、`<=` 経路は `0x5779EB: 33 c0 xor eax,eax` で 0。
  呼び出し元 `0x577B40` はその戻り値を `0x577BC7` 以降で**リストへ append** する
  （`0x577BF3: 83 46 0c 01 add dword ptr [esi+0xc],1`）。

### 2. 1 行あたりに積む高さ（値と出所）

積算に使う値は 2 つ。

```text
(A) TextLine+0x18  = フォント行高（int）
    0x577362: 8b 04 95 08 2e b1 00   mov eax,dword ptr [edx*4+0xb12e08]   ; edx = CharData+0x00 = フォント番号
    0x577373: 89 45 18               mov dword ptr [ebp+0x18],eax
    （同型: 0x577401→0x577411, 0x577534→0x57753B, 0x577545→0x57754E, 0x577572→0x577579,
      0x577638-0x577641 では token+0x28 との max を取る）
(B) TextLine+0x20  = (改行数 n - 1) * TextPage+0x20
    0x57786c-0x577879:  cmp eax,1 / jle / mov ebx,[edi+0x20] / lea ecx,[eax-1] / imul ebx,ecx
    0x5778c4: 呼び出し（arg3 = ebx）→ 0x577779: 89 56 20 mov [esi+0x20],edx
```

`0xB12E08` は int 配列で、読みは 5 箇所すべて `[idx*4+0xb12e08]`（書き込み命令は 0 件）。
ファイル上の実値（`.data` rva `0x712e08`、機械読み）:

```text
0xB12E08[0..4] = 35, 35, 30, 60, 60        ; 0xB12E08[5] = 0x00A68A78（ポインタ。表は 5 個で終わる）
```

`TextPage+0x20`（追加改行の 1 行分）は既定 `0x23` = 35 で、行追加のたびにグリフから再計算される:

```text
00577a7c  c7 46 20 23 00 00 00  mov dword ptr [esi+0x20],0x23   ; ctor A の既定
00576639  c7 46 20 23 00 00 00  mov dword ptr [esi+0x20],0x23   ; ctor B の既定
0057791d  d9 45 28               fld  dword ptr [ebp+0x28]       ; glyph+0x28
00577923  d8 65 34               fsub dword ptr [ebp+0x34]       ; - glyph+0x34
00577926  8b 50 38               mov  edx,[eax+0x38]             ; font+0x38（グリフ表）
00577929  d8 02                  fadd dword ptr [edx]            ; + 表の先頭 float
0057792b  e8 90 af 40 00         call 0x9828c0                   ; f2i（切り捨て）
00577930  89 47 20               mov  dword ptr [edi+0x20],eax   ; page+0x20 = 行高
```

`(B)` は「`<br>` 等で n 個ぶん改行が溜まったとき、1 本目の行は `(A)`、残り n-1 本は `page+0x20`」の意味。
book のフォント（`book_menu.xml` の `<font>` = `BookMenu.user5` = 1、v883 §5）では `(A)` = **35**。
`user7`(=`0xFB5`) の 32 はこの経路の入力ではない（`0xFCA`/`0xFB5` を読む `0x592390` は本件と無関係、v883）。

### 3. 改ページを起こすのは「高さ超過」だけではない — 強制フラグ（`0x577B40`）

```text
00577b62  8b f1        mov  esi,ecx                 ; this = NiTList<TextPage*>
00577b64  8b 46 0c     mov  eax,[esi+0xc]           ; 既存ページ数
00577b67  85 c0        test eax,eax
00577b69  74 21        je   0x577b8c                ; 0 枚 → 新ページ
00577b6b  80 7c 24 24 00 cmp byte ptr [esp+0x24],0  ; ★ 第3引数（強制改ページ byte）
00577b70  75 1a        jne  0x577b8c                ; 非0 → 新ページ
00577b72  8b 46 08     mov  eax,[esi+8]             ; 最終ノード
00577b75  8b 4c 24 20  mov  ecx,[esp+0x20]           ; arg2 = 改行数 n
00577b79  8b 54 24 1c  mov  edx,[esp+0x1c]           ; arg1 = CharData*
00577b7d  51           push ecx
00577b7e  8b 48 08     mov  ecx,[eax+8]             ; this = 最終ページ
00577b81  83 c0 08     add  eax,8
00577b84  52           push edx
00577b85  e8 b6 fc ff ff call 0x577840              ; ★ 最終ページへ行追加（ここで高さ判定）
00577b8c  6a 3c        push 0x3c
00577b8e  e8 6d a3 e8 ff call 0x401f00              ; operator new(0x3c)
00577bb6  e8 55 fe ff ff call 0x577a10              ; TextPage ctor A
```

### 4. タグ別の「改行数 n」と強制フラグ（HTML ページャ `0x577C10` の中）

タグ名は `.rdata` 実読。比較は `0x98262d`（`strcmp` 相当、`push str; push name; call`）。

```text
0xA68ADC "DIV"   0xA68AD4 "ALIGN"  0xA68ACC "LEFT"  0xA68AC4 "CENTER"  0xA68ABC "RIGHT"
0xA68AB4 "FONT"  0xA68AAC "FACE"   0xA68AA4 "COLOR" 0xA68AA0 "BR"
0xA61EB4 "P"     0xA68A9C "HR"     0xA68A94 "/FONT"  0xA68AF4 "IMG" 0xA68AF0 "SRC"
0xA68AE8 "WIDTH" 0xA68AE0 "HEIGHT"
```

**`<div>`（`0x578400`〜`0x57841E`）— 改ページも段組もしない。改行 1 本でしかない。**

```text
00578400  3b f3           cmp  esi,ebx              ; esi = タグ名。NULL なら
00578402  0f 84 9c 03 00 00 je  0x5787a4
00578408  68 dc 8a a6 00  push 0xa68adc            ; "DIV"
0057840d  56              push esi
0057840e  e8 1a a2 40 00  call 0x98262d
00578416  3b c3           cmp  eax,ebx
00578418  0f 85 99 00 00 00 jne 0x5784b7            ; DIV でなければ次のタグへ
0057841e  83 44 24 18 01  add  dword ptr [esp+0x18],1   ; ★ n += 1（= <br> と同じ）
00578423  3b fb           cmp  edi,ebx              ; 属性名
00578425  0f 84 79 03 00 00 je  0x5787a4
0057842b  68 d4 8a a6 00  push 0xa68ad4            ; "ALIGN"
...
0057845f  c7 84 24 d4 00 00 00 01 00 00 00  mov [esp+0xd4],1  ; LEFT
00578481  c7 84 24 d4 00 00 00 02 00 00 00  mov [esp+0xd4],2  ; CENTER
005784a7  c7 84 24 d4 00 00 00 04 00 00 00  mov [esp+0xd4],4  ; RIGHT
```

`<br>` / `<p>` / `<hr>`（`0x5787A4`〜`0x578826`）:

```text
005787a4  f6 44 24 14 22     test byte ptr [esp+0x14],0x22   ; クラス（0x574E00 の戻り）
005787a9  0f 84 5c f8 ff ff  je   0x57800b
005787af  39 5c 24 44        cmp  dword ptr [esp+0x44],ebx   ; タグ名 NULL なら次スパンへ
005787b3  0f 84 3f f6 ff ff  je   0x577df8
005787bd  68 a0 8a a6 00     push 0xa68aa0                   ; "BR"
005787c3  e8 65 9e 40 00     call 0x98262d
005787cf  83 44 24 18 01     add  dword ptr [esp+0x18],1     ; BR: n += 1
005787d9  68 b4 1e a6 00     push 0xa61eb4                   ; "P"
005787df  e8 49 9e 40 00     call 0x98262d
005787eb  83 44 24 18 02     add  dword ptr [esp+0x18],2     ; P:  n += 2
005787f5  68 9c 8a a6 00     push 0xa68a9c                   ; "HR"
005787fb  e8 2d 9e 40 00     call 0x98262d
00578807  8b 55 0c           mov  edx,[ebp+0xc]              ; edx = S（レイアウト構造体）
0057880a  81 7a 20 ff ff ff 7f cmp dword ptr [edx+0x20],0x7fffffff  ; S+0x20 = wraplimit
00578811  75 0a              jne  0x57881d
00578813  83 44 24 18 02     add  dword ptr [esp+0x18],2     ; 上限なし: HR = 改行 2 本
0057881d  c6 44 24 34 01     mov  byte ptr [esp+0x34],1      ; ★ 強制改ページ
00578822  89 5c 24 18        mov  dword ptr [esp+0x18],ebx   ; n = 0
```

- したがって **強制改ページを立てるのは `<hr>` の 1 箇所だけ**、しかも `S+0x20 != 0x7fffffff` のときだけ。
- この byte は `0x577E78`/`0x577F05`/`0x5783B7` で読まれ、追記ごとに `0x577F29`/`0x5783EF: 88 5c 24 34 mov byte [esp+0x34],bl`（bl=0）でクリアされる**1 回限りのフラグ**。
- n（改行数）も同じく 1 回限り: 追記ごとに `0x577F25: 89 5c 24 18 mov dword ptr [esp+0x18],ebx` で 0 に戻る。
  したがって **`<br>`/`<p>`/`<div>` は「直後に文字が来たときだけ」効く**（末尾の `<br>` は高さに寄与しない）。

### 5. ページオブジェクトの生成箇所と、ページが持つ「範囲」

- `0x577DD9`（`c7 00 70 8a a6 00 mov dword ptr [eax],0xa68a70`）は**ページそのものではなく、
  ページのリスト**（`0x577DB9: 6a 1c push 0x1c` で確保、RTTI `.?AV?$NiTList@PAVTextPage@FontManager@@@@`）。
  フィールドは `+0x10` = wrapwidth（`0x577DDF` ← S+0x1c）、`+0x14` = wraplimit（`0x577DE2` ← S+0x20）、
  `+0x18` = pagenum（`0x577DE5` ← S+0x24）。これが `0x577B40` の `this`。
- TextPage 本体（0x3c = 60 B）の生成は 2 箇所だけ:

```text
0x577B8C..0x577BB6  new(0x3c) → 0x577A10  （初回ページ／強制改ページ時）
0x57794B..0x57797B  new(0x3c) → 0x5765B0  （高さ超過時。0x577840 の内側）
```

- TextPage のフィールドは確保サイズ 0x3c と一致し、**文字範囲や行範囲を保持する枠は無い**:

```text
+0x00 vtable 0xA68A60 = NiTList<TextLine*>   +0x04 first  +0x08 last  +0x0c count
+0x10 最終行幅の最大（0x577683 mov [ecx+0x10],eax）
+0x14 積算高さ（本件）                        +0x18 wrapwidth（510）
+0x1c wraplimit（680）                        +0x20 lineHeight（既定 0x23、0x577930 で更新）
+0x24..+0x34 フォント番号別カウンタ 5 本（0x5779BF: 83 44 95 24 01 add dword ptr [ebp+edx*4+0x24],1）
+0x38 所属ページリスト（0x577A5F: 89 4e 38）
```

- ページの中身は次の二段リストで、**順序がそのまま文字の並び**。範囲インデックスは持たない:

```text
TextPage : NiTList<TextLine*>   (vtable 0xA68A60)
TextLine : NiTList<CharData*>   (vtable 0xA68A50、0x577710 が張る)
CharData : +0x00 フォント番号（0x576F7A で [0,5] にクランプ）、+0x04 文字バイト、
           +0x08..0x14 色、+0x24 送り幅、+0x28 行高、+0x2c -ascent、+0x30/+0x34 x 範囲
```

### 6. `0x576200`〜`0x577C10` のうち、`0x57625E` の比較は 680 ではない

`0x57624C`〜`0x576271` は `0x575B40`（平文ラッパ）の末尾で、**wraplines の停止**（v736 §7）:

```text
0057625e  83 7c 24 5c 00   cmp  dword ptr [esp+0x5c],0        ; params+0x14 = wraplines（v736 §7 依拠）
00576263  7e 0e            jle  0x576273
00576265  8b 54 24 5c      mov  edx,dword ptr [esp+0x5c]
00576269  39 54 24 2c      cmp  dword ptr [esp+0x2c],edx      ; 行カウンタ vs wraplines
0057626d  7e 04            jle  0x576273
0057626f  85 f6            test esi,esi
00576271  77 17            ja   0x57628a                    ; 超過 → trim
```

同じ関数内の別スロットとの対応（自前の esp 追跡。`+0x18` の曖昧さは全体で一様 ±4 のため相対同一性だけを使う）:

```text
行カウンタ  +0x2c @0x575F5D / 0x576088(+2) / 0x576129 / 0x5761DB / 0x576330(=1)
上限        +0x5c @0x57625E / 0x576265  … 0x575C10 が [params+0x14] を格納したスロットと同一
```

book は `<wraplines>` を書かない（v883 §5）ので、`0x592390` 側で `0x7fffffff` に正規化され、
**この停止は book では不活性**。680 は `S+0x20` として `TextPage+0x1c` に入り、`0x577946` でだけ比較される。

---

## 判定

**ページ開始条件（実命令 1 行）**

```text
0x577946: 3b 47 1c  cmp eax,[edi+0x1c]   0x577949: 7e 51  jle 0x57799c
    ただし eax = [新行+0x18] + [page+0x14] + [新行+0x20]（0x57793B〜0x577943）、
    page+0x1c = wraplimit（book は 680）。jle（<=680）で同ページ、fall-through（>680）で改ページ。
```

- 条件1（改ページ条件を実命令で 1 行）: **PASS** — 上記。比較は**加算前**、境界は**厳密 `>`**（`<=` は同ページ）。
- 条件2（積算する値と出所）: **PASS** — 1 行あたり
  `HL = *(int*)(0xB12E08 + 4*fontNo)`（実値 `{35,35,30,60,60}`、book は 35）＋
  `(n-1) * page+0x20`（`page+0x20` は既定 0x23、`0x577930` でグリフから再計算）。
  積算は同ページ確定時のみ `0x5779AE: add [edi+0x14],ecx`。改ページ時は**新ページの積算を
  `0x577983: mov [eax+0x14],edx`（edx = 新行の HL）に置き換え、`(n-1)` 分は捨てる**（`0x57794D` で 0 化）。
- 条件3（`<div>` の挙動）: **PASS（前提を否定）** — 改ページでも段組でもない。`0x57841E: add dword ptr [esp+0x18],1`
  で **`<br>` と同じ「改行 1 本」**。`align` 属性だけ `[esp+0xd4]` に 1/2/4（LEFT/CENTER/RIGHT）を置く。
- 条件4（`<p>`/`<br>` が行数以外に効くか）: **PASS（効かない）** — 両者とも改行数 n を増やすだけで、
  高さ判定にも強制フラグにも触らない。効くのは次の CharData が来たときの `(n-1)*lineHeight`。
  改ページを強制できるタグは `<hr>` のみ（`0x57881D`、`S+0x20 != 0x7fffffff` のときだけ）。
- 条件5（ページ生成箇所と範囲の印）: **PASS** — `0x577DD9` はページリスト。ページ本体は
  `0x577B8C→0x577A10`（新規／強制）と `0x57794B→0x5765B0`（高さ超過）の 2 箇所で生成。
  文字範囲を保持するフィールドは無い（0x3c バイトの全フィールドを列挙、余り無し）。

**port 規則（命令から書ける形）**

```text
cap = 680                       ; wraplimit。0x5789A1..0x5789B4 で「2 未満なら 0x7fffffff」
HL[0..4] = {35,35,30,60,60}     ; 0xB12E08（book は 35）
LPH      = 35                   ; page+0x20 の既定 0x23。以降は行追加のたびにグリフ高で更新

acc = 0                          ; page+0x14
page = 0
for 論理行 L in 出現順:           ; ← 0x577840 が呼ばれるのは「改行」「強制」「初回」のときだけ
    n  = L に先行する改行数（初回 = 0、<br>/<div> = +1、<p> = +2、<hr> = 強制）
    h  = HL[font(L)] + max(n-1,0)*LPH
    if acc + h > cap:            ; 厳密 >。加算前に判定
        page += 1; acc = HL[font(L)]   ; (n-1) 分は捨てる
    else:
        acc += h
    L を page に置く
強制（<hr> かつ cap 有効）: 次の L で無条件に page += 1、acc = HL[font(L)]
```

**重要な但し書き（実測）**: 幅による折返しで `0x5772A0` が内部生成する TextLine は `page+0x14` を触らない
（`0x5765B0`〜`0x579000` の `+0x14` 書き込みは全 16 件で、TextPage 用は 5 件のみ。§陰性対照 1）。
つまり **680 の判定は「論理行（改行で始まる行）」だけで積まれ、同じ論理行が幅で 2 行に割れても 2 行分にはならない**。
原典の book 本文は 1 印刷行 = 1 改行で書かれているため殆どの場合一致するが、
**port が「折返し後の全行」で積むと原作より早く改ページする**。この差は未確認（§未確認）。

---

## 陰性対照

### 1. 積算スロット（TextPage+0x14）の変位ヒストグラム — 「grep の取りこぼし」ではないこと

`0x5765B0`〜`0x579000` で「メモリ宛先・変位 `+0x14`・mov/add/sub」を機械列挙（capstone detail、dest が mem）:

```text
base 別件数: esp=6  esi=5  eax=4  edi=1   合計 16 件（この範囲の +0x14 書き込みは 16 件で全部）
```

16 件の内訳（クラスは vtable / 呼び出し文脈で判定）:

```text
005765fd  mov [esi+0x14],eax   TextPage ctor B: = line+0x1c + line+0x18   ← 積算の初期化
00577983  mov [eax+0x14],edx   TextPage（改ページ先）: = line+0x18          ← 積算の置換
00577992  mov [eax+0x14],edx   同（new 失敗側の見かけ上の経路。eax=0 のまま書く＝MSVC の到達不能形）
005779ae  add [edi+0x14],ecx   TextPage: += line+0x18 + line+0x20            ← 積算の加算
00577a62  mov [esi+0x14],eax   TextPage ctor A: = 0                         ← 積算の初期化
00577de2  mov [eax+0x14],edx   NiTList<TextPage*>+0x14 = wraplimit（別物）
005789ef  mov [eax+0x14],edx   NiTList<TextPage*>+0x14 = wraplimit（平文側、別物）
00576fbc  mov [esi+0x14],eax   CharData+0x14 = 色成分 float（デコイ）
005776d9  mov [esi+0x14],eax   run/format 構造体 +0x14 = 色成分 1.0f（デコイ）
00577770  mov [esi+0x14],eax   TextLine 自身の +0x14 = 0（別オブジェクト。デコイ）
00576c07 / 00576f57 / 00577b9c / 00577bbf / 00577cb2 / 0057828f   [esp+0x14]（デコイ）
```

- TextPage の積算に触る命令は **5 件だけ**（`0x5765FD` / `0x577983` / `0x577992` / `0x5779AE` / `0x577A62`）、
  うち加算は `0x5779AE` の 1 件。`0x5772A0`（幅折返し）の範囲 `0x5772A0..0x5773FA` には
  `+0x14` 書き込みが **0 件** → 「折返し行は積算に寄与しない」は grep 漏れではなく全数列挙の結果。
- 変位だけでは足りない証拠: `+0x14` は TextPage（積算）/ TextLine（自前の 0）/ CharData と run（色 float）/
  NiTList<TextPage*>（wraplimit）の 5 種類のオブジェクトに現れる。16 件のうち 9 件がデコイで、
  素朴な `grep "+ 0x14"` では積算の 5 件に到達できない。

### 2. 680 の比較が「縦」であること（横・色ではない）

```text
00577946  3b 47 1c   cmp eax,dword ptr [edi+0x1c]    ← 唯一の「reg vs [obj+0x1c]」
00577949  7e 51      jle 0x57799c
```

- `0x576400`〜`0x579000` の `cmp`/`test` でメモリ変位 `0x14/0x18/0x1c/0x20` を持つものは 17 件。
  このうち**非ゼロの相手と比べる `+0x1c` は `0x577946` の 1 件だけ**。
  他は `cmp dword ptr [reg+0x1c],0`（文字列ポインタの NULL 検査、`0x576C86`/`0x577127`/`0x5778DF`/
  `0x577556`/`0x578F0C` ほか）と、スタック／クラス値（`0x577DAE`/`0x577F32`/`0x578041`/`0x5787A4`）。
- **`+0x18`（= wrapwidth 510）を相手にする cmp は 0 件**。横の判定は別スロット:
  行の幅上限 `0x5772D7: 3b 46 28 cmp eax,dword ptr [esi+0x28]`（TextLine+0x28 ← page+0x18 ← S+0x1c）、
  平文ラッパ `0x576019: 3b 58 08 cmp ebx,[eax+8]`（ebx = 行幅、`eax` = params、`+8` = wrapwidth）。
- 色演算（`<color>` の 255 正規化）は `0x578740 dc f9 fdivr` / `0x57875d d8 f1 fdiv` /
  `0x578774 da 7c 24 74 fidivrl` の 3 個で、書く先は `0x57878f-0x57879d` の `[esp+0xc8..0xd0]`
  （色成分）。`page+0x14`/`page+0x1c` には触らない。
- 680 の来歴（値の連鎖、すべて命令で確認）:

```text
S+0x20  ← 0x592417 f2i(trait 0xFD5 "wraplimit")   （v883 §1）
0x577DE2  mov [eax+0x14],edx   ; ページリスト+0x14（edx = S+0x20、esi = S）
0x577BA6  mov ecx,[esi+0x14]   ; 追記関数がリスト+0x14 を読む
0x577A58  mov [esi+0x1c],edx   ; TextPage+0x1c = その値（0x577A10 の arg4）
0x577946  cmp eax,[edi+0x1c]   ; ★ 縦の判定
（横は 0x577DDF mov [eax+0x10],esi → 0x577A51 mov [esi+0x18],ecx → 0x5778BB mov ecx,[edi+0x18] で行へ渡すだけ）
```

### 3. 追跡器そのものの陰性対照（スロット同定が当てずっぽうでないこと）

- 既知の一致で検算: `0x577DEC` の `[esp+0x4c]`（ページリスト格納）と `0x577E99` の `[esp+0x54]`
  （`0x577B40` の `this`）が同一スロットになること、`0x577D95` の `[esp+0x58]` と `0x577DF0` の
  `[esp+0x38]` が同一になることを、自前の esp 追跡が再現した（v884 §3 と独立に一致）。
- 校正の効き目: 呼び出し先の `ret imm` を無視して積むと競合 22 件、`ret imm` を与えると 1 件まで落ちる。
  → スロット番号は「ツールが何でも同じ数に見せている」わけではない。
- 注意: `and esp,0xfffffff8` の丸め量は呼び出し元のアラインメントに依存するため絶対値は一様に ±4 不定。
  本稿では**相対同一性のみ**を使い、絶対値を断定しない（`E-252` 等は相対ラベル）。

---

## 未確認

- `0xB12E08` の実行時の中身。ファイル上の実値 `{35,35,30,60,60}` を読んだだけで、初期化する命令は
  `[idx*4+0xb12e08]` の 5 件（すべて読み）以外に見つかっていない。算出元（フォント読込）は未追跡。
  また `0x576F7A` のクランプは `[0,5]` を許すが表は 5 個（index 5 = `0x00A68A78`）で、index 5 は未検証。
- book のフォント番号が 0 か 1 か（`S+0x00 = f2i(0xFD3 - 1.0)` という v884 の記述と XML の 1 の対応）。
  ただし `HL[0]=HL[1]=35` なので本件の数値は変わらない。
- 「幅折返し行が高さに寄与しない」ことの実機確認。命令の全数列挙では 0 件だが、
  実機で 1 ページの行数が `19`（35×19=665 ≤ 680、35×20=700 > 680）になるかは未観測。
  `user7=32` を採ると 21 行になるので、行数の実測でどちらかは切れる。
- 平文ページャ（`0x578960` の `0x578A00` 以降）は `0x577B40` を共有するが、改行の数え方が
  「改行文字（`esi+0x18`）の連続数」であり、`<p>`/`<div>` に相当する重み付けは無い。
  HTML 経路と平文経路のどちらに入るかの分岐（`0x577C10` の戻り値 0 の条件）は本レーンで未確定。
- `TextPage+0x10`（最終行幅の最大）の初期化命令が見当たらない（`0x577683` の max 書き込みだけ）。
  未初期化か別経路の初期化かは未確定。
- `0x5779BC`〜`0x5779C6` のフォント別カウンタ（`page+0x24+font*4`）が何を数えるか（文字数か行数か）は未確定。
- 実機／エミュレータでの pagecount 観測は無し（静的解析のみ）。

## 次

1. 実機で book 1 冊の 1 ページ目・2 ページ目の行数を数え、19 行（HL=35）か 21 行（user7=32 由来）かを切る。
   ここが決まれば「積算に使う行高」の port 定数が確定する。
2. 幅で折り返す長い段落を 1 つ含む書物で、ページ送り位置が「論理行 19 本」で起きるかを画素で確認する
   （折返し行を数えない、という本稿の結論の反証条件）。
3. `0xB12E08` の書き手（フォント読込側）を `0x57xxxx` 帯で追い、`{35,35,30,60,60}` が
   「フォント行高」であることを実行時相当の根拠で固定する。
4. port 側は §判定の port 規則をそのまま入れ、`<hr>` の分岐（`cap != 0x7fffffff`）と
   「2 未満の cap は無制限」を同時に実装する。

## 追記（2026-12-24, v1038 / #270）

- 次 1 の二分（19 行 = HL 35 か 21 行 = user7 32 か）は **user7 32 が未消費**で決着。
  `book_menu.xml:22` の BookMenu root `user7`(0xFB5) を読む XML 参照・命令は 0 件（v1038 §1）。
  HL は `0xB12E08[font]`（book=35）+ `[line+0x20]`。`[確定(命令)]`＋`[確定(XML)]`。
