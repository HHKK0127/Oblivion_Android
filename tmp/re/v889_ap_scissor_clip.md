id: v889
title: v889 AP — ブック本文は 600px window で clip されるか（scissor 実装の全数裁定）
claim: 判定語彙: [確定] / [部分確定] / [推定] / [未確定] / [確定負]（知り方＝命令で確認／データで確認は散文にだけ書く）
status: confirmed
kind: 裁定
targets: 0x7E2370, 0x4A17F0, 0x12C, 0x200, 0x4A1710, 0xFC8, 0x85834C, 0x85871E, 0xB352A4, 0xFA4, 0x4A1748, 0x4A1920
evidence: 確定, 部分確定, 未確定
created: 2026-12-13
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `~/zword/samples/Oblivion.exe`（sha256 `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6` / 7,898,624 B / PE32 imageBase `0x400000`）＋ `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（読むだけ）"}
  - {target: 0x400000, status: hypothesis, text: "- アドレス規約: **VA = imageBase + RVA**。ファイルオフセット→VA は `VA = 0x400000 + (fileoff - 0x400) + 0x1000`（`.text`: raw `0x400` / RVA `0x1000` / rawsize `0x626e00`）。本裁定のアドレスはすべて VA。"}
  - {target: 0xB2, status: hypothesis, text: "### 1. `push 0xB2`（＝178）の全数分類"}
  - {target: 0xB2, status: hypothesis, text: "ファイル全体のバイト列 `6a b2` は **10 個**（依頼文の「ten」と一致）。ただし **命令としての `push 0xB2` は 0 個**で、10 個はすべて別命令のオペランド／データである。`68 b2 00 00 00` は **1 個**（0x85871E）だけ。"}
  - {target: 0x36b8f2, status: hypothesis, text: "1   0x36b8f2   0x76c4f2  .text   be f0 6a b2 00  = mov esi,0xB26AF0      imm32 の途中"}
  - {target: 0x36b906, status: hypothesis, text: "2   0x36b906   0x76c506  .text   be 18 6a b2 00  = mov esi,0xB26A18      imm32 の途中"}
  - {target: 0x36b982, status: hypothesis, text: "3   0x36b982   0x76c582  .text   be a8 6a b2 00  = mov esi,0xB26AA8      imm32 の途中"}
  - {target: 0x5d53e1, status: hypothesis, text: "4   0x5d53e1   0x9d5fe1  .text   e8 6a b2 fa ff  = call 0x98124F         rel32 の途中"}
  - {target: 0x6a9fbb, status: hypothesis, text: "5   0x6a9fbb   0xaaadbb  .rdata  データ（コード外）"}
  - {target: 0x74d88a, status: hypothesis, text: "6   0x74d88a   0xbc968a  .bind   データ（コード外）"}
  - {target: 0x7563f7, status: hypothesis, text: "7   0x7563f7   0xbd21f7  .bind   データ（コード外）"}
  - {target: 0x75a8a1, status: hypothesis, text: "8   0x75a8a1   0xbd66a1  .bind   データ（コード外）"}
  - {target: 0x770fe6, status: hypothesis, text: "9   0x770fe6   0xbecde6  .bind   データ（コード外）"}
  - {target: 0x7715ed, status: hypothesis, text: "10  0x7715ed   0xbed3ed  .bind   データ（コード外）"}
  - {target: 0x858718, status: hypothesis, text: "0x858718  (直前命令の末尾 1 B)"}
  - {target: 0x858719, status: hypothesis, text: "0x858719  51              push ecx"}
  - {target: 0x85871a, status: hypothesis, text: "0x85871a  6a 01           push 1"}
  - {target: 0x85871c, status: hypothesis, text: "0x85871c  6a 01           push 1"}
  - {target: 0x85871e, status: hypothesis, text: "0x85871e  68 b2 00 00 00  push 0xB2          ; ← これが「one 68 b2」"}
  - {target: 0x858723, status: hypothesis, text: "0x858723  52              push edx"}
  - {target: 0x858724, status: hypothesis, text: "0x858724  50              push eax"}
  - {target: 0x858725, status: hypothesis, text: "0x858725  e8 46 9c f8 ff  call 0x7E2370"}
  - {target: 0x7E2370, status: hypothesis, text: "`0x7E2370` の実体（先頭 0x4A バイトを命令で確認）:"}
  - {target: 0x7E2370, status: hypothesis, text: "0x7E2370  mov eax,[esp+8] / mov cx,[esp+0xC] / mov dl,[esp+0x10]"}
  - {target: 0x7E2385, status: hypothesis, text: "0x7E2385  mov [esi],eax            ; 引数0を構造体先頭へ"}
  - {target: 0x7E238D, status: hypothesis, text: "0x7E238D  mov [esi+4],cx / mov [esi+8],al / mov [esi+6],dl / mov [esi+7],bl"}
  - {target: 0x7E239D, status: hypothesis, text: "0x7E239D  jbe ... → malloc(count*4) → [esi+0xC]=配列 → 残余引数をコピー"}
  - {target: 0xE4, status: hypothesis, text: "→ **D3D デバイスに触れない「状態記述子の構造体組み立て」関数**。`0xE4` vtable 呼び出しも import 呼び出しも無い。同じ 0x7E2370 は `0x858302`（state `0xAC`）と `0x85834C`（state `0xAE`）からも呼ばれており、状態 ID を表に積む経路（state block 系）である。"}
  - {target: 0xAE, status: hypothesis, text: "- `D3DRS_SCISSORTESTENABLE = 174 (0xAE)`（Microsoft `D3DRENDERSTATETYPE` / `d3d9types.h`）"}
  - {target: 0xB2, status: hypothesis, text: "- `D3DRS_MINTESSELLATIONLEVEL = 178 (0xB2)`"}
  - {target: 0xE4, status: hypothesis, text: "- `IDirect3DDevice9` vtable: index 57 = `SetRenderState`（バイトオフセット `0xE4`）、index 75 = `SetScissorRect`（`0x12C`）"}
  - {target: 0xB2, status: hypothesis, text: "→ **依頼文の前提「D3DRS_SCISSORTESTENABLE=178=0xB2」は誤り**。178 は tessellation の state で、scissor の有効化は 174。本裁定では 178 ではなく **174** を追跡した。"}
  - {target: 0xE4, status: hypothesis, text: "`+0xE4`（SetRenderState）を実際に呼ぶ UI 系サイトは次の 4 命令、`+0x12C`（SetScissorRect）は次の 2 命令のみ。"}
  - {target: 0x4A1710, status: hypothesis, text: "**(A) BSScissorNode::Render = 0x4A1710（vtable `0xA3FB54` slot31）**"}
  - {target: 0x4A1711, status: hypothesis, text: "0x4A1711  mov esi,[0xB3F928]        ; renderer singleton"}
  - {target: 0x4A1717, status: hypothesis, text: "0x4A1717  mov eax,[esi+0x280]       ; D3D device"}
  - {target: 0x4A1722, status: hypothesis, text: "0x4A1722  mov ecx,[eax]             ; device vtable"}
  - {target: 0x4A1724, status: hypothesis, text: "0x4A1724  mov edx,[ecx+0xE4]        ; SetRenderState"}
  - {target: 0x4A172A, status: hypothesis, text: "0x4A172A  68 ae 00 00 00  push 0xAE ; 174 = SCISSORTESTENABLE"}
  - {target: 0x4A172F, status: hypothesis, text: "0x4A172F  50              push eax"}
  - {target: 0x4A1730, status: hypothesis, text: "0x4A1730  ff d2           call edx   ; SetRenderState(device,174,TRUE)"}
  - {target: 0x4A173A, status: hypothesis, text: "0x4A173A  8d 97 dc 00 00 00  lea edx,[edi+0xDC]   ; ★RECT は this+0xDC"}
  - {target: 0x4A1741, status: hypothesis, text: "0x4A1741  50              push eax"}
  - {target: 0x4A1742, status: hypothesis, text: "0x4A1742  8b 81 2c 01 00 00  mov eax,[ecx+0x12C] ; SetScissorRect"}
  - {target: 0x4A1748, status: hypothesis, text: "0x4A1748  ff d0           call eax   ; SetScissorRect(device,&this->rect)"}
  - {target: 0x4A1751, status: hypothesis, text: "0x4A1751  call 0x70AB40             ; NiNode 基底 slot31（子の描画）"}
  - {target: 0x4A1766, status: hypothesis, text: "0x4A1766  68 ae 00 00 00  push 0xAE / 0x4A1764 push 0 / call [edx+0xE4]  ; FALSE へ戻す"}
  - {target: 0xA3FB54, status: hypothesis, text: "`0xA3FB54` slot31 は `NiNode`（vtable `0xA7E38C`）slot31 `0x70AB40` の上書きである（vtable 実読）。"}
  - {target: 0x4A1920, status: hypothesis, text: "**(B) BSScissorTriShape::Render = 0x4A1920（vtable `0xA3FC04`）**"}
  - {target: 0x4A1950, status: hypothesis, text: "0x4A1950..0x4A198E  4 個の int（[esi+0xC0],[esi+0xC4],[esi+0xC8],[esi+0xCC]）を検査。"}
  - {target: 0x4A199E, status: hypothesis, text: "0x4A199E  push 1 / 0x4A19A0 push 0xAE / 0x4A19A6 call [ecx+0xE4]"}
  - {target: 0x4A19B0, status: hypothesis, text: "0x4A19B0  mov edx,[ecx+0x12C] / 0x4A19B6 push edi（edi=esi+0xC0）/ 0x4A19B8 call edx"}
  - {target: 0x4A19D9, status: hypothesis, text: "0x4A19D9  push 0xAE / 0x4A19DF call [edx+0xE4]   ; FALSE へ戻す"}
  - {target: 0x10, status: hypothesis, text: "RECT 書き込み関数（4 引数・`ret 0x10`）:"}
  - {target: 0x4A17F0, status: hypothesis, text: "0x4A17F0  mov [ecx+0xC0],a0 / mov [ecx+0xC4],a1 / mov [ecx+0xC8],a2 / mov [ecx+0xCC],a3"}
  - {target: 0x4A17F0, status: hypothesis, text: "**`0x4A17F0` の E8 呼び出し元は 2 箇所のみ**（全 .text の E8 走査）: `0x58B79D` と `0x58F868`。`0x4A1920` / `0x4A1710` を直接 call する命令は 0 件（両者は vtable slot 経由）。"}
  - {target: 0xAE, status: hypothesis, text: "**残り 2 個の `push 0xAE`**（scissor 矩形を伴わない）: `0x7CB886`（`call 0x772CD0` で 174 FALSE。状態復元系）、`0x85834C`（前述 0x7E2370 の記述子組み立て）。UI テキスト経路ではない。"}
  - {target: 0xA6A508, status: hypothesis, text: "- 文字列 `\"clips\"` = `0xA6A508`、trait id **`0xFC8`**（登録 `0x58AA61: push 0xFC8` → `push 0xA6A508`）"}
  - {target: 0xA6A4FC, status: hypothesis, text: "- 文字列 `\"clipwindow\"` = `0xA6A4FC`、trait id **`0xFA4`**（登録 `0x58AA72: push 0xFA4` → `push 0xA6A4FC`）"}
  - {target: 0x58A1C0, status: hypothesis, text: "- 実体値: `0x58A1C0`（XML 実体テーブル）で `push 1; push 0xA6AAD8(\"&false;\")`（0x58A1CF）、`push 2; push 0xA6AAD0(\"&true;\")`（0x58A1DD）。**`&true;` = 2、`&false;` = 1**。したがってコード中の `fcomp [0xA379B4]`（=2.0f）は「trait が true」の判定である。"}
  - {target: 0x200, status: hypothesis, text: "**(4-1) `clips` → tile フラグ bit 0x200**"}
  - {target: 0x58B3F2, status: hypothesis, text: "0x58B3F2  cmp esi,0xFC8            ; trait setter 内"}
  - {target: 0x58B403, status: hypothesis, text: "0x58B403  cmp eax,0x386 (902=image) / 0x58B413 cmp eax,0x385 (901=rect) / 0x58B423 cmp eax,0x387 (903=text)"}
  - {target: 0x58B42E, status: hypothesis, text: "0x58B42E  or dword ptr [edi+0x2C],0x200"}
  - {target: 0x591A35, status: hypothesis, text: "同種のセットは `0x591A35`（TileImage 系）、`0x59297C`（TileText::slot2 内、0x592963 で 0xFC8 を fcomp してから）。"}
  - {target: 0x58E870, status: hypothesis, text: "経路 B（祖先の `clipwindow` を使う = `Tile` 描画関数 `0x58E870` 内）:"}
  - {target: 0x58F6B6, status: hypothesis, text: "0x58F6B6  cmp [esi+0x24],0 / 0x58F6C0 test dword [esi+0x2C],0x200   ; 自身が clips か"}
  - {target: 0x58F6CD, status: hypothesis, text: "0x58F6CD  mov edi,[esi+0x10]        ; 親から祖先方向へ"}
  - {target: 0x58F6DE, status: hypothesis, text: "0x58F6DE..0x58F710  祖先の value リストから id 0xFA4 を探し、値 == 2.0 で確定"}
  - {target: 0x58F720, status: hypothesis, text: "0x58F720..0x58F79A  その祖先の x/y/w/h を画面系グローバル [0xB06C4C]=640 / [0xB06C50]=480 で正規化"}
  - {target: 0x58F79E, status: hypothesis, text: "0x58F79E  mov eax,[esi+0x24] / lea edi,[eax+0xAC]   ; 自身の node の子（形状）配列"}
  - {target: 0x58F812, status: hypothesis, text: "0x58F812..0x58F830  slot1 の型チェーンに 0xB352A4（=BSScissorTriShape）を含む子だけ選択"}
  - {target: 0x58F868, status: hypothesis, text: "0x58F868  call 0x4A17F0            ; 子形状へ 4 int のクリップ矩形を設定"}
  - {target: 0x58F891, status: hypothesis, text: "0x58F891  xor eax,0x200 / mov [esi+0x2C],eax        ; フラグを落とす"}
  - {target: 0x58B670, status: hypothesis, text: "経路 A（親の矩形を使う = 関数 `0x58B670`）:"}
  - {target: 0x58B680, status: hypothesis, text: "0x58B680  mov ebp,[ecx+0x34]        ; 子 tile リスト"}
  - {target: 0x58B69E, status: hypothesis, text: "0x58B69E  cmp cx,0xFC8              ; 子の値リストに clips があるか"}
  - {target: 0x58B6BD, status: hypothesis, text: "0x58B6BD  fld [0xA379B4] / fcomp    ; clips == 2.0 (true)"}
  - {target: 0x58B6DD, status: hypothesis, text: "0x58B6DD..0x58B71F  子の node の形状配列を用意"}
  - {target: 0x58B79D, status: hypothesis, text: "0x58B79D  call 0x4A17F0             ; 親 tile の矩形を子の形状へ"}
  - {target: 0xB352A4, status: hypothesis, text: "**(4-3) 型 0xB352A4 = BSScissorTriShape**（`0x4A1830: mov eax,0xB352A4; ret`、vtable slot1）。`BSScissorNode` 側は `0x4A1610: mov eax,0xB3529C; ret`。"}
  - {target: 0xA6AEC4, status: hypothesis, text: "TileText   0xA6AEC4    0x592390      0x5926BC push 0xDC → 0x5926C1 malloc"}
  - {target: 0x5926DC, status: hypothesis, text: "0x5926DC call 0x70B780(NiNode ctor)"}
  - {target: 0x5926F3, status: hypothesis, text: "0x5926F3 mov [esi+0x24],eax                NiNode（0xDC）"}
  - {target: 0xA69138, status: hypothesis, text: "TileRect   0xA69138    0x591DC0      0x5920C7 push 0xDC → 0x5920FD call 0x401F00(malloc)"}
  - {target: 0x592115, status: hypothesis, text: "0x592115 call 0x70B780 / 0x59211E mov [esi+0x24],eax NiNode（0xDC）"}
  - {target: 0xA6AF14, status: hypothesis, text: "TileMenu   0xA6AF14    0x591C20      0x591C21 call 0x591DC0（=TileRect::slot2 をそのまま使用）  NiNode"}
  - {target: 0xA6AF3C, status: hypothesis, text: "TileWindow 0xA6AF3C    0x592A70      0x592CFC push 0xEC → 0x592D32 call 0x401F00(malloc)"}
  - {target: 0x592D4C, status: hypothesis, text: "0x592D4C call 0x4A15F0(BSScissorNode ctor)"}
  - {target: 0x592D55, status: hypothesis, text: "0x592D55 mov [esi+0x24],eax                BSScissorNode（0xEC）"}
  - {target: 0x10, status: hypothesis, text: "Tile レイアウトの `+0x10`=親 / `+0x34`=子リスト / `+0x24`=シーンノードは既存台帳 `tmp/re/v612_obvr_compendium_crosscheck_ruling.md` の確定値と一致する（本裁定でも `0x58F6CD mov edi,[esi+0x10]`、`0x58B680 mov ebp,[ecx+0x34]`、`0x592D55 mov [esi+0x24],eax` を命令で確認）。"}
  - {target: 0xDC, status: hypothesis, text: "- `BSScissorNode` の RECT（`+0xDC..+0xE8` = 16 B）を書く命令は、**clone（`0x4A1650`、`0x4A16AD..0x4A16E1` で src+0xDC からコピー）以外に .text 内に存在しない**。`+0xDC..+0xE8` を dest にする命令の全走査、`lea reg,[reg+0xDC]` の全走査（唯一 = `0x4A173A` の Render 自身）、`add reg,0xDC` の全走査でも 0x4A/0x58-0x5A 帯にヒット無し。"}
  - {target: 0x591C20, status: hypothesis, text: "- **`<menu>` は TileMenu → slot2 が TileRect 経由なので、メニュー根のノードは BSScissorNode ではなく NiNode**（`0x591C20: call 0x591DC0`）。"}
  - {target: 0xB2, status: hypothesis, text: "1 0xB2(178) の push が D3D SetRenderState に届くか            NO          §1（実 push は 0x85871E の 1 個だけ。行き先 0x7E2370 は"}
  - {target: 0x4A1748, status: hypothesis, text: "2 SetScissorRect の実サイトはどこか                            2 系統     (A) 0x4A1748 rect=node+0xDC（BSScissorNode）"}
  - {target: 0x4A19B8, status: hypothesis, text: "(B) 0x4A19B8 rect=node+0xC0（BSScissorTriShape）"}
  - {target: 0xFC8, status: hypothesis, text: "3 その scissor は何で駆動されるか                              clips+clipwindow  §4。clips(0xFC8) が bit0x200 を立て、"}
  - {target: 0xFA4, status: hypothesis, text: "clipwindow(0xFA4)==true の祖先矩形 or 親矩形を 0x4A17F0 で設定"}
  - {target: 0x4A1748, status: hypothesis, text: "- D3D scissor 自体は UI に存在する（0x4A1748 / 0x4A19B8）。したがって「UI は scissor を使わない」ではなく「**scissor はあるが、ブックページには適用されない**」が正確。"}
  - {target: 0xB2, status: hypothesis, text: "1. **0xB2 の 10 個は push ではない**（§1 の表）: 4 個は `.text` 内でも `mov esi,imm32` の即値途中 3 個＋`call rel32` の途中 1 個。6 個は `.rdata`/`.bind` のデータ。→ 「10 個の push を分類する」という前提自体がバイト列一致の誤検出で、**分類すべき push は 0 個**。"}
  - {target: 0x85871E, status: hypothesis, text: "2. **唯一の `push 178` は状態記述子**（0x85871E → 0x7E2370）: 0x7E2370 は `[esi]=state, word[esi+4], byte[esi+8], malloc(count*4)→[esi+0xC]` を書くだけで、`[reg+0xE4]` も import も呼ばない（0x7E2370..0x7E23F1 を命令で確認）。同型の呼び出しが 0xAC/0xAE でも使われている（0x8582FF, 0x85834C）＝ state 表の構築。"}
  - {target: 0x6D1D02, status: hypothesis, text: "3. **「6a ae」6 個も push ではない**: 0x6D1D02 は `call 0x6ECB70` の rel32 途中、0x9BCF3C / 0x9BCF6C / 0x9BCFA4 / 0x9BCFEF / 0x9BD068 は `mov eax,0xAE6A??` の即値途中（0x9BCF3A: `b8 1c 6a ae 00` 等）。本物の `push 174` は `68 ae 00 00 00` の 6 個（0x4A172A, 0x4A1766, 0x4A19A0, 0x4A19D9, 0x7CB886, 0x85834C）。"}
  - {target: 0x280, status: hypothesis, text: "4. **scissor サイトは vtable 呼び出しである証拠**: 直前に `mov eax,[esi+0x280]`（[0xB3F928]=renderer）、`mov ecx,[eax]`（device vtable）があり、`[ecx+0xE4]`/`[ecx+0x12C]` をロードして `call reg`。`+0xE4`=index57=SetRenderState、`+0x12C`=index75=SetScissorRect（外部一次資料）。174 を TRUE にした直後に RECT ポインタを渡す順序も一致。偶然の `+0x12C` 読みではない（同関数内で 174 の enable/disable に挟まれている）。"}
  - {target: 0x58B6BD, status: hypothesis, text: "5. **`clips` の実効性**: `0x58B6BD`/`0x58F707` が `clips`/`clipwindow` を 2.0（=`&true;`）と比較し、`0x4A17F0` で形状に矩形を書き、`BSScissorTriShape::Render` が 174 を立てる。ブックページは `clips` を持たないので、この連鎖の入口（`test [esi+0x2C],0x200` = 0x58F6C0）で落ちる。"}
  - {target: 0x4A1710, status: hypothesis, text: "- `BSScissorNode::Render`（0x4A1710）が実行時に到達するか。RECT `+0xDC` を書く命令が clone 以外に無いため、到達するなら未初期化値で `SetScissorRect` することになる。到達経路（renderer が slot31 を呼ぶか）は未確認。ブックメニューは `<window>` を持たず根も NiNode なので、本問の結論には影響しない。"}
  - {target: 0x4A1780, status: hypothesis, text: "- テキストのグリフ形状が BSScissorTriShape か（`0x4A1780` の生成元は `0x574493` / `0x575547`（0x574xxx のビルダ。テキスト系と推定）と `0x5917CF` / `0x591FC6`（image/rect）。TileText からの直接 call は未追跡）。ただし `book_scroll_text` に `clips` が付いている事実から、テキスト側もクリップ対象になり得ることは示唆される（`[部分確定]`）。"}
  - {target: 0xFD5, status: hypothesis, text: "- `wraplimit`（trait `0xFD5`、文字列 0xA6A2E4、登録 0x58AE5D）の 680 が本文高をどうクランプするかの算術（TileText::slot2 0x5923FB で読まれ `0x9828C0` で int 化される所までは確認、クランプ式は未追跡）。"}
  - {target: 0xDC, status: hypothesis, text: "- 実機・実行時観測は無し（静的のみ）。`BSScissorNode` の `+0xDC` への memcpy/rep movs 経由の書き込みは未排除（`lea/add` 形は 0 件）。"}
  - {target: 0x4A17F0, status: hypothesis, text: "- スクロールモードのクリップを実装する場合は「clips=true の tile の形状に、clipwindow=true の祖先矩形（無ければ親矩形）を 0x4A17F0 相当で設定 → BSScissorTriShape 相当の描画で 174+SetScissorRect」の 2 段を再現する。"}
  - {target: 0x4A1710, status: hypothesis, text: "- 追加確認するなら: (1) `0x4A1710` の実行時到達（ブレークポイント）、(2) TileText の形状クラス（0x577C10 系からの 0x4A1780 呼び出し）、(3) `0x58B670` が呼ばれる文脈（親 tile の描画か更新か）。"}
  - {target: 0x858718, status: hypothesis, text: "- 命令: 0x858718-0x85872A（push 178 と call 0x7E2370）／0x7E2370-0x7E23F1（記述子組み立て）／0x4A1710-0x4A1770（BSScissorNode Render）／0x4A17F0-0x4A1818（RECT setter）／0x4A1920-0x4A19E4（BSScissorTriShape Render）／0x4A1950-0x4A198E（[0,1] 判定）／0x58F6C0-0x58F891（clips→祖先 clipwindow→0x4A17F0）／0x58B644-0x58B79D（clipwindow bit0x100 / 親矩形クリップ）／0x58B3F2-0x58B435（clips→bit0x200）／0x58A1C0-0x58A1E6（&true;=2, &false;=1）／0x592D4C-0x592D55（window node）／0x5926BC-0x5926F3（text node）／0x592115-0x59211E（rect node）／0x591C20-0x591C21（menu slot2 → rect slot2）"}
  - {target: 0xA3FB54, status: hypothesis, text: "- vtable: 0xA3FB54（BSScissorNode, slot31=0x4A1710）／0xA3FC04（BSScissorTriShape, slot1=0x4A1830 → 0xB352A4）／0xA7E38C（NiNode, slot31=0x70AB40）"}
  - {target: 0xA6A508, status: hypothesis, text: "- 文字列: 0xA6A508 \"clips\"／0xA6A4FC \"clipwindow\"／0xA6A2E4 \"wraplimit\"／0xA6AAD0 \"&true;\"／0xA6AAD8 \"&false;\"／0xA379B4=2.0f／0xB06C4C=640／0xB06C50=480"}
  - {target: 0xE4, status: hypothesis, text: "- 外部: Microsoft `D3DRENDERSTATETYPE`（SCISSORTESTENABLE=174, MINTESSELLATIONLEVEL=178）、`IDirect3DDevice9` vtable（SetRenderState=57/+0xE4, SetScissorRect=75/+0x12C）"}
値表: claims.tsv#45623-45736, targets.tsv

# v889 AP — ブック本文は 600px window で clip されるか（scissor 実装の全数裁定）

- 対象: `~/zword/samples/Oblivion.exe`（sha256 `a8f313845c1545e9a60e1e995961eef4c033115da9443f6d756341df3c2b7dc6` / 7,898,624 B / PE32 imageBase `0x400000`）＋ `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（読むだけ）
- 種別: L1 report-only（静的解析のみ。実行・実機ロードなし）
- 判定語彙: `[確定]` / `[部分確定]` / `[推定]` / `[未確定]` / `[確定負]`（知り方＝命令で確認／データで確認は散文にだけ書く）
- アドレス規約: **VA = imageBase + RVA**。ファイルオフセット→VA は `VA = 0x400000 + (fileoff - 0x400) + 0x1000`（`.text`: raw `0x400` / RVA `0x1000` / rawsize `0x626e00`）。本裁定のアドレスはすべて VA。

---

## 事実

### 1. `push 0xB2`（＝178）の全数分類

ファイル全体のバイト列 `6a b2` は **10 個**（依頼文の「ten」と一致）。ただし **命令としての `push 0xB2` は 0 個**で、10 個はすべて別命令のオペランド／データである。`68 b2 00 00 00` は **1 個**（0x85871E）だけ。

```text
#   fileoff    VA        節      含む命令（実バイト）                     種別
1   0x36b8f2   0x76c4f2  .text   be f0 6a b2 00  = mov esi,0xB26AF0      imm32 の途中
2   0x36b906   0x76c506  .text   be 18 6a b2 00  = mov esi,0xB26A18      imm32 の途中
3   0x36b982   0x76c582  .text   be a8 6a b2 00  = mov esi,0xB26AA8      imm32 の途中
4   0x5d53e1   0x9d5fe1  .text   e8 6a b2 fa ff  = call 0x98124F         rel32 の途中
5   0x6a9fbb   0xaaadbb  .rdata  データ（コード外）
6   0x74d88a   0xbc968a  .bind   データ（コード外）
7   0x7563f7   0xbd21f7  .bind   データ（コード外）
8   0x75a8a1   0xbd66a1  .bind   データ（コード外）
9   0x770fe6   0xbecde6  .bind   データ（コード外）
10  0x7715ed   0xbed3ed  .bind   データ（コード外）
```

唯一の実命令 `push 178`:

```text
0x858718  (直前命令の末尾 1 B)
0x858719  51              push ecx
0x85871a  6a 01           push 1
0x85871c  6a 01           push 1
0x85871e  68 b2 00 00 00  push 0xB2          ; ← これが「one 68 b2」
0x858723  52              push edx
0x858724  50              push eax
0x858725  e8 46 9c f8 ff  call 0x7E2370
```

`0x7E2370` の実体（先頭 0x4A バイトを命令で確認）:

```text
0x7E2370  mov eax,[esp+8] / mov cx,[esp+0xC] / mov dl,[esp+0x10]
0x7E2385  mov [esi],eax            ; 引数0を構造体先頭へ
0x7E238D  mov [esi+4],cx / mov [esi+8],al / mov [esi+6],dl / mov [esi+7],bl
0x7E239D  jbe ... → malloc(count*4) → [esi+0xC]=配列 → 残余引数をコピー
```

→ **D3D デバイスに触れない「状態記述子の構造体組み立て」関数**。`0xE4` vtable 呼び出しも import 呼び出しも無い。同じ 0x7E2370 は `0x858302`（state `0xAC`）と `0x85834C`（state `0xAE`）からも呼ばれており、状態 ID を表に積む経路（state block 系）である。

### 2. D3D9 の定数と vtable（外部一次資料で確認）

- `D3DRS_SCISSORTESTENABLE = 174 (0xAE)`（Microsoft `D3DRENDERSTATETYPE` / `d3d9types.h`）
- `D3DRS_MINTESSELLATIONLEVEL = 178 (0xB2)`
- `IDirect3DDevice9` vtable: index 57 = `SetRenderState`（バイトオフセット `0xE4`）、index 75 = `SetScissorRect`（`0x12C`）

→ **依頼文の前提「D3DRS_SCISSORTESTENABLE=178=0xB2」は誤り**。178 は tessellation の state で、scissor の有効化は 174。本裁定では 178 ではなく **174** を追跡した。

### 3. 実在する scissor 実装（全数 2 系統）

`+0xE4`（SetRenderState）を実際に呼ぶ UI 系サイトは次の 4 命令、`+0x12C`（SetScissorRect）は次の 2 命令のみ。

**(A) BSScissorNode::Render = 0x4A1710（vtable `0xA3FB54` slot31）**

```text
0x4A1711  mov esi,[0xB3F928]        ; renderer singleton
0x4A1717  mov eax,[esi+0x280]       ; D3D device
0x4A1722  mov ecx,[eax]             ; device vtable
0x4A1724  mov edx,[ecx+0xE4]        ; SetRenderState
0x4A172A  68 ae 00 00 00  push 0xAE ; 174 = SCISSORTESTENABLE
0x4A172F  50              push eax
0x4A1730  ff d2           call edx   ; SetRenderState(device,174,TRUE)
0x4A173A  8d 97 dc 00 00 00  lea edx,[edi+0xDC]   ; ★RECT は this+0xDC
0x4A1741  50              push eax
0x4A1742  8b 81 2c 01 00 00  mov eax,[ecx+0x12C] ; SetScissorRect
0x4A1748  ff d0           call eax   ; SetScissorRect(device,&this->rect)
0x4A1751  call 0x70AB40             ; NiNode 基底 slot31（子の描画）
0x4A1766  68 ae 00 00 00  push 0xAE / 0x4A1764 push 0 / call [edx+0xE4]  ; FALSE へ戻す
```

`0xA3FB54` slot31 は `NiNode`（vtable `0xA7E38C`）slot31 `0x70AB40` の上書きである（vtable 実読）。

**(B) BSScissorTriShape::Render = 0x4A1920（vtable `0xA3FC04`）**

```text
0x4A1950..0x4A198E  4 個の int（[esi+0xC0],[esi+0xC4],[esi+0xC8],[esi+0xCC]）を検査。
                    全 0 なら scissor しない。各軸とも「両端が 0 未満」または「両端が 1 超」の
                    ときだけ 174 を有効化（途中で画面に掛かる矩形では有効化しない）
0x4A199E  push 1 / 0x4A19A0 push 0xAE / 0x4A19A6 call [ecx+0xE4]
0x4A19B0  mov edx,[ecx+0x12C] / 0x4A19B6 push edi（edi=esi+0xC0）/ 0x4A19B8 call edx
0x4A19D9  push 0xAE / 0x4A19DF call [edx+0xE4]   ; FALSE へ戻す
```

RECT 書き込み関数（4 引数・`ret 0x10`）:

```text
0x4A17F0  mov [ecx+0xC0],a0 / mov [ecx+0xC4],a1 / mov [ecx+0xC8],a2 / mov [ecx+0xCC],a3
```

**`0x4A17F0` の E8 呼び出し元は 2 箇所のみ**（全 .text の E8 走査）: `0x58B79D` と `0x58F868`。`0x4A1920` / `0x4A1710` を直接 call する命令は 0 件（両者は vtable slot 経由）。

**残り 2 個の `push 0xAE`**（scissor 矩形を伴わない）: `0x7CB886`（`call 0x772CD0` で 174 FALSE。状態復元系）、`0x85834C`（前述 0x7E2370 の記述子組み立て）。UI テキスト経路ではない。

### 4. `clips` / `clipwindow` の実装（これが UI の唯一の矩形クリップ）

- 文字列 `"clips"` = `0xA6A508`、trait id **`0xFC8`**（登録 `0x58AA61: push 0xFC8` → `push 0xA6A508`）
- 文字列 `"clipwindow"` = `0xA6A4FC`、trait id **`0xFA4`**（登録 `0x58AA72: push 0xFA4` → `push 0xA6A4FC`）
- 実体値: `0x58A1C0`（XML 実体テーブル）で `push 1; push 0xA6AAD8("&false;")`（0x58A1CF）、`push 2; push 0xA6AAD0("&true;")`（0x58A1DD）。**`&true;` = 2、`&false;` = 1**。したがってコード中の `fcomp [0xA379B4]`（=2.0f）は「trait が true」の判定である。

**(4-1) `clips` → tile フラグ bit 0x200**

```text
0x58B3F2  cmp esi,0xFC8            ; trait setter 内
0x58B403  cmp eax,0x386 (902=image) / 0x58B413 cmp eax,0x385 (901=rect) / 0x58B423 cmp eax,0x387 (903=text)
0x58B42E  or dword ptr [edi+0x2C],0x200
```

同種のセットは `0x591A35`（TileImage 系）、`0x59297C`（TileText::slot2 内、0x592963 で 0xFC8 を fcomp してから）。

**(4-2) クリップ矩形の適用（2 経路、どちらも「clips を持つ tile 自身の形状」だけ）**

経路 B（祖先の `clipwindow` を使う = `Tile` 描画関数 `0x58E870` 内）:

```text
0x58F6B6  cmp [esi+0x24],0 / 0x58F6C0 test dword [esi+0x2C],0x200   ; 自身が clips か
0x58F6CD  mov edi,[esi+0x10]        ; 親から祖先方向へ
0x58F6DE..0x58F710  祖先の value リストから id 0xFA4 を探し、値 == 2.0 で確定
0x58F720..0x58F79A  その祖先の x/y/w/h を画面系グローバル [0xB06C4C]=640 / [0xB06C50]=480 で正規化
0x58F79E  mov eax,[esi+0x24] / lea edi,[eax+0xAC]   ; 自身の node の子（形状）配列
0x58F812..0x58F830  slot1 の型チェーンに 0xB352A4（=BSScissorTriShape）を含む子だけ選択
0x58F868  call 0x4A17F0            ; 子形状へ 4 int のクリップ矩形を設定
0x58F891  xor eax,0x200 / mov [esi+0x2C],eax        ; フラグを落とす
```

経路 A（親の矩形を使う = 関数 `0x58B670`）:

```text
0x58B680  mov ebp,[ecx+0x34]        ; 子 tile リスト
0x58B69E  cmp cx,0xFC8              ; 子の値リストに clips があるか
0x58B6BD  fld [0xA379B4] / fcomp    ; clips == 2.0 (true)
0x58B6DD..0x58B71F  子の node の形状配列を用意
0x58B79D  call 0x4A17F0             ; 親 tile の矩形を子の形状へ
```

**(4-3) 型 0xB352A4 = BSScissorTriShape**（`0x4A1830: mov eax,0xB352A4; ret`、vtable slot1）。`BSScissorNode` 側は `0x4A1610: mov eax,0xB3529C; ret`。

### 5. Tile クラス → シーンノード（矩形 clip を持つノードか）

```text
クラス     vtable      slot2（生成）  ノード生成（命令）                          node クラス
TileText   0xA6AEC4    0x592390      0x5926BC push 0xDC → 0x5926C1 malloc
                                      0x5926DC call 0x70B780(NiNode ctor)
                                      0x5926F3 mov [esi+0x24],eax                NiNode（0xDC）
TileRect   0xA69138    0x591DC0      0x5920C7 push 0xDC → 0x5920FD call 0x401F00(malloc)
                                      0x592115 call 0x70B780 / 0x59211E mov [esi+0x24],eax NiNode（0xDC）
TileMenu   0xA6AF14    0x591C20      0x591C21 call 0x591DC0（=TileRect::slot2 をそのまま使用）  NiNode
TileWindow 0xA6AF3C    0x592A70      0x592CFC push 0xEC → 0x592D32 call 0x401F00(malloc)
                                      0x592D4C call 0x4A15F0(BSScissorNode ctor)
                                      0x592D55 mov [esi+0x24],eax                BSScissorNode（0xEC）
```

Tile レイアウトの `+0x10`=親 / `+0x34`=子リスト / `+0x24`=シーンノードは既存台帳 `tmp/re/v612_obvr_compendium_crosscheck_ruling.md` の確定値と一致する（本裁定でも `0x58F6CD mov edi,[esi+0x10]`、`0x58B680 mov ebp,[ecx+0x34]`、`0x592D55 mov [esi+0x24],eax` を命令で確認）。

- `BSScissorNode` の RECT（`+0xDC..+0xE8` = 16 B）を書く命令は、**clone（`0x4A1650`、`0x4A16AD..0x4A16E1` で src+0xDC からコピー）以外に .text 内に存在しない**。`+0xDC..+0xE8` を dest にする命令の全走査、`lea reg,[reg+0xDC]` の全走査（唯一 = `0x4A173A` の Render 自身）、`add reg,0xDC` の全走査でも 0x4A/0x58-0x5A 帯にヒット無し。
- **`<menu>` は TileMenu → slot2 が TileRect 経由なので、メニュー根のノードは BSScissorNode ではなく NiNode**（`0x591C20: call 0x591DC0`）。

### 6. `book_menu.xml` の構造（データで確認）

- 最上位は 2 つのコンテナ: `<image name="book_background">`（`:31-276`、`<visible>` = `user0`）と `<image name="book_background_scroll">`（`:285-475`、`<visible>` = `user0 == false`）。`user0` は「false=scroll / true=book」。
- ブックモード側: `book_page_1_window` = **`<rect>`**（`:75`、x45/y45/w=`user4`/h600、`clips` 無し、`clipwindow` 無し）→ `book_page_1_pane` = `<rect>`（`:82`、height 指定なし、`clips` 無し）→ `book_page_1_text` = `<text>`（`:98`、y16、wrapwidth=`user4`、wraplimit 680、`clips` 無し）
- `book_page_2`（`:116`）/`book_page_2_pane`（`:123`、height = `child(book_page_2_text).height`）も同様に `clips`/`clipwindow` 無し。
- `book_menu.xml` 内の `<clips>` は **`:410`（book_scroll_pane）と `:430`（book_scroll_text）の 2 個だけ**、`<clipwindow>` は **`:335`（book_scroll_window）の 1 個だけ**。どれも `book_background_scroll`（スクロールモード）側で、ブックページ本文の祖先ではない。
- `book_menu.xml` に `<window>` 要素は **0 個**。

---

## 判定

```text
問い                                                          判定        根拠
1 0xB2(178) の push が D3D SetRenderState に届くか            NO          §1（実 push は 0x85871E の 1 個だけ。行き先 0x7E2370 は
                                                                         デバイス非接触の構造体組み立て）。かつ 178 は scissor ではない
2 SetScissorRect の実サイトはどこか                            2 系統     (A) 0x4A1748 rect=node+0xDC（BSScissorNode）
                                                                          (B) 0x4A19B8 rect=node+0xC0（BSScissorTriShape）
3 その scissor は何で駆動されるか                              clips+clipwindow  §4。clips(0xFC8) が bit0x200 を立て、
                                                                         clipwindow(0xFA4)==true の祖先矩形 or 親矩形を 0x4A17F0 で設定
4 ブックページ矩形(600px)が scissor rect に使われるか           NO          §4-2 の 2 経路はどちらも clips を持つ tile の形状のみ対象。
                                                                         ページ系 tile に clips は無い（§6）
5 ブックページ本文は 600px window で clip されるか              NO（はみ出す） clips も clipwindow も無く、祖先に window も無い。
                                                                         唯一の上限は本文エンジンの wraplimit 680
6 はみ出し量（設計座標）                                        96 px       window 底 45+600=645 / 本文上端 45+0+16=61 /
                                                                         本文上限 61+680=741 / 741-645=96
7 BSScissorNode の RECT は誰が書くか                            書く命令なし §5（clone 以外の writer 0 件）
```

- **答え: 原作はクリップしない。** テキストは 600px window を越えて下へ伸びる（最大 y=741、window 底 645 の 96px 下）。クリップしているのは「`clips`=true を持つ tile の形状」だけで（矩形は親 tile または `clipwindow`=true の祖先）、ブックページにはその条件が 1 つも無い。
- D3D scissor 自体は UI に存在する（0x4A1748 / 0x4A19B8）。したがって「UI は scissor を使わない」ではなく「**scissor はあるが、ブックページには適用されない**」が正確。
- `book_page_1_num`（y765）は本文上限 741 より 24px 下にあり、レイアウト上も「本文が 741 まで来る前提」と整合する。

## 陰性対照

1. **0xB2 の 10 個は push ではない**（§1 の表）: 4 個は `.text` 内でも `mov esi,imm32` の即値途中 3 個＋`call rel32` の途中 1 個。6 個は `.rdata`/`.bind` のデータ。→ 「10 個の push を分類する」という前提自体がバイト列一致の誤検出で、**分類すべき push は 0 個**。
2. **唯一の `push 178` は状態記述子**（0x85871E → 0x7E2370）: 0x7E2370 は `[esi]=state, word[esi+4], byte[esi+8], malloc(count*4)→[esi+0xC]` を書くだけで、`[reg+0xE4]` も import も呼ばない（0x7E2370..0x7E23F1 を命令で確認）。同型の呼び出しが 0xAC/0xAE でも使われている（0x8582FF, 0x85834C）＝ state 表の構築。
3. **「6a ae」6 個も push ではない**: 0x6D1D02 は `call 0x6ECB70` の rel32 途中、0x9BCF3C / 0x9BCF6C / 0x9BCFA4 / 0x9BCFEF / 0x9BD068 は `mov eax,0xAE6A??` の即値途中（0x9BCF3A: `b8 1c 6a ae 00` 等）。本物の `push 174` は `68 ae 00 00 00` の 6 個（0x4A172A, 0x4A1766, 0x4A19A0, 0x4A19D9, 0x7CB886, 0x85834C）。
4. **scissor サイトは vtable 呼び出しである証拠**: 直前に `mov eax,[esi+0x280]`（[0xB3F928]=renderer）、`mov ecx,[eax]`（device vtable）があり、`[ecx+0xE4]`/`[ecx+0x12C]` をロードして `call reg`。`+0xE4`=index57=SetRenderState、`+0x12C`=index75=SetScissorRect（外部一次資料）。174 を TRUE にした直後に RECT ポインタを渡す順序も一致。偶然の `+0x12C` 読みではない（同関数内で 174 の enable/disable に挟まれている）。
5. **`clips` の実効性**: `0x58B6BD`/`0x58F707` が `clips`/`clipwindow` を 2.0（=`&true;`）と比較し、`0x4A17F0` で形状に矩形を書き、`BSScissorTriShape::Render` が 174 を立てる。ブックページは `clips` を持たないので、この連鎖の入口（`test [esi+0x2C],0x200` = 0x58F6C0）で落ちる。

## 未確認

- `BSScissorNode::Render`（0x4A1710）が実行時に到達するか。RECT `+0xDC` を書く命令が clone 以外に無いため、到達するなら未初期化値で `SetScissorRect` することになる。到達経路（renderer が slot31 を呼ぶか）は未確認。ブックメニューは `<window>` を持たず根も NiNode なので、本問の結論には影響しない。
- テキストのグリフ形状が BSScissorTriShape か（`0x4A1780` の生成元は `0x574493` / `0x575547`（0x574xxx のビルダ。テキスト系と推定）と `0x5917CF` / `0x591FC6`（image/rect）。TileText からの直接 call は未追跡）。ただし `book_scroll_text` に `clips` が付いている事実から、テキスト側もクリップ対象になり得ることは示唆される（`[部分確定]`）。
- `wraplimit`（trait `0xFD5`、文字列 0xA6A2E4、登録 0x58AE5D）の 680 が本文高をどうクランプするかの算術（TileText::slot2 0x5923FB で読まれ `0x9828C0` で int 化される所までは確認、クランプ式は未追跡）。
- 実機・実行時観測は無し（静的のみ）。`BSScissorNode` の `+0xDC` への memcpy/rep movs 経由の書き込みは未排除（`lea/add` 形は 0 件）。

## 次

- 移植側: ブックページ本文に 600px の clip を入れない（原作準拠）。上限は wraplimit 680 とページ分割のみ。ページ 2 の pane height = 本文高のコピーもそのまま再現。
- スクロールモードのクリップを実装する場合は「clips=true の tile の形状に、clipwindow=true の祖先矩形（無ければ親矩形）を 0x4A17F0 相当で設定 → BSScissorTriShape 相当の描画で 174+SetScissorRect」の 2 段を再現する。
- 追加確認するなら: (1) `0x4A1710` の実行時到達（ブレークポイント）、(2) TileText の形状クラス（0x577C10 系からの 0x4A1780 呼び出し）、(3) `0x58B670` が呼ばれる文脈（親 tile の描画か更新か）。

## 引用（一次資料）

- 命令: 0x858718-0x85872A（push 178 と call 0x7E2370）／0x7E2370-0x7E23F1（記述子組み立て）／0x4A1710-0x4A1770（BSScissorNode Render）／0x4A17F0-0x4A1818（RECT setter）／0x4A1920-0x4A19E4（BSScissorTriShape Render）／0x4A1950-0x4A198E（[0,1] 判定）／0x58F6C0-0x58F891（clips→祖先 clipwindow→0x4A17F0）／0x58B644-0x58B79D（clipwindow bit0x100 / 親矩形クリップ）／0x58B3F2-0x58B435（clips→bit0x200）／0x58A1C0-0x58A1E6（&true;=2, &false;=1）／0x592D4C-0x592D55（window node）／0x5926BC-0x5926F3（text node）／0x592115-0x59211E（rect node）／0x591C20-0x591C21（menu slot2 → rect slot2）
- vtable: 0xA3FB54（BSScissorNode, slot31=0x4A1710）／0xA3FC04（BSScissorTriShape, slot1=0x4A1830 → 0xB352A4）／0xA7E38C（NiNode, slot31=0x70AB40）
- 文字列: 0xA6A508 "clips"／0xA6A4FC "clipwindow"／0xA6A2E4 "wraplimit"／0xA6AAD0 "&true;"／0xA6AAD8 "&false;"／0xA379B4=2.0f／0xB06C4C=640／0xB06C50=480
- XML: `menus/book_menu.xml:75,82,98,105,116,123,125,335,410,430`
- 外部: Microsoft `D3DRENDERSTATETYPE`（SCISSORTESTENABLE=174, MINTESSELLATIONLEVEL=178）、`IDirect3DDevice9` vtable（SetRenderState=57/+0xE4, SetScissorRect=75/+0x12C）

## 来歴

- 2026-12-13 起票（AP レーン・読み取り専用）。EXE 静的解析（capstone 線形掃引＋バイト走査＋PE 節マップ）と XML 実読のみ。実行・実機・台帳更新なし。
