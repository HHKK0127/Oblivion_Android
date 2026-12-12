# #264 step 2: 抽出の実検証と現行 APK の BSA 経路（2026-12-13）

## 1. 抽出検証（read-only）

検証器: `rust/crates/bsa-core/examples/verify.rs`（`extract_raw` / `extract_decompressed`）。

```
cargo run -q -p bsa-core --example verify -- "<archive.bsa>"
```

```text
Oblivion - Misc.bsa
  entries=115   size_ok=115   size_bad=0   magic_checked=95   magic_bad=0   decompressed=0

Oblivion - Meshes.bsa
  entries=20182 size_ok=20182 size_bad=0   magic_checked=8033 magic_bad=0   decompressed=20182
```

- 全エントリで **レコードの `size`（crate が bit30 をマスク済み）＝実バイト長**。
- マジック: `.dds` = `DDS `、`.nif` = `NetImmerse` / `Gamebryo File Format`、`.xml` は BOM/CR/LF を飛ばして `<`。
- Meshes は全 20,182 件を decompress し、展開後のデータでマジックを確認（`.nif` 8,033 件）。
- 初回に 2 件 "MAGIC MISMATCH" が出たが、いずれも**検査側の誤り**:
  - `menus\menu_labels.txt` は 0 バイトの正当なファイル。
  - `menus\message\message_menu.xml` は `CR LF <menu` で始まる。
  検査規則を直した上で 0 件。

## 2. 現行 APK の BSA 経路（read-only）

```text
loadArchive 呼び出し元:
  app/src/main/cpp/engine/renderer.cpp:3256  （起動時の BSA スキャン）
```

- **ハードコードされた 22 本のリスト**（`Oblivion - Meshes.bsa` 〜 `DLCVileLair.bsa`）を順に `loadArchive`。
- `sArchiveList` / `bInvalidateOlderFiles` は `app/src/main/cpp/system/oblivion_ini_defaults.cpp:68,73` に
  **既定値の表があるだけ**で、読み込み経路からは参照されていない。
- `AssetManager::loadFileData`（`asset_manager.cpp:525-560`）は
  **BSA（逆順 = 最後にロードしたものが優先）→ loose** の順で探す。
  つまり現状は **BSA が常に勝ち、loose は BSA に無いときだけ読まれる**。
  `bInvalidateOlderFiles=1`（既定）の「loose が新しいときだけ勝つ」は未実装。
- `fileExists` も BSA を先に見る。
- BSA 同士の衝突は `m_archives` の逆順（最後勝ち）。`asset_manager.cpp:460` でプラグイン優先度による
  `stable_partition` の並べ替えがある。

## 3. 一次資料（imozuru で取得）

新規保存:
- `sources/uesp-oblivion-ini-settings.md`
- `sources/uesp-mod-bsas-and-archive-invalidation.md`
- `sources/uesp-mod-bsa-repacking.md`

該当箇所（`uesp-mod-bsas-and-archive-invalidation.md:11`）:

```
The game looks through the BSAs first and then looks for newer loose data files.
If you install a mod containing files that are dated earlier than the BSA containing
files that it overlaps with, the game will still load the files in the BSAs unless you
use archive invalidation.
```

- 「BSA を先に見て、**より新しい** loose を探す」＝ loose 勝ちの条件は mtime。
- 同ページ 45-59 行に BSA Redirection（OBMM / BAIN / ArchiveInvalidation Invalidated!）の歴史。

## 4. 設計（実装前）

- `AssetManager` に `bInvalidateOlderFiles` を渡し、判定を**別関数**へ:
  - `0` → BSA 優先（比較しない）
  - `1`（既定）→ loose の mtime がアーカイブの mtime より新しければ loose、そうでなければ BSA
- 比較対象は**アーカイブファイルの mtime**（エントリ単位の時刻は BSA に無い）。
- `#18` の loose ESM settle（書き込み完了待ち）とは分離する。
- BSA 同士は `SArchiveList` 順を保持した「先頭勝ち／末尾勝ち」フラグ 1 つ。現状は末尾勝ち。
- 未知ビットは `archiveFlags` に生値で保持（書き込みは別増分）。
