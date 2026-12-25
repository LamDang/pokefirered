#!/usr/bin/env python3
"""Export a Vietnamese font sheet as a large, paintable canvas for hand-editing.

Each of the 256 glyph cells (bytes 0x00-0xFF) is magnified SCALE x, drawn black
ink on white with a light pixel grid, a label (char + hex byte), and a RED
vertical line at the glyph's CURRENT advance width. Edit the glyphs in any pixel
editor (MS Paint, Aseprite, …) painting in BLACK, then run font_edit_import.py
to fold your edits back into graphics/fonts/vietnamese_<variant>.png and
recompute the advance widths from the ink ("clip right to the necessary width").

The right-side RED line is only a guide for the existing width — draw past it or
short of it freely; the importer measures the new width from your ink.

Usage:  python3 tools/loc/font_edit_export.py [normal|male|female ...]
Output: font_edit/<variant>.png
"""
import os
import re
import sys
from PIL import Image, ImageDraw

CELL = 16
COLS = 16
ROWS = 16            # bytes 0x00..0xFF (top half of the sheet)
SCALE = 10           # screen pixels per font pixel
LABEL_H = 13
GAP = 3
INK_RGB = (20, 20, 20)
BG_RGB = (255, 255, 255)
GRID_RGB = (222, 222, 222)
WIDTH_GUIDE_RGB = (235, 70, 70)
LABEL_RGB = (90, 90, 160)
BOUND_RGB = (70, 130, 235)

# Hard glyph bounds per font variant (cols, rows the renderer actually uses).
# Drawn as blue guides so you stay inside them. None = full 16x16 (normal family).
BOUNDS = {"small": (8, 13)}


def byte_to_char():
    out = {}
    for line in open("charmap.txt", encoding="utf-8"):
        m = re.match(r"^\s*'(.)'\s*=\s*([0-9A-Fa-f]{2})", line.split("@")[0])
        if m:
            out[int(m.group(2), 16)] = m.group(1)
    for line in open("tools/loc/vi_glyph_layout.tsv", encoding="utf-8"):
        if line.startswith("#") or "\t" not in line:
            continue
        p = line.rstrip("\n").split("\t")
        if len(p) >= 2 and len(p[0]) == 1:
            out.setdefault(int(p[1], 16), p[0])
    return out


def load_widths(variant):
    w = {}
    path = f"tools/loc/vi_widths_{variant}.tsv"
    if os.path.exists(path):
        for line in open(path):
            if line.startswith("#") or "\t" not in line:
                continue
            b, val = line.split("\t")
            w[int(b, 16)] = int(val)
    return w


def export(variant):
    src = f"graphics/fonts/vietnamese_{variant}.png"
    im = Image.open(src).convert("P")
    px = im.load()
    b2c = byte_to_char()
    widths = load_widths(variant)

    cell_w = CELL * SCALE
    cell_h = LABEL_H + CELL * SCALE
    out_w = COLS * (cell_w + GAP) + GAP
    out_h = ROWS * (cell_h + GAP) + GAP
    canvas = Image.new("RGB", (out_w, out_h), (245, 245, 248))
    d = ImageDraw.Draw(canvas)

    for cy in range(ROWS):
        for cx in range(COLS):
            byte = cy * COLS + cx
            ox = GAP + cx * (cell_w + GAP)
            oy = GAP + cy * (cell_h + GAP)
            ch = b2c.get(byte, "")
            d.text((ox + 1, oy + 1), f"{ch} {byte:02X}", fill=LABEL_RGB)
            gx, gy = ox, oy + LABEL_H
            d.rectangle([gx, gy, gx + cell_w - 1, gy + cell_h - LABEL_H - 1], fill=BG_RGB)
            # pixel grid
            for i in range(CELL + 1):
                d.line([(gx + i * SCALE, gy), (gx + i * SCALE, gy + cell_w)], fill=GRID_RGB)
                d.line([(gx, gy + i * SCALE), (gx + cell_w, gy + i * SCALE)], fill=GRID_RGB)
            # ink (index 1 only — the glyph shape)
            ix, iy = (byte % COLS) * CELL, (byte // COLS) * CELL
            for yy in range(CELL):
                for xx in range(CELL):
                    if px[ix + xx, iy + yy] == 1:
                        d.rectangle([gx + xx * SCALE, gy + yy * SCALE,
                                     gx + xx * SCALE + SCALE - 1, gy + yy * SCALE + SCALE - 1], fill=INK_RGB)
            # hard bounds for this variant (blue): glyph must stay inside
            bound = BOUNDS.get(variant)
            if bound:
                bw, bh = bound
                d.line([(gx + bw * SCALE, gy), (gx + bw * SCALE, gy + CELL * SCALE)], fill=BOUND_RGB, width=2)
                d.line([(gx, gy + bh * SCALE), (gx + cell_w, gy + bh * SCALE)], fill=BOUND_RGB, width=2)
            # current advance-width guide (red)
            w = widths.get(byte)
            if w:
                d.line([(gx + w * SCALE, gy), (gx + w * SCALE, gy + cell_w)], fill=WIDTH_GUIDE_RGB, width=2)

    os.makedirs("font_edit", exist_ok=True)
    out = f"font_edit/{variant}.png"
    canvas.save(out)
    print(f"{variant}: wrote {out}  ({out_w}x{out_h}, {SCALE}px/pixel)")


for v in sys.argv[1:] or ["normal"]:
    export(v)
