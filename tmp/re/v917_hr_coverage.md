id: v917
title: v917 — `<hr>` 23 冊の被覆検証（Lane I）
claim: 2. 各冊で <hr> が 680 判定より前か後かを oracle の行区切りから示し、525 以下で <hr> に当たる冊と、680 で先に割れる冊を分ける。
status: confirmed
kind: 確定
targets: 0x58dd8f, 0x0006987F, 0x0002457B, 0x0008209A, 0x00088935, 0x00088936, 0x000C7B33, 0x000C810E, 0x3AA3, 0x58dbd0, 0x00003AA3, 0x000228F1
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 0x58dd8f, status: hypothesis, text: "3. `<hr>` が 2 個以上ある冊を列挙し、連続 `<hr>` の畳み込み（`0x58dd8f`）が効く位置かを見る。"}
  - {target: 0xC7B33, status: hypothesis, text: "5. 陰性対照: `0xC7B33` の 15 論理 / 525 / `<hr>` 1 個 → pages=2 を再現し、`<hr>` の無い冊で pages が高さだけで決まることを示す。"}
  - {target: 0x00088936, status: hypothesis, text: "- DESC を大小無視 `<\\s*hr\\b` で走査すると **23 冊 / 87 個**（`<hr>` 51 / `<HR>` 36）。flags bit0 で分けると book（bit0=0）22 冊 / 86 個、scroll（bit0=1）1 冊 `0x00088936` / `<HR>` 1 個。 [部分確定]"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3  0x00   1  0/1        2       3     2    1/35(1)     MS02TomeofUnlife"}
  - {target: 0x00005599, status: hypothesis, text: "0x00005599  0x00   1  0/1        3       4     2    1/35(1)     MQ06MysteriumXarxes"}
  - {target: 0x0001C16C, status: hypothesis, text: "0x0001C16C  0x00   1  0/1        3       4     2    1/35(1)     MS12AkaviriDiary"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1  0x00   1  0/1        3       4     2    1/35(1)     DAOghmaInfinium"}
  - {target: 0x00024566, status: hypothesis, text: "0x00024566  0x00   1  1/0       20     149     2   12/420(15)   Book2CommonFrontierConquest"}
  - {target: 0x0002456A, status: hypothesis, text: "0x0002456A  0x00   1  1/0       19     125     2    7/245(13)   Book2CommonManualArms01"}
  - {target: 0x0002456B, status: hypothesis, text: "0x0002456B  0x00   1  1/0       22     124     2   10/350(10)   Book2CommonManualSpellcraft"}
  - {target: 0x0002456D, status: hypothesis, text: "0x0002456D  0x00   1  1/0       27     212     2   11/385(11)   Book2CommonMorrowindImperialProvince"}
  - {target: 0x0002456F, status: hypothesis, text: "0x0002456F  0x00   1  1/0       31     203     2   15/525(20)   Book2CommonOverviewofGodsandWorship"}
  - {target: 0x0002457B, status: hypothesis, text: "0x0002457B  0x00  26 26/0      144     282    27   16/560(38)   Book3ValuableTheFirmament"}
  - {target: 0x0002458D, status: hypothesis, text: "0x0002458D  0x00   1  1/0       18      68     2    9/315(13)   Book4RareNGastaKvataKvakis"}
  - {target: 0x0006987F, status: hypothesis, text: "0x0006987F  0x00   6  6/0       46     283     6   11/385(14)   SEBookFallofVitharn"}
  - {target: 0x0006DDA1, status: hypothesis, text: "0x0006DDA1  0x00   1  1/0       24     135     2   12/420(21)   MG06ManualSpellcraft"}
  - {target: 0x00082099, status: hypothesis, text: "0x00082099  0x00   5  5/0       18     119     6    3/105(21)   XPDireWarrenJournal01"}
  - {target: 0x0008209A, status: hypothesis, text: "0x0008209A  0x00   1  0/1       39     133     3    7/245(24)   XPDireWarrenJournal02"}
  - {target: 0x00088935, status: hypothesis, text: "0x00088935  0x00   6  2/4       27      51     7    6/210(10)   testqabook"}
  - {target: 0x00088936, status: hypothesis, text: "0x00088936  0x01   1  0/1       12      20     1    5/175(-)    TestQAScroll01"}
  - {target: 0x0008B60A, status: hypothesis, text: "0x0008B60A  0x02   1  0/1        3       4     2    1/35(1)     MQ06FakeMysteriumXarxes"}
  - {target: 0x000AA07D, status: hypothesis, text: "0x000AA07D  0x00   3  3/0       35     314     4   13/455(84)   Book2CommonShortLifeUrielSeptim"}
  - {target: 0x000AA288, status: hypothesis, text: "0x000AA288  0x00   1  1/0       20     113     2    7/245(12)   Book2CommonManualArmor"}
  - {target: 0x000C7B33, status: hypothesis, text: "0x000C7B33  0x00   1  1/0       15      58     2    9/315(16)   MS45Bible"}
  - {target: 0x000C810E, status: hypothesis, text: "0x000C810E  0x00  24  0/24      65     162    25    3/105(8)    testFonts"}
  - {target: 0x00185377, status: hypothesis, text: "0x00185377  0x00   1  0/1       11      96     2    9/315(93)   SQ04LithniliansNotes"}
  - {target: 0x0002456F, status: hypothesis, text: "- 最初の `<hr>` の時点で `acc <= 525`（論理行 15 以下）に当たる冊は **21 冊**。内訳は上表の `1stHr` が 525 以下（最大は `0x0002456F` の 15 論理行 = 525）。 [部分確定]"}
  - {target: 0x0002457B, status: hypothesis, text: "- 525 を超えるが 680 未満で `<hr>` に当たる冊は **1 冊** `0x0002457B`（16 論理行、`acc=560`）。この冊の後続 25 個の `<hr>` はすべて `acc<=210`。 [部分確定]"}
  - {target: 0x0008209A, status: hypothesis, text: "- 22 冊中、高さ 680 の改ページが 1 回でも発生するのは `0x0008209A` のみ。その位置は最初の `<hr>` 改ページ（表示行 24、`acc=245`）の**後**、表示行 96 の `acc=665`（19 論理行）で、pages=[7,19,13] 論理行の 3 ページ。680 が `<hr>` より先に割れる冊は **0 冊**。 [部分確定]"}
  - {target: 0x00088936, status: hypothesis, text: "- `0x00088936` は flags 0x01（scroll）なので 680 のページ分割は行わず pages=1。`<hr>` は `0x578807` の無限幅分岐で改行 2 本になり（`10_book_tag_parser.md:156-166`、特に `:159-161` の `cmpl`/`jne`/`add 2`）、論理 12 / 総表示 20（`08_scroll_layout.md:114` の 20 行と一致）。 [確定(命令)]（分岐・+2 の命令）＋ [部分確定]（実データ値）"}
  - {target: 0x2457B, status: hypothesis, text: "- 参考: `acc` の模様から見ると 680 の高さ改ページは 20 論理行目で起きる（19×35=665 は `<=680`、20×35=700 は `>680`）。したがって `acc=560` の `0x2457B` も 680 より前。 [部分確定]"}
  - {target: 0x0002457B, status: hypothesis, text: "0x0002457B  26  0             26           27     全ペア間に本文/タグあり"}
  - {target: 0x0006987F, status: hypothesis, text: "0x0006987F   6  1              5            6     DESC 位置 2283 と 2287 が隣接 <hr><hr>"}
  - {target: 0x00082099, status: hypothesis, text: "0x00082099   5  0              5            6"}
  - {target: 0x00088935, status: hypothesis, text: "0x00088935   6  0              6            7"}
  - {target: 0x000AA07D, status: hypothesis, text: "0x000AA07D   3  0              3            4"}
  - {target: 0x000C810E, status: hypothesis, text: "0x000C810E  24  0             24           25"}
  - {target: 0x0006987F, status: hypothesis, text: "- 全 23 冊の `<hr>` タグ間ギャップを走査すると、空白類（CRLF/空白）だけのギャップは **0 件**。隣接しているのは `0x0006987F` の 1 ペアだけ（DESC 内オフセット 2283 の `<hr>` 終端直後に 2287 の `<hr>` が始まり、ギャップ長 0）。原文は `align=\"center\"><hr><hr>\\r\\nChapter II<br>\\r\\n<`。 [部分確定]"}
  - {target: 0x0006987F, status: hypothesis, text: "- `0x0006987F` は `<hr>` 6 個に対して強制改ページは 5 回（pages=6、各ページ論理行数 [11,10,3,10,4,8]）。連続 2 個は 1 回の改ページに畳まれている。app の strip では `\\x01\\x01` が 1 組でき、`wrapText` の `\\x01` 処理（`ui_book_reader.cpp:459-463`）で `pendingPageBreak` が 1 回だけ立つ。oracle の `strip_markup` も連続 `<hr>` を 1 個の `\"\\n\"` に畳む。 [部分確定]"}
  - {target: 0x58dd8f, status: hypothesis, text: "- 命令上の帰属: `0x58dd8f` は `0x58dbd0`（メニューテキストの HTML トークナイザ）内の空白類（space/TAB/LF/CR）の連続を 1 区切りに畳む分岐（`05_crlf_ruling.md:410-424`、`10_book_tag_parser.md:23` で「メニューのトークナイザ」と記載）。book のタグ解析は `0x577c10` にあり、HR は `0x5787f5..0x578826` で有限幅のとき `0x57881d` 罫線フラグ=1・`0x578822` 保留改行=0 にする（`10_book_tag_parser.md:151-163`）。 [確定(命令)]（上記文献の実命令）"}
  - {target: 0x58dd8f, status: hypothesis, text: "- したがって、23 冊の中で `<hr>` 同士が空白類だけで隔てられている位置は無く、`0x58dd8f` の「バッファ空なら区切りを出さない」条件が連続 `<hr>` に効くデータ上の位置は **0 件**。唯一の隣接ペア `<hr><hr>` は空白を挟まず、book HR の `0x57881d/0x578822` と port の sentinel 折り返しで 1 改ページになる。 [部分確定]（データと文献の命令）"}
  - {target: 0x58dbd0, status: hypothesis, text: "- ただし book の `<text ishtml>` が上流で `0x58dbd0` 系を通るかは関数単位では未確定と文献に明記されている（`05_crlf_ruling.md:188`）。 [部分確定]（文献の未確定記述）"}
  - {target: 0x00, status: hypothesis, text: "- 該当 4 冊（すべて flags=0x00 の book。`06_scroll_flags.md` の表と同じ 35 冊に含まれる）: [部分確定]"}
  - {target: 0x000C7B33, status: hypothesis, text: "0x000C7B33  0x00   1   <hr>  MS45Bible"}
  - {target: 0x0008209A, status: hypothesis, text: "0x0008209A  0x00   1   <HR>  XPDireWarrenJournal02"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3  0x00   1   <HR>  MS02TomeofUnlife"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1  0x00   1   <HR>  DAOghmaInfinium"}
  - {target: 0x000C7B33, status: hypothesis, text: "### 1. `0x000C7B33`（15 論理 / 525 / `<hr>` 1 個 → pages=2） [部分確定]"}
  - {target: 0x00, status: hypothesis, text: "- flags=0x00、`<hr>` 1 個。論理行 15（空行 8）、総表示行 58、pages=2。 [部分確定]"}
  - {target: 0x0008DCCB, status: hypothesis, text: "### 2. `<hr>` を含まない冊 `0x0008DCCB`（高さだけで pages が決まる） [部分確定]"}
  - {target: 0x0008DCCB, status: hypothesis, text: "- 35 冊集合の `0x0008DCCB`（flags=0x00、`<hr>` 0 個、EDID `SEBookSixteenAccordsofMadnessV6`）。論理行 26（空行 15）、総表示行 149、pages=2。 [部分確定]"}
  - {target: 0x3AA3, status: hypothesis, text: "- **不発火**。23 冊すべてで、`<hr>` は `<hr>` 前後の論理行が 0 になる位置（先頭・末尾）に無い。strip 後の先頭/末尾が `\\x01` になる冊は 0 冊、最初の `<hr>` より前の論理行数の最小は 1（`0x3AA3` 等）、末尾の `<hr>` より後の論理行数の最小は 1（`0x3AA3`）。保留一覧は空。 [部分確定]"}
  - {target: 0x58dd8f, status: hypothesis, text: "- `0x58dd8f` が book の `<text ishtml>` 経路の上流で実際に通るかは、既存文献でも関数単位未確定（`05_crlf_ruling.md:188`）。本書では命令の再逆アセンブル・経路追跡をしていない [推測]。"}
  - {target: 0x000C810E, status: hypothesis, text: "- `0x000C810E` / `0x00088935` など非 ASCII 文字を含む冊の幅は、oracle の `adv.get(cp, 0)`（Kingthings .fnt 外の文字幅 0）に従った。CJK フォールバック等の幅が実機で一致するかは未確認 [推測]。"}
  - {target: 0xC7B33, status: hypothesis, text: "- `docs/evidence/271/08_scroll_layout.md:21` の「35 冊に `<hr>` 0 冊」を、実データ（4 冊 / 4 個: `0xC7B33`・`0x8209A`・`0x3AA3`・`0x228F1`）に合わせて訂正するチケットを起票する（本 lane では docs を編集しない）。"}
  - {target: 0x58dbd0, status: hypothesis, text: "- book の `<text ishtml>` 経路と `0x58dbd0` / `0x58dd8f` の関係を関数単位で確定する RE を別チケットに委譲する。"}
値表: claims.tsv#46768-46823, targets.tsv

# v917 — `<hr>` 23 冊の被覆検証（Lane I）

計測日: 2026-12-15。Lane I（`app/` 編集なし・`renderer.cpp`/`ui_book_reader.cpp`/`text_renderer.*` 非接触・端末非使用・commit なし・正典 read-only）。抽出物と作業スクリプトは `/tmp/opencode/v917_*.py`（`v917_extract.py` / `v917_core.py` / `v917_report_data.py`）。出力は `tmp/re/v917_hr_coverage.md`。

**状態: 停止条件は不発火。ただし item 4（35 冊集合の `<hr>` 0 件）は再現できず、実データは 4 冊 / 4 個。`docs/evidence/271/08_scroll_layout.md:21` の記述と食い違う。**

## 質問

1. 23 冊の FormID・flags・`<hr>` 個数・論理行数・総行数を表にする。
2. 各冊で `<hr>` が 680 判定より前か後かを oracle の行区切りから示し、525 以下で `<hr>` に当たる冊と、680 で先に割れる冊を分ける。
3. `<hr>` が 2 個以上ある冊を列挙し、連続 `<hr>` の畳み込み（`0x58dd8f`）が効く位置かを見る。
4. 35 冊集合に `<hr>` が 0 件であることを再確認する。
5. 陰性対照: `0xC7B33` の 15 論理 / 525 / `<hr>` 1 個 → pages=2 を再現し、`<hr>` の無い冊で pages が高さだけで決まることを示す。

## 事実

### 0. 入力・手法 [部分確定]

- 入力 `/mnt/d/re/Oblivion.esm` は md5 `1d276c84cbefb66cb420150801f49f3d`、277,504,985 B。BOOK 総数 887、DESC は 887 件すべて取得できた。 [部分確定]
- DESC を大小無視 `<\s*hr\b` で走査すると **23 冊 / 87 個**（`<hr>` 51 / `<HR>` 36）。flags bit0 で分けると book（bit0=0）22 冊 / 86 個、scroll（bit0=1）1 冊 `0x00088936` / `<HR>` 1 個。 [部分確定]
- `docs/evidence/pilot_1a/oracle_wrap.py`（md5 `d1c0b67118c7652685f81ecd50f3e5c5`）を importlib で読み、`strip_markup` と `wrap` を使用。book の `<hr>` は oracle では `"\n"`（`scroll=False`）、scroll では `"\n\n"`（`scroll=True`）になる（`oracle_wrap.py:154-176`）。 [部分確定]
- 幅モデルは `kingthings_regular.fnt`（md5 `9f282ce08a883ec0d360a42373950fee`、fontSize=28）で mult=1.15、`canvasScale=1.25`、fontScale=1.4375。book の最大幅は 510×1.25=637.50 px、scroll は 490×1.25=612.50 px。高さは論理行ごとに 35、680 判定は `acc + 35 > 680`（app の `ui_book_reader.cpp:711-713` と同じ。19 論理行=665 まで置け、20 論理行目で改ページ）。 `<hr>` は book で強制改ページ + 保留改行クリア、scroll で改行 2 本（`ui_book_reader.cpp:240-254`）。 [部分確定]
- 「論理行数」は `\n` と `\x01` で区切られた論理行（空行を含む）、「総行数」は oracle の折返し後の表示行数（wrapline 数）。app 同等の 14 B 画像トークンで折った表示行数と oracle の表示行数は **23/23 冊で一致**した。 [部分確定]

### 1. 23 冊テーブル [部分確定]

列: `hr` は合計、`<hr>/<HR>` は綴り内訳、`logical` は論理行、`total` は総表示行、`1stHr` は最初の `<hr>` より前の論理行数/その時点の `acc`（=論理行×35）、`brk` は最初の改ページが始まる 0 始まり表示行位置。

```text
FormID      flags hr <hr>/<HR> logical total pages 1stHr(brk)  EDID
0x00003AA3  0x00   1  0/1        2       3     2    1/35(1)     MS02TomeofUnlife
0x00005599  0x00   1  0/1        3       4     2    1/35(1)     MQ06MysteriumXarxes
0x0001C16C  0x00   1  0/1        3       4     2    1/35(1)     MS12AkaviriDiary
0x000228F1  0x00   1  0/1        3       4     2    1/35(1)     DAOghmaInfinium
0x00024566  0x00   1  1/0       20     149     2   12/420(15)   Book2CommonFrontierConquest
0x0002456A  0x00   1  1/0       19     125     2    7/245(13)   Book2CommonManualArms01
0x0002456B  0x00   1  1/0       22     124     2   10/350(10)   Book2CommonManualSpellcraft
0x0002456D  0x00   1  1/0       27     212     2   11/385(11)   Book2CommonMorrowindImperialProvince
0x0002456F  0x00   1  1/0       31     203     2   15/525(20)   Book2CommonOverviewofGodsandWorship
0x0002457B  0x00  26 26/0      144     282    27   16/560(38)   Book3ValuableTheFirmament
0x0002458D  0x00   1  1/0       18      68     2    9/315(13)   Book4RareNGastaKvataKvakis
0x0006987F  0x00   6  6/0       46     283     6   11/385(14)   SEBookFallofVitharn
0x0006DDA1  0x00   1  1/0       24     135     2   12/420(21)   MG06ManualSpellcraft
0x00082099  0x00   5  5/0       18     119     6    3/105(21)   XPDireWarrenJournal01
0x0008209A  0x00   1  0/1       39     133     3    7/245(24)   XPDireWarrenJournal02
0x00088935  0x00   6  2/4       27      51     7    6/210(10)   testqabook
0x00088936  0x01   1  0/1       12      20     1    5/175(-)    TestQAScroll01
0x0008B60A  0x02   1  0/1        3       4     2    1/35(1)     MQ06FakeMysteriumXarxes
0x000AA07D  0x00   3  3/0       35     314     4   13/455(84)   Book2CommonShortLifeUrielSeptim
0x000AA288  0x00   1  1/0       20     113     2    7/245(12)   Book2CommonManualArmor
0x000C7B33  0x00   1  1/0       15      58     2    9/315(16)   MS45Bible
0x000C810E  0x00  24  0/24      65     162    25    3/105(8)    testFonts
0x00185377  0x00   1  0/1       11      96     2    9/315(93)   SQ04LithniliansNotes
```

### 2. 680 判定より前か後か [部分確定]

- book 型 22 冊の最初の改ページは **22/22 冊すべて `<hr>`**。最初の `<hr>` より前に高さ 680 の改ページが来る冊は **0 冊**。 [部分確定]
- 最初の `<hr>` の時点で `acc <= 525`（論理行 15 以下）に当たる冊は **21 冊**。内訳は上表の `1stHr` が 525 以下（最大は `0x0002456F` の 15 論理行 = 525）。 [部分確定]
- 525 を超えるが 680 未満で `<hr>` に当たる冊は **1 冊** `0x0002457B`（16 論理行、`acc=560`）。この冊の後続 25 個の `<hr>` はすべて `acc<=210`。 [部分確定]
- 22 冊中、高さ 680 の改ページが 1 回でも発生するのは `0x0008209A` のみ。その位置は最初の `<hr>` 改ページ（表示行 24、`acc=245`）の**後**、表示行 96 の `acc=665`（19 論理行）で、pages=[7,19,13] 論理行の 3 ページ。680 が `<hr>` より先に割れる冊は **0 冊**。 [部分確定]
- `0x00088936` は flags 0x01（scroll）なので 680 のページ分割は行わず pages=1。`<hr>` は `0x578807` の無限幅分岐で改行 2 本になり（`10_book_tag_parser.md:156-166`、特に `:159-161` の `cmpl`/`jne`/`add 2`）、論理 12 / 総表示 20（`08_scroll_layout.md:114` の 20 行と一致）。 [確定(命令)]（分岐・+2 の命令）＋ [部分確定]（実データ値）
- 参考: `acc` の模様から見ると 680 の高さ改ページは 20 論理行目で起きる（19×35=665 は `<=680`、20×35=700 は `>680`）。したがって `acc=560` の `0x2457B` も 680 より前。 [部分確定]

### 3. `<hr>` が 2 個以上ある冊と連続 `<hr>` [部分確定]

2 個以上ある冊は次の 6 冊（合計 70 個、残り 17 冊は各 1 個で合計 87 個）:

```text
FormID      hr  連続sentinel  hr改ページ数  pages  備考
0x0002457B  26  0             26           27     全ペア間に本文/タグあり
0x0006987F   6  1              5            6     DESC 位置 2283 と 2287 が隣接 <hr><hr>
0x00082099   5  0              5            6
0x00088935   6  0              6            7
0x000AA07D   3  0              3            4
0x000C810E  24  0             24           25
```

- 全 23 冊の `<hr>` タグ間ギャップを走査すると、空白類（CRLF/空白）だけのギャップは **0 件**。隣接しているのは `0x0006987F` の 1 ペアだけ（DESC 内オフセット 2283 の `<hr>` 終端直後に 2287 の `<hr>` が始まり、ギャップ長 0）。原文は `align="center"><hr><hr>\r\nChapter II<br>\r\n<`。 [部分確定]
- `0x0006987F` は `<hr>` 6 個に対して強制改ページは 5 回（pages=6、各ページ論理行数 [11,10,3,10,4,8]）。連続 2 個は 1 回の改ページに畳まれている。app の strip では `\x01\x01` が 1 組でき、`wrapText` の `\x01` 処理（`ui_book_reader.cpp:459-463`）で `pendingPageBreak` が 1 回だけ立つ。oracle の `strip_markup` も連続 `<hr>` を 1 個の `"\n"` に畳む。 [部分確定]
- 命令上の帰属: `0x58dd8f` は `0x58dbd0`（メニューテキストの HTML トークナイザ）内の空白類（space/TAB/LF/CR）の連続を 1 区切りに畳む分岐（`05_crlf_ruling.md:410-424`、`10_book_tag_parser.md:23` で「メニューのトークナイザ」と記載）。book のタグ解析は `0x577c10` にあり、HR は `0x5787f5..0x578826` で有限幅のとき `0x57881d` 罫線フラグ=1・`0x578822` 保留改行=0 にする（`10_book_tag_parser.md:151-163`）。 [確定(命令)]（上記文献の実命令）
- したがって、23 冊の中で `<hr>` 同士が空白類だけで隔てられている位置は無く、`0x58dd8f` の「バッファ空なら区切りを出さない」条件が連続 `<hr>` に効くデータ上の位置は **0 件**。唯一の隣接ペア `<hr><hr>` は空白を挟まず、book HR の `0x57881d/0x578822` と port の sentinel 折り返しで 1 改ページになる。 [部分確定]（データと文献の命令）
- ただし book の `<text ishtml>` が上流で `0x58dbd0` 系を通るかは関数単位では未確定と文献に明記されている（`05_crlf_ruling.md:188`）。 [部分確定]（文献の未確定記述）

### 4. 35 冊集合の `<hr>` [部分確定]

- `docs/evidence/271/03_35_books.txt`（md5 `072b3f6fc1b06e9846e2684abe4344e7`）の 35 FormID は全て ESM に存在する。35 冊の DESC を大小無視 `<\s*hr\b` で走査すると **4 冊 / 4 個** が見つかる。0 件ではない。 [部分確定]
- 該当 4 冊（すべて flags=0x00 の book。`06_scroll_flags.md` の表と同じ 35 冊に含まれる）: [部分確定]

```text
FormID      flags 個数 綴り   EDID
0x000C7B33  0x00   1   <hr>  MS45Bible
0x0008209A  0x00   1   <HR>  XPDireWarrenJournal02
0x00003AA3  0x00   1   <HR>  MS02TomeofUnlife
0x000228F1  0x00   1   <HR>  DAOghmaInfinium
```

- これは `docs/evidence/271/08_scroll_layout.md:21` の「35 冊のテスト集合に `<hr>` を含む本は 0 冊」と矛盾する。同ファイルの `03_35_books.txt` に基づく実データは 4 冊 / 4 個。 [部分確定]

## 陰性対照

### 1. `0x000C7B33`（15 論理 / 525 / `<hr>` 1 個 → pages=2） [部分確定]

- flags=0x00、`<hr>` 1 個。論理行 15（空行 8）、総表示行 58、pages=2。 [部分確定]
- 総高さは 15×35=525 <=680 なので高さ改ページは 0 回。改ページは表示行 16（0 始まり）の `<hr>` のみ、その時点の `acc=315`（9 論理行）。 [部分確定]
- page1 = 16 表示行 / 9 論理行、末尾テキスト `3E 345`。page2 = 42 表示行 / 6 論理行、先頭は空行。`docs/evidence/271/08_scroll_layout.md:33-36` の記述と一致。 [部分確定]

### 2. `<hr>` を含まない冊 `0x0008DCCB`（高さだけで pages が決まる） [部分確定]

- 35 冊集合の `0x0008DCCB`（flags=0x00、`<hr>` 0 個、EDID `SEBookSixteenAccordsofMadnessV6`）。論理行 26（空行 15）、総表示行 149、pages=2。 [部分確定]
- 改ページは 1 回のみで理由は `height`: 表示行 72 で `acc=665`（19 論理行）。page1=72 表示行 / 19 論理行、page2=77 表示行 / 7 論理行。 [部分確定]
- 26×35=910 > 680。19×35=665 <=680、20 論理行目は 665+35=700 > 680 で改ページするため、`<hr>` が無くても pages=2 になり、高さだけで割れることが確認できる。 [部分確定]

## 停止条件判定 [部分確定]

- **不発火**。23 冊すべてで、`<hr>` は `<hr>` 前後の論理行が 0 になる位置（先頭・末尾）に無い。strip 後の先頭/末尾が `\x01` になる冊は 0 冊、最初の `<hr>` より前の論理行数の最小は 1（`0x3AA3` 等）、末尾の `<hr>` より後の論理行数の最小は 1（`0x3AA3`）。保留一覧は空。 [部分確定]
- したがって停止せず、item 1〜4 と陰性対照まで実施した。 [部分確定]

## 未確認

- `0x58dd8f` が book の `<text ishtml>` 経路の上流で実際に通るかは、既存文献でも関数単位未確定（`05_crlf_ruling.md:188`）。本書では命令の再逆アセンブル・経路追跡をしていない [推測]。
- 35 冊集合の `<hr>` 件数不一致（文献 0 vs 実データ 4）の原因（別の 35 冊、過去の抽出ミス等）は未確認 [推測]。
- 実機ログとの突合は端末不使用・adb 不使用のため未実施。23 冊の値は oracle_wrap.py と app paginate 規則のモデル再現であり、実機の `paginate:` ログでは検証していない [推測]。
- `0x000C810E` / `0x00088935` など非 ASCII 文字を含む冊の幅は、oracle の `adv.get(cp, 0)`（Kingthings .fnt 外の文字幅 0）に従った。CJK フォールバック等の幅が実機で一致するかは未確認 [推測]。

## 次

- `docs/evidence/271/08_scroll_layout.md:21` の「35 冊に `<hr>` 0 冊」を、実データ（4 冊 / 4 個: `0xC7B33`・`0x8209A`・`0x3AA3`・`0x228F1`）に合わせて訂正するチケットを起票する（本 lane では docs を編集しない）。
- 35 冊ログ（`docs/evidence/271/04_35_books_log.txt` が既存なら）で、上記 4 冊の pages / 行数が今回の表と一致するか照合する（本 lane は端末不使用のため未実施）。
- book の `<text ishtml>` 経路と `0x58dbd0` / `0x58dd8f` の関係を関数単位で確定する RE を別チケットに委譲する。
- `oracle_wrap.py` の画像トークンは 6 バイト表記、app は 14 バイト表記。表示行数は 23/23 一致したが、トークン長差が char インデックス比較に与える影響は別途確認する。
