id: v862
title: AA レーン: BOOK テキスト折り返し / ishtml / height / font の RE（#120 系）
claim: 判定: **マークアップ有り**。<=> が同数（2391）で対応タグ。<br が最多、<img は 0。実例 3 件（先頭 120 字、cp1252 デコード原文）:
status: confirmed
kind: 確定
targets: 0x58E870, 0x578c10, 0xFCA, 0x588bd0, 0x58ceb0, 0xFD8, 0x576a30, 0xFEF, 0xfd6, 0x57a5, 0x576670, 0x584fe1
evidence: 確定(命令), 部分確定
created: 2026-12-11
split: none
claims:
  - {target: 0xFCA, status: hypothesis, text: "依頼文の「0xFCA=ishtml」は**誤り**。trait 名は exe 内の登録関数（`0x58a0a0` = 名前登録、`push <id>; push <名前addr>; mov ecx,<obj>; call 0x58a0a0`）のプッシュ対を `.rdata` の文字列に解決して確定した。実測（`push` ペア → 名前文字列 VA → 文字列）:"}
  - {target: 0x0FCA, status: hypothesis, text: "| 0x0FCA | 0x58ab1c | 0xa6a4a0 | **height** | `push 0xfca` |"}
  - {target: 0x0FCB, status: hypothesis, text: "| 0x0FCB | 0x58ae4c | 0xa6a2f0 | **width** | `push 0xfcb` |"}
  - {target: 0x0FD2, status: hypothesis, text: "| 0x0FD2 | 0x58afc2 | 0xa6a214 | zoom | |"}
  - {target: 0x0FD3, status: hypothesis, text: "| 0x0FD3 | 0x58aafa | 0xa6a4b0 | font | |"}
  - {target: 0x0FD4, status: hypothesis, text: "| 0x0FD4 | 0x58ae7f | 0xa6a2cc | wrapwidth | |"}
  - {target: 0x0FD5, status: hypothesis, text: "| 0x0FD5 | 0x58ae5d | 0xa6a2e4 | wraplimit | |"}
  - {target: 0x0FD6, status: hypothesis, text: "| 0x0FD6 | 0x58ae6e | 0xa6a2d8 | wraplines | |"}
  - {target: 0x0FD7, status: hypothesis, text: "| 0x0FD7 | 0x58abd7 | 0xa6a434 | pagenum | |"}
  - {target: 0x0FD8, status: hypothesis, text: "| 0x0FD8 | 0x58ab3e | 0xa6a494 | **ishtml** | |"}
  - {target: 0x0FEE, status: hypothesis, text: "| 0x0FEE | 0x58ab60 | 0xa6a480 | linecount | |"}
  - {target: 0x0FEF, status: hypothesis, text: "| 0x0FEF | 0x58abc6 | 0xa6a43c | pagecount | |"}
  - {target: 0xa6a494, status: hypothesis, text: "`.rdata` 実ダンプ（`0xa6a494`=\"ishtml\" / `0xa6a4a0`=\"height\" / `0xa6a4b0`=\"font\" / `0xa6a2cc`=\"wrapwidth\" / `0xa6a43c`=\"pagecount\"）を Python で直接読んで確認済み。"}
  - {target: 0xFD8, status: hypothesis, text: "→ **ishtml = 0xFD8、height = 0xFCA**。依頼の「2 の ishtml 分岐」は 0xFD8、「3 の高さ」は 0xFCA で読み替えた。以後この対応で報告する。"}
  - {target: 0x588bd0, status: hypothesis, text: "- `0x588bd0` = **getTraitFloat(id)**。`mov eax,[ecx+0x18]`（trait 連結リスト先頭）→ `movzx ecx,WORD PTR [edx+0x18]`（id）を `cmp ecx,esi`、一致で `fld DWORD PTR [edx+0x4]`（値）、不一致で `fldz`（0.0）。`ret 4`。"}
  - {target: 0x58ceb0, status: hypothesis, text: "- `0x58ceb0` = **setTraitFloat(id,val)**。`mov eax,[esp+0x4]`(id)→`call 0x58b220`(id でノード検索)→`fld DWORD PTR [esp+0x8]`(値)→`call 0x58ca00`(格納)。`ret 8`。"}
  - {target: 0x58ced0, status: hypothesis, text: "- `0x58ced0` = setTraitInt 系、`0x588c10` = getTraitString 系、`0x588b80` = trait 設定有無（bool）。"}
  - {target: 0x1f6705, status: hypothesis, text: "パーサ: TES4 レコードヘッダ 20B、**GRUP ヘッダ 20B**（`GRUP`+size+label+groupType+stamp(2)+unknown(2)。`0x1f6705` の size はヘッダ込み）。BOOK 群 1 個（file off 4925406）に 887 レコード。DESC を持つ 887 件のうち**ファイル順先頭 200 件**（ランダム無し）を対象。"}
  - {target: 0x00093F39, status: hypothesis, text: "1. `FORMID 0x00093F39`（`<`11 `>`11 `<br`10 `<font`1）"}
  - {target: 0x00093F36, status: hypothesis, text: "2. `FORMID 0x00093F36`（`<`11 `>`11 `<br`10 `<font`1）"}
  - {target: 0x00093F26, status: hypothesis, text: "3. `FORMID 0x00093F26`（`<`5 `>`5 `<br`4 `<font`1）"}
  - {target: 0xFD8, status: hypothesis, text: "### 2. ishtml(0xFD8) の実挙動（[確定(命令)] + [部分確定]）"}
  - {target: 0xFD8, status: hypothesis, text: "0xFD8 の **reader は 1 site のみ**（登録以外）: `0x592493`。"}
  - {target: 0x592493, status: hypothesis, text: "- `0x592493: push 0xfd8 / mov ecx,esi / call 0x588bd0`（getTraitFloat）"}
  - {target: 0x5924a3, status: hypothesis, text: "- `0x5924a3: fcomp DWORD PTR ds:0xa2faa8`（= 0.0、実測 `0x00000000`）"}
  - {target: 0x5924ab, status: hypothesis, text: "- `0x5924ab: mov BYTE PTR [esp+0x17],0x1` → `0x5924b2: test ah,0x41; je 0x5924bb` で `[esp+0x17]` を 0/1 に。= **ishtml > 0.0 で html フラグ ON**。"}
  - {target: 0x5926a4, status: hypothesis, text: "分岐（唯一の判定）: `0x5926a4: cmp BYTE PTR [esp+0x17],bl(0) / jne 0x592784`"}
  - {target: 0x5926bc, status: hypothesis, text: "- **ishtml==0 → 0x5926bc 経路**: `push 0xdc; call 0x401f00`(alloc) でレイアウト物を確保し、`0x592714: call 0x576670`（フォント obj の**プレーン組版メソッド**）。タグ処理なし。"}
  - {target: 0x592784, status: hypothesis, text: "- **ishtml!=0 → 0x592784 経路（HTML）**: alloc 後、要求構造体（`lea eax,[esp+0x70]` を push、`0x592860`）を作り、`0x5928a4: call 0x578c10`（フォントマネージャの **HTML 組版メソッド**）。構造体には wrapwidth→`[esp+0x88]`、wraplines→`[esp+0x8c]`、wraplimit→`[esp+0x94]` を格納（下記 3 節）。"}
  - {target: 0x584fe1, status: hypothesis, text: "- マークアップ正規化ルーチン（本体は `0x584fe1` 付近、呼出元は `0x57a5xx`）: `0x585032`〜`0x58503f` で入力の TAB(0x09)/LF(0x0A)/CR(0x0D) を**捨て**、`0x5850a0`〜`0x5850e0` で**連続空白の圧縮**と ` />` の前詰め、`0x5850f9`〜`0x58511a` で `<!-- -->` **コメント除去**、`0x585124` で直後 `/` を見て閉じタグ判定。"}
  - {target: 0x585156, status: hypothesis, text: "- 決定打: `0x585156: c6 04 2e 0a  mov BYTE PTR [esi+ebp*1],0xa` — **`>` でタグが閉じた直後に出力バッファへ 0x0A(LF) を 1 バイト書き込む**（`[esp+0x16]` フラグが立った時）。= タグ境界が改行トークンになる。"}
  - {target: 0x0A, status: hypothesis, text: "- ⇒ **`<br>` 相当の強制改行トークンは「0x0A の挿入」**（専用文字列比較ではない）。タグは幅を持たず（文字は走査で飛ばされ 0x0A に置換される方向）、`<` `>` の前後で `sub esi,1`（`0x5850dd`/`0x5850f3`）してタグ内分割を避ける作り。ただしこの正規化ルーチンの呼出元は `0x57a5xx` で、上記 0x578c10(HTML 組版) からの直接呼出は本 dump 範囲では確認できず、組版本体への連結は [未確認]（下記）。"}
  - {target: 0x58E870, status: hypothesis, text: "**(a) 0x58E870 には高さ引数が渡らない。** 0x58E870(`0x58e870`〜`0x58fa9f` 付近) の呼出は全て `mov ecx,<this>; call 0x58e870` の形で、`this`(ecx) 以外の引数が無い。実例 2 本:"}
  - {target: 0x57d506, status: hypothesis, text: "- `0x57d506`: `0x57d503: mov ecx,DWORD PTR [esi+0x1c]` → `0x57d506: call 0x58e870`"}
  - {target: 0x57da52, status: hypothesis, text: "- `0x57da52`: `0x57da4f: mov ecx,DWORD PTR [esi+0x1c]` → `0x57da52: call 0x58e870`"}
  - {target: 0x58E870, status: hypothesis, text: "→ **幅/高さは「スタック引数でもレジスタ引数でもなく」、関数内で trait から読む**。0x58E870 は自前で `[esi+0x24]`（組版済みテキスト木）を読み、height/width/zoom を trait 取得して変換行列を組む（描画/ジオメトリ更新）。"}
  - {target: 0xFCA, status: hypothesis, text: "**(b) 高さ側の正体 = trait 0xFCA=height（読み取り）**。0x58E870 内で height を **getTraitFloat** で読む site:"}
  - {target: 0x58ee8b, status: hypothesis, text: "- `0x58ee8b: push 0xfca / mov ecx,esi / call 0x588bd0` → `fstp [esp+0x24]`"}
  - {target: 0x58f62d, status: hypothesis, text: "- `0x58f62d: push 0xfca ... call 0x588bd0`"}
  - {target: 0x58f786, status: hypothesis, text: "- `0x58f786: push 0xfca ... call 0x588bd0`"}
  - {target: 0x588c50, status: hypothesis, text: "これらは font メトリクス（`0x588c50`/`0x588cf0`）と `fadd`/`fmul` して変換・スケール値に合成する（例 `0x58f639: fadd [esp+0x24]` / `0x58f640: fmul [esp+0x24]`）。**height は「消費される入力」であり、対になる wrapwidth と同じく trait から来る**（ただし 0x58E870 では描画スケール用途）。"}
  - {target: 0x592390, status: hypothesis, text: "**(c) 実際の折り返し制約は「行数」側**。折り返し本体は関数 `0x592390`（pagination/組版ビルド。`sub esp,0x98` で開始、end 0x592a46 付近）で、trait を次のように読む（getTraitFloat `0x588bd0` → 浮動→整数 `0x9828c0`）:"}
  - {target: 0x5923e6, status: hypothesis, text: "- `0x5923e6: push 0xfd4`(wrapwidth) → `0x5923f6 call 0x9828c0` → `[esp+0x20]`"}
  - {target: 0x5923fb, status: hypothesis, text: "- `0x5923fb: push 0xfd5`(wraplimit) → `[esp+0x30]`（canon で dead。読んで構造体へ渡すが下流で使われない扱い。active とはしない）"}
  - {target: 0x592410, status: hypothesis, text: "- `0x592410: push 0xfd6`(wraplines) → `[esp+0x2c]`"}
  - {target: 0x592482, status: hypothesis, text: "- `0x592482: push 0xfd7`(pagenum) → `[esp+0x34]`（入力ページ番号）"}
  - {target: 0x70, status: hypothesis, text: "HTML 経路の要求構造体（base `esp+0x70`）へ:"}
  - {target: 0x5927dd, status: hypothesis, text: "- `0x5927dd`/`0x5927ef`: wrapwidth → `[esp+0x88]`（0 なら `0x7fffffff` に）"}
  - {target: 0x592822, status: hypothesis, text: "- `0x592822`/`0x592834`: **wraplines → `[esp+0x8c]`**（0 なら `0x7fffffff`）"}
  - {target: 0x592848, status: hypothesis, text: "- `0x592848`/`0x592851`: wraplimit → `[esp+0x94]`"}
  - {target: 0xFD6, status: hypothesis, text: "→ **縦方向の制約は「行数(wraplines=0xFD6)」**。タイル `height`(0xFCA) を高さ上限として読む site はこの関数には無い。"}
  - {target: 0x58ceb0, status: hypothesis, text: "**(d) width/height は「出力」**（組版結果を trait へ書き戻す）。関数末尾で setTraitFloat(`0x58ceb0`) を使う:"}
  - {target: 0x592933, status: hypothesis, text: "- `0x592933`〜`0x592942`: `fild [esp+0x1c]` を積み、`0x59293d: push 0xfcb / call 0x58ceb0` = **width を書く**"}
  - {target: 0x592947, status: hypothesis, text: "- `0x592947`〜`0x592956`: `fild [esp+0x2c]` を積み、`0x592951: push 0xfca / call 0x58ceb0` = **height を書く**"}
  - {target: 0xFCA, status: hypothesis, text: "→ **height(0xFCA) は「測った結果を書き戻す出力」**。入力の高さ上限ではない。"}
  - {target: 0xFEF, status: hypothesis, text: "**(e) pagecount(0xFEF) は「入力でなく出力」**。読み取り site は無く、`0x5928fe: push 0xfef / call 0x58ceb0` で**値を書く**（値は `0x5928e5: fild [esp+0x98]` の構造体フィールド = HTML 組版 `0x578c10` が要求構造体へ書き込んだ計算結果）。→ 「何行/何ページ入るか」は**フォント組版エンジンの戻り値**であり、タイル height trait から得ていない。[部分確定]（pagecount が「1 ページの行数 × ページ数」のどちらを表すかは組版 `0x578c10` 内部依存で未確認）。"}
  - {target: 0xFD2, status: hypothesis, text: "補足: zoom(0xFD2) は 0x58E870 内でのみ読まれ（`0x58eb1a`/`0x58ebb2`/`0x58efcf` で `push 0xfd2; call 0x588bd0`）、pagination `0x592390` では読まれない。→ **zoom は描画/スケール側、折り返し計算側ではない**。"}
  - {target: 0xFD3, status: hypothesis, text: "### 4. font(0xFD3) の解決（[確定(命令)]）"}
  - {target: 0x59243a, status: hypothesis, text: "- 値の型: **数値 id（1 始まり）**。読取は getTraitFloat: `0x59243a: push 0xfd3 / call 0x588bd0` →（等値特例処理後）`0x592465: fstp [esp+0x18]`。"}
  - {target: 0x592469, status: hypothesis, text: "- 解決式（`0x592469`〜`0x59247f`）:"}
  - {target: 0x592469, status: hypothesis, text: "- `0x592469: fld [esp+0x18]`"}
  - {target: 0x59246d, status: hypothesis, text: "- `0x59246d: fsub QWORD PTR ds:0xa2f928`（= **1.0**、実測 `000000000000f03f`）→ `font - 1.0`"}
  - {target: 0x592473, status: hypothesis, text: "- `0x592473: call 0x9828c0`（float→int）→ `edi = int(font - 1)`"}
  - {target: 0x59247a, status: hypothesis, text: "- `0x59247a: call 0x576a30`（**フォントマネージャ取得**。singleton `ds:0xb3a6bc`、未生成なら `0x576420` で構築）"}
  - {target: 0x59247f, status: hypothesis, text: "- `0x59247f: mov ebp,DWORD PTR [eax+edi*4]` → **`fontmgr->fonts[font-1]` = フォント obj（以後 ebp として組版に使用）**"}
  - {target: 0x576a30, status: hypothesis, text: "- ⇒ font 値は**名前文字列でなく 1-based の整数インデックス**。解決関数は `0x576a30`（マネージャ）+ 配列添字。"}
  - {target: 0x58E870, status: hypothesis, text: "- 描画側との関係（1 行）: **描画/ジオメトリ関数 0x58E870 は `0x576a30`/`0x576670`/`0x578c10` を一切呼ばず、font trait(0xFD3) も読まない**（0x58e870 範囲で grep 0）→ **font の解決は組版時（0x59243a→0x576a30）に一度だけ行われ、描画は組版済み `[esi+0x24]` を消費する**（描画側で再選択しない＝同一経路ではない）。"}
  - {target: 0xFD8, status: hypothesis, text: "- ishtml id と reader、分岐条件、2 経路の別: **[確定(命令)]**（0xFD8 / 0x592493 / 0x5926a4 / 0x576670 vs 0x578c10）。"}
  - {target: 0x0A, status: hypothesis, text: "- `<br>` 相当強制改行トークン = 0x0A 挿入: **[確定(命令)]**（`0x585156: mov BYTE PTR [esi+ebp*1],0xa`）。"}
  - {target: 0x584fe1, status: hypothesis, text: "- 「タグを幅 0 で飛ばす / タグ内で切らない」の組版本体への反映: **[部分確定]**（正規化ルーチン `0x584fe1` の呼出元が `0x57a5xx` で、`0x578c10` からの連結を本 dump 範囲で確認できず）。"}
  - {target: 0x58E870, status: hypothesis, text: "- 0x58E870 へ高さ引数が渡らないこと: **[確定(命令)]**（呼出は `mov ecx,this; call` のみ）。"}
  - {target: 0xFCA, status: hypothesis, text: "- 高さ側 trait = **0xFCA=height**（height が wrapwidth と対の縦 trait）: **[確定(命令)]**（`.rdata` 名前解決 + `0x58f62d` 等の getTraitFloat）。"}
  - {target: 0xFD6, status: hypothesis, text: "- 縦の折り返し制約が **wraplines(0xFD6)** で、height は出力: **[確定(命令)]**（`0x592834` で構造体へ、`0x592951` で書き戻し）。"}
  - {target: 0xFEF, status: hypothesis, text: "- pagecount(0xFEF) が出力で、行数/ページ数は組版戻り値: **[確定(命令)]**（`0x5928fe` setTraitFloat）/ 行数算定式は **[部分確定]**。"}
  - {target: 0xFD5, status: hypothesis, text: "- wraplimit(0xFD5): canon 通り **dead**（`0x5923fb` で読むが下流未使用扱い）。active とはしない。"}
  - {target: 0x576a30, status: hypothesis, text: "- 4（font 解決）: **[確定(命令)]**。finteger id（1 始まり）、`int(font-1.0)` を `fontmgr[0x576a30]->fonts[]` で解決。描画 0x58E870 は font 再解決せず（同一経路でない）。"}
  - {target: 0xa69810, status: hypothesis, text: "- exe の「`<br>`/`<font`/`face=` = 0 件」: 文字列読み取りの陽性対照として `0xa69810`=\"XML : error opening XML file : %s\"、`0xa6a494`=\"ishtml\"、`0xa6a4a0`=\"height\" を実読して一致。→ 0 件は読み取り失敗ではなく実在しない。"}
  - {target: 0xFEE, status: hypothesis, text: "- 「0xFEE(linecount) は登録以外に site 無し」: 隣接 id の pagecount(0xFEF)=`0x5928fe`、wraplines(0xFD6)=`0x592410` は読取/書込 site が検出できている（探索法が陽性を拾えることの対照）。linecount の 0 は手法の穴でない。"}
  - {target: 0x58ceb0, status: hypothesis, text: "- setter/getter 識別: `0x58ceb0`=`ret 8`（2 引数=setter）、`0x588bd0`=`ret 4`（1 引数=getter, `fld`/`fldz`）を命令で対照。"}
  - {target: 0x584fe1, status: hypothesis, text: "- HTML 正規化ルーチン（`0x584fe1` 付近、0x0A 挿入）と HTML 組版 `0x578c10` の**直接の呼出連結**。正規化の呼出元は `0x57a559`/`0x57c4f9`（`0x57a5xx`/`0x57c4xx`）で、0x578c10 からの直接 call は本 dump で未確認。`0x578c10` は objdump が 2 バイト desync（真の先頭 `0x578c10: 6a ff`=push -1、dump は `0x578c0e` からずれて `0x578c12` で再同期）しており、内部の完全追跡は未完。"}
  - {target: 0x0A, status: hypothesis, text: "- 「タグ文字が組版の幅計算で 0 幅になる」ことの最終確認（正規化後の 0x0A 分割と、タグ文字が幅計上から除外される段の連結）。"}
  - {target: 0xFEF, status: hypothesis, text: "- pagecount(0xFEF) が「総ページ数」か「1 ページ行数」か。値は構造体 `[esp+0x98]`（`0x578c10` 書込）由来だが、内部での算定式は未追跡。"}
  - {target: 0xFD6, status: hypothesis, text: "- wraplines(0xFD6) と実際の表示ボックス高さ（BookMenu の可視領域）の関係。pagination は行数上限で回しており、画面上のピクセル高さ上限との対応は別関数（描画 0x58E870 のクリップ `0xfa3`/`0xfa4`）側の可能性が残る。"}
  - {target: 0x58E870, status: hypothesis, text: "- 0x58E870 の役割の最終確定（描画かジオメトリ更新か）。`[esi+0x24]`（組版木）消費とクリップ trait 読取から描画系と推定するが、実描画 API 呼出の特定は未了（`推定:` 描画/ジオメトリ更新）。"}
値表: claims.tsv#44102-44185, targets.tsv

# AA レーン: BOOK テキスト折り返し / ishtml / height / font の RE（#120 系）

対象 exe: `/home/hirokikogarumai/zword/samples/Oblivion.exe`（md5 `cdd2f0c5eff198d4f26b7b5b54ce4930`）
objdump: `/tmp/opencode/objdump_text.txt`（md5 `e32d8669108dab85c334ce1a8d6f9f7c`、VA 表示）
ESM: `/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm`（md5 `1d276c84cbefb66cb420150801f49f3d`、開始時と終了時に `md5sum` で再照合一致）

## 事実

### 0. 前提の訂正（最重要・先に読む）

依頼文の「0xFCA=ishtml」は**誤り**。trait 名は exe 内の登録関数（`0x58a0a0` = 名前登録、`push <id>; push <名前addr>; mov ecx,<obj>; call 0x58a0a0`）のプッシュ対を `.rdata` の文字列に解決して確定した。実測（`push` ペア → 名前文字列 VA → 文字列）:

| trait id | 登録 site | 名前文字列 VA | 名前 | 取得命令 |
|---|---|---|---|---|
| 0x0FCA | 0x58ab1c | 0xa6a4a0 | **height** | `push 0xfca` |
| 0x0FCB | 0x58ae4c | 0xa6a2f0 | **width** | `push 0xfcb` |
| 0x0FD2 | 0x58afc2 | 0xa6a214 | zoom | |
| 0x0FD3 | 0x58aafa | 0xa6a4b0 | font | |
| 0x0FD4 | 0x58ae7f | 0xa6a2cc | wrapwidth | |
| 0x0FD5 | 0x58ae5d | 0xa6a2e4 | wraplimit | |
| 0x0FD6 | 0x58ae6e | 0xa6a2d8 | wraplines | |
| 0x0FD7 | 0x58abd7 | 0xa6a434 | pagenum | |
| 0x0FD8 | 0x58ab3e | 0xa6a494 | **ishtml** | |
| 0x0FEE | 0x58ab60 | 0xa6a480 | linecount | |
| 0x0FEF | 0x58abc6 | 0xa6a43c | pagecount | |

`.rdata` 実ダンプ（`0xa6a494`="ishtml" / `0xa6a4a0`="height" / `0xa6a4b0`="font" / `0xa6a2cc`="wrapwidth" / `0xa6a43c`="pagecount"）を Python で直接読んで確認済み。

→ **ishtml = 0xFD8、height = 0xFCA**。依頼の「2 の ishtml 分岐」は 0xFD8、「3 の高さ」は 0xFCA で読み替えた。以後この対応で報告する。

補助: trait アクセサの実体（命令で確定）
- `0x588bd0` = **getTraitFloat(id)**。`mov eax,[ecx+0x18]`（trait 連結リスト先頭）→ `movzx ecx,WORD PTR [edx+0x18]`（id）を `cmp ecx,esi`、一致で `fld DWORD PTR [edx+0x4]`（値）、不一致で `fldz`（0.0）。`ret 4`。
- `0x58ceb0` = **setTraitFloat(id,val)**。`mov eax,[esp+0x4]`(id)→`call 0x58b220`(id でノード検索)→`fld DWORD PTR [esp+0x8]`(値)→`call 0x58ca00`(格納)。`ret 8`。
- `0x58ced0` = setTraitInt 系、`0x588c10` = getTraitString 系、`0x588b80` = trait 設定有無（bool）。

### 1. BOOK.DESC マークアップ census（PASS）

パーサ: TES4 レコードヘッダ 20B、**GRUP ヘッダ 20B**（`GRUP`+size+label+groupType+stamp(2)+unknown(2)。`0x1f6705` の size はヘッダ込み）。BOOK 群 1 個（file off 4925406）に 887 レコード。DESC を持つ 887 件のうち**ファイル順先頭 200 件**（ランダム無し）を対象。

- DESC 保有サンプル: **200 / 200**
- マークアップ文字を 1 個以上含む: **129 / 200**
- 出現数（200 件合計）:

| 文字列 | 件数 |
|---|---:|
| `<` | 2391 |
| `>` | 2391 |
| `&` | 5 |
| `<br` | 1583 |
| `<p` | 72 |
| `<font` | 103 |
| `<div` | 80 |
| `<img` | 0 |

判定: **マークアップ有り**。`<`=`>` が同数（2391）で対応タグ。`<br` が最多、`<img` は 0。実例 3 件（先頭 120 字、`cp1252` デコード原文）:

1. `FORMID 0x00093F39`（`<`11 `>`11 `<br`10 `<font`1）
   `<font face=5>\r\nExperiment Setup and Hypothesis<br>\r\nReptilian Appetite Conditioning<br>\r\n<br>\r\nI have raised these Baliw`
2. `FORMID 0x00093F36`（`<`11 `>`11 `<br`10 `<font`1）
   `<font face=5>\r\nExperiment Setup and Hypothesis<br>\r\nHunger vs. Shambles, with elven catalyst<br>\r\n<br>\r\nWhile generally `
3. `FORMID 0x00093F26`（`<`5 `>`5 `<br`4 `<font`1）
   `<font face=5>\r\nExperiment Setup and Hypothesis<br>\r\nWeek-old blood<br>\r\n<br>\r\nI have paired up a hound and shambles of e`

→ BOOK 本文は `<font face=N>` と `<br>` を常用する HTML 文字列。生の `\r\n` も併存。

### 2. ishtml(0xFD8) の実挙動（[確定(命令)] + [部分確定]）

0xFD8 の **reader は 1 site のみ**（登録以外）: `0x592493`。
- `0x592493: push 0xfd8 / mov ecx,esi / call 0x588bd0`（getTraitFloat）
- `0x5924a3: fcomp DWORD PTR ds:0xa2faa8`（= 0.0、実測 `0x00000000`）
- `0x5924ab: mov BYTE PTR [esp+0x17],0x1` → `0x5924b2: test ah,0x41; je 0x5924bb` で `[esp+0x17]` を 0/1 に。= **ishtml > 0.0 で html フラグ ON**。

分岐（唯一の判定）: `0x5926a4: cmp BYTE PTR [esp+0x17],bl(0) / jne 0x592784`
- **ishtml==0 → 0x5926bc 経路**: `push 0xdc; call 0x401f00`(alloc) でレイアウト物を確保し、`0x592714: call 0x576670`（フォント obj の**プレーン組版メソッド**）。タグ処理なし。
- **ishtml!=0 → 0x592784 経路（HTML）**: alloc 後、要求構造体（`lea eax,[esp+0x70]` を push、`0x592860`）を作り、`0x5928a4: call 0x578c10`（フォントマネージャの **HTML 組版メソッド**）。構造体には wrapwidth→`[esp+0x88]`、wraplines→`[esp+0x8c]`、wraplimit→`[esp+0x94]` を格納（下記 3 節）。

タグ扱い（[部分確定]、命令で確認した変換規則）:
- exe に**文字列 `<br>` / `<font` / `face=` は 0 件**（grep 実測 0）。→ タグ名は文字列一致ではなく**文字走査**で処理する。
- マークアップ正規化ルーチン（本体は `0x584fe1` 付近、呼出元は `0x57a5xx`）: `0x585032`〜`0x58503f` で入力の TAB(0x09)/LF(0x0A)/CR(0x0D) を**捨て**、`0x5850a0`〜`0x5850e0` で**連続空白の圧縮**と ` />` の前詰め、`0x5850f9`〜`0x58511a` で `<!-- -->` **コメント除去**、`0x585124` で直後 `/` を見て閉じタグ判定。
- 決定打: `0x585156: c6 04 2e 0a  mov BYTE PTR [esi+ebp*1],0xa` — **`>` でタグが閉じた直後に出力バッファへ 0x0A(LF) を 1 バイト書き込む**（`[esp+0x16]` フラグが立った時）。= タグ境界が改行トークンになる。
- ⇒ **`<br>` 相当の強制改行トークンは「0x0A の挿入」**（専用文字列比較ではない）。タグは幅を持たず（文字は走査で飛ばされ 0x0A に置換される方向）、`<` `>` の前後で `sub esi,1`（`0x5850dd`/`0x5850f3`）してタグ内分割を避ける作り。ただしこの正規化ルーチンの呼出元は `0x57a5xx` で、上記 0x578c10(HTML 組版) からの直接呼出は本 dump 範囲では確認できず、組版本体への連結は [未確認]（下記）。

### 3. 折り返しボックスの高さ側（最優先・[確定(命令)] + [部分確定]）

**(a) 0x58E870 には高さ引数が渡らない。** 0x58E870(`0x58e870`〜`0x58fa9f` 付近) の呼出は全て `mov ecx,<this>; call 0x58e870` の形で、`this`(ecx) 以外の引数が無い。実例 2 本:
- `0x57d506`: `0x57d503: mov ecx,DWORD PTR [esi+0x1c]` → `0x57d506: call 0x58e870`
- `0x57da52`: `0x57da4f: mov ecx,DWORD PTR [esi+0x1c]` → `0x57da52: call 0x58e870`
→ **幅/高さは「スタック引数でもレジスタ引数でもなく」、関数内で trait から読む**。0x58E870 は自前で `[esi+0x24]`（組版済みテキスト木）を読み、height/width/zoom を trait 取得して変換行列を組む（描画/ジオメトリ更新）。

**(b) 高さ側の正体 = trait 0xFCA=height（読み取り）**。0x58E870 内で height を **getTraitFloat** で読む site:
- `0x58ee8b: push 0xfca / mov ecx,esi / call 0x588bd0` → `fstp [esp+0x24]`
- `0x58f62d: push 0xfca ... call 0x588bd0`
- `0x58f786: push 0xfca ... call 0x588bd0`
これらは font メトリクス（`0x588c50`/`0x588cf0`）と `fadd`/`fmul` して変換・スケール値に合成する（例 `0x58f639: fadd [esp+0x24]` / `0x58f640: fmul [esp+0x24]`）。**height は「消費される入力」であり、対になる wrapwidth と同じく trait から来る**（ただし 0x58E870 では描画スケール用途）。

**(c) 実際の折り返し制約は「行数」側**。折り返し本体は関数 `0x592390`（pagination/組版ビルド。`sub esp,0x98` で開始、end 0x592a46 付近）で、trait を次のように読む（getTraitFloat `0x588bd0` → 浮動→整数 `0x9828c0`）:
- `0x5923e6: push 0xfd4`(wrapwidth) → `0x5923f6 call 0x9828c0` → `[esp+0x20]`
- `0x5923fb: push 0xfd5`(wraplimit) → `[esp+0x30]`（canon で dead。読んで構造体へ渡すが下流で使われない扱い。active とはしない）
- `0x592410: push 0xfd6`(wraplines) → `[esp+0x2c]`
- `0x592482: push 0xfd7`(pagenum) → `[esp+0x34]`（入力ページ番号）
HTML 経路の要求構造体（base `esp+0x70`）へ:
- `0x5927dd`/`0x5927ef`: wrapwidth → `[esp+0x88]`（0 なら `0x7fffffff` に）
- `0x592822`/`0x592834`: **wraplines → `[esp+0x8c]`**（0 なら `0x7fffffff`）
- `0x592848`/`0x592851`: wraplimit → `[esp+0x94]`
→ **縦方向の制約は「行数(wraplines=0xFD6)」**。タイル `height`(0xFCA) を高さ上限として読む site はこの関数には無い。

**(d) width/height は「出力」**（組版結果を trait へ書き戻す）。関数末尾で setTraitFloat(`0x58ceb0`) を使う:
- `0x592933`〜`0x592942`: `fild [esp+0x1c]` を積み、`0x59293d: push 0xfcb / call 0x58ceb0` = **width を書く**
- `0x592947`〜`0x592956`: `fild [esp+0x2c]` を積み、`0x592951: push 0xfca / call 0x58ceb0` = **height を書く**
→ **height(0xFCA) は「測った結果を書き戻す出力」**。入力の高さ上限ではない。

**(e) pagecount(0xFEF) は「入力でなく出力」**。読み取り site は無く、`0x5928fe: push 0xfef / call 0x58ceb0` で**値を書く**（値は `0x5928e5: fild [esp+0x98]` の構造体フィールド = HTML 組版 `0x578c10` が要求構造体へ書き込んだ計算結果）。→ 「何行/何ページ入るか」は**フォント組版エンジンの戻り値**であり、タイル height trait から得ていない。[部分確定]（pagecount が「1 ページの行数 × ページ数」のどちらを表すかは組版 `0x578c10` 内部依存で未確認）。

補足: zoom(0xFD2) は 0x58E870 内でのみ読まれ（`0x58eb1a`/`0x58ebb2`/`0x58efcf` で `push 0xfd2; call 0x588bd0`）、pagination `0x592390` では読まれない。→ **zoom は描画/スケール側、折り返し計算側ではない**。

### 4. font(0xFD3) の解決（[確定(命令)]）

- 値の型: **数値 id（1 始まり）**。読取は getTraitFloat: `0x59243a: push 0xfd3 / call 0x588bd0` →（等値特例処理後）`0x592465: fstp [esp+0x18]`。
- 解決式（`0x592469`〜`0x59247f`）:
  - `0x592469: fld [esp+0x18]`
  - `0x59246d: fsub QWORD PTR ds:0xa2f928`（= **1.0**、実測 `000000000000f03f`）→ `font - 1.0`
  - `0x592473: call 0x9828c0`（float→int）→ `edi = int(font - 1)`
  - `0x59247a: call 0x576a30`（**フォントマネージャ取得**。singleton `ds:0xb3a6bc`、未生成なら `0x576420` で構築）
  - `0x59247f: mov ebp,DWORD PTR [eax+edi*4]` → **`fontmgr->fonts[font-1]` = フォント obj（以後 ebp として組版に使用）**
- ⇒ font 値は**名前文字列でなく 1-based の整数インデックス**。解決関数は `0x576a30`（マネージャ）+ 配列添字。
- 描画側との関係（1 行）: **描画/ジオメトリ関数 0x58E870 は `0x576a30`/`0x576670`/`0x578c10` を一切呼ばず、font trait(0xFD3) も読まない**（0x58e870 範囲で grep 0）→ **font の解決は組版時（0x59243a→0x576a30）に一度だけ行われ、描画は組版済み `[esi+0x24]` を消費する**（描画側で再選択しない＝同一経路ではない）。

## 判定

- 1（BOOK.DESC census）: **PASS**。200 件中 129 件がマークアップ有り、`<br`=1583・`<font`=103・`<img`=0。
- 2（ishtml 分岐）:
  - ishtml id と reader、分岐条件、2 経路の別: **[確定(命令)]**（0xFD8 / 0x592493 / 0x5926a4 / 0x576670 vs 0x578c10）。
  - `<br>` 相当強制改行トークン = 0x0A 挿入: **[確定(命令)]**（`0x585156: mov BYTE PTR [esi+ebp*1],0xa`）。
  - 「タグを幅 0 で飛ばす / タグ内で切らない」の組版本体への反映: **[部分確定]**（正規化ルーチン `0x584fe1` の呼出元が `0x57a5xx` で、`0x578c10` からの連結を本 dump 範囲で確認できず）。
- 3（折り返し高さ）:
  - 0x58E870 へ高さ引数が渡らないこと: **[確定(命令)]**（呼出は `mov ecx,this; call` のみ）。
  - 高さ側 trait = **0xFCA=height**（height が wrapwidth と対の縦 trait）: **[確定(命令)]**（`.rdata` 名前解決 + `0x58f62d` 等の getTraitFloat）。
  - 縦の折り返し制約が **wraplines(0xFD6)** で、height は出力: **[確定(命令)]**（`0x592834` で構造体へ、`0x592951` で書き戻し）。
  - pagecount(0xFEF) が出力で、行数/ページ数は組版戻り値: **[確定(命令)]**（`0x5928fe` setTraitFloat）/ 行数算定式は **[部分確定]**。
  - wraplimit(0xFD5): canon 通り **dead**（`0x5923fb` で読むが下流未使用扱い）。active とはしない。
- 4（font 解決）: **[確定(命令)]**。finteger id（1 始まり）、`int(font-1.0)` を `fontmgr[0x576a30]->fonts[]` で解決。描画 0x58E870 は font 再解決せず（同一経路でない）。

## 陰性対照

- census の「`<img`=0」: 同一カウンタで `<br`=1583・`<font`=103 を数えている（計数器が 0 で緑になる計器でないことの対照）。`<`=2391 と `>`=2391 が一致し、走査が両方向で作用していることも確認。
- exe の「`<br>`/`<font`/`face=` = 0 件」: 文字列読み取りの陽性対照として `0xa69810`="XML : error opening XML file : %s"、`0xa6a494`="ishtml"、`0xa6a4a0`="height" を実読して一致。→ 0 件は読み取り失敗ではなく実在しない。
- 「0xFEE(linecount) は登録以外に site 無し」: 隣接 id の pagecount(0xFEF)=`0x5928fe`、wraplines(0xFD6)=`0x592410` は読取/書込 site が検出できている（探索法が陽性を拾えることの対照）。linecount の 0 は手法の穴でない。
- setter/getter 識別: `0x58ceb0`=`ret 8`（2 引数=setter）、`0x588bd0`=`ret 4`（1 引数=getter, `fld`/`fldz`）を命令で対照。

## 未確認

- HTML 正規化ルーチン（`0x584fe1` 付近、0x0A 挿入）と HTML 組版 `0x578c10` の**直接の呼出連結**。正規化の呼出元は `0x57a559`/`0x57c4f9`（`0x57a5xx`/`0x57c4xx`）で、0x578c10 からの直接 call は本 dump で未確認。`0x578c10` は objdump が 2 バイト desync（真の先頭 `0x578c10: 6a ff`=push -1、dump は `0x578c0e` からずれて `0x578c12` で再同期）しており、内部の完全追跡は未完。
- 「タグ文字が組版の幅計算で 0 幅になる」ことの最終確認（正規化後の 0x0A 分割と、タグ文字が幅計上から除外される段の連結）。
- pagecount(0xFEF) が「総ページ数」か「1 ページ行数」か。値は構造体 `[esp+0x98]`（`0x578c10` 書込）由来だが、内部での算定式は未追跡。
- wraplines(0xFD6) と実際の表示ボックス高さ（BookMenu の可視領域）の関係。pagination は行数上限で回しており、画面上のピクセル高さ上限との対応は別関数（描画 0x58E870 のクリップ `0xfa3`/`0xfa4`）側の可能性が残る。
- 0x58E870 の役割の最終確定（描画かジオメトリ更新か）。`[esi+0x24]`（組版木）消費とクリップ trait 読取から描画系と推定するが、実描画 API 呼出の特定は未了（`推定:` 描画/ジオメトリ更新）。
