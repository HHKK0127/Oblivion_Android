id: v975
title: 追記2（R1 の合計式は未決・オラクルは書かない）
claim: 追記2（R1 の合計式は未決・オラクルは書かない）
status: hypothesis
kind: 裁定
targets: 0x577710, 0x576f30, 0x18, 0x577946, 0x577840, 0x577060, 0x00022DB0, 0x00094085, 0x000CD31E, 0x000982EF, 0x000228F1, 0x00003AA3
evidence: v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x577710, status: hypothesis, text: "0x577710 (line ctor) は +0x14/+0x18/+0x1c を 0 でゼロ埋めする（0x577773 mov [esi+0x18],eax。eax=0 は 0x577738）。"}
  - {target: 0x576f30, status: hypothesis, text: "0x576f30 (run ctor, 0x38B) は 4 dword を run の +8/+0xc/+0x10/+0x14 にコピー（0x576fa4..0x576fbc）、"}
  - {target: 0x18, status: hypothesis, text: "5 番目の引数を +0x18（0x576fbf）、+0x1c/+0x20 は 0 で初期化（0x576f6b/0x576f6e）。"}
  - {target: 0x577946, status: hypothesis, text: "- `0x577946` の `[ebx+0x20]` が高さかどうかを、引数対応からは確定できない。"}
  - {target: 0x577710, status: hypothesis, text: "`0x577710` のオフセット対応では +0x20 ← arg3 で、`0x577840` の呼び出しでは arg3 が"}
  - {target: 0x577840, status: hypothesis, text: "1. `0x577840` 入口の `ebx`（0x5778d7）が line か run か。0x577933 の `test ebx` と 0x577946 の"}
  - {target: 0x18, status: hypothesis, text: "`[ebx+0x18]`/`[ebx+0x20]` が同じ ebx を指すことの確認。"}
  - {target: 0x577060, status: hypothesis, text: "2. 画像 info 構造体（`0x577060` の `esi`）がどこで作られ、+8..+0x18 に何が入るか（x/y/w/h の順序）。"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0  512x1024  IMG at 35  前置は <BR><P><DIV> のみ（実文なし）"}
  - {target: 0x00094085, status: hypothesis, text: "0x00094085  512x1024  IMG at 33  同上"}
  - {target: 0x000CD31E, status: hypothesis, text: "0x000CD31E  512x1024  IMG at 35  同上"}
  - {target: 0x000982EF, status: hypothesis, text: "0x000982EF  512x690   IMG at 33  同上・幅も 510 超（代表）"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1  490x650   IMG at 0   650 < 680（白紙の対象外）"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3  490x650   IMG at 0   同上"}
値表: claims.tsv#50148-50161, targets.tsv

## 追記2（R1 の合計式は未決・オラクルは書かない）

### 確定したこと

```text
0x577710 (line ctor) は +0x14/+0x18/+0x1c を 0 でゼロ埋めする（0x577773 mov [esi+0x18],eax。eax=0 は 0x577738）。
0x576f30 (run ctor, 0x38B) は 4 dword を run の +8/+0xc/+0x10/+0x14 にコピー（0x576fa4..0x576fbc）、
  5 番目の引数を +0x18（0x576fbf）、+0x1c/+0x20 は 0 で初期化（0x576f6b/0x576f6e）。
```

### 未決（ここで止まる）

- `0x577946` の `[ebx+0x20]` が高さかどうかを、引数対応からは確定できない。
  `0x577710` のオフセット対応では +0x20 ← arg3 で、`0x577840` の呼び出しでは arg3 が
  **オブジェクト（ebx）**になる。数値の高さとしては読めない。
- したがって合計式は `acc + H` か `acc + H + 35` か未決。境界は H=646 で割れる。
- 決定に必要な読み（次回 1 点）:
  1. `0x577840` 入口の `ebx`（0x5778d7）が line か run か。0x577933 の `test ebx` と 0x577946 の
     `[ebx+0x18]`/`[ebx+0x20]` が同じ ebx を指すことの確認。
  2. 画像 info 構造体（`0x577060` の `esi`）がどこで作られ、+8..+0x18 に何が入るか（x/y/w/h の順序）。
- この 2 点が決まるまで**オラクルは実装しない**（合計式 1 つの違いで 10 冊の期待値が全部ずれる）。

### 白紙ページの検体（先頭が H>680 の画像）

```text
0x00022DB0  512x1024  IMG at 35  前置は <BR><P><DIV> のみ（実文なし）
0x00094085  512x1024  IMG at 33  同上
0x000CD31E  512x1024  IMG at 35  同上
0x000982EF  512x690   IMG at 33  同上・幅も 510 超（代表）
0x000228F1  490x650   IMG at 0   650 < 680（白紙の対象外）
0x00003AA3  490x650   IMG at 0   同上
```

- ガード無しなら、これらの本は **num 1 が白紙**になる。ただし原作の画素は手元に無いので、
  port の実装は仮定をそのまま写すことになる。白紙の有無を外部証拠にするなら、原作スクリーンショットが要る。

---

