# Proper-noun glossary (English → French)

The single source of truth for proper nouns in the Vietnamese build, which shows
**Pokémon and proper names in French**. Use these spellings consistently when
translating dialogue ([data/maps/*/text.inc](../../data/maps), scripts) and UI
([src/strings.c](../../src/strings.c)). Pokémon names and place names are already
applied in code (`species_names_fr.h`, `region_map_entry_strings_fr.h`); this file
mainly covers **character names**, which are hardcoded throughout dialogue.

## Characters (official French FireRed)

| English | French | Notes |
|---|---|---|
| OAK / PROF. OAK | CHEN / GS. CHEN | Professeur Chen; the title is a concept word → Vietnamese GS. |
| BROCK | PIERRE | Pewter gym leader |
| MISTY | ONDINE | Cerulean |
| LT. SURGE | MAJOR BOB | Vermilion |
| ERIKA | ERIKA | Celadon |
| KOGA | KOGA | Fuchsia |
| SABRINA | MORGANE | Saffron |
| BLAINE | AUGUSTE | Cinnabar |
| GIOVANNI | GIOVANNI | Viridian / Rocket boss |
| LORELEI | OLGA | Elite Four |
| BRUNO | ALDO | Elite Four |
| AGATHA | AGATHA | Elite Four |
| LANCE | PETER | Elite Four |
| BILL | LÉO | PC inventor (verified, Poképédia) |
| DAISY | NINA | Oak's granddaughter, Nina Chen (verified; *not* Aurore) |
| MR. FUJI | ÔNG FUJI | French "M. Fuji"; the title is a concept word → Vietnamese ÔNG |
| MR. PSYCHIC | ÔNG PSY | French "M. Psy" |
| COPYCAT | COPIEUSE | |
| CELIO | CILÉO | |
| LOSTELLE | LOSTELLE | unchanged |
| GIDEON | GÉDÉON | |
| SELPHY | THEMIS | (butler SEBASTIAN unchanged) |
| BRAWLY | BASTIEN | Hoenn, mentioned in berry/Eon text |
| STEVEN | PIERRE ROCHARD | |
| LANETTE | ANNETTE | |
| GARY / rival | (player-named) | `{RIVAL}` is set by the player; do not hardcode |
| TEAM ROCKET | TEAM ROCKET | unchanged |

Default naming-screen choices use the French FRLG lists (RED/GREEN/LEAF/FIRE,
rival YAN/MAËL/DAVY or DANNY/GURVAN/GONTRAN, etc.) — see `data/text/new_game_intro.vi.inc`.

## Badges, berries, organisations (official French)

- Badges: **HUY HIỆU** + French name — ROCHE, CASCADE, FOUDRE, PRISME, ÂME, MARAIS, VOLCAN, TERRE.
- Berries: **QUẢ** + French name — CERIZ, MARON, PÊCHA, FRAIVE, WILLIA, MEPO, ORAN, KIKA, PRINE,
  SITRUS, FIGUY, WIKI, MAGO, GOWAV, PAPAYA, FRAMBY, REMU, NANAB, REPOI, NANANA, GRENA, ALGA,
  QUALOT, LONME, RÉSIN, TAMATO, SIAM, MANGOU, RABUTA, TRONCI, KIWAN, PALMA, STEKPA, DURIN, MYRTE,
  LICHII, LINGAN, SAILAK, PITAYE, ABRIKO, LANSAT, FRISTA, ENIGMA.
- SILPH CO. → SYLPHE SARL (SILPH SCOPE → KÍNH SYLPHE); DEVON CORP. → DEVON SARL;
  SEAGALLOP → FLÈCHE DES MERS; POKéMON JOURNAL → JOURNAL POKéMON; Mr. Fuji's
  POKéMON HOUSE → MAISON POKéMON.

Sources: Poképédia (pokepedia.fr) pages for each name, checked 2026-12.

## Poké Ball types (official French FireRed)

Ball type names are **proper nouns** — keep the French name, do **not** translate
to Vietnamese. Applied in [src/data/items_vi.json](../../src/data/items_vi.json)
(`english` field, regenerates `items_vi.h`). UPPERCASE to match item-name casing.

| English | French | Notes |
|---|---|---|
| MASTER BALL | MASTER BALL | unchanged |
| ULTRA BALL | HYPER BALL | |
| GREAT BALL | SUPER BALL | |
| POKé BALL | POKé BALL | keeps the é glyph; unchanged |
| SAFARI BALL | SAFARI BALL | unchanged |
| NET BALL | FILET BALL | |
| DIVE BALL | SCUBA BALL | |
| NEST BALL | FAIBLO BALL | |
| REPEAT BALL | BIS BALL | |
| TIMER BALL | CHRONO BALL | |
| LUXURY BALL | LUXE BALL | |
| PREMIER BALL | HONOR BALL | |

Descriptions stay Vietnamese, but a ball named inside another ball's description
uses its French name too (e.g. HYPER BALL's text references SUPER BALL).

## Conventions
- "POKéMON" keeps the é glyph; do not translate to Vietnamese.
- Poké Ball **type names** are French proper nouns (table above); never translated.
- "TM"/"HM"/"PP"/"HP" are kept as-is (these are UI tokens, not translated).
- Character names are UPPERCASE in dialogue when the original is uppercase
  (e.g. `OAK:` → `CHEN:`).
- Placeholders (`{PLAYER}`, `{RIVAL}`, `{STR_VAR_1}`, …) are never translated.

## Status
- Cities/towns/landmarks: applied in `region_map_entry_strings_fr.h` (some Sevii
  minor-area names are faithful translations pending official confirmation).
- Pokémon: applied in `species_names_fr.h` (authoritative, from PokeAPI).
- Characters: **reference only so far** — applied per-string during dialogue/UI
  translation. Entries marked **verify** need confirmation against French FireRed.
