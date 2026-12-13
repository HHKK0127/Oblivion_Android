# 32 — 紙の実測と 2 スロット表示、book touch の欠落

計測日: 2026-12-13。build `build_2slot_paper.log`（紙基準）+ `build_touch.log`（タッチ配送）。
スクショ: `/tmp/opencode/emu/test_book_world.png`（0x1C162）、`sp1/sp2_0x8209A.png`。

## 1. 紙（book_background）の実測

`png_paper_edges.py test_book_world.png`（紙色 #C1A57D、tolerance 12、最長連続ラン）:

```
row y=100 : 1529 x=[240,1768]   ← 右端は MAP のベージュが連結（y100 だけ）
row y=200 : 1440 x=[240,1679]
row y=400 : 1440 x=[240,1679]
col x=1000/1400/1600 : 1070 y=[65,1134]
paper bbox = x[240,1679] y[65,1134]  (実効 240..1680 / 65..1135)
```

期待値（s=1.25、screen 1920×1200、正規化 1536×960）と**一致**:
`(1536-1152)/2=192 canvas × 1.25 = 240 device`、`(960-856)/2=52 ×1.25 = 65`。

- **surface は 1920×1200**（`wm size` も 1200、paginate ログも `screen=1920x1200`、
  `canvasScale=1.2500`）。1110 / s=1.15625 ではない。
- `book_page_1_window` は `image/book_background` の子（`</image>` 276 行）なので、
  x45/600/300/850/553/600/765 は**紙基準**。左 window は紙の内側で張り出し 0。

## 2. 2 スロット表示

`sp1/sp2_0x8209A.png`（3 ページの本）: 左スロットに p1「Second Seed…」、
右スロットに p2「11th Mid Year…」、右 num「2」、Next 表示。2 枚は Frame カウンタ以外
同一＝next タップが効いていない。

## 3. book touch の欠落（port のバグ）

`grep bookReaderUI->onTouch app/src/main/cpp/engine/renderer.cpp` は **0 件**。
`UIBookReader::onTouchDown` は存在するが、renderer の touch dispatch に無く、
Prev/Next/close が**すべて死んでいた**。

修正: `Renderer::onTouchEvent` の GameConsole 分岐の後に、book が visible なら
`onTouchDown/onTouchUp` へ配送して consume する分岐を追加（`renderer.cpp`）。

## 4. clip は不要（AP）

`tmp/re/v889_ap_scissor_clip.md`: 原作は book ページを clip しない。
`clips`/`clipwindow` は scroll 側のみ。本文は 600 window から 96 design はみ出す。
→ port の no-clip は原作準拠。**D3DRS_SCISSORTESTENABLE は 174**（178 は
MINTESSELLATIONLEVEL）。依頼時の 0xB2=178 前提は誤り。

## 5. 未確認

- touch 修正後の spread 2（「4」、next 非表示、prev 表示）。
- 0x38B2F のインクが画面下端 1200 まで届くこと（0x1C162 は 205 表示行で既に溢れ）。
- 紙の alpha bbox（DDS 未取得）。今回は XML の 1152×856 を 1:1 の flat quad で描画。
