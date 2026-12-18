id: v973
title: R2 — 列幅を超える画像ははみ出させる / マーカー（land 時に出す） / オラクル（同時に land） / 集合
claim: R2 — 列幅を超える画像ははみ出させる / マーカー（land 時に出す） / オラクル（同時に land） / 集合
status: hypothesis
kind: 裁定
targets: 0x576670, 0x982EF, 0x00088935, 0x000982EF
evidence: 部分確定, v954_claim_audit.tsv
parent: v904
split: none
created: 2026-12-18
claims:
  - {target: 0x576670, status: hypothesis, text: "- 折返し器 `0x576670` は空白/`~`/文字分割だけで、画像を分割する経路を持たない。"}
  - {target: 0x982EF, status: hypothesis, text: "- 超過は 53 / 299。0x982EF（512x690）は幅も高さも超える代表。"}
  - {target: 0x00088935, status: hypothesis, text: "IMG_UNRESOLVED  寸法の解釈失敗（0x00088935 の height=325\" 型）または DDS 不在のときだけ +1"}
  - {target: 0x000982EF, status: hypothesis, text: "代表: 0x000982EF（512x690、幅も高さも超過）"}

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

