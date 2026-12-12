# #264 step 1: BSA header + hash against shipped archives（2026-12-13）

## 前提の訂正

**BSA リーダは既に存在する**（`rust/crates/bsa-core` + `bsa-ffi` + `app/src/main/cpp/assets/bsa_reader.cpp`、
`AssetManager::loadArchive`）。「現状 BSA 未対応」は古い。本チケットの実作業は
「既存実装の実データ検証 + 未確定部分（ArchiveInvalidation / 優先順位 / 未知フラグ保存）」に読み替える。

## 実データ（read-only, Steam Data）

`probe` は廃止し、既存 crate の example を使う:

```
cargo run --offline -q -p bsa-core --example inspect -- "<archive.bsa>"
```

### `Oblivion - Misc.bsa`（第一候補）

```
magic=0x00415342 version=0x67 flags=0x703 folders=10 files=115
folder names distinct=10 (header 10); file hashes ok=115 bad=0; compressed entries=0
```

- ヘッダの folders/files が実データ（10 / 115）と一致。
- 全 115 ファイルの保存ハッシュ = `compute_file_hash(full_path)`。
- `flags=0x703` に既定圧縮ビット（0x4）は無く、実際に圧縮 0 件。

### `Oblivion - Meshes.bsa`（第二候補、0x787）

```
magic=0x00415342 version=0x67 flags=0x787 folders=524 files=20182
folder names distinct=524 (header 524); file hashes ok=20182 bad=0; compressed entries=20182
```

- 20,182 ファイルのハッシュ一致、全件圧縮（0x4 が立つ）。
- `0x80` が立つ唯一の本編 BSA。embedded names 系の経路はここで踏む。

`cargo test --offline -p bsa-core`: 38 passed（golden ハッシュを含む）。

## ArchiveFlags の実値（6 本）

```text
ファイル                            flags   bit 0 1 2 3 4 5 6 7 8 9 10
Oblivion - Meshes.bsa               0x787    1 1 1 0 1 0 0 1 1 1 1
Oblivion - Misc.bsa                 0x703    1 1 0 0 0 0 0 0 1 1 1
Oblivion - Sounds.bsa               0x713    1 1 0 0 0 1 0 0 1 1 1
Oblivion - Textures - Compressed.bsa 0x707   1 1 1 0 0 0 0 0 1 1 1
Oblivion - Voices1.bsa              0x703    1 1 0 0 0 0 0 0 1 1 1
Oblivion - Voices2.bsa              0x703    1 1 0 0 0 0 0 0 1 1 1

bit: 0=0x1 folder names, 1=0x2 file names, 2=0x4 compressed default,
     3=0x8, 4=0x10, 5=0x20, 6=0x40, 7=0x80, 8=0x100, 9=0x200, 10=0x400
```

- `0x4`（既定圧縮）は **Meshes / Textures のみ**。Misc は 0x703 で持たない。
- `0x10` は **Sounds のみ**（Voices は 0x703 で持たない）。
- `0x80` は **Meshes のみ**。
- `0x100` / `0x200` / `0x400` は 6 本すべて。`0x40`（big-endian）は 0 本。
- `0x8` / `0x20` は 0 本。

## 実装上の含意

1. アーカイブ全体の 0x4 で分岐しない。ファイル単位のサイズ bit30（`0x40000000`）で反転する。
   `bsa-core` は `SIZE_COMPRESS_TOGGLE` として実装済み（Misc=全非圧縮、Meshes=全圧縮で確認）。
2. 未知ビットを落とさない。`BSAHeader::archiveFlags` は生値を保持しており、書き込みは別増分。
3. ハッシュ照合は `compute_file_hash(full_path)` で足りる（115 / 20,182 件一致）。
