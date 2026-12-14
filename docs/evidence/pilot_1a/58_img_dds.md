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

## 5. アンカー（画像の伸びる向き）

- menu の `<image>` は共通の描画で、紙（`book_background` 1152x856）が design y52 から
  device y65 に置かれ、下端 908 design / 1135 device まで**下へ**伸びる（既測の paper bbox）。
- 同じ呼び出しに画像ランが届く限り、y は上端で `-h` は無く、1024 の画像は y105 から
  **下へ**伸びて画面下端で切れる。「上へ抜ける」説は紙の幾何と矛盾する。
- 画像ラン専用の描画分岐の有無は未読（描画実装時に 1 命令で確定）。
