# #266: [Archive] sArchiveList を INI から読む（2026-12-13）

## 確定した 3 点

### 1. INI の探索順

- 読むのは **`<dataPath>/Oblivion.ini`**（port の `SettingsManager` と同じ場所。`settings_manager.cpp:382`）。
  端末では `files/data/Oblivion.ini`。原作の `Documents/My Games/Oblivion/Oblivion.ini` は Android から
  到達できないため、`plugins.txt` と同じくデータ隣接に置く既存の port 規約に従う。
- ファイルが無い、またはキーが無いときは **既定値表**（`oblivion_ini_defaults.cpp:73` の 6 本）へフォールバック。
  `OblivionIni::get_string` が `kNone` → `kDefault` を返す経路をそのまま使う。
- DLC の BSA は原作ではランチャがインストール時に `sArchiveList` へ追記する。port にランチャは無いので、
  出荷 DLC の BSA が `dataPath` に実在し、INI に載っていない場合だけ**末尾へ追記**する（従来の 22 本相当）。
  **この追記は仮定**（原作ランチャの実測ではなく、DLC 未導入環境で 22 本を維持するための port 側補完）。
  追記位置（末尾＝先頭勝ちでは最低優先）も原作の実測ではない。実測できたらこの節を更新する。

### 2. 存在しない BSA

- **スキップして 1 回だけ警告**。起動は失敗させない（DLC 未導入が普通）。
- 警告は BSA スキャンの 1 回ゲート内なので、毎フレームは出ない。

### 3. 256 文字上限

- UESP (BSAs and Archive Invalidation, "Some Facts"): 「The sArchiveList is limited to 256 characters.」
  したがって **256 文字で切り詰め**、切ったことを警告に出す。
- 切り詰めはカンマ分割の前に行い、半端な末尾エントリを作らない。

## 優先方向（先頭勝ち／末尾勝ち）

- 原作は `sArchiveList` の**先頭が勝つ** `[中]`。根拠:
  - UESP `User:DavidJCobb/Sandboxes/Oblivion file handling`（逆コンパイル由来の解説、保存済み）:
    「searches through all loaded BSAs, in order from the earliest-loaded archive to the latest-loaded
    archive; this means that assets in vanilla archives are preferred over conflicting assets in mod archives」。
  - CS `Oblivion_Mods_FAQ` 5.4.1 の BSA-redirection: ダミー BSA を `SArchiveList` の**先頭**に置く例
    （`SArchiveList=DUMMYFILE.bsa, Oblivion - Meshes.bsa, ...`）。先頭＝最初に読まれる、の運用上の裏付け。
  - 同じ解説の注意: 「the game remembers the last archive that successfully provided a file; the next
    search will check that file first, out of order」→ **例外があり「ほぼ常に」先頭勝ち**。
    port はこの sticky キャッシュを実装していない（決定的に先頭勝ち）ので、そこは原作と差がある。
    差が出るのは「後方のアーカイブで当たったパスが次回も後方優先になる」場合だけ。
    redirection の再現には不要（ダミーは常に先頭）。差は #272 として起票。
  - 公式文書の記述ではないため `[確定]` にはしない。- 実装は `assets/archive_list.h` の `ArchivePriority` 1 つ:
  `kFirstListed`（原作・既定）と `kLastListed`（#266 以前の port の末尾勝ち）。
  `pickAsset()` は `archiveSearchOrder()` の返す順で探すため、両方向が同じ経路で効く。
- `ArchivePriority` は **`AssetManager` の設定値**（`setArchivePriority()` / `getArchivePriority()`）。
  INI のキーではなく、renderer は設定しない（既定の先頭勝ちのまま）。テストと将来の切替用のフックで、
  呼び出しごとの引数ではない。両方向テストはこの setter で切り替える。
- `reorderArchivesByPluginOrder()` はプラグイン BSA を「勝つ端」へ寄せる（先頭勝ちなら前、末尾勝ちなら後ろ）。

```text
assets/archive_list.h    parseArchiveList()（カンマ分割・trim・空要素除去・256 切り詰め）
                         archiveSearchOrder()（探索順）/ ArchivePriority
asset_manager.*          setArchivePriority() / pickAsset() が archiveSearchOrder() を使う
renderer.cpp             <dataPath>/Oblivion.ini の sArchiveList を読み、DLC を実在分だけ追記して順にロード
```

## テスト（`ArchiveListTests`）

```text
分割      : 前後空白の trim、空要素の除去、順序保持
256 文字  : truncated=true、256 を超えない、エントリは壊れない
境界      : カンマ直後で切れると最後の完全なエントリが残る / 256 ちょうどは切らない
探索順    : first=[0,1,2] / last=[2,1,0]、空リストは空
INI 無し  : OblivionIni は kDefault、6 本、先頭 Meshes / 末尾 Misc
INI あり  : ファイルの 2 本が既定を置き換える
ロード順  : minimal.bsa を A/B に複製し、A → 存在しない → B の順で
            2 本だけ残り、getArchivePaths() が [A, B]
優先方向  : 同じ A/B 集合・同じ B.esp で、先頭勝ちは [B, A]、末尾勝ちは [A, B]（毎回新しい AssetManager）
```

実行結果（`bash tools/host_tests/run_host_tests.sh`、`OBLIVION_TEST_BSA` 指定）:

```text
--- SUITE: ArchiveListTests ---
Archive List Test Results
Total: 23 | Pass: 23 | Fail: 0
--- SUITE RESULT: ArchiveListTests PASSED ---
--- SUITE RESULT: AssetPathTests PASSED ---
--- SUITE RESULT: AssetPriorityBsaTests PASSED ---
=== HOST RUNNER: ALL GREEN (0 suite(s) failed, 0 suite(s) skipped) ===
```

初回は失敗 1 件（22 中 21）。原因は**競合**で、依存関係の欠落ではない。
`run_host_tests.sh` は毎回 `rm -rf "$OBJ_DIR"` してから全 TU をコンパイルする（`run_host_tests.sh:439-442`、
「headers are not tracked, so caching them could silently link stale code」）ため、ヘッダの変更が
再コンパイルに反映されない経路は無い。失敗は、ビルド実行中に `archive_list.h` の切り詰め処理を
編集したため、その回の TU が旧ヘッダでコンパイルされたことによる。以後はビルド完了を待ってから編集する。
編集後に再実行して 23/23。


## 実機確認

- 起動ログで `sArchiveList` の出所（INI か既定）とロード本数が出る:
  `Loading BSA archives (dataPath: ..., sArchiveList: ... or built-in defaults)`。
- エミュレータは別セッションが使用中（pid 5103）のため、INI を書き換えた実機ログの確認は
  後日 1 回行う。ホスト側は上記の純関数＋AssetManager テストで代替する。
