# 07 — scroll 準備: `<hr>` の挙動とハーネス分割

計測日: 2026-12-15。Oblivion.exe 1.2.0.416 の命令と 35 冊の実測から。

## 1. scroll の `<hr>`（0x578807..0x578826）

```text
5787f5  "<hr>" 判定（strcmp 0x98262d と 0xa68a9c）
578807  mov edx,[ebp+0xc]
57880a  cmp dword [edx+0x20],0x7fffffff      ; wraplimit が INT_MAX か
578811  jne 0x57881d                          ; book（有限）: 強制改ページ
578813  add dword [esp+0x18],0x2              ; scroll: 改行本数へ +2（<p> の 0x5787eb と同じ）
578818  jmp 0x577df8
57881d  mov byte [esp+0x34],0x1               ; book: 強制改ページフラグ
578822  mov dword [esp+0x18],ebx (0)          ; book: 溜まった改行を破棄
```

- **scroll（wraplimit = 0x7fffffff）では `<hr>` は `<p>` と同じく改行 2 本**（＝行送り 1 +
  空行 1）。強制改ページフラグは立たず、ページ分割は起きない。
- book（有限 wraplimit）では従来どおり: 強制改ページ（改行は破棄）。

## 2. ハーネスの分割（compare_wraplines.py）

- `oracle_wrap.read_book_flags()`: BOOK DATA の byte 0 を読む（flags & 0x01 = scroll）。
- `oracle_wrap.parse_log()`: `paginate:` 行から `canvasScale=` と `pages=` も取る（旧ログには無いので任意）。
- `compare_wraplines.py`:
  - scroll 冊の oracle 幅は `490 * canvasScale`（book は従来どおり `510 * canvasScale`）。
  - `--scroll-pending`: scroll 冊のずれ（行数・行範囲・幅・bodyChars・pages!=1）を `scroll_report` に
    分離し、`failures` に数えない。フラグなしなら従来どおり失敗。
  - 集計に `scroll=<n> scroll_pending=on|off scroll_mismatch=<n>` を追加。
- book 11 冊は従来どおり strict。scroll 14 冊は #261.008 が入るまで赤（scroll_pending）が正常。

## 3. 動作確認（既存の 3 冊ログ `04_device_log_1a.txt`、3 冊とも scroll）

```text
--scroll-pending あり:
  0x0006B5C0 scroll: oracle490=10 dev=8 rows_bad=8 width_bad=5 ...
  0x0006B5D3 scroll: oracle490=7  dev=3 rows_bad=3 width_bad=3 ...
  0x0008DC4A scroll: oracle490=7  dev=6 rows_bad=6 width_bad=4 ...
  books=3 failures=0 ... scroll=3 scroll_pending=on scroll_mismatch=3
--scroll-pending なし:
  books=3 failures=11 ... scroll=0 scroll_pending=off
```

- 旧ログの bodyChars 差（0x8DC4A 119 vs 124）はログ取得時期の違い（スクリプト変更前）で、
  scroll 判定とは別。現行ビルドのログでは別途確認する。

## 4. oracle の `<hr>` 分岐（scroll は改行 2 本）

`oracle_wrap.strip_markup(raw, scroll=False)` を flags & 0x01 で分岐するようにした。

```text
book   (scroll=False): 既存どおり sentinel（末尾の改行を捨てて改行 1 本 = 改ページ）
scroll (scroll=True) : 改行 2 本を別要素で積む（<p> と同じ、0x578813 の +2）
compare_wraplines.py : is_scroll を strip_markup より前に判定し、scroll=is_scroll を渡す
```

- 合成入力 `<hr>` の自己検証（`Line A<hr>Line B<P>Line C<HR>Line D`）:
  - book: `Line A\nLine B\n\nLine C\nLine D`（5 行。`<hr>` は改行 1、`<p>` は空行 1）
  - scroll: `Line A\n\nLine B\n\nLine C\n\nLine D`（7 行。`<hr>` も `<p>` も空行 1）
- **訂正（2026-12-15）**: 初版は「ESM 全 BOOK に `<hr` は 0 冊」と書いたが、走査スクリプトが
  DESC を `BOOK` タグで探すバグ（正しくは `DESC`）で 887 冊すべて未取得だった。さらに
  大小無視で再走査すると:
  - 23 冊 / 87 個（`<hr>` 51 + `<HR>` 36）。既存 `10_book_tag_parser.md` の 87 と一致。
  - 内訳: `flags & 1 = 0`（book）22 冊 / 86 個、`flags & 1 = 1`（scroll）
    1 冊 `0x00088936` に `<HR>` 1 個。**訂正（2026-12-15）**: 35 冊テスト集合
    （`03_35_books.txt`）にも 4 冊 / 4 個ある（`0x000C7B33`、`0x0008209A`、
    `0x00003AA3`、`0x000228F1`、いずれも flags=0x00 の book。Lane I v917）。
    `0x000C7B33` は `flags=0x00`（book）で `<hr>` 1 個（次節）。
  - したがって scroll `<hr>` 分岐は vanilla では 1 冊で踏む（合成入力だけではない）。
    合成入力 7 行は分岐の自己検証、実データは `0x00088936` で book 19 行 / scroll 20 行。

## 5. `0x000C7B33` の 58 行 / pages=2（book）

```text
flags = 0x00 (book), tags: <p> 4 / <br> 9 / <hr> 1 / <font> 3 / </font> 1
lines = 58 display rows = 15 logical lines (empty 8) + 43 wrap continuations
  (oracle wrap at 510*1.25, mult 1.15; bodyChars 1068 一致)
<hr> は 0x57881d で強制改ページ + 保留改行クリア（直前の <p> の改行 2 本も破棄）
pages=2:
  page1 = 16 display rows / 9 logical lines（空行 0,1,2,10,13,16 を含む）末尾 "3E 345"
  page2 = 42 display rows / 6 logical lines（先頭は空行 25）
15 logical * 35 = 525 <= 680 なので高さでは改ページしない。pages=2 は <hr> の
強制改ページ 1 回だけ。58 は表示行（wrapline）の数で、19 行/頁の判定に使う
論理行は 15。したがって「58 行で 2 ページは 19 行/頁と合わない」は、58 が表示行で
あることで説明がつく（論理行 15 + <hr> の強制改ページ = 2 ページ）。

wrapline 先頭 5 行（29_pages_log.txt）:
  0  0   0    0.00
  1  1   1    0.00
  2  2   2    0.00
  3  3  27  583.62   ("Given to me by the Chief")
  4 28  48  475.81   ("of the Deep Ones. He")
```

## 6. scroll 14 冊の現行ログ（#261.008 実装前、apk_win9）

`compare_wraplines.py /tmp/opencode/scroll14_log.txt --scroll-pending`:

```text
books=14 failures=0 provisional=0 bodyChars_mismatch=0 linecount_mismatch=0
row_mismatch=0 width_mismatch=0 scroll=14 scroll_pending=on scroll_mismatch=12
```

- 14 冊すべて pages=1。scroll_mismatch=12 は 490 折りとの行数・行範囲のずれ
  （12 冊で oracle490 が dev より 1〜8 行多い）。ずれなしは `0x0006B5D3` と `0x0003001B`。
- `--scroll-pending` なしでは 12 冊のずれが failures に入る（実装後に外して 0 を確認する）。
