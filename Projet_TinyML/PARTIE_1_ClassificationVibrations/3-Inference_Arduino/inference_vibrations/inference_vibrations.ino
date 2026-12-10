
#include <Arduino_LSM9DS1.h>
#include <ArduTFLite.h>

#include "vibration_model.h"
#include "preprocessing.h"

// ============================================================
// 1. CONFIGURATION DU SYSTEME
// ============================================================

// Taille d'une fenêtre : 100 mesures (environ 2 secondes)
constexpr int WINDOW_SIZE = 100;

// Nombre de caractéristiques : ax, ay, az, gx, gy, gz
constexpr int NUM_FEATURES = 6;

// Nombre de classes à reconnaître
constexpr int NUM_CLASSES = 4;

// Intervalle entre deux mesures : 20 ms (50 Hz)
constexpr unsigned long SAMPLE_INTERVAL_MS = 20;

// ============================================================
// 2. MEMOIRE POUR TENSORFLOW LITE
// ============================================================

constexpr int kTensorArenaSize = 32 * 1024;
alignas(16) uint8_t tensor_arena[kTensorArenaSize];

// ============================================================
// 3. CLASSES DU MODELE
// ============================================================

// Ordre correspondant à encoder.classes_ dans le notebook
const char* classNames[NUM_CLASSES] = {
  "coffee_machine",
  "phone",
  "shaver",
  "stationary"
};

// ============================================================
// 4. FENETRE DE MESURES
// ============================================================

// Stockage des 100 mesures contenant chacune 6 caractéristiques
float inputWindow[WINDOW_SIZE][NUM_FEATURES];

// ============================================================
// 5. INITIALISATION
// ============================================================

void setup() {
  Serial.begin(115200);

  Serial.println("================================");
  Serial.println("TinyML - Vibration Classification");
  Serial.println("================================");

  // Initialisation du capteur inertiel
  Serial.println("Initialisation de l'IMU...");

  if (!IMU.begin()) {
    Serial.println("Erreur : IMU non initialisee !");
    while (1);
  }

  Serial.println("IMU initialisee avec succes.");

  // Initialisation du modèle TensorFlow Lite
  Serial.println("Initialisation du modele...");

  if (!modelInit(vibration_model, tensor_arena, kTensorArenaSize)) {
    Serial.println("Erreur : initialisation du modele !");
    while (1);
  }

  Serial.println("Modele initialise avec succes.");
  Serial.println("Pret pour la classification.");
}

// ============================================================
// 6. ACQUISITION ET CLASSIFICATION EN TEMPS REEL
// ============================================================

void loop() {

  // ----------------------------------------------------------
  // Etape 1 : Acquisition d'une fenetre de 100 mesures
  // ----------------------------------------------------------

  for (int i = 0; i < WINDOW_SIZE; i++) {

    unsigned long startTime = millis();

    // Attendre que les données de l'accéléromètre
    // et du gyroscope soient disponibles
    while (!IMU.accelerationAvailable() ||
           !IMU.gyroscopeAvailable()) {
    }

    float ax, ay, az;
    float gx, gy, gz;

    // Lecture des six caractéristiques du capteur
    IMU.readAcceleration(ax, ay, az);
    IMU.readGyroscope(gx, gy, gz);

    // Stockage des mesures dans la fenêtre
    inputWindow[i][0] = ax;
    inputWindow[i][1] = ay;
    inputWindow[i][2] = az;
    inputWindow[i][3] = gx;
    inputWindow[i][4] = gy;
    inputWindow[i][5] = gz;

    // Respect de l'intervalle d'échantillonnage
    while (millis() - startTime < SAMPLE_INTERVAL_MS) {
    }
  }

  // ----------------------------------------------------------
  // Etape 2 : Normalisation des données
  // ----------------------------------------------------------

  // Les mêmes moyennes et écarts-types que pendant
  // l'entraînement Python sont utilisés ici.

  int index = 0;

  for (int i = 0; i < WINDOW_SIZE; i++) {
    for (int j = 0; j < NUM_FEATURES; j++) {

      float normalizedValue =
        (inputWindow[i][j] - scaler_mean[j]) / scaler_scale[j];

      // Envoi des 600 valeurs normalisées au modèle
      modelSetInput(normalizedValue, index);

      index++;
    }
  }

  // ----------------------------------------------------------
  // Etape 3 : Execution de l'inference
  // ----------------------------------------------------------

  if (!modelRunInference()) {
    Serial.println("Erreur pendant l'inference.");
    return;
  }

  // ----------------------------------------------------------
  // Etape 4 : Identification de la classe predite
  // ----------------------------------------------------------

  int predictedClass = 0;
  float maxScore = modelGetOutput(0);

  // Recherche du score le plus élevé parmi les 4 classes
  for (int i = 1; i < NUM_CLASSES; i++) {

    float score = modelGetOutput(i);

    if (score > maxScore) {
      maxScore = score;
      predictedClass = i;
    }
  }

  // ----------------------------------------------------------
  // Etape 5 : Affichage du resultat
  // ----------------------------------------------------------

  Serial.print("Prediction : ");
  Serial.print(classNames[predictedClass]);

  Serial.print(" | Score : ");
  Serial.println(maxScore, 4);
}
