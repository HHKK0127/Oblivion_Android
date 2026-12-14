#!/usr/bin/env python3
"""Compare device `wrapline` rows against oracle_wrap.py for every book in a log.

Replaces the throw-away /tmp/compare_scale.py (lost in a WSL restart on
2026-12-14). Kept next to oracle_wrap.py so it is committed with the model.

Usage:
  python3 compare_wraplines.py <logcat.txt> [--esm PATH] [--fnt PATH] [--max-report N]

Output (one line summary + the first mismatches):
  books=<n> failures=<n> bodyChars_mismatch=<n> linecount_mismatch=<n>
  row_mismatch=<n> width_mismatch=<n>

Exit code 1 when failures > 0. A negative control must corrupt the INPUT log
(one wrapline start +1), not this script.
"""
import argparse
import importlib.util
import os
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
DEFAULT_ESM = ("/mnt/d/re/Oblivion.esm"
               if os.path.exists("/mnt/d/re/Oblivion.esm")
               else "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm")
DEFAULT_FNT = os.path.join(HERE, "../../../app/src/main/assets/fonts/kingthings_regular.fnt")


def load_oracle(path):
    spec = importlib.util.spec_from_file_location("oracle_wrap", path)
    mod = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(mod)
    return mod


def main():
    ap = argparse.ArgumentParser(description=__doc__,
                                 formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("log", help="logcat dump with paginate/wrapline lines")
    ap.add_argument("--esm", default=DEFAULT_ESM)
    ap.add_argument("--fnt", default=DEFAULT_FNT)
    ap.add_argument("--max-report", type=int, default=5)
    # The book pins the global readability multiplier (1.15); fontScale is
    # canvasScale * 1.15 = 1.4375 on 1920x1200. Fitting it per book from a
    # logged width introduces a ~1e-4 error that drifts over a long line.
    ap.add_argument("--mult", type=float, default=1.15)
    # Books whose DESC contains <IMG> use the #271 model (token width, own
    # line, acc + 0). A log captured before that model cannot be compared:
    # count them as provisional and skip unless --include-provisional.
    ap.add_argument("--include-provisional", action="store_true")
    args = ap.parse_args()

    ow = load_oracle(os.path.join(HERE, "oracle_wrap.py"))
    ow.ESM = args.esm
    ow.FNT = args.fnt
    font_size, adv = ow.load_advances(args.fnt)

    logs = ow.parse_log([args.log])
    if not logs:
        print("no books with a log block")
        return 1

    descs = ow.read_books(ow.ESM, set(logs.keys()))

    books = 0
    provisional = 0
    failures = 0
    body_bad = line_bad = row_bad = width_bad = 0
    report = []

    for fid in sorted(logs):
        got = logs[fid]
        raw = descs.get(fid)
        if raw is None:
            failures += 1
            report.append(f"0x{fid:08X} missing DESC")
            continue
        text = ow.strip_markup(raw)
        maxw = got["bodyWidth"]

        if "\x02" in text:
            provisional += 1
            if not args.include_provisional:
                continue

        books += 1

        if len(text) != got["bodyChars"]:
            body_bad += 1
            failures += 1
            report.append(f"0x{fid:08X} bodyChars oracle={len(text)} dev={got['bodyChars']}")

        use_mult = args.mult

        exp = ow.wrap(text, maxw, font_size, adv, use_mult)
        if len(exp) != len(got["rows"]):
            line_bad += 1
            failures += 1
            report.append(f"0x{fid:08X} line count oracle={len(exp)} dev={len(got['rows'])}")

        bad_rows = 0
        bad_width = 0
        for k, (_, ds, de, dw) in enumerate(got["rows"]):
            if k >= len(exp):
                break
            os_, oe = exp[k]
            if (ds, de) != (os_, oe):
                bad_rows += 1
                if len(report) < args.max_report:
                    report.append(f"0x{fid:08X} line {k} oracle[{os_},{oe}) dev[{ds},{de})")
            seg = text[ds:de]
            if all(ord(c) in adv for c in seg):
                ow_w = ow.line_width(seg, font_size, adv, use_mult)
                if abs(ow_w - dw) >= 0.02:
                    bad_width += 1
                    if len(report) < args.max_report:
                        report.append(f"0x{fid:08X} line {k} width oracle={ow_w:.2f} dev={dw:.2f}")
        if bad_rows:
            row_bad += 1
            failures += 1
        if bad_width:
            width_bad += 1
            failures += 1

    for line in report:
        print(line)
    print(f"books={books} failures={failures} provisional={provisional} "
          f"bodyChars_mismatch={body_bad} "
          f"linecount_mismatch={line_bad} row_mismatch={row_bad} width_mismatch={width_bad}")
    return 1 if failures else 0


if __name__ == "__main__":
    sys.exit(main())
