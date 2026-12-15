# 58 — Book DDS の実測（形式・パス・実寸 vs ESM 属性）

計測日: 2026-12-14。対象 `Oblivion - Textures - Compressed.bsa`（Steam Data）。
抽出は `bethesda_structs` の directory_blocks を使い、**圧縮フラグの反転**を直して読む
（下記）。スクリプト `bsa_book_dds.py`（`/tmp/opencode/pylibs` に隔離導入した
bethesda_structs 0.1.4 を PYTHONPATH に置く）。

## 1. パス

```text
ESM の src:      299/299 が "Book/..."（Book 以外の接頭辞 0、src 欠落 0）
アーカイブ内:    "textures\menus80\book\..."（ライブラリの block name 実測）
Book のファイル: 174 件
```

- port の `Book/x.dds` が 100% 見つからないのは、**アーカイブ側のパスが
  `textures\menus80\book\` で、`Book/` に一致しない**ため。探索に
  `Textures\` と `Menus80\` の前置が必要（推測ではなく block name の実測）。

## 2. 形式（174 件）

```text
DXT5            100
DXT3             72
uncompressed16b   2
```

- デコーダは **DXT3 / DXT5 / 16bit 非圧縮**の 3 種が要る（DXT1 は 0）。
- width 32..2048（median 256）、height 32..1024（median 256）。

## 3. ESM 属性との比較（299 IMG）

```text
matched=296  missing=3  mismatch=273
missing: Book/MadnessArmor.dds / Book/AmberArmor.dds / Book/Vehk_201x325.dds
         （DLCShiveringIsles - Textures.bsa 側。基底 Textures には無い）
mismatch の型: ESM 62x62 に対し DDS 64x64、70x61 → 128x64、52x61 → 64x64
```

- 不一致は**パディング**（DDS は 2 の冪に切り上げ、タグは表示寸法）。倍率でも固定差でもない。
- したがって **レイアウトは ESM 属性（#271 の実装どおり）**、描画は DDS を
  タグの寸法へスケール（または UV クロップ）する。
- 3 件の DLC テクスチャは別 BSA。`IMG_UNRESOLVED` の扱い（描画のみ欠落）はこの 3 件で正しい。

## 4. BSA の圧縮フラグ（抽出の詰まり）

```text
archive flags: files_compressed = True
TES4 BSA: アーカイブ既定が圧縮のとき、file record の 0x40000000 は
          「圧縮されていない」を意味する（反転）。
          圧縮ファイル: 先頭 u32 = 非圧縮サイズ、続きが zlib。
bethesda_structs 0.1.4 の iter_files はこの反転を逆に扱い、
zlib "incomplete or truncated stream" で落ちる（#257 と同系統の症状）。
自前読み: size & 0x3FFFFFFF の範囲で data[off+4:off+size] を inflate すると通る。
```

- この反転のため、`tools/BSAFileExtractor`（同ライブラリ）でも Textures BSA は失敗する。
  Misc BSA は圧縮フラグが立っていないため通っていた。

## 5. アンカー（画像の伸びる向き）と紙の縦横比

> **訂正（v905 の画素実測、2026-12-14）**: この節の「紙の原寸は 2048x1024（2:1）で
> 1152x856 へ横 0.5625 倍に圧縮」は**誤り**。`book_background.dds` の内容は
> 2048x1024 画布の**左上 1150x854 @ (1,0)** にあり、右 897 / 下 170 は透明
> （`tmp/re/v905_img_pixels.md` §7）。表示矩形 1152x856 に対する倍率は 1.000。
> 紙は**等倍（UV クロップ）**で置かれている。UV は矩形比 1152/2048・856/1024 ではなく
> **bbox の端** (1/2048, 0) .. (1151/2048, 854/1024)（右端 2px・下端 2px の透明を避ける）。
> 実装は `ui_book_reader.cpp` の `kPaperUvMinU..kPaperUvMaxV` と
> `assets/dds_decode_a4r4g4b4.h`（A4R4G4B4、栞 `book_mark.dds` は内容 70x840 @ (0,0)）。

- menu の `<image>` は共通の描画で、紙（`book_background` 1152x856）が design y52 から
  device y65 に置かれ、下端 908 design / 1135 device まで**下へ**伸びる（既測の paper bbox）。
- 同じ呼び出しに画像ランが届く限り、y は上端で `-h` は無く、1024 の画像は y105 から
  **下へ**伸びて画面下端で切れる。「上へ抜ける」説は紙の幾何と矛盾する。
- 画像ラン専用の描画分岐の有無は未読（描画実装時に 1 命令で確定）。
- **紙の原寸は 2048x1024（2:1）**（`textures\menus\book\book_background.dds`、16bit）。
  XML / 実測の描画寸法 1152x856 は **1.346:1** なので、紙は横 0.5625 倍・縦 0.8359 倍で
  引き伸ばされ、**横に強く圧縮**される。クワッドの UV 0..1 ストレッチでこの比率になる。

```text
2048x1024 (2.0000:1)  ->  1152x856 (1.3460:1)
  横 1152/2048 = 0.5625 / 縦 856/1024 = 0.8359
```

## 6. Menus* の兄弟と 16bit の正体、mismatch の分類

```text
フォルダ（Textures BSA, 1090）:
  textures\menus      262
  textures\menus50    259
  textures\menus80    259
exe の文字列: "Menus%s" (VA 0xa6b0f6) / "Menus50" (0xa6b09e) / "Menus80" (0xa6b0ba)
  → 3 系統は倍率ではなく**画質段**（§7 の実測）。`Menus%s` の %s は画質接尾辞（""/"50"/"80"）。
    接尾辞を選ぶ規則そのものは objdump_text.txt に参照 0 件で未読だが、**レイアウトには効かない**
    （描画はタグ寸法へのストレッチ）。既定は接尾辞なし `Menus`。
16bit 2 件の正体:
  textures\menus\book\book_mark.dds       128x1024  masks A4R4G4B4 (0xf00/0xf0/0xf/0xf000)
  textures\menus\book\book_background.dds 2048x1024 masks 同上
  → どちらも **紙と栞**（メニューの下地）で、DESC の <IMG> ではない。
     IMG のデコーダは DXT3 / DXT5 の 2 種で足りる（16bit は紙の別項目）。
mismatch の分類（273 件）:
  パディング (a) 272（例 62x62→64x64）
  それ以外 (b)    1: Book/fancy_font/i_51x61.dds  タグ 78x61 に対し DDS 64x64（タグが広い）
  DLC の 3 件（MadnessArmor / AmberArmor / Vehk_201x325）は missing 側
→ ストレッチ（UV 0..1）で 272 件はわずかに縮み、例外 1 件は拡大。クロップだと
  64px テクスチャから 78px を切り出せないので、既定のストレッチが整合する。
```

- 描画のパスは `Textures\Menus\Book\`。バケット名は `book_image_path.h` の 1 箇所だけに閉じる。
  `Menus%s` の %s を選ぶ規則は未読だが、描画はストレッチなので **画質段が違っても崩れない**
  （効くのは鮮明さだけ）。判明したら定数 1 行の差し替えで済む。
- 紙の 16bit は現行の単色クワッドを置き換える別項目（#273 のスコープ外）。原寸 2048x1024
  （2:1）で、描画 1152x856（1.346:1）へ横に強く圧縮される（§5）。

## 7. バケットの実測（同一 src の 3 系統）

> **訂正（v905 の画素実測、2026-12-14）**: この節の「80 は画質段で menus と同寸」は
> **誤り**。`menus80` は**画布を変えずに内容を 0.8 倍**に縮めたもの（56 組すべてで
> 画布比 1.0、内容 bbox 比 0.805 / 0.803）。`menus50` は半分の解像度（0.5 / 0.5）。
> また形式はバケット固定ではなく**ファイル単位**（menus に DXT3 が 2、menus80 と
> menus50 に DXT5 が 23）。既定を `menus` にする結論自体は変わらない
> （`fancy_font/h_62x62` の内容 bbox が menus で 62x62 = タグと 1:1）。
> 詳細: `tmp/re/v905_img_pixels.md` §2 / §6。

```text
Book/fancy_font/h_62x62.dds   menus 64x64 DXT5 / menus50 32x32 DXT3 / menus80 64x64 DXT3
Book/fancy_font/a_70x61.dds   menus 128x64 DXT5 / menus50 64x32 DXT3 / menus80 128x64 DXT3
Book/fancy_font/i_51x61.dds   menus 64x64 DXT5 / menus50 32x32 DXT3 / menus80 64x64 DXT3
Book/BirthSign_The Warrior    menus 512x512 DXT5 / menus50 256x256 DXT5 / menus80 512x512 DXT5
Book/book_mark.dds            menus 128x1024 16bit / menus50 64x512 DXT3 / menus80 128x1024 DXT3
Book/book_background.dds      menus 2048x1024 16bit / menus50 1024x512 / menus80 2048x1024
```

- **`menus` と `menus80` は同寸で形式だけ違う（DXT5 vs DXT3）。80 は倍率ではなく画質段。**
  半分なのは `menus50` だけ（32x32 / 64x32 / 1024x512）。
- 既定は **`textures/menus/book/`（接尾辞なし）**。`Menus%s` の %s が空のとき `Menus` に
  なる書式と整合し、紙と栞（`book_mark` / `book_background`）は基底にだけ存在する
  （＝基底が原寸側）。`book_image_path.h` のマッピングを menus80 → menus に変更し、
  テストの期待値も更新（他レーンが入れた行）。
- 描画はタグ寸法へのストレッチなので、画質段の違いは鮮明さだけに効く。

## 8. デコーダの実装範囲と外部実装との一致

```text
実装     app/src/main/cpp/assets/dds_decode.h（DXT3 / DXT5 -> RGBA8888, straight alpha）
         DXT1 と 16bit 非圧縮は false（16bit は紙の別項目）
テスト   tests/dds_decode_tests.{h,cpp} assertion 10 件 + suite 行 1 = 11 record（合成ブロック）
         ・DXT3: 16 nibble の alpha を 1 個ずつ、565 色、索引補間、全ブロック走査 64x64
         ・DXT5: 8bit alpha の 8 段 / 6-alpha の 8 段 / 既知 3 バイト列 0x49 0x92 0x24
         ・拒否: DXT1 / 16bit / 切り詰め
外部一致 4 検体（menus の a_70x61 と BirthSign_The Warrior、menus80 の同 2 件）を
         Pillow 13.0 と比較 -> **RGBA 全バイト一致**
         1048576 + 32768 + 1048576 + 32768 バイト、差 0
```

- **6-alpha（a0 <= a1）の索引割り当ては code 6/7 が 0/255**。code 2..5 が 1/5 刻みの補間。
  実装当初は 0/255 を code 2/3 に置いており、`menus/fancy_font_a_70x61.dds` で
  **2116/8192 画素**の alpha がずれた（最大差 250）。Pillow の `BcnDecode.c`（135-146 行）と
  `bcdec.h`（`alpha[6]=0x00; alpha[7]=0xFF`）が一致して 6/7 と確定。
- 8-alpha（a0 > a1）は code 2..7 が 1/7 刻みの補間。こちらは当初から一致。
- 検証スクリプト: `dds_crosscheck.py` + `dds_crosscheck_dump.cpp`（同ディレクトリ）。
  Pillow は `/tmp/opencode/pylibs` の隔離 install で、プロジェクト依存は増やしていない。
- 統合時の契約: **RGBA8888・straight alpha**（プリマルチプライ禁止）、
  ブレンドは `SRC_ALPHA / ONE_MINUS_SRC_ALPHA`。DDS の寸法は全て 2 の冪（NPOT 不要）。
