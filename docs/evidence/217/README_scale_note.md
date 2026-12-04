# docs/evidence/217 — スケール注記（#231 以降）

このディレクトリの `09_chargen_layout.png` / `10_before_rows_offset.png` /
`11_after_rows_offset.png` は **#231（immersive 全画面化）以前** に取得されており、
当時の GL surface は **960x421**、`layoutScale = min(960/1280, 421/960) = 0.4385` でした。

- #231（commit `1d673c17`）で surface は **960x480**、`layoutScale = min(960/1280, 480/960) = 0.5` に
  変わったため、**これらの画像の座標は現在の画面と一致しません（混在させない）**。
- #231 の before/after 証拠は `docs/evidence/231/` にあります。

## 0.4385 → 0.5 の座標換算

`race_sex_panel.cpp:597-606` の `panelOriginX/Y`:

```
device_x = 480 + (canvas_x - 540) * s
device_y = (PANEL_CANVAS_Y + canvas_y) * s        # 960x421 も 960x480 も sh = 960*s なので panelOriginY = PANEL_CANVAS_Y*s
```

| 対象 | 0.4385（旧・09/10/11） | 0.5（#231 以降） |
|---|---:|---:|
| 計測領域 x | 243.2 | 210.0 |
| Eyes row y | 207.9 | 237.1 |
| Age row y | 248.7 | 283.6 |
| Complexion row y | 289.4 | 330.0 |
| 行ピッチ（`ROW_HEIGHT=93`） | 40.8 | 46.5 |

- x が 243.2 → 210.0 と**減少**するのは、canvas が小さくなり左右の letterbox が広がるため。
- y は `s` に比例（`PANEL_CANVAS_Y*s`）。

## 出所

上記の旧値（243.2 / 207.9 / 248.7）は `TODO.md` の #217 解決ノートの座標検算です。
「計測領域」としての数値は `README.md` には存在せず、現在の所在はこの注記です。

## 再撮（#231 以降・s=0.5）

- `09_chargen_layout_s05.png` — 上の `09_chargen_layout.png` を **s=0.5** で撮り直したもの
  （Echo Show 5 / 960x480 / fixture ESM `docs/evidence/fixtures/minimal.esm`、`New` 1 タップで Panel）。
  - **色は #230 前**（当時の行ラベルは `COLOR_PARCHMENT (0.72,0.64,0.49)`。canon `(117,59,33)` への変更は `#230` で入る）。この画像は **x=210 の幾何の証拠**として有効。色を含む再撮は `#230` landed 後に 1 回で行う。
  - 計測（python 復号）: パネル左端 x = **210**（換算値どおり）。旧 `09_chargen_layout.png` は x = **121**
    （= 243.2×0.5。当時の子ウィジェット未伝播ズレ）。
  - 行: Eyes / Age / Complexion が s=0.5 の換算値（237.1 / 283.6 / 330.0）付近に描画。
- `10_before_rows_offset.png` / `11_after_rows_offset.png` は #217 の「ズレ→修正」ペアのため、
  「before（ズレ状態）」は現行コードで再現できない。現行は `11`（修正済み）側に相当する。
