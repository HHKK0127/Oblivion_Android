id: v863
title: ab_misc_130 — RE レーン AB（低優先）5 件
claim: 判定語彙: [確定(命令)] / [確定(データ)] / [確定(XML)] / [部分確定] / [未確定]。推測は 推定:。範囲は半開区間。
status: confirmed
kind: 確定
targets: 0x58E870, 0x58bd50, 0xfca, 0x592390, 0x5CA010, 0x583E30, 0x58bee0, 0xfae, 0xfef, 0x585410, 0xb3b0b0, 0x577c10
evidence: 確定(命令), 確定(データ), 確定(XML), 部分確定, 未確定
created: 2026-12-11
split: none
claims:
  - {target: 0x585410, status: hypothesis, text: "### 1. `0x585410`（名前→template/tile lookup）— 未発見時は null、生成しない"}
  - {target: 0x585410, status: hypothesis, text: "- 署名 `[確定(命令)]`: `0x585410` は SEH プロローグ付き、`ret 0xc`（3 引数）。`ecx`=this（探索コンテナ）、`arg1`=`[esp+0x24]`（実体化先の owner）、`arg2`=`[esp+0x28]`（探索する名前 `char*`）、`arg3`=`[esp+0x2c]`（非 0 なら `[ecx+0x10]` に格納）。"}
  - {target: 0x98262d, status: hypothesis, text: "- 探索ループ `[確定(命令)]`: `585441 lea edi,[ecx+8]` を起点に `585450 mov esi,[edi]` → `esi==0` なら次セル `58547b mov edi,[edi+4]`。`esi!=0` かつ `arg2!=0` なら `585462 call 0x98262d`（strcmp 相当）で `node->[0]` と名前比較。一致（`585479 je 0x585482`）で脱出。"}
  - {target: 0x58551a, status: hypothesis, text: "- **未発見 = null** `[確定(命令)]`: 終端セルで `esi==0` → `585484 je 0x58551a` → `58551a mov eax,ebp`（`ebp` は `585438 xor ebp,ebp` で 0）→ **戻り値 0**。生成しない。"}
  - {target: 0x14, status: hypothesis, text: "- 発見時の実体化 `[確定(命令)]`: `585490 push 0x14; 585492 call 0x401f00`（0x14B 確保）→ `5854aa call 0x58cd30`、`5854dc call 0x590330`（arg1 へ結合）、`5854e6 call 0x58cf40`（初期化）→ `585516 mov eax,edi` で新規オブジェクトを返す。"}
  - {target: 0x4028d0, status: hypothesis, text: "- 呼出は **68 サイト** `[確定(命令)]`。名前リテラルの実体（`0x4028d0`=文字列代入の引数、または `push imm`）を解決 `[確定(データ)]`:"}
  - {target: 0xa6b1f4, status: hypothesis, text: "- `0xa6b1f4`=`effect_template` / `0xa6b4e0`=`class_template` / `0xa6b608`=`item_template` / `0xa6b748`=`controls_template` / `0xa6b8c8`=`topic_template` / `0xa6bf8c`=`hudmain_compass_icon` / `0xa6d2dc`=`race_template_pane` / `0xa6d318`=`race_template_toggle`。"}
  - {target: 0x5c4630, status: hypothesis, text: "- よって実体は「UI **template 名**→タイル実体化」。inventory の item ではなく、`race_template_button/toggle/slider/text`（`docs/chargen_ui_spec.md` §5）等の template 名。`race_template_toggle` を参照する関数は `0x5c4630`（`call 0x585410` は `0x5c467b`）。"}
  - {target: 0x593b96, status: hypothesis, text: "例A `0x593b96`（`effect_template`）:"}
  - {target: 0xa6b1f4, status: hypothesis, text: "593b6a  push 0xa6b1f4            ; \"effect_template\""}
  - {target: 0x1c, status: hypothesis, text: "593b6f  lea ecx,[esp+0x1c]"}
  - {target: 0x4028d0, status: hypothesis, text: "593b81  call 0x4028d0            ; 文字列代入"}
  - {target: 0x14, status: hypothesis, text: "593b86  mov eax,[esp+0x14]"}
  - {target: 0x50, status: hypothesis, text: "593b8c  push esi                 ; esi=[ebp+0x50] = arg1(owner)"}
  - {target: 0x585410, status: hypothesis, text: "593b96  call 0x585410"}
  - {target: 0x593c56, status: hypothesis, text: "593b9f  je 0x593c56              ; null → 後始末へ"}
  - {target: 0x597218, status: hypothesis, text: "例B `0x597218`（`class_template`）:"}
  - {target: 0x0, status: hypothesis, text: "59720a  push 0x0"}
  - {target: 0xa6b4e0, status: hypothesis, text: "59720c  push 0xa6b4e0            ; \"class_template\""}
  - {target: 0x28, status: hypothesis, text: "597211  push ecx                 ; ecx=[ebx+0x28] = arg1"}
  - {target: 0x585410, status: hypothesis, text: "597218  call 0x585410"}
  - {target: 0x59731a, status: hypothesis, text: "597221  je 0x59731a              ; null → 59731a: xor eax,eax; ret 0x10"}
  - {target: 0x59910e, status: hypothesis, text: "例C `0x59910e`（`item_template`）:"}
  - {target: 0x0, status: hypothesis, text: "599101  push 0x0"}
  - {target: 0xa6b608, status: hypothesis, text: "5990d7/599103 push 0xa6b608      ; \"item_template\""}
  - {target: 0x30, status: hypothesis, text: "599102  push ebp                 ; ebp=[esi+0x30] = arg1"}
  - {target: 0x585410, status: hypothesis, text: "59910e  call 0x585410"}
  - {target: 0x5991bd, status: hypothesis, text: "599117  je 0x5991bd              ; null → 分岐"}
  - {target: 0x59bbfe, status: hypothesis, text: "（他に `0x59bbfe`=`controls_template` も同型。）"}
  - {target: 0xFF0, status: hypothesis, text: "### 2. `xdefault`(0xFF0) — slot4 の基底は `0x60CF60`（no-op）、`0x57FC0A` はその dispatch"}
  - {target: 0xff0, status: hypothesis, text: "- 登録 `[確定(データ)]`: `58af29 push 0xff0` / `58af2e push 0xa6a250 \"xdefault\"` / `58af35 call 0x58a0a0`（名前→値表挿入）。→ `0xFF0=\"xdefault\"`。"}
  - {target: 0x57FC0A, status: hypothesis, text: "- `0x57FC0A` の実体 `[確定(命令)]`（`tmp/re/v798_xdefault.md` §F4 と一致）:"}
  - {target: 0x88, status: hypothesis, text: "57fbdb  mov ecx,[esi+0x88]   ; child"}
  - {target: 0x5898f0, status: hypothesis, text: "57fbe1  call 0x5898f0        ; ebx = Menu オブジェクト（戻り [+0x44]）"}
  - {target: 0x10, status: hypothesis, text: "57fbf8  add edi,0x10         ; slot4"}
  - {target: 0xfa8, status: hypothesis, text: "57fbf1  push 0xfa8           ; \"id\""}
  - {target: 0x588bd0, status: hypothesis, text: "57fbfb  call 0x588bd0        ; GetFloat(child, 0xFA8=id)"}
  - {target: 0x9828c0, status: hypothesis, text: "57fc00  call 0x9828c0        ; float→int"}
  - {target: 0x57FC0A, status: hypothesis, text: "→ `0x57FC0A` は **`[Menu vtable+0x10]`（slot4）の間接呼出**で、規約は `slot4(Menu* this, int id, Tile* child)`（thiscall、`ret 8`）。"}
  - {target: 0x60CF60, status: hypothesis, text: "- slot4 の**基底実装 = `0x60CF60`** `[確定(データ)]`: 実バイト `c2 08 00` = `ret 0x8`（空スタブ）。基底 `Menu` の vtable `0xA696DC` の slot3/slot4 は `0x60CF60`。"}
  - {target: 0xA6, status: hypothesis, text: "- 代表上書き（per-menu の slot4）`[確定(データ)]`（`0xA6xxxx` 直読。`0xA6D9DC→0x5DBBD0` は当方でも独立再読一致）:"}
  - {target: 0x10, status: hypothesis, text: "| Menu | vtable | slot4 `+0x10` |"}
  - {target: 0xA696DC, status: hypothesis, text: "| Menu（基底） | `0xA696DC` | `0x60CF60`（no-op） |"}
  - {target: 0xA6B334, status: hypothesis, text: "| BookMenu | `0xA6B334` | `0x60CF60` |"}
  - {target: 0xA6B1B4, status: hypothesis, text: "| AlchemyMenu | `0xA6B1B4` | `0x593370` |"}
  - {target: 0xA6B49C, status: hypothesis, text: "| ClassMenu | `0xA6B49C` | `0x597170` |"}
  - {target: 0xA6BD0C, status: hypothesis, text: "| GameplayMenu | `0xA6BD0C` | `0x5A3B90` |"}
  - {target: 0xA6D9DC, status: hypothesis, text: "| StatsMenu | `0xA6D9DC` | `0x5DBBD0` |"}
  - {target: 0x5D61D0, status: hypothesis, text: "| SkillsMenu | — | `0x5D61D0` |"}
  - {target: 0xA6A09C, status: hypothesis, text: "| VideoMenu | `0xA6A09C` | `0x5DDC60` |"}
  - {target: 0x57FC0A, status: hypothesis, text: "- `0x57FC0A` との関係 `[確定(命令)]`: `0x57F7A0` 内で `57fb99 GetFloat(child,0xFF0=xdefault)` を float 0.0（`0xa2faa8 = 00 00 00 00`）と比較し、`xdefault>0` のときだけ `[esi+0x8c]++`→`0x57d300(child,0xff0,counter)` で書き戻す。合流後は無条件に `mouseover(0xFDD)=1.0` を設定し、続けて **slot4 を呼ぶ**。つまり `0x57FC0A` は「xdefault 経路の後段で必ず通る slot4 dispatch」であり、slot4 自体は xdefault のハンドラではなく per-menu の **mouseover/フォーカス更新ハンドラ**（`id` と `child` を受ける）。"}
  - {target: 0x5CA010, status: hypothesis, text: "### 3. メニュー open/close — `0x5CA010` は RaceSexMenu builder、`0x57B7E0` は「開く」"}
  - {target: 0x5CA010, status: hypothesis, text: "- `0x5CA010` `[確定(命令)]`: `5ca037 push 0x40c; 5ca03c call 0x589b70`（既存なら `5cc1dd` へ早期 return）→ `5ca04f call 0x582160(1)`（manager）→ `5ca05e call 0x588890`（float）→ `ecx=manager[0x68]` で `5ca065 push 0xa6973c`＝`\"Data\\Menus\\CharGen\\race_sex_menu.xml\"` → `5ca06a call 0x590420`（ReadXML = parse＋tile 木）→ `5ca077 call 0x5898f0`、以降 `g_b393xx..` 群で pane/item を build。`0x40C`＝RaceSexMenu（`docs/chargen_ui_spec.md` §1, builder=`FUN_005ca010`）。"}
  - {target: 0x5CA010, status: hypothesis, text: "- `0x5CA010` の呼出は binary 全体で **1 件のみ** `[確定(命令)]`: `57b8d9 call 0x5ca010`。XML 文字列 `0xa6973c` のコード参照も **1 件のみ**（`5ca065`）`[確定(データ)]`。"}
  - {target: 0x57B7E0, status: hypothesis, text: "- `0x57B7E0` `[確定(命令)]`: `0x582160` の非 null ×3（本体・`+0x1c`・`+0x68`）を確認 → `GetFloat(manager[0x68],0xfae=user0)` を `0xa379b4` と比較 → 通過時は `g_b333c4+0x68` の transform を `0x6a2190/0x6a2280` で 0 化、`0xb46120/0xb46124` を 0 化、`0x678d90/0x67aca0(0xb3bd00, g_b333c4, 0)`、`0x589b70(0x40c,0,0xb0a018,0xb13348,0)`→`0x5898f0`→`0x9832e6`→vtable 呼出、最後に `57b8d7 push 0x1; 57b8d9 call 0x5ca010`。"}
  - {target: 0x5ca010, status: hypothesis, text: "→ **末尾で builder `0x5ca010` を呼ぶので、`0x57B7E0` は「開く」側**（transition→open）。`[確定(命令)]`"}
  - {target: 0x57b8e0, status: hypothesis, text: "- 隣の `0x57b8e0`（別関数）は `0x571f90`→`0x5723e0` を呼ぶ別経路で、`0x5ca010` は呼ばない。"}
  - {target: 0x5ca010, status: hypothesis, text: "- **対の close 専用関数は xref 上に無い** `[部分確定(negative)]`: `0x5ca010` の呼出 1 件・XML 文字列参照 1 件のみで、`0x40C`/当該 XML を閉じる専用関数は見つからない。メニュー終了は汎用の manager 破棄に委ねられる:"}
  - {target: 0x583E30, status: hypothesis, text: "- **manager singleton の解除 = `0x583E30`** `[確定(命令)]`:"}
  - {target: 0xb3a6e0, status: hypothesis, text: "583e30  mov ecx,ds:0xb3a6e0      ; manager singleton"}
  - {target: 0x583e56, status: hypothesis, text: "583e38  je 0x583e56"}
  - {target: 0x581a50, status: hypothesis, text: "583e3d  call 0x581a50            ; dtor"}
  - {target: 0x401f20, status: hypothesis, text: "583e43  call 0x401f20            ; operator delete"}
  - {target: 0xb3a6e0, status: hypothesis, text: "583e4b  mov ds:0xb3a6e0,0x0      ; null"}
  - {target: 0x581A50, status: hypothesis, text: "- dtor `0x581A50` 内 `[確定(命令)]`: `581b77 mov ds:0xb3a6e0,0`（singleton null）→ `581b7d call 0x58bd50`（trait 名バケット全 drain）。他フィールド `[ebp+0x1c]/[ebp+0x78]/[ebp+0x108]` を vtable/`0x538b60`+free で破棄。"}
  - {target: 0x582160, status: hypothesis, text: "- `0x582160` は **lazy 生成 getter**（`g_b3a6e0` が 0 かつ arg!=0 のとき `0x5802b0` で生成）であり、自身は解除しない `[確定(命令)]`。"}
  - {target: 0xfae, status: hypothesis, text: "### 4. `push 0xfae`(user0) getter 125 site の receiver 分類"}
  - {target: 0x588bd0, status: hypothesis, text: "- 再現 `[確定(命令)]`: `call 0x588bd0` 全 **1073** サイトのうち、**直近の先行 push が `push 0xfae`** のものは **125**（依頼文の 125 と一致）。緩い窓（直前 12 命令内に `push 0xfae`）だと 165 になるため、「直近 push」を規則に採用。"}
  - {target: 0x68, status: hypothesis, text: "| 1 | `eax`（直前に `mov eax,[eax+0x68]`＝`(0x582160())[0x68]`） | 58 |"}
  - {target: 0x58, status: hypothesis, text: "| 5 | `[esi+0x58]` | 5 |"}
  - {target: 0x28, status: hypothesis, text: "| 6 | `[edi+4]` / `ebx` / `[esi+0x28]` | 各 3 |"}
  - {target: 0x40, status: hypothesis, text: "| 8 | `[esi+0x40]` / `[esp+0x20]` / `[esp+0x24]` / `[ecx+4]` / `[edi+0x64]` / `[edi+0x28]` / `[eax+0x28]` / `[ebx+0x28]` / `[ebp+4]` / `[ebp+edi*4+0x94]` / `[edi+0x58]` / `[ebx+0x58]` / `ebp` | 各 1（計 13） |"}
  - {target: 0x5C, status: hypothesis, text: "- 3 分類（依頼文ヒント「`0x5Cxxxx`=item 系」準拠＝**含む関数のアドレス帯**）`[部分確定]`:"}
  - {target: 0x57, status: hypothesis, text: "| menu | 含む関数が `0x57xxxx`（58 件すべてが `(0x582160())[0x68]` 読み） | 58 |"}
  - {target: 0x5C, status: hypothesis, text: "| item tile | 含む関数が `0x5Cxxxx` | 31 |"}
  - {target: 0x59, status: hypothesis, text: "| その他 | 含む関数が `0x59/0x5A/0x5B/0x5Dxxxx` | 4+11+8+13=36 |"}
  - {target: 0x68, status: hypothesis, text: "- 58 件の receiver `manager[0x68]` は ReadXML の投入先（メニューの tile 根）＝**メニュー実体**。"}
  - {target: 005cc200, status: hypothesis, text: "- 31 件中 19 件は `FUN_005cc200`（HandleClick）の直列チェーンで、receiver は `[esi+4]`＝**`this->tile`**（`docs/chargen_ui_spec.md` §6.2 が `GetFloat(this->tile,0xFAE=user0)` と同定）。これはメニューの現在ページ tile であって inventory item ではない。"}
  - {target: 0x94, status: hypothesis, text: "- `+0x94`（id 索引の item 表）を直接受信する site は `[ebp+edi*4+0x94]` の **1 件のみ**。"}
  - {target: 0x94, status: hypothesis, text: "- → 「item tile」を厳密に「`+0x94` の item」と取ると 1 件。ヒントの `0x5Cxxxx` 帯を「CharGen/各メニューの pane/item 処理系」と取ると 31 件。ここは語の定義依存なので断定しない。"}
  - {target: 0xb3b0b0, status: hypothesis, text: "### 5. `0xb3b0b0` bucket 配列と teardown `0x58bd50`"}
  - {target: 0xb3b0b0, status: hypothesis, text: "- 配列・ハッシュ `[確定(命令)]`: `58a18f shl ecx,4; 58a193 add ecx,0xb3b0b0` → bucket header = `0xb3b0b0 + (idx<<4)`。idx は名前先頭文字ハッシュ（`58a10e cmp al,0x5f`('_')、`58a112 movsx esi,al; sub esi,0x40; cmp esi,0x20; sub esi,0x20; cmp esi,0x1a`、範囲外 `esi=0`、`'&'`(0x26)→`esi=0x1b`）。→ **28 バケット（idx 0..0x1b）**。"}
  - {target: 0x10B, status: hypothesis, text: "- bucket header 0x10B `[確定(命令)]`: `+0`=owner（vtable）、`+4`=head、`+8`=tail、`+0xc`=count（`0x6aa320` の push と `0x58bd50` の drain の双方で一致）。bucket0 = `0xb3b0b0`、count = `0xb3b0bc`。"}
  - {target: 0x58a0a0, status: hypothesis, text: "- 挿入 `[確定(命令)]`: `0x58a0a0` が `push 0x10; call 0x401f00` で 16B entry を確保 → `0x589eb0` で `[entry]=id`、`entry+8` に名前文字列（`0x4028d0`）→ `58a1a5 call 0x6aa320`（bucket へ push）。"}
  - {target: 0x6aa320, status: hypothesis, text: "- `0x6aa320` のノード `[確定(命令)]`: `[node+0]`=prev/tail 連結、`[node+4]`=next、`[node+8]`=値（=entry ポインタ。`6aa32e mov edx,[ecx]; 6aa330 mov [eax+8],edx`）。コンテナは `+4`=tail、`+8`=head、`+0xc`=count。"}
  - {target: 0x58bd50, status: hypothesis, text: "- teardown `0x58bd50` `[確定(命令)]`: `58bd54 mov ebp,0xb3b0bc` から `58bdb3 add ebp,0x10` を `58bdb6 cmp ebp,0xb3b27c; 58bdbc jl` まで反復 → **28 バケット全部**（空バケットは `58bd60 cmp [ebp],0; je` で skip）を drain。各ノードで owner vtable `[owner+8]` を呼んで node 破棄、count--、値 entry の `[entry+8]`（名前文字列）を free してから entry を free（`58bd94 .. 58bda6`）。"}
  - {target: 0x58bd50, status: hypothesis, text: "- 呼出は **1 件のみ** `[確定(命令)]`: `581b7d call 0x58bd50`（dtor `0x581a50` 内）。"}
  - {target: 0x58bd50, status: hypothesis, text: "- bucket0 の理由 `[部分確定]`: bucket0 は「先頭が A-Z でない（かつ `'&'` でもない）」名前の **catch-all**。drain は全 28 バケット一律で、bucket0 だけ特別扱いする分岐は `0x58bd50` に無い。`0x58bd50` から `0x58bee0` への直接 call も無い（`0x58bee0` は `cmp WORD PTR [esi+0x18],0xfa2` を持つ trait ディスパッチで別物）。"}
  - {target: 0xb3b0b0, status: hypothesis, text: "- bucket に入るノード型 `[確定(命令)]`: **trait 名 entry（`{u32 id@0, char* name@8}` の 16B レコード）**。tile ではない。根拠: (a) `0xb3b0b0+(hash<<4)` へ書くのは `0x58a0a0`（名前→値表の挿入）のみ、(b) 0x10B entry を `0x589eb0` が id+名前で初期化、(c) drain が `[entry+8]` を文字列として free してから entry を free。"}
  - {target: 0x585410, status: hypothesis, text: "- 条件1 `0x585410` は未発見時 **null を返し生成しない** / 発見時のみ 0x14B を実体化: **PASS**（[確定(命令)]）。`race_template_toggle` 以外の 3 例（`effect_template`/`class_template`/`item_template`）を前後命令つきで提示: **PASS**（[確定(命令)]/[確定(データ)]）。"}
  - {target: 0xFF0, status: hypothesis, text: "- 条件2 `xdefault`(0xFF0) の slot4 基底 = **`0x60CF60`（`ret 8` no-op）**、代表上書き 6 件提示、`0x57FC0A`=slot4 dispatch: **PASS**（[確定(データ)]/[確定(命令)]。`0xA6D9DC→0x5DBBD0` は独立再読一致。`tmp/re/v798_xdefault.md` §F4 と整合）。"}
  - {target: 0x5CA010, status: hypothesis, text: "- 条件3 `0x5CA010`=RaceSexMenu builder（XML `race_sex_menu.xml`, id `0x40C`）、`0x57B7E0`=**開く**（末尾 `call 0x5ca010`）、対の close 専用関数は**無し**、manager 解除=`0x583E30`→dtor `0x581A50`→`g_b3a6e0=0`+`0x58bd50`: **PASS**（[確定(命令)]。close 専用が無い点は [部分確定(negative)]）。"}
  - {target: 0x94, status: hypothesis, text: "- 条件4 125 site 再現・receiver 分布・3 分類（58/31/36）: **PASS**（[確定(命令)]）。ただし「item tile」を `+0x94` 実 item と取ると 1 件で、`0x5Cxxxx` 帯は `this->tile` 主体のため語義依存: **[部分確定]**。"}
  - {target: 0x58a0a0, status: hypothesis, text: "- 条件5 bucket0 は catch-all、挿入は `0x58a0a0`→`0x6aa320`、drain は **28 バケット全部**、ノードは trait 名 entry（tile でない）: **PASS**（[確定(命令)]）。「bucket0 のみ drain」「`0x58bee0` を呼ぶ」という前提は**否定**（[部分確定(negative)]、下記 陰性対照/未確認）。"}
  - {target: 0xfae, status: hypothesis, text: "1. **125 の数え方**: `push 0xfae` を「直前 12 命令内」で拾うと 165、「直近の先行 push」に限定すると 125。非 `0xfae` の実例 `579172 push 0xfa1`（`visible`）→`579179 call 0x588bd0` は 125 に含まれない。→ 数え規則が効いている（[確定(命令)]）。"}
  - {target: 0x585410, status: hypothesis, text: "2. **0x585410 の未発見経路**: `585438 xor ebp,ebp` と `58551a mov eax,ebp` を確認。仮に「未発見で生成」なら `585484 je` の先が生成ブロックになるはずだが、実際は `585516 mov eax,edi`（新規）ではなく `58551a`（0 返し）へ落ちる。→ 「null」の主張は分岐先で裏づく（[確定(命令)]）。"}
  - {target: 0x60CF60, status: hypothesis, text: "3. **slot4 の基底が no-op である検算**: `0x60CF60` の実バイトは `c2 08 00`（`ret 0x8`）で、実処理を持つ関数ではない。もし offset を取り違えて `[vtable+0xc]` 等を読んでいれば実関数（例 `0x5DBBD0`）が出るはずで、`ret 8` が出たこと自体が「基底＝空実装」の裏づけ（[確定(データ)]）。"}
  - {target: 0xb3b27c, status: hypothesis, text: "4. **28 バケットの算術**: `(0xb3b27c - 0xb3b0bc) / 0x10 = 0x1c0/0x10 = 28`。`0x58bd50` の `ebp += 0x10` 反復と一致。→ 「bucket0 のみ」ではなく 28 全部であることを独立に確認（[確定(命令)]）。"}
  - {target: 0xb3b27c, status: hypothesis, text: "5. **`0xb3b27c` は bucket 配列の外**: `0xb3b27c` は `0x5984b2/0x598628/0x59b0f5/0x59b4b3` でも読み書きされる別グローバルで、bucket 配列終端の直後。drain の上限がこの別変数であることは、配列が `0xb3b0b0..0xb3b270`（28×0x10）であることと整合（[確定(命令)]）。"}
  - {target: 0x40C, status: hypothesis, text: "- `0x40C`（RaceSexMenu）を閉じる専用関数の有無。`call 0x5ca010` 1 件・XML 文字列参照 1 件という**否定的証拠のみ**で、汎用 Menu Hide / レジストリ除去の経路は未同定（`0x589b70` が「id→menu 取得/生成」であることは spec §1 準拠だが、remove 側は未読）。"}
  - {target: 0x585410, status: hypothesis, text: "- `0x585410` の探索リストが「終端セル（`[cell]==0`）付き片方向リスト」であることは分岐からの**推定**。コンテナ `this+8` の構築側（`[cell]`/`[cell+4]` の初期化）は未読。"}
  - {target: 0x5D, status: hypothesis, text: "- 「item tile」の最終分類。`0x5Dxxxx`（13 件、うち `0x5DBBD0`=StatsMenu は class/birthsign 一覧 `Menus\\Stats\\small_class\\small_%s` 等を参照するため item 寄り）を item 側に寄せると 31→37/その他 30 になり得る。受信オブジェクトの `slot13(+0x34)` GetType を各 site で実行時確認するまで確定しない。"}
  - {target: 0x58bee0, status: hypothesis, text: "- `0x58bee0` と `0x58bd50` の関係。依頼前提の「`0x58bd50` が `0x58bee0` を呼ぶ」は直接 call として再現せず（`0x58bd50` は owner vtable `[owner+8]` を間接 call するのみ）、`0x58bee0` は trait `0xFA2=\"class\"` を扱う別関数と読める。両者の関連は未確定。"}
  - {target: 0x58bd87, status: hypothesis, text: "- `0x58bd87` の間接 call 先（bucket owner `[0xb3b0b0]` の vtable slot2）の実体。`0xb3b0b0` の初期値は .data 実行時初期化のため静的に確定できない。"}
  - {target: 0x58E870, status: hypothesis, text: "### A-0.0 前提訂正（重要）: `0x58E870` は text 組版ではない"}
  - {target: 0x58E870, status: hypothesis, text: "- **`0x58E870` は TEXT 組版ではない** `[確定(命令)]`。TEXT 組版の実体は **`0x592390`**（クラス名 `TEXT` の vtable `0xa6aec4` の slot2）。"}
  - {target: 0x592390, status: hypothesis, text: "- 根拠（データ）: `.rdata` に `0x592390` の dword ポインタは 1 個だけ `0xa6aecc`（=`0xa6aec4 + 0x8` = slot2）。vtable `0xa6aec4` のスロットは `[0x58ff30, 0x592250, 0x592390, 0x58fe30, 0x58fe40, 0x5922e0, 0x589d60]`、`+0x1c` のクラス名は `\"TEXT\"`。`0x592390` は直接 `call` 0 件＝**仮想メソッド経由のみ**。"}
  - {target: 0x58E870, status: hypothesis, text: "- `0x58E870` は何の vtable にも載っていない（`.rdata`/`.data` に dword `0x58E870` のポインタ 0 件）`[確定(データ)]`。中身が触る trait は `0xfa4 clipwindow / 0xfa1 visible / 0xfa3 listclip / 0xfe6 filename / 0xfd2 zoom / 0xfcf tile / 0xfe7 filewidth / 0xfe8 fileheight / 0xfcb width / 0xfca height / 0xfda cropx / 0xfd9 cropy / 0xfa6 locus / 0xfab depth / 0xfa7 alpha / 0xfcc red / 0xfcd green / 0xfce blue` で、**`0xfef pagecount / 0xfd6 wraplines / 0xfd3 font / 0xfd4 wrapwidth / 0xfd5 wraplimit / 0xfd8 ishtml` を 1 つも触らない** `[確定(命令)]`。→ `0x58E870` は **tile/image のジオメトリ（zoom・crop・色・alpha・width/height）適用ヘルパ**。`0x58e8e9 cmp eax,0x386`（クラス名 `IMGE`＝ImageTile）で分岐する特例を持つ。"}
  - {target: 0x58E870, status: hypothesis, text: "- したがって A-0 の 5 点は **(1) だけ `0x58E870` で literal に答え、2〜5 は TEXT 組版 `0x592390` を正とする**。`0x58E870` が pagecount を出しているという前提は成り立たない。"}
  - {target: 0x58E870, status: hypothesis, text: "### A-0.1 `0x58E870` の `0xFCA`(height) 読みの receiver"}
  - {target: 0xfca, status: hypothesis, text: "- `58ee8b push 0xfca` ← `58ee90 mov ecx,esi`（= **this**）。直前 `58ee79 push 0xfcb` も `mov ecx,esi`。→ this の width/height。"}
  - {target: 0xfca, status: hypothesis, text: "- `58f62d push 0xfca` ← `58f632 mov ecx,esi`（= **this**）。`58f639 fadd [esp+0x24]`（`0x588cf0` の戻りを加算）。"}
  - {target: 0xfca, status: hypothesis, text: "- `58f786 push 0xfca` ← `58f78b mov ecx,edi`（= **子孫 tile**）。`edi` は `58f712 mov edi,[edi+0x10]` で `+0x10` を辿った先。`58f78d fmul [esp+0x24]` でスケール。"}
  - {target: 0x58E870, status: hypothesis, text: "- 結論 `[確定(命令)]`: receiver は **「0x58E870 を呼ばれた tile 自身（this）」**（2 site）と **「その `+0x10` 子孫 tile」**（1 site）。**text tile でも祖先 window でもない**。呼出側は `57d506 mov ecx,[esi+0x1c]` / `593db0 mov ecx,[ebx+0x50]` / `5a01b3 mov ecx,[esi+0x3c]` のように **子 tile ポインタ**を渡す。this の型は `0x58e8e9 cmp eax,0x386`（IMGE）で分岐するので、少なくとも ImageTile を含む tile クラス。"}
  - {target: 0xFCA, status: hypothesis, text: "### A-0.2 `<height>` は XML にあるか / `SetFloat(0xFCA)` writer 全数"}
  - {target: 0x592390, status: hypothesis, text: "- → text tile の height は XML ではなく **TEXT 組版が書き込む**。TEXT 組版 `0x592390` が `592951 push 0xfca; 592956 call 0x58ceb0` で height を、`59293d push 0xfcb; ... call 0x58ceb0` で width を SetFloat する `[確定(命令)]`。"}
  - {target: 0xFCA, status: hypothesis, text: "- `SetFloat(0xFCA)` の writer（`push 0xfca` の直後 call が `0x58ceb0`）全 **21** site `[確定(命令)]`:"}
  - {target: 0x57d929, status: hypothesis, text: "`0x57d929 / 0x581e39 / 0x581fd6 / 0x592951 / 0x593428 / 0x597e67 / 0x59bc8e / 0x5a1a81 / 0x5a9d96 / 0x5ae61a / 0x5b1774 / 0x5b6f27 / 0x5bb127 / 0x5bc81b / 0x5cf85d / 0x5d0636 / 0x5d3546 / 0x5d4334 / 0x5d788f / 0x5d8b57 / 0x5dbc9b`。"}
  - {target: 0x592951, status: hypothesis, text: "このうち **text 組版由来は `0x592951`**（`0x592390` 内）。他 20 は各メニューのハンドラ。"}
  - {target: 0xfca, status: hypothesis, text: "参考: `push 0xfca` の直後が `0x57d300`（float 化 setter ヘルパ）の site が別に 2 件 `0x5b947a / 0x5b95c3`。"}
  - {target: 0xfd3, status: hypothesis, text: "- font 解決 `[確定(命令)]`: `59243a push 0xfd3(font)` → `592445 call 0x588bd0`（GetFloat）→ `59244a fld1 / 59244c fcom`（font と 1.0 比較、`592457` で再読あり）→ `59246d fsub qword [0xa2f928]`（=font-1.0）→ `592473 call 0x9828c0`（float→int）→ `592478 mov edi,eax` → `59247a call 0x576a30` → **`59247f mov ebp,[eax+edi*4]`**（フォント記述子）。"}
  - {target: 0x576a30, status: hypothesis, text: "- `0x576a30` は **lazy 生成のフォントマネージャ** `g_b3a6bc`（`0x18` byte、`0x576420` で生成）。`0x576420` は **5 個のフォント（index 1..5, 各 `0x3c` byte）** を `0x5757a0(font, idx, srcGlobal, 1)` で作る。`srcGlobal` は `0xb12e1c / 0xb12e24 / 0xb12e2c / 0xb12e34 / 0xb12e3c`（file 上は 0 か未初期化の runtime 変数）`[確定(データ)]`。`0x5757a0` は `[esi+4]` にファイル名文字列を複製し、`0x5744e0` でフォント資源をロードする。"}
  - {target: 0x577c10, status: hypothesis, text: "- したがって **line height の実値は .text の即値ではなく、ロードされるフォント資源（per-font メトリクス）依存** → **未確定**（exe 単体からは数値を確定できない）。font メトリクス比として `0x577c10` 内で使う定数は double `255.0`（`0xa3ddd8`）と float `0.1294 / 0.2314 / 0.4588`（`0xa68a88 / 0xa68a8c / 0xa68a90`、`5789ff..578a34` と `578736..578774` で使用）だが、これらは line pitch そのものではない `[確定(データ)]`。"}
  - {target: 0xFD6, status: hypothesis, text: "### A-0.4 `wraplines`(0xFD6) 未設定時の既定"}
  - {target: 0x7fffffff, status: hypothesis, text: "- **`0`（および `<2`）は `0x7fffffff`＝無制限** `[確定(命令)]`。実 site:"}
  - {target: 0x2, status: hypothesis, text: "- `5789a1 cmp eax,0x2 / 5789a4 mov edx,0x7fffffff / 5789a9 jge / 5789ab mov [esi+0x1c],edx`、`5789ae cmp [esi+0x20],0x2 / 5789b4 mov [esi+0x20],edx`（out-struct の 2 つの wrap 上限を <2 → 0x7fffffff に clamp）。"}
  - {target: 0x7fffffff, status: hypothesis, text: "- `5766c6 mov [esi],0x7fffffff`、`5766d7 mov eax,0x7fffffff`（同じ 0→無制限 の慣習）。"}
  - {target: 0x28, status: hypothesis, text: "- `59269c mov [esp+0x28],0x7fffffff`（`<1` のとき）。"}
  - {target: 0xFEF, status: hypothesis, text: "### A-0.5 `pagecount`(0xFEF) の算定"}
  - {target: 0x592390, status: hypothesis, text: "- write `[確定(命令)]`: `0x592390` 内 `5928e5 fild DWORD PTR [esp+0x98]` → `5928fe push 0xfef` → `59290d call 0x58ceb0`（SetFloat(this, pagecount, float(int[frame+0x98]))）。この int は TEXT 組版エンジン（`0x578960`→`0x577c10`）の出力。"}
  - {target: 0xFEF, status: hypothesis, text: "- **`0xFEF` は read されない** `[確定(命令)]`: 全 `.text` の `push 0xfef` は `0x58abc6`（trait 名 登録）と `0x5928fe`（本 writer）のみ。engine が読む trait ではない（XML/条件側の受け皿）。"}
  - {target: 0x577c10, status: hypothesis, text: "- エンジン側の集計 `[確定(命令)]`: `0x577c10` 末尾 `578b50..578bd9` で out-struct を作る:"}
  - {target: 0x20, status: hypothesis, text: "- `578bb5..578bbd`: 行ノードごとに `[line+0x20] + [line+0x18]` を `[out+0x20]` に**加算**（合計高さ）。"}
  - {target: 0x1c, status: hypothesis, text: "- `578bc3..578bce`: `[out+0x1c] = max([out+0x1c], [line+0x10])`（最大行幅）。"}
  - {target: 0x30, status: hypothesis, text: "- `578bd3..578bd6`: `[out+0x30] = [lastNode+0xc]`。"}
  - {target: 0xc, status: hypothesis, text: "- → pagecount は **最終 page/line ノードの `[+0xc]`** 由来（`[out+0x30]`）で、単純な `height/lineheight` の 1 命令では書かれていない。**ceil/floor の丸めは `0x577c10` の行/ページ集計の内部**で、命令 1 点に還元できず **部分確定**。"}
  - {target: 0x583E30, status: hypothesis, text: "### A-1.6 `0x583E30` の caller 全数"}
  - {target: 0x583e30, status: hypothesis, text: "- 直接 `call 0x583e30` は **0 件** `[確定(命令)]`。到達は **tail-jump 1 件のみ**: `578f12 jmp 0x583e30`（関数 `0x578ef0` の末尾）。"}
  - {target: 0x578ef0, status: hypothesis, text: "- `0x578ef0` の caller は **2 件だけ** `[確定(命令)]`:"}
  - {target: 0x578ef0, status: hypothesis, text: "- `40f4d2 call 0x578ef0`（関数 `0x40df80`。直前 `40f4c8 mov ecx,0xb3bdb0; 40f4cd call 0x67cf00`＝グローバル破棄）"}
  - {target: 0x578ef0, status: hypothesis, text: "- `497f09 call 0x578ef0`（関数 `0x497e70`。直前 `497f04 call 0x410b00`）"}
  - {target: 0x583e30, status: hypothesis, text: "- `.rdata`/`.data` に dword `0x583e30` のポインタ **0 件** `[確定(データ)]`（vtable/atexit 表にも無い）。"}
  - {target: 0x583E30, status: hypothesis, text: "- → **`0x583E30` は「閉じるたび」ではなく終了時（グローバル teardown）専用** `[部分確定]`。close として canon 化しない。"}
  - {target: 0x5C, status: hypothesis, text: "### A-1.7 `0x5C` 帯 31 件の `GetFloat(0xFAE)` の `ecx` 由来（1 件ずつ）"}
  - {target: 0x5cc200, status: hypothesis, text: "| menu（`this->tile` = `[reg+4]`） | **22** | `0x5cc200` の 19（例 `0x5cc2b7/0x5cc30b/0x5cc35f/0x5cc3a8/0x5cc3f2/0x5cc43b/0x5cc485/0x5cc4ce/0x5cc518/0x5cc561/0x5cc5ab/0x5cc5f4/0x5cc63e/0x5cc687/0x5cc6d1/0x5cc71a/0x5cc764/0x5cc7ad/0x5cc7f7`）＋ `0x5c6860`(`0x5c6925 [esi+4]`) ＋ `0x5c6af0`(`0x5c6be9 [edi+4]`) ＋ `0x5c6390`(`0x5c647a [ebp+4]`) |"}
  - {target: 0x94, status: hypothesis, text: "| `[+0x94]` item 表 | **2** | `0x5c6506`(`[ebp+edi*4+0x94]`)、`0x5c67c7`(`esi=[ebp+edi*4+0x94]`) |"}
  - {target: 0x5C3440, status: hypothesis, text: "| `0x5C3440` 戻り | **1** | `0x5c6f7b`（`5c6f6d call 0x5c3440` → `5c6f72 mov esi,eax`） |"}
  - {target: 0x5c2b5c, status: hypothesis, text: "| その他 | **6** | `0x5c2b5c`(`esi=arg`)、`0x5c4734`(`esi=this`)、`0x5c6e32`(`esi=this`)、`0x5c9af7`(`esi=[edi+8]`)、`0x5cf40f`(`esi=this`)、`0x5cf68f`(`edi=[node+8]`) |"}
  - {target: 0x5c3110, status: hypothesis, text: "- 補足 `[確定(命令)]`: 22 件の `[reg+4]` は全て「`mov ecx,<obj>; call 0x5c3110`（名前→pane 引き）で別オブジェクト `edi` を取ったあと、`mov ecx,[obj+4]`」という同型。`[obj+4]` は `obj` の `tile` フィールド（`docs/chargen_ui_spec.md` §6.2 の `GetFloat(this->tile,0xFAE)` と一致）。名前引きの戻り（`edi`）は **比較対象**であって receiver ではないので「0x5C3440 戻り」には数えない。"}
  - {target: 0x58beca, status: hypothesis, text: "### A-1.8 16B entry の実体 / drain / `0x58beca` / `0xb13bc4`"}
  - {target: 0x58a0e1, status: hypothesis, text: "- 16B entry の verbatim `[確定(命令)]`（`0x58a0e1/0x58a12d push 0x10; 58a0e3/58a12f call 0x401f00` で確保し `0x589eb0` で初期化、`0x6aa320` で bucket へ push）:"}
  - {target: 0x00, status: hypothesis, text: "| `+0x00` | u32 | **trait id** | `589ef5 mov [esi],edx`（edx=id） |"}
  - {target: 0x04, status: hypothesis, text: "| `+0x04` | u32 | **未初期化/未使用**（`0x589eb0` は書かない） | 初期化命令なし |"}
  - {target: 0x08, status: hypothesis, text: "| `+0x08` | char* | **名前バッファ**（compact string の ptr） | `589ed8 lea ecx,[esi+8]`→`0x4028d0` |"}
  - {target: 0x0c, status: hypothesis, text: "| `+0x0c` | u16 | string len | `4028d0` は `[edi+6]` を cap、`[edi]` を buf として読む |"}
  - {target: 0x0e, status: hypothesis, text: "| `+0x0e` | u16 | string cap | 同上（`+0x1c` インライン名の 8 byte 文字列） |"}
  - {target: 0x4028d0, status: hypothesis, text: "- 8-byte compact string の根拠: `0x4028d0` は `4028fa movzx eax,WORD PTR [edi+0x6]`（cap）と `40290a mov ecx,[edi]`（buf）を読み、`[edi+6]` を長さ上限に `[edi]` へ書く（`std::string` 0x1c ではなく 8B 記述子）。"}
  - {target: 0x58bd50, status: hypothesis, text: "- `0x58bd50` のノードごとの処理は **free のみ（評価なし）** `[確定(命令)]`:"}
  - {target: 0xc, status: hypothesis, text: "- `58bd68 mov eax,[esi+4]`（head node）→ `58bd82 mov eax,[edx+8]; 58bd87 call eax`（owner vtable `+8` で **list node を破棄**、owner=`[esi]`）→ `58bd89 add [esi+0xc],-1`（count--）→ `58bd91 mov ecx,[edi+8]; call 0x401f20`（名前バッファ free）→ `[edi+8]=0; word[edi+0xc]=0; word[edi+0xe]=0` → `58bda6 call 0x401f20`（entry free）。0x58bee0 等の評価呼出は無い。"}
  - {target: 0x58beca, status: hypothesis, text: "- `0x58beca` の扱い `[確定(命令)]`: `0x58beca` は **drain `0x58bd50` の中ではなく**、別関数 `0x58bdd0` の中の `58bec8 mov ecx,edi; 58beca call 0x58bee0`。`0x58bdd0` は `+0x14` で連結された container 列を回り、各 container の `[ecx+8]`（`58bebb mov edi,[ecx+8]`）が前回（`edx`）と変わった子 tile だけ **`0x58bee0(edi,0)` を再評価**（`0x58bee0` は `[esi+0x18]==0xFA2`(\"class\") を見る trait ディスパッチ）。→ **評価パス**であり、drain（free パス）とは別物。"}
  - {target: 0xb13bc4, status: hypothesis, text: "- `0xb13bc4` の役割 `[確定(命令)]`: **trait 名の別レジストリ（グローバル・オブジェクト、vtable `0xa6a0f0`）**。`0x58a0a0` の **`'_'` 先頭名**分岐（`58a10e cmp al,0x5f / je 0x58a12d`）だけがここへ `58a15d mov ecx,0xb13bc4; ... call 0x42d800`（map 挿入）で入れる（A-Z/`'&'`/範囲外は `0xb3b0b0 + (idx<<4)` のバケット）。`0xa24a46 mov [0xb13bc4],0xa6a0f0` で vtable を静的初期化。"}
  - {target: 0x58E870, status: hypothesis, text: "- 受入1（receiver 同定）: **PASS**。`0x58E870` の `0xFCA` 読みは `this`（`esi`、2 site）と `+0x10` 子孫（`edi`、1 site）。「text tile でも祖先 window でもない tile 自身」`[確定(命令)]`。かつ **前提訂正**として TEXT 組版=`0x592390`（`TEXT` vtable `0xa6aec4` slot2）を確定 `[確定(データ)]`。"}
  - {target: 0xFD3, status: hypothesis, text: "- 受入3（行ピッチ実値）: **FAIL（未確定）**。line height は `font idx = int(0xFD3 - 1.0)` → `FontManager()[idx]` の per-font メトリクスで、フォント資源（`0x5757a0`/`0x5744e0` が runtime load）依存。exe 単体では数値を出せない。定数 `255.0` / `0.1294` / `0.2314` / `0.4588` はメトリクス比であって line pitch ではない。"}
  - {target: 0x577c10, status: hypothesis, text: "- 受入5（pagecount 変換式）: **部分確定**。`pagecount` は TEXT エンジン `0x577c10` の最終 page/line ノード `[+0xc]`（`[out+0x30]`）由来を `fild`→`SetFloat(0xFEF)`（`0x5928fe`）。`0xFEF` は read 0 件。ceil/floor は `0x577c10` 内の行/ページ集計に埋もれ、命令 1 点に還元できない。"}
  - {target: 0x94, status: hypothesis, text: "- 受入7（31 件内訳）: **PASS**。menu 22 / `[+0x94]` 2 / `0x5C3440` 戻り 1 / その他 6 `[確定(命令)]`。"}
  - {target: 0xc, status: hypothesis, text: "- 受入8（16B 実体＋drain 1 行）: **PASS**。`{u32 id@0, pad@4, char* buf@8, u16 len@0xc, u16 cap@0xe}`、drain は free のみ、`0x58beca` は別関数 `0x58bdd0` の評価呼出、`0xb13bc4` は `'_'` 名の別 map `[確定(命令)]`。"}
  - {target: 0x58E870, status: hypothesis, text: "1. **`0x58E870` が vtable に無いことの確認**: `.rdata`/`.data` を dword `0x58E870` で全走査 → 0 件。逆に `0x592390` は 1 件（`0xa6aecc`＝`TEXT` vtable slot2）。→ 「TEXT 組版=`0x592390`」の同定が独立データで裏づく `[確定(データ)]`。"}
  - {target: 0x58E870, status: hypothesis, text: "2. **`0x58E870` の trait 非接触の確認**: 関数範囲 `0x58e870..0x58fab0` の `push 0xFxxx` を全列挙し、`0xfef/0xfd6/0xfd3/0xfd4/0xfd5/0xfd8` が 0 件、`0xfca/0xfcb` が在ることを確認。→ 「pagecount を出していない」が陰性で裏づく `[確定(命令)]`。"}
  - {target: 0x583E30, status: hypothesis, text: "3. **`0x583E30` caller の陰性**: `call 0x583e30` 0 件、data ポインタ 0 件、tail-jmp 1 件（`0x578f12`）。→ 「閉じるたび」ではなく終了時、の主張が陰性証拠で支えられる `[部分確定]`。"}
  - {target: 0xFAE, status: hypothesis, text: "4. **31 件の合計検算**: 22 + 2 + 1 + 6 = 31。`GetFloat(0xFAE)` の `0x5C` 帯が 31 であること（前節の 125 の部分集合）と一致 `[確定(命令)]`。"}
  - {target: 0xFEF, status: hypothesis, text: "5. **`0xFEF` read 0 件の確認**: `push 0xfef` は `0x58abc6`（登録）と `0x5928fe`（writer）の 2 件のみ。→ 「read されない」の陰性 `[確定(命令)]`。"}
  - {target: 0x10, status: hypothesis, text: "6. **16B=16 の算術**: `u32 + pad + (char* + u16 + u16)` = 4 + 4 + 8 = 16。`push 0x10` の確保サイズと一致 `[確定(命令)]`。"}
  - {target: 0x5744e0, status: hypothesis, text: "- **line height の数値**（A-0.3）。per-font 資源依存のため exe 単体では確定不可。deterministic に出すにはフォント資源（`0x5744e0` がロードするファイル）のメトリクスを読む必要がある。"}
  - {target: 0x577c10, status: hypothesis, text: "- **pagecount の厳密な ceil/floor**（A-0.5）。`0x577c10` の行/ページ集計（`[out+0x30] ← [lastNode+0xc]`）の node 意味（最終行か最終ページか）を未確定。"}
  - {target: 0x58E870, status: hypothesis, text: "- `0x58E870` の `this` が「window 相当の tile か image tile か」の一般則。型 `0x386`(IMGE) 分岐は確認したが、呼出側の `[menu+0x1c]/[tile+0x3c]/[tile+0x50]` がどのサブクラスかは未確定。"}
  - {target: 0x583E30, status: hypothesis, text: "- `0x583E30` が vtable 経由で呼ばれる可能性（静的な data ポインタは 0 件だが、runtime に function pointer を組む可能性は否定できない）。"}
  - {target: 0x58beca, status: hypothesis, text: "- `0x58beca` の `0x58bdd0` が「どのイベントで」呼ばれるか（container 変更検出の駆動元）。"}
  - {target: 0xb13bc4, status: hypothesis, text: "- `0xb13bc4` の `'_'` 名が具体的に何か（`_alpha` 等の実名。trait 名表は `0x58a0a0` の通常バケット側にあり、`'_'` 側の実データは runtime 依存）。"}
値表: claims.tsv#44186-44363, targets.tsv

# ab_misc_130 — RE レーン AB（低優先）5 件

- 対象: `Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（read-only）
- 逆アセンブル: `/tmp/opencode/objdump_text.txt` md5 `e32d8669108dab85c334ce1a8d6f9f7c`（再生成せず読むだけ）
- 判定語彙: `[確定(命令)]` / `[確定(データ)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。推測は `推定:`。範囲は半開区間。
- 参照（既裁定・矛盾時はこれを優先）: `tmp/re/v798_xdefault.md` §F4、`docs/chargen_ui_spec.md` §4/§6.2、`tmp/re/evt_model_design.md:19`。

---

## 事実

### 1. `0x585410`（名前→template/tile lookup）— 未発見時は null、生成しない

- 署名 `[確定(命令)]`: `0x585410` は SEH プロローグ付き、`ret 0xc`（3 引数）。`ecx`=this（探索コンテナ）、`arg1`=`[esp+0x24]`（実体化先の owner）、`arg2`=`[esp+0x28]`（探索する名前 `char*`）、`arg3`=`[esp+0x2c]`（非 0 なら `[ecx+0x10]` に格納）。
- 探索ループ `[確定(命令)]`: `585441 lea edi,[ecx+8]` を起点に `585450 mov esi,[edi]` → `esi==0` なら次セル `58547b mov edi,[edi+4]`。`esi!=0` かつ `arg2!=0` なら `585462 call 0x98262d`（strcmp 相当）で `node->[0]` と名前比較。一致（`585479 je 0x585482`）で脱出。
- **未発見 = null** `[確定(命令)]`: 終端セルで `esi==0` → `585484 je 0x58551a` → `58551a mov eax,ebp`（`ebp` は `585438 xor ebp,ebp` で 0）→ **戻り値 0**。生成しない。
- 発見時の実体化 `[確定(命令)]`: `585490 push 0x14; 585492 call 0x401f00`（0x14B 確保）→ `5854aa call 0x58cd30`、`5854dc call 0x590330`（arg1 へ結合）、`5854e6 call 0x58cf40`（初期化）→ `585516 mov eax,edi` で新規オブジェクトを返す。
- 呼出は **68 サイト** `[確定(命令)]`。名前リテラルの実体（`0x4028d0`=文字列代入の引数、または `push imm`）を解決 `[確定(データ)]`:
  - `0xa6b1f4`=`effect_template` / `0xa6b4e0`=`class_template` / `0xa6b608`=`item_template` / `0xa6b748`=`controls_template` / `0xa6b8c8`=`topic_template` / `0xa6bf8c`=`hudmain_compass_icon` / `0xa6d2dc`=`race_template_pane` / `0xa6d318`=`race_template_toggle`。
- よって実体は「UI **template 名**→タイル実体化」。inventory の item ではなく、`race_template_button/toggle/slider/text`（`docs/chargen_ui_spec.md` §5）等の template 名。`race_template_toggle` を参照する関数は `0x5c4630`（`call 0x585410` は `0x5c467b`）。

呼出例（`race_template_toggle` 以外、前後命令つき）`[確定(命令)]`:

例A `0x593b96`（`effect_template`）:
```
593b6a  push 0xa6b1f4            ; "effect_template"
593b6f  lea ecx,[esp+0x1c]
593b81  call 0x4028d0            ; 文字列代入
593b86  mov eax,[esp+0x14]
593b8b  push eax                 ; arg2 = 文字列
593b8c  push esi                 ; esi=[ebp+0x50] = arg1(owner)
593b8d  mov ecx,ebp
593b96  call 0x585410
593b9b  mov esi,eax
593b9d  cmp esi,ebx(0)
593b9f  je 0x593c56              ; null → 後始末へ
```

例B `0x597218`（`class_template`）:
```
59720a  push 0x0
59720c  push 0xa6b4e0            ; "class_template"
597211  push ecx                 ; ecx=[ebx+0x28] = arg1
597212  mov ecx,ebx
597218  call 0x585410
59721d  mov esi,eax
59721f  test esi,esi
597221  je 0x59731a              ; null → 59731a: xor eax,eax; ret 0x10
```

例C `0x59910e`（`item_template`）:
```
599101  push 0x0
5990d7/599103 push 0xa6b608      ; "item_template"
599102  push ebp                 ; ebp=[esi+0x30] = arg1
599104  mov ecx,esi
59910e  call 0x585410
599113  mov esi,eax
599115  cmp esi,ebx(0)
599117  je 0x5991bd              ; null → 分岐
```
（他に `0x59bbfe`=`controls_template` も同型。）

### 2. `xdefault`(0xFF0) — slot4 の基底は `0x60CF60`（no-op）、`0x57FC0A` はその dispatch

- 登録 `[確定(データ)]`: `58af29 push 0xff0` / `58af2e push 0xa6a250 "xdefault"` / `58af35 call 0x58a0a0`（名前→値表挿入）。→ `0xFF0="xdefault"`。
- `0x57FC0A` の実体 `[確定(命令)]`（`tmp/re/v798_xdefault.md` §F4 と一致）:
  ```
  57fbdb  mov ecx,[esi+0x88]   ; child
  57fbe1  call 0x5898f0        ; ebx = Menu オブジェクト（戻り [+0x44]）
  57fbee  mov edi,[ebx]        ; edi = Menu vtable
  57fbf8  add edi,0x10         ; slot4
  57fbf1  push 0xfa8           ; "id"
  57fbfb  call 0x588bd0        ; GetFloat(child, 0xFA8=id)
  57fc00  call 0x9828c0        ; float→int
  57fc05  push eax             ; id
  57fc06  mov eax,[edi]
  57fc08  mov ecx,ebx
  57fc0a  call eax             ; slot4(Menu*, id, child)
  ```
  → `0x57FC0A` は **`[Menu vtable+0x10]`（slot4）の間接呼出**で、規約は `slot4(Menu* this, int id, Tile* child)`（thiscall、`ret 8`）。
- slot4 の**基底実装 = `0x60CF60`** `[確定(データ)]`: 実バイト `c2 08 00` = `ret 0x8`（空スタブ）。基底 `Menu` の vtable `0xA696DC` の slot3/slot4 は `0x60CF60`。
- 代表上書き（per-menu の slot4）`[確定(データ)]`（`0xA6xxxx` 直読。`0xA6D9DC→0x5DBBD0` は当方でも独立再読一致）:

| Menu | vtable | slot4 `+0x10` |
|---|---|---|
| Menu（基底） | `0xA696DC` | `0x60CF60`（no-op） |
| BookMenu | `0xA6B334` | `0x60CF60` |
| AlchemyMenu | `0xA6B1B4` | `0x593370` |
| ClassMenu | `0xA6B49C` | `0x597170` |
| GameplayMenu | `0xA6BD0C` | `0x5A3B90` |
| StatsMenu | `0xA6D9DC` | `0x5DBBD0` |
| SkillsMenu | — | `0x5D61D0` |
| VideoMenu | `0xA6A09C` | `0x5DDC60` |

- `0x57FC0A` との関係 `[確定(命令)]`: `0x57F7A0` 内で `57fb99 GetFloat(child,0xFF0=xdefault)` を float 0.0（`0xa2faa8 = 00 00 00 00`）と比較し、`xdefault>0` のときだけ `[esi+0x8c]++`→`0x57d300(child,0xff0,counter)` で書き戻す。合流後は無条件に `mouseover(0xFDD)=1.0` を設定し、続けて **slot4 を呼ぶ**。つまり `0x57FC0A` は「xdefault 経路の後段で必ず通る slot4 dispatch」であり、slot4 自体は xdefault のハンドラではなく per-menu の **mouseover/フォーカス更新ハンドラ**（`id` と `child` を受ける）。

### 3. メニュー open/close — `0x5CA010` は RaceSexMenu builder、`0x57B7E0` は「開く」

- `0x5CA010` `[確定(命令)]`: `5ca037 push 0x40c; 5ca03c call 0x589b70`（既存なら `5cc1dd` へ早期 return）→ `5ca04f call 0x582160(1)`（manager）→ `5ca05e call 0x588890`（float）→ `ecx=manager[0x68]` で `5ca065 push 0xa6973c`＝`"Data\Menus\CharGen\race_sex_menu.xml"` → `5ca06a call 0x590420`（ReadXML = parse＋tile 木）→ `5ca077 call 0x5898f0`、以降 `g_b393xx..` 群で pane/item を build。`0x40C`＝RaceSexMenu（`docs/chargen_ui_spec.md` §1, builder=`FUN_005ca010`）。
- `0x5CA010` の呼出は binary 全体で **1 件のみ** `[確定(命令)]`: `57b8d9 call 0x5ca010`。XML 文字列 `0xa6973c` のコード参照も **1 件のみ**（`5ca065`）`[確定(データ)]`。
- `0x57B7E0` `[確定(命令)]`: `0x582160` の非 null ×3（本体・`+0x1c`・`+0x68`）を確認 → `GetFloat(manager[0x68],0xfae=user0)` を `0xa379b4` と比較 → 通過時は `g_b333c4+0x68` の transform を `0x6a2190/0x6a2280` で 0 化、`0xb46120/0xb46124` を 0 化、`0x678d90/0x67aca0(0xb3bd00, g_b333c4, 0)`、`0x589b70(0x40c,0,0xb0a018,0xb13348,0)`→`0x5898f0`→`0x9832e6`→vtable 呼出、最後に `57b8d7 push 0x1; 57b8d9 call 0x5ca010`。
  → **末尾で builder `0x5ca010` を呼ぶので、`0x57B7E0` は「開く」側**（transition→open）。`[確定(命令)]`
  - 隣の `0x57b8e0`（別関数）は `0x571f90`→`0x5723e0` を呼ぶ別経路で、`0x5ca010` は呼ばない。
- **対の close 専用関数は xref 上に無い** `[部分確定(negative)]`: `0x5ca010` の呼出 1 件・XML 文字列参照 1 件のみで、`0x40C`/当該 XML を閉じる専用関数は見つからない。メニュー終了は汎用の manager 破棄に委ねられる:
  - **manager singleton の解除 = `0x583E30`** `[確定(命令)]`:
    ```
    583e30  mov ecx,ds:0xb3a6e0      ; manager singleton
    583e36  test ecx,ecx
    583e38  je 0x583e56
    583e3d  call 0x581a50            ; dtor
    583e43  call 0x401f20            ; operator delete
    583e4b  mov ds:0xb3a6e0,0x0      ; null
    ```
  - dtor `0x581A50` 内 `[確定(命令)]`: `581b77 mov ds:0xb3a6e0,0`（singleton null）→ `581b7d call 0x58bd50`（trait 名バケット全 drain）。他フィールド `[ebp+0x1c]/[ebp+0x78]/[ebp+0x108]` を vtable/`0x538b60`+free で破棄。
  - `0x582160` は **lazy 生成 getter**（`g_b3a6e0` が 0 かつ arg!=0 のとき `0x5802b0` で生成）であり、自身は解除しない `[確定(命令)]`。

### 4. `push 0xfae`(user0) getter 125 site の receiver 分類

- 再現 `[確定(命令)]`: `call 0x588bd0` 全 **1073** サイトのうち、**直近の先行 push が `push 0xfae`** のものは **125**（依頼文の 125 と一致）。緩い窓（直前 12 命令内に `push 0xfae`）だと 165 になるため、「直近 push」を規則に採用。
- receiver 分布（`call` 直前の `mov ecx,<src>`）`[確定(命令)]`:

| # | `mov ecx,<src>` | 件数 |
|---|---:|---:|
| 1 | `eax`（直前に `mov eax,[eax+0x68]`＝`(0x582160())[0x68]`） | 58 |
| 2 | `[esi+4]` | 22 |
| 3 | `esi` | 11 |
| 4 | `edi` | 5 |
| 5 | `[esi+0x58]` | 5 |
| 6 | `[edi+4]` / `ebx` / `[esi+0x28]` | 各 3 |
| 7 | `[ebx+4]` | 2 |
| 8 | `[esi+0x40]` / `[esp+0x20]` / `[esp+0x24]` / `[ecx+4]` / `[edi+0x64]` / `[edi+0x28]` / `[eax+0x28]` / `[ebx+0x28]` / `[ebp+4]` / `[ebp+edi*4+0x94]` / `[edi+0x58]` / `[ebx+0x58]` / `ebp` | 各 1（計 13） |
| | **合計** | **125** |

- 3 分類（依頼文ヒント「`0x5Cxxxx`=item 系」準拠＝**含む関数のアドレス帯**）`[部分確定]`:

| 分類 | 規則 | 件数 |
|---|---|---:|
| menu | 含む関数が `0x57xxxx`（58 件すべてが `(0x582160())[0x68]` 読み） | 58 |
| item tile | 含む関数が `0x5Cxxxx` | 31 |
| その他 | 含む関数が `0x59/0x5A/0x5B/0x5Dxxxx` | 4+11+8+13=36 |

- ただし「item tile」を **実体**で見ると要注意 `[部分確定]`:
  - 58 件の receiver `manager[0x68]` は ReadXML の投入先（メニューの tile 根）＝**メニュー実体**。
  - 31 件中 19 件は `FUN_005cc200`（HandleClick）の直列チェーンで、receiver は `[esi+4]`＝**`this->tile`**（`docs/chargen_ui_spec.md` §6.2 が `GetFloat(this->tile,0xFAE=user0)` と同定）。これはメニューの現在ページ tile であって inventory item ではない。
  - `+0x94`（id 索引の item 表）を直接受信する site は `[ebp+edi*4+0x94]` の **1 件のみ**。
  - → 「item tile」を厳密に「`+0x94` の item」と取ると 1 件。ヒントの `0x5Cxxxx` 帯を「CharGen/各メニューの pane/item 処理系」と取ると 31 件。ここは語の定義依存なので断定しない。

### 5. `0xb3b0b0` bucket 配列と teardown `0x58bd50`

- 配列・ハッシュ `[確定(命令)]`: `58a18f shl ecx,4; 58a193 add ecx,0xb3b0b0` → bucket header = `0xb3b0b0 + (idx<<4)`。idx は名前先頭文字ハッシュ（`58a10e cmp al,0x5f`('_')、`58a112 movsx esi,al; sub esi,0x40; cmp esi,0x20; sub esi,0x20; cmp esi,0x1a`、範囲外 `esi=0`、`'&'`(0x26)→`esi=0x1b`）。→ **28 バケット（idx 0..0x1b）**。
- bucket header 0x10B `[確定(命令)]`: `+0`=owner（vtable）、`+4`=head、`+8`=tail、`+0xc`=count（`0x6aa320` の push と `0x58bd50` の drain の双方で一致）。bucket0 = `0xb3b0b0`、count = `0xb3b0bc`。
- 挿入 `[確定(命令)]`: `0x58a0a0` が `push 0x10; call 0x401f00` で 16B entry を確保 → `0x589eb0` で `[entry]=id`、`entry+8` に名前文字列（`0x4028d0`）→ `58a1a5 call 0x6aa320`（bucket へ push）。
- `0x6aa320` のノード `[確定(命令)]`: `[node+0]`=prev/tail 連結、`[node+4]`=next、`[node+8]`=値（=entry ポインタ。`6aa32e mov edx,[ecx]; 6aa330 mov [eax+8],edx`）。コンテナは `+4`=tail、`+8`=head、`+0xc`=count。
- teardown `0x58bd50` `[確定(命令)]`: `58bd54 mov ebp,0xb3b0bc` から `58bdb3 add ebp,0x10` を `58bdb6 cmp ebp,0xb3b27c; 58bdbc jl` まで反復 → **28 バケット全部**（空バケットは `58bd60 cmp [ebp],0; je` で skip）を drain。各ノードで owner vtable `[owner+8]` を呼んで node 破棄、count--、値 entry の `[entry+8]`（名前文字列）を free してから entry を free（`58bd94 .. 58bda6`）。
- 呼出は **1 件のみ** `[確定(命令)]`: `581b7d call 0x58bd50`（dtor `0x581a50` 内）。
- bucket0 の理由 `[部分確定]`: bucket0 は「先頭が A-Z でない（かつ `'&'` でもない）」名前の **catch-all**。drain は全 28 バケット一律で、bucket0 だけ特別扱いする分岐は `0x58bd50` に無い。`0x58bd50` から `0x58bee0` への直接 call も無い（`0x58bee0` は `cmp WORD PTR [esi+0x18],0xfa2` を持つ trait ディスパッチで別物）。
- bucket に入るノード型 `[確定(命令)]`: **trait 名 entry（`{u32 id@0, char* name@8}` の 16B レコード）**。tile ではない。根拠: (a) `0xb3b0b0+(hash<<4)` へ書くのは `0x58a0a0`（名前→値表の挿入）のみ、(b) 0x10B entry を `0x589eb0` が id+名前で初期化、(c) drain が `[entry+8]` を文字列として free してから entry を free。

---

## 判定

- 条件1 `0x585410` は未発見時 **null を返し生成しない** / 発見時のみ 0x14B を実体化: **PASS**（[確定(命令)]）。`race_template_toggle` 以外の 3 例（`effect_template`/`class_template`/`item_template`）を前後命令つきで提示: **PASS**（[確定(命令)]/[確定(データ)]）。
- 条件2 `xdefault`(0xFF0) の slot4 基底 = **`0x60CF60`（`ret 8` no-op）**、代表上書き 6 件提示、`0x57FC0A`=slot4 dispatch: **PASS**（[確定(データ)]/[確定(命令)]。`0xA6D9DC→0x5DBBD0` は独立再読一致。`tmp/re/v798_xdefault.md` §F4 と整合）。
- 条件3 `0x5CA010`=RaceSexMenu builder（XML `race_sex_menu.xml`, id `0x40C`）、`0x57B7E0`=**開く**（末尾 `call 0x5ca010`）、対の close 専用関数は**無し**、manager 解除=`0x583E30`→dtor `0x581A50`→`g_b3a6e0=0`+`0x58bd50`: **PASS**（[確定(命令)]。close 専用が無い点は [部分確定(negative)]）。
- 条件4 125 site 再現・receiver 分布・3 分類（58/31/36）: **PASS**（[確定(命令)]）。ただし「item tile」を `+0x94` 実 item と取ると 1 件で、`0x5Cxxxx` 帯は `this->tile` 主体のため語義依存: **[部分確定]**。
- 条件5 bucket0 は catch-all、挿入は `0x58a0a0`→`0x6aa320`、drain は **28 バケット全部**、ノードは trait 名 entry（tile でない）: **PASS**（[確定(命令)]）。「bucket0 のみ drain」「`0x58bee0` を呼ぶ」という前提は**否定**（[部分確定(negative)]、下記 陰性対照/未確認）。

---

## 陰性対照

1. **125 の数え方**: `push 0xfae` を「直前 12 命令内」で拾うと 165、「直近の先行 push」に限定すると 125。非 `0xfae` の実例 `579172 push 0xfa1`（`visible`）→`579179 call 0x588bd0` は 125 に含まれない。→ 数え規則が効いている（[確定(命令)]）。
2. **0x585410 の未発見経路**: `585438 xor ebp,ebp` と `58551a mov eax,ebp` を確認。仮に「未発見で生成」なら `585484 je` の先が生成ブロックになるはずだが、実際は `585516 mov eax,edi`（新規）ではなく `58551a`（0 返し）へ落ちる。→ 「null」の主張は分岐先で裏づく（[確定(命令)]）。
3. **slot4 の基底が no-op である検算**: `0x60CF60` の実バイトは `c2 08 00`（`ret 0x8`）で、実処理を持つ関数ではない。もし offset を取り違えて `[vtable+0xc]` 等を読んでいれば実関数（例 `0x5DBBD0`）が出るはずで、`ret 8` が出たこと自体が「基底＝空実装」の裏づけ（[確定(データ)]）。
4. **28 バケットの算術**: `(0xb3b27c - 0xb3b0bc) / 0x10 = 0x1c0/0x10 = 28`。`0x58bd50` の `ebp += 0x10` 反復と一致。→ 「bucket0 のみ」ではなく 28 全部であることを独立に確認（[確定(命令)]）。
5. **`0xb3b27c` は bucket 配列の外**: `0xb3b27c` は `0x5984b2/0x598628/0x59b0f5/0x59b4b3` でも読み書きされる別グローバルで、bucket 配列終端の直後。drain の上限がこの別変数であることは、配列が `0xb3b0b0..0xb3b270`（28×0x10）であることと整合（[確定(命令)]）。

---

## 未確認

- `0x40C`（RaceSexMenu）を閉じる専用関数の有無。`call 0x5ca010` 1 件・XML 文字列参照 1 件という**否定的証拠のみ**で、汎用 Menu Hide / レジストリ除去の経路は未同定（`0x589b70` が「id→menu 取得/生成」であることは spec §1 準拠だが、remove 側は未読）。
- `0x585410` の探索リストが「終端セル（`[cell]==0`）付き片方向リスト」であることは分岐からの**推定**。コンテナ `this+8` の構築側（`[cell]`/`[cell+4]` の初期化）は未読。
- 「item tile」の最終分類。`0x5Dxxxx`（13 件、うち `0x5DBBD0`=StatsMenu は class/birthsign 一覧 `Menus\Stats\small_class\small_%s` 等を参照するため item 寄り）を item 側に寄せると 31→37/その他 30 になり得る。受信オブジェクトの `slot13(+0x34)` GetType を各 site で実行時確認するまで確定しない。
- `0x58bee0` と `0x58bd50` の関係。依頼前提の「`0x58bd50` が `0x58bee0` を呼ぶ」は直接 call として再現せず（`0x58bd50` は owner vtable `[owner+8]` を間接 call するのみ）、`0x58bee0` は trait `0xFA2="class"` を扱う別関数と読める。両者の関連は未確定。
- `0x58bd87` の間接 call 先（bucket owner `[0xb3b0b0]` の vtable slot2）の実体。`0xb3b0b0` の初期値は .data 実行時初期化のため静的に確定できない。

---

# 追記 2026-12-11 16:47 JST — AB 続行（A-0 最優先 / A-1）

- 対象・dump は前節と同一（`Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930` / objdump md5 `e32d8669108dab85c334ce1a8d6f9f7c`）。read-only、push・台帳・state 非接触。
- 判定語彙: `[確定(命令)]` / `[確定(データ)]` / `[確定(XML)]` / `[部分確定]` / `[未確定]`。

## 事実

### A-0.0 前提訂正（重要）: `0x58E870` は text 組版ではない

- **`0x58E870` は TEXT 組版ではない** `[確定(命令)]`。TEXT 組版の実体は **`0x592390`**（クラス名 `TEXT` の vtable `0xa6aec4` の slot2）。
  - 根拠（データ）: `.rdata` に `0x592390` の dword ポインタは 1 個だけ `0xa6aecc`（=`0xa6aec4 + 0x8` = slot2）。vtable `0xa6aec4` のスロットは `[0x58ff30, 0x592250, 0x592390, 0x58fe30, 0x58fe40, 0x5922e0, 0x589d60]`、`+0x1c` のクラス名は `"TEXT"`。`0x592390` は直接 `call` 0 件＝**仮想メソッド経由のみ**。
- `0x58E870` は何の vtable にも載っていない（`.rdata`/`.data` に dword `0x58E870` のポインタ 0 件）`[確定(データ)]`。中身が触る trait は `0xfa4 clipwindow / 0xfa1 visible / 0xfa3 listclip / 0xfe6 filename / 0xfd2 zoom / 0xfcf tile / 0xfe7 filewidth / 0xfe8 fileheight / 0xfcb width / 0xfca height / 0xfda cropx / 0xfd9 cropy / 0xfa6 locus / 0xfab depth / 0xfa7 alpha / 0xfcc red / 0xfcd green / 0xfce blue` で、**`0xfef pagecount / 0xfd6 wraplines / 0xfd3 font / 0xfd4 wrapwidth / 0xfd5 wraplimit / 0xfd8 ishtml` を 1 つも触らない** `[確定(命令)]`。→ `0x58E870` は **tile/image のジオメトリ（zoom・crop・色・alpha・width/height）適用ヘルパ**。`0x58e8e9 cmp eax,0x386`（クラス名 `IMGE`＝ImageTile）で分岐する特例を持つ。
- したがって A-0 の 5 点は **(1) だけ `0x58E870` で literal に答え、2〜5 は TEXT 組版 `0x592390` を正とする**。`0x58E870` が pagecount を出しているという前提は成り立たない。

### A-0.1 `0x58E870` の `0xFCA`(height) 読みの receiver

- 関数入口 `58e89d mov esi,ecx`（ecx=arg0=this）。height を読む 3 site の `mov ecx,<src>` は `[確定(命令)]`:
  - `58ee8b push 0xfca` ← `58ee90 mov ecx,esi`（= **this**）。直前 `58ee79 push 0xfcb` も `mov ecx,esi`。→ this の width/height。
  - `58f62d push 0xfca` ← `58f632 mov ecx,esi`（= **this**）。`58f639 fadd [esp+0x24]`（`0x588cf0` の戻りを加算）。
  - `58f786 push 0xfca` ← `58f78b mov ecx,edi`（= **子孫 tile**）。`edi` は `58f712 mov edi,[edi+0x10]` で `+0x10` を辿った先。`58f78d fmul [esp+0x24]` でスケール。
- 結論 `[確定(命令)]`: receiver は **「0x58E870 を呼ばれた tile 自身（this）」**（2 site）と **「その `+0x10` 子孫 tile」**（1 site）。**text tile でも祖先 window でもない**。呼出側は `57d506 mov ecx,[esi+0x1c]` / `593db0 mov ecx,[ebx+0x50]` / `5a01b3 mov ecx,[esi+0x3c]` のように **子 tile ポインタ**を渡す。this の型は `0x58e8e9 cmp eax,0x386`（IMGE）で分岐するので、少なくとも ImageTile を含む tile クラス。

### A-0.2 `<height>` は XML にあるか / `SetFloat(0xFCA)` writer 全数

- XML `[確定(XML)]`: `book_menu.xml` の **text tile 自体には `<height>` が無い**。`book_menu.xml:98 <text name="book_page_1_text">` の子に `<height>` は無く、代わりに親 rect が **text の height をコピー**する:
  - `book_menu.xml:125 <height> <copy src="child(book_page_2_text)" trait="height"/> </height>`（親 `rect book_page_2_pane`）
  - `book_menu.xml:402 <height> <copy src="child(book_page_1_text)" trait="height"/> </height>`（`rect book_scroll_pane`）
  - → text tile の height は XML ではなく **TEXT 組版が書き込む**。TEXT 組版 `0x592390` が `592951 push 0xfca; 592956 call 0x58ceb0` で height を、`59293d push 0xfcb; ... call 0x58ceb0` で width を SetFloat する `[確定(命令)]`。
- `SetFloat(0xFCA)` の writer（`push 0xfca` の直後 call が `0x58ceb0`）全 **21** site `[確定(命令)]`:
  `0x57d929 / 0x581e39 / 0x581fd6 / 0x592951 / 0x593428 / 0x597e67 / 0x59bc8e / 0x5a1a81 / 0x5a9d96 / 0x5ae61a / 0x5b1774 / 0x5b6f27 / 0x5bb127 / 0x5bc81b / 0x5cf85d / 0x5d0636 / 0x5d3546 / 0x5d4334 / 0x5d788f / 0x5d8b57 / 0x5dbc9b`。
  このうち **text 組版由来は `0x592951`**（`0x592390` 内）。他 20 は各メニューのハンドラ。
  参考: `push 0xfca` の直後が `0x57d300`（float 化 setter ヘルパ）の site が別に 2 件 `0x5b947a / 0x5b95c3`。

### A-0.3 行ピッチ（font line height）

- font 解決 `[確定(命令)]`: `59243a push 0xfd3(font)` → `592445 call 0x588bd0`（GetFloat）→ `59244a fld1 / 59244c fcom`（font と 1.0 比較、`592457` で再読あり）→ `59246d fsub qword [0xa2f928]`（=font-1.0）→ `592473 call 0x9828c0`（float→int）→ `592478 mov edi,eax` → `59247a call 0x576a30` → **`59247f mov ebp,[eax+edi*4]`**（フォント記述子）。
- `0x576a30` は **lazy 生成のフォントマネージャ** `g_b3a6bc`（`0x18` byte、`0x576420` で生成）。`0x576420` は **5 個のフォント（index 1..5, 各 `0x3c` byte）** を `0x5757a0(font, idx, srcGlobal, 1)` で作る。`srcGlobal` は `0xb12e1c / 0xb12e24 / 0xb12e2c / 0xb12e34 / 0xb12e3c`（file 上は 0 か未初期化の runtime 変数）`[確定(データ)]`。`0x5757a0` は `[esi+4]` にファイル名文字列を複製し、`0x5744e0` でフォント資源をロードする。
- したがって **line height の実値は .text の即値ではなく、ロードされるフォント資源（per-font メトリクス）依存** → **未確定**（exe 単体からは数値を確定できない）。font メトリクス比として `0x577c10` 内で使う定数は double `255.0`（`0xa3ddd8`）と float `0.1294 / 0.2314 / 0.4588`（`0xa68a88 / 0xa68a8c / 0xa68a90`、`5789ff..578a34` と `578736..578774` で使用）だが、これらは line pitch そのものではない `[確定(データ)]`。

### A-0.4 `wraplines`(0xFD6) 未設定時の既定

- **`0`（および `<2`）は `0x7fffffff`＝無制限** `[確定(命令)]`。実 site:
  - `5789a1 cmp eax,0x2 / 5789a4 mov edx,0x7fffffff / 5789a9 jge / 5789ab mov [esi+0x1c],edx`、`5789ae cmp [esi+0x20],0x2 / 5789b4 mov [esi+0x20],edx`（out-struct の 2 つの wrap 上限を <2 → 0x7fffffff に clamp）。
  - `5766c6 mov [esi],0x7fffffff`、`5766d7 mov eax,0x7fffffff`（同じ 0→無制限 の慣習）。
  - `59269c mov [esp+0x28],0x7fffffff`（`<1` のとき）。
- → 「0=無制限」で整合する。よって line 数は `wraplines` が主制約（無制限時は height 制約が効かない限り無制限）。

### A-0.5 `pagecount`(0xFEF) の算定

- write `[確定(命令)]`: `0x592390` 内 `5928e5 fild DWORD PTR [esp+0x98]` → `5928fe push 0xfef` → `59290d call 0x58ceb0`（SetFloat(this, pagecount, float(int[frame+0x98]))）。この int は TEXT 組版エンジン（`0x578960`→`0x577c10`）の出力。
- **`0xFEF` は read されない** `[確定(命令)]`: 全 `.text` の `push 0xfef` は `0x58abc6`（trait 名 登録）と `0x5928fe`（本 writer）のみ。engine が読む trait ではない（XML/条件側の受け皿）。
- エンジン側の集計 `[確定(命令)]`: `0x577c10` 末尾 `578b50..578bd9` で out-struct を作る:
  - `578bb5..578bbd`: 行ノードごとに `[line+0x20] + [line+0x18]` を `[out+0x20]` に**加算**（合計高さ）。
  - `578bc3..578bce`: `[out+0x1c] = max([out+0x1c], [line+0x10])`（最大行幅）。
  - `578bd3..578bd6`: `[out+0x30] = [lastNode+0xc]`。
  - → pagecount は **最終 page/line ノードの `[+0xc]`** 由来（`[out+0x30]`）で、単純な `height/lineheight` の 1 命令では書かれていない。**ceil/floor の丸めは `0x577c10` の行/ページ集計の内部**で、命令 1 点に還元できず **部分確定**。

### A-1.6 `0x583E30` の caller 全数

- 直接 `call 0x583e30` は **0 件** `[確定(命令)]`。到達は **tail-jump 1 件のみ**: `578f12 jmp 0x583e30`（関数 `0x578ef0` の末尾）。
- `0x578ef0` の caller は **2 件だけ** `[確定(命令)]`:
  - `40f4d2 call 0x578ef0`（関数 `0x40df80`。直前 `40f4c8 mov ecx,0xb3bdb0; 40f4cd call 0x67cf00`＝グローバル破棄）
  - `497f09 call 0x578ef0`（関数 `0x497e70`。直前 `497f04 call 0x410b00`）
- `.rdata`/`.data` に dword `0x583e30` のポインタ **0 件** `[確定(データ)]`（vtable/atexit 表にも無い）。
- → **`0x583E30` は「閉じるたび」ではなく終了時（グローバル teardown）専用** `[部分確定]`。close として canon 化しない。

### A-1.7 `0x5C` 帯 31 件の `GetFloat(0xFAE)` の `ecx` 由来（1 件ずつ）

- 内訳 `[確定(命令)]`（合計 31）:

| 分類 | 件数 | 内訳（site） |
|---|---:|---|
| menu（`this->tile` = `[reg+4]`） | **22** | `0x5cc200` の 19（例 `0x5cc2b7/0x5cc30b/0x5cc35f/0x5cc3a8/0x5cc3f2/0x5cc43b/0x5cc485/0x5cc4ce/0x5cc518/0x5cc561/0x5cc5ab/0x5cc5f4/0x5cc63e/0x5cc687/0x5cc6d1/0x5cc71a/0x5cc764/0x5cc7ad/0x5cc7f7`）＋ `0x5c6860`(`0x5c6925 [esi+4]`) ＋ `0x5c6af0`(`0x5c6be9 [edi+4]`) ＋ `0x5c6390`(`0x5c647a [ebp+4]`) |
| `[+0x94]` item 表 | **2** | `0x5c6506`(`[ebp+edi*4+0x94]`)、`0x5c67c7`(`esi=[ebp+edi*4+0x94]`) |
| `0x5C3440` 戻り | **1** | `0x5c6f7b`（`5c6f6d call 0x5c3440` → `5c6f72 mov esi,eax`） |
| その他 | **6** | `0x5c2b5c`(`esi=arg`)、`0x5c4734`(`esi=this`)、`0x5c6e32`(`esi=this`)、`0x5c9af7`(`esi=[edi+8]`)、`0x5cf40f`(`esi=this`)、`0x5cf68f`(`edi=[node+8]`) |

- 補足 `[確定(命令)]`: 22 件の `[reg+4]` は全て「`mov ecx,<obj>; call 0x5c3110`（名前→pane 引き）で別オブジェクト `edi` を取ったあと、`mov ecx,[obj+4]`」という同型。`[obj+4]` は `obj` の `tile` フィールド（`docs/chargen_ui_spec.md` §6.2 の `GetFloat(this->tile,0xFAE)` と一致）。名前引きの戻り（`edi`）は **比較対象**であって receiver ではないので「0x5C3440 戻り」には数えない。

### A-1.8 16B entry の実体 / drain / `0x58beca` / `0xb13bc4`

- 16B entry の verbatim `[確定(命令)]`（`0x58a0e1/0x58a12d push 0x10; 58a0e3/58a12f call 0x401f00` で確保し `0x589eb0` で初期化、`0x6aa320` で bucket へ push）:

| offset | 型 | 内容 | 根拠 |
|---|---|---|---|
| `+0x00` | u32 | **trait id** | `589ef5 mov [esi],edx`（edx=id） |
| `+0x04` | u32 | **未初期化/未使用**（`0x589eb0` は書かない） | 初期化命令なし |
| `+0x08` | char* | **名前バッファ**（compact string の ptr） | `589ed8 lea ecx,[esi+8]`→`0x4028d0` |
| `+0x0c` | u16 | string len | `4028d0` は `[edi+6]` を cap、`[edi]` を buf として読む |
| `+0x0e` | u16 | string cap | 同上（`+0x1c` インライン名の 8 byte 文字列） |

  - 8-byte compact string の根拠: `0x4028d0` は `4028fa movzx eax,WORD PTR [edi+0x6]`（cap）と `40290a mov ecx,[edi]`（buf）を読み、`[edi+6]` を長さ上限に `[edi]` へ書く（`std::string` 0x1c ではなく 8B 記述子）。
- `0x58bd50` のノードごとの処理は **free のみ（評価なし）** `[確定(命令)]`:
  - `58bd68 mov eax,[esi+4]`（head node）→ `58bd82 mov eax,[edx+8]; 58bd87 call eax`（owner vtable `+8` で **list node を破棄**、owner=`[esi]`）→ `58bd89 add [esi+0xc],-1`（count--）→ `58bd91 mov ecx,[edi+8]; call 0x401f20`（名前バッファ free）→ `[edi+8]=0; word[edi+0xc]=0; word[edi+0xe]=0` → `58bda6 call 0x401f20`（entry free）。0x58bee0 等の評価呼出は無い。
- `0x58beca` の扱い `[確定(命令)]`: `0x58beca` は **drain `0x58bd50` の中ではなく**、別関数 `0x58bdd0` の中の `58bec8 mov ecx,edi; 58beca call 0x58bee0`。`0x58bdd0` は `+0x14` で連結された container 列を回り、各 container の `[ecx+8]`（`58bebb mov edi,[ecx+8]`）が前回（`edx`）と変わった子 tile だけ **`0x58bee0(edi,0)` を再評価**（`0x58bee0` は `[esi+0x18]==0xFA2`("class") を見る trait ディスパッチ）。→ **評価パス**であり、drain（free パス）とは別物。
- `0xb13bc4` の役割 `[確定(命令)]`: **trait 名の別レジストリ（グローバル・オブジェクト、vtable `0xa6a0f0`）**。`0x58a0a0` の **`'_'` 先頭名**分岐（`58a10e cmp al,0x5f / je 0x58a12d`）だけがここへ `58a15d mov ecx,0xb13bc4; ... call 0x42d800`（map 挿入）で入れる（A-Z/`'&'`/範囲外は `0xb3b0b0 + (idx<<4)` のバケット）。`0xa24a46 mov [0xb13bc4],0xa6a0f0` で vtable を静的初期化。

## 判定

- 受入1（receiver 同定）: **PASS**。`0x58E870` の `0xFCA` 読みは `this`（`esi`、2 site）と `+0x10` 子孫（`edi`、1 site）。「text tile でも祖先 window でもない tile 自身」`[確定(命令)]`。かつ **前提訂正**として TEXT 組版=`0x592390`（`TEXT` vtable `0xa6aec4` slot2）を確定 `[確定(データ)]`。
- 受入3（行ピッチ実値）: **FAIL（未確定）**。line height は `font idx = int(0xFD3 - 1.0)` → `FontManager()[idx]` の per-font メトリクスで、フォント資源（`0x5757a0`/`0x5744e0` が runtime load）依存。exe 単体では数値を出せない。定数 `255.0` / `0.1294` / `0.2314` / `0.4588` はメトリクス比であって line pitch ではない。
- 受入5（pagecount 変換式）: **部分確定**。`pagecount` は TEXT エンジン `0x577c10` の最終 page/line ノード `[+0xc]`（`[out+0x30]`）由来を `fild`→`SetFloat(0xFEF)`（`0x5928fe`）。`0xFEF` は read 0 件。ceil/floor は `0x577c10` 内の行/ページ集計に埋もれ、命令 1 点に還元できない。
- 受入7（31 件内訳）: **PASS**。menu 22 / `[+0x94]` 2 / `0x5C3440` 戻り 1 / その他 6 `[確定(命令)]`。
- 受入8（16B 実体＋drain 1 行）: **PASS**。`{u32 id@0, pad@4, char* buf@8, u16 len@0xc, u16 cap@0xe}`、drain は free のみ、`0x58beca` は別関数 `0x58bdd0` の評価呼出、`0xb13bc4` は `'_'` 名の別 map `[確定(命令)]`。

## 陰性対照

1. **`0x58E870` が vtable に無いことの確認**: `.rdata`/`.data` を dword `0x58E870` で全走査 → 0 件。逆に `0x592390` は 1 件（`0xa6aecc`＝`TEXT` vtable slot2）。→ 「TEXT 組版=`0x592390`」の同定が独立データで裏づく `[確定(データ)]`。
2. **`0x58E870` の trait 非接触の確認**: 関数範囲 `0x58e870..0x58fab0` の `push 0xFxxx` を全列挙し、`0xfef/0xfd6/0xfd3/0xfd4/0xfd5/0xfd8` が 0 件、`0xfca/0xfcb` が在ることを確認。→ 「pagecount を出していない」が陰性で裏づく `[確定(命令)]`。
3. **`0x583E30` caller の陰性**: `call 0x583e30` 0 件、data ポインタ 0 件、tail-jmp 1 件（`0x578f12`）。→ 「閉じるたび」ではなく終了時、の主張が陰性証拠で支えられる `[部分確定]`。
4. **31 件の合計検算**: 22 + 2 + 1 + 6 = 31。`GetFloat(0xFAE)` の `0x5C` 帯が 31 であること（前節の 125 の部分集合）と一致 `[確定(命令)]`。
5. **`0xFEF` read 0 件の確認**: `push 0xfef` は `0x58abc6`（登録）と `0x5928fe`（writer）の 2 件のみ。→ 「read されない」の陰性 `[確定(命令)]`。
6. **16B=16 の算術**: `u32 + pad + (char* + u16 + u16)` = 4 + 4 + 8 = 16。`push 0x10` の確保サイズと一致 `[確定(命令)]`。

## 未確認

- **line height の数値**（A-0.3）。per-font 資源依存のため exe 単体では確定不可。deterministic に出すにはフォント資源（`0x5744e0` がロードするファイル）のメトリクスを読む必要がある。
- **pagecount の厳密な ceil/floor**（A-0.5）。`0x577c10` の行/ページ集計（`[out+0x30] ← [lastNode+0xc]`）の node 意味（最終行か最終ページか）を未確定。
- `0x58E870` の `this` が「window 相当の tile か image tile か」の一般則。型 `0x386`(IMGE) 分岐は確認したが、呼出側の `[menu+0x1c]/[tile+0x3c]/[tile+0x50]` がどのサブクラスかは未確定。
- `0x583E30` が vtable 経由で呼ばれる可能性（静的な data ポインタは 0 件だが、runtime に function pointer を組む可能性は否定できない）。
- `0x58beca` の `0x58bdd0` が「どのイベントで」呼ばれるか（container 変更検出の駆動元）。
- `0xb13bc4` の `'_'` 名が具体的に何か（`_alpha` 等の実名。trait 名表は `0x58a0a0` の通常バケット側にあり、`'_'` 側の実データは runtime 依存）。
