#!/usr/bin/env python3
"""Polish place names in the Vietnamese build: proper nouns -> French, concepts -> VI.

Operates ONLY on the contents of string literals, never on comments or tokens:
  - asm  .inc/.s : .string "..."
  - C    .h/.c   : _("...")
  - JSON .json   : "english"/"description_english": "..."

Rules (see translation/glossary/places.md):
  * City names (any form, incl. VN-translated) -> the French name alone.
  * Landmarks -> French place name from region_map_entry_strings_fr.h.
  * ROUTE <n> -> "đường <n>" (capitalised "Đường" at string start).
  * Gym phrasings normalised to "PHÒNG GYM <FR-CITY>".
  * Redundant concept words left next to an already-French name are removed.

Idempotent: safe to run repeatedly. Prints a per-file change count.
"""
import re
import sys

# --- French city names (canonical, may be multi-word) -----------------------
FR_CITIES = [
    "BOURG PALETTE", "JADIELLE", "ARGENTA", "AZURIA", "CARMIN SUR MER",
    "LAVANVILLE", "CÉLADOPOLE", "PARMANIE", "SAFRANIA", "CRAMOIS'ÎLE",
    "PLATEAU INDIGO",
]

# Ordered (longest / most specific first). Each (pattern, replacement) is applied
# with re.sub to the *inner text* of every string literal.
RULES = []


def add(pat, repl, flags=0):
    RULES.append((re.compile(pat, flags), repl))


# 0) Gym-leader terminology -> "THỦ LĨNH GYM" / "THỦ LĨNH" (before gym-building
#    rules so the building rule never corrupts a leader phrase). -------------
add(r"\bGYM LEADER\b", "THỦ LĨNH GYM")
add(r"\bCHỦ PHÒNG GYM\b", "THỦ LĨNH GYM")
add(r"\bTRƯỞNG GYM\b", "THỦ LĨNH GYM")
add(r"\bLEADER\b", "THỦ LĨNH")

# 1) Compound landmarks & buildings (before bare city names) ------------------
add(r"\bVIRIDIAN FOREST\b", "FORÊT DE JADE")
add(r"\bRỪNG VIRIDIAN\b", "FORÊT DE JADE")
add(r"\bCERULEAN CAVE\b", "GROTTE AZURÉE")
add(r"\bHANG CERULEAN\b", "GROTTE AZURÉE")
add(r"\bCELADON DEPT\. STORE\b", "GALERIE CÉLADOPOLE")
add(r"\bCELADON DEPT\.", "GALERIE CÉLADOPOLE")
add(r"\bSIÊU THỊ CELADON\b", "GALERIE CÉLADOPOLE")
add(r"\bCELADON MANSION\b", "BIỆT THỰ CÉLADOPOLE")
add(r"\bCERULEAN CAPE\b", "MŨI AZURIA")
add(r"\bVERMILION PORT\b", "CẢNG CARMIN SUR MER")
add(r"\bCẢNG VERMILION\b", "CẢNG CARMIN SUR MER")
add(r"\bPEWTER MUSEUM\b", "BẢO TÀNG ARGENTA")
add(r"\bBẢO TÀNG KHOA HỌC PEWTER\b", "BẢO TÀNG ARGENTA")
add(r"\bBẢO TÀNG PEWTER\b", "BẢO TÀNG ARGENTA")

add(r"\bMT\. MOON\b", "MONT SÉLÉNITE")
add(r"\bROCK TUNNEL\b", "TUNNEL ROCHEUX")
add(r"\bVICTORY ROAD\b", "ROUTE VICTOIRE")
add(r"\bDIGLETT'?S CAVE\b", "GROTTE TAUPIQUEUR")
add(r"\bSEAFOAM ISLANDS\b", "ÎLES ÉCUME")
add("\\bPOKéMON\x01LEAGUE\\b", "LIGUE\x01POKéMON")  # split across a line break
add(r"\bPOKéMON LEAGUE\b", "LIGUE POKéMON")
add(r"\bLEAGUE\b", "LIGUE")                       # bare "League" -> "Ligue"
add(r"\bPOKéMON TOWER\b", "TOUR POKéMON")
add(r"\bPOKéMON MANSION\b", "MANOIR POKéMON")
add(r"\bTRAINER TOWER\b", "TOUR DRESSEUR")
add(r"\bBERRY FOREST\b", "FORÊT BAIES")
add(r"\bKINDLE ROAD\b", "ROUTE FLAMME")
add(r"\bGOLDENROD CITY\b", "DOUBLONVILLE")
add(r"\bGOLDENROD\b", "DOUBLONVILLE")
add(r"\bMOON STONES\b", "ĐÁ MẶT TRĂNG")
add(r"\bMOON STONE\b", "ĐÁ MẶT TRĂNG")
add(r"\bTOWN MAP\b", "BẢN ĐỒ THÀNH PHỐ")
add(r"\bSILPH CO\. HEAD OFFICE\b", "SIÈGE SILPH SARL")
add(r"\bSILPH CO\.", "SILPH SARL")
add(r"\bS\.S\. ANNE\b", "OCÉANE")
add(r"\bSAFARI ZONE\b", "PARC SAFARI")
add(r"\bPOWER PLANT\b", "CENTRALE")
add(r"\bUNDERGROUND PATH\b", "SOUTERRAIN")
add(r"\bROCKET HIDEOUT\b", "REPAIRE ROCKET")
add(r"\bROCKET WAREHOUSE\b", "ENTREPÔT ROCKET")
add(r"\bNAVEL ROCK\b", "ROC NOMBRIL")
add(r"\bBIRTH ISLAND\b", "ÎLE NAISSANCE")
add(r"\bGAME CORNER\b", "CASINO")
add(r"\bBIKE SHOP\b", "CỬA HÀNG XE ĐẠP")

# Badge names are proper nouns -> official French (uppercase, like the table).
BADGE_FR = {
    "BOULDER": "ROCHE", "CASCADE": "CASCADE", "THUNDER": "FOUDRE",
    "RAINBOW": "PRISME", "SOUL": "ÂME", "MARSH": "MARAIS",
    "VOLCANO": "VOLCAN", "EARTH": "TERRE",
}
for en, fr in BADGE_FR.items():
    add(rf"\b{en}BADGE\b", f"BADGE {fr}")   # "BOULDERBADGE"
    add(rf"\b{en} BADGE\b", f"BADGE {fr}")  # "BOULDER BADGE"

# Building/shop concepts: Vietnamese concept word + (kept) POKéMON brand.
add(r"\bPOKéMON CENTER\b", "TRUNG TÂM POKéMON")
add(r"\bPOKéMON MART\b", "CỬA HÀNG POKéMON")
add(r"\bBERRY POUCH\b", "TÚI QUẢ")
add(r"\bBERRY POWDER\b", "BỘT QUẢ")
add(r"\bBERRY CRUSHER\b", "MÁY NGHIỀN QUẢ")
add(r"\bBERRY CRUSH\b", "NGHIỀN QUẢ")
add(r"\bCOIN CASE\b", "HỘP XU")

# Numbered islands are a general concept (like routes) -> Vietnamese "đảo số <n>"
ISLE_NUM = {"ONE": "1", "TWO": "2", "THREE": "3", "FOUR": "4",
            "FIVE": "5", "SIX": "6", "SEVEN": "7"}
for word, num in ISLE_NUM.items():
    add(rf"\b{word} ISLAND\b", f"đảo số {num}")
# Sevii archipelago: concept "quần đảo" + proper-noun "Sevii"
add("\\bSEVII\x01ISLANDS\\b", "quần đảo\x01Sevii")  # split across a line break
add(r"\bSEVII ISLANDS\b", "quần đảo Sevii")

# 2) Cities (VN-translated form, then EN suffixed, then bare) -----------------
CITY = [
    ("PALLET", "BOURG PALETTE", "TOWN", "THỊ TRẤN"),
    ("VIRIDIAN", "JADIELLE", "CITY", "THÀNH PHỐ"),
    ("PEWTER", "ARGENTA", "CITY", "THÀNH PHỐ"),
    ("CERULEAN", "AZURIA", "CITY", "THÀNH PHỐ"),
    ("VERMILION", "CARMIN SUR MER", "CITY", "THÀNH PHỐ"),
    ("LAVENDER", "LAVANVILLE", "TOWN", "THỊ TRẤN"),
    ("CELADON", "CÉLADOPOLE", "CITY", "THÀNH PHỐ"),
    ("FUCHSIA", "PARMANIE", "CITY", "THÀNH PHỐ"),
    ("SAFFRON", "SAFRANIA", "CITY", "THÀNH PHỐ"),
]
for en, fr, suf, vn in CITY:
    add(rf"\b{vn} {en}\b", fr)            # "THÀNH PHỐ CERULEAN"
    add(rf"\b{en} {suf}\b", fr)           # "CERULEAN CITY"
    add(rf"\b{en}\b", fr)                 # bare "CERULEAN"
# Cinnabar (island) & Indigo (plateau)
add(r"\bĐẢO CINNABAR\b", "CRAMOIS'ÎLE")
add(r"\bCINNABAR ISLAND\b", "CRAMOIS'ÎLE")
add(r"\bCINNABAR\b", "CRAMOIS'ÎLE")
add(r"\bCAO NGUYÊN INDIGO\b", "PLATEAU INDIGO")
add(r"\bINDIGO PLATEAU\b", "PLATEAU INDIGO")
add(r"(?<!PLATEAU )\bINDIGO\b", "PLATEAU INDIGO")  # lookbehind: avoid re-match

# 3) Cleanup: redundant concept words next to an already-French city ----------
FR_ALT = "|".join(re.escape(c) for c in FR_CITIES + ["CRAMOIS'ÎLE"])
add(rf"\b({FR_ALT}) (?:CITY|TOWN|ISLAND)\b", r"\1")          # space-separated
add(f"\\b({FR_ALT})\x01(?:CITY|TOWN|ISLAND) ?", "\\1\x01")   # line-split (keep \n)
add(rf"\b(THÀNH PHỐ|THỊ TRẤN|ĐẢO) ({FR_ALT})\b", r"\2")

# 4) Gym normalisation -> "PHÒNG GYM <FR>" (lookbehind guards re-match) -------
add(rf"\bPHÒNG GYM POKéMON ({FR_ALT})\b", r"PHÒNG GYM \1")
add(rf"(?<!PHÒNG )(?<!LĨNH )\bGYM POKéMON ({FR_ALT})\b", r"PHÒNG GYM \1")
add(rf"\b({FR_ALT}) POKéMON GYM\b", r"PHÒNG GYM \1")
add(rf"(?<!LĨNH )\b({FR_ALT}) GYM\b", r"PHÒNG GYM \1")
add(rf"(?<!PHÒNG )(?<!LĨNH )\bGYM ({FR_ALT})\b", r"PHÒNG GYM \1")

# 5) ROUTE -> đường ("Đường" at string start; lowercase after a \n line-break)
def routes(text):
    # Operates after line-break tokens have been swapped for sentinels, so the
    # leading \b works even when a route opens a wrapped line.
    text = re.sub(r"^(\s*)ROUTES?\b", r"\1Đường", text)
    text = re.sub(r"\bROUTES?\b", "đường", text)
    # Capitalise "đảo số"/"quần đảo" when they open the string (sign/label)
    text = re.sub(r"^(\s*)đảo số", r"\1Đảo số", text)
    text = re.sub(r"^(\s*)quần đảo", r"\1Quần đảo", text)
    # Common concept nouns -> Vietnamese (capitalised when opening the string)
    text = re.sub(r"^(\s*)TRAINERS?\b", r"\1Huấn luyện viên", text)
    text = re.sub(r"\bTRAINERS?\b", "huấn luyện viên", text)
    text = re.sub(r"^(\s*)HLV\b", r"\1Huấn luyện viên", text)  # expand abbrev.
    text = re.sub(r"\bHLV\b", "huấn luyện viên", text)
    # Generic "badge" -> huy hiệu, but NOT the French badge proper names
    # ("BADGE ROCHE", "BADGE FOUDRE", ...).
    _bw = r"(?! (?:ROCHE|CASCADE|FOUDRE|PRISME|ÂME|MARAIS|VOLCAN|TERRE)\b)"
    text = re.sub(rf"^(\s*)BADGES?\b{_bw}", r"\1Huy hiệu", text)
    text = re.sub(rf"\bBADGES?\b{_bw}", "huy hiệu", text)
    text = re.sub(r"\bBAG\b", "TÚI", text)
    # Remaining concept nouns -> Vietnamese
    text = re.sub(r"\bBERRY\b", "QUẢ", text)
    text = re.sub(r"\bCENTER\b", "TRUNG TÂM", text)
    text = re.sub(r"\bMART\b", "CỬA HÀNG", text)
    text = re.sub(r"\bCOINS?\b", "XU", text)
    text = re.sub(r"\bBOX\b", "HỘP", text)
    return text


LITERAL = {
    ".inc": re.compile(r'(\.string\s+")((?:[^"\\]|\\.)*)(")'),
    ".s":   re.compile(r'(\.string\s+")((?:[^"\\]|\\.)*)(")'),
    ".h":   re.compile(r'(_\(")((?:[^"\\]|\\.)*)("\))'),
    ".c":   re.compile(r'(_\(")((?:[^"\\]|\\.)*)("\))'),
}
JSON_FIELD = re.compile(r'("(?:english|description_english)":\s*")((?:[^"\\]|\\.)*)(")')


# --- Inline entity names: Pokémon -> French, moves -> Vietnamese -------------
# Built from the name tables so they stay in sync. Applied as a single
# longest-match alternation per category (uppercase whole-word).
ENTRY_KV = re.compile(r'\[(\w+)\]\s*=\s*_\("((?:[^"\\]|\\.)*)"\)')


def _load(path):
    try:
        text = open(path, encoding="utf-8").read()
    except FileNotFoundError:
        return {}
    return {k: v for k, v in ENTRY_KV.findall(text)}


def _build_name_regex(src_map, dst_map):
    """{EN word -> translated} for keys present in both whose values differ and
    whose EN value is a plain ASCII-uppercase name (skip placeholders)."""
    m = {}
    for key, en in src_map.items():
        dst = dst_map.get(key)
        if not dst or dst == en:
            continue
        if not re.fullmatch(r"[A-Z0-9 .'♀♂-]+", en):
            continue  # skip "??????????", "-$$$$$$", empty, etc.
        if not re.search(r"[A-Z]", en):
            continue
        m[en] = dst
    if not m:
        return None, {}
    alt = "|".join(re.escape(k) for k in sorted(m, key=len, reverse=True))
    return re.compile(rf"(?<![A-Za-z0-9])(?:{alt})(?![A-Za-z0-9])"), m


_SP_EN = _load("src/data/text/species_names.h")
_SP_FR = _load("src/data/text/species_names_fr.h")
_MV_EN = _load("src/data/text/move_names.h")
_MV_VI = _load("src/data/text/move_names_vi.h")
SPECIES_RE, SPECIES_MAP = _build_name_regex(_SP_EN, _SP_FR)
MOVE_RE, MOVE_MAP = _build_name_regex(_MV_EN, _MV_VI)

# Pokémon types are a general concept -> Vietnamese (matches gTypeNames in
# type_names_vi.h). Uppercase, like the table. Applied BEFORE moves so the
# type "PSYCHIC"->SIÊU wins over the move "PSYCHIC"->TÂM LINH in type contexts.
TYPE_MAP = {
    "NORMAL": "THƯỜNG", "FIGHTING": "ĐẤU", "FLYING": "BAY", "POISON": "ĐỘC",
    "GROUND": "ĐẤT", "ROCK": "ĐÁ", "BUG": "SÂU", "GHOST": "MA", "STEEL": "THÉP",
    "FIRE": "LỬA", "WATER": "NƯỚC", "GRASS": "CỎ", "ELECTRIC": "ĐIỆN",
    "PSYCHIC": "SIÊU", "ICE": "BĂNG", "DRAGON": "RỒNG", "DARK": "TỐI",
}
TYPE_RE = re.compile(
    r"(?<![A-Za-z0-9])(?:%s)(?![A-Za-z0-9])"
    % "|".join(sorted(TYPE_MAP, key=len, reverse=True)))

# Swap two-char line-break tokens (\n \p \l \c) for single non-word sentinels so
# that a leading \b is not defeated by the trailing "n"/"p"/"l" of the token.
SENT = {"\\n": "\x01", "\\p": "\x02", "\\l": "\x03", "\\c": "\x04"}


BRACE = re.compile(r"\{[^}]*\}")


def transform(s):
    # Mask {...} formatting tokens so rules never edit token internals like
    # {COLOR DARK_GRAY} or {FONT_NORMAL} (the type/name regexes match across '_').
    toks = []

    def _mask(m):
        toks.append(m.group(0))
        return f"\x05{len(toks) - 1}\x05"

    s = BRACE.sub(_mask, s)
    for tok, sent in SENT.items():
        s = s.replace(tok, sent)
    for pat, repl in RULES:
        s = pat.sub(repl, s)
    s = routes(s)
    if SPECIES_RE:
        s = SPECIES_RE.sub(lambda m: SPECIES_MAP[m.group(0)], s)
    s = TYPE_RE.sub(lambda m: TYPE_MAP[m.group(0)], s)  # before moves (PSYCHIC)
    if MOVE_RE:
        s = MOVE_RE.sub(lambda m: MOVE_MAP[m.group(0)], s)
    for tok, sent in SENT.items():
        s = s.replace(sent, tok)
    s = re.sub(r"\x05(\d+)\x05", lambda m: toks[int(m.group(1))], s)
    return s


def process(path):
    text = open(path, encoding="utf-8").read()
    n = [0]

    def sub(m):
        inner = m.group(2)
        new = transform(inner)
        if new != inner:
            n[0] += 1
        return m.group(1) + new + m.group(3)

    if path.endswith(".json"):
        out = JSON_FIELD.sub(sub, text)
    else:
        ext = "." + path.rsplit(".", 1)[-1]
        pat = LITERAL.get(ext)
        if not pat:
            return 0
        out = pat.sub(sub, text)
    if out != text:
        open(path, "w", encoding="utf-8").write(out)
    return n[0]


def main():
    total = 0
    for path in sys.argv[1:]:
        c = process(path)
        if c:
            print(f"  {c:>3}  {path}")
            total += c
    print(f"TOTAL string literals changed: {total}")


if __name__ == "__main__":
    main()
