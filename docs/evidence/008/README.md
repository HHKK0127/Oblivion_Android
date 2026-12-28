# #8（= ai-todo #227）toggle/slider 行を正典 XML へ — stage 1（トラック）/ stage 2（checkbox）

`#8`（toggle/slider 行の「マーカー/値テキスト/トラック」を正典 XML に合わせる）を、
人間裁定の順序 **トラック → checkbox → 値テキスト → マーカー（1 項目 1 コミット）** に従って進めた記録。
本ファイルは stage 1 と stage 2 の before/after をまとめる。

## 裁定（recall: supermemory `21638f33aea547df3c9df5` / tsumugi `#8` note）

- 順序は トラック → checkbox → 値テキスト → マーカー。**1 項目 1 コミット**。
- **青セルは値テキストが入るまで残す**（本 2 段では撤去しない）。
- Gender（bool 210）は checkbox が状態表示なのでセル撤去の影響なし。
- **`ui_slider` 既定は変えず seam を切る**。
- マーカー段（alpha=mul `_mouseover_any`、touch に hover 無し）の裁定は人間が決める（推測実装しない）。
- 各段 before/after は同条件 **1920x1200**。

## 条件

- `device: emulator`（`emulator-5554` / `Pixel_API34` / `sdk_gphone64_x86_64` / Android 14 / x86_64）。
  実機は `#355` の OOM で chargen に到達不可のため未使用。
- 画面: `wm size` **1920x1200**（physical, override なし）/ `240dpi`。
  `nonDecorFrame=[0,0][1920,1110]`（bottom nav bar 90）。一次資料: `inset.txt`。
- 経路: `am force-stop` → `IntroVideoActivity` → title `New` → chargen（`ChargenUi::Panel`）。
- APK: worktree ビルド（host md5 `1e5ab93fb667b2c32ac633626909e7de`、`install -r` Success）。
  before は master の導入済み APK。
- 正典: `tmp/re/v676_toggle_parts.md` §1/§2、`tmp/re/v677_toggle_value_text.md`、`tmp/re/v662_toggle_slider_label_rect.md`。

## 段と実装

| 段 | 内容 | 実装 |
|---|---|---|
| 1 | slider トラックを `race_template_slider_bar` へ | `UISlider::setCanonTrack(texture, layoutScale)`（seam、既定 render() は不変）。canon = x=50, y=45, w=parent.width-101, h=16, texture `horizontal_scrollbar_line.dds`, alpha 128, RGB tint なし |
| 2 | toggle の発明 checkbox 箱を撤去 | `UIToggle::render()` の 3 quad（boxColor/markColor/borderColor, size.y*0.8）を削除。XML toggle template に checkbox は無い（v676 §1） |
| 3 | toggle の値テキスト（user6） | Toggle 行に値テキスト widget（`MenuTextComponent`, justify center）を追加。canon = x=parent.width/2, y=(parent.height-me.height)/2+5（v677）。Race=選択 race の FULL 名、Gender=Male/Female。Eyes/Style/HairColor は未供給で ""（後続） |

## before / after（1920x1200、同一条件）

| ファイル | 内容 |
|---|---|
| `before_main_1920x1200.png` / `after_main_1920x1200.png` | chargen Main 全体 |
| `before_toggle.png` / `after_toggle.png` | Eyes 行（stage 2） |
| `before_slider.png` / `after_slider.png` | Age / ComPlexion 行（stage 1） |

見える変化:

- **stage 2**: Eyes 行の左端にあった暗灰の checkbox 箱（`Eyes` ラベルと重なっていた）が消え、
  ラベル・左右矢印・青セルだけになった。
- **stage 1**: Age / ComPlexion 行のトラックが、縦中央・全幅の暗灰バーから、
  `y=45`（行中央より下）・左右 inset（50/51 canvas）・`h=16` の細いテクスチャバーへ変わった。

## 画素差分（パネル内 x100-680。before は背後の title、after はゲーム世界で背景が違うため背景は除外）

```text
rows  (x100-680, y200-810): changed(>8)=35889/353800 ratio=0.1014 max=255 mean=11.461
slider(x100-680, y560-800): changed(>8)=22347/139200 ratio=0.1605 max=176 mean=19.120
toggle(x100-680, y455-585): changed(>8)= 4208/ 75400 ratio=0.0558 max=255 mean=5.592
```

## 未確認 / 残

- **位置指標（青セル / slider の淡色ハンドル）は未変更**（裁定どおり、値テキスト段まで残す）。
  Age / ComPlexion 行の左端の淡色の縦帯は stage 1 では消えていない。
- 値テキスト（user6）とマーカー（押下中のみ alpha 255）は後段。
- トラックの `repeathorizontal` は再現していない（TextureLoader は `GL_CLAMP_TO_EDGE` のため
  UV>1 は端が伸びる）。抽出 PNG の不透明部（x0..722 / 1024）だけを canon 矩形へ写している。
- 実機 `G0011K0602760BPN` での受入（`#355` の OOM で不可）。

## stage 3（値テキスト user6）

| ファイル | 内容 |
|---|---|
| `before_stage3_race_1920x1200.png` | Race ページ（stage-2 APK、値テキスト無し） |
| `after_stage3_race_1920x1200.png` | Race ページ（stage-3 APK、値テキスト有り） |

見える変化: Gender 行の中央に `Male`、Race 行の中央（左右矢印の間）に `Argonian` が出る。
値テキストは行ラベルの下（canon `y=(parent.height-me.height)/2+5`）で、ラベルと重ならない。

画素差分（before=stage-2 APK md5 `1e5ab93fb667b2c32ac633626909e7de` /
after=stage-3 APK md5 `7eb5032058efd230ff10367198d4db84`、1920x1200、パネル内）:

```text
gender 値 (x100-720, y280-325): changed(>8)=1620/27900 max=241
race 値   (x100-720, y395-440): changed(>8)=2870/27900 max=248
rows_all  (x100-720, y180-480): changed(>8)=4490/186000 max=248
```

未確認: Eyes(204)/Style(214)/HairColor(215) の値テキストは未供給（`toggleValueText` が "" を返す）。
次: `ESMManager::getAllEyes()` / `getAllHairs()` の FULL 名を `seedChargenRaces()` から panel へ渡す。

## stage 3b（Eyes/Style/HairColor の値テキスト供給）

| ファイル | 内容 |
|---|---|
| `before_stage3b_main_1920x1200.png` / `after_stage3b_main_1920x1200.png` | Main ページ（Eyes 行） |
| `before_stage3b_hair_1920x1200.png` / `after_stage3b_hair_1920x1200.png` | Hair ページ（Style / Hair Color 行） |

before = stage-3 APK（md5 `7eb5032058efd230ff10367198d4db84`）、
after = stage-3b APK（md5 `4a32dedcb61d2d5bbf796ef505823376`）。

見える変化:
- Main の Eyes 行の中央に `Argonian`（この既定 race = Argonian の ENAM 0x3e91e が指す
  EYES レコードの FULL 名。実 ESM で確認済み）。
- Hair ページの Style 行に `Fins`、Hair Color 行に `Bright Grey`
  （HAIR FULL 名 / GMST `sHairColor0`）。

画素差分（1920x1200、パネル内 x285-700）:

```text
main_eyes_row  (y592-712): changed(>8)=2845/49800 max=124
hair_style_row (y292-408): changed(>8)=1263/48140 max=241
hair_color_row (y408-524): changed(>8)=3696/48140 max=248
```



## stage 3c（EyeDefault フォールバック・HairColor の bit3 空・古いコメント）

- 実装: v677 §5 の空 EYES リスト → EyeDefault（EYES 0x27308, FULL "Blue"）フォールバックを
  `seedChargenRaces` に追加。v677 §4 の「現在の髪の DATA bit3 (0x8) で Hair Color 値テキストが空」を
  `toggleValueText` に追加（Argonian/Khajiit の male 髪は実 ESM 走査で全て bit3 付き）。
  `race_sex_panel.cpp` の古い "toggle boxes" コメントと `ui_toggle.h` の checkbox 説明を更新。
- 再現: emulator-5554 / 1920x1200 / stage 3c APK（md5 `96710ecb234aaf5a5e492a43adea61cf`）。
  before = stage-3b APK（`after_stage3b_hair_1920x1200.png`）、after = `after_stage3c_hair_1920x1200.png`。

| ファイル | 内容 |
|---|---|
| `after_stage3c_hair_1920x1200.png` | Hair ページ（Style=`Fins` は残り、Hair Color の値テキストが空） |
| `after_stage3c_main_1920x1200.png` | Main ページ（stage 3b と差分 0、Argonian は眼リスト非空のため変わらない） |

画素差分（before stage-3b → after stage-3c、1920x1200、パネル内 x285-700）:

```text
hair_color_row (y408-524): changed(>8)=3696/48140 max=248   （"Bright Grey" が消えた）
style_row      (y292-408): changed(>8)=0/48140 max=0
main           全体        : changed(>8)=0 max=5
EyeDefault フォールバック（Sheogorath 等の空眼リスト）は実機/エミュレータで到達可能な既定 race に無く、
host pin（eyeNames={"Blue"}）のみで検証（emulator 未確認）。
```

## stage 4（押下中のみ marker alpha 255・青セル撤去）

- 実装: v676 §4 の toggle marker を touch 用に押下連動させる。
  `race_template_toggle_marker` = dialog_selection_full.dds（2048x64、左 1053px 描画）: x=-10, y=25,
  w=parent.width, h=64。`race_template_toggle_marker_2` = dialog_selection_cut.dds（128x64、左 104px 描画）:
  104x64, x=parent.width+15-104, y=25。alpha は押下中のみ 255（非押下 0、canon の mouseover の touch 代替）。
  `UIToggle` に pressed 状態 / marker textures / marker scale を追加し、`renderIndex` から青セルを撤去。
  押下は `Renderer::onTouchEvent`（共用ファイル、触った関数として宣言）が DOWN で setPressedToggle、
  UP/CANCEL と `RaceSexPanel::setVisible(false)` で clearPressedToggle。
- 再現: emulator-5554 / 1920x1200 / 240dpi / stage 4 APK（md5 `9a68ed9139cf0019eefafd1ed673829b`）。
  テクスチャロード確認（logcat）: `dialog__dialog_selection_cut.png` id=196 / `dialog__dialog_selection_full.png` id=197。
  押下: Hair ページの Style 行 (450,302) を `input motionevent DOWN 450 302` で保持 → 離上。
  保存: 1920x1200 の生キャプチャを 1280x800・256 色（Pillow, dither=NONE, optimize）に縮小して保存
  （std hold=62.0 / released=62.4）。下の画素差分は 1920x1200 生キャプチャで計測した値。

| ファイル | 内容 |
|---|---|
| `after_stage4_hold_1920x1200.png` | Style 行押下中（押下 marker 表示、値は DOWN で Fins→Dorsal Ridge に変化） |
| `after_stage4_released_1920x1200.png` | 離上後（marker なし、値 Dorsal Ridge） |

画素差分（押下前の同一 Hair ページ → hold / released、閾値 >8）:

```text
hold vs pre-press : changed=31925 max=246 bbox=(112,275)-(766,354)   （marker: x=-10*s..右 cut 端）
released vs hold  : changed=27925 max=236 bbox=(112,275)-(766,354)   （marker 消滅）
released vs pre   : changed=4111  max=241 bbox=(340,294)-(536,322)   （値テキスト Fins→Dorsal Ridge のみ）
marker の左端 112 / 右端 766 は画面・パネル内で欠けなし（パネル背景 x63..835、pane x125..750、cut は右へ 104*s）。
```
