# #273: `Book/*.dds` の実在確認と変換規則（2026-12-14）

`IMG_UNRESOLVED` 19/19 の原因を、パスの実在から確認した。BSA は read-only で、
`rust/crates/bsa-core/examples/list_paths.rs`（新規・読み取り専用）で列挙した。

## 実在する格納先

```text
textures/menus80/book/<src の Book/ 以降を小文字化したもの>
```

- `Oblivion - Textures - Compressed.bsa` に `textures/menus80/book/` 配下が **58 パス**。
  例: `textures/menus80/book/elderscroll01.dds`、
  `textures/menus80/book/fancy_font/a_70x61.dds`。
- `Oblivion - Misc.bsa` の `menus/book_menu.xml` 等は UI XML で、画像ではない。

## ESM 側の src（実例）

```text
Book/fancy_font/h_62x62.dds
Book/fancy_font/v_63x62.dds
Book/MadnessArmor.dds
Book/ElderScroll01.dds
Book/BroadsheetHeader01.dds
```

区切りは `/`。大文字小文字はファイル名に混在（`ElderScroll01`、`a_70x61`）。

## 一致率（全 299 枚 / 181 冊）

```text
src 総数                         299（distinct 56）
textures/menus80/ + src で一致    296
DLCShiveringIsles - Textures.bsa   +2（MadnessArmor.dds / AmberArmor.dds）
この Steam 環境に存在しない         1（Book/Vehk_201x325.dds）
```

- 変換: `src` の `\` を `/` にし、先頭 `Book/`（大小無視）を除いて
  `textures/menus80/book/` に連結、全体を小文字化。
- 見つからない場合は raw の `src` をそのまま試す（mod がフルパスを書く場合）。
- `Vehk_201x325.dds` は base / SI / loose `Textures/` のどこにも無い。
  バニラ ESM の参照が残った未収録アセット（推定。原作側の欠落として記録）。

## 実装（レイアウトは変えない）

```text
ui/book_image_path.h        bookImageArchivePath(src)（純関数）
renderer.cpp の resolver    マップ → 見つからなければ raw、DDS ヘッダで実寸
```

- 折返し幅は従来どおり ESM 属性（#271）。この変更は「描画用 DDS が引けるか」だけ。
- `IMG_UNRESOLVED` はマップ後に解決できた枚数で減る（期待: base+SI で 298/299）。

## 検証

- 純関数テスト（`BookImageTokenTests`）: 変換 3 例、非 Book 0 件、短すぎる src。
- 実機の `IMG_UNRESOLVED` 減少は端末待ち（#266 以降と同じセッションで確認）。
