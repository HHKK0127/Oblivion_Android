# 裁定 — 原作は本文中の生の CR/LF を捨てる（`\r` 行は port の欠陥）

日付: 2026-12-11 / 対象 `Oblivion.exe` 1.2.0.416（`md5 e32d8669108dab85c334ce1a8d6f9f7c`）
読み方: zword（`path=/home/hirokikogarumai/zword/samples/Oblivion.exe`、VA 表示）

`03_1a_wrap.md` で残した「`\r` だけの行が出る」の裁定。**推定ではなく命令で決めた。**

## 1. 命令 — HTML 正規化 `0x584f10` は 0x09/0x0A/0x0D を出力に書かない

`0x584f10` は HTML を素テキストへ落とす走査で、`<br>` に 0x0A を書く
（`0x585156: c6 04 2e 0a  mov byte ptr [esi+ebp],0Ah`）一方、生の空白類は
「出力に書かずに次へ」へ飛ばす。

```
58502b: 8a 0c 0f        mov  cl,[edi+ecx]      ; 入力文字
58502e: 3a cb           cmp  cl,bl             ; bl = 0
585030: 74 3c           je   58506e            ; NUL -> 終了
585032: 80 f9 09        cmp  cl,9              ; TAB
585035: 74 2e           je   585065            ; -> 書き込みを飛ばす
585037: 80 f9 0a        cmp  cl,0Ah            ; LF
58503a: 74 29           je   585065            ; -> 書き込みを飛ばす
58503c: 80 f9 0d        cmp  cl,0Dh            ; CR
58503f: 74 24           je   585065            ; -> 書き込みを飛ばす
...
585065: 83 c7 01        add  edi,1             ; 入力を 1 進めるだけ
585068: 3b 7c 24 20     cmp  edi,[esp+20h]
58506c: 72 b9           jb   585027            ; 継続
```

出力へ書く 2 経路はこれだけ:

```
585133: 8a 1c 0f        mov  bl,[edi+ecx]      ; 通常文字
58513b: 88 1c 2e        mov  [esi+ebp],bl
585136: 83 44 24 18 01  add  dword ptr [esp+18h],1   ; 出力文字数

585156: c6 04 2e 0a     mov  byte ptr [esi+ebp],0Ah  ; <br> 由来の改行
```

- `0x09`/`0x0A`/`0x0D` は `0x585065` へ分岐し、`0x58513b` の格納を通らない
  → **生の改行は本文から消える**。改行はタグ（`<br>` 等）が作る。
- `[確定(命令)]`（`0x585032`/`0x585037`/`0x58503c` の分岐先が同一 `0x585065`、
  格納点 `0x58513b` は飛ばされる）。`0x580d25` の `cmp ebp,0Ah` 系は
  **制御コード→グリフ index の表**（0x0A→0xFF8、0x0D→0xFFB…）で、改行判定ではない。

## 2. データ — 検体の CRLF は必ずタグの後ろにある

`Oblivion.esm` の DESC を `\r\n` で割った実物:

```
0x0008DC4A  Crumpled Piece of Paper
  [0] '<font face=1>[blank crumpled piece of paper with a line written in a trembling hand]<br>'
  [1] '<br>'
  [2] '<font face=5>I shall lie here in the dark waiting for death<br>'

0x0006B5C0  Letter
  [0] "<FONT face=5>I can't wait to see you tonight. ... be together forever.<br>"
  [1] '<br>'
  [2] '<div align="right">Your True Love'
```

CRLF は `<br>` の直後（またはタグ間）にだけ現れる。つまり **CRLF は書式であり、
改行の意味を持たない**。原作どおりに CR/LF を捨てると、改行は `<br>` の数だけになる。

## 3. port の現状との差

`stripMarkup` は `<br` で `\n` を積んだうえ、元の `\r\n` をそのまま残す。

```
"…hand]<br>\r\n<br>\r\n<font…>I shall…<br>"
  -> "…hand]\n" + "\r\n" + "\n" + "\r\n" + "I shall…\n"
  -> 改行 7 個（本来は <br> 3 個 = 改行 3 個）
```

実測ログの `\r` 行（`wrapline 2 72 73 21.51` / `wrapline 4 75 76 21.51`、
`0x0006B5C0` の 3/5 行目）がこれ。**原作より改行が増え、行数・ページ数が水増しされる**。

## 4. 決定（実装はまだ）

- 裁定: **`stripMarkup` で生の `\r` と `\n` を出力しない**（`\n` はタグ由来のみ）。
  これで `\r` 行が消え、検体 1 は 6 行 → 4 行、検体 2 は 8 行 → 5 行になる見込み
  （**見込みであって実測ではない**）。
- **実装しない理由**: 2026-12-11 19:30 JST に端末が adb から消え、変更後の
  `wrapline` を実機で取り直せない。測っていない変更を通しにしない。
  端末復帰後に「実装 → 3 冊再走 → オラクル（同じく CR/LF を捨てるモデル）→ 陰性対照」
  まで 1 セットで行う。
- オラクル側も同じモデルへ揃える。**モデルの根拠はこの節の命令**であり、
  port の実装ではない。

## 5. 未確認

- `<div>` / `<p>` をブロック境界として改行にするかは未裁定（今回の対象外）。
  検体 2 の `div align="right"` の前に `<br>` が 2 個あるので、1a-2 で
  「div が改行を出すか」を同じ関数（`0x584f10` のタグ分岐）で確認する。
- 上記の行数（6→4、8→5）は**計算上の見込み**。実機ログで確認していない。
