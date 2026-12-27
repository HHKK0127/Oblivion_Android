# #357 陰性対照: `gen_claims_jsonl.py --check` の差分検出

- 実行日: 2026-12-27
- 対象: `scripts/gen_claims_jsonl.py --check`（正本 `tmp/re` から作った派生 JSONL の検査）
- 目的: 検査器が差分を実際に落とすことの確認（`docs/agent/trust_and_negative_controls.md` の例）

## 手順と結果

追跡下の正本・JSONL は触らず、一時コピーの 1 箇所（`UESP`）を `UESP(BROKEN)` に置換して比較した。

```sh
cp knowledge/re/claims.jsonl /tmp/opencode/claims_broken.jsonl
python3 - <<'EOF'
p = "/tmp/opencode/claims_broken.jsonl"
s = open(p, encoding="utf-8").read()
i = s.find("UESP")
assert i > 0
open(p, "w", encoding="utf-8").write(s[:i] + "UESP(BROKEN)" + s[i + 4:])
EOF
python3 scripts/gen_claims_jsonl.py --check --out /tmp/opencode/claims_broken.jsonl
```

出力（exit 2）:

```text
gen_claims_jsonl: CHECK FAILED: /tmp/opencode/claims_broken.jsonl
exit=2
```

正常系（追跡下の JSONL）:

```sh
python3 scripts/gen_claims_jsonl.py --check
```

```text
gen_claims_jsonl: CHECK OK (.../knowledge/re/claims.jsonl, records=50818, bytes=27809249, sha256=9ee6ec683fa9e1d963a8c270eff7a9865440d13cdf31241406a0c986c70f7e88)
```

## 補足

- 通常の `--check` は `--out`（既定 `knowledge/re/claims.jsonl`）の既存バイトと再生成バイトを比較する。
  上の陰性対照は、同じ比較経路に壊したコピーを `--out` で渡して検出を確認した。
