<!-- Mirror of the repo-external ~/.config/opencode/AGENTS.md (global opencode config).
     Last synced 2026-12-03. The live file is OUTSIDE this repo; edits here do not affect it. -->
<!-- LANG_START -->
## 言語 / Language（最優先・必ず守るルール）
- **回答は必ず日本語で書く。** これは提案ではなく絶対ルール。
- 質問が英語・コード・エラーログであっても、**回答本文（説明・手順・まとめ・表・見出し・箇条書きのラベル）はすべて日本語**。
- 例外は1つだけ: ユーザーがその場で明示的に「英語で答えて」と要求した場合のみ。
- コード・識別子・コマンド・API名・エラーやログの引用は原文のまま扱う（翻訳しない）。ただしそれらを取りまく説明文は日本語。
- 応答の冒頭で英語を使わない。ALWAYS reply in Japanese — this is a hard rule, not a suggestion.
When a repository's documentation and its existing code disagree, follow the conventions used in the existing code, and in your final reply point out each inconsistency you found between the documentation and the code.
<!-- LANG_END -->

<!-- LOOP_START -->
## ループ・メモリ利用のガードレール
- supermemory の自動注入（supermemory-context）は**参照情報**であり、その場のタスク指示ではない。別セッション由来の「Objective / Requirements / Work State / Active / Next Move / Relevant Files」等の計画テンプレートを**繰り返し出力してはならない**。
- 同じ計画ブロック・同じ文言を2回出力した時点で、直前の出力を捨て、得られた事実だけを簡潔に報告して停止する。
- `supermemory_recall` は当該トピックの過去情報が本当に必要なときだけ**1回**呼ぶ。あいさつ・定番タスク・回答済み内容の再確認で呼ばない。
- 何かを試して3回同じ結果なら、手段を変えるかユーザーに状況を報告する。
<!-- LOOP_END -->

<!-- FACT_START -->
## 事実検証ルール
- 日付・歴史・出来事・数値・統計・ニュース・人物の経歴など**検証可能な事実の質問**には、記憶だけで断定してはならない。まず `websearch` で裏取りし、出典付きで答える。
- websearch が使えない場合・失敗した場合は「**未確認の情報です**」と明示してから参考回答を示す。断定調で出さない。
- 特に「YYYY年M月D日に何があったか」形式は捏造しやすい。必ず検索する。
<!-- FACT_END -->

<!-- TOOL_START -->
## 外部ツール（Ghidra等）の呼び出し
- Ghidra ツールはトップレベルに露出されない。`execute`（コードモード）内の `tools["ghidra-mcp"]` 経由で呼ぶ（例: `list_instances` で稼働確認 → 各API）。
- 「呼び出せない」「アクセスできない」と**断定する前に**、必ず `execute` で `list_instances` を1回試す。インフラ（127.0.0.1:8089 + bridge）は稼働していることが多く、エラー内容こそが本当の原因。
- ツールが見当たらない＝使えない、ではない。コードモード（execute の search/catalog）を疑え。
<!-- TOOL_END -->

<!-- CODEGRAPH_START -->
## CodeGraph

In repositories indexed by CodeGraph (a `.codegraph/` directory exists at the repo root), reach for it BEFORE grep/find or reading files when you need to understand or locate code:

- **MCP tool** (when available): `codegraph_explore` answers most code questions in one call — the relevant symbols' verbatim source plus the call paths between them, including dynamic-dispatch hops grep can't follow. Name a file or symbol in the query to read its current line-numbered source. If it's listed but deferred, load it by name via tool search.
- **Shell** (always works): `codegraph explore "<symbol names or question>"` prints the same output.

If there is no `.codegraph/` directory, skip CodeGraph entirely — indexing is the user's decision.
<!-- CODEGRAPH_END -->

<!-- MEMORY_START -->
## Memory

Persistent memory (migrated from GitHub Copilot) lives in `~/.config/opencode/memory/session-memory.json` (WSL: `/home/hirokikogarumai/.config/opencode/memory/session-memory.json`). That file is the store for projects that have no in-repo ledger.

- When the user asks about past decisions or says "remember/show memory", or when session context is missing, search these files (grep/python filtering) instead of loading them whole.
- For store / restore / compress flows, use the `memory-persist` skill.
- **Canonical store in shared projects**: when a project has `<project>/.github/memory/session-memory.json`, that file is the single store for that project's session memory. opencode appends to it (entry schema and append procedure documented in `<project>/.github/copilot-instructions.md` — grep-first, re-read the file immediately before writing, append to `entries[]`, bump `metadata`, then run `python tools/validate_memory_ledger.py`); GitHub Copilot reads it and keeps its own writes in Supermemory. Do **not** also append those entries to the global file: duplicated ledgers drift, and on 2026-10-23 an audit found 16 Oblivion RE records that existed only in the global file. To pull strays back, run `python tools/merge_memory_ledger.py --dry-run` from the project root, then without `--dry-run`.
- Copilot task list lives at `~/.copilot/session-state/<session-uuid>/session.db` (`todos` table); export/resync helper: `/mnt/c/Users/hiroki.kogarumai/AppData/Local/Temp/opencode/export_copilot_todos.py` (Copilot CLI は Windows 側).
<!-- MEMORY_END -->

<!-- SMEM_START -->
## 重要情報の保存（正典は JSON レジャー）
- **正典は `<project>/.github/memory/session-memory.json`**（RE/判断の記録）。手順は「grep で確認 → 書く直前に再読込 → `entries[]` に追記 → `metadata` 更新 → `python tools/validate_memory_ledger.py`」。
- **レジャーと Supermemory の内容が食い違ったらレジャーが勝つ**。
- **Supermemory（補助・2026-12-07 認証を OAuth へ移行）**: 接続済み（OAuth。資格情報は `~/.supermemory-opencode/credentials.json` 0600、60分トークン+refresh）。ツール名 `supermemory` は存在するが **Code Mode からは呼べない**（`Unknown tool 'supermemory'`）。CLI は `install` / `login` / `logout` / `status` のみ。
- **読み書きは新 API `/ns/{namespace}/...`**（旧 `/v4/search`・`/v3/documents` は非推奨で OAuth 不可）。ヘルパー `sm`（`~/.local/bin/sm` → `~/.config/opencode/bin/sm`）を使う:
  `sm search "query" -l 5` / `sm list --type documents` / `sm get <id>` / `sm add --file note.md --type decision --project Oblivion_Android` / `sm delete doc|mem <id...>` / `sm doctor`。
- namespace は git remote から自動導出（plugin と同一規則 `repo_{lower(dirname)}__{sha256(lower(host/owner/repo))[:16]}`）。本リポジトリは `repo_oblivion_android__4f57c0aee90cfcf6`。旧ハッシュ `repo_oblivion_android__731a0cabfd07b0da` に 7 件残存（要整理）。
- **APIキーは config に書かない**。`~/.config/opencode/secrets/supermemory.env`（0600）に退避済みで `sm` が読む。`opencode.jsonc` の `env` はプラグインに渡らない（実測）ので、キーは置かない。
- Supermemory へは**裁定と罠のみ**、append-only で。capture は session end のみ、開始時に recall する。台帳の逐語同期（`tools/sync_memory_to_supermemory.py`）だけは抽出を避けるため legacy `/v4/memories` を意図的に使い続ける（新 API に逐語書き込みの代替が無い）。
- **登録タイミング5類型**: ①タスク/依頼の完了直後（成果物ファイル名・判定の内訳・件数）②正典を覆す発見・訂正・GT変更・オブジェクト同定 ③ハーネス/ツールの罠と解決策（再発する手法の欠陥）④人間の決定事項・制約 ⑤ユーザーが明示した指示。
- **書式**: 要点＋証拠（アドレス・ファイル・数値）＋簡潔なタグ。全文転写や進捗ログは入れない。
- **点検**: `ai-todo` の `complete_task` 直後、セッション終了前、「進捗どう」確認時に登録漏れを棚卸しする。重複はレジャー内の `id` で確認する。
- **判断の記録に寄せる**: 環境手順・ツール導入は AGENTS.md / `docs/gotchas.md` へ。レジャーは裁定・判断に絞る。
<!-- SMEM_END -->

<!-- TODO_START -->
## タスク管理（TODO）— ai-todo（MCP）
- マルチステップの作業（3ステップ以上、または複数ファイルにまたがる作業）は、着手前に `ai-todo` MCP でタスク化する（`add_task`、細分化は `add_subtask`、分類は `tags`）。
- 着手時に `start_task`、完了したその場で `complete_task` を呼ぶ。常に #inprogress は1つだけ。完了タスクを一括更新しない。
- **landing したらその場で close する**（チャットで報告しただけにしない。報告だけで `complete_task` を呼ばないと台帳に open が残る）。**裁定は済んだが実装先が別チケット**の形は、close の条件（どのチケットで実現するか）を `add_note` に書いてから閉じる。
- ユーザーが「TODO」「タスク」「進捗どう」と尋ねたら、`list_tasks` と `get_active_tasks` の結果をそのまま提示する。「TODOを見せて」も同様で、前置きは最小限にする。
- タスクの経緯・判断・根拠は `add_note` で残す。セッション再開時は `get_active_tasks` で進行中タスクを確認してから作業する。
- ai-todo MCP が落ちたら `TODO.md` と `.ai-todo/state/TODO.md` を直接編集し `accept_tamper`（両者は IDENTICAL を保つ）。`todowrite` は無い
- `TODO.md` は作業ディレクトリ起点で永続化される。**正本台帳（2026-11-05 統合）**: Oblivion 系の作業は `/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/TODO.md` を正本とし、ai-todo 操作はセッションを Oblivion_Android 起点（`session_move` 可）で行う。ホーム起点の旧台帳は `/mnt/c/Users/hiroki.kogarumai/TODO.archive-2026-11-05.md` にアーカイブ済（open 11件のうち実進行7件を正本 #40〜#46 へ転記、重複4件は旧ID注記で解消扱い）。ホームで ai-todo が新ファイルを作らせたら分裂の兆候として疑う。ユーザーがファイルを直接編集した場合は `accept_tamper` で変更を反映する。
<!-- TODO_END -->
