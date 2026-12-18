id: v974
title: 追記（同じ日に 3 箇所を実読）
claim: 追記（同じ日に 3 箇所を実読）
status: hypothesis
kind: 裁定
targets: 0x577373, 0x577943, 0x577946, 0x18, 0x577060, 0x24, 0x20, 0x577933, 0x577840, 0x5772cd, 0x5772d0, 0x5772d3, 0x5772d7, 0x5772da
evidence: 確定(命令), 部分確定, v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x577373, status: hypothesis, text: "0x577373  mov [ebp+0x18],eax   ; eax = [0xb12e08][face] = フォント別行高（35 等）"}
  - {target: 0x577943, status: confirmed, text: "0x577943  add eax,[ebx+0x20]   ; ページ判定は +0x18 と +0x20 の両方を加算"}
  - {target: 0x577946, status: confirmed, text: "0x577946  cmp eax,[edi+0x1c]   ; 680"}
  - {target: 0x18, status: hypothesis, text: "- 本文行は **+0x18 = 行高（face 表）**、**+0x20 = ctor の引数（本文では 0 が渡る）**。"}
  - {target: 0x577060, status: hypothesis, text: "- 画像ランは `0x577060` が `[esi+0x8..0x14]` の 4 dword（= 画像の寸法を含む info）を `0x576f30` へ渡し、"}
  - {target: 0x24, status: hypothesis, text: "`+0x24/+0x28/+0x2c/+0x34` をコピーする。したがって画像高は **同じ和に入る**"}
  - {target: 0x18, status: hypothesis, text: "（どのフィールドに載るかは +0x18 か +0x20 のいずれか。本文側が +0x18=35 / +0x20=0 なので、"}
  - {target: 0x20, status: hypothesis, text: "画像が +0x20=H なら合計は acc + 35 + H ではなく **acc + H**（画像行の +0x18 は ctor 初期値 0 のまま））。"}
  - {target: 0x20, status: hypothesis, text: "- **R1 は「同じ 680 判定に高さが入る」まで [確定(命令)]**。35 を足すかは [部分確定]（+0x20 の arg 対応）。"}
  - {target: 0x577933, status: hypothesis, text: "- `0x577933` は `test ebx,ebx`（行オブジェクトの NULL ガード）だけで、**`acc==0`（空ページ）の判定は"}
  - {target: 0x577933, status: hypothesis, text: "`0x577933..0x577949` に無い**。"}
  - {target: 0x577840, status: hypothesis, text: "- `[部分確定]`（0x577840 の引数対応を最後まで読んでいない）。provisional の `pages=` で記録し、差が出たらここを疑う。"}
  - {target: 0x5772cd, status: hypothesis, text: "0x5772cd  ecx = [esi+0x10]     ; 現在行幅"}
  - {target: 0x5772d0, status: hypothesis, text: "0x5772d0  eax = [edi+0x24]     ; 語の幅"}
  - {target: 0x5772d3, status: hypothesis, text: "0x5772d3  add eax,ecx          ; 和"}
  - {target: 0x5772d7, status: hypothesis, text: "0x5772d7  cmp eax,[esi+0x28]   ; limit"}
  - {target: 0x5772da, status: hypothesis, text: "0x5772da  jle 0x577556         ; 収まるなら折らない"}
値表: claims.tsv#50131-50147, targets.tsv

## 追記（同じ日に 3 箇所を実読）

### A. 本文ランのフィールド同定

```text
0x577373  mov [ebp+0x18],eax   ; eax = [0xb12e08][face] = フォント別行高（35 等）
0x577943  add eax,[ebx+0x20]   ; ページ判定は +0x18 と +0x20 の両方を加算
0x577946  cmp eax,[edi+0x1c]   ; 680
```

- 本文行は **+0x18 = 行高（face 表）**、**+0x20 = ctor の引数（本文では 0 が渡る）**。
- 画像ランは `0x577060` が `[esi+0x8..0x14]` の 4 dword（= 画像の寸法を含む info）を `0x576f30` へ渡し、
  `+0x24/+0x28/+0x2c/+0x34` をコピーする。したがって画像高は **同じ和に入る**
  （どのフィールドに載るかは +0x18 か +0x20 のいずれか。本文側が +0x18=35 / +0x20=0 なので、
  画像が +0x20=H なら合計は acc + 35 + H ではなく **acc + H**（画像行の +0x18 は ctor 初期値 0 のまま））。
- **R1 は「同じ 680 判定に高さが入る」まで [確定(命令)]**。35 を足すかは [部分確定]（+0x20 の arg 対応）。

### B. 空ページガード

- `0x577933` は `test ebx,ebx`（行オブジェクトの NULL ガード）だけで、**`acc==0`（空ページ）の判定は
  `0x577933..0x577949` に無い**。
- したがって literal には、空ページに H>680 を足すと改ページが走り、**画像の前に空ページが 1 枚入る**。
- `[部分確定]`（0x577840 の引数対応を最後まで読んでいない）。provisional の `pages=` で記録し、差が出たらここを疑う。

### C. 折返しの比較位置（R2 の格上げ）

```text
0x5772cd  ecx = [esi+0x10]     ; 現在行幅
0x5772d0  eax = [edi+0x24]     ; 語の幅
0x5772d3  add eax,ecx          ; 和
0x5772d7  cmp eax,[esi+0x28]   ; limit
0x5772da  jle 0x577556         ; 収まるなら折らない
```

- **加算前の比較**。超過画像の後は次の語でも `> limit` が成立し、行が終わる。
- **R2 = [確定(従属)]**: 独立の裁定ではなく折返し規則の帰結。

---

