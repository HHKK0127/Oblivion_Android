# 1a before/after — パネルを book_page_1_window に合わせた状態で撮り直し

> 注意（2026-12-12 追記）: この節の before `43/44/45` と after `50/51/52` は
> **前進モデルが旧 `adv = w`（record+0x24 のみ）** のときの画像。`261.2.3` で
> `advance = w + a + b`（tahoma は幅−1）に変わったため、同じ after にはならない。
> 数値を突き合わせるときは `16_advance_minus_one.md` のモデルを使うこと。

日付: 2026-12-12 / 端末: `emulator-5554`（Pixel_API34, 1920x1200, 240dpi）
APK:
- after: commit `7b0c1fc6`（パネル寸法あり、1a の画素折り返し、CR 除去）
- before: commit `12886e0e` の `ui_book_reader.cpp|h` に**パネル寸法の行だけ**を足した計測用ビルド
  （折り返しは旧 char-budget: `maxChars = bodyWidth/11 = 57`、CR 除去なし）

## 条件

- 同一エミュレータ・同一解像度・同一 ESM（md5 `1d276c84cbefb66cb420150801f49f3d`）・同一書物。
- コンソールとデバッグパネルを閉じ、キーボードを引っ込めた状態で撮影。
- パネルは両方とも `x=56.2 y=56.2 w=637.5 h=750.0`（`book window:` ログで確認）。
- 画像: before `43/44/45_before_panel_book{1,2,3}.png`、after `50/51/52_after_book{1,2,3}.png`。

## 画素差分（本文領域 x=56..694, y=60..250、しきい値 8/255）

```
書物                        before      after       changed_px   割合
----------------------------------------------------------------
0x0008DC4A Crumpled         43_before   50_after    2,061        1.70%
0x0006B5C0 Letter           44_before   51_after    9,379        7.74%
0x0006B5D3 Handbill         45_before   52_after   15,435       12.73%
```

- 全画面差分は採らない: デバッグ HUD（Frame/Avg の数値）が毎フレーム変わるため。
  本文領域だけを比較した。
- 差の内訳（目視）: before は 57 文字固定なので行末が語の途中で切れる／行が長い。
  after は画素幅 637.50 で折り返し、単語境界を守る。Crumpled は両者がほぼ同じ
  （1.70%）で、Letter/Handbill ほど差が出ない。
- **垂直位置**: before は CR 行（21.51px × 2 本）を含むため 2 段落目の開始が
  after より約 8px 上（スクショで確認）。行数は 6/8/3 で同じ。

## 未確認

- 原作の実際の描画との一致は、`<br>`/LF の裁定（t#261.4）後。
- 実機（バー 72px）での footer 遮蔽は別途（t#261.6）。
