#!/usr/bin/env python3
"""Build the SMALL Vietnamese font as de-accented ASCII using the narrow English
small font.

The battle UI (action menu, name plate, HP/level numbers) is laid out for the
~4-5px English small font. Our full-accent VI small glyphs are ~7px wide and
overflow every slot. Vietnamese needs accents in *dialogue* (FONT_NORMAL keeps
them), but the cramped small-font widgets read fine without them.

So this generates graphics/fonts/vietnamese_small.png by:
  - copying the narrow English latin_small glyphs verbatim, then
  - for every accented VI byte (À, é, ế, Đ, …) writing the narrow English glyph
    of its BASE letter (À/Ấ/Ạ->A, ế/ệ->e, Đ->D, …).
Advance widths are taken from the English small-font width table so spacing
matches English exactly.

Output: graphics/fonts/vietnamese_small.png + tools/loc/vi_widths_small.tsv
Usage:  python3 tools/loc/build_vi_small_ascii.py
Revert: restore tools/loc/_backup_vietnamese_small_handedited_7px.png and rerun
        build_vi_widths.py (or use build_vi_small.py for the full-accent font).
"""
import os
import re
import unicodedata

from PIL import Image

from vi_font_layout import sheet_xy

CELL = 16
ENG_PNG = "graphics/fonts/latin_small.png"
OUT_PNG = "graphics/fonts/vietnamese_small.png"
LAYOUT = "tools/loc/vi_glyph_layout.tsv"
TEXT_C = "src/text.c"


def ascii_byte_map():
    """ASCII char -> its byte in the (Latin) charmap (first match wins)."""
    out = {}
    for line in open("charmap.txt", encoding="utf-8"):
        m = re.match(r"^\s*'(.)'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
        if m and ord(m.group(1)) < 128:
            out.setdefault(m.group(1), int(m.group(2), 16))
    return out


def vanilla_small_widths():
    """The original English sFontSmallLatinGlyphWidths array from text.c."""
    src = open(TEXT_C, encoding="utf-8").read()
    m = re.search(r"sFontSmallLatinGlyphWidths\[\] =\s*\{([^}]*)\}", src)
    return [int(n) for n in re.findall(r"-?\d+", m.group(1))]


def base_letter(ch):
    """Strip Vietnamese diacritics to a single ASCII letter, or None."""
    if ch in ("Đ", "Ð"):
        return "D"
    if ch == "đ":
        return "d"
    nd = unicodedata.normalize("NFD", ch)
    base = "".join(c for c in nd if not unicodedata.combining(c))
    return base if len(base) == 1 and ord(base) < 128 else None


def copy_glyph(src_px, dst_px, src_b, dst_b):
    for gy in range(CELL):
        for gx in range(8):
            dst_px[sheet_xy("small", dst_b, gx, gy)] = src_px[sheet_xy("small", src_b, gx, gy)]


def main():
    eng = Image.open(ENG_PNG).convert("P")
    ep = eng.load()
    # 1. start as a verbatim copy of the narrow English small font. Copy the
    # WHOLE sheet (not just glyph bytes 0..255): the bottom 8 rows hold the
    # extra-symbol glyphs (IDs 256..511, e.g. the "Lv" symbol = CHAR_EXTRA_SYMBOL
    # + 0x05 = glyph 0x105) which the healthbox/menus need.
    out = eng.copy()
    op = out.load()

    widths = vanilla_small_widths()
    widths = {b: (widths[b] if b < len(widths) else 5) for b in range(256)}
    abyte = ascii_byte_map()

    # 2. fold every accented VI byte to its base letter's English glyph + width
    folded = 0
    missing = []
    for line in open(LAYOUT, encoding="utf-8"):
        if line.startswith("#") or "\t" not in line:
            continue
        p = line.rstrip("\n").split("\t")
        if len(p) < 2 or len(p[0]) != 1:
            continue
        ch, b = p[0], int(p[1], 16)
        base = base_letter(ch)
        src_b = abyte.get(base) if base else None
        if src_b is None:
            missing.append((ch, p[1]))
            continue
        copy_glyph(ep, op, src_b, b)
        widths[b] = widths[src_b]
        folded += 1

    out.save(OUT_PNG)
    with open("tools/loc/vi_widths_small.tsv", "w") as fp:
        fp.write("# byte(hex)\twidth\n")
        for b in range(256):
            fp.write(f"{b:02X}\t{widths[b]}\n")

    print(f"{OUT_PNG}: narrow English base + {folded} accented bytes folded to ASCII")
    if missing:
        print("  could not de-accent:", ", ".join(f"{c}({h})" for c, h in missing))


if __name__ == "__main__":
    main()
