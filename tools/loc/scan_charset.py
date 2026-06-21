#!/usr/bin/env python3
"""Scan translated text files and report the distinct non-ASCII characters used.

Reads raw UTF-8, so it works *before* any charmap entry exists. Counts only the
characters inside _("...") string literals (ignoring C identifiers / control
tokens like {STR_VAR_1}, which are ASCII anyway), then cross-references
charmap.txt to show which glyphs already have a byte slot and which are new.

Usage:
    tools/loc/scan_charset.py translation/vi/*.h
    tools/loc/scan_charset.py --charmap charmap.txt translation/vi/strings.h
"""
import argparse
import glob
import re
import sys
import unicodedata
from collections import Counter

# Matches the contents of _("...") (C) and .string "..." (assembly inc/s).
STRING_LITERAL = re.compile(r'(?:_\(|\.string\s+)"((?:[^"\\]|\\.)*)"')
# Control tokens like {STR_VAR_1}, {PAUSE_UNTIL_PRESS} — strip before counting.
CONTROL_TOKEN = re.compile(r'\{[^}]*\}')


def load_charmap(path):
    """Return set of single characters that already have a charmap entry."""
    existing = set()
    char_lit = re.compile(r"^\s*'(\\?.)'\s*=")
    try:
        with open(path, encoding="utf-8") as fp:
            for line in fp:
                m = char_lit.match(line)
                if m:
                    existing.add(m.group(1))
    except FileNotFoundError:
        print(f"warning: charmap '{path}' not found; skipping cross-reference",
              file=sys.stderr)
    return existing


def scan_file(path, counter):
    with open(path, encoding="utf-8") as fp:
        text = fp.read()
    for literal in STRING_LITERAL.findall(text):
        literal = CONTROL_TOKEN.sub("", literal)
        for ch in literal:
            if ord(ch) > 0x7F:
                counter[ch] += 1


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument("files", nargs="+", help="translation files (globs ok)")
    ap.add_argument("--charmap", default="charmap.txt")
    args = ap.parse_args()

    paths = []
    for pattern in args.files:
        paths.extend(glob.glob(pattern))
    if not paths:
        print("no files matched", file=sys.stderr)
        return 1

    existing = load_charmap(args.charmap)
    counter = Counter()
    for path in paths:
        scan_file(path, counter)

    new = sorted(c for c in counter if c not in existing)
    have = sorted(c for c in counter if c in existing)

    def line(ch):
        return (f"  {ch}  U+{ord(ch):04X}  {counter[ch]:5d}  "
                f"{unicodedata.name(ch, '?')}")

    print(f"Scanned {len(paths)} file(s).")
    print(f"\nDistinct non-ASCII chars used: {len(counter)}")
    print(f"  already in charmap : {len(have)}")
    print(f"  NEW (need a slot)  : {len(new)}")

    print(f"\n--- NEW glyphs needing a slot ({len(new)}) ---")
    for ch in new:
        print(line(ch))

    print(f"\n--- already in charmap ({len(have)}) ---")
    for ch in have:
        print(line(ch))

    return 0


if __name__ == "__main__":
    sys.exit(main())
