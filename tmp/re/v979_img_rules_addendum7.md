id: v979
title: 追記7（provisional 10 冊のマーカー期待値・ESM 属性から）
claim: 追記7（provisional 10 冊のマーカー期待値・ESM 属性から）
status: hypothesis
kind: 裁定
targets: 0x0008DCCB, 0x000CD31E, 0x00094085, 0x0006BD47, 0x00066D69, 0x000982EF, 0x000228F1, 0x00022DB0, 0x00022B05, 0x00003AA3, 0x6BD47
evidence: v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x0008DCCB, status: hypothesis, text: "0x0008DCCB     1      0      0"}
  - {target: 0x000CD31E, status: hypothesis, text: "0x000CD31E     1      1      1"}
  - {target: 0x00094085, status: hypothesis, text: "0x00094085     1      1      1"}
  - {target: 0x0006BD47, status: hypothesis, text: "0x0006BD47     4      1      0"}
  - {target: 0x00066D69, status: hypothesis, text: "0x00066D69     1      1      0"}
  - {target: 0x000982EF, status: hypothesis, text: "0x000982EF     1      1      1"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1     2      0      2"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0     1      1      1"}
  - {target: 0x00022B05, status: hypothesis, text: "0x00022B05     8      0      0"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3     2      0      2"}
  - {target: 0x6BD47, status: hypothesis, text: "- overwidth は 6（512 幅の 6 枚。0x6BD47 は 4 枚中 1 枚、0x66D69 は 1 枚）。"}
値表: claims.tsv#50209-50219, targets.tsv

## 追記7（provisional 10 冊のマーカー期待値・ESM 属性から）

```text
formID       imgs overwidth tall
0x0008DCCB     1      0      0
0x000CD31E     1      1      1
0x00094085     1      1      1
0x0006BD47     4      1      0
0x00066D69     1      1      0
0x000982EF     1      1      1
0x000228F1     2      0      2
0x00022DB0     1      1      1
0x00022B05     8      0      0
0x00003AA3     2      0      2
TOTAL          19     6      8
```

- tall は冊ではなく**画像単位**で 8（650 の 2 冊が各 2 枚）。冊数で数えると 6 になるので注意。
- overwidth は 6（512 幅の 6 枚。0x6BD47 は 4 枚中 1 枚、0x66D69 は 1 枚）。
- Lane 2（DDS 実寸との照合）は Steam の `Oblivion - Textures*.bsa` から抽出して行う（未実施）。
  ESM 属性と DDS が食い違えば、この 6/8 が変わる。
