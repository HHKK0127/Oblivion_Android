id: v981
title: 陰性対照
claim: 陰性対照
status: hypothesis
kind: 裁定
targets: 0x0002FB2B, 0x10, 0x14, 0x18, 0x000389B8, 0x389B8, 0x000223C7, 0x5B54
evidence: 確定(命令), v954_claim_audit.tsv
parent: v928
split: none
created: 2026-12-18
claims:
  - {target: 0x0002FB2B, status: hypothesis, text: "対象 = AdamusPhillida `0x0002FB2B`（Imperial）の 1 体。 [確定(命令)]"}
  - {target: 0x10, status: hypothesis, text: "FGGS: EGM S=50, si.ctl header 0x10=50 → 50*4 = 200 B  一致 PASS"}
  - {target: 0x14, status: hypothesis, text: "FGGA: EGM A=30, si.ctl header 0x14=30 → 30*4 = 120 B  一致 PASS"}
  - {target: 0x18, status: hypothesis, text: "FGTS: EGT S=50, si.ctl header 0x18=50 → 50*4 = 200 B  一致 PASS"}
  - {target: 0x000389B8, status: hypothesis, text: "対象: Khajiit Abhuki `0x000389B8` と Imperial AdamusPhillida `0x0002FB2B`。 [確定(命令)]"}
  - {target: 0x389B8, status: hypothesis, text: "項目            Khajiit Abhuki 0x389B8        Imperial AdamusPhillida 0x2FB2B"}
  - {target: 0x000223C7, status: hypothesis, text: "RNAM           0x000223C7 (Khajiit)            0x00000907 (Imperial)"}
  - {target: 0x5B54, status: hypothesis, text: "FNAM           23380 = 0x5B54                  13710 = 0x358E"}
  - {target: 0x5B54, status: hypothesis, text: "RACE SNAM      0x5B54 (Khajiit 0x223C7)        0x358E (Imperial 0x907)"}
  - {target: 0x5B54, status: hypothesis, text: "- 判定: FNAM は Khajiit と Imperial で異なり、それぞれの RACE SNAM と一致する（`0x5B54` vs `0x358E`）。FGTS は両者とも 200 B / 50 f32 で長さは同じだが、中身の **50/50 要素がすべて異なる**（差は係数値であり、配列長の差ではない）。陰性対照として「FNAM と FGTS は種族で同一」という仮説は**否定**された。 [確定(命令)(negative)]"}
値表: claims.tsv#50304-50313, targets.tsv

## 陰性対照

### NC-1: FGGS/FGGA のバイト長 vs スライダ（モード/コントロール）本数 × 要素サイズ

対象 = AdamusPhillida `0x0002FB2B`（Imperial）の 1 体。 [確定(命令)]

```text
タグ   実バイト長  要素サイズ  実要素数  実バイト長/4
FGGS       200 B      4 B        50        50
FGGA       120 B      4 B        30        30
FGTS       200 B      4 B        50        50

突き合わせ A（FaceGen モード数 × 4B）:
  FGGS: EGM S=50, si.ctl header 0x10=50 → 50*4 = 200 B  一致 PASS
  FGGA: EGM A=30, si.ctl header 0x14=30 → 30*4 = 120 B  一致 PASS
  FGTS: EGT S=50, si.ctl header 0x18=50 → 50*4 = 200 B  一致 PASS

突き合わせ B（chargen UI スライダ本数 × 4B）:
  Shape スライダ 55 本 → 55*4 = 220 B ≠ 200 B（FGGS）  不一致
  Tone スライダ 29 本  → 29*4 = 116 B ≠ 200 B（FGTS）  不一致
  (UI モーフ有効 84 本 = 55+29 → 84*4 = 336 B ≠ 200/120/200)

突き合わせ C（si.ctl control 本数 × 4B）:
  group0 control 56 本 → 56*4 = 224 B ≠ 200 B
  group1 control 26 本 → 26*4 = 104 B ≠ 120 B
  group2 control 33 本 → 33*4 = 132 B ≠ 200 B
```

- 判定: **実バイト長は「モード数 × 4B」に一致し、「chargen スライダ本数 × 4B」にも「si.ctl control 本数 × 4B」にも一致しない**。FGGS/FGGA/FGTS は 50/30/50 本の FaceGen **基底モード係数**の配列であり、UI の 55/29 本は `si.ctl` control 行列を通じてモード係数へ写される（1 対 1 ではない）。各式の `arth` は python で検算（`50*4=200`, `30*4=120`, `55*4=220`, `29*4=116`, `56*4=224`, `26*4=104`, `33*4=132`）。陰性対照として、FGGS/FGGA の長さを UI スライダ本数と誤って同一視する仮説は**否定**された。 [確定(命令)(negative)]

### NC-2: Khajiit 1 体と Imperial 1 体の FNAM / FGTS 差

対象: Khajiit Abhuki `0x000389B8` と Imperial AdamusPhillida `0x0002FB2B`。 [確定(命令)]

```text
項目            Khajiit Abhuki 0x389B8        Imperial AdamusPhillida 0x2FB2B
RNAM           0x000223C7 (Khajiit)            0x00000907 (Imperial)
FNAM           23380 = 0x5B54                  13710 = 0x358E
RACE SNAM      0x5B54 (Khajiit 0x223C7)        0x358E (Imperial 0x907)
FGTS 長さ       200 B / 50 floats                200 B / 50 floats
FGTS 先頭4値    2.959997 -0.670646 1.168406 -3.359558   -1.262023 -1.794820 -1.651039 -0.363639
FGTS min/max   -3.3596 / 2.9600                -2.3067 / 4.0208
FGTS 差        50/50 要素が |差|>1e-6（最大差 4.222020）で不一致（同一値ではない）
（参考）FGGS   50/50 要素差>1e-6（最大差 4.294047） / 50 floats
（参考）FGGA   30/30 要素差>1e-6（最大差 2.432017） / 30 floats
```

- 判定: FNAM は Khajiit と Imperial で異なり、それぞれの RACE SNAM と一致する（`0x5B54` vs `0x358E`）。FGTS は両者とも 200 B / 50 f32 で長さは同じだが、中身の **50/50 要素がすべて異なる**（差は係数値であり、配列長の差ではない）。陰性対照として「FNAM と FGTS は種族で同一」という仮説は**否定**された。 [確定(命令)(negative)]

---

