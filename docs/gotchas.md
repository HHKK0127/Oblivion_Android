# docs/gotchas.md — ドメイン知識（症状 / 原因 / 正しい手順 / 確認方法）

AGENTS.md の Learnings（振る舞い）とは別。ここは**ドメイン知識**を固定書式で置く。
**確認方法が書けない項目は載せない**（載せた時点で腐る）。

---

## 1. NIF ヘッダで `unknown_field` と BzString×3 を飛ばさない

- **症状**: NIF のヘッダからブロック型表を読むと `num_block_types` が巨大（例 11）になり、
  `sized string too long` で落ちる。生 NIF コーパスで「型が 0 件」になる。
- **原因**: `Gamebryo File Format` 20.0.0.x のヘッダは version の後に
  `endian(u8) → user_version(u32) → num_objects(u32) → unknown_field(u32) → creator/process/export の BzString×3`
  が続く。`unknown_field` と 3 文字列を飛ばさずに型数を読むと位置がずれる。
- **正しい手順**: `rust/crates/nif-core/src/header.rs::read_header` に一致させる
  （`unknown_field` を 1 つ読み、BzString を 3 つ読んでから型表へ）。
- **確認方法**: `python scripts/nif_coverage.py --corpus meshes_extracted` が
  `files: 8005 (0 unreadable)` を出す（1 件でも `unreadable` ならずれている）。

## 2. NIF の `num_block_types` は u16

- **症状**: 型数を u32 で読むと、`num_objects` の次の値（例 11 = user version の残り）を
  型数と誤認する。
- **原因**: NIF の `num_block_types` は **u16**（`header.rs:165` の `reader.u16()`）。
- **正しい手順**: u16 で読む。
- **確認方法**: `python scripts/nif_coverage.py --corpus meshes_extracted` の
  `corpus_types` が妥当な値（118〜119）になる。

## 3. `-lsynchronization` は `*windows-gnu` の case のみ

- **症状**: Linux CI のホストテストのリンクが `-lsynchronization` で失敗する
  （そのライブラリが無い）。
- **原因**: Rust std が **MinGW ホストでのみ** winsock/ntdll/userenv/synchronization を
  引き込む。Linux では不要。
- **正しい手順**: `tools/host_tests/run_host_tests.sh` の `EXTRA_LIBS` へ
  `*windows-gnu` の case の中だけで追加する。
- **確認方法**: Windows(Git Bash/MinGW) 側で `-lsynchronization` を外すとリンクが
  308 undefined に戻る（＝Windows では必須）。Linux では外しても緑のまま
  （＝Linux では不要）。「Linux で緑」だけでは `*windows-gnu` 限定の証拠にならない。

## 4. 共有 `target/` に proc-macro の MSVC `.dll` を混ぜない

- **症状**: GNU ツールチェーンでコンパイルすると
  `error[E0786]: found invalid metadata files for crate thiserror_impl`（
  MSVC 製の proc-macro `.dll` を読む）。
- **原因**: 共有 `target/` に別ツールチェーンの proc-macro 成果物が混在。
  `--target` を付けても proc-macro は `target/<CARGO_TARGET_DIR>/release` 側に出るため、
  同じ dir を共有すると再発する。
- **正しい手順**: `scripts/build_host_rust.sh` で `CARGO_TARGET_DIR=target/gnu` に分離し、
  GNU の実体（`rustup which rustc/cargo --toolchain <gnu>`）を `RUSTC` に固定する。
- **確認方法**: `OBLIVION_RUST_FORCE_REBUILD=1 bash scripts/build_host_rust.sh` が exit 0 で
  `target/gnu/x86_64-pc-windows-gnu/release/lib*_ffi.a` を 6 本出す。

## 5. `nif_header_info.block_type_count` は型名テーブル長（`num_objects` ではない）

- **症状**: C++ shim の `NIFParser::getHeader().blockTypeNames` が実体より多く、後ろに空文字が
  並ぶ（例: 実 8 型のファイルで 15 件、`bt[8..14]=` が空）。オラクルで `dump_rust` が
  `blockTypes=15`、`dump_orig` が `blockTypes=8` と食い違う。
- **原因**: `nif-ffi/src/lib.rs` の `nif_get_header_info` が `block_type_count` に
  `header.block_type_indices.len()`（＝ブロック数＝`num_objects`）を入れていた。C++ shim はこの
  値を**型名テーブルのループ回数**に使うため、`num_objects != 型数` のファイルで後ろを読み過ぎる。
  Oblivion の実メッシュは 8032 中 6896 本（86%）で両者が異なる。
- **正しい手順**: `block_type_count` は `header.block_type_names.len()`（型名テーブル長）にする。
  ブロック数が要る箇所は `num_objects` を使う。`nif_ffi.h` のフィールドにもその旨を書く。
- **確認方法**: C ABI の `nobj != ntyp` ケース（3 blocks / 2 types で `num_objects==3` かつ
  `block_type_count==2`）と、marker 27 本のオラクル `27/27`。lodnif 100 本は `nobj==ntyp` なので
  このバグを見抜けない（100/100 のまま）。

## 6. `scripts/build_host_rust.sh` を WSL の bash で走らせない

- **症状**: `rust/target/` が丸ごと消える（`gnu/` と `cmake/` の `lib*_ffi.a` が消え、次回の
  install が古い/空の `.a` でリンクする）。
- **原因**: WSL の `bash`（`C:\WINDOWS\system32\bash.exe`）は `uname -s` が `Linux` を返すため、
  スクリプトが Linux 分岐に入り `cargo clean --target-dir target` を実行する。Windows 用の `.a` は
  作らないまま `target/` を消す。
- **正しい手順**: Git Bash（`C:\Program Files\Git\bin\bash.exe`）で実行する。スクリプトは
  `WSL_DISTRO_NAME` を見て WSL を拒否する（`OBLIVION_ALLOW_WSL=1` で上書き可）。`cargo clean` は
  `--clean`（または `OBLIVION_RUST_CLEAN=1`）のときだけ走る。CI は `run_host_tests.sh` が
  `CI=true` を見て `--clean` を付ける。
- **確認方法**: `bash --version` に `system32\bash.exe`、`uname -r` に `microsoft` が出れば WSL。
  Git Bash なら `uname -s` が `MINGW64_NT-...`。

## 7. Rust の `.a` を消しても Gradle の native タスクは UP-TO-DATE

- **症状**: `rust/target/cmake/**/lib*_ffi.a` を消して `./gradlew assembleDebug` しても、
  古い `libnative-lib.so`（前回ビルドの mtime）が APK に積まれる。実機検証が修正前のコードで
  空振りする。
- **原因**: Rust の `.a` は Gradle の追跡入力ではない。CMake のスタンプが UP-TO-DATE のままだと
  native タスクが再実行されず、`app/build/intermediates/{cmake,cxx}` の古い `.so` を拾い直す。
- **正しい手順**: `scripts/build_apk.sh` を使う（`app/.cxx` と
  `app/build/intermediates/{cmake,cxx}` を消してから `assembleDebug`）。
- **確認方法**: ビルド開始時刻より新しい `libnative-lib.so` が 3 本（ABI 数）以上あること。
  `scripts/build_apk.sh` がこれを検査し、3 未満なら exit 1。

## 8. ダンプの float は `%a` でなく生ビットで出す

- **症状**: legacy NetImmerse の空ジオメトリ（例 `marker_divine` / `marker_temple` /
  `marker_travel`）で、ダンプの float が Linux と Windows で食い違う（`-0x1.f8p-144` /
  `scale=nan`）。CI の `nif-oracle` が 27 中 3 本だけ赤になる。
- **原因**: `%a` の非正規化・NaN の表記が CRT 依存（glibc と MSVC ランタイム）。値は同一で、
  テキストだけ違う。
- **正しい手順**: float は IEEE-754 の生ビット（`%08x`）で出す（`tools/nif_oracle/dump.cpp`
  の `f32()`）。
- **確認方法**: Linux CI（`nif-oracle` ジョブ）で 27/27。

## 9. PowerShell の `Select-Object -First` は `$LASTEXITCODE` を壊す

- **症状**: `python script.py 2>&1 | Select-Object -First 3` の後で `$LASTEXITCODE` を
  見ると 0 になる。スクリプトが赤（exit 2）を出していても緑と誤読する。
- **原因**: `-First N` は N 個読んだ時点で上流パイプラインを早期終了させる。native プロセス
  が終了前に切られるため、`$LASTEXITCODE` が正しく設定されない（`-Last N` は最後まで
  読むので壊れない）。
- **正しい手順**: 終了コードを見るときは切り捨てない。`python script.py > out.txt 2>&1;
  $LASTEXITCODE` として出力はファイルから読む。どうしても切りたいなら `-Last N` を使う。
- **確認方法**: わざと落ちる入力（期待値ダンプを 1 バイト壊す）で `$LASTEXITCODE` が 2 に
  なること。0 なら計測器を疑う。

## 10. `git add` に存在しない pathspec を渡すと一部だけ staged される

- **症状**: `git add A B C` で C が存在しない（削除済み等）と、**A・B も登録されない**。
  前段の `git rm` で staged 済みの削除だけが残り、それを commit すると「データを消したのに
  代替が無い」壊れた commit ができる。2026-11-26 の `cefb7c52` がこれ（削除 2 ファイルのみ）。
- **原因**: `git add` は 1 つでも pathspec が一致しないと全体を中断する。`git rm` 済みのパスを
  もう一度 `git add` に渡すと、index から消えているので一致しない。
- **正しい手順**: `git add` の直後に **`git diff --cached --name-only` の件数を数え**、期待値と
  合わなければ commit しない。削除は `git add -A <path>` か、既に staged なら渡さない。
- **確認方法**: staged 件数が期待どおり。`git show --stat HEAD` に削除と追加が**両方**あること。
- **CI は緑だったから大丈夫、が通じない**: CI は fixture を再生成しないので、壊れた中間状態
  （削除のみ・追加なし）でも旧ゲート×旧 fixture で緑になる。緑は「ツリーが正しい」証拠ではない。

## 11. 連続 screencap は「たいてい同一・ときどき数百画素動く」（安定待ちをバイト一致で組むと flake になる）

- **症状**: `docs/smoke-tests/newgame.sh` の画面の安定待ちを「PNG のバイト一致（`cmp -s`）」で
  組むと、**収束する run と 20s 上限に張り付く run が混ざる**（＝ flake）。「たまに落ちる」
  ゲートになり、原因が見えにくい。
- **原因**: 静止して見える画面でも、連続する `screencap` が**ときどき**数百画素だけ変わる
  （ステータスバーの時計の刻み・アニメーションの端）。実測:
  - 同一画面の連続 4 枚（ランチャー）: **0 / 2304000（完全一致、PNG もバイト同一）**
  - 時計が刻んだ瞬間の 1 組: **333 / 2304000 = 0.0145%**（`|Δ|>8` で数えた変化画素）
  - つまり**毎回ではない**。だからバイト一致は「ほとんど通る」ので、失敗が再現しにくい。
- **正しい手順**: 同一判定は**画素差の割合**で行い、閾値は観測した最悪値の約 7 倍の
  **0.1%（`SMOKE_SETTLE_DIFF_MAX=0.001`）**。一過性フレーム（タイトル分岐
  `renderer.cpp:5151` が message box を chargen より先に描く 1 フレーム）は **70% 級**に
  動くので、0.1% で明確に分かれる（ノイズ床の約 700 倍下）。**収束しなかったら `exit 2`**
  （撮って進めると、収束しなかった run が緑になり flake が戻る）。
- **#194 で settle が不要になるわけではない**: #194（タイトル分岐の描画順）が消すのは
  **70% 級の一過性**だけで、**ステータスバーの時計は動き続ける**ので安定待ちは残る。
  狙いは「settle の廃止」ではなく「0.1% 閾値の余裕を 7 倍から数百倍に広げる」こと。
- **確認方法**: 実測 2026-11-27 —
  - 正常: `SMOKE_SETTLE_DIFF_MAX=0.001` で `settled: 3 連続同一（elapsed=2.10s）`、
    golden `mean=0.02 / changed=0/576` で一致。
  - 閾値の位置: `0.0001`（0.01%）でも chargen 画面では収束した（＝ 0.1% は縁ではない。
    chargen 画面のノイズは 0 のこともある）。
  - バイト一致（`cmp`）では収束せず 20s 上限に張り付いた（実測）。
  - 上限の陰性対照: `SMOKE_SETTLE_MAX=1` にすると収束前に **exit 2** で止まる。

## 12. 手元 Windows の host テストは `OBLIVION_RUST_HOST_TRIPLE` を付けないと Linux 書庫を掴む

- **症状**: `tools/host_tests/run_host_tests.sh` がリンクで落ちる。
  `relocation truncated to fit: R_X86_64_DTPOFF32`、
  `undefined reference to core::slice::index::slice_fail`、
  `std::sys::io::error::unix::errno` などが出る。リポジトリの記録も
  「手元 Windows では host 書庫が MSVC 成果物になり手元実行は不可」としている。
- **原因**: `_cand_triples=("$RUST_HOST_TRIPLE")` の先頭が空だと、探索が
  `target/gnu//release` → `target//release` の順に落ち、**Linux 産の ELF 書庫
  `rust/target/release/`** を先に掴む（MINGW 分岐で gnu triple が足されるのは
  その後）。`target/release/` は Linux 産（`std::sys::…::unix` を含む）なので
  MinGW ではリンクできない。**MSVC の問題ではなく、Linux 書庫を掴んでいた**。
- **正しい手順**: `OBLIVION_RUST_HOST_TRIPLE=x86_64-pc-windows-gnu` を付けて実行する。
  これで `rust/target/gnu/x86_64-pc-windows-gnu/release/` が選ばれる。環境変数名は
  `RUST_HOST_TRIPLE` ではなく **`OBLIVION_RUST_HOST_TRIPLE`**（`run_host_tests.sh:28`）。
- **確認方法**: `OBLIVION_RUST_HOST_TRIPLE=x86_64-pc-windows-gnu bash
  tools/host_tests/run_host_tests.sh` → `HOST RUNNER: ALL GREEN (0 suite(s) failed)`
  （2026-11-27 実測。`rust/target/gnu/x86_64-pc-windows-gnu/release/lib*_ffi.a` は
  6 本そろっている）。C++ のホストテストは手元で回せる。

## 13. host テストの `OBLIVION_RUST_DIR` 既定は古い兄弟チェックアウトを指す

- **症状**: host ビルドが
  `app/src/main/cpp/assets/esm_reader.cpp(233): error C3861: 'esm_plugin_unindexed_tail'
  識別子が見つかりませんでした`（同 2876 行も）で落ちる（2026-11-28 実測、MSVC ランナー）。
- **原因**: `tools/host_tests/run_host_tests_msvc.ps1:127`（および `run_host_tests.sh`
  の `RUST_DIR` ブロック）の既定が `Join-Path (Split-Path $repoRoot -Parent)
  'oblivion-re-tools'` ＝ **兄弟チェックアウト**。Rust は 2026-11-09 に repo 内
  `rust/` へ vendored され、兄弟側は更新が止まっている。`esm_plugin_unindexed_tail`
  は vendored の `rust/crates/esm-ffi` にしか無い。**Android ビルド（CMakeLists）は
  既に `${CMAKE_CURRENT_SOURCE_DIR}/../../../../rust` を既定にしているので、罠は
  host テストランナーだけ**（`run_host_tests.sh` / `run_host_tests_msvc.ps1`）。
- **正しい手順**: `OBLIVION_RUST_DIR=<repo>/rust` を付けて実行する
  （`$env:OBLIVION_RUST_DIR = (Join-Path (Get-Location) 'rust')`）。
- **確認方法**: `OBLIVION_RUST_DIR=<repo>/rust` で
  `run_host_tests_msvc.ps1 -NoAsan` → `HOST RUNNER: ALL GREEN (0 suite(s) failed)`
  （2026-11-28 実測）。恒久対応は ai-todo #208（既定を repo 相対 `rust/` にし、
  解決後に必須シンボルの存在を検証して落とす）。

## 14. `run_msvc_tests.cmd` のロックで exit 1 → ビルドは成功している（誤検知の罠）

- **症状**: `run_host_tests_msvc.ps1` が run 手順で
  `Set-Content ... run_msvc_tests.cmd ... being used by another process` と出て exit 1
  （2026-11-29 実測、サーバ再起動で前回 run が残った直後）。
- **原因**: 前回の中断が残した run 用 cmd のロック。**ビルドは成功している**（直前に
  `Build OK: ...\tmp\host_tests\host_tests_msvc.exe` を出している）ので、この exit 1 は
  テスト失敗の証拠にならない → **誤検知を生む罠**。落ちた原因をコードに求めない。
- **正しい手順**: 再ビルドせず、ビルド済み `tmp/host_tests/host_tests_msvc.exe` を直接
  実行して判定する（`Start-Process -RedirectStandardOutput tmp/host_tests/msvc_run.log`）。
- **確認方法**: 直接実行の出力が `=== HOST RUNNER: ALL GREEN (0 suite(s) failed) ===`
  で `exit=0`（2026-11-29 実測、`RaceSexPanelTests Total: 133 | Pass: 133 | Fail: 0`）。

## 15. `pkill -f run_host_tests` は自分自身のコマンドラインにマッチして自滅する

- **症状**: WSL で host テストを打ち切ろうと
  `wsl bash -lc "pkill -9 -f run_host_tests; ... bash tools/host_tests/run_host_tests.sh ..."`
  を実行すると、**何も出力せず exit 1**。直後の run が起動しない（2026-11-30 実測）。
- **原因**: `pkill -f <pattern>` は**自分自身のコマンドライン**にもマッチする。この
  コマンドラインは `bash tools/host_tests/run_host_tests.sh` を含むため、パターンを
  `run_host_tests` にしても `bash tools/host_tests/run_host_tests.sh` にしても
  自分を SIGKILL してしまう。
- **正しい手順**: 同一コマンド内で `pkill` を使わない。使うなら `[r]un_host_tests` の
  ように 1 文字をクラス化して自分にマッチさせない。テストを打ち切るだけなら pkill を
  外す（前回 run は既に死んでいることが多い）。
- **確認方法**: pkill を外した
  `wsl bash -lc "... bash tools/host_tests/run_host_tests.sh > /tmp/host_XXX.log 2>&1"`
  がログを出して完走する（2026-11-30 実測）。

## 16. `.github/workflows` を含むコミットは https の OAuth トークンで push できない（workflow スコープ不足）

- **症状**: `git push origin master` が
  `! [remote rejected] master -> master (refusing to allow an OAuth App to create or update workflow `.github/workflows/android.yml` without `workflow` scope)`
  で失敗し、`git rev-parse origin/master` が動かない（2026-12-01 実測、`570da39d` が
  `.github/workflows/android.yml` を触っていた）。
- **原因**: GitHub は OAuth App のトークンで workflow ファイルを更新する場合に `workflow`
  スコープを要求する。`gh auth status` の表示は
  `Token scopes: 'admin:public_key', 'delete_repo', 'gist', 'read:org', 'repo'` で
  `workflow` が無い。**コミットの内容ではなくトークンのスコープ**が原因なので、
  差分を見直しても解決しない。
- **正しい手順**: ローカルの SSH 鍵は通常この制限を受けない。`ssh -T git@github.com` が
  `Hi <user>! You've successfully authenticated` を返すなら
  `git push git@github.com:<owner>/<repo>.git master:master` で push できる。
  恒久対応は `gh auth refresh -s workflow`（対話が必要）か、remote を SSH に切り替える。
- **確認方法**: `git fetch origin` 後に `git rev-parse --short HEAD` と
  `--short origin/master` が一致し、`git rev-list --count origin/master..HEAD` が 0。
  2026-12-01 実測 `890825fc..96f63b4e`。

## 17. 実行中のスクリプトを編集すると、bash は途中から別内容を実行する

- **症状**: `tools/host_tests/run_host_tests.sh` の実行中に同ファイルが別プロセスに書き換えられ、
  `tools/host_tests/run_host_tests.sh: line 492: tions: command not found` で exit 127
  （2026-12-02 実測。`-Wl,--gc-sections` の断片を読んだ）。`bash -n` は 0 で構文は正常。
- **原因**: bash はスクリプトを**逐次読みしながら実行**する。実行中に書き換わると、後半は
  **新しい内容**（または書き込み途中の断片）を実行する。よって「赤かった」も「緑だった」も、
  どの版を走らせたのか分からない。
- **正しい手順**: run の前後で `sha256` を取り、**一致した run だけを有効**とする。不一致の run は
  結果を捨てる（赤も緑も）。
- **確認方法**: run の直前と直後に
  `(Get-FileHash tools/host_tests/run_host_tests.sh -Algorithm SHA256).Hash` を取り、一致を確認する。
  2026-12-02 の事故では mtime が run 中に動いた（08:47:04 / 08:48:08 / 08:58:06）。
- **背景（同型の事故）**: 同じツリーで 2 レーンが同じファイルを触ると、片方の `git add -A` が
  他方の未コミット差分を飲み込む。2026-12-02 に `e6817611 fix(host): [ ] && cmd を if 形へ` が
  #219 の実装（`rust_dir_rank` / `_expected_triple`）を巻き込んでコミット・push した。

## 18. `bash scripts/*.sh` は WSL に解決される（Gradle 起動スクリプトは SDK を見失う）

- **症状**: `bash scripts/build_apk.sh` が
  `SDK location not found. Define a valid SDK location with an ANDROID_HOME environment variable or
  by setting the sdk.dir path ... at '/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/local.properties'`
  で `BUILD FAILED`（2026-12-02 実測、約 1 分で失敗）。
- **原因**: このシェルでは `bash` が `C:\WINDOWS\system32\bash.exe`（**WSL**）に解決される。
  WSL から見た `local.properties` の `sdk.dir=C:\\Users\\hiroki.kogarumai\\AppData\\Local\\Android\\Sdk`
  は解決できず、`ANDROID_HOME` も未設定（空）。§6 は `build_host_rust.sh` だけを名指ししていたが、
  **Gradle を起動するスクリプト全般**（`build_apk.sh` など）が同じ罠を踏む。
- **正しい手順**: Git Bash を明示して走らせる。
  `& "C:\Program Files\Git\bin\bash.exe" -c "cd /c/Users/hiroki.kogarumai/Oblivion_Android && bash scripts/build_apk.sh"`
- **確認方法**: 失敗ログのパスが `/mnt/c/...` なら WSL で走っている（Git Bash なら `/c/...`）。
  `(Get-Command bash).Source` が `system32\bash.exe` なら WSL。`gradlew -q :app:help` が exit 0 なら
  SDK は解決できている。

## 19. WSL の git は `/mnt/c` 上の CRLF 作業ツリーと LF の index を「全ファイル差分」と見る

- **症状**: WSL に移行した直後、`git diff --numstat | wc -l` が **855**（1484726 insertions /
  1484657 deletions）。差分は全行が `-#pragma once` → `+#pragma once` の形で、実体が無い。
- **原因**: Windows 側の作業ツリーは **CRLF**、index の blob は **LF**。Windows の git は
  `core.autocrlf=true` で正規化するため差分が出ないが、**WSL 側は `core.autocrlf` 未設定**
  （`core.filemode=false` のみ）なので CRLF をそのまま差分と見る。
- **実測（2026-12-03）**: `file app/src/main/cpp/ui/ui_component.h` → `with CRLF line terminators`、
  `git show :app/src/main/cpp/ui/ui_component.h | file -` → `ASCII text`（LF）。
  `git diff --numstat --ignore-cr-at-eol | wc -l` = **12**、`git diff --numstat | wc -l` = 855。
- **対処**: WSL 側に `git config core.autocrlf true`（可逆なローカル設定）。設定後は
  `git diff --numstat | wc -l` が **12** に戻ることを確認する。**`git add -A` は使わない**
  （Windows でも同じだが、WSL では 1 回で 148 万行を巻き込む）。恒久策は `.gitattributes` の
  `* text=auto` だが全員の挙動が変わるので、必要になった時点で相談する。
- **関連**: ビルドは WSL に移さない。`ANDROID_HOME` / `JAVA_HOME` を `/mnt/c` で指しても
  Gradle は Linux と判定して `aapt2`（拡張子なし）を探し、実体が `aapt2.exe` なので詰まる。
  **ビルドは Git Bash、WSL は git・ホストテスト・adb（Windows 版 `adb.exe` を `/mnt/c` 経由）**。

## 20. XML の font 番号と `TextRenderer::FontType` の enum 値はずれる

- **症状**: メニュー XML の `<font> 3 </font>` をそのまま `FontType::KingthingsShadowed`（enum 値 3）に
  対応させると**別フォントになる**。`#217 A` でラベルが KingthingsShadowed で描かれた（2026-12-03 実測）。
- **原因**: XML の `<font>` は `Oblivion_default.ini [Fonts]` の **1-based 番号**
  （1 Kingthings_Regular / 2 Kingthings_Shadowed / 3 Tahoma_Bold_Small / 4 Daedric / 5 Handwritten）。
  `FontType` は順序も基点も違い（`Roboto=0, Daedric=1, KingthingsRegular=2,
  KingthingsShadowed=3, Handwritten=4, TahomaBoldSmall=5`）。**enum の数値を XML の番号と読み違える**と
  off-by-one/並び違いになる。
- **正しい変換**: `menu_ui_builder.cpp:53-62 xmlFontToFontType` を通す。**XML 3 → `FontType::TahomaBoldSmall`(5)**、
  XML 2 → `KingthingsShadowed`(3)。裏取りは `system/oblivion_ini_defaults.cpp`（sFontFile_3 =
  `Tahoma_Bold_Small.fnt`）と `tmp/re/v662_toggle_slider_label_rect.md` 追補（font index = font 値 − 1）。
- **手書き UI の注意**: `race_sex_panel_*` のような C++ 直書きパネルは XML パーサを通らないので、
  `setFont` に渡す enum を**自分で変換する**。必ず上表で対応を確認する。

## 21. Supermemory への書き込みは Code Mode のツールから呼べない（HTTP 直叩き）

- **症状**: `execute`（Code Mode）で `tools.supermemory(...)` を呼ぶと `Error: Unknown tool 'supermemory'`。
  `search` のカタログにも出ない。CLI（`node <plugin>/dist/cli.js`）は `install` / `login` / `logout` /
  `status` のみで `add` は無い。
- **原因**: プラグイン `opencode-supermemory` のツールは Code Mode のカタログに露出しない
  （2026-12-03 復帰確認。`supermemory status` は `Connected: yes`）。
- **正しい手順（2026-12-07 以降）**: ヘルパー `sm`（`~/.local/bin/sm`）を使う。旧 `/v3/documents`・
  `/v4/search` は非推奨（OAuth トークンでは 401）なので、`/ns/{namespace}/...` に移行済み。
  ```bash
  sm search "query" -l 5            # POST /ns/{ns}/search
  sm list --type documents          # POST /ns/{ns}/list/documents
  sm add --file note.md --type decision --project Oblivion_Android
  sm get <document-id>
  sm doctor                         # 認証と namespace の疎通確認
  ```
  namespace は git remote から自動導出（`repo_{lower(dirname)}__{sha256(lower(host/owner/repo))[:16]}`）。
  本リポジトリは `repo_oblivion_android__4f57c0aee90cfcf6`。
- **認証**: 2026-12-07 に OAuth へ移行。資格情報は `~/.supermemory-opencode/credentials.json`（0600、60分+refresh）。
  `sm` 用の恒久キーは `~/.config/opencode/secrets/supermemory.env`（0600）に退避し、config には書かない。
  `opencode.jsonc` の `env` はプラグインの `process.env` に渡らない（実測）ので、キーを置いても認証されない
  （`~/.opencode-supermemory.log` に `not authenticated yet` が並ぶ）。
- **例外（台帳の逐語同期）**: `tools/sync_memory_to_supermemory.py` は LLM 抽出で否定条件が落ちるのを避けるため、
  legacy `POST /v4/memories` を意図的に使い続ける（新 API に逐語書き込みの代替が無い）。検索・一覧・通常の裁定書き込みは
  `sm`／新 API を使う。
- **正典との関係**: 正典は `<project>/.github/memory/session-memory.json`。Supermemory へは裁定と罠のみ。
  **食い違ったらレジャーが勝つ**。

## 22. `ai-todo resolve_conflicts` は「検出」ではなく実際に採番を変える

- **症状**: `resolve_conflicts` を呼ぶと重複 ID を検出し、**グローバルに改名する**（本文の参照込み）。
  2026-12-03 実例: アクティブ `#156→#233` / `#137→#234` / `#123→#232`、
  アーカイブ `#151→#235` / `#134→#236` / `#129→#237`。
- **原因**: ツール名は detect だが実体は resolve。`lint` が「重複ヘッダ無し」と言っても発火する
  （ヘッダ＋本文参照のペアを重複と誤認する）。
- **正しい手順**: 呼ばない。重複が気になるときは手で確認する。**解決してしまったら必ず `TODO.md` の
  番号を読み直す**（他チケットの参照が旧 ID のまま残る）。復元は逆改名（`#23x`→元 ID）。
  backup は `.ai-todo/backups/todo.ai.<timestamp>`。

## 23. Android 実機 / WSL 検証の罠（adb.exe・emulator 再起動・pm clear・python3）

- **`adb.exe` は WSL パスを解決できない**: `/tmp/...` の APK を渡すと install が失敗する →
  Windows 側へコピーして `C:\...` パスで `install` する。
- **エミュレータ再起動は PowerShell で**: WSL の `nohup emulator.exe &` はプロセスグループごと死ぬ →
  `powershell.exe -Command "Start-Process -FilePath '...emulator.exe' -ArgumentList '-avd','Pixel_API34' -WindowStyle Minimized"`
  で独立起動。
- **`pm clear` を使わない**: `files/data` が消えて ESM/BSA が失われる。ESM を一時的に隠すときは
  `run-as <pkg> sh -c 'cd files/data && mv Oblivion.esm Oblivion.esm.hidden'`、テスト後に必ず戻す。
- **`python` コマンドが無い**: `python3` を使う（`python3 scripts/precheck.py`）。
- **logcat は全バッファ**: `logcat -d -v time` をファイルへ落として grep する（`-t N` は取りこぼす）。

## 24. `.gitignore` が `*.log` を除外する（証拠ログは `.txt` で保存）

- **症状**: `docs/evidence/<ticket>/*.log` を置いても git が追跡しない。
- **原因**: `.gitignore:161` の `*.log`。
- **正しい手順**: 証拠ログは `.txt` で保存する（既存慣例 `docs/evidence/210/logcat-210.txt`）。
  恒久策は `.gitignore` に `!docs/evidence/**/*.log` の否定を足すことだが、既存 `.txt` はそのままでよい。

## 25. `copilot-instructions.md` は台帳を「CRLF」と書くが、実データは LF

- **症状**: `.github/copilot-instructions.md` の台帳書式は「2 スペースインデント・**CRLF**・末尾改行なし」だが、
  `.github/memory/session-memory.json` の実データは **LF**（`CRLF` = 0、`LF` = 16000 超。2026-12-03 実測）。
- **原因**: 記述が実データに追随していない。
- **正しい手順**: **実データ（LF）に従う**。台帳を書き換えるときは既存の行末に合わせる（CRLF で書くと全行差分になる）。
  判定は `python3 -c "d=open(p,'rb').read(); print(d.count(b'\r\n'), d.count(b'\n'))"`。

## 26. `OBLIVION_RUST_SKIP_BUILD=1` は `rust/target/release` の stale を見逃す（新 FFI シンボルでリンク失敗）

- **症状**: host テストのリンクで `undefined reference to nif_sample_bspline_comp_transform_keys` など、`rust/crates/*-ffi` に新しく足したシンボルが見つからない。
- **原因**: `OBLIVION_RUST_SKIP_BUILD=1` はホスト Rust アーカイブの再ビルドを飛ばす。`rust/` のソースが他セッションの commit で進んでも `rust/target/release` は古いままで、そのアーカイブをリンクする。
- **正しい手順**: 先に `OBLIVION_ALLOW_WSL=1 bash scripts/build_host_rust.sh` を実行してから host テストを回す（`OBLIVION_RUST_SKIP_BUILD=1` はそのまま使える）。または `OBLIVION_RUST_DIR` を作業 worktree 内の `rust/` に向けてそこで一度ビルドする。
- **見分け方**: `HOST_RC=1` かつ suite 出力が 1 行も出ず、`Compiling ... / Linking host tests` の直後で `collect2: error: ld returned 1 exit status`。データ TSV ゲートは PASS している。


## 27. `edit` ツールが CRLF を書き込むことがある（書き換えで全行差分）

- **症状**: `edit` ツールで 1 箇所直しただけなのに `git diff` が全行差分（`+N/-N` が同数）になる。
- **原因**: 作業ツリーのファイルが LF でも、`edit` が CRLF で書き戻すことがある（2026-12-23 実測: `docs/gotchas.md` が 0→382 CRLF）。
- **正しい手順**: `python3 -c "p='docs/gotchas.md'; d=open(p,'rb').read().replace(b'\r\n',b'\n'); open(p,'wb').write(d)"` で LF に戻してから `git diff --stat` を確認する。全行差分なら CRLF 化を疑う。
- **確認方法**: `python3 -c "d=open('docs/gotchas.md','rb').read(); print(d.count(b'\r\n'))"` が 0。

## 28. tsumugi `complete_task` の plan_token は引数込みでハッシュされる

- **症状**: `complete_task <id> --expected-version <v> --dry-run` で得た `plan_token` を、`--reason` 付きの apply に渡すと `PLAN_TOKEN_MISMATCH`（0.2.14 は「state changed since the dry run」、0.3.0 は「state or arguments changed since the dry-run」）。
- **原因**: `plan_token` は state だけでなく引数全体をハッシュしている。dry-run と apply で `--reason` / `--commit` の有無が違うと不一致になる（バグではなく仕様）。
- **正しい手順**: dry-run と apply に同一の引数（`--expected-version` / `--reason` / `--commit` を含む）を渡す。または `--plan-token` を付けず `--expected-version` だけで実行する。`add_note` も同様に dry-run の token と同じ本文を渡す。
- **確認方法**: 同一引数で `complete_task ... --dry-run --json` → `complete_task ... --plan-token <token> --json` が成功し、version と status が進む（例: #26 dry-run/apply 同一引数で done v8）。
