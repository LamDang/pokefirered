#!/usr/bin/env python3
"""Generate a CONDENSED small font from the normal Vietnamese font.

The small font (FONT_SMALL) only renders the left 8px of each cell and draws 13
rows tall, so each normal glyph (up to 9px wide, 16 rows) is squeezed by:
  - WIDTH: clip the right overflow to MAX_W columns (default 8).
  - HEIGHT: if taller than MAX_H rows (default 13), remove rows from the MIDDLE
    (the letter body) so the top tone marks and the bottom dot/descender survive.

This is a mechanical starting point — many glyphs will look broken and are meant
to be hand-fixed with font_edit_export.py / font_edit_import.py.

Output: graphics/fonts/vietnamese_small.png + tools/loc/vi_widths_small.tsv
Usage:  python3 tools/loc/build_vi_small.py
"""
from PIL import Image

from vi_font_layout import sheet_xy

CELL = 16
COLS = 16
ROWS = 16
MAX_W = 8        # small font renders only the left 8px
MAX_H = 13       # small font draws 13 rows


def glyph_ink(px, byte):
    ox, oy = (byte % COLS) * CELL, (byte // COLS) * CELL
    return [[1 if px[ox + x, oy + y] == 1 else 0 for x in range(CELL)] for y in range(CELL)]


def pick_middle_rows(all_glyphs, remove_n):
    """Choose `remove_n` contiguous rows in the middle band with the least total
    ink across every glyph (minimise breakage while keeping a shared baseline)."""
    ink_per_row = [0] * CELL
    for g in all_glyphs:
        for y in range(CELL):
            ink_per_row[y] += sum(g[y])
    best, best_sum = None, None
    for start in range(4, CELL - 3 - remove_n + 1 + 1):  # search the middle band
        s = sum(ink_per_row[start:start + remove_n])
        if best_sum is None or s < best_sum:
            best_sum, best = s, start
    return list(range(best, best + remove_n))


def condense(g, drop_rows):
    rows = [g[y] for y in range(CELL) if y not in drop_rows]   # height: drop middle
    rows = rows[:MAX_H]
    out = [[0] * CELL for _ in range(CELL)]
    maxx = -1
    for ty, row in enumerate(rows):
        for x in range(min(CELL, MAX_W)):                      # width: clip right overflow
            if row[x]:
                out[ty][x] = 1
                maxx = max(maxx, x)
    return out, (maxx + 2 if maxx >= 0 else 3)


def main():
    im = Image.open("graphics/fonts/vietnamese_normal.png").convert("P")
    pal = im.getpalette()
    px = im.load()
    glyphs = [glyph_ink(px, b) for b in range(256)]
    # only consider non-empty glyphs when choosing rows to drop
    drop = pick_middle_rows([g for g in glyphs if any(any(r) for r in g)], CELL - MAX_H)
    print("removing middle rows:", drop)

    out = Image.new("P", (256, 256), 0)
    out.putpalette(pal)
    op = out.load()
    widths = {}
    for b in range(256):
        cg, w = condense(glyphs[b], drop)
        # write the condensed 8x16 glyph into its quadrant-packed sheet location
        for gy in range(CELL):
            for gx in range(MAX_W):
                sx, sy = sheet_xy("small", b, gx, gy)
                op[sx, sy] = 1 if cg[gy][gx] else 0
        widths[b] = w
    out.save("graphics/fonts/vietnamese_small.png")
    with open("tools/loc/vi_widths_small.tsv", "w") as fp:
        fp.write("# byte(hex)\twidth\n")
        for b, w in sorted(widths.items()):
            fp.write(f"{b:02X}\t{w}\n")
    print("wrote graphics/fonts/vietnamese_small.png + tools/loc/vi_widths_small.tsv")


if __name__ == "__main__":
    main()
