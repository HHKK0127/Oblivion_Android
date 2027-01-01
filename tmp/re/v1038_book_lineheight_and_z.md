id: v1038
title: v1038 — #270 BookMenu.user7=32 (lineheight) の消費者不在と 0x576AB0 位置構造体 F-0x58 (z) の供給元
claim: book_menu.xml:22 の BookMenu root user7=32 (0xFB5) を読む XML 参照・命令は 0 件（死 trait）。本文の行送りは 0xB12E08[font]（book=35）と [line+0x20]（glyph 実寸由来の追加分）から作られ、32 は使わない。0x576AB0 が 0x573F10 に渡す位置構造体 3 要素（S+0x2c / S+0x30 / S+0x34 = v887 の F-0x60 / F-0x5C / F-0x58）の第 3 要素は 0x576CEA の mov [esp+0x48],ebx が書く。ebx は 0x576C70 が [S+0x28] から読む行 z で、0x576C62 fisub が (line+0x18)+(line+0x20) を減算し、初期値は ds:0xB3F9B0（.data の未初期化テール = 0）。【2027-01-01 #278 訂正】本文 §1-c/:55 と §5/:133 の `[line+0x20]` は TextPage+0x20 の誤記。0x577930 の書込先は 0x577840 の this（vtable 0xa68a60 の TextPage）の +0x20 で、line+0x20 は 0x5778bf が TextPage+0x18/0x20 から渡す `(n-1)*lineHeight` 派生値（通常行 0）。詳細は §6。
status: confirmed
kind: 確定
targets: 0xFB5, 0xA6B334, 0x595DA0, 0x595DD6, 0x595E39, 0x592390, 0xB12E08, 0x576AB0, 0x573F10, 0x576CEA, 0x576C70, 0x576C62, 0x576C4B, 0x576C52, 0x576BDC, 0xB3F9B0, 0x577362, 0x577373, 0x577930, 0x577A10, 0x577A83, 0x577B85, 0x5778BF, 0x57793B
evidence: 確定(命令), 確定(XML), 確定(データ)
created: 2026-12-24
split: none

# v1038 — #270 BookMenu.user7=32 の消費者不在と位置構造体 F-0x58（z）の供給元

計測日: 2026-12-24。read-only 解析（`app/`・`rust/` 非編集）。
対象 EXE: `/mnt/d/re/Oblivion.exe`（v1.2.0.416、md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
対象 XML: `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（実測 13,900 B / 475 行 / md5 `df24acaa2a0724482e538e574b7b3833`、CRLF）。
参照: `tmp/re/v887_an_face_draw_scale.md`、`tmp/re/v888_ao_page_split.md`、`tmp/re/v883_aj_vertical_cap.md`、`tmp/re/v906_img_run_y.md`、`tmp/re/v908_row_z_store.md`、`tmp/re/v910_scroll_layout.md`。

## 1. 判定 A — BookMenu root の `user7=32` は消費されない

### 1-a. XML 側（negative）

`book_menu.xml:22`:

```text
<user7> 32 </user7>				<!-- lineheight -->
```

- この `book_menu.xml` 内で `trait="user7"` を持つ行は 2 件だけ:
  - `:406` `<sub src="vertical_scroll" trait="user7"/>`
  - `:418` `<sub src="book_scroll_bar" trait="user7"/>`
  いずれも scrollbar 要素の `user7`（過去の v910 §2-c / v797 の現在値 trait）であり、`BookMenu` root の `user7` ではない。
- `src="BookMenu" trait="userN"` の全数（book_menu.xml）:

```text
user0 x2 / user2 x3 / user3 x2 / user4 x9 / user5 x3 / user6 x1 / user8 x2
user7 x0
```

- `user7` を含む `<user7>` 設定は root `:22` の 1 件のみ。root `user7` を参照する XML 式は 0 件。

### 1-b. C++ 側（BookMenu クラス）

- BookMenu vtable = `0xA6B334`（COL `0xAC1ECC` → TypeDescriptor `0xB13330` = `.?AVBookMenu@@`）。スロット 14 本（`0xA6B334..0xA6B368`）のメソッドのうち、`0xFB5` を push するのは `0x595DA0`（slot10 `+0x28`）内の 2 件だけ:
  - `0x595DD3: mov ecx,[esi+0x28]` → `0x595DD6: push 0xFB5; call 0x588BD0`
  - `0x595E36: mov ecx,[esi+0x28]` → `0x595E39: push 0xFB5` → `0x595E3E: fstp qword [esp+0x10]` → `0x595E42: call 0x588BD0`
  `[esi+0x28]` は `0x595C00` が `arg1==0xB` で保存する **bar（id 11 = `book_scroll_bar`）**。`[esi+4]`（BookMenu の root TileMenu）ではない。
- `0x595DA0` が root `[esi+4]` に対して読む trait は `0xFAE`（user0、`0x595DB0: mov ecx,[esi+4]` → `0x595DB6`）と book 分岐の `0xFB7`/`0xFB4`/`0xFB6`（user9/user6/user8）のみ。root `0xFB5` は無い。
- `0x596020`（BookMenu 初期化）が root に書くのは `0xFAE`（user0）、`0xFB0`（user2）、`0xFB1`（user3）、`0xFB4`（user6）。`0xFB5` の書込・読込は無い。`0x596150` も `0xFB0`/`0xFB4` のみ。
- `.text` 全体の imm32 `0xFB5` 走査: raw 一致 113 件 = `push 0xFB5` 110 件 + `mov [esp+disp],0xFB5` 2 件（`0x5A3DCC` / `0x5A4054`、trait id 配列）+ jcc 変位の誤一致 1 件（`0x4906AF`）。BookMenu コード範囲（`0x595BE0..0x596500`）の `push 0xFB5` は上記 `0x595DD6` / `0x595E39` の 2 件のみ（登録 `0x58ACF8` の 1 件は trait 名 `"user7"` の登録で consumer ではない）。

### 1-c. 実際の行送りはどこから来るか

- 行ノードの高さは `0x577360: mov edx,[edi]` → `0x577362: mov eax,[edx*4+0xB12E08]` → `0x577373: mov [ebp+0x18],eax`。
  `0xB12E08[0..4]` の実値は `{35, 35, 30, 60, 60}`（v888 の機械読み）。book の font=1 は 35。
- 追加行高 `[line+0x20]` は `0x57791D..0x577930` が `f2i(glyph[+0x28] - glyph[+0x34] + FontData[0])` で作る（既定 `0x23` = 35 は ctor）。
- 描画側 `0x576AB0` は行ごとに `0x576C4B: mov eax,[ecx+0x20]` → `0x576C52: add eax,[ecx+0x18]` → `0x576C62: fisub [esp+0x1C]` で **その合計**を z から引く。
- したがって「本の行送り 32」は実経路のどこにも入力されない（v887 F4/F5 の結論と一致）。`:22` の `lineheight` コメントは実装に反映されていない注記。

## 2. 判定 B — 位置構造体 3 番目 `F-0x58`（S+0x34）の供給元は `0x576CEA`

### 2-a. フレーム定義（v887 の F を S 基準へ）

`S` = `0x576AB0` の prologue 全 push 後（`0x576ADC` 以降）の ESP（`S = E-0x8C`、`E` = 返りアドレス位置）。`F`（v887 の基準）は `E = S+0x8C`。最初のスタック引数は `F+4 = E+4 = S+0x90`。よって:

```text
F-0x60 = S+0x2C   （構造体 +0）
F-0x5C = S+0x30   （構造体 +4）
F-0x58 = S+0x34   （構造体 +8）  ← 本項の対象
```

### 2-b. 0x573F10 へ渡る構造体の作り方（命令）

```text
576CC7: lea edi,[esi+8]       ; run+8（5th arg）
576CCA: push edi              ; 1 push目（esp = S-4）
576CCB: lea edi,[esp+0x30]    ; esp=S-4 → edi = S+0x2C = 構造体 +0（4th arg）
576CCF: push edi              ; 2 push目
576CD0: push eax              ; 3rd arg（sprite）
576CD5: push edx              ; 2nd arg（通し番号）
576CE9: push edx              ; 1st arg（glyph）
576CEA: mov [esp+0x48],ebx    ; ★ esp=S-0x14 → [S+0x34] = 構造体 +8（F-0x58）に ebx を書く
576CEE: call 0x573F10
```

同関数内の他 2 フィールドの最終書き込み:

```text
576CB0: mov [esp+0x30],edx    ; 構造体 +4（S+0x30）= edx = [S+0x24]（行の y）
576CB4: fstp dword [esp+0x2C] ; 構造体 +0（S+0x2C）= fild([esi+0x34]) + [S+0x20]（x）
```

### 2-c. `ebx`（= F-0x58 の値）の由来

```text
576BC9: mov edx,ds:0xB3F9B0   ; z 初期値（下記 2-d）
576BDC: mov [esp+0x28],edx    ; [S+0x28] = z

行ループ（外側ループは 0x576BE8/0x576BEC 経由、[S+0x28] は保持）:
576C4B: mov eax,[ecx+0x20]    ; 追加行高
576C52: add eax,[ecx+0x18]    ; + 行高（0xB12E08[font]=35）
576C5E: mov [esp+0x1C],eax
576C55: fld dword [esp+0x28]  ; st0 = 現在 z
576C62: fisub dword [esp+0x1C]; z -= (行高 + 追加行高)
576C66: fstp dword [esp+0x28] ; z を保存
576C70: mov ebx,[esp+0x28]    ; ebx = 新しい行 z
576CEA: mov [esp+0x48],ebx    ; ★ 構造体 +8（F-0x58）= その z
```

- 行 0 の初期 z は `ds:0xB3F9B0`。`0xB3F9B0` は `.data` の VA `0xB3F9B0`（セクション `0xB02000`、VirtualSize `0xA9C1C`、SizeOfRawData `0x30C00` → raw 終端 VA `0xB32C00`）の **raw 終端より後（オフセット `0x3D9B0`）**にあり、ファイルには値が無い未初期化テール（ローダで 0 埋め）。絶対アドレスへの store 命令は 0 件（v907 と一致）。
- よって z は 0 から始まり、行ごとに `行高 + 追加行高` ずつ減る。`0x573F10` はこの第 3 要素を頂点 z（`573F6E: fadd [edx+0x8]`）に使う。
- 同じ `ebx` は link 付き文字列分岐でも `0x576D11: mov edx,ebx` → `0x576D44: mov [eax+8],edx` で vector の z に入り、`0x575000`（画像描画）へ渡る。

## 3. 判定表

```text
条件                                                              判定   根拠
-----------------------------------------------------------------  -----  -----------------------------------
1 XML で BookMenu root user7 を読む式が 0 件                       PASS   §1-a（:406/:418 は bar/scroll の user7）
2 BookMenu クラスで root user7 (0xFB5) を読む命令が 0 件            PASS   §1-b（0x595DA0 の 2 件は [esi+0x28]=bar）
3 行送りは 0xB12E08[font]=35 と glyph 実寸から作られ 32 不使用     PASS   §1-c（0x577373 / 0x576C52）
4 F-0x58 (S+0x34) を書く命令 = 0x576CEA、値 = ebx（z）            PASS   §2-b/§2-c（5 push 後 [esp+0x48]）
5 z の初期値 = ds:0xB3F9B0（未初期化テール = 0）、行ごとに減算     PASS   §2-c（PE セクション値）
```

## 4. 未確認・残点

- `ds:0xB3F9B0` への計算アドレス経由の実行時書込（間接 store）は未掃引（v907 の残点）。静的な絶対 store は 0 件、初期値は 0 埋め。
- XML 作成者が `:22` に `lineheight` 32 を書いた意図（旧仕様の残骸か、DLC/別版向けか）は静的解析では決められない。出荷 XML/exe の範囲では consumer 0 件。
- 非出荷・mod の XML は未走査。実機（エミュレータ）での表示確認は行っていない。

## 5. 次

- 移植側の本ページ行送りは `0xB12E08[font]`（book=35）+ `[line+0x20]`（glyph 実寸分）で実装し、`user7=32` は読まない（`:22` のコメントを正典にしない）。
- #270 の残項目は本票で解消（`F-0x58` = `0x576CEA`、user7 consumer = 0）。

## 6. 追記（2027-01-01, #278）— `[line+0x20]` 注記の訂正 [確定(命令)]

§1-c の「追加行高 `[line+0x20]` は `0x57791D..0x577930` が ... で作る」と、§5 の「+ `[line+0x20]`（glyph 実寸分）」は **書き換えずに残し**、ここで訂正する（旧記述の誤りは「`0x577930` の書込先が `TextPage+0x20` であること」を `line+0x20` と取り違えた点）。

- `0x577930: mov dword ptr [edi+0x20], eax` の `edi` は `0x577840` の `ecx`（this）。`0x577a10` ctor は `[esi] = 0xa68a60`（vtable）を書き、`[esi+0x20] = 0x23`（35）を初期化した直後に `ecx=esi` で `0x577840` を呼ぶ（`0x577a7c` / `0x577a83`）。`0x577b40` も既存ページへ `0x577840` を呼ぶ（`0x577b85`）。よって書込先は **TextPage+0x20**（vtable `0xa68a60` オブジェクトの段落改行用行高マルチプライヤ、初期値 35）。
- 行ノード（`0x577710` ctor、0x34 B）の `+0x18` は `0x577373` が `0xB12E08[font]`（book=35）を格納。`+0x20` は `0x5778bf: push ebx` で渡される値で、`ebx = (n-1) * [edi+0x20]`（`0x577871` / `0x577874` / `0x577879`）。すなわち行ノードの `[line+0x20]` は `(n-1)*TextPage[+0x20]` であり、通常の 1 行目は 0。
- 描画 `0x576c4b: mov eax,[ecx+0x20]` → `0x576c52: add eax,[ecx+0x18]` → `0x576c62: fisub [esp+0x1c]` は `[line+0x20]+[line+0x18]` を z から引く（通常行 = 0+35 = 35）。
- ページ分割側 `0x57793b..0x577946` は `[line+0x18] + [edi+0x14] + [line+0x20]` を `[edi+0x1c]`（ページ高さ）と比較する。TextPage+0x20 は各段落の処理末尾に先頭グリフの `f2i(glyph[+0x28] - glyph[+0x34] + FontData[0])` で上書きされる（`0x57791d..0x57792b`、'A'=34・'D'=33・'g'=39 等。初回/先頭段落は ctor 既定 35）。
- 再現: 2027-01-01、`D:\re\Oblivion.exe` に対し read-only probe `/mnt/d/re/probe_278_textpage.py`（capstone、`uv run --with capstone python D:\re\probe_278_textpage.py`）を実行。出力 `/tmp/opencode/probe_278_textpage.txt`（302 行）。確認箇所: `0x577930` / `0x5778bf` / `0x577a10..0x577a83` / `0x577b85` / `0x576c4b..0x576c62` / `0x57793b..0x577946`。
- 移植への影響: `ui_book_reader.cpp:711`（paginate）と `:1120`（render）は改行ごとに一律 35。原作は 2 段落目以降の `(n-1)` 行が前段落先頭グリフ由来の TextPage+0x20 を使うため、ページ位置・z 段が最大 `(n-1)*1 design` ずれ得る（<p> 2 連で 1 design）。実装は未着手・人間裁定待ち。
