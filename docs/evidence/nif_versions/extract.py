#!/usr/bin/env python3
"""Phase D: mechanical version/since/until extraction from nif.xml.

Writes docs/agent/nif_versions.md. No interpretation: every row carries the
nif.xml line number; the packed column is the mechanical major<<24|minor<<16|
build<<8|patch conversion used by the readers.
"""
import collections
import os
import re

NIF_XML = "/mnt/d/re/nifxml/nif.xml"
OUT = os.path.join(os.path.dirname(os.path.abspath(__file__)),
                   "..", "..", "agent", "nif_versions.md")


def packed(num):
    parts = [int(p) for p in num.split(".") if p.isdigit()]
    parts += [0] * (4 - len(parts))
    return "0x%08X" % ((parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8) | parts[3])


def main():
    lines = open(NIF_XML, encoding="utf-8", errors="replace").read().split("\n")
    versions = []
    version_re = re.compile(r"<version\s+([^>]*)>")
    attr_re = re.compile(r'(\w+)="([^"]*)"')
    for lineno, line in enumerate(lines, 1):
        m = version_re.search(line)
        if not m:
            continue
        attrs = dict(attr_re.findall(m.group(1)))
        game = re.sub(r"<[^>]+>", "", line.split(">", 1)[1]).strip() if ">" in line else ""
        versions.append({
            "line": lineno,
            "id": attrs.get("id", ""),
            "num": attrs.get("num", ""),
            "user": attrs.get("user", ""),
            "ext": attrs.get("ext", ""),
            "games": game,
        })

    since = collections.defaultdict(list)
    until = collections.defaultdict(list)
    tag_re = re.compile(r"<(\w+)")
    for lineno, line in enumerate(lines, 1):
        tag = ""
        for m in tag_re.finditer(line):
            tag = m.group(1)
        name = re.search(r'name="([^"]*)"', line)
        label = f"{tag}({name.group(1)})" if name else tag
        for attr, bucket in (("since", since), ("until", until)):
            m = re.search(attr + r'="([0-9.]+)"', line)
            if m:
                bucket[m.group(1)].append((label, lineno))

    declared = {v["num"] for v in versions}
    band = {"10.0.1.0", "10.0.1.2", "10.0.1.3", "10.0.1.4", "10.0.1.8",
            "10.1.0.0", "10.1.0.1", "10.2.0.0", "20.0.0.0", "20.0.0.1",
            "20.0.0.2", "20.0.0.3", "20.0.0.4", "20.0.0.5"}

    out = []
    out.append("# nif.xml 版表（機械抽出）")
    out.append("")
    out.append(f"source: `{NIF_XML}`（行番号はこのファイル）")
    out.append("")
    out.append("## 宣言された version（出現順）")
    out.append("")
    out.append("```text")
    out.append("line   id                  num         user   ext        packed      since until games")
    for v in versions:
        out.append(
            f"{v['line']:>5}  {v['id']:<19} {v['num']:<11} {v['user']:<6} {v['ext']:<10} "
            f"{packed(v['num'])}  {len(since.get(v['num'], [])):>5} {len(until.get(v['num'], [])):>5} {v['games'][:40]}"
        )
    out.append("```")
    out.append("")
    out.append("## since / until の値（宣言の有無つき）")
    out.append("")
    out.append("```text")
    out.append("value        declared  since  until")
    for value in sorted(set(since) | set(until), key=lambda s: [int(p) for p in s.split(".")]):
        out.append(f"{value:<12} {'yes' if value in declared else 'NO ':8} "
                   f"{len(since.get(value, [])):>5} {len(until.get(value, [])):>6}")
    out.append("```")
    out.append("")
    out.append("## Oblivion 周辺（10.x / 20.0.0.x）の since / until 要素")
    out.append("")
    for value in sorted(band, key=lambda s: [int(p) for p in s.split(".")]):
        items = since.get(value, []) + [("~" + t, l) for t, l in until.get(value, [])]
        if not items:
            continue
        out.append(f"### {value} ({packed(value)})")
        out.append("")
        out.append("```text")
        for tag, lineno in items[:12]:
            out.append(f"line {lineno:>5}  {tag}")
        if len(items) > 12:
            out.append(f"... {len(items) - 12} more")
        out.append("```")
        out.append("")

    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, "w", encoding="utf-8") as f:
        f.write("\n".join(out) + "\n")
    print("versions:", len(versions), "since values:", len(since), "until values:", len(until))
    print("wrote", os.path.abspath(OUT))


if __name__ == "__main__":
    main()
