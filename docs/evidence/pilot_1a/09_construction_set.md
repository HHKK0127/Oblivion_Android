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

## 未確認

- CS の BOOK ダイアログ資源と `Scroll` 文字列の対応（bit0 の正式名）。
- ゲーム側 `0x58d2f0` の種別 `0x1E/0x14/0x23/0x19` の幅（t#261.4）。
