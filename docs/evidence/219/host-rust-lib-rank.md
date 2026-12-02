# #219 Rust FFI ライブラリ探索の順位付け — 陰性対照 2 つと緑

対象: `tools/host_tests/run_host_tests.sh` の Rust FFI ライブラリ解決（`_expected_triple` / `rust_dir_rank`）。
実装は `e6817611`（別レーンの `set -e` 掃除）に取り込まれて master に入っている。ここは**検証の記録**。

## 欠陥（修正前）

`_cand_triples` は `$RUST_HOST_TRIPLE`（scoop rustc は `x86_64-pc-windows-msvc`）に
`x86_64-pc-windows-gnu` を足していたが、**triple ごとの候補 3 番目が `$RUST_DIR/target/release`** で、
msvc の段で MSVC 製 `.a`（既定の `target/release` に置かれる）を拾って `break` していた。
`have_rust_archives` は 3 ファイルの存在しか見ないため MSVC 側でも通る。

- 症状（2026-12-01 実測）: MinGW `ld` が
  `undefined reference to core::fmt::*` / `alloc::*` / `miniz_oxide` / `rustc_demangle` を出し
  `collect2.exe: error: ld returned 1 exit status`
- 回避策（当時）: `OBLIVION_RUST_HOST_TRIPLE=x86_64-pc-windows-gnu` を明示

## 修正

- 期待トリプルを **`${CXX:-g++} -dumpmachine`** から導出（`*-w64-mingw32` → `*-pc-windows-gnu`）
- 候補を 3 段に順位付け: **1 = 期待トリプル一致** / 2 = トリプル付きだが不一致 / 3 = `target/release`。
  最初にヒットした段で確定（`break 2`）。`find` フォールバックも同じ順位
- どの段も空なら、期待ディレクトリ名を明示して失敗する

## 陰性対照 1: MSVC 製が `target/release` にあっても gnu を選ぶ

条件: `rust/target/release` に MSVC 製 `lib*_ffi.a` 6 本を**残したまま**、`rust/target/gnu/x86_64-pc-windows-gnu/release` に
gnu 製 6 本を置く（2026-12-02 の実ツリー）。triple の上書きは**しない**。

- 出力（原文抜粋）:

```
Rust FFI lib dir: /c/Users/hiroki.kogarumai/Oblivion_Android/rust/target/gnu/x86_64-pc-windows-gnu/release
Compiling 135 TU(s) with -j11
Linking host tests
Total: 138 | Pass: 138 | Fail: 0
=== HOST RUNNER: ALL GREEN (0 suite(s) failed) ===
```

- 終了コード: `0`。MSVC 側 `.a` は 6 本残存を確認
- script の sha256: `BEFORE` = `AFTER` = `4091fb29b0c576f3b6c3e62efe3414a02acf990fe048625cb6b1438a2bbad486`（**有効な run**）

## 陰性対照 2: `target/release` にだけ置いてもリンクが通る（除外していない証明）

条件: MSVC 製 6 本を退避し、gnu 製 6 本を `rust/target/release` へ移す（gnu ディレクトリ側は空）。
`OBLIVION_RUST_SKIP_BUILD=1` で再ビルドを止める。

- 実行ログ（原文抜粋）:

```
PARKED_MSVC=libassets_ffi.a,libbsa_ffi.a,libdds_ffi.a,libesm_ffi.a,libnif_ffi.a,libplugin_ffi.a
MOVED_TO_TARGET_RELEASE=libassets_ffi.a,libbsa_ffi.a,libdds_ffi.a,libesm_ffi.a,libnif_ffi.a,libplugin_ffi.a
gnuRel still has .a: 0
N2_EXIT=0
RESTORED gnu=6 msvc=6
```

- 終了コード: `0`（段 3 の `target/release` が採用され、リンクと全 suite が通った）
- script の sha256: `BEFORE` = `AFTER` = `4091fb29…`（**有効な run**）
- 復元確認: gnu 6 本 / MSVC 6 本

## 限界

- ローカル Windows（Git Bash / MinGW g++ 16.2.0）の証拠。CI は ubuntu-latest で、期待トリプルは
  `x86_64-linux-gnu`（`g++ -dumpmachine`）→ 段 1/2 は空、段 3 の `target/release` が採用される想定
  （CI の緑は別途）
- `run_host_tests_msvc.ps1` は MSVC リンカなので `target\release`（MSVC）で正しく、この欠陥の対象外
- 計測は run の前後で script の sha256 を取る規約に従った（`docs/gotchas.md` §17）
