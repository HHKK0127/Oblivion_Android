id: v790
title: v790 — trait 消費の 2 経路（C++ 即値読み vs XML 名前解決）総ざらい
claim: 参考（文書が dead と明記、本 repo の裁定は無し）: clickedfunc/linecount/repeathorizontal/repeatvertical/returnvalue（UESP :591-603 "never actually used"）。
status: confirmed
kind: 確定
targets: 0xFEF, 0x58A0A0, 0x58B220, 0x58C381, 0x58ABC6, 0x58BEE0, 0x58C595, 0xFD5, 0x588BD0, 0x589EB0, 0x58B262, 0x58C33E
evidence: 部分確定
created: 2026-12-09
split: none
claims:
  - {target: -, status: hypothesis, text: "| `pagecount` | `0xFEF` | **reader 0**（即値 GetFloat/GetString/HasTrait 前置 0） | `v758` §7／`v778` |"}
  - {target: -, status: hypothesis, text: "| `wraplimit` | `0xFD5` | **行数上限としての比較 0 件**（dead） | `v734`/`v737`/`v777` |"}
  - {target: -, status: hypothesis, text: "| `pagenum` | `0xFD7` | **ページ送り比較ロジック 0**（reader は render 入力 1） | `v756` |"}
  - {target: -, status: hypothesis, text: "- 注: `wraplimit` は「行数比較 0」であり、**値の getter 自体は 1 site 存在**（`push 0xFD5` @`0x5923FB`、分岐 B の高さ）。だから「完全に reader 0」ではなく「行数上限としては 0」。"}
  - {target: -, status: hypothesis, text: "| `wraplines` | 1（実効上限 `0xFD6`） | 0（set 21 のみ） | C++ reader 1 / XML set-only |"}
  - {target: -, status: hypothesis, text: "1. **登録（名前→id テーブル）**: `push 0xFEF; push \"pagecount\"(0xA6A43C); call 0x58A0A0` @`0x58ABC6`。`0x58A0A0` は先頭文字バケット式の insert（テーブル `0xB3B0B0`、28×16、要素 `{+0=値, +8=名前}`、ctor `0x589EB0`）。→ **name→id（value=id）テーブル**。"}
  - {target: -, status: hypothesis, text: "2. **コンパイル時の id 化**: 評価ノードは **`+0x18 = ID(word)`**。`copy` ハンドラ `0x58C381` が `cmp WORD PTR [edi+0x18],0xFDE`（=string）/ `…,0xFE6`（=filename）と**trait id を即値比較**する（`edi` = ノード、`0x58C392`/`0x58C3CA`）。→ **`trait=\"pagecount\"` は name 解決で id `0xFEF` になり、ノード `+0x18` に入る**（eval 時は id しか残らない）。"}
  - {target: -, status: hypothesis, text: "3. **eval 時の trait slot 解決**: 評価器本体 `0x58BEE0` から `0x58B220(this, id)` を呼ぶ。`0x58B220` は `[this+0x18]` のリストを辿り、`WORD [entry+0x18] == id` の slot を探す（`0x58B262` `movzx edx,WORD PTR [eax+0x18]; cmp edx,esi`）。→ **id → slot の解決**（値取得は `GetFloat` `0x588BD0`）。"}
  - {target: -, status: hypothesis, text: "4. **比較**: `lt` ハンドラ `0x58C595` = `fld [ebx](acc); fld [esp+0x1c](op1); fcompp; test ah,0x41; …`（成立 2.0 / 不成立 1.0、`0x58C5A7`〜）。`copy` ハンドラ `0x58C381` = `acc ← op1`（`0x58C40A fstp [ebx]`）。"}
  - {target: -, status: hypothesis, text: "5. **帰結**: `<lt src=\"book_page_1_text\" trait=\"pagecount\">` → ノード token=`lt`、`+0x18=0xFEF`、src=`book_page_1_text` → op1 = `book_page_1_text` の trait `0xFEF` の値 → acc と比較。**`push 0xFEF` 即値は eval 経路に出ない**（id は ノード `+0x18` にデータとして保持）＝即値 census が見落とす理由。"}
  - {target: -, status: hypothesis, text: "- 既存の補強証拠: `s56_xml_onlyif.md` §1.4「`<onlyif src=\"...\" trait=\"userN\"/>` 形式も存在し、op1 = 該当 trait の実値」。`§1.3` のトークン表（dispatch `0x58C33E`→`0x58C411`、`0x7D1 copy` / `0x7DC lt`）。"}
  - {target: -, status: hypothesis, text: "- コンパイル時の name→id lookup 関数そのもの（`0x58A0A0` は insert。lookup は対称関数だが本便は eval 側 (`+0x18`) で名前解決を確認。lookup 本体は `[部分確定]`）。"}
  - {target: -, status: hypothesis, text: "- ユーザー指示 2026-12-09（v789 パターン 9 の一般化）。XML = `menus/` 実測、C++ = `/tmp/opencode/objdump_text.txt` 実読（`0x58ABC6`/`0x58A0A0`/`0x58C381`/`0x58C595`/`0x58B220`/`0x58BEE0`）。`app/` 非接触・読み取り専用。"}
値表: claims.tsv#43487-43499, targets.tsv

# v790 — trait 消費の 2 経路（C++ 即値読み vs XML 名前解決）総ざらい

- 目的: 「即値 census で reader 0」と判定した trait を列挙し、**XML の名前解決経路**（`trait="name"`）での消費を実測する。即値 census の 0 は (a) C++ 即値読みの否定にすぎず、(b) XML 名前解決 consumer を見落とす（v789 パターン 9 の一般化）。
- 手段: 読み取り専用。XML は `tools/BSAFileExtractor/extracted/menus/`（89 XML ＋ `master_menu_file.txt`）。C++ はローカル objdump 複製 `/tmp/opencode/objdump_text.txt`（112,544,890 B、`/mnt/d` は 9p 断線）。`app/` 非接触。

---

## 1. 即値 census で 0 と判定した trait（列挙）

| trait | id | 「0」の判定 | 出所 |
|---|---|---|---|
| `pagecount` | `0xFEF` | **reader 0**（即値 GetFloat/GetString/HasTrait 前置 0） | `v758` §7／`v778` |
| `wraplimit` | `0xFD5` | **行数上限としての比較 0 件**（dead） | `v734`/`v737`/`v777` |
| `pagenum` | `0xFD7` | **ページ送り比較ロジック 0**（reader は render 入力 1） | `v756` |

- 参考（文書が dead と明記、本 repo の裁定は無し）: `clickedfunc`/`linecount`/`repeathorizontal`/`repeatvertical`/`returnvalue`（UESP `:591-603` "never actually used"）。
- 注: `wraplimit` は「行数比較 0」であり、**値の getter 自体は 1 site 存在**（`push 0xFD5` @`0x5923FB`、分岐 B の高さ）。だから「完全に reader 0」ではなく「行数上限としては 0」。

## 2. XML 全体の使用状況（`trait="name"`=読 / `<name>`=設定）

`menus/` の 89 XML ＋ `master_menu_file.txt`。`master_menu_file.txt` は多数メニューの集約コピーなので、**一意 site は master 以外**で数える。

| trait | 読 `trait="…"` | 設定 `<name>` | 読の演算子 |
|---|---:|---:|---|
| **`pagecount`** | **3**（一意） | 0 | `copy`×2 / `lt`×1 |
| `wraplimit` | **0** | **6** | — |
| `wraplines` | 0 | 21 | — |
| `pagenum` | 0 | 2 | — |
| `childcount` / `child_count` | 40 / 36（incl master dup） | 0 | `copy` のみ |
| `returnvalue` | 0 | 2 | — |
| `repeatvertical` | 0 | 95（incl dup） | — |
| `repeathorizontal` | 0 | 54（incl dup） | — |
| `linecount` / `clickedfunc` | 0 | 0（XML に不在） | — |

### 2.1 `pagecount` の読 site（一意）

```
menus/book_menu.xml:60   <copy src="book_page_1_text" trait="pagecount"/>
menus/book_menu.xml:65   <copy src="book_page_1_text" trait="pagecount"/>
menus/book_menu.xml:241  <lt   src="book_page_1_text" trait="pagecount"/>
（master_menu_file.txt:2321/2326/2502 は同一内容の集約コピー）
```

- `:60/65` は `<min>…</min>` 内の `<copy>`（偶数ページ数の丸め計算）。`:241` は `<visible>` 内の `<lt>`（`(parent()._pagenum + 2) < pagecount` = 次ページが有るとき表示）。**いずれも `pagecount` を値として読む**。

### 2.2 `wraplimit` の set site（一意 6、読 0）

```
menus/book_menu.xml:105 / :136              <wraplimit> 680 </wraplimit>
menus/ingredient_select_menu.xml:366/381/512/527  <wraplimit> 1 | 2 </wraplimit>
```

- `wraplimit` は XML で**設定はされている**（値 680 / 1 / 2）が、`trait="wraplimit"` の**読 site は 0**。「XML に無い」ではなく「**XML で set のみ・read 無し**」。

## 3. 分類（3 値）

| trait | C++ 即値 reader | XML consumer | 分類 |
|---|---|---|---|
| **`pagecount`** | **0** | **3** | **XML consumer あり**（v758 の「reader 0」は即値のみ） |
| `wraplimit` | 1（高さ getter）／**行数比較 0** | **0**（set 6 のみ） | 行数上限としては **両方 0**（dead） |
| `pagenum` | 1（render 入力） | 0（set 2 のみ） | C++ reader 1 / XML set-only |
| `wraplines` | 1（実効上限 `0xFD6`） | 0（set 21 のみ） | C++ reader 1 / XML set-only |
| `linecount`/`clickedfunc` | 未測定 | 0 | **両方 0**（XML にも C++ にも consumer 無し） |
| `returnvalue`/`repeat*` | 未測定 | 0 | XML set-only |

- **「XML にある」＝「実効がある」ではない**: `wraplimit` は set されているが read されず、C++ も行数上限として読まないので **dead のまま**。`repeat*`/`returnvalue` も set のみ。
- `pagecount` だけが「C++ 即値 0 だが XML consumer あり」の実例。

## 4. 名前解決経路の確認（C++ 1 本）

`<lt src="book_page_1_text" trait="pagecount"/>` がどう評価されるか、命令で 1 本追う。

1. **登録（名前→id テーブル）**: `push 0xFEF; push "pagecount"(0xA6A43C); call 0x58A0A0` @`0x58ABC6`。`0x58A0A0` は先頭文字バケット式の insert（テーブル `0xB3B0B0`、28×16、要素 `{+0=値, +8=名前}`、ctor `0x589EB0`）。→ **name→id（value=id）テーブル**。
2. **コンパイル時の id 化**: 評価ノードは **`+0x18 = ID(word)`**。`copy` ハンドラ `0x58C381` が `cmp WORD PTR [edi+0x18],0xFDE`（=string）/ `…,0xFE6`（=filename）と**trait id を即値比較**する（`edi` = ノード、`0x58C392`/`0x58C3CA`）。→ **`trait="pagecount"` は name 解決で id `0xFEF` になり、ノード `+0x18` に入る**（eval 時は id しか残らない）。
3. **eval 時の trait slot 解決**: 評価器本体 `0x58BEE0` から `0x58B220(this, id)` を呼ぶ。`0x58B220` は `[this+0x18]` のリストを辿り、`WORD [entry+0x18] == id` の slot を探す（`0x58B262` `movzx edx,WORD PTR [eax+0x18]; cmp edx,esi`）。→ **id → slot の解決**（値取得は `GetFloat` `0x588BD0`）。
4. **比較**: `lt` ハンドラ `0x58C595` = `fld [ebx](acc); fld [esp+0x1c](op1); fcompp; test ah,0x41; …`（成立 2.0 / 不成立 1.0、`0x58C5A7`〜）。`copy` ハンドラ `0x58C381` = `acc ← op1`（`0x58C40A fstp [ebx]`）。
5. **帰結**: `<lt src="book_page_1_text" trait="pagecount">` → ノード token=`lt`、`+0x18=0xFEF`、src=`book_page_1_text` → op1 = `book_page_1_text` の trait `0xFEF` の値 → acc と比較。**`push 0xFEF` 即値は eval 経路に出ない**（id は ノード `+0x18` にデータとして保持）＝即値 census が見落とす理由。

- 既存の補強証拠: `s56_xml_onlyif.md` §1.4「`<onlyif src="..." trait="userN"/>` 形式も存在し、op1 = 該当 trait の実値」。`§1.3` のトークン表（dispatch `0x58C33E`→`0x58C411`、`0x7D1 copy` / `0x7DC lt`）。

## 5. 一般則（canon 1 行）

> **trait の消費は (a) C++ の即値読みと (b) XML の名前解決の 2 経路がある。即値 census の 0 は (a) の否定にすぎず、(b) を測るまでは「consumer 無し」と言えない。**

- 反映先: `tmp/re/v721_text_draw_canon.md`（冒頭 canon 節）、`tmp/re/v777_xml_traits.md`。

## 6. 適用した書き換え（消さず negative 注記）

- `tmp/re/v758_pagecount.md` §7 / 判定 row2 / port 要件: 「reader 0」→「**即値 site 0。XML consumer は 3 件**（`book_menu.xml:60/65` copy、`:241` lt）」。
- `tmp/re/v756_pagenum.md`（pagenum）: 「比較ロジック 0」に「XML は set 2 / read 0。C++ reader 1」を併記。
- `tmp/re/v777_xml_traits.md`: 一般則 + `wraplimit` の XML set 6/read 0、`pagecount` の XML read 3。
- `tmp/re/00_numbering_ledger.md`: v790 行。

## 陰性対照

- 走査器は生存: `pagecount`（read 3）を検出。同時に `wraplimit`/`pagenum`（read 0、set のみ）と `linecount`/`clickedfunc`（XML 不在）を 0 として観測 → 両側を同一手法で。
- `master_menu_file.txt` を除外しても `book_menu.xml` 単体で pagecount 3 site が残る（集約コピー依存ではない）。

## 未確認

- 即値 census 自体を再走していない trait（`returnvalue`/`repeat*`/`linecount`/`clickedfunc`）の C++ reader 数（本便は XML 側のみ実測。文書は dead と明記）。
- コンパイル時の name→id lookup 関数そのもの（`0x58A0A0` は insert。lookup は対称関数だが本便は eval 側 (`+0x18`) で名前解決を確認。lookup 本体は `[部分確定]`）。
- `childcount`/`child_count` の C++ reader（XML は copy 40/36 で読む。コード側 writer は v264 X-1）。

## 来歴

- ユーザー指示 2026-12-09（v789 パターン 9 の一般化）。XML = `menus/` 実測、C++ = `/tmp/opencode/objdump_text.txt` 実読（`0x58ABC6`/`0x58A0A0`/`0x58C381`/`0x58C595`/`0x58B220`/`0x58BEE0`）。`app/` 非接触・読み取り専用。
