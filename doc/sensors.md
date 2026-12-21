# Compatible Sensors & Transceiver

The **ESP32-C3 Node** automatically scans the I2C bus on cold boot (`GPIO 3` SDA / `GPIO 4` SCL), caches detected sensors in RTC memory across Deep Sleep wakeups, and packs only active readings into `SensorPayload`.

---

## 1. Supported I2C Sensors

| Sensor | Measurements | I2C Address(es) | Reading Type ID(s) | Scale |
|---|---|---|---|---|
| **AHT20** | Temperature, Humidity | `0x38` | `3` (`TYPE_AHT20_TEMP`), `4` (`TYPE_AHT20_HUM`) | `0.01` |
| **BMP280** | Temperature, Pressure | `0x76`, `0x77` | `5` (`TYPE_BMP280_TEMP`), `6` (`TYPE_BMP280_PRES`) | `0.01` (°C), `0.1` (hPa) |
| **TSL2561** | Ambient Light (lux) | `0x39`, `0x29`, `0x49` | `7` (`TYPE_TSL2561_LUX`) | `1` |
| **SCD41 / SCD40** | CO₂ (ppm) | `0x62` | `9` (`TYPE_SCD40_CO2`) | `1` |
| **INA226** | Bus Voltage (V), Current (mA) | `0x40`–`0x4F` | `10` (`TYPE_INA226_VOLT`), `11` (`TYPE_INA226_CURR`) | `0.001` (V), `0.1` (mA) |

LoRa transmission statistics (`tx_total`, `tx_success`, `tx_failed`, `tx_retries`, `tx_power`) use IDs `13`–`17`.

---

## 2. Transceiver

Both Gateway and Node use **Semtech SX1262** (SPI + `CS`, `RST`, `BUSY`, `DIO1`). SX1278 is no longer supported.

---

## 3. Adding a New Sensor Type

1. Add an unused enum ID in [`shared_protocol.h`](../shared_protocol.h) (e.g. `TYPE_SOIL_MOISTURE = 18`).
2. Add its metadata in `getReadingDefinition()` in `shared_protocol.h`:
   ```cpp
   case TYPE_SOIL_MOISTURE: return {18, "soil_moisture_percent", "Moisture", "%", 1.0f};
   ```
3. Read the sensor in `lora-node/lora_manager.ino` and append to `payload.readings`. The Gateway and Prometheus `/metrics` exporter pick it up automatically.
