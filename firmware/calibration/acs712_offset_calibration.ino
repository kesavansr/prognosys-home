#include <Arduino.h>

// Run with NO load current flowing through ACS712 IP+/IP- to measure V_OFFSET.
constexpr int CURRENT_SENSOR_PIN = 34;
constexpr float ADC_REF_VOLTAGE  = 3.3f;
constexpr float ADC_MAX_COUNTS   = 4095.0f;
constexpr int   CAL_SAMPLES      = 200;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  delay(500);
  Serial.println("ACS712 Zero-Current V_OFFSET Calibration");
}

void loop() {
  uint32_t sum = 0;
  for (int i = 0; i < CAL_SAMPLES; ++i) {
    sum += analogRead(CURRENT_SENSOR_PIN);
    delay(2);
  }
  float avgCounts = static_cast<float>(sum) / static_cast<float>(CAL_SAMPLES);
  float vOffset = (avgCounts / ADC_MAX_COUNTS) * ADC_REF_VOLTAGE;

  Serial.print("Avg ADC: ");
  Serial.print(avgCounts, 1);
  Serial.print(" | Measured V_OFFSET: ");
  Serial.print(vOffset, 4);
  Serial.println(" V");

  delay(2000);
}
