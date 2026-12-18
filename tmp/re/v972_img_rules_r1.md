id: v972
title: R1 — IMG は 1 行として高さを積む
claim: R1 — IMG は 1 行として高さを積む
status: hypothesis
kind: 裁定
targets: 0x57834b, 0x57837c, 0x57815a, 0x5783b1, 0x5783d3, 0x5783dd, 0x577943, 0x577946, 0x577840, 0x20, 0x577060
evidence: 部分確定, v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x57834b, status: confirmed, text: "0x57834b  \"WIDTH\"  → 0x98629e((\"%i\"), 値, &[esp+0xe0])   画像幅を数値化"}
  - {target: 0x57837c, status: confirmed, text: "0x57837c  \"HEIGHT\" → 0x98629e((\"%i\"), 値, &[esp+0xe4])   画像高を数値化"}
  - {target: 0x57815a, status: refuted, text: "0x57815a  mov BYTE [esp+0x13],1                          IMG フラグ"}
  - {target: 0x5783b1, status: confirmed, text: "0x5783b1  cmp BYTE [esp+0x13],bl / je                    フラグ時のみ画像ランを生成"}
  - {target: 0x5783d3, status: confirmed, text: "0x5783d3  call 0x577060                                 画像ラン生成"}
  - {target: 0x5783dd, status: confirmed, text: "0x5783dd  call 0x577b40                                 ランをページへ追加"}
  - {target: 0x577943, status: confirmed, text: "0x577943  add eax,[ebx+0x20]                             ★ ランの高さを加算"}
  - {target: 0x577946, status: confirmed, text: "0x577946  cmp eax,[edi+0x1c] (680) / jle                 ★ 同じ 680 判定"}
  - {target: 0x577840, status: hypothesis, text: "- 画像ランも本文行と同じ `0x577840` → `0x577946` の高さ判定を通る（`[ebx+0x18] + [edi+0x14] + [ebx+0x20]`）。"}
  - {target: 0x20, status: hypothesis, text: "- `[ebx+0x20]` に画像高が入ることは、`0x577060` が WIDTH/HEIGHT の数値を受けることから **[部分確定]**。"}
  - {target: 0x577060, status: hypothesis, text: "0x577060 本体の store は未読（次の RE 項目）。"}

# v904 — IMG の改ページ規則（land 前の裁定）

計測日: 2026-12-14。対象: BOOK 887 冊の `<IMG`（`tmp/re/v901_img_census.md`）。
この 2 行を先に決める。決めずに land すると 10 冊の `pages=` が二重に揺れる。

## R1 — IMG は 1 行として高さを積む

> **IMG は不可分の 1 ランとして、その height（design px）を行高に加算する。改ページは本文と同じ
> `acc + h > 680` で、height > 680 の画像は単独ページになる（前で改ページ、後続は次ページ）。**

根拠（実命令）:

```text
0x57834b  "WIDTH"  → 0x98629e(("%i"), 値, &[esp+0xe0])   画像幅を数値化
0x57837c  "HEIGHT" → 0x98629e(("%i"), 値, &[esp+0xe4])   画像高を数値化
0x57815a  mov BYTE [esp+0x13],1                          IMG フラグ
0x5783b1  cmp BYTE [esp+0x13],bl / je                    フラグ時のみ画像ランを生成
0x5783d3  call 0x577060                                 画像ラン生成
0x5783dd  call 0x577b40                                 ランをページへ追加
0x577943  add eax,[ebx+0x20]                             ★ ランの高さを加算
0x577946  cmp eax,[edi+0x1c] (680) / jle                 ★ 同じ 680 判定
```

- 画像ランも本文行と同じ `0x577840` → `0x577946` の高さ判定を通る（`[ebx+0x18] + [edi+0x14] + [ebx+0x20]`）。
- `[ebx+0x20]` に画像高が入ることは、`0x577060` が WIDTH/HEIGHT の数値を受けることから **[部分確定]**。
  0x577060 本体の store は未読（次の RE 項目）。

