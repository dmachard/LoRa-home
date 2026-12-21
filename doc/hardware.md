# Hardware Pinouts & Wiring Guide

This document describes the physical pinouts and connections for both the **ESP32-C6 Central Gateway** and the **ESP32-C3 Telemetry Client Nodes**.

---

## 1. Gateway Hardware Setup (ESP32-C6)

The Gateway uses an **ESP32-C6-WROOM-1-N8** module paired with an **E22-900M22S (SX1262, 868 MHz)** LoRa transceiver and an I2C OLED display.

Files: [Schematic (PNG)](../hardware/LoraHome_Gateway_SCH-v2.png) | [Schematic (JSON)](../hardware/LoraHome_Gateway_SCH-v2.json) | [PCB (JSON)](../hardware/LoraHome_Gateway_PCB-v2.json) | [PCB 3D (PNG)](../hardware/LoraHome_Gateway_PCB_3D-v2.png) | [PCB 3D (OBJ)](../hardware/LoraHome_Gateway_PCB_OBJ-v2.zip)

### 1.1 SPI LoRa Transceiver Wiring (SX1262 / E22-900M22S)

| Signal Name | ESP32-C6 Pin | E22-900M22S Pin | Config Macro | Description |
|---|---|---|---|---|
| **SPI SCK** | `GPIO 19` | `SCK` | `SPI_SCK` | SPI Clock |
| **SPI MISO** | `GPIO 21` | `MISO` | `SPI_MISO` | SPI Master In Slave Out |
| **SPI MOSI** | `GPIO 20` | `MOSI` | `SPI_MOSI` | SPI Master Output Slave Input |
| **LoRa CS** | `GPIO 18` | `NSS` | `LORA_CS` | SPI Chip Select |
| **LoRa RST** | `GPIO 22` | `NRST` | `LORA_RST` | Hardware Reset |
| **LoRa BUSY** | `GPIO 23` | `BUSY` | `LORA_BUSY` | Hardware Busy line |
| **LoRa DIO1** | `GPIO 4` | `DIO1` | `LORA_DIO1` | Radio Interrupt Line |

- `DIO2` on the E22-900M22S is wired directly to `TXEN` and driven by `setDio2AsRfSwitch(true)`.

### 1.2 I2C & OLED Display (SSD1306 128x64)

| Signal Name | ESP32-C6 Pin | SSD1306 Pin | Config Macro | Description |
|---|---|---|---|---|
| **I2C SDA** | `GPIO 6` | `SDA` | `I2C_SDA` | Serial Data (4.7 kΩ pull-up to 3.3V) |
| **I2C SCL** | `GPIO 7` | `SCL` | `I2C_SCL` | Serial Clock (4.7 kΩ pull-up to 3.3V) |
| **VCC** | `3.3V` | `VCC` | - | Power Supply |
| **GND** | `GND` | `GND` | - | Ground |

### 1.3 System Pins (USB & BOOT Button)

| Signal Name | ESP32-C6 Pin | Config Macro | Description |
|---|---|---|---|
| **BOOT Button** | `GPIO 9` | `BOOT_BUTTON_PIN` | Pull-up 10 kΩ to 3.3V, active LOW. Hold at boot for BLE config mode; press during operation to switch OLED views |
| **USB D-** | `GPIO 12` | - | Native USB-CDC (`DATA-`, compile with `CDCOnBoot=cdc`) |
| **USB D+** | `GPIO 13` | - | Native USB-CDC (`DATA+`, compile with `CDCOnBoot=cdc`) |

---

## 2. Node Hardware Setup (ESP32-C3)

The Telemetry Client Node uses a custom **ESP32-C3** PCB and an **SX1262** LoRa module.

Files: [Schematic (PNG)](../hardware/LoraHome_Sensor_SCH-v1.png) | [Schematic (JSON)](../hardware/LoraHome_Sensor_SCH-v1.json) | [PCB (JSON)](../hardware/LoraHome_Sensor_PCB_PCB_v11.json) | [PCB 3D (PNG)](../hardware/LoraHome_Sensor_PCB_3D_v11.png) | [PCB 3D (OBJ)](../hardware/LoraHome_Sensor_PCB_OBJ_v11.zip)

### 2.1 SPI LoRa Transceiver Wiring (SX1262)

| Signal Name | ESP32-C3 Pin | SX1262 Pin | Config Macro | Description |
|---|---|---|---|---|
| **SPI SCK** | `GPIO 6` | `SCK` | `SPI_SCK` | SPI Clock |
| **SPI MISO** | `GPIO 2` | `MISO` | `SPI_MISO` | SPI Master In Slave Out |
| **SPI MOSI** | `GPIO 7` | `MOSI` | `SPI_MOSI` | SPI Master Out Slave In |
| **LoRa CS** | `GPIO 10` | `NSS / CS` | `LORA_CS` | Chip Select |
| **LoRa RST** | `GPIO 0` | `NRESET` | `LORA_RST` | Hardware Reset |
| **LoRa BUSY** | `GPIO 5` | `BUSY` | `LORA_BUSY` | Hardware Busy line |
| **LoRa DIO1** | `GPIO 1` | `DIO1` | `LORA_DIO1` | Radio Interrupt Line |

### 2.2 I2C Sensors

| Signal / Control | ESP32-C3 Pin | Config Macro | Connected Hardware | Notes |
|---|---|---|---|---|
| **I2C SDA** | `GPIO 3` | `I2C_SDA` | AHT20, BMP280, TSL2561, SCD41, INA226 | Shared I2C Bus |
| **I2C SCL** | `GPIO 4` | `I2C_SCL` | AHT20, BMP280, TSL2561, SCD41, INA226 | Shared I2C Bus |

Node settings default to `lora-node/config.h` and can be overridden in `lora-node/config.local.h` (gitignored). The node PCB has no configuration button or status LED; on cold boot, USB CDC stays open for 8 seconds before entering Deep Sleep to allow reflashing.
