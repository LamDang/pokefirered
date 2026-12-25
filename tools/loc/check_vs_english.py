#!/usr/bin/env python3
"""Flag Vietnamese UI strings that are WIDER (or taller) than their English
originals. The game's menu windows already fit the English label, so a VI label
no wider than the English one (and with no more lines) will fit the same window —
a self-calibrating budget that needs no per-window width.

Compares each gText_* symbol defined in the VI file against the same symbol in
the English #else branch of strings.c, measuring VI text with the Vietnamese
glyph widths and English text with the native English glyph widths.

Usage:  python3 tools/loc/check_vs_english.py [vi_file] [en_file]
Defaults: src/strings_vi.h  vs  src/strings.c
Exit 0 if every VI label fits within its English counterpart.
"""
import re
import sys

ROOT = __file__.rsplit("/tools/", 1)[0]
TOKEN = re.compile(r"\{[^}]*\}")
BREAK = re.compile(r"\\[npl]")
DEF = re.compile(r'\b(gText_\w+)\[\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')


def parse_widths(text, name):
    m = re.search(name + r"\[\]\s*=\s*\{([^}]*)\}", text)
    return [int(x) for x in m.group(1).split(",") if x.strip() != ""]


def char_map(extra_layout=False):
    out = {}
    for line in open(f"{ROOT}/charmap.txt", encoding="utf-8"):
        mm = re.match(r"^\s*'(\\.|[^'])'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
        if mm:
            c = mm.group(1)
            c = c[1:] if c.startswith("\\") else c
            out[c] = int(mm.group(2), 16)
    if extra_layout:
        for line in open(f"{ROOT}/tools/loc/vi_glyph_layout.tsv", encoding="utf-8"):
            if line.startswith("#") or "\t" not in line:
                continue
            p = line.rstrip("\n").split("\t")
            if len(p) >= 2 and len(p[0]) == 1:
                out.setdefault(p[0], int(p[1], 16))
    out.setdefault(" ", 0)
    return out


# English glyph widths from text.c (#else branch), VI from the generated header
EN_W = parse_widths(open(f"{ROOT}/src/text.c", encoding="utf-8").read(), "sFontNormalLatinGlyphWidths")
VI_W = parse_widths(open(f"{ROOT}/include/text_vi_glyph_widths.h", encoding="utf-8").read(), "sFontNormalLatinGlyphWidths")
EN_C = char_map(False)
VI_C = char_map(True)


def lines_of(s):
    return [seg for seg in BREAK.split(TOKEN.sub("", s).replace("$", "")) if seg != ""]


def width(seg, cmap, wtab):
    return sum(wtab[cmap[c]] if c in cmap and cmap[c] < len(wtab) else 8 for c in seg)


def parse_defs(path):
    return {m.group(1): m.group(2) for m in DEF.finditer(open(path, encoding="utf-8").read())}


def main():
    args = [a for a in sys.argv[1:] if not a.startswith("--")]
    margin = 0
    max_en = 10000   # only flag labels whose English fits within this px (menu labels)
    for a in sys.argv[1:]:
        if a.startswith("--margin="):
            margin = int(a.split("=", 1)[1])
        if a.startswith("--max-en="):
            max_en = int(a.split("=", 1)[1])
    vi_file = args[0] if len(args) > 0 else f"{ROOT}/src/strings_vi.h"
    en_file = args[1] if len(args) > 1 else f"{ROOT}/src/strings.c"
    vi = parse_defs(vi_file)
    en = parse_defs(en_file)
    issues = []
    def has_cjk(s):
        return any("぀" <= c <= "ヿ" or "一" <= c <= "鿿" for c in s)

    for sym, vtext in vi.items():
        if sym not in en:
            continue
        if has_cjk(vtext):          # leftover Japanese — not a VI translation
            continue
        if vtext == en[sym]:        # kept English (proper noun / untranslated)
            continue
        # layout-managed (CLEAR_TO fixes a column) or message-box (PAUSE_UNTIL_PRESS,
        # \p) strings aren't tight menu labels — width-vs-English doesn't apply
        if "CLEAR_TO" in vtext or "PAUSE_UNTIL_PRESS" in vtext or "\\p" in vtext:
            continue
        vlines, elines = lines_of(vtext), lines_of(en[sym])
        vmax = max((width(l, VI_C, VI_W) for l in vlines), default=0)
        emax = max((width(l, EN_C, EN_W) for l in elines), default=0)
        if emax > max_en:           # a full-box sentence, not a tight menu label
            continue
        if vmax > emax + margin or len(vlines) > len(elines):
            issues.append((sym, vmax, emax, len(vlines), len(elines), vtext))
    issues.sort(key=lambda x: x[1] - x[2], reverse=True)
    for sym, vmax, emax, vl, el, vtext in issues:
        tag = []
        if vmax > emax:
            tag.append(f"width {vmax}>{emax}px")
        if vl > el:
            tag.append(f"lines {vl}>{el}")
        print(f"  {sym}: {', '.join(tag)}  {vtext!r}")
    print(f"\n{len(issues)} VI label(s) exceed their English original "
          f"(of {sum(1 for s in vi if s in en)} compared).")
    return 1 if issues else 0


if __name__ == "__main__":
    sys.exit(main())
