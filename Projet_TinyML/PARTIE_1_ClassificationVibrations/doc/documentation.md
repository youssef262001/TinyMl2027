# Documentation – Partie 1 : Classification des vibrations

## 1. Présentation du projet

L'objectif de cette partie est de développer un système TinyML capable de reconnaître et de classifier différentes vibrations à l'aide d'une carte Arduino Nano 33 BLE Sense et de son capteur IMU intégré.

Le système distingue quatre classes :
- **Stationary** : absence de vibration significative.
- **Phone** : vibrations d'un téléphone.
- **Coffee Machine** : vibrations d'une machine à café.
- **Shaver** : vibrations d'un rasoir électrique.

Le projet comprend trois étapes principales : la collecte des données, l'entraînement d'un modèle de Machine Learning et son déploiement sur la carte Arduino pour réaliser une classification en temps réel.

## 2. Matériel utilisé

- Arduino Nano 33 BLE Sense originale (non Rev2).
- Capteur IMU intégré à la carte.
- Ordinateur pour la collecte, le traitement des données et l'entraînement.
- Câble USB pour connecter la carte à l'ordinateur.

## 3. Environnement logiciel et bibliothèques

### Environnement matériel et logiciel
- Arduino IDE 2.3.8.
- Arduino Mbed OS Nano Boards 4.5.0.
- Python 3.12.3.
- Visual Studio Code pour le développement Python et le notebook Jupyter.

### Bibliothèques Arduino
- `Arduino_LSM9DS1` : lecture des données de l'accéléromètre et du gyroscope.
- `ArduTFLite` : exécution du modèle TensorFlow Lite sur Arduino.

### Bibliothèques Python
- NumPy : manipulation des tableaux numériques.
- Pandas : chargement et traitement des données CSV.
- Matplotlib : visualisation des signaux et des résultats.
- Scikit-learn : séparation des données et normalisation.
- TensorFlow/Keras : création et entraînement du réseau de neurones.

## 4. Collecte des données

La collecte est réalisée à l'aide du sketch `data_generation.ino`, exécuté sur la carte Arduino Nano 33 BLE Sense.

Le capteur IMU mesure :
- Les accélérations sur les trois axes : `ax`, `ay`, `az`.
- Les vitesses angulaires sur les trois axes : `gx`, `gy`, `gz`.

Les mesures sont transmises à l'ordinateur via le port série, puis enregistrées dans des fichiers CSV avec une étiquette correspondant à la classe de vibration.

Le dataset final contient quatre classes :

| Classe | Nombre de mesures |
|---|---:|
| Stationary | 9 792 |
| Phone | 9 781 |
| Coffee Machine | 9 955 |
| Shaver | 9 744 |
| **Total** | **39 272** |

Les fichiers CSV sont organisés dans le dossier `dataset_nouvelle_acquisition`.

## 5. Préparation des données et entraînement du modèle

Les données collectées sont chargées depuis les fichiers CSV à l'aide de Pandas.

Les six caractéristiques utilisées sont les accélérations (`ax`, `ay`, `az`) et les vitesses angulaires (`gx`, `gy`, `gz`).

### Préparation des fenêtres

Les signaux sont découpés en fenêtres de 100 mesures, avec un décalage de 50 mesures entre deux fenêtres successives.

Le dataset est divisé chronologiquement, classe par classe :
- 80 % des données pour l'entraînement.
- 20 % des données pour le test.

Cette séparation est effectuée avant la création des fenêtres afin d'éviter que des fenêtres issues de la même portion du signal se retrouvent à la fois dans l'entraînement et dans le test.

### Normalisation

Une normalisation est appliquée à l'aide de `StandardScaler`.

Les paramètres de normalisation sont calculés uniquement sur les données d'entraînement, puis appliqués aux données de test. Ces mêmes paramètres sont exportés pour être utilisés sur Arduino.

### Entraînement du modèle CNN

Un réseau de neurones convolutif (CNN) est créé avec TensorFlow/Keras.

Le modèle est entraîné pendant 50 époques avec les quatre classes de vibration.

L'ordre des classes utilisé par le modèle est :
- 0 : coffee_machine
- 1 : phone
- 2 : shaver
- 3 : stationary

### Résultats de l'évaluation

Le jeu de test contient 151 fenêtres.

Le modèle a obtenu :
- **Précision (accuracy) : 100 %**
- **Loss : environ 0,0029**

Ces résultats correspondent à l'évaluation sur le jeu de test utilisé pendant l'entraînement. Ils ne garantissent pas une classification parfaite dans toutes les conditions réelles.

## 6. Conversion et déploiement sur Arduino

Après l'entraînement, le modèle est converti au format TensorFlow Lite et enregistré dans le fichier `vibration_model.tflite`.

Le modèle est ensuite intégré au programme Arduino sous forme d'un tableau C++ dans le fichier `vibration_model.h`.

Les paramètres de normalisation sont également exportés dans `preprocessing.h` afin d'appliquer sur la carte le même prétraitement que pendant l'entraînement.

Le sketch `inference_vibrations.ino` réalise les opérations suivantes :

1. Lire les mesures de l'accéléromètre et du gyroscope.
2. Constituer une fenêtre de 100 mesures.
3. Normaliser les six caractéristiques.
4. Exécuter le modèle TensorFlow Lite.
5. Identifier la classe ayant le score de prédiction le plus élevé.
6. Afficher la classe prédite et son score dans le moniteur série.

La classification est ainsi exécutée directement sur la carte Arduino, sans avoir besoin de l'ordinateur pour effectuer l'inférence.

## 7. Organisation des fichiers

La partie 1 est organisée de la manière suivante :

```text
PARTIE_1_ClassificationVibrations/
│
├── README.md
│
├── 1-DataGeneration_Arduino/
│   └── data_generation/
│       └── data_generation.ino
│
├── 2-Training/
│   ├── dataset_nouvelle_acquisition/
│   ├── sauvegarde_acquisition_ancienne/
│   ├── notebooks/
│   │   └── training_vibrations.ipynb
│   ├── models/
│   │   ├── vibration_model.keras
│   │   ├── vibration_model.tflite
│   │   ├── vibration_model.h
│   │   └── preprocessing.h
│   └── collect_data.py
│
├── 3-Inference_Arduino/
│   └── inference_vibrations/
│       ├── inference_vibrations.ino
│       ├── vibration_model.h
│       └── preprocessing.h
│
└── doc/
    ├── documentation.md
    └── figures/
        ├── Figure_1_signaux.png
        ├── Figure_2_comparaison_az.png
        ├── Figure_3_niveau_vibration.png
        └── Figure_4_matrice_confusion.png
```

## 8. Visualisation des résultats

### Figure 1 – Signaux des différentes classes

Cette figure présente les signaux mesurés par le capteur IMU pour les différentes classes de vibration.

![Signaux des différentes classes](figures/Figure_1_signaux.png)

### Figure 2 – Comparaison de l'accélération selon l'axe Z

Cette figure permet de comparer les variations de l'accélération sur l'axe Z pour les différentes classes.

![Comparaison de l'accélération Z](figures/Figure_2_comparaison_az.png)

### Figure 3 – Niveau de vibration

Cette figure compare le niveau de vibration observé pour les différentes classes.

![Niveau de vibration](figures/Figure_3_niveau_vibration.png)

### Figure 4 – Matrice de confusion

La matrice de confusion permet de comparer les classes réelles avec les classes prédites par le modèle CNN sur les données de test.

![Matrice de confusion](figures/Figure_4_matrice_confusion.png)

Le modèle a obtenu une précision de 100 % sur les 151 fenêtres du jeu de test.

## 9. Conclusion

Cette première partie a permis de réaliser une chaîne complète de classification des vibrations avec une approche TinyML.

Les données ont été collectées à l'aide de l'IMU de l'Arduino Nano 33 BLE Sense, puis préparées et utilisées pour entraîner un réseau de neurones convolutif.

Le modèle a ensuite été converti au format TensorFlow Lite et intégré dans la carte Arduino afin d'effectuer directement la classification des vibrations.

Le projet met ainsi en pratique les différentes étapes d'un système TinyML, depuis l'acquisition des données jusqu'à l'inférence embarquée.