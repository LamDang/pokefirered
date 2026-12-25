#!/usr/bin/env python3
"""Make src/strings.c language-switchable and seed src/strings_vi.h.

strings.c holds ~1300 inline `const u8 gText_*[] = _("...")` definitions plus two
mid-file includes. To allow a Vietnamese build without forking link symbols, we:
  - copy the body (everything after the two leading #includes) into src/strings_vi.h
    (lives in src/ so its includer-relative #includes resolve identically), and
  - wrap strings.c so the VI build pulls strings_vi.h instead of the English body.

strings_vi.h starts as a verbatim English copy (so the VI build always links);
entries are then translated to Vietnamese in place, incrementally.

Idempotent: re-running refreshes nothing if already wrapped.
"""
PROLOGUE_END = '#include "strings.h"'
GUARD = '#include "strings_vi.h"'


def main():
    path = "src/strings.c"
    lines = open(path, encoding="utf-8").read().split("\n")
    if any(GUARD in l for l in lines):
        print("strings.c already wrapped; leaving strings_vi.h as-is")
        return
    # find end of prologue (the line with strings.h include)
    idx = next(i for i, l in enumerate(lines) if l.strip() == PROLOGUE_END)
    prologue = lines[: idx + 1]
    body = lines[idx + 1:]

    open("src/strings_vi.h", "w", encoding="utf-8").write("\n".join(body).lstrip("\n"))

    new = (
        "\n".join(prologue)
        + "\n\n#if GAME_LANGUAGE == LANGUAGE_VIETNAMESE\n"
        + GUARD + "\n"
        + "#else\n"
        + "\n".join(body).lstrip("\n")
        + "\n#endif\n"
    )
    open(path, "w", encoding="utf-8").write(new)
    print(f"wrote src/strings_vi.h ({len(body)} lines) and wrapped {path}")


if __name__ == "__main__":
    main()
