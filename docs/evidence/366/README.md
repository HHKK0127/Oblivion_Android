# #366 title 復帰時のフォント状態リセット（emulator 差分）

対象: `#366`（branch `366-title-font`、`fix(title): reset plain font style state on every title entry (#366)`）。

## 原因

- `TitleScreen::initialize()` が font style 状態をリセットせず、`releasePlainFontStyle()` が
  一度走ると `fontStyleReleased=true` のまま title を再表示していた。
- さらに title は `textRenderer` の active font を明示せず、初回起動時は `loadUiFonts()` が
  `KingthingsRegular` を設定していたが、game/chargen で `TahomaBoldSmall` 等へ切り替わった後、
  Pause Quit → title 復帰では `loadUiFonts()` が `uiFontsLoaded` 早期 return のため active font が戻らなかった。
- 修正: `TitleScreen::initialize()` で
  1. `fontStyleApplied` が残っていれば `restoreSavedFontStyle()`
  2. `fontStyleReleased = false`
  3. `textRenderer->setActiveFont(FontType::KingthingsRegular)`
  を実行。

## 条件

- device: `emulator-5554`（Pixel_API34 / x86_64 / Android 14 / 1920x1200 / 240dpi）
- 手順: `am force-stop` → `am start -n com.example.oblivion/.IntroVideoActivity` → 約 85 秒待機 →
  title1 を確認 → `New` (740,955) → chargen → `Done` (635,995) → `Yes` (960,628) → `OK` (960,750) →
  `BACK` で pause → `Quit` (958,766) → launcher auto-skip → title2 を撮影。
- before APK: `7bf27813a19bed0dc854c3f4b227193a`（`964f53e4` 時点、`#366` 修正前）
- after APK: `ae8f49a88826c525e27086457a1fe3e1`（`366-title-font`、`a7173284` 相当）
- 外部 `oblivion_assets` は再展開済み（`videos/map_loop.mp4` あり）。初回 title1 は動画背景。
  復帰後 title2 は title video が `releaseTitleVideo()` 済みで再初期化されないため
  `loading_background.png` 背景になる（`#30` の別件。本差分の前後で同じ背景）。

## 結果

| ファイル | 内容 |
|---|---|
| `before_return_title_1920x1200.png` | 修正前の Quit→title2（menu 行が前画面の face/outline のまま） |
| `after_return_title_1920x1200.png` | 修正後の Quit→title2（初回 title と同じ KingthingsRegular + plain style） |

- 生キャプチャ 1920x1200 の menu 行（x=400..1520, y=880..1010）を比較:
  - before vs after: changed=20549 px / bbox=(437,913)-(1486,979)、menu 行外 changed=0
  - dark ink pixels（menu 行 x=420..1510, y=905..985）: before title2=19770、after title2=15225、
    初回 title1=14190（背景が動画 vs 静止画の差を除き after が初回に一致）
- 保存: 1280x800・256 色（Pillow, dither=NONE, optimize）。grayscale std: before=38.5 / after=37.4。

## 注記（未解決・別件）

- 2 回目 chargen の Race/Face/Hair（`UIButton`）が白く薄いままである点は、初回 chargen で
  title の plain style が漏れていた outline が消える既存挙動。title のフォント修正とは別に
  RaceSexPanel 側のラベル色/outline を正典で確認する必要がある（#366 の範囲外として残す）。
- title2 の背景が `loading_background.png` に戻るのは title video の再初期化が無いため（#30 note）。
