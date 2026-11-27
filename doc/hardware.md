# Hardware Pinouts & Wiring Guide

This document describes the physical pinouts and connections for both the **ESP32-C6 Central Gateway** and the **ESP32-C3 Telemetry Client Nodes**.

---

## 1. Gateway Hardware Setup (ESP32-C6)

The Gateway uses an **ESP32-C6** microcontroller board paired with a LoRa module and an OLED display.

### 1.1 SPI LoRa Transceiver Wiring

| Signal Name | ESP32-C6 Pin | SX1262 Pin | SX1278 Pin | Description |
|---|---|---|---|---|
| **SPI SCK** | `GPIO 6` | SCK | SCK | SPI Clock |
| **SPI MISO** | `GPIO 2` | MISO | MISO | SPI Master In Slave Out |
| **SPI MOSI** | `GPIO 7` | MOSI | MOSI | SPI Master Out Slave In |
| **LoRa CS** | `GPIO 10` | NSS / CS | NSS / CS | Chip Select |
| **LoRa RST** | `GPIO 11` | NRESET | NRESET | Hardware Reset |
| **LoRa BUSY / DIO0** | `GPIO 12` (SX1262) / `GPIO 1` (SX1278) | BUSY | DIO0 | Interrupt / Busy line |
| **LoRa DIO1** | `GPIO 13` (SX1262) | DIO1 | - | Radio Interrupt Line |

### 1.2 OLED Display (SSD1306 128x64 I2C)

| Signal Name | ESP32-C6 Pin | SSD1306 OLED Pin | Description |
|---|---|---|---|
| **I2C SDA** | `GPIO 4` | SDA | Serial Data |
| **I2C SCL** | `GPIO 5` | SCL | Serial Clock |
| **VCC** | `3.3V` | VCC | Power Supply |
| **GND** | `GND` | GND | Ground |

---

## 2. Node Hardware Setup (ESP32-C3)

The Telemetry Client Node uses a custom **ESP32-C3** PCB and an SX1262 LoRa module.

### 2.1 SPI LoRa Transceiver Wiring

| Signal Name | ESP32-C3 Pin | SX1262 Pin | Description |
|---|---|---|---|---|
| **SPI SCK** | `GPIO 6` | SCK | SPI Clock |
| **SPI MISO** | `GPIO 2` | MISO | SPI Master In Slave Out |
| **SPI MOSI** | `GPIO 7` | MOSI | SPI Master Out Slave In |
| **LoRa CS** | `GPIO 10` | NSS / CS | Chip Select |
| **LoRa RST** | `GPIO 0` | NRESET | Hardware Reset |
| **LoRa BUSY** | `GPIO 5` | BUSY | Hardware Busy line |
| **LoRa DIO1** | `GPIO 1` | DIO1 | Radio Interrupt Line |

### 2.2 I2C Sensors

| Signal / Control | ESP32-C3 Pin | Connected Hardware | Notes |
|---|---|---|---|
| **I2C SDA** | `GPIO 3` | AHT20, BMP280, TSL2561, SCD41 SDA pins | Shared I2C Bus |
| **I2C SCL** | `GPIO 4` | AHT20, BMP280, TSL2561, SCD41 SCL pins | Shared I2C Bus |

Node settings are defined in `lora-node/config.h` and uploaded over USB; the node PCB has no configuration button or status LED.
