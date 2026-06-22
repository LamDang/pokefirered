#!/usr/bin/env python3
"""Recompute advance widths directly from a hand-edited font PNG.

Use this when graphics/fonts/vietnamese_<variant>.png was edited in place (not
via the font_edit canvas). Each glyph's advance = rightmost inked column + 2
("clip right to the necessary width"); empty cells keep their existing width.
Writes tools/loc/vi_widths_<variant>.tsv. Run build_vi_widths.py afterwards.

Usage:  python3 tools/loc/font_widths_from_png.py [normal|male|female ...]
"""
import os
import sys
from PIL import Image
from vi_font_layout import sheet_xy, glyph_geom   # source of truth for the layout


def recompute(variant):
    png = f"graphics/fonts/vietnamese_{variant}.png"
    tsv = f"tools/loc/vi_widths_{variant}.tsv"
    im = Image.open(png).convert("P")
    px = im.load()
    existing = {}
    if os.path.exists(tsv):
        for line in open(tsv):
            if line.startswith("#") or "\t" not in line:
                continue
            b, w = line.split("\t")
            existing[int(b, 16)] = int(w)
    gw, gh, n = glyph_geom(variant)
    widths = {}
    for b in range(n):
        maxx = -1
        for gy in range(gh):
            for gx in range(gw):
                if px[sheet_xy(variant, b, gx, gy)] != 0:   # any ink (index 1/2/3)
                    if gx > maxx:
                        maxx = gx
        widths[b] = (maxx + 2) if maxx >= 0 else existing.get(b, 3)
    with open(tsv, "w") as fp:
        fp.write("# byte(hex)\twidth\n")
        for b, w in sorted(widths.items()):
            fp.write(f"{b:02X}\t{w}\n")
    print(f"{variant}: recomputed {tsv}")


for v in sys.argv[1:] or ["normal"]:
    recompute(v)
