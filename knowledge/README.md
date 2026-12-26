# knowledge/ — 解析主張の JSONL 派生レイヤー（AI 読み取り用）

**原文は不変の正本。** ここに置く JSONL は `tmp/re/*.md` の front-matter から生成する
**派生索引**であり、原文に戻れることを必須とする。原文（`tmp/re/v*.md`・`docs/evidence/**`）は
削除・上書き・要約置換しない。JSONL は手で編集しない（`scripts/gen_claims_jsonl.py` が生成）。

- 置き場: `knowledge/<topic>/claims.jsonl`。現行 RE コーパスは `knowledge/re/claims.jsonl`。
- 1 行 = 1 JSON = 1 主張。
- 生成: `python3 scripts/gen_claims_jsonl.py`。
- 検証: `python3 scripts/gen_claims_jsonl.py --check`（差分で exit 1）と `python3 scripts/precheck.py`。
- 原文を直したら JSONL を再生成し、差分を確認する。
- **JSONL と原文が食い違ったら原文が勝つ。** JSONL の誤りは生成し直す。原文の誤りは原文を訂正してから再生成する。

## スキーマ（固定キー 12。この順で 1 行 1 JSON）

| キー | 型 | 供給元 | 意味 |
|---|---|---|---|
| `id` | string | 原文 front-matter `id`（無ければファイル名 stem）+ 連番 | `claims:` 配列は `<id>#<n>`（n は 1 始まり）。`claim:` スカラは `<id>` |
| `source_file` | string | ファイルパス | repo 相対（例 `tmp/re/v676_toggle_parts.md`） |
| `source_line` | int | 原文の行番号 | `claims:` 要素は `- { ... }` の行、`claim:` スカラは `claim:` の行。**推測で埋めない** |
| `source_kind` | string | 生成器 | `claims_array`（配列要素） / `claim_scalar`（旧ファイルの集約 1 件） |
| `status` | string | 要素の `status`（無ければファイルの `status`） | `confirmed` / `hypothesis` / `refuted`。要素の値をそのまま使う |
| `statement` | string | 要素の `text` / ファイルの `claim` | 主張本文（原文の文字列をそのまま） |
| `targets` | array | 要素の `target` / ファイルの `targets` | 対象アドレス等。`-`・`none` は空配列 |
| `certainty` | string | ファイル front-matter `status` | 文書全体の確度（`confirmed` / `hypothesis` / `refuted`） |
| `kind` | string | ファイル front-matter `kind` | `確定` / `部分確定` / `推測` / `裁定` / `記録` / `legacy` / `hub` |
| `title` | string | ファイル front-matter `title` | 文書タイトル |
| `tickets` | array | （原文に供給元なし） | 現状は常に空。原文に task/ticket キーが入ったらそこから採る |
| `created` | string | ファイル front-matter `created` | 作成日（原文の表記のまま） |

## 原文との対応（正典は `tmp/re` front-matter）

`tmp/re` の front-matter は `scripts/precheck.py` 検査 7 が閉集合キーで検査する
（`id` / `title` / `claim` / `status` / `kind` / `targets` / `evidence` / `created` が必須、
`part` / `alias_of` / `id_prev` / `claims` / `children` / `parent` / `split` / `superseded_by` が任意）。

- **`certainty` は front-matter の `evidence` ではない。** 原文の確度は 3 値の `status` で表され、
  `evidence`（例 `確定(命令), 確定(XML)`）は根拠の種別。JSONL は 12 固定キーなので `evidence` は運ばない。
  根拠の種別が要るなら原文を読む（`source_file` / `source_line` から辿れる）。
- **`tickets` は原文に供給元が無い。** `title` に `(#NNN)` を含む文書はあるが、これは表示用の
  見出しであり主張の帰属ではない。原文に task/ticket キーが追加されるまでは空配列に固定する
  （原文に無い事実を JSONL に足さない）。
- 分割（`part`）・別名（`alias_of` / `id_prev`）・親子（`parent` / `children` / `superseded_by`）は
  `#308` の corpus 整備が付与したもの。JSONL は各ファイルの主張をそのまま 1 件ずつ採る
  （別名ファイルの重複排除はしない。原文の単位を尊重する）。

## 生成器

`scripts/gen_claims_jsonl.py`

- `tmp/re/*.md` の先頭から最初の空行までの front-matter を読む。
- **front-matter は厳密な YAML ではない**（`claim:` / `title:` の値に `: ` を含むため
  `yaml.safe_load` が落ちる）。そこで行単位で手動パースし、`claims:` の要素だけを
  `- { ... }` から正規表現で取り出す（16 進表記を保つため YAML の int 変換を避ける）。
- `claims:` 配列があれば 1 要素 = 1 レコード、無い旧ファイルは `claim:` から集約 1 レコード。
- 出力は `source_file` / `source_line` / `id` で安定ソート。`--check` は生成し直して比較する。
