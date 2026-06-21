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
| OAK / PROF. OAK | CHEN / PROF. CHEN | Professeur Chen |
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
| BILL | LÉO | PC inventor — **verify** |
| DAISY | AURORE | Oak's granddaughter — **verify** (used by wave-2 dialogue) |
| GARY / rival | (player-named) | `{RIVAL}` is set by the player; do not hardcode |
| TEAM ROCKET | TEAM ROCKET | unchanged |

## Conventions
- "POKéMON" keeps the é glyph; do not translate to Vietnamese.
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
