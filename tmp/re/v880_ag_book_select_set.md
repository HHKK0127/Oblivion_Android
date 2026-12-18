id: v880
title: v880 AG — BOOK(DESC) 試験集合の選定（read-only）
claim: 参考: bit1（& 0x2）が立つのは 9 件だけ。既定の判定は bit0 のみで足りる。
status: hypothesis
kind: 推測
targets: 0x00040000, 0x4B27DE
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "（`GRUP`+size4+label4+groupType4+stamp2+unknown2）。BOOK 群は file off `4925406`（`0x4B27DE`）に 1 個。"}
  - {target: -, status: hypothesis, text: "- `BOOK` レコードに圧縮フラグ（0x00040000）付きは **0 件**（全件非圧縮）。"}
  - {target: -, status: hypothesis, text: "- bit0=0 で DESC が空なのは 1 件: `00001101` `MG05FingersBook`（`DESC` = `b'\\x00'`、長さ 1 B）。"}
  - {target: -, status: hypothesis, text: "- 参考: bit1（`& 0x2`）が立つのは 9 件だけ。既定の判定は bit0 のみで足りる。"}
  - {target: -, status: hypothesis, text: "- 試験集合は**大文字のみ**（`00003AA3`）、**混在**（`000228F1` ほか）、**小文字のみ**（`00072296` は無し）を含む。"}
  - {target: -, status: hypothesis, text: "- 不正タグの実例: `00022B05` に `<FONT color=\"753B21\"` の直後が `\\r\\n` で `>` が無いまま"}
  - {target: -, status: hypothesis, text: "1 000AA07E CrumpledPaperReadableBlank01 31 短 なし"}
  - {target: -, status: hypothesis, text: "2 00003AA3 MS02TomeofUnlife 121 短 <IMG>×2, <HR>（大文字のみ）"}
  - {target: -, status: hypothesis, text: "3 000228F1 DAOghmaInfinium 144 短 <IMG>×2, <HR>, <br>（混在）"}
  - {target: -, status: hypothesis, text: "4 0003D06B MS26AudensNote 448 中 なし"}
  - {target: -, status: hypothesis, text: "5 00024596 Book4RareCharterDarkBrotherhood 692 中 <font>×1, <DIV>×2, <br>×16（混在）"}
  - {target: -, status: hypothesis, text: "6 000C4A2B TG11LostHistoriesOfTamriel 936 中 <font>×1, <br>×3"}
  - {target: -, status: hypothesis, text: "7 00072296 DarkJournalClaudius 959 中 なし"}
  - {target: -, status: hypothesis, text: "8 00022B05 MQ05CommentariesV2 2841 長 <p>×13, <font>×5, <DIV>/<div>×7, <IMG>×8"}
  - {target: -, status: hypothesis, text: "9 0002A577 FGD01BrenusAstisJournal 2087 長 なし"}
  - {target: -, status: hypothesis, text: "10 00038B2F MS52LordJournal 3572 長 なし"}
  - {target: -, status: hypothesis, text: "11 0003001B MS47ReverseInvisibilityScroll 30 短 なし"}
  - {target: -, status: hypothesis, text: "12 00066D69 MS12PalePassMap 69 短 <BR>, <P>, <IMG>（大文字）＋ <br>"}
  - {target: -, status: hypothesis, text: "13 000982EF TG01GrayFoxWantedPoster 643 中 <BR>×多数, <P>, <div>×3, <IMG>×1, <font>×2"}
  - {target: -, status: hypothesis, text: "14 0006BD47 Broadsheet01Doomstones 2487 長 <font>×1, <div>×2, <IMG>×4, <br>/<BR>×4, <p>×3"}
  - {target: -, status: hypothesis, text: "15 0001C162 MS12DiaryCopy 4576 長 <font>×1, <BR>×19（改行は大文字のみ）"}
  - {target: -, status: hypothesis, text: "- レコード位置（file off）: `000AA07E`=5378283 / `00003AA3`=5527914 / `000228F1`=5431237 /"}
  - {target: -, status: hypothesis, text: "`0003D06B`=5411614 / `00024596`=5577724 / `000C4A2B`=5122127 / `00072296`=5189833 /"}
  - {target: -, status: hypothesis, text: "`00022B05`=5463725 / `0002A577`=5569953 / `00038B2F`=5412258 / `0003001B`=5557224 /"}
  - {target: -, status: hypothesis, text: "`00066D69`=5240606 / `000982EF`=5397409 / `0006BD47`=5223608 / `0001C162`=5502868。"}
  - {target: -, status: hypothesis, text: "5. **DESC 長 0 の扱い** → `00001101` の `DESC=b'\\x00'` を「長さ 1」と数えず 0 と数えることを確認"}
  - {target: -, status: hypothesis, text: "- `00022B05` の不正タグ行が原作でどう解釈されるか（行単位で切れるか）は未実行。"}
  - {target: -, status: hypothesis, text: "- ファイル名の FormID は 8 桁大文字 16 進（例 `000AA07E`）。小文字指定が必要ならリネームが要る。"}
値表: claims.tsv#44622-44649, targets.tsv

# v880 AG — BOOK(DESC) 試験集合の選定（read-only）

```text
レーン     : AG（優先1・ESM 走査）
作業日     : 2026-12-13
ESM        : /mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm
             277,504,985 B  md5 1d276c84cbefb66cb420150801f49f3d（開始時・終了時とも一致）
書き込み   : tmp/re/v880_ag_book_select_set.md（本文書）と
             tmp/re/v880_ag_book_desc_<FormID>.txt（15 本）のみ
触っていない: app/ rust/ tools/ esm_reader.cpp / 台帳 / state
走査方法   : Python 3.12 標準ライブラリ（mmap+struct）。スクリプトは heredoc で stdin から実行し、
             .py を残していない。ESM は rb のみ。
```

## 事実

### F1 走査の前提（構造）と総数

- レコードヘッダ **20 B**（type4/size4/flags4/formID4/vc4）、GRUP ヘッダ **20 B**
  （`GRUP`+size4+label4+groupType4+stamp2+unknown2）。BOOK 群は file off `4925406`（`0x4B27DE`）に 1 個。
- 走査総数（全レコード型）: **1,167,017 件**。うち **`BOOK` 887 件**。
- `BOOK` 887 件すべてに `DATA` サブレコードがあり、**`DATA` 長は全件 10 B**。
- `BOOK` レコードに圧縮フラグ（0x00040000）付きは **0 件**（全件非圧縮）。

### F2 `DATA` 先頭バイトの内訳（bit0）

```text
分類                    件数   DESC 非空   DESC 無し/空
----------------------  ----   ---------   -------------
bit0 = 0（book）         281       280            1
bit0 = 1（Scroll）       606       300          306
合計                     887       580          307
```

- bit0=0 で DESC が空なのは 1 件: `00001101` `MG05FingersBook`（`DESC` = `b'\x00'`、長さ 1 B）。
- 参考: bit1（`& 0x2`）が立つのは 9 件だけ。既定の判定は bit0 のみで足りる。

### F3 `DESC` マークアップ census（全 887 件、大小文字を同一視）

```text
タグ族    含むレコード数  bit0=0  bit0=1
--------  --------------  ------  ------
<font        432           261     171
<br          424           259     165
<div         229           136      93
<img         181           153      28
<p            70            48      22
<hr           23            22       1
マークアップ有り 450     272     178
```

- **大小文字が混在**している（原文は `strcmp` で大小区別。v891 の port は tolower 比較）。
  タグ名の出現回数（大小そのまま）:

```text
<br 14188 / <BR 544 / <DIV 467 / <font 437 / <div 305 / <IMG 299
<p 236 / <FONT 94 / <P 76 / <hr 51 / </font 44 / <HR 36 / </DIV 26 / </div 24 / </p 22 / <Br 13
```

- 試験集合は**大文字のみ**（`00003AA3`）、**混在**（`000228F1` ほか）、**小文字のみ**（`00072296` は無し）を含む。
- 不正タグの実例: `00022B05` に `<FONT color="753B21"` の直後が `\r\n` で `>` が無いまま
  `<DIV align="center">` が続く箇所が 1 個（`find('>')` が引用符を見ない実装の境界ケース）。

### F4 選定した 10 冊（bit0=0）

```text
#  FormID    EDID                             B   段階   マークアップ（大小そのまま）
-  --------  -------------------------------  ----  -----  ------------------------------------------
1  000AA07E  CrumpledPaperReadableBlank01       31  短     なし
2  00003AA3  MS02TomeofUnlife                  121  短     <IMG>×2, <HR>（大文字のみ）
3  000228F1  DAOghmaInfinium                   144  短     <IMG>×2, <HR>, <br>（混在）
4  0003D06B  MS26AudensNote                    448  中     なし
5  00024596  Book4RareCharterDarkBrotherhood   692  中     <font>×1, <DIV>×2, <br>×16（混在）
6  000C4A2B  TG11LostHistoriesOfTamriel        936  中     <font>×1, <br>×3
7  00072296  DarkJournalClaudius               959  中     なし
8  00022B05  MQ05CommentariesV2               2841  長     <p>×13, <font>×5, <DIV>/<div>×7, <IMG>×8
9  0002A577  FGD01BrenusAstisJournal          2087  長     なし
10 00038B2F  MS52LordJournal                  3572  長     なし
```

- 段階: 短（<200）3 冊 / 中（200–1000）4 冊 / 長（>1000）3 冊。
- マークアップ有り **5** 冊（#2,3,5,6,8）/ 無し **5** 冊（#1,4,7,9,10）。
- `<img` を含むのは **3** 冊（#2,3,8）。各段階に有り・無しの両方が入る。

### F5 比較用の bit0=1（Scroll）5 冊

```text
#  FormID    EDID                             B   段階   マークアップ（大小そのまま）
-  --------  -------------------------------  ----  -----  ------------------------------------------
11 0003001B  MS47ReverseInvisibilityScroll     30  短     なし
12 00066D69  MS12PalePassMap                   69  短     <BR>, <P>, <IMG>（大文字）＋ <br>
13 000982EF  TG01GrayFoxWantedPoster          643  中     <BR>×多数, <P>, <div>×3, <IMG>×1, <font>×2
14 0006BD47  Broadsheet01Doomstones           2487  長     <font>×1, <div>×2, <IMG>×4, <br>/<BR>×4, <p>×3
15 0001C162  MS12DiaryCopy                    4576  長     <font>×1, <BR>×19（改行は大文字のみ）
```

### F6 保存した DESC（cp1252 生バイト、終端 NUL 除去のみ）

```text
ファイル名                                  B     md5
-----------------------------------------  ----  --------------------------------
v880_ag_book_desc_000AA07E.txt               31  6001d28d95b22eb30b021d1b385a4994
v880_ag_book_desc_00003AA3.txt              121  571928305c9d0fce57b3c2e0f6657347
v880_ag_book_desc_000228F1.txt              144  e5f9089e129749cc1379db88425f48d0
v880_ag_book_desc_0003D06B.txt              448  8427494d596115878049d4a05cb7f1e4
v880_ag_book_desc_00024596.txt              692  67eadacd9f34eaaab765e53c3be51bc4
v880_ag_book_desc_000C4A2B.txt              936  318f8e7d2ed97755f45d480a809f4e0b
v880_ag_book_desc_00072296.txt              959  8399e3c3e0b12b04e05fb2e24d862e2e
v880_ag_book_desc_00022B05.txt             2841  9d2031d90bf8b799c9edf1a7d2281887
v880_ag_book_desc_0002A577.txt             2087  586790f4dfa1408a131647b9e5bc0f32
v880_ag_book_desc_00038B2F.txt             3572  d86a4766a818950576a353380cb12189
v880_ag_book_desc_0003001B.txt               30  610970a18ebc9e68d9f13048b010b036
v880_ag_book_desc_00066D69.txt               69  3864f31049e70dc9915e80c0a1a50f5a
v880_ag_book_desc_000982EF.txt              643  6a69ccf747a7b2700c34d36f453a13f3
v880_ag_book_desc_0006BD47.txt             2487  79127502fca52a522c14cb1579a6c219
v880_ag_book_desc_0001C162.txt             4576  16baeff99f7b6eab5742faa4123f71bb
```

- 書き込み直後に同一プロセスで読み戻し、ESM から切り出した生バイトと `==` で一致を確認（15/15）。
- 15 冊とも cp1252 の全バイトが ASCII 範囲（文字数 = バイト数）。`<` `>` 以外の非 ASCII は無い。
- レコード位置（file off）: `000AA07E`=5378283 / `00003AA3`=5527914 / `000228F1`=5431237 /
  `0003D06B`=5411614 / `00024596`=5577724 / `000C4A2B`=5122127 / `00072296`=5189833 /
  `00022B05`=5463725 / `0002A577`=5569953 / `00038B2F`=5412258 / `0003001B`=5557224 /
  `00066D69`=5240606 / `000982EF`=5397409 / `0006BD47`=5223608 / `0001C162`=5502868。

## 判定

- 条件1（10 冊が bit0=0 の book である）: **PASS**（F2 の分類で 281 件側から選定。全件 `DATA[0]&1==0` を再確認）
- 条件2（長さ 3 段階に散る）: **PASS**（短 3 / 中 4 / 長 3。単調な偏り無し）
- 条件3（マークアップ有り 5・無し 5）: **PASS**（#2,3,5,6,8 / #1,4,7,9,10）
- 条件4（`<img>` を 1 冊以上）: **PASS**（3 冊。※ `<img` は属性付き `<IMG src=...>` 形で、`<img>` 完全一致は 0）
- 条件5（DESC 全文を 15 ファイル保存）: **PASS**（F6。読み戻し一致 15/15）
- 条件6（bit0=1 を 5 冊）: **PASS**（#11–15。長さ 30/69/643/2487/4576）

## 陰性対照

1. **GRUP ヘッダを 24 B と仮定** → 総レコード **115 件**・`BOOK` **0 件**。20 B が正でないと BOOK に到達しない
   （＝この走査は型名の偶然一致で拾っていない）。
2. **レコードヘッダを 16 B / 24 B と仮定** → どちらも総レコード **2 件**・`BOOK` **0 件**。20 B の感度を確認。
3. **判定ビットを `& 2` に差し替え** → bit1=1 は **9 件**しか立たず、bit0 の 281/606 とは別集合。
   さらに EDID が `Scroll` で始まる 298 件は**すべて bit0=1 側**、bit0=0 側は 0 件（分類が名前と矛盾しない）。
4. **マークアップ検出器の自己試験** → `<br>`=真 / `plain text`=偽 / `<IMG SRC=x>`=真 / `<p/>`=真 /
   `&lt;br&gt;`=偽（大小無視・実タグのみ。エスケープ文字列を拾わない）。
5. **DESC 長 0 の扱い** → `00001101` の `DESC=b'\x00'` を「長さ 1」と数えず 0 と数えることを確認
   （F2 の 281 と 280 の差はここだけ。他に空 DESC は無い）。

## 未確認

- 圧縮レコード経路: `BOOK` は 887 件すべて非圧縮のため、zlib 展開分岐は本走査で**実行されていない**。
- `<img>` の描画意味（原作が SRC/WIDTH/HEIGHT をどう使うか）は本レーンでは測っていない。タグ文字列の存在のみ。
- 選定 15 冊以外の DESC は保存していない（全 580 件の非空 DESC のうち 15 件）。
- `00022B05` の不正タグ行が原作でどう解釈されるか（行単位で切れるか）は未実行。
- ファイル名の FormID は 8 桁大文字 16 進（例 `000AA07E`）。小文字指定が必要ならリネームが要る。

## 次

- 本 15 冊を book reader の比較試験（短/中/長 × マークアップ有無 × 大文字/混在タグ）に配線する。
- 圧縮 BOOK を含む別 ESM（例: DLC の .esp）で展開分岐の陰性対照を 1 回通す。
