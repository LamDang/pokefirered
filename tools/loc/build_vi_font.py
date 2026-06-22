#!/usr/bin/env python3
"""Generate the Vietnamese superset font by CONVERTING an existing pixel font
(GNU Unifont, which has full precomposed Vietnamese + French + Latin coverage and
legible designed-at-size diacritics) into the game's 16x16 glyph sheet.

Rationale: hand-composed diacritics were not legible enough. Unifont ships proper
precomposed glyphs for every Vietnamese letter (U+1EAx etc.), so we render those
directly. To stay consistent within a word, we render ALL single-character letter/
digit/punctuation cells from Unifont, while KEEPING FireRed's own special glyphs
(the PK/PKMN ligature, arrows, ▶, ♂/♀ … — these are charmap macros or symbols
Unifont lacks) untouched.

For each variant we:
  - start from graphics/fonts/latin_<variant>.png (preserves macros/symbols),
  - overwrite every single-char glyph cell (from charmap.txt) + the 108 new VI
    cells (from vi_glyph_layout.tsv) with the Unifont rendering of that character,
  - measure each rendered glyph's advance width (ink right edge + 1px).

Outputs:
  graphics/fonts/vietnamese_<variant>.png    superset sheet (mode P, original palette)
  tools/loc/vi_widths_<variant>.tsv          byte(hex)<TAB>width  for every rendered cell

Run from repo root:  python3 tools/loc/build_vi_font.py [variants...]
"""
import re
import sys
import unicodedata
from PIL import Image, ImageFont, ImageDraw

# Combining marks that make an uppercase vowel a "hat" vowel (mũ / trăng).
CIRCUMFLEX = "̂"
BREVE = "̆"


def is_hat_capital(ch):
    """True for Â Ê Ô Ă and their toned variants (Ấ Ề Ộ Ặ …) — uppercase vowels
    carrying a circumflex or breve, whose stacked marks are cramped at this size.
    Excludes horn (Ơ Ư), plain tones (Á À), French acute/grave (É È), Đ, Ç."""
    if not (ch.isupper() and ch.lower() != ch):
        return False
    decomp = unicodedata.normalize("NFD", ch)
    return CIRCUMFLEX in decomp or BREVE in decomp

UNIFONT = "tools/loc/fonts/unifont.otf"
UNIFONT_SIZE = 16
UNIFONT_YOFF = 0           # glyphs span rows 0..15: top stacked marks (ẵ ắ) at
                           # row 0, below-dots/descenders at row 15 — the full
                           # 16px envelope. Engine draws 16 rows (LATIN_GLYPH_HEIGHT).
THRESHOLD = 110
INK = 1                    # palette index for glyph ink
CELL = 16
COLS = 16


def parse_single_char_bytes(path):
    """char -> byte for single-character glyph entries in the Latin block."""
    out = {}
    rx = re.compile(r"^\s*'(.)'\s*=\s*([0-9A-Fa-f]{2})\s*$")
    with open(path, encoding="utf-8") as fp:
        for line in fp:
            if line.startswith("@ Hiragana"):
                break
            g = rx.match(line.split("@")[0])
            if g:
                out[g.group(1)] = int(g.group(2), 16)
    return out


def load_layout_new(path):
    rows = []
    with open(path, encoding="utf-8") as fp:
        for line in fp:
            if line.startswith("#"):
                continue
            ch, b, status = line.rstrip("\n").split("\t")
            if status == "new":
                rows.append((ch, int(b, 16)))
    return rows


def cell_origin(byte):
    return (byte % COLS) * CELL, (byte // COLS) * CELL


def render_glyph(font, ch):
    """Render a single char to a 16x16 list-of-indices cell + advance width.
    Returns (pixels dict {(x,y):INK}, width) or None if the glyph is blank."""
    img = Image.new("L", (CELL, CELL), 0)
    ImageDraw.Draw(img).text((0, UNIFONT_YOFF), ch, fill=255, font=font)
    px = img.load()
    pixels = {}
    maxx = -1
    for y in range(CELL):
        for x in range(CELL):
            if px[x, y] >= THRESHOLD:
                pixels[(x, y)] = INK
                maxx = max(maxx, x)
    if maxx < 0:
        return None
    return pixels, maxx + 2   # +1 ink edge -> column, +1 spacing


def covers(font, ch):
    # PIL has no direct cmap test; rely on fontTools mask via getmask bbox.
    m = font.getmask(ch)
    return m.getbbox() is not None


def build_variant(variant):
    src = f"graphics/fonts/latin_{variant}.png"
    im = Image.open(src).convert("P")
    px = im.load()
    font = ImageFont.truetype(UNIFONT, UNIFONT_SIZE)

    targets = parse_single_char_bytes("charmap.txt")           # existing single chars
    # VI 'new' cells override any repurposed accent byte (process after base map).
    vi_new = load_layout_new("tools/loc/vi_glyph_layout.tsv")

    widths = {}
    kept = []

    def place(ch, byte):
        # Readability: hat-vowel UPPERCASE letters (Â Ê Ô Ă and toned variants)
        # stack a circumflex/breve on a tall capital and are cramped at this
        # size. Render the lowercase glyph in their slot instead. The byte/text
        # is unchanged (still uppercase) — only the drawn shape is lowercase.
        # All other capitals (horn Ơ Ư, plain tones, French É È, Đ, A-Z) keep
        # their uppercase glyph.
        if is_hat_capital(ch):
            ch = ch.lower()
        r = render_glyph(font, ch)
        if r is None:
            kept.append(ch)
            return
        pixels, w = r
        ox, oy = cell_origin(byte)
        # clear the cell, then stamp
        for y in range(CELL):
            for x in range(CELL):
                px[ox + x, oy + y] = 0
        for (x, y), c in pixels.items():
            px[ox + x, oy + y] = c
        widths[byte] = w

    for ch, byte in targets.items():
        if ch == " ":
            continue
        place(ch, byte)
    for ch, byte in vi_new:
        place(ch, byte)

    out = f"graphics/fonts/vietnamese_{variant}.png"
    im.save(out)
    with open(f"tools/loc/vi_widths_{variant}.tsv", "w") as fp:
        fp.write("# byte(hex)\twidth\n")
        for b, w in sorted(widths.items()):
            fp.write(f"{b:02X}\t{w}\n")
    print(f"{variant}: rendered {len(widths)} glyphs from Unifont -> {out}"
          + (f"  (kept original for {len(kept)} uncovered: {''.join(kept)})" if kept else ""))


def main():
    for v in sys.argv[1:] or ["normal", "male", "female"]:
        try:
            build_variant(v)
        except FileNotFoundError as e:
            print(f"{v}: skip ({e})")
    return 0


if __name__ == "__main__":
    sys.exit(main())
