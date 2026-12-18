id: v920
title: v920 — book 外バックログ（Lane M: #253 / #258）
claim: nif.xml の HavokMaterial は Unknown Int(uint, until="10.0.1.2") と、その後に続く Material（OblivionHavokMaterial は until="20.0.0.5" vercond="#BSVER# #LT# 16"、FO/SK は verco
status: confirmed
kind: 確定
targets: 0x0A020000, 0x14000005, 0x0A000200, 0x703, 0x0303000D, 0x04000002, 0x04020100, 0x0A00, 0x0A000100, 0x0A000102, 0x0A01, 0x0A010065
evidence: 確定(命令), 部分確定, 推測
created: 2026-12-15
split: none
claims:
  - {target: 0x0A00, status: hypothesis, text: "- 現行 walker は `block_body_prefix` で prefix を付ける版域を `0x0A00_0100..=0x0A01_006A`（`10.0.1.0`〜`10.1.0.106`）とし、`10.2.0.0` と `20.x` は prefix 0。`bhkTransformShape` の値リーダは prefix > 0 のとき material を 8 B、prefix 0 のとき 4 B スキップする（`rust/crates/nif-core/src/walk.rs:154-158`、`rust/crates/nif-core/src/block.rs:1289-1303`）。`[確定(命令)]`"}
  - {target: 0x14000004, status: hypothesis, text: "0x14000004    7282        20.0.0.4"}
  - {target: 0x0A020000, status: hypothesis, text: "0x0A020000     490        10.2.0.0"}
  - {target: 0x14000005, status: hypothesis, text: "0x14000005     100        20.0.0.5（base）"}
  - {target: 0x0A01006A, status: hypothesis, text: "0x0A01006A      82        10.1.0.106"}
  - {target: 0x0A000100, status: hypothesis, text: "0x0A000100      41        10.0.1.0"}
  - {target: 0x0A000102, status: hypothesis, text: "0x0A000102      23        10.0.1.2"}
  - {target: 0x0A010065, status: hypothesis, text: "0x0A010065       8        10.1.0.101"}
  - {target: 0x04000002, status: hypothesis, text: "0x04000002       4        4.0.0.2"}
  - {target: 0x04020100, status: hypothesis, text: "0x04020100       1        4.2.1.0"}
  - {target: 0x0303000D, status: hypothesis, text: "0x0303000D       1        3.3.0.13"}
  - {target: 0x67, status: hypothesis, text: "- SI `DLCShiveringIsles - Meshes.bsa` を Python で直接走査した結果：ヘッダ `BSA\\0` / version `0x67`（103）/ archiveFlags `0x703` / folders `138` / files `3017`、全 3017 エントリを解析できた。NIF 1438 件を zlib 展開しヘッダ版を読取ってエラー 0、全件 `0x14000005`（20.0.0.5）。非 NIF は `lod:921, kf:614, spt:26, egm:13, obj:3, tri:1, cmp:1`（合計 1579）。`[確定(命令)]`"}
  - {target: 0x0A020000, status: hypothesis, text: "- 3 本とも存在するが、実体の版は **10.0.2.0 ではなく 10.2.0.0**（ヘッダ文字列 `Gamebryo File Format, Version 10.2.0.0`、u32 `0x0A020000`）。`[確定(命令)]`"}
  - {target: 0x0A020000, status: hypothesis, text: "- `scripts/nif_coverage.py` の `block_types()` で 3 本とも版 `167903232`（`0x0A020000`）かつ `bhkTransformShape` を含むことを再確認（`arswingblade01`: `bhkBoxShape` + `bhkTransformShape` + `bhkSimpleShapePhantom` + `bhkSPCollisionObject`、`artraplongspikes01`: 同、`trigzone02`: `bhkBoxShape` + `bhkTransformShape` + `bhkSimpleShapePhantom` + `bhkSPCollisionObject`）。`[確定(命令)]`"}
  - {target: 0x0A020000, status: hypothesis, text: "- `docs/evidence/corpus_sweep/all.tsv` の該当 3 行も `version=0x0A020000` を示す（`:4406`, `:4495`, `:6156`）。`[確定(命令)]`"}
  - {target: 0x0A000200, status: hypothesis, text: "- `0x0A000200`（10.0.2.0）は base 8032 件・SI 1438 件のいずれの版集計にも存在しない（9470 件中 0）。`[確定(命令)]`"}
  - {target: 0xA020000, status: hypothesis, text: "- 元資料の誤記箇所: `tmp/re/w_havok_fixture_1070.md:30` は `0xA020000（10.0.2.0）`、`:103` は `10.0.2.0 の実検体: base に 3 本実在` と書くが、`0x0A020000` の正しい展開は `10.2.0.0`（ヘッダ文字列も `Version 10.2.0.0`）。`[確定(命令)]`"}
  - {target: 0x14000005, status: hypothesis, text: "- 計測器の陰性（M-1 SI 走査）: SI BSA の 3017 エントリ中 NIF 1438 件を全件 zlib 展開し、エラー 0・全件版取得（`0x14000005`）。非 NIF 1579 件を別集計して除外。`[確定(命令)]`（自作 Python 走査のコマンド出力）"}
  - {target: 0x0A020000, status: hypothesis, text: "- 版の取り違えの裏取り（M-2）: 3 本のヘッダ先頭文字列を直接読み、`Gamebryo File Format, Version 10.2.0.0` と `0x0A020000` を両方確認。`corpus_sweep/all.tsv` と `block_types()` の両計測で同版。`[確定(命令)]`"}
  - {target: 0x0A000200, status: hypothesis, text: "- canon の不在確認: base 8032 + SI 1438 の版カウンタに `0x0A000200` は 0 件。`[確定(命令)]`"}
  - {target: 0x67, status: hypothesis, text: "SI Meshes.bsa はヘッダ BSA\\0 / ver 0x67 / flags 0x703 / folders 138 / files 3017 を読み、"}
  - {target: 0x0A020000, status: hypothesis, text: "- #258 / #253 の canon 修正を人間裁定へ: `10.0.2.0` は `0x0A020000` の展開ミスで正しくは `10.2.0.0`。3 本は 10.2.0.0 の実検体（bhkTransformShape 含む）として扱い、`10.1.0.x` は全コーパス 9470 件で真に 0（bhkTransformShape 付きは 0）を確定する方向。修正対象: `docs/todo.md:101,109`、`docs/agent/longrun_state.md:257,263`、`rust/crates/nif-core/src/block.rs:1288`、`tmp/re/w_havok_fixture_1070.md:30,103`（本レーンは正典 read-only のため未編集）。"}
値表: claims.tsv#46933-46954, targets.tsv

# v920 — book 外バックログ（Lane M: #253 / #258）

計測日: 2026-12-15。Lane M（`app/` 編集なし・`renderer.cpp`/`ui_book_reader.cpp`/`text_renderer.*` 非接触・端末非使用・commit なし・正典 read-only）。出力は `tmp/re/v920_book_outer_backlog.md`。断りのないファイル読取・Python 実行は read-only、抽出物は `/tmp/opencode/` に置いていない（今回 BSA からファイル抽出はしていない。ディレクトリ読取とヘッダ走査のみ）。

## 質問

1. M-1 #253: 版ごとに `HavokMaterial` の値域（列挙値の範囲とバイト幅）が変わるかを既存の抽出物で確認する。
2. M-1 #253: SI BSA が読めるか、SI の NIF 版と `10.1.0.x` / `bhkTransformShape` の陰性を確認する。
3. M-2 #258: `arswingblade01` / `artraplongspikes01` / `trigzone02` の 3 fixture が実在するか確認する。
4. M-2 #258: `10.0.2.x` / `10.1.0.x` の canon 該当行を出す。

## 事実

### M-1: `HavokMaterial` の定義と版境界

- `nif.xml` の `HavokMaterial` は `Unknown Int(uint, until="10.0.1.2")` と、その後に続く `Material`（`OblivionHavokMaterial` は `until="20.0.0.5" vercond="#BSVER# #LT# 16"`、FO/SK は `vercond` が `(#VER# == 20.2.0.7)`）で構成される。したがって定義上のバイト幅は `10.0.1.0` / `10.0.1.2` が 8 B、`10.1.0.0` 以降が 4 B である（`/mnt/d/re/nifxml/nif.xml:2293-2299`）。`[確定(命令)]`
- 列挙値の範囲（`storage="uint"`）は次のとおり（`/mnt/d/re/nifxml/nif.xml` を Python で数値 option 集計）。`[確定(命令)]`

```text
enum                   行範囲    値数  最小  最大       連続か
OblivionHavokMaterial  408-442   32    0     31         True（0..31）
Fallout3HavokMaterial  444-574   128   0     127        True（0..127）
SkyrimHavokMaterial    576-655   77    0     4283869410 False（CRC32 系の飛び飛び値）
```

- Oblivion コーパスの NIF 版域（`10.0.1.0`〜`20.0.0.5`、BSVER 実測は最大 11）では、`Material` は常に `OblivionHavokMaterial`（`vercond="#BSVER# #LT# 16"` かつ `until="20.0.0.5"`）であり、**列挙値の値域は版で変わらず 0..31**。版で変わるのは定義上の**バイト幅**（`10.0.1.2` まで 8 B → `10.1.0.0` 以降 4 B）である。`[部分確定]`（nif.xml の行とコーパス版集計から。実データで読んだ material 値そのものの分布は後述の未確認）
- 現行 walker は `block_body_prefix` で prefix を付ける版域を `0x0A00_0100..=0x0A01_006A`（`10.0.1.0`〜`10.1.0.106`）とし、`10.2.0.0` と `20.x` は prefix 0。`bhkTransformShape` の値リーダは prefix > 0 のとき material を 8 B、prefix 0 のとき 4 B スキップする（`rust/crates/nif-core/src/walk.rs:154-158`、`rust/crates/nif-core/src/block.rs:1289-1303`）。`[確定(命令)]`
- 既存コーパスの版分布（`docs/evidence/corpus_sweep/all.tsv` の `version=` を集計）：`[確定(命令)]`

```text
version       ファイル数  備考
0x14000004    7282        20.0.0.4
0x0A020000     490        10.2.0.0
0x14000005     100        20.0.0.5（base）
0x0A01006A      82        10.1.0.106
0x0A000100      41        10.0.1.0
0x0A000102      23        10.0.1.2
0x0A010065       8        10.1.0.101
0x04000002       4        4.0.0.2
0x04020100       1        4.2.1.0
0x0303000D       1        3.3.0.13
計             8032
```

- SI `DLCShiveringIsles - Meshes.bsa` を Python で直接走査した結果：ヘッダ `BSA\0` / version `0x67`（103）/ archiveFlags `0x703` / folders `138` / files `3017`、全 3017 エントリを解析できた。NIF 1438 件を zlib 展開しヘッダ版を読取ってエラー 0、全件 `0x14000005`（20.0.0.5）。非 NIF は `lod:921, kf:614, spt:26, egm:13, obj:3, tri:1, cmp:1`（合計 1579）。`[確定(命令)]`
- `10.1.0.x` は base の 90 件（`10.1.0.101` 8 + `10.1.0.106` 82）、SI 0 件で、合計走査 8032 + 1438 = 9470 件。`10.1.0.x` には既存資料上 bhk ブロックが 0 件（`tmp/re/v771_bhk_table.md:305,313,351`、`tmp/re/w_havok_fixture_1070.md:67-73`）なので、`10.1.0.x` かつ `bhkTransformShape` は 0 件。`[確定(命令)]`
- `tmp/re/w_havok_fixture_1070.md:70-73` は SI 1438 件の `bhkTransformShape` を 0 / 1438、`bhkConvexTransformShape` を 8 件と記録している。`[部分確定]`（既存レーン W の記録。今回の再走査はヘッダ版のみ）
- `docs/RE_EXE_REPORT.md` に `HavokMaterial` / `bhkTransformShape` / `10.0.2.0` の記述は 0 件（`rg` 出力なし）。`[確定(命令)]`

### M-2: 3 fixture の実在と版

- 3 本とも存在するが、実体の版は **10.0.2.0 ではなく 10.2.0.0**（ヘッダ文字列 `Gamebryo File Format, Version 10.2.0.0`、u32 `0x0A020000`）。`[確定(命令)]`

```text
ファイル名            所在                                                       bytes   header version  sha256
arswingblade01.nif   tools/BSAFileExtractor/extracted/meshes/dungeons/ayleidruins/ 7602   10.2.0.0        b53ddcd3af8f5aece3b79176bf6afb5a7eb69d8d71bf0b6c8edd7988757ead07
                     interior/arswingblade01.nif
artraplongspikes01   tools/BSAFileExtractor/extracted/meshes/dungeons/ayleidruins/ 85414  10.2.0.0        04e0d0b2aa32fd2b48b1d83a9b385e0a6c3d9a1c785206692a7fcbc3ff460cea
                     interior/traps/artraplongspikes01.nif
trigzone02.nif       tools/BSAFileExtractor/extracted/meshes/dungeons/misc/triggers/ 2864   10.2.0.0        5b8fe5d761b8570fcb8b4750fc53ab46eca48b9f39b69ce88e392505e1606b82
                     trigzone02.nif
trigzone02.nif       docs/evidence/fixtures/nif/cover/dungeons/misc/triggers/      2864   10.2.0.0        5b8fe5d761b8570fcb8b4750fc53ab46eca48b9f39b69ce88e392505e1606b82
                     trigzone02.nif
```

- `docs/evidence/fixtures/nif/` にあるのは `trigzone02.nif` の 1 本のみ（`manifest.txt:45`、`git ls-files` で追跡確認）。`arswingblade01.nif` と `artraplongspikes01.nif` は `tools/BSAFileExtractor/extracted/` にのみ存在（`git ls-files` にヒットせず）。`docs/evidence/havok/` は現在のツリーに存在しない（`w_havok_fixture_1070.md` が配置したと記録した 3 本は現物不在）。`[確定(命令)]`
- `scripts/nif_coverage.py` の `block_types()` で 3 本とも版 `167903232`（`0x0A020000`）かつ `bhkTransformShape` を含むことを再確認（`arswingblade01`: `bhkBoxShape` + `bhkTransformShape` + `bhkSimpleShapePhantom` + `bhkSPCollisionObject`、`artraplongspikes01`: 同、`trigzone02`: `bhkBoxShape` + `bhkTransformShape` + `bhkSimpleShapePhantom` + `bhkSPCollisionObject`）。`[確定(命令)]`
- `docs/evidence/corpus_sweep/all.tsv` の該当 3 行も `version=0x0A020000` を示す（`:4406`, `:4495`, `:6156`）。`[確定(命令)]`
- `0x0A000200`（10.0.2.0）は base 8032 件・SI 1438 件のいずれの版集計にも存在しない（9470 件中 0）。`[確定(命令)]`

### canon 該当行（原文引用）

- `docs/todo.md:100-101`（#253 note）: `現在地: SI の 10.1.0.x は 0 件で決着、packed は 762 検体。残るのは 10.0.2.0 の 88B/4B 確定のみで、258 の裁定後に短く閉じる。優先を low に下げる。` `[確定(命令)]`（引用）
- `docs/todo.md:108-109`（#258）: `【RE/裁定】10.0.2.0 fixture の実在と 10.1.0.x=真に0 の canon 更新` / `裁定 (2026-12-11): longrun_state の『10.0.2.0 … fixture 0』を実測 3 本で上書き。 base に 10.0.2.0 の実検体 3 本が実在（arswingblade01 / artraplongspikes01 / trigzone02、bhkTransformShape 含む）。88B/4B はこれらで確定できる。 10.1.0.x は『全コーパスで真に 0』（SI 0 / base 90 中 bhkTransformShape 0）で canon 固定。 #236 の前提は 10.0.2.0 側（実検体 3 本）で進められる。検体は docs/evidence/ 系に置く。` `[確定(命令)]`（引用）
- `docs/agent/longrun_state.md:263`: `- **未確認**: 10.0.2.0 / 10.1.0.x の bhkTransformShape 実ファイル（fixture 0 本）＝合成テストのみ。Android 実機ビルドは未実施。` `[確定(命令)]`（引用）
- `docs/agent/longrun_state.md:257`: `body = 88B(prefix 族) / 84B(20.0.0.x)。` `[確定(命令)]`（引用。実際には `10.2.0.0` の `trigzone02` も prefix 0・material 4 B で 84 B 側に当たる）
- `rust/crates/nif-core/src/block.rs:1284-1288` コメント: `trigzone02 (10.0.2.0) and artrapspikepit01 (20.0.0.4) are 84.` `[確定(命令)]`（引用。`trigzone02` の実版は 10.2.0.0）
- 元資料の誤記箇所: `tmp/re/w_havok_fixture_1070.md:30` は `0xA020000（10.0.2.0）`、`:103` は `10.0.2.0 の実検体: base に 3 本実在` と書くが、`0x0A020000` の正しい展開は `10.2.0.0`（ヘッダ文字列も `Version 10.2.0.0`）。`[確定(命令)]`
- #258 の `10.1.0.x = 真に 0` の主張は本計測と整合する（base 90 件はあるが bhk 0、SI 0 件、全 9470 件で bhkTransformShape 付き 10.1.0.x は 0）。一方 `10.0.2.0` の 3 本実在という記述は取り違えで、実在するのは `10.2.0.0` の 3 本。`[部分確定]`

## 陰性対照

- 計測器の陽性（M-1 用）: 既存 `tmp/re/w_havok_fixture_1070.md:107` の `handscythe01.nif` で `block_types` が `bhkTransformShape=True` を返す。今回の `scripts/nif_coverage.py` 実行でも 3 fixture で `bhkTransformShape` を検出した（M-2 の「3 本に含む」は取りこぼしではない）。`[確定(命令)]`
- 計測器の陰性（M-1 SI 走査）: SI BSA の 3017 エントリ中 NIF 1438 件を全件 zlib 展開し、エラー 0・全件版取得（`0x14000005`）。非 NIF 1579 件を別集計して除外。`[確定(命令)]`（自作 Python 走査のコマンド出力）
- 版の取り違えの裏取り（M-2）: 3 本のヘッダ先頭文字列を直接読み、`Gamebryo File Format, Version 10.2.0.0` と `0x0A020000` を両方確認。`corpus_sweep/all.tsv` と `block_types()` の両計測で同版。`[確定(命令)]`
- canon の不在確認: base 8032 + SI 1438 の版カウンタに `0x0A000200` は 0 件。`[確定(命令)]`

## 停止条件判定

```text
M-1 停止条件「SI BSA が読めない場合」: 不発火。
  SI Meshes.bsa はヘッダ BSA\0 / ver 0x67 / flags 0x703 / folders 138 / files 3017 を読み、
  NIF 1438 件の展開ヘッダ走査が errs=0 で完了した。
  ただし既存 CLI tools/BSAFileExtractor の SI 取りこぼしバグ（#257、iter_files の sticky file_struct）は
  未修正（tsumugi #257 status=todo）であり、CLI 経由の抽出は現状失敗する。本報告は直接読取で回避した。

M-2 停止条件「fixture が見つからない場合」: 不発火。
  3 本とも実在（tools/BSAFileExtractor/extracted/ に 3 本、docs/evidence/fixtures/nif/ に trigzone02 の 1 本）。
  ただし 3 本の実版は 10.0.2.0 ではなく 10.2.0.0 であり、3 本中 2 本は docs/evidence/ 配下の fixture に未登録。
```

## 未確認

- `HavokMaterial` の実際の u32 値（あるいは 8 B 側の Unknown Int 値）の版別分布は未測定。既存 Rust リーダーは material を `skip(4/8)` するのみで値を保持せず（`block.rs:925,943,1021,1301-1302` 等）、既存ダンプにも material 値が無い。値域 0..31 は nif.xml 定義上の結論。`[推測]`（実値分布については未確認）
- `10.1.0.x` に bhk が実在しないため、walker の「prefix 族は 10.1.0.106 まで material 8 B」が実データで正しいかは合成テストのみ（`lib.rs:1982-2020`）。`[部分確定]`
- `docs/evidence/havok/` が不在のため、レーン W が記録した SI 検体 3 本の現物・sha256 を本ツリーからは再確認できない（`tmp/re/w_havok_fixture_1070.md` の記録のみ）。`[部分確定]`
- `10.0.2.0` が他ゲーム資産（非 Oblivion）に存在するかは未確認（今回の対象は base + SI の 9470 NIF のみ）。`[部分確定]`

## 次

- #258 / #253 の canon 修正を人間裁定へ: `10.0.2.0` は `0x0A020000` の展開ミスで正しくは `10.2.0.0`。3 本は 10.2.0.0 の実検体（bhkTransformShape 含む）として扱い、`10.1.0.x` は全コーパス 9470 件で真に 0（bhkTransformShape 付きは 0）を確定する方向。修正対象: `docs/todo.md:101,109`、`docs/agent/longrun_state.md:257,263`、`rust/crates/nif-core/src/block.rs:1288`、`tmp/re/w_havok_fixture_1070.md:30,103`（本レーンは正典 read-only のため未編集）。
- `10.2.0.0` の `trigzone02` は prefix 0・material 4 B・84 B の実検体（既存 fixture に登録済み）、`10.1.0.x` は合成のみ。`arswingblade01` / `artraplongspikes01` を docs/evidence/fixtures/nif に追加するかは、fixture 上限（10 MB 宣言）とバイナリ配置ルールの人間裁定待ち。
- #257 の BSAFileExtractor sticky file_struct 修正は別チケットのまま（本レーン非改変）。
