# 46 — footer 4 要素（take/exit）の実測

計測日: 2026-12-14。commit `7d4245b1`。build `build_takeexit2.log` = BUILD SUCCESSFUL 10m 57s。
撮影: `shots_takeexit.sh`（エミュレータ 1920x1200、`canvasScale=1.2500`）。

## 1. 期待する矩形（book_menu.xml + button_short.xml、device px）

```text
button_short width = child_text.y(0) + child_text.width、height 44（design）
footer y765 → device 65 + 765*1.25 = 1021.25、高さ 55
take  x0 = 240 + 50*1.25   = 302.5（右へ伸びる）
prev  x1 = 240 + 553*1.25  = 931.25（左へ伸びる）
next  x0 = 240 + 600*1.25  = 990.0（右へ伸びる）
exit  x1 = 240 + 1110*1.25 = 1627.5（左へ伸びる）
```

## 2. 画素実測（quad 色 = (107,79,62) の連続ラン、y 1020..1080）

`46_take_exit_0x1C162.png`（1 ページ、本文 205 行）:

```text
take  x[322,392] 断片（本文インクが quad を上書き。左端 302.5 から）
exit  x[1544,1626] w=83 → 右端 1626（期待 1627.5）
num   右「2」
prev/next なし（pages=1）
```

`47_take_exit_0x8B60A.png`（flags=0x02、**take の陰性対照**）:

```text
quad は exit のみ: x[1544,1626] w=83
take の quad / ラベルは 0 件
num   左「1」、右「2」（pages=2）
本文  空（bodyChars=6 / lines=3。DESC が実質マークアップのみ）
```

`48_take_exit_0x8209A_sp2.png`（spread 2、pages=3）:

```text
take x[319,394] 断片（本文インクが上書き）
prev x[855,930] w=76 → 右端 930（期待 931.25）
exit x[1544,1626] w=83
num  右「4」（左「3」は本文インクの下）
next 0 件
```

## 3. ログ（原文）

```text
paginate: ... font=Kingthings Regular fontSize=28.0 screen=1920x1200 canvasScale=1.2500 ... lines=205 pages=1
Book opened: 0x0001C162 'Akaviri Diary Translation' (4576 chars)
paginate: ... lines=3 pages=2
Book opened: 0x0008B60A 'Mysterium Xarxes' (142 chars)
paginate: ... lines=133 pages=3
Book opened: 0x0008209A 'Alyssa's Journal' (2949 chars)
```

## 4. 判定

- take の可視性 = `!(flags & 0x02)`: PASS（0x8B60A で quad 0 件、0x1C162/0x8209A で表示）
- exit の右端 1627.5: PASS（実測 1626、幅 83 = "Exit" の実測ラベル幅）
- prev の右端 931.25: PASS（実測 930、幅 76 = "Prev"）
- next の非表示（spread 2、pages 3）: PASS（quad 0 件）
- ラベルは "Take"/"Prev"/"Exit"（`< Prev`/`Next >` の矢印なし）
- port close（panel 右上）は写っていない: PASS

## 5. 未確認

- take の所持品移動（スタブ。既知の穴: 取った本が消えない・二重に取れる）
- 0x8B60A は本文が空なので、take 非表示以外の情報は無い（pages=2 はログのみ）
- #271（IMG の幅予約）land 後の再撮（`pages=` の基準が動く可能性）
