# 06 — 35 冊の BOOK DATA flags（scroll の混入）

計測日: 2026-12-15。入力 `docs/evidence/271/03_35_books.txt`（35 冊）と `/mnt/d/re/Oblivion.esm` の
BOOK DATA（10B、flags は u8 @0）。`flags & 0x01` = scroll（BOOK DATA bit 0）、`0x02` = Can't be taken。

```text
id          flags   imgs  kind         layout  name
0x000C7B33  0       0     strict       book    Bible of the Deep Ones
0x0008DC4A  1       0     strict       scroll  Crumpled Piece of Paper
0x0006B5C0  1       0     strict       scroll  Letter
0x0006B5D3  1       0     strict       scroll  Handbill
0x00071D50  3       0     strict       scroll  Public Notice
0x0008DCCB  0       1     provisional  book    16 Accords of Madness, v. VI
0x000B162F  1       0     strict       scroll  House Upper Wall Hangings
0x00185934  0       0     strict       book    Ancotar's Journal
0x0008209A  0       0     strict       book    Alyssa's Journal
0x0000C22A  1       0     strict       scroll  Sealed Forged Candidate List
0x00022DB0  1       1     provisional  scroll  Elder Scroll
0x00028D79  1       0     strict       scroll  List of Death
0x00028D7C  1       0     strict       scroll  List of Death
0x00028D7F  1       0     strict       scroll  List of Death
0x00028D80  1       0     strict       scroll  List of Death
0x00028D82  1       0     strict       scroll  List of Death
0x00094085  1       1     provisional  scroll  Mysterious Scroll
0x000AA082  1       0     strict       scroll  Crumpled Piece of Paper
0x000C7631  0       0     strict       book    Handwritten Note
0x000CD31E  1       1     provisional  scroll  Elder Scroll
0x000AA07E  0       0     strict       book    Crumpled Piece of Paper
0x00003AA3  0       2     provisional  book    Tome of Unlife
0x000228F1  0       2     provisional  book    Oghma Infinium
0x0003D06B  0       0     strict       book    Ramblings of Audens Avidius
0x00024596  0       0     strict       book    The Five Tenets
0x000C4A2B  0       0     strict       book    Lost Histories of Tamriel
0x00072296  0       0     strict       book    Journal of Claudius Arcadia
0x00022B05  0       8     provisional  book    Mythic Dawn Commentaries 2
0x0002A577  0       0     strict       book    Brenus Astis' Journal
0x00038B2F  0       0     strict       book    Journal of the Lord Lovidicus
0x0003001B  1       0     strict       scroll  Reverse Invisibility
0x00066D69  1       1     provisional  scroll  Pale Pass Map
0x000982EF  3       1     provisional  scroll  Wanted Poster
0x0006BD47  1       4     provisional  scroll  New 'Doomstones' Series!
0x0001C162  1       0     strict       scroll  Akaviri Diary Translation
```

```text
strict（IMG なし）25 = book 11 + scroll 14
provisional（IMG あり）10 = book 4 + scroll 6
合計 scroll = 20 / 35
flags のヒストグラム: 0x0 = 15 / 0x1 = 18 / 0x3 = 2
```

## 帰結

- これまでの「strict 25 冊 failures=0 / pages=25/25」は、**scroll 14 冊を book レイアウト
  （wrap 510・paginate 680）で折った結果**。Lane B の XML 実測では scroll の wrapwidth は
  `BookMenu.user4 - 20 = 490`、wraplimit は未記載（0）、height は 0x7fffffff で、
  scroll はページ分割されない（pages=1）。
- したがって strict 25 のうち scroll 14 冊は **strict から外す**。book の strict は 11 冊。
  scroll の折返し・ページは #261.008 の実装後に 490 で測り直す。
- 既存ログ（510 折り）とオラクルの 490 折りは一致しないのが正しい期待値で、
  その差分が #261.008 の作業量になる。

## 490 での測り直し（oracle_wrap、mult 1.15、device px の maxw 510*1.25 / 490*1.25）

```text
id          lines@510  lines@490
0x0008DC4A     6          7   DIFF
0x0006B5C0    10         10
0x0006B5D3     7          7
0x00071D50    11         12   DIFF
0x000B162F    12         13   DIFF
0x0000C22A    14         15   DIFF
0x00028D79    19         20   DIFF
0x00028D7C    22         23   DIFF
0x00028D7F    15         16   DIFF
0x00028D80    15         15
0x00028D82    15         15
0x000AA082    13         14   DIFF
0x0003001B     2          2
0x0001C162   205        213   DIFF
books=14  diff_books=9  lines510=366  lines490=382
```

- strict 25 のうち scroll 14 冊のうち **9 冊が 510 と 490 で行数が変わる**（+16 行）。
  これまでの strict 一致は book 11 冊についての一致であり、scroll 14 冊は 510 で
  折っていた（原作は 490）。#261.008 の実装後に 490 で再測定する。
