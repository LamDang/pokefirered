#!/usr/bin/env python3
"""Re-wrap VI Pokédex flavor text into <=3 lines, each <= budget px.

The dex flavor box is 240px wide and centered, 3 visual lines tall (VI line
height 16px). This rewraps each `const u8 g*PokedexText[] = _( ... );` block so
every visual line fits, WITHOUT changing the words (only where \n falls).

Entries whose words cannot fit in 3 lines at the budget are left untouched and
listed on stderr — those need rewording (shortening), not just re-wrapping.

Usage: python3 tools/loc/rewrap_pokedex.py [--budget 224] [--apply]
       (without --apply it's a dry run that only reports)
"""
import importlib.util, re, sys

ROOT = __file__.rsplit("/tools/", 1)[0]
spec = importlib.util.spec_from_file_location("cw", f"{ROOT}/tools/loc/check_widths.py")
cw = importlib.util.module_from_spec(spec); spec.loader.exec_module(cw)

PATH = f"{ROOT}/src/data/pokemon/pokedex_text_vi.h"
BUDGET = 224
APPLY = "--apply" in sys.argv
for i, a in enumerate(sys.argv):
    if a == "--budget":
        BUDGET = int(sys.argv[i + 1])

W = lambda s: cw.line_width(s)[0]


def greedy_lines(words, budget):
    out, cur = [], ""
    for w in words:
        t = (cur + " " + w).strip()
        if W(t) <= budget:
            cur = t
        else:
            if cur:
                out.append(cur)
            cur = w
    if cur:
        out.append(cur)
    return out


def balanced(words, n, budget):
    """Split words into exactly n lines minimizing the widest line (DP). Returns
    the line list if every line fits budget, else None."""
    m = len(words)
    if n > m:
        n = m
    # prefix segment widths: width of words[i..j) joined by spaces
    def seg(i, j):
        return W(" ".join(words[i:j]))
    INF = float("inf")
    # dp[k][i] = min achievable max-width splitting words[i:] into k lines
    dp = [[INF] * (m + 1) for _ in range(n + 1)]
    nxt = [[m] * (m + 1) for _ in range(n + 1)]
    dp[0][m] = 0
    for k in range(1, n + 1):
        for i in range(m - 1, -1, -1):
            for j in range(i + 1, m + 1):
                w = seg(i, j)
                if w > budget:
                    continue
                cand = max(w, dp[k - 1][j])
                if cand < dp[k][i]:
                    dp[k][i] = cand
                    nxt[k][i] = j
    if dp[n][0] == INF:
        return None
    lines, i, k = [], 0, n
    while k > 0:
        j = nxt[k][i]
        lines.append(" ".join(words[i:j]))
        i, k = j, k - 1
    return lines


def fit(text, budget):
    words = text.split()
    g = greedy_lines(words, budget)
    n = len(g)
    if n > 3:
        return None  # needs rewording
    bal = balanced(words, n, budget)
    return bal if bal else g


def main():
    raw = open(PATH, encoding="utf-8").read()
    sym_re = re.compile(r'(const u8 (g\w*PokedexText\w*)\[\]\s*=\s*_\()(.*?)(\);)', re.S)
    need_reword = []
    out = []
    last = 0
    for m in sym_re.finditer(raw):
        name = m.group(2)
        body = m.group(3)
        parts = cw.QUOTED.findall(body)
        text = re.sub(r"\s+", " ", " ".join(parts)
                      .replace("\\n", " ").replace("\\p", " ").replace("\\l", " ")).strip()
        if name.endswith("Unused") or not text:
            continue
        lines = fit(text, BUDGET)
        if lines is None:
            need_reword.append((name, max(W(x) for x in greedy_lines(text.split(), BUDGET))))
            continue
        # rebuild the _() body, indented like the file (4 spaces)
        new_body = "\n" + "\n".join(
            f'    "{ln}' + ('\\n"' if i < len(lines) - 1 else '"')
            for i, ln in enumerate(lines))
        out.append(raw[last:m.start(3)])
        out.append(new_body)
        last = m.end(3)
    out.append(raw[last:])
    result = "".join(out)
    if APPLY:
        open(PATH, "w", encoding="utf-8").write(result)
        print(f"applied: rewrapped, {len(need_reword)} entries still need rewording")
    else:
        print(f"dry run: {len(need_reword)} entries need rewording (>3 lines @ {BUDGET}px)")
    for n, w in need_reword:
        print(f"  REWORD {n} (worst line {w}px)", file=sys.stderr)


if __name__ == "__main__":
    main()
