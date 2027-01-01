# #261 1b — wrapwidth / base font を book_menu.xml 評価器から供給

- 対象: `#261` の最終実装ステージ 1b（`1a` / `1a-2` / `#261.008` scroll は既存）。本文の折り返し幅と base font を定数から `menus/book_menu.xml` の評価結果へ置き換えた。
- 変更:
  - `ui/menu_xml_interpreter.{h,cpp}`: `MenuEvalContext::menu_trait_overrides` を追加。`menuTrait()` は XML より先に実行時値（`BookMenu::Open` が書く `user0`）を返す。
  - `ui/book_menu_traits.h`（新規、host test 可能）: `resolveBookMenuTraits(xml, is_scroll)` が `user0=1.0` (Scroll) / `2.0` (book) を override して `book_page_1_text` / `book_scroll_text` の `<wrapwidth>` と `<font>` を返す。retail XML 評価値: book wrap=510 / scroll wrap=490（`user4 - 20`）/ font index 1（Kingthings_Regular）。fallback 510 / 490 / font 1 は asset 欠落時のみ。
  - `ui/ui_book_reader.{h,cpp}`: `MenuXmlLoader` を追加し `openBook` で評価値を解決（`book menu: wrap=... page=... font=... source=...` ログ）。`kBookPageWidthXml` / `kScrollWrapWidthXml` / `kBookFontSize` と本文 `KingthingsRegular` 直書きを撤去。`paginate` は `wrapWidthXml_` と `bodyFont_` から `bodyScale_` を算出（`faceSize = textRenderer->getFontSize(bodyFont_)`）。footer の `button_short` 既定フォントは変更なし。
  - `engine/renderer.cpp`: `bookReaderUI->setMenuXmlLoader(...)` で `assetManager->loadFileData("menus/book_menu.xml")` を供給（触った関数: `Renderer::initDeferredUiPanelsA`、`:1162`）。
  - `tests/menu_xml_tests.cpp`: #21 節に 6 テスト（book user0=2→510 / scroll user0=1→490 / override なし user0=0→770 の陰性対照 / 直接 override→510 / malformed XML / widget 欠落）。

## 条件

- device: `emulator-5554`（Pixel_API34 / x86_64 / Android 14 / 1920x1200 / 240dpi）
- before APK: md5 `25441335bbaa9ca73159dd9357d2e02c`（master `9fdd68fa` 相当、メインリポジトリの x86_64 ビルド）
- after APK: md5 `0cb3027e542de642a653ed2e218ea6d8`（worktree `261-book-1b`、`gradlew.bat assembleDebug -Pandroid.injected.build.abi=x86_64`、11m33s）
- 手順（before / after 共通）: `am force-stop` → `am start -n com.example.oblivion/.IntroVideoActivity` → 約 85 秒 → title `New` (740,955) → chargen `Done` (635,990) → confirm `Yes` (958,634) → intro `OK` (960,745) → 各本について `D` (42,42) → `Debug Console` (210,169) → `readbook 0x...` → Enter → ESC → `X` (1881,37) → screencap。

## 実測（ログは `before_log.txt` / `after_log.txt`）

```text
0x00003AA3 Tome of Unlife (book, bit0=0)
  before: paginate bodyChars=32 bodyWidth=637.50 fontScale=1.4375 font=Kingthings Regular lines=3 pages=2 (wrapLimit=680)
  after : book menu: wrap=510 page=510 font=Kingthings Regular source=book_menu.xml
          paginate bodyChars=32 bodyWidth=637.50 fontScale=1.4375 font=Kingthings Regular lines=3 pages=2 (wrapLimit=680)
0x00073A62 The Legendary Sancre Tor (book)
  before: paginate bodyChars=3965 bodyWidth=637.50 lines=189 pages=2
  after : book menu: wrap=510 page=510 font=Kingthings Regular source=book_menu.xml
          paginate bodyChars=3965 bodyWidth=637.50 lines=189 pages=2
0x0001C162 Akaviri Diary Translation (scroll, bit0=1)
  before: scroll: wrap=490 rows=213 contentH=7455.0 windowH=623 max=6862.0 step=35 jump=588 take=1
          paginate bodyChars=4467 bodyWidth=612.50 lines=213 pages=1 (wrapLimit=2147483648)
  after : book menu: wrap=490 page=510 font=Kingthings Regular source=book_menu.xml
          scroll: wrap=490 rows=213 contentH=7455.0 windowH=623 max=6862.0 step=35 jump=588 take=1
          paginate bodyChars=4467 bodyWidth=612.50 lines=213 pages=1 (wrapLimit=2147483648)
```

- before/after とも `ratio == expect`（`SCALE_INVARIANT_BROKEN` / `WRONG_FONT` なし）。
- 画面差分（1920x1200 生キャプチャ、max-channel 差分）: debug HUD 領域（x<280 かつ y<230）を除いて
  `changed > 20` は 3 冊とも **0 px**（3aa3: 72,429 px が >0 だが全て ≤8、73a62: 91,009、1c162: 217,622）。
  HUD 領域にはフレーム時間の可変表示があるため差が出る。書籍描画は同一。
- host real-data: `MenuXmlTests 238/238 PASS`（`/tmp/opencode/host_261.log:1069-1072`）、
  `=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) inconclusive) ===`（`:3217`）、RC=0。
- precheck OK（WARN: 共用 `renderer.cpp` 1）、`git diff --check` clean。

## 証跡ファイル

- `before_log.txt` / `after_log.txt`: 上記ログ抽出（3 冊）。
- `before_{3aa3,73a62,1c162}_1920x1200.png` / `after_{...}.png`: 画面（1280x800, 256 色 quantize, Pillow optimize）。
