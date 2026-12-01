# #215 host テストランナーの並列コンパイル — 陰性対照 2 つと緑

対象: `tools/host_tests/run_host_tests.sh` の compile 並列ブロック（`#215:` コメント、388-446 行）。
実装そのものは既にツリーにある（RE のコミットに取り込まれた帰属混在）。ここは**検証の記録**。

## 環境

- ランナー: Git Bash（`C:\Program Files\Git\bin\bash.exe`）。WSL の `bash` は
  `build_host_rust.sh` が `WSL_DISTRO_NAME` を見て拒否する（`docs/gotchas.md` §6）。
- コンパイラ: MinGW g++ 16.2.0（`scoop/apps/mingw/16.2.0-rt_v14-rev1`）
- 実行コマンド（リポジトリ root、Git Bash）:

```bash
OBLIVION_RUST_HOST_TRIPLE=x86_64-pc-windows-gnu bash tools/host_tests/run_host_tests.sh
```

- `OBLIVION_RUST_HOST_TRIPLE` を明示している理由: 付けないと `#219`（Rust FFI 探索順の欠陥）で
  MSVC 製 `rust/target/release/*.a` を拾い、`undefined reference to core::fmt::*` でリンクに失敗する。
  この env はリンクする `.a` を選ぶだけで、並列コンパイルの検証には影響しない。

## 並列化の実体（run_host_tests.sh:388-446）

- `JOBS="${OBLIVION_HOST_JOBS:-}"`、未設定なら `nproc / 2`（このホストで 11）。
- `COMPILE_SH`（TU 1 本をコンパイルするスクリプト）を書き、`xargs -P "$JOBS" -n 2` で並列実行。
- 各 TU は自分の `.log` に書く（並列 stderr の混線回避）。
- `xargs` は子が失敗すると 123 を返し、`set -e` で停止。オブジェクトの無い TU のログだけを再掲。

## 陰性対照 1: 1 TU を壊すと全体が赤になる

`app/src/main/cpp/tests/input_router_tests.cpp` の末尾に `#error NEGATIVE_CONTROL_215_N1` を追加。

- 出力（原文抜粋）:

```
Compiling 135 TU(s) with -j11
error: compilation failed. Logs of TUs that produced no object:
--- /c/Users/hiroki.kogarumai/Oblivion_Android/artifacts/tmp/host_tests/obj/app_src_main_cpp_tests_input_router_tests.cpp.o.log
app/src/main/cpp/tests/input_router_tests.cpp:117:2: error: #error NEGATIVE_CONTROL_215_N1
  117 | #error NEGATIVE_CONTROL_215_N1
```

- 終了コード: `1`
- 見たこと: 壊した TU が名指しされ、そのログだけが再掲される。緑のビルドにならない。

## 陰性対照 2: テスト失敗でも全体が赤になる

`InputRouterTests::runAllTests()` の先頭に
`record("negative control #215 N2", false, "intentional failure for #215 negative control");` を追加。

- 出力（原文抜粋）:

```
Compiling 135 TU(s) with -j11
Linking host tests
[InputRouterTests] [FAIL] negative control #215 N2: intentional failure for #215 negative control
--- SUITE RESULT: InputRouterTests FAILED ---
=== HOST RUNNER: FAILED (1 suite(s) failed) ===
```

- 終了コード: `1`
- 見たこと: リンクは通り、テスト段で 1 suite だけ FAILED。他の suite は PASSED。集計が赤を返す。

## 緑

両方の注入を `git checkout` で戻した後の実行。

- 出力（原文抜粋）:

```
Compiling 135 TU(s) with -j11
Linking host tests
RaceSexPanel Test Results
Total: 138 | Pass: 138 | Fail: 0
=== HOST RUNNER: ALL GREEN (0 suite(s) failed) ===
```

- 終了コード: `0`
- `SUITE RESULT: ... PASSED` = 41、`... FAILED` = 0

## 限界

- ローカル Windows（Git Bash / MinGW）の証拠。CI の `Native C++ host tests` は ubuntu-latest で
  同じスクリプトを走らせる（並列度は `nproc` 依存）。
- 所要時間の短縮幅は測っていない（この ticket では測っていないものを「速くなった」と書かない）。
- `#219` の回避として env を 1 つ足している（付けない経路は壊れている）。
