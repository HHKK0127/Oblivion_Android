# #361 354 側 host test の claims JSONL ゲートと陰性対照

- 実施日: 2026-12-27
- 変更:
  - `tools/host_tests/run_host_tests.sh` の Data TSV checks ブロックへ
    `python3 scripts/gen_claims_jsonl.py --check` と `python3 scripts/test_claims_jsonl.py` を追加。
  - `scripts/test_claims_jsonl.py`（新規、pytest 互換の自己完結テスト）。
- ゲート設定の変更はユーザー指示（2026-12-27「すぐ試す優先順」）による。CI workflow の定義自体は未変更。

## 実測

```text
$ python3 scripts/gen_claims_jsonl.py --check
gen_claims_jsonl: CHECK OK (.../knowledge/re/claims.jsonl, records=50818, bytes=27809249, sha256=9ee6ec68...)
# 実測時間 64.25s（WSL /mnt/c 上）

$ python3 scripts/test_claims_jsonl.py
PASS matching_copy_exits_zero
PASS tampered_statement_exits_two
PASS truncated_copy_exits_two
PASS malformed_json_copy_exits_two
CLAIMS JSONL NEGATIVE CONTROLS: ALL PASS

$ uv run --with pytest pytest -q scripts/test_claims_jsonl.py
....                                                                     [100%]
4 passed in 2.17s

$ bash -n tools/host_tests/run_host_tests.sh
(bash_syntax_ok)
```

- テストは `build_records` を 1 レコードへ差し替えて `main(["--check", "--out", ...])` の判定経路だけを高速に検証する。実データの 50,818 レコードの最新性は host test 側の `gen_claims_jsonl.py --check` が担保する。
- 上の抜粋では陰性対照 3 件の実行時に stderr へ出る `gen_claims_jsonl: CHECK FAILED: /tmp/...`（各 exit 2、期待どおり）は省略した。
- 対象外: CI の `ubuntu-latest` 実機実行は未確認（push 後に CI で確認する）。`precheck.py` は OK、`git diff --check` はクリーン。
