id: v900
title: 長時間ランブック: book パイロット完遂と評価器の配線判断
claim: book reader のページ分割を原作準拠にし、XML 評価器を live 配線できるかを実測で判定する。
status: confirmed
kind: 確定
targets: 0xC7B33, 0x1200, 0x8209A, 0x38B2F, 0xFEF, 0x5772A0, 0x577c10, 0x578538, 0x57d7a0, 0x592390, 0x5928E5, 0x5928FE
evidence: 本文参照
created: 2026-12-13
split: none
claims:
  - {target: -, status: hypothesis, text: "- エミュレータ `emulator-5554`（`-s` 必須、`wm size 1920x1200` 固定、density 240）"}
  - {target: -, status: hypothesis, text: "1. `261.2.6`: `0xE0`/`0xE4` を exe 全体で検索。読み出しの有無で「IMG は幅を持つか」を確定。"}
  - {target: -, status: hypothesis, text: "`0x577060` の引数も確認。"}
  - {target: -, status: hypothesis, text: "2. `261.2.1`: 縦上限の供給元（`[esp+0x2c]` の trait、`0x57d7a0` の既定）。"}
  - {target: -, status: hypothesis, text: "3. `261.2.2`: `0x577c10` の丸め（ceil / floor）。"}
  - {target: -, status: hypothesis, text: "4. 全グリフで `f12`→`+0x24` 移動が走るか（前進式の読み方）。"}
  - {target: -, status: hypothesis, text: "1. 縦上限を実装。`pagecount`(`0xFEF`) を行数から算出し、`<copy trait=\"pagecount\">` に載せる。"}
  - {target: -, status: hypothesis, text: "- **0.1 (261.2.6) 完了**: `0x577c10..0x579000` に `0xE0/0xE4` の読みは 0 件。WIDTH/HEIGHT は"}
  - {target: -, status: hypothesis, text: "`0x57834B/0x57837C` で parse されるが、その後読まれない。**行幅には入らない（描画のみ）**。"}
  - {target: -, status: hypothesis, text: "- **0.4 (f12 の範囲)**: `0x574784` はループ `0x5745AA..0x57477E` の**外**で 1 回。"}
  - {target: -, status: hypothesis, text: "移動は space record（`0x828+0x30 → +0x24`）だけで、他グリフの `+0x30` は残る。"}
  - {target: -, status: hypothesis, text: "- **0.2 (261.2.1)**: `0x57D7A0` は `w/h` 比 × **double 1000.0**（`0xA68D70` の 8 バイトが"}
  - {target: -, status: hypothesis, text: "`0x408E0000_00000000` = 1000.0、`fmull` は m64）。NaN のとき `0xA688A8=1280`（設計幅）。"}
  - {target: -, status: hypothesis, text: "0x57D7F0 は逆比で、NaN のとき 960。**これは scale/aspect の既定で、縦上限そのものではない**。"}
  - {target: -, status: hypothesis, text: "縦上限の `[esp+0x2c]` は未特定（0x578960 の 0x2c は string オブジェクトで別物）。"}
  - {target: -, status: hypothesis, text: "- **0.3 (261.2.2)**: pagecount は `0x5928E5` で `fildl 0x98(%esp)` → `SetFloat(tile, 0xFEF)`。"}
  - {target: -, status: hypothesis, text: "`0x98` の算出元（丸め）は未特定。"}
  - {target: -, status: hypothesis, text: "- **0.5 結果（2/3、FAIL 1）**: 0x43F76 162/162、0x185934 54/54 は一致。"}
  - {target: -, status: hypothesis, text: "0xC7B33 は実測 1067/29、oracle 1069/31。アプリは English（翻訳ではない）。"}
  - {target: -, status: hypothesis, text: "1. `0.2`: `[esp+0x2c]` がどの関数の引数か（book menu text の縦上限）を特定。"}
  - {target: -, status: hypothesis, text: "2. `0.3`: `0x98(%esp)` の書き込み元と丸め命令。"}
  - {target: -, status: hypothesis, text: "- font table `0xB12E1C`: `[Kingthings_Regular, Kingthings_Shadowed, Tahoma, Daedric, Handwritten]`。"}
  - {target: -, status: hypothesis, text: "- 0xC7B33 の 1067/1069 は本文（raw/strip）の別問題。diag log は未コミット。"}
  - {target: -, status: hypothesis, text: "- **onlyifnot は NOT ノード**（0x58A89C が 0xA6A5F8 を token 0x7E6 に登録、onlyif=0x7E5）。"}
  - {target: -, status: hypothesis, text: "0xA379B4 を 0.0 と誤記（実値 2.0）。4 冊の 770 再測は不要。"}
  - {target: -, status: hypothesis, text: "10 冊 `000AA07E 00003AA3 000228F1 0003D06B 00024596 000C4A2B 00072296 00022B05 0002A577 00038B2F`、"}
  - {target: -, status: hypothesis, text: "Scroll 5 冊 `0003001B 00066D69 000982EF 0006BD47 0001C162`（`tmp/re/v880_*`）。"}
  - {target: -, status: hypothesis, text: "- 再測: 19 + AG 15 = 34 冊 + 0xC7B33 diag。"}
  - {target: -, status: hypothesis, text: "Tahoma 18px/em22）。原寸は fontScale=1.0（virtual）。実機 screen=1920x1200、"}
  - {target: -, status: hypothesis, text: "- **Alyssa 0x8209A**: ESM に DESC 2950 B（ASCII、`<font face=5>\\r\\n...`）、"}
  - {target: -, status: hypothesis, text: "- **user8** は #268 で起票（#263 は既存の別チケット）。0x599AD0 set、"}
  - {target: -, status: hypothesis, text: "0x5A3DFC / 0x5A4084 使用、0x58AD5E は名前登録。"}
  - {target: -, status: hypothesis, text: "- **Alyssa**: run B で `bookdesc 0x8209A edid=XPDireWarrenJournal02 full=16 desc=2949"}
  - {target: -, status: hypothesis, text: "- **AJ**: 縦上限は `[esp+0x2c]`=`wraplimit`(0xFD5)→`height`(0xFCA)、book は **680**。"}
  - {target: -, status: hypothesis, text: "`[esp+0x1c]` は横。既定は W/H×**960.0**。`user7` は 0x592390 の入力に無い。"}
  - {target: -, status: hypothesis, text: "## 2026-12-13 — 0xC7B33 の 2 文字差は oracle のバグ"}
  - {target: -, status: hypothesis, text: "- 修正: `oracle_wrap.strip_markup` を `append(\"\\n\")` 2 回に。0xC7B33 は oracle も 1067。"}
  - {target: -, status: hypothesis, text: "- 影響: `<p>` の直後に `<hr>` がある本（0xC7B33 等）だけ行数が 2 文字分変わる。"}
  - {target: -, status: hypothesis, text: "## 2026-12-13 — 35 冊 緑（commit 85c15ce2）"}
  - {target: -, status: hypothesis, text: "- 0x8209A 2743 chars / 134 行（Alyssa）。0xC7B33 は oracle 修正で 1067 一致。"}
  - {target: -, status: hypothesis, text: "- `0x592390` は TileText の仮想関数。pagecount は **`NiTList<TextPage*>` の m_uiCount**"}
  - {target: -, status: hypothesis, text: "（`0x577BF3 addl $1,0xc(%esi)` でページ追加ごとに +1）。"}
  - {target: -, status: hypothesis, text: "- `[esp+0x98]` の書き手は 2 個だけ（`0x5927CF` の 0 初期化と `0x578881` のコピー）。"}
  - {target: -, status: hypothesis, text: "- 訂正: 「`0x5928FE` の fildl」は誤り。fildl は `0x5928E5`、`0x5928FE` は `push $0xfef`。"}
  - {target: -, status: hypothesis, text: "- 保存先: style オブジェクト（0x38 B、実効 `F+0xbc`）の **+0x00**。書く命令は"}
  - {target: -, status: hypothesis, text: "`0x578538`（FACE）のみ。値の書き手は 3 個（構築 0x576f9e / FACE 0x578538 / `</font>` 0x5776d3）。"}
  - {target: -, status: hypothesis, text: "- **保持範囲**: br/p/div/hr は `F+0x18`（保留改行）だけを触り、face は触らない。"}
  - {target: -, status: hypothesis, text: "- **face 表**（0x576420 が ctor(番号,パス,1)×5）:"}
  - {target: -, status: hypothesis, text: "- タグ名比較は **大小無視**（0x98262d、0x982525 が A-Z を +0x20）。"}
  - {target: -, status: hypothesis, text: "- 描画は `0x576C79` で per-run face → `manager->fonts[face]` → `FontData+0x128+char*56`。"}
  - {target: -, status: hypothesis, text: "- 送り = `+0x24 + +0x2c + +0x30`（`0x573F10`）。**グリフ寸法に掛かる乗算は 0 個**（scale 無し）。"}
  - {target: -, status: hypothesis, text: "- FontData は .fnt を丸ごと read（0x3928 B）。正規化工程なし。5 本とも 14632 B、offset0=28/35/22/55/57。"}
  - {target: -, status: hypothesis, text: "- 計測も per-run face（`0x577139`、`0x577170 fadd [ecx+0x24]`）で描画と同じ和。"}
  - {target: -, status: hypothesis, text: "- 行高 = `f2i(グリフ[+0x28] - グリフ[+0x34] + FontData[0])`。段落 = 行高×(改行数-1)。"}
  - {target: -, status: hypothesis, text: "- 判定は `0x577840` 内:"}
  - {target: -, status: hypothesis, text: "`0x57793B mov eax,[ebx+0x18]`（新行高 HL）"}
  - {target: -, status: hypothesis, text: "`0x57793E add eax,[edi+0x14]`（ページ積算）"}
  - {target: -, status: hypothesis, text: "`0x577943 add eax,[ebx+0x20]`（(n-1)*lineHeight）"}
  - {target: -, status: hypothesis, text: "`0x577946 cmp eax,[edi+0x1c]`（wraplimit=680）"}
  - {target: -, status: hypothesis, text: "`0x577949 jle`（<= 同ページ / > 改ページ）"}
  - {target: -, status: hypothesis, text: "`0x5779AE add [edi+0x14],ecx`（同ページ時のみ積算）"}
  - {target: -, status: hypothesis, text: "- **行高 HL = `0xB12E08[font]`、表 {35,35,30,60,60}**（book は 35）。**user7=32 ではない**。"}
  - {target: -, status: hypothesis, text: "- 改ページ後の積算は `acc = HL`（`0x577983`）。`(n-1)` 分は捨てる（`0x57794D`）。"}
  - {target: -, status: hypothesis, text: "- `<div>` は **+1 改行**（`0x57841E`、`<br>` と同じ。改ページ/段組ではない）。"}
  - {target: -, status: hypothesis, text: "`<p>`=+2、`<br>`=+1、**`<hr>` だけ強制改ページ**（`0x57881D mov byte [esp+0x34],1`、"}
  - {target: -, status: hypothesis, text: "`S+0x20 != 0x7fffffff` のとき）。cap<2 は無制限（`0x5789A1`）。"}
  - {target: -, status: hypothesis, text: "- **重要**: 幅折返しで内部生成される行（`0x5772A0`）は `page+0x14` を触らない"}
  - {target: -, status: hypothesis, text: "- TextPage は 2 箇所で生成（`0x577B8C→0x577A10` 新規/強制、`0x57794B→0x5765B0` 高さ超過）。"}
  - {target: -, status: hypothesis, text: "- 陰性対照: `+0x14` 書き込みは全 16 件、TextPage 用は 5 件、加算は 1 件。`0x5772A0` の範囲は 0 件。"}
  - {target: -, status: hypothesis, text: "- 裁定 (a): 描画も改ページも **35**（`0xB12E08[font]={35,35,30,60,60}`）。`user7=32` は"}
  - {target: -, status: hypothesis, text: "0x1C162 論理19 → 1、0x38B2F 論理1（長い単一段落）→ 1（溢れ）、0x8209A 論理39 → 3、"}
  - {target: -, status: hypothesis, text: "0x8DCCB 論理26 → 2、0x6BD47 論理13 → 1。"}
  - {target: -, status: hypothesis, text: "- 次の計測で `pages=` を取り、oracle の理論ページ数と突合する。溢れは 0x38B2F で画素確認。"}
  - {target: -, status: hypothesis, text: "- 実機 1920x1200（横長）→ 正規化 **1536x960**。`book_background` x = (1536-1152)/2"}
  - {target: -, status: hypothesis, text: "- 最新ログ（31_pages_racefixed_log）は `screen=1920x1200` / `canvasScale=1.2500`。"}
  - {target: -, status: hypothesis, text: "- 紙基準の device 期待値（s=1.25、paper 240/65 1440x1070）:"}
  - {target: -, status: hypothesis, text: "19 行下端 = 141 + 665*1.25 = 972（紙 1135 の内側）。0x38B2F のインクは 1200（画面端）で切れる。"}
値表: claims.tsv#45793-45869, targets.tsv

# 長時間ランブック: book パイロット完遂と評価器の配線判断

宛先: このファイル（`tmp/re/v900_longrun_book_pilot.md`）。実行前に作成済み。

## 目的

book reader のページ分割を原作準拠にし、XML 評価器を live 配線できるかを実測で判定する。
判定が通れば配線、落ちれば手書き継続に戻す。**他メニューには手を出さない**。

## 前提

- 正典 exe `cdd2f0c5eff198d4f26b7b5b54ce4930` / ESM `1d276c84cbefb66cb420150801f49f3d`、
  dump `e32d8669108dab85c334ce1a8d6f9f7c`（read-only、再生成禁止）
- エミュレータ `emulator-5554`（`-s` 必須、`wm size 1920x1200` 固定、density 240）
- `app/` の編集者は 1 本のみ。`rust/` `tools/` は触らない
- commit はパス列挙、`precheck && commit`、直前に `git fetch` して `HEAD==origin`
- push は人間承認。state は `docs/agent/longrun_state.md` へ専用 commit
- 巻き戻しは単一ファイル `git checkout --`。`checkout .` / `git clean` 禁止
- 1 ステージ = 1 目的 = 1 commit。混ぜない

## ステージ表

| # | 内容 | 入口 | 出口（受入） |
|---|---|---|---|
| 0 | 前提 RE の閉塞 | — | 261.2.6 / 261.2.1 / 261.2.2 が close |
| 1 | 1a-2（縦・ページ境界・pagecount） | 0 完了 | 3 冊でページ境界一致、`pagecount` が原作式、`failures=0` |
| 2 | render 穴の閉塞（IMG/FONT/DIV/HR/閉じタグ） | 1 完了 | 8 冊で `failures=0`、画像・書式・罫線が描画される |
| 3 | 1b（`wrapwidth`/`font` を評価器供給へ） | 2 完了 | 同じ 8 冊で `failures=0`、定数 510 が消える |
| 4 | 判定ゲート | 3 完了 | 4 項目の合否を記録し、配線可否を決める |

## ステージ詳細

### 0. 前提 RE

1. `261.2.6`: `0xE0`/`0xE4` を exe 全体で検索。読み出しの有無で「IMG は幅を持つか」を確定。
   `0x577060` の引数も確認。
2. `261.2.1`: 縦上限の供給元（`[esp+0x2c]` の trait、`0x57d7a0` の既定）。
3. `261.2.2`: `0x577c10` の丸め（ceil / floor）。
4. 全グリフで `f12`→`+0x24` 移動が走るか（前進式の読み方）。
5. 他書体 3 冊で `failures=0`。

出口: 3 タスク close、`0.4` の結果を canon に、`0.5` の 3 冊緑。

### 1. 1a-2

1. 縦上限を実装。`pagecount`(`0xFEF`) を行数から算出し、`<copy trait="pagecount">` に載せる。
2. ページ境界でテキストを分割。境界は原作式の丸めに従う。
3. 3 冊（短・中・長）で境界一致。オラクルは縦も含む。
4. 陰性対照: 上限を ±1 行にして不一致が出ること。

出口: 3 冊 `failures=0`、陰性対照で FAIL、commit。

### 2. render 穴

AF の欠け一覧に沿って、`IMG`（`src` 消費とサイズ）、`FONT`（face/color）、`DIV align`、
`HR` 罫線、`/FONT` 復元を実装。`render` はここで初めて触る。

1. `IMG` は幅を計上し、`src` を `>` まで消費（**261.2.6 の結論: 行幅 0・描画のみ**）。
2. `FONT` は face と color を適用し、`/FONT` で復元。
3. `DIV align` は justify に反映。
4. `HR` は罫線 1 本（行数 0）。
5. 8 冊で `failures=0`。`16 Accords` の先頭 `H` が出る。

出口: 8 冊緑、画像/書式/罫線のスクショ 3 枚。

### 3. 1b

1. `wrapwidth` を `BookMenu.user4`、`font` を `BookMenu.user5` から評価器経由で取得。
2. `DATA` bit0=0 の書物を 1 冊必須（`user4=260` 側）。
3. 定数 `kBookPageWidthXml` を削除。
4. 8 冊で `failures=0`。

出口: 8 冊緑、定数 0 件、評価器経由であることをログで示す。

### 4. 判定ゲート

1. ページ分割が原作式と一致するか
2. `pagecount` が ESM 由来か
3. `clicked` パルスと `user3`=0 が成立するか
4. 本文・フォント・余白に退行が無いか

**1 か 2 が落ちたら配線を止め**、手書き継続に戻して理由を canon に書く。3 が落ちたら評価器の意味論へ戻る。

## 停止条件（即報告）

- 同じ受入で 2 回続けて失敗した
- エミュレータが `adb` から消えた（ステージ 1〜3 は端末必須）
- `origin` が想定外に進んだ
- `render` 変更後に他画面の退行が出た（RaceSex / inventory を各 1 枚確認）

## 再開プロトコル

1. `git log --oneline -3` と `git status --porcelain` で現在地を確認。
2. `docs/agent/longrun_state.md` の「現在ステージ / 次の一歩」を読む。
3. `HEAD==origin` を確認。違えば fetch して状況を報告。
4. ランブックの該当ステージの入口条件を再確認してから再開。

## 証拠

`docs/evidence/pilot_1a/` に連番で。各ステージの冒頭に
`device / wm size / density / APK versionCode / HEAD` を固定行で書く。

## 予算の目安

- ステージ 0: 1 セッション
- ステージ 1: 2 セッション
- ステージ 2: 2〜3 セッション
- ステージ 3: 1 セッション

超えたら一度止めて、どこで膨らんだかを報告。

## 現在地（2026-12-13）

- **0.1 (261.2.6) 完了**: `0x577c10..0x579000` に `0xE0/0xE4` の読みは 0 件。WIDTH/HEIGHT は
  `0x57834B/0x57837C` で parse されるが、その後読まれない。**行幅には入らない（描画のみ）**。
  → 261.2.6 は「行幅 0」で close。stage 2 の IMG は描画だけ。
- **0.4 (f12 の範囲)**: `0x574784` はループ `0x5745AA..0x57477E` の**外**で 1 回。
  移動は space record（`0x828+0x30 → +0x24`）だけで、他グリフの `+0x30` は残る。
- **0.2 (261.2.1)**: `0x57D7A0` は `w/h` 比 × **double 1000.0**（`0xA68D70` の 8 バイトが
  `0x408E0000_00000000` = 1000.0、`fmull` は m64）。NaN のとき `0xA688A8=1280`（設計幅）。
  0x57D7F0 は逆比で、NaN のとき 960。**これは scale/aspect の既定で、縦上限そのものではない**。
  縦上限の `[esp+0x2c]` は未特定（0x578960 の 0x2c は string オブジェクトで別物）。
- **0.3 (261.2.2)**: pagecount は `0x5928E5` で `fildl 0x98(%esp)` → `SetFloat(tile, 0xFEF)`。
  `0x98` の算出元（丸め）は未特定。
- **0.5 結果（2/3、FAIL 1）**: 0x43F76 162/162、0x185934 54/54 は一致。
  0xC7B33 は実測 1067/29、oracle 1069/31。アプリは English（翻訳ではない）。
  Python の strip 再現は 1069 なので、raw 本文か strip の差。tag 列は
  `<p> <br> <font> <p> <p> <br> <p> <font> <hr>...`。
  **次の一手**: `paginate(stripMarkup(body))` の直前で `body.size()` と先頭 40 文字を
  一時ログ（1 ビルド）→ raw と strip のどちらが 2 文字短いかを切り分ける。
  他書体 f12 は book では効かない（Tahoma 固定）。

### 次の一歩

1. `0.2`: `[esp+0x2c]` がどの関数の引数か（book menu text の縦上限）を特定。
2. `0.3`: `0x98(%esp)` の書き込み元と丸め命令。
3. `0.5`: 他書体 `<font face>` の本 3 冊を測定（Tahoma の退行確認）。


---

## STOP（2026-12-13）: book の base font は Tahoma ではない

- `book_menu.xml:20` の `<user5>1</user5>` が font。全書物共通。
- font table `0xB12E1C`: `[Kingthings_Regular, Kingthings_Shadowed, Tahoma, Daedric, Handwritten]`。
  `<font face=4>`=Daedric で 1-based を確認 → `user5=1` = **Kingthings_Regular**（28px, space 11）。
- port は Tahoma（22px, space 8）。**1a/1a-2 の 19 冊は原作フォントではない**。
- 次: base font を KingthingsRegular にして再測 → inline `<font face=N>` は stage 2。
- 0xC7B33 の 1067/1069 は本文（raw/strip）の別問題。diag log は未コミット。

---

## 2026-12-13 — 幅の決着と font 修正

- **onlyifnot は NOT ノード**（0x58A89C が 0xA6A5F8 を token 0x7E6 に登録、onlyif=0x7E5）。
  子 trait は非0が真。user0=1.0 (bit0=1 Scroll) / 2.0 (bit0=0 book) は**両方 true** →
  `<copy>260</copy>` は適用されず、**book/Scroll とも 510**。1a の「scroll 770」は
  0xA379B4 を 0.0 と誤記（実値 2.0）。4 冊の 770 再測は不要。
- **試験集合（AG）**: BOOK 887 / bit0=0 281（非空 280）/ bit0=1 606。
  10 冊 `000AA07E 00003AA3 000228F1 0003D06B 00024596 000C4A2B 00072296 00022B05 0002A577 00038B2F`、
  Scroll 5 冊 `0003001B 00066D69 000982EF 0006BD47 0001C162`（`tmp/re/v880_*`）。
- **base font**: `book_menu.xml:107` の `<font>` は `user5=1` = **Kingthings_Regular**
  （1-based、`menu_ui_builder.cpp:44-63` の 1→2）。port は active font 依存（setActiveFont 0 件）。
  `ui_book_reader.cpp` の openBook/closeBook で KingthingsRegular を set/restore。
  fontSize 28・space 11 は `kingthings_regular.fnt` から読む。oracle の FNT も同ファイルへ。
- 再測: 19 + AG 15 = 34 冊 + 0xC7B33 diag。

---

## 2026-12-13 — 行数差の真因（倍率）と title / Alyssa 切り分け

- **行数差は missing glyph ではなかった**。oracle を missing=0 と 11 の両方で回すと
  全冊で同数。app は oracle の **mult=1.0** と 26/27 冊一致（mult=1.15 は 8/27）。
  実行時 `fontSizeMultiplier_ = 1.000`（logcat）。つまり app の fontScale は
  `0.85 * (28/22) * 1.0 = 1.0818`。
- **`.fnt` の advance は設計キャンバス px**（Kingthings 'A' ink 27px/em28、
  Tahoma 18px/em22）。原寸は fontScale=1.0（virtual）。実機 screen=1920x1200、
  canvasScale=1.25 → 原寸の画面再現は **fontScale == canvasScale == 1.25**
  （画面 em 35px）。修正前は 30.3px で 13% 小さい → 行が少ない。
- **bodyScale = canvasScale * 22/28 / fontSizeMultiplier** に変更（wrap/draw 共通の
  `bodyScale_`）。LINE_H は virtual 32 なので `LINE_H * menuScale()` = 40 screen px。
- **title は原作に無い**（book_menu.xml に題名 text 無し。user2=本文、
  book_page_1_num=ページ番号）。port `bookTitle` は拡張。本文上端は原作 76.25 screen px、
  port 100.25（title 帯 +44 が unscaled）。比較は y<110 を除外。
- **Alyssa 0x8209A**: ESM に DESC 2950 B（ASCII、`<font face=5>\r\n...`）、
  Rust CLI も DESC 2950 を返す。md5 は device/host 一致。ARMO commit は BOOK 非接触。
  → `book_reader.cpp::getBookDescription` に一時 diag（edid/full/desc/modl/teaches、
  重複 formID の列挙）を追加。次 run で読む。
- **user8** は #268 で起票（#263 は既存の別チケット）。0x599AD0 set、
  0x5A3DFC / 0x5A4084 使用、0x58AD5E は名前登録。

---

## 2026-12-13 — 倍率の実測値は run 間で変わる / font 再設定漏れ / AL

- `fontSizeMultiplier_` は run A=1.000、run B=1.150（scale=0.8540 から逆算）。
  既定 1.15、`TitleScreen::applyPlainFontStyle`（title_screen.cpp:565）が 1.0 にし、
  `releasePlainFontStyle` が走ると 1.15 に戻る。**値を仮定しない**。
- 対策: `bodyFontScale_ = canvasScale` を 1 つ持ち、`bodyScale()` が
  `bodyFontScale_*22/(28*currentMult)` を返す。wrap/draw 同一。36 冊すべて
  `fontScale=1.2500`（run B、mult=1.15 でも成立）。
- **バグ**: `openBook` の `previousFontSaved_` ガードで、本を閉じずに次の readbook を
  打つと Kingthings を再設定せず、コンソールの Tahoma/Roboto で wrap していた
  （run B: Kingthings 1 / Tahoma 31 / Roboto 4、行数が約半分）。
  → 退避は 1 回、`setActiveFont(KingthingsRegular)` は毎回。`WRONG_FONT` マーカー追加。
- **Alyssa**: run B で `bookdesc 0x8209A edid=XPDireWarrenJournal02 full=16 desc=2949
  modl=26 teaches=0 books=887`、重複 formID は 1 件のみ。**0 は解消**（前 run の 0 は
  ESM 完了待ちなしの過渡と見られる。再確認は次 run で）。
- **AL**: Oblivion.esm に SCRL レコードは **0 件**（BOOK 887）。`<font` を含む BOOK は
  432/887、開始 531 / 終了 44（不一致 409、終了過多 0）。face 分布 1=308 / 2=5 / 3=19 /
  4=14 / 5=175 / face 無し 10。`color=` は 4 本文、face 同時指定 0。`<font fact=5>` 誤綴り 1。
  本文パーサは `</font>` 前提だと壊れる。詳細 `tmp/re/v885_al_font_face.md`。
- 証拠: `docs/evidence/pilot_1a/25_title_scale_body_top.md`、
  `26_negative_wrong_font.txt`、`27_multiplier_and_font_reassert.md`。

---

## 2026-12-13 — mult の裁定（割らない）/ 空本文ガード / AJ 縦上限

- **`fontSizeMultiplier_` は固定の見た目補正**（既定 1.15、`fontsize` はコンソール調整のみ、
  設定 UI・永続化なし）。`/mult` は打ち消しなので廃止。
  `bodyScale_ = canvasScale*22/28`、renderer が mult を掛ける。
  本は開いている間だけ **1.15 に固定**（`kDefaultFontSizeMultiplier`、閉じると戻す）。
  → run 間で決定的。不変量 `fontScale/bodyWidth == mult/510`。
  mult=1.15 で fontScale=**1.4375**。
- **帰結**: 行区切りは「原作そのまま」ではなく「原作×1.15 のポート見た目」。
  原作の行区切りに合わせるなら本だけ mult=1.0 に固定する別裁定（人間）。
- **Alyssa のレース**: `Renderer::openBook` で `body.empty()` なら開かず
  `LOGW("... has no text yet (ESM still loading or empty DESC)")`。空ページを黙って
  描かない。空 DESC の本（887 中 1 冊）も開かなくなる点は既知の副作用。
- **AJ**: 縦上限は `[esp+0x2c]`=`wraplimit`(0xFD5)→`height`(0xFCA)、book は **680**。
  `[esp+0x1c]` は横。既定は W/H×**960.0**。`user7` は 0x592390 の入力に無い。
  → 1a-2 の高さ上限は 680 virtual = 850 screen px（window 600 ではない）。
- **LINE_H**: `y += LINE_H * menuScale()`（32×1.25）。40 の直書きではない。

---

## 2026-12-13 — 0xC7B33 の 2 文字差は oracle のバグ

- app strip 1067 / oracle strip 1069 の差は、oracle の `<p>` が `"\n\n"` を **1 要素**で
  積み、直後の `<hr>` の「末尾改行を消す」ループが効かなかったため。
  app は `push_back('\n')` を 2 回で正しい。
- 修正: `oracle_wrap.strip_markup` を `append("\n")` 2 回に。0xC7B33 は oracle も 1067。
- 影響: `<p>` の直後に `<hr>` がある本（0xC7B33 等）だけ行数が 2 文字分変わる。

---

## 2026-12-13 — 35 冊 緑（commit 85c15ce2）

- 35/35 `ok`、`failures=0`、`scale_invariance_mismatch=0`、`font=Kingthings`、
  `fontScale=1.4375`、マーカー 0。wrapline の start/end まで一致。
- 0x8209A 2743 chars / 134 行（Alyssa）。0xC7B33 は oracle 修正で 1067 一致。
- 証拠: `docs/evidence/pilot_1a/28_scale_fix_log.txt`。

---

## 2026-12-13 — AK: pagecount は除算ではない

- `0x592390` は TileText の仮想関数。pagecount は **`NiTList<TextPage*>` の m_uiCount**
  （`0x577BF3 addl $1,0xc(%esi)` でページ追加ごとに +1）。
- `[esp+0x98]` の書き手は 2 個だけ（`0x5927CF` の 0 初期化と `0x578881` のコピー）。
- 行数→ページ数の **除算は存在しない**。`fdiv/fidiv` 3 個は COLOR の 255 正規化、
  `fadd 0.5` は該当帯に 0 件。丸めは ceil/floor/round のどれでもない。
- **下限クランプ無し**（0 が通る）。空ページ（0 行）は 0。
- 訂正: 「`0x5928FE` の fildl」は誤り。fildl は `0x5928E5`、`0x5928FE` は `push $0xfef`。
- 1a-2 の含意: ページ数は「高さ上限（680 virtual）を超えた回数 + 1」で、
  `ceil(lines/N)` ではない。分割は高さ判定で行う。

---

## 2026-12-13 — AM: <font face> の持続（stage 2 仕様）

- 保存先: style オブジェクト（0x38 B、実効 `F+0xbc`）の **+0x00**。書く命令は
  `0x578538`（FACE）のみ。値の書き手は 3 個（構築 0x576f9e / FACE 0x578538 / `</font>` 0x5776d3）。
- **保持範囲**: br/p/div/hr は `F+0x18`（保留改行）だけを触り、face は触らない。
  → **行・段落をまたいで文字列末まで保持**。
- **解除**: `</font>` が face を **0（既定）** に戻すだけ。入れ子スタックは無い
  （前値に戻さない）。行末・文字列末では解除しない。
- **face 表**（0x576420 が ctor(番号,パス,1)×5）:
  1=Kingthings_Regular / 2=Kingthings_Shadowed / **3=Tahoma_Bold_Small** /
  4=Daedric_Font / 5=Handwritten。依頼時の 3=Handwriting は誤り。
- タグ名比較は **大小無視**（0x98262d、0x982525 が A-Z を +0x20）。
  既存 doc の「strcmp=大小区別」は訂正。
- `<font>`（face 無し）は無変化。
- **含意**: 531 opens / 44 closes の 487 個は閉じないので、face は文字列末まで続く。
  Alyssa は先頭 `<font face=5>` で本文全体が Handwritten になり得る。
- **注意**: 35 冊の緑は**単一フォント（base Kingthings）**の oracle に対する一致。
  `<font>` を含む 432/887 冊の原作の行区切りは、stage 2（inline face）まで未一致。

---

## 2026-12-13 — AN: inline face は原寸（正規化なし）

- 描画は `0x576C79` で per-run face → `manager->fonts[face]` → `FontData+0x128+char*56`。
- 送り = `+0x24 + +0x2c + +0x30`（`0x573F10`）。**グリフ寸法に掛かる乗算は 0 個**（scale 無し）。
- FontData は .fnt を丸ごと read（0x3928 B）。正規化工程なし。5 本とも 14632 B、offset0=28/35/22/55/57。
- 計測も per-run face（`0x577139`、`0x577170 fadd [ecx+0x24]`）で描画と同じ和。
- 行高 = `f2i(グリフ[+0x28] - グリフ[+0x34] + FontData[0])`。段落 = 行高×(改行数-1)。
- **32 へのスケール/クリップは 0 件**。`FontData[0]=28`（Kingthings）なので 32 は本文式から出ない
  → BookMenu 側の呼び出し値（消費命令は未特定）。
- 実測: Kingthings 'A' 高 34 / 送り 26、Daedric 'A' 高 61 / 送り 25。32 行に 61 は原寸で重なる
  （コード上 scale も clip もない。見た目は実機未確認）。
- stage 2 の水平仕様: 「run ごとにその face の生 advance、scale 無し」。縦は 32（user7）。

---

## 2026-12-13 — AO: 改ページは「明示改行の行」だけで積算、行高は font 表 35

- 判定は `0x577840` 内:
  `0x57793B mov eax,[ebx+0x18]`（新行高 HL）
  `0x57793E add eax,[edi+0x14]`（ページ積算）
  `0x577943 add eax,[ebx+0x20]`（(n-1)*lineHeight）
  `0x577946 cmp eax,[edi+0x1c]`（wraplimit=680）
  `0x577949 jle`（<= 同ページ / > 改ページ）
  `0x5779AE add [edi+0x14],ecx`（同ページ時のみ積算）
- **行高 HL = `0xB12E08[font]`、表 {35,35,30,60,60}**（book は 35）。**user7=32 ではない**。
- 改ページ後の積算は `acc = HL`（`0x577983`）。`(n-1)` 分は捨てる（`0x57794D`）。
- `<div>` は **+1 改行**（`0x57841E`、`<br>` と同じ。改ページ/段組ではない）。
  `<p>`=+2、`<br>`=+1、**`<hr>` だけ強制改ページ**（`0x57881D mov byte [esp+0x34],1`、
  `S+0x20 != 0x7fffffff` のとき）。cap<2 は無制限（`0x5789A1`）。
- **重要**: 幅折返しで内部生成される行（`0x5772A0`）は `page+0x14` を触らない
  → 680 は**論理行（明示改行で始まる行）だけ**で積まれる。折返し行は数えない。
- TextPage は 2 箇所で生成（`0x577B8C→0x577A10` 新規/強制、`0x57794B→0x5765B0` 高さ超過）。
  文字範囲フィールドは無い（TextLine/CharData の順序だけ）。
- 陰性対照: `+0x14` 書き込みは全 16 件、TextPage 用は 5 件、加算は 1 件。`0x5772A0` の範囲は 0 件。

---

## 2026-12-13 — 裁定: 行高は face 表 35 に統一、1a-2 実装

- 裁定 (a): 描画も改ページも **35**（`0xB12E08[font]={35,35,30,60,60}`）。`user7=32` は
  #270 が解決するまで値を根拠にしない。`LINE_H` 定数を廃止し `lineHeightVirtual(FontType)` に。
- 改ページ: 論理行（明示改行で始まる行）だけが高さを積む。`acc + 35 > 680`（厳密 >、加算前）
  または直前の `<hr>` で新ページ。折返し行は積まない（AO）。
- `<hr>` は `stripMarkup` が `\x01` sentinel を出し、`wrapText` が改ページとして扱う。
  oracle も `<hr>` を改行 1 本に（line-break 比較のため）。35 冊の strip は一致。
- 期待ページ数（680/35=19 行上限、hr の強制を除く）:
  0x1C162 論理19 → 1、0x38B2F 論理1（長い単一段落）→ 1（溢れ）、0x8209A 論理39 → 3、
  0x8DCCB 論理26 → 2、0x6BD47 論理13 → 1。
- 次の計測で `pages=` を取り、oracle の理論ページ数と突合する。溢れは 0x38B2F で画素確認。

---

## 2026-12-13 — menu XML の紙と footer（一次資料）

- `book_menu.xml`:
  - `book_page_1_window` x45 y45 w510 **h600**（下端 645 design）。
  - `book_page_1_text` x0 y16、wrapwidth 510、**wraplimit 680**（下端 741 design）。
  - `book_page_2_pane` の height は **`<copy src="child(book_page_2_text)" trait="height"/>`**
    ＝ pane は固定 600 ではなく**本文高**（最大 680）。page 1 pane は height 無し。
  - **`book_page_1_num` x300 y765**、`book_page_2_num` x850 y765、`book_next` x600 y765。
- **port の footer は誤り**: `cp.y + cs.y - 34` = 772 device（=617.6 design）。
  原作は **765 design = 956 device**。**約 184 device 高い**。
  19 行ページの本文下端（926）と重なる位置に footer がある。
- 修正: `renderPageFooter` の y を `765 * menuScale` に。pane 高は XML どおり 600（背景）、
  本文は 680 まで（pane 高は text 高）。clip の有無は AP レーンで census。

---

## 2026-12-13 — 見開き（2 スロット）の XML 確定

- **page3 は無い**: `book_page_1_*` と `book_page_2_*` の 2 組だけ。3 ページ目以降は
  同じ 2 スロットに index を流して差し替える（N 矩形を積まない）。
- `book_page_2`: x600 y45 w510 h600。`book_page_2_text`: x0 y16 wrapwidth510 wraplimit680。
  page1 と同じ。右ページにも 80 design の超過（600 window vs 680 text）がある。
- **num は無条件 visible**: `book_page_1_num` / `book_page_2_num` とも `<visible>&true</visible>`。
  値は `_pagenum+1` / `_pagenum+2`。1 ページの本でも右スロットに「2」が出る。
- `book_next` visible = `_pagenum+2 < pagecount`（次の見開きがあるときだけ）。
  `book_prev` visible = `_pagenum > 1`（最初の見開きでは隠れる）。
- **`book_prev` にも `<clicksound>` = user8**（line 183）。next だけではない。
  → user8 の書き手は prev/next 両方。#268 の前提は「両方」に更新。
- page1 pane は height 無し（既定 600）。page2 pane は text の height を copy（追随）。
- **port は単ページ表示**。2 スロット化が必要:
  - display = pages[2k]（左 x45）と pages[2k+1]（右 x600、空なら空ページ）。
  - num は左 300 / 右 850 に無条件で 2 つ。next は `2k+2 < pages.size()`、prev は `k>0`。
  - ページ送りは ±2。panel は x45..1110（幅 1065 design）に広げる。
  - paginate の pages はそのまま（各ページの文字列）。

---

## 2026-12-13 — 外部資料で screen() の実幅を確定（imozuru）

- UESP *Oblivion XML*（`~/research/oblivion-book-menu/sources/uesp-xml.md:215`）:
  「UI はネイティブ解像度で描かれず、screen が横長なら **height 960・幅可変**に正規化。
  `screen()` の width/height は正規化後の値を返す」。
- UESP *Operators*（`uesp-xml-operators.md:253`）: `screen` は正規化後の width/height を持つ。
- 実機 1920x1200（横長）→ 正規化 **1536x960**。`book_background` x = (1536-1152)/2
  = **192 design = 240 device**、y = (960-856)/2 = 52 design = 65 device。
  紙 rect = x240..1680、y65..1135 device。
- **左 window x45 design（56.25 device）は紙の左端 192 design より 147 design 外**。
  原作の構図。直さず記録する。
- port の `kMenuCanvasWidth=1280` は**スケール計算用の設計幅**。背景の中央寄せは
  **正規化幅 = screenWidth/menuScale = 1536** を使う（device 式 `(screenW - 1152*scale)/2`）。
- DDS の alpha bbox は未取得（`Textures\Menus\Book\book_background.dds`、BSA 未展開）。
  XML の 1152x856 を設計寸法として使い、bbox は未確認として残す。
- `_pagenum` の clamp は `max(0, min(v, upper))` の順（N=0 で upper=-2）。±2、初期 user6=0。

---

## 2026-12-13 — 親構造の確定: book_page_1_window は book_background の子

- 自己閉じタグ対応のパーサで確認: `book_page_1_window` / `book_page_2` / `book_page_1_num` /
  `book_next` / `book_prev` / `book_exit` はすべて **`image/book_background` の子**
  （`</image>` は 276 行）。
- したがって x45/600/300/850/553/600/765 は**紙基準**。左 window は紙の中にあり、
  **張り出しは 0**。これまでの「147/242 device 外」は root 兄弟と誤読したもの。
- 最新ログ（31_pages_racefixed_log）は `screen=1920x1200` / `canvasScale=1.2500`。
  surface 1110 / s=1.15625 ではない（アプリの GL surface は 1200）。
- 紙基準の device 期待値（s=1.25、paper 240/65 1440x1070）:
  本文左 296 / 右 990 / 上端 141 / footer 1021、num 615/1302、prev 右 931、next 990。
  19 行下端 = 141 + 665*1.25 = 972（紙 1135 の内側）。0x38B2F のインクは 1200（画面端）で切れる。
- port を紙基準に修正: panel=紙（1152x856 中央）、getBodyTop=paperY+61、footer=paperY+765、
  左右=paperX+45/600。**panel の枠線は 0**（XML に border trait 無し）。

---

## 2026-12-13 — 紙 bbox 実測 240/65/1680/1135、2 スロット、touch 欠落

- **紙 bbox = x[240,1679] y[65,1134]**（実効 240..1680 / 65..1135 device）。
  `png_paper_edges.py` の最長連続ランで、HUD のベージュ小物を除外。期待値（s=1.25、
  正規化 1536×960）と一致。**surface は 1920×1200**（ログ・wm size・実測すべて）。
- `book_page_1_window` は `book_background` の子（`</image>` 276 行）。座標は紙基準、
  張り出し 0。panel=紙（1152×856 中央）に修正。
- 2 スロット表示は動作: 左 p1「Second Seed」、右 p2「11th Mid Year」、右 num「2」、
  Next 表示。sp1/sp2 は Frame カウンタ以外同一＝**next が効かない**。
- **原因 = renderer が book に touch を配送していない**（`bookReaderUI->onTouch` 0 件）。
  `Renderer::onTouchEvent` の GameConsole 分岐後に book visible の配送を追加。
- AP: 原作は book 本文を clip しない（`clips`/`clipwindow` は scroll のみ、
  600 window から 96 design はみ出す）。port の no-clip は原作準拠。
  **D3DRS_SCISSORTESTENABLE=174**（178 は MINTESSELLATIONLEVEL）。
- 証拠: `docs/evidence/pilot_1a/32_paper_2slot.md`。

---

## 2026-12-13 — 可視域とボタン座標

- 実測の紙下端は **1134**（`png_paper_edges.py`）。nav bar に覆われず紙が見えている
  ＝今回のスクショは **immersive**（1200 まで描画）。上 65 / 左 240 / 右 1679 も一致。
- したがって下端の実測は有効（1135）。nav bar が出る run では「上端 65 + 1070」で算出し、
  実測と混在させない。
- インク終端: 紙が親 image なので、子の描画が親矩形で切られるなら 1135、無ければ
  1110（nav bar）/1200（immersive）。AP census は scissor 無し（book ページ）。
  port は no-clip（原作準拠）。紙より下は暗い世界に暗い文字で、画素では判別しにくい。
- ボタン座標（すべて y765、紙基準）:
  - `book_take` x50 / `book_prev` x=553-width / `book_next` x600 / `book_exit` x=1110-width。
  - port の close ボタン（panel 右上）は原作の exit 位置（1110-w, 765）と別の拡張。
  - 撮影時の「見覚えのない矩形」はこの port close と HUD（D/MAP/MAG/hotbar）。
- 描画順は paper → body → footer（現行どおり）。
