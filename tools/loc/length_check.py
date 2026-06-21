#!/usr/bin/env python3
"""Report name-table entries whose ENCODED byte length exceeds a limit.

Length must be measured in game bytes after preproc (each precomposed Vietnamese
letter = 1 byte, but tokens like {PKMN} expand to 2 bytes, etc.), not source
characters. We feed every string through the real preproc with charmap_vi and
count bytes up to (not including) the 0xFF terminator.

Usage:
    tools/loc/length_check.py <limit> <file.h> [more files...]
e.g. tools/loc/length_check.py 12 src/data/text/move_names_vi.h
"""
import re
import subprocess
import sys
import tempfile

PREPROC = "tools/preproc/preproc"
CHARMAP = "charmap_vi.txt"
ENTRY = re.compile(r'(\[[^\]]+\]|\bs\w+|\bg\w+)\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')


def main():
    limit = int(sys.argv[1])
    over = []
    for path in sys.argv[2:]:
        text = open(path, encoding="utf-8").read()
        entries = ENTRY.findall(text)
        if not entries:
            continue
        # Build one .c with all literals in order, preproc, read byte arrays.
        with tempfile.NamedTemporaryFile("w", suffix=".c", delete=False) as fp:
            for i, (_k, s) in enumerate(entries):
                fp.write(f'const u8 e{i}[] = _("{s}");\n')
            tmp = fp.name
        out = subprocess.run([PREPROC, tmp, CHARMAP], capture_output=True, text=True)
        if out.returncode != 0:
            print(f"PREPROC ERROR in {path}:\n{out.stderr}", file=sys.stderr)
            return 1
        arrays = re.findall(r"\{([^}]*)\}", out.stdout)
        for (key, s), arr in zip(entries, arrays):
            n = len([b for b in arr.split(",") if b.strip()])
            blen = n - 1 if n else 0   # drop the 0xFF terminator
            if blen > limit:
                over.append((path, key, s, blen))
    if over:
        print(f"OVER LIMIT ({limit}):  {len(over)} entries")
        for path, key, s, blen in over:
            print(f"  {blen:>3}  {key:<28} {s!r}  ({path.split('/')[-1]})")
    else:
        print(f"OK: all entries within {limit} bytes")
    return 0


if __name__ == "__main__":
    sys.exit(main())
