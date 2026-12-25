#!/usr/bin/env python3
"""Fix mangled string-literal quotes in VI text files.

Problem introduced earlier: some `_(...)` literals used CURLY quotes as the
outer string delimiters (`_(“...”)`) and ESCAPED curly quotes for interior
content quotes (`\\”`). C requires straight `"` delimiters; interior content
quotes must be unescaped curly `“ ”` (mapped to B1/B2 in charmap_vi).

This script, per line:
  1. `_(“`            -> `_("`         (opening delimiter)
  2. last `”)`        -> `")`          (closing delimiter)
  3. `\\”`/`\\“`       -> `”`/`“`       (unescape interior content quotes)
Then a few explicit open/close DIRECTION fixes (a content open-quote that
ended up as a close-quote `”` where it should be `“`).
"""
import sys

DIRECTION_FIXES = [
    ("”OK”", "“OK”"),
    ("”Không…”", "“Không…”"),
    ("\\p”{DYNAMIC 4}", "\\p“{DYNAMIC 4}"),
    ("\\n”0.”", "\\n“0.”"),
]


def fix_line(line):
    if "_(“" not in line:
        return line
    line = line.replace("_(“", '_("', 1)
    idx = line.rfind("”)")
    if idx != -1:
        line = line[:idx] + '")' + line[idx + len("”)"):]
    line = line.replace("\\”", "”").replace("\\“", "“")
    return line


def process(path):
    lines = open(path, encoding="utf-8").read().split("\n")
    changed = 0
    for i, ln in enumerate(lines):
        new = fix_line(ln)
        if new != ln:
            lines[i] = new
            changed += 1
    text = "\n".join(lines)
    for old, new in DIRECTION_FIXES:
        text = text.replace(old, new)
    open(path, "w", encoding="utf-8").write(text)
    return changed


for p in sys.argv[1:]:
    print(f"  {process(p):>3} lines fixed  {p}")
