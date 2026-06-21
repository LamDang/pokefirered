#!/usr/bin/env python3
"""Wrap each translated map's text.inc as a language dispatcher.

For every data/maps/X/text.vi.inc that exists, rewrite data/maps/X/text.inc to:

    #ifdef VIETNAMESE
    #include "data/maps/X/text.vi.inc"
    #else
    <original English content>
    #endif

The asm build pipeline runs the C preprocessor (with -D$(GAME_LANGUAGE)) between
preproc passes, so for a Vietnamese build only the .vi.inc is read (charmap_vi),
and for an English build only the inline English is read (charmap.txt). Maps
without a .vi.inc are left untouched (English fallback).

Idempotent: skips files already wrapped. Run from repo root.
"""
import glob
import os

MARK = "#ifdef VIETNAMESE"


def main():
    wrapped = skipped = 0
    vi_files = sorted(glob.glob("data/maps/*/text.vi.inc")
                      + glob.glob("data/text/*.vi.inc"))
    for vi in vi_files:
        en = vi[: -len(".vi.inc")] + ".inc"
        if not os.path.exists(en):
            continue
        content = open(en, encoding="utf-8").read()
        if content.lstrip().startswith(MARK):
            skipped += 1
            continue
        new = (
            f"#ifdef VIETNAMESE\n"
            f'#include "{vi}"\n'
            f"#else\n"
            f"{content.rstrip(chr(10))}\n"
            f"#endif\n"
        )
        open(en, "w", encoding="utf-8").write(new)
        wrapped += 1
        print(f"wrapped {en} -> {vi}")
    print(f"\nwrapped {wrapped}, already-wrapped {skipped}")


if __name__ == "__main__":
    main()
