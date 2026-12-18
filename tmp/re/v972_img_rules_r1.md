id: v972
title: R1 — IMG は 1 行として高さを積む / R2 — 列幅を超える画像ははみ出させる / マーカー（land 時に出す） / オラクル（同時に land） / 集合
claim: R1 — IMG は 1 行として高さを積む / R2 — 列幅を超える画像ははみ出させる / マーカー（land 時に出す） / オラクル（同時に land） / 集合
status: hypothesis
kind: 裁定
targets: 0x57834b, 0x57837c, 0x57815a, 0x5783b1, 0x5783d3, 0x5783dd, 0x577943, 0x577946, 0x577840, 0x20, 0x577060, 0x576670, 0x982EF, 0x00088935, 0x000982EF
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
  - {target: 0x576670, status: hypothesis, text: "- 折返し器 `0x576670` は空白/`~`/文字分割だけで、画像を分割する経路を持たない。"}
  - {target: 0x982EF, status: hypothesis, text: "- 超過は 53 / 299。0x982EF（512x690）は幅も高さも超える代表。"}
  - {target: 0x00088935, status: hypothesis, text: "IMG_UNRESOLVED  寸法の解釈失敗（0x00088935 の height=325\" 型）または DDS 不在のときだけ +1"}
  - {target: 0x000982EF, status: hypothesis, text: "代表: 0x000982EF（512x690、幅も高さも超過）"}
値表: claims.tsv#50116-50130, targets.tsv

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

## R2 — 列幅を超える画像ははみ出させる

> **width > 510 の IMG は折らず・縮小せず、右へはみ出させる（no-clip）。行は IMG の後で終端し、
> IMG の前後で折返しを行わない（不可分ラン）。**

根拠:

- 原作は book 本文を clip しない（`tmp/re/v889_ap_scissor_clip.md`）。
- 折返し器 `0x576670` は空白/`~`/文字分割だけで、画像を分割する経路を持たない。
- 超過は 53 / 299。0x982EF（512x690）は幅も高さも超える代表。

**[部分確定]**: 「行の終端」にするか「同じ行に続ける」かは未読。不可分ランとして前後で折る側に倒す。

## マーカー（land 時に出す）

```text
IMG_UNRESOLVED  寸法の解釈失敗（0x00088935 の height=325" 型）または DDS 不在のときだけ +1
IMG_OVERWIDTH   width > 510 の画像 1 個につき +1（折らず・縮小せず、はみ出し）
IMG_TALL        height > 680 の画像 1 個につき +1（単独ページ）
```

vanilla の期待値: `IMG_UNRESOLVED=0`（寸法欠落 0、非数値 1 は末尾引用符を切って読む）、
`IMG_OVERWIDTH` は該当冊で 53 個、`IMG_TALL` は 1024/690/720 系で発生。

## オラクル（同時に land）

`docs/evidence/pilot_1a/oracle_wrap.py` に同じ規則を入れる:

- `<IMG src=... width=W height=H>` → トークン (W, H)。W は前進、H は行高。
- 数値の末尾に非数字（`325"`）が付いたら切って読む。
- 幅 > 510 ははみ出し（折らない）、高さ > 680 は単独ページ。
- 寸法なし・解釈不能は 200 design px（app と同じ値）。

## 集合

```text
strict       25 冊（IMG 無し）: 全項目を従来どおり比較（pages= / wrapline / chars）
provisional  10 冊（IMG あり）: pages= は記録のみ。IMG_UNRESOLVED / OVERWIDTH / TALL を併記
             代表: 0x000982EF（512x690、幅も高さも超過）
```

---

