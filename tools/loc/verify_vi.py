#!/usr/bin/env python3
"""Guardrail for the Vietnamese localization. Catches the mistakes that have
broken (or would silently break) the VI build, without needing a full compile.

Checks:
  1. Per-window WIDTH + glyph-encodability for every width-managed VI text file
     (each against its on-screen box budget) via check_widths.py.
  2. Forbidden patterns that compile wrong or not at all:
       - escaped straight quote  \\"   inside VI text   (no glyph; use “ ”)
       - curly quote as a string delimiter  _(“ … ”)     (breaks the C string)
       - double-escaped newline  \\\\n  in items_vi.json  (renders a literal \\)
  3. Font glyphs stay inside the renderer's bounds
       - small font: ink only in the left 8px / top 13 rows
       - normal/male/female: ink only within 16x16 (always true, sanity)
  4. Easy Chat words fit their cell and easy_chat_vi.h is up to date.
  5. Braille messages fit on one line (16px per letter, no wrapping).

Exit 0 = clean. Run from repo root:  python3 tools/loc/verify_vi.py
"""
import glob
import re
import subprocess
import sys

ROOT = __file__.rsplit("/tools/", 1)[0]
CW = f"{ROOT}/tools/loc/check_widths.py"

# (budget_px, [paths/globs]) — each visual line must fit its box. check_widths is
# #ifdef-aware (measures only the VIETNAMESE branch of migrated script files).
WIDTH_GROUPS = [
    (208, sorted(glob.glob(f"{ROOT}/data/maps/*/text.vi.inc")) +
          sorted(glob.glob(f"{ROOT}/data/text/*.vi.inc"))),
    (208, [f"{ROOT}/data/event_scripts.s",
           f"{ROOT}/data/scripts/repel.inc",
           f"{ROOT}/data/scripts/field_moves.inc",
           f"{ROOT}/data/scripts/cable_club.inc",
           f"{ROOT}/data/scripts/mystery_event_club.inc",
           f"{ROOT}/data/mystery_event_msg.s",
           f"{ROOT}/src/data/text/teachy_tv_vi.h",
           f"{ROOT}/src/data/trainer_tower_speech_vi.h"]),
    (208, [f"{ROOT}/src/battle_message_vi.h"]),
    (224, [f"{ROOT}/src/data/pokemon/pokedex_text_vi.h"]),  # dex flavor box: 240px-wide, centered, 3 lines
    (108, [f"{ROOT}/src/move_descriptions_vi.h"]),       # summary moves panel (x=7..114), <=4 lines
    (230, [f"{ROOT}/src/data/text/abilities_vi.h"]),     # summary skills box
    (200, [f"{ROOT}/src/data/items_vi.json"]),           # bag description box, <=3 lines
]

# files scanned for forbidden patterns (all VI text)
VI_TEXT = (sorted(glob.glob(f"{ROOT}/src/**/*_vi.h", recursive=True)) +
           sorted(glob.glob(f"{ROOT}/data/**/*.vi.inc", recursive=True)))


def run_width():
    fails = []
    for budget, paths in WIDTH_GROUPS:
        paths = [p for p in paths if glob.os.path.exists(p)]
        if not paths:
            continue
        r = subprocess.run([sys.executable, CW, *paths, "--budget", str(budget)],
                           capture_output=True, text=True)
        if r.returncode != 0:
            fails.append((budget, r.stdout.strip()))
    return fails


# Macros that are arguments of a control code ({PLAY_BGM}{MUS_..}, {COLOR RED}), never drawn.
ARGUMENT = re.compile(r"(MUS|SE)_|(LIGHT_|DARK_|DYNAMIC_COLOR|WHITE|RED|GREEN|BLUE|TRANSPARENT)")


def reused_code_macros():
    """charmap macros such as {PK}, {LV} or {UP_ARROW}: the Vietnamese font draws
    letters at those codes, so they print garbage in a VI string."""
    letters = set()
    for line in open(f"{ROOT}/tools/loc/vi_glyph_layout.tsv", encoding="utf-8"):
        p = line.rstrip("\n").split("\t")
        if not line.startswith("#") and len(p) >= 2 and len(p[0]) == 1:
            letters.add(int(p[1], 16))
    names = set()
    for line in open(f"{ROOT}/charmap_vi.txt", encoding="utf-8"):
        m = re.match(r"^(\w+)\s*=\s*((?:[0-9A-Fa-f]{2}\s*)+)$", line.split("@")[0].rstrip())
        if m:
            codes = [int(x, 16) for x in m.group(2).split()]
            if codes[0] < 0xF0 and letters & set(codes) and not ARGUMENT.match(m.group(1)):
                names.add(m.group(1))
    return names


def run_easy_chat():
    """Word lengths, duplicates, and easy_chat_vi.h in step with its sources."""
    r = subprocess.run([sys.executable, f"{ROOT}/tools/loc/build_vi_easy_chat.py", "--check"],
                       capture_output=True, text=True)
    return [] if r.returncode == 0 else [(0, (r.stdout + r.stderr).strip())]


def run_patterns():
    fails = []
    macros = reused_code_macros()
    esc_quote = re.compile(r'(?:\.string\s+"|_\(")(?:[^"\\]|\\.)*\\"')
    curly_open = re.compile(r'_\(“')
    curly_close = re.compile(r'”\)')
    for f in VI_TEXT:
        txt = open(f, encoding="utf-8").read()
        if esc_quote.search(txt):
            fails.append(f'{f}: escaped straight quote \\" in text (use curly “ ”)')
        if curly_open.search(txt) or curly_close.search(txt):
            fails.append(f"{f}: curly quote used as string delimiter")
        used = sorted(macros & set(re.findall(r"\{(\w+)\}", txt)))
        if used:
            fails.append(f"{f}: macro(s) whose codes the VI font reuses for letters: {', '.join(used)}")
    js = f"{ROOT}/src/data/items_vi.json"
    if glob.os.path.exists(js) and re.search(r"\\\\\\\\n", open(js, encoding="utf-8").read()):
        fails.append(f"{js}: double-escaped newline \\\\\\\\n (use \\\\n)")
    return fails


def run_fonts():
    # vi_font_layout.py is the source of truth for the glyph<->sheet mapping
    # (the small font is quadrant-packed, NOT a simple grid).
    sys.path.insert(0, f"{ROOT}/tools/loc")
    from vi_font_layout import sheet_xy, glyph_geom
    from PIL import Image
    fails = []
    # renderable bounds the engine actually draws (width px, rows): see text.c
    render = {"small": (8, 13), "normal": (16, 16), "male": (16, 16), "female": (16, 16)}
    for v, (rw, rh) in render.items():
        p = f"{ROOT}/graphics/fonts/vietnamese_{v}.png"
        if not glob.os.path.exists(p):
            continue
        px = Image.open(p).convert("P").load()
        gw, gh, n = glyph_geom(v)
        bad = 0
        for b in range(n):
            for gy in range(gh):
                for gx in range(gw):
                    if (gx >= rw or gy >= rh) and px[sheet_xy(v, b, gx, gy)] != 0:
                        bad += 1
        if bad:
            fails.append(f"vietnamese_{v}.png: {bad} ink px outside {rw}x{rh} renderable bounds")
    return fails


BRAILLE_CELLS = 208 // 16


def run_braille():
    path = "data/text/braille.vi.inc"
    return [f"{path}:{i}: {len(m[1])} letters, at most {BRAILLE_CELLS} fit: {m[1]}"
            for i, line in enumerate(open(f"{ROOT}/{path}", encoding="utf-8"), 1)
            for m in re.finditer(r'\.braille\s+"([^"$]*)\$?"', line) if len(m[1]) > BRAILLE_CELLS]


def main():
    ok = True
    for name, fn in [("width/glyphs", run_width), ("forbidden patterns", run_patterns),
                     ("Easy Chat words", run_easy_chat), ("braille", run_braille), ("font bounds", run_fonts)]:
        fails = fn()
        if fails:
            ok = False
            print(f"FAIL — {name}:")
            for x in fails:
                print(f"  {x if isinstance(x, str) else x[1]}")
        else:
            print(f"ok   — {name}")
    print("\nVI localization OK." if ok else "\nVI localization has issues (see above).")
    return 0 if ok else 1


if __name__ == "__main__":
    sys.exit(main())
