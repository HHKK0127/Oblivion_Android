# 25 — title は port 拡張 / 本文上端 / body の実効倍率

計測日: 2026-12-13。対象: `book_menu.xml`、`ui_book_reader.cpp`、`text_renderer.cpp`、
`app/src/main/assets/fonts/*.fnt`、実機 logcat（`24_kingthings_log.txt` / `pilot_kingthings_raw.txt`）。

## 1. title は原作に無い（port 拡張）

`book_menu.xml` の `book_page_1_window` 配下を全走査した結果、題名を出す要素は無い。

```
98   <text name="book_page_1_text">
106      <string> <copy src="BookMenu" trait="user2"/> </string>   <- 本文
107      <font>   <copy src="BookMenu" trait="user5"/> </font>      <- font 1
192  <text name="book_page_1_num">                                  <- ページ番号
```

- 文字列の供給元は `user2`（本文）と `book_background._pagenum`（ページ番号）だけ。
- port の `UIBookReader::bookTitle` は port 拡張。原作は本の題名を本文領域に描かない。
- 画素比較では title 帯を除外する。削除するかは原作の見た目を確認してから決める
  （ユーザー指示 2026-12-13「まずは除外で進めます」）。

## 2. 本文上端の座標（screen px）

`book_page_1_window` は x=45 / y=45 / width=510 / height=600（virtual）。
本文 text は `book_page_1_pane`(x=0,y=0) の中の `<y>16</y>`。

```
原作の本文上端 = window.y 45 + pane.y 0 + text.y 16 = 61 virtual
               = 61 * 1.25 = 76.25 screen px   (canvasScale = 1.25)
port の本文上端 = window.y 45*1.25 + getBodyTop() の +44 = 56.25 + 44 = 100.25 screen px
差 = 24 screen px（port が下）。44 は title 帯の port 定数で、virtual でも無い。
```

- 画素比較の当面の除外帯: **y < 110 screen px**（title 帯 + port の余分な下げ）。
- title を消す場合、本文上端は `window.y + 16*canvasScale` に直すのが原作一致。

## 3. body の実効倍率は fontScale = canvasScale（= 1.25）

`.fnt` の advance は**設計キャンバス px**。実測（ink 高さ）:

```
font            fontSize  'A' ink w/h   advance
Kingthings      28.0      27 / 27       26
Tahoma          22.0      17 / 18       16
```

kingthings の 'A' が 27 px なのは 28 px em の文字だから。したがって原寸で描くときの
`fontScale = 1.0`（virtual）で、画面では `canvasScale` を掛けた値になる。

```
メニュー設計キャンバス = 1280x960（ui_book_reader.cpp:46-47）
実機 screen           = 1920x1200（wm size、240 dpi）
canvasScale           = min(1920/1280, 1200/960) = min(1.5, 1.25) = 1.25
本文ページ幅           = 510 * 1.25 = 637.5 screen px
原作の比率の再現条件   = fontScale == canvasScale == 1.25（画面 em = 28*1.25 = 35 px）
```

修正前の実測: `fontSizeMultiplier_ = 1.000`（logcat `Font size multiplier: 1.000`）、
`bodyScale = 0.85`、`fontScale = 0.85 * (28/22) * 1.0 = 1.0818`（画面 em 30.3 px）。
637.5 px 幅に対して 13% 小さい → 1 行に入る文字が増え、行数が原作より少ない。

```
例: 0x0001C162  修正前 app 152 行 / fontScale=1.25 の oracle 173 行（+13.8%）
    0x00038B2F  修正前 app 110 行 / oracle 129 行
    0x0006BD47  修正前 app  78 行 / oracle  88 行
```

修正: `bodyScale = canvasScale * (22/28) / fontSizeMultiplier` にして
`fontScale == canvasScale` を保証する。wrap と draw は同じ `bodyScale_` を使う。
line height も virtual 32 なので `LINE_H * menuScale()`（32*1.25 = 40 screen px）にする。

## 4. 空 glyph の幅（book のみ 0）

`0x577120` は空 record で `record+0x24 == 0` を返す（幅 0）。port は Latin atlas に無い
codepoint を CJK advance に落としていた。`setBookStrictGlyphs(true)` を book の
open/close で set/clear し、book の Latin/句読点は 0 幅・非描画にする。CJK（U+2E80 以上）
は従来どおり CJK 面。他画面は不変。

## 5. 未確認

- 原作が page turn の title をどこか別の要素で出しているか（`book_menu.xml` には無い）。
- `getBodyTop` の 44 が何の名残か（title 以前の仮置きの可能性）。
- title を消した場合の本文上端の見た目（実機スクショ未取得）。

## 6. 本文の高さ側（AJ `v883_aj_vertical_cap.md` の反映）

- 縦上限は `[esp+0x2c]` = `0xFD5 wraplimit` → `0xFCA "height"`。`[esp+0x1c]` は**横**
  （`0xFD4 wrapwidth` → `0xFCB "width"`）。依頼時の取り違えを訂正。
- 既定は W/H × **960.0**（`0x57D7C8 fmull 0xa68d70`）、NaN fallback 1280。×1000 ではない。
- book は `wrapwidth=510` / `wraplimit=680` / `wraplines` 無し → `0x7FFFFFFF` /
  `ishtml=1`。→ **縦上限は 680 virtual**（`0x7FFFFFFF` ではない）。
- `user7`(0xFB5) は `0x592390` の入力に無い。**lineheight は縦上限の関数の入力ではない**。
  行送り 32 は別経路（`renderBody` の `LINE_H * menuScale()`）。
- 現状の `paginate` は `linesPerPage=unlimited`（1a）。1a-2 では高さ上限 **680 virtual =
  850 screen px**（×1.25）で割る。window の height 600 ではない。
- 停止条件は `0x592390` の外: `0x57625e cmpl $0,0x5c(%esp)` / `0x576269 cmp %edx,0x2c(%esp)` /
  `0x576271 ja`。
