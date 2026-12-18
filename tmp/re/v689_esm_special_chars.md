id: v689
title: v689 裁定書 — ESM RACE 説明文字列の `~` と改行（#218）
claim: 判定語彙: [確定(命令)] / [部分確定] / [未確定]。「知り方」は散文にのみ記す。
status: confirmed
kind: 裁定
targets: 0x000019, 0x0191C1, 0x023FE9, 0x20409, 0x000D43, 0x0223C8, 0x21FCF, 0x2334F, 0x01208E, 0x01208F, 0x0224FC, 0x0224FD
evidence: 確定(命令), 確定(データ), 部分確定, 未確定
created: 2026-12-04
split: none
claims:
  - {target: 0x000019, status: hypothesis, text: "- `RACE.FULL subrecords=14`（**15 レコード中 1 件だけ FULL を持たない**。該当 = `0x000019` VampireRace。`v689_02.stdout.txt` の tags に `FULL` が無い）。"}
  - {target: 0x7E, status: hypothesis, text: "### 2. `~`（0x7E）は DESC / FULL に **0 件**"}
  - {target: 0x7E, status: hypothesis, text: "containing '~' (0x7E)=0"}
  - {target: 0x0A, status: hypothesis, text: "containing LF (0x0A)=2"}
  - {target: 0x0D, status: hypothesis, text: "containing CR (0x0D)=2"}
  - {target: 0x01208F, status: hypothesis, text: "0x01208F b'FGGS' suboff=0x653 ...  0x01208E b'FGGS' suboff=0x669 ..."}
  - {target: 0x038010, status: hypothesis, text: "0x038010 b'FGTS' suboff=0x730 ...  0x0224FD b'FGGS' suboff=0x709 ..."}
  - {target: 0x0224FC, status: hypothesis, text: "0x0224FC b'FGTS' suboff=0x88C ...  0x0191C1 b'FGGS' suboff=0x7CA ..."}
  - {target: 0x000D43, status: hypothesis, text: "0x000D43 b'FGGS' suboff=0x74D ...  0x000D43 b'FGGA' suboff=0x81B ..."}
  - {target: 0x0A, status: hypothesis, text: "### 3. 改行（0x0A / 0x0D）は DESC の **2 件**、いずれも**末尾 CRLF**"}
  - {target: 0x023FE9, status: hypothesis, text: "DESC race=Argonian  form=0x023FE9 recoff=0x20409 suboff=0x24 nlidx=190 ctx=b're good at picking locks.\\r\\n'"}
  - {target: 0x0191C1, status: hypothesis, text: "DESC race=DarkElf   form=0x0191C1 recoff=0x2334F suboff=0x23 nlidx=237 ctx=b' ancestral ghost for aid.\\r\\n'"}
  - {target: 0x20409, status: hypothesis, text: "Argonian recoff=0x20409 payload=b'...good at picking locks.\\r\\n\\x00'"}
  - {target: 0x2334F, status: hypothesis, text: "DarkElf recoff=0x2334F payload=b'...summon an ancestral ghost for aid.\\r\\n\\x00'"}
  - {target: 0x0223C8, status: hypothesis, text: "len=  247 raw=  248 DESC race=WoodElf  form=0x0223C8 recoff=0x21FCF suboff=0x23"}
  - {target: 0x0191C1, status: hypothesis, text: "len=  239 raw=  240 DESC race=DarkElf  form=0x0191C1 recoff=0x2334F suboff=0x23"}
  - {target: 0x0191C0, status: hypothesis, text: "len=  220 raw=  221 DESC race=Orc      form=0x0191C0 recoff=0x23D49 suboff=0x1A"}
  - {target: 0x000907, status: hypothesis, text: "len=  212 raw=  213 DESC race=Imperial form=0x000907 recoff=0x259BF suboff=0x24"}
  - {target: 0x019204, status: hypothesis, text: "len=  210 raw=  211 DESC race=HighElf  form=0x019204 recoff=0x24674 suboff=0x23"}
  - {target: 0x000D43, status: hypothesis, text: "len=  208 raw=  209 DESC race=Redguard form=0x000D43 recoff=0x25042 suboff=0x24"}
  - {target: 0x0223C7, status: hypothesis, text: "len=  200 raw=  201 DESC race=Khajiit  form=0x0223C7 recoff=0x2297C suboff=0x22"}
  - {target: 0x0224FC, status: hypothesis, text: "len=  197 raw=  198 DESC race=Breton   form=0x0224FC recoff=0x2165F suboff=0x20"}
  - {target: 0x023FE9, status: hypothesis, text: "len=  192 raw=  193 DESC race=Argonian form=0x023FE9 recoff=0x20409 suboff=0x24"}
  - {target: 0x0224FD, status: hypothesis, text: "len=  160 raw=  161 DESC race=Nord     form=0x0224FD recoff=0x20D26 suboff=0x1C"}
  - {target: 0x0223C8, status: hypothesis, text: "- **最長 = WoodElf DESC の 247 文字**（raw 248 = 末尾 NUL 含む）。`WoodElf form=0x0223C8 recoff=0x21FCF suboff=0x23`。"}
  - {target: 0x000019, status: hypothesis, text: "| 0x000019 | VampireRace | 0x1F402 | 0x18 |"}
  - {target: 0x01208E, status: hypothesis, text: "| 0x01208E | DarkSeducer | 0x1EB69 | 0x2B |"}
  - {target: 0x01208F, status: hypothesis, text: "| 0x01208F | GoldenSaint | 0x1E2E6 | 0x2B |"}
  - {target: 0x038010, status: hypothesis, text: "| 0x038010 | Dremora | 0x1FBF5 | 0x22 |"}
  - {target: 0x05308E, status: hypothesis, text: "| 0x05308E | Sheogorath | 0x1DADB | 0x28 |"}
  - {target: 0x000019, status: hypothesis, text: "- FULL を持たないのは `0x000019` VampireRace の 1 件（この RACE は DESC も空）。"}
  - {target: 0x000019, status: hypothesis, text: "| FULL サブレコード数 | **14**（`0x000019` VampireRace が欠落） | `RACE.FULL subrecords=14`、`v689_02` tags | [確定(データ)] |"}
  - {target: 0x023FE9, status: hypothesis, text: "| DESC/FULL に改行はあるか | **DESC の 2 件のみ**（Argonian `0x023FE9`、DarkElf `0x0191C1`）。**いずれも末尾 CRLF**（`len-2`,`len-1`）。**内部改行なし**。FULL は 0 件 | §3 | [確定(データ)] |"}
  - {target: 0x0223C8, status: hypothesis, text: "| 最長文字列 | **WoodElf DESC 247 文字**（`0x0223C8` recoff=`0x21FCF` suboff=`0x23`） | §4 | [確定(データ)] |"}
  - {target: 0x05308E, status: hypothesis, text: "- `FULL race=Sheogorath form=0x05308E recoff=0x1DADB suboff=0x17 len=10 head=b'Sheogorath'`"}
  - {target: 0x023FE9, status: hypothesis, text: "- `DESC race=Argonian form=0x023FE9 recoff=0x20409 suboff=0x24 len=192 head=b'This reptilian race, well-suited for the treacherous swamps '`"}
  - {target: 0x0C810E, status: hypothesis, text: "~ 0x0C810E b'<FONT face=1>\\r\\n~!@#$%^&*()_+\\r\\n`1234567890-=\\r\\n[]{}\\\\|:;\"\\'<>,.?/\\r\\n ...'"}
  - {target: 0x093F39, status: hypothesis, text: "nl 0x093F39 b'<font face=5>\\r\\nExperiment Setup and Hypothesis<br>\\r\\nReptilia'"}
  - {target: 0x0C810E, status: hypothesis, text: "- BOOK.DESC 887 件のうち **`~` = 1 件**（`0x0C810E` = キーボード配列の見本ページ。`~!@#$%^&*()_+` を文字通り列挙）、**改行 = 505 件**（`<br>` や `\\r\\n` を含む長文）。"}
  - {target: 0x0a, status: hypothesis, text: "- **U-2. 末尾 CRLF の描画効果**: 2 件の DESC が末尾 `\\r\\n` を持つ。v679 の折返し本体は改行文字 `0x0a` を `params+0x1c` で判定する（`0x575eef`）が、`0x0d`（CR）の扱い（スキップ/描画/折返し）は本走査では未確認。`\\r\\n` が「1 行送り」になるか「CR がそのまま描画されるか」は未確定。`[未確定]`"}
  - {target: 0xFD4, status: hypothesis, text: "- **U-3. DESC の font / wrapwidth**: RACE DESC が表示される tile の `wrapwidth`（0xFD4）・font（0xFD3）の実行値は、RACE 用 menu XML 側で確認していない（本裁定は race_name の 425 を流用した px 概算）。`[未確定]`"}
値表: claims.tsv#38196-38236, targets.tsv

# v689 裁定書 — ESM RACE 説明文字列の `~` と改行（#218）

- 依頼: `#218`。v679 で `~` は `"-\n"`（ソフトハイフン、非描画）と判明。**実データ（`Oblivion.esm` の RACE DESC/FULL）に `~`・埋め込み改行が存在するか**を計数する。
- 対象: `/mnt/d/re/Oblivion.esm`（`ls -la` = `277504985` bytes。git 管理外。既存 `probe_race_counts.py` と同じ 20 B レコードヘッダ＋20 B GRUP ヘッダ＋6 B サブレコードヘッダの枠組みで読む。**読み取りのみ**）。
- 手段: WSL `python3`（capstone 不要）。ESM を全走査。
- 成果物（script / 出力。`%TEMP%` 不使用、`D:\re\out\` 相当 = `/mnt/d/re/out/`）:

| script | 出力 | 内容 |
|---|---|---|
| `/mnt/d/re/v689_esm_special.py` | `/mnt/d/re/out/v689_01.stdout.txt` / `v689_01.txt` | RACE の FULL/DESC 抽出・`~`・改行・長さ・px 概算・陰性対照 |
| `/mnt/d/re/v689_probe2.py` | `/mnt/d/re/out/v689_02.stdout.txt` | RACE 全サブレコードの `~`、BOOK.DESC 参考計数、空 DESC の同定 |

- 判定語彙: `[確定(命令)]` / `[部分確定]` / `[未確定]`。「知り方」は散文にのみ記す。
- オフセット表記: `recoff` = レコード先頭のファイルオフセット、`suboff` = レコード payload（`recoff+20`）からの相対オフセット。**絶対位置 = `recoff + 20 + suboff`**。RACE は全 15 件とも非圧縮（`RACE compressed records=0`）。

---

## 事実

### 1. 実在確認と件数（実行出力の引用）

```
$ ls -la /mnt/d/re/Oblivion.esm
777  /mnt/d/re/Oblivion.esm  264.6M        # 実体 277504985 bytes（下記）

$ cd /mnt/d/re && python3 v689_esm_special.py
file=/mnt/d/re/Oblivion.esm bytes=277504985
RACE records=15
RACE.FULL subrecords=14  RACE.DESC subrecords=15
RACE compressed records=0
BOOK.DESC subrecords (reference)=887
```

- `RACE records=15`（v210 の RACE 一覧 15 件と一致）。
- `RACE.FULL subrecords=14`（**15 レコード中 1 件だけ FULL を持たない**。該当 = `0x000019` VampireRace。`v689_02.stdout.txt` の tags に `FULL` が無い）。
- `RACE.DESC subrecords=15`（全レコードに DESC サブレコードが存在）。
- `RACE compressed records=0`（全 15 件が非圧縮。`suboff` が payload 相対で読める根拠）。

### 2. `~`（0x7E）は DESC / FULL に **0 件**

```
=== string-level tallies (n=29) ===
empty (len==0 after trailing-NUL strip)=5
containing '~' (0x7E)=0
containing LF (0x0A)=2
containing CR (0x0D)=2
containing CR or LF=2
  FULL: n=14 empty=0 tilde=0 crlf=0
  DESC: n=15 empty=5 tilde=0 crlf=2
```

- 文字列は「FULL 14 件＋DESC 15 件 = 29 件」。末尾 NUL を除いた本体で計数。
- **DESC/FULL に `~` は 1 件も無い**（`tilde=0`）。
- 一方、**RACE レコード全体をタグ無差別に走査すると `~` は 8 件出る**（`v689_02.stdout.txt`）:

```
=== '~' in ANY RACE subrecord ===
count=8
  0x01208F b'FGGS' suboff=0x653 ...  0x01208E b'FGGS' suboff=0x669 ...
  0x038010 b'FGTS' suboff=0x730 ...  0x0224FD b'FGGS' suboff=0x709 ...
  0x0224FC b'FGTS' suboff=0x88C ...  0x0191C1 b'FGGS' suboff=0x7CA ...
  0x000D43 b'FGGS' suboff=0x74D ...  0x000D43 b'FGGA' suboff=0x81B ...
```

- 8 件は**すべて `FGGS`/`FGTS`/`FGGA`**（顔形状モーフの float バイナリ）で、`~` byte は float データの一部。**テキスト（DESC/FULL）ではない**。

### 3. 改行（0x0A / 0x0D）は DESC の **2 件**、いずれも**末尾 CRLF**

- LF=2、CR=2。同一の 2 文字列（`crlf=2`）。`v689_01.stdout.txt` の代表例:

```
  DESC race=Argonian  form=0x023FE9 recoff=0x20409 suboff=0x24 nlidx=190 ctx=b're good at picking locks.\r\n'
  DESC race=DarkElf   form=0x0191C1 recoff=0x2334F suboff=0x23 nlidx=237 ctx=b' ancestral ghost for aid.\r\n'
```

- 生 payload を直接確認（`CR positions`/`LF positions`。実行出力）:

```
Argonian recoff=0x20409 payload=b'...good at picking locks.\r\n\x00'
   len(strip NUL)=192  CR positions=[190]  LF positions=[191]  ends_with_CRLF=True
DarkElf recoff=0x2334F payload=b'...summon an ancestral ghost for aid.\r\n\x00'
   len(strip NUL)=239  CR positions=[237]  LF positions=[238]  ends_with_CRLF=True
```

- → **両者とも CR/LF は文字列の末尾 2 バイト**（`len-2`, `len-1`）。**内部改行は無い**。
- → 残り 8 件の非空 DESC と FULL 14 件は改行なし。**DESC の改行は「あっても末尾の CRLF」で、DESC/FULL に内部改行（段落区切り）は存在しない**。

### 4. 最長と長さ分布

```
=== longest strings (top 15) ===
  len=  247 raw=  248 DESC race=WoodElf  form=0x0223C8 recoff=0x21FCF suboff=0x23
  len=  239 raw=  240 DESC race=DarkElf  form=0x0191C1 recoff=0x2334F suboff=0x23
  len=  220 raw=  221 DESC race=Orc      form=0x0191C0 recoff=0x23D49 suboff=0x1A
  len=  212 raw=  213 DESC race=Imperial form=0x000907 recoff=0x259BF suboff=0x24
  len=  210 raw=  211 DESC race=HighElf  form=0x019204 recoff=0x24674 suboff=0x23
  len=  208 raw=  209 DESC race=Redguard form=0x000D43 recoff=0x25042 suboff=0x24
  len=  200 raw=  201 DESC race=Khajiit  form=0x0223C7 recoff=0x2297C suboff=0x22
  len=  197 raw=  198 DESC race=Breton   form=0x0224FC recoff=0x2165F suboff=0x20
  len=  192 raw=  193 DESC race=Argonian form=0x023FE9 recoff=0x20409 suboff=0x24
  len=  160 raw=  161 DESC race=Nord     form=0x0224FD recoff=0x20D26 suboff=0x1C
  len=   12 raw=   13 FULL race=GoldenSaint ...        # 以降は FULL（最大 12 文字）
```

- **最長 = WoodElf DESC の 247 文字**（raw 248 = 末尾 NUL 含む）。`WoodElf form=0x0223C8 recoff=0x21FCF suboff=0x23`。
- 非空 DESC は 10 件。長さは `160 .. 247` の範囲。FULL は `3 .. 12`（最大 = "Golden Saint"/"Dark Seducer" の 12）。
- 長さバケットは全 24 非空が `[0,256)` に収まる（`length buckets: [0,256): 24`）。

### 5. 425 px 超え

- 換算: **折返し閾値 = 425 px**（`params+8 = wrapwidth`、v667/v679）。真のグリフ送り幅は `.fnt` グリフ表（advance = `(u1-u0)*512`、RE v368）にあるが、**抽出済み `/mnt/d/re/fnt/*.fnt` は 0 B** で使えない。ゆえに **`px/char`（1 文字当たりの平均送り）を仮定**して概算する（下記で感度も示す）。
- 概算（`v689_01.stdout.txt`）:

```
=== px estimate (wrap threshold = 425 px, width = chars * 8.0 px/char) ===
   6.0 px/char -> chars>70.8 -> over-425px count=10 (of 24 non-empty)
   8.0 px/char -> chars>53.1 -> over-425px count=10 (of 24 non-empty)
  10.0 px/char -> chars>42.5 -> over-425px count=10 (of 24 non-empty)
  12.0 px/char -> chars>35.4 -> over-425px count=10 (of 24 non-empty)
```

- **425 px を超える文字列 = 10 件**（= 非空 DESC 全部）。FULL（最大 12 文字）は該当セルなし。
- 仮定に依存しない（python 検算。実行出力）:

```
min non-empty DESC len = 160
425/min = 2.6562 px/char
  px/char= 4 -> shortest DESC = 640 px (> 425)
  px/char= 6 -> shortest DESC = 960 px (> 425)
  px/char= 8 -> shortest DESC = 1280 px (> 425)
  px/char=10 -> shortest DESC = 1600 px (> 425)
  px/char=12 -> shortest DESC = 1920 px (> 425)
longest DESC 247 * 8 = 1976 px
```

- → **最短の非空 DESC（160 文字）でも `px/char ≥ 2.66` で 425 px を超える**。実際のフォント送りは 4 px/char 以上なので、**「425 px 超え = 10 件（非空 DESC 全部）」は換算の仮定に依らず成立**する。

### 6. RACE 総数・空 DESC

```
=== RACE level ===
RACE total=15
RACE with any DESC=15 ; RACE.DESC empty=5 ; RACE with any FULL=14
races with NO DESC subrecord at all=0
```

- **RACE 総数 = 15**。
- **DESC が空（末尾 NUL を除いて長さ 0）の RACE = 5 件**。DESC サブレコード自体が欠落した RACE は 0。
- 空 DESC の 5 件（`v689_02.stdout.txt` の `emptyDESC_offs`）:

| formID | EDID | recoff | DESC suboff |
|---|---|---|---|
| 0x000019 | VampireRace | 0x1F402 | 0x18 |
| 0x01208E | DarkSeducer | 0x1EB69 | 0x2B |
| 0x01208F | GoldenSaint | 0x1E2E6 | 0x2B |
| 0x038010 | Dremora | 0x1FBF5 | 0x22 |
| 0x05308E | Sheogorath | 0x1DADB | 0x28 |

- FULL を持たないのは `0x000019` VampireRace の 1 件（この RACE は DESC も空）。

---

## 判定

| 問い | 答え | 出典 | ラベル |
|---|---|---|---|
| RACE レコード総数 | **15** | `v689_01.stdout.txt` `RACE records=15` | [確定(データ)] |
| DESC サブレコード数 / 空 DESC | **15 / 5** | `RACE.DESC subrecords=15`、`RACE.DESC empty=5` | [確定(データ)] |
| FULL サブレコード数 | **14**（`0x000019` VampireRace が欠落） | `RACE.FULL subrecords=14`、`v689_02` tags | [確定(データ)] |
| DESC/FULL に `~` はあるか | **0 件**。`~` byte は RACE 全体では 8 件あるが、**すべて `FGGS`/`FGTS`/`FGGA` の float バイナリ**でテキストではない | §2 | [確定(データ)] |
| DESC/FULL に改行はあるか | **DESC の 2 件のみ**（Argonian `0x023FE9`、DarkElf `0x0191C1`）。**いずれも末尾 CRLF**（`len-2`,`len-1`）。**内部改行なし**。FULL は 0 件 | §3 | [確定(データ)] |
| 最長文字列 | **WoodElf DESC 247 文字**（`0x0223C8` recoff=`0x21FCF` suboff=`0x23`） | §4 | [確定(データ)] |
| 425 px 超えの件数 | **10 件**（= 非空 DESC 全部）。換算は `px/char` 仮定に依らず成立（最短 160 文字） | §5 | [確定(データ)＋概算] |

- **#218 への含意**: v679 の「`~` → `"-\n"`（非描画ソフトハイフン）」は**vanilla RACE DESC/FULL では一度も発火しない**（`~` が 0 件）。同様に、**DESC の段落区切りに内部改行は使われていない**（末尾 CRLF が 2 件だけ）。したがってポートで race 説明文を折り返すとき、入力に `~`・内部改行が来ることは vanilla データではない前提でよい。ただし末尾 CRLF が 2 件だけ存在するため、**末尾の CR/LF の扱い（無視 or 1 行送り）は決めておく必要がある**（DESC が空の 5 件は長さ 0 で、折り返し経路に入る前に空判定が必要）。

---

## 陰性対照

- **A. `~` を含まない同一クラスの文字列**（§2 の陽性が 0 件なので、全件が陰性）。代表（`v689_01.stdout.txt`）:
  - `FULL race=Sheogorath form=0x05308E recoff=0x1DADB suboff=0x17 len=10 head=b'Sheogorath'`
  - `DESC race=Argonian form=0x023FE9 recoff=0x20409 suboff=0x24 len=192 head=b'This reptilian race, well-suited for the treacherous swamps '`
  - 計: `total WITHOUT '~' = 29 ; WITH '~' = 0 ; empty = 5`（DESC/FULL の全 29 件が `~` 無し）。
- **B. 空文字列の件数 = 5**（すべて RACE.DESC。§6 の表。`FULL` に空は無い: `FULL: ... empty=0`）。FULL/DESC をタグ無差別に数えると「空」を「0 文字の正当な文字列」として拾ってしまうため、タグ別に分けた。`DESC` の空 5 件は非可玩テンプレート種（VampireRace/Dremora/Sheogorath/GoldenSaint/DarkSeducer）。
- **C. 走査対象を変えると `~` の計数が変わること（勘定の反証）**: DESC/FULL のみでは `~`=0 だが、RACE 全サブレコードでは `~`=8（§2）。差は `FGGS`/`FGTS`/`FGGA` の float バイナリ。→ **「RACE に `~` がある」はタグを限定しないと誤る**。テキスト限定の計数が正しい。
- **D. BOOK.DESC（参考）で `~`・改行が実在すること（計器が 0 を返すだけの計器でないことの確認）**: `v689_02.stdout.txt`:

```
=== BOOK.DESC reference (~ / newline) ===
BOOK.DESC count=887 ; with '~'=1 ; with newline=505
  ~ 0x0C810E b'<FONT face=1>\r\n~!@#$%^&*()_+\r\n`1234567890-=\r\n[]{}\\|:;"\'<>,.?/\r\n ...'
  nl 0x093F39 b'<font face=5>\r\nExperiment Setup and Hypothesis<br>\r\nReptilia'
```

  - BOOK.DESC 887 件のうち **`~` = 1 件**（`0x0C810E` = キーボード配列の見本ページ。`~!@#$%^&*()_+` を文字通り列挙）、**改行 = 505 件**（`<br>` や `\r\n` を含む長文）。
  - → 同じ走査計器が別クラス（BOOK）では `~` と改行を検出できる。**RACE DESC/FULL の「`~`=0」は計器の不感ではなく、データに無いことによる**。

---

## 未確定

- **U-1. 425 px 換算の真値**: 真のグリフ送り幅は `.fnt` の `advance=(u1-u0)*512`（RE v368）にあるが、`/mnt/d/re/fnt/*.fnt` が 0 B のため実測換算できない。本裁定の px は `px/char` 仮定（既定 8.0）による。ただし「425 px 超え = 10 件」は最短 160 文字から仮定に依らず成立（§5）。`[部分確定]`
- **U-2. 末尾 CRLF の描画効果**: 2 件の DESC が末尾 `\r\n` を持つ。v679 の折返し本体は改行文字 `0x0a` を `params+0x1c` で判定する（`0x575eef`）が、`0x0d`（CR）の扱い（スキップ/描画/折返し）は本走査では未確認。`\r\n` が「1 行送り」になるか「CR がそのまま描画されるか」は未確定。`[未確定]`
- **U-3. DESC の font / wrapwidth**: RACE DESC が表示される tile の `wrapwidth`（0xFD4）・font（0xFD3）の実行値は、RACE 用 menu XML 側で確認していない（本裁定は race_name の 425 を流用した px 概算）。`[未確定]`

---

## 来歴

- 2026-12-04: v689 として新規作成（`#218`）。`/mnt/d/re/Oblivion.esm`（277504985 bytes）を読み取りのみで全走査し、RACE 15 レコードの FULL 14 / DESC 15 を抽出。DESC/FULL に `~` は 0 件、改行は DESC 2 件（いずれも末尾 CRLF）、最長 = WoodElf DESC 247 文字、非空 DESC は 425 px 超え（換算の仮定に依らず 10 件）、DESC 空 = 5 件を計数。RACE 全体で `~` 8 件は `FGGS`/`FGTS`/`FGGA` の float バイナリでありテキストではないことを陰性対照で示した。BOOK.DESC（887 件中 `~`=1・改行=505）で計器の感度を確認。scripts = `/mnt/d/re/v689_esm_special.py`・`/mnt/d/re/v689_probe2.py`、出力 = `/mnt/d/re/out/v689_01.stdout.txt`・`v689_02.stdout.txt`・`v689_01.txt`（すべて `EXIT=0`、`%TEMP%` 不使用）。`app/` `rust/` `tools/` は不接触、既存ファイルは上書きせず新規作成。
