# Place-name glossary (→ French proper noun, Vietnamese concept word)

Source of truth for **place names in the Vietnamese build**. Rule from the user:

> all proper noun of pokemon and place is in French, all the general concept is in Vietnamese.

So a place name = **Vietnamese concept word + French proper noun**, e.g. "Cerulean Gym"
→ `PHÒNG GYM AZURIA`, "Route 1" → `đường 1`. The French proper noun is canonical
(matches [region_map_entry_strings_fr.h](../../src/data/region_map/region_map_entry_strings_fr.h)).
Keep place names UPPERCASE when the original/surrounding proper-noun style is uppercase
(the game renders proper nouns uppercase: POKéMON, CHEN, …).

## Cities / towns (use the French name ALONE — it already denotes the city)
Drop the English `CITY`/`TOWN`/`ISLAND`/`PLATEAU` suffix; do **not** add a Vietnamese
"thành phố/thị trấn/đảo" word (the French name is self-contained, like "Paris").

| English (any form, incl. VN-translated) | French |
|---|---|
| PALLET TOWN / PALLET / THỊ TRẤN PALLET | BOURG PALETTE |
| VIRIDIAN CITY / VIRIDIAN / THÀNH PHỐ VIRIDIAN | JADIELLE |
| PEWTER CITY / PEWTER / THÀNH PHỐ PEWTER | ARGENTA |
| CERULEAN CITY / CERULEAN / THÀNH PHỐ CERULEAN | AZURIA |
| VERMILION CITY / VERMILION / THÀNH PHỐ VERMILION | CARMIN SUR MER |
| LAVENDER TOWN / LAVENDER / THỊ TRẤN LAVENDER | LAVANVILLE |
| CELADON CITY / CELADON / THÀNH PHỐ CELADON | CÉLADOPOLE |
| FUCHSIA CITY / FUCHSIA / THÀNH PHỐ FUCHSIA | PARMANIE |
| SAFFRON CITY / SAFFRON / THÀNH PHỐ SAFFRON | SAFRANIA |
| CINNABAR ISLAND / CINNABAR / ĐẢO CINNABAR | CRAMOIS'ÎLE |
| INDIGO PLATEAU / INDIGO / CAO NGUYÊN INDIGO | PLATEAU INDIGO |

## Landmarks (full French place name from region map)
| English / VN-translated | French |
|---|---|
| VIRIDIAN FOREST / RỪNG VIRIDIAN | FORÊT DE JADE |
| MT. MOON | MONT SÉLÉNITE |
| ROCK TUNNEL | GROTTE |
| CERULEAN CAVE / HANG CERULEAN | CAVERNE AZURÉE |
| VICTORY ROAD | ROUTE VICTOIRE |
| DIGLETT'S CAVE | CAVE TAUPIQUEUR |
| SEAFOAM ISLANDS | ÎLES ÉCUME |
| POKéMON LEAGUE | LIGUE POKéMON |
| POKéMON TOWER | TOUR POKéMON |
| POKéMON MANSION | MANOIR POKéMON |
| SILPH CO. | SYLPHE SARL |
| S.S. ANNE | OCÉANE |
| SAFARI ZONE | PARC SAFARI |
| POWER PLANT | CENTRALE |
| UNDERGROUND PATH | SOUTERRAIN |
| SEA COTTAGE / BILL'S HOUSE | (keep concept Vietnamese + LÉO if owner) |

## Concept + city compounds (Vietnamese concept word + French city)
Normalize all gym phrasings to **one** form; drop redundant `POKéMON`/`CITY`/`THÀNH PHỐ`.

| English / messy VN | Normalized |
|---|---|
| X GYM / X CITY GYM / GYM X / GYM POKéMON X (CITY) / PHÒNG GYM X | PHÒNG GYM `<CITY-FR>` |
| CELADON DEPT. STORE / DEPT. / SIÊU THỊ CELADON | GALERIE CÉLADOPOLE |
| CELADON MANSION | BIỆT THỰ CÉLADOPOLE |
| VERMILION PORT / CẢNG VERMILION | CẢNG CARMIN SUR MER |
| CERULEAN CAPE | MŨI AZURIA |
| PEWTER MUSEUM / BẢO TÀNG (KHOA HỌC) PEWTER | BẢO TÀNG ARGENTA |
| X POLICE / CẢNH SÁT X | CẢNH SÁT `<CITY-FR>` |

## Routes — general concept, Vietnamese
- `ROUTE <n>` → `đường <n>` (lowercase inline; `ĐƯỜNG <n>` if it is a standalone
  sign/label line in all-caps). `ROUTES m và n` → `đường m và n`.
- Note: the **region-map label** layer ([region_map_entry_strings_fr.h]) stays French
  ("ROUTE 1") because it is governed by the PROPER_NAMES flag, not GAME_LANGUAGE; only
  GAME_LANGUAGE-VIETNAMESE text (dialogue, strings_vi.h) uses "đường".

## Never touch
- `{PLAYER}` `{RIVAL}` `{STR_VAR_n}` and all `{...}` tokens; `\n` `\l` `\p` `$`.
- `POKéMON` (keeps é), `TM`/`HM`/`PP`/`HP`, `POKé`-prefixed UI tokens.
- Character names: already French (see [proper_nouns.md](proper_nouns.md)): OAK→CHEN,
  BROCK→PIERRE, MISTY→ONDINE, LT. SURGE→MAJOR BOB, SABRINA→MORGANE, BLAINE→AUGUSTE,
  LORELEI→OLGA, BRUNO→ALDO, LANCE→PETER, BILL→LÉO, DAISY→NINA, MR. FUJI→ÔNG FUJI.
</content>
</invoke>

## Sevii Islands (official FRLG French, verified on Poképédia 2026-12)
Island towns are numbered: ONE…SEVEN ISLAND → **ÎLE 1 … ÎLE 7** (never ĐẢO MỘT / đảo số 1).
SEVII ISLANDS → QUẦN ĐẢO SEVII.

| English | French |
|---|---|
| KINDLE ROAD / EMBER SPA / MT. EMBER | ROUTE TISON / SOURCE BRAISE / MONT BRAISE |
| TREASURE BEACH / CAPE BRINK / BOND BRIDGE | PLAGE TRÉSOR / CAP FALAISE / PONT DU LIEN |
| BERRY FOREST / THREE ISLE PORT | BOIS BAIES / PORT ÎLE 3 |
| RESORT GORGEOUS / WATER LABYRINTH / FIVE ISLE MEADOW | CAMP DE VACANCES / LABYRINTHE D'O / PRÉ ÎLE 5 |
| MEMORIAL PILLAR / LOST CAVE / ROCKET WAREHOUSE | MÉMORIAL / GROTTE PERDUE / ENTREPÔT ROCKET |
| ICEFALL CAVE / OUTCAST ISLAND | GROTTE DE GLACE / ÎLE DU LOINTAIN |
| GREEN PATH / WATER PATH / RUIN VALLEY | CHEMIN VERT / AGUALCANAL / VALLÉE RUINE |
| PATTERN BUSH / ALTERING CAVE / DOTTED HOLE | FORBUISSONS / GROTTE MÉTAMO / TROU PERCÉ |
| TRAINER TOWER / CANYON ENTRANCE / SEVAULT CANYON | TOUR DRESSEURS / ENTRÉE CANYON / CANYON SESOR |
| TANOBY RUINS / CHAMBERS / KEY | RUINES TANOBY / CHAMBRES TANOBY / CLÉ TANOBY |
| Tanoby chambers 1–7 | CHAMBRE ANÉMUNE, DEULIPE, PROIS, JONQUATR, HIBICINQ, IRIX, POINSEPT |
| BIRTH ISLAND / NAVEL ROCK | ÎLE AURORE / ROC NOMBRI |
| SEAGALLOP (ferry) | FLÈCHE DES MERS |
