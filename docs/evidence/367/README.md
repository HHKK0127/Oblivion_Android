# #367 RaceSexPanel ボタン行ラベルの ink 色（emulator 差分）

対象: `#367`（`RaceSexPanel` の Race / Face / Hair ボタン列）。

## 原因

- `UIButton` の `labelColor` 既定値は白 `(1,1,1)`。`RaceSexPanel::instantiate()` の Button 分岐は
  `setLabelColor` を呼んでおらず、toggle/slider 行ラベルの engine default ink `RGB(117,59,33)`
  （`race_sex_panel_instantiator.cpp` の `kLabelColor`、`#230`）と不一致だった。
- `#366` 前は title の plain style outline が chargen に漏れて白文字が辛うじて見えていたが、
  `#366` 修正後は白文字のみとなりパーチメント上で判読不能になっていた（2 回目 chargen）。

## 変更

- `app/src/main/cpp/ui/race_sex_panel_instantiator.cpp` の Button 生成で
  `button->setLabelColor(glm::vec3(kLabelColor.x, kLabelColor.y, kLabelColor.z));` を設定。

## 条件

- device: `emulator-5554`（Pixel_API34 / x86_64 / Android 14 / 1920x1200 / 240dpi）
- before APK: `ae8f49a88826c525e27086457a1fe3e1`（`#366` 修正後、`#367` 前）
- after APK: `95a3db1c136ce4e5ab0d41ae153fd44e`（`367-button-label`、x86_64 単一 ABI ビルド:
  `gradlew.bat assembleDebug -Pandroid.injected.build.abi=x86_64`、`lib/x86_64/libnative-lib.so` のみ）
- 手順（before / after 同一）: `am force-stop` → `am start -n com.example.oblivion/.IntroVideoActivity`
  → 約 85 秒 → title → `New` (740,955) → chargen → `Done` (635,995) → `Yes` (960,628) →
  `OK` (960,750) → `BACK` で pause → `Quit` (958,766) → 約 5 秒で title 復帰 →
  `New` (740,955) → 2 回目 chargen を screencap。

## 結果

| ファイル | 内容 |
|---|---|
| `before_chargen2_white_labels_1920x1200.png` | 2 回目 chargen の Race/Face/Hair が白文字のみ（背景に溶ける） |
| `after_chargen2_ink_labels_1920x1200.png` | 同 3 行が ink RGB(117,59,33) の文字になる |

- 生キャプチャ 1920x1200 の before vs after 差分: changed=2018 px、bbox=(407,289)-(467,546)
  （Race/Face/Hair の文字領域のみ、それ以外の画面差分なし）。
- Race/Face/Hair 領域 (x=390..540, y=280..560) の画素:
  before bright(>215)=5654 / inklike=0 → after bright=3944 / inklike=526。
- 保存: 1280x800・256 色（Pillow, dither=NONE, optimize）。grayscale std: before=62.5 / after=62.3。

## 注記

- 変更は色のみ。ボタン行のラベル位置/フォント（XML の label/user2 左寄せ + text/user6 中央）は別途。
- `Done` と名前欄 `Player` の色は本チケット対象外（現状は白のまま）。
