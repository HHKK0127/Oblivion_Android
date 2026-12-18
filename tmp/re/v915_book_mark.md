id: v915
title: v915 — 栞（book_mark）の位置と描画条件（Lane E）
claim: 唯一のヒット L365 は book_scroll_bar（vertical_scroll.xml include）の user6=12（スクロールつまみの id）のコメントであり、book_mark 要素ではない。[部分確定]（XML 実読）
status: confirmed
kind: 確定
targets: 0x840, 0x00006787, 0x000f, 0x00f0, 0x0f00, 0x40000000, 0x668de8, 0x81007, 0xf000
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 0x40000000, status: hypothesis, text: "- `Oblivion - Textures - Compressed.bsa`（`files_compressed=True`、`size & 0x40000000` クリア＝圧縮として zlib 展開）"}
  - {target: 0x840, status: hypothesis, text: "3. `book_mark.dds`（70x840、A4R4G4B4）を抽出・デコードし、alpha>0 の外接矩形を出す。"}
  - {target: 0x668de8, status: hypothesis, text: "- `Oblivion.exe` のバイナリ文字列走査: `book_mark` 0 件、`book_mark.dds` 0 件、`menus\\book\\` 0 件、`book_background` 0 件。`book_menu` は `Data\\Menus\\book_menu.xml`（オフセット `0x668de8`）の 1 件のみ。`[部分確定]`（バイナリ文字列走査。命令アドレスによる参照解析は未実施）"}
  - {target: 0x00006787, status: hypothesis, text: "textures\\menus\\book\\book_mark.dds  size=0x00006787 raw=26503 comp=True out=262272"}
  - {target: 0x81007, status: hypothesis, text: "header   124, flags 0x81007, width 128, height 1024, mips 0"}
  - {target: 0x41, status: hypothesis, text: "pf       flags 0x41, fourCC 0, bits 16"}
  - {target: 0x0f00, status: hypothesis, text: "masks    R=0x0f00 G=0x00f0 B=0x000f A=0xf000（A4R4G4B4）"}
  - {target: 0x840, status: hypothesis, text: "alpha>0 bbox  x 0..69, y 0..839 -> 70x840, offset (0,0)"}
  - {target: 0x840, status: hypothesis, text: "- bbox は **70x840 @ (0,0)**（既知値と一致）。幅 70 との差は 0。原点は (0,0) なので UV オフセット停止条件は不発。`[部分確定]`（実行で観測）"}
  - {target: 0x840, status: hypothesis, text: "- 注: 画布は 128x1024 で内容は左上 70x840。右 58 列・下 184 行は alpha==0。`[部分確定]`（実行で観測）"}
  - {target: 0x840, status: hypothesis, text: "- 栞を描画する設計にする場合は、要素が存在しないので位置・サイズ（depth / x / y / width / height / visible）を人間が決める。DDS 側の実測値は bbox 70x840 @ (0,0)、画布 128x1024、alpha>0 16.9792%。"}
値表: claims.tsv#46740-46750, targets.tsv

# v915 — 栞（book_mark）の位置と描画条件（Lane E）

計測日: 2026-12-15。Lane E（`app/` 編集なし・端末なし・commit なし・正典 read-only）。
作業ディレクトリ: `/tmp/opencode/v915_book_mark`（抽出物。docs へバイナリを置かない）。
入力:
- 正典 `tools/BSAFileExtractor/extracted/menus/book_menu.xml`（md5 `df24acaa2a0724482e538e574b7b3833`、13900 B、475 行）
- `/mnt/d/re/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）
- `Oblivion - Textures - Compressed.bsa`（`files_compressed=True`、`size & 0x40000000` クリア＝圧縮として zlib 展開）

**状態: 前提不一致で停止。`book_mark` という要素は `book_menu.xml` に存在しない（行番号なし）。**
DDS の抽出・デコード・alpha>0 bbox は実施完了（§3）。位置計算（§2）とページ送り（§4）は要素が無いため算出不能。

## 質問

1. `book_mark` 要素の行番号・親・depth・x・y・width・height・visible・trait を全部書き、x が右端基準か左端基準か、copy 元は何か。
2. v909 の連鎖（paper + 祖先 transform）で絶対位置を計算し、紙の右端 1344 canvas との距離を出す。
3. `book_mark.dds`（70x840、A4R4G4B4）を抽出・デコードし、alpha>0 の外接矩形を出す。
4. ページ送りで栞が動くか（y に `_pagenum` や page 依存があるか）を書く。

---

## 事実

### 1. `book_mark` 要素の探索（すべて不在） [部分確定]（XML・アーカイブ・バイナリ文字列の実読）

`book_menu.xml` に `book_mark` という要素は **無い**。要素ノードの属性はすべて「該当なし」となる。

```text
属性         値
行番号       なし（要素が存在しない）
親           なし
depth        なし
x            なし（右端基準/左端基準のどちらでもない）
y            なし
width        なし
height       なし
visible      なし
trait        なし
copy 元      なし
```

探索結果（原文）:

```text
$ rg -n -i "mark" tools/BSAFileExtractor/extracted/menus/book_menu.xml
365:				<user6> 12 </user6>			<!-- marker's id - must change to enable dragging -->
```

- 唯一のヒット L365 は `book_scroll_bar`（`vertical_scroll.xml` include）の `user6=12`（スクロールつまみの id）のコメントであり、`book_mark` 要素ではない。`[部分確定]`（XML 実読）
- `book_menu.xml` 内の `<filename>` は次の 3 つだけ（L34 / L288 / L311）。`book_mark.dds` は無い。`[部分確定]`（XML 実読）

```text
L34   Menus\Book\book_background.dds
L288  Menus\Book\scroll_background.dds
L311  Menus\Book\scroll_roll.dds
```

- `book_menu.xml` の全要素名（L3-475 実読）: `BookMenu`, `book_background`, `book_page_1_window`, `book_page_1_pane`, `book_page_1_text`, `book_page_2`, `book_page_2_pane`, `book_page_2_text`, `book_take`, `book_prev`, `book_page_1_num`, `book_page_2_num`, `book_next`, `book_exit`, `book_background_scroll`, `book_scroll_roller`, `book_scroll_window`, `book_scroll_bar`（include）, `book_scroll_up`, `book_scroll_down`, `book_scroll_pane`, `book_scroll_text`, `book_scroll_exit`, `book_scroll_take`。`book_mark` は含まれない。`[部分確定]`（XML 実読）
- BSA `Oblivion - Misc.bsa` から直接抽出した `menus\book_menu.xml`（13900 B）の md5 は正典と一致（`df24acaa2a0724482e538e574b7b3833`）、内容にも `book_mark` を含まない。`[部分確定]`（アーカイブ抽出実読）
- `master_menu_file.txt`（メニュー連結ファイル）にも `book_mark` は 0 件。`[部分確定]`（実読）
- `Oblivion.exe` のバイナリ文字列走査: `book_mark` 0 件、`book_mark.dds` 0 件、`menus\book\` 0 件、`book_background` 0 件。`book_menu` は `Data\Menus\book_menu.xml`（オフセット `0x668de8`）の 1 件のみ。`[部分確定]`（バイナリ文字列走査。命令アドレスによる参照解析は未実施）
- Data 直下に loose の `Menus` ディレクトリは無い（Data 配下は `LSData/`, `Music/`, `Shaders/`, `Textures/`, `Video/` と BSA/ESP のみ）。`[部分確定]`（ファイル一覧実読）

### 2. v909 の連鎖（paper の位置）と栞の絶対位置

- 栞の要素が無いため、栞の絶対 x / y は **算出不能**。x が右端基準か左端基準か、copy 元も定義が存在しないため **該当なし**。`[部分確定]`（§1）
- 参考として、v909 の連鎖で確定済みの紙の位置だけ再掲する（v909 §2-3 の命令列 `[確定(命令)]`、`03_paper.md` の実測 `240/65/1680/1135` と一致）:

```text
BookMenu root（book_menu.xml L3-9: x=0 y=0 locus=&true;）
  段0 58f4ef..58f51e → 設計座標 (0,0) 原点合わせ（v909 §3）
book_background（book_menu.xml L31-48）
  width 1152 (L36), height 856 (L37), depth 30 (L35), locus &true; (L48)
  x = (screen.width 1536 - 1152) / 2 = 192 design   (L38-42)
  y = (screen.height 960 - 856) / 2 = 52 design     (L43-47)
  右端 = 192 + 1152 = 1344 design → ×1.25 = 1680 device
```

- `book_background` の子孫で `book_mark` に相当する要素は無い（子は `book_page_1_window`, `book_page_2`, `book_take`, `book_prev`, `book_page_1_num`, `book_page_2_num`, `book_next`, `book_exit` のみ）。`[部分確定]`（XML 実読）

### 3. `book_mark.dds` の抽出と A4R4G4B4 デコード [部分確定]（実行で観測）

抽出（`/tmp/opencode/v915_book_mark/textures_menus_book_book_mark.dds`）:

```text
textures\menus\book\book_mark.dds  size=0x00006787 raw=26503 comp=True out=262272
md5     35d50e0c27b09f3c2c85ce8989e1590a
sha256  23f75b170b445b0ba7ef4fae82e63d95c832051e5a39906ff12f7cebf1e1af5d
（/tmp/opencode/v905_census/dds/menus/book_mark.dds と md5 一致）
```

DDS ヘッダと画素:

```text
magic    DDS
header   124, flags 0x81007, width 128, height 1024, mips 0
pf       flags 0x41, fourCC 0, bits 16
masks    R=0x0f00 G=0x00f0 B=0x000f A=0xf000（A4R4G4B4）
payload  262144 B = 128*1024*2（ファイル全体 262272 B = 128 + payload）
alpha nibble histogram
  {0:108817, 1:637, 2:470, 3:334, 4:323, 5:313, 6:318, 7:318,
   8:458, 9:653, 10:635, 11:601, 12:295, 13:332, 14:289, 15:16279}
alpha>0 bbox  x 0..69, y 0..839 -> 70x840, offset (0,0)
透明余白      left=0 right=58 top=0 bottom=184
alpha>0 画素  22255 / 131072 (16.9792%)、alpha==15 は 16279
```

- bbox は **70x840 @ (0,0)**（既知値と一致）。幅 70 との差は 0。原点は (0,0) なので UV オフセット停止条件は不発。`[部分確定]`（実行で観測）
- 注: 画布は 128x1024 で内容は左上 70x840。右 58 列・下 184 行は alpha==0。`[部分確定]`（実行で観測）
- 同 BSA の `menus80\book\book_mark.dds`（128x1024）と `menus50\book\book_mark.dds`（64x512）は DXT3、対象の `menus\book\book_mark.dds` のみ 16bit A4R4G4B4。`[部分確定]`（DDS ヘッダ実読）

### 4. ページ送りで栞が動くか

- `book_mark` 要素が無いため、栞の y を計算する式は存在せず、`_pagenum` や page 依存の trait 参照も存在しない。`[部分確定]`（§1 の XML 全数実読）
- `book_menu.xml` の `_pagenum` 参照は L24 / L49-72 / L109 / L140 のページ番号・ページ数計算のみで、画像の y には使われていない。`[部分確定]`（XML 実読）
- したがって「ページ送りで栞が動く」も「動かない」も XML 上で定義されていない。BookMenu の描画対象に `book_mark.dds` は含まれない。`[部分確定]`（XML 実読）。エンジン側の名前規約による自動描画の可能性は文字列走査では観測されず、あるとすれば `[推測]`。

---

## 陰性対照

### A. 紙の右端（1344 design = 1680 device）と栞の内外判定

```text
BookMenu root   x=0, y=0（L3-9）→ 設計座標の基準（v909 §3）
book_background x=(1536-1152)/2 = 192 design, width 1152（L36, L38-42）
紙の右端        192 + 1152 = 1344 design → ×1.25 = 1680 device
紙の実測        device 240/65/1680/1135（03_paper.md §3、v909 陰性対照と一致）
```

- 紙の右端 1344 design = 1680 device は一致（PASS）。`[部分確定]`（算術＋既存実測照合）
- 栞の絶対 x の device 換算と「紙の内側か外側か」は **判定不能（要素不在）**。数値を推測で作らない。`[部分確定]`（§1・§2）

### B. bbox 幅と画布の差

```text
bbox 幅           70（x 0..69）、要求 70 との差 0     → 差なし（PASS）
bbox 高           840（y 0..839）、画布高 1024 との差 -184
画布幅            128、bbox 幅 70 との差 58（右側透明）
bbox 原点         (0,0) → 0（UV オフセット不要、停止条件不発）
```

- 幅 70 でない場合の差は該当なし（差 0）。ただし画布 128x1024 との差（右 58 / 下 184）は上記のとおり。`[部分確定]`（実行で観測）

---

## 停止条件判定

```text
条件1（visible が未対応 trait を参照）: 不発 [部分確定]
  book_mark 要素が存在しないため visible 自体が無い。
条件2（bbox 原点が 0 以外）: 不発 [部分確定]
  bbox 原点は (0,0)。幅 70 の差も 0。
追加の前提不一致（実質停止）: 発火 [部分確定]
  依頼は「book_mark 要素」を前提とするが、正典 book_menu.xml（md5 df24acaa2a0724482e538e574b7b3833,
  BSA 抽出物と一致）に当該要素は無い。行番号・親・depth・x・y・width・height・visible・trait は
  すべて存在しない。exe の文字列にも book_mark は無い。
  → 要素を捏造せず、位置計算（§2）とページ依存（§4）は算出不能として停止。
```

## 未確認

- 別バージョン・MOD の `book_menu.xml` に `book_mark` 要素があるかは範囲外で未確認（本リポジトリの正典 BSA には無い）。
- `book_mark.dds` が未使用のまま同梱されている理由（旧 UI の残骸か等）は未確認。`[推測]` は書かない。
- エンジンが XML 以外の経路（コード内で名前規約等）で栞を描画するかは、exe の文字列走査で `book_mark` 0 件の範囲では観測されず、命令レベルの全数解析は未実施。
- 栞の絶対位置・紙の内外判定・ページ送り挙動は、要素不在のため未確認（判定不能）。

## 次

- 依頼元で「book_mark 要素」の出典を確認する。正典 `book_menu.xml` には無いため、もし実装や検証を続けるなら「栞を追加する」という新しい要件判断が必要（原作の再現ではなくなる）。
- 栞を描画する設計にする場合は、要素が存在しないので位置・サイズ（depth / x / y / width / height / visible）を人間が決める。DDS 側の実測値は bbox 70x840 @ (0,0)、画布 128x1024、alpha>0 16.9792%。

## 裁定（親レーン、2026-12-15）

- `book_mark` は要素 0 件・文字列 0 件（`book_menu.xml`、`master_menu_file`、
  `Oblivion.exe`、抽出済み 40,216 ファイル）。**栞は項目ごと落とす**。
  `book_mark.dds` は未使用資産として残るだけで、描画要件にはしない。
