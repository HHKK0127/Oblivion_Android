# #264: loose vs BSA の優先順位（2026-12-13）

## 規則

`[Archive] bInvalidateOlderFiles`（既定 1）。UESP `sources/uesp-mod-bsas-and-archive-invalidation.md:11`:
BSA を先に見て、より新しい loose を探す。loose がアーカイブより古いと BSA が勝つ。

- `0` → 比較せず BSA 優先。
- 既定 `1` → loose の mtime が**アーカイブの mtime より厳密に新しい**ときだけ loose。
- どちらかの mtime が取れない（0）→ BSA（例外は投げない）。
- 同秒・等値 → BSA（`>` のみ。既定挙動を動かさない）。

比較対象はアーカイブファイルの mtime（エントリ単位の時刻は BSA に無い）。

## 実装

```text
bsa_reader.h/.cpp     BSArchive::getMtimeSeconds()（open 時の stat、失敗は 0）
assets/asset_priority.h  looseFileBeatsArchive(invalidate, looseMtime, archiveMtime)（純関数）
asset_manager.h/.cpp  setInvalidateOlderFiles() / pickAsset()（fileExists と loadFileData の共通判定）
                      describeAsset()（デバッグ: 勝者と mtime）
renderer.cpp          [Archive] bInvalidateOlderFiles を既定値表から供給（BSA スキャン時に 1 回）
game_console.*        `resolveasset <path>`（テスト用フック）
```

- `#18` の loose ESM settle は別経路のまま（BSA には部分書き込みが無い）。
- BSA 同士は従来どおり逆順（最後にロードしたものが優先）。
- 未インストール BSA の「not found」警告は `archivesLoaded` ゲート内で 1 回だけ。今回の INI ログも同ゲート内へ移動。

## 検証 1: 純関数の単体テスト（AssetPathTests ケース 14）

```text
bInvalidate=0 は loose が新しくても BSA
bInvalidate=1 は loose が新しければ loose
bInvalidate=1 は loose が古ければ BSA
mtime 不明（BSA / loose）は BSA
同秒は BSA
```

## 検証 2: 実 BSA での end-to-end（別スイート `AssetPriorityBsaTests`）

`Oblivion - Misc.bsa`（115 files）を実際に開き、`menus/book_menu.xml` に対して
loose の mtime を変えながら `loadFileData` / `fileExists` を呼ぶ。

- 実アーカイブの探索順: `OBLIVION_TEST_BSA` → `OBLIVION_DATA_DIR/Oblivion - Misc.bsa` → 既定の Steam パス。
  どれも無ければ `SKIPPED` を出力して失敗にしない（他の環境でもホストテストが緑のまま）。
- 合成のみの 5 ケースは `AssetPathTests` ケース 14（純関数）で回る。このスイートは
  「実データでも同じ結論」の確認に限定する。
- loose の mtime を変えるのは `temp_directory_path()/oblivion_asset_priority_bsa` 配下だけ。
  アーカイブ自身の mtime は読み取りのみで、テスト後に不変であることを `archive mtime untouched` で記録する。

```text
[AssetManager] BSA archive loaded: .../Oblivion - Misc.bsa (115 files, compressed=no)
[AssetManager] Loaded file from BSA: menus/book_menu.xml (13900 bytes)                  # loose なし
[AssetManager] Loaded file from disk (loose wins): .../menus/book_menu.xml (13 bytes)   # loose が新しい
[AssetManager] Loaded file from BSA: menus/book_menu.xml (13900 bytes)                  # loose が古い
[AssetManager] Loaded file from BSA: menus/book_menu.xml (13900 bytes)                  # 同秒
[AssetManager] Loaded file from BSA: menus/book_menu.xml (13900 bytes)                  # bInvalidate=0
[AssetPriorityBsaTests] finished in 110.9 ms
Asset Priority BSA Test Results
Total: 7 | Pass: 7 | Fail: 0      # archive mtime untouched を含む
--- SUITE RESULT: AssetPriorityBsaTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped) ===
```

### スキップ時の可視化

実アーカイブが見つからない環境では、0 件で緑にならないよう件数と理由を出す。
`unshare -m -r` で Steam の `Data` を空ディレクトリに差し替えて実行した実際の出力:

```text
[AssetPriorityBsaTests] 0 run / SKIPPED (no BSA found: set OBLIVION_TEST_BSA or OBLIVION_DATA_DIR)
--- SUITE: AssetPriorityBsaTests ---
Asset Priority BSA Test Results
Total: 0 | Pass: 0 | Fail: 0 | SKIPPED (no BSA found: set OBLIVION_TEST_BSA or OBLIVION_DATA_DIR)
--- SUITE RESULT: AssetPriorityBsaTests SKIPPED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 1 suite(s) skipped) ===
```

## 検証 3: 実機（emulator-5554）

- 起動ログ: `I Renderer: bInvalidateOlderFiles=1 (loose vs BSA priority)`。
- コンソール `resolveasset menus/book_menu.xml` →
  `bsa .../files/data/Oblivion - Misc.bsa (menus/book_menu.xml, mtime=1796115558)`。
- 注意: 検証中に**別セッションが同じエミュレータへ `readbook` コマンドを送っていた**ため
  （`ConsoleInputBridge: Console command: readbook 0x0008DC4A` 等）、loose 側の実機確認は中断。
  エミュレータの `Oblivion.esm` は検証のため一時的に `.bak` へ退避したが、直ちに戻した。
  loose ファイル（`files/data/menus/book_menu.xml`）も削除済み。
- loose 勝ちの end-to-end は検証 2（実 BSA）で確認している。
