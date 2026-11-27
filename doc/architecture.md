# System Architecture

This document presents the detailed system architecture of the **LoRa Home Gateway and Client Nodes** ecosystem.

---

## Ecosystem Overview

The system operates as a single-channel, encrypted local LoRa telemetry network, bridging low-power sensor nodes to IP networks and monitoring platforms.

```mermaid
graph TD
    subgraph Client Nodes
        N1[ESP32-C3 Node 1<br/>AHT20 / BMP280]
        N2[ESP32-C3 Node 2<br/>SCD41 CO2 / INA226]
    end

    subgraph LoRa Wireless Network
        N1 -->|AES-128 GCM Encrypted| GW
        N2 -->|AES-128 GCM Encrypted| GW
    end

    subgraph Gateway System
        GW[ESP32-C6 Gateway<br/>SX1262 LoRa Receiver]
        GW -->|Web UI & API| B[Browser Dashboard]
        GW -->|/metrics| P[Prometheus / Grafana]
        GW <-->|Web BLE| BLE[Web Bluetooth Provisioning]
    end
```

---

## 1. Gateway Component (`lora-gw`)

The Gateway acts as the central receiver, decryptor, web host, and telemetry exporter.

* **Microcontroller (MCU):** ESP32-C6
* **Multi-Radio Hardware Support:** Dynamic runtime support for **SX1262** or **SX1278** transceivers (selectable via Web/BLE UI).
* **OLED Display:** SSD1306 (128x64 I2C) displaying real-time reception status, WiFi state, and BLE provisioning indicator.
* **Persistent Storage (NVM):** Non-Volatile Memory (Preferences) stores WiFi credentials, Admin password, static IP settings, selected radio chip, and shared AES key.
* **Web & Metrics Server:**
  * Serves embedded minified Web UI (`index.html`, `admin.html`, `update.html`).
  * Exposes JSON API (`/api/nodes`, `/api/gw_config`).
  * Exposes `/metrics` endpoint formatted for Prometheus scraping.
* **Provisioning & Management:**
  * Forced BLE configuration mode on uninitialized NVM or via BOOT button holding on boot.
  * Web-based HTTP administration & OTA firmware update portal.

---

## 2. Telemetry Client Node Component (`lora-node`)

The client node reads environmental sensors, encrypts the payload, and transmits data periodically over LoRa.

* **Microcontroller (MCU):** ESP32-C3 (e.g. SuperMini or Seeed Studio XIAO ESP32-C3)
* **Radio:** SX1262 transceiver configured at build time.
* **Auto-Detected Sensor Compatibility:**
  * **AHT20:** Temperature (°C) & Relative Humidity (%)
  * **BMP280:** Temperature (°C) & Barometric Pressure (hPa)
  * **TSL2561:** Ambient Light Intensity (Lux)
  * **SCD41 / SCD40:** Photoacoustic CO₂ Concentration (ppm), Temperature (°C) & Humidity (%)
  * **INA226:** Bus / Battery Voltage (V) Monitor
* **Configuration:** Node ID, node name, transmission interval, LoRa RF settings, and AES-128 key are defined in `lora-node/config.h` and applied by recompiling and uploading over USB.
* **Operating Modes:**
  * **Normal Telemetry Mode:** Reads sensors, constructs packed `SensorPayload`, encrypts the frame via AES-128-GCM, transmits it, and waits for the next cycle.

---

## 3. Communication & Data Pipelines

1. **Over-The-Air RF (LoRa):**
   * Binary packed frame structure (Header + Encrypted Payload + AES-GCM Auth Tag).
   * Replay-protected sequence counting and dynamic hardware TRNG session randomization.
2. **Gateway Management (BLE DataPipe):**
   * Binary & JSON wrapper protocol over Web Bluetooth (NimBLE) for gateway configuration without internet connectivity. Node firmware is configured and updated over USB.
