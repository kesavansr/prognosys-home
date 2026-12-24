#include <Arduino.h>
#include <math.h>

// Hardware pin assignments (ESP32)
constexpr int WATER_SENSOR_PIN   = 32; // ADC1_CH4 - HW-038 AOUT
constexpr int CURRENT_SENSOR_PIN = 34; // ADC1_CH6 - ACS712 VOUT
constexpr int BUZZER_PIN         = 18; // Active/Passive buzzer +

// Calibration & scaling constants
constexpr float ADC_REF_VOLTAGE  = 3.3f;
constexpr float ADC_MAX_COUNTS   = 4095.0f;
constexpr int   ADC_SAMPLES      = 32;    // Multi-sample averaging to reduce motor noise

// Set DIVIDER_GAIN = 1.0f if wired directly; set to (R1 + R2) / R2 (e.g. 1.5f for 10k/20k)
// when using a 5V->3.3V resistor divider on ACS712 VOUT.
constexpr float DIVIDER_GAIN     = 1.0f;

constexpr float V_OFFSET         = 2.38f; // Zero-current voltage (calibrate via calibration sketch)
constexpr float SENSITIVITY      = 0.100f; // V/A (0.100 for ACS712-20A, 0.185 for 5A, 0.066 for 30A)

// Alert thresholds
constexpr float HIGH_CURRENT_THRESHOLD     = 0.15f; // Amperes
constexpr int   HIGH_WATER_LEVEL_THRESHOLD = 1500;  // Raw 12-bit ADC counts
constexpr unsigned long SAMPLE_INTERVAL_MS = 1000;

static float readAveragedVoltage(int pin, int samples) {
  uint32_t sum = 0;
  for (int i = 0; i < samples; ++i) {
    sum += analogRead(pin);
    delayMicroseconds(200);
  }
  float avgCounts = static_cast<float>(sum) / static_cast<float>(samples);
  return (avgCounts / ADC_MAX_COUNTS) * ADC_REF_VOLTAGE;
}

void setup() {
  Serial.begin(115200);
  pinMode(BUZZER_PIN, OUTPUT);
  digitalWrite(BUZZER_PIN, LOW);
  analogReadResolution(12);
}

void loop() {
  static unsigned long lastSampleMs = 0;
  unsigned long now = millis();
  if (now - lastSampleMs < SAMPLE_INTERVAL_MS) {
    return;
  }
  lastSampleMs = now;

  int waterRaw = analogRead(WATER_SENSOR_PIN);
  float waterVoltage = (static_cast<float>(waterRaw) / ADC_MAX_COUNTS) * ADC_REF_VOLTAGE;

  float currentPinVoltage = readAveragedVoltage(CURRENT_SENSOR_PIN, ADC_SAMPLES);
  float acsVoltage = currentPinVoltage * DIVIDER_GAIN;
  float currentAmperes = fabsf((acsVoltage - V_OFFSET) / SENSITIVITY);

  Serial.print("Water Sensor: ");
  Serial.print(waterRaw);
  Serial.print(" (");
  Serial.print(waterVoltage, 2);
  Serial.print(" V) | Current: ");
  Serial.print(currentAmperes, 2);
  Serial.println(" A");

  bool waterHigh = (waterRaw >= HIGH_WATER_LEVEL_THRESHOLD);
  bool currentHigh = (currentAmperes >= HIGH_CURRENT_THRESHOLD);

  if (waterHigh && currentHigh) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("ALERT! Both water and current are high!");
  } else if (waterHigh) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("ALERT! Water is high!");
  } else if (currentHigh) {
    digitalWrite(BUZZER_PIN, HIGH);
    Serial.println("ALERT! Current is high!");
  } else {
    digitalWrite(BUZZER_PIN, LOW);
  }
}
