id: v721
title: v721 — メニュー文字描画の正典（TileText 経路）（採番 v721 / 効くチケット: **t#227**・#217/#234）
claim: [Ghidra:不可] = instances 0。全根拠 capstone＋先行裁定。
status: confirmed
kind: 確定
targets: 0xFD5, 0xFAB, 0xFD4, 0xFD6, 0x576670, 0xFD1, 0x575B40, 0x588BD0, 0xFCA, 0x4028D0, 0xFA6, 0x575610
evidence: 確定(命令), 部分確定, 未確定
created: 2026-12-18
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。"}
  - {target: 0xA6AEC4, status: hypothesis, text: "- 先行: `v664`（`<text>` 既定色 = TileText vtable `0xA6AEC4` slot+4）、`v674`（ラベル直下の不透明塗り無し＝clipwindow）、`v679`（wrap 規則 `wrapwidth`=0xFD4/`wraplimit`=0xFD5/`wraplines`=0xFD6）、`v715`（数値 `<string>` の `%0.f`）、`v686`（button feedback）。"}
  - {target: 0x54, status: hypothesis, text: "- `m_localTranslate`（NiNode）の軸割り当て: **`+0x54`=x / `+0x58`=y（**奥行き＝ depth 専用**）/ `+0x5c`=z（**画面縦**）**（v785）。"}
  - {target: 0xFAB, status: hypothesis, text: "- **UI 平面は x-z、カメラは y 方向** → **z バッファ順 = 画面縦順**。`depth`(`0xFAB`) は順序に効かない（`-0.008×depth` は `+0x58`(y) にのみ入る。v778/v785）。"}
  - {target: 0x57E7C0, status: hypothesis, text: "- ortho 投影 `0x57E7C0`: `+0x54`(x)←投影 X、`+0x5c`(z)←投影 Y（±virtH/2 = `0x57E3F0`(+)/`0x57E390`(-) でクリップ）、`+0x58`(y)←depth×-0.008。"}
  - {target: 0xA6AEC4, status: hypothesis, text: "- **TileText vtable = `0xA6AEC4`（7 slot）**（`b07_vtable_index.md` L1542 と一致、v664）。"}
  - {target: 0x00, status: hypothesis, text: "| +0x00 | `0x0058FF30` | dtor/ctor 系 |"}
  - {target: 0x04, status: hypothesis, text: "| +0x04 | `0x00592250`（head `0x00591DC0`） | **既定色 getter**（v664: `FUN_00592250` = 既定 `RGB(117,59,33)`） |"}
  - {target: 0x08, status: hypothesis, text: "| +0x08 | **`0x00592390`（head `0x592390`）** | **render（本稿の主対象）** |"}
  - {target: 0x0C, status: hypothesis, text: "| +0x0C | `0x0058FE30`（head `0x0058FD90`） | — |"}
  - {target: 0x10, status: hypothesis, text: "| +0x10 | `0x0058FE40`（head `0x0058FD90`） | — |"}
  - {target: 0x14, status: hypothesis, text: "| +0x14 | `0x005922E0`（head `0x00591DC0`） | 色系（+0x04 と同 head） |"}
  - {target: 0x18, status: hypothesis, text: "| +0x18 | `0x00589D60` | — |"}
  - {target: 0x588BD0, status: hypothesis, text: "- 読取 trait（`0x588BD0` = GetFloat, `0x588C10` = GetString）:"}
  - {target: 0xFA1, status: hypothesis, text: "`0xFA1`(visible) / `0xFAC`(y) / `0xFD4`(wrapwidth) / `0xFD5`(wraplimit) / `0xFD6`(wraplines) / `0xFD1`(justify 系) / **`0xFD3`(font)** / `0xFD7` / `0xFD8` / `0xFCC`(red) / `0xFCD`(green) / `0xFCE`(blue) / `0xFA7`(alpha) / `0xFDE`(string) / `0xFAD`(x) / `0xFCB`(width) / `0xFCA`(height) / `0xFC8` / `0xFEF` / `0xFAB`。"}
  - {target: 0xFD, status: hypothesis, text: "- **trait 消費の 2 経路（canon 1 行, v790）**: trait の消費は **(a) C++ の即値読み**（本節の `push 0xFDx; call GetFloat` 形）と **(b) XML の名前解決**（`trait=\"name\"` → compile で id 化 → eval。`copy` `0x58C381` / `lt` `0x58C595`）の 2 経路がある。**即値 census の 0 は (a) の否定にすぎず、(b) を測るまで「consumer 無し」と言えない**。例: `pagecount`(0xFEF) は即値 reader 0 だが XML 3 site（`book_menu.xml:60/65/241`）で消費。詳細 `tmp/re/v790_trait_consumer_paths.md`。"}
  - {target: 00592425, status: hypothesis, text: "00592425  push 0xfd1 ; GetFloat(0xFD1) ; f2i -> [esp+0x2c]   ; justify 系（後段で使用）"}
  - {target: 0059243a, status: hypothesis, text: "0059243a  push 0xfd3 ; GetFloat(0xFD3)"}
  - {target: 0059244a, status: hypothesis, text: "0059244a  fld1 ; fcom st(1) ; ...                            ; 値と 1.0 を比較"}
  - {target: 0059246d, status: hypothesis, text: "0059246d  fsub qword [0xA2F928]                              ; - 1.0（1-based -> 0-based）"}
  - {target: 00592473, status: hypothesis, text: "00592473  call 0x9828c0 ; mov edi,eax                        ; idx = f2i(font - 1.0)"}
  - {target: 0059247a, status: hypothesis, text: "0059247a  call 0x576a30                                       ; フォント表/コンテキスト取得"}
  - {target: 0059247f, status: hypothesis, text: "0059247f  mov ebp, dword ptr [eax + edi*4]                   ; ★ font = table[idx]"}
  - {target: 0xFD3, status: hypothesis, text: "- → **`0xFD3` = XML `<font>` 番号（1-based）**、`table = 0x576A30()`、**`font = table[font-1]`**。`0xA2F928` = double `1.0` の減算。"}
  - {target: 0xFD1, status: hypothesis, text: "- **justify** = `0xFD1`（f2i して保持。描画時の x 整列に使う。詳細は §5）。"}
  - {target: 0x590580, status: hypothesis, text: "- render 末尾（L460-496）: `0x590580(node=..., esi, this+0x24)` で **テキストの描画ノードを構築**し、`0x6FF8A0(this+0x24, node)` へ渡す。`0x5929F8 mov byte ptr [eax+0x7C], 1` 等のフラグ。"}
  - {target: 0x590580, status: hypothesis, text: "- → TileText の描画は **`0x590580`（ノード構築, 呼び出し元=render のみ）→ `0x6FF8A0`（描画系）** の 2 段。"}
  - {target: 0xFDE, status: hypothesis, text: "- `<string>`（`0xFDE`）が**非空文字列**なら文字列を採用（`0x4028D0`）、**空/未設定**なら `GetFloat(0xFDE)` を **`sprintf(\"%0.f\")`**（fmt `0xA6B1A4`）。→ 数値は整数表示。"}
  - {target: 0xA6AEC4, status: hypothesis, text: "| TileText vtable / render slot | `0xA6AEC4` / slot+08 = `FUN_00592390` | `[確定(命令)]` §1 |"}
  - {target: 0xFD3, status: hypothesis, text: "| `<font>` 解決 | `0xFD3`（1-based）→ `fontTable[f2i(font-1)]`、`fontTable = 0x576A30()` | `[確定(命令)]` §2 |"}
  - {target: 0xFCC, status: hypothesis, text: "| 色 | `0xFCC/FCD/FCE`（rgb）＋ `0xFA7`（alpha）。既定色は slot+4 経由 `RGB(117,59,33)` | `[確定(命令)]` §1/§2、v664 |"}
  - {target: 0x590580, status: hypothesis, text: "| 描画順 | render = 背景/子 → 本タイル文字（`0x590580`→`0x6FF8A0`） | `[部分確定]` §3 |"}
  - {target: 0xFD1, status: hypothesis, text: "| justify（`0xFD1`）の実挙動 | 保持は確認。left/center/right の x 反映は未読 | `[未確定]` §5 |"}
  - {target: 0xFDE, status: hypothesis, text: "- **N1（文字を持たない tile）**: `<string>`（`0xFDE`）が空 → `GetString` が `\"\"` を返し **数値分岐（`GetFloat`→`%0.f`）** に落ちる（`0x59265C`）。→ 「文字が無い tile は何も描かない」ではなく **数値 0 を描く可能性**がある（数値 trait が無ければ `0`）。実機での空 tile の画素確認は `[未確定]`。§4/v715 追記。"}
  - {target: 0x588B80, status: hypothesis, text: "- 4 trait を **「存在チェック（`0x588B80`）→ 有れば GetFloat（`0x588BD0`）、無ければ `fldz`（=0.0）」** で読む: **v743/v746 注記: `0x588B80` は `cmp byte [slot+0x1a],0; jne →1` / `fvalue([slot+4])!=0 → 1` / else 0**。`[確定(命令)]` **v746 訂正（xOBSE 裏取り）: `slot+0x1A` = `bIsNum`（0=string / 1=number）**（`GameTiles.h:395`。`0x58CA06` SetFloat が 1、`0x58CA88` SetString が 0 を書く）。v743 の「明示設定（modified）」は誤り。"}
  - {target: 0xFCC, status: hypothesis, text: "- red（`0xFCC`）→ `[esp+0x40]`、green（`0xFCD`）→ `[esp+0x44]`、blue（`0xFCE`）→ `[esp+0x48]`、alpha（`0xFA7`）→ `[esp+0x18]`。"}
  - {target: 0x592553, status: hypothesis, text: "- 正規化: alpha は `fldz; fcom` で 0 と比較（`0x592553-55e`）、次いで `0xA3DDD8`（double。`fld qword [0xA3DDD8]`）で割る系（`0x59256E fdiv st(2)` 等）。RGB も `fucom` で同型に正規化（`0x592596`〜）。"}
  - {target: 0xA40098, status: hypothesis, text: "- → **未指定の rgb/alpha は 0.0 になる**（`fldz`）。`0xA40098` = 既定 alpha 候補（`0x592572` の else 枝）。"}
  - {target: 0x592250, status: hypothesis, text: "- **`v664`（`<text>` 既定色 `RGB(117,59,33)`）との整合は `[部分確定]`**: v664 の既定は TileText *オブジェクト*の初期色（slot+4 getter）側と解釈すれば、trait 未指定時に 0 になる本ブロックと矛盾しない。突合は次便（`0x592250` と本ブロックの優先順）。"}
  - {target: 0xFD1, status: hypothesis, text: "## 第三次 追補 A — justify（`0xFD1`）`[確定(命令)]`"}
  - {target: 005923f1, status: hypothesis, text: "005923f1 push 0xfd4 ; GetFloat ; f2i -> [esp+0x20]   ; wrapwidth"}
  - {target: 00592406, status: hypothesis, text: "00592406 push 0xfd5 ; GetFloat ; f2i -> [esp+0x30]   ; (wrap 2)"}
  - {target: 0059241b, status: hypothesis, text: "0059241b push 0xfd6 ; GetFloat ; f2i -> [esp+0x2c]   ; (wrap 3)"}
  - {target: 00592430, status: hypothesis, text: "00592430 push 0xfd1 ; GetFloat ; f2i -> [esp+0x38]   ; ★ justify"}
  - {target: 0xFD1, status: hypothesis, text: "（`0xFD1` の f2i は `0x592441 mov [esp+0x38], eax` に入る。※ `[esp+0x2c]` は 1 つ前の `0xFD6`。）"}
  - {target: 0x5926F6, status: hypothesis, text: "- 使用: `0x5926F6 mov eax,[esp+0x38]` → `0x5926FA push eax` → `0x592714 call 0x576670`（**text layout**）。→ **justify は layout `0x576670` の引数**。"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` の justify 分岐（生バイトを伴う実読）:"}
  - {target: 00576745, status: hypothesis, text: "00576745  mov  eax,[esp+0x88]     ; justify arg"}
  - {target: 00576751, status: hypothesis, text: "00576751  mov  dword ptr [esp+0x74], ebx   ; offset = 0（既定）"}
  - {target: 0057674e, status: hypothesis, text: "0057674e  cmp  eax, 4"}
  - {target: 00576755, status: hypothesis, text: "00576755  jne  0x576763"}
  - {target: 00576757, status: hypothesis, text: "00576757  mov  ecx,[esp+0x5c]     ; text width"}
  - {target: 0057675b, status: hypothesis, text: "0057675b  neg  ecx                ; ★ offset = -width（右）"}
  - {target: 0057675d, status: hypothesis, text: "0057675d  mov  [esp+0x74], ecx"}
  - {target: 00576763, status: hypothesis, text: "00576763  cmp  eax, 2"}
  - {target: 00576766, status: hypothesis, text: "00576766  jne  0x57677d"}
  - {target: 00576768, status: hypothesis, text: "00576768  ... call 0x573d20 ...   ; width"}
  - {target: 00576772, status: hypothesis, text: "00576772  cdq ; sub eax,edx ; sar eax,1 ; neg eax   ; ★ offset = -(width/2)（中央）"}
  - {target: 00576779, status: hypothesis, text: "00576779  mov  [esp+0x74], eax"}
  - {target: 0057677d, status: hypothesis, text: "0057677d  fild dword ptr [esp+0x74] ; fstp [esp+0x30]  ; x offset"}
  - {target: 0x74, status: hypothesis, text: "- **A-2（一行断定）**: **justify `0` = 左寄せ（x-offset 0＝無変換）**。`cmp eax,4`/`cmp eax,2` のいずれにも該当せず、既定 `[esp+0x74]=0` に落ちる。`[確定(命令)]`"}
  - {target: 0xFD1, status: hypothesis, text: "- 既定（`0xFD1` 不在）: `0x588BD0` が未宣言 trait を `fldz`(=0.0) で返す（v686）→ `f2i(0.0)=0` → **未指定も左寄せ**。`[部分確定]`（既定 0.0 は v686 reliant）"}
  - {target: 0x592430, status: hypothesis, text: "1. **変換型**: `0x592430 call 0x588BD0`（GetFloat）→ `0x592435 call 0x9828C0` → `0x592441 mov dword ptr [esp+0x38], eax`。`0x9828C0` の実体 = **`cvttsd2si eax, qword ptr [esp]`（生バイト `f2 0f 2c 04 24`）＝ double→int 切り捨て**（SSE 無効時フォールバック枝 `cmp [0xBAABE0],0; je 0x9828F6`）。生バイト: `0x592430 = e8 9b 67 ff ff` / `0x592435 = e8 86 04 3f 00` / `0x592441 = 89 44 24 38`。"}
  - {target: 0x588BD0, status: hypothesis, text: "- → **justify は GetFloat → cvttsd2si**。trait 不在時は `0x588BD0` が `fldz`(0.0) を返し → `cvttsd2si(0.0)=0` → スロットに **0 が入る（別途の 0 書込は無い）**。"}
  - {target: 0xFD1, status: hypothesis, text: "2. **第二コンシューマ**: `push 0xFD1`（`68 d1 0f 00 00`）は `.text` に **5 site**: `0x58AB4F`(FUN_0058a1c0) / `0x592425`(FUN_00592390) / `0x597D9B`(FUN_00597d00) / `0x5A9CE2`(FUN_005a9c40) / `0x5B16C0`(FUN_005b1660)。**テキスト描画（FUN_00592390）以外の 4 件は別用途**（`0x58Axxx` = trait 登録帯の疑い。他は別 tile/menu）。→ **text の justify 経路は FUN_00592390 → FUN_00576670 の 1 本**（他 4 件の意味は `[未確定]`）。"}
  - {target: 0x57674E, status: hypothesis, text: "3. **分岐の符号**: `0x57674E cmp eax,4 [83 f8 04]` → `0x576755 jne 0x576763 [75 0c]`、`0x576763 cmp eax,2 [83 f8 02]` → `0x576766 jne 0x57677D [75 15]`。→ **両方 `jne`（等値比較）で符号無関係**。→ **負値・5 以上も「4 でも 2 でもない」→ 既定（左, offset 0）**。"}
  - {target: 0x588BD0, status: hypothesis, text: "- A の `[部分確定]`（既定 0.0）は、cvttsd2si の truncation で 0 に落ちるため [確定(命令)] に昇格（`0x588BD0` の未宣言→`fldz` は v686 reliant）。"}
  - {target: 0xFD4, status: hypothesis, text: "## 第三次 追補 B（wrap `0xFD4`/`0xFD5`/`0xFD6`）— **途中（B-1 の型のみ）**`[確定(命令)]`"}
  - {target: 0xFD, status: hypothesis, text: "- 3 trait とも読み方は **`push 0xFDx; call 0x588BD0`（GetFloat）→ `call 0x9828C0`（cvttsd2si）→ int**。生バイト付きスタック配置:"}
  - {target: 0xFD4, status: hypothesis, text: "- `0xFD4` → `[esp+0x20]`（`0x5923F1-0x592402`、`89 44 24 20`）"}
  - {target: 0xFD5, status: hypothesis, text: "- `0xFD5` → `[esp+0x30]`（`0x592407-0x592417`、`89 44 24 30`）"}
  - {target: 0xFD6, status: hypothesis, text: "- `0xFD6` → `[esp+0x2c]`（`0x59241B-0x59242C`、`89 44 24 2c`）"}
  - {target: 0x57670E, status: hypothesis, text: "- `0x57670E call 0x575610`（**ret 0x14 = 5 args ＋ ecx**）: テキスト計量 **struct の ctor**。fields = `[+0]`=string（BSStringT, `0x4028D0`）/ `[+8]`/`[+0xc]`/`[+0x10]`=int（float 由来）/ `[+0x14]`=int / `[+0x18]`=0 / `[+0x1c]`=byte。生バイト: `00575693 ret 0x14 [c2 14 00]`、`00575666 mov [esi+8],eax [89 46 08]` 等。"}
  - {target: 0x576724, status: hypothesis, text: "- `0x576724 call 0x575B40`（**本体**、`sub esp,0x4d4`）: struct の **3 int を clamp** — `0x575B77 cmp [eax+8],ebx; jg 0x575B84; mov [eax+8], 0x7fffffff`（同型が `[eax+0xc]`= `0x575B84`、`[eax+0x14]`= `0x575B8C`）。→ **`<= 0` は `0x7FFFFFFF`（INT_MAX）＝無制限**。"}
  - {target: 0x575B40, status: hypothesis, text: "- `0x575B40` は他に `[ecx+8]==3 → [esp+0x40]=6`、`[eax+0x850]`（float）→ f2i、`[ebp]`=文字列/`[ebp+4]`=長さ（word）を読む。"}
  - {target: 0xFD4, status: hypothesis, text: "- **幅/行数/フラグの割当（未確定）**: v679 の `wrapwidth=0xFD4 / wraplimit=0xFD5 / wraplines=0xFD6` を踏襲しつつ、struct の `[+8]/[+0xc]/[+0x14]` との対応は **B-1 未完**（次便）。**B-2 へは進まない**。"}
  - {target: 0xc, status: hypothesis, text: "- B-1 の割当（幅 / 最大行 / フラグ or モード）＝ struct `[+8]/[+0xc]/[+0x14]` との対応。"}
  - {target: 0xFD1, status: hypothesis, text: "## 第三次 追補 A-5（`0xFD1` の他 4 site）— **A-4 の「別用途」を訂正**`[確定(命令)]`"}
  - {target: 0x58AB4F, status: hypothesis, text: "- `0x58AB4F`（`FUN_0058a1c0`）: `push 0xFD1; push 0xA6A48C; mov ecx,esi; call 0x58A0A0`。`0x58A0A0` = **trait 名登録 fn**（v353）。→ **`0xFD1` の名前を登録**するだけ（描画 consumer ではない）。"}
  - {target: 0x597D9B, status: hypothesis, text: "- `0x597D9B`（`FUN_00597d00`）/ `0x5A9CE2`（`FUN_005a9c40`）/ `0x5B16C0`（`FUN_005b1660`）: いずれも **`call 0x588BD0`（GetFloat 0xFD1）→ `call 0x9828C0`（f2i）の直後に `push 0xFD1; call 0x588BD0; fcomp dword ptr [0xA379B4]`（`0xA379B4` = float **2.0**）→ `jnp`**。→ **justify==2 を判定する別 consumer**。"}
  - {target: 0x58AB4F, status: hypothesis, text: "- **A-4 の「他 4 件は別用途」は誤り**。内訳 = **名前登録 1 件（`0x58AB4F`）＋ justify consumer 3 件（`0x597D9B`/`0x5A9CE2`/`0x5B16C0`、`==2.0` 判定）**。`[確定(命令)]`"}
  - {target: 0x575B77, status: hypothesis, text: "- **判定語の訂正**: `0x575B77`/`0x575B84`/`0x575B8C` の **clamp 自体は [確定(命令)]** だが、**「INT_MAX = 分割しない（無制限）」は consumer を読むまで [部分確定]**。**0 と負値が同じ INT_MAX に潰れる**点も含めて降格。"}
  - {target: 0x14, status: hypothesis, text: "- **`ret 0x14` の帰属（決着）**: `0x575610` の `ret 0x14`（生バイト `c2 14 00`、`0x575693`）は **スタック引数 5 個（20 B）の後始末**であり、struct サイズではない。ctor は caller 確保の `[esi]` に **+0x00 / +0x04 / +0x06 / +0x08 / +0x0c / +0x10 / +0x14 / +0x18 / +0x1c / +0x20 / +0x24** を書く（`0x575674 mov [esi+0x14],eax [89 46 14]` 等）。→ **`+0x14` は struct 内の正規フィールド**。**矛盾ではない**。"}
  - {target: 0x597DCC, status: hypothesis, text: "- 3 関数の `jnp` 飛び先（`0x597DCC`/`0x5A9D13`/`0x5B16F1`）はいずれも **`fldz; …; call 0x588D90; fsub qword ptr [0xA2FAA0]`** から始まり、子タイル `[esi+0x34]`/`[esi+0x28]` を参照し、**`push 0xFAB` → `0x58CEB0`(SetFloat)/`0x58CED0`(SetString)** で trait **`0xFAB`** を設定（`0x5A9D46 push 0xFCB`＝width も）。生バイト例 `0x597DCC d9 ee`（fldz）/ `0x597E05 push 0xFAB [68 ab 0f 00 00]`。"}
  - {target: 0x576670, status: hypothesis, text: "- 3 関数は **`0x576670` を呼ばない**（3 関数のバイト内に imm `0x576670` は出現しない）。"}
  - {target: 0xA379B0, status: hypothesis, text: "- 定数表 `0xA379B0` 周辺: `0xA379B0 = 0.0f`、**`0xA379B4 = 2.0f`**、他は非初期化。**`4.0f` 定数は近傍に無い**。"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-6-1**: `jnp`（==2）先は **中央寄せ計算ではなく `0xFAB`（＋`0xFCB`）の設定**。→ **`==2` は consumer ごとに別用途**。`[確定(命令)]`"}
  - {target: 0x576670, status: hypothesis, text: "- **A-6-2**: 3 関数は `0x576670` を**呼ばない**（自前実装）。`[確定(命令)]`"}
  - {target: 0x28, status: hypothesis, text: "- **A-6-4**: 3 関数の対象は **TileText 系**（`[esi+0x28/0x34]` の子タイルへ text trait を設定）。`[部分確定]`"}
  - {target: 0xFAB, status: hypothesis, text: "## 第三次 追補 A-7（`0xFAB` の正体）— **A-6 の「別用途」断定を撤回**`[部分確定]`"}
  - {target: 0xA2FAA0, status: hypothesis, text: "- `0xA2FAA0`（8 B）= **`00 00 00 00 00 00 e0 3f` = double `0.5`**。"}
  - {target: 0x588D90, status: hypothesis, text: "- `0x588D90` = **getter 補助**: `0x588D95 push 0xFAB; call 0x588BD0`（GetFloat 0xFAB）→ `fstp [esp+8]`。続けて `mov edi,[esi+0x10]` の木を **`[edx+0x18]==0xFA6`**（`0x588DCA cmp cx,0xfa6`）で走査。"}
  - {target: 0xFAB, status: hypothesis, text: "- `push 0xFAB` は **`FUN_0058a1c0` に存在しない**（= 0xFAB の名前登録は別箇所 or 未登録）。→ 名前 `[未確定]`。"}
  - {target: 0x588D90, status: hypothesis, text: "- `jnp` 先（A-6）の FPU 順: `fldz` → `call 0x588D90`（結果が st0）→ **`fsub qword ptr [0xA2FAA0]`（＝ `- 0.5`）** → 後段 `fsubr qword ptr [esp+0x18]`。→ **half-offset 系**。"}
  - {target: 00592390, status: hypothesis, text: "- render（`FUN_00592390`）は `0x59272A push 0xFAB` で `[edi+0x5c]`（layout 結果）を **0xFAB に設定**（`0x576670` の直後）。"}
  - {target: 0xA2FAA0, status: hypothesis, text: "- **A-7-2**: `0xA2FAA0` = **0.5**。`[確定(命令)]`"}
  - {target: 0x588D90, status: hypothesis, text: "- **A-7-3**: `0x588D90` = 0xFAB getter ＋ 0xFA6 木探索の補助。`[確定(命令)]`"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-7-1**: `0xFAB` の名前 = **[未確定]**（登録が見つからない）。"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-7-6**: `0xFAB` が x(`0xFAD`) に加算されるのか別枠か = **[未確定]**（consumer 未確定）。"}
  - {target: 0xFAB, status: hypothesis, text: "- → **A-6 の「中央寄せではなく別用途」断定を撤回**。`==2` 先は **0.5 減算を含む half-offset 計算 ＋ `0xFAB` 設定**で、**「同じ中央寄せの trait 経由実装」の可能性が残る**。**`0xFAB` の名前と consumer が決まるまで [未確定]**。"}
  - {target: 00576670, status: hypothesis, text: "- → **`==2→center` は text render 経路（`FUN_00576670`）で成立**。他 3 関数の `==2` は **`0xFAB` の意味が決まるまで [未確定]**（中央寄せの別実装 or 別用途）。t#227 の降格は維持。"}
  - {target: 0xFAB, status: hypothesis, text: "## 第三次 追補 A-8（`0xFAB` の正体・A-6 [未確定] の決着）`[確定(命令)]`／一部 `[部分確定]`"}
  - {target: 0x58CEB0, status: hypothesis, text: "- setter 同定: `0x58CEB0` = **SetFloat**（`mov eax,[esp+4]`=trait; `call 0x58B220`(trait 取得); `fld dword [esp+8]`(float 値)→`fstp`）。`0x58CED0` = **SetInt/Ptr**（`mov ecx,[esp+8]`(整数値)→`call 0x58CA50`）。生バイト `0x58CEB0 8b 44 24 04 / 0x58CEBE d9 44 24 08`。"}
  - {target: 0xFAB, status: hypothesis, text: "- `push 0xFAB`（`68 ab 0f 00 00`）は `.text` に **85 site**: 直後 `call 0x588BD0`(read)=**15**、直後 `call 0x58CEB0`(write)=**70**、その他 0（probe9 全列挙）。"}
  - {target: 0x59272A, status: hypothesis, text: "- **render の read**（`0x59272A`、`FUN_00592390`、layout `0x576670` 直後）:"}
  - {target: 00592714, status: hypothesis, text: "00592714 call 0x576670            ; layout → edi"}
  - {target: 0059271b, status: hypothesis, text: "0059271b mov ecx,[edi+0x54] ; mov [esi+0x44],ecx"}
  - {target: 00592721, status: hypothesis, text: "00592721 mov edx,[edi+0x58] ; mov [esi+0x48],edx"}
  - {target: 00592727, status: hypothesis, text: "00592727 mov eax,[edi+0x5c] ; mov [esi+0x4c],eax"}
  - {target: 0059272a, status: hypothesis, text: "0059272a push 0xfab ; mov ecx,esi ; call 0x588bd0 ; fmul qword [0xA68FD0] ; fstp [esp+0x3c]"}
  - {target: 0059276f, status: hypothesis, text: "...  0059276f mov [edi+0x5c],eax   (等: edi+0x54/58/5c へ書き戻し)"}
  - {target: 0xFAB, status: hypothesis, text: "→ **render は 0xFAB を読み、`×(double)0xA68FD0` してテキスト幾何（`edi+0x54/58/5c`）へ書き戻す**。`0xA68FD0`(8B)=`00 00 00 e0 4d 62 80 bf`=**double `-0.008`**。"}
  - {target: 0x588D90, status: hypothesis, text: "- `0x588D90`（`sub esp,8`）= **0xFAB 累積 getter**: `acc = this.0xFAB`（`0x588D95 push 0xFAB; call 0x588BD0`→`fstp [esp+8]`）→ 子リスト `[esi+0x10]` を `[edx+0x18]==0xFA6`（`0x588DCA cmp cx,0xfa6`）で探索。node 値 `==2.0`（`fcomp [0xA379B4]`）なら別枝、否なら `0x582160` 経由で `0xFAB` node を探し `acc` に加算（`0x588E33 fadd dword [esp+8]`）。`0x588E46 fld [esp+8]` で返す。 **v735 補正**: `[esi+0x10]` は**親**。`+0x10` 親鎖を遡り、各祖先の子リストを `locus(0xFA6)==2.0` でゲートして `depth(0xFAB)` を累積する。`[確定(命令)]`（詳細 `tmp/re/v735_depth_and_fields.md`）"}
  - {target: 0x589390, status: hypothesis, text: "- `0x589390` = **最深子タイル取得**（`ecx`→`[eax+0x10]` を子が尽きるまで下降、`ret`）。 **v735 訂正** `[確定(命令)(negative)]`: `+0x10` は**親**。子ではなく祖先鎖を「親の親が null」まで遡り、ルート直下の祖先を返す。呼称は「最深子」ではなく **locus 鎖末端**。"}
  - {target: 0x597DCC, status: hypothesis, text: "- 3 consumer の FPU 順（`0x597DCC`〜`0x597E0A`、生バイト付き）:"}
  - {target: 00597dcc, status: hypothesis, text: "00597dcc fldz ; fstp [esp+0x20]                       [d9 ee / dd 5c 24 20]"}
  - {target: 00597dd4, status: hypothesis, text: "00597dd4 call 0x588d90            ; X = acc(this)"}
  - {target: 00597dd9, status: hypothesis, text: "00597dd9 fsub qword [0xA2FAA0]                        [dc 25 a0 fa a2 00]  ; X - 0.5"}
  - {target: 00597de2, status: hypothesis, text: "00597de2 fstp qword [esp+0x18]                        [dd 5c 24 18]"}
  - {target: 00597de6, status: hypothesis, text: "00597de6 call 0x589390            ; -> 最深子"}
  - {target: 00597ded, status: hypothesis, text: "00597ded call 0x588d90            ; Y = acc(最深子)"}
  - {target: 00597df2, status: hypothesis, text: "00597df2 fsubr qword [esp+0x18]                       [dc 6c 24 18]  ; (X-0.5) - Y"}
  - {target: 00597e05, status: hypothesis, text: "00597e05 push 0xFAB ; call 0x58CEB0                   ; [esi+0x34].0xFAB = (X-0.5)-Y"}
  - {target: 00597e1b, status: hypothesis, text: "00597e1b push 0xFCB ; call 0x58CEB0                   ; width 設定（0xFAB の「後」）"}
  - {target: 0xFA6, status: hypothesis, text: "- `0xFA6` の名前: `FUN_0058a1c0` に `push 0xFA6` は無い → **[未確定]**（未登録）。`0xFA6` は `0x588D90` 内の `==2.0` ゲート付き内部マーカー。"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-8-1**: render は 0xFAB を読み `×(double)-0.008` してテキスト幾何へ書き戻す → **0xFAB は水平オフセット量（テキスト幾何が消費）**。`[確定(命令)]`（幾何の消費。x そのものかは [部分確定]） → **v735 で `[確定(命令)(negative)]` 撤回**: `0xFAB`=**depth**（v733 の名前確定）。書き込み先は `edi+0x58`（深度成分）であり水平オフセットではない。詳細 `tmp/re/v735_depth_and_fields.md`。"}
  - {target: 0x18, status: hypothesis, text: "- **A-8-2**: `fsubr`（`dc 6c 24 18`）= `st0 = [esp+0x18] - st0 = (X-0.5) - Y`。**`0.0-(X-0.5)` 型の反転ではない**。`[確定(命令)]`"}
  - {target: 0x34, status: hypothesis, text: "- **A-8-3**: store 先は **子タイル `[esi+0x34]`** の 0xFAB（setter 第1引数=0xFAB）。`[確定(命令)]`"}
  - {target: 0xFA6, status: hypothesis, text: "- **A-8-4**: `0xFA6` の名前 = **[未確定]**。"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-8-5**: 順序 = **0xFAB（`0x597E05`）→ 0xFCB（`0x597E1B`）**。`[確定(命令)]`"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-8 決着**: 3 consumer が 0xFAB に書く値は `(acc(this) - 0.5) - acc(最深子)`。**width / (width/2) を含まない**（`0.5` は定数、`fdiv`/`/2` 無し）。→ **「同じ中央寄せの trait 経由実装」は [確定負]**。3 consumer の `==2` 分岐は **`FUN_00576670` の half-width 中央寄せとは別機構（tile 連鎖のオフセット差）**。**A-6 の [未確定] はここで close**。`[部分確定]`（`0xFA6` の意味が未確定のため完全確定にはしない）。"}
  - {target: 00576670, status: hypothesis, text: "- port の `==2→center` は **text render 経路（`FUN_00576670`=`-(width/2)`）で成立**。他 3 consumer はオフセット差（幅を使わない）なので `setJustify(center)` と同一視しない。→ t#227 の `==2→center`（text 経路限定）を維持。`0xFAB` は port の layout 出力→描画の水平オフセットに相当。"}
  - {target: 0x575610, status: hypothesis, text: "## 第三次 追補 B-1a（`0x575610` ctor 全文）`[確定(命令)]`／型の一部 `[未確定]`"}
  - {target: 0x575610, status: hypothesis, text: "- 全 bytes `0x575610`〜`0x575693 ret 0x14`（probe11）。SEH プロローグ後 esp0 で **5 引数** = `[esp0+0x20]`(arg1)/`+0x24`(arg2)/`+0x28`(arg3)/`+0x2c`(arg4)/`+0x30`(arg5,byte)。"}
  - {target: 0x57563b, status: hypothesis, text: "- `[esi]`=0（`0x57563b mov [esi],edi`）"}
  - {target: 0x57563d, status: hypothesis, text: "- `[esi+4]`=0 word（`0x57563d 66 89 7e 04`）, `[esi+6]`=0 word（`0x575641 66 89 7e 06`）"}
  - {target: 0x575666, status: hypothesis, text: "- `[esi+8]`=arg1（`0x575666 89 46 08`）"}
  - {target: 0xc, status: hypothesis, text: "- `[esi+0xc]`=arg2（`0x57566d 89 4e 0c`）"}
  - {target: 0x10, status: hypothesis, text: "- `[esi+0x10]`=arg3（`0x575677 89 56 10`）"}
  - {target: 0x14, status: hypothesis, text: "- `[esi+0x14]`=arg4（`0x575674 89 46 14`）"}
  - {target: 0x18, status: hypothesis, text: "- `[esi+0x18]`=0（`0x57567a 89 7e 18`）"}
  - {target: 0x1c, status: hypothesis, text: "- `[esi+0x1c]`=arg5 byte（`0x57567d 88 4e 1c`）"}
  - {target: 0x20, status: hypothesis, text: "- `[esi+0x20]`=0（`0x57564f`）, `[esi+0x24]`=0（`0x575652`）"}
  - {target: 0x575655, status: hypothesis, text: "- 内部呼び出し `0x575655 call 0x4028d0`（arg0=`0xA2F7EC`, arg1=0, ecx=this）。`0x4028d0` = **BSStringT 風 assign**（`ecx`=dest、`ebp`=src を strlen、`[edi]`=buffer/`[edi+6]`=word len）。`0xA2F7EC`=`\"MemoryHeap::MemoryProblem\"`。→ this 先頭にデバッグ文字列を代入。"}
  - {target: 0x14, status: hypothesis, text: "- `ret 0x14`（`c2 14 00`, `0x575693`）= **5 引数の後始末**。"}
  - {target: 0xc, status: hypothesis, text: "- **引数→フィールド（直接）**: arg1→+8 / arg2→+0xc / arg3→+0x10 / arg4→+0x14 / arg5→+0x1c。**全て「そのままストア」＝演算なし**。`[確定(命令)]`"}
  - {target: 0x18, status: hypothesis, text: "- **定数/ゼロ**: +0 / +4(w) / +6(w) / +0x18 / +0x20 / +0x24 = 0。`[確定(命令)]`"}
  - {target: 0x30, status: hypothesis, text: "- **型**: arg5 = **byte**（`mov cl,[esp+0x30]; mov [esi+0x1c],cl`）＝フラグ/bool 系 `[部分確定]`。arg1〜arg4 = dword。**int か float ビットかは `0x575B40` の消費者で確定するまで [未確定]**。"}
  - {target: 0x14, status: hypothesis, text: "- **`+0x14` 帰属 = 決着**: ctor 範囲内の正規フィールド（`0x575674` で書き込み）。`ret 0x14` は引数後始末でサイズではない。`[確定(命令)]`"}
  - {target: 0x575B40, status: hypothesis, text: "- **派生フィールド**: 本 ctor 内に「引数を演算した」ストアは無い（arg は直接ストアのみ）。行高・累積幅などの派生は `0x575B40` 側。`[確定(命令)]`"}
  - {target: 0x575B40, status: hypothesis, text: "- arg1〜arg4 の型（int / float ビット）。→ `0x575B40` の clamp 消費者で確定。"}
  - {target: 0x588D90, status: hypothesis, text: "## 第三次 追補 A-9（`0x588D90` の累積対象）`[確定(命令)]`"}
  - {target: 0x588D90, status: hypothesis, text: "- `0x588D90`（0x100 B）は **幅系 trait の `push` を含まない**: `push 0xFCB` = no、`push 0xFCA` = no。`push 0xFAB` = YES のみ（`0x588D95`）。"}
  - {target: 0xFAB, status: hypothesis, text: "- 累積対象 = `acc = this.0xFAB` ＋ 子 node の `0xFAB`（`0xFA6` ゲート付き、`0x588E33 fadd dword [esp+8]` 系）。"}
  - {target: 0xFAB, status: hypothesis, text: "- **幅を累積しない**（幅 trait は読まない）。累積するのは **0xFAB（自身 ＋ 子 node の 0xFAB）**。`[確定(命令)]`"}
  - {target: 0xFA6, status: hypothesis, text: "- → A-8 の「width 項を含まない」は**命令木の上で確定**。A-6 の機構差判定は**維持**。**A-8 は [部分確定] のまま close**（`0xFA6` の意味は未確定だが、幅 trait 累積ではない）。"}
  - {target: 0xFAB, status: hypothesis, text: "- **C に C-0 を繰り越し**: `0xFAB` の最終 x 加算点（`0x6FF8A0` 内）。C-0 で加算が確認されても A-6 は再開しない（機構差は確定済み）。 **v735**: C-0 の表題を **「`0xFAB`(depth) の適用点」** に変更（水平 x 加算点ではない）。`[確定(命令)]`"}
  - {target: 0x575B40, status: hypothesis, text: "- clamp 3 サイト（`0x575B40`）、clamp 値 `mov edx,0x7fffffff`（`ba ff ff ff 7f`）:"}
  - {target: 0x575B77, status: hypothesis, text: "- `0x575B77 cmp dword ptr [eax+8], ebx(0) ; jg 0x575B84`（`39 58 08 / 7f 03`）"}
  - {target: 0x575B84, status: hypothesis, text: "- `0x575B84 cmp dword ptr [eax+0xc], ebx ; jg 0x575B8C`（`39 58 0c / 7f 03`）"}
  - {target: 0x575B8C, status: hypothesis, text: "- `0x575B8C cmp dword ptr [eax+0x14], ebx ; jg 0x575B94`（`39 58 14 / 7f 03`）"}
  - {target: 0x10, status: hypothesis, text: "- **clamp 外れ = `+0x10`**（`+8`/`+0xc`/`+0x14` の 3 本のみ clamp）。`+0x10` の使用: `0x5762D1 cmp dword ptr [ecx+0x10],0`（`83 79 10 00`）、`0x5763CD mov dword ptr [ebx+0x10],0`（`c7 43 10 00 00 00 00`）。**float 演算なし**。"}
  - {target: 0x18, status: hypothesis, text: "- clamp 通過後の演算: `add dword ptr [esp+0x18], eax`（`0x575F03`/`0x57618E`/`0x57623A`）等 **整数 add**。float mul/div なし。"}
  - {target: 0x1c, status: hypothesis, text: "- arg5 側（+0x1c）: `0x575CBA cmp cl, byte ptr [ebp+0x1c]`（`3a 4d 1c`）、`0x575EEF mov cl,[edx+0x1c]`、`0x576296 mov al,[eax+0x1c]` → **byte 読み書き**。"}
  - {target: 0xc, status: hypothesis, text: "- **arg1→+8 / arg2→+0xc / arg4→+0x14 = int**（clamp は `cmp dword`＋符号付き `jg`、演算は整数 add）。`[確定(命令)]`"}
  - {target: 0x10, status: hypothesis, text: "- **arg3→+0x10 = int（clamp 対象外）**。`cmp dword [..+0x10],0` と 0 クリアのみで float 演算なし → **[部分確定]**（int 系のモード/カウンタ）。`[確認: float の証拠なし]`"}
  - {target: 0x1c, status: hypothesis, text: "- **arg5→+0x1c = byte（bool/char）**（`cmp cl, byte [..+0x1c]`）。`[確定(命令)]`"}
  - {target: 0x10, status: hypothesis, text: "- clamp 外れの `+0x10` は `+0x1c`(byte) とは**別物**。→ **数値 dword 引数は 4 本（+8/+0xc/+0x10/+0x14）**。"}
  - {target: 0x10, status: hypothesis, text: "- arg3(+0x10) の意味（int のモード/カウンタ等）。→ B-1b で決定。"}
  - {target: 0x10, status: hypothesis, text: "## 第三次 追補 B-1b（引数供給元と `+0x10` 消費）`[確定(命令)]`／trait 割当は `[未確定]`"}
  - {target: 0x575610, status: hypothesis, text: "- `0x575610` ctor への push（`0x5766EE`〜`0x57670E`、命令順）:"}
  - {target: 005766ee, status: hypothesis, text: "005766ee mov ecx,[esp+0x8c]"}
  - {target: 005766fc, status: hypothesis, text: "005766fc mov ebp,[esp+0x78]"}
  - {target: 00576700, status: hypothesis, text: "00576700 push ecx                 ; 5th push = arg5 = [esp+0x8c]"}
  - {target: 00576701, status: hypothesis, text: "00576701 mov ecx,[ebp]            ; = *[esp+0x78]"}
  - {target: 00576704, status: hypothesis, text: "00576704 push eax                 ; 4th push = arg4 = eax = [esp+0x84](0→0x7fffffff)"}
  - {target: 00576705, status: hypothesis, text: "00576705 mov eax,[esi]            ; esi=[esp+0x7c]"}
  - {target: 00576707, status: hypothesis, text: "00576707 push edx                 ; 3rd push = arg3 = edx = [esp+0x80]"}
  - {target: 00576708, status: hypothesis, text: "00576708 push eax                 ; 2nd push = arg2 = *[esp+0x7c]"}
  - {target: 00576709, status: hypothesis, text: "00576709 push ecx                 ; 1st push = arg1 = *[esp+0x78]"}
  - {target: 0057670a, status: hypothesis, text: "0057670a lea ecx,[esp+0x50]       ; this"}
  - {target: 0057670e, status: hypothesis, text: "0057670e call 0x575610"}
  - {target: 0x78, status: hypothesis, text: "→ arg1=`*[esp+0x78]` / arg2=`*[esp+0x7c]` / arg3=`[esp+0x80]` / arg4=`eax`(`[esp+0x84]`) / arg5=`[esp+0x8c]`。"}
  - {target: 0x576670, status: hypothesis, text: "- 0→INT_MAX の既定化（`0x576670` 内）: `0x5766C6 mov dword [esi],0x7fffffff`（`esi=[esp+0x7c]` の指す値）/ `0x5766D7 mov eax,0x7fffffff`（`eax=[esp+0x84]`）。"}
  - {target: 0x5926E9, status: hypothesis, text: "- render からの push（`0x5926E9`〜`0x59270A`、命令順）: `push 1` / `push lea[esp+0x50]` / `push 0xa` / `push edx([esp+0x34])` / `push eax([esp+0x38])` / `push ebx(0)` / `push lea[esp+0x44]` / `push lea[esp+0x38]` / `push lea[esp+0x40]`。→ `0x576670` は **9 引数**。arg1/2/3 = **render ローカルへのポインタ**（`lea[esp+0x40]`/`[esp+0x38]`/`[esp+0x44]`）、arg4 = **定数 0**、arg5 = render ローカル値（`[esp+0x38]`）。"}
  - {target: 0x10, status: hypothesis, text: "- **`+0x10`/`+0x14` の消費者 = 行ウィンドウ**（`0x575B40` の行コピー/フィルタループ）:"}
  - {target: 005762d1, status: hypothesis, text: "005762d1 cmp dword ptr [ecx+0x10], 0        [83 79 10 00]"}
  - {target: 005762d5, status: hypothesis, text: "005762d5 je  0x576312                        ; first==0 → fast path"}
  - {target: 005762e5, status: hypothesis, text: "005762e5 cmp ecx, dword ptr [edx+0x10]      [3b 4a 10]"}
  - {target: 005762e8, status: hypothesis, text: "005762e8 jb  0x5762fc                        ; line < +0x10 → skip"}
  - {target: 005762ea, status: hypothesis, text: "005762ea cmp ecx, dword ptr [edx+0x14]      [3b 4a 14]"}
  - {target: 005762ed, status: hypothesis, text: "005762ed jae 0x5762fc                        ; line >= +0x14 → skip"}
  - {target: 005762ef, status: hypothesis, text: "005762ef mov dl,[eax+edi] ; mov [edi+ebp],dl ; copy"}
  - {target: 005762fc, status: hypothesis, text: "005762fc cmp byte ptr [eax+edi],0xa ; jne 0x576305"}
  - {target: 00576302, status: hypothesis, text: "00576302 add ecx,1                           ; line++ on '\\n'"}
  - {target: 00576305, status: hypothesis, text: "00576305 add eax,1 ; cmp eax,esi ; jb 0x5762e5"}
  - {target: 0x10, status: hypothesis, text: "→ `ecx` = 現在行（`\\n` で `add ecx,1`）。`+0x10 <= line < +0x14` の文字だけコピー。"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10` の 0 クリア文脈: `0x5763BD-0x5763D7` で構造体初期化（`mov [ebx+8],ecx; [ebx+0xc],edx; [ebx+0x10],0; [ebx+0x14],eax; [ebx+0x18],esi`）。"}
  - {target: 0x10, status: hypothesis, text: "- **`+0x10` = 行ウィンドウ開始（先頭行）/ `+0x14` = 行ウィンドウ終端（排他）**。`[確定(命令)]`（`cmp ecx,[edx+0x10]; jb` と `cmp ecx,[edx+0x14]; jae`）。"}
  - {target: 0x10, status: hypothesis, text: "- → **ユーザ仮説「+0x10=最大行数」は外れ**。+0x10 は**開始行**（0 が有効なので clamp 対象外）、+0x14 が**行上限**（0→INT_MAX）。既出 clamp（+0x14 のみ clamp）と整合。`[確定(命令)]`"}
  - {target: 0x576670, status: hypothesis, text: "- ctor arg4 = `0x576670` arg4 = **定数 0** → INT_MAX → `+0x14`（無制限）。`[確定(命令)]`"}
  - {target: 0x8c, status: hypothesis, text: "- ctor arg5 = `[esp+0x8c]`（render ローカル `[esp+0x34]`）→ `+0x1c` byte。`[確定(命令)]`"}
  - {target: 0xFD4, status: hypothesis, text: "- **wrap trait（`0xFD4`/`0xFD5`/`0xFD6`）の直接定数 push は無い**。ctor arg1/arg2/arg3 は render ローカル（`lea[esp+0x40]/[esp+0x38]/[esp+0x44]`）の値/ポインタ経由。→ **3 trait がどの ctor arg に載るかは render ローカルの供給元を辿るまで [未確定]**。"}
  - {target: 0xc, status: hypothesis, text: "- ctor arg1（→+8）/ arg2（→+0xc）/ arg3（→+0x10）の render ローカル供給元 = wrap 幅/その他の割当（render `[esp+0x38/0x40/0x44]` の書き込み元を辿る）。"}
  - {target: 0x10, status: hypothesis, text: "- `+0x10` の `0x5763CD` 0 クリアはコピー先初期化の位置づけ（`[部分確定]`）。"}
  - {target: 0x576670, status: hypothesis, text: "- **デリファレンス**（`0x576670` 内、生バイト付き）:"}
  - {target: 0x576699, status: hypothesis, text: "- `0x576699 mov eax,[esp+0x74]; 0x57669D mov eax,[eax]` → ポインタ引数を**デリファレンス**"}
  - {target: 0x5766FC, status: hypothesis, text: "- `0x5766FC mov ebp,[esp+0x78]; 0x576701 mov ecx,[ebp]` → ポインタ（**デリファレンス**）"}
  - {target: 0x5766BA, status: hypothesis, text: "- `0x5766BA mov esi,[esp+0x7c]; 0x5766BE cmp dword [esi],ebx; 0x5766C6 mov dword [esi],0x7fffffff` → ポインタ（**デリファレンス＋書込**）"}
  - {target: 0x5766F5, status: hypothesis, text: "- `0x5766F5 mov edx,[esp+0x80]` → **値**（そのまま push）"}
  - {target: 0x5766CC, status: hypothesis, text: "- `0x5766CC mov eax,[esp+0x84]; cmp eax,ebx` → **値**"}
  - {target: 0x5766EE, status: hypothesis, text: "- `0x5766EE mov ecx,[esp+0x8c]` → **値**"}
  - {target: 0x57600F, status: hypothesis, text: "- **+8 消費者**: `0x57600F sub ebx,eax` → `0x576019 cmp ebx, dword ptr [eax+8]`（`3b 58 08`）→ `jle 0x576226`。`ebx` は差（x 系）なので、**+8 は幅様の x 上限と比較**。"}
  - {target: 0x38, status: hypothesis, text: "- `[esp+0x38]` = `0xFD1`(justify)（`0x592441`）"}
  - {target: 0x34, status: hypothesis, text: "- `[esp+0x34]` = `0xFD7`（`0x59249A`）"}
  - {target: 0x40, status: hypothesis, text: "- `[esp+0x40]` = `0xFCD`（`0x5924E0`）"}
  - {target: 0x44, status: hypothesis, text: "- `[esp+0x44]` = `0xFCE`（`0x592504`）"}
  - {target: 0x576670, status: hypothesis, text: "- render が `0x576670` へ渡すのは上記 **3 ポインタ（`lea[esp+0x40]/[esp+0x38]/[esp+0x44]`）＋ 3 値（`[esp+0x34]`/`[esp+0x38]`/`0`）**。"}
  - {target: 0x20, status: hypothesis, text: "- `[esp+0x20]`(0xFD4) / `[esp+0x2c]`(0xFD6) / `[esp+0x30]`(0xFD5) は **`0x576670` の引数に載らない**。 → **[訂正(命令)(negative)] この行は下節「B-1b 残り3」で撤回**（pending push と pipelined store の積算漏れ。実際は arg2=0xFD4 / arg3=0xFD5 / arg5=0xFD6 で載る）。"}
  - {target: 0xFD4, status: hypothesis, text: "- **wrap 3 trait（`0xFD4`/`0xFD5`/`0xFD6`）は `0x576670` に「引数値としては」渡らない**。`[確定(命令)]`。 → **[訂正(命令)(negative)] この判定は下節「B-1b 残り3」で撤回**（0xFD4/0xFD5 はポインタ arg2/arg3、0xFD6 は値 arg5 で渡る）。"}
  - {target: 0x575610, status: hypothesis, text: "- **ctor `0x575610` の引数 ↔ 呼び出し元 render ローカルの 1:1**: `0x576670` の frame は内部 call（`0x4028d0` 等）の calling convention と push で esp が動くため、`[esp+0x7x]` の同定に ±4 の不確かさ。先に `0x4028d0` の ret 種別を確定すれば閉じる。"}
  - {target: 0xc, status: hypothesis, text: "- `+0xc` の消費者（`0x5763CA` はストアのみ確認）。"}
  - {target: 0x575B40, status: hypothesis, text: "- clamp 対象 struct（`0x575B40` の `[esp+0x4dc]`）の生成元と wrap の入口。"}
  - {target: 0x4028d0, status: hypothesis, text: "- **`0x4028d0` = `ret 8`（生バイト `c2 08 00`、`0x402944` 等）＝ stdcall**（2 引数を callee が後始末）。`0x5766B5` の呼び出し後に `add esp,8` が無いのはこのため。"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` の `[esp+0x7x/0x8x]` 読みを、`ret 8` を織り込んで **entry 相対（[esp0+4]=arg1）に正規化**:"}
  - {target: 0x576699, status: hypothesis, text: "- `0x576699 [esp+0x74]`（D=0x70）→ **arg1**（read→`mov eax,[eax]` デリファレンス）"}
  - {target: 0x5766FC, status: hypothesis, text: "- `0x5766FC [esp+0x78]`（D=0x70）→ **arg2**（read→`mov ecx,[ebp]` デリファレンス）"}
  - {target: 0x5766BA, status: hypothesis, text: "- `0x5766BA [esp+0x7C]`（D=0x70）→ **arg3**（read→`cmp dword [esi],ebx` デリファレンス）"}
  - {target: 0x5766E0, status: hypothesis, text: "- `0x5766E0/6E6 [esp+0x7C]`（D=0x70）→ **arg3 スロットへ書込**（`mov dword [esp+0x7C],ebx` / `,6`）＝ arg3 を上書き"}
  - {target: 0x5766F5, status: hypothesis, text: "- `0x5766F5 [esp+0x80]`（D=0x70）→ **arg4**（値）"}
  - {target: 0x5766CC, status: hypothesis, text: "- `0x5766CC [esp+0x84]`（D=0x70）→ **arg5**（値、0→0x7fffffff）"}
  - {target: 0x5766EE, status: hypothesis, text: "- `0x5766EE [esp+0x8C]`（D=0x70）→ **arg7**（値）"}
  - {target: 0x575B40, status: hypothesis, text: "- `0x575B40` ← `0x576724`（`0x576670` のみ、1 件）"}
  - {target: 0x575610, status: hypothesis, text: "- `0x575610` ← `0x57670E`（`0x576670` のみ、1 件）"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` ← `0x592714`（render のみ、1 件）"}
  - {target: 0x576670, status: hypothesis, text: "→ **render → 0x576670 → {0x575610, 0x575B40} の一直線**。"}
  - {target: 0x5766BE, status: hypothesis, text: "- **arg3 の INT_MAX 書込**（`0x5766BE cmp dword [*arg3],ebx; 0x5766C6 mov dword [*arg3],0x7fffffff`）。arg3 = render `lea[esp+0x44]`。"}
  - {target: 0x4028d0, status: hypothesis, text: "- **`0x4028d0` = stdcall（`ret 8`）**。`[確定(命令)]`"}
  - {target: 0x40, status: hypothesis, text: "- **「ポインタ経由」は [未確定]**: arg1/2/3 のポインタ先（= render の `lea[esp+0x40]/[esp+0x38]/[esp+0x44]` の指す先）が render の `0xFD4/0xFD5/0xFD6` スロットと一致するかは未照合。arg3 の INT_MAX 書込は wrap 系の既定化の可能性がある。 → **[訂正(命令)(negative)] 下節「B-1b 残り3」で arg2=0xFD4 / arg3=0xFD5 / arg5=0xFD6 に確定。**"}
  - {target: 0x592390, status: hypothesis, text: "- **render ローカル ↔ 670 引数の 1:1**: render の直線領域（`0x592390`〜`0x592710`）は stdcall 呼び出し（`ret N`）を含み、naive な esp 積算では同一スロット `[esp+0x34]` が書込時 N=-0xAC / 読出時 N=-0xF0 と 0x44 ずれる（未計上の call cleanup が存在）。→ **区間内の全 call の `ret N` を列挙**すれば閉じる。**一致すれば「非経由」は撤回**。"}
  - {target: 0xc, status: hypothesis, text: "- `+0xc` の消費者、`0x575B40` の clamp 対象 struct（`[esp+0x4dc]`）の生成元（`+8`/`+0xc`/`+0x14` は int。`+8` が x 差と比較される以上ポインタは矛盾）。"}
  - {target: 0x576670, status: hypothesis, text: "- **呼び出し規約**: `0x576670` = `ret 0x24`（`0x576A17 c2 24 00`）＝ stdcall **9 引数**。`0x4028D0` = `ret 8`（stdcall 2 引数）。render は `0x59270B mov ecx,ebp; 0x592714 call 0x576670`（`ecx`=`ebp`=font 表から取った font ポインタ＝this、9 引数はスタック）。"}
  - {target: 0x9be400, status: hypothesis, text: "- **670 引数の正規化**（entry `[esp+4]=arg1`。prologue `push -1/push 0x9be400/push fs:[0]/sub esp,0x50/push ebx/ebp/esi/edi/push cookie` ＝ D=0x70 で読み出し）:"}
  - {target: 0x74, status: hypothesis, text: "- arg1=`[esp+0x74]`（N=0x04）→ **ポインタ**（`mov eax,[eax]` デリファレンス）"}
  - {target: 0x78, status: hypothesis, text: "- arg2=`[esp+0x78]`（N=0x08）→ **ポインタ**（`mov ecx,[ebp]`）"}
  - {target: 0x7C, status: hypothesis, text: "- arg3=`[esp+0x7C]`（N=0x0C）→ **ポインタ**（`cmp [esi],ebx; mov [esi],0x7fffffff`）"}
  - {target: 0x80, status: hypothesis, text: "- arg4=`[esp+0x80]`（N=0x10）→ **値**"}
  - {target: 0x84, status: hypothesis, text: "- arg5=`[esp+0x84]`（N=0x14）→ **値**（0→0x7fffffff）"}
  - {target: 0x88, status: hypothesis, text: "- arg6=`[esp+0x88]`（N=0x18）→ **値**（`0x576745`/`0x576829` で使用）"}
  - {target: 0x8C, status: hypothesis, text: "- arg7=`[esp+0x8C]`（N=0x1C）→ **値**"}
  - {target: 0x5923E6, status: hypothesis, text: "- `0x5923E6 push 0xFD4` → `0x5923F1 call 0x588BD0` → `0x5923F6 call 0x9828C0`（eax=f2i(0xFD4)）→ `0x5923FB push 0xFD5` → `0x592402 mov dword [esp+0x20],eax`＝**0xFD4** を格納"}
  - {target: 0x5923FB, status: hypothesis, text: "- `0x5923FB push 0xFD5` → …`0x59240B f2i` → `0x592410 push 0xFD6` → `0x592417 mov [esp+0x30],eax`＝**0xFD5**"}
  - {target: 0x592410, status: hypothesis, text: "- `0x592410 push 0xFD6` → …`0x592420 f2i` → `0x592425 push 0xFD1` → `0x59242C mov [esp+0x2c],eax`＝**0xFD6**"}
  - {target: 0x592425, status: hypothesis, text: "- `0x592425 push 0xFD1` → …`0x592435 f2i` → `0x59243A push 0xFD3` → `0x592441 mov [esp+0x38],eax`＝**0xFD1**（justify）"}
  - {target: 0x592482, status: hypothesis, text: "- `0x592482 push 0xFD7` → …`0x59248E f2i` → `0x592493 push 0xFD8` → `0x59249A mov [esp+0x34],eax`＝**0xFD7**"}
  - {target: 0xFD3, status: hypothesis, text: "- （`0xFD3`=font は `0x592445` で GetFloat→`0x592473 f2i`→`edi`→`0x59247A call 0x576A30` で fontTable → `ebp`。局所ストアではない）"}
  - {target: 0x5926E5, status: hypothesis, text: "- **基準 B0 = `esp`@`0x5926E5`（pending push 0、D=0xB8）**。上の各ストアは push が 1 本 pending なので実アドレスは `[esp+raw] = B0-4+raw`:"}
  - {target: 0xFD4, status: hypothesis, text: "- 0xFD4 → **B0+0x1C** / 0xFD5 → **B0+0x2C** / 0xFD6 → **B0+0x28** / 0xFD1 → **B0+0x34** / 0xFD7 → **B0+0x30**"}
  - {target: 0x5926E9, status: hypothesis, text: "- **尾の 9 push（`0x5926E9`〜`0x59270A`）→ 670 引数**（stdcall 右→左、最後の push=arg1）。pending push 数を織り込んだ実アドレス:"}
  - {target: 0x50, status: hypothesis, text: "- arg9=`push 1` / arg8=`lea[esp+0x50]`@`0x5926EB`=**B0+0x4C** / arg7=`push 0xa`"}
  - {target: 0x34, status: hypothesis, text: "- arg6=`[esp+0x34]`@`0x5926E5`=**B0+0x34** = **0xFD1（justify, 値）**"}
  - {target: 0x38, status: hypothesis, text: "- arg5=`[esp+0x38]`@`0x5926F6`=**B0+0x28** = **0xFD6（値）**"}
  - {target: 0x44, status: hypothesis, text: "- arg3=`lea[esp+0x44]`@`0x5926FC`=**B0+0x2C** = **0xFD5（ポインタ）**"}
  - {target: 0x38, status: hypothesis, text: "- arg2=`lea[esp+0x38]`@`0x592701`=**B0+0x1C** = **0xFD4（ポインタ）**"}
  - {target: 0x40, status: hypothesis, text: "- arg1=`lea[esp+0x40]`@`0x592706`=**B0+0x20** = **BSString 一時**（`0x59263A`〜`0x592655` で `0x4028D0` assign、`<string>`=0xFDE）"}
  - {target: 0x575610, status: hypothesis, text: "- **670 → ctor `0x575610`（`0x57670E`）の実引数**: `arg1=*670arg2` / `arg2=*670arg3` / `arg3=670arg4` / `arg4=670arg5` / `arg5=670arg7`。ctor のフィールド割当（B-1a）と合成:"}
  - {target: 0xFD4, status: hypothesis, text: "- `+8`=*arg2=**0xFD4** / `+0xc`=*arg3=**0xFD5** / `+0x10`=arg4=**0** / `+0x14`=arg5=**0xFD6(0→INT_MAX)** / `+0x1c`(byte)=arg7=**0xa**"}
  - {target: 0x575B40, status: hypothesis, text: "- **670 → `0x575B40`（`0x576724`）の clamp 対象**: `0x576713 lea edx,[esp+0x3c]` = ctor オブジェクト（`0x57670A lea ecx,[esp+0x50]` と同一実体。ctor `ret 0x14` で esp が 0x14 戻るため一致）。`0x575B40` の `mov eax,[esp+0x4dc]` は entry 相対 `E+8`=**arg2**（arg1 ではない）。→ clamp は **ctor オブジェクトの `+8/+0xc/+0x14`** を読む。"}
  - {target: 0x575B40, status: hypothesis, text: "- **単一呼び出し元**（全 `e8` 走査）: `0x575B40`←`0x576724` / `0x575610`←`0x57670E` / `0x576670`←`0x592714`。一直線。"}
  - {target: 0xFD4, status: hypothesis, text: "- **wrap 3 trait は 670 に渡る**。`[確定(命令)]` — **0xFD4 → 670 arg2（ポインタ） / 0xFD5 → 670 arg3（ポインタ） / 0xFD6 → 670 arg5（値）**。"}
  - {target: 0xFD4, status: hypothesis, text: "- → 前節「B-1b 残り」「B-1b 残り2」の **「670 非経由」は [確定(命令)(negative)] として撤回**。原因は (a) pending push を差し引かない raw オフセット照合、(b) pipelined store の 1 オフセットずれ（`0xFD4` の格納先を `0xFD5` と取り違え）。trait 属性自体（`[esp+0x20]`=0xFD4 等）は当初の記述が正しかった。"}
  - {target: 0xFD4, status: hypothesis, text: "- **ctor フィールド**: `+8`=0xFD4 / `+0xc`=0xFD5 / `+0x14`=0xFD6 / `+0x10`=0（行ウィンドウ開始） / `+0x1c`=0xa。`[確定(命令)]`"}
  - {target: 0x576019, status: hypothesis, text: "- **+8 = x 差と比較される上限**（`0x576019 cmp ebx,[eax+8]`、`ebx`=x 差）＝ **0xFD4 がレイアウトの幅上限**。`[部分確定]`"}
  - {target: 0x14, status: hypothesis, text: "- **+0x14 = 行ウィンドウ終端、既定 0→INT_MAX** ＝ **0xFD6 が行数上限（wrap lines）**。`[確定(命令)]`"}
  - {target: 0x575B40, status: hypothesis, text: "- **clamp 対象 = ctor オブジェクト**（`0x575B40` の `[esp+0x4dc]`=arg2）。`[確定(命令)]`"}
  - {target: 0xc, status: hypothesis, text: "- **+8/+0xc/+0x14 は int**（ポインタでない）。`[確定(命令)]`（x 差比較・INT_MAX 代入）。"}
  - {target: 0xc, status: hypothesis, text: "- **+0xc（0xFD5）の消費者**の意味（clamp は確認済み、比較/用途は B-1d）。"}
  - {target: 0x4C, status: hypothesis, text: "- arg8（B0+0x4C）の実体、arg9（=1）の意味。"}
  - {target: 0xFD4, status: hypothesis, text: "- 0xFD4/0xFD5/0xFD6 の XML 名（wrap 系の内訳＝どれが wraplimit/wraplines/width か）。→ D か別便で name table を確認。"}
  - {target: 0x576670, status: hypothesis, text: "- **wrap は `0x576670`（レイアウト/計量）経由で ctor オブジェクトに載り、`0x575B40` が `+8`(0xFD4)/`+0xc`(0xFD5)/`+0x14`(0xFD6) を消費する**。port の適用点は「670 相当（計量）＋ 575B40 相当（行ウィンドウ/折返し）」の 2 関数。`+0x10`=行ウィンドウ開始、`+0x14`=行数上限。"}
  - {target: 0xFD4, status: hypothesis, text: "- **B-1b は完了**（「B-1b 残り3」で 1:1 確定。0xFD4=arg2(ptr) / 0xFD5=arg3(ptr) / 0xFD6=arg5(val) / 0xFD1=arg6(val)）。"}
  - {target: 0xc, status: hypothesis, text: "- **B-1d（次）**: `+0xc`（0xFD5）と `+8`（0xFD4）の消費者を `0x575B40` で読み、幅上限（0xFD4）と 0xFD5 の役割を断定。`+0x14`（0xFD6）= 行ウィンドウ終端は確定済み。"}
  - {target: 0xFAB, status: hypothesis, text: "- **C-0**（新規・繰り越し）: `0xFAB` の最終 x 加算点（`0x6FF8A0` 内）。加算が確認されても A-6 は再開しない。 **v735**: 表題を「`0xFAB`(depth) の適用点」へ変更（水平 x 加算点ではない）。`[確定(命令)]`"}
  - {target: 0xFD4, status: hypothesis, text: "- B（wrap `0xFD4`/`0xFD5`/`0xFD6`）、C（描画順 `0x590580`→`0x6FF8A0`）、D（フォント表 `0x576A30`）。"}
  - {target: 0x576670, status: hypothesis, text: "- B の手掛かり: `0x576670` 内 `0x57670E call 0x575610`（幅・行数引数）→ `0x576724 call 0x575B40`（分割後）。wrap trait は `[esp+0x20/0x30/0x2c]`（=0xFD4/0xFD5/0xFD6）として `0x576670` へ渡り、ctor `+8`/`+0xc`/`+0x14` に載る。"}
  - {target: 0xFD1, status: hypothesis, text: "- **justify（`0xFD1`）の実挙動**: `f2i(0xFD1)` を x 整列へどう反映するか（left=0/center=1/right=2 の仮説と、`0x9244A-465` の `fld1/fcom` 分岐の意味）。"}
  - {target: 0xFD4, status: hypothesis, text: "- **wrap の実装**: `0xFD4`(wrapwidth)/`0xFD5`(wraplimit)/`0xFD6`(wraplines) の適用順（v679 と突合）。"}
  - {target: 0x590580, status: hypothesis, text: "- **draw call 連鎖**: `0x590580`（ノード構築）と `0x6FF8A0`（描画）の内部、`TextRenderer` 側との対応。"}
  - {target: 00592390, status: hypothesis, text: "- **probe 計画**: `FUN_00592390` の L90-460（justify/wrap/色分岐の本体）を読む。`0x590580`/`0x6FF8A0` を単独逆アセンブル。`0x576A30`（フォント表）のエントリ数と各エントリ先頭（`v724` フォントテーブルと統合）。"}
  - {target: 0x5924C0, status: hypothesis, text: "### 事実（call 収支監査 `0x5924C0`〜`0x5926E5`、`ret` は実バイト）"}
  - {target: 0x588B80, status: hypothesis, text: "- `0x588B80`=`ret 4`(`c2 04 00`) / `0x588BD0`=`ret 4` / `0x588C10`=`ret 4` / `0x4028D0`=`ret 8`(`c2 08 00`): **push 数と一致、残余 0**。"}
  - {target: 0x402E30, status: hypothesis, text: "- `0x402E30`=`ret 0`(`c3`): push 2 + 直後 `add esp,0x10`。"}
  - {target: 0x401F00, status: hypothesis, text: "- `0x401F00`=`ret 0`(`c3`): push 1 + 直後 `add esp,4`。"}
  - {target: 0x57D7A0, status: hypothesis, text: "- `0x57D7A0` / `0x9828C0` / `0x576A30`=`ret 0`(`c3`): push 0（残余 0）。`0x70B780`=`ret 4`: push 1（残余 0）。"}
  - {target: 0xFD4, status: hypothesis, text: "- pipelined store の trait 割当（実バイトで再確認）: `push 0xFD4`→`[esp+0x20]`@`0x592402` / `push 0xFD5`→`[esp+0x30]`@`0x592417` / `push 0xFD6`→`[esp+0x2c]`@`0x59242C` / `push 0xFD1`→`[esp+0x38]`@`0x592441`。"}
  - {target: 0x5923F0, status: hypothesis, text: "- **store**（`0x5923F0`〜`0x592510`。区間内で esp は変動するが D を各命令で積算）:"}
  - {target: 0x592402, status: hypothesis, text: "| 0x592402 | 0x20 | 0xBC | −0x9C | E−0x9C | 0xFD4 |"}
  - {target: 0x592417, status: hypothesis, text: "| 0x592417 | 0x30 | 0xBC | −0x8C | E−0x8C | 0xFD5 |"}
  - {target: 0x59242C, status: hypothesis, text: "| 0x59242C | 0x2C | 0xBC | −0x90 | E−0x90 | 0xFD6 |"}
  - {target: 0x592441, status: hypothesis, text: "| 0x592441 | 0x38 | 0xBC | −0x84 | E−0x84 | 0xFD1 |"}
  - {target: 0x59249A, status: hypothesis, text: "| 0x59249A | 0x34 | 0xBC | −0x88 | E−0x88 | 0xFD7 |"}
  - {target: 0x5924E0, status: hypothesis, text: "| 0x5924E0 | 0x40 | 0xBC | −0x7C | E−0x7C | 0xFCD |"}
  - {target: 0x592504, status: hypothesis, text: "| 0x592504 | 0x44 | 0xBC | −0x78 | E−0x78 | 0xFCE |"}
  - {target: 0x5926E5, status: hypothesis, text: "- **tail**（`0x5926E5`〜`0x59270A`。`0x5926E9` 以降 push が 1 本ずつ増える）:"}
  - {target: 0x5926E5, status: hypothesis, text: "| 0x5926E5 | 0x34 | 0xB8 | −0x84 | E−0x84 | arg6 |"}
  - {target: 0x5926EB, status: hypothesis, text: "| 0x5926EB | 0x50 | 0xBC | −0x6C | E−0x6C | arg8 |"}
  - {target: 0x5926F6, status: hypothesis, text: "| 0x5926F6 | 0x38 | 0xC8 | −0x90 | E−0x90 | arg5 |"}
  - {target: 0x5926FC, status: hypothesis, text: "| 0x5926FC | 0x44 | 0xD0 | −0x8C | E−0x8C | arg3 |"}
  - {target: 0x592701, status: hypothesis, text: "| 0x592701 | 0x38 | 0xD4 | −0x9C | E−0x9C | arg2 |"}
  - {target: 0x592706, status: hypothesis, text: "| 0x592706 | 0x40 | 0xD8 | −0x98 | E−0x98 | arg1 |"}
  - {target: 0xFD4, status: hypothesis, text: "- **0xFD4 → arg2（ptr）** = `E−0x9C`"}
  - {target: 0xFD5, status: hypothesis, text: "- **0xFD5 → arg3（ptr）** = `E−0x8C`"}
  - {target: 0xFD6, status: hypothesis, text: "- **0xFD6 → arg5（val）** = `E−0x90`"}
  - {target: 0xFD1, status: hypothesis, text: "- **0xFD1 → arg6（val, justify）** = `E−0x84`"}
  - {target: 0x98, status: hypothesis, text: "- arg1=`E−0x98`（BSString 一時）/ arg4=0 / arg7=0xa / arg8=`E−0x6C` / arg9=1"}
  - {target: 0xFD7, status: hypothesis, text: "- **`0xFD7`（E−0x88）は 670 の引数に載らない**（tail の読む M に −0x88 が無い）。"}
  - {target: 0xFD1, status: hypothesis, text: "- **arg6 は 0xFD1（justify）であり 0xFD7 ではない**: justify の store は `E−0x84`、`0xFD7` の store は `E−0x88`。tail read `0x5926E5` は `E−0x84`。"}
  - {target: 0x592441, status: hypothesis, text: "- **−4 の正体**: store `0x592441`（D=0xBC, raw 0x38）と read `0x5926E5`（D=0xB8, raw 0x34）の間で D が 4 減る（cdecl の `add esp` 収支）。raw も 4 減るため絶対番地は同一 `E−0x84`。**±4 ずれではなく、D 変化を raw が相殺した正常**。"}
  - {target: 0x98, status: hypothesis, text: "- arg1 の絶対番地 `E−0x98` が `0x4028D0` の出力先（`0x592651 lea ecx,[esp+0x28]`、D=0xC0 → M=−0x98 → `E−0x98`）と**一致**。→ 絶対番地化は 4 ずれていない。arg1 が BSString と別番地になれば D 積算が誤っていたはず。"}
  - {target: 0x6C, status: hypothesis, text: "- arg8（`E−0x6C`）・arg9（=1）の実体/方向（B-1d 残り step 4/5）。"}
  - {target: 0xFD4, status: hypothesis, text: "- 0xFD4/0xFD5/0xFD6 の XML 名（wraplimit/wraplines/width の内訳）。"}
  - {target: 0xFD4, status: hypothesis, text: "- 変更なし。wrap/justify の引数対応は前ターン（0xFD4=arg2 / 0xFD5=arg3 / 0xFD6=arg5 / 0xFD1=arg6）で正しく、絶対番地監査で裏付けられた。"}
  - {target: 0xc, status: hypothesis, text: "## 第三次 追補 B-1d（`+0xc` 消費者・arg8/arg9）`[確定(命令)]`／一部 `[未確定]`"}
  - {target: 0xc, status: hypothesis, text: "- **`+0xc`(0xFD5) の全アクセス**（`0x575B40` 全走査）: `0x575B84 cmp [eax+0xc],0` / `0x575B89 mov [eax+0xc],INT_MAX`（clamp: `<=0→INT_MAX`）/ `0x5763CA mov [ebx+0xc],edx`（tail writeback）。**これ以外の `[reg+0xc]` 読みは 0 件**。ループカウンタ / x 累積 / 文字位置 / 添字との比較は **0 箇所**。"}
  - {target: 0x576738, status: hypothesis, text: "- **670 側の ctor 消費**: `0x576738 mov edx,[esp+0x44]`=`ctor+8` / `0x57673c mov eax,[esp+0x48]`=`ctor+0xc` → `0x576740 mov [ebp],edx` / `0x576743 mov [esi],eax`。670 prologue は `ebp=[esp+0x78]`=arg2 / `esi=[esp+0x7c]`=arg3（D=0x70、M=arg2=+8 / arg3=+0xc）。→ **`*arg2`(&0xFD4) に ctor+8、`*arg3`(&0xFD5) に ctor+0xc を書き戻す**。**0xFD4/0xFD5 はポインタ渡しの inout、0xFD6(arg5)/0xFD1(arg6) は値渡しで in**。"}
  - {target: 0x14, status: hypothesis, text: "- **`+0x14`(0xFD6) のカウンタ比較**: `0x5762e1 mov edx,[esp+0x1c]`(=ctor) → `0x5762e5 cmp ecx,[edx+0x10]`(start) / `0x5762ea cmp ecx,[edx+0x14]`(end)、`ecx`=行カウンタ（`0x576302 add ecx,1` は `[eax+edi]==0xa` のとき）。窓 `[+0x10,+0x14)` の範囲だけ文字をコピー。ただし `0x5762d1 cmp [ecx+0x10],0; 0x5762d5 je 0x576312` で **`+0x10`(start)==0 なら窓ループ自体を skip**。render は arg4=0（`0x5926fb push ebx`）→ **本番経路では窓ループは不実行**。"}
  - {target: 0x14, status: hypothesis, text: "- **`+0x14` のもう 1 読**: `0x575bfc mov eax,[edx+0x14]`（`edx=ctor`）→ `0x575c10 mov [esp+0x64],eax` に stash。後段消費は [未確定]。"}
  - {target: 0x6C, status: hypothesis, text: "- **arg8（render 局所 `E−0x6C`）**: BEFORE `0x5925ec fstp [esp+0x50]`（種を書く）→ `0x5926eb lea ecx,[esp+0x50]`（arg8=そのアドレス）。AFTER `0x592807 mov edx,[esp+0x4c]`（`M=−0x6C` で**読み戻し**）。670 内では arg8 を `0x5767be call 0x574200`（`push eax`=arg8）と `0x576972 call 0x573f10`（`push ecx`=arg8）へ転送。"}
  - {target: 0x57677d, status: hypothesis, text: "- **arg9（=1）**: `0x57677d cmp byte [esp+0x94],0`（`[esp+0x94]`=arg9、M=+0x24）→ `0x576797 je 0x5767af`。arg9≠0 のときだけ `0x576799`〜`0x5767ab`（`[edi+0x2c]`/`[edi+0x38]` を使う整列オフセット計算）を実行。"}
  - {target: 0xc, status: hypothesis, text: "- **`+0xc`(0xFD5) はループカウンタと比較されない** `[確定(命令)(negative)]`。唯一の読みは clamp（`0` との比較）で、値は tail で計算値に上書きされ、670 が `*arg3` へ書き戻す。→ **「分割で生成する行数の上限」は 575B40 では成立しない**（見立てと矛盾）。"}
  - {target: 0x14, status: hypothesis, text: "- **`+0x14` と `+0xc` は同義でない** `[確定(命令)]`: `+0x14` は窓コピーループの行カウンタ比較（start=`+0x10`、end=`+0x14`、排他）に使われる**行ウィンドウ終端**。`+0xc` はカウンタ比較に一切出ない **inout 出力**。役割の段が違う。"}
  - {target: 0xc, status: hypothesis, text: "- **`+0xc` は分割ループ上限ではない** `[確定(命令)(negative)]` → 上限到達時の挙動は該当なし。"}
  - {target: 0x5925ec, status: hypothesis, text: "- **arg8 = inout** `[確定(命令)]`（呼び出し前 seed `0x5925ec` ＋ 呼び出し後 read `0x592807`）。"}
  - {target: 0x57677d, status: hypothesis, text: "- **arg9 = bool** `[確定(命令)]`（`0x57677d cmp ...,0` ＋ `je`）。"}
  - {target: 0xFD4, status: hypothesis, text: "- **0xFD4/0xFD5 = inout（ポインタ書き戻し）、0xFD6/0xFD1 = in** `[確定(命令)]`。"}
  - {target: 0xc, status: hypothesis, text: "- `+0xc` がカウンタ比較されるなら clamp 以外の `[reg+0xc]` 読みが存在するはずだが、全走査で 0 件 → negative 成立。"}
  - {target: 0x6C, status: hypothesis, text: "- arg8 が pure-in なら呼び出し後 `E−0x6C` の読みが無いはずだが、`0x592807` に存在 → out 側（inout）成立。"}
  - {target: 0xFD7, status: hypothesis, text: "- **`0xFD7`（E−0x88）は 670 の tail 引数に載らない**（絶対番地で確認済み）。B-1d では追わない・持ち越し。"}
  - {target: 0xFD5, status: hypothesis, text: "- `0xFD5`(ctor+0xc) の計算値の意味（行数/高さ等）と `+0x14` stash（`[esp+0x64]`）の後段消費。名称（wraplimit 等）は D/deferred。"}
  - {target: 0x574200, status: hypothesis, text: "- `0x574200` / `0x573f10` が arg8 に何を書くか（inout の中身）。"}
  - {target: 0xFD4, status: hypothesis, text: "- **0xFD4=幅（inout）/ 0xFD5=出力メトリクス（inout, カウンタ上限ではない）/ 0xFD6=行ウィンドウ終端（in, start!=0 のときのみ）/ 0xFD1=justify（in）**。arg8=inout 位置/計測、arg9=bool。"}
  - {target: 0xFD5, status: hypothesis, text: "- 「0xFD5=行数上限」で port すると誤り。行数を制限するのは 0xFD6 の窓（開始行!=0 のとき）。"}
  - {target: 00592390, status: hypothesis, text: "- 命令: `FUN_00592390`（TileText render）、vtable `0xA6AEC4`、`0x588BD0`(GetFloat)/`0x588C10`(GetString)/`0x4028D0`(SetString)、`0x576A30`(font table)、`0x9828C0`(float→int)、`0x590580`(text node)、`0x6FF8A0`(draw)、fmt `0xA6B1A4`=`\"%0.f\"`、`0xA2F928`(double 1.0)。"}
  - {target: 0xFD3, status: hypothesis, text: "- メニュー文字は **`<font>`（1-based, `0xFD3`）→ `fontTable[font-1]`（`0x576A30()`）** で解決され、色は `0xFCC/FCD/FCE`＋`0xFA7`、`<string>` は文字列 or `%0.f`。描画は `0x590580`→`0x6FF8A0`。justify/wrap/描画順の本体は次便で確定する。"}
  - {target: 0xFAB, status: hypothesis, text: "- **A-8-1 の撤回** `[確定(命令)(negative)]`: 「`0xFAB`=水平オフセット」は誤り。`0xFAB`=**depth**（v733 で名前確定）。`0x59272A` ブロックが書くのは次の 3 欄:"}
  - {target: 0x54, status: hypothesis, text: "- `edi+0x54` = 座標 A（非深度。layout 既定 0）"}
  - {target: 0x58, status: hypothesis, text: "- `edi+0x58` = **`GetFloat(0xFAB) × -0.008`**（変換後深度）"}
  - {target: 0x5c, status: hypothesis, text: "- `edi+0x5c` = 座標 B（非深度。layout 既定 = 縦オフセット）"}
  - {target: 0x592739, status: hypothesis, text: "- 生バイト: `0x592739 fmul [0xA68FD0]` → `0x592755/764/76f` の 3 store。`0x576670` の既定は `0x5767db/7e6/7f8`。"}
  - {target: 0x57E8BD, status: hypothesis, text: "- **`-0.008` の単位** `[部分確定]`: depth を座標空間へ落とす固定スケール（depth 1 単位 = −0.008 座標単位）。8 site 共通（`0x57E8BD`/`0x57E9CC`/`0x57F743`/`0x584ABC`/`0x58F3AE`/`0x58F49D`/`0x5920C1`/`0x592739`）。**v744 訂正**: `0x57E7C0` の `0x57E8E3 fidiv [0xb06c50]` は **depth を割る式ではなく**、被除数は `0x57D7F0()`（aspect）の戻りで、結果は `+0x5c`（z）へ。`+1.0` は z の clamp 上下限。depth×-0.008 は `+0x58`（y）に直接入る（`0x57E8C3`→`0x57E958`）。→ **v735 の「fidiv は depth をクリップ z へ」を撤回**（詳細 `tmp/re/v744_e7c0_fidiv.md`）。"}
  - {target: 0x588D90, status: hypothesis, text: "- **locus 鎖** `[確定(命令)]`: `0x588D90` は `+0x10` 親鎖を遡り、各祖先の子リストを `locus(0xFA6)==2.0`（`0xA379B4`）でゲートして `depth(0xFAB)` を累積。`0x589390` は同じ親鎖をルート直下まで遡る **鎖末端**（最深子ではない）。"}
  - {target: 0x5763CA, status: hypothesis, text: "- **B-1d base** `[確定(命令)]`: `0x5763CA` の `ebx` = **ctor**（`+0` BSString 代入 `0x5763A6 call 0x4028D0`、`+8/+0xc/+0x10/+0x14/+0x18` の int 列）。arg3（`0xFD5`）は 1 dword なので構造体ではない。`0xFD4`/`0xFD5` は ctor 入口で clamp 正規化（`<=0→INT_MAX`）後、tail が計算値で上書きし、戻り後に `0x576740/0x576743` が *arg2/*arg3（render ローカル E−0x9C/E−0x8C）へ書き戻す。`0xFD5` は SetFloat されず render も E−0x8C を読まないため trait は入力のまま（実質 dead output）。詳細 `tmp/re/v737_wrap_stop_trim.md`。"}
  - {target: 0xFD4, status: hypothesis, text: "- 詳細・陰性対照・未確認は `tmp/re/v735_depth_and_fields.md`。B-2（`0xFD4` の分割ループ接続）には進んでいない。"}
  - {target: 0x59277D, status: hypothesis, text: "- **`0x59277D` の consumer**: `[esi+0x24]` = **`NiNode`**（vtable `0xA7E38C`、RTTI `.?AVNiNode@@`）。`vtable+0x84`（`0xA7E410`）= **`0x70AF00` = `NiNode::AttachChild(NiAVObject*, bool)`**。子配列 `+0xac` へ append するだけで、`+0x54/58/5c` を直接読まない。`[確定(命令)]`"}
  - {target: 0x54, status: hypothesis, text: "- **`+0x54/58/5c` = NiTransform translate x / y / z**（`0x708450`→`0x718A50`→`0x70FD10` 閉合で同定）。`[確定(命令)]`"}
  - {target: 0x58, status: hypothesis, text: "- **depth は `+0x58`（y）**: `0x57E7C0` の `+0x58` は `GetFloat(0xFAB)×-0.008`（`0x57E8BD`/`0x57E8C3`→`0x57E958`）。`+0x5c`（z）は入力 z から aspect 系列を引いた座標値。`+0x54` は入力 x のまま。render（`0x592390`）も同型（`+0x54`←`0xFAD` x / `+0x58`←depth / `+0x5c`←`fchs(0xFAC)`）。"}
  - {target: 0x57E8E3, status: hypothesis, text: "- **`0x57E8E3 fidiv [0xb06c50]` の帰属 = `[矛盾]`（v744 で決着）**: 被除数は **`0x57D7F0()`（aspect）の戻り**で **depth ではない**。結果は **`+0x5c`（z）**へ。→ **v735 の「fidiv は depth をクリップ z へ落とす」を撤回**。depth は `+0x58`（y）に直接入る。`[確定(命令)]`"}
  - {target: 0xb06c4c, status: hypothesis, text: "- **`0xb06c4c/50` = viewport 幅/高**（`0x4983AC/B2`←`0xb06c5c/64`、D3D テクスチャ生成へ渡る）。`0xFD7`(pagenum) は render ローカル `E−0x28` に退避され depth 非読 → 独立。`[確定(命令)]`"}
  - {target: 0x5c, status: hypothesis, text: "- **描画順 = z バッファ寄与 / ソートキー否定**。depth は translate.y で、`z`（`+0x5c`）とは別成分。**v746 追記**: `+0x5c` の供給元は「対象自身の前回 `+0x5c` − `aspect2/H×[esp+0x14]`」（`0x57E834`/`0x57E8ED`）で **layout 縦ベースラインと別の派生物**。depth(`+0x58`) の Δ は `−0.008×depth`（微小）で z バッファ深さキーとして不自然。→ **`depth`(0xFAB) は描画順に寄与しない（別軸視差）** `[部分確定]`（UI カメラ向き未読）。第 1 `fidiv`(÷W, `0x57E853`) の結果は `[esp+0x30]`/`[esp+0x20]` 上書きで **dead**。詳細 `tmp/re/v746_depth_order.md`。"}
  - {target: 0x5c, status: hypothesis, text: "- **v747 追記**: `+0x5c` は **入力駆動の累積** `z_new = clamp(z_old − (aspect2/H)·input2)`（`input2`=`0x403190(2)`=`[inputMgr+0x1b24]`。`0x403190` は **1 始まり getter**（`sub 1`×3）で `push 2`→`+0x1b24`。`+0x1b20..0x1b30`=current 入力軸、`+0x1b34..0x1b44`=previous。v748）。read 元は **tile の NiNode `[[tile+0x1c]+0x24]+0x5c`**（毎回読み直し）、`0x57E7C0` 呼び出し元 3 件。**クランプ付き・非単調**。→ 描画は tile の状態を毎フレーム書き換える（**純関数でない**）。`[部分確定]`"}
  - {target: 0x54, status: hypothesis, text: "- **v746（xOBSE）**: trait 名は xOBSE `GameTiles.{h,cpp}` と全一致。`+0x54/58/5c`=`NiObjects.h m_localTranslate //054` で裏取り。**`Value::+0x1A` = `bIsNum`（0=string/1=number）**（v743 の「modified」を訂正）。`vtable+0x84`=`0x70AF00` の名前 `AttachChild` は **xOBSE に無く裏取り不能**（v738 の RTTI/挙動由来 `[部分確定]` を維持）。"}
  - {target: 0xFD5, status: hypothesis, text: "## B 節（統合 2026-12-08: 引数対応・分割規則・行数上限・`0xFD5` 不活性）"}
  - {target: 0xFD5, status: hypothesis, text: "- 由来: v679（分割規則）／B-1b/残り4（引数↔絶対番地）／v736（B-2 適用点）／v737（B-3 停止/trim・`0xFD5` 初期化）。判定語は各項末尾に残す。"}
  - {target: 0x576670, status: hypothesis, text: "- `0x576670` = **`ret 0x24`（stdcall 9 引数）**。生バイト `0x576A17 c2 24 00`。呼び出し元は render のみ（`0x592714`）。"}
  - {target: 0xFD4, status: hypothesis, text: "- render 尾の 9 push → **arg2=`0xFD4`(ptr) / arg3=`0xFD5`(ptr) / arg4=0(窓開始) / arg5=`0xFD6`(val) / arg6=`0xFD1`(justify,val) / arg7=0xa / arg8=inout / arg9=1**。"}
  - {target: 0x575610, status: hypothesis, text: "- ctor `0x575610` フィールド: **`+8`=0xFD4 / `+0xc`=0xFD5 / `+0x14`=0xFD6 / `+0x10`=0 / `+0x1c`=0x0a**。"}
  - {target: 0xFD4, status: hypothesis, text: "- **絶対番地**（E=render entry）: `0xFD4`=E−0x9C（store `0x592402 89 44 24 20`）/ `0xFD5`=E−0x8C（store `0x592417 89 44 24 30`）/ `0xFD6`=E−0x90（store `0x59242C 89 44 24 2c`）/ `0xFD1`=E−0x84（store `0x592441 89 44 24 38`）/ `0xFD7`=E−0x88。"}
  - {target: 0x4028D0, status: hypothesis, text: "- `0x4028D0` = `ret 8`（stdcall 2 引数）。"}
  - {target: 0x576019, status: hypothesis, text: "- **閾値**: `0x576019 3b 58 08`（`cmp ebx,[eax+8]`=`0xFD4`）→ `0x57601C 0f 8e 04 02 00 00`（`jle 0x576226`）。**`幅 > 上限` のときだけ折る（排他）**。`jle` 側=`0x576226`＝分割しない（文字出力）。"}
  - {target: 0x20, status: hypothesis, text: "- **候補**: 空白 `0x20`（`0x575FE1 80 7c 24 12 20`）と `~ 0x7E`（`0x575FFB 80 7c 24 12 7e`）の 2 種のみ。位置は後勝ち（`0x576011 89 74 24 3c`）。"}
  - {target: 0x5760E7, status: hypothesis, text: "- **空白折返し**: 空白位置を改行文字で置換（`0x5760E7 8a 4c 24 33` / `0x5760EB 88 0c 07`）。`[確定(命令)]`"}
  - {target: 0x576075, status: hypothesis, text: "- **`~` 折返し**: `\"-\\n\"` を挿入（`0x576075 c6 45 01 0a` / `0x576079 c6 45 00 2d`）。`~` は非表示（`0x57622A 3c 7e` / `0x57622C 74 18`）、幅を戻す（`0x57600F 2b d8`）。`[確定(命令)]`"}
  - {target: 0x576176, status: hypothesis, text: "- **候補なし（語が長い）**: 文字分割で `-`＋改行を置く（`0x576176 c6 04 3e 0a` / `0x57617A c6 44 3e ff 2d`）。はみ出さない。`[確定(命令)]`"}
  - {target: 0x1c, status: hypothesis, text: "- **明示改行**: 改行文字=ctor+0x1c=`0x0a`（`0x575EEB 8b 54 24 1c` / `0x575EEF 8a 4a 1c` / `0x575EF2 3a c1`）。**幅判定より先**に処理（`0x575EFA`）、出力 `0x575F07 88 0c 3e`、行数+1 `0x575F5D 83 44 24 2c 01`。`[確定(命令)]`"}
  - {target: 0x09, status: hypothesis, text: "- **タブ `0x09`**: `0x575F6B 3c 09`、75px タブストップ（`0x575F6F b8 b5 81 4e 1b` / `0x575F82 6b db 4b`）、**候補外**（`0x576273` へ）。`[確定(命令)]`"}
  - {target: 0x0b, status: hypothesis, text: "- **VT `0x0b`**: `0x575EE3 3c 0b` でスキップ。`[確定(命令)]`"}
  - {target: 0x57625E, status: hypothesis, text: "- **停止**: `0x57625E 83 7c 24 5c 00`（上限 <=0 なら無視）→ `0x576265 8b 54 24 5c` → `0x576269 39 54 24 2c`（行数 vs 上限）→ `0x57626D 7e 04` → `0x576271 77 17`（`ja 0x57628A`）。**行数 > 上限（厳密超過・signed）かつ出力長 > 0** で停止。上限 slot = **E−1160**（`0x575C10 89 44 24 64` が ctor+0x14 を格納、`0x57625E` と同一）。"}
  - {target: 0x57628A, status: hypothesis, text: "- **trim**: `0x57628A 8a 0c 3e` → `0x576291 3a 48 1c`（改行判定）→ 逆走査 `0x5762A0 83 ee 01` / `0x5762A3 38 04 3e` / `0x5762A6 75 f8` → `0x5762B0 c6 04 3e 00`（改行位置を NUL）。バッファ=出力 `edi`。**最後の改行まで戻す**。"}
  - {target: 0x576271, status: hypothesis, text: "- **残テキスト破棄**: 停止は `0x576271 ja 0x57628A`→`0x5762C8`。前進 `0x576273`（`[esp+0x44]+1`）を踏まない。次ページなし。`[確定(命令)]`"}
  - {target: 0x575F5D, status: hypothesis, text: "- **行数増加点**: `0x575F5D`（明示,+1）/ `0x576088`（`~`,+2）/ `0x576129`（空白,+1）/ `0x5761DB`（文字分割,+1）。"}
  - {target: 0xc, status: hypothesis, text: "- **ctor+0xc** = trim 後高さ（`0x5762BD de e9` / `0x5762C4 89 44 24 24`）。行数ではない。"}
  - {target: 0xFD5, status: hypothesis, text: "### B-4 `0xFD5`（wraplimit）完全不活性 `[確定(命令)(negative)]`"}
  - {target: 0x575B40, status: hypothesis, text: "- `0x575B40` 内の `[+0xc]` は **`0x575B84 39 58 0c`（cmp）/ `0x575B89 89 50 0c`（mov INT_MAX）/ `0x5763CA 89 53 0c`（mov 高さ）の 3 件のみ**。**`mov reg,[...+0xc]` は 0 件**。"}
  - {target: 0x5763CA, status: hypothesis, text: "- **clamp は dead**: tail（`0x5763CA`、callee 内）が writeback（`0x576743`、戻り後）より先に ctor+0xc を高さで上書きする。clamp の INT_MAX はどこにも読まれない。"}
  - {target: 0x24, status: hypothesis, text: "- **`[esp+0x24]` の初期化** = `0x575BA9 d9 80 50 08 00 00`（`fld [font+0x38->+0x850]`）→ `0x575BC4 89 44 24 1c`。slot は `[esp+0x24]`@`0x575F37` と同一 **E−1216**（esp=E−1244 / E−1252、差 8）。**行高の累積初期値はフォント縦メトリクス**で、ctor+0xc ではない。`[確定(命令)]`"}
  - {target: 0x24, status: hypothesis, text: "- **比較なし**: `[esp+0x24]` は `cmp` に現れない。`0x575F51` の cmp は E−1212 の別 slot。`[確定(命令)(negative)]`"}
  - {target: 0xFD5, status: hypothesis, text: "- render は `0xFD5` を **SetFloat しない**（`push 0xFD5` は getter `0x5923FB` の 1 site のみ）。ただし **レーン D（v739）の機械列挙で E−0x8C の値 read = 2 件**を確認: `0x592822 8b 4c 24 2c`（0 判定→0 なら `0x7FFFFFFF`）と `0x592947 db 44 24 2c`（`fild`→`0x592951 push 0xFCA`→`0x592956 call 0x58CEB0`）。→ **0xFD5 スロット（layout 高さ）は 0xFCA へ消費される**。`[確定(命令)]`（「出力未消費」は否定） **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: 「`0xFD5` スロットが `0xFCA` へ消費される（無条件）」は**不正確**。`E−0x8C→0xFCA` は両分岐共通だが、`0xFD5` が `E−0x8C` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のみ**（同ファイル `:705-706` が正）。分岐 A の `E−0x8C` は `0x576743` が layout 高さで上書きする。"}
  - {target: 0x5926A4, status: hypothesis, text: "- **分岐（v740）**: `0x5926A4 cmp bl,[esp+0x17]` / `0x5926A8 jne 0x592784` と `0x5926AE call 0x576A30` / `0x5926B3 cmp bl,[eax+0x14]` / `0x5926B6 jne 0x592784`。**分岐 A（fallthrough `0x5926BC`、`[esp+0x17]==0 && fontflag==0`）= `0x576670` を呼ぶ** / **分岐 B（`0x592784`）= 呼ばない**。`[確定(命令)]`"}
  - {target: 0x8C, status: hypothesis, text: "- **分岐 A の E−0x8C**: `0x576743 mov [esi],eax`（*arg3=E−0x8C ← ctor+0xc）で **layout 高さ**に上書きされ、`0x59277F jmp 0x592933` で `0x592822`/`0x592909` を飛ばす。→ `0xFCA` ← layout 高さ。`[確定(命令)]`"}
  - {target: 0x8C, status: hypothesis, text: "- **分岐 B の E−0x8C**: `0x576670` を呼ばないので `f2i(0xFD5)`（`0x592417`）のまま。`0x592822`→`0x592834`（E−0x2C）→ `0x59283D`（0→INT_MAX）→ `0x592909 89 44 24 34`（E−0x8C ← E−0x2C 正規化値）。→ `0xFCA` ← **正規化 `f2i(0xFD5)`**。`[確定(命令)]`"}
  - {target: 0x592933, status: hypothesis, text: "- **tail（合流 `0x592933`/`0x592947`）**: **`0xFCB` ← `f2i(0xFD4)`**（`0x592933 fild [E−0x9C]`→`0x59293D push 0xFCB`）、**`0xFCA` ← E−0x8C**（`0x592947 fild [E−0x8C]`→`0x592951 push 0xFCA`）。trait 名（v733/`trait_names.tsv`）: **`0xFCB`=width / `0xFCA`=height / `0xFEF`=pagecount（`0x5928FE push 0xFEF`）**。両分岐共通で**ゲート無し**。`[確定(命令)]`"}
  - {target: 0xFD8, status: hypothesis, text: "- **分岐条件の意味（v741）**: `0xFD8` = **`ishtml`**（`0x58AB3E`）。`0x5924A3 fcomp [0xA2FAA8]`（=0.0）で `[esp+0x17] = (ishtml > 0)`。font 表 `+0x14` = byte フラグ（v724、init 0）。→ **分岐 B = 「ishtml>0 または fontflag!=0」＝計測せず宣言値採用**。`0x578C10` は **常に AL=1**（`0x578CBD ret 0x10`、`0x578CA8 mov al,1`）→ 早期終了は **死コード**（分岐 B は常に tail へ）。`[確定(命令)]`"}
  - {target: 0x8C, status: hypothesis, text: "- **正規化は非対称（v741）**: `E−0x8C`（height）の 0→INT_MAX は**分岐 B のみ**。`E−0x9C`（width）の <1→aspect 再計算（`0x592680`→`0x57D7A0`）は**分岐前**で両分岐。→ **分岐 B では `0xFD4` slot が `>=1` のとき生値のまま `0xFCB`（width）に入る**。`[確定(命令)]`"}
  - {target: 0x58CEB0, status: hypothesis, text: "- **`0x58CEB0` = SetFloat ラッパ**（trait,float / `ret 8`）。内部 `0x58CA00` は **clamp 無し**（min/max 比較なし）だが、**`fucompp` で既存値と比較し、差分時のみ `+0x1a` に modified フラグを立てる**（`0x58CA06 c6 46 1a 01`）。旧記述「既存値 read 無しの素の SetFloat」は `[確定(命令)(negative)]` 撤回。`[確定(命令)]`（clamp 無し）、`[部分確定]`（`+0x1a` 読み手は未特定）"}
  - {target: 0xFD7, status: hypothesis, text: "- `0xFD7`（pagenum）の consumer（t#227 持ち越し）。"}
  - {target: 0x18, status: hypothesis, text: "- `ctor+0x18`（結果長）の他経路 read（`0x576670` は `+0x18` を読まず、BSString ヘッダ経由の見込み）。"}
  - {target: 0xFD5, status: hypothesis, text: "- `E−140`（`0xFD5` の書き戻し先）の消費は **v739/v740 で閉止**（分岐 A=`0xFCA`←layout 高さ / 分岐 B=`0xFCA`←正規化 `f2i(0xFD5)`）。"}
  - {target: 0x9854C0, status: hypothesis, text: "- `0x9854C0`（trim のシフト）の引数順（dst/src/len）。"}
  - {target: 0x401E60, status: hypothesis, text: "- `0x401E60`（realloc）の第 2 引数がバイト数かの契約。"}
  - {target: 0xFD5, status: hypothesis, text: "- **`0xFD5`（wraplimit）は入力としては完全不活性**（値ロード 0・比較 0・clamp dead）。`0xFCA`/`0xFCB` の書込みは次のとおり（`0x592933`/`0x59293D`、`0x592947`/`0x592951`）。"}
  - {target: 0x576670, status: hypothesis, text: "- **通常経路（分岐 A、`0x576670` を呼ぶ）**: `0xFCA` ← **layout 高さ**（ctor+0xc の writeback `0x576743`）。`0xFD5` は不関与。"}
  - {target: 0xFCA, status: hypothesis, text: "- **layout スキップ経路（分岐 B）**: `0xFCA` ← **`f2i(0xFD5)`（0→INT_MAX）**。"}
  - {target: 0xFCB, status: hypothesis, text: "- `0xFCB` ← `f2i(0xFD4)`（両経路共通・無条件）。"}
  - {target: 0x8C, status: hypothesis, text: "- **正規化は非対称**: height（E−0x8C）の 0→INT_MAX は分岐 B のみ。width（E−0x9C）の <1→aspect（`0x592680`→`0x57D7A0`＝`0xb06c4c/0xb06c50×960`）は分岐前（両分岐）。"}
  - {target: 0xFD4, status: hypothesis, text: "- → **分岐 B では `0xFD4` slot が `>=1` のとき生値のまま `0xFCB`（width）に入る**（`0xFD4 < 1` のときは aspect 由来の幅スケール）。"}
  - {target: 0x58CEB0, status: hypothesis, text: "- **`0x58CEB0` 相当は差分時のみ modified を立てる**（`fucompp` 比較、clamp 無し）。"}
  - {target: 0xFD8, status: hypothesis, text: "- → **`wraplimit` が高さとして効くのは「layout をスキップする条件（ishtml>0 または fontflag!=0）のみ」**。port は `0xFD8`(ishtml) と font フラグの 2 条件を実装する。"}
  - {target: 0xFD6, status: hypothesis, text: "- **行数制御は `0xFD6`（wraplines）のハード停止と trim のみ**。超過時は最後の改行まで逆走査して NUL で切り、残テキストは破棄。省略記号なし。"}
  - {target: 0x576A30, status: hypothesis, text: "- **`0x576A30`（font 表）は範囲チェック無し（OOB）**（v724）。port は必ず境界を入れる。"}
値表: claims.tsv#39035-39443, targets.tsv

# v721 — メニュー文字描画の正典（TileText 経路）（採番 v721 / 効くチケット: **t#227**・#217/#234）

- 対象: `Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、image base `0x400000`）。
- 目的: TileText の描画経路の全容（`t#227`）— **フォント解決・justify の実挙動・描画順**。陰性対照: 文字を持たない tile。
- 先行: `v664`（`<text>` 既定色 = TileText vtable `0xA6AEC4` slot+4）、`v674`（ラベル直下の不透明塗り無し＝clipwindow）、`v679`（wrap 規則 `wrapwidth`=0xFD4/`wraplimit`=0xFD5/`wraplines`=0xFD6）、`v715`（数値 `<string>` の `%0.f`）、`v686`（button feedback）。
- 手法: capstone 5.0.7（`uv run --with capstone python`、probe `D:\re\v721_probe1.py`、EXIT=0、出力 `D:\re\out_v721_render.txt` = `FUN_00592390` の 1825 行線形逆アセンブル）。**読み取りのみ**。
- `[Ghidra:不可]` = instances 0。全根拠 capstone＋先行裁定。
- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。
- **本稿は第一版**（構造の確定分）。残りの site（justify 描画・wrap 実装・draw call 連鎖）は §5 の probe 計画で次便に厚くする。

---

## 座標系（canon・UI ノード共通）`[確定(アドレス)]`

- `m_localTranslate`（NiNode）の軸割り当て: **`+0x54`=x / `+0x58`=y（**奥行き＝ depth 専用**）/ `+0x5c`=z（**画面縦**）**（v785）。
- **UI 平面は x-z、カメラは y 方向** → **z バッファ順 = 画面縦順**。`depth`(`0xFAB`) は順序に効かない（`-0.008×depth` は `+0x58`(y) にのみ入る。v778/v785）。
- ortho 投影 `0x57E7C0`: `+0x54`(x)←投影 X、`+0x5c`(z)←投影 Y（±virtH/2 = `0x57E3F0`(+)/`0x57E390`(-) でクリップ）、`+0x58`(y)←depth×-0.008。
- → **port の座標変換はここに依存**（x-z 平面 + y=depth）。v735 以来の断片と整合。

---

## 事実

### 1. TileText クラスと vtable `[確定(命令)]`

- **TileText vtable = `0xA6AEC4`（7 slot）**（`b07_vtable_index.md` L1542 と一致、v664）。
- 実スロット（probe 実読）:

| slot | 実体 | 備考 |
|---|---|---|
| +0x00 | `0x0058FF30` | dtor/ctor 系 |
| +0x04 | `0x00592250`（head `0x00591DC0`） | **既定色 getter**（v664: `FUN_00592250` = 既定 `RGB(117,59,33)`） |
| +0x08 | **`0x00592390`（head `0x592390`）** | **render（本稿の主対象）** |
| +0x0C | `0x0058FE30`（head `0x0058FD90`） | — |
| +0x10 | `0x0058FE40`（head `0x0058FD90`） | — |
| +0x14 | `0x005922E0`（head `0x00591DC0`） | 色系（+0x04 と同 head） |
| +0x18 | `0x00589D60` | — |

### 2. render `FUN_00592390` が読む trait と font 解決 `[確定(命令)]`

`FUN_00592390(this=esi)` の先頭（`out_v721_render.txt` L1-90）:

- 読取 trait（`0x588BD0` = GetFloat, `0x588C10` = GetString）:
  `0xFA1`(visible) / `0xFAC`(y) / `0xFD4`(wrapwidth) / `0xFD5`(wraplimit) / `0xFD6`(wraplines) / `0xFD1`(justify 系) / **`0xFD3`(font)** / `0xFD7` / `0xFD8` / `0xFCC`(red) / `0xFCD`(green) / `0xFCE`(blue) / `0xFA7`(alpha) / `0xFDE`(string) / `0xFAD`(x) / `0xFCB`(width) / `0xFCA`(height) / `0xFC8` / `0xFEF` / `0xFAB`。
- **trait 消費の 2 経路（canon 1 行, v790）**: trait の消費は **(a) C++ の即値読み**（本節の `push 0xFDx; call GetFloat` 形）と **(b) XML の名前解決**（`trait="name"` → compile で id 化 → eval。`copy` `0x58C381` / `lt` `0x58C595`）の 2 経路がある。**即値 census の 0 は (a) の否定にすぎず、(b) を測るまで「consumer 無し」と言えない**。例: `pagecount`(0xFEF) は即値 reader 0 だが XML 3 site（`book_menu.xml:60/65/241`）で消費。詳細 `tmp/re/v790_trait_consumer_paths.md`。
- **font 解決**（L41-66）:
  ```
  00592425  push 0xfd1 ; GetFloat(0xFD1) ; f2i -> [esp+0x2c]   ; justify 系（後段で使用）
  0059243a  push 0xfd3 ; GetFloat(0xFD3)
  0059244a  fld1 ; fcom st(1) ; ...                            ; 値と 1.0 を比較
  0059246d  fsub qword [0xA2F928]                              ; - 1.0（1-based -> 0-based）
  00592473  call 0x9828c0 ; mov edi,eax                        ; idx = f2i(font - 1.0)
  0059247a  call 0x576a30                                       ; フォント表/コンテキスト取得
  0059247f  mov ebp, dword ptr [eax + edi*4]                   ; ★ font = table[idx]
  ```
  - → **`0xFD3` = XML `<font>` 番号（1-based）**、`table = 0x576A30()`、**`font = table[font-1]`**。`0xA2F928` = double `1.0` の減算。
- **justify** = `0xFD1`（f2i して保持。描画時の x 整列に使う。詳細は §5）。

### 3. 描画の出口 `[確定(命令)]`

- render 末尾（L460-496）: `0x590580(node=..., esi, this+0x24)` で **テキストの描画ノードを構築**し、`0x6FF8A0(this+0x24, node)` へ渡す。`0x5929F8 mov byte ptr [eax+0x7C], 1` 等のフラグ。
- → TileText の描画は **`0x590580`（ノード構築, 呼び出し元=render のみ）→ `0x6FF8A0`（描画系）** の 2 段。

### 4. 数値 `<string>` の整形（v715 の再掲）`[確定(命令)]`

- `<string>`（`0xFDE`）が**非空文字列**なら文字列を採用（`0x4028D0`）、**空/未設定**なら `GetFloat(0xFDE)` を **`sprintf("%0.f")`**（fmt `0xA6B1A4`）。→ 数値は整数表示。

---

## 判定

| 問い | 答え | 来歴 |
|---|---|---|
| TileText vtable / render slot | `0xA6AEC4` / slot+08 = `FUN_00592390` | `[確定(命令)]` §1 |
| `<font>` 解決 | `0xFD3`（1-based）→ `fontTable[f2i(font-1)]`、`fontTable = 0x576A30()` | `[確定(命令)]` §2 |
| 色 | `0xFCC/FCD/FCE`（rgb）＋ `0xFA7`（alpha）。既定色は slot+4 経由 `RGB(117,59,33)` | `[確定(命令)]` §1/§2、v664 |
| `<string>` 整形 | 非空=文字列、空=数値 `%0.f` | `[確定(命令)]` §4、v715 |
| 描画順 | render = 背景/子 → 本タイル文字（`0x590580`→`0x6FF8A0`） | `[部分確定]` §3 |
| justify（`0xFD1`）の実挙動 | 保持は確認。left/center/right の x 反映は未読 | `[未確定]` §5 |

---

## 陰性対照

- **N1（文字を持たない tile）**: `<string>`（`0xFDE`）が空 → `GetString` が `""` を返し **数値分岐（`GetFloat`→`%0.f`）** に落ちる（`0x59265C`）。→ 「文字が無い tile は何も描かない」ではなく **数値 0 を描く可能性**がある（数値 trait が無ければ `0`）。実機での空 tile の画素確認は `[未確定]`。§4/v715 追記。
- **N2（font 番号の範囲外）**: `table[f2i(font-1)]` は範囲検査を本稿で確認していない（`t#224` のフォント表節 U と接続）`[未確定]`。

---

## 追補（2026-12-08）— 色/alpha ブロック（`FUN_00592390` L82-165）`[確定(命令)]`

- 4 trait を **「存在チェック（`0x588B80`）→ 有れば GetFloat（`0x588BD0`）、無ければ `fldz`（=0.0）」** で読む: **v743/v746 注記: `0x588B80` は `cmp byte [slot+0x1a],0; jne →1` / `fvalue([slot+4])!=0 → 1` / else 0**。`[確定(命令)]` **v746 訂正（xOBSE 裏取り）: `slot+0x1A` = `bIsNum`（0=string / 1=number）**（`GameTiles.h:395`。`0x58CA06` SetFloat が 1、`0x58CA88` SetString が 0 を書く）。v743 の「明示設定（modified）」は誤り。
  - red（`0xFCC`）→ `[esp+0x40]`、green（`0xFCD`）→ `[esp+0x44]`、blue（`0xFCE`）→ `[esp+0x48]`、alpha（`0xFA7`）→ `[esp+0x18]`。
- 正規化: alpha は `fldz; fcom` で 0 と比較（`0x592553-55e`）、次いで `0xA3DDD8`（double。`fld qword [0xA3DDD8]`）で割る系（`0x59256E fdiv st(2)` 等）。RGB も `fucom` で同型に正規化（`0x592596`〜）。
- → **未指定の rgb/alpha は 0.0 になる**（`fldz`）。`0xA40098` = 既定 alpha 候補（`0x592572` の else 枝）。
- **`v664`（`<text>` 既定色 `RGB(117,59,33)`）との整合は `[部分確定]`**: v664 の既定は TileText *オブジェクト*の初期色（slot+4 getter）側と解釈すれば、trait 未指定時に 0 になる本ブロックと矛盾しない。突合は次便（`0x592250` と本ブロックの優先順）。

## 第三次 追補 A — justify（`0xFD1`）`[確定(命令)]`

### 事実
- 読み出しとスタック配置（`FUN_00592390` L15-48）:
  ```
  005923f1 push 0xfd4 ; GetFloat ; f2i -> [esp+0x20]   ; wrapwidth
  00592406 push 0xfd5 ; GetFloat ; f2i -> [esp+0x30]   ; (wrap 2)
  0059241b push 0xfd6 ; GetFloat ; f2i -> [esp+0x2c]   ; (wrap 3)
  00592430 push 0xfd1 ; GetFloat ; f2i -> [esp+0x38]   ; ★ justify
  ```
  （`0xFD1` の f2i は `0x592441 mov [esp+0x38], eax` に入る。※ `[esp+0x2c]` は 1 つ前の `0xFD6`。）
- 使用: `0x5926F6 mov eax,[esp+0x38]` → `0x5926FA push eax` → `0x592714 call 0x576670`（**text layout**）。→ **justify は layout `0x576670` の引数**。
- `0x576670` の justify 分岐（生バイトを伴う実読）:
  ```
  00576745  mov  eax,[esp+0x88]     ; justify arg
  00576751  mov  dword ptr [esp+0x74], ebx   ; offset = 0（既定）
  0057674e  cmp  eax, 4
  00576755  jne  0x576763
  00576757  mov  ecx,[esp+0x5c]     ; text width
  0057675b  neg  ecx                ; ★ offset = -width（右）
  0057675d  mov  [esp+0x74], ecx
  00576763  cmp  eax, 2
  00576766  jne  0x57677d
  00576768  ... call 0x573d20 ...   ; width
  00576772  cdq ; sub eax,edx ; sar eax,1 ; neg eax   ; ★ offset = -(width/2)（中央）
  00576779  mov  [esp+0x74], eax
  0057677d  fild dword ptr [esp+0x74] ; fstp [esp+0x30]  ; x offset
  ```

### 判定
- **A-2（一行断定）**: **justify `0` = 左寄せ（x-offset 0＝無変換）**。`cmp eax,4`/`cmp eax,2` のいずれにも該当せず、既定 `[esp+0x74]=0` に落ちる。`[確定(命令)]`
- **A-3（x 原点の数式）**: `x_text = x_rect + offset`、`offset = 0`(justify∉{2,4}) / `-(width/2)`(justify==2) / `-width`(justify==4)。`width` = 計測後の文字列幅。`[確定(命令)]`
- 既定（`0xFD1` 不在）: `0x588BD0` が未宣言 trait を `fldz`(=0.0) で返す（v686）→ `f2i(0.0)=0` → **未指定も左寄せ**。`[部分確定]`（既定 0.0 は v686 reliant）

### port 対応
- port の `label_widget`（toggle/slider 行）は justify left 固定（`race_sex_panel_instantiator.cpp:149`）＝ **justify 0 と一致**。center/right を使う要素（`race_template_*_value`・`stat_item_value` 等）は port では別 widget の `MenuTextComponent::setJustify` で再現する。→ **t#227 の残差（行ラベルの x）は offset 0 で確定**。A-3 の式は port の `label_widget` の x 計算にそのまま写せる（offset=0 の行は加算不要）。

### 未確定（A）
- justify enum の全値対応（`0`/`1` が同じ左か、`3` の挙動か）。本稿は `0`/`2`/`4` のみ確認。`[未確定]`

## 第三次 追補 A-4（補強）`[確定(命令)]`

### 事実
1. **変換型**: `0x592430 call 0x588BD0`（GetFloat）→ `0x592435 call 0x9828C0` → `0x592441 mov dword ptr [esp+0x38], eax`。`0x9828C0` の実体 = **`cvttsd2si eax, qword ptr [esp]`（生バイト `f2 0f 2c 04 24`）＝ double→int 切り捨て**（SSE 無効時フォールバック枝 `cmp [0xBAABE0],0; je 0x9828F6`）。生バイト: `0x592430 = e8 9b 67 ff ff` / `0x592435 = e8 86 04 3f 00` / `0x592441 = 89 44 24 38`。
   - → **justify は GetFloat → cvttsd2si**。trait 不在時は `0x588BD0` が `fldz`(0.0) を返し → `cvttsd2si(0.0)=0` → スロットに **0 が入る（別途の 0 書込は無い）**。
2. **第二コンシューマ**: `push 0xFD1`（`68 d1 0f 00 00`）は `.text` に **5 site**: `0x58AB4F`(FUN_0058a1c0) / `0x592425`(FUN_00592390) / `0x597D9B`(FUN_00597d00) / `0x5A9CE2`(FUN_005a9c40) / `0x5B16C0`(FUN_005b1660)。**テキスト描画（FUN_00592390）以外の 4 件は別用途**（`0x58Axxx` = trait 登録帯の疑い。他は別 tile/menu）。→ **text の justify 経路は FUN_00592390 → FUN_00576670 の 1 本**（他 4 件の意味は `[未確定]`）。
3. **分岐の符号**: `0x57674E cmp eax,4 [83 f8 04]` → `0x576755 jne 0x576763 [75 0c]`、`0x576763 cmp eax,2 [83 f8 02]` → `0x576766 jne 0x57677D [75 15]`。→ **両方 `jne`（等値比較）で符号無関係**。→ **負値・5 以上も「4 でも 2 でもない」→ 既定（左, offset 0）**。

### 判定
- A-2 補強: justify 0 = 左（既定枝）は **cvttsd2si 経由の 0** でも成立。`[確定(命令)]`
- A の `[部分確定]`（既定 0.0）は、cvttsd2si の truncation で 0 に落ちるため [確定(命令)] に昇格（`0x588BD0` の未宣言→`fldz` は v686 reliant）。
- **port 規則（text 経路）確定**: **`justify==2 → center / ==4 → right / それ以外（0,1,3,負,5+）→ left`**。`1`/`3` は左に縮退。`[確定(命令)]`

## 第三次 追補 B（wrap `0xFD4`/`0xFD5`/`0xFD6`）— **途中（B-1 の型のみ）**`[確定(命令)]`

### 事実（B-1）
- 3 trait とも読み方は **`push 0xFDx; call 0x588BD0`（GetFloat）→ `call 0x9828C0`（cvttsd2si）→ int**。生バイト付きスタック配置:
  - `0xFD4` → `[esp+0x20]`（`0x5923F1-0x592402`、`89 44 24 20`）
  - `0xFD5` → `[esp+0x30]`（`0x592407-0x592417`、`89 44 24 30`）
  - `0xFD6` → `[esp+0x2c]`（`0x59241B-0x59242C`、`89 44 24 2c`）
- レイアウト `FUN_00576670` の 2 段（B の手掛かり）:
  - `0x57670E call 0x575610`（**ret 0x14 = 5 args ＋ ecx**）: テキスト計量 **struct の ctor**。fields = `[+0]`=string（BSStringT, `0x4028D0`）/ `[+8]`/`[+0xc]`/`[+0x10]`=int（float 由来）/ `[+0x14]`=int / `[+0x18]`=0 / `[+0x1c]`=byte。生バイト: `00575693 ret 0x14 [c2 14 00]`、`00575666 mov [esi+8],eax [89 46 08]` 等。
  - `0x576724 call 0x575B40`（**本体**、`sub esp,0x4d4`）: struct の **3 int を clamp** — `0x575B77 cmp [eax+8],ebx; jg 0x575B84; mov [eax+8], 0x7fffffff`（同型が `[eax+0xc]`= `0x575B84`、`[eax+0x14]`= `0x575B8C`）。→ **`<= 0` は `0x7FFFFFFF`（INT_MAX）＝無制限**。
  - `0x575B40` は他に `[ecx+8]==3 → [esp+0x40]=6`、`[eax+0x850]`（float）→ f2i、`[ebp]`=文字列/`[ebp+4]`=長さ（word）を読む。

### 判定（B-1 途中）
- **型（確定）**: 3 trait は **float → int（`cvttsd2si` 切り捨て）**。`[確定(命令)]`
- **不在（=0）の意味（確定）**: 0 → clamp で **INT_MAX＝無制限**（＝分割しない方向）。`[確定(命令)]`
- **幅/行数/フラグの割当（未確定）**: v679 の `wrapwidth=0xFD4 / wraplimit=0xFD5 / wraplines=0xFD6` を踏襲しつつ、struct の `[+8]/[+0xc]/[+0x14]` との対応は **B-1 未完**（次便）。**B-2 へは進まない**。

### port 対応
- port の「幅超過で折返し」は、trait 不在（0 → 無制限）なら折返さない挙動と一致。適用点（B-2）と上限（B-3）は次便で t#227 に落とす。

### 未確定（B）
- B-1 の割当（幅 / 最大行 / フラグ or モード）＝ struct `[+8]/[+0xc]/[+0x14]` との対応。
- B-2（分割の実行アドレスと v679 のどの段か）、B-3（行数上限時の挙動）。

## 第三次 追補 A-5（`0xFD1` の他 4 site）— **A-4 の「別用途」を訂正**`[確定(命令)]`

### 事実
- `0x58AB4F`（`FUN_0058a1c0`）: `push 0xFD1; push 0xA6A48C; mov ecx,esi; call 0x58A0A0`。`0x58A0A0` = **trait 名登録 fn**（v353）。→ **`0xFD1` の名前を登録**するだけ（描画 consumer ではない）。
- `0x597D9B`（`FUN_00597d00`）/ `0x5A9CE2`（`FUN_005a9c40`）/ `0x5B16C0`（`FUN_005b1660`）: いずれも **`call 0x588BD0`（GetFloat 0xFD1）→ `call 0x9828C0`（f2i）の直後に `push 0xFD1; call 0x588BD0; fcomp dword ptr [0xA379B4]`（`0xA379B4` = float **2.0**）→ `jnp`**。→ **justify==2 を判定する別 consumer**。

### 判定
- **A-4 の「他 4 件は別用途」は誤り**。内訳 = **名前登録 1 件（`0x58AB4F`）＋ justify consumer 3 件（`0x597D9B`/`0x5A9CE2`/`0x5B16C0`、`==2.0` 判定）**。`[確定(命令)]`
- **「text 経路は 1 箇所」も誤り**。justify は `FUN_00592390`→`FUN_00576670` 以外に **3 関数**で読まれる。ただし確認できた意味は **`==2` 判定**のみ。`4`(right)/`1`/`3` の意味は他 3 関数では未確認（`4=right` は `FUN_00576670` が現時点で唯一）。`[部分確定]`
- → **t#227 の note を訂正**（別途 `add_note`）。

### port 対応
- port の `setJustify`（center/right/left）と、`==2`(center) が複数経路で一致。`1`/`3` の左縮退は text 経路（`FUN_00576670`）では成立。他 3 関数の `1`/`3` は未確認。

## 第三次 追補 B-1 訂正 `[部分確定]`

- **判定語の訂正**: `0x575B77`/`0x575B84`/`0x575B8C` の **clamp 自体は [確定(命令)]** だが、**「INT_MAX = 分割しない（無制限）」は consumer を読むまで [部分確定]**。**0 と負値が同じ INT_MAX に潰れる**点も含めて降格。
- **`ret 0x14` の帰属（決着）**: `0x575610` の `ret 0x14`（生バイト `c2 14 00`、`0x575693`）は **スタック引数 5 個（20 B）の後始末**であり、struct サイズではない。ctor は caller 確保の `[esi]` に **+0x00 / +0x04 / +0x06 / +0x08 / +0x0c / +0x10 / +0x14 / +0x18 / +0x1c / +0x20 / +0x24** を書く（`0x575674 mov [esi+0x14],eax [89 46 14]` 等）。→ **`+0x14` は struct 内の正規フィールド**。**矛盾ではない**。

## 第三次 追補 A-6（3 consumer の `jnp` 先）`[確定(命令)]`

### 事実
- 3 関数の `jnp` 飛び先（`0x597DCC`/`0x5A9D13`/`0x5B16F1`）はいずれも **`fldz; …; call 0x588D90; fsub qword ptr [0xA2FAA0]`** から始まり、子タイル `[esi+0x34]`/`[esi+0x28]` を参照し、**`push 0xFAB` → `0x58CEB0`(SetFloat)/`0x58CED0`(SetString)** で trait **`0xFAB`** を設定（`0x5A9D46 push 0xFCB`＝width も）。生バイト例 `0x597DCC d9 ee`（fldz）/ `0x597E05 push 0xFAB [68 ab 0f 00 00]`。
- 3 関数は **`0x576670` を呼ばない**（3 関数のバイト内に imm `0x576670` は出現しない）。
- 定数表 `0xA379B0` 周辺: `0xA379B0 = 0.0f`、**`0xA379B4 = 2.0f`**、他は非初期化。**`4.0f` 定数は近傍に無い**。

### 判定
- **A-6-1**: `jnp`（==2）先は **中央寄せ計算ではなく `0xFAB`（＋`0xFCB`）の設定**。→ **`==2` は consumer ごとに別用途**。`[確定(命令)]`
- **A-6-2**: 3 関数は `0x576670` を**呼ばない**（自前実装）。`[確定(命令)]`
- **A-6-3**: **`4=right` は `FUN_00576670` 専用**（3 関数に 4.0 比較なし）。`[確定(命令)]`
- **A-6-4**: 3 関数の対象は **TileText 系**（`[esi+0x28/0x34]` の子タイルへ text trait を設定）。`[部分確定]`

### port 対応
- → **`==2→center` は text render 経路（`FUN_00576670`）でのみ成立**、他 consumer では別用途。**t#227 の `==2→center` を [部分確定] に降格**（text 経路限定と明記）。`1`/`3` は text 経路で左縮退のまま。

## 第三次 追補 A-7（`0xFAB` の正体）— **A-6 の「別用途」断定を撤回**`[部分確定]`

### 事実
- `0xA2FAA0`（8 B）= **`00 00 00 00 00 00 e0 3f` = double `0.5`**。
- `0x588D90` = **getter 補助**: `0x588D95 push 0xFAB; call 0x588BD0`（GetFloat 0xFAB）→ `fstp [esp+8]`。続けて `mov edi,[esi+0x10]` の木を **`[edx+0x18]==0xFA6`**（`0x588DCA cmp cx,0xfa6`）で走査。
- `push 0xFAB` は **`FUN_0058a1c0` に存在しない**（= 0xFAB の名前登録は別箇所 or 未登録）。→ 名前 `[未確定]`。
- `jnp` 先（A-6）の FPU 順: `fldz` → `call 0x588D90`（結果が st0）→ **`fsub qword ptr [0xA2FAA0]`（＝ `- 0.5`）** → 後段 `fsubr qword ptr [esp+0x18]`。→ **half-offset 系**。
- render（`FUN_00592390`）は `0x59272A push 0xFAB` で `[edi+0x5c]`（layout 結果）を **0xFAB に設定**（`0x576670` の直後）。

### 判定
- **A-7-2**: `0xA2FAA0` = **0.5**。`[確定(命令)]`
- **A-7-3**: `0x588D90` = 0xFAB getter ＋ 0xFA6 木探索の補助。`[確定(命令)]`
- **A-7-1**: `0xFAB` の名前 = **[未確定]**（登録が見つからない）。
- **A-7-6**: `0xFAB` が x(`0xFAD`) に加算されるのか別枠か = **[未確定]**（consumer 未確定）。
- → **A-6 の「中央寄せではなく別用途」断定を撤回**。`==2` 先は **0.5 減算を含む half-offset 計算 ＋ `0xFAB` 設定**で、**「同じ中央寄せの trait 経由実装」の可能性が残る**。**`0xFAB` の名前と consumer が決まるまで [未確定]**。

### port 対応
- → **`==2→center` は text render 経路（`FUN_00576670`）で成立**。他 3 関数の `==2` は **`0xFAB` の意味が決まるまで [未確定]**（中央寄せの別実装 or 別用途）。t#227 の降格は維持。

## 第三次 追補 A-8（`0xFAB` の正体・A-6 [未確定] の決着）`[確定(命令)]`／一部 `[部分確定]`

### 事実
- setter 同定: `0x58CEB0` = **SetFloat**（`mov eax,[esp+4]`=trait; `call 0x58B220`(trait 取得); `fld dword [esp+8]`(float 値)→`fstp`）。`0x58CED0` = **SetInt/Ptr**（`mov ecx,[esp+8]`(整数値)→`call 0x58CA50`）。生バイト `0x58CEB0 8b 44 24 04 / 0x58CEBE d9 44 24 08`。
- `push 0xFAB`（`68 ab 0f 00 00`）は `.text` に **85 site**: 直後 `call 0x588BD0`(read)=**15**、直後 `call 0x58CEB0`(write)=**70**、その他 0（probe9 全列挙）。
- **render の read**（`0x59272A`、`FUN_00592390`、layout `0x576670` 直後）:
  ```
  00592714 call 0x576670            ; layout → edi
  0059271b mov ecx,[edi+0x54] ; mov [esi+0x44],ecx
  00592721 mov edx,[edi+0x58] ; mov [esi+0x48],edx
  00592727 mov eax,[edi+0x5c] ; mov [esi+0x4c],eax
  0059272a push 0xfab ; mov ecx,esi ; call 0x588bd0 ; fmul qword [0xA68FD0] ; fstp [esp+0x3c]
  ...  0059276f mov [edi+0x5c],eax   (等: edi+0x54/58/5c へ書き戻し)
  ```
  → **render は 0xFAB を読み、`×(double)0xA68FD0` してテキスト幾何（`edi+0x54/58/5c`）へ書き戻す**。`0xA68FD0`(8B)=`00 00 00 e0 4d 62 80 bf`=**double `-0.008`**。
- `0x588D90`（`sub esp,8`）= **0xFAB 累積 getter**: `acc = this.0xFAB`（`0x588D95 push 0xFAB; call 0x588BD0`→`fstp [esp+8]`）→ 子リスト `[esi+0x10]` を `[edx+0x18]==0xFA6`（`0x588DCA cmp cx,0xfa6`）で探索。node 値 `==2.0`（`fcomp [0xA379B4]`）なら別枝、否なら `0x582160` 経由で `0xFAB` node を探し `acc` に加算（`0x588E33 fadd dword [esp+8]`）。`0x588E46 fld [esp+8]` で返す。 **v735 補正**: `[esi+0x10]` は**親**。`+0x10` 親鎖を遡り、各祖先の子リストを `locus(0xFA6)==2.0` でゲートして `depth(0xFAB)` を累積する。`[確定(命令)]`（詳細 `tmp/re/v735_depth_and_fields.md`）
- `0x589390` = **最深子タイル取得**（`ecx`→`[eax+0x10]` を子が尽きるまで下降、`ret`）。 **v735 訂正** `[確定(命令)(negative)]`: `+0x10` は**親**。子ではなく祖先鎖を「親の親が null」まで遡り、ルート直下の祖先を返す。呼称は「最深子」ではなく **locus 鎖末端**。
- 3 consumer の FPU 順（`0x597DCC`〜`0x597E0A`、生バイト付き）:
  ```
  00597dcc fldz ; fstp [esp+0x20]                       [d9 ee / dd 5c 24 20]
  00597dd4 call 0x588d90            ; X = acc(this)
  00597dd9 fsub qword [0xA2FAA0]                        [dc 25 a0 fa a2 00]  ; X - 0.5
  00597de2 fstp qword [esp+0x18]                        [dd 5c 24 18]
  00597de6 call 0x589390            ; -> 最深子
  00597ded call 0x588d90            ; Y = acc(最深子)
  00597df2 fsubr qword [esp+0x18]                       [dc 6c 24 18]  ; (X-0.5) - Y
  00597e05 push 0xFAB ; call 0x58CEB0                   ; [esi+0x34].0xFAB = (X-0.5)-Y
  00597e1b push 0xFCB ; call 0x58CEB0                   ; width 設定（0xFAB の「後」）
  ```
- `0xFA6` の名前: `FUN_0058a1c0` に `push 0xFA6` は無い → **[未確定]**（未登録）。`0xFA6` は `0x588D90` 内の `==2.0` ゲート付き内部マーカー。

### 判定
- **A-8-1**: render は 0xFAB を読み `×(double)-0.008` してテキスト幾何へ書き戻す → **0xFAB は水平オフセット量（テキスト幾何が消費）**。`[確定(命令)]`（幾何の消費。x そのものかは [部分確定]） → **v735 で `[確定(命令)(negative)]` 撤回**: `0xFAB`=**depth**（v733 の名前確定）。書き込み先は `edi+0x58`（深度成分）であり水平オフセットではない。詳細 `tmp/re/v735_depth_and_fields.md`。
- **A-8-2**: `fsubr`（`dc 6c 24 18`）= `st0 = [esp+0x18] - st0 = (X-0.5) - Y`。**`0.0-(X-0.5)` 型の反転ではない**。`[確定(命令)]`
- **A-8-3**: store 先は **子タイル `[esi+0x34]`** の 0xFAB（setter 第1引数=0xFAB）。`[確定(命令)]`
- **A-8-4**: `0xFA6` の名前 = **[未確定]**。
- **A-8-5**: 順序 = **0xFAB（`0x597E05`）→ 0xFCB（`0x597E1B`）**。`[確定(命令)]`
- **A-8 決着**: 3 consumer が 0xFAB に書く値は `(acc(this) - 0.5) - acc(最深子)`。**width / (width/2) を含まない**（`0.5` は定数、`fdiv`/`/2` 無し）。→ **「同じ中央寄せの trait 経由実装」は [確定負]**。3 consumer の `==2` 分岐は **`FUN_00576670` の half-width 中央寄せとは別機構（tile 連鎖のオフセット差）**。**A-6 の [未確定] はここで close**。`[部分確定]`（`0xFA6` の意味が未確定のため完全確定にはしない）。

### port 対応
- port の `==2→center` は **text render 経路（`FUN_00576670`=`-(width/2)`）で成立**。他 3 consumer はオフセット差（幅を使わない）なので `setJustify(center)` と同一視しない。→ t#227 の `==2→center`（text 経路限定）を維持。`0xFAB` は port の layout 出力→描画の水平オフセットに相当。

## 第三次 追補 B-1a（`0x575610` ctor 全文）`[確定(命令)]`／型の一部 `[未確定]`

### 事実
- 全 bytes `0x575610`〜`0x575693 ret 0x14`（probe11）。SEH プロローグ後 esp0 で **5 引数** = `[esp0+0x20]`(arg1)/`+0x24`(arg2)/`+0x28`(arg3)/`+0x2c`(arg4)/`+0x30`(arg5,byte)。
- ストア先（this=`ecx`→`esi`）:
  - `[esi]`=0（`0x57563b mov [esi],edi`）
  - `[esi+4]`=0 word（`0x57563d 66 89 7e 04`）, `[esi+6]`=0 word（`0x575641 66 89 7e 06`）
  - `[esi+8]`=arg1（`0x575666 89 46 08`）
  - `[esi+0xc]`=arg2（`0x57566d 89 4e 0c`）
  - `[esi+0x10]`=arg3（`0x575677 89 56 10`）
  - `[esi+0x14]`=arg4（`0x575674 89 46 14`）
  - `[esi+0x18]`=0（`0x57567a 89 7e 18`）
  - `[esi+0x1c]`=arg5 byte（`0x57567d 88 4e 1c`）
  - `[esi+0x20]`=0（`0x57564f`）, `[esi+0x24]`=0（`0x575652`）
- 内部呼び出し `0x575655 call 0x4028d0`（arg0=`0xA2F7EC`, arg1=0, ecx=this）。`0x4028d0` = **BSStringT 風 assign**（`ecx`=dest、`ebp`=src を strlen、`[edi]`=buffer/`[edi+6]`=word len）。`0xA2F7EC`=`"MemoryHeap::MemoryProblem"`。→ this 先頭にデバッグ文字列を代入。
- `ret 0x14`（`c2 14 00`, `0x575693`）= **5 引数の後始末**。

### 判定
- **引数→フィールド（直接）**: arg1→+8 / arg2→+0xc / arg3→+0x10 / arg4→+0x14 / arg5→+0x1c。**全て「そのままストア」＝演算なし**。`[確定(命令)]`
- **定数/ゼロ**: +0 / +4(w) / +6(w) / +0x18 / +0x20 / +0x24 = 0。`[確定(命令)]`
- **型**: arg5 = **byte**（`mov cl,[esp+0x30]; mov [esi+0x1c],cl`）＝フラグ/bool 系 `[部分確定]`。arg1〜arg4 = dword。**int か float ビットかは `0x575B40` の消費者で確定するまで [未確定]**。
- **`+0x14` 帰属 = 決着**: ctor 範囲内の正規フィールド（`0x575674` で書き込み）。`ret 0x14` は引数後始末でサイズではない。`[確定(命令)]`
- **派生フィールド**: 本 ctor 内に「引数を演算した」ストアは無い（arg は直接ストアのみ）。行高・累積幅などの派生は `0x575B40` 側。`[確定(命令)]`

### 未確定（B-1a）
- arg1〜arg4 の型（int / float ビット）。→ `0x575B40` の clamp 消費者で確定。
- `[esi]` の BSStringT の用途（メモリトラッカ "MemoryHeap::MemoryProblem"）。
- **arg1〜arg4 の型が未確定のため B-1b は保留**。

## 第三次 追補 A-9（`0x588D90` の累積対象）`[確定(命令)]`

### 事実
- `0x588D90`（0x100 B）は **幅系 trait の `push` を含まない**: `push 0xFCB` = no、`push 0xFCA` = no。`push 0xFAB` = YES のみ（`0x588D95`）。
- 累積対象 = `acc = this.0xFAB` ＋ 子 node の `0xFAB`（`0xFA6` ゲート付き、`0x588E33 fadd dword [esp+8]` 系）。

### 判定
- **幅を累積しない**（幅 trait は読まない）。累積するのは **0xFAB（自身 ＋ 子 node の 0xFAB）**。`[確定(命令)]`
- → A-8 の「width 項を含まない」は**命令木の上で確定**。A-6 の機構差判定は**維持**。**A-8 は [部分確定] のまま close**（`0xFA6` の意味は未確定だが、幅 trait 累積ではない）。
- **C に C-0 を繰り越し**: `0xFAB` の最終 x 加算点（`0x6FF8A0` 内）。C-0 で加算が確認されても A-6 は再開しない（機構差は確定済み）。 **v735**: C-0 の表題を **「`0xFAB`(depth) の適用点」** に変更（水平 x 加算点ではない）。`[確定(命令)]`

### port 対応
- 追加なし（A-6 の降格維持）。

## 第三次 追補 型確定（arg1〜arg4 → B-1b 前段）`[確定(命令)]`

### 事実
- clamp 3 サイト（`0x575B40`）、clamp 値 `mov edx,0x7fffffff`（`ba ff ff ff 7f`）:
  - `0x575B77 cmp dword ptr [eax+8], ebx(0) ; jg 0x575B84`（`39 58 08 / 7f 03`）
  - `0x575B84 cmp dword ptr [eax+0xc], ebx ; jg 0x575B8C`（`39 58 0c / 7f 03`）
  - `0x575B8C cmp dword ptr [eax+0x14], ebx ; jg 0x575B94`（`39 58 14 / 7f 03`）
  → 3 本とも **`cmp dword` ＋ 符号付き `jg`**。
- **clamp 外れ = `+0x10`**（`+8`/`+0xc`/`+0x14` の 3 本のみ clamp）。`+0x10` の使用: `0x5762D1 cmp dword ptr [ecx+0x10],0`（`83 79 10 00`）、`0x5763CD mov dword ptr [ebx+0x10],0`（`c7 43 10 00 00 00 00`）。**float 演算なし**。
- clamp 通過後の演算: `add dword ptr [esp+0x18], eax`（`0x575F03`/`0x57618E`/`0x57623A`）等 **整数 add**。float mul/div なし。
- arg5 側（+0x1c）: `0x575CBA cmp cl, byte ptr [ebp+0x1c]`（`3a 4d 1c`）、`0x575EEF mov cl,[edx+0x1c]`、`0x576296 mov al,[eax+0x1c]` → **byte 読み書き**。

### 判定
- **arg1→+8 / arg2→+0xc / arg4→+0x14 = int**（clamp は `cmp dword`＋符号付き `jg`、演算は整数 add）。`[確定(命令)]`
- **arg3→+0x10 = int（clamp 対象外）**。`cmp dword [..+0x10],0` と 0 クリアのみで float 演算なし → **[部分確定]**（int 系のモード/カウンタ）。`[確認: float の証拠なし]`
- **arg5→+0x1c = byte（bool/char）**（`cmp cl, byte [..+0x1c]`）。`[確定(命令)]`
- → **5 引数に float は無い**（全 dword が int 系）。`[確定(命令)]`
- clamp 外れの `+0x10` は `+0x1c`(byte) とは**別物**。→ **数値 dword 引数は 4 本（+8/+0xc/+0x10/+0x14）**。

### 未確定
- arg3(+0x10) の意味（int のモード/カウンタ等）。→ B-1b で決定。

### port 対応
- (保留：B-1b で arg の意味確定後)

## 第三次 追補 B-1b（引数供給元と `+0x10` 消費）`[確定(命令)]`／trait 割当は `[未確定]`

### 事実
- `0x575610` ctor への push（`0x5766EE`〜`0x57670E`、命令順）:
  ```
  005766ee mov ecx,[esp+0x8c]
  005766fc mov ebp,[esp+0x78]
  00576700 push ecx                 ; 5th push = arg5 = [esp+0x8c]
  00576701 mov ecx,[ebp]            ; = *[esp+0x78]
  00576704 push eax                 ; 4th push = arg4 = eax = [esp+0x84](0→0x7fffffff)
  00576705 mov eax,[esi]            ; esi=[esp+0x7c]
  00576707 push edx                 ; 3rd push = arg3 = edx = [esp+0x80]
  00576708 push eax                 ; 2nd push = arg2 = *[esp+0x7c]
  00576709 push ecx                 ; 1st push = arg1 = *[esp+0x78]
  0057670a lea ecx,[esp+0x50]       ; this
  0057670e call 0x575610
  ```
  → arg1=`*[esp+0x78]` / arg2=`*[esp+0x7c]` / arg3=`[esp+0x80]` / arg4=`eax`(`[esp+0x84]`) / arg5=`[esp+0x8c]`。
- 0→INT_MAX の既定化（`0x576670` 内）: `0x5766C6 mov dword [esi],0x7fffffff`（`esi=[esp+0x7c]` の指す値）/ `0x5766D7 mov eax,0x7fffffff`（`eax=[esp+0x84]`）。
- render からの push（`0x5926E9`〜`0x59270A`、命令順）: `push 1` / `push lea[esp+0x50]` / `push 0xa` / `push edx([esp+0x34])` / `push eax([esp+0x38])` / `push ebx(0)` / `push lea[esp+0x44]` / `push lea[esp+0x38]` / `push lea[esp+0x40]`。→ `0x576670` は **9 引数**。arg1/2/3 = **render ローカルへのポインタ**（`lea[esp+0x40]`/`[esp+0x38]`/`[esp+0x44]`）、arg4 = **定数 0**、arg5 = render ローカル値（`[esp+0x38]`）。
- **`+0x10`/`+0x14` の消費者 = 行ウィンドウ**（`0x575B40` の行コピー/フィルタループ）:
  ```
  005762d1 cmp dword ptr [ecx+0x10], 0        [83 79 10 00]
  005762d5 je  0x576312                        ; first==0 → fast path
  005762e5 cmp ecx, dword ptr [edx+0x10]      [3b 4a 10]
  005762e8 jb  0x5762fc                        ; line < +0x10 → skip
  005762ea cmp ecx, dword ptr [edx+0x14]      [3b 4a 14]
  005762ed jae 0x5762fc                        ; line >= +0x14 → skip
  005762ef mov dl,[eax+edi] ; mov [edi+ebp],dl ; copy
  005762fc cmp byte ptr [eax+edi],0xa ; jne 0x576305
  00576302 add ecx,1                           ; line++ on '\n'
  00576305 add eax,1 ; cmp eax,esi ; jb 0x5762e5
  ```
  → `ecx` = 現在行（`\n` で `add ecx,1`）。`+0x10 <= line < +0x14` の文字だけコピー。
- `+0x10` の 0 クリア文脈: `0x5763BD-0x5763D7` で構造体初期化（`mov [ebx+8],ecx; [ebx+0xc],edx; [ebx+0x10],0; [ebx+0x14],eax; [ebx+0x18],esi`）。

### 判定
- **`+0x10` = 行ウィンドウ開始（先頭行）/ `+0x14` = 行ウィンドウ終端（排他）**。`[確定(命令)]`（`cmp ecx,[edx+0x10]; jb` と `cmp ecx,[edx+0x14]; jae`）。
  - → **ユーザ仮説「+0x10=最大行数」は外れ**。+0x10 は**開始行**（0 が有効なので clamp 対象外）、+0x14 が**行上限**（0→INT_MAX）。既出 clamp（+0x14 のみ clamp）と整合。`[確定(命令)]`
- ctor arg4 = `0x576670` arg4 = **定数 0** → INT_MAX → `+0x14`（無制限）。`[確定(命令)]`
- ctor arg5 = `[esp+0x8c]`（render ローカル `[esp+0x34]`）→ `+0x1c` byte。`[確定(命令)]`
- **wrap trait（`0xFD4`/`0xFD5`/`0xFD6`）の直接定数 push は無い**。ctor arg1/arg2/arg3 は render ローカル（`lea[esp+0x40]/[esp+0x38]/[esp+0x44]`）の値/ポインタ経由。→ **3 trait がどの ctor arg に載るかは render ローカルの供給元を辿るまで [未確定]**。

### 未確定（B-1b）
- ctor arg1（→+8）/ arg2（→+0xc）/ arg3（→+0x10）の render ローカル供給元 = wrap 幅/その他の割当（render `[esp+0x38/0x40/0x44]` の書き込み元を辿る）。
- `+0x10` の `0x5763CD` 0 クリアはコピー先初期化の位置づけ（`[部分確定]`）。

### port 対応
- (保留：B-1b の trait 割当確定後)

## 第三次 追補 B-1b 残り（デリファレンス確定・+8 消費者・render ローカル供給元）

### 事実
- **デリファレンス**（`0x576670` 内、生バイト付き）:
  - `0x576699 mov eax,[esp+0x74]; 0x57669D mov eax,[eax]` → ポインタ引数を**デリファレンス**
  - `0x5766FC mov ebp,[esp+0x78]; 0x576701 mov ecx,[ebp]` → ポインタ（**デリファレンス**）
  - `0x5766BA mov esi,[esp+0x7c]; 0x5766BE cmp dword [esi],ebx; 0x5766C6 mov dword [esi],0x7fffffff` → ポインタ（**デリファレンス＋書込**）
  - `0x5766F5 mov edx,[esp+0x80]` → **値**（そのまま push）
  - `0x5766CC mov eax,[esp+0x84]; cmp eax,ebx` → **値**
  - `0x5766EE mov ecx,[esp+0x8c]` → **値**
  → 引数は**値とポインタの混在**。arg1/arg2/arg3 = **ポインタ**、arg4 以降 = **値**（render 側の `lea` と一致）。
- **+8 消費者**: `0x57600F sub ebx,eax` → `0x576019 cmp ebx, dword ptr [eax+8]`（`3b 58 08`）→ `jle 0x576226`。`ebx` は差（x 系）なので、**+8 は幅様の x 上限と比較**。
- **render ローカル供給元（実測、同一直線領域で esp 安定）**:
  - `[esp+0x38]` = `0xFD1`(justify)（`0x592441`）
  - `[esp+0x34]` = `0xFD7`（`0x59249A`）
  - `[esp+0x40]` = `0xFCD`（`0x5924E0`）
  - `[esp+0x44]` = `0xFCE`（`0x592504`）
  - render が `0x576670` へ渡すのは上記 **3 ポインタ（`lea[esp+0x40]/[esp+0x38]/[esp+0x44]`）＋ 3 値（`[esp+0x34]`/`[esp+0x38]`/`0`）**。
  - `[esp+0x20]`(0xFD4) / `[esp+0x2c]`(0xFD6) / `[esp+0x30]`(0xFD5) は **`0x576670` の引数に載らない**。 → **[訂正(命令)(negative)] この行は下節「B-1b 残り3」で撤回**（pending push と pipelined store の積算漏れ。実際は arg2=0xFD4 / arg3=0xFD5 / arg5=0xFD6 で載る）。

### 判定
- **デリファレンス**: arg1/2/3 = ポインタ、arg4 以降 = 値。`[確定(命令)]`
- **+8 = 幅様の x 上限**（`cmp ebx,[eax+8]`、`ebx` = x 差）。`[部分確定]`
- **wrap 3 trait（`0xFD4`/`0xFD5`/`0xFD6`）は `0x576670` に「引数値としては」渡らない**。`[確定(命令)]`。 → **[訂正(命令)(negative)] この判定は下節「B-1b 残り3」で撤回**（0xFD4/0xFD5 はポインタ arg2/arg3、0xFD6 は値 arg5 で渡る）。
  - → 当初の「670 の引数 → ctor field → wrap trait 経路は [確定負]」は **撤回**。wrap は **render → 670 の一直線（単一呼び出し元）で必ず入る**（値かポインタのみ未確定）。

### 未確定（B-1b 残り）
- **ctor `0x575610` の引数 ↔ 呼び出し元 render ローカルの 1:1**: `0x576670` の frame は内部 call（`0x4028d0` 等）の calling convention と push で esp が動くため、`[esp+0x7x]` の同定に ±4 の不確かさ。先に `0x4028d0` の ret 種別を確定すれば閉じる。
- `+0xc` の消費者（`0x5763CA` はストアのみ確認）。
- clamp 対象 struct（`0x575B40` の `[esp+0x4dc]`）の生成元と wrap の入口。

### port 対応
- (保留：wrap の入口が別系統と判明したため、B-2 の適用点は wrap 入口の特定後)

## 第三次 追補 B-1b 残り2（frame 正規化・ret 種別・呼び出し元）`[確定(命令)]`

### 事実
- **`0x4028d0` = `ret 8`（生バイト `c2 08 00`、`0x402944` 等）＝ stdcall**（2 引数を callee が後始末）。`0x5766B5` の呼び出し後に `add esp,8` が無いのはこのため。
- `0x576670` の `[esp+0x7x/0x8x]` 読みを、`ret 8` を織り込んで **entry 相対（[esp0+4]=arg1）に正規化**:
  - `0x576699 [esp+0x74]`（D=0x70）→ **arg1**（read→`mov eax,[eax]` デリファレンス）
  - `0x5766FC [esp+0x78]`（D=0x70）→ **arg2**（read→`mov ecx,[ebp]` デリファレンス）
  - `0x5766BA [esp+0x7C]`（D=0x70）→ **arg3**（read→`cmp dword [esi],ebx` デリファレンス）
  - `0x5766E0/6E6 [esp+0x7C]`（D=0x70）→ **arg3 スロットへ書込**（`mov dword [esp+0x7C],ebx` / `,6`）＝ arg3 を上書き
  - `0x5766F5 [esp+0x80]`（D=0x70）→ **arg4**（値）
  - `0x5766CC [esp+0x84]`（D=0x70）→ **arg5**（値、0→0x7fffffff）
  - `0x5766EE [esp+0x8C]`（D=0x70）→ **arg7**（値）
  → 正規化後は **arg1/arg2/arg3 = ポインタ（デリファレンス）、arg4/arg5/arg7 = 値**で一意。
- **単一呼び出し元**（全 `e8` 走査）:
  - `0x575B40` ← `0x576724`（`0x576670` のみ、1 件）
  - `0x575610` ← `0x57670E`（`0x576670` のみ、1 件）
  - `0x576670` ← `0x592714`（render のみ、1 件）
  → **render → 0x576670 → {0x575610, 0x575B40} の一直線**。
- **arg3 の INT_MAX 書込**（`0x5766BE cmp dword [*arg3],ebx; 0x5766C6 mov dword [*arg3],0x7fffffff`）。arg3 = render `lea[esp+0x44]`。

### 判定
- **`0x4028d0` = stdcall（`ret 8`）**。`[確定(命令)]`
- **670 の引数同定（正規化後）**: arg1/2/3 = ポインタ、arg4/5/7 = 値。`[確定(命令)]`
- **wrap 3 trait は 670 に「引数値としては」渡らない**。`[確定(命令)]`。 → **[訂正(命令)(negative)] 撤回**（下節「B-1b 残り3」）。
  - **「ポインタ経由」は [未確定]**: arg1/2/3 のポインタ先（= render の `lea[esp+0x40]/[esp+0x38]/[esp+0x44]` の指す先）が render の `0xFD4/0xFD5/0xFD6` スロットと一致するかは未照合。arg3 の INT_MAX 書込は wrap 系の既定化の可能性がある。 → **[訂正(命令)(negative)] 下節「B-1b 残り3」で arg2=0xFD4 / arg3=0xFD5 / arg5=0xFD6 に確定。**
- **呼び出し元は一直線**（render → 670 → {ctor, 575B40}）なので、wrap は必ず **render → 670** の経路で入る（値かポインタかは上記の未確定のみ）。`[確定(命令)]`
- **+8 = 幅様の x 上限**（`cmp ebx,[eax+8]`、`ebx`=x 差）。`[部分確定]`

### 未確定（B-1b 残り2）
- **render ローカル ↔ 670 引数の 1:1**: render の直線領域（`0x592390`〜`0x592710`）は stdcall 呼び出し（`ret N`）を含み、naive な esp 積算では同一スロット `[esp+0x34]` が書込時 N=-0xAC / 読出時 N=-0xF0 と 0x44 ずれる（未計上の call cleanup が存在）。→ **区間内の全 call の `ret N` を列挙**すれば閉じる。**一致すれば「非経由」は撤回**。
- `+0xc` の消費者、`0x575B40` の clamp 対象 struct（`[esp+0x4dc]`）の生成元（`+8`/`+0xc`/`+0x14` は int。`+8` が x 差と比較される以上ポインタは矛盾）。

### port 対応
- (保留：render ローカル照合後)

## 第三次 追補 B-1b 残り3（frame 正規化の確定・render ローカル ↔ 670 引数の 1:1）`[確定(命令)]`

### 事実
- **呼び出し規約**: `0x576670` = `ret 0x24`（`0x576A17 c2 24 00`）＝ stdcall **9 引数**。`0x4028D0` = `ret 8`（stdcall 2 引数）。render は `0x59270B mov ecx,ebp; 0x592714 call 0x576670`（`ecx`=`ebp`=font 表から取った font ポインタ＝this、9 引数はスタック）。
- **670 引数の正規化**（entry `[esp+4]=arg1`。prologue `push -1/push 0x9be400/push fs:[0]/sub esp,0x50/push ebx/ebp/esi/edi/push cookie` ＝ D=0x70 で読み出し）:
  - arg1=`[esp+0x74]`（N=0x04）→ **ポインタ**（`mov eax,[eax]` デリファレンス）
  - arg2=`[esp+0x78]`（N=0x08）→ **ポインタ**（`mov ecx,[ebp]`）
  - arg3=`[esp+0x7C]`（N=0x0C）→ **ポインタ**（`cmp [esi],ebx; mov [esi],0x7fffffff`）
  - arg4=`[esp+0x80]`（N=0x10）→ **値**
  - arg5=`[esp+0x84]`（N=0x14）→ **値**（0→0x7fffffff）
  - arg6=`[esp+0x88]`（N=0x18）→ **値**（`0x576745`/`0x576829` で使用）
  - arg7=`[esp+0x8C]`（N=0x1C）→ **値**
- **render の trait ロード→局所ストアは pipelined（store が push より 1 trait 遅れる）**。生バイト付き:
  - `0x5923E6 push 0xFD4` → `0x5923F1 call 0x588BD0` → `0x5923F6 call 0x9828C0`（eax=f2i(0xFD4)）→ `0x5923FB push 0xFD5` → `0x592402 mov dword [esp+0x20],eax`＝**0xFD4** を格納
  - `0x5923FB push 0xFD5` → …`0x59240B f2i` → `0x592410 push 0xFD6` → `0x592417 mov [esp+0x30],eax`＝**0xFD5**
  - `0x592410 push 0xFD6` → …`0x592420 f2i` → `0x592425 push 0xFD1` → `0x59242C mov [esp+0x2c],eax`＝**0xFD6**
  - `0x592425 push 0xFD1` → …`0x592435 f2i` → `0x59243A push 0xFD3` → `0x592441 mov [esp+0x38],eax`＝**0xFD1**（justify）
  - `0x592482 push 0xFD7` → …`0x59248E f2i` → `0x592493 push 0xFD8` → `0x59249A mov [esp+0x34],eax`＝**0xFD7**
  - （`0xFD3`=font は `0x592445` で GetFloat→`0x592473 f2i`→`edi`→`0x59247A call 0x576A30` で fontTable → `ebp`。局所ストアではない）
- **基準 B0 = `esp`@`0x5926E5`（pending push 0、D=0xB8）**。上の各ストアは push が 1 本 pending なので実アドレスは `[esp+raw] = B0-4+raw`:
  - 0xFD4 → **B0+0x1C** / 0xFD5 → **B0+0x2C** / 0xFD6 → **B0+0x28** / 0xFD1 → **B0+0x34** / 0xFD7 → **B0+0x30**
- **尾の 9 push（`0x5926E9`〜`0x59270A`）→ 670 引数**（stdcall 右→左、最後の push=arg1）。pending push 数を織り込んだ実アドレス:
  - arg9=`push 1` / arg8=`lea[esp+0x50]`@`0x5926EB`=**B0+0x4C** / arg7=`push 0xa`
  - arg6=`[esp+0x34]`@`0x5926E5`=**B0+0x34** = **0xFD1（justify, 値）**
  - arg5=`[esp+0x38]`@`0x5926F6`=**B0+0x28** = **0xFD6（値）**
  - arg4=`push ebx`=**0**
  - arg3=`lea[esp+0x44]`@`0x5926FC`=**B0+0x2C** = **0xFD5（ポインタ）**
  - arg2=`lea[esp+0x38]`@`0x592701`=**B0+0x1C** = **0xFD4（ポインタ）**
  - arg1=`lea[esp+0x40]`@`0x592706`=**B0+0x20** = **BSString 一時**（`0x59263A`〜`0x592655` で `0x4028D0` assign、`<string>`=0xFDE）
- **670 → ctor `0x575610`（`0x57670E`）の実引数**: `arg1=*670arg2` / `arg2=*670arg3` / `arg3=670arg4` / `arg4=670arg5` / `arg5=670arg7`。ctor のフィールド割当（B-1a）と合成:
  - `+8`=*arg2=**0xFD4** / `+0xc`=*arg3=**0xFD5** / `+0x10`=arg4=**0** / `+0x14`=arg5=**0xFD6(0→INT_MAX)** / `+0x1c`(byte)=arg7=**0xa**
- **670 → `0x575B40`（`0x576724`）の clamp 対象**: `0x576713 lea edx,[esp+0x3c]` = ctor オブジェクト（`0x57670A lea ecx,[esp+0x50]` と同一実体。ctor `ret 0x14` で esp が 0x14 戻るため一致）。`0x575B40` の `mov eax,[esp+0x4dc]` は entry 相対 `E+8`=**arg2**（arg1 ではない）。→ clamp は **ctor オブジェクトの `+8/+0xc/+0x14`** を読む。
- **単一呼び出し元**（全 `e8` 走査）: `0x575B40`←`0x576724` / `0x575610`←`0x57670E` / `0x576670`←`0x592714`。一直線。

### 判定
- **wrap 3 trait は 670 に渡る**。`[確定(命令)]` — **0xFD4 → 670 arg2（ポインタ） / 0xFD5 → 670 arg3（ポインタ） / 0xFD6 → 670 arg5（値）**。
  - → 前節「B-1b 残り」「B-1b 残り2」の **「670 非経由」は [確定(命令)(negative)] として撤回**。原因は (a) pending push を差し引かない raw オフセット照合、(b) pipelined store の 1 オフセットずれ（`0xFD4` の格納先を `0xFD5` と取り違え）。trait 属性自体（`[esp+0x20]`=0xFD4 等）は当初の記述が正しかった。
- **ctor フィールド**: `+8`=0xFD4 / `+0xc`=0xFD5 / `+0x14`=0xFD6 / `+0x10`=0（行ウィンドウ開始） / `+0x1c`=0xa。`[確定(命令)]`
- **+8 = x 差と比較される上限**（`0x576019 cmp ebx,[eax+8]`、`ebx`=x 差）＝ **0xFD4 がレイアウトの幅上限**。`[部分確定]`
- **+0x14 = 行ウィンドウ終端、既定 0→INT_MAX** ＝ **0xFD6 が行数上限（wrap lines）**。`[確定(命令)]`
- **clamp 対象 = ctor オブジェクト**（`0x575B40` の `[esp+0x4dc]`=arg2）。`[確定(命令)]`
- **+8/+0xc/+0x14 は int**（ポインタでない）。`[確定(命令)]`（x 差比較・INT_MAX 代入）。

### 未確定（B-1b 残り3）
- **+0xc（0xFD5）の消費者**の意味（clamp は確認済み、比較/用途は B-1d）。
- arg8（B0+0x4C）の実体、arg9（=1）の意味。
- 0xFD4/0xFD5/0xFD6 の XML 名（wrap 系の内訳＝どれが wraplimit/wraplines/width か）。→ D か別便で name table を確認。

### port 対応
- **wrap は `0x576670`（レイアウト/計量）経由で ctor オブジェクトに載り、`0x575B40` が `+8`(0xFD4)/`+0xc`(0xFD5)/`+0x14`(0xFD6) を消費する**。port の適用点は「670 相当（計量）＋ 575B40 相当（行ウィンドウ/折返し）」の 2 関数。`+0x10`=行ウィンドウ開始、`+0x14`=行数上限。

## 第三次 追補 B/C/D（未着手・次便）

- **B-1b は完了**（「B-1b 残り3」で 1:1 確定。0xFD4=arg2(ptr) / 0xFD5=arg3(ptr) / 0xFD6=arg5(val) / 0xFD1=arg6(val)）。
- **B-1d（次）**: `+0xc`（0xFD5）と `+8`（0xFD4）の消費者を `0x575B40` で読み、幅上限（0xFD4）と 0xFD5 の役割を断定。`+0x14`（0xFD6）= 行ウィンドウ終端は確定済み。
- **C-0**（新規・繰り越し）: `0xFAB` の最終 x 加算点（`0x6FF8A0` 内）。加算が確認されても A-6 は再開しない。 **v735**: 表題を「`0xFAB`(depth) の適用点」へ変更（水平 x 加算点ではない）。`[確定(命令)]`

- B（wrap `0xFD4`/`0xFD5`/`0xFD6`）、C（描画順 `0x590580`→`0x6FF8A0`）、D（フォント表 `0x576A30`）。
- B の手掛かり: `0x576670` 内 `0x57670E call 0x575610`（幅・行数引数）→ `0x576724 call 0x575B40`（分割後）。wrap trait は `[esp+0x20/0x30/0x2c]`（=0xFD4/0xFD5/0xFD6）として `0x576670` へ渡り、ctor `+8`/`+0xc`/`+0x14` に載る。

## 未確定 / 次便で厚くする点（§5）

- **justify（`0xFD1`）の実挙動**: `f2i(0xFD1)` を x 整列へどう反映するか（left=0/center=1/right=2 の仮説と、`0x9244A-465` の `fld1/fcom` 分岐の意味）。
- **wrap の実装**: `0xFD4`(wrapwidth)/`0xFD5`(wraplimit)/`0xFD6`(wraplines) の適用順（v679 と突合）。
- **draw call 連鎖**: `0x590580`（ノード構築）と `0x6FF8A0`（描画）の内部、`TextRenderer` 側との対応。
- **描画順**: Tile/TileRect/TileImage/TileText 間の z-order（`depth` trait の反映）。
- **probe 計画**: `FUN_00592390` の L90-460（justify/wrap/色分岐の本体）を読む。`0x590580`/`0x6FF8A0` を単独逆アセンブル。`0x576A30`（フォント表）のエントリ数と各エントリ先頭（`v724` フォントテーブルと統合）。

---

## 第三次 追補 B-1b 残り4（call 収支監査・絶対番地照合）`[確定(命令)]`

### 事実（call 収支監査 `0x5924C0`〜`0x5926E5`、`ret` は実バイト）
- `0x588B80`=`ret 4`(`c2 04 00`) / `0x588BD0`=`ret 4` / `0x588C10`=`ret 4` / `0x4028D0`=`ret 8`(`c2 08 00`): **push 数と一致、残余 0**。
- `0x402E30`=`ret 0`(`c3`): push 2 + 直後 `add esp,0x10`。
- `0x401F00`=`ret 0`(`c3`): push 1 + 直後 `add esp,4`。
- `0x57D7A0` / `0x9828C0` / `0x576A30`=`ret 0`(`c3`): push 0（残余 0）。`0x70B780`=`ret 4`: push 1（残余 0）。
- → **callee が捨てず caller も `add esp` しない（=収支の合わない）call は 0**。cdecl の 2 件は明示 `add esp` で対。**−4 は call の不整合由来ではない**。

### 事実（絶対番地 `E`=entry esp、`M=raw−D`、絶対=`E+M`）
- pipelined store の trait 割当（実バイトで再確認）: `push 0xFD4`→`[esp+0x20]`@`0x592402` / `push 0xFD5`→`[esp+0x30]`@`0x592417` / `push 0xFD6`→`[esp+0x2c]`@`0x59242C` / `push 0xFD1`→`[esp+0x38]`@`0x592441`。
- **store**（`0x5923F0`〜`0x592510`。区間内で esp は変動するが D を各命令で積算）:

| 命令 | raw | D | M | 絶対 | trait |
|---|---|---|---|---|---|
| 0x592402 | 0x20 | 0xBC | −0x9C | E−0x9C | 0xFD4 |
| 0x592417 | 0x30 | 0xBC | −0x8C | E−0x8C | 0xFD5 |
| 0x59242C | 0x2C | 0xBC | −0x90 | E−0x90 | 0xFD6 |
| 0x592441 | 0x38 | 0xBC | −0x84 | E−0x84 | 0xFD1 |
| 0x59249A | 0x34 | 0xBC | −0x88 | E−0x88 | 0xFD7 |
| 0x5924E0 | 0x40 | 0xBC | −0x7C | E−0x7C | 0xFCD |
| 0x592504 | 0x44 | 0xBC | −0x78 | E−0x78 | 0xFCE |

- **tail**（`0x5926E5`〜`0x59270A`。`0x5926E9` 以降 push が 1 本ずつ増える）:

| 命令 | raw | D | M | 絶対 | arg |
|---|---|---|---|---|---|
| 0x5926E5 | 0x34 | 0xB8 | −0x84 | E−0x84 | arg6 |
| 0x5926EB | 0x50 | 0xBC | −0x6C | E−0x6C | arg8 |
| 0x5926F6 | 0x38 | 0xC8 | −0x90 | E−0x90 | arg5 |
| 0x5926FC | 0x44 | 0xD0 | −0x8C | E−0x8C | arg3 |
| 0x592701 | 0x38 | 0xD4 | −0x9C | E−0x9C | arg2 |
| 0x592706 | 0x40 | 0xD8 | −0x98 | E−0x98 | arg1 |

### 判定
- **絶対番地で一意に確定（前ターンと食い違いなし）** `[確定(命令)]`:
  - **0xFD4 → arg2（ptr）** = `E−0x9C`
  - **0xFD5 → arg3（ptr）** = `E−0x8C`
  - **0xFD6 → arg5（val）** = `E−0x90`
  - **0xFD1 → arg6（val, justify）** = `E−0x84`
  - arg1=`E−0x98`（BSString 一時）/ arg4=0 / arg7=0xa / arg8=`E−0x6C` / arg9=1
- **`0xFD7`（E−0x88）は 670 の引数に載らない**（tail の読む M に −0x88 が無い）。
- **arg6 は 0xFD1（justify）であり 0xFD7 ではない**: justify の store は `E−0x84`、`0xFD7` の store は `E−0x88`。tail read `0x5926E5` は `E−0x84`。
- **−4 の正体**: store `0x592441`（D=0xBC, raw 0x38）と read `0x5926E5`（D=0xB8, raw 0x34）の間で D が 4 減る（cdecl の `add esp` 収支）。raw も 4 減るため絶対番地は同一 `E−0x84`。**±4 ずれではなく、D 変化を raw が相殺した正常**。

### 陰性対照
- arg1 の絶対番地 `E−0x98` が `0x4028D0` の出力先（`0x592651 lea ecx,[esp+0x28]`、D=0xC0 → M=−0x98 → `E−0x98`）と**一致**。→ 絶対番地化は 4 ずれていない。arg1 が BSString と別番地になれば D 積算が誤っていたはず。

### 未確定
- arg8（`E−0x6C`）・arg9（=1）の実体/方向（B-1d 残り step 4/5）。
- 0xFD4/0xFD5/0xFD6 の XML 名（wraplimit/wraplines/width の内訳）。

### port 対応
- 変更なし。wrap/justify の引数対応は前ターン（0xFD4=arg2 / 0xFD5=arg3 / 0xFD6=arg5 / 0xFD1=arg6）で正しく、絶対番地監査で裏付けられた。

## 第三次 追補 B-1d（`+0xc` 消費者・arg8/arg9）`[確定(命令)]`／一部 `[未確定]`

### 事実
- **`+0xc`(0xFD5) の全アクセス**（`0x575B40` 全走査）: `0x575B84 cmp [eax+0xc],0` / `0x575B89 mov [eax+0xc],INT_MAX`（clamp: `<=0→INT_MAX`）/ `0x5763CA mov [ebx+0xc],edx`（tail writeback）。**これ以外の `[reg+0xc]` 読みは 0 件**。ループカウンタ / x 累積 / 文字位置 / 添字との比較は **0 箇所**。
- **670 側の ctor 消費**: `0x576738 mov edx,[esp+0x44]`=`ctor+8` / `0x57673c mov eax,[esp+0x48]`=`ctor+0xc` → `0x576740 mov [ebp],edx` / `0x576743 mov [esi],eax`。670 prologue は `ebp=[esp+0x78]`=arg2 / `esi=[esp+0x7c]`=arg3（D=0x70、M=arg2=+8 / arg3=+0xc）。→ **`*arg2`(&0xFD4) に ctor+8、`*arg3`(&0xFD5) に ctor+0xc を書き戻す**。**0xFD4/0xFD5 はポインタ渡しの inout、0xFD6(arg5)/0xFD1(arg6) は値渡しで in**。
- **`+0x14`(0xFD6) のカウンタ比較**: `0x5762e1 mov edx,[esp+0x1c]`(=ctor) → `0x5762e5 cmp ecx,[edx+0x10]`(start) / `0x5762ea cmp ecx,[edx+0x14]`(end)、`ecx`=行カウンタ（`0x576302 add ecx,1` は `[eax+edi]==0xa` のとき）。窓 `[+0x10,+0x14)` の範囲だけ文字をコピー。ただし `0x5762d1 cmp [ecx+0x10],0; 0x5762d5 je 0x576312` で **`+0x10`(start)==0 なら窓ループ自体を skip**。render は arg4=0（`0x5926fb push ebx`）→ **本番経路では窓ループは不実行**。
- **`+0x14` のもう 1 読**: `0x575bfc mov eax,[edx+0x14]`（`edx=ctor`）→ `0x575c10 mov [esp+0x64],eax` に stash。後段消費は [未確定]。
- **arg8（render 局所 `E−0x6C`）**: BEFORE `0x5925ec fstp [esp+0x50]`（種を書く）→ `0x5926eb lea ecx,[esp+0x50]`（arg8=そのアドレス）。AFTER `0x592807 mov edx,[esp+0x4c]`（`M=−0x6C` で**読み戻し**）。670 内では arg8 を `0x5767be call 0x574200`（`push eax`=arg8）と `0x576972 call 0x573f10`（`push ecx`=arg8）へ転送。
- **arg9（=1）**: `0x57677d cmp byte [esp+0x94],0`（`[esp+0x94]`=arg9、M=+0x24）→ `0x576797 je 0x5767af`。arg9≠0 のときだけ `0x576799`〜`0x5767ab`（`[edi+0x2c]`/`[edi+0x38]` を使う整列オフセット計算）を実行。

### 判定
- **`+0xc`(0xFD5) はループカウンタと比較されない** `[確定(命令)(negative)]`。唯一の読みは clamp（`0` との比較）で、値は tail で計算値に上書きされ、670 が `*arg3` へ書き戻す。→ **「分割で生成する行数の上限」は 575B40 では成立しない**（見立てと矛盾）。
- **`+0x14` と `+0xc` は同義でない** `[確定(命令)]`: `+0x14` は窓コピーループの行カウンタ比較（start=`+0x10`、end=`+0x14`、排他）に使われる**行ウィンドウ終端**。`+0xc` はカウンタ比較に一切出ない **inout 出力**。役割の段が違う。
- **`+0xc` は分割ループ上限ではない** `[確定(命令)(negative)]` → 上限到達時の挙動は該当なし。
- **arg8 = inout** `[確定(命令)]`（呼び出し前 seed `0x5925ec` ＋ 呼び出し後 read `0x592807`）。
- **arg9 = bool** `[確定(命令)]`（`0x57677d cmp ...,0` ＋ `je`）。
- **0xFD4/0xFD5 = inout（ポインタ書き戻し）、0xFD6/0xFD1 = in** `[確定(命令)]`。

### 陰性対照
- `+0xc` がカウンタ比較されるなら clamp 以外の `[reg+0xc]` 読みが存在するはずだが、全走査で 0 件 → negative 成立。
- arg8 が pure-in なら呼び出し後 `E−0x6C` の読みが無いはずだが、`0x592807` に存在 → out 側（inout）成立。

### 未確定 / 持ち越し
- **`0xFD7`（E−0x88）は 670 の tail 引数に載らない**（絶対番地で確認済み）。B-1d では追わない・持ち越し。
- `0xFD5`(ctor+0xc) の計算値の意味（行数/高さ等）と `+0x14` stash（`[esp+0x64]`）の後段消費。名称（wraplimit 等）は D/deferred。
- `0x574200` / `0x573f10` が arg8 に何を書くか（inout の中身）。

### port 対応
- **0xFD4=幅（inout）/ 0xFD5=出力メトリクス（inout, カウンタ上限ではない）/ 0xFD6=行ウィンドウ終端（in, start!=0 のときのみ）/ 0xFD1=justify（in）**。arg8=inout 位置/計測、arg9=bool。
- 「0xFD5=行数上限」で port すると誤り。行数を制限するのは 0xFD6 の窓（開始行!=0 のとき）。

## 参照

- 命令: `FUN_00592390`（TileText render）、vtable `0xA6AEC4`、`0x588BD0`(GetFloat)/`0x588C10`(GetString)/`0x4028D0`(SetString)、`0x576A30`(font table)、`0x9828C0`(float→int)、`0x590580`(text node)、`0x6FF8A0`(draw)、fmt `0xA6B1A4`=`"%0.f"`、`0xA2F928`(double 1.0)。
- probe: `D:\re\v721_probe1.py`、出力 `D:\re\out_v721_render.txt`（1825 行）。
- 先行: `tmp/re/v664_*`（既定色）、`tmp/re/v679_wrap_rules.md`、`tmp/re/v715_statsmenu_values.md`、`tmp/re/v686_button_feedback.md`。

### `t#227` への含意

- メニュー文字は **`<font>`（1-based, `0xFD3`）→ `fontTable[font-1]`（`0x576A30()`）** で解決され、色は `0xFCC/FCD/FCE`＋`0xFA7`、`<string>` は文字列 or `%0.f`。描画は `0x590580`→`0x6FF8A0`。justify/wrap/描画順の本体は次便で確定する。

## 第四次 追補 v735（A-8 訂正・depth 化）`[確定(命令)]`／一部 `[部分確定]`

- **A-8-1 の撤回** `[確定(命令)(negative)]`: 「`0xFAB`=水平オフセット」は誤り。`0xFAB`=**depth**（v733 で名前確定）。`0x59272A` ブロックが書くのは次の 3 欄:
  - `edi+0x54` = 座標 A（非深度。layout 既定 0）
  - `edi+0x58` = **`GetFloat(0xFAB) × -0.008`**（変換後深度）
  - `edi+0x5c` = 座標 B（非深度。layout 既定 = 縦オフセット）
  - 生バイト: `0x592739 fmul [0xA68FD0]` → `0x592755/764/76f` の 3 store。`0x576670` の既定は `0x5767db/7e6/7f8`。
- **`-0.008` の単位** `[部分確定]`: depth を座標空間へ落とす固定スケール（depth 1 単位 = −0.008 座標単位）。8 site 共通（`0x57E8BD`/`0x57E9CC`/`0x57F743`/`0x584ABC`/`0x58F3AE`/`0x58F49D`/`0x5920C1`/`0x592739`）。**v744 訂正**: `0x57E7C0` の `0x57E8E3 fidiv [0xb06c50]` は **depth を割る式ではなく**、被除数は `0x57D7F0()`（aspect）の戻りで、結果は `+0x5c`（z）へ。`+1.0` は z の clamp 上下限。depth×-0.008 は `+0x58`（y）に直接入る（`0x57E8C3`→`0x57E958`）。→ **v735 の「fidiv は depth をクリップ z へ」を撤回**（詳細 `tmp/re/v744_e7c0_fidiv.md`）。
- **locus 鎖** `[確定(命令)]`: `0x588D90` は `+0x10` 親鎖を遡り、各祖先の子リストを `locus(0xFA6)==2.0`（`0xA379B4`）でゲートして `depth(0xFAB)` を累積。`0x589390` は同じ親鎖をルート直下まで遡る **鎖末端**（最深子ではない）。
- **B-1d base** `[確定(命令)]`: `0x5763CA` の `ebx` = **ctor**（`+0` BSString 代入 `0x5763A6 call 0x4028D0`、`+8/+0xc/+0x10/+0x14/+0x18` の int 列）。arg3（`0xFD5`）は 1 dword なので構造体ではない。`0xFD4`/`0xFD5` は ctor 入口で clamp 正規化（`<=0→INT_MAX`）後、tail が計算値で上書きし、戻り後に `0x576740/0x576743` が *arg2/*arg3（render ローカル E−0x9C/E−0x8C）へ書き戻す。`0xFD5` は SetFloat されず render も E−0x8C を読まないため trait は入力のまま（実質 dead output）。詳細 `tmp/re/v737_wrap_stop_trim.md`。
- 詳細・陰性対照・未確認は `tmp/re/v735_depth_and_fields.md`。B-2（`0xFD4` の分割ループ接続）には進んでいない。

## C 節（統合 2026-12-08: depth 適用点と描画順。由来 v738/v744）`[確定(命令)]`／一部 `[部分確定]`

- **`0x59277D` の consumer**: `[esi+0x24]` = **`NiNode`**（vtable `0xA7E38C`、RTTI `.?AVNiNode@@`）。`vtable+0x84`（`0xA7E410`）= **`0x70AF00` = `NiNode::AttachChild(NiAVObject*, bool)`**。子配列 `+0xac` へ append するだけで、`+0x54/58/5c` を直接読まない。`[確定(命令)]`
- **`+0x54/58/5c` = NiTransform translate x / y / z**（`0x708450`→`0x718A50`→`0x70FD10` 閉合で同定）。`[確定(命令)]`
- **depth は `+0x58`（y）**: `0x57E7C0` の `+0x58` は `GetFloat(0xFAB)×-0.008`（`0x57E8BD`/`0x57E8C3`→`0x57E958`）。`+0x5c`（z）は入力 z から aspect 系列を引いた座標値。`+0x54` は入力 x のまま。render（`0x592390`）も同型（`+0x54`←`0xFAD` x / `+0x58`←depth / `+0x5c`←`fchs(0xFAC)`）。
- **`0x57E8E3 fidiv [0xb06c50]` の帰属 = `[矛盾]`（v744 で決着）**: 被除数は **`0x57D7F0()`（aspect）の戻り**で **depth ではない**。結果は **`+0x5c`（z）**へ。→ **v735 の「fidiv は depth をクリップ z へ落とす」を撤回**。depth は `+0x58`（y）に直接入る。`[確定(命令)]`
- **`0xb06c4c/50` = viewport 幅/高**（`0x4983AC/B2`←`0xb06c5c/64`、D3D テクスチャ生成へ渡る）。`0xFD7`(pagenum) は render ローカル `E−0x28` に退避され depth 非読 → 独立。`[確定(命令)]`
- **描画順 = z バッファ寄与 / ソートキー否定**。depth は translate.y で、`z`（`+0x5c`）とは別成分。**v746 追記**: `+0x5c` の供給元は「対象自身の前回 `+0x5c` − `aspect2/H×[esp+0x14]`」（`0x57E834`/`0x57E8ED`）で **layout 縦ベースラインと別の派生物**。depth(`+0x58`) の Δ は `−0.008×depth`（微小）で z バッファ深さキーとして不自然。→ **`depth`(0xFAB) は描画順に寄与しない（別軸視差）** `[部分確定]`（UI カメラ向き未読）。第 1 `fidiv`(÷W, `0x57E853`) の結果は `[esp+0x30]`/`[esp+0x20]` 上書きで **dead**。詳細 `tmp/re/v746a_depth_order.md`。
- **v747 追記**: `+0x5c` は **入力駆動の累積** `z_new = clamp(z_old − (aspect2/H)·input2)`（`input2`=`0x403190(2)`=`[inputMgr+0x1b24]`。`0x403190` は **1 始まり getter**（`sub 1`×3）で `push 2`→`+0x1b24`。`+0x1b20..0x1b30`=current 入力軸、`+0x1b34..0x1b44`=previous。v748）。read 元は **tile の NiNode `[[tile+0x1c]+0x24]+0x5c`**（毎回読み直し）、`0x57E7C0` 呼び出し元 3 件。**クランプ付き・非単調**。→ 描画は tile の状態を毎フレーム書き換える（**純関数でない**）。`[部分確定]`
- **v746（xOBSE）**: trait 名は xOBSE `GameTiles.{h,cpp}` と全一致。`+0x54/58/5c`=`NiObjects.h m_localTranslate //054` で裏取り。**`Value::+0x1A` = `bIsNum`（0=string/1=number）**（v743 の「modified」を訂正）。`vtable+0x84`=`0x70AF00` の名前 `AttachChild` は **xOBSE に無く裏取り不能**（v738 の RTTI/挙動由来 `[部分確定]` を維持）。
- 詳細 `tmp/re/v738_depth_apply.md` / `tmp/re/v744_e7c0_fidiv.md`。

## B 節（統合 2026-12-08: 引数対応・分割規則・行数上限・`0xFD5` 不活性）

- 由来: v679（分割規則）／B-1b/残り4（引数↔絶対番地）／v736（B-2 適用点）／v737（B-3 停止/trim・`0xFD5` 初期化）。判定語は各項末尾に残す。

### B-1 引数対応と絶対番地 `[確定(命令)]`

- `0x576670` = **`ret 0x24`（stdcall 9 引数）**。生バイト `0x576A17 c2 24 00`。呼び出し元は render のみ（`0x592714`）。
- render 尾の 9 push → **arg2=`0xFD4`(ptr) / arg3=`0xFD5`(ptr) / arg4=0(窓開始) / arg5=`0xFD6`(val) / arg6=`0xFD1`(justify,val) / arg7=0xa / arg8=inout / arg9=1**。
- ctor `0x575610` フィールド: **`+8`=0xFD4 / `+0xc`=0xFD5 / `+0x14`=0xFD6 / `+0x10`=0 / `+0x1c`=0x0a**。
- **絶対番地**（E=render entry）: `0xFD4`=E−0x9C（store `0x592402 89 44 24 20`）/ `0xFD5`=E−0x8C（store `0x592417 89 44 24 30`）/ `0xFD6`=E−0x90（store `0x59242C 89 44 24 2c`）/ `0xFD1`=E−0x84（store `0x592441 89 44 24 38`）/ `0xFD7`=E−0x88。
- `0x4028D0` = `ret 8`（stdcall 2 引数）。

### B-2 分割規則 `[確定(命令)]`

- **閾値**: `0x576019 3b 58 08`（`cmp ebx,[eax+8]`=`0xFD4`）→ `0x57601C 0f 8e 04 02 00 00`（`jle 0x576226`）。**`幅 > 上限` のときだけ折る（排他）**。`jle` 側=`0x576226`＝分割しない（文字出力）。
- **候補**: 空白 `0x20`（`0x575FE1 80 7c 24 12 20`）と `~ 0x7E`（`0x575FFB 80 7c 24 12 7e`）の 2 種のみ。位置は後勝ち（`0x576011 89 74 24 3c`）。
- **空白折返し**: 空白位置を改行文字で置換（`0x5760E7 8a 4c 24 33` / `0x5760EB 88 0c 07`）。`[確定(命令)]`
- **`~` 折返し**: `"-\n"` を挿入（`0x576075 c6 45 01 0a` / `0x576079 c6 45 00 2d`）。`~` は非表示（`0x57622A 3c 7e` / `0x57622C 74 18`）、幅を戻す（`0x57600F 2b d8`）。`[確定(命令)]`
- **候補なし（語が長い）**: 文字分割で `-`＋改行を置く（`0x576176 c6 04 3e 0a` / `0x57617A c6 44 3e ff 2d`）。はみ出さない。`[確定(命令)]`
- **明示改行**: 改行文字=ctor+0x1c=`0x0a`（`0x575EEB 8b 54 24 1c` / `0x575EEF 8a 4a 1c` / `0x575EF2 3a c1`）。**幅判定より先**に処理（`0x575EFA`）、出力 `0x575F07 88 0c 3e`、行数+1 `0x575F5D 83 44 24 2c 01`。`[確定(命令)]`
- **タブ `0x09`**: `0x575F6B 3c 09`、75px タブストップ（`0x575F6F b8 b5 81 4e 1b` / `0x575F82 6b db 4b`）、**候補外**（`0x576273` へ）。`[確定(命令)]`
- **VT `0x0b`**: `0x575EE3 3c 0b` でスキップ。`[確定(命令)]`

### B-3 `wraplines` 停止と trim `[確定(命令)]`

- **停止**: `0x57625E 83 7c 24 5c 00`（上限 <=0 なら無視）→ `0x576265 8b 54 24 5c` → `0x576269 39 54 24 2c`（行数 vs 上限）→ `0x57626D 7e 04` → `0x576271 77 17`（`ja 0x57628A`）。**行数 > 上限（厳密超過・signed）かつ出力長 > 0** で停止。上限 slot = **E−1160**（`0x575C10 89 44 24 64` が ctor+0x14 を格納、`0x57625E` と同一）。
- **trim**: `0x57628A 8a 0c 3e` → `0x576291 3a 48 1c`（改行判定）→ 逆走査 `0x5762A0 83 ee 01` / `0x5762A3 38 04 3e` / `0x5762A6 75 f8` → `0x5762B0 c6 04 3e 00`（改行位置を NUL）。バッファ=出力 `edi`。**最後の改行まで戻す**。
- **記号なし**: NUL のみ（`-`/`…` を置く store は無い）。`[確定(命令)(negative)]`
- **残テキスト破棄**: 停止は `0x576271 ja 0x57628A`→`0x5762C8`。前進 `0x576273`（`[esp+0x44]+1`）を踏まない。次ページなし。`[確定(命令)]`
- **行数増加点**: `0x575F5D`（明示,+1）/ `0x576088`（`~`,+2）/ `0x576129`（空白,+1）/ `0x5761DB`（文字分割,+1）。
- **ctor+0xc** = trim 後高さ（`0x5762BD de e9` / `0x5762C4 89 44 24 24`）。行数ではない。

### B-4 `0xFD5`（wraplimit）完全不活性 `[確定(命令)(negative)]`

- `0x575B40` 内の `[+0xc]` は **`0x575B84 39 58 0c`（cmp）/ `0x575B89 89 50 0c`（mov INT_MAX）/ `0x5763CA 89 53 0c`（mov 高さ）の 3 件のみ**。**`mov reg,[...+0xc]` は 0 件**。
- **clamp は dead**: tail（`0x5763CA`、callee 内）が writeback（`0x576743`、戻り後）より先に ctor+0xc を高さで上書きする。clamp の INT_MAX はどこにも読まれない。
- **`[esp+0x24]` の初期化** = `0x575BA9 d9 80 50 08 00 00`（`fld [font+0x38->+0x850]`）→ `0x575BC4 89 44 24 1c`。slot は `[esp+0x24]`@`0x575F37` と同一 **E−1216**（esp=E−1244 / E−1252、差 8）。**行高の累積初期値はフォント縦メトリクス**で、ctor+0xc ではない。`[確定(命令)]`
- **比較なし**: `[esp+0x24]` は `cmp` に現れない。`0x575F51` の cmp は E−1212 の別 slot。`[確定(命令)(negative)]`
- render は `0xFD5` を **SetFloat しない**（`push 0xFD5` は getter `0x5923FB` の 1 site のみ）。ただし **レーン D（v739）の機械列挙で E−0x8C の値 read = 2 件**を確認: `0x592822 8b 4c 24 2c`（0 判定→0 なら `0x7FFFFFFF`）と `0x592947 db 44 24 2c`（`fild`→`0x592951 push 0xFCA`→`0x592956 call 0x58CEB0`）。→ **0xFD5 スロット（layout 高さ）は 0xFCA へ消費される**。`[確定(命令)]`（「出力未消費」は否定） **`[確定(命令)(negative)]`（2026-12-09 監査・v789）**: 「`0xFD5` スロットが `0xFCA` へ消費される（無条件）」は**不正確**。`E−0x8C→0xFCA` は両分岐共通だが、`0xFD5` が `E−0x8C` に入るのは **分岐 B（`ishtml>0` または `fontflag!=0`）のみ**（同ファイル `:705-706` が正）。分岐 A の `E−0x8C` は `0x576743` が layout 高さで上書きする。
- **分岐（v740）**: `0x5926A4 cmp bl,[esp+0x17]` / `0x5926A8 jne 0x592784` と `0x5926AE call 0x576A30` / `0x5926B3 cmp bl,[eax+0x14]` / `0x5926B6 jne 0x592784`。**分岐 A（fallthrough `0x5926BC`、`[esp+0x17]==0 && fontflag==0`）= `0x576670` を呼ぶ** / **分岐 B（`0x592784`）= 呼ばない**。`[確定(命令)]`
- **分岐 A の E−0x8C**: `0x576743 mov [esi],eax`（*arg3=E−0x8C ← ctor+0xc）で **layout 高さ**に上書きされ、`0x59277F jmp 0x592933` で `0x592822`/`0x592909` を飛ばす。→ `0xFCA` ← layout 高さ。`[確定(命令)]`
- **分岐 B の E−0x8C**: `0x576670` を呼ばないので `f2i(0xFD5)`（`0x592417`）のまま。`0x592822`→`0x592834`（E−0x2C）→ `0x59283D`（0→INT_MAX）→ `0x592909 89 44 24 34`（E−0x8C ← E−0x2C 正規化値）。→ `0xFCA` ← **正規化 `f2i(0xFD5)`**。`[確定(命令)]`
- **tail（合流 `0x592933`/`0x592947`）**: **`0xFCB` ← `f2i(0xFD4)`**（`0x592933 fild [E−0x9C]`→`0x59293D push 0xFCB`）、**`0xFCA` ← E−0x8C**（`0x592947 fild [E−0x8C]`→`0x592951 push 0xFCA`）。trait 名（v733/`trait_names.tsv`）: **`0xFCB`=width / `0xFCA`=height / `0xFEF`=pagecount（`0x5928FE push 0xFEF`）**。両分岐共通で**ゲート無し**。`[確定(命令)]`
- **分岐条件の意味（v741）**: `0xFD8` = **`ishtml`**（`0x58AB3E`）。`0x5924A3 fcomp [0xA2FAA8]`（=0.0）で `[esp+0x17] = (ishtml > 0)`。font 表 `+0x14` = byte フラグ（v724、init 0）。→ **分岐 B = 「ishtml>0 または fontflag!=0」＝計測せず宣言値採用**。`0x578C10` は **常に AL=1**（`0x578CBD ret 0x10`、`0x578CA8 mov al,1`）→ 早期終了は **死コード**（分岐 B は常に tail へ）。`[確定(命令)]`
- **正規化は非対称（v741）**: `E−0x8C`（height）の 0→INT_MAX は**分岐 B のみ**。`E−0x9C`（width）の <1→aspect 再計算（`0x592680`→`0x57D7A0`）は**分岐前**で両分岐。→ **分岐 B では `0xFD4` slot が `>=1` のとき生値のまま `0xFCB`（width）に入る**。`[確定(命令)]`
- **`0x58CEB0` = SetFloat ラッパ**（trait,float / `ret 8`）。内部 `0x58CA00` は **clamp 無し**（min/max 比較なし）だが、**`fucompp` で既存値と比較し、差分時のみ `+0x1a` に modified フラグを立てる**（`0x58CA06 c6 46 1a 01`）。旧記述「既存値 read 無しの素の SetFloat」は `[確定(命令)(negative)]` 撤回。`[確定(命令)]`（clamp 無し）、`[部分確定]`（`+0x1a` 読み手は未特定）

### B-5 未確定の持ち越し（1 箇所）

- `0xFD7`（pagenum）の consumer（t#227 持ち越し）。
- `ctor+0x18`（結果長）の他経路 read（`0x576670` は `+0x18` を読まず、BSString ヘッダ経由の見込み）。
- `E−140`（`0xFD5` の書き戻し先）の消費は **v739/v740 で閉止**（分岐 A=`0xFCA`←layout 高さ / 分岐 B=`0xFCA`←正規化 `f2i(0xFD5)`）。
- `0x9854C0`（trim のシフト）の引数順（dst/src/len）。
- `0x401E60`（realloc）の第 2 引数がバイト数かの契約。

### port 仕様 最終行（確定）

- **`0xFD5`（wraplimit）は入力としては完全不活性**（値ロード 0・比較 0・clamp dead）。`0xFCA`/`0xFCB` の書込みは次のとおり（`0x592933`/`0x59293D`、`0x592947`/`0x592951`）。
  - **通常経路（分岐 A、`0x576670` を呼ぶ）**: `0xFCA` ← **layout 高さ**（ctor+0xc の writeback `0x576743`）。`0xFD5` は不関与。
  - **layout スキップ経路（分岐 B）**: `0xFCA` ← **`f2i(0xFD5)`（0→INT_MAX）**。
  - `0xFCB` ← `f2i(0xFD4)`（両経路共通・無条件）。
  - **正規化は非対称**: height（E−0x8C）の 0→INT_MAX は分岐 B のみ。width（E−0x9C）の <1→aspect（`0x592680`→`0x57D7A0`＝`0xb06c4c/0xb06c50×960`）は分岐前（両分岐）。
  - → **分岐 B では `0xFD4` slot が `>=1` のとき生値のまま `0xFCB`（width）に入る**（`0xFD4 < 1` のときは aspect 由来の幅スケール）。
  - **`0x58CEB0` 相当は差分時のみ modified を立てる**（`fucompp` 比較、clamp 無し）。
  - → **`wraplimit` が高さとして効くのは「layout をスキップする条件（ishtml>0 または fontflag!=0）のみ」**。port は `0xFD8`(ishtml) と font フラグの 2 条件を実装する。
- **行数制御は `0xFD6`（wraplines）のハード停止と trim のみ**。超過時は最後の改行まで逆走査して NUL で切り、残テキストは破棄。省略記号なし。
- **`0x576A30`（font 表）は範囲チェック無し（OOB）**（v724）。port は必ず境界を入れる。
- **HAIR bit3 は色名ラベルの抑制のみ。候補除外に使わない**（v725）。
