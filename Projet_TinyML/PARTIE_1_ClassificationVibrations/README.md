# Partie 1 – Classification des vibrations

## 1. Objectif

L'objectif de cette partie est de développer un système TinyML capable de reconnaître et de classifier différentes vibrations à l'aide de la carte Arduino Nano 33 BLE Sense et de son capteur IMU intégré.

Quatre classes de vibrations ont été utilisées :
- Stationary
- Phone
- Coffee Machine
- Shaver

## 2. Organisation du projet

- `1-DataGeneration_Arduino/` : acquisition des données à partir de l'IMU.
- `2-Training/` : préparation des données, entraînement et exportation du modèle.
- `3-Inference_Arduino/` : classification des vibrations directement sur Arduino.
- `doc/` : documentation détaillée et résultats expérimentaux.

## 3. Technologies utilisées

- Arduino Nano 33 BLE Sense
- Arduino IDE
- Python
- TensorFlow et Keras
- TensorFlow Lite
- NumPy, Pandas et Matplotlib

## 4. Résultats

Un modèle CNN a été entraîné à partir des données collectées. Il a obtenu une précision de 100 % sur le jeu de test.

Le modèle a ensuite été converti au format TensorFlow Lite et intégré dans le programme Arduino pour effectuer des classifications en temps réel.

Les résultats expérimentaux et les limites observ