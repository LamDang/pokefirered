# Localization tooling (Vietnamese build + French names)

Scripts that produce the assets for a Vietnamese-interface FireRed build whose
Pokémon and proper nouns are shown in French. Run all from the repo root.

## Pipeline

1. **`build_vi_charmap.py`** → `charmap_vi.txt` + `vi_glyph_layout.tsv`
   Appends the 134 precomposed Vietnamese letters to free byte slots of the
   Latin font path (ASCII + French accents kept at their existing bytes).

2. **`build_vi_font.py`** → `graphics/fonts/vietnamese_{normal,male,female}.png`
   + `vi_widths_*.tsv`. Converts **GNU Unifont** (full precomposed Vietnamese
   coverage, legible at size) into the game's 16×16 glyph sheet, keeping
   FireRed's own special glyphs (PK/PKMN ligature, arrows, ♂/♀ …).
   Requires the font cache below.

3. **`build_vi_widths.py`** → `include/text_vi_glyph_widths.h`
   Patched glyph-advance tables (Unifont glyphs are wider than FireRed's).

4. **`patch_text_c.py`** — one-time, idempotent edit of `src/text.c` to swap the
   font INCBINs and width tables under `#if GAME_LANGUAGE == LANGUAGE_VIETNAMESE`.

5. **`build_vi_easy_chat.py`** → `src/data/easy_chat/easy_chat_vi.h`
   Easy Chat words from `easy_chat_vi.json` (`--check` compares without writing).

6. **`scan_charset.py`** — audits any translated file for glyphs missing from a
   charmap. Run per translation batch; must report `NEW (need a slot): 0`.

## Font cache (not committed — re-downloadable)

`tools/loc/fonts/` is gitignored. To regenerate the font, fetch Unifont first:

```sh
mkdir -p tools/loc/fonts
curl -fL -o tools/loc/fonts/unifont.otf \
  https://unifoundry.com/pub/unifont/unifont-16.0.04/font-builds/unifont-16.0.04.otf
```

Unifont is licensed under the SIL OFL / GNU GPLv2+ with font-embedding exception.

## Building & verifying

```sh
make firered_vi      # Vietnamese build (uses charmap_vi.txt + vietnamese_* fonts)
make                 # English baseline (unchanged) for regression
make check_vi        # localization guardrail — run before committing VI changes
```

`make check_vi` (= `verify_vi.py`) checks line widths, glyph encodability,
forbidden patterns, and font bounds without a full compile. Optional commit guard:
`ln -sf ../../tools/loc/hooks/pre-commit .git/hooks/pre-commit`.

## Full architecture

See **[docs/internationalization.md](../../docs/internationalization.md)** for the
whole system: how text / fonts / names are selected, window budgets, the hard
rules, and the editing workflow. `vi_font_layout.py` is the source of truth for
the glyph↔sheet mapping (the small font is quadrant-packed — the raw PNG looks
scrambled; always go through `sheet_xy`).
