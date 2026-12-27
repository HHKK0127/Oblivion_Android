# #360 master と 354 の claims JSONL 差分・統一案

- 実施日: 2026-12-27
- 目的: `master` 側（commit `854ca629`）と `354-dialogue-result` 側（commit `d647fed6` + `e0d44991`）で別々に実装された派生 JSONL の差分を固定し、正典スキーマ案を示す。**merge・JSONL 再生成は未実施（人間承認待ち）。**
- 正本は常に `tmp/re/*.md`。JSONL は派生索引。

## 比較対象とハッシュ

| 系統 | `claims.jsonl` | records | sha256 | 生成器 sha256 |
|---|---|---:|---|---|
| `master`（主ツリー） | `Oblivion_Android/knowledge/re/claims.jsonl` | 50,742 | `f75523b4044428e625469636bb5509f2f9d69b8b530470232c1ee4caf5123d5b` | `ce19e728…`（854ca629 時点） |
| `354`（作業ツリー） | `Oblivion_wt_354/knowledge/re/claims.jsonl` | 50,818 | `9ee6ec683fa9e1d963a8c270eff7a9865440d13cdf31241406a0c986c70f7e88` | `aabe14b900ff2e6244a0bddda6682b890a1d1ef05995c1074c3b9cfa77a0ab3e` |

- `git range-diff 854ca629~1..854ca629 d647fed6~1..d647fed6` は両実装が別系列であることを示す（`854ca629` vs `d647fed6`）。`difftastic` は WSL に未導入のため、集合・フィールド比較は Python で実施した。
- 両者のキー集合は同じ固定 12 キー（`id` / `source_file` / `source_line` / `source_kind` / `status` / `statement` / `targets` / `certainty` / `kind` / `title` / `tickets` / `created`）。

## 差分の内訳（実測）

| 差分 | 件数 | 内容 |
|---|---:|---|
| レコード総数 | +76（W - M） | 50,818 − 50,742 |
| 354 のみのファイル | 9 ファイル / 9 レコード | `v1035`〜`v1043`（各 1 の `claim_scalar`） |
| 共通ファイルの追加レコード | 48 ファイル / +67 レコード | すべて `claims:` 行末に `"} # precheck: allow-cn` の注釈が付く行（例: `v047_string_type_spec.md:97`）。master の `ELEM_RE` は `...\}$` のため取りこぼす |
| `statement` の差 | 1 レコード | `v306#106` / `v306-106`: master は `\t` をリテラル保持、354 は空白へ畳む |
| `title` の差 | 157 レコード | 全て末尾空白のみ差（master が保持、354 の `_parse_frontmatter` が `.strip()` で除去。`.strip()` 後は全件一致） |
| `status` / `source_kind` / `targets` | 0（共通キーで） | 共通の 50,742 `(source_file, source_line)` で一致 |
| `id` 形式 | 全件 | master: `v003#1`（scalar は `v046` 等）、354: `v003-001`（scalar は `v046-claim` 等） |
| `certainty` の意味 | 全件 | master: 文字列（ファイル status。`confirmed` 49,139 / `hypothesis` 1,603）、354: 配列（front-matter `evidence` トークン） |
| `tickets` | 0 vs 11,192 | master: 常に空。354: title/statement から `#NNN` を抽出（非空 11,192 レコード） |

- 354 側の内訳: `source_kind` `claims_array` 50,757 / `claim_scalar` 61、`status` `hypothesis` 50,622 / `confirmed` 188 / `refuted` 8。
- 既知のデータ注意: `v1018-claim` の `targets` に重複あり（1 件）。schema は `uniqueItems` を強制しない。

## 統一案（提案）

1. **正典スキーマは 354 側の意味論を採用**（`knowledge/claims.schema.json`、draft 2020-12）。
   - `id` = `<file_id>-<n>` / `<file_id>-claim`、`certainty` = `evidence` トークン配列、`tickets` = `#NNN` 抽出、`targets` は `-` / `none` を空配列。
2. **生成器は 354 側を採用**。行末コメント付き claim を 67 件落とす master の取りこぼしを避ける。固定 12 キーは不変。
3. **master 側は merge 後に再生成**し、`gen_claims_jsonl.py --check` を通す。期待レコード数は現行 `tmp/re` で 50,818。`master` の別実装は削除または同じ生成器へ寄せる。
4. **検証**:
   - JSON Schema 検証（Draft 2020-12）: 354 側は **50,818 records / 0 errors**、master 側は **50,742 records / 50,742 errors**（全件 `id` の pattern と `certainty` の type で不一致）。
   - `python3 scripts/gen_claims_jsonl.py --check` と `precheck.py` をゲートに（354 側は未配線、#361）。
5. **merge と主ツリー反映は人間の承認後**。本作業ではどちらの JSONL も変更していない。

## 再現コマンド

```sh
# 354 側の検証（jsonschema は uv で一時実行）
uv run --with jsonschema python -c "import json; from jsonschema import Draft202012Validator as V; s=json.load(open('knowledge/claims.schema.json')); v=V(s); V.check_schema(s); bad=[l for l in open('knowledge/re/claims.jsonl') if list(v.iter_errors(json.loads(l)))]; print(len(bad))"
# => 0

# 差分の要約（例）
# (source_file, source_line) の集合差・共通集合のフィールド比較を Python で実行。
# 354 のみのファイル: v1035..v1043 の 9 件、共通ファイルの追加 67 行は末尾が '# precheck: allow-cn'。
```
