# 08 — scroll レイアウト移植の前段実測（`<hr>` 再走査、0xC7B33、14 冊ログ、slider）

計測日: 2026-12-15。emulator-5554、1920x1200 / 240dpi、canvasScale 1.25。

## 1. `<hr>` を含む BOOK の再走査（大小無視・DESC 修正）

初回の「`<hr` を含む BOOK は 0 冊」は走査スクリプトのバグ（DESC を subrecord
タグ `BOOK` で探していた。正しくは `DESC`）で、887 冊すべて未取得だった。
大小無視（regex `<\\s*hr\\b`、`re.I`）で DESC を再走査した結果:

```text
BOOK 総数 887、DESC あり 887
<hr> を含む BOOK = 23 冊 / 87 個
  綴り内訳: <hr> 51 / <HR> 36
  flags & 1 = 0 (book):   22 冊 / 86 個
  flags & 1 = 1 (scroll):  1 冊 0x00088936 に <HR> 1 個
```

- 87 の出所はメニュー XML ではなく BOOK DESC のタグ出現（`10_book_tag_parser.md` の
  `HR 87` / `v880_ag_book_select_set.md` の `<hr` 51 + `<HR` 36 = 87 と一致）。
- **訂正（Lane I v917）**: 35 冊テスト集合（`03_35_books.txt`）にも `<hr>` が
  4 冊 / 4 個ある（`0x000C7B33`、`0x0008209A`、`0x00003AA3`、`0x000228F1`、いずれも
  flags=0x00 の book）。scroll 分岐は vanilla では `0x00088936` 1 冊で踏む
  （合成入力だけではない）。oracle 490 で book 扱い 19 行 / scroll 扱い 20 行。
- `0x000C7B33` は flags 0x00（book）で `<hr>` 1 個。

## 2. `0x000C7B33` の 58 行 / pages=2

```text
flags = 0x00 (book)
タグ: <p> 4 / <br> 9 / <hr> 1 / <font> 3 / </font> 1
bodyChars = 1068（DESC 1068）
lines = 58 表示行 = 15 論理行（うち空行 8: idx 0,1,2,10,13,16,25,51）+ 43 折返し継続
  → 19 行/頁の判定に使うのは論理行で、15 行 × 35 = 525 <= 680（高さでは改ページ無し）
<hr> は 0x57881d で強制改ページ + 保留改行クリア（直前の <p> の改行 2 本を破棄）
pages=2 の内訳（oracle wrap 510*1.25、app セマンティクス）:
  page1 = 16 表示行 / 9 論理行、末尾 "3E 345"
  page2 = 42 表示行 / 6 論理行、先頭は空行
  → 2 ページは <hr> の強制改ページ 1 回のみ。58 は表示行なので 19 行/頁とは数えない。
```

wrapline 先頭 5 行（`29_pages_log.txt`）:

```text
idx start end width   text
  0    0   0    0.00
  1    1   1    0.00
  2    2   2    0.00
  3    3  27  583.62   Given to me by the Chief
  4   28  48  475.81   of the Deep Ones. He
```

## 3. scroll 14 冊の現行ログ（#261.008 実装前）

`compare_wraplines.py /tmp/opencode/scroll14_log.txt --scroll-pending`:

```text
books=14 failures=0 provisional=0 bodyChars_mismatch=0 linecount_mismatch=0
row_mismatch=0 width_mismatch=0 scroll=14 scroll_pending=on scroll_mismatch=12
```

- 14 冊すべて pages=1。scroll_mismatch=12（12 冊で oracle490 が dev より 1〜8 行多い）。
  ずれ 0 は `0x0006B5D3` と `0x0003001B`。
- `--scroll-pending` なしでは 12 冊が failures に入る（実装後に外して 0 を確認）。

## 4. Lane C / Lane D の結果（実装前提）

- **Lane C（v911）**: `book_scroll_roller.height = 148`（`book_menu.xml:313` のリテラル）。
  209 は XML・exe・テクスチャのどこにも無い。paper y の式は
  `((screen.h - 740 - roller.h)/2) - 25` なので 960 設計高で
  `((960-740-148)/2)-25 = 11`（y=11 の結果は 209 前提の式とは別式で一致）。
  501 は `bar.height - marker.height = 543 - 42`、`user8 = 501/range`、
  drag は `Δvalue = Δpx * range / 501`。jump は `bar.user4 = 588`、
  wheel は `marker.user9 = -trunc(input/120)` × `bar.user3 = 35`。
- **Lane D（v912）**: グリフ描画 `0x573f10` のクワッド幅はインク幅 `f[9]`。
  port の `gw = g.width` は一致しており、`advance = f[9]+f[11]+f[12]` も一致。
  比 advance/width は 0.833..0.974（>1.2 0 件、<0.8 0 件）で横伸びは 0 件。
  `text_renderer.h` のコメント古いだけ（別途コメント訂正）。

## 5. #261.008 実装と実機検証（1 回目ビルド、footer の num 修正前）

```text
変更:
  scroll 判定 = bookFlags & 0x01 で paginate/renderBody/renderPageFooter/input を分岐
  wrap 490 (BookMenu.user4 - 20)、wraplimit なし、pages=1
  paper 990x740、y = ((screen.h - 740 - 148)/2) - 25 = 11 (design)
  text: x = paper + 115 + 10、y = paper + 156 - bar.user7
  bar: min 0、max = max(0, contentH - 623 + 30)、step 35、jump 588
  scroll <hr> は stripMarkup で改行 2 本（book は従来の \x01 sentinel）
  take x50 / exit x845、y 811、num/prev/next なし（num は 1 回目ビルドで残存→修正済み）
  drag = Δpx(device)/canvasScale * range / 501、wheel = steps * 35
```

```text
実機ログ 15 冊（14 冊 + 0x00088936）、README harness を --scroll-pending なしで実行:
  books=15 failures=0 provisional=0 bodyChars_mismatch=0 linecount_mismatch=0
  row_mismatch=0 width_mismatch=0 scroll=0 scroll_pending=off scroll_mismatch=0
  （--scroll-pending あり: scroll=15 scroll_mismatch=0）

book        rows contentH  max   take
0x0008DC4A     7    245.0    0.0    1
0x0006B5C0    10    350.0    0.0    1
0x0006B5D3     7    245.0    0.0    1
0x00071D50    12    420.0    0.0    0  (flags 0x03: take 非表示)
0x000B162F    13    455.0    0.0    1
0x0000C22A    15    525.0    0.0    1
0x00028D79    20    700.0  107.0    1
0x00028D7C    23    805.0  212.0    1
0x00028D7F    16    560.0    0.0    1
0x00028D80    15    525.0    0.0    1
0x00028D82    15    525.0    0.0    1
0x000AA082    14    490.0    0.0    1
0x0003001B     2     70.0    0.0    1
0x0001C162   213   7455.0 6862.0    1
0x00088936    20    700.0  107.0    1  (<HR> 1 個: oracle book 19 / scroll 20 に一致)
```

- 0x1C162 の `max=6862.0`（= 213×35 − 623 + 30）。`2147483008` ではなく実測コンテンツ高から算出。
- 0x71D50 のログ: `book window: x=341.2 y=13.8 w=1237.5 h=925.0 scale=1.2500 scroll=1`
  （design 990×740、x=(1536-990)/2=273、y=11）。`take=0`、exit のみ（スクショ確認）。
- drag 経路: 0x1C162 で main の `onTouchMove` が `Δpx(device)/canvasScale` を設計pxにして
  `startValue + Δdesign * max / 501` を計算。jump は track クリックで ±588 を確認
  （`scroll: jump-down user7=3464.287 max=6862` 等）。1 回目ビルドでは drag の生 Δ をログして
  いなかったため、2 回目ビルドで `dyDevice` / `dyDesign` を追加して検算する。
- wheel: Android の `onGenericMotion` → JNI `nativeOnScrollWheel` → `Renderer::onScrollWheel`
  → `UIBookReader::onScrollWheel`（±1 step × 35）を配線。ただし emulator には REL_WHEEL を
  注入する入力デバイスが無く（getevent にマウス無し、`emu event codes EV_REL` は REL_X/REL_Y のみ）、
  実機イベントでの 35 刻み確認は未実施。
- 1 回目ビルドのスクショで scroll footer に book の num "1"/"2" が残っているのを発見。
  `renderPageFooter` の num を `!isScroll_` で囲む修正を入れ、2 回目ビルドで再確認する。


## 6. 最終ビルド（2 回目）の検証

```text
変更: renderPageFooter の num を !isScroll_ で囲む（scroll は Take/Exit のみ）。
      onTouchMove に dyDevice / dyDesign のログを追加（検算用）。
ビルド: BUILD SUCCESSFUL in 43m 30s（BUILD_EXIT=0）
host:   === HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped) ===
```

### 6-a. scroll 15 冊ハーネス（最終ビルド、`--scroll-pending` なし）

```text
books=15 failures=0 provisional=0 bodyChars_mismatch=0 linecount_mismatch=0
row_mismatch=0 width_mismatch=0 scroll=0 scroll_pending=off scroll_mismatch=0
```

### 6-b. 0x71D50（scroll, flags 0x03）

```text
ログ: book window: x=341.2 y=13.8 w=1237.5 h=925.0 scale=1.2500 scroll=1
      scroll: wrap=490 rows=12 contentH=420.0 windowH=623 max=0.0 step=35 jump=588 take=0
スクショ: docs/evidence/271/09_scroll_71d50.png
  - 紙 990x740 design = 1237.5x925 device、x=341.2 y=13.8（x=273 design, y=11 design）
  - Take 非表示（take=0）、Exit のみ（x845 y811 design → device x~1400 y~1027）
  - num "1"/"2" は消えた（1 回目ビルドの不具合解消）
```

### 6-c. 0x1C162 の max / last line

```text
XML: bar.user2 = book_scroll_text.height - parent().height + 30
     parent() = book_scroll_window（bar は window の子）
     window.height（book_menu.xml:328-331）= book_scroll_roller.y - 116 = 739 - 116 = 623
     max = 213*35 - 623 + 30 = 7455 - 623 + 30 = 6862
     実機ログ: rows=213 contentH=7455.0 windowH=623 max=6862.0
ドラッグで max 到達: dyDevice=715.84 dyDesign=572.67 user7=6862.000 max=6862.000（クランプ）
最終行 "her." のインク bbox: x=500..675 y=900..955 device（docs/evidence/271/10_scroll_1c162_max.png）
  - paper 下端 938.75 device、window clip 下端 987.50 device
  - 最終行は window clip 内で見えている（paper 下端より ~16px 下まで出る）
  - 30 design は window 下端への余裕（contentH - max = 593 design = text 原点 +593）
ドラッグで 0 到達: dyDevice=-787.88 dyDesign=-630.31 user7=0.000 max=6862.000（クランプ）
```

### 6-d. ドラッグ換算の検算

`onTouchMove`: `dyDevice = y - startY`、`dyDesign = dyDevice / canvasScale (1.25)`、
`user7 = startValue + dyDesign * max / 501`。

```text
dyDevice=75.00 → dyDesign=60.00 → user7=821.796
  60.00 * 6862 / 501 = 821.7964  （一致）
dyDevice=118.00 → dyDesign=94.40 → user7=1292.960
  94.40 * 6862 / 501 = 1292.959…（一致）
```

### 6-e. book pages= 不変（最終ビルド）

```text
0x000C7B33 lines=58  pages=2  （<hr> 強制改ページ、維持）
0x0008209A lines=133 pages=3
0x0008DCCB lines=149 pages=2
0x00038B2F lines=152 pages=1
```

### 6-f. paper の bbox（Lane O 追記 / v913）

```text
scroll_background.dds 1024x1024 DXT5、alpha>0 bbox 992x780 @ (0,0)
  表示矩形 990x740 との差 幅+2・高さ+40（透明余白 右32・下244）
  現行実装は menu image の 1:1 top-left crop（UV 0..990/1024, 0..740/1024）。
  bbox 端 UV にするかは UV 規則の裁定待ち（未変更）。
```

## 7. menu 画像の UV 規則と book 紙の UV 修正（2026-12-15 追記）

- TileImage の UV は `tmp/re/v921_scrollbar_9slice.md`（v755 の既読）と objdump の
  `0x58f1ac` / `0x58f1be` / `0x58f1c6` のとおり、`u0=cropx/filewidth, du=width/filewidth`、
  `v0=cropy/fileheight, dv=height/fileheight`（filewidth/fileheight は texW/texH × zoom/100）。
  `[確定(命令)]`
- crop なし・zoom=100 では **UV = タグ寸法 / テクスチャ実寸**（bbox ではない）。
  - book_background: `0..1152/2048, 0..856/1024`（旧 bbox UV `1/2048..1151/2048, 0..854/1024` を修正）
  - scroll_background: `0..990/1024, 0..740/1024`（実装済み・タグ寸法）
- bbox（scroll_background 992x780@(0,0)、book_background 1150x854@(1,0)）は内容実範囲の
  記録であり UV には使わない。scroll_roll の bbox @(20,0) もタグ寸法 UV なら透明 20px 込みで配置される。
- 35 冊集合の `<hr>` は Lane I v917 により 4 冊 / 4 個と訂正
  （0xC7B33、0x8209A、0x3AA3、0x228F1。すべて flags=0x00 の book）。

## 8. 0x6987F プローブ（連続 `<hr><hr>`）と 0x58dd8f の範囲

- `0x6987F`（flags=0x00 book、`<hr>` 6 個、隣接 `<hr><hr>` 1 箇所）を端末で
  `readbook 0x0006987F` して確認:
  - dev: bodyChars=5815 lines=283 pages=6（book window x=240 y=65 w=1440 h=1070）
  - oracle: strip_markup(book) の行数 283（linecount 一致）。pages は Lane I v917 の
    5 改ページ / 6 ページと一致。
  - bodyChars の 5806 vs 5815 は IMG トークン長の既知差（oracle 6 B / app 14 B）で、
    行数・ページ数ではない。
- `0x58dd8f` は `0x58dbd0`（メニュー XML トークナイザ）内の**タグ名バッファの空白畳み込み**で、
  `0x58ddc8` がクリアするのはバッファ書き込み位置 `esi`。book 本文の区切りカウンタ
  `[esp+0x18]` / ページフラグ `[esp+0x34]` ではない。
- book `<br><br>` / `<p><p>` / 混在は `0x577c10` の加算カウンタで、連続分がそのまま
  次の可視文字に適用される。`<hr><hr>` は one-shot フラグ（`0x57881d` → `0x577f29`）で
  1 改ページに畳まれる。したがって oracle/app への追加の畳み込みは不要で、0x6987F の
  6→5 は現行実装で再現する。詳細: `tmp/re/v922_hr_consecutive_collapse.md`。


## 9. 空 DESC の開本と 650 画像の acc 実測（2026-12-15）

- `Renderer::openBook` の `body.empty()` 拒否を外し、空 DESC は警告を出して
  `UIBookReader::openBook(title, "", flags)` に渡すようにした。
- 実機 `readbook 0x00001101`（`Fingers of the Mountain`、887 冊中 1 冊の空 DESC）:
  - `openBook: 0x00001101 has empty DESC; opening a blank book`
  - `book window: x=240.0 y=65.0 w=1440.0 h=1070.0 scale=1.2500`
  - `paginate: bodyChars=0 ... lines=1 pages=1` → 1 スプレッド・num 1/2・prev/next 無し
    （book_take/book_exit は book の可視条件どおり）
- `paginate` に画像行の `accBefore` / `pageBreakBefore` ログを追加。実測:
```text
0x00003AA3 (book, 650x2): image accBefore=0.0 pB=0; image accBefore=35.0 pB=1; lines=3 pages=2
0x000228F1 (book, 650x2): image accBefore=0.0 pB=0; image accBefore=35.0 pB=0; lines=4 pages=2
0x00022DB0 (scroll, 1024): lines=6 pages=1
```
  - 650 の 2 冊は pages=2（旧記録 1 ではない）。改ページは `<hr>` 由来で、
    画像高さは acc に加算されない（v904 追記5）。白紙ページ 0 件の裁定は維持。
