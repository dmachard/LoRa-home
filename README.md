# LoRa@Home - ESP32 LoRa Telemetry System

<p align="center">
  <img src="lora-gw/html/icon.svg" alt="LoRa@Home Gateway" width="120" height="120">
</p>

Local LoRa telemetry system: an **ESP32-C6 + SX1262** gateway and **ESP32-C3 + SX1262** battery-powered sensor nodes, communicating over a custom binary protocol (`shared_protocol.h`) encrypted with **AES-128-GCM**.

![Dashboard](doc/imgs/webinterface.png)

## Features

- **Encrypted LoRa link**: AES-128-GCM with 96-bit IV (`node_id` + `seq` + boot random ID), 64-bit tag (`TAG_SIZE = 8`), and ACK/retry.
- **Gateway web UI (PWA)**: live node telemetry, RSSI/SNR/LQI, diagnostic counters, admin page (`admin.html`), and Wi-Fi OTA updates (`/update`).
- **Prometheus**: `/metrics` endpoint for Grafana scraping.
- **Gateway provisioning**: Web Bluetooth (BLE) and NVS storage (`Preferences`).
- **Sensor nodes**: I2C auto-detection cached in RTC memory (AHT20, BMP280, TSL2561, SCD40/SCD41, INA226), Deep Sleep, build-time config via `config.local.h`.

## Build & Flash

- **Gateway (ESP32-C6)**: [`lora-gw/README.md`](lora-gw/README.md) — libraries, `make`, BLE provisioning, OTA.
- **Node (ESP32-C3)**: [`lora-node/README.md`](lora-node/README.md) — wiring, `config.local.h`, `make`, Deep Sleep flashing, SCD41 calibration.
- **Shared setup & USB detection**: [`DEVELOPMENT.md`](DEVELOPMENT.md) — `arduino-cli`, ESP32 core, `lsusb` / `board list`.

## Documentation

- [`doc/architecture.md`](doc/architecture.md) — system overview.
- [`doc/hardware.md`](doc/hardware.md) — ESP32-C6 / E22-900M22S and ESP32-C3 pinouts.
- [`doc/protocol.md`](doc/protocol.md) — frame format and field scaling.
- [`doc/security.md`](doc/security.md) — AES-128-GCM, IV construction, replay protection.
- [`doc/sensors.md`](doc/sensors.md) — supported I2C sensors and reading IDs.
- [`doc/configuration.md`](doc/configuration.md) — gateway and node configuration.
