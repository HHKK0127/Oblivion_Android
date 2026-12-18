id: v903
title: v903 — `pages=` 基準の分離（IMG を含む冊を旧基準から外す）
claim: width > 400 の行の扱い（はみ出し／折り返し）は未決。マーカーで件数を出して land し、別項目で裁定する。
status: confirmed
kind: 記録
targets: 0x00003AA3, 0x000228F1, 0x00022B05, 0x00022DB0, 0x00066D69, 0x0006BD47, 0x00088935, 0x0008DCCB, 0x00094085, 0x000982EF, 0x000CD31E, 0x982EF
evidence: 本文参照
created: 2026-12-14
split: none
claims:
  - {target: -, status: hypothesis, text: "0x0008DCCB 1 1 2"}
  - {target: -, status: hypothesis, text: "0x00022DB0 1 1 1"}
  - {target: -, status: hypothesis, text: "0x00094085 1 1 1"}
  - {target: -, status: hypothesis, text: "0x000CD31E 1 1 1"}
  - {target: -, status: hypothesis, text: "0x00003AA3 2 2 2"}
  - {target: -, status: hypothesis, text: "0x000228F1 2 2 2"}
  - {target: -, status: hypothesis, text: "0x00022B05 8 8 2"}
  - {target: -, status: hypothesis, text: "0x00066D69 1 1 1"}
  - {target: -, status: hypothesis, text: "0x000982EF 1 1 1"}
  - {target: -, status: hypothesis, text: "0x0006BD47 4 4 1"}
  - {target: -, status: hypothesis, text: "vanilla では寸法欠落 0・非数値 1（0x00088935 の `height=325\"`）なので、0 件が正常。"}
  - {target: -, status: hypothesis, text: "- scroll の 510 幅でも同じ検証をする（0x982EF は IMG 512x690）。"}
値表: claims.tsv#45898-45909, targets.tsv

# v903 — `pages=` 基準の分離（IMG を含む冊を旧基準から外す）

計測日: 2026-12-14。根拠: `tmp/re/v901_img_census.md`（887 冊の `<IMG` 全数）と
`docs/evidence/pilot_1a/31_pages_racefixed_log.txt`（35 冊の `pages=` 実測）。

## 1. 35 冊の内訳

```text
corpus 35 冊 / IMG を含む 10 冊（旧 pages= と比較不能） / IMG 無し 25 冊（旧基準を維持）
```

IMG を含む 10 冊（旧 `pages=` 付き）:

```text
formID       IMG  dims  old pages
0x0008DCCB     1     1      2
0x00022DB0     1     1      1
0x00094085     1     1      1
0x000CD31E     1     1      1
0x00003AA3     2     2      2
0x000228F1     2     2      2
0x00022B05     8     8      2
0x00066D69     1     1      1
0x000982EF     1     1      1
0x0006BD47     4     4      1
```

## 2. 全 887 冊の分離

```text
IMG 無し   706 冊: 旧 pages= の基準をそのまま使える
IMG あり   181 冊: IMG land 後に pages= を取り直す（旧値と比較しない）
  うち先頭 200 文字以内に IMG: 167 冊（1 ページ目から影響）
  うち width > 400（列幅 510 超）: 53 個の IMG
```

## 3. IMG land 後の受入

- 25 冊（IMG 無し）の `pages=` と wrapline 境界が不変。
- 10 冊（IMG あり）は新しい `pages=` を実測して evidence に残す。旧値との一致は要求しない。
- `IMG_UNRESOLVED` の件数は「寸法の解釈失敗」と「DDS 不在」だけを数える。
  vanilla では寸法欠落 0・非数値 1（0x00088935 の `height=325"`）なので、0 件が正常。
- width > 400 の行の扱い（はみ出し／折り返し）は未決。マーカーで件数を出して land し、別項目で裁定する。
- scroll の 510 幅でも同じ検証をする（0x982EF は IMG 512x690）。
