# #257 BSAFileExtractor iter_files sticky file_struct 修正

計測日: 2026-12-29。対象: ローカル未追跡の `tools/BSAFileExtractor/bethesda-structs/bethesda_structs/archive/bsa.py`（`.gitignore` の `tools/BSAFileExtractor/` により git 管理外）。ゲームデータ: `D:\Cargo\Ghidra\temp\Oblivion_Steam版\Data`（`/mnt/d/Cargo/Ghidra/temp/Oblivion_Steam版/Data`）。

## 原因

`BSAArchive.iter_files` が `file_struct` をアーカイブ単位で 1 回だけ選び、ループ内で圧縮レコードに切り替えたあと非圧縮レコードで戻さなかった（sticky file_struct）。`DLCShiveringIsles - Meshes.bsa`（header flags `0x703`、files 3017）は非圧縮 3 件（`upperbody.obj` / `hand.obj` / `arms.obj`）が圧縮レコードの直後に来るため、非圧縮データを zlib として読み `Error -3 while decompressing data: incorrect header check` で停止した。

## 修正

レコードごとに既定の `uncompressed_file_struct` から選び直し、archive flag と size の圧縮トグルビットが一致しないときだけ `compressed_file_struct` を使う（archive flag は既定値、size ビットは反転）。

```diff
         file_index = 0
-        file_struct = self.uncompressed_file_struct
-        if self.container.header.archive_flags.files_compressed:
-            file_struct = self.compressed_file_struct
 
         for directory_block in self.container.directory_blocks:
             # get directory path from directory block
             directory_path = PureWindowsPath(directory_block.name[:-1])
             for file_record in directory_block.file_records:
-                # choose the compressed file structure if compressed mask is set
+                # Resolve the compression state per record: the archive flag is
+                # the default and the size flag toggles it, so state must not
+                # leak from a compressed record into a following uncompressed one.
+                file_struct = self.uncompressed_file_struct
                 if file_record.size > 0 and (
                     self.container.header.archive_flags.files_compressed
                     != bool(file_record.size & self.COMPRESSED_MASK)
                 ):
                     file_struct = self.compressed_file_struct
 
                 file_container = file_struct.parse(
```

## 修正前（再現）

```text
DLCShiveringIsles - Meshes.bsa ver 103 flags 0x703 files 3017
  ok 2695 err (2695, 'error', 'Error -3 while decompressing data: incorrect header check')
Oblivion - Misc.bsa ver 103 flags 0x703 files 115
  ok 115 err None
```

## 修正後（検証）

ライブラリ直接（`BSAArchive.iter_files` 全件展開）:

```text
DLCShiveringIsles - Meshes.bsa: ok=3017/3017 empty=0 bytes=246310232 (1.7s)
Oblivion - Misc.bsa: ok=115/115 empty=1 bytes=7225307 (0.1s)
DLCFrostcrag.bsa: ok=49/49 empty=0 bytes=26505975 (0.2s)
DLCOrrery.bsa: ok=90/90 empty=0 bytes=27590106 (0.2s)
DLCHorseArmor.bsa: ok=46/46 empty=0 bytes=6189641 (0.1s)
```

CLI 展開（`tools/BSAFileExtractor/BSAFileExtractor.py`）:

```text
python3 BSAFileExtractor.py "Oblivion - Misc.bsa" -i <Data> -o <out>  -> exit=0, 115 files
python3 BSAFileExtractor.py "DLCShiveringIsles - Meshes.bsa" -i <Data> -o <out> -> exit=0, 3017 files
```

- 受入: SI BSA 3017/3017 抽出 PASS。
- 回帰: `Oblivion - Misc.bsa` 115 ファイル展開 PASS。
- 追加確認: 圧縮既定 ON の 3 アーカイブ（DLCFrostcrag / DLCOrrery / DLCHorseArmor）も全件成功（修正前は DLCOrrery 0 件、DLCFrostcrag 22 件、DLCHorseArmor 14 件で停止）。

## 注意

`tools/BSAFileExtractor/` は `.gitignore:45` で追跡対象外（commit `338953a0` で gitlink を外した経緯）。本修正はローカルツールへの適用のみで、リポジトリには差分を持たない。ローカルでの実行には `construct` / `attrs` / `lz4` が必要（検証時は Python 3.12 で construct 2.10.70 / attrs 26.1.0 / lz4 4.4.5 を一時ディレクトリへ導入して使用）。
