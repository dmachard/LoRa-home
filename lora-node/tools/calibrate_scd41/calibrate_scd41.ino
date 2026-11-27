#include <Arduino.h>
#include <Wire.h>
#include <SensirionI2cScd4x.h>

#define I2C_SDA 3
#define I2C_SCL 4
#define TARGET_CO2_PPM 420
#define WARMUP_SECONDS 210  // 3 min 30 s (Sensirion requires >= 3 min)

SensirionI2cScd4x scd4x;

void setup() {
  Serial.begin(115200);
  delay(3000);

  Serial.println("\n=== SCD41 CALIBRATION (420 ppm) ===");
  Serial.println("Place the node OUTSIDE in fresh air (away from your breath).");

  Wire.begin(I2C_SDA, I2C_SCL);
  delay(100);

  scd4x.begin(Wire, 0x62);
  scd4x.wakeUp();
  delay(30);
  scd4x.stopPeriodicMeasurement();
  delay(500);

  int16_t err = scd4x.startPeriodicMeasurement();
  if (err != 0) {
    Serial.printf("ERROR: startPeriodicMeasurement failed (%d)\n", err);
    return;
  }

  Serial.printf("Warming up for %d seconds...\n", WARMUP_SECONDS);
  uint32_t start = millis();
  while ((millis() - start) < (uint32_t)WARMUP_SECONDS * 1000UL) {
    bool ready = false;
    scd4x.getDataReadyStatus(ready);
    if (ready) {
      uint16_t co2 = 0;
      float temp = 0.0f, hum = 0.0f;
      if (scd4x.readMeasurement(co2, temp, hum) == 0 && co2 > 0) {
        uint32_t elapsed = (millis() - start) / 1000UL;
        Serial.printf("[%3lu/%ds] CO2=%u ppm | T=%.1fC | H=%.1f%%\n",
                      elapsed, WARMUP_SECONDS, co2, temp, hum);
      }
    }
    delay(500);
  }

  scd4x.stopPeriodicMeasurement();
  delay(500);

  uint16_t frcCorrection = 0;
  err = scd4x.performForcedRecalibration(TARGET_CO2_PPM, frcCorrection);
  if (err != 0 || frcCorrection == 0xFFFF) {
    Serial.printf("ERROR: calibration failed (err=%d, frc=0x%04X)\n", err, frcCorrection);
    return;
  }

  int32_t delta = (int32_t)frcCorrection - 0x8000;
  Serial.printf("CALIBRATION OK! Correction applied: %ld ppm\n", delta);

  err = scd4x.setAutomaticSelfCalibrationEnabled(0);
  if (err == 0) {
    err = scd4x.persistSettings();
    delay(800);
  }
  Serial.printf("Auto-calibration disabled & saved: %s\n", (err == 0) ? "OK" : "FAILED");

  Serial.println("Done! Reading live values to verify (~420 ppm expected):");
  scd4x.startPeriodicMeasurement();
}

void loop() {
  bool ready = false;
  scd4x.getDataReadyStatus(ready);
  if (ready) {
    uint16_t co2 = 0;
    float temp = 0.0f, hum = 0.0f;
    if (scd4x.readMeasurement(co2, temp, hum) == 0 && co2 > 0) {
      Serial.printf("Verify: CO2=%u ppm | T=%.1fC | H=%.1f%%\n", co2, temp, hum);
    }
  }
  delay(1000);
}
