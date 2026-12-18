id: v914
title: v914 — scroll の残り trait（Lane G）
claim: 正典: tools/BSAFileExtractor/extracted/menus/book_menu.xml（475 行、md5 df24acaa2a0724482e538e574b7b3833）、tools/BSAFileExtractor/extracted/menus/prefabs/vertical_scr
status: confirmed
kind: 確定
targets: 0x592390, 0xFCA, 0x7fffffff, 0xFD5, 0x588bd0, 0x58ceb0, 0xfcb, 0x58A89C, 0x58ca00, 0x592933, 0x59293d, 0xFD4
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x592390, status: hypothesis, text: "3. text の `height` の供給元（`0x592390` の ishtml 分岐 B）が実行時に返す値を静的に追う。"}
  - {target: 0x592390, status: hypothesis, text: "height      （無し）    <height> タグは 412-431 に存在しない（C++ 0x592390 が 0xFCA を書く）"}
  - {target: 0x58A89C, status: hypothesis, text: "- `BookMenu.user4`（page width）は `book_menu.xml:15-19`: `<copy> 260 </copy>`（:16）＋ `<onlyifnot src=\"me()\" trait=\"user0\"/>`（:17）＋ `<add> 510 </add>`（:18）。`onlyifnot` は NOT ノード（既存裁定: `tmp/re/v900_longrun_book_pilot.md:155-158`、token 登録 `0x58A89C`）。BookMenu.user0 は Scroll=1.0 / book=2.0 で両方非0（真）なので `onlyifnot` は偽 → `260` は不採用、結果 **510**（`:18` の add 510）。`[部分確定]`（XML＋既存裁定）"}
  - {target: 0x592390, status: hypothesis, text: "- C++ 側 `0x592390` は `wrapwidth`（0xFD4）を読むだけ: `0x5923e6 push 0xfd4` → `0x5923f1 call 0x588bd0`（GetFloat）→ `0x5923f6 call 0x9828c0`（f2i）→ `0x592402 mov [esp+0x20],eax`（E−0x9C に格納。v739 表 #8/#19/#37）。その値は `0x592933 fild [esp+0x1c]`（D=−184、E−0x9C）→ `0x59293d push 0xfcb` → `0x592942 call 0x58ceb0`（SetFloat 0xFCB）で書き戻されるのみで、`0x592390` 内に wrapwidth からの `-20` 減算命令は無い。`[確定(命令)]`（`objdump_text.txt:583041,583044,583430,583434`）"}
  - {target: 0x592390, status: hypothesis, text: "### 3. text の height 供給元（`0x592390` の ishtml 分岐 B）"}
  - {target: 0x592390, status: hypothesis, text: "対象: `book_scroll_text` は `ishtml=&true;`（`book_menu.xml:413`、`&true;=2.0`）、`<wraplimit>` タグ無し。`0x592390` = TileText render（writer）。`[確定(命令)]`＋`[部分確定]`"}
  - {target: 0x59249e, status: hypothesis, text: "- `0x59249e call 0x588bd0`（trait `0xFD8` = ishtml。直前 `0x592493 push 0xfd8`）→ `0x5924a3 fcomp DWORD PTR [0xa2faa8]`（既存裁定で `[0xA2FAA8]=float 0.0`、`v741`/v798）。"}
  - {target: 0x5924ab, status: hypothesis, text: "- `0x5924ab mov BYTE PTR [esp+0x17],0x1`、等しい場合のみ `0x5924b7 mov BYTE PTR [esp+0x17],bl`（bl=0）。ishtml=2.0>0 なのでフラグ=1。`[確定(命令)]`（`objdump_text.txt:583089-583096`）"}
  - {target: 0x5926a4, status: hypothesis, text: "- `0x5926a4 cmp BYTE PTR [esp+0x17],bl` → `0x5926a8 jne 0x592784` → **分岐 B へ**（`0x576670` レイアウト呼び出しを飛ばす）。`[確定(命令)]`（`objdump_text.txt:583255-583256`）"}
  - {target: 0xFD5, status: hypothesis, text: "2. `wraplimit`（0xFD5）が未登録 → 0:"}
  - {target: 0x5923fb, status: hypothesis, text: "- `0x5923fb push 0xfd5` → `0x592406 call 0x588bd0` → `0x59240b call 0x9828c0`（f2i）→ `0x592417 mov [esp+0x30],eax`（D=−188 → 絶対 E−0x8C）。`[確定(命令)]`（`objdump_text.txt:583046-583053`）"}
  - {target: 0x588bd0, status: hypothesis, text: "- GetFloat `0x588bd0` は trait 木に無い id で `0x588bf6 fldz`（0.0f）→ `ret 4`（`0x588bf9`）。よって GetFloat(0xFD5)=0.0、f2i=0 が E−0x8C に入る。`[確定(命令)]`（v757 §2、`0x588bd0..0x588c00`）"}
  - {target: 0x592822, status: hypothesis, text: "- `0x592822 mov ecx,[esp+0x2c]`（D=−184 → E−0x8C = wraplimit 由来の 0）→ `0x592826 cmp ecx,ebx`（ebx=0）→ 0 なので `0x59283d mov DWORD PTR [esp+0x8c],0x7fffffff`（D=−184 → E−0x2C に INT_MAX）。`[確定(命令)]`（`objdump_text.txt:583362-583369`）"}
  - {target: 0x5928f3, status: hypothesis, text: "- `0x5928f3 mov eax,[esp+0x8c]`（D=−184 → E−0x2C = 0x7fffffff）→ `0x592909 mov [esp+0x34],eax`（D=−192 → E−0x8C に 0x7fffffff を再格納）。`[確定(命令)]`（`objdump_text.txt:583415,583421`）"}
  - {target: 0x592947, status: hypothesis, text: "- `0x592947 fild DWORD PTR [esp+0x2c]`（D=−184 → E−0x8C）→ `0x592951 push 0xfca` → `0x592956 call 0x58ceb0`（SetFloat(0xFCA=height)）。`[確定(命令)]`（`objdump_text.txt:583436-583441`）"}
  - {target: 0x7fffffff, status: hypothesis, text: "- height に渡る int は **0x7fffffff（2147483647）**。`fild` で拡張精度へ載り、`0x58ceb0`→`0x58ca00`（SetFloat、v741: 変更検出のみで clamp なし）で float32 に格納される。float32 へ丸めると `2147483647 → 2147483648.0f`（`0x4F000000`、python3 `struct` 実測 `float32(2147483647)= 2147483648.0`）。`[確定(命令)]`（式・経路）＋`[部分確定]`（float32 丸め値）"}
  - {target: 0x592933, status: hypothesis, text: "- 同経路で width は `0x592933 fild [esp+0x1c]`（E−0x9C = wrapwidth int = 490）→ `0x59293d push 0xfcb` → `0x592942 call 0x58ceb0` で SetFloat(0xFCB=width=490)。`[確定(命令)]`"}
  - {target: 0x5928a9, status: hypothesis, text: "- 分岐 B の早期 return チェック `0x5928a9 cmp al,bl; jne 0x5928e5` は `0x578c10` が常に AL=1 を返すため早期 return は通らない（v741、TODO_re49 row v741）。`[部分確定]`"}
  - {target: 0xFCA, status: hypothesis, text: "- BookMenu の C++ 側は `0xFCA`/roller を参照しない（v911 §3: BookMenu コード `0x595BE0..0x5964xx` に `push 0xfca` 0 件、roller への参照 0）。148 の供給元は `book_menu.xml:313` のみ。`[確定(命令)]`（v911 の negative）＋`[部分確定]`"}
  - {target: 0xFD5, status: hypothesis, text: "wraplimit     680（:105）                            タグ無し → GetFloat(0xFD5)=0            scroll は 0"}
  - {target: 0x592390, status: hypothesis, text: "height タグ   無し（:98-111 に <height> 無し）        無し（:412-431 にも <height> 無し）      両者とも C++ 0x592390 が 0xFCA を書く"}
  - {target: 0x7fffffff, status: hypothesis, text: "height 実行値 680（f2i(680)=680 >0 のため 680.0f）   2147483648.0f（wraplimit=0 → 0x7fffffff → f32）  分岐 B の分岐は同じ、入力 0xFD5 の有無で分かれる"}
  - {target: 0x592390, status: hypothesis, text: "- 同一関数 `0x592390` の同一分岐 B（ishtml=true）を通りつつ、`wraplimit=680` なら height=680、未登録（0）なら INT_MAX 正規化で 2147483648.0f になる。`[確定(命令)]`（分岐・正規化）＋`[部分確定]`（XML 値）"}
  - {target: 0x592390, status: hypothesis, text: "wrapwidth の -20 が C++ 側だったら停止           非該当  -20 は book_menu.xml:420-423（:422 <sub>20</sub>）。C++ 0x592390 は 0xFD4 を読んで 0xFCB へ書くだけ（0x5923e6/0x5923f1/0x592933/0x59293d）"}
  - {target: 0x58ceb0, status: hypothesis, text: "- `0x58ceb0`→`0x58ca00` の float 格納形式そのものは v741 の既存裁定に依拠（本レーンで 0x58ca00 の格納命令列を再走していない）。`[部分確定]`（丸め値の前提）"}
  - {target: 0x58A89C, status: hypothesis, text: "- `BookMenu.user4` の `onlyifnot` 評価は v900 の既存裁定（`0x58A89C`）に依拠。本レーンで `0x58A89C` の命令列を再読していない。`[部分確定]`"}
  - {target: 0x592390, status: hypothesis, text: "- 実行時（ゲーム内）で `0x592390` が scroll text に対して分岐 B に入る瞬間のトレースは無し（静的読のみ）。`[未確認]`"}
  - {target: 0x58ca00, status: hypothesis, text: "- `0x58ca00` の格納幅（f32 確定）と `0x58A89C` の NOT ノードを本レーンで再確認するなら短い命令読みで閉じる。"}
  - {target: 0x592390, status: hypothesis, text: "- 他は完了。台帳追記用: `v914 | scroll residual traits | bar min=user1:351=0 / max=user2:352-356=text.height-parent.h+30 / step=user3:357-359=35 / jump=user4:360-363=parent.h-35=588 | wrapwidth 490=user4(510, :15-19)-20 は XML :420-423（:422 sub20）で C++ 減算なし | scroll text height=0x592390 ishtml 分岐B: 0xFD5無し→GetFloat=0→0x592822/0x59283d で 0x7fffffff→0x592909→0x592947 fild→0x592951 push 0xfca/0x592956 SetFloat=2147483648.0f | book text は同一分岐で wraplimit680→height680 | roller.height148=:313 リテラル、bar.height543=window.h623-80、roller は bar の親の兄弟`"}
値表: claims.tsv#46711-46739, targets.tsv

# v914 — scroll の残り trait（Lane G）

計測日: 2026-12-15。Lane G（read-only。`app/`・`renderer.cpp`・`ui_book_reader.cpp`・`text_renderer.*`・端末・commit 非接触）。

- 正典: `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（475 行、md5 `df24acaa2a0724482e538e574b7b3833`）、`tools/BSAFileExtractor/extracted/menus/prefabs/vertical_scroll.xml`（160 行、md5 `ebd9690769a84663261e369c1cff3d05`）。`[部分確定]`（実読＋md5）
- exe: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、逆アセンブル `/mnt/d/re/objdump_text.txt`。`[確定(命令)]`

## 質問

1. `book_scroll_bar` の `<min>/<max>/<step>/<jump>` 相当（`user1..user4`）を行番号付きで引く。trait 参照なら参照先と行を書く。
2. `book_scroll_text` の `x` / `y` / `wrapwidth` / `height` の各行を引き、`490 = user4 - 20` が XML の式か C++ の減算かを特定する。
3. text の `height` の供給元（`0x592390` の ishtml 分岐 B）が実行時に返す値を静的に追う。
4. roller の `height 148` がリテラルであることを行番号で示す。
5. 陰性対照: book 側 text（`y16` / `wrapwidth 510` / `wraplimit 680`）との差分表、および `roller.height 148` と `bar.height 543` の親子/兄弟関係。

## 事実

### 1. bar の範囲・step・jump（`book_menu.xml:337-373` ＋ prefab）

`book_scroll_bar` 自体に `<min>/<max>/<step>/<jump>` という名前のタグは無く、prefab `vertical_scroll.xml:14-19` のコメントが `user1=最小 / user2=最大 / user3=step / user4=jump` と対応を定義している。`[部分確定]`（XML 実読）

```text
項目  trait   book_menu.xml 行  式 / 値                                             参照先
----  -----   ---------------  ---------------------------------------------------  ------------------------------------------
min   user1   351              0（リテラル）                                        prefab 既定 1 を上書き（vertical_scroll.xml:14）
max   user2   352-356          book_scroll_text.height - parent().height + 30      height=:353 book_scroll_text.height
                                （352 開始、353 copy height、354 sub parent().height、  parent()=:354  book_scroll_window.height(=623)
                                 355 add 30、356 閉じ）                               window.height は book_menu.xml:328-331
step  user3   357-359          35（リテラル。357 開始、358 が 35、359 閉じ）        prefab 既定 1 を上書き（vertical_scroll.xml:18）
jump  user4   360-363          parent().height - 35                                parent()=:361 book_scroll_window.height(=623)
                                （361 copy parent().height、362 sub 35）             結果 623-35=588
```

- prefab 既定値（book_menu 側で上書きされるもの）: `user1=1`（`vertical_scroll.xml:14`）、`user2=100`（`:15-17`）、`user3=1`（`:18`）、`user4=10`（`:19`）。`[部分確定]`（XML）
- 実評価の clamp / 加算は prefab の式側: `_scrollable_range = max(0, user2 - user1)`（`vertical_scroll.xml:40-44`）、`_value_scrolled_to` の step 加算 `parent().user3`（`:131`）、jump 加算 `parent().user4`（`:136`）、上限制限 `<min>` に `parent().user2 - parent().user1`（`:145-148`）、下限制限 `<max> 0`（`:149`）。`[部分確定]`（XML）
- 数値検算（python3 実行）: `'window_h': 623, 'bar_h': 543, 'jump': 588`（`window_h = (740-1)-116`、`bar_h = ((740-1)-116)-80`、`jump = ((740-1)-116)-35`）。`[部分確定]`

### 2. scroll text の x / y / wrapwidth / height

対象 `book_scroll_text`（`book_menu.xml:412-431`）。`[部分確定]`（XML 実読）

```text
タグ        行         内容
----------  ---------  ----------------------------------------------------------
x           :415       <x> 10 </x>（リテラル）
y           :416-419   <copy> 0 </copy>（:417）+ <sub src="book_scroll_bar" trait="user7"/>（:418） = -bar.user7
wrapwidth   :420-423   <copy src="BookMenu" trait="user4"/>（:421）+ <sub> 20 </sub>（:422）
height      （無し）    <height> タグは 412-431 に存在しない（C++ 0x592390 が 0xFCA を書く）
```

- `BookMenu.user4`（page width）は `book_menu.xml:15-19`: `<copy> 260 </copy>`（:16）＋ `<onlyifnot src="me()" trait="user0"/>`（:17）＋ `<add> 510 </add>`（:18）。`onlyifnot` は NOT ノード（既存裁定: `tmp/re/v900_longrun_book_pilot.md:155-158`、token 登録 `0x58A89C`）。BookMenu.user0 は Scroll=1.0 / book=2.0 で両方非0（真）なので `onlyifnot` は偽 → `260` は不採用、結果 **510**（`:18` の add 510）。`[部分確定]`（XML＋既存裁定）
- したがって **490 = 510 - 20 は XML の式 `book_menu.xml:420-423`（特に `:422` の `<sub> 20 </sub>`）で実現**される。`[部分確定]`
- C++ 側 `0x592390` は `wrapwidth`（0xFD4）を読むだけ: `0x5923e6 push 0xfd4` → `0x5923f1 call 0x588bd0`（GetFloat）→ `0x5923f6 call 0x9828c0`（f2i）→ `0x592402 mov [esp+0x20],eax`（E−0x9C に格納。v739 表 #8/#19/#37）。その値は `0x592933 fild [esp+0x1c]`（D=−184、E−0x9C）→ `0x59293d push 0xfcb` → `0x592942 call 0x58ceb0`（SetFloat 0xFCB）で書き戻されるのみで、`0x592390` 内に wrapwidth からの `-20` 減算命令は無い。`[確定(命令)]`（`objdump_text.txt:583041,583044,583430,583434`）
- よって停止条件「wrapwidth の -20 が C++ 側」は**不成立**（XML 側）。`[部分確定]`

### 3. text の height 供給元（`0x592390` の ishtml 分岐 B）

対象: `book_scroll_text` は `ishtml=&true;`（`book_menu.xml:413`、`&true;=2.0`）、`<wraplimit>` タグ無し。`0x592390` = TileText render（writer）。`[確定(命令)]`＋`[部分確定]`

1. `ishtml` 読みと分岐フラグ:
   - `0x59249e call 0x588bd0`（trait `0xFD8` = ishtml。直前 `0x592493 push 0xfd8`）→ `0x5924a3 fcomp DWORD PTR [0xa2faa8]`（既存裁定で `[0xA2FAA8]=float 0.0`、`v741`/v798）。
   - `0x5924ab mov BYTE PTR [esp+0x17],0x1`、等しい場合のみ `0x5924b7 mov BYTE PTR [esp+0x17],bl`（bl=0）。ishtml=2.0>0 なのでフラグ=1。`[確定(命令)]`（`objdump_text.txt:583089-583096`）
   - `0x5926a4 cmp BYTE PTR [esp+0x17],bl` → `0x5926a8 jne 0x592784` → **分岐 B へ**（`0x576670` レイアウト呼び出しを飛ばす）。`[確定(命令)]`（`objdump_text.txt:583255-583256`）
2. `wraplimit`（0xFD5）が未登録 → 0:
   - `0x5923fb push 0xfd5` → `0x592406 call 0x588bd0` → `0x59240b call 0x9828c0`（f2i）→ `0x592417 mov [esp+0x30],eax`（D=−188 → 絶対 E−0x8C）。`[確定(命令)]`（`objdump_text.txt:583046-583053`）
   - GetFloat `0x588bd0` は trait 木に無い id で `0x588bf6 fldz`（0.0f）→ `ret 4`（`0x588bf9`）。よって GetFloat(0xFD5)=0.0、f2i=0 が E−0x8C に入る。`[確定(命令)]`（v757 §2、`0x588bd0..0x588c00`）
3. 分岐 B の正規化と height 書き込み:
   - `0x592822 mov ecx,[esp+0x2c]`（D=−184 → E−0x8C = wraplimit 由来の 0）→ `0x592826 cmp ecx,ebx`（ebx=0）→ 0 なので `0x59283d mov DWORD PTR [esp+0x8c],0x7fffffff`（D=−184 → E−0x2C に INT_MAX）。`[確定(命令)]`（`objdump_text.txt:583362-583369`）
   - `0x5928f3 mov eax,[esp+0x8c]`（D=−184 → E−0x2C = 0x7fffffff）→ `0x592909 mov [esp+0x34],eax`（D=−192 → E−0x8C に 0x7fffffff を再格納）。`[確定(命令)]`（`objdump_text.txt:583415,583421`）
   - `0x592947 fild DWORD PTR [esp+0x2c]`（D=−184 → E−0x8C）→ `0x592951 push 0xfca` → `0x592956 call 0x58ceb0`（SetFloat(0xFCA=height)）。`[確定(命令)]`（`objdump_text.txt:583436-583441`）
4. 実行時の返り値:
   - height に渡る int は **0x7fffffff（2147483647）**。`fild` で拡張精度へ載り、`0x58ceb0`→`0x58ca00`（SetFloat、v741: 変更検出のみで clamp なし）で float32 に格納される。float32 へ丸めると `2147483647 → 2147483648.0f`（`0x4F000000`、python3 `struct` 実測 `float32(2147483647)= 2147483648.0`）。`[確定(命令)]`（式・経路）＋`[部分確定]`（float32 丸め値）
   - 同経路で width は `0x592933 fild [esp+0x1c]`（E−0x9C = wrapwidth int = 490）→ `0x59293d push 0xfcb` → `0x592942 call 0x58ceb0` で SetFloat(0xFCB=width=490)。`[確定(命令)]`
   - この height を読む消費者は `book_scroll_bar.user2`（`book_menu.xml:353` `copy src="book_scroll_text" trait="height"`）。`[部分確定]`
- 分岐 B の早期 return チェック `0x5928a9 cmp al,bl; jne 0x5928e5` は `0x578c10` が常に AL=1 を返すため早期 return は通らない（v741、TODO_re49 row v741）。`[部分確定]`

### 4. roller の height 148 はリテラル

- `book_scroll_roller`（`book_menu.xml:310-319`）の `<height> 148 </height>` は **`:313` のリテラル**（計算式・trait 参照なし）。同じく `<width> 1171 </width>`（`:312`）、`<x> -111 </x>`（`:314`）、`<y>` は `copy parent().height - 1`（`:315-318`）。`[部分確定]`（XML）
- BookMenu の C++ 側は `0xFCA`/roller を参照しない（v911 §3: BookMenu コード `0x595BE0..0x5964xx` に `push 0xfca` 0 件、roller への参照 0）。148 の供給元は `book_menu.xml:313` のみ。`[確定(命令)]`（v911 の negative）＋`[部分確定]`

## 陰性対照

### 5-a. book 側 text との差分表

book 側は `book_page_1_text`（`book_menu.xml:98-111`）。`book_page_2_text`（`:129-143`）も同一値（y16 / wrapwidth user4 / wraplimit 680）。`[部分確定]`（XML）

```text
項目          book_page_1_text（:98-111）            book_scroll_text（:412-431）           差分
------------  --------------------------------------  ---------------------------------------  ------------------------------------------
ishtml        &true;（:99）                          &true;（:413）                          同一
x             0（:101）                              10（:415）                              +10
y             16（:102、リテラル）                    0 - book_scroll_bar.user7（:416-419）    scroll は bar 現在値で可動
wrapwidth     BookMenu.user4 = 510（:104 → :15-19）   BookMenu.user4 - 20 = 490（:420-423）    -20（XML :422 の sub 20）
wraplimit     680（:105）                            タグ無し → GetFloat(0xFD5)=0            scroll は 0
height タグ   無し（:98-111 に <height> 無し）        無し（:412-431 にも <height> 無し）      両者とも C++ 0x592390 が 0xFCA を書く
height 実行値 680（f2i(680)=680 >0 のため 680.0f）   2147483648.0f（wraplimit=0 → 0x7fffffff → f32）  分岐 B の分岐は同じ、入力 0xFD5 の有無で分かれる
clips         タグ無し（:98-111）                     &true;（:430）                          scroll のみ clips=true
string        BookMenu.user2（:106）                  BookMenu.user2（:424）                  同一
font          BookMenu.user5（:107）                  BookMenu.user5（:425）                  同一
pagenum       book_background._pagenum（:108-110）    無し
```

- 同一関数 `0x592390` の同一分岐 B（ishtml=true）を通りつつ、`wraplimit=680` なら height=680、未登録（0）なら INT_MAX 正規化で 2147483648.0f になる。`[確定(命令)]`（分岐・正規化）＋`[部分確定]`（XML 値）

### 5-b. roller.height 148 と bar.height 543 の関係

- 要素ツリー: `book_background_scroll`（`:285-475`）の子は `book_scroll_roller`（`:310-319`）と `book_scroll_window`（`:322-433`）。`book_scroll_bar`（`:337-373`）は `book_scroll_window` の子。→ **roller と bar は親子ではなく、roller は bar の親（window）の兄弟（bar は roller の甥）**。`[部分確定]`（XML の開閉タグ）
- bar.height = `book_scroll_window.height - 80`（`:346-349`）＝ 623 - 80 = **543**（python3 実測 `bar_h=543`）。`[部分確定]`
- window.height = `book_scroll_roller.y - 116`（`:328-331`）。roller.y = `parent().height - 1`（`:315-318`、parent=`book_background_scroll`、height=740 `:291`）= 739 → window.height = 623。`[部分確定]`
- したがって **bar.height 543 は roller.height 148 ではなく roller.y 739 を経由して決まる**。roller.height=148 の直接の効き先は `book_background_scroll.y` の式 `(screen().height - me().height - book_scroll_roller.height)/2 - 25`（`:297-303`、`:300` が roller.height 参照）。`[部分確定]`（XML）＋`[確定(命令)]`（roller を C++ が参照しない点は v911）
- 参考: bar.height 543 と marker.height 42（`vertical_scroll.xml:115`）の差 501 が drag 換算に使われる（v911 §2-3）。`[部分確定]`

## 停止条件判定

```text
条件                                              判定    根拠
------------------------------------------------  ------  ------------------------------------------------------------------
wrapwidth の -20 が C++ 側だったら停止           非該当  -20 は book_menu.xml:420-423（:422 <sub>20</sub>）。C++ 0x592390 は 0xFD4 を読んで 0xFCB へ書くだけ（0x5923e6/0x5923f1/0x592933/0x59293d）
max が text.height 以外を参照していたら停止      非該当  bar.user2 は book_menu.xml:353 <copy src="book_scroll_text" trait="height"/> を参照（:354 で parent().height を減算、:355 +30）
```

→ 停止条件に当たらないため、全項目を完遂。`[部分確定]`

## 未確認

- `0x58ceb0`→`0x58ca00` の float 格納形式そのものは v741 の既存裁定に依拠（本レーンで 0x58ca00 の格納命令列を再走していない）。`[部分確定]`（丸め値の前提）
- `book_scroll_bar.user2`（max）の float32 演算順序・最終丸め値。式の参照先は text.height で確定だが、2147483648.0f - 623 + 30 の丸め後数値は本レーンで実測していない。`[未確認]`
- `BookMenu.user4` の `onlyifnot` 評価は v900 の既存裁定（`0x58A89C`）に依拠。本レーンで `0x58A89C` の命令列を再読していない。`[部分確定]`
- 実行時（ゲーム内）で `0x592390` が scroll text に対して分岐 B に入る瞬間のトレースは無し（静的読のみ）。`[未確認]`

## 次

- 上記の未確認のうち、float32 丸め後の max 実値が必要なら evaluator の f32 演算順を確認して検算する。
- `0x58ca00` の格納幅（f32 確定）と `0x58A89C` の NOT ノードを本レーンで再確認するなら短い命令読みで閉じる。
- 他は完了。台帳追記用: `v914 | scroll residual traits | bar min=user1:351=0 / max=user2:352-356=text.height-parent.h+30 / step=user3:357-359=35 / jump=user4:360-363=parent.h-35=588 | wrapwidth 490=user4(510, :15-19)-20 は XML :420-423（:422 sub20）で C++ 減算なし | scroll text height=0x592390 ishtml 分岐B: 0xFD5無し→GetFloat=0→0x592822/0x59283d で 0x7fffffff→0x592909→0x592947 fild→0x592951 push 0xfca/0x592956 SetFloat=2147483648.0f | book text は同一分岐で wraplimit680→height680 | roller.height148=:313 リテラル、bar.height543=window.h623-80、roller は bar の親の兄弟`
