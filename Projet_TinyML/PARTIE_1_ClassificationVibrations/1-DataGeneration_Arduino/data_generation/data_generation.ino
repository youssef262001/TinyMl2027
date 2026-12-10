
#include <Arduino_LSM9DS1.h>

const unsigned long SAMPLE_INTERVAL_MS = 20;

const char* currentLabel = nullptr;

bool recording = false;

unsigned long previousSampleTime = 0;

void setup() {
  Serial.begin(115200);

  if (!IMU.begin()) {
    Serial.println("ERROR: IMU initialization failed!");
    while (1);
  }

  Serial.println("TinyML Vibration Data Collection");
  Serial.println("IMU initialized successfully.");
  Serial.println("Commands:");
  Serial.println("1 = stationary");
  Serial.println("2 = phone");
  Serial.println("3 = coffee_machine");
  Serial.println("4 = shaver");
  Serial.println("s = start recording");
  Serial.println("x = stop recording");
}

void loop() {

  readSerialCommands();

  if (recording) {
    unsigned long currentTime = millis();

    if (currentTime - previousSampleTime >= SAMPLE_INTERVAL_MS) {

      previousSampleTime = currentTime;

      if (IMU.accelerationAvailable() &&
          IMU.gyroscopeAvailable()) {

        float ax, ay, az;
        float gx, gy, gz;

        IMU.readAcceleration(ax, ay, az);
        IMU.readGyroscope(gx, gy, gz);

        Serial.print(currentTime);
        Serial.print(",");
        Serial.print(currentLabel);
        Serial.print(",");

        Serial.print(ax, 4);
        Serial.print(",");
        Serial.print(ay, 4);
        Serial.print(",");
        Serial.print(az, 4);
        Serial.print(",");

        Serial.print(gx, 4);
        Serial.print(",");
        Serial.print(gy, 4);
        Serial.print(",");
        Serial.println(gz, 4);
      }
    }
  }
}

void readSerialCommands() {

  while (Serial.available() > 0) {

    char command = Serial.read();

    switch (command) {

      case '1':
        currentLabel = "stationary";
        recording = false;
        Serial.println("Selected: stationary");
        break;

      case '2':
        currentLabel = "phone";
        recording = false;
        Serial.println("Selected: phone");
        break;

      case '3':
        currentLabel = "coffee_machine";
        recording = false;
        Serial.println("Selected: coffee_machine");
        break;

      case '4':
        currentLabel = "shaver";
        recording = false;
        Serial.println("Selected: shaver");
        break;

      case 's':
        if (currentLabel != nullptr) {
          previousSampleTime = millis();
          recording = true;

          Serial.println("timestamp_ms,label,ax,ay,az,gx,gy,gz");
        } else {
          Serial.println("ERROR: Select a class first!");
        }
        break;

      case 'x':
        recording = false;
        Serial.println("Recording stopped.");
        break;
    }
  }
}
