#!/usr/bin/env python3
"""Fold a hand-painted font canvas (from font_edit_export.py) back into the game
font and recompute advance widths from the ink.

For each of the 256 glyph cells it samples the centre of every font-pixel block;
a dark sample = ink. A cell whose ink is unchanged from the current font is left
byte-for-byte intact (so multi-colour special glyphs like ▶ ♂ ♀ survive). A cell
you painted is rewritten as a 1-bit glyph (index 1 = ink, 0 = background) and its
advance width is set to (rightmost ink column + 1) — "clip right to the necessary
width". Everything outside the 256 editable cells (bottom half of the sheet) is
untouched.

Writes graphics/fonts/vietnamese_<variant>.png and tools/loc/vi_widths_<variant>.tsv,
then regenerates include/text_vi_glyph_widths.h.

Usage:  python3 tools/loc/font_edit_import.py [normal|male|female ...]
"""
import os
import subprocess
import sys
from PIL import Image

CELL = 16
COLS = 16
ROWS = 16
SCALE = 10
LABEL_H = 13
GAP = 3
DARK = 128       # luma threshold for "ink"
MIN_WIDTH = 3    # advance for blank cells (e.g. space)


def import_variant(variant):
    edited_path = f"font_edit/{variant}.png"
    font_path = f"graphics/fonts/vietnamese_{variant}.png"
    if not os.path.exists(edited_path):
        print(f"{variant}: no {edited_path}, skip")
        return
    edited = Image.open(edited_path).convert("RGB")
    ep = edited.load()
    font = Image.open(font_path).convert("P")
    fp = font.load()

    cell_w = CELL * SCALE
    cell_h = LABEL_H + CELL * SCALE
    widths = {}
    changed = 0

    for cy in range(ROWS):
        for cx in range(COLS):
            byte = cy * COLS + cx
            ox = GAP + cx * (cell_w + GAP)
            oy = GAP + cy * (cell_h + GAP) + LABEL_H
            ix, iy = (byte % COLS) * CELL, (byte // COLS) * CELL

            new_ink = set()
            for yy in range(CELL):
                for xx in range(CELL):
                    sx = ox + xx * SCALE + SCALE // 2
                    sy = oy + yy * SCALE + SCALE // 2
                    r, g, b = ep[sx, sy]
                    if (r * 299 + g * 587 + b * 114) // 1000 < DARK:
                        new_ink.add((xx, yy))

            orig_ink = {(xx, yy) for yy in range(CELL) for xx in range(CELL)
                        if fp[ix + xx, iy + yy] == 1}

            if new_ink == orig_ink:
                # unchanged: keep original cell + original width
                continue

            changed += 1
            for yy in range(CELL):
                for xx in range(CELL):
                    fp[ix + xx, iy + yy] = 1 if (xx, yy) in new_ink else 0
            maxx = max((x for x, _ in new_ink), default=-1)
            widths[byte] = (maxx + 2) if maxx >= 0 else MIN_WIDTH

    font.save(font_path)

    # merge recomputed widths into the variant's width table (keep untouched ones)
    wpath = f"tools/loc/vi_widths_{variant}.tsv"
    existing = {}
    if os.path.exists(wpath):
        for line in open(wpath):
            if line.startswith("#") or "\t" not in line:
                continue
            b, v = line.split("\t")
            existing[int(b, 16)] = int(v)
    existing.update(widths)
    with open(wpath, "w") as fp2:
        fp2.write("# byte(hex)\twidth\n")
        for b, v in sorted(existing.items()):
            fp2.write(f"{b:02X}\t{v}\n")

    print(f"{variant}: {changed} cell(s) changed -> {font_path}, widths updated")


for v in sys.argv[1:] or ["normal"]:
    import_variant(v)

# regenerate the C width header from the updated tables
subprocess.run([sys.executable, "tools/loc/build_vi_widths.py"], check=True)
print("Done. Rebuild with: make firered_vi")
