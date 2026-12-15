#!/usr/bin/env python3
"""Independent re-implementation of UIBookReader::wrapText for pilot 1a.

Inputs (all local, no device access):
  * Oblivion.esm BOOK DESC subrecords for the three fixtures
  * app/src/main/assets/fonts/kingthings_regular.fnt (book body font; user5=1)
  * the "paginate:" / "wrapline" log lines captured from the device

It re-derives the greedy wrap from the .fnt advance table and compares it with
what the device logged. It deliberately does not call any C++ code: the only
shared artefacts are the raw .fnt and the raw DESC bytes.

Width model (text_renderer.cpp getTextWidth, non-Roboto branch):
    fontScale = bodyScale * (atlas.fontSize / 22) * fontSizeMultiplier
    width     = sum over codepoints of atlas.advance * fontScale
bodyScale is canvasScale * 22/fontSize and the renderer applies the global
readability multiplier (kDefaultFontSizeMultiplier = 1.15, pinned by the book),
so fontScale = canvasScale * 1.15 (1.4375 on the 1920x1200 device, menuScale =
min(1920/1280, 1200/960)). The .fnt advances are design-canvas pixels. A
codepoint with no glyph record advances 0 in the book (bookStrictGlyphs_,
0x577120 returns record+0x24 == 0). CJK codepoints still use the bundled CJK
face, whose metrics the oracle does not model.

Usage:
  python3 oracle_wrap.py <logcat.txt> [...] [--space PX]

Reproduction notes:
  * The space (cp=32) advance is the .fnt record's f12, moved into +0x24 by
    the engine's font loader (0x574784..0x5747A1): 8.0 for tahoma. Logs
    captured before that change used 0.35*fontSize = 7.7 and fail the width
    check by ~0.5 px with the default; pass --space 7.7 to reproduce them.
    Row boundaries still match for those logs.
  * The three fixtures 0x8DC4A / 0x6B5C0 / 0x6B5D3 are hard-coded. A log
    without all three prints "MISSING log block" and floors failures at 3,
    so RESULT failures=0 is only reachable with a log that contains them.
  * Agreement is implementation-vs-oracle: this script re-implements the port
    model, so it does not by itself prove agreement with the original engine.
"""

import argparse
import re
import struct
import sys

ESM = "/mnt/c/Program Files (x86)/Steam/steamapps/common/Oblivion/Data/Oblivion.esm"
FNT = "/mnt/c/Users/hiroki.kogarumai/Oblivion_Android/app/src/main/assets/fonts/kingthings_regular.fnt"

BODY_SCALE = 1.25 * (22.0 / 28.0)   # cancels (fontSize/22) => fontScale == canvasScale
WANT = [0x0008DC4A, 0x0006B5C0, 0x0006B5D3]


def read_books(path, want):
    raw = open(path, "rb").read()
    out = {}
    i, n = 0, len(raw)
    while i + 20 <= n:
        tag = raw[i:i + 4]
        size = struct.unpack_from("<I", raw, i + 4)[0]
        if tag == b"GRUP" and raw[i + 8:i + 12] == b"BOOK":
            sub = raw[i + 20:i + size]
            j = 0
            while j + 20 <= len(sub):
                tt = sub[j:j + 4]
                ss = struct.unpack_from("<I", sub, j + 4)[0]
                fid = struct.unpack_from("<I", sub, j + 12)[0]
                if tt == b"BOOK" and fid in want:
                    d = sub[j + 20:j + 20 + ss]
                    k = 0
                    subs = {}
                    while k + 6 <= len(d):
                        st = d[k:k + 4]
                        sz = struct.unpack_from("<H", d, k + 4)[0]
                        subs.setdefault(st, d[k + 6:k + 6 + sz])
                        k += 6 + sz
                    out[fid] = subs.get(b"DESC", b"")
                j += 20 + ss
            break
        i += 20 + size
    return out


def read_book_flags(path, want):
    """BOOK DATA byte 0 of the wanted BOOK records -> {formid: flags}."""
    raw = open(path, "rb").read()
    out = {}
    i, n = 0, len(raw)
    while i + 20 <= n:
        tag = raw[i:i + 4]
        size = struct.unpack_from("<I", raw, i + 4)[0]
        if tag == b"GRUP" and raw[i + 8:i + 12] == b"BOOK":
            sub = raw[i + 20:i + size]
            j = 0
            while j + 20 <= len(sub):
                tt = sub[j:j + 4]
                ss = struct.unpack_from("<I", sub, j + 4)[0]
                fid = struct.unpack_from("<I", sub, j + 12)[0]
                if tt == b"BOOK" and fid in want:
                    d = sub[j + 20:j + 20 + ss]
                    k = 0
                    while k + 6 <= len(d):
                        st = d[k:k + 4]
                        sz = struct.unpack_from("<H", d, k + 4)[0]
                        if st == b"DATA" and sz >= 1:
                            out[fid] = d[k + 6]
                            break
                        k += 6 + sz
                j += 20 + ss
            break
        i += 20 + size
    return out


def strip_markup(b, scroll=False):
    """Mirror of stripMarkup(): drop raw CR/LF, drop <...>, expand book tags.

    Raw CR/LF are dropped because the glyph record for 0x0A/0x0D has +0x24 == 0
    (0x57715c takes the zero branch), so they are invisible, not breaks.
    0x577c10 compares tag names: BR +1, P +2, DIV +1.

    HR depends on BOOK DATA flags & 0x01 (scroll):
      book   (finite wraplimit): 0x57881d sets the forced page break flag and
             clears pending breaks -> discard trailing breaks, emit one break.
      scroll (wraplimit INT_MAX): 0x578813 adds 2 to the pending break count
             (same as <p>, 0x5787eb) and no page break is set.
    """
    s = b.split(b"\0")[0].decode("cp1252")
    out = []
    i = 0
    while i < len(s):
        if s[i] == "\r" or s[i] == "\n":
            i += 1
            continue
        if s[i] != "<":
            out.append(s[i])
            i += 1
            continue
        close = s.find(">", i)
        if close < 0:
            out.append(s[i:])
            break
        body = s[i + 1:close]
        parts = body.split(None, 1)
        name = parts[0].lower() if parts else ""
        # 0x577c10: BR = +1 line, P = +2 lines, DIV = +1 line, HR clears the
        # pending breaks (finite wrap width). The name keeps a leading '/', so
        # closing tags do not match.
        if name in ("br", "div"):
            out.append("\n")
        elif name == "p":
            # Two separate elements: a following <hr> clears trailing "\n"
            # entries one by one, which only works if they are separate.
            out.append("\n")
            out.append("\n")
        elif name == "hr":
            if scroll:
                # 0x578807..0x578818: wraplimit == INT_MAX -> add 2 breaks,
                # identical to <p> (0x5787eb). Keeping them as separate entries
                # preserves the rule that a following <hr> pops trailing "\n".
                out.append("\n")
                out.append("\n")
            else:
                # 0x57881d..0x578826: forced page break; discard pending breaks,
                # then start a new line (the app uses a \x01 sentinel; here a
                # hard "\n" is equivalent for the line-break comparison).
                while out and out[-1] == "\n":
                    out.pop()
                out.append("\n")
        elif name == "img":
            # #271: the image is an indivisible run. The token matches
            # book_image_token.h (\x02 + 4 lowercase hex width + \x03); the
            # width comes from the tag attributes (vanilla has width/height on
            # every IMG). Height is not modelled: v904 rules acc + 0, so the
            # image never advances the page height.
            m = re.search(r'width\s*=\s*"?(\d+)', body, re.I)
            w = int(m.group(1)) if m else 200
            if w > 0xFFFF:
                w = 0xFFFF
            out.append("\x02" + "%04x" % w + "\x03")
        i = close + 1
    return "".join(out).rstrip("\n")


def load_advances(path):
    """Advance per codepoint: round(record+0x24 + +0x2C + +0x30).

    Records start at 296 (file is 296 + 256*56), indexed by codepoint.
    """
    buf = open(path, "rb").read()
    font_size = struct.unpack_from("<f", buf, 0)[0]
    adv = {}
    space_adv = None
    for cp in range(256):
        off = 296 + cp * 56
        if off + 56 > len(buf):
            break
        f = struct.unpack_from("<14f", buf, off)
        # The engine's font loader moves the space record's +0x30 into +0x24
        # (0x574784..0x5747a1), so that is the space advance.
        if cp == 32:
            space_adv = f[12]
        if f[1] == 0.0 and f[2] == 0.0 and f[3] == 0.0 and f[9] == 0.0:
            continue
        adv[cp] = f[9] + f[11] + f[12]   # ink width + both side bearings
    adv[32] = space_adv if (space_adv and space_adv > 0.0) else font_size * 0.35
    return font_size, adv


def line_width(text, font_size, adv, mult):
    fscale = BODY_SCALE * (font_size / 22.0) * mult
    return sum(adv[ord(c)] * fscale for c in text)


def wrap(text, max_width, font_size, adv, mult):
    cps = list(text)
    count = len(cps)
    fscale = BODY_SCALE * (font_size / 22.0) * mult
    lines = []
    start = 0
    while start < count:
        i = start
        last_space = -1
        x = 0.0
        while i < count:
            ch = cps[i]
            if ch == "\n":
                break
            if ch == "\x02" and i + 5 < count and cps[i + 5] == "\x03":
                # #271: an image is one indivisible "word" of its reserved
                # width. Like any word it breaks only when it does not fit
                # (0x5772cd..0x5772d7 compares before adding); small images
                # share the line. `i > start` keeps an over-wide image on an
                # empty line from breaking forever.
                # The reserved width is design px scaled by canvasScale (the
                # page scale), not by the text multiplier: canvasScale =
                # fscale / mult (1.25 on 1920x1200).
                a = int("".join(cps[i + 1:i + 5]), 16) * (fscale / mult)
                if x + a > max_width and i > start:
                    break
                x += a
                i += 6
                continue
            cp = ord(ch)
            a = adv.get(cp, 0) * fscale
            if x + a > max_width and i > start:
                break
            x += a
            if ch == " ":
                last_space = i
            i += 1
        if i >= count:
            lines.append((start, count))
            start = count
        elif cps[i] == "\n":
            lines.append((start, i))
            start = i + 1
        elif last_space >= 0 and last_space > start:
            lines.append((start, last_space))
            start = last_space + 1
        else:
            lines.append((start, i))
            start = i
    return lines or [(0, 0)]


def parse_log(paths):
    """-> {formid: {"bodyChars", "bodyWidth", "rows": [(idx,s,e,w)]}}"""
    books = {}
    cur = None
    for path in paths:
        for line in open(path, errors="ignore"):
            if "paginate: bodyChars=" in line:
                body = line.split("paginate: bodyChars=")[1]
                cur = {
                    "bodyChars": int(body.split()[0]),
                    "bodyWidth": float(body.split("bodyWidth=")[1].split()[0]),
                    "rows": [],
                }
                # Optional fields (older logs lack them): canvas scale and pages.
                if "canvasScale=" in body:
                    try:
                        cur["canvasScale"] = float(
                            body.split("canvasScale=")[1].split()[0])
                    except (ValueError, IndexError):
                        pass
                if "pages=" in body:
                    try:
                        cur["pages"] = int(body.split("pages=")[1].split()[0])
                    except (ValueError, IndexError):
                        pass
            elif "wrapline\t" in line and cur is not None:
                idx, s, e, w = line.split("wrapline\t")[1].split("\t")
                cur["rows"].append((int(idx), int(s), int(e), float(w)))
            elif "Book opened: 0x" in line and cur is not None:
                fid = int(line.split("Book opened: 0x")[1][:8], 16)
                books[fid] = cur
                cur = None
    return books


def space_px(text):
    """argparse type for --space: a finite advance in px, 0..100 inclusive.

    A bad value must fail loudly: falling back to the .fnt default on a typo
    would silently compare with the wrong model and look like a pass.
    """
    try:
        value = float(text)
    except ValueError:
        raise argparse.ArgumentTypeError(f"not a number: {text!r}")
    if not (0.0 <= value <= 100.0):
        raise argparse.ArgumentTypeError(f"out of range 0..100 px: {value}")
    return value


def main():
    ap = argparse.ArgumentParser(
        description="Re-derive UIBookReader::wrapText and compare with device logs.",
        epilog=(
            "Reproduction notes: logs captured before the f12 space-advance "
            "change (space = 0.35*fontSize = 7.7 for tahoma) fail width by "
            "~0.5 px at the default; pass --space 7.7 for them (boundaries "
            "still match). A log without the three fixtures "
            "(0x8DC4A/0x6B5C0/0x6B5D3) reports MISSING log block and floors "
            "failures at 3. Agreement is implementation-vs-oracle, not "
            "original-vs-port."
        ),
        formatter_class=argparse.RawDescriptionHelpFormatter,
    )
    ap.add_argument("logs", nargs="+", help="logcat dump(s) with paginate/wrapline lines")
    ap.add_argument("--space", type=space_px, default=None,
                    help="override the space advance in px, 0..100 (default: the .fnt f12, 8.0 for tahoma)")
    args = ap.parse_args()

    font_size, adv = load_advances(FNT)
    if args.space is not None:
        adv[32] = args.space
        print(f"space override = {args.space:.3f}")
    print(f".fnt fontSize={font_size:.3f} glyphs={len(adv)}")

    descs = read_books(ESM, set(WANT))
    logs = parse_log(args.logs)
    print(f"books with a log block: {[hex(k) for k in logs]}")

    fails = 0
    mult = None
    for fid in WANT:
        if fid not in logs:
            print(f"\n=== 0x{fid:08X} MISSING log block")
            fails += 1
            continue
        text = strip_markup(descs[fid])
        got = logs[fid]
        maxw = got["bodyWidth"]
        # fit the runtime fontSizeMultiplier from the first fully-covered row
        first = next((r for r in got["rows"]
                      if all(ord(c) in adv for c in text[r[1]:r[2]]) and r[2] > r[1]), None)
        if first and mult is None:
            base = line_width(text[first[1]:first[2]], font_size, adv, 1.0)
            mult = first[3] / base
        use_mult = mult if mult else 1.0

        exp = wrap(text, maxw, font_size, adv, use_mult)
        print(f"\n=== 0x{fid:08X} DESC={len(descs[fid])}B bodyChars oracle={len(text)} "
              f"device={got['bodyChars']} maxWidth={maxw:.2f}")
        if len(text) != got["bodyChars"]:
            print("  FAIL bodyChars")
            fails += 1
        if len(exp) != len(got["rows"]):
            print(f"  FAIL line count oracle={len(exp)} device={len(got['rows'])}")
            fails += 1
        for k, (_, ds, de, dw) in enumerate(got["rows"]):
            os_, oe = exp[k] if k < len(exp) else (-1, -1)
            seg = text[ds:de]
            covered = all(ord(c) in adv for c in seg)
            ow = line_width(seg, font_size, adv, use_mult) if covered else None
            breaks_ok = (ds, de) == (os_, oe)
            width_ok = (ow is None) or abs(ow - dw) < 0.02
            over = covered and ow > maxw + 1e-3
            ok = breaks_ok and width_ok and not over
            if not ok:
                fails += 1
            note = "" if covered else " (cp not in .fnt -> CJK path, width not compared)"
            print(f"  line {k}: oracle[{os_},{oe}) dev[{ds},{de}) "
                  f"width={'--' if ow is None else f'{ow:.2f}'} dev {dw:.2f} "
                  f"{'ok' if ok else 'FAIL'}{note}")
        # maximality: the codepoint that starts the next row must not have fit
        for k, (_, ds, de, dw) in enumerate(got["rows"][:-1]):
            if de >= len(text) or text[de] in ("\n", " "):
                continue
            seg = text[ds:de]
            if not all(ord(c) in adv for c in seg):
                continue
            nxt = line_width(seg, font_size, adv, use_mult) + \
                adv.get(ord(text[de]), 0) * BODY_SCALE * (font_size / 22.0) * use_mult
            if nxt <= maxw + 1e-3:
                print(f"  FAIL maximality line {k}: next cp fits ({nxt:.2f} <= {maxw:.2f})")
                fails += 1

    print(f"\nfitted fontSizeMultiplier={mult}")
    print(f"RESULT failures={fails}")
    return 1 if fails else 0


if __name__ == "__main__":
    sys.exit(main())
