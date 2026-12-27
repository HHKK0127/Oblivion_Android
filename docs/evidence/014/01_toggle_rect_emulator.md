# #014 toggle 描画矩形の検証（emulator・2026-12-27）

`#014`（toggle widget の描画矩形が item 矩形と一致しない。描画のみ・当たり判定は正しい）の
端末待ち項目を、`device: emulator`（`emulator-5554` / `Pixel_API34` / 1920x1200 / 240dpi）で検証した。
**実機 `G0011K0602760BPN` は `#355` の OOM で未確認。**

## 条件

- APK: stage 3b（md5 `4a32dedcb61d2d5bbf796ef505823376`、`docs/evidence/008/README.md`）
- 画像: `docs/evidence/008/after_stage3b_hair_1920x1200.png`（Hair ページ、1920x1200）
- レイアウト式（実装どおり）:
  - `s = min(1920/1280, 1200/960) = 1.25`
  - `canvasOriginX = 0`（v675 の dx=0）、`canvasOriginY = (1200 - 960*1.25)/2 = 0`
  - `panelOrigin = (100*s, 195*s) = (125, 243.75)`
  - item rect row r: `x=125, w=625, y=243.75+116.25*r, h=116.25`
  - 矢印（XML: left x=0 y=35 w=124 h=36 / right x=379）→ device:
    left `x=125..280`, right `x=598.75..750`, `y=row.y+43.75..88.75`

## 実測（画素）

| 行 | 項目 | 期待（quad） | 実測（不透明画素） |
|---|---|---|---|
| Style (row 0, y 243.75..360) | 左矢印 | x 125..280, y 287.5..332.5 | x 125..274, y 289..326 |
| | 右矢印 | x 598.75..750, y 同上 | x 601..745, y 289..322 |
| | 青セル（index 0） | y 287.5..332.5 | x 280..359, y 288..332（80x45） |
| Hair Color (row 1, y 360..476.25) | 左矢印 | x 125..280, y 403.75..448.75 | x 125..274, y 405..442 |
| | 右矢印 | x 598.75..750, y 同上 | x 601..745, y 405..439 |
| | 青セル（index 0） | y 403.75..448.75 | x 280..299, y 404..448（20x45） |

- 矢印の不透明範囲は quad の内側（テクスチャの透明余白ぶん）。quad 端を越えない。
- 青セルは `awL*s = 124*1.25 = 155` → x=280 から始まり、track y と同じ 45 px 高（`h=36*1.25=45`）。
- **旧観測の不一致**（item x=150.6 / w=453 に対し描画 x≈100..401 / w≈301）は再現しない。

## 判定

- toggle の描画矩形は `itemRectDevice()`（panelOrigin 込み device px）と一致する。
- `canvasOriginX=0`（dx=0）と `PANEL_CANVAS_X=100` の積 `125` が pane 左端。

## 未確認

- 実機 `G0011K0602760BPN`（`#355` の OOM で chargen 到達不可）。emulator での計測のみ。
