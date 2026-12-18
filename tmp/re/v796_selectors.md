id: v796
title: v796 menu XML `src` セレクタ列挙と返り値
claim: 各セレクタの返り値（[確定(addr)]＝該当ハンドラの命令で確認、[部分確定]＝命令は確認したが意味の一部が未確定）。
status: confirmed
kind: 確定
targets: 0x138a, 0x1389, 0x138b, 0x138f, 0x389, 0x589390, 0x5898f0, 0x58bab4, 0x6693e8, 0x138c, 0x138d, 0x138e
evidence: 部分確定
created: 2026-12-09
split: none
claims:
  - {target: 0x400000, status: hypothesis, text: "対象: `Oblivion.exe` (md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`)、逆アセンブル `/tmp/opencode/objdump_text.txt`（`.text` のみ、ImageBase 0x400000、`VA = file + 0x400c00`）、XML コーパス `tools/BSAFileExtractor/extracted/menus/`。"}
  - {target: 0x6693e8, status: hypothesis, text: "名前テーブル本体は `.rdata` の file `0x6693e8` 付近（VA `0xa6a1e8` 以降）に連続配置:"}
  - {target: 0x6693e8, status: hypothesis, text: "file 0x6693e8: 'strings\\0sibling\\0screen\\0\\0parent\\0\\0me\\0\\0child\\0\\0\\0zoom\\0\\0\\0\\0y\\0...'"}
  - {target: 0x58a0a0, status: hypothesis, text: "登録ルーチン `0x58a0a0(name, id)` を `push <id>; push <nameptr>` で呼ぶブロック（`0x58afc2`–`0x58b034`）:"}
  - {target: 0x138d, status: hypothesis, text: "| `58afd3: 68 8d 13 00 00` `push 0x138d` / `58afd8: 68 0c a2 a6 00` `push 0xa6a20c` | `child` |"}
  - {target: 0x138a, status: hypothesis, text: "| `58afe4: 68 8a 13 00 00` `push 0x138a` / `58afe9: 68 08 a2 a6 00` `push 0xa6a208` | `me` |"}
  - {target: 0x1389, status: hypothesis, text: "| `58aff5: 68 89 13 00 00` `push 0x1389` / `58affa: 68 00 a2 a6 00` `push 0xa6a200` | `parent` |"}
  - {target: 0x138e, status: hypothesis, text: "| `58b006: 68 8e 13 00 00` `push 0x138e` / `58b00b: 68 f8 a1 a6 00` `push 0xa6a1f8` | `screen` |"}
  - {target: 0x138c, status: hypothesis, text: "| `58b017: 68 8c 13 00 00` `push 0x138c` / `58b01c: 68 f0 a1 a6 00` `push 0xa6a1f0` | `sibling` |"}
  - {target: 0x138f, status: hypothesis, text: "| `58b028: 68 8f 13 00 00` `push 0x138f` / `58b02d: 68 e8 a1 a6 00` `push 0xa6a1e8` | `strings` |"}
  - {target: 0x1389, status: hypothesis, text: "ID は `parent`=0x1389, `me`=0x138a, `sibling`=0x138c, `child`=0x138d, `screen`=0x138e, `strings`=0x138f。0x138b は未登録（穴）。`root` は表に無い。`this` は表に無い（`this\\0` 文字列は file `0x64e060` にあるが別用途で、この表には現れない）。"}
  - {target: 0x385, status: hypothesis, text: "この表は「trait 名」だけでなく、`rect`=0x385, `image`=0x386, `text`=0x387, `menu`=0x389, `window`=0x38b（要素種別）、`copy`=0x7d1, `add`=0x7d2, `onlyif`=0x7e5, `ref`=0x7eb（式演算）、`&last;`=0x6b, `&first;`=0x6a, `&prev;`=0x68, `&next;`=0x69, `&xlist;`=0x6c, `&xitem;`=0x6d（エンティティ値。XML では `<xlist> &xlist; </xlist>` のように trait **値**としてのみ使用）も含む。`&last;` は `src=\"last()\"` の `last`（アンパサンド無し）とは別キー（`0x588ef0` は先頭文字でバケットを決める: 先頭 `&`→bucket 0x1b、先頭英字→bucket 1..26、先頭 `_`→別表）。"}
  - {target: 0x58b800, status: hypothesis, text: "### F3. src 解決関数 `0x58b800(element, name)`"}
  - {target: 0x588fc0, status: hypothesis, text: "引数 `(esi=要素, edi=src文字列)`。`0x588fc0(&argbuf, edi)` で `name` を `func(arg)` に分解し、`func` のIDを返す（`arg` は `[esp+0xc]` に書かれる）。分岐:"}
  - {target: 0x1389, status: hypothesis, text: "58b839: 3d 89 13 00 00   cmp    eax,0x1389      ; parent"}
  - {target: 0x58b86d, status: hypothesis, text: "58b840: 74 2b            je     0x58b86d"}
  - {target: 0x6b, status: hypothesis, text: "58b842: 83 f8 6b         cmp    eax,0x6b        ; &last; と同ID"}
  - {target: 0x5898f0, status: hypothesis, text: "58b84d: e8 9e e0 ff ff   call   0x5898f0        ; 0x58b84b: mov ecx,esi"}
  - {target: 0x10, status: hypothesis, text: "58b852: 8b 40 10         mov    eax,[eax+0x10]"}
  - {target: 0x138a, status: hypothesis, text: "58b888: 2d 8a 13 00 00   sub    eax,0x138a      ; id - 0x138a"}
  - {target: 0x58ba4e, status: hypothesis, text: "58b890: 0f 87 ...        ja     0x58ba4e        ; 範囲外は default"}
  - {target: 0x58bab4, status: hypothesis, text: "58b896: ff 24 85 b4 ba 58 00  jmp DWORD PTR [eax*4+0x58bab4]"}
  - {target: 0x58bab4, status: hypothesis, text: "ジャンプテーブル `0x58bab4`（6 エントリ、id 0x138a..0x138f）:"}
  - {target: 0x138b, status: hypothesis, text: "= me | (0x138b 未登録=default) | sibling | child | screen | strings"}
  - {target: 0x10, status: hypothesis, text: "| `[obj+0x10]` | 親 | `58bfeb: 8b 48 10` `mov ecx,[eax+0x10]`（`0x58bee0` の親鎖遡り）、`589396: 8b 48 10`（`0x589390`）、`58ba52: 8b 46 10` |"}
  - {target: 0x34, status: hypothesis, text: "| `[obj+0x34]` | 子リスト先頭ノード | `58b9b3: 8b 56 34` `mov edx,[esi+0x34]`、`589932: 8b 71 34` `mov esi,[ecx+0x34]` |"}
  - {target: 0x8, status: hypothesis, text: "| `[node+0x8]` | ノードが指す要素 | `58b9b6: 8b 42 08`、`589940: 8b 7e 08` |"}
  - {target: 0x8, status: hypothesis, text: "| `[element+0x8]` | 要素の名前 | `589946: 8b 47 08` `mov eax,[edi+0x8]` |"}
  - {target: 0xc, status: hypothesis, text: "| `[obj]->[+0xc]` | 複合型を返す仮想メソッド | `58bff4` 系 / `589914: 8b 50 0c` |"}
  - {target: 0x389, status: hypothesis, text: "| 型値 `menu`=0x389 | メニュー判定 | `58991b: 3d 89 03 00 00` |"}
  - {target: 0x10, status: hypothesis, text: "| `parent()` | 親要素 `[self+0x10]` | `[確定(58b86d)]` 生バイト `8b 46 10` `mov eax,[esi+0x10]` |"}
  - {target: 0x589930, status: hypothesis, text: "| `child(NAME)` | 子孫のうち名前一致（深さ優先、再帰）の要素 | `[確定(58b9a6→58b9de/589930)]` `call 0x589930`、`58b8d6` 系で `[element+8]` と `NAME` を `0x98539f` 比較 |"}
  - {target: 0x34, status: hypothesis, text: "| `child()` | 直下の先頭の子要素 `[[self+0x34]+8]` | `[確定(58b9ae..58b9b6)]` `58b9b6: 8b 42 08` |"}
  - {target: 0x9836c9, status: hypothesis, text: "| `sibling(NAME)` | 親の直下の子のうち名前一致の要素（自分を含む兄弟） | `[確定(58b922..58b970)]` `58b937: 8b 47 08`（名前）+ `0x9836c9`(strcmp) → `58b970: 8b df` で要素を返す |"}
  - {target: 0x34, status: hypothesis, text: "| `sibling()` | 親の子リスト上で自分の次ノードの要素（末尾なら先頭へ） | `[部分確定(58b8b7..58b90a)]` 引数空時の分岐。返り値の wrap 挙動は命令上 `58b9b6`(=`[[parent+0x34]+8]`) に落ちる |"}
  - {target: 0x68, status: hypothesis, text: "| `screen()` | グローバル manager の `+0x68`＝名前 `MenuRoot` の要素 | `[確定(58ba02/581d3b)]` `58ba0a: 8b 40 68`、`581d3b: 89 47 68`、名前 `0xa690b8`=`MenuRoot` |"}
  - {target: 0x6c, status: hypothesis, text: "| `strings()` | グローバル manager の `+0x6c`＝`Data\\Menus\\strings.xml` メニューの要素 | `[確定(58ba28/581e87)]` `58ba30: 8b 40 6c`、`581e87: 89 47 6c`、`0x590420(MenuRoot,\"Data\\Menus\\strings.xml\")`、名前 `0xa691d8` |"}
  - {target: 0x5898f0, status: hypothesis, text: "| `last()` | `0x5898f0(self)` の `+0x10`。`0x5898f0` は親鎖(+0x10)を遡って型 `0x389`(menu) を確認し `[menu+0x44]` を返す | `[部分確定(58b84b)]` `8b ce` / `e8 9e e0 ff ff`(→5898f0) / `8b 40 10`；`58991b: 3d 89 03 00 00` + `589922: 8b 46 44` |"}
  - {target: 0x58ba4e, status: hypothesis, text: "補足（セレクタではないが `src` に入る形）: 括弧なしの裸名 `src=\"background\"` 等は default ハンドラ `0x58ba4e` に落ち、親鎖を遡って最上位メニュー要素を得て `0x589b10(top, name)` でメニュー木全体を名前検索する（`58ba66: e8 a5 e0 ff ff` `call 0x589b10`）。`0x589390`（`tmp/re/v792_menu_cmd_clicked.md` の locus 鎖末端）は `[obj+0x10]` を遡る同型ループで、`+0x10` が親リンクであることの裏付け。"}
  - {target: 0x6693e8, status: hypothesis, text: "`src` 抽出（陽性対照: `me`/`parent`/... は 0 件でなく出現）と、名前テーブル実体（`0x6693e8` 付近の連続ダンプに `me`/`parent`/`child`/`sibling`/`screen`/`strings` は在り、`root` は無い）の両方で `root` は検出されない。`this\\0` は 1 件あるが file `0x64e060` の別用途文字列で、名前テーブル（`0x58afc2`–`0x58b034` の push 列）にも ID 表にも現れない。よって両者は名前テーブル非登録＝セレクタ非対応。"}
  - {target: 0x34, status: hypothesis, text: "- `sibling()`（引数空）の末尾時の wrap 挙動は命令上 `58b9b6`（`[[parent+0x34]+8]`）へ落ちるが、`[parent+0x34]` が 0 の場合の実挙動は未検証。"}
  - {target: 0x44, status: hypothesis, text: "- `last()` が返す `[menu+0x44]` のフィールド意味（menu 型要素の何を指すか）は未特定。`0x138b` がどの名前に対応するか（未登録の穴）も未確認。"}
  - {target: 0x589390, status: hypothesis, text: "- v792 `tmp/re/v792_menu_cmd_clicked.md`: `0x589390`=locus 鎖末端（`[obj+0x10]` 遡り）と記録。本調査で `[obj+0x10]`=親リンクを同一ループ（`58bfeb` / `589396` / `58ba52`）で再確認。"}
  - {target: 0x58b800, status: hypothesis, text: "- v796（本ファイル）: XML コーパスの `src` セレクタ列挙と、評価器 `0x58b800`＋ID 表＋ジャンプテーブル `0x58bab4` による返り値判定。"}
値表: claims.tsv#43845-43888, targets.tsv

# v796 menu XML `src` セレクタ列挙と返り値

[2026-12-09 18:54 JST]

対象: `Oblivion.exe` (md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`)、逆アセンブル `/tmp/opencode/objdump_text.txt`（`.text` のみ、ImageBase 0x400000、`VA = file + 0x400c00`）、XML コーパス `tools/BSAFileExtractor/extracted/menus/`。

## 事実

### F1. XML コーパス内の `src="..."` 一覧（重複除去）

```
$ cd tools/BSAFileExtractor/extracted/menus/
$ grep -rhoE 'src="[^"]*"' . | grep -E '\(' | sed -E 's/.*src="//; s/"$//' | grep -oE '[A-Za-z_]+\([^)]*\)' | sed -E 's/\(.*//' | sort | uniq -c | sort -rn
   2809 parent
   2703 me
    764 strings
    673 screen
    420 child
    178 sibling
      6 last
```

`src="..."` 総出現数は 15303（うち括弧付きが上記）。`root(` と `this(` は 0 件。

セレクタ（先頭トークン）ごとの完全形:

| 形 | 件数 | 引数 |
|---|---|---|
| `me()` | 2703 | なし |
| `parent()` | 2805 | なし |
| `screen()` | 673 | なし |
| `strings()` | 764 | なし |
| `child(NAME)` | 420 | 要素名（例 `child(button_text)`） |
| `sibling(NAME)` / `sibling()` | 174 / 4 | 要素名 / 空 |
| `last()` | 6 | なし |
| `parent(NAME)` | 4 | 要素名（`parent(item_listing_parent)`、`prefabs/item_listing.xml:61,140,219,280`） |

`<ref src="...">` 形式のみを抽出した場合も括弧付きは `child`（134）と `me`（4）のみで、上記に含まれる。

### F2. セレクタ名は評価器の「名前→数値ID」表に登録される

名前テーブル本体は `.rdata` の file `0x6693e8` 付近（VA `0xa6a1e8` 以降）に連続配置:

```
file 0x6693e8: 'strings\0sibling\0screen\0\0parent\0\0me\0\0child\0\0\0zoom\0\0\0\0y\0...'
```

登録ルーチン `0x58a0a0(name, id)` を `push <id>; push <nameptr>` で呼ぶブロック（`0x58afc2`–`0x58b034`）:

| 命令（アドレス / 生バイト / ニーモニック） | 文字列 (VA) |
|---|---|
| `58afd3: 68 8d 13 00 00` `push 0x138d` / `58afd8: 68 0c a2 a6 00` `push 0xa6a20c` | `child` |
| `58afe4: 68 8a 13 00 00` `push 0x138a` / `58afe9: 68 08 a2 a6 00` `push 0xa6a208` | `me` |
| `58aff5: 68 89 13 00 00` `push 0x1389` / `58affa: 68 00 a2 a6 00` `push 0xa6a200` | `parent` |
| `58b006: 68 8e 13 00 00` `push 0x138e` / `58b00b: 68 f8 a1 a6 00` `push 0xa6a1f8` | `screen` |
| `58b017: 68 8c 13 00 00` `push 0x138c` / `58b01c: 68 f0 a1 a6 00` `push 0xa6a1f0` | `sibling` |
| `58b028: 68 8f 13 00 00` `push 0x138f` / `58b02d: 68 e8 a1 a6 00` `push 0xa6a1e8` | `strings` |

ID は `parent`=0x1389, `me`=0x138a, `sibling`=0x138c, `child`=0x138d, `screen`=0x138e, `strings`=0x138f。0x138b は未登録（穴）。`root` は表に無い。`this` は表に無い（`this\0` 文字列は file `0x64e060` にあるが別用途で、この表には現れない）。

この表は「trait 名」だけでなく、`rect`=0x385, `image`=0x386, `text`=0x387, `menu`=0x389, `window`=0x38b（要素種別）、`copy`=0x7d1, `add`=0x7d2, `onlyif`=0x7e5, `ref`=0x7eb（式演算）、`&last;`=0x6b, `&first;`=0x6a, `&prev;`=0x68, `&next;`=0x69, `&xlist;`=0x6c, `&xitem;`=0x6d（エンティティ値。XML では `<xlist> &xlist; </xlist>` のように trait **値**としてのみ使用）も含む。`&last;` は `src="last()"` の `last`（アンパサンド無し）とは別キー（`0x588ef0` は先頭文字でバケットを決める: 先頭 `&`→bucket 0x1b、先頭英字→bucket 1..26、先頭 `_`→別表）。

### F3. src 解決関数 `0x58b800(element, name)`

引数 `(esi=要素, edi=src文字列)`。`0x588fc0(&argbuf, edi)` で `name` を `func(arg)` に分解し、`func` のIDを返す（`arg` は `[esp+0xc]` に書かれる）。分岐:

```
58b839: 3d 89 13 00 00   cmp    eax,0x1389      ; parent
58b840: 74 2b            je     0x58b86d
58b842: 83 f8 6b         cmp    eax,0x6b        ; &last; と同ID
58b84d: e8 9e e0 ff ff   call   0x5898f0        ; 0x58b84b: mov ecx,esi
58b852: 8b 40 10         mov    eax,[eax+0x10]
58b888: 2d 8a 13 00 00   sub    eax,0x138a      ; id - 0x138a
58b890: 0f 87 ...        ja     0x58ba4e        ; 範囲外は default
58b896: ff 24 85 b4 ba 58 00  jmp DWORD PTR [eax*4+0x58bab4]
```

ジャンプテーブル `0x58bab4`（6 エントリ、id 0x138a..0x138f）:

```
9d b8 58 00 | 4e ba 58 00 | b7 b8 58 00 | a6 b9 58 00 | 02 ba 58 00 | 28 ba 58 00
= 58b89d | 58ba4e | 58b8b7 | 58b9a6 | 58ba02 | 58ba28
= me | (0x138b 未登録=default) | sibling | child | screen | strings
```

### F4. 要素オブジェクトのレイアウト（根拠の命令）

| フィールド | 意味 | 根拠（アドレス / バイト / ニーモニック） |
|---|---|---|
| `[obj+0x10]` | 親 | `58bfeb: 8b 48 10` `mov ecx,[eax+0x10]`（`0x58bee0` の親鎖遡り）、`589396: 8b 48 10`（`0x589390`）、`58ba52: 8b 46 10` |
| `[obj+0x34]` | 子リスト先頭ノード | `58b9b3: 8b 56 34` `mov edx,[esi+0x34]`、`589932: 8b 71 34` `mov esi,[ecx+0x34]` |
| `[node+0x8]` | ノードが指す要素 | `58b9b6: 8b 42 08`、`589940: 8b 7e 08` |
| `[element+0x8]` | 要素の名前 | `589946: 8b 47 08` `mov eax,[edi+0x8]` |
| `[obj]->[+0xc]` | 複合型を返す仮想メソッド | `58bff4` 系 / `589914: 8b 50 0c` |
| 型値 `menu`=0x389 | メニュー判定 | `58991b: 3d 89 03 00 00` |

## 判定

各セレクタの返り値（`[確定(addr)]`＝該当ハンドラの命令で確認、`[部分確定]`＝命令は確認したが意味の一部が未確定）。

| セレクタ | 返すもの（1行） | 判定 |
|---|---|---|
| `me()` | 現在の要素自身（`esi` をそのまま返す） | `[確定(58b89d/58b89e)]` 生バイト `5f` / `8b c6`、`mov eax,esi` |
| `parent()` | 親要素 `[self+0x10]` | `[確定(58b86d)]` 生バイト `8b 46 10` `mov eax,[esi+0x10]` |
| `child(NAME)` | 子孫のうち名前一致（深さ優先、再帰）の要素 | `[確定(58b9a6→58b9de/589930)]` `call 0x589930`、`58b8d6` 系で `[element+8]` と `NAME` を `0x98539f` 比較 |
| `child()` | 直下の先頭の子要素 `[[self+0x34]+8]` | `[確定(58b9ae..58b9b6)]` `58b9b6: 8b 42 08` |
| `sibling(NAME)` | 親の直下の子のうち名前一致の要素（自分を含む兄弟） | `[確定(58b922..58b970)]` `58b937: 8b 47 08`（名前）+ `0x9836c9`(strcmp) → `58b970: 8b df` で要素を返す |
| `sibling()` | 親の子リスト上で自分の次ノードの要素（末尾なら先頭へ） | `[部分確定(58b8b7..58b90a)]` 引数空時の分岐。返り値の wrap 挙動は命令上 `58b9b6`(=`[[parent+0x34]+8]`) に落ちる |
| `screen()` | グローバル manager の `+0x68`＝名前 `MenuRoot` の要素 | `[確定(58ba02/581d3b)]` `58ba0a: 8b 40 68`、`581d3b: 89 47 68`、名前 `0xa690b8`=`MenuRoot` |
| `strings()` | グローバル manager の `+0x6c`＝`Data\Menus\strings.xml` メニューの要素 | `[確定(58ba28/581e87)]` `58ba30: 8b 40 6c`、`581e87: 89 47 6c`、`0x590420(MenuRoot,"Data\Menus\strings.xml")`、名前 `0xa691d8` |
| `last()` | `0x5898f0(self)` の `+0x10`。`0x5898f0` は親鎖(+0x10)を遡って型 `0x389`(menu) を確認し `[menu+0x44]` を返す | `[部分確定(58b84b)]` `8b ce` / `e8 9e e0 ff ff`(→5898f0) / `8b 40 10`；`58991b: 3d 89 03 00 00` + `589922: 8b 46 44` |
| `parent(NAME)` | `parent()` と同一（ハンドラは引数 `NAME` を消費しない） | `[確定(58b86d)]` |
| `root()` | 存在しない（セレクタでない） | `[確定(陰性対照)]` |
| `this()` | 存在しない（セレクタでない） | `[確定(陰性対照)]` |

補足（セレクタではないが `src` に入る形）: 括弧なしの裸名 `src="background"` 等は default ハンドラ `0x58ba4e` に落ち、親鎖を遡って最上位メニュー要素を得て `0x589b10(top, name)` でメニュー木全体を名前検索する（`58ba66: e8 a5 e0 ff ff` `call 0x589b10`）。`0x589390`（`tmp/re/v792_menu_cmd_clicked.md` の locus 鎖末端）は `[obj+0x10]` を遡る同型ループで、`+0x10` が親リンクであることの裏付け。

## 陰性対照

「`root()`/`this()` はセレクタではない」を、陽性（`me` 等は見つかる）と同じ手段で測る:

```
$ grep -rhoE 'src="[^"]*"' tools/BSAFileExtractor/extracted/menus/ | grep -cE '(root|this)\('
0
$ python3 -c "import re;d=open('/home/hirokikogarumai/zword/samples/Oblivion.exe','rb').read();
[print(n, len(re.findall(re.escape(n), d))) for n in [b'root\x00', b'this\x00', b'me\x00', b'parent\x00', b'screen\x00', b'sibling\x00', b'child\x00', b'strings\x00']]"
b'root\x00' 0
b'this\x00' 1
b'me\x00' 141
b'parent\x00' 2
b'screen\x00' 1
b'sibling\x00' 1
b'child\x00' 2
b'strings\x00' 2
```

`src` 抽出（陽性対照: `me`/`parent`/... は 0 件でなく出現）と、名前テーブル実体（`0x6693e8` 付近の連続ダンプに `me`/`parent`/`child`/`sibling`/`screen`/`strings` は在り、`root` は無い）の両方で `root` は検出されない。`this\0` は 1 件あるが file `0x64e060` の別用途文字列で、名前テーブル（`0x58afc2`–`0x58b034` の push 列）にも ID 表にも現れない。よって両者は名前テーブル非登録＝セレクタ非対応。

## 未確認

- `sibling()`（引数空）の末尾時の wrap 挙動は命令上 `58b9b6`（`[[parent+0x34]+8]`）へ落ちるが、`[parent+0x34]` が 0 の場合の実挙動は未検証。
- `last()` が返す `[menu+0x44]` のフィールド意味（menu 型要素の何を指すか）は未特定。`0x138b` がどの名前に対応するか（未登録の穴）も未確認。
- `parent(NAME)` の引数が実行時に無視されることの意図（コンパイラが正規化するのか、単に未使用か）は未確認。
- `screen()` が「現在のメニューの root」ではなく「グローバルな MenuRoot」を返す点を、実機の描画での使われ方で確認していない。

## 来歴

- v792 `tmp/re/v792_menu_cmd_clicked.md`: `0x589390`=locus 鎖末端（`[obj+0x10]` 遡り）と記録。本調査で `[obj+0x10]`=親リンクを同一ループ（`58bfeb` / `589396` / `58ba52`）で再確認。
- v796（本ファイル）: XML コーパスの `src` セレクタ列挙と、評価器 `0x58b800`＋ID 表＋ジャンプテーブル `0x58bab4` による返り値判定。
