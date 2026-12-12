# Construction Set 1.2.404 — 作者側の改行表現（傍証）

対象: `C:\Program Files (x86)\Steam\steamapps\common\Oblivion\TESConstructionSet.exe`
（7.1 MB、PE32、インストール済み）

これは**作者ツール**であり、ゲームの描画コードは持たない。ここから取れるのは
「作者が改行をどう表現していたか」だけである。

## 1. CS は CRLF を `<br>` に変換する（命令）

ファイルオフセット `0x1178e4` 付近（.text）:

```
... 80 3c 30 0d        cmp  byte [eax+esi],0Dh     ; CR
... 75 0a              jne  ...
... 80 7c 30 01 0a     cmp  byte [eax+esi+1],0Ah   ; LF
... 75 03              jne  ...
... 83 c2 04           add  edx,4                  ; 置換で 4 バイト増える
... c7 01 3c 62 72 3e  mov  dword [ecx],'<br>'     ; "<br>"
```

- **CRLF（0D 0A）の 2 バイトを `<br>`（4 バイト）に置換**するコード。
- 逆方向（`<br>` を CRLF に戻す比較）は exe 内に **0 件**
  （`3d 3c 62 72 3e` と `c7 01 0d 0a` の検索が空）。片方向の整形。

## 2. BookExport（作者ツール側の機能）

同じ exe に文字列:

```
BookExport\%s.txt
BookExport - Full Text.txt
BookExport\*.txt
Exporting book %s
Importing books...Done!
Could not find book with editor ID %s during import
<div align="left">
```

- CS は本をテキストへ書き出すとき `<div align="left">` を先頭に付け、改行を `<br>` にする。
- つまり CS の世界では **改行 ⇔ `<br>`** が等価（整形表現として）。

## 3. BOOK のフラグ表記（部分）

フィールド名テーブル（`0x52e16c` 付近）に `Teaches` の直後 `Scroll` がある。
BOOK ダイアログのフラグ名としては「Scroll」相当。**bit0 = Scroll の裏取りになり得る**
が、ダイアログ資源との対応はまだ取っていない（`[部分確定]`）。

## 4. この傍証から言えること / 言えないこと

- 言える: 作者は改行を **CRLF** で保存し、CS の整形出力はそれを **`<br>`** にする。
  よってゲーム側は「CRLF も `<br>` も改行」として扱う必要がある（片方だけなら
  CS の出力と ESM で見え方が変わる）。
- 言える: したがって `0x58dd8f`（空バッファなら区切りを出さない）の**畳み込み**が
  無いと `<br>` + CRLF が二重改行になる。CS の傍証は畳み込みの存在を間接的に支える。
- 言えない: `<br>` と `<div>`/`<p>` が同じ値か（`0x58d2f0` の種別書き換えの意味）。
- 言えない: 連続 `<br><br>` が 2 改行か 1 改行か（畳み込みの適用範囲）。


## 1a. インポート側の `<br>` 扱い（追記）

`BookExport\*.txt` を読む関数（VA `0x517670` 付近）の実命令:

```
517868  cmp  byte [eax+esi],0Dh      ; 1 パス目: CRLF を数えて +4 バイト/個を確保
51786e  cmp  byte [eax+esi+1],0Ah
517875  add  edx,4
...
5178d7  cmp  byte [eax+esi],0Dh      ; 2 パス目: 同じ位置で
5178dd  cmp  byte [eax+esi+1],0Ah
5178e4  mov  dword [ecx],'<br>'      ; "<br>" を書き、
5178ea  add  ecx,4
5178ed  mov  dl,[eax+esi]            ; 元の文字（CR）も続けてコピー
5178f0  mov  [ecx],dl
```

- インポートは**タグを捨てていない**。逆に、テキストファイルの CRLF の位置へ
  **`<br>` を挿入**し、元の CR/LF もそのまま残す（`<br>` + CRLF）。
- したがって「逆変換が 0 件だから `<br>` は改行」という論法は使わない。
  ここで言えるのは **CS が改行位置に `<br>` を置く**（作者側の等価表現）まで。
- `<br>` + CRLF が 2 改行にならないためには、ゲーム側の畳み込み（`0x58dd8f`）が要る。

## 使い道の限定（1 行）

CS は**作者側の表現の傍証とレコード定義の裏取り**に限る。描画・折り返し・行送りは
ゲーム exe が正典で、CS のプレビューは当てにしない。

## 導入物と戻し方

- インストール先: `C:\Program Files (x86)\Steam\steamapps\common\Oblivion\`
- 追加された主なファイル: `TESConstructionSet.exe`（7.1 MB、PE32）
- スタートメニュー: `Bethesda Softworks\Oblivion\The Elder Scrolls Construction Set.lnk`
- 戻し方: 同フォルダの `Uninstall Construction Set.lnk`（または
  `appwiz.cpl` の「Oblivion - Construction Set」）で削除。

## canon の不変確認（同日）

```
Oblivion.exe       cdd2f0c5eff198d4f26b7b5b54ce4930  (7,898,624 B)
Data/Oblivion.esm  1d276c84cbefb66cb420150801f49f3d  (277,504,985 B)
```

CS の追加後も正典は不変。

## 未確認

- CS の BOOK ダイアログ資源と `Scroll` 文字列の対応（bit0 の正式名）。
- ゲーム側 `0x58d2f0` の種別 `0x1E/0x14/0x23/0x19` の幅（t#261.4）。

## 訂正（2026-12-12 夜）— `0x1178e4` と `0x5178e4` は同じ関数。インポートを読んでいた

指摘どおり、ファイルオフセット `0x1178e4` は VA `0x5178e4`（`0x400000 + off`）。
前節で「同じ関数をもう一度読んだ」わけではなく、**最初から同じ関数**を、
片やオフセット、片や VA で参照していた。この関数は **インポート**（`BookExport\*.txt`
→ DESC）で、呼び手は `0x41b329` の 1 箇所。

### エクスポート側はタグを落とす（VA `0x5172b0` 付近）

```
517550  cmpb $0x3c,(%edi)        ; '<'
517555  push $3 / push "img"     ; 次の 3 バイトと比較
517563  call strncmp
51756d  jne  5175be              ; "<img" 以外 -> タグ内スキップ（bl=1）
51756f  xor  %bl,%bl             ; "<img" のときだけ bl=0 に戻して
51757f  ... 1 バイト書き出し      ; タグをそのまま書く
5175be  cmpb $0x3e,(%edi)        ; '>' でタグ終了
5175c3  xor  %bl,%bl
```

- **`<img ...>` 以外のタグは 1 文字も書かない**（`<br>` も `<font>` も消える）。
- 改行はタグではなく **DESC 内の CRLF がそのまま txt に移る**（`\r`/`\n` は '<' ではない）。

### 往復の意味

```
DESC:  "...<br>\r\n<br>\r\n..."
export -> txt:  "...\r\n\r\n..."          （<br> は消える）
import -> DESC: "...<br>\r\n<br>\r\n..."  （CRLF の前に <br> を再挿入）
```

- **`<br>` は CRLF から機械生成される目印**で、改行の実体は CRLF 側。
- これは検体の分布（`<br>` の直後が CRLF のものが 14,260/14,745）と整合する。
- `<br>` が CRLF なしで現れる 239 件は、この往復の外（手打ち等）で入ったもの。

### 実装への含意（まだ変更しない）

- `stripMarkup` は「`<br>` を改行に置換」ではなく **タグを一律除去し、改行は CRLF/LF に
  任せる**方が原作のモデルに合う（`<br>\r\n` の二重改行が消える）。
- ただし `<br>` 単独 239 件は融合する（例: `Madness<br> Volume VI`）。
  この 239 件が原作で改行されるかは、**描画側の種別消費**（`261.4`）で決める。
  ここを推定で潰さない。

### 残る未確定

- `<br>` 単独が改行か（239 件）。
- 種別 `0x0A/0x0F` → `0x1E/0x23`（もしくは `0x14/0x19`）の選択子は
  **trait 範囲**（`[node+0x10]` が `0x7D1..0x7EB` / `0xFA1..0x1001` / `0x2710`）で、
  タグ名ではない（`0x58d8b6` 付近）。この事実は `261.5` の答えの一部:
  `<br>` と `<div>`/`<p>` は名前で区別されない。
