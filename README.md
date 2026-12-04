# TinyML 2027 – Portfolio

Portfolio de travaux pratiques en **TinyML**, réalisés avec Arduino Nano 33 BLE Sense, Python, TensorFlow Lite et Edge Impulse.

## Projets

| Dossier | Description |
|---|---|
| [TP1 – Acquisition](TP1/README.md) | Acquisition des données IMU et préparation du jeu de données. |
| [TP2 – Entraînement](TP2/README.md) | Prétraitement, entraînement et évaluation des modèles. |
| [TP3 – Inférence embarquée](TP3/README.md) | Quantification INT8 et déploiement sur Arduino. |
| [Edge Impulse – Reconnaissance vocale](Edge-Impulse/README.md) | Reconnaissance vocale et déploiement embarqué. |

## Technologies

- Python, TensorFlow et TensorFlow Lite
- Edge Impulse
- Arduino, C et C++
- Arduino Nano 33 BLE Sense

## Structure

- `TP1/`, `TP2/`, `TP3/` : travaux pratiques
- `Edge-Impulse/` : reconnaissance vocale
- `artifacts/` : modèles
- `datasets/` : jeux de données
- `docs/` : documentation
- `evidence/` : preuves des tests
- `results/` : résultats expérimentaux
- `src/` : code Python
- `tests/` : tests automatisés

## Installation

```bash
./scripts/setup.sh
uv run pytest -q