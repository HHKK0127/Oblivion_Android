id: v758
title: v758 — trait `0xFEF`（`pagecount`, id 4079）の producer / consumer 確定
claim: v758 — trait `0xFEF`（`pagecount`, id 4079）の producer / consumer 確定
status: confirmed
kind: 確定
targets: 0xFEF, 0x578960, 0x5927CF, 0x5928FE, 0x578c10, 0xFD7, 0x58ABC6, 0x58a0a0, 0x592784, 0x592613, 0x59280F, 0x5928e5
evidence: 確定(命令), 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0xFEF, status: hypothesis, text: "# v758 — trait `0xFEF`（`pagecount`, id 4079）の producer / consumer 確定"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（本便頭で `md5sum` 再確認）、ImageBase `0x400000`。"}
  - {target: 0xFEF, status: hypothesis, text: "- 背景: `0xFEF`=pagecount、`0xFD7`=pagenum（`tmp/re/v721_text_draw_canon.md` / `tmp/re/trait_names.tsv` / `tmp/re/trait_reg.txt`）。`tmp/re/v756_pagenum.md` は**存在しない**（`ls tmp/re/v75*` で不在確認）。よって §3 は既知の id 関係に留める。"}
  - {target: 00589fc6, status: hypothesis, text: "00589fc6  id=0xfef  pagecount"}
  - {target: 00589fd7, status: hypothesis, text: "00589fd7  id=0xfd7  pagenum"}
  - {target: 0x589FC6, status: hypothesis, text: "- **`0x589FC6`**: 名前→id 登録列（`0x589D51..0x58A3C2`）。"}
  - {target: 0x58ABC6, status: hypothesis, text: "- **`0x58ABC6`**: 別の登録列。objdump 実読:"}
  - {target: 0xfef, status: hypothesis, text: "58abc6: 68 ef 0f 00 00   push 0xfef"}
  - {target: 0xa6a43c, status: hypothesis, text: "58abcb: 68 3c a4 a6 00   push 0xa6a43c     ; 名前 \"pagecount\"（v185 n220 = 0xA6A43C）"}
  - {target: 0x58a0a0, status: hypothesis, text: "58abd2: e8 c9 f4 ff ff   call 0x58a0a0     ; 登録ヘルパ（arg1=名前, arg2=id）"}
  - {target: 0x58A0A0, status: hypothesis, text: "- `0x58A0A0` 本体（zword 実読）: arg1=`[esp+0x1c]`（名前文字列、先頭 `'&'`(0x26) 分岐あり）、`test` 後に 0x10 を確保し `0x589EB0` を呼ぶ＝**名前付き trait スロット登録**。値の producer ではない。"}
  - {target: 0xFEF, status: hypothesis, text: "### 2. writer 全件（`push 0xFEF` 即値 census）"}
  - {target: 0xfef, status: hypothesis, text: "572731:  58abc6:  push 0xfef   （§1 の登録）"}
  - {target: 0xfef, status: hypothesis, text: "583418:  5928fe:  push 0xfef   （本節の SetFloat writer）"}
  - {target: 0xfef, status: hypothesis, text: "grep -ciE \"0xfef\\b\" objdump_text.txt           ->  2 件（うち cmp/mov 形は 0）"}
  - {target: 0x58ABC6, status: hypothesis, text: "- **`0x58ABC6`** = 登録（§1）。**値書込ではない**。"}
  - {target: 0x5928FE, status: hypothesis, text: "- **`0x5928FE`** = 唯一の SetFloat writer。objdump 実読:"}
  - {target: 0x98, status: hypothesis, text: "5928e5: db 84 24 98 00 00 00  fild   DWORD PTR [esp+0x98]   ; 値ロード"}
  - {target: 0x88, status: hypothesis, text: "5928ec: 8b 94 24 88 00 00 00  mov    edx,[esp+0x88]"}
  - {target: 0x8c, status: hypothesis, text: "5928f3: 8b 84 24 8c 00 00 00  mov    eax,[esp+0x8c]"}
  - {target: 0xfef, status: hypothesis, text: "5928fe: 68 ef 0f 00 00        push   0xfef"}
  - {target: 0x34, status: hypothesis, text: "592909: 89 44 24 34           mov    [esp+0x34],eax"}
  - {target: 0x58ceb0, status: hypothesis, text: "59290d: e8 9e a5 ff ff        call   0x58ceb0               ; SetFloat(0xFEF, f)"}
  - {target: 0x58CEB0, status: hypothesis, text: "- `0x58CEB0` = 素の SetFloat（v740 §5、trait id + float / `ret 8`）。**`0xFEF` の writer はこの 1 件のみ。固定 offset への直書きは 0 件**（`0xfef` は即値 push 2 件以外に現れない）。"}
  - {target: 0x5928FE, status: hypothesis, text: "### 3. `0x5928FE` の実行分岐"}
  - {target: 0x5926A4, status: hypothesis, text: "- `0x5926A4 cmp BYTE [esp+0x17],bl` / `0x5926A8 jne 0x592784`、`0x5926B3 cmp BYTE [eax+0x14],bl` / `0x5926B6 jne 0x592784`。"}
  - {target: 0x17, status: hypothesis, text: "- `[esp+0x17]`=`(ishtml>0)`（`0x59249E GetFloat(0xFD8)` と `0x0` 比較、v741）。`[eax+0x14]`=`0x576A30()` 戻り＋0x14 の font 表 byte フラグ（v741/v724）。"}
  - {target: 0x5928FE, status: hypothesis, text: "- **`0x5928FE` は `0x592784`（`ishtml!=0 || fontflag!=0`）側にのみ存在**。`0x5926BC`（両方 0）側は `0x59277F jmp 0x592933` で `0x592784..0x592930` を飛ばす。→ **pagecount 書込は「layout 0x576670 を回さない条件」でのみ走る**。"}
  - {target: 0x98, status: hypothesis, text: "### 4. 書込値の由来（`[esp+0x98]` の物理スロット）"}
  - {target: 0x98, status: hypothesis, text: "`[esp+0x98]` の参照は全体で 2 件（即値 grep `esp\\+0x98`）:"}
  - {target: 0x98, status: hypothesis, text: "5927cf: 89 9c 24 98 00 00 00  mov DWORD PTR [esp+0x98],ebx   ; 0 初期化（ebx=0）"}
  - {target: 0x98, status: hypothesis, text: "5928e5: db 84 24 98 00 00 00  fild DWORD PTR [esp+0x98]      ; 読み"}
  - {target: 0x5927CF, status: hypothesis, text: "- **両者は同一物理セル**（間に push/pop/call が無く `esp` 不変、後述の相対算術）。よって値 = `0x5927CF` で書いた `ebx`。"}
  - {target: 0x5924A9, status: hypothesis, text: "- `ebx` は関数内で `0x5924A9 xor ebx,ebx`（1 回）と `0x592A58 pop ebx` のみ（`sed -n '583016,583526p' | grep -E 'mov +ebx|xor +ebx|...'`）。**`ebx`=0 固定**。"}
  - {target: 0x98, status: hypothesis, text: "- ただし `[esp+0x98]` は呼び出し先がポインタ経由で上書きし得るため、次節で追う。"}
  - {target: 0x592850, status: hypothesis, text: "- `esp@0x592850` = `esp@0x5927cf`（`0x5927d6..0x59284f` は mov/jcc のみ）。"}
  - {target: 0x59285c, status: hypothesis, text: "- `0x59285c lea eax,[esp+0x70]`（`esp@0x59285c = esp@0x592850 - 4`）→ 渡すポインタ `P = esp@0x5927cf + 0x6c`。"}
  - {target: 0x98, status: hypothesis, text: "- `[esp+0x98]@0x5927cf = esp@0x5927cf + 0x98 = P + 0x2C`。"}
  - {target: 0x98, status: hypothesis, text: "- `[esp+0x98]@0x5928e5` の `esp` は区間（`push eax`×2 ＋ `sub esp,8` ＋ `push ebx/edx` ＋ `call 0x4028d0(ret 8)` ＋ `call 0x576a30(ret 0)` ＋ `call 0x578c10(ret 0x10)`）で正味 0 → 同じく `P + 0x2C`。"}
  - {target: 0x2C, status: hypothesis, text: "- → **pagecount 値 = ポインタ `P` の指す構造体の +0x2C**。"}
  - {target: 0x2C, status: hypothesis, text: "### 5. `P+0x2C` を書く者 = `0x578C10`→`0x578960`（layout ヘルパ）"}
  - {target: 0x5928A4, status: hypothesis, text: "`0x5928A4 call 0x578c10`（第 3 引数 = `P`。zword: `mov ebx,[esp+34h]` で arg3=ebx、`call 0x578960` の arg2 に渡す）。"}
  - {target: 0x578960, status: hypothesis, text: "`0x578960`（zword 実読、関数 `0x578960..0x578C0A`）:"}
  - {target: 0x2C, status: hypothesis, text: "578b5c: mov [esi+2Ch],edi        ; P+0x2C = 0"}
  - {target: 0x0C, status: hypothesis, text: "578b6a: mov eax,[ebp+0Ch]        ; eax = P+0x0C"}
  - {target: 0x2C, status: hypothesis, text: "578b6d: mov [esi+2Ch],eax        ; P+0x2C = P+0x0C   ★"}
  - {target: 0x18, status: hypothesis, text: "578bbd: add [esi+20h],edx        ; 子の +0x18/+0x20 を加算"}
  - {target: 0x10, status: hypothesis, text: "578bc0..578bce: [esi+1Ch] を子の +0x10 で max 更新"}
  - {target: 0x578960, status: hypothesis, text: "- `esi` = 0x578960 の arg2 = `P`（`0x57899A mov esi,[esp+70h]`、以降再代入なし、`0x578BF5 pop esi`）。"}
  - {target: 0x578960, status: hypothesis, text: "- また 0x578960 は `[P+0x1C]/[P+0x20]` を `<2` のとき `INT_MAX` に clamp（呼出側 `0x592834/0x59283D` の `INT_MAX` 既定と一致）。"}
  - {target: 0x2C, status: hypothesis, text: "- → **pagecount = `P+0x2C` = `P+0x0C`（0x578960 が転記）。**"}
  - {target: 0x0C, status: hypothesis, text: "### 6. `P+0x0C` の由来（相対算術）"}
  - {target: 0x59280F, status: hypothesis, text: "- `0x59280F mov ecx,[esp+0x50]` / `0x592813 mov [esp+0x78],ecx`。`[esp+0x78]@0x592813 = P+0x0C`（`esp@0x592813 = esp@0x5927cf`）。"}
  - {target: 0x50, status: hypothesis, text: "- `[esp+0x50]@0x59280f = P-0x1C`。"}
  - {target: 0x592553, status: hypothesis, text: "- 正規化ブロック（`0x592553..0x592613`）は 4 つの float を `[esp+0x50]/[esp+0x58]/[esp+0x5c]/[esp+0x60]@0x5925ec/0x5925fb/0x59260a/0x592613` に格納（out0..out3）。"}
  - {target: 0x5927cf, status: hypothesis, text: "- `esp@0x5927cf = esp@0x5925fb + 8`（共有区間 `0x592617 call 0x4028d0 ret 8` の +8、以降 0）→ `[esp+0x50]@0x59280f` の物理セル = `[esp+0x58]@0x5925fb` = **out1**。"}
  - {target: 0x4c, status: hypothesis, text: "- 呼出側は `[esp+0x4c..0x58]`（= out0..out3）を `P+0x08..P+0x14` に転記（`0x592807/0x59280f/0x592817/0x59282c`）。"}
  - {target: 0xFCC, status: hypothesis, text: "正規化ブロックは `0xFCC`(red)/`0xFCD`(green)/`0xFCE`(blue)/`0xFA7`(alpha) をロードし（`0x592598` blue / `0x5925b1` green / `0x5925c8` red、alpha は `[esp+0x18]`）、fdiv 連鎖で 4 値を出す典型の**色/alpha 正規化**。out1 はその 2 番目（green 系）に相当する。**行数・`0xFD6`(wraplines)・`0xFCA`/`0xFCB`・子要素数を数える式は本経路に存在しない**。"}
  - {target: 0xFEF, status: hypothesis, text: "### 7. reader 全件（`push 0xFEF` 前の GetFloat/GetString/HasTrait）"}
  - {target: 0x58ABC6, status: hypothesis, text: "- 2 件は登録 (`0x58ABC6`) と SetFloat (`0x5928FE`)。**`0x588BD0`(GetFloat) / `0x588C10`(GetString) / `0x588B80`(HasTrait) の直前に `push 0xfef` は 0 件**。"}
  - {target: 0xFEF, status: hypothesis, text: "- → **`0xFEF` を即値 id で読む site は 0 件（reader negative）**。engine 内に consumer 無し。 **`[確定(命令)(negative)]`（2026-12-09 v790）**: この「reader 0」は **即値 `push 0xFEF` census に限る**。XML は `pagecount` を **3 site で読む**（`menus/book_menu.xml:60/65 <copy>`、`:241 <lt src=\"book_page_1_text\" trait=\"pagecount\"/>`）。trait 名は compile 時に id `0xFEF` へ解決されノード `+0x18` に入るため eval 経路に `push 0xFEF` は出ない（`copy` `0x58C381` が `[edi+0x18]` を id 比較）。→ **「即値 site 0。XML consumer は 3 件」**（詳細 `tmp/re/v790_trait_consumer_paths.md`）。"}
  - {target: 0xFD7, status: hypothesis, text: "### 8. `0xFD7`（pagenum）との整合（1 行）"}
  - {target: 0xfd7, status: hypothesis, text: "`push 0xfd7` は 2 件: `0x58ABD7`（登録、名前 `0xA6A434`）と **`0x592482`（= `TileText::render` 自身の `call 0x588BD0` = GetFloat 読み 1 件、`0x59248E f2i` → `0x59249A mov [esp+0x34],eax`）**。→ **pagenum は render の入力（consumer=render）、pagecount は render の出力（producer=render）で、役割が対**（`0xFD7` writer / `0xFEF` reader はいずれも 0 件）。"}
  - {target: 0x5928FE, status: hypothesis, text: "| 1 writer 全件 | 値書込 = **`0x5928FE`（`SetFloat(0xFEF)`）1 件のみ**。他は登録 `0x58ABC6` / `0x589FC6`。固定 offset 直書き 0 件 | `[確定(命令)]` |"}
  - {target: 0xfef, status: hypothesis, text: "| 2 reader 全件 | **即値 site 0 件**（`push 0xfef` 全 2 件は writer/登録。GetFloat/GetString/HasTrait 前置 0）。**XML consumer は 3 件**（`menus/book_menu.xml:60/65` `<copy>`、`:241` `<lt>`。v790） | `[確定(命令)]` |"}
  - {target: 0xFD6, status: hypothesis, text: "| 3 何が数えるか | **行数・`0xFD6`・`0xFCA`/`0xFCB`・子要素数のいずれでもない**。`0x578C10`→`0x578960` が `P+0x2C := P+0x0C` と転記するのみ。`P+0x0C` = 正規化ブロック(`0x592553..0x592613`)の 2 番目の出力 | `[部分確定]` |"}
  - {target: 0x5927CF, status: hypothesis, text: "| 4 値の由来 | `0x5927CF` で `0` 初期化 → `0x578C10`(=`0x578960`) が `P+0x2C` を `P+0x0C` で上書き → `0x5928E5 fild` → SetFloat。`P+0x2C`=`P+0x0C`=green 系正規化値 | `[部分確定]`（転記は `[確定(命令)]`、値の意味は未確定） |"}
  - {target: 0x592784, status: hypothesis, text: "| 5 実行条件 | `0x592784` 側（`ishtml!=0 \\|\\| fontflag!=0`）のみ。`0x5926BC` 側は `0x59277F jmp 0x592933` で飛ばす | `[確定(命令)]` |"}
  - {target: 0xFD7, status: hypothesis, text: "| 6 `0xFD7` 整合 | pagenum=render の**入力**（`0x592482` GetFloat）、pagecount=render の**出力**。writer/reader は対称 | `[確定(命令)]` |"}
  - {target: 0xFEF, status: hypothesis, text: "- `0xFEF` は **C++ 即値では producer のみ・consumer 0**。**XML は `pagecount` を 3 site で消費する**（`book_menu.xml:60/65/241`、v790）。port で pagecount を「総ページ数」として扱うなら、engine は本ビルドでその値を与えていない（本経路は色正規化値を書くだけ）。**→ XML consumer は在るので、port は `pagecount` の読み手（`<copy>`/`<lt>` の trait 解決）を実装する必要がある**（値が「総ページ数」でない producer 側の問題は別・v758 §6）。"}
  - {target: 0x5926BC, status: hypothesis, text: "- 書込は `ishtml`/`fontflag` 条件側にのみ走る（`0x5926BC` 側では pagecount は不変）。"}
  - {target: 0x0C, status: hypothesis, text: "- 値は必ず `0` か `P+0x0C`（`0x578960` が early-return する入力では `0` のまま。`0x578960` は arg1 の `[arg1]==0` と `0x577C10` 戻り≠0 で早期 return）。"}
  - {target: 0xfef, status: hypothesis, text: "- **「外部 producer が居る」という事前期待は成立しない**。`push 0xfef` は全 2 件で、値書込は render 自身の `0x5928FE` 1 件。writer は **render 内の自己設定**（同一関数内で `0x5927CF` 初期化 → `0x5928E5` 読出）。外部（他関数）producer は 0 件。"}
  - {target: 0x5928FE, status: hypothesis, text: "- **「reader が writer と同一関数内に居る（自己 read-back）」も成立しない**。render は `0x5928FE` の後 `0xFEF` を再読しない（`GetFloat(0xFEF)` は全体 0 件）。"}
  - {target: 0xFCC, status: hypothesis, text: "- **「行数/wraplines を数える」期待も否定**: 正規化ブロックは `0xFCC/FCD/FCE/FA7`（色/alpha）のみを入力に取り、`0xFD6`(wraplines) は `P+0x20` へ、`0xFD5`(wraplimit) は `P+0x28` へ入るが `P+0x2C`(pagecount) には入らない。"}
  - {target: 0x0C, status: hypothesis, text: "- `P+0x0C`（=out1）の**数値的意味**。正規化ブロック `0x592553..0x592613` の 4 出力 out0..out3 は red/green/blue/alpha の fdiv 連鎖だが、out1 が green 正規化値である確証（fdiv の被除/除数対応）までは本便で詰められていない。"}
  - {target: 0x58A0A0, status: hypothesis, text: "- `0x58A0A0` 登録ヘルパの `0x589EB0` 以降（name 先頭 `'&'` 分岐の意味）。"}
  - {target: 0x04, status: hypothesis, text: "- `P+0x04`（`0x5894D0()` 戻り、リスト先頭として `0x578960` が辿る）、`P+0x1C`/`+0x20`/`+0x30`（子集約）の正式名。"}
  - {target: 0xFEF, status: hypothesis, text: "- id を計算で作って `0xFEF` を read/write する経路の有無（即値 census では否定できない）。"}
  - {target: 0x578C10, status: hypothesis, text: "- `0x578C10` の他の caller（本レンダ経路以外で `P+0x2C` が page count として使われる可能性）。"}
  - {target: 0xFEF, status: hypothesis, text: "- 本項の「reader 0」は **`push 0xFEF` 即値を前置する `GetFloat`/`GetString`/`HasTrait` の census に限る**（§7）。id を実行時に計算する経路は本 census では否定できない（§7 注意・§未確認に既記）。"}
  - {target: 0x589FC6, status: hypothesis, text: "- → したがって **「consumer 0」は「即値 id で読む site が 0」の意味に限定**する。trait 名→id 解決（`0x589FC6`/`0x58A0A0`）を経由する**データ駆動 read の有無は未確認**（`book_menu.xml` が消費する以上、reader が存在する蓋然性が高い）。`[部分確定]`"}
  - {target: 0x58ABC6, status: hypothesis, text: "- **確定（2026-12-09 v790）**: データ駆動 read は**存在する**。経路 = 登録（`0x58ABC6`）→ compile で `trait=\"pagecount\"` を id `0xFEF` に解決しノード `+0x18` へ → eval `0x58BEE0`→`0x58B220(this,id)` が id 一致 slot を解決 → `copy`(`0x58C381`)/`lt`(`0x58C595`)。主文の「reader 0」は **即値 census 限定**。`[確定(命令)]`（`tmp/re/v790_trait_consumer_paths.md` §4）"}
  - {target: 0x0C, status: hypothesis, text: "- 値の意味（`P+0x0C`=out1 が色正規化値か）も §未確認のまま。"}
  - {target: 0xfef, status: hypothesis, text: "- 本便: `push 0xfef` census（objdump 全域 2 件）、`0x5928FE`/`0x5928E5`/`0x5927CF` 実読、`esp` 相対算術（直線区間）、`0x578c10`/`0x578960` 本体（zword）、`0x58A0A0` 本体、`push 0xfd7` census（2 件）。"}
  - {target: 0x5926A4, status: hypothesis, text: "- 前提: v740（分岐条件 `0x5926A4..0x5926B6` / `0x58CEB0`=SetFloat / tail `0xFCB`/`0xFCA`）、v741（`0xFD8`=ishtml / `0x578C10` 常に AL=1）、v721（render `0x592390` の trait 列）、v185（name ptr `0xA6A43C`=`pagecount`）、`trait_reg.txt` / `trait_names.tsv`。"}
  - {target: 0xFEF, status: hypothesis, text: "- **結論: `0xFEF`(pagecount) の producer は `TileText::render` `0x5928FE` の 1 件のみ（値 = 構造体 `P` の +0x2C、`0x578960` が `P+0x0C` を転記）、consumer は 0 件。行数/wraplines/子要素数の計数は無い。** `tmp/re/v756_pagenum.md` は存在せず引用不可。"}
値表: claims.tsv#41949-42035, targets.tsv

# v758 — trait `0xFEF`（`pagecount`, id 4079）の producer / consumer 確定

- 対象: `/mnt/d/re/Oblivion.exe`、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（本便頭で `md5sum` 再確認）、ImageBase `0x400000`。
- 正典: `/mnt/d/re/objdump_text.txt`（2,278,001 行）＋ `/mnt/d/re/addr_index.tsv`。即値 grep を使用。
- 背景: `0xFEF`=pagecount、`0xFD7`=pagenum（`tmp/re/v721_text_draw_canon.md` / `tmp/re/trait_names.tsv` / `tmp/re/trait_reg.txt`）。`tmp/re/v756_pagenum.md` は**存在しない**（`ls tmp/re/v75*` で不在確認）。よって §3 は既知の id 関係に留める。
- 命令読みは zword（`tools["zword"]`、`instructions_at`/`decompile`）併用。関数境界・caller は objdump を正とした。

---

## 事実

### 1. trait 名 `pagecount` の登録（2 か所）

`trait_reg.txt`（先行 probe の派生）:

```
00589fc6  id=0xfef  pagecount
00589fd7  id=0xfd7  pagenum
```

- **`0x589FC6`**: 名前→id 登録列（`0x589D51..0x58A3C2`）。
- **`0x58ABC6`**: 別の登録列。objdump 実読:

```
58abc6: 68 ef 0f 00 00   push 0xfef
58abcb: 68 3c a4 a6 00   push 0xa6a43c     ; 名前 "pagecount"（v185 n220 = 0xA6A43C）
58abd0: 8b ce            mov ecx,esi
58abd2: e8 c9 f4 ff ff   call 0x58a0a0     ; 登録ヘルパ（arg1=名前, arg2=id）
```

- `0x58A0A0` 本体（zword 実読）: arg1=`[esp+0x1c]`（名前文字列、先頭 `'&'`(0x26) 分岐あり）、`test` 後に 0x10 を確保し `0x589EB0` を呼ぶ＝**名前付き trait スロット登録**。値の producer ではない。

### 2. writer 全件（`push 0xFEF` 即値 census）

grep パターンと件数（`objdump_text.txt` 全体、即値 grep）:

```
grep -nE "push +(0x)?fef\b" objdump_text.txt   ->  2 件
  572731:  58abc6:  push 0xfef   （§1 の登録）
  583418:  5928fe:  push 0xfef   （本節の SetFloat writer）
grep -ciE "0xfef\b" objdump_text.txt           ->  2 件（うち cmp/mov 形は 0）
```

- **`0x58ABC6`** = 登録（§1）。**値書込ではない**。
- **`0x5928FE`** = 唯一の SetFloat writer。objdump 実読:

```
5928e5: db 84 24 98 00 00 00  fild   DWORD PTR [esp+0x98]   ; 値ロード
5928ec: 8b 94 24 88 00 00 00  mov    edx,[esp+0x88]
5928f3: 8b 84 24 8c 00 00 00  mov    eax,[esp+0x8c]
5928fa: 51                    push   ecx                    ; 値スロット確保
5928fb: d9 1c 24              fstp   DWORD PTR [esp]
5928fe: 68 ef 0f 00 00        push   0xfef
592903: 8b ce                 mov    ecx,esi
592909: 89 44 24 34           mov    [esp+0x34],eax
59290d: e8 9e a5 ff ff        call   0x58ceb0               ; SetFloat(0xFEF, f)
```

- `0x58CEB0` = 素の SetFloat（v740 §5、trait id + float / `ret 8`）。**`0xFEF` の writer はこの 1 件のみ。固定 offset への直書きは 0 件**（`0xfef` は即値 push 2 件以外に現れない）。

### 3. `0x5928FE` の実行分岐

- `0x5926A4 cmp BYTE [esp+0x17],bl` / `0x5926A8 jne 0x592784`、`0x5926B3 cmp BYTE [eax+0x14],bl` / `0x5926B6 jne 0x592784`。
- `[esp+0x17]`=`(ishtml>0)`（`0x59249E GetFloat(0xFD8)` と `0x0` 比較、v741）。`[eax+0x14]`=`0x576A30()` 戻り＋0x14 の font 表 byte フラグ（v741/v724）。
- **`0x5928FE` は `0x592784`（`ishtml!=0 || fontflag!=0`）側にのみ存在**。`0x5926BC`（両方 0）側は `0x59277F jmp 0x592933` で `0x592784..0x592930` を飛ばす。→ **pagecount 書込は「layout 0x576670 を回さない条件」でのみ走る**。

### 4. 書込値の由来（`[esp+0x98]` の物理スロット）

`[esp+0x98]` の参照は全体で 2 件（即値 grep `esp\+0x98`）:

```
5927cf: 89 9c 24 98 00 00 00  mov DWORD PTR [esp+0x98],ebx   ; 0 初期化（ebx=0）
5928e5: db 84 24 98 00 00 00  fild DWORD PTR [esp+0x98]      ; 読み
```

- **両者は同一物理セル**（間に push/pop/call が無く `esp` 不変、後述の相対算術）。よって値 = `0x5927CF` で書いた `ebx`。
- `ebx` は関数内で `0x5924A9 xor ebx,ebx`（1 回）と `0x592A58 pop ebx` のみ（`sed -n '583016,583526p' | grep -E 'mov +ebx|xor +ebx|...'`）。**`ebx`=0 固定**。
- ただし `[esp+0x98]` は呼び出し先がポインタ経由で上書きし得るため、次節で追う。

**相対算術（robust、関数の直線区間のみ）**

- `esp@0x592850` = `esp@0x5927cf`（`0x5927d6..0x59284f` は mov/jcc のみ）。
- `0x59285c lea eax,[esp+0x70]`（`esp@0x59285c = esp@0x592850 - 4`）→ 渡すポインタ `P = esp@0x5927cf + 0x6c`。
- `[esp+0x98]@0x5927cf = esp@0x5927cf + 0x98 = P + 0x2C`。
- `[esp+0x98]@0x5928e5` の `esp` は区間（`push eax`×2 ＋ `sub esp,8` ＋ `push ebx/edx` ＋ `call 0x4028d0(ret 8)` ＋ `call 0x576a30(ret 0)` ＋ `call 0x578c10(ret 0x10)`）で正味 0 → 同じく `P + 0x2C`。
- → **pagecount 値 = ポインタ `P` の指す構造体の +0x2C**。

### 5. `P+0x2C` を書く者 = `0x578C10`→`0x578960`（layout ヘルパ）

`0x5928A4 call 0x578c10`（第 3 引数 = `P`。zword: `mov ebx,[esp+34h]` で arg3=ebx、`call 0x578960` の arg2 に渡す）。

`0x578960`（zword 実読、関数 `0x578960..0x578C0A`）:

```
578b50: mov ebp,[esp+70h]        ; ebp = arg2 = P
578b54: xor edi,edi
578b58: mov byte [esi+34h],0
578b5c: mov [esi+2Ch],edi        ; P+0x2C = 0
578b5f: mov [esi+1Ch],edi
578b62: mov [esi+20h],edi
578b65: mov [esi+30h],edi
578b68: je ...
578b6a: mov eax,[ebp+0Ch]        ; eax = P+0x0C
578b6d: mov [esi+2Ch],eax        ; P+0x2C = P+0x0C   ★
578b70: cmp [ebp+0Ch],edi
...
578bbd: add [esi+20h],edx        ; 子の +0x18/+0x20 を加算
578bc0..578bce: [esi+1Ch] を子の +0x10 で max 更新
578bd3: mov eax,[ebx+0Ch]
578bd6: mov [esi+30h],eax
```

- `esi` = 0x578960 の arg2 = `P`（`0x57899A mov esi,[esp+70h]`、以降再代入なし、`0x578BF5 pop esi`）。
- また 0x578960 は `[P+0x1C]/[P+0x20]` を `<2` のとき `INT_MAX` に clamp（呼出側 `0x592834/0x59283D` の `INT_MAX` 既定と一致）。
- → **pagecount = `P+0x2C` = `P+0x0C`（0x578960 が転記）。**

### 6. `P+0x0C` の由来（相対算術）

- `0x59280F mov ecx,[esp+0x50]` / `0x592813 mov [esp+0x78],ecx`。`[esp+0x78]@0x592813 = P+0x0C`（`esp@0x592813 = esp@0x5927cf`）。
- `[esp+0x50]@0x59280f = P-0x1C`。
- 正規化ブロック（`0x592553..0x592613`）は 4 つの float を `[esp+0x50]/[esp+0x58]/[esp+0x5c]/[esp+0x60]@0x5925ec/0x5925fb/0x59260a/0x592613` に格納（out0..out3）。
- `esp@0x5927cf = esp@0x5925fb + 8`（共有区間 `0x592617 call 0x4028d0 ret 8` の +8、以降 0）→ `[esp+0x50]@0x59280f` の物理セル = `[esp+0x58]@0x5925fb` = **out1**。
- 呼出側は `[esp+0x4c..0x58]`（= out0..out3）を `P+0x08..P+0x14` に転記（`0x592807/0x59280f/0x592817/0x59282c`）。
- → **pagecount = out1 = 正規化ブロックの 2 番目の出力**。

正規化ブロックは `0xFCC`(red)/`0xFCD`(green)/`0xFCE`(blue)/`0xFA7`(alpha) をロードし（`0x592598` blue / `0x5925b1` green / `0x5925c8` red、alpha は `[esp+0x18]`）、fdiv 連鎖で 4 値を出す典型の**色/alpha 正規化**。out1 はその 2 番目（green 系）に相当する。**行数・`0xFD6`(wraplines)・`0xFCA`/`0xFCB`・子要素数を数える式は本経路に存在しない**。

### 7. reader 全件（`push 0xFEF` 前の GetFloat/GetString/HasTrait）

```
grep -nE "push +(0x)?fef\b" objdump_text.txt   ->  2 件（§2）
```

- 2 件は登録 (`0x58ABC6`) と SetFloat (`0x5928FE`)。**`0x588BD0`(GetFloat) / `0x588C10`(GetString) / `0x588B80`(HasTrait) の直前に `push 0xfef` は 0 件**。
- → **`0xFEF` を即値 id で読む site は 0 件（reader negative）**。engine 内に consumer 無し。 **`[確定(命令)(negative)]`（2026-12-09 v790）**: この「reader 0」は **即値 `push 0xFEF` census に限る**。XML は `pagecount` を **3 site で読む**（`menus/book_menu.xml:60/65 <copy>`、`:241 <lt src="book_page_1_text" trait="pagecount"/>`）。trait 名は compile 時に id `0xFEF` へ解決されノード `+0x18` に入るため eval 経路に `push 0xFEF` は出ない（`copy` `0x58C381` が `[edi+0x18]` を id 比較）。→ **「即値 site 0。XML consumer は 3 件」**（詳細 `tmp/re/v790_trait_consumer_paths.md`）。
- （注意）`xrefs` は 32-bit で `incomplete`。id を計算で作る経路は本 census では否定できない（未確認）。

### 8. `0xFD7`（pagenum）との整合（1 行）

`push 0xfd7` は 2 件: `0x58ABD7`（登録、名前 `0xA6A434`）と **`0x592482`（= `TileText::render` 自身の `call 0x588BD0` = GetFloat 読み 1 件、`0x59248E f2i` → `0x59249A mov [esp+0x34],eax`）**。→ **pagenum は render の入力（consumer=render）、pagecount は render の出力（producer=render）で、役割が対**（`0xFD7` writer / `0xFEF` reader はいずれも 0 件）。

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 writer 全件 | 値書込 = **`0x5928FE`（`SetFloat(0xFEF)`）1 件のみ**。他は登録 `0x58ABC6` / `0x589FC6`。固定 offset 直書き 0 件 | `[確定(命令)]` |
| 2 reader 全件 | **即値 site 0 件**（`push 0xfef` 全 2 件は writer/登録。GetFloat/GetString/HasTrait 前置 0）。**XML consumer は 3 件**（`menus/book_menu.xml:60/65` `<copy>`、`:241` `<lt>`。v790） | `[確定(命令)]` |
| 3 何が数えるか | **行数・`0xFD6`・`0xFCA`/`0xFCB`・子要素数のいずれでもない**。`0x578C10`→`0x578960` が `P+0x2C := P+0x0C` と転記するのみ。`P+0x0C` = 正規化ブロック(`0x592553..0x592613`)の 2 番目の出力 | `[部分確定]` |
| 4 値の由来 | `0x5927CF` で `0` 初期化 → `0x578C10`(=`0x578960`) が `P+0x2C` を `P+0x0C` で上書き → `0x5928E5 fild` → SetFloat。`P+0x2C`=`P+0x0C`=green 系正規化値 | `[部分確定]`（転記は `[確定(命令)]`、値の意味は未確定） |
| 5 実行条件 | `0x592784` 側（`ishtml!=0 \|\| fontflag!=0`）のみ。`0x5926BC` 側は `0x59277F jmp 0x592933` で飛ばす | `[確定(命令)]` |
| 6 `0xFD7` 整合 | pagenum=render の**入力**（`0x592482` GetFloat）、pagecount=render の**出力**。writer/reader は対称 | `[確定(命令)]` |

### port 要件（3 行）

- `0xFEF` は **C++ 即値では producer のみ・consumer 0**。**XML は `pagecount` を 3 site で消費する**（`book_menu.xml:60/65/241`、v790）。port で pagecount を「総ページ数」として扱うなら、engine は本ビルドでその値を与えていない（本経路は色正規化値を書くだけ）。**→ XML consumer は在るので、port は `pagecount` の読み手（`<copy>`/`<lt>` の trait 解決）を実装する必要がある**（値が「総ページ数」でない producer 側の問題は別・v758 §6）。
- 書込は `ishtml`/`fontflag` 条件側にのみ走る（`0x5926BC` 側では pagecount は不変）。
- 値は必ず `0` か `P+0x0C`（`0x578960` が early-return する入力では `0` のまま。`0x578960` は arg1 の `[arg1]==0` と `0x577C10` 戻り≠0 で早期 return）。

---

## 陰性対照

- **「外部 producer が居る」という事前期待は成立しない**。`push 0xfef` は全 2 件で、値書込は render 自身の `0x5928FE` 1 件。writer は **render 内の自己設定**（同一関数内で `0x5927CF` 初期化 → `0x5928E5` 読出）。外部（他関数）producer は 0 件。
- **「reader が writer と同一関数内に居る（自己 read-back）」も成立しない**。render は `0x5928FE` の後 `0xFEF` を再読しない（`GetFloat(0xFEF)` は全体 0 件）。
- **「行数/wraplines を数える」期待も否定**: 正規化ブロックは `0xFCC/FCD/FCE/FA7`（色/alpha）のみを入力に取り、`0xFD6`(wraplines) は `P+0x20` へ、`0xFD5`(wraplimit) は `P+0x28` へ入るが `P+0x2C`(pagecount) には入らない。

---

## 未確認

- `P+0x0C`（=out1）の**数値的意味**。正規化ブロック `0x592553..0x592613` の 4 出力 out0..out3 は red/green/blue/alpha の fdiv 連鎖だが、out1 が green 正規化値である確証（fdiv の被除/除数対応）までは本便で詰められていない。
- `0x58A0A0` 登録ヘルパの `0x589EB0` 以降（name 先頭 `'&'` 分岐の意味）。
- `P+0x04`（`0x5894D0()` 戻り、リスト先頭として `0x578960` が辿る）、`P+0x1C`/`+0x20`/`+0x30`（子集約）の正式名。
- id を計算で作って `0xFEF` を read/write する経路の有無（即値 census では否定できない）。
- `0x578C10` の他の caller（本レンダ経路以外で `P+0x2C` が page count として使われる可能性）。

---

## 追記（2026-12-09）— 「reader 0」の適用範囲（監査・v789）

- 本項の「reader 0」は **`push 0xFEF` 即値を前置する `GetFloat`/`GetString`/`HasTrait` の census に限る**（§7）。id を実行時に計算する経路は本 census では否定できない（§7 注意・§未確認に既記）。
- **データ側は `pagecount` を消費している**: `menus/book_menu.xml:60`・`:65`（`<copy src="book_page_1_text" trait="pagecount"/>`）と `:241`（`<lt src="book_page_1_text" trait="pagecount"/>`）。`master_menu_file.txt:2321/2326/2502` も同一。
- → したがって **「consumer 0」は「即値 id で読む site が 0」の意味に限定**する。trait 名→id 解決（`0x589FC6`/`0x58A0A0`）を経由する**データ駆動 read の有無は未確認**（`book_menu.xml` が消費する以上、reader が存在する蓋然性が高い）。`[部分確定]`
- **確定（2026-12-09 v790）**: データ駆動 read は**存在する**。経路 = 登録（`0x58ABC6`）→ compile で `trait="pagecount"` を id `0xFEF` に解決しノード `+0x18` へ → eval `0x58BEE0`→`0x58B220(this,id)` が id 一致 slot を解決 → `copy`(`0x58C381`)/`lt`(`0x58C595`)。主文の「reader 0」は **即値 census 限定**。`[確定(命令)]`（`tmp/re/v790_trait_consumer_paths.md` §4）
- 値の意味（`P+0x0C`=out1 が色正規化値か）も §未確認のまま。

---

## 来歴

- 本便: `push 0xfef` census（objdump 全域 2 件）、`0x5928FE`/`0x5928E5`/`0x5927CF` 実読、`esp` 相対算術（直線区間）、`0x578c10`/`0x578960` 本体（zword）、`0x58A0A0` 本体、`push 0xfd7` census（2 件）。
- 前提: v740（分岐条件 `0x5926A4..0x5926B6` / `0x58CEB0`=SetFloat / tail `0xFCB`/`0xFCA`）、v741（`0xFD8`=ishtml / `0x578C10` 常に AL=1）、v721（render `0x592390` の trait 列）、v185（name ptr `0xA6A43C`=`pagecount`）、`trait_reg.txt` / `trait_names.tsv`。
- **結論: `0xFEF`(pagecount) の producer は `TileText::render` `0x5928FE` の 1 件のみ（値 = 構造体 `P` の +0x2C、`0x578960` が `P+0x0C` を転記）、consumer は 0 件。行数/wraplines/子要素数の計数は無い。** `tmp/re/v756_pagenum.md` は存在せず引用不可。
