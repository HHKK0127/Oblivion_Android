# #271: 887 冊の `<IMG>` 出現数（2026-12-13）

ランディング条件（IMG 幅予約がページ数を黙って変えない）の前提として、
`Oblivion.esm` の BOOK DESC を全件走査した。`02_img_census.py` は read-only。

## 全体

```text
books=887  books_with_img=181  images=299
```

- 887 冊中 **181 冊（20.4%）** に `<IMG>` があり、合計 **299 枚**。
- 1 冊あたり最大 8 枚（0x00022B05）。
- src は `Book/fancy_font/*.dds`（装飾文字）と `Book/*.dds`（挿絵）が主。
  ファイル名に寸法が入る例: `a_70x61.dds`, `h_62x62.dds`, `v_63x62.dds`。

## 35 冊サンプル（`28_scale_fix_log.txt` の FormID 順）

```text
35 冊中 10 冊に IMG、合計 20 枚
0x0008DCCB 1 / 0x00022DB0 1 / 0x00094085 1 / 0x000CD31E 1 / 0x00003AA3 2
0x000228F1 2 / 0x00022B05 8 / 0x00066D69 1 / 0x000982EF 1 / 0x0006BD47 4
```

一覧は `03_35_books.txt`（`formID<TAB>images`、IMG 無しは 0）。

- 35 冊のうち 10 冊が IMG を含むため、幅予約の導入は**このサンプルのページ数に影響し得る**。
  フォールバック幅のまま黙って通さず、`IMG` / `IMG_UNRESOLVED` の件数をログに出して比較する。

## 再現

```bash
python3 docs/evidence/271/02_img_census.py
```

出力は `file=... books=887 books_with_img=181 images=299` の 1 行と、
`formID<TAB>images<TAB>src` の一覧。
