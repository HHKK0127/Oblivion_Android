# 解析主張の信頼基底・仮定・陰性対照

RE 解析と移植で「確信」をどう積み、どこまでを確信と呼ぶかの運用。
`anthropics/rattle`（commit `3237c1496bb7566637d2bacf51c67d8c984d4e56`, 2026-12-17, Apache-2.0）の
`skills/rattle/SKILL.md` / `rattle/docs/THREAT_MODEL.md` / `skills/rattle/references/large.md`
の考え方を、この repo の運用に合わせて整理したもの。言語・ツールチェーンは採用しない。

## 3 つの原則

1. **正本と派生を分ける** — 信頼するのは正本（`tmp/re` の原文、`docs/evidence` の実測）と検査器だけ。
   派生（JSONL・台帳の export・要約）は正本から作り直せるものに限る。
2. **完了は検査器の exit code だけで決める** — 自己申告・前回の緑・前セッションの要約は完了の根拠にしない。
3. **弱めた・仮定した・未確認を残す** — 契約（claim）を弱めて通さない。通らなければ開いている条件を書く。

## 信頼基底（この repo で何を信じるか）

```text
層              置き場                              扱い
--------------  ----------------------------------  --------------------------------------
解析の原文      tmp/re/v*.md の front-matter        不変の正本。直すのは原文だけ
実測の一次証拠  docs/evidence/<ticket>/             実機 logcat / スクショ / コマンド出力
値表            docs/data/*.tsv                     生成物。gen_data_tsv.py --check で比較
外部の生データ  D:\re\（git 管理外）                MANIFEST.sha256 で照合
派生索引        knowledge/*/claims.jsonl            生成物。手編集禁止。--check で再生成比較
旧台帳          docs/claims.md                      JSONL と食い違ったら原文が勝つ
検査器          scripts/precheck.py ほか            exit code を判定に使う
```

- 信頼しないもの: 前セッションの要約、チェック済み TODO、「たぶん通る」、stale な生成物・キャッシュ。
- ツール自身も信頼基底の一部。新しい検査を足したら、その検査が落ちることを陰性対照で確かめる（下記）。
- 生成物を根拠に使う前に、今の正本から作られたことを `--check` 等で確かめる。

## 仮定の書き方

- 実データ・バイナリ由来の事実と、推測・未確認を分ける。判定は既存の 5 段階のまま。
  根拠の種別は front-matter の `evidence` に書く（`確定(命令)` / `確定(データ)` / `部分確定` / `未確定`。原文の表記のまま、括弧は付けない）。
- **実機未確認は「実機未確認」と書く。** ホストテスト緑・oracle 一致は原作一致ではない
  （`docs/agent/parallel_work.md` 冒頭の注意）。
- 新規の解析成果物は `claims:` 配列で 1 主張 = 1 検証可能文に分ける（`knowledge/README.md`）。
- **claim の文面は検査器では守れない。** 証拠が証明しているのは「書いた文」であり、書きたい文ではない。
  「この claim が偽になる観測は何か」を 1 行で言えない claim は、言えるところまで割る。
- 固定 12 キーは変えない。前提・反証条件を機械可読に持たせる案は人間の裁定事項（未導入）。

## OBNG の証拠規律と3レンズ反証（2026-12-27 追記）

`~/research/re-analysis-methods/sources/` の OBNG 一次資料（`obng-agents.md:58-66`、`obng-re-workflow.md:3-20, 81-99`）から、既存運用に足すチェック。固定 12 キーの schema は変えない。

### 主張に付ける4印

- `read`: バイナリで見た（アドレス付き）
- `measured`: 実行中・実機で見た（run 付き）
- `derived`: read / measured から導いた（根拠を明記）
- `unverified`: 未確認

印の無い主張は finding にしない。アドレスは逆アセンブルと独立資料（xOBSE / OBVR `GameAddresses.h` / 同じバイナリの別経路）の一致で確定する。
**Ghidra の疑似コードは読む助けにすぎない。** 命令と食い違ったら命令が優先（食い違ったことを finding に書く）。

### 既存 evidence トークンとの対応案

```text
4印       既存 evidence トークン / 書き方                  備考
--------  ------------------------------------------------  ------------------------------
read      確定(命令)（命令実読）/ 確定(データ)（ESM 等実値）  従来どおり
measured  専用トークンなし。本文に run / 実機の節を書き       語彙追加は別途承認
          docs/evidence/<ticket>/ を参照
derived   部分確定（導出）/ 確定（複数根拠）                  根拠を明記
unverified 未確定（主張レベル）/ 本文の「未確認」「実機未確認」 未確認のまま残す
```

これは対応案であり、既存文書の書き換えはしない。迷う場合は既存の 5 段階判定と `evidence` をそのまま使い、4印を文面の見出しに添える。

### 3レンズ反証（重要 claim のみ）

- **instruction fidelity**: 命令と read-claim が一致するか（呼出規約・スタック・レジスタ・符号・浮動小数・定数）。疑似コードは証拠にしない。
- **consistency**: オフセット・名前が xOBSE / OBVR `GameAddresses.h` / `knowledge/` / 同じスライスの他関数と一致するか。
- **behaviour**: 呼出元・呼出先・文字列・定数が目的の主張を支えるか（名前だけに依存していないか）。

判定は `core-refuted` / `overstated` / `unverifiable` / `holds`。core-refuted が 1 つでもあれば修正ラウンド、直らなければ disputed。overstated は主張を弱める。
現在の verifier 1 本の運用は変えず、重要 claim のチェックリストとして使う。

### スライス進行

- 21,240 関数を一度に扱わず、関係する関数群のスライスに分け、`map → refute → fix → rebuild → review` の順で進める。大きい関数（例: 500+ 命令）は `mapOnly` で止める。
- tsumugi の 1 タスク 1 検証単位の運用に合わせ、スライスはチケットの範囲として切る。

## 陰性対照の運用

### いつ行うか

- 新しい計測器・検査・生成器・ゲートを足したとき
- 既存の検査の対象や意味を変えたとき
- 「このテストが根拠になっている」と claim に書くとき

### 手順

1. 正常系: 変更後の検査コマンドが exit 0 になることを確認する。
2. 陰性対照: 一時コピー（`/tmp/opencode/` 等）または専用 fixture で対象を 1 箇所だけ壊す。
   追跡下の正本・原文は壊さない。
3. 検査が非 0 で落ちることを確認し、出力の要点を記録する。
4. 壊したものを戻して再実行し exit 0 を確認する。
5. コマンドと出力を `docs/evidence/<ticket>/` に残す（コミット本文は後から書き換わるため一次資料にしない）。

### 例

```sh
# 派生 JSONL の --check が差分を検出できるか（正本は触らない）
cp knowledge/re/claims.jsonl /tmp/opencode/claims_broken.jsonl
python3 - <<'EOF'
p = "/tmp/opencode/claims_broken.jsonl"
s = open(p, encoding="utf-8").read()
i = s.find("UESP")
assert i > 0
open(p, "w", encoding="utf-8").write(s[:i] + "UESP(BROKEN)" + s[i + 4:])
EOF
python3 scripts/gen_claims_jsonl.py --check --out /tmp/opencode/claims_broken.jsonl
# => gen_claims_jsonl: CHECK FAILED: /tmp/opencode/claims_broken.jsonl  (exit 2)
```

- 既存の実例: `#236` で `shirt_gnd.nif` のコピー（`/tmp/opencode/shirt_weight_mut.nif`、リポジトリ外）の
  `NiSkinData[20]` の重み `0.556403458`（offset `0x1192` の f32）を `0.25` に書き換え、
  `dump_rust` の出力を比較し差分が出た（`weights_sha1` と weight 値が変化）
  → `docs/evidence/236/02_skin_payload_oracle.md`
- 測れない計測器は 0 件で緑になる。落ちることを見ていない緑は根拠にしない。

## コミット前の検査

```sh
python3 scripts/gen_claims_jsonl.py --check   # 原文を直したら先に引数なしで再生成
python3 scripts/precheck.py                   # 変更ファイル（全体は --all）
python3 scripts/test_data_tsv.py              # docs/data を触ったとき
git diff --check
```

- 閲覧・検索は `python3 scripts/query_claims.py`（`knowledge/README.md`）。
  `knowledge/re/claims.jsonl`（約 26.5MB）の全文を読む・貼るのは禁止。
- ルールの正典は `AGENTS.md`。

## 禁止（緑にしたいからやること）

- アサーション緩和・スコープ縮小・skip・snapshot 再基準化で緑にしない（弱めたら「弱めた」と書く）
- `source_line` を推測で埋めない（原文の実在行だけ）
- 生成物（JSONL・台帳 export）を手編集しない。原文を直して再生成する
- 前セッションの STATE.md・サブエージェントの報告・要約を証拠として再利用しない。証明コマンドを再実行する
- 失敗した検査を「無関係」と書くときは、無関係である証拠を添える

## 出典（rattle 側の対応箇所）

- `skills/rattle/SKILL.md`: The loop（検査器の exit code で完了）、`Never guess a name: copy it`、
  `Never get a pass by weakening a contract...`、`break the body on purpose and check that the build refuses it`（最後にバグを仕込む）
- `rattle/docs/THREAT_MODEL.md`: 信頼基底・保証・仮定・既知の穴の列挙
- `skills/rattle/references/large.md`: 主張確定 → 未検証ビルドで試験 → 素直な版 → 速い版
- `antt/docs/soundness-record.md` / `antt/docs/soundness-ledger.md`: 見つかった誤りを分類して残す
