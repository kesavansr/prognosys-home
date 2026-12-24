#include <Arduino.h>

const int waterSensorPin = 32;
const int currentSensorPin = 34;
const int buzzerPin = 18;

const float V_OFFSET = 2.38;
const float SENSITIVITY = 0.100;

const float HIGH_CURRENT_THRESHOLD = 0.15;
const int HIGH_WATER_LEVEL_THRESHOLD = 1500;

void setup() {
  Serial.begin(115200);
  pinMode(buzzerPin, OUTPUT);
}

void loop() {
  int waterSensorValue = analogRead(waterSensorPin);
  int currentSensorValue = analogRead(currentSensorPin);

  float waterVoltage = (waterSensorValue / 4095.0) * 3.3;
  float currentVoltage = (currentSensorValue / 4095.0) * 3.3;

  float currentAmperes = (currentVoltage - V_OFFSET) / SENSITIVITY;
  currentAmperes = abs(currentAmperes);

  Serial.print("Water Sensor: ");
  Serial.print(waterSensorValue);
  Serial.print(" (");
  Serial.print(waterVoltage);
  Serial.print(" V)");
  Serial.print(" | Current: ");
  Serial.print(currentAmperes, 2);
  Serial.println(" A");

  if (waterSensorValue >= HIGH_WATER_LEVEL_THRESHOLD && currentAmperes >= HIGH_CURRENT_THRESHOLD) {
    digitalWrite(buzzerPin, HIGH);
    Serial.println("ALERT! Both water and current are high!");
  }
  else if (waterSensorValue >= HIGH_WATER_LEVEL_THRESHOLD) {
    digitalWrite(buzzerPin, HIGH);
    Serial.println("ALERT! Water is high!");
  }
  else if (currentAmperes >= HIGH_CURRENT_THRESHOLD) {
    digitalWrite(buzzerPin, HIGH);
    Serial.println("ALERT! Current is high!");
  }
  else {
    digitalWrite(buzzerPin, LOW);
  }
  delay(1000);
}
