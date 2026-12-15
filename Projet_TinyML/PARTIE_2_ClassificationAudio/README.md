# Partie 2 — Classification audio et reconnaissance de mots-clés

## 1. Objectif

Développer un système de reconnaissance de mots-clés (Keyword Spotting - KWS) à partir du microphone PDM intégré à l'Arduino Nano 33 BLE Sense.

Le système reconnaît quatre catégories :
- Résistance
- Relais
- Capacité
- Microcontrôleur

Deux classes supplémentaires sont utilisées :
- noise : bruits de fond.
- unknown : sons ne correspondant pas aux catégories recherchées.

## 2. Projet Edge Impulse

Edge Impulse est utilisé pour collecter les données audio, extraire les caractéristiques et entraîner le modèle.

Configuration :
- Fréquence d'échantillonnage : 16 kHz.
- Durée d'un échantillon : 10 secondes.
- Fenêtre d'analyse : 2000 ms.
- Décalage entre fenêtres : 500 ms.
- Extraction de caractéristiques : MFCC.
- Entraînement : 100 cycles, taux d'apprentissage de 0,005.

## 3. Inférence sur Arduino

Le programme audio_classification.ino :
- Initialise le microphone PDM.
- Capture le signal audio.
- Effectue la classification avec Edge Impulse.
- Récupère la classe prédite et son score de confiance.
- Transmet les résultats au format JSON via le port série USB.

Exemple :
{"prediction":"Resistance","confidence":0.67969}

## 4. Intégration Node-RED

Node-RED reçoit les résultats transmis par Arduino.

Le flow réalise les opérations suivantes :
1. Réception via Serial In.
2. Conversion des messages JSON.
3. Extraction de la dernière prédiction.
4. Extraction du score de confiance.
5. Affichage sur le Dashboard.

Le tableau de bord affiche la dernière catégorie détectée et le niveau de confiance en pourcentage.

## 5. Résultat

Le système permet d'effectuer une classification audio sur Arduino et de visualiser les prédictions en temps réel sur le Dashboard Node-RED.

## 6. Organisation

- 1-EdgeImpulse/ : configuration et entraînement.
- 2-ArduinoMicrophone/ : code Arduino.
- 3-NodeRED/ : flow et Dashboard.
- doc/ : documentation et captures d'écran.
