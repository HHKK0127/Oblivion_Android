id: v885
title: v885 — 書籍本文の `<font face=N>` 使用量（Oblivion.esm 実測）
claim: <font fact=5>（0x624dc）は face の綴り誤りとして扱うか、無視するかの裁定が要る（ゲーム側の実挙動は未確認）。
status: hypothesis
kind: 推測
targets: 0x1db36, 0x22b05, 0x88936, 0x3968, 0x624dc, 0xc810e, 0x624d2, 0x820aa, 0x8dccb, 0x93f39, 0xc5252, 0xc7b33
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "- BOOK に圧縮レコードは無い（圧縮フラグ `0x00040000` は `NPC_` 2482 / `PGRD` 8224 / `LAND` 31083 のみ）。"}
  - {target: -, status: hypothesis, text: "- face 無し 10 件の内訳: `<FONT color=...>` が `9` 件（0x88936 ×4、0x22b05 ×2、0x1db36 ×2、0x3968 ×1）、`<font fact=5>` が `1` 件（0x624dc。`face=` の綴り誤りで、ゲームデータ側の欠陥）。"}
  - {target: -, status: hypothesis, text: "face=1 0x8dccb 16 Accords of Madness, v. VI"}
  - {target: -, status: hypothesis, text: "face=1 0x82099 Traelius' Journal"}
  - {target: -, status: hypothesis, text: "face=2 0xc810e Test Fonts"}
  - {target: -, status: hypothesis, text: "face=2 0xc5252 TEST BOOK"}
  - {target: -, status: hypothesis, text: "face=3 0x820aa Gyub, Lord of the Pit"}
  - {target: -, status: hypothesis, text: "face=3 0x22b05 Mythic Dawn Commentaries 2"}
  - {target: -, status: hypothesis, text: "face=4 0xc7b33 Bible of the Deep Ones"}
  - {target: -, status: hypothesis, text: "face=4 0x624d2 crumpled piece of paper"}
  - {target: -, status: hypothesis, text: "face=5 0x93f39 Reptilian Appetite Conditioning"}
  - {target: -, status: hypothesis, text: "face=5 0x8f7bb Faded Note"}
  - {target: -, status: hypothesis, text: "- `color=` は存在する（DESC 内に `color=` を含む BOOK は 4 件: 0x88936 / 0x22b05 / 0x3968 / 0x1db36）。すべて `<font face=N>` とは別タグの `<FONT color=\"RRGGBB\">` で、face と同時指定は無い。値の例: `FFFFFF`（0x88936）、`753B21`（0x22b05、0x1db36 は `\\x94 753B21 \\x94` と cp1252 の曲引用符）、`9E0707`（0x3968）。"}
  - {target: -, status: hypothesis, text: "- `align=` がタグ内に現れる 2 件（0x22b05 / 0x1db36）は、`<FONT color=\"753B21\"` が `>` を伴わず改行し、直後の `<DIV align=\"center\">` を正規表現が同一タグとして飲み込んだもの。`align` は font タグの属性ではない（原文で確認）。"}
  - {target: -, status: hypothesis, text: "- 複数 `<font` を持つ BOOK は `28` 件。最大は 0x820aa（開始 15・終了 0）、0xc810e（開始 12・終了 12 で均衡）、0xc5252（開始 5・終了 0）、0x624dc（開始 3・終了 0）、0xc7b33（開始 3・終了 1）、0xc4a29 / 0x624d2 / 0x18d25d（各開始 2・終了 0）。"}
  - {target: -, status: hypothesis, text: "- scroll 系アイテムは BOOK レコードとして存在する（FULL に `Scroll` を含む BOOK 8 件: 0x820b8 / 0x820ae / 0xcd31e / 0xca120 / 0x94085 / 0x6bfac / 0x22db0 / 0x1f13e。いずれも DATA flags = 1）。BOOK 全体の DATA flags 分布は `0:280 / 1:598 / 2:1 / 3:8`。flags bit0 の意味は未確認（下記）。"}
  - {target: -, status: hypothesis, text: "- 条件6の代替対照: PASS。BOOK 側で非空 DESC の復号を確認（0x8dccb: 3173 B、0x93f39: 922 B、0xc810e: 6060 B）。希少値の検出力も確認（face=2 は 5 件のみだが検出できた）。よって face 各値の 0 件ではない件数は、パーサ漏れではない。"}
  - {target: -, status: hypothesis, text: "- BOOK の DATA flags bit0（`0x01`、598 件）の意味。scroll 名の BOOK 8 件がすべて flags=1 なのは観測事実だが、「scroll フラグ」という仕様上の断定はしていない（仕様書未照合）。"}
  - {target: -, status: hypothesis, text: "- 0x88936 の `<FONT color=FFFFFF>` が本文で実際に何色として描画されるか（`FFFFFF` は白。黒背景で不可視になる可能性は描画側の話で未検証）。"}
  - {target: -, status: hypothesis, text: "- `\\x94` を含む色値（0x1db36）の解釈。cp1252 の曲引用符と読めるが、エンジンがどう扱うかは未確認。"}
  - {target: -, status: hypothesis, text: "- `<font fact=5>`（0x624dc）は `face` の綴り誤りとして扱うか、無視するかの裁定が要る（ゲーム側の実挙動は未確認）。"}
値表: claims.tsv#45031-45051, targets.tsv

# v885 — 書籍本文の `<font face=N>` 使用量（Oblivion.esm 実測）

- 対象: `/mnt/d/re/Oblivion.esm`（277504985 B）
- md5 実行前: `1d276c84cbefb66cb420150801f49f3d`
- md5 実行後: `1d276c84cbefb66cb420150801f49f3d`（一致。読み取りのみ）
- スキャナ: `/tmp/opencode/al_font_scan3.py`（本走査）＋ `al_scan2.py` / `al_scan4.py` / `al_scan5.py` / `al_scan6.py`（検算・対照）。リポジトリ外に置いた。
- 走査法: TES4 ヘッダ 20 B＋データ 744 B の直後（offset 764）から GRUP を再帰下降し、BOOK の subrecord を `type4+size2` で分割。DESC は latin-1 バイト列のまま正規表現処理（文字コード変換なし）。

```python
u32 = lambda o: struct.unpack_from('<I', raw, o)[0]
# GRUP: tag4+size4+label4+type4+unknown4 = 20 B、size はヘッダ込み
# BOOK/SCRL: tag4+size4+flags4+formID4+unknown4 = 20 B
```

## 事実

- レコード総数: `1167016`。うち `BOOK` = `887`、`SCRL` = `0`。
- 走査終端: `walk` 終了 offset = `277504985` = ファイルサイズ（残余なし。全バイト消費を確認）。
- BOOK 887 件すべてに DESC subrecord があり（`DESC subrecords` = `887`、DESC 無し `0`、空 DESC `0`）、DESC 総量 `1871465` B（平均 2110 B）。
- BOOK に圧縮レコードは無い（圧縮フラグ `0x00040000` は `NPC_` 2482 / `PGRD` 8224 / `LAND` 31083 のみ）。
- `<font` を含む BOOK: `432` / 887（48.7%）。`<font` 開始タグ総数 `531`、`</font>` 終了タグ総数 `44`。
- face 値の分布（531 開始タグの内訳）:

```text
face   出現数   開始タグ比   出現レコード数（重複除去）
-----  ------   ----------   ----------------------
1        308      58.0%       282
2          5       0.9%         4
3         19       3.6%        10
4         14       2.6%        13
5        175      33.0%       160
face無し   10       1.9%         5
```

- face 無し 10 件の内訳: `<FONT color=...>` が `9` 件（0x88936 ×4、0x22b05 ×2、0x1db36 ×2、0x3968 ×1）、`<font fact=5>` が `1` 件（0x624dc。`face=` の綴り誤りで、ゲームデータ側の欠陥）。
- タグ形状: `face のみ` 521 / `color のみ` 9 / 属性なし・その他 1。`face` と `color` を同一タグに併記した例は `0` 件。
- face 別の代表例（タグ先頭から約 60 B の原文。CRLF は `\r\n` のまま）:

```text
face=1  0x8dccb 16 Accords of Madness, v. VI
        <font face=1><br>\r\n<br><br>Sixteen Accords of Madness<br> Volu
face=1  0x82099 Traelius' Journal
        <font face=1>\r\n4th Mid Year, Morndas<BR>\r\n____________________
face=2  0xc810e Test Fonts
        <FONT face=2>\r\n~!@#$%^&*()_+\r\n`1234567890-=\r\n[]{}\|:;"'<>,.?/
face=2  0xc5252 TEST BOOK
        <font face=2>font test ABCDEFGHIJKLMNOPQRSTUVWXYZ abcdefghijkl
face=3  0x820aa Gyub, Lord of the Pit
        <font face=3>\r\n<DIV align="left">[Kneel, face forward and rais
face=3  0x22b05 Mythic Dawn Commentaries 2
        <font face=3>\r\n<FONT color="753B21"\r\n<DIV align="center">COMME
face=4  0xc7b33 Bible of the Deep Ones
        <font face=4>\r\n<br>\r\n  so cxiumonataj kunvenauw, sed nature an
face=4  0x624d2 crumpled piece of paper
        <font face=4>Worm of Death Take Vangaril<br>\x00
face=5  0x93f39 Reptilian Appetite Conditioning
        <font face=5>\r\nExperiment Setup and Hypothesis<br>\r\nReptilian
face=5  0x8f7bb Faded Note
        <FONT face=5>I don't think I'll live much longer. My wine supp
```

- `color=` は存在する（DESC 内に `color=` を含む BOOK は 4 件: 0x88936 / 0x22b05 / 0x3968 / 0x1db36）。すべて `<font face=N>` とは別タグの `<FONT color="RRGGBB">` で、face と同時指定は無い。値の例: `FFFFFF`（0x88936）、`753B21`（0x22b05、0x1db36 は `\x94 753B21 \x94` と cp1252 の曲引用符）、`9E0707`（0x3968）。
- `align=` がタグ内に現れる 2 件（0x22b05 / 0x1db36）は、`<FONT color="753B21"` が `>` を伴わず改行し、直後の `<DIV align="center">` を正規表現が同一タグとして飲み込んだもの。`align` は font タグの属性ではない（原文で確認）。
- 開閉バランス: 開始 `531` / 終了 `44`（差分 `487`）。開始と終了が同数のレコードは `23`、不一致は `409`（うち終了が開始を上回るレコードは `0`）。不一致レコードはすべて「開始のみで閉じていない」側。
- 複数 `<font` を持つ BOOK は `28` 件。最大は 0x820aa（開始 15・終了 0）、0xc810e（開始 12・終了 12 で均衡）、0xc5252（開始 5・終了 0）、0x624dc（開始 3・終了 0）、0xc7b33（開始 3・終了 1）、0xc4a29 / 0x624d2 / 0x18d25d（各開始 2・終了 0）。
- SCRL: ファイル全体の生バイトで `b'SCRL'` の出現回数は `0`。GRUP ラベルに SCRL は無い。SC 系 4 バイトタグは `SCPT` 2393 / `MISC` 407 / `LSCR` 337 のみ。
- scroll 系アイテムは BOOK レコードとして存在する（FULL に `Scroll` を含む BOOK 8 件: 0x820b8 / 0x820ae / 0xcd31e / 0xca120 / 0x94085 / 0x6bfac / 0x22db0 / 0x1f13e。いずれも DATA flags = 1）。BOOK 全体の DATA flags 分布は `0:280 / 1:598 / 2:1 / 3:8`。flags bit0 の意味は未確認（下記）。

## 判定

- 条件1「BOOK 887 件の `<font` 出現数と face 分布」: PASS。887 件・531 開始タグ・分布は上表。
- 条件2「SCRL の件数と DESC 使用」: PASS（結果は 0）。SCRL レコードはこの ESM に存在しない。DESC 走査対象ゼロ。
- 条件3「face 1..5 の件数と代表例 2 件ずつ」: PASS。上表＋代表例 10 件。
- 条件4「face 以外の属性の有無」: PASS。`color=` あり（9 件、face と非併記）。`fact=` 1 件（綴り誤り）。`align=` は後続 DIV タグの巻き込みで font の属性ではない。
- 条件5「`</font>` の開閉バランス」: PASS。開始 531 / 終了 44 / 不一致レコード 409（終了過多 0）。
- 条件6「負の対照」: **FAIL（要求された形では成立しない）**。SCRL DESC が 1 件も存在しないため「既知の非空 SCRL DESC」を出せない。SCRL 0 件がパーサ取りこぼしでない根拠: (a) ファイル全体で `b'SCRL'` の生バイト出現が 0、(b) `walk` がファイル末尾 `277504985` まで消費、(c) BOOK 887 件が期待値と一致、(d) 文字列サブレコードが正しく復号（`16 Accords of Madness, v. VI` 等）。
- 条件6の代替対照: PASS。BOOK 側で非空 DESC の復号を確認（0x8dccb: 3173 B、0x93f39: 922 B、0xc810e: 6060 B）。希少値の検出力も確認（face=2 は 5 件のみだが検出できた）。よって face 各値の 0 件ではない件数は、パーサ漏れではない。

## 未確認

- BOOK の DATA flags bit0（`0x01`、598 件）の意味。scroll 名の BOOK 8 件がすべて flags=1 なのは観測事実だが、「scroll フラグ」という仕様上の断定はしていない（仕様書未照合）。
- face 値とフォント実体（`fonts/` のどの TTF/OTF に何番が割当たるか）。本走査は ESM 内のタグ文字列のみ。
- 0x88936 の `<FONT color=FFFFFF>` が本文で実際に何色として描画されるか（`FFFFFF` は白。黒背景で不可視になる可能性は描画側の話で未検証）。
- `\x94` を含む色値（0x1db36）の解釈。cp1252 の曲引用符と読めるが、エンジンがどう扱うかは未確認。
- SCRL が他ファイル（DLC の .esp 等）に存在するか。本走査は Oblivion.esm のみ。

## 次

- 本文レンダラ側の `<font face=N>` 対応表を作る際は、実出現は 1・2・3・4・5 の 5 値のみ（0 や 6 以上は 0 件）であることを前提にしてよい。
- `</font>` 終了タグは 44 件しかないため、終了タグ前提のパーサは 487 個の未閉じ開始タグで破綻する。スコープは「次の `<font` か本文末まで」で閉じる実装が必要。
- `<font fact=5>`（0x624dc）は `face` の綴り誤りとして扱うか、無視するかの裁定が要る（ゲーム側の実挙動は未確認）。
- `<FONT color=...>` は face と独立に出現するため、色指定は font タグとは別系統として扱う。
