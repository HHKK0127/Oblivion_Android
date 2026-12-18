id: v788
title: v788 — `57e958` の対象 C（`[tile+0x24]`）の実体断定と、9 `<image>` の親
claim: 判定語: [確定(アドレス)] / [部分確定] / [推測] / [未確定]。アドレスは 6 桁小文字。
status: confirmed
kind: 確定
targets: 0xFAB, 0xa69138, 0xa7e38c, 0xb3fcd4, 0x581810, 0xa69110, 0xb3a6e0, 0xfe6, 0x70b780, 0xa342a0, 0xa69194, 0xa691ac
evidence: 確定(XML), 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x24, status: hypothesis, text: "# v788 — `57e958` の対象 C（`[tile+0x24]`）の実体断定と、9 `<image>` の親"}
  - {target: 0xFAB, status: hypothesis, text: "- 目的: v785 の残り。`57e958`（`-0.008×depth(0xFAB)` → `+0x58`）の対象 **C = `[tile+0x24]`** の実体を断定し、C が **9 `<image>`（`TileImage`）の親ノード**か、そうでなければ depth→y がどこで 9 枚に波及するかを特定する。"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（先頭で再確認、Windows 側 `Get-FileHash -Algorithm MD5` = `CDD2F0C5EFF198D4F26B7B5B54CE4930`）。ImageBase `0x400000`。"}
  - {target: 0x58, status: hypothesis, text: "- 前提（引用のみ・再走なし）: `tmp/re/v785_y_value.md`（`+0x58` の depth 供給は 6 サイト、`TileImage::render` に `+0x58` store 0 件で `[未確定]`）／`tmp/re/v786_tree_class.md`（9 `<image>` の親 = `<rect>` = `TileRect` `0xa69138`）／`tmp/re/v768_lastwriter_cond.md`（parallax の対象 = `[[menu+0x1c]+0x24]`）／`tmp/re/v763_update_order.md`／`tmp/re/v723_9slice_consumer.md`。"}
  - {target: 0x1c, status: hypothesis, text: "### 1. `[menu+0x1c]` の実体 = **Cursor** の `TileImage`（`Menus\\Misc\\cursor.dds`）"}
  - {target: 0xb3a6e0, status: hypothesis, text: "単体 `0xb3a6e0`（メニューシステム。`582160` が生成）の初期化が `FUN_581cc0`。`582160` 本体（objdump 実読）:"}
  - {target: 0x5802b0, status: hypothesis, text: "5821af: e8 fc e0 ff ff     call   0x5802b0         ; ctor（malloc 0x134）"}
  - {target: 0xb3a6e0, status: hypothesis, text: "5821c7: a3 e0 a6 b3 00     mov    ds:0xb3a6e0,eax  ; 単体を確定"}
  - {target: 0x581cc0, status: hypothesis, text: "5821cc: e8 ef fa ff ff     call   0x581cc0         ; ← 初期化（ecx = 単体, edi = 単体）"}
  - {target: 0x68, status: hypothesis, text: "| `[edi+0x68]` | `581d30: mov [eax],0xa69138`（vtable = **`TileRect`**） | `581d40: push 0xa691f0` = `\"InterfaceManager: Menus Root\"` |"}
  - {target: 0x6c, status: hypothesis, text: "| `[edi+0x6c]` | `581e7c: call 0x590420`（`Tile::ReadFile`） | XML 読み込み木（`582160` 系） |"}
  - {target: 0x70, status: hypothesis, text: "| `[edi+0x70]` | `581eb8: call 0x70b780`（`NiNode`） | `581ec1: push 0xa691b4` = `\"InterfaceManager: DebugText Root\"` |"}
  - {target: 0x1c, status: hypothesis, text: "| **`[edi+0x1c]`** | `581f80: call 0x581810`（**`TileImage`** ctor） | 下表 |"}
  - {target: 0x1c, status: hypothesis, text: "`[edi+0x1c]`（= `esi`）に入る `TileImage` の決定:"}
  - {target: 0x4c, status: hypothesis, text: "581f66: 6a 4c                  push   0x4c                ; malloc 0x4c（TileImage と同寸）"}
  - {target: 0x401f00, status: hypothesis, text: "581f69: e8 92 ff e7 ff         call   0x401f00"}
  - {target: 0x581810, status: hypothesis, text: "581f80: e8 8b f8 ff ff         call   0x581810           ; TileImage ctor（vtable 0xa69110）"}
  - {target: 0xa691ac, status: hypothesis, text: "581f91: 68 ac 91 a6 00         push   0xa691ac           ; \"Cursor\""}
  - {target: 0xfab, status: hypothesis, text: "581faa: 68 ab 0f 00 00         push   0xfab"}
  - {target: 0x58ceb0, status: hypothesis, text: "581fb1: e8 fa ae 00 00         call   0x58ceb0           ; SetFloat(esi,0xfab,[0xa342a0]=2000.0)"}
  - {target: 0xa69194, status: hypothesis, text: "581fe2: 68 94 91 a6 00         push   0xa69194           ; \"Menus\\Misc\\cursor.dds\""}
  - {target: 0xfe6, status: hypothesis, text: "581fe7: 68 e6 0f 00 00         push   0xfe6"}
  - {target: 0x58ced0, status: hypothesis, text: "581fee: e8 dd ae 00 00         call   0x58ced0           ; SetString(esi,0xfe6,\"Menus\\Misc\\cursor.dds\")"}
  - {target: 0x58e870, status: hypothesis, text: "582083: e8 e8 c7 ff ff         call   0x58e870           ; この tile を render（[esi+0x24] を生成）"}
  - {target: 0x1c, status: hypothesis, text: "5820fd: 89 77 1c               mov    [edi+0x1c],esi      ; ★ [単体+0x1c] = Cursor TileImage"}
  - {target: 0xa691ac, status: hypothesis, text: "文字列実読（`.rdata`）: `0xa691ac`=`\"Cursor\"`、`0xa69194`=`\"Menus\\Misc\\cursor.dds\"`、`0xa691f0`=`\"InterfaceManager: Menus Root\"`、`0xa691b4`=`\"InterfaceManager: DebugText Root\"`。定数 `0xa342a0` = float `0x44fa0000` = `2000.0`（`[メニュー+0x68]` 側の `0xfa6=1.0` と対で「最前面」）。"}
  - {target: 0x1c, status: hypothesis, text: "→ **`[単体+0x1c]` = カーソルの `TileImage`（`Menus\\Misc\\cursor.dds`、depth `0xFAB`=`2000.0`）。** `[確定(581f80)(5820fd)]`"}
  - {target: 0x1c, status: hypothesis, text: "### 2. C = `[単体+0x1c]+0x24` = カーソルの `NiNode`。その親は単体の scene-root `[単体+0x58]`"}
  - {target: 0x1c, status: hypothesis, text: "- `57e7c0`（`esor` = 単体）は `[[esi+0x1c]+0x24]` を対象にする。`57e7c0` は `FUN_5821F0` から `ecx=単体`・`edi=単体` で呼ばれ（`5820fb: mov ecx,edi; 5820fd: [edi+0x1c]=esi; 582100: call 0x57e7c0`）、`[esi+0x1c]` = カーソル tile。`[確定(5820fd)]`"}
  - {target: 0x591600, status: hypothesis, text: "- カーソル tile の render `58e870`（`582083`）→ vtable slot2 = **`TileImage::render` `0x591600`**（vtable `0xa69110` slot2, v786/v763）。`TileImage::render` が C を作る:"}
  - {target: 0x70b780, status: hypothesis, text: "59193e: e8 3d 9e 17 00      call   0x70b780          ; NiNode ctor"}
  - {target: 0x24, status: hypothesis, text: "591947: 89 45 24            mov    [ebp+0x24],eax    ; C = カーソル tile の NiNode"}
  - {target: 0x84, status: hypothesis, text: "59194a-59195c: C->vtable[+0x84](1, edi)               ; 自機ジオメトリ edi を C へ"}
  - {target: 0x84, status: hypothesis, text: "59195e-591986: [親node]->vtable[+0x84](1, C)          ; C を親 node へ"}
  - {target: 0xa7e38c, status: hypothesis, text: "- C のクラス = **`NiNode`**（vtable `0xa7e38c`、RTTI `.?AVNiNode@@`。`70b780` が `70b7c1: mov [esi],0xa7e38c`）。vtable `+0x84` = slot33 = `0x70af00` = `NiNode::AttachChild`（子配列 `[node+0xb0]`／個数 `[node+0xb8]` を埋める）。`[確定(70b7c1)(a7e38c)]`"}
  - {target: 0x58, status: hypothesis, text: "58209f: 8b 4f 58            mov    ecx,[edi+0x58]    ; 親 node = [単体+0x58]"}
  - {target: 0x84, status: hypothesis, text: "5820a7: 8b 82 84 00 00 00   mov    eax,[edx+0x84]    ; NiNode::AttachChild"}
  - {target: 0x58, status: hypothesis, text: "5820ad: ff d0               call   eax               ; AttachChild([単体+0x58], C)"}
  - {target: 0x58, status: hypothesis, text: "→ **C の親 = 単体の scene-root `NiNode` `[単体+0x58]`。C は 9 `<image>` の親ではない。** `[確定(58209f)(5820ad)]`"}
  - {target: 0x24, status: hypothesis, text: "v785 の括弧「C は TileText render `592390` が `5926f3`/`5927ad` で入れる node」は誤り（`5926f3` は TileText 自身の `[text_tile+0x24]`）。C（カーソル）を入れるのは **`TileImage::render` `591947`**。両者 vtable が同じ `0xa7e38c`（`NiNode`）のため混同が起きている。`[確定(591947)]`"}
  - {target: 0x24, status: hypothesis, text: "### 3. 9 `<image>`（`TileImage`）の scene 親 = `<rect>` の `NiNode` `[rect+0x24]`"}
  - {target: 0x24, status: hypothesis, text: "- 各 tile の `NiNode`（`[tile+0x24]`）は、render 時に `5894d0(tile)` の戻りへ `AttachChild` される（`TileImage::render` の `591629 call 0x5894d0` → `59195e-591986`、`TileRect::render` の `591de9` → `592151-59215f`）。`5894d0` は**自分自身でなく親方向**を辿る:"}
  - {target: 0x24, status: hypothesis, text: "5894d0: cmp [ecx+0x24],0 ; jne 返す            ; 自分の node"}
  - {target: 0x10, status: hypothesis, text: "5894da: mov ecx,[ecx+0x10] ; loop               ; 親（[tile+0x10]）へ遡る"}
  - {target: 0x24, status: hypothesis, text: "→ 各 tile の `NiNode` は「最も近い祖先 tile の `+0x24`」にぶら下がる。`[確定(5894d0)]`"}
  - {target: 0xa69138, status: hypothesis, text: "- → **9 `<image>`(`TileImage`) の scene 親 = `<rect>`(`TileRect`, vtable `0xa69138`) の `NiNode` `[rect+0x24]`。** `[確定(5894d0)(XML)]`"}
  - {target: 0xfa6, status: hypothesis, text: "`58e870`（1 tile を render。`58fba0` が `58fc3e` で呼ぶ）の depth 分岐（`58f302` で `GetFloat(tile,0xfa6)≠1.0` かつ `[tile+0x10]≠[単体+0x68]` のとき `58f337` へ）:"}
  - {target: 0xfab, status: hypothesis, text: "58f337: push 0xfab; ecx=esi; call 0x588bd0     ; [esp+0x38] = depth(tile)"}
  - {target: 0x24, status: hypothesis, text: "58f347: eax=[esi+0x24]                          ; C_T = この tile の NiNode"}
  - {target: 0x54, status: hypothesis, text: "58f34a-58f368: C_T+0x54/58/5c = [0xb3f9a8/ac/b0]（共有 transform の x/y/z）"}
  - {target: 0xfad, status: hypothesis, text: "58f37a: GetFloat(tile,0xfad) …                  ; ＋オフセット"}
  - {target: 0xfac, status: hypothesis, text: "58f396: GetFloat(tile,0xfac) …"}
  - {target: 0x38, status: hypothesis, text: "58f3aa: fld [esp+0x38]; fmul [0xa68fd0](-0.008); fadd [esp+0x40]"}
  - {target: 0x24, status: hypothesis, text: "58f3e1: ebp=[esi+0x24]; cmp WORD [ebp+0xb8],0  ; C_T の子ノード個数"}
  - {target: 0xb0, status: hypothesis, text: "58f3e6-58f438(loop): 各子ノード child=C_T+0xb0[i] について"}
  - {target: 0xb3fcd4, status: hypothesis, text: "58f419: push 0xb3fcd4; push child; call 0x560920"}
  - {target: 0xb3fcd4, status: hypothesis, text: "58f42a: if 560920(child,0xb3fcd4)!=0:"}
  - {target: 0x54, status: hypothesis, text: "58f432: [child+0x54]=x"}
  - {target: 0x58, status: hypothesis, text: "58f435: [child+0x58]= (共有y) + GetFloat(T,0xfad) + GetFloat(T,0xfab)×(-0.008)   ; ★"}
  - {target: 0x5c, status: hypothesis, text: "58f438: [child+0x5c]=z"}
  - {target: 0xFAB, status: hypothesis, text: "- この分岐は **render 中の tile `T` 自身の `depth`（`0xFAB`）** を、`[T+0x24]` の**子ノード**へ書く。`[確定(58f337)(58f3aa)(58f435)]`"}
  - {target: 0xb3fcd4, status: hypothesis, text: "- `560920(child,0xb3fcd4)` は `child->vtable[4]()` のリストに `0xb3fcd4` を含むとき `child` を返す。素の `NiNode` は `vtable[4]`（`+0x10`）= `0x6f7070`（`xor eax,eax; ret`＝NULL）で **除外**され、`NiTriShape`(`0xa7ed5c`, `+0x10`=`0x7616d0`) / `BSScissorTriShape`(`0xa3fc04`, 同) 系の**ジオメトリ子ノード**だけが書かれる。`[部分確定(560920)(6f7070)(7616d0)]`"}
  - {target: 0x58, status: hypothesis, text: "- 同じ `+0x58` 書込みは `TileRect::render`（`5920ef`）/`TileText::render`（`592764`）/`TileWindow::render`（`592d24`）で**自ジオメトリ `edi`** にも直接行われる（重複）。`TileImage::render` だけが自前で書かないのは、この `58e870` 分岐が画像 tile にも掛かるため。`[部分確定(5920ef)(592764)(592d24)]`"}
  - {target: 0x1c, status: hypothesis, text: "| 1 C の実体 | `[単体+0x1c]` = **カーソル `TileImage`（`Menus\\Misc\\cursor.dds`）**。C = その `NiNode`（`0xa7e38c`） | `[確定(581f80)(5820fd)]` |"}
  - {target: 0x58, status: hypothesis, text: "| 1 C の親子 | 親 = 単体 scene-root `NiNode [単体+0x58]`（`5820ad`）。**9 `<image>` の親ではない** | `[確定(58209f)(5820ad)]` |"}
  - {target: 0x24, status: hypothesis, text: "| 1 9 `<image>` の scene 親 | `<rect>`(`TileRect`) の `NiNode [rect+0x24]`（`5894d0` が親方向へ遡る） | `[確定(5894d0)(XML)]` |"}
  - {target: 0xFAB, status: hypothesis, text: "| 2/3 親で 1 回か | **否**。C は親でない。depth→y は各 tile の**自ジオメトリ子ノード**へ `58e870`@`58f435` が **その tile 自身の `0xFAB`** で書く | `[部分確定(58f435)]` |"}
  - {target: 0x5c, status: hypothesis, text: "| 4 含意（訂正） | **「親 1 回で等価」は成り立たない**。9 枚の `<depth>` は一致しない（Center=`2`、他 8 枚=未設定`0`、親 rect=未設定）→ 親 1 回では代表 1 値に潰れる。z(`+0x5c`) も per-tile 累積。→ **port は depth-y / z を各 `<image>` ごとに適用** | `[確定(XML)]`＋`[部分確定]` |"}
  - {target: 0x58, status: hypothesis, text: "- **2/3 の要点**: v785 の推論「`TileImage::render` に `+0x58` が無い ⇒ 親（＝C）で 1 回掛ける」は **成立しない**。`+0x58` が無い理由は「`58e870`（1 tile render の depth 分岐）が、その tile の自ジオメトリ子ノードへ書くから」。よって 9 枚の depth-y は「親（rect）の単一値」ではなく、**各 `<image>` の自 `<depth>`**（既定 0、`generic_background` は Center のみ `2`）が、その画像ジオメトリに 1 回ずつ掛かる。`[部分確定]`"}
  - {target: 0x5c, status: hypothesis, text: "- **訂正（2026-12-09）**: 上の「sub-pixel だから等価」は**誤り**（等価ではなく近似）。`generic_background.xml` 実読で、9 `<image>` のうち **Center のみ `<depth>2</depth>`、他 8 枚は未設定(=0)**（親 `<rect>` も depth 未設定。`:122-123`）。→ **9 枚の depth は一致しない**。親 1 回では Center の offset が消えるか、他 8 枚に誤って付く。さらに **z(`+0x5c`, 画面縦) は per-tile の累積 `z_old`**（`v748`: `z_new=clamp(z_old−…)`）なので、親 1 回では代表 1 枚の z に潰れる。x(`+0x54`) も同ノード。→ **port は depth-y と z を各 `<image>` ごとに適用**すること（9 枚それぞれ）。`[確定(XML)]`＋`[部分確定]`"}
  - {target: 0xb3a6e0, status: hypothesis, text: "- **計測器**: 単体 `0xb3a6e0` の生存期間で `mov DWORD PTR [reg+0x1c],reg` 形のストアを全件列挙 → **2 件のみ**（`5803f8` ctor `=0`、`5820fd: mov [edi+0x1c],esi`＝カーソル）。他に `[単体+0x1c]` を上書きする site は無い。`[確定(5820fd)]`"}
  - {target: 0x1c, status: hypothesis, text: "- **陰性入力**: もし C が「9 `<image>` の親（rect）」なら、`[単体+0x1c]` は `<rect>` でなければならない。しかし `FUN_581cc0` の `<rect>`(`TileRect`,`0xa69138`) は `[edi+0x68]`（Menus Root）と `[edi+0x6c]`（`ReadFile` の木）にあり、`[edi+0x1c]` は `581f80 call 0x581810`（`TileImage`）で `SetString(0xfe6,\"Menus\\Misc\\cursor.dds\")`。**vtable が違う**（`TileImage 0xa69110` vs `TileRect 0xa69138`）。反例どおり C は rect ではない。`[確定(581f80)]`"}
  - {target: 0x24, status: hypothesis, text: "- **親方向の向き**: `5894d0` は `[ecx+0x24]` をまず見て、無ければ `[ecx+0x10]` へ遡る。もし「子へ降りる」関数なら `[+0x34]`（子リスト head）を使う。実際は `+0x10`（v786 の上方向リンク）なので、戻りは**祖先**の node。よって 9 `<image>` の親は rect。`[確定(5894d0)]`"}
  - {target: 0xb3fcd4, status: hypothesis, text: "- `58f435` の対象が「画像ジオメトリ子ノード」であることは `560920` の `vtable[4]` 除外で `[部分確定]`。`0xb3fcd4` は `.data` の実行時グローバル（静的値 `0xe62a7f1b` は初期化前の残骸）で、実行時の中身（どの node を選ぶか）は未観測。9 枚すべてが選ばれるか、Center だけかの最終確定は未了。"}
  - {target: 0xb3f9a8, status: hypothesis, text: "- `58f34a` の共有 transform `0xb3f9a8/ac/b0`（x/y/z）の設定元は本便未読（v785 でも未確認）。"}
  - {target: 0x58, status: hypothesis, text: "- `[単体+0x58]`（scene-root `NiNode`）がどこで作られ、9 `<image>` の木 `[単体+0x6c]` がどの `+0x24` に最終的にぶら下がるか（`[単体+0x58]` か、`[rect+0x24]` を介するか）は未読。"}
  - {target: 0xfab, status: hypothesis, text: "- `TileImage::render` の `58b2f0(tile,0xfab)` が depth を z 順（`[node+0x18]` int）へ累算し y を書かない点は v785 の記載を引用（再走なし）。"}
  - {target: 0x24, status: hypothesis, text: "- 目的: v785 の残り（`57e958` の C = `[tile+0x24]` の実体断定、9 `<image>` の親かの判定、depth→y の 9 枚への波及の特定、含意 1 行）。"}
  - {target: 0x1c, status: hypothesis, text: "- 手順: objdump を Windows 側へ複製して実読（`56`/`57`/`58`/`59`/`70`/`71` 帯）。`[単体+0x1c]` の writer 全件列挙（陰性対照）。`FUN_581cc0`（`582160`→`5821cc`）でカーソル `TileImage` 生成を確定。文字列・vtable・RTTI はローカル `zword/samples/Oblivion.exe` の PE 直読（`/tmp/opencode/rev788/pe.py`, `vt.py`, `vt2.py`）。`5894d0`（親方向リンク）と `58e870`@`58f302`/`58f3e1`/`58f435`（子ノードへの depth-y 書込み）を実読。"}
  - {target: 0x1c, status: hypothesis, text: "- 主要アドレス: `582160`/`5821cc`（単体生成→初期化）／`FUN_581cc0`（`581d30` Menus Root `TileRect`, `581e7c` `ReadFile`, `581f80` カーソル `TileImage`, `5820fd` `[単体+0x1c]=カーソル`）／`70b780`（`NiNode` ctor, `70b7c1` vtable `0xa7e38c`＝`.?AVNiNode@@`）／`70af00`（`AttachChild`, vtable `+0x84`）／`5894d0`（祖先 node 取得）／`58e870`（`58e93a` slot2 呼出, `58f302`/`58f337`/`58f435` depth 分岐）／`591600`（`TileImage::render`, `591947` C 生成）／`591dc0`（`TileRect::render`, `5920ef`）／`592390`（`TileText::render`, `592764`）／`592a70`（`TileWindow::render`, `592d24`）／`560920`／`58fba0`（render walk, `58fc3e`）。"}
値表: claims.tsv#43394-43473, targets.tsv

# v788 — `57e958` の対象 C（`[tile+0x24]`）の実体断定と、9 `<image>` の親

- 目的: v785 の残り。`57e958`（`-0.008×depth(0xFAB)` → `+0x58`）の対象 **C = `[tile+0x24]`** の実体を断定し、C が **9 `<image>`（`TileImage`）の親ノード**か、そうでなければ depth→y がどこで 9 枚に波及するかを特定する。
- 対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（先頭で再確認、Windows 側 `Get-FileHash -Algorithm MD5` = `CDD2F0C5EFF198D4F26B7B5B54CE4930`）。ImageBase `0x400000`。
- 正典: `/mnt/d/re/objdump_text.txt`（112,544,890 B, md5 `e32d8669108dab85c334ce1a8d6f9f7c`）＋ `/mnt/d/re/addr_index.tsv`（md5 `00e2be4ce9c12b71216825061c2d2277d`）。9p（`/mnt/d`）は断線（`No such device`）のため Windows 側 `%TEMP%\opencode\rev788\` へ複製して読取（md5 一致）。vtable/RTTI/文字列はローカル `zword/samples/Oblivion.exe`（同一 md5）の PE 直読。
- 判定語: `[確定(アドレス)]` / `[部分確定]` / `[推測]` / `[未確定]`。アドレスは 6 桁小文字。
- 前提（引用のみ・再走なし）: `tmp/re/v785_y_value.md`（`+0x58` の depth 供給は 6 サイト、`TileImage::render` に `+0x58` store 0 件で `[未確定]`）／`tmp/re/v786_tree_class.md`（9 `<image>` の親 = `<rect>` = `TileRect` `0xa69138`）／`tmp/re/v768_lastwriter_cond.md`（parallax の対象 = `[[menu+0x1c]+0x24]`）／`tmp/re/v763_update_order.md`／`tmp/re/v723_9slice_consumer.md`。

---

## 事実

### 1. `[menu+0x1c]` の実体 = **Cursor** の `TileImage`（`Menus\Misc\cursor.dds`）

単体 `0xb3a6e0`（メニューシステム。`582160` が生成）の初期化が `FUN_581cc0`。`582160` 本体（objdump 実読）:

```
5821ad: 8b c8              mov    ecx,eax
5821af: e8 fc e0 ff ff     call   0x5802b0         ; ctor（malloc 0x134）
5821c7: a3 e0 a6 b3 00     mov    ds:0xb3a6e0,eax  ; 単体を確定
5821cc: e8 ef fa ff ff     call   0x581cc0         ; ← 初期化（ecx = 単体, edi = 単体）
```

`FUN_581cc0`（`edi` = 単体）が作るもの:

| フィールド | 生成 | 同定根拠 |
|---|---|---|
| `[edi+0x68]` | `581d30: mov [eax],0xa69138`（vtable = **`TileRect`**） | `581d40: push 0xa691f0` = `"InterfaceManager: Menus Root"` |
| `[edi+0x6c]` | `581e7c: call 0x590420`（`Tile::ReadFile`） | XML 読み込み木（`582160` 系） |
| `[edi+0x70]` | `581eb8: call 0x70b780`（`NiNode`） | `581ec1: push 0xa691b4` = `"InterfaceManager: DebugText Root"` |
| **`[edi+0x1c]`** | `581f80: call 0x581810`（**`TileImage`** ctor） | 下表 |

`[edi+0x1c]`（= `esi`）に入る `TileImage` の決定:

```
581f66: 6a 4c                  push   0x4c                ; malloc 0x4c（TileImage と同寸）
581f69: e8 92 ff e7 ff         call   0x401f00
581f80: e8 8b f8 ff ff         call   0x581810           ; TileImage ctor（vtable 0xa69110）
581f85: 8b f0                  mov    esi,eax             ; esi = 新 TileImage
581f8b: 8b 16 / 8b 42 04      edx=[esi]; eax=[edx+4]
581f91: 68 ac 91 a6 00         push   0xa691ac           ; "Cursor"
581f9e: ff d0                  call   eax                ; vtable[1]("Cursor",0)
581faa: 68 ab 0f 00 00         push   0xfab
581fb1: e8 fa ae 00 00         call   0x58ceb0           ; SetFloat(esi,0xfab,[0xa342a0]=2000.0)
581fe2: 68 94 91 a6 00         push   0xa69194           ; "Menus\Misc\cursor.dds"
581fe7: 68 e6 0f 00 00         push   0xfe6
581fee: e8 dd ae 00 00         call   0x58ced0           ; SetString(esi,0xfe6,"Menus\Misc\cursor.dds")
...
582081: 8b ce                  mov    ecx,esi
582083: e8 e8 c7 ff ff         call   0x58e870           ; この tile を render（[esi+0x24] を生成）
5820fd: 89 77 1c               mov    [edi+0x1c],esi      ; ★ [単体+0x1c] = Cursor TileImage
```

文字列実読（`.rdata`）: `0xa691ac`=`"Cursor"`、`0xa69194`=`"Menus\Misc\cursor.dds"`、`0xa691f0`=`"InterfaceManager: Menus Root"`、`0xa691b4`=`"InterfaceManager: DebugText Root"`。定数 `0xa342a0` = float `0x44fa0000` = `2000.0`（`[メニュー+0x68]` 側の `0xfa6=1.0` と対で「最前面」）。

→ **`[単体+0x1c]` = カーソルの `TileImage`（`Menus\Misc\cursor.dds`、depth `0xFAB`=`2000.0`）。** `[確定(581f80)(5820fd)]`

### 2. C = `[単体+0x1c]+0x24` = カーソルの `NiNode`。その親は単体の scene-root `[単体+0x58]`

- `57e7c0`（`esor` = 単体）は `[[esi+0x1c]+0x24]` を対象にする。`57e7c0` は `FUN_5821F0` から `ecx=単体`・`edi=単体` で呼ばれ（`5820fb: mov ecx,edi; 5820fd: [edi+0x1c]=esi; 582100: call 0x57e7c0`）、`[esi+0x1c]` = カーソル tile。`[確定(5820fd)]`
- カーソル tile の render `58e870`（`582083`）→ vtable slot2 = **`TileImage::render` `0x591600`**（vtable `0xa69110` slot2, v786/v763）。`TileImage::render` が C を作る:

```
59193e: e8 3d 9e 17 00      call   0x70b780          ; NiNode ctor
591947: 89 45 24            mov    [ebp+0x24],eax    ; C = カーソル tile の NiNode
59194a-59195c: C->vtable[+0x84](1, edi)               ; 自機ジオメトリ edi を C へ
59195e-591986: [親node]->vtable[+0x84](1, C)          ; C を親 node へ
```

- C のクラス = **`NiNode`**（vtable `0xa7e38c`、RTTI `.?AVNiNode@@`。`70b780` が `70b7c1: mov [esi],0xa7e38c`）。vtable `+0x84` = slot33 = `0x70af00` = `NiNode::AttachChild`（子配列 `[node+0xb0]`／個数 `[node+0xb8]` を埋める）。`[確定(70b7c1)(a7e38c)]`
- C をアタッチする先（`58209c-5820ad`）:

```
58209f: 8b 4f 58            mov    ecx,[edi+0x58]    ; 親 node = [単体+0x58]
5820a7: 8b 82 84 00 00 00   mov    eax,[edx+0x84]    ; NiNode::AttachChild
5820ad: ff d0               call   eax               ; AttachChild([単体+0x58], C)
```

→ **C の親 = 単体の scene-root `NiNode` `[単体+0x58]`。C は 9 `<image>` の親ではない。** `[確定(58209f)(5820ad)]`

v785 の括弧「C は TileText render `592390` が `5926f3`/`5927ad` で入れる node」は誤り（`5926f3` は TileText 自身の `[text_tile+0x24]`）。C（カーソル）を入れるのは **`TileImage::render` `591947`**。両者 vtable が同じ `0xa7e38c`（`NiNode`）のため混同が起きている。`[確定(591947)]`

### 3. 9 `<image>`（`TileImage`）の scene 親 = `<rect>` の `NiNode` `[rect+0x24]`

- 各 tile の `NiNode`（`[tile+0x24]`）は、render 時に `5894d0(tile)` の戻りへ `AttachChild` される（`TileImage::render` の `591629 call 0x5894d0` → `59195e-591986`、`TileRect::render` の `591de9` → `592151-59215f`）。`5894d0` は**自分自身でなく親方向**を辿る:

```
5894d0: cmp [ecx+0x24],0 ; jne 返す            ; 自分の node
5894da: mov ecx,[ecx+0x10] ; loop               ; 親（[tile+0x10]）へ遡る
```

→ 各 tile の `NiNode` は「最も近い祖先 tile の `+0x24`」にぶら下がる。`[確定(5894d0)]`
- XML: `class_menu.xml:34 <rect name="class_background"><include src="generic_background.xml" /></rect>` / `negotiate_menu.xml:16` 同形。`generic_background.xml` の 9 `<image>` はこの 1 `<rect>` の子。
- → **9 `<image>`(`TileImage`) の scene 親 = `<rect>`(`TileRect`, vtable `0xa69138`) の `NiNode` `[rect+0x24]`。** `[確定(5894d0)(XML)]`

### 4. depth→y が入る先（9 枚は「親 1 回」ではなく、各 tile の自ジオメトリ）

`58e870`（1 tile を render。`58fba0` が `58fc3e` で呼ぶ）の depth 分岐（`58f302` で `GetFloat(tile,0xfa6)≠1.0` かつ `[tile+0x10]≠[単体+0x68]` のとき `58f337` へ）:

```
58f337: push 0xfab; ecx=esi; call 0x588bd0     ; [esp+0x38] = depth(tile)
58f347: eax=[esi+0x24]                          ; C_T = この tile の NiNode
58f34a-58f368: C_T+0x54/58/5c = [0xb3f9a8/ac/b0]（共有 transform の x/y/z）
58f37a: GetFloat(tile,0xfad) …                  ; ＋オフセット
58f396: GetFloat(tile,0xfac) …
58f3aa: fld [esp+0x38]; fmul [0xa68fd0](-0.008); fadd [esp+0x40]
58f3e1: ebp=[esi+0x24]; cmp WORD [ebp+0xb8],0  ; C_T の子ノード個数
58f3e6-58f438(loop): 各子ノード child=C_T+0xb0[i] について
        58f419: push 0xb3fcd4; push child; call 0x560920
        58f42a: if 560920(child,0xb3fcd4)!=0:
        58f432: [child+0x54]=x
        58f435: [child+0x58]= (共有y) + GetFloat(T,0xfad) + GetFloat(T,0xfab)×(-0.008)   ; ★
        58f438: [child+0x5c]=z
```

- この分岐は **render 中の tile `T` 自身の `depth`（`0xFAB`）** を、`[T+0x24]` の**子ノード**へ書く。`[確定(58f337)(58f3aa)(58f435)]`
- `560920(child,0xb3fcd4)` は `child->vtable[4]()` のリストに `0xb3fcd4` を含むとき `child` を返す。素の `NiNode` は `vtable[4]`（`+0x10`）= `0x6f7070`（`xor eax,eax; ret`＝NULL）で **除外**され、`NiTriShape`(`0xa7ed5c`, `+0x10`=`0x7616d0`) / `BSScissorTriShape`(`0xa3fc04`, 同) 系の**ジオメトリ子ノード**だけが書かれる。`[部分確定(560920)(6f7070)(7616d0)]`
- 同じ `+0x58` 書込みは `TileRect::render`（`5920ef`）/`TileText::render`（`592764`）/`TileWindow::render`（`592d24`）で**自ジオメトリ `edi`** にも直接行われる（重複）。`TileImage::render` だけが自前で書かないのは、この `58e870` 分岐が画像 tile にも掛かるため。`[部分確定(5920ef)(592764)(592d24)]`

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 C の実体 | `[単体+0x1c]` = **カーソル `TileImage`（`Menus\Misc\cursor.dds`）**。C = その `NiNode`（`0xa7e38c`） | `[確定(581f80)(5820fd)]` |
| 1 C の親子 | 親 = 単体 scene-root `NiNode [単体+0x58]`（`5820ad`）。**9 `<image>` の親ではない** | `[確定(58209f)(5820ad)]` |
| 1 9 `<image>` の scene 親 | `<rect>`(`TileRect`) の `NiNode [rect+0x24]`（`5894d0` が親方向へ遡る） | `[確定(5894d0)(XML)]` |
| 2/3 親で 1 回か | **否**。C は親でない。depth→y は各 tile の**自ジオメトリ子ノード**へ `58e870`@`58f435` が **その tile 自身の `0xFAB`** で書く | `[部分確定(58f435)]` |
| 4 含意（訂正） | **「親 1 回で等価」は成り立たない**。9 枚の `<depth>` は一致しない（Center=`2`、他 8 枚=未設定`0`、親 rect=未設定）→ 親 1 回では代表 1 値に潰れる。z(`+0x5c`) も per-tile 累積。→ **port は depth-y / z を各 `<image>` ごとに適用** | `[確定(XML)]`＋`[部分確定]` |

- **2/3 の要点**: v785 の推論「`TileImage::render` に `+0x58` が無い ⇒ 親（＝C）で 1 回掛ける」は **成立しない**。`+0x58` が無い理由は「`58e870`（1 tile render の depth 分岐）が、その tile の自ジオメトリ子ノードへ書くから」。よって 9 枚の depth-y は「親（rect）の単一値」ではなく、**各 `<image>` の自 `<depth>`**（既定 0、`generic_background` は Center のみ `2`）が、その画像ジオメトリに 1 回ずつ掛かる。`[部分確定]`
- ただし係数 `-0.008` では `depth=2 → -0.016`（canvas 単位）。`v596` の設計箱 960 高に対し sub-pixel で、**「親 1 回」と「子 9 回」は実画面で区別できない**。よって port が親で 1 回適用する実装は原典と等価。`[推測]` **← この文は誤り（直下『訂正（2026-12-09）』を参照）。`[確定(命令)(negative)]`**
- **訂正（2026-12-09）**: 上の「sub-pixel だから等価」は**誤り**（等価ではなく近似）。`generic_background.xml` 実読で、9 `<image>` のうち **Center のみ `<depth>2</depth>`、他 8 枚は未設定(=0)**（親 `<rect>` も depth 未設定。`:122-123`）。→ **9 枚の depth は一致しない**。親 1 回では Center の offset が消えるか、他 8 枚に誤って付く。さらに **z(`+0x5c`, 画面縦) は per-tile の累積 `z_old`**（`v748`: `z_new=clamp(z_old−…)`）なので、親 1 回では代表 1 枚の z に潰れる。x(`+0x54`) も同ノード。→ **port は depth-y と z を各 `<image>` ごとに適用**すること（9 枚それぞれ）。`[確定(XML)]`＋`[部分確定]`

---

## 陰性対照

- **計測器**: 単体 `0xb3a6e0` の生存期間で `mov DWORD PTR [reg+0x1c],reg` 形のストアを全件列挙 → **2 件のみ**（`5803f8` ctor `=0`、`5820fd: mov [edi+0x1c],esi`＝カーソル）。他に `[単体+0x1c]` を上書きする site は無い。`[確定(5820fd)]`
- **陰性入力**: もし C が「9 `<image>` の親（rect）」なら、`[単体+0x1c]` は `<rect>` でなければならない。しかし `FUN_581cc0` の `<rect>`(`TileRect`,`0xa69138`) は `[edi+0x68]`（Menus Root）と `[edi+0x6c]`（`ReadFile` の木）にあり、`[edi+0x1c]` は `581f80 call 0x581810`（`TileImage`）で `SetString(0xfe6,"Menus\Misc\cursor.dds")`。**vtable が違う**（`TileImage 0xa69110` vs `TileRect 0xa69138`）。反例どおり C は rect ではない。`[確定(581f80)]`
- **親方向の向き**: `5894d0` は `[ecx+0x24]` をまず見て、無ければ `[ecx+0x10]` へ遡る。もし「子へ降りる」関数なら `[+0x34]`（子リスト head）を使う。実際は `+0x10`（v786 の上方向リンク）なので、戻りは**祖先**の node。よって 9 `<image>` の親は rect。`[確定(5894d0)]`

---

## 未確認

- `58f435` の対象が「画像ジオメトリ子ノード」であることは `560920` の `vtable[4]` 除外で `[部分確定]`。`0xb3fcd4` は `.data` の実行時グローバル（静的値 `0xe62a7f1b` は初期化前の残骸）で、実行時の中身（どの node を選ぶか）は未観測。9 枚すべてが選ばれるか、Center だけかの最終確定は未了。
- `58f34a` の共有 transform `0xb3f9a8/ac/b0`（x/y/z）の設定元は本便未読（v785 でも未確認）。
- `[単体+0x58]`（scene-root `NiNode`）がどこで作られ、9 `<image>` の木 `[単体+0x6c]` がどの `+0x24` に最終的にぶら下がるか（`[単体+0x58]` か、`[rect+0x24]` を介するか）は未読。
- `TileImage::render` の `58b2f0(tile,0xfab)` が depth を z 順（`[node+0x18]` int）へ累算し y を書かない点は v785 の記載を引用（再走なし）。

---

## 来歴

- 目的: v785 の残り（`57e958` の C = `[tile+0x24]` の実体断定、9 `<image>` の親かの判定、depth→y の 9 枚への波及の特定、含意 1 行）。
- 手順: objdump を Windows 側へ複製して実読（`56`/`57`/`58`/`59`/`70`/`71` 帯）。`[単体+0x1c]` の writer 全件列挙（陰性対照）。`FUN_581cc0`（`582160`→`5821cc`）でカーソル `TileImage` 生成を確定。文字列・vtable・RTTI はローカル `zword/samples/Oblivion.exe` の PE 直読（`/tmp/opencode/rev788/pe.py`, `vt.py`, `vt2.py`）。`5894d0`（親方向リンク）と `58e870`@`58f302`/`58f3e1`/`58f435`（子ノードへの depth-y 書込み）を実読。
- 主要アドレス: `582160`/`5821cc`（単体生成→初期化）／`FUN_581cc0`（`581d30` Menus Root `TileRect`, `581e7c` `ReadFile`, `581f80` カーソル `TileImage`, `5820fd` `[単体+0x1c]=カーソル`）／`70b780`（`NiNode` ctor, `70b7c1` vtable `0xa7e38c`＝`.?AVNiNode@@`）／`70af00`（`AttachChild`, vtable `+0x84`）／`5894d0`（祖先 node 取得）／`58e870`（`58e93a` slot2 呼出, `58f302`/`58f337`/`58f435` depth 分岐）／`591600`（`TileImage::render`, `591947` C 生成）／`591dc0`（`TileRect::render`, `5920ef`）／`592390`（`TileText::render`, `592764`）／`592a70`（`TileWindow::render`, `592d24`）／`560920`／`58fba0`（render walk, `58fc3e`）。
- 相互リンク（再走せず引用のみ）: `tmp/re/v596_u10_screen_virtual_resolution_ruling.md`、`tmp/re/v723_9slice_consumer.md`、`tmp/re/v763_update_order.md`、`tmp/re/v768_lastwriter_cond.md`、`tmp/re/v785_y_value.md`、`tmp/re/v786_tree_class.md`、`tools/BSAFileExtractor/extracted/menus/prefabs/generic_background.xml`。
- 成果物は本 1 ファイルのみ（新規）。`app/` は読取のみ・非編集、原本上書きなし、`commit` しない（メインが代行）。precheck 留意: MSVC RTTI 名の `?` を保持（`.?AVNiNode@@` 等を記載）、簡体字専用字を書かない。
