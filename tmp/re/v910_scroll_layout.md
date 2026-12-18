id: v910
title: v910 — scroll レイアウト（BOOK DATA flags 0x01）の仕様（XML＋命令）
claim: XML 正典: tools/BSAFileExtractor/extracted/menus/book_menu.xml（13900 B、CRLF 475 行、md5 df24acaa2a0724482e538e574b7b3833）。include 先は menus/prefabs/vertical_scroll.x
status: confirmed
kind: 確定
targets: 0xFB7, 0x58CEB0, 0xFCA, 0x595da0, 0xFB0, 0xFB5, 0xFAE, 0xFB4, 0x592947, 0x596020, 0xFB6, 0x58bee0
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 0x01, status: hypothesis, text: "# v910 — scroll レイアウト（BOOK DATA flags 0x01）の仕様（XML＋命令）"}
  - {target: 0x596067, status: hypothesis, text: "3. scroll の text 要素の wrapwidth / wraplimit / height の供給元（`user0..user7` のどれが入るか、`0x596067` 等の代入元）を書く。"}
  - {target: 0xFA1, status: hypothesis, text: "- trait id（既存 canon と objdump の `push` 即値で一致）: `visible=0xFA1` / `clipwindow=0xFA4` / `locus=0xFA6` / `alpha=0xFA7` / `id=0xFA8` / `depth=0xFAB` / `y=0xFAC` / `x=0xFAD` / `user0=0xFAE` / `user1=0xFAF` / `user2=0xFB0` / `user3=0xFB1` / `user4=0xFB2` / `user5=0xFB3` / `user6=0xFB4` / `user7=0xFB5` / `user8=0xFB6` / `user9=0xFB7` / `clips=0xFC8` / `target=0xFC9` / `height=0xFCA` / `width=0xFCB` / `red=0xFCC` / `green=0xFCD` / `blue=0xFCE` / `justify=0xFD1` / `font=0xFD3` / `wrapwidth=0xFD4` / `wraplimit=0xFD5` / `wraplines=0xFD6` / `pagenum=0xFD7` / `ishtml=0xFD8` / `string=0xFDE` / `clicked=0xFE1` / `clicksound=0xFE5` / `filename=0xFE6` / `xdefault=0xFF0`。`[確定(命令)]`（`0x588BD0`=GetFloat、`0x58CEB0`=SetFloat、`0x58CED0`=SetString が使う）"}
  - {target: 0x596020, status: hypothesis, text: "- 真理値トークン: `&true;=2.0`、`&false;=1.0`、`&generic;=-1`（`docs/RE_EXE_REPORT.md:115`、`tmp/re/v638_*`）。したがって BookMenu.user0 の Scroll=1.0 は `&false;`、book=2.0 は `&true;`。`[部分確定]`（既存 canon と `0x596020` の定数 `0xa379b4=2.0` は一致）"}
  - {target: 0x58b9a6, status: hypothesis, text: "- `book_scroll_pane.height` の `child(book_page_1_text)` は pane の子孫（子は `book_scroll_text` のみ）に一致しない。`child(NAME)` の実装は self の子孫を深さ優先探索（`0x58b9a6→0x58b9de call 0x589930`、`tmp/re/v796_selectors.md`）。→ 結果 NULL 時の trait 読みが 0 になるかは未確認（§未確認）。`[部分確定]`（命令＋XML）"}
  - {target: 0x58ba4e, status: hypothesis, text: "- `book_scroll_pane.y` の `src=\"vertical_scroll\"` は裸名でメニュー木全体の名前検索（`0x58ba4e call 0x589b10`、v796）。include は `vertical_scroll` という名前の要素を作らず、`book_scroll_bar` にタグを注入する構造（prefab に root タグ無し、marker の `parent()` は `book_scroll_bar` のはず）なので、`vertical_scroll` は解決先不明。`[部分確定]`（XML＋selector 命令、実 eval 未確認）"}
  - {target: 0xA6B334, status: hypothesis, text: "- `BookMenu` vtable = `0xA6B334`（ctor `0x595be0` が `[esi]=0xa6b334`、`0x595bf0`）。スロット: slot1 `+0x04=0x595c00`（SetElement）、slot2 `+0x08=0x595c70`、slot3 `+0x0C=0x595fc0`（click）、slot8 `+0x20=0x595cd0`、slot10 `+0x28=0x595da0`（毎フレーム更新）、slot12 `+0x30=0x595fa0`、slot13 `+0x34=0x595c30`（`mov eax,0x402; ret`）。`[確定(命令)]`"}
  - {target: 0x595c00, status: hypothesis, text: "- `0x595c00`（SetElement）: `arg1==0xB` → `[this+0x28]=arg2`、`arg1==0xC` → `[this+0x2c]=arg2`。`ret 8`。`[確定(命令)]`"}
  - {target: 0xFA8, status: hypothesis, text: "- この id は XML `<id>`（trait `0xFA8`）で、`0x58B4E1 cmp esi,0xfa8` → `0x5898f0` で Menu を取り `[vtable+4]` を呼ぶ（`0x58B4F6..0x58B508`）。`[確定(命令)]`"}
  - {target: 0x28, status: hypothesis, text: "- book_menu で `<id> 11 </id>` は `book_scroll_bar`（`:339`）、`<id>` が 12 になるのは prefab marker（`vertical_scroll.xml:109` `<id> <copy src=\"parent()\" trait=\"user6\"/> </id>`、bar の `user6=12` は `book_menu.xml:365`）だけ。→ `[this+0x28]`=bar、`[this+0x2c]`=marker。`[部分確定]`（XML＋命令）"}
  - {target: 0x5962c0, status: hypothesis, text: "- `0x5962c0`（BookMenu を開く関数。`0x587798` から `call 0x5962c0`、`0x57B7D9` から `jmp 0x5962c0`）は `0x590420` で `Data\\Menus\\book_menu.xml` を読み、`0x596369 cmp DWORD [ebx+0x28],0` / `0x59636f cmp DWORD [ebx+0x2c],0` が **どちらか 0 なら `0x596375` で `0xA6B3B0`「Book Menu Creation Failed...」を出して失敗**。bar と marker は BookMenu 成立の必須要素。`[確定(命令)]`"}
  - {target: 0x5962c0, status: hypothesis, text: "- 同じ `0x5962c0` の `0x5963d7 call 0x596020`（`0x596020`=Book レコードをメニューへ流し込む関数。`ebp=BOOK form`）。`[確定(命令)]`"}
  - {target: 0x596020, status: hypothesis, text: "#### 2-b. `0x596020` の user0..user6 代入（`0x596067` 等）"}
  - {target: 0x88, status: hypothesis, text: "59604d  test BYTE PTR [ebp+0x88],0x1      ; BOOK DATA flags bit0 = Scroll"}
  - {target: 0xa379b4, status: hypothesis, text: "59605e  fld  DWORD PTR [0xa379b4]          ; bit0=0 -> 2.0 (&true; = book)"}
  - {target: 0xfae, status: hypothesis, text: "596067  push 0xfae                         ; user0"}
  - {target: 0x58ceb0, status: hypothesis, text: "59606c  call 0x58ceb0                      ; SetFloat(menuRoot.user0, 1.0/2.0)"}
  - {target: 0xfb0, status: hypothesis, text: "596071..596095  DESC 文字列取得 -> 596090 push 0xfb0 -> 0x58ced0  ; user2 = BOOK.DESC"}
  - {target: 0xfb1, status: hypothesis, text: "59609a..5960c4  arg2/bit1 判定 -> 5960bf push 0xfb1 -> 0x58ceb0  ; user3 = (arg2==0 || bit1) ? 1.0 : 2.0"}
  - {target: 0xfb4, status: hypothesis, text: "5960fe  push 0xfb4 ; SetFloat(user6, -99999.0)  ; 0xa6b328 = -99999.0"}
  - {target: 0xfb4, status: hypothesis, text: "596115  push 0xfb4 ; SetFloat(user6, 0.0)       ; 直後に 0 へ（強制再調整のパルス）"}
  - {target: 0x596067, status: hypothesis, text: "- `0x596067` は **BookMenu.user0 (0xFAE)** への代入。text の wrap/height 用ではない。user0=1.0(Scroll)/2.0(book) は `book_background_scroll.visible`（`user0 == &false;`）と `book_background.visible`（copy user0）の分岐を作る。`[確定(命令)]`"}
  - {target: 0xFB0, status: hypothesis, text: "- `user2`(0xFB0)=BOOK.DESC（`book_scroll_text.string` の供給元、`book_menu.xml:424`）。`user5`(0xFB3) は XML 固定 `1`（font、`:20`）、`user4`(0xFB2) は XML 式で 510（`:15-19`。v900 で book/Scroll とも 510 と裁定）。`user7`(0xFB5) は menu 直下では lineheight 32（`:22`）、bar/marker では別義（§2-c）。`user1`(0xFAF)=総行数コメント（`:12`）だが text render の push 即値には無い。`[部分確定]`（XML＋命令）"}
  - {target: 0xFAE, status: hypothesis, text: "- `user0` の意味は BookMenu 自身の sees: Scroll 判定に `GetFloat([esi+4],0xFAE) == 1.0` を `0x595db6..0x595dcd`（`0xa2f948 = 1.0`）で比較し、等しければ scroll 分岐、違えば book 分岐。`[確定(命令)]`"}
  - {target: 0x595da0, status: hypothesis, text: "#### 2-c. BookMenu tick `0x595da0`（slot10）— bar の user7 と marker の user9"}
  - {target: 0xfae, status: hypothesis, text: "595db6  push 0xfae ; 0x588bd0 GetFloat(menuRoot,user0)"}
  - {target: 0xa2f948, status: hypothesis, text: "595dc2  fcomp [0xa2f948]=1.0                ; 1.0 = Scroll なら 595dd3 へ"}
  - {target: 0x28, status: hypothesis, text: "595dd3  mov ecx,[esi+0x28]                  ; bar (id 11)"}
  - {target: 0xfb5, status: hypothesis, text: "595dd6  push 0xfb5 ; 0x588bd0 GetFloat(bar,user7)"}
  - {target: 0x9828c0, status: hypothesis, text: "595de0  call 0x9828c0                       ; f2i(current) -> [esp+0xc] に保存"}
  - {target: 0x38, status: hypothesis, text: "595de5  fld [edi+0x38]                      ; edi=InterfaceManager (582160(0,1))"}
  - {target: 0x9828c0, status: hypothesis, text: "595dec  call 0x9828c0                       ; f2i(入力値)"}
  - {target: 0x77777777, status: hypothesis, text: "595df1..595e06  magic 0x77777777 の除算      ; 結果 = -trunc(x/120)"}
  - {target: 0x2c, status: hypothesis, text: "595e0b  mov ecx,[esi+0x2c]                  ; marker (id 12)"}
  - {target: 0xc, status: hypothesis, text: "595e0e  fild [esp+0xc]                      ; 直前の magic 結果（esp が 4 下がるため +0xc = 旧 +8）"}
  - {target: 0xfb7, status: hypothesis, text: "595e15  push 0xfb7 ; 0x58ceb0 SetFloat(marker,user9, -trunc(input/120))"}
  - {target: 0x2c, status: hypothesis, text: "595e25  mov ecx,[esi+0x2c]"}
  - {target: 0xfb7, status: hypothesis, text: "595e28  push 0xfb7 ; 0x58ceb0 SetFloat(marker,user9, 0.0)"}
  - {target: 0x14, status: hypothesis, text: "[vtable+0x14] (BookMenu では 0x60cf60 ret8 の stub) → 0x57d730"}
  - {target: 0xfb7, status: hypothesis, text: "595e8b  push 0xfb7 ; GetFloat(menuRoot,user9) ; menu.user9 = book_background._pagenum"}
  - {target: 0x38, status: hypothesis, text: "595e9a  fld [edi+0x38] ; f2i ; >0 なら -2.0(0xa53954) それ以外 2.0(0xa379b4)"}
  - {target: 0xfb4, status: hypothesis, text: "595ebf  push 0xfb4 ; SetFloat(menuRoot,user6, ±2.0) ; 595ed2 で 0.0 に戻す"}
  - {target: 0xfb6, status: hypothesis, text: "595ef9  push 0xfb6 ; GetFloat(menuRoot,user8) ; clicksound=5 -> 0x57de50 で再生"}
  - {target: 0x582160, status: hypothesis, text: "- `edi = 0x582160(0,1)` は `InterfaceManager` シングルトン `[0xB3A6E0]`。`+0x38` は毎フレーム `0x5821f0` 内 `0x5823e4 mov ecx,ebx`（`ebx=[0xB33398]+0x20` の入力マネージャ）→ `0x5823e6 call 0x403190`（引数 3=1 始まり getter → `[ecx+0x1b28]`）→ `0x5823f6 fild` → `0x5823fa fstp [esi+0x38]`。入力軸 3 番目の値で、**名称は未確認（マウスホイール系の入力軸と整合）**。`[確定(命令)]`（経路）＋`[部分確定]`（軸名）"}
  - {target: 0x595df3, status: hypothesis, text: "- `0x595df3..0x595e06` の `mov eax,0x77777777; imul ecx; sub edx,ecx; sar edx,6; mov eax,edx; shr eax,31; add eax,edx` は、x=±120/±121/350/960 の検算で `-trunc(x/120)` と一致（`0x77777777` は /120 の逆符号マジック）。`[確定(命令)]`（式の検算）"}
  - {target: 0x58ceb0, status: hypothesis, text: "- `0x58ceb0`（SetFloat）は `0x58b220` で trait node を引き `0x58ca00` へ。`0x58ca00` は同値（かつ string 以外）なら書かず、書くとき `0x58ca37 call 0x588930` → `0x58ca3c/0x58ca40 call 0x58bee0`（依存再評価）を呼ぶ。したがって `SetFloat(marker,user9, steps)` の 1 回目で marker の `_value_scrolled_to` 依存的に bar.user7 → text.y が連鎖更新され、直後の `SetFloat(marker,user9,0)` は step を 0 に戻す。`[確定(命令)]`"}
  - {target: 0x595c00, status: hypothesis, text: "- **roller（`book_scroll_roller`）は id を持たず、BookMenu の C++ メソッドから参照されない**（`0x595c00`/`0x595da0`/`0x595fc0` 等に roller を引く id や直接参照は 0）。roller は画像ジオメトリ（height=148、y=parent.h-1）だけを持ち、script 値の伝達には関与しない。値の実体は bar（id11）と marker（id12）。`[確定(命令)]`（id 参照 0 の negative は BookMenu メソッド実読に基づく）＋`[部分確定]`"}
  - {target: 0xFB5, status: hypothesis, text: "| 現在値 trait | `book_scroll_bar.user7` (`0xFB5`) | `vertical_scroll.xml:22-24` `<user7><copy src=\"child(vertical_scroll_marker)\" trait=\"_value_scrolled_to\"/></user7>` |"}
  - {target: 0xFAF, status: hypothesis, text: "| 最小値 | bar.user1 (`0xFAF`) | `book_menu.xml:351` `user1 = 0` |"}
  - {target: 0xFB0, status: hypothesis, text: "| 最大値 | bar.user2 (`0xFB0`) | `:352-356` `book_scroll_text.height - parent().height + 30`（parent は `book_scroll_window`、h=623） |"}
  - {target: 0xFB1, status: hypothesis, text: "| step | bar.user3 (`0xFB1`) | `:357-359` `35`（35 px/step。wheel は steps=±1 → ±35 px） |"}
  - {target: 0xFB2, status: hypothesis, text: "| jump | bar.user4 (`0xFB2`) | `:360-363` `parent().height - 35`（= 623-35 = 588） |"}
  - {target: 0xFB3, status: hypothesis, text: "| 開始値 | bar.user5 (`0xFB3`) | `:364` `0` |"}
  - {target: 0xFB4, status: hypothesis, text: "| marker id | bar.user6 (`0xFB4`) | `:365` `12` → marker `<id>` (`vertical_scroll.xml:109`) = 12 |"}
  - {target: 0xFB7, status: hypothesis, text: "| 矢印 step | bar.user9 (`0xFB7`) | `:368-372` `parent().user0 + down.clicked - up.clicked`（parent=window に user0 無し→実効 down-up=±1）→ marker.user10 が `:157` で copy |"}
  - {target: 0xFB7, status: hypothesis, text: "| ホイール step | marker.user9 (`0xFB7`) | exe `0x595e15` が `-trunc(input/120)` を書き、`:126-150` の式で `me.user9 * parent.user3` として加算 |"}
  - {target: 0xFAC, status: hypothesis, text: "| text の y | `book_scroll_text.y` (`0xFAC`) | `book_menu.xml:416-419` `<copy>0</copy><sub src=\"book_scroll_bar\" trait=\"user7\"/>` = `-bar.user7` |"}
  - {target: 0xFAC, status: hypothesis, text: "| pane の y | `book_scroll_pane.y` (`0xFAC`) | `:404-408` `<copy>0</copy><sub src=\"vertical_scroll\" trait=\"user7\"/><mult>33</mult>`。`vertical_scroll` という名前の要素は include しないため解決先不明（§未確認） |"}
  - {target: 0x592390, status: hypothesis, text: "`[確定(命令)]`（`0x592390` の実読）＋`[部分確定]`（XML 値）"}
  - {target: 0xFD4, status: hypothesis, text: "- **wrapwidth (0xFD4)**: XML から 510 - 20 = **490**。BookMenu.user4 は `book_menu.xml:15-19` の式（`<copy>260</copy><onlyifnot src=\"me()\" trait=\"user0\"/><add>510</add>`）で 510（v900 の裁定: user0=1.0/2.0 ともに非0で `onlyifnot` の子条件が真 → 260 は不採用、510）。`[部分確定]`"}
  - {target: 0xFD5, status: hypothesis, text: "- **wraplimit (0xFD5)**: `<wraplimit>` が無いので `GetFloat(0xFD5)` は未登録 → `0x588bf6 fldz` で **0.0**。`0x5923fb` で GetFloat、`0x59240b f2i`、`[esp+0x30]` に 0。`[確定(命令)]`"}
  - {target: 0x592390, status: hypothesis, text: "- **TileText render `0x592390` の分岐**: `0x59249E push 0xFD8`（ishtml）を 0.0 と比較し、`ishtml>0` のとき `[esp+0x17]=1`。`0x5926A4 cmp BYTE [esp+0x17],bl; jne 0x592784` → **分岐 B**（レイアウト `0x576670` を呼ばない）。book_scroll_text は ishtml=true なので分岐 B。`[確定(命令)]`"}
  - {target: 0x592822, status: hypothesis, text: "- 分岐 B では `0x592822 mov ecx,[esp+0x2c]`（wraplimit 由来の E−0x8C）を `cmp ecx,ebx(0)` し、0 なら `0x59283d mov [esp+0x8c],0x7fffffff`（INT_MAX）に正規化。`0x5928f3 mov eax,[esp+0x8c]` → `0x592909 mov [esp+0x34],eax`。`[確定(命令)]`"}
  - {target: 0x592933, status: hypothesis, text: "- 末尾 `0x592933 fild [esp+0x1c]` → `0x59293d push 0xFCB` → SetFloat(width=490)、`0x592947 fild [esp+0x2c]` → `0x592951 push 0xFCA` → SetFloat(height = 正規化値)。したがって **height(0xFCA) = INT_MAX を float 化した 2147483648.0**（book 側の `book_page_1_text` は wraplimit=680 なので height=680 になるのと対照的）。`[確定(命令)]`"}
  - {target: 0x592947, status: hypothesis, text: "- 注: `0x592947..0x592956` の SetFloat(0xFCA) が scroll text の唯一の height producer。**`0x596067` の `push 0xfae` は BookMenu.user0 への代入であり、text の wrapwidth/wraplimit/height には直接入らない**（§2-b）。height を読むのは `book_scroll_bar.user2`（`:353` copy `book_scroll_text.height`）。`[確定(命令)]`"}
  - {target: 0x740, status: hypothesis, text: "- **footer が paper の内側に収まるか**: **paper を背景画像 990x740 の矩形（絶対 y 11..751）とすると NO**。footer は絶対 y 822..866 で、paper 下端 751 より **71 px 下**にある。**roller 帯（絶対 y 750..898）の内側には収まる**（822 ≥ 750、866 ≤ 898、下に 32 px 余白）。ローカル座標でも footer 811 は背景 height 740 より 71 大きい。したがって「footer が paper の内側」は **背景画像矩形に対しては成立しない**（roller を含めたスクロール全体の内側、かつ画面上には収まる）。`[部分確定]`（XML 式の算術）"}
  - {target: 0xFB5, status: hypothesis, text: "- **停止するか: しない（経路発見）**。`roller`（`book_scroll_roller`）は値 trait を持たず、値の実体は `book_scroll_bar`（id11）の **`user7` (`0xFB5`)**。exe `0x595da0` は `[esi+0x28]`=bar の `user7` (`0xFB5`) を読み（`0x595dd6`、比較 `0x595e42`）、`[esi+0x2c]`=marker の **`user9` (`0xFB7`)** に `-trunc(input/120)` を書いて 0 に戻す（`0x595e15`/`0x595e28`）。XML は marker の `_value_scrolled_to` が `(me.user9 + me.user10)*parent.user3` を累積し（`vertical_scroll.xml:126-150`）、bar の `user7` がそれを copy し（`:22-24`）、`book_scroll_text.y = 0 - book_scroll_bar.user7`（`book_menu.xml:416-419`）で text の y へ伝わる。`0x58ceb0→0x58ca00→0x58bee0` の依存再評価が連鎖を回す。`[確定(命令)]`＋`[部分確定]`（XML 式）"}
  - {target: 0xFB5, status: hypothesis, text: "- もし `book_scroll_roller` が想定していた「スクロール量保持 tile」だとしても、それは XML/exe のどちらでもない。roller は `height=148` / `y=parent.height-1=739` の画像アンカーで、値の候補 trait 名は bar の `user7` (`0xFB5`)・marker の `user9` (`0xFB7`)・marker の `_value_scrolled_to`。**推測で「スクロール量」と書いた箇所は無い**。"}
  - {target: 0x38, status: hypothesis, text: "- `InterfaceManager+0x38` の入力軸（`0x403190(3)` → `[inputMgr+0x1b28]`）の正式名称（ホイール/その他）。工具の `0x595df3` 除算が `/120` 逆符号であることは検算済みだが、軸名と 1 ノッチの実量（複数フレーム蓄積か）は未実測。`[部分確定]`。この軸がマウスホイールであることは `[推測]`（除数 120 と book モードでページ送りに使われる点からの推定）。"}
  - {target: 0x71D50, status: hypothesis, text: "- 実機での scroll 描画（0x71D50 等）での footer/paper の画素確認。本レーンは端末不使用のため未確認。`[部分確定]`"}
  - {target: 0x740, status: hypothesis, text: "1. `#261.008` の scroll レイアウト移植用に、§1 の定数（背景 990x740・roller 148/-111/739・window 530x623/115/156・bar 20x543/562/32・text x10/wrap490/色117,59,33・footer y=roller.y+72/x50,845）を design 座標として実装へ渡す。"}
  - {target: 0xFAF, status: hypothesis, text: "user1 (min, 0xFAF)           book_menu.xml:351  <user1> 0 </user1>"}
  - {target: 0xFB0, status: hypothesis, text: "user2 (max, 0xFB0)           book_menu.xml:352-356"}
  - {target: 0xFB1, status: hypothesis, text: "user3 (step, 0xFB1)          book_menu.xml:357-359  <user3> 35 </user3>"}
  - {target: 0xFB2, status: hypothesis, text: "user4 (jump, 0xFB2)          book_menu.xml:360-363  parent.height - 35 (= 588)"}
  - {target: 0xFB4, status: hypothesis, text: "user6 (marker id, 0xFB4)     book_menu.xml:365  <user6> 12 </user6>"}
  - {target: 0xFB6, status: hypothesis, text: "user8 (drag interval, 0xFB6) book_menu.xml:367  &false;(=1) で prefab default 5 を上書き"}
  - {target: 0xFB7, status: hypothesis, text: "user9 (manual step, 0xFB7)   book_menu.xml:368-372"}
  - {target: 0x58c427, status: hypothesis, text: "→ `user7 = clamp(old + Δ, 0, user2 - user1)`。`[部分確定]`（v872 の式と一致）＋`[確定(命令)]`（評価器の演算子: `add=0x58c427` / `sub=0x58c438` / `mul=0x58c449` / `div=0x58c45a` / `min=0x58c5c3` / `max=0x58c5eb`、dispatch `0x58c420 jmp [eax*4+0x58c998]`）"}
  - {target: 0xFB0, status: hypothesis, text: "- **`SetFloat(book_scroll_bar, 0xFB0=user2, ...)` を書く C++ site は 0 件**。BookMenu の関数帯 `0x595be0..0x596500` で `push 0xfb0` は `0x596090` と `0x596225` の 2 件だけだが、どちらも `call 0x58ced0`（SetString）で receiver は `[esi+4]`（menu root tile）の BookMenu.user2（BOOK.DESC）であり、bar の user2 ではない。`[確定(命令)]`"}
  - {target: 0x596090, status: hypothesis, text: "- 参考: `0x596090`/`0x596225` は `0x596020`（BookMenu::Open）内の DESC 文字列設定（`0x43534544`=\"DESC\"）。"}
  - {target: 0x595c00, status: hypothesis, text: "- BookMenu の他メソッド（`0x595c00`/`0x595c70`/`0x595cd0`/`0x595da0`/`0x595fc0`）に `0xFB0` の SetFloat は無い。`[確定(命令)]`"}
  - {target: 0xFCA, status: hypothesis, text: "- `book_scroll_text` の height (`0xFCA`) は TileText::render の `0x592947 fild [esp+0x2c]` → `0x592951 push 0xfca` → `0x592956 call 0x58ceb0`（SetFloat）で書かれる。`0x592956` が text の実高の producer。"}
  - {target: 0x58ceb0, status: hypothesis, text: "- この SetFloat は `0x58ceb0` → `0x58b220`（trait node 検索）→ `0x58ca00`（store）へ入り、値が変わると `0x58ca37 call 0x588930` → `0x58ca40 call 0x58bee0`（依存再評価）を呼ぶ。`user2` の式ノードは `copy`（`0x58c381` 系）→ `sub`（`0x58c438`）→ `add`（`0x58c427`）で評価される。`[確定(命令)]`（SetFloat 経路）＋`[部分確定]`（式ノードの実 eval 配線は v790/v872 canon と整合）"}
  - {target: 0xFCA, status: hypothesis, text: "book_scroll_text.height (0xFCA) = 2147483648.0"}
  - {target: 0xFD5, status: hypothesis, text: "← ishtml=true の branch B。wraplimit 未定義 → GetFloat(0xFD5)=0"}
  - {target: 0x592822, status: hypothesis, text: "→ 0x592822/0x59283d で 0→0x7fffffff(INT_MAX)"}
  - {target: 0x592947, status: hypothesis, text: "→ 0x592947 fild → 0x592956 SetFloat(0xFCA)（§3 の再掲）"}
  - {target: 0xFCA, status: hypothesis, text: "window.height (0xFCA) = book_scroll_roller.y - 116     (book_menu.xml:328-331)"}
  - {target: 0xFAC, status: hypothesis, text: "roller.y (0xFAC)      = parent.height - 1 = 740 - 1 = 739 (book_menu.xml:315-318)"}
  - {target: 0x5926a4, status: hypothesis, text: "- 重要: この値は「テキストのレイアウト実測高」ではない。`book_scroll_text` は `ishtml=true`（`book_menu.xml:413`）なので TileText::render は分岐 B（`0x5926a4 jne 0x592784`）へ入り、レイアウト関数 `0x576670` を呼ばず、`wraplimit` 未設定の 0 を INT_MAX に正規化した値（2147483648.0）を高さにする（§3 の `0x592822`/`0x59283d`/`0x592947` と同じ）。`book_page_1_text` は `wraplimit=680`（`book_menu.xml:105`）なので 680 になるのと対照的。`[確定(命令)]`"}
  - {target: 0x58c5c3, status: hypothesis, text: "- `user7` に対する実効 max は別保存 trait ではなく、`marker._value_scrolled_to` の clamp 演算子 `<min> parent.user2 - parent.user1 </min>`（`vertical_scroll.xml:145-148`、演算子 `0x58c5c3`）が毎回適用する。`user1=0` なので上限は上記 `bar.user2 ≈ 2147483008.0`。`[確定(命令)]`（clamp 演算子）＋`[部分確定]`（値）"}
  - {target: 0x595da0, status: hypothesis, text: "- `0x595da0` は BookMenu vtable `0xA6B334` の **slot10（+0x28）** の仮想関数で、`.text` に直接 `call/jmp` は 0 件（仮想呼びのみ）。これは毎フレーム側の入口で、スクロールホイール等の **step 入力**（`marker.user9` に `-trunc(input/120)` を書いて 0 に戻す pulse）を担当する。`[確定(命令)]`"}
  - {target: 0x595c70, status: hypothesis, text: "- **marker ドラッグ本体は BookMenu slot2 `0x595c70`（+0x08）と slot8 `0x595cd0`（+0x20）**。両者は先頭で `cmp DWORD PTR [esp+0xc],0xC`（`0x595c73`/`0x595cd3`）を持ち、**arg1==0xC のときだけ**動く。直接 `call` は 0 件（vtable 経由）。同型の `cmp ...,0xC` は Container slot8 `0x597bd3`・Magic slot8 `0x5b1593`・Alchemy slot8 `0x5934f3` にもある。`[確定(命令)]`"}
  - {target: 0x595c70, status: hypothesis, text: "- slot2 `0x595c70`（ドラッグ開始側の offset 計算）:"}
  - {target: 0x57d7f0, status: hypothesis, text: "- `0x57d7f0`（virtualH）を 2 回呼び、`f2i(virtH - (virtH*0.5 + [InterfaceManager+0x28]))` = **カーソル Y（仮想・上端基準）** を作る（`0x595c8c..0x595ca7`）。`0x57f490` が cursor の位置三つ組を InterfaceManager `+0x20/+0x24/+0x28` に格納している（`0x57f4be`/`0x57f5f8`）。`[確定(命令)]`"}
  - {target: 0x2c, status: hypothesis, text: "- `ecx=[esi+0x2c]`（marker）で `0x588cf0`（absY）を呼び、`[esi+0x38] = absY(marker) - cursorY` を保存（`0x595cac..0x595cbd`）。これが掴んだ位置のオフセット。`[確定(命令)]`"}
  - {target: 0x595cd0, status: hypothesis, text: "- slot8 `0x595cd0`（ドラッグ更新・値書込）:"}
  - {target: 0x38, status: hypothesis, text: "- 再度同じ cursorY を計算し、`[esi+0x38]`（slot2 の offset）に足す（`0x595cf0..0x595d1a`）。"}
  - {target: 0x28, status: hypothesis, text: "- `ecx=[esi+0x28]`（bar）で `0x588cf0` absY を呼び、`desiredMarkerOffset - absY(bar)` を計算（`0x595d13..0x595d27`）。`[確定(命令)]`"}
  - {target: 0x2c, status: hypothesis, text: "- `ecx=[esi+0x2c]`（marker）で `GetFloat(0xfb6 = user8)`（`0x595d2b..0x595d37`）を呼び、`fdivr`（`0x595d3c`）で **`desiredMarkerOffset / marker.user8`** を求める。`[確定(命令)]`"}
  - {target: 0x595d5b, status: hypothesis, text: "- `0x595d5b fld [esp+0x14]` → `0x595d5f call 0x9828c0`（float→int, trunc）で整数化し、`ecx=[esi+0x28]`（bar）へ **`0xfb3 = user5`** を 3 回書く: `-1e9`（`0xa6b1f0`, `0x595d48`/`0x595d56`）→ 計算値（`0x595d78`）→ `0.0`（`0x595d8b`）。`[確定(命令)]`"}
  - {target: 0x597bd0, status: hypothesis, text: "- したがって BookMenu では drag 結果は **`vertical_scroll_marker.user9` ではなく `book_scroll_bar.user5` に書かれる**。他の VerticalScroll メニュー（Container slot8 `0x597bd0` は `marker.user9=0xFB7` に、Magic slot8 `0x5b1590` は `marker.user9=0xFB7` に、Alchemy slot8 `0x5934f0` は `marker.user9=0xFB7` に書く）と receiver trait が異なる。理由は、book の `bar.user3=35` の下で `marker.user9` が `(me.user9+me.user10)*parent.user3` と 35 倍されるのに対し、`bar.user5` は `vertical_scroll.xml:143` の `add parent().user5` で無倍率に加算されるため、という説明が式と整合する（この意図は `[推測]`、receiver の相違は `[確定(命令)]`）。`[確定(命令)]`＋`[推測]`"}
  - {target: 0x595da0, status: hypothesis, text: "- 停止条件の判定: 換算は読めた（読めなかったわけではない）。ただしタスク文の「marker.user9 単位」は BookMenu では **bar.user5 経由の user7 値単位**に読み替える必要がある（user9 を書くのは `0x595da0` のホイール pulse のみ）。`[確定(命令)]`"}
  - {target: 0x595d3c, status: hypothesis, text: "`Δcursor_px` は slot8 の `desiredMarkerOffset` 差分（同じ cursor 計算の差）。`[確定(命令)]`（除算 `0x595d3c` と `GetFloat(0xfb6)`）＋`[部分確定]`（式）"}
  - {target: 3329638e, status: hypothesis, text: "`marker.user8 = 501 / 2147483008 ≈ 2.3329638e-7`（design px per value unit）"}
  - {target: 3329638e, status: hypothesis, text: "`1 design px drag → Δvalue ≈ 1 / 2.3329638e-7 ≈ 4.286e6`（value units = user7 のユニット）"}
  - {target: 0xFB7, status: hypothesis, text: "- 単位の対応: BookMenu の `marker.user9 (0xFB7)` は **step 単位**で、`_value_scrolled_to` の中で `parent.user3=35` を掛けられる（`vertical_scroll.xml:138-142`）。ホイール `0x595da0` は `-trunc(input/120)`（≈±1 step = user7 値で ±35）を書く。drag は marker.user8 で **px → user7 値**へ換算し、step 単位を経由せず `bar.user5`（無倍率加算の user7 値）へ書く。marker.user9 相当に直すなら `bar.user5 値 / user3 = value / 35` になるが、実装はその除算を行わずに bar.user5 を使う。`[確定(命令)]`（book 側の書込先・式の倍率）＋`[部分確定]`（数値変換の等価関係）"}
  - {target: 0x595d5f, status: hypothesis, text: "- 整数化: `0x595d5f call 0x9828c0`（cvttsd2si）で `ftol` してから `fild`（`0x595d68`）して書き戻すので、bar.user5 に入るのは **trunc 済み int**（RaceSex slider の float パス `0x5c3c54` と違う）。`[確定(命令)]`"}
  - {target: 0xa6b1f0, status: hypothesis, text: "- sentinel `-1e9`（`0xa6b1f0`）→ 実値 → `0` の 3 連続 SetFloat は、`_value_scrolled_to` の clamp（`min`/`max`）を使った **accumulator reset → absolute set** パルス:"}
  - {target: 0x58bee0, status: hypothesis, text: "- `marker._value_scrolled_to` = 上記 §bar の 1〜7 を実行（`0x58bee0` が式ノードを評価。演算子: add `0x58c427`, sub `0x58c438`, mul `0x58c449`, min `0x58c5c3`, max `0x58c5eb`; copy は `0x58c381` 系）"}
  - {target: 0x1C162, status: hypothesis, text: "0x1C162: rows 213, contentH 7465? → 213*35 = 7455; max = 7455 - 623 + 30 = 6862"}
値表: claims.tsv#46431-46542, targets.tsv

# v910 — scroll レイアウト（BOOK DATA flags 0x01）の仕様（XML＋命令）

計測日: 2026-12-15。レーン B（read-only。`app/`・端末・commit 非接触）。

## 質問

1. `book_menu.xml` の `book_background_scroll` 配下の全子要素を、順序・depth・x・y・width・height・visible・その他 trait・行番号付きで列挙する。
2. roller と bar の実体を Oblivion.exe で読み、value を持つ trait 名、範囲、step、text の y への伝わり方（copy 元）を命令で特定する。
3. scroll の text 要素の wrapwidth / wraplimit / height の供給元（`user0..user7` のどれが入るか、`0x596067` 等の代入元）を書く。
4. take / exit の位置が `roller.y + 72` で決まることを、roller の y の式ごと示す。
5. scroll に num / prev / next が無いことを要素一覧で示す。

## 事実

### 0. 正典と検体

- XML 正典: `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（13900 B、CRLF 475 行、md5 `df24acaa2a0724482e538e574b7b3833`）。include 先は `menus/prefabs/vertical_scroll.xml`（160 行）と `menus/prefabs/button_short.xml`（207 行）。`[部分確定]`（XML 実読）
- exe: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）、逆アセンブル `/mnt/d/re/objdump_text.txt` を `/tmp/opencode/objdump_text.txt` に複製して参照。`[確定(命令)]`
- trait id（既存 canon と objdump の `push` 即値で一致）: `visible=0xFA1` / `clipwindow=0xFA4` / `locus=0xFA6` / `alpha=0xFA7` / `id=0xFA8` / `depth=0xFAB` / `y=0xFAC` / `x=0xFAD` / `user0=0xFAE` / `user1=0xFAF` / `user2=0xFB0` / `user3=0xFB1` / `user4=0xFB2` / `user5=0xFB3` / `user6=0xFB4` / `user7=0xFB5` / `user8=0xFB6` / `user9=0xFB7` / `clips=0xFC8` / `target=0xFC9` / `height=0xFCA` / `width=0xFCB` / `red=0xFCC` / `green=0xFCD` / `blue=0xFCE` / `justify=0xFD1` / `font=0xFD3` / `wrapwidth=0xFD4` / `wraplimit=0xFD5` / `wraplines=0xFD6` / `pagenum=0xFD7` / `ishtml=0xFD8` / `string=0xFDE` / `clicked=0xFE1` / `clicksound=0xFE5` / `filename=0xFE6` / `xdefault=0xFF0`。`[確定(命令)]`（`0x588BD0`=GetFloat、`0x58CEB0`=SetFloat、`0x58CED0`=SetString が使う）
- 真理値トークン: `&true;=2.0`、`&false;=1.0`、`&generic;=-1`（`docs/RE_EXE_REPORT.md:115`、`tmp/re/v638_*`）。したがって BookMenu.user0 の Scroll=1.0 は `&false;`、book=2.0 は `&true;`。`[部分確定]`（既存 canon と `0x596020` の定数 `0xa379b4=2.0` は一致）

---

### 1. `book_background_scroll` 配下の全要素（XML 行番号）

`[部分確定]`（XML 実読。depth 等の未記載は「タグ無し」と明記）

#### 1-a. book_menu.xml 本体のツリー（子順＝document 順）

```text
順序 要素名（種別）                    開始-終了行  閉じ行   depth  x / y / w / h                  visible / その他 trait
--   book_background_scroll(image)     285-475     475      30     x=(screen.w-990)/2                 visible: user0 == &false;(1.0)
                                                                   y=((screen.h-740-roller.h)/2)-25    target=true / locus=true / user0=0
                                                                   w=990 / h=740                       filename=Menus\Book\scroll_background.dds
                                                                                                       xbuttonb=book_scroll_exit.clicked / xbuttonx=book_scroll_take.clicked
1    book_scroll_roller(image)         310-319     319      無し   x=-111 / y=parent.h-1(=739)         visible 無し / filename=Menus\Book\scroll_roll.dds
                                                                   w=1171 / h=148                      depth 無し / id 無し / target 無し
2    book_scroll_window(rect)          322-433     433      5      x=115 / y=156                       locus=true / clipwindow=true / visible 無し
                                                                   w=user4+20(=530) / h=roller.y-116(=623)
2.1  book_scroll_bar(image)            337-373     373      5      x=window.w+32(=562) / y=32          include vertical_scroll.xml / id=11 / visible=prefab式
                                                                   w=prefab既定20 / h=window.h-80(=543)  user1=0 / user2=text.h-parent.h+30 / user3=35 / user4=parent.h-35
                                                                                                       user5=0 / user6=12 / user7=prefab copy / user8=&false; / user9=parent.user0+down.clicked-up.clicked
2.1.1 vertical_scroll_topside(rect)    vertical_scroll.xml:47-58   58   3    x=0 / y=0 / w=20 / h=marker.y   id=&generic; / target=true / clicksound=3
2.1.2 vertical_scroll_bottomside(rect) vertical_scroll.xml:60-76   76   2    x=0 / y=topside.h+marker.h      id=&generic; / target=true / clicksound=3
                                                                             w=20 / h=parent.h-topside.h-marker.h
2.1.3 vertical_scroll_top(image)       vertical_scroll.xml:78-91   91   4    x=0 / y=0-me.h(=-32) / w=20 / h=32  id=&generic; / target=true / clicksound=3
                                                                                                                   filename=Menus\Shared\all_general_scrollbar.dds
2.1.4 vertical_scroll_bottom(image)    vertical_scroll.xml:93-106  106  4    x=0 / y=parent.h / w=20 / h=32   id=&generic; / target=true / clicksound=3 / cropy=98
                                                                                                                   filename=Menus\Shared\all_general_scrollbar.dds
2.1.5 vertical_scroll_marker(image)    vertical_scroll.xml:108-159 159  6    x=0 / w=20 / h=42                 id=parent.user6(=12) / target=true / clicksound=3 / cropy=32
                                                                             y=(parent.h-me.h)*((_value_scrolled_to-parent.user1)/_scrollable_range)
                                                                             user8=(parent.h-me.h)/_scrollable_range / user9=0 / user10=parent.user9
                                                                             _value_scrolled_to = 式 126-150 行
2.2  book_scroll_up(rect)              375-385     385      無し   x=60 / y=60 / w=5 / h=5            target=true / xdefault=true / xup=me.clicked / xdown=book_scroll_down.clicked
2.3  book_scroll_down(rect)            386-398     398      無し   x=60 / y=60 / w=5 / h=5            target=true / repeatvertical=true / xdefault=false(389) と true(395) の二重 / xup=up.clicked / xdown=me.clicked
2.4  book_scroll_pane(rect)            400-432     432      無し   x=0 / y=0-vertical_scroll.user7*33  locus=true / clips=true / visible 無し
                                                                   w=user4(=510) / h=child(book_page_1_text).height
2.4.1 book_scroll_text(text)           412-431     431      2      x=10 / y=0-book_scroll_bar.user7  ishtml=true / wrapwidth=user4-20(=490) / string=user2 / font=user5
                                                                   w/h タグ無し                        red=117 / green=59 / blue=33 / alpha=255 / clips=true
3    book_scroll_exit(image)           436-453     453      6      x=845 / y=book_scroll_roller.y+72  include button_short.xml / id=31 / target=true / visible=true
                                                                                                       user0=strings()._exit / user20=&xbuttonb; / xdefault=&xboxhint;
                                                                                                       xleft=book_next.mouseover / xright=book_take.mouseover
4    book_scroll_take(image)           456-473     473      6      x=50 / y=book_scroll_roller.y+72   include button_short.xml / id=32 / target=true / visible=copy BookMenu.user3
                                                                                                       user0=strings()._take / user20=&xbuttonx; / xdefault=&xboxhint;
                                                                                                       xleft=book_exit.mouseover / xright=book_prev.mouseover
```

- `book_scroll_roller` は `<depth>` `<visible>` `<id>` `<target>` を持たない（`book_menu.xml:310-319`）。`[部分確定]`（XML）
- `book_scroll_bar` の width は book_menu 側に `<width>` が無いので include 元の `vertical_scroll.xml:7` `20`、locus は prefab `:9` `true`、filename は prefab `:5`、cropx は prefab `:6` `32`。`depth` は prefab `:10` の 1 を book_menu `:340` の 5 が上書き。`[部分確定]`（XML）
- `book_scroll_bar.user9`（`:368-372`）の XML は `parent().user0 + down.clicked - up.clicked`。親は `book_scroll_window` で `user0` タグは無いので実効は `down.clicked - up.clicked`（±1）。コメント `:368`「maximum range」と `:372`「Manual step value (...)」が同居しており、式の実体は手動 step（prefab marker `user10 = copy parent().user9`、`:157`）。`[部分確定]`（XML の構造から）
- `book_scroll_up` と `book_scroll_down` は `book_scroll_window` の直下で `book_scroll_bar` の兄弟（閉じ行 373 の後、375/386、pane 400、window 閉じ 433）。`[部分確定]`（XML）
- `book_scroll_down` は `<xdefault>` が 2 つある（`:389` `&false;` と `:395` `&true;`）。後勝ちか先勝ちかは未確認。`[部分確定]`
- `book_scroll_pane.height` の `child(book_page_1_text)` は pane の子孫（子は `book_scroll_text` のみ）に一致しない。`child(NAME)` の実装は self の子孫を深さ優先探索（`0x58b9a6→0x58b9de call 0x589930`、`tmp/re/v796_selectors.md`）。→ 結果 NULL 時の trait 読みが 0 になるかは未確認（§未確認）。`[部分確定]`（命令＋XML）
- `book_scroll_pane.y` の `src="vertical_scroll"` は裸名でメニュー木全体の名前検索（`0x58ba4e call 0x589b10`、v796）。include は `vertical_scroll` という名前の要素を作らず、`book_scroll_bar` にタグを注入する構造（prefab に root タグ無し、marker の `parent()` は `book_scroll_bar` のはず）なので、`vertical_scroll` は解決先不明。`[部分確定]`（XML＋selector 命令、実 eval 未確認）

#### 1-b. include 展開の子要素（button_short.xml）

`book_scroll_exit` / `book_scroll_take` は `button_short.xml` を取り込み、トップレベル trait（visible/alpha/target/filename/width/height/depth/locus/user0..23/_is_xbox 等）を override したうえで、次の 2 子要素を持つ。`[部分確定]`

```text
要素名（種別）                     行（button_short.xml）  depth  x / y / w / h                     visible / その他
button_short_on(image)            59-127               127  無し   w=106/64(xbox) / h=48/64(xbox)   visible: parent.mouseover / parent.user1 / parent._is_xbox の式（60-65）
                                                                  x=0/-8(xbox) / y=child_text.y+...  filename/cropx は user20 由来 / exit/take の子になる
button_short_text(text)           129-207              207  1      x=parent.w/2-4(+xbox分)/y=0       string=parent.user0 / justify=center/left(xbox) / font=parent.user2
                                                                                                     red/green/blue/alpha は parent.user1/user21..23 と xbox で式
```

- `button_short.xml:39` `<height> 44 </height>` が exit/take の高さになる（両者とも高さタグは持たない）。depth は `:40` の 1 を book_menu の 6 が上書き。width は `:33-38` の式（テキスト寸法依存）。`[部分確定]`（XML）

#### 1-c. scroll に num / prev / next が無いこと

- `book_background_scroll` 配下（285-475 行）の要素名は上記のとおり **`book_scroll_roller` / `book_scroll_window` / `book_scroll_bar`（＋prefab 5 子）/ `book_scroll_up` / `book_scroll_down` / `book_scroll_pane` / `book_scroll_text` / `book_scroll_exit` / `book_scroll_take` のみ**。`num` / `prev` / `next` という名前の要素は 0 個。`[部分確定]`（XML 全数）
- 文字列としての `prev`/`next` は `book_scroll_exit.xleft`（`:451` `book_next`）、`book_scroll_exit.xright`（`:452` `book_take`）、`book_scroll_take.xleft`（`:471` `book_exit`）、`book_scroll_take.xright`（`:472` `book_prev`）の **book 側要素への mouseover 参照だけ**。scroll 自身の子要素ではない。`[部分確定]`（XML）
- `<xbuttonb>/<xbuttonx>` は menu 冒頭の `book_exit`/`book_take`（`:26-27`）と scroll 側の `book_scroll_exit`/`book_scroll_take`（`:307-308`）だけ。すなわち scroll モードのゲームパッド対応も exit/take の 2 つだけ。prev/next/num は無い。`[部分確定]`（XML）

---

### 2. roller / bar / marker の実体と value の経路

#### 2-a. BookMenu クラスと Open / SetElement

- `BookMenu` vtable = `0xA6B334`（ctor `0x595be0` が `[esi]=0xa6b334`、`0x595bf0`）。スロット: slot1 `+0x04=0x595c00`（SetElement）、slot2 `+0x08=0x595c70`、slot3 `+0x0C=0x595fc0`（click）、slot8 `+0x20=0x595cd0`、slot10 `+0x28=0x595da0`（毎フレーム更新）、slot12 `+0x30=0x595fa0`、slot13 `+0x34=0x595c30`（`mov eax,0x402; ret`）。`[確定(命令)]`
- `0x595c00`（SetElement）: `arg1==0xB` → `[this+0x28]=arg2`、`arg1==0xC` → `[this+0x2c]=arg2`。`ret 8`。`[確定(命令)]`
  - この id は XML `<id>`（trait `0xFA8`）で、`0x58B4E1 cmp esi,0xfa8` → `0x5898f0` で Menu を取り `[vtable+4]` を呼ぶ（`0x58B4F6..0x58B508`）。`[確定(命令)]`
  - book_menu で `<id> 11 </id>` は `book_scroll_bar`（`:339`）、`<id>` が 12 になるのは prefab marker（`vertical_scroll.xml:109` `<id> <copy src="parent()" trait="user6"/> </id>`、bar の `user6=12` は `book_menu.xml:365`）だけ。→ `[this+0x28]`=bar、`[this+0x2c]`=marker。`[部分確定]`（XML＋命令）
- `0x5962c0`（BookMenu を開く関数。`0x587798` から `call 0x5962c0`、`0x57B7D9` から `jmp 0x5962c0`）は `0x590420` で `Data\Menus\book_menu.xml` を読み、`0x596369 cmp DWORD [ebx+0x28],0` / `0x59636f cmp DWORD [ebx+0x2c],0` が **どちらか 0 なら `0x596375` で `0xA6B3B0`「Book Menu Creation Failed...」を出して失敗**。bar と marker は BookMenu 成立の必須要素。`[確定(命令)]`
- 同じ `0x5962c0` の `0x5963d7 call 0x596020`（`0x596020`=Book レコードをメニューへ流し込む関数。`ebp=BOOK form`）。`[確定(命令)]`

#### 2-b. `0x596020` の user0..user6 代入（`0x596067` 等）

`[確定(命令)]`（objdump 実読）

```text
59604d  test BYTE PTR [ebp+0x88],0x1      ; BOOK DATA flags bit0 = Scroll
596058  je   59605e
59605a  fld1                               ; bit0=1 -> 1.0 (&false; = Scroll)
59605e  fld  DWORD PTR [0xa379b4]          ; bit0=0 -> 2.0 (&true; = book)
596067  push 0xfae                         ; user0
59606c  call 0x58ceb0                      ; SetFloat(menuRoot.user0, 1.0/2.0)
596071..596095  DESC 文字列取得 -> 596090 push 0xfb0 -> 0x58ced0  ; user2 = BOOK.DESC
59609a..5960c4  arg2/bit1 判定 -> 5960bf push 0xfb1 -> 0x58ceb0  ; user3 = (arg2==0 || bit1) ? 1.0 : 2.0
5960fe  push 0xfb4 ; SetFloat(user6, -99999.0)  ; 0xa6b328 = -99999.0
596115  push 0xfb4 ; SetFloat(user6, 0.0)       ; 直後に 0 へ（強制再調整のパルス）
```

- `0x596067` は **BookMenu.user0 (0xFAE)** への代入。text の wrap/height 用ではない。user0=1.0(Scroll)/2.0(book) は `book_background_scroll.visible`（`user0 == &false;`）と `book_background.visible`（copy user0）の分岐を作る。`[確定(命令)]`
- `user2`(0xFB0)=BOOK.DESC（`book_scroll_text.string` の供給元、`book_menu.xml:424`）。`user5`(0xFB3) は XML 固定 `1`（font、`:20`）、`user4`(0xFB2) は XML 式で 510（`:15-19`。v900 で book/Scroll とも 510 と裁定）。`user7`(0xFB5) は menu 直下では lineheight 32（`:22`）、bar/marker では別義（§2-c）。`user1`(0xFAF)=総行数コメント（`:12`）だが text render の push 即値には無い。`[部分確定]`（XML＋命令）
- `user0` の意味は BookMenu 自身の sees: Scroll 判定に `GetFloat([esi+4],0xFAE) == 1.0` を `0x595db6..0x595dcd`（`0xa2f948 = 1.0`）で比較し、等しければ scroll 分岐、違えば book 分岐。`[確定(命令)]`

#### 2-c. BookMenu tick `0x595da0`（slot10）— bar の user7 と marker の user9

`[確定(命令)]`（objdump 実読）

```text
595db0  mov ecx,[esi+4]
595db6  push 0xfae ; 0x588bd0 GetFloat(menuRoot,user0)
595dc2  fcomp [0xa2f948]=1.0                ; 1.0 = Scroll なら 595dd3 へ
--- Scroll 分岐 ---
595dd3  mov ecx,[esi+0x28]                  ; bar (id 11)
595dd6  push 0xfb5 ; 0x588bd0 GetFloat(bar,user7)
595de0  call 0x9828c0                       ; f2i(current) -> [esp+0xc] に保存
595de5  fld [edi+0x38]                      ; edi=InterfaceManager (582160(0,1))
595dec  call 0x9828c0                       ; f2i(入力値)
595df1..595e06  magic 0x77777777 の除算      ; 結果 = -trunc(x/120)
595e0a  push ecx
595e0b  mov ecx,[esi+0x2c]                  ; marker (id 12)
595e0e  fild [esp+0xc]                      ; 直前の magic 結果（esp が 4 下がるため +0xc = 旧 +8）
595e12  fstp [esp]
595e15  push 0xfb7 ; 0x58ceb0 SetFloat(marker,user9, -trunc(input/120))
595e1f  fldz
595e25  mov ecx,[esi+0x2c]
595e28  push 0xfb7 ; 0x58ceb0 SetFloat(marker,user9, 0.0)
595e32..595e52  (float)current と GetFloat(bar,user7) を比較し、変化があれば 595e58.. で
                 [vtable+0x14] (BookMenu では 0x60cf60 ret8 の stub) → 0x57d730
--- book 分岐（user0 != 1.0） ---
595e88  mov ecx,[esi+4]
595e8b  push 0xfb7 ; GetFloat(menuRoot,user9) ; menu.user9 = book_background._pagenum
595e9a  fld [edi+0x38] ; f2i ; >0 なら -2.0(0xa53954) それ以外 2.0(0xa379b4)
595ebf  push 0xfb4 ; SetFloat(menuRoot,user6, ±2.0) ; 595ed2 で 0.0 に戻す
595edf..595ef4  page 番号が変わったか比較
595ef9  push 0xfb6 ; GetFloat(menuRoot,user8) ; clicksound=5 -> 0x57de50 で再生
```

- `edi = 0x582160(0,1)` は `InterfaceManager` シングルトン `[0xB3A6E0]`。`+0x38` は毎フレーム `0x5821f0` 内 `0x5823e4 mov ecx,ebx`（`ebx=[0xB33398]+0x20` の入力マネージャ）→ `0x5823e6 call 0x403190`（引数 3=1 始まり getter → `[ecx+0x1b28]`）→ `0x5823f6 fild` → `0x5823fa fstp [esi+0x38]`。入力軸 3 番目の値で、**名称は未確認（マウスホイール系の入力軸と整合）**。`[確定(命令)]`（経路）＋`[部分確定]`（軸名）
- `0x595df3..0x595e06` の `mov eax,0x77777777; imul ecx; sub edx,ecx; sar edx,6; mov eax,edx; shr eax,31; add eax,edx` は、x=±120/±121/350/960 の検算で `-trunc(x/120)` と一致（`0x77777777` は /120 の逆符号マジック）。`[確定(命令)]`（式の検算）
- `0x58ceb0`（SetFloat）は `0x58b220` で trait node を引き `0x58ca00` へ。`0x58ca00` は同値（かつ string 以外）なら書かず、書くとき `0x58ca37 call 0x588930` → `0x58ca3c/0x58ca40 call 0x58bee0`（依存再評価）を呼ぶ。したがって `SetFloat(marker,user9, steps)` の 1 回目で marker の `_value_scrolled_to` 依存的に bar.user7 → text.y が連鎖更新され、直後の `SetFloat(marker,user9,0)` は step を 0 に戻す。`[確定(命令)]`
- **roller（`book_scroll_roller`）は id を持たず、BookMenu の C++ メソッドから参照されない**（`0x595c00`/`0x595da0`/`0x595fc0` 等に roller を引く id や直接参照は 0）。roller は画像ジオメトリ（height=148、y=parent.h-1）だけを持ち、script 値の伝達には関与しない。値の実体は bar（id11）と marker（id12）。`[確定(命令)]`（id 参照 0 の negative は BookMenu メソッド実読に基づく）＋`[部分確定]`

#### 2-d. 値・範囲・step・text.y の供給（XML と id）

`[部分確定]`（XML 行番号＋trait id）

| 項目 | 実体 | 式 / 値 |
|---|---|---|
| 現在値 trait | `book_scroll_bar.user7` (`0xFB5`) | `vertical_scroll.xml:22-24` `<user7><copy src="child(vertical_scroll_marker)" trait="_value_scrolled_to"/></user7>` |
| 累積器 | marker `_value_scrolled_to` | `vertical_scroll.xml:126-150`。基数に `(me.user9 + me.user10)*parent.user3` を加算、`parent.user2 - parent.user1` と 0 で clamp（v712/v872 の canon と同型） |
| 最小値 | bar.user1 (`0xFAF`) | `book_menu.xml:351` `user1 = 0` |
| 最大値 | bar.user2 (`0xFB0`) | `:352-356` `book_scroll_text.height - parent().height + 30`（parent は `book_scroll_window`、h=623） |
| step | bar.user3 (`0xFB1`) | `:357-359` `35`（35 px/step。wheel は steps=±1 → ±35 px） |
| jump | bar.user4 (`0xFB2`) | `:360-363` `parent().height - 35`（= 623-35 = 588） |
| 開始値 | bar.user5 (`0xFB3`) | `:364` `0` |
| marker id | bar.user6 (`0xFB4`) | `:365` `12` → marker `<id>` (`vertical_scroll.xml:109`) = 12 |
| 矢印 step | bar.user9 (`0xFB7`) | `:368-372` `parent().user0 + down.clicked - up.clicked`（parent=window に user0 無し→実効 down-up=±1）→ marker.user10 が `:157` で copy |
| ホイール step | marker.user9 (`0xFB7`) | exe `0x595e15` が `-trunc(input/120)` を書き、`:126-150` の式で `me.user9 * parent.user3` として加算 |
| text の y | `book_scroll_text.y` (`0xFAC`) | `book_menu.xml:416-419` `<copy>0</copy><sub src="book_scroll_bar" trait="user7"/>` = `-bar.user7` |
| pane の y | `book_scroll_pane.y` (`0xFAC`) | `:404-408` `<copy>0</copy><sub src="vertical_scroll" trait="user7"/><mult>33</mult>`。`vertical_scroll` という名前の要素は include しないため解決先不明（§未確認） |

- したがって **伝達経路は `marker.user9 (exe が書く) → marker._value_scrolled_to → bar.user7 → book_scroll_text.y = -bar.user7`**。roller から text.y への経路は無い（roller は値 trait を持たない）。`[確定(命令)]`（exe の書込・GetFloat と依存再評価）＋`[部分確定]`（XML 式の評価）

---

### 3. scroll の text 要素の wrapwidth / wraplimit / height

`[確定(命令)]`（`0x592390` の実読）＋`[部分確定]`（XML 値）

- 対象: `book_scroll_text`（`book_menu.xml:412-431`）。XML タグは `ishtml=true`（`:413`）、`x=10`（`:415`）、`y=0-book_scroll_bar.user7`（`:416-419`）、`wrapwidth = copy BookMenu.user4 - 20`（`:420-423`）、`string=BookMenu.user2`（`:424`）、`font=BookMenu.user5`（`:425`）、色 `117/59/33/255`（`:426-429`）、`clips=true`（`:430`）。**`<wraplimit>`・`<wraplines>`・`<height>`・`<justify>` は無い**。`[部分確定]`（XML）
- **wrapwidth (0xFD4)**: XML から 510 - 20 = **490**。BookMenu.user4 は `book_menu.xml:15-19` の式（`<copy>260</copy><onlyifnot src="me()" trait="user0"/><add>510</add>`）で 510（v900 の裁定: user0=1.0/2.0 ともに非0で `onlyifnot` の子条件が真 → 260 は不採用、510）。`[部分確定]`
- **wraplimit (0xFD5)**: `<wraplimit>` が無いので `GetFloat(0xFD5)` は未登録 → `0x588bf6 fldz` で **0.0**。`0x5923fb` で GetFloat、`0x59240b f2i`、`[esp+0x30]` に 0。`[確定(命令)]`
- **TileText render `0x592390` の分岐**: `0x59249E push 0xFD8`（ishtml）を 0.0 と比較し、`ishtml>0` のとき `[esp+0x17]=1`。`0x5926A4 cmp BYTE [esp+0x17],bl; jne 0x592784` → **分岐 B**（レイアウト `0x576670` を呼ばない）。book_scroll_text は ishtml=true なので分岐 B。`[確定(命令)]`
  - 分岐 B では `0x592822 mov ecx,[esp+0x2c]`（wraplimit 由来の E−0x8C）を `cmp ecx,ebx(0)` し、0 なら `0x59283d mov [esp+0x8c],0x7fffffff`（INT_MAX）に正規化。`0x5928f3 mov eax,[esp+0x8c]` → `0x592909 mov [esp+0x34],eax`。`[確定(命令)]`
  - 末尾 `0x592933 fild [esp+0x1c]` → `0x59293d push 0xFCB` → SetFloat(width=490)、`0x592947 fild [esp+0x2c]` → `0x592951 push 0xFCA` → SetFloat(height = 正規化値)。したがって **height(0xFCA) = INT_MAX を float 化した 2147483648.0**（book 側の `book_page_1_text` は wraplimit=680 なので height=680 になるのと対照的）。`[確定(命令)]`
  - 注: `0x592947..0x592956` の SetFloat(0xFCA) が scroll text の唯一の height producer。**`0x596067` の `push 0xfae` は BookMenu.user0 への代入であり、text の wrapwidth/wraplimit/height には直接入らない**（§2-b）。height を読むのは `book_scroll_bar.user2`（`:353` copy `book_scroll_text.height`）。`[確定(命令)]`
- `book_scroll_text` の height 値 = 2147483648.0 → `book_scroll_bar.user2` = 2147483648 - parent(window).height 623 + 30 = **2147483055**（float32 の丸めで近傍値。式は 1 次資料のまま）。`[確定(命令)]`（式）、`[部分確定]`（float 丸め後の実値）
- `book_scroll_pane.height` は `child(book_page_1_text).height`（`:402`）。pane の子孫に `book_page_1_text` は無い（v796 の child は self の子孫名前一致）。したがって 0 か、あるいは実装が NULL をどう扱うかで変わる。**book_scroll_text.height ではない**点に注意。`[部分確定]`（未確認は §未確認）

---

### 4. take / exit の位置 = roller.y + 72

`[部分確定]`（XML 行番号）＋`[確定(命令)]`（trait id と評価演算は XML 側で、BookMenu C++ は take/exit の座標を書かない）

- roller の y（`book_menu.xml:315-318`）: `<copy src="parent()" trait="height"/><sub>1</sub>`。parent は `book_background_scroll` で height=740（`:291`）→ **roller.y = 740 - 1 = 739**（ローカル、背景の子座標）。
- exit の y（`book_menu.xml:443-446`）: `<copy src="book_scroll_roller" trait="y"/><add>72</add>` → **739 + 72 = 811**（ローカル）。
- take の y（`book_menu.xml:463-466`）: 同じ `<copy src="book_scroll_roller" trait="y"/><add>72</add>` → **811**（ローカル）。
- 画面（背景の親）基準では背景 y が 11（§陰性対照）なので、絶対 design y = `11 + 739 + 72 = 822`。exit の x=845（`:442`）、take の x=50（`:462`）。両者とも `<height> 44 </height>`（button_short include、`button_short.xml:39`）。
- roller の height=148（`:313`）は背景 y の式（`:298-303`）と window.height（`:329-330`）にも使われる（ローラーは値ではなくジオメトリのアンカー）。`[部分確定]`

---

### 5. depth 比較（book 側との向き）

`[部分確定]`（XML の depth 値。depth が描画順のどちら向きに効くか自体は v902 のとおり未決。ここでは「並びの向きが同じか」を比較する）

```text
要素                      book 側 depth (行)        scroll 側 depth (行)
背景 image                30 (35)                   30 (289)
roller                    —                         (depth タグ無し 310-319)
window/pane               window: タグ無し (75)      window: 5 (323)
                          pane: タグ無し (82)        pane: タグ無し (400)
page text                 2 (100, 131)              2 (414)
bar                        —                         5 (340; prefab 既定 1 を上書き)
bar 子要素                —                         topside 3(50) / bottomside 2(63) / top 4(82)
                                                    bottom 4(98) / marker 6(113)
take                      6 (155)                   6 (461)
prev                      6 (174)                   —（scroll に無い）
num                       6 (195, 216)              —（scroll に無い）
next                      6 (243)                   —（scroll に無い）
exit                      6 (260)                   6 (441)
```

- 比較: book も scroll も **背景 30 / 本文 text 2 / フッター 6** の 3 値が共通し、同じ向き（背景が最も大きく、本文は 2、フッターは 6）。scroll は追加で window/bar=5、marker=6、prefab 子要素 2..4 を持つ。depth の大小方向そのものは v902 で未決だが、document 順でも背景→window/本文→フッター append となり、book と同じ構成。`[部分確定]`（XML）＋`[確定(命令)]`（document 順 append は v738/v900）

---

### 6. 陰性対照（数値）

#### 6-a. screen.height=960 のときの paper y と footer

`[部分確定]`（XML 式の算術。960 は設計箱の仮想高。screen() が仮想解像度 960 を返すことは v596）

```text
roller.height = 148 (book_menu.xml:313)
background y = ((screen.height - me.height - roller.height) / 2) - 25
             = ((960 - 740 - 148) / 2) - 25
             = (72 / 2) - 25 = 36 - 25 = 11        > 0（負にならない）
paper(背景画像) 矩形 y = 11 .. 751（高さ 740）
roller ローカル y = parent.height - 1 = 740 - 1 = 739
roller 絶対 y = 11 + 739 = 750 .. 898（高さ 148）
window 絶対 y = 11 + 156 = 167 .. 790（高さ 623）  ; 背景下端 751 を 39 はみ出す
bar 絶対 y = 167 + 32 = 199 .. 742（高さ 543）
footer(take/exit) ローカル y = roller.y + 72 = 739 + 72 = 811
footer 絶対 y = 11 + 811 = 822 .. 866（高さ 44）
screen 範囲 0 .. 960 に対して paper/roller/footer すべて内側（bottom 866 < 960）
```

- **paper の y が負にならないこと**: 11 > 0 で PASS（`[部分確定]`）。
- **footer が paper の内側に収まるか**: **paper を背景画像 990x740 の矩形（絶対 y 11..751）とすると NO**。footer は絶対 y 822..866 で、paper 下端 751 より **71 px 下**にある。**roller 帯（絶対 y 750..898）の内側には収まる**（822 ≥ 750、866 ≤ 898、下に 32 px 余白）。ローカル座標でも footer 811 は背景 height 740 より 71 大きい。したがって「footer が paper の内側」は **背景画像矩形に対しては成立しない**（roller を含めたスクロール全体の内側、かつ画面上には収まる）。`[部分確定]`（XML 式の算術）

#### 6-b. depth の向き比較（前項 §5 の表）

- book: 背景30 / text2 / footer6、scroll: 背景30 / text2 / footer6。**同じ向きの並び**で、scroll 側だけ window/bar5・marker6 と prefab 子要素 2..4 が加わる。PASS（向きの一致）。`[部分確定]`
- 陰性対照: もし scroll 側に「背景に相当する 30」が無い、または footer が text より小さい等の反転があれば不一致になるが、XML 実測では両者とも `30 > 6 > 2`（背景 > footer > text の数値順）で一致。`[部分確定]`

#### 6-c. scroll に num/prev/next が無いことの陰性対照

- scroll 部分（285-475 行）の `<image>`/`<rect>`/`<text>` の name 一覧は §1 のとおり。`num`/`prev`/`next` を含む名前は **0 件**。一方、book 側（31-276 行）には `book_page_1_num`（192）、`book_page_2_num`（214）、`book_prev`（166）、`book_next`（234）が実在。→ 検索対象の XML には該当要素があり、scroll 側の 0 件は走査漏れではない。`[部分確定]`
- 文字列 `book_prev`/`book_next` は scroll の `xleft`/`xright` の mouseover ref に 4 回現れるが、要素名ではない（§1-c）。`[部分確定]`

---

## 停止条件の判定

- **停止するか: しない（経路発見）**。`roller`（`book_scroll_roller`）は値 trait を持たず、値の実体は `book_scroll_bar`（id11）の **`user7` (`0xFB5`)**。exe `0x595da0` は `[esi+0x28]`=bar の `user7` (`0xFB5`) を読み（`0x595dd6`、比較 `0x595e42`）、`[esi+0x2c]`=marker の **`user9` (`0xFB7`)** に `-trunc(input/120)` を書いて 0 に戻す（`0x595e15`/`0x595e28`）。XML は marker の `_value_scrolled_to` が `(me.user9 + me.user10)*parent.user3` を累積し（`vertical_scroll.xml:126-150`）、bar の `user7` がそれを copy し（`:22-24`）、`book_scroll_text.y = 0 - book_scroll_bar.user7`（`book_menu.xml:416-419`）で text の y へ伝わる。`0x58ceb0→0x58ca00→0x58bee0` の依存再評価が連鎖を回す。`[確定(命令)]`＋`[部分確定]`（XML 式）
- もし `book_scroll_roller` が想定していた「スクロール量保持 tile」だとしても、それは XML/exe のどちらでもない。roller は `height=148` / `y=parent.height-1=739` の画像アンカーで、値の候補 trait 名は bar の `user7` (`0xFB5`)・marker の `user9` (`0xFB7`)・marker の `_value_scrolled_to`。**推測で「スクロール量」と書いた箇所は無い**。

---

## 未確認

- `InterfaceManager+0x38` の入力軸（`0x403190(3)` → `[inputMgr+0x1b28]`）の正式名称（ホイール/その他）。工具の `0x595df3` 除算が `/120` 逆符号であることは検算済みだが、軸名と 1 ノッチの実量（複数フレーム蓄積か）は未実測。`[部分確定]`。この軸がマウスホイールであることは `[推測]`（除数 120 と book モードでページ送りに使われる点からの推定）。
- `book_scroll_pane.y` の `src="vertical_scroll"` が実行時何に解決されるか（`vertical_scroll` という名の要素は include されない。裸名検索の結果 NULL のときの評価値）。`[部分確定]`
- `book_scroll_pane.height` の `child(book_page_1_text).height` が NULL のときの copy 結果（0 か、別要素に解決されるか）。`paper` の clipwindow 内で pane の clips が実際にどう効くかは未確認。`[部分確定]`
- `book_scroll_text` の height=2147483648.0（INT_MAX の float 化）が実行時に bar の範囲・スクロール上限・マーカー位置にそのまま使われるか（float32 丸め、`_scrollable_range` の除数、描画時の clip との関係）。`[部分確定]`
- `book_scroll_down` の `<xdefault>` 重複（false/true）の評価順（後勝ちか）。`[部分確定]`
- `book_scroll_pane` の `vertical_scroll.user7 * 33` の 33 と bar.user3=35 の不一致の原義。`[部分確定]`
- 実機での scroll 描画（0x71D50 等）での footer/paper の画素確認。本レーンは端末不使用のため未確認。`[部分確定]`

## 次

1. `#261.008` の scroll レイアウト移植用に、§1 の定数（背景 990x740・roller 148/-111/739・window 530x623/115/156・bar 20x543/562/32・text x10/wrap490/色117,59,33・footer y=roller.y+72/x50,845）を design 座標として実装へ渡す。
2. scroll の y 供給（`book_scroll_text.y = -bar.user7`）と `marker.user9` のホイール入力（`-trunc(input/120)`）の移植要否を判定する。`book_scroll_roller` を値の保持先にしない。
3. 未確認 2 点（`vertical_scroll` 裸名解決、`child(book_page_1_text)`）を必要なら小さな XML eval プローブで確定してから pane の clip 仕様を決める。

---

## bar の範囲と step

`[部分確定]`（XML 実読。trait id は §2 の canon と一致）

- `book_scroll_bar.user7` 自身は `<min>/<max>/<step>` タグを持たない。値の供給は `vertical_scroll.xml:22-24`:
  `<user7><copy src="child(vertical_scroll_marker)" trait="_value_scrolled_to"/></user7>`。
  `book_menu.xml:366` は `<!-- user7 = current value -->` のコメントのみ。`[部分確定]`
- `user7` に効く境界と step は以下（すべて XML 行番号付き）:

```text
item                         definition / line
user1 (min, 0xFAF)           book_menu.xml:351  <user1> 0 </user1>
                             (prefab default vertical_scroll.xml:14 は 1、book が 0 で上書き)
user2 (max, 0xFB0)           book_menu.xml:352-356
                             <copy src="book_scroll_text" trait="height"/>
                             <sub src="parent()" trait="height"/>
                             <add> 30 </add>
                             parent = book_scroll_window（bar の直接の親、h=623）
user3 (step, 0xFB1)          book_menu.xml:357-359  <user3> 35 </user3>
                             (prefab default vertical_scroll.xml:18 は 1、book が 35 で上書き)
user4 (jump, 0xFB2)          book_menu.xml:360-363  parent.height - 35 (= 588)
user5 (start / raw pulse)    book_menu.xml:364  <user5> 0 </user5>
                             (prefab default vertical_scroll.xml:20 は 0)
user6 (marker id, 0xFB4)     book_menu.xml:365  <user6> 12 </user6>
                             → marker <id> vertical_scroll.xml:109 が parent.user6=12 を取る
user8 (drag interval, 0xFB6) book_menu.xml:367  &false;(=1) で prefab default 5 を上書き
user9 (manual step, 0xFB7)   book_menu.xml:368-372
                             <copy src="parent()" trait="user0"/>
                             <add src="book_scroll_down" trait="clicked"/>
                             <sub src="book_scroll_up" trait="clicked"/>
                             parent=window に user0 が無いので実効 down.clicked-up.clicked（±1）
user10 (reserved)            vertical_scroll.xml:27 空要素（book_menu では未定義）
```

- 実効範囲 `_scrollable_range`（`vertical_scroll.xml:40-44`）:
  `max(user2 - user1, 0)`。book は `user1=0` なので `= user2`。`[部分確定]`
- `_value_scrolled_to` の評価式（`vertical_scroll.xml:126-150`、コメント 127「copy old value」）:
  1. 旧値（working value）を基数に `(bottom.clicked - top.clicked) * parent.user3`（128-132、矢印 step）
  2. `(bottomside.clicked - topside.clicked) * parent.user4`（133-137、トラック side jump）
  3. `(me.user9 + me.user10) * parent.user3`（138-142、ホイール/pulse step。me=marker）
  4. `+ parent.user5`（143、drag 用 raw pulse。book は bar.user5）
  5. `+ parent.user10`（144、book では未定義=0）
  6. `<min>` で `parent.user2 - parent.user1` にクランプ（145-148）
  7. `<max> 0 </max>` で下限 0 にクランプ（149）
  → `user7 = clamp(old + Δ, 0, user2 - user1)`。`[部分確定]`（v872 の式と一致）＋`[確定(命令)]`（評価器の演算子: `add=0x58c427` / `sub=0x58c438` / `mul=0x58c449` / `div=0x58c45a` / `min=0x58c5c3` / `max=0x58c5eb`、dispatch `0x58c420 jmp [eax*4+0x58c998]`）
- marker の y は同じ値を `(parent.height - me.height) * ((_value_scrolled_to - parent.user1) / parent._scrollable_range)`（`vertical_scroll.xml:117-125`）で反映する。`[部分確定]`

## max の書き手

`[確定(命令)]`（objdump 実読）＋`[部分確定]`（XML 評価経路）

- **`SetFloat(book_scroll_bar, 0xFB0=user2, ...)` を書く C++ site は 0 件**。BookMenu の関数帯 `0x595be0..0x596500` で `push 0xfb0` は `0x596090` と `0x596225` の 2 件だけだが、どちらも `call 0x58ced0`（SetString）で receiver は `[esi+4]`（menu root tile）の BookMenu.user2（BOOK.DESC）であり、bar の user2 ではない。`[確定(命令)]`
  - 参考: `0x596090`/`0x596225` は `0x596020`（BookMenu::Open）内の DESC 文字列設定（`0x43534544`="DESC"）。
  - BookMenu の他メソッド（`0x595c00`/`0x595c70`/`0x595cd0`/`0x595da0`/`0x595fc0`）に `0xFB0` の SetFloat は無い。`[確定(命令)]`
- **実行時の書き手は XML 評価器**: `book_scroll_bar.user2` の式（`book_menu.xml:352-356`）が依存再評価のたびに計算される。きっかけは text の height 書き込み:
  - `book_scroll_text` の height (`0xFCA`) は TileText::render の `0x592947 fild [esp+0x2c]` → `0x592951 push 0xfca` → `0x592956 call 0x58ceb0`（SetFloat）で書かれる。`0x592956` が text の実高の producer。
  - この SetFloat は `0x58ceb0` → `0x58b220`（trait node 検索）→ `0x58ca00`（store）へ入り、値が変わると `0x58ca37 call 0x588930` → `0x58ca40 call 0x58bee0`（依存再評価）を呼ぶ。`user2` の式ノードは `copy`（`0x58c381` 系）→ `sub`（`0x58c438`）→ `add`（`0x58c427`）で評価される。`[確定(命令)]`（SetFloat 経路）＋`[部分確定]`（式ノードの実 eval 配線は v790/v872 canon と整合）
- **式に実際に入る値（book、design height 960 / §4 の値）**:

```text
book_scroll_text.height (0xFCA) = 2147483648.0
   ← ishtml=true の branch B。wraplimit 未定義 → GetFloat(0xFD5)=0
     → 0x592822/0x59283d で 0→0x7fffffff(INT_MAX)
     → 0x592947 fild → 0x592956 SetFloat(0xFCA)（§3 の再掲）
parent() = book_scroll_window
window.height (0xFCA) = book_scroll_roller.y - 116     (book_menu.xml:328-331)
roller.y (0xFAC)      = parent.height - 1 = 740 - 1 = 739 (book_menu.xml:315-318)
                       (parent = book_background_scroll, height 740 = :291)
window.height = 739 - 116 = 623
bar.user2 = book_scroll_text.height - window.height + 30
          = 2147483648.0 - 623 + 30
          = 2147483055（実数値）→ 単精度 float 丸め後 2147483008.0
```

- 重要: この値は「テキストのレイアウト実測高」ではない。`book_scroll_text` は `ishtml=true`（`book_menu.xml:413`）なので TileText::render は分岐 B（`0x5926a4 jne 0x592784`）へ入り、レイアウト関数 `0x576670` を呼ばず、`wraplimit` 未設定の 0 を INT_MAX に正規化した値（2147483648.0）を高さにする（§3 の `0x592822`/`0x59283d`/`0x592947` と同じ）。`book_page_1_text` は `wraplimit=680`（`book_menu.xml:105`）なので 680 になるのと対照的。`[確定(命令)]`
- `roller.height`（148、`book_menu.xml:313`）は `book_scroll_bar.user2` の式には入らない。roller.height は `book_background_scroll.y` の式（`:297-303`）にだけ入り、bar.user2 の parent 高は `window.height`（roller.y 経由、上記 623）である。`[部分確定]`（XML）
- `user7` に対する実効 max は別保存 trait ではなく、`marker._value_scrolled_to` の clamp 演算子 `<min> parent.user2 - parent.user1 </min>`（`vertical_scroll.xml:145-148`、演算子 `0x58c5c3`）が毎回適用する。`user1=0` なので上限は上記 `bar.user2 ≈ 2147483008.0`。`[確定(命令)]`（clamp 演算子）＋`[部分確定]`（値）

## marker の換算

`[確定(命令)]`（objdump 実読）＋`[部分確定]`（数値・意図）

### 入力ハンドラの同定

- `0x595da0` は BookMenu vtable `0xA6B334` の **slot10（+0x28）** の仮想関数で、`.text` に直接 `call/jmp` は 0 件（仮想呼びのみ）。これは毎フレーム側の入口で、スクロールホイール等の **step 入力**（`marker.user9` に `-trunc(input/120)` を書いて 0 に戻す pulse）を担当する。`[確定(命令)]`
- **marker ドラッグ本体は BookMenu slot2 `0x595c70`（+0x08）と slot8 `0x595cd0`（+0x20）**。両者は先頭で `cmp DWORD PTR [esp+0xc],0xC`（`0x595c73`/`0x595cd3`）を持ち、**arg1==0xC のときだけ**動く。直接 `call` は 0 件（vtable 経由）。同型の `cmp ...,0xC` は Container slot8 `0x597bd3`・Magic slot8 `0x5b1593`・Alchemy slot8 `0x5934f3` にもある。`[確定(命令)]`
- slot2 `0x595c70`（ドラッグ開始側の offset 計算）:
  - `0x57d7f0`（virtualH）を 2 回呼び、`f2i(virtH - (virtH*0.5 + [InterfaceManager+0x28]))` = **カーソル Y（仮想・上端基準）** を作る（`0x595c8c..0x595ca7`）。`0x57f490` が cursor の位置三つ組を InterfaceManager `+0x20/+0x24/+0x28` に格納している（`0x57f4be`/`0x57f5f8`）。`[確定(命令)]`
  - `ecx=[esi+0x2c]`（marker）で `0x588cf0`（absY）を呼び、`[esi+0x38] = absY(marker) - cursorY` を保存（`0x595cac..0x595cbd`）。これが掴んだ位置のオフセット。`[確定(命令)]`
- slot8 `0x595cd0`（ドラッグ更新・値書込）:
  - 再度同じ cursorY を計算し、`[esi+0x38]`（slot2 の offset）に足す（`0x595cf0..0x595d1a`）。
  - `ecx=[esi+0x28]`（bar）で `0x588cf0` absY を呼び、`desiredMarkerOffset - absY(bar)` を計算（`0x595d13..0x595d27`）。`[確定(命令)]`
  - `ecx=[esi+0x2c]`（marker）で `GetFloat(0xfb6 = user8)`（`0x595d2b..0x595d37`）を呼び、`fdivr`（`0x595d3c`）で **`desiredMarkerOffset / marker.user8`** を求める。`[確定(命令)]`
  - `0x595d5b fld [esp+0x14]` → `0x595d5f call 0x9828c0`（float→int, trunc）で整数化し、`ecx=[esi+0x28]`（bar）へ **`0xfb3 = user5`** を 3 回書く: `-1e9`（`0xa6b1f0`, `0x595d48`/`0x595d56`）→ 計算値（`0x595d78`）→ `0.0`（`0x595d8b`）。`[確定(命令)]`
  - したがって BookMenu では drag 結果は **`vertical_scroll_marker.user9` ではなく `book_scroll_bar.user5` に書かれる**。他の VerticalScroll メニュー（Container slot8 `0x597bd0` は `marker.user9=0xFB7` に、Magic slot8 `0x5b1590` は `marker.user9=0xFB7` に、Alchemy slot8 `0x5934f0` は `marker.user9=0xFB7` に書く）と receiver trait が異なる。理由は、book の `bar.user3=35` の下で `marker.user9` が `(me.user9+me.user10)*parent.user3` と 35 倍されるのに対し、`bar.user5` は `vertical_scroll.xml:143` の `add parent().user5` で無倍率に加算されるため、という説明が式と整合する（この意図は `[推測]`、receiver の相違は `[確定(命令)]`）。`[確定(命令)]`＋`[推測]`
- 停止条件の判定: 換算は読めた（読めなかったわけではない）。ただしタスク文の「marker.user9 単位」は BookMenu では **bar.user5 経由の user7 値単位**に読み替える必要がある（user9 を書くのは `0x595da0` のホイール pulse のみ）。`[確定(命令)]`

### 換算式（画面 px → user7 値 → user9/user5）

- marker.user8（drag interval）の定義（`vertical_scroll.xml:151-155`）:
  `user8 = (parent.height - me.height) / parent._scrollable_range`
  （parent=bar, me=marker, `_scrollable_range = max(user2-user1,0)` は同 `:40-44`）。`[部分確定]`
- したがって drag 1 px あたりの値変化は固定係数ではなく **range / track_px の比率**:
  `Δvalue = Δcursor_px / user8 = Δcursor_px * _scrollable_range / (bar.height - marker.height)`
  `Δcursor_px` は slot8 の `desiredMarkerOffset` 差分（同じ cursor 計算の差）。`[確定(命令)]`（除算 `0x595d3c` と `GetFloat(0xfb6)`）＋`[部分確定]`（式）
- book の実値（design 960、§4 の値）:
  `bar.height = window.height - 80 = 623 - 80 = 543`
  `marker.height = 42`（`vertical_scroll.xml:115`）
  `track_px = 543 - 42 = 501`
  `range = bar.user2 - bar.user1 ≈ 2147483008.0 - 0 = 2147483008.0`（float32、§max の式）
  `marker.user8 = 501 / 2147483008 ≈ 2.3329638e-7`（design px per value unit）
  `1 design px drag → Δvalue ≈ 1 / 2.3329638e-7 ≈ 4.286e6`（value units = user7 のユニット）
  `text.y = -bar.user7`（§2-d）なので、この値の場合 1 px の drag が text.y を約 4.286e6 design px 動かす計算になる（実機未確認の帰結）。`[部分確定]`（float 値・数値）＋`[推測]`（実機挙動）
- 単位の対応: BookMenu の `marker.user9 (0xFB7)` は **step 単位**で、`_value_scrolled_to` の中で `parent.user3=35` を掛けられる（`vertical_scroll.xml:138-142`）。ホイール `0x595da0` は `-trunc(input/120)`（≈±1 step = user7 値で ±35）を書く。drag は marker.user8 で **px → user7 値**へ換算し、step 単位を経由せず `bar.user5`（無倍率加算の user7 値）へ書く。marker.user9 相当に直すなら `bar.user5 値 / user3 = value / 35` になるが、実装はその除算を行わずに bar.user5 を使う。`[確定(命令)]`（book 側の書込先・式の倍率）＋`[部分確定]`（数値変換の等価関係）
- 整数化: `0x595d5f call 0x9828c0`（cvttsd2si）で `ftol` してから `fild`（`0x595d68`）して書き戻すので、bar.user5 に入るのは **trunc 済み int**（RaceSex slider の float パス `0x5c3c54` と違う）。`[確定(命令)]`
- sentinel `-1e9`（`0xa6b1f0`）→ 実値 → `0` の 3 連続 SetFloat は、`_value_scrolled_to` の clamp（`min`/`max`）を使った **accumulator reset → absolute set** パルス:
  `old + (-1e9) → 0`、`0 + value → value`、`value + 0 → value`（`vertical_scroll.xml:143` と `:149` の `max 0`）。`[部分確定]`（v872/v684 の sentinel 說明と整合）
- `_value_scrolled_to` → `bar.user7` の評価経路（式）:
  - `marker._value_scrolled_to` = 上記 §bar の 1〜7 を実行（`0x58bee0` が式ノードを評価。演算子: add `0x58c427`, sub `0x58c438`, mul `0x58c449`, min `0x58c5c3`, max `0x58c5eb`; copy は `0x58c381` 系）
  - `book_scroll_bar.user7` = `<copy src="child(vertical_scroll_marker)" trait="_value_scrolled_to"/>`（`vertical_scroll.xml:22-24`）
  - `book_scroll_text.y` = `-book_scroll_bar.user7`（`book_menu.xml:416-419`）
  - `marker.y` = `(bar.height - marker.height) * ((_value_scrolled_to - user1)/_scrollable_range)`（`vertical_scroll.xml:117-125`）
  `[確定(命令)]`（式・演算子）＋`[部分確定]`（実 eval の毎回配線は既存 canon）

---

## 追記（2026-12-15、親レーン）: paper の x/y と bar.user2 の参照 height

`[部分確定]`（`book_menu.xml` 実読＋実機ログ）

```text
book_background_scroll (285-306):
  x = (screen().width - me().width) / 2
      = (1536 - 990) / 2 = 273 design  (= 341.25 device @ canvasScale 1.25)
  y = ((screen().height - me().height - book_scroll_roller.height) / 2) - 25
      = ((960 - 740 - 148) / 2) - 25 = 11 design (= 13.75 device)
  width = 990 / height = 740
実機ログ: book window: x=341.2 y=13.8 w=1237.5 h=925.0 scale=1.2500 scroll=1
  （w=990*1.25=1237.5, h=740*1.25=925.0）

bar.user2 の parent().height（book_menu.xml:352-356）:
  book_scroll_bar は book_scroll_window（322-433）の子。よって parent() は
  book_scroll_window。window.height（328-331）= book_scroll_roller.y - 116。
  roller.y（315-318）= parent(background).height(740) - 1 = 739。
  → window.height = 739 - 116 = 623（740 ではない）。
  max = text.height - 623 + 30。
  0x1C162: rows 213, contentH 7465? → 213*35 = 7455; max = 7455 - 623 + 30 = 6862
  （実機ログ scroll: wrap=490 rows=213 contentH=7455.0 windowH=623 max=6862.0 と一致）。
  user7 = max 6862.000 でクランプ、最終行 "her." のインクは y=900..955 device に見える
  （paper 下端 938.75、window clip 下端 987.50 の内側）。
```

- `book_background_scroll.y` の 148 は `book_scroll_roller.height`（`:313` のリテラル）で、
  `parent().height` の 623 とは別の値。ユーザー案の「紙 740 − roller 148 = 592」は
  `window.height` の式（`roller.y - 116`）ではない。
