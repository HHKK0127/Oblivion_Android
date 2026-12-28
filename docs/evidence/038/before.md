# #038 chargen UI 視覚品質 — before 計測（2026-12-24）

`#038`（キャラクター作成 UI の視覚品質改善）を emulator で before 計測した記録。
実機 `G0011K0602760BPN` は OOM（`#355`）で chargen に到達できないため `device: emulator` のみ。

## 条件

- `device: emulator`（`emulator-5554` / `sdk_gphone64_x86_64` / Android 14 / `x86_64`）
- 画面: `wm size` Override `1280x960` / `240dpi`（物理 `1920x1200`）。`nonDecorFrame=[0,0][1280,870]`
  （bottom nav bar 90）だが、実測の行ピッチは 93 px（`s = 1.0`）で、サーフェスは 1280x960 として描かれる。
  一次資料: `wm_size.txt` / `inset.txt`。
- 経路: `am force-stop` → `IntroVideoActivity` → title `New` → chargen（`ChargenUi::Panel`）。
- APK: 導入済み（`versionCode=1000` / `lastUpdateTime 2026-12-23 08:04:19`、`race_sex_panel` の
  最終変更 `165afef0`（2026-12-20）より後。chargen の見た目に影響する変更なし＝再ビルド不要）。
- 正典: `docs/chargen_ui_spec.md`、`docs/evidence/chargen/01_audit_2026-12-14.md`、`tmp/re/v7*`。

## 取得した画面

| ファイル | ページ | 内容 |
|---|---|---|
| `before_main.png` | Main | Player / Race / Face / Hair / Eyes / Age / ComPlexion / Done |
| `before_face.png` | Face | Player / Shape / Tone / Random / Reset / Done |
| `before_shape.png` | Shape | Player / General(face) / Brow / Cheeks / Chin / Eyes / Forehead / Done + scroll bar |
| `before_main_rows_crop.png` | Main（属性 3 行の 2 倍拡大） | 欠陥の拡大 |

## 観測した欠陥（Main ページ）

`before_main_rows_crop.png`（device px で x 80-640 / y 440-780 を 2 倍）:

1. **toggle の灰色 checkbox 箱**: Eyes 行（id 204）の左端に `size.y*0.8` の暗灰の箱が出て、
   行ラベル `Eyes` と重なる。`UIToggle::render()`（`ui_toggle.cpp:18-28`）が描く port の発明
   （正典 `race_sex_menu.xml` の toggle template に存在しない）。
2. **slider の淡色 handle 縦帯**: Age（205）/ ComPlexion（207）行の左端に、`size.y` 高さいっぱいの
   淡色ハンドルが縦に連なって帯になる。`UISlider::render()`（`ui_slider.cpp:44-46`）が
   `handleW = size.x*0.06` / 高さ `size.y` で左端に描くため。行（93 px）を越えて見える。

どちらも `#8`（toggle/slider 行の「マーカー/値テキスト/トラック」を正典 XML に合わせる）と
`#14`（toggle widget の描画矩形）の領域で、`#038` の元の対象（旧 `UICharacterCreation`）とは別物。

## 未確認

- 実機 `G0011K0602760BPN` での before（`#355` の OOM で到達不可）。
- 「フォント太さ」「タブ/ボタン余白」の欠陥が現行 `RaceSexPanel` に残っているか
  （監査 `01_audit_2026-12-14.md` 3-2 はラベル font を `v718` と一致と判定。タブは現行 UI に無い）。
