# 53 — z 順修正後の実機（クリーンツリー）

計測日: 2026-12-14。commit `9f062ca1`（footer を本文より先に描く）。WIP を外したクリーンツリーで
`assembleDebug` = BUILD SUCCESSFUL 4m 33s。撮影 `shots_zclean.sh`（1920x1200、`canvasScale=1.2500`）。

## 1. z 順（0x1C162、pages=1 / 205 行）

Take 矩形 = x[302,392] y[1021,1075]（device）。46（修正前）と 53（修正後）の画素分類:

```text
take 矩形全体   old: label=1143 dark=601  quad=2331 other=930
                new: label=107  dark=2104 quad=2319 other=475
ラベル帯 x322..392  old: label=786 dark=491  quad=1902 other=726
                new: label=92  dark=1526 quad=1892 other=395
遷移（ラベル帯）    label→dark 675 / other→dark 361 / label→other 29 / quad→label 10
```

- **label→dark 675**、label 残存 786→92。Take のラベルは本文の下に潜った（描かれていないのではない）。
- **dark 総数 601→2104（+1503）**。矩形内の暗画素が増え、本文インクが上に来たことの直接量。
- `quad→label 10` はアンチエイリアスの取りこぼしで、実質 0。

## 2. 潰れた部分のタップ（当たり判定は描画順に依存しない）

- タップ点 **(310,1040)**。Take 矩形の内側かつラベルグリフ（322 以降）の外。本文インクは 302..322 に乗っている。
- 結果: 本が閉じた。ログ原文:

```text
12-14 01:19:34.037  4721  4721 I UIComponent: Book take: inventory not implemented, closing
```

- `54_zorder_after_take.png` は閉じた後の画面（world）。

## 3. 0x71D50（scroll 検体・flags=0x03）

```text
paginate: bodyChars=247 ... lines=11 pages=1
Book opened: 0x00071D50 'Public Notice' (261 chars)
quad ラン: x[1544,1626] のみ = Exit。Take の quad は 0 件
```

- **scroll 検体**（flags 0x03 = Scroll + Can't be taken）。`user3` ゲートは book/scroll で共通なので、
  Take 非表示は `!(flags & 0x02)` の確認になる。
- **port は scroll を book レイアウトで描く**（既知の逸脱）。原作の scroll は
  `background_scroll` 990x740（下端基準）、take x50 / exit x845、y = `roller.y + 72` で、
  **book の (1110−w, 765) とは位置が違う**。prev/next は scroll に要素が無い。
- したがってこの 1 枚は**可視性だけ**の証拠で、レイアウトの証拠ではない。
  prev/next が無いのは「pages=1 だから」ではなく「scroll だから」でもある（port の book 描画では
  pages=1 で prev/next が消える、のと重なる）。

## 4. 0x8209A sp2（pages=3）

`56_zorder_0x8209A_sp2.png`: Prev のラベルが本文の下に潜り、右 num「4」、Next は無い。
Next 0 件は 46 で確認済みのため再判定しない。

## 5. 未確認・持ち越し

- scroll レイアウトの移植（990x740 下端基準、take x50 / exit x845、y = roller.y+72、prev/next 無し、
  専用テキスト要素）。起票済み（tsumugi）。
- IMG を含む scroll（0x982EF）は、IMG の幅予約を scroll の 510 幅でも検証する必要がある。
- depth の向き自体は未決（`tmp/re/v902_depth_census.md`）。本修正の根拠は document 順のみ。
