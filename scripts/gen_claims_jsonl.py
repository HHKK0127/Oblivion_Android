#!/usr/bin/env python3
"""gen_claims_jsonl.py — tmp/re/*.md の front-matter から解析主張の JSONL 索引を作る。

原文（tmp/re/v*.md）は不変の正本。本スクリプトは原文から **派生索引** を生成するだけで、
原文を書き換えない。生成物（既定 knowledge/re/claims.jsonl）は手で編集しない。

スキーマ（1 行 = 1 JSON = 1 主張。詳細は knowledge/README.md）:
  id / source_file / source_line / source_kind / status / statement /
  targets / certainty / kind / title / tickets / created

  - source_kind = "claims_array": front-matter の `claims:` 配列の 1 要素 = 1 レコード。
      statement = 要素の `text`、status = 要素の `status`（無ければファイルの `status`）、
      targets = [要素の `target`]、source_line = その要素 `- {...}` の行番号。
  - source_kind = "claim_scalar": `claims:` を持たない旧ファイルを 1 レコードに集約。
      statement = ファイルの `claim`、targets = ファイルの `targets`（カンマ区切り）、
      source_line = `claim:` の行番号。
  - certainty = ファイル front-matter の `status`（confirmed / hypothesis / refuted）。
  - kind / title / created / tickets = ファイル front-matter の同名キー（tickets は無ければ []）。

注意: tmp/re の front-matter は厳密な YAML ではない（`claim:` の値に `: ` を含むため
yaml.safe_load が落ちる）。そこで front-matter は行単位で手動パースし、`claims:` の要素だけを
`- { ... }` から正規表現で取り出す（値の 16 進表記を保つため YAML の int 変換を避ける）。

使い方:
  python3 scripts/gen_claims_jsonl.py            # knowledge/re/claims.jsonl を書く
  python3 scripts/gen_claims_jsonl.py --check     # 生成物が最新か検査（差分で exit 1）
  python3 scripts/gen_claims_jsonl.py --out PATH  # 出力先を変える
"""
from __future__ import annotations

import argparse
import glob
import json
import os
import re
import sys

REPO = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
RE_DIR = os.path.join(REPO, "tmp", "re")
DEFAULT_OUT = os.path.join(REPO, "knowledge", "re", "claims.jsonl")

KEY_RE = re.compile(r"^([A-Za-z_][A-Za-z0-9_-]*):\s?(.*)$")
ELEM_RE = re.compile(r"^\s*-\s*\{(.*)\}\s*$")
STATUS_VALUES = ("confirmed", "hypothesis", "refuted")


def read_front_matter(path):
    """(key->value の dict, claims 要素の (line, raw_body) の list, 全行) を返す。

    front-matter = 先頭から最初の空行までの連続した `key: value` / 継続行。
    先頭行が `key:` でなければ front-matter 無しとみなす。
    """
    with open(path, encoding="utf-8", errors="replace") as fh:
        raw = fh.read().split("\n")
    scalars = {}
    elements = []
    started = False
    for i, line in enumerate(raw, start=1):
        if line.strip() == "":
            if started:
                break
            else:
                continue
        m = KEY_RE.match(line)
        if m:
            started = True
            scalars[m.group(1)] = m.group(2)
            continue
        e = ELEM_RE.match(line)
        if e and started:
            elements.append((i, e.group(1)))
            continue
        if started:
            # 継続行（前の値の折返し等）は原文のまま捨てる（事実を足さない）。
            continue
        # 先頭が key: でない → front-matter ではない。
        return {}, [], raw
    return scalars, elements, raw


def parse_element(body):
    """`- {target: X, status: Y, text: "..."}` の本体を (target, status, text) にする。"""
    target = ""
    status = ""
    text = ""
    m = re.match(r"\s*target:\s*(.*?)\s*,\s*status:", body)
    if m:
        target = m.group(1).strip()
    m = re.search(r"status:\s*([A-Za-z_]+)\s*,\s*text:", body)
    if m:
        status = m.group(1)
    m = re.search(r'text:\s*"(.*)"\s*$', body)
    if m:
        text = m.group(1).replace('\\"', '"').replace("\\\\", "\\")
    return target, status, text


def split_targets(value):
    if not value:
        return []
    return [t.strip() for t in value.split(",") if t.strip() and t.strip().lower() != "none"]


def records_for_file(path):
    scalars, elements, _ = read_front_matter(path)
    if not scalars:
        return []
    rel = os.path.relpath(path, REPO).replace(os.sep, "/")
    file_id = scalars.get("id") or os.path.splitext(os.path.basename(path))[0]
    file_status = scalars.get("status", "")
    common = {
        "source_file": rel,
        "certainty": file_status,
        "kind": scalars.get("kind", ""),
        "title": scalars.get("title", ""),
        "tickets": [],
        "created": scalars.get("created", ""),
    }
    out = []
    if elements:
        for n, (line, body) in enumerate(elements, start=1):
            target, status, text = parse_element(body)
            out.append({
                "id": f"{file_id}#{n}",
                "source_file": common["source_file"],
                "source_line": line,
                "source_kind": "claims_array",
                "status": status if status in STATUS_VALUES else file_status,
                "statement": text,
                "targets": [target] if target and target != "-" else [],
                "certainty": common["certainty"],
                "kind": common["kind"],
                "title": common["title"],
                "tickets": list(common["tickets"]),
                "created": common["created"],
            })
        return out
    claim = scalars.get("claim")
    if isinstance(claim, str) and claim:
        claim_line = next(
            (i for i, l in enumerate(open(path, encoding="utf-8", errors="replace").read().split("\n"), 1)
             if l.startswith("claim:")), 0)
        out.append({
            "id": file_id,
            "source_file": common["source_file"],
            "source_line": claim_line,
            "source_kind": "claim_scalar",
            "status": file_status,
            "statement": claim,
            "targets": split_targets(scalars.get("targets", "")),
            "certainty": common["certainty"],
            "kind": common["kind"],
            "title": common["title"],
            "tickets": list(common["tickets"]),
            "created": common["created"],
        })
    return out


KEY_ORDER = ["id", "source_file", "source_line", "source_kind", "status", "statement",
             "targets", "certainty", "kind", "title", "tickets", "created"]


def build_lines():
    files = sorted(glob.glob(os.path.join(RE_DIR, "*.md")))
    records = []
    for path in files:
        records.extend(records_for_file(path))
    records.sort(key=lambda r: (r["source_file"], r["source_line"], r["id"]))
    lines = []
    for r in records:
        ordered = {k: r[k] for k in KEY_ORDER}
        lines.append(json.dumps(ordered, ensure_ascii=False))
    return lines


def main() -> int:
    ap = argparse.ArgumentParser(description="tmp/re front-matter -> claims JSONL")
    ap.add_argument("--check", action="store_true", help="生成物が最新か検査（差分で exit 1）")
    ap.add_argument("--out", default=DEFAULT_OUT, help="出力先（既定 knowledge/re/claims.jsonl）")
    args = ap.parse_args()

    lines = build_lines()
    payload = "".join(line + "\n" for line in lines)

    if args.check:
        if not os.path.exists(args.out):
            print(f"::error:: {args.out} がありません（gen_claims_jsonl.py を実行して生成）")
            return 1
        with open(args.out, encoding="utf-8") as fh:
            current = fh.read()
        if current != payload:
            print(f"::error:: {args.out} が最新ではありません（gen_claims_jsonl.py を再実行）")
            return 1
        print(f"claims JSONL up to date: {args.out} ({len(lines)} records)")
        return 0

    os.makedirs(os.path.dirname(args.out) or ".", exist_ok=True)
    with open(args.out, "w", encoding="utf-8", newline="\n") as fh:
        fh.write(payload)
    print(f"wrote {args.out} ({len(lines)} records)")
    return 0


if __name__ == "__main__":
    sys.exit(main())
