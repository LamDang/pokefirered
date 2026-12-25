#!/usr/bin/env python3
"""One-time, idempotent source patch of src/text.c to support LANG=vi:

  - swap the latin_{normal,male,female} .latfont INCBINs (and the COPY_1 sheet,
    which reuses latin_normal) to the generated vietnamese_* sheets under
    `#if GAME_LANGUAGE == LANGUAGE_VIETNAMESE`;
  - guard the five Latin glyph-width arrays with `#if != VIETNAMESE` and include
    the generated VI width header (text_vi_glyph_widths.h) otherwise.

Safe to re-run: it no-ops if the marker include is already present.
"""
import re

TEXT_C = "src/text.c"
MARK = '#include "text_vi_glyph_widths.h"'

INCBIN_SWAPS = [
    ('static const u16 sFontNormalCopy1LatinGlyphs[] = INCBIN_U16("graphics/fonts/latin_normal.latfont");',
     "graphics/fonts/vietnamese_normal.latfont"),
    ('static const u16 sFontNormalLatinGlyphs[] = INCBIN_U16("graphics/fonts/latin_normal.latfont");',
     "graphics/fonts/vietnamese_normal.latfont"),
    ('static const u16 sFontMaleLatinGlyphs[] = INCBIN_U16("graphics/fonts/latin_male.latfont");',
     "graphics/fonts/vietnamese_male.latfont"),
    ('static const u16 sFontFemaleLatinGlyphs[] = INCBIN_U16("graphics/fonts/latin_female.latfont");',
     "graphics/fonts/vietnamese_female.latfont"),
]
WIDTH_ARRAYS = [
    "sFontSmallLatinGlyphWidths",
    "sFontNormalCopy1LatinGlyphWidths",
    "sFontNormalLatinGlyphWidths",
    "sFontMaleLatinGlyphWidths",
    "sFontFemaleLatinGlyphWidths",
]


def main():
    src = open(TEXT_C, encoding="utf-8").read()
    if MARK in src:
        print("text.c already patched; nothing to do")
        return

    # 1) INCBIN swaps
    for line, vi_path in INCBIN_SWAPS:
        assert line in src, f"line not found: {line}"
        name = line.split("[]")[0].replace("static const u16 ", "")
        block = (
            f"#if GAME_LANGUAGE == LANGUAGE_VIETNAMESE\n"
            f'static const u16 {name}[] = INCBIN_U16("{vi_path}");\n'
            f"#else\n{line}\n#endif"
        )
        src = src.replace(line, block, 1)

    # 2) width arrays: guard original, include VI header instead
    first = True
    for name in WIDTH_ARRAYS:
        m = re.search(r"static const u8 " + name + r"\[\] =\s*\{[^}]*\};", src)
        assert m, f"width array not found: {name}"
        block = m.group(0)
        header = (MARK + "\n") if first else ""
        replacement = (
            f"#if GAME_LANGUAGE == LANGUAGE_VIETNAMESE\n{header}#else\n"
            f"{block}\n#endif"
        )
        # include the header only once (before the first guarded array)
        src = src.replace(block, replacement, 1)
        first = False

    open(TEXT_C, "w").write(src)
    print("patched src/text.c (4 INCBIN swaps, 5 width guards, 1 header include)")


if __name__ == "__main__":
    main()
