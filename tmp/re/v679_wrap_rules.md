id: v679
title: v679 裁定書 — 折返しの分割規則（wrapwidth 0xFD4 / #218）
claim: 依頼: R6b（採番 v679）。前裁定 tmp/re/v667_wrap_break_rule.md（幅 425 の確定、折返し境界 = params+8）。
status: confirmed
kind: 裁定
targets: 0x575B84, 0x7fffffff, 0xFD4, 0xFD6, 0x57613f, 0xFD5, 0x575B89, 0x57625E, 0x57628a, 0x576019, 0x576176, 0x57617a
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0xFD4, status: hypothesis, text: "# v679 裁定書 — 折返しの分割規則（wrapwidth 0xFD4 / #218）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、image base `0x400000`、`.text` vaddr `0x1000`）`[命令]`。"}
  - {target: 00592390, status: hypothesis, text: "| `D:\\re\\v679_probe3.py` | `D:\\re\\out\\v679_03.txt` | `FUN_00592390` の trait 読出（`0xFD1/FD3/FD4/FD5/FD6/FD7`） |"}
  - {target: 00575b40, status: hypothesis, text: "- 折返し本体 = `FUN_00575b40`（`0x575B40..0x5763F7`）。"}
  - {target: 0x575B40, status: hypothesis, text: "- `callers_of(0x575B40)` = `0x576724` の **1 件のみ**（`v679_01.txt` 行 3）。呼出元は layout `FUN_00576670`（`0x576670..0x576A17`）。"}
  - {target: 0x576670, status: hypothesis, text: "- `callers_of(0x576670)` = `0x592714` の **1 件のみ**（`v679_01.txt` 行 4）。呼出元は text tile layout `FUN_00592390`。"}
  - {target: 0x575ED0, status: hypothesis, text: "- 文字走査ループは `0x575ED0`（`v679_01.txt` 行 291 以降）。1 codepoint ずつ `[esp+0x44]`（= index）で読み、`0x575EDB test al,al; je` で終端。"}
  - {target: 0x575FD4, status: hypothesis, text: "- **グリフ幅の積算**: `0x575FD4 fld [eax+0x30]; 0x575FD7 fadd [eax+0x24]; 0x575FDA call 0x9828c0(ftol); 0x575FDF add ebx,eax`。`eax` = `font + char*56 + 0x128`（`0x575FB3..0x575FCD`）。→ 1 文字幅 = font glyph `[+0x30]+[+0x24]`。"}
  - {target: 0x20, status: hypothesis, text: "- **空白 `0x20`**（`0x575FE1 cmp byte [esp+0x12],0x20`）:"}
  - {target: 0x575FE8, status: hypothesis, text: "- `0x575FE8 mov ecx,ebx; 0x575FEA sub ecx,eax; 0x575FEC mov [esp+0x4c],ecx`（空白**前**の幅）"}
  - {target: 0x575FF0, status: hypothesis, text: "- `0x575FF0 mov [esp+0x58],ebx`（空白**後**の幅）"}
  - {target: 0x575FF4, status: hypothesis, text: "- `0x575FF4 mov byte [esp+0x13],0`（**ハイフンフラグ OFF**）"}
  - {target: 0x575FF9, status: hypothesis, text: "- `0x575FF9 jmp 0x576011`"}
  - {target: 0x7E, status: hypothesis, text: "- **ソフトハイフン `~` `0x7E`**（`0x575FFB cmp byte [esp+0x12],0x7e`）:"}
  - {target: 0x576002, status: hypothesis, text: "- `0x576002 mov [esp+0x4c],ebx`（候補幅 = 現在幅）"}
  - {target: 0x576006, status: hypothesis, text: "- `0x576006 mov [esp+0x58],ebx`"}
  - {target: 0x57600A, status: hypothesis, text: "- `0x57600A mov byte [esp+0x13],1`（**ハイフンフラグ ON**）"}
  - {target: 0x57600F, status: hypothesis, text: "- `0x57600F sub ebx,eax`（`~` の字幅を戻す）"}
  - {target: 0x576011, status: hypothesis, text: "- **候補位置の記憶**（空白・`~` 共通で到達）: `0x576011 mov [esp+0x3c],esi`。`esi` = 出力バッファ長（その文字を置く位置）。→ **改行候補は「最後に現れた空白または `~`」。種別の優先度ではなく、位置が後勝ち**。ハイフンフラグが「その最後の候補が `~` か」を表す。"}
  - {target: 0x576015, status: hypothesis, text: "- **閾値**（`0x576015 mov eax,[esp+0x1c]` = params）: `0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`。→ **`幅 > 上限` のときだけ折る（`jle` = 排他、== では折らない）**。上限 = `params+8`（v667 追補 3 で `= ftol(0xFD4)` = 生 wrapwidth = race_name は 425）。"}
  - {target: 0x576022, status: hypothesis, text: "- **折返し有無の分岐**: `0x576022 mov eax,[esp+0x3c]; 0x576026 test eax,eax; 0x576028 je 0x57613f`。"}
  - {target: 0x3c, status: hypothesis, text: "- `[esp+0x3c] != 0`（候補あり）: `0x57602E cmp byte [esp+0x13],0; 0x576033 je 0x5760d9`。"}
  - {target: 0x576075, status: hypothesis, text: "- ハイフン ON（`~` 候補）: `0x576075 mov byte [ebp+1],0xa; 0x576079 mov byte [ebp],0x2d` → **`\"-\\n\"`**。"}
  - {target: 0x5760EB, status: hypothesis, text: "- ハイフン OFF（空白候補）: `0x5760EB mov byte [edi+eax],cl`（`cl` = break_char = `params+0x1c`）→ **空白を改行文字で置換**。"}
  - {target: 0x3c, status: hypothesis, text: "- `[esp+0x3c] == 0`（候補なし）: `0x57613f` 経路（§2）。"}
  - {target: 0x57613f, status: hypothesis, text: "- 候補が 1 つも無い（行頭から空白も `~` も無い = 1 語が幅超過）とき `0x57613f` に落ちる。"}
  - {target: 0x576176, status: hypothesis, text: "- `0x576176 mov byte [esi+edi],0xa; 0x57617a mov byte [esi+edi-1],0x2d` → **現在位置に `\"-\"` と `\"\\n\"` を挿入（文字分割＋ハイフン）**。`0x57616e/0x576172` が後続 2 文字を退避（memmove）。"}
  - {target: 005768c4, status: hypothesis, text: "005768c4 fld   dword ptr [esp + 0x38]   ; 現在 y"}
  - {target: 005768c8, status: hypothesis, text: "005768c8 mov   edx, dword ptr [edi + 0x38]  ; font オブジェクト"}
  - {target: 005768cb, status: hypothesis, text: "005768cb fild  dword ptr [esp + 0x7c]   ; 6 or 0"}
  - {target: 005768cf, status: hypothesis, text: "005768cf fadd  dword ptr [edx]          ; + font glyph table[0]（行高）"}
  - {target: 005768d1, status: hypothesis, text: "005768d1 fsubp st(1)                    ; y -= (行高 + [esp+0x7c])"}
  - {target: 005768d3, status: hypothesis, text: "005768d3 fstp  dword ptr [esp + 0x38]"}
  - {target: 0x7c, status: hypothesis, text: "- `[esp+0x7c]` は `0x5766DC cmp dword ptr [edi+8],3; 0x5766E4 jne; 0x5766E6 mov dword ptr [esp+0x7c],6` → **font index == 3 のとき +6**、他は 0。"}
  - {target: 0x575B84, status: hypothesis, text: "- `0x575B84 cmp dword ptr [eax+0xc],ebx; 0x575B87 jg; 0x575B89 mov [eax+0xc],0x7fffffff`（`params+0xc`、≤0 なら無制限）"}
  - {target: 0x575B8C, status: hypothesis, text: "- `0x575B8C cmp dword ptr [eax+0x14],ebx; 0x575B8F jg; 0x575B91 mov [eax+0x14],0x7fffffff`（`params+0x14`、同）"}
  - {target: 0x14, status: hypothesis, text: "- **本体が実際に読む上限は `params+0x14`**（`esp` 記号追跡 `v679_02.txt`）:"}
  - {target: 0x575BFC, status: hypothesis, text: "- `0x575BFC mov eax,[edx+0x14]`（`edx = [esp+0x14] = params`）→ `0x575C10 mov dword ptr [esp+0x64],eax`。この `esp` は `E-24`、`[esp+0x64]` の絶対 slot = **`E+0x4c`**。"}
  - {target: 0x5c, status: hypothesis, text: "- ループの `[esp+0x5c]`（`0x57625E`）の絶対 slot も **`E+0x4c`**（ループ `esp = E-16`、`-16+0x5c = +0x4c`）。→ **同一 slot**。"}
  - {target: 0x57625E, status: hypothesis, text: "- `0x57625E cmp dword ptr [esp+0x5c],0; 0x576263 jle 0x576273; 0x576265 mov edx,[esp+0x5c]; 0x576269 cmp dword ptr [esp+0x2c],edx; 0x57626d jle 0x576273; 0x57626f test esi,esi; 0x576271 ja 0x57628a`。`[esp+0x2c]` の絶対 slot = `E+0x1c` = **出力済み行数**。"}
  - {target: 0x14, status: hypothesis, text: "- → **`params+0x14 > 0` かつ `行数 > params+0x14` で、その行の追加を止め（`0x57628a` へ）、末尾を trim する**。クランプ済みなので未設定 = `0x7fffffff` = 実質無制限。"}
  - {target: 0x2c, status: hypothesis, text: "- 行数 `[esp+0x2c]` の増加点: `0x575F5D`（強制改行）・`0x576088`（`~` 折返し）・`0x576129`（空白折返し）・`0x5761DB`（文字分割）。"}
  - {target: 0xc, status: hypothesis, text: "- **`params+0xc` は本体では本体冒頭のクランプ以外に読まれない**（`v679_01.txt` の（`+0xc]` 参照は `0x575B84/0x575B89` のみ）。よって **v667 の「行数上限 = `params+0xc`（wraplines 0xFD6）」は、本体が上限として読むフィールド（`+0x14`）と食い違う**。trait との対応は §未確定 U-2。"}
  - {target: 0x09, status: hypothesis, text: "- **タブ `0x09`**（`0x575F6B cmp al,9`）: `0x575F6F mov eax,0x1b4e81b5; imul ebx; sar edx,3; ...; lea ebx,[edx+eax+1]; imul ebx,ebx,0x4b`。`0x1b4e81b5 = round(2^35/75)`、`0x4b = 75`。→ **`x を次の 75px タブストップへ進める**（`x = (x/75 + 1)*75`、python 検算済）。"}
  - {target: 0x1c, status: hypothesis, text: "- **改行文字** = `params+0x1c`（`0x575EEB mov edx,[esp+0x1c]; 0x575EEF mov cl,[edx+0x1c]; 0x575EF2 cmp al,cl`）。一致時は `0x575EFA..` でそのまま改行を出力し、行数 `+1`・候補クリア `0x575F62 mov [esp+0x3c],ebx`。"}
  - {target: 0x0b, status: hypothesis, text: "- **`0x0b`（VT）はスキップ**（`0x575EE3 cmp al,0xb; 0x575EE5 je 0x576273`）。"}
  - {target: 0x576226, status: hypothesis, text: "- **`~` は描画されない**（`0x576226 mov al,[esp+0x12]; 0x57622A cmp al,0x7e; 0x57622C je 0x576246` → 書き込みと x 送りを飛ばす）。→ ソフトハイフン専用マーカー。"}
  - {target: 0x575C8A, status: hypothesis, text: "- **`&entity;` の前処理**（ループ前・`0x575C8A cmp al,0x26`）と **スマートクォート**（`0x91..0x94` を jump table `0x576408` で `0x27`/`0x22` に写す: `0x575FA2`/`0x575FA9`）。折返し本体はデコード後のバッファ上で動く。"}
  - {target: 0x20, status: hypothesis, text: "| 語分割か文字分割か、優先順 | **位置後勝ち**。改行候補になるのは空白 `0x20` とソフトハイフン `~` の 2 種のみ（`0x575FE1`/`0x575FFB`）。両者は同格で、**幅超過時に「最後に現れた候補」で折る**（`0x576011` で毎回上書き）。ハイフンの有無だけ `~` と空白で分岐（`0x57602E`） | [確定(命令)] |"}
  - {target: 0x57613F, status: hypothesis, text: "| 語が 1 行に収まらない場合 | **語中で割る（文字分割）。`-` を挿入**（`0x57613F` 経路、`0x576176`/`0x57617A`）。はみ出させない | [確定(命令)] |"}
  - {target: 0x5760EB, status: hypothesis, text: "| 空白折返しの出力 | 空白の位置を**改行文字で置換**（`0x5760EB mov [edi+eax],cl`）。空白は消える | [確定(命令)] |"}
  - {target: 0x576075, status: hypothesis, text: "| `~` 折返しの出力 | **`\"-\\n\"` を挿入**、`~` 自体は非表示（`0x576075`/`0x576079`、`0x57622C`） | [確定(命令)] |"}
  - {target: 0x576019, status: hypothesis, text: "| 折返し境界の包含/排他 | **排他**。`0x576019 cmp ebx,[eax+8]; 0x57601C jle` → `幅 > 上限` のときだけ折る。上限 = `params+8` = 生 wrapwidth（race_name 425） | [確定(命令)] |"}
  - {target: 0x5768C4, status: hypothesis, text: "| 行送りの出所 | **font 行高（`[font_table+0]`）＋（font==3 ? 6 : 0）**。固定値ではない（`0x5768C4..0x5768D3`、`0x5766DC`/`0x5766E6`） | [確定(命令)] |"}
  - {target: 0x14, status: hypothesis, text: "| 行数上限 | **`params+0x14`**（クランプ `0x575B8C`、`E+0x4c` 経由 `0x575C10`、判定 `0x57625E`）。未設定（≤0）なら `0x7fffffff` = 無制限 | [確定(命令)] |"}
  - {target: 0x575F6F, status: hypothesis, text: "| タブ | 次の **75px** タブストップへ（`0x575F6F..0x575F82`、`0x1b4e81b5`＝round(2^35/75) と `0x4b`=75） | [確定(命令)] |"}
  - {target: 0x14, status: hypothesis, text: "- **#218 への含意**: 折返しは (a) 空白・`~` を候補化 → (b) `幅 > wrapwidth` で最後の候補に折る → (c) 候補が無ければ語中で文字分割＋`-`。幅は `params+8` = 生 wrapwidth（race_name 425）、境界は排他。`~` は非描画のソフトハイフンで、折ると `-` になる。行数の上限は `params+0x14`（wraplines/ wraplimit 系）で、`params+0xc` ではない。"}
  - {target: 0x575ED0, status: hypothesis, text: "- **A. 幅 425 と 200 で改行位置が変わること**（依頼の指定）。`v679_probe5.py`（命令列 `0x575ED0` ループの複製・1 グリフ 20px の合成メトリクス、`D:\\re\\out\\v679_05.txt`）:"}
  - {target: 0x576019, status: hypothesis, text: "→ 同じ文字列で幅のみ変えると改行数・位置が変わる。既定ピクセル折返しではない。根拠は命令側にもある: 折返し判定は `0x576019 cmp ebx,[eax+8]` の **`[eax+8]`（= `params+8`）依存**で、`0x575FDF add ebx,eax` の積算値と比較される。幅が変われば分岐結果が変わる。`[確定(命令)]`"}
  - {target: 0x575ED0, status: hypothesis, text: "- **B. 「語分割のみ」の反証（1 語が長すぎる場合）**: `0x575ED0` ループには、候補（空白・`~`）が無くても `0x57613F` で `-`＋改行を挿入する経路がある（`0x57617A mov byte [esi+edi-1],0x2d`）。`v679_05.txt` の `'Supercalifragilisticexpialidocious'` は wrap=200 で 3 か所 `char-split(-)`、wrap=2000 で 0 か所。→ **「語分割だけ」ではない**。`[確定(命令)]`"}
  - {target: 0x57601C, status: hypothesis, text: "- **C. 収まる文字列で改行が入らないこと**: `0x57601C jle 0x576226` により、行幅が上限以下の間は改行挿入（`0x576075`/`0x576176`）に到達しない。`v679_05.txt` の wrap=2000 で `breaks=[]`。`[確定(命令)]`"}
  - {target: 0x57622A, status: hypothesis, text: "- **D. `~` がソフトハイフンであること**: `0x57622A cmp al,0x7e; 0x57622C je 0x576246`（`~` を書かない）と、折返し時の `0x576079 mov byte [ebp],0x2d`（`-` を書く）。→ `~` は「見えないが折ると `-` になる」位置指定子。`v679_05.txt` の `'soft~hyphenated~compound'` は `soft-\\nhyphenated-\\ncompound`（`~` は残らない）。`[確定(命令)]`"}
  - {target: 00592390, status: hypothesis, text: "- **U-1. trait ↔ フィールドの対応**: `FUN_00592390` は `0xFD4`（wrapwidth, `0x5923E6`）・`0xFD5`（wraplimit, `0x5923FB`）・`0xFD6`（wraplines, `0x592410`）・`0xFD1`（justify, `0x592425`）・`0xFD3`（font, `0x59243A`）を読む。`params+8 = 生 wrapwidth` は v667 で確定。**`params+0x14`（本体が行数上限として読む）に `0xFD5` と `0xFD6` のどちらが入るかは未確定**（`FUN_00576670` の 9 push → ctor 5 引数の対応で、arg4=`P6` の値と `FUN_00592390` 側の絶対 slot まで閉じていない）。`[部分確定]`"}
  - {target: 0xc, status: hypothesis, text: "- **U-2. `params+0xc` の用途**: 本体でクランプ以外に読まれない。`params+0x10`/`params+0x14` は最終パス（`0x5762D1`/`0x5762E5`/`0x5762EA`）で「保持する行範囲 `[+0x10, +0x14)`」としても読まれる（`0x5762E5 cmp ecx,[edx+0x10]`、`0x5762EA cmp ecx,[edx+0x14]`）。`params+0xc` がこの範囲指定に関わるかは未確認。`[未確定]`"}
  - {target: 0x3c, status: hypothesis, text: "- **U-3. 折返し候補のオフセット `[esp+0x3c]` の下限端ケース**: 行頭の候補・`0x576143 cmp [esp+0x20],ecx`（出力容量）分岐の完全条件。`[未確定]`"}
  - {target: 0xFD3, status: hypothesis, text: "- **U-4. race_name の font index**: 行送り補正（font3 +6）が race_name で効くか（font=3 か否か）は XML の `<font>` と `0xFD3` の実行値に依存。`[未確定]`"}
  - {target: 00575b40, status: hypothesis, text: "- 関数: `FUN_00575b40`（折返し本体 `0x575B40`）, `FUN_00576670`（layout `0x576670`）, `FUN_00575610`（params ctor `0x575610`, `ret 0x14`）, `FUN_00592390`（text tile layout `0x592390`）, `FUN_00583dd0`（SetWrapWidth = wrapwidth−5、v667 追補 4）。"}
  - {target: 0x575666, status: hypothesis, text: "- ctor フィールド（`v679_02.txt` 末尾）: `0x575666 mov [esi+8],eax`(arg1) / `0x57566D mov [esi+0xc],ecx`(arg2) / `0x575677 mov [esi+0x10],edx`(arg3) / `0x575674 mov [esi+0x14],eax`(arg4) / `0x57567D mov byte [esi+0x1c],cl`(arg5) / `0x575693 ret 0x14`。"}
  - {target: 0xA6A2CC, status: hypothesis, text: "- データ: `0xA6A2CC`(\"wrapwidth\")→`0xFD4`, `0xA6A2D8`(\"wraplines\")→`0xFD6`, `0xA6A2E4`(\"wraplimit\")（v667 §0-1）。trait 読出: `0x5923E6/FD4`, `0x5923FB/FD5`, `0x592410/FD6`, `0x592425/FD1`, `0x59243A/FD3`。"}
  - {target: 0xFD4, status: hypothesis, text: "- 前裁定: `tmp/re/v667_wrap_break_rule.md`（幅 425 = `params+8` = `ftol(0xFD4)`。`renderer+0xc`=420 は fit 述語 `FUN_0057de00` 専用）。"}
  - {target: 00575b40, status: hypothesis, text: "- 2026-12-04: R6b として新規作成。`FUN_00575b40` の全量を capstone で再逆アセンブルし、`esp` 記号追跡で frame slot を絶対化（`final delta = -1236` = frame `0x4d4`）。これにより「本体が行数上限として読むフィールド = `params+0x14`」を命令で確定させ、v667 の `params+0xc` 帰属に食い違いがあることを記録した。分割規則・境界・行送りは v667 を追認。`%TEMP%` 不使用、既存ファイルは上書きせず新規 `v679_wrap_rules.md`。"}
  - {target: 0xc, status: hypothesis, text: "- 依頼: v679 追補（**効くチケット: `#218`**）。U-1/U-2 を閉じる。v667 §3 の「`[eax+0xc]` が行数上限」を命令で再点検し、`params+0xc` の同定・上限到達時の挙動・空白も `~` も無い文字列の挙動を確定する。本章は既存 §0〜§5 を置き換えない（既存本文・既存 §未確定 は不変）。"}
  - {target: 00592390, status: hypothesis, text: "| `D:\\re\\v679_probe6.py` | `D:\\re\\out\\v679_06.txt` | `FUN_00592390` の esp 記号追跡＋局所レジスタ解決（frame store の絶対 slot・layout の 9 引数）／wrap 本体の `+8/+0xc/+0x10/+0x14/+0x1c` タッチ列挙 |"}
  - {target: 0x58AE5D, status: hypothesis, text: "| `D:\\re\\v679_probe8.py` | `D:\\re\\out\\v679_08.txt` | `wrapwidth/wraplines/wraplimit` の trait 登録サイト（`0x58AE5D..0x58AE8B`） |"}
  - {target: 00575b40, status: hypothesis, text: "`params`（引数1、`FUN_00575b40` の `[esp+0x14]`＝絶対 slot `E-1224`）は、`FUN_00576670` が `FUN_00575610`（ctor）で組み立てる。ctor のフィールド対応（`v679_02.txt` 末尾）は `arg1→+8` / `arg2→+0xc` / `arg3→+0x10` / `arg4→+0x14` / `arg5→+0x1c`（`0x575666/0x57566D/0x575677/0x575674/0x57567D`、`ret 0x14`）。"}
  - {target: 00592402, status: hypothesis, text: "@00592402  E-156 = ftol(0xFD4)      ; mov [esp+0x20],eax  (delta -0xBC)"}
  - {target: 00592417, status: hypothesis, text: "@00592417  E-140 = ftol(0xFD5)      ; mov [esp+0x30],eax"}
  - {target: 0059242c, status: hypothesis, text: "@0059242c  E-144 = ftol(0xFD6)      ; mov [esp+0x2c],eax"}
  - {target: 00592441, status: hypothesis, text: "@00592441  E-132 = ftol(0xFD1)      ; mov [esp+0x38],eax"}
  - {target: 00576670, status: hypothesis, text: "**layout `FUN_00576670` の 9 引数（`0x592714 call`、callee esp = `E-224`、arg *i* = `esp+4i`）**:"}
  - {target: 0x592706, status: hypothesis, text: "| arg1 | `E-220` | `&E-152`（文字列バッファ） | `0x592706 lea eax,[esp+0x40]` |"}
  - {target: 0x592701, status: hypothesis, text: "| arg2 | `E-216` | `&E-156`（= &wrapwidth） | `0x592701 lea edx,[esp+0x38]` |"}
  - {target: 0x5926fc, status: hypothesis, text: "| arg3 | `E-212` | `&E-140`（= &wraplimit） | `0x5926fc lea ecx,[esp+0x44]` |"}
  - {target: 0x5926fb, status: hypothesis, text: "| arg4 | `E-208` | `0`（リテラル） | `0x5926fb push ebx`（`ebx=0`） |"}
  - {target: 0x5926f6, status: hypothesis, text: "| arg5 | `E-204` | `[E-144]`（= wraplines） | `0x5926f6 mov eax,[esp+0x38]` |"}
  - {target: 0x5926e5, status: hypothesis, text: "| arg6 | `E-200` | `[E-132]`（= justify） | `0x5926e5 mov edx,[esp+0x34]` |"}
  - {target: 0xa, status: hypothesis, text: "| arg7 | `E-196` | `0xa` | `0x5926f0 push 0xa` |"}
  - {target: 0x5926eb, status: hypothesis, text: "| arg8 | `E-192` | `&E-108` | `0x5926eb lea ecx,[esp+0x50]` |"}
  - {target: 0x5926e9, status: hypothesis, text: "| arg9 | `E-188` | `1` | `0x5926e9 push 1` |"}
  - {target: 00575610, status: hypothesis, text: "**layout → ctor `FUN_00575610`（`0x57670e call`）の 5 引数**。push 順（`0x576700..0x576709`）は `[arg7=0xa]`, `[arg5val]`, `[arg4=0]`, `[*arg3]`, `[*arg2]`、ctor は最後の push を arg1 として読む:"}
  - {target: 0x5766fc, status: hypothesis, text: "0x5766fc mov ebp,[esp+0x78]   ; ebp = arg2 = &wrapwidth"}
  - {target: 0x5766ee, status: hypothesis, text: "0x5766ee mov ecx,[esp+0x8c]   ; ecx = arg7 = 0xa"}
  - {target: 0x5766f5, status: hypothesis, text: "0x5766f5 mov edx,[esp+0x80]   ; edx = arg4 = 0"}
  - {target: 0x576700, status: hypothesis, text: "0x576700 push ecx             ; #1  0xa        -> arg5"}
  - {target: 0x576701, status: hypothesis, text: "0x576701 mov ecx,[ebp]        ; ecx = *arg2 = wrapwidth"}
  - {target: 0x576704, status: hypothesis, text: "0x576704 push eax             ; #2  arg5val    -> arg4   (eax = [esp+0x84]=arg5, 0なら0x7fffffff @0x5766cc)"}
  - {target: 0x576705, status: hypothesis, text: "0x576705 mov eax,[esi]        ; esi = arg3 = &wraplimit ; eax = *arg3 = wraplimit"}
  - {target: 0x576707, status: hypothesis, text: "0x576707 push edx             ; #3  0          -> arg3"}
  - {target: 0x576708, status: hypothesis, text: "0x576708 push eax             ; #4  *arg3      -> arg2"}
  - {target: 0x576709, status: hypothesis, text: "0x576709 push ecx             ; #5  *arg2      -> arg1"}
  - {target: 0x57670a, status: hypothesis, text: "0x57670a lea ecx,[esp+0x50]   ; this = &params"}
  - {target: 0x57670e, status: hypothesis, text: "0x57670e call 0x575610"}
  - {target: 0x58AE5D, status: hypothesis, text: "0x58AE5D push 0xFD5 ; 0x58AE62 push 0xA6A2E4 (\"wraplimit\") ; call 0x58A0A0"}
  - {target: 0x58AE6E, status: hypothesis, text: "0x58AE6E push 0xFD6 ; 0x58AE73 push 0xA6A2D8 (\"wraplines\") ; call 0x58A0A0"}
  - {target: 0x58AE7F, status: hypothesis, text: "0x58AE7F push 0xFD4 ; 0x58AE84 push 0xA6A2CC (\"wrapwidth\") ; call 0x58A0A0"}
  - {target: 0xFD4, status: hypothesis, text: "→ `0xFD4 = wrapwidth` / `0xFD5 = wraplimit` / `0xFD6 = wraplines`。"}
  - {target: 0xc, status: hypothesis, text: "**本体が読むフィールド（`v679_06.txt` の `+8/+0xc/+0x10/+0x14/+0x1c` タッチ列挙）**:"}
  - {target: 0xFD4, status: hypothesis, text: "| `params+8` | arg1 = `*arg2` | `wrapwidth`(0xFD4) | 折返し閾値 `0x576019 cmp ebx,[eax+8]` |"}
  - {target: 0xc, status: hypothesis, text: "| `params+0xc` | arg2 = `*arg3` | `wraplimit`(0xFD5) | **クランプ以外に読みなし**（`0x575B84`/`0x575B89` のみ） |"}
  - {target: 0x10, status: hypothesis, text: "| `params+0x10` | arg3 = `0` | なし（リテラル 0） | `0x5762d1 cmp [ecx+0x10],0`（0 のため後段コピーを常に skip） |"}
  - {target: 0x14, status: hypothesis, text: "| `params+0x14` | arg4 = `arg5val` | `wraplines`(0xFD6) | `0x575bfc` → slot `E-1160` → `0x57625E`（行数上限）／`0x5762ea` |"}
  - {target: 0x1c, status: hypothesis, text: "| `params+0x1c` | arg5 = `0xa` | なし（リテラル） | 改行文字 `0x575eef cmp al,[edx+0x1c]` |"}
  - {target: 0x5763bd, status: hypothesis, text: "- `params` は入出力兼用: 本体末尾で `params+8`（最大行幅 `0x5763bd`）・`+0xc`（高さ `0x5763ca`）・`+0x10`（0 固定 `0x5763cd`）・`+0x14`（行数 `0x5763d4`）・`+0x18`（出力長 `0x5763d7`）が上書きされる。冒頭のクランプ（`0x575B84`）は**入力** `wraplimit` を ≤0 のとき `0x7fffffff` に正規化するだけ。ctor の E8 呼出元は `0x57670E` の 1 件のみ（`v679_09.txt`）、layout の呼出元は `0x592714` の 1 件のみ。よって `params+0x10` は常に 0、`params+0xc`（wraplimit）は本体で素通り。"}
  - {target: 0x14, status: hypothesis, text: "上限判定の入力は `params+0x14`（= wraplines）。`0x575bfc mov eax,[edx+0x14]`（`edx`=params）→ `0x575c10 mov [esp+0x64],eax`、この slot は `E-1160`。ループの `[esp+0x5c]` も `E-1160`（同一 slot）。"}
  - {target: 0057625e, status: hypothesis, text: "0057625e  cmp   dword ptr [esp + 0x5c], 0        ; = params+0x14 (wraplines)"}
  - {target: 00576263, status: hypothesis, text: "00576263  jle   0x576273                          ; <=0 なら無効（無制限）"}
  - {target: 00576265, status: hypothesis, text: "00576265  mov   edx, dword ptr [esp + 0x5c]"}
  - {target: 00576269, status: hypothesis, text: "00576269  cmp   dword ptr [esp + 0x2c], edx       ; [esp+0x2c] = 出力済み行数"}
  - {target: 0057626d, status: hypothesis, text: "0057626d  jle   0x576273                          ; 行数 <= 上限 なら続行"}
  - {target: 0057626f, status: hypothesis, text: "0057626f  test  esi, esi                          ; esi = 現在行に書いた文字数"}
  - {target: 00576271, status: hypothesis, text: "00576271  ja    0x57628a                          ; >0 なら打ち切りへ"}
  - {target: 00576273, status: hypothesis, text: "00576273  mov   eax, dword ptr [esp + 0x44]       ; （続行）入力 index"}
  - {target: 0x575ed0, status: hypothesis, text: "...                                               ;   0x575ed0 へ戻る / 末尾なら 0x5762c8"}
  - {target: 0057628a, status: hypothesis, text: "0057628a  mov   cl, byte ptr [esi + edi]          ; 打ち切り: 現在位置の文字"}
  - {target: 0057628d, status: hypothesis, text: "0057628d  mov   eax, dword ptr [esp + 0x1c]       ; params"}
  - {target: 00576291, status: hypothesis, text: "00576291  cmp   cl, byte ptr [eax + 0x1c]         ; 改行文字か"}
  - {target: 00576294, status: hypothesis, text: "00576294  je    0x5762a8"}
  - {target: 00576296, status: hypothesis, text: "00576296  mov   al, byte ptr [eax + 0x1c]"}
  - {target: 005762a0, status: hypothesis, text: "005762a0  sub   esi, 1"}
  - {target: 005762a3, status: hypothesis, text: "005762a3  cmp   byte ptr [esi + edi], al          ; 直前の改行文字まで後退"}
  - {target: 005762a6, status: hypothesis, text: "005762a6  jne   0x5762a0"}
  - {target: 005762a8, status: hypothesis, text: "005762a8  mov   edx, dword ptr [esp + 0x38]"}
  - {target: 005762ac, status: hypothesis, text: "005762ac  fild  dword ptr [esp + 0x24]"}
  - {target: 005762b0, status: hypothesis, text: "005762b0  mov   byte ptr [esi + edi], 0           ; NUL で終端（＝超過行を捨てる）"}
  - {target: 0x5762bf, status: hypothesis, text: "...  0x5762bf call 0x9828c0 ; 0x5762c4 mov [esp+0x24],eax ; 0x5762c8 ..."}
  - {target: 0x57628A, status: hypothesis, text: "- 分岐先は `0x57628A`。最後の改行文字まで `esi` を戻して `0x5762B0 mov byte [esi+edi],0` で **NUL 終端**する。→ **超過した行を丸ごと捨てる「打ち切り」**。省略記号（`.`=`0x2e` の書込みなし）も、最終行へ詰め直す処理も無い。"}
  - {target: 0x576273, status: hypothesis, text: "- 0x576273（続行側）は `[esp+0x44] += 1; cmp [esp+0x44],[esp+0x40]; jb 0x575ed0` で走査を続け、末尾で `0x57628a`（既に確定）側の出力後処理 `0x5762c8` に落ちる。"}
  - {target: 00576022, status: hypothesis, text: "00576022  mov  eax, dword ptr [esp + 0x3c]        ; 最後の改行候補の出力位置（0=無し）"}
  - {target: 00576026, status: hypothesis, text: "00576026  test eax, eax"}
  - {target: 00576028, status: hypothesis, text: "00576028  je   0x57613f                            ; 候補が無ければ文字分割経路"}
  - {target: 0057613f, status: hypothesis, text: "0057613f  mov  ecx, dword ptr [esp + 0x34]         ; （容量チェック）"}
  - {target: 00576143, status: hypothesis, text: "00576143  cmp  dword ptr [esp + 0x20], ecx"}
  - {target: 00576147, status: hypothesis, text: "00576147  jb   0x57615f"}
  - {target: 0x576149, status: hypothesis, text: "...                                                ; 0x576149..0x57615b: バッファ再確保"}
  - {target: 0057615f, status: hypothesis, text: "0057615f  mov  dl, byte ptr [esi + edi]"}
  - {target: 00576166, status: hypothesis, text: "00576166  mov  al, byte ptr [esi + edi - 1]"}
  - {target: 0057616e, status: hypothesis, text: "0057616e  mov  byte ptr [esi + edi + 1], al        ; 退避 2 バイトを +1/+2 へ"}
  - {target: 00576172, status: hypothesis, text: "00576172  mov  byte ptr [esi + edi + 2], dl"}
  - {target: 00576176, status: hypothesis, text: "00576176  mov  byte ptr [esi + edi], 0xa           ; '\\n'"}
  - {target: 0057617a, status: hypothesis, text: "0057617a  mov  byte ptr [esi + edi - 1], 0x2d      ; '-'"}
  - {target: 0x3c, status: hypothesis, text: "- 改行候補 `[esp+0x3c]` は行頭で `0x575f62 mov [esp+0x3c],ebx`（`ebx=0`）にクリアされ、空白 `0x575FE1`・`~` `0x575FFB` で初めて `0x576011 mov [esp+0x3c],esi` が入る。→ **空白も `~` も無い文字列は候補 0 のまま**なので `0x576028 je 0x57613f` が取られる。"}
  - {target: 0x576176, status: hypothesis, text: "- `0x576176`（`\\n`）と `0x57617A`（`-`）で **文字分割＋`-`**。v679 §2 の追認。"}
  - {target: 0xc, status: hypothesis, text: "| `params+0xc` は何か | **`wraplimit`(0xFD5)**。本体では冒頭クランプ（`0x575B84`/`0x575B89`）以外に読まれない。**行数上限ではない** | [確定(命令)] |"}
  - {target: 0x14, status: hypothesis, text: "| 行数上限のフィールド | **`params+0x14` = `wraplines`(0xFD6)**（`0x575bfc`→slot `E-1160`→`0x57625E`） | [確定(命令)] |"}
  - {target: 0x10, status: hypothesis, text: "| `params+0x10` | ctor arg3 = リテラル `0`。`0x5762d1 cmp [ecx+0x10],0` の行範囲開始行。この唯一の呼出元では**常に 0**（0x5762d1 の後段コピーは死路） | [部分確定] |"}
  - {target: 0x57625E, status: hypothesis, text: "| 行数上限到達時 | **打ち切り**。`0x57625E` → `0x57628A` → 最後の改行へ後退 → `0x5762B0 mov byte [esi+edi],0`（超過行を捨て NUL 終端）。省略記号なし・詰め直しなし | [確定(命令)] |"}
  - {target: 0x576022, status: hypothesis, text: "| 空白も `~` も無い文字列 | **文字分割＋`-`**（`0x576022`→`0x576028 je 0x57613f`→`0x576176`/`0x57617A`） | [確定(命令)] |"}
  - {target: 0xc, status: hypothesis, text: "- **#218 への含意（訂正）**: v667 §3 の「`[eax+0xc]` が行数上限」は誤り。正しくは `params+8 = wrapwidth`(0xFD4)、`params+0xc = wraplimit`(0xFD5)、`params+0x14 = wraplines`(0xFD6) で、**本体が行数上限として読むのは `params+0x14`（wraplines）**。`params+0xc`（wraplimit）は本体で使われない。port が「行数上限」を実装するなら `wraplines`(0xFD6) 側を使うこと（`wraplimit` ではない）。上限到達時の見た目は**末尾の行が消える（打ち切り）**で、`…` ではない。"}
  - {target: 0xc, status: hypothesis, text: "- **A. `params+0xc` が行数上限判定（`0x57625E`）に効かないこと**。同じ追跡手法で両フィールドを辿ると、**`params+0x14` だけが分岐に到達し、`params+0xc` は到達しない**:"}
  - {target: 0x14, status: hypothesis, text: "- `params+0x14`: `0x575bfc mov eax,[edx+0x14]`（`edx`=params, `E-1224`）→ `0x575c10 mov [esp+0x64],eax`（絶対 **`E-1160`**）→ `0x57625e cmp [esp+0x5c],0`（ループ esp でも絶対 **`E-1160`**）。同一 slot に接続される（`v679_02.txt` / `v679_06.txt`）。"}
  - {target: 0xc, status: hypothesis, text: "- `params+0xc`: wrap 本体の `[reg+0xc]` の read は `0x575b84 cmp [eax+0xc],ebx`（クランプ）だけで、`E-1160` へは接続しない（`v679_06.txt` のタッチ列挙）。"}
  - {target: 0x5760D9, status: hypothesis, text: "- → 空白があると `0x5760D9`（空白折返し）側、無いと `0x57613F`（文字分割）側。分岐条件そのものは `0x576026 test eax,eax; 0x576028 je 0x57613f`。`[確定(命令)]`"}
  - {target: 0x57601C, status: hypothesis, text: "- **C. 収まる文字列で打ち切り／改行が入らないこと**: `0x57601C jle 0x576226` で `幅 > params+8` のときだけ折り返し処理に到達する。`v679_05.txt` の wrap=2000 は `breaks=[]`。打ち切りは `[esp+0x2c] > params+0x14` のときのみ `0x576271 ja 0x57628a` に到達。`[確定(命令)]`"}
  - {target: 0x10, status: hypothesis, text: "- **U-5. `params+0x10` の意図**: 唯一の呼出元がリテラル 0 を渡すため、`0x5762d1`/`0x5762e5` の行範囲コピーは常に skip される。フィールドの本来の用途（行範囲の開始行と推定）と、0 以外が入る経路の有無は未確認。`[部分確定]`"}
  - {target: 0x12, status: hypothesis, text: "- **U-6. マルチバイト文字列での文字分割**: 本体は `[esp+0x12]` の 1 バイトで glyph を引き（`0x575FB3..`）、`-`/`\\n` を byte 位置へ挿す（`0x576176`/`0x57617A`）。CJK などの多バイト文字を含む場合、文字の途中で割れる可能性があるが、入力のエンコード（`&entity;` 前処理 `0x575C8A` 後のバッファ）と race_name が ASCII のみかは未確認。`[未確定]`"}
  - {target: 0xc, status: hypothesis, text: "- **U-7. `params+8`/`+0xc`/`+0x14` の出力再利用の読み手**: 本体末尾でこれらが最大行幅・高さ・行数へ上書きされ（`0x5763bd`..`0x5763d4`）、layout が `[ebp]`/`[esi]`（= `E-156`/`E-140`）へ書き戻す（`0x576740`/`0x576743`）。その下流（tile 寸法 `[edi+0x54/0x58/0x5c]`）との対応は未確認。`[未確定]`"}
  - {target: 00592390, status: hypothesis, text: "- 2026-12-04: v679 追補（R6b-2、`#218`）。capstone 5.0.7 で `FUN_00592390` の frame を esp 記号追跡＋局所レジスタ解決（`v679_probe6.py`／`v679_07.txt`）し、layout の 9 引数を絶対 slot へ解決。ctor `FUN_00575610` の 5 引数対応（`v679_02.txt`）と trait 登録（`v679_probe8.py`／`v679_08.txt`：0xFD4=wrapwidth, 0xFD5=wraplimit, 0xFD6=wraplines）から `params+8=wrapwidth` / `params+0xc=wraplimit` / `params+0x10=0` / `params+0x14=wraplines` / `params+0x1c=0x0a` を確定。行数上限の分岐先 `0x57628A` と `0x5762B0` の NUL 終端（打ち切り、省略記号なし）、空白なし経路 `0x57613F`→`0x576176`/`0x57617A`（文字分割＋`-`）を命令で示した。これにより **v667 §3 の「`[eax+0xc]`＝行数上限」を訂正**（§A・§判定）。既存本文は不変、`%TEMP%` 不使用、追記のみ。"}
  - {target: 0x575B84, status: hypothesis, text: "## 追補 v679-3 — `0x575B84` の実体：実効折返し幅は `wraplimit` で clamp されない（#218）"}
  - {target: 00575b40, status: hypothesis, text: "- 依頼: v679 追補3。`FUN_00575b40` prologue の `0x575B81`（`+8` ≤ 0 → `0x7fffffff`）と `0x575B84` の実体。疑義「`wraplimit`（`params+0xc`）が `0x575B84` で clamp に使われるなら実効折返し幅は `min(425, wraplimit)` になる」を命令で検証する。**効くチケット: #218**。本章は既存本文（§0〜§5・追補 v679-2）を置き換えない（不変）。"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、image base `0x400000`）`[命令]`。"}
  - {target: 0xc, status: hypothesis, text: "| `D:\\re\\v679_probe10.py` | `D:\\re\\out\\v679_10.txt` | prologue 生バイト＋線形逆アセンブル、`[reg+8/0xc/0x10/0x14]` 全タッチ列挙 |"}
  - {target: 0xc, status: hypothesis, text: "| `D:\\re\\v679_probe11.py` | `D:\\re\\out\\v679_11.txt` | prologue 復号、`[reg+0xc]`/`[reg+8]` read 列挙、clamp を写した replica 陰性対照 |"}
  - {target: 0x575B77, status: hypothesis, text: "`0x575B77..0x575B94` の命令と生バイト（`v679_10.txt` の PROLOGUE／RAW セクション）:"}
  - {target: 00575b77, status: hypothesis, text: "| 00575b77 | `39 58 08` | `cmp dword ptr [eax+8], ebx` | `params+8` を 0 と比較 |"}
  - {target: 00575b7a, status: hypothesis, text: "| 00575b7a | `ba ff ff ff 7f` | `mov edx, 0x7fffffff` | 上限値 `0x7fffffff` を `edx` へ |"}
  - {target: 00575b7f, status: hypothesis, text: "| 00575b7f | `7f 03` | `jg 0x575b84` | `+8 > 0` なら skip |"}
  - {target: 00575b81, status: hypothesis, text: "| 00575b81 | `89 50 08` | `mov dword ptr [eax+8], edx` | **`+8` の clamp 本体**（≤0 → `0x7fffffff`） |"}
  - {target: 00575b84, status: hypothesis, text: "| 00575b84 | `39 58 0c` | `cmp dword ptr [eax+0xc], ebx` | **`+0xc` を 0 と比較**（`+8` とは比較しない） |"}
  - {target: 00575b87, status: hypothesis, text: "| 00575b87 | `7f 03` | `jg 0x575b8c` | `+0xc > 0` なら skip |"}
  - {target: 00575b89, status: hypothesis, text: "| 00575b89 | `89 50 0c` | `mov dword ptr [eax+0xc], edx` | `+0xc` の clamp 本体（≤0 → `0x7fffffff`） |"}
  - {target: 00575b8c, status: hypothesis, text: "| 00575b8c | `39 58 14` | `cmp dword ptr [eax+0x14], ebx` | `+0x14` を 0 と比較 |"}
  - {target: 00575b8f, status: hypothesis, text: "| 00575b8f | `7f 03` | `jg 0x575b94` | `+0x14 > 0` なら skip |"}
  - {target: 00575b91, status: hypothesis, text: "| 00575b91 | `89 50 14` | `mov dword ptr [eax+0x14], edx` | `+0x14` の clamp 本体（≤0 → `0x7fffffff`） |"}
  - {target: 0x575b64, status: hypothesis, text: "- `ebx = 0`（`0x575b64 xor ebx,ebx`）。`edx = 0x7fffffff` は `0x575b7a` で 1 回だけ設定され、3 つの clamp すべてで再利用される。**`+8` と `+0xc` を相互比較する命令は存在しない**（`0x575b84` は `[eax+0xc]` と `ebx`(0) の比較）。"}
  - {target: 0x575b6d, status: hypothesis, text: "- `eax` = params。prologue `0x575b6d mov [esp+0x14],eax` の絶対 slot は **`E-1224`**（`v679_02.txt` 行 73）。wrap ループの閾値は `0x576015 mov eax,[esp+0x1c]`（絶対 slot **`E-1224`**、`v679_02.txt` 行 78）→ `0x576019 cmp ebx,[eax+8]`。よって **clamp の `[eax+8]` と閾値の `[eax+8]` は同一フィールド（`params+8`）**。"}
  - {target: 0x575b6d, status: hypothesis, text: "- 検算（python）: `0x575b6d` の esp = `E-0x4dc`、`E-0x4dc+0x14 = E-1224`。prologue の `0x575bc4 [esp+0x1c]` は esp が 8 低く **`E-1216`**（ftol 結果を入れる**別スロット**）で、loop の `[esp+0x1c]`（`E-1224`）とは別物。"}
  - {target: 0xc, status: hypothesis, text: "#### B. `params+0xc` を「読む」命令は `0x575B84` のみ `[確定(命令)]`"}
  - {target: 0x575b40, status: hypothesis, text: "関数全体（`0x575b40..0x5763f7`）で `[reg+0xc]` を含む命令は 3 件のみ（`v679_11.txt` §2 / `v679_10.txt` のタッチ列挙）:"}
  - {target: 0x575b84, status: hypothesis, text: "- `0x575b84 cmp [eax+0xc], ebx`（**唯一の read** = clamp の比較）"}
  - {target: 0x575b89, status: hypothesis, text: "- `0x575b89 mov [eax+0xc], edx`（clamp の store）"}
  - {target: 0x5763ca, status: hypothesis, text: "- `0x5763ca mov [ebx+0xc], edx`（末尾の**別オブジェクト**への出力書込み。read ではない）"}
  - {target: 0xc, status: hypothesis, text: "→ `params+0xc`（`wraplimit`）を読む命令は `0x575b84` 以外に無い（v679-2 §A の再確認）。"}
  - {target: 0x576019, status: hypothesis, text: "- `0x576019 cmp ebx,[eax+8]; 0x57601c jle 0x576226`（`v679_10.txt` FULL の 380 行目付近）。`ebx` = 積算幅、`[eax+8]` = clamp 済み `params+8`。→ **`params+0xc` は閾値計算に入らない**。"}
  - {target: 0x575B40, status: hypothesis, text: "- `callers_of(0x575B40) = ['0x576724']` の 1 件のみ（`v679_10.txt` 行 2）。別経路で `+0xc` を width として使う呼出は無い。"}
  - {target: 0x575B84, status: hypothesis, text: "| `0x575B84` は何と比較するか | **`[eax+0xc]`（`params+0xc` = wraplimit）を `ebx`(=0) と比較**。`+8` とは比較しない（生バイト `39 58 0c`） | [確定(命令)] |"}
  - {target: 0x575B84, status: hypothesis, text: "| `0x575B84` の分岐先 | `jg 0x575b8c`（`+0xc > 0` なら clamp を skip）。`+0xc ≤ 0` なら `0x575b89 mov [eax+0xc], edx` で `0x7fffffff` | [確定(命令)] |"}
  - {target: 0xc, status: hypothesis, text: "| `wrapwidth > wraplimit` のとき | **どちらも落とさない／無視もしない**。`+8` と `+0xc` は独立に「≤0 → `0x7fffffff`」されるだけ。`+0xc` は本体で読み返されない | [確定(命令)] |"}
  - {target: 0xc, status: hypothesis, text: "| `+0xc` が 0 のとき | `0x575b89` で `0x7fffffff` に正規化（意味は「無制限」だが、そもそも本体で未使用） | [確定(命令)] |"}
  - {target: 0x7fffffff, status: hypothesis, text: "- **実効幅 = `wrapwidth`（`params+8`）。`wrapwidth ≤ 0` のときのみ `0x7fffffff`（実質無制限）。`min(wrapwidth, wraplimit)` ではない。`wraplimit`（`params+0xc`）は関与しない。** → race_name では **実効幅 = 425**（`params+8` = `ftol(0xFD4)`、v667）。"}
  - {target: 0x575B84, status: hypothesis, text: "- **#218 への含意**: 追補 v679-2・v667 の「race_name の折返し幅 = 425（`params+8`）」は**正しい**。`0x575B84` は `wraplimit` を 0 と比べるだけで、`+8` を `+0xc` に落とす経路は無い。**port の 425 定数化は妥当**。ただし原作挙動として「`wrapwidth ≤ 0` なら無制限（`0x7fffffff`）」の正規化は残すこと（`425` は >0 なので race_name では発火しない）。"}
  - {target: 0xc, status: hypothesis, text: "[A] +8=425 固定、+0xc を変化:"}
  - {target: 0xc, status: hypothesis, text: "+8=425 +0xc=0   (-> 2147483647)  breaks=[(19,'space'),(39,'space')]"}
  - {target: 0xc, status: hypothesis, text: "+8=425 +0xc=425 (-> 425)         breaks=[(19,'space'),(39,'space')]"}
  - {target: 0xc, status: hypothesis, text: "+8=425 +0xc=100 (-> 100)         breaks=[(19,'space'),(39,'space')]"}
  - {target: 0xc, status: hypothesis, text: "+8=425 +0xc=999 (-> 999)         breaks=[(19,'space'),(39,'space')]"}
  - {target: 0xc, status: hypothesis, text: "`+0xc=100`（`+8` より小さい）でも breaks は `+8=425` と同一。**もし `min(425, wraplimit)` なら `+0xc=100` は下記 `[B]` の `+8=100` と同じ 8 分割になるはずだが、ならない**。→ `wraplimit` は実効幅に関与しない。`[確定(命令)]`（分岐条件は命令、replica は補助）。"}
  - {target: 0xc, status: hypothesis, text: "- **B. `+8` を振ると折返しが変わる（幅の決定因子は `+8`）**。同 replica、`+0xc=425` 固定:"}
  - {target: 0xc, status: hypothesis, text: "[B] +8 を変化、+0xc=425 固定:"}
  - {target: 0xc, status: hypothesis, text: "- **C. `+0xc` を読む命令が 1 件だけであること**（§B の列挙）。`params+0xc` の read は `0x575b84` のみ。他は store（`0x575b89`）と別オブジェクト書込み（`0x5763ca`）。`[確定(命令)]`"}
  - {target: 0xFD5, status: hypothesis, text: "- **U-8. `wraplimit`（0xFD5）の本来の用途**: wrap 本体では読まれない（`0x575b84` の clamp のみ）。ゲーム側の別経路（tile 寸法など）で使われる可能性は未確認。`[未確定]`"}
  - {target: 0x14, status: hypothesis, text: "- **U-9. `+0x14`（wraplines）clamp との関係**: 本追補は `0x575B84`（`+0xc`）に限定。`+0x14` の clamp は同型（`0x575b8c..0x575b91`）であることを確認したが、`+0xc` を「行数系」として読む第三の呼出経路の有無は呼出元 1 件の範囲では未確認。`[部分確定]`"}
  - {target: 00575b40, status: hypothesis, text: "- 2026-12-04: v679 追補3（R6b-3、`#218`）。`FUN_00575b40` prologue を capstone 5.0.7 で生バイト付き再逆アセンブル（`v679_probe10.py`／`v679_10.txt`）し、`0x575B84` が `[eax+0xc]` を `ebx`(=0) と比較する命令（`39 58 0c`）であり `+8` との相互比較が存在しないことを確定。`esp` 絶対スロット（params = `E-1224`、`v679_02.txt` 行 73/78）で clamp の `[eax+8]` と閾値 `0x576019` の `[eax+8]` が同一フィールドであることを示した。`params+0xc` の read は `0x575b84` の 1 件のみ（`v679_11.txt` §2）。prologue の clamp を写した replica（`v679_probe11.py`）で `+0xc` を 0/425/100/999 と振っても出力不変、`+8` を振ると出力が変わることを示し、**実効幅 = `wrapwidth`（`min` ではない）** を確定した。既存本文は不変、`%TEMP%` 不使用、追記のみ。"}
値表: claims.tsv#37725-37936, targets.tsv

# v679 裁定書 — 折返しの分割規則（wrapwidth 0xFD4 / #218）

- 依頼: R6b（採番 v679）。前裁定 `tmp/re/v667_wrap_break_rule.md`（幅 425 の確定、折返し境界 = `params+8`）。
- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、image base `0x400000`、`.text` vaddr `0x1000`）`[命令]`。
- 手段: **capstone 5.0.7**（`uv run --with capstone python`）。線形逆アセンブル＋ `esp` 記号追跡で frame slot を絶対オフセットへ解決。
- probe / 出力（すべて `EXIT=0`、成果物は `D:\re\` 配下、`%TEMP%` 不使用）:

| probe | 出力 | 内容 |
|---|---|---|
| `D:\re\v679_probe1.py` | `D:\re\out\v679_01.txt` | `FUN_00575b40` 全 663 命令・`FUN_00576670` 全量・呼出元列挙 |
| `D:\re\v679_probe2.py` | `D:\re\out\v679_02.txt` | `esp` 記号追跡（絶対 slot）・callee の `ret N` 実読・ctor `FUN_00575610` |
| `D:\re\v679_probe3.py` | `D:\re\out\v679_03.txt` | `FUN_00592390` の trait 読出（`0xFD1/FD3/FD4/FD5/FD6/FD7`） |
| `D:\re\v679_probe4.py` | `D:\re\out\v679_04.txt` | `FUN_00576670` への 9 push 並び |
| `D:\re\v679_probe5.py` | `D:\re\out\v679_05.txt` | 陰性対照（命令列の複製・合成メトリクス） |

- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。「知り方」は散文にのみ記す（判定列には使わない）。
- 本章は R6b の主題（**分割規則**）に限定する。幅 425 の経路・`−5` の所在は v667 追補 3 を正とし、重複して書き直さない。

---

## 事実

### 0. 対象関数と到達 `[確定(命令)]`

- 折返し本体 = `FUN_00575b40`（`0x575B40..0x5763F7`）。
- `callers_of(0x575B40)` = `0x576724` の **1 件のみ**（`v679_01.txt` 行 3）。呼出元は layout `FUN_00576670`（`0x576670..0x576A17`）。
- `callers_of(0x576670)` = `0x592714` の **1 件のみ**（`v679_01.txt` 行 4）。呼出元は text tile layout `FUN_00592390`。
- 文字走査ループは `0x575ED0`（`v679_01.txt` 行 291 以降）。1 codepoint ずつ `[esp+0x44]`（= index）で読み、`0x575EDB test al,al; je` で終端。

### 1. 分割規則 — 語分割とソフトハイフンと文字分割 `[確定(命令)]`

ループは「幅を積算し、`幅 > 上限` になったら、**直前に記憶した改行候補**で折る」。候補は空白と `~` の 2 種のみ。

- **グリフ幅の積算**: `0x575FD4 fld [eax+0x30]; 0x575FD7 fadd [eax+0x24]; 0x575FDA call 0x9828c0(ftol); 0x575FDF add ebx,eax`。`eax` = `font + char*56 + 0x128`（`0x575FB3..0x575FCD`）。→ 1 文字幅 = font glyph `[+0x30]+[+0x24]`。
- **空白 `0x20`**（`0x575FE1 cmp byte [esp+0x12],0x20`）:
  - `0x575FE8 mov ecx,ebx; 0x575FEA sub ecx,eax; 0x575FEC mov [esp+0x4c],ecx`（空白**前**の幅）
  - `0x575FF0 mov [esp+0x58],ebx`（空白**後**の幅）
  - `0x575FF4 mov byte [esp+0x13],0`（**ハイフンフラグ OFF**）
  - `0x575FF9 jmp 0x576011`
- **ソフトハイフン `~` `0x7E`**（`0x575FFB cmp byte [esp+0x12],0x7e`）:
  - `0x576002 mov [esp+0x4c],ebx`（候補幅 = 現在幅）
  - `0x576006 mov [esp+0x58],ebx`
  - `0x57600A mov byte [esp+0x13],1`（**ハイフンフラグ ON**）
  - `0x57600F sub ebx,eax`（`~` の字幅を戻す）
- **候補位置の記憶**（空白・`~` 共通で到達）: `0x576011 mov [esp+0x3c],esi`。`esi` = 出力バッファ長（その文字を置く位置）。→ **改行候補は「最後に現れた空白または `~`」。種別の優先度ではなく、位置が後勝ち**。ハイフンフラグが「その最後の候補が `~` か」を表す。
- **閾値**（`0x576015 mov eax,[esp+0x1c]` = params）: `0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`。→ **`幅 > 上限` のときだけ折る（`jle` = 排他、== では折らない）**。上限 = `params+8`（v667 追補 3 で `= ftol(0xFD4)` = 生 wrapwidth = race_name は 425）。
- **折返し有無の分岐**: `0x576022 mov eax,[esp+0x3c]; 0x576026 test eax,eax; 0x576028 je 0x57613f`。
  - `[esp+0x3c] != 0`（候補あり）: `0x57602E cmp byte [esp+0x13],0; 0x576033 je 0x5760d9`。
    - ハイフン ON（`~` 候補）: `0x576075 mov byte [ebp+1],0xa; 0x576079 mov byte [ebp],0x2d` → **`"-\n"`**。
    - ハイフン OFF（空白候補）: `0x5760EB mov byte [edi+eax],cl`（`cl` = break_char = `params+0x1c`）→ **空白を改行文字で置換**。
  - `[esp+0x3c] == 0`（候補なし）: `0x57613f` 経路（§2）。

### 2. 語が 1 行に収まらない場合 `[確定(命令)]`

- 候補が 1 つも無い（行頭から空白も `~` も無い = 1 語が幅超過）とき `0x57613f` に落ちる。
- `0x576176 mov byte [esi+edi],0xa; 0x57617a mov byte [esi+edi-1],0x2d` → **現在位置に `"-"` と `"\n"` を挿入（文字分割＋ハイフン）**。`0x57616e/0x576172` が後続 2 文字を退避（memmove）。
- → **はみ出させない。1 語は語中で割り、`-` を付ける**。

### 3. 行送りの出所 `[確定(命令)]`

- 実際の y 送りは layout `FUN_00576670`:
  ```
  005768c4 fld   dword ptr [esp + 0x38]   ; 現在 y
  005768c8 mov   edx, dword ptr [edi + 0x38]  ; font オブジェクト
  005768cb fild  dword ptr [esp + 0x7c]   ; 6 or 0
  005768cf fadd  dword ptr [edx]          ; + font glyph table[0]（行高）
  005768d1 fsubp st(1)                    ; y -= (行高 + [esp+0x7c])
  005768d3 fstp  dword ptr [esp + 0x38]
  ```
- `[esp+0x7c]` は `0x5766DC cmp dword ptr [edi+8],3; 0x5766E4 jne; 0x5766E6 mov dword ptr [esp+0x7c],6` → **font index == 3 のとき +6**、他は 0。
- → **行送り = font の行高（`[font_table+0]`）＋（font==3 ? 6 : 0）**。固定値ではない。v667 §2 と一致（追認）。

### 4. 行数の上限 `[確定(命令)]`

- 本体冒頭で 2 つのフィールドがクランプされる:
  - `0x575B84 cmp dword ptr [eax+0xc],ebx; 0x575B87 jg; 0x575B89 mov [eax+0xc],0x7fffffff`（`params+0xc`、≤0 なら無制限）
  - `0x575B8C cmp dword ptr [eax+0x14],ebx; 0x575B8F jg; 0x575B91 mov [eax+0x14],0x7fffffff`（`params+0x14`、同）
- **本体が実際に読む上限は `params+0x14`**（`esp` 記号追跡 `v679_02.txt`）:
  - `0x575BFC mov eax,[edx+0x14]`（`edx = [esp+0x14] = params`）→ `0x575C10 mov dword ptr [esp+0x64],eax`。この `esp` は `E-24`、`[esp+0x64]` の絶対 slot = **`E+0x4c`**。
  - ループの `[esp+0x5c]`（`0x57625E`）の絶対 slot も **`E+0x4c`**（ループ `esp = E-16`、`-16+0x5c = +0x4c`）。→ **同一 slot**。
  - `0x57625E cmp dword ptr [esp+0x5c],0; 0x576263 jle 0x576273; 0x576265 mov edx,[esp+0x5c]; 0x576269 cmp dword ptr [esp+0x2c],edx; 0x57626d jle 0x576273; 0x57626f test esi,esi; 0x576271 ja 0x57628a`。`[esp+0x2c]` の絶対 slot = `E+0x1c` = **出力済み行数**。
  - → **`params+0x14 > 0` かつ `行数 > params+0x14` で、その行の追加を止め（`0x57628a` へ）、末尾を trim する**。クランプ済みなので未設定 = `0x7fffffff` = 実質無制限。
- 行数 `[esp+0x2c]` の増加点: `0x575F5D`（強制改行）・`0x576088`（`~` 折返し）・`0x576129`（空白折返し）・`0x5761DB`（文字分割）。
- **`params+0xc` は本体では本体冒頭のクランプ以外に読まれない**（`v679_01.txt` の（`+0xc]` 参照は `0x575B84/0x575B89` のみ）。よって **v667 の「行数上限 = `params+0xc`（wraplines 0xFD6）」は、本体が上限として読むフィールド（`+0x14`）と食い違う**。trait との対応は §未確定 U-2。

### 5. 付帯（分割の前後で効く規則）`[確定(命令)]`

- **タブ `0x09`**（`0x575F6B cmp al,9`）: `0x575F6F mov eax,0x1b4e81b5; imul ebx; sar edx,3; ...; lea ebx,[edx+eax+1]; imul ebx,ebx,0x4b`。`0x1b4e81b5 = round(2^35/75)`、`0x4b = 75`。→ **`x を次の 75px タブストップへ進める**（`x = (x/75 + 1)*75`、python 検算済）。
- **改行文字** = `params+0x1c`（`0x575EEB mov edx,[esp+0x1c]; 0x575EEF mov cl,[edx+0x1c]; 0x575EF2 cmp al,cl`）。一致時は `0x575EFA..` でそのまま改行を出力し、行数 `+1`・候補クリア `0x575F62 mov [esp+0x3c],ebx`。
- **`0x0b`（VT）はスキップ**（`0x575EE3 cmp al,0xb; 0x575EE5 je 0x576273`）。
- **`~` は描画されない**（`0x576226 mov al,[esp+0x12]; 0x57622A cmp al,0x7e; 0x57622C je 0x576246` → 書き込みと x 送りを飛ばす）。→ ソフトハイフン専用マーカー。
- **`&entity;` の前処理**（ループ前・`0x575C8A cmp al,0x26`）と **スマートクォート**（`0x91..0x94` を jump table `0x576408` で `0x27`/`0x22` に写す: `0x575FA2`/`0x575FA9`）。折返し本体はデコード後のバッファ上で動く。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| 語分割か文字分割か、優先順 | **位置後勝ち**。改行候補になるのは空白 `0x20` とソフトハイフン `~` の 2 種のみ（`0x575FE1`/`0x575FFB`）。両者は同格で、**幅超過時に「最後に現れた候補」で折る**（`0x576011` で毎回上書き）。ハイフンの有無だけ `~` と空白で分岐（`0x57602E`） | [確定(命令)] |
| 語が 1 行に収まらない場合 | **語中で割る（文字分割）。`-` を挿入**（`0x57613F` 経路、`0x576176`/`0x57617A`）。はみ出させない | [確定(命令)] |
| 空白折返しの出力 | 空白の位置を**改行文字で置換**（`0x5760EB mov [edi+eax],cl`）。空白は消える | [確定(命令)] |
| `~` 折返しの出力 | **`"-\n"` を挿入**、`~` 自体は非表示（`0x576075`/`0x576079`、`0x57622C`） | [確定(命令)] |
| 折返し境界の包含/排他 | **排他**。`0x576019 cmp ebx,[eax+8]; 0x57601C jle` → `幅 > 上限` のときだけ折る。上限 = `params+8` = 生 wrapwidth（race_name 425） | [確定(命令)] |
| 行送りの出所 | **font 行高（`[font_table+0]`）＋（font==3 ? 6 : 0）**。固定値ではない（`0x5768C4..0x5768D3`、`0x5766DC`/`0x5766E6`） | [確定(命令)] |
| 行数上限 | **`params+0x14`**（クランプ `0x575B8C`、`E+0x4c` 経由 `0x575C10`、判定 `0x57625E`）。未設定（≤0）なら `0x7fffffff` = 無制限 | [確定(命令)] |
| タブ | 次の **75px** タブストップへ（`0x575F6F..0x575F82`、`0x1b4e81b5`＝round(2^35/75) と `0x4b`=75） | [確定(命令)] |

- **#218 への含意**: 折返しは (a) 空白・`~` を候補化 → (b) `幅 > wrapwidth` で最後の候補に折る → (c) 候補が無ければ語中で文字分割＋`-`。幅は `params+8` = 生 wrapwidth（race_name 425）、境界は排他。`~` は非描画のソフトハイフンで、折ると `-` になる。行数の上限は `params+0x14`（wraplines/ wraplimit 系）で、`params+0xc` ではない。

---

## 陰性対照

- **A. 幅 425 と 200 で改行位置が変わること**（依頼の指定）。`v679_probe5.py`（命令列 `0x575ED0` ループの複製・1 グリフ 20px の合成メトリクス、`D:\re\out\v679_05.txt`）:
  ```
  wrap= 425  'The quick brown fox jumps over the lazy dog'
             breaks=[(19, 'space'), (39, 'space')]
  wrap= 200  'The quick brown fox jumps over the lazy dog'
             breaks=[(9, 'space'), (19, 'space'), (30, 'space'), (40, 'space')]
  ```
  → 同じ文字列で幅のみ変えると改行数・位置が変わる。既定ピクセル折返しではない。根拠は命令側にもある: 折返し判定は `0x576019 cmp ebx,[eax+8]` の **`[eax+8]`（= `params+8`）依存**で、`0x575FDF add ebx,eax` の積算値と比較される。幅が変われば分岐結果が変わる。`[確定(命令)]`
- **B. 「語分割のみ」の反証（1 語が長すぎる場合）**: `0x575ED0` ループには、候補（空白・`~`）が無くても `0x57613F` で `-`＋改行を挿入する経路がある（`0x57617A mov byte [esi+edi-1],0x2d`）。`v679_05.txt` の `'Supercalifragilisticexpialidocious'` は wrap=200 で 3 か所 `char-split(-)`、wrap=2000 で 0 か所。→ **「語分割だけ」ではない**。`[確定(命令)]`
- **C. 収まる文字列で改行が入らないこと**: `0x57601C jle 0x576226` により、行幅が上限以下の間は改行挿入（`0x576075`/`0x576176`）に到達しない。`v679_05.txt` の wrap=2000 で `breaks=[]`。`[確定(命令)]`
- **D. `~` がソフトハイフンであること**: `0x57622A cmp al,0x7e; 0x57622C je 0x576246`（`~` を書かない）と、折返し時の `0x576079 mov byte [ebp],0x2d`（`-` を書く）。→ `~` は「見えないが折ると `-` になる」位置指定子。`v679_05.txt` の `'soft~hyphenated~compound'` は `soft-\nhyphenated-\ncompound`（`~` は残らない）。`[確定(命令)]`

注: A〜D のうち A/C/D の実出力は命令列を写した複製による（原作 EXE の実行ではない、`v679_05.txt`）。分岐条件そのものは `v679_01.txt` の命令アドレスで示した。

---

## 未確定

- **U-1. trait ↔ フィールドの対応**: `FUN_00592390` は `0xFD4`（wrapwidth, `0x5923E6`）・`0xFD5`（wraplimit, `0x5923FB`）・`0xFD6`（wraplines, `0x592410`）・`0xFD1`（justify, `0x592425`）・`0xFD3`（font, `0x59243A`）を読む。`params+8 = 生 wrapwidth` は v667 で確定。**`params+0x14`（本体が行数上限として読む）に `0xFD5` と `0xFD6` のどちらが入るかは未確定**（`FUN_00576670` の 9 push → ctor 5 引数の対応で、arg4=`P6` の値と `FUN_00592390` 側の絶対 slot まで閉じていない）。`[部分確定]`
- **U-2. `params+0xc` の用途**: 本体でクランプ以外に読まれない。`params+0x10`/`params+0x14` は最終パス（`0x5762D1`/`0x5762E5`/`0x5762EA`）で「保持する行範囲 `[+0x10, +0x14)`」としても読まれる（`0x5762E5 cmp ecx,[edx+0x10]`、`0x5762EA cmp ecx,[edx+0x14]`）。`params+0xc` がこの範囲指定に関わるかは未確認。`[未確定]`
- **U-3. 折返し候補のオフセット `[esp+0x3c]` の下限端ケース**: 行頭の候補・`0x576143 cmp [esp+0x20],ecx`（出力容量）分岐の完全条件。`[未確定]`
- **U-4. race_name の font index**: 行送り補正（font3 +6）が race_name で効くか（font=3 か否か）は XML の `<font>` と `0xFD3` の実行値に依存。`[未確定]`

---

## 参照

- 関数: `FUN_00575b40`（折返し本体 `0x575B40`）, `FUN_00576670`（layout `0x576670`）, `FUN_00575610`（params ctor `0x575610`, `ret 0x14`）, `FUN_00592390`（text tile layout `0x592390`）, `FUN_00583dd0`（SetWrapWidth = wrapwidth−5、v667 追補 4）。
- ctor フィールド（`v679_02.txt` 末尾）: `0x575666 mov [esi+8],eax`(arg1) / `0x57566D mov [esi+0xc],ecx`(arg2) / `0x575677 mov [esi+0x10],edx`(arg3) / `0x575674 mov [esi+0x14],eax`(arg4) / `0x57567D mov byte [esi+0x1c],cl`(arg5) / `0x575693 ret 0x14`。
- データ: `0xA6A2CC`("wrapwidth")→`0xFD4`, `0xA6A2D8`("wraplines")→`0xFD6`, `0xA6A2E4`("wraplimit")（v667 §0-1）。trait 読出: `0x5923E6/FD4`, `0x5923FB/FD5`, `0x592410/FD6`, `0x592425/FD1`, `0x59243A/FD3`。
- 前裁定: `tmp/re/v667_wrap_break_rule.md`（幅 425 = `params+8` = `ftol(0xFD4)`。`renderer+0xc`=420 は fit 述語 `FUN_0057de00` 専用）。
- port 現状（読みのみ）: `app/src/main/cpp/ui/menu_text_component.h`（`wrap_width_` を持つが「Multi-line wrapping is not implemented yet」と明記）/ `app/src/main/cpp/ui/text_wrap.cpp`（共有 greedy word wrap。**`~` ソフトハイフン未実装、文字分割に `-` 無し、`幅 > maxWidth` で折る点のみ一致**）/ `app/src/main/cpp/ui/menu_ui_builder.cpp:127`（`wrap_width` = trait 生値 = 425）。

## 来歴

- 2026-12-04: R6b として新規作成。`FUN_00575b40` の全量を capstone で再逆アセンブルし、`esp` 記号追跡で frame slot を絶対化（`final delta = -1236` = frame `0x4d4`）。これにより「本体が行数上限として読むフィールド = `params+0x14`」を命令で確定させ、v667 の `params+0xc` 帰属に食い違いがあることを記録した。分割規則・境界・行送りは v667 を追認。`%TEMP%` 不使用、既存ファイルは上書きせず新規 `v679_wrap_rules.md`。

---

## 追補 v679-2 — `params` 各フィールドの同定・行数上限到達時の挙動・空白なし文字列（#218）

- 依頼: v679 追補（**効くチケット: `#218`**）。U-1/U-2 を閉じる。v667 §3 の「`[eax+0xc]` が行数上限」を命令で再点検し、`params+0xc` の同定・上限到達時の挙動・空白も `~` も無い文字列の挙動を確定する。本章は既存 §0〜§5 を置き換えない（既存本文・既存 §未確定 は不変）。
- 手段: **capstone 5.0.7**（`uv run --with capstone python`）。probe/出力（すべて `EXIT=0`、`%TEMP%` 不使用、`D:\re\` 配下）:

| probe | 出力 | 内容 |
|---|---|---|
| `D:\re\v679_probe6.py` | `D:\re\out\v679_06.txt` | `FUN_00592390` の esp 記号追跡＋局所レジスタ解決（frame store の絶対 slot・layout の 9 引数）／wrap 本体の `+8/+0xc/+0x10/+0x14/+0x1c` タッチ列挙 |
| `D:\re\v679_probe7.py` | `D:\re\out\v679_07.txt` | `FUN_00592390` 本体の全命令＋running esp delta（slot 再利用の目視用） |
| `D:\re\v679_probe8.py` | `D:\re\out\v679_08.txt` | `wrapwidth/wraplines/wraplimit` の trait 登録サイト（`0x58AE5D..0x58AE8B`） |
| `D:\re\v679_probe9.py` | `D:\re\out\v679_09.txt` | 単一呼出元・wrap struct への書込み列挙・陰性対照（空白あり/なし、`wraplines`/`wraplimit`） |

- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。「知り方」は散文にのみ記す。

---

### 事実

#### A. `params` の各フィールドの同定 `[確定(命令)]`

`params`（引数1、`FUN_00575b40` の `[esp+0x14]`＝絶対 slot `E-1224`）は、`FUN_00576670` が `FUN_00575610`（ctor）で組み立てる。ctor のフィールド対応（`v679_02.txt` 末尾）は `arg1→+8` / `arg2→+0xc` / `arg3→+0x10` / `arg4→+0x14` / `arg5→+0x1c`（`0x575666/0x57566D/0x575677/0x575674/0x57567D`、`ret 0x14`）。

**上流の slot 同定（`v679_06.txt`、capstone＋esp 記号追跡＋`ftol` 連鎖の解決）**。`FUN_00592390`（entry esp = `E`）の frame store:

```
@00592402  E-156 = ftol(0xFD4)      ; mov [esp+0x20],eax  (delta -0xBC)
@00592417  E-140 = ftol(0xFD5)      ; mov [esp+0x30],eax
@0059242c  E-144 = ftol(0xFD6)      ; mov [esp+0x2c],eax
@00592441  E-132 = ftol(0xFD1)      ; mov [esp+0x38],eax
```

**layout `FUN_00576670` の 9 引数（`0x592714 call`、callee esp = `E-224`、arg *i* = `esp+4i`）**:

| arg | slot | 値（解決結果） | 由来命令 |
|---|---|---|---|
| arg1 | `E-220` | `&E-152`（文字列バッファ） | `0x592706 lea eax,[esp+0x40]` |
| arg2 | `E-216` | `&E-156`（= &wrapwidth） | `0x592701 lea edx,[esp+0x38]` |
| arg3 | `E-212` | `&E-140`（= &wraplimit） | `0x5926fc lea ecx,[esp+0x44]` |
| arg4 | `E-208` | `0`（リテラル） | `0x5926fb push ebx`（`ebx=0`） |
| arg5 | `E-204` | `[E-144]`（= wraplines） | `0x5926f6 mov eax,[esp+0x38]` |
| arg6 | `E-200` | `[E-132]`（= justify） | `0x5926e5 mov edx,[esp+0x34]` |
| arg7 | `E-196` | `0xa` | `0x5926f0 push 0xa` |
| arg8 | `E-192` | `&E-108` | `0x5926eb lea ecx,[esp+0x50]` |
| arg9 | `E-188` | `1` | `0x5926e9 push 1` |

**layout → ctor `FUN_00575610`（`0x57670e call`）の 5 引数**。push 順（`0x576700..0x576709`）は `[arg7=0xa]`, `[arg5val]`, `[arg4=0]`, `[*arg3]`, `[*arg2]`、ctor は最後の push を arg1 として読む:

```
0x5766fc mov ebp,[esp+0x78]   ; ebp = arg2 = &wrapwidth
0x5766ee mov ecx,[esp+0x8c]   ; ecx = arg7 = 0xa
0x5766f5 mov edx,[esp+0x80]   ; edx = arg4 = 0
0x576700 push ecx             ; #1  0xa        -> arg5
0x576701 mov ecx,[ebp]        ; ecx = *arg2 = wrapwidth
0x576704 push eax             ; #2  arg5val    -> arg4   (eax = [esp+0x84]=arg5, 0なら0x7fffffff @0x5766cc)
0x576705 mov eax,[esi]        ; esi = arg3 = &wraplimit ; eax = *arg3 = wraplimit
0x576707 push edx             ; #3  0          -> arg3
0x576708 push eax             ; #4  *arg3      -> arg2
0x576709 push ecx             ; #5  *arg2      -> arg1
0x57670a lea ecx,[esp+0x50]   ; this = &params
0x57670e call 0x575610
```

**trait 登録（`v679_08.txt`、実文字列で確認）**:

```
0x58AE5D push 0xFD5 ; 0x58AE62 push 0xA6A2E4 ("wraplimit") ; call 0x58A0A0
0x58AE6E push 0xFD6 ; 0x58AE73 push 0xA6A2D8 ("wraplines") ; call 0x58A0A0
0x58AE7F push 0xFD4 ; 0x58AE84 push 0xA6A2CC ("wrapwidth") ; call 0x58A0A0
```

→ `0xFD4 = wrapwidth` / `0xFD5 = wraplimit` / `0xFD6 = wraplines`。

**本体が読むフィールド（`v679_06.txt` の `+8/+0xc/+0x10/+0x14/+0x1c` タッチ列挙）**:

| フィールド | ctor 引数 | 入力元 trait | 本体での読み |
|---|---|---|---|
| `params+8` | arg1 = `*arg2` | `wrapwidth`(0xFD4) | 折返し閾値 `0x576019 cmp ebx,[eax+8]` |
| `params+0xc` | arg2 = `*arg3` | `wraplimit`(0xFD5) | **クランプ以外に読みなし**（`0x575B84`/`0x575B89` のみ） |
| `params+0x10` | arg3 = `0` | なし（リテラル 0） | `0x5762d1 cmp [ecx+0x10],0`（0 のため後段コピーを常に skip） |
| `params+0x14` | arg4 = `arg5val` | `wraplines`(0xFD6) | `0x575bfc` → slot `E-1160` → `0x57625E`（行数上限）／`0x5762ea` |
| `params+0x1c` | arg5 = `0xa` | なし（リテラル） | 改行文字 `0x575eef cmp al,[edx+0x1c]` |

- `params` は入出力兼用: 本体末尾で `params+8`（最大行幅 `0x5763bd`）・`+0xc`（高さ `0x5763ca`）・`+0x10`（0 固定 `0x5763cd`）・`+0x14`（行数 `0x5763d4`）・`+0x18`（出力長 `0x5763d7`）が上書きされる。冒頭のクランプ（`0x575B84`）は**入力** `wraplimit` を ≤0 のとき `0x7fffffff` に正規化するだけ。ctor の E8 呼出元は `0x57670E` の 1 件のみ（`v679_09.txt`）、layout の呼出元は `0x592714` の 1 件のみ。よって `params+0x10` は常に 0、`params+0xc`（wraplimit）は本体で素通り。

#### B. 行数上限到達時の挙動 — 打ち切り（省略記号なし）`[確定(命令)]`

上限判定の入力は `params+0x14`（= wraplines）。`0x575bfc mov eax,[edx+0x14]`（`edx`=params）→ `0x575c10 mov [esp+0x64],eax`、この slot は `E-1160`。ループの `[esp+0x5c]` も `E-1160`（同一 slot）。

```
0057625e  cmp   dword ptr [esp + 0x5c], 0        ; = params+0x14 (wraplines)
00576263  jle   0x576273                          ; <=0 なら無効（無制限）
00576265  mov   edx, dword ptr [esp + 0x5c]
00576269  cmp   dword ptr [esp + 0x2c], edx       ; [esp+0x2c] = 出力済み行数
0057626d  jle   0x576273                          ; 行数 <= 上限 なら続行
0057626f  test  esi, esi                          ; esi = 現在行に書いた文字数
00576271  ja    0x57628a                          ; >0 なら打ち切りへ
00576273  mov   eax, dword ptr [esp + 0x44]       ; （続行）入力 index
...                                               ;   0x575ed0 へ戻る / 末尾なら 0x5762c8
0057628a  mov   cl, byte ptr [esi + edi]          ; 打ち切り: 現在位置の文字
0057628d  mov   eax, dword ptr [esp + 0x1c]       ; params
00576291  cmp   cl, byte ptr [eax + 0x1c]         ; 改行文字か
00576294  je    0x5762a8
00576296  mov   al, byte ptr [eax + 0x1c]
005762a0  sub   esi, 1
005762a3  cmp   byte ptr [esi + edi], al          ; 直前の改行文字まで後退
005762a6  jne   0x5762a0
005762a8  mov   edx, dword ptr [esp + 0x38]
005762ac  fild  dword ptr [esp + 0x24]
005762b0  mov   byte ptr [esi + edi], 0           ; NUL で終端（＝超過行を捨てる）
...  0x5762bf call 0x9828c0 ; 0x5762c4 mov [esp+0x24],eax ; 0x5762c8 ...
```

- 分岐先は `0x57628A`。最後の改行文字まで `esi` を戻して `0x5762B0 mov byte [esi+edi],0` で **NUL 終端**する。→ **超過した行を丸ごと捨てる「打ち切り」**。省略記号（`.`=`0x2e` の書込みなし）も、最終行へ詰め直す処理も無い。
- 0x576273（続行側）は `[esp+0x44] += 1; cmp [esp+0x44],[esp+0x40]; jb 0x575ed0` で走査を続け、末尾で `0x57628a`（既に確定）側の出力後処理 `0x5762c8` に落ちる。

#### C. 空白も `~` も無い文字列 — 文字分割＋`-` `[確定(命令)]`

```
00576022  mov  eax, dword ptr [esp + 0x3c]        ; 最後の改行候補の出力位置（0=無し）
00576026  test eax, eax
00576028  je   0x57613f                            ; 候補が無ければ文字分割経路
...
0057613f  mov  ecx, dword ptr [esp + 0x34]         ; （容量チェック）
00576143  cmp  dword ptr [esp + 0x20], ecx
00576147  jb   0x57615f
...                                                ; 0x576149..0x57615b: バッファ再確保
0057615f  mov  dl, byte ptr [esi + edi]
00576166  mov  al, byte ptr [esi + edi - 1]
0057616e  mov  byte ptr [esi + edi + 1], al        ; 退避 2 バイトを +1/+2 へ
00576172  mov  byte ptr [esi + edi + 2], dl
00576176  mov  byte ptr [esi + edi], 0xa           ; '\n'
0057617a  mov  byte ptr [esi + edi - 1], 0x2d      ; '-'
```

- 改行候補 `[esp+0x3c]` は行頭で `0x575f62 mov [esp+0x3c],ebx`（`ebx=0`）にクリアされ、空白 `0x575FE1`・`~` `0x575FFB` で初めて `0x576011 mov [esp+0x3c],esi` が入る。→ **空白も `~` も無い文字列は候補 0 のまま**なので `0x576028 je 0x57613f` が取られる。
- `0x576176`（`\n`）と `0x57617A`（`-`）で **文字分割＋`-`**。v679 §2 の追認。

---

### 判定

| 問い | 答え | ラベル |
|---|---|---|
| `params+0xc` は何か | **`wraplimit`(0xFD5)**。本体では冒頭クランプ（`0x575B84`/`0x575B89`）以外に読まれない。**行数上限ではない** | [確定(命令)] |
| 行数上限のフィールド | **`params+0x14` = `wraplines`(0xFD6)**（`0x575bfc`→slot `E-1160`→`0x57625E`） | [確定(命令)] |
| `params+0x10` | ctor arg3 = リテラル `0`。`0x5762d1 cmp [ecx+0x10],0` の行範囲開始行。この唯一の呼出元では**常に 0**（0x5762d1 の後段コピーは死路） | [部分確定] |
| 行数上限到達時 | **打ち切り**。`0x57625E` → `0x57628A` → 最後の改行へ後退 → `0x5762B0 mov byte [esi+edi],0`（超過行を捨て NUL 終端）。省略記号なし・詰め直しなし | [確定(命令)] |
| 空白も `~` も無い文字列 | **文字分割＋`-`**（`0x576022`→`0x576028 je 0x57613f`→`0x576176`/`0x57617A`） | [確定(命令)] |

- **#218 への含意（訂正）**: v667 §3 の「`[eax+0xc]` が行数上限」は誤り。正しくは `params+8 = wrapwidth`(0xFD4)、`params+0xc = wraplimit`(0xFD5)、`params+0x14 = wraplines`(0xFD6) で、**本体が行数上限として読むのは `params+0x14`（wraplines）**。`params+0xc`（wraplimit）は本体で使われない。port が「行数上限」を実装するなら `wraplines`(0xFD6) 側を使うこと（`wraplimit` ではない）。上限到達時の見た目は**末尾の行が消える（打ち切り）**で、`…` ではない。

---

### 陰性対照

- **A. `params+0xc` が行数上限判定（`0x57625E`）に効かないこと**。同じ追跡手法で両フィールドを辿ると、**`params+0x14` だけが分岐に到達し、`params+0xc` は到達しない**:
  - `params+0x14`: `0x575bfc mov eax,[edx+0x14]`（`edx`=params, `E-1224`）→ `0x575c10 mov [esp+0x64],eax`（絶対 **`E-1160`**）→ `0x57625e cmp [esp+0x5c],0`（ループ esp でも絶対 **`E-1160`**）。同一 slot に接続される（`v679_02.txt` / `v679_06.txt`）。
  - `params+0xc`: wrap 本体の `[reg+0xc]` の read は `0x575b84 cmp [eax+0xc],ebx`（クランプ）だけで、`E-1160` へは接続しない（`v679_06.txt` のタッチ列挙）。
  - 補強（replica `v679_probe9.py`、命令列を写した複製）: 同じ文字列で `wraplimit` を 0 と 999 に振っても出力不変、`wraplines` を 2 と 3 に振ると出力（行数）が変わる。
    ```
    wraplines=2 wraplimit=0    out='aa bb cc\ndd ee ff'
    wraplines=2 wraplimit=999  out='aa bb cc\ndd ee ff'
    wraplines=3 wraplimit=0    out='aa bb cc\ndd ee ff\ngg hh ii'
    wraplines=3 wraplimit=999  out='aa bb cc\ndd ee ff\ngg hh ii'
    ```
    `[確定(命令)]`（A の slot 同定は命令、replica は補助）。
- **B. 空白あり／なしで分割経路が変わること**（`v679_probe9.py`、命令列の複製・1 グリフ 20px、wrap=200）:
  - `'aa bb cc dd ee ff gg'` → `kinds=['space']` / `out='aa bb cc\ndd ee ff\ngg'`
  - `'aaabbccddeeffgg'`（空白・`~` 無し）→ `kinds=['char-split(-)']` / `out='aaabbccdde-\neffgg'`
  - → 空白があると `0x5760D9`（空白折返し）側、無いと `0x57613F`（文字分割）側。分岐条件そのものは `0x576026 test eax,eax; 0x576028 je 0x57613f`。`[確定(命令)]`
- **C. 収まる文字列で打ち切り／改行が入らないこと**: `0x57601C jle 0x576226` で `幅 > params+8` のときだけ折り返し処理に到達する。`v679_05.txt` の wrap=2000 は `breaks=[]`。打ち切りは `[esp+0x2c] > params+0x14` のときのみ `0x576271 ja 0x57628a` に到達。`[確定(命令)]`

注: B/C の数値出力は命令列を写した複製による（原作 EXE の実行ではない）。分岐条件は `v679_01.txt`/`v679_06.txt` の命令アドレスで示した。

---

### 未確定

- **U-5. `params+0x10` の意図**: 唯一の呼出元がリテラル 0 を渡すため、`0x5762d1`/`0x5762e5` の行範囲コピーは常に skip される。フィールドの本来の用途（行範囲の開始行と推定）と、0 以外が入る経路の有無は未確認。`[部分確定]`
- **U-6. マルチバイト文字列での文字分割**: 本体は `[esp+0x12]` の 1 バイトで glyph を引き（`0x575FB3..`）、`-`/`\n` を byte 位置へ挿す（`0x576176`/`0x57617A`）。CJK などの多バイト文字を含む場合、文字の途中で割れる可能性があるが、入力のエンコード（`&entity;` 前処理 `0x575C8A` 後のバッファ）と race_name が ASCII のみかは未確認。`[未確定]`
- **U-7. `params+8`/`+0xc`/`+0x14` の出力再利用の読み手**: 本体末尾でこれらが最大行幅・高さ・行数へ上書きされ（`0x5763bd`..`0x5763d4`）、layout が `[ebp]`/`[esi]`（= `E-156`/`E-140`）へ書き戻す（`0x576740`/`0x576743`）。その下流（tile 寸法 `[edi+0x54/0x58/0x5c]`）との対応は未確認。`[未確定]`

---

### 来歴

- 2026-12-04: v679 追補（R6b-2、`#218`）。capstone 5.0.7 で `FUN_00592390` の frame を esp 記号追跡＋局所レジスタ解決（`v679_probe6.py`／`v679_07.txt`）し、layout の 9 引数を絶対 slot へ解決。ctor `FUN_00575610` の 5 引数対応（`v679_02.txt`）と trait 登録（`v679_probe8.py`／`v679_08.txt`：0xFD4=wrapwidth, 0xFD5=wraplimit, 0xFD6=wraplines）から `params+8=wrapwidth` / `params+0xc=wraplimit` / `params+0x10=0` / `params+0x14=wraplines` / `params+0x1c=0x0a` を確定。行数上限の分岐先 `0x57628A` と `0x5762B0` の NUL 終端（打ち切り、省略記号なし）、空白なし経路 `0x57613F`→`0x576176`/`0x57617A`（文字分割＋`-`）を命令で示した。これにより **v667 §3 の「`[eax+0xc]`＝行数上限」を訂正**（§A・§判定）。既存本文は不変、`%TEMP%` 不使用、追記のみ。

---

## 追補 v679-3 — `0x575B84` の実体：実効折返し幅は `wraplimit` で clamp されない（#218）

- 依頼: v679 追補3。`FUN_00575b40` prologue の `0x575B81`（`+8` ≤ 0 → `0x7fffffff`）と `0x575B84` の実体。疑義「`wraplimit`（`params+0xc`）が `0x575B84` で clamp に使われるなら実効折返し幅は `min(425, wraplimit)` になる」を命令で検証する。**効くチケット: #218**。本章は既存本文（§0〜§5・追補 v679-2）を置き換えない（不変）。
- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、image base `0x400000`）`[命令]`。
- 手段: **capstone 5.0.7**（`uv run --with capstone python`）。線形逆アセンブル＋生バイト＋ `[reg+disp]` オペランド列挙。
- probe / 出力（すべて `EXIT=0`、`%TEMP%` 不使用、成果物は `D:\re\` 配下）:

| probe | 出力 | 内容 |
|---|---|---|
| `D:\re\v679_probe10.py` | `D:\re\out\v679_10.txt` | prologue 生バイト＋線形逆アセンブル、`[reg+8/0xc/0x10/0x14]` 全タッチ列挙 |
| `D:\re\v679_probe11.py` | `D:\re\out\v679_11.txt` | prologue 復号、`[reg+0xc]`/`[reg+8]` read 列挙、clamp を写した replica 陰性対照 |

- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。「知り方」は散文にのみ記す。

---

### 事実

#### A. prologue は 3 フィールドを各々「0 と比較」して独立に clamp する `[確定(命令)]`

`0x575B77..0x575B94` の命令と生バイト（`v679_10.txt` の PROLOGUE／RAW セクション）:

| addr | bytes | asm | 意味 |
|---|---|---|---|
| 00575b77 | `39 58 08` | `cmp dword ptr [eax+8], ebx` | `params+8` を 0 と比較 |
| 00575b7a | `ba ff ff ff 7f` | `mov edx, 0x7fffffff` | 上限値 `0x7fffffff` を `edx` へ |
| 00575b7f | `7f 03` | `jg 0x575b84` | `+8 > 0` なら skip |
| 00575b81 | `89 50 08` | `mov dword ptr [eax+8], edx` | **`+8` の clamp 本体**（≤0 → `0x7fffffff`） |
| 00575b84 | `39 58 0c` | `cmp dword ptr [eax+0xc], ebx` | **`+0xc` を 0 と比較**（`+8` とは比較しない） |
| 00575b87 | `7f 03` | `jg 0x575b8c` | `+0xc > 0` なら skip |
| 00575b89 | `89 50 0c` | `mov dword ptr [eax+0xc], edx` | `+0xc` の clamp 本体（≤0 → `0x7fffffff`） |
| 00575b8c | `39 58 14` | `cmp dword ptr [eax+0x14], ebx` | `+0x14` を 0 と比較 |
| 00575b8f | `7f 03` | `jg 0x575b94` | `+0x14 > 0` なら skip |
| 00575b91 | `89 50 14` | `mov dword ptr [eax+0x14], edx` | `+0x14` の clamp 本体（≤0 → `0x7fffffff`） |

- `ebx = 0`（`0x575b64 xor ebx,ebx`）。`edx = 0x7fffffff` は `0x575b7a` で 1 回だけ設定され、3 つの clamp すべてで再利用される。**`+8` と `+0xc` を相互比較する命令は存在しない**（`0x575b84` は `[eax+0xc]` と `ebx`(0) の比較）。
- `eax` = params。prologue `0x575b6d mov [esp+0x14],eax` の絶対 slot は **`E-1224`**（`v679_02.txt` 行 73）。wrap ループの閾値は `0x576015 mov eax,[esp+0x1c]`（絶対 slot **`E-1224`**、`v679_02.txt` 行 78）→ `0x576019 cmp ebx,[eax+8]`。よって **clamp の `[eax+8]` と閾値の `[eax+8]` は同一フィールド（`params+8`）**。
  - 検算（python）: `0x575b6d` の esp = `E-0x4dc`、`E-0x4dc+0x14 = E-1224`。prologue の `0x575bc4 [esp+0x1c]` は esp が 8 低く **`E-1216`**（ftol 結果を入れる**別スロット**）で、loop の `[esp+0x1c]`（`E-1224`）とは別物。

#### B. `params+0xc` を「読む」命令は `0x575B84` のみ `[確定(命令)]`

関数全体（`0x575b40..0x5763f7`）で `[reg+0xc]` を含む命令は 3 件のみ（`v679_11.txt` §2 / `v679_10.txt` のタッチ列挙）:

- `0x575b84 cmp [eax+0xc], ebx`（**唯一の read** = clamp の比較）
- `0x575b89 mov [eax+0xc], edx`（clamp の store）
- `0x5763ca mov [ebx+0xc], edx`（末尾の**別オブジェクト**への出力書込み。read ではない）

→ `params+0xc`（`wraplimit`）を読む命令は `0x575b84` 以外に無い（v679-2 §A の再確認）。

#### C. 折返し閾値は `params+8` だけを見る `[確定(命令)]`

- `0x576019 cmp ebx,[eax+8]; 0x57601c jle 0x576226`（`v679_10.txt` FULL の 380 行目付近）。`ebx` = 積算幅、`[eax+8]` = clamp 済み `params+8`。→ **`params+0xc` は閾値計算に入らない**。
- `callers_of(0x575B40) = ['0x576724']` の 1 件のみ（`v679_10.txt` 行 2）。別経路で `+0xc` を width として使う呼出は無い。

---

### 判定

| 問い | 答え | ラベル |
|---|---|---|
| `0x575B84` は何と比較するか | **`[eax+0xc]`（`params+0xc` = wraplimit）を `ebx`(=0) と比較**。`+8` とは比較しない（生バイト `39 58 0c`） | [確定(命令)] |
| `0x575B84` の分岐先 | `jg 0x575b8c`（`+0xc > 0` なら clamp を skip）。`+0xc ≤ 0` なら `0x575b89 mov [eax+0xc], edx` で `0x7fffffff` | [確定(命令)] |
| `wrapwidth > wraplimit` のとき | **どちらも落とさない／無視もしない**。`+8` と `+0xc` は独立に「≤0 → `0x7fffffff`」されるだけ。`+0xc` は本体で読み返されない | [確定(命令)] |
| `+0xc` が 0 のとき | `0x575b89` で `0x7fffffff` に正規化（意味は「無制限」だが、そもそも本体で未使用） | [確定(命令)] |
| 折返し候補・境界 | 変化なし（v679 §1・追補 v679-2 の追認） | [確定(命令)] |

- **実効幅 = `wrapwidth`（`params+8`）。`wrapwidth ≤ 0` のときのみ `0x7fffffff`（実質無制限）。`min(wrapwidth, wraplimit)` ではない。`wraplimit`（`params+0xc`）は関与しない。** → race_name では **実効幅 = 425**（`params+8` = `ftol(0xFD4)`、v667）。
- **#218 への含意**: 追補 v679-2・v667 の「race_name の折返し幅 = 425（`params+8`）」は**正しい**。`0x575B84` は `wraplimit` を 0 と比べるだけで、`+8` を `+0xc` に落とす経路は無い。**port の 425 定数化は妥当**。ただし原作挙動として「`wrapwidth ≤ 0` なら無制限（`0x7fffffff`）」の正規化は残すこと（`425` は >0 なので race_name では発火しない）。

---

### 陰性対照

- **A. `wraplimit` を 0 / 425 / 100 / 999 と振っても折返しが変わらない（`min` の反証）**。prologue の 3 clamp をそのまま写した replica（`v679_probe11.py` → `v679_11.txt`、命令列の複製・1 グリフ 20px、`'The quick brown fox jumps over the lazy dog'`）:

  ```
  [A] +8=425 固定、+0xc を変化:
      +8=425 +0xc=0   (-> 2147483647)  breaks=[(19,'space'),(39,'space')]
      +8=425 +0xc=425 (-> 425)         breaks=[(19,'space'),(39,'space')]
      +8=425 +0xc=100 (-> 100)         breaks=[(19,'space'),(39,'space')]
      +8=425 +0xc=999 (-> 999)         breaks=[(19,'space'),(39,'space')]
  ```

  `+0xc=100`（`+8` より小さい）でも breaks は `+8=425` と同一。**もし `min(425, wraplimit)` なら `+0xc=100` は下記 `[B]` の `+8=100` と同じ 8 分割になるはずだが、ならない**。→ `wraplimit` は実効幅に関与しない。`[確定(命令)]`（分岐条件は命令、replica は補助）。
- **B. `+8` を振ると折返しが変わる（幅の決定因子は `+8`）**。同 replica、`+0xc=425` 固定:

  ```
  [B] +8 を変化、+0xc=425 固定:
      +8=425 (-> 425) breaks=[(19,'space'),(39,'space')]                          ; 2 分割
      +8=100 (-> 100) breaks=[(3,..),(9,..),(16,..),(21,..),(27,..),(33,..),(37,..),(42,..)]  ; 8 分割
      +8=60  (-> 60)  breaks=[13 個（char-split(-) を含む）]
  ```

  → 折返しは `+8` のみの関数。`[確定(命令)]`
- **C. `+0xc` を読む命令が 1 件だけであること**（§B の列挙）。`params+0xc` の read は `0x575b84` のみ。他は store（`0x575b89`）と別オブジェクト書込み（`0x5763ca`）。`[確定(命令)]`
- 注: A/B の数値は命令列を写した複製（原作 EXE の実行ではない）。分岐条件そのものは `v679_10.txt` のアドレス・生バイトで示した。

---

### 未確定

- **U-8. `wraplimit`（0xFD5）の本来の用途**: wrap 本体では読まれない（`0x575b84` の clamp のみ）。ゲーム側の別経路（tile 寸法など）で使われる可能性は未確認。`[未確定]`
- **U-9. `+0x14`（wraplines）clamp との関係**: 本追補は `0x575B84`（`+0xc`）に限定。`+0x14` の clamp は同型（`0x575b8c..0x575b91`）であることを確認したが、`+0xc` を「行数系」として読む第三の呼出経路の有無は呼出元 1 件の範囲では未確認。`[部分確定]`

---

### 来歴

- 2026-12-04: v679 追補3（R6b-3、`#218`）。`FUN_00575b40` prologue を capstone 5.0.7 で生バイト付き再逆アセンブル（`v679_probe10.py`／`v679_10.txt`）し、`0x575B84` が `[eax+0xc]` を `ebx`(=0) と比較する命令（`39 58 0c`）であり `+8` との相互比較が存在しないことを確定。`esp` 絶対スロット（params = `E-1224`、`v679_02.txt` 行 73/78）で clamp の `[eax+8]` と閾値 `0x576019` の `[eax+8]` が同一フィールドであることを示した。`params+0xc` の read は `0x575b84` の 1 件のみ（`v679_11.txt` §2）。prologue の clamp を写した replica（`v679_probe11.py`）で `+0xc` を 0/425/100/999 と振っても出力不変、`+8` を振ると出力が変わることを示し、**実効幅 = `wrapwidth`（`min` ではない）** を確定した。既存本文は不変、`%TEMP%` 不使用、追記のみ。
