id: v786
title: v786 `0x588c10`（tile trait getter）の `this` クラス — RTTI 解決
claim: v786 `0x588c10`（tile trait getter）の `this` クラス — RTTI 解決
status: confirmed
kind: 確定
targets: 0x588c10, 0xa69110, 0xa69138, 0xa6909c, 0xa690ac, 0xa2f7ec, 0xa6aec4, 0x385, 0x386, 0x38b, 0x581810, 0x58fd90
evidence: 確定(XML), 部分確定, 推測, 未確定
created: 2026-12-09
split: none
claims:
  - {target: 0x588c10, status: hypothesis, text: "# v786 `0x588c10`（tile trait getter）の `this` クラス — RTTI 解決"}
  - {target: 0x588c10, status: hypothesis, text: "- 目的: `0x588c10`（tile から trait/文字列を引く getter。v769 で `GetString(tile,0xfde)` として使用）の `this`（木の母体）クラス名を RTTI から解決する。"}
  - {target: 0x400000, status: hypothesis, text: "- 対象: `/mnt/d/re/Oblivion.exe`（`Get-FileHash -Algorithm MD5` = `CDD2F0C5EFF198D4F26B7B5B54CE4930`、ImageBase `0x400000`、7898624 B）。"}
  - {target: 0x588c10, status: hypothesis, text: "- 手段: `/mnt/d/re/objdump_text.txt`（`0x588c10` = 行 569824）+ `addr_index.tsv` 実読、zword（`function_at`/`instructions_at`/`xrefs`）、PE の `.rdata`/`.data` バイト直読。判定語 `[確定(addr)]` / `[部分確定]` / `[推測]` / `[未確定]`。"}
  - {target: 0x588c10, status: hypothesis, text: "`0x588c10` 先頭（objdump 実読、`0x588c50` は別関数 `FUN_00588c50`）:"}
  - {target: 0x18, status: hypothesis, text: "588c10: 8b 41 18        mov eax,[ecx+0x18]        ; this->[+0x18] = trait リスト head"}
  - {target: 0x8, status: hypothesis, text: "588c18: 8b 74 24 08     mov esi,[esp+0x8]         ; arg = trait id"}
  - {target: 0x8, status: hypothesis, text: "588c20: 8b 50 08        mov edx,[eax+0x8]         ; node->[+0x8] = entry"}
  - {target: 0x18, status: hypothesis, text: "588c26: 0f b7 4a 18     movzx ecx,word[edx+0x18]  ; id = word[entry+0x18]"}
  - {target: 0xa2f7ec, status: hypothesis, text: "588c36: b8 ec f7 a2 00  mov eax,0xa2f7ec           ; 既定 = 空文字列（*(0xa2f7ec)=0）"}
  - {target: 0x8, status: hypothesis, text: "588c3f: 8b 42 08        mov eax,[edx+0x8]         ; return entry->[+0x8] = 文字列ポインタ"}
  - {target: 0x18, status: hypothesis, text: "- `this` で読むフィールドは `[ecx+0x18]`（trait リスト先頭）のみ。id 昇順のリストを線形探索し、文字列値（`entry+8`）を返す getter。不一致時の既定は `0xa2f7ec`（先頭バイトが 0 の空文字列）。"}
  - {target: 0x00, status: hypothesis, text: "| `+0x00` | vtable（Tile 族） |"}
  - {target: 0x10, status: hypothesis, text: "| `+0x10` | ツリーリンク（`FUN_00588c50` が `[this+0x10]` を辿って連鎖を走査） |"}
  - {target: 0x14, status: hypothesis, text: "| `+0x14` | 埋め込み `NiTList<Tile::Value>` の vtable `0xa6909c` |"}
  - {target: 0x18, status: hypothesis, text: "| `+0x18` / `+0x1c` / `+0x20` | そのリストの head / tail / count |"}
  - {target: 0x30, status: hypothesis, text: "| `+0x30` | 埋め込み `NiTList<Tile>` の vtable `0xa690ac` |"}
  - {target: 0x34, status: hypothesis, text: "| `+0x34` / `+0x38` / `+0x3c` | そのリストの head / tail / count |"}
  - {target: 0x588c10, status: hypothesis, text: "- 型推定: `Tile*`（基底 `Tile`）。`0x588c10` が読む `[+0x18]` は埋め込み `NiTList<Tile::Value>`（`[+0x14]`）の head そのもの。"}
  - {target: 0x14, status: hypothesis, text: "ctor 実読（`mov [esi],<vt>` で vtable 立込。4 者が同一の `[+0x14]=0xa6909c` / `[+0x18]=0` / `[+0x30]=0xa690ac` を設置）:"}
  - {target: 0x581810, status: hypothesis, text: "- `0x581810` = TileImage ctor（生成器 `FUN_00590000`・malloc `0x4c`）: `0x58184a mov [esi+0x18],0` / `0x581850 mov [esi+0x14],0xa6909c` / `0x581860 mov [esi+0x30],0xa690ac` / **`0x581873 mov dword ptr [esi],0xa69110`**"}
  - {target: 0x590070, status: hypothesis, text: "- `0x590070` = TileRect ctor（生成器 `FUN_00590070`・malloc `0x44`）: 同形、**`0x5900b7 mov dword ptr [eax],0xa69138`**"}
  - {target: 0x590130, status: hypothesis, text: "- `0x590130` = TileMenu ctor（malloc `0x48`）: 同形、**`0x590177 mov dword ptr [eax],0xa6af14`**"}
  - {target: 0x58fd90, status: hypothesis, text: "- `0x58fd90` = TileText ctor 本体（malloc `0x54` は `0x58fec0`）: 同形、**`0x58fdfc mov dword ptr [esi],0xa6aec4`**"}
  - {target: 0xa690e8, status: hypothesis, text: "| Tile | `0xa690e8` | `0xac132c` | `0xb13240` | `.?AVTile@@` |"}
  - {target: 0xa69110, status: hypothesis, text: "| TileImage | `0xa69110` | `0xac1374` | `0xb13550` | `.?AVTileImage@@` |"}
  - {target: 0xa69138, status: hypothesis, text: "| TileRect | `0xa69138` | `0xac13c0` | `0xb13568` | `.?AVTileRect@@` |"}
  - {target: 0xa6aec4, status: hypothesis, text: "| TileText | `0xa6aec4` | `0xac1d00` | `0xb13ddc` | `.?AVTileText@@` |"}
  - {target: 0xa69110, status: hypothesis, text: "- `0xa69110` の縦埋め込み vtable も実読: `[+0x14]`=`0xa6909c`=`.?AV?$NiTList@PAVValue@Tile@@@@`、`[+0x30]`=`0xa690ac`=`.?AV?$NiTList@PAVTile@@@@`。→ trait リストは `Tile::Value` のリスト。"}
  - {target: 0x588c10, status: hypothesis, text: "- **`0x588c10` は 1466 vtable のどの slot にも載らない** → 仮想メソッドではなく **基底 `Tile` の非仮想メソッド**。静的型は `Tile*` で、具体型は Tile 族のいずれでもよい。"}
  - {target: 0x386, status: hypothesis, text: "- 9 個の `<image>`（= `TileImage`、typecode `0x386`）は、`class_menu.xml:35` / `negotiate_menu.xml:17` のように **`<rect name=\"..._background\"><include src=\"generic_background.xml\"/></rect>`** の `<rect>` の中へ展開される。"}
  - {target: 0x385, status: hypothesis, text: "- → 9 区画の親要素は **`<rect>` = `TileRect`**（typecode `0x385`、vtable `0xa69138`、RTTI `.?AVTileRect@@`）。`_border_thickness`/`width`/`height` はこの rect が持つ。"}
  - {target: 0x588c10, status: hypothesis, text: "`0x588c10` の caller は zword `xrefs` で **57 site**（`by_kind.call`）。実読した代表 site の `this` 供給:"}
  - {target: 0x58eafb, status: hypothesis, text: "| `0x58eafb` | `0x58eaf5 mov ecx,esi` | `FUN_0058e870` の this（Tile レイアウト更新） |"}
  - {target: 0x59099e, status: hypothesis, text: "| `0x59099e` | `0x590997 mov esi,ecx`（ecx=esi） | `FUN_00590970` の this |"}
  - {target: 0x590d4e, status: hypothesis, text: "| `0x590d4e` | `0x590d47 mov esi,ecx` | `FUN_00590d20` の this |"}
  - {target: 0x5922f3, status: hypothesis, text: "| `0x5922f3` ほか | `FUN_00591360`（caller=`FUN_0058e870` と `0x574e00`） | Tile の連鎖処理 |"}
  - {target: 0x59f02e, status: hypothesis, text: "| `0x59f02e` | `0x59f01b mov esi,ecx` / `0x59f02c mov ecx,ebp`（`ebp=[esp+0x18]`） | **引数**（別の Tile） |"}
  - {target: 0x14, status: hypothesis, text: "- どの site も `this` は「呼び手自身の Tile」または「引数/連鎖上の別 Tile」。全 Tile サブクラスの ctor が同一の `[+0x14]/[+0x18]` trait リストを設置するため（事実 2）、渡される `this` の**基底クラスは一致**（`Tile`）。具体 vtable は TileImage / TileRect / TileText 等で異なる。"}
  - {target: 0x18, status: hypothesis, text: "| 1 `this` の推定型 | `Tile*`（`[+0x18]`=`NiTList<Tile::Value>` の head、`[+0x14]` に同リスト vtable `0xa6909c`） | `[確定(588c10)]` |"}
  - {target: 0xa690e8, status: hypothesis, text: "| 2 RTTI クラス名 | 基底 **`Tile`**（`0xa690e8` / `.?AVTile@@`）。vtable 立込 ctor = `0x581810`(TileImage) / `0x590070`(TileRect) / `0x590130`(TileMenu) / `0x58fd90`(TileText) | `[確定(a69110)]` |"}
  - {target: 0xa69138, status: hypothesis, text: "| 3 ツリー上の位置 | 9 `<image>`(TileImage) の親 = **`<rect>` = `TileRect`**（`0xa69138` / `.?AVTileRect@@`） | `[確定(XML)]` |"}
  - {target: 0x588c10, status: hypothesis, text: "- 2 の一行要約: **`0x588c10` は基底 `Tile` の非仮想 getter。`this` は木の各要素 Tile で、generic_background では親 rect = `TileRect`(`0xa69138`) と 9 枚の `TileImage`(`0xa69110`)。**"}
  - {target: 0x591600, status: hypothesis, text: "- 陽性: `0x591600`（TileImage::render、vtable `0xa69110` slot2）は検出される。"}
  - {target: 0x588c10, status: hypothesis, text: "- 陰性: **`0x588c10` / `0x588bd0`（GetFloat）は 0 件** → 仮想でなく非仮想基底メソッド。caller の `FUN_0058e870` / `FUN_00591360` も 0 件（=非仮想）。"}
  - {target: 0x14, status: hypothesis, text: "- 併せて ctor 4 種を実読し、`[+0x14]=0xa6909c` / `[+0x18]=0` / `[+0x30]=0xa690ac` が Tile 族で共通であることを同一手法で確認（存在する側も観測）。"}
  - {target: 0x10, status: hypothesis, text: "- `[+0x10]` の正確な意味（親ポインタか次兄弟リンクか）。`0x59039e mov [edi+0x10],esi` は「現要素→新要素」の向きで、`FUN_00588c50` は `[+0x10]` を辿って連鎖を消費する。`parent()` trait と整合するが断定しない。"}
  - {target: 0x5cca86, status: hypothesis, text: "- v769 の chargen 名 tile（`0x5cca86` の `GetString(tile,0xfde)`）の具体 vtable（TileText 推定）。本タスクでは未走査。"}
  - {target: 0xa2f7ec, status: hypothesis, text: "- 既定文字列 `0xa2f7ec` が専用の空文字列か、直後の `MemoryHeap::` を含む文字列表の先頭かは未確認（先頭 4 バイトが 0 なのは実測）。"}
  - {target: 0x588c10, status: hypothesis, text: "- 正典: `/mnt/d/re/objdump_text.txt`（`0x588c10` = 行 569824）+ `/mnt/d/re/addr_index.tsv`。D: の 9p が断線（`No such device`）していたため Windows 側 `powershell.exe` で抽出。zword は同一 md5 のローカル `/home/hirokikogarumai/zword/samples/Oblivion.exe`（`function_at` / `instructions_at` / `xrefs`）。"}
  - {target: 0xa69138, status: hypothesis, text: "- 先行 canon との整合: `b07_vtable_index.md`（TileRect `0xa69138` / TileText `0xa6aec4`）、`v271_misc_residuals.md`（factory `FUN_005902a0` switch `0x385..0x38b`: `0x385`=TileRect(`0xa69138`) / `0x386`=TileImage(`0xa69110`) / `0x387`=TileText(`0xa6aec4`) / `0x389`=TileMenu(`0xa6af14`) / `0x38b`=TileWindow(`0xa6af3c`)）、`v723_9slice_consumer.md`（TileImage vt `0xa69110`）、`v769_name_unchanged.md`（`0x588c10`=`GetString`）と一致。"}
値表: claims.tsv#43342-43392, targets.tsv

# v786 `0x588c10`（tile trait getter）の `this` クラス — RTTI 解決

- 目的: `0x588c10`（tile から trait/文字列を引く getter。v769 で `GetString(tile,0xfde)` として使用）の `this`（木の母体）クラス名を RTTI から解決する。
- 対象: `/mnt/d/re/Oblivion.exe`（`Get-FileHash -Algorithm MD5` = `CDD2F0C5EFF198D4F26B7B5B54CE4930`、ImageBase `0x400000`、7898624 B）。
- 手段: `/mnt/d/re/objdump_text.txt`（`0x588c10` = 行 569824）+ `addr_index.tsv` 実読、zword（`function_at`/`instructions_at`/`xrefs`）、PE の `.rdata`/`.data` バイト直読。判定語 `[確定(addr)]` / `[部分確定]` / `[推測]` / `[未確定]`。

---

## 事実

### 1. `this`（ecx）の推定型 = `Tile*`

`0x588c10` 先頭（objdump 実読、`0x588c50` は別関数 `FUN_00588c50`）:

```
588c10: 8b 41 18        mov eax,[ecx+0x18]        ; this->[+0x18] = trait リスト head
588c13: 85 c0           test eax,eax
588c18: 8b 74 24 08     mov esi,[esp+0x8]         ; arg = trait id
588c20: 8b 50 08        mov edx,[eax+0x8]         ; node->[+0x8] = entry
588c26: 0f b7 4a 18     movzx ecx,word[edx+0x18]  ; id = word[entry+0x18]
588c2a: 3b ce           cmp ecx,esi
588c2c: 8b 00           mov eax,[eax]             ; node = node->[0] (next)
588c2e: 74 0f           je 588c3f
588c30: 7f 04           jg 588c36                 ; id > arg → not found
588c36: b8 ec f7 a2 00  mov eax,0xa2f7ec           ; 既定 = 空文字列（*(0xa2f7ec)=0）
588c3f: 8b 42 08        mov eax,[edx+0x8]         ; return entry->[+0x8] = 文字列ポインタ
```

- `this` で読むフィールドは `[ecx+0x18]`（trait リスト先頭）のみ。id 昇順のリストを線形探索し、文字列値（`entry+8`）を返す getter。不一致時の既定は `0xa2f7ec`（先頭バイトが 0 の空文字列）。
- ctor 実読（下記 2）による `this` の確定レイアウト:

| offset | 内容 |
|---|---|
| `+0x00` | vtable（Tile 族） |
| `+0x10` | ツリーリンク（`FUN_00588c50` が `[this+0x10]` を辿って連鎖を走査） |
| `+0x14` | 埋め込み `NiTList<Tile::Value>` の vtable `0xa6909c` |
| `+0x18` / `+0x1c` / `+0x20` | そのリストの head / tail / count |
| `+0x30` | 埋め込み `NiTList<Tile>` の vtable `0xa690ac` |
| `+0x34` / `+0x38` / `+0x3c` | そのリストの head / tail / count |

- 型推定: `Tile*`（基底 `Tile`）。`0x588c10` が読む `[+0x18]` は埋め込み `NiTList<Tile::Value>`（`[+0x14]`）の head そのもの。

### 2. ctor が立てる vtable → RTTI クラス名

ctor 実読（`mov [esi],<vt>` で vtable 立込。4 者が同一の `[+0x14]=0xa6909c` / `[+0x18]=0` / `[+0x30]=0xa690ac` を設置）:

- `0x581810` = TileImage ctor（生成器 `FUN_00590000`・malloc `0x4c`）: `0x58184a mov [esi+0x18],0` / `0x581850 mov [esi+0x14],0xa6909c` / `0x581860 mov [esi+0x30],0xa690ac` / **`0x581873 mov dword ptr [esi],0xa69110`**
- `0x590070` = TileRect ctor（生成器 `FUN_00590070`・malloc `0x44`）: 同形、**`0x5900b7 mov dword ptr [eax],0xa69138`**
- `0x590130` = TileMenu ctor（malloc `0x48`）: 同形、**`0x590177 mov dword ptr [eax],0xa6af14`**
- `0x58fd90` = TileText ctor 本体（malloc `0x54` は `0x58fec0`）: 同形、**`0x58fdfc mov dword ptr [esi],0xa6aec4`**

RTTI（`vtable[-1]` = COL、`COL+12` = TypeDescriptor の VA、`TD+8` = 名前。**本 exe は COL フィールドを image_base 加算済みの VA で格納**）:

| クラス | vtable | `vtable[-1]`=COL | TypeDescriptor | RTTI 名 |
|---|---|---|---|---|
| Tile | `0xa690e8` | `0xac132c` | `0xb13240` | `.?AVTile@@` |
| TileImage | `0xa69110` | `0xac1374` | `0xb13550` | `.?AVTileImage@@` |
| TileRect | `0xa69138` | `0xac13c0` | `0xb13568` | `.?AVTileRect@@` |
| TileText | `0xa6aec4` | `0xac1d00` | `0xb13ddc` | `.?AVTileText@@` |

- `0xa69110` の縦埋め込み vtable も実読: `[+0x14]`=`0xa6909c`=`.?AV?$NiTList@PAVValue@Tile@@@@`、`[+0x30]`=`0xa690ac`=`.?AV?$NiTList@PAVTile@@@@`。→ trait リストは `Tile::Value` のリスト。
- **`0x588c10` は 1466 vtable のどの slot にも載らない** → 仮想メソッドではなく **基底 `Tile` の非仮想メソッド**。静的型は `Tile*` で、具体型は Tile 族のいずれでもよい。

### 3. 8/9 区画の親との対応

- 9 個の `<image>`（= `TileImage`、typecode `0x386`）は、`class_menu.xml:35` / `negotiate_menu.xml:17` のように **`<rect name="..._background"><include src="generic_background.xml"/></rect>`** の `<rect>` の中へ展開される。
- → 9 区画の親要素は **`<rect>` = `TileRect`**（typecode `0x385`、vtable `0xa69138`、RTTI `.?AVTileRect@@`）。`_border_thickness`/`width`/`height` はこの rect が持つ。

### 4. caller の `this`

`0x588c10` の caller は zword `xrefs` で **57 site**（`by_kind.call`）。実読した代表 site の `this` 供給:

| site | 直前命令 | `this` の供給元 |
|---|---|---|
| `0x58eafb` | `0x58eaf5 mov ecx,esi` | `FUN_0058e870` の this（Tile レイアウト更新） |
| `0x59099e` | `0x590997 mov esi,ecx`（ecx=esi） | `FUN_00590970` の this |
| `0x590d4e` | `0x590d47 mov esi,ecx` | `FUN_00590d20` の this |
| `0x5922f3` ほか | `FUN_00591360`（caller=`FUN_0058e870` と `0x574e00`） | Tile の連鎖処理 |
| `0x59f02e` | `0x59f01b mov esi,ecx` / `0x59f02c mov ecx,ebp`（`ebp=[esp+0x18]`） | **引数**（別の Tile） |

- どの site も `this` は「呼び手自身の Tile」または「引数/連鎖上の別 Tile」。全 Tile サブクラスの ctor が同一の `[+0x14]/[+0x18]` trait リストを設置するため（事実 2）、渡される `this` の**基底クラスは一致**（`Tile`）。具体 vtable は TileImage / TileRect / TileText 等で異なる。

---

## 判定

| 問 | 答え | ラベル |
|---|---|---|
| 1 `this` の推定型 | `Tile*`（`[+0x18]`=`NiTList<Tile::Value>` の head、`[+0x14]` に同リスト vtable `0xa6909c`） | `[確定(588c10)]` |
| 2 RTTI クラス名 | 基底 **`Tile`**（`0xa690e8` / `.?AVTile@@`）。vtable 立込 ctor = `0x581810`(TileImage) / `0x590070`(TileRect) / `0x590130`(TileMenu) / `0x58fd90`(TileText) | `[確定(a69110)]` |
| 3 ツリー上の位置 | 9 `<image>`(TileImage) の親 = **`<rect>` = `TileRect`**（`0xa69138` / `.?AVTileRect@@`） | `[確定(XML)]` |
| 4 caller 一致 | 全 caller が `Tile*` を渡す（呼び手 this か引数 Tile）。基底一致・具体型は可変 | `[確定(58eaf5)(59f02c)]` |

- 2 の一行要約: **`0x588c10` は基底 `Tile` の非仮想 getter。`this` は木の各要素 Tile で、generic_background では親 rect = `TileRect`(`0xa69138`) と 9 枚の `TileImage`(`0xa69110`)。**

---

## 陰性対照

- 検出器 = `.rdata` 走査（`vtable[-1]`=COL・sig/off/cd=0・`TD+8` 名が `.?AV`）で **1466 vtable** を列挙し、各 slot を照合。
  - 陽性: `0x591600`（TileImage::render、vtable `0xa69110` slot2）は検出される。
  - 陰性: **`0x588c10` / `0x588bd0`（GetFloat）は 0 件** → 仮想でなく非仮想基底メソッド。caller の `FUN_0058e870` / `FUN_00591360` も 0 件（=非仮想）。
- 併せて ctor 4 種を実読し、`[+0x14]=0xa6909c` / `[+0x18]=0` / `[+0x30]=0xa690ac` が Tile 族で共通であることを同一手法で確認（存在する側も観測）。

---

## 未確認

- `[+0x10]` の正確な意味（親ポインタか次兄弟リンクか）。`0x59039e mov [edi+0x10],esi` は「現要素→新要素」の向きで、`FUN_00588c50` は `[+0x10]` を辿って連鎖を消費する。`parent()` trait と整合するが断定しない。
- v769 の chargen 名 tile（`0x5cca86` の `GetString(tile,0xfde)`）の具体 vtable（TileText 推定）。本タスクでは未走査。
- 既定文字列 `0xa2f7ec` が専用の空文字列か、直後の `MemoryHeap::` を含む文字列表の先頭かは未確認（先頭 4 バイトが 0 なのは実測）。

---

## 来歴

- 正典: `/mnt/d/re/objdump_text.txt`（`0x588c10` = 行 569824）+ `/mnt/d/re/addr_index.tsv`。D: の 9p が断線（`No such device`）していたため Windows 側 `powershell.exe` で抽出。zword は同一 md5 のローカル `/home/hirokikogarumai/zword/samples/Oblivion.exe`（`function_at` / `instructions_at` / `xrefs`）。
- バイト直読: `/tmp/opencode/re786_pe.py`（PE セクション→VA）。**注意: 本 exe の RTTI COL フィールドは image_base 加算済みの VA で格納される**（`COL+12` = TypeDescriptor の VA そのもの）。当初 RVA として `image_base+RVA` で辿り外した。
- 先行 canon との整合: `b07_vtable_index.md`（TileRect `0xa69138` / TileText `0xa6aec4`）、`v271_misc_residuals.md`（factory `FUN_005902a0` switch `0x385..0x38b`: `0x385`=TileRect(`0xa69138`) / `0x386`=TileImage(`0xa69110`) / `0x387`=TileText(`0xa6aec4`) / `0x389`=TileMenu(`0xa6af14`) / `0x38b`=TileWindow(`0xa6af3c`)）、`v723_9slice_consumer.md`（TileImage vt `0xa69110`）、`v769_name_unchanged.md`（`0x588c10`=`GetString`）と一致。
- precheck 配慮: MSVC RTTI 名の `?` を保持（`.?AV...`）。`?` 落ち（`.AV...`）は書かない。
