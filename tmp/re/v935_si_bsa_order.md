id: v935
title: v935 — SI BSA の候補順・選択分岐（Lane Y）
claim: exe 側の記載（既存解析）: 0x42F610（FUN_0042f610）が sArchiveList 値 [0xB04458] を 0x42F734 のコピーループで取り込み、0x42F567 の call 0x42ee80 で BSArchive を順に構築する（objdump_text.txt の 0x42f6
status: confirmed
kind: 確定
targets: 0x703, 0x42f610, 0x40000000, 0x42F567, 0x42F734, 0x707, 0x787, 0x00000907, 0x00000A47, 0x0000129C, 0x000025BB, 0x00002B0A
evidence: 確定(命令), 部分確定
created: 2026-12-16
split: none
claims:
  - {target: 0x42f610, status: hypothesis, text: "入力: `tmp/re/v930_asset_refs.md` / `tmp/re/v930_asset_refs.csv`（Lane X）、`tmp/re/v916_dlc_img3.md`、`app/src/main/cpp` / `rust/crates` のソース（読むだけ）、`/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data`（17 BSA）、`/mnt/d/re/Oblivion.exe` の既存解析（`tmp/re/s60_io.md` と `objdump_text.txt` 0x42f610 周辺）。"}
  - {target: 0x42F610, status: hypothesis, text: "- exe 側の記載（既存解析）: `0x42F610`（`FUN_0042f610`）が `sArchiveList` 値 [0xB04458] を `0x42F734` のコピーループで取り込み、`0x42F567` の `call 0x42ee80` で BSArchive を順に構築する（`objdump_text.txt` の 0x42f610 ブロック、`tmp/re/s60_io.md` §3.3 の 196-212 行）。探索順がこのロード順に従い先頭勝ち（+ 最後にヒットしたアーカイブを先に調べる sticky）という点は既存 `docs/evidence/266/01_archive_list.md` と `docs/evidence/272/01_sticky.md` が UESP の逆コンパイル解説を根拠に **[部分確定]**（原典の当該検索命令は今回再逆アセンブルしていない）。app の DLC 追記位置「末尾」は #266 の文書でも port 側補完の仮定と明記されている。"}
  - {target: 0x3FFFFFFF, status: hypothesis, text: "- X が挙げた重複骨格 2 種の実体 [確定(命令)]（probe 実測。size_field は生 u32、stored は `& 0x3FFFFFFF`、compressed は archive flags bit2 XOR `0x40000000`）:"}
  - {target: 0x000025BB, status: hypothesis, text: "meshes\\characters\\_male\\skeleton.nif     Oblivion - Meshes.bsa             0     408171103   0x000025BB   9659   True"}
  - {target: 0x40002544, status: hypothesis, text: "meshes\\characters\\_male\\skeleton.nif     DLCShiveringIsles - Meshes.bsa    6     122097469   0x40002544   9540   True"}
  - {target: 0x00002B0A, status: hypothesis, text: "meshes\\characters\\_male\\skeletonbeast.nif Oblivion - Meshes.bsa            0     408180762   0x00002B0A  11018   True"}
  - {target: 0x40002A5E, status: hypothesis, text: "meshes\\characters\\_male\\skeletonbeast.nif DLCShiveringIsles - Meshes.bsa   6     122116582   0x40002A5E  10846   True"}
  - {target: 0x00000A47, status: hypothesis, text: "textures\\clutter\\metalsmith\\hotmetal.dds  Oblivion - Textures - Compressed 1    272122737   0x00000A47   2631   True"}
  - {target: 37777503, status: hypothesis, text: "textures\\clutter\\metalsmith\\hotmetal.dds  DLCShiveringIsles - Textures.bsa  7     37777503    0x4000264E   9806   True"}
  - {target: 00013640, status: hypothesis, text: "1  NPC_ SESheogorath                00013640  sub=2    Characters\\_Male\\skeletonSESheogorath.nif  MODL  その他（骨格）"}
  - {target: 0001208F, status: hypothesis, text: "2  RACE GoldenSaint                 0001208F  sub=13   Characters\\GoldenSaint\\HeadSaint.dds      ICON  頭部 head INDX=0"}
  - {target: 0005308E, status: hypothesis, text: "3  RACE Sheogorath                  0005308E  sub=34   Characters\\Sheogorath\\Beard.NIF           MODL  頭部 head INDX=6"}
  - {target: 0x40002565, status: hypothesis, text: "1  meshes/characters/_male/skeletonsesheogorath.nif                  DLCShiveringIsles - Meshes.bsa (6)    122107009   0x40002565   9573   True"}
  - {target: 0x40003145, status: hypothesis, text: "2  textures/characters/goldensaint/headsaint.dds                     DLCShiveringIsles - Textures.bsa (7)  256096979   0x40003145  12613   True"}
  - {target: 18650654, status: hypothesis, text: "3  meshes/characters/sheogorath/beard.nif                            DLCShiveringIsles - Meshes.bsa (6)    18650654    0x40004776  18294   True"}
  - {target: 0x67, status: hypothesis, text: "- **BSA バージョン/フラグ**: 対象 4 BSA のヘッダは実測 `ver=0x67`（Meshes flags=0x787、Textures-Compressed flags=0x707、SI Meshes flags=0x703、SI Textures flags=0x703。`/tmp/opencode/v935_probe_out.txt`）。app の `BSArchive::open` は 0x67 以外でも `LOGD` 警告のみで拒否しない（`bsa_reader.cpp:121-123`）。圧縮は `header.is_compressed()` に file record の `0x40000000` トグルを XOR（`bsa-core/src/lib.rs:441-444`、定数 `SIZE_COMPRESS_TOGGLE`/`FLAG_COMPRESSED` は `format.rs:26,29`）。SI の flags 0x703 はアーカイブ既定非圧縮（bit2=0）だが、対象レコードはすべて `0x40000000` 付きなので `compressed=True` と判定され、`extractFileDecompressed` 経路で展開される（`asset_manager.cpp:580`、`bsa_reader.cpp:241-267`）。base flags 0x787/0x707 は bit2=1 で、トグル無しレコードは compressed=True（下記陰性対照値で確認）。"}
  - {target: 0x67, status: hypothesis, text: "- 制約まとめ: ESM 相対パス（`\\` 可）で、ルートは拡張子別優先（.nif → meshes、.dds → textures）。BSA 内パスは大小文字無視・区切り両対応で解決可能。`Data\\` 付きパスは app の経路では解決しない。対象 SI 2 本は version 0x67・app が解釈できる flags/圧縮トグルで、検索経路から引ける。"}
  - {target: 0x00000907, status: hypothesis, text: "- 対象は RACE Imperial `0x00000907` head MODL の `Characters\\Imperial\\HeadHuman.NIF`（X CSV `resolve_class=base`）と、同 head ICON の `Characters\\Imperial\\HeadHuman.dds`。ESM 相対パスから candidate[0]=`characters/imperial/headhuman.{nif,dds}`、candidate[1]=`meshes|textures/characters/imperial/headhuman.{nif,dds}`。"}
  - {target: 0x0000D39E, status: hypothesis, text: "meshes\\characters\\imperial\\headhuman.nif       Oblivion - Meshes.bsa (0)                  372949095   0x0000D39E   54174   True"}
  - {target: 0x0000129C, status: hypothesis, text: "textures\\characters\\imperial\\headhuman.dds     Oblivion - Textures - Compressed.bsa (1)   508844523   0x0000129C    4764   True"}
  - {target: 0x00013640, status: hypothesis, text: "- 条件3（X 25 件から 3 件の机上解決）: **PASS**（事実 3: NPC_ `0x00013640` MODL / GoldenSaint `0x0001208F` ICON / Sheogorath `0x0005308E` MODL の 3 件を candidate index 1 で SI index 6/7 に実測 offset/size 付きで解決）"}
  - {target: 0x703, status: hypothesis, text: "- 条件4（検索経路が SI を引けるかと制約確認）: **PASS**（事実 4: 大小文字無視・区切り両対応を `path.rs`/`lib.rs` で確認、`Data\\` prefix は非対応、SI flags 0x703 の XOR 圧縮処理を確認）"}
  - {target: 0x42f610, status: hypothesis, text: "- exe の「最初にヒットした BSA が勝つ」優先方向と sticky の原典命令は、今回 `0x42f610` 内の `sArchiveList` コピー（0x42f734）・BSArchive 構築呼出（0x42f567）までしか objdump を再確認していない。優先方向は既存 `tmp/re/s60_io.md` / `docs/evidence/266` / `docs/evidence/272` の記述に基づく **[部分確定]**。また app が DLC を `sArchiveList` 末尾へ追記する順序は #266 でも port 側補完の仮定とされている。"}
  - {target: 0x703, status: hypothesis, text: "- app バイナリを実機または host で動かしての SI Textures（flags 0x703）展開・描画の実行確認は、本レーンが read-only・ビルド/adb 禁止のため未実施（コード経路と BSA ヘッダ/エントリ実測のみ）。`Data\\` prefix が実際に渡された場合の失敗はコードと probe の机上確認で、実機ログは未確認。"}
値表: claims.tsv#48096-48119, targets.tsv

# v935 — SI BSA の候補順・選択分岐（Lane Y）

計測日: 2026-12-16。Lane Y（`app/`・`rust/`・`docs/` 編集なし、端末/adb 不使用、commit なし、正典 read-only）。
入力: `tmp/re/v930_asset_refs.md` / `tmp/re/v930_asset_refs.csv`（Lane X）、`tmp/re/v916_dlc_img3.md`、`app/src/main/cpp` / `rust/crates` のソース（読むだけ）、`/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data`（17 BSA）、`/mnt/d/re/Oblivion.exe` の既存解析（`tmp/re/s60_io.md` と `objdump_text.txt` 0x42f610 周辺）。
probe: `/tmp/opencode/v935_probe.py`、出力: `/tmp/opencode/v935_probe_out.txt`。
出力: 本ファイル。

## 質問

1. 候補に SI の Textures / Meshes（`DLCShiveringIsles - Textures.bsa` / `DLCShiveringIsles - Meshes.bsa`、および `Oblivion - Meshes.bsa` / `Oblivion - Textures - Compressed.bsa` 等）が入るか、入る順をコード行番号付きで示す。端末に SI BSA が存在する場合と無い場合を分ける。
2. 同一パスが base と SI の双方にある場合の解決優先（先勝ち/後勝ち、候補順、重複パスの扱い）を、app コードと必要なら exe 命令で示す。X が挙げた重複骨格 2 種を実例にする。
3. X の 25 件から 3 件を選び、実際の BSA 内所在と候補順で机上解決できることを確認する（FormID/参照元、パス、base 不在、SI 所在、候補 index）。
4. 実際に app の検索経路（BSA 関数）が SI を引けるか、コード上の制約（大小文字、パス区切り、`Data\` prefix、BSA バージョン/フラグ）も確認する。

## 事実

### 1. 候補生成と SI BSA の追加順 [確定(命令)]（ソース実読＋probe 実行）

- 既定の `sArchiveList` は 6 本のベース BSA（`app/src/main/cpp/system/oblivion_ini_defaults.cpp:73`）:
  `Oblivion - Meshes.bsa, Oblivion - Textures - Compressed.bsa, Oblivion - Sounds.bsa, Oblivion - Voices1.bsa, Oblivion - Voices2.bsa, Oblivion - Misc.bsa`。
- `Renderer::loadBSAArchives()` は `<dataPath>/Oblivion.ini` があれば `[Archive] sArchiveList` を優先し、無ければ既定表を `oblivion::parseArchiveList` に渡す（`app/src/main/cpp/engine/renderer.cpp:3296-3305`、`app/src/main/cpp/assets/archive_list.h:54-85`）。DLC 拡張子の 256 文字切り詰めは INI 値のパース時だけで、DLC 追記はその後なので影響しない。
- DLC 候補配列 `kDlcArchives` の順序（`renderer.cpp:3263-3279`）:
  1. `DLCShiveringIsles - Meshes.bsa`
  2. `DLCShiveringIsles - Textures.bsa`
  3. `DLCShiveringIsles - Textures - Compressed.bsa`
  4. `DLCShiveringIsles - Sounds.bsa`
  5. `DLCShiveringIsles - Voices.bsa`
  6. `DLCShiveringIsles - Misc.bsa`
  7. `Knights.bsa`
  8. `DLCBattlehornCastle.bsa`
  9. `DLCFrostcrag.bsa`
  10. `DLCHorseArmor.bsa`
  11. `DLCMehrunesRazor.bsa`
  12. `DLCOrrery.bsa`
  13. `DLCSpellTomes.bsa`
  14. `DLCThievesDen.bsa`
  15. `DLCVileLair.bsa`
- 追記ループ（`renderer.cpp:3311-3323`）: `archiveNames` に大小文字無視で既に載っている DLC は `continue`（INI 既記載の順を維持）。未記載なら `dataPath + "/" + dlc` を `std::ifstream(dlc, binary).good()` で実在確認し、実在時だけ `archiveNames.emplace_back(dlc)`。つまり **候補順 = INI/既定の列挙順、その後ろへ kDlcArchives の順**。
- ロードループ（`renderer.cpp:3328-3334`）: `assetManager->loadArchive(bsa)` が成功したものだけ `loadedCount++`。`AssetManager::loadArchive` は `BSArchive::open` 成功時のみ `m_archives.push_back`（`app/src/main/cpp/assets/asset_manager.cpp:141-161`、push は 160 行目）。失敗した BSA は警告 1 回でスキップされ、`m_archives` に空スロットは作られない。
- PC の正典 Data 17 BSA に既定 INI を適用した場合の予測 `m_archives` 順（`/tmp/opencode/v935_probe_out.txt`、実在確認込み）:

```text
index  archive                                由来
  0    Oblivion - Meshes.bsa                  既定 sArchiveList #1
  1    Oblivion - Textures - Compressed.bsa   既定 sArchiveList #2
  2    Oblivion - Sounds.bsa                  既定 sArchiveList #3
  3    Oblivion - Voices1.bsa                 既定 sArchiveList #4
  4    Oblivion - Voices2.bsa                 既定 sArchiveList #5
  5    Oblivion - Misc.bsa                    既定 sArchiveList #6
  6    DLCShiveringIsles - Meshes.bsa         kDlcArchives 追記（実在）
  7    DLCShiveringIsles - Textures.bsa       kDlcArchives 追記（実在）
  8    DLCShiveringIsles - Sounds.bsa         kDlcArchives 追記（実在）
  9    DLCShiveringIsles - Voices.bsa         kDlcArchives 追記（実在）
 10    Knights.bsa                            kDlcArchives 追記（実在）
 11    DLCBattlehornCastle.bsa                kDlcArchives 追記（実在）
 12    DLCFrostcrag.bsa                       kDlcArchives 追記（実在）
 13    DLCHorseArmor.bsa                      kDlcArchives 追記（実在）
 14    DLCOrrery.bsa                          kDlcArchives 追記（実在）
 15    DLCThievesDen.bsa                      kDlcArchives 追記（実在）
 16    DLCVileLair.bsa                        kDlcArchives 追記（実在）
```

  未実在のため追記されなかった候補: `DLCShiveringIsles - Textures - Compressed.bsa` / `DLCShiveringIsles - Misc.bsa` / `DLCMehrunesRazor.bsa` / `DLCSpellTomes.bsa`。Data の BSA 総数は 17 で、上表 17 本と一致した（probe 出力 `BSA count on Data: 17`）。

- **SI BSA が端末に存在する場合**: INI（または既定）の後に `kDlcArchives` 順で `archiveNames` に入り、open 成功なら `m_archives` の末尾側（上表では 6/7、Sounds/Voices も 8/9）に積まれる。SI Meshes と SI Textures はこの順（Meshes が先、Textures が後）。INI が既に SI を列挙していればその位置・順は INI の通りで、重複追記はしない（大小文字無視）。
- **SI BSA が端末に存在しない場合**: `dlcFile.good()` が偽なので `archiveNames` にすら入らない。INI が明示列挙していても `loadArchive` の `BSArchive::open` が失敗し、`m_archives` には積まれず警告ログのみ（`renderer.cpp:3328-3334`、`asset_manager.cpp:149-160`）。起動は継続し、SI 専用パスは未解決のままになる。
- 追加の並べ替え `AssetManager::reorderArchivesByPluginOrder`（`asset_manager.cpp:460-494`）は launcher の Play コールバック（`renderer.cpp:2924-2931`）からのみ呼ばれる。`plugins.txt` 経路（`renderer.cpp:3355-3369`）は `loadPluginsFile` 後そのまま return し、この並べ替えを呼ばない。並べ替えはプラグイン名 `X.esp` → `x.bsa` に一致する BSA だけを先頭へ stable_partition する規則で、`DLCShiveringIsles.esp` → `dlcshiveringisles.bsa` は `dlcshiveringisles - meshes.bsa` に一致しないため **SI BSA は移動しない**（base と SI の相対順は保たれる）。

### 2. 同一パス重複時の優先規則（app コード） [確定(命令)]（ソース実読）

- 候補パスは `buildAssetPathCandidates` の順に `loadFileData` が先頭から試し、最初に `pick.found` になった候補で即 return（`asset_manager.cpp:548-556`、`rust/crates/assets-core/src/asset_path.rs:30-88`）。ESM 相対パス `characters\foo.nif` なら、0-based で candidate[0]=`characters/foo.nif`（ルート無し）、candidate[1]=`meshes/characters/foo.nif`（`.nif/.kf/.kfa` の拡張子別ルート優先）、その後に残りルート（textures/sound/...）。`.dds` は candidate[1]=`textures/...`。候補間は **先勝ち**。
- アーカイブ間の探索は `pickAsset`（`asset_manager.cpp:653-700`）。既定の優先方向は `m_archivePriority = kFirstListed`（`asset_manager.h:171`、renderer から `setArchivePriority` は呼ばれない。呼出はテストのみ）。`archiveSearchOrder(count, kFirstListed)` は `[0,1,...,count-1]`（`archive_list.h:88-95`）。ループはその順に `m_archives[i]->findFile(candidate)` を呼び、**最初にヒットしたアーカイブで break**（`asset_manager.cpp:676-683`）。同じパスのエントリを複数集めたりマージしたりしない。base が index 0/1、SI Meshes/Textures が index 6/7 なので、静的な既定では **base が先勝ち**。
- ただし **sticky 回転 (#272)** がある: `rotateSearchOrder(archiveSearchOrder(...), m_lastHitArchiveIndex)` で、前回ヒットしたアーカイブが探索順の先頭に回る（`asset_manager.cpp:671-673`、`archive_list.h:97-112`）。ヒット時に `m_lastHitArchiveIndex` を更新（`asset_manager.cpp:680`）、`closeAllArchives()` で -1 に戻る（`asset_manager.cpp:180-183`）。したがって重複パスの実効勝者は「回転後順序の先頭」= 原則 base 先勝ちだが、**直前の別 lookup が SI アーカイブ（index 6/7）でヒットしていれば SI が勝つ**ことがある。
- loose との比較は BSA 探索とは別（`asset_manager.cpp:685-699`、`asset_priority.h`）。今回の対象 3 件・陰性対照 2 件・重複 3 件はいずれも Data に loose が無い（probe 出力 `loose absent`）ので loose は介在しない。
- exe 側の記載（既存解析）: `0x42F610`（`FUN_0042f610`）が `sArchiveList` 値 [0xB04458] を `0x42F734` のコピーループで取り込み、`0x42F567` の `call 0x42ee80` で BSArchive を順に構築する（`objdump_text.txt` の 0x42f610 ブロック、`tmp/re/s60_io.md` §3.3 の 196-212 行）。探索順がこのロード順に従い先頭勝ち（+ 最後にヒットしたアーカイブを先に調べる sticky）という点は既存 `docs/evidence/266/01_archive_list.md` と `docs/evidence/272/01_sticky.md` が UESP の逆コンパイル解説を根拠に **[部分確定]**（原典の当該検索命令は今回再逆アセンブルしていない）。app の DLC 追記位置「末尾」は #266 の文書でも port 側補完の仮定と明記されている。

#### 重複実例（base と SI の双方に同名パス）

- 4 アーカイブ（base Meshes / base Textures-Compressed / SI Meshes / SI Textures）の実ディレクトリ走査結果（`/tmp/opencode/v935_probe_out.txt`）:
  - Meshes 同士の重複 141 キー（内訳: `.kf` 130、`.nif` 11）。
  - Textures 同士の重複 5 キー（すべて `textures\clutter\metalsmith\` 配下の `.dds`: `hotmetal.dds`, `hotmetal_g.dds`, `hotmetal_n.dds`, `stonetrough.dds`, `stonetrough_n.dds`）。
- X が挙げた重複骨格 2 種の実体 [確定(命令)]（probe 実測。size_field は生 u32、stored は `& 0x3FFFFFFF`、compressed は archive flags bit2 XOR `0x40000000`）:

```text
パス（正規化）                            アーカイブ                       index  offset      size_field  stored  compressed
meshes\characters\_male\skeleton.nif     Oblivion - Meshes.bsa             0     408171103   0x000025BB   9659   True
meshes\characters\_male\skeleton.nif     DLCShiveringIsles - Meshes.bsa    6     122097469   0x40002544   9540   True
meshes\characters\_male\skeletonbeast.nif Oblivion - Meshes.bsa            0     408180762   0x00002B0A  11018   True
meshes\characters\_male\skeletonbeast.nif DLCShiveringIsles - Meshes.bsa   6     122116582   0x40002A5E  10846   True
textures\clutter\metalsmith\hotmetal.dds  Oblivion - Textures - Compressed 1    272122737   0x00000A47   2631   True
textures\clutter\metalsmith\hotmetal.dds  DLCShiveringIsles - Textures.bsa  7     37777503    0x4000264E   9806   True
```

- 机上の勝者: `m_lastHitArchiveIndex` が -1/0 の初期状態では search order `[0,1,2,...,6,...]` の index 0 が `skeleton.nif` / `skeletonbeast.nif` を持つので **Oblivion - Meshes.bsa 版が勝つ**。一方、直前の lookup が SI Meshes（index 6）でヒットして sticky が 6 を指していると、回転順は `[6,7,...,16,0,1,...]` となり **DLCShiveringIsles - Meshes.bsa 版が勝つ**。`hotmetal.dds` も同様に初期は index 1（base Textures）、直前ヒットが SI Textures（index 7）なら index 7（SI）が勝つ。重複は「1 本に統合」されず、この回転次第でどちらか一方が返る。

### 3. X の 25 件から選んだ 3 件の机上解決 [確定(命令)]（BSA 実読＋X CSV 突合）

選定: 異なるパターンを含む 3 件（NPC_ の MODL / RACE の head ICON / RACE の head MODL）。X CSV の 25 件（23 ユニークパス）はいずれも `resolve_class=dlc_only`、`base_bsa` 空、`dlc_bsa` は SI Meshes か SI Textures、`loose_hit=false`。今回 4 BSA を直接走査した結果、下表の 3 パスは **base 2 本には存在せず、SI 側 1 本だけに存在**（`/tmp/opencode/v935_probe_out.txt`、size/offset は v930 CSV と一致）。全 17 BSA の突合でも DLC1/2/3 のヒットは SI の 1 本のみ（既存 v930 全 17 BSA 走査および `/tmp/opencode/v923/bsa_files.tsv` の該当行 1 件のみ）。

```text
#  参照元                           FormID    rec/sub  ESM raw パス                        ESM tag  部品
1  NPC_ SESheogorath                00013640  sub=2    Characters\_Male\skeletonSESheogorath.nif  MODL  その他（骨格）
2  RACE GoldenSaint                 0001208F  sub=13   Characters\GoldenSaint\HeadSaint.dds      ICON  頭部 head INDX=0
3  RACE Sheogorath                  0005308E  sub=34   Characters\Sheogorath\Beard.NIF           MODL  頭部 head INDX=6

#  候補 index1（0-based、実際にヒット）                              ヒット BSA（m_archives index）       offset      size_field  stored  compressed
1  meshes/characters/_male/skeletonsesheogorath.nif                  DLCShiveringIsles - Meshes.bsa (6)    122107009   0x40002565   9573   True
2  textures/characters/goldensaint/headsaint.dds                     DLCShiveringIsles - Textures.bsa (7)  256096979   0x40003145  12613   True
3  meshes/characters/sheogorath/beard.nif                            DLCShiveringIsles - Meshes.bsa (6)    18650654    0x40004776  18294   True
```

- 候補列は各 ESM 生パス（`\`→`/` 変換後）で 10 個: candidate[0] はルート無しの `characters/...`（この 3 件では 4 BSA いずれにも該当エントリなし）、candidate[1] が拡張子別ルート付き（`.nif` → `meshes/...`、`.dds` → `textures/...`）で上表の SI エントリに一致。base 2 本（index 0,1）はそのパスを持たないため、通常探索順 `0,1,...,6,7,...` でも SI の index 6/7 まで進んでヒットする。
- `m_archives` の index 6/7 は「既定 INI + Data に SI BSA が実在する」PC 正典の構成での値。INI が SI を先頭側に列挙している構成では index は INI 順に依存するが、base にパスが無いため相対順がどうであれ SI 側で解決する。

### 4. app の検索経路が SI を引けるか・制約 [確定(命令)]（ソース実読）

- 呼び出し鎖: `AssetManager::loadFileData(path)` が `\` を `/` に置換（`asset_manager.cpp:549-550`）→ `buildAssetPathCandidates`（552）→ 各候補で `pickAsset`（553）→ `m_archives[i]->findFile(candidate)`（677）→ `BSArchive::findFile`（`bsa_reader.cpp:274-288`）→ `bsa_find_file` → `bsa-core` `Archive::find_file`（`rust/crates/bsa-core/src/lib.rs:242-251`）。SI BSA も base と同じ `m_archives` に通常の `BSArchive` として積まれるので、別系統の除外・別ルートは無い。
- **大小文字**: `normalize_lookup_path` が ASCII `A`-`Z` を小文字化し `\` を `/` に正規化（`rust/crates/bsa-core/src/path.rs:11-21`）、ハッシュ後 `entry.lookup_path == normalized` で照合（`lib.rs:242-251`）。大文字小文字・`\`/`/` の差は吸収される（`bsa_reader.cpp` の FFI コメントも same）。
- **`Data\` prefix**: app の候補生成は `Data\` / `Data/` を剥がさない。`asset_path.rs:30-88` は先頭セグメントが 9 ルート（meshes/textures/...）かだけを見るので、`Data\Meshes\...` は candidate[0]=`Data/...`、以降 `meshes/Data/...` 等になり一致しない（probe の `Data-prefix candidates` 出力で 10 候補を確認）。ESM の MODL/ICON は X の実測どおり `Data\` 無しの相対パスなので本件では問題にならない。先頭 `/` は 2 番目以降の候補で除去される（`asset_path.rs:38-47`）。
- **BSA バージョン/フラグ**: 対象 4 BSA のヘッダは実測 `ver=0x67`（Meshes flags=0x787、Textures-Compressed flags=0x707、SI Meshes flags=0x703、SI Textures flags=0x703。`/tmp/opencode/v935_probe_out.txt`）。app の `BSArchive::open` は 0x67 以外でも `LOGD` 警告のみで拒否しない（`bsa_reader.cpp:121-123`）。圧縮は `header.is_compressed()` に file record の `0x40000000` トグルを XOR（`bsa-core/src/lib.rs:441-444`、定数 `SIZE_COMPRESS_TOGGLE`/`FLAG_COMPRESSED` は `format.rs:26,29`）。SI の flags 0x703 はアーカイブ既定非圧縮（bit2=0）だが、対象レコードはすべて `0x40000000` 付きなので `compressed=True` と判定され、`extractFileDecompressed` 経路で展開される（`asset_manager.cpp:580`、`bsa_reader.cpp:241-267`）。base flags 0x787/0x707 は bit2=1 で、トグル無しレコードは compressed=True（下記陰性対照値で確認）。
- 制約まとめ: ESM 相対パス（`\` 可）で、ルートは拡張子別優先（.nif → meshes、.dds → textures）。BSA 内パスは大小文字無視・区切り両対応で解決可能。`Data\` 付きパスは app の経路では解決しない。対象 SI 2 本は version 0x67・app が解釈できる flags/圧縮トグルで、検索経路から引ける。

## 陰性対照

- **vanilla のみのパスが SI に引っ張られないこと** [確定(命令)]（probe 実測＋コード）:
  - 対象は RACE Imperial `0x00000907` head MODL の `Characters\Imperial\HeadHuman.NIF`（X CSV `resolve_class=base`）と、同 head ICON の `Characters\Imperial\HeadHuman.dds`。ESM 相対パスから candidate[0]=`characters/imperial/headhuman.{nif,dds}`、candidate[1]=`meshes|textures/characters/imperial/headhuman.{nif,dds}`。
  - BSA 内一覧（4 本直接走査）では両パスとも **Oblivion - Meshes.bsa（index 0）または Oblivion - Textures - Compressed.bsa（index 1）だけに存在**し、SI Meshes / SI Textures には不存在。loose も Data に無い。全 17 BSA の `/tmp/opencode/v923/bsa_files.tsv` でも該当行は base の 1 行のみ（DLC 側 0 件）。

```text
陰性対照パス（正規化）                         ヒットアーカイブ（index）                  offset      size_field  stored  compressed
meshes\characters\imperial\headhuman.nif       Oblivion - Meshes.bsa (0)                  372949095   0x0000D39E   54174   True
textures\characters\imperial\headhuman.dds     Oblivion - Textures - Compressed.bsa (1)   508844523   0x0000129C    4764   True
```

  - 探索順 `0,1,2,...` で index 0/1 がヒットし、SI は probe される前に確定する。仮に sticky が SI（6/7）を指していても SI に当該パスが無いので `findFile` は None、順次他のアーカイブへ進んで base 0/1 が返る。よって SI の有無・sticky 状態に関わらず base のパスで解決する。SI BSA が端末に無い場合も同じく base のみで解決する。

## 判定

- 条件1（SI Textures/Meshes の候補有無と順序、SI 存在/不在の分岐をコード行付きで示した）: **PASS**（事実 1: `renderer.cpp:3296-3334`、`kDlcArchives` 3263-3279、実在時のみ追記、open 成功分のみ `m_archives` へ）
- 条件2（base と SI の重複時の優先規則を app コード＋重複実例で示した）: **PASS**（事実 2: `asset_manager.cpp:653-700`、`archive_list.h:88-112`、`asset_manager.h:171`、重複 146 キーと 2 骨格 NIF の実測値。既定は先頭 base 勝ち、sticky で SI 勝ちに回転し得る）
- 条件3（X 25 件から 3 件の机上解決）: **PASS**（事実 3: NPC_ `0x00013640` MODL / GoldenSaint `0x0001208F` ICON / Sheogorath `0x0005308E` MODL の 3 件を candidate index 1 で SI index 6/7 に実測 offset/size 付きで解決）
- 条件4（検索経路が SI を引けるかと制約確認）: **PASS**（事実 4: 大小文字無視・区切り両対応を `path.rs`/`lib.rs` で確認、`Data\` prefix は非対応、SI flags 0x703 の XOR 圧縮処理を確認）
- 陰性対照（vanilla のみのパスが SI に引っ張られず base で解決）: **PASS**（`HeadHuman.NIF`/`HeadHuman.dds` は SI 不在・base index 0/1 のみ、sticky でも SI は miss して base に落ちる）
- 停止条件（候補生成が動的で順序が読めない）: **非該当**（候補生成は静的な `kDlcArchives` 配列順＋INI 順で、ソース上完全に決定的）

## 未確認

- 端末（実機/エミュレータ）の `files/data` に SI BSA が実際に何本存在するか、端末 `Oblivion.ini` に SI が列挙されているか、実機起動ログでの `Loaded N / M BSA archives` は adb/端末禁止のため未確認。本報告の存在/不在分岐はコード読解に基づく。
- exe の「最初にヒットした BSA が勝つ」優先方向と sticky の原典命令は、今回 `0x42f610` 内の `sArchiveList` コピー（0x42f734）・BSArchive 構築呼出（0x42f567）までしか objdump を再確認していない。優先方向は既存 `tmp/re/s60_io.md` / `docs/evidence/266` / `docs/evidence/272` の記述に基づく **[部分確定]**。また app が DLC を `sArchiveList` 末尾へ追記する順序は #266 でも port 側補完の仮定とされている。
- app バイナリを実機または host で動かしての SI Textures（flags 0x703）展開・描画の実行確認は、本レーンが read-only・ビルド/adb 禁止のため未実施（コード経路と BSA ヘッダ/エントリ実測のみ）。`Data\` prefix が実際に渡された場合の失敗はコードと probe の机上確認で、実機ログは未確認。
- INI の `sArchiveList` が実ファイル名と大小文字違いで書かれていた場合、既記載判定は大小文字無視（`renderer.cpp:3312-3315`）だが `loadArchive` のファイル open は INI 文字列をそのまま使うため、大小文字を区別する端末 FS では open に失敗する可能性がある。この挙動は未検証（現行 INI 実物が端末にどう置かれるか未確認）。

## 次

- #293 へ進んでよいか（Y ゲート判定）: **進んで可**。停止条件は非該当、SI BSA は現行コードの候補順（base 6 本の後、SI Meshes → SI Textures の順）に既に入り、ESM 相対パスは candidate[1] で SI に到達できる。override を扱う実装では、重複パス（`skeleton.nif` 等 146 キー）が sticky 回転で base/SI どちらからも返り得る点だけ留意する。
- 端末実機で SI BSA の実在と起動ログを確認するのは端末が空いた後（別工程）。

## 停止条件の該当

- 候補生成が動的で順序が読めない場合 → **非該当**。生成箇所は `app/src/main/cpp/engine/renderer.cpp:3263-3323`（固定配列 `kDlcArchives` ＋ INI/既定 `parseArchiveList`）、`app/src/main/cpp/assets/asset_manager.cpp:460-494`（プラグイン名一致による stable_partition、SI は非一致）、`rust/crates/assets-core/src/asset_path.rs:30-88`（拡張子別固定ルート順）で、すべて静的に順序が読める。
