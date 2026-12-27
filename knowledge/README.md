# knowledge/ — 解析主張の JSONL 派生インデックス（AI 読み取り用）

**原文は不変の正本。** ここに置く JSONL は `tmp/re/*.md` の front-matter から生成する
**派生インデックス**であり、原文に戻れることを必須とする。原文（`tmp/re/v*.md`・`docs/evidence/**`）は
削除・上書き・要約置換しない。JSONL は手で編集しない（`scripts/gen_claims_jsonl.py` が生成）。

- 置き場: `knowledge/<topic>/claims.jsonl`。現行 RE コーパスは `knowledge/re/claims.jsonl`
  （850 ファイル・50,818 レコード・約 26.5 MB）。
- 1 行 = 1 JSON = 1 主張。
- **JSONL をそのまま `cat` / 全文 Read しない**（26.5 MB は文脈に入らない）。下の
  `query_claims.py` で絞ってから、原文を読む。
- 生成: `python3 scripts/gen_claims_jsonl.py`。
  検証: `python3 scripts/gen_claims_jsonl.py --check` と `python3 scripts/precheck.py`。
- 原文を直したら JSONL を再生成し、差分を確認する。
- **JSONL と原文が食い違ったら原文が勝つ。** JSONL の誤りは生成し直す。原文の誤りは原文を訂正してから再生成する。

## AI の読み方（この順で使う）

```sh
python3 scripts/query_claims.py stats                       # 件数と分布（status / kind / ticket 上位）
python3 scripts/query_claims.py files v1043                 # ファイル一覧（claims 数つき、部分一致）
python3 scripts/query_claims.py search 0x547070 --limit 5   # 語句検索（TSV 5 列、statement は 200 文字で切る）
python3 scripts/query_claims.py search --ticket 245 --status confirmed
python3 scripts/query_claims.py search --kind 確定 --file v1043
python3 scripts/query_claims.py show v1043-claim             # レコード全文 + 原文の前後行（-C N で行数）
```

- 検索語は AND（すべて含むレコードだけ）。大文字小文字は無視。`--json` で 12 キーの完全レコードを JSONL で出す。
- `search` の絞り込み: `--status` / `--kind` / `--source-kind` / `--file` / `--ticket` / `--target` /
  `--certainty` / `--limit`（0 で無制限）/ `--max-chars`（0 で全文）。`search` の既定は 20 件表示。
- 出力は `id <TAB> status <TAB> kind <TAB> source_file:source_line <TAB> statement`。
- `show` は原文の `source_line` 行を `>` で示し、前後 `--context` 行（既定 3）を出す。
  原文に戻るときは `source_file` を開き `source_line` 行を見る。
- 別トピックの JSONL は `--path knowledge/<topic>/claims.jsonl`（サブコマンドの前後どちらでも可）。

## スキーマ（固定キー 12）

機械可読版: `knowledge/claims.schema.json`（JSON Schema draft 2020-12。354 側の意味論を正典案として記述）。

| キー | 型 | 供給元 | 意味 |
|---|---|---|---|
| `id` | string | 生成器 | `claims:` 配列は `<file_id>-<n>`（n は 1 始まり）、`claim:` スカラは `<file_id>-claim` |
| `source_file` | string | パス | repo 相対（例 `tmp/re/v1043_combat_magic_formula_audit.md`） |
| `source_line` | int | 原文の行番号 | `claims:` 要素は `- {...}` の行、`claim:` スカラは `claim:` の行。**推測で埋めない** |
| `source_kind` | string | 生成器 | `claims_array`（配列要素） / `claim_scalar`（旧ファイルの集約 1 件） |
| `status` | string | 要素の `status`（無ければファイルの `status`） | `confirmed` / `hypothesis` / `refuted` |
| `statement` | string | 要素の `text` / ファイルの `claim` | 主張本文（原文の文字列をそのまま、空白は 1 行に畳む） |
| `targets` | array | 要素の `target` / ファイルの `targets` | 対象アドレス等。`-`・`none` は空配列 |
| `certainty` | array | ファイル front-matter `evidence` | 根拠の種別（`確定(命令)` / `確定(データ)` / `部分確定` など）を原文のまま |
| `kind` | string | ファイル front-matter `kind` | 文書の判定種別（`確定` / `裁定` / `推測` / `記録` / `部分確定` / `legacy` / `hub`） |
| `title` | string | ファイル front-matter `title` | 文書タイトル |
| `tickets` | array | `title` と `statement` から抽出 | `#NNN` トークン（出現順、重複なし） |
| `created` | string | ファイル front-matter `created` | 作成日（原文の表記のまま） |

## データの性質（読む前の注意）

- 旧文書の `claims:` 配列は本文の機械分割を含む（見出し `#`・表行 `|`・箇条書きなど）。
  1 主張として読めるのは `source_kind=claims_array` の本文、または `claim_scalar` の全文 `claim`。
- `status` は旧文書でほぼ `hypothesis`（50,622 / 50,818）。文書レベルの確度は `kind`、
  根拠種別は `certainty` を見る。
- `claim_scalar` の 61 件は旧ファイルを丸ごと 1 レコードに集約したもの。新規解析は
  front-matter に `claims:` 配列（1 要素 = 1 主張）を追加する。
- `tmp/re` の front-matter は strict YAML ではない（`claim:` / `title:` の値に `: ` を含む）。
  生成器は行単位で読み、`claims:` 要素だけを `- { ... }` から取り出す（16 進表記を保つ）。
- 出力は `source_file` / `source_line` / `id` で安定ソート。`--check` は生成し直してバイト比較する。
