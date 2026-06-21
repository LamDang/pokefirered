#!/usr/bin/env python3
"""Translate stat/HP/PP tokens to Vietnamese, INSIDE string literals only.

User-chosen mapping:
  ATTACK->CÔNG  DEFENSE->THỦ  SPEED->TỐC ĐỘ  SP. ATK->ĐẶC CÔNG  SP. DEF->ĐẶC THỦ
  HP->MÁU  PP->LỰC  SPECIAL->ĐẶC BIỆT

Operates only on the contents of string literals (never code/symbols like
gText_HP), and masks {...} formatting tokens first so {PP}, {B_ATK_...} etc.
are never touched. Whole-word, case-sensitive.
"""
import re
import sys

# Ordered: multi-word / more-specific first.
REPS = [
    (r"SP\.\s?ATK", "ĐẶC CÔNG"),
    (r"SP\.\s?DEF", "ĐẶC THỦ"),
    (r"ATTACK", "CÔNG"),
    (r"DEFENSE", "THỦ"),
    (r"SPEED", "TỐC ĐỘ"),
    (r"SPECIAL", "ĐẶC BIỆT"),
    (r"HP", "MÁU"),
    (r"PP", "LỰC"),
]
RULES = [(re.compile(r"(?<![A-Za-z])(?:" + p + r")(?![A-Za-z])"), r) for p, r in REPS]

TOKEN = re.compile(r"\{[^}]*\}")
LITERAL = {
    ".inc": re.compile(r'(\.string\s+")((?:[^"\\]|\\.)*)(")'),
    ".s":   re.compile(r'(\.string\s+")((?:[^"\\]|\\.)*)(")'),
    ".h":   re.compile(r'(_\(")((?:[^"\\]|\\.)*)("\))'),
    ".c":   re.compile(r'(_\(")((?:[^"\\]|\\.)*)("\))'),
}
JSON_FIELD = re.compile(r'("(?:english|description_english)":\s*")((?:[^"\\]|\\.)*)(")')


def transform(s):
    # mask {...} tokens
    toks = []
    def mask(m):
        toks.append(m.group(0)); return f"\x00{len(toks)-1}\x00"
    s = TOKEN.sub(mask, s)
    for pat, repl in RULES:
        s = pat.sub(repl, s)
    # unmask
    s = re.sub(r"\x00(\d+)\x00", lambda m: toks[int(m.group(1))], s)
    return s


def process(path):
    text = open(path, encoding="utf-8").read()
    n = [0]
    def sub(m):
        new = transform(m.group(2))
        if new != m.group(2): n[0] += 1
        return m.group(1) + new + m.group(3)
    if path.endswith(".json"):
        out = JSON_FIELD.sub(sub, text)
    else:
        pat = LITERAL.get("." + path.rsplit(".", 1)[-1])
        if not pat: return 0
        out = pat.sub(sub, text)
    if out != text:
        open(path, "w", encoding="utf-8").write(out)
    return n[0]


def main():
    total = 0
    for p in sys.argv[1:]:
        c = process(p)
        if c: print(f"  {c:>4}  {p}"); total += c
    print("TOTAL literals changed:", total)


if __name__ == "__main__":
    main()
