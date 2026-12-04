# Edge Impulse – Speech Recognition

## 1. Objectif

Réaliser un système de reconnaissance de commandes vocales avec Edge Impulse et une Arduino Nano 33 BLE Sense.

Le projet distingue quatre classes :
- `red`
- `green`
- `yellow`
- `noise`

## 2. Préparation des données

Un dataset audio synthétique a été préparé avec 200 fichiers WAV :
- 50 fichiers par classe ;
- 40 fichiers par classe pour l'entraînement ;
- 10 fichiers par classe pour le test.

Les fichiers audio sont mono, en PCM 16 bits, à 16 kHz et d'une durée de 2,5 secondes.

Les données sont synthétiques : les résultats doivent donc être interprétés avec cette limite en tête.

## 3. Conception de l'impulse

Configuration utilisée :
- Input : Audio
- Window size : 1000 ms
- Window increase : 500 ms
- Frequency : 16 kHz
- Processing block : MFCC
- Learning block : Classification

Les MFCC permettent de transformer le signal audio en caractéristiques exploitables par le modèle.

## 4. Entraînement

Un réseau de neurones convolutif (CNN) a été entraîné pendant 100 cycles, avec un taux d'apprentissage de 0,005.

**Résultat obtenu :**
- Accuracy de validation : 64,4 %
- Loss : 0,82

Le modèle présente des confusions entre certaines commandes. Les données synthétiques constituent une limite importante de cette expérimentation.

## 5. Déploiement embarqué

Le modèle a été exporté sous forme de bibliothèque Arduino avec quantification INT8.

Résultats estimés :
- RAM : 15,4 KB
- Flash du classifieur : 30,7 KB
- Latence totale : 257 ms
- Traitement MFCC : 253 ms
- Classification : 4 ms

La bibliothèque a été installée dans Arduino IDE, compilée et téléversée sur la Nano 33 BLE Sense.

## 6. Intégration de la LED RGB

Le sketch Arduino a été modifié pour associer les prédictions aux LED intégrées :
- `green` : LED verte ;
- `red` : LED rouge ;
- `yellow` : LED rouge et verte ;
- `noise` : LED éteinte.

Les LED de la carte sont actives à l'état LOW.

Un seuil de confiance de 0,7 est utilisé pour déclencher l'indication lumineuse.

## 7. Tests et limites

Le programme a été compilé et téléversé avec succès sur la carte.

Le moniteur série affiche les prédictions et les temps de traitement. Certaines prédictions sont correctes, mais le modèle présente encore des confusions et ne reconnaît pas systématiquement les commandes vocales.

L'implémentation des LED est réalisée. La validation complète de la reconnaissance des trois couleurs reste à consolider avec des voix humaines et des conditions d'enregistrement variées.

## 8. Captures d'écran

Les captures de l'expérimentation sont disponibles dans le dossier `screenshots/`.

Consulter également `screenshots/INDEX.txt` pour leur repérage.
