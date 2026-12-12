# 末尾の改行タグは出力されない — trim の実装と 8 冊再測

日付: 2026-12-12 / 端末 `emulator-5554`（1920x1200, 240dpi）

## 根拠

- `0x577c10` は BR/P/DIV で `[esp+18h]`（保留改行）を増やすが、可視文字を
  追加するとき（`0x577f05`）にだけ消費する。各文字の後で 0 に戻る（`0x577f25`）。
- テキスト末尾に保留改行が残っても、次に可視文字が無いので**出力されない**。
- データ: 887 冊のうち、末尾に改行タグを 1 個以上持つ本は 265 冊、
  **2 個以上は 139 冊**（例: `0x8239F` は `...tomorrow.<BR><BR>`）。
  2 個以上だと port のモデルは空行 1 本を余分に出す。

## 実装

- `stripMarkup` の末尾で `'\n'` を全部 trim（`ui_book_reader.cpp`）。
- oracle の `strip_markup` も `rstrip("\n")`。
- 中間の改行は従来どおり（可視文字の前に出るので同じ）。

## 実測（8 冊、`paginate:` ログ）

```
書物                              before trim   after trim
-----------------------------------------------------------
0x0008DC4A Crumpled Piece of Paper   4 (120)      4 (119)
0x0006B5C0 Letter                    6            6
0x0006B5D3 Handbill                  3            3
0x00071D50 Public Notice             5            5
0x0008DCCB 16 Accords v.VI          71           71
0x000B162F House Upper Wall Hangings  5            5
0x00185934 Ancotar's Journal         55 (2185)    54 (2183)
0x0008209A Alyssa's Journal          73           73
```

- Ancotar は末尾が `</font><P>`（2 改行）→ 空行 1 本が消えて **55 → 54**。
- オラクル（trim あり）と 8 冊すべて chars・lines・境界一致、`failures=0`。
- 生ログは `19_trim_log.txt`。

## 陰性対照（trim なし）

```
0x0006B5C0 untrimmed lines 6/6 ok
0x0006B5D3 untrimmed lines 3/3 ok
0x00071D50 untrimmed lines 5/5 ok
0x0008209A untrimmed lines 73/73 ok
0x0008DC4A untrimmed lines 4/4 ok
0x0008DCCB untrimmed lines 71/71 ok
0x000B162F untrimmed lines 5/5 ok
0x00185934 untrimmed lines 55/54 MISMATCH
negative-control mismatches: 1
```

- 末尾 2 改行の Ancotar だけが落ちる。1 改行の Crumpled は行数が変わらない
  （wrap のループが終端で止まるため）。

## 未確認

- 139 冊のうち、8 冊以外は実機で測っていない（モデル上は 1 冊あたり 1 行以上減る）。
- 1a-2 の pagecount はこの trim 後の行数で計算する。
