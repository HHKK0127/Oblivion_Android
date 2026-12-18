id: v756
title: v756 `0xFD7`(pagenum, id 4055) の consumer
claim: 0xFD3(font)/0xFD4(wrapwidth)/0xFD5(wraplimit)/0xFD6(wraplines)/0xFD7(pagenum)/0xFD8(ishtml) を**まとめて同一分岐**（[edi+0x2C] |= 2）する型判定。pagenum 固有の処理は無い。
status: confirmed
kind: 確定
targets: 0xFD7, 0x578960, 0xfd8, 0x58B363, 0x592482, 0xFEF, 0xfd5, 0x578C10, 0x58ABD7, 0xA6A434, 0xfd3, 0xfd4
evidence: 確定(命令), 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0xFD7, status: hypothesis, text: "# v756 `0xFD7`(pagenum, id 4055) の consumer"}
  - {target: 0x400000, status: hypothesis, text: "対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。"}
  - {target: 0xFD7, status: hypothesis, text: "- `push 0xFD7`（`68 d7 0f 00 00`）: **2 site**"}
  - {target: 0xFD7, status: hypothesis, text: "- `cmp ...,0xFD7`（`81 fe d7 0f 00 00`）: **1 site**"}
  - {target: 0xFD7, status: hypothesis, text: "- `mov ...,0xFD7` 等の他の即値形: **0 site**"}
  - {target: 0x58ABD7, status: hypothesis, text: "| 登録 | `0x58ABD7` | `68 d7 0f 00 00` | `push 0xA6A434`（名前 `pagenum`）→ `mov ecx,esi` → `call 0x58A0A0` | 名前→id 登録ループ（`0x58A1C0` 帯） |"}
  - {target: 0x592482, status: hypothesis, text: "| getter | `0x592482` | `68 d7 0f 00 00` | `mov ecx,esi` → `call 0x588BD0`（GetFloat, `ret 4`）→ `call 0x9828C0`（f2i） | `FUN_00592390`（TileText render） |"}
  - {target: 0x58B34B, status: hypothesis, text: "| その他（setter 分岐） | `0x58B34B` | `81 fe d7 0f 00 00` | `cmp esi,0xfd7` → `je 0x58B363` | `FUN_0058B2F0`（再レイアウト要求 setter） |"}
  - {target: 0x58ABD7, status: hypothesis, text: "### 登録 site `0x58ABD7`（`[確定(命令)]`）"}
  - {target: 0xfd7, status: hypothesis, text: "- 直後は `push 0xfd7` / `push 0xA6A434` / `mov ecx,esi` / `call 0x58A0A0` の 4 命令組。"}
  - {target: 0x58A0A0, status: hypothesis, text: "`0x58A0A0` は名前登録器（`ret 8`）。`0xA6A434` は名前文字列 `pagenum` の VA（`trait_names.tsv` 行 `4055(0xFD7) pagenum 0xA6A434 0x58ABD7 …`）を再掲。"}
  - {target: 0x58ABC6, status: hypothesis, text: "- 直前の兄弟 site: `0x58ABC6 push 0xFEF`（`pagecount`、名前 `0xA6A43C`）。同ループ内で 1 trait 1 組。"}
  - {target: 0x58B34B, status: hypothesis, text: "### setter 分岐 site `0x58B34B`（`[確定(命令)]`）"}
  - {target: 0058B2F0, status: hypothesis, text: "`FUN_0058B2F0`（`0x58B2F0`..`0x58B670`）内:"}
  - {target: 0xfd4, status: hypothesis, text: "58b333 cmp esi,0xfd4 ; 58b339 je 0x58b363"}
  - {target: 0xfd5, status: hypothesis, text: "58b33b cmp esi,0xfd5 ; 58b341 je 0x58b363"}
  - {target: 0xfd6, status: hypothesis, text: "58b343 cmp esi,0xfd6 ; 58b349 je 0x58b363"}
  - {target: 0xfd7, status: hypothesis, text: "58b34b cmp esi,0xfd7 ; 58b351 je 0x58b363   ; ← 本 site"}
  - {target: 0xfd8, status: hypothesis, text: "58b353 cmp esi,0xfd8 ; 58b359 je 0x58b363"}
  - {target: 0xfd3, status: hypothesis, text: "58b35b cmp esi,0xfd3 ; 58b361 jne 0x58b36f"}
  - {target: 0x2c, status: hypothesis, text: "58b363 or  DWORD PTR [edi+0x2c],0x2           ; 再レイアウト要求ビット"}
  - {target: 0xFD3, status: hypothesis, text: "- `0xFD3`(font)/`0xFD4`(wrapwidth)/`0xFD5`(wraplimit)/`0xFD6`(wraplines)/`0xFD7`(pagenum)/`0xFD8`(ishtml) を**まとめて同一分岐**（`[edi+0x2C] |= 2`）する型判定。pagenum 固有の処理は無い。"}
  - {target: 0xFD5, status: hypothesis, text: "- v734 の `0xFD5` 同型（`0x58B33B`）と一致。`0x58B3xx` 帯に上記 6 trait が 1 個ずつ。"}
  - {target: 0x592482, status: hypothesis, text: "### getter site `0x592482` と値の流れ"}
  - {target: 00592390, status: hypothesis, text: "所属関数は **`FUN_00592390`（TileText render、`0x592390` 起点、`0x592390..0x592A5F`、510 命令）**。`0x592480` の `call edx` 直後の文字描画前段で、他の text trait と同じ「読んで格納」列に並ぶ。"}
  - {target: 0xFD7, status: hypothesis, text: "- `push 0xFD7`（`0x592482`）→ GetFloat（`0x588BD0`）→ f2i（`0x9828C0`）→ `0x59249A mov [esp+0x34],eax`。"}
  - {target: 0x98, status: hypothesis, text: "- 絶対番地（`E` = render entry esp、`D` = entry からの esp 減算。prologue `push -1/SEH/fs:0` + `sub esp,0x98` + `push ebx,ebp,esi,edi` + `push cookie` で `D=0xB8`、`push 0xfd8` pending で `D=0xBC`）: `0x34 - 0xBC = -0x88` → **`E−0x88`**（`[確定(命令)]`、v721/v738 と一致）。"}
  - {target: 0xFD4, status: hypothesis, text: "- 兄弟 trait の格納先（同列、v721 表）: `0xFD4`=`E−0x9C` / `0xFD5`=`E−0x8C` / `0xFD6`=`E−0x90` / `0xFD1`(justify)=`E−0x84`。"}
  - {target: 0x88, status: hypothesis, text: "値 `E−0x88` の全アクセス（render 全域を ESP 追跡で列挙、`/tmp/opencode/v756_trace.py`、命令・`ret N` は objdump 実バイトから算定）:"}
  - {target: 0x59249A, status: hypothesis, text: "| `0x59249A` | `mov [esp+0x34],eax` | 0xBC | `E−0x88` | pagenum を書く（唯一の書込） |"}
  - {target: 0x592848, status: hypothesis, text: "| `0x592848` | `mov edx,[esp+0x30]` | 0xB8 | `E−0x88` | pagenum を読む（分岐 B のみ） |"}
  - {target: 0x5926C9, status: hypothesis, text: "| `0x5926C9` | `mov [esp+0x30],eax` | 0xB8 | `E−0x88` | 分岐 A で別オブジェクト pointer に**上書き** |"}
  - {target: 0x592874, status: hypothesis, text: "| `0x592874` | `mov [esp+0x40],esp` | 0xC8 | `E−0x88` | 分岐 B で BSString 一時の data pointer に**上書き** |"}
  - {target: 0x5926BC, status: hypothesis, text: "- **分岐 A**（fallthrough `0x5926BC`、`ishtml<=0 && fontflag==0`）: `0x5926C9` で `E−0x88` を `0x401F00(0xdc)` の戻りオブジェクト pointer で上書き。→ **pagenum は読まれず破棄**（`FUN_00576670` の 9 引数に載らない、v721 確認済み）。"}
  - {target: 0x592784, status: hypothesis, text: "- **分岐 B**（`0x592784`、`ishtml>0 || fontflag!=0`）: `0x592848` で `E−0x88` を読み、`0x592851 mov [esp+0x94],edx`（`D=0xBC`, `0x94-0xBC=-0x28` → **`E−0x28`**）へ退避。"}
  - {target: 0x28, status: hypothesis, text: "- `E−0x28` は、`E−0x30`(=wrapwidth)/`E−0x2C`(=clamp 後 wraplimit)/`E−0x24`(=wraplines) と**連続する 4 dword ブロック**の一員（先頭 `E−0x4C` 起点の作業域）。"}
  - {target: 0x70, status: hypothesis, text: "- 分岐 B は作業域先頭 `lea eax,[esp+0x70]`（`D=0xBC` → `E−0x4C`）を push（`0x59285C`）し、`0x5928A4 call 0x578C10`（layout/measure、`ret 0x10`）へ渡す。→ **pagenum(`E−0x28`) は引数ブロック（`E−0x4C` 起点構造体）の +0x24 として layout 関数へ渡る**。"}
  - {target: 0x578C10, status: hypothesis, text: "- `0x578C10` → `0x578960`（`0x578960..0x578BFB`、`ret 8`）。`0x578960` は arg2（`=E−0x4C` 構造体）を `esi` に取り:"}
  - {target: 0x57899E, status: hypothesis, text: "- `0x57899E`〜: `[esi+0x1C]`(wrapwidth) / `[esi+0x20]`(wraplimit) を `<2 → INT_MAX` に clamp。"}
  - {target: 0x5789D4, status: hypothesis, text: "- `0x5789D4 mov ecx,[esi+0x24]` → `0x5789F2 mov [eax+0x18],ecx`。**pagenum は vtable `0xA68A70` の 0x1C byte layout node の `+0x18` に格納**（同 node `+0x10`=wrapwidth / `+0x14`=wraplimit / `+0x00`=vtable）。"}
  - {target: 0x5789F5, status: hypothesis, text: "- その node pointer は `0x5789F5 mov [esp+0x70],eax`。後段 `0x578B50 mov ebp,[esp+0x70]` で読み戻す。"}
  - {target: 0x18, status: hypothesis, text: "- **pagenum(`node+0x18`) の唯一の読み**は `0x578B7A mov ecx,[ebp+0x18]`。直後は**リンクリストのスキップカウンタ**（関係比較ではない）:"}
  - {target: 0x18, status: hypothesis, text: "578b7a mov  ecx,[ebp+0x18]   ; = pagenum（スキップ件数）"}
  - {target: 0x1, status: hypothesis, text: "578b82 sub  ecx,0x1"}
  - {target: 0x578b91, status: hypothesis, text: "578b87 je   0x578b91          ; pagenum 回だけ"}
  - {target: 0x578b80, status: hypothesis, text: "578b8d jne  0x578b80"}
  - {target: 0x8, status: hypothesis, text: "578b91 .. 3b c7 / 74 44       ; 到達 node の +0x8 を検査"}
  - {target: 0x8, status: hypothesis, text: "578bb0 lea  ecx,[eax+0x8] ... ; 到達 node 群を計量（[ecx+0x20]+[ecx+0x18] 加算）"}
  - {target: 0xFD7, status: hypothesis, text: "- 条件1（`push 0xFD7` の全 site 分類）: **PASS** — 登録 `0x58ABD7`（1）/ getter `0x592482`（1）。exists(`0x588B80`)・setter(`0x58CEB0`)へ `0xFD7` を渡す site は 0。"}
  - {target: 0xFD7, status: hypothesis, text: "- 条件2（`cmp 0xFD7` の分類）: **PASS** — `0x58B34B` 1 件、`FUN_0058B2F0` の再レイアウト要求分岐（`0xFD3`〜`0xFD8` 一括）。"}
  - {target: 00592390, status: hypothesis, text: "- 条件3（getter 所属関数の断定）: **PASS** — `FUN_00592390`（TileText render、`0x592390..0x592A5F`）。値は `E−0x88` → 分岐 B で `E−0x28`（構造体 +0x24）。"}
  - {target: 0xA68A70, status: hypothesis, text: "- 条件4（ページ送り比較ロジックの断定）: **`[確定(命令)(negative)]`** — **pagenum を大小比較する命令は存在しない**。値は layout node(`0xA68A70`)+0x18 に入り、唯一の読み `0x578B7A` で**デクリメント・スキップカウンタ**（`0x578B80..8d`）として使われる。`cmp`/`fcomp` は無い。「前後ページの比較（pagenum vs 境界/pagecount）」に相当するコードは **0 件**。"}
  - {target: 0xFD7, status: hypothesis, text: "- **consumer の結論**: `0xFD7` の実 consumer は render `FUN_00592390` の 1 getter（`0x592482`）のみで、値は「pagenum 番目の layout node を選ぶ索引」として layout 段（`0x578C10`→`0x578960`）へ渡る。render 内で直接消費されるのは分岐 B のみ（分岐 A は破棄）。 **`[確定(命令)]`（2026-12-09 v790）**: **XML 側も consumer 0**。`menus/book_menu.xml:108/139` が `<pagenum>` を **set**（値は `<copy src=\"book_background\" trait=\"_pagenum\"/>`）するのみで、`trait=\"pagenum\"` の read site は **0**。→ pagenum は C++ reader 1 / XML set 2 / XML read 0（`tmp/re/v790_trait_consumer_paths.md`）。"}
  - {target: 0xFEF, status: hypothesis, text: "- 条件5（`0xFEF` pagecount との関係、1 行）: **PASS** — `0xFD7`(pagenum) は render の**入力**（GetFloat→node+0x18 のページ索引）である一方、`0xFEF`(pagecount) は同 render 尾 `0x5928FE push 0xFEF` → `0x59290D call 0x58CEB0`(SetFloat) で**出力**され、両者を比較する命令は無い（相補だが非参照）。"}
  - {target: 0xFEF, status: hypothesis, text: "- pagecount(0xFEF) は同 render が SetFloat する**出力**側なので、port では producer 側（`0x5928FE` 付近の値生成）を別実装し、pagenum の port と結合しない。"}
  - {target: 0xFD7, status: hypothesis, text: "- **trait 混在なし**: `0xFD7` の site は 3 件すべて独立。近傍の兄弟 site と区別できることを実測:"}
  - {target: 0x5923E6, status: hypothesis, text: "- render の trait push 列は `0x5923E6`(0xFD4) / `0x5923FB`(0xFD5) / `0x592410`(0xFD6) / `0x592425`(0xFD1) / `0x592482`(0xFD7) / `0x592493`(0xFD8) で、**各 1 push・混在なし**。"}
  - {target: 0x58B3, status: hypothesis, text: "- `cmp` 帯 `0x58B3xx` は `0xFD4`/`0xFD5`/`0xFD6`/`0xFD7`/`0xFD8`/`0xFD3` が 1 個ずつ（v734 と一致）。"}
  - {target: 0xfd7, status: hypothesis, text: "- **0 件の否定に使っていない範囲**: `xrefs` は 32-bit で `incomplete`。本件は即値バイト走査（`grep -E`）を根拠にしており、0 件を「無い」の根拠にした箇所は「他即値形 0 site」のみ（`0xfd7` を含む命令は上記 3 件で全部、`grep -cE \"0xfd7\\b\"` = 3）。"}
  - {target: 0x28, status: hypothesis, text: "- **pagenum の比較 0 件**: `E−0x28`（node へ渡る前の pagenum 退避先）への read は render 内で 0 件（write `0x592851` のみ）。node+0x18 の read は `0x578B7A` の 1 件で、比較器ではなくスキップカウンタ。"}
  - {target: 0x18, status: hypothesis, text: "- **node+0x18 消費の到達性 `[部分確定]`**: `0x578960` が作る node は構築時 `[eax+0x4]=0` / `[eax+0xc]=0`（`0x5789E0`/`0x5789DD`）。`0x578B6A`/`0x578B75` は `[ebp+0xc]`/`[ebp+0x4]` を `je 0x578BD9` で gate するため、**この node についてスキップループが実行されるかは node+0x4 が後段で充填されるかに依存**（充填経路は未追跡）。ループ形状（`0x578B7A` のカウンタ利用）自体は `[確定(命令)]`。"}
  - {target: 0058B2F0, status: hypothesis, text: "- `FUN_0058B2F0` の `esi`（trait id 引数）と `edx`（間接 call 戻り値 0x387/0x386 比較）の型対応。pagenum 固有分岐は無い（`0xFD3`〜`0xFD8` 一括）ことのみ確認。"}
  - {target: 0xA68A70, status: hypothesis, text: "- layout node vtable `0xA68A70` のクラス名（構築は `0x577DD9` と `0x5789E6` の 2 箇所）。`0x576F30`/`0x577690`/`0x577AA0` がこの node の +0x18 を読むかは未追跡。"}
  - {target: 0xFEF, status: hypothesis, text: "- `pagecount`(0xFEF) の値の出所（`0x5928E5 fild [E−0x20]`、`E−0x20` は `0x5927CF` で 0 初期化、以降の充填は v758 領域）。"}
  - {target: 0xfd7, status: hypothesis, text: "- 全 site 走査: `grep -nE \"68 d7 0f 00 00\" objdump_text.txt`（2）/ `grep -nE \"0xfd7\\b\"`（3）/ `grep -cE \"81 fe d7 0f 00 00\"`（1）。"}
  - {target: 0x58B2F0, status: hypothesis, text: "- 所属関数・prologue: `addr_index.tsv`（`0xVA<TAB>行`）で行引き → `read` で offset/limit 読み。`0x58B2F0` は `0x58B2EB` int3 後の prologue から入口と確認。"}
  - {target: 0x4028D0, status: hypothesis, text: "- ESP 追跡: `/tmp/opencode/v756_trace.py`（リポジトリ外。objdump は `.text` 実バイト、`ret N` は前方最近接 ret から算定。全 call の ret を列挙し `0x4028D0 ret 8`/`0x576670 ret 0x24`/`0x578C10 ret 0x10`/`0x578960 ret 8` 等を実バイトで確認。"}
  - {target: 0x58B2F0, status: hypothesis, text: "- zword: `function_at`（`0x58B2F0`→`0x58B670`、`0x588BD0`→`0x588C10`）、`decompile`（`0x58B2F0`/`0x588BD0`/`0x578C10`/`0x578960`/`0x577C10`、32-bit のため `__opaque` 多用、構造把握の補助のみ）。"}
  - {target: 0x88, status: hypothesis, text: "- 先行: `tmp/re/v721_text_draw_canon.md`（`E−0x88`=0xFD7、`E−0x28` 退避）、`tmp/re/v734_wraplimit_enforce.md`（同型 site 分類）、`tmp/re/v738_depth_apply.md`（pagenum=depth 独立）、`/mnt/d/re/trait_names.tsv`（`4055(0xFD7) pagenum 0xA6A434 0x58ABD7 …`）。"}
値表: claims.tsv#41763-41831, targets.tsv

# v756 `0xFD7`(pagenum, id 4055) の consumer

対象: `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`、ImageBase `0x400000`）。
正典: `/mnt/d/re/objdump_text.txt`（索引は `/mnt/d/re/addr_index.tsv`）＋ `/mnt/d/re/trait_names.tsv`。
命令読み・pseudocode は zword（`/home/hirokikogarumai/zword/samples/Oblivion.exe`、同一 md5）で補助。

## 事実

### 全 site（即値走査、`.text`）

- `push 0xFD7`（`68 d7 0f 00 00`）: **2 site**
- `cmp ...,0xFD7`（`81 fe d7 0f 00 00`）: **1 site**
- `mov ...,0xFD7` 等の他の即値形: **0 site**
- 合計 **3 site**（`grep -cE "68 d7 0f 00 00"` = 2 / `grep -cE "81 fe d7 0f 00 00"` = 1）。

| 種別 | site | 生バイト | 直後の消費 | 所属関数 |
|---|---|---|---|---|
| 登録 | `0x58ABD7` | `68 d7 0f 00 00` | `push 0xA6A434`（名前 `pagenum`）→ `mov ecx,esi` → `call 0x58A0A0` | 名前→id 登録ループ（`0x58A1C0` 帯） |
| getter | `0x592482` | `68 d7 0f 00 00` | `mov ecx,esi` → `call 0x588BD0`（GetFloat, `ret 4`）→ `call 0x9828C0`（f2i） | `FUN_00592390`（TileText render） |
| その他（setter 分岐） | `0x58B34B` | `81 fe d7 0f 00 00` | `cmp esi,0xfd7` → `je 0x58B363` | `FUN_0058B2F0`（再レイアウト要求 setter） |

### 登録 site `0x58ABD7`（`[確定(命令)]`）

- 直後は `push 0xfd7` / `push 0xA6A434` / `mov ecx,esi` / `call 0x58A0A0` の 4 命令組。
  `0x58A0A0` は名前登録器（`ret 8`）。`0xA6A434` は名前文字列 `pagenum` の VA（`trait_names.tsv` 行 `4055(0xFD7) pagenum 0xA6A434 0x58ABD7 …`）を再掲。
- 直前の兄弟 site: `0x58ABC6 push 0xFEF`（`pagecount`、名前 `0xA6A43C`）。同ループ内で 1 trait 1 組。
- → 値の読み書きではなく**辞書登録**。consumer ではない。

### setter 分岐 site `0x58B34B`（`[確定(命令)]`）

`FUN_0058B2F0`（`0x58B2F0`..`0x58B670`）内:

```
58b333 cmp esi,0xfd4 ; 58b339 je 0x58b363
58b33b cmp esi,0xfd5 ; 58b341 je 0x58b363
58b343 cmp esi,0xfd6 ; 58b349 je 0x58b363
58b34b cmp esi,0xfd7 ; 58b351 je 0x58b363   ; ← 本 site
58b353 cmp esi,0xfd8 ; 58b359 je 0x58b363
58b35b cmp esi,0xfd3 ; 58b361 jne 0x58b36f
58b363 or  DWORD PTR [edi+0x2c],0x2           ; 再レイアウト要求ビット
58b367 mov eax,edi
```

- `0xFD3`(font)/`0xFD4`(wrapwidth)/`0xFD5`(wraplimit)/`0xFD6`(wraplines)/`0xFD7`(pagenum)/`0xFD8`(ishtml) を**まとめて同一分岐**（`[edi+0x2C] |= 2`）する型判定。pagenum 固有の処理は無い。
- v734 の `0xFD5` 同型（`0x58B33B`）と一致。`0x58B3xx` 帯に上記 6 trait が 1 個ずつ。

### getter site `0x592482` と値の流れ

所属関数は **`FUN_00592390`（TileText render、`0x592390` 起点、`0x592390..0x592A5F`、510 命令）**。`0x592480` の `call edx` 直後の文字描画前段で、他の text trait と同じ「読んで格納」列に並ぶ。

- `push 0xFD7`（`0x592482`）→ GetFloat（`0x588BD0`）→ f2i（`0x9828C0`）→ `0x59249A mov [esp+0x34],eax`。
- 絶対番地（`E` = render entry esp、`D` = entry からの esp 減算。prologue `push -1/SEH/fs:0` + `sub esp,0x98` + `push ebx,ebp,esi,edi` + `push cookie` で `D=0xB8`、`push 0xfd8` pending で `D=0xBC`）: `0x34 - 0xBC = -0x88` → **`E−0x88`**（`[確定(命令)]`、v721/v738 と一致）。
- 兄弟 trait の格納先（同列、v721 表）: `0xFD4`=`E−0x9C` / `0xFD5`=`E−0x8C` / `0xFD6`=`E−0x90` / `0xFD1`(justify)=`E−0x84`。

値 `E−0x88` の全アクセス（render 全域を ESP 追跡で列挙、`/tmp/opencode/v756_trace.py`、命令・`ret N` は objdump 実バイトから算定）:

| site | 命令 | D | 絶対 | 動作 |
|---|---|---|---|---|
| `0x59249A` | `mov [esp+0x34],eax` | 0xBC | `E−0x88` | pagenum を書く（唯一の書込） |
| `0x592848` | `mov edx,[esp+0x30]` | 0xB8 | `E−0x88` | pagenum を読む（分岐 B のみ） |
| `0x5926C9` | `mov [esp+0x30],eax` | 0xB8 | `E−0x88` | 分岐 A で別オブジェクト pointer に**上書き** |
| `0x592874` | `mov [esp+0x40],esp` | 0xC8 | `E−0x88` | 分岐 B で BSString 一時の data pointer に**上書き** |

- **分岐 A**（fallthrough `0x5926BC`、`ishtml<=0 && fontflag==0`）: `0x5926C9` で `E−0x88` を `0x401F00(0xdc)` の戻りオブジェクト pointer で上書き。→ **pagenum は読まれず破棄**（`FUN_00576670` の 9 引数に載らない、v721 確認済み）。
- **分岐 B**（`0x592784`、`ishtml>0 || fontflag!=0`）: `0x592848` で `E−0x88` を読み、`0x592851 mov [esp+0x94],edx`（`D=0xBC`, `0x94-0xBC=-0x28` → **`E−0x28`**）へ退避。
- `E−0x28` は、`E−0x30`(=wrapwidth)/`E−0x2C`(=clamp 後 wraplimit)/`E−0x24`(=wraplines) と**連続する 4 dword ブロック**の一員（先頭 `E−0x4C` 起点の作業域）。

### 値の消費者（layout node へ転送、`[確定(命令)]`＋一部 `[部分確定]`）

- 分岐 B は作業域先頭 `lea eax,[esp+0x70]`（`D=0xBC` → `E−0x4C`）を push（`0x59285C`）し、`0x5928A4 call 0x578C10`（layout/measure、`ret 0x10`）へ渡す。→ **pagenum(`E−0x28`) は引数ブロック（`E−0x4C` 起点構造体）の +0x24 として layout 関数へ渡る**。
- `0x578C10` → `0x578960`（`0x578960..0x578BFB`、`ret 8`）。`0x578960` は arg2（`=E−0x4C` 構造体）を `esi` に取り:
  - `0x57899E`〜: `[esi+0x1C]`(wrapwidth) / `[esi+0x20]`(wraplimit) を `<2 → INT_MAX` に clamp。
  - `0x5789D4 mov ecx,[esi+0x24]` → `0x5789F2 mov [eax+0x18],ecx`。**pagenum は vtable `0xA68A70` の 0x1C byte layout node の `+0x18` に格納**（同 node `+0x10`=wrapwidth / `+0x14`=wraplimit / `+0x00`=vtable）。
  - その node pointer は `0x5789F5 mov [esp+0x70],eax`。後段 `0x578B50 mov ebp,[esp+0x70]` で読み戻す。
- **pagenum(`node+0x18`) の唯一の読み**は `0x578B7A mov ecx,[ebp+0x18]`。直後は**リンクリストのスキップカウンタ**（関係比較ではない）:

```
578b7a mov  ecx,[ebp+0x18]   ; = pagenum（スキップ件数）
578b7f..
578b80 mov  edx,ecx
578b82 sub  ecx,0x1
578b85 test edx,edx
578b87 je   0x578b91          ; pagenum 回だけ
578b89 mov  eax,[eax]         ; next リンク
578b8b cmp  eax,edi           ; 0 終端
578b8d jne  0x578b80
578b91 .. 3b c7 / 74 44       ; 到達 node の +0x8 を検査
578bb0 lea  ecx,[eax+0x8] ... ; 到達 node 群を計量（[ecx+0x20]+[ecx+0x18] 加算）
```

- つまり pagenum は「**pagenum 番目の node まで next リンクをたどる**」索引であって、`cmp`/`fcomp` による大小比較ではない。

## 判定

- 条件1（`push 0xFD7` の全 site 分類）: **PASS** — 登録 `0x58ABD7`（1）/ getter `0x592482`（1）。exists(`0x588B80`)・setter(`0x58CEB0`)へ `0xFD7` を渡す site は 0。
- 条件2（`cmp 0xFD7` の分類）: **PASS** — `0x58B34B` 1 件、`FUN_0058B2F0` の再レイアウト要求分岐（`0xFD3`〜`0xFD8` 一括）。
- 条件3（getter 所属関数の断定）: **PASS** — `FUN_00592390`（TileText render、`0x592390..0x592A5F`）。値は `E−0x88` → 分岐 B で `E−0x28`（構造体 +0x24）。
- 条件4（ページ送り比較ロジックの断定）: **`[確定(命令)(negative)]`** — **pagenum を大小比較する命令は存在しない**。値は layout node(`0xA68A70`)+0x18 に入り、唯一の読み `0x578B7A` で**デクリメント・スキップカウンタ**（`0x578B80..8d`）として使われる。`cmp`/`fcomp` は無い。「前後ページの比較（pagenum vs 境界/pagecount）」に相当するコードは **0 件**。
- **consumer の結論**: `0xFD7` の実 consumer は render `FUN_00592390` の 1 getter（`0x592482`）のみで、値は「pagenum 番目の layout node を選ぶ索引」として layout 段（`0x578C10`→`0x578960`）へ渡る。render 内で直接消費されるのは分岐 B のみ（分岐 A は破棄）。 **`[確定(命令)]`（2026-12-09 v790）**: **XML 側も consumer 0**。`menus/book_menu.xml:108/139` が `<pagenum>` を **set**（値は `<copy src="book_background" trait="_pagenum"/>`）するのみで、`trait="pagenum"` の read site は **0**。→ pagenum は C++ reader 1 / XML set 2 / XML read 0（`tmp/re/v790_trait_consumer_paths.md`）。
- 条件5（`0xFEF` pagecount との関係、1 行）: **PASS** — `0xFD7`(pagenum) は render の**入力**（GetFloat→node+0x18 のページ索引）である一方、`0xFEF`(pagecount) は同 render 尾 `0x5928FE push 0xFEF` → `0x59290D call 0x58CEB0`(SetFloat) で**出力**され、両者を比較する命令は無い（相補だが非参照）。
- 条件6（port 要件、2 行）:
  - pagenum は「読み取り専用 float trait → f2i → layout node のページ索引」として実装する（前後ページのゲート判定は作らない。実バイナリにその比較は無い）。
  - pagecount(0xFEF) は同 render が SetFloat する**出力**側なので、port では producer 側（`0x5928FE` 付近の値生成）を別実装し、pagenum の port と結合しない。

## 陰性対照

- **trait 混在なし**: `0xFD7` の site は 3 件すべて独立。近傍の兄弟 site と区別できることを実測:
  - render の trait push 列は `0x5923E6`(0xFD4) / `0x5923FB`(0xFD5) / `0x592410`(0xFD6) / `0x592425`(0xFD1) / `0x592482`(0xFD7) / `0x592493`(0xFD8) で、**各 1 push・混在なし**。
  - `cmp` 帯 `0x58B3xx` は `0xFD4`/`0xFD5`/`0xFD6`/`0xFD7`/`0xFD8`/`0xFD3` が 1 個ずつ（v734 と一致）。
- **0 件の否定に使っていない範囲**: `xrefs` は 32-bit で `incomplete`。本件は即値バイト走査（`grep -E`）を根拠にしており、0 件を「無い」の根拠にした箇所は「他即値形 0 site」のみ（`0xfd7` を含む命令は上記 3 件で全部、`grep -cE "0xfd7\b"` = 3）。
- **pagenum の比較 0 件**: `E−0x28`（node へ渡る前の pagenum 退避先）への read は render 内で 0 件（write `0x592851` のみ）。node+0x18 の read は `0x578B7A` の 1 件で、比較器ではなくスキップカウンタ。

## 未確認

- **node+0x18 消費の到達性 `[部分確定]`**: `0x578960` が作る node は構築時 `[eax+0x4]=0` / `[eax+0xc]=0`（`0x5789E0`/`0x5789DD`）。`0x578B6A`/`0x578B75` は `[ebp+0xc]`/`[ebp+0x4]` を `je 0x578BD9` で gate するため、**この node についてスキップループが実行されるかは node+0x4 が後段で充填されるかに依存**（充填経路は未追跡）。ループ形状（`0x578B7A` のカウンタ利用）自体は `[確定(命令)]`。
- `FUN_0058B2F0` の `esi`（trait id 引数）と `edx`（間接 call 戻り値 0x387/0x386 比較）の型対応。pagenum 固有分岐は無い（`0xFD3`〜`0xFD8` 一括）ことのみ確認。
- layout node vtable `0xA68A70` のクラス名（構築は `0x577DD9` と `0x5789E6` の 2 箇所）。`0x576F30`/`0x577690`/`0x577AA0` がこの node の +0x18 を読むかは未追跡。
- `pagecount`(0xFEF) の値の出所（`0x5928E5 fild [E−0x20]`、`E−0x20` は `0x5927CF` で 0 初期化、以降の充填は v758 領域）。

## 来歴

- 対象: `/mnt/d/re/Oblivion.exe` md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`（`md5sum` 先頭で再確認）。zword 対象 `/home/hirokikogarumai/zword/samples/Oblivion.exe` も同 md5。
- 全 site 走査: `grep -nE "68 d7 0f 00 00" objdump_text.txt`（2）/ `grep -nE "0xfd7\b"`（3）/ `grep -cE "81 fe d7 0f 00 00"`（1）。
- 所属関数・prologue: `addr_index.tsv`（`0xVA<TAB>行`）で行引き → `read` で offset/limit 読み。`0x58B2F0` は `0x58B2EB` int3 後の prologue から入口と確認。
- ESP 追跡: `/tmp/opencode/v756_trace.py`（リポジトリ外。objdump は `.text` 実バイト、`ret N` は前方最近接 ret から算定。全 call の ret を列挙し `0x4028D0 ret 8`/`0x576670 ret 0x24`/`0x578C10 ret 0x10`/`0x578960 ret 8` 等を実バイトで確認。
- zword: `function_at`（`0x58B2F0`→`0x58B670`、`0x588BD0`→`0x588C10`）、`decompile`（`0x58B2F0`/`0x588BD0`/`0x578C10`/`0x578960`/`0x577C10`、32-bit のため `__opaque` 多用、構造把握の補助のみ）。
- 先行: `tmp/re/v721_text_draw_canon.md`（`E−0x88`=0xFD7、`E−0x28` 退避）、`tmp/re/v734_wraplimit_enforce.md`（同型 site 分類）、`tmp/re/v738_depth_apply.md`（pagenum=depth 独立）、`/mnt/d/re/trait_names.tsv`（`4055(0xFD7) pagenum 0xA6A434 0x58ABD7 …`）。
- 本ファイルは新規 1 ファイル。`app/` は未編集。commit しない。
