# #275 chargen 再表示時の状態初期化（emulator 差分）

対象: `#275`（`cd37298f`）。worktree の host pin と `precheck` は別途（`/tmp/opencode/host_275b.log`）。

## 条件

- device: `emulator-5554`（`Pixel_API34` / x86_64 / Android 14 / `wm size` 1920x1200 / 240dpi）
- before APK: `f7ce13e5` + ignored assets（main から同期）でビルド、md5 `8d51071d49cc9909a661421ad3f7563e`
  （最初の before ビルドは worktree に ignored assets が無く `loading_background.png` 等が欠けたため作り直した）
- after APK: `964f53e4`（`#275` + `#255` Unit A）、md5 `7bf27813a19bed0dc854c3f4b227193a`
- 外部アセット: `/sdcard/Android/data/com.example.oblivion/files/oblivion_assets` を削除して再展開。
  `videos/map_loop.mp4` 等が展開され、title は動画背景（`Title background playing: .../map_loop.mp4`）で表示された。
  再展開前は `oblivion_assets` に `videos/` が無く、title が `loading_background.png` にフォールバックしていた。
- 手順（before / after 同一）:
  1. `am force-stop com.example.oblivion` → `am start -n com.example.oblivion/.IntroVideoActivity` → 約 70 秒待機
  2. title の `New` (740,955) をタップ → chargen `Main`
  3. `Hair` (430,520) をタップ → Hair ページ（Style / Hair Color / Red..Length）
  4. 左上 `D` (40,40) → `Debug Console` (210,169) → `chargenpanel` 実行で Legacy へ
  5. 同じく `D` → `Debug Console` → `chargenpanel` 実行で Panel へ戻す
  6. console / debug overlay を閉じて screencap（1920x1200 生キャプチャ）

## 結果

| ファイル | APK | Panel へ戻した直後の表示 |
|---|---|---|
| `before_reopen_hair_1920x1200.png` | before（`8d51071d…`） | Hair ページのまま（Style=Fins / Hair Color / Red・Green・Blue・Length が並ぶ） |
| `after_reopen_main_1920x1200.png` | after（`7bf27813…`） | Main ページ（Race / Face / Hair / Eyes / Age / Complexion / Done） |

保存: 生キャプチャ 1920x1200 を 1280x800・256 色（Pillow, dither=NONE, optimize）に縮小。
grayscale std: before=18.2 / after=14.3。

## 注記

- 両画像ともパネル背景の 9-slice が描かれず暗い単色になっている。これは console の `chargenpanel` が
  Android UI スレッドから `setChargenUi()` を呼び、GL コンテキストの無いスレッドで
  `instantiate()` がテクスチャを作ろうとして `glGenTextures failed` になる既存挙動で、
  `#275` の前後どちらでも同じ。ページ識別（Hair vs Main）の差分判定には影響しない。
- 通常の title → New Game → Done/Yes → pause Quit → title → New Game の 2 回目でも Main ページ・
  パーチメント背景で開くことを確認した（raw: `/tmp/opencode/emu_19_second_newgame_after.png`）。
  ただし title 復帰時は既存の `TitleScreen::fontStyleReleased` 未リセットにより menu フォントと
  chargen ボタン文字の描画が初回と異なる（別件、今回の差分外）。
