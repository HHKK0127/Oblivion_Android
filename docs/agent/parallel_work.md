# 長時間ビルド中の並行作業

ビルドが 5 分を超えるとき、待ち時間を並行作業に充ててよい。**ただし競合する資源を分けて扱う。**
日常手順（`AGENTS.md` の `## 見える進捗` から参照）。

> **オラクル緑は「原作一致」ではない。** `docs/evidence/pilot_1a/oracle_wrap.py`（および `#236` の
> nif oracle）が突き合わせるのは、多くの場合 **port のモデルを別実装で再現したもの同士**の一致で、
> 原作エンジンの挙動を保証しない。原作側は命令・データの裁定（例 `05_crlf_ruling.md`）で別に押さえる。
> 再現手順は `oracle_wrap.py --help`（`--space 7.7` で f12 以前のログを再現、3 検体を含まないログは
> failures が 3 で固定）。

## 前提

- **worktree や別ディレクトリのビルドは、本体ツリーの編集と競合しない。** ビルド対象のツリーを触らなければ、本体の編集・コミットは安全
- 競合するのは **CPU / adb の端末 / ポート / 画面**。ここを共有する作業は濁る
- `emulator-5554` は複数セッションで共有になりつつある。使う前と後に `mCurrentFocus` を確認する。
- ビルド中の時間測定は**参考値**。条件（同時実行の有無）を必ず添える

## 同一ワークツリーでコミットが混ざるのを防ぐ

- **作業単位ごとに即コミット**する。まとめ置きすると、他セッションの `git add` / `git commit` に吸われる。
  実例: 2026-12-13 に accessor スイープの 6 ファイルが別レーンの `cdf9bbe0`（docs(book)）へ同梱された。
- コミット前に `git diff --cached --name-only` を**必ず**見て、自分の担当パスだけか確認する。
  他人の staged 変更があれば `git commit -- <自分のパス>` で限定する。
- コミットは常に `git commit -- <自分のパス>` の形にする。パス指定はインデックスを無視して
  指定パスだけを確定するため、他セッションの staged も、hook が `git add` した `docs/todo.md` も混ざらない。
- `docs/todo.md` は **pre-commit hook（`tsumugi export`）が自動で `git add` する**（`.git/hooks/pre-commit`）。
  その回のコミットには入らないので未 staged のまま溜まる。数コミットに 1 回、**単独で**コミットして掃除する。
  手で `git add docs/todo.md` はしない（hook と二重になる）。
- `--no-verify` は hook が壊れて通せないときの最終手段。hook を飛ばすと precheck など他の検査も飛ぶ。
- 他セッションの commit に自分のファイルが混ざったら、履歴は書き換えずチケットに「混入」と記録する（`cdf9bbe0` の対応）。

## 並行してよい

- 読み取り（`grep` / `sed` / `git show` / 裁定ノートの通読）
- チケットの起票・note・close・ラベル（ai-todo）
- 台帳・docs の編集とパス指定コミット
- ビルド対象外のファイルの実装（別チケットのコード）
- アセットの所在確認

## 濁るので後回し

- host テスト（CPU を奪い合い、所要時間が伸びる）
- スクショ撮影（ビルド中に新しい APK を入れると、どのビルドの画か分からなくなる）
- 時間測定を伴う検証（`hyperfine`、起動時間、`screencap` の所要）

## 並行してはいけない

- **ビルド対象のツリーを編集する**（worktree ビルド中に、その worktree を触る）
- 同じ端末に別の APK を install する（撮影中なら画が入れ替わる）
- 測定値を「通常時」として記録する（同時実行を書き忘れる）

## 記録

- 並行で進めた項目は、コミット本文か報告に「ビルド待ちの間に実施」と書く
- 濁った測定値は「同時ビルドあり」を添える。比較に使うなら取り直す

## レーン分担（2026-12-20 更新）

複数セッションが同じ本体ツリーで作業する。**編集域を分けて衝突を避ける。**

- tsumugi の assignee は全 open タスクを `agent:main`（本セッション）に集約した。旧 `lane:<name>` は `area:<name>` タグへ退避し、領域はタグで辿る。
- 領域タグ: `area:assets` / `area:book` / `area:chargen` / `area:hud` / `area:infra` / `area:menu` / `area:re`。
- `agent:main` が全領域を担当する。編集域の占有は従来どおり分けて衝突を避ける。

| 担当 | 領域 | 占有する編集域 |
|---|---|---|
| `agent:main` | RE（`area:re`） | `crates/nif-core` / `crates/nif-ffi` / `app/src/main/cpp/assets/nif_parser.*` / `tools/nif_oracle/*` / `docs/evidence/fixtures/nif/oracle/*` / `tmp/re/*`（裁定ノート・`00_numbering_ledger.md`）|
| `agent:main` | 作製・テスト（全 `area:*`） | `app/src/main/cpp/tests/*` / `tools/host_tests/*` / `docs/*` / `docs/evidence/*` / `STATE.md` |

- **RE セッションは master を直接 push する。** ビルドを始める前に `git pull --rebase origin master` で追随する。
- **`tmp/re/00_numbering_ledger.md` は RE が live 編集**。追記したい内容は `tmp/re/00_ledger_gaps.md`（別ファイル）へ退避し、RE が idle になったら台帳へ畳む。
- RE が `npc_manager` / `tools/host_tests` / `race_sex_panel.cpp` に触れ始めたら、当方はそのファイルで停止する。

## 凍結ファイル（本体編集不可）

- `app/src/main/cpp/ui/*`（テスト追加のみ可）
- `tmp/re/00_numbering_ledger.md`
- `docs/evidence/234/capture_meta.txt`（レーン共有。別レーンは `capture_meta_<lane>.txt` を新規作成）

## チケット id の対応（2026-12-09 実測）

- tsumugi の現 id は番号だけ。`tsumugi show <id>` の title で同一性を確かめる。本ラインで使うのは `20`（chargen 変更なし判定・archived）/ `16`（commit ガード）/ `246`（MAG）/ `229`（toggle/slider UP）/ `237`（disablefade）。
- `tsumugi resolve <旧 ai-todo 番号>` は**当てにしない**。実測: `resolve 20` → `47`（別タスク「V168…」）、`resolve 16` / `resolve 4` は `NOT_FOUND`。旧番号からは引かない。
- orchestrator の通し番号 `#4` は tsumugi `#4`（menu_ui_builder）と**別物**（`#246` の description に記載済み）。`#020` などの 0 埋め番号は `tmp/re` 台帳の番号で、tsumugi の id とは別系統。

## ビルドの直列化

主ライン（NIF オラクル）のビルド／host suite と、並行ラインのビルド／suite を**同時に走らせない**。
`/mnt/c` 上の I/O 競合で両方タイムアウトする（2026-12-07 実測: host suite と gradle を同時実行で両方 SIGTERM）。
交互に走らせ、待ち時間に読み取り・docs・チケットを進める。

## 要点（最小版）

- ビルド待ちは読み取り・台帳・docs・別チケットの実装に使う。ビルド対象ツリーは触らない。
- host テスト・撮影・時間測定はビルド後に。濁った値には「同時ビルドあり」を添える。
- 並行で進めたことはコミット本文か報告に書く。

## 意図

| 項目 | 防ぐこと |
|---|---|
| 「対象ツリーを触らない」を最初に置く | worktree ビルド中にその worktree を編集して、どの版をビルドしたか分からなくなる |
| 濁る作業を列挙 | ビルドと host テストを同時に回して所要時間を汚し、`#215` の数字と比較できなくなる |
| 撮影を後回しに固定 | 途中で install して、before と after が別ビルドになる |
| 記録義務 | 後から「なぜこの測定値が遅いのか」が辿れない |

## 関連

- 実機でログ・座標を取るときの落とし穴は `docs/agent/device_testing.md`（`LOGD` は既定で出ない、スリープ中の `screencap` は黒、ESM 配置など）。
