id: v976
title: 追記3（合計式の確定とガードの所在）
claim: 追記3（合計式の確定とガードの所在）
status: hypothesis
kind: 裁定
targets: 0x577710, 0x577373, 0x576f30, 0x18, 0x14, 0x577840, 0x577a83, 0x577b85, 0x577b40, 0x577a10
evidence: 確定(命令), 部分確定, v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x577710, status: hypothesis, text: "- `0x577710`: +0x1c/+0x20 を 0 初期化（0x577776 `mov [esi+0x1c],eax`）。+0x18 も 0 初期化。"}
  - {target: 0x577373, status: hypothesis, text: "- 本文は `0x577373` が +0x18 に face 行高（35）を書く。"}
  - {target: 0x576f30, status: hypothesis, text: "- 画像ランは `0x576f30` が +0x1c/+0x20 を 0 初期化し（0x576f6b/0x576f6e）、**+0x18 に arg5**（0x576fbf）。"}
  - {target: 0x18, status: hypothesis, text: "- どちらの経路も +0x18 に高さを書き、+0x20 は 0 のまま → 判定 `acc + [ebx+0x18] + [ebx+0x20]` は"}
  - {target: 0x14, status: hypothesis, text: "- 残る確認は arg5 が H であること（4 dword が x/y/w/h なら H は +0x14 側）。arg5 ≠ H なら"}
  - {target: 0x18, status: hypothesis, text: "`+0x18` に高さ以外が入り layout が破綻するので、式は `acc + H` で置く。`[部分確定]`"}
  - {target: 0x577840, status: hypothesis, text: "0x577840 の呼び出し元は 2 つ:"}
  - {target: 0x577a83, status: hypothesis, text: "0x577a83  (page ctor 0x577a10 の内側)"}
  - {target: 0x577b85, status: hypothesis, text: "0x577b85  (run appender 0x577b40 の内側)"}
  - {target: 0x577b40, status: hypothesis, text: "0x577b40: mov eax,[esi+0xc] / test / je 0x577b8c"}
  - {target: 0x577a10, status: hypothesis, text: "→ ページの run 数 0 → 新しいページを確保して 0x577a10 へ（改ページを飛ばすガードではない）"}
  - {target: 0x577840, status: hypothesis, text: "0x577840: 0x577933 test ebx,ebx（NULL のみ）→ 0x57793b..0x577949 に acc==0 の判定は無い"}
  - {target: 0x577a10, status: hypothesis, text: "空ページ分岐はページを**作る**側で、0x577a10 経由で同じ 0x577840 に入る。"}
値表: claims.tsv#50162-50174, targets.tsv

## 追記3（合計式の確定とガードの所在）

### 合計式 = `acc + H`（+35 は乗らない）

- `0x577710`: +0x1c/+0x20 を 0 初期化（0x577776 `mov [esi+0x1c],eax`）。+0x18 も 0 初期化。
- 本文は `0x577373` が +0x18 に face 行高（35）を書く。
- 画像ランは `0x576f30` が +0x1c/+0x20 を 0 初期化し（0x576f6b/0x576f6e）、**+0x18 に arg5**（0x576fbf）。
- どちらの経路も +0x18 に高さを書き、+0x20 は 0 のまま → 判定 `acc + [ebx+0x18] + [ebx+0x20]` は
  **`acc + H`**（画像）／**`acc + 35`**（本文）。+35 は乗らない。`[確定(命令)]`
- 残る確認は arg5 が H であること（4 dword が x/y/w/h なら H は +0x14 側）。arg5 ≠ H なら
  `+0x18` に高さ以外が入り layout が破綻するので、式は `acc + H` で置く。`[部分確定]`

### ガードの所在

```text
0x577840 の呼び出し元は 2 つ:
  0x577a83  (page ctor 0x577a10 の内側)
  0x577b85  (run appender 0x577b40 の内側)
0x577b40: mov eax,[esi+0xc] / test / je 0x577b8c
          → ページの run 数 0 → 新しいページを確保して 0x577a10 へ（改ページを飛ばすガードではない）
0x577840: 0x577933 test ebx,ebx（NULL のみ）→ 0x57793b..0x577949 に acc==0 の判定は無い
```

- **「acc==0 なら改ページしない」ガードは、関数内にも呼び出し元にも見つからない。**
  空ページ分岐はページを**作る**側で、0x577a10 経由で同じ 0x577840 に入る。
- したがって **H>680 の画像は前に空ページを 1 枚挟む**として実装する。`[部分確定]`
- 白紙が出ない実機結果になったら、この 3 点（ガードが別関数にある／arg5 が H でない）を疑う。

### 実装に渡す規則（確定版）

```text
IMG:     acc += H（+35 なし）。acc + H > 680 なら改ページ（acc==0 でも改ページ＝白紙ページ）。
ラベル:  IMG_TALL は「H > 680 かつ白紙ページを伴う」件数として記録する。
         白紙 0 件ならガード有りとして式を見直す。
オラクル: 同じ 1 行（acc + H）を使う。
```

---

