id: v922
title: v922 — 連続区切りの畳み込み（0x58dd8f / 0x58ddc8 と book の 0x5787f5）
claim: [部分確定]（book 本文が 0x58dbd0 を通るという文献上の未確定は残るが、
status: confirmed
kind: 確定
targets: 0x58dd8f, 0x577c10, 0x58dbd0, 0x58ddc8, 0x577f05, 0x577f29, 0x6987F, 0x577f25, 0x5787f5, 0x578826, 0x58e1cb, 0x590420
evidence: 確定(命令), 部分確定
created: 2026-12-15
split: none
claims:
  - {target: 0x58dd8f, status: hypothesis, text: "# v922 — 連続区切りの畳み込み（0x58dd8f / 0x58ddc8 と book の 0x5787f5）"}
  - {target: 0x58dd8f, status: hypothesis, text: "`<hr><hr>` が 6→5 改ページになるのは `0x58dd8f` の空バッファ畳み込みか。"}
  - {target: 0x58dd8f, status: hypothesis, text: "`0x58dd8f` の呼び出し条件と `0x58ddc8` のクリアが何を消すかを読み、"}
  - {target: 0x58dd8f, status: hypothesis, text: "### 1. `0x58dd8f` / `0x58ddc8` の実体 [確定(命令)]"}
  - {target: 0x58dbd0, status: hypothesis, text: "`/mnt/d/re/objdump_text.txt` の `0x58dbd0`（`0x590420` から呼ばれるメニュー XML の"}
  - {target: 0x20, status: hypothesis, text: "58dd86  cmp    al,0x20              ; 文字 <= 空白（space/TAB/LF/CR）"}
  - {target: 0x58ddcf, status: hypothesis, text: "58dd88  ja     0x58ddcf             ; 0x20 超はタグ名バッファへ"}
  - {target: 0x3c, status: hypothesis, text: "58dd8a  cmp    BYTE PTR [esp+0x3c],0 ; タグ名バッファの先頭が 0 か"}
  - {target: 0x58e1cb, status: hypothesis, text: "58dd8f  je     0x58e1cb             ; 空なら文字を捨てて継続"}
  - {target: 0x17, status: hypothesis, text: "58dd95  cmp    BYTE PTR [esp+0x17],0 ; 閉じタグか"}
  - {target: 0x58d2f0, status: hypothesis, text: "58ddc3  call   0x58d2f0             ; 区切りトークンを emit"}
  - {target: 0x3c, status: hypothesis, text: "- `[esp+0x3c]` は**タグ名バッファ**（`<` の後、`0x58dd34` で `edi=1`（タグ内）にして"}
  - {target: 0x58dde2, status: hypothesis, text: "`0x58dde2` で 1 文字ずつ `[esp+esi+0x3c]` に書く）。`0x58dd8f` は「タグ内で"}
  - {target: 0x58ddc8, status: hypothesis, text: "タグ名バッファが空の間に来た空白文字を捨てる」分岐。`0x58ddc8` が消すのは"}
  - {target: 0x3c, status: hypothesis, text: "以降の空白は `[esp+0x3c]==0` → `0x58dd8f je 0x58e1cb` で捨てられる。"}
  - {target: 0x58dbd0, status: hypothesis, text: "- `0x58dbd0` の呼び出し元は `0x590451`（`0x590420` 内、メニュー XML ファイル読込）。"}
  - {target: 0x577c10, status: hypothesis, text: "book 本文のタグ解析は `0x577c10` 系（`0x577ef4..0x578826`）で別関数。"}
  - {target: 0x577c10, status: hypothesis, text: "### 2. book の区切りは `0x577c10` のカウンタ/フラグ [確定(命令)]"}
  - {target: 0x5787bd, status: hypothesis, text: "0x5787bd..0x5787d4  BR : add dword [esp+0x18], 1"}
  - {target: 0x5787d9, status: hypothesis, text: "0x5787d9..0x5787f0  P  : add dword [esp+0x18], 2"}
  - {target: 0x5787f5, status: hypothesis, text: "0x5787f5..0x578826  HR :"}
  - {target: 0x7fffffff, status: hypothesis, text: "wraplimit == 0x7fffffff : add dword [esp+0x18], 2"}
  - {target: 0x34, status: hypothesis, text: "else (book, finite)     : mov byte [esp+0x34], 1 ; mov [esp+0x18], 0"}
  - {target: 0x577f05, status: hypothesis, text: "次の可視文字 (0x577f05..0x577f29):"}
  - {target: 0x577f05, status: hypothesis, text: "0x577f05  mov edx,[esp+0x34] ; mov eax,[esp+0x18]"}
  - {target: 0x577f0d, status: hypothesis, text: "0x577f0d..0x577f20  push edx ; push eax ; call 0x577060 ; append"}
  - {target: 0x577f25, status: hypothesis, text: "0x577f25  mov [esp+0x18], 0"}
  - {target: 0x577f29, status: hypothesis, text: "0x577f29  mov [esp+0x34], 0"}
  - {target: 0x18, status: hypothesis, text: "- 区切りカウンタ `[esp+0x18]` は **加算のみ**で、連続タグ間でクリアされない。"}
  - {target: 0x577f25, status: hypothesis, text: "可視文字を append した時に初めて `0x577f25` で 0 に戻る。よって"}
  - {target: 0x34, status: hypothesis, text: "- ページフラグ `[esp+0x34]` は book の `<hr>` で 1 を書き、可視文字 append 後の"}
  - {target: 0x577f29, status: hypothesis, text: "`0x577f29` で 0 に戻る **1 回限り**のフラグ。`<hr><hr>` は 2 個目の `<hr>` が"}
  - {target: 0x6987F, status: hypothesis, text: "発生する強制改ページは **1 回**。これが `0x6987F` の 6 個→5 改ページの原因で、"}
  - {target: 0x58dd8f, status: hypothesis, text: "`0x58dd8f`（0x58dbd0 のタグ名バッファ）ではない。"}
  - {target: 0x577f05, status: hypothesis, text: "- 可視文字が来ない末尾の連続区切りは `0x577f05` を通らないため出ない。"}
  - {target: 0x577c10, status: hypothesis, text: "### 3. 区切り種別ごとの畳み込み [確定(命令)]＋[部分確定]（book の 0x577c10 経路）"}
  - {target: 0x58dd8f, status: hypothesis, text: "入力            0x58dd8f の影響   book 0x577c10 の結果           oracle/app の現行モデル"}
  - {target: 0x58dd8f, status: hypothesis, text: "- `0x58dd8f` は book 本文の連続区切り（`<br><br>` 等）には効かない。"}
  - {target: 0x6987F, status: hypothesis, text: "- `0x6987F` の `<hr><hr>` は 0x577c10 の one-shot フラグで 1 改ページに畳まれる。"}
  - {target: 0x6987F, status: hypothesis, text: "- `0x6987F` は `<hr>` 6 個、隣接ペア `<hr><hr>` 1 箇所。Lane I の oracle 再現で"}
  - {target: 0x58dd8f, status: hypothesis, text: "- `0x58dd8f` の効果が実際に出るのはメニュー XML のタグ内空白（例 `<font   face=5>`）。"}
  - {target: 0x577c10, status: hypothesis, text: "book 本文の `<br>`/`<p>`/`<hr>` は `0x577c10` を通り、`0x58dbd0` は通らない。"}
  - {target: 0x58dbd0, status: hypothesis, text: "[部分確定]（book 本文が 0x58dbd0 を通るという文献上の未確定は残るが、"}
  - {target: 0x58dd8f, status: hypothesis, text: "仮に通っても `0x58dd8f` はタグ名バッファの空白しか見ず、区切りカウンタは触らない）"}
  - {target: 0x58dd8f, status: hypothesis, text: "- 該当なし（畳み込みを入れない裁定。0x58dd8f の対象が区切りカウンタでないことを命令で確認）。"}
値表: claims.tsv#46964-47008, targets.tsv

# v922 — 連続区切りの畳み込み（0x58dd8f / 0x58ddc8 と book の 0x5787f5）

計測日: 2026-12-15。read-only（app/・端末・commit なし）。

## 質問

`<hr><hr>` が 6→5 改ページになるのは `0x58dd8f` の空バッファ畳み込みか。
`0x58dd8f` の呼び出し条件と `0x58ddc8` のクリアが何を消すかを読み、
`<br><br>` / `<p><p>` / 混在 / `<hr><hr>` に効くか表にする。

## 事実

### 1. `0x58dd8f` / `0x58ddc8` の実体 [確定(命令)]

`/mnt/d/re/objdump_text.txt` の `0x58dbd0`（`0x590420` から呼ばれるメニュー XML の
トークナイザ）内:

```text
58dd86  cmp    al,0x20              ; 文字 <= 空白（space/TAB/LF/CR）
58dd88  ja     0x58ddcf             ; 0x20 超はタグ名バッファへ
58dd8a  cmp    BYTE PTR [esp+0x3c],0 ; タグ名バッファの先頭が 0 か
58dd8f  je     0x58e1cb             ; 空なら文字を捨てて継続
58dd95  cmp    BYTE PTR [esp+0x17],0 ; 閉じタグか
...
58ddc1  mov    ecx,eax
58ddc3  call   0x58d2f0             ; 区切りトークンを emit
58ddc8  xor    esi,esi              ; タグ名バッファの書き込み位置 (esi) を 0
```

- `[esp+0x3c]` は**タグ名バッファ**（`<` の後、`0x58dd34` で `edi=1`（タグ内）にして
  `0x58dde2` で 1 文字ずつ `[esp+esi+0x3c]` に書く）。`0x58dd8f` は「タグ内で
  タグ名バッファが空の間に来た空白文字を捨てる」分岐。`0x58ddc8` が消すのは
  **バッファの書き込み位置 esi** であり、改行カウントやページフラグではない。
- 空白が続くと、最初の空白でタグ名トークンを emit して esi=0 に戻り、
  以降の空白は `[esp+0x3c]==0` → `0x58dd8f je 0x58e1cb` で捨てられる。
  つまり **メニュー XML のタグ内空白の連続を 1 区切りに畳む**処理。
- `0x58dbd0` の呼び出し元は `0x590451`（`0x590420` 内、メニュー XML ファイル読込）。
  book 本文のタグ解析は `0x577c10` 系（`0x577ef4..0x578826`）で別関数。

### 2. book の区切りは `0x577c10` のカウンタ/フラグ [確定(命令)]

```text
0x5787bd..0x5787d4  BR : add dword [esp+0x18], 1
0x5787d9..0x5787f0  P  : add dword [esp+0x18], 2
0x5787f5..0x578826  HR :
   wraplimit == 0x7fffffff : add dword [esp+0x18], 2
   else (book, finite)     : mov byte [esp+0x34], 1 ; mov [esp+0x18], 0
次の可視文字 (0x577f05..0x577f29):
  0x577f05  mov edx,[esp+0x34] ; mov eax,[esp+0x18]
  0x577f0d..0x577f20  push edx ; push eax ; call 0x577060 ; append
  0x577f25  mov [esp+0x18], 0
  0x577f29  mov [esp+0x34], 0
```

- 区切りカウンタ `[esp+0x18]` は **加算のみ**で、連続タグ間でクリアされない。
  可視文字を append した時に初めて `0x577f25` で 0 に戻る。よって
  `<br><br>` は +1+1=2、`<p><p>` は +2+2=4、`<br><p>` は 3 が保持される。
- ページフラグ `[esp+0x34]` は book の `<hr>` で 1 を書き、可視文字 append 後の
  `0x577f29` で 0 に戻る **1 回限り**のフラグ。`<hr><hr>` は 2 個目の `<hr>` が
  すでに 1 のフラグを再び 1 にし、カウンタを再び 0 にするだけ。次の可視文字で
  発生する強制改ページは **1 回**。これが `0x6987F` の 6 個→5 改ページの原因で、
  `0x58dd8f`（0x58dbd0 のタグ名バッファ）ではない。
- 可視文字が来ない末尾の連続区切りは `0x577f05` を通らないため出ない。

### 3. 区切り種別ごとの畳み込み [確定(命令)]＋[部分確定]（book の 0x577c10 経路）

```text
入力            0x58dd8f の影響   book 0x577c10 の結果           oracle/app の現行モデル
<br><br>        なし             n=2（2 改行、空行 1）           同じ（\n 2）
<p><p>          なし             n=4（4 改行、空行 3）           同じ（\n 4）
<br><p>         なし             n=3（3 改行、空行 2）           同じ（\n + \n\n）
<hr><hr> (book) なし             flag=1 を 2 回書く → 改ページ 1  同じ（\x01 2 回 → pending 1）
<hr> (scroll)   なし             n += 2 が 2 回 → n=4（空行 3）    同じ（\n\n 2 回）
```

- `0x58dd8f` は book 本文の連続区切り（`<br><br>` 等）には効かない。
  **oracle/app への畳み込み追加は不要**（現行の両方のモデルが上記の exe 挙動と一致）。
- `0x6987F` の `<hr><hr>` は 0x577c10 の one-shot フラグで 1 改ページに畳まれる。
  Lane I v917 の pages=6（<hr> 6 個、連続ペア 1 つで改ページ 5 回）と整合。

## 陰性対照

- `0x6987F` は `<hr>` 6 個、隣接ペア `<hr><hr>` 1 箇所。Lane I の oracle 再現で
  pages=6（5 改ページ）。app 実機で pages=6 / 行数を確認する（別途 08 に追記）。
- `0x58dd8f` の効果が実際に出るのはメニュー XML のタグ内空白（例 `<font   face=5>`）。
  book 本文の `<br>`/`<p>`/`<hr>` は `0x577c10` を通り、`0x58dbd0` は通らない。
  [部分確定]（book 本文が 0x58dbd0 を通るという文献上の未確定は残るが、
  仮に通っても `0x58dd8f` はタグ名バッファの空白しか見ず、区切りカウンタは触らない）

## 停止条件

- 該当なし（畳み込みを入れない裁定。0x58dd8f の対象が区切りカウンタでないことを命令で確認）。
