id: v667
title: v667 裁定書 — chargen テキストの折り返し規則（wrapwidth 0xFD4 / #218）
claim: 注: 依頼は v663 を指定していたが、v663 は既存の Random/Reset 裁定（tmp/re/v663_random_reset_impl_ruling.md）が使用中のため、衝突規則に従い次番 **v667** へずらした。
status: confirmed
kind: 裁定
targets: 0xFD4, 0x576019, 0x583DD0, 0x9828C0, 0x576226, 0x8ec, 0xFD6, 0x401aa0, 0x401e20, 0x583DD7, 0x588BD0, 0x592714
evidence: 確定(命令), 確定(XML), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0xFD4, status: hypothesis, text: "# v667 裁定書 — chargen テキストの折り返し規則（wrapwidth 0xFD4 / #218）"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（`D:\\Cargo\\Ghidra\\temp\\Oblivion_Steam版\\Oblivion.exe`、7,898,624 B、image base `0x400000`）と `D:\\re\\race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe` — 正典一致）。"}
  - {target: 0xFD4, status: hypothesis, text: "### 0. wrapwidth trait（0xFD4）から折返し関数までの経路 `[確定(命令)]`"}
  - {target: 0xA6A2CC, status: hypothesis, text: "1. **trait 登録**: `wrapwidth`(`0xA6A2CC`) → trait **`0xFD4`**（`0x58AE7F push 0xFD4; 0x58AE84 push 0xA6A2CC; 0x58AE8B call 0x58A0A0`）。`wraplines`(`0xA6A2D8`) → `0xFD6`。`wraplimit`(`0xA6A2E4`) は別 trait。"}
  - {target: 00592390, status: hypothesis, text: "2. **text tile のレイアウト**: `FUN_00592390`（`0x592390`）が `0x5923E6 push 0xFD4; call 0x588BD0`（GetFloat）→ `0x5923F6 call 0x9828C0`（float→int）で wrapwidth を int 化。同関数は font(`0xFD3`)・wraplines(`0xFD6`)・justify(`0xFD1`)・string(`0xFDE`) も読む。"}
  - {target: 00592FB0, status: hypothesis, text: "3. **text オブジェクトへの設定**: `FUN_00592FB0`（`0x592FB0`）が `0x592FEF push 0xFD4` → int 化 → `0x593005 call 0x583DD0`。**`FUN_00583dd0` = SetWrapWidth**: `0x583DD7 add eax,-5; 0x583DDA mov [esi+0xc],eax` → **実効幅 = wrapwidth trait − 5**。"}
  - {target: 00592390, status: hypothesis, text: "4. **レイアウト/折返し**: `FUN_00592390` が `0x592714 call 0x576670`（layout）→ `FUN_00576670` が `0x576724 call 0x575B40`（**折返し本体**）。"}
  - {target: 00575b40, status: hypothesis, text: "- `FUN_00575b40` の E8 呼出元は `0x576724` の 1 件のみ。`FUN_00576670` の E8 呼出元は `0x592714` の 1 件のみ。"}
  - {target: 00575b40, status: hypothesis, text: "### 1. 折返し本体 `FUN_00575b40`（`0x575B40`）`[確定(命令)]`"}
  - {target: 0x576015, status: hypothesis, text: "- **閾値**: `0x576015 mov eax,[esp+0x1c]; 0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`。`ebx` = 現在行の幅、`[eax+8]` = **max_width**（`0x575B77 cmp [eax+8],0; jg …; mov [eax+8],0x7fffffff`＝未設定なら無制限）。**`ebx > max_width` のときだけ折る**。"}
  - {target: 0x575FE1, status: hypothesis, text: "- **空白でのブレーク点記憶**: `0x575FE1 cmp byte [esp+0x12],0x20`（= 空白）→ `0x575FEC mov [esp+0x4c],ecx`（空白**前**の幅＝ブレーク幅）／`0x575FF0 mov [esp+0x58],ebx`（空白**後**の幅）／`0x575FF4 mov byte [esp+0x13],0`（ハイフンフラグ OFF）。"}
  - {target: 0x7E, status: hypothesis, text: "- **ソフトハイフン `~`(0x7E)**: `0x575FFB cmp byte [esp+0x12],0x7e` → `0x576002/0x576006` でブレーク幅を現在幅に、`0x57600A mov byte [esp+0x13],1`（ハイフンフラグ ON）、`0x57600F sub ebx,eax`。"}
  - {target: 0x3c, status: hypothesis, text: "- 直前のブレーク点あり（`[esp+0x3c]!=0`）: `0x57602E cmp byte [esp+0x13],0; je 0x5760D9` → ハイフンなら `0x576075 mov byte [ebp+1],0xa`／`0x576079 mov byte [ebp],0x2d`（**\"-\\n\"**）、でなければ `\"\\n\"` のみ。"}
  - {target: 0x3c, status: hypothesis, text: "- **ブレーク点なし**（`[esp+0x3c]==0`、＝行頭から空白が無い＝1 語が幅超過）: `0x57613F` 経路で `0x576176 mov byte [esi+edi],0xa`／`0x57617A mov byte [esi+edi-1],0x2d`（**現在位置に \"-\" + \"\\n\" を挿入＝文字分割＋ハイフン**）。"}
  - {target: 0x57612E, status: hypothesis, text: "- **行幅のリセット**: `0x57612E sub ebx,[esp+0x58]`（ブレーク後の残り幅から次行を開始）／`0x5761B6 sub ebx,eax`。"}
  - {target: 00576670, status: hypothesis, text: "- **改行/タブの扱い**（glyph 配置側 `FUN_00576670`）: `0x57681C cmp bl,[esp+0x8c]`（改行文字）／`0x5768D9 cmp bl,9`（タブ）。改行で x をリセット（`0x576835 fstp [esp+0x30]`）し y を 1 行ぶん下げる。"}
  - {target: 0x5768C4, status: hypothesis, text: "0x5768C4 fld  [esp+0x38]        ; 現在 y"}
  - {target: 0x5768C8, status: hypothesis, text: "0x5768C8 mov  edx,[edi+0x38]    ; font の glyph テーブル"}
  - {target: 0x5768CB, status: hypothesis, text: "0x5768CB fild [esp+0x7c]        ; 6 or 0"}
  - {target: 0x5768CF, status: hypothesis, text: "0x5768CF fadd dword ptr [edx]   ; + font の行高（[font_table+0]）"}
  - {target: 0x5768D1, status: hypothesis, text: "0x5768D1 fsubp st(1)            ; y -= (行高 + [esp+0x7c])"}
  - {target: 0x5768D3, status: hypothesis, text: "0x5768D3 fstp [esp+0x38]"}
  - {target: 0x7c, status: hypothesis, text: "- `[esp+0x7c]` は `0x5766DC cmp dword ptr [edi+8],3; jne …; 0x5766E6 mov dword ptr [esp+0x7c],6` → **font 3 のとき +6**、他は 0。"}
  - {target: 0x5768D3, status: hypothesis, text: "- **縦位置**: 改行ごとに y を §2 の行送りぶん減算（`0x5768D3`）。最終的な tile の寸法は layout 戻り（`[edi+0x54/0x58/0x5c]`）から `0x59271B..0x592731 mov [esi+0x44/0x48/0x4c],…` に写される。"}
  - {target: 00575b40, status: hypothesis, text: "- **行数の上限**: `FUN_00575b40` 冒頭 `0x575B84 cmp dword ptr [eax+0xc],0; jg …; mov dword ptr [eax+0xc],0x7fffffff` → `[eax+0xc]` が行数上限（未設定なら無制限）。`[eax+0x14]` も同型（別の上限）。"}
  - {target: 0x57625E, status: hypothesis, text: "- `0x57625E cmp dword ptr [esp+0x5c],0; jle 0x576273` と `0x576273 add dword ptr [esp+0x44],1; cmp eax,[esp+0x40]; jb 0x575ed0`（`[esp+0x40]` は `0x575B94 cmp [ecx+8],3` で font3 のとき 6）で行数を数える。"}
  - {target: 0x576019, status: hypothesis, text: "`0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`（`jle` = signed ≤）。折るのは **`ebx > max_width`** のときだけ。→ **幅ちょうど == max_width では折らない（排他）**。1 px 超過で折る。"}
  - {target: 0x583DD7, status: hypothesis, text: "`race_sex_menu.xml` の `race_name`（`<text name=\"race_name\">`, L48）は `<wrapwidth> 425 </wrapwidth>`（L53）`[XML]`。実効幅 = 425 − 5 = **420**（§0-3 の `0x583DD7 add eax,-5`）。port の `NAME_MAX_WIDTH = 420` と整合。※ この −5 が race_name に効くことは `FUN_00592FB0`（race_name を扱う text tile）の経路で確認したが、全 text tile 共通の −5 かは [未確定] U-3。"}
  - {target: 0x20, status: hypothesis, text: "| 語分割か文字分割か、優先順 | **語分割優先**。空白(0x20) で折る → 次に `~`(0x7E) ソフトハイフン → どちらも無い（1 語が幅超過）ときだけ文字分割（`-` 付き） | [確定(命令)] |"}
  - {target: 0x57617A, status: hypothesis, text: "| 語が 1 行に収まらない場合の扱い | **分割する（はみ出させない）**。`0x57617A`/`0x576176` が `-` + `\\n` を挿入（char-split + ハイフン） | [確定(命令)] |"}
  - {target: 0xc, status: hypothesis, text: "| 折り返し後の縦位置と行数の上限 | 改行ごとに y を 1 行送りぶん減算。行数上限は params[+0xc]（wraplines `0xFD6`）が >0 のとき、未設定なら無制限 | [確定(命令)] |"}
  - {target: 00575b40, status: hypothesis, text: "- **A. 空白を含まない長い 1 語**: 語分割だけなら折れないはずだが、`FUN_00575b40` は `0x57613F` 経路で **文字分割＋ハイフン**を行う（`0x57617A mov byte [esi+edi-1],0x2d`）。→ 「語分割のみ」ではないことを示す `[確定(命令)]`。"}
  - {target: 0x576019, status: hypothesis, text: "- **B. 幅 200 と 420 で折返し位置が変わること**: 折返し判定は `0x576019 cmp ebx,[eax+8]` の **max_width 依存**。固定ピクセル折返しではない `[確定(命令)]`。"}
  - {target: 0x57601C, status: hypothesis, text: "- **C. 幅に収まる短い文字列で改行が入らないこと**: `0x57601C jle 0x576226` で、行幅が max_width 以下の間は改行を挿入しない（`ebx > max_width` のときだけ `0x576075`/`0x576176` に到達）`[確定(命令)]`。"}
  - {target: 00575b40, status: hypothesis, text: "- **U-1**: `FUN_00575b40` の引数（params オブジェクト）の完全な対応。`[eax+8]`=max_width / `[eax+0xc]`=行数上限 / `[eax+0x14]`=別上限 / `[eax+0x1c]`=改行文字、までは読めたが、ctor `0x575610`（`ret 0x14`＝5 引数）の引数順と、`FUN_00576670` の各 arg（`[esp+0x78..0x94]`）の対応は未確定。"}
  - {target: 00592390, status: hypothesis, text: "- **U-2**: max_width が wrapwidth trait 由来である直接の結線。`FUN_00592390` が 0xFD4 を読むことと、text オブジェクトへ `0x583DD0`（wrapwidth−5）で渡すことは確認したが、`FUN_00575b40` の `[eax+8]` がその値そのものか（途中で別の上限が入るか）は未確定。"}
  - {target: 0x583DD0, status: hypothesis, text: "- **U-3**: `0x583DD0` の `-5` が全 text tile 共通か、特定経路のみか。race_name での 425→420 は整合するが、他 tile への適用は未確認。"}
  - {target: 0x57613F, status: hypothesis, text: "- **U-4**: 幅超過で `-` を挿入する際の「行頭 1 文字のみ」等の端ケース（`0x57613F` の `[esp+0x20] < [esp+0x34]` 分岐）の完全な条件。"}
  - {target: 0xA6A2CC, status: hypothesis, text: "- データ: `0xA6A2CC`(\"wrapwidth\")→`0xFD4`, `0xA6A2D8`(\"wraplines\")→`0xFD6`, `0xA6A2E4`(\"wraplimit\")。"}
  - {target: 0x583DD7, status: hypothesis, text: "- 目的: §1/§5 の 420 を定数化してよいか。次の 3 点を命令で詰める。(1) `ebx` の全書き込みと基本ブロック、(2) `[eax+8]`（比較右辺）の素性、(3) `0x583DD7 add eax,-5` の格納先と比較側への波及。"}
  - {target: 0x575B40, status: hypothesis, text: "- 到達: `callers_of(0x575B40)` = `0x576724`（`FUN_00576670` 内）の **1 件のみ**。`callers_of(0x576670)` = `0x5926E4`（`FUN_00592390` 内）の **1 件のみ**。"}
  - {target: 00575b40, status: hypothesis, text: "`FUN_00575b40`（`0x575B40..0x5763F7`、663 命令）の `ebx` 書き込み（`v667_verify3.py` 全列挙、原文抜粋）:"}
  - {target: 0x576226, status: hypothesis, text: "576019  cmp   ebx, [eax + 8]     ; ★ 比較（jle 0x576226）"}
  - {target: 0x58, status: hypothesis, text: "57612e  sub   ebx, [esp + 0x58]  ; 折返し後の行幅リセット"}
  - {target: 0x575FD4, status: hypothesis, text: "- **非折返し側も `ebx` は進む**: `0x575FD4 fld [eax+0x30]; 0x575FD7 fadd [eax+0x24]; 0x575FDA call 0x9828c0; 0x575FDF add ebx,eax`（比較 `0x576019` の直前）。5 命令抜粋で「非折返し側で誰が ebx を進めるか」が見えなかったのは、加算が `0x575FDF` にあるため。"}
  - {target: 0x576226, status: hypothesis, text: "- **`jle 0x576226` の飛び先は文字書き込み経路**: `0x576226 mov al,[esp+0x12]; 0x57622A cmp al,0x7e; 0x57622E mov [esi+edi],al; 0x576236 add [esp+0x20],1`。踏み越す `0x576022..0x576224` は折返し処理のみ（`0x576207 mov ebx,eax` と `0x576224 add ebx,eax` を含む）。→ **両方向とも ebx は整合**。"}
  - {target: 0x575B54, status: hypothesis, text: "- **引数の向きを再確定**: `0x575B54 mov eax,[esp+0x4dc]` は関数入口 esp=E で `[E+8] = arg2`（`0x575B5D mov ebp,[esp+0x4e0]` = `[E+4] = arg1`）。arg1 は `[arg1]` を null 検査（`0x575B66 cmp [ebp],ebx`）する **テキスト源**、arg2 が `+8/+0xc/+0x14` を `0x7fffffff` で clamp する **レイアウト params**。→ `0x575B77` と `0x576019` は**同じ arg2 の `+8`**。"}
  - {target: 00575610, status: hypothesis, text: "- **構造体の型**: `FUN_00575610`（ctor、`0x575693 ret 0x14` = 5 引数）が `+8=arg1 / +0xc=arg2 / +0x10=arg4 / +0x14=arg3 / +0x18=0 / +0x1c=byte` を書く（`0x575666 mov [esi+8],eax` … `0x57567d mov byte [esi+0x1c],cl`）。`+0x1c` は**折返し文字**として使われる（`0x575CA4 mov ebp,[esp+0x1c]; 0x575CBA cmp cl,[ebp+0x1c]` ／ `0x575EEB mov edx,[esp+0x1c]; 0x575EF2 cmp al,cl`）。→ `[esp+0x1c]` は `FUN_00575610` 型の params を指す。"}
  - {target: 0xFD4, status: hypothesis, text: "- **`0xFD4` との結線**: `FUN_00592390` は `0x5923E6 push 0xFD4; call 0x588BD0; call 0x9828C0` で読む。だが `FUN_00576670` を呼ぶ 9 引数（`0x5926E9..0x592714`）の可視 push は `1 / 0xa / 0xFD7 / 0xFD1 / 0 / ポインタ3本` で、**`0xFD4` は現れない**。`params+8` は `FUN_00575610` の arg1 = `*[esp+0x78]`（`FUN_00576670` の引数ポインタ）で、その元が `0xFD4` である直接命令は見つからない `[未確定]`。"}
  - {target: 0x575BC4, status: hypothesis, text: "- **未解決の矛盾**: `0x575BC4 mov [esp+0x1c],eax`（`eax = 0x575BBF call 0x9828C0` の戻り＝int）に対し、`[esp+0x1c]` は `0x575CA4/0x575EEB/0x576015` で**ポインタとして**参照される。理想 esp 線形モデル（`v667_verify15.py`）は `0x575BC4` で delta=-1244、`0x575CA4` で delta=-1268 だが、callee の `ret N` を thunk 越しに解決できず（`0x401e20`→`0x401aa0` 等が条件分岐で停止）、**slot の同一性を静的に確定できなかった** `[未確定]`。"}
  - {target: 0xFD4, status: hypothesis, text: "- 判定: 条件 2-a（`[+8]` が arg2 の同一フィールド）PASS（型・オフセット一致）／条件 2-b（`0xFD4` 由来の直接結線）**未確定**。"}
  - {target: 00583dd0, status: hypothesis, text: "00583dd0  mov   eax, [esp + 4]   ; arg1（int）"}
  - {target: 00583dd5, status: hypothesis, text: "00583dd5  mov   esi, ecx         ; this"}
  - {target: 00583dd7, status: hypothesis, text: "00583dd7  add   eax, -5          ; ★ 無条件"}
  - {target: 00583dda, status: hypothesis, text: "00583dda  mov   [esi + 0xc], eax ; ★ 格納先 = +0xc（比較の +8 ではない）"}
  - {target: 00583ddd, status: hypothesis, text: "00583ddd  jns   0x583dec"}
  - {target: 00583de4, status: hypothesis, text: "00583de4  call  0x9828c0         ; 負なら再計算"}
  - {target: 00583de9, status: hypothesis, text: "00583de9  mov   [esi + 0xc], eax"}
  - {target: 00583ded, status: hypothesis, text: "00583ded  ret   4"}
  - {target: 00592FB0, status: hypothesis, text: "- 呼出元 `FUN_00592FB0`（`0x593005 call 0x583DD0`）: `0x592FEF push 0xFD4 → 0x592FF9 call 0x9828C0 → 0x592FFE mov ecx,[esi+0xa0] → 0x593005 call 0x583DD0`。`[texttile+0xa0]` = **レンダラオブジェクト**。→ **`[renderer+0xc] = ftol(0xFD4) − 5`**。"}
  - {target: 00575610, status: hypothesis, text: "- **`−5` は比較右辺に届かない**: 比較は `params+8`（`FUN_00575610` が構築）、`−5` は `renderer+0xc`。しかも `FUN_00576670` が自身の `ecx`（`edi`）から読むのは `+8`（font index）・`+0x2c`・`+0x38` のみで、**`+0xc` を読む命令は無い**（`0x5766DC`/`0x576799`/`0x57679C`/`0x5768C8`/`0x576956`）。"}
  - {target: 0x5766DC, status: hypothesis, text: "- **font3 +6 は行送り側**: `0x5766DC cmp [edi+8],3; 0x5766E6 mov [esp+0x7c],6` → `0x5768CB fild [esp+0x7c]; 0x5768CF fadd [font_table+0]`。**幅の上限ではなく行送り**（§2 を再確認）。"}
  - {target: 0xc, status: hypothesis, text: "- 判定: 条件 3-a（`−5` の格納先）PASS（`[+0xc]`）／条件 3-b（比較側 `[+8]` への波及）**無い** PASS／条件 3-c（font3 +6 が上限か行送りか）**行送り** PASS。"}
  - {target: 0x575FDF, status: hypothesis, text: "| 非折返し側で ebx を進める命令 | `0x575FDF add ebx,eax`（比較の直前）。折返し側は `0x576207 mov ebx,eax` → `0x576224 add ebx,eax` | [確定(命令)] |"}
  - {target: 0x575B77, status: hypothesis, text: "| `[eax+8]` は arg2 の同一フィールドか | はい（arg2 = レイアウト params、`+8` = 上限。`0x575B77` と `0x576019` は同一フィールド） | [確定(命令)] |"}
  - {target: 0xFD4, status: hypothesis, text: "| `[eax+8]` が `0xFD4` 由来か | 直接命令は未検出（`0xFD4` は `FUN_00592390` 内で読むが `FUN_00576670` の引数に現れない） | [未確定] |"}
  - {target: 0xc, status: hypothesis, text: "| `-5` の格納先 | `renderer+0xc`（`[+8]` ではない） | [確定(命令)] |"}
  - {target: 0xc, status: hypothesis, text: "| `-5` は 420 境界を 415 に動かすか | **動かさない**（比較は `[+8]`、格納は `[+0xc]`） | [確定(命令)] |"}
  - {target: 0x5768CB, status: hypothesis, text: "| font3 +6 は上限か行送りか | **行送り**（`0x5768CB fild [esp+0x7c]; fadd [font_table+0]`） | [確定(命令)] |"}
  - {target: 00583DD0, status: hypothesis, text: "- **`−5` を比較側に流す仮説の反証**: `FUN_00583DD0` の `[esi+0xc]` と `FUN_00575B40` の `[eax+8]` は別オフセット。`FUN_00576670` は `ecx` の `+0xc` を読まない。→ 「実効上限 415」は命令列で支持されない。"}
  - {target: 0x576226, status: hypothesis, text: "- **`jle` 先が折返し処理でないこと**: `0x576226` は文字書き込み（`0x57622E mov [esi+edi],al`）。折返し処理は `0x576022..0x576224` の側。"}
  - {target: 00575610, status: hypothesis, text: "- **U-6**: `params+8` の値の出所。`FUN_00575610` arg1 = `*[esp+0x78]` まで閉じたが、`FUN_00576670` の 9 引数（`FUN_00592390` の `0x5926E9..0x592714`）のうちどれが幅かは push ずれで確定できず。`0xFD4` との結線は `[未確定]`。"}
  - {target: 0x1c, status: hypothesis, text: "- **U-7**: `[esp+0x1c]`（int 書き込み・ポインタ読み）の同一性。callee の `ret N` を thunk 越しに解決できないため slot が静的に閉じない `[未確定]`。"}
  - {target: 00592390, status: hypothesis, text: "- **U-8**: `FUN_00592390` の 9 引数の完全対応（`arg1..arg9` と各 push）。`0x59247F mov ebp,[eax+edi*4]`（`0x576a30` 戻りの配列＝font 表、`edi = ftol(0xFD3)`）まで読めた。"}
  - {target: 0xFD4, status: hypothesis, text: "- **420 を定数化しない**。`−5` が比較右辺（`+8`）に効く証拠は無く、`+8` の出所（`0xFD4`）も閉じていない。U-6/U-7 が閉じるまで `NAME_MAX_WIDTH` を `425−5` として固定しない。"}
  - {target: 00583DD0, status: hypothesis, text: "| `v667_verify12.py` | `v667_12.txt` | 本体の各区間 dump・`FUN_00583DD0`・`push 0xFD3..FD6` サイト |"}
  - {target: 0x575BC0, status: hypothesis, text: "| `v667_verify13.py` | `v667_13.txt` | `0x575BC0` 以降の連続 dump・`0x576670`/`0x592390` の呼出設定 |"}
  - {target: 0x1c, status: hypothesis, text: "| `v667_verify16.py` | `v667_16.txt` | `ret N` 実読（全 ret 一致＋thunk 追跡）・`[esp+0x1c]` 全命令・esp 線形モデル |"}
  - {target: 0x401aa0, status: hypothesis, text: "- probe: `D:\\re\\v667_verify16.py`（出力 `D:\\re\\out\\v667_16.txt`）。callee の `ret` を全列挙して即値を実読（`0x401aa0`=`ret 8`、`0x981630`/`0x98208b`=bare `ret`＝cdecl 等）。"}
  - {target: 0x583DD7, status: hypothesis, text: "### U-6-1. `0x583DD7` の減算前 eax `[確定(命令)]`"}
  - {target: 00583DD0, status: hypothesis, text: "- `FUN_00583DD0`: `0x583DD0 mov eax,[esp+4]`（arg1）→ `0x583DD7 add eax,-5`。"}
  - {target: 00592FB0, status: hypothesis, text: "- 呼出元 `FUN_00592FB0`: `0x592FEF push 0xFD4; 0x592FF4 call 0x588BD0`（GetFloat）; `0x592FF9 call 0x9828C0`（ftol）; `0x593004 push eax; 0x593005 call 0x583DD0`。"}
  - {target: 0xFD4, status: hypothesis, text: "- `0xFD4` = trait `wrapwidth`（`0x58AE7F push 0xFD4; 0x58AE84 push 0xA6A2CC`、§0-1）。race_name の XML は `<wrapwidth>425</wrapwidth>`（§5）`[XML]`。"}
  - {target: 0xc, status: hypothesis, text: "- → **arg1 = ftol(wrapwidth trait) = 425 のとき、`[renderer+0xc] = 425 − 5 = 420`**（renderer = `[texttile+0xa0]`）。**「425→420」は成立**。「減算前 eax が別物」ではない。"}
  - {target: 0xc, status: hypothesis, text: "### U-6-2. `renderer+0xc` が `params+8` に入るか `[未確定]`"}
  - {target: 00575610, status: hypothesis, text: "- `params` は `FUN_00575610`（ctor、`0x575693 ret 0x14`）が構築。フィールドは `+8=arg1 / +0xc=arg2 / +0x10=arg3 / +0x14=arg4 / +0x18=0 / +0x1c=arg5(byte)`（`0x575666 mov [esi+8],eax` … `0x57567d mov byte [esi+0x1c],cl`）。比較 `0x576019 cmp ebx,[eax+8]` は **arg1** を読む。"}
  - {target: 00576670, status: hypothesis, text: "- `params+8` の供給元は `FUN_00576670` の引数ポインタ経由（`0x5766FC mov ebp,[esp+0x78]; 0x576701 mov ecx,[ebp]` = ctor arg1）。この引数は `FUN_00592390` の 9 push（`0x5926E9..0x592706`）のいずれかだが、各 `lea reg,[esp+X]` の絶対スロットは push 深さ依存で、`call 0x401e20`（→`0x401aa0` は `ret 8`）と cdecl 2 件（`0x981630`/`0x98208b`、bare `ret`）が混在し、**絶対スロットを静的に確定できなかった**。"}
  - {target: 00576670, status: hypothesis, text: "- 反証として確認できたこと: `FUN_00576670` が自身の `ecx`（= font オブジェクト。`0x59247A call 0x576a30; 0x59247F mov ebp,[eax+edi*4]` の戻りを `ecx` にして `0x592714 call 0x576670`）から読むのは `+8`/`+0x2c`/`+0x38` のみ。間接 `call` も無い。**`renderer+0xc` を読む命令は layout 経路に無い**。"}
  - {target: 0xc, status: hypothesis, text: "- → `renderer+0xc`→`params+8` のコピーは本経路では確認できない。**420 を定数化しない**（ユーザ指示: wrapwidth の値をそのまま使い、補正は 1 箇所へ集約）。"}
  - {target: 0x1c, status: hypothesis, text: "### U-7. `[esp+0x1c]` の int / pointer `[部分確定]`"}
  - {target: 00575B40, status: hypothesis, text: "`FUN_00575B40` 内の `[esp+0x1c]` 参照は 13 件。**書き込みは 1 件のみ**、他 12 件は読み（`v667_verify16.py` 全列挙）:"}
  - {target: 00575bc4, status: hypothesis, text: "00575bc4  mov  dword ptr [esp + 0x1c], eax   ; raw 89 44 24 1c ← 唯一の書き込み（int 源 = _ftol2 戻り）"}
  - {target: 00575ca4, status: hypothesis, text: "00575ca4  mov  ebp, dword ptr [esp + 0x1c]   ; raw 8b 6c 24 1c ← 読み（[ebp+0x1c] を改行文字として使用）"}
  - {target: 00575eeb, status: hypothesis, text: "00575eeb  mov  edx, dword ptr [esp + 0x1c]   ; 読み（[edx+0x1c]）"}
  - {target: 00575f40, status: hypothesis, text: "00575f40  mov  ecx, dword ptr [esp + 0x1c]   ; 読み（lea ecx,[ecx+0x20]; call 0x67b1e0）"}
  - {target: 00576015, status: hypothesis, text: "00576015  mov  eax, dword ptr [esp + 0x1c]   ; 読み（[eax+8] = 比較右辺）"}
  - {target: 005760b7, status: hypothesis, text: "005760b7 / 005761b6 / 0057628d / 005762cd / 005762e1 / 005762f5 / 0057634e / 0057639f  ; 読み"}
  - {target: 0x575BC4, status: hypothesis, text: "- esp の差: `0x575BC4` は loop 前（当該区間に push 無し）。`0x575CA4` は `call 0x401e20`（→`0x401aa0` = `ret 8`）が 4 push に対し 8 B しか戻さず、cdecl 2 件は `add esp,0xc`/`0x18` で戻すため、**store と read の esp は一致しない（8 B ずれ）**と読める。→ **同一スロットではなくフレーム slot の再利用（別変数）**。**矛盾ではない**（ユーザ指摘どおり）。"}
  - {target: 0x401aa0, status: hypothesis, text: "| `0x401aa0`（`0x401e20` の jmp 先） | `ret 8` | `call 0x401e20` は 8 B だけ戻す |"}
  - {target: 0x981630, status: hypothesis, text: "| `0x981630` | bare `ret` | cdecl（`add esp,0xc` で戻す） |"}
  - {target: 0x98208b, status: hypothesis, text: "| `0x98208b` | bare `ret` | cdecl（`add esp,0x18` で戻す） |"}
  - {target: 0x588bd0, status: hypothesis, text: "| `0x588bd0` / `0x588b80` / `0x588c10` | `ret 4` 混在＋bare | GetFloat/GetBool 系 |"}
  - {target: 0x70b780, status: hypothesis, text: "| `0x70b780` | `ret 4` / bare 混在 | — |"}
  - {target: 00576670, status: hypothesis, text: "- `FUN_00576670` の **arg2** = `0x576713 lea edx,[esp+0x3c]`（esp delta=-112 → **絶対 base-52**）。"}
  - {target: 00575610, status: hypothesis, text: "- `FUN_00575610` の**出力** = `0x57670A lea ecx,[esp+0x50]`（esp delta=-132 → **絶対 base-52**）。"}
  - {target: 0x576718, status: hypothesis, text: "- → **arg2 == ctor 出力**（同一スロット）。**arg1** = `0x576718 lea eax,[esp+0x18]`（delta=-116 → 絶対 base-92）= テキスト源（`*arg1` = char*、`0x57669D mov eax,[eax]`）。"}
  - {target: 0x576019, status: hypothesis, text: "- → `0x576019` の `eax` は `0x576015 mov eax,[esp+0x1c]` の値（**`mov eax,ecx` ではない**）。`[esp+0x1c]` は **params（ctor 出力）を指すポインタ**。"}
  - {target: 0xc, status: hypothesis, text: "- ctor 出力の型: `+0`=heap 文字列、`+8/+0xc/+0x10/+0x14`=int、`+0x1c`=byte（折返し文字）、`+0x20/+0x24`=リスト。**vtable/RTTI を持たない**（ctor は vtable を書かない）。"}
  - {target: 0x575666, status: hypothesis, text: "- 書き手は ctor `0x575666 mov [esi+8],eax`（arg1）のみ。prologue は `0x575B81 mov [eax+8],0x7fffffff`（≤0 のときだけ clamp）。"}
  - {target: 00576670, status: hypothesis, text: "- ctor arg1 = `FUN_00576670` の `*[esp+0x78]`（=`0x5766FC mov ebp,[esp+0x78]; 0x576701 mov ecx,[ebp]`）。"}
  - {target: 0x78, status: hypothesis, text: "- `[esp+0x78]` = `FUN_00592390` の **8th push** = `0x592701 lea edx,[esp+0x38]`（delta=-212 → **絶対 -156**）。"}
  - {target: 0x592402, status: hypothesis, text: "- `0x592402 mov [esp+0x20],eax` — `eax` = `ftol(GetFloat(0xFD4))`（`0x5923F1 call 0x588BD0` → `0x5923F6 call 0x9828C0`）。**wrapwidth trait = XML `425`**。"}
  - {target: 0x592691, status: hypothesis, text: "- `0x592691 mov [esp+0x1c],eax` — `<1` のときだけの clamp（`max(1, ftol(0x57d7a0()))`、`0x57d7a0` は解像度比）。"}
  - {target: 0xFD4, status: hypothesis, text: "- → **`params+8 = ftol(0xFD4) = 425`（race_name、生 wrapwidth）**。"}
  - {target: 0xc, status: hypothesis, text: "### 3. `renderer+0xc`（420）は折返しに到達しない `[確定(命令)]`"}
  - {target: 0xa0, status: hypothesis, text: "- `+0xa0`（=`renderer`）は `FUN_00592390` / `FUN_00575B40` で **0 回参照**（`v667_verify17.py`）。`FUN_00576670` の間接 call も 0。"}
  - {target: 0xc, status: hypothesis, text: "- `renderer+0xc`（=`wrapwidth−5`=420）を読むのは **fit 述語 `FUN_0057de00`**: `0x57DE40 cmp eax,[esi+0xc]`（`eax = ftol(text extent)`, `0x57DE4C ret 4`）→ `measured <= 420` を返す。"}
  - {target: 0057de00, status: hypothesis, text: "- 注: `FUN_0057de00` の `esi` が `[tile+0xa0]` と同一かは `[部分確定]`（`+0xc` と `+0x14`(font index) を読む点は一致）。"}
  - {target: 00575610, status: hypothesis, text: "| **折返し判定** | `FUN_00575610` の params | `+8` | **425**（生 wrapwidth） | `0x576019 cmp ebx,[eax+8]` |"}
  - {target: 0xa0, status: hypothesis, text: "| **収まり判定（fit）** | renderer `[tile+0xa0]` | `+0xc` | **420**（wrapwidth−5） | `0x57DE40 cmp eax,[esi+0xc]` |"}
  - {target: 0xc, status: hypothesis, text: "- **`renderer+0xc` → `params+8` のコピーは無い**（`ctx+8` の書き手は ctor の 1 件のみ）。"}
  - {target: 00576670, status: hypothesis, text: "| `v667_verify17.py` | `v667_17.txt` | `ret` 実読・`FUN_00576670` の lea 絶対スロット・`+8` 書き手・`+0xa0` 参照数 |"}
  - {target: 0057de00, status: hypothesis, text: "- `FUN_0057de00` の `esi` を確定。`FUN_0057de00` の呼出元は `FUN_0057ff50` の **1 件**（`callers_of(0x57DE00)`、`v667_verify17.py`）。"}
  - {target: 0057ff50, status: hypothesis, text: "- `FUN_0057ff50` は入力ハンドラ（editor, key）。`0x57FF65 mov ebp,ecx`（`this`）→ `0x5800B7 mov ecx,ebp; 0x5800B9 call 0x57de00`。→ **`esi` = `FUN_0057ff50` の `this`（editor）**。"}
  - {target: 0x8ec, status: hypothesis, text: "- editor の実体は **`[obj+0x8ec]`**: `FUN_005c3dd0` が `0x5C3DE6 mov ecx,[esi+0x8ec]; 0x5C3DED call 0x57ff50`。"}
  - {target: 0x8ec, status: hypothesis, text: "- `[obj+0x8ec]` の `+0xc` を `FUN_00583DD0` が設定: `FUN_005c2730` の `0x5C2773 mov ecx,[esi+0x8ec]; 0x5C277A call 0x583DD0`（`0x5C2764 push 0xFD4` → `ftol` → arg）。"}
  - {target: 0057de00, status: hypothesis, text: "- → **`FUN_0057de00` の `[esi+0xc]` = editor `[obj+0x8ec]+0xc` = `425−5 = 420`**。"}
  - {target: 00592FB0, status: hypothesis, text: "- 注: R6 追補3 で扱った「renderer」は `FUN_00592FB0` の `[tile+0xa0]`（別オフセット）。`[tile+0xa0]` と editor `[obj+0x8ec]` が同一インスタンスかは `[部分確定]`（別オブジェクトでも、どちらも `FUN_00583DD0` で `+0xc = wrapwidth−5` にされるため `NAME_MAX_WIDTH=420` の根拠は同じ）。"}
  - {target: 0xc, status: hypothesis, text: "- **`NAME_MAX_WIDTH = 420` は editor の `+0xc`（=fit 述語の入力）で裏付けられる**。`[確定(命令)]`"}
  - {target: 0x14, status: hypothesis, text: "- 【訂正 2026-12-04・append-only】`v679`（wrap 規則の実測）によれば**行数上限は `params+0x14`**。本ノートの「editor `[obj+0x8ec]+0xc`」＝`+0xc` は**誤り**（行数上限の位置ではない）。旧記述は削除せず残す。正典は `tmp/re/v679_wrap_rules.md`。"}
  - {target: 0xFD4, status: hypothesis, text: "- **同定（命令・trait 登録で確認）**: `params+8` = `wrapwidth`(trait `0xFD4`) / **`params+0xc` = `wraplimit`(trait `0xFD5`)** / **`params+0x14` = `wraplines`(trait `0xFD6`)**。`params+0x10` は唯一の呼出元が 0 を渡す。"}
  - {target: 0x58AE7F, status: hypothesis, text: "- trait 登録: `0x58AE7F push 0xFD4; push 0xA6A2CC(\"wrapwidth\")` / `0x58AE5D push 0xFD5; push 0xA6A2E4(\"wraplimit\")` / `0x58AE6E push 0xFD6; push 0xA6A2D8(\"wraplines\")`（`v679_08.txt`）。"}
  - {target: 00575610, status: hypothesis, text: "- ctor `FUN_00575610`: `+8=*arg2` / `+0xc=*arg3` / `+0x10=0` / `+0x14=arg5val`（`v679_09.txt`）。"}
  - {target: 0xc, status: hypothesis, text: "- `+0xc`(wraplimit) は本体で **clamp（`0x575B84`/`0x575B89`）以外に読まれない**（上限判定には使われない）。"}
  - {target: 0x14, status: hypothesis, text: "- **行数上限 = `params+0x14`(`wraplines`)**（`0x57625E cmp [esp+0x5c],0`、slot=`E-1160`←`[edx+0x14]`）。**本ノート §3 の「`+0xc`」は誤り** → `wraplines`(`+0x14`) に訂正。"}
  - {target: 0x5762b0, status: hypothesis, text: "- **上限到達時の挙動 = 打ち切り**（超過行を捨て、`0x5762b0 mov byte [esi+edi],0` で NUL 終端。省略記号なし）。"}
  - {target: 0x576176, status: hypothesis, text: "- **空白も `~` も無い文字列 = 文字分割＋`-`**（`0x576176 mov byte [esi+edi],0x0a` / `0x57617a mov byte [esi+edi-1],0x2d`）。"}
値表: claims.tsv#36744-36880, targets.tsv

# v667 裁定書 — chargen テキストの折り返し規則（wrapwidth 0xFD4 / #218）

- 注: 依頼は `v663` を指定していたが、`v663` は既存の Random/Reset 裁定（`tmp/re/v663_random_reset_impl_ruling.md`）が使用中のため、衝突規則に従い次番 **v667** へずらした。
- 対象: `Oblivion.exe`（`D:\Cargo\Ghidra\temp\Oblivion_Steam版\Oblivion.exe`、7,898,624 B、image base `0x400000`）と `D:\re\race_sex_menu.xml`（22,156 B、raw md5 `d367341334fa89101ba4fc077edb52fe` — 正典一致）。
- 取得手段: **capstone 5.0.9** による `.text` 逆アセンブル＋即値走査。根拠は `0xXXXXXX [capstone]`、XML は `[XML]`。
- probe: `D:\re\v667_probe.py`〜`v667_10.py`、追補 `D:\re\v667_verify.py`〜`v667_verify15.py`（出力 `D:\re\out\v667_12.txt`〜`v667_15.txt`）。すべて **EXIT=0**。`%TEMP%` に成果物なし。
- 判定語彙: `[確定(命令)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。

---

## 事実

### 0. wrapwidth trait（0xFD4）から折返し関数までの経路 `[確定(命令)]`

1. **trait 登録**: `wrapwidth`(`0xA6A2CC`) → trait **`0xFD4`**（`0x58AE7F push 0xFD4; 0x58AE84 push 0xA6A2CC; 0x58AE8B call 0x58A0A0`）。`wraplines`(`0xA6A2D8`) → `0xFD6`。`wraplimit`(`0xA6A2E4`) は別 trait。
2. **text tile のレイアウト**: `FUN_00592390`（`0x592390`）が `0x5923E6 push 0xFD4; call 0x588BD0`（GetFloat）→ `0x5923F6 call 0x9828C0`（float→int）で wrapwidth を int 化。同関数は font(`0xFD3`)・wraplines(`0xFD6`)・justify(`0xFD1`)・string(`0xFDE`) も読む。
3. **text オブジェクトへの設定**: `FUN_00592FB0`（`0x592FB0`）が `0x592FEF push 0xFD4` → int 化 → `0x593005 call 0x583DD0`。**`FUN_00583dd0` = SetWrapWidth**: `0x583DD7 add eax,-5; 0x583DDA mov [esi+0xc],eax` → **実効幅 = wrapwidth trait − 5**。
4. **レイアウト/折返し**: `FUN_00592390` が `0x592714 call 0x576670`（layout）→ `FUN_00576670` が `0x576724 call 0x575B40`（**折返し本体**）。
   - `FUN_00575b40` の E8 呼出元は `0x576724` の 1 件のみ。`FUN_00576670` の E8 呼出元は `0x592714` の 1 件のみ。

### 1. 折返し本体 `FUN_00575b40`（`0x575B40`）`[確定(命令)]`

文字ごとに glyph 幅を積算し、閾値超過で改行を挿入する。要点:

- **閾値**: `0x576015 mov eax,[esp+0x1c]; 0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`。`ebx` = 現在行の幅、`[eax+8]` = **max_width**（`0x575B77 cmp [eax+8],0; jg …; mov [eax+8],0x7fffffff`＝未設定なら無制限）。**`ebx > max_width` のときだけ折る**。
- **空白でのブレーク点記憶**: `0x575FE1 cmp byte [esp+0x12],0x20`（= 空白）→ `0x575FEC mov [esp+0x4c],ecx`（空白**前**の幅＝ブレーク幅）／`0x575FF0 mov [esp+0x58],ebx`（空白**後**の幅）／`0x575FF4 mov byte [esp+0x13],0`（ハイフンフラグ OFF）。
- **ソフトハイフン `~`(0x7E)**: `0x575FFB cmp byte [esp+0x12],0x7e` → `0x576002/0x576006` でブレーク幅を現在幅に、`0x57600A mov byte [esp+0x13],1`（ハイフンフラグ ON）、`0x57600F sub ebx,eax`。
- **改行の挿入**（閾値超過時）:
  - 直前のブレーク点あり（`[esp+0x3c]!=0`）: `0x57602E cmp byte [esp+0x13],0; je 0x5760D9` → ハイフンなら `0x576075 mov byte [ebp+1],0xa`／`0x576079 mov byte [ebp],0x2d`（**"-\n"**）、でなければ `"\n"` のみ。
  - **ブレーク点なし**（`[esp+0x3c]==0`、＝行頭から空白が無い＝1 語が幅超過）: `0x57613F` 経路で `0x576176 mov byte [esi+edi],0xa`／`0x57617A mov byte [esi+edi-1],0x2d`（**現在位置に "-" + "\n" を挿入＝文字分割＋ハイフン**）。
- **行幅のリセット**: `0x57612E sub ebx,[esp+0x58]`（ブレーク後の残り幅から次行を開始）／`0x5761B6 sub ebx,eax`。
- **改行/タブの扱い**（glyph 配置側 `FUN_00576670`）: `0x57681C cmp bl,[esp+0x8c]`（改行文字）／`0x5768D9 cmp bl,9`（タブ）。改行で x をリセット（`0x576835 fstp [esp+0x30]`）し y を 1 行ぶん下げる。

### 2. 行送りの出所 `[確定(命令)]`

`FUN_00576670` の改行処理:

```
0x5768C4 fld  [esp+0x38]        ; 現在 y
0x5768C8 mov  edx,[edi+0x38]    ; font の glyph テーブル
0x5768CB fild [esp+0x7c]        ; 6 or 0
0x5768CF fadd dword ptr [edx]   ; + font の行高（[font_table+0]）
0x5768D1 fsubp st(1)            ; y -= (行高 + [esp+0x7c])
0x5768D3 fstp [esp+0x38]
```

- `[esp+0x7c]` は `0x5766DC cmp dword ptr [edi+8],3; jne …; 0x5766E6 mov dword ptr [esp+0x7c],6` → **font 3 のとき +6**、他は 0。
- → **行送り = font の行高（`[font_table+0]`）＋（font==3 ? 6 : 0）**。固定値ではない。

### 3. 折り返し後の縦位置と行数の上限 `[確定(命令)]`

- **縦位置**: 改行ごとに y を §2 の行送りぶん減算（`0x5768D3`）。最終的な tile の寸法は layout 戻り（`[edi+0x54/0x58/0x5c]`）から `0x59271B..0x592731 mov [esi+0x44/0x48/0x4c],…` に写される。
- **行数の上限**: `FUN_00575b40` 冒頭 `0x575B84 cmp dword ptr [eax+0xc],0; jg …; mov dword ptr [eax+0xc],0x7fffffff` → `[eax+0xc]` が行数上限（未設定なら無制限）。`[eax+0x14]` も同型（別の上限）。
- `0x57625E cmp dword ptr [esp+0x5c],0; jle 0x576273` と `0x576273 add dword ptr [esp+0x44],1; cmp eax,[esp+0x40]; jb 0x575ed0`（`[esp+0x40]` は `0x575B94 cmp [ecx+8],3` で font3 のとき 6）で行数を数える。

### 4. 境界（幅ちょうど）`[確定(命令)]`

`0x576019 cmp ebx,[eax+8]; 0x57601C jle 0x576226`（`jle` = signed ≤）。折るのは **`ebx > max_width`** のときだけ。→ **幅ちょうど == max_width では折らない（排他）**。1 px 超過で折る。

### 5. race_name の幅 420 の由来 `[部分確定]`

`race_sex_menu.xml` の `race_name`（`<text name="race_name">`, L48）は `<wrapwidth> 425 </wrapwidth>`（L53）`[XML]`。実効幅 = 425 − 5 = **420**（§0-3 の `0x583DD7 add eax,-5`）。port の `NAME_MAX_WIDTH = 420` と整合。※ この −5 が race_name に効くことは `FUN_00592FB0`（race_name を扱う text tile）の経路で確認したが、全 text tile 共通の −5 かは [未確定] U-3。

---

## 判定

| 問い | 答え | ラベル |
|---|---|---|
| 語分割か文字分割か、優先順 | **語分割優先**。空白(0x20) で折る → 次に `~`(0x7E) ソフトハイフン → どちらも無い（1 語が幅超過）ときだけ文字分割（`-` 付き） | [確定(命令)] |
| 語が 1 行に収まらない場合の扱い | **分割する（はみ出させない）**。`0x57617A`/`0x576176` が `-` + `\n` を挿入（char-split + ハイフン） | [確定(命令)] |
| 行送りの出所 | **font の行高（`[font_table+0]`）＋（font==3 ? 6 : 0）**。固定値ではない | [確定(命令)] |
| 折り返し後の縦位置と行数の上限 | 改行ごとに y を 1 行送りぶん減算。行数上限は params[+0xc]（wraplines `0xFD6`）が >0 のとき、未設定なら無制限 | [確定(命令)] |
| 境界（幅ちょうど 420）の包含/排他 | **排他**。`line_width > max_width` のときだけ折る（== では折らない） | [確定(命令)] |

- port 実装への含意（`wrap_width_`）: (a) 空白で語分割、(b) 空白なしの 1 語が幅超過なら文字分割＋`-`、(c) `~` をソフトハイフン扱い、(d) 折るのは `幅 > wrap_width`（排他）、(e) 行送りは font 行高（+font3 補正）、(f) 幅は `wrapwidth − 5`。

---

## 陰性対照

- **A. 空白を含まない長い 1 語**: 語分割だけなら折れないはずだが、`FUN_00575b40` は `0x57613F` 経路で **文字分割＋ハイフン**を行う（`0x57617A mov byte [esi+edi-1],0x2d`）。→ 「語分割のみ」ではないことを示す `[確定(命令)]`。
- **B. 幅 200 と 420 で折返し位置が変わること**: 折返し判定は `0x576019 cmp ebx,[eax+8]` の **max_width 依存**。固定ピクセル折返しではない `[確定(命令)]`。
- **C. 幅に収まる短い文字列で改行が入らないこと**: `0x57601C jle 0x576226` で、行幅が max_width 以下の間は改行を挿入しない（`ebx > max_width` のときだけ `0x576075`/`0x576176` に到達）`[確定(命令)]`。

---

## 未確定

- **U-1**: `FUN_00575b40` の引数（params オブジェクト）の完全な対応。`[eax+8]`=max_width / `[eax+0xc]`=行数上限 / `[eax+0x14]`=別上限 / `[eax+0x1c]`=改行文字、までは読めたが、ctor `0x575610`（`ret 0x14`＝5 引数）の引数順と、`FUN_00576670` の各 arg（`[esp+0x78..0x94]`）の対応は未確定。
- **U-2**: max_width が wrapwidth trait 由来である直接の結線。`FUN_00592390` が 0xFD4 を読むことと、text オブジェクトへ `0x583DD0`（wrapwidth−5）で渡すことは確認したが、`FUN_00575b40` の `[eax+8]` がその値そのものか（途中で別の上限が入るか）は未確定。
- **U-3**: `0x583DD0` の `-5` が全 text tile 共通か、特定経路のみか。race_name での 425→420 は整合するが、他 tile への適用は未確認。
- **U-4**: 幅超過で `-` を挿入する際の「行頭 1 文字のみ」等の端ケース（`0x57613F` の `[esp+0x20] < [esp+0x34]` 分岐）の完全な条件。
- **U-5**: `FUN_00592390` の E8 呼出元は 0 件（vtable 経由）。呼出元 vtable slot と、text tile 以外（race_name の編集欄など）からの到達は未確定。

### 参照（capstone / XML）

- 関数: `FUN_00575b40`（折返し本体）, `FUN_00576670`（layout）, `FUN_00574200`（layout 配列）, `FUN_00583dd0`（SetWrapWidth = wrapwidth−5）, `FUN_00592390`（text tile layout）, `FUN_00592fb0`（text 設定）, `FUN_0057d2d0`（SetFont）。
- データ: `0xA6A2CC`("wrapwidth")→`0xFD4`, `0xA6A2D8`("wraplines")→`0xFD6`, `0xA6A2E4`("wraplimit")。
- XML: `D:\re\race_sex_menu.xml` L48-60（`race_name`, `<wrapwidth>425</wrapwidth>`）。

---

## 追補（R6 算術の詰め・2026-12-02）

- 目的: §1/§5 の 420 を定数化してよいか。次の 3 点を命令で詰める。(1) `ebx` の全書き込みと基本ブロック、(2) `[eax+8]`（比較右辺）の素性、(3) `0x583DD7 add eax,-5` の格納先と比較側への波及。
- probe: `D:\re\v667_verify3.py`〜`v667_verify15.py`（`D:\re\out\v667_12.txt`〜`v667_15.txt`）。capstone 線形逆アセンブル＋生バイト走査。
- 到達: `callers_of(0x575B40)` = `0x576724`（`FUN_00576670` 内）の **1 件のみ**。`callers_of(0x576670)` = `0x5926E4`（`FUN_00592390` 内）の **1 件のみ**。

### A. `ebx` の全書き込みと基本ブロック `[確定(命令)]`

`FUN_00575b40`（`0x575B40..0x5763F7`、663 命令）の `ebx` 書き込み（`v667_verify3.py` 全列挙、原文抜粋）:

```text
575b64  xor   ebx, ebx           ; 関数入口の 0 リセット
575d4a  lea   ebx, [ebx]         ; アラインメント NOP
575f5b  xor   ebx, ebx           ; 単語スキャン開始ごとの 0 リセット
575fdf  add   ebx, eax           ; ★ 1 文字ごとの送り幅加算（比較の直前）
57600f  sub   ebx, eax           ; ~ ソフトハイフン分の補正
576019  cmp   ebx, [eax + 8]     ; ★ 比較（jle 0x576226）
57612e  sub   ebx, [esp + 0x58]  ; 折返し後の行幅リセット
576207  mov   ebx, eax           ; ★ 折返し側: ブレーク幅にリセット
576224  add   ebx, eax           ; ★ 折返し側: 現文字幅を加算
```

- **非折返し側も `ebx` は進む**: `0x575FD4 fld [eax+0x30]; 0x575FD7 fadd [eax+0x24]; 0x575FDA call 0x9828c0; 0x575FDF add ebx,eax`（比較 `0x576019` の直前）。5 命令抜粋で「非折返し側で誰が ebx を進めるか」が見えなかったのは、加算が `0x575FDF` にあるため。
- **`jle 0x576226` の飛び先は文字書き込み経路**: `0x576226 mov al,[esp+0x12]; 0x57622A cmp al,0x7e; 0x57622E mov [esi+edi],al; 0x576236 add [esp+0x20],1`。踏み越す `0x576022..0x576224` は折返し処理のみ（`0x576207 mov ebx,eax` と `0x576224 add ebx,eax` を含む）。→ **両方向とも ebx は整合**。
- 判定: 条件 1-a（ebx の全書き込み列挙）PASS / 条件 1-b（両方向で ebx が進む）PASS。

### B. `[eax+8]`（比較右辺）の素性 `[部分確定]`

- **引数の向きを再確定**: `0x575B54 mov eax,[esp+0x4dc]` は関数入口 esp=E で `[E+8] = arg2`（`0x575B5D mov ebp,[esp+0x4e0]` = `[E+4] = arg1`）。arg1 は `[arg1]` を null 検査（`0x575B66 cmp [ebp],ebx`）する **テキスト源**、arg2 が `+8/+0xc/+0x14` を `0x7fffffff` で clamp する **レイアウト params**。→ `0x575B77` と `0x576019` は**同じ arg2 の `+8`**。
- **構造体の型**: `FUN_00575610`（ctor、`0x575693 ret 0x14` = 5 引数）が `+8=arg1 / +0xc=arg2 / +0x10=arg4 / +0x14=arg3 / +0x18=0 / +0x1c=byte` を書く（`0x575666 mov [esi+8],eax` … `0x57567d mov byte [esi+0x1c],cl`）。`+0x1c` は**折返し文字**として使われる（`0x575CA4 mov ebp,[esp+0x1c]; 0x575CBA cmp cl,[ebp+0x1c]` ／ `0x575EEB mov edx,[esp+0x1c]; 0x575EF2 cmp al,cl`）。→ `[esp+0x1c]` は `FUN_00575610` 型の params を指す。
- **`0xFD4` との結線**: `FUN_00592390` は `0x5923E6 push 0xFD4; call 0x588BD0; call 0x9828C0` で読む。だが `FUN_00576670` を呼ぶ 9 引数（`0x5926E9..0x592714`）の可視 push は `1 / 0xa / 0xFD7 / 0xFD1 / 0 / ポインタ3本` で、**`0xFD4` は現れない**。`params+8` は `FUN_00575610` の arg1 = `*[esp+0x78]`（`FUN_00576670` の引数ポインタ）で、その元が `0xFD4` である直接命令は見つからない `[未確定]`。
- **未解決の矛盾**: `0x575BC4 mov [esp+0x1c],eax`（`eax = 0x575BBF call 0x9828C0` の戻り＝int）に対し、`[esp+0x1c]` は `0x575CA4/0x575EEB/0x576015` で**ポインタとして**参照される。理想 esp 線形モデル（`v667_verify15.py`）は `0x575BC4` で delta=-1244、`0x575CA4` で delta=-1268 だが、callee の `ret N` を thunk 越しに解決できず（`0x401e20`→`0x401aa0` 等が条件分岐で停止）、**slot の同一性を静的に確定できなかった** `[未確定]`。
- 判定: 条件 2-a（`[+8]` が arg2 の同一フィールド）PASS（型・オフセット一致）／条件 2-b（`0xFD4` 由来の直接結線）**未確定**。

### C. `add eax,-5` の格納先と波及 `[確定(命令)]`

```text
00583dd0  mov   eax, [esp + 4]   ; arg1（int）
00583dd5  mov   esi, ecx         ; this
00583dd7  add   eax, -5          ; ★ 無条件
00583dda  mov   [esi + 0xc], eax ; ★ 格納先 = +0xc（比較の +8 ではない）
00583ddd  jns   0x583dec
00583de4  call  0x9828c0         ; 負なら再計算
00583de9  mov   [esi + 0xc], eax
00583ded  ret   4
```

- 呼出元 `FUN_00592FB0`（`0x593005 call 0x583DD0`）: `0x592FEF push 0xFD4 → 0x592FF9 call 0x9828C0 → 0x592FFE mov ecx,[esi+0xa0] → 0x593005 call 0x583DD0`。`[texttile+0xa0]` = **レンダラオブジェクト**。→ **`[renderer+0xc] = ftol(0xFD4) − 5`**。
- **`−5` は比較右辺に届かない**: 比較は `params+8`（`FUN_00575610` が構築）、`−5` は `renderer+0xc`。しかも `FUN_00576670` が自身の `ecx`（`edi`）から読むのは `+8`（font index）・`+0x2c`・`+0x38` のみで、**`+0xc` を読む命令は無い**（`0x5766DC`/`0x576799`/`0x57679C`/`0x5768C8`/`0x576956`）。
- **font3 +6 は行送り側**: `0x5766DC cmp [edi+8],3; 0x5766E6 mov [esp+0x7c],6` → `0x5768CB fild [esp+0x7c]; 0x5768CF fadd [font_table+0]`。**幅の上限ではなく行送り**（§2 を再確認）。
- 判定: 条件 3-a（`−5` の格納先）PASS（`[+0xc]`）／条件 3-b（比較側 `[+8]` への波及）**無い** PASS／条件 3-c（font3 +6 が上限か行送りか）**行送り** PASS。

### 判定（追補）

| 問い | 答え | ラベル |
|---|---|---|
| 非折返し側で ebx を進める命令 | `0x575FDF add ebx,eax`（比較の直前）。折返し側は `0x576207 mov ebx,eax` → `0x576224 add ebx,eax` | [確定(命令)] |
| `[eax+8]` は arg2 の同一フィールドか | はい（arg2 = レイアウト params、`+8` = 上限。`0x575B77` と `0x576019` は同一フィールド） | [確定(命令)] |
| `[eax+8]` が `0xFD4` 由来か | 直接命令は未検出（`0xFD4` は `FUN_00592390` 内で読むが `FUN_00576670` の引数に現れない） | [未確定] |
| `-5` の格納先 | `renderer+0xc`（`[+8]` ではない） | [確定(命令)] |
| `-5` は 420 境界を 415 に動かすか | **動かさない**（比較は `[+8]`、格納は `[+0xc]`） | [確定(命令)] |
| font3 +6 は上限か行送りか | **行送り**（`0x5768CB fild [esp+0x7c]; fadd [font_table+0]`） | [確定(命令)] |

### 陰性対照（追補）

- **`−5` を比較側に流す仮説の反証**: `FUN_00583DD0` の `[esi+0xc]` と `FUN_00575B40` の `[eax+8]` は別オフセット。`FUN_00576670` は `ecx` の `+0xc` を読まない。→ 「実効上限 415」は命令列で支持されない。
- **`jle` 先が折返し処理でないこと**: `0x576226` は文字書き込み（`0x57622E mov [esi+edi],al`）。折返し処理は `0x576022..0x576224` の側。

### 未確定（追補）

- **U-6**: `params+8` の値の出所。`FUN_00575610` arg1 = `*[esp+0x78]` まで閉じたが、`FUN_00576670` の 9 引数（`FUN_00592390` の `0x5926E9..0x592714`）のうちどれが幅かは push ずれで確定できず。`0xFD4` との結線は `[未確定]`。
- **U-7**: `[esp+0x1c]`（int 書き込み・ポインタ読み）の同一性。callee の `ret N` を thunk 越しに解決できないため slot が静的に閉じない `[未確定]`。
- **U-8**: `FUN_00592390` の 9 引数の完全対応（`arg1..arg9` と各 push）。`0x59247F mov ebp,[eax+edi*4]`（`0x576a30` 戻りの配列＝font 表、`edi = ftol(0xFD3)`）まで読めた。

### 実装への含意（追補）

- **420 を定数化しない**。`−5` が比較右辺（`+8`）に効く証拠は無く、`+8` の出所（`0xFD4`）も閉じていない。U-6/U-7 が閉じるまで `NAME_MAX_WIDTH` を `425−5` として固定しない。
- 折返し規則そのもの（語分割→`~`→文字分割、境界 `jle` で排他、font3 +6 は行送り）は §1〜§4 のまま実装可。

### 追補の probe と成果物

| probe | 出力 | 内容 |
|---|---|---|
| `v667_verify3.py` | stdout | `ebx` 全書き込み・比較前後・caller 列挙 |
| `v667_verify8/9/11/15.py` | stdout / `v667_15.txt` | esp 線形モデル（slot 同一性の試行） |
| `v667_verify10.py` | stdout | 絶対 slot ごとの writer 一覧 |
| `v667_verify12.py` | `v667_12.txt` | 本体の各区間 dump・`FUN_00583DD0`・`push 0xFD3..FD6` サイト |
| `v667_verify13.py` | `v667_13.txt` | `0x575BC0` 以降の連続 dump・`0x576670`/`0x592390` の呼出設定 |
| `v667_verify14.py` | `v667_14.txt` | `FUN_00575610` 本体・`DNAM/HNAM/ENAM` 即値 xref |
| `v667_verify16.py` | `v667_16.txt` | `ret N` 実読（全 ret 一致＋thunk 追跡）・`[esp+0x1c]` 全命令・esp 線形モデル |

---

## 追補2（U-6 / U-7 の追加解析・2026-12-02）

- probe: `D:\re\v667_verify16.py`（出力 `D:\re\out\v667_16.txt`）。callee の `ret` を全列挙して即値を実読（`0x401aa0`=`ret 8`、`0x981630`/`0x98208b`=bare `ret`＝cdecl 等）。
- 起点の訂正: 前追補の `-5` は **`[部分確定]` へ降格**（比較右辺 `+8` への到達を閉じていないため）。

### U-6-1. `0x583DD7` の減算前 eax `[確定(命令)]`

- `FUN_00583DD0`: `0x583DD0 mov eax,[esp+4]`（arg1）→ `0x583DD7 add eax,-5`。
- 呼出元 `FUN_00592FB0`: `0x592FEF push 0xFD4; 0x592FF4 call 0x588BD0`（GetFloat）; `0x592FF9 call 0x9828C0`（ftol）; `0x593004 push eax; 0x593005 call 0x583DD0`。
- `0xFD4` = trait `wrapwidth`（`0x58AE7F push 0xFD4; 0x58AE84 push 0xA6A2CC`、§0-1）。race_name の XML は `<wrapwidth>425</wrapwidth>`（§5）`[XML]`。
- → **arg1 = ftol(wrapwidth trait) = 425 のとき、`[renderer+0xc] = 425 − 5 = 420`**（renderer = `[texttile+0xa0]`）。**「425→420」は成立**。「減算前 eax が別物」ではない。

### U-6-2. `renderer+0xc` が `params+8` に入るか `[未確定]`

- `params` は `FUN_00575610`（ctor、`0x575693 ret 0x14`）が構築。フィールドは `+8=arg1 / +0xc=arg2 / +0x10=arg3 / +0x14=arg4 / +0x18=0 / +0x1c=arg5(byte)`（`0x575666 mov [esi+8],eax` … `0x57567d mov byte [esi+0x1c],cl`）。比較 `0x576019 cmp ebx,[eax+8]` は **arg1** を読む。
- `params+8` の供給元は `FUN_00576670` の引数ポインタ経由（`0x5766FC mov ebp,[esp+0x78]; 0x576701 mov ecx,[ebp]` = ctor arg1）。この引数は `FUN_00592390` の 9 push（`0x5926E9..0x592706`）のいずれかだが、各 `lea reg,[esp+X]` の絶対スロットは push 深さ依存で、`call 0x401e20`（→`0x401aa0` は `ret 8`）と cdecl 2 件（`0x981630`/`0x98208b`、bare `ret`）が混在し、**絶対スロットを静的に確定できなかった**。
- 反証として確認できたこと: `FUN_00576670` が自身の `ecx`（= font オブジェクト。`0x59247A call 0x576a30; 0x59247F mov ebp,[eax+edi*4]` の戻りを `ecx` にして `0x592714 call 0x576670`）から読むのは `+8`/`+0x2c`/`+0x38` のみ。間接 `call` も無い。**`renderer+0xc` を読む命令は layout 経路に無い**。
- → `renderer+0xc`→`params+8` のコピーは本経路では確認できない。**420 を定数化しない**（ユーザ指示: wrapwidth の値をそのまま使い、補正は 1 箇所へ集約）。

### U-7. `[esp+0x1c]` の int / pointer `[部分確定]`

`FUN_00575B40` 内の `[esp+0x1c]` 参照は 13 件。**書き込みは 1 件のみ**、他 12 件は読み（`v667_verify16.py` 全列挙）:

```text
00575bc4  mov  dword ptr [esp + 0x1c], eax   ; raw 89 44 24 1c ← 唯一の書き込み（int 源 = _ftol2 戻り）
00575ca4  mov  ebp, dword ptr [esp + 0x1c]   ; raw 8b 6c 24 1c ← 読み（[ebp+0x1c] を改行文字として使用）
00575eeb  mov  edx, dword ptr [esp + 0x1c]   ; 読み（[edx+0x1c]）
00575f40  mov  ecx, dword ptr [esp + 0x1c]   ; 読み（lea ecx,[ecx+0x20]; call 0x67b1e0）
00576015  mov  eax, dword ptr [esp + 0x1c]   ; 読み（[eax+8] = 比較右辺）
005760b7 / 005761b6 / 0057628d / 005762cd / 005762e1 / 005762f5 / 0057634e / 0057639f  ; 読み
```

- **読み側に「int として読む」命令は無い。int は書き込み側の 1 件のみ**。
- esp の差: `0x575BC4` は loop 前（当該区間に push 無し）。`0x575CA4` は `call 0x401e20`（→`0x401aa0` = `ret 8`）が 4 push に対し 8 B しか戻さず、cdecl 2 件は `add esp,0xc`/`0x18` で戻すため、**store と read の esp は一致しない（8 B ずれ）**と読める。→ **同一スロットではなくフレーム slot の再利用（別変数）**。**矛盾ではない**（ユーザ指摘どおり）。
- ただし read 側ポインタの供給元 store を静的に特定できなかったため、**loop の params ポインタの object identity は `[部分確定]`**（U-7 として残す）。

### ret 実読（`v667_verify16.py`）

| target | ret | 含意 |
|---|---|---|
| `0x401aa0`（`0x401e20` の jmp 先） | `ret 8` | `call 0x401e20` は 8 B だけ戻す |
| `0x981630` | bare `ret` | cdecl（`add esp,0xc` で戻す） |
| `0x98208b` | bare `ret` | cdecl（`add esp,0x18` で戻す） |
| `0x588bd0` / `0x588b80` / `0x588c10` | `ret 4` 混在＋bare | GetFloat/GetBool 系 |
| `0x70b780` | `ret 4` / bare 混在 | — |

---

## 追補3（U-6 fork の確定・2026-12-02）

- probe: `D:\re\v667_verify17.py`〜`v667_verify19.py`（出力 `D:\re\out\v667_17.txt`〜`v667_19.txt`）。追加: `FUN_0057de00` 実読。
- 到達: 各 `lea reg,[esp+X]` の絶対スロットを線形 esp モデルで算出（`call` の `ret N` は実読テーブル）。

### 1. `params` の正体 `[確定(命令)]`

- `FUN_00576670` の **arg2** = `0x576713 lea edx,[esp+0x3c]`（esp delta=-112 → **絶対 base-52**）。
- `FUN_00575610` の**出力** = `0x57670A lea ecx,[esp+0x50]`（esp delta=-132 → **絶対 base-52**）。
- → **arg2 == ctor 出力**（同一スロット）。**arg1** = `0x576718 lea eax,[esp+0x18]`（delta=-116 → 絶対 base-92）= テキスト源（`*arg1` = char*、`0x57669D mov eax,[eax]`）。
- → `0x576019` の `eax` は `0x576015 mov eax,[esp+0x1c]` の値（**`mov eax,ecx` ではない**）。`[esp+0x1c]` は **params（ctor 出力）を指すポインタ**。
- ctor 出力の型: `+0`=heap 文字列、`+8/+0xc/+0x10/+0x14`=int、`+0x1c`=byte（折返し文字）、`+0x20/+0x24`=リスト。**vtable/RTTI を持たない**（ctor は vtable を書かない）。

### 2. `params+8` の書き手と値 `[確定(命令)]`

- 書き手は ctor `0x575666 mov [esi+8],eax`（arg1）のみ。prologue は `0x575B81 mov [eax+8],0x7fffffff`（≤0 のときだけ clamp）。
- ctor arg1 = `FUN_00576670` の `*[esp+0x78]`（=`0x5766FC mov ebp,[esp+0x78]; 0x576701 mov ecx,[ebp]`）。
- `[esp+0x78]` = `FUN_00592390` の **8th push** = `0x592701 lea edx,[esp+0x38]`（delta=-212 → **絶対 -156**）。
- 絶対 -156 の書き手（`v667_verify19.py`）:
  - `0x592402 mov [esp+0x20],eax` — `eax` = `ftol(GetFloat(0xFD4))`（`0x5923F1 call 0x588BD0` → `0x5923F6 call 0x9828C0`）。**wrapwidth trait = XML `425`**。
  - `0x592691 mov [esp+0x1c],eax` — `<1` のときだけの clamp（`max(1, ftol(0x57d7a0()))`、`0x57d7a0` は解像度比）。
- → **`params+8 = ftol(0xFD4) = 425`（race_name、生 wrapwidth）**。

### 3. `renderer+0xc`（420）は折返しに到達しない `[確定(命令)]`

- `+0xa0`（=`renderer`）は `FUN_00592390` / `FUN_00575B40` で **0 回参照**（`v667_verify17.py`）。`FUN_00576670` の間接 call も 0。
- `renderer+0xc`（=`wrapwidth−5`=420）を読むのは **fit 述語 `FUN_0057de00`**: `0x57DE40 cmp eax,[esi+0xc]`（`eax = ftol(text extent)`, `0x57DE4C ret 4`）→ `measured <= 420` を返す。
  - 注: `FUN_0057de00` の `esi` が `[tile+0xa0]` と同一かは `[部分確定]`（`+0xc` と `+0x14`(font index) を読む点は一致）。

### 4. 2 つの上限の所在 `[確定(命令)]`

| 用途 | オブジェクト | フィールド | 値（race_name） | 読む命令 |
|---|---|---|---|---|
| **折返し判定** | `FUN_00575610` の params | `+8` | **425**（生 wrapwidth） | `0x576019 cmp ebx,[eax+8]` |
| **収まり判定（fit）** | renderer `[tile+0xa0]` | `+0xc` | **420**（wrapwidth−5） | `0x57DE40 cmp eax,[esi+0xc]` |

- **`renderer+0xc` → `params+8` のコピーは無い**（`ctx+8` の書き手は ctor の 1 件のみ）。
- **訂正**: 追補 §0-3 / §5 の「折返しの実効幅 = wrapwidth−5 = 420」は誤り。**折返し境界 = 425（−5 なし）**、**fit 境界 = 420（−5 あり）**。両者は別機能。
- port 整合: `menu_ui_builder.cpp:127 node.wrap_width = traitNumber(...,"wrapwidth",...)` = **425**（正しい）。`NAME_MAX_WIDTH = 420` は fit 用（`renderer.cpp:9204` が `FUN_0057de00` を根拠にしており正しい）。

### 5. `#218` 実装への含意（確定）

- 折返し: `wrap_width = wrapwidth trait 生値`（race_name は 425）。境界は `line_width > wrap_width` で折る（`jle` 排他）。**420 を折返しに使わない**。
- `−5` は fit 述語（別機能）の値。折返しに渡すと二重計上。

### 追補3 の probe

| probe | 出力 | 内容 |
|---|---|---|
| `v667_verify17.py` | `v667_17.txt` | `ret` 実読・`FUN_00576670` の lea 絶対スロット・`+8` 書き手・`+0xa0` 参照数 |
| `v667_verify18.py` | `v667_18.txt` | `FUN_00592390` の 9 push ターゲット絶対スロット |
| `v667_verify19.py` | `v667_19.txt` | `FUN_00592390` の全 store 絶対スロット（-156 / -152 の同定） |

---

## 追補4（fit 述語の対象オブジェクト・2026-12-02）

- `FUN_0057de00` の `esi` を確定。`FUN_0057de00` の呼出元は `FUN_0057ff50` の **1 件**（`callers_of(0x57DE00)`、`v667_verify17.py`）。
  - `FUN_0057ff50` は入力ハンドラ（editor, key）。`0x57FF65 mov ebp,ecx`（`this`）→ `0x5800B7 mov ecx,ebp; 0x5800B9 call 0x57de00`。→ **`esi` = `FUN_0057ff50` の `this`（editor）**。
  - editor の実体は **`[obj+0x8ec]`**: `FUN_005c3dd0` が `0x5C3DE6 mov ecx,[esi+0x8ec]; 0x5C3DED call 0x57ff50`。
  - `[obj+0x8ec]` の `+0xc` を `FUN_00583DD0` が設定: `FUN_005c2730` の `0x5C2773 mov ecx,[esi+0x8ec]; 0x5C277A call 0x583DD0`（`0x5C2764 push 0xFD4` → `ftol` → arg）。
  - → **`FUN_0057de00` の `[esi+0xc]` = editor `[obj+0x8ec]+0xc` = `425−5 = 420`**。
- 注: R6 追補3 で扱った「renderer」は `FUN_00592FB0` の `[tile+0xa0]`（別オフセット）。`[tile+0xa0]` と editor `[obj+0x8ec]` が同一インスタンスかは `[部分確定]`（別オブジェクトでも、どちらも `FUN_00583DD0` で `+0xc = wrapwidth−5` にされるため `NAME_MAX_WIDTH=420` の根拠は同じ）。
- **`NAME_MAX_WIDTH = 420` は editor の `+0xc`（=fit 述語の入力）で裏付けられる**。`[確定(命令)]`

- 【訂正 2026-12-04・append-only】`v679`（wrap 規則の実測）によれば**行数上限は `params+0x14`**。本ノートの「editor `[obj+0x8ec]+0xc`」＝`+0xc` は**誤り**（行数上限の位置ではない）。旧記述は削除せず残す。正典は `tmp/re/v679_wrap_rules.md`。

---

## 追補5（`params` フィールドの同定と上限挙動・2026-12-04, v679 追補）

- **同定（命令・trait 登録で確認）**: `params+8` = `wrapwidth`(trait `0xFD4`) / **`params+0xc` = `wraplimit`(trait `0xFD5`)** / **`params+0x14` = `wraplines`(trait `0xFD6`)**。`params+0x10` は唯一の呼出元が 0 を渡す。
  - trait 登録: `0x58AE7F push 0xFD4; push 0xA6A2CC("wrapwidth")` / `0x58AE5D push 0xFD5; push 0xA6A2E4("wraplimit")` / `0x58AE6E push 0xFD6; push 0xA6A2D8("wraplines")`（`v679_08.txt`）。
  - ctor `FUN_00575610`: `+8=*arg2` / `+0xc=*arg3` / `+0x10=0` / `+0x14=arg5val`（`v679_09.txt`）。
  - `+0xc`(wraplimit) は本体で **clamp（`0x575B84`/`0x575B89`）以外に読まれない**（上限判定には使われない）。
- **行数上限 = `params+0x14`(`wraplines`)**（`0x57625E cmp [esp+0x5c],0`、slot=`E-1160`←`[edx+0x14]`）。**本ノート §3 の「`+0xc`」は誤り** → `wraplines`(`+0x14`) に訂正。
- **上限到達時の挙動 = 打ち切り**（超過行を捨て、`0x5762b0 mov byte [esi+edi],0` で NUL 終端。省略記号なし）。
- **空白も `~` も無い文字列 = 文字分割＋`-`**（`0x576176 mov byte [esi+edi],0x0a` / `0x57617a mov byte [esi+edi-1],0x2d`）。
- 正典: `tmp/re/v679_wrap_rules.md`（追補 v679-2）。`#218` の実装はこの 2 点（`wraplines` 上限・文字分割ハイフン）を使う。
