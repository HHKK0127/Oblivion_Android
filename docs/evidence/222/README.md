# #222 `addChild` の画面サイズ伝播 — 見た目の証拠

**位置判定用。Echo Show 5（960x480 / 195dpi）の低解像度で撮っており、可読性の判断には使わない**
（可読性と比率はエミュレータ 1080x1920 / RAM 4GB で見る）。

## ファイル

| ファイル | 内容 |
|---|---|
| `00_before_panel.png` | chargen パネル Main。**両修正なし**（`#217` の `instantiate()` 呼び出しも `#222` も無い） |
| `01_after_222_panel.png` | 同構図。**`#222` 単独**（`#217` の `instantiate()` 呼び出しを外した状態） |
| `00_before_title.png` | title。pre-`#222` |
| `02_after_title.png` | title。post-`#222` |

## ピクセル（`x=243..463`、行帯）

| 行 | before | after |
|---|---|---|
| Eyes（Toggle） `y=208..249` | max 41 | max 189 |
| Age（Slider） `y=249..290` | max 41 | max 227 |
| Complexion（Slider） `y=290..331` | max 41 | max 227 |

`#217` の `instantiate()` 呼び出しが無い状態でこの値になるため、**`addChild` の伝播だけで成立**する。

## 限界

- `launcher_screen` / `settings_ui` は `renderer.cpp:4862-4868` の auto-skip で**実機到達不能**のため
  before/after 未取得（`#223`）。同じ理由でズレていたはずで、この修正で直る
- `title_screen` は背景が `map_loop.mp4` のループ動画のため全画面比較が**判定不能**
  （差 14458 画素・最大チャネル差 238 は動画由来。`docs/evidence/README.md` の「検出できない」参照）

## 条件

960x480 / fixture ESM（`docs/evidence/fixtures/minimal.esm`, 988B）/ 同一起動経路 / 同一待ち時間。
