#!/usr/bin/env python3
"""Check that Vietnamese/French localized strings fit the fixed-size buffers
they are copied into.

This guards against the class of bug where a localized string is longer than
its English original and overflows a fixed buffer with no bounds check. Two
flavours:

  * Fixed name arrays (gMoveNames[][MOVE_NAME_LENGTH+1], item name[14], ...):
    an over-long string drops its EOS terminator at build time -> later reads
    run past the array.

  * Runtime StringCopy into gStringVarN: e.g. bufferstdstring copies a pocket
    name into gStringVar3. An over-long string overflows the buffer and, because
    StringExpandPlaceholders writes its output into the adjacent gStringVar4,
    sends the expansion into an infinite loop -> memory corruption -> crash.
    (This is what crashed when receiving OAK's Parcel: "NGĂN VẬT PHẨM QUAN
    TRỌNG" = 24 chars into the stock 20-byte gStringVar3.)

Exit status is non-zero if any string does not fit, so it can gate the build/CI.
"""
import os, re, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))


def build_encoder(charmap_path):
    """token -> number of bytes it encodes to, from charmap_vi.txt."""
    table = {}
    for line in open(charmap_path, encoding="utf-8"):
        s = line.split("@")[0].strip()
        m = re.match(r"'(.+)'\s*=\s*((?:[0-9A-Fa-f]{2}\s*)+)$", s)
        if m:
            table[m.group(1)] = len(m.group(2).split())
        m = re.match(r"([A-Z_0-9]+)\s*=\s*((?:[0-9A-Fa-f]{2}\s*)+)$", s)
        if m:
            table["{%s}" % m.group(1)] = len(m.group(2).split())
    return table


def encoded_len(s, table):
    """Bytes emitted for the string body (the assembler appends one EOS after)."""
    n = i = 0
    while i < len(s):
        c = s[i]
        if c == "{":
            j = s.find("}", i)
            tok = s[i : j + 1] if j >= 0 else s[i:]
            key = "{%s}" % tok[1:-1].split()[0] if j >= 0 else tok
            n += table.get(key, 2)  # unknown control code: assume 2 bytes
            i = j + 1 if j >= 0 else len(s)
        else:
            n += table.get(c, 1)
            i += 1
    return n


def read_constant(name, *headers):
    for h in headers:
        for line in open(os.path.join(ROOT, h), encoding="utf-8"):
            m = re.match(r"\s*#define\s+%s\s+(\d+)" % re.escape(name), line)
            if m:
                return int(m.group(1))
    raise KeyError(name)


def gstringvar_min():
    """Smallest of the gStringVar1/2/3 buffers in the active (VI) build."""
    txt = open(os.path.join(ROOT, "src/string_util.c"), encoding="utf-8").read()
    # take the LANGUAGE_VIETNAMESE branch sizes
    vi = txt.split("LANGUAGE_VIETNAMESE", 1)[-1].split("#else", 1)[0]
    sizes = [int(x) for x in re.findall(r"gStringVar[123]\[(\d+)\]", vi)]
    return min(sizes) if sizes else 20


def parse_table(path):
    """[CONSTANT] = _("...") name-table entries -> list of strings.

    Matches only bracketed enum-indexed initializers (the actual name arrays),
    not standalone `sFooDescription[] = _("...")` definitions that may share the
    file (those have their own buffers and must not be checked here).
    """
    return re.findall(r'\[\s*[A-Z_][A-Z0-9_]*\s*\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)',
                      open(path, encoding="utf-8").read())


def parse_named(path):
    """gFoo[] = _("...") definitions -> {name: string}."""
    return dict(
        re.findall(r'(gText_[A-Za-z0-9_]+)\[\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)',
                   open(path, encoding="utf-8").read())
    )


def main():
    table = build_encoder(os.path.join(ROOT, "charmap_vi.txt"))
    GLOBAL = "include/constants/global.h"
    BATTLE = "include/battle_main.h"
    GV = gstringvar_min()

    failures = []

    def check(label, strings, capacity):
        """capacity = array size in bytes (must hold body + 1 EOS)."""
        worst = 0
        for s in strings:
            need = encoded_len(s, table) + 1  # +1 for the appended EOS
            worst = max(worst, need)
            if need > capacity:
                failures.append((label, s, need, capacity))
        print("  %-34s cap=%2d  worst-needed=%2d  %s"
              % (label, capacity, worst, "OK" if worst <= capacity else "FAIL"))

    print("Fixed name arrays (need body+EOS <= array width):")
    check("Type names",   parse_table("src/data/text/type_names_vi.h"),
          read_constant("TYPE_NAME_LENGTH", BATTLE) + 1)
    check("Move names",   parse_table("src/data/text/move_names_vi.h"),
          read_constant("MOVE_NAME_LENGTH", GLOBAL) + 1)
    check("Ability names", parse_table("src/data/text/abilities_vi.h"),
          read_constant("ABILITY_NAME_LENGTH", BATTLE) + 1)
    check("Species names (FR)", parse_table("src/data/text/species_names_fr.h"),
          read_constant("POKEMON_NAME_LENGTH", GLOBAL) + 1)
    check("Item names",   re.findall(r'"english":\s*"((?:[^"\\]|\\.)*)"',
                                     open(os.path.join(ROOT, "src/data/items_vi.json"), encoding="utf-8").read()),
          read_constant("ITEM_NAME_LENGTH", GLOBAL))  # name[ITEM_NAME_LENGTH], EOS included

    print("\nStrings copied into gStringVar at runtime (need body+EOS <= %d):" % GV)
    std = parse_named("src/strings_vi.h")
    # the std-string pointers that bufferstdstring can copy into a gStringVar
    ptr_src = open(os.path.join(ROOT, "src/script_menu.c"), encoding="utf-8").read()
    ptr_names = re.findall(r"gText_[A-Za-z0-9_]+", ptr_src.split("gStdStringPtrs[]", 1)[-1].split("};", 1)[0])
    check("gStdStringPtrs entries", [std[n] for n in ptr_names if n in std], GV)

    if failures:
        print("\nFAIL: %d string(s) overflow their buffer:" % len(failures))
        for label, s, need, cap in failures:
            print("  [%s] needs %d bytes, buffer is %d: %r" % (label, need, cap, s))
        return 1
    print("\nAll localized strings fit their buffers.")
    return 0


if __name__ == "__main__":
    sys.exit(main())
