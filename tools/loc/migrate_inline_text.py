#!/usr/bin/env python3
"""Wrap inline `Label::` + `.string` text blocks in a script/.s file with a
`#ifdef VIETNAMESE` switch so the Vietnamese build can translate them in place.

For each text block (a label whose body is one or more `.string` lines) it emits:

    #ifdef VIETNAMESE
    Label::
        .string "<copy to translate>$"
    #else
    Label::
        .string "<original english>$"
    #endif

Both branches keep the same label (only one compiles). Script/movement blocks
and everything else are left untouched. Idempotent: skips blocks already inside
a #ifdef VIETNAMESE.

Usage:  python3 tools/loc/migrate_inline_text.py <file> [<file> ...]
"""
import re
import sys

LABEL = re.compile(r"^\w[\w]*::\s*$")
STRING = re.compile(r"^\s*\.string\b")


def is_text_block_start(lines, i):
    if not LABEL.match(lines[i]):
        return False
    # allow consecutive labels (aliases) then a .string
    j = i
    while j < len(lines) and LABEL.match(lines[j]):
        j += 1
    return j < len(lines) and STRING.match(lines[j])


def block_end(lines, i):
    j = i
    while j < len(lines) and LABEL.match(lines[j]):
        j += 1
    while j < len(lines) and STRING.match(lines[j]):
        j += 1
    return j  # exclusive


def process(path):
    lines = open(path, encoding="utf-8").read().split("\n")
    out = []
    i = 0
    wrapped = 0
    in_vi = False
    while i < len(lines):
        ln = lines[i]
        s = ln.strip()
        if s.startswith("#if"):
            in_vi = "VIETNAMESE" in ln
        elif s == "#endif":
            in_vi = False
        if not in_vi and is_text_block_start(lines, i):
            end = block_end(lines, i)
            block = lines[i:end]
            out.append("#ifdef VIETNAMESE")
            out.extend(block)
            out.append("#else")
            out.extend(block)
            out.append("#endif")
            wrapped += 1
            i = end
            continue
        out.append(ln)
        i += 1
    open(path, "w", encoding="utf-8").write("\n".join(out))
    print(f"  {wrapped:>3} text block(s) wrapped  {path}")


for p in sys.argv[1:]:
    process(p)
