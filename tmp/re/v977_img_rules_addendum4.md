id: v977
title: 追記4（式の改訂: `acc + 35 + H`、境界 646）— 追記3の `acc + H` を撤回
claim: 追記4（式の改訂: `acc + 35 + H`、境界 646）— 追記3の `acc + H` を撤回
status: hypothesis
kind: 裁定
targets: 0x18, 0x57709f, 0x20, 0x5770ed, 0x5770f6, 0x5770fc, 0x577102, 0x5770ff, 0x576f6b, 0x577060, 0x00022DB0, 0x00094085, 0x000CD31E, 0x000982EF, 0x000228F1, 0x00003AA3, 0x3AA3
evidence: v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x18, status: hypothesis, text: "680 の和が読むのは `+0x18` と `+0x20` の 2 つ。本文の `+0x18` = 35（`acc + 35 > 680` が本文の既知規則）。"}
  - {target: 0x57709f, status: hypothesis, text: "画像行も同じ経路で作られ、`0x57709f` が `[esi+0x18]`（= 35）を run ctor に push する。したがって"}
  - {target: 0x20, status: hypothesis, text: "### store の実測（`+0x20` の 1 本は出なかった）"}
  - {target: 0x5770ed, status: hypothesis, text: "0x5770ed  mov [edi+0x24],eax   ; +0x24"}
  - {target: 0x5770f6, status: hypothesis, text: "0x5770f6  mov [edi+0x28],ecx   ; +0x28  ← HEIGHT（追記3の読み）"}
  - {target: 0x5770fc, status: hypothesis, text: "0x5770fc  mov [edi+0x2c],edx   ; +0x2c"}
  - {target: 0x577102, status: hypothesis, text: "0x577102  mov [edi+0x30],0     ; +0x30 = 0"}
  - {target: 0x5770ff, status: hypothesis, text: "0x5770ff..0x577102             ; +0x34"}
  - {target: 0x576f6b, status: hypothesis, text: "0x576f6b/0x576f6e              ; run ctor が +0x1c と WORD +0x20..0x23 を 0 初期化"}
  - {target: 0x577060, status: hypothesis, text: "- **`0x577060` に `mov [reg+0x20], src` は 1 本も無い**。`+0x20` は ctor のゼロ初期化のまま。"}
  - {target: 0x20, status: hypothesis, text: "- したがって「`+0x20` への store が 1 本出れば確定」という確認は**成立しない**。式の根拠は"}
  - {target: 0x18, status: hypothesis, text: "「和が +0x18/+0x20 のみを読み、本文の +0x18 が 35」という加算の読みに置く。外れたら 1 行差し替え。"}
  - {target: 0x18, status: hypothesis, text: "- run の `+0x18` の出所（`0x57709f` の `[esi+0x18]`）が ALIGN か 35 かは未決のまま。land は止めない。"}
  - {target: 0x00022DB0, status: hypothesis, text: "0x00022DB0  512x1024  IMG at 35   白紙ページ"}
  - {target: 0x00094085, status: hypothesis, text: "0x00094085  512x1024  IMG at 33   白紙ページ"}
  - {target: 0x000CD31E, status: hypothesis, text: "0x000CD31E  512x1024  IMG at 35   白紙ページ"}
  - {target: 0x000982EF, status: hypothesis, text: "0x000982EF  512x690   IMG at 33   白紙ページ（幅も 510 超）"}
  - {target: 0x000228F1, status: hypothesis, text: "0x000228F1  490x650   IMG at 0    650 >= 646 → 白紙ページ"}
  - {target: 0x00003AA3, status: hypothesis, text: "0x00003AA3  490x650   IMG at 0    650 >= 646 → 白紙ページ"}
  - {target: 0x3AA3, status: hypothesis, text: "- 0x3AA3 は strict 側の「無地 1 行」検体でもあるため、**strict 24 冊（0x3AA3 を除く）**で"}
  - {target: 0x3AA3, status: hypothesis, text: "- IMG land 後の期待: 0x3AA3 は「1 行 + 650 画像」で 2 ページ + 白紙ページ。"}
値表: claims.tsv#50175-50195, targets.tsv

## 追記4（式の改訂: `acc + 35 + H`、境界 646）— 追記3の `acc + H` を撤回

### 式

680 の和が読むのは `+0x18` と `+0x20` の 2 つ。本文の `+0x18` = 35（`acc + 35 > 680` が本文の既知規則）。
画像行も同じ経路で作られ、`0x57709f` が `[esi+0x18]`（= 35）を run ctor に push する。したがって

```text
acc + 35 + H > 680  で改ページ（strict >、加算前）
境界: H >= 646（645 + 35 = 680 は jle で改ページしない、646 で 681）
```

- `IMG_TALL` の定義を **H >= 646 かつ白紙ページを伴う**に読み替える（680 ではない）。

### store の実測（`+0x20` の 1 本は出なかった）

```text
0x5770ed  mov [edi+0x24],eax   ; +0x24
0x5770f6  mov [edi+0x28],ecx   ; +0x28  ← HEIGHT（追記3の読み）
0x5770fc  mov [edi+0x2c],edx   ; +0x2c
0x577102  mov [edi+0x30],0     ; +0x30 = 0
0x5770ff..0x577102             ; +0x34
0x576f6b/0x576f6e              ; run ctor が +0x1c と WORD +0x20..0x23 を 0 初期化
```

- **`0x577060` に `mov [reg+0x20], src` は 1 本も無い**。`+0x20` は ctor のゼロ初期化のまま。
- したがって「`+0x20` への store が 1 本出れば確定」という確認は**成立しない**。式の根拠は
  「和が +0x18/+0x20 のみを読み、本文の +0x18 が 35」という加算の読みに置く。外れたら 1 行差し替え。
- run の `+0x18` の出所（`0x57709f` の `[esi+0x18]`）が ALIGN か 35 かは未決のまま。land は止めない。

### 検体（6 冊）

```text
0x00022DB0  512x1024  IMG at 35   白紙ページ
0x00094085  512x1024  IMG at 33   白紙ページ
0x000CD31E  512x1024  IMG at 35   白紙ページ
0x000982EF  512x690   IMG at 33   白紙ページ（幅も 510 超）
0x000228F1  490x650   IMG at 0    650 >= 646 → 白紙ページ
0x00003AA3  490x650   IMG at 0    650 >= 646 → 白紙ページ
```

- 0x3AA3 は strict 側の「無地 1 行」検体でもあるため、**strict 24 冊（0x3AA3 を除く）**で
  「IMG 分岐が漏れていない」を監視する。provisional は 11 冊。
- IMG land 後の期待: 0x3AA3 は「1 行 + 650 画像」で 2 ページ + 白紙ページ。

---

