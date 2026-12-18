id: v777
title: v777 — XML trait の文書定義とコードの乖離（wraplimit / ishtml / wrapwidth / wraplines）
claim: ラベル: 文書由来は [確定(文書)]。**文書一致はコードの [確定(命令)] に上げない（補強止まり）**。乖離は**コードを正**とする。
status: confirmed
kind: 確定
targets: 0xFD5, 0xFD6, 0xFD8, 0xFCA, 0xFD4, 0x0FD4, 0x0FD5, 0x0FD6, 0x0FD8, 0x57625E, 0x576670, 0x57D7A0
evidence: 確定(命令)
created: 2026-12-09
split: none
claims:
  - {target: 0xFD5, status: hypothesis, text: "- 依頼: A4。XML trait の**文書定義**を取り、コードとの**乖離**を記録する。特に `wraplimit`（0xFD5）と `ishtml`（0xFD8）。"}
  - {target: 0x0FD8, status: hypothesis, text: "- CS ページは**名前↔数値のみ**で意味記述を持たない: `ishtml`=`0x0FD8`（`cs-list-of-element-codes.md:186-188`）、`wraplimit`=`0x0FD5`（`:510-512`）、`wraplines`=`0x0FD6`（`:514-516`）、`wrapwidth`=`0x0FD4`（`:518-520`）。"}
  - {target: 0xFD4, status: hypothesis, text: "- trait 名↔番号: `0xFD4 = wrapwidth` / `0xFD5 = wraplimit` / `0xFD6 = wraplines`（`tmp/re/v679_wrap_rules.md:219-224`）。`0xFD8 = ishtml`（登録 `0x58AB3E`、`tmp/re/v741_branch_closure.md` §1 `[確定(ESM)]`）。CS の数値（§1）と一致。"}
  - {target: 0x14, status: hypothesis, text: "- **実効の行数上限 = `params+0x14` = `wraplines`(0xFD6)**: `tmp/re/v679_wrap_rules.md:231,298`（本体 `0x57625E`）／`tmp/re/v736_wrap_split.md:127,173`／`tmp/re/v737_wrap_stop_trim.md:41-47`。"}
  - {target: 0xFD5, status: hypothesis, text: "- **`wraplimit`(0xFD5) は行数比較に 0 件**: `ctor+0xc` の値ロード 0 件・clamp は tail で上書きされ dead（`tmp/re/v737_wrap_stop_trim.md:140,142`）／`.text` に `0xFD5` を行数上限として比較する命令は存在しない（`tmp/re/v734_wraplimit_enforce.md:85`）／本体でクランプ以外に読みなし（`tmp/re/v679_wrap_rules.md:231,303`）。"}
  - {target: 0xFEF, status: hypothesis, text: "- `pagecount`(0xFEF): C++ 即値 reader **0** だが **XML 3 site で消費**（`menus/book_menu.xml:60/65` `<copy>`、`:241` `<lt>`）。"}
  - {target: 0xFD5, status: hypothesis, text: "- `wraplimit`(0xFD5): XML は **set 6 / read 0**（`book_menu.xml:105/136` `680`、`ingredient_select_menu.xml:366/381/512/527` `1|2`）＝ **set されるが読まれない**（コードも行数上限では読まない → dead のまま）。"}
  - {target: 0xFD8, status: hypothesis, text: "- **`ishtml`(0xFD8) > 0 で計測スキップ・宣言サイズ採用**: `[esp+0x17]=(ishtml>0)`（`tmp/re/v741_branch_closure.md:77`）、`ishtml>0` または font flag ≠0 で layout（`0x576670`）を呼ばず `0xFCA`(height) ← 正規化 `f2i(0xFD5)`（`tmp/re/v740_fca_fcb.md` §7 分岐 B、`tmp/re/v741_branch_closure.md:85-86`）。"}
  - {target: 0xFD5, status: hypothesis, text: "| `wraplimit`(0xFD5) | **行数制限**（`:559-561`） | 行数比較 **0 件**・`wraplimit` は dead、行数上限は `wraplines`(0xFD6) | **乖離**（コードを正） |"}
  - {target: 0xFD6, status: hypothesis, text: "| `wraplines`(0xFD6) | \"alias for wraplimit\"（`:563-565`） | **実効の行数上限**（`params+0x14`） | **乖離**（コードを正） |"}
  - {target: 0xFD8, status: hypothesis, text: "| `isHTML`(0xFD8) | 非 0 で HTML として parse（`:539-541`） | 非 0 で計測スキップ・宣言サイズ採用（`0x5926A4` の分岐） | **整合**（補強止まり） |"}
  - {target: 0xFD4, status: hypothesis, text: "| `wrapwidth`(0xFD4) | 幅を超えない・丸め・<1 で画面幅代替（`:567-571`） | 折返し閾値 `params+8`・`f2i` 丸め・<1 で viewport 比（`0x57D7A0`） | 概ね整合（代替は「画面幅」ではなく **viewport 比**） |"}
  - {target: 0xFD5, status: hypothesis, text: "- **乖離の 1 行**: 文書は `wraplimit`(0xFD5) を行数制限と書き、`wraplines`(0xFD6) をその alias とするが、**コードは逆**で、実効の行数上限は `wraplines`(0xFD6)、`wraplimit`(0xFD5) は行数比較に 0 件（`FUN_00575B40` 内）の dead。**乖離はコードを正**とする。"}
  - {target: 0xFD5, status: hypothesis, text: "- `wraplimit`(0xFD5) が分岐 B（`ishtml>0`）で高さ `0xFCA` になる件（`v740`/`v741`）と、文書の「行数制限」記述の関係。文書はこの高さ用途に触れていない。→ `wraplimit` は **「行数上限としては不活性 / 計測スキップ時の宣言高さとしては入力」** の二面があり、`v737:142` の「完全に不活性」は `FUN_00575B40` の行数文脈に限定した表現。両者の整合は未確認。"}
  - {target: 0xA2FAA8, status: hypothesis, text: "- `[0xA2FAA8]`（`ishtml` 比較定数）の値は `0.0` で確定（`v741` §2）だが、意味（基準値が 0 である設計意図）は未確認。"}
  - {target: 0x14, status: hypothesis, text: "- font 表 `+0x14` フラグの writer と意味（`v741` 未確認）。"}
値表: claims.tsv#42998-43013, targets.tsv

# v777 — XML trait の文書定義とコードの乖離（wraplimit / ishtml / wrapwidth / wraplines）

- 依頼: A4。XML trait の**文書定義**を取り、コードとの**乖離**を記録する。特に `wraplimit`（0xFD5）と `ishtml`（0xFD8）。
- 出典（**コーパス、repo 外**）:
  - `~/research/oblivion-game-spec/sources/uesp-oblivion-xml-traits.md`（UESP、`md5 8eb7e5d7ba06e63764638c9f7a78a561`、38878 文字）
  - `~/research/oblivion-game-spec/sources/cs-list-of-element-codes.md`（CS、`md5 8f13e7e3287d7364f052e89c2f11802d`、5644 文字）
- 取得: imozuru `scripts/fetch.py`（検査付き）。両方 `OK`。再取得 URL は §来歴。
- ラベル: 文書由来は `[確定(文書)]`。**文書一致はコードの `[確定(命令)]` に上げない（補強止まり）**。乖離は**コードを正**とする。
- 本文コピーはしない。下記は**引用（ファイル名＋行）と判定に必要な最小の語句のみ**。

---

## 事実

### 1. 文書の該当箇所 `[確定(文書)]`

| trait | 文書の記述（引用・最小） | 出典（file:行） |
|---|---|---|
| `isHTML` | "If this value is non-zero, the string is parsed as HTML before being displayed." | `uesp-oblivion-xml-traits.md:539-541` |
| `wraplimit` | "its text will be limited to this many lines, and extra lines of text will not be displayed." | `uesp-oblivion-xml-traits.md:559-561` |
| `wraplines` | "To be determined. Based on its usage in vanilla, it appears to be an alias for wraplimit." | `uesp-oblivion-xml-traits.md:563-565` |
| `wrapwidth` | "word-wrap to avoid exceeding this width in pixels" / "rounded down to the nearest integer. If it is lower than 1, then the (normalized) width of the screen is used instead." | `uesp-oblivion-xml-traits.md:567-571` |

- 文書の `wrapwidth` は「丸め（`f2i`）」と「<1 の代替」の 2 点を明記する（`:571`）。
- 文書の `Unused` 節は**別の 5 trait** を dead と明記する: `clickedfunc`/`linecount`/`repeathorizontal`/`repeatvertical`/`returnvalue`（`uesp-oblivion-xml-traits.md:591,595-603`、「Disassembly of the executable confirms that these traits are considered valid, but are never actually used by the executable.」`:593`）。**`wraplimit` はこの節に無い**（文書は `wraplimit` を「使用中」とみなしている）。 **`[確定(命令)]`（2026-12-09 v791）**: この 5 件は **コードでも dead**（C++ 即値 reader **0**＝`push <id>` は登録 1 件のみ／**XML read 0**）。`repeathorizontal`/`repeatvertical`/`returnvalue` は XML で **set される**（27/48/2）が read されない＝ **consumer ではない**。`clickedfunc`/`linecount` は XML にも不在。→ **文書とコード一致**（乖離なし）。詳細 `tmp/re/v791_click_line_repeat.md`。
- CS ページは**名前↔数値のみ**で意味記述を持たない: `ishtml`=`0x0FD8`（`cs-list-of-element-codes.md:186-188`）、`wraplimit`=`0x0FD5`（`:510-512`）、`wraplines`=`0x0FD6`（`:514-516`）、`wrapwidth`=`0x0FD4`（`:518-520`）。

### 2. コード側 `[確定(命令)]`

- trait 名↔番号: `0xFD4 = wrapwidth` / `0xFD5 = wraplimit` / `0xFD6 = wraplines`（`tmp/re/v679_wrap_rules.md:219-224`）。`0xFD8 = ishtml`（登録 `0x58AB3E`、`tmp/re/v741_branch_closure.md` §1 `[確定(ESM)]`）。CS の数値（§1）と一致。
- **実効の行数上限 = `params+0x14` = `wraplines`(0xFD6)**: `tmp/re/v679_wrap_rules.md:231,298`（本体 `0x57625E`）／`tmp/re/v736_wrap_split.md:127,173`／`tmp/re/v737_wrap_stop_trim.md:41-47`。
- **`wraplimit`(0xFD5) は行数比較に 0 件**: `ctor+0xc` の値ロード 0 件・clamp は tail で上書きされ dead（`tmp/re/v737_wrap_stop_trim.md:140,142`）／`.text` に `0xFD5` を行数上限として比較する命令は存在しない（`tmp/re/v734_wraplimit_enforce.md:85`）／本体でクランプ以外に読みなし（`tmp/re/v679_wrap_rules.md:231,303`）。
- **trait 消費は 2 経路**（canon 1 行、v790）: **(a) C++ の即値読み**と **(b) XML の名前解決**（`trait="name"` → compile で id 化 → eval）。**即値 census の 0 は (a) の否定にすぎず、(b) を測るまで「consumer 無し」と言えない**。実測（`tmp/re/v790_trait_consumer_paths.md`）:
  - `pagecount`(0xFEF): C++ 即値 reader **0** だが **XML 3 site で消費**（`menus/book_menu.xml:60/65` `<copy>`、`:241` `<lt>`）。
  - `wraplimit`(0xFD5): XML は **set 6 / read 0**（`book_menu.xml:105/136` `680`、`ingredient_select_menu.xml:366/381/512/527` `1|2`）＝ **set されるが読まれない**（コードも行数上限では読まない → dead のまま）。
- **`ishtml`(0xFD8) > 0 で計測スキップ・宣言サイズ採用**: `[esp+0x17]=(ishtml>0)`（`tmp/re/v741_branch_closure.md:77`）、`ishtml>0` または font flag ≠0 で layout（`0x576670`）を呼ばず `0xFCA`(height) ← 正規化 `f2i(0xFD5)`（`tmp/re/v740_fca_fcb.md` §7 分岐 B、`tmp/re/v741_branch_closure.md:85-86`）。

### 3. 対置（文書 ↔ コード）

| trait | 文書 | コード | 関係 |
|---|---|---|---|
| `wraplimit`(0xFD5) | **行数制限**（`:559-561`） | 行数比較 **0 件**・`wraplimit` は dead、行数上限は `wraplines`(0xFD6) | **乖離**（コードを正） |
| `wraplines`(0xFD6) | "alias for wraplimit"（`:563-565`） | **実効の行数上限**（`params+0x14`） | **乖離**（コードを正） |
| `isHTML`(0xFD8) | 非 0 で HTML として parse（`:539-541`） | 非 0 で計測スキップ・宣言サイズ採用（`0x5926A4` の分岐） | **整合**（補強止まり） |
| `wrapwidth`(0xFD4) | 幅を超えない・丸め・<1 で画面幅代替（`:567-571`） | 折返し閾値 `params+8`・`f2i` 丸め・<1 で viewport 比（`0x57D7A0`） | 概ね整合（代替は「画面幅」ではなく **viewport 比**） |

---

## 判定

| 条件 | 結果 | 根拠 |
|---|---|---|
| 条件1 `wraplimit` の文書記述を引く | PASS | `uesp-oblivion-xml-traits.md:559-561` |
| 条件2 `wraplimit` の**乖離**を 1 行で記録（コードを正） | **PASS** | 文書=行数制限 / コード=比較0件・dead、実効上限は `wraplines`（§2 `v737:140,142` / `v734:85` / `v679:231,298`） |
| 条件3 `ishtml` の文書記述を引く | PASS | `uesp-oblivion-xml-traits.md:539-541` |
| 条件4 `ishtml` が v740 の「非0で計測スキップ・宣言サイズ採用」と整合 | **PASS（一致＝補強止まり）** | §2 `v741:77,85-86`、`v740` §7。文書の「HTML parse」を `[確定(命令)]` に上げない |
| 条件5 `wrapwidth`/`wraplines` の文書定義を引く | PASS | `uesp-oblivion-xml-traits.md:563-565`（wraplines）/ `:567-571`（wrapwidth） |

- **乖離の 1 行**: 文書は `wraplimit`(0xFD5) を行数制限と書き、`wraplines`(0xFD6) をその alias とするが、**コードは逆**で、実効の行数上限は `wraplines`(0xFD6)、`wraplimit`(0xFD5) は行数比較に 0 件（`FUN_00575B40` 内）の dead。**乖離はコードを正**とする。

---

## 陰性対照

- **文書は dead trait を列挙できる**: `uesp-oblivion-xml-traits.md:591-603` は `clickedfunc`/`linecount`/`repeathorizontal`/`repeatvertical`/`returnvalue` を `Unused` と明記（`:593`）。この節に `wraplimit` は無い。→ §1 の「`wraplimit` が定義として引ける」ことは grep 漏れでなく、**文書が実際に `wraplimit` を「使用中」と分類している**ことの証拠。文書の分類器は dead trait を検出できる（正の対照）。
- **CS ページは意味を持たない**: `cs-list-of-element-codes.md` を `wrap|html` で検索すると名前と数値の行のみ（`:186-188,510-520`）。意味記述が無いため、文書の意味記述を**反証も補強もしない**（名前↔番号の一致確認に限定）。
- **取得が空/エラーページでない**: `fetch.py` が両方 `OK`、文字数 38878 / 5644。UESP 側は `oldid=3125415` を含む（`uesp-oblivion-xml-traits.md:607`）。404・ログイン壁・空本文ではない。
- **grep の網羅**: UESP ページの `wrap` 全出現は `:559-571` のみ、`html`（HTML 本文として）は `:539-541,549,553`。他ページ由来の重複定義は無い。

---

## 未確認

- `ishtml` が実際に「HTML として parse」するコード（タグ処理器）の所在は本便未確認。確認したのは **`ishtml>0` が計測スキップ経路を選ぶこと**まで（`v740`/`v741`）。文書の "parsed as HTML" と、宣言サイズ採用の関係は**推測**で結んである（整合＝補強止まり）。
- `wraplimit`(0xFD5) が分岐 B（`ishtml>0`）で高さ `0xFCA` になる件（`v740`/`v741`）と、文書の「行数制限」記述の関係。文書はこの高さ用途に触れていない。→ `wraplimit` は **「行数上限としては不活性 / 計測スキップ時の宣言高さとしては入力」** の二面があり、`v737:142` の「完全に不活性」は `FUN_00575B40` の行数文脈に限定した表現。両者の整合は未確認。
- `[0xA2FAA8]`（`ishtml` 比較定数）の値は `0.0` で確定（`v741` §2）だが、意味（基準値が 0 である設計意図）は未確認。
- font 表 `+0x14` フラグの writer と意味（`v741` 未確認）。
- trait の意味を定義する他文書（CS の「Oblivion XML」ページ等）の有無。本便は指定 2 ページのみ。

---

## 来歴

- 2026-12-09: A4 として新規作成。**本便のみで完結**、`app/` 非接触、原本上書きなし、`commit` しない。
- 取得（`fetch.py`、直接 HTTP、間隔を空けて実施）:
  - `https://en.uesp.net/wiki/Oblivion_Mod:Oblivion_XML/Traits` → `OK` / `uesp-oblivion-xml-traits.md` / 38878 文字
  - `https://cs.uesp.net/wiki/List_of_Element_Codes` → `OK` / `cs-list-of-element-codes.md` / 5644 文字
  - 保存先は **コーパス `~/research/oblivion-game-spec/sources/`（repo 外）**。repo への 5.6MB 取込なし。
- 引用したコード側裁定: `tmp/re/v679_wrap_rules.md`、`tmp/re/v734_wraplimit_enforce.md`、`tmp/re/v736_wrap_split.md`、`tmp/re/v737_wrap_stop_trim.md`、`tmp/re/v740_fca_fcb.md`、`tmp/re/v741_branch_closure.md`。
- 台帳（`tmp/re/00_numbering_ledger.md`）への登録は本便では行わない（成果物 1 ファイルの制約）。**メインで登録**。
- precheck 留意: 本文に MSVC RTTI 名の `?` 落ち（`.AV…`）と簡体字専用字を書かない。
