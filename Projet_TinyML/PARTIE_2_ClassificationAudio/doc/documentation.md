# Documentation - Classification audio

## 1. Objectif
Développer un système de classification audio en temps réel avec le microphone PDM intégré à l'Arduino Nano 33 BLE Sense.

## 2. Matériel et logiciels
- Arduino Nano 33 BLE Sense.
- Microphone PDM intégré.
- Edge Impulse.
- Arduino IDE.
- Node-RED et Node-RED Dashboard.

## 3. Acquisition et traitement
Les données audio sont acquises à 16 kHz. Le modèle utilise des caractéristiques MFCC et un réseau de classification entraîné avec Edge Impulse.

## 4. Inférence sur Arduino
Le programme audio_classification.ino :
1. Initialise le microphone PDM.
2. Acquiert les données audio.
3. Effectue la classification avec la bibliothèque Edge Impulse.
4. Récupère la classe prédite et le score de confiance.
5. Transmet le résultat au format JSON via USB série.

Exemple :
{"prediction":"Resistance","confidence":0.67969}

## 5. Intégration Node-RED

### Importation du flow
1. Lancer Node-RED avec la commande node-red.
2. Ouvrir http://localhost:1880.
3. Choisir Import dans le menu principal.
4. Importer le fichier 3-NodeRED/flows.json.
5. Configurer le port série de la carte Arduino.
6. Vérifier le débit série : 115200 bauds.
7. Déployer le flow.

### Fonctionnement
- Réception via Serial In.
- Conversion des messages JSON.
- Extraction de la dernière prédiction.
- Extraction du score de confiance.
- Affichage sur le Dashboard.

### Dashboard
Le tableau de bord affiche :
- La dernière catégorie détectée.
- Le niveau de confiance en pourcentage.

Adresse : http://localhost:1880/dashboard

## 6. Résultat
Le système réalise une classification audio sur Arduino et visualise les prédictions dans Node-RED.
