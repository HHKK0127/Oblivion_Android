# #273 — Book <IMG> 描画の実機確認

計測日: 2026-12-14。emulator-5554、1920x1200 / 240dpi。
`wm size` / inset は `before_run.txt` / `after_run.txt` の先頭に保存。

## 1. 環境と手順

```text
撮影   docs/evidence/273/run_3books.sh before|after
       0x00003AA3 (Tome of Unlife) / 0x00022DB0 (Elder Scroll) / 0x0008DCCB (16 Accords v.VI)
       コンソール readbook → ESC → デバッグパネルを閉じる → screencap
端末   files/data には Oblivion.esm と Oblivion - Misc.bsa のみ（Textures BSA は未配置）
       → textures\menus\book の 58 件を loose で files/data に置いた（同一デコーダ・同一パス、
         ストレージだけ BSA でない）。BSA 経路そのものは未検証
```

## 2. 修正前（旧 APK）

```text
IMG: book='Tome of Unlife'  images=2 resolved=0 unresolved=2 pages=2
IMG: book='Elder Scroll'    images=1 resolved=0 unresolved=1 pages=1
IMG: book='16 Accords...'   images=1 resolved=0 unresolved=1 pages=2
File not found: textures/menus/book/ms02page01.dds など
```

- 画像は 1 枚も描かれない。0x8DCCB の `ircine,s Tale` の前に、token が確保した幅の隙間だけが残る。

## 3. 修正後（Textures を配置）

```text
IMG: book='Elder Scroll'    images=1 resolved=1 unresolved=0 pages=1
IMG: book='16 Accords...'   images=1 resolved=1 unresolved=0 pages=2
```

- 解決（resolved=1）はするが **描画ログ `book IMG:` が 1 行も出ない** = テクスチャ生成に到達していない。

## 4. 原因（コードで確認）

```text
renderer.cpp:609  bool Renderer::initGameSystems()
renderer.cpp:859  bookReaderUI->setImageTextureResolver(makeBookImageTextureResolver(assetManager.get()))
renderer.cpp:2395 assetManager = std::make_unique<AssetManager>()
```

- 配線時点で `assetManager` は **nullptr**。旧 helper はポインタを値で捕捉したため、resolver は
  常に false を返し、`drawBookImage` は無音で return していた。
- サイズ resolver は `this` を捕捉して呼び出し時に `assetManager` を読むので無事
  （これが「resolved=1 なのに描かれない」の正体）。
- 修正: `book_image_texture.h` を **provider 方式**（呼ぶたび `assetManager` を引く）に変更し、
  `renderer.cpp` は `makeBookImageTextureResolver([this] { return assetManager.get(); })` の 1 文。

## 5. 修正後（provider 方式、実機）

```text
IMG: book='Tome of Unlife'  images=2 resolved=2 unresolved=0 pages=2
book IMG: Book/MS02Page01.dds -> texture 212 (512x1024, 2097152 bytes)
book IMG: Book/MS02Page02.dds ...
IMG: book='Elder Scroll'    images=1 resolved=1 unresolved=0 pages=1
book IMG: Book/ElderScroll01.dds -> texture 213 (512x1024)
IMG: book='16 Accords...'   images=1 resolved=1 unresolved=0 pages=2
book IMG: Book/fancy_font/h_62x62.dds -> texture 214 (64x64, 16384 bytes)
```

```text
10_after_3AA3.png   MS02Page01 が左ページ、MS02Page02 が右ページ（490x650 タグ）
20_after_22DB0.png  ElderScroll01（512x1024 タグ）が紙の左上から下へ、下端は画面外
30_after_8DCCB.png  `Hircine,s Tale` の頭に fancy_font/h_62x62 の赤い H が入る（同じ行の続きから本文）
40_after_wantedposter.png  WantedPoster（512x690 タグ）の上に本文が重なる
```

- 30_after の H は token の席（before では空白）にそのまま描かれ、後続の本文は同じ行の
  続きから始まる。インライン画像の基本経路は動いている。
- 40_after_wantedposter は「画像の後の本文」を持つ検体（DESC は IMG → 本文、`<hr>` なし）。
  本文は画像の **上に重なる**（画像 512x690 タグ = 640x862 device の範囲に本文が入る）。
  画素としては `acc + 0`（画像の高さが行送りに載らない）と整合する。
- 端末の目視で分かる残差: 画像は回転・反転なし、ストレッチ（UV 0..1）でタグ寸法に一致。
  20_after の 512x1024 は 1:2 のまま（縦横比は保存）。

## 6. 未確認

- 原作が同じ重なり方をするか（y 供給の RE = tmp/re/v906_img_run_y.md 待ち）
- BSA 経路（Textures BSA を files/data に置いた場合）での同一結果
- padding 272 件をストレッチで描いたときの縁（tmp/re/v905_img_pixels.md 待ち）
