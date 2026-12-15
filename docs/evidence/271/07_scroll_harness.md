# 07 — scroll 準備: `<hr>` の挙動とハーネス分割

計測日: 2026-12-15。Oblivion.exe 1.2.0.416 の命令と 35 冊の実測から。

## 1. scroll の `<hr>`（0x578807..0x578826）

```text
5787f5  "<hr>" 判定（strcmp 0x98262d と 0xa68a9c）
578807  mov edx,[ebp+0xc]
57880a  cmp dword [edx+0x20],0x7fffffff      ; wraplimit が INT_MAX か
578811  jne 0x57881d                          ; book（有限）: 強制改ページ
578813  add dword [esp+0x18],0x2              ; scroll: 改行本数へ +2（<p> の 0x5787eb と同じ）
578818  jmp 0x577df8
57881d  mov byte [esp+0x34],0x1               ; book: 強制改ページフラグ
578822  mov dword [esp+0x18],ebx (0)          ; book: 溜まった改行を破棄
```

- **scroll（wraplimit = 0x7fffffff）では `<hr>` は `<p>` と同じく改行 2 本**（＝行送り 1 +
  空行 1）。強制改ページフラグは立たず、ページ分割は起きない。
- book（有限 wraplimit）では従来どおり: 強制改ページ（改行は破棄）。

## 2. ハーネスの分割（compare_wraplines.py）

- `oracle_wrap.read_book_flags()`: BOOK DATA の byte 0 を読む（flags & 0x01 = scroll）。
- `oracle_wrap.parse_log()`: `paginate:` 行から `canvasScale=` と `pages=` も取る（旧ログには無いので任意）。
- `compare_wraplines.py`:
  - scroll 冊の oracle 幅は `490 * canvasScale`（book は従来どおり `510 * canvasScale`）。
  - `--scroll-pending`: scroll 冊のずれ（行数・行範囲・幅・bodyChars・pages!=1）を `scroll_report` に
    分離し、`failures` に数えない。フラグなしなら従来どおり失敗。
  - 集計に `scroll=<n> scroll_pending=on|off scroll_mismatch=<n>` を追加。
- book 11 冊は従来どおり strict。scroll 14 冊は #261.008 が入るまで赤（scroll_pending）が正常。

## 3. 動作確認（既存の 3 冊ログ `04_device_log_1a.txt`、3 冊とも scroll）

```text
--scroll-pending あり:
  0x0006B5C0 scroll: oracle490=10 dev=8 rows_bad=8 width_bad=5 ...
  0x0006B5D3 scroll: oracle490=7  dev=3 rows_bad=3 width_bad=3 ...
  0x0008DC4A scroll: oracle490=7  dev=6 rows_bad=6 width_bad=4 ...
  books=3 failures=0 ... scroll=3 scroll_pending=on scroll_mismatch=3
--scroll-pending なし:
  books=3 failures=11 ... scroll=0 scroll_pending=off
```

- 旧ログの bodyChars 差（0x8DC4A 119 vs 124）はログ取得時期の違い（スクリプト変更前）で、
  scroll 判定とは別。現行ビルドのログでは別途確認する。
