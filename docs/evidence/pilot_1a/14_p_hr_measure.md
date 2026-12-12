# `<p>` は 2 行、HR は 0 行、閉じタグは改行しない — 実装と 8 冊の実測

日付: 2026-12-12 / 端末 `emulator-5554`（1920x1200, 240dpi, `canvasScale=1.25`）
コード: `stripMarkup` を完全一致のタグ名比較に変更（`app/src/main/cpp/ui/ui_book_reader.cpp`）。

## モデル（命令の根拠）

```
タグ        行数      根拠
------------------------------------------------------------
BR          +1        0x5787CF  add [esp+18h],1
P           +2        0x5787EB  add [esp+18h],2
DIV         +1        0x57841E  add [esp+18h],1
HR          +0 (本)   0x5787F5  params+0x20 != 0x7fffffff →
                                罫線フラグ [esp+34h]=1 / 保留改行 [esp+18h]=0
閉じタグ    +0        0x57882B が比較するのは "/FONT"（0xA68A94）。
                                '/' は保持されるので "/P" は "P" に一致しない
```

- HR の +2 側（`params+0x20 == 0x7fffffff`）は本では取らない。book のテキスト widget は
  `book_menu.xml:104-105` の `<wrapwidth>`（user4=510）と `<wraplimit>680</wraplimit>` で
  どちらも有限だから。
- タグ名の全出現（887 冊）は 8 種のみ: `BR` 14,745 / `DIV` 770 / `FONT` 528 / `P` 312 /
  `IMG` 299 / `HR` 87 / 閉じタグ 123（`/DIV` 50, `/FONT` 44, `/P` 22 ほか）/ `<FONT` 3。
  自己終了タグは 0 件なので、完全一致で誤爆しない。

## 実測（8 冊、`paginate:` ログ）

```
書物                              bodyChars   lines   旧 lines
---------------------------------------------------------------
0x0008DC4A Crumpled Piece of Paper     120       4        4
0x0006B5C0 Letter                      173       6        6
0x0006B5D3 Handbill                    149       3        3
0x00071D50 Public Notice               247       5        5
0x0008DCCB 16 Accords of Madness v.VI 2958      75       75
0x000B162F House Upper Wall Hangings   256       6        6
0x00185934 Ancotar's Journal          2185      57       46
0x0008209A Alyssa's Journal           2743      78       78
```

- Ancotar は `<p>` 11 個 → **46 → 57 行**（+11）。`<p>` の +2 が行数に出た。
- 他の 6 冊は `<p>` 0 個なので不変。Alyssa は `<hr>` を含む 23 冊側の代表で 78 行のまま
  （HR が 0 行で効いている）。
- オラクル（同じモデル）との突合: 8 冊すべて chars・lines・境界一致、
  `RESULT failures= 0`。生ログは `14_p_hr_log.txt`。

## 画面（before / after）

- `14_ancotar_before.png`: 旧 APK（`<p>`→1）。`assured.` の直後に `23rd Rains Hand` が続く。
- `14_ancotar_after.png`: 新 APK（`<p>`→2）。`assured.` の後に空行が入る。
  同じ本・同じ画面・同じ倍率（book window x=56.2 y=56.2 w=637.5 h=750）。
- `15_16accords_br.png`: `Sixteen Accords of Madness` の次行が ` Volume VI`。
  `BR` +1 が画面でも改行になっている。
  先頭の `H`（`Hircine's Tale`）は `<IMG src="Book/fancy_font/h_62x62.dds">` の装飾グリフで、
  text-only port では画像を描かないため欠ける（既知・1a-2 の画像対応）。

## 注意（原作との差）

- ページ送りは未実装（`linesPerPage=unlimited`）。57/75 行が 1 ページに全部出て、
  パネル（600×scale）からはみ出す。1a-2 で pagecount=1/4 の分割を入れる。
- 文字幅: exe は record の `+0x24 + 0x2c + 0x30` を丸める。141 中 140 record が
  `(+0x2c, +0x30) = (0, -1)` なので原作の前進は **幅 − 1**。port は `+0x24` のみで 1px 広い。
  今回の一致は port とオラクルの一致であり、原作の幅との一致ではない（別チケット）。
  **[追記 2026-12-12]** 261.2.3 で `advance = w + a + b` を実装した。詳細と再測は
  `16_advance_minus_one.md`。8 冊は 4/6/3/5/71/5/55/73 行になり、旧モデルでは長い 4 冊が
  不一致になる（陰性対照 4 件）。残る計量は空白幅（261.2.4）と先頭空白（261.2.5）。

## 未確認

- `HR` の罫線そのものの描画（port は捨てる。行数は一致）。
- `<IMG>` の描画と `SRC` の消費範囲。
- 先頭タグの改行が最初のページで空行になるか（原作はページ分割で落とす可能性）。

## 陰性対照（p→1 に戻すと判別できるか）

オラクルの strip だけ `<p>`→1 に戻し、同じログと突合:

```
0x0006B5C0 lines 6/6 ok
0x0006B5D3 lines 3/3 ok
0x00071D50 lines 5/5 ok
0x0008209A lines 78/78 ok
0x0008DC4A lines 4/4 ok
0x0008DCCB lines 75/75 ok
0x000B162F lines 6/6 ok
0x00185934 lines 46/57 MISMATCH
negative-control mismatches: 1
```

- `<p>` を持つ Ancotar だけが落ち、`<p>` 0 個の 7 冊は通る。
  → Ancotar の +11 行は `<p>`→2 の寄与で、測定全体のノイズではない。
