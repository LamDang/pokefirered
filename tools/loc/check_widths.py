#!/usr/bin/env python3
"""Check that every visual line in a VI text file fits the dialogue box and uses
only encodable glyphs. Use this after editing a *.vi.inc / *_vi.h file.

A "visual line" is a run of text between line breaks (\\n \\p \\l) inside a
.string "..." (or _("...")). {control tokens} are stripped (their width is
variable / runtime). Width is the real per-glyph advance from the generated
FONT_NORMAL table (include/text_vi_glyph_widths.h), matching the ROM.

Budget: 208px = the 26-tile standard dialogue window (text x=0). Lines wider
than this overflow the box and wrap-corrupt the next line in-game.

Usage:  python3 tools/loc/check_widths.py <file> [<file> ...] [--budget 208]
Exit 0 only if every file is clean (no overflow, no unencodable chars).
"""
import re
import sys

BUDGET = 208
ROOT = __file__.rsplit("/tools/", 1)[0]


def load_widths():
    hdr = open(f"{ROOT}/include/text_vi_glyph_widths.h", encoding="utf-8").read()
    m = re.search(r"sFontNormalLatinGlyphWidths\[\]\s*=\s*\{([^}]*)\}", hdr)
    return [int(x) for x in m.group(1).split(",") if x.strip() != ""]


def load_char_to_byte():
    ch2b = {}
    for line in open(f"{ROOT}/charmap.txt", encoding="utf-8"):
        # single-char entries, incl. escaped ones like '\'' = B4 and '\\' = ..
        mm = re.match(r"^\s*'(\\.|[^'])'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
        if mm:
            ch = mm.group(1)
            if ch in ("\\n", "\\l", "\\p"):
                continue      # line-break controls (FE/FA/FB), not the letters n, l, p
            if ch.startswith("\\"):
                ch = ch[1:]   # unescape \' -> ' , \\ -> \
            ch2b[ch] = int(mm.group(2), 16)
    for line in open(f"{ROOT}/tools/loc/vi_glyph_layout.tsv", encoding="utf-8"):
        if line.startswith("#") or "\t" not in line:
            continue
        p = line.rstrip("\n").split("\t")
        if len(p) >= 2 and len(p[0]) == 1:
            ch2b.setdefault(p[0], int(p[1], 16))
    ch2b.setdefault(" ", 0)
    return ch2b


# Width of the {A_BUTTON}... icons (F8 xx), from sKeypadIcons in src/text.c.
KEYPAD_ICON_WIDTHS = {0x02: 16, 0x03: 16, 0x04: 24, 0x05: 24}  # L, R, START, SELECT; others 8


def load_token_widths():
    """{NAME} -> pixels, for the tokens that draw one fixed symbol. Placeholders
    such as {PLAYER} and control codes are not listed and count as 0."""
    widths = {}
    for line in open(f"{ROOT}/charmap_vi.txt", encoding="utf-8"):
        mm = re.match(r"^(\w+)\s*=\s*(F[89])\s+([0-9A-Fa-f]{2})\s*$", line.split("@")[0])
        if mm:
            code = int(mm.group(3), 16)
            if mm.group(2) == "F8":
                widths[mm.group(1)] = KEYPAD_ICON_WIDTHS.get(code, 8)
            else:
                widths[mm.group(1)] = W[0x100 + code] if 0x100 + code < len(W) else 8
    return widths


W = load_widths()
CH2B = load_char_to_byte()
TOKEN_W = load_token_widths()
TOKEN = re.compile(r"\{[^}]*\}")
BREAK = re.compile(r"\\[npl]")
# A logical string is introduced by `.string ` (asm) or `_(` (C macro), then one
# or more adjacent quoted literals that the compiler concatenates. The opener may
# be separated from its first literal by whitespace/newlines (e.g. `_(\n  "...")`),
# and a `_(...)` may span many lines of concatenated literals.
OPENER = re.compile(r'\.string[ \t]+|_\(\s*')
QUOTED = re.compile(r'"((?:[^"\\]|\\.)*)"')
WS = re.compile(r"\s*")
# JSON (items_vi.json): description field, newlines escaped as \\n (double backslash)
JSON_FIELD = re.compile(r'"description_english"\s*:\s*"((?:[^"\\]|\\.)*)"')
JSON_BREAK = re.compile(r"\\\\[npl]")


def extract_strings(raw):
    """Yield (lineno, content) for each logical string: the concatenation of the
    adjacent quoted literals following a `.string`/`_(` opener. lineno is the line
    of the opener. Handles both single-line and multi-line concatenated forms."""
    out = []
    pos = 0
    n = len(raw)
    while pos < n:
        m = OPENER.search(raw, pos)
        if not m:
            break
        lineno = raw[: m.start()].count("\n") + 1
        cur = m.end()
        parts = []
        while True:
            cur = WS.match(raw, cur).end()
            q = QUOTED.match(raw, cur)
            if not q:
                break
            parts.append(q.group(1))
            cur = q.end()
        if parts:
            out.append((lineno, "".join(parts)))
        pos = max(cur, m.end())
    return out


def line_width(seg):
    w = sum(TOKEN_W.get(t[1:-1].strip(), 0) for t in TOKEN.findall(seg))
    bad = set()
    seg = TOKEN.sub("", seg)
    for c in seg:
        b = CH2B.get(c)
        if b is None:
            bad.add(c)
            w += 8
        else:
            w += W[b] if b < len(W) else 8
    return w, bad


def vietnamese_line_mask(raw):
    """Return a set of 1-based line numbers that compile for the VIETNAMESE
    build, so we skip the English #else branches of migrated script files."""
    active = []          # stack of bool: is this branch compiled for VI?
    ok = set()
    for i, line in enumerate(raw.split("\n"), 1):
        s = line.strip()
        if s.startswith("#ifdef") or s.startswith("#ifndef") or s.startswith("#if"):
            if s.startswith("#ifdef"):
                active.append("VIETNAMESE" in s)
            elif s.startswith("#ifndef"):
                active.append("VIETNAMESE" not in s)
            else:  # #if defined(...) / #if GAME_LANGUAGE == ...
                active.append(("VIETNAMESE" in s) if ("VIETNAMESE" in s or "defined" in s or "GAME_LANGUAGE" in s) else True)
            continue
        if s == "#else":
            if active:
                active[-1] = not active[-1]
            continue
        if s.startswith("#endif"):
            if active:
                active.pop()
            continue
        if all(active):
            ok.add(i)
    return ok


def check(path, budget):
    raw = open(path, encoding="utf-8").read()
    is_json = path.endswith(".json")
    vi_lines = vietnamese_line_mask(raw) if not is_json else None
    if is_json:
        strings = [(raw[: m.start()].count("\n") + 1, m.group(1))
                   for m in JSON_FIELD.finditer(raw)]
        break_re = JSON_BREAK
    else:
        strings = extract_strings(raw)
        break_re = BREAK
    overflow = []
    badchars = set()
    for lineno, content in strings:
        if vi_lines is not None and lineno not in vi_lines:
            continue
        for seg in break_re.split(content.replace("$", "")):
            if not seg:
                continue
            w, bad = line_width(seg)
            badchars |= bad
            if w > budget:
                overflow.append((lineno, w, seg))
    return overflow, badchars


def main():
    budget = BUDGET
    args = []
    it = iter(sys.argv[1:])
    for a in it:
        if a == "--budget":
            budget = int(next(it))
        elif a.startswith("--budget="):
            budget = int(a.split("=", 1)[1])
        elif not a.startswith("--"):
            args.append(a)
    total = 0
    for path in args:
        overflow, badchars = check(path, budget)
        if overflow or badchars:
            print(f"\n{path}")
            if badchars:
                print(f"  !! UNENCODABLE chars (not in charmap_vi): {''.join(sorted(badchars))!r}")
            for lineno, w, seg in overflow:
                print(f"  L{lineno}: {w}px (>{budget})  {seg!r}")
            total += len(overflow) + (1 if badchars else 0)
    if total == 0:
        print(f"OK: all {len(args)} file(s) within {budget}px, all glyphs encodable.")
        return 0
    print(f"\nFAIL: {total} issue(s).")
    return 1


if __name__ == "__main__":
    sys.exit(main())
