id: v901
title: v901 — BOOK 887 冊の `<IMG` 全数調査（#271 前段・read-only）
claim: v901 — BOOK 887 冊の `<IMG` 全数調査（#271 前段・read-only）
status: confirmed
kind: 記録
targets: 0x0008B60A, 0x00003AA3, 0x00005599, 0x0001C16C, 0x0001DB36, 0x0001F4C2, 0x000228F1, 0x00022B04, 0x00022B05, 0x00022B06, 0x00022B07, 0x000243FE
evidence: 本文参照
created: 2026-12-14
split: none
claims:
  - {target: -, status: hypothesis, text: "0x0002457B Book3ValuableTheFirmament 0x00 27 27 1"}
  - {target: -, status: hypothesis, text: "0x00024563 Book2CommonBookofDaedra 0x00 16 16 1"}
  - {target: -, status: hypothesis, text: "0x00022B04 MQ05CommentariesV1 0x00 12 12 0"}
  - {target: -, status: hypothesis, text: "0x00022B06 MQ05CommentariesV3 0x00 12 12 0"}
  - {target: -, status: hypothesis, text: "0x0002457F Book3ValuableProvincesofTamriel 0x00 10 10 1"}
  - {target: -, status: hypothesis, text: "0x00022B07 MQ05CommentariesV4 0x00 9 9 0"}
  - {target: -, status: hypothesis, text: "0x0001DB36 TestToddFolio01 0x00 8 8 0"}
  - {target: -, status: hypothesis, text: "0x00022B05 MQ05CommentariesV2 0x00 8 8 0"}
  - {target: -, status: hypothesis, text: "0x000274EE Broadsheet01Assassination 0x01 7 7 1"}
  - {target: -, status: hypothesis, text: "0x0002458C Book4RareNerevarMoonandStar 0x00 4 4 0"}
  - {target: -, status: hypothesis, text: "0x0006BD47 Broadsheet01Doomstones 0x01 4 4 1"}
  - {target: -, status: hypothesis, text: "0x00024579 Book2ReligiousTrialsofStAlessia 0x00 3 3 1"}
  - {target: -, status: hypothesis, text: "0x00024593 Book4RareWatersofOblivion 0x00 3 3 1"}
  - {target: -, status: hypothesis, text: "0x00003AA3 MS02TomeofUnlife 0x00 2 2 2"}
  - {target: -, status: hypothesis, text: "0x00005599 MQ06MysteriumXarxes 0x00 2 2 2"}
  - {target: -, status: hypothesis, text: "0x0001C16C MS12AkaviriDiary 0x00 2 2 2"}
  - {target: -, status: hypothesis, text: "0x000228F1 DAOghmaInfinium 0x00 2 2 2"}
  - {target: -, status: hypothesis, text: "0x00088935 testqabook 0x00 2 2 0"}
  - {target: -, status: hypothesis, text: "0x0008B60A MQ06FakeMysteriumXarxes 0x02 2 2 2"}
  - {target: -, status: hypothesis, text: "0x00098682 Broadsheet01BlackwoodCompany 0x01 2 2 2"}
  - {target: -, status: hypothesis, text: "word IMG without '<IMG': 1 book(s) ['0x000243FE']"}
  - {target: -, status: hypothesis, text: "0x0001F4C2 img=1 with_dims=1 desc=960"}
  - {target: -, status: hypothesis, text: "0x0008B60A img=2 with_dims=2 desc=143"}
  - {target: -, status: hypothesis, text: "0x000982EF img=1 with_dims=1 desc=644"}
値表: claims.tsv#45870-45893, targets.tsv

# v901 — BOOK 887 冊の `<IMG` 全数調査（#271 前段・read-only）

対象: `/mnt/d/re/Oblivion.esm`（md5 1d276c84cbefb66cb420150801f49f3d）の BOOK 887 件。
CSV: `tmp/re/v901_img_census.csv`（1 冊 1 行）。`app/` は未編集・commit しない。

## 1. 集計

```text
books              887
affected (IMG>=1)  181 (20.41%)
total <IMG         299
max per book       27
first 200 chars    167 book(s) / 173 occurrence(s)
no dimensions      0 occurrence(s)
no src             0 occurrence(s)
non-numeric dims   1 occurrence(s)
classes            none=706 src_only=0 dims=160 multi=21
width  min/median/max  51 / 63 / 735
height min/median/max  61 / 61 / 1024
width > 400         53 occurrence(s)
```

## 2. 上位 20 冊（出現数）

```text
formID       EDID                             flags   IMG dims 1st200
0x0002457B   Book3ValuableTheFirmament        0x00     27   27      1
0x00024563   Book2CommonBookofDaedra          0x00     16   16      1
0x00022B04   MQ05CommentariesV1               0x00     12   12      0
0x00022B06   MQ05CommentariesV3               0x00     12   12      0
0x0002457F   Book3ValuableProvincesofTamriel  0x00     10   10      1
0x00022B07   MQ05CommentariesV4               0x00      9    9      0
0x0001DB36   TestToddFolio01                  0x00      8    8      0
0x00022B05   MQ05CommentariesV2               0x00      8    8      0
0x000274EE   Broadsheet01Assassination        0x01      7    7      1
0x0002458C   Book4RareNerevarMoonandStar      0x00      4    4      0
0x0006BD47   Broadsheet01Doomstones           0x01      4    4      1
0x00024579   Book2ReligiousTrialsofStAlessia  0x00      3    3      1
0x00024593   Book4RareWatersofOblivion        0x00      3    3      1
0x00003AA3   MS02TomeofUnlife                 0x00      2    2      2
0x00005599   MQ06MysteriumXarxes              0x00      2    2      2
0x0001C16C   MS12AkaviriDiary                 0x00      2    2      2
0x000228F1   DAOghmaInfinium                  0x00      2    2      2
0x00088935   testqabook                       0x00      2    2      0
0x0008B60A   MQ06FakeMysteriumXarxes          0x02      2    2      2
0x00098682   Broadsheet01BlackwoodCompany     0x01      2    2      2
```

## 3. 陰性対照

```text
word IMG without '<IMG': 1 book(s) ['0x000243FE']
non-numeric dims: [(559413, '<IMG src="Book/Vehk_201x325.dds" width=201 height=325"')]
manual 3（CSV と一致）:
  0x0001F4C2 img=1 with_dims=1 desc=960
  0x0008B60A img=2 with_dims=2 desc=143
  0x000982EF img=1 with_dims=1 desc=644
```

## 4. 判定と停止条件

- 影響冊数 181 / 887 = 20.41%。
- **10% 超**: 幅予約は系統的変更。IMG land の前に `pages=` の基準を取り直す。
- 全 IMG に src と寸法がある（欠落 0）。フォールバック 200 design px は vanilla では発火しない。
- 実装方針（予約か描画のみか）は本調査では決めない。
