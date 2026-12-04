# Rapport qualité TP01

Généré par `python -m tinyml2027.build_features`. Fenêtres de 256 échantillons, pas de 128, axe ax_g.

## Enregistrements

| recording_id | session_id | condition | source | echantillons | fs_mesuree_hz | lacunes | fenetres | fenetres_valides | retenu |
|---|---|---|---|---|---|---|---|---|---|
| s01_stationary_t01 | s01 | stationary | hardware | 2290 | 115.2 | 0 | 16 | 16 | oui |
| s01_periodic_t01 | s01 | periodic | hardware | 2291 | 115.2 | 0 | 16 | 16 | oui |
| s01_impact_t01 | s01 | impact | hardware | 2292 | 115.1 | 0 | 16 | 16 | oui |
| s02_stationary_t01 | s02 | stationary | hardware | 2291 | 115.1 | 0 | 16 | 16 | oui |
| s02_periodic_t01 | s02 | periodic | hardware | 2292 | 115.2 | 0 | 16 | 16 | oui |
| s02_impact_t01 | s02 | impact | hardware | 2290 | 115.1 | 0 | 16 | 16 | oui |
| s03_stationary_t01 | s03 | stationary | hardware | 2291 | 115.2 | 0 | 16 | 16 | oui |
| s03_periodic_t01 | s03 | periodic | hardware | 2291 | 115.2 | 0 | 16 | 16 | oui |
| s03_impact_t01 | s03 | impact | hardware | 2292 | 115.2 | 0 | 16 | 16 | oui |
| s04_stationary_t01 | s04 | stationary | hardware | 2291 | 115.2 | 0 | 16 | 16 | oui |
| s04_periodic_t01 | s04 | periodic | hardware | 2291 | 115.2 | 0 | 16 | 16 | oui |
| s04_impact_t01 | s04 | impact | hardware | 2291 | 115.1 | 0 | 16 | 16 | oui |
| s05_stationary_t01 | s05 | stationary | hardware | 2291 | 115.2 | 0 | 16 | 16 | oui |
| s05_periodic_t01 | s05 | periodic | hardware | 2292 | 115.1 | 0 | 16 | 16 | oui |
| s05_impact_t01 | s05 | impact | hardware | 2292 | 115.1 | 0 | 16 | 16 | oui |

## Fenêtres valides par session et condition

| session_id | impact | periodic | stationary |
|---|---|---|---|
| s01 | 16 | 16 | 16 |
| s02 | 16 | 16 | 16 |
| s03 | 16 | 16 | 16 |
| s04 | 16 | 16 | 16 |
| s05 | 16 | 16 | 16 |

## Médianes des caractéristiques par condition (fenêtres valides)

| condition | rms_g | crest_factor | dominant_hz | band_power_g2 |
|---|---|---|---|---|
| impact | 0.003022 | 7.667 | 6.746 | 1.518e-06 |
| periodic | 0.05968 | 3.275 | 2.252 | 0.002288 |
| stationary | 0.0007539 | 4.514 | 6.753 | 9.27e-08 |

Fenêtres invalides écartées : 0. Fenêtres à pic spectral ambigu : 0. Fenêtres à RMS nulle : 0.
