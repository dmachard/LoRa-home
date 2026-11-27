#include <AES.h>
#include <Adafruit_AHTX0.h>
#include <Adafruit_BMP280.h>
#include <Adafruit_TSL2561_U.h>
#include <Arduino.h>
#include <GCM.h>
#include <RadioLib.h>
#include <SPI.h>
#include <Wire.h>
#include <esp_task_wdt.h>
#include <SensirionI2cScd4x.h>
#include <INA226.h>
#include "config.h"

// Node configuration structure
struct NodeConfig {
  uint8_t node_id;
  char node_name[8];
  float lora_freq;
  float lora_bw;
  uint8_t lora_sf;
  uint8_t lora_cr;
  uint8_t lora_sync;
  int8_t lora_power;
  uint16_t lora_preamble;
  uint8_t aes_key[16];
  uint16_t tx_interval;
};

NodeConfig config;

// Global random Node ID generated on boot (persisted in RTC memory across deep sleep)
RTC_DATA_ATTR uint32_t node_random_id = 0;

// LoRa sequence number stored in RTC memory across deep sleep
RTC_DATA_ATTR uint32_t seq = 0;

// LoRa statistics counters stored in RTC memory across deep sleep
RTC_DATA_ATTR uint32_t tx_total = 0;
RTC_DATA_ATTR uint32_t tx_success = 0;
RTC_DATA_ATTR uint32_t tx_failed = 0;
RTC_DATA_ATTR uint32_t tx_retries = 0;

enum ResetReason {
  RESET_POWERON = 1,
  RESET_EXT = 2,
  RESET_SW = 3,
  RESET_PANIC = 4,
  RESET_WDT = 5,
  RESET_BROWNOUT = 6,
  RESET_DEEPSLEEP = 8,
  RESET_UNKNOWN = 0
};
ResetReason last_reset_reason = RESET_UNKNOWN;

struct LogEntry {
  uint32_t timestamp_ms;
  char message[48];
};
RTC_DATA_ATTR LogEntry logBuffer[10];
RTC_DATA_ATTR uint8_t logHead = 0;
RTC_DATA_ATTR uint8_t logCount = 0;

void addLog(const char* fmt, ...) {
  char buf[48];
  va_list args;
  va_start(args, fmt);
  vsnprintf(buf, sizeof(buf), fmt, args);
  va_end(args);

  logBuffer[logHead].timestamp_ms = millis();
  strncpy(logBuffer[logHead].message, buf, sizeof(logBuffer[logHead].message) - 1);
  logBuffer[logHead].message[sizeof(logBuffer[logHead].message) - 1] = '\0';

  logHead = (logHead + 1) % 10;
  if (logCount < 10) logCount++;
}

Adafruit_AHTX0* aht = nullptr;
Adafruit_BMP280* bmp = nullptr;
Adafruit_TSL2561_Unified* tsl = nullptr;
SensirionI2cScd4x* scd4x = nullptr;
INA226* ina = nullptr;

// Detected I2C sensors (cached in RTC memory across deep sleep)
RTC_DATA_ATTR bool i2c_scanned = false;
RTC_DATA_ATTR bool aht_detected = false;
RTC_DATA_ATTR bool bmp_detected = false;
RTC_DATA_ATTR bool tsl_detected = false;
RTC_DATA_ATTR bool scd_detected = false;
RTC_DATA_ATTR bool ina_detected = false;
RTC_DATA_ATTR uint8_t bmp_addr = 0x77;
RTC_DATA_ATTR uint8_t tsl_addr = 0x39;
RTC_DATA_ATTR uint8_t ina_addr = 0x40;
PhysicalLayer* radio = nullptr;

// Forward Declarations
void applyConfig();
void startLoRaMode();
void loopLoRa();

static bool i2cPing(uint8_t addr) {
  Wire.beginTransmission(addr);
  return Wire.endTransmission() == 0;
}

void setup() {
  if (LORA_CS >= 0) gpio_hold_dis((gpio_num_t)LORA_CS);
  Serial.begin(115200);

  esp_reset_reason_t reason = esp_reset_reason();
  if (reason != ESP_RST_DEEPSLEEP) {
    delay(8000);  // Keep USB CDC available on cold boot for flashing
  }

  Wire.begin(I2C_SDA, I2C_SCL);

  // Scan I2C bus only on cold boot (skip on deep sleep wakeup)
  if (!i2c_scanned || reason != ESP_RST_DEEPSLEEP) {
    delay(100);
    aht_detected = bmp_detected = tsl_detected = scd_detected = ina_detected = false;

    Serial.print("I2C Bus Scan found devices at: ");
    int found_count = 0;
    for (uint8_t addr = 1; addr < 127; addr++) {
      if (i2cPing(addr)) {
        Serial.printf("0x%02X ", addr);
        found_count++;
      }
    }
    if (found_count == 0) Serial.print("None");
    Serial.println();

    aht_detected = i2cPing(0x38);

    if (i2cPing(0x77))      { bmp_detected = true; bmp_addr = 0x77; }
    else if (i2cPing(0x76)) { bmp_detected = true; bmp_addr = 0x76; }

    if (i2cPing(0x39))      { tsl_detected = true; tsl_addr = 0x39; }
    else if (i2cPing(0x29)) { tsl_detected = true; tsl_addr = 0x29; }
    else if (i2cPing(0x49)) { tsl_detected = true; tsl_addr = 0x49; }

    scd_detected = i2cPing(0x62);

    for (uint8_t addr = 0x40; addr <= 0x4F; addr++) {
      if (tsl_detected && addr == tsl_addr) continue;
      if (i2cPing(addr)) {
        ina_detected = true;
        ina_addr = addr;
        break;
      }
    }

    i2c_scanned = true;
  }

  Serial.printf("I2C Sensors: AHT20=%d, BMP280=%d (0x%02X), TSL2561=%d (0x%02X), SCD41=%d, INA226=%d (0x%02X)\n",
                aht_detected, bmp_detected, bmp_addr, tsl_detected, tsl_addr, scd_detected, ina_detected, ina_addr);

  // Determine cause of last reset
  Serial.printf("Reset reason: %d\n", reason);
  switch (reason) {
    case ESP_RST_POWERON:   last_reset_reason = RESET_POWERON; break;
    case ESP_RST_EXT:       last_reset_reason = RESET_EXT; break;
    case ESP_RST_SW:        last_reset_reason = RESET_SW; break;
    case ESP_RST_PANIC:     last_reset_reason = RESET_PANIC; break;
    case ESP_RST_INT_WDT:
    case ESP_RST_TASK_WDT:
    case ESP_RST_WDT:       last_reset_reason = RESET_WDT; break;
    case ESP_RST_BROWNOUT:  last_reset_reason = RESET_BROWNOUT; break;
    case ESP_RST_DEEPSLEEP: last_reset_reason = RESET_DEEPSLEEP; break;
    default:                last_reset_reason = RESET_UNKNOWN; break;
  }

  // Generate random ID specific to this boot session (persisted during Deep Sleep)
  if (node_random_id == 0 || last_reset_reason != RESET_DEEPSLEEP) {
    node_random_id = esp_random();
  }
  addLog("Boot: reason=%d", (int)last_reset_reason);
  Serial.printf("Random Node ID: %08X\n", node_random_id);

  // Print persistent RTC logs from battery / previous sleep sessions
  if (logCount > 0) {
    Serial.printf("--- RTC LOG HISTORY (%d entries) ---\n", logCount);
    uint8_t startIdx = (logCount == 10) ? logHead : 0;
    for (uint8_t i = 0; i < logCount; i++) {
      uint8_t idx = (startIdx + i) % 10;
      Serial.printf("  [%lu ms] %s\n", logBuffer[idx].timestamp_ms, logBuffer[idx].message);
    }
    Serial.println("------------------------------------");
  }

  applyConfig();
  startLoRaMode();
}

void loop() {
  if (radio != nullptr) {
    loopLoRa();
  } else {
    esp_task_wdt_reset();
    delay(1000);
  }
}
