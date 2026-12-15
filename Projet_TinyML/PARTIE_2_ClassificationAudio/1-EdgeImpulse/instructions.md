# Configuration Edge Impulse

## 1. Création du projet
Projet créé sous le nom TinyML2027-Audio-KWS.

## 2. Acquisition audio
- Carte : Arduino Nano 33 BLE Sense.
- Capteur : Built-in microphone.
- Fréquence : 16 000 Hz.
- Durée d'un échantillon : 10 secondes.

## 3. Classes
- Resistance
- Relais
- Capacite
- Microcontroleur
- noise : sons de fond.
- unknown : sons ne correspondant pas aux catégories recherchées.

## 4. Conception de l'impulsion
- Taille de fenêtre : 2 000 ms.
- Augmentation de fenêtre : 500 ms.
- Traitement : MFCC.
- Apprentissage : Classification.

## 5. Entraînement
- 100 cycles.
- Learning rate : 0.005.
- Augmentation des données désactivée.

## 6. Évaluation
Les résultats de validation et de test sont consultables sur la plateforme Edge Impulse.
