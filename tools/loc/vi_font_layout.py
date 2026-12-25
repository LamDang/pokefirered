"""Shared glyph <-> sheet-pixel mapping for the Vietnamese font sheets.

normal / male / female:
    Glyph byte b is a plain 16x16 cell at row b//16, col b%16 (top 256 cells of a
    256x512 sheet). One glyph per cell.

small (FONT_SMALL):
    The engine reads sFontSmallLatinGlyphs with a 0x10-u16 (2-tile) stride, so it
    packs TWO 8x16 glyphs into every 16x16 cell, quadrant-interleaved. For cell
    k = b//2 (top 8 rows of a 256x256 sheet):
        even b -> logical glyph's TOP 8 rows = cell's TOP-LEFT  quadrant,
                  logical glyph's BOTTOM rows = cell's TOP-RIGHT quadrant.
        odd  b -> TOP rows = BOTTOM-LEFT quadrant, BOTTOM rows = BOTTOM-RIGHT.
    The raw sheet therefore looks scrambled; always go through sheet_xy().
"""

COLS = 16
CELL = 16


def glyph_geom(variant):
    """(glyph_w, glyph_h, n_glyphs) of one editable glyph for this variant."""
    if variant == "small":
        return 8, 16, 256
    return 16, 16, 256


def sheet_size(variant):
    return (256, 256) if variant == "small" else (256, 512)


def sheet_xy(variant, byte, gx, gy):
    """Map a logical glyph pixel (gx, gy) to its (x, y) in the packed sheet."""
    if variant != "small":
        return (byte % COLS) * CELL + gx, (byte // COLS) * CELL + gy
    k = byte // 2
    cx, cy = (k % COLS) * CELL, (k // COLS) * CELL
    row_off = 8 if (byte & 1) else 0          # odd glyph lives in the cell's bottom row
    if gy < 8:                                # top half of the glyph -> left column
        return cx + gx, cy + row_off + gy
    return cx + 8 + gx, cy + row_off + (gy - 8)   # bottom half -> right column
